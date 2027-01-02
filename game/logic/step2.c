/*
 * step2.c - translated from upstream AC3-decomp engine/sim/game/step2.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "logic/aces.h"
#include "logic/versus.h"
#include "logic/seat.h"

#define K_VOICES (0x800C5830u)

#define K_SOUND_DEFS (0x800C5A10u)

#define K_CUE_SLOTS (0x800C6550u)

#define K_DEATH_TIMER (0x800C70D0u)

#define K_PAIRS (0x800C6D80u)

#define K_GROUND_STATE (0x800C7050u)

#define K_MSG_STATE (0x800BCFECu)

#define K_MESSAGES (0x800B1A10u)

#define K_MSG_STREAMS (0x800B19B0u)

#define K_GLYPHS (0x800B1914u)

#define K_CD_RING (0x800BCBBCu)

#define K_RADIO (0x800C7190u)

/* 8002DD38 */
u32 voice_find_free(void)
{
    
    for (u32 v = 12; v < 24; ++v) {
        const u32 e = K_VOICES + 20 * v;
        if (!mem_r8(e + 3)) {
            mem_w8(e + 3, 2);
            return v;
        }
    }
    return 255;
}

/* 8002DCF8 */
u32 voice_find_playing(u32 id)
{
    
    for (u32 v = 12; v < 24; ++v)
        if (mem_r8(K_VOICES + 20 * v) == id) return v;
    return 255;
}

/* 8002E514 */
u32 voice_start(u32 id, u32 v)
{
    
    if (v >= 24 || id >= (K_CUE_SLOTS - K_SOUND_DEFS) / 20) return 255;
    const u32 e = K_VOICES + 20 * v, d = K_SOUND_DEFS + 20 * id;
    mem_w8(e + 1, 1);
    mem_w8(e + 3, 1);
    mem_w8(e + 2, 16);
    mem_w8(e, id);
    const u32 vl = mem_r16(d + 4);
    mem_w16(e + 4, vl);
    mem_w16(e + 8, vl);
    const u32 vr = mem_r16(d + 6);
    mem_w16(e + 6, vr);
    mem_w16(e + 10, vr);
    const u32 pitch = mem_r16(d + 8);
    mem_w8(e + 16, 0x80);
    mem_w8(e + 17, 0x80);
    mem_w16(e + 18, 0);
    mem_w16(e + 12, pitch);
    mem_w16(e + 14, pitch);
    return v;
}

/* 8002DBE0 */
u32 voice_for_repeat(u32 id)
{
    if (g_smooth_now) return 255;       /* (a draw pass's sound: with the tick's own picture, not the one between) */
    if (id >= (K_CUE_SLOTS - K_SOUND_DEFS) / 20) return 255;
    u32 v = mem_r8(K_SOUND_DEFS + 20 * id);
    if (v == 255) {
        v = voice_find_playing(id);
        if (v == 255) {
            v = voice_find_free();
            if (v == 255) return 255;
        }
    }
    return voice_start(id, v);
}

/* 8002DB4C */
u32 sound_play(u32 id)
{
    if (g_smooth_now) return 255;
    if (id - 46u < 4u) voice_for_repeat(id);
    if (id >= (K_CUE_SLOTS - K_SOUND_DEFS) / 20) return 255;
    u32 v = mem_r8(K_SOUND_DEFS + 20 * id);
    if (v == 255) {
        v = voice_find_free();
        if (v == 255) return 255;
    }
    return voice_start(id, v);
}

