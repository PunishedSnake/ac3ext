/*
 * ground.c - translated from upstream AC3-decomp engine/sim/game/ground.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "logic/dogfight.h"
#include "ac3/tile_model.h"

#define K_LOCK_VOICE (0x800BCFF0u)

#define K_LOCK_SOURCE (0x800BCFF1u)

#define K_LOCK_DIST (0x800BCFF4u)

#define K_LOCK_BUF (0x800C77E0u)

#define K_ZERO_VEL (0x800B20A8u)

#define K_ZERO_VEL2 (0x800B20B8u)

#define K_PITCH_TABLE (0x800B0500u)

#define K_FLAGS_BD004 (0x800BD004u)

#define K_ALERT_FLAG (0x800C6ECCu)

static u32 unit(u32 i)
{ return mem_r32(mem_r32(G_GROUND_SLOTS) + 4 * i); }

static u32 record(u32 i)
{ return mem_r32(G_GROUND_RECORDS) + 40 * i; }

static u32 sflag(u32 k)
{ return G_SLOT_FLAGS + 4 * k; }

static s32 absv(s32 v)
{ return v < 0 ? -v : v; }

/* 8002DDA8 */
u32 voice_release(u32 v)
{
    
    if (v >= 24) return 255;
    mem_w8(G_VOICES + 20 * v + 1, 2);
    return v;
}

/* 8002DF40 */
u32 voice_level(u32 v, s32 vol, u32 b)
{
    
    if (v >= 24) return 255;
    const s32 x = vol << 7;
    const s32 q = ((s32)((((s64)(x)) * 0x51EB851F) >> 32 >> 5)) - (x >> 31);
    const u32 at = G_VOICES + 20 * v;
    mem_w16(at + 0x12, b);
    mem_w8(at + 0x10, ((u32)(q)));
    return ((u32)(q));
}

/* 8002E64C */
s32 pitch_add(s32 a, s32 b)
{
    
    const s32 v = b + (((a & 0xFF00) >> 1) | (a & 0x7F));
    return ((s16)(((v & 0x7F80) << 1) | (v & 0x7F)));
}

/* 8002EC48 */
u32 sound_height(u32 v, u32 buf)
{
    
    GUEST_FRAME(f, 32);
    if (v == 255) return 255;
    const u32 vc = G_VOICES + 20 * v;
    mem_w8(vc + 1, mem_r8(vc + 1) | 0x10u);
    s32 k = ((s32)(wrap_div(((s32)(((u32)(mem_r32s(buf + 4) + 0x470)) << 9)), 2272).lo));
    if (k < 0) k = 0;
    if (k >= 512) k = 511;
    mem_w16(vc + 12, ((u32)(pitch_add(mem_r16s(vc + 14), mem_r16s(K_PITCH_TABLE + 2u * ((u32)(k)))))));
    return v;
}

/* 80031BB4 */
void vec_to_angles(u32 v, u32 out)
{
    
    GUEST_FRAME(f, 40);
    const s32 x = mem_r32s(v), z = mem_r32s(v + 8), y = mem_r32s(v + 4);
    const s32 flat_m = absv(x) + absv(z);
    s32 flat;
    if (flat_m > 720895) {
        flat = 0x100000;
    } else {
        s32 xx = x, zz = z, sh = 0;
        if (flat_m > 45056) {
            xx = x >> 4;
            zz = z >> 4;
            sh = 4;
        }
        flat = ((s32)(wrap_shl(((u32)(length3(xx, 0, zz))), ((u32)(sh)))));
    }
    s32 pitch = ratan2(-y, flat);
    s32 yaw = ratan2(x, z);
    if (pitch >= 4097) {
        pitch = 0x2000 - pitch;
        yaw += 0x2000;
    }
    if (pitch < -4096) {
        pitch = -8192 - pitch;
        yaw += 0x2000;
    }
    if (yaw >= 0x2000) yaw -= 0x4000;
    if (yaw < -8192) yaw += 0x4000;
    mem_w16(out, ((u32)(pitch)));
    mem_w16(out + 2, ((u32)(yaw)));
    mem_w16(out + 4, 0);
}

/* 80052D70 */
s32 dir_normalize(u32 a, u32 b, u32 out)
{
    
    GUEST_FRAME(f, 64);
    const s32 dx = mem_r32s(b) - mem_r32s(a);
    s32 ax = dx < 0 ? mem_r32s(a) - mem_r32s(b) : dx;
    const s32 dy = mem_r32s(b + 4) - mem_r32s(a + 4);
    s32 ay = absv(dy);
    const s32 dz = mem_r32s(b + 8) - mem_r32s(a + 8);
    s32 az = absv(dz);
    mem_w32(FRAME_AT(f, 0x10), ((u32)(dx)));
    mem_w32(FRAME_AT(f, 0x14), ((u32)(dy)));
    mem_w32(FRAME_AT(f, 0x18), ((u32)(dz)));
    if (ax < 4096 && ay < 4096 && az < 4096) {
        mem_w32(out, 0);
        mem_w32(out + 4, 0);
        mem_w32(out + 8, 0);
        return 0;
    }
    s32 sh = 0;
    while (ax >= 0x4000 || ay >= 0x4000 || az >= 0x4000) {
        ++sh;
        ax >>= 1;
        az >>= 1;
        ay >>= 1;
    }
    const s32 len = square_root0(ax * ax + ay * ay + az * az);
    mem_w32(out, ((u32)(wrap_div((dx >> sh) << 14, len).lo)));
    mem_w32(out + 4, ((u32)(wrap_div((dy >> sh) << 14, len).lo)));
    mem_w32(out + 8, ((u32)(wrap_div((dz >> sh) << 14, len).lo)));
    return len << sh;
}

/* 8006B034 */
u32 bullet_request(u32 owner, u32 mount, u32 vel, u32 gun)
{
    
    const u32 w = mem_r32(G_WEAPONS);
    if (mem_r32s(w + 0x154C) >= 8) return 0;
    u32 masks = w + 0x33D0;
    u32 mask = mem_r32(masks);
    u32 base = 0;
    if (mask == 0xFFFFFFFFu) {
        for (u32 k = 32;; k += 32) {
            masks += 4;
            if (k >= 128) return 0;
            mask = mem_r32(masks);
            if (mask != 0xFFFFFFFFu) {
                base = k;
                break;
            }
        }
    }
    u32 bit = 0;
    if (mask & 1u) {
        bit = 1;
        while (mask & wrap_shl(1u, bit)) ++bit;
    }
    mem_w32(masks, mem_r32(masks) | wrap_shl(1u, bit));
    const u32 n = mem_r32(w + 0x154C);
    mem_w32(w + 0x154C, n + 1);
    const u32 req = w + 16 * n + 0x1550;
    mem_w16(req, bit + base);
    mem_w16(req + 2, gun);
    mem_w32(req + 4, owner);
    mem_w32(req + 8, mount);
    mem_w32(req + 12, vel);
    return 1;
}

