// VI-Radio Persian Online&Local (v1.1.0-p1.2) — Modified & extended by m-behnam (based on DrJPEG/vi-radio)
// Pure POSIX TCP socket HTTP/1.1 streaming client.
// Replaces libSceHttp2 + libSceSsl completely to eliminate kernel-panic risk, hidden Sony
// threads, and SSL hangs. Instant cancellation via shutdown/close(sock), 301/302 redirect
// support, ICY metadata stripping, and safe offline timeouts (never hangs or crashes PS5).
#include <arpa/inet.h>
#include <errno.h>
#include <netdb.h>
#include <pthread.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>
#include "online_stream.h"

#define ONLINE_DIR        "/data/vi-radio-online"
#define STATIONS_FILE     ONLINE_DIR "/stations_v2.txt"
#define RING_CAP          (512u * 1024u)   /* 512 KB raw MP3 buffer */
#define PREBUF_BYTES      (48u * 1024u)    /* ~3 s at 128 kbps */
#define HTTP_READ_CHUNK   (16u * 1024u)
#define MAX_REDIRECTS     5

static const online_station_t k_default_stations[] = {
    { "Radio Navahang",     "http://navairan.com/;stream.nsv" },
    { "Persian Vibe 192k",  "http://radio.aydayazdani.com/stream" },
    { "Radio Ava 192k",     "http://play.markaradyo.com:8002/stream" },
    { "Radio Phungi Rap",   "http://radio.phungi.ir:8020/hiphop.mp3" },
    { "RadioSimorgh 128k",  "http://stream.zeno.fm/9svfnobkrxrvv" },
    { "Radio ZZA 128k",     "http://listen.radioking.com/radio/526993/stream/585379" },
};

static online_station_t g_stations[ONLINE_MAX_STATIONS];
static int g_num_stations = 0;

static pthread_t g_thr;
static int g_thr_valid = 0;
static pthread_mutex_t g_mx = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t g_cv_data = PTHREAD_COND_INITIALIZER;
static pthread_cond_t g_cv_space = PTHREAD_COND_INITIALIZER;

static uint8_t *g_ring = NULL;
static size_t g_rpos = 0, g_wpos = 0, g_count = 0;
static int g_prebuf_done = 0;
static volatile int g_stop = 0;
static volatile int g_active = 0;
static volatile int g_eof = 0;
static volatile int g_error = 0;
static volatile int g_cur_sock = -1;
static int g_cur_idx = -1;

static char g_icy_title[160];
static uint32_t g_icy_seq = 0;

static void (*g_log_fn)(const char *) = NULL;
static void OLOG(const char *fmt, ...) {
    if (!g_log_fn) return;
    char buf[384];
    va_list a;
    va_start(a, fmt);
    vsnprintf(buf, sizeof buf, fmt, a);
    va_end(a);
    g_log_fn(buf);
}

static void trim_ws(char *s) {
    size_t n = strlen(s);
    while (n && (s[n - 1] == '\r' || s[n - 1] == '\n' || s[n - 1] == ' ' || s[n - 1] == '\t')) s[--n] = 0;
    size_t p = 0;
    while (s[p] == ' ' || s[p] == '\t') p++;
    if (p) memmove(s, s + p, strlen(s + p) + 1);
}

