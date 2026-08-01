/*
 * NiusDisplay - drawing surface and primitives.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 */

#include "nd_gfx.h"

/* =====================================================================
 * Buffer sizing
 * ===================================================================== */

nd_u32 nd_gfx_buffer_octets(nd_u8 mode, nd_coord w, nd_coord h,
                            nd_u8 fmt, nd_coord page_h)
{
    nd_u32 rows, bits, row_octets;

    if (mode == ND_RENDER_DIRECT) return 0;
    if (w <= 0 || h <= 0) return 0;

    rows = (mode == ND_RENDER_PAGE) ? (nd_u32)(page_h > 0 ? page_h : 8)
                                    : (nd_u32)h;
    bits = (nd_u32)ND_ROM_U8(&nd_pixfmt_bits[fmt & 7u]);

    /*
     * Rows are octet-aligned. A 1bpp 132-wide panel would otherwise need
     * 16.5 octets per row, and a fractional stride makes every row-addressing
     * calculation a source of off-by-one errors for no memory saving worth
     * having.
     */
    row_octets = (((nd_u32)w * bits) + 7u) / 8u;
    return row_octets * rows;
}

/* =====================================================================
 * Lifecycle
 * ===================================================================== */

nd_result nd_gfx_init(nd_gfx *g, nd_panel *panel, nd_u8 mode,
                      nd_u8 *buffer, nd_u32 buffer_octets, nd_coord page_h)
{
    nd_u32 need;

    if (!g || !panel) return ND_ERR_PARAM;

    g->panel = panel;
    g->mode = mode;
    g->fmt = panel->cfg.pixfmt;
    g->width = panel->w;
    g->height = panel->h;
    g->buf = buffer;
    g->buf_octets = buffer_octets;
    g->page_y = 0;
    g->page_h = (mode == ND_RENDER_PAGE) ? (page_h > 0 ? page_h : 8) : g->height;
    g->dirty_valid = ND_FALSE;

    if (mode != ND_RENDER_DIRECT) {
        if (!buffer) return ND_ERR_PARAM;
        need = nd_gfx_buffer_octets(mode, g->width, g->height, g->fmt, g->page_h);
        /* Refusing here beats a buffer overrun that shows up as corruption
           somewhere unrelated. */
        if (buffer_octets < need) return ND_ERR_NOMEM;
    }

    nd_gfx_clear_clip(g);
    return ND_OK;
}

void nd_gfx_set_rotation(nd_gfx *g, nd_u8 rotation)
{
    if (!g || !g->panel) return;
    if (g->panel->vt && g->panel->vt->set_rotation)
        g->panel->vt->set_rotation(g->panel, rotation);
    g->width = g->panel->w;
    g->height = g->panel->h;
    nd_gfx_clear_clip(g);
}

void nd_gfx_clear_clip(nd_gfx *g)
{
    if (!g) return;
    g->clip.x = 0;
    g->clip.y = 0;
    g->clip.w = g->width;
    g->clip.h = g->height;
}

void nd_gfx_set_clip(nd_gfx *g, nd_coord x, nd_coord y, nd_coord w, nd_coord h)
{
    nd_coord x1, y1;
    if (!g) return;

    /* Intersect with the surface. A clip window reaching outside it would let
       later drawing escape the buffer. */
    x1 = (nd_coord)(x + w);
    y1 = (nd_coord)(y + h);
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (x1 > g->width)  x1 = g->width;
    if (y1 > g->height) y1 = g->height;

    g->clip.x = x;
    g->clip.y = y;
    g->clip.w = (nd_coord)(x1 > x ? x1 - x : 0);
    g->clip.h = (nd_coord)(y1 > y ? y1 - y : 0);
}

/* =====================================================================
 * Dirty tracking
 * ===================================================================== */

