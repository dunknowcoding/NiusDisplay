/*
 * NiusDisplay - 8051 port of the porting seam (SDCC).
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * A worked example of what a Tier 3 port is: implement the ~12 functions in
 * nd_hal.h and every driver, the graphics layer and the widget toolkit work
 * unchanged. Nothing above this file knows it is running on an 8051.
 *
 * This targets a generic mcs51 with GPIO bit-banged on P1 and P2. A real
 * board substitutes its own register names; the SHAPE is what matters here.
 *
 * SDCC NOTE. Every function reached through a function pointer must carry
 * ND_REENTRANT, which nd_hal.h already applies to the vtable signatures. The
 * plain HAL functions below are called directly, so they do not need it --
 * but a port that adds its own callbacks will.
 */

#include "../../src/core/nd_hal.h"

#ifdef __SDCC
#include <mcs51/8051.h>
#endif

/*
 * Pin numbering: 0..7 are P1.0..P1.7, 8..15 are P2.0..P2.7. A flat integer
 * space keeps nd_pin portable; mapping it to ports is precisely this port's
 * job.
 */
#define PORT_OF(p)  ((p) >> 3)
#define BIT_OF(p)   ((p) & 7)

static nd_u32 g_ticks;      /* milliseconds since boot */

void nd_hal_gpio_config(nd_pin pin, nd_pin_mode mode)
{
    /*
     * Classic 8051 ports are quasi-bidirectional: writing 1 both drives high
     * weakly and enables input. There is no direction register to set, so
     * "configure as input" means "write 1 and read it back".
     */
    if (mode != ND_PIN_OUTPUT) nd_hal_gpio_write(pin, ND_HIGH);
}

/*
 * SOFTWARE SHADOW OF THE PORT LATCHES. This is not an optimisation; without it
 * the I2C driver above is broken on real silicon.
 *
 * `P1 |= mask` looks like a read-modify-write of the latch, and if SDCC
 * emitted `ORL P1, #mask` it would be one -- the 8051's RMW instructions read
 * the latch precisely so this works. But with a runtime mask SDCC emits:
 *
 *      MOV  A, _P1        <- reads the PINS
 *      ORL  A, R7
 *      MOV  _P1, A        <- writes the LATCH
 *
 * and that first instruction reads the pin state. Any line an external device
 * is currently holding low gets read as 0 and written straight back into the
 * latch, so the CPU starts driving low a pin it only meant to leave released.
 *
 * On I2C that is fatal and it happens every single transaction: the display
 * pulls SDA low to acknowledge, and the very next `P1 |= scl_mask` latches SDA
 * low too. The master then drives SDA against the slave, the next released-high
 * looks like a STOP, and framing collapses. Found in simulation, where one
 * write to P1 produced edges on two pins in the same cycle -- but the hardware
 * would do exactly the same thing, silently.
 *
 * Keeping the intended latch state in RAM and writing the whole port makes the
 * pins depend only on what this driver asked for. Two bytes of RAM.
 */
static nd_u8 g_p1_latch = 0xFF;     /* reset state: all high, all released */
static nd_u8 g_p2_latch = 0xFF;

void nd_hal_gpio_write(nd_pin pin, nd_u8 level)
{
#ifdef __SDCC
    nd_u8 mask = (nd_u8)(1u << BIT_OF(pin));
    if (PORT_OF(pin) == 0) {
        if (level) g_p1_latch |= mask; else g_p1_latch &= (nd_u8)~mask;
        P1 = g_p1_latch;
    } else {
        if (level) g_p2_latch |= mask; else g_p2_latch &= (nd_u8)~mask;
        P2 = g_p2_latch;
    }
#else
    (void)pin; (void)level;
#endif
}

nd_u8 nd_hal_gpio_read(nd_pin pin)
{
#ifdef __SDCC
    nd_u8 mask = (nd_u8)(1u << BIT_OF(pin));
    return (nd_u8)((PORT_OF(pin) == 0 ? (P1 & mask) : (P2 & mask)) ? 1 : 0);
#else
    (void)pin;
    return 0;
#endif
}

/*
 * Busy-wait timing. Calibrated for a 12 MHz crystal with the classic 12-clock
 * machine cycle, which is what the cheap parts still ship with. A board with
 * a different clock or a modern single-cycle core must adjust ND_8051_LOOPS_US
 * or the display init delays will be wrong -- and an ST7735 with a short
 * sleep-out works warm and fails cold, which is a miserable thing to debug.
 */
