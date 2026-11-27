/*
 * ports/exe_e/terrain_mesh.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/terrain_mesh.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 80096A48 */
u32 draw_terrain_mesh(u32 terrain, u32 ot, u32 first)
{
    
    GUEST_FRAME(frame, 56);
    const u32 kWork = G_SCRATCH, kHeights = kWork + 148;
    const u32 kVertices = kWork + 252, kCorners = kWork + 156;
    const u32 kPalettes = 0x800B45F4u, kColours = kWork + 76;
    mem_w32(FRAME_AT(frame, 56), terrain); mem_w32(FRAME_AT(frame, 60), ot); mem_w32(FRAME_AT(frame, 64), first);
    mem_w16(kWork + 40, 0x4ED6); mem_w32(kWork, first); mem_w16(kWork + 42, 57);
    const u32 world = mem_r32(G_WORLD);
    for (u32 reg = 0; reg < 8; ++reg) gte_ctc2(reg, mem_r32(world + 76 + 4 * reg));
    mem_w16(kWork + 36, mem_r32(terrain + 72) + mem_r32(terrain + 56));
    mem_w16(kWork + 38, mem_r32(terrain + 76) + mem_r32(terrain + 60));
    mem_w32(kWork + 20, mem_r32(terrain + 88)); mem_w32(kWork + 24, mem_r32(terrain + 92));
    mem_w32(kWork + 136, 0x3CA6C8C5u);
    for (u32 axis = 0; axis < 3; ++axis) mem_w32(kWork + 4 + 4 * axis, mem_r32(terrain + 4 * axis));
    const u32 camera_y = mem_r32(terrain + 4);
    mem_w16(kHeights, 0u - 3072 - camera_y); mem_w16(kHeights + 2, 0u - 2816 - camera_y);
    mem_w16(kHeights + 4, 0u - 2048 - camera_y);
    gte_ctc2(21, 3152); gte_ctc2(22, 3200); gte_ctc2(23, 2656); gte_mtc2(6, 0x3C729081u);
    for (u32 shade = 0; shade < 15; ++shade) {
        gte_mtc2(8, 273 * shade); gte_op(0x780010u); mem_w32(kColours + 4 * shade, gte_mfc2(22));
    }
    gte_ctc2(21, 464); gte_ctc2(22, 912); gte_ctc2(23, 528);
    mem_w32(kWork + 28, 0);
    u32 boundary(s32 cell, s32 start) {
        if (cell == start) return 0x00010002u;
        if (cell == start + 1) return 1;
        if (cell == start + 76) return 0x00010000u;
        return 0x00020001u;
    }
    u32 colour_for(s32 column, u32 row_side, u32 height_kind) {
        if (height_kind == 2) return mem_r32(kWork + 136);
        const u32 palette = mem_r32(kWork + 60 + 8 * row_side + ((((u32)(column >> 1))) & 4));
        return mem_r32(kColours + 4 * ((palette >> (4 * (((u32)(column)) & 7))) & 15));
    }
    s32 project(u32 out, u32 xy_field, u32 z_field, s32 column, u32 side, u32 kind) {
        const u32 xy = mem_r32(xy_field), z = mem_r32(z_field);
        gte_mtc2(0, xy); gte_mtc2(1, z); gte_op(0x180001u);
        mem_w32(out, xy); mem_w16(out + 4, z);
        const u32 colour = colour_for(column, side, kind), flags = gte_cfc2(31);
        const s32 depth = ((s32)(gte_mfc2(19)));
        mem_w32(out + 8, gte_mfc2(14)); mem_w16(out + 16, depth); gte_mtc2(6, colour);
        if (flags & 0x7E01E000u) { mem_w16(out + 6, 0xFFFF); mem_w32(out + 12, colour); }
        else { gte_op(0x780010u); mem_w16(out + 6, screen_outcode(out + 8)); mem_w32(out + 12, gte_mfc2(22)); }
        return depth;
    }
    const s32 row_count = ((s32)(mem_r32(kWork + 24)));
    s32 row = mem_r16s(kWork + 38);
    for (s32 row_index = 0; row_index < row_count; ++row_index, ++row) {
        if (((u32)(row - 87)) < 74) mem_w32(kWork + 140, 0);
        else if (((u32)(row - 85)) < 78) mem_w32(kWork + 140, boundary(row, 85));
        else { mem_w32(kWork + 28, row_index + 1); continue; }
        const s16 z = ((s16)((((u32)(row)) << 11) - mem_r16(kWork + 12)));
        mem_w16(kWork + 48, z);
        if (z >= 30720) { mem_w32(kWork + 28, row_index + 1); continue; }
        mem_w16(kWork + 56, ((u16)(z)) + 2048);
        mem_w16(kWork + 46, mem_r16(kHeights + 2 * mem_r16(kWork + 140)));
        mem_w16(kWork + 54, mem_r16(kHeights + 2 * mem_r16(kWork + 142)));
        for (u32 side = 0; side < 2; ++side) {
            const u32 palette = kPalettes + 8 * ((((u32)(row)) + side - 6) & 15);
            const bool outside = mem_r16(kWork + 140 + 2 * side) == 2;
            mem_w32(kWork + 60 + 8 * side, outside ? 0xFFFFFFFFu : mem_r32(palette));
            mem_w32(kWork + 64 + 8 * side, outside ? 0xFFFFFFFFu : mem_r32(palette + 4));
        }
        mem_w32(kWork + 16, mem_r32(terrain + 96 + 4 * row_index)); mem_w32(kWork + 32, 0);
        s32 column = mem_r16s(kWork + 36), run = 0;
        while (mem_r32(kWork + 16) && ((s32)(mem_r32(kWork + 32))) < ((s32)(mem_r32(kWork + 20)))) {
            bool usable = (mem_r32(kWork + 16) & 1) != 0;
            if (usable) {
                if (((u32)(column - 63)) < 74) mem_w32(kWork + 144, 0);
                else if (((u32)(column - 61)) < 78 && !mem_r32(kWork + 140)) mem_w32(kWork + 144, boundary(column, 61));
                else usable = false;
            }
            if (usable) {
                const s16 x = ((s16)((((u32)(column)) << 11) - mem_r16(kWork + 4)));
                mem_w16(kWork + 44, x); usable = x < 30720;
                if (usable) mem_w16(kWork + 52, x);
            }
            if (!usable) run = 0;
            else {
                s32 farthest;
                if (run == 0) {
                    if (mem_r32(kWork + 144)) {
                        const u32 height = mem_r16(kHeights + 2 * mem_r16(kWork + 144));
                        mem_w16(kWork + 54, height); mem_w16(kWork + 46, height);
                    } else if (!mem_r32(kWork + 140)) {
                        mem_w16(kWork + 54, mem_r16(kHeights)); mem_w16(kWork + 46, mem_r16(kHeights));
                    }
                    farthest = project(kVertices, kWork + 44, kWork + 48, column - 4, 0, mem_r16(kWork + 144));
                    const s32 bottom = project(kVertices + 40, kWork + 52, kWork + 56, column - 4, 1, mem_r16(kWork + 144));
                    if (bottom > farthest) farthest = bottom;
                } else {
                    const s32 top = mem_r16s(kVertices + 20 * (run & 1) + 16);
                    const s32 bottom = mem_r16s(kVertices + 20 * (run & 1) + 56);
                    farthest = top > bottom ? top : bottom;
                }
                if (mem_r32(kWork + 144)) {
                    const u32 height = mem_r16(kHeights + 2 * mem_r16(kWork + 146));
                    mem_w16(kWork + 54, height); mem_w16(kWork + 46, height);
                }
                mem_w16(kWork + 44, mem_r16(kWork + 44) + 2048); mem_w16(kWork + 52, mem_r16(kWork + 44));
                const u32 right = kVertices + 20 * ((run + 1) & 1);
                const s32 top = project(right, kWork + 44, kWork + 48, column - 3, 0, mem_r16(kWork + 146));
                if (top > farthest) farthest = top;
                const s32 bottom = project(right + 40, kWork + 52, kWork + 56, column - 3, 1, mem_r16(kWork + 146));
                ++run; if (bottom > farthest) farthest = bottom;
                const u32 left = kVertices + 20 * ((run + 1) & 1);
                const u32 points[4] = {left, right, left + 40, right + 40};
                const u16 ca = mem_r16(kVertices + 6), cb = mem_r16(kVertices + 26);
                const u16 cc = mem_r16(kVertices + 46), cd = mem_r16(kVertices + 66);
                bool accepted = ((u32)(farthest - 121)) < 0x777Fu && !(ca & cb & cc & cd);
                s32 combined = ((s16)(ca | cb | cc | cd));
                if (accepted && combined >= 0) {
                    gte_mtc2(15, mem_r32(right + 8)); gte_mtc2(15, mem_r32(left + 48)); gte_op(0x1400006u);
                    const s32 back = ((s32)(gte_mfc2(24))); accepted = back < 0;
                    if (accepted) {
                        gte_mtc2(12, mem_r32(left + 8)); gte_op(0x1400006u);
                        const s32 front = ((s32)(gte_mfc2(24))); accepted = front > 0;
                        const s32 area = wrap_sub(front, back);
                        if (accepted && area >= 1025 && ((wrap_mul(area, farthest - combined) >> 16) >= 513 ||
                            (combined > 0 && quad_exceeds_gpu_span(mem_r32(kVertices + 8), mem_r32(kVertices + 28), mem_r32(kVertices + 48), mem_r32(kVertices + 68))))) combined = -1;
                    }
                }
                if (accepted) {
                    if (combined < 0) {
                        const u16 kUv[4] = {0x8000, 0x803F, 0xBF00, 0xBF3F};
                        for (u32 corner = 0; corner < 4; ++corner) {
                            mem_w32(kCorners + 4 * corner, points[corner]); mem_w16(points[corner] + 18, kUv[corner]);
                        }
                        subdivide_terrain_quad(kCorners, kWork + 332, kWork, 4);
                    } else {
                        const u32 packet = mem_r32(kWork), end = packet + 52;
                        mem_w32(packet, 0x0C000000u | (end & 0xFFFFFFu));
                        mem_w16(packet + 36, 0xBF00); mem_w32(packet + 12, 0x4ED68000u);
                        mem_w32(packet + 24, 0x0039803Fu); mem_w16(packet + 48, 0xBF3F);
                        for (u32 corner = 0; corner < 4; ++corner) {
                            mem_w32(packet + 4 + 12 * corner, mem_r32(points[corner] + 12));
                            mem_w32(packet + 8 + 12 * corner, mem_r32(points[corner] + 8));
                        }
                        mem_w32(kWork, end);
                    }
                }
            }
            ++column; mem_w32(kWork + 32, mem_r32(kWork + 32) + 1); mem_w32(kWork + 16, mem_r32(kWork + 16) >> 1);
        }
        mem_w32(kWork + 28, row_index + 1);
    }
    const u32 end = mem_r32(kWork);
    if (end != first) {
        for (u32 byte = 0; byte < 3; ++byte) {
            mem_w8(end - 52 + byte, mem_r8(ot + byte)); mem_w8(ot + byte, first >> (8 * byte));
        }
    }
    return end;
}
