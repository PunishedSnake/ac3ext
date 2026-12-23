/*
 * ports/exe_e/sky_rings.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/sky_rings.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"

/* 800976F8 */
u32 draw_sky_rings(void)
{
    
    GUEST_FRAME(frame, 48);
    const u32 kCentre = G_SCRATCH + 28, kPoints = G_SCRATCH + 40;
    const u32 kRingA = G_SCRATCH + 136, kRingB = kRingA + 400;
    const u32 kCode = 0, kScreen = 4, kUv = 8, kColour = 12, kStride = 16;
    mem_w16(kCentre, 12288); mem_w16(kCentre + 2, 0); mem_w16(kCentre + 4, 0);
    rot_matrix_yxz(kCentre, G_SCRATCH + 36);
    const u32 world = mem_r32(G_WORLD);
    mul_matrix0(world + 108, G_SCRATCH + 36, G_SCRATCH + 68);
    matrix_at(geom.light, G_SCRATCH + 68);
    set_mul_matrix(world + 76, G_SCRATCH + 36);
    geom_move(0, 0, 0);
    geom_back(768, 896, 1536);
    geom_one_light(4096);
    Spot centre;
    geom_project(&centre, v3(0, 0, 3072));
    for (u32 vertex = 0; vertex < 24; ++vertex)
        mem_w32(kPoints + 4 * vertex, mem_r32(0x800B7104u + 4 * ((vertex * 4096) / 24)));
    if (spot_ok(&centre)) {
        mem_w32(kCentre + kScreen, centre.xy);
        mem_w32(kCentre + kCode, screen_outcode(kCentre + kScreen));
        mem_w32(kCentre + 8, lit(0x34838383u, v3(0, 0, -4096)));
    } else mem_w32(kCentre + kCode, 0xFFFFFFFFu);
    u32 colour = 0x3C838383u;
    sky_ring_project(kRingA, kPoints, 1, colour);

    typedef struct TextureTile {
    u32 u, v;
    u16 clut;
} TextureTile;
    TextureTile tile_for(u32 a, u32 b) {
        TextureTile tile = {255, 0, 168};
        if (mem_r16s(a + kUv) + mem_r16s(b + kUv) >= 0) { tile.u = 0; tile.clut = 170; }
        if ((mem_r16s(a + kUv + 2) + mem_r16s(b + kUv + 2)) >> 1 >= 0) tile.clut += 4;
        else tile.v = 255;
        return tile;
    }
    u32 uv(u32 vertex, TextureTile tile) {
        return (u8)(mem_r8(vertex + kUv) + tile.u) | (u32)(u8)(mem_r8(vertex + kUv + 2) + tile.v) << 8;
    }
    bool visible_quad(u32 a, u32 b) {
        const u32 a0 = mem_r32(a), a1 = mem_r32(a + kStride), b0 = mem_r32(b), b1 = mem_r32(b + kStride);
        return a0 != 0xFFFFFFFFu && a1 != 0xFFFFFFFFu && b0 != 0xFFFFFFFFu && b1 != 0xFFFFFFFFu &&
            !(a0 & a1 & b0 & b1);
    }
    const u32 centre_code = mem_r32(kCentre);
    if (centre_code != 0xFFFFFFFFu) {
        for (u32 vertex = 0; vertex < 24; ++vertex) {
            const u32 a = kRingA + kStride * vertex, b = a + kStride;
            const u32 ca = mem_r32(a), cb = mem_r32(b);
            if (ca == 0xFFFFFFFFu || cb == 0xFFFFFFFFu || (centre_code & ca & cb)) continue;
            const TextureTile tile = tile_for(a, b);
            GsPoly *q = dr_poly(mem_r32(kCentre + 8));
            dr_rgb3(q, mem_r32(a + kColour), mem_r32(b + kColour));
            dr_at3(q, NOTE_FRACTIONS | NOTE_PERSPECTIVE, corner_at(&centre, 0), *corner_beside(a), *corner_beside(b));
            dr_tex(q, 0x3FF00000u | (tile.v << 8) | tile.u, uv(a, tile) | (u32)tile.clut << 16, uv(b, tile), 0);
        }
    }
    for (s32 band = 1; band < 8; ++band) {
        const u32 old_ring = kRingA + 400 * ((band + 1) & 1), new_ring = kRingA + 400 * (band & 1);
        if (band == 7) {
            geom_back(1280, 1280, 1280);
            geom_one_light(2340);
            colour = 0x3AA06858u;
        }
        sky_ring_project(new_ring, kPoints, band + 1, colour);
        for (u32 vertex = 0; vertex < 24; ++vertex) {
            const u32 a = old_ring + kStride * vertex, b = new_ring + kStride * vertex;
            if (!visible_quad(a, b)) continue;
            const u32 a1 = a + kStride, b1 = b + kStride;
            const TextureTile tile = tile_for(b, b1);
            GsPoly *q = dr_poly(mem_r32(a + kColour));
            dr_rgb4(q, mem_r32(a1 + kColour), band < 7 ? mem_r32(b + kColour) : 0, band < 7 ? mem_r32(b1 + kColour) : 0);
            dr_at4(q, NOTE_FRACTIONS | NOTE_PERSPECTIVE, *corner_beside(a), *corner_beside(a1), *corner_beside(b), *corner_beside(b1));
            dr_tex(q, uv(a, tile) | 0x3FF00000u, uv(a1, tile) | (u32)tile.clut << 16, uv(b, tile), uv(b1, tile));
        }
    }
    dr_state(0xE1000220u);
    for (u32 vertex = 0; vertex < 24; ++vertex) {
        const u32 a = kRingA + kStride * vertex, b = kRingB + kStride * vertex;
        if (!visible_quad(a, b)) continue;
        GsPoly *q = dr_poly(0x3A000000u);
        dr_rgb4(q, 0, mem_r32(b + kColour), mem_r32(b + kStride + kColour));
        dr_at4(q, NOTE_FRACTIONS, *corner_beside(a), *corner_beside(a + kStride), *corner_beside(b), *corner_beside(b + kStride));
    }
    sky_ring_project(kRingA, kPoints, 9, colour);
    for (u32 vertex = 0; vertex < 24; ++vertex) {
        const u32 a = kRingA + kStride * vertex, b = kRingB + kStride * vertex;
        if (!visible_quad(a, b)) continue;
        for (u32 pass = 0; pass < 2; ++pass) {
            dr_state(pass == 0 ? 0xE1000240u : 0xE1000220u);
            GsPoly *q = dr_poly(0x3A010101u);
            dr_rgb4(q, 0x00010101u, pass == 0 ? 0x00939393u : mem_r32(b + kColour),
                    pass == 0 ? 0x00939393u : mem_r32(b + kStride + kColour));
            dr_at4(q, NOTE_FRACTIONS, *corner_beside(a), *corner_beside(a + kStride), *corner_beside(b), *corner_beside(b + kStride));
        }
    }
    return 0;
}
