# Boards with displays attached

Wiring for the integrated-display boards NiusDisplay is developed against.
**None of it is hardware-verified** — the boards are on order.

| Board | Display | Example |
|---|---|---|
| NodeMCU ESP8266 + OLED | SSD1306 128×64 | [`esp8266_oled_basic`](../../examples/esp8266_oled_basic/) |
| ESP32-C3 + 0.42″ OLED | SSD1306 **72×40** | [`esp32c3_oled_basic`](../../examples/esp32c3_oled_basic/) |

---

## Trust GPIO numbers, never "D" labels

This is the single most useful rule for these boards, and the NodeMCU is the
case that proves it.

Three sources describe the same board's I²C wiring:

| Source | Says |
|---|---|
| Standard NodeMCU pin map | `D5 = GPIO14`, `D6 = GPIO12` |
| The board's own demo firmware, on screen | `D5=GPIO12=SCL`, `D6=GPIO14=SDA` |
| [Arduino forum thread](https://forum.arduino.cc/t/cant-drive-nodemcu-esp8266-12f-built-in-oled-display/1228766/2) | "use pin D5 and D6", D5 = SDA |

The **D labels contradict each other** — the board's demo calls GPIO12 "D5"
while the standard map calls GPIO14 "D5". Resolve every source to GPIO numbers
and they agree completely:

> **SDA = GPIO14, SCL = GPIO12**

Every configuration in this repository is written in GPIO numbers for exactly
this reason. A sketch written against `D5`/`D6` may or may not work depending
on which mapping the core happens to use.

---

## NodeMCU ESP8266 + 0.96″ OLED

SSD1306 128×64 at address `0x3C`, wired to **non-default** I²C pins.

```cpp
#include <Wire.h>
#include <NiusDisplay.h>

NiusOLED oled(ND_MOD_SSD1306_128X64_0IN96, 0x3C);

void setup() {
  Wire.begin(14, 12);        // SDA = GPIO14, SCL = GPIO12
  oled.begin();
}
```

`Wire.begin()` with no arguments uses GPIO4/GPIO5 and finds nothing. The
symptom is a blank screen and no error unless `begin()`'s return value is
checked — which is why the example checks it and prints the pins.

Board: **NodeMCU 1.0 (ESP-12E Module)**. Onboard CH340, 4 MB flash.

A few of these boards ship the panel at `0x3D`. If the signature check fails,
try that before suspecting the wiring.

---

## ESP32-C3 + 0.42″ OLED

Two independent traps, and both give a display that looks broken rather than
one that reports an error.

### 1. The panel is 72×40, not 128×64

The SSD1306 die is 128×64 regardless of the glass. This panel exposes a 72×40
window sitting at **column 28** inside that memory.

Drive it as a 128×64 and the image lands 28 columns to the left with the right
edge wrapped around — the same class of fault as driving an SH1106 as an
SSD1306, and from the same cause: a visible window offset inside a larger
controller memory.

`ND_MOD_SSD1306_72X40_0IN42` carries the offset, so the sketch never handles it.

> The column offset of 28 comes from community configurations for this panel
> and is **not hardware-verified**. If the image is shifted when the board
> arrives, this constant is the first thing to check.

40 rows is exactly five SSD1306 pages, so no partial page arises. The buffer is
72 × 40 / 8 = **360 octets** — trivial on a C3, but a sixth of an UNO's RAM if
this panel is ever used on a small part.

### 2. The I²C pins

From the board pinout: **SDA = GPIO5, SCL = GPIO6**.

```cpp
#include <Wire.h>
#include <NiusDisplay.h>

NiusOLED oled(ND_MOD_SSD1306_72X40_0IN42, 0x3C);

void setup() {
  Wire.begin(5, 6);          // SDA = GPIO5, SCL = GPIO6
  oled.begin();
}
```

Board: **ESP32C3 Dev Module**. ESP32-C3FN4/FH4, 4 MB flash, ceramic antenna,
USB-C with native USB — no CH340, so the port appears only once the firmware
enumerates.

### Checking the offset by eye

The example draws a border around the full extent. On a correct configuration
it touches all four edges; if column 28 is wrong, an edge is missing. That is
far easier to see than slightly shifted text, which is why the example does it.

---

## Layout notes

At 72×40 with the built-in 5×7 font at 6 px advance, a line holds **12
characters** and the screen holds **five** 8-pixel rows. Anything wider is
clipped silently. Design the layout to fit rather than trimming it afterwards.
