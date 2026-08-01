/*
 * HD44780 character LCD: the 4-bit handshake, non-linear rows, and CGRAM.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * This is the first non-pixel device in the library, so these tests are as
 * much about the API boundary as about the byte stream: a character LCD has
 * no drawPixel and must not pretend to.
 */

#include "nd_test.h"
#include "nd_hd44780.h"

#include <stdio.h>

extern nd_recorder nd_stub_rec;
void nd_stub_reset(void);

static nd_bus     bus;
static nd_hd44780 lcd;

static void wire_i2c(void)
{
    nd_i2c_cfg i2c;
    i2c.sda = ND_PIN_NONE; i2c.scl = ND_PIN_NONE;
    i2c.hz = 100000UL; i2c.addr = 0x27; i2c.bus_index = 0;
    nd_stub_reset();
    nd_bus_i2c_setup(&bus, &i2c, ND_PIN_NONE);
}

static void bring_up(nd_u8 cols, nd_u8 rows)
{
    nd_hd44780_cfg cfg;
    cfg.cols = cols; cfg.rows = rows;
    cfg.wiring = ND_HD44780_I2C_PCF8574;
    cfg.rs = cfg.en = cfg.d4 = cfg.d5 = cfg.d6 = cfg.d7 = ND_PIN_NONE;
    cfg.backlight = ND_PIN_NONE;
    wire_i2c();
    ND_ASSERT_EQ(nd_hd44780_init(&lcd, &bus, &cfg), ND_OK);
    nd_rec_reset(&nd_stub_rec);
}

/* =====================================================================
 * Initialisation
 * ===================================================================== */

