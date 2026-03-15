#pragma once

// =============================================================================
//  AUTOMATO -- user configuration  (v15)
//  This is the only file you need to edit for normal use.
// =============================================================================


// -----------------------------------------------------------------------------
//  WiFi credentials
// -----------------------------------------------------------------------------
const char* ssid     = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";


// -----------------------------------------------------------------------------
//  Location
//  Enter your ZIP code. At first boot the firmware resolves it to
//  lat/lon and IANA timezone automatically, then caches both in flash.
//  No manual lat/lon or timezone offset needed.
//  US ZIP codes only.
// -----------------------------------------------------------------------------
#define LOCATION_ZIP  "10001"    // replace with your ZIP code


// -----------------------------------------------------------------------------
//  HEAT
//  ON  when temperature <= HEAT_ON_TEMP  (deg F)
//  OFF when temperature >  HEAT_OFF_TEMP (deg F)
// -----------------------------------------------------------------------------
#define HEAT_ON_TEMP   70
#define HEAT_OFF_TEMP  75


// -----------------------------------------------------------------------------
//  FAN -- time-based cycle, fully independent of temperature
//
//  Every FAN_CYCLE_MIN minutes, the fan runs for FAN_ON_DURATION_MIN minutes,
//  then rests for the remainder of the cycle.
//  Example: ON=15, CYCLE=60 -> fan runs 15 min every hour.
// -----------------------------------------------------------------------------
#define FAN_ON_DURATION_MIN  15   // minutes fan stays ON each cycle
#define FAN_CYCLE_MIN        60   // total cycle length in minutes


// -----------------------------------------------------------------------------
//  A/C -- temperature triggered, controls pin 26 directly
//
//  Turns ON  when temperature >= FAN_ON_TEMP   (deg F)
//  Turns OFF when temperature <  FAN_OFF_TEMP  (deg F)
// -----------------------------------------------------------------------------
#define FAN_ON_TEMP   83   // deg F -- A/C turns ON at or above this
#define FAN_OFF_TEMP  76   // deg F -- A/C turns OFF below this


// -----------------------------------------------------------------------------
//  HUMIDITY
//  ON  when humidity <= HUMID_ON_RH  (% RH)
//  OFF when humidity >  HUMID_OFF_RH (% RH)
// -----------------------------------------------------------------------------
#define HUMID_ON_RH   70
#define HUMID_OFF_RH  90


// -----------------------------------------------------------------------------
//  LIGHT -- uncomment exactly one mode
// -----------------------------------------------------------------------------
#define LIGHT_MODE_WEATHER
// #define LIGHT_MODE_MANUAL

// Manual / fallback hours (24-hour clock)
#define LIGHT_ON_HOUR    7
#define LIGHT_ON_MIN     0
#define LIGHT_OFF_HOUR  20
#define LIGHT_OFF_MIN    0

// Lights forced OFF above this temperature (deg F)
#define LIGHT_OFF_TEMP  85


// -----------------------------------------------------------------------------
//  NTP
// -----------------------------------------------------------------------------
const char* ntpServer   = "pool.ntp.org";
const int   WIFI_TIMEOUT_MS = 15000;


// =============================================================================
//  AUTOMATO SENSOR BOARD -- J4 Screw Terminal Reference
//  J4 is the 20-position Phoenix terminal block (the only screw terminal).
//  J3 is a 7-pin header. J1 is USB-C. J2 is JST LiPo.
//
//  J4 Pin  Net / Label    GPIO       Notes
//  ------  -------------  ---------  -----------------------------------------
//    1     I2C_SCL        GPIO22     Output-capable. FAN_Pin. I2C bus idle
//                                    since firmware uses external DHT22 not
//                                    the onboard SHTC3 sensor.
//    2     I2C_SDA        GPIO21     DHT22 data pin (in use)
//    3     TX             GPIO1      UART TX -- avoid
//    4     RX             GPIO3      UART RX -- avoid
//    5     GND            --         Ground
//    6     A7             GPIO35     INPUT ONLY -- cannot drive output
//    7     A6             GPIO34     INPUT ONLY -- cannot drive output
//    8     A1             GPIO39     INPUT ONLY -- cannot drive output
//    9     A0             GPIO36     INPUT ONLY -- cannot drive output
//   10     IO33           GPIO33     Shift register clock (in use)
//   11     IO32           GPIO32     Shift register latch (in use)
//   12     IO27           GPIO27     Shift register data  (in use)
//   13     IO26           GPIO26     AC_Pin direct output (in use)
//   14     VBUS           --         USB 5V bus voltage
//   15     3V3            --         3.3V regulated output
//   16     3V3            --         3.3V regulated output
//   17     GND            --         Ground
//   18     VBAT           --         Battery voltage
//   19     VIN            --         Unregulated input voltage
//   20     GND            --         Ground
// =============================================================================
