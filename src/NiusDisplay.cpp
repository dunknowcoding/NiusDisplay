/*
 * NiusDisplay - Arduino API implementation.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 */

#if defined(ARDUINO)

#include "NiusDisplay.h"

uint32_t NiusTFT::bufferSize() const
{
    nd_panel_cfg cfg;
    if (nd_module_config(_module, &cfg) != ND_OK) return 0;
    return nd_gfx_buffer_octets(ND_RENDER_FULL, cfg.width, cfg.height,
                                cfg.pixfmt, 0);
}

bool NiusTFT::begin()
{
    nd_panel_cfg cfg;
    nd_spi_cfg   spi;

    /*
     * An unknown module is a hard failure rather than a default. Substituting
     * a guess produces a shifted or mirrored image, which is far harder to
     * diagnose than a begin() that returns false.
     */
    if (nd_module_config(_module, &cfg) != ND_OK) return false;

    spi.sck = ND_PIN_NONE;      /* the Arduino core owns the SPI pins */
    spi.mosi = ND_PIN_NONE;
    spi.miso = ND_PIN_NONE;
    spi.cs = (_cs < 0) ? ND_PIN_NONE : (nd_pin)_cs;
    spi.hz = _hz;
    spi.mode = ND_SPI_MODE0;
    spi.bus_index = 0;

    if (nd_bus_spi_setup(&_bus, &spi,
                         (_dc  < 0) ? ND_PIN_NONE : (nd_pin)_dc,
                         (_rst < 0) ? ND_PIN_NONE : (nd_pin)_rst,
                         (_bl  < 0) ? ND_PIN_NONE : (nd_pin)_bl) != ND_OK)
        return false;

    if (nd_bus_begin(&_bus) != ND_OK) return false;

    /*
     * CS is asserted once and left low. Releasing it between operations would
     * be correct for a shared bus, but the panel is usually alone on it and
     * per-transfer toggling costs real time on a slow core. Sketches sharing
     * the bus should call nd_bus_select() around foreign transfers.
     */
    nd_bus_select(&_bus, 1);

    switch (nd_module_controller(_module)) {
    case ND_CTRL_ST7789:
        if (nd_st7789_init(&_panel, &_bus, &cfg) != ND_OK) return false;
        break;
    case ND_CTRL_ST7735:
        if (nd_st7735_init(&_panel, &_bus, &cfg) != ND_OK) return false;
        break;
    case ND_CTRL_ILI9341:
        if (nd_ili9341_init(&_panel, &_bus, &cfg) != ND_OK) return false;
        break;
    case ND_CTRL_GC9A01:
        if (nd_gc9a01_init(&_panel, &_bus, &cfg) != ND_OK) return false;
        break;
    default:
        /* The module is in the database but its driver is not written yet.
           Failing here is honest; pretending otherwise would draw nothing and
           look like a wiring fault. */
        return false;
    }

    {
        uint8_t mode = _buf ? ND_RENDER_FULL : ND_RENDER_DIRECT;
        if (nd_gfx_init(&_gfx, &_panel, mode, _buf, _bufOctets, 0) != ND_OK)
            return false;
    }

    nd_text_init(&_txt, &nd_font5x7);
    nd_text_set_color(&_txt, NIUS_WHITE, NIUS_BLACK, ND_FALSE);

    /* Backlight on only once the panel is initialised, so the user never sees
       an uninitialised frame of noise. */
    nd_bus_backlight(&_bus, 255);

    _ready = true;
    return true;
}

#endif /* ARDUINO */

/* =====================================================================
 * NiusOLED
 * ===================================================================== */

bool NiusOLED::begin()
{
    nd_panel_cfg cfg;

    if (nd_module_config(_module, &cfg) != ND_OK) return false;

    nd_controller ctrl = nd_module_controller(_module);
    if (ctrl != ND_CTRL_SSD1306 && ctrl != ND_CTRL_SH1106) return false;

    if (_i2c) {
        nd_i2c_cfg i2c;
        i2c.sda = ND_PIN_NONE;      /* the Arduino core owns the pins */
        i2c.scl = ND_PIN_NONE;
        i2c.hz = _hz;
        i2c.addr = _addr;
        i2c.bus_index = 0;
        if (nd_bus_i2c_setup(&_bus, &i2c,
                             (_rst < 0) ? ND_PIN_NONE : (nd_pin)_rst) != ND_OK)
            return false;
    } else {
        nd_spi_cfg spi;
        spi.sck = ND_PIN_NONE;
        spi.mosi = ND_PIN_NONE;
        spi.miso = ND_PIN_NONE;
        spi.cs = (_cs < 0) ? ND_PIN_NONE : (nd_pin)_cs;
        spi.hz = _hz;
        spi.mode = ND_SPI_MODE0;
        spi.bus_index = 0;
        if (nd_bus_spi_setup(&_bus, &spi,
                             (_dc  < 0) ? ND_PIN_NONE : (nd_pin)_dc,
                             (_rst < 0) ? ND_PIN_NONE : (nd_pin)_rst,
                             ND_PIN_NONE) != ND_OK)
            return false;
    }

    if (nd_bus_begin(&_bus) != ND_OK) return false;
    if (!_i2c) nd_bus_select(&_bus, 1);

    if (nd_ssd1306_init(&_panel, &_bus, &cfg) != ND_OK) return false;

    /*
     * Always FULL: these controllers cannot do random access, so DIRECT is
     * not available at all. The buffer is a member rather than a caller
     * argument because without one the class simply cannot function.
     */
    if (nd_gfx_init(&_gfx, &_panel, ND_RENDER_FULL, _buf, sizeof(_buf), 0) != ND_OK)
        return false;

    nd_text_init(&_txt, &nd_font5x7);
    nd_text_set_color(&_txt, NIUS_WHITE, NIUS_BLACK, ND_FALSE);

    /* Start from a known-blank panel: OLED RAM powers up with random
       contents, so skipping this shows noise until the first flush. */
    nd_gfx_fill_screen(&_gfx, NIUS_BLACK);
    nd_gfx_flush(&_gfx);

    _ready = true;
    return true;
}
