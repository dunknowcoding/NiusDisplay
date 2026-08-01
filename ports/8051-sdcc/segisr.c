/*
 * Segment tube driven from a TIMER INTERRUPT - the way it should be done.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * segasm.c calls refresh() from the main loop, which works but couples the
 * display to whatever else the loop does. Anything that blocks -- a slow
 * sensor read, a delay, a busy-wait on a UART -- freezes the display on one
 * digit at four times its normal brightness. That is the single most common
 * complaint about multiplexed displays and it is entirely a software problem.
 *
 * Driving refresh() from a timer removes the coupling completely. The main
 * loop can block for as long as it likes and the display keeps scanning.
 *
 * TIMER 0, MODE 2 (8-bit auto-reload) is the right choice here: it reloads
 * itself, so the handler does not have to, which keeps the ISR short and
 * removes the timing jitter that reloading in software introduces.
 *
 * At 12 MHz the machine cycle is 1 us, so a reload of 256-250 = 6 gives an
 * interrupt every 250 us. Four digits then scan at 1 kHz per digit, far above
 * the ~50 Hz where flicker becomes visible.
 *
 * Build:
 *     sdcc -mmcs51 --model-small --std-c99 -I../../src/core -I. \
 *          -c segisr.c -o segisr.rel
 *     sdcc -mmcs51 --model-small --std-c99 -I../../src/core -I. \
 *          -c nd_seg8051.c -o nd_seg8051.rel
 *     sdcc -mmcs51 --model-small segisr.rel nd_seg8051.rel -o segisr.ihx
 *
 * Verify:
 *     <an instruction-level 8051 simulator> segisr.ihx --ns=40000000 --seg
 */

#include "nd_seg8051.h"

__sfr __at (0x88) TCON;
__sfr __at (0x89) TMOD;
__sfr __at (0x8A) TL0;
__sfr __at (0x8C) TH0;
__sfr __at (0xA8) IE;

/*
 * The refresh handler. Kept to a single call on purpose: everything an ISR
 * does is time the main program cannot use, and on an 8051 the interrupt
 * entry alone is already several microseconds.
 *
 * __interrupt(1) is timer 0, vector 0x000B. SDCC generates the register
 * saving; unlike the __naked refresh() itself, nothing here is hand-rolled.
 */
void timer0_isr(void) __interrupt(1)
{
    nd_seg8051_refresh();
}

void main(void)
{
    unsigned int n = 0;
    unsigned int i;

    nd_seg8051_init();

    /* Timer 0, mode 2: 8-bit auto-reload. */
    TMOD = (TMOD & 0xF0) | 0x02;
    TH0 = 6;            /* reload -> overflow every 250 machine cycles */
    TL0 = 6;
    TCON |= 0x10;       /* TR0: start */
    IE = 0x82;          /* EA | ET0 */

    for (;;) {
        nd_seg8051_show_u16((unsigned int)(n++ % 10000), 0);

        /*
         * A deliberately slow main loop. With refresh() called from here this
         * would freeze the display; driven from the timer it does not matter
         * at all, which is the entire point of this example.
         */
        for (i = 0; i < 2000; i++) { }
    }
}
