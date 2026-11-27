/*
 * ports/exe_e/mesh_draw.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/mesh_draw.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 80098414 */
u32 draw_ring_mesh(u32 context, u32 phase)
{
    
    GUEST_FRAME(frame, 56);
    const u32 kWork = 28, kPoints = 76, kProjected = 160, kRingBytes = 252;
    const u32 mesh = context + kWork;
    mem_w32(FRAME_AT(frame, 56), context);
    for (u32 reg = 0; reg < 5; ++reg) mem_w32(mesh + 4 * reg, gte_cfc2(reg));
    const s32 cosine = mem_r16s(0x800B7106u + ((phase << 7) & 0x3F80u));
    const u32 focal = ((u32)((cosine + 4096) / 64 + 128));
    const s32 old_focal = mem_r16s(context + 26);
    gte_ctc2(26, focal); mem_w32(mesh + 72, focal << 11);
    depth_cue(10000, 20000, old_focal);
    for (u32 vertex = 0; vertex < 20; ++vertex) {
        const u32 trig = mem_r32(0x800B7104u + 816 * vertex);
        mem_w16(mesh + kPoints + 4 * vertex, ((s32)(trig)) >> 17);
        mem_w16(mesh + kPoints + 4 * vertex + 2, ((s16)(trig)) >> 1);
    }
    mem_w32(mesh + kPoints + 80, mem_r32(mesh + kPoints));
    gte_mtc2(6, 0x3C878787u);
    for (u32 channel = 21; channel < 24; ++channel) gte_ctc2(channel, 0);
    s32 depth = 12288 - ((s32)((phase << 7) & 1023u));
    u32 packet = mem_r32(context + 4);
    mesh_ring_project(mesh, mesh + kProjected, ((u32)(depth)));
    for (u32 band = 0; band < 24; ++band) {
        const u32 a = mesh + kProjected + kRingBytes * (band & 1u);
        const u32 b = mesh + kProjected + kRingBytes * ((band + 1u) & 1u);
        depth -= 1024;
        mesh_ring_project(mesh, b, ((u32)(depth)));
        u32 previous_a = mem_r32(a), previous_b = mem_r32(b);
        for (u32 vertex = 0; vertex < 20; ++vertex) {
            const u32 p = a + 12 * vertex, q = b + 12 * vertex;
            const u32 next_a = mem_r32(p + 12), next_b = mem_r32(q + 12);
            const bool visible = previous_a != 0xFFFFFFFFu && previous_b != 0xFFFFFFFFu &&
                next_a != 0xFFFFFFFFu && next_b != 0xFFFFFFFFu && !(previous_a & previous_b & next_a & next_b);
            previous_a = next_a; previous_b = next_b;
            if (!visible) continue;
            mem_w32(packet, 0x0C000000u | ((packet + 52) & 0xFFFFFFu));
            mem_w32(packet + 4, mem_r32(p + 8)); mem_w32(packet + 16, mem_r32(p + 20));
            mem_w32(packet + 8, mem_r32(p + 4)); mem_w32(packet + 20, mem_r32(p + 16));
            mem_w32(packet + 28, mem_r32(q + 8)); mem_w32(packet + 40, mem_r32(q + 20));
            const u32 screen_a = mem_r32(q + 4), screen_b = mem_r32(q + 16);
            mem_w16(packet + 36, 0xBF00u); mem_w32(packet + 12, 0x4ED68000u);
            mem_w32(packet + 24, 0x0019803Fu); mem_w16(packet + 48, 0xBF3Fu);
            mem_w32(packet + 32, screen_a); mem_w32(packet + 44, screen_b);
            packet += 52;
        }
    }
    mem_w32(context + 4, packet);
    for (u32 reg = 0; reg < 5; ++reg) gte_ctc2(reg, mem_r32(mesh + 4 * reg));
    for (u32 reg = 5; reg < 8; ++reg) gte_ctc2(reg, 0);
    gte_ctc2(26, mem_r16(context + 26));
    return 0;
}

