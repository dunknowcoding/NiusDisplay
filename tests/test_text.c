/*
 * Font engine: glyph placement, scaling, wrapping and measurement.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 */

#include "nd_test.h"
#include "nd_text.h"

#include <stdio.h>
#include <string.h>

static nd_result fk_init(nd_panel *p) ND_REENTRANT { ND_UNUSED(p); return ND_OK; }
static nd_result fk_win(nd_panel *p, nd_coord x, nd_coord y, nd_coord w, nd_coord h) ND_REENTRANT
{ ND_UNUSED(p); ND_UNUSED(x); ND_UNUSED(y); ND_UNUSED(w); ND_UNUSED(h); return ND_OK; }
static nd_result fk_wr(nd_panel *p, const nd_u8 *d, nd_u32 n) ND_REENTRANT
{ ND_UNUSED(p); ND_UNUSED(d); ND_UNUSED(n); return ND_OK; }
static nd_result fk_fill(nd_panel *p, nd_color c, nd_u32 n) ND_REENTRANT
{ ND_UNUSED(p); ND_UNUSED(c); ND_UNUSED(n); return ND_OK; }
static nd_result fk_rot(nd_panel *p, nd_u8 r) ND_REENTRANT
{ p->rotation = r; return ND_OK; }

static const nd_panel_vt FK = { fk_init, fk_win, fk_wr, fk_fill, fk_rot, 0, 0, 0 };

#define W 64
#define H 24
static nd_u8 fb[W * H * 2];
static nd_panel panel;
static nd_gfx   gfx;
static nd_text_state txt;

static void setup(void)
{
    memset(&panel, 0, sizeof panel);
    panel.vt = &FK;
    panel.cfg.width = W; panel.cfg.height = H;
    panel.cfg.mem_width = W; panel.cfg.mem_height = H;
    panel.cfg.pixfmt = ND_FMT_RGB565;
    panel.cfg.order = ND_ORDER_RGB;
    nd_panel_apply_size(&panel);
    memset(fb, 0, sizeof fb);
    nd_gfx_init(&gfx, &panel, ND_RENDER_FULL, fb, sizeof fb, 0);
    nd_text_init(&txt, &nd_font5x7);
    nd_text_set_color(&txt, ND_WHITE, ND_BLACK, ND_FALSE);
}

static nd_bool lit(nd_coord x, nd_coord y)
{
    nd_u32 i = ((nd_u32)y * W + (nd_u32)x) * 2u;
    return (nd_bool)((ND_OCTET_GET(fb, i) | ND_OCTET_GET(fb, i + 1)) != 0);
}

/* Count lit pixels in a box - a cheap way to assert a glyph appeared without
   pinning its exact shape, which would make the font unmaintainable. */
static int lit_count(nd_coord x0, nd_coord y0, nd_coord w, nd_coord h)
{
    nd_coord x, y; int n = 0;
    for (y = y0; y < (nd_coord)(y0 + h); y++)
        for (x = x0; x < (nd_coord)(x0 + w); x++)
            if (lit(x, y)) n++;
    return n;
}

/* =====================================================================
 * Metrics
 * ===================================================================== */

ND_TEST(builtin_font_is_5x7_with_a_6_pixel_advance)
{
    ND_ASSERT_EQ(nd_font5x7.width, 5);
    ND_ASSERT_EQ(nd_font5x7.height, 7);
    ND_ASSERT_EQ(nd_font5x7.advance, 6);
    ND_ASSERT_EQ(nd_font5x7.first, 0x20);
    ND_ASSERT_EQ(nd_font5x7.last, 0x7E);
}

ND_TEST(width_counts_the_advance_not_the_ink)
{
    /* "Hi" is 2 glyphs at 6 px advance, even though the ink is narrower.
       Measuring ink would make centred text drift. */
    setup();
    ND_ASSERT_EQ(nd_text_width(&txt, "Hi"), 12);
    ND_ASSERT_EQ(nd_text_width(&txt, ""), 0);
}

