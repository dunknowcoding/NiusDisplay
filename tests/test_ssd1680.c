/*
 * SSD1680 e-paper: BUSY handling, refresh modes, and the things it does
 * differently from every other panel here.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 */

#include "nd_test.h"
#include "nd_ssd1680.h"

#include <stdio.h>
#include <string.h>

extern nd_recorder nd_stub_rec;
void nd_stub_reset(void);

/* The stub reports GPIO reads from its level array, so BUSY is driven by
   writing the pin: LOW means idle, which is what an untouched pin reads. */
#define PIN_BUSY 6
#define PIN_DC   1
#define PIN_RST  2
#define PIN_CS   3

static nd_bus   bus;
static nd_panel panel;

static void wire(void)
{
    nd_spi_cfg spi;
    spi.sck = 10; spi.mosi = 11; spi.miso = ND_PIN_NONE;
    spi.cs = PIN_CS; spi.hz = 4000000UL; spi.mode = ND_SPI_MODE0; spi.bus_index = 0;
    nd_stub_reset();
    nd_bus_spi_setup(&bus, &spi, PIN_DC, PIN_RST, ND_PIN_NONE);
    nd_hal_gpio_write(PIN_BUSY, ND_LOW);       /* idle */
}

static void bring_up(void (*preset)(nd_panel_cfg *))
{
    nd_panel_cfg cfg;
    wire();
    preset(&cfg);
    ND_ASSERT_EQ(nd_ssd1680_init(&panel, &bus, PIN_BUSY, &cfg), ND_OK);
    nd_rec_reset(&nd_stub_rec);
}

/* =====================================================================
 * BUSY
 * ===================================================================== */

ND_TEST(a_stuck_busy_line_times_out_rather_than_hanging)
{
    /*
     * The most important behaviour here. BUSY is held high while the
     * controller works, and a driver that waits without a timeout hangs the
     * sketch forever when the panel is absent or miswired -- with no
     * indication of why. A timeout turns that into a diagnosable error.
     */
    nd_panel_cfg cfg;
    wire();
    nd_hal_gpio_write(PIN_BUSY, ND_HIGH);      /* never releases */
    nd_ssd1680_cfg_200x200(&cfg);
    ND_ASSERT_EQ(nd_ssd1680_init(&panel, &bus, PIN_BUSY, &cfg), ND_ERR_TIMEOUT);
}

ND_TEST(refresh_duration_is_reported)
{
    /* So a caller can show progress instead of appearing frozen for two
       seconds. */
    static nd_u8 fb[200 * 200 / 8];
    memset(fb, 0xFF, sizeof fb);
    bring_up(nd_ssd1680_cfg_200x200);
    ND_ASSERT_EQ(panel.vt->flush(&panel, fb, sizeof fb), ND_OK);
    /* The stub's BUSY is already low, so the wait returns immediately and the
       reported figure is zero -- what matters is that it is reported at all. */
    ND_ASSERT_TRUE(nd_ssd1680_last_refresh_ms(&panel) < 100);
}

/* =====================================================================
 * Refresh modes
 * ===================================================================== */

