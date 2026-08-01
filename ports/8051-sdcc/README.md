# NiusDisplay on 8051 (SDCC)

A **Tier 3** target: SDCC has no C++ compiler at all, so a `.ino` can never
build here and no amount of tooling changes that. What *can* build is C that
reads like a sketch — and the NiusDisplay calls are character-for-character
identical to the Arduino version.

```bash
make          # build demo.ihx
make size     # footprint
make clean
```

## What this port actually is

`nd_hal_8051.c` implements the ~12 functions in `src/core/nd_hal.h`. That is
the whole port. Every driver, the graphics layer, the font engine and the
widget toolkit then work unchanged — nothing above that file knows it is
running on an 8051.

## Footprint

Building the demo (ST7789 driver, graphics, 5×7 font, bit-banged SPI):

| | |
|---|---|
| Code | 39026 B of 65536 |
| External RAM | 145 B |
| Stack | 223 B available |

`ND_RENDER_DIRECT` is not a preference here. A 240×240 RGB565 framebuffer is
115200 octets; this part has 256 bytes of internal RAM. Buffered rendering is
not tight on an 8051, it is impossible — which is why the render modes exist.

## Two build flags are load-bearing

Both were found by the link failing, not by reading documentation.

**`--model-large`** moves data to external RAM. Without it everything lands in
the 128 bytes of internal RAM and the link fails at once.

**`--stack-auto`** is the one that is easy to miss. SDCC defaults to *static
overlay* allocation: each function's locals get a fixed address in internal
RAM rather than a stack frame. Summed across the graphics layer that came to
**334 bytes in `nd_gfx.c` alone**, against 128 available, and the linker says
only:

```
?ASlink-Error-Could not get 334 consecutive bytes in internal RAM for area DSEG
```

`--stack-auto` makes functions reentrant so locals live on the stack, which in
the large model is external RAM. **It must be a compile flag** — passing it at
link time changes nothing, because storage class is decided when each
translation unit is compiled.

## The source list is the dead-code eliminator

On Arduino, `-ffunction-sections -Wl,--gc-sections` drops every driver a
sketch does not name. SDCC has no equivalent, so the `SOURCES` list in the
Makefile *is* the mechanism: add only the drivers you use, or the build runs
past the 64 KB code space for no benefit.

## Wiring

Bit-banged SPI on port 1:

| Signal | Pin |
|---|---|
| SCK | P1.0 |
| MOSI | P1.1 |
| CS | P1.2 |
| DC | P1.3 |
| RST | P1.4 |

`nd_hal_8051.c` maps pin numbers 0–7 to P1.0–P1.7 and 8–15 to P2.0–P2.7. A
real board substitutes its own register names; the shape is what matters.

## Timing is uncalibrated

`nd_hal_delay_us` busy-waits, tuned for a 12 MHz crystal with the classic
12-clock machine cycle. A different clock or a modern single-cycle core needs
`ND_8051_LOOPS_US` adjusted — and an ST7735 with a short sleep-out works warm
and fails cold, which is a miserable thing to debug.

`nd_hal_millis` is advanced by the delay path rather than a timer interrupt.
That is honest for a port with no timer configured and sufficient for the
e-paper BUSY timeouts, which only measure spans containing delays. A port
needing a real clock should drive the counter from a timer ISR.

## Not wired here

Parallel returns `ND_ERR_UNSUPPORTED` rather than silently succeeding, so a
caller discovers at `begin()` that this port cannot drive a parallel panel
instead of watching a blank display and suspecting the wiring.

## I²C

Bit-banged, open-drain, on `P1.0` (SCL) and `P1.1` (SDA). `demo_oled.c` drives
a 128×64 SSD1306 with it. Two things here are load-bearing:

**The master never drives a line high.** It pulls low, or releases and lets the
pull-up do the rest. On a quasi-bidirectional 8051 port that is free — writing 1
enables the weak pull-up and leaves the pin readable — but a port to a chip with
a direction register must make "release" mean *switch to input*.

**Port writes go through a software latch shadow, and must.** `P1 |= mask` with
a runtime mask compiles to `MOV A,_P1 / ORL A,R7 / MOV _P1,A`, and that first
instruction reads the **pins**. Any line a device is holding low is read as 0
and written straight back into the latch, so the CPU starts driving a pin it
only meant to leave released. On I²C this happens every transaction: the display
pulls SDA low to acknowledge, the next `P1 |= scl_mask` latches SDA low too, and
framing collapses one bit later. Two bytes of RAM fix it.

## The real limit on this part is CALL DEPTH

Not flash, and not RAM. `--stack-auto` gives every reentrant function a real
stack frame, and the whole stack is the **223 bytes** between `0x21` and the top
of internal RAM. The deepest chain the library has is:

```text
loop -> draw -> nd_gfx_next_page -> nd_gfx_flush -> oled_flush
     -> nd_bus_data -> i2c_data -> nd_hal_i2c_write -> i2c_octet
```

Measured peak stack pointers on the 128×64 OLED demo, under
instruction-level simulation:

| Arrangement | Peak SP | Result |
| --- | --- | --- |
| Band loop called from `setup()` | `0xFD` | overflows into register bank 0, resets |
| Band loop called from `loop()` | `0xF5` | runs, 10 bytes spare |

`setup()`'s own live locals are what tipped it. Two things that look like they
should help do not:

- **Shrinking `oled_flush`'s chunk buffer.** SDCC cannot put an array in a
  reentrant function's stack frame and places it in xdata, so halving it from
  32 to 16 moved the peak SP by exactly zero.
- **`--xstack`.** It needs SDCC's helper library rebuilt with the same flag; the
  shipped `mcs51` libs have no xstack `__divsint` or `__mullong`, so the link
  fails outright.

What does help is removing frames from *above* the flush path, and avoiding
32-bit arithmetic — `(nd_u32)y * row_octets` called `__mullong` eight times per
output octet for values that never exceed a few thousand.

For anything smaller than this part, use the segment path: `nd_seg8051.c` is
409 bytes of assembly and needs no stack to speak of.
