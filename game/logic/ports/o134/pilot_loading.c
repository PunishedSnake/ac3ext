/*
 * ports/o134/pilot_loading.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/pilot_loading.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_CARDS (0x800DDA48u)
#define K_STATE (0x800DD9D0u)
#define K_DISPLAY (0x800BCE48u)

#define K_PILOT_OFFSET (2396)
#define K_LOADED_SAVE (760)

/* 800D4808 */
u32 o1_pilot_load(u32 rankOut)
{
    
    GUEST_FRAME(frame, 40);
    const u32 save = mem_r32(mem_r32(K_CARDS) + K_LOADED_SAVE), pilot = mem_r32(G_SCENE) + K_PILOT_OFFSET;
    mem_w8(rankOut, mem_r8(save + 20));
    libc_strcpy(mem_r32(G_SCENE) + 2376, mem_r32(mem_r32(K_CARDS) + K_LOADED_SAVE) + 8);
    mem_w32(mem_r32(G_SCENE) + 2408, mem_r32(mem_r32(mem_r32(K_CARDS) + K_LOADED_SAVE) + 4));
    const u32 packedScores[] = {0x22, 0x9A, 0x112, 0x18A};
    const u32 pilotScores[] = {0x68, 0xE0, 0x158, 0x1D0};
    for (u32 mission = 0; mission < 60; ++mission)
        for (u32 family = 0; family < 4; ++family)
            mem_w16(pilot + pilotScores[family] + 2 * mission, mem_r16(save + packedScores[family] + 2 * mission));
    const u32 packedRanks[] = {0x202, 0x220, 0x23E, 0x25C};
    const u32 pilotRanks[] = {0x2C0, 0x2FC, 0x338, 0x374};
    for (u32 pair = 0; pair < 30; ++pair)
        for (u32 half = 0; half < 2; ++half)
            for (u32 family = 0; family < 4; ++family)
                mem_w8(pilot + pilotRanks[family] + 2 * pair + half, (mem_r8(save + packedRanks[family] + pair) >> (4 * half)) & 15u);
    mem_w32(pilot + 0x6D4, ((u32)(mem_r16s(save + 0x2C0))));
    mem_w32(pilot + 0x6D8, ((u32)(mem_r16s(save + 0x2C2)))); mem_w8(pilot + 1, mem_r8(save + 20));
    for (u32 member = 0; member < 6; ++member) {
        const u32 source = save + 0x2C4 + 0x44 * member, scene = mem_r32(G_SCENE);
        for (u32 i = 0; i < 20; ++i) mem_w16(scene + 0x172 + 0x5C * member + 2 * i, mem_r16(source + 2 * i));
        const u32 destination = mem_r32(G_SCENE) + 0x19C + 0x5C * member;
        const u32 a = mem_r32(source + 40), b = mem_r32(source + 44), c = mem_r32(source + 48), d = mem_r32(source + 52);
        mem_w32(destination, a); mem_w32(destination + 4, b); mem_w32(destination + 8, c); mem_w32(destination + 12, d);
        const u32 e = mem_r32(source + 56), f = mem_r32(source + 60);
        mem_w32(destination + 16, e); mem_w32(destination + 20, f); mem_w32(destination + 24, mem_r32(source + 64));
    }
    {
        const u32 scene = mem_r32(G_SCENE), flags = mem_r32(scene + 288);
        mem_w32(scene + 288, mem_r8(save + 1124) ? flags & ~4u : flags | 4u);
    }
    const u32 cards = mem_r32(K_CARDS), display = mem_r32(K_DISPLAY);
    mem_w32(display + 8, ((u32)(mem_r16s(mem_r32(cards + K_LOADED_SAVE) + 1120))));
    mem_w32(display + 12, ((u32)(mem_r16s(mem_r32(cards + K_LOADED_SAVE) + 1122))));
    mem_w8(mem_r32(G_SCENE) + 920, mem_r8(save + 1117));
    mem_w8(mem_r32(G_SCENE) + 921, mem_r8(save + 1118));
    mem_w8(mem_r32(G_SCENE) + 922, mem_r8(save + 1116));
    req_stereo_set(mem_r8(mem_r32(G_SCENE) + 922) & 1u); req_volume_apply();
    void unpackBits(u32 packedOffset, u32 destinationOffset, u32 bytes, u32 bits) {
        const u32 values = 8 / bits, mask = (1u << bits) - 1u;
        for (u32 i = 0; i < bytes; ++i)
            for (u32 value = 0; value < values; ++value)
                mem_w8(pilot + destinationOffset + values * i + value, (mem_r8(save + packedOffset + i) >> (bits * value)) & mask);
    }
    unpackBits(0x1A, 0x18, 8, 1); unpackBits(0x18, 0x58, 2, 1);
    unpackBits(0x27A, 0x3EC, 20, 2); unpackBits(0x28E, 0x43C, 45, 2);
    {
        const u32 scene = mem_r32(G_SCENE), value = mem_r8(scene + 924);
        mem_w8(scene + 924, mem_r32(save + 1128) & 1u ? value | 1u : value & 254u);
    }
    for (u32 bit = 1; bit <= 2; ++bit) {
        const u32 enabled = mem_r32(save + 1128) & (1u << bit), scene = mem_r32(G_SCENE), flags = mem_r32(scene + 288);
        mem_w32(scene + 288, enabled ? flags | (1u << (bit - 1)) : flags & ~(1u << (bit - 1)));
    }
    mem_w8(mem_r32(G_SCENE) + 2394, mem_r32(save + 1128) & 8u ? 1u : 0u);
    game_options_pilot_loaded();        /* (saved in the Mission Simulator after the record: logic/game_options.c) */
    const u32 currentDisplay = mem_r32(K_DISPLAY), flags = mem_r32(currentDisplay);
    mem_w32(currentDisplay, flags | 2u);
    return flags | 2u;
}

