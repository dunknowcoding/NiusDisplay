/*
 * NiusDisplay - colour format conversion.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 */

#include "nd_color.h"

ND_ROM nd_u8 nd_pixfmt_bits[8] = {
    1,   /* ND_FMT_MONO   */
    2,   /* ND_FMT_GRAY2  */
    4,   /* ND_FMT_GRAY4  */
    8,   /* ND_FMT_GRAY8  */
    8,   /* ND_FMT_RGB332 */
    16,  /* ND_FMT_RGB565 */
    18,  /* ND_FMT_RGB666 */
    24   /* ND_FMT_RGB888 */
};

/* =====================================================================
 * Packing
 * ===================================================================== */

nd_u16 nd_color_to_rgb565(nd_color c)
{
    return (nd_u16)(((nd_u16)(ND_COLOR_R(c) & 0xF8u) << 8) |
                    ((nd_u16)(ND_COLOR_G(c) & 0xFCu) << 3) |
                    ((nd_u16)(ND_COLOR_B(c)) >> 3));
}

nd_color nd_color_from_rgb565(nd_u16 v)
{
    /*
     * Expanding 5 bits to 8 by shifting alone leaves white at 0xF8 rather than
     * 0xFF, so a round trip through RGB565 slowly darkens an image. Replicating
     * the high bits into the low ones keeps full-scale values full-scale.
     */
    nd_u8 r = (nd_u8)((v >> 11) & 0x1Fu);
    nd_u8 g = (nd_u8)((v >> 5)  & 0x3Fu);
    nd_u8 b = (nd_u8)( v        & 0x1Fu);
    r = (nd_u8)((r << 3) | (r >> 2));
    g = (nd_u8)((g << 2) | (g >> 4));
    b = (nd_u8)((b << 3) | (b >> 2));
    return ND_RGB(r, g, b);
}

nd_u8 nd_color_to_rgb332(nd_color c)
{
    return (nd_u8)((ND_COLOR_R(c) & 0xE0u) |
                   ((ND_COLOR_G(c) & 0xE0u) >> 3) |
                   (ND_COLOR_B(c) >> 6));
}

nd_u8 nd_color_luma(nd_color c)
{
    /* Rec. 601 weights scaled by 256: 0.299, 0.587, 0.114. Integer only. */
    nd_u16 y = (nd_u16)(( 77u * (nd_u16)ND_COLOR_R(c)
                       + 150u * (nd_u16)ND_COLOR_G(c)
                       +  29u * (nd_u16)ND_COLOR_B(c)) >> 8);
    return (nd_u8)(y > 255u ? 255u : y);
}

nd_u8 nd_color_to_gray8(nd_color c) { return nd_color_luma(c); }
nd_u8 nd_color_to_gray4(nd_color c) { return (nd_u8)(nd_color_luma(c) >> 4); }
nd_u8 nd_color_to_gray2(nd_color c) { return (nd_u8)(nd_color_luma(c) >> 6); }

nd_u8 nd_color_to_mono(nd_color c)
{
    /*
     * Threshold at 128. Deliberately not "non-black is white": drawing a mid
     * grey onto a mono OLED should give a plausible result rather than a solid
     * block, and callers wanting a hard rule can pass pure black or white.
     */
    return (nd_u8)(nd_color_luma(c) >= 128u ? 1u : 0u);
}

/* =====================================================================
 * Buffer packing
 * ===================================================================== */

