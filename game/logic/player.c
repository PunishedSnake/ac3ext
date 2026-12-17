/*
 * player.c - translated from upstream AC3-decomp engine/sim/game/player.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "logic/settings.h"

#define K_CTL_STICK (0x800BD088u)

#define K_CTL (0x800BD08Cu)

#define K_CTL_SURF (0x800BD090u)

#define K_PLAYER_WEAPONS (0x800BD098u)

#define K_APPROACH (0x800BD0A0u)

#define K_CARRIER_KIND (0x800BCE14u)

#define K_CARRIER (0x800BCE18u)

#define K_TANKER (0x800BCE1Cu)

#define K_TANKER_TARGET (0x800BCE20u)

#define K_HIT_NORMAL (0x800BD0C0u)

#define K_HIT_FLAGS (0x800BD0C4u)

#define K_SIDE_NORMALS (0x80024630u)

#define K_ENGINE_SOUND (0x800C7BE8u)

static s32 q12(s32 x)
{ return x / 4096; }

static s32 absv(s32 v)
{ return v < 0 ? -v : v; }

static s32 clampv(s32 v, s32 lo, s32 hi)
{ return v < lo ? lo : hi < v ? hi : v; }

static u32 P(void)
{ return mem_r32(G_PLAYER); }

static u32 CS(void)
{ return mem_r32(K_PLAYER_WEAPONS); }

static s32 u8of(s32 v)
{ return v & 0xFF; }

static s32 mix(s32 r)
{ return (r >> 8) | (r << 7); }

static s32 wrap_near(s32 ref, s32 a)
{
    if (ref - a < 0x2000) a -= 0x4000;
    if (ref - a >= 0x2001) a += 0x4000;
    return a;
}

void hud_alert(u32 priority, u32 kind, u32 level)
{
    const u32 p = hud_alert_take(priority);
    if (!p) return;
    mem_w8(p, kind);
    mem_w8(p + 2, level);
}

/* 800293F0 */
void hud_alert_speed(s32 a)
{
    
    GUEST_FRAME(f, 24);
    if (a < 32) return;
    const u32 p = hud_alert_take(5);
    if (!p) return;
    mem_w8(p, 1);
    s32 v = a >> 5;
    if (v >= 109) v = 105;
    mem_w8(p + 2, ((u32)(v)));
}

/* 80029448 */
void hud_alert_launch(u32 kind)
{
    
    GUEST_FRAME(f, 24);
    if ((mem_r32(mem_r32(G_SCENE) + 288) & 3u) != 3) return;
    if (kind == 7 || kind == 11) return;
    const u32 p = hud_alert_take(9);
    if (!p) return;
    mem_w8(p + 2, 255);
    mem_w8(p, (kind == 6 || kind == 10) ? 2u : 1u);
}

/* 800294C4 */
void hud_alert_gun(u32 kind)
{
    
    GUEST_FRAME(f, 40);
    if ((mem_r32(mem_r32(G_SCENE) + 288) & 3u) != 3) return;
    const u32 p = hud_alert_take(3);
    if (!p) return;
    for (u32 k = 0; k < 12; k += 4) mem_w32(FRAME_AT(f, 0x10 + k), mem_r32(0x80010380u + k));
    const u32 i = kind - 1;
    if (i < 6) {
        const u32 e = FRAME_AT(f, 0x10) + 2 * i;
        mem_w8(p + 2, mem_r8(e));
        mem_w8(p, mem_r8(e + 1));
        if (i != 2) mem_w8(p + 1, 1);
    } else {
        mem_w8(p, 0);
    }
}

/* 80079564 */
void view_end(u32 k)
{
    
    GUEST_FRAME(f, 40);
    for (u32 n = 0; n < 3; ++n) mem_w32(FRAME_AT(f, 0x10 + 4 * n), mem_r32(0x8002474Cu + 4 * n));
    view_set(mem_r32(mem_r32(G_WORLD) + 40), mem_r32(FRAME_AT(f, 0x10 + 4 * k)), mem_r32(mem_r32(G_SLOTS)));
    view_flag(0);
}

/* 800795C8 */
void view_landing(u32 a)
{
    
    GUEST_FRAME(f, 24);
    const u32 mode = a ? 256u : 128u;
    view_flag(a ? 0u : 1u);
    view_set(mem_r32(mem_r32(G_WORLD) + 40), mode, mem_r32(mem_r32(G_SLOTS)));
}

/* 800301A8 */
void engine_voices_stop(void)
{
    
    GUEST_FRAME(f, 24);
    voice_release(mem_r8(0x800BCEA1u));
    voice_release(mem_r8(0x800BCEA2u));
    voice_release(mem_r8(0x800BCEA3u));
    mem_w16(0x800BCEA2u, 0xFFFF);
    mem_w8(0x800BCEA1u, 255);
}

/* 800763CC */
void player_out(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 p = P();
    const u32 fl = mem_r32(p);
    mem_w32(p + 4, 0x100000);
    mem_w32(p + 8, 0);
    mem_w32(p, fl | 0x1000u);
    engine_voices_stop();
}

/* 80076274 */
void player_mode_flying(void)
{
    
    const u32 p = P();
    mem_w32(p, 1);
    mem_w32(p + 4, 1);
    mem_w32(p + 8, 0);
}

/* 80076360 */
void player_mode_end(u32 k)
{
    
    const u32 p = P();
    if (k) {
        if (k == 1) {
            const u32 fl = mem_r32(p);
            mem_w32(p + 4, 0x8000000);
            mem_w32(p, fl | 0x40u);
        } else {
            mem_w32(p + 4, 0x10000000);
        }
    } else {
        mem_w32(p, 16);
        mem_w32(p + 4, 0x4000000);
        mem_w32(p + 8, 0);
        mem_w16(p + 78, 0);
        mem_w16(p + 80, 0);
    }
}

/* 80076DEC */
void player_mode_from_launch(u32 a, u32 b)
{
    
    GUEST_FRAME(f, 48);
    for (u32 n = 0; n < 6; ++n) mem_w32(FRAME_AT(f, 0x10 + 4 * n), mem_r32(0x80024718u + 4 * n));
    const u32 k = 2 * b + a;
    const u32 mode = mem_r32(FRAME_AT(f, 0x10 + 4 * k));
    const u32 p = P();
    if (mode == 0x4000 || mode == 0x8000) mem_w16(p + 82, 0xFFFF);
    mem_w32(p, 2);
    if (mode == 0x10000 || mode == 4) {
        if (mode == 0x10000) {
            mem_w32(p, 66);
        } else {
            player_mode_flying();
            mem_w32(P(), mem_r32(P()) | 0x280u);
        }
        const s32 v = mem_r16s(P() + 82);
        if (v >= 0) voice_release(((u32)(v)));
    }
    mem_w32(P() + 4, mode);
    mem_w32(P() + 8, 0);
}

/* 80076C54 */
void player_mode_from_refuel(u32 a, u32 b)
{
    
    GUEST_FRAME(f, 32);
    for (u32 n = 0; n < 8; ++n) mem_w32(FRAME_AT(f, 4 * n), mem_r32(0x800246F8u + 4 * n));
    const u32 k = 2 * b + a;
    const u32 mode = mem_r32(FRAME_AT(f, 4 * k));
    const u32 p = P();
    if (mode == 256) mem_w32(p, 8);
    if (mode == 512 || mode == 1024 || mode == 4096) mem_w32(p, mem_r32(p) | 0x40u);
    else if (mode == 2048) mem_w32(p, mem_r32(p) & ~0x40u);
    if (mode == 2048 || mode == 4096) mem_w32(p, mem_r32(p) | 0x200u);
    const u32 a2 = mem_r32(K_APPROACH);
    mem_w32(a2, 0);
    mem_w32(a2 + 4, 0);
    mem_w32(a2 + 8, 0);
    mem_w16(a2 + 16, 0);
    mem_w16(a2 + 18, 0);
    mem_w16(a2 + 20, 0);
    mem_w32(p + 8, 0);
    mem_w32(p + 4, mode);
}

/* 80076B18 */
void player_mode_from_carrier(u32 a, u32 b)
{
    
    GUEST_FRAME(f, 24);
    for (u32 n = 0; n < 6; ++n) mem_w32(FRAME_AT(f, 4 * n), mem_r32(0x800246E0u + 4 * n));
    const u32 k = 2 * b + a;
    const u32 mode = mem_r32(FRAME_AT(f, 4 * k));
    const u32 p = P();
    if (mode == 8) mem_w32(p, 4);
    if (mode == 16) mem_w32(p, mem_r32(p) | 0x40u);
    else if (mode == 32 || mode == 64) mem_w32(p, (mem_r32(p) & 0xFFFFFDBFu) | 0x200u);
    const u32 c = mem_r32(K_CARRIER), a2 = mem_r32(K_APPROACH);
    mem_w32(a2, mem_r32(c));
    mem_w32(a2 + 4, mem_r32(c + 4));
    mem_w32(a2 + 8, mem_r32(c + 8));
    mem_w16(a2 + 16, mem_r16(c + 16));
    mem_w16(a2 + 18, mem_r16(c + 18));
    mem_w16(a2 + 20, mem_r16(c + 20));
    mem_w32(p + 8, 0);
    mem_w32(p + 4, mode);
}

/* 80076AC0 */
bool on_deck(u32 pos)
{
    
    if (mem_r32s(pos + 4) < 0) return false;
    if (absv(mem_r16s(pos + 16) - 1820) >= 228) return false;
    return absv(mem_r16s(pos + 20)) < 456;
}

/* 80076A38 */
bool off_deck(u32 pos, u32 c)
{
    
    bool out = mem_r32s(pos) < mem_r32s(c + 24);
    if (mem_r32s(c + 24) + mem_r32s(c + 32) < mem_r32s(pos)) out = true;
    if (mem_r32s(pos + 8) < mem_r32s(c + 28)) out = true;
    if (mem_r32s(c + 28) + mem_r32s(c + 36) < mem_r32s(pos + 8)) out = true;
    if (mem_r32s(pos + 4) - mem_r32s(c + 4) < -409600) return true;
    return out;
}

/* 80076428 */
u32 landing_check(u32 pos, u32 c)
{
    
    const s32 pitch = mem_r16s(pos + 16), roll = mem_r16s(pos + 20);
    if (pitch >= 683 || pitch < -364) return 0;
    if (absv(roll) >= 1366) return 0;
    const s32 x = mem_r32s(pos), z = mem_r32s(pos + 8);
    u32 r = 1;
    if (x < mem_r32s(c + 40)) return 0;
    if (mem_r32s(c + 40) + mem_r32s(c + 48) < x) return 0;
    if (z < mem_r32s(c + 44) || mem_r32s(c + 44) + mem_r32s(c + 52) < z || mem_r32s(c + 4) < mem_r32s(pos + 4)) return 0;
    if (x < mem_r32s(c + 24)) r = 2;
    if (mem_r32s(c + 24) + mem_r32s(c + 32) < x) r = 2;
    if (z < mem_r32s(c + 28)) r = 2;
    if (mem_r32s(c + 28) + mem_r32s(c + 36) < z) r = 2;
    const s32 ref = mem_r16s(c + 18);
    s32 h = mem_r16s(pos + 18);
    if (ref - h < 0x2000) h -= 0x4000;
    if (!(ref - h < 8193)) h += 0x4000;
    const s32 d = ref - h;
    if (d < 0) return h - ref < 683 ? r : 2u;
    return d >= 683 ? 2u : r;
}

