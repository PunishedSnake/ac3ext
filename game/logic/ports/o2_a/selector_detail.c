/*
 * ports/o2_a/selector_detail.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/selector_detail.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_SELECTOR (0x80112DD0u)
#define K_SCREENS (0x80112DC0u)
#define K_VARIANTS (0x80109A90u)

static u32 selector(void)
{ return mem_r32(K_SELECTOR); }

static u32 flags(void)
{ return mem_r32(mem_r32(K_SCREENS) + 92); }

/* 800D013C */
u32 o2_selector_variant_input(void)
{
    
    GUEST_FRAME(frame, 40);
    const u32 original = selector(), id = mem_r8(original + 516 + 4 * mem_r8(original + 2) + mem_r8(original + 3));
    const u32 variants = K_VARIANTS + 12 * id;
    mem_w8(flags() + 51, 0);
    const s32 last = ((s32)(mem_r32(variants) - 1));
    const u32 current = mem_r8(selector() + 4);
    o2_flag(49, (((s32)(current)) < last ? 2u : 0u) | (current ? 1u : 0u));
    if (mem_r32(variants) != 0) {
        o2_selector_strips();
        if ((mem_r32(mem_r32(G_SCENE) + 300) & 2) && ((s32)(mem_r8(selector() + 4))) < last) {
            mem_w32(selector() + 600, 1); mem_w8(flags() + 51, 2); sound_play(61);
            const u32 target = selector(); mem_w8(target + 4, mem_r8(target + 4) + 1); mem_w8(flags() + 51, 2);
        }
        if ((mem_r32(mem_r32(G_SCENE) + 300) & 1) && mem_r8(selector() + 4) != 0) {
            mem_w32(selector() + 600, 2); mem_w8(flags() + 51, 1); sound_play(61);
            const u32 target = selector(); mem_w8(target + 4, mem_r8(target + 4) - 1); mem_w8(flags() + 51, 1);
        }
        if (o2_fade_state(5) == 0) o2_fade_set(5, 1, 0, 10);
        for (u32 side = 0; side < 2; ++side) {
            const u32 skin = mem_r8(selector() + 4), visible = mem_r8(variants + 4 + 2 * skin + side);
            mem_w8(flags() + 1 + side, visible);
            if (mem_r8(variants + 4 + 2 * mem_r8(selector() + 4) + side) && o2_fade_state(3 + side) == 0) {
                o2_fade_set(3 + side, 1, 0, 10); mem_w32(selector() + 604, side + 1);
            }
        }
        mem_w8(flags() + 3, mem_r8(selector() + 604));
    } else mem_w8(flags() + 3, 3);
    const u32 state = mem_r32(G_SCENE);
    if ((mem_r32(state + 300) & 32) && !(mem_r32(state + 296) & 0x5F)) {
        sound_play(59); mem_w8(selector(), 5);
        return 5;
    }
    return (mem_r32(state + 300) & 32) ? mem_r32(state + 296) & 0x5F : 0;
}
