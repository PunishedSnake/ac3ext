/*
 * ports/o2_c/result_loading.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/result_loading.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MENU (0x80112DC4u)

#define K_ADVANCE_PHASE (0x04000000u)

/* 800FB330 */
u32 o2_loading_progress(u32 packet)
{
    
    GUEST_FRAME(frame, 0x48);
    const u32 gradient = FRAME_AT(frame, 16);
    for (u32 vertex = 0; vertex < 4; ++vertex) {
        mem_w8(gradient + 16 + 4 * vertex, 229);
        mem_w8(gradient + 17 + 4 * vertex, 229);
        mem_w8(gradient + 18 + 4 * vertex, 213);
    }
    mem_w8(gradient + 19, 0);
    s32 fraction(u32 scale, u32 zeroBreak, u32 overflowBreak) {
        const u32 menu = mem_r32(K_MENU);
        const u32 total = mem_r32(menu + 0x1C8);
        const u32 numerator = wrap_mul(mem_r32(menu + 0x1CC), scale);
        if (!total) unported(zeroBreak, "loading progress divides by zero");
        if (total == 0xFFFFFFFFu && numerator == 0x80000000u)
            unported(overflowBreak, "loading progress division overflows");
        return ((s32)(wrap_div(numerator, total).lo));
    }
    s32 width = fraction(115, 0x800FB3C0u, 0x800FB3D8u);
    if (width >= 115) width = 114;
    else if (width < 0) width = 0;
    mem_w16(gradient, 192); mem_w16(gradient + 2, 420);
    mem_w16(gradient + 4, 192 + width); mem_w16(gradient + 6, 420);
    mem_w16(gradient + 8, 192); mem_w16(gradient + 10, 426);
    mem_w16(gradient + 12, 192 + width); mem_w16(gradient + 14, 426);
    packet = o2_poly_g4(gradient, packet, mem_r32(mem_r32(K_MENU) + 8));
    for (u32 indicator = 0; indicator < 6; ++indicator)
        o2_flag(indicator + 1, ((s32)(indicator)) < fraction(7, 0x800FB480u, 0x800FB498u));
    return packet;
}

/* 800FBD74 */
u32 o2_result_screen(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 scene = mem_r32(G_SCENE), flags = mem_r32(scene + 0x96C);
    if ((flags & 8) || (!mem_r8(scene + 0x957) && !(flags & 1))) return K_ADVANCE_PHASE;

    u32 menu = mem_r32(K_MENU);
    const u32 ot = mem_r32(menu + 4 * mem_r32(scene + 4));
    mem_w32(menu + 8, ot);
    gpu_clear_otag_r(ot, 16);
    const u32 parent = mem_r32(scene + 8);
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (mem_r32(parent) & 0x00FFFFFFu));
    mem_w32(parent, (mem_r32(parent) & 0xFF000000u) | ((ot + 60) & 0x00FFFFFFu));
    mem_w32(menu + 0x274, mem_r32(menu + 0x278 + 4 * mem_r32(scene + 4)));
    o2_text_frame(ot);
    o2_text_font(7);
    o2_text_semi(0xFFFFFFFFu);
    o2_text_fold(1, 1, 1);
    o2_text_frame_mode(1);
    o2_text_rgb(24, 184, 208);
    if (mem_r8(mem_r32(G_SCENE) + 0x957) == 1) {
        o2_text_at(202, 155);
        o2_text_printf(0x800CD678u, 0, 0, 0);
    }
    if (mem_r32(mem_r32(G_SCENE) + 0x96C) & 1) {
        o2_text_at(233, 145);
        o2_text_printf(0x800CD688u, 0, 0, 0);
    }
    const u32 currentScene = mem_r32(G_SCENE);
    if ((mem_r32(currentScene + 0x12C) & 16) && !(mem_r32(currentScene + 0x128) & 0x2F))
        return K_ADVANCE_PHASE;
    menu = mem_r32(K_MENU);
    const u32 timer = mem_r32(menu + 0x50);
    if (((s32)(timer)) <= 0) return K_ADVANCE_PHASE;
    mem_w32(menu + 0x50, timer - 1);
    const u32 packet = o2_screens_frame(mem_r32(menu + 0x274));
    mem_w32(mem_r32(K_MENU) + 0x274, packet);
    return 0;
}
