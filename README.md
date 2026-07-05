# ATC01 — Round Display ADS-B Radar

A north-up ADS-B "radar" on a Seeed Studio XIAO ESP32S3 with a 1.28" round GC9A01
display. Shows a boot splash, then WiFi connection status, then live nearby
aircraft plotted around a fixed home location, pulled from
[adsb.fi](https://adsb.fi)'s open data API.

Loosely modeled on [FlightScnr](https://github.com/yashmulgaonkar/FlightScnr),
scoped down for v1 — no config portal, no tap-for-detail, no weather/NTP/route
lookups. Those are candidates for future versions.

## Features

- Boot screen showing program name and version
- Live WiFi connection status, with automatic retry on timeout or dropped connection
- Radar view: range rings, N/E/S/W compass labels, home marker, and a blip per
  nearby aircraft with a short heading-direction line and callsign
- Auto-refreshes aircraft data on a timer (default every 15s)
- Every failure path (WiFi timeout, fetch/parse error) shows an explicit
  message on screen instead of hanging or going blank

## Hardware

- [Seeed Studio XIAO ESP32S3](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/#software-preparation)
- [Round Display for Seeed Studio XIAO](https://wiki.seeedstudio.com/get_start_round_display/)
  (GC9A01 driver, 240×240, 1.28")

## Data source

Aircraft data comes from [adsb.fi](https://adsb.fi)'s open data API
(`opendata.adsb.fi`), which is free to use for personal, non-commercial
purposes. Public endpoints are rate-limited to 1 request/second — this project
polls far below that limit. If you use this project, please credit adsb.fi and
link to https://adsb.fi as their terms request.

## Getting started

1. **Install the Arduino IDE** with ESP32 board support, and select the Seeed
   XIAO ESP32S3 as your board.
2. **Install libraries** via Library Manager (Sketch → Include Library →
   Manage Libraries):
   - `Seeed_GFX` — Seeed's fork of TFT_eSPI for this display. If stock
     `TFT_eSPI` is already installed, remove it first; the two conflict.
   - `ArduinoJson` (v7.x)
   - `WiFi.h`, `WiFiClientSecure.h`, `HTTPClient.h` ship with the ESP32 core —
     no separate install needed.
3. **Clone this repo** (or download it as a ZIP and extract).
4. **Set your WiFi credentials**: copy `secrets.h.example` to `secrets.h` and
   fill in your SSID/password.
5. **Set your home location**: copy `config.h.example` to `config.h` and set
   `CENTER_LAT`/`CENTER_LON` to your coordinates.

   Both `secrets.h` and `config.h` are gitignored — they hold your WiFi
   password and home location, so they're never committed.
6. Open `atc01.ino` in the Arduino IDE, select the correct board and port, and
   upload.

## Configuration reference (`config.h`)

| Constant | Default | Meaning |
|---|---|---|
| `CENTER_LAT` / `CENTER_LON` | — (yours) | Home coordinates the radar is centered on |
| `RADIUS_NM` | 25 | Query radius from adsb.fi, in nautical miles (max 250) |
| `POLL_INTERVAL_MS` | 15000 | How often to refetch aircraft data |
| `WIFI_CONNECT_TIMEOUT_MS` | 20000 | How long to try connecting before showing an error and retrying |
| `MAX_AIRCRAFT` | 32 | Max aircraft tracked/drawn per fetch |
| `RADAR_RADIUS_PX` | 110 | Radar plot radius in screen pixels |
| `HEADING_LINE_LEN_PX` | 8 | Length of each aircraft's heading-direction line |

## Architecture

See [CLAUDE.md](CLAUDE.md) for a full breakdown of the module structure and
state machine.

## License

MIT — see [LICENSE](LICENSE).
