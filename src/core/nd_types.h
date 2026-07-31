/*
 * NiusDisplay - portable types, geometry and colour.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef ND_TYPES_H
#define ND_TYPES_H

#include "nd_config.h"

/* =====================================================================
 * 1. Integer types
 * ===================================================================== */
/*
 * <stdint.h> is not usable across this matrix: SDCC's is incomplete for some
 * ports, and on C2000 uint8_t exists but is 16 bits wide, which makes the name
 * actively misleading. These typedefs promise a RANGE, never a storage width.
 *
 *      nd_u8   holds 0..255            - may occupy 16 bits on C2000
 *      nd_u16  holds 0..65535
 *      nd_u32  holds 0..4294967295
 *
 * Where storage width genuinely matters - framebuffers, wire formats - use the
 * octet helpers in section 5 instead of assuming sizeof().
 */
typedef unsigned char  nd_u8;
typedef signed   char  nd_i8;
typedef unsigned short nd_u16;
typedef signed   short nd_i16;
typedef unsigned long  nd_u32;
typedef signed   long  nd_i32;

/* On C2000 short is 16 bits and long is 32; on 8051/AVR/PIC likewise. */
ND_STATIC_ASSERT(sizeof(nd_u16) * ND_UNIT_BITS >= 16, u16_holds_16_bits);
ND_STATIC_ASSERT(sizeof(nd_u32) * ND_UNIT_BITS >= 32, u32_holds_32_bits);

typedef nd_u8 nd_bool;
#define ND_TRUE  1
#define ND_FALSE 0

/* Sizes are counts of elements, never of octets. */
typedef nd_u16 nd_size;

/* =====================================================================
 * 2. Geometry
 * ===================================================================== */
/*
 * Signed on purpose. Clipping depends on coordinates going negative when
 * something is partly off-screen; an unsigned type turns that into a huge
 * positive and draws garbage across the panel. 16 bits covers the largest
 * panel in the catalogue (1872x1404) and stays cheap on 8- and 16-bit parts.
 */
typedef nd_i16 nd_coord;

#define ND_COORD_MIN ((nd_coord)(-32768))
#define ND_COORD_MAX ((nd_coord)( 32767))

typedef struct { nd_coord x, y; } nd_point;

/*
 * Rectangles are stored as origin + size, and a width or height of 0 means
 * genuinely empty. Inclusive x1/y1 edges are a classic off-by-one source when
 * a panel's CASET/RASET registers are also inclusive; keeping w/h here and
 * converting once at the panel boundary confines that conversion to one place.
 */
typedef struct { nd_coord x, y, w, h; } nd_rect;

/* =====================================================================
 * 3. Colour
 * ===================================================================== */
/*
 * One 32-bit carrier for every format the library supports, so a single
 * drawing API serves 1bpp e-paper and 24bpp TFTs alike. Panels convert on the
 * way out; nothing above the panel layer needs to know the target depth.
 */
typedef nd_u32 nd_color;

typedef enum {
    ND_FMT_MONO = 0,   /* 1bpp   - OLED, e-paper, LED matrix          */
    ND_FMT_GRAY2,      /* 2bpp   - 4-level e-paper                    */
    ND_FMT_GRAY4,      /* 4bpp   - SSD1327 and similar                */
    ND_FMT_GRAY8,      /* 8bpp                                        */
    ND_FMT_RGB332,     /* 8bpp   - 8-bit parallel colour              */
    ND_FMT_RGB565,     /* 16bpp  - the common TFT format              */
    ND_FMT_RGB666,     /* 18bpp  - ILI9488 and friends                */
    ND_FMT_RGB888      /* 24bpp                                       */
} nd_pixfmt;

/* Bits per pixel for each format above, indexed by nd_pixfmt. */
extern ND_ROM nd_u8 nd_pixfmt_bits[8];

#define ND_RGB(r, g, b) \
    (((nd_color)(nd_u8)(r) << 16) | ((nd_color)(nd_u8)(g) << 8) | (nd_color)(nd_u8)(b))

#define ND_COLOR_R(c) ((nd_u8)(((c) >> 16) & 0xFFu))
#define ND_COLOR_G(c) ((nd_u8)(((c) >>  8) & 0xFFu))
#define ND_COLOR_B(c) ((nd_u8)( (c)        & 0xFFu))

