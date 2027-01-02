/*
 * targeting.c - translated from upstream AC3-decomp engine/sim/game/targeting.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "logic/seat.h"

#define K_TARGET (0x800C6D6Eu)

#define K_SHOWN (0x800C6D73u)

#define K_LOCKED_BY (0x800C6D72u)

#define K_PAIRS (0x800C6D80u)

#define K_HELD_TICKS (0x800BCF98u)

#define K_ALERT_SOUND (0x800BCFA0u)

#define K_ALERT_EAR (0x800C7160u)

#define K_ALERT_FLAGS (0x800C6ECCu)

#define K_ALERT_TICK (0x800C6D60u)

#define K_ALERT_LEVEL (0x800C6D64u)

#define K_VOICES (0x800C5830u)

#define K_RECORDER (0x800BD0B8u)

/* 8003B2E4 */
s32 target_score(u32 i)
{
    
    const u32 rel = mem_r32(G_RELATION + 4 * i);
    if (!rel || !(mem_r32(rel) & 1u)) return ((s32)(i));
    s32 v = ((s32)(i));
    if (mem_r32(rel) & 2u) v += 0x400000;
    return v + ((0x8000 - mem_r32s(rel + 4)) << 6);
}

/* 8003AFC0 */
u32 target_search(u32 current, u32 prev, u32 need_new)
{
    
    GUEST_FRAME(f, 336);
    const u32 scores = FRAME_AT(f, 0x10);
    mem_w32(FRAME_AT(f, 0x154), prev);
    mem_w32(FRAME_AT(f, 0x158), need_new);
    u32 cur = current < 64 ? current : 255;
    s32 cur_score = 0;
    s32 best_low = 0x800000, best_above = 0x800000, top = 0, below = 0;
    u32 next = 0xFF, before = 0xFF, top_slot = 0xFF, low_slot = 0xFF;
    bool cone = false;
    if (cur != 255) {
        cur_score = target_score(cur);
        cone = cur_score > 0x3FFFFF;
    }
    for (u32 i = 2; i < 64; ++i) {
        const u32 at = scores + 4 * i;
        mem_w32(at, 0xFFFFFFFFu);
        if (i == cur) continue;
        const u32 ef = mem_r32(slot(i));
        if (!(ef & 0x4000u)) continue;
        const u32 sf = mem_r32(G_SLOT_FLAGS + 4 * i);
        if (!(sf & 1u) || !(sf & 0x8000u) || (ef & 0x40u)) continue;
        if ((sf & 0x40000u) && !(sf & 0x100u)) continue;
        if (need_new == 1 && (ef & 0x100u)) continue;
        if (!(mem_r32(mem_r32(G_RELATION + 4 * i)) & 1u)) continue;
        const s32 sc = target_score(i);
        mem_w32(at, ((u32)(sc)));
        if (!cone && sc > 0x3FFFFF) {
            cur = 255;
            cone = true;
        }
    }
    for (u32 i = 2; i < 64; ++i) {
        const s32 v = mem_r32s(scores + 4 * i);
        if (v == -1 || (cone && !(v > 0x3FFFFF))) continue;
        if (top < v) {
            top = v;
            top_slot = i;
        }
        if (cur == 255) continue;
        if (v < best_low) {
            best_low = v;
            low_slot = i;
        }
        if (cur_score >= v || v >= best_above) {
            if (below < v && v < cur_score) {
                below = v;
                before = i;
            }
        } else {
            best_above = v;
            next = i;
        }
    }
    mem_w32(FRAME_AT(f, 0x110), ((u32)(below)));
    mem_w32(FRAME_AT(f, 0x114), ((u32)(best_above)));
    mem_w32(FRAME_AT(f, 0x118), ((u32)(top)));
    mem_w32(FRAME_AT(f, 0x11C), ((u32)(best_low)));
    mem_w8(FRAME_AT(f, 0x120), top_slot);
    mem_w8(FRAME_AT(f, 0x121), low_slot);
    u32 chosen = before;
    if (cur == 255) {
        before = top_slot;
        chosen = top_slot;
    }
    if (chosen == 255) before = top_slot;
    if (next == 255) next = low_slot;
    if (before == 255) before = cur;
    if (next == 255) next = cur;
    return prev ? next : before;
}

