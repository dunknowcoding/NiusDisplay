# NiusDisplay - PIC18 (Microchip XC8) demo.
#
# Copyright 2026 dunknowcoding (NiusRobotLab)
# SPDX-License-Identifier: Apache-2.0
#
# Tier 3. XC8 has no C++ compiler at all -- verified by running it -- so there
# is no .ino here and never can be. This is C that reads like a sketch.
#
#   make         build demo.hex
#   make clean

XC8    ?= $(EMBD_TOOLCHAINS)/pic/xc8/v3.00/bin/xc8-cc.exe
MCU    ?= 18F4520

ROOT := ../..
SRC  := $(ROOT)/src

export TMPDIR := $(CURDIR)
export TMP    := $(CURDIR)
export TEMP   := $(CURDIR)

CFLAGS := -mcpu=$(MCU) -O2 -std=c99 \
          -I$(SRC)/core -I$(SRC)/compat -I$(SRC)/modules \
          -I$(SRC)/panels/color -I$(SRC)/panels/mono \
          -I$(SRC)/panels/led -I$(SRC)/panels/char -I$(SRC)/panels/epaper \
          -I$(SRC)/touch -I$(SRC)/ui \
          -DND_NIUSDUINO_MAIN

# Like SDCC and unlike GCC, XC8 has no --gc-sections, so this list IS the
# dead-code eliminator. On a part with 32 KB of program memory, adding a
# driver the demo never calls is not free.
SOURCES := \
  demo.c \
  nd_hal_pic.c \
  $(SRC)/compat/NiusDuino.c \
  $(SRC)/core/nd_bus.c \
  $(SRC)/core/nd_panel.c \
  $(SRC)/core/nd_color.c \
  $(SRC)/core/nd_gfx.c \
  $(SRC)/core/nd_text.c \
  $(SRC)/core/nd_font5x7.c \
  $(SRC)/panels/color/nd_st77xx.c \
  $(SRC)/panels/color/nd_st7789.c

.PHONY: all clean
all: demo.hex

# XC8 compiles and links in one invocation; separate .o files buy nothing and
# its intermediate format is version-locked anyway.
demo.hex: $(SOURCES)
	$(XC8) $(CFLAGS) $(SOURCES) -o demo.hex

clean:
	rm -f *.hex *.o *.p1 *.d *.cmf *.sdb *.elf *.lst *.hxl *.s *.sym startup.*
	# XC8 creates temp directories wherever TMPDIR points, and TMPDIR is
	# pinned here so GCC can write at all on Windows. They must go too.
	rm -rf xcAs* xcDr*