/* 8002E6DC */
void sound_listener(u32 buf, u32 ear, u32 src)
{
    
    GUEST_FRAME(f, 96);
    const s32 d = vec_distance(ear, src);
    const s32 prev = mem_r32s(buf);
    mem_w32(buf + 4, (prev && prev != 0x100000) ? ((u32)(prev - d)) : 0u);
    s32 dd = mem_r32s(buf + 4);
    if (dd < 0) dd = -dd;
    if (dd >= 301) mem_w32(buf + 4, 0);
    mem_w32(buf, ((u32)(d)));
    const u32 mat = FRAME_AT(f, 0x10), v = FRAME_AT(f, 0x30), out = FRAME_AT(f, 0x40);
    rot_matrix_yxz_t(ear + 16, mat);
    mem_w32(v, ((u32)((mem_r32s(src) - mem_r32s(ear)) >> 12)));
    mem_w32(v + 4, ((u32)((mem_r32s(src + 4) - mem_r32s(ear + 4)) >> 12)));
    mem_w32(v + 8, ((u32)((mem_r32s(src + 8) - mem_r32s(ear + 8)) >> 12)));
    apply_matrix_lv(mat, v, out);
    mem_w16(buf + 8, ((u32)(ratan2(mem_r32s(out + 8), mem_r32s(out)))) & 0x3FFFu);
    const s16 pan = ((s16)(mem_r16(buf + 10) + (mem_r32s(out + 8) < 0 ? 0xFF00u : 0x100u)));
    mem_w16(buf + 10, ((u32)(pan)));
    if (pan >= 1025) mem_w16(buf + 10, 1024);
    else if (pan < -1024) mem_w16(buf + 10, ((u32)(-1024)));
}

/* 8002E84C */
u32 sound_attenuate(u32 v, u32 buf, u32 shift)
{
    
    if (v >= 24) return 255;
    const u32 e = K_VOICES + 20 * v;
    mem_w8(e + 1, mem_r8(e + 1) | 0x10u);
    s32 k = 0x3FFF - ((s32)(wrap_shl(mem_r32(buf), shift)));
    bool in = k < 16385;
    if (k < 0) {
        k = 0;
        in = true;
    }
    const s32 sq = in ? k * k : 0x10000000;
    const s32 vol = (mem_r16s(e + 4) * (sq >> 14)) >> 14;
    mem_w16(e + 6, ((u32)(vol)));
    mem_w16(e + 4, ((u32)(vol)));
    return v;
}

/* 8002E8DC */
u32 sound_pan(u32 v, u32 buf)
{
    
    if (v >= 24) return 255;
    const u32 e = K_VOICES + 20 * v;
    mem_w8(e + 1, mem_r8(e + 1) | 0x10u);
    const s32 vol = mem_r16s(e + 4);
    const u32 a = (((u32)(mem_r16(buf + 8))) >> 1) & 0x3FFFu;
    const s32 c = vol * mem_r16s(G_SIN_COS + 2 * (a + 0x1000));
    mem_w16(e + 4, ((u32)((vol * mem_r16s(G_SIN_COS + 2 * a)) >> 14)));
    mem_w16(e + 6, ((u32)(c >> 14)));
    if (mem_r16s(e + 4) < 0) mem_w16(e + 4, 0u - mem_r16(e + 4));
    if (mem_r16s(e + 6) < 0) mem_w16(e + 6, 0u - mem_r16(e + 6));
    const s32 k = 0x4000 - ((s32)(mem_r32(buf) << 6));
    const s32 floor = (k < 0 ? 0 : vol * k) >> 14;
    if (mem_r16s(e + 4) < floor) mem_w16(e + 4, ((u32)(floor)));
    if (mem_r16s(e + 6) < floor) mem_w16(e + 6, ((u32)(floor)));
    if (mem_r16s(e + 4) >= 0x4000) mem_w16(e + 4, 0x3FFF);
    if (mem_r16s(e + 6) >= 0x4000) mem_w16(e + 6, 0x3FFF);
    return v;
}

/* 8002EA24 */
u32 sound_side(u32 v, s32 pan)
{
    
    if (v >= 24) return 255;
    const u32 e = K_VOICES + 20 * v;
    mem_w8(e + 1, mem_r8(e + 1) | 0x10u);
    if (pan < 0) mem_w16(e + 4, 0u - mem_r16(e + 4));
    return v;
}

/* 8002F0D4 */
u32 sound_detune(u32 v, s32 delta)
{
    
    if (v >= 24) return 255;
    const u32 e = K_VOICES + 20 * v;
    const s32 p = mem_r16s(e + 12);
    mem_w8(e + 1, mem_r8(e + 1) | 0x10u);
    mem_w16(e + 12, ((u32)(pitch_add(p, ((s16)(delta))))));
    return v;
}

