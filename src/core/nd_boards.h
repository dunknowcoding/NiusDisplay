/*
 * Per-board default pins.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * WHY THIS EXISTS AT ALL.
 *
 * A sketch that says "I2C" and nothing else gets whatever pins the Arduino
 * core's Wire happens to default to, and on most boards that is right. On a
 * handful it is not, and the failure is silent: the bus comes up, the panel
 * is simply not on it, every write succeeds into nothing and the module looks
 * dead. That is a bad afternoon, and it is entirely avoidable with a table.
 *
 * The entry that forced the issue is the ESP8266 board with an OLED soldered
 * to it. The ESP8266 core defaults Wire to GPIO4 and GPIO5 -- correct for a
 * bare NodeMCU with a module on flying leads, and wrong for this one, whose
 * panel is wired to GPIO14 and GPIO12 on the PCB. Several vendor pinout
 * sheets in circulation repeat the core's defaults for it, so following the
 * documentation reproduces the fault.
 *
 * GPIO NUMBERS, NOT D-NUMBERS. The silkscreen on these boards reads D1, D2,
 * D5 and so on, and those are a numbering convention of the board rather than
 * of the chip: D1 is GPIO5, D2 is GPIO4, D5 is GPIO14, D6 is GPIO12. Mixing
 * the two is its own well-trodden bug, so everything here is the GPIO number
 * that digitalWrite takes.
 *
 * NOTHING HERE IS COMPULSORY. A caller that names pins gets those pins; this
 * only decides what "unspecified" means, and ND_BOARD_NONE says the core's
 * own default is right and should be left alone.
 */

#ifndef ND_BOARDS_H
#define ND_BOARDS_H

#include "nd_types.h"
#include "nd_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    /* The core's defaults are correct; do not override them. */
    ND_BOARD_NONE = 0,

    /*
     * ESP8266 with an ONBOARD OLED. The panel is on GPIO14/GPIO12, not the
     * core's GPIO4/GPIO5, and no amount of correct driver code finds it on
     * the wrong two pins.
     */
    ND_BOARD_ESP8266_OLED,

    /* A bare ESP8266 board: the core's GPIO4/GPIO5 are right. */
    ND_BOARD_ESP8266,

    /* ESP32 DevKit family: GPIO21/GPIO22. */
    ND_BOARD_ESP32,

    ND_BOARD_COUNT
} nd_board_id;

typedef struct {
    nd_pin sda;
    nd_pin scl;
} nd_board_i2c;

/*
 * Default I2C pins for a board.
 *
 * Returns ND_OK and fills `out` when the board needs an override, and
 * ND_ERR_PARAM when it does not -- which the caller should read as "leave the
 * core alone" rather than as a failure. Reporting "no override" and "unknown
 * board" the same way is deliberate: in both cases the safe action is
 * identical, and inventing pins for a board this table has never heard of is
 * exactly how the fault above happens.
 */
ND_INLINE nd_result nd_board_i2c_pins(nd_board_id id, nd_board_i2c *out)
{
    if (out == 0) return ND_ERR_PARAM;
    switch (id) {
    case ND_BOARD_ESP8266_OLED: out->sda = 14; out->scl = 12; return ND_OK;
    case ND_BOARD_ESP8266:      out->sda = 4;  out->scl = 5;  return ND_OK;
    case ND_BOARD_ESP32:        out->sda = 21; out->scl = 22; return ND_OK;
    default:                    return ND_ERR_PARAM;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* ND_BOARDS_H */
