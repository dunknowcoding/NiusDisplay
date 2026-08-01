/*
 * NiusDisplay - touch input abstraction.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 */

#include "nd_touch.h"

void nd_touch_set_display(nd_touch *t, nd_coord w, nd_coord h, nd_u8 rotation)
{
    if (!t) return;
    t->width = w;
    t->height = h;
    t->rotation = (nd_u8)(rotation & 3u);
}

void nd_touch_set_calibration(nd_touch *t, const nd_touch_calib *c)
{
    if (!t || !c) return;
    t->calib = *c;
}

nd_result nd_touch_calibrate_2pt(nd_touch *t,
                                 nd_coord screen_x1, nd_coord screen_y1,
                                 nd_u16 raw_x1, nd_u16 raw_y1,
                                 nd_coord screen_x2, nd_coord screen_y2,
                                 nd_u16 raw_x2, nd_u16 raw_y2)
{
    nd_i32 dsx, dsy, drx, dry;

    if (!t) return ND_ERR_PARAM;

    dsx = (nd_i32)screen_x2 - (nd_i32)screen_x1;
    dsy = (nd_i32)screen_y2 - (nd_i32)screen_y1;
    drx = (nd_i32)raw_x2 - (nd_i32)raw_x1;
    dry = (nd_i32)raw_y2 - (nd_i32)raw_y1;

    if (dsx == 0 || dsy == 0) return ND_ERR_PARAM;

    /*
     * Reject readings too close together to extrapolate from. This happens
     * when the user taps nearly the same spot twice, or when the panel is not
     * responding and both reads returned the same value. Accepting it produces
     * an enormous scale factor and a mapping that looks like a driver fault
     * rather than a bad calibration.
     */
    if (drx > -64 && drx < 64) return ND_ERR_PARAM;
    if (dry > -64 && dry < 64) return ND_ERR_PARAM;

    /*
     * Extrapolate the raw values at screen 0 and at the far edge. The two
     * calibration points are normally inset from the corners -- touching an
     * exact corner is unreliable -- so the extremes have to be projected out
     * rather than taken directly.
     */
    {
        nd_i32 raw_at_0x = (nd_i32)raw_x1 - (drx * (nd_i32)screen_x1) / dsx;
        nd_i32 raw_at_wx = raw_at_0x + (drx * (nd_i32)t->width) / dsx;
        nd_i32 raw_at_0y = (nd_i32)raw_y1 - (dry * (nd_i32)screen_y1) / dsy;
        nd_i32 raw_at_hy = raw_at_0y + (dry * (nd_i32)t->height) / dsy;

        /* A negative or descending span is normal: it means the axis is
           inverted, which is recorded rather than clamped away. */
        t->calib.invert_x = (nd_u8)(raw_at_wx < raw_at_0x);
        t->calib.invert_y = (nd_u8)(raw_at_hy < raw_at_0y);

        if (t->calib.invert_x) {
            t->calib.raw_x_min = (nd_u16)(raw_at_wx < 0 ? 0 : raw_at_wx);
            t->calib.raw_x_max = (nd_u16)(raw_at_0x < 0 ? 0 : raw_at_0x);
        } else {
            t->calib.raw_x_min = (nd_u16)(raw_at_0x < 0 ? 0 : raw_at_0x);
            t->calib.raw_x_max = (nd_u16)(raw_at_wx < 0 ? 0 : raw_at_wx);
        }
        if (t->calib.invert_y) {
            t->calib.raw_y_min = (nd_u16)(raw_at_hy < 0 ? 0 : raw_at_hy);
            t->calib.raw_y_max = (nd_u16)(raw_at_0y < 0 ? 0 : raw_at_0y);
        } else {
            t->calib.raw_y_min = (nd_u16)(raw_at_0y < 0 ? 0 : raw_at_0y);
            t->calib.raw_y_max = (nd_u16)(raw_at_hy < 0 ? 0 : raw_at_hy);
        }
    }

    t->calib.valid = ND_TRUE;
    return ND_OK;
}