/* 800689E8 */
u32 launch_rocket_19(u32 owner, u32 pos, u32 vel, u32 target)
{
    
    GUEST_FRAME(f, 24);
    const u32 o = weapon_alloc(owner, pos, vel, ((s32)(target)));
    if (!o) return 0;
    mem_w16(o + 26, 0x2000);
    mem_w8(o + 52, 4);
    mem_w8(o + 5, 2);
    mem_w16(o + 24, 300);
    mem_w32(o + 156, 400);
    const u32 fl = mem_r32(o);
    mem_w8(o + 6, 0);
    mem_w8(o + 7, 0);
    mem_w32(o + 160, 192);
    mem_w32(o, fl | 0x10u);
    return o;
}

/* 80068BA8 */
u32 launch_rocket_18(u32 owner, u32 pos, u32 vel, u32 target)
{
    
    GUEST_FRAME(f, 24);
    const u32 o = weapon_alloc(owner, pos, vel, ((s32)(target)));
    if (!o) return 0;
    mem_w16(o + 26, 4096);
    mem_w8(o + 5, 3);
    mem_w32(o + 132, 5120);
    mem_w32(o + 136, 5120);
    mem_w8(o + 6, 0);
    mem_w8(o + 7, 0);
    mem_w32(o + 128, 1228800);
    mem_w16(o + 24, 90);
    return o;
}

/* 80068C80 */
u32 launch_sam_13(u32 owner, u32 pos, u32 vel, u32 target)
{
    
    GUEST_FRAME(f, 24);
    const u32 o = weapon_alloc(owner, pos, vel, ((s32)(target)));
    if (!o) return 0;
    mem_w16(o + 26, 128);
    mem_w8(o + 52, 3);
    mem_w8(o + 6, 2);
    mem_w8(o + 5, 1);
    mem_w16(o + 24, 150);
    mem_w16(o + 124, 18);
    mem_w16(o + 126, 7);
    const u32 b53 = mem_r8(o + 53);
    mem_w32(o + 128, 253952);
    mem_w8(o + 7, 0);
    mem_w32(o + 132, 23040);
    mem_w32(o + 136, 23040);
    mem_w8(o + 53, b53 | 0x18u);
    return o;
}

/* 80068C0C */
u32 launch_sam_12(u32 owner, u32 pos, u32 vel, u32 target)
{
    
    GUEST_FRAME(f, 24);
    const u32 o = weapon_alloc(owner, pos, vel, ((s32)(target)));
    if (!o) return 0;
    mem_w16(o + 24, 83);
    mem_w16(o + 124, 20);
    mem_w16(o + 126, 1);
    mem_w32(o + 128, 655360);
    const u32 b53 = mem_r8(o + 53);
    mem_w16(o + 48, 0);
    mem_w8(o + 6, 0);
    mem_w8(o + 7, 0);
    mem_w8(o + 5, 0);
    mem_w32(o + 132, 23040);
    mem_w32(o + 136, 23040);
    mem_w8(o + 53, b53 | 0x18u);
    return o;
}

/* 80046124 */
u32 ground_pick_target(u32 a)
{
    
    GUEST_FRAME(f, 56);
    const u32 e = slot(a);
    if (a != (mem_r32(mem_r32(G_WORLD) + 12) & 0x3Fu)) return 255;
    s32 best_d = 0x100000;
    const u32 team = mem_r32(e) & 0x1C0u;
    u32 best = 255;
    if (mem_r32(e) & 0x80u) {
        bool check = false;
        if (mem_r32(mem_r32(G_SCENE) + 916)) {
            if (mem_r8(G_PAIRS + 2) == 255) check = true;
            else check = mem_r8(G_PAIRS + 3) == 255;
        } else {
            check = mem_r8(G_PAIRS + 2) == 255;
        }
        if (check && mem_r8(G_PAIRS + 1) != a) best = 0;
    }
    if (best == 255) {
        const u32 pa = G_PAIRS + 4 * a;
        for (u32 k = 2; k < 64; ++k) {
            if (a == k) continue;
            const u32 t = slot(k);
            if (!(mem_r32(t) & 0x4000u)) continue;
            const u32 sf = mem_r32(sflag(k));
            if (!(sf & 1u)) continue;
            const u32 tt = mem_r32(t) & 0x1C0u;
            const u32 pk = G_PAIRS + 4 * k;
            if (sf & 0x800000u) continue;
            if (tt == team || tt == 256) continue;
            if (!(mem_r8(pk + 2) == 255 || mem_r8(pk + 3) == 255)) continue;
            if (mem_r8(pa + 2) == k || mem_r8(pa + 3) == k) continue;
            if (team == 64 && (sf & 0x100u) && mem_r16(mem_r32(G_SCENE) + 908) != 30) continue;
            const s32 dx = absv((mem_r32s(e + 8) - mem_r32s(t + 8)) >> 12);
            if (!(best_d >= dx)) continue;
            const s32 dz = absv((mem_r32s(e + 16) - mem_r32s(t + 16)) >> 12);
            if (!(best_d >= dz)) continue;
            const s32 d = vec_distance(e + 8, t + 8);
            if (d < best_d) {
                best = k;
                best_d = d;
            }
        }
    }
    return pair_add(a, best);
}

/* A gun or a missile site has a sector it fires in, a quarter to half of the
 * circle as a rule, by its mission. Where the enemy's pilots are aggressive his
 * have none: all round, and up to straight above. How low they aim stays. What
 * is mounted on an airship's or a large aircraft's side, top or belly (it
 * starts far from level) and a helicopter's gun keep theirs: the hull is in the way. */
static bool all_round(u32 e, u32 wd)
{
    enum { LEVEL = 1024 };              /* (22 degrees) */
    const s32 low = mem_r16s(wd + 8);
    return low > -LEVEL && low < LEVEL && (mem_r32(e) & 0x80u) && enemies_fight();
}

