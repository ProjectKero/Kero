# Kero for the Wii, built with devkitPPC and libogc. Not part of the
# matching build: configure.py/ninja never look here.
#
#   make            builds port/wii/build/boot.dol
#   make package    also lays out the Homebrew Channel folder in build/apps/kero

ifeq ($(strip $(DEVKITPRO)),)
DEVKITPRO := /opt/devkitpro
endif
DEVKITPPC ?= $(DEVKITPRO)/devkitPPC
LIBOGC := $(DEVKITPRO)/libogc

PREFIX := $(DEVKITPPC)/bin/powerpc-eabi-
CC := $(PREFIX)gcc
CXX := $(PREFIX)g++
OBJCOPY := $(PREFIX)objcopy
ELF2DOL := $(DEVKITPRO)/tools/bin/elf2dol

ROOT := ../..
# build-wii.bat/.sh pass the Python they found; elsewhere python3 will do.
PYTHON ?= python3
BUILD := build

.DEFAULT_GOAL := all

GAME_SOURCES := $(wildcard $(ROOT)/src/game/*.c) \
                $(shell find $(ROOT)/src/musyx -name '*.c') \
                $(filter-out %/zutil.c,$(wildcard $(ROOT)/src/thp/*.c $(ROOT)/src/zlib/*.c $(ROOT)/src/doom/*.c $(ROOT)/src/perlin/*.c))
SDK_SOURCES := $(wildcard $(ROOT)/src/dolphin/gx/*.c) $(ROOT)/src/dolphin/pad/Padclamp.c
PORT_SOURCES := $(addprefix $(ROOT)/port/src/,port_interp.c port_widescreen.c port_sort.c port_decal.c port_dtk.c port_misc.c port_64bit.c)
WII_SOURCES := $(wildcard src/*.c)

SOURCES := $(GAME_SOURCES) $(SDK_SOURCES) $(PORT_SOURCES) $(WII_SOURCES)
OBJECTS := $(patsubst $(abspath $(ROOT))/%.c,$(BUILD)/obj/%.o,$(abspath $(SOURCES)))

# Movies use Aurora's THP decoder, as the desktop build does. Aurora and fmt
# come from port/tools/setup_libs.py, in port/third_party.
THIRD_PARTY := $(ROOT)/port/third_party
AURORA_THP := $(addprefix $(THIRD_PARTY)/aurora/lib/dolphin/thp/,THPDec.cpp THPAudio.cpp)
OBJECTS += $(patsubst $(abspath $(ROOT))/%.cpp,$(BUILD)/obj/%.o,$(abspath $(AURORA_THP)))

MACHDEP := -mrvl -mcpu=750 -meabi -mhard-float -fno-asynchronous-unwind-tables -fno-unwind-tables
# Copies of up to 128 bytes (the render state's matrices, the 60fps blend's
# saved state) are written out inline instead of calling memcpy, which the
# game and the 60fps blend do hundreds of times a frame.
CFLAGS := $(MACHDEP) -O2 -mblock-move-inline-limit=128 -std=gnu11 -fpermissive -fno-strict-aliasing -fcommon -ffunction-sections -fdata-sections \
          -w -Werror=implicit-function-declaration -DKERO_PORT -DKERO_PORT_WII -DMUSY_TARGET=MUSY_TARGET_DOLPHIN \
          -Iinclude -iquote $(ROOT)/port/include -I$(ROOT)/port/src -idirafter $(ROOT)/include -idirafter $(ROOT)/src/dolphin/gx \
          -include include/kero_wii.h -MMD -MP
LDFLAGS := $(MACHDEP) -Wl,--gc-sections -Wl,-Map,$(BUILD)/kero.map -L$(LIBOGC)/lib/wii
LIBS := -ldi -lfat -lwiiuse -lbte -logc -lm

# The game's paired-single asm (CodeWarrior syntax) is rewritten for GCC by
# tools/psasm.py: each game file or header with asm blocks compiles from a
# rewritten copy in build/psasm. tools/psasm.py says which blocks keep the
# C versions and why (build/psasm/**/*.txt).
PS_DIR := $(BUILD)/psasm
PS_SOURCES := $(shell grep -l -E '\basm\b' $(ROOT)/src/game/*.c)
PS_HEADERS := $(shell grep -l -E '\basm\b' $(ROOT)/include/game/*.h $(ROOT)/include/dolphin/os/OSFastCast.h)
PS_GEN_HEADERS := $(patsubst $(ROOT)/include/%,$(PS_DIR)/include/%,$(PS_HEADERS))
PS_OBJECTS := $(patsubst $(ROOT)/src/game/%.c,$(BUILD)/obj/src/game/%.o,$(PS_SOURCES))
CFLAGS += -I$(PS_DIR)/include

$(PS_DIR)/include/%.h: $(ROOT)/include/%.h tools/psasm.py
	@mkdir -p $(dir $@)
	"$(PYTHON)" tools/psasm.py $< $@ --report $@.txt

$(PS_DIR)/src/game/%.c: $(ROOT)/src/game/%.c tools/psasm.py
	@mkdir -p $(dir $@)
	"$(PYTHON)" tools/psasm.py $< $@ --report $@.txt

$(PS_OBJECTS): $(BUILD)/obj/src/game/%.o: $(PS_DIR)/src/game/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -iquote $(ROOT)/src/game -c $< -o $@
	$(REPLACE_IN_GAME)

# A change here (REPLACED above all) rebuilds the objects.
$(OBJECTS): Makefile | $(PS_GEN_HEADERS)

# The port stands between the game and a few SDK calls and game functions (port_widescreen.c,
# src/wii_misc.c): the game's calls to each go to __wrap_<name>, which calls
# the SDK's as __real_<name>. sqrtf is replaced outright (src/wii_misc.c).
WRAPPED := GXSetProjection GXSetViewport GXSetViewportJitter GXSetScissor GXSetCopyClear GXSetDispCopySrc \
           GXSetDispCopyDst GXCopyDisp GXInit GXDrawDone THPVideoDecode sqrtf
# Cheaper visibility tests (src/wii_cull.c).
WRAPPED += SetGqr6AndCullCourseMesh ComputePointPlaneOutcode ClassifyAabbCorners ClassifyNodeWorldAabbCorners
# The paired-single skinning loop (src/wii_skin.c).
WRAPPED += SkinShapePrimitive
# The music reverb's hand-scheduled loop (src/wii_reverb.c).
WRAPPED += ReverbSTDCallback
# The course's geometry as display lists (src/wii_course_dl.c).
WRAPPED += DrawCourseMeshNodeSlot FreeCourseMesh
# Models' triangles and quads as display lists (src/wii_model_dl.c), which
# hear from the zone when a block goes.
WRAPPED += PortInterpZoneFree Z_Realloc
LDFLAGS += $(foreach name,$(WRAPPED),-Wl,--wrap=$(name))
# Game functions the port replaces outright, which --wrap can't do for
# calls from inside the function's own file: the game's copy is made weak,
# so the port's is the one every call reaches.
# The course mesh's view test (src/wii_cull.c).
REPLACED := CollectCourseMeshLeavesInFrustum
REPLACE_IN_GAME = $(if $(filter $(BUILD)/obj/src/%,$@),$(OBJCOPY) $(addprefix --weaken-symbol=,$(REPLACED)) $@)
# libogc's thread switch, so each thread keeps its own GQRs (src/wii_sys.c).
LDFLAGS += -Wl,--wrap=__PPCContextPrepareToJump

# wii_sys.c is the one file built against libogc's headers instead of the
# game's SDK headers (see src/wii_sys.h).
SYS_CFLAGS := $(MACHDEP) -DGEKKO -O2 -std=gnu11 -Wall -ffunction-sections -fdata-sections -I$(LIBOGC)/include -MMD -MP
$(BUILD)/obj/port/wii/src/wii_sys.o: src/wii_sys.c
	@mkdir -p $(dir $@)
	$(CC) $(SYS_CFLAGS) -c $< -o $@

# The game's main() becomes kero_main(); wii_main.c's main() calls it.
$(BUILD)/obj/src/game/main.o: CFLAGS += -Dmain=kero_main

all: $(BUILD)/boot.dol

$(BUILD)/boot.dol: $(BUILD)/kero.elf
	$(ELF2DOL) $< $@

$(BUILD)/kero.elf: $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $^ $(LIBS)

$(BUILD)/obj/%.o: $(ROOT)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@
	$(REPLACE_IN_GAME)

$(BUILD)/obj/port/third_party/aurora/%.o: $(THIRD_PARTY)/aurora/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(MACHDEP) -O2 -std=c++20 -fno-exceptions -fno-rtti -ffunction-sections -fdata-sections -DTARGET_PC \
		-DFMT_HEADER_ONLY -I$(THIRD_PARTY)/aurora/include -I$(THIRD_PARTY)/fmt/include -MMD -MP -c $< -o $@

$(THIRD_PARTY)/aurora/%.cpp:
	@echo "Aurora is missing: run port/build-wii.sh or port/build-wii.bat first" && false

package: $(BUILD)/boot.dol
	mkdir -p $(BUILD)/apps/kero
	cp $(BUILD)/boot.dol meta.xml icon.png $(BUILD)/apps/kero/

clean:
	rm -rf $(BUILD)

.PHONY: all package clean

-include $(OBJECTS:.o=.d)