/* 800463B8 */
u32 pair_add(u32 who, u32 whom)
{
    if (who >= 64 || whom >= 64) return 255;
    if (g_seat) return whom;
    GUEST_FRAME(f, 32);
    if (!whom && mem_r8(K_PAIRS + 1) == who) return 255;
    const u32 e = K_PAIRS + 4 * whom;
    if (mem_r8(e + 2) == 255) {
        mem_w8(e + 2, who);
    } else if (mem_r8(e + 3) != 255) {
        if (who) return 255;
        pair_drop_target(mem_r8(e + 3));
        mem_w8(e + 3, 0);
    } else {
        if (!mem_r32(mem_r32(G_SCENE) + 916) && !whom) return 255;
        mem_w8(K_PAIRS + 4 * whom + 3, who);
    }
    mem_w8(K_PAIRS + 4 * who + 1, whom);
    return whom;
}

/* 8003ABEC */
void target_switch(void)
{
    
    GUEST_FRAME(f, 32);
    const u32 buttons = mem_r32(mem_r32(G_SCENE) + 300);
    u32 prev = 0;
    if (!(buttons & 0x200000u)) {
        if (!(buttons & 0x400000u)) return;
        prev = 1;
    }
    const u32 t = target_search(mem_r8(K_TARGET), prev, 0);
    if (t == 255 || t == mem_r8(K_TARGET)) return;
    mem_w8(K_TARGET, t);
    pair_drop_target(0);
    pair_add(0, t);
}

/* 8003AC8C */
void target_auto(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 cur = mem_r8(K_TARGET);
    if (cur < 64) {
        const u32 rel = mem_r32(G_RELATION + 4 * cur);
        if ((mem_r32(rel) & 2u) || (mem_r32(rel + 32) & 0x20000u)) {
            mem_w32(K_HELD_TICKS, 0);
            return;
        }
        mem_w32(K_HELD_TICKS, mem_r32(K_HELD_TICKS) + 1);
    }
    const u32 t = target_search(255, 0, 1);
    if (t == 255 || t == mem_r8(K_TARGET)) return;
    if (mem_r8(K_TARGET) == 255 ||
        (mem_r32s(K_HELD_TICKS) >= 31 && mem_r16s(mem_r32(G_RELATION + 4 * t) + 30) >= 31)) {
        mem_w8(K_TARGET, t);
        pair_drop_target(0);
        pair_add(0, t);
        mem_w32(K_HELD_TICKS, 0);
    }
}

/* 8003AA60 */
void target_update(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 cur = mem_r8(K_TARGET);
    if (cur >= 64 && cur != 255) mem_w8(K_TARGET, pair_drop_target(0));
    if (cur < 64) {
        const u32 sf = mem_r32(G_SLOT_FLAGS + 4 * cur);
        if (!(sf & 1u) || !(mem_r32(mem_r32(G_RELATION + 4 * cur)) & 1u) || (sf & 0x40000u))
            mem_w8(K_TARGET, pair_drop_target(0));
    }
    const u32 wf = mem_r32(mem_r32(G_WORLD) + 4);
    u32 t;
    if (wf & 4u) {
        if (mem_r16(mem_r32(G_SCENE) + 908) != 3 || mem_r32(mem_r32(G_WORLD) + 8)) {
            target_switch();
            target_auto();
            return;
        }
        if (mem_r8(K_TARGET) == 2) return;
        mem_w8(K_TARGET, 2);
        pair_drop_target(0);
        t = 2;
    } else if (wf & 0x800u) {
        t = mem_r8(0x800B1054u + mem_r32(0x800BCEA8u));
        if (t == mem_r8(K_TARGET)) return;
        mem_w8(K_TARGET, t);
        pair_drop_target(0);
    } else {
        mem_w8(K_TARGET, 0xFF);
        pair_drop_target(0);
        t = 255;
    }
    pair_add(0, t);
}

/* 8003A4E8 */
u32 nearest_on_radar(void)
{
    
    s32 best = 0x1000000;
    u32 who = 255;
    for (u32 i = 2; i < 32; ++i) {
        const u32 rel = mem_r32(G_RELATION + 4 * i);
        if ((mem_r16(slot(i)) & 0xC000u) == 0xC000u && (mem_r32(G_SLOT_FLAGS + 4 * i) & 0x800000u) && rel &&
            mem_r32s(rel + 4) < best) {
            best = mem_r32s(rel + 4);
            who = i;
        }
    }
    return who;
}