/* 8002F3C0 */
u32 sound_at(u32 id, u32 pos, u32 shift)
{
    
    GUEST_FRAME(f, 48);
    const u32 v = sound_play(id);
    if (v == 255) return 255;
    const u32 buf = FRAME_AT(f, 0x10);
    sound_listener(buf, mem_r32(mem_r32(G_WORLD) + 40) + 4, pos);
    sound_attenuate(v, buf, shift);
    sound_pan(v, buf);
    sound_side(v, mem_r16s(buf + 10));
    const s32 r = lib_rand();
    return sound_detune(v, ((s16)((r & 0x3FF) - 512)));
}

/* 8002F460 */
u32 sound_at_repeat(u32 id, u32 pos, u32 shift)
{
    
    GUEST_FRAME(f, 48);
    const u32 v = voice_for_repeat(id);
    if (v == 255) return 255;
    const u32 buf = FRAME_AT(f, 0x10);
    sound_listener(buf, mem_r32(mem_r32(G_WORLD) + 40) + 4, pos);
    sound_attenuate(v, buf, shift);
    sound_pan(v, buf);
    sound_side(v, mem_r16s(buf + 10));
    const s32 r = lib_rand();
    return sound_detune(v, ((s16)((r & 0x3FF) - 512)));
}

/* 8002F19C */
s32 cue_add(u32 id, s32 time)
{
    
    for (u32 i = 0; i < 8; ++i) {
        const u32 e = K_CUE_SLOTS + 4 * i;
        if (mem_r16s(e + 2) == -1) {
            mem_w8(e, id);
            mem_w16(e + 2, ((u32)(time)));
            return ((s32)(i));
        }
    }
    return -1;
}

/* 8002C8D8 */
void cd_request_stream(u32 params, u32 a1, u32 a2)
{
    
    const u32 ring = mem_r32(K_CD_RING);
    const u32 n = mem_r32(ring + 4);
    mem_w32(ring + 4, n + 1);
    const u32 e = ring + 8 + 20 * (n & 0xFu);
    mem_w8(e, 3);
    mem_w16(e + 2, 0);
    mem_w32(e + 4, params);
    mem_w32(e + 8, a1);
    mem_w32(e + 16, a2);
    mem_w8(e + 1, 0);
}

/* 8002C71C */
void cd_cancel_streams(void)
{
    
    const u32 ring = mem_r32(K_CD_RING);
    mem_w8(ring + 0x14C, 5);
    mem_w32(ring + 0x148, 1);
    mem_w8(ring + 0x14D, 0);
    mem_w32(ring + 0x15C, 0);
    s32 i = mem_r32s(ring);
    while (mem_r32s(mem_r32(K_CD_RING) + 4) >= i) {
        const u32 e = mem_r32(K_CD_RING) + 8 + 20 * (((u32)(i)) & 0xFu);
        if (mem_r8(e) - 3u < 2u) mem_w8(e, 0);
        ++i;
    }
}

/* 8004D124 */
s32 glyph_index(u32 c)
{
    
    c &= 0xFF;
    if (((c - 65) & 0xFF) < 26) return ((s32)(c)) - 65;
    if (((c - 48) & 0xFF) < 10) return ((s32)(c)) - 19;
    if (c == '.') return 26;
    if (c == '!') return 27;
    if (c == '?') return 28;
    return c == 32 ? 80 : -1;
}

/* 8004D038 */
void message_layout(u32 line)
{
    
    s32 x = mem_r16(line);
    const u32 y = mem_r16(line + 2);
    for (u32 i = 0;; ++i) {
        const u32 c = mem_r8(mem_r32(line + 4) + i);
        if (!c) return;
        const s32 gl = glyph_index(c);
        if (gl == 80) {
            x += 10;
            continue;
        }
        if (gl == -1) return;
        const u32 st = mem_r32(K_MSG_STATE);
        const u32 n = mem_r32(st + 272);
        if (n >= 32) return;     /* +0x108 and +0x10c are state, not glyphs */
        mem_w32(st + 272, n + 1);
        const u32 e = st + 8 * n + 8;
        mem_w8(e, 0);
        mem_w8(e + 1, ((u32)(gl)));
        mem_w16(e + 2, 0);
        mem_w16(e + 4, ((u32)(x)));
        mem_w16(e + 6, y);
        x = ((s32)((mem_r32(K_GLYPHS + 4 * ((u32)(gl))) >> 16) & 0xFFu)) + x - 1;
    }
}