ND_TEST(width_scales_with_size)
{
    setup();
    nd_text_set_size(&txt, 2, 2);
    ND_ASSERT_EQ(nd_text_width(&txt, "Hi"), 24);
    ND_ASSERT_EQ(nd_text_height(&txt), 14);
}

ND_TEST(width_of_multiline_is_the_widest_line)
{
    /* Centring a block needs the widest line, not the total. */
    setup();
    ND_ASSERT_EQ(nd_text_width(&txt, "AB\nABCD"), 24);
}

ND_TEST(size_zero_is_clamped_to_one)
{
    /* A zero scale would make text silently vanish. */
    setup();
    nd_text_set_size(&txt, 0, 0);
    ND_ASSERT_EQ(txt.size_x, 1);
    ND_ASSERT_EQ(txt.size_y, 1);
}

/* =====================================================================
 * Rendering
 * ===================================================================== */

ND_TEST(a_glyph_actually_draws)
{
    setup();
    nd_text_set_cursor(&txt, 0, 0);
    nd_text_char(&gfx, &txt, 'A');
    /* 'A' in this font has 15 lit pixels; assert it is non-trivially drawn
       rather than pinning the exact bitmap. */
    ND_ASSERT_TRUE(lit_count(0, 0, 5, 7) > 8);
    ND_ASSERT_TRUE(lit(0, 6));      /* bottom-left leg */
    ND_ASSERT_TRUE(lit(4, 6));      /* bottom-right leg */
    ND_ASSERT_TRUE(!lit(0, 0));     /* apex is centred, corners are clear */
}

ND_TEST(space_draws_nothing_but_advances)
{
    setup();
    nd_text_set_cursor(&txt, 0, 0);
    nd_text_char(&gfx, &txt, ' ');
    ND_ASSERT_EQ(lit_count(0, 0, 6, 8), 0);
    ND_ASSERT_EQ(txt.cursor_x, 6);
}

ND_TEST(cursor_advances_by_the_font_advance)
{
    setup();
    nd_text_set_cursor(&txt, 0, 0);
    nd_text_char(&gfx, &txt, 'H');
    ND_ASSERT_EQ(txt.cursor_x, 6);
    nd_text_char(&gfx, &txt, 'i');
    ND_ASSERT_EQ(txt.cursor_x, 12);
}

ND_TEST(newline_returns_to_the_left_and_drops_a_line)
{
    setup();
    nd_text_set_cursor(&txt, 20, 0);
    nd_text_char(&gfx, &txt, '\n');
    ND_ASSERT_EQ(txt.cursor_x, 0);
    ND_ASSERT_EQ(txt.cursor_y, 7);
}

ND_TEST(carriage_return_returns_without_dropping)
{
    setup();
    nd_text_set_cursor(&txt, 20, 5);
    nd_text_char(&gfx, &txt, '\r');
    ND_ASSERT_EQ(txt.cursor_x, 0);
    ND_ASSERT_EQ(txt.cursor_y, 5);
}

ND_TEST(scaling_makes_each_pixel_a_block)
{
    setup();
    nd_text_set_cursor(&txt, 0, 0);
    nd_text_set_size(&txt, 2, 2);
    nd_text_char(&gfx, &txt, 'A');
    /* At 2x a lit source pixel becomes a 2x2 block, so the bottom-left leg
       occupies (0,12)..(1,13). */
    ND_ASSERT_TRUE(lit(0, 12));
    ND_ASSERT_TRUE(lit(1, 13));
    ND_ASSERT_EQ(txt.cursor_x, 12);
}

ND_TEST(opaque_background_fills_the_cell)
{
    setup();
    nd_text_set_color(&txt, ND_WHITE, ND_RED, ND_TRUE);
    nd_text_set_cursor(&txt, 0, 0);
    nd_text_char(&gfx, &txt, 'A');
    /* With a background every pixel of the 5x7 cell is written, so the
       previously blank apex corners are now red rather than untouched. */
    ND_ASSERT_TRUE(lit(0, 0));
    ND_ASSERT_EQ(lit_count(0, 0, 5, 7), 35);
}

