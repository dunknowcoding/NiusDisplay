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
    if (ctrl != ND_CTRL_SSD1306 && ctrl != ND_CTRL_SH1106 &&
        ctrl != ND_CTRL_ST7920) return false;

    /*
     * The ST7920 has no D/C line -- RS travels inside a sync octet -- and its
     * chip select is active HIGH, the opposite of nd_bus. Both are forced here
     * rather than trusted from the constructor, because a D/C pin driven
     * against this panel corrupts every transfer and an asserted-low CS
     * deselects it entirely. Tie CS high on the module.
     */
    if (ctrl == ND_CTRL_ST7920) { _i2c = false; _dc = -1; _cs = -1; }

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

    if (ctrl == ND_CTRL_ST7920) {
        if (nd_st7920_init(&_panel, &_bus, &cfg) != ND_OK) return false;
    } else {
        if (nd_ssd1306_init(&_panel, &_bus, &cfg) != ND_OK) return false;
    }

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

/* =====================================================================
 * NiusMatrix
 * ===================================================================== */

bool NiusMatrix::begin()
{
    nd_panel_cfg cfg;
    nd_spi_cfg   spi;

    spi.sck = ND_PIN_NONE;
    spi.mosi = ND_PIN_NONE;
    spi.miso = ND_PIN_NONE;
    spi.cs = (_cs < 0) ? ND_PIN_NONE : (nd_pin)_cs;
    spi.hz = _hz;
    spi.mode = ND_SPI_MODE0;
    spi.bus_index = 0;

    /* No D/C pin: every MAX7219 transfer is a 16-bit register write, so there
       is no command/data distinction to carry. */
    if (nd_bus_spi_setup(&_bus, &spi, ND_PIN_NONE, ND_PIN_NONE, ND_PIN_NONE) != ND_OK)
        return false;
    if (nd_bus_begin(&_bus) != ND_OK) return false;

    if (nd_max7219_init(&_panel, &_bus, _devices, _wiring, &cfg) != ND_OK)
        return false;

    if (nd_gfx_init(&_gfx, &_panel, ND_RENDER_FULL,
                    _buf, (nd_u32)_devices * 8u, 0) != ND_OK)
        return false;

    nd_text_init(&_txt, &nd_font5x7);
    nd_text_set_color(&_txt, NIUS_WHITE, NIUS_BLACK, ND_FALSE);

    nd_gfx_fill_screen(&_gfx, NIUS_BLACK);
    nd_gfx_flush(&_gfx);

    _ready = true;
    return true;
}

/* =====================================================================
 * NiusCharLCD
 * ===================================================================== */

bool NiusCharLCD::begin()
{
    nd_hd44780_cfg cfg;

    cfg.cols = _cols;
    cfg.rows = _rows;
    cfg.rs = cfg.en = cfg.d4 = cfg.d5 = cfg.d6 = cfg.d7 = ND_PIN_NONE;
    cfg.backlight = ND_PIN_NONE;

    if (_i2c) {
        nd_i2c_cfg i2c;
        i2c.sda = ND_PIN_NONE;
        i2c.scl = ND_PIN_NONE;
        i2c.hz = 100000UL;
        i2c.addr = _addr;
        i2c.bus_index = 0;
        if (nd_bus_i2c_setup(&_bus, &i2c, ND_PIN_NONE) != ND_OK) return false;
        cfg.wiring = ND_HD44780_I2C_PCF8574;
    } else {
        nd_spi_cfg dummy;
        dummy.sck = dummy.mosi = dummy.miso = dummy.cs = ND_PIN_NONE;
        dummy.hz = 0; dummy.mode = ND_SPI_MODE0; dummy.bus_index = 0;
        /* Parallel wiring drives GPIO directly; the bus object exists only so
           the driver has somewhere to hang its config. */
        if (nd_bus_spi_setup(&_bus, &dummy, ND_PIN_NONE, ND_PIN_NONE,
                             ND_PIN_NONE) != ND_OK)
            return false;
        cfg.wiring = ND_HD44780_PARALLEL_4BIT;
        cfg.rs = (_rs < 0) ? ND_PIN_NONE : (nd_pin)_rs;
        cfg.en = (_en < 0) ? ND_PIN_NONE : (nd_pin)_en;
        cfg.d4 = (_d4 < 0) ? ND_PIN_NONE : (nd_pin)_d4;
        cfg.d5 = (_d5 < 0) ? ND_PIN_NONE : (nd_pin)_d5;
        cfg.d6 = (_d6 < 0) ? ND_PIN_NONE : (nd_pin)_d6;
        cfg.d7 = (_d7 < 0) ? ND_PIN_NONE : (nd_pin)_d7;
        cfg.backlight = (_bl < 0) ? ND_PIN_NONE : (nd_pin)_bl;
    }

    if (nd_bus_begin(&_bus) != ND_OK) return false;
    if (nd_hd44780_init(&_lcd, &_bus, &cfg) != ND_OK) return false;

    _ready = true;
    return true;
}

/* =====================================================================
 * NiusTouch
 * ===================================================================== */

bool NiusTouch::begin(NiusSurface *screen)
{
    if (_capacitive) {
        nd_i2c_cfg i2c;
        i2c.sda = ND_PIN_NONE;
        i2c.scl = ND_PIN_NONE;
        i2c.hz = 400000UL;
        i2c.addr = ND_FT6X36_ADDR;
        i2c.bus_index = 0;
        if (nd_bus_i2c_setup(&_bus, &i2c, ND_PIN_NONE) != ND_OK) return false;
        if (nd_bus_begin(&_bus) != ND_OK) return false;
        if (nd_ft6x36_init(&_t, &_bus,
                           (_irq < 0) ? ND_PIN_NONE : (nd_pin)_irq,
                           (_rst < 0) ? ND_PIN_NONE : (nd_pin)_rst) != ND_OK)
            return false;
    } else {
        nd_spi_cfg spi;
        spi.sck = ND_PIN_NONE;
        spi.mosi = ND_PIN_NONE;
        spi.miso = ND_PIN_NONE;
        spi.cs = (_cs < 0) ? ND_PIN_NONE : (nd_pin)_cs;
        /*
         * 2 MHz, not the display's 40. The XPT2046 is specified to 2 MHz and
         * leaving the bus at panel speed is the commonest cause of touch
         * coordinates that jitter wildly -- which reads as a calibration
         * problem rather than a clock one.
         */
        spi.hz = 2000000UL;
        spi.mode = ND_SPI_MODE0;
        spi.bus_index = 0;
        if (nd_bus_spi_setup(&_bus, &spi, ND_PIN_NONE, ND_PIN_NONE,
                             ND_PIN_NONE) != ND_OK)
            return false;
        if (nd_bus_begin(&_bus) != ND_OK) return false;
        if (nd_xpt2046_init(&_t, &_bus,
                            (_irq < 0) ? ND_PIN_NONE : (nd_pin)_irq) != ND_OK)
            return false;
    }

    /* Adopt the display's geometry and rotation, so a caller that rotates the
       screen does not also have to rotate its hit-testing. */
    if (screen)
        nd_touch_set_display(&_t, screen->width(), screen->height(),
                             screen->getRotation());

    _ready = true;
    return true;
}
