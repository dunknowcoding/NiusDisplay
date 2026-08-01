/*
 * NiusDisplay - NiusUI widget toolkit.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 */

#include "nd_ui.h"

const nd_ui_theme nd_ui_theme_dark = {
    ND_RGB(16, 18, 24),      /* bg       */
    ND_RGB(230, 232, 238),   /* fg       */
    ND_RGB(56, 120, 232),    /* accent   */
    ND_RGB(70, 76, 90),      /* border   */
    ND_RGB(96, 100, 112)     /* disabled */
};

/*
 * On a 1bpp panel every colour collapses to black or white, so a themed
 * palette would render as a uniform block. This one is chosen so that each
 * element still reads: borders and text white, fills black.
 */
const nd_ui_theme nd_ui_theme_mono = {
    ND_BLACK, ND_WHITE, ND_WHITE, ND_WHITE, ND_WHITE
};

static const nd_ui_theme *theme_of(const nd_widget *w)
{
    return w->theme ? w->theme : &nd_ui_theme_dark;
}

static nd_bool inside(const nd_rect *r, nd_coord x, nd_coord y)
{
    return (nd_bool)(x >= r->x && y >= r->y &&
                     x < (nd_coord)(r->x + r->w) &&
                     y < (nd_coord)(r->y + r->h));
}

/* Centre a string in a rectangle. Measured rather than guessed, because a
   guessed centre drifts as soon as the text or the font changes. */
static void draw_centred(nd_gfx *g, const nd_rect *r, const char *s,
                         nd_color c)
{
    nd_text_state t;
    nd_coord tw, th;

    if (!s || !s[0]) return;

    nd_text_init(&t, &nd_font5x7);
    nd_text_set_color(&t, c, 0, ND_FALSE);
    t.wrap = ND_FALSE;

    tw = nd_text_width(&t, s);
    th = nd_text_height(&t);
    nd_text_set_cursor(&t,
                       (nd_coord)(r->x + (r->w - tw) / 2),
                       (nd_coord)(r->y + (r->h - th) / 2));
    nd_text_print(g, &t, s);
}

/* =====================================================================
 * Screen
 * ===================================================================== */

void nd_screen_init(nd_screen *s, nd_gfx *g, const nd_ui_theme *theme)
{
    if (!s) return;
    s->gfx = g;
    s->count = 0;
    s->theme = theme ? theme : &nd_ui_theme_dark;
    s->captured = 0;
    s->all_dirty = ND_TRUE;
}

nd_result nd_screen_add(nd_screen *s, nd_widget *w)
{
    if (!s || !w) return ND_ERR_PARAM;
    /* Refuse rather than silently dropping: a widget that never appears and
       never errors is a genuinely puzzling thing to debug. */
    if (s->count >= ND_UI_MAX_WIDGETS) return ND_ERR_NOMEM;

    if (!w->theme) w->theme = s->theme;
    w->dirty = ND_TRUE;
    s->widgets[s->count++] = w;
    return ND_OK;
}

void nd_screen_invalidate(nd_screen *s)
{
    nd_u8 i;
    if (!s) return;
    s->all_dirty = ND_TRUE;
    for (i = 0; i < s->count; i++) s->widgets[i]->dirty = ND_TRUE;
}

nd_u8 nd_screen_draw(nd_screen *s)
{
    nd_u8 i, painted = 0;

    if (!s || !s->gfx) return 0;

    if (s->all_dirty) {
        nd_gfx_fill_screen(s->gfx, s->theme->bg);
        s->all_dirty = ND_FALSE;
    }

    for (i = 0; i < s->count; i++) {
        nd_widget *w = s->widgets[i];
        if (!w->dirty || !w->visible) continue;

        /*
         * Clip to the widget before drawing it. Without this a widget with a
         * mistaken size paints over its neighbours, and the symptom -- a
         * button that erases the label next to it -- looks like a layout bug
         * rather than a clipping one.
         */
        nd_gfx_set_clip(s->gfx, w->bounds.x, w->bounds.y,
                        w->bounds.w, w->bounds.h);
        if (w->vt && w->vt->draw) w->vt->draw(w, s->gfx);
        w->dirty = ND_FALSE;
        painted++;
    }

    nd_gfx_clear_clip(s->gfx);
    return painted;
}

