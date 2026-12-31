# Changelog

## v1.1.0-p2.1.2 (2026-12-31) - m-behnam

### Changed
- **Expanded default Persian Online Radio lineup from 6 to 8 live MP3 stations:**
  - Removed **`Radio ZZA 128k`** (`http://listen.radioking.com/radio/526993/stream/585379`).
  - Added **`Radio Yar Plus2`** (`http://stream.zeno.fm/yxemzpoaocavv`, `128 kbps` Persian Pop with live `StreamTitle`).
  - Added **`Radio Phungi Pop`** (`http://radio.phungi.ir:8060/pop.mp3`, `192 kbps` Pop & International Hits, low-latency `.ir` server).
  - Added **`Radio Sarcheshmeh`** (`http://sarcheshmeh.icdndhcp.com:18452/stream`, `128 kbps` Persian Pop & Nostalgia).
- **Auto-migration for existing `/data/vi-radio-online/stations_v2.txt`:** Automatically replaces the removed `Radio ZZA` entry with the 3 new stations on startup while preserving user-added custom stations.

## v1.1.0-p2.1.1 (2026-12-31) - m-behnam

### Changed
- **Replaced `Radio Navahang` with `Radio Faaz`:** Swapped station #1 (`http://navairan.com/;stream.nsv`, which had audio playback issues) to **`Radio Faaz`** (`http://www.radiofaaz.com/proxy.php/stream`, Icecast 2.4.4 `audio/mpeg` 128 kbps 44.1 kHz stereo with live `icy-metaint: 16000` `StreamTitle` support).
- **Auto-migration for existing `/data/vi-radio-online/stations_v2.txt`:** Existing installations that still contain the old `navairan.com` entry are automatically migrated to `Radio Faaz` on startup while preserving any user-added custom stations.

### Fixed
- **HTTP/1.1 `Transfer-Encoding: chunked` decoding in `online_stream.c`:** Added a zero-allocation streaming chunked-transfer decoder before the ICY metadata demuxer so chunked HTTP/1.1 streams (`Radio Faaz`, `RadioSimorgh 128k`, and custom chunked stations) play cleanly without chunk-framing corruption or `icy-metaint` desync.

## v1.1.0-p2.1 (2026-12-31) - m-behnam

### Added
- **Native in-game HUD song info & button hints alongside `PS5Farsisaz`:** Added a private vtable clone (`RI_LBL_VT` at `0xE884610`, reserved in `caves.map` `0xE884600..0xE884700`) exclusively for the Custom Radio text object (`RI_LBL_OBJ`). Its `GetString` slot (`+0x10`) calls the game's original unhooked `GetString` directly (automatically recovered regardless of load order), while leaving the shared `TEXT_VTABLE_RVA` completely untouched so all other game text remains translated in Persian.

### Changed
- **Disabled PS5 system toast notifications by default (`toast_song=0`):** Since live station/song titles and controller hints (`L2 / R2 Skip Song | Square / Circle Prev / Next Playlist`) now appear cleanly under the radio cover even with `PS5Farsisaz` active, debug-style PS5 toast notifications are off by default (can still be enabled with `toast_song=1` in `/data/vi-radio/vi-radio.txt`).

## v1.1.0-p1.2 (2026-12-30) - m-behnam

- Pure POSIX TCP HTTP/1.1 Persian Online Radio streaming (6 live MP3 stations, zero `libSceHttp2`/`libSceSsl`), custom `PERSIAN ON AIR` and `LOCAL` neon covers, and full 14.42 SDK rebuild.

## v1.1.0

Dual-version release: one payload ELF for GTA VI `PPSA38500` `01.002.001` and `01.003.001`.

### Added
- **One ELF for both game versions** - `vi-radio-v1.1.0.elf` runs on `01.002.001` and `01.003.001`: the payload identifies the running game at startup (`vid_identify`) and selects that version's binding table at runtime (`g_ver`).
- **01.003.001 support** - per-version bindings, inject / iconpick / stay caves, signature table (44 facts, 8 checks) and patch bytes.
- **Runtime per-version table generator** - `src/gen_ver_tables.py` derives the per-version table (`src/ver_tables.c`, `src/ver_table.h`; 38 differing values) and the shared constants (`src/bindings_common.h`; 46 identical values) from `src/game/<version>/bindings.h`, together with per-version `ri_cave.h`, `sig_table.h`, `crg_bytes.h`, `iconpick2.h` and `ri_stay_code.h`.

### Changed
- **Single-artifact build** - `build_all.ps1` / `src/build_standalone.ps1` no longer take `-GameVersion`: they regenerate both versions' data, run `gen_ver_tables.py`, compile the 8 objects once (`-I src`) and link one `vi-radio-v<version>.elf`.
- **Verifiers cover both versions in the single ELF** - `verify_jumps.py` / `verify_payload_refs.py --game-version`, `check_caves.py`, `verify_ri_cave.py`, `verify_generated.py <elf>`.
- Payload code reads every version-specific value through `g_ver`; the `block_mapper.c` GOT cross-check / RELRO windows run on `01.002.001` only (`g_ver->got_crosscheck`); an unknown game version is left untouched (logged + notified, payload stays idle).

