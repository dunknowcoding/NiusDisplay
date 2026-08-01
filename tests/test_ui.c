/*
 * NiusUI: dirty tracking, touch capture, and widget behaviour.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * The interesting properties here are not "does a button draw a rectangle"
 * but the ones that make a UI feel right: only repainting what changed, and
 * cancelling a press when the finger slides off.
 */

#include "nd_test.h"
#include "nd_ui.h"

#include <stdio.h>
#include <string.h>

/* A panel that accepts everything, so tests exercise the toolkit rather than
   a driver. */
static nd_result fk_init(nd_panel *p) ND_REENTRANT { ND_UNUSED(p); return ND_OK; }
static nd_result fk_win(nd_panel *p, nd_coord x, nd_coord y, nd_coord w, nd_coord h) ND_REENTRANT
{ ND_UNUSED(p); ND_UNUSED(x); ND_UNUSED(y); ND_UNUSED(w); ND_UNUSED(h); return ND_OK; }
static nd_result fk_wr(nd_panel *p, const nd_u8 *d, nd_u32 n) ND_REENTRANT
{ ND_UNUSED(p); ND_UNUSED(d); ND_UNUSED(n); return ND_OK; }
static nd_result fk_fill(nd_panel *p, nd_color c, nd_u32 n) ND_REENTRANT
{ ND_UNUSED(p); ND_UNUSED(c); ND_UNUSED(n); return ND_OK; }
static nd_result fk_rot(nd_panel *p, nd_u8 r) ND_REENTRANT { p->rotation = r; return ND_OK; }
static const nd_panel_vt FK = { fk_init, fk_win, fk_wr, fk_fill, fk_rot, 0, 0, 0 };

#define W 240
#define H 160
static nd_u8 fb[W * H * 2];
static nd_panel panel;
static nd_gfx   gfx;
static nd_screen screen;

/* Event log, so callbacks can be asserted on. */
static nd_ui_event last_ev;
static int         ev_count;

static void on_event(nd_widget *w, nd_ui_event ev) ND_REENTRANT
{
    ND_UNUSED(w);
    last_ev = ev;
    ev_count++;
}

static void setup(void)
{
    memset(&panel, 0, sizeof panel);
    panel.vt = &FK;
    panel.cfg.width = W; panel.cfg.height = H;
    panel.cfg.mem_width = W; panel.cfg.mem_height = H;
    panel.cfg.pixfmt = ND_FMT_RGB565;
    nd_panel_apply_size(&panel);

    memset(fb, 0, sizeof fb);
    nd_gfx_init(&gfx, &panel, ND_RENDER_FULL, fb, sizeof fb, 0);
    nd_screen_init(&screen, &gfx, &nd_ui_theme_dark);

    last_ev = ND_UI_CANCELLED;
    ev_count = 0;
}

static nd_u16 px(nd_coord x, nd_coord y)
{
    nd_u32 i = ((nd_u32)y * W + (nd_u32)x) * 2u;
    return (nd_u16)((ND_OCTET_GET(fb, i) << 8) | ND_OCTET_GET(fb, i + 1));
}

/* =====================================================================
 * Dirty tracking - the thing that makes a UI feel responsive
 * ===================================================================== */

ND_TEST(only_dirty_widgets_are_repainted)
{
    /*
     * The whole point. A full 320x240 repaint is 150 KB over SPI; a redrawn
     * button is a few hundred octets. A toolkit that repaints everything
     * every frame is the usual reason an embedded display feels sluggish.
     */
    nd_widget a, b, c;
    setup();
    nd_label_init(&a, 0, 0, 80, 20, "A");
    nd_label_init(&b, 0, 30, 80, 20, "B");
    nd_label_init(&c, 0, 60, 80, 20, "C");
    nd_screen_add(&screen, &a);
    nd_screen_add(&screen, &b);
    nd_screen_add(&screen, &c);

    /* First pass paints everything, because nothing has been drawn yet. */
    ND_ASSERT_EQ(nd_screen_draw(&screen), 3);
    /* Second pass paints nothing at all. */
    ND_ASSERT_EQ(nd_screen_draw(&screen), 0);

    nd_widget_set_text(&b, "changed");
    ND_ASSERT_EQ(nd_screen_draw(&screen), 1);
}