void nd_screen_touch(nd_screen *s, nd_coord x, nd_coord y, nd_u8 down)
{
    nd_u8 i;

    if (!s) return;

    /*
     * A widget touched on the way down keeps receiving events until release,
     * even while the finger is outside it. That is what makes dragging off a
     * button CANCEL rather than click, which is what every user expects and
     * what a naive hit-test-per-frame gets wrong.
     */
    if (s->captured) {
        nd_widget *w = s->captured;
        if (w->vt && w->vt->touch) w->vt->touch(w, x, y, down);
        if (!down) s->captured = 0;
        return;
    }

    if (!down) return;

    /* Topmost first: later widgets are drawn over earlier ones, so they must
       also take precedence for input. */
    for (i = s->count; i > 0; i--) {
        nd_widget *w = s->widgets[i - 1];
        if (!w->visible || !w->enabled) continue;
        if (!inside(&w->bounds, x, y)) continue;

        if (w->vt && w->vt->touch && w->vt->touch(w, x, y, down)) {
            s->captured = w;
            return;
        }
    }
}

/* =====================================================================
 * Common widget setup
 * ===================================================================== */

static void widget_base(nd_widget *w, nd_coord x, nd_coord y,
                        nd_coord cw, nd_coord ch, const nd_widget_vt *vt)
{
    w->vt = vt;
    w->bounds.x = x; w->bounds.y = y;
    w->bounds.w = cw; w->bounds.h = ch;
    w->dirty = ND_TRUE;
    w->visible = ND_TRUE;
    w->enabled = ND_TRUE;
    w->pressed = ND_FALSE;
    w->text = 0;
    w->value = 0;
    w->min = 0;
    w->max = 100;
    w->on_event = 0;
    w->theme = 0;
    w->user = 0;
}

void nd_widget_set_value(nd_widget *w, nd_i16 value)
{
    if (!w) return;
    if (value < w->min) value = w->min;
    if (value > w->max) value = w->max;
    /* Only mark dirty on a real change, so a loop writing the same value every
       pass costs nothing at all. */
    if (w->value == value) return;
    w->value = value;
    w->dirty = ND_TRUE;
}

void nd_widget_set_text(nd_widget *w, const char *text)
{
    if (!w) return;
    if (w->text == text) return;
    w->text = text;
    w->dirty = ND_TRUE;
}

void nd_widget_set_enabled(nd_widget *w, nd_u8 enabled)
{
    if (!w || w->enabled == enabled) return;
    w->enabled = enabled;
    w->dirty = ND_TRUE;
}

void nd_widget_set_visible(nd_widget *w, nd_u8 visible)
{
    if (!w || w->visible == visible) return;
    w->visible = visible;
    w->dirty = ND_TRUE;
}

/* =====================================================================
 * Label
 * ===================================================================== */

static void label_draw(nd_widget *w, nd_gfx *g) ND_REENTRANT
{
    const nd_ui_theme *th = theme_of(w);
    nd_gfx_fill_rect(g, w->bounds.x, w->bounds.y, w->bounds.w, w->bounds.h,
                     th->bg);
    draw_centred(g, &w->bounds, w->text,
                 w->enabled ? th->fg : th->disabled);
}

static const nd_widget_vt LABEL_VT = { label_draw, 0 };

void nd_label_init(nd_widget *w, nd_coord x, nd_coord y, nd_coord cw, nd_coord ch,
                   const char *text)
{
    if (!w) return;
    widget_base(w, x, y, cw, ch, &LABEL_VT);
    w->text = text;
}

/* =====================================================================
 * Button
 * ===================================================================== */

static void button_draw(nd_widget *w, nd_gfx *g) ND_REENTRANT
{
    const nd_ui_theme *th = theme_of(w);
    nd_color fill = w->pressed ? th->accent : th->bg;
    nd_color edge = w->enabled ? th->border : th->disabled;
    nd_coord r = (nd_coord)((w->bounds.h < w->bounds.w ? w->bounds.h : w->bounds.w) / 6);

    nd_gfx_fill_round_rect(g, w->bounds.x, w->bounds.y,
                           w->bounds.w, w->bounds.h, r, fill);
    nd_gfx_round_rect(g, w->bounds.x, w->bounds.y,
                      w->bounds.w, w->bounds.h, r, edge);
    draw_centred(g, &w->bounds, w->text,
                 w->enabled ? th->fg : th->disabled);
}