/* 80098850 */
u32 draw_slice_mesh(u32 context)
{
    
    GUEST_FRAME(frame, 64);
    const u32 kProjected = 52, kSliceBytes = 204;
    const u32 mesh = context + 28;
    mem_w32(FRAME_AT(frame, 64), context);
    for (u32 channel = 21; channel < 24; ++channel) gte_ctc2(channel, 0);
    depth_cue(2000, 20000, mem_r16s(context + 26));
    for (u32 reg = 0; reg < 8; ++reg) mem_w32(mesh + 4 * reg, gte_cfc2(reg));
    const u32 world = mem_r32(G_WORLD);
    for (u32 reg = 0; reg < 5; ++reg) gte_ctc2(reg, mem_r32(world + 44 + 4 * reg));
    gte_mtc2(0, 0); gte_mtc2(1, 4096); gte_op(0x486012u);
    mem_w32(mesh + 32, (((s32)(0u - mem_r32(context + 8))) >> 11) & 1023u);
    mem_w32(mesh + 40, (((s32)(0u - mem_r32(context + 16))) >> 11) & 1023u);
    mem_w32(mesh + 36, ((u32)((((s32)(0u - mem_r32(context + 12))) >> 11) & 2047u)) - 5324u);
    mem_w32(mesh + 48, gte_mfc2(11));
    for (u32 reg = 0; reg < 5; ++reg) gte_ctc2(reg, mem_r32(mesh + 4 * reg));
    gte_mtc2(6, 0x00C05020u);
    u32 packet = mem_r32(context + 4);
    mem_w32(packet, 0x01000000u | ((packet + 8) & 0xFFFFFFu)); mem_w32(packet + 4, 0xE1000220u);
    packet += 8;
    for (u32 sheet = 0; sheet < 4; ++sheet) {
        mem_w32(FRAME_AT(frame, 16), sheet);
        const s32 axis_depth = mem_r32s(mesh + 48) >> 10;
        const s32 first = AC3_MAX(0, 4 - axis_depth), last = AC3_MIN(16, 13 - axis_depth);
        mem_w32(FRAME_AT(frame, 20), ((u32)(last)));
    u32 slice_buffer(s32 index) { return mesh + kProjected + kSliceBytes * (((u32)(index)) & 1u); }
        mesh_slice_project(mesh, slice_buffer(first + 1), ((u32)(first)));
        for (s32 slice = first + 1; slice <= last; ++slice) {
            const u32 a = slice_buffer(slice), b = slice_buffer(slice + 1);
            if (slice == last) {
                for (s32 vertex = 16; vertex >= 0; --vertex) mem_w32(b + 12 * ((u32)(vertex)), 0xFFFFFFFFu);
            } else mesh_slice_project(mesh, b, ((u32)(slice)));
            u32 previous = mem_r32(a);
            for (u32 vertex = 0; vertex < 16; ++vertex) {
                const u32 p = a + 12 * vertex, q = b + 12 * vertex;
                const u32 next = mem_r32(p + 12), across = mem_r32(q), common = next & across;
                const bool visible = previous != 0xFFFFFFFFu && common != 0xFFFFFFFFu && !(previous & common);
                previous = next;
                if (!visible) continue;
                const bool clipped = ((s32)(next | across)) < 0;
                if (clipped) {
                    const u32 end = packet + 20;
                    const u32 colour = mem_r32(p + 8), screen = mem_r32(p + 4);
                    mem_w32(packet, 0x04000000u | (end & 0xFFFFFFu));
                    mem_w32(packet + 4, colour | 0x52000000u); mem_w32(packet + 8, screen);
                    const u32 endpoint = ((s32)(next)) >= 0 ? p + 12 : q;
                    mem_w32(packet + 12, mem_r32(endpoint + 8)); mem_w32(packet + 16, mem_r32(endpoint + 4));
                    packet = end;
                } else {
                    const u32 end = packet + 32;
                    const u32 colour = mem_r32(p + 20), screen = mem_r32(p + 16);
                    mem_w32(packet, 0x07000000u | (end & 0xFFFFFFu));
                    mem_w32(packet + 4, colour | 0x5A000000u); mem_w32(packet + 8, screen);
                    mem_w32(packet + 12, mem_r32(p + 8)); mem_w32(packet + 16, mem_r32(p + 4));
                    mem_w32(packet + 20, mem_r32(q + 8)); mem_w32(packet + 24, mem_r32(q + 4));
                    lib_rand(); lib_rand(); mem_w32(packet + 28, 0x55555555u); packet = end;
                }
            }
        }
        mem_w32(mesh + 36, mem_r32(mesh + 36) + 2048u);
    }
    mem_w32(context + 4, packet);
    return 0;
}