static bool aim_within(u32 e, u32 wd)
{
    s32 dp = mem_r16s(e + 124) - mem_r16s(e + 24);
    if (dp >= 4097) dp = 0x2000 - dp;
    else if (dp < -4096) dp = -8192 - dp;
    if (dp < mem_r16s(wd + 8)) return false;
    if (all_round(e, wd)) return true;
    if (mem_r16s(wd + 10) < dp) return false;
    s32 dy = (mem_r16s(e + 126) - mem_r16s(e + 26)) & 0x3FFF;
    if (dy < mem_r16s(wd + 12)) dy += 0x4000;
    return !(mem_r16s(wd + 14) < dy);
}

/* 80053214 */
s32 ground_gun_fire(u32 i, s32 d)
{
    
    GUEST_FRAME(f, 56);
    const u32 e = unit(i);
    const u32 wd = mem_r32(record(i) + 16);
    const u32 t = slot(mem_r8(e + 91));
    for (u32 k = 0; k < 16; k += 4) mem_w32(e + 108 + k, mem_r32(e + 8 + k));
    for (u32 k = 0; k < 16; k += 4) mem_w32(e + 132 + k, mem_r32(t + 8 + k));
    const s32 n = ((s32)(wrap_div(d, 144).lo));
    mem_w32(e + 132, mem_r32(e + 132) + ((u32)(mem_r32s(t + 56) * n)));
    mem_w32(e + 136, mem_r32(e + 136) + ((u32)(mem_r32s(t + 60) * n)));
    const s32 lz = mem_r32s(t + 64) * n;
    mem_w32(e + 136, mem_r32(e + 136) - ((u32)((n * 669 * n) >> 1)));
    mem_w32(e + 140, mem_r32(e + 140) + ((u32)(lz)));
    const u32 v = FRAME_AT(f, 0x10);
    mem_w32(v, ((u32)((mem_r32s(e + 132) - mem_r32s(e + 8)) >> 12)));
    mem_w32(v + 4, ((u32)((mem_r32s(e + 136) - mem_r32s(e + 12)) >> 12)));
    mem_w32(v + 8, ((u32)((mem_r32s(e + 140) - mem_r32s(e + 16)) >> 12)));
    vec_to_angles(v, e + 124);
    s32 spread;
    if (mem_r32(mem_r32(G_SCENE) + 916) || !(mem_r32(e) & 0x80u)) {
        spread = 0;
        if (mem_r8(wd + 1)) spread = mem_r8(wd + 1) == 1 ? 200 : 600;
    } else {
        spread = 600;
    }
    if (2 * spread) {
        const s32 r1 = lib_rand();
        mem_w16(e + 124, mem_r16(e + 124) + ((u32)(r1 % (2 * spread) - spread)));
        const s32 r2 = lib_rand();
        mem_w16(e + 126, mem_r16(e + 126) + ((u32)(r2 % (2 * spread) - spread)));
    }
    if (!aim_within(e, wd)) return 1;
    if (mem_r8(e + 90)) {
        if (mem_r32s(e + 100) < mem_r16s(wd + 20)) {
            mem_w32(e + 100, mem_r32(e + 100) + 1);
            return 0;
        }
        mem_w8(e + 90, 0);
    } else {
        if (mem_r32s(e + 100) % mem_r16s(wd + 16) == 0)
            bullet_request(mem_r32(e), e + 108, K_ZERO_VEL, ((u32)(mem_r8(wd) - 1)) & 0xFFFFu);
        if (mem_r32s(e + 100) < mem_r16s(wd + 18)) {
            mem_w32(e + 100, mem_r32(e + 100) + 1);
            return 0;
        }
        mem_w8(e + 90, 1);
    }
    mem_w32(e + 100, 1);
    return 0;
}

/* 800535D4 */
s32 ground_missile_fire(u32 i)
{
    
    GUEST_FRAME(f, 64);
    const u32 e = unit(i);
    const u32 ti = mem_r8(e + 91);
    const u32 wd = mem_r32(record(i) + 16);
    const u32 t = slot(ti);
    const u32 w = mem_r32(G_WEAPONS);
    if (ti >= 32) {
        if (mem_r32(w + 4) & wrap_shl(1u, ti - 32)) return 1;
    } else if (mem_r32(w) & wrap_shl(1u, ti)) {
        return 1;
    }
    const u32 firing = mem_r8(e + 90);
    const u32 timer = mem_r32(e + 100);
    mem_w8(e + 90, 0);
    mem_w32(e + 100, 0);
    for (u32 k = 0; k < 16; k += 4) mem_w32(e + 108 + k, mem_r32(e + 8 + k));
    for (u32 k = 0; k < 16; k += 4) mem_w32(e + 132 + k, mem_r32(t + 8 + k));
    const u32 v = FRAME_AT(f, 0x18);
    mem_w32(v, ((u32)((mem_r32s(e + 132) - mem_r32s(e + 8)) >> 12)));
    mem_w32(v + 4, ((u32)((mem_r32s(e + 136) - mem_r32s(e + 12)) >> 12)));
    mem_w32(v + 8, ((u32)((mem_r32s(e + 140) - mem_r32s(e + 16)) >> 12)));
    vec_to_angles(v, e + 124);
    if (!aim_within(e, wd)) return 1;
    mem_w8(e + 90, firing);
    mem_w32(e + 100, timer);
    u32 flags = 0;
    if (mem_r8(wd) == 17) {
        flags = 256;
        if (mem_r32(mem_r32(G_SCENE) + 916) || !(mem_r32(e) & 0x80u)) {
            if (mem_r8(wd + 1) == 0) flags = 0x20100u;
            else if (mem_r8(wd + 1) == 1) flags = 0x10100u;
        }
    }
    if (mem_r8(e + 90)) {
        if (mem_r32s(e + 100) < mem_r16s(wd + 20)) {
            mem_w32(e + 100, mem_r32(e + 100) + 1);
            return 0;
        }
        mem_w8(e + 90, 0);
    } else {
        s32 iv = mem_r16s(wd + 18);
        if (mem_r32(e) & 0x80u) {
            const s32 k = mem_r32s(mem_r32(G_SCENE) + 916);
            if (!k) iv *= 2;
            if (k >= 2) iv >>= 1;
        }
        if (mem_r32s(e + 100) == iv >> 1) mem_w32(K_ALERT_FLAG, mem_r32(K_ALERT_FLAG) | 1u);
        if (mem_r32s(e + 100) < iv) {
            mem_w32(e + 100, mem_r32(e + 100) + 1);
            return 0;
        }
        const u32 owner = mem_r32(e), tf = mem_r32(t);
        switch (mem_r8(wd)) {
        case 0x11: case 0x14: spawn_weapon(owner, e + 108, K_ZERO_VEL2, ((s32)(tf)), flags); break;
        case 0x12: launch_sam_12(owner, e + 108, K_ZERO_VEL2, tf); break;
        case 0x13: launch_sam_13(owner, e + 108, K_ZERO_VEL2, tf); break;
        case 0x18: launch_rocket_18(owner, e + 108, K_ZERO_VEL2, tf); break;
        case 0x19: launch_rocket_19(owner, e + 108, K_ZERO_VEL2, tf); break;
        default: break;
        }
        mem_w8(e + 90, 1);
    }
    mem_w32(e + 100, 1);
    return 0;
}

