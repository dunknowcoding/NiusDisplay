# NiusDisplay - TI C2000 (cl2000) demo.
#
# Copyright 2026 dunknowcoding (NiusRobotLab)
# SPDX-License-Identifier: Apache-2.0
#
# Compile only. Linking a C2000 image needs a device-specific command file and
# the TI runtime for the exact part, neither of which ships with the compiler,
# so this target stops at objects rather than pretending to produce something
# flashable. Drop the objects into a CCS project with your board's .cmd file.
#
#   make        compile all objects
#   make clean

CL   ?= $(EMBD_TOOLCHAINS)/c2000/25.11.1.LTS/ti-cgt-c2000_25.11.1.LTS
CC   := $(CL)/bin/cl2000.exe

ROOT := ../..
SRC  := $(ROOT)/src

export TMPDIR := $(CURDIR)
export TMP    := $(CURDIR)
export TEMP   := $(CURDIR)

CFLAGS := -v28 -O2 \
          --include_path=$(CL)/include \
          --include_path=$(SRC)/core --include_path=$(SRC)/compat \
          --include_path=$(SRC)/modules \
          --include_path=$(SRC)/panels/color --include_path=$(SRC)/panels/mono \
          --include_path=$(SRC)/panels/led --include_path=$(SRC)/panels/char \
          --include_path=$(SRC)/panels/epaper \
          --include_path=$(SRC)/touch --include_path=$(SRC)/ui

SOURCES := \
  demo.c \
  nd_hal_c2000.c \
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
all:
	@for f in $(SOURCES); do \
	  echo "  CC $$f"; \
	  $(CC) $(CFLAGS) -c $$f || exit 1; \
	done
	@echo "compiled $$(ls *.obj | wc -l) objects"

clean:
	rm -f *.obj *.asm *.temp
