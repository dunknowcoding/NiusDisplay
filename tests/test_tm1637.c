/*
 * TM1637 seven-segment: the two-wire protocol, decoded off the pins.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * This device uses no peripheral at all -- the protocol is bit-banged on two
 * GPIOs -- so the tests capture raw pin transitions and decode them back into
 * bytes. That is the only way to check a bit-banged driver against a
 * datasheet, and it catches the two mistakes this part invites: treating it as
 * I2C, and sending MSB first.
 */

#include "nd_test.h"
#include "nd_tm1637.h"

#include <stdio.h>
#include <string.h>

extern nd_recorder nd_stub_rec;
extern nd_u8 nd_stub_ack_low;
extern nd_pin nd_stub_ack_pin;
void nd_stub_reset(void);

#define PIN_CLK  4
#define PIN_DIO  5

static nd_tm1637 dev;

/* =====================================================================
 * Protocol decoder
 * ===================================================================== */

/*
 * Reconstruct the octets a real TM1637 would have latched, by sampling DIO on
 * each rising edge of CLK and assembling LSB first.
 *
 * Deliberately written from the datasheet's description of the bus rather than
 * from the driver, so it can disagree with the driver.
 */
static int decode(nd_u8 *out, int max)
{
    size_t i;
    int clk = 1, dio = 1, bit = 0, n = 0, skip_ack = 0;
    nd_u8 acc = 0;

    for (i = 0; i < nd_stub_rec.count; i++) {
        nd_u8 v;
        int pin, level;
        if (nd_stub_rec.entries[i].kind != ND_REC_GPIO) continue;

        v = nd_stub_rec.entries[i].value;
        pin = v >> 1;
        level = v & 1;

        if (pin == PIN_DIO) {
            /*
             * START and STOP are DIO transitions while CLK is HIGH, and both
             * reset the byte framing. Without this the stop condition's own
             * clock pulse is counted as a data bit and every transaction after
             * the first decodes shifted -- which looks exactly like a driver
             * fault and is not one.
             */
            if (clk && dio && !level) { bit = 0; acc = 0; skip_ack = 0; }  /* START */
            if (clk && !dio && level) { bit = 0; acc = 0; skip_ack = 0; }  /* STOP  */
            dio = level;
            continue;
        }
        if (pin != PIN_CLK) continue;

        if (!clk && level) {          /* rising edge */
            /*
             * A byte is NINE clocks: eight data bits and a ninth on which the
             * chip acknowledges. Counting the ACK as data shifts every
             * subsequent byte by one bit, which is what this decoder did at
             * first -- and the resulting garbage looked like a driver bug
             * rather than a decoder one.
             */
            if (skip_ack) {
                skip_ack = 0;
            } else {
                if (dio) acc = (nd_u8)(acc | (1u << bit));   /* LSB first */
                bit++;
                if (bit == 8) {
                    if (n < max) out[n] = acc;
                    n++;
                    acc = 0;
                    bit = 0;
                    skip_ack = 1;
                }
            }
        }
        clk = level;
    }
    return n;
}

static void bring_up(void)
{
    nd_stub_reset();
    /* A device that acknowledges holds DIO -- and only DIO -- low. */
    nd_stub_ack_pin = PIN_DIO;
    nd_stub_ack_low = 1;
    ND_ASSERT_EQ(nd_tm1637_init(&dev, PIN_CLK, PIN_DIO, 4), ND_OK);
    nd_rec_reset(&nd_stub_rec);
}

/* =====================================================================
 * Segment patterns
 * ===================================================================== */

ND_TEST(digit_patterns_match_the_seven_segment_map)
{
    /* bit 0 = a (top), 1 = b, 2 = c, 3 = d (bottom), 4 = e, 5 = f, 6 = g. */
    ND_ASSERT_EQ(nd_tm1637_digit_segments(0), 0x3F);  /* all but g   */
    ND_ASSERT_EQ(nd_tm1637_digit_segments(1), 0x06);  /* b and c     */
    ND_ASSERT_EQ(nd_tm1637_digit_segments(8), 0x7F);  /* every segment */
    ND_ASSERT_EQ(nd_tm1637_digit_segments(0x0A), 0x77); /* A */
    /* The low nibble is masked, so a caller cannot index past the table. */
    ND_ASSERT_EQ(nd_tm1637_digit_segments(0xF0), 0x3F);
}

