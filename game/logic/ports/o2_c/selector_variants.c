/*
 * ports/o2_c/selector_variants.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/selector_variants.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "logic/settings.h"
#include "logic/free_flight.h"

#define K_SELECTOR (0x80112E10u)
#define K_MENU (0x80112DC4u)

#define K_CURRENT_VARIANT (20)
#define K_WANTED_VARIANT (22)
#define K_ACTIVE_ROW (0x118)
#define K_VARIANT_COUNTS (0x11A)

/* 800F8C0C */
u32 o2_selector_variants_tick(void)
{
    
    GUEST_FRAME(frame, 32);
    const s32 primaryFade = o2_fade_state(9), secondaryFade = o2_fade_state(10);
    if (primaryFade == 0 || primaryFade == 2) mem_w8(mem_r32(K_SELECTOR) + 20, mem_r8(mem_r32(K_SELECTOR) + 22));
    if (secondaryFade == 0 || secondaryFade == 2) mem_w8(mem_r32(K_SELECTOR) + 21, mem_r8(mem_r32(K_SELECTOR) + 23));
    if (primaryFade == 2) o2_fade_set(9, 0, 0, 0);
    if (secondaryFade == 2) o2_fade_set(10, 0, 0, 0);
    if (primaryFade || secondaryFade) {
        if (primaryFade == 2 || secondaryFade == 2)
            return mem_r32(mem_r32(0x80112DC0u) + 80) + (secondaryFade == 2 ? 20 : 18);
        return secondaryFade == 0 ? mem_r8(mem_r32(K_SELECTOR) + 23) : 2;
    }
    const u32 scene = mem_r32(G_SCENE);
    if (mem_r32(scene + 0x12C) & 3) {
        const u32 selector = mem_r32(K_SELECTOR);
        mem_w8(selector + K_ACTIVE_ROW, 1 - mem_r8(selector + K_ACTIVE_ROW));
    }
    for (size_t _i1 = 0; _i1 < 4; ++_i1) { const u32 flag = ((const u32[]){9u, 8u, 11u, 10u})[_i1]; o2_flag(flag, 0); }
    if (mem_r16s(mem_r32(K_SELECTOR)) != 5) {
        const u32 buttons = mem_r32(mem_r32(G_SCENE) + 0x130);
        const bool forward = buttons & 8, backward = !forward && (buttons & 4);
        if (forward || backward) {
            for (u32 row = 0; row < 2; ++row) {
                const u32 selector = mem_r32(K_SELECTOR);
                if (mem_r8(selector + K_ACTIVE_ROW) != row) continue;
                const u32 current = mem_r8(selector + K_CURRENT_VARIANT + row);
                const s32 last = ((s32)(mem_r8(selector + K_VARIANT_COUNTS + row))) - 1;
                if (forward ? ((s32)(current)) >= last : current == 0) continue;
                mem_w8(selector + K_WANTED_VARIANT + row, forward ? current + 1 : current - 1);
                const u32 fade = 9 + row;
                o2_fade_set(fade, forward ? 3 : 1, forward ? 10 : 0, 10);
                o2_flag(forward ? (row ? 11 : 9) : (row ? 10 : 8), 1);
                sound_play(61);
            }
        }
    }
    for (u32 row = 0; row < 2; ++row) {
        const u32 selector = mem_r32(K_SELECTOR), current = mem_r8(selector + K_CURRENT_VARIANT + row);
        const s32 last = ((s32)(mem_r8(selector + K_VARIANT_COUNTS + row))) - 1;
        o2_flag(row ? 14 : 7, (((s32)(current)) < last ? 2u : 0u) | (current ? 1u : 0u));
    }
    o2_flag(15, mem_r8(mem_r32(K_SELECTOR) + K_ACTIVE_ROW));
    const u32 selector = mem_r32(K_SELECTOR), row = mem_r8(selector + K_ACTIVE_ROW);
    if (row <= 1) {
        const u32 currentScene = mem_r32(G_SCENE);
        const u32 label = o2_aircraft_label(mem_r16s(currentScene + SC_MISSION), mem_r16s(currentScene + SC_AIRCRAFT), row ? 2 : 0, mem_r8(selector + K_WANTED_VARIANT + row));
        mem_w8(mem_r32(K_SELECTOR) + 0x119, label);
        return label;
    }
    return 0x800C0000u;
}

