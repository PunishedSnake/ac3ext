/*
 * address_table.c - translated from upstream AC3-decomp engine/sim/game/address_table.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

bool call_address(u32 fn, u32 a0, u32 a1, u32 a2, u32 a3, u32* out)
{
    u32 r[34] = {};
    r[4] = a0;
    r[5] = a1;
    r[6] = a2;
    r[7] = a3;
    r[28] = 0x800BCB74u;
    r[29] = g_ac3.sp;
    g_engine_miss = false;
    const u32 v = call_engine(fn, r);
    if (g_engine_miss) return false;
    (*out) = v;
    return true;
}

u32 call_by_address(u32 fn, const char* what, u32 a0, u32 a1, u32 a2, u32 a3)
{
    u32 v = 0;
    if (!call_address(fn, a0, a1, a2, a3, &(v))) unported(fn, what);
    return v;
}

u32 call_engine(u32 fn, u32* r)
{
    u32 out = 0;
    g_port_regs.mask = 0;
    if (port_call(fn, r, &(out))) {
        for (u32 n = 0; g_port_regs.mask; ++n, g_port_regs.mask >>= 1)
            if (g_port_regs.mask & 1u) r[n] = g_port_regs.value[n];
        return out;
    }
    g_engine_miss = true;
    g_engine_miss_fn = fn;
    return 0;
}
