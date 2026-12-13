// Waveshare ST7789P Rev2 only. DIN=MOSI, CLK=SCK. Wire BL per module manual.
// Blue Pill: use hardware SPI1, PB0/PB1/PB10 for CS/DC/RST respectively.
#include <NiusDisplay.h>
#if defined(ARDUINO_ARCH_STM32)
NiusTFT panel(ND_MOD_WAVESHARE_1IN83_REV2, PB0, PB1, PB10);
#else
NiusTFT panel(ND_MOD_WAVESHARE_1IN83_REV2, 10, 9, 8);
#endif

void setup() {
  Serial.begin(115200);
  if (!panel.begin()) {
    Serial.println(F("Panel initialization failed"));
    return;
  }
  panel.fillScreen(NIUS_BLACK);
  panel.drawRect(0, 0, 240, 284, NIUS_WHITE);
  panel.fillRect(12, 70, 72, 144, NIUS_RED);
  panel.fillRect(84, 70, 72, 144, NIUS_GREEN);
  panel.fillRect(156, 70, 72, 144, NIUS_BLUE);
}
void loop() {}