### Verified
- `01.003.001`: console-verified with `vi-radio-v1.1.0.elf` (detected, sig 8/8, track site `e9 bb 60 8e 0d 90 90`, own block `ec80000`, radio playing, no fault`).
- `01.002.001`: verified statically (5 verifiers + host-side version-detection/table check against the 01.002.001 eboot dump) and its patch data console-verified on 2026-12-27 with the 01.002 build of this line; the final single ELF has not been run on an `01.002.001` console (see `RELEASE-NOTES-v1.1.0.md`).

## v1.0.0

Lean-core release: standalone Custom Radio for Miami Simulator 6 `PPSA38500` `01.002.001`.

### Added
- **Live covers** - the wheel cover updates live while the wheel is open (P5).
- **Self-driven cover worker** - covers are built on a payload-owned thread
  (`RawImage::Create` / `GetTexture` off the game UI thread) and published through the iconpick hook;
  no game text-lookup hook, no eboot icon blob (P3-B item 6).
- Stock cover with a per-playlist hue rotation for playlists with no `cover.png` / `cover.jpg`.
- `playlist_button=0|1` setting - Square/Circle (default) or L3/R3 playlist switching (Phase J).
- **P4 coexistence matrix** - console-verified coexistence against the co-resident mods
  (stock VI-Patch, ps5-fg-ng, ps5-mvfg, ViceTuner, ViceFX, LPZ Framegen, Leonida EE).
- `THIRD_PARTY_NOTICES.md` - credits & attribution (Phase C).
- Split logs - the player writes `/data/vi-radio/player.log`; the payload keeps
  `/data/vi-radio/radio.log` (fixes the "w"-mode clobber).

### Changed
- **P2 lean-core bloat strip** - removed every non-radio stock feature (gyro aim, color filter,
  weather, freecam, 120 Hz, FOV, no-clothing, character swaps, ultrawide, unlock extras and the stock
  display patches); only the radio path remains.
- **P3 hook minimization** - reduced to the radio-required hooks and retired the 5 clone-mode wheel
  workarounds; clone mode removed (P3).
- Default playlist switch is now **Square = previous, Circle = next** (was L3/R3); L3/R3 is the
  opt-in `playlist_button=1` (Phase J).
- **ONE settings file** `/data/vi-radio/vi-radio.txt` - the old `# VI-Patch Payload` template, the
  `Custom radio` toggle and the `GROUPS` table were removed (Phase J); volume default is now `100`.
- **Settings migration** - the old `radio.txt` / `music/radio.txt` config is migrated once to the
  single `/data/vi-radio/vi-radio.txt` file (Phase J).
- On-screen messages audited and reworded; failures are made non-alarming and the boot toast is
  versioned (Phase D).
- Credits/attribution expanded.

### Fixed
- **`phys_rw` write-primitive fixes (LEE #240)** - game-memory pixel and state writes no longer use
  `kernel_proc_copyin`, which can panic ("copyin: has nonsleeping lock") against a GPU-held texture.
  Kept as robustness (not the cause of the documented ps5-fg-ng-startup interaction).

## v0.2.0-beta - 2026-12-11

Coexistence and upstream-parity milestone.

### Added
- Folders / playlists: each music sub-folder is its own station; **L3** switches playlists;
  per-playlist covers.
- Live wheel label `playlist / song / artist`, refreshed on the fly.
- Wheel-only skip: **R2** next / **L2** previous while the wheel is open on Custom.
- Stereo playback (the hidden station's mono effect is cleared).
- Kaiser-window 44.1 kHz resampler in the embedded player (no aliasing / treble loss).
- Loudness levelling (BS.1770) and a limiter.
- Up to 16 playlists; album-only library detection.

### Compatibility
- **ps5-mvfg 1.0.0-beta4 (`ps5-fg-ng`) now coexists.** The payload moves its live game-side state
  and its names data into its own mapped block, places its eboot-text caves adaptively around
  ps5-fg-ng's launch allocation, and chains the game's text-lookup site through ps5-fg-ng's own
  hook. Result: ps5-fg-ng loads, Custom Radio works (name, icon, audio), and the game's Settings
  menu keeps working.
- ps5-mvfg Release 30 (test24-era, `ps5-fg-auto`) still works in both load orders.
- Stock VI-Patch 1.9.5 supported with `Custom radio=0` + `Unlock hidden settings=0`.

### Changed
- New default wheel icon (the VI-Radio logo).
- The boot summary no longer shows an on-screen "N patches applied" notification (logged only).

### Fixed
- Stale wheel label after a skip; R2/L2 firing outside the wheel; double audio at the hidden
  station's own song changes; non-English station-name ownership.
- Added `CAVES.md` - the reserved byte-range reference for other payloads.

## Alpha draft - 2026-12-08

- Initial public draft: Custom station, custom icon, music through the game's own wave player.