/* 800765B0 */
void relative_state(u32 obj, u32 a, u32 me, u32 b, u32 out)
{
    
    GUEST_FRAME(f, 0xA0);
    const s32 h0 = mem_r16s(obj + 0x10), h1 = mem_r16s(obj + 0x12), h2 = mem_r16s(obj + 0x14);
    const s32 p0 = wrap_near(h0, mem_r16s(me + 0x10));
    const s32 p1 = wrap_near(h1, mem_r16s(me + 0x12));
    const s32 p2 = wrap_near(h2, mem_r16s(me + 0x14));
    mem_w16(out + 0x34, ((u32)(p0)) - mem_r16(obj + 0x10));
    mem_w16(out + 0x36, ((u32)(p1)) - mem_r16(obj + 0x12));
    mem_w16(out + 0x38, ((u32)(p2)) - mem_r16(obj + 0x14));
    const u32 m1 = FRAME_AT(f, 0x10), m2 = FRAME_AT(f, 0x30), va = FRAME_AT(f, 0x50), vb = FRAME_AT(f, 0x58), ra = FRAME_AT(f, 0x60), rb = FRAME_AT(f, 0x70);
    rot_matrix_yxz(obj + 0x10, m1);
    rot_matrix_yxz(me + 0x10, m2);
    for (u32 k = 0; k < 3; ++k) mem_w16(va + 2 * k, ((u32)(mem_r32s(a + 4 * k) >> 6)));
    for (u32 k = 0; k < 3; ++k) mem_w16(vb + 2 * k, ((u32)(mem_r32s(b + 4 * k) >> 6)));
    void turn(u32 mat, u32 v, u32 o) {
        for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(mat + 4 * r));
        gte_mtc2(0, mem_r32(v));
        gte_mtc2(1, mem_r32(v + 4));
        gte_op(0x486012);
        mem_w32(o, gte_mfc2(25));
        mem_w32(o + 4, gte_mfc2(26));
        mem_w32(o + 8, gte_mfc2(27));
    }
    turn(m1, va, ra);
    turn(m2, vb, rb);
    s32 dx = (mem_r32s(me) - mem_r32s(obj)) >> 6;
    s32 dy = (mem_r32s(me + 4) - mem_r32s(obj + 4)) >> 6;
    s32 dz = (mem_r32s(me + 8) - mem_r32s(obj + 8)) >> 6;
    dx += mem_r32s(rb) - mem_r32s(ra);
    dy += mem_r32s(rb + 4) - mem_r32s(ra + 4);
    mem_w32(out + 0x28, ((u32)(dy << 6)));
    dy >>= 6;
    dz += mem_r32s(rb + 8) - mem_r32s(ra + 8);
    mem_w32(out + 0x24, ((u32)(dx << 6)));
    dx >>= 6;
    mem_w32(out + 0x2C, ((u32)(dz << 6)));
    dz >>= 6;
    for (u32 k = 0; k < 2; ++k) {
        mem_w32(out, ((u32)((mem_r32s(ra) << 6) + mem_r32s(obj))));
        mem_w32(out + 4, ((u32)((mem_r32s(ra + 4) << 6) + mem_r32s(obj + 4))));
        mem_w32(out + 8, ((u32)((mem_r32s(ra + 8) << 6) + mem_r32s(obj + 8))));
    }
    const s32 man = absv(dx) + absv(dy) + absv(dz);
    mem_w32(out + 0x20, ((u32)(0xB000 < man ? 0x10000 : length3(dx, dy, dz))));
}

/* 80076924 */
bool refuel_window(u32 e, u32 tanker, u32 target, u32 out)
{
    
    GUEST_FRAME(f, 32);
    mem_w32(FRAME_AT(f, 0x10), out);
    relative_state(slot(mem_r32(tanker)) + 8, tanker + 4, e + 8, target, out);
    bool ok = absv(mem_r16s(out + 52)) < 365;
    if (absv(mem_r16s(out + 54)) >= 365) ok = false;
    if (absv(mem_r16s(out + 56)) >= 365) ok = false;
    if (absv(mem_r32s(out + 36)) > 204800) ok = false;
    if (absv(mem_r32s(out + 40)) > 327680) ok = false;
    if (absv(mem_r32s(out + 44)) > 614400) return false;
    return ok;
}

/* 8002DE24 */
u32 voice_pitch(u32 v, s32 pitch)
{
    
    if (v >= 24) return 255;
    const u32 p = G_VOICES + 20 * v;
    const u32 b = mem_r8(p + 1);
    mem_w16(p + 12, ((u32)(pitch)));
    mem_w8(p + 1, b | 0x10u);
    return v;
}

/* 8002DE68 */
s32 sound_def_8(u32 id)
{
    
    return mem_r16s(0x800C5A10u + 20 * id + 8);
}

/* 8002DE8C */
s32 sound_def_get(u32 id, u32 a, u32 b)
{
    
    const u32 d = 0x800C5A10u + 20 * id;
    mem_w16(a, mem_r16(d + 4));
    mem_w16(b, mem_r16(d + 6));
    return mem_r16s(d + 8);
}

/* 8002DEC8 */
u32 voice_volume(u32 v, s32 left, s32 right)
{
    
    if (v >= 24) return 255;
    s16 l = ((s16)(left)), r = ((s16)(right));
    if (l >= 0x4000) l = 0x3FFF;
    if (r >= 0x4000) r = 0x3FFF;
    const u32 p = G_VOICES + 20 * v;
    const u32 b = mem_r8(p + 1);
    mem_w16(p + 4, ((u32)(l)));
    mem_w16(p + 6, ((u32)(r)));
    mem_w8(p + 1, b | 0x10u);
    return v;
}

/* 800301F0 */
void engine_sound(u32 in)
{
    
    GUEST_FRAME(f, 32);
    const u32 kTable = 0x800C5A10u;
    if (!mem_r8(0x800BCEA0u)) {
        mem_w8(0x800BCEA1u, sound_play(mem_r8(0x800BCEA4u)));
        mem_w8(0x800BCEA2u, sound_play(mem_r8(0x800BCEA5u)));
        mem_w8(0x800BCEA3u, sound_play(mem_r8(0x800BCEA6u)));
        mem_w8(0x800BCEA0u, mem_r8(0x800BCEA0u) + 1u);
    }
    if (mem_r8(0x800BCEA3u) != 255) {
        const u32 d = kTable + 20 * mem_r8(0x800BCEA6u);
        const s32 k = mem_r16s(in + 8);
        voice_pitch(mem_r8(0x800BCEA3u), pitch_add(mem_r16s(d + 8), ((s16)(k >> 4))));
        voice_volume(mem_r8(0x800BCEA3u), mem_r16(d + 4) + (k >> 2), mem_r16(d + 6) + (k >> 2));
    }
    if (mem_r8(0x800BCEA2u) != 255) {
        const u32 d = kTable + 20 * mem_r8(0x800BCEA5u);
        voice_pitch(mem_r8(0x800BCEA2u), pitch_add(mem_r16s(d + 8), ((s16)((mem_r32s(in) - 147456) >> 7))));
        voice_volume(mem_r8(0x800BCEA2u), mem_r16(d + 4) - 4 * mem_r16(in + 10), mem_r16(d + 6) + 4 * mem_r16(in + 10));
    }
    if (mem_r8(0x800BCEA1u) != 255) {
        const u32 d = kTable + 20 * mem_r8(0x800BCEA4u);
        const s32 g1 = absv(mem_r16s(in + 12));
        voice_pitch(mem_r8(0x800BCEA1u), pitch_add(mem_r16s(d + 8), ((s16)(4 * g1))));
        const s32 g2 = absv(mem_r16s(in + 12));
        const s32 alt = clampv(mem_r32s(in + 4) - 0x200000, 0, 0x400000);
        voice_volume(mem_r8(0x800BCEA1u), mem_r16(d + 4) + 8 * g2 + 4096 - (alt >> 10), mem_r16(d + 6) + 8 * g2 + 4096 - (alt >> 10));
    }
}

/* 80072114 */
void engine_sound_update(void)
{
    
    GUEST_FRAME(f, 24);
    mem_w32(K_ENGINE_SOUND + 4, mem_r32(CS() + 44));
    mem_w32(K_ENGINE_SOUND, mem_r32(P() + 72));
    mem_w16(K_ENGINE_SOUND + 8, mem_r16(mem_r32(K_CTL) + 14));
    mem_w16(K_ENGINE_SOUND + 12, mem_r16(P() + 48));
    mem_w16(K_ENGINE_SOUND + 10, mem_r16(P() + 52));
    engine_sound(K_ENGINE_SOUND);
}

/* 80082A3C */
void smoke_puff(u32 pos, u32 vel)
{
    
    GUEST_FRAME(f, 32);
    const u32 q = fx_debris();
    if (!q) return;
    const s32 r = u8of(lib_rand());
    mem_w32(q, ((u32)(((r & 3) + 9) << 16)));
    mem_w16(q + 24, 7172);
    mem_w16(q + 26, ((u32)((r & 0x3F) + 50)));
    const s32 s = lib_rand();
    const s32 vx = mem_r32s(vel), vy = mem_r32s(vel + 4), vz = mem_r32s(vel + 8);
    mem_w32(q + 4, ((u32)(mem_r32s(pos) + vx + ((u8of(s) - 128) << 8))));
    mem_w32(q + 8, ((u32)(mem_r32s(pos + 4) + vy + ((u8of(s >> 3) - 128) << 8))));
    mem_w16(q + 20, ((u32)(vz >> 10)));
    mem_w16(q + 22, 138);
    mem_w16(q + 16, ((u32)(vx >> 10)));
    mem_w16(q + 18, ((u32)((vy >> 10) - 144)));
    mem_w32(q + 12, ((u32)(((u8of(s >> 6) - 128) << 8) + mem_r32s(pos + 8) + vz)));
}

/* 80082BAC */
void smoke_trail(u32 pos, u32 vel, u32 to, u32 b)
{
    
    GUEST_FRAME(f, 40);
    const u32 p = FRAME_AT(f, 0x10);
    for (u32 k = 0; k < 12; k += 4) {
        const s32 a = mem_r32s(pos + k);
        mem_w32(p + k, ((u32)(a + ((mem_r32s(to + k) - a) >> 2))));
    }
    smoke_trail_puff(p, vel, b);
}

/* 80082B54 */
void smoke_trail_puff(u32 pos, u32 vel, u32 b)
{
    
    GUEST_FRAME(f, 32);
    mem_w8(record_motion(4, 7, pos, vel) + 2, b);
    smoke_puff(pos, vel);
}

/* 80081F94 */
void player_explosion(u32 pos, u32 vel)
{
    
    GUEST_FRAME(f, 32);
    record_motion(4, 3, pos, vel);
    player_explosion_fx(pos, vel);
}

