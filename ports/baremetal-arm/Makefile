# NiusDisplay - bare-metal Cortex-M (STM32F103) demo.
#
# Copyright 2026 dunknowcoding (NiusRobotLab)
# SPDX-License-Identifier: Apache-2.0
#
# No CMSIS, no vendor HAL, no RTOS: arm-none-eabi-gcc and a linker script.
# That is the claim being demonstrated -- the porting seam requires nothing.
#
#   make        build demo.elf and demo.bin
#   make size
#   make clean

CC   := arm-none-eabi-gcc
OBJCOPY := arm-none-eabi-objcopy
SIZE := arm-none-eabi-size

ROOT := ../..
SRC  := $(ROOT)/src

export TMPDIR := $(CURDIR)
export TMP    := $(CURDIR)
export TEMP   := $(CURDIR)

ARCH := -mcpu=cortex-m3 -mthumb

CFLAGS := $(ARCH) -Os -std=c99 -Wall -Wextra \
          -ffreestanding -ffunction-sections -fdata-sections \
          -I$(SRC)/core -I$(SRC)/compat -I$(SRC)/modules \
          -I$(SRC)/panels/color -I$(SRC)/panels/mono \
          -I$(SRC)/panels/led -I$(SRC)/panels/char -I$(SRC)/panels/epaper \
          -I$(SRC)/touch -I$(SRC)/ui

# No ND_NIUSDUINO_MAIN here: this port supplies its own entry point, because a
# bare-metal target has to copy .data and zero .bss before any C runs. The
# shim exposes nd_duino_setup/nd_duino_loop for exactly this case.
LDFLAGS := $(ARCH) -nostdlib -T stm32f103.ld -Wl,--gc-sections -Wl,-Map=demo.map

# arm-none-eabi-gcc HAS --gc-sections, so the whole library can be offered and
# the linker removes what the demo never calls -- the same reason the MSP430
# port is a sixth the size of the 8051 one.
SOURCES := \
  demo.c \
  nd_hal_stm32f1.c \
  $(SRC)/compat/NiusDuino.c \
  $(wildcard $(SRC)/core/*.c) \
  $(wildcard $(SRC)/modules/*.c) \
  $(wildcard $(SRC)/panels/color/*.c) \
  $(wildcard $(SRC)/panels/mono/*.c) \
  $(wildcard $(SRC)/ui/*.c)

OBJECTS := $(notdir $(SOURCES:.c=.o))
VPATH   := $(sort $(dir $(SOURCES)))

.PHONY: all size clean
all: demo.bin

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

demo.elf: $(OBJECTS) stm32f103.ld
	$(CC) $(LDFLAGS) $(OBJECTS) -o $@

demo.bin: demo.elf
	$(OBJCOPY) -O binary $< $@

size: demo.elf
	@$(SIZE) demo.elf

clean:
	rm -f *.o *.elf *.bin *.map
