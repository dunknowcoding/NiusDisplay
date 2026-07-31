/*
 * st7789_hello_basic - the least code that puts text on an ST7789.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * WIRING (SPI)
 *   Panel   Arduino
 *   -----   ----------------------------------------------------------
 *   VCC     3.3V   <- NOT 5V. Most ST7789 boards have no regulator.
 *   GND     GND
 *   SCL/SCK the board's hardware SCK  (UNO 13, ESP32 18, Pico 18)
 *   SDA/DIN the board's hardware MOSI (UNO 11, ESP32 23, Pico 19)
 *   CS      pin 10                    <- set CS_PIN below
 *   DC      pin  9                    <- set DC_PIN below
 *   RST     pin  8                    <- set RST_PIN, or -1 if tied high
 *   BLK     3.3V (or a pin, to dim it)
 *
 * PICK YOUR MODULE
 *   The offsets differ per module, and using the wrong one shifts the image.
 *   Measure the glass or read the silkscreen, then choose:
 *
 *     ND_MOD_ST7789_240X240_1IN3    1.3" square    (often has no CS pin)
 *     ND_MOD_ST7789_240X280_1IN69   1.69" rounded
 *     ND_MOD_ST7789_135X240_1IN14   1.14"
 *     ND_MOD_ST7789_170X320_1IN9    1.9"
 *     ND_MOD_ST7789_240X320_2IN0    2.0"
 *
 *   If your board has no CS pin, pass -1 for CS_PIN.
 */

#include <NiusDisplay.h>

#define MODULE   ND_MOD_ST7789_240X240_1IN3
#define CS_PIN   10
#define DC_PIN    9
#define RST_PIN   8

NiusTFT tft(MODULE, CS_PIN, DC_PIN, RST_PIN);

void setup() {
  Serial.begin(115200);

  // begin() returns false for an unknown module or a bus that will not start,
  // so a real failure is reported instead of silently drawing nothing.
  if (!tft.begin()) {
    Serial.println(F("display init failed - check module id and wiring"));
    while (1) delay(1000);
  }

  tft.fillScreen(NIUS_BLACK);

  tft.setTextColor(NIUS_WHITE);
  tft.setTextSize(2);
  tft.setCursor(10, 20);
  tft.println(F("Hello"));

  tft.setTextColor(NIUS_CYAN);
  tft.setTextSize(1);
  tft.setCursor(10, 50);
  tft.println(F("NiusDisplay"));

  tft.fillRect(10, 70, 60, 20, NIUS_RED);
  tft.drawRect(10, 70, 60, 20, NIUS_WHITE);
}

void loop() {
}
