/*
 * NiusDisplay - STM32F103C8 linker script.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Deliberately minimal, and written here rather than borrowed from a vendor
 * package so the port stays buildable with nothing but arm-none-eabi-gcc.
 */

MEMORY
{
  FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 64K
  RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 20K
}

/* The stack grows DOWN from the top of RAM, and its address is the first
   entry of the vector table -- the core loads it before executing anything,
   so getting it wrong faults before a single instruction of C runs. */
_estack = ORIGIN(RAM) + LENGTH(RAM);

ENTRY(Reset_Handler)

SECTIONS
{
  .isr_vector : {
    KEEP(*(.isr_vector))    /* KEEP, or --gc-sections discards the whole
                               vector table: nothing references it. */
  } > FLASH

  .text : {
    *(.text*)
    *(.rodata*)
    . = ALIGN(4);
  } > FLASH

  /* Where the initialised data lives in flash, for the startup copy. */
  _sidata = LOADADDR(.data);

  .data : {
    . = ALIGN(4);
    _sdata = .;
    *(.data*)
    . = ALIGN(4);
    _edata = .;
  } > RAM AT > FLASH

  .bss : {
    . = ALIGN(4);
    _sbss = .;
    *(.bss*)
    *(COMMON)
    . = ALIGN(4);
    _ebss = .;
  } > RAM

  /DISCARD/ : { *(.ARM.exidx*) }   /* no unwinding without C++ exceptions */
}
