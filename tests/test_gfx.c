/*
 * Graphics primitives, clipping, and the three render modes.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Drawing is checked by reading the framebuffer back, so these tests assert
 * what a viewer would see rather than which calls were made.
 */

#include "nd_test.h"
#include "nd_gfx.h"

#include <stdio.h>
#include <string.h>

extern nd_recorder nd_stub_rec;
void nd_stub_reset(void);

/* --- a panel that records windows and fills, for DIRECT-mode tests ----- */

static nd_coord last_wx, last_wy, last_ww, last_wh;
static nd_u32   last_fill_count;
static nd_u16   window_calls;

static nd_result fake_init(nd_panel *p) ND_REENTRANT { ND_UNUSED(p); return ND_OK; }

static nd_result fake_window(nd_panel *p, nd_coord x, nd_coord y,
                             nd_coord w, nd_coord h) ND_REENTRANT
{
    ND_UNUSED(p);
    last_wx = x; last_wy = y; last_ww = w; last_wh = h;
    window_calls++;
    return ND_OK;
}

static nd_result fake_write(nd_panel *p, const nd_u8 *d, nd_u32 n) ND_REENTRANT
{
    ND_UNUSED(p); ND_UNUSED(d); ND_UNUSED(n);
    return ND_OK;
}

static nd_result fake_fill(nd_panel *p, nd_color c, nd_u32 n) ND_REENTRANT
{
    ND_UNUSED(p); ND_UNUSED(c);
    last_fill_count = n;
    return ND_OK;
}

static nd_result fake_rot(nd_panel *p, nd_u8 r) ND_REENTRANT
{
    /* Swap logical dimensions on the odd quarter turns, as a real driver does. */
    if (r == ND_ROT_90 || r == ND_ROT_270) {
        p->w = p->cfg.height; p->h = p->cfg.width;
    } else {
        p->w = p->cfg.width;  p->h = p->cfg.height;
    }
    p->rotation = r;
    return ND_OK;
}

static const nd_panel_vt FAKE_VT = {
    fake_init, fake_window, fake_write, fake_fill, fake_rot, 0, 0, 0
};

static nd_panel panel;
static nd_gfx   gfx;

/* RGB565 framebuffer for a small surface. */
#define W 32
#define H 16
static nd_u8 fb[W * H * 2];

static void setup_full(void)
{
    memset(&panel, 0, sizeof panel);
    panel.vt = &FAKE_VT;
    panel.bus = 0;
    panel.cfg.width = W;  panel.cfg.height = H;
    panel.cfg.mem_width = W; panel.cfg.mem_height = H;
    panel.cfg.pixfmt = ND_FMT_RGB565;
    panel.cfg.order = ND_ORDER_RGB;
    nd_panel_apply_size(&panel);

    memset(fb, 0, sizeof fb);
    window_calls = 0;
    last_fill_count = 0;
    ND_ASSERT_EQ(nd_gfx_init(&gfx, &panel, ND_RENDER_FULL, fb, sizeof fb, 0), ND_OK);
}

static nd_u16 px(nd_coord x, nd_coord y)
{
    nd_u32 i = ((nd_u32)y * W + (nd_u32)x) * 2u;
    return (nd_u16)((ND_OCTET_GET(fb, i) << 8) | ND_OCTET_GET(fb, i + 1));
}

#define RED565   0xF800u
#define BLACK565 0x0000u

/* =====================================================================
 * Buffer sizing
 * ===================================================================== */

ND_TEST(buffer_sizing_matches_format)
{
    ND_ASSERT_EQ(nd_gfx_buffer_octets(ND_RENDER_DIRECT, 320, 240, ND_FMT_RGB565, 0), 0);
    ND_ASSERT_EQ(nd_gfx_buffer_octets(ND_RENDER_FULL, 320, 240, ND_FMT_RGB565, 0), 153600);
    ND_ASSERT_EQ(nd_gfx_buffer_octets(ND_RENDER_FULL, 128, 64, ND_FMT_MONO, 0), 1024);
    /* One 8-row band of a 128-wide mono panel: what fits on an ATtiny. */
    ND_ASSERT_EQ(nd_gfx_buffer_octets(ND_RENDER_PAGE, 128, 64, ND_FMT_MONO, 8), 128);
}