static nd_u8 button_touch(nd_widget *w, nd_coord x, nd_coord y, nd_u8 down) ND_REENTRANT
{
    nd_u8 was = w->pressed;

    if (down) {
        w->pressed = (nd_u8)inside(&w->bounds, x, y);
        if (w->pressed != was) {
            w->dirty = ND_TRUE;
            if (w->pressed && w->on_event) w->on_event(w, ND_UI_PRESSED);
        }
        return 1;
    }

    /* Release. Whether it counts as a click depends on where the finger was
       when it lifted -- dragging off and releasing must NOT fire. */
    w->pressed = ND_FALSE;
    if (was) w->dirty = ND_TRUE;
    if (w->on_event)
        w->on_event(w, inside(&w->bounds, x, y) ? ND_UI_RELEASED : ND_UI_CANCELLED);
    return 1;
}

static const nd_widget_vt BUTTON_VT = { button_draw, button_touch };

void nd_button_init(nd_widget *w, nd_coord x, nd_coord y, nd_coord cw, nd_coord ch,
                    const char *text, nd_ui_handler on_event)
{
    if (!w) return;
    widget_base(w, x, y, cw, ch, &BUTTON_VT);
    w->text = text;
    w->on_event = on_event;
}

/* =====================================================================
 * Progress bar
 * ===================================================================== */

static void progress_draw(nd_widget *w, nd_gfx *g) ND_REENTRANT
{
    const nd_ui_theme *th = theme_of(w);
    nd_coord inner_w = (nd_coord)(w->bounds.w - 2);
    nd_coord fill;

    nd_gfx_fill_rect(g, w->bounds.x, w->bounds.y, w->bounds.w, w->bounds.h, th->bg);
    nd_gfx_rect(g, w->bounds.x, w->bounds.y, w->bounds.w, w->bounds.h, th->border);

    if (w->value <= 0 || inner_w <= 0) return;

    /* Integer maths throughout: no float on the parts this has to run on. */
    fill = (nd_coord)(((nd_i32)inner_w * (nd_i32)w->value) / 100);
    if (fill > inner_w) fill = inner_w;

    nd_gfx_fill_rect(g, (nd_coord)(w->bounds.x + 1), (nd_coord)(w->bounds.y + 1),
                     fill, (nd_coord)(w->bounds.h - 2), th->accent);
}

static const nd_widget_vt PROGRESS_VT = { progress_draw, 0 };

void nd_progress_init(nd_widget *w, nd_coord x, nd_coord y, nd_coord cw, nd_coord ch)
{
    if (!w) return;
    widget_base(w, x, y, cw, ch, &PROGRESS_VT);
}

/* =====================================================================
 * Checkbox
 * ===================================================================== */

static void checkbox_draw(nd_widget *w, nd_gfx *g) ND_REENTRANT
{
    const nd_ui_theme *th = theme_of(w);
    nd_coord box = w->bounds.h;
    nd_color edge = w->enabled ? th->border : th->disabled;

    nd_gfx_fill_rect(g, w->bounds.x, w->bounds.y, w->bounds.w, w->bounds.h, th->bg);
    nd_gfx_rect(g, w->bounds.x, w->bounds.y, box, box, edge);

    if (w->value) {
        /* A tick drawn as two strokes rather than a filled square: on a small
           box a filled square and an empty one are hard to tell apart at a
           glance, where a tick is unmistakable. */
        nd_coord q = (nd_coord)(box / 4);
        nd_gfx_line(g, (nd_coord)(w->bounds.x + q),
                       (nd_coord)(w->bounds.y + box / 2),
                       (nd_coord)(w->bounds.x + box / 2 - 1),
                       (nd_coord)(w->bounds.y + box - q - 1), th->accent);
        nd_gfx_line(g, (nd_coord)(w->bounds.x + box / 2 - 1),
                       (nd_coord)(w->bounds.y + box - q - 1),
                       (nd_coord)(w->bounds.x + box - q),
                       (nd_coord)(w->bounds.y + q), th->accent);
    }

    if (w->text) {
        nd_text_state t;
        nd_text_init(&t, &nd_font5x7);
        nd_text_set_color(&t, w->enabled ? th->fg : th->disabled, 0, ND_FALSE);
        t.wrap = ND_FALSE;
        nd_text_set_cursor(&t, (nd_coord)(w->bounds.x + box + 6),
                           (nd_coord)(w->bounds.y + (box - nd_text_height(&t)) / 2));
        nd_text_print(g, &t, w->text);
    }
}

