/*
 * NiusDisplay - Galaxycore GC9A01 driver.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * The 1.28" round 240x240 module used for watch faces and gauges.
 *
 * Two things surprise people about round panels, and neither is a bug:
 *
 *   - The framebuffer is square. Pixels in the CORNERS are addressable and
 *     accepted by the controller, they are simply not behind glass. Drawing
 *     there is harmless and invisible, so a layout that looks right in a
 *     simulator can lose its corners on hardware.
 *   - Anything you want visible should stay within a circle of radius 120
 *     centred on (120, 120). Text near a corner is the usual casualty.
 *
 * Addressing is the same as the ST77xx family, so this shares nd_st77xx.c and
 * supplies only its power-up sequence.
 */

#ifndef ND_GC9A01_H
#define ND_GC9A01_H

#include "../../core/nd_panel.h"

#ifdef __cplusplus
extern "C" {
#endif

nd_result nd_gc9a01_init(nd_panel *panel, nd_bus *bus, const nd_panel_cfg *cfg);

void nd_gc9a01_cfg_240x240(nd_panel_cfg *cfg);

/*
 * Whether a point is actually behind the glass. Useful for laying out round
 * dials, and for asserting in tests that a layout does not lose content to
 * the corners.
 */
nd_bool nd_gc9a01_visible(nd_coord x, nd_coord y);

#ifdef __cplusplus
}
#endif

#endif /* ND_GC9A01_H */
