/*
 * NiusDisplay - Sitronix ST7789 driver.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * One driver for every ST7789 module. The differences between those modules --
 * which are the entire practical problem with this controller -- live in
 * nd_panel_cfg and come from the module database, not from here.
 *
 * The controller has 240x320 of memory and panels show a window inside it:
 *
 *      240x320   full frame,     offset 0,0
 *      240x280   1.69" module,   offset 0,20
 *      240x240   1.3" module,    offset 0,0    (often no CS pin)
 *      135x240   1.14" module,   offset 52,40
 *      170x320   1.9"  module,   offset 35,0
 *
 * Wrong offsets shift the image; wrong inversion gives a negative; wrong
 * colour order swaps red and blue. All three are single fields.
 */

#ifndef ND_ST7789_H
#define ND_ST7789_H

#include "../../core/nd_panel.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Bind a panel to a bus. `cfg` supplies the module's own geometry; pass one of
 * the ND_MODULE_* presets from the module database rather than guessing.
 */
nd_result nd_st7789_init(nd_panel *panel, nd_bus *bus, const nd_panel_cfg *cfg);

/* Presets for the modules above, so callers need not remember offsets. */
void nd_st7789_cfg_240x320(nd_panel_cfg *cfg);
void nd_st7789_cfg_240x280(nd_panel_cfg *cfg);
void nd_st7789_cfg_240x240(nd_panel_cfg *cfg);
void nd_st7789_cfg_135x240(nd_panel_cfg *cfg);
void nd_st7789_cfg_170x320(nd_panel_cfg *cfg);

#ifdef __cplusplus
}
#endif

#endif /* ND_ST7789_H */
