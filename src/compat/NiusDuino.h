/*
 * NiusDuino - Arduino-shaped C for targets with no C++ compiler.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * WHY THIS EXISTS
 *
 * Arduino concatenates .ino files into a .cpp, so a sketch is C++ whether the
 * author wanted that or not. Three of this library's targets have no C++
 * compiler at all -- verified, not assumed:
 *
 *     sdcc  --help    no C++ mode whatsoever
 *     XC8                  C only
 *     XC16                 C only
 *
 * So those parts can never run a .ino, and no amount of build tooling changes
 * that. What they CAN run is C that reads like a sketch. This header supplies
 * the Arduino names -- pinMode, digitalWrite, delay, millis -- in pure C99 on
 * top of nd_hal, so the same program shape works everywhere:
 *
 *     #include "NiusDuino.h"
 *     #include "panels/mono/nd_ssd1306.h"
 *
 *     void setup(void) { ... }
 *     void loop(void)  { ... }
 *
 * The NiusDisplay calls in between are identical to the Arduino version. Only
 * the build differs: make instead of the IDE.
 *
 * WHAT THIS IS NOT
 *
 * It is not an Arduino core and does not pretend to be. There is no String,
 * no Print, no Serial, no library manager, and .ino files still will not
 * compile. Claiming otherwise would set up an expectation the toolchain
 * cannot meet.
 *
 * ND_NIUSDUINO_MAIN
 *
 * Define it in exactly one translation unit to get a main() that calls
 * setup() once and loop() forever. Ports that need their own main -- one
 * under an RTOS, or one that must configure clocks first -- simply leave it
 * undefined and call nd_duino_setup()/nd_duino_loop() themselves.
 */

#ifndef NIUSDUINO_H
#define NIUSDUINO_H

#include "../core/nd_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/* --- pin levels and modes --------------------------------------------- */
/*
 * Spelled the Arduino way so example code transfers unchanged. They are
 * macros rather than an enum because SDCC and XC8 both handle a plain
 * constant more predictably in the tight loops these end up inside.
 */
#define LOW          0
#define HIGH         1

#define INPUT        ND_PIN_INPUT
#define OUTPUT       ND_PIN_OUTPUT
#define INPUT_PULLUP ND_PIN_INPUT_PULLUP

/* --- digital I/O ------------------------------------------------------- */

#define pinMode(pin, mode)   nd_hal_gpio_config((nd_pin)(pin), (nd_pin_mode)(mode))
#define digitalWrite(pin, v) nd_hal_gpio_write((nd_pin)(pin), (nd_u8)(v))
#define digitalRead(pin)     nd_hal_gpio_read((nd_pin)(pin))

/* --- timing ------------------------------------------------------------ */

#define delay(ms)            nd_hal_delay_ms((nd_u16)(ms))
#define delayMicroseconds(u) nd_hal_delay_us((nd_u16)(u))
#define millis()             nd_hal_millis()

/* --- maths helpers ----------------------------------------------------- */
/*
 * The handful of Arduino helpers that sketches genuinely use. map() is
 * integer-only here, unlike some reimplementations that quietly promote to
 * float -- on a PIC16 that would drag in a software floating-point library
 * larger than the rest of the program.
 */
#define min(a, b)            ND_MIN(a, b)
#define max(a, b)            ND_MAX(a, b)
#define abs(x)               ND_ABS(x)
#define constrain(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

#ifndef ND_ENABLE_MAP
/* Arduino cores already supply map(). Keep the fallback for standalone C. */
#  if defined(ARDUINO)
#    define ND_ENABLE_MAP 0
#  else
#    define ND_ENABLE_MAP (!ND_TINY)
#  endif
#endif

#if ND_ENABLE_MAP
nd_i32 map(nd_i32 x, nd_i32 in_min, nd_i32 in_max,
           nd_i32 out_min, nd_i32 out_max);
#endif /* ND_ENABLE_MAP */

/* --- sketch entry points ----------------------------------------------- */

/*
 * Supplied by the sketch, exactly as on Arduino. Declared here so a missing
 * one is a link error naming the function rather than a mysterious absence.
 */
void setup(void);
void loop(void);

/* For ports that provide their own main(). */
void nd_duino_setup(void);
void nd_duino_loop(void);

#ifdef __cplusplus
}
#endif

#endif /* NIUSDUINO_H */
