# Relay Wiring Guide

## Overview

All Sensor Board GPIO outputs are **3.3V logic**. Relay modules must be selected and wired carefully to avoid GPIO damage from back-EMF and voltage incompatibility.

---

## The Problem With Direct Relay Wiring

Connecting a relay coil directly to a GPIO pin will eventually damage or destroy the ESP32:

- **Back-EMF** — when a relay coil de-energizes it generates a reverse voltage spike. Without proper isolation this spike travels back to the GPIO pin, which is only tolerant to 3.3V
- **Coil current** — most relay coils require 100–200mA; ESP32 GPIO pins are rated for a maximum of 40mA source/sink
- **Voltage mismatch** — 5V relay coils will not energize reliably on 3.3V supply

---

## Recommended Solution — Solid State Relay (SSR)

For most Sensor Board applications, a **Solid State Relay (SSR)** is the best choice:

| Property | Value |
|---|---|
| Recommended part | Fotek SSR-40DA (or equivalent 40A DC-controlled AC SSR) |
| Control input | 3–32V DC — 3.3V GPIO drives it directly |
| Load rating | 40A at 24–380VAC |
| Back-EMF | None — no coil |
| Mechanical wear | None — no moving contacts |

### SSR Wiring

```
Sensor Board J4
  GPIO22 (pin 1)  ──► SSR DC+ (control input)
  GND    (pin 5)  ──► SSR DC- (control ground)

SSR AC side
  AC Line ──► SSR Load terminal 1
  SSR Load terminal 2 ──► Device
  AC Neutral ──► Device (return)
```

No separate 5V supply needed. The GPIO pin drives the SSR directly.

---

## Mechanical Relay Option — Requirements

If a mechanical relay is required, the module **must** meet all of the following:

| Requirement | Why |
|---|---|
| Optocoupler isolation | Prevents back-EMF from reaching GPIO |
| Separate JD-VCC / coil supply pin | Allows 5V coil power independent of 3.3V logic |
| Confirmed 3.3V logic trigger | Not all "5V relay modules" trigger reliably at 3.3V |
| 20A+ contact rating | For fan and A/C loads |

### Mechanical Relay Wiring

```
Sensor Board J4
  GPIO22 or GPIO26  ──► Relay module IN pin (signal)
  3V3 (pin 15)      ──► Relay module VCC (optocoupler side)
  GND (pin 5)       ──► Relay module GND
  VBUS (pin 14)     ──► Relay module JD-VCC (coil supply — USB power only)

  ⚠️  Remove the JD-VCC jumper on the relay module before wiring this way.
      Leaving the jumper in defeats the optoisolation.
```

> ⚠️ VBUS (J4 pin 14) is only present when the board is powered via USB. If running on battery, VBUS is absent and relay coils will not energize. Use an external 5V supply to JD-VCC if battery operation is required.

---

## Known Incompatible Approach

**Do not wire the Beefcake Relay (SparkFun KIT-13815) directly to GPIO:**

- The Beefcake requires 5V on VCC for the coil — VBUS can supply this
- The transistor base (CTRL pin) can be driven from 3.3V GPIO
- However, the relay generates back-EMF spikes that exceed 3.3V and will degrade GPIO pins over multiple switching cycles, even with the onboard flyback diode
- Fix: add a 470Ω–1kΩ series resistor on the CTRL line, or replace with an SSR

---

## J4 Power Pins Reference

| J4 Pin | Rail | Notes |
|---|---|---|
| 14 | VBUS | USB 5V — relay coil supply when on USB power |
| 15, 16 | 3V3 | 3.3V regulated — optocoupler/logic supply |
| 5, 17, 20 | GND | Ground |
| 18 | VBAT | LiPo battery voltage — not 5V regulated |
