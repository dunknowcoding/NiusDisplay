/*
 * NiusDisplay - SSD1306 and SH1106 monochrome OLED driver.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Init sequences derived from the Solomon Systech SSD1306 datasheet v1.1 and
 * the Sino Wealth SH1106 datasheet v2.4.
 */

#include "nd_ssd1306.h"
#include "../../core/nd_color.h"

/* --- commands shared by both controllers ------------------------------ */
#define OLED_DISPLAYOFF      0xAE
#define OLED_DISPLAYON       0xAF
#define OLED_SETCONTRAST     0x81
#define OLED_NORMALDISPLAY   0xA6
#define OLED_INVERTDISPLAY   0xA7
#define OLED_DISPLAYALLON_RESUME 0xA4
#define OLED_SETMULTIPLEX    0xA8
#define OLED_SETDISPLAYOFFSET 0xD3
#define OLED_SETSTARTLINE    0x40
#define OLED_SEGREMAP        0xA0
#define OLED_COMSCANDEC      0xC8
#define OLED_COMSCANINC      0xC0
#define OLED_SETCOMPINS      0xDA
#define OLED_SETDISPLAYCLOCKDIV 0xD5
#define OLED_SETPRECHARGE    0xD9
#define OLED_SETVCOMDETECT   0xDB
#define OLED_PAGEADDR_BASE   0xB0   /* | page */
#define OLED_COLLO_BASE      0x00   /* | low nibble  */
#define OLED_COLHI_BASE      0x10   /* | high nibble */

/* SSD1306 only. */
#define SSD_CHARGEPUMP       0x8D
#define SSD_MEMORYMODE       0x20
#define SSD_DEACTIVATE_SCROLL 0x2E

/* SH1106 only. */
#define SH_DCDC              0xAD

/* 132 columns of memory is the fingerprint of an SH1106. */
static nd_bool is_sh1106(const nd_panel *p)
{
    return (nd_bool)(p->cfg.mem_width == 132);
}

/* =====================================================================
 * Init sequences
 * ===================================================================== */

static ND_ROM nd_u8 SSD1306_INIT[] = {
    OLED_DISPLAYOFF, 0x00,
    OLED_SETDISPLAYCLOCKDIV, 0x01, 0x80,
    OLED_SETDISPLAYOFFSET, 0x01, 0x00,
    OLED_SETSTARTLINE | 0x00, 0x00,

    /*
     * Charge pump. These panels have no external boost converter, so without
     * this the controller runs but the display stays dark -- indistinguishable
     * from a wiring fault, and a very common one.
     */
    SSD_CHARGEPUMP, 0x01, 0x14,

    SSD_MEMORYMODE, 0x01, 0x00,     /* horizontal addressing */
    OLED_SEGREMAP | 0x01, 0x00,
    OLED_COMSCANDEC, 0x00,
    OLED_SETPRECHARGE, 0x01, 0xF1,
    OLED_SETVCOMDETECT, 0x01, 0x40,
    OLED_DISPLAYALLON_RESUME, 0x00,
    OLED_NORMALDISPLAY, 0x00,
    SSD_DEACTIVATE_SCROLL, 0x00,
    ND_INIT_END
};

static ND_ROM nd_u8 SH1106_INIT[] = {
    OLED_DISPLAYOFF, 0x00,
    OLED_SETDISPLAYCLOCKDIV, 0x01, 0x80,
    OLED_SETDISPLAYOFFSET, 0x01, 0x00,
    OLED_SETSTARTLINE | 0x00, 0x00,

    /*
     * SH1106 has no charge-pump command; it uses a DC-DC control instead, and
     * has no addressing-mode command at all. Sending the SSD1306 versions is
     * harmless-looking and leaves the panel dark.
     */
    SH_DCDC, 0x01, 0x8B,

    OLED_SEGREMAP | 0x01, 0x00,
    OLED_COMSCANDEC, 0x00,
    OLED_SETPRECHARGE, 0x01, 0x22,
    OLED_SETVCOMDETECT, 0x01, 0x35,
    OLED_DISPLAYALLON_RESUME, 0x00,
    OLED_NORMALDISPLAY, 0x00,
    ND_INIT_END
};

/* =====================================================================
 * Panel operations
 * ===================================================================== */

