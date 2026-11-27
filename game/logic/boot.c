/*
 * boot.c - translated from upstream AC3-decomp engine/sim/game/boot.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_BSS_START (0x800BCE40u)

#define K_BSS_END (0x800CBFE8u)

#define K_STACK_TOP_WORD (0x800257DCu)

#define K_CRT0_RETURN (0x800257D4u)

/* load_exe: the loader is boot_load_executable() (flow/boot.c). */

