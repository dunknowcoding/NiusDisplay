/*
 * NiusDisplay - TI C2000 port of the porting seam (cl2000).
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * The strangest target in the library, and the one that shaped nd_types.h.
 *
 * CHAR_BIT IS 16 HERE. There is no 8-bit type on a C28x at all: char, uint8_t
 * and unsigned char are all 16 bits wide, and sizeof(int) is 1. Two things
 * follow, and both are silent-corruption bugs if ignored:
 *
 *   A "byte buffer" costs twice the RAM and its elements are NOT octets, so
 *   pointer arithmetic and memcpy over a framebuffer are wrong.
 *
 *   A display wants OCTETS on the wire. Every packed pixel format therefore
 *   needs real pack and unpack rather than a cast, which is why the whole
 *   library goes through ND_OCTET_GET and ND_OCTET_SET rather than indexing
 *   arrays directly.
 *
 * This port is where that abstraction is paid for. The SPI peripheral is
 * configured for 8-bit characters, so each transfer takes the low octet of a
 * 16-bit word -- and ND_OCTET_GET is what extracts it.
 *
 * Written for an F2806x with SPI-A. Registers are declared here rather than
 * pulling in controlSUITE, so the port compiles with nothing but cl2000.
 */

#include "../../src/core/nd_hal.h"

/*
 * Registers are 16-bit words at word addresses on this architecture -- not
 * byte addresses. An address taken from a datasheet is already a word
 * address, so no shifting is needed, but the type must be 16-bit or the
 * compiler generates a 32-bit access that spans two registers.
 */
#define REG16(addr) (*(volatile unsigned int *)(addr))

#define GPADAT   REG16(0x6FC0)
#define GPASET   REG16(0x6FC2)
#define GPACLEAR REG16(0x6FC4)
#define GPADIR   REG16(0x6F8A)

#define SPIACCR  REG16(0x7040)   /* config control     */
#define SPIACTL  REG16(0x7041)   /* operation control  */
#define SPIASTS  REG16(0x7042)
#define SPIABRR  REG16(0x7044)   /* baud rate          */
#define SPIATXBUF REG16(0x7049)
#define SPIARXBUF REG16(0x7047)

#define SPISTS_BUFFULL (1u << 10)

#ifndef ND_C2000_LSPCLK_HZ
#define ND_C2000_LSPCLK_HZ 22500000UL   /* 90 MHz SYSCLK / 4 */
#endif

static nd_u32 g_ticks;

/* =====================================================================
 * GPIO
 * ===================================================================== */

void nd_hal_gpio_config(nd_pin pin, nd_pin_mode mode)
{
    if (pin == ND_PIN_NONE) return;
    if (mode == ND_PIN_OUTPUT) GPADIR |= (1u << pin);
    else                       GPADIR &= (unsigned int)~(1u << pin);
}

void nd_hal_gpio_write(nd_pin pin, nd_u8 level)
{
    if (pin == ND_PIN_NONE) return;
    /* Separate SET and CLEAR registers, so no read-modify-write and no race
       with an interrupt touching another pin on the same port. */
    if (level) GPASET = (1u << pin);
    else       GPACLEAR = (1u << pin);
}

nd_u8 nd_hal_gpio_read(nd_pin pin)
{
    if (pin == ND_PIN_NONE) return 0;
    return (nd_u8)((GPADAT >> pin) & 1u);
}

/* =====================================================================
 * Timing
 * ===================================================================== */

void nd_hal_delay_us(nd_u16 us)
{
    /*
     * Busy loop. The divisor is approximate and every display timing this
     * feeds is a MINIMUM, so erring long is safe and erring short is not --
     * an ST7735 with a truncated sleep-out works warm and fails cold.
     */
    volatile nd_u32 n = (nd_u32)us * (ND_C2000_LSPCLK_HZ / 4000000UL);
    while (n--) { /* spin */ }
}

void nd_hal_delay_ms(nd_u16 ms)
{
    while (ms--) { nd_hal_delay_us(1000); g_ticks++; }
}

nd_u32 nd_hal_millis(void) { return g_ticks; }

/* =====================================================================
 * SPI-A
 * ===================================================================== */

