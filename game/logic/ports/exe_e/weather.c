/*
 * ports/exe_e/weather.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/weather.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 8008D9F4 */
#ifdef AC3_TEST_SCRIPT
u32 g_cloud_samples, g_cloud_clipped;
#endif
static inline u16 cloud_z(u32 sz) { return (u16)AC3_MIN(2 * sz, 65535u); }
u32 draw_cloud_layers(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 kWork = G_SCRATCH + 28;
    const u32 kColour = 44, kCounts = 48, kHeights = 56, kSlopes = 64;
    u32 packet = mem_r32(G_SCRATCH + 4);
    const u32 settings = mem_r32(mem_r32(G_WORLD) + 616) + 8;
    const u32 altitude = 0u - ((u32)(mem_r32s(G_SCRATCH + 12) >> 12));
    for (u32 layer = 0; layer < 2; ++layer) {
        const u32 definition = mem_r32(settings + 4 * layer);
        const s32 height = ((s32)(altitude + ((u32)(mem_r16s(settings + 4 * layer)))));
        mem_w32(kWork + kHeights + 4 * layer, ((u32)(height >> (layer + 1))));
        mem_w32(kWork + kSlopes + 4 * layer, 0u - (definition >> 25));
        mem_w32(kWork + kCounts + 4 * layer, AC3_MIN(128u, (definition >> 16) & 255u));
    }
    const u32 cloud_colour = mem_r32(settings + 12);
    mem_w32(kWork + kColour, (cloud_colour & 0xFFFFFFu) | 0x2E000000u);
    const u32 page = (cloud_colour >> 24) ? 89u : 57u;
    for (u32 i = 21; i < 24; ++i) gte_ctc2(i, 0);
    for (u32 layer = 0; layer < 2; ++layer) {
        s32 camera_x = mem_r32s(G_SCRATCH + 8) >> 13;
        s32 camera_z = mem_r32s(G_SCRATCH + 16) >> 13;
        if (!layer) {
            camera_x += mem_r32s(G_SCRATCH + 8) >> 15;
            camera_z += mem_r32s(G_SCRATCH + 16) >> 15;
        }
        u32 height = mem_r32(kWork + kHeights + 4 * layer);
        u32 colour = mem_r32(kWork + kColour);
        const s32 fade = ((s32)(height)) >> 2;
        if (fade >= 4096) continue;
        if (fade > 0) {
            gte_mtc2(6, colour);
            gte_mtc2(8, ((u32)(fade)));
            gte_op(0x780010u);
            colour = gte_mfc2(22);
        }
        if (!(colour & 0xFFFFFFu)) continue;
        gte_mtc2(6, colour);
        mem_w32(kWork + 40, colour);
        const u32 count = mem_r32(kWork + kCounts + 4 * layer);
        const u32 samples = mem_r32(0x800BCF90u);
        for (u32 n = count, sample = samples; n; --n, sample += 4) {
    void cloud(void) {
                const u32 noise = mem_r32(sample);
                const u32 xy0 = (height << 16) | (u16)(((noise - (u32)camera_x) & 0x7fffu) - 0x4000u);
                const u32 z0 = (mem_r32(kWork + 4) & 0xffff0000u) |
                    (u16)((((noise >> 16) - (u32)camera_z) & 0x7fffu) - 0x4000u);
                gte_mtc2(0, xy0);
                gte_mtc2(1, z0);

                s32 depth_width = 618 + 16 * (n & 7u);
                gte_op(0x180001u);
                if (n & 1u) depth_width = -depth_width;
                const u32 z1 = z0 + (u32)depth_width;
                const u32 xy1 = xy0 + 1365 + 16 * (n & 15u);
                const u32 centre = gte_mfc2(14);
                const int clipped = (s32)gte_cfc2(31) < 0 ||
                    AC3_ABS((s16)centre) >= 241 || AC3_ABS((s32)centre >> 16) >= 201;
#ifdef AC3_TEST_SCRIPT
                ++g_cloud_samples;
                g_cloud_clipped += clipped;
#endif
                /* Preserve final scratch state and run every GTE operation
                 * in order, including clipped centre projections. */
                if (n == 1) {
                    mem_w32(kWork, xy0);
                    mem_w32(kWork + 4, z0);

                    mem_w32(kWork + 28, z1);
                    mem_w32(kWork + 20, z1);
                    mem_w32(kWork + 12, z0);
                    mem_w32(kWork + 16, xy0);
                    mem_w32(kWork + 24, xy1);
                    mem_w32(kWork + 8, xy1);
                }
                if (clipped) return;
                /* Use the same packed words as scratch, including any X
                 * carry into Y. Leave both scratch and GTE FIFOs observable. */
                gte_mtc2(0, xy1); gte_mtc2(1, z0);
                gte_mtc2(2, xy0); gte_mtc2(3, z1);
                gte_mtc2(4, xy1); gte_mtc2(5, z1);
                mem_w32(packet + 8, centre);
                const u32 centre_z = gte_mfc2(19), centre_frac = gte_fast_on ? gte_value_frac(centre) : 0;
                gte_op(0x280030u);
                const u32 clut = 0x4DD6u + (layer << 6) + (((s32)(height)) > 0 ? 128u : 0u);
                const u32 narrow_u = (n & 3u) << 5, wide_u = (n & 3u) << 6;
                mem_w32(packet + 12, (clut << 16) | 0x2000u | narrow_u);
                mem_w32(packet + 20, (page << 16) | 0x2000u | (narrow_u + 31));
                mem_w16(packet + 28, 0x2F00u | narrow_u);
                mem_w16(packet + 36, 0x2F00u | (narrow_u + 31));
                mem_w32(kWork + 100, (clut << 16) | wide_u);
                mem_w32(kWork + 108, (page << 16) | (wide_u + 63));
                mem_w16(kWork + 116, 0x1F00u | wide_u);
                mem_w16(kWork + 124, 0x1F00u | (wide_u + 63));
                if (((s32)(gte_cfc2(31))) < 0) return;
                gte_op(0x168002Eu);
                if (page == 89) mem_w32(packet + 40, 0xE1000220u);
                u32 depth = gte_mfc2(7);
                if (depth >= 557) {
                    mem_w32(packet + 4, mem_r32(kWork + 40));
                    depth = effect_slot(depth);
                } else {
                    if (depth < 300) return;
                    gte_mtc2(8, (556 - depth) << 4);
                    gte_op(0x780010u);
                    mem_w32(packet + 4, gte_mfc2(22));
                }
                const u32 bucket = mem_r32(G_SCRATCH) + 4 * depth;
                mem_w32(packet, mem_r32(bucket) | (page == 89 ? 0x0A000000u : 0x09000000u));
                ot_link(bucket, packet);
                if (depth < 1536) {
                    mem_w32(packet + 12, mem_r32(kWork + 100));
                    mem_w32(packet + 20, mem_r32(kWork + 108));
                    mem_w32(packet + 28, mem_r32(kWork + 116));
                    mem_w32(packet + 36, mem_r32(kWork + 124));
                }
                for (u32 i = 0; i < 3; ++i) mem_w32(packet + 16 + 8 * i, gte_mfc2(12 + i));
                if (gte_fast_on) {   /* native: all four corners were projected: note their fractions now */
                    const u16 f[4] = { (u16)centre_frac, (u16)gte_value_frac(gte_mfc2(12)),
                                       (u16)gte_value_frac(gte_mfc2(13)), (u16)gte_value_frac(gte_mfc2(14)) };
                    /* the layers are projected at half the terrain's scale (camera >> 13):
                     * the entry says so (an average depth of four times the slot, where a
                     * tile's is eight), and so must the depths */
                    const u16 vz[4] = { cloud_z(centre_z), cloud_z(gte_mfc2(17)), cloud_z(gte_mfc2(18)), cloud_z(gte_mfc2(19)) };
                    gte_packet_note_depth(packet + 4, f, vz, 4, NOTE_DEPTH_OWN);
                }
                packet += page == 89 ? 44 : 40;
            }
            cloud();
            height += mem_r32(kWork + kSlopes + 4 * layer);
        }
    }
    mem_w32(G_SCRATCH + 4, packet);
    return 0;
}

