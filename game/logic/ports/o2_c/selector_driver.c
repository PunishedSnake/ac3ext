/*
 * ports/o2_c/selector_driver.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/selector_driver.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "logic/skins.h"

#define K_MENU (0x80112DC4u)
#define K_SELECTOR (0x80112E10u)
#define K_VOICE (0x80112E0Cu)

#define K_MODE (0x1C6)
#define K_CURRENT_DESCRIPTOR (8)
#define K_SAVED_DESCRIPTOR (0x124)

#define K_SELECTOR_CALLBACKS (0x8010ECF8u)
#define K_MODEL_CALLBACKS (0x8010984Cu)

/* 800F770C */
u32 o2_voice_samples(u32 channel)
{
    
    GUEST_FRAME(frame, 32);
    const u32 decoded = psx_spu_read_decoded_data(mem_r32(K_VOICE) + 24, 5);
    psx_spu_is_transfer_completed(1);
    const u32 voice = mem_r32(K_VOICE);
    if (channel == 0) return voice + (decoded ? 24 : 0xE0);
    if (channel == 1) return voice + (decoded ? 0x418 : 0x4E0);
    return 1;
}

/* 800F77A4 */
u32 o2_voice_amplitude(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 left = o2_voice_samples(0), right = o2_voice_samples(1);
    u32 leftTotal = 0, rightTotal = 0;
    for (u32 sample = 0; sample < 100; ++sample) {
        const s32 l = mem_r16s(left + 2 * sample), r = mem_r16s(right + 2 * sample);
        leftTotal += ((u32)(l < 0 ? -l : l));
        rightTotal += ((u32)(r < 0 ? -r : r));
    }
    return ((u32)(((s16)((leftTotal / 100 + rightTotal / 100) / 2))));
}

/* a model is where the hangar's is: the scene gets it */
void o2x_selector_model_there(void)
{
    const u32 world = mem_r32(G_WORLD);
    mem_w32(mem_r32(world + 0x250) + 0x20, mem_r32(mem_r32(K_SELECTOR) + 4));
    const u32 model = mem_r32(mem_r32(world + 0x250) + 0x20);
    ld_relocate_words(model, model + 4, 6);
    const u32 objects = mem_r32(0x800BCE5Cu);
    mem_w32(mem_r32(objects), 0);
    const u32 preview = mem_r32(objects + 8);
    mem_w32(preview, mem_r32(preview) | 0x1C000u);
}
static u32 selector_pack(void)
{
    const u32 menu = mem_r32(K_MENU);
    const u32 group = o2_mission_aircraft_group_index(mem_r16s(mem_r32(G_SCENE) + SC_MISSION), mem_r32(menu + 0xC0));
    return ld_relocate_dir(mem_r32(mem_r32(menu + 0xF4) + 4 * group));
}

/* Decode before painting. The live mesh has already had its pointers relocated. */
static void selector_decode(u32 pack, s32 id)
{
    const u32 to = mem_r32(mem_r32(K_SELECTOR) + 4);
    const u32 end = ulz_decode(mem_r32(pack + 4), to);
    skin_shown(id, to, end - to);
    o2x_selector_model_there();
}

/* Browsing uses the stock mesh. Coming back from wingmen restores a confirmed pick. */
void o2x_selector_model_load(bool picked)
{
    const u32 pack = selector_pack();
    const bool own = o2x_hangar_plane(mem_r32(mem_r32(K_SELECTOR) + 4));
    o2_upload_menu_palette(own ? 0 : mem_r32(pack));
    if (own) {
        skin_shown(0, 0, 0);
        o2x_selector_model_there();
    } else selector_decode(pack, picked ? o2x_hangar_skin() : 0);
}

/* Confirm or undo without re-uploading the pack or replacing the saved palette. */
void o2x_selector_pick(bool picked)
{
    const s32 id = o2x_hangar_skin();
    if (!id) return;
    selector_decode(selector_pack(), picked ? id : 0);
    if (picked) skin_preview_fade(0);
}

