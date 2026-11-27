/*
 * ports/exe_e/engine_flames.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/engine_flames.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_CURSOR (4)
#define K_DEPTH_SHIFT (12)
#define K_FLAME_WORK (16)

#define K_SUBJECT_DEPTH (1014)
#define K_SUBJECT_OT (1016)
#define K_FLAME_STATE (1020)

static void flame_link(u32 at, u32 next)
{
    for (u32 byte = 0; byte < 3; ++byte) mem_w8(at + byte, next >> (8 * byte));
}

/* 8008C644 */
u32 draw_exhaust_particles(u32 context, u32 work)
{
    
    const u32 start = mem_r32(context + K_CURSOR), noise = mem_r32(0x800BCF90u);
    u32 packet = start + 12;
    mem_w32(start, (packet & 0xFFFFFFu) | 0x02000000u);
    mem_w32(start + 4, 0xE6000001u);
    mem_w32(start + 8, 0xE1000217u);
    u32 sample = (((u32)(mem_r32s(context + K_FLAME_STATE) >> 3)) -
                  2u * mem_r32(work + 4)) & 255u;
    for (u32 i = 0; i < 3; ++i) gte_ctc2(21 + i, ((u32)(mem_r16s(work + 28 + 2 * i))));
    s32 velocity = mem_r16s(work + 78);
    u32 history = mem_r32(work + 16);
    s32 distance = mem_r16s(work + 76) - (mem_r16(noise + 2 * sample) & 127u);
    const u32 buffer_y = mem_r32(mem_r32(G_SCENE) + 4) ? 256u : 0u;
    for (u32 age = 0; age < 16 && history; ++age, history >>= 2) {
        distance = wrap_add(distance, velocity);
        velocity = wrap_sub(velocity, velocity >> 6);
        sample += 2;
        if (!(history & 1u)) continue;
        gte_mtc2(8, ((u32)(distance)));
        for (u32 i = 0; i < 3; ++i) gte_mtc2(9 + i, ((u32)(mem_r16s(work + 20 + 2 * i))));
        gte_op(0x980011u);
        const s32 spread_x = mem_r16s(work + 72), spread_y = mem_r16s(work + 74);
        s32 jitter_x = 0, jitter_y = 0;
        if (spread_x) {
            const s32 remainder = mem_r16s(noise + 2 * (sample & 255u)) % spread_x;
            jitter_x = wrap_mul(remainder, wrap_add(distance, 512)) >> 11;
        }
        mem_w16(work + 84, ((u32)(jitter_x)));
        if (spread_y) {
            const s32 remainder = mem_r16s(noise + 2 * ((sample + 1) & 255u)) % spread_y;
            jitter_y = wrap_add(remainder, wrap_mul(remainder, distance) >> 12);
        }
        mem_w16(work + 86, ((u32)(jitter_y)));
        mem_w16(work + 84, mem_r16(work + 84) + gte_mfc2(25));
        mem_w16(work + 86, mem_r16(work + 86) + gte_mfc2(26));
        gte_mtc2(0, mem_r32(work + 84));
        gte_mtc2(1, gte_mfc2(27));
        mem_w32(packet, ((packet + 40) & 0xFFFFFFu) | 0x09000000u);
        mem_w32(packet + 4, 0x01000000u);
        mem_w32(packet + 8, 0x80000000u);
        gte_op(0x180001u);
        mem_w32(packet + 20, 0x00010010u);
        mem_w32(packet + 24, 0x67000000u);
        mem_w32(packet + 16, 0x012B0160u);
        mem_w16(packet + 34, 0x4AD6);
        mem_w32(packet + 36, 0x00050010u);
        mem_w32(work + 92, gte_mfc2(14));
        if (AC3_ABS(mem_r16s(work + 92)) >= 153 || AC3_ABS(mem_r16s(work + 94)) >= 119) continue;
        const u32 screen_x = mem_r16(work + 92);
        mem_w16(work + 92, screen_x - 8);
        mem_w16(packet + 12, (screen_x + 152) & 0x3FFu);
        mem_w16(packet + 14, (mem_r16(work + 94) + buffer_y + 120) & 0x1FFu);
        mem_w16(work + 94, mem_r16(work + 94) - 2);
        mem_w8(packet + 32, 0);
        mem_w8(packet + 33, (sample >> 1) & 15u);
        mem_w32(packet + 28, mem_r32(work + 92));
        packet += 40;
    }
    if (packet == start + 12) return start + 12;
    mem_w32(packet, 0x02000000u);
    mem_w32(packet + 4, 0xE6000000u);
    mem_w32(packet + 8, 0xE1000220u);
    const s32 depth = AC3_MAX(-19, wrap_sub(mem_r32s(work + 68), 2));
    const u32 bucket = mem_r32(context + K_SUBJECT_OT) + 4u * ((u32)(depth));
    flame_link(packet, mem_r32(bucket));
    flame_link(bucket, mem_r32(context + K_CURSOR));
    mem_w32(context + K_CURSOR, packet + 12);
    return packet + 12;
}