/* =====================================================================
 * The wire protocol
 * ===================================================================== */

ND_TEST(data_is_sent_lsb_first_not_msb)
{
    /*
     * The mistake this part invites. I2C is MSB first; the TM1637 is LSB
     * first, so an I2C-derived routine sends every octet bit-reversed and
     * lights a plausible but entirely wrong set of segments.
     *
     * 0x40 (the data command) reversed would be 0x02, so the two are easy to
     * tell apart.
     */
    nd_u8 got[16];
    int n;

    bring_up();
    nd_tm1637_clear(&dev);

    n = decode(got, 16);
    ND_ASSERT_TRUE(n > 0);
    ND_ASSERT_EQ(got[0], 0x40);   /* not 0x02 */
}

ND_TEST(there_is_no_device_address)
{
    /*
     * A transfer starts and immediately sends a COMMAND. An I2C master would
     * put a 7-bit address plus R/W first; here that octet would be read as a
     * command and do something unrelated.
     *
     * The first octet must therefore be a recognisable command, not an
     * address: 0x40 data, 0xC0 address, or 0x88|brightness.
     */
    nd_u8 got[16];
    int n;

    bring_up();
    nd_tm1637_brightness(&dev, 5);

    n = decode(got, 16);
    ND_ASSERT_EQ(n, 1);
    ND_ASSERT_EQ(got[0], 0x8D);   /* 0x88 | 5, sent immediately */
}

ND_TEST(a_write_is_three_transactions_in_the_right_order)
{
    /*
     * Data command, then address plus payload, then display control. The
     * display command must come LAST -- sending it first latches the old
     * contents and the new digits never light.
     */
    nd_u8 got[16];
    int n;

    bring_up();
    {
        nd_u8 segs[4];
        ND_OCTET_SET(segs, 0, 0x3F);   /* 0 */
        ND_OCTET_SET(segs, 1, 0x06);   /* 1 */
        ND_OCTET_SET(segs, 2, 0x5B);   /* 2 */
        ND_OCTET_SET(segs, 3, 0x4F);   /* 3 */
        ND_ASSERT_EQ(nd_tm1637_write_raw(&dev, segs, 4), ND_OK);
    }

    n = decode(got, 16);
    ND_ASSERT_EQ(n, 7);
    ND_ASSERT_EQ(got[0], 0x40);   /* data command, auto-increment */
    ND_ASSERT_EQ(got[1], 0xC0);   /* address command, digit 0     */
    ND_ASSERT_EQ(got[2], 0x3F);
    ND_ASSERT_EQ(got[3], 0x06);
    ND_ASSERT_EQ(got[4], 0x5B);
    ND_ASSERT_EQ(got[5], 0x4F);
    ND_ASSERT_EQ(got[6], 0x8B);   /* display on, brightness 3, LAST */
}

ND_TEST(a_missing_ack_is_reported)
{
    /*
     * No ACK means nothing is listening: wrong pins, no power, or missing
     * pull-ups. Reporting it turns a blank display into a diagnosable error
     * instead of a silent no-op.
     */
    nd_u8 segs[4];
    nd_stub_reset();
    nd_stub_ack_pin = PIN_DIO;
    nd_stub_ack_low = 0;          /* nobody pulls DIO low */
    memset(segs, 0, sizeof segs);

    dev.clk = PIN_CLK; dev.dio = PIN_DIO; dev.digits = 4; dev.brightness = 3;
    ND_ASSERT_EQ(nd_tm1637_write_raw(&dev, segs, 4), ND_ERR_BUS);

    nd_stub_ack_low = 1;          /* restore for later cases */
}

/* =====================================================================
 * Formatting
 * ===================================================================== */