/* 8004CEB0 */
void message_show(u32 id)
{
    
    if (id == 255) return;
    const u32 st = mem_r32(K_MSG_STATE);
    if (mem_r32(st + 284) == id) return;
    const u32 msg = K_MESSAGES + 28 * id;
    mem_w32(st + 284, id);
    mem_w32(st + 276, mem_r8(msg + 1));
    const s32 dur = mem_r16s(msg + 2);
    mem_w32(st + 272, 0);
    mem_w32(st + 280, ((u32)(dur)));
    if (mem_r8(msg) & 1u) {
        cue_add(mem_r8(msg + 24), 30);
    } else if (mem_r8(msg) & 2u) {
        cd_cancel_streams();
        cd_request_stream(K_MSG_STREAMS + 12 * mem_r32(msg + 24), 0, 0);
    }
    for (s32 k = 0; k < 2 && k < mem_r32s(msg + 4); ++k) message_layout(msg + 8 + 8 * ((u32)(k)));
    for (s32 i = mem_r32s(mem_r32(K_MSG_STATE) + 272); i < 32; ++i) mem_w8(mem_r32(K_MSG_STATE) + 8 * ((u32)(i)) + 8, 0);
    for (s32 i = 0; i < mem_r32s(mem_r32(K_MSG_STATE) + 272); ++i) mem_w8(mem_r32(K_MSG_STATE) + 8 * ((u32)(i)) + 8, 2);
}

/* 8004925C */
u32 radio_allowed(u32 what, s32 mission, u32 kind)
{
    
    static const struct { s32 mission; u32 index; } ids[] = {{31, 0}, {32, 1}, {33, 2}, {38, 3}, {39, 4},
                                                                 {47, 5}, {48, 6}, {53, 7}, {58, 8}};
    if (mission < 31) return 0;
    u32 idx = 99;
    for (size_t _i1 = 0; _i1 < AC3_COUNT(ids); ++_i1) { __auto_type e = (ids)[_i1]; if (e.mission == mission) idx = e.index; }
    if (idx == 99) return 0;
    const u32 w = mem_r32(0x800B17C4u + 4 * idx);
    if (what == 1) {
        switch (kind) {
        case 6: return w & 0x10000000u;
        case 7: return w & 0x100000u;
        case 8: return w & 0x1000u;
        case 9: return w & 0x10u;
        default: return 0;
        }
    }
    if (what == 4) {
        switch (kind) {
        case 6: return w & 0x1000000u;
        case 7: return w & 0x10000u;
        case 8: return w & 0x100u;
        case 9: return w & 1u;
        default: return 0;
        }
    }
    return 0;
}

