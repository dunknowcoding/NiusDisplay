# Programming the 8051 parts

Three chips, three completely different routes. Nothing here is
hardware-verified — the parts are on order.

| Part | Route | Tool |
|---|---|---|
| **AT89S52** | SPI ISP | USBasp + ProgISP |
| **AT89C2051** | 12 V parallel | **this Nano programmer** |
| **STC89C52RC / STC15W408AS** | serial bootloader | `stcgal` + USB-TTL |

The seller's own compatibility list for the USBasp settles the first and third
rows: it names `AT89S51 AT89S52` and a long list of AVRs, and it does **not**
name the AT89C2051 or any STC part. That is not an omission — those parts have
no SPI ISP interface for it to talk to.

---

## AT89S52 — USBasp

The IDC10 header is the standard AVR ISP pinout:

```
MOSI  1  2  VCC
NC    3  4  GND
RST   5  6  GND
SCK   7  8  GND
MISO  9  10 GND
```

Wire it to the DIP40 as:

| IDC10 | AT89S52 pin | Signal |
|---|---|---|
| 1 MOSI | 6 | P1.5 |
| 9 MISO | 7 | P1.6 |
| 7 SCK | 8 | P1.7 |
| 5 RST | 9 | RST |
| 2 VCC | 40 | VCC |
| 4/6/8/10 GND | 20 | GND |

**The chip also needs a clock to be programmed at all.** An 11.0592 MHz
crystal across XTAL1/XTAL2 (pins 19/18) with two 22 pF capacitors to ground.
Without it the part does not respond and the failure looks like bad wiring.

`avrdude` does **not** speak the 8051 ISP protocol — the command bytes differ
from AVR's. Use **ProgISP** (the Windows tool usually linked by the seller),
which drives USBasp hardware and knows the AT89S5x algorithm.

---

## AT89C2051 — the Nano programmer in this directory

This part has **no ISP of any kind**. It is programmed by a 12 V parallel
algorithm, which is why a USBasp cannot touch it and why this exists.

### What makes it awkward

**There is no address bus.** The internal address counter resets when RST goes
low and advances one step per XTAL1 pulse. Programming is strictly sequential
from address 0 — you cannot seek, and rewriting one byte means walking the
counter to it again.

### Wiring

| Nano | AT89C2051 (DIP20) | Signal |
|---|---|---|
| D2–D9 | 12–19 | P1.0–P1.7 (data bus) |
| D10 | 5 | XTAL1 — counter advance |
| D11 | 6 | P3.2 `/PROG` |
| D12 | 7 | P3.3 ┐ |
| D13 | 8 | P3.4 │ mode select |
| A0 | 9 | P3.5 │ |
| A1 | 11 | P3.7 ┘ |
| A2 | — | enables the **12 V** switch onto RST (pin 1) |
| A3 | — | enables the **5 V** path onto RST (pin 1) |
| 5V / GND | 20 / 10 | VCC / GND |

### The 12 V rail

**The Nano cannot generate this.** RST/VPP needs 12 V during write and erase.
Use a small boost module or a bench supply, switched by a transistor that A2
drives. A3 drives a plain 5 V path for the modes wanting V<sub>IH</sub>.

> **Never assert A2 and A3 together** — that shorts 12 V into the Nano's 5 V
> rail and destroys it. `assertRst()` in the firmware drives both low before
> raising either, so this cannot happen from software; the hardware must not
> make it possible either.

### Use

```bash
arduino-cli compile -b arduino:avr:nano --upload -p COM5 nano_at89c2051.ino

python flash.py COM5 --signature      # ALWAYS do this first
python flash.py COM5 firmware.ihx     # erase, write, verify every byte
python flash.py COM5 --read dump.bin
```

`--signature` expects `1E 21`. Anything else means the wiring or the 12 V rail
is wrong, and it costs a second to find out before writing 2 KB.

---

## STC89C52RC and STC15W408AS — `stcgal`

Serial bootloader, not ISP. A USB-TTL adapter on P3.0/P3.1 (RXD/TXD), and the
part must be **power-cycled** to enter the loader — `stcgal` prompts and waits.

```bash
pip install stcgal
stcgal -P stc89 -p COM7 firmware.hex     # STC89C52RC
stcgal -P stc15 -p COM7 firmware.hex     # STC15W408AS
```

The STC15W408AS has an internal oscillator and needs no crystal.

---

## Debugging: what is actually possible

**None of these three parts has a debug interface.** No JTAG, no OCD, no
single-stepping, no breakpoints. That is a property of the silicon, not a gap
in the tooling, and no programmer can add it.

What genuinely works, in descending order of usefulness:

1. **NiusDispVis.** Display logic — init sequences, addressing, offsets,
   rendering — is checked on the host against a datasheet-derived model of the
   controller, before any chip is involved. Most display bugs never need to
   reach hardware.
2. **UART `printf`.** All three parts have a hardware UART on P3.0/P3.1. On the
   STC parts it is already wired to the USB-TTL used for flashing, so it costs
   nothing. On the AT89C2051 it needs its own adapter — and with 2 KB of flash,
   a few `printf`s are a measurable fraction of the budget.
3. **A GPIO as a scope trigger.** Crude, but on a part with 128 bytes of RAM it
   is sometimes all that fits.

The AT89S52 and STC parts have enough flash for real logging. The AT89C2051
does not; treat it as a target you deploy to, not one you develop on.
