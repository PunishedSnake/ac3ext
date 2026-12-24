/*
 * ports/o2_c/cinematic_navigation.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/cinematic_navigation.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_CINEMATIC (0x80112E1Cu)
#define K_MENU (0x80112DC4u)
#define K_SCREENS (0x80112DC0u)

#define K_PAGE_DELAY (0x80112DD4u)
#define K_TRANSITION (0x8011278Cu)
#define K_DISC_KINDS (0x80112750u)

static u32 flags(void)
{ return mem_r32(mem_r32(K_SCREENS) + 0x5C); }

/* 800FD9CC */
u32 o2_cinematic_navigation(void)
{
    
    GUEST_FRAME(frame, 24);
    s32 lastPage(void) { return (mem_r16s(mem_r32(K_CINEMATIC) + 0x42) - 1) / 4; }
    u8 column(void) { return mem_r8(mem_r32(K_CINEMATIC) + 4); }
    u8 page(void) { return mem_r8(mem_r32(K_CINEMATIC) + 5); }
    u32 repeat(void) { return mem_r32(mem_r32(G_SCENE) + 0x130); }
    void pageChanged(u32 direction) {
        mem_w8(flags() + 0x33, direction); mem_w32(K_PAGE_DELAY, 12);
    }
    if (!mem_r32(K_PAGE_DELAY)) {
        o2_flag(49, (((s32)(page())) < lastPage() ? 2u : 0u) | (page() ? 1u : 0u));
        mem_w8(flags() + 0x33, 0);
    } else mem_w32(K_PAGE_DELAY, mem_r32(K_PAGE_DELAY) - 1);
    if (repeat() & 2) {
        u32 state = mem_r32(K_CINEMATIC);
        if (column() < 3) {
            if (((s32)(column() + 4 * page())) < mem_r16s(state + 0x42) - 1) {
                mem_w8(state + 4, column() + 1); sound_play(61);
            }
        } else if (((s32)(page())) < lastPage()) {
            mem_w8(state + 4, 0);
            state = mem_r32(K_CINEMATIC); mem_w8(state + 5, page() + 1);
            o2_cinematic_page(page()); pageChanged(2); sound_play(61);
        }
        o2_cinematic_detail(column());
    }
    if (repeat() & 1) {
        u32 state = mem_r32(K_CINEMATIC);
        if (column()) { mem_w8(state + 4, column() - 1); sound_play(61); }
        else if (page()) {
            mem_w8(state + 4, 3);
            state = mem_r32(K_CINEMATIC); mem_w8(state + 5, page() - 1);
            o2_cinematic_page(page()); pageChanged(1); sound_play(61);
        }
        o2_cinematic_detail(column());
    }
    if (repeat() & 0x200) {
        if (((s32)(page())) < lastPage()) {
            u32 state = mem_r32(K_CINEMATIC); mem_w8(state + 5, page() + 1);
            state = mem_r32(K_CINEMATIC);
            const s32 last = mem_r16s(state + 0x42) - 1;
            if (((s32)(column() + 4 * page())) >= last) mem_w8(state + 4, last % 4);
            sound_play(61); pageChanged(2);
        }
        o2_cinematic_page(page()); o2_cinematic_detail(column());
    }
    if (repeat() & 0x100) {
        if (page()) {
            const u32 state = mem_r32(K_CINEMATIC); mem_w8(state + 5, page() - 1);
            sound_play(61); pageChanged(1);
        }
        o2_cinematic_page(page()); o2_cinematic_detail(column());
    }
    u32 scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 0x12C) & 16) && !(mem_r32(scene + 0x128) & 0x2F)) {
        const u32 state = mem_r32(K_CINEMATIC);
        mem_w16(state + 2, 1); mem_w8(state, 2); sound_play(60);
    }
    scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 0x12C) & 32) && !(mem_r32(scene + 0x128) & 0x5F)) {
        const u32 state = mem_r32(K_CINEMATIC);
        mem_w16(state + 2, 2); mem_w8(state, 2); sound_play(59);
    }
    if (mem_r8(mem_r32(K_CINEMATIC)) == 1 && o2x_mission_tabs_step()) {
        o2_cinematic_page(0); o2_cinematic_detail(0);
    }
    const u32 selected = column(); mem_w8(flags() + 0x34, selected);
    return selected;
}

