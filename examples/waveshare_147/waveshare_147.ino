// Waveshare 1.47inch LCD Module, ST7789V3 172x320. See the README.
// These host pins are examples. Use hardware SPI MOSI and SCK for DIN and CLK.
#include <NiusDisplay.h>
#if defined(ARDUINO_ARCH_STM32)
NiusTFT panel(ND_MOD_WAVESHARE_1IN47, PB0, PB1, PB10); // CS, DC, RST
#else
NiusTFT panel(ND_MOD_WAVESHARE_1IN47, 10, 9, 8);
#endif

void setup() {
  if (!panel.begin()) {
    while (true) delay(1000);
  }
}

void loop() {
  for (uint8_t r = 0; r < 4; ++r) {
    panel.setRotation(r);
    const int w = panel.width(), h = panel.height();
    panel.fillScreen(NIUS_BLACK);
    panel.drawRect(0, 0, w, h, NIUS_WHITE);
    panel.fillRect(2, 2, 14, 14, NIUS_RED);
    panel.fillRect(w - 16, 2, 14, 14, NIUS_GREEN);
    panel.fillRect(2, h - 16, 14, 14, NIUS_BLUE);
    delay(2500);
  }
}
