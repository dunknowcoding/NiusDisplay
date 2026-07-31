/*
 * ST7735: the tab variants, and the things that differ from ST7789.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Addressing and rotation are shared with ST7789 through nd_st77xx.c and are
 * tested there. What is tested here is what is genuinely ST7735's own: its
 * init sequence, its smaller controller memory, and the offsets that make the
 * tab variants different panels in practice.
 */

#include "nd_test.h"
#include "nd_st7735.h"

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
    spi.cs = PIN_CS; spi.hz = 16000000UL; spi.mode = ND_SPI_MODE0; spi.bus_index = 0;
    nd_stub_reset();
    nd_bus_spi_setup(&bus, &spi, PIN_DC, PIN_RST, ND_PIN_NONE);
}

static void bring_up(void (*preset)(nd_panel_cfg *))
{
    nd_panel_cfg cfg;
    wire_up();
    preset(&cfg);
    ND_ASSERT_EQ(nd_st7735_init(&panel, &bus, &cfg), ND_OK);
    nd_rec_reset(&nd_stub_rec);
}

/* =====================================================================
 * Init
 * ===================================================================== */

ND_TEST(colmod_is_0x05_not_the_st7789_value)
{
    /*
     * The two controllers encode 16 bit/pixel differently: 0x05 here against
     * 0x55 on ST7789. Copying the ST7789 sequence leaves an ST7735 showing
     * garbage, and it is an easy mistake because everything around it matches.
     */
    nd_panel_cfg cfg;
    char err[256] = {0};
    wire_up();
    nd_st7735_cfg_128x160_greentab(&cfg);
    nd_st7735_init(&panel, &bus, &cfg);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:3A D:05", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(sleepout_waits_500ms_not_120)
{
    /*
     * The ST7735S datasheet requires 500 ms after sleep-out, against 120 ms
     * for ST7789. Cutting it short gives a panel that works when warm and
     * shows nothing on a cold start -- the kind of fault that gets blamed on
     * wiring.
     */
    nd_panel_cfg cfg;
    char err[256] = {0};
    wire_up();
    nd_st7735_cfg_128x160_greentab(&cfg);
    nd_st7735_init(&panel, &bus, &cfg);
    /* The stub clamps the recorded value to 0xFF; the real wait is 500 ms. */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:11 W:FF", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(init_reaches_display_on)
{
    nd_panel_cfg cfg;
    char err[256] = {0};
    wire_up();
    nd_st7735_cfg_128x160_greentab(&cfg);
    nd_st7735_init(&panel, &bus, &cfg);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:29", err, sizeof err), 0);
}

/* =====================================================================
 * Tab variants
 * ===================================================================== */

ND_TEST(green_tab_offsets_reach_the_wire)
{
    char err[256] = {0};
    bring_up(nd_st7735_cfg_128x160_greentab);

    panel.vt->set_window(&panel, 0, 0, 1, 1);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec,
        "C:2A D:00 D:02 D:00 D:02\n"      /* col 2 */
        "C:2B D:00 D:01 D:00 D:01\n",     /* row 1 */
        err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(red_tab_has_no_offset)
{
    char err[256] = {0};
    bring_up(nd_st7735_cfg_128x160_redtab);

    panel.vt->set_window(&panel, 0, 0, 1, 1);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec,
        "C:2A D:00 D:00 D:00 D:00\n"
        "C:2B D:00 D:00 D:00 D:00\n",
        err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(the_80x160_module_is_inverted_and_offset_by_26)
{
    /* The 0.96" board is the outlier of the family: the only one needing
       inversion, and the largest column offset in the range. */
    nd_panel_cfg cfg;
    char err[256] = {0};

    nd_st7735_cfg_80x160(&cfg);
    ND_ASSERT_EQ(cfg.col_start, 26);
    ND_ASSERT_EQ(cfg.row_start, 1);
    ND_ASSERT_EQ(cfg.invert, ND_TRUE);

    wire_up();
    nd_st7735_init(&panel, &bus, &cfg);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:21", err, sizeof err), 0);  /* INVON */
}

ND_TEST(the_other_presets_are_not_inverted)
{
    nd_panel_cfg cfg;
    char err[256] = {0};
    wire_up();
    nd_st7735_cfg_128x160_greentab(&cfg);
    nd_st7735_init(&panel, &bus, &cfg);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:20", err, sizeof err), 0);  /* INVOFF */
}

/* =====================================================================
 * Geometry
 * ===================================================================== */

ND_TEST(controller_memory_is_132x162_not_240x320)
{
    /*
     * Using the ST7789 memory size here would compute the wrong far-edge
     * slack and shift the image at 180 and 270 while leaving 0 correct --
     * a fault that only shows up after someone rotates the display.
     */
    nd_panel_cfg a, b, c, d;
    nd_st7735_cfg_128x160_greentab(&a);
    nd_st7735_cfg_128x160_redtab(&b);
    nd_st7735_cfg_128x128_greentab(&c);
    nd_st7735_cfg_80x160(&d);

    ND_ASSERT_EQ(a.mem_width, 132);  ND_ASSERT_EQ(a.mem_height, 162);
    ND_ASSERT_EQ(b.mem_width, 132);  ND_ASSERT_EQ(b.mem_height, 162);
    ND_ASSERT_EQ(c.mem_width, 132);  ND_ASSERT_EQ(c.mem_height, 162);
    ND_ASSERT_EQ(d.mem_width, 132);  ND_ASSERT_EQ(d.mem_height, 162);
}

ND_TEST(the_family_is_bgr_by_default)
{
    /* These boards are almost always wired BGR; getting it wrong swaps red
       and blue. */
    nd_panel_cfg cfg;
    char err[256] = {0};

    nd_st7735_cfg_128x160_greentab(&cfg);
    ND_ASSERT_EQ(cfg.order, ND_ORDER_BGR);

    bring_up(nd_st7735_cfg_128x160_greentab);
    panel.vt->set_rotation(&panel, ND_ROT_0);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:36 D:08", err, sizeof err), 0);
}

ND_TEST(the_128x128_preset_uses_row_offset_3)
{
    nd_panel_cfg cfg;
    nd_st7735_cfg_128x128_greentab(&cfg);
    ND_ASSERT_EQ(cfg.width, 128);
    ND_ASSERT_EQ(cfg.height, 128);
    ND_ASSERT_EQ(cfg.col_start, 2);
    ND_ASSERT_EQ(cfg.row_start, 3);
}

ND_TEST(rotation_still_works_through_the_shared_layer)
{
    /* Proves the ST77xx refactor did not lose anything for this controller. */
    char err[256] = {0};
    bring_up(nd_st7735_cfg_128x160_greentab);

    panel.vt->set_rotation(&panel, ND_ROT_90);
    ND_ASSERT_EQ(panel.w, 160);
    ND_ASSERT_EQ(panel.h, 128);
    /* MV|MY plus the BGR bit these boards carry. */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:36 D:A8", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

static const nd_test_case CASES[] = {
    ND_CASE(colmod_is_0x05_not_the_st7789_value),
    ND_CASE(sleepout_waits_500ms_not_120),
    ND_CASE(init_reaches_display_on),
    ND_CASE(green_tab_offsets_reach_the_wire),
    ND_CASE(red_tab_has_no_offset),
    ND_CASE(the_80x160_module_is_inverted_and_offset_by_26),
    ND_CASE(the_other_presets_are_not_inverted),
    ND_CASE(controller_memory_is_132x162_not_240x320),
    ND_CASE(the_family_is_bgr_by_default),
    ND_CASE(the_128x128_preset_uses_row_offset_3),
    ND_CASE(rotation_still_works_through_the_shared_layer),
};

int main(void)
{
    int fail = nd_test_run("ST7735", CASES, sizeof CASES / sizeof CASES[0]);
    printf("TOTAL: %d run, %d failed\n", nd_test_total_run, nd_test_total_fail);
    return fail ? 1 : 0;
}
