/*
 * NiusDisplay - module database.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Every entry below is traceable to a datasheet or to a reproducible report,
 * and the source is named in the comment. Entries are not added on the
 * strength of a product listing alone: listings copy each other, and a wrong
 * offset here is worse than a missing entry, because the library would be
 * asserting knowledge it does not have.
 */

#include "nd_modules.h"

/* Order must match nd_module_id exactly; a test asserts that it does. */
static ND_ROM nd_module_info MODULES[] = {
    /* ND_MODULE_UNKNOWN */
    { ND_CTRL_NONE, 0, 0, 0, 0, 0, 0, 0, ND_ORDER_RGB, ND_FMT_RGB565, 0 },

    /* ================= ST7789 =========================================
     * All variants share a 240x320 controller memory; only the visible
     * window and its offset differ. ST7789V datasheet v1.0, section 8.
     * Most IPS modules need INVON or show a photographic negative.
     */

    /* 2.0" 240x320, full frame. */
    { ND_CTRL_ST7789, 240, 320, 240, 320,  0,  0, ND_TRUE, ND_ORDER_RGB, ND_FMT_RGB565, 0 },

    /* 1.69" 240x280. The row offset of 20 is the single most reported ST7789
       problem: without it the image sits 20 rows high with a band beneath. */
    { ND_CTRL_ST7789, 240, 280, 240, 320,  0, 20, ND_TRUE, ND_ORDER_RGB, ND_FMT_RGB565, 0 },

    /* 1.3" 240x240. Commonly has no CS pin, which is wiring rather than
       geometry: pass ND_PIN_NONE for cs. Sharing the bus with an SD card
       cannot work on those boards, and no software can fix it. */
    { ND_CTRL_ST7789, 240, 240, 240, 320,  0,  0, ND_TRUE, ND_ORDER_RGB, ND_FMT_RGB565, 0 },

    /* 1.14" 135x240, offsets 52/40. The horizontal slack is 53, not 52, so
       rotation must compute the far edge rather than reuse this value. */
    { ND_CTRL_ST7789, 135, 240, 240, 320, 52, 40, ND_TRUE, ND_ORDER_RGB, ND_FMT_RGB565, 0 },

    /* 1.9" 170x320, col offset 35. */
    { ND_CTRL_ST7789, 170, 320, 240, 320, 35,  0, ND_TRUE, ND_ORDER_RGB, ND_FMT_RGB565, 0 },

    /* ================= ST7735 =========================================
     * Controller memory is 132x162. The "tab" colour on the protective film
     * is the only outward sign of which window and colour order a board uses,
     * which is why these are separate entries rather than one driver setting.
     *
     * Black-tab panels frequently only work when configured as green tab --
     * a widely reproduced report rather than a datasheet statement, so the
     * two are kept distinct and the user can try the other.
     */

    /* 1.8" 128x160 green tab: offsets 2/1, not inverted. */
    { ND_CTRL_ST7735, 128, 160, 132, 162,  2,  1, ND_FALSE, ND_ORDER_BGR, ND_FMT_RGB565, 0 },

    /* 1.8" 128x160 red tab: no offset. */
    { ND_CTRL_ST7735, 128, 160, 132, 162,  0,  0, ND_FALSE, ND_ORDER_BGR, ND_FMT_RGB565, 0 },

    /* 1.44" 128x128 green tab: offsets 2/3. */
    { ND_CTRL_ST7735, 128, 128, 132, 162,  2,  3, ND_FALSE, ND_ORDER_BGR, ND_FMT_RGB565, 0 },

    /* 0.96" 80x160: offsets 26/1, and this one IS inverted. */
    { ND_CTRL_ST7735,  80, 160, 132, 162, 26,  1, ND_TRUE,  ND_ORDER_BGR, ND_FMT_RGB565, 0 },

    /* ================= ILI9341 ========================================
     * 240x320 memory, no offset. Nearly always wired BGR.
     * ILI9341 datasheet v1.11.
     */
    { ND_CTRL_ILI9341, 240, 320, 240, 320, 0, 0, ND_FALSE, ND_ORDER_BGR, ND_FMT_RGB565, 0 },
    { ND_CTRL_ILI9341, 240, 320, 240, 320, 0, 0, ND_FALSE, ND_ORDER_BGR, ND_FMT_RGB565, 0 },

    /* ================= 320x480 =========================================
     * Three controllers on visually identical 3.5in/4in glass, and the
     * difference is not cosmetic:
     *
     *   ILI9486  accepts RGB565 over SPI. 307,200 octets per frame.
     *   ILI9488  does NOT. RGB565 is a parallel-interface mode only, so SPI
     *            must send RGB666 -- 460,800 octets, 50% more traffic. A
     *            driver that sends 16bpp gets a panel that initialises,
     *            acknowledges everything and shows garbage.
     *   ST7796   accepts RGB565, but hides its registers behind a 0xC3/0x96
     *            unlock; without it the panel comes up blank.
     *
     * Nothing distinguishes them but the silkscreen, which is exactly why
     * this table is keyed on the module rather than on a readback.
     */
    { ND_CTRL_ILI9486, 320, 480, 320, 480, 0, 0, ND_FALSE, ND_ORDER_BGR, ND_FMT_RGB565, 0 },
    { ND_CTRL_ILI9488, 320, 480, 320, 480, 0, 0, ND_FALSE, ND_ORDER_BGR, ND_FMT_RGB666, 0 },
    { ND_CTRL_ST7796,  320, 480, 320, 480, 0, 0, ND_FALSE, ND_ORDER_BGR, ND_FMT_RGB565, 0 },

    /* ================= GC9A01 =========================================
     * 1.28" round, 240x240. Full-frame memory, inverted, BGR.
     * Corners are outside the glass: drawing there is harmless but invisible,
     * which surprises people expecting a clipping error.
     */
    { ND_CTRL_GC9A01, 240, 240, 240, 240, 0, 0, ND_TRUE, ND_ORDER_BGR, ND_FMT_RGB565, 0 },

    /* ================= SSD1306 ========================================
     * Mono, 1bpp, page addressed. Memory matches the glass.
     */
    { ND_CTRL_SSD1306, 128, 64, 128, 64, 0, 0, ND_FALSE, ND_ORDER_RGB, ND_FMT_MONO, 0 },
    { ND_CTRL_SSD1306, 128, 32, 128, 32, 0, 0, ND_FALSE, ND_ORDER_RGB, ND_FMT_MONO, 0 },

    /* ================= SH1106 =========================================
     * Looks identical to an SSD1306 and is sold as one, but has 132 columns
     * of memory behind a 128 px window. Driven as an SSD1306 it shows a
     * two-pixel horizontal offset with noise down one edge. The col_start of
     * 2 is the whole fix, and the reason this is a separate entry.
     */
    { ND_CTRL_SH1106, 128, 64, 132, 64, 2, 0, ND_FALSE, ND_ORDER_RGB, ND_FMT_MONO, 0 },

    /* ================= PCD8544 =========================================
     * The Nokia 5110. Contrast is a per-MODULE calibration value rather
     * than a preference: Vop varies enough between boards that a setting
     * readable on one gives a blank or solid-black screen on another, so
     * it is exposed as its own call and not buried in this table.
     */
    { ND_CTRL_PCD8544, 84, 48, 84, 48, 0, 0, ND_FALSE, ND_ORDER_RGB, ND_FMT_MONO, 0 },

    /* ================= SSD1306 72x40 ===================================
     * The 0.42in OLED on the ESP32-C3 board. An SSD1306 die is 128x64; this
     * glass shows a 72x40 window sitting at column 28, so the driver must
     * offset every page write. Treat it as a 128x64 and the image lands 28
     * columns to the left with the right-hand edge wrapped -- the same class
     * of fault as the SH1106, from the same cause.
     *
     * 40 rows is exactly 5 pages, so no partial page has to be handled.
     *
     * col_start is from the community configurations for this panel and is
     * NOT hardware-verified here.
     */
    { ND_CTRL_SSD1306, 72, 40, 128, 40, 28, 0, ND_FALSE, ND_ORDER_RGB, ND_FMT_MONO, 0 },

    /* ================= ST7920 128x64 ===================================
     * The "12864B" graphic LCD, and the cheapest dot-matrix panel that a
     * 2 KB part can realistically drive -- it takes the row-major buffer
     * with no transpose, unlike every OLED here.
     *
     * mem_* is 128x64, NOT the 256x32 that GDRAM physically is. The panel
     * folds -- it shows the right half of memory below the left half -- but
     * that fold is a property of the CHIP and identical on every ST7920 ever
     * made, so it lives in the driver. This table is for what varies BETWEEN
     * modules carrying the same controller, and recording the raw GDRAM shape
     * here would only break the invariant that the glass fits inside the
     * memory, which catches real mistakes on every other entry.
     *
     * Two wiring facts that genuinely do belong to the module: PSB must be
     * tied LOW for serial mode, and CS is active HIGH -- the opposite of every
     * other panel in this table.
     */
    { ND_CTRL_ST7920, 128, 64, 128, 64, 0, 0, ND_FALSE, ND_ORDER_RGB, ND_FMT_MONO, 0 },
    /* Waveshare 1.83 inch Rev2: 240x284, portrait CASET/RASET origin 0,0.
     * See LCD_1.83_Code_Rev2, Pico LCD_1in83_SetWindows and ESP32 LCD_SetCursor.
     * Append new IDs to preserve the existing public numeric values. */
    { ND_CTRL_ST7789, 240, 284, 240, 320, 0, 0, ND_TRUE, ND_ORDER_RGB, ND_FMT_RGB565, 0 },
    /* Waveshare LCD_1inch47/LCD_Driver.cpp, LCD_SetCursor and MADCTL.
     * 34 hidden columns on each side. The 1.9 inch panel uses 35. */
    { ND_CTRL_ST7789, 172, 320, 240, 320, 34, 0, ND_TRUE, ND_ORDER_RGB, ND_FMT_RGB565, 0 },
};