/* 80081D4C */
void player_explosion_fx(u32 pos, u32 vel)
{
    
    GUEST_FRAME(g2, 56);
    const s32 x = mem_r32s(pos), y = mem_r32s(pos + 4), z = mem_r32s(pos + 8);
    if (mem_r32(mem_r32(G_WORLD)) & 0x100u) {
        fx_80089504(x, y, z);
        return;
    }
    { const u32 p = fx_flashes(); if (p) {
        mem_w32(p, 0xFFFFF);
        mem_w32(p + 4, ((u32)(x)));
        mem_w32(p + 8, ((u32)(y)));
        mem_w32(p + 12, ((u32)(z)));
        mem_w16(p + 22, 0);
        mem_w32(p + 24, 26214656);
    } }
    { const u32 q = fx_light(); if (q) {
        mem_w32(q, 786432);
        mem_w32(q + 4, ((u32)(x)));
        mem_w32(q + 8, ((u32)(y)));
        mem_w32(q + 12, ((u32)(z)));
        mem_w32(q + 20, 45875200);
    } }
    const s32 dy = (0 - mem_r32s(vel + 4)) >> 12, dz = (0 - mem_r32s(vel + 8)) >> 12, dx = (0 - mem_r32s(vel)) >> 12;
    for (s32 k = 0; k < 20; ++k) {
        const u32 d = fx_debris();
        if (!d) break;
        mem_w16(d, 0);
        mem_w16(d + 2, ((u32)(k + 20)));
        const s32 r = lib_rand();
        const s32 r2 = mix(r);
        mem_w16(d + 16, ((u32)(dx + 2 * (u8of(r2) - 128))));
        mem_w16(d + 18, ((u32)(dy + ((r2 >> 2) & 0x1FE) - 288)));
        mem_w16(d + 20, ((u32)(dz + 2 * (u8of(r2 >> 6) - 128))));
        mem_w32(d + 4, ((u32)(x + ((u8of(r) - 128) << 8))));
        mem_w32(d + 8, ((u32)(y + ((u8of(r >> 3) - 128) << 8))));
        mem_w32(d + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 8))));
        if (k >= 6) {
            mem_w16(d + 22, 392);
            mem_w16(d + 24, 0);
            mem_w16(d + 26, ((u32)((k >> 1) + 18)));
        } else {
            mem_w16(d + 22, 138);
            mem_w16(d + 24, 6148);
            mem_w16(d + 26, ((u32)((dx & 0x3F) + 600)));
        }
    }
}

/* 80081FDC */
void wreck_flames(u32 pos, u32 vel, u32 tick)
{
    
    GUEST_FRAME(f, 56);
    const s32 vx = mem_r32s(vel), vy = mem_r32s(vel + 4), vz = mem_r32s(vel + 8);
    const s32 x = mem_r32s(pos) + vx + ((lib_rand() & 0x3F) << 11);
    const s32 y = mem_r32s(pos + 4) + vy + ((lib_rand() & 0x3F) << 11);
    const s32 z = mem_r32s(pos + 8) + vz + ((lib_rand() & 0x3F) << 11);
    const s32 lo = lib_rand();
    const s32 r = lo | (lib_rand() << 15);
    if (!(tick & 7u)) {
        { const u32 p = fx_flashes(); if (p) {
            mem_w32(p, 917504);
            mem_w16(p + 24, 256);
            mem_w32(p + 4, ((u32)(x)));
            mem_w32(p + 8, ((u32)(y)));
            mem_w32(p + 12, ((u32)(z)));
            mem_w16(p + 22, 0);
            mem_w16(p + 26, ((u32)((r & 0x3F) + 58)));
        } }
    }
    { const u32 q = fx_flashes(); if (q) {
        mem_w32(q, 0x100000);
        mem_w16(q + 24, 528);
        mem_w32(q + 4, ((u32)(x)));
        mem_w32(q + 8, ((u32)(y)));
        mem_w32(q + 12, ((u32)(z)));
        mem_w16(q + 22, 0);
        mem_w16(q + 26, ((u32)((r & 0x3F) + 68)));
    } }
    if (!(r & 3)) return;
    const u32 d = fx_debris();
    if (!d) return;
    mem_w32(d, 1572864);
    mem_w16(d + 16, ((u32)((vx >> 9) - 64 + (r & 0x7F))));
    mem_w16(d + 18, ((u32)((vy >> 9) + ((r >> 3) & 0x7F) - 96)));
    mem_w32(d + 4, ((u32)(x)));
    mem_w32(d + 8, ((u32)(y)));
    mem_w32(d + 12, ((u32)(z)));
    mem_w16(d + 20, ((u32)((vz >> 9) - 64 + ((r >> 6) & 0x7F))));
    if (r & 1) {
        mem_w16(d + 22, 392);
        mem_w32(d + 24, 917504);
    } else {
        mem_w16(d + 22, 139);
        mem_w16(d + 24, 5892);
        mem_w16(d + 26, ((u32)((r & 0x1F) + 60)));
    }
}

/* 800821EC */
void wreck_burn(u32 pos, u32 vel, u32 tick)
{
    
    GUEST_FRAME(f, 32);
    if (mem_r32(mem_r32(G_WORLD)) & 0x100u) {
        puff_spawn_recorded(pos, vel, 9);
        smoke(pos, vel, 0, 1);
        return;
    }
    if (tick & 1u) return;
    const u32 r = record_motion(4, 4, pos, vel);
    mem_w32(r, (mem_r32(r) & 0xFFFF01FFu) | ((tick & 0x7Fu) << 9));
    wreck_flames(pos, vel, tick);
}

/* 8008276C */
void wreck_scatter(u32 pos, u32 kind)
{
    
    GUEST_FRAME(f, 32);
    if (mem_r32(mem_r32(G_WORLD)) & 0x100u) return;
    const u32 r0 = record_effect(2, pos);
    mem_w32(r0 + 4, (mem_r32(r0 + 4) & 0xFFFFF0FFu) | ((kind & 0xFu) << 8));
    wreck_scatter_fx(pos, kind);
}

/* 80082594 */
void wreck_scatter_fx(u32 pos, u32 kind)
{
    
    GUEST_FRAME(g2, 40);
    const s32 x = mem_r32s(pos) + (((lib_rand() & 0x3F) - 32) << 12);
    const s32 y = mem_r32s(pos + 4) + (((lib_rand() & 0x3F) - 32) << 12);
    const s32 z = mem_r32s(pos + 8) + (((lib_rand() & 0x3F) - 32) << 12);
    const s32 r = lib_rand();
    if (kind & 1u) {
        { const u32 p = fx_flashes(); if (p) {
            mem_w32(p, 8519680);
            mem_w16(p + 16, ((u32)(r & 0x3F)));
            mem_w16(p + 18, ((u32)(-112)));
            mem_w16(p + 20, ((u32)((r >> 6) & 0x3F)));
            mem_w16(p + 22, 128);
            mem_w16(p + 24, 528);
            mem_w32(p + 4, ((u32)(x)));
            mem_w32(p + 8, ((u32)(y)));
            mem_w32(p + 12, ((u32)(z)));
            mem_w16(p + 26, ((u32)(((r >> 3) & 0x3F) + 78)));
        } }
    } else { const u32 p = fx_flashes(); if (p) {
        mem_w32(p, 720892);
        mem_w16(p + 24, 256);
        mem_w32(p + 4, ((u32)(x)));
        mem_w32(p + 8, ((u32)(y)));
        mem_w32(p + 12, ((u32)(z)));
        mem_w16(p + 22, 0);
        mem_w16(p + 26, ((u32)((r & 0x3F) + 48)));
    } }
    if (!(kind & 1u) || !(r & 1)) return;
    const u32 d = fx_debris();
    if (!d) return;
    mem_w16(d, 10);
    mem_w16(d + 2, ((u32)((r & 0x1F) + 40)));
    mem_w16(d + 16, ((u32)(r & 0x3F)));
    mem_w16(d + 18, ((u32)(-112)));
    mem_w16(d + 20, ((u32)((r >> 6) & 0x3F)));
    mem_w16(d + 22, 128);
    mem_w16(d + 24, 5636);
    mem_w32(d + 4, ((u32)(x)));
    mem_w32(d + 8, ((u32)(y)));
    mem_w32(d + 12, ((u32)(z)));
    mem_w16(d + 26, ((u32)(((r >> 3) & 0x3F) + 100)));
}

/* 800711FC */
s32 ground_height(u32 pos, u32 nrm, u32 flags)
{
    
    GUEST_FRAME(f, 80);
    s32 cell(s32 v) {
        s32 c = (v >> 23) + 128;
        if (c < 0) c &= 7;
        if (c >= 256) c = (c & 7) + 248;
        return c;
    }
    const s32 cx = cell(mem_r32s(pos)), cz = cell(mem_r32s(pos + 8));
    void flat(void) {
        if (nrm) {
            mem_w16(nrm, 0);
            mem_w16(nrm + 2, 0xF000);
            mem_w16(nrm + 4, 0);
        }
    }
    if (!(mem_r16(2u * ((u32)(cx + (cz << 8))) + mem_r32(mem_r32(G_WORLD) + 584)) & 0x1FFu)) {
        flat();
        if (flags) mem_w32(flags, 1);
        return 0;
    }
    const u32 a = FRAME_AT(f, 0x10), b = FRAME_AT(f, 0x20), out = FRAME_AT(f, 0x30);
    const s32 top = mem_r32s(pos + 4) > -12288000 ? mem_r32s(pos + 4) : -12288000;
    mem_w32(a, mem_r32(pos));
    mem_w32(a + 4, ((u32)(top)));
    mem_w32(a + 8, mem_r32(pos + 8));
    mem_w32(b + 4, 0);
    mem_w32(b, mem_r32(pos));
    mem_w32(b + 8, mem_r32(pos + 8));
    if (ray_cell(a, b, out, G_SCRATCH) == 0x7FFFFFFF) {
        flat();
        if (flags) mem_w32(flags, 0);
        return 0;
    }
    if (nrm) {
        const u32 n = mem_r32(K_HIT_NORMAL);
        mem_w16(nrm, mem_r16(n));
        mem_w16(nrm + 2, mem_r16(n + 2));
        mem_w16(nrm + 4, mem_r16(n + 4));
    }
    if (flags) mem_w32(flags, mem_r32(K_HIT_FLAGS));
    return mem_r32s(out + 4);
}

/* 80070A34 */
void apply_velocity(u32 e)
{
    
    if (mem_r32s(e + 84) >= 0) return;
    const u32 vy = mem_r32(e + 60), vz = mem_r32(e + 64);
    mem_w32(e + 8, mem_r32(e + 8) + mem_r32(e + 56));
    mem_w32(e + 12, mem_r32(e + 12) + vy);
    mem_w32(e + 16, mem_r32(e + 16) + vz);
}