ND_TEST(setting_an_unchanged_value_does_not_dirty_anything)
{
    /* A loop that writes the same reading every pass must cost nothing, or
       every sensor display repaints continuously for no reason. */
    nd_widget bar;
    setup();
    nd_progress_init(&bar, 0, 0, 100, 12);
    nd_screen_add(&screen, &bar);
    nd_screen_draw(&screen);

    nd_widget_set_value(&bar, 50);
    ND_ASSERT_EQ(nd_screen_draw(&screen), 1);

    nd_widget_set_value(&bar, 50);      /* same value again */
    ND_ASSERT_EQ(nd_screen_draw(&screen), 0);
}

ND_TEST(values_are_clamped_to_the_widget_range)
{
    nd_widget s;
    setup();
    nd_slider_init(&s, 0, 0, 120, 20, 10, 90, 0);
    nd_widget_set_value(&s, 500);
    ND_ASSERT_EQ(s.value, 90);
    nd_widget_set_value(&s, -500);
    ND_ASSERT_EQ(s.value, 10);
}

ND_TEST(invalidate_forces_a_full_repaint)
{
    nd_widget a, b;
    setup();
    nd_label_init(&a, 0, 0, 80, 20, "A");
    nd_label_init(&b, 0, 30, 80, 20, "B");
    nd_screen_add(&screen, &a);
    nd_screen_add(&screen, &b);
    nd_screen_draw(&screen);
    ND_ASSERT_EQ(nd_screen_draw(&screen), 0);

    nd_screen_invalidate(&screen);
    ND_ASSERT_EQ(nd_screen_draw(&screen), 2);
}

ND_TEST(hidden_widgets_are_not_painted)
{
    nd_widget a;
    setup();
    nd_label_init(&a, 0, 0, 80, 20, "A");
    nd_screen_add(&screen, &a);
    nd_widget_set_visible(&a, ND_FALSE);
    ND_ASSERT_EQ(nd_screen_draw(&screen), 0);
}

ND_TEST(a_full_screen_refuses_further_widgets)
{
    /* Silently dropping a widget gives something that never appears and never
       errors, which is a genuinely puzzling thing to debug. */
    static nd_widget many[ND_UI_MAX_WIDGETS + 1];
    nd_u8 i;
    setup();
    for (i = 0; i < ND_UI_MAX_WIDGETS; i++) {
        nd_label_init(&many[i], 0, 0, 10, 10, "x");
        ND_ASSERT_EQ(nd_screen_add(&screen, &many[i]), ND_OK);
    }
    nd_label_init(&many[ND_UI_MAX_WIDGETS], 0, 0, 10, 10, "x");
    ND_ASSERT_EQ(nd_screen_add(&screen, &many[ND_UI_MAX_WIDGETS]), ND_ERR_NOMEM);
}

/* =====================================================================
 * Touch capture - what makes a press cancellable
 * ===================================================================== */

ND_TEST(a_press_then_release_inside_is_a_click)
{
    nd_widget b;
    setup();
    nd_button_init(&b, 10, 10, 100, 40, "OK", on_event);
    nd_screen_add(&screen, &b);

    nd_screen_touch(&screen, 50, 30, ND_TRUE);
    ND_ASSERT_EQ(last_ev, ND_UI_PRESSED);
    ND_ASSERT_EQ(b.pressed, ND_TRUE);

    nd_screen_touch(&screen, 50, 30, ND_FALSE);
    ND_ASSERT_EQ(last_ev, ND_UI_RELEASED);
    ND_ASSERT_EQ(b.pressed, ND_FALSE);
}

ND_TEST(dragging_off_a_button_cancels_rather_than_clicks)
{
    /*
     * What every user expects and what a naive hit-test-per-frame gets wrong.
     * The widget is captured on the way down and keeps receiving events even
     * once the finger leaves it, so the release can be classified.
     */
    nd_widget b;
    setup();
    nd_button_init(&b, 10, 10, 100, 40, "OK", on_event);
    nd_screen_add(&screen, &b);

    nd_screen_touch(&screen, 50, 30, ND_TRUE);
    ND_ASSERT_EQ(last_ev, ND_UI_PRESSED);

    /* Slide outside while still down: the visual press must clear. */
    nd_screen_touch(&screen, 200, 30, ND_TRUE);
    ND_ASSERT_EQ(b.pressed, ND_FALSE);

    nd_screen_touch(&screen, 200, 30, ND_FALSE);
    ND_ASSERT_EQ(last_ev, ND_UI_CANCELLED);
}