static void mark_dirty(nd_gfx *g, nd_coord x, nd_coord y, nd_coord w, nd_coord h)
{
    nd_coord x1, y1;

    if (g->mode == ND_RENDER_DIRECT) return;
    if (w <= 0 || h <= 0) return;

    if (!g->dirty_valid) {
        g->dirty.x = x; g->dirty.y = y; g->dirty.w = w; g->dirty.h = h;
        g->dirty_valid = ND_TRUE;
        return;
    }
    x1 = (nd_coord)ND_MAX(g->dirty.x + g->dirty.w, x + w);
    y1 = (nd_coord)ND_MAX(g->dirty.y + g->dirty.h, y + h);
    g->dirty.x = ND_MIN(g->dirty.x, x);
    g->dirty.y = ND_MIN(g->dirty.y, y);
    g->dirty.w = (nd_coord)(x1 - g->dirty.x);
    g->dirty.h = (nd_coord)(y1 - g->dirty.y);
}

/* =====================================================================
 * Pixel plotting
 * ===================================================================== */

static nd_bool clipped(const nd_gfx *g, nd_coord x, nd_coord y)
{
    return (nd_bool)(x < g->clip.x || y < g->clip.y ||
                     x >= (nd_coord)(g->clip.x + g->clip.w) ||
                     y >= (nd_coord)(g->clip.y + g->clip.h));
}

static void buf_pixel(nd_gfx *g, nd_coord x, nd_coord y, nd_color c)
{
    nd_u32 bits = (nd_u32)ND_ROM_U8(&nd_pixfmt_bits[g->fmt & 7u]);
    nd_u32 row_octets = (((nd_u32)g->width * bits) + 7u) / 8u;
    nd_coord ly = (nd_coord)(g->mode == ND_RENDER_PAGE ? y - g->page_y : y);

    if (bits >= 8u) {
        nd_u32 idx = (nd_u32)ly * row_octets + ((nd_u32)x * bits) / 8u;
        nd_color_pack(g->buf, idx, c, g->fmt, g->panel->cfg.order);
    } else {
        /* Sub-octet formats index by pixel, not by octet. */
        nd_u32 pix = (nd_u32)ly * ((row_octets * 8u) / bits) + (nd_u32)x;
        nd_color_pack_bits(g->buf, pix, c, g->fmt);
    }
}

void nd_gfx_pixel(nd_gfx *g, nd_coord x, nd_coord y, nd_color c)
{
    if (!g) return;
    if (clipped(g, x, y)) return;

    if (g->mode == ND_RENDER_PAGE) {
        /* Outside the current band: the caller redraws per band, so silently
           skipping is correct rather than an error. */
        if (y < g->page_y || y >= (nd_coord)(g->page_y + g->page_h)) return;
    }

    if (g->mode == ND_RENDER_DIRECT) {
        nd_panel *p = g->panel;
        if (!p->vt) return;
        p->vt->set_window(p, x, y, 1, 1);
        p->vt->fill_pixels(p, c, 1);
        return;
    }

    buf_pixel(g, x, y, c);
    mark_dirty(g, x, y, 1, 1);
}

/* =====================================================================
 * Rectangles
 * ===================================================================== */

