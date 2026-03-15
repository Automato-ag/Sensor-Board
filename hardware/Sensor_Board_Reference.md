# Automato Sensor Board — Hardware Reference

## MCU

| Property | Value |
|---|---|
| Chip | ESP32-WROOM-32D |
| Clock | 240 MHz |
| Flash | 4 MB |
| RAM | 520 KB |
| WiFi | 802.11 b/g/n (2.4 GHz) |
| Logic Level | 3.3V — GPIO pins NOT 5V tolerant |

---

## Display

| Property | Value |
|---|---|
| Controller | ILI9341 |
| Size | 2.8" TFT SPI |
| Resolution | 320 × 240 |
| Interface | SPI (board package pins) |
| Backlight | LED_LCD (board package constant) |

---

## Onboard Sensors

| Device | Interface | GPIO | Function |
|---|---|---|---|
| DHT22 | 1-Wire | GPIO21 | Temperature + Relative Humidity |
| SHTC3 | I2C | SDA=GPIO21 / SCL=GPIO22 | Onboard temp/humidity — **not used** (firmware uses external DHT22) |

> Note: GPIO21 is also the I2C SDA pin. The SHTC3 onboard sensor shares this bus. Since firmware uses the external DHT22 on GPIO21, the I2C bus is idle.

---

## Shift Register (74HC595)

| Signal | GPIO | J4 Pin |
|---|---|---|
| Data | GPIO27 | 12 |
| Latch | GPIO32 | 11 |
| Clock | GPIO33 | 10 |

### Bit Assignments

| Bit | Output | Trigger |
|---|---|---|
| 7 (0b10000000) | HEAT | Temperature ≤ HEAT_ON_TEMP |
| 5 (0b00100000) | HUMID | Humidity ≤ HUMID_ON_RH |
| 3 (0b00001000) | LIGHT | Weather or manual schedule |

---

## Direct GPIO Outputs

| Output | GPIO | J4 Pin | Trigger |
|---|---|---|---|
| FAN | GPIO22 | 1 | Time cycle (+ forced ON when A/C is active) |
| A/C | GPIO26 | 13 | Temperature ≥ FAN_ON_TEMP |

---

## J4 Screw Terminal — Full Pinout

J4 is the 20-position Phoenix terminal block. It is the **only screw terminal** on the board.
J3 is a 7-pin header. J1 is USB-C. J2 is the JST LiPo battery connector.

| J4 Pin | Net / Label | GPIO | Notes |
|---|---|---|---|
| 1 | I2C_SCL | GPIO22 | **FAN output** — output-capable; I2C bus idle (SHTC3 unused) |
| 2 | I2C_SDA | GPIO21 | DHT22 data pin (in use) |
| 3 | TX | GPIO1 | UART TX — avoid |
| 4 | RX | GPIO3 | UART RX — avoid |
| 5 | GND | — | Ground |
| 6 | A7 | GPIO35 | INPUT ONLY — cannot drive output |
| 7 | A6 | GPIO34 | INPUT ONLY — cannot drive output |
| 8 | A1 | GPIO39 | INPUT ONLY — cannot drive output |
| 9 | A0 | GPIO36 | INPUT ONLY — cannot drive output |
| 10 | IO33 | GPIO33 | Shift register clock (in use) |
| 11 | IO32 | GPIO32 | Shift register latch (in use) |
| 12 | IO27 | GPIO27 | Shift register data (in use) |
| 13 | IO26 | GPIO26 | **A/C output** — direct GPIO (in use) |
| 14 | VBUS | — | USB 5V bus — passive, not firmware-controllable |
| 15 | 3V3 | — | 3.3V regulated output |
| 16 | 3V3 | — | 3.3V regulated output |
| 17 | GND | — | Ground |
| 18 | VBAT | — | Battery voltage |
| 19 | VIN | — | Unregulated input voltage |
| 20 | GND | — | Ground |

> ⚠️ GPIO34, 35, 36, and 39 are **input-only** on ESP32. They cannot be used to drive relay outputs.

---

## Power

| Rail | Details |
|---|---|
| Regulator | AP2112K-3.3 — 600mA LDO, fixed 3.3V output |
| GPIO output | 3.3V max |
| VBUS (J4 pin 14) | Raw USB 5V — suitable for relay coil supply, not GPIO-controllable |
| VBAT (J4 pin 18) | Battery voltage (LiPo via J2 JST connector) |

---

## Notes

- All GPIO outputs are 3.3V logic — use optoisolated relay modules
- VBUS (5V) is available at J4 pin 14 for relay coil power, but only when powered via USB
- The onboard SHTC3 sensor is not used by this firmware — DHT22 is the active sensor
- GPIO21 (DHT22 / I2C SDA) and GPIO22 (Fan / I2C SCL) share the I2C bus with SHTC3; since SHTC3 is unused the bus is idle and these pins are available for DHT22 and fan output respectively
