/*
 * NiusDisplay - compiler and platform detection.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * This header is the only place that knows which compiler is building the
 * library. Everything else uses the ND_* macros defined here, so adding a new
 * toolchain means editing this file and nothing else.
 *
 * Every quirk below was found by actually compiling on the toolchain named,
 * not by reading a manual. The comments record what breaks without the
 * workaround, because the failure modes are obscure and easy to reintroduce.
 */

#ifndef ND_CONFIG_H
#define ND_CONFIG_H

#include <limits.h>
#include <stddef.h>

/* =====================================================================
 * 1. Toolchain identity
 * ===================================================================== */

#if defined(__SDCC) || defined(SDCC)
#  define ND_CC_SDCC        1
#  define ND_CC_NAME        "SDCC"
#elif defined(__ICC8051__)
#  define ND_CC_IAR8051     1
#  define ND_CC_NAME        "IAR 8051"
#elif defined(__TMS320C2000__) || defined(__TI_COMPILER_VERSION__)
#  define ND_CC_C2000       1
#  define ND_CC_NAME        "TI C2000"
#elif defined(__XC8)
#  define ND_CC_XC8         1
#  define ND_CC_NAME        "MPLAB XC8"
#elif defined(__XC16) || defined(__C30__)
#  define ND_CC_XC16        1
#  define ND_CC_NAME        "MPLAB XC16"
#elif defined(__XC32) || defined(__PIC32)
#  define ND_CC_XC32        1
#  define ND_CC_NAME        "MPLAB XC32"
#elif defined(__GNUC__)
#  define ND_CC_GCC         1
#  define ND_CC_NAME        "GCC/Clang"
#else
#  define ND_CC_UNKNOWN     1
#  define ND_CC_NAME        "unknown"
#endif

#if defined(__AVR__)
#  define ND_ARCH_AVR       1
#endif
#if defined(ARDUINO)
#  define ND_ENV_ARDUINO    1
#endif

/* =====================================================================
 * 2. Storage width - do NOT assume a byte is 8 bits
 * ===================================================================== */
/*
 * Verified with a compile-time probe: on TI C2000 (TMS320C28x)
 *
 *      CHAR_BIT == 16      sizeof(int) == 1      sizeof(long) == 2
 *
 * There is no 8-bit type on that architecture at all. `uint8_t` is
 * `unsigned char`, which is 16 bits wide.
 *
 * Two things follow, and both are silent-corruption bugs if ignored:
 *
 *   - A "byte buffer" costs 2x the RAM and its elements are not octets, so
 *     pointer arithmetic and memcpy over a framebuffer are wrong.
 *   - A display wants octets on the wire. Packed pixel formats therefore need
 *     real pack/unpack, never a cast.
 *
 * So: ND_UNIT_BITS is how wide one addressable storage unit actually is, and
 * ND_OCTETS_PER_UNIT is how many 8-bit values fit in one. On every target
 * except C2000 these are 8 and 1, and the packing code compiles away.
 */

#define ND_UNIT_BITS        CHAR_BIT
#define ND_OCTETS_PER_UNIT  (CHAR_BIT / 8)

#if CHAR_BIT == 8
#  define ND_OCTET_ADDRESSABLE 1   /* one storage unit == one octet */
#else
#  define ND_OCTET_ADDRESSABLE 0   /* C2000: packing required */
#endif

/* =====================================================================
 * 3. Calling convention
 * ===================================================================== */
/*
 * SDCC's default mcs51 convention passes arguments in registers and gives each
 * function a STATIC local frame. A function reached through a pointer cannot
 * be analysed for overlaying, so calling one with more than a couple of
 * arguments fails outright:
 *
 *      error 92: Functions called via pointers must be 'reentrant'
 *                to take this many (bytes for) arguments
 *
 * NiusDisplay is built on vtables, so every function pointer signature and
 * every function that can be reached through one must carry ND_REENTRANT.
 * It moves that function to a real stack frame. Costs a little speed and code
 * size on 8051; without it the library does not compile there at all.
 */
#if defined(ND_CC_SDCC)
#  define ND_REENTRANT      __reentrant
#else
#  define ND_REENTRANT
#endif

/* =====================================================================
 * 4. Read-only data placement
 * ===================================================================== */
/*
 * An UNO has 2 KB of RAM. A single 240x320 init sequence plus one font would
 * not fit, and on AVR a plain `const` array is copied into RAM at startup.
 * ND_ROM keeps such data in flash; ND_ROM_U8 reads one value back.
 *
 * Everything the library stores in ND_ROM must be read through ND_ROM_U8,
 * because on AVR a normal dereference of a flash address returns garbage
 * rather than failing loudly.
 */
