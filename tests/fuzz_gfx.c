/*
 * Fuzz the drawing surface with coordinates no sketch should ever pass.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Clipping is the part of a graphics layer that gets exercised least and
 * matters most. Normal drawing stays inside the surface by construction, so
 * every clip path is dead code until the day a sketch computes a coordinate
 * from a sensor reading and gets it wrong -- and on these parts the framebuffer
 * is often the largest object in RAM, so a write one row past it lands in
 * something that matters.
 *
 * Every case here is a coordinate a real sketch can produce by accident:
 *
 *   NEGATIVE, from unsigned-to-signed confusion or a subtraction that
 *   underflowed.
 *   ENORMOUS, from a scaled sensor value or a cast that went wrong.
 *   INT16 EXTREMES, because nd_coord is 16-bit on the small targets and
 *   x + w overflows silently there.
 *   ZERO AND NEGATIVE SIZES, which every geometry routine has to reject
 *   rather than loop backwards over.
 *
 * Run under ASan this proves the clipping, not merely exercises it: a write
 * outside the buffer is a finding rather than something that happens to land
 * on a harmless neighbour.
 */

#include "nd_test.h"
#include "nd_gfx.h"
#include "nd_text.h"
#include "nd_ssd1306.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern nd_recorder nd_stub_rec;
void nd_stub_reset(void);

#define W 128
#define H 64

static nd_bus   bus;
static nd_panel panel;
static nd_gfx   gfx;
static nd_text_state txt;

/*
 * GUARD BANDS either side of the framebuffer, checked after every case.
 *
 * ASan catches a write past a heap allocation, but nd_gfx is handed a buffer
 * the caller owns -- so an overrun into the caller's own adjacent data is
 * invisible to it. These bytes make that visible, which is exactly the failure
 * a sketch would suffer: the framebuffer is usually the biggest thing in RAM
 * and whatever follows it is something the sketch cares about.
 */
#define GUARD 64
static unsigned char arena[GUARD + (W * H / 8) + GUARD];
static unsigned char *fb = arena + GUARD;

static unsigned long rng_state = 1;

static unsigned rnd(void)
{
    unsigned long x = rng_state;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    rng_state = x;
    return (unsigned)(x & 0xFFFFFFFFu);
}

/* A coordinate from the set that actually breaks things. */
static nd_coord wild(void)
{
    switch (rnd() % 12) {
    case 0:  return 0;
    case 1:  return -1;
    case 2:  return 1;
    case 3:  return (nd_coord)W;
    case 4:  return (nd_coord)(W - 1);
    case 5:  return (nd_coord)H;
    case 6:  return (nd_coord)(H - 1);
    case 7:  return (nd_coord)32767;
    case 8:  return (nd_coord)-32768;
    case 9:  return (nd_coord)(rnd() % 65536u);
    case 10: return (nd_coord)-(int)(rnd() % 1000u);
    default: return (nd_coord)(rnd() % 1000u);
    }
}

static void guards_intact(const char *what)
{
    int i;
    for (i = 0; i < GUARD; i++) {
        if (arena[i] != 0xA5) {
            ND_FAIL("%s: wrote %d bytes BEFORE the framebuffer", what, GUARD - i);
            return;
        }
        if (arena[GUARD + (W * H / 8) + i] != 0xA5) {
            ND_FAIL("%s: wrote %d bytes PAST the framebuffer", what, i + 1);
            return;
        }
    }
}

static void fresh(void)
{
    nd_panel_cfg cfg;
    nd_spi_cfg spi;

    memset(arena, 0xA5, sizeof arena);
    memset(fb, 0, W * H / 8);

    spi.sck = 10; spi.mosi = 11; spi.miso = ND_PIN_NONE;
    spi.cs = 3; spi.hz = 8000000UL; spi.mode = ND_SPI_MODE0; spi.bus_index = 0;
    nd_stub_reset();
    nd_bus_spi_setup(&bus, &spi, 1, 2, ND_PIN_NONE);
    nd_ssd1306_cfg_128x64(&cfg);
    nd_ssd1306_init(&panel, &bus, &cfg);
    nd_gfx_init(&gfx, &panel, ND_RENDER_FULL, fb, W * H / 8, 0);
    nd_text_init(&txt, &nd_font5x7);
}

ND_TEST(pixels_at_wild_coordinates_stay_inside_the_buffer)
{
    int i;
    fresh();
    for (i = 0; i < 40000; i++)
        nd_gfx_pixel(&gfx, wild(), wild(), (rnd() & 1) ? ND_WHITE : ND_BLACK);
    guards_intact("pixel");
}

ND_TEST(rects_at_wild_coordinates_stay_inside_the_buffer)
{
    int i;
    fresh();
    for (i = 0; i < 6000; i++) {
        nd_coord x = wild(), y = wild(), w = wild(), h = wild();
        nd_gfx_fill_rect(&gfx, x, y, w, h, ND_WHITE);
        nd_gfx_rect(&gfx, x, y, w, h, ND_BLACK);
    }
    guards_intact("rect");
}

