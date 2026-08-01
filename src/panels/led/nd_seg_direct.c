/*
 * NiusDisplay - directly driven 7-segment tubes.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 */

#include "nd_seg_direct.h"

/*
 * Segment patterns, bit 0 = a through bit 6 = g. Bit 7 is the decimal point
 * and is never set here.
 *
 * In ND_ROM so it stays in flash. Sixteen bytes matters on a part with 128
 * bytes of RAM.
 */
static ND_ROM nd_u8 SEG_DIGITS[16] = {
    0x3F, /* 0 */  0x06, /* 1 */  0x5B, /* 2 */  0x4F, /* 3 */
    0x66, /* 4 */  0x6D, /* 5 */  0x7D, /* 6 */  0x07, /* 7 */
    0x7F, /* 8 */  0x6F, /* 9 */  0x77, /* A */  0x7C, /* b */
    0x39, /* C */  0x5E, /* d */  0x79, /* E */  0x71  /* F */
};

#define SEG_MINUS 0x40      /* segment g alone */
#define SEG_DP    0x80

nd_u8 nd_seg_direct_digit(nd_u8 value)
{
    return ND_ROM_U8(&SEG_DIGITS[value & 0x0Fu]);
}

nd_result nd_seg_direct_init(nd_seg_direct *d,
                             const nd_pin *segs,
                             const nd_pin *digits, nd_u8 num_digits,
                             nd_u8 common_anode)
{
    nd_u8 i;

    if (!d || !segs || !digits) return ND_ERR_PARAM;
    if (num_digits == 0 || num_digits > ND_SEG_MAX_DIGITS) return ND_ERR_PARAM;

    d->num_digits = num_digits;
    d->common_anode = common_anode ? 1u : 0u;
    d->current = 0;

    for (i = 0; i < 8; i++) {
        d->seg[i] = segs[i];
        if (segs[i] != ND_PIN_NONE) {
            nd_hal_gpio_config(segs[i], ND_PIN_OUTPUT);
            /* Segments idle OFF. On common anode that is HIGH. */
            nd_hal_gpio_write(segs[i], d->common_anode ? ND_HIGH : ND_LOW);
        }
    }

    for (i = 0; i < num_digits; i++) {
        d->digit[i] = digits[i];
        d->pattern[i] = 0;
        if (digits[i] != ND_PIN_NONE) {
            nd_hal_gpio_config(digits[i], ND_PIN_OUTPUT);
            /* Digits idle DESELECTED. On common anode that is LOW. */
            nd_hal_gpio_write(digits[i], d->common_anode ? ND_LOW : ND_HIGH);
        }
    }
    for (; i < ND_SEG_MAX_DIGITS; i++) {
        d->digit[i] = ND_PIN_NONE;
        d->pattern[i] = 0;
    }

    return ND_OK;
}

void nd_seg_direct_refresh(nd_seg_direct *d)
{
    nd_u8 i, pat;
    nd_u8 prev;

    if (!d || d->num_digits == 0) return;

    /*
     * Deselect the previous digit BEFORE changing the segment lines.
     *
     * Doing it the other way round leaves the old digit selected for the
     * moment the new pattern appears, so a fragment of the next digit shows
     * on the previous one. That is the cause of the faint "ghosting" between
     * digits on multiplexed displays, and it is entirely a software ordering
     * problem.
     */
    prev = d->current;
    if (d->digit[prev] != ND_PIN_NONE)
        nd_hal_gpio_write(d->digit[prev], d->common_anode ? ND_LOW : ND_HIGH);

    d->current = (nd_u8)((d->current + 1u) % d->num_digits);
    pat = d->pattern[d->current];

    for (i = 0; i < 8; i++) {
        if (d->seg[i] == ND_PIN_NONE) continue;
        {
            nd_u8 on = (nd_u8)((pat >> i) & 1u);
            /* Common anode sinks through the segment pin, so ON is LOW. */
            nd_hal_gpio_write(d->seg[i],
                              d->common_anode ? (on ? ND_LOW : ND_HIGH)
                                              : (on ? ND_HIGH : ND_LOW));
        }
    }

    if (d->digit[d->current] != ND_PIN_NONE)
        nd_hal_gpio_write(d->digit[d->current],
                          d->common_anode ? ND_HIGH : ND_LOW);
}

void nd_seg_direct_blank(nd_seg_direct *d)
{
    nd_u8 i;
    if (!d) return;
    for (i = 0; i < d->num_digits; i++)
        if (d->digit[i] != ND_PIN_NONE)
            nd_hal_gpio_write(d->digit[i], d->common_anode ? ND_LOW : ND_HIGH);
}

void nd_seg_direct_set_raw(nd_seg_direct *d, nd_u8 pos, nd_u8 segments)
{
    if (!d || pos >= d->num_digits) return;
    d->pattern[pos] = segments;
}

void nd_seg_direct_set_dp(nd_seg_direct *d, nd_u8 pos, nd_u8 on)
{
    if (!d || pos >= d->num_digits) return;
    if (on) d->pattern[pos] |= SEG_DP;
    else    d->pattern[pos] = (nd_u8)(d->pattern[pos] & (nd_u8)~SEG_DP);
}

nd_result nd_seg_direct_show_u16(nd_seg_direct *d, nd_u16 value,
                                 nd_u8 leading_zeros)
{
    nd_u8 i;
    nd_u16 v = value;

    if (!d) return ND_ERR_PARAM;

    for (i = 0; i < d->num_digits; i++) d->pattern[i] = 0;

    /* 16-bit divide and modulo are inline on every target in the matrix; the
       32-bit forms are called routines larger than this whole file. */
    for (i = 0; i < d->num_digits; i++) {
        nd_u8 pos = (nd_u8)(d->num_digits - 1u - i);
        if (v == 0 && i > 0 && !leading_zeros) break;
        d->pattern[pos] = nd_seg_direct_digit((nd_u8)(v % 10u));
        v /= 10u;
    }

    /* Refuse rather than show the low digits of an out-of-range value: a
       truncated reading looks plausible, which on an instrument is worse
       than a blank. */
    if (v != 0) return ND_ERR_PARAM;
    return ND_OK;
}

nd_result nd_seg_direct_show_i16(nd_seg_direct *d, nd_i16 value,
                                 nd_u8 leading_zeros)
{
    nd_u8 i;
    nd_u16 v;

    if (!d) return ND_ERR_PARAM;
    if (value >= 0) return nd_seg_direct_show_u16(d, (nd_u16)value, leading_zeros);

    v = (nd_u16)(-value);
    for (i = 0; i < d->num_digits; i++) d->pattern[i] = 0;

    for (i = 0; i < d->num_digits; i++) {
        nd_u8 pos = (nd_u8)(d->num_digits - 1u - i);
        if (v == 0 && i > 0 && !leading_zeros) break;
        d->pattern[pos] = nd_seg_direct_digit((nd_u8)(v % 10u));
        v /= 10u;
    }
    if (v != 0) return ND_ERR_PARAM;

    /* The sign needs a position of its own; if the magnitude used them all
       there is nowhere to put it. */
    if (i >= d->num_digits) return ND_ERR_PARAM;
    d->pattern[d->num_digits - 1u - i] = SEG_MINUS;
    return ND_OK;
}
