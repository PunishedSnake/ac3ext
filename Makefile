# AC3ext - PS2 EE build.
#
#   make GEN_DIR=<project>/generated        build build/ac3ext.elf
#
# GEN_DIR holds psxrecomp's static output (overlays_static*.c), produced from
# your own discs with `aot_overlay_pipeline.py static` (see docs/BUILDING.md).
# Requires PS2DEV/PS2SDK from the ps2dev toolchain.

ifndef PS2SDK
$(error PS2SDK is not set; install the ps2dev toolchain and export PS2DEV/PS2SDK)
endif

GEN_DIR   ?= build/generated
PSXRECOMP ?= third_party/psxrecomp
BUILD     ?= build
EE_BIN     = $(BUILD)/ac3ext.elf

RT_SRCS  = $(wildcard runtime/src/*.c)
GEN_SRCS = $(wildcard $(GEN_DIR)/overlays_static*.c)
ifeq ($(GEN_SRCS),)
$(error no generated code in $(GEN_DIR); run the static AOT pipeline first)
endif

NAT_SRCS = $(filter-out runtime/native/native_check.c,$(wildcard runtime/native/*.c))
RT_ASMS  = $(wildcard runtime/src/*.S)
RT_OBJS  = $(patsubst runtime/src/%.c,$(BUILD)/rt/%.o,$(RT_SRCS)) $(patsubst runtime/src/%.S,$(BUILD)/rt/%.o,$(RT_ASMS))
GEN_OBJS = $(patsubst $(GEN_DIR)/%.c,$(BUILD)/gen/%.o,$(GEN_SRCS))
NAT_OBJS = $(patsubst runtime/native/%.c,$(BUILD)/nat/%.o,$(NAT_SRCS))
EE_OBJS  = $(RT_OBJS) $(NAT_OBJS) $(GEN_OBJS)

EE_INCS   = -Iruntime/include -I$(PSXRECOMP)/runtime/include -I$(PSXRECOMP)/recompiler/build -I$(GSKIT)/include
GSKIT    ?= $(PS2DEV)/gsKit
EE_LDFLAGS = -L$(GSKIT)/lib
EE_LIBS   = -lgskit -ldmakit -ldma -laudsrv -lpad -lpatches -lfileXio
EE_CFLAGS = -DPSX_NO_DEBUG_TOOLS -ffixed-s7 -ffixed-s6 -ffixed-s5   # s7 edge budget, s6/s5 RAM + code watch (ac3_fast.h)

# Build switches (0/1): HOST_BOOT = also look for game files on PCSX2 host:,
# SIO_LOG = mirror logs to the EE serial port (PCSX2 EE console / SIO cable),
# TRACE = periodic PC samples from the dispatch loop.
HOST_BOOT ?= 1
SIO_LOG   ?= 1
TRACE     ?= 0
PROF_PC   ?= 0
PROF_DETAIL ?= 0
ifeq ($(HOST_BOOT),1)
EE_CFLAGS += -DAC3_HOST_BOOT
endif
ifeq ($(SIO_LOG),1)
EE_CFLAGS += -DAC3_SIO_LOG
endif
ifeq ($(PROF_DETAIL),1)
EE_CFLAGS += -DAC3_PROF_DETAIL
endif
ifeq ($(PROF_PC),1)
EE_CFLAGS += -DAC3_PROF_PC
endif
ifeq ($(TRACE),1)
EE_CFLAGS += -DAC3_TRACE
endif
EE_DBGINFOFLAGS =

all: $(EE_BIN)
	$(EE_TOOL_PREFIX)size $(EE_BIN)

# Generated code: no warnings (machine output), same optimisation level.
# Generated functions take the guest CPU as `CPUState* cpu`; marking it __restrict
# lets GCC keep guest registers in host registers across guest RAM stores. The
# dispatcher reports each gate-validated function to main.c's front cache. MULT/MULTU
# go through ac3_fast.h (GCC otherwise calls __muldi3 for some of them on the EE).
# Native overrides (runtime/native/overrides.txt) are swapped in afterwards.
$(BUILD)/gensrc/%.c: $(GEN_DIR)/%.c Makefile runtime/native/overrides.txt tools/native_overrides.py
	@mkdir -p $(dir $@)
	sed -e 's/(CPUState\* cpu)/(CPUState* __restrict cpu)/' \
	    -e 's/^    v->fn(cpu);$$/    ac3_dispatch_note(addr, v->fn); v->fn(cpu);/' \
	    -e 's/(int64_t)(int32_t)\(cpu->gpr\[[0-9]*\]\) \* (int64_t)(int32_t)\(cpu->gpr\[[0-9]*\]\)/AC3_MULT(\1, \2)/' \
	    -e 's/(uint64_t)\(cpu->gpr\[[0-9]*\]\) \* (uint64_t)\(cpu->gpr\[[0-9]*\]\)/AC3_MULTU(\1, \2)/' $< | python3 tools/native_overrides.py runtime/native/overrides.txt > $@.tmp
	mv $@.tmp $@

$(BUILD)/gen/%.o: $(BUILD)/gensrc/%.c runtime/include/ac3_fast.h Makefile
	$(DIR_GUARD)
	$(EE_CC) $(EE_CFLAGS) -w $(EE_INCS) -I$(GEN_DIR) -include ac3_fast.h -c $< -o $@

# Native replacements for game functions (see runtime/native/native.h).
$(BUILD)/nat/%.o: runtime/native/%.c runtime/native/native.h runtime/include/ac3_fast.h Makefile
	$(DIR_GUARD)
	$(EE_CC) $(EE_CFLAGS) $(EE_INCS) -include ac3_fast.h -c $< -o $@

$(BUILD)/rt/%.o: runtime/src/%.S
	$(DIR_GUARD)
	$(EE_CC) -DPS2SDK_IRX=$(PS2SDK)/iop/irx -c $< -o $@

$(BUILD)/rt/%.o: runtime/src/%.c runtime/include/ac3rt.h Makefile
	$(DIR_GUARD)
	$(EE_CC) $(EE_CFLAGS) $(EE_INCS) -c $< -o $@

clean:
	rm -rf $(BUILD)/rt $(BUILD)/nat $(BUILD)/gen $(BUILD)/gensrc $(EE_BIN)

.PHONY: all clean

include $(PS2SDK)/samples/Makefile.pref
include $(PS2SDK)/samples/Makefile.eeglobal
.SECONDARY: $(patsubst $(GEN_DIR)/%.c,$(BUILD)/gensrc/%.c,$(GEN_SRCS))
