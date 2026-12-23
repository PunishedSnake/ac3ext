/*
 * ports/exe_e/rounded_caps.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/rounded_caps.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"

/* The view turns about the end's whole pixel: what is drawn moves with the
 * end, as far into its pixel as it (corner_beside: draw.h). */
static Corner cap_corner(const Spot *p, u32 centre)
{
    const u32 frac = corner_beside(centre)->frac;
    return corner_on(p->ex + (s32)(frac & 15) * 256, p->ey + (s32)(frac >> 4) * 256, 0);
}

#define K_CIRCLE (0x800B7104u)

#define K_WIDTH (0)
#define K_COLOUR (4)
#define K_CODE (8)
#define K_CENTRE (12)
#define K_TANGENT0 (20)
#define K_TANGENT1 (28)

/* the view a turn about its axis, at the end's centre, its size the end's */
static void cap_view(u32 work, u32 endpoint)
{
    const u32 angle = mem_r32(K_CIRCLE + 4 * (mem_r32(work + 32) & 0xFFFu));
    const s32 width = mem_r16s(endpoint + K_WIDTH);
    geom_turn((s16)angle * width >> 12, ((s32)angle >> 16) * width >> 12);
    geom.move[0] = mem_r16s(endpoint + K_CENTRE);
    geom.move[1] = mem_r16s(endpoint + K_CENTRE + 2);
}

/* three points of the rim, packed at `at`, on the screen */
static void cap_points(Spot out[3], u32 at)
{
    const s32 h = mem_r16s(G_SCRATCH + 26);
    const V3 rim[3] = { v3(mem_r16s(at), mem_r16s(at + 2), h), v3(mem_r16s(at + 4), mem_r16s(at + 6), h), v3(mem_r16s(at + 8), mem_r16s(at + 10), h) };
    geom_project3(out, rim);
}

static void cap_quad(u32 word, u32 colour, u32 centre, Corner a, Corner b, Corner c)
{
    GsPoly *q = dr_poly(word);
    dr_rgb4(q, colour, word, word);
    dr_at4(q, NOTE_FRACTIONS, a, *corner_beside(centre), b, c);
}

/* 80091A70 */
void effect_round_disc(u32 work, u32 endpoint)
{
    
    GUEST_FRAME(frame, 56);
    if (!mem_r32(endpoint + K_WIDTH)) return;
    mem_w32(work + 40, 0x10000000u);
    const u32 outside = screen_outcode(endpoint + K_CENTRE);
    cap_view(work, endpoint);
    mem_w32(work + 44, 0x0EC8061Fu);
    mem_w32(work + 48, 0x0B500B50u);
    for (u32 wedge = 0; wedge < 8; ++wedge) {
        Spot at[3];
        cap_points(at, work + 40);
        const u32 colour = mem_r32(endpoint + K_COLOUR);
        if (wedge & 1u) {
            const u32 angle_bytes = 1024 * (wedge + 1);
            mem_w32(work + 40, mem_r32(K_CIRCLE + angle_bytes));
            mem_w32(work + 44, mem_r32(K_CIRCLE + angle_bytes + 1024));
            mem_w32(work + 48, mem_r32(K_CIRCLE + angle_bytes + 2048));
        } else {
            for (u32 i = 0; i < 3; ++i) mem_w16(work + 40 + 4 * i, 0u - mem_r16(work + 40 + 4 * i));
        }
        const u32 xy[3] = { at[0].xy, at[1].xy, at[2].xy };
        if (outside) {
            u32 shared_edge = outside;
            for (u32 i = 0; i < 3; ++i) mem_w32(work + 52 + 4 * i, xy[i]);
            for (u32 i = 0; i < 3 && shared_edge; ++i) shared_edge &= screen_outcode(work + 52 + 4 * i);
            if (shared_edge) continue;
        }
        const u32 centre = endpoint + K_CENTRE;
        cap_quad(0x3A030303u, colour, centre, cap_corner(&at[0], centre), cap_corner(&at[1], centre), cap_corner(&at[2], centre));
    }
}

