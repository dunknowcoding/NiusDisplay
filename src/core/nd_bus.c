/*
 * NiusDisplay - transport abstraction implementation.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 */

#include "nd_bus.h"

/* =====================================================================
 * SPI
 * ===================================================================== */

static nd_result spi_begin(nd_bus *bus) ND_REENTRANT
{
    if (bus->dc != ND_PIN_NONE) {
        nd_hal_gpio_config(bus->dc, ND_PIN_OUTPUT);
        nd_hal_gpio_write(bus->dc, ND_HIGH);
    }
    if (bus->rst != ND_PIN_NONE) {
        nd_hal_gpio_config(bus->rst, ND_PIN_OUTPUT);
        nd_hal_gpio_write(bus->rst, ND_HIGH);
    }
    if (bus->bl != ND_PIN_NONE) {
        nd_hal_gpio_config(bus->bl, ND_PIN_OUTPUT);
        nd_hal_gpio_write(bus->bl, ND_LOW);   /* stay dark until first flush */
    }
    if (bus->cfg.spi.cs != ND_PIN_NONE) {
        nd_hal_gpio_config(bus->cfg.spi.cs, ND_PIN_OUTPUT);
        nd_hal_gpio_write(bus->cfg.spi.cs, ND_HIGH);
    }
    return nd_hal_spi_init(&bus->cfg.spi);
}

static void spi_end(nd_bus *bus) ND_REENTRANT
{
    nd_hal_spi_deinit(&bus->cfg.spi);
}

static void spi_select(nd_bus *bus, nd_u8 selected) ND_REENTRANT
{
    /*
     * Modules without a CS pin tie it low permanently. That works only while
     * the panel is the sole device on the bus, which is why sharing an SPI bus
     * with an SD card fails on those boards. Nothing we can do in software;
     * documented in the module database instead.
     */
    if (bus->cfg.spi.cs != ND_PIN_NONE)
        nd_hal_gpio_write(bus->cfg.spi.cs, selected ? ND_LOW : ND_HIGH);
}

static nd_result spi_cmd(nd_bus *bus, nd_u8 command) ND_REENTRANT
{
    nd_result r;
    if (bus->dc != ND_PIN_NONE)
        nd_hal_gpio_write(bus->dc, ND_LOW);
    r = nd_hal_spi_write(&bus->cfg.spi, &command, 1);
    if (bus->dc != ND_PIN_NONE)
        nd_hal_gpio_write(bus->dc, ND_HIGH);
    return r;
}

static nd_result spi_data(nd_bus *bus, const nd_u8 *data, nd_u32 octets) ND_REENTRANT
{
    if (bus->dc != ND_PIN_NONE)
        nd_hal_gpio_write(bus->dc, ND_HIGH);
    return nd_hal_spi_write(&bus->cfg.spi, data, octets);
}

static nd_result spi_fill(nd_bus *bus, const nd_u8 *pattern,
                          nd_u8 pattern_octets, nd_u32 count) ND_REENTRANT
{
    if (bus->dc != ND_PIN_NONE)
        nd_hal_gpio_write(bus->dc, ND_HIGH);
    return nd_hal_spi_fill(&bus->cfg.spi, pattern, pattern_octets, count);
}

static const nd_bus_vt SPI_VT = {
    spi_begin, spi_end, spi_cmd, spi_data, spi_fill, spi_select
};

/* =====================================================================
 * I2C
 * ===================================================================== */
/*
 * I2C panels have no D/C pin; a leading control octet carries the same
 * information. 0x00 introduces commands, 0x40 introduces data. Sending data
 * with the command prefix is the single most common I2C OLED bug: the panel
 * accepts the transfer, interprets pixels as commands, and shows nothing or
 * garbage without any error.
 */
#define ND_I2C_CTRL_CMD  0x00u
#define ND_I2C_CTRL_DATA 0x40u

static nd_result i2c_begin(nd_bus *bus) ND_REENTRANT
{
    if (bus->rst != ND_PIN_NONE) {
        nd_hal_gpio_config(bus->rst, ND_PIN_OUTPUT);
        nd_hal_gpio_write(bus->rst, ND_HIGH);
    }
    return nd_hal_i2c_init(&bus->cfg.i2c);
}

static void i2c_end(nd_bus *bus) ND_REENTRANT
{
    nd_hal_i2c_deinit(&bus->cfg.i2c);
}

static void i2c_select(nd_bus *bus, nd_u8 selected) ND_REENTRANT
{
    ND_UNUSED(bus);
    ND_UNUSED(selected);   /* addressing replaces chip select */
}

