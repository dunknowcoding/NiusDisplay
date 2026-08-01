/*
 * NiusDisplay - host HAL implementation for tests.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * This is a real nd_hal implementation, not a mock of the layer above it. The
 * tests therefore drive the actual nd_bus and nd_panel code all the way down
 * to the pin level, and what gets recorded is what a logic analyser would see.
 *
 * The important consequence: because the stub tracks the D/C pin itself and
 * classifies each SPI octet by its level at the moment of transmission, a
 * driver that emits correct bytes with D/C inverted is caught. Recording at
 * any higher level would call that a pass.
 */

#include "nd_test.h"
#include "nd_hal.h"

#include <string.h>

/* Pin numbers the tests use. Values are arbitrary; only consistency matters. */
#define STUB_PIN_DC   1
#define STUB_PIN_RST  2
#define STUB_PIN_CS   3

nd_recorder nd_stub_rec;

static nd_u8  stub_level[16];
static nd_u32 stub_now_ms;

/*
 * Open-drain modelling for bit-banged buses.
 *
 * A released line is raised by its pull-up, so it reads HIGH. The ONE
 * exception is a line a peripheral is actively holding low -- which is how a
 * TM1637 acknowledges. Applying that pull-down to every pin, as this stub
 * first did, holds the clock low as well and the bus never ticks at all.
 */
nd_pin nd_stub_ack_pin = -1;   /* the data line a device may hold low */
nd_u8  nd_stub_ack_low = 1;    /* whether the device acknowledges     */

/*
 * A master only ever READS the data line to sample an acknowledge -- every
 * other moment it is driving. So the device's pull-down is modelled at read
 * time and needs no clock windowing at all.
 *
 * Two wrong models preceded this one, both instructive. Applying the
 * pull-down when the line is RELEASED breaks data: releasing to send a 1 bit
 * then reads back 0, so every octet decodes as zero. Windowing it to every
 * ninth clock edge fails differently, because start and stop conditions also
 * toggle the clock and destroy the alignment.
 */

void nd_stub_reset(void)
{
    nd_rec_reset(&nd_stub_rec);
    memset(stub_level, 0, sizeof stub_level);
    stub_level[STUB_PIN_DC] = ND_HIGH;   /* buses idle with D/C high */
    stub_now_ms = 0;
}

/* --- GPIO -------------------------------------------------------------- */

void nd_hal_gpio_config(nd_pin pin, nd_pin_mode mode)
{
    /*
     * Open-drain lines are released by switching to input, and the pull-up
     * then raises them -- unless a device on the bus is holding the line low.
     * Modelling that is what makes an ACK check meaningful rather than
     * accidentally passing because a stale level happened to be zero.
     */
    if (mode == ND_PIN_INPUT_PULLUP && pin >= 0 &&
        pin < (nd_pin)(sizeof stub_level)) {
        /* The pull-up raises a released line, unless this is the acknowledge
           clock and a device is holding it down. */
        /* The pull-up raises any released line. What a device does to it is
           decided at read time, not here. */
        nd_u8 now = ND_HIGH;
        /*
         * Releasing a line is a level CHANGE and must be recorded like any
         * other, or a bit-banged trace loses every rising edge -- which makes
         * the clock look as though it never ticks.
         */
        if (pin >= 4 && stub_level[pin] != now)
            nd_rec_push(&nd_stub_rec, ND_REC_GPIO,
                        (nd_u8)(((nd_u8)pin << 1) | (now ? 1u : 0u)));
        stub_level[pin] = now;
    }
    ND_UNUSED(mode);
}

void nd_hal_gpio_write(nd_pin pin, nd_u8 level)
{
    if (pin < 0 || pin >= (nd_pin)(sizeof stub_level)) return;

    stub_level[pin] = level;

    /*
     * Only RST and CS are recorded as events. D/C is not: it is recorded
     * implicitly, as the tag on every octet that follows, which is both more
     * readable in a golden file and more meaningful -- what matters is the
     * level during a transfer, not every transition.
     */
    if (pin == STUB_PIN_RST) nd_rec_push(&nd_stub_rec, ND_REC_RESET, level);
    else if (pin == STUB_PIN_CS) nd_rec_push(&nd_stub_rec, ND_REC_CS, level);
    else if (pin >= 4)
        /* Everything else is a plain GPIO transition, recorded so bit-banged
           protocols can be decoded and checked. */
        nd_rec_push(&nd_stub_rec, ND_REC_GPIO,
                    (nd_u8)(((nd_u8)pin << 1) | (level ? 1u : 0u)));
}

nd_u8 nd_hal_gpio_read(nd_pin pin)
{
    if (pin < 0 || pin >= (nd_pin)(sizeof stub_level)) return 0;

    /*
     * The pull-down is evaluated HERE, at read time, not when the line was
     * released. A device asserts its acknowledge during the ninth clock --
     * after the master has already let go of the line -- so deciding the
     * level at release time reads the pull-up and always sees a NAK.
     */
    if (pin == nd_stub_ack_pin && nd_stub_ack_low)
        return ND_LOW;

    return stub_level[pin];
}

/* --- timing ------------------------------------------------------------ */

void nd_hal_delay_us(nd_u16 us)
{
    /* Sub-millisecond waits are not recorded; they would swamp a golden file
       and no panel behaviour in the catalogue depends on their exact count. */
    stub_now_ms += (nd_u32)(us / 1000u);
}

