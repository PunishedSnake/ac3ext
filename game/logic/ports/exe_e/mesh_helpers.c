/*
 * ports/exe_e/mesh_helpers.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/mesh_helpers.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"

Corner g_corner_beside[256];    /* (draw.h) */

static u32 packed_outcode(u32 screen)
{
    const s32 x = ((s16)(screen)), y = ((s16)(screen >> 16));
    return (x < -160 ? 1u : x > 160 ? 2u : 0u) | (y < -120 ? 4u : y > 120 ? 8u : 0u);
}

/* 800963F8 */
u32 quad_exceeds_gpu_span(u32 a, u32 b, u32 c, u32 d)
{
    
    const s32 ya = ((s16)(a >> 16)), yb = ((s16)(b >> 16));
    const s32 yc = ((s16)(c >> 16)), yd = ((s16)(d >> 16));
    if (AC3_MAX_LIST(ya, yb, yc, yd) - AC3_MIN_LIST(ya, yb, yc, yd) >= 512) return 1;
    const s32 xa = ((s16)(a)), xb = ((s16)(b));
    const s32 xc = ((s16)(c)), xd = ((s16)(d));
    return AC3_MAX_LIST(xa, xb, xc, xd) - AC3_MIN_LIST(xa, xb, xc, xd) >= 1024 ? 1u : 0u;
}

/* 80096518 */
u32 mesh_vertex_midpoint(u32 out, u32 a, u32 b)
{
    
    for (u32 axis = 0; axis < 3; ++axis) mem_w16(out + 2 * axis, (mem_r16s(a + 2 * axis) + mem_r16s(b + 2 * axis)) >> 1);
    const u32 kEvenBytes = 0x00FF00FFu, kOddBytes = 0xFF00FF00u;
    const u32 colour_a = mem_r32(a + 12), colour_b = mem_r32(b + 12);
    const u32 even = (((colour_a & kEvenBytes) + (colour_b & kEvenBytes)) >> 1) & kEvenBytes;
    const u32 odd = (((colour_a & kOddBytes) + (colour_b & kOddBytes)) >> 1) & kOddBytes;
    mem_w32(out + 12, even | odd);
    const u32 uv_a = mem_r16(a + 18), uv_b = mem_r16(b + 18);
    const u32 uv_low = ((uv_a & kEvenBytes) + (uv_b & kEvenBytes)) >> 1;
    const u32 uv_high = (((uv_a & kOddBytes) + (uv_b & kOddBytes)) >> 1) & 0xFF00u;
    mem_w16(out + 18, uv_low | uv_high);
    return uv_high;
}

/* 8009757C */
u32 sky_ring_project(u32 out, u32 points, s32 level, u32 colour)
{
    
    GUEST_FRAME(frame, 48);
    const s32 cosine = rcos(level < 9 ? wrap_mul(100, level) : 862);
    const s32 scale = level < 9 ? wrap_mul(508, level) : 4096;
    const s32 depth = wrap_sub(cosine, cosine >> 2);
    const u32 first = out;
    for (u32 vertex = 0; vertex < 24; ++vertex, out += 16, points += 4) {
        const s32 x = wrap_mul(scale, -mem_r16s(points + 2));
        const s32 y = wrap_mul(scale, -mem_r16s(points));
        const u32 packed = (((u32)(x >> 12)) & 65535) | (((u32)(y >> 12)) << 16);
        V3 point = v3((s16)packed, (s32)packed >> 16, (s16)depth);
        Spot at;
        geom_project(&at, point);
        mem_w16(out + 8, x >> 16); mem_w16(out + 10, ((s32)(packed)) >> 20);
        if (!spot_ok(&at)) {
            mem_w32(out, 0xFFFFFFFFu);
        } else {
            mem_w32(out + 4, at.xy);
            *corner_beside(out) = corner_at(&at, 0);
            point.z = (s16)-cosine;
            mem_w32(out, screen_outcode(out + 4));
            mem_w32(out + 12, lit(colour, point));
        }
    }
    const u32 code = mem_r32(first), screen = mem_r32(first + 4), uv = mem_r32(first + 8), shade = mem_r32(first + 12);
    mem_w32(out, code); mem_w32(out + 4, screen); mem_w32(out + 8, uv); mem_w32(out + 12, shade);
    *corner_beside(out) = *corner_beside(first);
    return 0;
}

/* 8009830C */
u32 mesh_ring_project(u32 mesh, u32 out, u32 depth, u32 colour)
{
    
    GUEST_FRAME(frame, 40);
    const V3 middle = in_view(v3(0, 0, (s16)depth));
    if (middle.z < -2048) {
        for (s32 vertex = 19; vertex >= 0; --vertex) mem_w32(out + 12 * ((u32)(vertex)), 0xFFFFFFFFu);
        return 0xFFFFFFFFu;
    }
    geom_move(middle.x, middle.y, middle.z);
    const u32 first = out;
    for (u32 vertex = 0; vertex < 20; ++vertex, out += 12) {
        Spot at;
        geom_project(&at, v3(mem_r16s(mesh + 76 + 4 * vertex), mem_r16s(mesh + 78 + 4 * vertex), 0));
        if (!spot_ok(&at)) {
            mem_w32(out, 0xFFFFFFFFu);
        } else {
            mem_w32(out + 4, at.xy);
            *corner_beside(out) = corner_at(&at, 0);
            mem_w32(out, screen_outcode(out + 4)); mem_w32(out + 8, hazed(colour, at.fog));
        }
    }
    const u32 code = mem_r32(first), screen = mem_r32(first + 4), shade = mem_r32(first + 8);
    mem_w32(out, code); mem_w32(out + 4, screen); mem_w32(out + 8, shade);
    *corner_beside(out) = *corner_beside(first);
    return 0;
}

/* 80098714 */
u32 mesh_slice_project(u32 mesh, u32 out, u32 slice, u32 colour)
{
    
    const u32 x = mem_r32(mesh + 32), z = mem_r32(mesh + 40), y = mem_r32(mesh + 36);
    const s32 depth = ((s32)(z + 8192u - (slice << 10)));
    const s32 distance = depth < 0 ? wrap_neg(depth) : depth;
    const s32 taper = wrap_sub(4096, wrap_mul(3840, distance) / 8192);
    const s32 high = (s16)(wrap_mul(((s32)(y)), taper) / 4096);
    s32 screen_x = wrap_mul(((s32)(x - 8192u)), taper);
    for (u32 vertex = 0; vertex < 16; ++vertex, out += 12) {
        Spot at;
        geom_project(&at, v3((s16)(screen_x / 4096), high, (s16)depth));
        screen_x = wrap_add(screen_x, ((s32)(((u32)(taper)) << 10)));
        if (!spot_ok(&at)) {
            mem_w32(out, 0xFFFFFFFFu);
        } else {
            mem_w32(out + 4, at.xy);
            mem_w32(out, packed_outcode(at.xy)); mem_w32(out + 8, hazed(colour, at.fog));
        }
    }
    mem_w32(out, 0xFFFFFFFFu);
    return 0xFFFFFFFFu;
}
