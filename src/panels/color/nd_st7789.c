/*
 * NiusDisplay - Sitronix ST7789 driver.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Init sequence derived from the Sitronix ST7789V datasheet v1.0. Register
 * meanings are named in the comments so the table can be checked against the
 * document without decoding hex.
 */

#include "nd_st7789.h"
#include "nd_color.h"

/* --- commands --------------------------------------------------------- */
#define ST_SWRESET  0x01
#define ST_SLPOUT   0x11
#define ST_NORON    0x13
#define ST_INVOFF   0x20
#define ST_INVON    0x21
#define ST_DISPOFF  0x28
#define ST_DISPON   0x29
#define ST_CASET    0x2A
#define ST_RASET    0x2B
#define ST_RAMWR    0x2C
#define ST_MADCTL   0x36
#define ST_COLMOD   0x3A
#define ST_PORCTRL  0xB2
#define ST_GCTRL    0xB7
#define ST_VCOMS    0xBB
#define ST_LCMCTRL  0xC0
#define ST_VDVVRHEN 0xC2
#define ST_VRHS     0xC3
#define ST_VDVS     0xC4
#define ST_FRCTRL2  0xC6
#define ST_PWCTRL1  0xD0
#define ST_PVGAMCTRL 0xE0
#define ST_NVGAMCTRL 0xE1
#define ST_SLPIN    0x10

/* --- MADCTL bits ------------------------------------------------------ */
#define MADCTL_MY   0x80    /* row address order    */
#define MADCTL_MX   0x40    /* column address order */
#define MADCTL_MV   0x20    /* row/column exchange  */
#define MADCTL_ML   0x10    /* vertical refresh     */
#define MADCTL_BGR  0x08    /* colour filter order  */

/* =====================================================================
 * Init sequence
 * ===================================================================== */

static ND_ROM nd_u8 ST7789_INIT[] = {
    ST_SWRESET, 0x00 | ND_INIT_DELAY, 150,
    ST_SLPOUT,  0x00 | ND_INIT_DELAY, 120,

    /* COLMOD: 0x55 selects 16-bit/pixel RGB565 on both the RGB and the MCU
       interface. This must agree with nd_panel_cfg.pixfmt or the panel will
       misread every pixel. */
    ST_COLMOD,  0x01, 0x55,

    /* PORCTRL: back/front porch. Datasheet defaults; they set the frame rate
       together with FRCTRL2. */
    ST_PORCTRL, 0x05, 0x0C, 0x0C, 0x00, 0x33, 0x33,

    ST_GCTRL,   0x01, 0x35,     /* gate voltages VGH 13.26V, VGL -10.43V */
    ST_VCOMS,   0x01, 0x19,     /* VCOM 0.725V                            */
    ST_LCMCTRL, 0x01, 0x2C,
    ST_VDVVRHEN,0x01, 0x01,     /* VDV/VRH from registers, not NVM        */
    ST_VRHS,    0x01, 0x12,     /* VAP 4.45V                              */
    ST_VDVS,    0x01, 0x20,     /* VDV 0V                                 */
    ST_FRCTRL2, 0x01, 0x0F,     /* 60 Hz                                  */
    ST_PWCTRL1, 0x02, 0xA4, 0xA1,

    /*
     * Gamma. Omitting these leaves the panel on its power-on defaults, which
     * are visibly washed out on most modules -- a common complaint that reads
     * as "colours look faded" rather than as a missing register write.
     */
    ST_PVGAMCTRL, 0x0E, 0xD0, 0x04, 0x0D, 0x11, 0x13, 0x2B, 0x3F,
                        0x54, 0x4C, 0x18, 0x0D, 0x0B, 0x1F, 0x23,
    ST_NVGAMCTRL, 0x0E, 0xD0, 0x04, 0x0C, 0x11, 0x13, 0x2C, 0x3F,
                        0x44, 0x51, 0x2F, 0x1F, 0x1F, 0x20, 0x23,

    ST_NORON,   0x00 | ND_INIT_DELAY, 10,
    ST_DISPON,  0x00 | ND_INIT_DELAY, 100,
    ND_INIT_END
};

/* =====================================================================
 * Helpers
 * ===================================================================== */

static nd_u8 madctl_for(const nd_panel *p, nd_u8 rotation)
{
    nd_u8 m = p->cfg.madctl_base;

    /*
     * Rotation is expressed as mirror and exchange bits, not as a rotate
     * command -- the controller has no such command. MV exchanges rows and
     * columns; MX and MY mirror. The combinations below are the standard
     * mapping and are what make 90 and 270 differ by both bits, not one.
     */
    switch (rotation) {
    case ND_ROT_90:  m |= MADCTL_MV | MADCTL_MY; break;
    case ND_ROT_180: m |= MADCTL_MX | MADCTL_MY; break;
    case ND_ROT_270: m |= MADCTL_MV | MADCTL_MX; break;
    default:         break;                       /* ND_ROT_0 */
    }

    if (p->cfg.order == ND_ORDER_BGR) m |= MADCTL_BGR;
    return m;
}

