# NiusDisplay on PIC16/PIC18 (Microchip XC8)

**Tier 3.** XC8 has no C++ compiler at all — verified by running it, not
assumed — so a `.ino` can never build here. What builds is C that reads like a
sketch, via [NiusDuino](../../src/compat/NiusDuino.h).

```bash
make          # build demo.hex
make clean
```

## Footprint

Demo: ST7789 driver, graphics, 5×7 font, bit-banged SPI, on a PIC18F4520.

| | |
|---|---|
| Program | 16176 B of 32768 — **49.4%** |
| Data | 377 B of 1536 — **24.5%** |

## Why the render modes exist

This is the target that makes the case. A 240×240 RGB565 framebuffer is
**115200 octets**; a PIC16F1939 has **1024 bytes of RAM**. That is not tight,
it is two orders of magnitude out.

`ND_RENDER_DIRECT` — no buffer, each primitive opens a window and streams — is
the only thing that can work, and it is why `nd_gfx` has three modes rather
than one.

## Three PIC-specific traps, all silent when wrong

**Write `LAT`, read `PORT`.** Writing `PORT` is a read-modify-write of the
*pins*, so on a loaded or capacitive line the value read back is not what was
last written and adjacent bits get corrupted. This is the classic PIC
read-modify-write hazard, and on a bit-banged SPI bus it presents as
intermittently wrong pixels rather than as an obvious fault.

**`TRIS` is inverted.** A *set* bit means **input**, the opposite of every
other family here. Treating it as a direction register the usual way round
leaves every pin an input and the display simply never responds.

**`TMP` may not be writable under `make`.** Same as the MSP430 port: on
Windows it can resolve to `C:\WINDOWS`, and the failure looks like a broken
toolchain. The Makefile pins `TMPDIR`.

## The source list is the dead-code eliminator

Like SDCC and unlike GCC, XC8 has no `--gc-sections`. The `SOURCES` list in
the Makefile *is* the mechanism — on a part with 32 KB of program memory,
adding a driver the demo never calls is not free.

XC8 does report what it dropped, as a wall of `warning: (520) function "..." is
never called`. That is informational, not a problem: it is listing the HAL
entry points and library functions this particular demo does not reach.

## Wiring

Bit-banged SPI on PORTB:

| Signal | Pin |
|---|---|
| SCK | RB0 |
| MOSI | RB1 |
| CS | RB2 |
| DC | RB3 |
| RST | RB4 |

Pin numbers are flat: 0–7 are RB0–RB7, 8–15 are RC0–RC7.

SPI is bit-banged rather than using MSSP because the peripheral's pin
assignment differs across the family and hard-coding one would make this port
board-specific. A real board should switch to MSSP — the difference on a
full-screen fill is substantial.

## Clock

`_XTAL_FREQ` defaults to 8 MHz. Set it to match your oscillator or every
display delay is wrong by the same factor — and an ST7735 with a short
sleep-out works warm and fails cold.
