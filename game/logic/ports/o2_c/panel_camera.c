/*
 * ports/o2_c/panel_camera.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/panel_camera.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 800FC148 */
u32 o2_panel_scene_alloc(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 kMenu = 0x80112DC4u, kEffects = 0x800BCE4Cu;   /* menu record; effects table pointer */
    u32 menu = mem_r32(kMenu);
    mem_w16(menu + 0xD8, 1008); mem_w16(menu + 0xDA, 248);
    mem_w16(menu + 0xDC, 16); mem_w16(menu + 0xDE, 8);
    mem_w32(mem_r32(kMenu) + 0xD0, mem_alloc(256));
    menu = mem_r32(kMenu);
    const u32 paletteBytes = ((u32)(mem_r16s(menu + 0xDE))) << 5;
    mem_w32(mem_r32(kMenu) + 0xD4, mem_alloc(paletteBytes));
    for (u32 bank = 0; bank < 2; ++bank) {
        mem_w32(mem_r32(G_WORLD) + 0x18 + 4 * bank, mem_alloc(256));
        mem_w32(mem_r32(G_WORLD) + 0x20 + 4 * bank, mem_alloc(0x4800));
    }
    const u32 world = mem_r32(G_WORLD), bank = mem_r32(mem_r32(G_SCENE) + 4);
    mem_w32(world + 16, mem_r32(world + 0x18 + 4 * bank));
    mem_w32(world + 20, mem_r32(world + 0x20 + 4 * bank));
    const u32 tables = mem_alloc(256);
    mem_w32(G_SLOTS, tables);
    mem_w32(kEffects, tables + 128);
    for (u32 slot = 0; slot < 32; ++slot) {
        const u32 entity = mem_alloc(slot < 2 ? 88 : 92);
        mem_w32(mem_r32(G_SLOTS) + 4 * slot, entity);
        mem_w32(entity, 0);
    }
    for (u32 slot = 0; slot < 32; ++slot) {
        const u32 entity = mem_r32(mem_r32(G_SLOTS) + 4 * slot);
        mem_w8(entity + 5, 0);
        mem_w16(entity + 6, 0);
    }
    for (u32 effect = 0; effect < 32; ++effect) {
        const u32 record = mem_alloc(148);
        mem_w32(mem_r32(kEffects) + 4 * effect, record);
        mem_w32(record, 0);
    }
    /* Reserve the guest pointer table and its records in one allocation. */
    enum { RECORDS = 64, BYTES = 28, TABLE = RECORDS * 4 };
    const u32 base = mem_alloc(TABLE + RECORDS * BYTES);
    if (!base) return 1;
    for (u32 record = 0; record < RECORDS; ++record)
        mem_w32(base + 4 * record, base + TABLE + record * BYTES);
    mem_w32(world + 0x250, base);
    return 0;
}

/* 800FC488 */
u32 o2_panel_camera_init(void)
{
    
    GUEST_FRAME(frame, 40);
    const u32 angles = FRAME_AT(frame, 24);
    for (u32 byte = 0; byte < 8; ++byte) mem_w8(angles + byte, 0);
    u32 world = mem_r32(G_WORLD);
    mem_w32(world + 0x28, world + 0xB8);
    mem_w32(FRAME_AT(frame, 16), angles);
    view_init(mem_r32(world + 0x28), 200, 8000, 28000, angles);
    o2_panel_lighting();
    world = mem_r32(G_WORLD);
    const u32 camera = mem_r32(world + 0x28);
    mem_w32(camera + 4, 0); mem_w32(camera + 8, 0xFFE00000u); mem_w32(camera + 12, 0);
    mem_w16(camera + 20, 0xF000); mem_w16(camera + 22, 0); mem_w16(camera + 24, 0);
    for (size_t _i1 = 0; _i1 < 6; ++_i1) { const u32 offset = ((const u32[]){0x48u, 0x44u, 0x40u, 0x68u, 0x64u, 0x60u})[_i1]; mem_w32(world + offset, 0); }
    rot_matrix_yxz(camera + 20, world + 0x2C);
    world = mem_r32(G_WORLD);
    transpose_matrix(world + 0x2C, world + 0x4C);
    o2_aircraft_light_half(mem_r32(G_WORLD) + 0x4C);
    set_geom_offset(0, 0);
    set_geom_screen(mem_r16s(mem_r32(mem_r32(G_WORLD) + 0x28) + 0x24));
    return 0;
}

/* 800FC37C */
u32 o2_panel_lighting(void)
{
    
    GUEST_FRAME(frame, 88);
    const u32 world = mem_r32(G_WORLD);
    const u32 kLightMatrix = 0x6C, kColourMatrix = 0x8C, kBackColour = 0xAC;
    const u32 vector = FRAME_AT(frame, 16), angles = FRAME_AT(frame, 24), rotation = FRAME_AT(frame, 32);
    mem_w16(vector, 0);
    mem_w16(vector + 2, 0);
    mem_w16(vector + 4, 4096);
    for (u32 row = 0; row < 3; ++row)
        for (u32 column = 0; column < 3; ++column)
            mem_w16(world + kColourMatrix + 6 * row + 2 * column, column == 0 ? 2048 : 0);
    for (u32 component = 0; component < 9; ++component)
        mem_w16(world + kLightMatrix + 2 * component, 0);
    for (u32 channel = 0; channel < 3; ++channel) mem_w32(world + kBackColour + 4 * channel, 84);
    for (u32 component = 0; component < 3; ++component) mem_w16(angles + 2 * component, 0);
    rot_matrix_yxz_fast(angles, rotation);
    apply_matrix_sv(rotation, vector, world + kLightMatrix);
    for (u32 component = 0; component < 3; ++component) mem_w16(angles + 2 * component, 0);
    rot_matrix_yxz_fast(angles, rotation);
    return apply_matrix_sv(rotation, vector, world + kLightMatrix + 6);
}