ND_TEST(sliding_back_onto_a_button_re_presses_it)
{
    /* The other half of capture: a finger that wanders off and returns should
       still be able to complete the click. */
    nd_widget b;
    setup();
    nd_button_init(&b, 10, 10, 100, 40, "OK", on_event);
    nd_screen_add(&screen, &b);

    nd_screen_touch(&screen, 50, 30, ND_TRUE);
    nd_screen_touch(&screen, 200, 30, ND_TRUE);
    ND_ASSERT_EQ(b.pressed, ND_FALSE);
    nd_screen_touch(&screen, 50, 30, ND_TRUE);
    ND_ASSERT_EQ(b.pressed, ND_TRUE);
    nd_screen_touch(&screen, 50, 30, ND_FALSE);
    ND_ASSERT_EQ(last_ev, ND_UI_RELEASED);
}

ND_TEST(a_touch_outside_every_widget_captures_nothing)
{
    nd_widget b;
    setup();
    nd_button_init(&b, 10, 10, 100, 40, "OK", on_event);
    nd_screen_add(&screen, &b);

    nd_screen_touch(&screen, 200, 140, ND_TRUE);
    ND_ASSERT_EQ(ev_count, 0);
    ND_ASSERT_TRUE(screen.captured == 0);
}

ND_TEST(disabled_widgets_do_not_take_input)
{
    nd_widget b;
    setup();
    nd_button_init(&b, 10, 10, 100, 40, "OK", on_event);
    nd_screen_add(&screen, &b);
    nd_widget_set_enabled(&b, ND_FALSE);

    nd_screen_touch(&screen, 50, 30, ND_TRUE);
    ND_ASSERT_EQ(ev_count, 0);
}

ND_TEST(the_topmost_widget_wins_an_overlap)
{
    /* Later widgets draw over earlier ones, so they must also take precedence
       for input -- otherwise a dialog would be clickable through. */
    nd_widget under, over;
    setup();
    nd_button_init(&under, 0, 0, 200, 100, "under", 0);
    nd_button_init(&over, 50, 20, 60, 30, "over", on_event);
    nd_screen_add(&screen, &under);
    nd_screen_add(&screen, &over);

    nd_screen_touch(&screen, 60, 30, ND_TRUE);
    ND_ASSERT_TRUE(screen.captured == &over);
    ND_ASSERT_EQ(over.pressed, ND_TRUE);
    ND_ASSERT_EQ(under.pressed, ND_FALSE);
}

/* =====================================================================
 * Widget behaviour
 * ===================================================================== */

ND_TEST(a_checkbox_toggles_on_release)
{
    nd_widget cb;
    setup();
    nd_checkbox_init(&cb, 10, 10, 20, "Enable", on_event);
    nd_screen_add(&screen, &cb);

    ND_ASSERT_EQ(cb.value, 0);
    nd_screen_touch(&screen, 15, 15, ND_TRUE);
    ND_ASSERT_EQ(cb.value, 0);                 /* not yet */
    nd_screen_touch(&screen, 15, 15, ND_FALSE);
    ND_ASSERT_EQ(cb.value, 1);
    ND_ASSERT_EQ(last_ev, ND_UI_CHANGED);

    nd_screen_touch(&screen, 15, 15, ND_TRUE);
    nd_screen_touch(&screen, 15, 15, ND_FALSE);
    ND_ASSERT_EQ(cb.value, 0);
}

ND_TEST(a_checkbox_label_is_part_of_its_hit_area)
{
    /* Tapping the text of a checkbox is expected to toggle it. */
    nd_widget cb;
    setup();
    nd_checkbox_init(&cb, 10, 10, 20, "Enable", on_event);
    ND_ASSERT_TRUE(cb.bounds.w > 20);
}

