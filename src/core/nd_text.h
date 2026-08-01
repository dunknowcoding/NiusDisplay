/*
 * NiusDisplay - font engine.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Two font shapes, because the targets differ by three orders of magnitude in
 * flash:
 *
 *   FIXED         every glyph the same box, no per-glyph table. A 5x7 ASCII
 *                 set costs 475 octets and needs no index, which is what makes
 *                 text possible on a PIC16 with 3.5 KB of program memory.
 *   PROPORTIONAL  per-glyph width, offsets and advance. Looks far better and
 *                 costs an index entry per glyph.
 *
 * Both are ND_ROM so nothing lands in RAM. Glyph bitmaps are MSB-first and
 * row-padded to whole octets, matching nd_gfx_bitmap and every font converter
 * in common use.
 */

#ifndef ND_TEXT_H
#define ND_TEXT_H

#include "nd_gfx.h"

#if ND_ENABLE_TEXT

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    ND_FONT_FIXED = 0,
    ND_FONT_PROPORTIONAL
} nd_font_kind;

/*
 * Per-glyph metrics for proportional fonts.
 *
 * x_off/y_off place the bitmap relative to the cursor and baseline, which is
 * what lets a comma descend and an apostrophe sit high. advance is the pen
 * movement and is NOT the same as width: a space has advance but no bitmap,
 * and kerned glyphs advance less than they occupy.
 */
typedef struct {
    nd_u16 offset;      /* into the bitmap blob */
    nd_u8  width;
    nd_u8  height;
    nd_i8  x_off;
    nd_i8  y_off;
    nd_u8  advance;
} nd_glyph;

typedef struct {
    nd_u8  kind;            /* nd_font_kind */
    nd_u8  first;           /* first code point present */
    nd_u8  last;            /* last code point present  */

    nd_u8  width;           /* FIXED: glyph box; PROPORTIONAL: max, for sizing */
    nd_u8  height;
    nd_u8  advance;         /* FIXED: pen step including any spacing */
    nd_i8  baseline;        /* rows from the glyph top to the baseline */

    ND_ROM nd_u8   *bitmap;
    ND_ROM nd_glyph *glyphs;    /* NULL for FIXED */
} nd_font;

/* --- drawing state ---------------------------------------------------- */

typedef struct {
    const nd_font *font;
    nd_coord cursor_x;
    nd_coord cursor_y;
    nd_color fg;
    nd_color bg;
    nd_u8    has_bg;        /* nd_bool: opaque background behind glyphs */
    nd_u8    size_x;        /* integer scale; 1 = native */
    nd_u8    size_y;
    nd_u8    wrap;          /* nd_bool: wrap at the right clip edge */
} nd_text_state;

void nd_text_init(nd_text_state *t, const nd_font *font);

void nd_text_set_cursor(nd_text_state *t, nd_coord x, nd_coord y);
void nd_text_set_color(nd_text_state *t, nd_color fg, nd_color bg, nd_bool has_bg);
void nd_text_set_size(nd_text_state *t, nd_u8 sx, nd_u8 sy);

/*
 * Draw one code point. Handles '\n' and '\r'. Returns the pen advance in
 * pixels, so callers can lay out without re-measuring.
 */
nd_coord nd_text_char(nd_gfx *g, nd_text_state *t, nd_u8 ch);

/* Draw a NUL-terminated string, honouring wrap. */
void nd_text_print(nd_gfx *g, nd_text_state *t, const char *s);

/* Width in pixels a string would occupy, without drawing it. Needed for
   centring and right-alignment, which are otherwise guesswork. */
nd_coord nd_text_width(const nd_text_state *t, const char *s);

/* Line height including scale. */
nd_coord nd_text_height(const nd_text_state *t);

/* --- built-in font ---------------------------------------------------- */

/*
 * 5x7 ASCII 0x20..0x7E in a 6x8 cell. The one font always available, so a
 * first sketch prints something without choosing a font or running a
 * converter. 570 octets of flash.
 */
extern const nd_font nd_font5x7;

#ifdef __cplusplus
}
#endif

#endif /* ND_ENABLE_TEXT */

#endif /* ND_TEXT_H */