void nd_gfx_fill_rect(nd_gfx *g, nd_coord x, nd_coord y,
                      nd_coord w, nd_coord h, nd_color c)
{
    nd_coord x1, y1, iy, ix;

    if (!g || w <= 0 || h <= 0) return;

    /* Clip first, so an off-screen shape costs nothing rather than looping
       over thousands of rejected pixels. */
    x1 = (nd_coord)(x + w);
    y1 = (nd_coord)(y + h);
    if (x < g->clip.x) x = g->clip.x;
    if (y < g->clip.y) y = g->clip.y;
    if (x1 > (nd_coord)(g->clip.x + g->clip.w)) x1 = (nd_coord)(g->clip.x + g->clip.w);
    if (y1 > (nd_coord)(g->clip.y + g->clip.h)) y1 = (nd_coord)(g->clip.y + g->clip.h);
    if (x1 <= x || y1 <= y) return;

    if (g->mode == ND_RENDER_PAGE) {
        if (y < g->page_y) y = g->page_y;
        if (y1 > (nd_coord)(g->page_y + g->page_h)) y1 = (nd_coord)(g->page_y + g->page_h);
        if (y1 <= y) return;
    }

    if (g->mode == ND_RENDER_DIRECT) {
        nd_panel *p = g->panel;
        if (!p->vt) return;
        /*
         * One window and one fill for the whole rectangle. This is the reason
         * DIRECT mode is usable at all: a per-pixel path would repeat the
         * CASET/RASET/RAMWR handshake 76800 times for a full screen.
         */
        p->vt->set_window(p, x, y, (nd_coord)(x1 - x), (nd_coord)(y1 - y));
        p->vt->fill_pixels(p, c, (nd_u32)(x1 - x) * (nd_u32)(y1 - y));
        return;
    }

    for (iy = y; iy < y1; iy++)
        for (ix = x; ix < x1; ix++)
            buf_pixel(g, ix, iy, c);

    mark_dirty(g, x, y, (nd_coord)(x1 - x), (nd_coord)(y1 - y));
}

void nd_gfx_fill_screen(nd_gfx *g, nd_color c)
{
    if (!g) return;
    nd_gfx_fill_rect(g, 0, 0, g->width, g->height, c);
}

void nd_gfx_hline(nd_gfx *g, nd_coord x, nd_coord y, nd_coord w, nd_color c)
{
    nd_gfx_fill_rect(g, x, y, w, 1, c);
}

void nd_gfx_vline(nd_gfx *g, nd_coord x, nd_coord y, nd_coord h, nd_color c)
{
    nd_gfx_fill_rect(g, x, y, 1, h, c);
}

void nd_gfx_rect(nd_gfx *g, nd_coord x, nd_coord y,
                 nd_coord w, nd_coord h, nd_color c)
{
    if (!g || w <= 0 || h <= 0) return;
    nd_gfx_hline(g, x, y, w, c);
    nd_gfx_hline(g, x, (nd_coord)(y + h - 1), w, c);
    /* Corners already covered, so the verticals are inset. */
    nd_gfx_vline(g, x, (nd_coord)(y + 1), (nd_coord)(h - 2), c);
    nd_gfx_vline(g, (nd_coord)(x + w - 1), (nd_coord)(y + 1), (nd_coord)(h - 2), c);
}

/* =====================================================================
 * Lines
 * ===================================================================== */

void nd_gfx_line(nd_gfx *g, nd_coord x0, nd_coord y0,
                 nd_coord x1, nd_coord y1, nd_color c)
{
    nd_coord dx, dy, sx, sy, err, e2;

    if (!g) return;

    /* Axis-aligned lines go through fill_rect, which in DIRECT mode is one
       window instead of one per pixel. Worth the special case: UI work is
       mostly axis-aligned. */
    if (y0 == y1) {
        if (x1 < x0) ND_SWAP(nd_coord, x0, x1);
        nd_gfx_hline(g, x0, y0, (nd_coord)(x1 - x0 + 1), c);
        return;
    }
    if (x0 == x1) {
        if (y1 < y0) ND_SWAP(nd_coord, y0, y1);
        nd_gfx_vline(g, x0, y0, (nd_coord)(y1 - y0 + 1), c);
        return;
    }

    /* Bresenham: integer only, so it runs the same on a PIC16 as on an ESP32. */
    dx = (nd_coord)ND_ABS(x1 - x0);
    dy = (nd_coord)-ND_ABS(y1 - y0);
    sx = (nd_coord)(x0 < x1 ? 1 : -1);
    sy = (nd_coord)(y0 < y1 ? 1 : -1);
    err = (nd_coord)(dx + dy);

    for (;;) {
        nd_gfx_pixel(g, x0, y0, c);
        if (x0 == x1 && y0 == y1) break;
        e2 = (nd_coord)(2 * err);
        if (e2 >= dy) { err = (nd_coord)(err + dy); x0 = (nd_coord)(x0 + sx); }
        if (e2 <= dx) { err = (nd_coord)(err + dx); y0 = (nd_coord)(y0 + sy); }
    }
}

