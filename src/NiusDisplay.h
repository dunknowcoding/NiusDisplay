/*
 * NiusDisplay - Arduino API.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * A thin C++ facade over the portable C core. Thin on purpose: the same
 * drivers run on 8051, PIC, MSP430, C2000 and bare-metal ARM through their own
 * bindings, so nothing of substance may live here.
 *
 * Two tiers, so a beginner is not made to configure a bus and an expert is not
 * boxed in:
 *
 *   BASIC -- name the module, give it pins:
 *
 *       #include <NiusDisplay.h>
 *       NiusTFT tft(ND_MOD_ST7789_240X240_1IN3, 5, 2, 4);   // cs, dc, rst
 *
 *       void setup() {
 *         tft.begin();
 *         tft.fillScreen(NIUS_BLACK);
 *         tft.setCursor(10, 10);
 *         tft.println("Hello");
 *       }
 *
 *   ADVANCED -- build the bus and panel yourself and pass them in. Every
 *   field the module database would have filled is yours to set.
 *
 * NiusTFT inherits Print, so print(), println() and everything Arduino users
 * already know about Serial works on the display: floats, integers with a
 * base, and any Printable.
 */

#ifndef NIUSDISPLAY_H
#define NIUSDISPLAY_H

#if defined(ARDUINO)
#include <Arduino.h>
#endif

extern "C" {
#include "core/nd_gfx.h"
#include "core/nd_text.h"
#include "modules/nd_modules.h"
#include "panels/color/nd_st7789.h"
#include "panels/color/nd_st7735.h"
#include "panels/color/nd_ili9341.h"
#include "panels/color/nd_gc9a01.h"
#include "panels/mono/nd_ssd1306.h"
}

/* Colour names, in the ND_RGB space the core uses. */
#define NIUS_BLACK   ND_BLACK
#define NIUS_WHITE   ND_WHITE
#define NIUS_RED     ND_RED
#define NIUS_GREEN   ND_GREEN
#define NIUS_BLUE    ND_BLUE
#define NIUS_YELLOW  ND_YELLOW
#define NIUS_CYAN    ND_CYAN
#define NIUS_MAGENTA ND_MAGENTA
#define NIUS_RGB(r, g, b) ND_RGB(r, g, b)

#if defined(ARDUINO)

/*
 * Common surface. Every device class -- TFT, OLED, e-paper, LED matrix,
 * character LCD, 7-segment -- derives from this and gains the same drawing
 * API. That is what makes the API universal rather than merely uniform in
 * naming: code written against NiusSurface runs on any of them.
 */
class NiusSurface : public Print {
public:
    NiusSurface() : _ready(false) { }
    virtual ~NiusSurface() { }

    /* --- geometry --- */
    nd_coord width()  const { return _gfx.width; }
    nd_coord height() const { return _gfx.height; }
    bool     ready()  const { return _ready; }

    void setRotation(uint8_t r) { nd_gfx_set_rotation(&_gfx, r); }
    uint8_t getRotation() const { return _panel.rotation; }

    /* --- drawing --- */
    void drawPixel(nd_coord x, nd_coord y, nd_color c) { nd_gfx_pixel(&_gfx, x, y, c); }
    void fillScreen(nd_color c)                        { nd_gfx_fill_screen(&_gfx, c); }
    void clear()                                       { nd_gfx_fill_screen(&_gfx, NIUS_BLACK); }

    void drawLine(nd_coord x0, nd_coord y0, nd_coord x1, nd_coord y1, nd_color c)
        { nd_gfx_line(&_gfx, x0, y0, x1, y1, c); }
    void drawFastHLine(nd_coord x, nd_coord y, nd_coord w, nd_color c)
        { nd_gfx_hline(&_gfx, x, y, w, c); }
    void drawFastVLine(nd_coord x, nd_coord y, nd_coord h, nd_color c)
        { nd_gfx_vline(&_gfx, x, y, h, c); }

    void drawRect(nd_coord x, nd_coord y, nd_coord w, nd_coord h, nd_color c)
        { nd_gfx_rect(&_gfx, x, y, w, h, c); }
    void fillRect(nd_coord x, nd_coord y, nd_coord w, nd_coord h, nd_color c)
        { nd_gfx_fill_rect(&_gfx, x, y, w, h, c); }