/* 80048C0C */
s32 radio_call(u32 kind, u32 arg, u32 who, u32 call)
{
    if (g_smooth_now) return 0;
    const s32 mission = mem_r16s(mem_r32(G_SCENE) + 908);
    if (!(mem_r32(mem_r32(G_WORLD) + 4) & 4u) || mem_r16s(0x800C7194u) != 1) return 0;
    const u32 tick = mem_r32(mem_r32(G_WORLD) + 12);
    if ((u32)mission >= 60) return 0;
    const u32 row = 0x800B1520u + 11 * ((u32)(mission));
    u32 done = mem_r32(K_RADIO);
    who &= 0xFF;
    void raise(u32 bit, u32 c) {
        mem_w32(K_RADIO, done | bit);
        call = c;
    }
    switch (kind) {
    case 0:
        if (tick & 7u) return 0;
        if (!(done & 0x10u)) {
            who = mem_r8(row);
            if (!who) return 0;
            raise(0x10u, 104);
        } else if (!(done & 0x20u)) {
            who = mem_r8(row + 1);
            if (!who) return 0;
            raise(0x20u, 105);
        } else {
            return 0;
        }
        break;
    case 1:
        if (tick & 3u) return 0;
        if (!(done & 0x40u)) {
            who = mem_r8(row + 2);
            if (!who) return 0;
            raise(0x40u, 106);
        } else if (!(done & 0x80u)) {
            who = mem_r8(row + 3);
            if (!who) return 0;
            raise(0x80u, 107);
        } else {
            return 0;
        }
        break;
    case 2:
        if ((tick & 3u) || (done & 0x100u)) return 0;
        who = mem_r8(row + 4);
        if (!who) return 0;
        raise(0x100u, 108);
        break;
    case 3: {
        if (tick & 3u) return 0;
        if (who >= 7) return 0;
        const u32 k = mem_r8(0x800B1518u + who);
        if (who != mem_r8(row + k)) return 0;
        if (k == 0xFF) return 0;
        const u32 bit = wrap_shl(1u, k);
        if (done & bit) return 0;
        raise(bit, mem_r8(0x800B17C0u + k));
        break;
    }
    case 4:
        if ((tick & 7u) || (done & 0x200u) || who != mem_r8(row + 9)) return 0;
        raise(0x200u, 117);
        break;
    case 5:
        if ((tick & 7u) || (done & 0x400u) || who != mem_r8(row + 10)) return 0;
        raise(0x400u, 118);
        break;
    case 6: case 7: case 8: case 9: {
        static const u32 cadence[4] = {7, 3, 15, 7};
        static const u32 bit1[4] = {0x800, 0x2000, 0x8000, 0x20000};
        static const u32 bit4[4] = {0x1000, 0x4000, 0x10000, 0x40000};
        static const u32 call1[4] = {120, 122, 124, 126};
        static const u32 call4[4] = {121, 123, 125, 127};
        const u32 k = kind - 6;
        if (tick & cadence[k]) return 0;
        if (!radio_allowed(who, mission, kind)) return 0;
        if (who == 1 && !(done & bit1[k])) {
            raise(bit1[k], call1[k]);
            break;
        }
        if (who != 4 || (done & bit4[k])) return 0;
        raise(bit4[k], call4[k]);
        break;
    }
    default:
        break;
    }
    mem_w8(K_RADIO + 9, call);
    mem_w16(K_RADIO + 6, arg);
    mem_w8(K_RADIO + 10, who);
    return 1;
}

/* 80038320 */
void entity_destroy(u32 i)
{
    
    const u32 e = slot(i);
    mem_w32(e, mem_r32(e) & 0xFFFF79FFu);
    const u32 sf = G_SLOT_FLAGS + 4 * i;
    mem_w32(sf, mem_r32(sf) & 0xFF000000u);
    mem_w32(e, mem_r32(e) & ~0x10000u);
    mem_w32(sf, mem_r32(sf) | 4u);
    mem_w8(K_DEATH_TIMER + i, 150);
}

/* 800458D0 */
void death_timers(void)
{
    
    for (u32 i = 2; i < 64; ++i) {
        const u32 sf = G_SLOT_FLAGS + 4 * i;
        if (!(mem_r8(sf) & 4u)) continue;
        const u32 t = mem_r8(K_DEATH_TIMER + i);
        if (t != 0) mem_w8(K_DEATH_TIMER + i, t - 1);
        if (t == 0 || t - 1 == 0) {
            mem_w32(sf, mem_r32(sf) & ~4u);
            const u32 e = slot(i);
            mem_w32(e, mem_r32(e) & ~0x4000u);
        }
    }
}