#if ND_ENABLE_SHAPES

/* =====================================================================
 * Circles
 * ===================================================================== */

void nd_gfx_circle(nd_gfx *g, nd_coord cx, nd_coord cy, nd_coord r, nd_color c)
{
    nd_coord x = 0, y = r, d = (nd_coord)(3 - 2 * r);

    if (!g || r < 0) return;
    if (r == 0) { nd_gfx_pixel(g, cx, cy, c); return; }

    while (x <= y) {
        /* Eight-way symmetry: one octant computed, eight plotted. */
        nd_gfx_pixel(g, (nd_coord)(cx + x), (nd_coord)(cy + y), c);
        nd_gfx_pixel(g, (nd_coord)(cx - x), (nd_coord)(cy + y), c);
        nd_gfx_pixel(g, (nd_coord)(cx + x), (nd_coord)(cy - y), c);
        nd_gfx_pixel(g, (nd_coord)(cx - x), (nd_coord)(cy - y), c);
        nd_gfx_pixel(g, (nd_coord)(cx + y), (nd_coord)(cy + x), c);
        nd_gfx_pixel(g, (nd_coord)(cx - y), (nd_coord)(cy + x), c);
        nd_gfx_pixel(g, (nd_coord)(cx + y), (nd_coord)(cy - x), c);
        nd_gfx_pixel(g, (nd_coord)(cx - y), (nd_coord)(cy - x), c);

        if (d < 0) d = (nd_coord)(d + 4 * x + 6);
        else { d = (nd_coord)(d + 4 * (x - y) + 10); y--; }
        x++;
    }
}

void nd_gfx_fill_circle(nd_gfx *g, nd_coord cx, nd_coord cy, nd_coord r, nd_color c)
{
    nd_coord x = 0, y = r, d = (nd_coord)(3 - 2 * r);

    if (!g || r < 0) return;
    if (r == 0) { nd_gfx_pixel(g, cx, cy, c); return; }

    while (x <= y) {
        /* Spans rather than pixels, so DIRECT mode issues a handful of window
           writes instead of one per pixel. */
        nd_gfx_hline(g, (nd_coord)(cx - x), (nd_coord)(cy + y), (nd_coord)(2 * x + 1), c);
        nd_gfx_hline(g, (nd_coord)(cx - x), (nd_coord)(cy - y), (nd_coord)(2 * x + 1), c);
        nd_gfx_hline(g, (nd_coord)(cx - y), (nd_coord)(cy + x), (nd_coord)(2 * y + 1), c);
        nd_gfx_hline(g, (nd_coord)(cx - y), (nd_coord)(cy - x), (nd_coord)(2 * y + 1), c);

        if (d < 0) d = (nd_coord)(d + 4 * x + 6);
        else { d = (nd_coord)(d + 4 * (x - y) + 10); y--; }
        x++;
    }
}

/* =====================================================================
 * Rounded rectangles
 * ===================================================================== */

