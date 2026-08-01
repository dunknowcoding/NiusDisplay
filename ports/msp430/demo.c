/*
 * NiusDisplay on an MSP430 - the same sketch shape, built with make.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * This is a Tier 3 target: SDCC has no C++ compiler, so a .ino can never
 * build here. What CAN build is C that reads like a sketch, and the
 * NiusDisplay calls below are character-for-character the same as the Arduino
 * version. Only setup()/loop() being plain C functions and the build being
 * make rather than the IDE differ.
 *
 *   make            build
 *   make size       report code and RAM usage
 *
 * WIRING (bit-banged SPI on P1)
 *   P3.0 MOSI  P3.2 SCK  P2.0 CS  P2.1 DC  P2.2 RST (hardware USCI_B0)
 */

#include "../../src/compat/NiusDuino.h"
#include "../../src/core/nd_gfx.h"
#include "../../src/core/nd_text.h"
#include "../../src/panels/color/nd_st7789.h"

#define PIN_SCK   18   /* P3.2, driven by the peripheral */
#define PIN_MOSI  16   /* P3.0 */
#define PIN_CS     8   /* P2.0 */
#define PIN_DC     9   /* P2.1 */
#define PIN_RST   10   /* P2.2 */

static nd_bus   bus;
static nd_panel panel;
static nd_gfx   gfx;
static nd_text_state txt;

void setup(void)
{
    nd_spi_cfg spi;
    nd_panel_cfg cfg;

    spi.sck = PIN_SCK;
    spi.mosi = PIN_MOSI;
    spi.miso = ND_PIN_NONE;
    spi.cs = PIN_CS;
    spi.hz = 4000000UL;     /* hardware USCI_B0, so this is a real rate */
    spi.mode = ND_SPI_MODE0;
    spi.bus_index = 0;

    nd_bus_spi_setup(&bus, &spi, PIN_DC, PIN_RST, ND_PIN_NONE);
    nd_bus_begin(&bus);
    nd_bus_select(&bus, 1);

    nd_st7789_cfg_240x240(&cfg);
    if (nd_st7789_init(&panel, &bus, &cfg) != ND_OK) {
        for (;;) { /* nothing sensible to do without a panel */ }
    }

    /*
     * DIRECT rendering: no framebuffer at all. A 240x240 RGB565 buffer is
     * 115200 octets and this part has 8 KB of RAM, so a
     * buffered mode is not merely tight here, it is impossible.
     */
    nd_gfx_init(&gfx, &panel, ND_RENDER_DIRECT, 0, 0, 0);

    nd_gfx_fill_screen(&gfx, ND_BLACK);

    nd_text_init(&txt, &nd_font5x7);
    nd_text_set_color(&txt, ND_WHITE, ND_BLACK, ND_FALSE);
    nd_text_set_size(&txt, 2, 2);
    nd_text_set_cursor(&txt, 10, 20);
    nd_text_print(&gfx, &txt, "MSP430");

    nd_text_set_size(&txt, 1, 1);
    nd_text_set_color(&txt, ND_CYAN, ND_BLACK, ND_FALSE);
    nd_text_set_cursor(&txt, 10, 50);
    nd_text_print(&gfx, &txt, "NiusDisplay");
}

void loop(void)
{
    static nd_u8 n = 0;

    /* A bar that grows and resets, so the panel is visibly alive. */
    nd_gfx_fill_rect(&gfx, 10, 80, (nd_coord)n, 12, ND_RED);
    if (++n > 100) {
        n = 0;
        nd_gfx_fill_rect(&gfx, 10, 80, 100, 12, ND_BLACK);
    }
    delay(50);
}