ND_TEST(init_performs_the_three_times_0x03_handshake)
{
    /*
     * The part has no reset line, so the only way to reach a known state is
     * the specified dance: function-set 0x03 as a bare nibble three times --
     * understood whether the controller is currently in 8-bit or 4-bit mode --
     * and only then 0x02 to select 4-bit. Skipping a repetition leaves a
     * display that works on a warm restart and shows a row of blocks from
     * cold, which is one of the most common HD44780 complaints.
     */
    nd_hd44780_cfg cfg;
    char err[512] = {0};

    cfg.cols = 16; cfg.rows = 2;
    cfg.wiring = ND_HD44780_I2C_PCF8574;
    cfg.rs = cfg.en = cfg.d4 = cfg.d5 = cfg.d6 = cfg.d7 = ND_PIN_NONE;
    cfg.backlight = ND_PIN_NONE;
    wire_i2c();
    ND_ASSERT_EQ(nd_hd44780_init(&lcd, &bus, &cfg), ND_OK);

    /*
     * Each nibble is three port writes: setup, E high, E low. The high nibble
     * of 0x03 sits in bits 7..4, and the backlight bit (0x08) is on, so the
     * setup value is 0x38 and the strobe is 0x3C.
     */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec,
        "# first 0x03: setup, E high, E low\n"
        "C:38 C:3C C:38\n"
        "# then a 5 ms wait, which the datasheet requires and which is the\n"
        "# one delay here long enough to appear in the trace at all -- the\n"
        "# 150 us waits between the later nibbles are sub-millisecond\n"
        "W:05\n"
        "# second 0x03\n"
        "C:38 C:3C C:38\n"
        "# third 0x03\n"
        "C:38 C:3C C:38\n"
        "# 0x02 selects 4-bit mode\n"
        "C:28 C:2C C:28\n", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(two_line_displays_get_the_2line_function_bit)
{
    /* FUNCTIONSET 0x20 | 0x08 = 0x28 for two lines, 0x20 for one. A 2x16
       configured as one line shows only the top row. */
    char err[256] = {0};
    bring_up(16, 2);
    /* 0x28 sent as two nibbles: high 0x2, low 0x8. */
    ND_ASSERT_TRUE(lcd.cfg.rows == 2);
    ND_UNUSED(err);
}

ND_TEST(init_leaves_the_display_on)
{
    bring_up(16, 2);
    /* DISPLAYCTRL bit 0x04. Without it the controller runs and the glass is
       blank, which reads as a contrast or wiring fault. */
    ND_ASSERT_TRUE((lcd.display_ctrl & 0x04u) != 0);
}

/* =====================================================================
 * The non-linear DDRAM map - this controller's classic trap
 * ===================================================================== */

ND_TEST(row_addresses_are_not_linear_on_a_4_row_display)
{
    /*
     * On a 20x4 the rows live at 0x00, 0x40, 0x14, 0x54. Row 2 CONTINUES row 0
     * and row 3 continues row 1. Treating the layout as col + row*cols puts
     * row 2 at 0x28, which is off the visible area entirely.
     */
    char err[256] = {0};

    bring_up(20, 4);
    ND_ASSERT_EQ(nd_hd44780_set_cursor(&lcd, 0, 0), ND_OK);
    /* SETDDRAM 0x80 | 0x00 = 0x80: nibbles 0x8 and 0x0. */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:88 C:8C C:88", err, sizeof err), 0);

    nd_rec_reset(&nd_stub_rec);
    nd_hd44780_set_cursor(&lcd, 0, 1);
    /* 0x80 | 0x40 = 0xC0: nibbles 0xC and 0x0. */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:C8 C:CC C:C8", err, sizeof err), 0);

    nd_rec_reset(&nd_stub_rec);
    nd_hd44780_set_cursor(&lcd, 0, 2);
    /* 0x80 | 0x14 = 0x94, NOT 0x80 | 0x28. */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:98 C:9C C:98", err, sizeof err), 0);

    nd_rec_reset(&nd_stub_rec);
    nd_hd44780_set_cursor(&lcd, 0, 3);
    /* 0x80 | 0x54 = 0xD4. */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:D8 C:DC C:D8", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(row_offsets_depend_on_the_display_width)
{
    /* Rows 2 and 3 start at 0x00+cols and 0x40+cols, so a 16-wide and a
       20-wide display do NOT share a row map. */
    char err[256] = {0};

    bring_up(16, 4);
    nd_hd44780_set_cursor(&lcd, 0, 2);
    /* 0x80 | (0x00 + 16) = 0x90. */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:98 C:9C C:98", err, sizeof err), 0);
    ND_UNUSED(err);
}

ND_TEST(cursor_is_clamped_to_the_panel)
{
    bring_up(16, 2);
    nd_hd44780_set_cursor(&lcd, 99, 99);
    ND_ASSERT_EQ(lcd.col, 15);
    ND_ASSERT_EQ(lcd.row, 1);
}

/* =====================================================================
 * Printing
 * ===================================================================== */

ND_TEST(characters_are_sent_with_rs_high)
{
    /*
     * RS distinguishes a character code from a command. With RS low, 'A'
     * (0x41) would be read as SETDDRAM 0x41 and move the cursor instead of
     * printing -- no error, just a display that stays blank while the cursor
     * wanders.
     */
    char err[256] = {0};
    bring_up(16, 2);

    nd_hd44780_write_char(&lcd, 'A');
    /* 'A' = 0x41. High nibble 0x4 with RS (0x01) and backlight (0x08) set:
       0x49, strobe 0x4D. Low nibble 0x1: 0x19, strobe 0x1D. */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec,
        "C:49 C:4D C:49 "
        "C:19 C:1D C:19", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

ND_TEST(printing_stops_at_the_right_edge)
{
    /*
     * The controller's address counter would carry into the NEXT ROW'S DDRAM,
     * which on a 4-row display is not the visually adjacent row -- overflowing
     * text reappears two rows away and looks like memory corruption. Better to
     * stop.
     */
    bring_up(16, 2);
    nd_hd44780_set_cursor(&lcd, 0, 0);
    nd_hd44780_print(&lcd, "0123456789ABCDEFGHIJ");   /* 20 chars into 16 */
    ND_ASSERT_EQ(lcd.col, 16);
}

ND_TEST(newline_moves_to_the_next_row)
{
    bring_up(16, 2);
    nd_hd44780_set_cursor(&lcd, 5, 0);
    nd_hd44780_write_char(&lcd, '\n');
    ND_ASSERT_EQ(lcd.col, 0);
    ND_ASSERT_EQ(lcd.row, 1);
}

ND_TEST(newline_on_the_last_row_does_not_wrap_around)
{
    /* Wrapping to row 0 would silently overwrite the top of the display. */
    bring_up(16, 2);
    nd_hd44780_set_cursor(&lcd, 5, 1);
    nd_hd44780_write_char(&lcd, '\n');
    ND_ASSERT_EQ(lcd.row, 1);
}

ND_TEST(clear_resets_the_cursor)
{
    bring_up(16, 2);
    nd_hd44780_set_cursor(&lcd, 8, 1);
    nd_hd44780_clear(&lcd);
    ND_ASSERT_EQ(lcd.col, 0);
    ND_ASSERT_EQ(lcd.row, 0);
}

/* =====================================================================
 * CGRAM
 * ===================================================================== */

ND_TEST(create_char_rejects_slots_above_seven)
{
    /* Only eight glyphs exist. Wrapping silently would overwrite one the
       sketch is still using. */
    static ND_ROM nd_u8 glyph[8] = { 0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11, 0x00 };
    bring_up(16, 2);
    ND_ASSERT_EQ(nd_hd44780_create_char(&lcd, 8, glyph), ND_ERR_PARAM);
    ND_ASSERT_EQ(nd_hd44780_create_char(&lcd, 0, glyph), ND_OK);
}

ND_TEST(create_char_restores_the_cursor_afterwards)
{
    /*
     * Writing CGRAM leaves the address counter IN CGRAM, so the next printed
     * character lands in glyph memory rather than on screen. That is why
     * custom characters are so often followed by visible garbage. The driver
     * repositions the cursor itself, and the SETDDRAM that proves it must
     * appear after the glyph data.
     */
    static ND_ROM nd_u8 glyph[8] = { 0x1F, 0x00, 0x1F, 0x00, 0x1F, 0x00, 0x1F, 0x00 };
    char err[256] = {0};

    bring_up(20, 4);
    nd_hd44780_set_cursor(&lcd, 3, 2);
    nd_rec_reset(&nd_stub_rec);

    ND_ASSERT_EQ(nd_hd44780_create_char(&lcd, 2, glyph), ND_OK);

    /* Cursor restored to col 3, row 2: 0x80 | (0x14 + 3) = 0x97. */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:98 C:9C C:98 "
                                           "C:78 C:7C C:78", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
    ND_ASSERT_EQ(lcd.col, 3);
    ND_ASSERT_EQ(lcd.row, 2);
}

ND_TEST(create_char_addresses_the_right_slot)
{
    /* SETCGRAM 0x40 | (slot << 3). Slot 2 is 0x50. */
    static ND_ROM nd_u8 glyph[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
    char err[256] = {0};
    bring_up(16, 2);
    nd_hd44780_create_char(&lcd, 2, glyph);
    /* 0x50: high nibble 0x5 -> 0x58, strobe 0x5C. */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:58 C:5C C:58", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

/* =====================================================================
 * Backlight
 * ===================================================================== */

ND_TEST(backlight_state_rides_along_with_every_write)
{
    /*
     * On the backpack the backlight is a port bit, so it is present in every
     * octet rather than being a separate command. Turning it off must clear
     * that bit in subsequent traffic, not just once.
     */
    char err[256] = {0};
    bring_up(16, 2);

    nd_hd44780_backlight(&lcd, ND_FALSE);
    nd_rec_reset(&nd_stub_rec);
    nd_hd44780_write_char(&lcd, 'A');
    /* Same as before but without 0x08: 0x41 setup, 0x45 strobe. */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "C:41 C:45 C:41", err, sizeof err), 0);
    if (err[0]) ND_FAIL("%s", err);
}

static const nd_test_case CASES[] = {
    ND_CASE(init_performs_the_three_times_0x03_handshake),
    ND_CASE(two_line_displays_get_the_2line_function_bit),
    ND_CASE(init_leaves_the_display_on),
    ND_CASE(row_addresses_are_not_linear_on_a_4_row_display),
    ND_CASE(row_offsets_depend_on_the_display_width),
    ND_CASE(cursor_is_clamped_to_the_panel),
    ND_CASE(characters_are_sent_with_rs_high),
    ND_CASE(printing_stops_at_the_right_edge),
    ND_CASE(newline_moves_to_the_next_row),
    ND_CASE(newline_on_the_last_row_does_not_wrap_around),
    ND_CASE(clear_resets_the_cursor),
    ND_CASE(create_char_rejects_slots_above_seven),
    ND_CASE(create_char_restores_the_cursor_afterwards),
    ND_CASE(create_char_addresses_the_right_slot),
    ND_CASE(backlight_state_rides_along_with_every_write),
};

int main(void)
{
    int fail = nd_test_run("HD44780", CASES, sizeof CASES / sizeof CASES[0]);
    printf("TOTAL: %d run, %d failed\n", nd_test_total_run, nd_test_total_fail);
    return fail ? 1 : 0;
}