#ifndef ND_8051_LOOPS_US
#define ND_8051_LOOPS_US 1
#endif

void nd_hal_delay_us(nd_u16 us)
{
    nd_u16 i;
    while (us--) for (i = 0; i < ND_8051_LOOPS_US; i++) { /* spin */ }
}

void nd_hal_delay_ms(nd_u16 ms)
{
    while (ms--) { nd_hal_delay_us(1000); g_ticks++; }
}

/*
 * Milliseconds since boot, advanced by the delay path rather than a timer
 * interrupt. That is honest for a port with no timer configured, and it is
 * enough for the e-paper BUSY timeouts, which only ever measure spans that
 * contain delays. A port that needs a real clock should drive g_ticks from a
 * timer ISR instead.
 */
nd_u32 nd_hal_millis(void) { return g_ticks; }

/* --- SPI, bit-banged --------------------------------------------------- */

/*
 * Bus transports.
 *
 * SDCC eliminates dead code per MODULE, not per function, so every one of
 * these is linked even by a sketch that only drives a TM1637 over two GPIOs.
 * Nine of this file's sixteen functions are bus code a segment display never
 * touches.
 *
 * ND_HAL_BUSES=0 compiles them out. A segment or character display needs only
 * GPIO and delay, and is the case where the saving matters most.
 */
#ifndef ND_HAL_BUSES
#  define ND_HAL_BUSES 1
#endif

#if ND_HAL_BUSES

nd_result nd_hal_spi_init(const nd_spi_cfg *cfg)
{
    if (!cfg) return ND_ERR_PARAM;
    nd_hal_gpio_config(cfg->sck, ND_PIN_OUTPUT);
    nd_hal_gpio_config(cfg->mosi, ND_PIN_OUTPUT);
    if (cfg->miso != ND_PIN_NONE) nd_hal_gpio_config(cfg->miso, ND_PIN_INPUT);
    nd_hal_gpio_write(cfg->sck, ND_LOW);
    return ND_OK;
}

void nd_hal_spi_deinit(const nd_spi_cfg *cfg) { (void)cfg; }

nd_result nd_hal_spi_write(const nd_spi_cfg *cfg, const nd_u8 *data, nd_u32 octets)
{
    nd_u32 i;
    nd_u8 b, v;

    if (!cfg || !data) return ND_ERR_PARAM;

    for (i = 0; i < octets; i++) {
        v = ND_OCTET_GET(data, i);
        /* MSB first, mode 0: data on the rising edge. */
        for (b = 0; b < 8; b++) {
            nd_hal_gpio_write(cfg->mosi, (nd_u8)((v & 0x80u) ? 1 : 0));
            nd_hal_gpio_write(cfg->sck, ND_HIGH);
            nd_hal_gpio_write(cfg->sck, ND_LOW);
            v = (nd_u8)(v << 1);
        }
    }
    return ND_OK;
}

nd_result nd_hal_spi_fill(const nd_spi_cfg *cfg, const nd_u8 *pattern,
                          nd_u8 pattern_octets, nd_u32 count)
{
    nd_u32 n;
    for (n = 0; n < count; n++) {
        nd_result r = nd_hal_spi_write(cfg, pattern, pattern_octets);
        if (r != ND_OK) return r;
    }
    return ND_OK;
}

nd_result nd_hal_spi_transfer(const nd_spi_cfg *cfg, const nd_u8 *tx,
                              nd_u8 *rx, nd_u32 octets)
{
    nd_u32 i;
    nd_u8 b, out, in;

    if (!cfg || !tx || !rx) return ND_ERR_PARAM;
    if (cfg->miso == ND_PIN_NONE) return ND_ERR_UNSUPPORTED;

    for (i = 0; i < octets; i++) {
        out = ND_OCTET_GET(tx, i);
        in = 0;
        for (b = 0; b < 8; b++) {
            nd_hal_gpio_write(cfg->mosi, (nd_u8)((out & 0x80u) ? 1 : 0));
            nd_hal_gpio_write(cfg->sck, ND_HIGH);
            /* Sample on the rising edge, before the clock falls. */
            in = (nd_u8)((in << 1) | nd_hal_gpio_read(cfg->miso));
            nd_hal_gpio_write(cfg->sck, ND_LOW);
            out = (nd_u8)(out << 1);
        }
        ND_OCTET_SET(rx, i, in);
    }
    return ND_OK;
}