static nd_result i2c_cmd(nd_bus *bus, nd_u8 command) ND_REENTRANT
{
    return nd_hal_i2c_write(&bus->cfg.i2c, ND_I2C_CTRL_CMD, &command, 1);
}

static nd_result i2c_data(nd_bus *bus, const nd_u8 *data, nd_u32 octets) ND_REENTRANT
{
    return nd_hal_i2c_write(&bus->cfg.i2c, ND_I2C_CTRL_DATA, data, octets);
}

static nd_result i2c_fill(nd_bus *bus, const nd_u8 *pattern,
                          nd_u8 pattern_octets, nd_u32 count) ND_REENTRANT
{
    /*
     * No hardware fill on I2C. Chunked rather than one transfer per pattern,
     * because each transaction costs an address phase; at 400 kHz that
     * overhead dominates a full-screen clear.
     */
    nd_u8 chunk[16];
    nd_u8 i, n;
    nd_u32 remaining = count;

    if (pattern_octets == 0 || pattern_octets > sizeof chunk)
        return ND_ERR_PARAM;

    n = (nd_u8)((sizeof chunk / pattern_octets) * pattern_octets);
    for (i = 0; i < n; i++)
        ND_OCTET_SET(chunk, i, ND_OCTET_GET(pattern, i % pattern_octets));

    while (remaining) {
        nd_u32 this_octets = (nd_u32)pattern_octets *
                             ((remaining > (nd_u32)(n / pattern_octets))
                                  ? (nd_u32)(n / pattern_octets) : remaining);
        nd_result r = nd_hal_i2c_write(&bus->cfg.i2c, ND_I2C_CTRL_DATA,
                                       chunk, this_octets);
        if (r != ND_OK) return r;
        remaining -= this_octets / pattern_octets;
    }
    return ND_OK;
}

static const nd_bus_vt I2C_VT = {
    i2c_begin, i2c_end, i2c_cmd, i2c_data, i2c_fill, i2c_select
};

/* =====================================================================
 * Parallel
 * ===================================================================== */

static nd_result par_begin(nd_bus *bus) ND_REENTRANT
{
    if (bus->dc != ND_PIN_NONE) {
        nd_hal_gpio_config(bus->dc, ND_PIN_OUTPUT);
        nd_hal_gpio_write(bus->dc, ND_HIGH);
    }
    if (bus->rst != ND_PIN_NONE) {
        nd_hal_gpio_config(bus->rst, ND_PIN_OUTPUT);
        nd_hal_gpio_write(bus->rst, ND_HIGH);
    }
    if (bus->bl != ND_PIN_NONE) {
        nd_hal_gpio_config(bus->bl, ND_PIN_OUTPUT);
        nd_hal_gpio_write(bus->bl, ND_LOW);
    }
    return nd_hal_par_init(&bus->cfg.par);
}

static void par_end(nd_bus *bus) ND_REENTRANT
{
    nd_hal_par_deinit(&bus->cfg.par);
}

static void par_select(nd_bus *bus, nd_u8 selected) ND_REENTRANT
{
    if (bus->cfg.par.cs != ND_PIN_NONE)
        nd_hal_gpio_write(bus->cfg.par.cs, selected ? ND_LOW : ND_HIGH);
}

static nd_result par_cmd(nd_bus *bus, nd_u8 command) ND_REENTRANT
{
    nd_result r;
    if (bus->dc != ND_PIN_NONE)
        nd_hal_gpio_write(bus->dc, ND_LOW);
    r = nd_hal_par_write(&bus->cfg.par, &command, 1);
    if (bus->dc != ND_PIN_NONE)
        nd_hal_gpio_write(bus->dc, ND_HIGH);
    return r;
}

static nd_result par_data(nd_bus *bus, const nd_u8 *data, nd_u32 octets) ND_REENTRANT
{
    if (bus->dc != ND_PIN_NONE)
        nd_hal_gpio_write(bus->dc, ND_HIGH);
    return nd_hal_par_write(&bus->cfg.par, data, octets);
}

static nd_result par_fill(nd_bus *bus, const nd_u8 *pattern,
                          nd_u8 pattern_octets, nd_u32 count) ND_REENTRANT
{
    nd_u32 i;
    nd_result r;
    if (bus->dc != ND_PIN_NONE)
        nd_hal_gpio_write(bus->dc, ND_HIGH);
    for (i = 0; i < count; i++) {
        r = nd_hal_par_write(&bus->cfg.par, pattern, pattern_octets);
        if (r != ND_OK) return r;
    }
    return ND_OK;
}

static const nd_bus_vt PAR_VT = {
    par_begin, par_end, par_cmd, par_data, par_fill, par_select
};

