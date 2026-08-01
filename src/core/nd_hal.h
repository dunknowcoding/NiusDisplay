/*
 * NiusDisplay - the porting seam.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * ---------------------------------------------------------------------------
 * PORTING NiusDisplay TO A NEW PLATFORM
 * ---------------------------------------------------------------------------
 * Implement the six REQUIRED functions below, plus one transport group for
 * whatever bus your display actually uses. That is the whole contract; nothing
 * else in the library talks to hardware.
 *
 *   REQUIRED (6)          nd_hal_gpio_config, nd_hal_gpio_write,
 *                         nd_hal_gpio_read,   nd_hal_delay_us,
 *                         nd_hal_delay_ms,    nd_hal_millis
 *
 *   SPI       (4)         nd_hal_spi_init, nd_hal_spi_deinit,
 *                         nd_hal_spi_write, nd_hal_spi_fill
 *   I2C       (3)         nd_hal_i2c_init, nd_hal_i2c_deinit, nd_hal_i2c_write
 *   PARALLEL  (3)         nd_hal_par_init, nd_hal_par_deinit, nd_hal_par_write
 *
 * A minimal port is therefore 10 functions, and a bit-banged SPI port can be
 * written using only the six required ones.
 *
 * Declare the capability macros (ND_HAL_HAS_SPI and friends) in your platform
 * header so the library does not reference transports you did not provide.
 * Unimplemented transports must never be stubbed to silently succeed; return
 * ND_ERR_BUS instead, so a misconfigured board fails loudly at begin() rather
 * than drawing nothing forever.
 *
 * ---------------------------------------------------------------------------
 * TWO RULES THAT ARE EASY TO GET WRONG
 * ---------------------------------------------------------------------------
 * 1. LENGTHS ARE ALWAYS IN OCTETS, never in storage units. On TI C2000 one
 *    storage unit holds two octets (CHAR_BIT is 16), so a "16-byte" transfer
 *    is 16 octets living in 8 units. Read the buffer with ND_OCTET_GET rather
 *    than indexing it directly, or every second octet vanishes.
 *
 * 2. EVERY FUNCTION POINTER CARRIES ND_REENTRANT. SDCC's mcs51 convention
 *    gives functions a static frame and cannot analyse indirect calls, so
 *    without it the 8051 build fails with "error 92: Functions called via
 *    pointers must be 'reentrant'".
 */

#ifndef ND_HAL_H
#define ND_HAL_H

#include "nd_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* =====================================================================
 * GPIO
 * ===================================================================== */
/*
 * Pins are an opaque platform token, not necessarily an Arduino pin number.
 * A bare-metal port may encode port+bit; an FPGA port may encode a register
 * index. ND_PIN_NONE marks an optional signal that the board does not wire -
 * RST and BL are frequently tied to the supply on cheap modules, and CS is
 * absent entirely on the common ST7789 240x240 board.
 */
typedef nd_i16 nd_pin;
#define ND_PIN_NONE ((nd_pin)-1)

typedef enum {
    ND_PIN_INPUT = 0,
    ND_PIN_INPUT_PULLUP,
    ND_PIN_OUTPUT
} nd_pin_mode;

#define ND_LOW  0
#define ND_HIGH 1

void  nd_hal_gpio_config(nd_pin pin, nd_pin_mode mode);
void  nd_hal_gpio_write(nd_pin pin, nd_u8 level);
nd_u8 nd_hal_gpio_read(nd_pin pin);

/* =====================================================================
 * Timing
 * ===================================================================== */
/*
 * nd_hal_delay_us must be usable for sub-microsecond-critical panel resets;
 * a busy-wait is fine and expected. nd_hal_millis must not stall - e-paper
 * BUSY polling uses it to time out rather than hang forever.
 */
void   nd_hal_delay_us(nd_u16 us);
void   nd_hal_delay_ms(nd_u16 ms);
nd_u32 nd_hal_millis(void);

/* =====================================================================
 * SPI
 * ===================================================================== */

typedef enum {
    ND_SPI_MODE0 = 0,   /* CPOL 0, CPHA 0 - almost every display */
    ND_SPI_MODE1,
    ND_SPI_MODE2,
    ND_SPI_MODE3
} nd_spi_mode;

typedef struct {
    nd_pin   sck;
    nd_pin   mosi;
    nd_pin   miso;      /* ND_PIN_NONE when the panel is write-only        */
    nd_pin   cs;        /* ND_PIN_NONE on modules without a CS pin         */
    nd_u32   hz;        /* requested clock; the port may round down        */
    nd_u8    mode;      /* nd_spi_mode                                     */
    nd_u8    bus_index; /* 0 = default peripheral; ESP32 VSPI/HSPI etc.    */
} nd_spi_cfg;

