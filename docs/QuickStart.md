# Quick Start Guide

## What You Need

- Automato Sensor Board
- USB-C cable
- DHT22 sensor wired to GPIO21 (J4 pin 2)
- A 2.4 GHz WiFi network (WPA2)
- Arduino IDE 2.x
- The Automato board package installed

---

## Step 1 — Install the Board Package

Open Arduino IDE → **File → Preferences** and add this URL to Additional Boards Manager URLs:

```
https://github.com/InterstitialTech/automato-arduino/releases/download/v0.1.2/package_automato_index.json
```

Then open **Tools → Board → Boards Manager**, search for **Automato**, and install.

Target board: **Automato Sensor Board**

---

## Step 2 — Install Libraries

Open Arduino IDE → **Tools → Manage Libraries** and install:

- `DHT sensor library` *(by Adafruit)*
- `TFT_eSPI` *(by Bodmer)*
- `ArduinoJson`
- `Timezone` *(by Jack Christensen)*

Accept all dependency installs (Adafruit Unified Sensor, Adafruit BusIO).

---

## Step 3 — Configure WiFi and Location

Open `firmware/SensorBoard_v16/config.h` and edit:

```cpp
const char* ssid     = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

#define LOCATION_ZIP  "10001"    // replace with your ZIP code
```

> ⚠️ Never commit real credentials to GitHub. Add `config_local.h` to `.gitignore` if you want to keep credentials out of your sketch.

---

## Step 4 — Upload

1. Connect the Sensor Board via USB-C
2. Select **Automato Sensor Board** in Arduino IDE
3. Open `firmware/SensorBoard_v16/SensorBoard_v16.ino`
4. Click **Upload**
5. Open **Serial Monitor** at **115200 baud**
6. Press the **RESET** button on the board

On first boot the board will:
- Connect to WiFi
- Resolve your ZIP code to lat/lon and IANA timezone via API
- Cache timezone in flash (subsequent boots skip this step)
- Begin reading DHT22 and displaying sensor data on the TFT

---

## Step 5 — Wire Relay Outputs

All outputs are 3.3V logic. Use optoisolated relay modules with a separate 5V supply.

| Output | J4 Pin | GPIO | Notes |
|---|---|---|---|
| FAN | 1 | GPIO22 | Time cycle; always ON when A/C is active |
| A/C | 13 | GPIO26 | Temperature triggered |
| HEAT | 12 | GPIO27 | Shift register — temperature triggered |
| HUMID | 12 | GPIO27 | Shift register — humidity triggered |
| LIGHT | 12 | GPIO27 | Shift register — weather/schedule |
| 5V (coil power) | 14 | VBUS | USB 5V only — not available on battery |
| GND | 5, 17, 20 | — | Ground |

See [`docs/RelayWiring.md`](RelayWiring.md) for full relay wiring guidance including SSR recommendations.

---

## Troubleshooting

| Problem | Fix |
|---|---|
| WiFi won't connect | Check SSID/password in `config.h`. Must be 2.4 GHz. |
| Display stays blank | Check board package selection — must be Automato Sensor Board |
| Timezone never resolves | Check WiFi connection; ZIP code must be US format |
| DHT22 reads NaN | Check wiring — data wire to J4 pin 2 (GPIO21), pull-up resistor recommended |
| Relay not switching | Confirm relay module accepts 3.3V logic; confirm 5V coil supply connected to VBUS (J4 pin 14) |
| Relay stops working after several cycles | Back-EMF damage to GPIO — switch to optoisolated relay module. See [`docs/RelayWiring.md`](RelayWiring.md) |
