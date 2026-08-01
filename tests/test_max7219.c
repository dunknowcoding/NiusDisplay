/*
 * MAX7219 LED matrix: cascading, init safety, and the FC-16 wiring variant.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * This device is pixel-addressable, so it shares the nd_gfx surface with the
 * colour panels. These tests check the parts that are its own: chain
 * addressing, the registers that must be set before anything is displayed,
 * and the module variant that nothing on the board identifies.
 */

#include "nd_test.h"
#include "nd_max7219.h"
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
static nd_gfx   gfx;

static void wire_spi(void)
{
    nd_spi_cfg spi;
    spi.sck = 10; spi.mosi = 11; spi.miso = ND_PIN_NONE;
    spi.cs = PIN_CS; spi.hz = 10000000UL; spi.mode = ND_SPI_MODE0; spi.bus_index = 0;
    nd_stub_reset();
    /* No D/C pin: the MAX7219 has no command/data distinction, every transfer
       is a 16-bit register write. */
    nd_bus_spi_setup(&bus, &spi, ND_PIN_NONE, ND_PIN_NONE, ND_PIN_NONE);
}

static nd_panel_cfg cfg;

static void bring_up(nd_u8 devices, nd_u8 wiring)
{
    wire_spi();
    ND_ASSERT_EQ(nd_max7219_init(&panel, &bus, devices, wiring, &cfg), ND_OK);
    nd_rec_reset(&nd_stub_rec);
}

/* =====================================================================
 * Init
 * ===================================================================== */

