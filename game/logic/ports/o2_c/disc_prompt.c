/*
 * ports/o2_c/disc_prompt.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/disc_prompt.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MENU (0x80112DC4u)
#define K_SCREENS (0x80112DC0u)

#define K_SUBSTATE (0x86)
#define K_TOP_STATE (0x7D)
#define K_DIALOG_FLAG (61)

static u32 pageStream(void)
{
    const u32 page = ((u32)(mem_r16s(mem_r32(K_MENU) + 0x124)));
    return ((u32)(mem_r16s(0x8010B400u + 8 * page + 2)));
}

static u32 dialogFlag(void)
{ return mem_r32(mem_r32(K_SCREENS) + 0x5C) + K_DIALOG_FLAG; }

static u32 advance(void)
{
    const u32 menu = mem_r32(K_MENU), next = mem_r16(menu + K_SUBSTATE) + 1;
    mem_w16(menu + K_SUBSTATE, next);
    return next;
}

/* 800F29E8 */
u32 o2_disc_page_check(void)
{
    
    GUEST_FRAME(frame, 24);
    if (!kcd_stream_on_this_disc(pageStream())) return advance();
    o2_group_set(0, 0);
    heap_set(mem_r32(mem_r32(K_MENU) + 0x28));
    sound_play(60);
    mem_w8(mem_r32(K_MENU) + K_TOP_STATE, 2);
    const u32 menu = mem_r32(K_MENU);
    mem_w16(menu + K_SUBSTATE, 0);
    return menu;
}

/* 800F2D1C */
u32 o2_disc_page_retry(void)
{
    
    GUEST_FRAME(frame, 24);
    if (!kcd_stream_on_this_disc(pageStream())) return advance();
    o2_group_set(0, 0);
    heap_set(mem_r32(mem_r32(K_MENU) + 0x28));
    sound_play(60);
    mem_w8(mem_r32(K_MENU) + K_TOP_STATE, 2);
    const u32 menu = mem_r32(K_MENU);
    mem_w16(menu + K_SUBSTATE, 0);
    return menu;
}

/* 800F2A8C */
u32 o2_disc_prompt_begin(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 disc = stream_kind(pageStream());
    if (disc == 0) return 2;
    kcd_open_drive();
    o2_group_set(0, 0x0200000B);
    mem_w8(dialogFlag(), disc == 2 ? 1 : 0);
    return advance();
}

/* 800F2DC0 */
u32 o2_disc_prompt_retry(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 disc = stream_kind(pageStream());
    if (disc == 0) return 2;
    kcd_open_drive();
    o2_group_set(0, 0x0200000B);
    mem_w8(dialogFlag(), disc == 2 ? 3 : 2);
    const u32 menu = mem_r32(K_MENU);
    mem_w16(menu + K_SUBSTATE, 2);
    return disc == 2 ? menu : 2;
}

/* 800F2B6C */
u32 o2_disc_prompt_open(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 drive = kcd_drive_state();
    if (drive == 3) advance();
    const u32 cancel = mem_r32(mem_r32(G_SCENE) + 0x12C) & 32u;
    if (!cancel || drive == 1) return cancel;
    const bool stopped = kcd_lid_closed() == 1;
    mem_w8(mem_r32(K_MENU) + K_TOP_STATE, stopped ? 1 : 5);
    const u32 menu = mem_r32(K_MENU);
    mem_w16(menu + K_SUBSTATE, stopped ? 0 : 3);
    return menu;
}

/* 800F2C34 */
u32 o2_disc_prompt_close(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 drive = kcd_drive_state();
    if (drive == 0 || drive == 2) advance();
    else if (drive == 1) mem_w8(dialogFlag(), 4);
    const u32 cancel = mem_r32(mem_r32(G_SCENE) + 0x12C) & 32u;
    if (!cancel || drive == 1) return cancel;
    const bool stopped = kcd_lid_closed() == 1;
    mem_w8(mem_r32(K_MENU) + K_TOP_STATE, stopped ? 1 : 5);
    const u32 menu = mem_r32(K_MENU);
    mem_w16(menu + K_SUBSTATE, stopped ? 0 : 3);
    return stopped ? menu : 3;
}
