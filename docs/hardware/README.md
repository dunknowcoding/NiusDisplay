# Hardware guides

Display wiring notes for the parts NiusDisplay targets.

| Guide | Covers |
|---|---|
| [boards.md](boards.md) | Dev boards with displays attached, and their pin traps |

## Tools in this repository

| Tool | Purpose |
|---|---|
| [`tools/compile_matrix.py`](../../tools/compile_matrix.py) | Builds the library on every installed toolchain |
| [`tools/gen_font5x7.py`](../../tools/gen_font5x7.py) | Regenerates the built-in font |

Firmware packaging belongs to
[NiusBurner](https://github.com/dunknowcoding/NiusBurner). Physical debug,
programming, recovery, and restoration are delegated to a separate
programmer/debugger tool,
so this display library does not carry a second programmer or USB/debug stack.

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
