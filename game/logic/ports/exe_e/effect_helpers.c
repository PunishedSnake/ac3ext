/*
 * ports/exe_e/effect_helpers.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/effect_helpers.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 800965D4 */
u32 screen_outcode(u32 point)
{
    
    const s32 x = mem_r16s(point), y = mem_r16s(point + 2);
    return (x < -160 ? 1u : x > 160 ? 2u : 0u) |
           (y < -120 ? 4u : y > 120 ? 8u : 0u);
}

/* 8009211C */
u32 effect_interpolate(u32 from, u32 to, u32 result, u32 level)
{
    
    gte_mtc2(8, level);
    for (u32 i = 0; i < 3; ++i) gte_mtc2(9 + i, mem_r32(from + 4 * i));
    const u32 y = mem_r32(to + 4), z = mem_r32(to + 8), x = mem_r32(to);
    gte_ctc2(21, x);
    gte_ctc2(22, y);
    gte_ctc2(23, z);
    gte_op(0x980011u);
    for (u32 i = 0; i < 3; ++i) mem_w32(result + 4 * i, gte_mfc2(25 + i));
    return y;
}

/* 80092AB8 */
u32 transient_particles_clear(void)
{
    
    const u32 kEffectsPointer = 0x800BCF90u;
    const u32 effects = mem_r32(kEffectsPointer);
    const u32 kBusy = 1536, kTransient = 4236;
    for (u32 bank = 0; bank < 3; ++bank) {
        const u32 released = mem_r32(effects + kTransient + 4 * bank);
        const u32 busy = mem_r32(effects + kBusy + 4 * bank);
        mem_w32(effects + kTransient + 4 * bank, 0);
        mem_w32(effects + kBusy + 4 * bank, busy & ~released);
    }
    const u32 current = mem_r32(kEffectsPointer);
    mem_w32(current + 13248, 0);
    mem_w32(current + 14692, 0);
    mem_w32(current + 15144, 0);
    return current;
}

/* 80092B04 */
u32 transient_particle_alloc(void)
{
    
    const u32 effects = mem_r32(0x800BCF90u);
    const u32 kBusy = 1536, kTransient = 4236, kRecords = 1548;
    for (u32 bank = 0; bank < 3; ++bank) {
        const u32 busy = mem_r32(effects + kBusy + 4 * bank);
        if (busy == 0xFFFFFFFFu) continue;
        u32 bit = 1, index = 0;
        while (busy & bit) { bit <<= 1; ++index; }
        const u32 pending = mem_r32(effects + kTransient + 4 * bank);
        mem_w32(effects + kBusy + 4 * bank, busy | bit);
        mem_w32(effects + kTransient + 4 * bank, pending | bit);
        return effects + kRecords + 896 * bank + 28 * index;
    }
    return 0;
}
