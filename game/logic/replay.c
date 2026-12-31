/*
 * replay.c - translated from upstream AC3-decomp engine/sim/game/replay.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/tls.h"
#include "logic/draw.h"
#include "logic/vapour.h"
#include "logic/flares.h"
#include "logic/replay_player.h"

#include "logic/replay_ring.h"

#define K_RECORDER (0x800BD0B8u)

#define K_FX (0x800BCF90u)

#define K_RUMBLE (0x800BCBA4u)

#define K_KCD (0x800BCBA8u)

#define K_DEMO_STREAMS (0x800B2334u)

#define K_DEMO_STREAM_INDEX (0x800B23D8u)

#define K_REPLAY_STREAMS (0x800B4334u)

#define K_BULLETS (0x15D0u)

#define K_BULLET_MASKS (0x33D0u)

#define K_MISSILE_MASK (0x1548u)

#define K_TEXT_PRESS_START (0x80023610u)

#define K_TEXT_ACE_COMBAT3 (0x8002362Cu)

/* 800330CC */
void sim_tick_p9(void)
{
    
    GUEST_FRAME(f, 0x18);
    mem_w32(g_ac3.sp + 0x10, g_ac3.saved_ra);
    replay_frame();
    bullets_replay();
    sim_step7();
    sim_step8();
}

/* 800331E0 */
void sim_tick_p13(void)
{
    
    GUEST_FRAME(f, 0x30);
    mem_w32(g_ac3.sp + 0x2C, g_ac3.saved_ra);
    mem_w32(g_ac3.sp + 0x28, g_ac3.saved_s0);
    if (mem_r32(mem_r32(G_SCENE)) & 0x20000000u) return;
    const u32 view = mem_r32(mem_r32(G_WORLD) + 0x28);
    sim_step1();
    sim_step2();
    sim_step3();
    sim_step4();
    sim_step5();
    sim_step6();
    sim_step7();
    sim_step8();
    const u32 st = mem_r32(0x800BD098u);
    mem_w32(g_ac3.sp + 0x10, mem_r32(st + 0x1C));
    targeting_update(g_ac3.sp + 0x10);
    mem_w32(view + 0xBC, mem_r32(g_ac3.sp + 0x20));
    mem_w32(mem_r32(0x800BD098u) + 0x18, mem_r32(g_ac3.sp + 0x24));
}

/* 8007F8E4 */
void replay_frame(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 mode = mem_r32(mem_r32(G_WORLD) + 4);
    if (mode == 128) {
        replay_begin();
        return;
    }
    if (mode == 512) {
        replay_end();
        return;
    }
    const s32 done = replay_step();
    const u32 sc = mem_r32(G_SCENE);
    if (mem_r8(sc + 933)) {
        if ((mem_r32(sc + 300) & 0x10u) || done == 1) request_exit(512, mem_r32(mem_r32(G_WORLD) + 8));
        return;
    }
    if (mem_r32(sc + 300) & 0x40u) {
        request_exit(512, mem_r32(mem_r32(G_WORLD) + 8));
        return;
    }
    if (done == 1) {
        view_replay();
        replay_rewind();
        replay_tiles(0);
    }
}

/* 8007F448 */
void replay_begin(void)
{
    
    GUEST_FRAME(f, 0x20);
    rumble_clear();
    const u32 sc = mem_r32(G_SCENE);
    mem_w32(sc, mem_r32(sc) | 0x10000000u);
    u32 params = K_REPLAY_STREAMS;
    if (mem_r8(sc + 933)) {
        const u32 demo = ((u32)(mem_r16s(sc + 908)));
        params = mem_r32(K_DEMO_STREAMS + 4 * demo_stream(demo));
        if (!kcd_stream_on_this_disc(((u32)(mem_r16s(params))))) {
            const s32 k = ((s16)(mem_r16s(mem_r32(G_SCENE) + 908) % 6));
            params = K_REPLAY_STREAMS + 12 * ((u32)(k + 1));
        }
    }
    cd_request_stream(params, 0, 0);
    weapons_reset();
    view_replay();
    for (u32 i = 0; i < 64; ++i)
        word_copy(mem_r32(K_RECORDER) + 6224 + 32 * i, mem_r32(mem_r32(G_SLOTS) + 4 * i), 8);
    replay_rewind();
    replay_tiles(0);
    const u32 w = mem_r32(G_WORLD);
    const u32 k = mem_r32(w + 8);
    mem_w32(w, mem_r32(w) & 0xEFFFFFFFu);
    request_exit(256, k);
}

/* 8007F808 */
void replay_end(void)
{
    
    GUEST_FRAME(f, 0x20);
    cd_cancel_streams();
    replay_rewind();
    replay_tiles(1);
    const u32 r = mem_r32(K_RECORDER);
    mem_w32(r, 0);
    mem_w32(r + 4120, 0);
    const u32 sc = mem_r32(G_SCENE);
    mem_w32(sc, mem_r32(sc) & 0xEFFFFFFFu);
    for (u32 i = 0; i < 64; ++i)
        word_copy(mem_r32(mem_r32(G_SLOTS) + 4 * i), mem_r32(K_RECORDER) + 6224 + 32 * i, 8);
    weapons_reset();
    if (!mem_r8(mem_r32(G_SCENE) + 933)) {
        mission_end();
        return;
    }
    const u32 w = mem_r32(G_WORLD);
    mem_w32(w, mem_r32(w) | 0x10000000u);
}

