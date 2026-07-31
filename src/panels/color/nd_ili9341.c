/*
 * NiusDisplay - ILITEK ILI9341 driver.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Init sequence derived from the ILITEK ILI9341 datasheet v1.11.
 *
 * Several registers at the start of the sequence (0xEF, 0xCF, 0xED, 0xE8,
 * 0xCB, 0xF7, 0xEA) are undocumented power-control settings that ILITEK
 * publishes only in its application notes. They are included because panels
 * are unreliable at power-on without them -- a well-known property of this
 * controller -- and each is annotated with what it governs rather than left
 * as bare hex.
 */

#include "nd_ili9341.h"
#include "nd_st77xx.h"

/* Documented registers. */
#define ILI_PWCTR1   0xC0
#define ILI_PWCTR2   0xC1
#define ILI_VMCTR1   0xC5
#define ILI_VMCTR2   0xC7
#define ILI_FRMCTR1  0xB1
#define ILI_DFUNCTR  0xB6
#define ILI_GAMMASET 0x26
#define ILI_EN3G     0xF2
#define ILI_GMCTRP1  0xE0
#define ILI_GMCTRN1  0xE1

/* Undocumented power-control block. */
#define ILI_PWCTRA   0xCB
#define ILI_PWCTRB   0xCF
#define ILI_DTCTRLA  0xE8
#define ILI_DTCTRLB  0xEA
#define ILI_PWONSEQ  0xED
#define ILI_PUMPRATIO 0xF7
#define ILI_IFCTL    0xEF

static ND_ROM nd_u8 ILI9341_INIT[] = {
    /* --- undocumented power control ---------------------------------- */
    ILI_IFCTL,     0x03, 0x03, 0x80, 0x02,
    ILI_PWCTRB,    0x03, 0x00, 0xC1, 0x30,
    ILI_PWONSEQ,   0x04, 0x64, 0x03, 0x12, 0x81,   /* soft-start timing   */
    ILI_DTCTRLA,   0x03, 0x85, 0x00, 0x78,         /* driver timing       */
    ILI_PWCTRA,    0x05, 0x39, 0x2C, 0x00, 0x34, 0x02,
    ILI_PUMPRATIO, 0x01, 0x20,                     /* charge pump ratio   */
    ILI_DTCTRLB,   0x02, 0x00, 0x00,

    /* --- documented power control ------------------------------------ */
    ILI_PWCTR1,    0x01, 0x23,   /* GVDD 4.60V  */
    ILI_PWCTR2,    0x01, 0x10,
    ILI_VMCTR1,    0x02, 0x3E, 0x28,   /* VCOMH 4.250V, VCOML -1.500V */
    ILI_VMCTR2,    0x01, 0x86,

    /*
     * COLMOD 0x55 is 16 bit/pixel here, matching ST7789 rather than ST7735.
     * The family a controller belongs to is no guide to this value; it has to
     * come from the datasheet each time.
     */
    ST77_COLMOD,   0x01, 0x55,

    ILI_FRMCTR1,   0x02, 0x00, 0x18,          /* 79 Hz                  */
    ILI_DFUNCTR,   0x03, 0x08, 0x82, 0x27,    /* 320 lines, non-display */

    ILI_EN3G,      0x01, 0x00,   /* 3-gamma disabled */
    ILI_GAMMASET,  0x01, 0x01,   /* gamma curve 1    */

    ILI_GMCTRP1,   0x0F, 0x0F, 0x31, 0x2B, 0x0C, 0x0E, 0x08, 0x4E, 0xF1,
                         0x37, 0x07, 0x10, 0x03, 0x0E, 0x09, 0x00,
    ILI_GMCTRN1,   0x0F, 0x00, 0x0E, 0x14, 0x03, 0x11, 0x07, 0x31, 0xC1,
                         0x48, 0x08, 0x0F, 0x0C, 0x31, 0x36, 0x0F,

    ST77_SLPOUT,   0x00 | ND_INIT_DELAY, 120,
    ST77_DISPON,   0x00 | ND_INIT_DELAY, 120,
    ND_INIT_END
};

nd_result nd_ili9341_init(nd_panel *panel, nd_bus *bus, const nd_panel_cfg *cfg)
{
    return nd_st77xx_begin(panel, bus, cfg, ILI9341_INIT);
}

void nd_ili9341_cfg_240x320(nd_panel_cfg *cfg)
{
    if (!cfg) return;
    /* Memory matches the glass exactly, so there are no offsets to get wrong
       -- the one thing this controller makes easy. */
    cfg->width = 240;      cfg->height = 320;
    cfg->mem_width = 240;  cfg->mem_height = 320;
    cfg->col_start = 0;    cfg->row_start = 0;
    cfg->pixfmt = ND_FMT_RGB565;
    cfg->order = ND_ORDER_BGR;   /* near-universal on these boards */
    cfg->madctl_base = 0;
    cfg->invert = ND_FALSE;
}