static nd_u8 checkbox_touch(nd_widget *w, nd_coord x, nd_coord y, nd_u8 down) ND_REENTRANT
{
    if (down) return 1;                       /* act on release, like a button */
    if (inside(&w->bounds, x, y)) {
        w->value = (nd_i16)(w->value ? 0 : 1);
        w->dirty = ND_TRUE;
        if (w->on_event) w->on_event(w, ND_UI_CHANGED);
    }
    return 1;
}

static const nd_widget_vt CHECKBOX_VT = { checkbox_draw, checkbox_touch };

void nd_checkbox_init(nd_widget *w, nd_coord x, nd_coord y, nd_coord size,
                      const char *text, nd_ui_handler on_event)
{
    if (!w) return;
    /* Width covers the box plus its label, so the label is part of the hit
       area -- tapping the text of a checkbox is expected to toggle it. */
    widget_base(w, x, y, (nd_coord)(size + 6 + (text ? 6 * 12 : 0)), size,
                &CHECKBOX_VT);
    w->text = text;
    w->on_event = on_event;
    w->min = 0;
    w->max = 1;
}

/* =====================================================================
 * Slider
 * ===================================================================== */

static nd_coord slider_knob_x(const nd_widget *w)
{
    nd_i32 span = (nd_i32)w->max - (nd_i32)w->min;
    nd_coord track = (nd_coord)(w->bounds.w - w->bounds.h);
    if (span <= 0) return w->bounds.x;
    return (nd_coord)(w->bounds.x +
                      ((nd_i32)track * ((nd_i32)w->value - (nd_i32)w->min)) / span);
}

static void slider_draw(nd_widget *w, nd_gfx *g) ND_REENTRANT
{
    const nd_ui_theme *th = theme_of(w);
    nd_coord knob = w->bounds.h;
    nd_coord ty = (nd_coord)(w->bounds.y + knob / 2 - 2);
    nd_coord kx = slider_knob_x(w);

    nd_gfx_fill_rect(g, w->bounds.x, w->bounds.y, w->bounds.w, w->bounds.h, th->bg);

    /* Track, then the filled portion, then the knob on top. */
    nd_gfx_fill_rect(g, w->bounds.x, ty, w->bounds.w, 4, th->border);
    if (kx > w->bounds.x)
        nd_gfx_fill_rect(g, w->bounds.x, ty, (nd_coord)(kx - w->bounds.x), 4,
                         th->accent);

    nd_gfx_fill_circle(g, (nd_coord)(kx + knob / 2),
                       (nd_coord)(w->bounds.y + knob / 2),
                       (nd_coord)(knob / 2 - 1),
                       w->enabled ? th->fg : th->disabled);
}

static nd_u8 slider_touch(nd_widget *w, nd_coord x, nd_coord y, nd_u8 down) ND_REENTRANT
{
    nd_coord track;
    nd_i32 span, pos;
    nd_i16 v;

    ND_UNUSED(y);
    if (!down) {
        if (w->on_event) w->on_event(w, ND_UI_RELEASED);
        return 1;
    }

    track = (nd_coord)(w->bounds.w - w->bounds.h);
    span = (nd_i32)w->max - (nd_i32)w->min;
    if (track <= 0 || span <= 0) return 1;

    /*
     * The knob centre follows the finger, so the pointer is offset by half a
     * knob. Without that the knob sits to the right of where the user is
     * touching, which feels subtly wrong in a way people notice but rarely
     * articulate.
     */
    pos = (nd_i32)x - (nd_i32)w->bounds.x - (nd_i32)(w->bounds.h / 2);
    if (pos < 0) pos = 0;
    if (pos > track) pos = track;

    v = (nd_i16)(w->min + (pos * span) / track);
    if (v != w->value) {
        w->value = v;
        w->dirty = ND_TRUE;
        if (w->on_event) w->on_event(w, ND_UI_CHANGED);
    }
    return 1;
}

static const nd_widget_vt SLIDER_VT = { slider_draw, slider_touch };

void nd_slider_init(nd_widget *w, nd_coord x, nd_coord y, nd_coord cw, nd_coord ch,
                    nd_i16 min, nd_i16 max, nd_ui_handler on_event)
{
    if (!w) return;
    widget_base(w, x, y, cw, ch, &SLIDER_VT);
    w->min = min;
    w->max = max;
    w->value = min;
    w->on_event = on_event;
}