int online_load_stations(void) {
    mkdir(ONLINE_DIR, 0777);
    g_num_stations = 0;
    FILE *f = fopen(STATIONS_FILE, "r");
    if (f) {
        char line[384];
        while (fgets(line, sizeof line, f) && g_num_stations < ONLINE_MAX_STATIONS) {
            trim_ws(line);
            if (!line[0] || line[0] == '#') continue;
            char *bar = strchr(line, '|');
            if (!bar) continue;
            *bar = 0;
            char *name = line;
            char *url = bar + 1;
            trim_ws(name);
            trim_ws(url);
            if (!name[0] || strncmp(url, "http://", 7) != 0) continue;
            snprintf(g_stations[g_num_stations].name, sizeof g_stations[0].name, "%s", name);
            snprintf(g_stations[g_num_stations].url, sizeof g_stations[0].url, "%s", url);
            g_num_stations++;
        }
        fclose(f);
    }
    if (g_num_stations == 0) {
        int def_n = (int)(sizeof k_default_stations / sizeof k_default_stations[0]);
        for (int i = 0; i < def_n && i < ONLINE_MAX_STATIONS; i++) {
            g_stations[g_num_stations++] = k_default_stations[i];
        }
        if ((f = fopen(STATIONS_FILE, "w"))) {
            fprintf(f, "# VI-Radio Online - Persian MP3 Stations (plain http://)\n");
            fprintf(f, "# Format: Station Name|http://stream-url\n\n");
            for (int i = 0; i < g_num_stations; i++) {
                fprintf(f, "%s|%s\n", g_stations[i].name, g_stations[i].url);
            }
            fclose(f);
        }
    }
    return g_num_stations;
}

int online_station_count(void) { return g_num_stations; }
const online_station_t *online_station_get(int idx) {
    if (idx < 0 || idx >= g_num_stations) return NULL;
    return &g_stations[idx];
}

static void ring_push_audio(const uint8_t *data, size_t len) {
    size_t off = 0;
    pthread_mutex_lock(&g_mx);
    while (off < len && !g_stop) {
        while (g_count == RING_CAP && !g_stop) {
            struct timespec ts;
            clock_gettime(CLOCK_REALTIME, &ts);
            ts.tv_nsec += 100 * 1000000L;
            if (ts.tv_nsec >= 1000000000L) { ts.tv_sec++; ts.tv_nsec -= 1000000000L; }
            pthread_cond_timedwait(&g_cv_space, &g_mx, &ts);
        }
        if (g_stop) break;
        size_t space = RING_CAP - g_count;
        size_t chunk = len - off;
        if (chunk > space) chunk = space;
        size_t tail = RING_CAP - g_wpos;
        if (chunk > tail) chunk = tail;
        memcpy(g_ring + g_wpos, data + off, chunk);
        g_wpos = (g_wpos + chunk) % RING_CAP;
        g_count += chunk;
        off += chunk;
        if (!g_prebuf_done && g_count >= PREBUF_BYTES) g_prebuf_done = 1;
        pthread_cond_broadcast(&g_cv_data);
    }
    pthread_mutex_unlock(&g_mx);
}

static void parse_icy_meta(const char *meta, size_t len) {
    const char *key = "StreamTitle='";
    size_t klen = strlen(key);
    for (size_t i = 0; i + klen < len; i++) {
        if (!memcmp(meta + i, key, klen)) {
            const char *start = meta + i + klen;
            const char *end = start;
            while ((size_t)(end - meta) < len && *end && !(*end == '\'' && ((size_t)(end - meta + 1) >= len || end[1] == ';'))) {
                end++;
            }
            size_t tlen = (size_t)(end - start);
            if (tlen >= sizeof g_icy_title) tlen = sizeof g_icy_title - 1;
            pthread_mutex_lock(&g_mx);
            if (tlen > 0) {
                char tmp[160];
                memcpy(tmp, start, tlen);
                tmp[tlen] = 0;
                for (size_t j = 0; j < tlen; j++) if ((unsigned char)tmp[j] < 0x20 || tmp[j] == '~') tmp[j] = ' ';
                trim_ws(tmp);
                if (tmp[0] && strcmp(tmp, g_icy_title) != 0) {
                    snprintf(g_icy_title, sizeof g_icy_title, "%s", tmp);
                    g_icy_seq++;
                    OLOG("online: now playing -> %s", g_icy_title);
                }
            }
            pthread_mutex_unlock(&g_mx);
            break;
        }
    }
}

