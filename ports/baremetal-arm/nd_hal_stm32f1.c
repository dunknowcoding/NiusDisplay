/*
 * NiusDisplay - bare-metal Cortex-M port (STM32F103, arm-none-eabi-gcc).
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Targets the STM32F103 "Blue Pill" because it is the cheapest 32-bit board in
 * wide circulation, with SPI1 and SysTick.
 *
 * NO VENDOR HEADERS. The registers this port touches are declared here
 * directly rather than pulling in CMSIS or the ST HAL. That is deliberate: it
 * keeps the port self-contained and compilable with nothing but
 * arm-none-eabi-gcc, which is the whole claim being made. A real project that
 * already uses CMSIS should of course use it; the point here is that the
 * porting seam does not require anything.
 *
 * This is the first port with enough RAM (20 KB) to make ND_RENDER_PAGE
 * genuinely useful -- still nowhere near a 115 KB colour framebuffer, but
 * ample for a banded monochrome panel.
 */

#include "../../src/core/nd_hal.h"

/* --- register definitions ---------------------------------------------- */
/*
 * Only what this port actually uses. Declaring the full peripheral map would
 * be a vendor header by another name, and a wrong offset in an unused
 * register is a trap for whoever extends this next.
 */
#define REG32(addr) (*(volatile nd_u32 *)(addr))

#define RCC_BASE    0x40021000UL
#define RCC_APB2ENR REG32(RCC_BASE + 0x18)
#define RCC_APB2_IOPA (1UL << 2)
#define RCC_APB2_IOPB (1UL << 3)
#define RCC_APB2_SPI1 (1UL << 12)

#define GPIOA_BASE  0x40010800UL
#define GPIOB_BASE  0x40010C00UL
#define GPIO_CRL(b) REG32((b) + 0x00)   /* pins 0..7   */
#define GPIO_CRH(b) REG32((b) + 0x04)   /* pins 8..15  */
#define GPIO_IDR(b) REG32((b) + 0x08)
#define GPIO_BSRR(b) REG32((b) + 0x10)  /* atomic set/reset */

#define SPI1_BASE   0x40013000UL
#define SPI_CR1(b)  REG32((b) + 0x00)
#define SPI_SR(b)   REG32((b) + 0x08)
#define SPI_DR(b)   REG32((b) + 0x0C)
#define SPI_SR_TXE  (1UL << 1)
#define SPI_SR_RXNE (1UL << 0)
#define SPI_SR_BSY  (1UL << 7)

#define SYSTICK_BASE 0xE000E010UL
#define STK_CTRL  REG32(SYSTICK_BASE + 0x00)
#define STK_LOAD  REG32(SYSTICK_BASE + 0x04)
#define STK_VAL   REG32(SYSTICK_BASE + 0x08)

#ifndef ND_STM32_HCLK_HZ
#define ND_STM32_HCLK_HZ 8000000UL      /* HSI, straight out of reset */
#endif

/* Flat pin numbering: 0..15 are PA0..PA15, 16..31 are PB0..PB15. */
#define PORT_BASE(p) ((p) < 16 ? GPIOA_BASE : GPIOB_BASE)
#define PIN_NUM(p)   ((p) & 15)

static volatile nd_u32 g_ticks;

/* =====================================================================
 * SysTick
 * ===================================================================== */

void nd_hal_systick_handler(void)
{
    g_ticks++;
}

static void systick_start(void)
{
    STK_LOAD = (ND_STM32_HCLK_HZ / 1000UL) - 1UL;
    STK_VAL = 0;
    /* Enable, use the processor clock, raise the interrupt. */
    STK_CTRL = 0x7;
}

/* =====================================================================
 * GPIO
 * ===================================================================== */