    void drawCircle(nd_coord cx, nd_coord cy, nd_coord r, nd_color c)
        { nd_gfx_circle(&_gfx, cx, cy, r, c); }
    void fillCircle(nd_coord cx, nd_coord cy, nd_coord r, nd_color c)
        { nd_gfx_fill_circle(&_gfx, cx, cy, r, c); }

    void drawRoundRect(nd_coord x, nd_coord y, nd_coord w, nd_coord h, nd_coord r, nd_color c)
        { nd_gfx_round_rect(&_gfx, x, y, w, h, r, c); }
    void fillRoundRect(nd_coord x, nd_coord y, nd_coord w, nd_coord h, nd_coord r, nd_color c)
        { nd_gfx_fill_round_rect(&_gfx, x, y, w, h, r, c); }

    void drawTriangle(nd_coord x0, nd_coord y0, nd_coord x1, nd_coord y1,
                      nd_coord x2, nd_coord y2, nd_color c)
        { nd_gfx_triangle(&_gfx, x0, y0, x1, y1, x2, y2, c); }
    void fillTriangle(nd_coord x0, nd_coord y0, nd_coord x1, nd_coord y1,
                      nd_coord x2, nd_coord y2, nd_color c)
        { nd_gfx_fill_triangle(&_gfx, x0, y0, x1, y1, x2, y2, c); }

    void drawBitmap(nd_coord x, nd_coord y, const uint8_t *bits,
                    nd_coord w, nd_coord h, nd_color fg)
        { nd_gfx_bitmap(&_gfx, x, y, (ND_ROM nd_u8 *)bits, w, h, fg, 0, ND_FALSE); }

    /* --- clipping --- */
    void setClip(nd_coord x, nd_coord y, nd_coord w, nd_coord h)
        { nd_gfx_set_clip(&_gfx, x, y, w, h); }
    void clearClip() { nd_gfx_clear_clip(&_gfx); }

    /* --- text --- */
    void setCursor(nd_coord x, nd_coord y)  { nd_text_set_cursor(&_txt, x, y); }
    nd_coord getCursorX() const             { return _txt.cursor_x; }
    nd_coord getCursorY() const             { return _txt.cursor_y; }
    void setTextColor(nd_color fg)          { nd_text_set_color(&_txt, fg, 0, ND_FALSE); }
    void setTextColor(nd_color fg, nd_color bg) { nd_text_set_color(&_txt, fg, bg, ND_TRUE); }
    void setTextSize(uint8_t s)             { nd_text_set_size(&_txt, s, s); }
    void setTextSize(uint8_t sx, uint8_t sy){ nd_text_set_size(&_txt, sx, sy); }
    void setTextWrap(bool on)               { _txt.wrap = on ? ND_TRUE : ND_FALSE; }
    void setFont(const nd_font *f)          { _txt.font = f ? f : &nd_font5x7; }

    nd_coord textWidth(const char *s) const { return nd_text_width(&_txt, s); }
    nd_coord textHeight() const             { return nd_text_height(&_txt); }

    /* Print integration: gives print/println of every type for free. */
    virtual size_t write(uint8_t ch) {
        nd_text_char(&_gfx, &_txt, ch);
        return 1;
    }

    /*
     * Push pending pixels. A no-op in DIRECT mode, where drawing already went
     * to the panel. Harmless to call either way, so examples can always call
     * it and stay correct if the render mode changes.
     *
     * Two spellings because Print already declares `virtual void flush()`, and
     * C++ will not let an override change the return type. flush() keeps the
     * Arduino meaning and signature so Print stays usable; display() is the
     * same operation for callers that want the status code.
     */
    virtual void flush() { nd_gfx_flush(&_gfx); }
    nd_result display()  { return nd_gfx_flush(&_gfx); }

    /* Escape hatches for code that wants the C API. */
    nd_gfx   *gfx()   { return &_gfx; }
    nd_panel *panel() { return &_panel; }
    nd_bus   *bus()   { return &_bus; }

protected:
    nd_bus        _bus;
    nd_panel      _panel;
    nd_gfx        _gfx;
    nd_text_state _txt;
    bool          _ready;
};

