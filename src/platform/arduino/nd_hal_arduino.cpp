/*
 * NiusDisplay - Arduino HAL binding.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Implements the porting seam on top of the Arduino API. This is one binding
 * among several, not the foundation: the same core also runs on 8051, PIC,
 * MSP430, C2000 and bare-metal ARM through their own bindings.
 *
 * Written as C++ because SPI and Wire are C++ objects, with the nd_hal
 * entry points given C linkage so the C core links against them unchanged.
 */

#if defined(ARDUINO)

#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>

extern "C" {
#include "../../core/nd_hal.h"
}

/* =====================================================================
 * GPIO and timing
 * ===================================================================== */

extern "C" void nd_hal_gpio_config(nd_pin pin, nd_pin_mode mode)
{
    if (pin == ND_PIN_NONE) return;
    switch (mode) {
    case ND_PIN_INPUT:        pinMode((uint8_t)pin, INPUT);        break;
    case ND_PIN_INPUT_PULLUP: pinMode((uint8_t)pin, INPUT_PULLUP); break;
    default:                  pinMode((uint8_t)pin, OUTPUT);       break;
    }
}

extern "C" void nd_hal_gpio_write(nd_pin pin, nd_u8 level)
{
    if (pin == ND_PIN_NONE) return;
    digitalWrite((uint8_t)pin, level ? HIGH : LOW);
}

extern "C" nd_u8 nd_hal_gpio_read(nd_pin pin)
{
    if (pin == ND_PIN_NONE) return 0;
    return (nd_u8)(digitalRead((uint8_t)pin) == HIGH ? 1 : 0);
}

extern "C" void nd_hal_delay_us(nd_u16 us) { delayMicroseconds(us); }
extern "C" void nd_hal_delay_ms(nd_u16 ms) { delay(ms); }
extern "C" nd_u32 nd_hal_millis(void)      { return (nd_u32)millis(); }

/* =====================================================================
 * SPI
 * ===================================================================== */

/*
 * One SPISettings rebuilt per transaction rather than cached. beginTransaction
 * is what makes sharing the bus with an SD card or a radio safe, and the cost
 * is a few register writes against transfers that are typically hundreds of
 * octets.
 */
static SPISettings spi_settings(const nd_spi_cfg *cfg)
{
    uint8_t mode;
    switch (cfg->mode) {
    case ND_SPI_MODE1: mode = SPI_MODE1; break;
    case ND_SPI_MODE2: mode = SPI_MODE2; break;
    case ND_SPI_MODE3: mode = SPI_MODE3; break;
    default:           mode = SPI_MODE0; break;
    }
    return SPISettings(cfg->hz ? cfg->hz : 8000000UL, MSBFIRST, mode);
}

extern "C" nd_result nd_hal_spi_init(const nd_spi_cfg *cfg)
{
    if (!cfg) return ND_ERR_PARAM;

    /*
     * Boards differ in whether SPI.begin() accepts pin arguments. The ESP32
     * and RP2040 cores allow remapping; AVR and SAMD have the pins fixed in
     * silicon and offer no such overload. Calling the no-argument form
     * everywhere is the only portable choice, so on remappable cores the
     * sketch is responsible for any non-default mapping before begin().
     */
    SPI.begin();
    return ND_OK;
}

extern "C" void nd_hal_spi_deinit(const nd_spi_cfg *cfg)
{
    (void)cfg;
    SPI.end();
}

extern "C" nd_result nd_hal_spi_write(const nd_spi_cfg *cfg,
                                      const nd_u8 *data, nd_u32 octets)
{
    if (!cfg || !data) return ND_ERR_PARAM;

    SPI.beginTransaction(spi_settings(cfg));
    /*
     * transfer() is given a const-cast copy-free path where the core supports
     * it. Arduino's signature takes void* and writes back received data, which
     * a display never needs; sending octet by octet avoids clobbering a
     * caller's buffer, including one that may live in flash.
     */
    for (nd_u32 i = 0; i < octets; i++)
        SPI.transfer((uint8_t)ND_OCTET_GET(data, i));
    SPI.endTransaction();
    return ND_OK;
}