/* 80052FA8 */
s32 ground_weapons(u32 i)
{
    
    GUEST_FRAME(f, 40);
    const u32 wd = mem_r32(record(i) + 16);
    const u32 e = unit(i);
    if (!mem_r8(wd)) return 0;
    if (mem_r16(mem_r32(G_SCENE) + 908) == 12 && mem_r16(e + 72) == 54) {
        const u32 x = mem_r32(e + 8);
        if (x + 452984832u <= 0x2000000u || x + 335544320u <= 0x4000000u || x + 117440512u <= 0x2000000u) return 0;
        if (x - 0x800000u <= 0x3000000u) return 0;
    }
    if (mem_r8(e + 91) == 255) {
        const u32 t = ground_pick_target(i + 32);
        mem_w8(e + 91, t);
        if ((t & 0xFFu) == 255) {
            if (mem_r32(e) & 0x80u) mem_w8(e + 91, 0);
            if (mem_r8(e + 91) == 255) return 0;
        }
    }
    u32 d;
    if (mem_r8(e + 91)) {
        const u32 ti = mem_r8(e + 91);
        const u32 t = slot(ti);
        if (!(mem_r32(sflag(ti)) & 1u)) mem_w8(e + 91, 255);
        d = ((u32)(absv((mem_r32s(e + 8) - mem_r32s(t + 8)) >> 12) + absv((mem_r32s(e + 12) - mem_r32s(t + 12)) >> 12) +
                             absv((mem_r32s(e + 16) - mem_r32s(t + 16)) >> 12)));
    } else {
        d = mem_r32(mem_r32(G_RELATION + 4 * (i + 32)) + 4);
    }
    const u32 reach = mem_r32(wd + 4);
    if (reach < d || ((mem_r8(wd) & 0x10u) && d > reach / 5 * 4 && (u32)cloud_reach((s32)reach, slot(mem_r8(e + 91)) + 8) < d)) {      /* (a missile's) */
        mem_w8(e + 91, pair_drop_target(i + 32));
        return 0;
    }
    const s32 r = (mem_r8(wd) & 0x10u) ? ground_missile_fire(i) : ground_gun_fire(i, ((s32)(d)));
    if (r) {
        mem_w8(e + 91, pair_drop_target(i + 32));
        return r;
    }
    return 0;
}