ND_TEST(integers_are_right_aligned)
{
    nd_u8 got[16];
    int n;

    bring_up();
    ND_ASSERT_EQ(nd_tm1637_show_int(&dev, 42, 0, 0), ND_OK);

    n = decode(got, 16);
    ND_ASSERT_EQ(n, 7);
    ND_ASSERT_EQ(got[2], 0x00);                        /* blank */
    ND_ASSERT_EQ(got[3], 0x00);                        /* blank */
    ND_ASSERT_EQ(got[4], nd_tm1637_digit_segments(4));
    ND_ASSERT_EQ(got[5], nd_tm1637_digit_segments(2));
}

ND_TEST(leading_zeros_are_optional)
{
    nd_u8 got[16];
    bring_up();
    nd_tm1637_show_int(&dev, 42, 0, 1);
    decode(got, 16);
    ND_ASSERT_EQ(got[2], nd_tm1637_digit_segments(0));
    ND_ASSERT_EQ(got[3], nd_tm1637_digit_segments(0));
}

ND_TEST(values_that_do_not_fit_are_rejected_not_truncated)
{
    /*
     * Showing the low digits of an out-of-range number turns a range error
     * into a plausible-looking wrong reading, which on an instrument is the
     * worse failure. 12345 does not fit four digits.
     */
    bring_up();
    ND_ASSERT_EQ(nd_tm1637_show_int(&dev, 12345, 0, 0), ND_ERR_PARAM);
    ND_ASSERT_EQ(nd_tm1637_show_int(&dev, 9999, 0, 0), ND_OK);
}

ND_TEST(the_colon_rides_on_digit_1_bit_7)
{
    nd_u8 got[16];
    bring_up();
    nd_tm1637_show_time(&dev, 12, 34, 1);
    decode(got, 16);
    /* got[2..5] are the four digits; digit 1 carries the colon. */
    ND_ASSERT_TRUE((got[3] & 0x80u) != 0);
    ND_ASSERT_TRUE((got[2] & 0x80u) == 0);
}

ND_TEST(time_drops_the_leading_zero_on_hours_but_not_minutes)
{
    /* What a clock does: 09:05 shows as " 9:05". */
    nd_u8 got[16];
    bring_up();
    nd_tm1637_show_time(&dev, 9, 5, 0);
    decode(got, 16);
    ND_ASSERT_EQ(got[2], 0x00);                          /* hours tens blank */
    ND_ASSERT_EQ(got[3], nd_tm1637_digit_segments(9));
    ND_ASSERT_EQ(got[4], nd_tm1637_digit_segments(0));   /* minutes tens kept */
    ND_ASSERT_EQ(got[5], nd_tm1637_digit_segments(5));
}

ND_TEST(brightness_is_clamped_to_seven)
{
    nd_u8 got[16];
    bring_up();
    nd_tm1637_brightness(&dev, 99);
    decode(got, 16);
    ND_ASSERT_EQ(got[0], 0x8F);   /* 0x88 | 7 */
}

ND_TEST(display_off_uses_a_different_command_than_brightness_zero)
{
    /* 0x80 blanks the display; 0x88 with brightness 0 is still lit, only very
       dim. Conflating them makes "off" impossible. */
    nd_u8 got[16];
    bring_up();
    nd_tm1637_display_on(&dev, 0);
    decode(got, 16);
    ND_ASSERT_EQ(got[0], 0x80);
}

ND_TEST(init_rejects_impossible_configurations)
{
    nd_tm1637 d;
    ND_ASSERT_EQ(nd_tm1637_init(&d, ND_PIN_NONE, PIN_DIO, 4), ND_ERR_PARAM);
    ND_ASSERT_EQ(nd_tm1637_init(&d, PIN_CLK, ND_PIN_NONE, 4), ND_ERR_PARAM);
    ND_ASSERT_EQ(nd_tm1637_init(&d, PIN_CLK, PIN_DIO, 0), ND_ERR_PARAM);
    ND_ASSERT_EQ(nd_tm1637_init(&d, PIN_CLK, PIN_DIO, 9), ND_ERR_PARAM);
}


