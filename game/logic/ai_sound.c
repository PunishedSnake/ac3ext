/*
 * ai_sound.c - translated from upstream AC3-decomp engine/sim/game/ai_sound.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_ENGINES (0x800C6610u)

#define K_ENGINE_STATE (0x800C6630u)

#define K_SOUND_SETS (0x800B0900u)

#define K_SOUND_SET_BY_KIND (0x800B0964u)

#define K_MSG_STATE (0x800C7194u)

#define K_MSG_DELAY (0x800C7196u)

#define K_MSG_VOICE (0x800C7198u)

#define K_MSG_SOUND (0x800C7199u)

#define K_MSG_TEXT (0x800C719Au)

#define K_MSG_TEXTS (0x800B17E8u)

#define K_SUBTITLE (0x800C7170u)

static u32 voice_at(u32 v)
{ return G_VOICES + 20 * v; }

static s32 sin_at(s32 i)
{ return mem_r16s(G_SIN_COS + 2 * ((u32)(i & 0x3FFF))); }

static s32 cos_at(s32 i)
{ return mem_r16s(G_SIN_COS + 0x2000 + 2 * ((u32)(i & 0x3FFF))); }

/* 8004833C */
void ai_engine_sounds(void)
{
    
    GUEST_FRAME(f, 64);
    const u32 cand = FRAME_AT(f, 0x10), out = FRAME_AT(f, 0x18);
    s32 c1 = -1, c2 = -1, d1 = 0x8000, d2 = 0x8000;
    mem_w32(cand, 0xFFFFFFFFu);
    mem_w32(cand + 4, 0xFFFFFFFFu);
    for (u32 i = 2; i < 32; ++i) {
        const u32 sf = mem_r32(G_SLOT_FLAGS + 4 * i);
        if (!(sf & 1u) || (sf & 0x400000u)) continue;
        s32 d = 0x8000;
        if (mem_r32(mem_r32(G_RELATION + 4 * i) + 32) & 0x10000u)
            d = distance(mem_r32(mem_r32(G_WORLD) + 40) + 4, slot(i) + 8);
        if (d >= d1) {
            if (d < d2) {
                d2 = d;
                c2 = ((s32)(i));
            }
        } else {
            const s32 old = c1;
            d2 = d1;
            d1 = d;
            c1 = ((s32)(i));
            c2 = old;
        }
        if (d1 == 0x8000) c1 = -1;
        if (d2 == 0x8000) c2 = -1;
    }
    mem_w32(cand, ((u32)(c1)));
    mem_w32(cand + 4, ((u32)(c2)));
    mem_w32(FRAME_AT(f, 0x20), ((u32)(d1)));
    mem_w32(FRAME_AT(f, 0x24), ((u32)(d2)));
    engine_assign(cand, out);
    for (u32 k = 0; k < 2; ++k) {
        const u32 st = K_ENGINE_STATE + 92 * k;
        const s32 s = mem_r32s(st + 8);
        if (s == -1) continue;
        const u32 e = slot(((u32)(s)));
        for (u32 w = 0; w < 24; w += 4) mem_w32(st + 12 + w, mem_r32(e + 8 + w));
    }
    engine_mix(mem_r32(mem_r32(G_WORLD) + 40) + 4);
}

/* 8002F770 */
void engine_assign(u32 cand, u32 out)
{
    
    GUEST_FRAME(f, 56);
    u32 used = 0, taken = 0;
    for (s32 k = 0; k < mem_r32s(K_ENGINES); ++k) {
        if ((used & 0xFFu) >> k & 1u) continue;
        const u32 st = K_ENGINE_STATE + 92 * ((u32)(k));
        for (s32 j = 0; j < mem_r32s(K_ENGINES); ++j) {
            if (((taken & 0xFFu) >> j & 1u) || mem_r32(st + 8) != mem_r32(cand + 4 * ((u32)(j)))) continue;
            mem_w32(out + 4 * ((u32)(j)), ((u32)(k)));
            used |= 1u << k;
            taken |= 1u << j;
            break;
        }
    }
    for (s32 k = 0; k < mem_r32s(K_ENGINES); ++k) {
        if ((used & 0xFFu) >> k & 1u) continue;
        const u32 st = K_ENGINE_STATE + 92 * ((u32)(k));
        s32 j = 0;
        while (j < mem_r32s(K_ENGINES) && ((taken & 0xFFu) >> j & 1u)) ++j;
        if (j >= mem_r32s(K_ENGINES)) continue;
        const u32 s = mem_r32(cand + 4 * ((u32)(j)));
        mem_w32(st + 8, s);
        if (s == 0xFFFFFFFFu) {
            mem_w32(st, mem_r32(st) | 2u);
            fade_reset(st + 36);
        } else {
            mem_w32(st, mem_r32(st) | 1u);
            engine_set_kind(((u32)(k)), s);
        }
        mem_w32(out + 4 * ((u32)(j)), ((u32)(k)));
        used |= 1u << k;
        taken |= 1u << j;
    }
}

