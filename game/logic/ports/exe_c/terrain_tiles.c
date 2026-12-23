/*
 * ports/exe_c/terrain_tiles.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/terrain_tiles.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"
#include "ac3/zone.h"
#include "logic/terrain_variety.h"

#define K_SCRATCH (0x1F800000u)

#define K_TILE_ORIGIN_X (0x800BD068u)
#define K_TILE_ORIGIN_Z (0x800BD06Cu)
#define K_NEAR_VU_DEPTH (7288 + 2400 + 512)   /* subdivision depth + a tile's reach + a margin */
#define K_TILE_REACH 2400                      /* a tile's centre to its farthest corner, with height */
#define K_GUARD 600                            /* (TERRAIN DRAW VU1) PS1 pixels from the centre a tile may reach */
int near_vu_begin(void);
int near_vu_tile(u32 index, u32 addr, s32 ox, s32 oy, s32 oz, int clip);
extern int g_near_clip;
void near_vu_end(int main);

#define K_END_TILES (0x00200000u)
int g_tv_tile;   /* the current tile has TERRAIN VARIETY changes (terrain_polygons.c) */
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
    const u32 list0 = output;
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
            /* Grid flags occupy only the low half. Sign extension would
             * set K_END_TILES and the seam bits in the list header. */
            const u32 tile = mem_r16(address);
            if (!(tile & 511u)) continue;
            currentMask |= bit;
            u32 seams = K_FIRST_IN_ROW;
            if (!first) {
                /* A hole does not start a new row, but the last emitted
                 * tile may now be several columns away. */
                const u32 left = bit >> 1;
                seams = (currentMask & left) ? 0x08000000u : 0u;
                if (left && (previousMask & (bit | left)) == (bit | left))
                    seams |= 0x06000000u;
            }
            first = false;
            mem_w16(output, (x << 11) - fractionX);
            mem_w16(output + 2, 0u - height);
            mem_w16(output + 4, (z << 11) - fractionZ);
            mem_w32(output + 8, tile | (((u32)(column)) << 16) | seams);
            tv_note_entry((output - list0) / 12, tileX, tileZ);   /* (TERRAIN VARIETY: the grid cell) */
            output += 12;
        }
        previousMask = currentMask;
    }
    mem_w32(output + 8, K_END_TILES);
    return output + 12;
}

/* Native build: sub-pixel fractions of the seam points, kept beside the
 * screen points the rows share (g_proj_frac slot 3 of each tile). */
static u16 s_row_frac[2][32], s_shared_frac;
/* A VU1 tile has no EE corner. A culled tile only has an integer
 * projection. Neither should replace a native neighbour's own fraction. */
static u8 s_row_unshared[2][32], s_shared_unavailable;

static inline void skip_corner(u32 column)
{
    s_row_unshared[g_terrain_row][column] = s_shared_unavailable = 1;
}