/* 8003A444 */
s32 target_shown(void)
{
    
    GUEST_FRAME(f, 24);
    u32 v = mem_r8(K_SHOWN);
    if (v == 255) {
        u32 t = mem_r8(K_TARGET);
        bool take = true;
        if (t == 255) {
            if (mem_r32(mem_r32(G_SCENE) + 300) & 0x2000u) t = nearest_on_radar();
            else take = false;
        }
        if (take) v = t;
    }
    if (!(mem_r32(mem_r32(G_SCENE) + 296) & 0x2000u)) v = mem_r8(K_TARGET);
    mem_w8(K_SHOWN, v);
    return v != 255 ? ((s32)(v)) : -1;
}

/* 8002ED08 */
void alert_init(u32 st, u32 near_sound, u32 far_sound, u32 range, u32 doppler)
{
    
    mem_w8(st, 0);
    mem_w8(st + 1, near_sound);
    mem_w8(st + 2, far_sound);
    mem_w16(st + 4, range);
    mem_w8(st + 3, 0xFF);
    mem_w8(st + 6, doppler);
}

/* 8002DCB0 */
u32 sound_play_free(u32 id)
{
    
    GUEST_FRAME(f, 32);
    const u32 v = voice_find_free();
    if (v == 255) return 255;
    voice_start(id, v);
    return v;
}

/* 8002E67C */
void voice_reset_mix(u32 v)
{
    
    if (v >= 24) return;
    const u32 e = K_VOICES + 20 * v;
    mem_w8(e + 1, mem_r8(e + 1) | 0x10u);
    mem_w32(e + 4, mem_r32(e + 8));
    mem_w16(e + 12, mem_r16(e + 14));
}

/* 8002ED2C */
u32 alert_sound(u32 ear, u32 st)
{
    
    GUEST_FRAME(f, 24);
    if (!mem_r8(st) && mem_r32(ear) < ((u32)(((s32)(mem_r16s(st + 4)))))) {
        const s32 limit = mem_r8(st + 6);
        const s32 doppler = mem_r32s(ear + 4);
        if (limit >= doppler) {
            if ((limit >> 1) < doppler) {
                mem_w8(st, 1);
                const s32 r = lib_rand();
                mem_w8(st + 3, sound_play(((u32)(r % 3 + 10))));
            }
        } else {
            mem_w8(st, 1);
            mem_w8(st + 3, sound_play_free(mem_r16s(ear + 10) < 0 ? mem_r8(st + 2) : mem_r8(st + 1)));
        }
        const s32 r = lib_rand();
        sound_detune(mem_r8(st + 3), -(r & 0x3FF));
    }
    if (mem_r8(st) == 1) {
        const u32 v = mem_r8(st + 3);
        if (v >= 24) return 255;
        if (!mem_r8(K_VOICES + 20 * v + 3)) {
            mem_w8(st + 3, 0xFF);
            mem_w8(st, 0);
        }
    }
    return mem_r8(st + 3);
}

/* 8003ADB4 */
void missile_alert(void)
{
    
    GUEST_FRAME(f, 64);
    const u32 cfg = mem_r32(0x800BCEB4u);
    mem_w32(K_ALERT_TICK, mem_r32(cfg + 20));
    const u32 level = mem_r8(cfg + 28);
    mem_w32(K_ALERT_FLAGS, mem_r32(K_ALERT_FLAGS) & ~2u);
    mem_w16(K_ALERT_LEVEL, level);
    const u32 world = mem_r32(G_WORLD);
    if (!(mem_r8(world + 4) & 4u)) return;
    if (!mem_r32(world + 12)) alert_init(K_ALERT_SOUND, 3, 3, 1024, 16);
    const u32 w = mem_r32(G_WEAPONS);
    if (!(mem_r32(w) & 1u) || mem_r8(w + 8) >= 32) return;
    const u32 missile = 164 * mem_r8(w + 8) + w + 228;
    const u32 player = slot(0);
    sound_listener(K_ALERT_EAR, mem_r32(mem_r32(G_WORLD) + 40) + 4, missile);
    alert_sound(K_ALERT_EAR, K_ALERT_SOUND);
    const u32 v = mem_r8(K_ALERT_SOUND + 3);
    if (v != 255) {
        voice_reset_mix(v);
        sound_pan(v, K_ALERT_EAR);
    }
    const u32 pos = player + 8;
    const s32 d = vec_distance(missile, pos);
    if (d >= 0x2000) return;
    const u32 local = FRAME_AT(f, 0x18);
    to_local(missile, pos, local);
    if (mem_r32s(local + 8) < 0) return;
    if (!(off_axis_angle(local) < 1536 || d < 2048)) return;
    s32 period = d >> 9;
    mem_w32(K_ALERT_FLAGS, mem_r32(K_ALERT_FLAGS) | 2u);
    if (period < 2) period = 2;
    if (!((s32)(wrap_div(mem_r32s(K_ALERT_TICK), period).hi))) voice_for_repeat(44);
}

