/*
 * NiusDisplay - FocalTech FT6206 / FT6236 / FT6336 capacitive touch.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * The controller on most 2.8"/3.2" capacitive TFT modules and on the common
 * round GC9A01 touch variants. I2C at 0x38, two touch points.
 *
 * Unlike a resistive panel this reports PIXELS directly, already in the
 * panel's frame, and needs no calibration at all. What it does need is the
 * interrupt line: polling it over I2C at any speed steals bus time from
 * everything else, and on a shared bus that shows up as a sluggish display
 * rather than as a touch problem.
 *
 * A caution about identity: FT6206, FT6236 and FT6336 are register-compatible
 * for touch reporting but report DIFFERENT chip IDs, and modules are sold
 * interchangeably under all three names. The driver therefore does not verify
 * the ID -- rejecting an unrecognised one would refuse to work with a
 * perfectly good panel.
 */

#ifndef ND_FT6X36_H
#define ND_FT6X36_H

#include "../core/nd_touch.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ND_FT6X36_ADDR 0x38

nd_result nd_ft6x36_init(nd_touch *t, nd_bus *bus, nd_pin irq, nd_pin rst);

/* Chip ID as reported, for diagnostics. Not used to gate operation. */
nd_u8 nd_ft6x36_chip_id(nd_touch *t);

#ifdef __cplusplus
}
#endif

#endif /* ND_FT6X36_H */
