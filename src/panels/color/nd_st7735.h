/*
 * NiusDisplay - Sitronix ST7735 driver.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * The controller with the worst variant reputation of any in common use.
 * Boards are sold by the colour of the protective film over the glass -- red
 * tab, green tab, black tab -- and that colour is the only outward sign of
 * which window offset and colour order the board needs.
 *
 * Controller memory is 132x162, and the visible panel sits inside it:
 *
 *      128x160 green tab   offset 2,1
 *      128x160 red tab     offset 0,0
 *      128x128 green tab   offset 2,3
 *      80x160  0.96"       offset 26,1, and inverted
 *
 * Black-tab boards are widely reported to work only when configured as green
 * tab. That is a community observation rather than a datasheet statement, so
 * both presets exist and the user can try the other one -- which is cheaper
 * than guessing at offsets.
 */

#ifndef ND_ST7735_H
#define ND_ST7735_H

#include "../../core/nd_panel.h"

#ifdef __cplusplus
extern "C" {
#endif

nd_result nd_st7735_init(nd_panel *panel, nd_bus *bus, const nd_panel_cfg *cfg);

void nd_st7735_cfg_128x160_greentab(nd_panel_cfg *cfg);
void nd_st7735_cfg_128x160_redtab(nd_panel_cfg *cfg);
void nd_st7735_cfg_128x128_greentab(nd_panel_cfg *cfg);
void nd_st7735_cfg_80x160(nd_panel_cfg *cfg);

#ifdef __cplusplus
}
#endif

#endif /* ND_ST7735_H */
