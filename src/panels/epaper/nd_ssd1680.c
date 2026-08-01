/*
 * NiusDisplay - Solomon Systech SSD1680 e-paper controller.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Register map from the Solomon Systech SSD1680 datasheet v0.13.
 */

#include "nd_ssd1680.h"
#include "../../core/nd_color.h"

#define EPD_SW_RESET        0x12
#define EPD_DRIVER_OUTPUT   0x01
#define EPD_DATA_ENTRY      0x11
#define EPD_RAM_X_RANGE     0x44
#define EPD_RAM_Y_RANGE     0x45
#define EPD_RAM_X_COUNTER   0x4E
#define EPD_RAM_Y_COUNTER   0x4F
#define EPD_BORDER          0x3C
#define EPD_TEMP_SENSOR     0x18
#define EPD_DISPLAY_UPDATE1 0x21
#define EPD_DISPLAY_UPDATE2 0x22
#define EPD_MASTER_ACTIVATE 0x20
#define EPD_WRITE_RAM_BW    0x24
#define EPD_WRITE_RAM_RED   0x26
#define EPD_DEEP_SLEEP      0x10

/*
 * Update sequences for DISPLAY_UPDATE2. These select which parts of the
 * power-on / waveform / power-off cycle run, and the difference between them
 * is the whole difference between a two-second flashing refresh and a
 * 0.3-second silent one.
 */
#define EPD_SEQ_FULL        0xF7
#define EPD_SEQ_PARTIAL     0xFF

/* Per-instance state. */
static nd_pin g_busy = ND_PIN_NONE;
static nd_u8  g_mode = ND_EPD_FULL;
static nd_u32 g_last_ms;

/*
 * Wait for the controller to finish.
 *
 * BUSY is held HIGH while working, and any command sent during that window is
 * silently ignored -- there is no error, the write simply does nothing. The
 * timeout matters just as much: without one, an absent or miswired panel
 * hangs the sketch forever with no indication of why.
 */
static nd_result wait_busy(nd_u32 timeout_ms)
{
    nd_u32 start = nd_hal_millis();

    if (g_busy == ND_PIN_NONE) {
        /* No BUSY pin means guessing, and the only safe guess is the worst
           case. Callers are told to provide the pin for exactly this reason. */
        nd_hal_delay_ms(3000);
        return ND_OK;
    }

    while (nd_hal_gpio_read(g_busy) == ND_HIGH) {
        if ((nd_u32)(nd_hal_millis() - start) > timeout_ms) {
            g_last_ms = timeout_ms;
            return ND_ERR_TIMEOUT;
        }
        nd_hal_delay_ms(10);
    }

    g_last_ms = (nd_u32)(nd_hal_millis() - start);
    return ND_OK;
}

static nd_result cmd1(nd_panel *p, nd_u8 c, nd_u8 a) ND_REENTRANT
{
    nd_result r = nd_bus_cmd(p->bus, c);
    if (r != ND_OK) return r;
    return nd_bus_data_u8(p->bus, a);
}

/* =====================================================================
 * Panel operations
 * ===================================================================== */

static nd_result epd_set_window(nd_panel *p, nd_coord x, nd_coord y,
                                nd_coord w, nd_coord h) ND_REENTRANT
{
    nd_u8 buf[4];
    nd_result r;

    /*
     * X is addressed in GROUPS OF EIGHT because the RAM is 1bpp packed, so
     * the register takes x/8. Passing a pixel column here addresses eight
     * times too far and puts the image off the panel.
     */
    ND_OCTET_SET(buf, 0, (nd_u8)(x / 8));
    ND_OCTET_SET(buf, 1, (nd_u8)((x + w - 1) / 8));
    r = nd_bus_cmd(p->bus, EPD_RAM_X_RANGE);  if (r != ND_OK) return r;
    r = nd_bus_data(p->bus, buf, 2);          if (r != ND_OK) return r;

    /* Y is per-row and little-endian, unlike the big-endian coordinates every
       TFT controller in this library uses. */
    ND_OCTET_SET(buf, 0, (nd_u8)(y & 0xFF));
    ND_OCTET_SET(buf, 1, (nd_u8)(y >> 8));
    ND_OCTET_SET(buf, 2, (nd_u8)((y + h - 1) & 0xFF));
    ND_OCTET_SET(buf, 3, (nd_u8)((y + h - 1) >> 8));
    r = nd_bus_cmd(p->bus, EPD_RAM_Y_RANGE);  if (r != ND_OK) return r;
    r = nd_bus_data(p->bus, buf, 4);          if (r != ND_OK) return r;

    r = cmd1(p, EPD_RAM_X_COUNTER, (nd_u8)(x / 8));
    if (r != ND_OK) return r;

    ND_OCTET_SET(buf, 0, (nd_u8)(y & 0xFF));
    ND_OCTET_SET(buf, 1, (nd_u8)(y >> 8));
    r = nd_bus_cmd(p->bus, EPD_RAM_Y_COUNTER); if (r != ND_OK) return r;
    return nd_bus_data(p->bus, buf, 2);
}

