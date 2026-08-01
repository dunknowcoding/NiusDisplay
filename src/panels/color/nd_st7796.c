/*
 * NiusDisplay - Sitronix ST7796 driver.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Sequence from the Sitronix ST7796S v1.0 datasheet.
 */

#include "nd_st7796.h"
#include "nd_st77xx.h"

#define ST7796_CSCON   0xF0   /* command set control - the unlock */
#define ST7796_PWCTR1  0xC0
#define ST7796_PWCTR2  0xC1
#define ST7796_PWCTR3  0xC2
#define ST7796_VMCTR1  0xC5
#define ST7796_DFUNCTR 0xB6
#define ST7796_DIC     0xB4
#define ST7796_EM      0xB7
#define ST7796_PGC     0xE0
#define ST7796_NGC     0xE1

static ND_ROM nd_u8 ST7796_INIT[] = {
    ST77_SWRESET, 0x00 | ND_INIT_DELAY, 120,
    ST77_SLPOUT,  0x00 | ND_INIT_DELAY, 120,

    /*
     * Unlock. 0xC3 then 0x96 opens the extension command set; the matching
     * 0x3C/0x69 pair at the end closes it again. Skip the unlock and every
     * register below is accepted and discarded -- the panel comes up blank
     * with nothing to indicate why.
     */
    ST7796_CSCON, 0x01, 0xC3,
    ST7796_CSCON, 0x01, 0x96,

    /* 16 bit/pixel. This part takes RGB565 over SPI where the ILI9488 on the
       same glass does not, which is the practical reason to prefer it. */
    ST77_COLMOD,  0x01, 0x55,

    ST7796_DIC,   0x01, 0x01,          /* 1-dot inversion */
    ST7796_EM,    0x01, 0xC6,
    ST7796_DFUNCTR, 0x03, 0x80, 0x02, 0x3B,

    ST7796_PWCTR2, 0x01, 0x06,
    ST7796_PWCTR3, 0x01, 0xA7,
    ST7796_VMCTR1, 0x01, 0x18,

    ST7796_PGC,   0x0E, 0xF0, 0x09, 0x0B, 0x06, 0x04, 0x15, 0x2F,
                        0x54, 0x42, 0x3C, 0x17, 0x14, 0x18, 0x1B,
    ST7796_NGC,   0x0E, 0xE0, 0x09, 0x0B, 0x06, 0x04, 0x03, 0x2B,
                        0x43, 0x42, 0x3B, 0x16, 0x14, 0x17, 0x1B,

    /* Close the extension set. Leaving it open lets a later stray octet land
       in a register that is normally unreachable. */
    ST7796_CSCON, 0x01, 0x3C,
    ST7796_CSCON, 0x01, 0x69,

    ST77_DISPON,  0x00 | ND_INIT_DELAY, 120,
    ND_INIT_END
};

nd_result nd_st7796_init(nd_panel *panel, nd_bus *bus, const nd_panel_cfg *cfg)
{
    return nd_st77xx_begin(panel, bus, cfg, ST7796_INIT);
}

void nd_st7796_cfg_320x480(nd_panel_cfg *cfg)
{
    if (!cfg) return;
    cfg->width = 320;
    cfg->height = 480;
    cfg->mem_width = 320;
    cfg->mem_height = 480;
    cfg->col_start = 0;
    cfg->row_start = 0;
    cfg->invert = ND_FALSE;
    cfg->order = ND_ORDER_BGR;
    cfg->madctl_base = 0;
    cfg->pixfmt = ND_FMT_RGB565;
}
