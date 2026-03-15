#pragma once

// =============================================================================
//  AUTOMATO — display configuration (advanced)
//  You do not need to edit this file for normal use.
//  Colours, layout geometry, and hardware pin assignments live here.
// =============================================================================

// -- Colours (RGB565) ---------------------------------------------------------
#define COL_BG          0x0000
#define COL_CAUTION_YEL 0xFFE0
#define COL_CAUTION_BLK 0x1082
#define COL_DIVIDER     0x4228
#define COL_LABEL       0x07FF
#define COL_VALUE       0xFFFF
#define COL_RED         0xF800
#define COL_ON_BG       0x07E0
#define COL_ON_FG       0x0000
#define COL_OFF_BG      0x2104
#define COL_OFF_FG      0x8410
#define COL_TEMP_COLD   0x001F
#define COL_TEMP_OK     0x07E0
#define COL_TEMP_HOT    0xF800
#define COL_HUM_LOW     0xFD20
#define COL_HUM_OK      0x07FF

// -- Screen -------------------------------------------------------------------
#define SCR_W        320
#define SCR_H        240
#define HEADER_H      28
#define FOOTER_H      22
#define DIVIDER_X    155
#define CONTENT_TOP  (HEADER_H + 4)
#define BADGE_RADIUS   4

// -- Right panel --------------------------------------------------------------
#define RPANEL_LBL_X  163
#define RPANEL_PILL_X 246
#define ROW_HEAT       50
#define ROW_FAN        80
#define ROW_HUMID     110
#define ROW_LIGHT     140
#define ROW_AC        170
#define PILL_W         44
#define PILL_H         15

// -- Left panel ---------------------------------------------------------------
#define TEMP_VAL_X     8
#define TEMP_VAL_Y    60
#define HUM_VAL_X      8
#define HUM_VAL_Y    128
#define TEMP_BAR_MIN  40
#define TEMP_BAR_MAX 110

// -- AUTOMATO title badge -----------------------------------------------------
#define AUTO_BOX_X    5
#define AUTO_BOX_Y    4
#define AUTO_BOX_W  108
#define AUTO_BOX_H   20
#define AUTO_TEXT_X  (AUTO_BOX_X + (AUTO_BOX_W - 96) / 2)
#define AUTO_TEXT_Y  (AUTO_BOX_Y + AUTO_BOX_H / 2 + 6)

// -- WiFi badge ---------------------------------------------------------------
#define WIFI_BOX_W   30
#define WIFI_BOX_H   20
#define WIFI_BOX_X   (SCR_W - WIFI_BOX_W - 5)
#define WIFI_BOX_Y   (SCR_H - FOOTER_H + 1)
#define WIFI_CX      (WIFI_BOX_X + WIFI_BOX_W / 2)
#define WIFI_CY      (WIFI_BOX_Y + WIFI_BOX_H / 2 + 2)

// -- Caution stripe -----------------------------------------------------------
#define CAUTION_STRIPE_PITCH  20
#define CAUTION_STRIPE_WIDTH  10