/*
 * Colour TFT.
 *
 * Defaults to DIRECT rendering, which needs no buffer and therefore works on
 * an UNO. Call useBuffer() before begin() to supply a framebuffer where the
 * RAM exists; that is the only way to get dirty-rectangle flushing.
 */
class NiusTFT : public NiusSurface {
public:
    NiusTFT(nd_module_id module, int8_t cs, int8_t dc, int8_t rst = -1,
            int8_t bl = -1, uint32_t hz = 40000000UL)
        : _module(module), _cs(cs), _dc(dc), _rst(rst), _bl(bl), _hz(hz),
          _buf(0), _bufOctets(0) { }

    /* Supply a framebuffer. Size it with bufferSize(). */
    void useBuffer(uint8_t *buf, uint32_t octets) {
        _buf = buf;
        _bufOctets = octets;
    }

    /* Octets a full framebuffer needs for this module. */
    uint32_t bufferSize() const;

    /*
     * Bring the panel up. Returns false when the module id is unknown or the
     * bus refuses to start, so a sketch can report a real failure instead of
     * drawing into the void.
     */
    bool begin();

    void setBrightness(uint8_t duty) { nd_bus_backlight(&_bus, duty); }
    void sleep(bool on) {
        if (_panel.vt && _panel.vt->set_sleep) _panel.vt->set_sleep(&_panel, on ? 1 : 0);
    }
    void invert(bool on) {
        if (_panel.vt && _panel.vt->set_invert) _panel.vt->set_invert(&_panel, on ? 1 : 0);
    }

    nd_module_id module() const { return _module; }
#if ND_MODULE_NAMES
    const char *moduleName() const { return nd_module_name(_module); }
#endif

private:
    nd_module_id _module;
    int8_t   _cs, _dc, _rst, _bl;
    uint32_t _hz;
    uint8_t *_buf;
    uint32_t _bufOctets;
};

/*
 * Monochrome OLED - SSD1306 and SH1106.
 *
 * Unlike a colour TFT these controllers have no random access: memory is
 * organised as pages of 8 vertically stacked pixels, so a buffer is not
 * optional. NiusOLED carries its own, sized for the largest panel it supports
 * (128x64 at 1bpp = 1024 octets).
 *
 * That is half an UNO's RAM. Targets that cannot spare it should use the
 * portable C API in ND_RENDER_PAGE mode instead, where one 8-row band is 128
 * octets -- see docs/API.md.
 *
 * Most of these modules are I2C at address 0x3C; a few are 0x3D, and the SPI
 * variants exist too, so both constructors are provided.
 */
class NiusOLED : public NiusSurface {
public:
    /* I2C - the common case. */
    NiusOLED(nd_module_id module, uint8_t addr = 0x3C, int8_t rst = -1,
             uint32_t hz = 400000UL)
        : _module(module), _i2c(true), _addr(addr), _cs(-1), _dc(-1),
          _rst(rst), _hz(hz) { }

    /* SPI. */
    NiusOLED(nd_module_id module, int8_t cs, int8_t dc, int8_t rst,
             uint32_t hz = 8000000UL)
        : _module(module), _i2c(false), _addr(0), _cs(cs), _dc(dc),
          _rst(rst), _hz(hz) { }

    bool begin();

    /* Panel contrast, 0..255. Named to match the universal surface API. */
    void setBrightness(uint8_t v) { nd_ssd1306_set_contrast(&_panel, v); }
    void invert(bool on) {
        if (_panel.vt && _panel.vt->set_invert) _panel.vt->set_invert(&_panel, on ? 1 : 0);
    }
    void sleep(bool on) {
        if (_panel.vt && _panel.vt->set_sleep) _panel.vt->set_sleep(&_panel, on ? 1 : 0);
    }

    nd_module_id module() const { return _module; }
#if ND_MODULE_NAMES
    const char *moduleName() const { return nd_module_name(_module); }
#endif

private:
    nd_module_id _module;
    bool     _i2c;
    uint8_t  _addr;
    int8_t   _cs, _dc, _rst;
    uint32_t _hz;

    /* 128x64 at 1bpp. Sized for the largest supported panel so a 128x32
       module simply uses the first half. */
    uint8_t  _buf[1024];
};

#endif /* ARDUINO */

#endif /* NIUSDISPLAY_H */
