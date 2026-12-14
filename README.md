<div align="center">

# NiusDisplay

### One display library for every board — colour TFT, OLED, character LCD, LED matrix, e‑paper and touch

[![license](https://img.shields.io/badge/license-Apache--2.0-blue)](LICENSE)
[![status](https://img.shields.io/badge/status-P9%20FPGA-blue)](#project-status)
[![arduino](https://img.shields.io/badge/Arduino%20targets-17%20compile--verified-success)](#verified-platforms)
[![baremetal](https://img.shields.io/badge/bare--metal-9%20toolchains-success)](#verified-platforms)
[![drivers](https://img.shields.io/badge/drivers-16%20controllers-success)](#verified-platforms)
[![hardware](https://img.shields.io/badge/hardware-not%20yet%20verified-lightgrey)](#what-verified-means-here)

*A portable C99 core behind a 12‑function HAL. Arduino is one binding, not the foundation.*

</div>

---

> ### ⚠️ Project status
>
> **P9 — seven device classes, and an 8051 that runs Arduino sketches.**
> Sixteen drivers: **ST7789, ST7735, ILI9341, ILI9486, ILI9488, ST7796,
> GC9A01** (colour), **SSD1306, SH1106, PCD8544** (mono), **SSD1680**
> (e-paper), **HD44780** (char LCD), **MAX7219** (LED matrix), **TM1637**
> (7-segment), **XPT2046** and **FT6x36** (touch). Plus the **NiusUI** widget
> toolkit — which compiles on an 8051 — a **NiusDuino** shim with five
> bare-metal ports, an **Arduino core for the 8051** built on IAR, and a
> synthesisable **SPI master** in Verilog.
>
> **No display hardware has been connected to any of this.** Every driver is
> `simulation-verified` — its byte stream is diffed against the controller
> datasheet, and rendered so the result can be looked at — and explicitly
> *not* `hardware-verified`.
>
> This README documents what has actually been verified, and is updated as each
> phase lands. It is not a description of an intended future state.

---

## Why another display library

Every incumbent owns one slice, and none spans them:

| Library | Strength | Gap |
|---|---|---|
| Adafruit_GFX | portable, ubiquitous | thin controller coverage, slow |
| TFT_eSPI | fast | ESP‑centric; author now [recommends moving off it](https://github.com/Bodmer/TFT_eSPI/issues/3770) |
| LovyanGFX | excellent, fast | ESP32 / SAMD / RP2040 only |
| Arduino_GFX | widest controller list | no touch, e‑paper or LED‑matrix story |
| U8g2 | owns monochrome | no colour |
| GxEPD2 | owns e‑paper | e‑paper only |

None of them run on 8051, PIC or a C2000 DSP.

### The real problem is variant chaos, not drawing primitives

Buying a display module is a lottery, and this is what actually costs people evenings:

- ST7735 boards ship as red / green / black "tab" variants with different offsets, and a
  black‑tab panel [often only works configured as green tab](https://github.com/Bodmer/TFT_eSPI/issues/1113).
- A module [silkscreened ST7735 turned out to be a GC9106](https://github.com/Bodmer/TFT_eSPI/discussions/1310).
- `ESP32-2432S028R` "Cheap Yellow Display" ships with [ILI9341, ST7789V *or* ILI9342](https://github.com/esphome/esphome/issues/13338) under one product name.
- ST7789 needs a different `colstart`/`rowstart` per module, and the common AliExpress
  240×240 board [has no CS pin at all](https://github.com/Bodmer/TFT_eSPI/issues/1758).
- SH1106 is 132 columns behind a 128 px window, so SSD1306 code yields a
  [2‑pixel offset with edge noise](https://github.com/ThingPulse/esp8266-oled-ssd1306/issues/119).
- MCUFRIEND UNO shields [return bogus IDs like `0xD3D3`](https://github.com/prenticedavid/MCUFRIEND_kbv/issues/132).

So NiusDisplay's headline feature is a **module database keyed by what is printed on the
PCB**, not a chip list. You name your module; offsets, inversion, colour order and MADCTL
follow automatically.

---

## API shape

Two tiers, so beginners are not forced through advanced configuration and advanced users
are not boxed in. Full reference: **[docs/API.md](docs/API.md)**.

```cpp
// BASIC — name the module and give it pins. Offsets, inversion, colour
// order and MADCTL all follow from the module.
#include <NiusDisplay.h>

//        module                       cs  dc  rst
NiusTFT tft(ND_MOD_ST7789_240X240_1IN3, 10,  9,   8);

void setup() {
  if (!tft.begin()) while (1) delay(1000);   // never guesses; check it
  tft.fillScreen(NIUS_BLACK);
  tft.setCursor(10, 10);
  tft.println("Hello");
}
```

```cpp
// ADVANCED — supply a framebuffer, then override anything the database set.
uint8_t *fb = (uint8_t *)malloc(tft.bufferSize());
if (fb) tft.useBuffer(fb, tft.bufferSize());     // else stays in DIRECT mode
tft.begin();

nd_panel *p = tft.panel();
p->cfg.col_start = 0;
p->cfg.row_start = 20;
p->cfg.mem_width = 240;      // controller memory — needed for rotation
p->cfg.mem_height = 320;
p->cfg.order = ND_ORDER_BGR;
tft.setRotation(0);          // re-applies MADCTL
```

`NiusTFT` inherits Arduino's `Print`, so `print()`, `println()`, floats and
`print(n, HEX)` all work on the display.

**The universal API stops where the hardware does, on purpose.** Every
*pixel-addressable* device shares the `NiusSurface` base and takes identical
drawing calls — `NiusTFT`, `NiusOLED` and `NiusMatrix` today, `NiusEPaper`
later. An 8×8 LED matrix genuinely runs the same `fillRect` and font engine as
a 240×320 TFT.

`NiusCharLCD` deliberately does **not**. An HD44780 stores character *codes*,
not pixels; there is no way to set an arbitrary dot, and the only route to a
custom shape is its eight CGRAM glyphs. So it inherits `Print` and shares
`clear()`, `setCursor()` and `setBrightness()` — the parts that are genuinely
universal — and simply has no `drawRect`. A rectangle that compiles and
silently does nothing would be worse than one that does not compile.

Three render modes serve everything from a 2 KB AVR to an ESP32, behind one drawing API:

| Mode | Buffer | For |
|---|---|---|
| `ND_RENDER_DIRECT` | none | colour TFT on AVR / 8051 / PIC16 |
| `ND_RENDER_PAGE` | N‑row band, looped | mono OLED on tiny RAM |
| `ND_RENDER_FULL` | full framebuffer | ESP32 / RP2040 / nRF52 / PIC32 |

---

## Platform support model

"Arduino support" is two separable things: the Arduino **API** (just C++ source) and an
Arduino **core** (`boards.txt` + `platform.txt` + variants + uploader). Arduino Inc.
publishes no cores for exotic chips — third parties do.

**The Arduino builder has no GCC requirement.** The official STM8 core is driven by
Cosmic's proprietary compiler and still ships a full `cores/arduino/`. The only real
blocker is C++, because `.ino` files are compiled as C++ — and that splits the targets
cleanly.

| Tier | Meaning | Targets |
|---|---|---|
| **1** | Arduino IDE, existing core | AVR · ESP32/S2/S3/C3/C6 · ESP8266 · RP2040/RP2350 · SAMD · SAM · nRF52 · STM32 · UNO R4 · mbed · Silicon Labs · PIC32 · MSP430 |
| **2** | Arduino IDE, core **we author** | 8051 (IAR `--eec++`) · TI C2000 (`cl2000`) · NEORV32 soft core |
| **3** | Arduino‑*style* C + makefile | 8051 (SDCC) · PIC16/18 (XC8) · PIC24/dsPIC33 (XC16) |
| **4** | HDL | FPGA IP core, instantiated in Verilog/VHDL |

Tier 3 exists because SDCC, XC8 and XC16 have **no C++ compiler at all** — verified by
running them, not assumed. Those targets get [`NiusDuino`](src/compat/NiusDuino.h), a
pure‑C99 shim so code still reads as a sketch with `setup()`/`loop()` and identical
NiusDisplay calls.

**Five Tier 3 ports build today**, each one file implementing the ~12‑function HAL:

| Port | Toolchain | Code | RAM |
|---|---|---|---|
| [bare‑metal ARM](ports/baremetal-arm) | arm‑none‑eabi‑gcc | 4772 B | 168 B |
| [MSP430](ports/msp430) | msp430‑elf‑gcc | 6556 B | 146 B |
| [PIC18](ports/pic-xc8) | XC8 | 16176 B | 377 B |
| [8051](ports/8051-sdcc) | SDCC | 39026 B | 145 B |
| [C2000](ports/c2000) | cl2000 | 11 objects | — |

Same demo, same sources — an ST7789 driver with graphics and the font engine. The spread
is the *toolchain*, not the silicon: SDCC and XC8 have no `--gc-sections`, so their
Makefiles list sources by hand.

---

## Verified platforms

Run the matrix yourself — it is the definition of "universal" used here:

```bash
python tools/compile_matrix.py
```

**Arduino — 17 compile‑verified:** `avr_uno` · `avr_mega` · `avr_1284` · `esp32` ·
`esp32s3` · `esp32c3` · `esp8266` · `rp2040` · `rp2350` · `nrf52` (ArduinoNRF) ·
`nrf52` (mbed) · `samd` · `uno_r4` · `stm32` · `pic32` · `msp430` · `silabs`

**Bare metal — 9 compile‑verified:** SDCC 8051 · IAR 8051 · TI C2000 · MSP430‑GCC ·
RISC‑V GCC · arm‑none‑eabi · XC8 · XC16 · XC32

Every library source is compiled on **all nine**, not just a smoke file — that is the
`core` group of the matrix.

**FPGA — 2 verified:** Verilator lint · Icarus Verilog

**Examples — compiled on UNO, ESP32 and RP2040.** The AVR figures matter most,
because they are what the DIRECT render mode exists to make possible:

| Sketch | Device | Flash (of 32 KB) | RAM (of 2 KB) |
|---|---|---|---|
| `tm1637_clock_basic` | 4-digit 7-segment | 4126 B — 12% | 314 B — 15% |
| `hd44780_menu_adv` | 20×4 char LCD | 7586 B — 23% | 646 B — 31% |
| `max7219_scroll_basic` | 32×8 LED matrix | 10806 B — 33% | 597 B — 29% |
| `st7789_hello_basic` | 240×240 TFT | 12212 B — 37% | 525 B — 25% |
| `ssd1306_text_basic` | 128×64 OLED | 13566 B — 41% | 1661 B — 81% |
| `gc9a01_gauge_basic` | 240×240 round TFT | 14954 B — 46% | 715 B — 34% |
| `st7789_hello_adv` | 240×240 TFT, buffered | 17058 B — 52% | 994 B — 48% |
| `xpt2046_touch_basic` | 240×320 TFT + touch | 18210 B — 56% | 743 B — 36% |
| `ui_button_basic` | full touch UI, 6 widgets | 24998 B — 77% | 1022 B — 49% |

A 240×240 colour TFT, an animated round gauge, a scrolling LED matrix and a
four-row menu — all from an UNO. The OLED is the outlier and unavoidably so: a
monochrome panel has no random access, so its 1 KB buffer is mandatory.

**Not available:** STM8 — core 1.0.0, the only version published, cannot build even an
empty sketch under arduino‑cli 1.5.1. It is reported as `SKIP` **with its reason** by the
matrix, never silently omitted.

### Tier 2 feasibility is proven, not assumed

The boldest claim in the plan — an Arduino core for the 8051 — rests on that compiler
handling real C++. It does:

```text
IAR icc8051 --eec++   abstract base + virtual dispatch + templates
                      →  93 bytes CODE, 8 bytes IDATA
TI cl2000 -v28        same source  →  object produced
```

---

## What "verified" means here

**No display hardware is currently connected to any of these boards.** Every claim carries
one of three honest labels, and they are not interchangeable:

| Label | Means |
|---|---|
| `compile-verified` | builds cleanly on that real toolchain |
| `simulation-verified` | the emitted byte stream matches a datasheet‑derived golden trace **and** the rendered frame was inspected in NiusDispVis |
| `hardware-verified` | ran on a physical panel |

Simulation validates a **driver against a datasheet**. It cannot validate a datasheet
against silicon, and it cannot see signal integrity, voltage levels, pull‑ups, drive
current, power sequencing or backlight wiring — nor the lot‑to‑lot variation of cheap
clone modules, which is the very chaos the module database exists for.

Expect a round of fixes when real panels arrive. Nothing will be relabelled
`hardware-verified` until it has actually run on one.

---

## Repository layout

```text
src/            the only tree Arduino compiles
  core/         nd_hal.h (porting seam) · bus · panel · gfx · text · canvas · colour · touch
  panels/       color | mono | epaper | led | char
  touch/  modules/  ui/  compat/  platform/arduino/
examples/       <module>_<function>_basic | _adv
ports/          8051 · PIC · MSP430 · C2000 · bare-metal ARM · RISC-V
cores/          Tier-2 Arduino board packages we author
hdl/            FPGA IP + Verilator testbenches
tools/          toolchain registry, compile matrix, converters
tests/          host unit tests + golden traces
```

### Hardware guides

| Guide | Covers |
|---|---|
| [docs/hardware/boards.md](docs/hardware/boards.md) | Boards with displays attached, and their pin traps |

Toolchains live outside the repository. Set `EMBD_TOOLCHAINS` to your chosen
toolchain root. Image building and packaging belong to
[NiusBurner](https://github.com/dunknowcoding/NiusBurner); physical debug,
programming, recovery, and restoration are delegated to a separate
programmer/debugger tool.

For a local check, run `python3 tools/compile_matrix.py --group tests`
from the repository root with a C compiler installed. The [host tests](tests/)
exercise drawing and trace contracts. A passing run does not establish
panel timing, colors or controller wiring.

NiusDispVis is a separate companion simulator. It is not included in this
repository and the host tests do not require it.

NiusDisplay is also a `nobro-display` ecosystem member. The bounded integration
and honest maturity boundary are documented in
[docs/NOBRO_RTOS.md](docs/NOBRO_RTOS.md).

---

## Licence

Apache‑2.0. Drivers are clean‑room implementations written from manufacturer datasheets.
Projects studied as prior art for real‑world module quirks are credited in [NOTICE](NOTICE);
no code was taken from any of them.

<div align="center">
<sub>Built by <b>dunknowcoding</b> · <a href="https://www.youtube.com/@NiusRobotLab">NiusRobotLab</a></sub>
</div>

### Waveshare 1.83 inch LCD Module, Rev2 only

Check the revision before connecting. The [product page](https://www.waveshare.com/wiki/1.83inch_LCD_Module)
lists **NV3030B 240×280** for Rev1 and **ST7789P 240×284** for Rev2.
Only Rev2 uses `ND_MOD_WAVESHARE_1IN83_REV2`. It has a different portrait
origin from the 1.69 inch ST7789V2 board. The profile follows the
[vendor Rev2 examples](https://files.waveshare.com/wiki/1.83inch-LCD-Module/LCD_1.83_Code_Rev2.zip).
The [connector schematic](https://files.waveshare.com/wiki/1.83inch-LCD-Module/1.83inch_LCD_Module-Sch.pdf)
labels VCC, GND, DIN (MOSI), CLK (SCK), CS, DC, RST and BL. Follow the labels on
the PCB, not cable colours. Use the default hardware SPI pins on STM32duino.
Run `waveshare_183_rev2` and check all four edges, RGB order and inversion.
This is a source-verified profile, pending a panel test.

### Waveshare 1.47inch LCD Module

Select `ND_MOD_WAVESHARE_1IN47` for the [172 × 320 ST7789V3 module](https://www.waveshare.com/wiki/1.47inch_LCD_Module).
The [vendor demo](https://files.waveshare.com/upload/8/8d/LCD_Module_code.zip)
uses a 34-column origin in portrait and a 34-row origin in landscape
(`Arduino/LCD_1inch47/LCD_Driver.cpp`). The 170 × 320 profile uses 35.

Check the [connector schematic](https://files.waveshare.com/upload/c/c5/1.47inch_LCD_Module_SchDoc.pdf)
and the labels on your board. Match VCC and logic levels. DIN and CLK use
hardware SPI MOSI and SCK. The sketch arguments select host CS, DC and RST.
Check BL separately. Do not infer the connector order from cable colours.

The `waveshare_147` example cycles four rotations. Check the entire white
border and the red, green and blue markers at the top left, top right and
bottom left respectively. Geometry is tested in software. Initialization,
colour and backlight still need confirmation on the exact carrier.
