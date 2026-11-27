/*
 * ports/o134/profile_data.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/profile_data.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_CARDS (0x800DDA48u)

/* 800D4658 */
u32 o1_profile_pack(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 pilot = mem_r32(G_SCENE) + 2396, profile = mem_r32(mem_r32(K_CARDS) + 788);
    mem_w32(profile + 276, mem_r32(pilot + 1744));
    mem_w8(profile + 275, mem_r8(mem_r32(G_SCENE) + 908));
    mem_w8(profile + 274, mem_r8(mem_r32(G_SCENE) + 916));
    for (u32 mission = 0; mission < 60; ++mission) {
        mem_w16(profile + 4 + 2 * mission, mem_r16(pilot + 584 + 2 * mission));
        mem_w8(profile + 154 + mission, mem_r8(pilot + 1264 + 4 * mission));
        mem_w8(profile + 214 + mission, mem_r8(pilot + 1504 + 4 * mission));
        mem_w8(profile + 280, mem_r8(mem_r32(G_SCENE) + 910));
        mem_w8(profile + 281, mem_r8(mem_r32(G_SCENE) + 937));
        mem_w8(profile + 282, mem_r8(mem_r32(G_SCENE) + 938));
        mem_w8(profile + 283, mem_r8(mem_r32(G_SCENE) + 939));
    }
    for (u32 pair = 0; pair < 30; ++pair) {
        const u32 low = mem_r8(pilot + 944 + 2 * pair), high = mem_r8(pilot + 945 + 2 * pair);
        mem_w8(profile + 124 + pair, (low & 15u) | ((high & 15u) << 4));
    }
    for (u32 i = 100; i > 0; --i) mem_w8(profile + 284 + i - 1, 0);
    return 0;
}

/* 800D4DF4 */
u32 o1_profile_unpack(u32 rank)
{
    
    const u32 profile = mem_r32(mem_r32(K_CARDS) + 764 + 4 * (rank & 255u));
    const u32 pilot = mem_r32(G_SCENE) + 2396;
    mem_w8(pilot + 1, rank);
    const u32 ticks = mem_r32(profile + 276), scene = mem_r32(G_SCENE);
    mem_w32(pilot + 1744, ticks); mem_w16(scene + 908, mem_r8(profile + 275));
    mem_w32(scene + 916, mem_r8(profile + 274));
    for (u32 mission = 0; mission < 60; ++mission) {
        mem_w16(pilot + 584 + 2 * mission, mem_r16(profile + 4 + 2 * mission));
        mem_w8(pilot + 944 + mission, mem_r8(profile + 124 + mission));
        mem_w32(pilot + 1264 + 4 * mission, mem_r8(profile + 154 + mission));
        const u32 extra = mem_r8(profile + 214 + mission), currentScene = mem_r32(G_SCENE);
        mem_w32(pilot + 1504 + 4 * mission, extra);
        mem_w16(currentScene + 910, mem_r8(profile + 280));
        mem_w8(currentScene + 937, mem_r8(profile + 281));
        mem_w8(mem_r32(G_SCENE) + 938, mem_r8(profile + 282));
        mem_w8(mem_r32(G_SCENE) + 939, mem_r8(profile + 283));
    }
    for (u32 pair = 0; pair < 30; ++pair) {
        mem_w8(pilot + 944 + 2 * pair, mem_r8(profile + 124 + pair) & 15u);
        mem_w8(pilot + 945 + 2 * pair, mem_r8(profile + 124 + pair) >> 4);
    }
    return 0;
}

/* 800D73B8 */
u32 o1_profile_write(u32 slot, u32 pilot, u32 rank, u32 reset)
{
    
    GUEST_FRAME(frame, 40);
    if (!t1_cards_idle()) return 0;
    t1_io_begin();
    if (!mem_r8(mem_r32(K_CARDS) + 822)) {
        const u32 profile = mem_r32(mem_r32(K_CARDS) + 788), sum = t1_save_sum(profile, 94);
        const u32 cards = mem_r32(K_CARDS);
        mem_w32(mem_r32(cards + 788), sum);
        const u32 file = psx_file_open(cards + 692 + 26 * slot, 0x8002);
        mem_w32(mem_r32(K_CARDS) + 60, file);
        if (file == 0xFFFFFFFFu) return ((u32)(t1_io_retry()));
        psx_file_lseek(file, 4224 + 2304 * pilot + 384 * rank, 0);
        const u32 current = mem_r32(K_CARDS);
        psx_file_write(mem_r32(current + 60), mem_r32(current + 788), 384);
        mem_w8(mem_r32(K_CARDS) + 822, 1);
    }
    const s32 event = t1_card_wait(4, slot, 0);
    if (event == -1) return 0;
    psx_file_close(mem_r32(mem_r32(K_CARDS) + 60)); mem_w8(mem_r32(K_CARDS) + 822, 0);
    if (event) return ((u32)(t1_io_retry()));
    if (reset == 1) t1_card_flags_reset();
    return 1;
}
