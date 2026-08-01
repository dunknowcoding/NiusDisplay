/*
 * NiusDisplay - Philips PCD8544 driver.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Command set from the Philips PCD8544 datasheet.
 */

#include "nd_pcd8544.h"

#define PCD_FUNCTIONSET 0x20
#define PCD_H_BASIC     0x00
#define PCD_H_EXTENDED  0x01
#define PCD_POWERDOWN   0x04

#define PCD_DISPLAYCTL  0x08
#define PCD_DISP_NORMAL 0x04
#define PCD_DISP_INVERT 0x05

#define PCD_SETYADDR    0x40
#define PCD_SETXADDR    0x80

#define PCD_SETTEMP     0x04    /* extended set */
#define PCD_SETBIAS     0x10    /* extended set */
#define PCD_SETVOP      0x80    /* extended set */

#define PCD_W 84
#define PCD_H 48
#define PCD_OCTETS ((nd_u32)PCD_W * (PCD_H / 8))

static nd_result pcd_init(nd_panel *p) ND_REENTRANT
{
    nd_result r;

    nd_bus_reset_pulse(p->bus);
    nd_bus_select(p->bus, 1);

    /*
     * Enter the EXTENDED set BEFORE touching contrast or bias. Sending a Vop
     * value while the basic set is selected writes a display-control register
     * instead and leaves the screen blank with nothing to indicate why.
     */
    r = nd_bus_cmd(p->bus, PCD_FUNCTIONSET | PCD_H_EXTENDED);
    if (r != ND_OK) goto done;

    r = nd_bus_cmd(p->bus, (nd_u8)(PCD_SETVOP | 0x3F));
    if (r != ND_OK) goto done;

    /* Temperature coefficient 2, then bias 1:48. The bias value is tied to
       the multiplex ratio and is wrong for any other panel geometry. */
    r = nd_bus_cmd(p->bus, (nd_u8)(PCD_SETTEMP | 0x02));
    if (r != ND_OK) goto done;
    r = nd_bus_cmd(p->bus, (nd_u8)(PCD_SETBIAS | 0x03));
    if (r != ND_OK) goto done;

    /* Back to BASIC before any display or addressing command. */
    r = nd_bus_cmd(p->bus, PCD_FUNCTIONSET | PCD_H_BASIC);
    if (r != ND_OK) goto done;

    r = nd_bus_cmd(p->bus, PCD_DISPLAYCTL | PCD_DISP_NORMAL);

done:
    nd_bus_select(p->bus, 0);
    return r;
}

static nd_result pcd_window(nd_panel *p, nd_coord x, nd_coord y,
                            nd_coord w, nd_coord h) ND_REENTRANT
{
    /* No random access; flush() rewrites the whole frame. */
    ND_UNUSED(p); ND_UNUSED(x); ND_UNUSED(y); ND_UNUSED(w); ND_UNUSED(h);
    return ND_OK;
}

static nd_result pcd_write(nd_panel *p, const nd_u8 *d, nd_u32 n) ND_REENTRANT
{
    ND_UNUSED(p); ND_UNUSED(d); ND_UNUSED(n);
    return ND_ERR_UNSUPPORTED;
}

static nd_result pcd_fill(nd_panel *p, nd_color c, nd_u32 n) ND_REENTRANT
{
    ND_UNUSED(p); ND_UNUSED(c); ND_UNUSED(n);
    return ND_ERR_UNSUPPORTED;
}

static nd_result pcd_rotation(nd_panel *p, nd_u8 r) ND_REENTRANT
{
    /* No MADCTL equivalent. Reporting the unrotated size is honest; claiming
       a geometry the hardware cannot produce would not be. */
    ND_UNUSED(r);
    p->rotation = ND_ROT_0;
    p->w = p->cfg.width;
    p->h = p->cfg.height;
    return ND_OK;
}

