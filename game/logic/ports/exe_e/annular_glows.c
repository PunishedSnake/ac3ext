/*
 * ports/exe_e/annular_glows.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/annular_glows.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_CIRCLE (0x800B7104u)

static void save_view(Gte* gte, u32 work)
{
    for (u32 component = 0; component < 8; ++component) mem_w32(work + 4 * component, gte_cfc2(component));
}

static void restore_view(Gte* gte, u32 work)
{
    for (u32 component = 0; component < 8; ++component) gte_ctc2(component, mem_r32(work + 4 * component));
}

static void circle_vertex(u32 vertex, u32 phase)
{
    const u32 circle = mem_r32(K_CIRCLE + 4 * (phase & 4095));
    mem_w16(vertex + 4, circle >> 16);
    mem_w16(vertex, circle);
}

/* 8008CD80 */
u32 annular_glow_setup(u32 work, u32 shift, s32 focal)
{
    
    GUEST_FRAME(frame, 40);
    const u32 x = wrap_shl(((u32)(mem_r16s(work + 32))), shift);
    const u32 y = wrap_shl(((u32)(mem_r16s(work + 34))), shift);
    const u32 z = wrap_shl(((u32)(mem_r16s(work + 36))), shift);
    gte_mtc2(0, (x & 65535) | (y << 16)); gte_mtc2(1, z);
    const u32 phase = mem_r32(work + 44);
    const u32 radius = mem_r32(work + 40);
    gte_op(0x180001u);
    const u32 circle = mem_r32(K_CIRCLE + 4 * (phase & 4095));
    const s32 scaled_radius = ((s32)(wrap_shl(radius, shift)));
    const s32 sine = wrap_mul(((s16)(circle)), scaled_radius) >> 12;
    const s32 cosine = wrap_mul(((s16)(circle >> 16)), scaled_radius) >> 12;
    const s32 projected_radius = wrap_mul(focal, scaled_radius);
    mem_w16(work + 56, scaled_radius);
    const s32 depth = ((s32)(gte_mfc2(27)));
    const s32 bucket_depth = wrap_sar(depth, shift);
    if (((u32)(bucket_depth)) - 31u >= 0x77D9u) return 0;
    if (!depth) unported(0x8008CE58u, "annular glow has zero depth");
    if (depth == -1 && projected_radius == ((s32)(0x80000000u)))
        unported(0x8008CE70u, "annular glow division overflow");
    const s32 size = ((s32)(wrap_div(projected_radius, depth).lo));
    if (size < 3) return 0;
    mem_w32(work + 84, gte_mfc2(14)); mem_w32(work + 80, bucket_depth >> 3);
    mem_w16(work + 52, sine); mem_w16(work + 60, wrap_neg(sine));
    mem_w16(work + 64, cosine); mem_w16(work + 48, cosine);
    mem_w16(work + 62, 0); mem_w16(work + 58, 0);
    mem_w16(work + 54, 0); mem_w16(work + 50, 0);
    const u32 centre_x = gte_mfc2(25), centre_y = gte_mfc2(26);
    particle_compose_rotation(work + 48);
    gte_ctc2(5, centre_x); gte_ctc2(6, centre_y); gte_ctc2(7, ((u32)(depth)));
    return ((u32)(size));
}