/* 800F7994 */
u32 o2_selector_model_stage(u32 request)
{
    
    GUEST_FRAME(frame, 32);
    if (o2_fade_state(2) && request == 1) return 0;
    if (o2x_free_hangar()) o2x_hangar_load();
    const s32 mode = mem_r16s(mem_r32(K_MENU) + K_MODE);
    if (mode != 3) {
        u32 selector = mem_r32(K_SELECTOR);
        if (mode == 0) {
            const u32 source = mem_r32(selector + K_CURRENT_DESCRIPTOR);
            u32 first[4] = {};
            for (u32 i = 0; i < 4; ++i) first[i] = mem_r32(source + 4 * i);
            for (u32 i = 0; i < 4; ++i) mem_w32(selector + K_SAVED_DESCRIPTOR + 4 * i, first[i]);
            const u32 fifth = mem_r32(source + 16), sixth = mem_r32(source + 20);
            mem_w32(selector + K_SAVED_DESCRIPTOR + 16, fifth);
            mem_w32(selector + K_SAVED_DESCRIPTOR + 20, sixth);
            mem_w32(mem_r32(K_SELECTOR) + 0x120, 1);
        }
        selector = mem_r32(K_SELECTOR);
        mem_w32(selector + K_CURRENT_DESCRIPTOR, selector + K_SAVED_DESCRIPTOR);
        const u32 callback = mem_r32(K_MODEL_CALLBACKS + 4 * ((u32)(mem_r16s(mem_r32(K_MENU) + K_MODE))));
        call_by_address(callback, "prepare selector model for menu mode", 1, 0, 0, 0);
        return 0;
    }
    const u32 menu = mem_r32(K_MENU);
    const u32 group = o2_mission_aircraft_group_index(((u32)(mem_r16s(mem_r32(G_SCENE) + SC_MISSION))), mem_r32(menu + 0xC0));
    o2x_selector_model_load(false);
    o2_fade_set(2, 1, 0, 25);
    o2_fade_set(8, 1, 0, 25);
    const u32 selector = mem_r32(K_SELECTOR);
    if (mem_r32(selector + 0x120)) {
        mem_w32(selector + 12, selector + K_SAVED_DESCRIPTOR);
        mem_w32(selector + K_CURRENT_DESCRIPTOR, selector + K_SAVED_DESCRIPTOR);
        mem_w32(selector + 0x120, 0);
    } else mem_w32(selector + 12, mem_r32(selector + K_CURRENT_DESCRIPTOR));
    mem_w32(mem_r32(K_SELECTOR) + K_CURRENT_DESCRIPTOR, o2x_free_hangar() ? o2x_hangar_measures() : o2x_skin_measures(o2x_hangar_skin(), mem_r32(mem_r32(K_MENU) + 0xB8) + 24 * group, NULL));
    return 1;
}

/* 800FB10C */
u32 o2_selector_tick(void)
{
    
    GUEST_FRAME(frame, 32);
    wing_hangar_ahead();                /* (the mission, and in it the wingmen: wing_hangar.c) */
    pantry_tick(o2x_free_hangar());
    if (!(mem_r32(mem_r32(G_SCENE) + 0x96C) & 16u) && mem_r16s(mem_r32(K_SELECTOR)) != 5)
        o2_voice_control(1, 0);
    if (mem_r32(mem_r32(K_SELECTOR)) != 0x00020002u) {
        const u32 world = mem_r32(G_WORLD);
        draw_table_open(mem_r32(world + 16), 64);
        const u32 activeWorld = mem_r32(G_WORLD), menu = mem_r32(K_MENU);
        const u32 table = mem_r32(activeWorld + 16), parent = mem_r32(menu + 8) + 12;
        display_link_table(parent, table);
        o2_selector_model_tick();
    }
    const u32 state = mem_r16(mem_r32(K_SELECTOR));
    if (state == SELECTOR_WINGMEN) wing_hangar_tick();
    if (wing_hangar_shown()) wing_hangar_cards();
    else if (state - 3 < 3 || state == SELECTOR_WINGMEN) {
        if (state != SELECTOR_WINGMEN) o2_selector_variants_tick();     /* (else: that page is about to come up, or has gone) */
        const u32 menu = mem_r32(K_MENU);
        const u32 packet = o2_selector_cards(mem_r32(menu + 0x274), mem_r32(menu + 8));
        mem_w32(mem_r32(K_MENU) + 0x274, packet);
    }
    const u32 packet = o2_selector_chart(mem_r32(mem_r32(K_MENU) + 0x274));
    mem_w32(mem_r32(K_MENU) + 0x274, packet);
    const u32 callback = state == SELECTOR_WINGMEN ? 0 : mem_r32(K_SELECTOR_CALLBACKS + 4 * ((u32)(mem_r16s(mem_r32(K_SELECTOR)))));
    switch (callback) {
    case 0: break;                      /* (the wingmen's page) */
    case 0x800F9E68u: o2_selector_begin(); break;
    case 0x800F9EC8u: o2_selector_choose(); break;
    case 0x800FA4E4u: o2_selector_commit_tick(); break;
    case 0x800FA860u: o2_selector_fade_in(); break;
    case 0x800FA8E0u: o2_selector_confirm(); break;
    case 0x800FAA48u: o2_selector_exit(); break;
    case 0x800FABE8u: o2_selector_alloc(); break;
    case 0x800FB10Cu: o2_selector_tick(); break;
    default:
        if (callback >= 0x800F0000u && callback < 0x80110000u)
            unported(callback, "invalid selector callback table entry");
        call_by_address(callback, "selector callback outside o2_c", 0, 0, 0, 0);
    }
    /* (the simulator's hangar has no voice, and its loads need the disc) */
    return (mem_r32(mem_r32(G_SCENE) + 0x96C) & 16u) ? 1 : o2_voice_control(0, 0);
}