/* 800522B0 */
void ground_route(u32 i)
{
    
    GUEST_FRAME(f, 176);
    const u32 e = unit(i);
    const u32 rd = mem_r32(record(i) + 20);
    if (mem_r32(sflag(32 + i)) & 0x400000u) return;
    const u32 ms = mem_r32(G_MISSION);
    void set_vel(u32 dir) {
        const s32 spd = mem_r32s(rd + 8);
        mem_w32(e + 56, ((u32)((spd * mem_r32s(dir)) >> 14)));
        mem_w32(e + 60, ((u32)((mem_r32s(rd + 8) * mem_r32s(dir + 4)) >> 14)));
        mem_w32(e + 64, ((u32)((mem_r32s(rd + 8) * mem_r32s(dir + 8)) >> 14)));
    }
    u16 scene908(void) { return mem_r16(mem_r32(G_SCENE) + 908); }
    switch (mem_r8(rd)) {
    case 0:
        mem_w32(e + 56, 0);
        mem_w32(e + 60, 0);
        mem_w32(e + 64, 0);
        return;
    case 1: {
        const u32 a = mem_r16(rd + 2) & 0x3FFFu;
        const s32 x = mem_r32s(rd + 8) * mem_r16s(G_SIN_COS + 2 * a);
        mem_w32(e + 60, 0);
        mem_w32(e + 56, ((u32)(x >> 14)));
        const s32 z = mem_r16s(G_SIN_COS + 0x2000 + 2 * a) * mem_r32s(rd + 8);
        mem_w32(e + 64, ((u32)(z >> 14)));
        return;
    }
    case 2:
        mem_w32(e + 56, 0);
        mem_w32(e + 64, 0);
        mem_w32(e + 60, mem_r32(rd + 4));
        return;
    case 3: {
        const u32 st = mem_r8(e + 88);
        if (st && st != 3) mem_w32(e + 60, mem_r32(e + 60) + 256);
        else mem_w32(e + 60, mem_r32(e + 60) - 256);
        const u32 c = mem_r32(e + 92) + 1;
        mem_w32(e + 92, c);
        if (c == 64) {
            const u32 s2 = (mem_r8(e + 88) + 1) & 0xFFu;
            mem_w8(e + 88, s2);
            if (((s8)(s2)) == 4) mem_w8(e + 88, 0);
            mem_w32(e + 92, 0);
        }
        mem_w32(e + 56, 0);
        mem_w32(e + 64, 0);
        return;
    }
    case 4: {
        const u32 a = FRAME_AT(f, 0x10), b = FRAME_AT(f, 0x20), dir = FRAME_AT(f, 0x30);
        const s32 st = mem_r8s(e + 88);
    void own(void) { for (u32 k = 0; k < 16; k += 4) mem_w32(a + k, mem_r32(e + 8 + k)); }
    void pt(u32 to, u32 from) { for (u32 k = 0; k < 12; k += 4) mem_w32(to + k, mem_r32(from + k)); }
        if (st == 0) {
            own();
            pt(b, rd + 12);
        } else if (st == 1) {
            own();
            pt(b, rd + 24);
        } else {
            if (st == 2 || scene908() != 43) own();
            else pt(a, rd + 24);
            pt(b, rd + 36);
        }
        const s32 d = dir_normalize(a, b, dir);
        if (mem_r8s(e + 88) < 3 && d < mem_r32s(rd + 8)) mem_w8(e + 88, mem_r8(e + 88) + 1u);
        if (scene908() == 43 && mem_r8(e + 88) == 3 && d == 0) {
            if ((mem_r32(e) & 0x40u) && !(mem_r8(K_FLAGS_BD004) & 0x40u)) {
                msn_vm_exec(mem_r32(mem_r32(G_MISSION_DATA) + 328));
                mem_w32(K_FLAGS_BD004, mem_r32(K_FLAGS_BD004) | 0x40u);
            } else if ((mem_r32(e) & 0x80u) && !(mem_r8(K_FLAGS_BD004) & 0x80u)) {
                msn_vm_exec(mem_r32(mem_r32(G_MISSION_DATA) + 332));
                mem_w32(K_FLAGS_BD004, mem_r32(K_FLAGS_BD004) | 0x80u);
            }
        }
        set_vel(dir);
        return;
    }
    case 5: {
        const u32 b = FRAME_AT(f, 0x40), dir = FRAME_AT(f, 0x50);
        const u32 st = mem_r8(e + 88);
        if (st == 0) for (u32 k = 0; k < 12; k += 4) mem_w32(b + k, mem_r32(rd + 12 + k));
        else if (st == 1) for (u32 k = 0; k < 12; k += 4) mem_w32(b + k, mem_r32(rd + 24 + k));
        const s32 d = dir_normalize(e + 8, b, dir);
        if (d < mem_r32s(rd + 8)) mem_w8(e + 88, mem_r8(e + 88) ? 0u : 1u);
        set_vel(dir);
        return;
    }
    case 6: {
        const s32 st = mem_r8s(e + 88);
        mem_w8(e + 5, mem_r8(e + 5) | 4u);
        if (st == 0) {
            mem_w32(e + 56, 0);
            mem_w32(e + 64, 0);
            mem_w32(e + 60, mem_r32(rd + 4));
            if (mem_r32s(e + 12) - mem_r32s(rd + 16) >= -1048576) mem_w16(e + 6, 12288);
            const s32 top = mem_r32s(rd + 16);
            if (mem_r32s(e + 12) >= top) {
                mem_w16(e + 6, 4096);
                mem_w32(e + 12, ((u32)(top)));
                mem_w8(e + 88, 1);
                mem_w32(e + 96, 0);
            }
            return;
        }
        if (st == 1) {
            const s32 c = mem_r32s(e + 96);
            if (c < 32) {
                mem_w16(e + 6, 0x2000);
            } else if (c < 64) {
                mem_w16(e + 6, 12288);
            } else {
                mem_w8(e + 88, 2);
                mem_w32(e + 104, 512);
            }
            mem_w32(e + 96, mem_r32(e + 96) + 1);
            return;
        }
        if (st != 2) return;
        if (mem_r32s(rd + 16) < mem_r32s(e + 12)) mem_w32(e + 12, mem_r32(rd + 16));
        const u32 b = FRAME_AT(f, 0x60), dir = FRAME_AT(f, 0x70);
        for (u32 k = 0; k < 12; k += 4) mem_w32(b + k, mem_r32(rd + 12 + k));
        const s32 d = dir_normalize(e + 8, b, dir);
        if (!(mem_r8(ms) & 0x40u) && !d) {
            msn_vm_exec(mem_r32(mem_r32(G_MISSION_DATA) + 328));
            mem_w32(ms, mem_r32(ms) | 0x40u);
        }
        mem_w32(e + 56, ((u32)((mem_r32s(rd + 8) * mem_r32s(dir)) >> 14)));
        mem_w32(e + 60, ((u32)((mem_r32s(rd + 8) * mem_r32s(dir + 4)) >> 14)));
        const s32 roll = mem_r16s(e + 6);
        mem_w32(e + 64, ((u32)((mem_r32s(rd + 8) * mem_r32s(dir + 8)) >> 14)));
        if (roll == 0x4000) mem_w32(e + 104, ((u32)(-512)));
        else if (roll == 0x2000) mem_w32(e + 104, 512);
        mem_w16(e + 6, mem_r16(e + 6) + mem_r16(e + 104));
        return;
    }
    case 7: {
        const u32 p = slot(0);
        const s32 x = mem_r32s(p + 8) >> 12, y = mem_r32s(p + 12) >> 12, z = mem_r32s(p + 16) >> 12;
        mem_w32(FRAME_AT(f, 0x80), ((u32)(x)));
        mem_w32(FRAME_AT(f, 0x84), ((u32)(y)));
        mem_w32(FRAME_AT(f, 0x88), ((u32)(z)));
        if (x < -20479 || x >= -18432 || y < -1023 || z >= -6144 || z < -22527) return;
        break;
    }
    case 8:
        if (!(mem_r32s(e + 16) - mem_r32s(slot(0) + 16) < mem_r32s(rd + 12))) return;
        break;
    case 9:
        ground_route_zones(i);
        return;
    default:
        return;
    }
    if (!(mem_r8(e + 5) & 4u)) mem_w32(sflag(32 + i), mem_r32(sflag(32 + i)) | 0x20000u);
}

