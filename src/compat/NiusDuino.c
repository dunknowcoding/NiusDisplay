/*
 * NiusDuino - Arduino-shaped C for targets with no C++ compiler.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 */

#include "NiusDuino.h"

/*
 * map() is 32-bit because Arduino's is, and on an 8051 that costs roughly a
 * kilobyte: SDCC links __divslong and __mullong to do it, and links them even
 * when the sketch never calls map(), because it eliminates dead code per
 * MODULE rather than per function.
 *
 * ND_TINY therefore drops it. A sketch that wants scaling on a 2 KB part can
 * write the two multiplications it actually needs in 16-bit arithmetic.
 */
#if ND_ENABLE_MAP
nd_i32 map(nd_i32 x, nd_i32 in_min, nd_i32 in_max,
           nd_i32 out_min, nd_i32 out_max)
{
    nd_i32 in_span = in_max - in_min;

    /*
     * A zero input span would divide by zero. Arduino's own map() does
     * exactly that and faults; returning the low end of the output range is
     * both defined and the least surprising answer, since every input maps to
     * the same point anyway.
     */
    if (in_span == 0) return out_min;

    /*
     * Integer throughout. Promoting to float here would pull a software
     * floating-point library into every program that calls map(), which on a
     * PIC16 is larger than most of the sketches this exists to serve.
     */
    return (x - in_min) * (out_max - out_min) / in_span + out_min;
}
#endif /* ND_ENABLE_MAP */

void nd_duino_setup(void) { setup(); }
void nd_duino_loop(void)  { loop(); }

#ifdef ND_NIUSDUINO_MAIN
int main(void)
{
    setup();
    for (;;) loop();
    /* Not reached. Some compilers warn without it; SDCC warns with it, so it
       is deliberately absent rather than commented out:
       return 0; */
}
#endif
