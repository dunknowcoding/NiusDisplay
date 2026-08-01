/*
 * NiusDisplay - FocalTech FT6x36 capacitive touch.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Register map from the FocalTech FT6x06/FT6x36 datasheet v0.1.
 */

#include "nd_ft6x36.h"

#define FT_REG_MODE      0x00
#define FT_REG_NUMTOUCH  0x02
#define FT_REG_P1_XH     0x03    /* then XL, YH, YL, weight, area */
#define FT_REG_P2_XH     0x09
#define FT_REG_THRESH    0x80
#define FT_REG_CHIPID    0xA3
#define FT_REG_GMODE     0xA4    /* 0 = polling, 1 = interrupt on trigger */
#define FT_REG_FIRMID    0xA6

static nd_result ft_read_regs(nd_touch *t, nd_u8 reg, nd_u8 *buf, nd_u8 n) ND_REENTRANT
{
    /*
     * A register read is a write of the address followed by a read. The HAL's
     * i2c_write sends a prefix plus payload, so the address goes as the prefix
     * with no payload, then the data is clocked back.
     */
    nd_result r = nd_hal_i2c_write(&t->bus->cfg.i2c, reg, 0, 0);
    if (r != ND_OK) return r;
    return nd_hal_i2c_read(&t->bus->cfg.i2c, buf, n);
}

static nd_result ft_write_reg(nd_touch *t, nd_u8 reg, nd_u8 value) ND_REENTRANT
{
    return nd_hal_i2c_write(&t->bus->cfg.i2c, reg, &value, 1);
}

nd_u8 nd_ft6x36_chip_id(nd_touch *t)
{
    nd_u8 id = 0;
    if (!t) return 0;
    if (ft_read_regs(t, FT_REG_CHIPID, &id, 1) != ND_OK) return 0;
    return id;
}

static nd_result ft_init(nd_touch *t) ND_REENTRANT
{
    nd_result r;

    if (t->rst != ND_PIN_NONE) {
        nd_hal_gpio_config(t->rst, ND_PIN_OUTPUT);
        nd_hal_gpio_write(t->rst, ND_LOW);
        nd_hal_delay_ms(10);
        nd_hal_gpio_write(t->rst, ND_HIGH);
        /* The controller runs its own firmware and is not addressable for
           some time after release; 300 ms is the datasheet's figure and
           talking to it sooner simply NAKs. */
        nd_hal_delay_ms(300);
    }

    /*
     * Threshold. The power-on default is high enough that a light touch is
     * ignored on some panels, which reads as an unresponsive screen rather
     * than a tuning value.
     */
    r = ft_write_reg(t, FT_REG_THRESH, 40);
    if (r != ND_OK) return r;

    /* Interrupt on trigger rather than a continuous level, so the pin can be
       used as an edge and does not need debouncing. */
    return ft_write_reg(t, FT_REG_GMODE, 0x01);
}

static nd_result ft_read(nd_touch *t, nd_touch_state *out) ND_REENTRANT
{
    nd_u8 buf[13];
    nd_u8 n, i;
    nd_result r;

    out->count = 0;

    /* Registers 0x02..0x0E in one transaction: the touch count followed by
       both point records. Reading them separately risks the count and the
       coordinates coming from different frames. */
    r = ft_read_regs(t, FT_REG_NUMTOUCH, buf, sizeof buf);
    if (r != ND_OK) return r;

    n = (nd_u8)(ND_OCTET_GET(buf, 0) & 0x0Fu);
    /*
     * The count register occasionally reads 0x0F or other nonsense between
     * frames. Clamping rather than trusting it keeps a glitch from indexing
     * past the buffer.
     */
    if (n > 2) n = 0;

    for (i = 0; i < n; i++) {
        nd_u8 base = (nd_u8)(1 + i * 6);
        nd_u8 xh = ND_OCTET_GET(buf, base);
        nd_u8 xl = ND_OCTET_GET(buf, base + 1);
        nd_u8 yh = ND_OCTET_GET(buf, base + 2);
        nd_u8 yl = ND_OCTET_GET(buf, base + 3);

        /*
         * Only the low four bits of the high octet are coordinate; the top two
         * are an event flag (press, lift, contact). Masking matters: a lift
         * event sets bit 6, so an unmasked read jumps the X coordinate by
         * 1024 at the moment a finger is released.
         */
        out->p[i].x = (nd_coord)(((nd_u16)(xh & 0x0Fu) << 8) | xl);
        out->p[i].y = (nd_coord)(((nd_u16)(yh & 0x0Fu) << 8) | yl);
        /* The ID is in the high nibble of the Y high octet and is stable while
           a finger stays down, which is what makes drag tracking possible. */
        out->p[i].id = (nd_u8)(yh >> 4);
        out->p[i].pressure = 0;     /* capacitive parts do not measure it */
    }

    out->count = n;
    return ND_OK;
}

static nd_result ft_sleep(nd_touch *t, nd_u8 on) ND_REENTRANT
{
    /* Mode 0x03 is hibernate; it wakes on the next reset or touch. */
    return ft_write_reg(t, FT_REG_MODE, (nd_u8)(on ? 0x03 : 0x00));
}

static const nd_touch_vt FT_VT = { ft_init, ft_read, ft_sleep };

nd_result nd_ft6x36_init(nd_touch *t, nd_bus *bus, nd_pin irq, nd_pin rst)
{
    if (!t || !bus) return ND_ERR_PARAM;

    t->vt = &FT_VT;
    t->bus = bus;
    t->irq = irq;
    t->rst = rst;
    t->resistive = ND_FALSE;    /* reports pixels; no calibration needed */
    t->rotation = ND_ROT_0;
    t->width = 240;
    t->height = 320;
    t->state = 0;

    t->calib.swap_xy = ND_FALSE;
    t->calib.invert_x = ND_FALSE;
    t->calib.invert_y = ND_FALSE;
    t->calib.valid = ND_TRUE;   /* nothing to calibrate */

    if (irq != ND_PIN_NONE) nd_hal_gpio_config(irq, ND_PIN_INPUT_PULLUP);

    return ft_init(t);
}
