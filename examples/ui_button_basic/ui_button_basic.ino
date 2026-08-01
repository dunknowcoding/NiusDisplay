/*
 * ui_button_basic - a touch UI with buttons, a slider and a progress bar.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * WIRING
 *   The same as xpt2046_touch_basic: the touch controller shares the display's
 *   SCK and MOSI, has its own chip select, and needs MISO.
 *
 *   SCK  13   MOSI 11   MISO 12
 *   TFT_CS 10   TFT_DC 9   TFT_RST 8
 *   T_CS    7   T_IRQ  2
 *
 * WHAT THIS SHOWS
 *   The toolkit repaints only what CHANGED. A full 320x240 repaint is 150 KB
 *   over SPI and roughly 30 ms; a redrawn button is a few hundred octets. The
 *   sketch prints the number of widgets repainted each pass, and you should
 *   see it sit at zero while nothing is happening.
 *
 *   Widgets are STATICS. Nothing here allocates: there is no heap on half the
 *   targets this library supports, and on the rest a heap fragmented after
 *   hours of running is worse than none.
 *
 *   Dragging off a button CANCELS instead of clicking, which is what every
 *   user expects. Press one, slide your finger away, and release: nothing
 *   fires.
 */

#include <NiusDisplay.h>

extern "C" {
#include "ui/nd_ui.h"
}

#define TFT_CS   10
#define TFT_DC    9
#define TFT_RST   8
#define TCH_CS    7
#define TCH_IRQ   2

NiusTFT   tft(ND_MOD_ILI9341_240X320_2IN4, TFT_CS, TFT_DC, TFT_RST);
NiusTouch touch(TCH_CS, TCH_IRQ, true);       // true = resistive

// Widgets and the screen are statics, deliberately.
static nd_screen screen;
static nd_widget title, btnUp, btnDown, bar, level, autoBox;

static int  value = 40;
static bool autoRun = false;
static char valueText[8];

// ---------------------------------------------------------------------
// Callbacks. These run from nd_screen_touch, so keep them short: anything
// slow here shows up as touch lag rather than as a slow function.
// ---------------------------------------------------------------------

static void onUp(nd_widget *w, nd_ui_event ev) {
  (void)w;
  if (ev != ND_UI_RELEASED) return;           // not on press, not on cancel
  value += 10;
  if (value > 100) value = 100;
}

static void onDown(nd_widget *w, nd_ui_event ev) {
  (void)w;
  if (ev != ND_UI_RELEASED) return;
  value -= 10;
  if (value < 0) value = 0;
}

static void onLevel(nd_widget *w, nd_ui_event ev) {
  if (ev != ND_UI_CHANGED) return;
  value = w->value;
}

static void onAuto(nd_widget *w, nd_ui_event ev) {
  if (ev != ND_UI_CHANGED) return;
  autoRun = (w->value != 0);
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

  // A resistive panel is useless until calibrated, so read() would refuse.
  // A real sketch runs the crosshair routine from xpt2046_touch_basic; here
  // typical values are used so the example is self-contained.
  if (touch.needsCalibration()) {
    touch.calibrate(tft.width() / 8,  tft.height() / 8,  570,  570,
                    tft.width() * 7 / 8, tft.height() * 7 / 8, 3530, 3530);
    Serial.println(F("using nominal calibration - run the crosshair routine"));
  }

  nd_screen_init(&screen, tft.gfx(), &nd_ui_theme_dark);

  nd_label_init(&title, 0, 8, tft.width(), 20, "NiusUI");
  nd_screen_add(&screen, &title);

  nd_button_init(&btnUp,   20, 50,  90, 44, "+10", onUp);
  nd_button_init(&btnDown, 130, 50, 90, 44, "-10", onDown);
  nd_screen_add(&screen, &btnUp);
  nd_screen_add(&screen, &btnDown);

  nd_progress_init(&bar, 20, 112, 200, 18);
  nd_screen_add(&screen, &bar);

  nd_slider_init(&level, 20, 145, 200, 28, 0, 100, onLevel);
  nd_screen_add(&screen, &level);

  nd_checkbox_init(&autoBox, 20, 190, 22, "Auto", onAuto);
  nd_screen_add(&screen, &autoBox);

  nd_label_init(&title, 0, 8, tft.width(), 20, "NiusUI");
}

void loop() {
  static uint32_t lastAuto = 0;

  // Feed the current touch state every pass, not only on transitions: the
  // screen needs the "still down" frames to track a drag.
  nd_coord x = 0, y = 0;
  bool down = touch.pending() && touch.read(&x, &y);
  nd_screen_touch(&screen, x, y, down ? 1 : 0);

  if (autoRun && millis() - lastAuto > 200) {
    lastAuto = millis();
    value = (value + 5) % 101;
  }

  // Push the model into the widgets. Setting an unchanged value costs
  // nothing, so this is safe to do every pass.
  nd_widget_set_value(&bar, (nd_i16)value);
  nd_widget_set_value(&level, (nd_i16)value);
  snprintf(valueText, sizeof(valueText), "%d%%", value);
  nd_widget_set_text(&title, valueText);

  uint8_t painted = nd_screen_draw(&screen);
  tft.flush();

  // Watch this: it should be 0 while nothing is happening. A toolkit that
  // repaints everything every frame is the usual reason a display feels slow.
  if (painted) {
    Serial.print(F("repainted "));
    Serial.println(painted);
  }
}
