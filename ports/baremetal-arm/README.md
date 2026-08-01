# NiusDisplay on bare-metal Cortex-M (STM32F103)

No CMSIS, no vendor HAL, no RTOS — `arm-none-eabi-gcc` and a linker script.
That is the claim being demonstrated: **the porting seam requires nothing.**

```bash
make          # demo.elf and demo.bin
make size
make clean
```

## Footprint

Demo: ST7789 driver, graphics, 5×7 font, hardware SPI1.

| | |
|---|---|
| text | 4772 B of 64 K |
| bss | 168 B of 20 K |

The smallest of all the ports, on the largest part — Thumb-2 code density plus
`--gc-sections`. Compare the [8051](../8051-sdcc) at 39026 B building the same
demo from the same sources.

## What this port includes that the others do not

**Its own startup.** A bare-metal target must copy `.data` to RAM and zero
`.bss` before any C runs, so this port supplies `Reset_Handler` and a vector
table rather than defining `ND_NIUSDUINO_MAIN`. NiusDuino exposes
`nd_duino_setup()` / `nd_duino_loop()` for exactly this case.

**A real millisecond clock.** SysTick drives `nd_hal_millis`, so it stays
accurate regardless of interrupt load. The 8051 and PIC ports advance their
counter from the delay path and say so; here there is a timer, so it is used.

## Three details that bite

**`KEEP` the vector table.** Nothing references it, so `--gc-sections` will
happily discard the entire thing and the part boots into nothing.

**`CRL` covers pins 0–7, `CRH` covers 8–15.** The F1 splits pin configuration
across two registers with four bits each. Indexing `CRL` with pin 12 writes
into an unrelated pin's configuration, and nothing reports it.

**Write `BSRR`, not `ODR`.** `BSRR` is atomic — low half sets, high half
resets — so there is no read-modify-write and no chance of losing a concurrent
change from an ISR. Writing `ODR` is a genuine race on a bus shared with an
interrupt.

Also, as on the F1 generally: the pull *direction* for an input comes from
`ODR`. Configuring the pin as pulled-input alone gives a pull-**down**.

## Wiring

Hardware SPI1 on port A:

| Signal | Pin | Flat number |
|---|---|---|
| SCK | PA5 | 5 |
| MISO | PA6 | 6 |
| MOSI | PA7 | 7 |
| CS | PA4 | 4 |
| DC | PA3 | 3 |
| RST | PA2 | 2 |

Pin numbers are flat: 0–15 are PA0–PA15, 16–31 are PB0–PB15.

## Clock

`ND_STM32_HCLK_HZ` defaults to 8 MHz — the HSI, straight out of reset, with no
PLL configured. Raise it after setting up your clock tree, or the SPI baud
divider and every display delay are wrong by the same factor.
