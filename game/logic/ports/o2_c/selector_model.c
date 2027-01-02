/*
 * ports/o2_c/selector_model.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/selector_model.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/screen_draw.h"
#include "logic/skins.h"

#define K_MENU (0x80112DC4u)
#define K_SELECTION (0x80112E30u)
#define K_MODEL_TABLE (0x80112C08u)

#define K_ZOOM (0xFC)
#define K_ANGLES (0x100)
#define K_CAMERA (0x28)

static s32 slideOffset(s32 fade)
{
    const s32 remaining = wrap_sub(25, fade);
    return wrap_mul(wrap_mul(-325, remaining), remaining) / 625;
}

static u32 selectedModel(void)
{
    const u32 selection = mem_r32(K_SELECTION);      /* (none yet: the first model) */
    return selection ? K_MODEL_TABLE + 8 * mem_r8(selection + 0x4000) : K_MODEL_TABLE;
}

/* 801084D0 */
u32 o2_selector_model_input(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 rates = FRAME_AT(frame, 16);
    for (u32 byte = 0; byte < 8; ++byte) mem_w8(rates + byte, 0);
    u32 buttons = mem_r32(mem_r32(G_SCENE) + 0x128), menu = mem_r32(K_MENU);
    if ((buttons & 0x200u) && mem_r32s(menu + K_ZOOM) > -0x200000)
        mem_w32(menu + K_ZOOM, mem_r32(menu + K_ZOOM) - 4096u);
    buttons = mem_r32(mem_r32(G_SCENE) + 0x128);
    menu = mem_r32(K_MENU);
    if ((buttons & 0x100u) && mem_r32s(menu + K_ZOOM) < -0x80000)
        mem_w32(menu + K_ZOOM, mem_r32(menu + K_ZOOM) + 4096u);
    buttons = mem_r32(mem_r32(G_SCENE) + 0x128);
    if (buttons & 8u) mem_w16(rates + 2, 128);
    if (buttons & 4u) mem_w16(rates + 2, ((u32)(-128)));
    if (buttons & 1u) mem_w16(rates, ((u32)(-128)));
    if (buttons & 2u) mem_w16(rates, 128);
    attitude_integrate(mem_r32(K_MENU) + K_ANGLES, rates);
    return 0;
}

/* 801085F8 */
u32 o2_selector_model_view(u32 mode)
{
    
    GUEST_FRAME(frame, 40);
    const s32 fade = o2_fade_value(2);
    const u32 model = selectedModel();
    const u32 variantSlot = mem_r16s(model + 4) == 0 ? 2u : 0u;
    if (mode > 2) return 2;
    if (mode == 1) {
        o2_selector_model_input();
        set_geom_offset(160, 240);
        const u32 menu = mem_r32(K_MENU);
        for (u32 component = 0; component < 3; ++component) {
            const u32 entity = mem_r32(mem_r32(G_SLOTS) + 4 * variantSlot);
            mem_w16(entity + 24 + 2 * component, mem_r16(menu + K_ANGLES + 2 * component));
        }
        const u32 world = mem_r32(G_WORLD);
        mem_w32(mem_r32(world + K_CAMERA) + 4, 0);
        mem_w32(mem_r32(world + K_CAMERA) + 8, mem_r32(menu + K_ZOOM));
    } else {
        set_geom_offset(((u32)(slideOffset(fade) + 80)), 132);
        const u32 slot = mode == 0 ? ((u32)(mem_r16s(selectedModel() + 2))) : 2u;
        if (slot >= 32) return 0;
        const u32 slots = mem_r32(G_SLOTS);
        mem_w16(mem_r32(slots + 4 * slot) + 24, 0);
        mem_w16(mem_r32(slots + 4 * slot) + 26, 4096);
        mem_w16(mem_r32(slots + 4 * slot) + 28, 0);
        const u32 world = mem_r32(G_WORLD);
        mem_w32(mem_r32(world + K_CAMERA) + 4, 0);
        mem_w32(mem_r32(world + K_CAMERA) + 8, 0xFFF00000u);
    }
    const u32 camera = mem_r32(mem_r32(G_WORLD) + K_CAMERA);
    mem_w32(camera + 12, 0);
    return camera;
}

