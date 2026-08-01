/*
 * st7920_12864_basic - graphics on a 12864 LCD (ST7920) over serial SPI.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * WIRING (serial mode - five wires)
 *   Module        Arduino
 *   -----------   --------------------------------------------------------
 *   VCC           5V     (these are 5 V parts; most boards have no
 *                         level shifter, so 3.3 V boards may need one)
 *   GND           GND
 *   RS  (CS)      5V     <- tie HIGH. See the note below.
 *   R/W (MOSI)    UNO 11 . ESP32 23 . Pico 3
 *   E   (SCK)     UNO 13 . ESP32 18 . Pico 2
 *   PSB           GND    <- selects SERIAL mode. Without this the module
 *                            stays in 8-bit parallel and ignores everything.
 *   RST           optional; tie to 5V or give it a pin
 *   BLA/BLK       backlight, via a resistor
 *
 * WHY CS IS TIED HIGH
 *   This is the one panel here whose chip select is ACTIVE HIGH. Every other
 *   display in this library - and NiusDisplay's own bus layer - asserts CS
 *   LOW. Driving it the usual way would deselect this module and nothing
 *   would appear, so the library forces CS off and the module expects the pin
 *   held high. That also means it cannot share the SPI bus with an SD card
 *   unless your sketch drives RS itself.
 *
 * IF THE SCREEN SHOWS RANDOM CHARACTERS
 *   The ST7920 is a text LCD first and a graphic LCD second, and its character
 *   RAM powers up with garbage. Seeing symbols means the graphic display bit
 *   never got set - check PSB is grounded and that RST is not held low.
 *
 * IF ONLY THE TOP HALF WORKS
 *   That is the classic ST7920 fold: memory is 256 wide and 32 tall, and the
 *   panel shows its right half BELOW the left. NiusDisplay handles it; if you
 *   are comparing against your own code, that is where to look.
 *
 * A WORD ABOUT SPEED
 *   Serial framing sends every byte as TWO bytes, so a "2.5 MHz" module moves
 *   data at 1.25 MHz. A full 1024-octet frame is therefore not free - redraw
 *   only what changed where you can.
 */

#include <NiusDisplay.h>

// cs and dc are -1: this panel has neither in the usual sense.
NiusOLED lcd(ND_MOD_ST7920_128X64, -1, -1, -1, 1000000UL);

void setup() {
  Serial.begin(115200);

  if (!lcd.begin()) {
    Serial.println(F("ST7920 init failed - check PSB is grounded"));
    while (1) delay(1000);
  }

  lcd.clear();

  lcd.setTextColor(NIUS_WHITE);
  lcd.setTextSize(2);
  lcd.setCursor(0, 0);
  lcd.println(F("12864"));

  lcd.setTextSize(1);
  lcd.setCursor(0, 20);
  lcd.println(F("NiusDisplay / ST7920"));

  lcd.drawRect(0, 32, 128, 14, NIUS_WHITE);
  lcd.setCursor(4, 36);
  lcd.print(F("128x64 graphic"));

  // Nothing reaches the glass until this call.
  lcd.flush();
}

void loop() {
  // A bar sweeping across the lower half, so both sides of the memory fold
  // are exercised - if only the top of the screen ever changes, the fold is
  // not being applied.
  static uint8_t n = 0;

  lcd.fillRect(0, 50, 128, 12, NIUS_BLACK);
  lcd.fillRect(0, 52, n, 8, NIUS_WHITE);
  lcd.flush();

  n = (n >= 124) ? 0 : n + 4;
  delay(100);
}