/* 800FEF24 */
u32 o2_transition_disc(void)
{
    
    GUEST_FRAME(frame, 24);
    u32 transition = mem_r32(K_TRANSITION);
    const u32 wanted = mem_r8(K_DISC_KINDS + mem_r32(transition + 8));
    const s32 disc = disc_number_for(wanted);
    if (!disc) { mem_w32(transition, 1); return 0; }
    if (wanted == 3 || disc == 3) { mem_w32(transition, 0); return 2; }
    if (disc == 4 || disc == -1) {
        if (wanted == 1) mem_w32(transition, mem_r32(transition + 4) ? 4 : 2);
        transition = mem_r32(K_TRANSITION);
        if (mem_r8(K_DISC_KINDS + mem_r32(transition + 8)) == 2)
            mem_w32(transition, mem_r32(transition + 4) ? 5 : 3);
    } else if (disc == 1) {
        if (wanted == 1) { mem_w32(transition, 6); return 2; }
        mem_w32(transition, mem_r32(transition + 4) ? 5 : 3);
    } else if (disc == 2) {
        if (wanted == 2) { mem_w32(transition, 6); return 2; }
        mem_w32(transition, mem_r32(transition + 4) ? 4 : 2);
    } else return 0;
    kcd_lid_opened();
    return 1;
}

/* 800FE1E8 */
u32 o2_cinematic_play_tick(void)
{
    
    GUEST_FRAME(frame, 32);
    const s32 disc = disc_number();
    const u32 menu = mem_r32(K_MENU), phase = mem_r32(menu + 0x264);
    const u32 callback = mem_r32(0x80112790u + 4 * phase);
    u32 result = 0;
    switch (callback) {
    case 0x800FEF08u: result = o2_transition_reset(); break;
    case 0x800FEF24u: result = o2_transition_disc(); break;
    case 0x800FF098u: result = o2_hangar_drive_open(); break;
    case 0x800FF0BCu: result = o2_hangar_drive_close(); break;
    default:
        if (callback >= 0x800F0000u && callback < 0x80110000u)
            unported(callback, "invalid cinematic drive callback");
        result = call_by_address(callback, "cinematic drive callback outside o2_c", 0, 0, 0, 0); break;
    }
    if (result & 1) mem_w32(mem_r32(K_MENU) + 0x264, mem_r32(mem_r32(K_MENU) + 0x264) + 1);
    if (result & 2) { mem_w8(mem_r32(K_CINEMATIC) + 1, 1); return 1; }
    if (result & 4) mem_w32(mem_r32(K_MENU) + 0x264, 1);
    const u32 prompt = o2_transition_state();
    if (prompt) o2_group_set(0, 0x0A000003);
    if (prompt < 1 || prompt > 6) return 0x800D0000u;
    const u32 promptFlags[] = {4, 0, 1, 2, 3, 5};
    mem_w8(flags() + 0x3D, promptFlags[prompt - 1]);
    if (prompt == 1 || prompt == 6) return promptFlags[prompt - 1];
    const u32 scene = mem_r32(G_SCENE);
    if (!(mem_r32(scene + 0x12C) & 32)) return 0;
    if (mem_r32(scene + 0x128) & 0x5F) return 4;
    if (disc == 4 || disc == -1) return 0xFFFFFFFFu;
    if (kcd_lid_closed()) mem_w8(mem_r32(K_CINEMATIC) + 1, 2);
    return sound_play(59);
}

/* 800FE584 */
u32 o2_cinematic_tick(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 callback = mem_r32(0x80111758u + 4 * mem_r8(mem_r32(K_CINEMATIC)));
    switch (callback) {
    case 0x800FD958u: o2_cinematic_begin(); break;
    case 0x800FD9CCu: o2_cinematic_navigation(); break;
    case 0x800FDE78u: o2_cinematic_leave(); break;
    case 0x800FDF38u: o2_cinematic_ready(); break;
    case 0x800FDF64u: o2_cinematic_difficulty(); break;
    case 0x800FE0D4u: o2_cinematic_transition(); break;
    case 0x800FE180u: o2_cinematic_play_begin(); break;
    case 0x800FE1E8u: o2_cinematic_play_tick(); break;
    case 0x800FE444u: o2_cinematic_catalogue(); break;
    case 0x800FE564u: o2_brief_advance(); break;
    case 0x800FE584u: o2_cinematic_tick(); break;
    default:
        if (callback >= 0x800F0000u && callback < 0x80110000u)
            unported(callback, "invalid cinematic state callback");
        call_by_address(callback, "cinematic state outside o2_c", 0, 0, 0, 0); break;
    }
    const u32 state = mem_r32(K_CINEMATIC), exit = mem_r8(state + 1);
    if (exit == 1) {
        const u32 menu = mem_r32(K_MENU);
        mem_w16(menu + 0x84, 2); mem_w16(menu + 0x86, 0);
        mem_w16(mem_r32(G_SCENE) + SC_MISSION, mem_r8(state + 6 + mem_r8(state + 4) + 4 * mem_r8(state + 5)));
        return heap_set(mem_r32(menu + 0x28));
    }
    if (exit == 2) {
        mem_w8(mem_r32(K_MENU) + 0x7C, 0); mem_w8(mem_r32(K_MENU) + 0x7D, 0);
        return heap_set(mem_r32(mem_r32(K_MENU) + 0x28));
    }
    return 2;
}