extern "C" nd_result nd_hal_spi_fill(const nd_spi_cfg *cfg,
                                     const nd_u8 *pattern,
                                     nd_u8 pattern_octets, nd_u32 count)
{
    if (!cfg || !pattern || pattern_octets == 0) return ND_ERR_PARAM;

    /* One transaction for the whole fill. Re-entering per pixel would dominate
       the cost of a screen clear. */
    SPI.beginTransaction(spi_settings(cfg));
    for (nd_u32 n = 0; n < count; n++)
        for (nd_u8 i = 0; i < pattern_octets; i++)
            SPI.transfer((uint8_t)ND_OCTET_GET(pattern, i));
    SPI.endTransaction();
    return ND_OK;
}

extern "C" nd_result nd_hal_spi_transfer(const nd_spi_cfg *cfg, const nd_u8 *tx,
                                         nd_u8 *rx, nd_u32 octets)
{
    if (!cfg || !tx || !rx) return ND_ERR_PARAM;

    /*
     * Touch controllers sharing the display's bus need a much slower clock --
     * an XPT2046 is specified to 2 MHz where the panel runs at 40 -- so the
     * caller's configured speed is honoured here rather than inherited from
     * whatever the display last used. Leaving it fast produces coordinates
     * that jitter wildly and reads as a calibration fault.
     */
    SPI.beginTransaction(spi_settings(cfg));
    for (nd_u32 i = 0; i < octets; i++)
        ND_OCTET_SET(rx, i, (nd_u8)SPI.transfer((uint8_t)ND_OCTET_GET(tx, i)));
    SPI.endTransaction();
    return ND_OK;
}

/* =====================================================================
 * I2C
 * ===================================================================== */

extern "C" nd_result nd_hal_i2c_init(const nd_i2c_cfg *cfg)
{
    if (!cfg) return ND_ERR_PARAM;
    Wire.begin();
    if (cfg->hz) Wire.setClock(cfg->hz);
    return ND_OK;
}

extern "C" void nd_hal_i2c_deinit(const nd_i2c_cfg *cfg) { (void)cfg; }

extern "C" nd_result nd_hal_i2c_write(const nd_i2c_cfg *cfg, nd_u8 prefix,
                                      const nd_u8 *data, nd_u32 octets)
{
    if (!cfg || !data) return ND_ERR_PARAM;

    /*
     * Wire's buffer is 32 octets on AVR (30 usable after the address and the
     * control octet), so a full 128x64 page cannot go out in one transaction.
     * Long writes are split, and every chunk repeats the control octet --
     * omitting it on continuation chunks is a classic OLED bug where the first
     * 30 pixels appear and the rest are read as commands.
     */
    const nd_u32 chunk = 16;
    nd_u32 sent = 0;

    /*
     * A zero-length payload is a real and useful case, not a no-op: devices
     * like the PCF8574 LCD backpack have no registers at all, so a write is
     * one octet that lands straight on the port pins and is carried entirely
     * by the prefix. Looping on `sent < octets` would send nothing.
     */
    if (octets == 0) {
        Wire.beginTransmission((uint8_t)cfg->addr);
        Wire.write((uint8_t)prefix);
        return (Wire.endTransmission() == 0) ? ND_OK : ND_ERR_BUS;
    }

    while (sent < octets) {
        nd_u32 n = (octets - sent) > chunk ? chunk : (octets - sent);

        Wire.beginTransmission((uint8_t)cfg->addr);
        Wire.write((uint8_t)prefix);
        for (nd_u32 i = 0; i < n; i++)
            Wire.write((uint8_t)ND_OCTET_GET(data, sent + i));
        if (Wire.endTransmission() != 0)
            return ND_ERR_BUS;

        sent += n;
    }
    return ND_OK;
}

