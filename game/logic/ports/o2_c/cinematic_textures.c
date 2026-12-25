/*
 * ports/o2_c/cinematic_textures.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/cinematic_textures.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "logic/settings.h"
#include "logic/mission_names.h"

#define K_CINEMATIC (0x80112E1Cu)
#define K_MENU (0x80112DC4u)
#define K_SCREENS (0x80112DC0u)

#define K_SECTION_IDS (6)
#define K_SECTIONS (0x42)
#define K_PAGE (5)
#define K_COLUMN (4)

static u32 flags(void)
{ return mem_r32(mem_r32(K_SCREENS) + 0x5C); }

static u32 texture(u32 idsOffset, u32 bank)
{
    const u32 id = mem_r8(mem_r32(K_CINEMATIC) + idsOffset + K_SECTION_IDS);
    return mem_r32(mem_r32(mem_r32(K_MENU) + bank) + 4 * id);
}

/* 800FD770 */
u32 o2_cinematic_section(u32 page, u32 column)
{
    
    GUEST_FRAME(frame, 32);
    mem_w32(FRAME_AT(frame, 16), 6);
    const u32 result = o2_upload_tim_positioned(texture(4 * page + column, 0x1D4), 960, 340, 384, 6);
    o2x_mission_picture(mem_r8(mem_r32(K_CINEMATIC) + 4 * page + column + K_SECTION_IDS), 0);
    return result;
}

/* 800FD7D0 */
u32 o2_cinematic_page(u32 page)
{
    
    GUEST_FRAME(frame, 48);
    for (u32 column = 0; column < 4; ++column) mem_w8(flags() + 53 + column, 0);
    const s32 sections = mem_r16s(mem_r32(K_CINEMATIC) + K_SECTIONS), fullPages = sections / 4;
    const s32 remainder = sections - 4 * fullPages;
    const s32 count = ((s32)(page)) < fullPages ? 4 : remainder;
    if (count <= 0) return ((u32)(remainder)) << 16;
    for (s32 column = 0; column < count; ++column) {
        mem_w32(FRAME_AT(frame, 16), 6);
        o2_upload_tim_positioned(texture(4 * page + ((u32)(column)), 0x1D4), 960, 340 + 18 * ((u32)(column)), 384, 6);
        o2x_mission_picture(mem_r8(mem_r32(K_CINEMATIC) + 4 * page + (u32)column + K_SECTION_IDS), (u32)column);
        mem_w8(flags() + 53 + ((u32)(column)), 2);
    }
    return 0;
}

/* 800FD8F4 */
u32 o2_cinematic_detail(u32 column)
{
    
    GUEST_FRAME(frame, 32);
    const u32 page = mem_r8(mem_r32(K_CINEMATIC) + K_PAGE);
    mem_w32(FRAME_AT(frame, 16), 1);
    return o2_upload_tim_positioned(texture(4 * page + column, 0x1DC), 960, 256, 768, 1);
}

/* 800FD958 */
u32 o2_cinematic_begin(void)
{
    
    GUEST_FRAME(frame, 32);
    mem_w8(mem_r32(K_CINEMATIC), 1);
    o2_cinematic_page(mem_r8(mem_r32(K_CINEMATIC) + K_PAGE));
    o2_cinematic_detail(mem_r8(mem_r32(K_CINEMATIC) + K_COLUMN));
    const u32 screenFlags = flags();
    mem_w8(screenFlags + 47, 1);
    return screenFlags;
}

/* 800FDE78 */
u32 o2_cinematic_leave(void)
{
    
    GUEST_FRAME(frame, 24);
    if (mem_r16s(mem_r32(K_CINEMATIC) + 2) == 1) {
        mem_w8(mem_r32(K_CINEMATIC), 3);
        o2_group_set(0, 0x08000003);
        const u32 state = mem_r32(K_CINEMATIC);
        o2_cinematic_section(mem_r8(state + K_PAGE), mem_r8(state + K_COLUMN));
    }
    const u32 state = mem_r32(K_CINEMATIC);
    if (mem_r16s(state + 2) == 2) mem_w8(state + 1, 2);
    for (u32 flag = 49; flag < 57; ++flag) mem_w8(flags() + flag, 0);
    const u32 screenFlags = flags();
    mem_w8(screenFlags + 47, 0);
    return screenFlags;
}

