/* VI-Radio Persian Online&Local (v1.1.0-p2.1.1) — Modified & extended by m-behnam (based on DrJPEG/vi-radio) */
#pragma once
#include <stddef.h>
#include <stdint.h>

#define ONLINE_MAX_STATIONS 32

typedef struct {
    char name[48];
    char url[256];
} online_station_t;

/* Loads /data/vi-radio-online/stations.txt (Name|URL per line) if present,
 * otherwise populates the 8 built-in verified Persian MP3 radio stations. */
int online_load_stations(void);
int online_station_count(void);
const online_station_t *online_station_get(int idx);

/* Starts streaming station idx in a background thread (non-blocking).
 * Returns 0 if started, -1 on invalid index or init failure. */
int online_start(int idx, void (*log_fn)(const char *));

/* Reads up to want bytes of raw MP3 data from the ring buffer.
 * Waits briefly if buffering; returns 0 on stop, EOF, or timeout. */
size_t online_read(void *dst, size_t want);

/* Stops the active stream thread immediately and frees request resources. */
void online_stop(void);

/* Returns 1 if the stream thread is still running/connecting, 0 otherwise. */
int online_is_active(void);

/* Returns 1 if an error occurred and the stream stopped. */
int online_had_error(void);

/* Copies the latest ICY StreamTitle (or station name) into out.
 * Returns 1 if it changed since last call with this seq pointer, else 0. */
int online_poll_title(char *out, size_t out_sz, uint32_t *seq);