void ground_route_zones(u32 i)
{
    const u32 kZoneTimers = 0x800BCFFCu;
    const u32 kZone = 0x800BD008u;
    const u32 kFade = 0x800BCFF8u;
    const u32 kZones = 0x800B2078u;
    const u32 e = unit(i);
    const u32 p = slot(0);
    if (i == 0) {
        s32 best = 0x7FFFFFFF;
        for (u32 k = 0; k < 3; ++k) {
            const s32 d = vec_distance(kZones + 16 * k, p + 8);
            if (d < best) {
                best = d;
                mem_w16(kZone, k);
            }
            if (mem_r16s(kZoneTimers + 2 * k) > 0 && (mem_r32(mem_r32(G_WORLD) + 12) & 1u))
                mem_w16(kZoneTimers + 2 * k, mem_r16(kZoneTimers + 2 * k) - 1u);
        }
        const u32 t = kZoneTimers + 2u * ((u32)(mem_r16s(kZone)));
        if (mem_r16s(t) > 0 && best < 0x4000) mem_w16(t, mem_r16(t) - 16u);
        if (mem_r16s(t) < 0) mem_w16(t, 0);
        const u32 w = mem_r32(G_WORLD);
        if (mem_r32(w + 4) == 4) {
            const u32 ms = mem_r32(G_MISSION);
            if (best >= 12288) {
                const u32 flags = mem_r32(ms);
                mem_w32(kFade, mem_r32(kFade) - 64);
                mem_w32(ms, flags & 0xFFFFFFF7u);
                if (mem_r32s(kFade) < 0) mem_w32(kFade, 0);
                if (mem_r32s(kFade) > 0) mem_w32(w + 20, fade_overlay(mem_r32(w + 16), mem_r32(w + 20), mem_r32s(kFade)));
            } else {
                mem_w32(ms, mem_r32(ms) | 8u);
                mem_w32(w + 20, fade_overlay(mem_r32(w + 16), mem_r32(w + 20), mem_r32s(kFade)));
                if (mem_r32s(kFade) < 1024) mem_w32(kFade, mem_r32(kFade) + 16);
                if (!(mem_r32(w + 12) & 0x1Fu)) zone_penalty();
            }
        }
    }
    mem_w8(e + 5, mem_r8(e + 5) | 4u);
    const s32 timer = mem_r16s(kZoneTimers + 2u * ((u32)(mem_r16s(kZone))));
    mem_w8(e + 4, mem_r8(mem_r32(record(i) + 8) + 2) + ((u32)(2 * (3 - (timer >> 12)))));
    mem_w16(e + 6, ((u32)(timer & 0xFFF)));
    const u32 z = kZones + 16u * ((u32)(mem_r16s(kZone)));
    mem_w32(e + 8, mem_r32(z) + ((i & 1u) << 24) - 0x800000u);
    mem_w32(e + 12, mem_r32(z + 4));
    mem_w32(e + 16, mem_r32(z + 8) - ((i >> 1) << 24) + 0x800000u);
}

/* 80051BA0 */
void ground_animate(u32 i)
{
    
    GUEST_FRAME(f, 40);
    const u32 ad = mem_r32(record(i) + 24);
    const u32 e = unit(i);
    const u32 k = i + 32;
    if (!ad && !mem_r8(2)) return;
    const s32 key = mem_r8s(e + 89);
    const s32 t = mem_r32s(e + 96);
    mem_w8(e + 5, mem_r8(e + 5) | 4u);
    const s32 len = mem_r16s(ad + 2u * ((u32)(key)) + 4);
    const s32 frac = ((s32)(wrap_div(t << 12, len).lo));
    const s32 nt = mem_r32s(e + 96) + mem_r32s(e + 104);
    mem_w32(e + 96, ((u32)(nt)));
    mem_w16(e + 6, ((u32)(frac + (key << 12))));
    const s32 cur_len = mem_r16s(ad + 2u * ((u32)(mem_r8s(e + 89))) + 4);
    if (cur_len >= nt) {
        if (nt < 0) {
            const s32 nk = mem_r8s(e + 89) - 1;
            mem_w8(e + 89, ((u32)(nk)));
            if (((s8)(nk)) >= 0) mem_w32(e + 96, ((u32)(mem_r16s(ad + 2u * ((u32)(((s8)(nk)))) + 4))));
        }
    } else {
        mem_w32(e + 96, ((u32)(nt - cur_len)));
        mem_w8(e + 89, mem_r8(e + 89) + 1u);
    }
    const s32 keys = mem_r8(ad + 3);
    if (mem_r8s(e + 89) == keys - 1) {
        const u32 end = mem_r8(ad + 2);
        if (end == 1) {
            mem_w32(sflag(k), mem_r32(sflag(k)) & ~0x20000u);
        } else if (end == 2) {
            mem_w32(sflag(k), mem_r32(sflag(k)) & ~0x20000u);
            ground_set_wreck(i);
        } else if (end == 3) {
            mem_w8(e + 89, 0);
            mem_w32(e + 96, 0);
        } else {
            const s32 back = keys - 2;
            mem_w8(e + 89, ((u32)(back)));
            mem_w32(e + 104, 0xFFFFFFFFu);
            mem_w32(e + 96, ((u32)(mem_r16s(ad + 2u * ((u32)(((s8)(back)))) + 4))));
        }
    }
    if (mem_r8s(e + 89) < 0) {
        u32 end = mem_r8(ad + 2);
        if (end == 4) {
            mem_w32(sflag(k), mem_r32(sflag(k)) & ~0x20000u);
            end = mem_r8(ad + 2);
        }
        if (end == 5) {
            mem_w32(sflag(k), mem_r32(sflag(k)) & ~0x20000u);
            ground_set_wreck(i);
        } else {
            mem_w8(e + 89, 0);
            mem_w32(e + 96, 0);
            mem_w32(e + 104, 1);
        }
    }
}

/* 80051F88 */
void ground_set_wreck(u32 i)
{
    
    const u32 e = unit(i);
    mem_w32(e, mem_r32(e) & 0xFFFE7BFFu);
    mem_w32(sflag(i + 32), (mem_r32(sflag(i + 32)) & 0xFF000000u) | 4u);
    mem_w8(G_WRECK_TIMER + i + 32, 150);
}

/* 80052060 */
void ground_check_sink(u32 i)
{
    
    GUEST_FRAME(f, 24);
    const u32 kind = mem_r8(mem_r32(record(i) + 20));
    const u32 e = unit(i);
    if (kind == 6 && !mem_r8(e + 88)) ground_set_wreck(i);
}

/* 8007EB30 */
u32 record_tile(u32 x, u32 z, u32 tile, u32 old)
{
    
    GUEST_FRAME(f, 24);
    return record_tile_change(x, z, tile, old);
}

/* 8007E530 */
u32 record_tile_change(u32 x, u32 z, u32 tile, u32 old)
{
    
    GUEST_FRAME(f, 48);
    const u32 r = recorder_alloc(2);
    const u32 h = mem_r32(r);
    mem_w8(r + 4, x);
    mem_w8(r + 5, z);
    mem_w32(r, (h & 0x3F80u) | 0x42u | ((old & 0x1FFu) << 14) | (tile << 23));
    return r;
}

