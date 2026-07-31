# Troubleshooting

Symptom first. Every entry here is a fault that real people hit with real
modules, and most are one configuration field rather than a bug.

> A note on honesty: no NiusDisplay driver has yet been run against physical
> hardware. Drivers are verified by diffing their byte stream against the
> controller datasheet. If something here does not match your experience, the
> datasheet reading is a candidate for being wrong — please report it.

---

## Nothing appears at all

Work down this list; it is ordered by how often each is the cause.

**1. Is it 3.3 V?** Most ST7789, ST7735 and GC9A01 boards have no regulator and
no level shifter. Feeding them 5 V from an UNO can destroy them. If your board
has a `VCC` pin and no visible regulator, it is a 3.3 V part.

**2. Did `begin()` return `false`?** It is not decorative:

```cpp
if (!tft.begin()) {
  Serial.println("init failed");   // wrong module id, or the bus refused
  while (1) delay(1000);
}
```

`begin()` returns `false` when the module id is unknown, or when the module is
in the database but its driver is not written yet. It never guesses.

**3. Is the backlight on?** A working panel with a dark backlight looks exactly
like a dead one. `BLK`/`LED` usually wants 3.3 V. If you wired it to a pin,
pass that pin as `bl` and the library turns it on after init — deliberately
*after*, so you never see a frame of uninitialised noise.

**4. Is `DC` on the pin you think?** Command/data is carried on that line, and
if it is wrong the panel receives every byte with the wrong meaning. It fails
silently: no error, no output.

**5. Try a slower clock.** Long jumper wires do not survive 40 MHz.

```cpp
NiusTFT tft(MODULE, CS_PIN, DC_PIN, RST_PIN, -1, 8000000UL);   // 8 MHz
```

---

## The image is shifted by a few pixels

This is the single most common display fault, and it is never random.

Your controller's memory is larger than the glass, and the visible window sits
at an offset inside it. Pick the wrong module and you get the wrong offset.

| Module | Offset | Symptom if you use the wrong one |
|---|---|---|
| ST7789 1.69" 240×280 | `0, 20` | image 20 rows high, band at the bottom |
| ST7789 1.14" 135×240 | `52, 40` | shifted left and up |
| ST7789 1.9" 170×320 | `35, 0` | shifted left |
| ST7735 green tab | `2, 1` | 2 px band on one edge |
| ST7735 red tab | `0, 0` | — |
| ST7735 0.96" 80×160 | `26, 1` | badly shifted |
| SH1106 128×64 | `2, 0` | 2 px offset plus edge noise |

**Measure your glass** and choose the matching `ND_MOD_*`. If none fits, set the
offsets by hand:

```cpp
nd_panel *p = tft.panel();
p->cfg.col_start = 0;
p->cfg.row_start = 20;
tft.setRotation(0);        // re-applies MADCTL after the change
```

---

## The image shifts only when rotated

The offset is right at 0° and wrong at 180°, or vice versa.

The visible window sits at one end of controller memory, so rotating moves it
to the *other* end — and the slack there is not always the same number. On the
135×240 ST7789 the configured offset is 52 but the far-edge slack is 53.

NiusDisplay computes this from `mem_width`/`mem_height`, so if you set custom
offsets you **must** also set the controller memory size:

```cpp
p->cfg.mem_width  = 240;   // ST7789 memory, not the panel size
p->cfg.mem_height = 320;
```

Leaving these at a wrong value is exactly what makes rotation-dependent
shifting appear.

---

## Colours are inverted (a photographic negative)

One field:

```cpp
tft.invert(true);    // or false
```

Most IPS ST7789 modules need inversion **on**. Most ST7735 boards need it
**off**. The 0.96" 80×160 ST7735 is the exception in its family and needs it on.

---

## Red and blue are swapped

The panel is wired BGR while the controller defaults to RGB.

```cpp
tft.panel()->cfg.order = ND_ORDER_BGR;
tft.setRotation(0);        // re-applies MADCTL
```

ILI9341, GC9A01 and the ST7735 family are BGR by default in the database.
ST7789 modules are usually RGB.

