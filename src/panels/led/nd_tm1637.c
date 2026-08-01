/*
 * NiusDisplay - Titan Micro TM1637 seven-segment display.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Protocol and timing from the Titan Micro TM1637 datasheet v2.6.
 */

#include "nd_tm1637.h"

#define TM_CMD_DATA     0x40    /* write to display, auto address increment */
#define TM_CMD_ADDR     0xC0    /* | digit index                            */
#define TM_CMD_DISPLAY  0x88    /* | brightness, display on                 */
#define TM_CMD_DISPLAY_OFF 0x80

/*
 * Segment patterns for 0..F.
 *
 *      bit 0 = a (top)      bit 3 = d (bottom)    bit 6 = g (middle)
 *      bit 1 = b (top r)    bit 4 = e (bottom l)  bit 7 = colon / dp
 *      bit 2 = c (bottom r) bit 5 = f (top l)
 */
static ND_ROM nd_u8 DIGITS[16] = {
    0x3F, /* 0 */ 0x06, /* 1 */ 0x5B, /* 2 */ 0x4F, /* 3 */
    0x66, /* 4 */ 0x6D, /* 5 */ 0x7D, /* 6 */ 0x07, /* 7 */
    0x7F, /* 8 */ 0x6F, /* 9 */ 0x77, /* A */ 0x7C, /* b */
    0x39, /* C */ 0x5E, /* d */ 0x79, /* E */ 0x71  /* F */
};

nd_u8 nd_tm1637_digit_segments(nd_u8 value)
{
    return ND_ROM_U8(&DIGITS[value & 0x0Fu]);
}

/* =====================================================================
 * Bit-banged two-wire transport
 * ===================================================================== */

/*
 * Both lines are open-drain with external pull-ups on the module. A line is
 * driven low by making the pin an OUTPUT low, and released by making it an
 * INPUT so the pull-up raises it. Driving high actively would fight the chip
 * during its ACK and can damage both ends.
 */
static void line_low(nd_pin p)
{
    nd_hal_gpio_config(p, ND_PIN_OUTPUT);
    nd_hal_gpio_write(p, ND_LOW);
}

static void line_release(nd_pin p)
{
    nd_hal_gpio_config(p, ND_PIN_INPUT_PULLUP);
}

/* The datasheet's minimum clock period is "typically" 100 kHz-ish; these
   boards are wired with long leads and cheap pull-ups, so a relaxed 5 us
   half-period is used rather than the fastest legal one. */
#define TM_DELAY() nd_hal_delay_us(5)

static void tm_start(nd_tm1637 *d)
{
    line_release(d->clk);
    line_release(d->dio);
    TM_DELAY();
    line_low(d->dio);       /* DIO falls while CLK is high */
    TM_DELAY();
}

static void tm_stop(nd_tm1637 *d)
{
    line_low(d->clk);
    TM_DELAY();
    line_low(d->dio);
    TM_DELAY();
    line_release(d->clk);
    TM_DELAY();
    line_release(d->dio);   /* DIO rises while CLK is high */
    TM_DELAY();
}

/* Returns ND_OK if the chip acknowledged. */
static nd_result tm_write_byte(nd_tm1637 *d, nd_u8 v)
{
    nd_u8 i;
    nd_u8 ack;

    /* LSB FIRST. This is the detail that makes an I2C routine produce
       plausible-looking but entirely wrong segments. */
    for (i = 0; i < 8; i++) {
        line_low(d->clk);
        TM_DELAY();
        if (v & 1u) line_release(d->dio);
        else        line_low(d->dio);
        TM_DELAY();
        line_release(d->clk);
        TM_DELAY();
        v = (nd_u8)(v >> 1);
    }

    /* Ninth clock: the chip pulls DIO low to acknowledge. */
    line_low(d->clk);
    line_release(d->dio);
    TM_DELAY();
    line_release(d->clk);
    TM_DELAY();
    ack = nd_hal_gpio_read(d->dio);
    line_low(d->clk);
    TM_DELAY();

    /*
     * A missing ACK means nothing is listening -- wrong pins, no power, or no
     * pull-ups. Reporting it turns a blank display into a diagnosable error
     * instead of a silent no-op.
     */
    return ack ? ND_ERR_BUS : ND_OK;
}

/* =====================================================================
 * Operations
 * ===================================================================== */

nd_result nd_tm1637_init(nd_tm1637 *d, nd_pin clk, nd_pin dio, nd_u8 digits)
{
    if (!d || clk == ND_PIN_NONE || dio == ND_PIN_NONE) return ND_ERR_PARAM;
    if (digits == 0 || digits > 6) return ND_ERR_PARAM;

    d->clk = clk;
    d->dio = dio;
    d->digits = digits;
    d->brightness = 3;

    line_release(clk);
    line_release(dio);

    return nd_tm1637_clear(d);
}

nd_result nd_tm1637_brightness(nd_tm1637 *d, nd_u8 level)
{
    nd_result r;
    if (!d) return ND_ERR_PARAM;
    if (level > 7) level = 7;
    d->brightness = level;

    tm_start(d);
    r = tm_write_byte(d, (nd_u8)(TM_CMD_DISPLAY | level));
    tm_stop(d);
    return r;
}

