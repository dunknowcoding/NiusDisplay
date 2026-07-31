/*
 * NiusDisplay - ILITEK ILI9341 driver.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * The workhorse of 2.4" and 2.8" SPI TFT boards, and of most parallel UNO
 * shields. 240x320 of controller memory exactly matching the glass, so unlike
 * the ST77xx family there are no window offsets to get wrong.
 *
 * Its addressing is identical to the ST77xx family -- same CASET, RASET,
 * RAMWR and MADCTL with the same bit meanings -- so it shares nd_st77xx.c and
 * supplies only its own power-up sequence.
 *
 * Two things about these boards are worth knowing before wiring one:
 *
 *   - They are almost always wired BGR. Driving one as RGB swaps red and blue.
 *   - The 2.8" boards sold as UNO shields are 8-bit PARALLEL, not SPI, and
 *     frequently report a bogus controller id such as 0xD3D3 when read back.
 *     Identify those by the module, never by a readback.
 */

#ifndef ND_ILI9341_H
#define ND_ILI9341_H

#include "../../core/nd_panel.h"

#ifdef __cplusplus
extern "C" {
#endif

nd_result nd_ili9341_init(nd_panel *panel, nd_bus *bus, const nd_panel_cfg *cfg);

/* 240x320, no offsets, BGR. Both the 2.4" and 2.8" boards use this. */
void nd_ili9341_cfg_240x320(nd_panel_cfg *cfg);

#ifdef __cplusplus
}
#endif

#endif /* ND_ILI9341_H */
