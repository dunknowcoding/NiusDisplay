/*
 * NiusDisplay - 7-segment tube on a 2 KB 8051, in assembly.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * WHY THIS EXISTS, AND WHEN NOT TO USE IT
 *
 * The portable driver, src/panels/led/nd_seg_direct.c, is the one to reach for
 * on every target with room. It compiles everywhere in the matrix, takes any
 * pin assignment, and on an 8 KB 8051 it costs 2,780 bytes -- perfectly
 * comfortable.
 *
 * It does NOT fit an AT89C2051, which has 2,048 bytes of flash and 128 bytes
 * of internal RAM with no XRAM at all. The gap is not inefficiency in the C:
 * it is that SDCC's large model uses three-byte generic pointers for every
 * struct access, and a configurable-pin driver is nothing but struct accesses.
 *
 * So this version gives up the thing that costs the most -- configurable pins
 * -- and hard-wires the port assignment. That single decision removes the
 * struct, the pointers, and the indexing, which is most of the code size.
 *
 * FIXED WIRING. Not negotiable; changing it means editing the assembly.
 *
 *     P1.0 .. P1.7   segments a, b, c, d, e, f, g, dp
 *     P2.0 .. P2.3   digit commons, leftmost first
 *
 * COMMON CATHODE assumed: a segment lights on P1 HIGH, a digit is selected on
 * P2 LOW. For common anode, invert both -- see the note in refresh().
 *
 * The API deliberately mirrors nd_seg_direct so a sketch can move between
 * them by changing the include and dropping the pin arrays.
 *
 * VERIFIED IN SIMULATION. Running the built image through an instruction-level 8051 simulator executes
 * this assembly instruction by instruction and renders what the glass would
 * show:
 *
 *     <an instruction-level 8051 simulator> segasm.ihx --ns=40000000 --seg
 *
 *     DIGIT    SELECTS       DUTY      REFRESH
 *     0              6      25.7%      200.0 Hz
 *     1              7      26.6%      233.3 Hz
 *     2              7      22.7%      233.3 Hz
 *     3              6      22.7%      200.0 Hz
 *
 * Roughly 25% duty per digit at 200 Hz is a correct four-digit multiplex,
 * well clear of the 50 Hz flicker threshold. Not hardware-verified.
 */

#ifndef ND_SEG8051_H
#define ND_SEG8051_H

#include "nd_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ND_SEG8051_DIGITS 4

/* Idle the port pins. Call once. */
void nd_seg8051_init(void);

/*
 * Light the next digit and return. Call continuously -- from loop(), or
 * better from a timer interrupt.
 *
 * Below roughly 50 Hz per digit the display flickers; for four digits that is
 * one call every 5 ms. If the main loop blocks, the display freezes on one
 * digit at four times its normal brightness, which is the usual explanation
 * for "one digit is much brighter than the others".
 */
void nd_seg8051_refresh(void);

/* Raw segment pattern. Bit 0 is segment a, bit 7 the decimal point. */
void nd_seg8051_set_raw(nd_u8 pos, nd_u8 pattern);

/*
 * Show 0..9999 right-aligned. Returns ND_ERR_PARAM if the value does not fit,
 * rather than displaying its low digits -- a truncated reading looks
 * plausible, which on an instrument is worse than a refusal.
 */
nd_result nd_seg8051_show_u16(nd_u16 value, nd_u8 leading_zeros);

/* Blank every digit without disturbing the pattern buffer. */
void nd_seg8051_blank(void);

#ifdef __cplusplus
}
#endif

#endif /* ND_SEG8051_H */
