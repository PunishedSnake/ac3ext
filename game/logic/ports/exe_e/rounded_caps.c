/*
 * ports/exe_e/rounded_caps.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/rounded_caps.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"

#define K_CIRCLE (0x800B7104u)

#define K_WIDTH (0)
#define K_COLOUR (4)
#define K_CODE (8)
#define K_CENTRE (12)
#define K_TANGENT0 (20)
#define K_TANGENT1 (28)

static void cap_rotation(void)
{
    const u32 sine = gte_mfc2(25), cosine = gte_mfc2(26) & 0xFFFFu;
    gte_ctc2(0, cosine | ((0u - sine) << 16));
    gte_ctc2(2, cosine);
    gte_ctc2(1, sine << 16);
    gte_ctc2(3, 0);
    gte_ctc2(4, 4096);
}

static void cap_quad(u32 word, u32 colour, u32 centre, u32 a, u32 b, u32 c)
{
    GsPoly *q = dr_poly(word);
    dr_rgb4(q, colour, word, word);
    dr_xy4(q, a, centre, b, c);
}

/* 80091A70 */
void effect_round_disc(u32 work, u32 endpoint)
{
    
    GUEST_FRAME(frame, 56);
    const u32 width = mem_r32(endpoint + K_WIDTH), centre = mem_r32(endpoint + K_CENTRE);
    if (!width) return;
    gte_ctc2(5, ((u32)(((s16)(centre)))));
    gte_ctc2(6, ((u32)(((s32)(centre)) >> 16)));
    const u32 angle = mem_r32(K_CIRCLE + 4 * (mem_r32(work + 32) & 0xFFFu));
    gte_mtc2(8, width);
    gte_mtc2(9, ((u32)(((s16)(angle)))));
    gte_mtc2(10, ((u32)(((s32)(angle)) >> 16)));
    mem_w32(work + 40, 0x10000000u);
    gte_op(0x198003Du);
    const u32 outside = screen_outcode(endpoint + K_CENTRE);
    cap_rotation();
    mem_w32(work + 44, 0x0EC8061Fu);
    mem_w32(work + 48, 0x0B500B50u);
    for (u32 wedge = 0; wedge < 8; ++wedge) {
        gte_mtc2(0, mem_r32(work + 40));
        gte_mtc2(2, mem_r32(work + 44));
        gte_mtc2(4, mem_r32(work + 48));
        const u32 colour = mem_r32(endpoint + K_COLOUR), origin = mem_r32(endpoint + K_CENTRE);
        gte_op(0x280030u);
        if (wedge & 1u) {
            const u32 angle_bytes = 1024 * (wedge + 1);
            mem_w32(work + 40, mem_r32(K_CIRCLE + angle_bytes));
            mem_w32(work + 44, mem_r32(K_CIRCLE + angle_bytes + 1024));
            mem_w32(work + 48, mem_r32(K_CIRCLE + angle_bytes + 2048));
        } else {
            for (u32 i = 0; i < 3; ++i) mem_w16(work + 40 + 4 * i, 0u - mem_r16(work + 40 + 4 * i));
        }
        const u32 xy[3] = { gte_mfc2(12), gte_mfc2(13), gte_mfc2(14) };
        if (outside) {
            u32 shared_edge = outside;
            for (u32 i = 0; i < 3; ++i) mem_w32(work + 52 + 4 * i, xy[i]);
            for (u32 i = 0; i < 3 && shared_edge; ++i) shared_edge &= screen_outcode(work + 52 + 4 * i);
            if (shared_edge) continue;
        }
        cap_quad(0x3A030303u, colour, origin, xy[0], xy[1], xy[2]);
    }
}

