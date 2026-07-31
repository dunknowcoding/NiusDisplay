/*
 * NiusDisplay - shared Sitronix ST77xx logic.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 */

#include "nd_st77xx.h"
#include "../../core/nd_color.h"

static nd_u8 madctl_for(const nd_panel *p, nd_u8 rotation)
{
    nd_u8 m = p->cfg.madctl_base;

    /*
     * There is no rotate command; rotation is mirror and exchange bits. MV
     * exchanges rows and columns, MX and MY mirror. 90 and 270 differ in BOTH
     * bits, which is the mapping most often got wrong -- getting it half right
     * gives a display that is correct at 0 and 180 and mirrored at 90 and 270.
     */
    switch (rotation) {
    case ND_ROT_90:  m |= ST77_MADCTL_MV | ST77_MADCTL_MY; break;
    case ND_ROT_180: m |= ST77_MADCTL_MX | ST77_MADCTL_MY; break;
    case ND_ROT_270: m |= ST77_MADCTL_MV | ST77_MADCTL_MX; break;
    default:         break;
    }

    if (p->cfg.order == ND_ORDER_BGR) m |= ST77_MADCTL_BGR;
    return m;
}

static nd_result st77_set_window(nd_panel *p, nd_coord x, nd_coord y,
                                 nd_coord w, nd_coord h) ND_REENTRANT
{
    nd_coord cs, rs, x0, x1, y0, y1;
    nd_u8 buf[4];
    nd_result r;

    nd_panel_offsets(p, &cs, &rs);

    x0 = (nd_coord)(x + cs);
    y0 = (nd_coord)(y + rs);
    /* CASET/RASET ends are INCLUSIVE. Sending x+w rather than x+w-1 addresses
       one column too many and smears the right edge. */
    x1 = (nd_coord)(x0 + w - 1);
    y1 = (nd_coord)(y0 + h - 1);

    ND_OCTET_SET(buf, 0, (nd_u8)(x0 >> 8));
    ND_OCTET_SET(buf, 1, (nd_u8)(x0 & 0xFF));
    ND_OCTET_SET(buf, 2, (nd_u8)(x1 >> 8));
    ND_OCTET_SET(buf, 3, (nd_u8)(x1 & 0xFF));
    r = nd_bus_cmd(p->bus, ST77_CASET);  if (r != ND_OK) return r;
    r = nd_bus_data(p->bus, buf, 4);     if (r != ND_OK) return r;

    ND_OCTET_SET(buf, 0, (nd_u8)(y0 >> 8));
    ND_OCTET_SET(buf, 1, (nd_u8)(y0 & 0xFF));
    ND_OCTET_SET(buf, 2, (nd_u8)(y1 >> 8));
    ND_OCTET_SET(buf, 3, (nd_u8)(y1 & 0xFF));
    r = nd_bus_cmd(p->bus, ST77_RASET);  if (r != ND_OK) return r;
    r = nd_bus_data(p->bus, buf, 4);     if (r != ND_OK) return r;

    return nd_bus_cmd(p->bus, ST77_RAMWR);
}

static nd_result st77_write_pixels(nd_panel *p, const nd_u8 *data,
                                   nd_u32 count) ND_REENTRANT
{
    return nd_bus_data(p->bus, data, count);
}

static nd_result st77_fill_pixels(nd_panel *p, nd_color c, nd_u32 count) ND_REENTRANT
{
    nd_u8 px[2];
    nd_color_pack(px, 0, c, ND_FMT_RGB565, p->cfg.order);
    return nd_bus_fill(p->bus, px, 2, count);
}

static nd_result st77_set_rotation(nd_panel *p, nd_u8 rotation) ND_REENTRANT
{
    nd_result r;

    p->rotation = (nd_u8)(rotation & 3u);

    if (p->rotation == ND_ROT_90 || p->rotation == ND_ROT_270) {
        p->w = p->cfg.height;
        p->h = p->cfg.width;
    } else {
        p->w = p->cfg.width;
        p->h = p->cfg.height;
    }

    r = nd_bus_cmd(p->bus, ST77_MADCTL);
    if (r != ND_OK) return r;
    return nd_bus_data_u8(p->bus, madctl_for(p, p->rotation));
}

static nd_result st77_set_invert(nd_panel *p, nd_u8 on) ND_REENTRANT
{
    return nd_bus_cmd(p->bus, on ? ST77_INVON : ST77_INVOFF);
}

static nd_result st77_set_sleep(nd_panel *p, nd_u8 on) ND_REENTRANT
{
    nd_result r = nd_bus_cmd(p->bus, on ? ST77_SLPIN : ST77_SLPOUT);
    /* 120 ms is required after either transition; without it the next command
       is silently ignored. */
    nd_hal_delay_ms(120);
    return r;
}

static nd_result st77_init(nd_panel *p) ND_REENTRANT
{
    nd_result r;

    nd_bus_reset_pulse(p->bus);

    r = nd_panel_run_init(p, p->init_seq);
    if (r != ND_OK) return r;

    /* Inversion comes from the module, not the controller: most IPS panels
       need INVON and look like a negative without it, but some do not. */
    r = st77_set_invert(p, p->cfg.invert);
    if (r != ND_OK) return r;

    return st77_set_rotation(p, ND_ROT_0);
}

const nd_panel_vt nd_st77xx_vt = {
    st77_init,
    st77_set_window,
    st77_write_pixels,
    st77_fill_pixels,
    st77_set_rotation,
    st77_set_invert,
    st77_set_sleep,
    0                   /* random access; no whole-buffer flush */
};

nd_result nd_st77xx_begin(nd_panel *panel, nd_bus *bus,
                          const nd_panel_cfg *cfg, ND_ROM nd_u8 *init_seq)
{
    if (!panel || !bus || !cfg || !init_seq) return ND_ERR_PARAM;

    panel->vt = &nd_st77xx_vt;
    panel->bus = bus;
    panel->cfg = *cfg;
    panel->init_seq = init_seq;
    panel->state = 0;
    nd_panel_apply_size(panel);

    return st77_init(panel);
}
