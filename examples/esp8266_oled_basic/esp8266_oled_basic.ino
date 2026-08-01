/*
 * esp8266_oled_basic - the NodeMCU board with the 0.96" OLED soldered on.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * THE ONLY THING THAT MATTERS ON THIS BOARD: the I2C pins are NOT the NodeMCU
 * defaults. Wire.begin() with no arguments uses D1/GPIO5 for SCL and D2/GPIO4
 * for SDA, and on this board the OLED is wired to
 *
 *     SDA = D6 = GPIO14
 *     SCL = D5 = GPIO12
 *
 * so the default initialisation finds nothing at all. The screen stays black,
 * begin() reports failure if you check it, and there is no other symptom. It
 * is printed on the silkscreen next to the display for exactly this reason.
 *
 * Board:  Tools -> Board -> NodeMCU 1.0 (ESP-12E Module)
 * Panel:  SSD1306 128x64, I2C address 0x3C
 */

#include <Wire.h>
#include <NiusDisplay.h>

// From the board's own silkscreen. Not the NodeMCU defaults.
#define OLED_SDA 14   // D6
#define OLED_SCL 12   // D5

NiusOLED oled(ND_MOD_SSD1306_128X64_0IN96, 0x3C);

void setup() {
  Serial.begin(115200);
  Serial.println();

  // Must come BEFORE oled.begin(): the panel is probed during begin(), and
  // probing the wrong pins is the whole failure mode this example exists to
  // avoid.
  Wire.begin(OLED_SDA, OLED_SCL);

  if (!oled.begin()) {
    Serial.println(F("OLED not found."));
    Serial.println(F("Check SDA=GPIO14 (D6) and SCL=GPIO12 (D5), and that the"));
    Serial.println(F("address is 0x3C - a few of these boards use 0x3D."));
    while (1) delay(1000);
  }

  oled.clear();
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.println(F("Hello World!"));
  oled.println(F("IM ESP8266 OLED!"));
  oled.println(F("D5=GPIO12=SCL"));
  oled.println(F("D6=GPIO14=SDA"));

  // Mono panels have no random access, so nothing appears until flush().
  oled.flush();
}

void loop() {
  static uint32_t last = 0;
  if (millis() - last < 1000) return;
  last = millis();

  // Repaint only the counter line rather than the whole screen: a full 1 KB
  // page push at 400 kHz is about 25 ms, and redrawing four static lines every
  // second to change one number wastes all of it.
  oled.fillRect(0, 40, oled.width(), 8, NIUS_BLACK);
  oled.setCursor(0, 40);
  oled.print(F("uptime "));
  oled.print(millis() / 1000);
  oled.print(F("s"));
  oled.flush();
}
