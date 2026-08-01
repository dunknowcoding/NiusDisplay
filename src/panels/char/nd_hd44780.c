/*
 * NiusDisplay - Hitachi HD44780 character LCD.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Timings and command encoding from the Hitachi HD44780U datasheet (ADE-207-272).
 */

#include "nd_hd44780.h"

/* --- commands --------------------------------------------------------- */
#define LCD_CLEAR       0x01
#define LCD_HOME        0x02
#define LCD_ENTRYMODE   0x04
#define LCD_DISPLAYCTRL 0x08
#define LCD_SHIFT       0x10
#define LCD_FUNCTIONSET 0x20
#define LCD_SETCGRAM    0x40
#define LCD_SETDDRAM    0x80

#define ENTRY_LEFT      0x02    /* increment address after each write */
#define DISPLAY_ON      0x04
#define CURSOR_ON       0x02
#define BLINK_ON        0x01
#define FUNC_4BIT       0x00
#define FUNC_2LINE      0x08
#define FUNC_5x8        0x00

/* --- PCF8574 backpack bit map ----------------------------------------- */
#define BP_RS   0x01
#define BP_RW   0x02
#define BP_EN   0x04
#define BP_BL   0x08    /* backlight */

/*
 * Row start addresses. DDRAM is NOT linear: on a 4-row display row 2 continues
 * from row 0 and row 3 from row 1, which is why a naive col + row*cols lands
 * in the wrong place on rows 2 and 3.
 *
 * The 16-column offsets differ from the 20-column ones, so the table is
 * indexed by width as well.
 */
static nd_u8 row_addr(nd_u8 row, nd_u8 cols)
{
    switch (row) {
    case 0:  return 0x00;
    case 1:  return 0x40;
    case 2:  return (nd_u8)(0x00 + cols);
    default: return (nd_u8)(0x40 + cols);
    }
}

/* =====================================================================
 * Transport
 * ===================================================================== */

/*
 * The backpack has no registers: a write is one octet that lands directly on
 * the eight port pins. So the whole 4-bit protocol -- nibble, strobe E,
 * nibble, strobe E -- is composed here as a sequence of port states.
 */
static nd_result bp_write(nd_hd44780 *lcd, nd_u8 value)
{
    /* Sent as the prefix with no payload: one octet, one transaction. */
    return nd_hal_i2c_write(&lcd->bus->cfg.i2c, value, 0, 0);
}

static nd_result bp_nibble(nd_hd44780 *lcd, nd_u8 nib, nd_u8 rs)
{
    nd_u8 base = (nd_u8)((nib << 4) | (rs ? BP_RS : 0) |
                         (lcd->backlight_on ? BP_BL : 0));
    nd_result r;

    /* Data is latched on the FALLING edge of E, so the order is
       setup -> E high -> E low. Pulsing the other way round latches
       whatever was on the port beforehand. */
    r = bp_write(lcd, base);                     if (r != ND_OK) return r;
    r = bp_write(lcd, (nd_u8)(base | BP_EN));    if (r != ND_OK) return r;
    nd_hal_delay_us(1);
    r = bp_write(lcd, base);                     if (r != ND_OK) return r;
    nd_hal_delay_us(50);                         /* command settle */
    return ND_OK;
}

static nd_result par_nibble(nd_hd44780 *lcd, nd_u8 nib, nd_u8 rs)
{
    nd_hal_gpio_write(lcd->cfg.rs, rs ? ND_HIGH : ND_LOW);
    nd_hal_gpio_write(lcd->cfg.d4, (nib & 1u) ? ND_HIGH : ND_LOW);
    nd_hal_gpio_write(lcd->cfg.d5, (nib & 2u) ? ND_HIGH : ND_LOW);
    nd_hal_gpio_write(lcd->cfg.d6, (nib & 4u) ? ND_HIGH : ND_LOW);
    nd_hal_gpio_write(lcd->cfg.d7, (nib & 8u) ? ND_HIGH : ND_LOW);

    nd_hal_gpio_write(lcd->cfg.en, ND_HIGH);
    nd_hal_delay_us(1);
    nd_hal_gpio_write(lcd->cfg.en, ND_LOW);
    nd_hal_delay_us(50);
    return ND_OK;
}

static nd_result send_nibble(nd_hd44780 *lcd, nd_u8 nib, nd_u8 rs)
{
    return (lcd->cfg.wiring == ND_HD44780_I2C_PCF8574)
         ? bp_nibble(lcd, nib, rs)
         : par_nibble(lcd, nib, rs);
}