/* --- I2C: bit-banged, open-drain ---------------------------------------- */
/*
 * The 8051 has no I2C peripheral, and the SSD1306 OLED -- overwhelmingly the
 * display these boards are paired with -- is an I2C part far more often than
 * SPI. So this is bit-banged, and the quasi-bidirectional port turns out to
 * be exactly the right shape for it.
 *
 * I2C IS OPEN-DRAIN: a master never drives a line high. It pulls low, or it
 * RELEASES and lets the pull-up do the rest. On a classic 8051 that is free --
 * writing 1 to a port bit turns on a weak pull-up and leaves the pin readable,
 * which is electrically what "release" means. Driving high actively would
 * fight the slave during ACK and, on a real board, could damage both parts.
 *
 * That is why these two helpers exist instead of nd_hal_gpio_write(pin, 1/0).
 * The write path is identical on this chip, but naming it release/pull keeps
 * the open-drain contract visible to anyone porting this to a part that DOES
 * have a direction register -- there, "release" must mean switching to input,
 * and a literal port of gpio_write would produce a short.
 */
static void i2c_release(nd_pin pin) { nd_hal_gpio_write(pin, ND_HIGH); }
static void i2c_pull(nd_pin pin)    { nd_hal_gpio_write(pin, ND_LOW); }

/*
 * No delay between edges. At 12 MHz / 12 clocks a single port write already
 * takes a microsecond, so the bus runs near 100 kHz on its own -- and every
 * SSD1306 tolerates a slow clock, since I2C has no minimum frequency. Adding
 * a delay loop here would only cost code space on a part that has none.
 */
static void i2c_start(const nd_i2c_cfg *cfg)
{
    i2c_release(cfg->sda);
    i2c_release(cfg->scl);
    i2c_pull(cfg->sda);         /* SDA falls while SCL is high */
    i2c_pull(cfg->scl);
}

static void i2c_stop(const nd_i2c_cfg *cfg)
{
    i2c_pull(cfg->sda);
    i2c_release(cfg->scl);
    i2c_release(cfg->sda);      /* SDA rises while SCL is high */
}

/*
 * Returns 1 if the slave acknowledged.
 *
 * The bit loop touches the port latch DIRECTLY rather than going through
 * i2c_release/i2c_pull and nd_hal_gpio_write, and that is a stack decision
 * before it is a speed one.
 *
 * SDCC's --stack-auto gives every reentrant function a real stack frame, and
 * the whole stack is the 223 bytes between 0x21 and the top of internal RAM.
 * This function sits at the BOTTOM of the deepest chain the library has --
 * gfx -> text -> panel -> bus -> hal -> here -> gpio_write -- so every frame
 * below it is paid at the moment the stack is already deepest. Three nested
 * calls per bit measured a peak SP of 0xFD, two pushes short of wrapping into
 * register bank 0 and resetting the part.
 *
 * Both pins are on P1 in every configuration this port supports, so the masks
 * are computed once and the latch is written straight. Correctness still comes
 * from the shadow: `P1 = g_p1_latch` never reads a pin back.
 */
static nd_u8 i2c_octet(const nd_i2c_cfg *cfg, nd_u8 v)
{
    nd_u8 i, ack;
#ifdef __SDCC
    nd_u8 sda_m = (nd_u8)(1u << BIT_OF(cfg->sda));
    nd_u8 scl_m = (nd_u8)(1u << BIT_OF(cfg->scl));

    if (PORT_OF(cfg->sda) == 0 && PORT_OF(cfg->scl) == 0) {
        for (i = 0; i < 8; i++) {
            if (v & 0x80) g_p1_latch |= sda_m; else g_p1_latch &= (nd_u8)~sda_m;
            P1 = g_p1_latch;
            g_p1_latch |= scl_m;  P1 = g_p1_latch;
            g_p1_latch &= (nd_u8)~scl_m; P1 = g_p1_latch;
            v = (nd_u8)(v << 1);
        }
        g_p1_latch |= sda_m;  P1 = g_p1_latch;      /* release for the ACK */
        g_p1_latch |= scl_m;  P1 = g_p1_latch;
        ack = (nd_u8)((P1 & sda_m) ? 0 : 1);
        g_p1_latch &= (nd_u8)~scl_m; P1 = g_p1_latch;
        return ack;
    }
#endif

    for (i = 0; i < 8; i++) {
        if (v & 0x80) i2c_release(cfg->sda); else i2c_pull(cfg->sda);
        i2c_release(cfg->scl);
        i2c_pull(cfg->scl);
        v = (nd_u8)(v << 1);
    }
    /*
     * The ninth clock is the ACK, driven by the SLAVE. The master must release
     * SDA first or it holds the line low itself and reads its own output back
     * as a successful acknowledgement from a device that may not be there.
     */
    i2c_release(cfg->sda);
    i2c_release(cfg->scl);
    ack = (nd_u8)(nd_hal_gpio_read(cfg->sda) ? 0 : 1);
    i2c_pull(cfg->scl);
    return ack;
}