ND_TEST(rows_are_octet_aligned)
{
    /* 132 mono pixels need 16.5 octets; a fractional stride would make every
       row calculation an off-by-one risk for no useful saving. */
    ND_ASSERT_EQ(nd_gfx_buffer_octets(ND_RENDER_FULL, 132, 8, ND_FMT_MONO, 0), 17 * 8);
}

ND_TEST(init_refuses_a_buffer_that_is_too_small)
{
    nd_u8 tiny[4];
    setup_full();
    ND_ASSERT_EQ(nd_gfx_init(&gfx, &panel, ND_RENDER_FULL, tiny, sizeof tiny, 0),
                 ND_ERR_NOMEM);
}

/* =====================================================================
 * Primitives
 * ===================================================================== */

ND_TEST(pixel_lands_where_asked)
{
    setup_full();
    nd_gfx_pixel(&gfx, 3, 2, ND_RED);
    ND_ASSERT_EQ(px(3, 2), RED565);
    ND_ASSERT_EQ(px(2, 2), BLACK565);
    ND_ASSERT_EQ(px(3, 1), BLACK565);
}

ND_TEST(fill_rect_covers_exactly_its_bounds)
{
    setup_full();
    nd_gfx_fill_rect(&gfx, 4, 4, 3, 2, ND_RED);
    ND_ASSERT_EQ(px(4, 4), RED565);
    ND_ASSERT_EQ(px(6, 5), RED565);
    ND_ASSERT_EQ(px(7, 4), BLACK565);   /* one past the right edge */
    ND_ASSERT_EQ(px(4, 6), BLACK565);   /* one past the bottom     */
    ND_ASSERT_EQ(px(3, 4), BLACK565);
}

ND_TEST(rect_outline_is_hollow)
{
    setup_full();
    nd_gfx_rect(&gfx, 2, 2, 5, 5, ND_RED);
    ND_ASSERT_EQ(px(2, 2), RED565);     /* corner  */
    ND_ASSERT_EQ(px(6, 6), RED565);     /* corner  */
    ND_ASSERT_EQ(px(4, 2), RED565);     /* top     */
    ND_ASSERT_EQ(px(4, 4), BLACK565);   /* middle  */
}

ND_TEST(horizontal_and_vertical_lines_are_inclusive)
{
    setup_full();
    nd_gfx_line(&gfx, 1, 1, 4, 1, ND_RED);
    ND_ASSERT_EQ(px(1, 1), RED565);
    ND_ASSERT_EQ(px(4, 1), RED565);     /* endpoint included */
    ND_ASSERT_EQ(px(5, 1), BLACK565);

    nd_gfx_line(&gfx, 8, 2, 8, 5, ND_RED);
    ND_ASSERT_EQ(px(8, 2), RED565);
    ND_ASSERT_EQ(px(8, 5), RED565);
    ND_ASSERT_EQ(px(8, 6), BLACK565);
}

ND_TEST(extreme_diagonal_is_clipped_in_both_directions)
{
    int reverse;
    nd_coord x, y;

    for (reverse = 0; reverse < 2; ++reverse) {
        nd_coord a = (nd_coord)(reverse ? 32767 : -32768L);
        nd_coord b = (nd_coord)(reverse ? -32768L : 32767);
        setup_full();
        nd_gfx_set_clip(&gfx, 4, 4, 8, 8);
        nd_gfx_line(&gfx, a, a, b, b, ND_RED);
        for (y = 0; y < H; ++y)
            for (x = 0; x < W; ++x)
                ND_ASSERT_EQ(px(x, y), x == y && x >= 4 && x <= 11 ? RED565 : BLACK565);
    }
}

ND_TEST(diagonal_line_hits_both_endpoints)
{
    setup_full();
    nd_gfx_line(&gfx, 0, 0, 5, 5, ND_RED);
    ND_ASSERT_EQ(px(0, 0), RED565);
    ND_ASSERT_EQ(px(3, 3), RED565);
    ND_ASSERT_EQ(px(5, 5), RED565);
}

