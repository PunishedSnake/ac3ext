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

static void link(u32 ot, u32 p)
{
    mem_w32(p, (mem_r32(p) & 0xFF000000u) | (mem_r32(ot) & 0xFFFFFFu));
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (p & 0xFFFFFFu));
}

/* 800CD2F0 */
u32 o1_text_sprites(u32 x0, u32 y0, u32 text, u32 ot, u32 rgb, u32 flags)
{
    
    GUEST_FRAME(frame, 0x38);
    const s32 period = ((s16)(libc_strlen(text))) + 4;
    const u32 base[3] = {rgb & 0xFFu, (rgb >> 8) & 0xFFu, (rgb >> 16) & 0xFFu};
    
    auto clock(void) { return mem_r32s(mem_r32(K_SPRITES) + 0x20); }
    u32 x = 0, line = 0, index = 0;
    for (u32 at = text; mem_r8(at); ++at) {
        if (mem_r8(at) == '\n') {
            x = 0;
            ++line;
            continue;
        }
        if (mem_r8(at) - 0x21u >= 0x5Au) mem_w8(at, 0x20);
        const u32 c = mem_r8(at);
        if (c == 0x20) {
            x += (flags & 1) ? 4 : 6;
            ++index;
            continue;
        }
        u32 colour[3] = {base[0], base[1], base[2]};
        if (flags & 2)
            for (u32 k = 0; k < 3; ++k) {
                const s32 t = clock() % 120 - 60;
                colour[k] = base[k] + ((u32)((t < 0 ? -t : t) * ((s32)(base[k])) / 60)) - (base[k] >> 1);
            }
        const s32 position = ((s16)(index));
        if (flags & 4) {
            const s32 sweep = ((s32)(wrap_div(clock() / 4, period).hi));
            for (u32 k = 0; k < 3; ++k) colour[k] = position < sweep ? base[k] << 1 : base[k] >> 2;
        }
        if (flags & 8) {
            const s32 blink = ((s32)(wrap_div(clock() / 5, period).hi));
            for (u32 k = 0; k < 3; ++k) colour[k] = position == blink ? base[k] >> 2 : base[k] << 1;
        }
        const u32 sprite = mem_r32(mem_r32(K_SPRITES) + 8);
        for (u32 k = 0; k < 3; ++k) mem_w8(sprite + 4 + k, colour[k]);
        mem_w16(sprite + 8, (x & 0xFFu) + x0);
        mem_w16(sprite + 0xA, (line & 0xFFu) + y0);
        const s32 column = ((s32)(c)) - 0x41;
        const s32 rounded = column >= 0 ? column : ((s32)(c)) - 0x22;
        mem_w8(sprite + 0xC, ((u32)(column - ((rounded >> 5) << 5))) << 3);
        mem_w8(sprite + 0xD, ((u32)((((s32)(c)) - 0x21) >> 5)) * 14);
        link(ot, sprite);
        mem_w32(mem_r32(K_SPRITES) + 8, mem_r32(mem_r32(K_SPRITES) + 8) + 20);
        x += (flags & 1) ? mem_r8(K_WIDTHS + c - 0x21) : 6;
        ++index;
    }
    const u32 mode = mem_r32(mem_r32(K_SPRITES) + 0x14);
    link(ot, mode);
    mem_w32(mem_r32(K_SPRITES) + 0x14, mode + 12);
    return mode + 12;
}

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
    t1_flag(3, mem_r32(scene() + 0x394));
    t1_flag(5, (mem_r32(scene() + 0x124) & 0x10u) ? 1u : 0u);
    { const u32 pending = cd_pending(1); if (pending) return pending; }
    cd_request_stream(state() + 0x7C, 1, 0);
    return 0;
}