/* 800916A8 */
void effect_round_end(u32 work, u32 endpoint)
{
    
    GUEST_FRAME(frame, 48);
    if (!mem_r32(endpoint + K_WIDTH)) {
        mem_w32(endpoint + K_CODE, screen_outcode(endpoint + K_CENTRE));
        mem_w32(endpoint + 24, mem_r32(endpoint + K_CODE));
        mem_w32(endpoint + 28, mem_r32(endpoint + K_CENTRE));
        mem_w32(endpoint + 16, mem_r32(endpoint + 24));
        mem_w32(endpoint + 20, mem_r32(endpoint + 28));
        *corner_beside(endpoint + K_TANGENT0) = *corner_beside(endpoint + K_TANGENT1) = *corner_beside(endpoint + K_CENTRE);
        return;
    }
    u32 outside = screen_outcode(endpoint + K_CENTRE);
    cap_view(work, endpoint);
    Spot first_point, at[3];
    geom_project(&first_point, v3(0, 4096, mem_r16s(G_SCRATCH + 26)));
    mem_w32(endpoint + K_CODE, outside);
    const s32 sweep = mem_r32s(work + 36);
    const s32 twice_sweep = wrap_add(sweep, sweep);
    s32 third(s32 value) {
        return wrap_sub(((s32)(wrap_mult(value, 0x55555556).hi)), value >> 31);
    }
    mem_w32(work + 44, mem_r32(K_CIRCLE + 4 * (((u32)(third(twice_sweep))) & 0xFFFu)));
    mem_w32(work + 48, mem_r32(K_CIRCLE + 4 * (((u32)(sweep)) & 0xFFFu)));
    mem_w32(work + 40, mem_r32(K_CIRCLE + 4 * (((u32)(third(sweep))) & 0xFFFu)));
    mem_w32(work + 52, first_point.xy);
    u32 clip_mask = ((u32)(mem_r16s(work + 44)));
    cap_points(at, work + 40);
    const u32 centre = endpoint + K_CENTRE;
    const Corner start = cap_corner(&first_point, centre), near_rim = cap_corner(&at[0], centre), far_rim = cap_corner(&at[1], centre);
    *corner_beside(endpoint + K_TANGENT0) = cap_corner(&at[2], centre);
    for (u32 i = 0; i < 3; ++i) mem_w16(work + 40 + 4 * i, 0u - mem_r16(work + 40 + 4 * i));
    if (outside) mem_w32(work + 64, screen_outcode(work + 52));
    mem_w32(work + 56, at[0].xy);
    mem_w32(work + 60, at[1].xy);
    mem_w32(endpoint + K_TANGENT0, at[2].xy);
    u32 tangent_code = screen_outcode(endpoint + K_TANGENT0);
    cap_points(at, work + 40);
    mem_w32(endpoint + 16, tangent_code);
    if (outside) {
        clip_mask = screen_outcode(work + 56);
        mem_w32(work + 68, clip_mask);
        clip_mask &= outside & tangent_code;
        if (clip_mask) clip_mask &= screen_outcode(work + 60);
    }
    const Corner back_near = cap_corner(&at[0], centre), back_far = cap_corner(&at[1], centre);
    *corner_beside(endpoint + K_TANGENT1) = cap_corner(&at[2], centre);
    void emit(Corner first, Corner second, Corner third_point) {
        cap_quad(0x3A020202u, mem_r32(endpoint + K_COLOUR), centre, first, second, third_point);
    }
    if (!(outside & clip_mask)) {
        emit(*corner_beside(endpoint + K_TANGENT0), far_rim, near_rim);
        tangent_code = mem_r32(work + 60);
        clip_mask = mem_r32(work + 56);
    }
    mem_w32(work + 60, at[0].xy);
    u32 shared = outside & tangent_code;
    if (outside) {
        outside &= screen_outcode(work + 60);
        tangent_code = mem_r32(work + 64);
        clip_mask = mem_r32(work + 68);
        shared = outside & tangent_code;
    }
    if (!(shared & clip_mask)) {
        emit(near_rim, start, back_near);
    }
    mem_w32(work + 56, at[1].xy);
    mem_w32(endpoint + K_TANGENT1, at[2].xy);
    const u32 last_code = screen_outcode(endpoint + K_TANGENT1);
    outside &= last_code;
    mem_w32(endpoint + 24, last_code);
    if (!outside || !(outside & screen_outcode(work + 56)))
        emit(*corner_beside(endpoint + K_TANGENT1), back_far, back_near);
}
