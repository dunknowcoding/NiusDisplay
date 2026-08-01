/*
 * SSD1306 and SH1106: the difference between them, which is the whole point.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 */

#include "nd_test.h"
#include "nd_ssd1306.h"
#include "nd_gfx.h"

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
    spi.cs = PIN_CS; spi.hz = 8000000UL; spi.mode = ND_SPI_MODE0; spi.bus_index = 0;
    nd_stub_reset();
    nd_bus_spi_setup(&bus, &spi, PIN_DC, PIN_RST, ND_PIN_NONE);
}

static void bring_up(void (*preset)(nd_panel_cfg *))
{
    nd_panel_cfg cfg;
    wire_up();
    preset(&cfg);
    ND_ASSERT_EQ(nd_ssd1306_init(&panel, &bus, &cfg), ND_OK);
    nd_rec_reset(&nd_stub_rec);
}

/* =====================================================================
 * The SH1106 / SSD1306 divergence
 * ===================================================================== */

ND_TEST(ssd1306_enables_its_charge_pump)
{
    /*
     * These panels have no external boost converter. Without 0x8D/0x14 the
     * controller runs happily and the glass stays dark -- which looks exactly
     * like a wiring fault and is one of the commonest OLED complaints.
     */
    nd_panel_cfg cfg;
    char err[256] = {0};
    wire_up();
    nd_ssd1306_cfg_128x64(&cfg);
    nd_ssd1306_init(&panel, &bus, &cfg);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:8D C:14", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(sh1106_uses_dcdc_instead_of_a_charge_pump)
{
    /* 0xAD/0x8B, and NOT 0x8D. Sending the SSD1306 command to an SH1106 is
       accepted and does nothing. */
    nd_panel_cfg cfg;
    char err[256] = {0};
    wire_up();
    nd_sh1106_cfg_128x64(&cfg);
    nd_ssd1306_init(&panel, &bus, &cfg);

    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:AD C:8B", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);

    /* And the SSD1306 charge pump must be absent. */
    ND_ASSERT_TRUE(nd_rec_find(&nd_stub_rec, "C:8D", err, sizeof err) != 0);
}

ND_TEST(sh1106_pages_are_offset_by_two_columns)
{
    /*
     * THE defining bug of this whole project. SH1106 has 132 columns of
     * memory behind a 128 px window, so every page must start at column 2.
     * Driven as an SSD1306 the image sits two pixels across with a band of
     * noise down one edge.
     */
    static nd_u8 buf[128 * 8];
    char err[256] = {0};
    memset(buf, 0, sizeof buf);

    bring_up(nd_sh1106_cfg_128x64);
    panel.vt->flush(&panel, buf, sizeof buf);

    /* Page 0, column 2: low nibble 0x02, high nibble 0x10. */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:B0 C:02 C:10", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(ssd1306_pages_start_at_column_zero)
{
    static nd_u8 buf[128 * 8];
    char err[256] = {0};
    memset(buf, 0, sizeof buf);

    bring_up(nd_ssd1306_cfg_128x64);
    panel.vt->flush(&panel, buf, sizeof buf);

    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:B0 C:00 C:10", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

/* =====================================================================
 * Geometry-dependent registers
 * ===================================================================== */

ND_TEST(multiplex_and_compins_follow_the_panel_height)
{
    /*
     * A 32-row panel needs multiplex 0x1F and COM pins 0x02; a 64-row panel
     * needs 0x3F and 0x12. Using the 64-row values on a 32-row panel gives
     * doubled rows, which is why these come from cfg rather than the sequence.
     */
    /*
     * Both octets are COMMANDS. On this controller a command's argument also
     * travels with D/C low -- sent as data it is written into display RAM and
     * the multiplex ratio keeps its reset value, so a 32-row panel shows
     * doubled rows and eight stray pixels rather than failing.
     */
    nd_panel_cfg cfg;
    char err[256] = {0};

    wire_up();
    nd_ssd1306_cfg_128x64(&cfg);
    nd_ssd1306_init(&panel, &bus, &cfg);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:A8 C:3F", err, sizeof err), 0);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:DA C:12", err, sizeof err), 0);

    wire_up();
    nd_ssd1306_cfg_128x32(&cfg);
    nd_ssd1306_init(&panel, &bus, &cfg);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:A8 C:1F", err, sizeof err), 0);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:DA C:02", err, sizeof err), 0);
}

ND_TEST(a_32_row_panel_flushes_four_pages)
{
    static nd_u8 buf[128 * 4];
    char err[256] = {0};
    memset(buf, 0, sizeof buf);

    bring_up(nd_ssd1306_cfg_128x32);
    panel.vt->flush(&panel, buf, sizeof buf);

    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:B3", err, sizeof err), 0);   /* page 3 */
    /* Page 4 must NOT be sent on a 32-row panel. */
    ND_ASSERT_TRUE(nd_rec_find(&nd_stub_rec, "C:B4", err, sizeof err) != 0);
}