A quick check: fill the screen red. If you get blue, flip the order.

---

## Colours look faded or washed out

The gamma tables were never written, so the panel is on its power-on defaults.
NiusDisplay's ST7789 and ST7735 init sequences both set gamma, so if you see
this with a NiusDisplay driver, please report it — it means the sequence is not
reaching the panel.

---

## Text is scrambled or mirrored in groups of 8

Bitmap data is being read LSB-first when it should be MSB-first. Every font and
image converter in common use is MSB-first, and so is `drawBitmap()`. If you
generated data with a custom tool, check its bit order.

---

## The display works when warm but not from cold

A reset or sleep-out delay is too short. ST7735 needs **500 ms** after
`SLPOUT`, against 120 ms for ST7789 — a genuinely large difference, and one of
the more common reasons an ST7735 driven by ST7789-derived code is flaky.

NiusDisplay uses the datasheet values. If you wrote a custom init sequence,
check the waits.

---

## It works alone but breaks when I add an SD card

Your module probably has **no CS pin**. The common ST7789 240×240 board ties
chip-select low permanently, so it responds to every byte on the bus, including
traffic meant for the SD card.

No software can fix this. Options: use a module with a CS pin, put the panel on
a separate SPI bus, or gate its CS with a spare pin and a transistor.

If your board *does* have CS and you are sharing the bus, wrap foreign
transfers:

```cpp
nd_bus_select(tft.bus(), 0);   // release the panel
sd.read(...);
nd_bus_select(tft.bus(), 1);   // take it back
```

---

## Out of memory, or the sketch will not link

**On AVR:** you asked for a framebuffer. A 240×240 RGB565 buffer is 115200
bytes and an UNO has 2048. Do not call `useBuffer()`; the default DIRECT mode
needs no buffer at all and works fine.

**On ESP32:** `region 'dram0_0_seg' overflowed`. A large *static* array
competes with the WiFi and BT stacks for a fixed segment. Allocate on the heap
instead:

```cpp
uint8_t *fb = (uint8_t *)malloc(tft.bufferSize());
if (fb) tft.useBuffer(fb, tft.bufferSize());   // else stays in DIRECT mode
```

---

## Drawing is slow

- **Use `fillRect()` rather than looping `drawPixel()`.** In DIRECT mode
  `fillRect()` opens one window and streams; per-pixel drawing repeats the
  full CASET/RASET/RAMWR handshake for every pixel. On a full screen that is
  the difference between one operation and 76800.
- **Raise the SPI clock** once wiring is short: `40000000UL` is typical, and
  some boards manage 80 MHz.
- **Use a framebuffer** where RAM allows, so only changed regions are pushed.

---

## My module is not in the database

Use the closest preset and override what differs:

```cpp
NiusTFT tft(ND_MOD_ST7789_240X240_1IN3, CS, DC, RST);
tft.begin();

nd_panel *p = tft.panel();
p->cfg.width      = 240;
p->cfg.height     = 280;
p->cfg.mem_width  = 240;    // controller memory, not glass
p->cfg.mem_height = 320;
p->cfg.col_start  = 0;
p->cfg.row_start  = 20;
p->cfg.invert     = ND_TRUE;
p->cfg.order      = ND_ORDER_RGB;
tft.setRotation(0);
```

Once it works, please open an issue with the silkscreen text, a photo, and the
values you found — that is exactly how the database grows, and a confirmed
entry spares the next person the same evening.

**Entries are never added from a product listing alone.** Listings copy each
other, and a wrong offset in the database is worse than a missing one: the
library would be asserting knowledge it does not have.

---

## The silkscreen says one controller but it behaves like another

This genuinely happens. A module marked ST7735 has been found to carry a
GC9106; the `ESP32-2432S028R` "Cheap Yellow Display" ships with ILI9341,
ST7789V *or* ILI9342 under one product name.

Try the other controller's driver. If a different one works, report it — the
database is keyed by module precisely so that a lying silkscreen can be
corrected in one place.