nd_result nd_tm1637_display_on(nd_tm1637 *d, nd_u8 on)
{
    nd_result r;
    if (!d) return ND_ERR_PARAM;
    tm_start(d);
    r = tm_write_byte(d, (nd_u8)(on ? (TM_CMD_DISPLAY | d->brightness)
                                    : TM_CMD_DISPLAY_OFF));
    tm_stop(d);
    return r;
}

nd_result nd_tm1637_write_raw(nd_tm1637 *d, const nd_u8 *segs, nd_u8 count)
{
    nd_u8 i;
    nd_result r;

    if (!d || !segs) return ND_ERR_PARAM;
    if (count > d->digits) count = d->digits;

    /*
     * Three separate transfers, which is what the datasheet requires: the
     * data-command and the address-plus-payload are distinct transactions,
     * and the display-control command must come last or the new digits are
     * latched but never lit.
     */
    tm_start(d);
    r = tm_write_byte(d, TM_CMD_DATA);
    tm_stop(d);
    if (r != ND_OK) return r;

    tm_start(d);
    r = tm_write_byte(d, TM_CMD_ADDR);      /* start at digit 0 */
    if (r != ND_OK) { tm_stop(d); return r; }
    for (i = 0; i < count; i++) {
        r = tm_write_byte(d, ND_OCTET_GET(segs, i));
        if (r != ND_OK) { tm_stop(d); return r; }
    }
    tm_stop(d);

    tm_start(d);
    r = tm_write_byte(d, (nd_u8)(TM_CMD_DISPLAY | d->brightness));
    tm_stop(d);
    return r;
}

nd_result nd_tm1637_clear(nd_tm1637 *d)
{
    nd_u8 blank[6];
    nd_u8 i;
    if (!d) return ND_ERR_PARAM;
    for (i = 0; i < sizeof blank; i++) ND_OCTET_SET(blank, i, 0x00);
    return nd_tm1637_write_raw(d, blank, d->digits);
}

nd_result nd_tm1637_show_int(nd_tm1637 *d, nd_i32 value, nd_u8 colon,
                             nd_u8 leading_zeros)
{
    nd_u8 segs[6];
    nd_u8 i;
    nd_u8 negative = 0;
    nd_i32 v;

    if (!d) return ND_ERR_PARAM;

    if (value < 0) { negative = 1; v = -value; }
    else v = value;

    for (i = 0; i < sizeof segs; i++) ND_OCTET_SET(segs, i, 0x00);

    /* Fill from the right. */
    for (i = 0; i < d->digits; i++) {
        nd_u8 pos = (nd_u8)(d->digits - 1 - i);
        if (v == 0 && i > 0 && !leading_zeros) break;
        ND_OCTET_SET(segs, pos, nd_tm1637_digit_segments((nd_u8)(v % 10)));
        v /= 10;
    }

    /*
     * Anything left over does not fit. Rejecting beats truncating: showing the
     * low digits of an out-of-range number turns a range error into a
     * plausible wrong reading, which on an instrument is the worse failure.
     */
    if (v != 0) return ND_ERR_PARAM;

    if (negative) {
        /* The minus sign needs the leftmost digit, so the value must be one
           digit shorter than the display. */
        nd_u8 slot = (nd_u8)(d->digits - i - 1);
        if (i >= d->digits) return ND_ERR_PARAM;
        ND_OCTET_SET(segs, slot, 0x40);     /* segment g alone */
    }

    if (colon && d->digits >= 4) {
        /* On the common clock module the colon hangs off digit 1's bit 7. */
        ND_OCTET_SET(segs, 1, (nd_u8)(ND_OCTET_GET(segs, 1) | 0x80u));
    }

    return nd_tm1637_write_raw(d, segs, d->digits);
}

nd_result nd_tm1637_show_time(nd_tm1637 *d, nd_u8 hh, nd_u8 mm, nd_u8 colon)
{
    nd_u8 segs[6];
    nd_u8 i;

    if (!d) return ND_ERR_PARAM;
    if (d->digits < 4) return ND_ERR_UNSUPPORTED;
    if (hh > 99 || mm > 99) return ND_ERR_PARAM;

    for (i = 0; i < sizeof segs; i++) ND_OCTET_SET(segs, i, 0x00);

    /* Leading zero kept on minutes but not hours, which is what a clock does. */
    ND_OCTET_SET(segs, 0, (nd_u8)(hh >= 10 ? nd_tm1637_digit_segments((nd_u8)(hh / 10)) : 0x00));
    ND_OCTET_SET(segs, 1, nd_tm1637_digit_segments((nd_u8)(hh % 10)));
    ND_OCTET_SET(segs, 2, nd_tm1637_digit_segments((nd_u8)(mm / 10)));
    ND_OCTET_SET(segs, 3, nd_tm1637_digit_segments((nd_u8)(mm % 10)));

    if (colon)
        ND_OCTET_SET(segs, 1, (nd_u8)(ND_OCTET_GET(segs, 1) | 0x80u));

    return nd_tm1637_write_raw(d, segs, 4);
}
