/*
 * ports/o2_c/aircraft_tables.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/aircraft_tables.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/planes.h"
#include "logic/port.h"

#define K_MISSION_AIRCRAFT (0x80111784u)

#define K_AIRCRAFT_VARIANTS (0x80111A54u)

#define K_MENU (0x80112DC4u)

#define K_AIRCRAFT_UNLOCKED (0x974)

static const u32 K_GROUP_START[] = {10, 1, 18, 26, 31};

static const u32 K_GROUP_END[] = {18, 10, 26, 31, 37};

static bool free_selection(void)
{ return o2x_free_hangar(); }

static bool alternate_variant(u32 mission)
{
    return mission == 14 || mission == 28 || mission == 29 || mission == 43 || mission == 44;
}

/* 800FE6E0 */
u32 o2_aircraft_group(u32 mission, s32 aircraft)
{
    
    if (free_selection()) {
        if (aircraft < 10) return 1;
        if (aircraft < 18) return 0;
        if (aircraft < 26) return 2;
        if (aircraft < 31) return 3;
        return 4;
    }
    if (mission >= 60) mission = 0;
    return mem_r32(K_MISSION_AIRCRAFT + 12 * mission);
}

/* 800FE8D8 */
s32 o2_aircraft_id(u32 mission, u32 index)
{
    
    if (free_selection()) {
        return o2x_hangar_id(index);
    }
    if (mission >= 60) mission = 0;
    if (index >= 7) index = 0;
    const u32 id = mem_r8(K_MISSION_AIRCRAFT + 12 * mission + 5 + index);
    return id < PLANE_FIRST ? (s32)id : 0;
}

/* what the story lets him choose from on a mission; how many */
u32 o2_story_aircraft(u32 mission, u8 id[7])
{
    const u32 record = K_MISSION_AIRCRAFT + 12 * (mission < 60 ? mission : 0), n = AC3_MIN(mem_r8(record + 4), 7u);
    u32 count = 0;
    for (u32 k = 0; k < n; ++k) {
        const u32 aircraft = mem_r8(record + 5 + k);
        if (aircraft && aircraft < PLANE_FIRST) id[count++] = (u8)aircraft;
    }
    return count;
}

/* 800FE950 */
u32 o2_aircraft_unlock_mission(u32 mission)
{
    
    if (mission >= 60) mission = 0;
    const u32 record = K_MISSION_AIRCRAFT + 12 * mission;
    const u32 count = AC3_MIN(mem_r8(record + 4), 7u);
    for (u32 index = 0; index < count; ++index) {
        const u32 aircraft = mem_r8(record + 5 + index);
        if (!aircraft || aircraft >= PLANE_FIRST) continue;
        mem_w8(mem_r32(G_SCENE) + K_AIRCRAFT_UNLOCKED + aircraft, 1);
    }
    return count ? 0 : record;
}

/* 800FE9C0 */
u32 o2_aircraft_variant(u32 mission, u32 aircraft, u32 mode)
{
    
    if (aircraft >= 37) aircraft = 0;
    if (mode == 0) return plane_choice(aircraft, 0);
    if (mission == 13) return 1;
    u32 variant = plane_choice(aircraft, 1);
    if (mission == 42) return variant;
    if (free_selection()) {
        ++variant;
        if (mission != 32 && mission != 47 && mission != 53 && mission != 55
            && (mem_r32(mem_r32(K_MENU) + 0x26C) & 8)) ++variant;
    } else if (alternate_variant(mission)) {
        ++variant;
    }
    return variant;
}

/* 800FEAD4 */
u32 o2_aircraft_default_variant(u32 mission, u32 aircraft, u32 mode)
{
    
    if (aircraft >= 37) aircraft = 0;
    u32 bank, value;
    if (mode == 0) {
        value = plane_choice(aircraft, 2);
        bank = 4;
    } else {
        if (mission == 13) return 0;
        if (alternate_variant(mission)) return plane_choice(aircraft, 1);
        value = plane_choice(aircraft, 3);
        bank = 8;
    }
    for (u32 index = 0; index < 4; ++index)
        if (plane_choice(aircraft, bank + index) == value) return index;
    return 0;
}

/* 800FE668 */
u32 o2_aircraft_group_index(u32 mission, u32 aircraft)
{
    
    GUEST_FRAME(frame, 24);
    const u32 group = o2_aircraft_group(mission, ((s32)(aircraft)));
    return group < 5 ? aircraft - K_GROUP_START[group] : aircraft;
}

/* 800FE764 */
u32 o2_aircraft_count(u32 mission, u32 group)
{
    
    if (mission >= 60) mission = 0;
    if (!free_selection()) return AC3_MIN(mem_r8(K_MISSION_AIRCRAFT + 12 * mission + 4), 7u);
    if (group >= 5) return 0;
    const u32 scene = mem_r32(G_SCENE);
    u32 count = 0;
    for (u32 aircraft = K_GROUP_START[group]; aircraft < K_GROUP_END[group]; ++aircraft)
        if (mem_r8(scene + K_AIRCRAFT_UNLOCKED + aircraft) == 1) ++count;
    return count;
}

/* 800FE864 */
u32 o2_mission_aircraft_group_index(u32 mission, u32 index)
{
    
    GUEST_FRAME(frame, 24);
    if (free_selection()) return o2x_hangar_model();
    if (mission >= 60) mission = 0;
    if (index >= 7) index = 0;
    return o2_aircraft_group_index(mission, mem_r8(K_MISSION_AIRCRAFT + 12 * mission + 5 + index));
}

/* 800FEC84 */
u32 o2_aircraft_unlock_variants(u32 mission)
{
    
    if (mission >= 60) mission = 0;
    if (mission == 13) mem_w8(mem_r32(G_SCENE) + 0x9C2, 1);
    else if (alternate_variant(mission)) mem_w8(mem_r32(G_SCENE) + 0x9C1, 1);
    const u32 record = K_MISSION_AIRCRAFT + 12 * mission;
    const u32 count = AC3_MIN(mem_r8(record + 4), 7u);
    for (u32 index = 0; index < count; ++index) {
        const u32 aircraft = mem_r8(record + 5 + index);
        if (aircraft < 1 || aircraft >= 37) continue;
        const u32 variants = K_AIRCRAFT_VARIANTS + 12 * aircraft;
        for (u32 bank = 0; bank < 2; ++bank) {
            const u32 n = AC3_MIN(mem_r8(variants + bank), 4u);
            for (u32 i = 0; i < n; ++i) {
                const u32 value = mem_r8(variants + 4 + bank * 4 + i);
                if (value < (bank ? 9u : 6u))
                    mem_w8(mem_r32(G_SCENE) + (bank ? 0x9BA : 0x9B4) + value, 1);
            }
        }
    }
    return count ? count + 12 * mission : record;
}