nd_result nd_hal_i2c_init(const nd_i2c_cfg *cfg)
{
    if (!cfg) return ND_ERR_PARAM;
    /* Both lines idle high. Anything else looks like a transaction already
       in progress to every other device on the bus. */
    i2c_release(cfg->sda);
    i2c_release(cfg->scl);
    return ND_OK;
}

void nd_hal_i2c_deinit(const nd_i2c_cfg *cfg)
{
    if (!cfg) return;
    i2c_release(cfg->sda);
    i2c_release(cfg->scl);
}

nd_result nd_hal_i2c_write(const nd_i2c_cfg *cfg, nd_u8 prefix,
                           const nd_u8 *data, nd_u32 octets)
{
    nd_u32 i;
    if (!cfg) return ND_ERR_PARAM;

    i2c_start(cfg);
    /*
     * The address is 7-bit and UNSHIFTED in nd_i2c_cfg, so the shift happens
     * here. Storing it pre-shifted is the most common source of "the display
     * never responds": 0x3C and 0x78 are the same device, and a config that
     * accepts either silently talks to neither.
     */
    if (!i2c_octet(cfg, (nd_u8)((cfg->addr << 1) | 0))) {
        i2c_stop(cfg);
        return ND_ERR_BUS;
    }
    if (!i2c_octet(cfg, prefix)) { i2c_stop(cfg); return ND_ERR_BUS; }

    for (i = 0; i < octets; i++)
        if (!i2c_octet(cfg, ND_OCTET_GET(data, i))) {
            i2c_stop(cfg);
            return ND_ERR_BUS;
        }

    i2c_stop(cfg);
    return ND_OK;
}

nd_result nd_hal_i2c_read(const nd_i2c_cfg *cfg, nd_u8 *data, nd_u32 octets)
{
    nd_u32 i;
    nd_u8 j, v;
    if (!cfg || !octets) return ND_ERR_PARAM;

    i2c_start(cfg);
    if (!i2c_octet(cfg, (nd_u8)((cfg->addr << 1) | 1))) {
        i2c_stop(cfg);
        return ND_ERR_BUS;
    }

    for (i = 0; i < octets; i++) {
        v = 0;
        i2c_release(cfg->sda);          /* the slave drives it now */
        for (j = 0; j < 8; j++) {
            i2c_release(cfg->scl);
            v = (nd_u8)((v << 1) | (nd_hal_gpio_read(cfg->sda) ? 1u : 0u));
            i2c_pull(cfg->scl);
        }
        ND_OCTET_SET(data, i, v);
        /*
         * ACK every octet except the last. NACKing the final one is what tells
         * the slave to stop driving SDA -- acknowledge it too and the slave
         * holds the line for another octet, so the STOP that follows is never
         * seen and the bus hangs until a power cycle.
         */
        if (i + 1 < octets) i2c_pull(cfg->sda); else i2c_release(cfg->sda);
        i2c_release(cfg->scl);
        i2c_pull(cfg->scl);
        i2c_release(cfg->sda);
    }

    i2c_stop(cfg);
    return ND_OK;
}

/* --- Parallel: not wired on this board --------------------------------- */
/*
 * Returning ND_ERR_UNSUPPORTED rather than silently succeeding is what lets a
 * caller discover at begin() that this port cannot drive a parallel panel,
 * rather than watching a blank display and suspecting the wiring.
 */

nd_result nd_hal_par_init(const nd_par_cfg *cfg) { (void)cfg; return ND_ERR_UNSUPPORTED; }
void      nd_hal_par_deinit(const nd_par_cfg *cfg) { (void)cfg; }
nd_result nd_hal_par_write(const nd_par_cfg *cfg, const nd_u8 *data, nd_u32 octets)
{ (void)cfg; (void)data; (void)octets; return ND_ERR_UNSUPPORTED; }

#endif /* ND_HAL_BUSES */
