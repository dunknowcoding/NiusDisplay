# Hardware guides

Programming and wiring for the parts NiusDisplay is developed against.

| Guide | Covers |
|---|---|
| [programming-8051.md](programming-8051.md) | AT89S52, AT89C2051, STC89C52RC, STC15W408AS |
| [programming-pic.md](programming-pic.md) | PIC12F675, PIC16F877A via PICkit 3 |
| [boards.md](boards.md) | Dev boards with displays attached, and their pin traps |

## Tools in this repository

| Tool | Purpose |
|---|---|
| [`tools/at89c2051_prog/`](../../tools/at89c2051_prog/) | Nano-hosted 12 V parallel programmer for the AT89C2051 |
| [`tools/compile_matrix.py`](../../tools/compile_matrix.py) | Builds the library on every installed toolchain |
| [`tools/gen_font5x7.py`](../../tools/gen_font5x7.py) | Regenerates the built-in font |

## Status

**Nothing in these guides is hardware-verified.** The parts are on order. Pin
assignments come from silkscreens, datasheets, seller documentation and — where
noted — community reports. Anything unconfirmed says so at the point it
matters.

## The one rule worth stating up front

**Trust GPIO numbers, never board silkscreen "D" labels.** The NodeMCU OLED
board in [boards.md](boards.md) is the case in point: its own demo firmware
prints `D5=GPIO12`, while the standard NodeMCU mapping is `D5=GPIO14`. Both
describe the same physical wiring; only the labels disagree. Every
configuration in this repository is written in GPIO numbers for that reason.
