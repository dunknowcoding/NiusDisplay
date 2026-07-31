/*
 * ssd1306_text_basic - text on a monochrome OLED over I2C.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * WIRING (I2C — four wires)
 *   Panel   Arduino
 *   -----   ----------------------------------------------------------
 *   VCC     3.3V or 5V   (most of these boards accept either)
 *   GND     GND
 *   SCL     UNO A5 · ESP32 22 · Pico 5
 *   SDA     UNO A4 · ESP32 21 · Pico 4
 *
 * IS IT AN SSD1306 OR AN SH1106?
 *   They are sold as the same thing and look identical. The difference shows
 *   up only once it is running:
 *
 *     Image sits 2 px across, with a band of noise down one edge
 *       -> it is an SH1106. Change MODULE to ND_MOD_SH1106_128X64_1IN3.
 *
 *   As a rule of thumb the 0.96" boards are SSD1306 and the 1.3" boards are
 *   SH1106, but that is a tendency, not a guarantee. Trying the other one
 *   costs nothing.
 *
 * I2C ADDRESS
 *   Nearly always 0x3C. A few boards are 0x3D — usually selectable by a
 *   solder blob on the back.
 *
 * A WORD ABOUT RAM
 *   A monochrome OLED has no random access, so unlike a colour TFT it cannot
 *   be driven without a buffer. NiusOLED carries a 1024-octet one, which on an
 *   UNO is HALF the available RAM: this sketch uses 81% of it and the IDE will
 *   warn about low memory. It works, but there is little room left for your
 *   own data.
 *
 *   If you need that RAM back, drive the panel through the portable C API in
 *   ND_RENDER_PAGE mode: one 8-row band is 128 octets instead of 1024, at the
 *   cost of redrawing the scene once per band. See docs/API.md.
 */

#include <NiusDisplay.h>

#define MODULE  ND_MOD_SSD1306_128X64_0IN96   // or ND_MOD_SH1106_128X64_1IN3
#define ADDRESS 0x3C

NiusOLED oled(MODULE, ADDRESS);

void setup() {
  Serial.begin(115200);

  if (!oled.begin()) {
    Serial.println(F("OLED init failed - check wiring and I2C address"));
    while (1) delay(1000);
  }

  oled.clear();

  oled.setTextColor(NIUS_WHITE);
  oled.setTextSize(2);
  oled.setCursor(0, 0);
  oled.println(F("Hello"));

  oled.setTextSize(1);
  oled.setCursor(0, 20);
  oled.println(F("NiusDisplay"));

  oled.drawRect(0, 34, 128, 14, NIUS_WHITE);
  oled.setCursor(4, 38);
  oled.print(F("1bpp, 128x64"));

  // Nothing reaches the glass until this call. A monochrome OLED has no
  // random access, so drawing goes to a buffer and is pushed page by page.
  oled.flush();
}

void loop() {
  // A counter, redrawn once a second. Only the changed area is cleared, so
  // the rest of the screen is left alone.
  static uint16_t n = 0;

  oled.fillRect(0, 52, 128, 12, NIUS_BLACK);
  oled.setCursor(0, 54);
  oled.print(F("count: "));
  oled.print(n++);
  oled.flush();

  delay(1000);
}