/* 800FE0D4 */
u32 o2_cinematic_transition(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_CINEMATIC);
    const s32 action = mem_r16s(state + 2);
    if (action == 1) mem_w8(state, mem_r8(state) + 1);
    else if (action == 2) {
        o2_cinematic_page(mem_r8(state + K_PAGE));
        o2_cinematic_detail(mem_r8(mem_r32(K_CINEMATIC) + K_COLUMN));
        o2_group_set(0, 0x04000003);
        mem_w8(mem_r32(K_CINEMATIC), 0);
    }
    const u32 screenFlags = flags();
    mem_w8(screenFlags + 47, 0);
    return screenFlags;
}

/* 800FE180 */
u32 o2_cinematic_play_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    mem_w32(mem_r32(K_MENU) + 0x264, 0);
    const u32 state = mem_r32(K_CINEMATIC);
    const u32 id = mem_r8(state + K_SECTION_IDS + 4 * mem_r8(state + K_PAGE) + mem_r8(state + K_COLUMN));
    o2_transition_duration(id);
    const u32 current = mem_r32(K_CINEMATIC), next = mem_r8(current) + 1;
    mem_w8(current, next);
    return next;
}

/* The missions of a tab (ports/o2_c/mission_tabs.c), those of the original's
 * list first: every one the pilot has completed at some difficulty. */
void o2x_mission_list(u32 tab)
{
    const u32 pilot = mem_r32(G_SCENE) + 0x95C, state = mem_r32(K_CINEMATIC);
    u32 n = 0;
    for (u32 mission = 0; mission < 60; ++mission) {
        bool open = o2x_mission_always(mission);
        for (u32 difficulty = 0; difficulty < 4 && !open; ++difficulty) open = mem_r8(pilot + 0x2C0 + 60 * difficulty + mission) != 0;
        if (open && o2x_mission_tab(mission) == tab) mem_w8(state + K_SECTION_IDS + n++, mission);
    }
    mem_w16(state + K_SECTIONS, n);
    mem_w8(state + K_COLUMN, 0);
    mem_w8(state + K_PAGE, 0);
}

/* 800FE444 */
u32 o2_cinematic_catalogue(void)
{
    
    GUEST_FRAME(frame, 24);
    mem_w32(K_CINEMATIC, mem_alloc(68));
    mem_w8(mem_r32(K_CINEMATIC), 0); mem_w8(mem_r32(K_CINEMATIC) + 1, 0);
    mem_w8(mem_r32(K_CINEMATIC) + K_COLUMN, 0);
    mem_w16(mem_r32(K_CINEMATIC) + 2, 0); mem_w8(mem_r32(K_CINEMATIC) + K_PAGE, 0);
    o2x_mission_list(o2x_mission_tabs_open());
    o2_group_set(0, 0x04000003);
    const u32 menu = mem_r32(K_MENU), next = mem_r16(menu + 0x86) + 1;
    mem_w16(menu + 0x86, next);
    return next;
}

/* 800FDF64 */
u32 o2_cinematic_difficulty(void)
{
    
    GUEST_FRAME(frame, 24);
    mem_w8(flags() + 51, 0);
    u32 scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 0x130) & 2u) && mem_r32s(scene + 0x394) < 2) {
        mem_w32(scene + 0x394, mem_r32(scene + 0x394) + 1);
        sound_play(61);
    }
    scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 0x130) & 1u) && mem_r32s(scene + 0x394) > 0) {
        mem_w32(scene + 0x394, mem_r32(scene + 0x394) - 1);
        sound_play(61);
    }
    scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 0x130) & 16u) && !(mem_r32(scene + 0x128) & 32u)) {
        const u32 state = mem_r32(K_CINEMATIC);
        mem_w16(state + 2, 1);
        mem_w8(state, 5);
        sound_play(60);
    }
    scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 0x130) & 32u) && !(mem_r32(scene + 0x128) & 16u)) {
        const u32 state = mem_r32(K_CINEMATIC);
        mem_w16(state + 2, 2);
        mem_w8(state, 5);
        sound_play(59);
    }
    const u32 difficulty = mem_r8(mem_r32(G_SCENE) + 0x394);
    mem_w8(flags() + 52, level_shown(difficulty));
    return difficulty;
}