nd_u8 nd_color_pack(nd_u8 *out, nd_u32 octet_index,
                    nd_color c, nd_u8 fmt, nd_u8 order)
{
    nd_u8 r = ND_COLOR_R(c);
    nd_u8 g = ND_COLOR_G(c);
    nd_u8 b = ND_COLOR_B(c);

    /*
     * BGR panels are wired with red and blue swapped relative to the
     * controller default. Doing the swap here, once, means no driver has to
     * remember it -- and it is the reason a module can be corrected by a
     * single database field rather than a code change.
     */
    if (order == ND_ORDER_BGR) {
        nd_u8 t = r; r = b; b = t;
        c = ND_RGB(r, g, b);
    }

    switch (fmt) {
    case ND_FMT_RGB565: {
        nd_u16 v = nd_color_to_rgb565(c);
        /* Big-endian on the wire: every SPI TFT in the catalogue expects the
           high octet first, and swapping it produces plausible-looking but
           wrong colours rather than an obvious failure. */
        ND_OCTET_SET(out, octet_index,     (nd_u8)(v >> 8));
        ND_OCTET_SET(out, octet_index + 1, (nd_u8)(v & 0xFFu));
        return 2;
    }
    case ND_FMT_RGB666:
        /* 18bpp is transmitted as three octets, each left-aligned in 8 bits. */
        ND_OCTET_SET(out, octet_index,     (nd_u8)(r & 0xFCu));
        ND_OCTET_SET(out, octet_index + 1, (nd_u8)(g & 0xFCu));
        ND_OCTET_SET(out, octet_index + 2, (nd_u8)(b & 0xFCu));
        return 3;

    case ND_FMT_RGB888:
        ND_OCTET_SET(out, octet_index,     r);
        ND_OCTET_SET(out, octet_index + 1, g);
        ND_OCTET_SET(out, octet_index + 2, b);
        return 3;

    case ND_FMT_RGB332:
        ND_OCTET_SET(out, octet_index, nd_color_to_rgb332(c));
        return 1;

    case ND_FMT_GRAY8:
        ND_OCTET_SET(out, octet_index, nd_color_to_gray8(c));
        return 1;

    default:
        return 0;      /* sub-octet: use nd_color_pack_bits */
    }
}

void nd_color_pack_bits(nd_u8 *out, nd_u32 pixel_index, nd_color c, nd_u8 fmt)
{
    nd_u8 bits, value, shift, mask, cur;
    nd_u32 per_octet, octet;

    switch (fmt) {
    case ND_FMT_MONO:  bits = 1; value = nd_color_to_mono(c);  break;
    case ND_FMT_GRAY2: bits = 2; value = nd_color_to_gray2(c); break;
    case ND_FMT_GRAY4: bits = 4; value = nd_color_to_gray4(c); break;
    default: return;
    }

    per_octet = (nd_u32)(8u / bits);
    octet = pixel_index / per_octet;

    /*
     * MSB first within the octet. Every panel in the catalogue scans that way;
     * packing LSB-first mirrors each group of 8 (or 4, or 2) pixels
     * horizontally, which looks like torn text rather than an obvious fault.
     */
    shift = (nd_u8)(8u - bits - (nd_u8)((pixel_index % per_octet) * bits));
    mask = (nd_u8)(((1u << bits) - 1u) << shift);

    cur = ND_OCTET_GET(out, octet);
    cur = (nd_u8)((cur & (nd_u8)~mask) | (nd_u8)((value << shift) & mask));
    ND_OCTET_SET(out, octet, cur);
}

/* =====================================================================
 * Dithering
 * ===================================================================== */

/*
 * 4x4 Bayer threshold matrix, scaled to 0..255. Ordered rather than
 * error-diffused on purpose: Floyd-Steinberg needs a whole row of carried
 * error, which a page-buffered mono OLED on an AVR cannot afford, and it makes
 * output depend on draw order, which would break golden-trace comparison.
 */
static ND_ROM nd_u8 BAYER4[16] = {
      0, 136,  34, 170,
    204,  68, 238, 102,
     51, 187,  17, 153,
    255, 119, 221,  85
};

nd_u8 nd_color_dither_mono(nd_color c, nd_coord x, nd_coord y)
{
    nd_u8 luma = nd_color_luma(c);
    nd_u8 threshold = ND_ROM_U8(&BAYER4[((y & 3) * 4) + (x & 3)]);
    return (nd_u8)(luma > threshold ? 1u : 0u);
}
