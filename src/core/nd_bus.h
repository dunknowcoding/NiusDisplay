/*
 * NiusDisplay - transport abstraction.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Why this layer exists at all: the same controller frequently ships behind
 * different wiring. SSD1306 modules come in I2C and SPI flavours, ILI9341
 * appears on SPI and on 8-bit parallel, and ST7789 turns up with and without a
 * CS pin. Without this layer each combination needs its own driver; with it,
 * one driver emits commands and data and the bus decides how they reach the
 * panel.
 *
 * The command/data distinction is carried differently by each transport, and
 * getting it wrong produces a panel that receives the right bytes and ignores
 * them:
 *
 *   SPI, parallel   a D/C pin, low for command, high for data
 *   I2C             a leading control octet, 0x00 command, 0x40 data
 *
 * Callers never see that difference; they call nd_bus_cmd or nd_bus_data.
 */

#ifndef ND_BUS_H
#define ND_BUS_H

#include "nd_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct nd_bus nd_bus;

/*
 * Every entry carries ND_REENTRANT: these are called through a pointer, and
 * SDCC's mcs51 convention rejects indirect calls with this many arguments
 * otherwise.
 */
typedef struct {
    nd_result (*begin)(nd_bus *) ND_REENTRANT;
    void      (*end)(nd_bus *) ND_REENTRANT;
    nd_result (*cmd)(nd_bus *, nd_u8) ND_REENTRANT;
    nd_result (*data)(nd_bus *, const nd_u8 *, nd_u32) ND_REENTRANT;
    nd_result (*fill)(nd_bus *, const nd_u8 *, nd_u8, nd_u32) ND_REENTRANT;
    void      (*select)(nd_bus *, nd_u8) ND_REENTRANT;
} nd_bus_vt;

typedef enum {
    ND_BUS_SPI = 0,
    ND_BUS_I2C,
    ND_BUS_PAR8,
    ND_BUS_PAR16,
    ND_BUS_CUSTOM       /* recorder, simulator, or a user-supplied transport */
} nd_bus_kind;

struct nd_bus {
    const nd_bus_vt *vt;
    nd_u8            kind;

    /*
     * Control pins shared by every transport. All three are routinely absent
     * on real modules -- RST and BL are often tied to the rail, and the common
     * ST7789 240x240 board has no CS at all -- so ND_PIN_NONE is a normal
     * value here, not an error.
     */
    nd_pin dc;
    nd_pin rst;
    nd_pin bl;

    union {
        nd_spi_cfg spi;
        nd_i2c_cfg i2c;
        nd_par_cfg par;
    } cfg;

    void *user;         /* recorder state, or port-specific context */
};

/* --- construction ---------------------------------------------------- */

nd_result nd_bus_spi_setup(nd_bus *bus, const nd_spi_cfg *cfg,
                           nd_pin dc, nd_pin rst, nd_pin bl);
nd_result nd_bus_i2c_setup(nd_bus *bus, const nd_i2c_cfg *cfg, nd_pin rst);
nd_result nd_bus_par_setup(nd_bus *bus, const nd_par_cfg *cfg,
                           nd_pin dc, nd_pin rst, nd_pin bl);

/* --- operations ------------------------------------------------------ */

nd_result nd_bus_begin(nd_bus *bus);
void      nd_bus_end(nd_bus *bus);

nd_result nd_bus_cmd(nd_bus *bus, nd_u8 command);
nd_result nd_bus_data(nd_bus *bus, const nd_u8 *data, nd_u32 octets);
nd_result nd_bus_data_u8(nd_bus *bus, nd_u8 value);

/* Repeat `pattern` `count` times. Routed to a hardware fill or DMA where the
 * port provides one, because screen clears dominate real workloads. */
nd_result nd_bus_fill(nd_bus *bus, const nd_u8 *pattern,
                      nd_u8 pattern_octets, nd_u32 count);

/* Assert or release chip select. Safe to call when cs is ND_PIN_NONE. */
void nd_bus_select(nd_bus *bus, nd_u8 selected);

/*
 * Drive the hardware reset line low then high with the dwell times panels
 * actually require. A no-op when rst is ND_PIN_NONE, which is common: many
 * modules tie RST to VCC through an RC and reset only at power-on. Panels that
 * genuinely need a reset must therefore also issue a software reset command,
 * not rely on this alone.
 */
void nd_bus_reset_pulse(nd_bus *bus);

/* Backlight. Uses PWM when the port has it, otherwise on/off at duty != 0. */
void nd_bus_backlight(nd_bus *bus, nd_u8 duty);

#ifdef __cplusplus
}
#endif

#endif /* ND_BUS_H */