static int parse_http_url(const char *url, char *host, size_t host_sz, char *port, size_t port_sz, char *path, size_t path_sz) {
    if (strncmp(url, "http://", 7) != 0) return -1;
    const char *p = url + 7;
    const char *slash = strchr(p, '/');
    const char *host_end = slash ? slash : p + strlen(p);
    const char *colon = memchr(p, ':', (size_t)(host_end - p));
    if (colon) {
        size_t hl = (size_t)(colon - p);
        size_t pl = (size_t)(host_end - colon - 1);
        if (hl == 0 || hl >= host_sz || pl == 0 || pl >= port_sz) return -1;
        memcpy(host, p, hl); host[hl] = 0;
        memcpy(port, colon + 1, pl); port[pl] = 0;
    } else {
        size_t hl = (size_t)(host_end - p);
        if (hl == 0 || hl >= host_sz) return -1;
        memcpy(host, p, hl); host[hl] = 0;
        snprintf(port, port_sz, "80");
    }
    if (slash) snprintf(path, path_sz, "%s", slash);
    else snprintf(path, path_sz, "/");
    return 0;
}

static int tcp_connect_http(const char *host, const char *port) {
    struct addrinfo hints, *res = NULL, *rp;
    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(host, port, &hints, &res) != 0 || !res) {
        OLOG("online: DNS failed for %s", host);
        return -1;
    }
    int sock = -1;
    for (rp = res; rp != NULL && !g_stop; rp = rp->ai_next) {
        sock = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (sock < 0) continue;
        struct timeval tv = { .tv_sec = 5, .tv_usec = 0 };
        setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof tv);
        setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof tv);
        if (connect(sock, rp->ai_addr, rp->ai_addrlen) == 0) break;
        close(sock);
        sock = -1;
    }
    freeaddrinfo(res);
    return sock;
}

static int parse_header_val(const char *hdrs, const char *key, char *out, size_t out_sz) {
    size_t klen = strlen(key);
    const char *p = hdrs;
    while (*p) {
        if (!strncasecmp(p, key, klen)) {
            const char *v = p + klen;
            while (*v == ' ' || *v == '\t') v++;
            const char *e = v;
            while (*e && *e != '\r' && *e != '\n') e++;
            size_t n = (size_t)(e - v);
            if (n >= out_sz) n = out_sz - 1;
            memcpy(out, v, n);
            out[n] = 0;
            return 1;
        }
        const char *nl = strchr(p, '\n');
        if (!nl) break;
        p = nl + 1;
    }
    return 0;
}

