/*
 * ILI9341 and GC9A01: what is specific to each, and that both work through
 * the shared ST77xx addressing layer.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 */

#include "nd_test.h"
#include "nd_ili9341.h"
#include "nd_gc9a01.h"

#include <stdio.h>

extern nd_recorder nd_stub_rec;
void nd_stub_reset(void);

#define PIN_DC   1
#define PIN_RST  2
#define PIN_CS   3

static nd_bus   bus;
static nd_panel panel;

static void wire_up(void)
{
    nd_spi_cfg spi;
    spi.sck = 10; spi.mosi = 11; spi.miso = ND_PIN_NONE;
    spi.cs = PIN_CS; spi.hz = 40000000UL; spi.mode = ND_SPI_MODE0; spi.bus_index = 0;
    nd_stub_reset();
    nd_bus_spi_setup(&bus, &spi, PIN_DC, PIN_RST, ND_PIN_NONE);
}

/* =====================================================================
 * ILI9341
 * ===================================================================== */

ND_TEST(ili9341_colmod_is_0x55)
{
    /*
     * Same value as ST7789, different from ST7735's 0x05. Controller family
     * is no guide to this: it has to come from each datasheet, which is why
     * all three are pinned separately.
     */
    nd_panel_cfg cfg;
    char err[256] = {0};
    wire_up();
    nd_ili9341_cfg_240x320(&cfg);
    ND_ASSERT_EQ(nd_ili9341_init(&panel, &bus, &cfg), ND_OK);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:3A D:55", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(ili9341_sends_the_undocumented_power_block)
{
    /*
     * These registers are published only in ILITEK application notes, and
     * panels are unreliable at power-on without them. Pinned so they cannot be
     * dropped as "unknown hex" during a later tidy-up.
     */
    nd_panel_cfg cfg;
    char err[256] = {0};
    wire_up();
    nd_ili9341_cfg_240x320(&cfg);
    nd_ili9341_init(&panel, &bus, &cfg);

    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec,
        "# power-on sequence control (soft-start timing)\n"
        "C:ED D:64 D:03 D:12 D:81\n", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);

    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec,
        "# pump ratio control\n"
        "C:F7 D:20\n", err, sizeof err), 0);
}

