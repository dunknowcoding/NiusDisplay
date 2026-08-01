/*
 * esp32c3_oled_basic - the ESP32-C3 board with the 0.42" OLED.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * TWO THINGS ARE UNUSUAL ABOUT THIS PANEL, and both produce a display that
 * looks broken rather than one that reports an error.
 *
 * 1. IT IS 72x40, NOT 128x64. The SSD1306 die is 128x64 regardless; this glass
 *    exposes a 72x40 window that sits at COLUMN 28 inside that memory. Drive it
 *    as a 128x64 and the image lands 28 columns to the left with the right edge
 *    wrapped around -- the same class of fault as driving an SH1106 as an
 *    SSD1306, and from the same cause. ND_MOD_SSD1306_72X40_0IN42 carries the
 *    offset so the sketch never has to know.
 *
 * 2. THE I2C PINS ARE NOT DEFAULTS. From the board pinout:
 *
 *        SDA = GPIO5
 *        SCL = GPIO6
 *
 * Board: Tools -> Board -> ESP32C3 Dev Module
 *
 * 40 rows is exactly five SSD1306 pages, so no partial page arises. The buffer
 * is 72*40/8 = 360 octets, which is nothing on a C3 but would be a third of an
 * UNO's RAM -- worth noticing if this panel is ever used on a small part.
 */

#include <Wire.h>
#include <NiusDisplay.h>

#define OLED_SDA 5
#define OLED_SCL 6

NiusOLED oled(ND_MOD_SSD1306_72X40_0IN42, 0x3C);

void setup() {
  Serial.begin(115200);
  delay(200);               // the C3's USB-CDC needs a moment before it prints
  Serial.println();

  // Before begin(): the panel is probed there, and probing the wrong pins is
  // indistinguishable from a dead display.
  Wire.begin(OLED_SDA, OLED_SCL);

  if (!oled.begin()) {
    Serial.println(F("OLED not found."));
    Serial.println(F("Check SDA=GPIO5, SCL=GPIO6, address 0x3C."));
    while (1) delay(1000);
  }

  Serial.print(F("panel is "));
  Serial.print(oled.width());
  Serial.print('x');
  Serial.println(oled.height());   // expect 72x40, not 128x64

  oled.clear();
  oled.setTextSize(1);

  // 72 px at 6 px per glyph is 12 characters per line, and 40 px is five
  // 8-pixel rows. Anything wider is silently clipped, so the layout is chosen
  // to fit rather than trimmed afterwards.
  oled.setCursor(0, 0);
  oled.println(F("ESP32-C3"));
  oled.println(F("0.42 OLED"));
  oled.println(F("72x40"));

  // A border proves the offset is right: on a correct configuration it touches
  // all four edges. If column 28 were wrong the left or right edge would be
  // missing, which is far easier to see than shifted text.
  oled.drawRect(0, 0, oled.width(), oled.height(), NIUS_WHITE);

  oled.flush();
}

void loop() {
  static uint32_t last = 0;
  static uint8_t x = 1;

  if (millis() - last < 100) return;
  last = millis();

  // A single pixel sweeping the bottom row. Cheap, and it makes a stalled
  // I2C bus obvious at a glance.
  oled.fillRect(1, 32, oled.width() - 2, 6, NIUS_BLACK);
  oled.fillRect(x, 33, 4, 4, NIUS_WHITE);
  oled.flush();

  if (++x > oled.width() - 6) x = 1;
}
