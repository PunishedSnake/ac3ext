/*
 * ports/exe_e/subdivide.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/subdivide.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"

/* 80096630 */
u32 subdivide_terrain_quad(u32 corners, u32 work, u32 draw, s32 levels)
{
    
    GUEST_FRAME(frame, 56);
    const u32 kVertexSize = 20;
    void midpoint(u32 index, u32 a, u32 b) {
        mesh_vertex_midpoint(work + kVertexSize * index, mem_r32(corners + 4 * a), mem_r32(corners + 4 * b));
    }
    midpoint(0, 0, 1); midpoint(1, 0, 2); midpoint(2, 1, 3); midpoint(3, 2, 3); midpoint(4, 1, 2);
    for (u32 vertex = 0; vertex < 5; ++vertex) {
        const u32 point = work + kVertexSize * vertex;
        Spot at;
        geom_project(&at, v3_at(point));
        mem_w32(point + 8, at.xy); mem_w16(point + 16, at.z);
        *corner_beside(point) = corner_at(&at, 0);
        mem_w16(point + 6, at.past & (PAST_SUMS | PAST_LOW | PAST_HIGH | PAST_SCREEN_X | PAST_SCREEN_Y) ? 0xFFFFu : screen_outcode(point + 8));
    }
    const s32 next_level = wrap_sub(levels, 1);
    for (u32 corner = 0; corner < 4; ++corner) {
        s32 combined = 0, common = -1, farthest = 0, nearest = 32767;
        for (u32 vertex = 0; vertex < 4; ++vertex) {
            const u32 sum = corner + vertex;
            const u32 point = corner == vertex ? mem_r32(corners + 4 * vertex) :
                              work + (sum == 3 ? 80 : sum < 3 ? 20 * sum - 20 : 20 * sum - 40);
            mem_w32(corners + 16 + 4 * vertex, point);
            const s32 code = mem_r16s(point + 6), depth = mem_r16s(point + 16);
            common &= code; combined |= code;
            if (farthest < depth) farthest = depth;
            else if (depth < nearest) nearest = depth;
        }
        if (((u32)(farthest)) - 121u >= 0x777Fu || common) continue;
        if (combined >= 0) {
    u32 screen(u32 index) { return mem_r32(mem_r32(corners + 16 + 4 * index) + 8); }
            const s32 span = farthest - nearest;
            const s32 first_area = screen_area(screen(3), screen(1), screen(2));
            if (first_area >= 0) continue;
            const s32 second_area = screen_area(screen(0), screen(1), screen(2));
            if (second_area <= 0) continue;
            const s32 area = wrap_sub(second_area, first_area);
            if (area >= 1025 && ((wrap_mul(area, span) >> 16) >= 513 ||
                (combined > 0 && quad_exceeds_gpu_span(screen(0), screen(1), screen(2), screen(3))))) combined = -1;
        }
        if (combined < 0 && next_level >= 0) {
            subdivide_terrain_quad(corners + 16, work + 100, draw, next_level);
            continue;
        }
        u32 at[4];
        for (u32 vertex = 0; vertex < 4; ++vertex) at[vertex] = mem_r32(corners + 16 + 4 * vertex);
        GsPoly *q = dr_poly(mem_r32(at[0] + 12));
        q->notes = NOTE_FRACTIONS | NOTE_PERSPECTIVE;
        for (u32 vertex = 0; vertex < 4; ++vertex) {
            dr_corner(q, vertex, *corner_beside(at[vertex]));
            q->rgb[vertex] = mem_r32(at[vertex] + 12) & 0xFFFFFFu;
            q->uv[vertex] = mem_r16(at[vertex] + 18);
        }
        q->clut = mem_r16(draw + 40); q->tpage = mem_r16(draw + 42);
    }
    return 0;
}
