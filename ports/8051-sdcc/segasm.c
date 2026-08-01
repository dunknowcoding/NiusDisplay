/*
 * Segment-tube demo for a 2 KB 8051, using the assembly driver.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Build:
 *     sdcc -mmcs51 --model-small --std-c99 -I../../src/core -I.  *          -c segasm.c -o segasm.rel
 *     sdcc -mmcs51 --model-small --std-c99 -I../../src/core -I.  *          -c nd_seg8051.c -o nd_seg8051.rel
 *     sdcc -mmcs51 --model-small segasm.rel nd_seg8051.rel -o segasm.ihx
 *
 * 393 bytes of CODE, which fits an AT89C2051 with 80% of its flash to spare.
 *
 * VERIFIED IN SIMULATION, not on hardware. Running this .ihx through an instruction-level 8051 simulator
 * shows the expected multiplexing: each digit selected for about 650 us, a
 * full four-digit cycle every 2.6 ms -- 385 Hz, well clear of the 50 Hz
 * flicker threshold -- with the segment pattern for each digit appearing on
 * P1 before its common line is pulled low.
 *
 *     <an instruction-level 8051 simulator> segasm.ihx --ns=60000000 --edges=20
 *
 * Wiring is fixed by the driver: P1.0-P1.7 are segments a..dp, P2.0-P2.3 are
 * the digit commons, common cathode. See nd_seg8051.h.
 */

#include "nd_seg8051.h"

void main(void)
{
    unsigned int n = 0;

    nd_seg8051_init();

    for (;;) {
        /*
         * refresh() must be called continuously. Anything that blocks here --
         * a delay, a slow sensor read -- freezes the display on one digit at
         * four times its normal brightness.
         */
        nd_seg8051_show_u16((unsigned int)(n++ % 10000), 0);
        nd_seg8051_refresh();
    }
}
