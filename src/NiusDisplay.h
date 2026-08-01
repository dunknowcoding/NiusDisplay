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
#include "panels/mono/nd_st7920.h"
#include "panels/led/nd_max7219.h"
#include "panels/led/nd_tm1637.h"
#include "panels/char/nd_hd44780.h"
#include "touch/nd_xpt2046.h"
#include "touch/nd_ft6x36.h"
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

    /*
     * Panel contrast, 0..255. An ST7920 has no contrast register at all --
     * its bias is a trimmer on the board -- so the call is ignored there
     * rather than sending an SSD1306 command to a controller that would read
     * it as something else entirely.
     */
    void setBrightness(uint8_t v) {
        if (nd_module_controller(_module) != ND_CTRL_ST7920)
            nd_ssd1306_set_contrast(&_panel, v);
    }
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

/*
 * LED matrix - MAX7219, one or more 8x8 modules chained.
 *
 * Pixel-addressable, so it derives from NiusSurface and takes exactly the same
 * drawing calls as a colour TFT: fillRect, drawLine, print, the font engine.
 * That is the universal API being cashed rather than asserted.
 *
 * WIRING VARIANT: FC-16 boards mount the matrix a quarter turn from the chip.
 * Driving one as generic shows text rotated and mirrored, and nothing on
 * either board says which you have -- so try the other if it looks wrong.
 */
class NiusMatrix : public NiusSurface {
public:
    NiusMatrix(uint8_t devices, int8_t cs,
               uint8_t wiring = ND_MAX7219_FC16, uint32_t hz = 10000000UL)
        : _devices(devices ? devices : 1), _cs(cs), _wiring(wiring), _hz(hz) { }

    bool begin();

    /* 0..15. Named to match every other device class. */
    void setBrightness(uint8_t v) { nd_max7219_intensity(&_panel, (nd_u8)(v >> 4)); }
    void setIntensity(uint8_t v)  { nd_max7219_intensity(&_panel, v); }

    void sleep(bool on) {
        if (_panel.vt && _panel.vt->set_sleep) _panel.vt->set_sleep(&_panel, on ? 1 : 0);
    }
    /* Lights every LED regardless of buffer contents - useful for checking
       wiring before blaming the driver. */
    void testAll(bool on) {
        if (_panel.vt && _panel.vt->set_invert) _panel.vt->set_invert(&_panel, on ? 1 : 0);
    }

private:
    uint8_t  _devices;
    int8_t   _cs;
    uint8_t  _wiring;
    uint32_t _hz;
    /* One octet per module per row, eight rows. Eight chained modules is
       64 octets, which fits anywhere. */
    uint8_t  _buf[8 * 8];
};

/*
 * Character LCD - HD44780, usually behind a PCF8574 I2C backpack.
 *
 * Deliberately NOT a NiusSurface. This device stores character CODES, not
 * pixels: there is no way to set an arbitrary dot, and the only route to a
 * custom shape is the eight CGRAM glyphs. Inheriting the pixel API would mean
 * drawRect() compiling and doing nothing, which is worse than it not
 * compiling at all.
 *
 * What IS shared is the genuinely universal part: Print, clear(),
 * setBrightness() and cursor positioning.
 */
class NiusCharLCD : public Print {
public:
    /* I2C backpack. 0x27 on most boards; 0x3F on those using a PCF8574A. */
    NiusCharLCD(uint8_t cols, uint8_t rows, uint8_t addr = 0x27)
        : _cols(cols), _rows(rows), _addr(addr), _i2c(true), _ready(false) { }

    /* Direct 4-bit parallel, with RW tied to ground. */
    NiusCharLCD(uint8_t cols, uint8_t rows,
                int8_t rs, int8_t en, int8_t d4, int8_t d5, int8_t d6, int8_t d7,
                int8_t backlight = -1)
        : _cols(cols), _rows(rows), _addr(0), _i2c(false), _ready(false),
          _rs(rs), _en(en), _d4(d4), _d5(d5), _d6(d6), _d7(d7), _bl(backlight) { }

    bool begin();
    bool ready() const { return _ready; }

    uint8_t cols() const { return _cols; }
    uint8_t rows() const { return _rows; }

    void clear()                        { nd_hd44780_clear(&_lcd); }
    void home()                         { nd_hd44780_home(&_lcd); }
    void setCursor(uint8_t c, uint8_t r){ nd_hd44780_set_cursor(&_lcd, c, r); }

    void display(bool on)               { nd_hd44780_display(&_lcd, on); }
    void cursor(bool on)                { nd_hd44780_cursor(&_lcd, on); }
    void blink(bool on)                 { nd_hd44780_blink(&_lcd, on); }
    void backlight(bool on)             { nd_hd44780_backlight(&_lcd, on); }
    void setBrightness(uint8_t v)       { nd_hd44780_backlight(&_lcd, v ? 1 : 0); }

    /* Slot 0..7, eight rows of five bits each with bit 4 leftmost. The cursor
       is restored afterwards, so printing straight after is safe. */
    void createChar(uint8_t slot, const uint8_t *rows) {
        nd_hd44780_create_char(&_lcd, slot, (ND_ROM nd_u8 *)rows);
    }

    virtual size_t write(uint8_t ch) { nd_hd44780_write_char(&_lcd, ch); return 1; }

private:
    uint8_t _cols, _rows, _addr;
    bool    _i2c, _ready;
    int8_t  _rs, _en, _d4, _d5, _d6, _d7, _bl;
    nd_bus     _bus;
    nd_hd44780 _lcd;
};