/* 80070CF4 */
void collide_world(u32 e, u32 st)
{
    
    GUEST_FRAME(f, 72);
    const u32 w = mem_r32(G_WORLD);
    s32 x = mem_r32s(e + 56) + mem_r32s(e + 8), y = mem_r32s(e + 60) + mem_r32s(e + 12), z = mem_r32s(e + 64) + mem_r32s(e + 16);
    u32 side = 0, surface = 0;
    if (x < mem_r32s(w + 672) + 132) { surface = 4; side = 1; x = mem_r32s(w + 672) + 132; }
    if (mem_r32s(w + 676) - 132 < x) { surface = 4; side = 2; x = mem_r32s(w + 676) - 132; }
    if (y < mem_r32s(w + 680) + 132) { surface = 3; side = 3; y = mem_r32s(w + 680) + 132; }
    if (mem_r32s(w + 684) - 132 < y) { surface = 1; side = 4; y = mem_r32s(w + 684) - 132; }
    if (z < mem_r32s(w + 688) + 132) { surface = 4; side = 5; z = mem_r32s(w + 688) + 132; }
    if (mem_r32s(w + 692) - 132 < z) { surface = 4; side = 6; z = mem_r32s(w + 692) - 132; }
    if (side) {
        const u32 n = K_SIDE_NORMALS + 8 * side;
        mem_w32(e + 8, ((u32)(x)));
        mem_w32(e + 12, ((u32)(y)));
        mem_w32(e + 16, ((u32)(z)));
        mem_w16(st + 20, mem_r16(n));
        mem_w16(st + 22, mem_r16(n + 2));
        const u32 nz = mem_r16(n + 4);
        const u32 fl = mem_r32(st + 16);
        mem_w32(K_HIT_FLAGS, surface);
        mem_w32(st + 44, surface);
        mem_w32(st + 16, fl | 2u);
        mem_w16(st + 24, nz);
    }
    if (mem_r32s(e + 12) < -12288000) return;
    const u32 grid = mem_r32(w + 584);
    const u32 next = FRAME_AT(f, 0x10), alt = FRAME_AT(f, 0x20);
    const s32 nx = mem_r32s(e + 8) + mem_r32s(e + 56);
    const s32 ny = mem_r32s(e + 12) + mem_r32s(e + 60);
    const s32 nz = mem_r32s(e + 16) + mem_r32s(e + 64);
    mem_w32(next, ((u32)(nx)));
    mem_w32(next + 4, ((u32)(ny)));
    mem_w32(next + 8, ((u32)(nz)));
    s32 cell(s32 v) {
        s32 c = (v >> 23) + 128;
        if (c < 0) c &= 7;
        if (c >= 256) c = (c & 7) + 248;
        return c;
    }
    const s32 c0 = cell(mem_r32s(e + 8)) + (cell(mem_r32s(e + 16)) << 8);
    const s32 c1 = cell(nx) + (cell(nz) << 8);
    const u32 tile = mem_r16(2u * ((u32)(c0)) + grid) & 0x1FFu;
    if (!tile) return;
    const u32 tp = mem_r32(4 * tile + mem_r32(w + 588));
    const s32 top = mem_r16s(tp + 22);
    const s32 ny12 = ny >> 12;
    if (!((mem_r32s(e + 12) >> 12) + 132 >= top || ny12 + 132 >= top || c0 != c1)) return;
    const s32 r = c0 == c1 ? ray_cell(e + 8, next, st + 28, G_SCRATCH) : terrain_raycast(e + 8, next, st + 28, G_SCRATCH);
    void take_hit(u32 bit) {
        const u32 n = mem_r32(K_HIT_NORMAL);
        const u32 hf = mem_r32(K_HIT_FLAGS);
        mem_w16(st + 20, mem_r16(n));
        mem_w16(st + 22, mem_r16(n + 2));
        const u32 nz2 = mem_r16(n + 4);
        const u32 fl = mem_r32(st + 16);
        mem_w32(st + 44, hf);
        mem_w32(st + 16, fl | bit);
        mem_w16(st + 24, nz2);
    }
    if (r != 0x7FFFFFFF) take_hit(1);
    if (mem_r16s(tp + 22) < ny12 + 99) {
        const s32 vy = mem_r32s(e + 60);
        mem_w32(next, mem_r32(e + 8));
        mem_w32(next + 4, ((u32)(mem_r32s(e + 12) + vy + 278528)));
        mem_w32(next + 8, mem_r32(e + 16));
        mem_w32(alt, mem_r32(e + 8));
        mem_w32(alt + 4, ((u32)(mem_r32s(e + 12) + vy - 278528)));
        mem_w32(alt + 8, mem_r32(e + 16));
        const bool down = vy <= 0;
        if (ray_cell(down ? next : alt, down ? alt : next, st + 28, G_SCRATCH) != 0x7FFFFFFF) {
            take_hit(2);
            mem_w32(e + 12, ((u32)(mem_r32s(st + 32) + (down ? 270336 : -270336))));
        }
    }
    const s32 floor = mem_r16s(tp + 20);
    if (floor < ny12 - 60) {
        mem_w32(e + 12, ((u32)((floor - 60) << 12)));
        const u32 fl = mem_r32(st + 16);
        mem_w16(st + 20, 0);
        mem_w16(st + 22, 0xF000);
        mem_w16(st + 24, 0);
        mem_w32(st + 16, fl | 4u);
        mem_w32(st + 28, mem_r32(e + 8));
        mem_w32(st + 32, mem_r32(e + 12));
        mem_w32(st + 44, 0);
        mem_w32(st + 36, mem_r32(e + 16));
    }
}

/* 80070A80 */
void player_hit_objects(u32 e, u32 st)
{
    
    GUEST_FRAME(f, 64);
    const s32 vx = mem_r32s(e + 56), vy = mem_r32s(e + 60), vz = mem_r32s(e + 64);
    const s32 reach = (absv(vx) + absv(vy) + absv(vz)) >> 12;
    const s32 ny = (mem_r32s(e + 12) + vy) >> 12, nx = (mem_r32s(e + 8) + vx) >> 12, nz = (mem_r32s(e + 16) + vz) >> 12;
    for (u32 k = 0; k < 64; ++k) {
        const u32 t = slot(k);
        if ((mem_r32(t) & 0x4400u) != 0x4400u) continue;
        const s32 r = mem_r16s(t + 76);
        const s32 dx = (mem_r32s(t + 8) >> 12) - nx, dy = (mem_r32s(t + 12) >> 12) - ny, dz = (mem_r32s(t + 16) >> 12) - nz;
        if (!(3 * r + reach >= absv(dx) + absv(dy) + absv(dz))) continue;
        if (!(r * r + reach * reach / 9 >= dx * dx + dy * dy + dz * dz)) continue;
        if ((mem_r32(t) & 0x1020u) == 0x1020u && !(mem_r8(t + 5) & 2u)) {
            mem_w32(FRAME_AT(f, 0x10), G_SCRATCH);
            if (model_raycast(e + 8, e + 56, t, st + 28, G_SCRATCH, ((u32)(reach))) != 0x7FFFFFFF) {
                const u32 fl = mem_r32(st + 16) | 0x20u;
                mem_w32(st + 44, mem_r32(K_HIT_FLAGS));
                mem_w32(st + 16, fl);
            }
        } else {
            mem_w32(st + 16, mem_r32(st + 16) | 0x20u);
            mem_w32(st + 28, mem_r32(e + 8));
            mem_w32(st + 32, mem_r32(e + 12));
            mem_w32(st + 44, 0);
            mem_w32(st + 36, mem_r32(e + 16));
        }
    }
}

/* 8007084C */
void player_attitude_update(u32 e, u32 st)
{
    
    GUEST_FRAME(f, 0x80);
    if ((mem_r32(e) & 0xC000u) != 0xC000u) return;
    if (mem_r32(e + 0x54) & 0x400000u) attitude_integrate(e + 0x18, e + 0x30);
    if (mem_r32(e + 0x54) & 0x100000u) {
        attitude_integrate(st + 0x40, e + 0x30);
        if (mem_r32(e + 0x54) & 0x100000u) attitude_integrate_to(e + 0x18, e + 0x30, st + 0x40);
    }
    if (mem_r32(e + 0x54) & 0x20000u) rotate_by_angles(e + 0x20, e + 0x18, e + 0x38);
    if (mem_r32(e + 0x54) & 0x10000u) rotate_by_angles(e + 0x20, st + 0x40, e + 0x38);
    if (mem_r32(e + 0x54) & 0xF80000u) {
        const u32 rt = FRAME_AT(f, 0x10), r2 = FRAME_AT(f, 0x30), v = FRAME_AT(f, 0x50), off = FRAME_AT(f, 0x60);
        mem_w32(off, mem_r32(0x800BCE0Cu));
        mem_w32(off + 4, mem_r32(0x800BCE10u));
        rot_matrix_yxz_t(e + 0x18, rt);
        rot_matrix_yxz(st + 0x40, r2);
        mul_matrix(rt, r2);
        for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(rt + 4 * r));
        gte_mtc2(0, mem_r32(off));
        gte_mtc2(1, mem_r32(off + 4));
        gte_op(0x486012);
        mem_w32(v, gte_mfc2(25));
        mem_w32(v + 4, gte_mfc2(26));
        mem_w32(v + 8, gte_mfc2(27));
        mem_w16(st + 0x38, ((u32)(ratan2(-mem_r32s(v + 4), mem_r32s(v + 8)))));
        mem_w16(st + 0x3A, ((u32)(ratan2(mem_r32s(v), mem_r32s(v + 8)))));
        mem_w16(st + 0x3C, 0);
    }
    mem_w32(e + 0x54, mem_r32(e + 0x54) & 0xFF000000u);
}

/* 800718A0 */
u32 slot_take(u32 at, s32 n, u32 value)
{
    
    u32 free = 0;
    for (s32 k = 0; k < n; ++k, ++at) {
        if (!mem_r8(at)) {
            mem_w8(at, value);
            value = 0;
            ++free;
        }
    }
    return free;
}

/* 800718E0 */
void reload_tick(void)
{
    
    for (u32 k = 0; k < 12; ++k) {
        const u32 at = P() + 88 + k;
        const u32 v = mem_r8(at);
        if (v) mem_w8(at, v - 1);
    }
    for (u32 k = 0; k < 12; ++k) {
        const u32 at = P() + 100 + k;
        const u32 v = mem_r8(at);
        if (v) mem_w8(at, v - 1);
    }
}

/* 8003A62C */
s32 special_weapon_override(void)
{
    
    if (mem_r16(mem_r32(G_SCENE) + 908) != 22) return -1;
    const u32 t = mem_r8(0x800C6D72u);
    if (t == 255) return -1;
    const u32 sf = mem_r32(G_SLOT_FLAGS + 4 * t);
    if (!(sf & 0x100u)) return -1;
    if (sf & 0x400u) return -1;
    return 11;
}

