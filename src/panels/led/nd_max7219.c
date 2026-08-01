/*
 * NiusDisplay - Maxim MAX7219 LED matrix driver.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Register map from the Maxim MAX7219/MAX7221 datasheet (19-4452 rev 5).
 */

#include "nd_max7219.h"

#define MAX_NOOP        0x00
#define MAX_DIGIT0      0x01    /* .. 0x08, one per row */
#define MAX_DECODEMODE  0x09
#define MAX_INTENSITY   0x0A
#define MAX_SCANLIMIT   0x0B
#define MAX_SHUTDOWN    0x0C
#define MAX_DISPLAYTEST 0x0F

/* Chain length lives here because nd_panel has no field for it and it is the
   only per-instance state this driver needs. */
static nd_u8 g_devices = 1;
static nd_u8 g_wiring = ND_MAX7219_GENERIC;

/*
 * Write one (register, value) pair to EVERY device in the chain.
 *
 * All devices latch on the same CS rising edge, so a single transaction must
 * carry one word per device. Sending one word and toggling CS would write to
 * the last device only and shift garbage into the others.
 */
static nd_result write_all(nd_panel *p, nd_u8 reg, nd_u8 value) ND_REENTRANT
{
    nd_u8 pair[2];
    nd_u8 i;
    nd_result r;

    ND_OCTET_SET(pair, 0, reg);
    ND_OCTET_SET(pair, 1, value);

    nd_bus_select(p->bus, 1);
    for (i = 0; i < g_devices; i++) {
        r = nd_bus_data(p->bus, pair, 2);
        if (r != ND_OK) { nd_bus_select(p->bus, 0); return r; }
    }
    nd_bus_select(p->bus, 0);       /* the rising edge that latches */
    return ND_OK;
}

/* =====================================================================
 * Panel operations
 * ===================================================================== */

static nd_result max_set_window(nd_panel *p, nd_coord x, nd_coord y,
                                nd_coord w, nd_coord h) ND_REENTRANT
{
    /* No random access: the whole frame goes out row by row in flush(). */
    ND_UNUSED(p); ND_UNUSED(x); ND_UNUSED(y); ND_UNUSED(w); ND_UNUSED(h);
    return ND_OK;
}

static nd_result max_write_pixels(nd_panel *p, const nd_u8 *d, nd_u32 n) ND_REENTRANT
{
    ND_UNUSED(p); ND_UNUSED(d); ND_UNUSED(n);
    return ND_ERR_UNSUPPORTED;
}

static nd_result max_fill_pixels(nd_panel *p, nd_color c, nd_u32 n) ND_REENTRANT
{
    ND_UNUSED(p); ND_UNUSED(c); ND_UNUSED(n);
    return ND_ERR_UNSUPPORTED;
}

static nd_result max_set_rotation(nd_panel *p, nd_u8 rotation) ND_REENTRANT
{
    /* The chip has no orientation control at all; rotation would have to be
       done in the buffer. Reporting the unrotated size is honest -- claiming a
       swapped size the hardware cannot produce would be worse. */
    p->rotation = ND_ROT_0;
    p->w = p->cfg.width;
    p->h = p->cfg.height;
    ND_UNUSED(rotation);
    return ND_OK;
}

static nd_result max_set_invert(nd_panel *p, nd_u8 on) ND_REENTRANT
{
    /* Display test lights every LED; it is the closest thing to inversion the
       part offers, and is genuinely useful for checking wiring. */
    return write_all(p, MAX_DISPLAYTEST, (nd_u8)(on ? 1 : 0));
}

static nd_result max_set_sleep(nd_panel *p, nd_u8 on) ND_REENTRANT
{
    /* Shutdown 0 is sleep, 1 is normal operation -- inverted from the name. */
    return write_all(p, MAX_SHUTDOWN, (nd_u8)(on ? 0 : 1));
}

/*
 * Push the framebuffer.
 *
 * The buffer is nd_gfx's row-major 1bpp: for a chain of N modules each row is
 * N octets, and there are 8 rows. The chip wants one register write per row
 * per device, all devices latched together -- so the loop is row-outer,
 * device-inner, and within a row the chain is filled BACK TO FRONT because the
 * first word clocked out ends up in the last device.
 */
