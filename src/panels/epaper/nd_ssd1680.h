/*
 * NiusDisplay - Solomon Systech SSD1680 e-paper controller.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * The controller behind most 1.54", 2.13" and 2.9" black-and-white e-paper
 * modules, and the two- and three-colour variants of the same panels.
 *
 * E-paper is unlike every other device in this library, and the differences
 * are not details:
 *
 *   A REFRESH TAKES SECONDS. A full update is roughly two seconds on these
 *   parts and flashes the panel black and white several times to clear ghost
 *   images. Anything that redraws in a loop will simply appear frozen.
 *
 *   THE PANEL IS BUSY, AND SAYS SO. A BUSY pin is held high while the
 *   controller works, and commands sent during that window are ignored --
 *   silently. Waiting on that pin is not optional, and a driver without a
 *   timeout on the wait will hang forever if the panel is absent.
 *
 *   THE IMAGE PERSISTS WITHOUT POWER. That is the point of the technology,
 *   but it means leaving a panel in a partially refreshed state is visible
 *   indefinitely, and leaving it powered with a static image for days can
 *   damage it. Deep sleep between updates is the normal state, not a power
 *   optimisation.
 *
 *   PARTIAL REFRESH IS FAST BUT ACCUMULATES GHOSTING. Roughly 0.3 s and no
 *   flashing, at the cost of faint remnants of previous content. The usual
 *   discipline is a full refresh every so often to clear it.
 */

#ifndef ND_SSD1680_H
#define ND_SSD1680_H

#include "../../core/nd_panel.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    ND_EPD_FULL = 0,    /* ~2 s, flashes, no ghosting  */
    ND_EPD_PARTIAL      /* ~0.3 s, no flash, ghosts    */
} nd_epd_refresh;

/*
 * `busy` is required. Without it there is no way to know when the controller
 * has finished, and the driver would have to guess with fixed delays that are
 * either too short (commands silently dropped) or wastefully long.
 */
nd_result nd_ssd1680_init(nd_panel *panel, nd_bus *bus, nd_pin busy,
                          const nd_panel_cfg *cfg);

void nd_ssd1680_cfg_200x200(nd_panel_cfg *cfg);   /* 1.54" */
void nd_ssd1680_cfg_122x250(nd_panel_cfg *cfg);   /* 2.13" */
void nd_ssd1680_cfg_128x296(nd_panel_cfg *cfg);   /* 2.9"  */

/* Which waveform the next flush uses. */
void nd_ssd1680_set_refresh(nd_panel *panel, nd_u8 mode);

/*
 * Deep sleep. The image persists, and this is where an e-paper panel should
 * spend nearly all its time: leaving it powered with a static image for days
 * can damage the display.
 *
 * Waking requires a hardware reset, so nd_ssd1680_init must be run again.
 */
nd_result nd_ssd1680_sleep(nd_panel *panel);

/* Milliseconds the last refresh actually waited, for callers that want to
   report progress rather than appear frozen. */
nd_u32 nd_ssd1680_last_refresh_ms(const nd_panel *panel);

#ifdef __cplusplus
}
#endif

#endif /* ND_SSD1680_H */