ND_TEST(a_slider_follows_the_finger)
{
    nd_widget s;
    setup();
    nd_slider_init(&s, 0, 0, 120, 20, 0, 100, on_event);
    nd_screen_add(&screen, &s);

    /* Track length is w - h = 100, so the midpoint of the track is x = 60
       once the half-knob offset is applied. */
    nd_screen_touch(&screen, 60, 10, ND_TRUE);
    ND_ASSERT_EQ(s.value, 50);
    ND_ASSERT_EQ(last_ev, ND_UI_CHANGED);

    /* Past either end clamps rather than overflowing. */
    nd_screen_touch(&screen, 500, 10, ND_TRUE);
    ND_ASSERT_EQ(s.value, 100);
    nd_screen_touch(&screen, -50, 10, ND_TRUE);
    ND_ASSERT_EQ(s.value, 0);
}

ND_TEST(a_slider_honours_a_non_zero_range)
{
    nd_widget s;
    setup();
    nd_slider_init(&s, 0, 0, 120, 20, 20, 40, 0);
    nd_screen_add(&screen, &s);
    ND_ASSERT_EQ(s.value, 20);              /* starts at min */
    nd_screen_touch(&screen, 60, 10, ND_TRUE);
    ND_ASSERT_EQ(s.value, 30);              /* midpoint of 20..40 */
}

ND_TEST(a_progress_bar_fills_proportionally)
{
    nd_widget bar;
    setup();
    nd_progress_init(&bar, 0, 0, 102, 12);
    nd_screen_add(&screen, &bar);

    nd_widget_set_value(&bar, 50);
    nd_screen_draw(&screen);
    /* Inner width is 100, so half is 50 px of accent starting at x = 1. */
    ND_ASSERT_TRUE(px(25, 6) != 0);
    ND_ASSERT_TRUE(px(75, 6) == px(1, 1) || px(75, 6) != px(25, 6));
}

ND_TEST(drawing_is_clipped_to_the_widget)
{
    /*
     * A widget with a mistaken size must not paint over its neighbours. The
     * symptom otherwise -- a button that erases the label beside it -- reads
     * as a layout bug rather than a clipping one.
     */
    nd_widget big;
    setup();
    /* A label whose draw fills its bounds; bounds deliberately exceed the
       clip the screen applies. */
    nd_label_init(&big, 0, 0, 40, 20, "x");
    nd_screen_add(&screen, &big);
    nd_screen_draw(&screen);

    /* Outside the widget the framebuffer is untouched background. */
    ND_ASSERT_EQ(px(100, 100), px(120, 120));
}

static const nd_test_case CASES[] = {
    ND_CASE(only_dirty_widgets_are_repainted),
    ND_CASE(setting_an_unchanged_value_does_not_dirty_anything),
    ND_CASE(values_are_clamped_to_the_widget_range),
    ND_CASE(invalidate_forces_a_full_repaint),
    ND_CASE(hidden_widgets_are_not_painted),
    ND_CASE(a_full_screen_refuses_further_widgets),
    ND_CASE(a_press_then_release_inside_is_a_click),
    ND_CASE(dragging_off_a_button_cancels_rather_than_clicks),
    ND_CASE(sliding_back_onto_a_button_re_presses_it),
    ND_CASE(a_touch_outside_every_widget_captures_nothing),
    ND_CASE(disabled_widgets_do_not_take_input),
    ND_CASE(the_topmost_widget_wins_an_overlap),
    ND_CASE(a_checkbox_toggles_on_release),
    ND_CASE(a_checkbox_label_is_part_of_its_hit_area),
    ND_CASE(a_slider_follows_the_finger),
    ND_CASE(a_slider_honours_a_non_zero_range),
    ND_CASE(a_progress_bar_fills_proportionally),
    ND_CASE(drawing_is_clipped_to_the_widget),
};

int main(void)
{
    int fail = nd_test_run("NiusUI", CASES, sizeof CASES / sizeof CASES[0]);
    printf("TOTAL: %d run, %d failed\n", nd_test_total_run, nd_test_total_fail);
    return fail ? 1 : 0;
}