ND_TEST(ili9341_has_no_window_offsets)
{
    /* Memory matches the glass, so drawing at 0,0 addresses 0,0 -- the one
       thing this controller makes easy. */
    nd_panel_cfg cfg;
    char err[256] = {0};
    wire_up();
    nd_ili9341_cfg_240x320(&cfg);
    nd_ili9341_init(&panel, &bus, &cfg);
    nd_rec_reset(&nd_stub_rec);

    panel.vt->set_window(&panel, 0, 0, 1, 1);
    ND_ASSERT_EQ(nd_rec_match(&nd_stub_rec,
        "C:2A D:00 D:00 D:00 D:00 "
        "C:2B D:00 D:00 D:00 D:00 "
        "C:2C", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(ili9341_is_bgr)
{
    /* Near-universal on these boards; driving one as RGB swaps red and blue. */
    nd_panel_cfg cfg;
    char err[256] = {0};
    nd_ili9341_cfg_240x320(&cfg);
    ND_ASSERT_EQ(cfg.order, ND_ORDER_BGR);

    wire_up();
    nd_ili9341_init(&panel, &bus, &cfg);
    nd_rec_reset(&nd_stub_rec);
    panel.vt->set_rotation(&panel, ND_ROT_0);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:36 D:08", err, sizeof err), 0);
}

ND_TEST(ili9341_rotation_works_through_the_shared_layer)
{
    nd_panel_cfg cfg;
    wire_up();
    nd_ili9341_cfg_240x320(&cfg);
    nd_ili9341_init(&panel, &bus, &cfg);

    ND_ASSERT_EQ(panel.w, 240);
    ND_ASSERT_EQ(panel.h, 320);
    panel.vt->set_rotation(&panel, ND_ROT_90);
    ND_ASSERT_EQ(panel.w, 320);
    ND_ASSERT_EQ(panel.h, 240);
}

/* =====================================================================
 * GC9A01
 * ===================================================================== */

ND_TEST(gc9a01_unlocks_inner_registers_first)
{
    /*
     * 0xFE then 0xEF. Without the unlock the controller accepts every
     * subsequent command and applies none of them, giving a panel that looks
     * dead with no error anywhere -- the most common way to get this part
     * wrong.
     */
    nd_panel_cfg cfg;
    char err[256] = {0};
    wire_up();
    nd_gc9a01_cfg_240x240(&cfg);
    ND_ASSERT_EQ(nd_gc9a01_init(&panel, &bus, &cfg), ND_OK);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:FE C:EF", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(gc9a01_colmod_is_0x05)
{
    nd_panel_cfg cfg;
    char err[256] = {0};
    wire_up();
    nd_gc9a01_cfg_240x240(&cfg);
    nd_gc9a01_init(&panel, &bus, &cfg);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:3A D:05", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(gc9a01_is_square_in_memory)
{
    /* The glass is round; the framebuffer is not. Corner pixels are real
       addresses that simply are not behind glass. */
    nd_panel_cfg cfg;
    nd_gc9a01_cfg_240x240(&cfg);
    ND_ASSERT_EQ(cfg.width, 240);
    ND_ASSERT_EQ(cfg.height, 240);
    ND_ASSERT_EQ(cfg.mem_width, 240);
    ND_ASSERT_EQ(cfg.mem_height, 240);
    ND_ASSERT_EQ(cfg.col_start, 0);
    ND_ASSERT_EQ(cfg.row_start, 0);
    ND_ASSERT_EQ(cfg.invert, ND_TRUE);
}

ND_TEST(gc9a01_visibility_test_matches_the_glass)
{
    /* Centre and the four cardinal edges are visible; corners are not. */
    ND_ASSERT_TRUE(nd_gc9a01_visible(120, 120));
    ND_ASSERT_TRUE(nd_gc9a01_visible(120, 0));
    ND_ASSERT_TRUE(nd_gc9a01_visible(0, 120));
    ND_ASSERT_TRUE(nd_gc9a01_visible(239, 120));
    ND_ASSERT_TRUE(nd_gc9a01_visible(120, 239));

    ND_ASSERT_FALSE(nd_gc9a01_visible(0, 0));
    ND_ASSERT_FALSE(nd_gc9a01_visible(239, 0));
    ND_ASSERT_FALSE(nd_gc9a01_visible(0, 239));
    ND_ASSERT_FALSE(nd_gc9a01_visible(239, 239));

    /* 30,30 is outside the circle: (90^2 + 90^2) = 16200 > 14400. This is the
       case that catches text placed at a "comfortable" margin. */
    ND_ASSERT_FALSE(nd_gc9a01_visible(30, 30));
    /* 40,40 is inside: (80^2 + 80^2) = 12800 <= 14400. */
    ND_ASSERT_TRUE(nd_gc9a01_visible(40, 40));
}

ND_TEST(gc9a01_addressing_uses_the_shared_layer)
{
    nd_panel_cfg cfg;
    char err[256] = {0};
    wire_up();
    nd_gc9a01_cfg_240x240(&cfg);
    nd_gc9a01_init(&panel, &bus, &cfg);
    nd_rec_reset(&nd_stub_rec);

    panel.vt->set_window(&panel, 10, 20, 5, 5);
    ND_ASSERT_EQ(nd_rec_match(&nd_stub_rec,
        "C:2A D:00 D:0A D:00 D:0E "     /* 10..14 inclusive */
        "C:2B D:00 D:14 D:00 D:18 "     /* 20..24 inclusive */
        "C:2C", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

static const nd_test_case CASES[] = {
    ND_CASE(ili9341_colmod_is_0x55),
    ND_CASE(ili9341_sends_the_undocumented_power_block),
    ND_CASE(ili9341_has_no_window_offsets),
    ND_CASE(ili9341_is_bgr),
    ND_CASE(ili9341_rotation_works_through_the_shared_layer),
    ND_CASE(gc9a01_unlocks_inner_registers_first),
    ND_CASE(gc9a01_colmod_is_0x05),
    ND_CASE(gc9a01_is_square_in_memory),
    ND_CASE(gc9a01_visibility_test_matches_the_glass),
    ND_CASE(gc9a01_addressing_uses_the_shared_layer),
};

int main(void)
{
    int fail = nd_test_run("ILI9341 + GC9A01", CASES, sizeof CASES / sizeof CASES[0]);
    printf("TOTAL: %d run, %d failed\n", nd_test_total_run, nd_test_total_fail);
    return fail ? 1 : 0;
}
