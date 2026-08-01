/*
 * ST7920: the GDRAM fold and the serial framing, which are the two things
 * this controller does differently from every other mono panel.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 */

#include "nd_test.h"
#include "nd_st7920.h"
#include "nd_gfx.h"

#include <stdio.h>
#include <string.h>

extern nd_recorder nd_stub_rec;
void nd_stub_reset(void);

#define PIN_RST  2

static nd_bus   bus;
static nd_panel panel;

/*
 * dc = ND_PIN_NONE, because this part has no D/C line at all -- RS travels
 * inside the sync octet. cs = ND_PIN_NONE because its chip select is active
 * HIGH and nd_bus asserts low; the module is wired with CS tied high.
 */
static void wire_up(void)
{
    nd_spi_cfg spi;
    spi.sck = 10; spi.mosi = 11; spi.miso = ND_PIN_NONE;
    spi.cs = ND_PIN_NONE; spi.hz = 1000000UL;
    spi.mode = ND_SPI_MODE0; spi.bus_index = 0;
    nd_stub_reset();
    nd_bus_spi_setup(&bus, &spi, ND_PIN_NONE, PIN_RST, ND_PIN_NONE);
}

static void bring_up(void)
{
    nd_panel_cfg cfg;
    wire_up();
    nd_st7920_cfg_128x64(&cfg);
    ND_ASSERT_EQ(nd_st7920_init(&panel, &bus, &cfg), ND_OK);
    nd_rec_reset(&nd_stub_rec);
}

/* =====================================================================
 * Serial framing
 * ===================================================================== */

ND_TEST(a_command_is_a_sync_octet_and_two_half_octets)
{
    /*
     * Every octet costs two on the wire: high nibble, then low nibble, each
     * left-aligned. 0x36 becomes 0x30 0x60. Sending the byte whole is the
     * obvious mistake and the controller simply ignores the transfer, so the
     * panel stays blank with no other symptom.
     */
    char err[256] = {0};
    bring_up();
    ND_ASSERT_EQ(nd_st7920_graphic(&panel, 1), ND_OK);
    ND_ASSERT_EQ(nd_rec_match(&nd_stub_rec, "D:F8 D:30 D:60", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(command_and_data_use_different_sync_octets)
{
    /*
     * 0xF8 for a command, 0xFA for data -- the RS bit lives in the sync octet
     * because there is no RS wire. Using one sync for both writes pixel data
     * into the instruction register.
     */
    char err[256] = {0};
    nd_u8 row[16];
    nd_gfx g;
    nd_u8 buf[128];

    bring_up();
    memset(row, 0, sizeof row);
    ND_ASSERT_EQ(nd_gfx_init(&g, &panel, ND_RENDER_PAGE, buf, sizeof buf, 8), ND_OK);
    memset(buf, 0, sizeof buf);
    ND_ASSERT_EQ(nd_gfx_flush(&g), ND_OK);

    /* Row 0: vertical address 0x80, horizontal 0x80, then a data run. */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "D:F8 D:80 D:00", err, sizeof err), 0);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "D:FA", err, sizeof err), 0);
}

/* =====================================================================
 * The fold
 * ===================================================================== */

