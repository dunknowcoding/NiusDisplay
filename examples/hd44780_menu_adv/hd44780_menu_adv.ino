/*
 * hd44780_menu_adv - a scrolling menu on a character LCD, with custom glyphs.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * WIRING (I2C backpack — the little board soldered to the back of the LCD)
 *   Backpack  Arduino
 *   --------  -------------------------------------------------------
 *   VCC       5V   (the LCD needs 5V for contrast; most backpacks are
 *                   5V-tolerant on SDA/SCL, but check yours on a 3.3V board)
 *   GND       GND
 *   SDA       UNO A4 · ESP32 21 · Pico 4
 *   SCL       UNO A5 · ESP32 22 · Pico 5
 *
 *   Address is 0x27 on most backpacks and 0x3F on those using a PCF8574A.
 *   If nothing appears, try the other one before suspecting anything else.
 *
 * A CHARACTER LCD IS NOT A SCREEN
 *   It stores character CODES, not pixels. There is no drawPixel, no
 *   fillRect, no drawing at all — those are absent from NiusCharLCD rather
 *   than present and silently doing nothing.
 *
 *   The only route to a custom shape is CGRAM, which holds EIGHT user-defined
 *   5x8 glyphs. This sketch uses two of them for the selection arrow and a
 *   scrollbar block.
 *
 * IF YOU SEE A ROW OF SOLID BLOCKS
 *   The controller never completed its 4-bit handshake — almost always a
 *   contrast pot turned fully one way, or the wrong I2C address.
 */

#include <NiusDisplay.h>

#define COLS  20
#define ROWS   4
#define ADDR  0x27

NiusCharLCD lcd(COLS, ROWS, ADDR);

// Custom glyphs. Five bits per row, bit 4 leftmost — so 0b10000 is the
// left-hand column of the cell.
const uint8_t GLYPH_ARROW[8] = {
  0b01000,
  0b01100,
  0b01110,
  0b01111,
  0b01110,
  0b01100,
  0b01000,
  0b00000
};

const uint8_t GLYPH_BAR[8] = {
  0b11111,
  0b11111,
  0b11111,
  0b11111,
  0b11111,
  0b11111,
  0b11111,
  0b11111
};

#define CH_ARROW 0
#define CH_BAR   1

const char *ITEMS[] = {
  "Display",
  "Backlight",
  "Contrast",
  "Units",
  "Network",
  "Bluetooth",
  "Date & Time",
  "Factory Reset"
};
const uint8_t N_ITEMS = sizeof(ITEMS) / sizeof(ITEMS[0]);

uint8_t selected = 0;
uint8_t topItem  = 0;

static void drawMenu() {
  lcd.clear();

  for (uint8_t row = 0; row < ROWS; row++) {
    uint8_t item = topItem + row;
    if (item >= N_ITEMS) break;

    lcd.setCursor(0, row);
    // The arrow marks the selection; a space keeps the text column aligned.
    lcd.write(item == selected ? CH_ARROW : ' ');
    lcd.print(' ');
    lcd.print(ITEMS[item]);
  }

  // A scrollbar in the last column, showing where we are in the list.
  // Integer maths only: no float on an UNO for the sake of a thumb position.
  uint8_t thumb = (uint8_t)((uint16_t)selected * ROWS / N_ITEMS);
  for (uint8_t row = 0; row < ROWS; row++) {
    lcd.setCursor(COLS - 1, row);
    lcd.write(row == thumb ? CH_BAR : '|');
  }
}

void setup() {
  Serial.begin(115200);

  if (!lcd.begin()) {
    Serial.println(F("LCD init failed - try address 0x3F"));
    while (1) delay(1000);
  }

  // Define the glyphs once. createChar restores the cursor afterwards, so
  // printing straight after is safe — writing CGRAM otherwise leaves the
  // address counter in glyph memory and the next character vanishes into it.
  lcd.createChar(CH_ARROW, GLYPH_ARROW);
  lcd.createChar(CH_BAR, GLYPH_BAR);

  lcd.backlight(true);
  drawMenu();
}

void loop() {
  // Walk the selection, scrolling the window when it reaches an edge.
  selected = (uint8_t)((selected + 1) % N_ITEMS);

  if (selected < topItem)                 topItem = selected;
  else if (selected >= topItem + ROWS)    topItem = (uint8_t)(selected - ROWS + 1);
  if (selected == 0)                      topItem = 0;   // wrapped to the top

  drawMenu();
  delay(700);
}