/* 8003A598 */
s32 locked_by(void)
{
    
    const u32 v = mem_r8(K_LOCKED_BY);
    return v == 255 ? -1 : ((s32)(v));
}

/* 8003A5C0 */
bool target_is_lockable(void)
{
    
    const u32 t = mem_r8(K_TARGET);
    if (t == 255) return false;
    if (mem_r16(slot(t) + 72) == 81) return false;
    return !(mem_r32(G_SLOT_FLAGS + 4 * t) & 0x400u);
}

/* 8003A23C */
void targeting_update(u32 args)
{
    
    GUEST_FRAME(f, 32);
    target_update();
    missile_alert();
    mem_w32(args + 16, ((u32)(target_shown())));
    mem_w32(args + 20, ((u32)(locked_by())));
    mem_w32(G_NEAR_ANGLE, mem_r32(args + 4));
    mem_w32(G_NEAR_DIST, target_is_lockable() ? mem_r32(args + 12) : mem_r32(args + 8));
}

/* 8007DFC4 */
u32 record_word(u32 kind, s32 slot_or_value, u32 a, u32 b)
{
    
    GUEST_FRAME(f, 48);
    const u32 r = recorder_alloc(1);
    u32 head(u32 v) {
        v = ((v & 0xFFFFFFF0u) | 1u) & 0xFFFFFF8Fu;
        v &= 0xFFFFFC7Fu;
        return v | ((kind & 7u) << 7);
    }
    const u32 s = ((u32)(slot_or_value));
    switch (kind) {
    case 0: mem_w32(r, 1); return 1;
    case 1: {
        u32 v = head(mem_r32(r)) & 0xFFFF03FFu;
        v |= (s & 0x3Fu) << 10;
        v = (v & 0xFFFEFFFFu) | ((a & 1u) << 16);
        mem_w32(r, v & 0x1FFFFu);
        return v & 0x1FFFFu;
    }
    case 2: {
        u32 v = head(mem_r32(r)) & 0xFFFF03FFu;
        const u32 flags = v | ((s & 0x3Fu) << 10);
        mem_w32(r, flags);
        mem_w8(r + 2, a);
        mem_w8(r + 3, b);
        return flags;
    }
    case 3: {
        u32 v = head(mem_r32(r)) & 0xFFFF03FFu;
        v |= (s & 0x3Fu) << 10;
        const u32 flags = (v & 0xFF81u) | ((a & 0x7FFFu) << 16);
        mem_w32(r, flags);
        return flags;
    }
    case 4: {
        const u32 v = head(mem_r32(r));
        mem_w32(r, v);
        const u32 k = slot_or_value < 0 ? 0u : s;
        mem_w32(r, (v & 0xFFFF03FFu) | ((k & 0x3Fu) << 10));
        mem_w16(r + 2, 0);
        return (k & 0x3Fu) << 10;
    }
    default: return 0x80020000u;
    }
}

/* 8007E890 */
void record_view_subject(s32 i)
{
    
    GUEST_FRAME(f, 24);
    mem_w32(mem_r32(K_RECORDER) + 6220, ((u32)(i)));
    record_word(4, i, 0, 0);
}

