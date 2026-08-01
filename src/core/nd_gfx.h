/*
 * NiusDisplay - drawing surface and primitives.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * One drawing API over three very different render strategies, because the
 * targets span 128 bytes of RAM to megabytes:
 *
 *   ND_RENDER_DIRECT   no buffer. Each primitive opens a window on the panel
 *                      and streams pixels. The only option on an UNO driving a
 *                      320x240 TFT, where a framebuffer would need 150 KB.
 *   ND_RENDER_PAGE     a band of N rows. Draw the whole scene once per band
 *                      and flush each band. How a 128x64 OLED fits in 128
 *                      bytes instead of 1 KB.
 *   ND_RENDER_FULL     whole framebuffer in RAM. Fastest, and required for
 *                      anything that reads pixels back.
 *
 * Every primitive below behaves identically in all three. The mode changes
 * where pixels land, never what is drawn.
 */

#ifndef ND_GFX_H
#define ND_GFX_H

#include "nd_panel.h"
#include "nd_color.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    ND_RENDER_DIRECT = 0,
    ND_RENDER_PAGE,
    ND_RENDER_FULL
} nd_render_mode;

typedef struct nd_gfx nd_gfx;

struct nd_gfx {
    nd_panel *panel;

    nd_u8    mode;          /* nd_render_mode */
    nd_u8    fmt;           /* nd_pixfmt of the buffer, if any */

    nd_u8   *buf;           /* NULL in DIRECT mode */
    nd_u32   buf_octets;

    nd_coord width;         /* logical, after rotation */
    nd_coord height;

    /*
     * PAGE mode only: which band `buf` currently represents. Drawing is
     * clipped to it, so the caller redraws the whole scene once per band and
     * the library keeps only the band.
     */
    nd_coord page_y;
    nd_coord page_h;

    /* Clip rectangle, always within the surface. */
    nd_rect  clip;

    /*
     * Dirty region in buffered modes. Flushing only what changed is the
     * difference between a usable and an unusable UI on a slow SPI bus: a full
     * 320x240 RGB565 push is 150 KB, while a redrawn button is a few hundred
     * bytes.
     */
    nd_rect  dirty;
    nd_u8    dirty_valid;
};

/* --- lifecycle --------------------------------------------------------- */

/*
 * DIRECT needs no buffer. PAGE and FULL take one from the caller rather than
 * allocating: several targets have no heap at all, and a static buffer of a
 * known size is auditable where a malloc that fails at runtime is not.
 *
 * Use nd_gfx_buffer_octets() to size it.
 */
nd_result nd_gfx_init(nd_gfx *g, nd_panel *panel, nd_u8 mode,
                      nd_u8 *buffer, nd_u32 buffer_octets, nd_coord page_h);

/* Octets needed for `mode` at `w` x `h` in `fmt`. Returns 0 for DIRECT. */
nd_u32 nd_gfx_buffer_octets(nd_u8 mode, nd_coord w, nd_coord h,
                            nd_u8 fmt, nd_coord page_h);

/* --- frame control ----------------------------------------------------- */

void      nd_gfx_set_rotation(nd_gfx *g, nd_u8 rotation);
void      nd_gfx_set_clip(nd_gfx *g, nd_coord x, nd_coord y, nd_coord w, nd_coord h);
void      nd_gfx_clear_clip(nd_gfx *g);

/*
 * Push pending pixels. A no-op in DIRECT. In PAGE mode the caller drives the
 * band loop with nd_gfx_first_page/nd_gfx_next_page instead.
 */
nd_result nd_gfx_flush(nd_gfx *g);

/*
 * PAGE mode band loop:
 *
 *      nd_gfx_first_page(&g);
 *      do { draw_everything(&g); } while (nd_gfx_next_page(&g));
 */
void    nd_gfx_first_page(nd_gfx *g);
nd_bool nd_gfx_next_page(nd_gfx *g);

/* --- primitives -------------------------------------------------------- */

void nd_gfx_pixel(nd_gfx *g, nd_coord x, nd_coord y, nd_color c);
void nd_gfx_fill_screen(nd_gfx *g, nd_color c);

void nd_gfx_hline(nd_gfx *g, nd_coord x, nd_coord y, nd_coord w, nd_color c);
void nd_gfx_vline(nd_gfx *g, nd_coord x, nd_coord y, nd_coord h, nd_color c);
void nd_gfx_line(nd_gfx *g, nd_coord x0, nd_coord y0,
                 nd_coord x1, nd_coord y1, nd_color c);

void nd_gfx_rect(nd_gfx *g, nd_coord x, nd_coord y,
                 nd_coord w, nd_coord h, nd_color c);
void nd_gfx_fill_rect(nd_gfx *g, nd_coord x, nd_coord y,
                      nd_coord w, nd_coord h, nd_color c);

#if ND_ENABLE_SHAPES
void nd_gfx_circle(nd_gfx *g, nd_coord cx, nd_coord cy, nd_coord r, nd_color c);
void nd_gfx_fill_circle(nd_gfx *g, nd_coord cx, nd_coord cy, nd_coord r, nd_color c);

void nd_gfx_round_rect(nd_gfx *g, nd_coord x, nd_coord y,
                       nd_coord w, nd_coord h, nd_coord r, nd_color c);
void nd_gfx_fill_round_rect(nd_gfx *g, nd_coord x, nd_coord y,
                            nd_coord w, nd_coord h, nd_coord r, nd_color c);

void nd_gfx_triangle(nd_gfx *g, nd_coord x0, nd_coord y0, nd_coord x1,
                     nd_coord y1, nd_coord x2, nd_coord y2, nd_color c);
void nd_gfx_fill_triangle(nd_gfx *g, nd_coord x0, nd_coord y0, nd_coord x1,
                          nd_coord y1, nd_coord x2, nd_coord y2, nd_color c);
#endif /* ND_ENABLE_SHAPES */

#if ND_ENABLE_BITMAP
/* 1bpp bitmap, MSB first, row-aligned to whole octets. */
void nd_gfx_bitmap(nd_gfx *g, nd_coord x, nd_coord y,
                   ND_ROM nd_u8 *bits, nd_coord w, nd_coord h,
                   nd_color fg, nd_color bg, nd_bool has_bg);
#endif /* ND_ENABLE_BITMAP */

#ifdef __cplusplus
}
#endif

#endif /* ND_GFX_H */
