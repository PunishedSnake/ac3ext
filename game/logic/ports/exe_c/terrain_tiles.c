/*
 * ports/exe_c/terrain_tiles.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/terrain_tiles.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_SCRATCH (0x1F800000u)

#define K_TILE_ORIGIN_X (0x800BD068u)
#define K_TILE_ORIGIN_Z (0x800BD06Cu)

#define K_END_TILES (0x00200000u)
#define K_FIRST_IN_ROW (0x00400000u)

/* 8005E4CC */
u32 terrain_tile_list(u32 grid, u32 outline, u32 output)
{
    
    GUEST_FRAME(frame, 0x38);
    mem_w32(FRAME_AT(frame, 0x38), grid);
    const u32 fractionX = mem_r32(outline + 64) - 1024u, fractionZ = mem_r32(outline + 68) - 1024u;
    u32 z = mem_r32(outline + 76);
    const u32 height = mem_r32(outline + 4);
    mem_w32(FRAME_AT(frame, 8), mem_r32(outline + 56));
    mem_w32(FRAME_AT(frame, 0), mem_r32(outline + 60));
    u32 previousMask = 0;
    s16 border(u32 index) {
        if (((s16)(index)) < 0) index &= 7u;
        if (((s16)(index)) >= 256) index = (index & 7u) | 248u;
        return ((s16)(index));
    }
    for (s32 row = 0; row < mem_r32s(outline + 92); ++row, ++z) {
        u32 x = mem_r32(outline + 72), currentMask = 0;
        bool first = true;
        const u32 gridZ = mem_r32(FRAME_AT(frame, 0)) + z;
        for (s32 column = 0; column < mem_r32s(outline + 88); ++column, ++x) {
            const u32 bit = 1u << (((u32)(column)) & 31u);
            if (!(mem_r32(outline + 96 + 4u * ((u32)(row))) & bit)) continue;
            const s32 tileX = border(mem_r32(FRAME_AT(frame, 8)) + x), tileZ = border(gridZ);
            const u32 address = mem_r32(FRAME_AT(frame, 0x38)) + ((u32)(512 * tileZ + 2 * tileX));
            const u32 tile = ((u32)(mem_r16s(address)));
            if (!(tile & 511u)) continue;
            currentMask |= bit;
            u32 seams = K_FIRST_IN_ROW;
            if (!first) {
                const u32 pair = previousMask >> ((((u32)(column)) - 1u) & 31u);
                seams = (pair & 3u) == 3u ? 0x0E000000u : 0x08000000u;
            }
            first = false;
            mem_w16(output, (x << 11) - fractionX);
            mem_w16(output + 2, 0u - height);
            mem_w16(output + 4, (z << 11) - fractionZ);
            mem_w32(output + 8, tile | (((u32)(column)) << 16) | seams);
            output += 12;
        }
        previousMask = currentMask;
    }
    mem_w32(output + 8, K_END_TILES);
    return output + 12;
}

/* 80061768 */
u32 terrain_draw_tiles(u32 tiles, u32 models, u32 work)
{
    
    GUEST_FRAME(frame, 0x28);
    for (u32 channel = 21; channel <= 23; ++channel) gte_ctc2(channel, 2096);
    g_terrain_row = 0;
    const bool exact = g_gte_precise && NULL;
    for (u32 tile = tiles;; tile += 12) {
        const u32 flags = mem_r32(tile + 8);
        if (flags & K_END_TILES) return 0;
        const u32 model = mem_r32(models + 4 * (flags & 511u));
        const u32 translation[3] = {mem_r32(work + 20), mem_r32(work + 24), mem_r32(work + 28)};
        for (u32 axis = 0; axis < 3; ++axis) gte_ctc2(5 + axis, translation[axis]);
        gte_mtc2(0, mem_r32(tile)); gte_mtc2(1, mem_r32(tile + 4));
        if (flags & K_FIRST_IN_ROW) {
            const u32 previous = mem_r32(work + 12), current = mem_r32(work + 16);
            mem_w32(work + 16, previous); mem_w32(work + 12, current);
            g_terrain_row ^= 1u;
        }
        gte_op(0x480012);
        if (exact) {
            const s64 v[3] = {mem_r16s(tile), mem_r16s(tile + 2), mem_r16s(tile + 4)};
            const u32 r[5] = {gte_cfc2(0), gte_cfc2(1), gte_cfc2(2), gte_cfc2(3), gte_cfc2(4)};
            const s64 rt[3][3] = {{((s16)(r[0])), ((s16)(r[0] >> 16)), ((s16)(r[1]))},
                                  {((s16)(r[1] >> 16)), ((s16)(r[2])), ((s16)(r[2] >> 16))},
                                  {((s16)(r[3])), ((s16)(r[3] >> 16)), ((s16)(r[4]))}};
            for (u32 i = 0; i < 3; ++i) {
                const s64 mac = ((s64)(((s32)(translation[i])))) * 4096 + rt[i][0] * v[0] +
                                rt[i][1] * v[1] + rt[i][2] * v[2];
                g_terrain_delta[i] = ((double)(mac)) / 4096.0 - ((double)(((s32)(gte_mfc2(25 + i)))));
            }
        }
        const u32 stream = mem_r32(model + 4), column = (flags >> 16) & 31u;
        const u32 sharedScreen = mem_r32(work + 80);
        const u32 originX = gte_mfc2(25), originY = gte_mfc2(26), originZ = gte_mfc2(27);
        gte_ctc2(5, originX); gte_ctc2(6, originY); gte_ctc2(7, originZ);
        if (((s32)(originZ)) >= g_terrain_near_cut) {
            gte_mtc2(0, mem_r32(stream + 24)); gte_mtc2(1, mem_r32(stream + 36));
            gte_op(0x180001);
            mem_w32(work + 80, gte_mfc2(14));
            mem_w32(mem_r32(work + 16) + 4 * column, mem_r32(work + 80));
            if (exact) {
                g_terrain_shared_exact = terrain_exact(&(g_gte_exact_fifo[2]));
                g_terrain_rows_exact[g_terrain_row][column] = g_terrain_shared_exact;
            }
            continue;
        }
        terrain_project_vertices(stream, work);
        const u32 seams = flags ^ (flags & (flags << 16));
        if (seams & 0x08000000u) mem_w32(work + 64, sharedScreen);
        if (seams & 0x02000000u) mem_w32(work + 32, mem_r32(mem_r32(work + 12) + 4 * column - 4));
        if (seams & 0x04000000u) mem_w32(work + 48, mem_r32(mem_r32(work + 12) + 4 * column));
        mem_w32(mem_r32(work + 16) + 4 * column, mem_r32(work + 80));
        if (exact) {
            const Gte::Exact* previous = g_terrain_rows_exact[g_terrain_row ^ 1u];
            if (seams & 0x08000000u) g_terrain_exact[2] = g_terrain_shared_exact;
            if ((seams & 0x02000000u) && column) g_terrain_exact[0] = previous[column - 1];
            if (seams & 0x04000000u) g_terrain_exact[1] = previous[column];
            g_terrain_rows_exact[g_terrain_row][column] = g_terrain_exact[3];
            g_terrain_shared_exact = g_terrain_exact[3];
        }
        mem_w32(work + 560, mem_r32(model + 4) + 4);
        g_terrain_tiles = true;
        mem_w32(work + 8, mem_r32(model + 16)); terrain_gouraud_polygons(work);
        mem_w32(work + 8, mem_r32(model + 12)); terrain_flat_polygons(work);
        g_terrain_tiles = false;
    }
}

