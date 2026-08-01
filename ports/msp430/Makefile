# NiusDisplay - MSP430 demo.
#
# Copyright 2026 dunknowcoding (NiusRobotLab)
# SPDX-License-Identifier: Apache-2.0
#
# MSP430 is a Tier 1 target through the maintained TI cores fork, so a real
# .ino works there. This port exists for the other half of the audience: no
# Arduino IDE, no core, just msp430-elf-gcc and a Makefile.
#
#   make        build demo.elf
#   make size   report flash and RAM
#   make clean

TOOLCHAIN ?= C:/embd_toolchains/msp430/msp430-gcc-9.3.1.11_win64
CC        := $(TOOLCHAIN)/bin/msp430-elf-gcc
SIZE      := $(TOOLCHAIN)/bin/msp430-elf-size
MCU       ?= msp430f5529

# TI ships the device headers and linker scripts SEPARATELY from the
# compiler. Without them the build fails at "msp430.h: No such file or
# directory", which reads as a broken install rather than a missing second
# download. Get msp430-gcc-support-files from TI and unpack it beside the
# toolchain.
SUPPORT ?= C:/embd_toolchains/msp430/msp430-gcc-support-files

ROOT := ../..
SRC  := $(ROOT)/src

# GCC needs somewhere to put intermediates. Under make on Windows TMP can
# resolve to C:\WINDOWS, which is not writable, and the failure reads
# "Cannot create temporary file in C:\WINDOWS\: Permission denied" -- which
# looks like a broken toolchain rather than an environment one. Pointing it at
# the build directory removes the question.
export TMPDIR := $(CURDIR)
export TMP    := $(CURDIR)
export TEMP   := $(CURDIR)

# -Os matters more here than on a 32-bit part: the F5529 has 128 KB of flash
# but many family members have 16 KB or less, and the graphics layer is the
# bulk of any build.
CFLAGS := -mmcu=$(MCU) -Os -std=c99 -Wall -Wextra \
          -I$(SUPPORT)/include \
          -I$(SRC)/core -I$(SRC)/compat -I$(SRC)/modules \
          -I$(SRC)/panels/color -I$(SRC)/panels/mono \
          -I$(SRC)/panels/led -I$(SRC)/panels/char -I$(SRC)/panels/epaper \
          -I$(SRC)/touch -I$(SRC)/ui \
          -ffunction-sections -fdata-sections \
          -DND_NIUSDUINO_MAIN

LDFLAGS := -mmcu=$(MCU) -L$(SUPPORT)/include -Wl,--gc-sections

# Unlike the SDCC port, this toolchain HAS --gc-sections, so listing a driver
# that goes unused costs nothing -- the linker removes it. The whole library
# can be handed over and the build stays honest about what it actually needs.
SOURCES := \
  demo.c \
  nd_hal_msp430.c \
  $(SRC)/compat/NiusDuino.c \
  $(wildcard $(SRC)/core/*.c) \
  $(wildcard $(SRC)/modules/*.c) \
  $(wildcard $(SRC)/panels/color/*.c) \
  $(wildcard $(SRC)/panels/mono/*.c) \
  $(wildcard $(SRC)/ui/*.c)

OBJECTS := $(notdir $(SOURCES:.c=.o))
VPATH   := $(sort $(dir $(SOURCES)))

.PHONY: all size clean
all: demo.elf

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

demo.elf: $(OBJECTS)
	$(CC) $(LDFLAGS) $(OBJECTS) -o $@

size: demo.elf
	@$(SIZE) demo.elf

clean:
	rm -f *.o *.elf
