/*
 * ports/exe_b/cutscene.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_b/cutscene.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_SAVED_VIEW (0x800BCF58u)

#define K_HEAP_MARK (0x800BCF5Cu)

#define K_CURSOR (0x800BCF60u)

#define K_STATE (0x800BCF64u)

#define K_LENGTH (0x800BCF68u)

#define K_PLAYING (0x800BCF6Cu)

#define K_SKIP_ASKED (0x800BCF70u)

#define K_FRAMES_LEFT (0x800BCF74u)

#define K_LOADED (0x800BCF78u)

#define K_CHUNK (0x800BCF80u)

#define K_SECTOR (0x800BCF84u)

#define K_CHUNK_FRAMES (0x800BCF88u)

#define K_CHUNK_FRAME (0x800BCF8Au)

#define K_STARVED (0x800BCF8Cu)

#define K_FX (0x800BCF90u)

#define K_MASK (0x800BCC10u)

#define K_HANDLERS (0x800B0F10u)

#define K_SCENE_STREAM (0x800B0F34u)

#define K_SCENE_ENTRY (0x800B0FF4u)

#define K_FRAME_BYTES (572u)

static u32 world_of(void)
{ return mem_r32(G_WORLD); }

static u32 scene_of(void)
{ return mem_r32(G_SCENE); }

static u32 scene_number(void)
{ return mem_r32(mem_r32(G_SCENE) + 4152); }

/* 80038D1C */
void scene_restore(u32 keep)
{
    
    GUEST_FRAME(f, 0x48);
    const u32 view = mem_r32(world_of() + 40);
    word_copy(view, mem_r32(K_SAVED_VIEW), 99);
    mem_w32(FRAME_AT(f, 0x10), mem_r32(world_of() + 648));
    view_fog(view, mem_r16s(view + 40), mem_r16s(view + 42), mem_r16s(view + 36), mem_r32(FRAME_AT(f, 0x10)));
    if (keep) {
        const u32 saved = FRAME_AT(f, 0x18);
        for (u32 i = 0; i < 64; ++i) {
            word_copy(saved, mem_r32(K_SAVED_VIEW) + 396 + 32 * i, 8);
            const u32 e = slot(i);
            mem_w32(e, mem_r32(saved));
            if (i == 0) player_place(e + 8);
        }
    } else {
        for (u32 i = 0; i < 64; ++i) word_copy(slot(i), mem_r32(K_SAVED_VIEW) + 396 + 32 * i, 8);
    }
    heap_set(mem_r32(K_HEAP_MARK));
    effects_reset();
    const u32 sc = scene_of();
    mem_w32(sc, mem_r32(sc) & ~0x10000000u);
    weapons_reset();
    mission_end();
}

/* 80038E48 */
u32 scene_weapons_clear(void)
{
    
    const u32 w = mem_r32(G_WEAPONS);
    mem_w32(w + 5448, 0);
    return w;
}

/* 80038E58 */
void scene_entities_hide(void)
{
    
    for (u32 i = 0; i < 64; ++i) {
        const u32 e = slot(i);
        mem_w32(e, mem_r32(e) & ~0x10000u);
    }
}

/* 80038E98 */
u32 scene_rec_view(u32 rec)
{
    
    const u32 view = mem_r32(world_of() + 40);
    mem_w16(view + 20, mem_r16(rec + 4));
    mem_w16(view + 22, mem_r16(rec + 6));
    mem_w16(view + 24, mem_r16(rec + 8));
    mem_w32(view + 4, mem_r32(rec + 12) << 12);
    mem_w32(view + 8, mem_r32(rec + 16) << 12);
    mem_w32(view + 12, mem_r32(rec + 20) << 12);
    return rec + 24;
}