static nd_result set_window(nd_panel *p, nd_coord x, nd_coord y,
                            nd_coord w, nd_coord h) ND_REENTRANT
{
    nd_coord cs, rs, x0, x1, y0, y1;
    nd_u8 buf[4];
    nd_result r;

    nd_panel_offsets(p, &cs, &rs);

    x0 = (nd_coord)(x + cs);
    y0 = (nd_coord)(y + rs);
    /* CASET/RASET are INCLUSIVE. Passing x+w rather than x+w-1 writes one
       column too many, which shows as a one-pixel smear on the right edge. */
    x1 = (nd_coord)(x0 + w - 1);
    y1 = (nd_coord)(y0 + h - 1);

    ND_OCTET_SET(buf, 0, (nd_u8)(x0 >> 8));
    ND_OCTET_SET(buf, 1, (nd_u8)(x0 & 0xFF));
    ND_OCTET_SET(buf, 2, (nd_u8)(x1 >> 8));
    ND_OCTET_SET(buf, 3, (nd_u8)(x1 & 0xFF));
    r = nd_bus_cmd(p->bus, ST_CASET);   if (r != ND_OK) return r;
    r = nd_bus_data(p->bus, buf, 4);    if (r != ND_OK) return r;

    ND_OCTET_SET(buf, 0, (nd_u8)(y0 >> 8));
    ND_OCTET_SET(buf, 1, (nd_u8)(y0 & 0xFF));
    ND_OCTET_SET(buf, 2, (nd_u8)(y1 >> 8));
    ND_OCTET_SET(buf, 3, (nd_u8)(y1 & 0xFF));
    r = nd_bus_cmd(p->bus, ST_RASET);   if (r != ND_OK) return r;
    r = nd_bus_data(p->bus, buf, 4);    if (r != ND_OK) return r;

    return nd_bus_cmd(p->bus, ST_RAMWR);
}

static nd_result write_pixels(nd_panel *p, const nd_u8 *data, nd_u32 count) ND_REENTRANT
{
    return nd_bus_data(p->bus, data, count);
}

static nd_result fill_pixels(nd_panel *p, nd_color c, nd_u32 count) ND_REENTRANT
{
    nd_u8 px[2];
    nd_color_pack(px, 0, c, ND_FMT_RGB565, p->cfg.order);
    return nd_bus_fill(p->bus, px, 2, count);
}

static nd_result set_rotation(nd_panel *p, nd_u8 rotation) ND_REENTRANT
{
    nd_result r;

    p->rotation = (nd_u8)(rotation & 3u);

    /* Logical dimensions swap on the quarter turns. */
    if (p->rotation == ND_ROT_90 || p->rotation == ND_ROT_270) {
        p->w = p->cfg.height;
        p->h = p->cfg.width;
    } else {
        p->w = p->cfg.width;
        p->h = p->cfg.height;
    }

    r = nd_bus_cmd(p->bus, ST_MADCTL);
    if (r != ND_OK) return r;
    return nd_bus_data_u8(p->bus, madctl_for(p, p->rotation));
}

static nd_result set_invert(nd_panel *p, nd_u8 on) ND_REENTRANT
{
    return nd_bus_cmd(p->bus, on ? ST_INVON : ST_INVOFF);
}

static nd_result set_sleep(nd_panel *p, nd_u8 on) ND_REENTRANT
{
    nd_result r = nd_bus_cmd(p->bus, on ? ST_SLPIN : ST_SLPOUT);
    /* The datasheet requires 120 ms before further commands after either
       transition; skipping it leaves the next command silently ignored. */
    nd_hal_delay_ms(120);
    return r;
}

static nd_result panel_init(nd_panel *p) ND_REENTRANT
{
    nd_result r;

    nd_bus_reset_pulse(p->bus);

    r = nd_panel_run_init(p, ST7789_INIT);
    if (r != ND_OK) return r;

    /*
     * Inversion is applied from config rather than baked into the sequence.
     * Most IPS ST7789 modules need INVON and look like a photographic negative
     * without it, but some do not -- so it is a module property.
     */
    r = set_invert(p, p->cfg.invert);
    if (r != ND_OK) return r;

    return set_rotation(p, ND_ROT_0);
}

static const nd_panel_vt ST7789_VT = {
    panel_init,
    set_window,
    write_pixels,
    fill_pixels,
    set_rotation,
    set_invert,
    set_sleep,
    0                   /* random access: no whole-buffer flush needed */
};

/* =====================================================================
 * Construction
 * ===================================================================== */

nd_result nd_st7789_init(nd_panel *panel, nd_bus *bus, const nd_panel_cfg *cfg)
{
    if (!panel || !bus || !cfg) return ND_ERR_PARAM;

    panel->vt = &ST7789_VT;
    panel->bus = bus;
    panel->cfg = *cfg;
    panel->init_seq = ST7789_INIT;
    panel->state = 0;
    nd_panel_apply_size(panel);

    return panel_init(panel);
}

/* =====================================================================
 * Module presets
 * ===================================================================== */

static void base(nd_panel_cfg *c)
{
    /* Controller memory is 240x320 on every ST7789 variant; only the visible
       window differs. */
    c->mem_width = 240;
    c->mem_height = 320;
    c->pixfmt = ND_FMT_RGB565;
    c->order = ND_ORDER_RGB;
    c->madctl_base = 0;
    c->invert = ND_TRUE;    /* the common case for IPS modules */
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
       problem: without it the image sits 20 rows too high with a band at the
       bottom. */
    if (!cfg) return;
    base(cfg);
    cfg->width = 240; cfg->height = 280;
    cfg->col_start = 0; cfg->row_start = 20;
}

void nd_st7789_cfg_240x240(nd_panel_cfg *cfg)
{
    /* 1.3" module. Frequently has no CS pin, which is a bus wiring matter
       handled by passing ND_PIN_NONE, not a panel property. */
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