/* 8005E460 */
u32 tile_set(u32 x, u32 z, s32 tile)
{
    
    GUEST_FRAME(f, 24);
    const u32 w = mem_r32(G_WORLD);
    const u32 p = (z << 9) + 2 * x + mem_r32(w + 584);
    const u32 old = mem_r16(p);
    if (tile) {
        mem_w16(p, ((u32)(tile)) | (old & ~g_tile_mask & 0xFFFFu));
        /* Includes replay undo. Coalesce a whole patch before the next bake. */
        if ((old ^ (u32)tile) & g_tile_mask) far_grid_changed(x, z);
        /* (the replay's record has nine bits for each: enough for the disc's maps) */
        if ((mem_r32(w) & 2u) && g_tile_mask == 511u) record_tile(x & 0xFFu, z & 0xFFu, ((u32)(tile)), ((u32)(((s16)(old)))) & 0x1FFu);
    }
    return old & g_tile_mask;
}

/* 80048AD4 */
void terrain_patch_1(u32 k)
{
    
    GUEST_FRAME(f, 32);
    u32 p = mem_r32(0x800BCEE0u) + 8 * mem_r8(mem_r32(0x800BCF1Cu) + k);
    while (mem_r16(p)) {
        tile_set(mem_r8(p + 2), mem_r8(p + 3), mem_r16s(p + 6));
        p += 8;
    }
}

/* 80089BB4 */
void destroy_effect(u32 pos, u32 k)
{
    
    GUEST_FRAME(f, 112);
    for (u32 n = 0; n < 21; ++n) mem_w32(FRAME_AT(f, 0x10 + 4 * n), mem_r32(0x80024874u + 4 * n));
    if (k >= 21) return;
    call_effect_fn(mem_r32(0x80024874u + 4 * k), mem_r32s(pos), mem_r32s(pos + 4), mem_r32s(pos + 8));
}

/* 8008130C */
void destroy_effect_recorded(u32 pos, u32 k)
{
    
    GUEST_FRAME(f, 32);
    const u32 r = record_effect(4, pos);
    mem_w32(r + 8, (mem_r32(r + 8) & 0xFFFFF00Fu) | ((k & 0xFFu) << 4));
    destroy_effect(pos, k);
}

/* 80052000 */
void ground_destroy_effect(u32 i)
{
    
    GUEST_FRAME(f, 24);
    const u32 ad = mem_r32(record(i) + 24);
    if (!ad) return;
    const u32 k = mem_r8(ad);
    if (k) destroy_effect_recorded(unit(i) + 8, (k & 0x7Fu) - 1);
}

/* 80051E34 */
void ground_destroyed(u32 i)
{
    
    GUEST_FRAME(f, 32);
    const u32 e = unit(i);
    mem_w32(sflag(i + 32), mem_r32(sflag(i + 32)) & ~0x20000u);
    const u32 b5 = mem_r8(e + 5);
    const u32 hits = mem_r32(e + 84);
    mem_w16(e + 6, 0);
    mem_w8(e + 5, b5 & 0xFBu);
    mem_w32(e + 84, hits & 0x7FFFFFFFu);
    const u32 ad = mem_r32(record(i) + 24);
    if (!ad) return;
    const u32 wreck = mem_r8(ad + 14);
    if (wreck == 254) {
        ground_set_wreck(i);
    } else if (wreck != 255) {
        mem_w32(e, mem_r32(e) | 0x10000u);
        mem_w8(e + 4, mem_r8(ad + 14));
    }
    if (mem_r8(ad + 15) != 255) terrain_patch_1(mem_r8(ad + 15));
    if (mem_r8(ad + 1) == 3 && mem_r8(ad + 3)) mem_w32(sflag(i + 32), mem_r32(sflag(i + 32)) | 0x20000u);
    ground_destroy_effect(i);
}

/* 800520C8 */
void ground_check_destroyed(u32 i)
{
    
    GUEST_FRAME(f, 32);
    const u32 k = i + 32;
    const u32 e = unit(i);
    if (!(mem_r32(sflag(k)) & 1u)) return;
    if (mem_r16s(e + 78) > 0) return;
    mem_w32(e, mem_r32(e) & ~0x200u);
    const u32 ms = mem_r32(G_MISSION);
    if (mem_r32(sflag(k)) & 0x100u) mem_w8(ms + 32, mem_r8(ms + 32) + 1u);
    if (mem_r32(sflag(k)) & 0x200u) mem_w8(ms + 33, mem_r8(ms + 33) + 1u);
    if ((mem_r32(sflag(k)) & 0x800u) && !(mem_r32(e + 80) & 0x3Fu) && !(mem_r32(e) & 0x40u)) {
        const u32 sc = mem_r32(G_SCENE);
        if (mem_r8(sc + 925) & 1u) kill_camera(mem_r32(e));
        if (mem_r16(sc + 908) == 22 && mem_r16(e + 72) == 70) message_show(46);
        else if (mem_r32(e) & 0x80u) message_show(7);
    }
    mission_log_kill(k);
    mem_w32(sflag(k), (mem_r32(sflag(k)) & 0xFF000000u) | 2u);
    ground_destroyed(i);
    const u32 script = mem_r32(record(i) + 28);
    if (script) msn_vm_exec(script);
}

/* 80051A54 */
void ground_unit_update(u32 i)
{
    
    GUEST_FRAME(f, 48);
    const u32 k = i + 32;
    const u32 rec = record(i);
    const u32 ad = mem_r32(rec + 24);
    if (mem_r32(sflag(k)) & 0x20000u) ground_animate(i);
    if (!(mem_r32(sflag(k)) & 1u)) {
        ground_check_sink(i);
        return;
    }
    if (ad && mem_r8(ad + 1) == 1 && mem_r8(ad + 3)) mem_w32(sflag(k), mem_r32(sflag(k)) | 0x20000u);
    ground_check_destroyed(i);
    if (!(mem_r32(sflag(k)) & 1u)) return;
    ground_route(i);
    if (mem_r32(mem_r32(G_WORLD) + 4) == 4 && mem_r32(rec + 16)) ground_weapons(i);
}

