/*
 * NiusDisplay - panel driver interface and init-sequence interpreter.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * A panel driver is a vtable plus a compact, ROM-resident init sequence. The
 * sequence is DATA rather than code for three reasons:
 *
 *   - It stays in flash. An UNO has 2 KB of RAM and an ST7789 init sequence
 *     plus arguments is over a hundred bytes; as code it would also be far
 *     larger than the table.
 *   - It is diffable against the datasheet, so review means comparing a table
 *     with a document rather than reading control flow.
 *   - It can be replayed into a recording bus and compared with a committed
 *     golden trace, which is how a driver is verified without hardware.
 *
 * Panel VARIANTS -- the differences between two modules carrying the same
 * controller -- deliberately do NOT live here. Offsets, inversion and colour
 * order belong to the module, not the chip, so they sit in nd_panel_cfg and
 * are supplied by the module database. Baking them into a driver is the
 * mistake that forces libraries to carry ST7735_REDTAB, ST7735_GREENTAB2,
 * ST7735_GREENTAB3 and so on as separate drivers.
 */

#ifndef ND_PANEL_H
#define ND_PANEL_H

#include "nd_bus.h"

#ifdef __cplusplus
extern "C" {
#endif

/* =====================================================================
 * Init sequence encoding
 * ===================================================================== */
/*
 * A flat octet stream, walked once at begin():
 *
 *      cmd, argc [| ND_INIT_DELAY], arg0..argN-1, [delay]
 *
 * ND_INIT_DELAY in the count octet means one further octet follows the
 * arguments, giving a delay in milliseconds. ND_INIT_LONG_DELAY encodes 500 ms
 * because reset waits routinely exceed 255 ms and a second octet per entry
 * would cost more flash than the special case.
 *
 * The stream ends at ND_INIT_END, not at a length, so sequences can be
 * concatenated and a variant can append to a base sequence.
 */
#define ND_INIT_DELAY       0x80u   /* flag in the argc octet     */
#define ND_INIT_ARGC_MASK   0x7Fu
#define ND_INIT_LONG_DELAY  0xFFu   /* delay octet meaning 500 ms */

/*
 * Terminator. It lives in the ARGC position, not the command position, and is
 * therefore written as the two-octet entry ND_INIT_END.
 *
 * This is not arbitrary. The sentinel was originally 0xFF in the COMMAND
 * position, which collided with GC9A01's perfectly legitimate 0xFF register:
 * its init sequence was truncated at that command, so SLPOUT and DISPON were
 * never sent and the panel would have stayed dark on real hardware with no
 * error anywhere. A simulator render caught it.
 *
 * In the argc position 0xFF is unambiguous: argc is masked to 0x7F with 0x80
 * meaning "a delay follows", so 0xFF would otherwise encode 127 arguments AND
 * a delay, which no controller has or ever will use. Command octets, by
 * contrast, span the full 0x00..0xFF range on real parts, so no value there is
 * safe to reserve.
 */
#define ND_INIT_END_ARGC    0xFFu
#define ND_INIT_END         0x00u, ND_INIT_END_ARGC

/* =====================================================================
 * Panel configuration - the per-MODULE facts
 * ===================================================================== */
/*
 * Every field here exists because a real module got it wrong somewhere:
 *
 *   col_start/row_start  ST7789 boards place the visible window at different
 *                        offsets inside the controller's 240x320 memory.
 *                        240x240 uses 0,0; the 240x280 board uses 0,20;
 *                        135x240 uses 52,40. Wrong values shift the image.
 *   invert               many IPS modules need INVON or show a negative.
 *   order                cheap panels wire BGR while the controller defaults
 *                        to RGB, swapping red and blue.
 *   madctl_base          the panel's own mirror/exchange bits, before
 *                        rotation is applied on top.
 */
typedef struct {
    nd_coord width;         /* visible pixels */
    nd_coord height;

    /*
     * The controller's own memory, which is usually LARGER than the glass and
     * differs per controller: ST7735 is 132x162, ST7789 and ILI9341 are
     * 240x320. It is needed to work out the far-edge slack when the panel is
     * rotated 180 or 270, so it cannot be a library-wide constant.
     */
    nd_coord mem_width;
    nd_coord mem_height;

    nd_coord col_start;
    nd_coord row_start;
    nd_u8    invert;        /* nd_bool  */
    nd_u8    order;         /* nd_color_order */
    nd_u8    madctl_base;
    nd_u8    pixfmt;        /* nd_pixfmt the panel is driven in */
} nd_panel_cfg;

/* =====================================================================
 * Panel
 * ===================================================================== */

typedef struct nd_panel nd_panel;

typedef struct {
    /* Reset, run the init sequence, apply cfg. */
    nd_result (*init)(nd_panel *) ND_REENTRANT;

    /*
     * Set the destination rectangle. Coordinates are caller-space; the driver
     * adds col_start/row_start and converts to whatever inclusive form the
     * controller wants. Confining that conversion here is what keeps the
     * off-by-one out of every drawing routine.
     */
    nd_result (*set_window)(nd_panel *, nd_coord x, nd_coord y,
                            nd_coord w, nd_coord h) ND_REENTRANT;

    /* Push pixels into the window opened by set_window. */
    nd_result (*write_pixels)(nd_panel *, const nd_u8 *, nd_u32 count) ND_REENTRANT;

    /* Repeat one colour; routed to a hardware fill where one exists. */
    nd_result (*fill_pixels)(nd_panel *, nd_color, nd_u32 count) ND_REENTRANT;

    nd_result (*set_rotation)(nd_panel *, nd_u8 rotation) ND_REENTRANT;
    nd_result (*set_invert)(nd_panel *, nd_u8 on) ND_REENTRANT;
    nd_result (*set_sleep)(nd_panel *, nd_u8 on) ND_REENTRANT;

    /*
     * Push a page/framebuffer to the panel. Present for devices that cannot
     * do random access -- e-paper, page-addressed OLEDs, LED matrices -- and
     * NULL on panels where set_window/write_pixels is sufficient.
     */
    nd_result (*flush)(nd_panel *, const nd_u8 *, nd_u32 octets) ND_REENTRANT;
} nd_panel_vt;

struct nd_panel {
    const nd_panel_vt *vt;
    nd_bus            *bus;
    nd_panel_cfg       cfg;

    ND_ROM nd_u8      *init_seq;    /* walked by nd_panel_run_init */

    /*
     * HOW THIS CONTROLLER WANTS COMMAND ARGUMENTS SENT, which is not the same
     * answer for every part and is not something the sequence table can say.
     *
     * ST77xx, ILI9341 and their relatives take parameters as DATA: D/C rises
     * for the argument octets. The SSD1306 and SH1106 take them as COMMANDS --
     * D/C stays low, and over I2C they travel behind the 0x00 control octet
     * rather than 0x40.
     *
     * Sending an SSD1306 argument as data does not fail; it writes the octet
     * into display RAM and leaves the setting at its reset value. `D5 80`
     * becomes "put 0x80 on the screen" and the clock divider is never set. The
     * panel lights up and looks approximately right, which is why this is
     * worth a field rather than a comment.
     */
    nd_u8              init_args_are_cmds;

    /*
     * First controller page the next flush() should write, set by set_window.
     * Page-addressed panels only; random-access panels carry the position in
     * the window command itself.
     */
    nd_u8              pending_page;

    nd_u8              rotation;
    nd_coord           w;           /* current, after rotation */
    nd_coord           h;

    void              *state;       /* driver-private */
};

/* =====================================================================
 * Helpers shared by drivers
 * ===================================================================== */

/*
 * Walk an init sequence, emitting it through the panel's bus. Returns the
 * first bus error, so a disconnected panel fails at begin() rather than
 * appearing to work.
 */
nd_result nd_panel_run_init(nd_panel *panel, ND_ROM nd_u8 *seq);

/* Apply cfg to w/h and reset rotation. Called by drivers at the end of init. */
void nd_panel_apply_size(nd_panel *panel);

/*
 * Rotation-aware offsets. Returns the col/row start to add for the current
 * rotation, which is NOT simply the configured pair: rotating a 240x280 panel
 * by 180 moves the 20-row offset from the top to the bottom. Getting this
 * wrong shifts the image only in some rotations, which is why it is centralised.
 */
void nd_panel_offsets(const nd_panel *panel, nd_coord *col, nd_coord *row);

#ifdef __cplusplus
}
#endif

#endif /* ND_PANEL_H */