/* =====================================================================
 * The 16-bit path - what makes this driver usable on an 8-bit part
 * ===================================================================== */

ND_TEST(show_i16_matches_show_int_for_values_that_fit)
{
    /*
     * The two entry points must not drift. show_int delegates to show_i16 for
     * anything inside 16 bits, so a divergence would mean the 32-bit fallback
     * had grown its own formatting rules.
     */
    size_t n16, n32;
    nd_u8 first16;

    bring_up();
    ND_ASSERT_EQ(nd_tm1637_show_i16(&dev, 1234, ND_FALSE, ND_FALSE), ND_OK);
    n16 = nd_stub_rec.count;
    first16 = nd_stub_rec.count ? nd_stub_rec.entries[0].value : 0;

    bring_up();
    ND_ASSERT_EQ(nd_tm1637_show_int(&dev, 1234L, ND_FALSE, ND_FALSE), ND_OK);
    n32 = nd_stub_rec.count;

    ND_ASSERT_EQ(n16, n32);
    ND_ASSERT_EQ(first16, nd_stub_rec.entries[0].value);
}

ND_TEST(show_i16_handles_negative_values)
{
    bring_up();
    ND_ASSERT_EQ(nd_tm1637_show_i16(&dev, -12, ND_FALSE, ND_FALSE), ND_OK);
    /* A value needing every digit cannot also carry a sign. */
    ND_ASSERT_EQ(nd_tm1637_show_i16(&dev, -1234, ND_FALSE, ND_FALSE), ND_ERR_PARAM);
}

ND_TEST(show_i16_rejects_values_that_do_not_fit)
{
    /* Truncating would turn a range error into a plausible wrong reading,
       which on an instrument is the worse failure. */
    bring_up();
    ND_ASSERT_EQ(nd_tm1637_show_i16(&dev, 9999, ND_FALSE, ND_FALSE), ND_OK);
    ND_ASSERT_EQ(nd_tm1637_show_i16(&dev, 10000, ND_FALSE, ND_FALSE), ND_ERR_PARAM);
}

ND_TEST(show_int_rejects_past_16_bits_on_a_4_digit_module)
{
    /* Only a 6-digit module can show more than 32767, so the 32-bit path must
       refuse rather than narrow and wrap into a plausible value. */
    bring_up();
    ND_ASSERT_EQ(nd_tm1637_show_int(&dev, 100000L, ND_FALSE, ND_FALSE), ND_ERR_PARAM);
}

static const nd_test_case CASES[] = {
    ND_CASE(show_i16_matches_show_int_for_values_that_fit),
    ND_CASE(show_i16_handles_negative_values),
    ND_CASE(show_i16_rejects_values_that_do_not_fit),
    ND_CASE(show_int_rejects_past_16_bits_on_a_4_digit_module),
    ND_CASE(digit_patterns_match_the_seven_segment_map),
    ND_CASE(data_is_sent_lsb_first_not_msb),
    ND_CASE(there_is_no_device_address),
    ND_CASE(a_write_is_three_transactions_in_the_right_order),
    ND_CASE(a_missing_ack_is_reported),
    ND_CASE(integers_are_right_aligned),
    ND_CASE(leading_zeros_are_optional),
    ND_CASE(values_that_do_not_fit_are_rejected_not_truncated),
    ND_CASE(the_colon_rides_on_digit_1_bit_7),
    ND_CASE(time_drops_the_leading_zero_on_hours_but_not_minutes),
    ND_CASE(brightness_is_clamped_to_seven),
    ND_CASE(display_off_uses_a_different_command_than_brightness_zero),
    ND_CASE(init_rejects_impossible_configurations),
};

int main(void)
{
    int fail = nd_test_run("TM1637", CASES, sizeof CASES / sizeof CASES[0]);
    printf("TOTAL: %d run, %d failed\n", nd_test_total_run, nd_test_total_fail);
    return fail ? 1 : 0;
}
