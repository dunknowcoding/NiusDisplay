/*
 * NiusDisplay - Sitronix ST7920 driver (the 12864 graphic LCD).
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * 128x64 monochrome STN, sold everywhere as "12864B" or "LCD12864". It is the
 * cheapest DOT-MATRIX display that a 2 KB part can realistically drive, which
 * is the whole reason it is here: an SSD1306 needs I2C or SPI plus a page
 * transpose, while this one takes the row-major buffer unchanged.
 *
 * Four things make it unlike every other mono panel in this library.
 *
 * TWO INSTRUCTION SETS, and graphics live in the extended one. RE=0 is the
 * character set (this part is a text LCD first and a graphic LCD second);
 * GDRAM is only reachable with RE=1. Sending a graphics command while the
 * basic set is selected does something else entirely rather than failing.
 *
 * THE BOTTOM HALF OF THE SCREEN IS THE RIGHT HALF OF MEMORY. GDRAM is 256
 * pixels wide and 32 rows tall; the panel folds it, so display row 40 lives at
 * vertical address 8 with a horizontal word offset of 8. Drivers that miss
 * this render the top half correctly and put the bottom half beside it,
 * off-screen -- so the display shows the top 32 rows and nothing else, which
 * looks like a half-broken panel rather than an addressing error.
 *
 * SERIAL FRAMING IS NOT SPI-LIKE. There is no D/C line. Each transfer starts
 * with a sync octet 11111 RW RS 0, and then every data octet is sent as TWO
 * octets -- high nibble then low nibble, each left-aligned with the low four
 * bits zero. So a byte on the wire costs two, and the driver does that
 * expansion itself; the bus carries raw octets with dc = ND_PIN_NONE.
 *
 * CHIP SELECT IS ACTIVE HIGH, the opposite of every other panel here and of
 * nd_bus's own CS handling. Tie CS high (the usual wiring for a lone 12864,
 * and what every module guide shows) and pass cs = ND_PIN_NONE. If the pin is
 * shared, the sketch must drive it -- asserting it low, as nd_bus would,
 * deselects this panel.
 *
 * Wiring for serial mode: PSB tied LOW. RS = CS, R/W = MOSI, E = SCK.
 * Clock is limited to roughly 1-2.5 MHz depending on the module; these are
 * 5 V parts and many boards have no level shifter.
 */

#ifndef ND_ST7920_H
#define ND_ST7920_H

#include "../../core/nd_panel.h"

#ifdef __cplusplus
extern "C" {
#endif

nd_result nd_st7920_init(nd_panel *panel, nd_bus *bus, const nd_panel_cfg *cfg);

/*
 * 128x64, 1bpp. A full frame is 1024 octets, which does not fit an 8051 or an
 * ATtiny -- use ND_RENDER_PAGE with an 8-row band (16 octets per row, 128 per
 * band) on those. Bands must start on an 8-row boundary.
 */
void nd_st7920_cfg_128x64(nd_panel_cfg *cfg);

/*
 * Turn the graphic display on or off without leaving extended mode. Off shows
 * whatever is in the CHARACTER RAM instead of GDRAM, which is a screen of
 * whatever text was last written -- usually garbage at power-on, and a common
 * "the panel is showing random symbols" report.
 */
nd_result nd_st7920_graphic(nd_panel *panel, nd_u8 on);

#ifdef __cplusplus
}
#endif

#endif /* ND_ST7920_H */