static nd_result epd_write_pixels(nd_panel *p, const nd_u8 *d, nd_u32 n) ND_REENTRANT
{
    return nd_bus_data(p->bus, d, n);
}

static nd_result epd_fill_pixels(nd_panel *p, nd_color c, nd_u32 n) ND_REENTRANT
{
    /* On this panel a SET bit is WHITE and a clear bit is black -- inverted
       from every other 1bpp device here, and the reason a naive port shows a
       photographic negative. */
    nd_u8 v = (nd_u8)(nd_color_to_mono(c) ? 0xFF : 0x00);
    return nd_bus_fill(p->bus, &v, 1, n);
}

static nd_result epd_set_rotation(nd_panel *p, nd_u8 rotation) ND_REENTRANT
{
    /* Data-entry mode can mirror but not transpose, so quarter turns are not
       achievable in hardware and the reported size does not swap. */
    p->rotation = (nd_u8)(rotation & 3u);
    p->w = p->cfg.width;
    p->h = p->cfg.height;
    return cmd1(p, EPD_DATA_ENTRY,
                (nd_u8)(p->rotation == ND_ROT_180 ? 0x00 : 0x03));
}

static nd_result epd_set_invert(nd_panel *p, nd_u8 on) ND_REENTRANT
{
    /* Bit 3 of update control 1 inverts the black/white RAM. */
    return cmd1(p, EPD_DISPLAY_UPDATE1, (nd_u8)(on ? 0x08 : 0x00));
}

nd_result nd_ssd1680_sleep(nd_panel *panel)
{
    if (!panel || !panel->bus) return ND_ERR_PARAM;
    /*
     * 0x01 is deep sleep mode 1, which retains RAM. Waking needs a hardware
     * reset, so init must run again -- that is inherent to the part, not a
     * driver limitation.
     */
    return cmd1(panel, EPD_DEEP_SLEEP, 0x01);
}

static nd_result epd_set_sleep(nd_panel *p, nd_u8 on) ND_REENTRANT
{
    if (!on) return ND_ERR_UNSUPPORTED;   /* waking requires a reset */
    return nd_ssd1680_sleep(p);
}

/*
 * Push the framebuffer and run a refresh.
 *
 * This blocks for seconds on a full update. There is no way around it: the
 * waveform physically moves pigment, and returning early would leave the
 * panel mid-refresh and the next command ignored.
 */
static nd_result epd_flush(nd_panel *p, const nd_u8 *buf, nd_u32 octets) ND_REENTRANT
{
    nd_result r;

    if (!buf) return ND_ERR_PARAM;

    r = epd_set_window(p, 0, 0, p->cfg.width, p->cfg.height);
    if (r != ND_OK) return r;

    r = nd_bus_cmd(p->bus, EPD_WRITE_RAM_BW);
    if (r != ND_OK) return r;
    r = nd_bus_data(p->bus, buf, octets);
    if (r != ND_OK) return r;

    r = cmd1(p, EPD_DISPLAY_UPDATE2,
             (nd_u8)(g_mode == ND_EPD_PARTIAL ? EPD_SEQ_PARTIAL : EPD_SEQ_FULL));
    if (r != ND_OK) return r;

    r = nd_bus_cmd(p->bus, EPD_MASTER_ACTIVATE);
    if (r != ND_OK) return r;

    /* Generous timeouts: a cold panel is slower, and a spurious timeout that
       aborts a refresh leaves a half-drawn image on screen indefinitely. */
    return wait_busy(g_mode == ND_EPD_PARTIAL ? 5000u : 30000u);
}

