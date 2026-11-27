/*
 * ports/o2_a/frontend_dispatch.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/frontend_dispatch.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MENU (0x80112DC4u)
#define K_VIEW (0x800BCE48u)
#define K_DIALOG (0x80112DDCu)

#define K_SUBSTATE (134)
#define K_BACKDROP_TICK (80)

static u32 callback(u32 table)
{
    return mem_r32(table + 4u * ((u32)(mem_r16s(mem_r32(K_MENU) + K_SUBSTATE))));
}

/* 800CDAF4 */
u32 o2_hangar_backdrop_fade(void)
{
    
    const u32 colours[] = {143, 135, 83};
    for (u32 channel = 0; channel < 3; ++channel) {
        const u32 product = mem_r32(mem_r32(K_MENU) + K_BACKDROP_TICK) * colours[channel];
        mem_w8(mem_r32(K_VIEW) + 16 + channel, ((s32)(product)) / 32);
    }
    const u32 view = mem_r32(K_VIEW);
    mem_w32(view, mem_r32(view) | 8);
    const u32 menu = mem_r32(K_MENU), next = mem_r32(menu + K_BACKDROP_TICK) + 1;
    mem_w32(menu + K_BACKDROP_TICK, next);
    if (((s32)(next)) < 33) return 0;
    mem_w32(menu + K_BACKDROP_TICK, 0);
    return 1;
}

/* 800D1214 */
u32 o2_brief_setup_dispatch(u32 first, u32 second)
{
    
    GUEST_FRAME(frame, 24);
    return call_guest(callback(0x8010BA98u), first, second);
}

/* 800D1258 */
u32 o2_brief_disc_dispatch(u32 first, u32 second)
{
    
    GUEST_FRAME(frame, 24);
    return call_guest(callback(0x8010B9F0u), first, second);
}

/* 800D129C */
u32 o2_brief_resume_dispatch(u32 first, u32 second)
{
    
    GUEST_FRAME(frame, 24);
    return call_guest(callback(0x8010BA08u), first, second);
}

/* 800DCBE0 */
void o2_dialog_save_dispatch(u32 first, u32 second)
{
    
    GUEST_FRAME(frame, 24);
    call_guest(callback(0x8010B358u), first, second);
    if (mem_r16s(mem_r32(K_MENU) + 132) != 7) return;
    o2_group_set(1, 0);
    const u32 menu = mem_r32(K_MENU);
    const u32 dialog = mem_r32(K_DIALOG);
    mem_w16(menu + 132, 0);
    mem_w8(dialog + 1, mem_r8(dialog + 1) + 1);
    o2_fade_set(1, 1, 0, 30);
    o2_hangar_effect3_exit();
}
