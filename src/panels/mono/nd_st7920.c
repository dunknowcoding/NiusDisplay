/*
 * NiusDisplay - Sitronix ST7920 driver (the 12864 graphic LCD).
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Command values and the GDRAM folding derived from the Sitronix ST7920
 * datasheet v3.0.
 */

#include "nd_st7920.h"

/* --- basic instruction set (RE=0) -------------------------------------- */
#define ST7920_CLEAR         0x01
#define ST7920_HOME          0x02
#define ST7920_ENTRY         0x06   /* increment, no shift */
#define ST7920_DISPLAY_ON    0x0C   /* display on, cursor off, blink off */
#define ST7920_FUNC_BASIC    0x30   /* 8-bit interface, RE=0 */

/* --- extended instruction set (RE=1) ----------------------------------- */
#define ST7920_FUNC_EXT      0x34   /* 8-bit, RE=1, graphic display OFF */
#define ST7920_FUNC_EXT_GFX  0x36   /* 8-bit, RE=1, graphic display ON  */

/* GDRAM address registers, both written as 0x80 | value. */
#define ST7920_SET_ADDR      0x80

/*
 * Serial framing. The sync octet is 11111 RW RS 0:
 *   0xF8  write command   (RW=0 RS=0)
 *   0xFA  write data      (RW=0 RS=1)
 */
#define ST7920_SYNC_CMD      0xF8
#define ST7920_SYNC_DATA     0xFA

#define ST7920_ROWS          64
#define ST7920_ROW_OCTETS    16     /* 128 pixels / 8 */

/*
 * Serial expansion buffer. Each source octet becomes two on the wire, so this
 * carries 8 octets of payload per transfer.
 *
 * Kept small deliberately. On the 8051 this is a local in a reentrant function
 * and SDCC places it in xdata, but on an AVR it is a real stack frame, and the
 * whole point of this panel is that it works on parts that cannot spare RAM.
 */
#define ST7920_CHUNK         8

/*
 * One octet becomes two: high nibble then low nibble, each left-aligned with
 * the low four bits zero. This is the part of the protocol that surprises
 * people -- the wire rate is half the clock rate, so a "2.5 MHz" ST7920 moves
 * bytes at 1.25 MHz.
 */
static void expand(nd_u8 *out, nd_u32 at, nd_u8 v)
{
    ND_OCTET_SET(out, at,     (nd_u8)(v & 0xF0u));
    ND_OCTET_SET(out, at + 1, (nd_u8)((v << 4) & 0xF0u));
}

static nd_result st_cmd(nd_panel *p, nd_u8 c) ND_REENTRANT
{
    nd_u8 buf[3];
    ND_OCTET_SET(buf, 0, ST7920_SYNC_CMD);
    expand(buf, 1, c);
    return nd_bus_data(p->bus, buf, 3);
}

/*
 * A run of data octets behind ONE sync.
 *
 * The controller accepts continuous writes after a single sync octet as long
 * as RS does not change, so a row costs one sync and 32 wire octets rather
 * than 16 separate three-octet transfers. That is the difference between a
 * usable frame rate and a visible wipe down the screen.
 */
static nd_result st_data(nd_panel *p, const nd_u8 *d, nd_u8 n) ND_REENTRANT
{
    nd_u8 buf[1 + ST7920_CHUNK * 2];
    nd_u8 i, sent = 0;
    nd_result r;

    while (sent < n) {
        nd_u8 batch = (nd_u8)(n - sent);
        if (batch > ST7920_CHUNK) batch = ST7920_CHUNK;

        ND_OCTET_SET(buf, 0, ST7920_SYNC_DATA);
        for (i = 0; i < batch; i++)
            expand(buf, 1u + (nd_u32)i * 2u, ND_OCTET_GET(d, sent + i));

        r = nd_bus_data(p->bus, buf, (nd_u32)(1u + (nd_u32)batch * 2u));
        if (r != ND_OK) return r;
        sent = (nd_u8)(sent + batch);
    }
    return ND_OK;
}

