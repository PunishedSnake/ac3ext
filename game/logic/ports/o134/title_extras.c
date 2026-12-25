/*
 * ports/o134/title_extras.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/title_extras.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_STATE (0x800DD9D0u)

#define K_SPRITES (0x800DDA18u)

#define K_WIDTHS (0x800DD288u)

static u32 state(void)
{ return mem_r32(K_STATE); }

static u32 scene(void)
{ return mem_r32(G_SCENE); }

/* 800CE290 */
u32 o1_transition_step(void)
{
    
    GUEST_FRAME(frame, 0x18);
    u32 result = 0;
    call_address(mem_r32(0x800DD914u + 4 * mem_r32(state() + 0xE0)), 0, 0, 0, 0, &(result));
    if (result & 1) mem_w32(state() + 0xE0, mem_r32(state() + 0xE0) + 1);
    if (result & 2) {
        mem_w8(state() + 0x58, 1);
        return 1;
    }
    if (result & 4) mem_w32(state() + 0xE0, 1);
    const u32 flow = t1_flow();
    if (mem_r32s(state() + 0xE0) >= 2) {
        o1_screen_text_select(0x400036);
        o1_animation_command(4, 4);
    }
    static const u32 kPrompt[7] = {0, 0x49, 0x46, 0x47, 0x65, 0x66, 0};
    if (flow < 1 || flow > 6) return 6;
    const u32 out = o1_animation_command(1, kPrompt[flow]);
    return flow == 6 ? out : 6;
}

/* 800D3B3C */
u32 o1_saved_account_run(void)
{
    
    GUEST_FRAME(frame, 0x18);
    const u32 place = mem_r8(state() + 0xD3);
    if (place <= 1) {
        const s32 t = mem_r32s(scene() + 0x20);
        const s32 a = (t - ((t < 0 ? t + 0x3F : t) >> 6 << 6)) << 6;
        const s32 x = place ? 0x33 : 0x46, y = place ? 0x18D : 0x19A;
        mem_w32(state() + 8, t1_logo(x, y, a, mem_r32(state() + 8)));
    }
    {
        const u32 st = state();
        const u32 table = mem_r32(0x800DD66Cu + 4u * ((u32)(mem_r16s(st + 0x4C))));
        u32 ignored = 0;
        call_address(mem_r32(table + 4u * ((u32)(mem_r16s(st + 0x4E)))), st, 0, 0, 0, &(ignored));
    }
    t1_new_pilot();
    t1_new_flags(0, 0);
    t1_flag(0x11, mem_r8(state() + 0xD0));
    t1_flag(0x10, mem_r8(state() + 0xD1) == 1 ? 2u : mem_r8(state() + 0x5A));
    t1_flag(3, level_shown(mem_r32(scene() + 0x394)));
    t1_flag(5, (mem_r32(scene() + 0x124) & 0x10u) ? 1u : 0u);
    { const u32 pending = cd_pending(1); if (pending) return pending; }
    cd_request_stream(state() + 0x7C, 1, 0);
    return 0;
}
