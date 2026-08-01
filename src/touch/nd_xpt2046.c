/*
 * NiusDisplay - XPT2046 resistive touch controller.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Command encoding from the XPT2046 datasheet (Shenzhen XPTEK), which is
 * register-compatible with the TI ADS7843/TSC2046.
 */

#include "nd_xpt2046.h"

/*
 * Control byte: START | A2..A0 | MODE | SER/DFR | PD1 PD0
 *
 * Bit 7 must be 1 (start), bits 6..4 select the channel, bit 3 selects 8- or
 * 12-bit, bit 2 picks differential (0) or single-ended (1), bits 1..0 set
 * power-down.
 *
 * Differential mode is used because it references the measurement to the
 * touch panel's own drive voltage, which cancels out supply variation. Single
 * -ended readings drift with the rail and are a common source of coordinates
 * that move as a battery discharges.
 */
#define XPT_CMD_X   0xD0    /* channel X, 12-bit, differential, PD on */
#define XPT_CMD_Y   0x90    /* channel Y */
#define XPT_CMD_Z1  0xB0
#define XPT_CMD_Z2  0xC0

#define XPT_SAMPLES 5       /* median filter depth */

static nd_u16 read_channel(nd_touch *t, nd_u8 cmd) ND_REENTRANT
{
    nd_u8 tx[3];
    nd_u8 rx[3];

    ND_OCTET_SET(tx, 0, cmd);
    ND_OCTET_SET(tx, 1, 0x00);
    ND_OCTET_SET(tx, 2, 0x00);
    ND_OCTET_SET(rx, 0, 0);
    ND_OCTET_SET(rx, 1, 0);
    ND_OCTET_SET(rx, 2, 0);

    nd_bus_select(t->bus, 1);
    nd_hal_spi_transfer(&t->bus->cfg.spi, tx, rx, 3);
    nd_bus_select(t->bus, 0);

    /*
     * The 12-bit result straddles two octets: the conversion begins after the
     * control byte, so bits 11..5 land in rx[1] and bits 4..0 in the top of
     * rx[2]. Reading it as a plain 16-bit value gives a number four times too
     * large and drifting -- which reads as a calibration fault.
     */
    return (nd_u16)(((nd_u16)ND_OCTET_GET(rx, 1) << 5) |
                    ((nd_u16)ND_OCTET_GET(rx, 2) >> 3));
}

/* Median of a small sample set. Resistive panels are electrically noisy and a
   single reading is routinely far off; the median rejects outliers where a
   mean would be dragged by them. */
static nd_u16 median(nd_u16 *v, nd_u8 n)
{
    nd_u8 i, j;
    for (i = 1; i < n; i++) {
        nd_u16 key = v[i];
        j = i;
        while (j > 0 && v[j - 1] > key) { v[j] = v[j - 1]; j--; }
        v[j] = key;
    }
    return v[n / 2];
}

nd_bool nd_xpt2046_read_raw(nd_touch *t, nd_u16 *raw_x, nd_u16 *raw_y)
{
    nd_u16 xs[XPT_SAMPLES], ys[XPT_SAMPLES];
    nd_u16 z1, z2;
    nd_u8 i;

    if (!t || !raw_x || !raw_y) return ND_FALSE;

    /*
     * Pressure first. Z1 near zero means nothing is touching, and reading X/Y
     * in that state returns floating-input noise that looks like a real touch
     * somewhere random.
     */
    z1 = read_channel(t, XPT_CMD_Z1);
    z2 = read_channel(t, XPT_CMD_Z2);
    if (z1 < 100 || z1 >= z2) return ND_FALSE;

    for (i = 0; i < XPT_SAMPLES; i++) {
        xs[i] = read_channel(t, XPT_CMD_X);
        ys[i] = read_channel(t, XPT_CMD_Y);
    }

    *raw_x = median(xs, XPT_SAMPLES);
    *raw_y = median(ys, XPT_SAMPLES);
    return ND_TRUE;
}

static nd_result xpt_init(nd_touch *t) ND_REENTRANT
{
    /* One dummy conversion leaves the chip in a known power state; without it
       the first real reading after power-up is frequently wrong. */
    (void)read_channel(t, XPT_CMD_X);
    return ND_OK;
}

static nd_result xpt_read(nd_touch *t, nd_touch_state *out) ND_REENTRANT
{
    nd_u16 rx, ry;

    out->count = 0;
    if (!nd_xpt2046_read_raw(t, &rx, &ry)) return ND_OK;

    /* Raw counts here; nd_touch_read maps them to pixels. */
    out->p[0].x = (nd_coord)rx;
    out->p[0].y = (nd_coord)ry;
    out->p[0].id = 0;
    out->p[0].pressure = 255;
    out->count = 1;
    return ND_OK;
}

static nd_result xpt_sleep(nd_touch *t, nd_u8 on) ND_REENTRANT
{
    ND_UNUSED(on);
    /* The part powers down between conversions by itself; there is no
       persistent sleep mode to enter. */
    ND_UNUSED(t);
    return ND_OK;
}

static const nd_touch_vt XPT_VT = { xpt_init, xpt_read, xpt_sleep };

nd_result nd_xpt2046_init(nd_touch *t, nd_bus *bus, nd_pin irq)
{
    if (!t || !bus) return ND_ERR_PARAM;

    t->vt = &XPT_VT;
    t->bus = bus;
    t->irq = irq;
    t->rst = ND_PIN_NONE;
    t->resistive = ND_TRUE;
    t->rotation = ND_ROT_0;
    t->width = 240;
    t->height = 320;
    t->state = 0;

    t->calib.raw_x_min = 0; t->calib.raw_x_max = 0;
    t->calib.raw_y_min = 0; t->calib.raw_y_max = 0;
    t->calib.swap_xy = ND_FALSE;
    t->calib.invert_x = ND_FALSE;
    t->calib.invert_y = ND_FALSE;
    t->calib.valid = ND_FALSE;      /* unusable until calibrated, on purpose */

    if (irq != ND_PIN_NONE) nd_hal_gpio_config(irq, ND_PIN_INPUT_PULLUP);

    return xpt_init(t);
}