static nd_result epd_init(nd_panel *p) ND_REENTRANT
{
    nd_u8 buf[3];
    nd_result r;

    nd_bus_reset_pulse(p->bus);
    r = wait_busy(10000u);
    if (r != ND_OK) return r;

    r = nd_bus_cmd(p->bus, EPD_SW_RESET);
    if (r != ND_OK) return r;
    /* A software reset takes about 10 ms and the controller ignores anything
       sent during it. */
    r = wait_busy(10000u);
    if (r != ND_OK) return r;

    /* Driver output: number of gate lines, as a 16-bit count minus one. */
    ND_OCTET_SET(buf, 0, (nd_u8)((p->cfg.height - 1) & 0xFF));
    ND_OCTET_SET(buf, 1, (nd_u8)((p->cfg.height - 1) >> 8));
    ND_OCTET_SET(buf, 2, 0x00);
    r = nd_bus_cmd(p->bus, EPD_DRIVER_OUTPUT); if (r != ND_OK) return r;
    r = nd_bus_data(p->bus, buf, 3);           if (r != ND_OK) return r;

    r = cmd1(p, EPD_DATA_ENTRY, 0x03);         if (r != ND_OK) return r;
    r = cmd1(p, EPD_BORDER, 0x05);             if (r != ND_OK) return r;

    /*
     * Use the internal temperature sensor. E-paper waveforms are strongly
     * temperature-dependent; on the external setting with nothing connected
     * the panel refreshes with the wrong waveform and ghosts badly, which is
     * usually blamed on the panel rather than the register.
     */
    r = cmd1(p, EPD_TEMP_SENSOR, 0x80);        if (r != ND_OK) return r;

    r = cmd1(p, EPD_DISPLAY_UPDATE1, 0x00);    if (r != ND_OK) return r;

    return epd_set_rotation(p, ND_ROT_0);
}

static const nd_panel_vt SSD1680_VT = {
    epd_init,
    epd_set_window,
    epd_write_pixels,
    epd_fill_pixels,
    epd_set_rotation,
    epd_set_invert,
    epd_set_sleep,
    epd_flush
};

nd_result nd_ssd1680_init(nd_panel *panel, nd_bus *bus, nd_pin busy,
                          const nd_panel_cfg *cfg)
{
    if (!panel || !bus || !cfg) return ND_ERR_PARAM;

    g_busy = busy;
    g_mode = ND_EPD_FULL;
    g_last_ms = 0;

    if (busy != ND_PIN_NONE) nd_hal_gpio_config(busy, ND_PIN_INPUT);

    panel->vt = &SSD1680_VT;
    panel->bus = bus;
    panel->cfg = *cfg;
    panel->init_seq = 0;
    panel->state = 0;
    nd_panel_apply_size(panel);

    return epd_init(panel);
}

void nd_ssd1680_set_refresh(nd_panel *panel, nd_u8 mode)
{
    ND_UNUSED(panel);
    g_mode = (nd_u8)(mode == ND_EPD_PARTIAL ? ND_EPD_PARTIAL : ND_EPD_FULL);
}

nd_u32 nd_ssd1680_last_refresh_ms(const nd_panel *panel)
{
    ND_UNUSED(panel);
    return g_last_ms;
}

/* =====================================================================
 * Module presets
 * ===================================================================== */

static void base(nd_panel_cfg *c)
{
    c->pixfmt = ND_FMT_MONO;
    c->order = ND_ORDER_RGB;
    c->madctl_base = 0;
    c->col_start = 0;
    c->row_start = 0;
    c->invert = ND_FALSE;
}

void nd_ssd1680_cfg_200x200(nd_panel_cfg *cfg)
{
    if (!cfg) return;
    base(cfg);
    cfg->width = 200; cfg->height = 200;
    cfg->mem_width = 200; cfg->mem_height = 200;
}

void nd_ssd1680_cfg_122x250(nd_panel_cfg *cfg)
{
    /*
     * 2.13". The width is 122, which is NOT a multiple of eight: RAM is
     * addressed in groups of eight, so each row occupies 16 octets and the
     * last six bits are off the glass. Rounding the width up to 128 instead
     * would shift every row.
     */
    if (!cfg) return;
    base(cfg);
    cfg->width = 122; cfg->height = 250;
    cfg->mem_width = 128; cfg->mem_height = 250;
}

void nd_ssd1680_cfg_128x296(nd_panel_cfg *cfg)
{
    if (!cfg) return;
    base(cfg);
    cfg->width = 128; cfg->height = 296;
    cfg->mem_width = 128; cfg->mem_height = 296;
}
