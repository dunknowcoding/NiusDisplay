/*
 * Verifies the init-sequence interpreter, the bus layer and rotation offsets.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * These tests drive the real nd_bus and nd_panel code through the host HAL, so
 * what is compared against the golden traces is the byte stream a panel would
 * actually receive.
 */

#include "nd_test.h"
#include "nd_panel.h"
#include "nd_color.h"

#include <stdio.h>

extern nd_recorder nd_stub_rec;
void nd_stub_reset(void);

#define PIN_DC   1
#define PIN_RST  2
#define PIN_CS   3

static nd_bus   bus;
static nd_panel panel;

static void setup_spi(nd_pin cs)
{
    nd_spi_cfg spi;
    spi.sck = 10; spi.mosi = 11; spi.miso = ND_PIN_NONE;
    spi.cs = cs; spi.hz = 40000000UL; spi.mode = ND_SPI_MODE0; spi.bus_index = 0;

    nd_stub_reset();
    nd_bus_spi_setup(&bus, &spi, PIN_DC, PIN_RST, ND_PIN_NONE);
    panel.bus = &bus;
    panel.vt = 0;
    panel.state = 0;
}

/* =====================================================================
 * Init sequence interpreter
 * ===================================================================== */

/* Shaped like a real ST7789 opening: software reset with a long wait, sleep
   out, pixel format, then display on. */
static ND_ROM nd_u8 SEQ_BASIC[] = {
    0x01, 0x00 | ND_INIT_DELAY, 150,        /* SWRESET, wait 150 ms   */
    0x11, 0x00 | ND_INIT_DELAY, 120,        /* SLPOUT,  wait 120 ms   */
    0x3A, 0x01, 0x55,                       /* COLMOD = RGB565        */
    0x29, 0x00,                             /* DISPON                 */
    ND_INIT_END
};

