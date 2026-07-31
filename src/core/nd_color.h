/*
 * NiusDisplay - colour format conversion.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Everything above the panel layer works in 24-bit RGB. Conversion to the
 * panel's real depth happens here, once, at the boundary. That is what lets a
 * single drawing call target a 1bpp e-paper and a 24bpp TFT without the caller
 * knowing which it has.
 */

#ifndef ND_COLOR_H
#define ND_COLOR_H

#include "nd_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* --- packing ---------------------------------------------------------- */

nd_u16 nd_color_to_rgb565(nd_color c);
nd_u8  nd_color_to_rgb332(nd_color c);
nd_u8  nd_color_to_gray8(nd_color c);
nd_u8  nd_color_to_gray4(nd_color c);
nd_u8  nd_color_to_gray2(nd_color c);
nd_u8  nd_color_to_mono(nd_color c);

nd_color nd_color_from_rgb565(nd_u16 v);

/*
 * Write one pixel into `out` at octet offset `octet_index`, in `fmt`, honouring
 * `order`. Returns how many octets were written, which is 0 for sub-octet
 * formats -- those are packed by nd_color_pack_bits instead, because several
 * pixels share an octet and a per-pixel octet count is meaningless.
 */
nd_u8 nd_color_pack(nd_u8 *out, nd_u32 octet_index,
                    nd_color c, nd_u8 fmt, nd_u8 order);

/*
 * Sub-octet formats (mono, gray2, gray4). `bit_index` counts PIXELS, not bits.
 * MSB-first within each octet, which is what every panel in the catalogue
 * expects; LSB-first would mirror each group of pixels horizontally.
 */
void nd_color_pack_bits(nd_u8 *out, nd_u32 pixel_index,
                        nd_color c, nd_u8 fmt);

/* --- conversion helpers ----------------------------------------------- */

/*
 * Luminance, integer only. Coefficients are the Rec. 601 weights scaled by
 * 256 (77, 150, 29) so the whole thing is a shift; no floating point, because
 * 8051, PIC16 and AVR either lack an FPU entirely or emulate it at a cost
 * that dwarfs the drawing itself.
 */
nd_u8 nd_color_luma(nd_color c);

/*
 * Ordered dithering for 1bpp and 2bpp targets. Takes the pixel position so
 * that a 4x4 Bayer matrix can be applied without any per-frame state, which
 * matters because e-paper and mono OLED drivers are often used with no
 * framebuffer at all.
 */
nd_u8 nd_color_dither_mono(nd_color c, nd_coord x, nd_coord y);

#ifdef __cplusplus
}
#endif

#endif /* ND_COLOR_H */