/* 8008CEFC */
u32 annular_glow_draw(u32 context, u32 work, s32 segments, s32 offset, u32 unchanged_result)
{
    
    GUEST_FRAME(frame, 24);
    if (segments <= 0) return unchanged_result;
    const u32 start = mem_r32(context + 4);
    u32 packet = start + 8;
    mem_w32(start + 4, 0xE1000240u);
    mem_w32(start, (packet & 0x00FFFFFFu) | 0x01000000u);
    const u32 centre = mem_r32(work + 84);
    mem_w32(work + 88, 0); mem_w16(work + 92, 4096);
    const u32 half_circle = mem_r32(K_CIRCLE + ((((u32)(offset)) << 1) & 0x3FFCu));
    mem_w16(work + 98, 64); mem_w16(work + 100, half_circle >> 16); mem_w16(work + 96, half_circle);
    const u32 full_circle = mem_r32(K_CIRCLE + 4 * (((u32)(offset)) & 4095));
    mem_w16(work + 106, 150); mem_w16(work + 108, full_circle >> 16); mem_w16(work + 104, full_circle);
    const u32 step = ((u32)(4096 / segments));
    u32 phase = 0;
    for (s32 segment = 0; segment < segments; ++segment) {
        for (u32 vertex = 0; vertex < 3; ++vertex) {
            gte_mtc2(2 * vertex, mem_r32(work + 88 + 8 * vertex));
            gte_mtc2(2 * vertex + 1, mem_r32(work + 92 + 8 * vertex));
        }
        phase += step;
        mem_w32(packet + 24, centre);
        gte_op(0x280030u);
        circle_vertex(work + 88, phase);
        circle_vertex(work + 96, phase + ((u32)(offset >> 1)));
        circle_vertex(work + 104, phase + ((u32)(offset)));
        mem_w32(packet, ((packet + 36) & 0x00FFFFFFu) | 0x08000000u);
        mem_w32(packet + 4, 0x3A242828u); mem_w32(packet + 12, 0x001C1F1Fu);
        mem_w32(packet + 20, 0x00050707u); mem_w32(packet + 28, 0x00010303u);
        mem_w32(packet + 8, gte_mfc2(12)); mem_w32(packet + 16, gte_mfc2(13));
        mem_w32(packet + 32, gte_mfc2(14));
        packet += 36;
    }
    mem_w32(packet, 0x01000000u); mem_w32(packet + 4, 0xE1000220u);
    const u32 bucket = mem_r32(context) + 4 * mem_r32(work + 80);
    const u32 link = ((u32)(mem_r8(bucket))) | (((u32)(mem_r8(bucket + 1))) << 8) | (((u32)(mem_r8(bucket + 2))) << 16);
    for (u32 byte = 0; byte < 3; ++byte) mem_w8(packet + byte, link >> (8 * byte));
    const u32 head = mem_r32(context + 4);
    for (u32 byte = 0; byte < 3; ++byte) mem_w8(bucket + byte, head >> (8 * byte));
    mem_w32(context + 4, packet + 8);
    return packet + 8;
}

/* 8008D140 */
u32 draw_central_annular_glow(u32 context)
{
    
    GUEST_FRAME(frame, 32);
    const u32 work = context + 16, tick = mem_r32(mem_r32(G_SCENE) + 40);
    save_view(&(g_gte), work);
    mem_w16(work + 34, ((u32)(-1))); mem_w16(work + 36, 4); mem_w16(work + 32, 0);
    mem_w32(work + 40, 40); mem_w32(work + 44, tick * 513u);
    const u32 visible = annular_glow_setup(work, mem_r32(context + 12), ((s32)(gte_cfc2(26))));
    if (!visible) return 0;
    const u32 next = annular_glow_draw(context, work, 3, 341, 0);
    restore_view(&(g_gte), work);
    return next;
}

/* 8008D244 */
u32 draw_small_annular_glow(u32 context)
{
    
    GUEST_FRAME(frame, 32);
    const u32 work = context + 16, tick = mem_r32(mem_r32(G_SCENE) + 40);
    save_view(&(g_gte), work);
    mem_w16(work + 34, ((u32)(-1))); mem_w16(work + 36, 2); mem_w16(work + 32, 0);
    mem_w32(work + 40, 36); mem_w32(work + 44, tick * 513u);
    const u32 visible = annular_glow_setup(work, mem_r32(context + 12), ((s32)(gte_cfc2(26))));
    if (!visible) return 0;
    const u32 next = annular_glow_draw(context, work, 5, 318, 0);
    restore_view(&(g_gte), work);
    return next;
}

/* 8008D348 */
u32 draw_paired_annular_glows(u32 context)
{
    
    GUEST_FRAME(frame, 40);
    const u32 work = context + 16, tick = mem_r32(mem_r32(G_SCENE) + 40);
    const s32 focal = ((s32)(gte_cfc2(26)));
    const u32 shift = mem_r32(context + 12);
    save_view(&(g_gte), work);
    mem_w16(work + 32, 40); mem_w16(work + 34, ((u32)(-15))); mem_w16(work + 36, 0);
    mem_w32(work + 40, 37); mem_w32(work + 44, tick * 511u);
    if (!annular_glow_setup(work, shift, focal)) return 0;
    annular_glow_draw(context, work, 3, -318, 0);
    restore_view(&(g_gte), work);
    const u32 opposite_phase = 1000u - mem_r32(work + 44);
    mem_w16(work + 32, 0u - mem_r16(work + 32)); mem_w32(work + 44, opposite_phase);
    if (!annular_glow_setup(work, shift, focal)) return 0;
    const u32 next = annular_glow_draw(context, work, 3, 318, 0);
    restore_view(&(g_gte), work);
    return next;
}