static void quarter(nd_gfx *g, nd_coord cx, nd_coord cy, nd_coord r,
                    nd_u8 corners, nd_color c)
{
    nd_coord x = 0, y = r, d = (nd_coord)(3 - 2 * r);
    while (x <= y) {
        if (corners & 0x1u) {   /* bottom right */
            nd_gfx_pixel(g, (nd_coord)(cx + x), (nd_coord)(cy + y), c);
            nd_gfx_pixel(g, (nd_coord)(cx + y), (nd_coord)(cy + x), c);
        }
        if (corners & 0x2u) {   /* top right */
            nd_gfx_pixel(g, (nd_coord)(cx + x), (nd_coord)(cy - y), c);
            nd_gfx_pixel(g, (nd_coord)(cx + y), (nd_coord)(cy - x), c);
        }
        if (corners & 0x4u) {   /* bottom left */
            nd_gfx_pixel(g, (nd_coord)(cx - x), (nd_coord)(cy + y), c);
            nd_gfx_pixel(g, (nd_coord)(cx - y), (nd_coord)(cy + x), c);
        }
        if (corners & 0x8u) {   /* top left */
            nd_gfx_pixel(g, (nd_coord)(cx - x), (nd_coord)(cy - y), c);
            nd_gfx_pixel(g, (nd_coord)(cx - y), (nd_coord)(cy - x), c);
        }
        if (d < 0) d = (nd_coord)(d + 4 * x + 6);
        else { d = (nd_coord)(d + 4 * (x - y) + 10); y--; }
        x++;
    }
}

void nd_gfx_round_rect(nd_gfx *g, nd_coord x, nd_coord y,
                       nd_coord w, nd_coord h, nd_coord r, nd_color c)
{
    nd_coord max_r;
    if (!g || w <= 0 || h <= 0) return;

    /* Clamp before use: a radius larger than half the shorter side makes the
       arcs cross and draws a shape inside out. */
    max_r = (nd_coord)((w < h ? w : h) / 2);
    if (r > max_r) r = max_r;
    if (r <= 0) { nd_gfx_rect(g, x, y, w, h, c); return; }

    nd_gfx_hline(g, (nd_coord)(x + r), y, (nd_coord)(w - 2 * r), c);
    nd_gfx_hline(g, (nd_coord)(x + r), (nd_coord)(y + h - 1), (nd_coord)(w - 2 * r), c);
    nd_gfx_vline(g, x, (nd_coord)(y + r), (nd_coord)(h - 2 * r), c);
    nd_gfx_vline(g, (nd_coord)(x + w - 1), (nd_coord)(y + r), (nd_coord)(h - 2 * r), c);

    quarter(g, (nd_coord)(x + r),         (nd_coord)(y + r),         r, 0x8, c);
    quarter(g, (nd_coord)(x + w - r - 1), (nd_coord)(y + r),         r, 0x2, c);
    quarter(g, (nd_coord)(x + r),         (nd_coord)(y + h - r - 1), r, 0x4, c);
    quarter(g, (nd_coord)(x + w - r - 1), (nd_coord)(y + h - r - 1), r, 0x1, c);
}

void nd_gfx_fill_round_rect(nd_gfx *g, nd_coord x, nd_coord y,
                            nd_coord w, nd_coord h, nd_coord r, nd_color c)
{
    nd_coord max_r, i, dy;
    if (!g || w <= 0 || h <= 0) return;

    max_r = (nd_coord)((w < h ? w : h) / 2);
    if (r > max_r) r = max_r;
    if (r <= 0) { nd_gfx_fill_rect(g, x, y, w, h, c); return; }

    nd_gfx_fill_rect(g, x, (nd_coord)(y + r), w, (nd_coord)(h - 2 * r), c);

    for (i = 0; i < r; i++) {
        /* Integer circle span for this row of the corner. */
        nd_coord dx = 0, yy = r, d = (nd_coord)(3 - 2 * r);
        nd_coord span = 0;
        while (dx <= yy) {
            if (yy == (nd_coord)(r - i - 1)) { span = dx; break; }
            if (dx == (nd_coord)(r - i - 1)) { span = yy; break; }
            if (d < 0) d = (nd_coord)(d + 4 * dx + 6);
            else { d = (nd_coord)(d + 4 * (dx - yy) + 10); yy--; }
            dx++;
        }
        dy = i;
        nd_gfx_hline(g, (nd_coord)(x + r - span), (nd_coord)(y + dy),
                     (nd_coord)(w - 2 * (r - span)), c);
        nd_gfx_hline(g, (nd_coord)(x + r - span), (nd_coord)(y + h - 1 - dy),
                     (nd_coord)(w - 2 * (r - span)), c);
    }
}

