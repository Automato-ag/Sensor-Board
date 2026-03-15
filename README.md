# Sensor Board — Automato Ag

Firmware and documentation for the **Automato Sensor Board**, an ESP32-WROOM-32D based agricultural monitoring node with TFT display, DHT22 temperature/humidity sensing, shift-register relay control, and direct GPIO outputs for fan and A/C.

---

## Hardware

| Component | Details |
|---|---|
| MCU | ESP32-WROOM-32D, 240 MHz, 4 MB Flash |
| Display | ILI9341 2.8" TFT SPI, 320×240 |
| Temp/Humidity | DHT22 — GPIO21 |
| Shift Register | 74HC595 — Data IO27, Latch IO32, Clock IO33 |
| Fan Output | GPIO22 (J4 pin 1) — direct digital output |
| A/C Output | GPIO26 (J4 pin 13) — direct digital output |
| Logic Level | 3.3V only — GPIO pins not 5V tolerant |

See [`hardware/Sensor_Board_Reference.md`](hardware/Sensor_Board_Reference.md) for full J4 screw terminal pinout and hardware notes.

---

## Firmware

### Current Version

| Sketch | Version | Description |
|---|---|---|
| [`SensorBoard_v16`](firmware/SensorBoard_v16/) | v16 | Display + DHT22 + shift register + fan/AC direct GPIO |

### Required Libraries

Install all of the following via **Arduino Library Manager**:

- `DHT sensor library` *(by Adafruit)*
- `Adafruit Unified Sensor` *(installed automatically as dependency)*
- `TFT_eSPI` *(by Bodmer)*
- `ArduinoJson`
- `Timezone` *(by Jack Christensen)*

### Board Package

Install the **Automato board package** in Arduino IDE:

> Boards Manager URL: `https://github.com/InterstitialTech/automato-arduino/releases/download/v0.1.2/package_automato_index.json`

Target board: **Automato Sensor Board**

### Quick Setup

1. Open `firmware/SensorBoard_v16/SensorBoard_v16.ino` in Arduino IDE
2. Edit `config.h` — set your WiFi credentials and ZIP code
3. Select **Automato Sensor Board** and the correct port
4. Click **Upload**
5. The board will connect to WiFi, resolve your timezone from your ZIP code, and begin displaying sensor data

---

## Features

### TFT Display
- Left panel: temperature and humidity with color-coded status
- Right panel: HEAT, FAN, A/C, HUMID, LIGHT status pills (ON/OFF)
- Bottom strip: garden/soil zone visualization
- Plain panel layout — no bordered boxes

### Climate Control
- **HEAT** — temperature triggered, shift register output
- **FAN** — time-cycle based (on for `FAN_ON_DURATION_MIN` per `FAN_CYCLE_MIN` cycle), direct GPIO22 output. Always ON when A/C is running
- **A/C** — temperature triggered, direct GPIO26 output, independent of shift register
- **HUMIDITY** — RH triggered, shift register output
- **LIGHT** — weather-based or manual schedule, shift register output

### Relay Outputs

| Output | Pin | Control Method | Trigger |
|---|---|---|---|
| HEAT | Shift register bit 7 | 74HC595 | Temperature threshold |
| FAN | GPIO22 (J4 pin 1) | Direct digitalWrite | Time cycle + A/C override |
| A/C | GPIO26 (J4 pin 13) | Direct digitalWrite | Temperature threshold |
| HUMID | Shift register bit 5 | 74HC595 | Humidity threshold |
| LIGHT | Shift register bit 3 | 74HC595 | Weather/schedule |

> ⚠️ All GPIO outputs are 3.3V logic. Use an optoisolated relay module with separate 5V coil supply. Do not connect relay coil power directly to GPIO pins. See [`docs/RelayWiring.md`](docs/RelayWiring.md) for wiring guidance.

### Timezone / NTP
- ZIP code entered in `config.h`
- At first boot, firmware resolves ZIP to lat/lon and IANA timezone automatically via API, then caches both in flash
- No manual UTC offset or timezone string needed

---

## Configuration

All user-facing settings live in `config.h`. This is the only file most users need to edit.

```cpp
// WiFi
const char* ssid     = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

// Location (US ZIP codes only)
#define LOCATION_ZIP  "10001"

// Heat thresholds (°F)
#define HEAT_ON_TEMP   70
#define HEAT_OFF_TEMP  75

// Fan cycle
#define FAN_ON_DURATION_MIN  15   // minutes ON per cycle
#define FAN_CYCLE_MIN        60   // total cycle length

// A/C thresholds (°F)
#define FAN_ON_TEMP   83
#define FAN_OFF_TEMP  76

// Humidity thresholds (% RH)
#define HUMID_ON_RH   70
#define HUMID_OFF_RH  90

// Light mode
#define LIGHT_MODE_WEATHER    // or LIGHT_MODE_MANUAL
```

---

## Repository Structure

```
Sensor-Board/
├── README.md
├── CHANGELOG.md
├── .gitignore
├── LICENSE
├── firmware/
│   └── SensorBoard_v16/
│       ├── SensorBoard_v16.ino
│       ├── config.h
│       └── display_config.h
├── hardware/
│   └── Sensor_Board_Reference.md
└── docs/
    ├── QuickStart.md
    └── RelayWiring.md
```

---

## Roadmap

| Feature | Status |
|---|---|
| DHT22 temp/humidity + TFT display | ✅ Complete |
| Shift register relay control (HEAT, HUMID, LIGHT) | ✅ Complete |
| Fan time-cycle control — direct GPIO | ✅ Complete |
| A/C temperature control — direct GPIO | ✅ Complete |
| A/C forces fan on | ✅ Complete |
| ZIP-based automatic timezone resolution | ✅ Complete |
| Garden strip visualization | ✅ Complete |
| Web dashboard / remote monitoring | Planned |
| MQTT / Home Assistant integration | Planned |
| OTA firmware updates | Planned |

---

## License

MIT License — see [LICENSE](LICENSE) for details.

---

*Automato Ag — [automato.ag](https://automato.ag)*
