/*
 * st7789_hello_adv - full control: explicit geometry, framebuffer, rotation.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * The basic sketch names a module and lets the database fill everything in.
 * This one shows what that database was filling in, and how to override it --
 * which is what you need for a module the library has never seen.
 *
 * Covers:
 *   - supplying a framebuffer so drawing is buffered and flushed once
 *   - overriding offsets, inversion and colour order by hand
 *   - measuring text to centre it
 *   - all four rotations
 *   - reading the module database back
 *
 * Wiring is the same as st7789_hello_basic.
 */

#include <NiusDisplay.h>

#define MODULE   ND_MOD_ST7789_240X240_1IN3
#define CS_PIN   10
#define DC_PIN    9
#define RST_PIN   8
#define BL_PIN   -1          // -1 when BLK is tied to 3.3V

NiusTFT tft(MODULE, CS_PIN, DC_PIN, RST_PIN, BL_PIN, 40000000UL);

/*
 * A full 240x240 RGB565 framebuffer is 115200 octets.
 *
 * It is allocated on the HEAP, not as a static array, and that is not a
 * stylistic choice. Declaring it static overflows the ESP32's DRAM segment
 * outright:
 *
 *     region `dram0_0_seg' overflowed by 14392 bytes
 *
 * because statically allocated data competes with the WiFi and BT stacks for
 * a fixed segment, while the heap is free to use the rest of RAM. The same
 * array is fine as a static on an RP2040 and impossible either way on an UNO.
 *
 * So: ask for it at runtime, and fall back to DIRECT rendering if the
 * allocation fails. A sketch that degrades is far better than one that either
 * fails to link or dies at boot.
 */
static uint8_t *framebuffer = NULL;

static void centred(const char *s, nd_coord y, nd_color c, uint8_t size) {
  tft.setTextSize(size);
  tft.setTextColor(c);
  // Measure, then place. Guessing at a centre drifts as soon as the text or
  // the font changes.
  nd_coord w = tft.textWidth(s);
  tft.setCursor((tft.width() - w) / 2, y);
  tft.print(s);
}

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000) { }

  // Ask the library how big a full framebuffer would be for THIS module,
  // rather than hard-coding a size that breaks when the module changes.
  uint32_t need = tft.bufferSize();
  Serial.print(F("framebuffer octets needed: "));
  Serial.println(need);

  // An UNO has 2048 bytes total, so do not even attempt it there.
  if (need > 0 && need < 200000UL) {
    framebuffer = (uint8_t *)malloc(need);
  }

  if (framebuffer) {
    // Must be called BEFORE begin(): it selects FULL rendering over DIRECT.
    tft.useBuffer(framebuffer, need);
    Serial.println(F("render mode: FULL (buffered)"));
  } else {
    Serial.println(F("render mode: DIRECT (no buffer - this is fine)"));
  }

  if (!tft.begin()) {
    Serial.println(F("display init failed"));
    while (1) delay(1000);
  }

#if ND_MODULE_NAMES
  Serial.print(F("module: "));
  Serial.println(tft.moduleName());
#endif
  Serial.print(F("size: "));
  Serial.print(tft.width());
  Serial.print('x');
  Serial.println(tft.height());

  // ---------------------------------------------------------------------
  // Reading back what the module database supplied. These are the fields
  // that differ between modules carrying the SAME controller, and the ones
  // to change first when an image is shifted or the colours look wrong.
  // ---------------------------------------------------------------------
  nd_panel *p = tft.panel();
  Serial.print(F("col_start=")); Serial.print(p->cfg.col_start);
  Serial.print(F(" row_start=")); Serial.print(p->cfg.row_start);
  Serial.print(F(" invert="));    Serial.print(p->cfg.invert);
  Serial.print(F(" order="));
  Serial.println(p->cfg.order == ND_ORDER_BGR ? F("BGR") : F("RGB"));

  // Overriding by hand, for a module the database does not know:
  //   p->cfg.col_start = 0;
  //   p->cfg.row_start = 20;
  //   p->cfg.invert    = ND_TRUE;
  //   p->cfg.order     = ND_ORDER_BGR;
  //   tft.setRotation(0);          // re-applies MADCTL after such a change

  tft.fillScreen(NIUS_BLACK);

  centred("NiusDisplay", 30, NIUS_WHITE, 2);
  centred("advanced", 55, NIUS_CYAN, 1);

  // A swatch row, to check colour order at a glance. If red and blue are
  // swapped here, the module is wired BGR and cfg.order needs changing.
  const nd_color swatch[] = {
    NIUS_RED, NIUS_GREEN, NIUS_BLUE, NIUS_YELLOW, NIUS_CYAN, NIUS_MAGENTA
  };
  const nd_coord n = sizeof(swatch) / sizeof(swatch[0]);
  const nd_coord bw = tft.width() / n;
  for (nd_coord i = 0; i < n; i++) {
    tft.fillRect(i * bw, 80, bw, 30, swatch[i]);
  }

  tft.drawRoundRect(20, 125, tft.width() - 40, 40, 8, NIUS_WHITE);
  centred("rounded", 140, NIUS_WHITE, 1);

  tft.fillCircle(tft.width() / 2, 195, 25, NIUS_BLUE);
  tft.drawCircle(tft.width() / 2, 195, 25, NIUS_WHITE);

  // In DIRECT mode this is a no-op; with a framebuffer it pushes the frame.
  // Calling it either way keeps the sketch correct if the mode changes.
  tft.flush();
}

void loop() {
  // Walk the rotations. On a non-square module the reported width and height
  // swap on the quarter turns, which is why layout must be recomputed rather
  // than cached.
  static uint8_t rot = 0;

  tft.setRotation(rot);
  tft.fillScreen(NIUS_BLACK);

  char label[24];
  snprintf(label, sizeof(label), "rotation %u", rot);
  centred(label, tft.height() / 2 - 10, NIUS_WHITE, 2);

  char dims[24];
  snprintf(dims, sizeof(dims), "%dx%d", (int)tft.width(), (int)tft.height());
  centred(dims, tft.height() / 2 + 15, NIUS_YELLOW, 1);

  // A corner marker, so a wrong rotation or a bad offset is obvious: it must
  // always sit at the top-left of what you are looking at.
  tft.fillRect(0, 0, 12, 12, NIUS_RED);

  tft.flush();

  rot = (rot + 1) & 3;
  delay(2000);
}
