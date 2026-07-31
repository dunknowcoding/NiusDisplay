/*
 * NiusDisplay - shared Sitronix ST77xx logic.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * ST7735, ST7789 and ST7796 differ in their power-up sequences and in how much
 * memory they have, but they address that memory identically: the same CASET,
 * RASET, RAMWR and MADCTL, with the same bit meanings.
 *
 * That addressing code is where the subtle bugs live -- inclusive end
 * coordinates, rotation-dependent offsets, the MADCTL bit combinations -- so
 * it is written once here and shared. A per-controller copy would mean fixing
 * the same off-by-one three times, and in practice fixing it in two.
 *
 * Each controller then supplies only what is genuinely its own: an init
 * sequence and its memory geometry.
 */

#ifndef ND_ST77XX_H
#define ND_ST77XX_H

#include "../../core/nd_panel.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Commands shared across the family. */
#define ST77_SWRESET  0x01
#define ST77_SLPIN    0x10
#define ST77_SLPOUT   0x11
#define ST77_NORON    0x13
#define ST77_INVOFF   0x20
#define ST77_INVON    0x21
#define ST77_DISPOFF  0x28
#define ST77_DISPON   0x29
#define ST77_CASET    0x2A
#define ST77_RASET    0x2B
#define ST77_RAMWR    0x2C
#define ST77_MADCTL   0x36
#define ST77_COLMOD   0x3A

/* MADCTL bits. Identical across the family. */
#define ST77_MADCTL_MY   0x80   /* row address order    */
#define ST77_MADCTL_MX   0x40   /* column address order */
#define ST77_MADCTL_MV   0x20   /* row/column exchange  */
#define ST77_MADCTL_ML   0x10   /* vertical refresh     */
#define ST77_MADCTL_BGR  0x08   /* colour filter order  */

/*
 * The shared vtable. Every ST77xx driver uses this; a controller needing
 * different behaviour would supply its own entry rather than adding a flag.
 */
extern const nd_panel_vt nd_st77xx_vt;

/*
 * Bring a panel up: reset, run `init_seq`, apply inversion from cfg, set
 * rotation 0. Controllers call this from their own init function, passing
 * their sequence.
 */
nd_result nd_st77xx_begin(nd_panel *panel, nd_bus *bus,
                          const nd_panel_cfg *cfg, ND_ROM nd_u8 *init_seq);

#ifdef __cplusplus
}
#endif

#endif /* ND_ST77XX_H */
