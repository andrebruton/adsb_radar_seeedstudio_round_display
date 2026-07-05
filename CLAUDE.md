# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

Arduino sketch for a Seeed Studio XIAO ESP32S3 driving a round GC9A01 display ("Round Display for Seeed Studio XIAO", 240×240, 1.28"). It's an ADS-B "radar": on boot it shows a name/version splash, then WiFi connection status, then a north-up radar centered on a hardcoded home coordinate with range rings, compass labels, and blips for nearby aircraft pulled from [adsb.fi](https://adsb.fi)'s open data API. Loosely modeled on [FlightScnr](https://github.com/yashmulgaonkar/FlightScnr) but scoped down for v1 (no config portal, no tap-for-detail, no weather/NTP/route lookups — those are future-version candidates).

Reference docs (see `source.md`):
- Round display getting-started guide: https://wiki.seeedstudio.com/get_start_round_display/
- XIAO ESP32S3 getting-started guide: https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/#software-preparation

## Build / Upload

There is no CLI build system in this repo (no `platformio.ini`, no Makefile) — it targets the Arduino IDE. To compile/upload:
- Open `atc01.ino` in the Arduino IDE (or Arduino CLI) with ESP32 board support installed, board set to the Seeed XIAO ESP32S3.
- Install the **Seeed_GFX** library (Seeed's fork of TFT_eSPI for this display) — if stock TFT_eSPI is installed, remove it first; the wiki notes the two conflict. Seeed_GFX is a drop-in replacement exposing the same `TFT_eSPI` class API, so the code still `#include <TFT_eSPI.h>` and uses `TFT_eSPI` directly — that header resolves to Seeed_GFX once installed in its place.
- Install **ArduinoJson** (v7 API; code uses `JsonDocument` and filtered deserialization).
- `WiFi.h`, `WiFiClientSecure.h`, `HTTPClient.h` are part of the ESP32 Arduino core, no separate install needed.
- Copy `secrets.h.example` to `secrets.h` and fill in your WiFi SSID/password (`secrets.h` is gitignored).

## Architecture

State machine in `atc01.ino`'s `loop()`: `BOOT → WIFI_CONNECTING → FETCHING → RADAR`, looping the last two on a timer and falling back to `WIFI_CONNECTING` if the connection drops. Every state failure path (WiFi timeout, fetch/parse failure) shows an explicit error/retry message on screen rather than hanging or going blank.

- `atc01.ino` — owns the state machine only; delegates everything else to the modules below.
- `config.h` — all tunables: program name/version, hardcoded home coordinates (`CENTER_LAT`/`CENTER_LON`), query radius (`RADIUS_NM`), poll interval, WiFi timeout, max aircraft, and screen/radar geometry constants.
- `secrets.h` (gitignored, see `secrets.h.example`) — `WIFI_SSID`/`WIFI_PASSWORD`.
- `driver.h` — `BOARD_SCREEN_COMBO` (`501`), the hardware selector Seeed's round-display library uses to auto-configure panel driver and pin mapping for this XIAO + GC9A01 combo.
- `aircraft.h` — `Aircraft` struct (hex, callsign, lat/lon, altitude, track, ground speed, computed distance/bearing from home). Aircraft lists are fixed-size arrays (`MAX_AIRCRAFT`), not `std::vector`, to avoid heap fragmentation on the embedded target.
- `wifi_manager.h/.cpp` — thin non-blocking wrapper: `beginWifiConnect()` starts a connection attempt, `isWifiConnected()` polls status. All timeout/retry timing lives in `atc01.ino`'s state machine, not here.
- `adsb_client.h/.cpp` — `fetchAircraft(...)` builds the adsb.fi v3 URL (`https://opendata.adsb.fi/api/v3/lat/{lat}/lon/{lon}/dist/{nm}`, no auth required, public rate limit 1 req/sec), fetches over `WiFiClientSecure` with `setInsecure()` (no cert pinning), and parses the response with an ArduinoJson filter (keeps only `hex`/`flight`/`lat`/`lon`/`alt_baro`/`track`/`gs`) so memory use stays bounded regardless of how many aircraft adsb.fi returns. Returns `-1` on any request/parse failure, distinct from a valid zero-aircraft result.
- `radar_math.h/.cpp` — haversine distance and initial bearing between two lat/lon points, plus `projectToScreen()` which converts (distance, bearing) from the home coordinate into north-up screen pixel coordinates for a given radar range/pixel radius.
- `display.h/.cpp` — all `TFT_eSPI` drawing: `drawBootScreen()`, `drawStatus()` (used for WiFi/fetch status and errors), `drawRadar()` (range rings, N/E/S/W compass labels, home marker, aircraft blips + callsigns).