ND_TEST(print_renders_a_whole_string)
{
    setup();
    nd_text_set_cursor(&txt, 0, 0);
    nd_text_print(&gfx, &txt, "Hi");
    ND_ASSERT_EQ(txt.cursor_x, 12);
    ND_ASSERT_TRUE(lit_count(0, 0, 12, 7) > 15);
}

ND_TEST(wrap_moves_to_the_next_line_at_the_right_edge)
{
    setup();
    /* 64 px wide at 6 px per glyph fits 10 glyphs; the 11th must wrap. */
    nd_text_set_cursor(&txt, 0, 0);
    nd_text_print(&gfx, &txt, "AAAAAAAAAAA");
    ND_ASSERT_EQ(txt.cursor_y, 7);
    ND_ASSERT_EQ(txt.cursor_x, 6);
}

ND_TEST(wrap_can_be_disabled)
{
    setup();
    txt.wrap = ND_FALSE;
    nd_text_set_cursor(&txt, 0, 0);
    nd_text_print(&gfx, &txt, "AAAAAAAAAAA");
    ND_ASSERT_EQ(txt.cursor_y, 0);      /* stayed on one line */
}

ND_TEST(glyphs_outside_the_font_are_skipped)
{
    /* Drawing a replacement box for every missing code point destroys the
       layout on a small panel; skipping degrades more gracefully. */
    setup();
    nd_text_set_cursor(&txt, 0, 0);
    nd_text_char(&gfx, &txt, 0x01);
    nd_text_char(&gfx, &txt, 0xFF);
    ND_ASSERT_EQ(txt.cursor_x, 0);
    ND_ASSERT_EQ(lit_count(0, 0, W, H), 0);
}

ND_TEST(text_is_clipped_like_any_other_drawing)
{
    setup();
    nd_gfx_set_clip(&gfx, 0, 0, 3, 7);
    nd_text_set_cursor(&txt, 0, 0);
    txt.wrap = ND_FALSE;
    nd_text_char(&gfx, &txt, 'A');
    /* Columns 3 and 4 of the glyph fall outside the clip. */
    ND_ASSERT_EQ(lit_count(3, 0, 2, 7), 0);
    ND_ASSERT_TRUE(lit_count(0, 0, 3, 7) > 0);
}

ND_TEST(text_off_the_left_edge_does_not_wrap_around)
{
    setup();
    txt.wrap = ND_FALSE;
    nd_text_set_cursor(&txt, -3, 0);
    nd_text_char(&gfx, &txt, 'A');
    /* Nothing may appear on the far right, which is what a negative
       coordinate would produce if it were treated as unsigned. */
    ND_ASSERT_EQ(lit_count((nd_coord)(W - 4), 0, 4, 7), 0);
}

static const nd_test_case CASES[] = {
    ND_CASE(builtin_font_is_5x7_with_a_6_pixel_advance),
    ND_CASE(width_counts_the_advance_not_the_ink),
    ND_CASE(width_scales_with_size),
    ND_CASE(width_of_multiline_is_the_widest_line),
    ND_CASE(size_zero_is_clamped_to_one),
    ND_CASE(a_glyph_actually_draws),
    ND_CASE(space_draws_nothing_but_advances),
    ND_CASE(cursor_advances_by_the_font_advance),
    ND_CASE(newline_returns_to_the_left_and_drops_a_line),
    ND_CASE(carriage_return_returns_without_dropping),
    ND_CASE(scaling_makes_each_pixel_a_block),
    ND_CASE(opaque_background_fills_the_cell),
    ND_CASE(print_renders_a_whole_string),
    ND_CASE(wrap_moves_to_the_next_line_at_the_right_edge),
    ND_CASE(wrap_can_be_disabled),
    ND_CASE(glyphs_outside_the_font_are_skipped),
    ND_CASE(text_is_clipped_like_any_other_drawing),
    ND_CASE(text_off_the_left_edge_does_not_wrap_around),
};

int main(void)
{
    int fail = nd_test_run("text engine", CASES, sizeof CASES / sizeof CASES[0]);
    printf("TOTAL: %d run, %d failed\n", nd_test_total_run, nd_test_total_fail);
    return fail ? 1 : 0;
}
