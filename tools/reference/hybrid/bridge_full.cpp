// Host bridge for the all-C game: AC3ext's game/ runs every game function;
// upstream AC3-decomp provides only the PS1 machine model (GPU, SPU, CD,
// MDEC, pads, cards: the PsyQ-level services in hw_bridge.inc), its GTE, and
// guest memory outside RAM. Used to check the C game against upstream's own
// game code (ac3ref) field by field.
#include "machine/machine.hpp"
#include "sim/gte.hpp"
#include "sim/memory.hpp"

extern "C" {
#include "ac3/types.h"
}

namespace {
ac3::machine::Machine *g_machine;
ac3::sim::Gte *g_gte;
ac3::sim::Memory *g_memory;
}

void full_attach(ac3::machine::Machine *machine, ac3::sim::Gte *gte, ac3::sim::Memory *memory)
{
    g_machine = machine;
    g_gte = gte;
    g_memory = memory;
}

extern "C" {
struct gte_exact { float sx, sy, vz, vx, vy; bool ok; } g_gte_exact_fifo[3];

#ifndef AC3_OWN_GTE   /* else game/platform/gte.c */
u32  gte_mfc2(u32 reg)            { return g_gte->mfc2(reg); }
void gte_mtc2(u32 reg, u32 value) { g_gte->mtc2(reg, value); }
u32  gte_cfc2(u32 reg)            { return g_gte->cfc2(reg); }
void gte_ctc2(u32 reg, u32 value) { g_gte->ctc2(reg, value); }
void gte_op(u32 command)          { g_gte->op(command); }
#endif

u32 mem_slow_read(u32 addr, u32 size)
{
    return size == 4 ? g_memory->r32(addr) : size == 2 ? g_memory->r16(addr) : g_memory->r8(addr);
}
void mem_slow_write(u32 addr, u32 value, u32 size)
{
    if (size == 4) g_memory->w32(addr, value);
    else if (size == 2) g_memory->w16(addr, value);
    else g_memory->w8(addr, value);
}
void mem_extend(void) { g_memory->extend(); }

#include "hw_bridge.inc"
}
