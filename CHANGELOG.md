# Changelog

All notable changes to Sensor Board firmware are documented here.

---

## v16 — A/C Forces Fan On

- A/C running now always forces fan on regardless of time cycle
- Fan pin driven by `(Ac || Fa)` — single `digitalWrite` after both states resolved
- Fan cycle state (`Fa`) still tracked independently; resumes normal cycle when A/C turns off

## v15 — Fan Moved to Direct GPIO

- Fan removed from shift register entirely
- Fan assigned to **GPIO22 (J4 pin 1)** — direct `digitalWrite`, same pattern as A/C pin
- Shift register now handles HEAT, HUMID, and LIGHT only
- `Fan_Pin = 22` and `AC_Pin = 26` defined as named constants
- J4 screw terminal reference table added to `config.h`

## v14 — Fan and A/C Separated

- Fan and A/C split into fully independent outputs
- **Fan**: time-cycle based (`FAN_ON_DURATION_MIN` on, rest of `FAN_CYCLE_MIN` off), shift register
- **A/C**: temperature triggered only, direct GPIO26 output, no shift register involvement
- Both displayed as separate status pill rows on TFT
- Added `FAN_ON_DURATION_MIN` and `FAN_CYCLE_MIN` to `config.h`
- Added `Ac` state variable; A/C pill reads `Ac` not `digitalRead(AC_Pin)`

## v13 — Garden Strip Added

- Garden strip visualization added from v5, draws once at boot into y=174–217
- Humidity label and value shifted up 24px to make room
- Vertical divider shortened to stop above garden strip
- Built on v9 plain-panel display base (no bordered boxes)

## v9 — Working Baseline

- Plain panel display layout (no bordered boxes)
- ZIP-code based automatic timezone resolution — resolves to lat/lon and IANA timezone at first boot, cached in flash
- NTP time sync via `pool.ntp.org`
- DHT22 temperature and humidity on GPIO21
- Shift register (74HC595) relay control — HEAT, FAN, A/C, HUMID, LIGHT
- TFT display: temperature, humidity, time, and output status pills