/* 8007F298 */
void replay_rewind(void)
{
    
    GUEST_FRAME(f, 0x48);
    u32 r = mem_r32(K_RECORDER);
    const u32 oldest = mem_r32(r + 16);
    mem_w32(r + 0x1018, 0);
    mem_w32(r + 0x1840, 0xFFFFFFFFu);
    mem_w32(r + 0x1844, 0xFFFFFFFFu);
    mem_w32(r + 0x1848, 0);
    mem_w32(r + 0x101C, oldest);
    const u32 v = FRAME_AT(f, 0x10), mat = FRAME_AT(f, 0x18);
    lib_memset(v, 0, 8);
    mem_w16(v + 4, 0x4800);
    rot_matrix_yxz(mem_r32(K_RECORDER) + 0x1038, mat);
    geom_rot_at(mat);
    const V3 ahead = in_view(v3_at(v));
    r = mem_r32(K_RECORDER);
    v3_long_put(r + 0x1820, ahead);
    mem_w32(r + 0x1830, 0);
    mem_w32(r + 0x1834, 0);
    mem_w32(r + 0x1838, 0);
    mem_w32(r + 0x1820, mem_r32(r + 0x1820) << 3);
    mem_w32(r + 0x1828, mem_r32(r + 0x1828) << 3);
    mem_w32(r + 0x1824, mem_r32(r + 0x1824) << 3);
    effects_reset();
    flares_reset();
    vapour_reset();
    tls_quiet();
    trails_reset();
    weapons_reset();
    for (u32 i = 0; i < 64; ++i) word_copy(mem_r32(K_RECORDER) + 0x1020 + 32 * i, mem_r32(K_RECORDER) + 24 + 32 * i, 8);
    for (u32 i = 0; i < 64; ++i) word_copy(mem_r32(mem_r32(G_SLOTS) + 4 * i), mem_r32(K_RECORDER) + 24 + 32 * i, 8);
    view_replay_origin(mem_r32(mem_r32(G_SLOTS)) + 8, mem_r32(K_RECORDER) + 0x1820);
    view_replay_subject(0, 0, 0);
}

/* 8007F5B4 */
s32 replay_step(void)
{
    
    GUEST_FRAME(f, 0x30);
    u32 r = mem_r32(K_RECORDER);
    const s32 n = mem_r32s(r + 0x1018);
    if (n >= mem_r32s(r)) return 1;
    const u32 subject = mem_r32(r + 0x1840);
    u32 p = mem_r32(r + 0x101C);
    mem_w32(r + 0x1018, ((u32)(n + 1)));
    mem_w32(r + 0x14, 0);
    ReplayRing ring = replay_ring(r);
    do {
        if (!replay_next(&ring, &p)) return 1;
        p = replay_record(p);
    } while (!mem_r32(mem_r32(K_RECORDER) + 0x14));
    r = mem_r32(K_RECORDER);
    mem_w32(r + 0x101C, p);
    if (subject != mem_r32(r + 0x1840)) {
        mem_w32(r + 0x1848, 150);
        if (subject == 0xFFFFFFFFu) mem_w32(r + 0x1844, mem_r32(r + 0x1840));
    }
    if (mem_r32(r + 0x1848)) mem_w32(r + 0x1848, mem_r32(r + 0x1848) - 1);
    else mem_w32(r + 0x1844, mem_r32(r + 0x1840));
    const u32 slots = mem_r32(G_SLOTS);
    const u32 player = mem_r32(slots);
    const u32 play = r + 0x1020;
    mem_w32(r + 0x1820, mem_r32(play + 8) - mem_r32(player + 8));
    mem_w32(r + 0x1824, mem_r32(play + 12) - mem_r32(player + 12));
    mem_w32(r + 0x1828, mem_r32(play + 16) - mem_r32(player + 16));
    const s32 k = mem_r32s(r + 0x1844);
    if (k >= 0 && k < 64) {
        const u32 e = mem_r32(slots + 4 * ((u32)(k)));
        const u32 s = r + 0x1020 + 32 * ((u32)(k));
        mem_w32(r + 0x1830, mem_r32(s + 8) - mem_r32(e + 8));
        mem_w32(r + 0x1838, mem_r32(s + 16) - mem_r32(e + 16));
        mem_w32(r + 0x1834, mem_r32(s + 12) - mem_r32(e + 12));
    }
    /* (WATCH, replay_player.c: the director's shots are of another aircraft than the player's) */
    const s32 selected = replay_player_star();
    const s32 who = selected >= 0 && selected < 64 ? selected : 0;
    const u32 star = mem_r32(slots + 4 * (u32)who), way = who ? FRAME_AT(f, 0x10) : r + 0x1820;
    if (who) for (u32 c = 0; c < 12; c += 4) mem_w32(way + c, mem_r32(play + 32 * (u32)who + 8 + c) - mem_r32(star + 8 + c));
    for (u32 i = 0; i < 64; ++i) word_copy(mem_r32(mem_r32(G_SLOTS) + 4 * i), mem_r32(K_RECORDER) + 0x1020 + 32 * i, 8);
    view_replay_origin(star + 8, way);
    if (who) { view_replay_subject(0, 0, 0); return 0; }
    u32 subj = 0, kind = 0;
    const s32 shown = mem_r32s(mem_r32(K_RECORDER) + 0x1844);
    if (shown >= 0 && shown < 64) {
        const u32 e = mem_r32(mem_r32(G_SLOTS) + 4 * ((u32)(shown)));
        subj = e + 8;
        kind = 2;
        if (shown < 32) {
            kind = 1;
        } else {
            const s32 type = mem_r16s(e + 0x48);
            if (type == 35 || type == 36 || type == 43 || type == 61) kind = 1;
        }
    }
    view_replay_subject(subj, mem_r32(K_RECORDER) + 0x1830, kind);
    return 0;
}

