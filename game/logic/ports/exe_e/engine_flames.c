/*
 * ports/exe_e/engine_flames.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/engine_flames.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"

#define K_CURSOR (4)
#define K_DEPTH_SHIFT (12)
#define K_FLAME_WORK (16)

#define K_SUBJECT_DEPTH (1014)
#define K_SUBJECT_OT (1016)
#define K_FLAME_STATE (1020)

/* A player's or a near aircraft is projected at a scale of its own
 * (model_draw.c, work + 12: SZ is 2^shift times the world's). The hull's
 * depths come down by it, and the exhaust's did not: found by position its
 * flames were four times as far as the nozzle they come out of, cut off by
 * every hull polygon before them, and the haze took the depth of the whole
 * aircraft's entry, in front of all of it: seen from the side or below, the
 * sky it had copied showed as specks on the fuselage. */
static inline u16 exhaust_z(u32 context, u32 sz)
{
    const u32 z = sz >> (mem_r32(context + K_DEPTH_SHIFT) & 31u);
    return (u16)(sz && !z ? 1u : z);
}
extern int g_own_depth;
static inline bool exhaust_own(void) { return g_own_depth && gte_fast_on; }

/* 8008C644 */
u32 draw_exhaust_particles(u32 context, u32 work)
{
    
    const u32 noise = mem_r32(0x800BCF90u), run = gr_pos();
    dr_state(0xE6000001u);
    dr_state(0xE1000217u);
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
        gte_op(0x180001u);
        mem_w32(work + 92, gte_mfc2(14));
        if (AC3_ABS(mem_r16s(work + 92)) >= 153 || AC3_ABS(mem_r16s(work + 94)) >= 119) continue;
        const u32 screen_x = mem_r16(work + 92), sz = gte_mfc2(19);
        mem_w16(work + 92, screen_x - 8);
        /* what is behind the particle, bent: a strip of the picture so far,
         * drawn back through a palette of its own */
        dr_copy(((screen_x + 152) & 0x3FFu) | ((mem_r16(work + 94) + buffer_y + 120) & 0x1FFu) << 16, 0x012B0160u, 0x00010010u);
        mem_w16(work + 94, mem_r16(work + 94) - 2);
        GsRect *r = dr_rect(0x67000000u, mem_r32(work + 92), 0x00050010u);
        r->uv = (u16)(((sample >> 1) & 15u) << 8);
        r->clut = 0x4AD6;
        if (exhaust_own()) r->z = exhaust_z(context, sz);
    }
    if (gr_pos() == run + 2) { gr_drop(run); return mem_r32(context + K_CURSOR); }
    dr_state(0xE6000000u);
    dr_state(0xE1000220u);
    const s32 depth = AC3_MAX(-19, wrap_sub(mem_r32s(work + 68), 2));
    mem_w32(context + K_CURSOR, dr_link(mem_r32(context + K_SUBJECT_OT) + 4u * ((u32)(depth)), run, mem_r32(context + K_CURSOR)));
    return mem_r32(context + K_CURSOR);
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
        const u32 run = gr_pos();
        GsPoly *q0 = dr_poly(0x3A030303u), *q1 = dr_poly(0x3A030303u);
        dr_rgb4(q0, 0x00010101u, colour, 0x00030303u);
        dr_rgb4(q1, 0x00010101u, colour, 0x00030303u);
        gte_op(0x280030u);
        const u32 a[3] = { gte_mfc2(12), gte_mfc2(13), gte_mfc2(14) }, az[3] = { gte_mfc2(17), gte_mfc2(18), gte_mfc2(19) };
        const u16 af[3] = { (u16)gte_value_frac(a[0]), (u16)gte_value_frac(a[1]), (u16)gte_value_frac(a[2]) };
        if (!mem_r32(work + 80) && (lib_rand() & 0xFFF) >= 2 * (3966 - thrust))
            mem_w32(work + 12, mem_r32(work + 12) | (1u << engine));
        mem_w32(work + 16, (mem_r32(work + 12) >> engine) & 0x55555555u);
        q1->xy[0] = gte_mfc2(12);
        q1->xy[3] = gte_mfc2(13);
        q0->xy[0] = gte_mfc2(14);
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
        gte_op(0x280030u);
        const s32 relative_depth = wrap_sub(wrap_add(wrap_sar(depth, mem_r32(context + K_DEPTH_SHIFT) + 10), 4), mem_r16s(context + K_SUBJECT_DEPTH));
        const s32 bucket_index = AC3_CLAMP(relative_depth, -75, 76) >> 2;
        mem_w32(work + 68, ((u32)(bucket_index)));
        q0->xy[2] = q1->xy[2] = gte_mfc2(12);
        q0->xy[1] = q1->xy[1] = gte_mfc2(13);
        q0->xy[3] = gte_mfc2(14);
        if (exhaust_own()) {   /* (corners: q1 a0 b1 b0 a1, q0 a2 b1 b0 b2) */
            const u32 b[3] = { gte_mfc2(12), gte_mfc2(13), gte_mfc2(14) }, bz[3] = { gte_mfc2(17), gte_mfc2(18), gte_mfc2(19) };
            const u16 bf[3] = { (u16)gte_value_frac(b[0]), (u16)gte_value_frac(b[1]), (u16)gte_value_frac(b[2]) };
            const u16 f0[4] = { af[2], bf[1], bf[0], bf[2] }, f1[4] = { af[0], bf[1], bf[0], af[1] };
            u16 z0[4] = { (u16)az[2], (u16)bz[1], (u16)bz[0], (u16)bz[2] }, z1[4] = { (u16)az[0], (u16)bz[1], (u16)bz[0], (u16)az[1] };
            for (u32 i = 0; i < 4; ++i) { z0[i] = exhaust_z(context, z0[i]); z1[i] = exhaust_z(context, z1[i]); }
            dr_notes(q0, f0, z0, NOTE_DEPTH_OWN);
            dr_notes(q1, f1, z1, NOTE_DEPTH_OWN);
        }
        mem_w32(context + K_CURSOR, dr_link(mem_r32(context + K_SUBJECT_OT) + 4u * ((u32)(bucket_index)), run, mem_r32(context + K_CURSOR)));
        if (mem_r32(work + 16)) draw_exhaust_particles(context, work);
        mem_w32(work + 4, mem_r32(work + 4) + 32);
    }
    const u32 paused = mem_r32(work + 80);
    if (paused) return paused;
    const u32 history = mem_r32(work + 12);
    mem_w32(mem_r32(context + K_FLAME_STATE) + 12, history);
    return history;
}
