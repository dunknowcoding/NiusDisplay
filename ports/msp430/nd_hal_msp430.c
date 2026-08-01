/*
 * NiusDisplay - MSP430 port of the porting seam (msp430-elf-gcc).
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Targets an MSP430F5529 with hardware SPI on USCI_B0. Unlike the 8051 port
 * this one has a real peripheral, so it is a useful illustration of a port
 * that can be fast without anything above it changing at all.
 *
 * Pin numbering is flat: 0..7 are P1.0..P1.7, 8..15 are P2.0..P2.7 and so on.
 * Mapping that onto the port registers is exactly what this file is for.
 */

#include "../../src/core/nd_hal.h"

#if defined(__MSP430__)
#include <msp430.h>
#endif

#define PORT_OF(p) ((p) >> 3)
#define BIT_OF(p)  (1u << ((p) & 7))

static volatile nd_u32 g_ticks;

#if defined(__MSP430__)
/*
 * A switch rather than pointer arithmetic over the register block. The port
 * registers are not laid out contiguously across the whole family, and being
 * wrong here means writing to a peripheral instead of a pin -- which is a
 * fault with no visible connection to the display code that triggered it.
 */
static volatile unsigned char *out_reg(nd_pin p)
{
    switch (PORT_OF(p)) {
    case 0: return &P1OUT;
    case 1: return &P2OUT;
    case 2: return &P3OUT;
    case 3: return &P4OUT;
    case 4: return &P5OUT;
    case 5: return &P6OUT;
    default: return &P1OUT;
    }
}

static volatile unsigned char *dir_reg(nd_pin p)
{
    switch (PORT_OF(p)) {
    case 0: return &P1DIR;
    case 1: return &P2DIR;
    case 2: return &P3DIR;
    case 3: return &P4DIR;
    case 4: return &P5DIR;
    case 5: return &P6DIR;
    default: return &P1DIR;
    }
}

static volatile unsigned char *in_reg(nd_pin p)
{
    switch (PORT_OF(p)) {
    case 0: return &P1IN;
    case 1: return &P2IN;
    case 2: return &P3IN;
    case 3: return &P4IN;
    case 4: return &P5IN;
    case 5: return &P6IN;
    default: return &P1IN;
    }
}

static volatile unsigned char *ren_reg(nd_pin p)
{
    switch (PORT_OF(p)) {
    case 0: return &P1REN;
    case 1: return &P2REN;
    case 2: return &P3REN;
    case 3: return &P4REN;
    case 4: return &P5REN;
    case 5: return &P6REN;
    default: return &P1REN;
    }
}
#endif

void nd_hal_gpio_config(nd_pin pin, nd_pin_mode mode)
{
#if defined(__MSP430__)
    if (pin == ND_PIN_NONE) return;

    if (mode == ND_PIN_OUTPUT) {
        *dir_reg(pin) |= BIT_OF(pin);
        return;
    }

    *dir_reg(pin) &= (unsigned char)~BIT_OF(pin);
    if (mode == ND_PIN_INPUT_PULLUP) {
        /*
         * The pull DIRECTION comes from the output register while REN merely
         * enables the resistor. Setting REN alone gives a pull-DOWN, because
         * OUT defaults low -- which presents as a button stuck pressed, or a
         * touch controller that never releases.
         */
        *out_reg(pin) |= BIT_OF(pin);
        *ren_reg(pin) |= BIT_OF(pin);
    } else {
        *ren_reg(pin) &= (unsigned char)~BIT_OF(pin);
    }
#else
    (void)pin; (void)mode;
#endif
}

void nd_hal_gpio_write(nd_pin pin, nd_u8 level)
{
#if defined(__MSP430__)
    if (pin == ND_PIN_NONE) return;
    if (level) *out_reg(pin) |= BIT_OF(pin);
    else       *out_reg(pin) &= (unsigned char)~BIT_OF(pin);
#else
    (void)pin; (void)level;
#endif
}

nd_u8 nd_hal_gpio_read(nd_pin pin)
{
#if defined(__MSP430__)
    if (pin == ND_PIN_NONE) return 0;
    return (nd_u8)((*in_reg(pin) & BIT_OF(pin)) ? 1 : 0);
#else
    (void)pin;
    return 0;
#endif
}

