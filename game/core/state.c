/*
 * core/state.c - storage for the game's non-RAM state and memory pointers.
 */
#include "core/mem.h"
#include "core/state.h"

struct ac3_state g_ac3;
u8 *g_mem_ram;
u8 *g_mem_scratch;
