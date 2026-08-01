# NiusDisplay on MSP430 (msp430-elf-gcc)

MSP430 is also a **Tier 1** target through the maintained TI cores fork, so a
real `.ino` works there. This port is for the other half of the audience: no
Arduino IDE, no core, just `msp430-elf-gcc` and a Makefile.

```bash
make          # build demo.elf
make size
make clean
```

## Footprint

Demo: ST7789 driver, graphics, 5×7 font, hardware SPI on USCI_B0.

| | |
|---|---|
| text | 6556 B |
| data | 98 B |
| bss | 146 B |

Worth comparing with the [8051 port](../8051-sdcc), which builds the *same*
demo from the *same* sources at **39026 B**. The difference is not the CPU —
it is `--gc-sections`. Here the whole library is handed to the linker and
everything unused is removed; SDCC has no equivalent, so that port's Makefile
must list sources by hand.

## Two things TI does not make obvious

**The device headers are a separate download.** `msp430-gcc` ships the
compiler only. Without `msp430-gcc-support-files` the build stops at:

```
msp430.h: No such file or directory
```

which reads as a broken install rather than a missing second package. Unpack
it beside the toolchain and point `SUPPORT` at it.

**`TMP` may not be writable under `make`.** On Windows it can resolve to
`C:\WINDOWS`, and GCC then fails with:

```
Cannot create temporary file in C:\WINDOWS\: Permission denied
```

which looks like a toolchain fault and is an environment one. The Makefile
pins `TMPDIR` to the build directory so the question never arises.

## The pull-up trap

On MSP430 the pull *direction* comes from the output register while `REN`
merely enables the resistor. Setting `REN` alone gives a pull-**down**,
because `OUT` defaults low — which presents as a button stuck pressed, or a
touch controller that never releases. `nd_hal_gpio_config` sets both.

## Wiring

Hardware SPI on USCI_B0:

| Signal | Pin | Flat number |
|---|---|---|
| MOSI | P3.0 | 16 |
| MISO | P3.1 | 17 |
| SCK | P3.2 | 18 |
| CS | P2.0 | 8 |
| DC | P2.1 | 9 |
| RST | P2.2 | 10 |

Pin numbers are flat: 0–7 are P1.0–P1.7, 8–15 are P2.0–P2.7, and so on.

## Clock

`ND_MSP430_MCLK_HZ` defaults to 1 MHz, the power-on DCO. Raise it to match
your clock setup or every display delay is wrong by the same factor — and an
ST7735 with a short sleep-out works warm and fails cold.

`nd_hal_millis` is advanced by the delay path rather than a timer interrupt.
Sufficient for the e-paper BUSY timeouts, which only measure spans containing
delays; a port needing a real clock should drive the counter from a timer ISR.

## Not wired here

I²C and parallel return `ND_ERR_UNSUPPORTED` rather than silently succeeding,
so a caller discovers at `begin()` that this port cannot drive an I²C panel
instead of watching a blank display and suspecting the wiring.
