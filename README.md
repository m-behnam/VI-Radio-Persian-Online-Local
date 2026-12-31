<div align="center">

# VI-Radio Persian Online & Local

**Persian Online Radio + Local Custom Radio payload for GTA VI on PS5**

[![Version](https://img.shields.io/badge/version-v1.1.0--p2.1.2-ff2e93?style=flat-square)](#)
[![PS5 Firmware](https://img.shields.io/badge/PS5_FW-5.00_to_14.42-00d4ff?style=flat-square)](#)
[![Game Version](https://img.shields.io/badge/GTA_VI-01.002.001_%7C_01.003.001-8a2be2?style=flat-square)](#)
[![Streaming](https://img.shields.io/badge/engine-POSIX_TCP_HTTP%2F1.1-00c853?style=flat-square)](#)
[![License](https://img.shields.io/badge/license-GPL--3.0-blue?style=flat-square)](LICENSE)

> Based on [`DrJPEG/vi-radio`](https://github.com/DrJPEG/vi-radio) (`v1.1.0`) — **Modified & extended by [`m-behnam`](https://github.com/m-behnam)**

**English** • [**فارسی (README_Fa.md)**](README_Fa.md)

<br>

| Online (`Persian On Air`) | Local Default (`LOCAL`) |
| :---: | :---: |
| <img src="persian-on-air-cover.png" width="128" height="128" alt="Persian On Air Cover"> | <img src="local-default-cover.png" width="128" height="128" alt="Local Default Cover"> |

</div>

---

## Screenshots & Demo Video (PS5 `14.42` + `PS5Farsisaz`)

<div align="center">

**Online (`Persian On Air`) — Live Station, Song Info & Button Hints**
<br>
<img src="media/preview-online.jpg" width="760" alt="Persian On Air In-Game Radio HUD">

<br>

**Local (`LOCAL`) — Playlist, Track Title, Artist & Button Hints**
<br>
<img src="media/preview-local.jpg" width="760" alt="Local Custom Radio In-Game HUD">

<br>

**Full In-Game View — 100% Coexistence with `PS5Farsisaz` Persian Localization**
<br>
<img src="media/preview-full.jpg" width="760" alt="Full In-Game View with PS5Farsisaz">

<br>

**Live Channel & Playlist Switching Demo**
<br>
<img src="media/demo-switch.gif" width="760" alt="Live Channel and Playlist Switching Demo">

<br>

[![Watch Gameplay Demo (MP4)](https://img.shields.io/badge/▶_Watch_/_Download_Gameplay_Demo-MP4_(30MB)-ff2e93?style=for-the-badge)](https://github.com/m-behnam/VI-Radio-Persian-Online-Local/releases/download/v1.1.0-p2.1/VI-Radio-Persian-Online-Local-v1.1.0-p2.1-Demo.mp4)

</div>

---

## Features

- **Two sections inside the in-game radio wheel (`Custom`):**
  - **Online (`Persian On Air`):** Live streaming for 8 verified Persian MP3 radio stations directly on PS5 (no PC required, no Cloudflare, no `libSceHttp2` / `libSceSsl`).
  - **Local (`Local`):** Plays `MP3 / FLAC / OGG / WAV` files from `/data/vi-radio/music/` or USB with per-folder covers — automatically falls back to the embedded neon **`LOCAL`** cover when a folder has no image.
- **Lightweight & panic-free networking (`POSIX TCP Socket HTTP/1.1`):**
  - Completely replaces `libSceHttp2` and `libSceSsl` to eliminate hidden system threads, SSL hangs, and kernel panics.
  - Automatic `301`/`302` redirect support, HTTP/1.1 `Transfer-Encoding: chunked` decoding, `5 s` socket timeouts, and a `2 s` retry cooldown when offline (no log spam, instant switch back to Local).
  - `512 KB` background ring buffer with instant `shutdown`/`close` cancellation when changing stations.
- **Native In-Game Radio HUD (Song Title, Artist & Button Hints) + Full `PS5Farsisaz` Coexistence:**
  - Displays live station/playlist name, song title, artist (`Icy-MetaData` / audio tags), and native controller button hints (`L2 / R2 Skip Song | Square / Circle Prev / Next Playlist`) directly under the radio cover — even when localization mods such as **`PS5Farsisaz`** (`ps5farsisaz.ir`) are active!
  - Uses a private vtable clone exclusively for the Custom Radio label object, keeping `100%` of the rest of the game's Persian menus, subtitles, and radio stations completely intact (works regardless of payload load order).
  - Optional PS5 toast notifications (`toast_song=0` by default; set `toast_song=1` in `vi-radio.txt` if desired).
- **Embedded neon covers:** `PERSIAN ON AIR` (`128×128` RGBA) for online stations and `LOCAL` (`128×128` RGBA) default cover for local folders.
- **Firmware & game compatibility:**
  - All 3 ELFs (outer payload, embedded player, embedded svc) are rebuilt with updated `crt1.o` from `ps5-payload-dev/sdk`, covering firmware **`5.00` through `14.42`** (including all `14.xx` releases).
  - **Testing note:** Practically tested on **PS5 `14.42`** with **GTA VI `01.003.001`**. Other versions (`5.00–14.40`) are untested by the maintainer, but should be compatible based on the included `crt1.o` offsets.
  - Automatic runtime detection for game versions **`01.002.001`** and **`01.003.001`** (`PPSA38500` / `PPSA01547`).

---

## Controls (Radio Wheel Open)

| Button | Action |
| :--- | :--- |
| **`Square` / `Circle`** | Switch between **Local** playlists and **Persian On Air** |
| **`L2` / `R2`** | Local: previous / next song — Online: previous / next station |
| **`L3` + `D-pad Left` / `Right`** | Previous / next song or station with the wheel closed |

*(Set `playlist_button=1` in `/data/vi-radio/vi-radio.txt` to switch playlists with `L3` / `R3` instead.)*

---

## Default Persian Stations (`/data/vi-radio-online/stations_v2.txt`)

All 8 stations have been live-tested with `HTTP 200`/`302` and raw `audio/mpeg` (`MP3`):

| # | Station | Genre / Style | Format | Stream URL (`http://`) |
| :---: | :--- | :--- | :---: | :--- |
| 1 | **Radio Faaz** | Persian Pop & Mix | `MP3` (`128k`) | `http://www.radiofaaz.com/proxy.php/stream` |
| 2 | **Persian Vibe 192k** | Modern Persian Pop & Chill | `MP3` (`192k`) | `http://radio.aydayazdani.com/stream` |
| 3 | **Radio Ava 192k** | Persian Pop & Hits | `MP3` (`192k`) | `http://play.markaradyo.com:8002/stream` |
| 4 | **Radio Phungi Rap** | Persian Rap & Hip-Hop (`.ir` server) | `MP3` (`192k`) | `http://radio.phungi.ir:8020/hiphop.mp3` |
| 5 | **RadioSimorgh 128k** | Traditional & Classic Persian | `MP3` (`128k`) | `http://stream.zeno.fm/9svfnobkrxrvv` |
| 6 | **Radio Yar Plus2** | Persian Pop | `MP3` (`128k`) | `http://stream.zeno.fm/yxemzpoaocavv` |
| 7 | **Radio Phungi Pop** | Pop & International Hits (`.ir` server) | `MP3` (`192k`) | `http://radio.phungi.ir:8060/pop.mp3` |
| 8 | **Radio Sarcheshmeh** | Persian Pop & Nostalgia | `MP3` (`128k`) | `http://sarcheshmeh.icdndhcp.com:18452/stream` |

Edit `/data/vi-radio-online/stations_v2.txt` using `Station Name|http://stream-url` (one per line) to add or remove stations.

---

## Installation

> **Recommended before going online:** Install and enable **[nanoDNS](https://github.com/drakmor/nanoDNS)** to block unintended PS5 firmware updates.

### Option 1: Via `PS5 Payload Manager`
1. Open **PS5 Payload Manager** on your PS5.
2. Under **Settings**, enable **Multiple / Third-Party Payload Sources**.
3. Go to **Manage Sources → + Add Source** and add:
   ```text
   https://raw.githubusercontent.com/m-behnam/VI-Radio-Persian-Online-Local/main/repo.json
   ```
4. Install and update **`VI-Radio Persian Online&Local`** directly from the list.

### Option 2: Manual
1. Send **`VI-Radio-Persian-Online-Local-v1.1.0-p2.1.2.elf`** via `elfldr` (port `9021`) or Payload Manager *before* launching GTA VI. Do not run alongside the original `vi-radio` payload.
2. Place local audio files under `/data/vi-radio/music/<PlaylistName>/` (or `USB:/radio/`). Optional `cover.png` / `cover.jpg` overrides the default `LOCAL` cover.
3. Launch GTA VI, get in a vehicle, open the radio wheel (`D-pad Left`), and select **Custom**.

---

## Settings (`/data/vi-radio/vi-radio.txt`)

| Key | Values | Description |
| :--- | :---: | :--- |
| `mode` | `car` \| `always` | `car`: only in vehicles (default) — `always`: everywhere |
| `shuffle` | `1` \| `0` | Shuffle local songs |
| `volume` | `0..100` | Playback volume (default `100`) |
| `autostart` | `0` \| `1` | Start playing automatically |
| `loudness` | `-12` \| `0` | LUFS loudness levelling (`0` = off) |
| `tags` | `1` \| `0` | Read title/artist from audio tags |
| `playlist_button` | `0` \| `1` | `0`: Square / Circle (default) — `1`: `L3` / `R3` |
| `toast_song` | `0` \| `1` | Show optional PS5 toast notification for song/station name (default `0`) |

---

## Folder Structure

```text
VI-Radio-Persian-Online-Local/
├── src/                      # Full modified C/ASM payload & radio player source code
├── tools/                    # Build & Payload Manager helper scripts
├── media/                    # In-game HUD screenshots & animated switching demo GIF
├── build_all.ps1             # Master build script (emits dual-version PS5 payload ELF)
├── repo.json                 # PS5 Payload Manager repository manifest
├── icons.json                # Payload Manager icon definitions
├── persian-on-air-cover.png  # Online cover preview (128x128)
├── local-default-cover.png   # Local default cover preview (128x128)
├── CHANGELOG.md              # Release history
├── SHA256.txt                # SHA256 hashes & build metadata
├── README.md                 # English documentation (this file)
├── README_Fa.md              # Persian documentation
└── LICENSE                   # GPL-3.0 license
```

> **Note:** The prebuilt payload (`VI-Radio-Persian-Online-Local-v1.1.0-p2.1.2.elf`) and full gameplay demo (`MP4`) are attached to [GitHub Releases](https://github.com/m-behnam/VI-Radio-Persian-Online-Local/releases/latest).

---

## Verification & Safety (`v1.1.0-p2.1.2`)

- **Firmware `14.42` constants:** `0x14230000` (**3×**), `0x14400000` (**3×**), `0x14420000` (**3×**) verified across all 3 embedded ELFs.
- **Player dynamic deps (`NEEDED`):** `libkernel_web.sprx`, `libSceLibcInternal.sprx`, `libSceNet.sprx` (no `libSceHttp2`, no `libSceSsl`).
- **Live stream & PS5 test (`14.42` / `01.003.001`):** All 8 stations verified with `HTTP 200 [POSIX TCP]` (`audio/mpeg` stereo + `chunked` decoding), continuous playback with **0** new buffer underruns, and all source verifiers passed.
- Always verify hashes against [SHA256.txt](SHA256.txt) and back up your game saves before first use.

---

## Building from Source

From the repository root, with `PS5_PAYLOAD_SDK` (updated `crt1.o` for `14.42`) and `LLVM` (`clang`, `ld.lld`, `llvm-objcopy`) configured:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\build_all.ps1
```

---

## Credits & License

- **Upstream project:** [`DrJPEG/vi-radio`](https://github.com/DrJPEG/vi-radio) (`v1.1.0`), derived from `VI-Patch` — **GPL-3.0** (see [LICENSE](LICENSE))
- **Persian Online Edition (`v1.1.0-p2.1.2`):** [`m-behnam`](https://github.com/m-behnam)
  - Pure POSIX TCP HTTP/1.1 streaming client with `Transfer-Encoding: chunked` decoding (removed `libSceHttp2`/`libSceSsl`)
  - 8 verified Persian live MP3 stations & configurable `/data/vi-radio-online/stations_v2.txt`
  - Embedded **`PERSIAN ON AIR`** and **`LOCAL`** neon `128×128` covers
  - Native in-game radio HUD song/artist & button-hint display with full `PS5Farsisaz` coexistence (private vtable clone)
  - Updated `crt1.o` rebuild of all 3 ELFs for PS5 firmware up to `14.42`