/* 8007E5BC */
u32 entity_changes(u32 old, u32 now)
{
    
    u32 v = ((mem_r32(now) ^ mem_r32(old)) & 0x14000u) ? 1u : 0u;
    const u32 model = mem_r32(now + 4), changed = model ^ mem_r32(old + 4);
    if (changed & 0xFFFFu) v |= 4u;
    if ((model & 0x400u) && (changed >> 16)) v |= 8u;
    /* Replay quantises translation and rotation. Once movement is
     * known, the packet includes every component. */
    for (u32 k = 8; k <= 16; k += 4)
        if ((mem_r32(old + k) ^ mem_r32(now + k)) >> 12) return v | 0x10u;
    if (((mem_r32(old + 24) ^ mem_r32(now + 24)) & 0xFFFCFFFCu) ||
        ((mem_r16(old + 28) ^ mem_r16(now + 28)) >> 2)) v |= 0x10u;
    return v;
}

/* 8007E1CC */
void record_move(u32 kind, u32 i, u32 pos)
{
    
    GUEST_FRAME(f, 64);
    if (kind || i >= 64) return;
    const u32 r = recorder_alloc(4);
    mem_w32(r, (mem_r32(r) & 0xFFFF8000u) | 0x14u | ((i & 0x3Fu) << 9));
    const u32 y = ((((u32)(mem_r16(pos + 18))) >> 2) & 0xFFFu) | (mem_r32(pos + 4) & ~0xFFFu);
    const s32 z = mem_r32s(pos + 8);
    const u32 az = (((u32)(mem_r16(pos + 20))) >> 2) & 0xFFFu;
    mem_w32(r + 4, ((((u32)(mem_r16(pos + 16))) >> 2) & 0xFFFu) | (mem_r32(pos) & ~0xFFFu));
    mem_w32(r + 8, y);
    mem_w32(r + 12, az | ((u32)z & ~0xFFFu));
}

/* 8007E6D8 */
void record_remember(u32 e, u32 to)
{
    
    const u32 f0 = mem_r32(e);
    mem_w32(to, f0);
    if (!(f0 & 0x4000u)) return;
    for (u32 k = 4; k < 20; k += 4) mem_w32(to + k, mem_r32(e + k));
}

/* 8007E720 */
void record_entities(void)
{
    
    GUEST_FRAME(f, 48);
    const u32 base = mem_r32(K_RECORDER);
    const s32 subject = mem_r32s(base + 6220);
    for (u32 i = 0; i < 64; ++i) {
        const u32 e = slot(i);
        const u32 last = base + 2072 + 32 * i;
        const bool is_subject = i == (((u32)(subject)) & 0x3Fu) && subject >= 0;
        if ((mem_r32(last) & 0x14000u) != 0x14000u && (mem_r32(e) & 0x14000u) != 0x14000u && !is_subject) {
            record_remember(e, last);
            continue;
        }
        const u32 ch = entity_changes(last, e);
        if (!(mem_r16(e) & 0x2000u) && !(ch & 1u)) continue;
        if (ch & 1u) record_word(1, ((s32)(i)), (mem_r32(e) & 0x14000u) == 0x14000u ? 1u : 0u, 0);
        if (ch & 4u) record_word(2, ((s32)(i)), mem_r8(e + 4), mem_r8(e + 5));
        if (ch & 8u) record_word(3, ((s32)(i)), mem_r16(e + 6), 0);
        if (ch & 0x10u) record_move(0, i, e + 8);
        record_remember(e, last);
    }
}

/* 8007F0F8 */
void record_tick(void)
{
    
    GUEST_FRAME(f, 40);
    const u32 r = mem_r32(K_RECORDER);
    if (!mem_r32(r)) {
        const u32 start = mem_r32(r + 4);
        mem_w32(r + 16, start);
        mem_w32(r + 12, start);
        for (u32 i = 0; i < 64; ++i) {
            const u32 e = slot(i);
            for (u32 k = 0; k < 32; k += 4) {
                const u32 value = mem_r32(e + k);
                mem_w32(r + 24 + 32 * i + k, value);
                mem_w32(r + 2072 + 32 * i + k, value);
            }
        }
    }
    record_entities();
    record_word(0, 0, 0, 0);
    mem_w32(mem_r32(K_RECORDER), mem_r32(mem_r32(K_RECORDER)) + 1);
}
