# NiusDisplay - 8051 (SDCC) demo.
#
# Copyright 2026 dunknowcoding (NiusRobotLab)
# SPDX-License-Identifier: Apache-2.0
#
# Tier 3: SDCC has no C++ compiler, so there is no .ino here and no Arduino
# IDE involved. The library sources are plain C99 and build directly.
#
#   make        build demo.ihx
#   make size   report code and RAM usage
#   make clean

CC      := sdcc
MCU     := -mmcs51
ROOT    := ../..
SRC     := $(ROOT)/src

# Two flags here are load-bearing, and both were established by the link
# failing rather than by reading documentation.
#
# --model-large moves data to external RAM. Without it everything lands in the
# 128 bytes of internal RAM and the link fails immediately.
#
# --stack-auto is the one that actually matters, and it is easy to miss. SDCC
# defaults to STATIC OVERLAY allocation: each function's locals get a fixed
# address in internal RAM rather than a stack frame. Summed across the
# graphics layer that came to 334 bytes in nd_gfx.c alone, against 128
# available, and the linker says only:
#
#   ?ASlink-Error-Could not get 334 consecutive bytes in internal RAM for DSEG
#
# --stack-auto makes functions reentrant so locals live on the stack, which in
# the large model is external RAM. It must be a COMPILE flag: passing it only
# at link time changes nothing, because the storage class is decided when each
# translation unit is compiled.
CFLAGS  := $(MCU) --model-large --stack-auto --std-c99 \
           -I$(SRC)/core -I$(SRC)/compat -I$(SRC)/modules \
           -I$(SRC)/panels/color -I$(SRC)/panels/mono \
           -I$(SRC)/panels/led -I$(SRC)/panels/char -I$(SRC)/panels/epaper \
           -I$(SRC)/touch -I$(SRC)/ui \
           -DND_NIUSDUINO_MAIN

# Only what the demo actually uses. Listing every driver would blow past the
# 64 KB code space for no benefit -- on Arduino the linker's --gc-sections
# does this automatically, but SDCC has no equivalent, so the source list IS
# the mechanism.
SOURCES := \
  demo.c \
  nd_hal_8051.c \
  $(SRC)/compat/NiusDuino.c \
  $(SRC)/core/nd_bus.c \
  $(SRC)/core/nd_panel.c \
  $(SRC)/core/nd_color.c \
  $(SRC)/core/nd_gfx.c \
  $(SRC)/core/nd_text.c \
  $(SRC)/core/nd_font5x7.c \
  $(SRC)/panels/color/nd_st77xx.c \
  $(SRC)/panels/color/nd_st7789.c

RELS := $(notdir $(SOURCES:.c=.rel))

.PHONY: all size clean
all: demo.ihx

%.rel: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# SDCC has no VPATH-friendly pattern for sources spread across directories,
# so each is compiled explicitly into the current directory.
$(RELS):
	@for f in $(SOURCES); do \
	  echo "  CC $$f"; \
	  $(CC) $(CFLAGS) -c $$f -o $$(basename $${f%.c}).rel || exit 1; \
	done

demo.ihx: $(RELS)
	$(CC) $(CFLAGS) $(RELS) -o demo.ihx

size: demo.ihx
	@echo "--- code and RAM ---"
	@grep -E "CODE|IRAM|XRAM" demo.mem 2>/dev/null || \
	  echo "(build first: make)"

clean:
	rm -f *.rel *.rst *.sym *.lst *.asm *.ihx *.lk *.map *.mem
