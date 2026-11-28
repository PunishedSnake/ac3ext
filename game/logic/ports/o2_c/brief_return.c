/*
 * ports/o2_c/brief_return.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/brief_return.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_BRIEF (0x80112DB0u)
#define K_MENU (0x80112DC4u)
#define K_SCREENS (0x80112DC0u)

#define K_DISPLAY (0x800BCE48u)
#define K_HANGAR (0x80112DA8u)

#define K_MISSION_DISC (0x80112750u)
#define K_SUBSTATE (0x86)
#define K_SCENE_PHASE (0x954)

static u32 missionDisc(void)
{
    return mem_r8(K_MISSION_DISC + ((u32)(mem_r16s(mem_r32(G_SCENE) + SC_MISSION))));
}

static u32 sceneDisc(u32 booted, u32 drive)
{
    if (!booted) return drive;
    const u32 need = missionDisc();
    return need == 1 || need == 2 ? need : booted;
}

static void resetMenu(void)
{
    mem_w8(mem_r32(K_MENU) + 0x7C, 0);
    mem_w8(mem_r32(K_MENU) + 0x7D, 0);
    mem_w16(mem_r32(K_MENU) + 0x1C6, 0);
}

/* 800F108C */
u32 o2_brief_background_resume(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 brief = mem_r32(K_BRIEF);
    const s32 previous = mem_r32s(brief + 16);
    mem_w32(brief + 16, ((u32)(previous)) + 1);
    if (previous >= 32) {
        o2_hangar_fly();
        mem_w32(mem_r32(K_BRIEF) + 16, 0);
        mem_w16(mem_r32(K_MENU) + K_SUBSTATE, 2);
        return 2;
    }
    const s32 channels[] = {143, 135, 83};
    for (u32 channel = 0; channel < 3; ++channel) {
        const s32 tick = wrap_add(mem_r32s(mem_r32(K_BRIEF) + 16), 1);
        mem_w8(mem_r32(K_DISPLAY) + 16 + channel, wrap_mul(tick, channels[channel]) / 32);
    }
    const u32 display = mem_r32(K_DISPLAY), flags = mem_r32(display) | 8u;
    mem_w32(display, flags);
    return flags;
}

/* 800F11BC */
u32 o2_brief_flight_arrived(void)
{
    
    GUEST_FRAME(frame, 24);
    if (mem_r32(mem_r32(K_HANGAR) + 0x14) != 2) return 2;
    const s32 phase = mem_r16s(mem_r32(G_SCENE) + K_SCENE_PHASE);
    if (phase == 1) {
        const u32 state = mem_r32(mem_r32(K_BRIEF) + 12) ? 3u : 15u;
        if (state == 3) {
            o2_entry_enter(0, 15);
            o2_group_set(0, 0x8000);
        } else o2_entry_leave(0, 15);
        mem_w16(mem_r32(K_MENU) + K_SUBSTATE, state);
        return state;
    }
    if (((u16)(phase - 2)) < 2 && !mem_r32(mem_r32(K_BRIEF) + 12)) {
        const u32 menu = mem_r32(K_MENU);
        mem_w8(menu + 0x7C, 0); mem_w8(menu + 0x7D, 0); mem_w8(menu + 0x7E, 4);
        heap_set(mem_r32(K_BRIEF));
        o2_entry_enter(0, 0);
        o2_entry_enter(0, 1);
        o2_group_set(0, 3);
        o2_hangar_effect2_begin();
        mem_w8(mem_r32(G_SCENE) + 0x95E, 0);
        const u32 scene = mem_r32(G_SCENE);
        mem_w16(scene + K_SCENE_PHASE, 0);
        return scene;
    }
    mem_w16(mem_r32(K_MENU) + K_SUBSTATE, 3);
    o2_entry_enter(0, 15);
    o2_group_set(0, 0x8000);
    return mem_r32(K_MENU);
}