nd_result nd_hal_spi_init(const nd_spi_cfg *cfg)
{
    nd_u32 br;

    if (!cfg) return ND_ERR_PARAM;

    SPIACCR = 0x0000;                   /* hold in reset while configuring */

    /*
     * Eight-bit characters. This is the crux of the port: the peripheral
     * shifts out the low EIGHT bits of a 16-bit word, which is exactly what
     * ND_OCTET_GET produces. Leaving it at 16 would put two octets of
     * padding on the wire for every one intended, and the panel would see a
     * stream of interleaved zeros.
     */
    SPIACCR = 0x0007;                   /* character length 8 */

    SPIACTL = 0x0006;                   /* master, talk enabled */

    /*
     * The baud divider is (LSPCLK / bitrate) - 1, clamped to at least 3
     * because values below that are reserved and stop the peripheral rather
     * than running it faster.
     */
    br = cfg->hz ? ((ND_C2000_LSPCLK_HZ / cfg->hz) - 1UL) : 3UL;
    if (br < 3UL) br = 3UL;
    if (br > 127UL) br = 127UL;
    SPIABRR = (unsigned int)br;

    SPIACCR |= 0x0080;                  /* release from reset */
    return ND_OK;
}

void nd_hal_spi_deinit(const nd_spi_cfg *cfg)
{
    (void)cfg;
    SPIACCR &= (unsigned int)~0x0080;
}

nd_result nd_hal_spi_write(const nd_spi_cfg *cfg, const nd_u8 *data, nd_u32 octets)
{
    nd_u32 i;
    (void)cfg;

    for (i = 0; i < octets; i++) {
        /*
         * ND_OCTET_GET is doing real work here, not paperwork. On this
         * architecture `data` is an array of 16-bit words each holding two
         * packed octets, so data[i] would return the wrong thing for odd i
         * and read past the end for large ones.
         *
         * The peripheral expects its 8-bit character LEFT-justified in the
         * transmit register, which is the one detail no amount of portable
         * code above can know about.
         */
        SPIATXBUF = (unsigned int)(ND_OCTET_GET(data, i) << 8);
        while (!(SPIASTS & SPISTS_BUFFULL)) { /* wait for the shift */ }
        (void)SPIARXBUF;                /* reading clears the flag */
    }
    return ND_OK;
}

nd_result nd_hal_spi_fill(const nd_spi_cfg *cfg, const nd_u8 *pattern,
                          nd_u8 pattern_octets, nd_u32 count)
{
    nd_u32 n;
    for (n = 0; n < count; n++) {
        nd_result r = nd_hal_spi_write(cfg, pattern, pattern_octets);
        if (r != ND_OK) return r;
    }
    return ND_OK;
}

nd_result nd_hal_spi_transfer(const nd_spi_cfg *cfg, const nd_u8 *tx,
                              nd_u8 *rx, nd_u32 octets)
{
    nd_u32 i;
    (void)cfg;

    for (i = 0; i < octets; i++) {
        SPIATXBUF = (unsigned int)(ND_OCTET_GET(tx, i) << 8);
        while (!(SPIASTS & SPISTS_BUFFULL)) { }
        /* The received character arrives right-justified, unlike the one sent.
           Masking to eight bits keeps the padding out of the result. */
        ND_OCTET_SET(rx, i, (nd_u8)(SPIARXBUF & 0x00FFu));
    }
    return ND_OK;
}

/* --- I2C and parallel: not wired on this board ------------------------- */

nd_result nd_hal_i2c_init(const nd_i2c_cfg *cfg) { (void)cfg; return ND_ERR_UNSUPPORTED; }
void      nd_hal_i2c_deinit(const nd_i2c_cfg *cfg) { (void)cfg; }
nd_result nd_hal_i2c_write(const nd_i2c_cfg *cfg, nd_u8 prefix,
                           const nd_u8 *data, nd_u32 octets)
{ (void)cfg; (void)prefix; (void)data; (void)octets; return ND_ERR_UNSUPPORTED; }
nd_result nd_hal_i2c_read(const nd_i2c_cfg *cfg, nd_u8 *data, nd_u32 octets)
{ (void)cfg; (void)data; (void)octets; return ND_ERR_UNSUPPORTED; }

nd_result nd_hal_par_init(const nd_par_cfg *cfg) { (void)cfg; return ND_ERR_UNSUPPORTED; }
void      nd_hal_par_deinit(const nd_par_cfg *cfg) { (void)cfg; }
nd_result nd_hal_par_write(const nd_par_cfg *cfg, const nd_u8 *data, nd_u32 octets)
{ (void)cfg; (void)data; (void)octets; return ND_ERR_UNSUPPORTED; }
