/*
 * NiusDisplay - Sitronix ST7796 driver.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * The 3.5" and 4" 320x480 boards, and the largest panel in the catalogue that
 * still behaves like the rest of the ST77xx family: same CASET/RASET/RAMWR
 * and MADCTL, so it shares nd_st77xx.c.
 *
 * Unlike the ILI9488 on the same size of glass it DOES take RGB565 over SPI,
 * which makes a frame 307,200 octets instead of 460,800.
 *
 * ITS ONE QUIRK: most registers are hidden until a command-set-control
 * sequence unlocks them, in the same spirit as the GC9A01's 0xFE/0xEF. Without
 * the unlock the controller accepts the configuration commands and applies
 * none of them, leaving a panel that is on, blank, and reporting no error.
 */

#ifndef ND_ST7796_H
#define ND_ST7796_H

#include "../../core/nd_panel.h"

#ifdef __cplusplus
extern "C" {
#endif

nd_result nd_st7796_init(nd_panel *panel, nd_bus *bus, const nd_panel_cfg *cfg);

/* 320x480, BGR, RGB565, no offsets. */
void nd_st7796_cfg_320x480(nd_panel_cfg *cfg);

#ifdef __cplusplus
}
#endif

#endif /* ND_ST7796_H */
