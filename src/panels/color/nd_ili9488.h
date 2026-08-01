/*
 * NiusDisplay - ILITEK ILI9486 and ILI9488 driver.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * The 3.5" 320x480 boards. Addressing is the ST77xx family's, so this shares
 * nd_st77xx.c and supplies only the power-up sequences.
 *
 * THE ONE THING THAT MATTERS ABOUT THE ILI9488: over SPI it does NOT support
 * 16-bit pixels. RGB565 is available on its parallel interface only; the SPI
 * path accepts 18-bit RGB666 and nothing narrower. A driver that sends RGB565
 * gets a panel that lights up, accepts every command, and displays garbage --
 * which reads as a wiring fault and is not one.
 *
 * That costs 50% more bus traffic than an ILI9486 of the same size: three
 * octets per pixel instead of two, so a full frame is 460,800 octets rather
 * than 307,200. At 40 MHz that is roughly 92 ms against 61 ms. It is a
 * property of the controller, not something the library can optimise away.
 *
 * The ILI9486 on the same size of glass DOES accept RGB565 over SPI, so the
 * two are not interchangeable despite the near-identical part numbers and
 * identical-looking boards. Pick by what is printed on the PCB.
 */

#ifndef ND_ILI9488_H
#define ND_ILI9488_H

#include "../../core/nd_panel.h"

#ifdef __cplusplus
extern "C" {
#endif

nd_result nd_ili9488_init(nd_panel *panel, nd_bus *bus, const nd_panel_cfg *cfg);
nd_result nd_ili9486_init(nd_panel *panel, nd_bus *bus, const nd_panel_cfg *cfg);

/* 320x480, BGR, RGB666 -- the SPI-only pixel format this part accepts. */
void nd_ili9488_cfg_320x480(nd_panel_cfg *cfg);

/* 320x480, BGR, RGB565. The 9486 does accept 16bpp over SPI. */
void nd_ili9486_cfg_320x480(nd_panel_cfg *cfg);

#ifdef __cplusplus
}
#endif

#endif /* ND_ILI9488_H */
