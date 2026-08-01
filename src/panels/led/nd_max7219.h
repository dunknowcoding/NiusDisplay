/*
 * NiusDisplay - Maxim MAX7219 LED matrix driver.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Unlike the HD44780, this device IS pixel-addressable: each chip drives an
 * 8x8 matrix as eight rows of eight bits, so it plugs into the same nd_gfx
 * surface as a colour TFT and gets every primitive and the font engine for
 * free. That is the claim "one API across device classes" actually being
 * cashed rather than asserted.
 *
 * CASCADING. Chips are daisy-chained: DOUT of one feeds DIN of the next, and a
 * write of N 16-bit words with CS held low clocks the FIRST word all the way
 * to the LAST device. So the chain is addressed back to front, which is the
 * detail that makes text appear on the wrong module when got wrong.
 *
 * MODULE WIRING VARIANTS. This is the ST7735-tab problem of the LED world.
 * The two common boards mount the same chip differently:
 *
 *   GENERIC   the 8x8 is wired as the datasheet intends: DIG selects a row,
 *             SEG selects a column.
 *   FC-16     the matrix is rotated 90 degrees relative to the chip, so what
 *             the datasheet calls a row is a column on the glass. Driving an
 *             FC-16 as generic shows text rotated a quarter turn and mirrored,
 *             which is unmistakable once seen and baffling before.
 *
 * Nothing on either board says which it is, so it is a config field, exactly
 * like an ST7735 tab.
 */

#ifndef ND_MAX7219_H
#define ND_MAX7219_H

#include "../../core/nd_panel.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    ND_MAX7219_GENERIC = 0,
    ND_MAX7219_FC16
} nd_max7219_wiring;

/*
 * `devices` is how many 8x8 modules are chained, giving a surface 8*devices
 * wide and 8 tall. The caller supplies the framebuffer: 1bpp, one octet per
 * module per row, so devices*8 octets.
 */
nd_result nd_max7219_init(nd_panel *panel, nd_bus *bus,
                          nd_u8 devices, nd_u8 wiring, nd_panel_cfg *cfg);

/* 0..15. Maps to setBrightness() in the Arduino API. */
nd_result nd_max7219_intensity(nd_panel *panel, nd_u8 level);

#ifdef __cplusplus
}
#endif

#endif /* ND_MAX7219_H */