/* 800F26EC */
u32 o2_brief_route_exit(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 menu = mem_r32(K_MENU);
    mem_w16(mem_r32(menu + 0x16C) + 190, 1);
    mem_w8(menu + 0x7E, 0);
    mem_w16(menu + 0x84, 6); mem_w16(menu + K_SUBSTATE, 0); mem_w32(menu + 0xE0, 0);
    const u32 brief = mem_r32(K_BRIEF);
    if (mem_r32(brief + 12)) {
        const s32 page = mem_r16s(mem_r32(brief + 0x189C));
        if (mem_r8(0x8010B400u + 8 * ((u32)(page)) + 6) == 10) {
            mem_w32(mem_r32(K_MENU) + 0x11C, 1);
            const u32 scene = mem_r32(G_SCENE);
            mem_w8(scene + 0x95E, mem_r8(scene + 0x95E) + 1);
            mem_w16(scene + K_SCENE_PHASE, 2);
            const s32 current = mem_r16s(mem_r32(mem_r32(K_BRIEF) + 0x189C));
            mem_w8(mem_r32(G_SCENE) + 0x3A8, mem_r8(0x8010B360u + ((u32)(current))));
            o2_unlock_by_id(mem_r16s(mem_r32(mem_r32(K_BRIEF) + 0x189C)));
            return 0;
        }
    }
    const u32 scene = mem_r32(G_SCENE);
    mem_w8(scene + 0x95E, 0);
    mem_w32(scene + 0x96C, mem_r32(scene + 0x96C) & ~64u);
    heap_set(mem_r32(K_BRIEF));
    o2_group_set(0, 0x8000);
    return mem_r32(K_MENU);
}

/* 800F2EB0 */
u32 o2_brief_disc_check(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 disc = sceneDisc(PSX_HW_PRESENT ? psx_cd_both_discs() : 0u, ((u32)(disc_number())));
    if (PSX_HW_PRESENT && psx_cd_both_discs() && (missionDisc() == 1 || missionDisc() == 2)) psx_cd_pack_follow(missionDisc());
    if (disc == 1 || disc == 2) {
        const u32 kind = missionDisc();
        if (kind == disc || kind == 3) {
            o2_group_set(0, 3);
            resetMenu();
            heap_set(mem_r32(0x80112DB8u));
            return sound_play(59);
        }
    } else if (disc != 4 && disc != 0xFFFFFFFFu) return 0xFFFFFFFFu;
    kcd_open_drive();
    o2_group_set(0, 0x0200000B);
    mem_w8(mem_r32(mem_r32(K_SCREENS) + 0x5C) + 61, disc == 1 ? 1 : 0);
    const u32 menu = mem_r32(K_MENU), next = mem_r16(menu + K_SUBSTATE) + 1;
    mem_w16(menu + K_SUBSTATE, next);
    return next;
}

/* 800F30D4 */
u32 o2_brief_disc_retry(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 disc = sceneDisc(PSX_HW_PRESENT ? psx_cd_both_discs() : 0u, ((u32)(disc_number())));
    if (PSX_HW_PRESENT && psx_cd_both_discs() && (missionDisc() == 1 || missionDisc() == 2)) psx_cd_pack_follow(missionDisc());
    if (disc == 1 || disc == 2) {
        const u32 kind = missionDisc();
        if (kind == disc || kind == 3) {
            o2_group_set(0, 3);
            resetMenu();
            heap_set(mem_r32(0x80112DB8u));
            return sound_play(59);
        }
    } else if (disc != 4 && disc != 0xFFFFFFFFu) return 0xFFFFFFFFu;
    kcd_open_drive();
    o2_group_set(0, 0x0200000B);
    mem_w8(mem_r32(mem_r32(K_SCREENS) + 0x5C) + 61, disc == 1 ? 3 : 2);
    const u32 menu = mem_r32(K_MENU);
    mem_w16(menu + K_SUBSTATE, 1);
    return menu;
}