/* =====================================================================
 * PAGE mode - the reason these panels work on tiny parts
 * ===================================================================== */

ND_TEST(a_partial_buffer_sends_only_the_pages_present)
{
    /*
     * PAGE mode hands over one band at a time. Flushing must send only what
     * it was given, or it reads past the caller's buffer.
     */
    static nd_u8 band[128];      /* one 8-row page */
    char err[256] = {0};
    memset(band, 0, sizeof band);

    bring_up(nd_ssd1306_cfg_128x64);
    panel.vt->flush(&panel, band, sizeof band);

    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:B0", err, sizeof err), 0);
    ND_ASSERT_TRUE(nd_rec_find(&nd_stub_rec, "C:B1", err, sizeof err) != 0);
}

ND_TEST(one_band_of_a_128x64_panel_is_128_octets)
{
    /* 128 octets against 1024 for a whole frame: the difference between
       fitting on an ATtiny and not. */
    ND_ASSERT_EQ(nd_gfx_buffer_octets(ND_RENDER_PAGE, 128, 64, ND_FMT_MONO, 8), 128);
    ND_ASSERT_EQ(nd_gfx_buffer_octets(ND_RENDER_FULL, 128, 64, ND_FMT_MONO, 0), 1024);
}

/* =====================================================================
 * Rotation
 * ===================================================================== */

ND_TEST(rotation_is_flip_only_and_does_not_swap_dimensions)
{
    /*
     * These controllers can mirror but not transpose -- there is no MADCTL MV
     * equivalent. 90 and 270 are therefore not achievable, and the driver
     * leaves the logical size unswapped rather than reporting a size it
     * cannot actually produce.
     */
    char err[256] = {0};
    bring_up(nd_ssd1306_cfg_128x64);

    panel.vt->set_rotation(&panel, ND_ROT_180);
    ND_ASSERT_EQ(panel.w, 128);
    ND_ASSERT_EQ(panel.h, 64);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:A0 C:C0", err, sizeof err), 0);

    nd_rec_reset(&nd_stub_rec);
    panel.vt->set_rotation(&panel, ND_ROT_90);
    ND_ASSERT_EQ(panel.w, 128);      /* NOT 64 */
    ND_ASSERT_EQ(panel.h, 64);
}

ND_TEST(contrast_is_settable)
{
    char err[256] = {0};
    bring_up(nd_ssd1306_cfg_128x64);
    ND_ASSERT_EQ(nd_ssd1306_set_contrast(&panel, 0x7F), ND_OK);
    ND_ASSERT_EQ(nd_rec_match(&nd_stub_rec, "C:81 C:7F", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(presets_carry_the_documented_geometry)
{
    nd_panel_cfg a, b, c;
    nd_ssd1306_cfg_128x64(&a);
    nd_ssd1306_cfg_128x32(&b);
    nd_sh1106_cfg_128x64(&c);

    ND_ASSERT_EQ(a.mem_width, 128);
    ND_ASSERT_EQ(a.col_start, 0);
    ND_ASSERT_EQ(b.height, 32);
    /* The one that matters. */
    ND_ASSERT_EQ(c.mem_width, 132);
    ND_ASSERT_EQ(c.col_start, 2);
    ND_ASSERT_EQ(c.width, 128);

    ND_ASSERT_EQ(a.pixfmt, ND_FMT_MONO);
    ND_ASSERT_EQ(c.pixfmt, ND_FMT_MONO);
}

static const nd_test_case CASES[] = {
    ND_CASE(ssd1306_enables_its_charge_pump),
    ND_CASE(sh1106_uses_dcdc_instead_of_a_charge_pump),
    ND_CASE(sh1106_pages_are_offset_by_two_columns),
    ND_CASE(ssd1306_pages_start_at_column_zero),
    ND_CASE(multiplex_and_compins_follow_the_panel_height),
    ND_CASE(a_32_row_panel_flushes_four_pages),
    ND_CASE(a_partial_buffer_sends_only_the_pages_present),
    ND_CASE(one_band_of_a_128x64_panel_is_128_octets),
    ND_CASE(rotation_is_flip_only_and_does_not_swap_dimensions),
    ND_CASE(contrast_is_settable),
    ND_CASE(presets_carry_the_documented_geometry),
};

int main(void)
{
    int fail = nd_test_run("SSD1306 + SH1106", CASES, sizeof CASES / sizeof CASES[0]);
    printf("TOTAL: %d run, %d failed\n", nd_test_total_run, nd_test_total_fail);
    return fail ? 1 : 0;
}