/*
 * Neither controller supports the random-access window model of a colour TFT:
 * memory is organised as pages of 8 vertically-stacked pixels. So set_window
 * only records the request, and flush() does the real work page by page.
 */
/*
 * The y is remembered because flush() cannot work without it.
 *
 * In page mode nd_gfx hands over one band at a time with no coordinates
 * attached, so this is the only place the panel learns which eight rows the
 * next buffer covers. `y` is a pixel row and the controller addresses pages of
 * eight, so the page is y/8 -- a band that does not start on a page boundary
 * cannot be expressed by this hardware at all, and is rounded down rather than
 * silently shifting the image.
 */
static nd_result oled_set_window(nd_panel *p, nd_coord x, nd_coord y,
                                 nd_coord w, nd_coord h) ND_REENTRANT
{
    ND_UNUSED(x); ND_UNUSED(w); ND_UNUSED(h);
    p->pending_page = (nd_u8)((y >= 0 ? y : 0) >> 3);
    return ND_OK;
}

static nd_result oled_write_pixels(nd_panel *p, const nd_u8 *d, nd_u32 n) ND_REENTRANT
{
    return nd_bus_data(p->bus, d, n);
}

static nd_result oled_fill_pixels(nd_panel *p, nd_color c, nd_u32 n) ND_REENTRANT
{
    nd_u8 v = (nd_u8)(nd_color_to_mono(c) ? 0xFF : 0x00);
    return nd_bus_fill(p->bus, &v, 1, n);
}

static nd_result oled_set_rotation(nd_panel *p, nd_u8 rotation) ND_REENTRANT
{
    nd_result r;

    p->rotation = (nd_u8)(rotation & 3u);

    /*
     * These controllers can only flip, not transpose: there is no equivalent
     * of MADCTL's MV bit. So 90 and 270 are not achievable in hardware, and
     * are treated as 0 and 180 with the logical size left unswapped rather
     * than silently producing a scrambled display.
     */
    p->w = p->cfg.width;
    p->h = p->cfg.height;

    if (p->rotation == ND_ROT_180) {
        r = nd_bus_cmd(p->bus, OLED_SEGREMAP | 0x00);
        if (r != ND_OK) return r;
        return nd_bus_cmd(p->bus, OLED_COMSCANINC);
    }
    r = nd_bus_cmd(p->bus, OLED_SEGREMAP | 0x01);
    if (r != ND_OK) return r;
    return nd_bus_cmd(p->bus, OLED_COMSCANDEC);
}

static nd_result oled_set_invert(nd_panel *p, nd_u8 on) ND_REENTRANT
{
    return nd_bus_cmd(p->bus, on ? OLED_INVERTDISPLAY : OLED_NORMALDISPLAY);
}

static nd_result oled_set_sleep(nd_panel *p, nd_u8 on) ND_REENTRANT
{
    return nd_bus_cmd(p->bus, on ? OLED_DISPLAYOFF : OLED_DISPLAYON);
}

/*
 * Push a buffer.
 *
 * THE LAYOUTS DO NOT MATCH, and this is the whole substance of this function.
 *
 * nd_gfx packs 1bpp ROW-MAJOR: one bit per pixel, MSB leftmost, each row
 * padded to whole octets. That is the layout every other format in the
 * library uses and the one all the drawing code assumes.
 *
 * SSD1306 and SH1106 GDDRAM is PAGE-MAJOR: one octet is eight VERTICALLY
 * stacked pixels of a single column, with bit 0 topmost. Sending the
 * row-major buffer unchanged produces a display of scattered fragments --
 * recognisably derived from the intended image, which is what makes it look
 * like a subtle addressing fault rather than an obvious layout error.
 *
 * So each output octet is transposed out of the row-major buffer here, at the
 * boundary. The alternative -- making nd_gfx emit page format for these
 * panels -- would push a panel-specific layout up into generic drawing code
 * and give the surface two incompatible meanings for the same pixel format.
 *
 * The transpose is done a chunk at a time into a small stack buffer, never a
 * second framebuffer: a full-size scratch copy would be another 1024 octets,
 * which is half of an UNO's RAM on top of the 1024 already committed.
 */