/* 80038F00 */
u32 scene_rec_camera(u32 rec)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 view = mem_r32(world_of() + 40);
    s32 h = mem_r16s(view + 36), near = mem_r16s(view + 40), far = mem_r16s(view + 42);
    u32 change = 0;
    if (mem_r16(rec + 2) && h != mem_r16s(rec + 2)) {
        h = mem_r16s(rec + 2);
        change = 1;
    }
    if (mem_r16(rec + 4) && near != mem_r16s(rec + 4)) {
        near = mem_r16s(rec + 4);
        change = 2;
    }
    if (mem_r16(rec + 6) && far != mem_r16s(rec + 6)) {
        far = mem_r16s(rec + 6);
        change = 2;
    }
    if (change == 1) {
        view_projection(mem_r32(world_of() + 40), ((u32)(h)));
    } else if (change == 2) {
        mem_w32(FRAME_AT(f, 0x10), mem_r32(world_of() + 648));
        view_fog(mem_r32(world_of() + 40), near, far, h, mem_r32(FRAME_AT(f, 0x10)));
    }
    u32 mode = 0x2000;
    const u32 k = (mem_r32(rec) >> 8) & 3u;
    u32 subject = mem_r32(mem_r32(G_SLOTS));
    if (k) {
        subject = mem_r32(mem_r32(G_SLOTS) + ((mem_r32(rec) >> 8) & 0xFCu));
        if (k == 1) mode = 1;
        else if (k == 2) mode = 2;
    }
    view_set(view, mode, subject);
    return rec + 8;
}

u32 scene_rec_entity(u32 rec, bool trail)
{
    
    const u32 e = mem_r32(mem_r32(G_SLOTS) + ((mem_r32(rec) >> 6) & 0xFCu));
    mem_w32(e, mem_r32(e) | 0x14000u);
    mem_w16(e + 24, mem_r16(rec + 4));
    mem_w16(e + 26, mem_r16(rec + 6));
    mem_w16(e + 28, mem_r16(rec + 8));
    mem_w32(e + 8, mem_r32(rec + 12) << 12);
    mem_w32(e + 12, mem_r32(rec + 16) << 12);
    mem_w32(e + 16, mem_r32(rec + 20) << 12);
    if (trail) mem_w8(e + 5, ((mem_r32(rec) >> 14) & 1u) ? (mem_r8(e + 5) | 8u) : (mem_r8(e + 5) & 0xF7u));
    return rec + 24;
}

/* 8003916C */
u32 scene_rec_missile(u32 rec)
{
    
    GUEST_FRAME(f, 0x30);
    const u32 at = FRAME_AT(f, 0x10);
    mem_w32(at, mem_r32(rec + 12) << 12);
    mem_w32(at + 4, mem_r32(rec + 16) << 12);
    mem_w32(at + 8, mem_r32(rec + 20) << 12);
    mem_w16(at + 16, mem_r16(rec + 4));
    mem_w16(at + 18, mem_r16(rec + 6));
    mem_w16(at + 20, mem_r16(rec + 8));
    const u32 w = mem_r32(rec);
    if (((w >> 8) & 7u) == 0) {
        if ((w >> 21) & 1u) missile_replay_show((w & 0xFFFFu) >> 11, 6145, at);
        else missile_replay_hide((w & 0xFFFFu) >> 11);
    }
    return rec + 24;
}

/* 80039230 */
u32 scene_rec_effect(u32 rec)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 k = (mem_r32(rec) >> 8) & 0x1Fu;
    switch (k) {
    case 0: case 1: case 2: case 3: case 4: case 5: emit_transient_particle(rec, ((s32)(k))); break;
    case 8: case 9: emit_billboard(rec, k - 8); break;
    case 10: case 11: case 12: emit_seeded_cloud(rec, mem_r16s(rec + 8), k - 10); break;
    case 13: case 17: emit_hot_puff(rec); break;
    case 14: case 18: case 19: emit_fire_smoke(rec); break;
    case 15: emit_rising_smoke(rec); break;
    case 20: emit_trailing_smoke(rec); break;
    case 21: case 22: case 23: emit_travelling_debris(rec, k - 21); break;
    case 31: emit_debris_burst(rec, 4); break;
    default: break;
    }
    return rec + 24;
}

u32 scene_rec_skip(u32 rec, u32 fn)
{
    
    return rec + 4;
}

/* 80039388 */
u32 scene_rec_segment(u32 rec)
{
    
    GUEST_FRAME(f, 0x18);
    emit_short_segment(rec);
    return rec + 32;
}