/* 8007F1D4 */
u32 replay_record(u32 rec)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 words = mem_r32(rec) & 15u;
    if (!words) return rec + 4;
    const u32 base = mem_r32(K_RECORDER) + 0x1020;
    switch ((mem_r32(rec) >> 4) & 7u) {
    case 0: recorder_fold_state(rec, base); break;
    case 1: if (words >= 4) recorder_fold_move(rec, base); break;
    case 2: replay_weapon(rec); break;
    case 3: replay_effect(rec); break;
    case 4: if (words >= 2) tile_redo(rec); break;
    default: break;
    }
    return rec + 4 * words;
}

/* 8007E998 */
void replay_weapon(u32 rec)
{
    
    GUEST_FRAME(f, 0x58);
    const u32 h = mem_r32(rec);
    const u32 i = (h >> 9) & 0x7Fu;
    const u32 op = (h >> 7) & 3u;
    if ((op == 0 && (h & 15u) < 6) || (op == 2 && (h & 15u) < 4)) return;
    u32 whole(u32 w) { return mem_r32(w) & ~0xFFFu; }
    u32 angle(u32 w) { return ((u32)(((s32)(mem_r32(w) << 20)) >> 18)); }
    switch ((h >> 7) & 3u) {
    case 0: {
        const u32 vel = FRAME_AT(f, 0x28), pos = FRAME_AT(f, 0x10);
        mem_w32(vel, ((u32)(mem_r16s(rec + 2) << 6)));
        mem_w32(vel + 4, ((u32)(mem_r16s(rec + 4) << 6)));
        mem_w32(vel + 8, ((u32)(mem_r16s(rec + 6) << 6)));
        mem_w32(pos, whole(rec + 8));
        mem_w32(pos + 4, whole(rec + 12));
        mem_w32(pos + 8, whole(rec + 16));
        mem_w16(pos + 16, angle(rec + 8));
        mem_w16(pos + 18, angle(rec + 12));
        mem_w16(pos + 20, angle(rec + 16));
        bullet_replay_spawn(i, pos, vel, mem_r32(rec + 20));
        break;
    }
    case 1: bullet_replay_kill(i); break;
    case 2: {
        const u32 pos = FRAME_AT(f, 0x38);
        mem_w32(pos, whole(rec + 4));
        mem_w32(pos + 4, whole(rec + 8));
        mem_w32(pos + 8, whole(rec + 12));
        mem_w16(pos + 16, angle(rec + 4));
        mem_w16(pos + 18, angle(rec + 8));
        mem_w16(pos + 20, angle(rec + 12));
        missile_replay_show(i, mem_r16(rec + 2), pos);
        break;
    }
    case 3: missile_replay_hide(i); break;
    default: break;
    }
}

/* 8007F048 */
void replay_effect(u32 rec)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 h = mem_r32(rec);
    switch (h & 0xFu) {
    case 1: replay_gun_flash((h >> 9) & 0xFFu, (h >> 17) & 0xFFFu); break;
    case 3: replay_effect_at(mem_r8(rec + 4), rec); break;
    case 4: replay_effect_moving(mem_r8(rec + 3), rec); break;
    case 5: replay_effect_param(mem_r8(rec + 3), rec); break;
    default: break;
    }
}

/* 8007F9CC */
void replay_gun_flash(u32 kind, u32 t)
{
    
    const u32 g2 = mem_r32(K_FX) + 14664;
    mem_w32(g2, 1);
    mem_w16(g2 + 4, kind);
    mem_w16(g2 + 6, t);
}