ND_TEST(full_and_partial_use_different_update_sequences)
{
    /*
     * The whole difference between a two-second flashing refresh and a
     * 0.3-second silent one is this one register value. Sending the full
     * sequence when partial was asked for makes the panel flash on every
     * update, which is usually blamed on the panel.
     */
    static nd_u8 fb[200 * 200 / 8];
    char err[256] = {0};
    memset(fb, 0xFF, sizeof fb);

    bring_up(nd_ssd1680_cfg_200x200);
    nd_ssd1680_set_refresh(&panel, ND_EPD_FULL);
    panel.vt->flush(&panel, fb, sizeof fb);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:22 D:F7", err, sizeof err), 0);

    nd_rec_reset(&nd_stub_rec);
    nd_ssd1680_set_refresh(&panel, ND_EPD_PARTIAL);
    panel.vt->flush(&panel, fb, sizeof fb);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:22 D:FF", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(a_refresh_ends_with_master_activate)
{
    /* Loading RAM changes nothing on its own: without 0x20 the image sits in
       memory and the glass keeps showing whatever it showed before. */
    static nd_u8 fb[200 * 200 / 8];
    char err[256] = {0};
    memset(fb, 0, sizeof fb);

    bring_up(nd_ssd1680_cfg_200x200);
    panel.vt->flush(&panel, fb, sizeof fb);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:22 D:F7 C:20", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

/* =====================================================================
 * Addressing - unlike every other panel here
 * ===================================================================== */

ND_TEST(x_is_addressed_in_groups_of_eight)
{
    /*
     * RAM is 1bpp packed, so the X range register takes x/8. Passing a pixel
     * column addresses eight times too far and puts the image off the panel
     * entirely.
     */
    char err[256] = {0};
    bring_up(nd_ssd1680_cfg_200x200);

    panel.vt->set_window(&panel, 0, 0, 200, 200);
    /* 0..199 pixels is 0..24 in octets. */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:44 D:00 D:18", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(y_coordinates_are_little_endian)
{
    /*
     * Opposite to every TFT controller in this library, which send the high
     * octet first. Getting it backwards addresses row 0x6400 instead of row
     * 100 and the write lands nowhere.
     */
    char err[256] = {0};
    bring_up(nd_ssd1680_cfg_128x296);

    panel.vt->set_window(&panel, 0, 100, 128, 100);
    /* 100 = 0x64, so low octet first: 64 00, then end 199 = 0xC7: C7 00. */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec,
                             "C:45 D:64 D:00 D:C7 D:00", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(the_122_wide_panel_keeps_its_true_width)
{
    /*
     * 122 is not a multiple of eight. RAM is addressed in groups of eight, so
     * each row occupies 16 octets with the last six bits off the glass.
     * Rounding the visible width up to 128 would shift every row.
     */
    nd_panel_cfg cfg;
    nd_ssd1680_cfg_122x250(&cfg);
    ND_ASSERT_EQ(cfg.width, 122);
    ND_ASSERT_EQ(cfg.mem_width, 128);
    ND_ASSERT_EQ(cfg.height, 250);
}

/* =====================================================================
 * Init
 * ===================================================================== */

ND_TEST(init_selects_the_internal_temperature_sensor)
{
    /*
     * E-paper waveforms are strongly temperature-dependent. Left on the
     * external setting with nothing connected, the panel refreshes with the
     * wrong waveform and ghosts badly -- which gets blamed on the panel
     * rather than on one register.
     */
    nd_panel_cfg cfg;
    char err[256] = {0};
    wire();
    nd_ssd1680_cfg_200x200(&cfg);
    nd_ssd1680_init(&panel, &bus, PIN_BUSY, &cfg);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:18 D:80", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(driver_output_carries_the_gate_line_count)
{
    /* Number of gate lines minus one, little-endian. Wrong here and the panel
       drives the wrong number of rows. */
    nd_panel_cfg cfg;
    char err[256] = {0};
    wire();
    nd_ssd1680_cfg_128x296(&cfg);
    nd_ssd1680_init(&panel, &bus, PIN_BUSY, &cfg);
    /* 296 - 1 = 295 = 0x0127. */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec,
                             "C:01 D:27 D:01 D:00", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

/* =====================================================================
 * Sleep
 * ===================================================================== */

ND_TEST(deep_sleep_is_entered_but_cannot_be_left)
{
    /*
     * Waking needs a hardware reset, so there is no wake command to send.
     * Returning an error rather than pretending is what tells a caller it
     * must re-init.
     */
    char err[256] = {0};
    bring_up(nd_ssd1680_cfg_200x200);

    ND_ASSERT_EQ(nd_ssd1680_sleep(&panel), ND_OK);
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:10 D:01", err, sizeof err), 0);

    ND_ASSERT_EQ(panel.vt->set_sleep(&panel, ND_FALSE), ND_ERR_UNSUPPORTED);
}

ND_TEST(rotation_does_not_claim_a_size_the_panel_cannot_produce)
{
    /* Data-entry mode can mirror but not transpose, so quarter turns are
       unachievable and the reported size must not swap. */
    bring_up(nd_ssd1680_cfg_128x296);
    ND_ASSERT_EQ(panel.w, 128);
    panel.vt->set_rotation(&panel, ND_ROT_90);
    ND_ASSERT_EQ(panel.w, 128);       /* NOT 296 */
    ND_ASSERT_EQ(panel.h, 296);
}

static const nd_test_case CASES[] = {
    ND_CASE(a_stuck_busy_line_times_out_rather_than_hanging),
    ND_CASE(refresh_duration_is_reported),
    ND_CASE(full_and_partial_use_different_update_sequences),
    ND_CASE(a_refresh_ends_with_master_activate),
    ND_CASE(x_is_addressed_in_groups_of_eight),
    ND_CASE(y_coordinates_are_little_endian),
    ND_CASE(the_122_wide_panel_keeps_its_true_width),
    ND_CASE(init_selects_the_internal_temperature_sensor),
    ND_CASE(driver_output_carries_the_gate_line_count),
    ND_CASE(deep_sleep_is_entered_but_cannot_be_left),
    ND_CASE(rotation_does_not_claim_a_size_the_panel_cannot_produce),
};

int main(void)
{
    int fail = nd_test_run("SSD1680 e-paper", CASES, sizeof CASES / sizeof CASES[0]);
    printf("TOTAL: %d run, %d failed\n", nd_test_total_run, nd_test_total_fail);
    return fail ? 1 : 0;
}