/* =====================================================================
 * Construction
 * ===================================================================== */

static void bus_clear(nd_bus *bus)
{
    bus->dc = ND_PIN_NONE;
    bus->rst = ND_PIN_NONE;
    bus->bl = ND_PIN_NONE;
    bus->user = 0;
}

nd_result nd_bus_spi_setup(nd_bus *bus, const nd_spi_cfg *cfg,
                           nd_pin dc, nd_pin rst, nd_pin bl)
{
    if (!bus || !cfg) return ND_ERR_PARAM;
    bus_clear(bus);
    bus->vt = &SPI_VT;
    bus->kind = ND_BUS_SPI;
    bus->cfg.spi = *cfg;
    bus->dc = dc;
    bus->rst = rst;
    bus->bl = bl;
    return ND_OK;
}

nd_result nd_bus_i2c_setup(nd_bus *bus, const nd_i2c_cfg *cfg, nd_pin rst)
{
    if (!bus || !cfg) return ND_ERR_PARAM;
    bus_clear(bus);
    bus->vt = &I2C_VT;
    bus->kind = ND_BUS_I2C;
    bus->cfg.i2c = *cfg;
    bus->rst = rst;
    return ND_OK;
}

nd_result nd_bus_par_setup(nd_bus *bus, const nd_par_cfg *cfg,
                           nd_pin dc, nd_pin rst, nd_pin bl)
{
    if (!bus || !cfg) return ND_ERR_PARAM;
    if (cfg->width != 8 && cfg->width != 16) return ND_ERR_PARAM;
    bus_clear(bus);
    bus->vt = &PAR_VT;
    bus->kind = (cfg->width == 8) ? ND_BUS_PAR8 : ND_BUS_PAR16;
    bus->cfg.par = *cfg;
    bus->dc = dc;
    bus->rst = rst;
    bus->bl = bl;
    return ND_OK;
}

/* =====================================================================
 * Operations
 * ===================================================================== */

nd_result nd_bus_begin(nd_bus *bus)
{
    if (!bus || !bus->vt) return ND_ERR_PARAM;
    return bus->vt->begin(bus);
}

void nd_bus_end(nd_bus *bus)
{
    if (bus && bus->vt) bus->vt->end(bus);
}

nd_result nd_bus_cmd(nd_bus *bus, nd_u8 command)
{
    if (!bus || !bus->vt) return ND_ERR_PARAM;
    return bus->vt->cmd(bus, command);
}

nd_result nd_bus_data(nd_bus *bus, const nd_u8 *data, nd_u32 octets)
{
    if (!bus || !bus->vt) return ND_ERR_PARAM;
    if (octets == 0) return ND_OK;
    return bus->vt->data(bus, data, octets);
}

nd_result nd_bus_data_u8(nd_bus *bus, nd_u8 value)
{
    return nd_bus_data(bus, &value, 1);
}

nd_result nd_bus_fill(nd_bus *bus, const nd_u8 *pattern,
                      nd_u8 pattern_octets, nd_u32 count)
{
    if (!bus || !bus->vt) return ND_ERR_PARAM;
    if (count == 0) return ND_OK;
    return bus->vt->fill(bus, pattern, pattern_octets, count);
}

void nd_bus_select(nd_bus *bus, nd_u8 selected)
{
    if (bus && bus->vt) bus->vt->select(bus, selected);
}

void nd_bus_reset_pulse(nd_bus *bus)
{
    if (!bus || bus->rst == ND_PIN_NONE) return;

    /*
     * Timings are the loosest that satisfy the panels in the catalogue rather
     * than any single datasheet: ST7789 wants 10 us minimum low, SSD1681 wants
     * 10 ms, and the post-reset settle before commands are accepted runs to
     * 120 ms on ST77xx. Being generous here costs milliseconds once at
     * startup and removes a whole class of intermittent failures that only
     * appear on cold boot or at low temperature.
     */
    nd_hal_gpio_write(bus->rst, ND_HIGH);
    nd_hal_delay_ms(10);
    nd_hal_gpio_write(bus->rst, ND_LOW);
    nd_hal_delay_ms(10);
    nd_hal_gpio_write(bus->rst, ND_HIGH);
    nd_hal_delay_ms(120);
}

void nd_bus_backlight(nd_bus *bus, nd_u8 duty)
{
    if (!bus || bus->bl == ND_PIN_NONE) return;
#ifdef ND_HAL_HAS_PWM
    nd_hal_pwm_write(bus->bl, duty);
#else
    nd_hal_gpio_write(bus->bl, duty ? ND_HIGH : ND_LOW);
#endif
}