static nd_result oled_flush(nd_panel *p, const nd_u8 *buf, nd_u32 octets) ND_REENTRANT
{
    nd_u8 pages = (nd_u8)((p->cfg.height + 7) / 8);
    nd_u8 width = (nd_u8)p->cfg.width;
    nd_u8 col = (nd_u8)p->cfg.col_start;
    nd_u16 row_octets = (nd_u16)((p->cfg.width + 7) / 8);
    nd_u8 page, bit;
    nd_u16 x;
    nd_result r;

    /*
     * 16 columns at a time, which is a TRANSACTION-OVERHEAD budget.
     *
     * Every I2C transaction costs an address octet, a control octet and the
     * START/STOP framing before any pixel moves, so writing one octet per
     * transaction spends more than half the bus on overhead. Sixteen brings
     * that under 15% while keeping the buffer small enough for an AVR frame.
     *
     * It is deliberately NOT a stack economy on the 8051: SDCC cannot place an
     * array in a reentrant function's stack frame and puts this one in xdata,
     * so its size does not move the stack pointer at all. Measured -- halving
     * it from 32 changed the peak SP by zero. What does bound the 8051 here is
     * CALL DEPTH; see ports/8051-sdcc/README.md.
     */
    nd_u8 chunk[16];
    nd_u8 n;

    if (!buf) return ND_ERR_PARAM;

    /*
     * One page is EIGHT rows, so a page costs row_octets * 8 in the row-major
     * source -- not row_octets. Getting that wrong made a single 128-octet
     * band look like eight pages and pushed seven pages of whatever followed
     * the caller's buffer.
     */
    {
        /* 16-bit for the same reason as the inner loop: a page is at most a
           few hundred octets, and 32-bit arithmetic here pulls in __mullong
           and __divulong for a comparison that never needs them. */
        nd_u16 page_octets = (nd_u16)(row_octets * 8u);
        if (octets < (nd_u32)pages * page_octets)
            pages = (nd_u8)(octets / page_octets);
    }

    for (page = 0; page < pages; page++) {
        /* `page` indexes the BUFFER; the controller page is offset by whichever
           band set_window last named, which is how a one-page buffer reaches
           rows 32..39 instead of always the top of the screen. */
        nd_u8 dest = (nd_u8)((p->pending_page + page) & 7u);

        r = nd_bus_cmd(p->bus, (nd_u8)(OLED_PAGEADDR_BASE | dest));
        if (r != ND_OK) return r;
        r = nd_bus_cmd(p->bus, (nd_u8)(OLED_COLLO_BASE | (col & 0x0Fu)));
        if (r != ND_OK) return r;
        r = nd_bus_cmd(p->bus, (nd_u8)(OLED_COLHI_BASE | (col >> 4)));
        if (r != ND_OK) return r;

        /*
         * The row offset is stepped, not multiplied.
         *
         * `(nd_u32)y * row_octets` reads naturally and costs a call to SDCC's
         * __mullong for EVERY BIT OF EVERY COLUMN -- eight 32-bit multiplies
         * per output octet, on a part with an 8-bit ALU and no multiplier
         * worth the name. It also drags the whole long-arithmetic helper set
         * into a build that otherwise needs none of it.
         *
         * The values never justified it: y tops out at the panel height and
         * row_octets at width/8, so the largest product any panel in this
         * library can produce is a few thousand. 16 bits is enough, and since
         * consecutive rows differ by exactly row_octets, stepping an
         * accumulator removes the multiply from the inner loop entirely.
         */
        nd_u16 page_base = (nd_u16)((nd_u16)page * 8u * row_octets);

        x = 0;
        while (x < width) {
            n = 0;
            while (n < sizeof chunk && x < width) {
                nd_u8 v = 0;
                nd_u16 idx = (nd_u16)(page_base + (x >> 3));
                nd_u16 y = (nd_u16)(page * 8);
                for (bit = 0; bit < 8; bit++) {
                    if (y >= (nd_u16)p->cfg.height) break;
                    /* Row-major source is MSB-first across the row; the
                       destination bit is the row's position within the page. */
                    if ((ND_OCTET_GET(buf, idx) >> (7 - (x & 7))) & 1u)
                        v |= (nd_u8)(1u << bit);
                    idx = (nd_u16)(idx + row_octets);
                    y++;
                }
                ND_OCTET_SET(chunk, n, v);
                n++;
                x++;
            }
            r = nd_bus_data(p->bus, chunk, n);
            if (r != ND_OK) return r;
        }
    }
    return ND_OK;
}

