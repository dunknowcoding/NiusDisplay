/*
 * NiusDisplay - Sitronix ST7789 driver.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Init sequence derived from the Sitronix ST7789V datasheet v1.0. Register
 * meanings are named in the comments so the table can be checked against the
 * document without decoding hex.
 *
 * Window addressing, rotation and pixel writes are identical across the ST77xx
 * family and live in nd_st77xx.c. Only the sequence and the geometry below are
 * specific to this controller.
 */

#include "nd_st7789.h"
#include "nd_st77xx.h"

/* Controller-specific registers. The shared commands come from nd_st77xx.h. */
#define ST_PORCTRL   0xB2
#define ST_GCTRL     0xB7
#define ST_VCOMS     0xBB
#define ST_LCMCTRL   0xC0
#define ST_VDVVRHEN  0xC2
#define ST_VRHS      0xC3
#define ST_VDVS      0xC4
#define ST_FRCTRL2   0xC6
#define ST_PWCTRL1   0xD0
#define ST_PVGAMCTRL 0xE0
#define ST_NVGAMCTRL 0xE1

static ND_ROM nd_u8 ST7789_INIT[] = {
    ST77_SWRESET, 0x00 | ND_INIT_DELAY, 150,
    ST77_SLPOUT,  0x00 | ND_INIT_DELAY, 120,

    /* COLMOD 0x55 selects 16 bit/pixel RGB565 on both the RGB and the MCU
       interface. Must agree with nd_panel_cfg.pixfmt or every pixel is
       misread. */
    ST77_COLMOD,  0x01, 0x55,

    /* Back and front porch. Datasheet defaults; with FRCTRL2 these set the
       frame rate. */
    ST_PORCTRL,   0x05, 0x0C, 0x0C, 0x00, 0x33, 0x33,

    ST_GCTRL,     0x01, 0x35,   /* VGH 13.26V, VGL -10.43V            */
    ST_VCOMS,     0x01, 0x19,   /* VCOM 0.725V                        */
    ST_LCMCTRL,   0x01, 0x2C,
    ST_VDVVRHEN,  0x01, 0x01,   /* take VDV/VRH from registers, not NVM */
    ST_VRHS,      0x01, 0x12,   /* VAP 4.45V                          */
    ST_VDVS,      0x01, 0x20,   /* VDV 0V                             */
    ST_FRCTRL2,   0x01, 0x0F,   /* 60 Hz                              */
    ST_PWCTRL1,   0x02, 0xA4, 0xA1,

    /*
     * Gamma. Leaving these at power-on defaults looks visibly washed out on
     * most modules -- reported as "colours look faded" rather than as a
     * missing register write, which is why they are here rather than optional.
     */
    ST_PVGAMCTRL, 0x0E, 0xD0, 0x04, 0x0D, 0x11, 0x13, 0x2B, 0x3F,
                        0x54, 0x4C, 0x18, 0x0D, 0x0B, 0x1F, 0x23,
    ST_NVGAMCTRL, 0x0E, 0xD0, 0x04, 0x0C, 0x11, 0x13, 0x2C, 0x3F,
                        0x44, 0x51, 0x2F, 0x1F, 0x1F, 0x20, 0x23,

    ST77_NORON,   0x00 | ND_INIT_DELAY, 10,
    ST77_DISPON,  0x00 | ND_INIT_DELAY, 100,
    ND_INIT_END
};

nd_result nd_st7789_init(nd_panel *panel, nd_bus *bus, const nd_panel_cfg *cfg)
{
    return nd_st77xx_begin(panel, bus, cfg, ST7789_INIT);
}

/* =====================================================================
 * Module presets
 * ===================================================================== */

static void base(nd_panel_cfg *c)
{
    /* Controller memory is 240x320 on every ST7789 variant; only the visible
       window and its offset differ. */
    c->mem_width = 240;
    c->mem_height = 320;
    c->pixfmt = ND_FMT_RGB565;
    c->order = ND_ORDER_RGB;
    c->madctl_base = 0;
    c->invert = ND_TRUE;        /* the common case for IPS modules */
}

void nd_st7789_cfg_240x320(nd_panel_cfg *cfg)
{
    if (!cfg) return;
    base(cfg);
    cfg->width = 240; cfg->height = 320;
    cfg->col_start = 0; cfg->row_start = 0;
}

void nd_st7789_cfg_240x280(nd_panel_cfg *cfg)
{
    /* 1.69" module. The 20-row offset is the single most reported ST7789
       problem: without it the image sits 20 rows high with a band beneath. */
    if (!cfg) return;
    base(cfg);
    cfg->width = 240; cfg->height = 280;
    cfg->col_start = 0; cfg->row_start = 20;
}

void nd_st7789_cfg_240x240(nd_panel_cfg *cfg)
{
    /* 1.3" module. Frequently has no CS pin, which is bus wiring rather than
       a panel property: pass ND_PIN_NONE for cs. */
    if (!cfg) return;
    base(cfg);
    cfg->width = 240; cfg->height = 240;
    cfg->col_start = 0; cfg->row_start = 0;
}

void nd_st7789_cfg_135x240(nd_panel_cfg *cfg)
{
    /* 1.14" module. Offsets 52/40, and the horizontal slack is 53 rather than
       52 -- the asymmetry nd_panel_offsets exists to handle. */
    if (!cfg) return;
    base(cfg);
    cfg->width = 135; cfg->height = 240;
    cfg->col_start = 52; cfg->row_start = 40;
}

void nd_st7789_cfg_170x320(nd_panel_cfg *cfg)
{
    /* 1.9" module. */
    if (!cfg) return;
    base(cfg);
    cfg->width = 170; cfg->height = 320;
    cfg->col_start = 35; cfg->row_start = 0;
}