/* 8007F9E8 */
void replay_effect_at(u32 kind, u32 rec)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 pos = FRAME_AT(f, 0x18);
    mem_w32(pos, ((u32)((mem_r32s(rec) >> 12) << 12)));
    mem_w32(pos + 4, ((u32)((mem_r32s(rec + 4) >> 12) << 12)));
    mem_w32(pos + 8, ((u32)((mem_r32s(rec + 8) >> 12) << 12)));
    const u32 a = (mem_r32(rec + 8) >> 4) & 0xFFu, b = (mem_r32(rec + 4) >> 8) & 0xFu;
    switch (kind) {
    case 0: hit_sparks(pos, a); break;
    case 1: ground_hit(pos, mem_r32(rec + 8) & 0xFu, a); break;
    case 2: wreck_scatter_fx(pos, b); break;
    case 3: spray_spawn(pos, ((s32)(a))); break;
    case 4: destroy_effect(pos, a); break;
    case 5: blast_effect_fx(pos, a); break;
    case 6: scenery_effect(pos, a, b); break;
    default: break;
    }
}

/* 8007FB24 */
void replay_effect_moving(u32 kind, u32 rec)
{
    
    GUEST_FRAME(f, 0x38);
    const u32 pos = FRAME_AT(f, 0x10), vel = FRAME_AT(f, 0x20);
    for (u32 k = 0; k < 12; k += 4) mem_w32(pos + k, mem_r32(rec + 4 + k) << 12);
    for (u32 k = 0; k < 12; k += 4) mem_w32(vel + k, ((u32)((mem_r32s(rec + 4 + k) >> 20) << 12)));
    const u32 tag = mem_r8(rec + 2), n = (mem_r32(rec) >> 9) & 0x7Fu;
    switch (kind) {
    case 0: air_burst(pos, vel); break;
    case 1: explosion_fall_fx(pos, vel, tag); break;
    case 2: smoke_fx(pos, vel, tag); break;
    case 3: player_explosion_fx(pos, vel); break;
    case 4: wreck_flames(pos, vel, n); break;
    case 5: debris_burst_fx(pos, vel, n); break;
    case 6: if (tag == PUFF_FLARE) flares_put(pos, vel); else puff_spawn(pos, vel, tag); break;
    case 7: smoke_puff(pos, vel); break;
    case 8: spark_shower_fx(pos, vel); break;
    case 9: laser_beam_fx(pos, vel); break;
    default: break;
    }
}

/* 8007FCA0 */
void replay_effect_param(u32 kind, u32 rec)
{
    
    GUEST_FRAME(f, 0x38);
    const u32 pos = FRAME_AT(f, 0x10), vel = FRAME_AT(f, 0x20);
    const u32 px = mem_r32(rec + 4) << 12, py = mem_r32(rec + 8) << 12, pz = mem_r32(rec + 12) << 12;
    mem_w32(pos, px);
    mem_w32(pos + 4, py);
    mem_w32(pos + 8, pz);
    const u32 vx = ((u32)((mem_r32s(rec + 4) >> 20) << 12));
    const u32 vy = ((u32)((mem_r32s(rec + 8) >> 20) << 12));
    const u32 vz = ((u32)((mem_r32s(rec + 12) >> 20) << 12));
    mem_w32(vel, vx);
    mem_w32(vel + 8, vz);
    mem_w32(vel + 4, vy);
    const u32 w = mem_r32(rec + 16);
    if (kind == 0) {
        fireball(pos, vel, (w & 0xFFFu) | (((w >> 12) & 0xFFFu) << 16));
    } else if (kind == 1) {
        const u32 s = w & 0xFFFu;
        if (s) {
            mem_w32(vel, wrap_shl(vx, s & 31u));
            mem_w32(vel + 4, wrap_shl(vy, s & 31u));
            mem_w32(vel + 8, wrap_shl(vz, s & 31u));
        }
        mem_w32(vel, mem_r32(vel) + px);
        mem_w32(vel + 8, mem_r32(vel + 8) + pz);
        mem_w32(vel + 4, mem_r32(vel + 4) + py);
        spark_add(pos, vel, (w >> 12) & 0xFFFu, mem_r8(rec + 2));
    }
}

/* 8007EB50 */
void tile_redo(u32 rec)
{
    
    GUEST_FRAME(f, 0x18);
    tile_set(mem_r8(rec + 4), mem_r8(rec + 5), ((s32)(mem_r32(rec) >> 23)));
}

/* 8007EB80 */
void tile_undo(u32 rec)
{
    
    GUEST_FRAME(f, 0x18);
    tile_set(mem_r8(rec + 4), mem_r8(rec + 5), ((s32)((mem_r32(rec) >> 14) & 0x1FFu)));
}

/* 8007EBB4 */
u32 replay_tile_record(u32 rec, u32 end, u32 redo)
{
    
    GUEST_FRAME(f, 0x20);
    mem_w32(end, 0);
    const u32 h = mem_r32(rec);
    const u32 kind = (h >> 4) & 7u;
    const u32 words = h & 15u;
    if (!words) return rec + 4;
    if (kind == 0) {
        if (!((h >> 7) & 7u)) mem_w32(end, 1);
    } else if (kind == 4 && words >= 2) {
        if (redo) tile_redo(rec);
        else tile_undo(rec);
    }
    return rec + 4 * words;
}