extern "C" nd_result nd_hal_i2c_read(const nd_i2c_cfg *cfg, nd_u8 *data,
                                     nd_u32 octets)
{
    if (!cfg || !data) return ND_ERR_PARAM;
    if (octets == 0) return ND_OK;

    /*
     * Wire's buffer is 32 octets on AVR, so a longer read is chunked. An
     * FT6x36 frame is 13 octets and fits, but a GT911 reports up to five
     * points and does not.
     */
    nd_u32 got = 0;
    while (got < octets) {
        nd_u32 want = octets - got;
        if (want > 30) want = 30;

        uint8_t n = Wire.requestFrom((uint8_t)cfg->addr, (uint8_t)want);
        if (n == 0) return ND_ERR_BUS;

        for (uint8_t i = 0; i < n && got < octets; i++)
            ND_OCTET_SET(data, got++, (nd_u8)Wire.read());
    }
    return ND_OK;
}

/* =====================================================================
 * Parallel
 * ===================================================================== */

/*
 * Portable bit-banged fallback. Correct everywhere and slow everywhere: a
 * 320x240 RGB565 frame is 153600 octets, each costing 8 digitalWrite calls
 * plus a strobe. Per-core fast paths (AVR direct port writes, ESP32 I2S,
 * RP2040 PIO) replace this in P2; until then a parallel panel works but is
 * not quick, which is the honest trade rather than leaving it unimplemented.
 */
extern "C" nd_result nd_hal_par_init(const nd_par_cfg *cfg)
{
    if (!cfg) return ND_ERR_PARAM;

    for (nd_u8 i = 0; i < cfg->width && i < 16; i++)
        if (cfg->data[i] != ND_PIN_NONE)
            pinMode((uint8_t)cfg->data[i], OUTPUT);

    if (cfg->wr != ND_PIN_NONE) { pinMode((uint8_t)cfg->wr, OUTPUT); digitalWrite((uint8_t)cfg->wr, HIGH); }
    if (cfg->rd != ND_PIN_NONE) { pinMode((uint8_t)cfg->rd, OUTPUT); digitalWrite((uint8_t)cfg->rd, HIGH); }
    if (cfg->cs != ND_PIN_NONE) { pinMode((uint8_t)cfg->cs, OUTPUT); digitalWrite((uint8_t)cfg->cs, HIGH); }
    return ND_OK;
}

extern "C" void nd_hal_par_deinit(const nd_par_cfg *cfg) { (void)cfg; }

extern "C" nd_result nd_hal_par_write(const nd_par_cfg *cfg,
                                      const nd_u8 *data, nd_u32 octets)
{
    if (!cfg || !data) return ND_ERR_PARAM;

    /*
     * A 16-bit bus takes one strobe per WORD, not per octet. An RGB565 pixel
     * is a single 16-bit write there, so consuming one octet per strobe would
     * emit each pixel as two half-pixels and produce a horizontally smeared,
     * doubled image rather than an obvious failure.
     *
     * Octets arrive big-endian, matching how nd_color packs RGB565, so the
     * first octet of a pair carries d15..d8.
     */
    const nd_u8 lanes = (cfg->width == 16) ? 16 : 8;
    const nd_u32 step = (nd_u8)(lanes / 8);

    for (nd_u32 i = 0; i + step <= octets; i += step) {
        nd_u32 v = ND_OCTET_GET(data, i);
        if (step == 2) v = (v << 8) | ND_OCTET_GET(data, i + 1);

        for (nd_u8 b = 0; b < lanes; b++)
            if (cfg->data[b] != ND_PIN_NONE)
                digitalWrite((uint8_t)cfg->data[b], (uint8_t)((v >> b) & 1u));

        /* Data is latched on the rising edge of WR. */
        if (cfg->wr != ND_PIN_NONE) {
            digitalWrite((uint8_t)cfg->wr, LOW);
            digitalWrite((uint8_t)cfg->wr, HIGH);
        }
    }
    return ND_OK;
}

#endif /* ARDUINO */