/* 800916A8 */
void effect_round_end(u32 work, u32 endpoint)
{
    
    GUEST_FRAME(frame, 48);
    const u32 width = mem_r32(endpoint), centre = mem_r32(endpoint + K_CENTRE);
    if (!width) {
        mem_w32(endpoint + K_CODE, screen_outcode(endpoint + K_CENTRE));
        mem_w32(endpoint + 24, mem_r32(endpoint + K_CODE));
        mem_w32(endpoint + 28, mem_r32(endpoint + K_CENTRE));
        mem_w32(endpoint + 16, mem_r32(endpoint + 24));
        mem_w32(endpoint + 20, mem_r32(endpoint + 28));
        return;
    }
    gte_ctc2(5, ((u32)(((s16)(centre)))));
    gte_ctc2(6, ((u32)(((s32)(centre)) >> 16)));
    const u32 angle = mem_r32(K_CIRCLE + 4 * (mem_r32(work + 32) & 0xFFFu));
    gte_mtc2(8, width);
    gte_mtc2(9, ((u32)(((s16)(angle)))));
    gte_mtc2(10, ((u32)(((s32)(angle)) >> 16)));
    gte_op(0x198003Du);
    u32 outside = screen_outcode(endpoint + K_CENTRE);
    u32 clip_mask = gte_mfc2(25);
    cap_rotation();
    gte_mtc2(0, 0x10000000u);
    mem_w32(endpoint + K_CODE, outside);
    const s32 sweep = mem_r32s(work + 36);
    gte_op(0x180001u);
    const s32 twice_sweep = wrap_add(sweep, sweep);
    s32 third(s32 value) {
        return wrap_sub(((s32)(wrap_mult(value, 0x55555556).hi)), value >> 31);
    }
    mem_w32(work + 44, mem_r32(K_CIRCLE + 4 * (((u32)(third(twice_sweep))) & 0xFFFu)));
    mem_w32(work + 48, mem_r32(K_CIRCLE + 4 * (((u32)(sweep)) & 0xFFFu)));
    mem_w32(work + 40, mem_r32(K_CIRCLE + 4 * (((u32)(third(sweep))) & 0xFFFu)));
    mem_w32(work + 52, gte_mfc2(14));
    for (u32 i = 0; i < 3; ++i) gte_mtc2(2 * i, mem_r32(work + 40 + 4 * i));
    clip_mask = ((u32)(mem_r16s(work + 44)));
    gte_op(0x280030u);
    for (u32 i = 0; i < 3; ++i) mem_w16(work + 40 + 4 * i, 0u - mem_r16(work + 40 + 4 * i));
    if (outside) mem_w32(work + 64, screen_outcode(work + 52));
    mem_w32(work + 56, gte_mfc2(12));
    mem_w32(work + 60, gte_mfc2(13));
    mem_w32(endpoint + K_TANGENT0, gte_mfc2(14));
    for (u32 i = 0; i < 3; ++i) gte_mtc2(2 * i, mem_r32(work + 40 + 4 * i));
    u32 tangent_code = screen_outcode(endpoint + K_TANGENT0);
    gte_op(0x280030u);
    mem_w32(endpoint + 16, tangent_code);
    if (outside) {
        clip_mask = screen_outcode(work + 56);
        mem_w32(work + 68, clip_mask);
        clip_mask &= outside & tangent_code;
        if (clip_mask) clip_mask &= screen_outcode(work + 60);
    }
    void emit(u32 first, u32 second, u32 third_point) {
        cap_quad(0x3A020202u, mem_r32(endpoint + K_COLOUR), mem_r32(endpoint + K_CENTRE), first, second, third_point);
    }
    if (!(outside & clip_mask)) {
        emit(mem_r32(endpoint + K_TANGENT0), mem_r32(work + 60), mem_r32(work + 56));
        tangent_code = mem_r32(work + 60);
        clip_mask = mem_r32(work + 56);
    }
    mem_w32(work + 60, gte_mfc2(12));
    u32 shared = outside & tangent_code;
    if (outside) {
        outside &= screen_outcode(work + 60);
        tangent_code = mem_r32(work + 64);
        clip_mask = mem_r32(work + 68);
        shared = outside & tangent_code;
    }
    if (!(shared & clip_mask)) {
        emit(mem_r32(work + 56), mem_r32(work + 52), mem_r32(work + 60));
    }
    mem_w32(work + 56, gte_mfc2(13));
    mem_w32(endpoint + K_TANGENT1, gte_mfc2(14));
    const u32 last_code = screen_outcode(endpoint + K_TANGENT1);
    outside &= last_code;
    mem_w32(endpoint + 24, last_code);
    if (!outside || !(outside & screen_outcode(work + 56)))
        emit(mem_r32(endpoint + K_TANGENT1), mem_r32(work + 56), mem_r32(work + 60));
}