/* 80051840 */
void lock_warning(void)
{
    
    GUEST_FRAME(f, 24);
    if (mem_r8(K_LOCK_VOICE) != 255 && !(mem_r8(mem_r32(G_WORLD) + 4) & 4u)) {
        voice_release(mem_r8(K_LOCK_VOICE));
        mem_w8(K_LOCK_VOICE, 255);
    }
    mem_w8(K_LOCK_SOURCE, 255);
    mem_w32(K_LOCK_DIST, 0x100000);
    for (u32 i = 0; i < 32; ++i) {
        const u32 e = unit(i);
        if ((mem_r32(e) & 0xC000u) != 0xC000u) continue;
        const u32 t = mem_r16(e + 72);
        if (!(t - 35u < 2u || ((s16)(t)) == 43)) continue;
        const u32 rel = mem_r32(G_RELATION + 4 * (i + 32));
        if (!rel) continue;
        if (mem_r32s(rel + 4) < mem_r32s(K_LOCK_DIST)) {
            mem_w8(K_LOCK_SOURCE, i + 32);
            mem_w32(K_LOCK_DIST, mem_r32(rel + 4));
        }
    }
    const bool near_src = mem_r8(K_LOCK_SOURCE) != 255 && mem_r32s(K_LOCK_DIST) < 0x2000;
    if (mem_r8(K_LOCK_VOICE) == 255 || near_src) {
        if (mem_r8(K_LOCK_SOURCE) == 255) return;
        if (mem_r8(K_LOCK_VOICE) == 255) {
            if (mem_r32s(K_LOCK_DIST) < 0x2000) mem_w8(K_LOCK_VOICE, sound_play_free(92));
            if (mem_r8(K_LOCK_VOICE) == 255) return;
        }
        const u32 v = mem_r8(K_LOCK_VOICE);
        sound_listener(K_LOCK_BUF, mem_r32(mem_r32(G_WORLD) + 40) + 4, slot(mem_r8(K_LOCK_SOURCE)) + 8);
        voice_reset_mix(v);
        sound_attenuate(mem_r8(K_LOCK_VOICE), K_LOCK_BUF, 2);
        sound_pan(mem_r8(K_LOCK_VOICE), K_LOCK_BUF);
        sound_height(mem_r8(K_LOCK_VOICE), K_LOCK_BUF);
    } else {
        voice_release(mem_r8(K_LOCK_VOICE));
        mem_w8(K_LOCK_VOICE, 255);
    }
}

/* 80051498 */
void ground_flag_idle(void)
{
    
    for (u32 i = 0; i < 32; ++i) {
        const u32 e = unit(i);
        const u32 fl = mem_r32(e) & 0xFFFF7FFFu;
        mem_w32(e, fl);
        if (!(fl & 0x4000u)) continue;
        const u32 sf = mem_r32(sflag(i + 32));
        if (!(sf & 1u)) {
            if (sf & 2u) mem_w32(e, fl | 0x8000u);
            continue;
        }
        if ((sf & 0x10u) || (mem_r32(mem_r32(G_RELATION + 4 * (i + 32))) & 0x80u)) {
            mem_w32(e, fl | 0x8000u);
            continue;
        }
        if (mem_r16s(slot(i + 32) + 78) <= 0) mem_w32(e, fl | 0x8000u);
    }
}

/* 80051414 */
void ground_units_update(void)
{
    
    GUEST_FRAME(f, 24);
    for (u32 i = 0; i < 32; ++i)
        if ((mem_r32(unit(i)) & 0xC000u) == 0xC000u) ground_unit_update(i);
    if (mem_r16(mem_r32(G_SCENE) + 908) != 41) lock_warning();
}

/* 80083C3C */
void scenery_effect(u32 pos, u32 variant, u32 mode)
{
    
    GUEST_FRAME(f, 40);
    for (u32 n = 0; n < 4; ++n) mem_w32(FRAME_AT(f, 0x10 + 4 * n), mem_r32(0x80024804u + 4 * n));
    if (mode >= 4) return;
    call_scenery_fn(mem_r32(0x80024804u + 4 * mode), pos, variant);
}

/* 80083CA4 */
void scenery_effect_timed(u32 pos, u32 tick, u32 mode)
{
    
    GUEST_FRAME(f, 32);
    u32 variant = tick;
    if (mode == 0) {
        if (tick & 0xFu) return;
        variant = 0;
        if (((tick >> 4) & 7u) == 0) variant = (lib_rand() & 7) != 0 ? 1u : 0u;
    } else if (mode == 1 && (tick & 3u)) {
        return;
    }
    const u32 r = record_effect(6, pos);
    const u32 w2 = (mem_r32(r + 8) & 0xFFFFF00Fu) | ((variant & 0xFFu) << 4);
    mem_w32(r + 4, (mem_r32(r + 4) & 0xFFFFF0FFu) | ((mode & 0xFu) << 8));
    mem_w32(r + 8, w2);
    scenery_effect(pos, variant, mode);
}

/* 8005157C */
void ground_move(void)
{
    
    GUEST_FRAME(f, 40);
    for (u32 i = 0; i < 32; ++i) {
        const u32 e = unit(i);
        if ((mem_r32(e) & 0xC000u) != 0xC000u || (mem_r32(sflag(32 + i)) & 0x400000u)) continue;
        if (mem_r32(e + 84) & 0x80000000u) {
            const u32 vy = mem_r32(e + 60), vz = mem_r32(e + 64);
            mem_w32(e + 8, mem_r32(e + 8) + mem_r32(e + 56));
            const u32 z = mem_r32(e + 16) + vz;
            mem_w32(e + 12, mem_r32(e + 12) + vy);
            mem_w32(e + 16, z);
        }
        mem_w32(e + 84, mem_r32(e + 84) & 0xFF000000u);
    }
    const s32 mission = mem_r16s(mem_r32(G_SCENE) + 908);
    void smoke(s32 type, u32 mode) {
        for (u32 i = 0; i < 32; ++i) {
            const u32 e = unit(i);
            if (!(mem_r32(e) & 0x4000u) || !(mem_r32(sflag(32 + i)) & 1u)) continue;
            if (!(mem_r32s(mem_r32(G_RELATION + 4 * (32 + i)) + 4) < 12289)) continue;
            if (mem_r16s(e + 72) == type) scenery_effect_timed(e + 8, mem_r32(mem_r32(G_SCENE) + 40) + 8 * i, mode);
        }
    }
    if (mission == 8) smoke(65, 0);
    if (mission == 48) smoke(62, 1);
}

/* 800517F4 */
void sim_step4(void)
{
    
    GUEST_FRAME(frame, 24);
    ground_flag_idle();
    ground_units_update();
    ground_move();
}
