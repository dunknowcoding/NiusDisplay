/*
 * wiring - GPIO and timing for the 8051 core.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Pin numbering is flat, exactly as NiusDisplay's own 8051 port does it:
 * 0..7 are P1.0..P1.7 and 8..15 are P2.0..P2.7. A board with a different
 * arrangement supplies its own pins_arduino.h.
 */

#include "Arduino.h"

/*
 * Classic 8051 ports are quasi-bidirectional: writing 1 both drives high
 * weakly and enables the input path. There is no direction register at all,
 * which is why pinMode does almost nothing here -- and why a port expecting
 * one would be writing to something else entirely.
 */
__sfr __no_init volatile unsigned char P1 @ 0x90;
__sfr __no_init volatile unsigned char P2 @ 0xA0;

#define PORT_OF(p) ((p) >> 3)
#define MASK_OF(p) ((unsigned char)(1u << ((p) & 7)))

static unsigned long g_millis;

void pinMode(unsigned char pin, unsigned char mode)
{
    /* An input needs its latch set high so the pin can be pulled down
       externally. An output needs nothing. */
    if (mode != OUTPUT) digitalWrite(pin, HIGH);
}

void digitalWrite(unsigned char pin, unsigned char value)
{
    unsigned char m = MASK_OF(pin);
    if (PORT_OF(pin) == 0) { if (value) P1 |= m; else P1 &= (unsigned char)~m; }
    else                   { if (value) P2 |= m; else P2 &= (unsigned char)~m; }
}

int digitalRead(unsigned char pin)
{
    unsigned char m = MASK_OF(pin);
    return (PORT_OF(pin) == 0 ? (P1 & m) : (P2 & m)) ? HIGH : LOW;
}

/*
 * Busy-wait timing calibrated for 12 MHz with the classic 12-clock machine
 * cycle, which is what the cheap parts still ship with. A different crystal
 * or a single-cycle core makes every delay wrong by the same factor, and a
 * display init that is short works warm and fails cold.
 */
#ifndef NIUS_8051_LOOPS_PER_US
#define NIUS_8051_LOOPS_PER_US 1
#endif

void delayMicroseconds(unsigned int us)
{
    unsigned int i;
    while (us--) for (i = 0; i < NIUS_8051_LOOPS_PER_US; i++) { }
}

void delay(unsigned int ms)
{
    while (ms--) { delayMicroseconds(1000); g_millis++; }
}

/*
 * Advanced by the delay path rather than a timer interrupt. Honest for a core
 * with no timer configured: a sketch that never delays sees millis() stand
 * still, which is documented rather than surprising. A board variant with a
 * timer should drive g_millis from its ISR.
 */
unsigned long millis(void) { return g_millis; }
unsigned long micros(void) { return g_millis * 1000UL; }

void init(void) { g_millis = 0; }
