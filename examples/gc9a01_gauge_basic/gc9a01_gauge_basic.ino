/*
 * gc9a01_gauge_basic - a round dial on the 1.28" GC9A01.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * WIRING (SPI)
 *   Panel   Arduino
 *   -----   ----------------------------------------------------------
 *   VCC     3.3V   <- NOT 5V
 *   GND     GND
 *   SCL     hardware SCK   (UNO 13, ESP32 18, Pico 18)
 *   SDA     hardware MOSI  (UNO 11, ESP32 23, Pico 19)
 *   CS      pin 10
 *   DC      pin  9
 *   RST     pin  8
 *   BL      3.3V
 *
 * THE ONE THING TO KNOW ABOUT ROUND PANELS
 *   The framebuffer is SQUARE, 240x240. The glass is a circle of radius 120.
 *   Pixels in the corners are real addresses that the controller accepts --
 *   they are simply not behind glass, so they vanish.
 *
 *   Keep anything you want seen inside a circle of radius 120 centred on
 *   (120, 120). nd_gc9a01_visible(x, y) will tell you.
 */

#include <NiusDisplay.h>

#define CS_PIN   10
#define DC_PIN    9
#define RST_PIN   8

NiusTFT tft(ND_MOD_GC9A01_240X240_1IN28, CS_PIN, DC_PIN, RST_PIN);

static const nd_coord CX = 120;    // centre
static const nd_coord CY = 120;
static const nd_coord R  = 118;    // just inside the glass

// Integer sine and cosine, scaled by 1024. A lookup table over one quadrant
// costs 91 ints of flash and needs no floating point, so this runs on an UNO
// exactly as it does on an ESP32.
static int16_t sin1024(int deg) {
  static const int16_t Q[91] = {
       0,  18,  36,  54,  71,  89, 107, 125, 143, 160,
     178, 195, 213, 230, 248, 265, 282, 299, 316, 333,
     350, 367, 384, 400, 416, 433, 449, 465, 481, 496,
     512, 527, 543, 558, 573, 587, 602, 616, 630, 644,
     658, 672, 685, 698, 711, 724, 737, 749, 761, 773,
     784, 796, 807, 818, 828, 839, 849, 859, 868, 878,
     887, 896, 904, 912, 920, 928, 935, 942, 949, 955,
     961, 967, 973, 978, 983, 987, 991, 995, 999, 1002,
    1005, 1008, 1010, 1012, 1014, 1015, 1016, 1017, 1018, 1018,
    1024
  };
  deg = ((deg % 360) + 360) % 360;
  if (deg <= 90)  return Q[deg];
  if (deg <= 180) return Q[180 - deg];
  if (deg <= 270) return (int16_t)-Q[deg - 180];
  return (int16_t)-Q[360 - deg];
}
static int16_t cos1024(int deg) { return sin1024(deg + 90); }

// A point on the dial. Angle 0 is straight up, increasing clockwise, which is
// how a gauge is read.
static void polar(int deg, nd_coord radius, nd_coord *x, nd_coord *y) {
  *x = (nd_coord)(CX + ((int32_t)sin1024(deg) * radius) / 1024);
  *y = (nd_coord)(CY - ((int32_t)cos1024(deg) * radius) / 1024);
}

static void drawDial() {
  tft.fillScreen(NIUS_BLACK);
  tft.drawCircle(CX, CY, R, NIUS_RGB(60, 60, 70));

  // Ticks every 30 degrees, longer at the quarters.
  for (int deg = 0; deg < 360; deg += 30) {
    nd_coord x0, y0, x1, y1;
    bool major = (deg % 90) == 0;
    polar(deg, (nd_coord)(R - (major ? 18 : 10)), &x0, &y0);
    polar(deg, (nd_coord)(R - 2), &x1, &y1);
    tft.drawLine(x0, y0, x1, y1, major ? NIUS_WHITE : NIUS_RGB(90, 90, 100));
  }
}

static void drawNeedle(int deg, nd_color c) {
  nd_coord tipX, tipY, lX, lY, rX, rY;
  polar(deg, (nd_coord)(R - 28), &tipX, &tipY);
  polar(deg + 120, 12, &lX, &lY);
  polar(deg - 120, 12, &rX, &rY);
  tft.fillTriangle(tipX, tipY, lX, lY, rX, rY, c);
  tft.fillCircle(CX, CY, 10, NIUS_RGB(200, 200, 210));
}

void setup() {
  Serial.begin(115200);

  if (!tft.begin()) {
    Serial.println(F("display init failed - check module id and wiring"));
    while (1) delay(1000);
  }

  drawDial();

  // Centre the label. Text placed at a "comfortable" margin like (30, 30)
  // would fall OUTSIDE the glass on a round panel: 90^2 + 90^2 is greater
  // than 120^2. Centring keeps it safe.
  const char *title = "RPM";
  tft.setTextSize(2);
  tft.setTextColor(NIUS_RGB(120, 200, 255));
  tft.setCursor((nd_coord)(CX - tft.textWidth(title) / 2), (nd_coord)(CY + 40));
  tft.print(title);
}

void loop() {
  static int deg = 0;
  static int prev = -1;

  // Erase the old needle by redrawing it in the background colour, rather
  // than clearing the whole screen: on a DIRECT-mode panel a full clear is
  // 115200 bytes over SPI every frame.
  if (prev >= 0) drawNeedle(prev, NIUS_BLACK);

  drawDial();
  drawNeedle(deg, NIUS_RED);

  prev = deg;
  deg = (deg + 6) % 360;
  delay(40);
}
