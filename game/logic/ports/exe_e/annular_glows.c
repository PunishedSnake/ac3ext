/*
 * ports/exe_e/annular_glows.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/annular_glows.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"

#define K_CIRCLE (0x800B7104u)

static void circle_vertex(u32 vertex, u32 phase)
{
    const u32 circle = mem_r32(K_CIRCLE + 4 * (phase & 4095));
    mem_w16(vertex + 4, circle >> 16);
    mem_w16(vertex, circle);
}

static Corner s_centre;         /* where the glow being drawn is */

/* 8008CD80 */
u32 annular_glow_setup(u32 work, u32 shift, s32 focal)
{
    
    GUEST_FRAME(frame, 40);
    const u32 x = wrap_shl(((u32)(mem_r16s(work + 32))), shift);
    const u32 y = wrap_shl(((u32)(mem_r16s(work + 34))), shift);
    const u32 z = wrap_shl(((u32)(mem_r16s(work + 36))), shift);
    Spot at;
    geom_project(&at, v3((s16)x, (s16)y, (s16)z));
    const u32 phase = mem_r32(work + 44);
    const u32 radius = mem_r32(work + 40);
    const u32 circle = mem_r32(K_CIRCLE + 4 * (phase & 4095));
    const s32 scaled_radius = ((s32)(wrap_shl(radius, shift)));
    const s32 sine = wrap_mul(((s16)(circle)), scaled_radius) >> 12;
    const s32 cosine = wrap_mul(((s16)(circle >> 16)), scaled_radius) >> 12;
    const s32 projected_radius = wrap_mul(focal, scaled_radius);
    mem_w16(work + 56, scaled_radius);
    const s32 depth = at.view.z;
    const s32 bucket_depth = wrap_sar(depth, shift);
    if (((u32)(bucket_depth)) - 31u >= 0x77D9u) return 0;
    if (!depth) unported(0x8008CE58u, "annular glow has zero depth");
    if (depth == -1 && projected_radius == ((s32)(0x80000000u)))
        unported(0x8008CE70u, "annular glow division overflow");
    const s32 size = ((s32)(wrap_div(projected_radius, depth).lo));
    if (size < 3) return 0;
    s_centre = corner_at(&at, 0); mem_w32(work + 84, at.xy); mem_w32(work + 80, bucket_depth >> 3);
    mem_w16(work + 52, sine); mem_w16(work + 60, wrap_neg(sine));
    mem_w16(work + 64, cosine); mem_w16(work + 48, cosine);
    mem_w16(work + 62, 0); mem_w16(work + 58, 0);
    mem_w16(work + 54, 0); mem_w16(work + 50, 0);
    particle_compose_rotation(work + 48);
    geom_move(at.view.x, at.view.y, depth);
    return ((u32)(size));
}

/* 8008CEFC */
u32 annular_glow_draw(u32 context, u32 work, s32 segments, s32 offset, u32 unchanged_result)
{
    
    GUEST_FRAME(frame, 24);
    if (segments <= 0) return unchanged_result;
    const u32 run = gr_pos();
    dr_state(0xE1000240u);
    mem_w32(work + 88, 0); mem_w16(work + 92, 4096);
    const u32 half_circle = mem_r32(K_CIRCLE + ((((u32)(offset)) << 1) & 0x3FFCu));
    mem_w16(work + 98, 64); mem_w16(work + 100, half_circle >> 16); mem_w16(work + 96, half_circle);
    const u32 full_circle = mem_r32(K_CIRCLE + 4 * (((u32)(offset)) & 4095));
    mem_w16(work + 106, 150); mem_w16(work + 108, full_circle >> 16); mem_w16(work + 104, full_circle);
    const u32 step = ((u32)(4096 / segments));
    u32 phase = 0;
    for (s32 segment = 0; segment < segments; ++segment) {
        const V3 rim[3] = { v3_at(work + 88), v3_at(work + 96), v3_at(work + 104) };
        Spot at[3];
        geom_project3(at, rim);
        phase += step;
        circle_vertex(work + 88, phase);
        circle_vertex(work + 96, phase + ((u32)(offset >> 1)));
        circle_vertex(work + 104, phase + ((u32)(offset)));
        GsPoly *q = dr_poly(0x3A242828u);
        dr_rgb4(q, 0x001C1F1Fu, 0x00050707u, 0x00010303u);
        dr_at4(q, NOTE_FRACTIONS, corner_at(&at[0], 0), corner_at(&at[1], 0), s_centre, corner_at(&at[2], 0));
    }
    dr_state(0xE1000220u);
    mem_w32(context + 4, dr_link(mem_r32(context) + 4 * mem_r32(work + 80), run, mem_r32(context + 4)));
    return mem_r32(context + 4);
}

/* 8008D140 */
u32 draw_central_annular_glow(u32 context)
{
    
    GUEST_FRAME(frame, 32);
    const u32 work = context + 16, tick = mem_r32(mem_r32(G_SCENE) + 40);
    geom_view_put(work);
    mem_w16(work + 34, ((u32)(-1))); mem_w16(work + 36, 4); mem_w16(work + 32, 0);
    mem_w32(work + 40, 40); mem_w32(work + 44, tick * 513u);
    const u32 visible = annular_glow_setup(work, mem_r32(context + 12), (s16)geom.h);
    if (!visible) return 0;
    const u32 next = annular_glow_draw(context, work, 3, 341, 0);
    geom_view_at(work);
    return next;
}

/* 8008D244 */
u32 draw_small_annular_glow(u32 context)
{
    
    GUEST_FRAME(frame, 32);
    const u32 work = context + 16, tick = mem_r32(mem_r32(G_SCENE) + 40);
    geom_view_put(work);
    mem_w16(work + 34, ((u32)(-1))); mem_w16(work + 36, 2); mem_w16(work + 32, 0);
    mem_w32(work + 40, 36); mem_w32(work + 44, tick * 513u);
    const u32 visible = annular_glow_setup(work, mem_r32(context + 12), (s16)geom.h);
    if (!visible) return 0;
    const u32 next = annular_glow_draw(context, work, 5, 318, 0);
    geom_view_at(work);
    return next;
}

/* 8008D348 */
u32 draw_paired_annular_glows(u32 context)
{
    
    GUEST_FRAME(frame, 40);
    const u32 work = context + 16, tick = mem_r32(mem_r32(G_SCENE) + 40);
    const s32 focal = (s16)geom.h;
    const u32 shift = mem_r32(context + 12);
    geom_view_put(work);
    mem_w16(work + 32, 40); mem_w16(work + 34, ((u32)(-15))); mem_w16(work + 36, 0);
    mem_w32(work + 40, 37); mem_w32(work + 44, tick * 511u);
    if (!annular_glow_setup(work, shift, focal)) return 0;
    annular_glow_draw(context, work, 3, -318, 0);
    geom_view_at(work);
    const u32 opposite_phase = 1000u - mem_r32(work + 44);
    mem_w16(work + 32, 0u - mem_r16(work + 32)); mem_w32(work + 44, opposite_phase);
    if (!annular_glow_setup(work, shift, focal)) return 0;
    const u32 next = annular_glow_draw(context, work, 3, 318, 0);
    geom_view_at(work);
    return next;
}
