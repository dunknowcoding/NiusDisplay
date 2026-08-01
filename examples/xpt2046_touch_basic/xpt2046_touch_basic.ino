/*
 * xpt2046_touch_basic - resistive touch on a shared SPI bus, with calibration.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * WIRING
 *   The touch controller SHARES the display's SCK and MOSI but has its own
 *   chip select. It also needs MISO, which a write-only display does not.
 *
 *   Signal   Arduino          Notes
 *   ------   --------------   -------------------------------------------
 *   SCK      13 (UNO)         shared with the display
 *   MOSI     11               shared
 *   MISO     12               touch only - the display never drives it
 *   T_CS      7               the touch chip select, NOT the display's
 *   T_IRQ     2               optional, but see below
 *
 * TWO THINGS THAT CATCH PEOPLE OUT
 *
 *   1. The touch controller runs at 2 MHz where the panel runs at 40. The
 *      library sets this per transaction, so nothing is needed from you. But
 *      if you write your own SPI code, leaving the bus at display speed makes
 *      the coordinates jitter wildly and looks like a calibration fault
 *      rather than a clock one.
 *
 *   2. A resistive panel MUST be calibrated. It reports raw ADC counts whose
 *      meaning depends on the resistive film, so there is no fixed mapping to
 *      pixels. Until you calibrate, read() returns false rather than handing
 *      back plausible nonsense.
 *
 * Provide T_IRQ if you can: without it, every check for a touch costs an SPI
 * transaction on the bus the display is also using.
 */

#include <NiusDisplay.h>

#define TFT_CS   10
#define TFT_DC    9
#define TFT_RST   8
#define TCH_CS    7
#define TCH_IRQ   2

NiusTFT   tft(ND_MOD_ILI9341_240X320_2IN4, TFT_CS, TFT_DC, TFT_RST);
NiusTouch touch(TCH_CS, TCH_IRQ, true);      // true = resistive

// Calibration targets, inset from the corners because touching an exact
// corner is unreliable on a resistive panel.
static nd_coord cx1, cy1, cx2, cy2;

static void crosshair(nd_coord x, nd_coord y, nd_color c) {
  tft.drawFastHLine((nd_coord)(x - 8), y, 17, c);
  tft.drawFastVLine(x, (nd_coord)(y - 8), 17, c);
  tft.drawCircle(x, y, 4, c);
}

// Wait for a touch, let it settle, sample, then wait for release.
static void waitRaw(uint16_t *rx, uint16_t *ry) {
  while (!touch.readRaw(rx, ry)) delay(10);
  delay(120);                                 // let the finger settle
  touch.readRaw(rx, ry);
  while (touch.readRaw(rx, ry)) delay(10);    // and wait for release
}

static void runCalibration() {
  uint16_t rx1, ry1, rx2, ry2;

  tft.fillScreen(NIUS_BLACK);
  tft.setTextColor(NIUS_WHITE);
  tft.setCursor(10, 10);
  tft.println(F("Touch each crosshair"));

  crosshair(cx1, cy1, NIUS_RED);
  waitRaw(&rx1, &ry1);
  crosshair(cx1, cy1, NIUS_BLACK);

  crosshair(cx2, cy2, NIUS_RED);
  waitRaw(&rx2, &ry2);
  crosshair(cx2, cy2, NIUS_BLACK);

  // Returns false when the two readings are too close to extrapolate from:
  // usually the same spot tapped twice, or a panel that is not responding.
  if (!touch.calibrate(cx1, cy1, rx1, ry1, cx2, cy2, rx2, ry2)) {
    tft.setCursor(10, 40);
    tft.setTextColor(NIUS_RED);
    tft.println(F("Calibration failed"));
    tft.println(F("Points too close"));
    while (1) delay(1000);
  }

  Serial.print(F("calibrated: raw x "));
  Serial.print(touch.raw()->calib.raw_x_min);
  Serial.print(F(".."));
  Serial.println(touch.raw()->calib.raw_x_max);
}

void setup() {
  Serial.begin(115200);

  if (!tft.begin()) {
    Serial.println(F("display init failed"));
    while (1) delay(1000);
  }
  if (!touch.begin(&tft)) {
    Serial.println(F("touch init failed"));
    while (1) delay(1000);
  }

  cx1 = (nd_coord)(tft.width() / 8);
  cy1 = (nd_coord)(tft.height() / 8);
  cx2 = (nd_coord)(tft.width() - tft.width() / 8);
  cy2 = (nd_coord)(tft.height() - tft.height() / 8);

  // If the touch film is mounted rotated relative to the glass - common, and
  // a property of the assembled module rather than either chip - the axes
  // come back exchanged. Uncomment if your touches land transposed.
  // touch.setSwapXY(true);

  if (touch.needsCalibration()) runCalibration();

  tft.fillScreen(NIUS_BLACK);
  tft.setTextColor(NIUS_CYAN);
  tft.setCursor(10, 10);
  tft.println(F("Draw on the screen"));
}

void loop() {
  // With T_IRQ wired this costs a pin read; without it, an SPI transaction.
  if (!touch.pending()) return;

  nd_coord x, y;
  if (touch.read(&x, &y)) {
    tft.fillCircle(x, y, 3, NIUS_YELLOW);
  }
}
