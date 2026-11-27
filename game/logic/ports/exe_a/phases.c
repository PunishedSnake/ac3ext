/*
 * ports/exe_a/phases.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_a/phases.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DEMO_RECORDS (0x800B0BD0u)

#define K_LOAD_STATE (0x800BCBE0u)

#define K_RECORDS_LOADED (0x800357B4u)

#define K_STRM (0x800BCBACu)

#define K_REQ (0x800BCBBCu)

/* 8002B59C */
u32 stream_played(void)
{
    
    return mem_r32(mem_r32(K_STRM) + 0x40);
}

/* 8002CAE4 */
u32 stream_played_of(u32 id)
{
    
    GUEST_FRAME(f, 24);
    const u32 q = mem_r32(K_REQ);
    if (mem_r32(q + 0x174) != id) return 0xFFFFFFFFu;
    if (!(mem_r32s(q) < mem_r32s(q + 4))) return 0xFFFFFFFFu;
    if (mem_r32(q + 0x148)) return 0xFFFFFFFFu;
    if ((kcd_stream_flags() & 0x81000000u) != 0x81000000u) return 0xFFFFFFFFu;
    return stream_played();
}

/* 800361BC */
u32 demo_request_replay(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 list = mem_r32(G_EXIT) + 96;
    mem_w32(list, ((u32)(((s32)(mem_r16s(K_DEMO_RECORDS + 4 * mem_r8(mem_r32(G_SCENE) + 934)))))));
    const u32 at = mem_alloc(records_size(list, 1));
    mem_w32(mem_r32(K_LOAD_STATE) + 8, 1);
    request_records(mem_r32(G_EXIT) + 96, 1, at, K_RECORDS_LOADED);
    loading_frame();
    return 0x04000000u;
}

/* 8003623C */
u32 demo_start_replay(void)
{
    
    GUEST_FRAME(f, 24);
    loading_frame();
    const u32 dir = ld_relocate_dir(mem_r32(mem_r32(G_EXIT) + 96));
    recorder_attach(ld_relocate_dir(mem_r32(dir)));
    const u32 w = mem_r32(G_WORLD);
    mem_w32(w + 4, 128);
    mem_w32(w + 8, 0);
    return phase_change(0, 0);
}