/* 8007EC54 */
void replay_tiles(u32 redo)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 end = FRAME_AT(f, 0x10);
    ReplayRing ring = replay_ring(mem_r32(K_RECORDER));
    u32 p = mem_r32(mem_r32(K_RECORDER) + 16);
    for (s32 i = 0; i < mem_r32s(mem_r32(K_RECORDER)); ++i) {
        mem_w32(end, 0);
        do {
            if (!replay_next(&ring, &p)) return;
            p = replay_tile_record(p, end, redo);
        } while (!mem_r32(end));
    }
}

/* 8006C6B8 */
void missile_replay_show(u32 i, u32 model, u32 at)
{
    if (i >= 32) return;
    const u32 wp = mem_r32(G_WEAPONS);
    const u32 o = wp + 200 + 164 * i;
    mem_w32(wp + K_MISSILE_MASK, mem_r32(wp + K_MISSILE_MASK) | wrap_shl(1u, i & 31u));
    mem_w8(o + 0x34, model);
    mem_w8(o + 0x35, model >> 8);
    mem_w32(o + 0x1C, mem_r32(at));
    mem_w32(o + 0x20, mem_r32(at + 4));
    mem_w32(o + 0x24, mem_r32(at + 8));
    mem_w16(o + 0x2C, mem_r16(at + 16));
    mem_w16(o + 0x2E, mem_r16(at + 18));
    mem_w16(o + 0x30, mem_r16(at + 20));
}

/* 8006C740 */
void missile_replay_hide(u32 i)
{
    if (i >= 32) return;
    const u32 wp = mem_r32(G_WEAPONS);
    mem_w32(wp + K_MISSILE_MASK, mem_r32(wp + K_MISSILE_MASK) & ~wrap_shl(1u, i & 31u));
}

/* 8006C760 */
void bullet_replay_spawn(u32 i, u32 at, u32 vel, u32 gun)
{
    
    if (gun >= 6 || i >= 128) return;
    GUEST_FRAME(f, 0x60);
    const u32 mask = mem_r32(G_WEAPONS) + K_BULLET_MASKS
        + 4u * ((u32)(((s32)(i)) >> 5));
    mem_w32(mask, mem_r32(mask) | wrap_shl(1u, i & 31u));
    const u32 rot = FRAME_AT(f, 0x10), end = FRAME_AT(f, 0x30), v = FRAME_AT(f, 0x40);
    rot_matrix_yxz(at + 16, rot);
    geom_rot_at(rot);
    const u32 b = mem_r32(G_WEAPONS) + K_BULLETS + 60 * i;
    static const struct { u32 flags, life, tracer; } kGuns[6] = {
        {0x20410u, 37, 0x800}, {0x20820u, 24, 0x990}, {0x41040u, 62, 0x4C0},
        {0x82080u, 35, 0},     {0x94103u, 16, 0},     {0x98202u, 16, 0x800},
    };
    {
        mem_w32(b, kGuns[gun].flags);
        mem_w32(b + 4, kGuns[gun].life);
        mem_w16(v, 0);
        mem_w16(v + 2, 0);
        mem_w16(v + 4, kGuns[gun].tracer);
    }
    v3_long_put(end, in_view(v3_at(v)));
    mem_w32(b + 8, mem_r32(at));
    mem_w32(b + 12, mem_r32(at + 4));
    mem_w32(b + 16, mem_r32(at + 8));
    mem_w32(b + 0x18, mem_r32(b + 8) + (mem_r32(end) << 8));
    mem_w32(b + 0x1C, mem_r32(b + 12) + (mem_r32(end + 4) << 8));
    mem_w32(b + 0x20, mem_r32(b + 16) + (mem_r32(end + 8) << 8));
    mem_w32(b + 0x28, mem_r32(vel));
    mem_w32(b + 0x2C, mem_r32(vel + 4));
    mem_w32(b + 0x30, mem_r32(vel + 8));
}

/* 8006C99C */
void bullet_replay_kill(u32 i)
{
    
    mem_w32(mem_r32(G_WEAPONS) + K_BULLETS + 60 * i + 4, 0);
}

/* 8006CB10 */
void bullets_replay(void)
{
    
    GUEST_FRAME(f, 0x18);
    bullet_replay_update();
}

