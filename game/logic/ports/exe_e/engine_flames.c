/*
 * ports/exe_e/engine_flames.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/engine_flames.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/split.h"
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
static inline Corner exhaust(u32 context, const Spot *at) { return corner_at(at, mem_r32(context + K_DEPTH_SHIFT) & 31u); }

/* 8008C644 */
u32 draw_exhaust_particles(u32 context, u32 work)
{
    
    const u32 noise = mem_r32(0x800BCF90u), run = gr_pos();
    dr_state(0xE6000001u);
    dr_state(0xE1000217u);
    u32 sample = (((u32)(mem_r32s(context + K_FLAME_STATE) >> 3)) -
                  2u * mem_r32(work + 4)) & 255u;
    s32 velocity = mem_r16s(work + 78);
    u32 history = mem_r32(work + 16);
    s32 distance = mem_r16s(work + 76) - (mem_r16(noise + 2 * sample) & 127u);
    const u32 buffer_y = picture_buffer() ? 256u : 0u;
    if (g_smooth_half) distance -= velocity >> 1;       /* (a tick is one step down the stream) */
    for (u32 age = 0; age < 16 && history; ++age, history >>= 2) {
        distance = wrap_add(distance, velocity);
        velocity = wrap_sub(velocity, velocity >> 6);
        sample += 2;
        if (!(history & 1u)) continue;
        const V3 along = v3_between(v3_at(work + 20), v3_at(work + 28), (s16)distance);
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
        mem_w16(work + 84, mem_r16(work + 84) + (u32)along.x);
        mem_w16(work + 86, mem_r16(work + 86) + (u32)along.y);
        Spot at;
        geom_project(&at, v3(mem_r16s(work + 84), mem_r16s(work + 86), (s16)along.z));
        mem_w32(work + 92, at.xy);
        if (AC3_ABS(mem_r16s(work + 92)) >= 153 || AC3_ABS(mem_r16s(work + 94)) >= 119) continue;
        const u32 screen_x = mem_r16(work + 92);
        mem_w16(work + 92, screen_x - 8);
        /* what is behind the particle, bent: a strip of the picture so far,
         * drawn back through a palette of its own */
        dr_copy(((screen_x + 152) & 0x3FFu) | ((mem_r16(work + 94) + buffer_y + 120) & 0x1FFu) << 16, 0x012B0160u, 0x00010010u);
        mem_w16(work + 94, mem_r16(work + 94) - 2);
        GsRect *r = dr_rect(0x67000000u, mem_r32(work + 92), 0x00050010u);
        r->uv = (u16)(((sample >> 1) & 15u) << 8);
        r->clut = 0x4AD6;
        r->z = corner_scaled(exhaust(context, &at), 0).z;               /* (a rectangle's depth is the terrain's: four times too far, the hull hid it) */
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
        const u32 target = mem_r32(definition + 20);
        geom_far((s32)(target & 255u) << 4, (s32)(target >> 8 & 255u) << 4, (s32)(target >> 16 & 255u) << 4);
        colour = hazed(mem_r32(definition + 16), thrust) & 0xFFFFFFu;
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
        const u32 vertex0_xy = mem_r32(geometry + 24), vertex0_z = mem_r32(geometry + 28);
        const u32 vertex1_xy = mem_r32(geometry + 32), vertex1_z = mem_r32(geometry + 36);
        mem_w32(work + 44, vertex0_xy);
        mem_w32(work + 48, vertex0_z);
        mem_w32(work + 52, vertex1_xy);
        mem_w32(work + 56, vertex1_z);
        v3_put(work + 36, v3_between(v3_at(work + 20), v3_at(work + 28), thrust));
        const V3 rim[3] = { v3_at(work + 44), v3_at(work + 52), v3_at(geometry + 40) };
        const u32 run = gr_pos();
        dr_additive();
        GsPoly *q0 = dr_poly(0x3A030303u), *q1 = dr_poly(0x3A030303u);
        dr_rgb4(q0, 0x00010101u, colour, 0x00030303u);
        dr_rgb4(q1, 0x00010101u, colour, 0x00030303u);
        Spot a[3], b[3];
        geom_project3(a, rim);
        if (!mem_r32(work + 80) && (lib_rand() & 0xFFF) >= 2 * (3966 - thrust))
            mem_w32(work + 12, mem_r32(work + 12) | (1u << engine));
        mem_w32(work + 16, (mem_r32(work + 12) >> engine) & 0x55555555u);
        mem_w16(work + 72, mem_r16(work + 20) - mem_r16(work + 52));
        mem_w16(work + 74, mem_r16(work + 22) - mem_r16(work + 46));
        const s32 depth = wrap_mul((s16)geom.zsf3, a[0].z + a[1].z + a[2].z);
        const V3 tail[3] = { v3_at(work + 20), v3_at(work + 36), v3_at(geometry + 48) };
        geom_project3(b, tail);
        const s32 relative_depth = wrap_sub(wrap_add(wrap_sar(depth, mem_r32(context + K_DEPTH_SHIFT) + 10), 4), mem_r16s(context + K_SUBJECT_DEPTH));
        const s32 bucket_index = AC3_CLAMP(relative_depth, -75, 76) >> 2;
        mem_w32(work + 68, ((u32)(bucket_index)));
        const Corner tip = exhaust(context, &b[1]), root = exhaust(context, &b[0]);
        dr_at4(q0, NOTE_FRACTIONS | NOTE_DEPTHS, exhaust(context, &a[2]), tip, root, exhaust(context, &b[2]));
        dr_at4(q1, NOTE_FRACTIONS | NOTE_DEPTHS, exhaust(context, &a[0]), tip, root, exhaust(context, &a[1]));
        /* Additive flames test depth but never write it. A later opaque
         * nozzle face could therefore erase a nearer tip. Entry zero runs
         * after the hull (including its own polygons). Keep the original
         * rim bucket above for the heat-haze screen copies only. */
        const u32 last = mem_r32(context + K_SUBJECT_OT) - 19u * 4u;
        mem_w32(context + K_CURSOR, dr_link(last, run, mem_r32(context + K_CURSOR)));
        if (mem_r32(work + 16)) draw_exhaust_particles(context, work);
        mem_w32(work + 4, mem_r32(work + 4) + 32);
    }
    const u32 paused = mem_r32(work + 80);
    if (paused) return paused;
    const u32 history = mem_r32(work + 12);
    mem_w32(mem_r32(context + K_FLAME_STATE) + 12, history);
    return history;
}