/* 800D2994 */
u32 o1_saved_pilot_load(void)
{
    
    GUEST_FRAME(frame, 24);
    o1_save_slot_load(mem_r8(mem_r32(K_STATE) + 93)); o1_pilot_load(mem_r32(K_STATE) + 95);
    const u32 scene = mem_r32(G_SCENE), state = mem_r32(K_STATE);
    mem_w32(scene + 2404, mem_r32(scene + 2404) & ~1u);
    const u32 timer = mem_r16(state + 78) + 1u; mem_w16(state + 78, timer);
    return timer;
}

/* 800D1300 */
u32 o1_account_directory_write_poll(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 state = mem_r32(K_STATE);
    const s32 result = t1_save_dir(mem_r8(state + 90), mem_r8(state + 93), 1);
    if (result == -1) {
        mem_w16(mem_r32(K_STATE) + 78, mem_r16(mem_r32(K_STATE) + 78) + 2);
        t1_flag(1, 40); o1_screen_text_select(0x20016); o1_animation_history_push(35); o1_marker_mode(0);
    } else if (result == 1) {
        o1_save_name_to_scene(); t1_pilot_serialise();
        const u32 current = mem_r32(K_STATE), timer = mem_r16(current + 78) + 1u;
        mem_w16(current + 78, timer); return timer;
    }
    return 1;
}

/* 800D13B8 */
u32 o1_account_pilot_write_poll(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 state = mem_r32(K_STATE);
    const s32 result = t1_save_pilot(mem_r8(state + 90), mem_r8(state + 93), 6, 1);
    if (result == -1) {
        mem_w16(mem_r32(K_STATE) + 78, mem_r16(mem_r32(K_STATE) + 78) + 1);
        t1_flag(1, 40); o1_screen_text_select(0x20056); o1_animation_history_push(35); o1_marker_mode(0);
    } else if (result == 1) {
        const u32 current = mem_r32(K_STATE);
        mem_w32(current + 136, 120); mem_w16(current + 78, mem_r16(current + 78) + 2); t1_stats_reset();
        mem_w16(mem_r32(G_SCENE) + 2388, 2); mem_w16(mem_r32(K_STATE) + 16, 0);
        return o1_animation_history_push(36);
    }
    return 1;
}