ND_TEST(circle_is_symmetric)
{
    setup_full();
    nd_gfx_circle(&gfx, 8, 8, 4, ND_RED);
    ND_ASSERT_EQ(px(12, 8), RED565);    /* right */
    ND_ASSERT_EQ(px(4, 8),  RED565);    /* left  */
    ND_ASSERT_EQ(px(8, 12), RED565);    /* down  */
    ND_ASSERT_EQ(px(8, 4),  RED565);    /* up    */
    ND_ASSERT_EQ(px(8, 8),  BLACK565);  /* hollow */
}

ND_TEST(filled_circle_is_solid)
{
    setup_full();
    nd_gfx_fill_circle(&gfx, 8, 8, 4, ND_RED);
    ND_ASSERT_EQ(px(8, 8), RED565);
    ND_ASSERT_EQ(px(6, 8), RED565);
    ND_ASSERT_EQ(px(8, 3), BLACK565);   /* outside */
}

ND_TEST(round_rect_radius_is_clamped)
{
    /* A radius past half the shorter side would make the arcs cross and draw
       the shape inside out. */
    setup_full();
    nd_gfx_round_rect(&gfx, 0, 0, 8, 6, 99, ND_RED);
    ND_ASSERT_EQ(px(0, 0), BLACK565);   /* corner rounded away */
    ND_ASSERT_EQ(px(4, 0), RED565);     /* top edge present    */
}

ND_TEST(filled_triangle_covers_its_interior)
{
    setup_full();
    nd_gfx_fill_triangle(&gfx, 2, 2, 10, 2, 6, 10, ND_RED);
    ND_ASSERT_EQ(px(6, 3), RED565);     /* inside near the top */
    ND_ASSERT_EQ(px(6, 9), RED565);     /* inside near the apex */
    ND_ASSERT_EQ(px(2, 9), BLACK565);   /* outside              */
}

/* =====================================================================
 * Clipping - the reason coordinates are signed
 * ===================================================================== */

ND_TEST(drawing_off_the_left_edge_does_not_wrap)
{
    /*
     * With unsigned coordinates x = -3 becomes 65533 and the rectangle either
     * vanishes or writes far outside the buffer. This is precisely why
     * nd_coord is signed.
     */
    setup_full();
    nd_gfx_fill_rect(&gfx, -3, 0, 6, 2, ND_RED);
    ND_ASSERT_EQ(px(0, 0), RED565);
    ND_ASSERT_EQ(px(2, 0), RED565);
    ND_ASSERT_EQ(px(3, 0), BLACK565);   /* clipped at x = -3 + 6 */
}

ND_TEST(drawing_past_the_right_edge_is_clipped)
{
    setup_full();
    nd_gfx_fill_rect(&gfx, (nd_coord)(W - 2), 0, 10, 1, ND_RED);
    ND_ASSERT_EQ(px(W - 1, 0), RED565);
    /* No corruption of the next row, which is what an unclipped write does. */
    ND_ASSERT_EQ(px(0, 1), BLACK565);
}

ND_TEST(fully_offscreen_shapes_draw_nothing)
{
    setup_full();
    nd_gfx_fill_rect(&gfx, -50, -50, 10, 10, ND_RED);
    nd_gfx_fill_rect(&gfx, 200, 200, 10, 10, ND_RED);
    ND_ASSERT_EQ(px(0, 0), BLACK565);
    ND_ASSERT_EQ(px(W - 1, H - 1), BLACK565);
}

ND_TEST(clip_window_confines_drawing)
{
    setup_full();
    nd_gfx_set_clip(&gfx, 4, 4, 4, 4);
    nd_gfx_fill_screen(&gfx, ND_RED);
    ND_ASSERT_EQ(px(4, 4), RED565);
    ND_ASSERT_EQ(px(7, 7), RED565);
    ND_ASSERT_EQ(px(3, 4), BLACK565);
    ND_ASSERT_EQ(px(8, 4), BLACK565);
}

ND_TEST(clip_cannot_escape_the_surface)
{
    setup_full();
    nd_gfx_set_clip(&gfx, -10, -10, 1000, 1000);
    ND_ASSERT_EQ(gfx.clip.x, 0);
    ND_ASSERT_EQ(gfx.clip.y, 0);
    ND_ASSERT_EQ(gfx.clip.w, W);
    ND_ASSERT_EQ(gfx.clip.h, H);
}

/* =====================================================================
 * Dirty tracking
 * ===================================================================== */