nd_result nd_hal_spi_init(const nd_spi_cfg *cfg);
void      nd_hal_spi_deinit(const nd_spi_cfg *cfg);

/* Write `octets` octets from `data`. Read with ND_OCTET_GET, not data[i]. */
nd_result nd_hal_spi_write(const nd_spi_cfg *cfg,
                           const nd_u8 *data, nd_u32 octets);

/*
 * Repeat one pattern `count` times. Exists because fillScreen() and window
 * clears dominate real workloads: on a 320x240 panel that is 153600 octets of
 * the same two values, and a port with DMA or a hardware fill can serve this
 * far faster than a loop over nd_hal_spi_write. A correct fallback is simply
 * to call nd_hal_spi_write in a loop.
 */
nd_result nd_hal_spi_fill(const nd_spi_cfg *cfg,
                          const nd_u8 *pattern, nd_u8 pattern_octets,
                          nd_u32 count);

/*
 * Full-duplex transfer: send `tx` and capture what comes back in `rx`.
 *
 * Displays never need this -- they are write-only -- but touch controllers on
 * the same bus do, and they are the reason it exists. An XPT2046 answers a
 * channel-select byte with a 12-bit conversion, so without a read path there
 * is no way to get a coordinate at all.
 *
 * `rx` may alias `tx`. A port that has no full-duplex primitive can implement
 * this by writing and reading separately; nothing above depends on the two
 * happening in the same clock cycles.
 */
nd_result nd_hal_spi_transfer(const nd_spi_cfg *cfg, const nd_u8 *tx,
                              nd_u8 *rx, nd_u32 octets);

/* =====================================================================
 * I2C
 * ===================================================================== */

typedef struct {
    nd_pin sda;
    nd_pin scl;
    nd_u32 hz;
    nd_u8  addr;        /* 7-bit, unshifted */
    nd_u8  bus_index;
} nd_i2c_cfg;

nd_result nd_hal_i2c_init(const nd_i2c_cfg *cfg);
void      nd_hal_i2c_deinit(const nd_i2c_cfg *cfg);

/*
 * One transaction: START, address+W, `prefix` (usually the SSD1306 control
 * octet), then `octets` octets of payload, then STOP. Taking the prefix here
 * rather than making the caller concatenate avoids a scratch buffer, which
 * matters on parts with 128 bytes of RAM.
 */
nd_result nd_hal_i2c_write(const nd_i2c_cfg *cfg,
                           nd_u8 prefix,
                           const nd_u8 *data, nd_u32 octets);

/*
 * Read `octets` from the device, as a separate transaction.
 *
 * Displays never need this; touch controllers do, and are the reason it
 * exists. A register read on an FT6x36 is a write of the address followed by
 * this, so the two calls together form the usual write-then-read pair.
 *
 * A repeated START between them is preferable but not required: these parts
 * tolerate a STOP in between, and demanding repeated-START would rule out
 * ports whose I2C peripheral cannot issue one.
 */
nd_result nd_hal_i2c_read(const nd_i2c_cfg *cfg, nd_u8 *data, nd_u32 octets);

/* =====================================================================
 * Parallel (Intel 8080 style)
 * ===================================================================== */

typedef struct {
    nd_pin data[16];    /* d0..d7 for 8-bit; d0..d15 for 16-bit          */
    nd_pin wr;
    nd_pin rd;          /* ND_PIN_NONE if the panel is write-only        */
    nd_pin cs;
    nd_u8  width;       /* 8 or 16                                       */
} nd_par_cfg;

nd_result nd_hal_par_init(const nd_par_cfg *cfg);
void      nd_hal_par_deinit(const nd_par_cfg *cfg);
nd_result nd_hal_par_write(const nd_par_cfg *cfg,
                           const nd_u8 *data, nd_u32 octets);

/* =====================================================================
 * Optional hooks
 * ===================================================================== */
/*
 * Ports that provide none of these still work; the library falls back to
 * portable behaviour. They exist so a capable platform is not held to the
 * speed of the least capable one.
 */

#ifdef ND_HAL_HAS_DMA
/*
 * Start an asynchronous transfer and return immediately. The caller must not
 * touch `data` until nd_hal_dma_busy() reports false, so the buffer has to
 * outlive the call - never hand this a stack temporary.
 */
nd_result nd_hal_dma_write(const nd_spi_cfg *cfg,
                           const nd_u8 *data, nd_u32 octets);
nd_bool   nd_hal_dma_busy(void);
void      nd_hal_dma_wait(void);
#endif

#ifdef ND_HAL_HAS_PWM
/* Backlight dimming. Duty is 0..255. Ports without PWM should treat any
 * non-zero duty as full on rather than failing. */
void nd_hal_pwm_write(nd_pin pin, nd_u8 duty);
#endif

#ifdef __cplusplus
}
#endif

#endif /* ND_HAL_H */