/* 800822A4 */
void debris_burst_fx(u32 pos, u32 vel, u32 kind)
{
    
    GUEST_FRAME(f, 0x38);
    const s32 vx = mem_r32s(vel), vy = mem_r32s(vel + 4), vz = mem_r32s(vel + 8);
    const u32 x = mem_r32(pos) + ((u32)(vx)) + ((u32)(((lib_rand() & 0x3F) - 32) << 12));
    const u32 y = mem_r32(pos + 4) + ((u32)(vy)) + ((u32)(((lib_rand() & 0x3F) - 32) << 12));
    const u32 z = mem_r32(pos + 8) + ((u32)(vz)) + ((u32)(((lib_rand() & 0x3F) - 32) << 12));
    const s32 sx = vx >> 9, sy = vy >> 9, sz = vz >> 9;
    const s32 r = lib_rand();
    if (kind == 1) {
        spray_spawn(pos, 512);
    } else {
        const u32 fx = mem_r32(K_FX);
        { const u32 a = pool_take(fx + 1536, 3, 7); if (a) {
            mem_w32(a, 0x100000);
            mem_w16(a + 0x18, 0x100);
            mem_w32(a + 4, x);
            mem_w32(a + 8, y);
            mem_w32(a + 12, z);
            mem_w16(a + 0x16, 0);
            mem_w16(a + 0x1A, ((u32)((r & 0xF) + 0x5A)));
        } }
        { const u32 a = pool_take(mem_r32(K_FX) + 1536, 3, 7); if (a) {
            mem_w32(a, 0x640000);
            mem_w16(a + 0x10, ((u32)(-sx - 0x40 + (r & 0x7F))));
            mem_w16(a + 0x12, ((u32)(((r >> 3) & 0x7F) - 0xB0)));
            mem_w16(a + 0x16, 0x80);
            mem_w16(a + 0x18, 0x210);
            mem_w32(a + 4, x);
            mem_w32(a + 8, y);
            mem_w32(a + 12, z);
            mem_w16(a + 0x14, ((u32)(-sz - 0x40 + ((r >> 6) & 0x7F))));
            mem_w16(a + 0x1A, ((u32)((r & 0x3F) + 0x44)));
        } }
    }
    if (!(r & 1)) return;
    const u32 d = pool_take(mem_r32(K_FX) + 4248, 10, 7);
    if (!d) return;
    mem_w32(d, 0x180000);
    mem_w32(d + 4, x);
    mem_w32(d + 8, y);
    mem_w32(d + 12, z);
    const s32 q = lib_rand();
    mem_w16(d + 0x10, ((u32)(-sx - 0x80 + (q & 0xFF))));
    mem_w16(d + 0x12, ((u32)(-sy - 0x80 + ((q >> 3) & 0xFF))));
    mem_w16(d + 0x16, 0x188);
    mem_w16(d + 0x14, ((u32)(-sz - 0x80 + ((q >> 6) & 0xFF))));
    mem_w16(d + 0x18, 0);
    mem_w16(d + 0x1A, ((u32)((q & 7) + 0x10)));
}

/* 80079680 */
void view_replay(void)
{
    
    GUEST_FRAME(f, 0x18);
    view_set(mem_r32(mem_r32(G_WORLD) + 40), 0x200, mem_r32(mem_r32(G_SLOTS)));
    view_flag(0);
}

/* 800796B8 */
void view_replay_origin(u32 at, u32 off)
{
    
    const u32 v = mem_r32(mem_r32(G_WORLD) + 40);
    mem_w32(v + 0x10C, mem_r32(at));
    mem_w32(v + 0x110, mem_r32(at + 4));
    mem_w32(v + 0x114, mem_r32(at + 8));
    mem_w16(v + 0x11C, mem_r16(at + 16));
    mem_w16(v + 0x11E, mem_r16(at + 18));
    mem_w16(v + 0x120, mem_r16(at + 20));
    mem_w32(v + 0x124, mem_r32(off));
    mem_w32(v + 0x128, mem_r32(off + 4));
    mem_w32(v + 0x12C, mem_r32(off + 8));
}

/* 80079730 */
void view_replay_subject(u32 at, u32 off, u32 kind)
{
    
    if (!at || !kind) {
        mem_w16(mem_r32(mem_r32(G_WORLD) + 40) + 0x15C, 0);
        return;
    }
    const u32 v = mem_r32(mem_r32(G_WORLD) + 40);
    mem_w32(v + 0x134, mem_r32(at));
    mem_w32(v + 0x138, mem_r32(at + 4));
    mem_w32(v + 0x13C, mem_r32(at + 8));
    mem_w16(v + 0x144, mem_r16(at + 16));
    mem_w16(v + 0x146, mem_r16(at + 18));
    mem_w16(v + 0x148, mem_r16(at + 20));
    mem_w32(v + 0x14C, mem_r32(off));
    mem_w32(v + 0x150, mem_r32(off + 4));
    mem_w32(v + 0x154, mem_r32(off + 8));
    const u32 v2 = mem_r32(mem_r32(G_WORLD) + 40);
    if (!mem_r16s(v2 + 0x15C)) mem_w16(v2 + 0x15E, 1);
    mem_w16(mem_r32(mem_r32(G_WORLD) + 40) + 0x15C, kind);
}

/* 8007DA1C */
void trails_reset(void)
{
    
    mem_w32(mem_r32(G_TRAILS), 0);
    mem_w32(mem_r32(G_TRAILS) + 0x12124, 0);
    for (u32 i = 0; i < 32; ++i) mem_w8(mem_r32(G_TRAILS) + 0x12104 + i, 0xFF);
    for (u32 i = 0; i < 32; ++i) mem_w8(mem_r32(G_TRAILS) + 0x1C228 + i, 0xFF);
}