nd_bool nd_touch_pending(const nd_touch *t)
{
    if (!t) return ND_FALSE;
    /*
     * Without an IRQ line there is no way to know without asking, so the
     * caller must poll. Saying "yes" is honest: it means "you will have to
     * look", not "there is a touch".
     */
    if (t->irq == ND_PIN_NONE) return ND_TRUE;
    /* These controllers assert the line LOW while touched. */
    return (nd_bool)(nd_hal_gpio_read(t->irq) == ND_LOW);
}

/* Map one raw axis reading onto a pixel range. */
static nd_coord map_axis(nd_u16 raw, nd_u16 lo, nd_u16 hi,
                         nd_coord span, nd_u8 invert)
{
    nd_i32 v;

    if (hi <= lo) return 0;
    if (raw <= lo) v = 0;
    else if (raw >= hi) v = span - 1;
    else v = ((nd_i32)(raw - lo) * (nd_i32)(span - 1)) / (nd_i32)(hi - lo);

    if (invert) v = (nd_i32)(span - 1) - v;
    if (v < 0) v = 0;
    if (v > span - 1) v = span - 1;
    return (nd_coord)v;
}

/*
 * Apply display rotation to an already-pixel coordinate.
 *
 * This is the step most touch code forgets, and the symptom is memorable:
 * buttons that work in portrait and land somewhere else entirely in
 * landscape. Doing it here means UI code never has to think about it.
 */
static void rotate_point(nd_u8 rotation, nd_coord w, nd_coord h,
                         nd_coord *x, nd_coord *y)
{
    nd_coord ix = *x, iy = *y;

    switch (rotation) {
    case ND_ROT_90:
        *x = (nd_coord)(h - 1 - iy);
        *y = ix;
        break;
    case ND_ROT_180:
        *x = (nd_coord)(w - 1 - ix);
        *y = (nd_coord)(h - 1 - iy);
        break;
    case ND_ROT_270:
        *x = iy;
        *y = (nd_coord)(w - 1 - ix);
        break;
    default:
        break;
    }
}

nd_result nd_touch_read(nd_touch *t, nd_touch_state *out)
{
    nd_result r;
    nd_u8 i;

    if (!t || !out || !t->vt) return ND_ERR_PARAM;

    out->count = 0;

    /*
     * An uncalibrated resistive panel cannot produce coordinates, so it says
     * so. Returning raw ADC counts dressed as pixels would put touches in
     * plausible-looking wrong places and send the user hunting through their
     * UI code instead of calling the calibration routine.
     */
    if (t->resistive && !t->calib.valid) return ND_ERR_UNSUPPORTED;

    r = t->vt->read(t, out);
    if (r != ND_OK) return r;

    for (i = 0; i < out->count && i < ND_TOUCH_MAX_POINTS; i++) {
        nd_coord x, y;

        if (t->resistive) {
            nd_u16 rx = (nd_u16)out->p[i].x;
            nd_u16 ry = (nd_u16)out->p[i].y;

            /* The touch film is often mounted rotated relative to the glass,
               so the digitiser's X is the display's Y. A property of the
               assembled module, not of either chip. */
            if (t->calib.swap_xy) { nd_u16 tmp = rx; rx = ry; ry = tmp; }

            x = map_axis(rx, t->calib.raw_x_min, t->calib.raw_x_max,
                         t->width, t->calib.invert_x);
            y = map_axis(ry, t->calib.raw_y_min, t->calib.raw_y_max,
                         t->height, t->calib.invert_y);
        } else {
            /* Capacitive parts already report pixels in the panel's frame. */
            x = out->p[i].x;
            y = out->p[i].y;
            if (t->calib.swap_xy) { nd_coord tmp = x; x = y; y = tmp; }
        }

        rotate_point(t->rotation, t->width, t->height, &x, &y);
        out->p[i].x = x;
        out->p[i].y = y;
    }

    return ND_OK;
}

nd_bool nd_touch_get(nd_touch *t, nd_coord *x, nd_coord *y)
{
    nd_touch_state st;

    if (!t || !x || !y) return ND_FALSE;
    if (!nd_touch_pending(t)) return ND_FALSE;
    if (nd_touch_read(t, &st) != ND_OK) return ND_FALSE;
    if (st.count == 0) return ND_FALSE;

    *x = st.p[0].x;
    *y = st.p[0].y;
    return ND_TRUE;
}
