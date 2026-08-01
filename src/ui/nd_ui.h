/*
 * NiusDisplay - NiusUI widget toolkit.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * The first layer here that composes the others rather than adding to them:
 * it draws through nd_gfx and takes input from nd_touch, so it works on any
 * pixel-addressable panel and any touch controller without knowing which.
 *
 * THREE CONSTRAINTS SHAPE ALL OF IT, and they are why this is not a
 * miniature version of a desktop toolkit:
 *
 *   NO DYNAMIC ALLOCATION. There is no heap on half the targets, and on the
 *   rest a fragmented heap after hours of running is worse than no heap. A
 *   screen holds an array of pointers to widgets the caller owns, usually
 *   statics. Nothing here calls malloc.
 *
 *   REDRAW IS THE EXPENSIVE THING, not layout. On a 40 MHz SPI bus a full
 *   320x240 repaint is 150 KB and roughly 30 ms; a redrawn button is a few
 *   hundred octets. So every widget tracks whether it is dirty and the screen
 *   repaints only those -- which is the difference between a UI that feels
 *   responsive and one that visibly stutters.
 *
 *   NO VIRTUAL DISPATCH IN C++ TERMS. Widgets use a vtable of function
 *   pointers carrying ND_REENTRANT, because SDCC cannot call a function
 *   through a pointer otherwise. The whole toolkit compiles on an 8051.
 */

#ifndef ND_UI_H
#define ND_UI_H

#include "../core/nd_gfx.h"
#include "../core/nd_text.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef ND_UI_MAX_WIDGETS
#define ND_UI_MAX_WIDGETS 16
#endif

typedef struct nd_widget nd_widget;
typedef struct nd_screen nd_screen;

/* What happened to a widget, delivered to the caller's callback. */
typedef enum {
    ND_UI_PRESSED = 0,
    ND_UI_RELEASED,     /* finger lifted INSIDE the widget: a click */
    ND_UI_CANCELLED,    /* finger lifted outside: not a click       */
    ND_UI_CHANGED       /* a slider or checkbox value moved         */
} nd_ui_event;

typedef void (*nd_ui_handler)(nd_widget *w, nd_ui_event ev) ND_REENTRANT;

typedef struct {
    void (*draw)(nd_widget *, nd_gfx *) ND_REENTRANT;
    /* Return non-zero if the widget consumed the point. */
    nd_u8 (*touch)(nd_widget *, nd_coord x, nd_coord y, nd_u8 down) ND_REENTRANT;
} nd_widget_vt;

/*
 * Theme. One struct rather than per-widget colours, because a coherent look
 * comes from sharing them and because eight colours per widget would dominate
 * RAM on the targets this has to fit.
 */
typedef struct {
    nd_color bg;
    nd_color fg;
    nd_color accent;        /* pressed state, slider fill, checkbox tick */
    nd_color border;
    nd_color disabled;
} nd_ui_theme;

struct nd_widget {
    const nd_widget_vt *vt;
    nd_rect   bounds;

    nd_u8     dirty;        /* needs repainting */
    nd_u8     visible;
    nd_u8     enabled;
    nd_u8     pressed;

    const char   *text;
    nd_i16        value;    /* slider position, checkbox state, bar percent */
    nd_i16        min, max;

    nd_ui_handler on_event;
    const nd_ui_theme *theme;
    void         *user;     /* caller's context; never touched here */
};

struct nd_screen {
    nd_gfx     *gfx;
    nd_widget  *widgets[ND_UI_MAX_WIDGETS];
    nd_u8       count;

    const nd_ui_theme *theme;
    nd_widget  *captured;   /* widget tracking the current touch */
    nd_u8       all_dirty;  /* whole surface needs repainting     */
};

/* --- theme ------------------------------------------------------------ */

/* A readable dark theme, and the one used when none is supplied. */
extern const nd_ui_theme nd_ui_theme_dark;
/* High contrast, for 1bpp panels where anything else is unreadable. */
extern const nd_ui_theme nd_ui_theme_mono;

/* --- screen ----------------------------------------------------------- */

void      nd_screen_init(nd_screen *s, nd_gfx *g, const nd_ui_theme *theme);
nd_result nd_screen_add(nd_screen *s, nd_widget *w);

/*
 * Repaint what changed. Returns the number of widgets actually redrawn, which
 * is a useful thing to watch: a UI that redraws everything every frame is the
 * usual reason a display feels slow, and this makes it visible.
 */
nd_u8 nd_screen_draw(nd_screen *s);

/* Force a full repaint on the next draw. */
void nd_screen_invalidate(nd_screen *s);

/*
 * Feed a touch. `down` is whether a finger is currently on the glass; call it
 * every loop with the current state, not only on transitions.
 *
 * The screen captures the widget touched on the way down and keeps sending it
 * events until release, even if the finger wanders outside. That is what makes
 * dragging off a button cancel rather than click -- the behaviour every user
 * expects and few embedded toolkits implement.
 */
void nd_screen_touch(nd_screen *s, nd_coord x, nd_coord y, nd_u8 down);

/* --- widgets ---------------------------------------------------------- */

void nd_label_init(nd_widget *w, nd_coord x, nd_coord y, nd_coord cw, nd_coord ch,
                   const char *text);

void nd_button_init(nd_widget *w, nd_coord x, nd_coord y, nd_coord cw, nd_coord ch,
                    const char *text, nd_ui_handler on_event);

/* `percent` is 0..100. */
void nd_progress_init(nd_widget *w, nd_coord x, nd_coord y, nd_coord cw, nd_coord ch);

void nd_checkbox_init(nd_widget *w, nd_coord x, nd_coord y, nd_coord size,
                      const char *text, nd_ui_handler on_event);

void nd_slider_init(nd_widget *w, nd_coord x, nd_coord y, nd_coord cw, nd_coord ch,
                    nd_i16 min, nd_i16 max, nd_ui_handler on_event);

/* Setting a value marks the widget dirty only when it actually changed, so a
   loop that writes the same value every pass costs nothing. */
void nd_widget_set_value(nd_widget *w, nd_i16 value);
void nd_widget_set_text(nd_widget *w, const char *text);
void nd_widget_set_enabled(nd_widget *w, nd_u8 enabled);
void nd_widget_set_visible(nd_widget *w, nd_u8 visible);

#ifdef __cplusplus
}
#endif

#endif /* ND_UI_H */