static nd_result st_window(nd_panel *p, nd_coord x, nd_coord y,
                           nd_coord w, nd_coord h) ND_REENTRANT
{
    ND_UNUSED(x); ND_UNUSED(w); ND_UNUSED(h);
    /* No random access; flush() addresses each row itself. In PAGE mode this
       is the only thing that says which band the next buffer covers. */
    p->pending_page = (nd_u8)((y >= 0 ? y : 0) >> 3);
    return ND_OK;
}

static nd_result st_write_pixels(nd_panel *p, const nd_u8 *d, nd_u32 n) ND_REENTRANT
{
    return st_data(p, d, (nd_u8)(n > 255u ? 255u : n));
}

static nd_result st_fill_pixels(nd_panel *p, nd_color c, nd_u32 n) ND_REENTRANT
{
    /*
     * No hardware fill. Repeating through the serial expansion would cost two
     * wire octets per pixel octet with no saving over flush(), so this is
     * deliberately not offered as a fast path.
     */
    ND_UNUSED(p); ND_UNUSED(c); ND_UNUSED(n);
    return ND_ERR_UNSUPPORTED;
}

static nd_result st_set_rotation(nd_panel *p, nd_u8 rotation) ND_REENTRANT
{
    /*
     * The ST7920 cannot mirror or transpose GDRAM at all -- it has no MADCTL
     * and no segment-remap. Rotation would have to be done in the buffer by
     * the caller, so accepting it here and silently ignoring it would be worse
     * than refusing.
     */
    p->rotation = ND_ROT_0;
    p->w = p->cfg.width;
    p->h = p->cfg.height;
    return (rotation == ND_ROT_0) ? ND_OK : ND_ERR_UNSUPPORTED;
}

static nd_result st_set_invert(nd_panel *p, nd_u8 on) ND_REENTRANT
{
    /* Also absent in hardware: there is no inverse-video bit for GDRAM. */
    ND_UNUSED(p); ND_UNUSED(on);
    return ND_ERR_UNSUPPORTED;
}

static nd_result st_set_sleep(nd_panel *p, nd_u8 on) ND_REENTRANT
{
    return st_cmd(p, on ? ST7920_FUNC_EXT : ST7920_FUNC_EXT_GFX);
}

/*
 * Push a buffer to GDRAM.
 *
 * THE FOLD is the whole substance of this function. GDRAM is 256 pixels wide
 * and 32 rows tall, and the panel displays the right half BELOW the left half.
 * So display row `y`:
 *
 *      y  < 32   ->  vertical address y,      horizontal word 0..7
 *      y >= 32   ->  vertical address y - 32, horizontal word 8..15
 *
 * A driver that ignores it writes the bottom 32 rows into the off-screen right
 * half of memory, and the display shows its top half and nothing below --
 * which reads as a failing panel rather than an addressing mistake.
 *
 * No transpose is needed, unlike an SSD1306: GDRAM is row-major with bit 7
 * leftmost, exactly the layout nd_gfx already produces.
 */
static nd_result st_flush(nd_panel *p, const nd_u8 *buf, nd_u32 octets) ND_REENTRANT
{
    nd_u16 rows;
    nd_u16 row;
    nd_u16 start = (nd_u16)((nd_u16)p->pending_page * 8u);
    nd_result r;

    if (!buf) return ND_ERR_PARAM;

    rows = (nd_u16)(octets / ST7920_ROW_OCTETS);
    if (rows == 0) return ND_ERR_PARAM;
    if ((nd_u16)(start + rows) > ST7920_ROWS)
        rows = (nd_u16)(ST7920_ROWS - start);

    for (row = 0; row < rows; row++) {
        nd_u16 y = (nd_u16)(start + row);
        nd_u8 vaddr = (nd_u8)(y & 31u);
        nd_u8 hbase = (nd_u8)(y < 32u ? 0u : 8u);

        r = st_cmd(p, (nd_u8)(ST7920_SET_ADDR | vaddr));
        if (r != ND_OK) return r;
        r = st_cmd(p, (nd_u8)(ST7920_SET_ADDR | hbase));
        if (r != ND_OK) return r;

        /* The horizontal address auto-increments, so the whole row streams
           out after those two commands. */
        r = st_data(p, buf + (nd_u32)row * ST7920_ROW_OCTETS,
                    ST7920_ROW_OCTETS);
        if (r != ND_OK) return r;
    }
    return ND_OK;
}

