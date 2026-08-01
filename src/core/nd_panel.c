/*
 * NiusDisplay - init-sequence interpreter and shared panel helpers.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 */

#include "nd_panel.h"

nd_result nd_panel_run_init(nd_panel *panel, ND_ROM nd_u8 *seq)
{
    nd_u16 i = 0;

    if (!panel || !panel->bus || !seq) return ND_ERR_PARAM;

    for (;;) {
        nd_u8 cmd = ND_ROM_U8(&seq[i++]);
        nd_u8 argc;
        nd_u8 has_delay;
        nd_result r;

        argc = ND_ROM_U8(&seq[i++]);

        /*
         * The terminator is checked in the ARGC position, never the command
         * position. Reserving a command value is not possible: GC9A01 uses
         * 0xFF as a real register, and truncating there left it dark with no
         * error. See ND_INIT_END in nd_panel.h.
         */
        if (argc == ND_INIT_END_ARGC) break;

        has_delay = (nd_u8)(argc & ND_INIT_DELAY);
        argc = (nd_u8)(argc & ND_INIT_ARGC_MASK);

        r = nd_bus_cmd(panel->bus, cmd);
        if (r != ND_OK) return r;

        /*
         * Arguments are emitted one at a time rather than as a block. The
         * sequence lives in ND_ROM, and on AVR that is flash, which cannot be
         * handed to a bus write as a plain pointer -- it must be read through
         * ND_ROM_U8 first. Copying to a scratch buffer instead would need RAM
         * this library refuses to assume it has.
         */
        while (argc--) {
            nd_u8 arg = ND_ROM_U8(&seq[i++]);
            r = panel->init_args_are_cmds ? nd_bus_cmd(panel->bus, arg)
                                          : nd_bus_data_u8(panel->bus, arg);
            if (r != ND_OK) return r;
        }

        if (has_delay) {
            nd_u8 ms = ND_ROM_U8(&seq[i++]);
            nd_hal_delay_ms(ms == ND_INIT_LONG_DELAY ? 500u : (nd_u16)ms);
        }
    }
    return ND_OK;
}

void nd_panel_apply_size(nd_panel *panel)
{
    if (!panel) return;
    panel->w = panel->cfg.width;
    panel->h = panel->cfg.height;
    panel->rotation = ND_ROT_0;
    /*
     * Default to the ST77xx convention, since every driver calls this before
     * its own init. A panel struct is often a bare static or stack local with
     * no memset, so leaving this field untouched would let stack garbage
     * decide how arguments are sent -- intermittently, and differently per
     * build.
     */
    panel->init_args_are_cmds = 0;
}

void nd_panel_offsets(const nd_panel *panel, nd_coord *col, nd_coord *row)
{
    nd_coord cs, rs, spare_x, spare_y;

    if (!panel || !col || !row) return;

    cs = panel->cfg.col_start;
    rs = panel->cfg.row_start;

    /*
     * The visible window sits inside a larger controller memory. Rotating by
     * 180 moves the window to the opposite side, so the offset becomes the
     * SLACK on the far edge rather than the configured value.
     *
     * Concretely, a 240x280 ST7789 module is a 240x320 controller with the
     * window at row 20, leaving 320 - 280 - 20 = 20 rows of slack below. For
     * a 135x240 module on the same controller the numbers are 52/53 across
     * and 40/40 down -- not symmetric -- so reusing the configured value in
     * every rotation shifts the image by a pixel in two of the four. That
     * asymmetry is exactly why this lives in one place instead of in each
     * driver's rotation handler.
     */
    spare_x = (nd_coord)(panel->cfg.mem_width  - panel->cfg.width  - cs);
    spare_y = (nd_coord)(panel->cfg.mem_height - panel->cfg.height - rs);
    if (spare_x < 0) spare_x = 0;
    if (spare_y < 0) spare_y = 0;

    switch (panel->rotation) {
    case ND_ROT_0:   *col = cs;      *row = rs;      break;
    case ND_ROT_90:  *col = rs;      *row = spare_x; break;
    case ND_ROT_180: *col = spare_x; *row = spare_y; break;
    case ND_ROT_270: *col = spare_y; *row = cs;      break;
    default:         *col = cs;      *row = rs;      break;
    }
}