/* 80072178 */
void player_post(u32 mask)
{
    
    GUEST_FRAME(f, 40);
    const u32 e = slot(0);
    const u32 fp = mem_r32(CS());
    if (mask & 1u) {
        u32 hits = mem_r32(e + 84), ev = 0;
        if (hits & 0x3Fu) {
            mem_w32(e + 84, hits & 0xFFFFFFC0u);
            ev = 1;
            mem_w16(e + 78, mem_r16(e + 78) - mem_r16(fp + 136));
            hits = mem_r32(e + 84);
        }
        if (hits & 0x7FC0u) {
            mem_w32(e + 84, hits & 0xFFFF803Fu);
            ev |= 2u;
            mem_w16(e + 78, mem_r16(e + 78) - mem_r16(fp + 138));
        }
        const s32 hp = mem_r16s(P() + 76);
        if (hp >= 8) {
            if (hp < 1536) ev |= 8u;
        } else {
            ev |= 0x10u;
        }
        mem_w32(CS() + 36, ev);
    }
    if (mask & 4u) player_attitude_update(e, P());
    if (mem_r32(P() + 16) & 0x1000u) {
        mem_w32(P() + 16, mem_r32(P() + 16) & 0xFFFFEFFFu);
        mem_w8(e + 5, mem_r8(e + 5) | 8u);
    } else {
        mem_w8(e + 5, mem_r8(e + 5) & 0xF7u);
    }
    mem_w32(P() + 16, mem_r32(P() + 16) & ~0x20u);
    player_hit_objects(e, P());
    mem_w32(P() + 16, mem_r32(P() + 16) & 0xFFFFFFF0u);
    if (mask & 2u) collide_world(e, P());
    if (mask & 4u) apply_velocity(e);
    if (mask & 2u) {
        const s32 h = ground_height(e + 8, CS() + 48, CS() + 56);
        if ((h - mem_r32s(e + 12)) >> 12 < 66) mem_w32(P() + 16, mem_r32(P() + 16) | 8u);
        mem_w32(CS() + 40, ((u32)(h)));
        mem_w32(CS() + 44, ((u32)(h - mem_r32s(e + 12))));
    }
    if (mem_r32(P() + 16) & 0x20u) {
        const u32 p = P();
        mem_w16(e + 78, 0xFFFF);
        mem_w32(e + 56, 0);
        mem_w32(e + 60, 0);
        mem_w32(e + 64, 0);
        mem_w32(e + 8, mem_r32(p + 28));
        mem_w32(e + 12, mem_r32(p + 32));
        mem_w32(e + 16, mem_r32(p + 36));
    }
    if (mask & 2u) {
        const u32 fl = mem_r32(P() + 16);
        if (fl & 0xFu) {
            if ((fl & 1u) && (mask & 0x40u)) mem_w16(e + 78, 0xFFFF);
            if (mask & 0x10u) {
                const s32 roll = 3840 * mem_r16s(e + 28);
                mem_w16(e + 24, ((u32)(3840 * mem_r16s(e + 24) / 4096)));
                const s32 vy = mem_r32s(e + 60);
                mem_w16(e + 28, ((u32)(roll / 4096)));
                if (vy > 0) mem_w32(e + 60, 0);
                if (mask & 0x20u) {
                    const u32 sc = mem_r32(G_SCENE);
                    const s32 diff = mem_r32s(sc + 916);
                    s32 d = diff <= 0 ? 3 : 5;
                    if (diff >= 2) d = 100;
                    mem_w16(e + 78, mem_r16(e + 78) - ((u32)(d)));
                    mem_w32(CS() + 36, mem_r32(CS() + 36) | 4u);
                    if (!(mem_r32(sc + 40) & 7u)) voice_for_repeat(39);
                    smoke_trail(e + 8, e + 56, P() + 28, 0);
                }
            }
        }
    }
    if (!(mem_r32(P()) & 0x7000u)) {
        if (mem_r32(CS() + 36) & 1u) {
            hud_alert_k3();
            mem_w16(P() + 84, 1);
        }
        if (mem_r32(CS() + 36) & 2u) {
            hud_alert_k15();
            mem_w16(P() + 84, 12);
        }
        if (mem_r32(CS() + 36) & 4u) {
            hud_alert_damage();
            mem_w16(P() + 84, 1);
        }
        if (mem_r16s(P() + 76) < 1024) rumble_add(0);
        engine_sound_update();
    }
    if (mem_r16(P() + 84)) {
        mem_w16(P() + 84, mem_r16(P() + 84) - 1u);
        rumble_add(1);
    }
    if (mem_r32s(P() + 72) > 573440) {
        rumble_add(2);
        hud_alert_speed(2048);
    }
    const bool lockable = target_is_lockable();
    const u32 sc = mem_r32(G_SCENE);
    s32 gun = mem_r8(sc + 937), special, stock;
    u32 racks;
    if (lockable) {
        special = mem_r8(sc + 939);
        stock = mem_r16s(fp + 126);
        racks = P() + 100;
    } else {
        special = mem_r8(sc + 938);
        stock = mem_r16s(fp + 124);
        racks = P() + 88;
    }
    
    const s32 ov = special_weapon_override();
    if (ov >= 0) special = ov;
    if (mem_r16s(0x800B3B28u + 2u * ((u32)(special))) < stock) stock = mem_r16s(0x800B3B28u + 2u * ((u32)(special)));
    mem_w32(CS() + 4, ((u32)(stock)));
    reload_tick();
    if (mask & 8u) {
        if (mem_r16(P() + 86)) mem_w16(P() + 86, mem_r16(P() + 86) - 1u);
        mem_w32(P() + 16, mem_r32(P() + 16) & ~0x2000u);
        if (mem_r32(mem_r32(G_SCENE) + 296) & 0x800u) fire_gun(((u32)(gun)));
        mem_w32(P() + 16, mem_r32(P() + 16) & ~0x4000u);
        if (mem_r32(mem_r32(G_SCENE) + 300) & 0x1000u) fire_special(((u32)(special)), racks);
    }
    const u32 free = slot_take(racks, mem_r32s(CS() + 4), 0);
    mem_w32(CS() + 32, mem_r32(CS() + 4) - free);
}

/* 8007599C */
void place_on_deck(u32 e, u32 st, u32 where)
{
    
    GUEST_FRAME(f, 64);
    const u32 a = FRAME_AT(f, 0x10), b = FRAME_AT(f, 0x20);
    mem_w32(st + 72, 0);
    mem_w32(a, mem_r32(where));
    mem_w32(a + 4, mem_r32(where + 4) - 409600u);
    mem_w32(a + 8, mem_r32(where + 8));
    mem_w32(b, mem_r32(where));
    mem_w32(b + 4, mem_r32(where + 4) + 409600u);
    mem_w32(b + 8, mem_r32(where + 8));
    if (ray_cell(a, b, st + 28, G_SCRATCH) == 0x7FFFFFFF) {
        mem_w32(st + 28, mem_r32(where));
        mem_w32(st + 32, mem_r32(where + 4));
        mem_w32(st + 36, mem_r32(where + 8));
    } else {
        const u32 n = mem_r32(K_HIT_NORMAL);
        mem_w16(st + 20, mem_r16(n));
        mem_w16(st + 22, mem_r16(n + 2));
        const u32 nz = mem_r16(n + 4);
        mem_w32(st + 44, mem_r32(K_HIT_FLAGS));
        mem_w16(st + 24, nz);
    }
    mem_w32(e + 12, mem_r32(st + 32) - 270336u);
    mem_w32(e + 8, mem_r32(st + 28));
    const u32 z = mem_r32(st + 36);
    mem_w16(e + 24, 0);
    const u32 pz = mem_r16(e + 24);
    mem_w32(e + 16, z);
    mem_w16(e + 28, 0);
    mem_w16(e + 26, mem_r16(where + 18));
    mem_w16(st + 64, pz);
    mem_w16(st + 66, mem_r16(e + 26));
    mem_w16(st + 68, mem_r16(e + 28));
    player_view_angles(e, st);
}

/* 80075E08 */
void runway_start(u32 e, u32 st, u32 ctl, u32 surf, u32 where, u32 short_field)
{
    
    GUEST_FRAME(f, 0x68);
    place_on_deck(e, st, where);
    const u32 rot = FRAME_AT(f, 0x18), v = FRAME_AT(f, 0x10), out = FRAME_AT(f, 0x38);
    for (size_t _i1 = 0; _i1 < 6; ++_i1) { const u32 o = ((const u32[]){0x30u, 0x32u, 0x34u, 0x38u, 0x3Au, 0x3Cu})[_i1]; mem_w16(st + o, 0); }
    mem_w16(st + 0x4C, 0x1000);
    for (size_t _i2 = 0; _i2 < 5; ++_i2) { const u32 o = ((const u32[]){4u, 6u, 8u, 0xAu, 0xCu})[_i2]; mem_w16(ctl + o, 0); }
    mem_w16(ctl + 0xE, 0x1000);
    mem_w16(surf + 6, 0x1000);
    for (size_t _i3 = 0; _i3 < 4; ++_i3) { const u32 o = ((const u32[]){0u, 2u, 4u, 8u})[_i3]; mem_w16(surf + o, 0); }
    mem_w32(st + 0x48, 0x20000);
    mem_w32(st + 0xC, 0);
    mem_w16(v, 0);
    mem_w16(v + 2, 0);
    mem_w16(v + 4, 0x1000);
    rot_matrix_yxz(e + 0x18, rot);
    for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(rot + 4 * r));
    void turn(void) {
        gte_mtc2(0, mem_r32(v));
        gte_mtc2(1, mem_r32(v + 4));
        gte_op(0x486012);
        mem_w32(out, gte_mfc2(25));
        mem_w32(out + 4, gte_mfc2(26));
        mem_w32(out + 8, gte_mfc2(27));
    }
    turn();
    for (u32 k = 0; k < 12; k += 4) mem_w32(out + k, mem_r32(out + k) << 5);
    mem_w32(e + 0x38, mem_r32(out));
    mem_w32(e + 0x3C, mem_r32(out + 4));
    mem_w32(e + 0x40, mem_r32(out + 8));
    mem_w16(v + 2, short_field ? 0xF830u : 0xF254u);
    mem_w16(v, 0);
    mem_w16(v + 4, short_field ? 0x1388u : 0x32C8u);
    turn();
    for (u32 k = 0; k < 12; k += 4) mem_w32(out + k, mem_r32(out + k) << 12);
    mem_w32(e + 8, mem_r32(e + 8) + mem_r32(out));
    mem_w32(e + 12, mem_r32(e + 12) + mem_r32(out + 4));
    mem_w32(e + 16, mem_r32(e + 16) + mem_r32(out + 8));
    player_view_angles(e, st);
}

