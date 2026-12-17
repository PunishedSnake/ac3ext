/*
 * ports/exe_c/display_list.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/display_list.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DISPLAY_ENTRY_BYTES (16)

#define K_VISIBLE_FLAGS (0x14000u)

#define K_GROUND_SLOTS (0x800BCE4Cu)

static u32 special_model(s32 type)
{ return type == 43 ? 3u : type == 35 ? 4u : type == 36 ? 5u : 0u; }

static void display_entity(u32 out, u32 entity)
{
    mem_w8(out, mem_r8(entity + 4));
    mem_w8(out + 1, mem_r8(entity + 5));
    const u32 index = mem_r16(entity + 6);
    mem_w32(out + 8, entity + 8);
    mem_w16(out + 2, index);
    const u32 flags = mem_r32(entity);
    mem_w8(out + 6, 0);
    mem_w8(out + 7, 0);
    mem_w32(out + 12, flags);
    const u32 special = special_model(mem_r16s(entity + 72));
    if (special) mem_w8(out + 6, special);
}

/* 80067144 */
u32 display_aircraft_list(u32 out)
{
    
    const u32 view = mem_r32(mem_r32(G_WORLD) + 40);
    const u32 hidden = mem_r32(view + 196), selected = mem_r32(view + 200);
    for (u32 i = 0; i < 32; ++i) {
        const u32 entity = slot(i);
        if ((mem_r32(entity) & K_VISIBLE_FLAGS) != K_VISIBLE_FLAGS || hidden == i) continue;
        u32 kind = 1;
        if (mem_r8(entity + 5) & 1u) {
            kind = selected == i && (mem_r32(view + 80) & 6u) ? 2u : 4u;
        }
        mem_w8(out + 4, kind);
        display_entity(out, entity);
        mem_w8(out + 7, mem_r16s(entity + 72) == 25 ? 2u : 1u);
        mem_w8(out + 5, selected == i);
        out += K_DISPLAY_ENTRY_BYTES;
    }
    const u32 weapons = mem_r32(G_WEAPONS);
    {
        for (u32 live = mem_r32(weapons + 5448); live; live &= live - 1) {
            const u32 i = __builtin_ctz(live);
            const u32 weapon = weapons + 200 + 164 * i;
            mem_w8(out + 4, 1);
            const u32 model = mem_r8(weapon + 52);
            if (!model) continue;
            mem_w8(out, model + 23);
            mem_w8(out + 1, 0);
            mem_w32(out + 8, weapon + 28);
            mem_w32(out + 12, 0);
            mem_w8(out + 5, 0);
            mem_w8(out + 6, 0);
            mem_w8(out + 7, 0);
            if (mem_r8(weapon + 53) & 0x10u) mem_w8(out + 6, 1);
            if (mem_r8(weapon + 53) & 0x20u) mem_w8(out + 6, 2);
            out += K_DISPLAY_ENTRY_BYTES;
        }
    }
    mem_w8(out, 0xFF);
    return out;
}

/* 80067380 */
u32 display_ground_list(u32 out)
{
    
    const u32 view = mem_r32(mem_r32(G_WORLD) + 40);
    const u32 hidden = mem_r32(view + 196) - 32, selected = mem_r32(view + 200);
    const u32 ground = mem_r32(K_GROUND_SLOTS);
    for (u32 i = 0; i < 32; ++i) {
        const u32 entity = mem_r32(ground + 4 * i);
        if ((mem_r32(entity) & K_VISIBLE_FLAGS) != K_VISIBLE_FLAGS || hidden == i) continue;
        mem_w8(out + 4, (mem_r8(entity + 5) & 2u) ? 8u : 16u);
        display_entity(out, entity);
        mem_w8(out + 5, selected == i);
        out += K_DISPLAY_ENTRY_BYTES;
    }
    mem_w8(out, 0xFF);
    return out;
}