#if defined(ND_ARCH_AVR)
#  include <avr/pgmspace.h>
/*
 * `const` is part of the macro, not optional. avr-gcc rejects a non-const
 * PROGMEM object outright:
 *
 *   error: variable 'x' must be const in order to be put into read-only
 *          section by means of '__attribute__((progmem))'
 *
 * Folding it in here means a declaration written once as `ND_ROM nd_u8 t[]`
 * is correct on every target, rather than needing `const` on AVR only.
 */
#  define ND_ROM            const PROGMEM
#  define ND_ROM_U8(p)      ((nd_u8)pgm_read_byte(p))
#  define ND_ROM_U16(p)     ((nd_u16)pgm_read_word(p))
#elif defined(ND_CC_XC8)
   /* XC8 for PIC16/18 keeps const in program memory automatically. */
#  define ND_ROM            const
#  define ND_ROM_U8(p)      (*(p))
#  define ND_ROM_U16(p)     (*(p))
#elif defined(ND_CC_SDCC)
#  define ND_ROM            __code
#  define ND_ROM_U8(p)      (*(p))
#  define ND_ROM_U16(p)     (*(p))
#else
#  define ND_ROM            const
#  define ND_ROM_U8(p)      (*(p))
#  define ND_ROM_U16(p)     (*(p))
#endif

/* =====================================================================
 * 5. Function attributes
 * ===================================================================== */
/*
 * SDCC and XC8 have no usable `inline`, and forcing it there bloats code on
 * parts that can least afford it. Keep hints portable and conservative.
 */
#if defined(ND_CC_GCC)
#  define ND_INLINE         static inline
#  define ND_UNUSED(x)      ((void)(x))
#  define ND_PURE           __attribute__((pure))
#elif defined(ND_CC_SDCC) || defined(ND_CC_XC8)
#  define ND_INLINE         static
#  define ND_UNUSED(x)      ((void)(x))
#  define ND_PURE
#else
#  define ND_INLINE         static
#  define ND_UNUSED(x)      ((void)(x))
#  define ND_PURE
#endif

/* =====================================================================
 * 6. Compile-time assertions
 * ===================================================================== */
/*
 * Deliberately not _Static_assert: SDCC and XC8 do not support it. The
 * negative-array trick works on every toolchain in the matrix.
 */
#define ND_STATIC_ASSERT(cond, tag) \
    typedef char nd_static_assert_##tag[(cond) ? 1 : -1]

/* =====================================================================
 * 7. Feature switches
 * ===================================================================== */
/*
 * Defaults suit a mid-range 32-bit part. Small targets override these from
 * the build, or from a board header, to drop code they cannot afford.
 */
#ifndef ND_ENABLE_ASSERT
#  define ND_ENABLE_ASSERT  0
#endif

/* Floating point: absent or emulated-and-huge on 8051, PIC16 and AVR. */
#ifndef ND_USE_FLOAT
#  if defined(ND_CC_SDCC) || defined(ND_CC_XC8) || defined(ND_ARCH_AVR)
#    define ND_USE_FLOAT    0
#  else
#    define ND_USE_FLOAT    1
#  endif
#endif

/*
 * Coordinate width. 16-bit signed covers every panel in the catalogue
 * (largest is 1872x1404) and keeps arithmetic cheap on 8- and 16-bit parts.
 * Signed matters: clipping relies on off-screen negatives.
 */
#ifndef ND_COORD_BITS
#  define ND_COORD_BITS     16
#endif

/*
 * Code-size switches, and they are not academic.
 *
 * Measured on SDCC/mcs51, the full build is 38,003 bytes of CODE. Every 8051
 * in common circulation is smaller than that: AT89C2051 has 2 KB, AT89S52,
 * STC89C52RC and STC15W408AS have 8 KB. A PIC16F877A has 14 KB. So a library
 * that cannot be cut down does not run on those parts at all.
 *
 * Where the 38 KB goes:
 *
 *     nd_gfx      17,585   46%   circles, triangles, round rects, bitmaps
 *     nd_text      5,290   14%   font engine
 *     nd_bus       4,881   13%   all four transports
 *     nd_st77xx    2,151          window addressing
 *     nd_color     1,749          every pixel format
 *     everything else ~6,300
 *
 * ND_TINY turns all of it off and leaves pixel, fill_rect, hline and vline --
 * which is enough to drive a panel and draw a UI out of rectangles.
 */
#ifndef ND_TINY
#  define ND_TINY 0
#endif

/* Circles, triangles, rounded rectangles. The biggest single saving. */
#ifndef ND_ENABLE_SHAPES
#  define ND_ENABLE_SHAPES  (!ND_TINY)
#endif

/* The font engine and any built-in font. */
#ifndef ND_ENABLE_TEXT
#  define ND_ENABLE_TEXT    (!ND_TINY)
#endif

/* 1bpp bitmap blitting. */
#ifndef ND_ENABLE_BITMAP
#  define ND_ENABLE_BITMAP  (!ND_TINY)
#endif

#endif /* ND_CONFIG_H */