/* Named colours use 24-bit RGB; panels convert down as needed. */
#define ND_BLACK   ND_RGB(0x00, 0x00, 0x00)
#define ND_WHITE   ND_RGB(0xFF, 0xFF, 0xFF)
#define ND_RED     ND_RGB(0xFF, 0x00, 0x00)
#define ND_GREEN   ND_RGB(0x00, 0xFF, 0x00)
#define ND_BLUE    ND_RGB(0x00, 0x00, 0xFF)
#define ND_YELLOW  ND_RGB(0xFF, 0xFF, 0x00)
#define ND_CYAN    ND_RGB(0x00, 0xFF, 0xFF)
#define ND_MAGENTA ND_RGB(0xFF, 0x00, 0xFF)
#define ND_ORANGE  ND_RGB(0xFF, 0xA5, 0x00)
#define ND_GRAY    ND_RGB(0x80, 0x80, 0x80)

/* =====================================================================
 * 4. Orientation
 * ===================================================================== */

typedef enum {
    ND_ROT_0 = 0,
    ND_ROT_90,
    ND_ROT_180,
    ND_ROT_270
} nd_rotation;

/*
 * Panel scan order. Two independent traps live here and both produce a
 * picture that looks almost right, which is why they are named explicitly:
 *
 *   ND_ORDER_BGR   - many cheap modules wire the panel BGR while the
 *                    controller defaults to RGB, so red and blue swap.
 *   invert         - some IPS modules need INVON, otherwise the image is a
 *                    photographic negative.
 *
 * Both are per-module facts, which is why they live in the module database
 * rather than in the driver.
 */
typedef enum {
    ND_ORDER_RGB = 0,
    ND_ORDER_BGR
} nd_color_order;

/* =====================================================================
 * 5. Octet access
 * ===================================================================== */
/*
 * Bridges the CHAR_BIT != 8 problem. A display wants octets on the wire, but
 * on C2000 one storage unit holds two of them. These helpers make the packing
 * explicit and compile away entirely where a unit is already an octet.
 *
 * Buffer sizes are always expressed in OCTETS, so the same golden trace and
 * the same buffer arithmetic hold on an AVR and on a C28x.
 */

/* Storage units needed to hold n octets. */
#define ND_UNITS_FOR_OCTETS(n) \
    (((n) + ND_OCTETS_PER_UNIT - 1) / ND_OCTETS_PER_UNIT)

#if ND_OCTET_ADDRESSABLE

#  define ND_OCTET_GET(buf, i)      ((nd_u8)((buf)[(i)]))
#  define ND_OCTET_SET(buf, i, v)   ((buf)[(i)] = (nd_u8)(v))

#else  /* C2000: two octets per 16-bit storage unit, low octet first. */

#  define ND_OCTET_GET(buf, i) \
      ((nd_u8)(((buf)[(i) / ND_OCTETS_PER_UNIT] >> \
                (8u * ((i) % ND_OCTETS_PER_UNIT))) & 0xFFu))

#  define ND_OCTET_SET(buf, i, v)                                              \
      ((buf)[(i) / ND_OCTETS_PER_UNIT] =                                       \
          (nd_u8)(((buf)[(i) / ND_OCTETS_PER_UNIT] &                           \
                   ~(0xFFu << (8u * ((i) % ND_OCTETS_PER_UNIT)))) |            \
                  (((nd_u16)(v) & 0xFFu) << (8u * ((i) % ND_OCTETS_PER_UNIT)))))

#endif

/* =====================================================================
 * 6. Result codes
 * ===================================================================== */
/*
 * Returned rather than asserted, because a display failing to initialise must
 * not halt a device that has other work to do.
 */
typedef enum {
    ND_OK = 0,
    ND_ERR_PARAM = -1,      /* caller passed something invalid          */
    ND_ERR_NOMEM = -2,      /* framebuffer would not fit                */
    ND_ERR_BUS = -3,        /* bus refused, or is not implemented       */
    ND_ERR_UNSUPPORTED = -4,/* panel cannot do what was asked           */
    ND_ERR_TIMEOUT = -5,    /* panel BUSY never released (e-paper)      */
    ND_ERR_NOTFOUND = -6    /* unknown module id, or autodetect failed  */
} nd_result;

/* =====================================================================
 * 7. Small helpers
 * ===================================================================== */

#define ND_MIN(a, b)      ((a) < (b) ? (a) : (b))
#define ND_MAX(a, b)      ((a) > (b) ? (a) : (b))
#define ND_ABS(a)         ((a) < 0 ? -(a) : (a))
#define ND_CLAMP(v, lo, hi) ND_MIN(ND_MAX((v), (lo)), (hi))
#define ND_SWAP(type, a, b) do { type nd_tmp_ = (a); (a) = (b); (b) = nd_tmp_; } while (0)
#define ND_ARRAY_LEN(a)   (sizeof(a) / sizeof((a)[0]))

#endif /* ND_TYPES_H */