/* 80045A40 */
void damage_apply(void)
{
    
    GUEST_FRAME(frame, 48);
    const u32 scene = mem_r32(G_SCENE);
    for (u32 i = 2; i < 64; ++i) {
        const u32 e = slot(i);
        const u32 sf = G_SLOT_FLAGS + 4 * i;
        if (!(mem_r16(e) & 0x200u) || !(mem_r32(sf) & 1u) || mem_r16s(e + 78) >= 10000 || seat_has(i)) continue;
        u32 hits = mem_r32(e + 84);
        const s32 had = mem_r16s(e + 78);
        const u32 was = hits;
        const u32 from = mem_r32(e + 80) & 0x3Fu, by = seat_has(from) ? 0 : from;       /* (the second player's weapons do what the first's do) */
        const s32 mission = mem_r16s(scene + 908);
    void explode_sound(void) { sound_at(mission == 42 ? 88u : i < 32 ? 27u : 29u, e + 8, 0); }
    u32 attacker_weapon(u32 field) {
            return by >= 32 ? mem_r32(mem_r32(0x800BCEFCu) + 40 * by - 1264) : mem_r32(mem_r32(G_SLOT_RECORDS) + 64 * by + field);
        }
        if (hits & 0x3Fu) {
            if ((mem_r32(mem_r32(G_WORLD) + 4) & 4u) && mission != 13 && (mission != 22 || mem_r16(e + 72) != 70)) {
                if (by) {
                    const u32 w = attacker_weapon(32);
                    if (w) mem_w16(e + 78, mem_r16(e + 78) - mem_r16(w + 2));
                } else {
                    u32 dmg = 0;
                    if (hits & 1u) dmg = 10;
                    else if (hits & 2u) dmg = 16;
                    else if (hits & 4u) dmg = 50;
                    else if (hits & 8u) dmg = 18;
                    else if (hits & 0x10u) dmg = 32;
                    else if (hits & 0x20u) dmg = 130;
                    if (!mem_r32(scene + 916)) dmg = ((u32)(((s16)(dmg * 2))));
                    mem_w16(e + 78, mem_r16(e + 78) - dmg);
                }
            }
            if (mem_r16s(e + 78) <= 0) explode_sound();
            hits = mem_r32(e + 84);
        }
        if (hits & 0x7FC0u) {
            if ((mem_r32(mem_r32(G_WORLD) + 4) & 4u) &&
                (mem_r16(scene + 908) != 22 || mem_r16(e + 72) != 70 || (hits & 0x4000u))) {
                /* (Re-Sublimation: a wingman's bombs and O.S.L. do what the player's do; the game has one figure for all an aircraft fires) */
                if (!by || ((mem_r32(e + 84) & 0xA00u) && by < 32 && wing_ordered(by))) {
                    const u32 h = mem_r32(e + 84);
                    s32 dmg = 0;
                    if (h & 0x40u) dmg = 70;
                    else if (h & 0x80u) dmg = 90;
                    else if (h & 0x100u) dmg = 40;
                    else if (h & 0x200u) dmg = 210;
                    else if ((h & 0x400u) || (h & 0x800u)) dmg = mem_r16s(e + 78);
                    else if ((h & 0x1000u) || (h & 0x2000u)) dmg = 70;
                    else if (h & 0x4000u) dmg = mem_r16s(e + 78);
                    if (!mem_r32(scene + 916)) dmg = ((s16)(dmg * 2));
                    mem_w16(e + 78, mem_r16(e + 78) - ((u32)(dmg)));
                } else {
                    const u32 w = attacker_weapon(28);
                    if (w) mem_w16(e + 78, mem_r16(e + 78) - mem_r16(w + 2));
                }
            }
            if (!(mem_r32(e + 84) & 0x4000u)) explode_sound();
        }
        if (had > 0 && mem_r16s(e + 78) <= 0) { versus_down(i, from); aces_down(i, by, was); }
        const u32 rec = mem_r32(G_SLOT_RECORDS);
        if ((mem_r32(e + 84) & 0x8000u) && (mem_r32(sf) & 0x800000u))
            radio_call(5, 0, mem_r8(mem_r32(rec + 64 * i + 16) + 3), 0);
        if ((mem_r32(sf) & 0x800000u) && mem_r16s(e + 78) > 0 && (mem_r32(e + 84) & 0x7FC0u) && (mem_r32(e) & 0x80u))
            radio_call(9, 0, mem_r8(mem_r32(mem_r32(G_SLOT_RECORDS) + 64 * by + 16) + 3), 0);
        if (mem_r32(e + 84) & 0x7FFFu) {
            if (by < 32 && (mem_r32(G_SLOT_FLAGS + 4 * by) & 0x800000u) && mem_r16s(e + 78) <= 0)
                radio_call(4, 0, mem_r8(mem_r32(mem_r32(G_SLOT_RECORDS) + 64 * by + 16) + 3), 0);
            const s32 ms = mem_r16s(mem_r32(G_SCENE) + 908);
            if ((ms == 9 || ms == 41 || ms == 43) && (mem_r32(e) & 0x40u)) {
                const s32 hp = mem_r16s(e + 78);
                if (hp < 21) message_show(8);
                else if (hp < 60) message_show(36);
            }
        }
        mem_w32(e + 84, mem_r32(e + 84) & 0xFFFF8000u);
    }
}