/* 8002F70C */
void engine_set_kind(u32 k, u32 s)
{
    
    const u32 kind = mem_r16(slot(s) + 72);
    if (kind < 0x30u) mem_w32(K_ENGINE_STATE + 92 * k + 4, mem_r8(K_SOUND_SET_BY_KIND + (kind & 0x3Fu)));
}

/* 8002F9AC */
void engine_mix(u32 ear)
{
    
    GUEST_FRAME(f, 88);
    for (s32 k = 0; k < mem_r32s(K_ENGINES); ++k) {
        const u32 ku = ((u32)(k));
        const u32 st = K_ENGINE_STATE + 92 * ku;
        const u32 set = K_SOUND_SETS + 20 * mem_r32(st + 4);
        const u32 src = st + 12, buf = st + 36, whoosh = st + 48, mod_a = st + 56, mod_b = st + 68;
        const u32 va = mem_r8(K_ENGINES + 4 + ku), vb = mem_r8(K_ENGINES + 8 + ku), vc = mem_r8(K_ENGINES + 12 + ku);
        if (va == 255 || vb == 255 || vc == 255) continue;
        const u32 fl = mem_r32(st);
        if (fl & 1u) {
            mem_w32(st, fl & ~1u);
            voice_start_on(mem_r8(set), va);
            voice_start_on(mem_r8(set + 1), vb);
            voice_start_on(mem_r8(set + 2), vc);
            for (size_t _i1 = 0; _i1 < 3; ++_i1) { const u32 v = ((const u32[]){va, vb, vc})[_i1]; mem_w16(voice_at(v) + 14, ((u32)(pitch_add(mem_r16(voice_at(v) + 14), ((s32)(16 * v)))))); }
            alert_init(whoosh, mem_r8(set + 3), mem_r8(set + 4), mem_r16(set + 6), mem_r8(set + 5));
            mod_init(mod_a, va);
            mod_volume(mod_a, mem_r8(set + 8), mem_r8(set + 12));
            mod_pitch(mod_a, mem_r8(set + 9), mem_r8(set + 14));
            mod_init(mod_b, vc);
            mod_volume(mod_b, mem_r8(set + 10), mem_r8(set + 16));
            mod_pitch(mod_b, mem_r8(set + 11), mem_r8(set + 18));
        } else if (fl & 2u) {
            mem_w32(st, fl & ~2u);
            voice_volume(va, 0, 0);
            voice_volume(vb, 0, 0);
            voice_volume(vc, 0, 0);
            continue;
        }
        if (mem_r32(st + 8) == 0xFFFFFFFFu) {
            voice_volume(va, 0, 0);
            voice_volume(vb, 0, 0);
            voice_volume(vc, 0, 0);
            continue;
        }
        sound_listener(buf, ear, src);
        voice_volume(vc, 4096, 4096);
        modulate(mod_b);
        sound_attenuate(vc, buf, 4);
        sound_pan(vc, buf);
        voice_reset_mix(va);
        modulate(mod_a);
        sound_attenuate(va, buf, 2);
        sound_pan(va, buf);
        sound_height(va, buf);
        stereo_split(va, vb, buf);
        const bool quiet = mem_r32(mem_r32(G_WORLD) + 4) & 0x20u;
        s32 step = 512;
        bool scale = quiet;
        if (mem_r32s(src + 4) < -12582912) {
            alert_sound(buf, whoosh);
            if (mem_r8(whoosh) == 1) {
                const u32 w = mem_r8(whoosh + 3);
                voice_reset_mix(w);
                sound_pan(w, buf);
                sound_height(w, buf);
                if (quiet) {
                    const u32 wv = voice_at(w);
                    for (size_t _i2 = 0; _i2 < 2; ++_i2) { const u32 o = ((const u32[]){4u, 6u})[_i2]; mem_w16(wv + o, ((u32)(mem_r16s(wv + o) / 2))); }
                }
            }
        }
        if (scale) {
            for (size_t _i3 = 0; _i3 < 3; ++_i3) { const u32 v = ((const u32[]){va, vb, vc})[_i3]; 
                const u32 at = voice_at(v);
                const s32 right = ((s16)(30 * mem_r16(at + 6)));
                mem_w16(at + 4, ((u32)(((s16)(30 * mem_r16(at + 4))) / 100)));
                mem_w16(at + 6, ((u32)(right / 100)));
             }
            step = 2048;
        }
        vol_slew(va, voice_at(va) + 4, st + 80, step);
        vol_slew(vb, voice_at(vb) + 4, st + 84, step);
        vol_slew(vc, voice_at(vc) + 4, st + 88, step);
        mem_w32(st + 80, mem_r32(voice_at(va) + 4));
        mem_w32(st + 84, mem_r32(voice_at(vb) + 4));
        mem_w32(st + 88, mem_r32(voice_at(vc) + 4));
    }
}