#if ND_MODULE_NAMES
static const char *const MODULE_NAMES[] = {
    "unknown",
    "ST7789 2.0in 240x320",
    "ST7789 1.69in 240x280",
    "ST7789 1.3in 240x240",
    "ST7789 1.14in 135x240",
    "ST7789 1.9in 170x320",
    "ST7735 1.8in 128x160 green tab",
    "ST7735 1.8in 128x160 red tab",
    "ST7735 1.44in 128x128 green tab",
    "ST7735 0.96in 80x160",
    "ILI9341 2.4in 240x320",
    "ILI9341 2.8in 240x320",
    "ILI9486 3.5in 320x480",
    "ILI9488 3.5in 320x480 (RGB666 over SPI)",
    "ST7796 4.0in 320x480",
    "GC9A01 1.28in 240x240 round",
    "SSD1306 0.96in 128x64",
    "SSD1306 0.91in 128x32",
    "SH1106 1.3in 128x64",
    "PCD8544 84x48 (Nokia 5110)",
    "SSD1306 0.42in 72x40 (col offset 28)",
    "ST7920 128x64 (12864B graphic LCD)",
    "Waveshare 1.83 Rev2 ST7789P 240x284",
    "Waveshare 1.47 ST7789V3 172x320",
};
#endif

nd_result nd_module_config(nd_module_id id, nd_panel_cfg *cfg)
{
    ND_ROM nd_module_info *m;

    if (!cfg) return ND_ERR_PARAM;
    /* UNKNOWN is rejected too: it carries a zero geometry, and silently
       accepting it would produce a 0x0 surface that draws nothing. */
    if (id <= ND_MODULE_UNKNOWN || id >= ND_MODULE_COUNT) return ND_ERR_PARAM;

    m = &MODULES[id];
    cfg->width       = m->width;
    cfg->height      = m->height;
    cfg->mem_width   = m->mem_width;
    cfg->mem_height  = m->mem_height;
    cfg->col_start   = m->col_start;
    cfg->row_start   = m->row_start;
    cfg->invert      = m->invert;
    cfg->order       = m->order;
    cfg->pixfmt      = m->pixfmt;
    cfg->madctl_base = m->madctl_base;
    return ND_OK;
}

nd_controller nd_module_controller(nd_module_id id)
{
    if (id <= ND_MODULE_UNKNOWN || id >= ND_MODULE_COUNT) return ND_CTRL_NONE;
    return (nd_controller)MODULES[id].controller;
}

#if ND_MODULE_NAMES
const char *nd_module_name(nd_module_id id)
{
    if (id < 0 || id >= ND_MODULE_COUNT) return MODULE_NAMES[0];
    return MODULE_NAMES[id];
}
#endif