/* 8004C338 */
void link_release(u32 i)
{
    
    const u32 lf = mem_r32(G_LINK_FLAGS) + 4 * i;
    const u32 v = mem_r32(lf);
    if (!(v & 1u)) return;
    mem_w32(lf, v & ~1u);
    const u32 link = mem_r32(G_LINKS) + 20 * i;
    const u32 a = G_SLOT_FLAGS + 4 * mem_r8(link + 2);
    mem_w32(a, mem_r32(a) & ~0x200000u);
    const u32 b = G_SLOT_FLAGS + 4 * mem_r8(link + 3);
    mem_w32(b, mem_r32(b) & 0xFFBFFFFFu);
}

/* 8004EBA4 */
void blip_setup(u32 i, u32 p)
{
    
    const u32 b = mem_r32(0x800C67A0u + 4 * i);
    if (!b) return;
    const u32 e = slot(i);
    if (mem_r8(p + 7)) {
        bool write = true;
        u32 v = 3;
        if (mem_r8(p + 6) & 2u) {
            if (mem_r8(p + 4)) {
                v = 2;
                if (mem_r8(p + 4) != 1) write = false;
            } else {
                v = 1;
            }
        }
        if (write) mem_w8(b + 2, v);
    } else {
        mem_w8(b + 2, 0);
    }
    if (mem_r8(p + 5) == 1) mem_w8(b + 2, mem_r8(b + 2) | 0x80u);
    mem_w8(b + 4, mem_r8(p + 3));
    mem_w8(b + 3, mem_r8(e + 72));
    if (mem_r32(G_SLOT_FLAGS + 4 * i) & 0x100u) mem_w8(b + 5, 1);
    else if (mem_r32(e) & 0x40u) mem_w8(b + 5, 3);
    else if (mem_r32(e) & 0x100u) mem_w8(b + 5, 2);
    else mem_w8(b + 5, 0);
}

/* 8004ECC4 */
void map_mark_setup(u32 i, u32 p)
{
    
    const u32 r = 0x800C6A60u + 12 * i;
    if (mem_r8(p + 5) == 1) mem_w8(r, mem_r8(r) | 0x10u);
    const u32 k = mem_r8(p + 4);
    if (k == 0) mem_w8(r + 1, 0);
    else if (k == 1) mem_w8(r + 1, 1);
    if (mem_r32(G_SLOT_FLAGS + 4 * i) & 0x100u) {
        mem_w8(r + 2, 1);
    } else {
        const u32 f = mem_r32(slot(i));
        mem_w8(r + 2, (f & 0x40u) ? 2u : (f & 0x100u) ? 3u : 0u);
    }
}

/* 8004E94C */
void ground_activate(u32 k)
{
    
    const u32 st = K_GROUND_STATE + 4 * k;
    const u32 rec = mem_r32(0x800BCEFCu) + 40 * k;
    const u32 e = mem_r32(mem_r32(G_SLOTS) + 4 * k + 128);
    const u32 type = mem_r32(rec + 8), p = mem_r32(rec + 12);
    const u32 v6 = mem_r32(st);
    mem_w32(st, v6 | 1u);
    if (mem_r8(type + 28) & 1u) mem_w32(st, v6 | 0x101u);
    if (mem_r8(type + 28) & 2u) mem_w32(st, mem_r32(st) | 0x200u);
    if (mem_r8(p + 7)) mem_w32(st, mem_r32(st) | 0x1000u);
    if (mem_r8(p + 8)) mem_w32(st, mem_r32(st) | 0x2000u);
    if (mem_r8(p + 6) & 2u) mem_w32(st, mem_r32(st) | 0x4000u);
    if (mem_r8(p + 6) & 1u) mem_w32(st, mem_r32(st) | 0x8000u);
    if (!mem_r8(p + 10)) mem_w32(st, mem_r32(st) | 0x10u);
    if (mem_r8(p + 3) != 255) mem_w32(st, mem_r32(st) | 0x800000u);
    if (!mem_r8(p + 4)) mem_w32(st, mem_r32(st) | 0x400u);
    if (mem_r32(st) & 0x1000u) mem_w32(st, mem_r32(st) | 0x800u);
    blip_setup(k + 32, p);
    map_mark_setup(k + 32, p);
    const u32 kind = mem_r8(p + 9);
    if (kind == 1) mem_w32(e, mem_r32(e) | 0x800u);
    else if (kind == 2) mem_w32(e, mem_r32(e) | 0x1000u);
    if (mem_r16s(p + 12) == -1) {
        mem_w16(e + 74, 0);
    } else {
        mem_w16(e + 74, mem_r16(p + 12));
        mem_w32(e, mem_r32(e) | 0x200u);
    }
    if (mem_r16s(p + 14) == -1) {
        mem_w16(e + 76, 0);
    } else {
        mem_w16(e + 76, mem_r16(p + 14));
        mem_w32(e, mem_r32(e) | 0x400u);
    }
}