/* 800393B8 */
u32 scene_records_run(u32 rec)
{
    
    GUEST_FRAME(f, 0x18);
    for (u32 type = mem_r32(rec) & 0x7Fu; type; type = mem_r32(rec) & 0x7Fu) {
        const u32 fn = mem_r32(K_HANDLERS + 4 * type);
        switch (fn) {
        case 0x800393B0u: rec = scene_rec_skip(rec, fn); break;
        case 0x80038E98u: rec = scene_rec_view(rec); break;
        case 0x80039028u: rec = scene_rec_entity(rec, true); break;
        case 0x800390E4u: rec = scene_rec_entity(rec, false); break;
        case 0x8003916Cu: rec = scene_rec_missile(rec); break;
        case 0x80039230u: rec = scene_rec_effect(rec); break;
        case 0x80039380u: rec = scene_rec_skip(rec, fn); break;
        case 0x80038F00u: rec = scene_rec_camera(rec); break;
        case 0x80039388u: rec = scene_rec_segment(rec); break;
        default:
            unported(fn, "a cut-scene record of no known type");
            return rec;
        }
    }
    return rec;
}

/* 80039420 */
u32 scene_stream_loaded(void)
{
    
    mem_w32(K_LOADED, 1);
    return 1;
}

/* 80039430 */
void scene_begin(void)
{
    
    GUEST_FRAME(f, 0x20);
    mem_w32(K_CURSOR, 0x80201000u);
    const u32 entry = mem_r32(mem_r32(world_of() + 620) + 4 * mem_r8(K_SCENE_ENTRY + scene_number()));
    mem_w32(K_LENGTH, mem_r32(entry) - 1);
    mem_w32(K_SKIP_ASKED, 0);
    mem_w16(K_FRAMES_LEFT, mem_r16(K_LENGTH));
    view_fixed();
    const u32 w = world_of();
    mem_w32(w, mem_r32(w) | 1u);
    const u32 sc = scene_of();
    mem_w32(sc, mem_r32(sc) | 0x10000000u);
    cd_reset(0, 0);
    const u32 ring = mem_alloc(18624);
    mem_w32(K_LOADED, 0);
    const u32 stream = ((u32)(mem_r16s(K_SCENE_STREAM + 2 * scene_number())));
    mem_w32(FRAME_AT(f, 0x10), 0x80039420u);
    kcd_request_video(stream, ring, 18624, 0x3000, 0x80039420u);
    sound_scene_reset();
    effects_reset();
    trails_reset();
    weapons_reset();
    radio_face(1, 0, 0);
    mem_w32(K_PLAYING, 0);
    if (mem_r16s(scene_of() + 940)) {
        switch (scene_number()) {
        case 5: case 15: case 19: case 21: case 37: case 39: case 40: case 46: case 54: case 60: case 72: case 75:
        case 76: case 84: case 88: case 89: case 90: case 92: case 93:
            request_exit(64, mem_r32(world_of() + 8));
            mem_w32(K_STATE, 5);
            return;
        default: break;
        }
    }
    request_exit(32, mem_r32(world_of() + 8));
    mem_w32(K_STATE, 0);
}

/* 800395D4 */
void scene_end(void)
{
    
    GUEST_FRAME(f, 0x18);
    cd_reset(0, 0);
    mem_w32(K_CURSOR, mem_r32(mem_r32(world_of() + 620) + 4 * mem_r8(K_SCENE_ENTRY + scene_number())) + 4);
    scene_weapons_clear();
    scene_entities_hide();
    scene_records_run(mem_r32(K_CURSOR));
    radio_face(255, 0, 0);
    sound_scene_stop();
    const u32 sc = scene_of();
    mem_w32(sc, mem_r32(sc) & ~0x10000000u);
    const s32 n = mem_r32s(sc + 4152);
    scene_restore(n == 2 || n == 4 || n == 20 || n == 30 || n == 68 || n == 85 ? 1u : 0u);
}