/* 80061768 */
u32 terrain_draw_tiles(u32 tiles, u32 models, u32 work)
{
    
    GUEST_FRAME(frame, 0x28);
    for (u32 channel = 21; channel <= 23; ++channel) gte_ctc2(channel, 2096);
    g_terrain_row = 0;
    memset(s_row_unshared, 0, sizeof s_row_unshared); s_shared_unavailable = 0;
    /* The upstream PC exact-coordinate FIFO is incomplete across the
     * PS2 vertex paths. Use the fixed-point fractions on this port. */
    /* native: whole tiles past the subdivision depth go to VU1 (far_terrain.c) */
    extern int g_second_view;
    const int near_vu = (gte_terrain_tag || g_second_view) && g_native_polys && gte_fast_on && near_vu_begin();
    const s32 proj_h = (s32)read_geom_screen();
    const bool native = g_native_polys && gte_fast_on;
    const s32 translation[3] = { mem_r32s(work + 20), mem_r32s(work + 24), mem_r32s(work + 28) };
    s32 turn[9];
    for (u32 i = 0; i < 9; ++i) { const u32 w = gte_cfc2(i >> 1); turn[i] = (s16)(i & 1 ? w >> 16 : w); }
    for (u32 tile = tiles;; tile += 12) {
        const u32 flags = mem_r32(tile + 8);
        if (flags & K_END_TILES) { g_tv_tile = 0; near_vu_end(gte_terrain_tag); return 0; }
        const u32 xy = mem_r32(tile), zw = mem_r32(tile + 4);
        if (flags & K_FIRST_IN_ROW) {
            const u32 previous = mem_r32(work + 12), current = mem_r32(work + 16);
            mem_w32(work + 16, previous); mem_w32(work + 12, current);
            g_terrain_row ^= 1u;
        }
        /* its origin in view space (MVMVA's arithmetic; only a tile the EE
         * still projects needs it in the GTE) */
        const s32 tx = (s16)xy, ty = (s16)(xy >> 16), tz = (s16)zw;
        const u32 column = (flags >> 16) & 31u;
        const u32 originZ = (u32)(translation[2] + (s32)(((s64)(turn[6] * tx) + (turn[7] * ty) + (turn[8] * tz)) >> 12));
        if (native && (s32)originZ >= g_terrain_near_cut) {
            skip_corner(column);
            continue;
        }
        const u32 originX = (u32)(translation[0] + (s32)(((s64)(turn[0] * tx) + (turn[1] * ty) + (turn[2] * tz)) >> 12));
        const u32 originY = (u32)(translation[1] + (s32)(((s64)(turn[3] * tx) + (turn[4] * ty) + (turn[5] * tz)) >> 12));
        const u32 model = mem_r32(models + 4 * (flags & 511u));
        {   /* TERRAIN VARIETY: the tile's grid cell (terrain_variety.c) */
            s32 gx, gz;
            tv_entry((tile - tiles) / 12, &gx, &gz);
            g_tv_tile = tv_tile(gx, gz, flags & 511u, model);
        }
        if (((s32)(originZ)) >= g_terrain_near_cut) {
            const u32 stream = mem_r32(model + 4);
            gte_ctc2(5, originX); gte_ctc2(6, originY); gte_ctc2(7, originZ);
            gte_mtc2(0, mem_r32(stream + 24)); gte_mtc2(1, mem_r32(stream + 36));
            gte_op(0x180001);
            mem_w32(work + 80, gte_mfc2(14));
            mem_w32(mem_r32(work + 16) + 4 * column, mem_r32(work + 80));
            s_row_frac[g_terrain_row][column] = s_shared_frac = 0;
            s_row_unshared[g_terrain_row][column] = s_shared_unavailable = 0;
            continue;
        }
        /* every polygon of the tile past the subdivision depth (its centre
         * that far plus its reach): VU1 draws it whole. TERRAIN DRAW VU1:
         * every tile wholly in front of the camera whose corners stay well
         * inside the GS's coordinate range (TV_GUARD PS1 pixels from the
         * centre: 2x and 3x targets keep inside +-2047). The tiles around
         * the camera go to a program that cuts them (vu1_clip.vsm); only
         * without it (g_near_clip 0) do they keep the game's subdivided
         * polygons, and look different from the rest. */
        extern s32 terrain_bound(u32 index, u32 addr);
        s32 radius = K_TILE_REACH;
        if (near_vu && (g_setting[SET_NATIVE_BATCH] & 2)) {
            const s32 measured = terrain_bound(flags & 511u, model);
            if (measured > radius) radius = measured;
        }
        int vu_ok = (s32)originZ >= K_NEAR_VU_DEPTH + radius - K_TILE_REACH;
        if (near_vu && !vu_ok && g_setting[SET_TERRAIN_DRAW]) {
            const s32 z = (s32)originZ - radius;
            if (z > 256) {
                const s32 ax = AC3_ABS((s32)originX) + radius, ay = AC3_ABS((s32)originY) + radius;
                vu_ok = ax * proj_h < K_GUARD * z && ay * proj_h < K_GUARD * z;
            }
        }
        if (near_vu && (vu_ok || (g_near_clip && g_setting[SET_TERRAIN_DRAW])) &&
            ((!vu_ok && (s32)originZ + radius <= 0) ||          /* (behind the camera, all of it) */
             near_vu_tile(flags & 511u, model, (s32)originX, (s32)originY, (s32)originZ, !vu_ok))) {
            skip_corner(column);
            continue;
        }
        const u32 sharedScreen = mem_r32(work + 80);
        gte_ctc2(5, originX); gte_ctc2(6, originY); gte_ctc2(7, originZ);
        { ZONE(Z_T_PROJECT); terrain_project_vertices(mem_r32(model + 4), work); }
        const u32 seams = flags ^ (flags & (flags << 16));
        /* seams take the neighbours' screen points (and, native, their fractions) */
        if ((seams & 0x08000000u) && !s_shared_unavailable) { mem_w32(work + 64, sharedScreen); g_proj_frac[2] = s_shared_frac; }
        if ((seams & 0x02000000u) && column && !s_row_unshared[g_terrain_row ^ 1u][column - 1])
            { mem_w32(work + 32, mem_r32(mem_r32(work + 12) + 4 * column - 4)); g_proj_frac[0] = s_row_frac[g_terrain_row ^ 1u][column - 1]; }
        if ((seams & 0x04000000u) && !s_row_unshared[g_terrain_row ^ 1u][column])
            { mem_w32(work + 48, mem_r32(mem_r32(work + 12) + 4 * column)); g_proj_frac[1] = s_row_frac[g_terrain_row ^ 1u][column]; }
        s_row_unshared[g_terrain_row][column] = s_shared_unavailable = 0;
        mem_w32(mem_r32(work + 16) + 4 * column, mem_r32(work + 80));
        s_row_frac[g_terrain_row][column] = s_shared_frac = g_proj_frac[3];
        mem_w32(work + 560, mem_r32(model + 4) + 4);
        g_terrain_tiles = true;
        { ZONE(Z_T_POLYS);
        mem_w32(work + 8, mem_r32(model + 16)); terrain_gouraud_polygons(work);
        mem_w32(work + 8, mem_r32(model + 12)); terrain_flat_polygons(work); }
        g_terrain_tiles = false;
    }
}

