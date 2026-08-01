/*
 * NiusDisplay on an 8051 - SSD1306 OLED over bit-banged I2C.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * The companion to demo.c, and the more REALISTIC of the two. A 240x240 SPI
 * TFT on an 8051 is possible but pointless -- measured at roughly 330 octets
 * per second, one frame takes about six minutes. A 128x64 OLED is 1024 octets
 * per frame, which this part refreshes in a second or two, and it is what
 * these boards are actually paired with.
 *
 * It is also the demo that exercises PAGE rendering. The SSD1306 is organised
 * as 8 pages of 128 columns, one octet per page-column, so a single page is
 * 128 bytes -- small enough to buffer on a part with 256 bytes of internal
 * RAM. Draw into the band, flush it, move to the next. That is the entire
 * reason ND_RENDER_PAGE exists.
 *
 *   make -f Makefile.oled        build
 *   make -f Makefile.oled size   report code and RAM usage
 *
 * WIRING (bit-banged I2C on P1)
 *   P1.0 SCL   P1.1 SDA
 *
 * Both lines need pull-ups. Every SSD1306 breakout has them fitted, so in
 * practice two wires plus power is the whole connection -- five fewer than
 * the SPI panel needs, which is the other reason these modules dominate.
 */

#include "../../src/compat/NiusDuino.h"
#include "../../src/core/nd_gfx.h"
#include "../../src/core/nd_text.h"
#include "../../src/panels/mono/nd_ssd1306.h"

#define PIN_SCL   0
#define PIN_SDA   1

/*
 * 0x3C, seven bits, unshifted. The same module is documented as 0x78 on half
 * the listings that sell it -- that is the same address already shifted left
 * for the read/write bit. nd_i2c_cfg takes the unshifted form and does the
 * shift itself, so 0x3C is correct here and 0x78 would address nothing.
 */
#define OLED_ADDR 0x3C

static nd_bus   bus;
static nd_panel panel;
static nd_gfx   gfx;
static nd_text_state txt;

/*
 * One page: 128 columns x 8 rows, one octet per column. 128 bytes, and the
 * whole point of page mode -- the full framebuffer would be 1024, which does
 * not fit in internal RAM alongside anything else.
 */
static nd_u8 pagebuf[128];

static nd_u8 bar;           /* progress-bar width, animated by loop() */

static void draw(void);

void setup(void)
{
    nd_i2c_cfg i2c;
    nd_panel_cfg cfg;

    i2c.sda = PIN_SDA;
    i2c.scl = PIN_SCL;
    i2c.hz = 0;             /* bit-banged: as fast as the loop manages */
    i2c.addr = OLED_ADDR;
    i2c.bus_index = 0;

    nd_bus_i2c_setup(&bus, &i2c, ND_PIN_NONE);
    nd_bus_begin(&bus);

    nd_ssd1306_cfg_128x64(&cfg);
    if (nd_ssd1306_init(&panel, &bus, &cfg) != ND_OK) {
        for (;;) { /* no panel acknowledged; nothing sensible to do */ }
    }

    nd_gfx_init(&gfx, &panel, ND_RENDER_PAGE, pagebuf, sizeof pagebuf, 8);

    nd_text_init(&txt, &nd_font5x7);
    nd_text_set_color(&txt, ND_WHITE, ND_BLACK, ND_FALSE);
    nd_text_set_size(&txt, 1, 1);
    /*
     * No draw() here. loop() renders the first frame instead, which keeps the
     * band loop exactly ONE call below main() on the deepest path -- and that
     * path (draw -> next_page -> flush -> oled_flush -> bus -> hal -> bit
     * loop) is what decides whether this part survives. Every frame saved
     * above it is a frame available below.
     */
}

/*
 * THE BAND LOOP, and the one thing about page mode that cannot be hidden.
 *
 * The buffer is 128 octets: one page, an eighth of the screen. So the drawing
 * has to be repeated once per band, with each pass keeping only what falls
 * inside the current one. Drawing once and calling flush() is the mistake this
 * demo made first, and it does not fail loudly -- it renders the top eight
 * rows and leaves the other 56 black, which reads as a broken panel rather
 * than a misused API.
 *
 * Everything inside the loop is ordinary full-screen drawing in absolute
 * coordinates. Clipping to the band is nd_gfx's job, not the sketch's.
 */
static void draw(void)
{
    nd_gfx_first_page(&gfx);
    do {
        nd_gfx_fill_screen(&gfx, ND_BLACK);

        nd_gfx_rect(&gfx, 0, 0, 128, 64, ND_WHITE);

        nd_text_set_cursor(&txt, 6, 8);
        nd_text_print(&gfx, &txt, "NiusDisplay 8051");

        nd_gfx_rect(&gfx, 4, 28, 120, 12, ND_WHITE);
        nd_gfx_fill_rect(&gfx, 6, 30, (nd_coord)bar, 8, ND_WHITE);

        nd_text_set_cursor(&txt, 6, 48);
        nd_text_print(&gfx, &txt, "SSD1306 I2C");
    } while (nd_gfx_next_page(&gfx));
}

void loop(void)
{
    /* A bar that grows and resets, so the panel is visibly alive. */
    bar = (nd_u8)(bar >= 116 ? 0 : bar + 4);
    draw();
    delay(50);
}