static void *stream_worker(void *arg) {
    (void)arg;
    int idx = g_cur_idx;
    if (idx < 0 || idx >= g_num_stations) goto fail;

    char url[512];
    snprintf(url, sizeof url, "%s", g_stations[idx].url);
    OLOG("online: connecting [%d] %s -> %s", idx + 1, g_stations[idx].name, url);

    int sock = -1;
    int metaint = 0;
    static uint8_t buf[HTTP_READ_CHUNK];
    static char hdr_buf[4096];
    int body_start = 0, body_len = 0;

    for (int redir = 0; redir <= MAX_REDIRECTS && !g_stop; redir++) {
        char host[160], port[16], path[320];
        if (parse_http_url(url, host, sizeof host, port, sizeof port, path, sizeof path) != 0) {
            OLOG("online: unsupported/invalid URL %s", url);
            goto fail;
        }
        sock = tcp_connect_http(host, port);
        if (sock < 0) {
            OLOG("online: connect failed %s:%s (errno %d)", host, port, errno);
            goto fail;
        }
        pthread_mutex_lock(&g_mx);
        if (g_stop) { pthread_mutex_unlock(&g_mx); close(sock); sock = -1; goto cleanup; }
        g_cur_sock = sock;
        pthread_mutex_unlock(&g_mx);

        char req[768];
        int rlen = snprintf(req, sizeof req,
            "GET %s HTTP/1.1\r\n"
            "Host: %s\r\n"
            "User-Agent: VI-Radio-Online/2.0\r\n"
            "Icy-MetaData: 1\r\n"
            "Accept: audio/mpeg, */*\r\n"
            "Connection: close\r\n\r\n",
            path, host);
        if (rlen <= 0 || send(sock, req, (size_t)rlen, 0) <= 0) {
            OLOG("online: send failed (errno %d)", errno);
            goto fail;
        }

        /* Read response headers up to \r\n\r\n */
        size_t hlen = 0;
        int hdr_end = -1;
        while (hlen < sizeof(hdr_buf) - 1 && !g_stop) {
            ssize_t n = recv(sock, hdr_buf + hlen, sizeof(hdr_buf) - 1 - hlen, 0);
            if (n <= 0) break;
            hlen += (size_t)n;
            hdr_buf[hlen] = 0;
            char *sep = strstr(hdr_buf, "\r\n\r\n");
            if (sep) { hdr_end = (int)(sep - hdr_buf + 4); break; }
        }
        if (hdr_end < 0) {
            OLOG("online: incomplete/empty HTTP headers");
            goto fail;
        }

        int status = 0;
        if (!strncmp(hdr_buf, "ICY ", 4)) status = atoi(hdr_buf + 4);
        else {
            const char *sp = strchr(hdr_buf, ' ');
            if (sp) status = atoi(sp + 1);
        }

        if (status == 301 || status == 302 || status == 303 || status == 307 || status == 308) {
            char loc[512] = "";
            if (parse_header_val(hdr_buf, "location:", loc, sizeof loc) && loc[0]) {
                OLOG("online: redirect %d -> %s", status, loc);
                snprintf(url, sizeof url, "%s", loc);
                pthread_mutex_lock(&g_mx);
                g_cur_sock = -1;
                pthread_mutex_unlock(&g_mx);
                close(sock);
                sock = -1;
                continue;
            }
            goto fail;
        }

        if (status < 200 || status >= 300) {
            OLOG("online: bad HTTP status %d", status);
            goto fail;
        }

        char mi[32] = "";
        metaint = parse_header_val(hdr_buf, "icy-metaint:", mi, sizeof mi) ? atoi(mi) : 0;
        body_start = hdr_end;
        body_len = (int)hlen - hdr_end;
        if (body_len > (int)sizeof buf) body_len = (int)sizeof buf;
        if (body_len > 0) memcpy(buf, hdr_buf + body_start, (size_t)body_len);
        OLOG("online: connected HTTP %d (icy-metaint=%d) [POSIX TCP]", status, metaint);
        break;
    }

    if (sock < 0) goto fail;

    static uint8_t meta_buf[4096];
    int audio_left = metaint;
    int meta_state = 0;
    int meta_need = 0, meta_have = 0;
    int first = 1;

    while (!g_stop) {
        int n = 0;
        if (first && body_len > 0) {
            n = body_len;
            first = 0;
        } else {
            first = 0;
            ssize_t r = recv(sock, buf, sizeof buf, 0);
            if (r <= 0) {
                if (!g_stop) OLOG("online: stream ended/recv=%ld (errno %d)", (long)r, errno);
                break;
            }
            n = (int)r;
        }
        if (metaint <= 0) {
            ring_push_audio(buf, (size_t)n);
            continue;
        }
        int i = 0;
        while (i < n && !g_stop) {
            if (meta_state == 0) {
                int take = n - i;
                if (take > audio_left) take = audio_left;
                if (take > 0) {
                    ring_push_audio(buf + i, (size_t)take);
                    i += take;
                    audio_left -= take;
                }
                if (audio_left == 0) meta_state = 1;
            } else if (meta_state == 1) {
                int mlen = (int)buf[i++] * 16;
                if (mlen == 0) {
                    audio_left = metaint;
                    meta_state = 0;
                } else {
                    meta_need = mlen > (int)sizeof(meta_buf) ? (int)sizeof(meta_buf) : mlen;
                    meta_have = 0;
                    meta_state = 2;
                }
            } else {
                meta_buf[meta_have++] = buf[i++];
                if (meta_have >= meta_need) {
                    parse_icy_meta((const char *)meta_buf, (size_t)meta_have);
                    audio_left = metaint;
                    meta_state = 0;
                }
            }
        }
    }

cleanup:
    pthread_mutex_lock(&g_mx);
    if (g_cur_sock == sock) g_cur_sock = -1;
    g_eof = 1;
    g_active = 0;
    pthread_cond_broadcast(&g_cv_data);
    pthread_mutex_unlock(&g_mx);
    if (sock >= 0) close(sock);
    return NULL;

fail:
    pthread_mutex_lock(&g_mx);
    if (g_cur_sock == sock) g_cur_sock = -1;
    g_error = 1;
    g_eof = 1;
    g_active = 0;
    pthread_cond_broadcast(&g_cv_data);
    pthread_mutex_unlock(&g_mx);
    if (sock >= 0) close(sock);
    return NULL;
}