static nd_result max_flush(nd_panel *p, const nd_u8 *buf, nd_u32 octets) ND_REENTRANT
{
    nd_u8 row, dev;
    nd_u8 pair[2];
    nd_result r;
    nd_u8 stride = g_devices;   /* octets per row */

    if (!buf) return ND_ERR_PARAM;
    if (octets < (nd_u32)stride * 8u) return ND_ERR_PARAM;

    for (row = 0; row < 8; row++) {
        nd_bus_select(p->bus, 1);

        for (dev = 0; dev < g_devices; dev++) {
            /* Back to front: the first word sent travels furthest. */
            nd_u8 src = (nd_u8)(g_devices - 1 - dev);
            nd_u8 bits = ND_OCTET_GET(buf, (nd_u32)row * stride + src);

            if (g_wiring == ND_MAX7219_FC16) {
                /*
                 * FC-16 mounts the matrix a quarter turn from the chip, so a
                 * datasheet row is a glass column. Transposing here means the
                 * drawing layer above never has to know, and one config field
                 * covers the whole difference.
                 */
                nd_u8 t = 0, b;
                for (b = 0; b < 8; b++)
                    if (ND_OCTET_GET(buf, (nd_u32)b * stride + src) & (nd_u8)(0x80u >> row))
                        t |= (nd_u8)(1u << b);
                bits = t;
            }

            ND_OCTET_SET(pair, 0, (nd_u8)(MAX_DIGIT0 + row));
            ND_OCTET_SET(pair, 1, bits);
            r = nd_bus_data(p->bus, pair, 2);
            if (r != ND_OK) { nd_bus_select(p->bus, 0); return r; }
        }

        nd_bus_select(p->bus, 0);
    }
    return ND_OK;
}

static nd_result max_init(nd_panel *p) ND_REENTRANT
{
    nd_result r;

    /* Display test off first: the part powers up in an undefined state and a
       stuck test mode looks exactly like a short. */
    r = write_all(p, MAX_DISPLAYTEST, 0x00);  if (r != ND_OK) return r;

    /* No BCD decoding. The decode register is for seven-segment digits; left
       on, a matrix shows numerals instead of the bits written to it, which is
       a memorably confusing failure. */
    r = write_all(p, MAX_DECODEMODE, 0x00);   if (r != ND_OK) return r;

    /* Scan all eight rows. A lower limit dims the panel AND blanks rows. */
    r = write_all(p, MAX_SCANLIMIT, 0x07);    if (r != ND_OK) return r;

    r = write_all(p, MAX_INTENSITY, 0x07);    if (r != ND_OK) return r;

    /* Blank before enabling, so power-up garbage is never displayed. */
    {
        nd_u8 row;
        for (row = 0; row < 8; row++) {
            r = write_all(p, (nd_u8)(MAX_DIGIT0 + row), 0x00);
            if (r != ND_OK) return r;
        }
    }

    return write_all(p, MAX_SHUTDOWN, 0x01);  /* 1 = normal operation */
}

static const nd_panel_vt MAX7219_VT = {
    max_init,
    max_set_window,
    max_write_pixels,
    max_fill_pixels,
    max_set_rotation,
    max_set_invert,
    max_set_sleep,
    max_flush
};

nd_result nd_max7219_init(nd_panel *panel, nd_bus *bus,
                          nd_u8 devices, nd_u8 wiring, nd_panel_cfg *cfg)
{
    if (!panel || !bus || !cfg) return ND_ERR_PARAM;
    if (devices == 0) return ND_ERR_PARAM;

    g_devices = devices;
    g_wiring = wiring;

    cfg->width = (nd_coord)(8 * devices);
    cfg->height = 8;
    cfg->mem_width = cfg->width;
    cfg->mem_height = 8;
    cfg->col_start = 0;
    cfg->row_start = 0;
    cfg->pixfmt = ND_FMT_MONO;
    cfg->order = ND_ORDER_RGB;
    cfg->madctl_base = 0;
    cfg->invert = ND_FALSE;

    panel->vt = &MAX7219_VT;
    panel->bus = bus;
    panel->cfg = *cfg;
    panel->init_seq = 0;        /* built from write_all, not a ROM table */
    panel->state = 0;
    nd_panel_apply_size(panel);

    return max_init(panel);
}

nd_result nd_max7219_intensity(nd_panel *panel, nd_u8 level)
{
    if (!panel || !panel->bus) return ND_ERR_PARAM;
    /* Only the low nibble is meaningful; masking beats letting a stray high
       bit land in an adjacent register field. */
    return write_all(panel, MAX_INTENSITY, (nd_u8)(level & 0x0Fu));
}