static nd_result pcd_invert(nd_panel *p, nd_u8 on) ND_REENTRANT
{
    nd_result r;
    nd_bus_select(p->bus, 1);
    r = nd_bus_cmd(p->bus, (nd_u8)(PCD_DISPLAYCTL |
                                   (on ? PCD_DISP_INVERT : PCD_DISP_NORMAL)));
    nd_bus_select(p->bus, 0);
    return r;
}

static nd_result pcd_sleep(nd_panel *p, nd_u8 on) ND_REENTRANT
{
    nd_result r;
    nd_bus_select(p->bus, 1);
    r = nd_bus_cmd(p->bus, (nd_u8)(PCD_FUNCTIONSET | PCD_H_BASIC |
                                   (on ? PCD_POWERDOWN : 0)));
    nd_bus_select(p->bus, 0);
    return r;
}

/*
 * The whole frame in ONE transfer.
 *
 * The address counter auto-increments across all of memory and wraps from the
 * last byte to the first, so once the cursor is homed the entire 504 octets
 * stream out with no further commands. An SSD1306 needs eight page-addressed
 * writes for the same result.
 */
static nd_result pcd_flush(nd_panel *p, const nd_u8 *buf, nd_u32 octets) ND_REENTRANT
{
    nd_result r;

    if (!buf) return ND_ERR_PARAM;
    if (octets < PCD_OCTETS) return ND_ERR_PARAM;

    nd_bus_select(p->bus, 1);
    r = nd_bus_cmd(p->bus, PCD_SETYADDR | 0);
    if (r != ND_OK) goto done;
    r = nd_bus_cmd(p->bus, PCD_SETXADDR | 0);
    if (r != ND_OK) goto done;
    r = nd_bus_data(p->bus, buf, PCD_OCTETS);

done:
    nd_bus_select(p->bus, 0);
    return r;
}

static const nd_panel_vt PCD8544_VT = {
    pcd_init, pcd_window, pcd_write, pcd_fill,
    pcd_rotation, pcd_invert, pcd_sleep, pcd_flush
};

nd_result nd_pcd8544_init(nd_panel *panel, nd_bus *bus, const nd_panel_cfg *cfg)
{
    if (!panel || !bus || !cfg) return ND_ERR_PARAM;
    if (cfg->pixfmt != ND_FMT_MONO) return ND_ERR_PARAM;

    panel->vt = &PCD8544_VT;
    panel->bus = bus;
    panel->cfg = *cfg;
    panel->init_seq = 0;
    panel->state = 0;
    nd_panel_apply_size(panel);
    return pcd_init(panel);
}

nd_result nd_pcd8544_contrast(nd_panel *panel, nd_u8 vop)
{
    nd_result r;

    if (!panel || !panel->bus) return ND_ERR_PARAM;

    nd_bus_select(panel->bus, 1);
    /* Extended set, write Vop, then straight back to basic. Leaving the
       extended set selected would make the next display command land in a
       bias register instead. */
    r = nd_bus_cmd(panel->bus, PCD_FUNCTIONSET | PCD_H_EXTENDED);
    if (r == ND_OK)
        r = nd_bus_cmd(panel->bus, (nd_u8)(PCD_SETVOP | (vop & 0x7Fu)));
    if (r == ND_OK)
        r = nd_bus_cmd(panel->bus, PCD_FUNCTIONSET | PCD_H_BASIC);
    nd_bus_select(panel->bus, 0);
    return r;
}

void nd_pcd8544_cfg_84x48(nd_panel_cfg *cfg)
{
    if (!cfg) return;
    cfg->width = PCD_W;
    cfg->height = PCD_H;
    cfg->mem_width = PCD_W;
    cfg->mem_height = PCD_H;
    cfg->col_start = 0;
    cfg->row_start = 0;
    cfg->invert = ND_FALSE;
    cfg->order = ND_ORDER_RGB;
    cfg->madctl_base = 0;
    cfg->pixfmt = ND_FMT_MONO;
}