ND_TEST(init_turns_display_test_off_first)
{
    /*
     * The part powers up in an undefined state. A stuck display-test lights
     * every LED at full brightness, which looks exactly like a short and is
     * usually blamed on wiring.
     */
    char err[256] = {0};
    wire_spi();
    nd_max7219_init(&panel, &bus, 1, ND_MAX7219_GENERIC, &cfg);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "D:0F D:00", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(init_disables_bcd_decode)
{
    /*
     * The decode register exists for seven-segment digits. Left enabled, a
     * matrix renders numerals instead of the bits written to it -- a
     * memorable failure that looks nothing like a wiring fault.
     */
    char err[256] = {0};
    wire_spi();
    nd_max7219_init(&panel, &bus, 1, ND_MAX7219_GENERIC, &cfg);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "D:09 D:00", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(init_scans_all_eight_rows)
{
    /* A lower scan limit both dims the panel and blanks the rows above it. */
    char err[256] = {0};
    wire_spi();
    nd_max7219_init(&panel, &bus, 1, ND_MAX7219_GENERIC, &cfg);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "D:0B D:07", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(init_blanks_before_leaving_shutdown)
{
    /*
     * Order matters: all eight digit registers are cleared and only then is
     * shutdown released. Enabling first would display whatever the chip
     * powered up holding.
     */
    char err[512] = {0};
    wire_spi();
    nd_max7219_init(&panel, &bus, 1, ND_MAX7219_GENERIC, &cfg);

    /*
     * Each register write is its OWN CS-latched transaction -- the chip
     * latches on the rising edge -- so the digit clears are not contiguous
     * data, they are eight separate framed writes.
     */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec,
        "S:00 D:01 D:00 S:01\n"
        "S:00 D:02 D:00 S:01\n", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);

    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec,
        "# the last row cleared, then shutdown released\n"
        "S:00 D:08 D:00 S:01\n"
        "S:00 D:0C D:01 S:01\n", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

/* =====================================================================
 * Cascading
 * ===================================================================== */

ND_TEST(a_register_write_reaches_every_device_in_one_transaction)
{
    /*
     * All devices latch on the same CS rising edge, so one transaction must
     * carry one word per device. Toggling CS between words would write only
     * the last device and shift garbage into the rest.
     */
    char err[256] = {0};
    bring_up(4, ND_MAX7219_GENERIC);

    nd_max7219_intensity(&panel, 5);
    ND_ASSERT_EQ(nd_rec_match(&nd_stub_rec,
        "# CS low, four (intensity, 5) pairs, CS high\n"
        "S:00 "
        "D:0A D:05 D:0A D:05 D:0A D:05 D:0A D:05 "
        "S:01", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(the_chain_is_filled_back_to_front)
{
    /*
     * The first word clocked out travels furthest and lands in the LAST
     * device. So module 0 of the surface must be sent last, or text appears
     * on the wrong module -- reversed across the chain.
     */
    static nd_u8 fb[2 * 8];
    char err[256] = {0};
    memset(fb, 0, sizeof fb);

    bring_up(2, ND_MAX7219_GENERIC);

    /* Row 0: module 0 gets 0xAA, module 1 gets 0x55. */
    ND_OCTET_SET(fb, 0, 0xAA);
    ND_OCTET_SET(fb, 1, 0x55);

    panel.vt->flush(&panel, fb, sizeof fb);

    /* Row 1 register (0x01) with module 1's data FIRST. */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec,
        "S:00 D:01 D:55 D:01 D:AA S:01", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(each_row_is_its_own_latched_transaction)
{
    /* Eight rows means eight CS pulses, not one big transfer: the chip
       latches a register per rising edge. */
    static nd_u8 fb[1 * 8];
    int cs_falls = 0;
    size_t i;
    memset(fb, 0, sizeof fb);

    bring_up(1, ND_MAX7219_GENERIC);
    panel.vt->flush(&panel, fb, sizeof fb);

    for (i = 0; i < nd_stub_rec.count; i++)
        if (nd_stub_rec.entries[i].kind == ND_REC_CS &&
            nd_stub_rec.entries[i].value == 0) cs_falls++;
    ND_ASSERT_EQ(cs_falls, 8);
}

ND_TEST(surface_width_scales_with_the_chain)
{
    bring_up(4, ND_MAX7219_GENERIC);
    ND_ASSERT_EQ(panel.w, 32);
    ND_ASSERT_EQ(panel.h, 8);
    ND_ASSERT_EQ(cfg.pixfmt, ND_FMT_MONO);
}

/* =====================================================================
 * The FC-16 wiring variant
 * ===================================================================== */

ND_TEST(fc16_transposes_where_generic_does_not)
{
    /*
     * FC-16 boards mount the matrix a quarter turn from the chip, so a
     * datasheet row is a glass column. Driving one as generic shows text
     * rotated and mirrored. Nothing on either board says which it is, so this
     * is a config field exactly like an ST7735 tab.
     *
     * A single lit pixel at (0,0) makes the difference unambiguous: generic
     * puts it in bit 7 of row 1; FC-16 puts it in bit 0 of row 1.
     */
    static nd_u8 fb[1 * 8];
    char err[256] = {0};

    memset(fb, 0, sizeof fb);
    ND_OCTET_SET(fb, 0, 0x80);          /* leftmost pixel of the top row */

    bring_up(1, ND_MAX7219_GENERIC);
    panel.vt->flush(&panel, fb, sizeof fb);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "D:01 D:80", err, sizeof err), 0);

    memset(fb, 0, sizeof fb);
    ND_OCTET_SET(fb, 0, 0x80);

    bring_up(1, ND_MAX7219_FC16);
    panel.vt->flush(&panel, fb, sizeof fb);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "D:01 D:01", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

/* =====================================================================
 * Surface integration - the point of the exercise
 * ===================================================================== */

ND_TEST(the_gfx_surface_drives_it_like_any_other_panel)
{
    /*
     * The real claim being tested: an LED matrix takes the same drawing calls
     * as a colour TFT, through the same nd_gfx, with no special case anywhere
     * above the driver.
     */
    static nd_u8 fb[4 * 8];
    memset(fb, 0, sizeof fb);

    bring_up(4, ND_MAX7219_GENERIC);
    ND_ASSERT_EQ(nd_gfx_init(&gfx, &panel, ND_RENDER_FULL, fb, sizeof fb, 0), ND_OK);

    ND_ASSERT_EQ(gfx.width, 32);
    ND_ASSERT_EQ(gfx.height, 8);

    nd_gfx_fill_screen(&gfx, ND_BLACK);
    nd_gfx_pixel(&gfx, 0, 0, ND_WHITE);
    /* Row-major 1bpp: pixel (0,0) is bit 7 of octet 0. */
    ND_ASSERT_EQ(ND_OCTET_GET(fb, 0), 0x80);

    nd_gfx_pixel(&gfx, 31, 7, ND_WHITE);
    /* Last row starts at octet 7*4 = 28; x=31 is bit 0 of octet 31. */
    ND_ASSERT_EQ(ND_OCTET_GET(fb, 31), 0x01);

    nd_gfx_fill_rect(&gfx, 0, 0, 8, 1, ND_WHITE);
    ND_ASSERT_EQ(ND_OCTET_GET(fb, 0), 0xFF);
}

ND_TEST(intensity_is_masked_to_four_bits)
{
    /* Only the low nibble is meaningful; a stray high bit would land in an
       adjacent register field. */
    char err[256] = {0};
    bring_up(1, ND_MAX7219_GENERIC);
    nd_max7219_intensity(&panel, 0xFF);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "D:0A D:0F", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(shutdown_bit_is_inverted_from_its_name)
{
    /* SHUTDOWN 0 means sleeping and 1 means running, which is the opposite of
       what the register name suggests. */
    char err[256] = {0};
    bring_up(1, ND_MAX7219_GENERIC);

    panel.vt->set_sleep(&panel, ND_TRUE);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "D:0C D:00", err, sizeof err), 0);

    nd_rec_reset(&nd_stub_rec);
    panel.vt->set_sleep(&panel, ND_FALSE);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "D:0C D:01", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

static const nd_test_case CASES[] = {
    ND_CASE(init_turns_display_test_off_first),
    ND_CASE(init_disables_bcd_decode),
    ND_CASE(init_scans_all_eight_rows),
    ND_CASE(init_blanks_before_leaving_shutdown),
    ND_CASE(a_register_write_reaches_every_device_in_one_transaction),
    ND_CASE(the_chain_is_filled_back_to_front),
    ND_CASE(each_row_is_its_own_latched_transaction),
    ND_CASE(surface_width_scales_with_the_chain),
    ND_CASE(fc16_transposes_where_generic_does_not),
    ND_CASE(the_gfx_surface_drives_it_like_any_other_panel),
    ND_CASE(intensity_is_masked_to_four_bits),
    ND_CASE(shutdown_bit_is_inverted_from_its_name),
};

int main(void)
{
    int fail = nd_test_run("MAX7219", CASES, sizeof CASES / sizeof CASES[0]);
    printf("TOTAL: %d run, %d failed\n", nd_test_total_run, nd_test_total_fail);
    return fail ? 1 : 0;
}