/* 8002DC7C */
u32 voice_start_on(u32 id, u32 v)
{
    
    GUEST_FRAME(f, 24);
    if (v == 255) return 255;
    voice_start(id, v);
    return v;
}

/* 800300E0 */
void vol_slew(u32 v, u32 now, u32 prev, s32 step)
{
    
    GUEST_FRAME(f, 24);
    const s32 pl = mem_r16s(prev);
    s32 dl = mem_r16s(now) - pl;
    if (dl < -step) dl = -step;
    if (step < dl) dl = step;
    const s32 pr = mem_r16s(prev + 2);
    s32 dr = mem_r16s(now + 2) - pr;
    if (dr < -step) dr = -step;
    if (step < dr) dr = step;
    voice_volume(v & 0xFFu, ((s16)(dl + pl)), ((s16)(dr + pr)));
}

/* 8002EA74 */
u32 stereo_split(u32 a, u32 b, u32 buf)
{
    
    if (a == 255 || b == 255) return 255;
    const u32 pa = voice_at(a), pb = voice_at(b);
    mem_w8(pa + 1, mem_r8(pa + 1) | 0x10u);
    const s32 bl = mem_r16s(pb + 4);
    mem_w8(pb + 1, mem_r8(pb + 1) | 0x10u);
    mem_w16(pb + 12, mem_r16(pa + 12));
    u32 inv = bl >= 0 ? (mem_r16(pb + 6) >> 14) & 2u : 1u;
    const s32 side = mem_r16s(buf + 10);
    if (side >= 1025) {
        mem_w16(pb + 4, 0);
        mem_w16(pb + 6, 0);
    } else if (side < -1024) {
        mem_w16(pb + 4, mem_r16(pa + 4));
        mem_w16(pb + 6, mem_r16(pa + 6));
        mem_w16(pa + 4, 0);
        mem_w16(pa + 6, 0);
    } else {
        const s32 k = (2 * (side + 1024)) & 0x3FFF;
        const s32 c = cos_at(k);
        mem_w16(pb + 4, ((u32)((mem_r16s(pa + 4) * c) >> 14)));
        const s32 s = sin_at(k);
        mem_w16(pb + 6, ((u32)((mem_r16s(pa + 6) * c) >> 14)));
        const s32 r = mem_r16s(pa + 6) * s;
        mem_w16(pa + 4, ((u32)((mem_r16s(pa + 4) * s) >> 14)));
        mem_w16(pa + 6, ((u32)(r >> 14)));
    }
    inv &= 0xFFu;
    if (inv == 1) {
        mem_w16(pb + 4, 0u - mem_r16(pb + 4));
    } else if (inv == 2) {
        mem_w16(pb + 6, 0u - mem_r16(pb + 6));
    } else if (mem_r16s(pb + 6) >= mem_r16s(pb + 4)) {
        mem_w16(pb + 4, 0u - mem_r16(pb + 4));
    } else {
        mem_w16(pb + 6, 0u - mem_r16(pb + 6));
    }
    return a;
}

/* 8002EE7C */
void mod_init(u32 st, u32 v)
{
    
    mem_w8(st, 0);
    mem_w8(st + 1, v);
}

/* 8002EE88 */
void mod_volume(u32 st, u32 period, u32 depth)
{
    
    const u32 fl = mem_r8(st);
    mem_w8(st + 2, period);
    mem_w16(st + 4, depth & 0xFFu);
    mem_w16(st + 8, 0);
    mem_w8(st, fl | 1u);
}

/* 8002EEA8 */
void mod_pitch(u32 st, u32 period, u32 depth)
{
    
    const u32 fl = mem_r8(st);
    mem_w8(st + 3, period);
    mem_w16(st + 6, depth & 0xFFu);
    mem_w16(st + 10, 0);
    mem_w8(st, fl | 2u);
}