/* 800399D4 */
void scene_fades(void)
{
    
    GUEST_FRAME(f, 0x20);
    const s32 frame = mem_r32s(K_LENGTH) - ((s32)(mem_r16(K_FRAMES_LEFT))) + 2;
    if (mem_r32(scene_of() + 300) & 0x40u) {
        mem_w32(K_SKIP_ASKED, 1);
        if (mem_r32(K_STATE) == 1) {
            mem_w32(K_STATE, 3);
        } else if (mem_r32(K_STATE) == 2) {
            mem_w32(K_STATE, 4);
            mem_w32(K_MASK, 5760);
            mem_w32(K_MASK + 4, 6144);
        }
    }
    if (mem_r32(K_STATE) - 1u >= 3u) {
        if (mem_r32(K_STATE) == 4) {
            mem_w32(K_MASK, mem_r32(K_MASK) - 128);
            if (mem_r32s(K_MASK) <= 0) {
                mem_w32(K_MASK, 0);
                mem_w32(K_STATE, 5);
                request_exit(64, mem_r32(world_of() + 8));
            }
            if (!mem_r32(K_SKIP_ASKED) && mem_r16(K_FRAMES_LEFT) < 0x19u) mem_w32(K_MASK + 4, mem_r32(K_MASK + 4) - 256);
            if (mem_r32s(K_MASK + 4) <= 0) mem_w32(K_MASK + 4, 0);
        } else if (mem_r32(K_STATE) == 0 || mem_r32(K_STATE) == 5) {
            mem_w32(K_MASK, 0);
            mem_w32(K_MASK + 4, 0);
            mem_w32(K_MASK + 8, 0);
        }
    } else {
        const s32 shown = mem_r32s(K_LENGTH) - ((s32)(mem_r16(K_FRAMES_LEFT))) + 1;
        if (mem_r32s(K_LENGTH) > 0) {
            mem_w32(K_MASK, ((u32)(shown)) << 7);
            mem_w32(K_MASK + 4, ((u32)(shown)) << 8);
        } else {
            mem_w32(K_MASK, 0);
            mem_w32(K_MASK + 4, 0);
        }
        if (mem_r32s(K_MASK) < 0) mem_w32(K_MASK, 0);
        if (mem_r32s(K_MASK + 4) < 0) mem_w32(K_MASK + 4, 0);
        if (mem_r32s(K_MASK) >= 6144) {
            if (mem_r32(K_STATE) == 1) {
                mem_w32(K_STATE, 2);
            } else if (mem_r32(K_STATE) == 3) {
                mem_w32(K_STATE, 4);
                mem_w32(K_MASK, 5760);
                mem_w32(K_MASK + 4, 6144);
            }
        }
        if (mem_r16(K_FRAMES_LEFT) < 0x31u) {
            mem_w32(K_STATE, 4);
            mem_w32(K_MASK, 5760);
            mem_w32(K_MASK + 4, 6144);
        }
    }
    u32 kind = 0;
    const u32 st = mem_r32(K_STATE);
    if (st - 4u < 2u) {
        switch (scene_number()) {
        case 9: case 12: case 26: case 28: case 48: case 58: case 61: case 62: case 64: case 66: case 67: case 91:
            kind = 1;
            break;
        default: break;
        }
    } else if (st == 1 || st == 3 || st == 0) {
        kind = scene_number() == 42 ? 1u : 0u;
    }
    const u32 w = world_of();
    const u32 p0 = effect_masked_flash(mem_r32(scene_of() + 12), mem_r32(w + 20), kind, mem_r32s(K_MASK));
    const u32 w1 = world_of();
    const u32 ot = mem_r32(w1 + 16);
    const s32 level = mem_r32s(K_MASK + 4) - 2048;
    mem_w32(w1 + 20, p0);
    const u32 p1 = effect_letterbox(ot, p0, level);
    mem_w32(world_of() + 20, p1);
    u32 fades = 0;
    s32 fade = 0;
    const s32 length = mem_r32s(K_LENGTH);
    const s32 count = mem_r32s(K_MASK + 8);
    void tail(s32 from, u32 which, u32 shift) {
        if (frame < from + 1 || length < frame) return;
        fades = which;
        fade = wrap_div(((s32)(((u32)(count)) << shift)), length - from).lo;
    }
    __auto_type head90 = [&] {
        if (((u32)(frame - 1)) >= 0x5Au) return;
        fades = 1;
        fade = 4096 - ((s32)(((u32)(count)) << 12)) / 90;
    };
    switch (scene_number()) {
    case 39: tail(150, 1, 12); break;
    case 52: tail(150, 1, 12); break;
    case 58: tail(510, 2, 12); break;
    case 89: tail(570, 1, 12); break;
    case 91: tail(330, 2, 11); break;
    case 40: case 90: head90(); break;
    case 53: head90(); break;
    case 42:
        if (((u32)(frame - 1)) < 0x70u) {
            fades = 2;
            const u32 fx = mem_r32(K_FX);
            mem_w32(fx + 1480, mem_r32(fx + 1480) | 1u);
            fade = 2560 - ((s32)(((u32)(count)) * 2560u)) / 114;
        }
        if (((u32)(frame - 113)) < 0x10u) {
            fades |= 1u;
            fade = 1024;
            const u32 fx = mem_r32(K_FX);
            mem_w32(fx + 1480, mem_r32(fx + 1480) | 1u);
        }
        break;
    default: break;
    }
    if (fades & 1u) {
        const u32 w2 = world_of();
        const u32 p = noise_overlay(mem_r32(w2 + 16) + 8, mem_r32(w2 + 20), fade);
        mem_w32(world_of() + 20, p);
        const u32 fx = mem_r32(K_FX);
        const u32 flags = mem_r32(fx + 1480);
        mem_w32(K_MASK + 8, mem_r32(K_MASK + 8) + 1);
        mem_w32(fx + 1480, flags | 1u);
    }
    if (fades & 2u) {
        const u32 w2 = world_of();
        const u32 p = fade_overlay(mem_r32(w2 + 16), mem_r32(w2 + 20), fade);
        const u32 n = mem_r32(K_MASK + 8) + 1;
        mem_w32(world_of() + 20, p);
        mem_w32(K_MASK + 8, n);
    }
}