nd_result nd_st7920_graphic(nd_panel *panel, nd_u8 on)
{
    if (!panel) return ND_ERR_PARAM;
    return st_cmd(panel, on ? ST7920_FUNC_EXT_GFX : ST7920_FUNC_EXT);
}

static nd_result st_init(nd_panel *p) ND_REENTRANT
{
    nd_result r;

    nd_bus_reset_pulse(p->bus);

    /*
     * The basic set first, and this order matters. Function-set must be sent
     * twice on a cold start -- the first one may be seen while the controller
     * is still deciding its interface width -- and CLEAR needs the basic set,
     * since in extended mode 0x01 means "standby" instead.
     */
    r = st_cmd(p, ST7920_FUNC_BASIC);   if (r != ND_OK) return r;
    r = st_cmd(p, ST7920_FUNC_BASIC);   if (r != ND_OK) return r;
    r = st_cmd(p, ST7920_DISPLAY_ON);   if (r != ND_OK) return r;
    r = st_cmd(p, ST7920_CLEAR);        if (r != ND_OK) return r;
    /* CLEAR is the slow one: 1.6 ms typical, and it is not safe to issue the
       next command before it finishes on a part with no BUSY line wired. */
    nd_hal_delay_ms(2);
    r = st_cmd(p, ST7920_ENTRY);        if (r != ND_OK) return r;

    /* Extended set, then graphics on as a separate write: the datasheet does
       not allow RE and G to change in the same instruction. */
    r = st_cmd(p, ST7920_FUNC_EXT);     if (r != ND_OK) return r;
    r = st_cmd(p, ST7920_FUNC_EXT_GFX); if (r != ND_OK) return r;

    nd_panel_apply_size(p);
    return ND_OK;
}

static const nd_panel_vt ST7920_VT = {
    st_init, st_window, st_write_pixels, st_fill_pixels,
    st_set_rotation, st_set_invert, st_set_sleep, st_flush
};

nd_result nd_st7920_init(nd_panel *panel, nd_bus *bus, const nd_panel_cfg *cfg)
{
    if (!panel || !bus || !cfg) return ND_ERR_PARAM;
    if (cfg->pixfmt != ND_FMT_MONO) return ND_ERR_PARAM;

    panel->vt = &ST7920_VT;
    panel->bus = bus;
    panel->cfg = *cfg;
    panel->state = 0;
    panel->init_seq = 0;        /* the sequence needs delays and ordering */
    nd_panel_apply_size(panel);

    return st_init(panel);
}

void nd_st7920_cfg_128x64(nd_panel_cfg *cfg)
{
    if (!cfg) return;
    cfg->width = 128;
    cfg->height = 64;
    /*
     * 128x64, not the 256x32 that GDRAM physically is. mem_* exists to work
     * out far-edge slack when a panel is rotated, and this part cannot rotate
     * at all; the fold is handled in flush() where it belongs. Putting the raw
     * GDRAM shape here would describe memory the visible window does not sit
     * inside, which is not what the field means.
     */
    cfg->mem_width = 128;
    cfg->mem_height = 64;
    cfg->col_start = 0;
    cfg->row_start = 0;
    cfg->invert = ND_FALSE;
    cfg->order = ND_ORDER_RGB;      /* meaningless on a mono panel */
    cfg->madctl_base = 0;
    cfg->pixfmt = ND_FMT_MONO;
}
