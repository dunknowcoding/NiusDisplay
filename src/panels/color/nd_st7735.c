/*
 * NiusDisplay - Sitronix ST7735 driver.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Init sequence derived from the Sitronix ST7735S datasheet v1.4.
 * Addressing and rotation are shared with the rest of the family via
 * nd_st77xx.c.
 */

#include "nd_st7735.h"
#include "nd_st77xx.h"

/* Controller-specific registers. */
#define ST_FRMCTR1  0xB1
#define ST_FRMCTR2  0xB2
#define ST_FRMCTR3  0xB3
#define ST_INVCTR   0xB4
#define ST_PWCTR1   0xC0
#define ST_PWCTR2   0xC1
#define ST_PWCTR3   0xC2
#define ST_PWCTR4   0xC3
#define ST_PWCTR5   0xC4
#define ST_VMCTR1   0xC5
#define ST_GMCTRP1  0xE0
#define ST_GMCTRN1  0xE1

static ND_ROM nd_u8 ST7735_INIT[] = {
    ST77_SWRESET, 0x00 | ND_INIT_DELAY, 150,

    /*
     * 500 ms after sleep-out. Far longer than the ST7789's 120 ms, and the
     * datasheet is explicit about it. Cutting this short is a classic cause of
     * a panel that works when warm and shows nothing on a cold power-up.
     */
    ST77_SLPOUT,  0x00 | ND_INIT_DELAY, ND_INIT_LONG_DELAY,

    /* Frame rate in normal, idle and partial modes. All three are set to the
       same rate; leaving them at defaults gives visible flicker on some
       panels. */
    ST_FRMCTR1,   0x03, 0x01, 0x2C, 0x2D,
    ST_FRMCTR2,   0x03, 0x01, 0x2C, 0x2D,
    ST_FRMCTR3,   0x06, 0x01, 0x2C, 0x2D, 0x01, 0x2C, 0x2D,

    ST_INVCTR,    0x01, 0x07,   /* line inversion */

    ST_PWCTR1,    0x03, 0xA2, 0x02, 0x84,
    ST_PWCTR2,    0x01, 0xC5,
    ST_PWCTR3,    0x02, 0x0A, 0x00,
    ST_PWCTR4,    0x02, 0x8A, 0x2A,
    ST_PWCTR5,    0x02, 0x8A, 0xEE,
    ST_VMCTR1,    0x01, 0x0E,

    /*
     * COLMOD 0x05 is 16 bit/pixel here. Note it is NOT the ST7789's 0x55:
     * the two controllers encode the same pixel format differently, and using
     * the ST7789 value leaves an ST7735 showing garbage.
     */
    ST77_COLMOD,  0x01, 0x05,

    ST_GMCTRP1,   0x10, 0x02, 0x1C, 0x07, 0x12, 0x37, 0x32, 0x29, 0x2D,
                        0x29, 0x25, 0x2B, 0x39, 0x00, 0x01, 0x03, 0x10,
    ST_GMCTRN1,   0x10, 0x03, 0x1D, 0x07, 0x06, 0x2E, 0x2C, 0x29, 0x2D,
                        0x2E, 0x2E, 0x37, 0x3F, 0x00, 0x00, 0x02, 0x10,

    ST77_NORON,   0x00 | ND_INIT_DELAY, 10,
    ST77_DISPON,  0x00 | ND_INIT_DELAY, 100,
    ND_INIT_END
};

nd_result nd_st7735_init(nd_panel *panel, nd_bus *bus, const nd_panel_cfg *cfg)
{
    return nd_st77xx_begin(panel, bus, cfg, ST7735_INIT);
}

/* =====================================================================
 * Module presets
 * ===================================================================== */

static void base(nd_panel_cfg *c)
{
    /* 132x162 of controller memory on every ST7735 variant -- not the 240x320
       of an ST7789, and using the wrong value breaks 180 and 270 rotation. */
    c->mem_width = 132;
    c->mem_height = 162;
    c->pixfmt = ND_FMT_RGB565;
    c->order = ND_ORDER_BGR;    /* these boards are almost always BGR */
    c->madctl_base = 0;
    c->invert = ND_FALSE;
}

void nd_st7735_cfg_128x160_greentab(nd_panel_cfg *cfg)
{
    if (!cfg) return;
    base(cfg);
    cfg->width = 128; cfg->height = 160;
    cfg->col_start = 2; cfg->row_start = 1;
}

void nd_st7735_cfg_128x160_redtab(nd_panel_cfg *cfg)
{
    /* Red tab addresses memory from the origin. If a red-tab board shows a
       thin band down one edge, it is very likely a green-tab panel. */
    if (!cfg) return;
    base(cfg);
    cfg->width = 128; cfg->height = 160;
    cfg->col_start = 0; cfg->row_start = 0;
}

void nd_st7735_cfg_128x128_greentab(nd_panel_cfg *cfg)
{
    if (!cfg) return;
    base(cfg);
    cfg->width = 128; cfg->height = 128;
    cfg->col_start = 2; cfg->row_start = 3;
}

void nd_st7735_cfg_80x160(nd_panel_cfg *cfg)
{
    /* 0.96" 80x160. Unusually for this family it needs inversion, and its
       column offset of 26 is the largest in the range. */
    if (!cfg) return;
    base(cfg);
    cfg->width = 80; cfg->height = 160;
    cfg->col_start = 26; cfg->row_start = 1;
    cfg->invert = ND_TRUE;
}
