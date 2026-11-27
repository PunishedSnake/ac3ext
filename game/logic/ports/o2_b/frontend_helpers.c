/*
 * ports/o2_b/frontend_helpers.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/frontend_helpers.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MENU (0x80112DC4u)
#define K_SCREENS (0x80112DC0u)

#define K_DISC_MENU (0x80112DF8u)
#define K_BRIEFING (0x80112DB0u)

/* 800E65A4 */
u32 o2_launch_direct(void)
{
    
    const u32 scene = mem_r32(G_SCENE);
    if (!(mem_r32(scene + 300) & 16)) return 0;
    const u32 held = mem_r32(scene + 296) & 47;
    if (held) return held;
    mem_w32(scene + 944, 2);
    mem_w32(mem_r32(K_MENU) + 148, 0x60000002u);
    return 2;
}

/* 800E65F8 */
u32 o2_launch_prompt_begin(void)
{
    
    mem_w16(mem_r32(K_MENU) + 134, 1);
    return 1;
}

/* 800E660C */
u32 o2_launch_prompt_input(void)
{
    
    const u32 scene = mem_r32(G_SCENE);
    if (!(mem_r32(scene + 300) & 16)) return 0;
    if (mem_r32(scene + 296) & 47) return 0x80110000u;
    const u32 menu = mem_r32(K_MENU);
    mem_w16(menu + 132, 5); mem_w16(menu + 134, 0);
    return 5;
}

/* 800E69A8 */
u32 o2_save_exit(s32 mode)
{
    
    switch (mode) {
    case 0: return 18;
    case 1: return 17;
    case 2: {
        const u32 scene = mem_r32(G_SCENE), menu = mem_r32(K_MENU), dialog = mem_r32(K_DISC_MENU);
        mem_w32(scene + 2404, mem_r32(scene + 2404) & ~1u);
        mem_w32(menu + 148, 0x60000004u); mem_w8(dialog + 2, 1);
        return 0;
    }
    case 3: {
        const u32 scene = mem_r32(G_SCENE), dialog = mem_r32(K_DISC_MENU);
        mem_w16(scene + 2388, 3); mem_w32(scene + 2412, mem_r32(scene + 2412) | 16);
        mem_w8(dialog + 2, 1);
        return 18;
    }
    default: return 0;
    }
}

/* 800EB944 */
u32 o2_disc_wait_open(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = kcd_drive_state();
    if (state != 3) return state;
    const u32 menu = mem_r32(K_DISC_MENU), next = mem_r8(menu + 1) + 1;
    mem_w8(menu + 1, next);
    return next;
}

/* 800EB98C */
u32 o2_disc_wait_ready(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = kcd_drive_state();
    if (state != 1) return state;
    mem_w8(mem_r32(mem_r32(K_SCREENS) + 92) + 1, 73);
    const u32 menu = mem_r32(K_DISC_MENU), next = mem_r8(menu + 1) - 2;
    mem_w8(menu + 1, next);
    return next;
}

/* 800ED15C */
u32 o2_brief_animation_reset(void)
{
    
    const u32 briefing = mem_r32(K_BRIEFING);
    mem_w16(briefing + 2, 0);
    return briefing;
}

/* 800ED16C */
u32 o2_brief_image_command(void)
{
    
    const u32 briefing = mem_r32(K_BRIEFING), next = mem_r32(briefing + 20) + 4;
    mem_w32(briefing + 3896, 1); mem_w32(briefing + 20, next);
    return next;
}

/* 800ED468 */
u32 o2_brief_image_close(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_restore_frontend_heap();
    const u32 briefing = mem_r32(K_BRIEFING);
    mem_w32(briefing + 3896, 0);
    return briefing;
}