/* 80108874 */
u32 o2_selector_model_draw(u32 animated)
{
    
    GUEST_FRAME(frame, 0x258);
    set_rot_matrix(mem_r32(G_WORLD) + 0x4C);
    set_trans_matrix(mem_r32(G_WORLD) + 0x4C);
    u32 world = mem_r32(G_WORLD);
    set_back_color(mem_r32(world + 0xAC), mem_r32(world + 0xB0), mem_r32(world + 0xB4));
    set_color_matrix(mem_r32(G_WORLD) + 0x8C);
    set_rot_matrix(mem_r32(G_WORLD) + 0x4C);
    set_trans_matrix(mem_r32(G_WORLD) + 0x4C);
    for (u32 dimension = 0; dimension < 3; ++dimension) {
        const u32 values[] = {320, 480, 250};
        mem_w16(mem_r32(mem_r32(G_WORLD) + K_CAMERA) + 0x20 + 2 * dimension, values[dimension]);
    }
    if (animated == 1) {
        const s32 fade = o2_fade_value(1);
        put_area(mem_r32(mem_r32(G_WORLD) + 16) + 0xFC, slideOffset(fade) + 23, 58, 155, 147);
    }
    world = mem_r32(G_WORLD);
    const u32 table = mem_r32(world + 16);
    put_mode(table + 4, 0, 0, 0);
    mem_w32(world + 20, o2_model_scene_draw(world + 0x244, table + 4, mem_r32(world + 20), FRAME_AT(frame, 24)));
    put_mode(table, 0, 1, 0);
    if (animated == 1) put_area(table, 0, 0, 320, 480);
    return 0;
}

/* 800F7BE8 */
u32 o2_selector_model_tick(void)
{
    
    GUEST_FRAME(frame, 24);
    if (!o2_fade_state(2)) return 0;
    o2_selector_model_view(2);
    o2_selector_model_draw(1);
    return 1;
}

/* 800F7C24 */
u32 o2_selector_palette_draw(u32 weight)
{
    skin_preview_fade(weight);
    const u32 menu = mem_r32(K_MENU), at = dr_pt_at(menu + 0xD8), wide = mem_r16(menu + 0xDC);
    const s32 rows = mem_r16s(menu + 0xDE);
    for (s32 row = 0; row < rows; ++row) {
        const u32 run = gr_pos();
        uint32_t *to = dr_upload(at + ((u32)row << 16), wide | 1u << 16);
        for (u32 i = 0; to && i < 16; ++i) {
            const u32 at_colour = 2 * (16 * (u32)row + i);
            const u32 from = mem_r16(mem_r32(menu + 0xD4) + at_colour), target = mem_r16(mem_r32(menu + 0xD0) + at_colour);
            u32 mixed = 0;
            for (u32 shift = 0; shift < 15; shift += 5) {
                const s32 first = (from >> shift) & 31u, last = (target >> shift) & 31u;
                mixed |= ((u32)(first + wrap_mul(last - first, ((s32)(weight))) / 25)) << shift;
            }
            if (i < wide) {
                if (i & 1) to[i / 2] |= mixed << 16;
                else to[i / 2] = mixed & 0xFFFFu;
            }
        }
        dr_put(mem_r32(mem_r32(G_WORLD) + 16), run);
    }
    return rows <= 0 ? (u32)rows : 0;
}

/* 800F9B10 */
u32 o2_selector_commit_variants(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 kSelector = 0x80112E10u;
    u32 scene = mem_r32(G_SCENE);
    const u32 aircraftKind = o2_aircraft_label(((u32)(mem_r16s(scene + SC_MISSION))), ((u32)(mem_r16s(scene + SC_AIRCRAFT))), 0, mem_r8(mem_r32(kSelector) + 20));
    if (aircraftKind < 6) mem_w8(mem_r32(G_SCENE) + 0x3A9, aircraftKind + 1);
    scene = mem_r32(G_SCENE);
    const u32 weaponKind = o2_aircraft_label(((u32)(mem_r16s(scene + SC_MISSION))), ((u32)(mem_r16s(scene + SC_AIRCRAFT))), 1, mem_r8(mem_r32(kSelector) + 21));
    if (weaponKind >= 9) return 0x800D0000u;
    const u32 weaponType[] = {0, 1, 2, 1, 4, 10, 7, 1, 6};
    const u32 weaponVariant[] = {0, 1, 2, 3, 4, 10, 7, 5, 6};
    mem_w8(mem_r32(G_SCENE) + 0x3AA, weaponType[weaponKind]);
    scene = mem_r32(G_SCENE);
    mem_w8(scene + 0x3AB, weaponVariant[weaponKind]);
    return weaponKind == 3 || weaponKind == 7 ? weaponVariant[weaponKind] : scene;
}