/* 8005E6DC */
u32 terrain_draw(u32 map, u32 outline, u32 orderTable, u32 packets)
{
    
    GUEST_FRAME(frame, 0x128);
    water_frame();
    { ZONE(Z_T_LIST); mem_w32(K_SCRATCH + 4, terrain_tile_list(mem_r32(map + 4), outline, packets)); }
    mem_w32(K_SCRATCH + 12, FRAME_AT(frame, 0x10));
    mem_w32(K_SCRATCH + 16, FRAME_AT(frame, 0x90));
    mem_w32(K_SCRATCH + 20, mem_r32(K_TILE_ORIGIN_X) + 31744u);
    mem_w32(K_SCRATCH, orderTable);
    mem_w32(K_SCRATCH + 28, mem_r32(K_TILE_ORIGIN_Z) + 31744u);
    mem_w32(K_SCRATCH + 24, mem_r32(mem_r32(G_WORLD) + 100));
    apply_rot_matrix_lv(K_SCRATCH + 20, K_SCRATCH + 20);
    terrain_draw_tiles(packets, mem_r32(map + 8), K_SCRATCH);
    const u32 run = gr_pos();
    dr_state(0xE1000228u);
    const u32 end = dr_link(orderTable + 16376, run, mem_r32(K_SCRATCH + 4));
    mem_w32(K_SCRATCH + 4, end);
    return end;
}

/* Upstream's water surface data for its PC renderer (precise mode only); unused here. */
void water_frame(void) {}