/* =====================================================================
 * Triangles
 * ===================================================================== */

void nd_gfx_triangle(nd_gfx *g, nd_coord x0, nd_coord y0, nd_coord x1,
                     nd_coord y1, nd_coord x2, nd_coord y2, nd_color c)
{
    nd_gfx_line(g, x0, y0, x1, y1, c);
    nd_gfx_line(g, x1, y1, x2, y2, c);
    nd_gfx_line(g, x2, y2, x0, y0, c);
}

void nd_gfx_fill_triangle(nd_gfx *g, nd_coord x0, nd_coord y0, nd_coord x1,
                          nd_coord y1, nd_coord x2, nd_coord y2, nd_color c)
{
    nd_coord a, b, yy, last;
    nd_i32 dx01, dy01, dx02, dy02, dx12, dy12, sa = 0, sb = 0;

    if (!g) return;

    /* Sort by y so the shape splits into a flat-bottom and a flat-top half. */
    if (y0 > y1) { ND_SWAP(nd_coord, y0, y1); ND_SWAP(nd_coord, x0, x1); }
    if (y1 > y2) { ND_SWAP(nd_coord, y2, y1); ND_SWAP(nd_coord, x2, x1); }
    if (y0 > y1) { ND_SWAP(nd_coord, y0, y1); ND_SWAP(nd_coord, x0, x1); }

    if (y0 == y2) {     /* degenerate: all on one line */
        a = b = x0;
        if (x1 < a) a = x1; else if (x1 > b) b = x1;
        if (x2 < a) a = x2; else if (x2 > b) b = x2;
        nd_gfx_hline(g, a, y0, (nd_coord)(b - a + 1), c);
        return;
    }

    dx01 = (nd_i32)(x1 - x0); dy01 = (nd_i32)(y1 - y0);
    dx02 = (nd_i32)(x2 - x0); dy02 = (nd_i32)(y2 - y0);
    dx12 = (nd_i32)(x2 - x1); dy12 = (nd_i32)(y2 - y1);

    /* Include the middle row only once: in the upper half when the lower half
       will not run, otherwise the shared row is drawn twice, which shows on
       transparent or XOR draws. */
    last = (y1 == y2) ? y1 : (nd_coord)(y1 - 1);

    for (yy = y0; yy <= last; yy++) {
        a = (nd_coord)(x0 + sa / (dy01 ? dy01 : 1));
        b = (nd_coord)(x0 + sb / (dy02 ? dy02 : 1));
        sa += dx01;
        sb += dx02;
        if (a > b) ND_SWAP(nd_coord, a, b);
        nd_gfx_hline(g, a, yy, (nd_coord)(b - a + 1), c);
    }

    sa = (nd_i32)dx12 * (nd_i32)(yy - y1);
    sb = (nd_i32)dx02 * (nd_i32)(yy - y0);
    for (; yy <= y2; yy++) {
        a = (nd_coord)(x1 + sa / (dy12 ? dy12 : 1));
        b = (nd_coord)(x0 + sb / (dy02 ? dy02 : 1));
        sa += dx12;
        sb += dx02;
        if (a > b) ND_SWAP(nd_coord, a, b);
        nd_gfx_hline(g, a, yy, (nd_coord)(b - a + 1), c);
    }
}

#endif /* ND_ENABLE_SHAPES */

/* =====================================================================
 * Bitmaps
 * ===================================================================== */
#if ND_ENABLE_BITMAP

