/*
 * max7219_scroll_basic - scrolling text on a chain of 8x8 LED matrices.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * WIRING (SPI)
 *   Module   Arduino
 *   ------   --------------------------------------------------------
 *   VCC      5V   (these are 5V parts and draw real current -- a chain
 *                  of four at full brightness can pull ~300 mA, so do
 *                  not run a long chain from a board's 5V pin)
 *   GND      GND
 *   CLK      hardware SCK   (UNO 13, ESP32 18, Pico 18)
 *   DIN      hardware MOSI  (UNO 11, ESP32 23, Pico 19)
 *   CS       pin 10
 *
 *   Chain more modules by wiring DOUT of one to DIN of the next.
 *
 * IF THE TEXT IS ROTATED OR MIRRORED
 *   You have the other wiring variant. FC-16 boards mount the matrix a
 *   quarter turn from the chip; generic ones do not, and nothing printed on
 *   either board tells you which you bought. Change the third argument:
 *
 *     NiusMatrix(DEVICES, CS_PIN, ND_MAX7219_FC16)      <- default here
 *     NiusMatrix(DEVICES, CS_PIN, ND_MAX7219_GENERIC)
 *
 * IF NOTHING LIGHTS AT ALL
 *   Call matrix.testAll(true) in setup(). That lights every LED directly and
 *   bypasses the framebuffer entirely, so it separates a wiring fault from a
 *   drawing one.
 */

#include <NiusDisplay.h>

#define DEVICES  4        // number of 8x8 modules chained
#define CS_PIN   10

NiusMatrix matrix(DEVICES, CS_PIN, ND_MAX7219_FC16);

const char MESSAGE[] = "NiusDisplay ";

void setup() {
  Serial.begin(115200);

  if (!matrix.begin()) {
    Serial.println(F("matrix init failed - check CS pin and power"));
    while (1) delay(1000);
  }

  // 0..15. Anything above about 8 on a long chain is worth a separate supply.
  matrix.setIntensity(3);

  Serial.print(F("surface: "));
  Serial.print(matrix.width());
  Serial.print('x');
  Serial.println(matrix.height());
}

void loop() {
  // The whole message width, so the text scrolls fully off before repeating.
  const int textWidth = matrix.textWidth(MESSAGE);
  static int x = 0;

  matrix.fillScreen(NIUS_BLACK);

  // Exactly the same drawing calls a colour TFT takes -- this device is
  // pixel-addressable, so nothing above the driver knows it is an LED matrix.
  matrix.setCursor(matrix.width() - x, 1);
  matrix.setTextWrap(false);          // let it run off the edge; do not wrap
  matrix.print(MESSAGE);

  matrix.flush();                     // nothing appears until this

  x++;
  if (x > matrix.width() + textWidth) x = 0;

  delay(60);
}
