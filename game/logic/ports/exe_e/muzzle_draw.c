/*
 * ports/exe_e/muzzle_draw.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/muzzle_draw.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 8009044C */
void draw_muzzle(u32 record)
{
    
    GUEST_FRAME(frame, 48);
    const u32 kWork = G_SCRATCH + 28;
    const u32 kBeam = kWork + 16, kCorners = kWork + 40;
    const s32 kind = mem_r16s(record + 4);
    const s32 age = ((s32)(mem_r32(record) - 2u));
    mem_w32(kWork, ((u32)(kind)));
    mem_w32(kWork + 4, ((u32)(age)));
    const u32 world = mem_r32(G_WORLD);
    if (mem_r32(mem_r32(world + 40) + 80) != 1)
        muzzle_light(age, ((u32)(kind)), kWork);
    if (kind >= 5 || age < 0) return;
    const u32 view = mem_r32(mem_r32(G_WORLD) + 40);
    if (mem_r32(view + 80) != 1 || (mem_r32(view) & 0x200u)) return;
    u32 packet = mem_r32(G_SCRATCH + 4);
    const u32 tick = mem_r32(mem_r32(G_SCENE) + 40);
    const u32 noise = mem_r32(mem_r32(0x800BCF90u) + 4 * (tick & 255u));
    mem_w32(kWork + 8, tick);
    mem_w32(kWork + 12, noise);
    const u32 bucket = mem_r32(G_SCRATCH) + 8;
    void append_quad(u32 at) {
        mem_w32(at, mem_r32(bucket) | 0x09000000u);
        mem_w32(bucket, at & 0xFFFFFFu);
    }
    if (!age && kind != 3) {
        append_quad(packet);
        for (u32 i = 0; i < 4; ++i) mem_w16(kWork + 24 + 2 * i, mem_r16(record + 8 + 2 * i));
        if (kind == 0 || kind == 1 || kind == 2 || kind == 4) {
            static const u32 kTexture[5] = {0x445660A0u, 0x449660B0u, 0x44D660C0u, 0, 0x455660D0u};
            static const u32 kWidth[5][2] = {{1, 3}, {2, 4}, {3, 4}, {0, 0}, {6, 7}};
            const u32 u = 0xA0u + 16u * ((u32)(kind == 4 ? 3 : kind));
            mem_w32(kWork + 32, kWidth[kind][0]);
            mem_w32(kWork + 36, kWidth[kind][1]);
            mem_w32(packet + 4, 0x2E838383u);
            mem_w32(packet + 12, kTexture[kind]);
            mem_w32(packet + 20, 0x00386000u | (u + 15));
            mem_w16(packet + 28, 0x9F00u | u);
            mem_w16(packet + 36, 0x9F00u | (u + 15));
            if (kind <= 1) {
                mem_w16(kWork + 24, mem_r16(kWork + 24) + (noise & 1u));
                mem_w16(kWork + 26, mem_r16(kWork + 26) + ((noise >> 1) & 1u));
            }
        }
        beam_quad_corners(packet, kBeam);
        packet += 40;
    }
    for (u32 i = 21; i < 24; ++i) gte_ctc2(i, 0);
    if (kind < 3) {
        gte_mtc2(8, noise & 0x7FFu);
        const u32 colour = kind == 0 ? 0x2E838383u : kind == 1 ? 0x2E738393u : 0x2E737383u;
        gte_mtc2(6, colour);
        mem_w32(kWork + 32, kind == 0 ? 14 : kind == 1 ? 19 : 15);
        mem_w32(kWork + 36, kind == 0 ? 16 : kind == 1 ? 21 : 18);
        gte_op(0x780010u);
        append_quad(packet);
        const u32 u = ((u32)(((s32)(tick)) % 5)) << 5;
        mem_w32(packet + 12, 0x40566000u | u);
        mem_w32(packet + 20, 0x00386000u | (u + 31));
        mem_w16(packet + 28, 0x9F00u | u);
        mem_w16(packet + 36, 0x9F00u | (u + 31));
        mem_w32(kWork + 24, mem_r32(record + 16));
        mem_w32(kWork + 28, mem_r32(record + 20));
        mem_w32(packet + 4, gte_mfc2(22));
        beam_quad_corners(kCorners, kBeam);
        const u32 first = (tick & 1u) ? 56u : 48u;
        const u32 second = (tick & 1u) ? 48u : 56u;
        const u32 third = (tick & 1u) ? 72u : 64u;
        const u32 fourth = (tick & 1u) ? 64u : 72u;
        mem_w32(packet + 8, mem_r32(kWork + first));
        mem_w32(packet + 16, mem_r32(kWork + second));
        mem_w32(packet + 24, mem_r32(kWork + third));
        mem_w32(packet + 32, mem_r32(kWork + fourth));
        packet += 40;
    } else {
        gte_mtc2(8, (((u32)(age)) << 10) + (noise & 0x3FFu));
        gte_mtc2(6, kind == 3 ? 0x2E231333u : 0x2E332313u);
        const u32 centre = mem_r32(record + 24);
        gte_op(0x780010u);
        const u32 jitter = (noise >> 7) & 7u;
        const u32 width = 100 - jitter, height = 90 - jitter;
        mem_w32(kWork + 48, centre);
        mem_w16(kWork + 56, mem_r16(kWork + 48) - width);
        mem_w16(kWork + 64, mem_r16(kWork + 48) + width);
        mem_w16(kWork + 58, mem_r16(kWork + 50) - height);
        mem_w16(kWork + 66, mem_r16(kWork + 50) + height);
        const u32 colour = gte_mfc2(22), start = packet;
        for (u32 quadrant = 0; quadrant < 4; ++quadrant, packet += 40) {
            mem_w32(packet, ((packet + 40) & 0xFFFFFFu) | 0x09000000u);
            mem_w32(packet + 4, colour);
            mem_w32(packet + 12, 0x459680E0u);
            mem_w32(packet + 20, 0x003880FFu);
            mem_w16(packet + 28, 0x9FE0);
            mem_w16(packet + 36, 0x9FFF);
            mem_w32(packet + 8, centre);
            mem_w16(packet + 24, mem_r16(kWork + 48));
            mem_w16(packet + 18, mem_r16(kWork + 50));
            const u32 x = mem_r16(kWork + ((quadrant & 1u) ? 64 : 56));
            const u32 y = mem_r16(kWork + ((quadrant & 2u) ? 66 : 58));
            mem_w16(packet + 32, x);
            mem_w16(packet + 16, x);
            mem_w16(packet + 34, y);
            mem_w16(packet + 26, y);
        }
        for (u32 i = 0; i < 3; ++i) {
            mem_w8(packet - 40 + i, mem_r8(bucket + i));
            mem_w8(bucket + i, start >> (8 * i));
        }
    }
    mem_w32(G_SCRATCH + 4, packet);
}