/* 80075B04 */
bool catapult(u32 e, u32 st, u32 ctl, u32 surf, u32 where, u32 strong)
{
    
    GUEST_FRAME(f, 0x68);
    const s32 phase = mem_r32s(st + 8);
    if (phase == 3) return true;
    if (phase == 0) {
        place_on_deck(e, st, where);
        mem_w32(st + 0x48, 0);
        mem_w32(e + 0x38, 0);
        mem_w32(e + 0x3C, 0);
        mem_w32(e + 0x40, 0);
        for (size_t _i4 = 0; _i4 < 7; ++_i4) { const u32 o = ((const u32[]){0x30u, 0x32u, 0x34u, 0x38u, 0x3Au, 0x3Cu, 0x4Cu})[_i4]; mem_w16(st + o, 0); }
        for (size_t _i5 = 0; _i5 < 5; ++_i5) { const u32 o = ((const u32[]){4u, 6u, 8u, 0xAu, 0xCu})[_i5]; mem_w16(ctl + o, 0); }
        mem_w16(ctl + 0xE, 0xF000);
        mem_w16(surf, 0);
        mem_w16(surf + 2, 0);
        mem_w16(surf + 4, 0);
        mem_w16(surf + 6, 0xF000);
        mem_w16(surf + 8, 0);
        mem_w32(st + 0xC, 0);
        mem_w32(st + 8, 1);
    } else if (phase == 1) {
        const s32 thr = ((s32)(wrap_div(mem_r32s(st + 0xC) << 13, 90).lo)) - 0x1000;
        mem_w16(ctl + 0xE, ((u32)(thr)));
        if (((s16)(thr)) >= 0x1001) mem_w16(ctl + 0xE, 0x1000);
        mem_w16(surf + 6, mem_r16(ctl + 0xE));
        mem_w32(st + 0xC, mem_r32(st + 0xC) + 1);
        if (mem_r32s(st + 0xC) >= 91) {
            mem_w32(st + 8, 2);
            mem_w32(st + 0xC, 0);
            const s32 v = mem_r16s(P() + 0x52);
            if (v >= 0) voice_release(((u32)(v)));
            mem_w16(P() + 0x52, sound_play(0x5C));
        }
    } else if (phase == 2) {
        const u32 push = strong ? 0x30Cu : 0x11Cu;
        const u32 rot = FRAME_AT(f, 0x18), v = FRAME_AT(f, 0x10), out = FRAME_AT(f, 0x38);
        mem_w32(st + 0x48, mem_r32(st + 0x48) + push);
        mem_w16(v, 0);
        mem_w16(v + 2, 0);
        mem_w16(v + 4, push);
        rot_matrix_yxz(e + 0x18, rot);
        for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(rot + 4 * r));
        gte_mtc2(0, mem_r32(v));
        gte_mtc2(1, mem_r32(v + 4));
        gte_op(0x486012);
        mem_w32(out, gte_mfc2(25));
        mem_w32(out + 4, gte_mfc2(26));
        mem_w32(out + 8, gte_mfc2(27));
        mem_w32(e + 0x38, mem_r32(e + 0x38) + mem_r32(out));
        mem_w32(e + 0x3C, mem_r32(e + 0x3C) + mem_r32(out + 4));
        mem_w32(e + 0x40, mem_r32(e + 0x40) + mem_r32(out + 8));
        mem_w32(e + 8, mem_r32(e + 8) + mem_r32(e + 0x38));
        mem_w32(e + 12, mem_r32(e + 12) + mem_r32(e + 0x3C));
        mem_w32(e + 16, mem_r32(e + 16) + mem_r32(e + 0x40));
        if (0xF000 < mem_r32s(st + 0x48)) {
            mem_w32(st + 8, 3);
            mem_w32(st + 0xC, 0);
            const s32 vv = mem_r16s(P() + 0x52);
            if (vv >= 0) voice_release(((u32)(vv)));
        }
    }
    player_view_angles(e, st);
    return false;
}

/* 80074BA8 */
bool carrier_launch(u32 e, u32 st, u32 surf, u32 c)
{
    
    GUEST_FRAME(f, 48);
    mem_w16(surf, 0);
    mem_w16(surf + 2, 0);
    mem_w16(surf + 4, 0);
    mem_w16(surf + 6, 2048);
    mem_w16(surf + 8, 0);
    mem_w16(surf + 10, 0);
    mem_w32(surf + 12, 0);
    const s32 phase = mem_r32s(st + 8);
    if (phase == 1) {
        mem_w32(st + 12, mem_r32(st + 12) + 1);
        if (mem_r32s(st + 12) >= 31) {
            mem_w32(st + 12, 0);
            mem_w32(st + 8, 2);
        }
    } else if (phase == 0) {
        const s32 dy = mem_r32(K_CARRIER_KIND) ? -2990080 : -3399680;
        const u32 h = mem_r16(c + 18);
        const s32 sn = mem_r16s(G_SIN_COS + 2 * (h & 0x3FFFu)) >> 2;
        const s32 cs = mem_r16s(G_SIN_COS + 0x2000 + 2 * (h & 0x3FFFu)) >> 2;
        mem_w32(e + 8, ((u32)(-1920 * sn + mem_r32s(c))));
        mem_w32(e + 12, ((u32)(dy + mem_r32s(c + 4))));
        mem_w32(e + 16, ((u32)(-1920 * cs + mem_r32s(c + 8))));
        mem_w32(e + 60, ((u32)((-65536 * rsin(-318)) >> 12)));
        mem_w16(e + 24, ((u32)(-273)));
        mem_w32(e + 56, ((u32)(16 * sn)));
        mem_w32(e + 64, ((u32)(16 * cs)));
        mem_w16(e + 26, h);
        mem_w16(e + 28, 0);
        mem_w32(st + 72, 0x10000);
        mem_w32(st + 12, 0);
        mem_w32(st + 8, 1);
    } else if (phase == 2) {
        const s32 t = mem_r32s(st + 12);
        const s32 k = t >= 76 ? 4096 : (t << 12) / 75;
        const s32 v = (rsin((k >> 1) + 1024) >> 1) + 2048;
        const s32 pitch = -409 * v;
        const s32 s = rsin(-182 * v / 4096 - 136);
        mem_w16(e + 24, ((u32)(pitch / 4096 + 136)));
        mem_w32(e + 60, ((u32)((-65536 * s) >> 12)));
        const s32 t2 = mem_r32s(st + 12);
        if (!(t2 < 121) || (mem_r32(st + 16) & 9u)) return true;
        mem_w32(st + 12, ((u32)(t2 + 1)));
    }
    vec_to_angles(e + 56, st + 64);
    player_view_angles(e, st);
    return false;
}

/* 80074878 */
void landing_roll(u32 e, u32 st, u32 hard)
{
    
    GUEST_FRAME(f, 48);
    s32 vy = mem_r32s(e + 60);
    const s32 k = hard ? 3936 : 4084;
    const s32 vx = mem_r32s(e + 56) * k, vz = mem_r32s(e + 64) * k;
    if (!(mem_r32(st + 16) & 0xFu)) {
        vy += 669;
    } else {
        s32 decay = 3840;
        s32 sink = 1024;
        if (vy < 1025) sink = vy;
        if (sink < 0) sink = 0;
        const s32 roll = mem_r16s(e + 28);
        if (absv(roll) < 1536) decay = (sink >> 3) + 3776;
        mem_w16(e + 28, ((u32)(roll * decay / 4096)));
        const s32 pitch = mem_r16s(e + 24);
        if (!mem_r32(st + 8)) {
            if (pitch >= 0) {
                if (pitch < 182) {
                    mem_w32(st + 8, 3);
                    mem_w32(st + 12, ((u32)((pitch << 10) / 182 + 4096)));
                } else {
                    mem_w32(st + 8, 2);
                }
            } else {
                mem_w32(st + 8, 1);
            }
        }
        const s32 ph = mem_r32s(st + 8);
        if (ph == 2) {
            s32 d = q12((pitch - 182) * 2 * sink);
            if (d < 8) d = 8;
            mem_w16(e + 24, mem_r16(e + 24) - ((u32)(d)));
            if (pitch < 183) {
                mem_w16(e + 24, 182);
                mem_w32(st + 12, 5120);
                mem_w32(st + 8, 3);
            }
        } else if (ph == 1) {
            s32 d = (182 - pitch) / 2;
            if (d < 2) d = 2;
            mem_w16(e + 24, mem_r16(e + 24) + ((u32)(d)));
            if (pitch >= 182) {
                mem_w16(e + 24, 182);
                mem_w32(st + 12, 5120);
                mem_w32(st + 8, 3);
            }
        } else if (ph == 3) {
            const s32 t = mem_r32s(st + 12);
            const s32 w = t >= 4097 ? 4096 : t >= 0 ? t : 0;
            const s32 s = q12(182 * rsin(t));
            mem_w16(e + 24, ((u32)(q12(s * w))));
            mem_w32(st + 12, ((u32)(mem_r32s(st + 12) - (hard ? 128 : 64))));
            if (mem_r32s(st + 12) < -512) {
                view_landing(1);
                mem_w32(st + 8, 4);
            }
        }
    }
    mem_w32(e + 56, ((u32)(vx / 4096)));
    mem_w32(e + 60, ((u32)(vy)));
    mem_w32(e + 64, ((u32)(vz / 4096)));
    player_view_angles(e, st);
}

/* 80074E64 */
void formation_hold(u32 e, u32 st, u32 surf, u32 tanker)
{
    
    GUEST_FRAME(f, 0x68);
    mem_w16(surf, 0);
    mem_w16(surf + 2, 0);
    mem_w16(surf + 4, 0);
    mem_w16(surf + 6, 0x800);
    mem_w16(surf + 8, 0);
    mem_w16(surf + 0xA, 0);
    mem_w32(surf + 0xC, 0);
    const u32 t = slot(mem_r32(tanker));
    const u32 rot = FRAME_AT(f, 0x28), v = FRAME_AT(f, 0x20), out = FRAME_AT(f, 0x10);
    rot_matrix_yxz(t + 0x18, rot);
    mem_w16(v, ((u32)(mem_r32s(tanker + 4) >> 6)));
    mem_w16(v + 2, ((u32)(mem_r32s(tanker + 8) >> 6)));
    mem_w16(v + 4, ((u32)((mem_r32s(tanker + 12) - 0x64000) >> 6)));
    for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(rot + 4 * r));
    void turn(void) {
        gte_mtc2(0, mem_r32(v));
        gte_mtc2(1, mem_r32(v + 4));
        gte_op(0x486012);
        mem_w32(out, gte_mfc2(25));
        mem_w32(out + 4, gte_mfc2(26));
        mem_w32(out + 8, gte_mfc2(27));
    }
    turn();
    mem_w32(e + 8, mem_r32(t + 8) + (mem_r32(out) << 6));
    mem_w32(e + 12, mem_r32(t + 12) + (mem_r32(out + 4) << 6));
    mem_w32(e + 16, mem_r32(t + 16) + (mem_r32(out + 8) << 6));
    const u32 t2 = slot(mem_r32(tanker));
    const s32 s = length3(mem_r32s(t2 + 0x38) >> 6, mem_r32s(t2 + 0x3C) >> 6, mem_r32s(t2 + 0x40) >> 6);
    const s32 sp6 = s << 6;
    mem_w16(v, 0);
    mem_w16(v + 2, 0);
    mem_w16(v + 4, ((u32)(sp6 >> 5)));
    mem_w32(st + 0x48, ((u32)(sp6)));
    turn();
    mem_w32(e + 0x38, mem_r32(out) << 5);
    mem_w32(e + 0x3C, mem_r32(out + 4) << 5);
    mem_w32(e + 0x40, mem_r32(out + 8) << 5);
    mem_w16(e + 0x18, mem_r16(t + 0x18));
    mem_w16(e + 0x1A, mem_r16(t + 0x1A));
    mem_w16(e + 0x1C, mem_r16(t + 0x1C));
}

