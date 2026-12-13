/*
 * NiusDisplay - module database.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * The library's headline feature: a table keyed by what is PRINTED ON THE PCB,
 * not by controller. Buying a display is a lottery, and the lottery is what
 * costs people evenings:
 *
 *   - ST7735 ships as red, green and black "tab" variants with different
 *     offsets, and a black-tab panel often only works configured as green tab.
 *   - A module silkscreened ST7735 turned out to be a GC9106.
 *   - "ESP32-2432S028R" ships with ILI9341, ST7789V *or* ILI9342.
 *   - ST7789 needs a different col/row start per module.
 *   - SH1106 is 132 columns behind a 128 px window, so SSD1306 code leaves a
 *     two-pixel offset and edge noise.
 *
 * Knowing the controller is not enough to drive a module correctly. Knowing
 * the module is. So the user names their module and everything else follows.
 *
 * Entries are only added when the geometry has been confirmed from a datasheet
 * or a reproducible report. A guessed entry is worse than no entry: it fails
 * in a way the user cannot debug, because the library is telling them it knows.
 */

#ifndef ND_MODULES_H
#define ND_MODULES_H

#include "../core/nd_panel.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Controller behind a module. The driver is chosen from this, so a module
 * whose silkscreen lies about its controller is corrected in one place.
 */
typedef enum {
    ND_CTRL_NONE = 0,
    ND_CTRL_ST7789,
    ND_CTRL_ST7735,
    ND_CTRL_ILI9341,
    ND_CTRL_PCD8544,
    ND_CTRL_ST7920,
    ND_CTRL_ILI9486,
    ND_CTRL_ILI9488,
    ND_CTRL_ST7796,
    ND_CTRL_GC9A01,
    ND_CTRL_SSD1306,
    ND_CTRL_SH1106
} nd_controller;

/*
 * Module identifiers. Named for how the part is SOLD -- size, resolution and
 * the marking on the board -- because that is what the buyer can check
 * against the thing in their hand.
 */
typedef enum {
    ND_MODULE_UNKNOWN = 0,

    /* --- ST7789 ------------------------------------------------------- */
    ND_MOD_ST7789_240X320_2IN0,   /* 2.0" full-frame                      */
    ND_MOD_ST7789_240X280_1IN69,  /* 1.69" rounded, row offset 20         */
    ND_MOD_ST7789_240X240_1IN3,   /* 1.3" square, frequently no CS pin    */
    ND_MOD_ST7789_135X240_1IN14,  /* 1.14", offsets 52/40                 */
    ND_MOD_ST7789_170X320_1IN9,   /* 1.9", col offset 35                  */

    /* --- ST7735 - the tab variants ------------------------------------ */
    ND_MOD_ST7735_128X160_GREENTAB,
    ND_MOD_ST7735_128X160_REDTAB,
    ND_MOD_ST7735_128X128_GREENTAB,
    ND_MOD_ST7735_80X160_0IN96,   /* the 0.96" 80x160, offsets 26/1       */

    /* --- ILI9341 ------------------------------------------------------ */
    ND_MOD_ILI9341_240X320_2IN4,
    ND_MOD_ILI9341_240X320_2IN8,

    /* --- 320x480, the 3.5in and 4in boards ---------------------------- */
    ND_MOD_ILI9486_320X480_3IN5,  /* takes RGB565 over SPI                */
    ND_MOD_ILI9488_320X480_3IN5,  /* RGB666 ONLY over SPI - see the driver */
    ND_MOD_ST7796_320X480_4IN0,   /* RGB565, needs a register unlock      */

    /* --- GC9A01 ------------------------------------------------------- */
    ND_MOD_GC9A01_240X240_1IN28,  /* round                                */

    /* --- monochrome --------------------------------------------------- */
    ND_MOD_SSD1306_128X64_0IN96,
    ND_MOD_SSD1306_128X32_0IN91,
    ND_MOD_SH1106_128X64_1IN3,    /* 132-column memory; NOT an SSD1306    */
    ND_MOD_PCD8544_84X48,         /* Nokia 5110; per-module contrast      */
    ND_MOD_SSD1306_72X40_0IN42,   /* 0.42in; col offset 28 inside 128x64  */
    ND_MOD_ST7920_128X64,         /* "12864B"; GDRAM folds, CS active HIGH */

    ND_MOD_WAVESHARE_1IN83_REV2,  /* ST7789P, 240x284. Rev1 uses NV3030B. */
    ND_MOD_WAVESHARE_1IN47,       /* ST7789V3, 172x320, column 34. */
    ND_MODULE_COUNT
} nd_module_id;

/*
 * A module entry. Deliberately flat and small: this table is indexed by every
 * sketch that names a module, and on an UNO it lives in flash.
 */
typedef struct {
    nd_u8    controller;    /* nd_controller */
    nd_coord width;
    nd_coord height;
    nd_coord mem_width;
    nd_coord mem_height;
    nd_coord col_start;
    nd_coord row_start;
    nd_u8    invert;
    nd_u8    order;         /* nd_color_order */
    nd_u8    pixfmt;
    nd_u8    madctl_base;
} nd_module_info;

/*
 * Fill `cfg` from a module id. Returns ND_ERR_PARAM for an unknown id rather
 * than quietly substituting a default, because a wrong geometry produces a
 * shifted or mirrored image that is far harder to diagnose than a clean error.
 */
nd_result nd_module_config(nd_module_id id, nd_panel_cfg *cfg);

/* Which controller a module carries, so the caller can pick a driver. */
nd_controller nd_module_controller(nd_module_id id);

/*
 * Human-readable name. Compiled out when ND_MODULE_NAMES is 0, which saves
 * roughly 600 octets of flash -- worth having on a PIC16 and irrelevant on an
 * ESP32, so it is a switch rather than a decision made for everyone.
 */
#ifndef ND_MODULE_NAMES
#define ND_MODULE_NAMES 1
#endif

#if ND_MODULE_NAMES
const char *nd_module_name(nd_module_id id);
#endif

#ifdef __cplusplus
}
#endif

#endif /* ND_MODULES_H */