/* --- timing ------------------------------------------------------------ */

#ifndef ND_MSP430_MCLK_HZ
#define ND_MSP430_MCLK_HZ 1000000UL   /* the power-on default DCO */
#endif

void nd_hal_delay_us(nd_u16 us)
{
#if defined(__MSP430__)
    /* __delay_cycles requires a compile-time constant, so the loop is built
       around a fixed one-microsecond step rather than a computed total. */
    while (us--) __delay_cycles(ND_MSP430_MCLK_HZ / 1000000UL);
#else
    (void)us;
#endif
}

void nd_hal_delay_ms(nd_u16 ms)
{
    while (ms--) { nd_hal_delay_us(1000); g_ticks++; }
}

nd_u32 nd_hal_millis(void) { return g_ticks; }

/* --- SPI on USCI_B0 ---------------------------------------------------- */

nd_result nd_hal_spi_init(const nd_spi_cfg *cfg)
{
#if defined(__MSP430__)
    if (!cfg) return ND_ERR_PARAM;

    UCB0CTL1 |= UCSWRST;                            /* hold in reset        */
    UCB0CTL0 = UCMST | UCSYNC | UCCKPH | UCMSB;     /* master, mode 0, MSB  */
    UCB0CTL1 = UCSSEL_2 | UCSWRST;                  /* clocked from SMCLK   */

    /*
     * Prescaler from the requested clock, clamped to at least 2: a divider of
     * 0 or 1 halts the peripheral rather than running it flat out, so a
     * request for "as fast as possible" would otherwise produce silence.
     */
    {
        nd_u32 div = cfg->hz ? (ND_MSP430_MCLK_HZ / cfg->hz) : 2;
        if (div < 2) div = 2;
        if (div > 0xFFFFu) div = 0xFFFFu;
        UCB0BR0 = (unsigned char)(div & 0xFF);
        UCB0BR1 = (unsigned char)(div >> 8);
    }

    P3SEL |= BIT0 | BIT1 | BIT2;                    /* MOSI, MISO, SCK      */
    UCB0CTL1 &= (unsigned char)~UCSWRST;            /* release              */
    return ND_OK;
#else
    (void)cfg;
    return ND_OK;
#endif
}

void nd_hal_spi_deinit(const nd_spi_cfg *cfg)
{
#if defined(__MSP430__)
    (void)cfg;
    UCB0CTL1 |= UCSWRST;
#else
    (void)cfg;
#endif
}

nd_result nd_hal_spi_write(const nd_spi_cfg *cfg, const nd_u8 *data, nd_u32 octets)
{
#if defined(__MSP430__)
    nd_u32 i;
    (void)cfg;
    for (i = 0; i < octets; i++) {
        while (!(UCB0IFG & UCTXIFG)) { /* wait for the shift register */ }
        UCB0TXBUF = ND_OCTET_GET(data, i);
    }
    /*
     * Drain before returning. A caller that drops chip select immediately
     * afterwards would otherwise cut the final octet short, which shows up as
     * one corrupt pixel at the end of every window write.
     */
    while (UCB0STAT & UCBUSY) { }
    return ND_OK;
#else
    (void)cfg; (void)data; (void)octets;
    return ND_OK;
#endif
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
#if defined(__MSP430__)
    nd_u32 i;
    (void)cfg;
    for (i = 0; i < octets; i++) {
        while (!(UCB0IFG & UCTXIFG)) { }
        UCB0TXBUF = ND_OCTET_GET(tx, i);
        while (!(UCB0IFG & UCRXIFG)) { }
        ND_OCTET_SET(rx, i, (nd_u8)UCB0RXBUF);
    }
    return ND_OK;
#else
    (void)cfg; (void)tx; (void)rx; (void)octets;
    return ND_ERR_UNSUPPORTED;
#endif
}

/* --- I2C and parallel: not wired on this board ------------------------- */
/*
 * ND_ERR_UNSUPPORTED rather than silent success, so a caller learns at
 * begin() that this port cannot drive an I2C panel instead of watching a
 * blank display and suspecting the wiring.
 */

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
