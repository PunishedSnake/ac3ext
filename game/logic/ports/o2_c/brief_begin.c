/*
 * ports/o2_c/brief_begin.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/brief_begin.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_BRIEF (0x80112DB0u)
#define K_MENU (0x80112DC4u)

#define K_PAGE_TABLE (0x8010B400u)
#define K_MISSION_KINDS (0x8010B9B4u)

#define K_PAGE_CURSOR (0x189C)
#define K_REMAINING (12)

/* 800F0A7C */
u32 o2_campaign_brief_begin(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 scene = mem_r32(G_SCENE);
    mem_w32(scene + 0x96C, (mem_r32(scene + 0x96C) | 0x80u) & ~0x40u);
    const s32 mission = mem_r16s(scene + SC_MISSION);
    const u32 missionKind = (u32)mission < 60 ? mem_r8(K_MISSION_KINDS + (u32)mission) : 0;
    if (missionKind == 0) {
        mem_w32(mem_r32(K_MENU) + 0x94, 0x60000002u);
        mem_w16(scene + 0x954, 1);
    } else if (missionKind == 2) {
        if (mission == 16) mem_w8(scene + 0x3A8, 8);
        if (mem_r16s(mem_r32(G_SCENE) + SC_MISSION) == 37) {
            mem_w8(mem_r32(G_SCENE) + 0x3A8, 26);
            mem_w16(mem_r32(G_SCENE) + SC_MISSION, 57);
        }
        mem_w32(mem_r32(G_SCENE) + 0x3A0, missionKind);
        mem_w16(mem_r32(G_SCENE) + 0x954, 1);
        mem_w32(mem_r32(K_MENU) + 0x94, 0x60000005u);
    }
    mem_w32(K_BRIEF, mem_alloc(0x18A0));
    kcd_voice_reset();
    const u32 brief = mem_r32(K_BRIEF);
    mem_w16(brief, 0); mem_w16(brief + 2, 1); mem_w32(brief + 16, 0);
    const u32 list = mem_r32(mem_r32(mem_r32(K_MENU) + 0x120));
    mem_w32(brief + 8, list); mem_w32(brief + K_REMAINING, mem_r32(list));
    mem_w32(brief + 24, list + 4);
    const u32 seen = AC3_MIN(mem_r8(mem_r32(G_SCENE) + 0x95E), mem_r32(list));
    mem_w32(brief + K_PAGE_CURSOR, list + 4 + 4 * seen);
    mem_w32(brief + K_REMAINING, mem_r32(brief + K_REMAINING) - seen);
    o2_page_request();
    mem_w8(mem_r32(K_BRIEF) + 0xF2E, 0); mem_w32(mem_r32(K_BRIEF) + 0xF38, 0);
    o2_group_set(1, 0);
    mem_w32(mem_r32(K_BRIEF) + 0xF30, 0x8000);
    o2_set_scripts(mem_r32(mem_r32(K_MENU) + 0x15C), 0);
    mem_w8(mem_r32(K_BRIEF) + 0xF48, 0); mem_w8(mem_r32(K_BRIEF) + 0xF49, 0);
    for (s32 entry = 15; entry >= 0; --entry) mem_w16(mem_r32(K_BRIEF) + 0x52C + 160 * entry, 0);
    for (s32 entry = 15; entry >= 0; --entry) mem_w16(mem_r32(K_BRIEF) + 0x1450 + 32 * entry, 0);
    mem_w16(mem_r32(K_MENU) + 0x86, 1);
    if (!mem_r32(brief + K_REMAINING)) return 0;
    u8 pageKind(void) {
        const s32 page = mem_r16s(mem_r32(mem_r32(K_BRIEF) + K_PAGE_CURSOR));
        return mem_r8(K_PAGE_TABLE + 8 * ((u32)(page)) + 6);
    }
    mem_w32(mem_r32(K_BRIEF) + 0x28, o2_page_has_picture(pageKind()));
    mem_w32(mem_r32(K_BRIEF) + 0x1C, o2_page_layout(pageKind()));
    if (pageKind() != 10) return 10;
    mem_w32(mem_r32(K_MENU) + 0x94, 0x60000005u);
    const u32 currentScene = mem_r32(G_SCENE);
    mem_w32(currentScene + 0x3A0, 3);
    mem_w8(currentScene + 0x95E, mem_r8(currentScene + 0x95E) + 1);
    mem_w16(mem_r32(G_SCENE) + 0x954, 2);
    const s32 page = mem_r16s(mem_r32(mem_r32(K_BRIEF) + K_PAGE_CURSOR));
    mem_w8(mem_r32(G_SCENE) + 0x3A8, mem_r8(0x8010B360u + ((u32)(page))));
    o2_unlock_by_id(mem_r16s(mem_r32(mem_r32(K_BRIEF) + K_PAGE_CURSOR)));
    return 0;
}

/* 800F0DC4 */
u32 o2_single_brief_begin(void)
{
    
    GUEST_FRAME(frame, 32);
    mem_w32(K_BRIEF, mem_alloc(0x18A0));
    kcd_voice_reset();
    const u32 brief = mem_r32(K_BRIEF), page = mem_r32(K_MENU) + 0x124;
    mem_w16(brief + 2, 1); mem_w16(brief, 0); mem_w32(brief + 16, 0);
    mem_w32(brief + K_REMAINING, 1); mem_w32(brief + 24, page); mem_w32(brief + K_PAGE_CURSOR, page);
    o2_page_request();
    mem_w8(mem_r32(K_BRIEF) + 0xF2E, 0); mem_w32(mem_r32(K_BRIEF) + 0xF38, 0);
    o2_entry_reset(0, 21); o2_entry_reset(0, 14); o2_fade_set(11, 1, 0, 25);
    mem_w32(mem_r32(K_BRIEF) + 0xF30, 0x204001); o2_group_set(0, 0x204001);
    mem_w8(mem_r32(K_BRIEF) + 0xF48, 0); mem_w8(mem_r32(K_BRIEF) + 0xF49, 0);
    for (s32 entry = 15; entry >= 0; --entry) mem_w16(mem_r32(K_BRIEF) + 0x52C + 160 * entry, 0);
    for (s32 entry = 15; entry >= 0; --entry) mem_w16(mem_r32(K_BRIEF) + 0x1450 + 32 * entry, 0);
    u8 pageKind(void) {
        const s32 id = mem_r16s(mem_r32(mem_r32(K_BRIEF) + K_PAGE_CURSOR));
        return mem_r8(K_PAGE_TABLE + 8 * ((u32)(id)) + 6);
    }
    mem_w32(mem_r32(K_BRIEF) + 0x1C, o2_page_has_picture(pageKind()));
    mem_w32(mem_r32(K_BRIEF) + 0x1C, o2_page_layout(pageKind()));
    mem_w16(mem_r32(K_MENU) + 0x86, 4);
    return sound_play(90);
}
