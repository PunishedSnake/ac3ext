/*
 * ports/o134/resource_loading.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/resource_loading.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_ULZ_MAGIC (0x1A7A6C55u)
#define K_TEXTURE_SCRATCH_SIZE (0x10000u)

#define K_FLOW (0x800DD910u)
#define K_REQUIRED_DISC (0x800DD8D4u)

/* 800DA520 */
u32 o1_flow_disc_check(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 flow = mem_r32(K_FLOW);
    const u32 required = mem_r8(K_REQUIRED_DISC + mem_r32(flow + 8));
    const s32 disc = disc_number_for(required);
    if (disc == 0) { mem_w32(flow, 1); return 0; }
    if (required == 3 || disc == 3) { mem_w32(flow, 0); return 2; }
    if (disc == 4 || disc == -1) {
        if (required == 1) mem_w32(flow, mem_r32(flow + 4) ? 4 : 2);
        const u32 current = mem_r32(K_FLOW), index = mem_r32(current + 8);
        if (mem_r8(K_REQUIRED_DISC + index) == 2) mem_w32(current, mem_r32(current + 4) ? 5 : 3);
    } else if (disc == 1) {
        if (required == 1) { mem_w32(flow, 6); return 2; }
        mem_w32(flow, mem_r32(flow + 4) ? 5 : 3);
    } else if (disc == 2) {
        if (required == 2) { mem_w32(flow, 6); return 2; }
        mem_w32(flow, mem_r32(flow + 4) ? 4 : 2);
    } else {
        return 0;
    }
    kcd_open_drive();
    return 1;
}