/* 80075084 */
bool refuel(u32 e, u32 st, u32 rel, u32 tvel)
{
    
    GUEST_FRAME(f, 32);
    const s32 ox = clampv(mem_r32s(rel) >> 5, -4096, 4096);
    const s32 oy = clampv(mem_r32s(rel + 4) >> 5, -4096, 4096);
    const s32 oz = clampv(mem_r32s(rel + 8) >> 5, -4096, 4096);
    s32 nudge(u32 at) {
        const s32 v = mem_r16s(at);
        s32 d = (0 - v) >> 6;
        if (!d) {
            if (v > 0) d = -1;
            if (!d) d = v < 0 ? 1 : 0;
        }
        return d;
    }
    const s32 dp = nudge(rel + 16), dh = nudge(rel + 18), dr = nudge(rel + 20);
    const u32 roll = mem_r16(e + 28);
    mem_w16(e + 24, mem_r16(e + 24) + ((u32)(dp)));
    const u32 head = mem_r16(e + 26);
    mem_w16(e + 28, roll + ((u32)(dr)));
    mem_w16(e + 26, head + ((u32)(dh)));
    const s32 phase = mem_r32s(st + 8);
    if (phase == 0) {
        for (u32 k = 0; k < 12; k += 4) {
            const s32 t = mem_r32s(tvel + k);
            s32 v = mem_r32s(e + 56 + k);
            if (v < t) {
                mem_w32(e + 56 + k, ((u32)(v + 256)));
                v = mem_r32s(e + 56 + k);
            }
            if (t < v) mem_w32(e + 56 + k, ((u32)(v - 256)));
        }
        bool close = true;
        for (u32 k = 0; k < 12 && close; k += 4) {
            const s32 d = mem_r32s(e + 56 + k) - mem_r32s(tvel + k);
            close = d < 0 ? -d < 256 : d < 256;
        }
        if (close) {
            mem_w32(st + 8, 1);
            mem_w32(st + 12, 0);
        }
    } else if (phase == 1) {
        mem_w32(e + 56, ((u32)(mem_r32s(tvel) - ox)));
        mem_w32(e + 60, ((u32)(mem_r32s(tvel + 4) - oy)));
        mem_w32(e + 64, ((u32)(mem_r32s(tvel + 8) - oz)));
        if (absv(ox) + absv(oy) + absv(oz) < 12288) {
            if (mem_r32s(st + 12) == 150) sound_play(mem_r32(K_CARRIER_KIND) == 2 ? 94u : 95u);
            const s32 c = mem_r32s(st + 12) + 1;
            mem_w32(st + 12, ((u32)(c)));
            if (c >= 301) return true;
        }
    }
    player_view_angles(e, st);
    return false;
}

/* 8007601C */
void ending_climb(u32 e, u32 st)
{
    
    GUEST_FRAME(f, 48);
    const s32 phase = mem_r32s(st + 8);
    if (phase == 0) {
        if (mem_r32(st + 4) != 0x4000000) return;
        mem_w32(st + 8, 1);
        mem_w32(st + 12, 0);
        mem_w16(st + 78, 0);
        mem_w16(st + 80, 0);
        mem_w32(st, 16);
        return;
    }
    if (phase != 1) return;
    s32 t = mem_r32s(st + 12);
    if (t >= 301) t = 300;
    const s32 lift = 5120 * t;
    const s32 left = t - 300;
    const s32 vy = mem_r32s(e + 60) * left, vz = mem_r32s(e + 64) * left;
    const s32 climb = (lift / 300) << 6;
    const s32 y = mem_r32s(e + 12);
    mem_w32(e + 60, ((u32)(vy / 300)));
    mem_w32(e + 64, ((u32)(vz / 300)));
    if (y > 245759999) {
        mem_w32(e + 12, 245760000);
    } else {
        mem_w32(e + 12, ((u32)(y + (climb >> 1))));
        mem_w32(e + 16, mem_r32(e + 16) + ((u32)((lift / 300) << 7)));
    }
    const u32 save = FRAME_AT(f, 0x10);
    for (u32 k = 0; k < 16; k += 4) mem_w32(save + k, mem_r32(e + 56 + k));
    mem_w32(e + 60, ((u32)(climb)));
    player_view_angles(e, st);
    mem_w32(st + 72, ((u32)(length3((0 - mem_r32s(e + 56)) >> 6, (0 - mem_r32s(e + 60)) >> 6, (0 - mem_r32s(e + 64)) >> 6) << 6)));
    for (u32 k = 0; k < 16; k += 4) mem_w32(e + 56 + k, mem_r32(save + k));
    mem_w32(st + 12, mem_r32(st + 12) + 1);
    if (mem_r32s(e + 12) <= 0) return;
    const s16 c = ((s16)(mem_r16(st + 78) + 1u));
    mem_w16(st + 78, ((u32)(c)));
    if (c >= 301 && mem_r32(st + 4) == 0x4000000) {
        mem_w16(e + 78, 0xFFFF);
        return;
    }
    if (mem_r16s(st + 78) >= 31 && mem_r32(st + 4) == 0x8000000) mem_w32(st, mem_r32(st) | 0x200u);
}

/* 80074560 */
void shot_down(u32 e, u32 st)
{
    
    GUEST_FRAME(f, 40);
    const s32 phase = mem_r32s(st + 8);
    if (phase == 1 || phase == 2) {
        if (!(mem_r32(st + 16) & 0xFu)) mem_w32(e + 60, mem_r32(e + 60) + ((u32)(669 * (mem_r32s(st + 12) >> 5))));
        const s32 pitch = mem_r16s(e + 24);
        if (phase == 1) {
            mem_w16(e + 24, ((u32)(pitch + q12(30 * (-4096 - pitch)))));
            s32 r = mem_r16s(st + 52) + mem_r16s(st + 52) / 8;
            r = clampv(r, -512, 512);
            mem_w16(st + 52, ((u32)(r)));
            mem_w16(e + 28, mem_r16(e + 28) + ((u32)(r)));
        } else {
            mem_w16(e + 24, ((u32)(pitch + q12(15 * (-4096 - pitch)))));
            const u32 at = (mem_r32(st + 12) << 9) & 0x7E00u;
            mem_w16(e + 28, mem_r16(e + 28) + ((u32)(mem_r16s(G_SIN_COS + at) >> 6)));
        }
    } else if (phase == 16) {
        wreck_scatter(e + 8, mem_r32(st + 12));
        mem_w32(e, mem_r32(e) & ~0x10000u);
    } else if (phase == 0) {
        const u32 sc = mem_r32(G_SCENE);
        mem_w32(st + 12, 0);
        mem_w32(st + 8, (mem_r32(sc + 36) & 4u) ? 1u : 2u);
        const s32 r = mem_r16s(st + 52);
        if (mem_r16(st + 52)) {
            if (absv(r) < 32) mem_w16(st + 52, mem_r16(st + 52) * 4u);
        } else {
            mem_w16(st + 52, (mem_r16(sc + 36) & 0x7Fu) - 64u);
        }
        player_explosion(e + 8, e + 56);
        hud_alert_k9();
        sound_play(32);
    }
    const u32 t = mem_r32(st + 12);
    mem_w32(st + 12, t + 1);
    if (!(mem_r32(st + 8) & 3u)) return;
    wreck_burn(e + 8, e + 56, t + 1);
    hud_alert_burning();
    if (!(mem_r32(st + 16) & 0xFu)) return;
    mem_w32(st + 12, 0);
    mem_w32(st + 8, 16);
    player_explosion(e + 8, e + 56);
    hud_alert_k60();
    sound_play(34);
    mem_w32(e + 56, 0);
    mem_w32(e + 60, 0);
    mem_w32(e + 64, 0);
}

