/*
 * NiusDisplay - Philips PCD8544 driver (the Nokia 5110 display).
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * 84x48 monochrome, and the cheapest display in the catalogue by a wide
 * margin. Nothing like an SSD1306 despite both being page-addressed mono:
 *
 *   SPI only, write-only, and with no CS-free variant.
 *
 *   The address counter auto-increments across the WHOLE memory and wraps
 *   from the last byte back to the first, so a full frame needs no per-page
 *   addressing at all. flush() is one 504-octet transfer where an SSD1306
 *   needs eight page-addressed writes.
 *
 *   Contrast is a calibration value, not a preference. Vop varies enough
 *   between modules that a setting which is readable on one board gives a
 *   blank or solid-black screen on another. Useful range is roughly
 *   0x38..0x48 in the 7-bit field; this driver defaults to 0x3F.
 *
 * THE TRAP: commands live in two banks selected by the FUNCTIONSET H bit.
 * Contrast, bias and temperature coefficient are EXTENDED (H=1); display mode
 * and addressing are BASIC (H=0). Writing a contrast value while the basic set
 * is selected silently lands in a display-control register instead, and the
 * result is a blank or all-on screen with nothing to indicate why.
 */

#ifndef ND_PCD8544_H
#define ND_PCD8544_H

#include "../../core/nd_panel.h"

#ifdef __cplusplus
extern "C" {
#endif

nd_result nd_pcd8544_init(nd_panel *panel, nd_bus *bus, const nd_panel_cfg *cfg);

/* 84x48, 1bpp. Needs a 504-octet buffer. */
void nd_pcd8544_cfg_84x48(nd_panel_cfg *cfg);

/*
 * Vop, low 7 bits. Per-module calibration: the same value can give a readable
 * screen on one board and a blank one on another.
 */
nd_result nd_pcd8544_contrast(nd_panel *panel, nd_u8 vop);

#ifdef __cplusplus
}
#endif

#endif /* ND_PCD8544_H */
