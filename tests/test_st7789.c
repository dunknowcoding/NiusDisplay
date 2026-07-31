/*
 * ST7789 driver: byte stream, window addressing, rotation and variants.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * These compare what the driver puts on the wire against the ST7789V
 * datasheet. Driver and expectation are two independent readings of the same
 * document, so a disagreement means one of them is wrong -- which is the only
 * verification available with no panel attached.
 */

#include "nd_test.h"
#include "nd_st7789.h"

#include <stdio.h>
#include <string.h>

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

/* Bring a module up, then clear the trace so a test sees only its own traffic. */
static void bring_up(void (*preset)(nd_panel_cfg *))
{
    nd_panel_cfg cfg;
    wire_up();
    preset(&cfg);
    ND_ASSERT_EQ(nd_st7789_init(&panel, &bus, &cfg), ND_OK);
    nd_rec_reset(&nd_stub_rec);
}

/* =====================================================================
 * Init
 * ===================================================================== */

ND_TEST(init_opens_with_reset_sleepout_and_pixel_format)
{
    nd_panel_cfg cfg;
    char err[512] = {0};

    wire_up();
    nd_st7789_cfg_240x240(&cfg);
    ND_ASSERT_EQ(nd_st7789_init(&panel, &bus, &cfg), ND_OK);

    /*
     * Only the opening is pinned. Locking the whole gamma table would make
     * every future tuning change a test failure without catching more bugs;
     * the opening is where the errors that stop a panel working actually live.
     */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec,
        "# hardware reset, then SWRESET and its 150 ms wait\n"
        "R:01 W:0A R:00 W:0A R:01 W:78\n"
        "C:01 W:96\n"
        "# SLPOUT and its mandatory 120 ms\n"
        "C:11 W:78\n"
        "# COLMOD = 0x55, 16-bit RGB565\n"
        "C:3A D:55\n", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(init_ends_with_display_on)
{
    nd_panel_cfg cfg;
    char err[256] = {0};
    wire_up();
    nd_st7789_cfg_240x240(&cfg);
    nd_st7789_init(&panel, &bus, &cfg);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:29", err, sizeof err), 0);
}

ND_TEST(inversion_follows_the_module_not_the_driver)
{
    /*
     * Most IPS ST7789 modules need INVON or show a photographic negative, but
     * not all do -- so it is a config field, and both settings must reach the
     * panel.
     */
    nd_panel_cfg cfg;
    char err[256] = {0};

    wire_up();
    nd_st7789_cfg_240x240(&cfg);
    cfg.invert = ND_TRUE;
    nd_st7789_init(&panel, &bus, &cfg);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:21", err, sizeof err), 0);   /* INVON */

    wire_up();
    nd_st7789_cfg_240x240(&cfg);
    cfg.invert = ND_FALSE;
    nd_st7789_init(&panel, &bus, &cfg);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:20", err, sizeof err), 0);   /* INVOFF */
}

/* =====================================================================
 * Window addressing
 * ===================================================================== */

ND_TEST(window_coordinates_are_inclusive)
{
    /*
     * CASET and RASET take an inclusive end. Emitting x+w instead of x+w-1
     * writes one extra column and shows as a smear down the right edge.
     * A 10-wide window at x=0 must end at 9 (0x09), not 10.
     */
    char err[256] = {0};
    bring_up(nd_st7789_cfg_240x240);

    panel.vt->set_window(&panel, 0, 0, 10, 20);
    ND_ASSERT_EQ(nd_rec_match(&nd_stub_rec,
        "# CASET 0..9\n"
        "C:2A D:00 D:00 D:00 D:09\n"
        "# RASET 0..19\n"
        "C:2B D:00 D:00 D:00 D:13\n"
        "# RAMWR\n"
        "C:2C\n", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(the_240x280_module_offset_reaches_the_wire)
{
    /*
     * The single most reported ST7789 fault. This module is a 240x320
     * controller showing 240x280 from row 20, so drawing at y=0 must address
     * controller row 20. Without it the image sits 20 rows high with a band
     * at the bottom.
     */
    char err[256] = {0};
    bring_up(nd_st7789_cfg_240x280);

    panel.vt->set_window(&panel, 0, 0, 1, 1);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec,
        "# RASET 20..20, not 0..0\n"
        "C:2B D:00 D:14 D:00 D:14\n", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(the_135x240_module_offsets_reach_the_wire)
{
    /* 1.14" module: 52 across, 40 down. */
    char err[256] = {0};
    bring_up(nd_st7789_cfg_135x240);

    panel.vt->set_window(&panel, 0, 0, 1, 1);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec,
        "C:2A D:00 D:34 D:00 D:34\n"      /* 52 = 0x34 */
        "C:2B D:00 D:28 D:00 D:28\n",     /* 40 = 0x28 */
        err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(window_coordinates_cross_the_octet_boundary_correctly)
{
    /* A 16-bit coordinate is sent high octet first. x=300 is 0x012C, so the
       pair must be 0x01 0x2C and not the reverse. */
    char err[256] = {0};
    bring_up(nd_st7789_cfg_240x320);

    panel.vt->set_window(&panel, 300, 0, 1, 1);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec,
        "C:2A D:01 D:2C D:01 D:2C\n", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

/* =====================================================================
 * Rotation
 * ===================================================================== */

ND_TEST(rotation_sets_the_expected_madctl_bits)
{
    /*
     * The controller has no rotate command; rotation is mirror and exchange
     * bits. MV=0x20, MX=0x40, MY=0x80. 90 and 270 differ in BOTH bits, which
     * is the mapping most easily got wrong.
     */
    char err[256] = {0};

    bring_up(nd_st7789_cfg_240x320);
    panel.vt->set_rotation(&panel, ND_ROT_0);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:36 D:00", err, sizeof err), 0);

    nd_rec_reset(&nd_stub_rec);
    panel.vt->set_rotation(&panel, ND_ROT_90);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:36 D:A0", err, sizeof err), 0);  /* MV|MY */

    nd_rec_reset(&nd_stub_rec);
    panel.vt->set_rotation(&panel, ND_ROT_180);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:36 D:C0", err, sizeof err), 0);  /* MX|MY */

    nd_rec_reset(&nd_stub_rec);
    panel.vt->set_rotation(&panel, ND_ROT_270);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:36 D:60", err, sizeof err), 0);  /* MV|MX */
}

ND_TEST(rotation_swaps_logical_dimensions)
{
    bring_up(nd_st7789_cfg_135x240);
    ND_ASSERT_EQ(panel.w, 135);
    ND_ASSERT_EQ(panel.h, 240);

    panel.vt->set_rotation(&panel, ND_ROT_90);
    ND_ASSERT_EQ(panel.w, 240);
    ND_ASSERT_EQ(panel.h, 135);

    panel.vt->set_rotation(&panel, ND_ROT_180);
    ND_ASSERT_EQ(panel.w, 135);
    ND_ASSERT_EQ(panel.h, 240);
}

ND_TEST(bgr_modules_set_the_madctl_bgr_bit)
{
    /* Wired BGR while the controller defaults to RGB: red and blue swap.
       A one-bit fix, but only if the bit is actually sent. */
    nd_panel_cfg cfg;
    char err[256] = {0};

    wire_up();
    nd_st7789_cfg_240x240(&cfg);
    cfg.order = ND_ORDER_BGR;
    nd_st7789_init(&panel, &bus, &cfg);

    nd_rec_reset(&nd_stub_rec);
    panel.vt->set_rotation(&panel, ND_ROT_0);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:36 D:08", err, sizeof err), 0);
}

/* =====================================================================
 * Pixels
 * ===================================================================== */

ND_TEST(fill_emits_rgb565_high_octet_first)
{
    char err[256] = {0};
    bring_up(nd_st7789_cfg_240x240);

    panel.vt->fill_pixels(&panel, ND_RED, 2);
    /* Red is 0xF800; low octet first would give a dim blue-green instead. */
    ND_ASSERT_EQ(nd_rec_match(&nd_stub_rec,
        "D:F8 D:00 D:F8 D:00", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(fill_honours_bgr_order)
{
    nd_panel_cfg cfg;
    char err[256] = {0};

    wire_up();
    nd_st7789_cfg_240x240(&cfg);
    cfg.order = ND_ORDER_BGR;
    nd_st7789_init(&panel, &bus, &cfg);
    nd_rec_reset(&nd_stub_rec);

    panel.vt->fill_pixels(&panel, ND_RED, 1);
    /* With the channels swapped, red lands in the low five bits. */
    ND_ASSERT_EQ(nd_rec_match(&nd_stub_rec, "D:00 D:1F", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

/* =====================================================================
 * Sleep
 * ===================================================================== */

ND_TEST(sleep_waits_the_required_settle_time)
{
    /* The datasheet demands 120 ms after SLPIN or SLPOUT; without it the next
       command is silently dropped. */
    char err[256] = {0};
    bring_up(nd_st7789_cfg_240x240);

    panel.vt->set_sleep(&panel, ND_TRUE);
    ND_ASSERT_EQ(nd_rec_match(&nd_stub_rec, "C:10 W:78", err, sizeof err), 0);

    nd_rec_reset(&nd_stub_rec);
    panel.vt->set_sleep(&panel, ND_FALSE);
    ND_ASSERT_EQ(nd_rec_match(&nd_stub_rec, "C:11 W:78", err, sizeof err), 0);
}

/* =====================================================================
 * Presets
 * ===================================================================== */

ND_TEST(presets_carry_the_documented_geometry)
{
    nd_panel_cfg c;

    nd_st7789_cfg_240x320(&c);
    ND_ASSERT_EQ(c.width, 240); ND_ASSERT_EQ(c.height, 320);
    ND_ASSERT_EQ(c.col_start, 0); ND_ASSERT_EQ(c.row_start, 0);

    nd_st7789_cfg_240x280(&c);
    ND_ASSERT_EQ(c.row_start, 20);

    nd_st7789_cfg_135x240(&c);
    ND_ASSERT_EQ(c.col_start, 52); ND_ASSERT_EQ(c.row_start, 40);

    nd_st7789_cfg_170x320(&c);
    ND_ASSERT_EQ(c.col_start, 35);

    /* Every variant sits in the same 240x320 controller memory. */
    ND_ASSERT_EQ(c.mem_width, 240);
    ND_ASSERT_EQ(c.mem_height, 320);
}

static const nd_test_case CASES[] = {
    ND_CASE(init_opens_with_reset_sleepout_and_pixel_format),
    ND_CASE(init_ends_with_display_on),
    ND_CASE(inversion_follows_the_module_not_the_driver),
    ND_CASE(window_coordinates_are_inclusive),
    ND_CASE(the_240x280_module_offset_reaches_the_wire),
    ND_CASE(the_135x240_module_offsets_reach_the_wire),
    ND_CASE(window_coordinates_cross_the_octet_boundary_correctly),
    ND_CASE(rotation_sets_the_expected_madctl_bits),
    ND_CASE(rotation_swaps_logical_dimensions),
    ND_CASE(bgr_modules_set_the_madctl_bgr_bit),
    ND_CASE(fill_emits_rgb565_high_octet_first),
    ND_CASE(fill_honours_bgr_order),
    ND_CASE(sleep_waits_the_required_settle_time),
    ND_CASE(presets_carry_the_documented_geometry),
};

int main(void)
{
    int fail = nd_test_run("ST7789", CASES, sizeof CASES / sizeof CASES[0]);
    printf("TOTAL: %d run, %d failed\n", nd_test_total_run, nd_test_total_fail);
    return fail ? 1 : 0;
}
