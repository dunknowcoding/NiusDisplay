/*
 * NiusDisplay - touch input abstraction.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Touch panels divide into two kinds that behave nothing alike, and pretending
 * otherwise is why so much touch code is fragile:
 *
 *   RESISTIVE (XPT2046, TSC2007, NS2009)
 *     A voltage divider. Reports raw ADC counts, not pixels, and the mapping
 *     from counts to pixels differs PER PANEL -- it depends on the resistive
 *     film, not the controller -- so it MUST be calibrated. Values drift with
 *     temperature and pressure. One touch point only.
 *
 *   CAPACITIVE (FT6x36, GT911, CST816S)
 *     Reports pixel coordinates directly, already in the panel's frame, and
 *     needs no calibration. Usually several touch points, and an interrupt
 *     line that matters: polling I2C at speed is how these panels end up
 *     starving the rest of a sketch.
 *
 * The unified layer below reports pixels either way, and applies rotation, so
 * that UI code never sees the difference. What it does NOT do is pretend a
 * resistive panel is calibrated when it is not -- an uncalibrated read returns
 * ND_ERR_UNSUPPORTED rather than plausible nonsense.
 */

#ifndef ND_TOUCH_H
#define ND_TOUCH_H

#include "nd_types.h"
#include "nd_bus.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef ND_TOUCH_MAX_POINTS
#define ND_TOUCH_MAX_POINTS 5
#endif

typedef struct {
    nd_coord x, y;
    nd_u8    id;        /* stable across frames on multi-touch controllers */
    nd_u8    pressure;  /* 0 on capacitive parts, which do not measure it  */
} nd_touch_point;

typedef struct {
    nd_u8 count;
    nd_touch_point p[ND_TOUCH_MAX_POINTS];
} nd_touch_state;

/*
 * Calibration for resistive panels: the raw ADC values seen at the extremes.
 *
 * `swap_xy` exists because the touch film is frequently mounted rotated
 * relative to the glass, so X on the digitiser is Y on the display. That is a
 * property of the assembled module, not of either chip.
 */
typedef struct {
    nd_u16 raw_x_min, raw_x_max;
    nd_u16 raw_y_min, raw_y_max;
    nd_u8  swap_xy;
    nd_u8  invert_x;
    nd_u8  invert_y;
    nd_u8  valid;       /* zero until calibrated; reads fail rather than lie */
} nd_touch_calib;

typedef struct nd_touch nd_touch;

typedef struct {
    nd_result (*init)(nd_touch *) ND_REENTRANT;
    /* Fill `out` with whatever is currently pressed. Reports raw counts on
       resistive parts and pixels on capacitive ones; the layer above
       normalises. */
    nd_result (*read)(nd_touch *, nd_touch_state *out) ND_REENTRANT;
    nd_result (*sleep)(nd_touch *, nd_u8 on) ND_REENTRANT;
} nd_touch_vt;

struct nd_touch {
    const nd_touch_vt *vt;
    nd_bus  *bus;

    nd_pin   irq;       /* ND_PIN_NONE means polling; see nd_touch_pending */
    nd_pin   rst;

    nd_u8    resistive; /* nd_bool: needs calibration */
    nd_coord width;     /* display size, for mapping and rotation */
    nd_coord height;
    nd_u8    rotation;

    nd_touch_calib calib;
    void    *state;
};

/* --- setup ------------------------------------------------------------ */

/*
 * Tell the touch layer the display it sits on. Rotation is applied to touch
 * coordinates here, so a UI that rotates the screen does not have to rotate
 * its hit-testing too -- forgetting that is the classic "buttons work in
 * portrait but not landscape" bug.
 */
void nd_touch_set_display(nd_touch *t, nd_coord w, nd_coord h, nd_u8 rotation);

void nd_touch_set_calibration(nd_touch *t, const nd_touch_calib *c);

/*
 * Two-point calibration from the raw values read while the user touches two
 * known screen positions. Returns ND_ERR_PARAM if the two raw readings are too
 * close to separate, which happens when the user taps the same spot twice or
 * the panel is not responding -- accepting it would produce a wildly wrong
 * mapping that looks like a driver fault.
 */
nd_result nd_touch_calibrate_2pt(nd_touch *t,
                                 nd_coord screen_x1, nd_coord screen_y1,
                                 nd_u16 raw_x1, nd_u16 raw_y1,
                                 nd_coord screen_x2, nd_coord screen_y2,
                                 nd_u16 raw_x2, nd_u16 raw_y2);

/* --- reading ---------------------------------------------------------- */

/*
 * Whether the panel is reporting a touch, without doing a bus transaction.
 * With an IRQ pin this is a pin read; without one it always returns true and
 * the caller pays for a poll. Capacitive panels on a shared I2C bus really do
 * benefit from the pin.
 */
nd_bool nd_touch_pending(const nd_touch *t);

/*
 * Read, normalise to display pixels, and apply rotation.
 *
 * Returns ND_ERR_UNSUPPORTED for an uncalibrated resistive panel rather than
 * returning raw ADC counts dressed up as coordinates.
 */
nd_result nd_touch_read(nd_touch *t, nd_touch_state *out);

/* Convenience: the first point only, which is what most sketches want. */
nd_bool nd_touch_get(nd_touch *t, nd_coord *x, nd_coord *y);

#ifdef __cplusplus
}
#endif

#endif /* ND_TOUCH_H */
