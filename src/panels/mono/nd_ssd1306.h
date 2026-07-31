/*
 * NiusDisplay - SSD1306 and SH1106 monochrome OLED driver.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * One driver for both controllers, because they are sold as the same part.
 * A 1.3" "SSD1306" is very often an SH1106, and the difference is invisible
 * until it is on the bench:
 *
 *   SSD1306   128 columns of memory, 128 visible. Has a charge pump (0x8D)
 *             and horizontal addressing mode (0x20).
 *   SH1106    132 columns of memory, 128 visible, so a col_start of 2. Uses
 *             a DC-DC control command (0xAD) instead, and has NO addressing
 *             mode command -- it is page-addressed only, so each page must be
 *             positioned explicitly before its data.
 *
 * Driving an SH1106 as an SSD1306 gives a two-pixel horizontal offset with a
 * band of noise down one edge. That is the single most common monochrome OLED
 * complaint, and it is why these are separate entries in the module database
 * rather than one "128x64 OLED".
 *
 * Both are 1bpp and page-addressed, so they suit ND_RENDER_PAGE: one band of
 * 8 rows is 128 octets, against 1 KB for a whole frame. That is what makes a
 * 128x64 display usable on a part with 2 KB of RAM.
 */

#ifndef ND_SSD1306_H
#define ND_SSD1306_H

#include "../../core/nd_panel.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * `cfg.mem_width` selects the behaviour: 132 means SH1106, anything else
 * means SSD1306. Taking it from the geometry rather than a separate flag
 * means the module database already carries the answer, and there is no way
 * to set a geometry that disagrees with the controller type.
 */
nd_result nd_ssd1306_init(nd_panel *panel, nd_bus *bus, const nd_panel_cfg *cfg);

void nd_ssd1306_cfg_128x64(nd_panel_cfg *cfg);
void nd_ssd1306_cfg_128x32(nd_panel_cfg *cfg);
void nd_sh1106_cfg_128x64(nd_panel_cfg *cfg);

/* Panel contrast, 0..255. Maps to setBrightness() in the Arduino API. */
nd_result nd_ssd1306_set_contrast(nd_panel *panel, nd_u8 contrast);

#ifdef __cplusplus
}
#endif

#endif /* ND_SSD1306_H */