/* 8005E6DC */
u32 terrain_draw(u32 map, u32 outline, u32 orderTable, u32 packets)
{
    
    GUEST_FRAME(frame, 0x128);
    water_frame();
    mem_w32(K_SCRATCH + 4, terrain_tile_list(mem_r32(map + 4), outline, packets));
    mem_w32(K_SCRATCH + 12, FRAME_AT(frame, 0x10));
    mem_w32(K_SCRATCH + 16, FRAME_AT(frame, 0x90));
    mem_w32(K_SCRATCH + 20, mem_r32(K_TILE_ORIGIN_X) + 31744u);
    mem_w32(K_SCRATCH, orderTable);
    mem_w32(K_SCRATCH + 28, mem_r32(K_TILE_ORIGIN_Z) + 31744u);
    mem_w32(K_SCRATCH + 24, mem_r32(mem_r32(G_WORLD) + 100));
    apply_rot_matrix_lv(K_SCRATCH + 20, K_SCRATCH + 20);
    terrain_draw_tiles(packets, mem_r32(map + 8), K_SCRATCH);
    mem_w8(mem_r32(K_SCRATCH + 4) + 3, 1);
    mem_w32(mem_r32(K_SCRATCH + 4) + 4, 0xE1000228u);
    mem_w32(mem_r32(K_SCRATCH + 4), mem_r32(orderTable + 16376) | 0x01000000u);
    mem_w32(orderTable + 16376, mem_r32(K_SCRATCH + 4) & 0xFFFFFFu);
    const u32 end = mem_r32(K_SCRATCH + 4) + 8;
    mem_w32(K_SCRATCH + 4, end);
    return end;
}

void water_frame(void)
{
    if (!g_gte_precise || !NULL) return;
    PreciseCache::Water& w = g_gte_precise->water;
    w.valid = false;
    const u32 world = mem_r32(G_WORLD);
    const u32 view = mem_r32(world + 40), haze = mem_r32(world + 580);
    if (!world || !view) return;
    for (u32 i = 0; i < 9; ++i) w.rot[i / 3][i % 3] = ((float)(mem_r16s(world + 76 + 2 * i) / 4096.0));
    for (u32 i = 0; i < 3; ++i) w.eye[i] = mem_r32s(view + 4 + 4 * i) / 4096.0;
    double sun[3], length = 0;
    for (u32 i = 0; i < 3; ++i) {
        sun[i] = mem_r16s(world + 108 + 2 * i) / 4096.0;
        length += sun[i] * sun[i];
    }
    length = length > 0 ? 1.0 / sqrt(length) : 0.0;
    for (u32 i = 0; i < 3; ++i) {
        w.sun[i] = ((float)(sun[i] * length));
        w.sun_colour[i] = ((float)(2.0 * mem_r16s(world + 140 + 2 * (3 * i)) / 4096.0));
        w.back[i] = ((float)(mem_r32s(world + 172 + 4 * i) / 128.0));
        w.horizon[i] = haze ? ((float)(mem_r8(haze + 8 + i) / 255.0)) : 0.5f;
    }
    w.time = ((float)((mem_r32(mem_r32(G_SCENE) + 40) - (1.0 - g_frame_fraction)) / 30.0));
    if (w.sky_age < 255) ++w.sky_age;
    w.valid = true;
    water_shore();
}