/* 8002EEC8 */
u32 modulate(u32 st)
{
    
    GUEST_FRAME(f, 32);
    const u32 v = mem_r8(st + 1);
    if (v == 255) return 255;
    const u32 at = voice_at(v);
    if (mem_r8(st) & 1u) {
        const s32 period = mem_r8(st + 2);
        const s32 k = wrap_div(mem_r16s(st + 8) << 14, period).lo & 0x3FFF;
        const s32 d = (sin_at(k) * mem_r16s(st + 4)) >> 14;
        mem_w16(at + 4, mem_r16(at + 4) + ((u32)(d)));
        mem_w16(at + 6, mem_r16(at + 6) + ((u32)(d)));
        for (size_t _i4 = 0; _i4 < 2; ++_i4) { const u32 o = ((const u32[]){4u, 6u})[_i4]; if (mem_r16s(at + o) >= 0x4000) mem_w16(at + o, 0x3FFF); }
        for (size_t _i5 = 0; _i5 < 2; ++_i5) { const u32 o = ((const u32[]){4u, 6u})[_i5]; if (mem_r16s(at + o) < 0) mem_w16(at + o, 0); }
        const u32 ph = mem_r16(st + 8) + 1u;
        mem_w16(st + 8, ph);
        if (((s16)(ph)) >= period) mem_w16(st + 8, 0);
    }
    if (mem_r8(st) & 2u) {
        const s32 period = mem_r8(st + 3);
        const s32 k = wrap_div(mem_r16s(st + 10) << 14, period).lo & 0x3FFF;
        mem_w16(at + 12, ((u32)(pitch_add(mem_r16(at + 12), (sin_at(k) * mem_r16s(st + 6)) >> 14))));
        const u32 ph = mem_r16(st + 10) + 1u;
        mem_w16(st + 10, ph);
        if (((s16)(ph)) >= period) mem_w16(st + 10, 0);
    }
    return mem_r8(st + 1);
}

/* 80049438 */
void radio_message_update(void)
{
    
    GUEST_FRAME(f, 24);
    __auto_type skip = [&] { return radio_busy() != 0; };
    if (mem_r16s(K_MSG_STATE) == 1 && mem_r16s(K_MSG_DELAY) >= 0 && (skip() || (player_mode() & 0x7000u)))
        mem_w16(K_MSG_DELAY, 0xFFFF);
    if (mem_r16s(K_MSG_STATE) == 2) {
        s32 how = -1;
        if (skip()) {
            voice_release(mem_r8(K_MSG_VOICE));
            how = 0;
        } else if (!voice_playing(mem_r8(K_MSG_VOICE)) || mem_r8(K_MSG_VOICE) == 255) {
            how = 1;
        }
        if (how >= 0) {
            subtitle_close(((u32)(how)));
            mem_w16(K_MSG_STATE, 1);
            mem_w16(K_MSG_DELAY, 0xFFFF);
            mem_w8(K_MSG_VOICE, 255);
        }
    }
    if (!mem_r16(K_MSG_DELAY) && (mem_r32(mem_r32(G_WORLD) + 4) & 4u) && mem_r16s(K_MSG_STATE) == 1) {
        mem_w8(K_MSG_VOICE, sound_play(mem_r8(K_MSG_SOUND)));
        subtitle_open(mem_r8(K_MSG_TEXTS + mem_r8(K_MSG_TEXT)), 268, 30);
        mem_w16(K_MSG_STATE, 2);
        mem_w16(K_MSG_DELAY, 0xFFFF);
    }
    if (mem_r16s(K_MSG_DELAY) == 12 && mem_r16s(K_MSG_STATE) == 1 && !skip()) sound_play(53);
    if (mem_r16s(K_MSG_DELAY) >= 0) mem_w16(K_MSG_DELAY, mem_r16(K_MSG_DELAY) - 1u);
}

/* 8002DD7C */
u32 voice_playing(u32 v)
{
    
    if (v == 255) return 255;
    return mem_r8(voice_at(v) + 3);
}

/* 80041920 */
void subtitle_open(u32 line, u32 x, u32 y)
{
    
    GUEST_FRAME(f, 24);
    if (!line) {
        subtitle_close(1);
        return;
    }
    const u32 k = line - 1;
    if (mem_r8(K_SUBTITLE + 3) == k) return;
    mem_w8(K_SUBTITLE + 2, 1);
    mem_w16(K_SUBTITLE, 0);
    mem_w16(K_SUBTITLE + 8, x);
    mem_w16(K_SUBTITLE + 10, y);
    mem_w8(K_SUBTITLE + 3, k);
}

/* 8004197C */
void subtitle_close(u32 how)
{
    
    mem_w16(K_SUBTITLE, 0);
    if (!mem_r8(K_SUBTITLE + 2)) return;
    mem_w8(K_SUBTITLE + 2, how == 1 ? 3 : 0);
    mem_w8(K_SUBTITLE + 3, 255);
}
