/*
 * pins_arduino.h - generic 8051 pin map.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Flat numbering across the two byte-addressable ports:
 *
 *     0..7   P1.0 .. P1.7
 *     8..15  P2.0 .. P2.7
 *
 * P0 and P3 are omitted on purpose. P0 is the external memory bus on almost
 * every board that has external RAM -- which the large data model requires --
 * and P3 carries the UART and the interrupt inputs. Exposing them as general
 * GPIO would let a sketch break its own memory bus.
 */

#ifndef Pins_Arduino_h
#define Pins_Arduino_h

#define NUM_DIGITAL_PINS 16
#define NUM_ANALOG_INPUTS 0

#define P1_0 0
#define P1_1 1
#define P1_2 2
#define P1_3 3
#define P1_4 4
#define P1_5 5
#define P1_6 6
#define P1_7 7

#define P2_0 8
#define P2_1 9
#define P2_2 10
#define P2_3 11
#define P2_4 12
#define P2_5 13
#define P2_6 14
#define P2_7 15

#define LED_BUILTIN P1_0

#endif
