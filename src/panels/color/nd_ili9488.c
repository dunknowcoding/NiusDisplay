/*
 * NiusDisplay - ILITEK ILI9486 and ILI9488 driver.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Sequences from the ILITEK ILI9488 v1.00 and ILI9486 v1.00 datasheets.
 */

#include "nd_ili9488.h"
#include "nd_st77xx.h"

#define ILI_PWCTR1   0xC0
#define ILI_PWCTR2   0xC1
#define ILI_PWCTR3   0xC2
#define ILI_VMCTR1   0xC5
#define ILI_FRMCTR1  0xB1
#define ILI_INVCTR   0xB4
#define ILI_DFUNCTR  0xB6
#define ILI_ADJCTL3  0xF7
#define ILI_GMCTRP1  0xE0
#define ILI_GMCTRN1  0xE1
#define ILI_IMGFUNC  0xE9

static ND_ROM nd_u8 ILI9488_INIT[] = {
    ST77_SWRESET, 0x00 | ND_INIT_DELAY, 120,

    ILI_GMCTRP1, 0x0F, 0x00, 0x03, 0x09, 0x08, 0x16, 0x0A, 0x3F, 0x78,
                       0x4C, 0x09, 0x0A, 0x08, 0x16, 0x1A, 0x0F,
    ILI_GMCTRN1, 0x0F, 0x00, 0x16, 0x19, 0x03, 0x0F, 0x05, 0x32, 0x45,
                       0x46, 0x04, 0x0E, 0x0D, 0x35, 0x37, 0x0F,

    ILI_PWCTR1,  0x02, 0x17, 0x15,   /* VREG1OUT, VREG2OUT */
    ILI_PWCTR2,  0x01, 0x41,
    ILI_VMCTR1,  0x03, 0x00, 0x12, 0x80,

    /*
     * COLMOD 0x66 is 18 bit/pixel. Not a choice: the ILI9488 does not accept
     * 16bpp over SPI at all -- RGB565 is a parallel-interface mode only. Send
     * 0x55 here and the panel initialises, acknowledges everything, and shows
     * garbage, which looks exactly like a wiring fault.
     */
    ST77_COLMOD, 0x01, 0x66,

    ILI_IMGFUNC, 0x01, 0x00,
    ILI_FRMCTR1, 0x01, 0xA0,         /* ~60 Hz */
    ILI_INVCTR,  0x01, 0x02,         /* 2-dot inversion */

    /*
     * DFUNCTR bit 1 of the second argument selects who drives the scan. 0x02
     * keeps the ILI9488 on its internal oscillator; the alternative expects an
     * external RGB clock that these SPI boards do not wire.
     */
    ILI_DFUNCTR, 0x03, 0x02, 0x02, 0x3B,

    ILI_ADJCTL3, 0x04, 0xA9, 0x51, 0x2C, 0x82,   /* DSI write timing */

    ST77_SLPOUT, 0x00 | ND_INIT_DELAY, 120,
    ST77_DISPON, 0x00 | ND_INIT_DELAY, 25,
    ND_INIT_END
};

static ND_ROM nd_u8 ILI9486_INIT[] = {
    ST77_SWRESET, 0x00 | ND_INIT_DELAY, 120,

    ILI_PWCTR1,  0x02, 0x0D, 0x0D,
    ILI_PWCTR2,  0x02, 0x43, 0x00,
    ILI_PWCTR3,  0x01, 0x00,
    ILI_VMCTR1,  0x02, 0x00, 0x48,

    ILI_FRMCTR1, 0x02, 0xB0, 0x11,
    ILI_INVCTR,  0x01, 0x02,
    ILI_DFUNCTR, 0x02, 0x02, 0x02,

    ILI_GMCTRP1, 0x0F, 0x0F, 0x24, 0x1C, 0x0A, 0x0F, 0x08, 0x43, 0x88,
                       0x32, 0x0F, 0x10, 0x06, 0x0F, 0x07, 0x00,
    ILI_GMCTRN1, 0x0F, 0x0F, 0x38, 0x30, 0x09, 0x0F, 0x0F, 0x4E, 0x77,
                       0x3C, 0x07, 0x10, 0x05, 0x23, 0x1B, 0x00,

    /* The 9486 DOES take 16bpp over SPI, which is the practical difference
       between it and the 9488 on identical-looking glass. */
    ST77_COLMOD, 0x01, 0x55,

    ST77_SLPOUT, 0x00 | ND_INIT_DELAY, 150,
    ST77_DISPON, 0x00 | ND_INIT_DELAY, 25,
    ND_INIT_END
};

nd_result nd_ili9488_init(nd_panel *panel, nd_bus *bus, const nd_panel_cfg *cfg)
{
    if (!cfg) return ND_ERR_PARAM;
    /* Refuse rather than render garbage. The failure this prevents is
       particularly expensive to diagnose because the panel looks alive. */
    if (cfg->pixfmt != ND_FMT_RGB666) return ND_ERR_PARAM;
    return nd_st77xx_begin(panel, bus, cfg, ILI9488_INIT);
}

nd_result nd_ili9486_init(nd_panel *panel, nd_bus *bus, const nd_panel_cfg *cfg)
{
    return nd_st77xx_begin(panel, bus, cfg, ILI9486_INIT);
}

static void cfg_common(nd_panel_cfg *cfg)
{
    cfg->width = 320;
    cfg->height = 480;
    cfg->mem_width = 320;
    cfg->mem_height = 480;
    cfg->col_start = 0;
    cfg->row_start = 0;
    cfg->invert = ND_FALSE;
    cfg->order = ND_ORDER_BGR;      /* these boards are wired BGR */
    cfg->madctl_base = 0;
}

void nd_ili9488_cfg_320x480(nd_panel_cfg *cfg)
{
    if (!cfg) return;
    cfg_common(cfg);
    cfg->pixfmt = ND_FMT_RGB666;
}

void nd_ili9486_cfg_320x480(nd_panel_cfg *cfg)
{
    if (!cfg) return;
    cfg_common(cfg);
    cfg->pixfmt = ND_FMT_RGB565;
}