/* 800FA4E4 */
u32 o2_selector_commit_tick(void)
{
    
    GUEST_FRAME(frame, 40);
    o2_flag(1, 0); o2_flag(4, mem_r16s(mem_r32(K_SELECTOR) + 2) == 1 ? 1 : 0);
    if (o2_fade_state(6)) {
        const s32 value = o2_fade_value(6);
        o2_selector_palette_draw(((u32)(wrap_sub(25, value))));
    } else {
        if (mem_r16s(mem_r32(K_SELECTOR) + 2) == 1) {
            o2_fade_set(8, 1, 0, 25); o2_entry_reset(0, 11); o2_group_set(0, 0x7A01); sound_play(90);
            const u32 selector = mem_r32(K_SELECTOR);
            mem_w16(selector, 3); mem_w32(selector + 16, mem_r32(selector + 16) & ~2u);
            u32 scene = mem_r32(G_SCENE);
            const s32 aircraft = o2_aircraft_id(mem_r16s(scene + SC_MISSION), mem_r32(mem_r32(K_MENU) + 0xC0));
            scene = mem_r32(G_SCENE); mem_w16(scene + SC_AIRCRAFT, aircraft);
            for (u32 row = 0; row < 2; ++row) {
                scene = mem_r32(G_SCENE);
                const u32 variant = o2_aircraft_default_variant(mem_r16s(scene + SC_MISSION), mem_r16s(scene + SC_AIRCRAFT), row);
                mem_w8(mem_r32(K_SELECTOR) + K_WANTED_VARIANT + row, variant);
                mem_w8(mem_r32(K_SELECTOR) + K_CURRENT_VARIANT + row, variant);
            }
            for (u32 row = 0; row < 2; ++row) {
                scene = mem_r32(G_SCENE);
                mem_w8(mem_r32(K_SELECTOR) + K_VARIANT_COUNTS + row,
                      o2_aircraft_variant(mem_r16s(scene + SC_MISSION), mem_r16s(scene + SC_AIRCRAFT), row));
            }
        }
        if (mem_r16s(mem_r32(K_SELECTOR) + 2) == 2) {
            cd_reset(0, 0);
            u32 scene = mem_r32(G_SCENE);
            const s32 mission = mem_r16s(scene + SC_MISSION);
            if (mem_r16s(0x801127ACu + 12 * ((u32)(mission))) != -1 && !(mem_r32(scene + 0x96C) & 16)) {
                o2_entry_enter(0, 5); o2_entry_enter(0, 6);
                mem_w32(FRAME_AT(frame, 16), 496); mem_w32(FRAME_AT(frame, 20), 0);
                o2_entry_set(0, 7, 0, 0, 496, 0); o2_group_set(0, 0xE1); sound_play(90);
                mem_w16(mem_r32(K_MENU) + 0x84, 1);
            } else {
                for (size_t _i2 = 0; _i2 < 3; ++_i2) { const u32 offset = ((const u32[]){0x7Cu, 0x7Du, 0x7Eu})[_i2]; mem_w8(mem_r32(K_MENU) + offset, 0); }
                o2_entry_enter(0, 1);
                scene = mem_r32(G_SCENE);
                if (mem_r32(scene + 0x96C) & 16) mem_w16(scene + SC_MISSION, 59);
            }
            for (u32 soundId = 93; soundId <= 97; ++soundId)
                mem_w32(mem_r32(K_MENU) + 0x130 + 4 * (soundId - 93), sound_play(soundId));
            mem_w16(mem_r32(K_MENU) + 0x86, 0); o2_fade_set(1, 1, 0, 40);
            const u32 selector = mem_r32(K_SELECTOR); mem_w32(selector + 16, 0); heap_set(selector);
            mem_w32(mem_r32(G_WORLD) + 36, 0); mem_w32(mem_r32(G_WORLD) + 32, 0);
        }
    }
    if (mem_r32(mem_r32(G_SCENE) + 0x96C) & 16) return o2_selector_description();
    return 0;
}