ND_TEST(dirty_region_is_the_union_of_what_changed)
{
    setup_full();
    ND_ASSERT_EQ(gfx.dirty_valid, ND_FALSE);
    nd_gfx_pixel(&gfx, 2, 3, ND_RED);
    nd_gfx_pixel(&gfx, 10, 5, ND_RED);
    ND_ASSERT_EQ(gfx.dirty_valid, ND_TRUE);
    ND_ASSERT_EQ(gfx.dirty.x, 2);
    ND_ASSERT_EQ(gfx.dirty.y, 3);
    ND_ASSERT_EQ(gfx.dirty.w, 9);      /* 2..10 inclusive */
    ND_ASSERT_EQ(gfx.dirty.h, 3);      /* 3..5  inclusive */
}

/* =====================================================================
 * DIRECT mode
 * ===================================================================== */

ND_TEST(direct_fill_rect_uses_one_window_not_one_per_pixel)
{
    /*
     * The whole reason DIRECT mode is usable: a per-pixel path would repeat
     * the CASET/RASET/RAMWR handshake once per pixel, which for a full screen
     * on a 320x240 panel is 76800 round trips.
     */
    memset(&panel, 0, sizeof panel);
    panel.vt = &FAKE_VT;
    panel.cfg.width = W; panel.cfg.height = H;
    panel.cfg.mem_width = W; panel.cfg.mem_height = H;
    panel.cfg.pixfmt = ND_FMT_RGB565;
    nd_panel_apply_size(&panel);
    window_calls = 0;
    ND_ASSERT_EQ(nd_gfx_init(&gfx, &panel, ND_RENDER_DIRECT, 0, 0, 0), ND_OK);

    nd_gfx_fill_rect(&gfx, 0, 0, 10, 10, ND_RED);
    ND_ASSERT_EQ(window_calls, 1);
    ND_ASSERT_EQ(last_fill_count, 100);
    ND_ASSERT_EQ(last_ww, 10);
    ND_ASSERT_EQ(last_wh, 10);
}

ND_TEST(direct_mode_clips_before_touching_the_panel)
{
    memset(&panel, 0, sizeof panel);
    panel.vt = &FAKE_VT;
    panel.cfg.width = W; panel.cfg.height = H;
    panel.cfg.mem_width = W; panel.cfg.mem_height = H;
    panel.cfg.pixfmt = ND_FMT_RGB565;
    nd_panel_apply_size(&panel);
    window_calls = 0;
    nd_gfx_init(&gfx, &panel, ND_RENDER_DIRECT, 0, 0, 0);

    nd_gfx_fill_rect(&gfx, -100, -100, 10, 10, ND_RED);
    ND_ASSERT_EQ(window_calls, 0);      /* never reached the panel */
}

/* =====================================================================
 * PAGE mode
 * ===================================================================== */

ND_TEST(page_mode_walks_every_band_once)
{
    static nd_u8 pbuf[W * 4 * 2];       /* 4-row band, RGB565 */
    nd_u16 bands = 0;

    memset(&panel, 0, sizeof panel);
    panel.vt = &FAKE_VT;
    panel.cfg.width = W; panel.cfg.height = H;
    panel.cfg.mem_width = W; panel.cfg.mem_height = H;
    panel.cfg.pixfmt = ND_FMT_RGB565;
    nd_panel_apply_size(&panel);

    ND_ASSERT_EQ(nd_gfx_init(&gfx, &panel, ND_RENDER_PAGE,
                             pbuf, sizeof pbuf, 4), ND_OK);

    nd_gfx_first_page(&gfx);
    do { bands++; } while (nd_gfx_next_page(&gfx));

    ND_ASSERT_EQ(bands, H / 4);         /* 16 rows in 4-row bands */
    ND_ASSERT_EQ(gfx.page_y, 0);        /* rewound for the next frame */
}

