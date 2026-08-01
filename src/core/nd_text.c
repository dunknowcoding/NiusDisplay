/*
 * NiusDisplay - font engine.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 */

#include "nd_text.h"


#if ND_ENABLE_TEXT
void nd_text_init(nd_text_state *t, const nd_font *font)
{
    if (!t) return;
    t->font = font;
    t->cursor_x = 0;
    t->cursor_y = 0;
    t->fg = ND_WHITE;
    t->bg = ND_BLACK;
    t->has_bg = ND_FALSE;
    t->size_x = 1;
    t->size_y = 1;
    t->wrap = ND_TRUE;
}

void nd_text_set_cursor(nd_text_state *t, nd_coord x, nd_coord y)
{
    if (!t) return;
    t->cursor_x = x;
    t->cursor_y = y;
}

void nd_text_set_color(nd_text_state *t, nd_color fg, nd_color bg, nd_bool has_bg)
{
    if (!t) return;
    t->fg = fg;
    t->bg = bg;
    t->has_bg = has_bg;
}

void nd_text_set_size(nd_text_state *t, nd_u8 sx, nd_u8 sy)
{
    if (!t) return;
    /* Zero would make text vanish silently; clamp so a bad value is visible
       as unscaled text rather than nothing at all. */
    t->size_x = (nd_u8)(sx ? sx : 1);
    t->size_y = (nd_u8)(sy ? sy : 1);
}

nd_coord nd_text_height(const nd_text_state *t)
{
    if (!t || !t->font) return 0;
    return (nd_coord)(t->font->height * t->size_y);
}

/* =====================================================================
 * Glyph lookup
 * ===================================================================== */

/*
 * Returns 0 when the code point is outside the font. Callers substitute
 * nothing rather than drawing a box: on a 128x32 OLED a row of replacement
 * boxes destroys the layout, whereas a missing accent is usually survivable.
 */
static const nd_glyph *glyph_of(const nd_font *f, nd_u8 ch)
{
    if (!f || ch < f->first || ch > f->last) return 0;
    if (f->kind != ND_FONT_PROPORTIONAL) return 0;
    return &f->glyphs[ch - f->first];
}

/* =====================================================================
 * Drawing
 * ===================================================================== */

static void draw_scaled(nd_gfx *g, nd_text_state *t,
                        ND_ROM nd_u8 *bits, nd_coord x0, nd_coord y0,
                        nd_u8 w, nd_u8 h)
{
    nd_u8 row, col;
    nd_u16 row_octets = (nd_u16)((w + 7) / 8);

    for (row = 0; row < h; row++) {
        for (col = 0; col < w; col++) {
            nd_u16 idx = (nd_u16)(row * row_octets + (col >> 3));
            nd_u8 octet = ND_ROM_U8(&bits[idx]);
            nd_u8 on = (nd_u8)((octet >> (7 - (col & 7))) & 1u);
            nd_coord px = (nd_coord)(x0 + (nd_coord)col * t->size_x);
            nd_coord py = (nd_coord)(y0 + (nd_coord)row * t->size_y);

            if (on) {
                if (t->size_x == 1 && t->size_y == 1)
                    nd_gfx_pixel(g, px, py, t->fg);
                else
                    nd_gfx_fill_rect(g, px, py, t->size_x, t->size_y, t->fg);
            } else if (t->has_bg) {
                if (t->size_x == 1 && t->size_y == 1)
                    nd_gfx_pixel(g, px, py, t->bg);
                else
                    nd_gfx_fill_rect(g, px, py, t->size_x, t->size_y, t->bg);
            }
        }
    }
}

nd_coord nd_text_char(nd_gfx *g, nd_text_state *t, nd_u8 ch)
{
    const nd_font *f;
    nd_coord advance;

    if (!g || !t || !t->font) return 0;
    f = t->font;

    if (ch == '\n') {
        t->cursor_y = (nd_coord)(t->cursor_y + nd_text_height(t));
        t->cursor_x = g ? g->clip.x : 0;
        return 0;
    }
    if (ch == '\r') {
        t->cursor_x = g ? g->clip.x : 0;
        return 0;
    }

    if (f->kind == ND_FONT_FIXED) {
        nd_u16 cell_octets;
        if (ch < f->first || ch > f->last) return 0;

        cell_octets = (nd_u16)(((f->width + 7) / 8) * f->height);
        advance = (nd_coord)(f->advance * t->size_x);

        if (t->wrap &&
            (nd_coord)(t->cursor_x + advance) > (nd_coord)(g->clip.x + g->clip.w)) {
            t->cursor_x = g->clip.x;
            t->cursor_y = (nd_coord)(t->cursor_y + nd_text_height(t));
        }

        draw_scaled(g, t, &f->bitmap[(nd_u16)(ch - f->first) * cell_octets],
                    t->cursor_x, t->cursor_y, f->width, f->height);
    } else {
        const nd_glyph *gl = glyph_of(f, ch);
        if (!gl) return 0;

        advance = (nd_coord)(ND_ROM_U8(&gl->advance) * t->size_x);

        if (t->wrap &&
            (nd_coord)(t->cursor_x + advance) > (nd_coord)(g->clip.x + g->clip.w)) {
            t->cursor_x = g->clip.x;
            t->cursor_y = (nd_coord)(t->cursor_y + nd_text_height(t));
        }

        /*
         * x_off/y_off are signed and applied at the scaled pen position, which
         * is what keeps a descender below the baseline at every size instead
         * of drifting as the scale grows.
         */
        {
            nd_i8 xo = (nd_i8)ND_ROM_U8(&gl->x_off);
            nd_i8 yo = (nd_i8)ND_ROM_U8(&gl->y_off);
            nd_u8 gw = ND_ROM_U8(&gl->width);
            nd_u8 gh = ND_ROM_U8(&gl->height);
            nd_u16 off = (nd_u16)((ND_ROM_U8((nd_u8 *)&gl->offset + 1) << 8) |
                                   ND_ROM_U8((nd_u8 *)&gl->offset));

            if (gw && gh)
                draw_scaled(g, t, &f->bitmap[off],
                            (nd_coord)(t->cursor_x + (nd_coord)xo * t->size_x),
                            (nd_coord)(t->cursor_y + (nd_coord)(f->baseline + yo) * t->size_y),
                            gw, gh);
        }
    }

    t->cursor_x = (nd_coord)(t->cursor_x + advance);
    return advance;
}

void nd_text_print(nd_gfx *g, nd_text_state *t, const char *s)
{
    if (!g || !t || !s) return;
    while (*s) nd_text_char(g, t, (nd_u8)*s++);
}

nd_coord nd_text_width(const nd_text_state *t, const char *s)
{
    nd_coord w = 0, best = 0;

    if (!t || !t->font || !s) return 0;

    while (*s) {
        nd_u8 ch = (nd_u8)*s++;
        if (ch == '\n') {
            /* Report the widest line, which is what centring a multi-line
               block actually needs. */
            if (w > best) best = w;
            w = 0;
            continue;
        }
        if (ch == '\r') continue;

        if (t->font->kind == ND_FONT_FIXED) {
            if (ch >= t->font->first && ch <= t->font->last)
                w = (nd_coord)(w + t->font->advance * t->size_x);
        } else {
            const nd_glyph *gl = glyph_of(t->font, ch);
            if (gl) w = (nd_coord)(w + ND_ROM_U8(&gl->advance) * t->size_x);
        }
    }
    return (nd_coord)(w > best ? w : best);
}

#endif /* ND_ENABLE_TEXT */