/* One octet as two nibbles, high first. */
static nd_result send_byte(nd_hd44780 *lcd, nd_u8 v, nd_u8 rs)
{
    nd_result r = send_nibble(lcd, (nd_u8)(v >> 4), rs);
    if (r != ND_OK) return r;
    return send_nibble(lcd, (nd_u8)(v & 0x0Fu), rs);
}

static nd_result cmd(nd_hd44780 *lcd, nd_u8 c) { return send_byte(lcd, c, 0); }

/* =====================================================================
 * Init
 * ===================================================================== */

nd_result nd_hd44780_init(nd_hd44780 *lcd, nd_bus *bus, const nd_hd44780_cfg *cfg)
{
    nd_result r;

    if (!lcd || !bus || !cfg) return ND_ERR_PARAM;
    if (cfg->cols == 0 || cfg->rows == 0) return ND_ERR_PARAM;

    lcd->bus = bus;
    lcd->cfg = *cfg;
    lcd->col = 0;
    lcd->row = 0;
    lcd->backlight_on = ND_TRUE;

    if (cfg->wiring == ND_HD44780_PARALLEL_4BIT) {
        nd_hal_gpio_config(cfg->rs, ND_PIN_OUTPUT);
        nd_hal_gpio_config(cfg->en, ND_PIN_OUTPUT);
        nd_hal_gpio_config(cfg->d4, ND_PIN_OUTPUT);
        nd_hal_gpio_config(cfg->d5, ND_PIN_OUTPUT);
        nd_hal_gpio_config(cfg->d6, ND_PIN_OUTPUT);
        nd_hal_gpio_config(cfg->d7, ND_PIN_OUTPUT);
        if (cfg->backlight != ND_PIN_NONE) {
            nd_hal_gpio_config(cfg->backlight, ND_PIN_OUTPUT);
            nd_hal_gpio_write(cfg->backlight, ND_HIGH);
        }
        nd_hal_gpio_write(cfg->en, ND_LOW);
    }

    /*
     * The controller needs 40 ms after power reaches 2.7 V before it will
     * accept anything. Skipping this is a classic cause of a display that
     * works when the sketch is restarted but shows a row of blocks on a cold
     * power-up.
     */
    nd_hal_delay_ms(50);

    /*
     * The 8-bit-to-4-bit handshake. Function set 0x03 is sent three times as a
     * single nibble, which the controller understands whether it is currently
     * in 8-bit or 4-bit mode, and only then is 0x02 used to select 4-bit. The
     * repetitions and their waits are specified, not superstition: the part
     * has no reset line and this is the only way to reach a known state.
     */
    r = send_nibble(lcd, 0x03, 0); if (r != ND_OK) return r;
    nd_hal_delay_ms(5);
    r = send_nibble(lcd, 0x03, 0); if (r != ND_OK) return r;
    nd_hal_delay_us(150);
    r = send_nibble(lcd, 0x03, 0); if (r != ND_OK) return r;
    nd_hal_delay_us(150);
    r = send_nibble(lcd, 0x02, 0); if (r != ND_OK) return r;   /* 4-bit mode */
    nd_hal_delay_us(150);

    r = cmd(lcd, (nd_u8)(LCD_FUNCTIONSET | FUNC_4BIT | FUNC_5x8 |
                         (cfg->rows > 1 ? FUNC_2LINE : 0)));
    if (r != ND_OK) return r;

    lcd->display_ctrl = DISPLAY_ON;     /* display on, no cursor, no blink */
    r = cmd(lcd, (nd_u8)(LCD_DISPLAYCTRL | lcd->display_ctrl));
    if (r != ND_OK) return r;

    r = nd_hd44780_clear(lcd);
    if (r != ND_OK) return r;

    return cmd(lcd, (nd_u8)(LCD_ENTRYMODE | ENTRY_LEFT));
}

/* =====================================================================
 * Operations
 * ===================================================================== */

nd_result nd_hd44780_clear(nd_hd44780 *lcd)
{
    nd_result r;
    if (!lcd) return ND_ERR_PARAM;
    r = cmd(lcd, LCD_CLEAR);
    /* Clear and home are the two slow commands: 1.52 ms, against 37 us for
       everything else. Returning early leaves the next write ignored. */
    nd_hal_delay_ms(2);
    lcd->col = 0;
    lcd->row = 0;
    return r;
}

nd_result nd_hd44780_home(nd_hd44780 *lcd)
{
    nd_result r;
    if (!lcd) return ND_ERR_PARAM;
    r = cmd(lcd, LCD_HOME);
    nd_hal_delay_ms(2);
    lcd->col = 0;
    lcd->row = 0;
    return r;
}

