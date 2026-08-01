/*
 * NiusDisplay - Hitachi HD44780 character LCD.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * The first device in this library that is NOT pixel-addressable, and it is
 * worth being explicit about what that means rather than pretending otherwise.
 *
 * An HD44780 stores CHARACTER CODES in DDRAM, and a mask ROM turns each code
 * into a 5x8 dot cell. There is no way to set an arbitrary pixel: the only
 * route to custom shapes is CGRAM, which holds eight user-defined glyphs.
 * So drawPixel(), fillRect() and the rest simply do not exist here -- they are
 * absent from the type rather than present and silently ignored, because a
 * rectangle that quietly does nothing is worse than one that fails to compile.
 *
 * What IS shared with every other device: Print, clear(), setBrightness()
 * (backlight here), and cursor positioning. That is the part of the API that
 * is genuinely universal.
 *
 * WIRING
 *   Two forms are supported, and the I2C one is far more common:
 *
 *   PCF8574 backpack (I2C, 2 wires) -- the little board soldered to the back.
 *     P0 = RS, P1 = RW, P2 = E, P3 = backlight, P4..P7 = D4..D7.
 *     Address is 0x27 on most boards and 0x3F on those using a PCF8574A.
 *
 *   Direct 4-bit parallel (6 wires) -- RS, E, D4..D7, with RW tied to ground.
 *
 * DDRAM ADDRESSING IS NOT LINEAR, and this is the classic HD44780 trap. On a
 * 20x4 display the rows are at 0x00, 0x40, 0x14, 0x54: row 2 continues from
 * row 0 and row 3 from row 1. Treating it as linear puts row 2 in the middle
 * of nowhere. nd_hd44780_set_cursor handles it.
 */

#ifndef ND_HD44780_H
#define ND_HD44780_H

#include "../../core/nd_panel.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    ND_HD44780_I2C_PCF8574 = 0,   /* backpack; the usual case */
    ND_HD44780_PARALLEL_4BIT
} nd_hd44780_wiring;

typedef struct {
    nd_u8 cols;         /* 8, 16 or 20 */
    nd_u8 rows;         /* 1, 2 or 4   */
    nd_u8 wiring;       /* nd_hd44780_wiring */

    /* Parallel wiring only; ignored for the backpack. */
    nd_pin rs, en, d4, d5, d6, d7, backlight;
} nd_hd44780_cfg;

typedef struct {
    nd_bus *bus;
    nd_hd44780_cfg cfg;
    nd_u8 col, row;
    nd_u8 backlight_on;
    nd_u8 display_ctrl;     /* the 0x08 display/cursor/blink register */
} nd_hd44780;

nd_result nd_hd44780_init(nd_hd44780 *lcd, nd_bus *bus, const nd_hd44780_cfg *cfg);

nd_result nd_hd44780_clear(nd_hd44780 *lcd);
nd_result nd_hd44780_home(nd_hd44780 *lcd);

/* Column and row, both zero-based. Handles the non-linear row addresses. */
nd_result nd_hd44780_set_cursor(nd_hd44780 *lcd, nd_u8 col, nd_u8 row);

nd_result nd_hd44780_write_char(nd_hd44780 *lcd, nd_u8 ch);
nd_result nd_hd44780_print(nd_hd44780 *lcd, const char *s);

nd_result nd_hd44780_display(nd_hd44780 *lcd, nd_u8 on);
nd_result nd_hd44780_cursor(nd_hd44780 *lcd, nd_u8 on);
nd_result nd_hd44780_blink(nd_hd44780 *lcd, nd_u8 on);
nd_result nd_hd44780_backlight(nd_hd44780 *lcd, nd_u8 on);

/*
 * Define one of the eight CGRAM glyphs. `slot` is 0..7 and `rows` is eight
 * octets, each holding a 5-bit row with bit 4 leftmost.
 *
 * Note that writing CGRAM moves the address counter into CGRAM, so the cursor
 * must be repositioned before printing again -- a well-known way to get
 * garbage on screen right after defining a character. This function restores
 * the cursor itself.
 */
nd_result nd_hd44780_create_char(nd_hd44780 *lcd, nd_u8 slot, ND_ROM nd_u8 *rows);

#ifdef __cplusplus
}
#endif

#endif /* ND_HD44780_H */