ND_TEST(init_emits_commands_args_and_delays_in_order)
{
    char err[256] = {0};
    setup_spi(PIN_CS);
    ND_ASSERT_EQ(nd_panel_run_init(&panel, SEQ_BASIC), ND_OK);

    ND_ASSERT_EQ(nd_rec_match(&nd_stub_rec,
        "# SWRESET then 150 ms\n"
        "C:01 W:96\n"
        "# SLPOUT then 120 ms\n"
        "C:11 W:78\n"
        "# COLMOD = 0x55 (RGB565) - note D:55 must be DATA, not command\n"
        "C:3A D:55\n"
        "# DISPON\n"
        "C:29\n", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(long_delay_marker_means_500ms)
{
    /* 500 ms exceeds one octet, so ND_INIT_LONG_DELAY encodes it rather than
       spending a second octet on every entry in every sequence. */
    static ND_ROM nd_u8 seq[] = {
        0x01, 0x00 | ND_INIT_DELAY, ND_INIT_LONG_DELAY,
        ND_INIT_END
    };
    char err[256] = {0};
    setup_spi(PIN_CS);
    ND_ASSERT_EQ(nd_panel_run_init(&panel, seq), ND_OK);
    /* The stub clamps the recorded value to 255 while really waiting 500. */
    ND_ASSERT_EQ(nd_rec_match(&nd_stub_rec, "C:01 W:FF", err, sizeof err), 0);
    ND_ASSERT_EQ(nd_hal_millis(), 500);
}

ND_TEST(multi_arg_command_keeps_all_args_as_data)
{
    /* CASET with four arguments. If the interpreter dropped D/C back to LOW
       between arguments the panel would read them as commands. */
    static ND_ROM nd_u8 seq[] = {
        0x2A, 0x04, 0x00, 0x00, 0x00, 0xEF,
        ND_INIT_END
    };
    char err[256] = {0};
    setup_spi(PIN_CS);
    ND_ASSERT_EQ(nd_panel_run_init(&panel, seq), ND_OK);
    ND_ASSERT_EQ(nd_rec_match(&nd_stub_rec,
        "C:2A D:00 D:00 D:00 D:EF", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(command_0xFF_does_not_terminate_the_sequence)
{
    /*
     * Regression. The terminator used to be 0xFF in the COMMAND position,
     * which collided with GC9A01's legitimate 0xFF register: its init
     * sequence was truncated there, so SLPOUT and DISPON never went out and
     * the panel would have stayed dark on hardware with no error anywhere.
     *
     * A simulator render caught it -- the byte-trace tests all passed,
     * because the truncated stream was still a valid stream.
     *
     * The terminator now lives in the ARGC position, where 0xFF cannot occur:
     * argc is masked to 0x7F with 0x80 meaning "delay follows", so 0xFF would
     * mean 127 arguments plus a delay.
     */
    static ND_ROM nd_u8 seq[] = {
        0xFF, 0x03, 0x60, 0x01, 0x04,   /* the GC9A01 register in question */
        0x11, 0x00,                     /* SLPOUT - must still be reached  */
        0x29, 0x00,                     /* DISPON - must still be reached  */
        ND_INIT_END
    };
    char err[256] = {0};
    setup_spi(PIN_CS);
    ND_ASSERT_EQ(nd_panel_run_init(&panel, seq), ND_OK);
    ND_ASSERT_EQ(nd_rec_match(&nd_stub_rec,
        "C:FF D:60 D:01 D:04 "
        "C:11 "
        "C:29", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(a_0xFF_argument_value_is_not_a_terminator_either)
{
    /* Only the ARGC position is reserved; 0xFF as an argument is ordinary
       data and several gamma tables contain it. */
    static ND_ROM nd_u8 seq[] = {
        0x36, 0x02, 0xFF, 0xFF,
        0x29, 0x00,
        ND_INIT_END
    };
    char err[256] = {0};
    setup_spi(PIN_CS);
    ND_ASSERT_EQ(nd_panel_run_init(&panel, seq), ND_OK);
    ND_ASSERT_EQ(nd_rec_match(&nd_stub_rec,
        "C:36 D:FF D:FF C:29", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(empty_sequence_emits_nothing)
{
    static ND_ROM nd_u8 seq[] = { ND_INIT_END };
    setup_spi(PIN_CS);
    ND_ASSERT_EQ(nd_panel_run_init(&panel, seq), ND_OK);
    ND_ASSERT_EQ(nd_stub_rec.count, 0);
}

/* =====================================================================
 * Bus behaviour
 * ===================================================================== */

ND_TEST(reset_pulse_drives_the_line_high_low_high)
{
    char err[256] = {0};
    setup_spi(PIN_CS);
    nd_bus_reset_pulse(&bus);
    /*
     * Idle high (10 ms), pulse low (10 ms), release high, then the 120 ms
     * post-reset settle that ST77xx requires before it accepts commands.
     * 0x78 is that 120 ms; a driver that skips it works on a warm board and
     * fails intermittently from cold, which is why it is pinned here.
     */
    ND_ASSERT_EQ(nd_rec_match(&nd_stub_rec,
        "R:01 W:0A R:00 W:0A R:01 W:78", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(reset_pulse_is_a_noop_without_a_reset_pin)
{
    /* Extremely common: modules tie RST to the rail through an RC. The library
       must not fault, and a panel needing a real reset has to issue SWRESET. */
    nd_spi_cfg spi;
    spi.sck = 10; spi.mosi = 11; spi.miso = ND_PIN_NONE;
    spi.cs = PIN_CS; spi.hz = 1000000UL; spi.mode = ND_SPI_MODE0; spi.bus_index = 0;
    nd_stub_reset();
    nd_bus_spi_setup(&bus, &spi, PIN_DC, ND_PIN_NONE, ND_PIN_NONE);
    nd_bus_reset_pulse(&bus);
    ND_ASSERT_EQ(nd_stub_rec.count, 0);
}

ND_TEST(select_is_safe_when_the_module_has_no_cs_pin)
{
    /* The common AliExpress ST7789 240x240 board has no CS pin at all. */
    setup_spi(ND_PIN_NONE);
    nd_bus_select(&bus, 1);
    nd_bus_select(&bus, 0);
    ND_ASSERT_EQ(nd_stub_rec.count, 0);
}

ND_TEST(select_asserts_cs_low)
{
    char err[256] = {0};
    setup_spi(PIN_CS);
    nd_bus_select(&bus, 1);
    nd_bus_select(&bus, 0);
    /* Active low: selected means 0. */
    ND_ASSERT_EQ(nd_rec_match(&nd_stub_rec, "S:00 S:01", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(fill_repeats_the_pattern)
{
    char err[256] = {0};
    nd_u8 pattern[2];
    setup_spi(PIN_CS);
    ND_OCTET_SET(pattern, 0, 0xF8);
    ND_OCTET_SET(pattern, 1, 0x00);
    ND_ASSERT_EQ(nd_bus_fill(&bus, pattern, 2, 3), ND_OK);
    ND_ASSERT_EQ(nd_rec_match(&nd_stub_rec,
        "D:F8 D:00 D:F8 D:00 D:F8 D:00", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

/* =====================================================================
 * Rotation offsets - the ST7789 variant bug
 * ===================================================================== */

static void cfg_240x280(void)
{
    /* The 1.69" ST7789 module: a 240x320 controller showing 240x280 at row 20. */
    panel.cfg.width = 240;  panel.cfg.height = 280;
    panel.cfg.mem_width = 240; panel.cfg.mem_height = 320;
    panel.cfg.col_start = 0; panel.cfg.row_start = 20;
}

ND_TEST(offsets_unrotated_match_the_module)
{
    nd_coord col, row;
    cfg_240x280();
    panel.rotation = ND_ROT_0;
    nd_panel_offsets(&panel, &col, &row);
    ND_ASSERT_EQ(col, 0);
    ND_ASSERT_EQ(row, 20);
}

ND_TEST(offsets_at_180_use_the_far_edge_slack)
{
    /*
     * The bug this pins down: at 180 the visible window sits at the opposite
     * end of controller memory, so the offset is the slack BELOW the window
     * (320 - 280 - 20 = 20), not the configured 20 by coincidence of symmetry.
     * A 135x240 module makes the two differ, which is why the value is
     * computed rather than reused.
     */
    nd_coord col, row;
    cfg_240x280();
    panel.rotation = ND_ROT_180;
    nd_panel_offsets(&panel, &col, &row);
    ND_ASSERT_EQ(col, 0);
    ND_ASSERT_EQ(row, 20);
}

ND_TEST(offsets_are_asymmetric_on_the_135x240_module)
{
    /* 1.14" ST7789: 135x240 inside 240x320, offsets 52/40. The horizontal
       slack is 240 - 135 - 52 = 53, one MORE than the configured 52. Reusing
       the configured value here shifts the image by a pixel at 180. */
    nd_coord col, row;
    panel.cfg.width = 135; panel.cfg.height = 240;
    panel.cfg.mem_width = 240; panel.cfg.mem_height = 320;
    panel.cfg.col_start = 52; panel.cfg.row_start = 40;

    panel.rotation = ND_ROT_0;
    nd_panel_offsets(&panel, &col, &row);
    ND_ASSERT_EQ(col, 52);
    ND_ASSERT_EQ(row, 40);

    panel.rotation = ND_ROT_180;
    nd_panel_offsets(&panel, &col, &row);
    ND_ASSERT_EQ(col, 53);      /* not 52 */
    ND_ASSERT_EQ(row, 40);
}

/* =====================================================================
 * Colour
 * ===================================================================== */

ND_TEST(rgb565_packs_big_endian)
{
    nd_u8 buf[2];
    ND_ASSERT_EQ(nd_color_pack(buf, 0, ND_RED, ND_FMT_RGB565, ND_ORDER_RGB), 2);
    ND_ASSERT_EQ(ND_OCTET_GET(buf, 0), 0xF8);
    ND_ASSERT_EQ(ND_OCTET_GET(buf, 1), 0x00);
}

ND_TEST(bgr_order_swaps_red_and_blue)
{
    /* The single most common "my colours are wrong" report. */
    nd_u8 rgb[2], bgr[2];
    nd_color_pack(rgb, 0, ND_RED, ND_FMT_RGB565, ND_ORDER_RGB);
    nd_color_pack(bgr, 0, ND_RED, ND_FMT_RGB565, ND_ORDER_BGR);
    ND_ASSERT_EQ(ND_OCTET_GET(rgb, 0), 0xF8);   /* red in the high bits  */
    ND_ASSERT_EQ(ND_OCTET_GET(bgr, 1), 0x1F);   /* now in the low bits   */
}

ND_TEST(rgb565_round_trip_keeps_white_white)
{
    /* Shifting alone would return 0xF8F8F8 and darken an image a little on
       every round trip. */
    ND_ASSERT_EQ(nd_color_from_rgb565(nd_color_to_rgb565(ND_WHITE)), ND_WHITE);
    ND_ASSERT_EQ(nd_color_from_rgb565(nd_color_to_rgb565(ND_BLACK)), ND_BLACK);
}

ND_TEST(mono_packs_msb_first)
{
    /* LSB-first would mirror every group of 8 pixels horizontally. */
    nd_u8 buf[1];
    ND_OCTET_SET(buf, 0, 0);
    nd_color_pack_bits(buf, 0, ND_WHITE, ND_FMT_MONO);
    ND_ASSERT_EQ(ND_OCTET_GET(buf, 0), 0x80);
    nd_color_pack_bits(buf, 7, ND_WHITE, ND_FMT_MONO);
    ND_ASSERT_EQ(ND_OCTET_GET(buf, 0), 0x81);
}

ND_TEST(gray4_packs_two_pixels_per_octet)
{
    nd_u8 buf[1];
    ND_OCTET_SET(buf, 0, 0);
    nd_color_pack_bits(buf, 0, ND_WHITE, ND_FMT_GRAY4);
    nd_color_pack_bits(buf, 1, ND_BLACK, ND_FMT_GRAY4);
    ND_ASSERT_EQ(ND_OCTET_GET(buf, 0), 0xF0);
}

static const nd_test_case CASES[] = {
    ND_CASE(init_emits_commands_args_and_delays_in_order),
    ND_CASE(long_delay_marker_means_500ms),
    ND_CASE(multi_arg_command_keeps_all_args_as_data),
    ND_CASE(command_0xFF_does_not_terminate_the_sequence),
    ND_CASE(a_0xFF_argument_value_is_not_a_terminator_either),
    ND_CASE(empty_sequence_emits_nothing),
    ND_CASE(reset_pulse_drives_the_line_high_low_high),
    ND_CASE(reset_pulse_is_a_noop_without_a_reset_pin),
    ND_CASE(select_is_safe_when_the_module_has_no_cs_pin),
    ND_CASE(select_asserts_cs_low),
    ND_CASE(fill_repeats_the_pattern),
    ND_CASE(offsets_unrotated_match_the_module),
    ND_CASE(offsets_at_180_use_the_far_edge_slack),
    ND_CASE(offsets_are_asymmetric_on_the_135x240_module),
    ND_CASE(rgb565_packs_big_endian),
    ND_CASE(bgr_order_swaps_red_and_blue),
    ND_CASE(rgb565_round_trip_keeps_white_white),
    ND_CASE(mono_packs_msb_first),
    ND_CASE(gray4_packs_two_pixels_per_octet),
};

int main(void)
{
    int fail = nd_test_run("panel init + bus + colour",
                           CASES, sizeof CASES / sizeof CASES[0]);
    printf("TOTAL: %d run, %d failed\n", nd_test_total_run, nd_test_total_fail);
    return fail ? 1 : 0;
}
