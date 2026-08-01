/*
 * NiusDisplay - PIC16/PIC18 port of the porting seam (Microchip XC8).
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * The tightest target in the library. A PIC16F1939 has 1 KB of RAM and a
 * 14-bit instruction word, so this is where the portable-core decisions stop
 * being tidy and start being load-bearing:
 *
 *   ND_RENDER_DIRECT is the only option. A 240x240 RGB565 framebuffer is
 *   115200 octets against 1024 available -- two orders of magnitude out.
 *
 *   ND_ROM matters. Init sequences and the font live in program memory; XC8
 *   places const there automatically, which is why ND_ROM is `const` on this
 *   toolchain rather than an attribute.
 *
 *   XC8 HAS NO C++ AT ALL, verified by running it. So there is no .ino here
 *   and never can be: this is C that reads like a sketch, via NiusDuino.
 *
 * Written for a generic PIC18 with GPIO on PORTB and bit-banged SPI. A real
 * board substitutes its own pin assignment; the SHAPE is the point.
 */

#include "../../src/core/nd_hal.h"

#if defined(__XC8)
#include <xc.h>
#endif

/*
 * Flat pin numbering: 0..7 are RB0..RB7, 8..15 are RC0..RC7. Keeping nd_pin a
 * plain integer is what lets the drivers above stay portable; translating it
 * is precisely this file's job.
 */
#define PORT_OF(p) ((p) >> 3)
#define BIT_OF(p)  ((p) & 7)

static nd_u32 g_ticks;

void nd_hal_gpio_config(nd_pin pin, nd_pin_mode mode)
{
#if defined(__XC8)
    nd_u8 mask = (nd_u8)(1u << BIT_OF(pin));
    /*
     * TRIS is inverted from every other family here: a SET bit means INPUT.
     * Reading it as a direction register the usual way round leaves every pin
     * an input, and the display simply never responds.
     */
    if (mode == ND_PIN_OUTPUT) {
        if (PORT_OF(pin) == 0) TRISB &= (nd_u8)~mask;
        else                   TRISC &= (nd_u8)~mask;
    } else {
        if (PORT_OF(pin) == 0) TRISB |= mask;
        else                   TRISC |= mask;
    }
#else
    (void)pin; (void)mode;
#endif
}

void nd_hal_gpio_write(nd_pin pin, nd_u8 level)
{
#if defined(__XC8)
    nd_u8 mask = (nd_u8)(1u << BIT_OF(pin));
    /*
     * LAT, not PORT. Writing PORT is a read-modify-write of the PINS, so on a
     * loaded or capacitive line the value read back is not what was last
     * written and adjacent bits get corrupted. That is the classic PIC
     * read-modify-write hazard, and on a bit-banged SPI bus it shows up as
     * intermittently wrong pixels rather than as an obvious fault.
     */
    if (PORT_OF(pin) == 0) { if (level) LATB |= mask; else LATB &= (nd_u8)~mask; }
    else                   { if (level) LATC |= mask; else LATC &= (nd_u8)~mask; }
#else
    (void)pin; (void)level;
#endif
}

nd_u8 nd_hal_gpio_read(nd_pin pin)
{
#if defined(__XC8)
    nd_u8 mask = (nd_u8)(1u << BIT_OF(pin));
    /* Reads come from PORT -- LAT would report what was written, not what the
       pin is actually at. */
    return (nd_u8)((PORT_OF(pin) == 0 ? (PORTB & mask) : (PORTC & mask)) ? 1 : 0);
#else
    (void)pin;
    return 0;
#endif
}

/* --- timing ------------------------------------------------------------ */

#ifndef _XTAL_FREQ
#define _XTAL_FREQ 8000000UL    /* 8 MHz internal oscillator */
#endif

void nd_hal_delay_us(nd_u16 us)
{
#if defined(__XC8)
    /* __delay_us needs a compile-time constant, so the loop steps by one
       microsecond rather than delaying for a computed total. */
    while (us--) __delay_us(1);
#else
    (void)us;
#endif
}

void nd_hal_delay_ms(nd_u16 ms)
{
    while (ms--) { nd_hal_delay_us(1000); g_ticks++; }
}

nd_u32 nd_hal_millis(void) { return g_ticks; }

/* --- SPI, bit-banged --------------------------------------------------- */
/*
 * Bit-banged rather than using MSSP, because the pin assignment of the
 * hardware peripheral differs across the family and hard-coding one would
 * make this port board-specific. A real board should switch to MSSP: the
 * difference on a full-screen fill is substantial.
 */

nd_result nd_hal_spi_init(const nd_spi_cfg *cfg)
{
    if (!cfg) return ND_ERR_PARAM;
    nd_hal_gpio_config(cfg->sck, ND_PIN_OUTPUT);
    nd_hal_gpio_config(cfg->mosi, ND_PIN_OUTPUT);
    if (cfg->miso != ND_PIN_NONE) nd_hal_gpio_config(cfg->miso, ND_PIN_INPUT);
    nd_hal_gpio_write(cfg->sck, ND_LOW);
    return ND_OK;
}

void nd_hal_spi_deinit(const nd_spi_cfg *cfg) { (void)cfg; }

nd_result nd_hal_spi_write(const nd_spi_cfg *cfg, const nd_u8 *data, nd_u32 octets)
{
    nd_u32 i;
    nd_u8 b, v;

    if (!cfg || !data) return ND_ERR_PARAM;

    for (i = 0; i < octets; i++) {
        v = ND_OCTET_GET(data, i);
        for (b = 0; b < 8; b++) {          /* MSB first, mode 0 */
            nd_hal_gpio_write(cfg->mosi, (nd_u8)((v & 0x80u) ? 1 : 0));
            nd_hal_gpio_write(cfg->sck, ND_HIGH);
            nd_hal_gpio_write(cfg->sck, ND_LOW);
            v = (nd_u8)(v << 1);
        }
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
    nd_u8 b, out, in;

    if (!cfg || !tx || !rx) return ND_ERR_PARAM;
    if (cfg->miso == ND_PIN_NONE) return ND_ERR_UNSUPPORTED;

    for (i = 0; i < octets; i++) {
        out = ND_OCTET_GET(tx, i);
        in = 0;
        for (b = 0; b < 8; b++) {
            nd_hal_gpio_write(cfg->mosi, (nd_u8)((out & 0x80u) ? 1 : 0));
            nd_hal_gpio_write(cfg->sck, ND_HIGH);
            in = (nd_u8)((in << 1) | nd_hal_gpio_read(cfg->miso));
            nd_hal_gpio_write(cfg->sck, ND_LOW);
            out = (nd_u8)(out << 1);
        }
        ND_OCTET_SET(rx, i, in);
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