void nd_hal_gpio_config(nd_pin pin, nd_pin_mode mode)
{
    nd_u32 base, n, shift, cfg;
    volatile nd_u32 *cr;

    if (pin == ND_PIN_NONE) return;

    RCC_APB2ENR |= RCC_APB2_IOPA | RCC_APB2_IOPB;

    base = PORT_BASE(pin);
    n = PIN_NUM(pin);
    /*
     * The F1 splits pin configuration across two registers with four bits
     * each: CRL covers 0..7 and CRH covers 8..15. Indexing CRL with pin 12
     * writes into a completely unrelated pin's configuration -- and nothing
     * reports it.
     */
    cr = (n < 8) ? &GPIO_CRL(base) : &GPIO_CRH(base);
    shift = (n & 7) * 4;

    if (mode == ND_PIN_OUTPUT)          cfg = 0x3;  /* push-pull, 50 MHz */
    else if (mode == ND_PIN_INPUT_PULLUP) cfg = 0x8;  /* input with pull */
    else                                cfg = 0x4;  /* floating input   */

    *cr = (*cr & ~(0xFUL << shift)) | ((nd_u32)cfg << shift);

    /* On the F1 the pull DIRECTION for an input comes from ODR, which BSRR
       sets. Configuring 0x8 alone gives a pull-DOWN. */
    if (mode == ND_PIN_INPUT_PULLUP)
        GPIO_BSRR(base) = (1UL << n);
}

void nd_hal_gpio_write(nd_pin pin, nd_u8 level)
{
    nd_u32 n;
    if (pin == ND_PIN_NONE) return;
    n = PIN_NUM(pin);
    /*
     * BSRR is atomic: the low half sets and the high half resets, so no
     * read-modify-write and no chance of losing a concurrent change from an
     * interrupt. Writing ODR instead would be a genuine race on a bit-banged
     * bus shared with an ISR.
     */
    GPIO_BSRR(PORT_BASE(pin)) = level ? (1UL << n) : (1UL << (n + 16));
}

nd_u8 nd_hal_gpio_read(nd_pin pin)
{
    if (pin == ND_PIN_NONE) return 0;
    return (nd_u8)((GPIO_IDR(PORT_BASE(pin)) >> PIN_NUM(pin)) & 1UL);
}

/* =====================================================================
 * Timing
 * ===================================================================== */

void nd_hal_delay_us(nd_u16 us)
{
    /*
     * A calibrated busy loop rather than a timer. Four cycles per iteration
     * is the observed cost of the loop body on a Cortex-M3 at -O2; it is
     * approximate by nature, which is fine because every display timing this
     * feeds is a MINIMUM.
     */
    volatile nd_u32 n = ((nd_u32)us * (ND_STM32_HCLK_HZ / 1000000UL)) / 4UL;
    while (n--) { /* spin */ }
}

void nd_hal_delay_ms(nd_u16 ms)
{
    /*
     * Uses SysTick rather than counting delay_us calls, so it stays accurate
     * regardless of interrupt load. The 8051 and PIC ports cannot do this and
     * say so; here there is a real timer, so it is used.
     */
    nd_u32 start = g_ticks;
    while ((nd_u32)(g_ticks - start) < (nd_u32)ms) { /* wait */ }
}

nd_u32 nd_hal_millis(void) { return g_ticks; }

/* =====================================================================
 * SPI1
 * ===================================================================== */

nd_result nd_hal_spi_init(const nd_spi_cfg *cfg)
{
    nd_u32 br, div;

    if (!cfg) return ND_ERR_PARAM;

    RCC_APB2ENR |= RCC_APB2_SPI1 | RCC_APB2_IOPA;

    /* PA5 SCK, PA6 MISO, PA7 MOSI: alternate-function push-pull for the two
       outputs, floating input for MISO. */
    GPIO_CRL(GPIOA_BASE) =
        (GPIO_CRL(GPIOA_BASE) & 0x000FFFFFUL) | 0xB4B00000UL;

    /*
     * The baud divider is a power of two from 2 to 256, encoded as its log.
     * Rounding DOWN would exceed the requested clock, which on a touch
     * controller specified to 2 MHz produces jitter that reads as a
     * calibration fault -- so the loop rounds up.
     */
    div = cfg->hz ? (ND_STM32_HCLK_HZ / cfg->hz) : 256UL;
    for (br = 0; br < 7 && (2UL << br) < div; br++) { /* find the divider */ }

    SPI_CR1(SPI1_BASE) =
        (1UL << 2)          /* master                */
      | (br << 3)           /* baud rate             */
      | (1UL << 8)          /* software slave select */
      | (1UL << 9)
      | (1UL << 6);         /* enable                */
    return ND_OK;
}