/* 800396E8 */
void scene_tick(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 sub = mem_r32(world_of() + 4);
    if (sub == 16) {
        scene_begin();
        scene_fades();
        mem_w16(K_CHUNK_FRAME, 0);
        mem_w32(K_STARVED, 0);
        return;
    }
    if (sub == 64) {
        scene_fades();
        scene_end();
        mem_w32(K_STATE, 0);
        return;
    }
    if (mem_r16(K_FRAMES_LEFT) < 0x17u) radio_face(255, 0, 0);
    scene_fades();
    const s32 waiting = ((s32)(stream_ring_mark()));
    __auto_type give_up = [&] {
        mem_w32(K_STATE, 5);
        request_exit(64, mem_r32(world_of() + 8));
    };
    if (!mem_r32(K_PLAYING)) {
        if (waiting < 4 && mem_r32(K_LOADED) != 1) {
            const s32 n = mem_r32s(K_STARVED) + 1;
            mem_w32(K_STARVED, ((u32)(n)));
            if (n >= 150) give_up();
            return;
        }
        const u32 st = mem_r32(K_STATE);
        mem_w32(K_PLAYING, 1);
        mem_w16(K_CHUNK_FRAME, 0);
        mem_w32(K_STARVED, 0);
        if (!st) mem_w32(K_STATE, 1);
        return;
    }
    if (waiting < 2 && mem_r32(K_LOADED) != 1) {
        mem_w32(K_PLAYING, 0);
        return;
    }
    if (!mem_r16s(K_CHUNK_FRAME)) {
        if (kcd_ring_get(K_CHUNK, K_SECTOR)) {
            const u32 loaded = mem_r32(K_LOADED);
            mem_w32(K_PLAYING, 0);
            if (loaded) give_up();
            return;
        }
        mem_w16(K_CHUNK_FRAMES, mem_r8(mem_r32(K_SECTOR) + 8));
    }
    mem_w32(K_CURSOR, mem_r32(K_CHUNK) + K_FRAME_BYTES * ((u32)(mem_r16s(K_CHUNK_FRAME))));
    const u32 number = scene_number();
    mem_w16(K_FRAMES_LEFT, mem_r16(mem_r32(K_SECTOR) + 6) - mem_r16(K_CHUNK_FRAME));
    if (number == 38)
        cinematic_fire_update(((s32)(mem_r32(K_LENGTH) - mem_r16(K_FRAMES_LEFT) + 2)));
    else if (number == 72)
        scenery_fire_trigger(((s32)(mem_r32(K_LENGTH) - mem_r16(K_FRAMES_LEFT) + 2)));
    scene_weapons_clear();
    scene_entities_hide();
    const u32 head = mem_r32(mem_r32(K_CURSOR));
    transient_particles_clear();
    scene_records_run(mem_r32(K_CURSOR) + 4);
    sim_step8();
    const u32 number2 = scene_number();
    if (number2 != 75 && number2 != 37) sound_scene(mem_r32(K_CURSOR) + ((head >> 2) << 2));
    const s16 next = ((s16)(mem_r16(K_CHUNK_FRAME) + 1u));
    mem_w16(K_CHUNK_FRAME, ((u32)(next)));
    if (next >= mem_r16s(K_CHUNK_FRAMES)) {
        kcd_ring_free(mem_r32(K_SECTOR));
        mem_w16(K_CHUNK_FRAME, 0);
    }
}