int online_start(int idx, void (*log_fn)(const char *)) {
    online_stop();
    g_log_fn = log_fn;
    if (idx < 0 || idx >= g_num_stations) return -1;
    if (!g_ring) g_ring = malloc(RING_CAP);
    if (!g_ring) {
        pthread_mutex_lock(&g_mx);
        g_error = 1; g_eof = 1; g_active = 0;
        pthread_mutex_unlock(&g_mx);
        return -1;
    }

    pthread_mutex_lock(&g_mx);
    g_cur_idx = idx;
    g_rpos = g_wpos = g_count = 0;
    g_prebuf_done = 0;
    g_stop = 0;
    g_eof = 0;
    g_error = 0;
    g_active = 1;
    g_icy_title[0] = 0;
    g_icy_seq++;
    pthread_mutex_unlock(&g_mx);

    if (pthread_create(&g_thr, NULL, stream_worker, NULL) != 0) {
        pthread_mutex_lock(&g_mx);
        g_error = 1; g_eof = 1; g_active = 0;
        pthread_mutex_unlock(&g_mx);
        return -1;
    }
    g_thr_valid = 1;
    return 0;
}

size_t online_read(void *dst, size_t want) {
    if (!dst || want == 0 || !g_ring) return 0;
    uint8_t *out = (uint8_t *)dst;
    size_t got = 0;
    int waited_ms = 0;
    pthread_mutex_lock(&g_mx);
    while (got == 0 && !g_stop) {
        if (g_count > 0 && (g_prebuf_done || g_eof)) {
            size_t take = want;
            if (take > g_count) take = g_count;
            size_t tail = RING_CAP - g_rpos;
            if (take > tail) take = tail;
            memcpy(out, g_ring + g_rpos, take);
            g_rpos = (g_rpos + take) % RING_CAP;
            g_count -= take;
            got = take;
            pthread_cond_broadcast(&g_cv_space);
            break;
        }
        if (g_eof) break;
        if (waited_ms >= 8000) {
            OLOG("online: read timeout after 8 s");
            break;
        }
        struct timespec ts;
        clock_gettime(CLOCK_REALTIME, &ts);
        ts.tv_nsec += 100 * 1000000L;
        if (ts.tv_nsec >= 1000000000L) { ts.tv_sec++; ts.tv_nsec -= 1000000000L; }
        pthread_cond_timedwait(&g_cv_data, &g_mx, &ts);
        waited_ms += 100;
    }
    pthread_mutex_unlock(&g_mx);
    return got;
}

void online_stop(void) {
    pthread_mutex_lock(&g_mx);
    g_stop = 1;
    int sock = g_cur_sock;
    pthread_cond_broadcast(&g_cv_data);
    pthread_cond_broadcast(&g_cv_space);
    pthread_mutex_unlock(&g_mx);
    if (sock >= 0) shutdown(sock, SHUT_RDWR);
    if (g_thr_valid) {
        pthread_join(g_thr, NULL);
        g_thr_valid = 0;
    }
    g_active = 0;
}

int online_is_active(void) { return g_active; }
int online_had_error(void) { return g_error; }

int online_poll_title(char *out, size_t out_sz, uint32_t *seq) {
    if (!out || out_sz < 2 || !seq) return 0;
    int changed = 0;
    pthread_mutex_lock(&g_mx);
    if (g_icy_seq != *seq) {
        *seq = g_icy_seq;
        snprintf(out, out_sz, "%s", g_icy_title);
        changed = 1;
    }
    pthread_mutex_unlock(&g_mx);
    return changed;
}
