/*
 * tm1637_clock_basic - a counting clock on a 4-digit seven-segment module.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * WIRING (two wires plus power)
 *   Module   Arduino
 *   ------   -----------------------------------------
 *   VCC      5V (3.3V works on most modules but dimly)
 *   GND      GND
 *   CLK      pin 4      <- any GPIO
 *   DIO      pin 5      <- any GPIO
 *
 * THIS IS NOT I2C
 *   It has the pins of one and most sellers call it I2C, but it is Titan
 *   Micro's own two-wire scheme: no device address, data sent LSB first, and
 *   no arbitration. It cannot share a hardware I2C peripheral, so any two
 *   GPIOs will do and the SDA/SCL pins have no special status.
 *
 *   Trying to drive it with Wire is the most common TM1637 mistake.
 *
 * IF NOTHING LIGHTS
 *   begin() returns false when the module does not acknowledge, which means
 *   nothing is listening: swapped CLK/DIO, no power, or a module without its
 *   pull-up resistors fitted.
 */

#include <NiusDisplay.h>

#define CLK_PIN 4
#define DIO_PIN 5

NiusSegment seg(CLK_PIN, DIO_PIN, 4);

void setup() {
  Serial.begin(115200);

  if (!seg.begin()) {
    Serial.println(F("TM1637 did not acknowledge - check CLK/DIO and power"));
    while (1) delay(1000);
  }

  seg.setLevel(3);            // 0..7. Full brightness is genuinely bright.
}

void loop() {
  static uint8_t hh = 12, mm = 0;
  static bool colon = true;

  // The colon blinks once a second, which is what makes it read as a clock
  // rather than as four digits.
  seg.showTime(hh, mm, colon);
  colon = !colon;
  delay(500);

  if (!colon) {               // a full second has passed
    if (++mm >= 60) { mm = 0; if (++hh >= 24) hh = 0; }
  }
}