ND_TEST(page_mode_ignores_pixels_outside_the_current_band)
{
    static nd_u8 pbuf[W * 4 * 2];

    memset(&panel, 0, sizeof panel);
    panel.vt = &FAKE_VT;
    panel.cfg.width = W; panel.cfg.height = H;
    panel.cfg.mem_width = W; panel.cfg.mem_height = H;
    panel.cfg.pixfmt = ND_FMT_RGB565;
    nd_panel_apply_size(&panel);
    memset(pbuf, 0, sizeof pbuf);
    nd_gfx_init(&gfx, &panel, ND_RENDER_PAGE, pbuf, sizeof pbuf, 4);

    nd_gfx_first_page(&gfx);
    /* Band 0 covers rows 0..3. Row 9 belongs to a later band and must not be
       written into this band's buffer at some wrapped-around offset. */
    nd_gfx_pixel(&gfx, 0, 9, ND_RED);
    ND_ASSERT_EQ(pbuf[0], 0);
    ND_ASSERT_EQ(pbuf[1], 0);

    nd_gfx_pixel(&gfx, 0, 1, ND_RED);
    /* Row 1 of the band, first pixel: offset W*2. */
    ND_ASSERT_EQ(ND_OCTET_GET(pbuf, W * 2), 0xF8);
}

/* =====================================================================
 * Rotation
 * ===================================================================== */

ND_TEST(rotation_swaps_logical_dimensions)
{
    setup_full();
    ND_ASSERT_EQ(gfx.width, W);
    ND_ASSERT_EQ(gfx.height, H);
    nd_gfx_set_rotation(&gfx, ND_ROT_90);
    ND_ASSERT_EQ(gfx.width, H);
    ND_ASSERT_EQ(gfx.height, W);
    nd_gfx_set_rotation(&gfx, ND_ROT_180);
    ND_ASSERT_EQ(gfx.width, W);
    ND_ASSERT_EQ(gfx.height, H);
}

/* =====================================================================
 * Bitmaps
 * ===================================================================== */

ND_TEST(bitmap_reads_msb_first)
{
    /* 0x80 must light the LEFTMOST pixel. LSB-first would mirror each group
       of eight, which reads as scrambled text rather than an obvious bug. */
    static ND_ROM nd_u8 glyph[2] = { 0x80, 0x01 };
    setup_full();
    nd_gfx_bitmap(&gfx, 0, 0, glyph, 8, 2, ND_RED, ND_BLACK, ND_FALSE);
    ND_ASSERT_EQ(px(0, 0), RED565);
    ND_ASSERT_EQ(px(1, 0), BLACK565);
    ND_ASSERT_EQ(px(7, 1), RED565);
    ND_ASSERT_EQ(px(0, 1), BLACK565);
}

static const nd_test_case CASES[] = {
    ND_CASE(buffer_sizing_matches_format),
    ND_CASE(rows_are_octet_aligned),
    ND_CASE(init_refuses_a_buffer_that_is_too_small),
    ND_CASE(pixel_lands_where_asked),
    ND_CASE(fill_rect_covers_exactly_its_bounds),
    ND_CASE(rect_outline_is_hollow),
    ND_CASE(horizontal_and_vertical_lines_are_inclusive),
    ND_CASE(diagonal_line_hits_both_endpoints),
    ND_CASE(extreme_diagonal_is_clipped_in_both_directions),
    ND_CASE(circle_is_symmetric),
    ND_CASE(filled_circle_is_solid),
    ND_CASE(round_rect_radius_is_clamped),
    ND_CASE(filled_triangle_covers_its_interior),
    ND_CASE(drawing_off_the_left_edge_does_not_wrap),
    ND_CASE(drawing_past_the_right_edge_is_clipped),
    ND_CASE(fully_offscreen_shapes_draw_nothing),
    ND_CASE(clip_window_confines_drawing),
    ND_CASE(clip_cannot_escape_the_surface),
    ND_CASE(dirty_region_is_the_union_of_what_changed),
    ND_CASE(direct_fill_rect_uses_one_window_not_one_per_pixel),
    ND_CASE(direct_mode_clips_before_touching_the_panel),
    ND_CASE(page_mode_walks_every_band_once),
    ND_CASE(page_mode_ignores_pixels_outside_the_current_band),
    ND_CASE(rotation_swaps_logical_dimensions),
    ND_CASE(bitmap_reads_msb_first),
};

int main(void)
{
    int fail = nd_test_run("gfx primitives, clipping, render modes",
                           CASES, sizeof CASES / sizeof CASES[0]);
    printf("TOTAL: %d run, %d failed\n", nd_test_total_run, nd_test_total_fail);
    return fail ? 1 : 0;
}
