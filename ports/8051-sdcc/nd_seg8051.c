/*
 * NiusDisplay - 7-segment tube on a 2 KB 8051, in assembly.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * The hot path -- refresh() -- is hand-written 8051 assembly. Everything else
 * is C, because the digit conversion runs a few times per second while
 * refresh() runs hundreds of times and is the only thing whose size and speed
 * genuinely matter.
 *
 * That split is the point. Writing the whole driver in assembly would cost far
 * more maintenance than it saves bytes; writing none of it does not fit.
 */

#include "nd_seg8051.h"

/*
 * SFRs declared here rather than including <8051.h>, so this file builds
 * against any 8051 variant without pulling in a device header that may not
 * match the part. P1 and P2 are at these addresses on every 8051 ever made.
 */
__sfr __at (0x90) P1;
__sfr __at (0xA0) P2;

/* Segment patterns, bit 0 = a .. bit 6 = g. __code keeps them in flash. */
static __code const unsigned char SEGS[10] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

/*
 * __idata rather than the default: on an AT89C2051 there is no XRAM at all,
 * and internal RAM is the only place these can live. Four bytes.
 */
static __idata unsigned char g_pattern[ND_SEG8051_DIGITS];
static __idata unsigned char g_current;

void nd_seg8051_init(void)
{
    unsigned char i;
    for (i = 0; i < ND_SEG8051_DIGITS; i++) g_pattern[i] = 0;
    g_current = 0;

    P1 = 0x00;      /* all segments off (common cathode: LOW is off) */
    P2 |= 0x0F;     /* all digits deselected (HIGH is deselected)    */
}

void nd_seg8051_set_raw(nd_u8 pos, nd_u8 pattern)
{
    if (pos < ND_SEG8051_DIGITS) g_pattern[pos] = pattern;
}

void nd_seg8051_blank(void)
{
    P2 |= 0x0F;
    P1 = 0x00;
}

/*
 * The hot path, in assembly.
 *
 * Roughly 30 bytes against several hundred for the equivalent C, because the
 * C version indexes a struct through SDCC's three-byte generic pointers while
 * this addresses two fixed ports and a four-byte __idata array through R0.
 *
 * ORDERING MATTERS: the previous digit is deselected BEFORE the segment lines
 * change. The other order leaves the old digit lit while the new pattern
 * appears, which is exactly the faint ghosting seen between digits on
 * multiplexed displays.
 *
 * For a COMMON ANODE tube, invert both: `cpl a` before writing P1, and swap
 * the setb/clr on the digit line.
 */
void nd_seg8051_refresh(void) __naked
{
    __asm
        ; --- save what we clobber --------------------------------------
        ; __naked means SDCC generates NO prologue, so nothing is saved for
        ; us. This routine uses ACC, PSW (via the arithmetic), R0 and R1, and
        ; the C caller may well have live values in all of them. Not saving
        ; them worked only by luck: the current caller happens not to hold
        ; anything across the call, and a different caller -- or a timer ISR
        ; invoking this, which is the recommended way to drive it -- would
        ; corrupt silently.
        ;
        ; Eight bytes and a handful of cycles for correctness that does not
        ; depend on what the caller happens to be doing.
        push    acc
        push    psw
        push    ar0
        push    ar1

        ; --- deselect every digit first: no ghosting -------------------
        mov     a, _P2
        orl     a, #0x0F
        mov     _P2, a

        ; --- advance the digit counter, wrapping at 4 ------------------
        mov     r0, #_g_current
        mov     a, @r0
        inc     a
        anl     a, #0x03            ; & 3 is free where % 4 is a divide
        mov     @r0, a

        ; --- fetch the pattern for this digit --------------------------
        add     a, #_g_pattern
        mov     r0, a
        mov     a, @r0
        mov     _P1, a              ; segments out

        ; --- select the digit: clear its bit in P2 --------------------
        mov     r0, #_g_current
        mov     a, @r0
        mov     r1, a
        mov     a, #0xFE            ; 1111 1110
        inc     r1
        sjmp    rot_test
    rot_loop:
        rl      a                   ; rotate the zero into position
    rot_test:
        djnz    r1, rot_loop

        anl     _P2, a              ; drive the selected common low

        ; --- restore, in reverse order ---------------------------------
        pop     ar1
        pop     ar0
        pop     psw
        pop     acc
        ret
    __endasm;
}

nd_result nd_seg8051_show_u16(nd_u16 value, nd_u8 leading_zeros)
{
    nd_u8 i;
    nd_u16 v = value;

    for (i = 0; i < ND_SEG8051_DIGITS; i++) g_pattern[i] = 0;

    /*
     * 16-bit divide is a called routine on the 8051 but a short one, and this
     * runs a few times per second rather than hundreds. Assembly here would
     * buy nothing measurable.
     */
    for (i = 0; i < ND_SEG8051_DIGITS; i++) {
        nd_u8 pos = (nd_u8)(ND_SEG8051_DIGITS - 1 - i);
        if (v == 0 && i > 0 && !leading_zeros) break;
        g_pattern[pos] = SEGS[v % 10];
        v /= 10;
    }

    /* Refuse rather than show the low digits of an out-of-range value. */
    if (v != 0) return ND_ERR_PARAM;
    return ND_OK;
}
