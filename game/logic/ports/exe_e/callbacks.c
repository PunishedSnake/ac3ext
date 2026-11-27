/*
 * ports/exe_e/callbacks.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/callbacks.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 8009B6AC */
u32 overlay_record_done(void)
{
    
    mem_w32(0x800BD0C8u, 0);
    return 0;
}

/* 8009B904 */
u32 scene_record_done(void)
{
    
    const u32 scene = mem_r32(G_SCENE);
    mem_w32(scene + 68, 0);
    return scene;
}

/* 80094380 */
void scenery_fire_trigger(s32 age)
{
    
    GUEST_FRAME(frame, 24);
    if (age == 500) scenery_fires(0);
}