/* 8008C0A0 */
u32 draw_engine_flames(u32 context)
{
    
    GUEST_FRAME(frame, 56);
    const u32 definition = mem_r32(mem_r32(G_EXIT) + 12);
    const u32 specification = mem_r32(definition + 12);
    const u32 count = AC3_MIN(2u, specification & 255u);
    if (!count) return 1;
    const u32 work = context + K_FLAME_WORK, state = mem_r32(context + K_FLAME_STATE);
    mem_w32(work, count);
    s32 thrust = mem_r16s(state + 6);
    if (thrust <= 0) return (specification & 255u) < 3 ? 1u : 0u;
    thrust = AC3_MIN(4096, thrust);
    mem_w32(work + 8, (specification & 0xFF00u) ? mem_r32(state) : 0u);
    mem_w32(work + 4, mem_r32(mem_r32(G_SCENE) + 40));
    u32 colour = 0x00333333u;
    if (!(mem_r32(work + 4) & 1u)) {
        gte_mtc2(8, ((u32)(thrust)));
        gte_mtc2(6, mem_r32(definition + 16));
        const u32 target = mem_r32(definition + 20);
        for (u32 i = 0; i < 3; ++i) gte_ctc2(21 + i, ((target >> (8 * i)) & 255u) << 4);
        gte_op(0x780010u);
        colour = gte_mfc2(22) & 0xFFFFFFu;
    }
    mem_w32(work + 80, mem_r32(mem_r32(G_SCENE)) & 0x20000000u);
    mem_w32(work + 12, mem_r32(mem_r32(context + K_FLAME_STATE) + 12));
    if (!mem_r32(work + 80)) mem_w32(work + 12, mem_r32(work + 12) << 2);
    mem_w32(work + 76, mem_r32(definition + 120));
    for (u32 engine = 0; engine < count; ++engine) {
        const u32 aircraft = mem_r32(mem_r32(G_EXIT) + 12), geometry = aircraft + 32 * engine;
        const u32 axis = aircraft + 88 + 16 * engine;
        const u32 origin_xy = mem_r32(axis), origin_z = mem_r32(axis + 4);
        const u32 target_xy = mem_r32(axis + 8), target_z = mem_r32(axis + 12);
        mem_w32(work + 20, origin_xy);
        mem_w32(work + 24, origin_z);
        mem_w32(work + 28, target_xy);
        mem_w32(work + 32, target_z);
        const u32 steering = mem_r32(work + 8);
        for (u32 component = 0; component < 2; ++component) {
            const s32 angle = ((s16)(steering >> (16 * component)));
            if (!angle) continue;
            const u32 offset = component ? (angle < 0 ? 54u : 46u) : (angle < 0 ? 30u : 38u);
            const s32 adjustment = wrap_mul(mem_r16s(geometry + offset), AC3_ABS(angle)) >> 12;
            mem_w16(work + 30, mem_r16(work + 30) + ((u32)(adjustment)));
        }
        for (u32 i = 0; i < 3; ++i) {
            gte_mtc2(9 + i, ((u32)(mem_r16s(work + 20 + 2 * i))));
            gte_ctc2(21 + i, ((u32)(mem_r16s(work + 28 + 2 * i))));
        }
        gte_mtc2(8, ((u32)(thrust)));
        gte_op(0x980011u);
        const u32 vertex0_xy = mem_r32(geometry + 24), vertex0_z = mem_r32(geometry + 28);
        const u32 vertex1_xy = mem_r32(geometry + 32), vertex1_z = mem_r32(geometry + 36);
        mem_w32(work + 44, vertex0_xy);
        mem_w32(work + 48, vertex0_z);
        mem_w32(work + 52, vertex1_xy);
        mem_w32(work + 56, vertex1_z);
        for (u32 i = 0; i < 3; ++i) mem_w16(work + 36 + 2 * i, gte_mfc2(25 + i));
        gte_mtc2(0, mem_r32(work + 44));
        gte_mtc2(1, mem_r32(work + 48));
        gte_mtc2(2, mem_r32(work + 52));
        gte_mtc2(3, mem_r32(work + 56));
        gte_mtc2(4, mem_r32(geometry + 40));
        gte_mtc2(5, mem_r32(geometry + 44));
        const u32 packet = mem_r32(context + K_CURSOR), second = packet + 36;
        mem_w32(packet + 20, colour);
        gte_op(0x280030u);
        mem_w32(packet, (second & 0xFFFFFFu) | 0x08000000u);
        mem_w32(packet + 56, colour);
        mem_w32(packet + 4, 0x3A030303u);
        mem_w32(second, ((packet + 72) & 0xFFFFFFu) | 0x08000000u);
        mem_w32(second + 4, 0x3A030303u);
        if (!mem_r32(work + 80) && (lib_rand() & 0xFFF) >= 2 * (3966 - thrust))
            mem_w32(work + 12, mem_r32(work + 12) | (1u << engine));
        mem_w32(work + 16, (mem_r32(work + 12) >> engine) & 0x55555555u);
        mem_w32(second + 8, gte_mfc2(12));
        mem_w32(second + 32, gte_mfc2(13));
        mem_w32(packet + 8, gte_mfc2(14));
        mem_w32(packet + 12, 0x00010101u);
        mem_w32(second + 12, 0x00010101u);
        gte_op(0x158002Du);
        mem_w16(work + 72, mem_r16(work + 20) - mem_r16(work + 52));
        mem_w16(work + 74, mem_r16(work + 22) - mem_r16(work + 46));
        const s32 depth = ((s32)(gte_mfc2(24)));
        gte_mtc2(0, mem_r32(work + 20));
        gte_mtc2(1, mem_r32(work + 24));
        gte_mtc2(2, mem_r32(work + 36));
        gte_mtc2(3, mem_r32(work + 40));
        gte_mtc2(4, mem_r32(geometry + 48));
        gte_mtc2(5, mem_r32(geometry + 52));
        mem_w32(packet + 28, 0x00030303u);
        mem_w32(second + 28, 0x00030303u);
        gte_op(0x280030u);
        const s32 relative_depth = wrap_sub(wrap_add(wrap_sar(depth, mem_r32(context + K_DEPTH_SHIFT) + 10), 4), mem_r16s(context + K_SUBJECT_DEPTH));
        const s32 bucket_index = AC3_CLAMP(relative_depth, -75, 76) >> 2;
        mem_w32(work + 68, ((u32)(bucket_index)));
        mem_w32(packet + 24, gte_mfc2(12));
        mem_w32(second + 24, gte_mfc2(12));
        mem_w32(packet + 16, gte_mfc2(13));
        mem_w32(second + 16, gte_mfc2(13));
        mem_w32(packet + 32, gte_mfc2(14));
        const u32 bucket = mem_r32(context + K_SUBJECT_OT) + 4u * ((u32)(bucket_index));
        flame_link(second, mem_r32(bucket));
        flame_link(bucket, mem_r32(context + K_CURSOR));
        mem_w32(context + K_CURSOR, packet + 72);
        if (mem_r32(work + 16)) draw_exhaust_particles(context, work);
        mem_w32(work + 4, mem_r32(work + 4) + 32);
    }
    const u32 paused = mem_r32(work + 80);
    if (paused) return paused;
    const u32 history = mem_r32(work + 12);
    mem_w32(mem_r32(context + K_FLAME_STATE) + 12, history);
    return history;
}