static nd_result oled_init(nd_panel *p) ND_REENTRANT
{
    nd_result r;

    nd_bus_reset_pulse(p->bus);

    /* SSD1306 and SH1106 take command arguments as COMMANDS, not data. */
    p->init_args_are_cmds = 1;

    r = nd_panel_run_init(p, p->init_seq);
    if (r != ND_OK) return r;

    /* Multiplex and COM pins depend on height, so they are set from cfg
       rather than baked into the sequence: 0x12 for a 64-row panel and 0x02
       for a 32-row one, and getting it wrong gives doubled or missing rows. */
    r = nd_bus_cmd(p->bus, OLED_SETMULTIPLEX);       if (r != ND_OK) return r;
    r = nd_bus_cmd(p->bus, (nd_u8)(p->cfg.height - 1)); if (r != ND_OK) return r;

    r = nd_bus_cmd(p->bus, OLED_SETCOMPINS);         if (r != ND_OK) return r;
    r = nd_bus_cmd(p->bus, (nd_u8)(p->cfg.height > 32 ? 0x12 : 0x02));
    if (r != ND_OK) return r;

    r = nd_ssd1306_set_contrast(p, 0xCF);            if (r != ND_OK) return r;
    r = oled_set_invert(p, p->cfg.invert);           if (r != ND_OK) return r;
    r = oled_set_rotation(p, ND_ROT_0);              if (r != ND_OK) return r;

    return nd_bus_cmd(p->bus, OLED_DISPLAYON);
}

static const nd_panel_vt OLED_VT = {
    oled_init,
    oled_set_window,
    oled_write_pixels,
    oled_fill_pixels,
    oled_set_rotation,
    oled_set_invert,
    oled_set_sleep,
    oled_flush          /* page-addressed: the buffer goes out whole */
};

nd_result nd_ssd1306_set_contrast(nd_panel *panel, nd_u8 contrast)
{
    nd_result r;
    if (!panel || !panel->bus) return ND_ERR_PARAM;
    r = nd_bus_cmd(panel->bus, OLED_SETCONTRAST);
    if (r != ND_OK) return r;
    /* The contrast value is an ARGUMENT, and on this part arguments are
       commands. Sent as data it lands in display RAM as eight stray pixels
       and the contrast never changes. */
    return nd_bus_cmd(panel->bus, contrast);
}

nd_result nd_ssd1306_init(nd_panel *panel, nd_bus *bus, const nd_panel_cfg *cfg)
{
    if (!panel || !bus || !cfg) return ND_ERR_PARAM;

    panel->vt = &OLED_VT;
    panel->bus = bus;
    panel->cfg = *cfg;
    panel->state = 0;
    nd_panel_apply_size(panel);

    /* Geometry selects the controller, so a config cannot disagree with it. */
    panel->init_seq = is_sh1106(panel) ? SH1106_INIT : SSD1306_INIT;

    return oled_init(panel);
}

/* =====================================================================
 * Module presets
 * ===================================================================== */

static void base(nd_panel_cfg *c)
{
    c->pixfmt = ND_FMT_MONO;
    c->order = ND_ORDER_RGB;    /* meaningless on a mono panel */
    c->madctl_base = 0;
    c->invert = ND_FALSE;
}

void nd_ssd1306_cfg_128x64(nd_panel_cfg *cfg)
{
    if (!cfg) return;
    base(cfg);
    cfg->width = 128; cfg->height = 64;
    cfg->mem_width = 128; cfg->mem_height = 64;
    cfg->col_start = 0; cfg->row_start = 0;
}

void nd_ssd1306_cfg_128x32(nd_panel_cfg *cfg)
{
    if (!cfg) return;
    base(cfg);
    cfg->width = 128; cfg->height = 32;
    cfg->mem_width = 128; cfg->mem_height = 32;
    cfg->col_start = 0; cfg->row_start = 0;
}

void nd_sh1106_cfg_128x64(nd_panel_cfg *cfg)
{
    /*
     * 132 columns of memory behind a 128 px window. The col_start of 2 is the
     * entire difference between a correct display and the two-pixel offset
     * with edge noise that this part is notorious for.
     */
    if (!cfg) return;
    base(cfg);
    cfg->width = 128; cfg->height = 64;
    cfg->mem_width = 132; cfg->mem_height = 64;
    cfg->col_start = 2; cfg->row_start = 0;
}