/* 8008E038 */
u32 draw_speed_streaks(void)
{
    
    GUEST_FRAME(frame, 72);
    const u32 kWork = G_SCRATCH + 28;
    const u32 world = mem_r32(G_WORLD), view = mem_r32(world + 40);
    s32 speed = 0;
    for (u32 i = 0; i < 3; ++i) {
        const s32 velocity = mem_r32s(view + 156 + 4 * i) >> 7;
        speed += AC3_ABS(velocity);
        mem_w16(kWork + 2 * i, ((u32)(velocity)));
    }
    if (((u32)(speed)) - 512u >= 0x2E01u) return 0;
    u32 colour = 0x2E0F0F0Fu;
    for (u32 i = 21; i < 24; ++i) gte_ctc2(i, 0);
    gte_mtc2(6, colour);
    const s32 fade = 4 * (2048 - speed);
    if (fade > 0) {
        gte_mtc2(8, ((u32)(fade)));
        gte_op(0x780010u);
        colour = gte_mfc2(22);
        gte_mtc2(6, colour);
    }
    for (u32 i = 0; i < 5; ++i) gte_ctc2(i, mem_r32(world + 44 + 4 * i));
    gte_mtc2(0, 0);
    gte_mtc2(1, 4096);
    const u32 start = mem_r32(G_SCRATCH + 4), samples = mem_r32(0x800BCF90u);
    gte_op(0x486012u);
    const s32 width_scale = 140 * mem_r16s(G_SCRATCH + 26);
    u32 camera_relative[3];
    for (u32 i = 0; i < 3; ++i)
        camera_relative[i] = 0u - ((u32)(mem_r32s(G_SCRATCH + 8 + 4 * i) >> 9)) - gte_mfc2(25 + i);
    for (u32 i = 0; i < 5; ++i) gte_ctc2(i, mem_r32(world + 76 + 4 * i));
    gte_ctc2(7, 4096);
    gte_ctc2(26, ((u32)(160 - AC3_CLAMP((speed - 2048) >> 8, 0, 10))));
    u32 packet = start;
    for (u32 streak = 0; streak < 16; ++streak) {
        const u32 sample = samples + 8 * streak;
        for (u32 i = 0; i < 3; ++i)
            mem_w16(kWork + 8 + 2 * i, ((mem_r16(sample + 2 * i) + camera_relative[i]) & 0x3FFFu) - 0x2000u);
        gte_mtc2(0, mem_r32(kWork + 8));
        gte_mtc2(1, mem_r32(kWork + 12));
        for (u32 i = 0; i < 3; ++i) {
            mem_w16(kWork + 16 + 2 * i, mem_r16(kWork + 8 + 2 * i) - mem_r16(kWork + 2 * i));
            mem_w16(kWork + 24 + 2 * i, mem_r16(kWork + 8 + 2 * i) + mem_r16(kWork + 2 * i));
        }
        for (u32 i = 2; i < 6; ++i) gte_mtc2(i, mem_r32(kWork + 8 + 4 * i));
        mem_w32(packet, ((packet + 40) & 0xFFFFFFu) | 0x09000000u);
        gte_op(0x280030u);
        const u32 u = (2 * streak) & 0xE0u;
        mem_w32(packet + 20, 0x0037C000u | (u + 63));
        mem_w32(packet + 12, 0x40D6C000u | u);
        mem_w16(packet + 28, 0xFF00u | u);
        mem_w16(packet + 36, 0xFF00u | (u + 63));
        if (((s32)(gte_cfc2(31))) < 0) continue;
        mem_w32(kWork + 40, gte_mfc2(13));
        if (AC3_ABS(mem_r16s(kWork + 40)) >= 241 || AC3_ABS(mem_r16s(kWork + 42)) >= 201) continue;
        mem_w32(packet + 4, colour);
        mem_w32(kWork + 44, gte_mfc2(14));
        for (u32 i = 0; i < 2; ++i) {
            const u32 depth = gte_mfc2(18 + i);
            mem_w32(kWork + 48 + 4 * i, depth ? ((u32)(width_scale / ((s32)(depth)))) : 0u);
        }
        mem_w32(FRAME_AT(frame, 16), sample);
        mem_w32(FRAME_AT(frame, 20), G_SCRATCH);
        mem_w32(FRAME_AT(frame, 24), colour);
        beam_quad_corners(packet, kWork + 32);
        packet += 40;
    }
    u32 result = 0;
    if (packet != mem_r32(G_SCRATCH + 4)) {
        const u32 bucket = mem_r32(G_SCRATCH) + 112;
        result = bucket;
        const u32 original_start = mem_r32(G_SCRATCH + 4);
        ot_link_chain(bucket, original_start, packet - 40);
        mem_w32(G_SCRATCH + 4, packet);
    }
    gte_ctc2(26, mem_r16(G_SCRATCH + 26));
    gte_ctc2(7, 0);
    return result;
}
