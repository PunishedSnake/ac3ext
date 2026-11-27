/*
 * ports/exe_e/sky_rings.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/sky_rings.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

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
    for (u32 reg = 0; reg < 5; ++reg) gte_ctc2(8 + reg, mem_r32(G_SCRATCH + 68 + 4 * reg));
    set_mul_matrix(world + 76, G_SCRATCH + 36);
    for (u32 reg = 5; reg < 8; ++reg) gte_ctc2(reg, 0);
    gte_ctc2(13, 768); gte_ctc2(14, 896); gte_ctc2(15, 1536);
    gte_ctc2(16, 4096); gte_ctc2(17, 0x10000000u); gte_ctc2(18, 0);
    gte_ctc2(19, 4096); gte_ctc2(20, 0);
    gte_mtc2(6, 0x34838383u); gte_mtc2(0, 0); gte_mtc2(1, 3072);
    gte_op(0x180001u);
    for (u32 vertex = 0; vertex < 24; ++vertex)
        mem_w32(kPoints + 4 * vertex, mem_r32(0x800B7104u + 4 * ((vertex * 4096) / 24)));
    if (((s32)(gte_cfc2(31))) >= 0) {
        mem_w32(kCentre + kScreen, gte_mfc2(14));
        gte_mtc2(0, 0); gte_mtc2(1, ((u32)(-4096))); gte_op(0x108041Bu);
        mem_w32(kCentre + kCode, screen_outcode(kCentre + kScreen));
        mem_w32(kCentre + 8, gte_mfc2(22));
    } else mem_w32(kCentre + kCode, 0xFFFFFFFFu);
    gte_mtc2(6, 0x3C838383u);
    sky_ring_project(kRingA, kPoints, 1);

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
    void uv(u32 packet, u32 vertex, TextureTile tile) {
        mem_w8(packet, mem_r8(vertex + kUv) + tile.u);
        mem_w8(packet + 1, mem_r8(vertex + kUv + 2) + tile.v);
    }
    bool visible_quad(u32 a, u32 b) {
        const u32 a0 = mem_r32(a), a1 = mem_r32(a + kStride), b0 = mem_r32(b), b1 = mem_r32(b + kStride);
        return a0 != 0xFFFFFFFFu && a1 != 0xFFFFFFFFu && b0 != 0xFFFFFFFFu && b1 != 0xFFFFFFFFu &&
            !(a0 & a1 & b0 & b1);
    }
    u32 packet = mem_r32(G_SCRATCH + 4);
    const u32 centre_code = mem_r32(kCentre);
    if (centre_code != 0xFFFFFFFFu) {
        for (u32 vertex = 0; vertex < 24; ++vertex) {
            const u32 a = kRingA + kStride * vertex, b = a + kStride;
            const u32 ca = mem_r32(a), cb = mem_r32(b);
            if (ca == 0xFFFFFFFFu || cb == 0xFFFFFFFFu || (centre_code & ca & cb)) continue;
            mem_w32(packet, 0x09000000u | ((packet + 40) & 0xFFFFFFu));
            mem_w32(packet + 4, mem_r32(kCentre + 8));
            mem_w32(packet + 16, mem_r32(a + kColour)); mem_w32(packet + 28, mem_r32(b + kColour));
            mem_w32(packet + 8, mem_r32(kCentre + kScreen));
            mem_w32(packet + 20, mem_r32(a + kScreen)); mem_w32(packet + 32, mem_r32(b + kScreen));
            const TextureTile tile = tile_for(a, b);
            mem_w16(packet + 26, tile.clut);
            mem_w32(packet + 12, 0x3FF00000u | (tile.v << 8) | tile.u);
            uv(packet + 24, a, tile); uv(packet + 36, b, tile);
            packet += 40;
        }
        mem_w32(G_SCRATCH + 4, packet);
    }
    for (s32 band = 1; band < 8; ++band) {
        const u32 old_ring = kRingA + 400 * ((band + 1) & 1), new_ring = kRingA + 400 * (band & 1);
        if (band == 7) {
            gte_ctc2(13, 1280); gte_ctc2(14, 1280); gte_ctc2(15, 1280);
            gte_ctc2(16, 2340); gte_ctc2(17, 0x09240000u); gte_ctc2(19, 2340);
            gte_mtc2(6, 0x3AA06858u);
        }
        sky_ring_project(new_ring, kPoints, band + 1);
        for (u32 vertex = 0; vertex < 24; ++vertex) {
            const u32 a = old_ring + kStride * vertex, b = new_ring + kStride * vertex;
            if (!visible_quad(a, b)) continue;
            mem_w32(packet, 0x0C000000u | ((packet + 52) & 0xFFFFFFu));
            mem_w32(packet + 4, mem_r32(a + kColour)); mem_w32(packet + 16, mem_r32(a + kStride + kColour));
            mem_w32(packet + 28, band < 7 ? mem_r32(b + kColour) : 0);
            mem_w32(packet + 40, band < 7 ? mem_r32(b + kStride + kColour) : 0);
            mem_w32(packet + 8, mem_r32(a + kScreen)); mem_w32(packet + 20, mem_r32(a + kStride + kScreen));
            mem_w32(packet + 32, mem_r32(b + kScreen)); mem_w32(packet + 44, mem_r32(b + kStride + kScreen));
            const TextureTile tile = tile_for(b, b + kStride);
            mem_w16(packet + 14, 0x3FF0); mem_w16(packet + 26, tile.clut);
            uv(packet + 12, a, tile); uv(packet + 24, a + kStride, tile);
            uv(packet + 36, b, tile); uv(packet + 48, b + kStride, tile);
            packet += 52;
        }
    }
    mem_w32(packet, 0x01000000u | ((packet + 8) & 0xFFFFFFu)); mem_w32(packet + 4, 0xE1000220u);
    packet += 8; mem_w32(G_SCRATCH + 4, packet);
    for (u32 vertex = 0; vertex < 24; ++vertex) {
        const u32 a = kRingA + kStride * vertex, b = kRingB + kStride * vertex;
        if (!visible_quad(a, b)) continue;
        mem_w32(packet, 0x08000000u | ((packet + 36) & 0xFFFFFFu));
        mem_w32(packet + 4, 0x3A000000u); mem_w32(packet + 12, 0);
        mem_w32(packet + 20, mem_r32(b + kColour)); mem_w32(packet + 28, mem_r32(b + kStride + kColour));
        mem_w32(packet + 8, mem_r32(a + kScreen)); mem_w32(packet + 16, mem_r32(a + kStride + kScreen));
        mem_w32(packet + 24, mem_r32(b + kScreen)); mem_w32(packet + 32, mem_r32(b + kStride + kScreen));
        packet += 36;
    }
    mem_w32(G_SCRATCH + 4, packet);
    sky_ring_project(kRingA, kPoints, 9);
    for (u32 vertex = 0; vertex < 24; ++vertex) {
        const u32 a = kRingA + kStride * vertex, b = kRingB + kStride * vertex;
        if (!visible_quad(a, b)) continue;
        for (u32 pass = 0; pass < 2; ++pass) {
            mem_w32(packet, 0x09000000u | ((packet + 40) & 0xFFFFFFu));
            mem_w32(packet + 4, pass == 0 ? 0xE1000240u : 0xE1000220u);
            mem_w32(packet + 8, 0x3A010101u); mem_w32(packet + 16, 0x00010101u);
            mem_w32(packet + 24, pass == 0 ? 0x00939393u : mem_r32(b + kColour));
            mem_w32(packet + 32, pass == 0 ? 0x00939393u : mem_r32(b + kStride + kColour));
            mem_w32(packet + 12, mem_r32(a + kScreen)); mem_w32(packet + 20, mem_r32(a + kStride + kScreen));
            mem_w32(packet + 28, mem_r32(b + kScreen)); mem_w32(packet + 36, mem_r32(b + kStride + kScreen));
            packet += 40;
        }
    }
    mem_w32(G_SCRATCH + 4, packet);
    return 0;
}