/* 800FABE8 */
u32 o2_selector_alloc(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 rank = o2_campaign_rank_mask();
    mem_w32(mem_r32(K_MENU) + 0x26C, rank); cd_reset(0, 0);
    mem_w32(K_SELECTOR, mem_alloc(0x13C));
    const u32 modelBuffer = mem_alloc(0x4000), selector = mem_r32(K_SELECTOR);
    mem_w32(selector + 4, modelBuffer); mem_w16(selector, 0); mem_w16(selector + 2, 0);
    mem_w32(selector + 0x120, 0); mem_w32(mem_r32(K_MENU) + 0xC0, 0);
    u32 scene = mem_r32(G_SCENE);
    if (mem_r32(scene + 0x96C) & 16) {
        if (rank & 4) mem_w8(scene + 0x98D, 1);
        if (rank & 2) mem_w8(mem_r32(G_SCENE) + 0x98F, 1);
        if (rank & 1) for (size_t _i3 = 0; _i3 < 10; ++_i3) { const u32 offset = ((const u32[]){0x993u, 0x994u, 0x995u, 0x996u, 0x997u, 0x998u, 0x975u, 0x976u, 0x986u, 0x987u})[_i3]; mem_w8(mem_r32(G_SCENE) + offset, 1); }
        const u32 menu = mem_r32(K_MENU);
        scene = mem_r32(G_SCENE); mem_w16(menu + 0x262, 0); mem_w16(menu + 0x260, 0);
        if (mem_r16s(scene + SC_MISSION) == 42) {
            mem_w16(menu + 0x1E0, 24); mem_w16(menu + 0x262, 1);
        } else {
            for (u32 aircraft = 0; aircraft < 64; ++aircraft) {
                const bool all = g_setting[SET_RESEARCH_SIMULATOR] && aircraft >= FF_AIRCRAFT_FIRST && aircraft <= FF_AIRCRAFT_LAST;
                if ((mem_r8(scene + 0x974 + aircraft) != 1 && !all) || aircraft == 24) continue;
                const s32 index = mem_r16s(menu + 0x262);
                mem_w16(menu + 0x1E0 + 2 * ((u32)(index)), aircraft);
                if (mem_r16s(scene + SC_AIRCRAFT) == ((s32)(aircraft))) mem_w16(menu + 0x260, mem_r16(menu + 0x262));
                mem_w16(menu + 0x262, mem_r16(menu + 0x262) + 1);
            }
        }
        const s32 selected = mem_r16s(menu + 0x260); mem_w32(menu + 0xC0, selected);
        if (mem_r16s(menu + 0x1E0 + 2 * ((u32)(selected))) != mem_r16s(scene + SC_AIRCRAFT)) {
            mem_w32(menu + 0xC0, 0); mem_w16(menu + 0x260, 0);
        }
        mem_w32(mem_r32(K_MENU) + 0xC4, 0);
    }
    o2_panel_scene_alloc(); o2_panel_camera_init();
    u32 menu = mem_r32(K_MENU), current = mem_r32(K_SELECTOR);
    mem_w32(current + 12, 0x8010EB0C); mem_w8(current + K_ACTIVE_ROW, 0);
    mem_w32(current + 8, mem_r32(menu + 0xB8) + 24 * mem_r32(menu + 0xC0));
    if (!(mem_r32(mem_r32(G_SCENE) + 0x96C) & 16)) o2_voice_script(0x8010EB00);
    for (u32 offset = 0x130; offset <= 0x140; offset += 4) voice_release(mem_r32(mem_r32(K_MENU) + offset));
    if (!(mem_r32(mem_r32(G_SCENE) + 0x96C) & 16)) o2_voice_control(1, 0);
    sound_play(90);
    if (mem_r32(mem_r32(G_SCENE) + 0x96C) & 16) {
        o2_fade_set(3, 1, 0, 25); o2_fade_set(11, 1, 0, 25);
    } else for (size_t _i4 = 0; _i4 < 7; ++_i4) { const u32 fade = ((const u32[]){2u, 8u, 1u, 3u, 11u, 5u, 6u})[_i4]; o2_fade_set(fade, 1, 0, 25); }
    o2_fade_set(7, 1, 0, 25); o2_group_set(0, 0x7701);
    const u32 object = mem_r32(mem_r32(G_SLOTS) + 8);
    mem_w32(object, mem_r32(object) | 0x1C000); mem_w8(object + 4, 2);
    mem_w32(object + 8, 0); mem_w32(object + 12, 0); mem_w32(object + 16, 0);
    mem_w16(object + 24, 0); mem_w16(object + 26, 0x1000); mem_w16(object + 28, 0x1000);
    menu = mem_r32(K_MENU); psx_load_image(menu + 0xD8, mem_r32(menu + 0xD4));
    mem_w32(mem_r32(K_SELECTOR) + 16, 3); o2_selector_model_stage(0);
    if (mem_r32(mem_r32(G_SCENE) + 0x96C) & 16) {
        o2_fade_set(2, 3, 0xFFFFFFFFu, 0xFFFFFFFFu); o2_fade_set(8, 3, 0xFFFFFFFFu, 0xFFFFFFFFu);
    }
    menu = mem_r32(K_MENU); const u32 next = mem_r16(menu + 0x86) + 1; mem_w16(menu + 0x86, next);
    return next;
}