/* 8004C3C4 */
void links_propagate(void)
{
    
    for (u32 i = 0; i < mem_r8(G_LINK_COUNT); ++i) {
        if (!(mem_r32(mem_r32(G_LINK_FLAGS) + 4 * i) & 1u)) continue;
        const u32 link = mem_r32(G_LINKS) + 20 * i;
        const u32 pi = mem_r8(link + 2), ci = mem_r8(link + 3);
        const u32 parent = slot(pi), child = slot(ci);
        if (mem_r16s(parent + 78) <= 0 && mem_r16s(child + 78) > 0) {
            if (!(mem_r32(G_SLOT_FLAGS + 4 * ci) & 1u) && (mem_r32(child) & 0x10000u)) {
                if (mem_r8(link + 3) >= 32) ground_activate(ci - 32);
                else entity_destroy(mem_r8(link + 3));
            }
            mem_w16(child + 78, 0);
            if (mem_r16(mem_r32(G_LINKS) + 20 * i) == 5) link_release(i);
        }
        if ((mem_r32(mem_r32(G_WORLD) + 4) & 0xEu) && ci < 32) {
            if ((mem_r32(G_SLOT_FLAGS + 4 * pi) & 4u) && !(mem_r8(G_SLOT_FLAGS + 4 * ci) & 4u)) entity_destroy(ci);
            if (!(mem_r16(parent) & 0x4000u) && (mem_r32(child) & 0x4000u)) mem_w32(child, mem_r32(child) & ~0x4000u);
        }
    }
}

/* 800464B0 */
u32 pair_drop_target(u32 i)
{
    if (g_seat) return 255;             /* (who hunts whom is the AI's: it has a pair for that aircraft) */
    if (i >= 64) return 255;
    const u32 e = K_PAIRS + 4 * i;
    const u32 t = mem_r8(e + 1);
    mem_w8(e + 1, 0xFF);
    if (t >= 64) return 255;
    const u32 te = K_PAIRS + 4 * t;
    if (mem_r8(te + 2) == i) mem_w8(te + 2, 0xFF);
    else if (mem_r8(te + 3) == i) mem_w8(te + 3, 0xFF);
    return 255;
}

/* 8004651C */
void pair_remove(u32 i)
{
    if (i >= 64) return;
    const u32 e = K_PAIRS + 4 * i;
    const u32 a = mem_r8(e + 2);
    mem_w8(e, 0);
    mem_w8(e + 2, 0xFF);
    if (a < 64) mem_w8(K_PAIRS + 4 * a + 1, 0xFF);
    const u32 b = mem_r8(e + 3);
    mem_w8(e + 3, 0xFF);
    if (b < 64) mem_w8(K_PAIRS + 4 * b + 1, 0xFF);
    pair_drop_target(i);
}

/* 80046030 */
void pairs_cleanup(void)
{
    
    for (u32 i = 2; i < 64; ++i) {
        const u32 e = K_PAIRS + 4 * i;
        const u32 sf = mem_r32(G_SLOT_FLAGS + 4 * i);
        if (mem_r8(e)) {
            if (!(sf & 1u)) pair_remove(i);
        } else if (sf & 1u) {
            mem_w8(e, 0xFF);
        }
    }
    u32 t = mem_r8(K_PAIRS + 1);
    if (t == 255) return;
    if (t == mem_r8(K_PAIRS + 2)) {
        pair_drop_target(mem_r8(K_PAIRS + 2));
        t = mem_r8(K_PAIRS + 1);
    }
    if (t == mem_r8(K_PAIRS + 3)) pair_drop_target(mem_r8(K_PAIRS + 3));
}

/* 80045898 */
void sim_step2(void)
{
    
    GUEST_FRAME(frame, 24);
    death_timers();
    damage_apply();
    links_propagate();
    pairs_cleanup();
}
