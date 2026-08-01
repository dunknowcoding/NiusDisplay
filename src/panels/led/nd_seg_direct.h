/*
 * NiusDisplay - directly driven 7-segment tubes.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * A bare segment tube is LEDs and nothing else. There is no controller, no
 * protocol, no bus -- just eight segment pins and one common pin per digit.
 * So this driver needs only nd_hal_gpio_write, which is why it is the
 * smallest thing in the library and the only display driver that fits a 2 KB
 * part.
 *
 * Use this rather than nd_tm1637 when the tube has no driver chip. The TM1637
 * driver is larger because it implements a two-wire protocol with start/stop
 * framing and ACK handling; a bare tube needs none of that.
 *
 * MULTIPLEXING, AND THE ONE THING THAT WILL BITE YOU
 *
 * All digits share the same eight segment lines. Only ONE digit can be lit at
 * a time, so the display works by lighting each in turn fast enough that the
 * eye integrates them. nd_seg_direct_refresh() lights the next digit and
 * returns immediately.
 *
 * That means refresh() MUST be called continuously -- from loop(), or better
 * from a timer interrupt. Consequences worth knowing before wiring anything:
 *
 *   - If your loop() blocks for 100 ms, the display freezes on one digit and
 *     that digit is 4x brighter than it should be. Long delay() calls are the
 *     usual cause of "one digit is much brighter" reports.
 *   - Refreshing slower than about 50 Hz PER DIGIT is visible as flicker. For
 *     four digits that is 200 refresh() calls per second, i.e. one every 5 ms.
 *   - Brightness falls as digits are added, because each is lit only 1/N of
 *     the time. An 8-digit display is half the brightness of a 4-digit one at
 *     the same current.
 *
 * CURRENT LIMITING IS YOUR RESPONSIBILITY. Each segment needs a series
 * resistor. Driving a segment directly from an MCU pin without one damages
 * both the LED and the pin, and no software can prevent it.
 */

#ifndef ND_SEG_DIRECT_H
#define ND_SEG_DIRECT_H

#include "../../core/nd_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef ND_SEG_MAX_DIGITS
#define ND_SEG_MAX_DIGITS 8
#endif

typedef struct {
    /* Segment pins in the order a, b, c, d, e, f, g, dp. */
    nd_pin seg[8];

    /* Common pin per digit, leftmost first. */
    nd_pin digit[ND_SEG_MAX_DIGITS];
    nd_u8  num_digits;

    /*
     * Common anode means the shared pin is the POSITIVE side, so a digit is
     * selected by driving it HIGH and a segment lit by driving it LOW --
     * inverted from common cathode. Getting this wrong lights every segment
     * except the ones you wanted, which is at least unmistakable.
     */
    nd_u8  common_anode;

    /* Segment pattern per digit; bit 0 is segment a, bit 7 the decimal point. */
    nd_u8  pattern[ND_SEG_MAX_DIGITS];

    /* Which digit refresh() will light next. */
    nd_u8  current;
} nd_seg_direct;

/*
 * `segs` is eight pins a..g,dp. `digits` is one common pin per digit.
 * Pass ND_PIN_NONE for a decimal point that is not wired.
 */
nd_result nd_seg_direct_init(nd_seg_direct *d,
                             const nd_pin *segs,
                             const nd_pin *digits, nd_u8 num_digits,
                             nd_u8 common_anode);

/*
 * Light the next digit. Call continuously -- see the multiplexing note above.
 * Deliberately does not delay: the caller decides the refresh rate.
 */
void nd_seg_direct_refresh(nd_seg_direct *d);

/* Turn every segment off without disturbing the pattern buffer. */
void nd_seg_direct_blank(nd_seg_direct *d);

/* Raw segment pattern for one digit position. */
void nd_seg_direct_set_raw(nd_seg_direct *d, nd_u8 pos, nd_u8 segments);

/*
 * Show an unsigned value, right-aligned. 16-bit on purpose: an 8-digit tube
 * cannot show more than 99999999 and a 4-digit no more than 9999, while a
 * 32-bit divide on an 8-bit MCU is a called library routine costing more than
 * this entire driver.
 *
 * Returns ND_ERR_PARAM if the value does not fit, rather than showing its low
 * digits -- a truncated reading looks plausible and is worse than a refusal.
 */
nd_result nd_seg_direct_show_u16(nd_seg_direct *d, nd_u16 value,
                                 nd_u8 leading_zeros);

/* Signed form. The sign consumes a digit position. */
nd_result nd_seg_direct_show_i16(nd_seg_direct *d, nd_i16 value,
                                 nd_u8 leading_zeros);

/* Light the decimal point after `pos`, or clear it. */
void nd_seg_direct_set_dp(nd_seg_direct *d, nd_u8 pos, nd_u8 on);

/* Segment pattern for a hex digit 0..15, for callers building their own. */
nd_u8 nd_seg_direct_digit(nd_u8 value);

#ifdef __cplusplus
}
#endif

#endif /* ND_SEG_DIRECT_H */