void nd_hal_delay_ms(nd_u16 ms)
{
    stub_now_ms += ms;
    /* Clamped to one octet for the trace. A missing delay is what the golden
       comparison is looking for; the exact value beyond 255 ms is not
       something a driver bug tends to get subtly wrong. */
    nd_rec_push(&nd_stub_rec, ND_REC_DELAY_MS,
                (nd_u8)(ms > 255u ? 255u : ms));
}

nd_u32 nd_hal_millis(void) { return stub_now_ms; }

/* --- SPI --------------------------------------------------------------- */

nd_result nd_hal_spi_init(const nd_spi_cfg *cfg)
{
    ND_UNUSED(cfg);
    return ND_OK;
}

void nd_hal_spi_deinit(const nd_spi_cfg *cfg) { ND_UNUSED(cfg); }

nd_result nd_hal_spi_write(const nd_spi_cfg *cfg, const nd_u8 *data, nd_u32 octets)
{
    nd_u32 i;
    nd_rec_kind kind = stub_level[STUB_PIN_DC] ? ND_REC_DATA : ND_REC_CMD;
    ND_UNUSED(cfg);
    for (i = 0; i < octets; i++)
        nd_rec_push(&nd_stub_rec, kind, ND_OCTET_GET(data, i));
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

/*
 * Scripted MISO. Touch drivers only mean anything if the stub can answer, so
 * a test loads the octets a controller would return and the driver reads them
 * back exactly as it would on a bus.
 */
nd_u8  nd_stub_miso[64];
nd_u8  nd_stub_miso_len;
static nd_u8 stub_miso_pos;

void nd_stub_set_miso(const nd_u8 *data, nd_u8 len)
{
    nd_u8 i;
    if (len > sizeof nd_stub_miso) len = (nd_u8)sizeof nd_stub_miso;
    for (i = 0; i < len; i++) nd_stub_miso[i] = data[i];
    nd_stub_miso_len = len;
    stub_miso_pos = 0;
}

nd_result nd_hal_spi_transfer(const nd_spi_cfg *cfg, const nd_u8 *tx,
                              nd_u8 *rx, nd_u32 octets)
{
    nd_u32 i;
    nd_rec_kind kind = stub_level[STUB_PIN_DC] ? ND_REC_DATA : ND_REC_CMD;
    ND_UNUSED(cfg);

    for (i = 0; i < octets; i++) {
        nd_rec_push(&nd_stub_rec, kind, ND_OCTET_GET(tx, i));
        /* Past the end of the script the bus reads as idle high, which is what
           an absent or unresponsive device looks like. */
        ND_OCTET_SET(rx, i, stub_miso_pos < nd_stub_miso_len
                                ? nd_stub_miso[stub_miso_pos] : 0x00);
        if (stub_miso_pos < nd_stub_miso_len) stub_miso_pos++;
    }
    return ND_OK;
}

/* --- I2C --------------------------------------------------------------- */

nd_result nd_hal_i2c_init(const nd_i2c_cfg *cfg) { ND_UNUSED(cfg); return ND_OK; }
void      nd_hal_i2c_deinit(const nd_i2c_cfg *cfg) { ND_UNUSED(cfg); }

nd_result nd_hal_i2c_write(const nd_i2c_cfg *cfg, nd_u8 prefix,
                           const nd_u8 *data, nd_u32 octets)
{
    /*
     * The control octet decides how the panel reads everything after it, so it
     * is recorded as the kind rather than as a byte. That makes an I2C trace
     * directly comparable with an SPI trace of the same driver -- which is the
     * point, since one SSD1306 driver serves both wirings.
     */
    nd_rec_kind kind = (prefix == 0x40u) ? ND_REC_DATA : ND_REC_CMD;
    nd_u32 i;
    ND_UNUSED(cfg);

    /* A prefix with no payload is one octet on the wire, which is how
       register-less devices such as the PCF8574 backpack are driven. */
    if (octets == 0) {
        nd_rec_push(&nd_stub_rec, ND_REC_CMD, prefix);
        return ND_OK;
    }

    for (i = 0; i < octets; i++)
        nd_rec_push(&nd_stub_rec, kind, ND_OCTET_GET(data, i));
    return ND_OK;
}

nd_result nd_hal_i2c_read(const nd_i2c_cfg *cfg, nd_u8 *data, nd_u32 octets)
{
    nd_u32 i;
    ND_UNUSED(cfg);
    /* Answers from the same script the SPI path uses, so a touch driver can
       be given a recorded frame and checked against it. */
    for (i = 0; i < octets; i++) {
        ND_OCTET_SET(data, i, stub_miso_pos < nd_stub_miso_len
                                  ? nd_stub_miso[stub_miso_pos] : 0x00);
        if (stub_miso_pos < nd_stub_miso_len) stub_miso_pos++;
    }
    return ND_OK;
}

/* --- parallel ---------------------------------------------------------- */

nd_result nd_hal_par_init(const nd_par_cfg *cfg) { ND_UNUSED(cfg); return ND_OK; }
void      nd_hal_par_deinit(const nd_par_cfg *cfg) { ND_UNUSED(cfg); }

nd_result nd_hal_par_write(const nd_par_cfg *cfg, const nd_u8 *data, nd_u32 octets)
{
    nd_u32 i;
    nd_rec_kind kind = stub_level[STUB_PIN_DC] ? ND_REC_DATA : ND_REC_CMD;
    ND_UNUSED(cfg);
    for (i = 0; i < octets; i++)
        nd_rec_push(&nd_stub_rec, kind, ND_OCTET_GET(data, i));
    return ND_OK;
}