/* 8002937C */
void rumble_clear(void)
{
    
    u32 p = mem_r32(K_RUMBLE);
    for (int k = 0; k < 6; ++k, p += 4) mem_w8(p, 0);
}

/* 8002B504 */
s32 disc_number(void)
{
    
    const s32 v = mem_r32s(mem_r32(K_KCD) + 12);
    return v == 5 ? -1 : v;
}

/* AC3ext: the disc a check that wants disc `wanted` should see. On the
 * joined disc (disc 1 with disc 2's streams, psx_cd_both_discs) either
 * disc's content is in the drive, so it is the wanted one, as if the player
 * had swapped. (Calling it the game's disc 3, which every check accepts,
 * took the checks' other branch: the disc-2 cutscenes and missions then
 * ran their streams without their scripts, subtitles stuck.) */
s32 disc_number_for(u32 wanted)
{
    const s32 v = disc_number();
    if ((v == 1 || v == 2) && (wanted == 1 || wanted == 2) && PSX_HW_PRESENT && psx_cd_both_discs()) return (s32)wanted;
    return v;
}

/* 8002CB58 */
bool kcd_stream_on_this_disc(u32 id)
{
    
    GUEST_FRAME(f, 0x18);
    if (((u32)(disc_number() - 1)) >= 3u) return false;
    return mem_r32s(kcd_entry(id)) < 0;
}

/* 80056964 */
u32 demo_stream(u32 demo)
{
    
    return mem_r8(K_DEMO_STREAM_INDEX + demo);
}

/* 8003563C */
u32 text_line(u32 ot, u32 p, u32 x, u32 y, u32 color, u32 str)
{
    char text[64];
    u32 n = 0;
    for (u32 c; n < sizeof text - 1 && (c = mem_r8(str)) != 0; ++str) text[n++] = (char)c;
    text[n] = 0;
    return text_chars(ot, p, x, y, color, text);
}

/* the same for a string of our own */
/* onto: how the letters go on what lies under them, as the pause menu's words
 * do: 36h added (what is chosen), 56h taken away (what is not) */
u32 text_chars_onto(u32 ot, u32 p, u32 x, u32 y, u32 color, const char *text, u32 onto)
{
    GUEST_FRAME(f, 0x18);
    const u32 tag = color | 0x76000000u;
    for (u32 c = (u8)*text++; c; c = (u8)*text++) {
        const s32 t = ((s32)(c)) - 0x20;
        if (t) {
            const u32 uv = ((((u32)(t & 0xF)) << 3) + 0x80) | ((((u32)(t >> 4)) << 11) + 0x4700) |
                           0x7F980000u;
            const u32 run = gr_pos();
            GsRect *r = dr_rect(tag, dr_pt(x, y), 0);
            r->uv = (u16)uv; r->clut = (u16)(uv >> 16);
            p = dr_link(ot, run, p);
            if (t == 0x2D || t == 0x37) x += 1;
            if (t == 0x3B || t == 0x3D) x -= 4;
            if (((u32)(t - 0x1A)) < 2u) x -= 5;
        }
        x += 8;
    }
    return pause_mode(ot, p, onto);
}
u32 text_chars(u32 ot, u32 p, u32 x, u32 y, u32 color, const char *text) { return text_chars_onto(ot, p, x, y, color, text, 0x36); }

/* 8003545C */
u32 replay_caption(u32 ot, u32 p)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 i = (mem_r32(mem_r32(G_SCENE) + 40) << 10) & 0x7C00u;
    const s32 v = (((s32)(((s16)(mem_r16(G_SIN_COS + i))))) >> 3) + 0x800;
    const u32 level = ((u32)((v * 9) >> 8));
    p = pause_mode(ot, p, 0x35);
    void text(u32 x, u32 uv) {
        mem_w32(FRAME_AT(f, 0x10), uv);
        mem_w32(FRAME_AT(f, 0x14), level);
        p = pause_text(x, 28, ot, p, uv, level);
    }
    text(16, 0x800B0AD0u);
    text(45, 0x800B0AD8u);
    p = pause_mode(ot, p, 0x35);
    const s32 t = mem_r32s(mem_r32(G_WORLD) + 12);
    if (t < 91) return p;
    s32 fade = (t - 90) * 4;
    if (fade >= 65) fade = 64;
    const u32 color = ((u32)(fade)) << 8;
    mem_w32(FRAME_AT(f, 0x10), color);
    mem_w32(FRAME_AT(f, 0x14), K_TEXT_PRESS_START);
    return text_line(ot, p, 48, 212, color, K_TEXT_PRESS_START);
}