void nd_hal_spi_deinit(const nd_spi_cfg *cfg)
{
    (void)cfg;
    SPI_CR1(SPI1_BASE) &= ~(1UL << 6);
}

nd_result nd_hal_spi_write(const nd_spi_cfg *cfg, const nd_u8 *data, nd_u32 octets)
{
    nd_u32 i;
    (void)cfg;

    for (i = 0; i < octets; i++) {
        while (!(SPI_SR(SPI1_BASE) & SPI_SR_TXE)) { }
        SPI_DR(SPI1_BASE) = ND_OCTET_GET(data, i);
    }
    /* Drain before returning, or a caller dropping CS immediately truncates
       the last octet -- one corrupt pixel at the end of every window write. */
    while (SPI_SR(SPI1_BASE) & SPI_SR_BSY) { }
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
    (void)cfg;

    for (i = 0; i < octets; i++) {
        while (!(SPI_SR(SPI1_BASE) & SPI_SR_TXE)) { }
        SPI_DR(SPI1_BASE) = ND_OCTET_GET(tx, i);
        while (!(SPI_SR(SPI1_BASE) & SPI_SR_RXNE)) { }
        ND_OCTET_SET(rx, i, (nd_u8)SPI_DR(SPI1_BASE));
    }
    return ND_OK;
}

/* --- I2C and parallel: not wired on this board ------------------------- */

nd_result nd_hal_i2c_init(const nd_i2c_cfg *cfg) { (void)cfg; return ND_ERR_UNSUPPORTED; }
void      nd_hal_i2c_deinit(const nd_i2c_cfg *cfg) { (void)cfg; }
nd_result nd_hal_i2c_write(const nd_i2c_cfg *cfg, nd_u8 prefix,
                           const nd_u8 *data, nd_u32 octets)
{ (void)cfg; (void)prefix; (void)data; (void)octets; return ND_ERR_UNSUPPORTED; }
nd_result nd_hal_i2c_read(const nd_i2c_cfg *cfg, nd_u8 *data, nd_u32 octets)
{ (void)cfg; (void)data; (void)octets; return ND_ERR_UNSUPPORTED; }

nd_result nd_hal_par_init(const nd_par_cfg *cfg) { (void)cfg; return ND_ERR_UNSUPPORTED; }
void      nd_hal_par_deinit(const nd_par_cfg *cfg) { (void)cfg; }
nd_result nd_hal_par_write(const nd_par_cfg *cfg, const nd_u8 *data, nd_u32 octets)
{ (void)cfg; (void)data; (void)octets; return ND_ERR_UNSUPPORTED; }

/* =====================================================================
 * Reset vector and startup
 * ===================================================================== */
/*
 * A minimal startup, because pulling in a vendor one would defeat the purpose
 * of a self-contained port. It does the three things a C program needs before
 * main: copy initialised data to RAM, zero bss, and set up the stack -- the
 * last handled by the vector table's first entry.
 */

extern nd_u32 _sidata, _sdata, _edata, _sbss, _ebss, _estack;

void nd_duino_setup(void);
void nd_duino_loop(void);

void Reset_Handler(void)
{
    nd_u32 *src = &_sidata, *dst = &_sdata;

    while (dst < &_edata) *dst++ = *src++;
    for (dst = &_sbss; dst < &_ebss; ) *dst++ = 0;

    systick_start();

    nd_duino_setup();
    for (;;) nd_duino_loop();
}

static void Default_Handler(void) { for (;;) { } }

__attribute__((section(".isr_vector"), used))
static void (*const vector_table[])(void) = {
    (void (*)(void))&_estack,
    Reset_Handler,
    Default_Handler,        /* NMI          */
    Default_Handler,        /* HardFault    */
    Default_Handler, Default_Handler, Default_Handler, Default_Handler,
    0, 0, 0, 0,
    Default_Handler,        /* SVCall       */
    Default_Handler, 0,
    Default_Handler,        /* PendSV       */
    nd_hal_systick_handler  /* SysTick      */
};