void nd_gfx_bitmap(nd_gfx *g, nd_coord x, nd_coord y,
                   ND_ROM nd_u8 *bits, nd_coord w, nd_coord h,
                   nd_color fg, nd_color bg, nd_bool has_bg)
{
    nd_coord ix, iy;
    nd_u16 row_octets;

    if (!g || !bits || w <= 0 || h <= 0) return;

    row_octets = (nd_u16)((w + 7) / 8);

    for (iy = 0; iy < h; iy++) {
        for (ix = 0; ix < w; ix++) {
            nd_u16 idx = (nd_u16)(iy * row_octets + (ix >> 3));
            nd_u8 octet = ND_ROM_U8(&bits[idx]);
            /* MSB first, matching every font and image converter in use. */
            nd_u8 on = (nd_u8)((octet >> (7 - (ix & 7))) & 1u);
            if (on) nd_gfx_pixel(g, (nd_coord)(x + ix), (nd_coord)(y + iy), fg);
            else if (has_bg) nd_gfx_pixel(g, (nd_coord)(x + ix), (nd_coord)(y + iy), bg);
        }
    }
}

#endif /* ND_ENABLE_BITMAP */

/* =====================================================================
 * Flushing
 * ===================================================================== */

void nd_gfx_first_page(nd_gfx *g)
{
    if (!g) return;
    g->page_y = 0;
    g->dirty_valid = ND_FALSE;
}

nd_bool nd_gfx_next_page(nd_gfx *g)
{
    if (!g || g->mode != ND_RENDER_PAGE) return ND_FALSE;

    nd_gfx_flush(g);
    g->page_y = (nd_coord)(g->page_y + g->page_h);
    if (g->page_y >= g->height) {
        g->page_y = 0;
        return ND_FALSE;
    }
    return ND_TRUE;
}

nd_result nd_gfx_flush(nd_gfx *g)
{
    nd_panel *p;
    nd_u32 octets;
    nd_u32 bits;

    if (!g) return ND_ERR_PARAM;
    if (g->mode == ND_RENDER_DIRECT) return ND_OK;   /* already on the panel */

    p = g->panel;
    if (!p || !p->vt) return ND_ERR_PARAM;

    bits = (nd_u32)ND_ROM_U8(&nd_pixfmt_bits[g->fmt & 7u]);
    octets = ((((nd_u32)g->width * bits) + 7u) / 8u) *
             (nd_u32)(g->mode == ND_RENDER_PAGE ? g->page_h : g->height);

    if (p->vt->flush) {
        /*
         * Page-addressed devices (OLED, e-paper, LED matrix) take the whole
         * buffer; they have no random access to write a sub-rectangle.
         *
         * set_window still has to be called first, and in PAGE mode it is the
         * ONLY thing that says WHICH band this buffer is. Without it a panel
         * flushing a one-page buffer has no way to know it is looking at rows
         * 32..39 rather than 0..7, and the honest thing for it to assume is
         * the top of the screen -- so all eight bands land on page 0 and the
         * display shows the first eighth of the image with everything else
         * black. That looks like a broken panel, not a missing argument.
         */
        nd_result r = ND_OK;

        /* Guarded: the vtable contract allows set_window to be absent on a
           device that has no random access at all, and a panel that does not
           need the coordinate must not be a null call. */
        if (p->vt->set_window)
            r = p->vt->set_window(p, 0,
                    g->mode == ND_RENDER_PAGE ? g->page_y : 0,
                    g->width,
                    g->mode == ND_RENDER_PAGE ? g->page_h : g->height);
        if (r != ND_OK) return r;

        r = p->vt->flush(p, g->buf, octets);
        g->dirty_valid = ND_FALSE;
        return r;
    }

    /* Random-access panel: push the buffer through a window. */
    p->vt->set_window(p, 0, g->mode == ND_RENDER_PAGE ? g->page_y : 0,
                      g->width,
                      g->mode == ND_RENDER_PAGE ? g->page_h : g->height);
    {
        nd_result r = p->vt->write_pixels(p, g->buf, octets);
        g->dirty_valid = ND_FALSE;
        return r;
    }
}