/* 80035578 */
u32 replay_banner(u32 ot, u32 p, s32 level)
{
    
    GUEST_FRAME(f, 0x20);
    if (level >= 4097) level = 4096;
    if (level < 0) level = 0;
    const s32 g2 = (level * 31 * 4) >> 13;
    const u32 run = gr_pos();
    dr_rect((((u32)(g2)) << 8) | 0x62000000u, dr_pt(0, 0xD8), 0x00020140u);
    p = dr_link(ot, run, p);
    const u32 color = ((u32)(level >> 7)) << 8;
    mem_w32(FRAME_AT(f, 0x10), color);
    mem_w32(FRAME_AT(f, 0x14), K_TEXT_ACE_COMBAT3);
    return text_line(ot, p, 224, 208, color, K_TEXT_ACE_COMBAT3);
}

/* what it draws over the replay: true for its banner */
bool replay_viewer_over(void)
{
    const u32 sc = mem_r32(G_SCENE), w = mem_r32(G_WORLD);
    if (mem_r8(sc + 933)) {
        mem_w32(w + 20, replay_banner(mem_r32(sc + 12), mem_r32(w + 20), 0x1000));
        return true;
    }
    if (!mem_r8(sc + 926) && replay_player_text()) mem_w32(w + 20, replay_caption(mem_r32(sc + 12), mem_r32(w + 20)));
    mem_w32(w + 20, replay_player_draw(mem_r32(sc + 12), mem_r32(w + 20)));
    return false;
}
void replay_viewer_tail(void)
{
    if (replay_viewer_over()) {
        if (mem_r32(mem_r32(G_WORLD)) & 0x10000000u) {
            sound_reset();
            cd_reset(0, 0);
            const u32 s2 = mem_r32(G_SCENE);
            if (mem_r8(s2 + 933) == 1 || (mem_r32(s2 + 296) & 0x10u)) {
                mem_w8(s2 + 933, 0);
                g_ac3.phase_result = mem_r32(mem_r32(G_SCENE) + 928) | 0x60000000u;
                return;
            }
            g_ac3.phase_result = 0x50000000u;
            return;
        }
    }
    g_ac3.phase_result = world_frame();
}

/* 80035044 */
void continue_menu_input(void)
{
    
    const u32 w = mem_r32(G_WORLD);
    mem_w32(w, mem_r32(w) | 0x40u);
    const u32 cur = w + 670;
    if (mem_r32(mem_r32(G_SCENE) + 304) & 1u) mem_w16(cur, mem_r16(cur) - 1);
    if (mem_r32(mem_r32(G_SCENE) + 304) & 2u) mem_w16(cur, mem_r16(cur) + 1);
    if (mem_r16s(cur) < 0) mem_w16(cur, 1);
    if (mem_r16s(cur) >= 2) mem_w16(cur, 0);
    if (!(mem_r32(mem_r32(G_SCENE) + 300) & 0x10u)) return;
    const s32 c = mem_r16s(cur);
    if (c == 0) mem_w32(mem_r32(G_WORLD), mem_r32(mem_r32(G_WORLD)) | 0x40000000u);
    else if (c == 1) mem_w32(mem_r32(G_WORLD), mem_r32(mem_r32(G_WORLD)) | 0x80000000u);
}

/* 80035184 */
u32 continue_menu_draw(u32 ot, u32 p)
{
    
    GUEST_FRAME(f, 0x38);
    const u32 title = FRAME_AT(f, 0x18), menu = FRAME_AT(f, 0x20);
    mem_w32(title, mem_r32(0x800BCBD0u));
    mem_w32(title + 4, mem_r32(0x800BCBD4u));
    mem_w32(menu, mem_r32(0x800BCBD8u));
    mem_w32(menu + 4, mem_r32(0x800BCBDCu));
    const u32 cur = mem_r32(G_WORLD) + 670;
    const u32 kRowY = 0x800B0AF4u;
    void row(u32 k, s32 dx, u32 uv) {
        const bool lit = mem_r16s(cur) == ((s32)(k));
        const u32 level = lit ? 96u : 64u;
        mem_w32(FRAME_AT(f, 0x10), uv);
        mem_w32(FRAME_AT(f, 0x14), level);
        const u32 x = ((u32)(mem_r16s(menu) + dx));
        const u32 y = ((u32)(mem_r16s(menu + 2))) + mem_r32(kRowY + 4 * k) + 5;
        p = pause_text(x, y, ot, p, uv, level);
        p = pause_mode(ot, p, lit ? 0x35 : 0x55);
    }
    row(0, 58, 0x800B0AB8u);
    row(1, 64, 0x800B0AC0u);
    mem_w16(menu + 2, mem_r16(menu + 2) + mem_r16(kRowY + 4 * ((u32)(mem_r16s(cur)))));
    p = pause_box(ot, p, menu, 1);
    p = pause_mode(ot, p, 0x55);
    p = pause_box(ot, p, title, 2);
    mem_w32(FRAME_AT(f, 0x10), 0x800B0AC8u);
    mem_w32(FRAME_AT(f, 0x14), 0xC0);
    p = pause_text(125, 90, ot, p, 0x800B0AC8u, 0xC0);
    return pause_mode(ot, p, 0x15);
}