/*
 * Seven-segment display - TM1637.
 *
 * Like the character LCD this is NOT a drawing surface: seven segments per
 * digit cannot render arbitrary shapes, so there is no pixel API to inherit.
 * What it shares is the universal part -- clear() and setBrightness().
 *
 * It is also not I2C, despite the pin names and most sellers' descriptions.
 * There is no device address, data is LSB first, and it cannot share a
 * hardware I2C peripheral: it is bit-banged on two ordinary GPIOs.
 */
class NiusSegment {
public:
    NiusSegment(int8_t clk, int8_t dio, uint8_t digits = 4)
        : _clk(clk), _dio(dio), _digits(digits), _ready(false) { }

    bool begin() {
        if (_clk < 0 || _dio < 0) return false;
        _ready = (nd_tm1637_init(&_dev, (nd_pin)_clk, (nd_pin)_dio, _digits) == ND_OK);
        return _ready;
    }
    bool ready() const { return _ready; }

    void clear()                  { nd_tm1637_clear(&_dev); }
    /* Native scale is 0..7; the 0..255 form exists for API symmetry. */
    void setLevel(uint8_t v)      { nd_tm1637_brightness(&_dev, v); }
    void setBrightness(uint8_t v) { nd_tm1637_brightness(&_dev, (nd_u8)(v >> 5)); }
    void display(bool on)         { nd_tm1637_display_on(&_dev, on ? 1 : 0); }

    /* Out-of-range values are REJECTED, not truncated: showing the low digits
       of a number turns a range error into a plausible wrong reading. */
    bool showInt(int32_t v, bool colon = false, bool leadingZeros = false) {
        return nd_tm1637_show_int(&_dev, v, colon ? 1 : 0,
                                  leadingZeros ? 1 : 0) == ND_OK;
    }
    bool showTime(uint8_t hh, uint8_t mm, bool colon = true) {
        return nd_tm1637_show_time(&_dev, hh, mm, colon ? 1 : 0) == ND_OK;
    }
    bool showRaw(const uint8_t *segs, uint8_t count) {
        return nd_tm1637_write_raw(&_dev, (const nd_u8 *)segs, count) == ND_OK;
    }

    static uint8_t digitSegments(uint8_t v) { return nd_tm1637_digit_segments(v); }

private:
    int8_t   _clk, _dio;
    uint8_t  _digits;
    bool     _ready;
    nd_tm1637 _dev;
};

/*
 * Touch input.
 *
 * Reports PIXELS and applies the display's rotation, whichever controller is
 * underneath, so hit-testing code never has to know which kind of panel it is
 * sitting on.
 *
 * The two families really do differ, and the API does not hide it where it
 * matters: a resistive panel returns false from read() until calibrate() has
 * run, rather than reporting raw ADC counts dressed up as coordinates.
 */
class NiusTouch {
public:
    /* Capacitive, I2C. Needs no calibration. */
    NiusTouch(int8_t irq = -1, int8_t rst = -1)
        : _capacitive(true), _cs(-1), _irq(irq), _rst(rst), _ready(false) { }

    /* Resistive XPT2046, SPI. `cs` is its OWN chip select, separate from the
       display's -- they share the bus but not the select. */
    NiusTouch(int8_t cs, int8_t irq, bool resistive)
        : _capacitive(!resistive), _cs(cs), _irq(irq), _rst(-1), _ready(false) { }

    bool begin(NiusSurface *screen = 0);
    bool ready() const { return _ready; }

    /* Keep touch in step with the display. Call after setRotation(). */
    void setRotation(uint8_t r) {
        nd_touch_set_display(&_t, _t.width, _t.height, r);
    }
    void setSize(nd_coord w, nd_coord h) {
        nd_touch_set_display(&_t, w, h, _t.rotation);
    }

    /* True while a finger is down. Free when an IRQ pin was given; a bus
       transaction otherwise. */
    bool pending() { return nd_touch_pending(&_t) == ND_TRUE; }

    /* First touch point in display pixels. False when nothing is touched, or
       when a resistive panel has not been calibrated. */
    bool read(nd_coord *x, nd_coord *y) {
        return nd_touch_get(&_t, x, y) == ND_TRUE;
    }

    uint8_t readAll(nd_touch_state *out) {
        if (nd_touch_read(&_t, out) != ND_OK) return 0;
        return out->count;
    }

    /* --- resistive only --- */

    bool needsCalibration() const { return _t.resistive && !_t.calib.valid; }

    /* Raw ADC values, for driving your own calibration UI. */
    bool readRaw(uint16_t *rx, uint16_t *ry) {
        if (!_t.resistive) return false;
        return nd_xpt2046_read_raw(&_t, (nd_u16 *)rx, (nd_u16 *)ry) == ND_TRUE;
    }

    /* Two known screen positions and the raw values read while touching them.
       Returns false if the two are too close together to extrapolate from. */
    bool calibrate(nd_coord sx1, nd_coord sy1, uint16_t rx1, uint16_t ry1,
                   nd_coord sx2, nd_coord sy2, uint16_t rx2, uint16_t ry2) {
        return nd_touch_calibrate_2pt(&_t, sx1, sy1, rx1, ry1,
                                      sx2, sy2, rx2, ry2) == ND_OK;
    }

    /* The touch film is often mounted rotated relative to the glass, so the
       digitiser's X is the display's Y. A property of the assembled module. */
    void setSwapXY(bool on) { _t.calib.swap_xy = on ? ND_TRUE : ND_FALSE; }

    nd_touch *raw() { return &_t; }

private:
    bool     _capacitive;
    int8_t   _cs, _irq, _rst;
    bool     _ready;
    nd_bus   _bus;
    nd_touch _t;
};

#endif /* ARDUINO */

#endif /* NIUSDISPLAY_H */