/* 800729DC */
void sim_step1(void)
{
    
    GUEST_FRAME(frame, 0x128);
    const u32 e = slot(0);
    const u32 st = P();
    const u32 fp = mem_r32(CS());
    const u32 mode = mem_r32(st + 4);
    u32 ctl(void) { return mem_r32(K_CTL); }
    u32 surf(void) { return mem_r32(K_CTL_SURF); }
    u32 stick(void) { return mem_r32(K_CTL_STICK); }
    void zero_ctl(void) {
        const u32 c = ctl();
        for (size_t _i6 = 0; _i6 < 6; ++_i6) { const u32 o = ((const u32[]){8u, 6u, 4u, 0xEu, 0xCu, 0xAu})[_i6]; mem_w16(c + o, 0); }
    }
    void clamp_roll_input(void) {
        if (mem_r32(P() + 0x10) & 0xFu) {
            const u32 c = ctl();
            if (mem_r16s(c + 8) >= 0x101) mem_w16(c + 8, 0x100);
            if (mem_r16s(mem_r32(K_CTL) + 8) < -0x100) mem_w16(mem_r32(K_CTL) + 8, 0xFF00);
        }
    }
    const u32 carrier_flag = mem_r32(K_CARRIER_KIND);
    u32 kind_ne2(void) { return mem_r32(K_CARRIER_KIND) == 2 ? 0u : 1u; }
    u32 approach(void) { return mem_r32(K_APPROACH); }
    /* Scripted flight can enter flight_model without player_controls. */
    if (mode != 1 && mode != 4 && mode != 8 && mode != 0x100 && mode != 0x4000 && mode != 0x8000)
        highg_reset();
    switch (mode) {
    case 1:
    case 4:
        player_controls(e, fp);
        scale_by_speed(mem_r32s(P() + 0x48), surf(), 0x8006E874u);
        clamp_roll_input();
        flight_model(e, ctl(), fp, P());
        player_post(mode == 1 ? 0xFFFFFFFFu : 0xFFFFFFF7u);
        break;
    case 2:
        zero_ctl();
        flight_model(e, ctl(), fp, st);
        player_post(0x47);
        break;
    case 8: {
        player_controls(e, fp);
        const u32 s0 = landing_check(e + 8, mem_r32(K_CARRIER));
        if (mem_r32(P() + 0x10) & 9u) {
            if (s0 == 0) {
                mem_w16(e + 0x4E, 0xFFFF);
            } else if (s0 == 1) {
                mem_w32(P(), mem_r32(P()) | 0x80u);
                sound_play(0x5A);
                if (mem_r32(K_CARRIER_KIND) == 1) sound_play(0x5B);
            } else {
                mem_w32(P(), mem_r32(P()) | 0x100u);
            }
            player_mode_from_carrier(mem_r32(K_CARRIER_KIND) ? 1u : 0u, 2);
            mem_w16(P() + 0x4E, 0x1E);
        }
        flight_model(e, ctl(), fp, P());
        player_post(s0 ? 0xFFFFFFE7u : 0xFFFFFFF7u);
        mem_w32(approach() + 0x34, s0);
        break;
    }
    case 0x10: {
        const bool done = carrier_launch(e, st, surf(), mem_r32(K_CARRIER));
        if (done) player_mode_from_carrier(mem_r32(K_CARRIER_KIND) ? 1u : 0u, 2);
        player_post(6);
        mem_w32(approach() + 0x34, 1);
        break;
    }
    case 0x20: {
        landing_roll(e, st, 0);
        player_post(0x46);
        const u32 s0 = e + 8;
        const u32 v = landing_check(s0, mem_r32(K_CARRIER));
        if ((mem_r32(P() + 0x10) & 9u) && !v) {
            const u32 cs = CS();
            mem_w32(cs + 0x24, mem_r32(cs + 0x24) | 4u);
            if (!(mem_r32(mem_r32(G_SCENE) + 0x28) & 7u)) voice_for_repeat(0x27);
            smoke_trail(s0, e + 0x38, P() + 0x1C, 0);
            const s16 n = ((s16)(mem_r16(P() + 0x4E) - 1u));
            mem_w16(P() + 0x4E, ((u32)(n)));
            if (!(n > 0)) mem_w16(e + 0x4E, 0xFFFF);
        }
        break;
    }
    case 0x40: {
        landing_roll(e, st, 1);
        const u32 v = landing_check(e + 8, mem_r32(K_CARRIER));
        if ((mem_r32(P() + 0x10) & 9u) && !v) mem_w16(e + 0x4E, 0xFFFF);
        player_post(6);
        break;
    }
    case 0x100: {
        player_controls(e, fp);
        flight_model(e, ctl(), fp, P());
        const bool s0 = refuel_window(e, mem_r32(K_TANKER), mem_r32(K_TANKER_TARGET), FRAME_AT(frame, 0x18));
        player_post(0xFFFFFFF7u);
        const u32 p = P();
        if (!mem_r32(p + 8)) {
            mem_w32(p + 8, 1);
            mem_w32(p + 0xC, 0);
        }
        if (s0 && mem_r32(P() + 8) == 1) mem_w32(P() + 0xC, mem_r32(P() + 0xC) + 1);
        else mem_w32(P() + 0xC, 0);
        if (0x2D < mem_r32s(P() + 0xC)) {
            mem_w32(P(), mem_r32(P()) | 0x80u);
            player_mode_from_refuel(kind_ne2(), 2);
        }
        mem_w32(approach() + 0x34, s0 ? 1u : 0u);
        break;
    }
    case 0x200:
        formation_hold(e, st, surf(), mem_r32(K_TANKER));
        player_post(4);
        player_mode_from_refuel(kind_ne2(), 2);
        break;
    case 0x400: {
        const u32 tanker = mem_r32(K_TANKER);
        const u32 t = slot(mem_r32(tanker));
        refuel_window(e, tanker, mem_r32(K_TANKER_TARGET), FRAME_AT(frame, 0x58));
        const bool done = refuel(e, P(), FRAME_AT(frame, 0x7C), t + 0x38);
        player_post(4);
        if (done) player_mode_from_refuel(kind_ne2(), 3);
        break;
    }
    case 0x800:
        mem_w32(FRAME_AT(frame, 0x10), mem_r32(K_CTL_SURF));
        controls_launch(e, st, stick(), ctl(), surf());
        flight_model(e, ctl(), fp, P());
        player_post(4);
        mem_w32(approach() + 0x34, 0);
        break;
    case 0x1000:
        player_post(4);
        break;
    case 0x2000:
        place_on_deck(e, st, mem_r32(K_CARRIER));
        scale_by_speed(mem_r32s(P() + 0x48), surf(), 0x8006E874u);
        mem_w32(CS() + 0x2C, 0);
        mem_w32(P() + 0x48, 0);
        mem_w16(ctl() + 0xE, 0xF000);
        engine_sound_update();
        break;
    case 0x4000:
    case 0x8000: {
        mem_w16(stick() + 6, 0x1000);
        const u32 strong = mem_r32(st + 4) == 0x8000 ? 1u : 0u;
        mem_w32(FRAME_AT(frame, 0x10), mem_r32(K_CARRIER));
        mem_w32(FRAME_AT(frame, 0x14), strong);
        if (!catapult(e, st, ctl(), surf(), mem_r32(K_CARRIER), strong)) {
            highg_reset();
            engine_sound_update();
            break;
        }
        player_controls(e, fp);
        scale_by_speed(mem_r32s(P() + 0x48), ctl() + 4, 0x8006E7E0u);
        scale_by_speed(mem_r32s(P() + 0x48), surf(), 0x8006E874u);
        flight_model(e, ctl(), fp, P());
        player_post(0xFFFFFFD7u);
        if (off_deck(e + 8, mem_r32(K_CARRIER))) player_mode_from_launch(strong, 2);
        break;
    }
    case 0x10000:
        mem_w32(FRAME_AT(frame, 0x10), mem_r32(K_CARRIER));
        mem_w32(FRAME_AT(frame, 0x14), 0);
        runway_start(e, st, ctl(), surf(), mem_r32(K_CARRIER), 0);
        player_mode_from_launch(0, 2);
        break;
    case 0x100000:
        shot_down(e, st);
        player_post(6);
        break;
    case 0x200000:
    case 0x400000:
        mem_w32(FRAME_AT(frame, 0x10), mode == 0x200000 ? 1u : 0u);
        controls_level(e, stick(), ctl(), surf(), mode == 0x200000 ? 1u : 0u);
        flight_model(e, ctl(), fp, P());
        player_post(0x47);
        break;
    case 0x1000000:
    case 0x2000000:
    case 0x4000000:
        controls_ground(mem_r32(G_SCENE) + 0x120, stick(), ctl(), surf());
        scale_by_speed(mem_r32s(P() + 0x48), surf(), 0x8006E874u);
        flight_simple(e, ctl(), fp, P());
        if (mode == 0x1000000) {
            player_post(0xFFFFFFADu);
            break;
        }
        if (mode == 0x4000000) ending_climb(e, P());
        player_post(0xFFFFFFA5u);
        if (mode == 0x4000000) {
            const bool on = on_deck(e + 8);
            if (mem_r32(P()) == 0x10 && on) {
                mem_w16(P() + 0x50, mem_r16(P() + 0x50) + 2u);
                if (mem_r16s(P() + 0x50) >= 0x3D) {
                    player_mode_end(1);
                    mem_w32(P(), mem_r32(P()) | 0x280u);
                }
            }
        }
        break;
    case 0x8000000: {
        mem_w16(e + 0x1A, 0);
        if (mem_r16s(e + 0x1C) < 4) mem_w16(e + 0x1C, mem_r16(e + 0x1C) + 4u);
        if (!(mem_r16s(e + 0x1C) < -3)) mem_w16(e + 0x1C, mem_r16(e + 0x1C) - 4u);
        if (mem_r32(mem_r32(G_SCENE) + 4) != 0 || absv(mem_r16s(e + 0x1C)) >= 0x223) {
            controls_hold(e, stick(), ctl(), surf());
        } else {
            const u32 c = ctl(), s = stick();
            for (size_t _i7 = 0; _i7 < 6; ++_i7) { const u32 o = ((const u32[]){8u, 6u, 4u, 0xEu, 0xCu, 0xAu})[_i7]; mem_w16(c + o, 0); }
            for (size_t _i8 = 0; _i8 < 4; ++_i8) { const u32 o = ((const u32[]){0u, 2u, 4u, 6u})[_i8]; mem_w16(s + o, 0); }
        }
        scale_by_speed(mem_r32s(P() + 0x48), surf(), 0x8006E874u);
        flight_simple(e, ctl(), fp, P());
        ending_climb(e, P());
        player_post(0xFFFFFFA5u);
        break;
    }
    case 0x10000000:
        zero_ctl();
        flight_simple(e, ctl(), fp, st);
        ending_climb(e, P());
        player_post(0xFFFFFFA5u);
        break;
    case 0x20000000:
        engine_sound_update();
        break;
    default:
        break;
    }
    (void)carrier_flag;
    if (mem_r32(P() + 4) & 0x18u) {
        const u32 c = mem_r32(K_CARRIER);
        const u32 rot = FRAME_AT(frame, 0x98), v = FRAME_AT(frame, 0xB8), out = FRAME_AT(frame, 0xC0);
        rot_matrix_yxz(c + 0x10, rot);
        mem_w16(v, ((u32)((mem_r32s(e + 8) - mem_r32s(c)) >> 12)));
        mem_w16(v + 2, ((u32)((mem_r32s(e + 12) - mem_r32s(c + 4)) >> 12)));
        mem_w16(v + 4, ((u32)((mem_r32s(e + 16) - mem_r32s(c + 8)) >> 12)));
        for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(rot + 4 * r));
        gte_mtc2(0, mem_r32(v));
        gte_mtc2(1, mem_r32(v + 4));
        gte_op(0x486012);
        mem_w32(out, gte_mfc2(25));
        mem_w32(out + 4, gte_mfc2(26));
        mem_w32(out + 8, gte_mfc2(27));
        const u32 a = approach();
        mem_w32(a + 0x1C, mem_r32(out) << 12);
        mem_w32(a + 0x20, mem_r32(out + 4) << 12);
        mem_w32(a + 0x24, mem_r32(out + 8) << 12);
        const u32 p = P();
        s32 a0 = mem_r16s(p + 0x40), a2 = mem_r16s(p + 0x42), v1 = mem_r16s(p + 0x44);
        a0 = wrap_near(mem_r16s(c + 0x10), a0);
        a2 = wrap_near(mem_r16s(c + 0x12), a2);
        v1 = wrap_near(mem_r16s(c + 0x14), v1);
        mem_w16(a + 0x2C, ((u32)(a0)) - mem_r16(c + 0x10));
        mem_w16(a + 0x2E, ((u32)(a2)) - mem_r16(c + 0x12));
        mem_w16(a + 0x30, ((u32)(v1)) - mem_r16(c + 0x14));
        mem_w32(approach() + 0x18, ((u32)(vec_distance(mem_r32(K_CARRIER), e + 8))));
    }
    if (mem_r32(P() + 4) & 0x1F00u) {
        const u32 tanker = mem_r32(K_TANKER);
        const u32 t = slot(mem_r32(tanker));
        const u32 rs = FRAME_AT(frame, 0xD0);
        const bool ok = refuel_window(e, tanker, mem_r32(K_TANKER_TARGET), rs);
        const u32 a = approach();
        mem_w16(a + 0x10, mem_r16(t + 0x18));
        mem_w16(a + 0x12, mem_r16(t + 0x1A));
        mem_w16(a + 0x14, mem_r16(t + 0x1C));
        mem_w32(a, mem_r32(rs));
        mem_w32(a + 4, mem_r32(rs + 4));
        mem_w32(a + 8, mem_r32(rs + 8));
        mem_w32(a + 0x1C, mem_r32(rs + 0x24));
        mem_w32(a + 0x20, mem_r32(rs + 0x28));
        mem_w32(a + 0x24, mem_r32(rs + 0x2C));
        mem_w16(a + 0x2C, mem_r16(rs + 0x34));
        mem_w16(a + 0x2E, mem_r16(rs + 0x36));
        mem_w16(a + 0x30, mem_r16(rs + 0x38));
        mem_w32(a + 0x34, ok ? 1u : 0u);
        mem_w32(a + 0x18, mem_r32(rs + 0x20));
    }
    if (mem_r16s(e + 0x4E) <= 0 && !(mem_r32(P()) & 0x7000u)) {
        const u32 sc = mem_r32(G_SCENE);
        mem_w16(sc + 0x958, mem_r16(sc + 0x958) + 1u);
        player_out();
        u32 k = 2;
        if (!(mem_r32(mem_r32(G_WORLD)) & 0x10u)) k = (mem_r32(P() + 0x10) & 0x2Fu) ? 1u : 0u;
        view_end(k);
    }
}