ND_TEST(the_top_half_addresses_horizontal_word_zero)
{
    /*
     * Rows 0..31 sit in the left half of GDRAM: vertical address = y,
     * horizontal word = 0.
     */
    char err[256] = {0};
    nd_gfx g;
    nd_u8 buf[128];

    bring_up();
    ND_ASSERT_EQ(nd_gfx_init(&g, &panel, ND_RENDER_PAGE, buf, sizeof buf, 8), ND_OK);
    memset(buf, 0, sizeof buf);
    nd_gfx_first_page(&g);              /* band at y = 0 */
    ND_ASSERT_EQ(nd_gfx_flush(&g), ND_OK);

    /* Vertical 0 (0x80|0 -> 0x80 -> 0x80 0x00), horizontal 0 (same). */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "D:F8 D:80 D:00 D:F8 D:80 D:00",
                             err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(the_bottom_half_is_the_right_half_of_memory)
{
    /*
     * THE trap. Display row 40 is NOT vertical address 40 -- there are only 32
     * of them. It is vertical address 8 with the horizontal word offset by 8,
     * because the panel shows the right half of a 256-wide memory below the
     * left half.
     *
     * Get this wrong and the bottom 32 rows are written off-screen: the
     * display shows its top half and nothing underneath, which looks like
     * failing hardware rather than an addressing bug.
     */
    char err[256] = {0};
    nd_gfx g;
    nd_u8 buf[128];
    int i;

    bring_up();
    ND_ASSERT_EQ(nd_gfx_init(&g, &panel, ND_RENDER_PAGE, buf, sizeof buf, 8), ND_OK);

    /* Walk to the band starting at row 40: pages 0..4, then flush the fifth. */
    nd_gfx_first_page(&g);
    for (i = 0; i < 5; i++) {
        memset(buf, 0, sizeof buf);
        nd_gfx_next_page(&g);
    }
    nd_rec_reset(&nd_stub_rec);
    memset(buf, 0, sizeof buf);
    ND_ASSERT_EQ(nd_gfx_flush(&g), ND_OK);

    /* vertical 8 -> 0x88 -> "80 80"; horizontal 8 -> 0x88 -> "80 80". */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "D:F8 D:80 D:80 D:F8 D:80 D:80",
                             err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(row_thirty_two_is_the_first_folded_row)
{
    /*
     * The boundary itself. Row 31 is vertical 31 / horizontal 0; row 32 is
     * vertical 0 / horizontal 8. An off-by-one here misplaces exactly one row,
     * which is far harder to spot than a wholly missing half.
     */
    char err[256] = {0};
    nd_gfx g;
    nd_u8 buf[128];
    int i;

    bring_up();
    ND_ASSERT_EQ(nd_gfx_init(&g, &panel, ND_RENDER_PAGE, buf, sizeof buf, 8), ND_OK);

    nd_gfx_first_page(&g);
    for (i = 0; i < 4; i++) {           /* to the band starting at row 32 */
        memset(buf, 0, sizeof buf);
        nd_gfx_next_page(&g);
    }
    nd_rec_reset(&nd_stub_rec);
    memset(buf, 0, sizeof buf);
    ND_ASSERT_EQ(nd_gfx_flush(&g), ND_OK);

    /* vertical 0 -> "80 00"; horizontal 8 -> 0x88 -> "80 80". */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "D:F8 D:80 D:00 D:F8 D:80 D:80",
                             err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

/* =====================================================================
 * Capabilities it genuinely does not have
 * ===================================================================== */

ND_TEST(rotation_and_invert_are_refused_rather_than_ignored)
{
    /*
     * There is no MADCTL, no segment remap and no inverse-video bit on this
     * part. Accepting the call and doing nothing would let a sketch that works
     * on an SSD1306 look correct here and render wrong.
     */
    bring_up();
    ND_ASSERT_EQ(panel.vt->set_rotation(&panel, ND_ROT_90), ND_ERR_UNSUPPORTED);
    ND_ASSERT_EQ(panel.vt->set_invert(&panel, 1), ND_ERR_UNSUPPORTED);
    /* Rotation 0 is the one it can honour. */
    ND_ASSERT_EQ(panel.vt->set_rotation(&panel, ND_ROT_0), ND_OK);
}

ND_TEST(init_leaves_the_extended_set_with_graphics_on)
{
    /*
     * GDRAM is unreachable from the basic instruction set, and RE and G may
     * not change in the same write -- so 0x34 then 0x36, in that order, is the
     * only sequence that ends up somewhere useful.
     */
    char err[256] = {0};
    nd_panel_cfg cfg;

    wire_up();
    nd_st7920_cfg_128x64(&cfg);
    ND_ASSERT_EQ(nd_st7920_init(&panel, &bus, &cfg), ND_OK);

    /* 0x34 -> "30 40", 0x36 -> "30 60". */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "D:F8 D:30 D:40 D:F8 D:30 D:60",
                             err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(the_preset_reports_the_glass_not_the_raw_gdram)
{
    /*
     * GDRAM is physically 256x32 and the panel folds it, but mem_* means "the
     * memory the visible window sits inside" and is used for rotation slack.
     * This part cannot rotate, and the fold belongs to flush(). Recording
     * 256x32 here would break the module-database invariant that the glass
     * fits within the memory -- an invariant that catches real errors on every
     * other panel, and one worth more than restating a datasheet fact.
     */
    nd_panel_cfg cfg;
    nd_st7920_cfg_128x64(&cfg);
    ND_ASSERT_EQ(cfg.width, 128);
    ND_ASSERT_EQ(cfg.height, 64);
    ND_ASSERT_EQ(cfg.mem_width, 128);
    ND_ASSERT_EQ(cfg.mem_height, 64);
    ND_ASSERT_EQ(cfg.pixfmt, ND_FMT_MONO);
}

static const nd_test_case CASES[] = {
    ND_CASE(a_command_is_a_sync_octet_and_two_half_octets),
    ND_CASE(command_and_data_use_different_sync_octets),
    ND_CASE(the_top_half_addresses_horizontal_word_zero),
    ND_CASE(the_bottom_half_is_the_right_half_of_memory),
    ND_CASE(row_thirty_two_is_the_first_folded_row),
    ND_CASE(rotation_and_invert_are_refused_rather_than_ignored),
    ND_CASE(init_leaves_the_extended_set_with_graphics_on),
    ND_CASE(the_preset_reports_the_glass_not_the_raw_gdram),
};

int main(void)
{
    int fail = nd_test_run("ST7920 (12864)", CASES,
                           sizeof CASES / sizeof CASES[0]);
    printf("TOTAL: %d run, %d failed\n", nd_test_total_run, nd_test_total_fail);
    return fail ? 1 : 0;
}