nd_result nd_hd44780_set_cursor(nd_hd44780 *lcd, nd_u8 col, nd_u8 row)
{
    if (!lcd) return ND_ERR_PARAM;
    if (row >= lcd->cfg.rows) row = (nd_u8)(lcd->cfg.rows - 1);
    if (col >= lcd->cfg.cols) col = (nd_u8)(lcd->cfg.cols - 1);
    lcd->col = col;
    lcd->row = row;
    return cmd(lcd, (nd_u8)(LCD_SETDDRAM | (row_addr(row, lcd->cfg.cols) + col)));
}

nd_result nd_hd44780_write_char(nd_hd44780 *lcd, nd_u8 ch)
{
    nd_result r;
    if (!lcd) return ND_ERR_PARAM;

    if (ch == '\n') {
        if (lcd->row + 1 < lcd->cfg.rows)
            return nd_hd44780_set_cursor(lcd, 0, (nd_u8)(lcd->row + 1));
        return ND_OK;
    }
    if (ch == '\r') return nd_hd44780_set_cursor(lcd, 0, lcd->row);

    /*
     * Stop at the right edge rather than letting the controller run on. Its
     * address counter would carry into the NEXT ROW'S DDRAM, which on a 4-row
     * display is not the visually adjacent row -- text would reappear two rows
     * away, which looks like memory corruption rather than an overflow.
     */
    if (lcd->col >= lcd->cfg.cols) return ND_OK;

    r = send_byte(lcd, ch, 1);
    if (r != ND_OK) return r;
    lcd->col++;
    return ND_OK;
}

nd_result nd_hd44780_print(nd_hd44780 *lcd, const char *s)
{
    if (!lcd || !s) return ND_ERR_PARAM;
    while (*s) {
        nd_result r = nd_hd44780_write_char(lcd, (nd_u8)*s++);
        if (r != ND_OK) return r;
    }
    return ND_OK;
}

static nd_result set_ctrl_bit(nd_hd44780 *lcd, nd_u8 bit, nd_u8 on)
{
    if (!lcd) return ND_ERR_PARAM;
    if (on) lcd->display_ctrl |= bit;
    else    lcd->display_ctrl = (nd_u8)(lcd->display_ctrl & ~bit);
    return cmd(lcd, (nd_u8)(LCD_DISPLAYCTRL | lcd->display_ctrl));
}

nd_result nd_hd44780_display(nd_hd44780 *lcd, nd_u8 on) { return set_ctrl_bit(lcd, DISPLAY_ON, on); }
nd_result nd_hd44780_cursor(nd_hd44780 *lcd, nd_u8 on)  { return set_ctrl_bit(lcd, CURSOR_ON, on); }
nd_result nd_hd44780_blink(nd_hd44780 *lcd, nd_u8 on)   { return set_ctrl_bit(lcd, BLINK_ON, on); }

nd_result nd_hd44780_backlight(nd_hd44780 *lcd, nd_u8 on)
{
    if (!lcd) return ND_ERR_PARAM;
    lcd->backlight_on = on ? ND_TRUE : ND_FALSE;

    if (lcd->cfg.wiring == ND_HD44780_PARALLEL_4BIT) {
        if (lcd->cfg.backlight != ND_PIN_NONE)
            nd_hal_gpio_write(lcd->cfg.backlight, on ? ND_HIGH : ND_LOW);
        return ND_OK;
    }
    /* On the backpack the backlight is a port bit, so it takes effect on the
       next write; poke the port so it changes immediately. */
    return bp_write(lcd, (nd_u8)(on ? BP_BL : 0));
}

nd_result nd_hd44780_create_char(nd_hd44780 *lcd, nd_u8 slot, ND_ROM nd_u8 *rows)
{
    nd_u8 i;
    nd_result r;

    if (!lcd || !rows) return ND_ERR_PARAM;
    /* Only eight slots exist, and wrapping silently would overwrite another
       glyph the sketch is still using. */
    if (slot > 7) return ND_ERR_PARAM;

    r = cmd(lcd, (nd_u8)(LCD_SETCGRAM | (nd_u8)(slot << 3)));
    if (r != ND_OK) return r;

    for (i = 0; i < 8; i++) {
        /* Five bits per row, bit 4 leftmost. */
        r = send_byte(lcd, (nd_u8)(ND_ROM_U8(&rows[i]) & 0x1Fu), 1);
        if (r != ND_OK) return r;
    }

    /*
     * Writing CGRAM leaves the address counter in CGRAM, so the next printed
     * character would go into glyph memory rather than to the screen. This is
     * the reason custom characters are so often followed by visible garbage;
     * restoring the cursor here removes the trap entirely.
     */
    return nd_hd44780_set_cursor(lcd, lcd->col, lcd->row);
}
