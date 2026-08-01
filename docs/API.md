# NiusDisplay API reference

Every public call, what each parameter means, and a runnable snippet.

**Two layers.** The Arduino C++ API (`NiusDisplay.h`) is what most sketches
use. Underneath sits a portable C API (`nd_*`) that also runs on 8051, PIC,
MSP430, C2000 and bare-metal ARM. Anything the C++ layer can do, the C layer
can do; the reverse is not always true, and the escape hatches at the end let
you reach down when needed.

**Status:** drivers exist for **ST7789**, **ST7735**, **ILI9341**, **GC9A01**
(colour, `NiusTFT`), **SSD1306** / **SH1106** (monochrome, `NiusOLED`),
**MAX7219** (LED matrix, `NiusMatrix`) and **HD44780** (character LCD,
`NiusCharLCD`). Nothing here has been run on physical hardware — see
[what "verified" means](../README.md#what-verified-means-here).

**Where the universal API stops.** `NiusTFT`, `NiusOLED` and `NiusMatrix` are
all pixel-addressable and share the `NiusSurface` base, so every drawing call
below works identically on all three. `NiusCharLCD` does not: an HD44780 stores
character codes rather than pixels, so it has `Print`, `clear()`, `setCursor()`
and `setBrightness()` but no drawing primitives at all — see
[`NiusCharLCD`](#niuscharlcd--character-lcd).

---

## Contents

- [Getting started](#getting-started)
- [`NiusTFT` — construction and lifecycle](#niustft--construction-and-lifecycle)
- [Geometry and rotation](#geometry-and-rotation)
- [Colour](#colour)
- [Drawing](#drawing)
- [Text](#text)
- [Clipping](#clipping)
- [Buffering and flushing](#buffering-and-flushing)
- [Power and backlight](#power-and-backlight)
- [Module database](#module-database)
- [Escape hatches](#escape-hatches)
- [Portable C API](#portable-c-api)

---

## Getting started

```cpp
#include <NiusDisplay.h>

//        module                       cs  dc  rst
NiusTFT tft(ND_MOD_ST7789_240X240_1IN3, 10,  9,   8);

void setup() {
  if (!tft.begin()) while (1) delay(1000);   // wrong module id, or bus refused
  tft.fillScreen(NIUS_BLACK);
  tft.setCursor(10, 10);
  tft.setTextColor(NIUS_WHITE);
  tft.println("Hello");
}

void loop() { }
```

---

## `NiusTFT` — construction and lifecycle

### `NiusTFT(module, cs, dc, rst = -1, bl = -1, hz = 40000000)`

| Parameter | Type | Meaning |
|---|---|---|
| `module` | `nd_module_id` | Which physical module. See [Module database](#module-database). Determines geometry, offsets, inversion and colour order. |
| `cs` | `int8_t` | Chip-select pin. **`-1` if the board has no CS pin** — common on the ST7789 240×240. |
| `dc` | `int8_t` | Data/command pin. Required. Getting this wrong produces silence, not an error. |
| `rst` | `int8_t` | Hardware reset. `-1` if tied to the rail through an RC, which is common. |
| `bl` | `int8_t` | Backlight. `-1` if wired straight to 3.3 V. |
| `hz` | `uint32_t` | SPI clock. Drop to `8000000` if wiring is long or flaky. |

SCK and MOSI are **not** parameters: they come from the board's hardware SPI
peripheral. On cores that allow remapping (ESP32, RP2040) call `SPI.begin()`
with your pins before `tft.begin()`.

### `bool begin()`

Brings the panel up. Returns `false` when the module id is unknown, when the
module has no driver yet, or when the bus refuses to start.

**Always check it.** It is the difference between diagnosing a typo and
hunting a wiring fault that does not exist.

### `bool ready() const`

Whether `begin()` succeeded.

---

## Geometry and rotation

### `nd_coord width()` · `nd_coord height()`

Current logical size **after rotation**. On a 135×240 panel rotated 90° these
report 240 and 135. Recompute layout after rotating rather than caching.

### `void setRotation(uint8_t r)`

`0`, `1`, `2`, `3` — or `ND_ROT_0`, `ND_ROT_90`, `ND_ROT_180`, `ND_ROT_270`.

Rotation is applied as MADCTL mirror/exchange bits, and the window offset is
recomputed for the new orientation. If you set custom offsets, also set
`mem_width`/`mem_height` or rotation will shift the image.

### `uint8_t getRotation() const`

```cpp
tft.setRotation(ND_ROT_90);
Serial.println(tft.width());     // now the panel's long edge
```

---

## Colour

Colours are 24-bit RGB; conversion to the panel's real depth happens once, at
the panel boundary. The same call works on a 1bpp e-paper and a 24bpp TFT.

| Constant | Value |
|---|---|
| `NIUS_BLACK` | `0x000000` |
| `NIUS_WHITE` | `0xFFFFFF` |
| `NIUS_RED` | `0xFF0000` |
| `NIUS_GREEN` | `0x00FF00` |
| `NIUS_BLUE` | `0x0000FF` |
| `NIUS_YELLOW` | `0xFFFF00` |
| `NIUS_CYAN` | `0x00FFFF` |
| `NIUS_MAGENTA` | `0xFF00FF` |

### `NIUS_RGB(r, g, b)`

Each channel `0`–`255`.

```cpp
tft.fillScreen(NIUS_RGB(32, 32, 48));   // dark slate
```

---

## Drawing

All coordinates are **signed**, and everything is clipped. Drawing at `-50` or
past the right edge is safe and costs almost nothing — it is rejected before
any work happens.

| Method | Notes |
|---|---|
| `drawPixel(x, y, c)` | Slowest per pixel in DIRECT mode; prefer shapes. |
| `fillScreen(c)` | Whole surface. |
| `clear()` | `fillScreen(NIUS_BLACK)`. |
| `drawLine(x0, y0, x1, y1, c)` | Axis-aligned lines are routed to the fast path automatically. |
| `drawFastHLine(x, y, w, c)` | |
| `drawFastVLine(x, y, h, c)` | |
| `drawRect(x, y, w, h, c)` | Outline. |
| `fillRect(x, y, w, h, c)` | **One window, one fill** — use this over pixel loops. |
| `drawCircle(cx, cy, r, c)` | |
| `fillCircle(cx, cy, r, c)` | Drawn as spans, not pixels. |
| `drawRoundRect(x, y, w, h, r, c)` | `r` clamped to half the shorter side. |
| `fillRoundRect(x, y, w, h, r, c)` | |
| `drawTriangle(x0,y0,x1,y1,x2,y2,c)` | |
| `fillTriangle(x0,y0,x1,y1,x2,y2,c)` | Shared middle row drawn once. |
| `drawBitmap(x, y, bits, w, h, fg)` | 1bpp, **MSB first**, rows padded to whole bytes. |

```cpp
// A button
tft.fillRoundRect(20, 40, 120, 36, 6, NIUS_RGB(40, 80, 200));
tft.drawRoundRect(20, 40, 120, 36, 6, NIUS_WHITE);
```

> **Performance:** in DIRECT mode `fillRect()` issues one window and one fill,
> where a `drawPixel` loop repeats the CASET/RASET/RAMWR handshake per pixel —
> 76800 times for a full 320×240 screen.

---

## Text

`NiusTFT` inherits Arduino's `Print`, so `print()`, `println()` and everything
you know from `Serial` works, including floats and `print(n, HEX)`.

| Method | Notes |
|---|---|
| `setCursor(x, y)` | Top-left of the next glyph. |
| `getCursorX()` · `getCursorY()` | |
| `setTextColor(fg)` | Transparent background. |
| `setTextColor(fg, bg)` | Opaque — fills the whole glyph cell. |
| `setTextSize(s)` · `setTextSize(sx, sy)` | Integer scale. `0` is clamped to `1`. |
| `setTextWrap(bool)` | Wrap at the right clip edge. Default on. |
| `setFont(const nd_font *)` | `nullptr` restores the built-in 5×7. |
| `textWidth(const char *)` | Pixels the string would occupy. |
| `textHeight()` | Line height including scale. |

### Centring

Measure, don't guess — a guessed centre drifts as soon as the text or font
changes.

```cpp
const char *s = "NiusDisplay";
tft.setTextSize(2);
tft.setCursor((tft.width() - tft.textWidth(s)) / 2, 40);
tft.print(s);
```

Missing code points are **skipped**, not drawn as replacement boxes: on a small
panel a row of boxes destroys the layout, where a missing accent is usually
survivable.

---

## Clipping

### `setClip(x, y, w, h)` · `clearClip()`

Confines all subsequent drawing. Always intersected with the surface, so a clip
window can never let drawing escape the buffer.

```cpp
tft.setClip(0, 100, tft.width(), 40);   // a status strip
tft.fillScreen(NIUS_BLUE);              // only fills the strip
tft.clearClip();
```

---

## Buffering and flushing

Three render modes serve everything from a 2 KB AVR to an ESP32.

| Mode | Buffer | Chosen when |
|---|---|---|
| DIRECT | none | default — no buffer supplied |
| FULL | whole frame | `useBuffer()` called before `begin()` |
| PAGE | one band | portable C API only, for now |

### `uint32_t bufferSize() const`

Octets a full framebuffer needs **for this module**. Use it rather than
hard-coding a size that breaks when the module changes.

### `void useBuffer(uint8_t *buf, uint32_t octets)`

Must be called **before** `begin()`.

```cpp
uint32_t need = tft.bufferSize();          // 240*240*2 = 115200
uint8_t *fb = (uint8_t *)malloc(need);     // heap, not a static array
if (fb) tft.useBuffer(fb, need);           // else stays in DIRECT mode
tft.begin();
```

> A **static** 115 KB array overflows the ESP32's `dram0_0_seg`, because static
> data competes with the WiFi and BT stacks for a fixed segment while the heap
> does not. Allocate at runtime and degrade gracefully.

### `void flush()` · `nd_result display()`

Push pending pixels. A no-op in DIRECT mode, so calling it always is correct
and keeps a sketch working if the render mode later changes.

`flush()` matches Arduino's `Print::flush()` and returns `void`; `display()` is
the same operation returning a status code.

---

## Power and backlight

| Method | Notes |
|---|---|
| `setBrightness(uint8_t duty)` | PWM where the port has it, on/off otherwise. Needs a `bl` pin. |
| `sleep(bool on)` | Panel sleep. Waits the datasheet-required 120 ms. |
| `invert(bool on)` | Display inversion — the fix for a negative image. |

---

## Module database

The library's headline feature: a table keyed by **what is printed on the
PCB**, not by controller. Naming a module supplies geometry, offsets,
inversion and colour order together.

### Available ids

**ST7789** (driver ✅) — 240×320 controller memory

| Id | Panel | Offset |
|---|---|---|
| `ND_MOD_ST7789_240X320_2IN0` | 2.0″ 240×320 | `0, 0` |
| `ND_MOD_ST7789_240X280_1IN69` | 1.69″ 240×280 | `0, 20` |
| `ND_MOD_ST7789_240X240_1IN3` | 1.3″ 240×240 | `0, 0` |
| `ND_MOD_ST7789_135X240_1IN14` | 1.14″ 135×240 | `52, 40` |
| `ND_MOD_ST7789_170X320_1IN9` | 1.9″ 170×320 | `35, 0` |

**ST7735** (driver ✅) — 132×162 controller memory

| Id | Panel | Offset |
|---|---|---|
| `ND_MOD_ST7735_128X160_GREENTAB` | 1.8″ 128×160 | `2, 1` |
| `ND_MOD_ST7735_128X160_REDTAB` | 1.8″ 128×160 | `0, 0` |
| `ND_MOD_ST7735_128X128_GREENTAB` | 1.44″ 128×128 | `2, 3` |
| `ND_MOD_ST7735_80X160_0IN96` | 0.96″ 80×160 | `26, 1`, inverted |

**ILI9341** (driver ✅) — 240×320 memory, no offsets, BGR

| Id | Panel |
|---|---|
| `ND_MOD_ILI9341_240X320_2IN4` | 2.4″ 240×320 |
| `ND_MOD_ILI9341_240X320_2IN8` | 2.8″ 240×320 |

**GC9A01** (driver ✅) — 1.28″ round

| Id | Panel |
|---|---|
| `ND_MOD_GC9A01_240X240_1IN28` | 240×240 round, inverted, BGR |

The framebuffer is **square**; the glass is a circle of radius 120. Corner
pixels are accepted and invisible. Use `nd_gc9a01_visible(x, y)` to check a
point before relying on it — text at a "comfortable" margin like `(30, 30)`
falls outside the glass.

**Monochrome** (driver ✅) — use `NiusOLED`, not `NiusTFT`

| Id | Panel | Memory | Offset |
|---|---|---|---|
| `ND_MOD_SSD1306_128X64_0IN96` | 0.96″ 128×64 | 128×64 | `0, 0` |
| `ND_MOD_SSD1306_128X32_0IN91` | 0.91″ 128×32 | 128×32 | `0, 0` |
| `ND_MOD_SH1106_128X64_1IN3` | 1.3″ 128×64 | **132**×64 | **`2, 0`** |

SSD1306 and SH1106 are sold as the same part. If your image sits two pixels
across with a band of noise down one edge, you have an SH1106 — switch the id.

### `const char *moduleName() const`

Human-readable name. Compile out with `-DND_MODULE_NAMES=0` to save ~600 bytes
of flash on very small parts.

---

## `NiusOLED` — monochrome

Same drawing API as `NiusTFT`; different constructor, because these panels are
usually I2C and always need a buffer.

```cpp
NiusOLED oled(ND_MOD_SSD1306_128X64_0IN96, 0x3C);   // I2C, addr 0x3C
// or
NiusOLED oled(ND_MOD_SSD1306_128X64_0IN96, 10, 9, 8);  // SPI: cs, dc, rst

void setup() {
  if (!oled.begin()) while (1) delay(1000);
  oled.setCursor(0, 0);
  oled.println("Hello");
  oled.flush();          // nothing reaches the glass until this
}
```

| Method | Notes |
|---|---|
| `begin()` | Also blanks the panel — OLED RAM powers up with random contents. |
| `setBrightness(v)` | Contrast, `0`–`255`. |
| `invert(bool)` · `sleep(bool)` | |

**Two differences from a colour TFT that matter:**

1. **`flush()` is mandatory.** These controllers have no random access, so all
   drawing goes to a buffer and is pushed page by page.
2. **The buffer is 1024 octets and lives inside the object.** On an UNO that is
   half the RAM, and the IDE will warn about it. To get that RAM back, use the
   portable C API in `ND_RENDER_PAGE` mode — one 8-row band is 128 octets.

Rotation is **flip-only**: these controllers can mirror but not transpose, so
90° and 270° are not achievable and are treated as 0° and 180°. The reported
`width()`/`height()` do not swap, rather than claiming a size the hardware
cannot produce.

---

## `NiusMatrix` — LED matrix

MAX7219, one or more 8×8 modules chained. **Pixel-addressable**, so every
drawing call above works unchanged — this is the universal API being cashed
rather than asserted.

```cpp
//          modules  cs   wiring
NiusMatrix matrix(4, 10, ND_MAX7219_FC16);

void setup() {
  if (!matrix.begin()) while (1) delay(1000);
  matrix.setIntensity(3);          // 0..15
  matrix.setCursor(0, 1);
  matrix.print("Hi");
  matrix.flush();                  // nothing appears until this
}
```

| Method | Notes |
|---|---|
| `setIntensity(0..15)` | Native scale. |
| `setBrightness(0..255)` | Same thing, scaled, for API symmetry. |
| `sleep(bool)` | |
| `testAll(bool)` | Lights every LED, bypassing the framebuffer — separates a wiring fault from a drawing one. |

**Wiring variant.** FC-16 boards mount the matrix a quarter turn from the chip;
generic ones do not, and nothing printed on either board says which you have.
If your text is rotated and mirrored, pass the other constant. This is the
ST7735-tab problem in LED form.

**Chaining.** The first word clocked out travels furthest and lands in the
*last* device, so the driver fills the chain back to front. Surface width is
`8 × devices`.

---

## `NiusCharLCD` — character LCD

HD44780, usually behind a PCF8574 I²C backpack.

**This class has no drawing primitives, deliberately.** The device stores
character codes, not pixels. Inheriting `drawRect()` would mean it compiles and
does nothing.

```cpp
NiusCharLCD lcd(20, 4, 0x27);      // cols, rows, I2C address
// or parallel: NiusCharLCD lcd(16, 2, rs, en, d4, d5, d6, d7);

void setup() {
  if (!lcd.begin()) while (1) delay(1000);
  lcd.setCursor(0, 0);
  lcd.print("Hello");
}
```

| Method | Notes |
|---|---|
| `clear()` · `home()` | |
| `setCursor(col, row)` | Both zero-based. Handles the non-linear DDRAM map. |
| `display(bool)` · `cursor(bool)` · `blink(bool)` | |
| `backlight(bool)` · `setBrightness(v)` | |
| `createChar(slot, rows)` | Slot `0`–`7`; eight rows of five bits, bit 4 leftmost. |
| `print()` / `write()` | Via `Print`. |

**Address:** `0x27` on most backpacks, `0x3F` on those using a PCF8574A. Try
the other before suspecting anything else.

**DDRAM is not linear.** On a 20×4 the rows sit at `0x00`, `0x40`, `0x14`,
`0x54` — row 2 continues row 0. `setCursor()` handles it; hand-computed
addresses will not.

**`createChar()` restores the cursor.** Writing CGRAM leaves the address
counter *in* CGRAM, which is why custom characters are so often followed by
garbage elsewhere. The driver repositions for you.

---

## Escape hatches

For anything the C++ layer does not expose.

| Method | Returns |
|---|---|
| `gfx()` | `nd_gfx *` — the drawing surface |
| `panel()` | `nd_panel *` — geometry and the driver vtable |
| `bus()` | `nd_bus *` — the transport |

```cpp
// Override the database for a module it does not know
nd_panel *p = tft.panel();
p->cfg.col_start = 0;
p->cfg.row_start = 20;
p->cfg.mem_width = 240;      // controller memory, needed for rotation
p->cfg.mem_height = 320;
p->cfg.invert = ND_TRUE;
p->cfg.order = ND_ORDER_BGR;
tft.setRotation(0);          // re-applies MADCTL
```

---

## Portable C API

The same drivers, without Arduino. This is what the 8051, PIC, MSP430, C2000
and bare-metal ARM ports use, and it is available from a sketch too.

```c
#include "core/nd_gfx.h"
#include "panels/color/nd_st7789.h"

static nd_bus   bus;
static nd_panel panel;
static nd_gfx   gfx;

nd_spi_cfg spi = { .sck = 18, .mosi = 23, .miso = ND_PIN_NONE,
                   .cs = 5, .hz = 40000000UL,
                   .mode = ND_SPI_MODE0, .bus_index = 0 };

nd_panel_cfg cfg;
nd_st7789_cfg_240x240(&cfg);

nd_bus_spi_setup(&bus, &spi, /*dc*/ 2, /*rst*/ 4, /*bl*/ ND_PIN_NONE);
nd_bus_begin(&bus);
nd_st7789_init(&panel, &bus, &cfg);
nd_gfx_init(&gfx, &panel, ND_RENDER_DIRECT, 0, 0, 0);

nd_gfx_fill_screen(&gfx, ND_BLACK);
nd_gfx_fill_rect(&gfx, 10, 10, 50, 20, ND_RED);
```

To port to a new platform, implement the ~12 functions in
[`src/core/nd_hal.h`](../src/core/nd_hal.h) — GPIO, delay, millis, and whichever
of SPI/I²C/parallel your board uses. Everything above is already portable.

### PAGE mode

For monochrome panels on very small parts: keep one band of rows instead of a
whole frame, and redraw the scene once per band.

```c
static nd_u8 band[128];   // one 8-row band of a 128x64 mono panel

nd_gfx_init(&gfx, &panel, ND_RENDER_PAGE, band, sizeof band, 8);

nd_gfx_first_page(&gfx);
do {
    draw_everything(&gfx);     // called once per band
} while (nd_gfx_next_page(&gfx));
```

That is how a 128×64 display fits in 128 bytes rather than 1 KB.
