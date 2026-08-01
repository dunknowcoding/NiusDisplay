/*
 * NiusDisplay - 8051 port of the porting seam (SDCC).
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * A worked example of what a Tier 3 port is: implement the ~12 functions in
 * nd_hal.h and every driver, the graphics layer and the widget toolkit work
 * unchanged. Nothing above this file knows it is running on an 8051.
 *
 * This targets a generic mcs51 with GPIO bit-banged on P1 and P2. A real
 * board substitutes its own register names; the SHAPE is what matters here.
 *
 * SDCC NOTE. Every function reached through a function pointer must carry
 * ND_REENTRANT, which nd_hal.h already applies to the vtable signatures. The
 * plain HAL functions below are called directly, so they do not need it --
 * but a port that adds its own callbacks will.
 */

#include "../../src/core/nd_hal.h"

#ifdef __SDCC
#include <mcs51/8051.h>
#endif

/*
 * Pin numbering: 0..7 are P1.0..P1.7, 8..15 are P2.0..P2.7. A flat integer
 * space keeps nd_pin portable; mapping it to ports is precisely this port's
 * job.
 */
#define PORT_OF(p)  ((p) >> 3)
#define BIT_OF(p)   ((p) & 7)

static nd_u32 g_ticks;      /* milliseconds since boot */

void nd_hal_gpio_config(nd_pin pin, nd_pin_mode mode)
{
    /*
     * Classic 8051 ports are quasi-bidirectional: writing 1 both drives high
     * weakly and enables input. There is no direction register to set, so
     * "configure as input" means "write 1 and read it back".
     */
    if (mode != ND_PIN_OUTPUT) nd_hal_gpio_write(pin, ND_HIGH);
}

void nd_hal_gpio_write(nd_pin pin, nd_u8 level)
{
#ifdef __SDCC
    nd_u8 mask = (nd_u8)(1u << BIT_OF(pin));
    if (PORT_OF(pin) == 0) { if (level) P1 |= mask; else P1 &= (nd_u8)~mask; }
    else                   { if (level) P2 |= mask; else P2 &= (nd_u8)~mask; }
#else
    (void)pin; (void)level;
#endif
}

nd_u8 nd_hal_gpio_read(nd_pin pin)
{
#ifdef __SDCC
    nd_u8 mask = (nd_u8)(1u << BIT_OF(pin));
    return (nd_u8)((PORT_OF(pin) == 0 ? (P1 & mask) : (P2 & mask)) ? 1 : 0);
#else
    (void)pin;
    return 0;
#endif
}

/*
 * Busy-wait timing. Calibrated for a 12 MHz crystal with the classic 12-clock
 * machine cycle, which is what the cheap parts still ship with. A board with
 * a different clock or a modern single-cycle core must adjust ND_8051_LOOPS_US
 * or the display init delays will be wrong -- and an ST7735 with a short
 * sleep-out works warm and fails cold, which is a miserable thing to debug.
 */
#ifndef ND_8051_LOOPS_US
#define ND_8051_LOOPS_US 1
#endif

void nd_hal_delay_us(nd_u16 us)
{
    nd_u16 i;
    while (us--) for (i = 0; i < ND_8051_LOOPS_US; i++) { /* spin */ }
}

void nd_hal_delay_ms(nd_u16 ms)
{
    while (ms--) { nd_hal_delay_us(1000); g_ticks++; }
}

/*
 * Milliseconds since boot, advanced by the delay path rather than a timer
 * interrupt. That is honest for a port with no timer configured, and it is
 * enough for the e-paper BUSY timeouts, which only ever measure spans that
 * contain delays. A port that needs a real clock should drive g_ticks from a
 * timer ISR instead.
 */
nd_u32 nd_hal_millis(void) { return g_ticks; }

/* --- SPI, bit-banged --------------------------------------------------- */

/*
 * Bus transports.
 *
 * SDCC eliminates dead code per MODULE, not per function, so every one of
 * these is linked even by a sketch that only drives a TM1637 over two GPIOs.
 * Nine of this file's sixteen functions are bus code a segment display never
 * touches.
 *
 * ND_HAL_BUSES=0 compiles them out. A segment or character display needs only
 * GPIO and delay, and is the case where the saving matters most.
 */
#ifndef ND_HAL_BUSES
#  define ND_HAL_BUSES 1
#endif

#if ND_HAL_BUSES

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
        /* MSB first, mode 0: data on the rising edge. */
        for (b = 0; b < 8; b++) {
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
            /* Sample on the rising edge, before the clock falls. */
            in = (nd_u8)((in << 1) | nd_hal_gpio_read(cfg->miso));
            nd_hal_gpio_write(cfg->sck, ND_LOW);
            out = (nd_u8)(out << 1);
        }
        ND_OCTET_SET(rx, i, in);
    }
    return ND_OK;
}

/* --- I2C and parallel: not wired on this board ------------------------- */
/*
 * Returning ND_ERR_UNSUPPORTED rather than silently succeeding is what lets a
 * caller discover at begin() that this port cannot drive an I2C panel, rather
 * than watching a blank display and suspecting the wiring.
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

#endif /* ND_HAL_BUSES */
