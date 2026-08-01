/*
 * Arduino.h - the 8051 core.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * This is a REAL Arduino core: .ino files compile, Print works, and the IDE
 * drives it. What makes that possible is that the Arduino builder has no GCC
 * requirement -- recipe.* entries in platform.txt are arbitrary command
 * templates -- so IAR's icc8051 can sit underneath.
 *
 * WHAT IS DELIBERATELY ABSENT, and why saying so matters more than the
 * feature would:
 *
 *   No floating point in Print. A software float library on an 8051 is larger
 *   than most complete sketches. print(1.5) does not compile rather than
 *   silently costing 4 KB.
 *
 *   No String by default. It works -- malloc and free are available in the
 *   large data model -- but a heap on a part with 256 bytes of internal RAM
 *   fragments quickly. Include WString.h if you want it and accept that.
 *
 *   No interrupts(), attachInterrupt(), analogRead() or PWM yet. The 8051 has
 *   no ADC and no standard PWM; those belong to a specific derivative, not to
 *   the family.
 */

#ifndef Arduino_h
#define Arduino_h

#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

#define HIGH 1
#define LOW  0

#define INPUT        0
#define OUTPUT       1
#define INPUT_PULLUP 2

#define PI 3.1415926535897932384626433832795

typedef unsigned char  boolean;
typedef unsigned char  byte;
typedef unsigned int   word;

#ifndef true
#define true  1
#define false 0
#endif

void pinMode(unsigned char pin, unsigned char mode);
void digitalWrite(unsigned char pin, unsigned char value);
int  digitalRead(unsigned char pin);

void delay(unsigned int ms);
void delayMicroseconds(unsigned int us);
unsigned long millis(void);
unsigned long micros(void);

void init(void);

#ifdef __cplusplus
}

#include "Print.h"

/*
 * Integer only. Arduino's map() promotes to long and so does this; a float
 * version would drag in the software float library through the back door.
 */
long map(long x, long in_min, long in_max, long out_min, long out_max);

#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define abs(x)    ((x) > 0 ? (x) : -(x))
#define constrain(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

void setup(void);
void loop(void);

#endif /* __cplusplus */

#include "pins_arduino.h"

#endif /* Arduino_h */
