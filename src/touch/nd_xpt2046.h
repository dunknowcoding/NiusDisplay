/*
 * NiusDisplay - XPT2046 resistive touch controller.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * The controller on nearly every 2.4"/2.8"/3.2" resistive TFT shield and on
 * the ESP32 "Cheap Yellow Display". Also sold as the ADS7843, XPT2046 and
 * TSC2046, which are register-compatible.
 *
 * IT SHARES THE DISPLAY'S SPI BUS but wants a much slower clock: the panel
 * runs happily at 40 MHz while this part is specified to 2 MHz. Leaving the
 * bus at display speed is the single most common cause of touch coordinates
 * that jitter wildly or read as nonsense, and it looks like a calibration
 * problem rather than a clock one.
 *
 * It reports RAW ADC COUNTS, not pixels, and the mapping differs per panel
 * because it depends on the resistive film. Calibration is mandatory, not a
 * refinement.
 */

#ifndef ND_XPT2046_H
#define ND_XPT2046_H

#include "../core/nd_touch.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * `irq` may be ND_PIN_NONE, but providing it is worth doing: without it every
 * check costs an SPI transaction on the bus the display is also using.
 */
nd_result nd_xpt2046_init(nd_touch *t, nd_bus *bus, nd_pin irq);

/* Raw ADC reading, for running a calibration routine. Returns ND_FALSE when
   nothing is being touched. */
nd_bool nd_xpt2046_read_raw(nd_touch *t, nd_u16 *raw_x, nd_u16 *raw_y);

#ifdef __cplusplus
}
#endif

#endif /* ND_XPT2046_H */
