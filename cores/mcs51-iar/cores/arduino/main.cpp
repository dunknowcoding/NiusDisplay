/*
 * main - the entry point every Arduino sketch links against.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 */

#include "Arduino.h"

long map(long x, long in_min, long in_max, long out_min, long out_max)
{
    long span = in_max - in_min;
    /* Arduino's own map() divides by zero here. Returning the low end of the
       output range is defined, and is the least surprising answer since every
       input maps to the same point anyway. */
    if (span == 0) return out_min;
    return (x - in_min) * (out_max - out_min) / span + out_min;
}

int main(void)
{
    init();
    setup();
    for (;;) loop();
}
