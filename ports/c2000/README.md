# NiusDisplay on TI C2000 (cl2000)

The strangest target in the library, and the one that shaped `nd_types.h`.

```bash
make          # compile objects
make clean
```

## `CHAR_BIT` is 16

There is no 8-bit type on a C28x **at all**. `char`, `uint8_t` and
`unsigned char` are all 16 bits wide, and `sizeof(int)` is 1. Two consequences,
both silent-corruption bugs if ignored:

- A "byte buffer" costs **twice the RAM**, and its elements are not octets — so
  pointer arithmetic and `memcpy` over a framebuffer are wrong.
- A display wants **octets on the wire**. Every packed pixel format therefore
  needs real pack/unpack rather than a cast.

This is why the entire library goes through `ND_OCTET_GET` / `ND_OCTET_SET`
rather than indexing arrays. On every other target those compile away to
nothing; here they do real work.

`nd_hal_spi_write` is where that abstraction is paid for. `data` is an array of
16-bit words each holding two packed octets, so `data[i]` would return the
wrong thing for odd `i` and read past the end for large ones.

## The peripheral detail no portable code can know

SPI-A is configured for **8-bit characters**, and expects them **left-justified**
in the transmit register while delivering received ones **right-justified**.
Leaving the character length at 16 would put two octets of padding on the wire
for every intended one, and the panel would see a stream of interleaved zeros.

## Why this stops at objects

Linking a C2000 image needs a device-specific command file and the TI runtime
for the exact part, neither of which ships with the compiler. Producing a
`.out` here would mean inventing a memory map for a board nobody has.

All 11 translation units compile clean. Drop the objects into a CCS project
with your board's `.cmd` file.

## Tier 2, not Tier 3

Unlike SDCC, XC8 and XC16, **`cl2000` has a C++ compiler** — verified by
compiling abstract bases, virtual dispatch and templates. So C2000 is a
candidate for a NiusDisplay-authored Arduino core, which is P8. This port is
the plain-C route that works today.

## Wiring

| Signal | Pin |
|---|---|
| SIMO | GPIO16 |
| CLK | GPIO18 |
| CS | GPIO0 |
| DC | GPIO1 |
| RST | GPIO2 |

## Clock

`ND_C2000_LSPCLK_HZ` defaults to 22.5 MHz (90 MHz SYSCLK / 4). Set it to match
your clock tree or every display delay is wrong by the same factor.