ND_TEST(lines_and_circles_at_wild_coordinates_stay_inside)
{
    int i;
    fresh();
    for (i = 0; i < 6000; i++) {
        nd_gfx_line(&gfx, wild(), wild(), wild(), wild(), ND_WHITE);
        nd_gfx_circle(&gfx, wild(), wild(), wild(), ND_WHITE);
        nd_gfx_fill_circle(&gfx, wild(), wild(), wild(), ND_BLACK);
    }
    guards_intact("line/circle");
}

ND_TEST(a_clip_window_is_never_wider_than_the_surface)
{
    /*
     * A clip rectangle reaching outside the surface would let later drawing
     * escape the buffer -- the clip is the last line of defence, so it has to
     * be intersected with the surface rather than trusted.
     */
    int i;
    fresh();
    for (i = 0; i < 4000; i++) {
        nd_gfx_set_clip(&gfx, wild(), wild(), wild(), wild());
        nd_gfx_fill_rect(&gfx, -30000, -30000, 32767, 32767, ND_WHITE);
    }
    nd_gfx_clear_clip(&gfx);
    guards_intact("clip");
}

ND_TEST(text_at_wild_cursor_positions_stays_inside)
{
    int i;
    fresh();
    for (i = 0; i < 4000; i++) {
        nd_text_set_cursor(&txt, wild(), wild());
        nd_text_set_size(&txt, (nd_u8)(1 + rnd() % 8), (nd_u8)(1 + rnd() % 8));
        nd_text_print(&gfx, &txt, "NiusDisplay 0123456789");
    }
    guards_intact("text");
}

ND_TEST(degenerate_sizes_draw_nothing_rather_than_looping_backwards)
{
    /* Zero and negative extents must be rejected. Looping from x to x+w with
       a negative w runs backwards through memory. */
    int i, dirty;

    fresh();
    nd_gfx_fill_rect(&gfx, 10, 10, 0, 10, ND_WHITE);
    nd_gfx_fill_rect(&gfx, 10, 10, 10, 0, ND_WHITE);
    nd_gfx_fill_rect(&gfx, 10, 10, -50, -50, ND_WHITE);
    nd_gfx_rect(&gfx, 10, 10, -1, -1, ND_WHITE);
    nd_gfx_circle(&gfx, 64, 32, -5, ND_WHITE);
    nd_gfx_fill_circle(&gfx, 64, 32, -1, ND_WHITE);
    guards_intact("degenerate");

    /* And the surface must be untouched by any of them. */
    dirty = 0;
    for (i = 0; i < W * H / 8; i++) if (fb[i]) dirty = 1;
    ND_ASSERT_EQ(dirty, 0);
}

ND_TEST(a_zero_radius_circle_is_one_pixel_not_nothing)
{
    /*
     * Radius 0 is NOT degenerate, and the distinction is worth pinning. A
     * circle of radius zero is a point, and a plotting loop that skipped it
     * would drop the centre of every shrinking animation at its last frame.
     * Radius -1 is the degenerate case and draws nothing.
     *
     * This test exists because the fuzzer's first version asserted that both
     * drew nothing, and the code was right.
     */
    int i, lit = 0;

    fresh();
    nd_gfx_fill_circle(&gfx, 64, 32, 0, ND_WHITE);
    for (i = 0; i < W * H / 8; i++)
        for (; fb[i]; fb[i] &= (nd_u8)(fb[i] - 1)) lit++;
    ND_ASSERT_EQ(lit, 1);

    fresh();
    nd_gfx_circle(&gfx, 64, 32, 0, ND_WHITE);
    lit = 0;
    for (i = 0; i < W * H / 8; i++)
        for (; fb[i]; fb[i] &= (nd_u8)(fb[i] - 1)) lit++;
    ND_ASSERT_EQ(lit, 1);
}

ND_TEST(every_rotation_keeps_drawing_inside_the_buffer)
{
    int r, i;
    for (r = 0; r < 4; r++) {
        fresh();
        nd_gfx_set_rotation(&gfx, (nd_u8)r);
        for (i = 0; i < 4000; i++) {
            nd_gfx_pixel(&gfx, wild(), wild(), ND_WHITE);
            nd_gfx_fill_rect(&gfx, wild(), wild(), wild(), wild(), ND_WHITE);
        }
        guards_intact("rotation");
    }
}

static const nd_test_case CASES[] = {
    ND_CASE(pixels_at_wild_coordinates_stay_inside_the_buffer),
    ND_CASE(rects_at_wild_coordinates_stay_inside_the_buffer),
    ND_CASE(lines_and_circles_at_wild_coordinates_stay_inside),
    ND_CASE(a_clip_window_is_never_wider_than_the_surface),
    ND_CASE(text_at_wild_cursor_positions_stays_inside),
    ND_CASE(degenerate_sizes_draw_nothing_rather_than_looping_backwards),
    ND_CASE(a_zero_radius_circle_is_one_pixel_not_nothing),
    ND_CASE(every_rotation_keeps_drawing_inside_the_buffer),
};

int main(void)
{
    int fail = nd_test_run("gfx fuzz", CASES, sizeof CASES / sizeof CASES[0]);
    printf("TOTAL: %d run, %d failed\n", nd_test_total_run, nd_test_total_fail);
    return fail ? 1 : 0;
}
