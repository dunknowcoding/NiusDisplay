/*
 * NiusDisplay - Titan Micro TM1637 seven-segment display.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * The four-digit clock display sold on every marketplace, usually with a
 * colon between the middle pair.
 *
 * IT IS NOT I2C, despite having exactly the pins of one and being described
 * as I2C by most sellers. The protocol is Titan Micro's own two-wire scheme:
 *
 *   - There is NO device address. A transfer starts and immediately sends a
 *     command; putting an address byte first, as an I2C master would, is read
 *     as a command and does something unrelated.
 *   - Data is LSB FIRST, where I2C is MSB first.
 *   - The chip ACKs by pulling DIO low during the ninth clock, but it does not
 *     participate in arbitration and has no clock stretching.
 *
 * So it cannot share a hardware I2C peripheral and is bit-banged on two GPIOs.
 * Trying to drive it with Wire is the single most common TM1637 mistake.
 *
 * DIGITS ARE NOT PIXELS, so like the character LCD this has no drawing API.
 * Seven segments per digit cannot render arbitrary shapes, and pretending
 * otherwise would mean drawRect() compiling and doing nothing.
 */

#ifndef ND_TM1637_H
#define ND_TM1637_H

#include "../../core/nd_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    nd_pin clk;
    nd_pin dio;
    nd_u8  digits;      /* 4 on the common clock module, 6 on some others */
    nd_u8  brightness;  /* 0..7 */
} nd_tm1637;

nd_result nd_tm1637_init(nd_tm1637 *d, nd_pin clk, nd_pin dio, nd_u8 digits);

/* 0..7. Below 0 the display is blanked entirely rather than dimmed. */
nd_result nd_tm1637_brightness(nd_tm1637 *d, nd_u8 level);
nd_result nd_tm1637_display_on(nd_tm1637 *d, nd_u8 on);

/* Raw segment octets, one per digit, bit 0 = segment a .. bit 6 = g,
   bit 7 = the colon or decimal point where the module has one. */
nd_result nd_tm1637_write_raw(nd_tm1637 *d, const nd_u8 *segs, nd_u8 count);

nd_result nd_tm1637_clear(nd_tm1637 *d);

/*
 * Show an integer, right-aligned. `colon` lights the separator on modules
 * that have one.
 *
 * Values that do not fit are rejected rather than truncated: silently showing
 * the low digits of a number turns a range error into a plausible-looking
 * wrong reading, which is worse on an instrument than a blank.
 */
/*
 * 16-bit form, and the one to prefer on an 8-bit part. A 4-digit module cannot
 * show more than 9999 and a 6-digit no more than 65535 unsigned, so 32 bits
 * buys nothing here -- while COSTING about 1,600 bytes on an 8051, because
 * SDCC links __divslong, __divulong, __modslong, __modulong and __mullong to
 * do the digit extraction. That is a quarter of the entire flash on an
 * AT89S52.
 */
nd_result nd_tm1637_show_i16(nd_tm1637 *d, nd_i16 value, nd_u8 colon,
                             nd_u8 leading_zeros);

/*
 * 32-bit form, for 6-digit modules showing values past 65535 and for hosts
 * where the code size is irrelevant.
 *
 * Compiled out when ND_TM1637_INT32 is 0, which ND_TINY sets, so a small
 * target never pays for the 32-bit runtime it cannot use.
 */
#ifndef ND_TM1637_INT32
#  define ND_TM1637_INT32 (!ND_TINY)
#endif

#if ND_TM1637_INT32
nd_result nd_tm1637_show_int(nd_tm1637 *d, nd_i32 value, nd_u8 colon,
                             nd_u8 leading_zeros);
#endif

/* Hours and minutes with the colon, the module's usual purpose. */
nd_result nd_tm1637_show_time(nd_tm1637 *d, nd_u8 hh, nd_u8 mm, nd_u8 colon);

/* Segment pattern for a hex digit 0..15, for callers assembling their own. */
nd_u8 nd_tm1637_digit_segments(nd_u8 value);

#ifdef __cplusplus
}
#endif

#endif /* ND_TM1637_H */
