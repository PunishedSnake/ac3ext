/*
 * step8.c - translated from upstream AC3-decomp engine/sim/game/step8.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/tls.h"
#include "logic/draw.h"
#include "logic/flares.h"

#define K_FX (0x800BCF90u)

#define K_RECORDER (0x800BD0B8u)

#define K_SEA (0x800BCEB0u)

#define K_CAM_STATE (0x800BD098u)

#define K_PLAYER_FLIGHT (0x800BD090u)

#define K_PUFF_TABLE (0x800247ACu)

/* 8007FDB4 */
u32 pool_take(u32 masks, s32 groups, s32 words)
{
    
    if (groups <= 0) return 0;
    u32 e = masks + 4 * ((u32)(groups));
    const u32 stride = 4 * ((u32)(words)), group_bytes = ((u32)(words)) << 7;
    u32 at = masks;
    for (s32 k = 1;; ++k) {
        const u32 mask = mem_r32(at);
        if (mask != 0xFFFFFFFFu) {
            u32 bit = 1, v = mask | 1u;
            if (mask & 1u) {
                do {
                    bit <<= 1;
                    e += stride;
                } while (mask & bit);
                v = mask | bit;
            }
            mem_w32(at, v);
            return e;
        }
        at += 4;
        e += group_bytes;
        if (k >= groups) return 0;
    }
}

/* 8007DD58 */
u32 recorder_fold_move(u32 rec, u32 base)
{
    
    const u32 h = mem_r32(rec);
    if ((h >> 7) & 3u) return (h >> 7) & 3u;
    const u32 s = base + ((h >> 4) & 0x7E0u);
    mem_w32(s + 8, (mem_r32(rec + 4) & ~0xFFFu));
    mem_w32(s + 12, (mem_r32(rec + 8) & ~0xFFFu));
    mem_w32(s + 16, (mem_r32(rec + 12) & ~0xFFFu));
    mem_w16(s + 24, ((u32)(((s16)(mem_r16(rec + 4) << 4)) >> 2)));
    mem_w16(s + 26, ((u32)(((s16)(mem_r16(rec + 8) << 4)) >> 2)));
    const u32 roll = ((u32)(((s16)(mem_r16(rec + 12) << 4)) >> 2));
    mem_w16(s + 28, roll);
    return roll;
}

/* 8007DC3C */
u32 recorder_fold_state(u32 rec, u32 base)
{
    
    const u32 h = mem_r32(rec);
    const u32 s = base + ((h >> 5) & 0x7E0u);
    switch ((h >> 7) & 7u) {
    case 0: mem_w32(mem_r32(K_RECORDER) + 20, 1); return 1;
    case 1: {
        const u32 flags = (h & 0x10000u) ? (mem_r32(s) | 0x14000u) : (mem_r32(s) & 0xFFFEBFFFu);
        mem_w32(s, flags);
        return flags;
    }
    case 2: {
        mem_w8(s + 4, mem_r8(rec + 2));
        const u32 state = mem_r8(rec + 3);
        mem_w8(s + 5, state);
        return state;
    }
    case 3: mem_w16(s + 6, (h >> 16) & 0x7FFFu); return (h >> 5) & 0x7E0u;
    case 4: {
        s32 v = ((s32)(mem_r8(rec + 1) >> 2));
        if (!v) v = -1;
        const u32 r = mem_r32(K_RECORDER);
        mem_w32(r + 6208, ((u32)(v)));
        mem_w32(r + 6192, 0);
        mem_w32(r + 6196, 0);
        mem_w32(r + 6200, 0);
        return r;
    }
    default: return 0x80020000u;
    }
}

/* 8007DDF4 */
u32 recorder_fold(u32 rec)
{
    
    GUEST_FRAME(f, 24);
    const u32 words = mem_r32(rec) & 15u;
    if (!words) return 1;    /* discard a bad word without folding it as an end marker */
    const u32 kind = (mem_r32(rec) >> 4) & 7u;
    const u32 base = mem_r32(K_RECORDER) + 24;
    if (kind == 0) recorder_fold_state(rec, base);
    else if (kind == 1 && words >= 4) recorder_fold_move(rec, base);
    return words;
}

/* 8007DE64 */
void recorder_drop(s32 n)
{
    
    GUEST_FRAME(f, 40);
    const u32 r = mem_r32(K_RECORDER);
    u32 p = mem_r32(r + 16);
    const u32 end = mem_r32(r + 8);
    if (n > 0) {
        s32 done = 0;
        bool more;
        do {
            if (mem_r32(p) == 1 && mem_r32(r)) mem_w32(r, mem_r32(r) - 1);
            const u32 len = recorder_fold(p);
            p += 4 * len;
            done += ((s32)(len));
            more = done < n;
            if (((s32)(p)) >= ((s32)(end))) {
                p = mem_r32(mem_r32(K_RECORDER) + 4);
                more = done < n;
            }
        } while (more);
    }
    mem_w32(mem_r32(K_RECORDER) + 16, p);
}

/* 8007DF28 */
u32 recorder_alloc(s32 n)
{
    
    GUEST_FRAME(f, 32);
    const u32 r = mem_r32(K_RECORDER);
    const u32 at = mem_r32(r + 12);
    u32 next = at + 4 * ((u32)(n));
    const u32 tail = mem_r32(r + 16);
    if (((s32)(next)) >= mem_r32s(r + 8)) {
        next = mem_r32(r + 4);
        if (!(((s32)(tail)) < ((s32)(at)) && ((s32)(next)) < ((s32)(tail))))
            recorder_drop(n);
    } else if (((s32)(tail)) >= ((s32)(at)) && ((s32)(next)) >= ((s32)(tail)) &&
               mem_r32(mem_r32(K_RECORDER))) {
        recorder_drop(n);
    }
    mem_w32(mem_r32(K_RECORDER) + 12, next);
    return at;
}

/* 8007ECE8 */
u32 record_effect(u32 kind, u32 pos)
{
    
    GUEST_FRAME(f, 32);
    const u32 r = recorder_alloc(3);
    u32 h = mem_r32(r);
    mem_w8(r + 4, kind);
    const u32 w1 = mem_r32(r + 4), w2 = mem_r32(r + 8);
    h = (((h & 0xFFFFFFF0u) | 3u) & 0xFFFFFF8Fu) | 0x30u;
    h &= 0xFFFFFE7Fu;
    mem_w32(r, h);
    mem_w32(r, (h & 0xFFFu) | ((u32)((mem_r32s(pos) >> 12) << 12)));
    mem_w32(r + 4, (w1 & 0xFFFu) | ((u32)((mem_r32s(pos + 4) >> 12) << 12)));
    mem_w32(r + 8, (w2 & 0xFFFu) | ((u32)((mem_r32s(pos + 8) >> 12) << 12)));
    return r;
}

/* 8007ED9C */
u32 record_motion(u32 words, u32 tag, u32 pos, u32 vel)
{
    
    GUEST_FRAME(f, 32);
    const u32 r = recorder_alloc(((s32)(words)));
    u32 h = mem_r32(r);
    u32 a = mem_r32(r + 4) & 0xFFF00000u, b = mem_r32(r + 8) & 0xFFF00000u, c = mem_r32(r + 12) & 0xFFF00000u;
    h = (((h & 0xFFFFFFF0u) | words) & 0xFFFFFF8Fu) | 0x30u;
    h &= 0xFFFFFE7Fu;
    mem_w32(r, h);
    mem_w8(r + 3, tag);
    a |= mem_r32(pos) >> 12;
    b |= mem_r32(pos + 4) >> 12;
    c |= mem_r32(pos + 8) >> 12;
    mem_w32(r + 4, a);
    mem_w32(r + 12, c);
    mem_w32(r + 8, b);
    mem_w32(r + 4, (a & 0xFFFFFu) | ((u32)((mem_r32s(vel) >> 12) << 20)));
    mem_w32(r + 8, (b & 0xFFFFFu) | ((u32)((mem_r32s(vel + 4) >> 12) << 20)));
    mem_w32(r + 12, (mem_r32(r + 12) & 0xFFFFFu) | ((u32)((mem_r32s(vel + 8) >> 12) << 20)));
    return r;
}

/* 800827E0 */
void puff_spawn(u32 pos, u32 vel, u32 kind)
{
    
    GUEST_FRAME(f, 0x88);
    const u32 table = FRAME_AT(f, 0x10);
    for (u32 k = 0; k < 88; k += 4) mem_w32(table + k, mem_r32(K_PUFF_TABLE + k));
    if (kind >= 11) return;
    const u32 p = pool_take(mem_r32(K_FX) + 0x1098, 10, 7);
    if (!p) return;
    const s32 vx = mem_r32s(vel), vy = mem_r32s(vel + 4), vz = mem_r32s(vel + 8);
    mem_w32(p + 4, ((u32)(mem_r32s(pos) - vx - (vx >> 2))));
    mem_w32(p + 8, ((u32)(mem_r32s(pos + 4) - vy - (vy >> 2))));
    mem_w16(p + 0x10, ((u32)(vx >> 8)));
    mem_w16(p + 0x12, ((u32)(vy >> 8)));
    mem_w16(p + 0x14, ((u32)(vz >> 8)));
    mem_w32(p + 12, ((u32)(mem_r32s(pos + 8) - vz - (vz >> 2))));
    const u32 look = mem_r32(table + 8 * kind), look2 = mem_r32(table + 8 * kind + 4);
    const u32 r = ((u32)(lib_rand()));
    mem_w32(p, ((u32)((((s32)(look)) >> 24) << 16)));
    mem_w16(p + 0x16, look2 >> 16);
    mem_w16(p + 0x18, look2);
    mem_w16(p + 0x1A, look + (r & ((look << 8) >> 24)));
}

/* 800829BC */
void puff_spawn_recorded(u32 pos, u32 vel, u32 kind)
{
    
    GUEST_FRAME(f, 32);
    if (kind == 1 && mem_r16(mem_r32(G_SCENE) + 908) != 42) kind = 10;
    mem_w8(record_motion(4, 6, pos, vel) + 2, kind);
    puff_spawn(pos, vel, kind);
}

/* 80082D80 */
void spray_spawn(u32 pos, s32 strength)
{
    
    GUEST_FRAME(f, 40);
    const s32 s = strength + (lib_rand() & 0x3F) - 0x20;
    if (s <= 0) return;
    const u32 p = pool_take(mem_r32(K_FX) + 0x600, 3, 7);
    if (!p) return;
    mem_w32(p, (((u32)((s >> 4) + 4)) << 16) | 1u);
    mem_w32(p + 0x18, (((u32)(s)) << 16) | 0x130u);
    mem_w16(p + 0x16, 0);
    const u32 lz = (u32)sign_bits((u32)s);
    const s32 spread = ((s32)(wrap_shl(1u, 0x1Fu - lz))) - 1;
    const s32 half = ((s32)(wrap_shl(1u, 0x1Eu - lz)));
    const s32 rx = (lib_rand() & spread) - half;
    mem_w32(p + 4, ((u32)(mem_r32s(pos) + (rx << 10))));
    const s32 rz = (lib_rand() & spread) - half;
    mem_w32(p + 12, ((u32)(mem_r32s(pos + 8) + (rz << 10))));
    mem_w32(p + 8, mem_r32(pos + 4));
}

/* 80082E80 */
void water_wake(u32 pos, u32 vel, s32 sea_y)
{
    
    GUEST_FRAME(f, 56);
    if (mem_r32(mem_r32(G_WORLD)) & 0x100u) return;
    const s32 h = ((mem_r32s(pos + 4) - sea_y) >> 12) + 1024;
    if (h < 0) return;
    if ((mem_r32(mem_r32(K_CAM_STATE) + 56) & 0xFu) != 1) return;
    const s32 speed = 16 * length3(mem_r32s(vel) >> 4, mem_r32s(vel + 4) >> 4, mem_r32s(vel + 8) >> 4);
    if (speed <= 35007) return;
    const s32 low = h - (h >> 2);
    s32 k = low + ((speed - 175042) >> 9);
    if (k < 0) return;
    if (k < 1024) k = (4096 - rcos(k)) >> 4;
    if (k < 80) return;
    if (k >= 256) k = 255;
    const u32 at = FRAME_AT(f, 0x10);
    mem_w32(at + 4, ((u32)(sea_y)));
    mem_w32(at, ((u32)(mem_r32s(pos) - 2 * mem_r32s(vel))));
    mem_w32(at + 8, ((u32)(mem_r32s(pos + 8) - 2 * mem_r32s(vel + 8))));
    const u32 r = record_effect(3, at);
    mem_w32(r + 8, (mem_r32(r + 8) & 0xFFFFF00Fu) | (16u * (((u32)(k)) & 0xFFu)));
    spray_spawn(at, k);
}

/* 80084F6C */
void player_exhaust(s32 mission, s32 variant)
{
    
    GUEST_FRAME(f, 48);
    s32 min_speed, min_throttle;
    u32 kind;
    if (mission == 58) {
        min_throttle = 1920;
        min_speed = 30;
        kind = 5;
    } else {
        if (((u32)(variant - 25)) >= 2) return;
        min_throttle = 3072;
        min_speed = 60;
        kind = ((u32)(variant - 19));
    }
    if (mem_r16s(mem_r32(K_PLAYER_FLIGHT) + 6) < min_throttle) return;
    const u32 p = slot(0);
    const u32 vel = p + 56;
    const s32 vx = mem_r32s(vel), vy = mem_r32s(p + 60), vz = mem_r32s(p + 64);
    if (length3(vx >> 12, vy >> 12, vz >> 12) < min_speed) return;
    const s32 x = mem_r32s(p + 8), y = mem_r32s(p + 12), z = mem_r32s(p + 16);
    mem_w32(G_SCRATCH, ((u32)(x)));
    mem_w32(G_SCRATCH + 4, ((u32)(y)));
    mem_w32(G_SCRATCH + 8, ((u32)(z)));
    if (((u32)(variant - 25)) >= 3) {
        mem_w32(G_SCRATCH, ((u32)(x - (vx - (vx >> 2)))));
        mem_w32(G_SCRATCH + 4, ((u32)(y - (vy - (vy >> 2)))));
        mem_w32(G_SCRATCH + 8, ((u32)(z - (vz - (vz >> 2)))));
    }
    puff_spawn_recorded(G_SCRATCH, vel, kind);
}

/* 80084E6C */
void sea_spray(u32 pos, u32 vel)
{
    
    GUEST_FRAME(f, 40);
    const s32 y = mem_r32s(pos + 4), vy = mem_r32s(vel + 4);
    const s32 k = ((y - mem_r32s(mem_r32(K_SEA) + 4)) >> 12) + (vy >> 10);
    if (k < 0) return;
    if (k < (lib_rand() & 0xFFF)) return;
    const s32 x = mem_r32s(pos), z = mem_r32s(pos + 8), vx = mem_r32s(vel), vz = mem_r32s(vel + 8);
    mem_w32(G_SCRATCH + 4, ((u32)(y + vy)));
    mem_w32(G_SCRATCH + 0x14, ((u32)(vy)));
    mem_w32(G_SCRATCH, ((u32)(x + 2 * vx)));
    mem_w32(G_SCRATCH + 8, ((u32)(z + 2 * vz)));
    mem_w32(G_SCRATCH + 0x10, ((u32)(vx)));
    mem_w32(G_SCRATCH + 0x18, ((u32)(vz)));
    if (mem_r32(mem_r32(G_WORLD)) & 2u) puff_spawn_recorded(G_SCRATCH, G_SCRATCH + 0x10, 8);
    else puff_spawn(G_SCRATCH, G_SCRATCH + 0x10, 8);
}

/* 80084D04 */
void particles_update(u32 masks, s32 groups)
{
    
    const u32 base = masks + 4 * ((u32)(groups));
    for (s32 gi = 0; gi < groups; ++gi) {
        const u32 mask_at = masks + 4 * ((u32)(gi));
        u32 bits = mem_r32(mask_at);
        u32 p = base + 4 * 224 * ((u32)(gi));
        for (u32 k = 0; bits; ++k, bits >>= 1, p += 28) {
            if (!(bits & 1u)) continue;
            const s16 age = ((s16)(mem_r16(p) + 1u));
            mem_w16(p, ((u32)(age)));
            if (!(age < mem_r16s(p + 2))) {
                mem_w32(mask_at, mem_r32(mask_at) & ~wrap_shl(1u, k));
                continue;
            }
            const s16 fl = mem_r16s(p + 22);
            if (!(fl & 0xFF)) continue;
            s32 vx = mem_r16s(p + 16) << 8, vy = mem_r16s(p + 18) << 8, vz = mem_r16s(p + 20) << 8;
            const s32 z = mem_r32s(p + 12);
            mem_w32(p + 4, ((u32)(mem_r32s(p + 4) + vx)));
            const s32 y = mem_r32s(p + 8);
            mem_w32(p + 12, ((u32)(z + vz)));
            mem_w32(p + 8, ((u32)(y + vy)));
            if (!(fl & 0x1F)) continue;
            if (fl & 7) {
                const u32 sh = ((u32)(fl & 7));
                vx -= vx >> sh;
                vy -= vy >> sh;
                vz -= vz >> sh;
            }
            const s32 grav = fl & 0x18;
            if (grav == 8) vy += 2218;
            else if (grav == 16) vy += 6656;
            else if (grav) vy += 13312;
            mem_w16(p + 16, ((u32)(vx >> 8)));
            mem_w16(p + 18, ((u32)(vy >> 8)));
            mem_w16(p + 20, ((u32)(vz >> 8)));
        }
    }
}

/* 80089ED8 */
void timed_effects_update(u32 pool)
{
    
    u32 bits = mem_r32(pool);
    u32 e = pool + 4;
    for (u32 i = 0; bits; e += 24, bits >>= 1, ++i) {
        if (!(bits & 1u)) continue;
        const s16 age = ((s16)(mem_r16(e) + 1u));
        mem_w16(e, ((u32)(age)));
        if (age >= mem_r16s(e + 2)) mem_w32(pool, mem_r32(pool) & ~wrap_shl(1u, i));
    }
}

/* 80089D70 */
void callback_effects_update(u32 pool)
{
    
    GUEST_FRAME(f, 48);
    u32 bits = mem_r32(pool);
    if (!bits) return;
    u32 e = pool + 4;
    for (u32 i = 0; bits; bits >>= 1, ++i, e += 20) {
        if (!(bits & 1u)) continue;
        const s16 age = ((s16)(mem_r16(e) + 1u));
        mem_w16(e, ((u32)(age)));
        if (age < mem_r16s(e + 2)) {
            const u32 fn = mem_r32(e + 16);
            if (fn) call_effect(fn, age, e);
        } else {
            mem_w32(pool, mem_r32(pool) & ~wrap_shl(1u, i));
        }
    }
}

void call_effect(u32 fn, s32 age, u32 effect)
{
    if (call_timed_fx(fn, age, effect)) return;
    call_by_address(fn, "effect callback", ((u32)(age)), effect, 0, 0);
}

/* 80082FF0 */
u32 spark_take(void)
{
    
    const u32 fx = mem_r32(K_FX);
    u32 e = fx + 0x3968;
    const u32 mask = mem_r32(fx + 0x3964);
    if (((s32)(mask)) < 0) return 0;
    const u32 both = mask & (mask >> 16);
    u32 bit = 1, v = mask | 1u;
    if (both & 1u) {
        do {
            bit <<= 1;
            e += 0x1C;
        } while (both & bit);
        v = mask | bit;
    }
    mem_w32(fx + 0x3964, v | (bit << 16));
    return e;
}

/* 80083054 */
void spark_add(u32 from, u32 to, u32 size, u32 kind)
{
    
    GUEST_FRAME(f, 40);
    const u32 e = spark_take();
    if (!e) return;
    mem_w16(e, size);
    mem_w16(e + 2, kind);
    for (u32 k = 0; k < 12; k += 4) mem_w32(e + 4 + k, mem_r32(from + k));
    for (u32 k = 0; k < 12; k += 4) mem_w32(e + 16 + k, mem_r32(to + k));
}

/* 80091654 */
void sparks_update(u32 mask_at)
{
    
    u32 lo = mem_r16(mask_at);
    if (!lo) return;
    u32 hi = mem_r16(mask_at + 2);
    u32 bit = 1;
    for (u32 v = lo; v; v >>= 1, bit <<= 1) {
        if (!(v & 1u)) continue;
        if (hi & bit) hi &= ~bit;
        else lo &= ~bit;
    }
    mem_w16(mask_at, lo);
    mem_w16(mask_at + 2, hi);
}

/* 800830DC */
void record_ray(u32 from, u32 to, u32 size, u32 kind)
{
    
    GUEST_FRAME(f, 48);
    s32 dx = mem_r32s(to) - mem_r32s(from), dy = mem_r32s(to + 4) - mem_r32s(from + 4), dz = mem_r32s(to + 8) - mem_r32s(from + 8);
    u32 shift = 0;
    if (((u32)(dx + 0x800000)) > 0x1000000u || dy > 0x800000 || dy < -0x800000 || dz > 0x800000 || dz < -0x800000) {
        dx >>= 4;
        dy >>= 4;
        dz >>= 4;
        shift = 4;
    }
    const u32 v = FRAME_AT(f, 0x10);
    mem_w32(v + 8, ((u32)(dz)));
    mem_w32(v + 4, ((u32)(dy)));
    mem_w32(v, ((u32)(dx)));
    const u32 r = record_motion(5, 1, from, v);
    const u32 w = mem_r32(r + 16);
    mem_w8(r + 2, kind);
    mem_w32(r + 16, (w & 0xFF000000u) | shift | ((size & 0xFFFu) << 12));
}

/* 800831D0 */
void gun_ray(u32 pos, u32 angles, u32 size, u32 view_mode)
{
    
    GUEST_FRAME(f, 96);
    const u32 a = FRAME_AT(f, 0x10), b = FRAME_AT(f, 0x20), hit = FRAME_AT(f, 0x30);
    rot_matrix_yxz(angles, G_SCRATCH);
    load_scratch_rotation();
    s32 px = mem_r32s(pos), py = mem_r32s(pos + 4), pz = mem_r32s(pos + 8);
    const V3 from = in_view(v3(0, -8, 55)), to = in_view(v3(0, 0, 6880));
    mem_w32(a, ((u32)((from.x << 12) + px)));
    mem_w32(a + 4, ((u32)((from.y << 12) + py)));
    mem_w32(a + 8, ((u32)((from.z << 12) + pz)));
    mem_w32(b, ((u32)((to.x << 12) + px)));
    mem_w32(b + 4, ((u32)((to.y << 12) + py)));
    mem_w32(b + 8, ((u32)((to.z << 12) + pz)));
    if (view_mode == 1) {
        const V3 eye = in_view(v3(0, 48, 130));
        px += eye.x << 12;
        py += eye.y << 12;
        pz += eye.z << 12;
    }
    u32 end = hit;
    if (0x7FFFFFFE < terrain_raycast(a, b, hit, G_SCRATCH)) end = b;
    if (mem_r32(mem_r32(G_WORLD)) & 2u) record_ray(a, end, size, view_mode);
    if (view_mode == 1) {
        mem_w32(a, ((u32)(px)));
        mem_w32(a + 4, ((u32)(py)));
        mem_w32(a + 8, ((u32)(pz)));
    }
    spark_add(a, end, size, view_mode);
}

/* 80090148 */
void gun_update(u32 st)
{
    
    GUEST_FRAME(f, 24);
    const s32 n = mem_r32s(st);
    if (n <= 0) return;
    const u32 w = mem_r32(st + 4);
    mem_w32(st, n < ((s32)(w)) >> 16 ? ((u32)(n + 1)) : 0u);
    if ((mem_r32(mem_r32(G_WORLD)) & 2u) && (w & 0xFFFFu) == 5) {
        s32 size = (n - 1) << 6;
        if (!(mem_r32(mem_r32(G_SCENE) + 296) & 0x800u)) {
            size += 256;
            if (size >= 1025) size = 1024;
        }
        const u32 p = slot(0);
        gun_ray(p + 8, p + 24, ((u32)(size)), mem_r32(mem_r32(mem_r32(G_WORLD) + 40) + 80) == 1 ? 1u : 0u);
    }
}

/* 80093B2C */
u32 flash_tile(u32 ot, u32 packet, u32 rect, s32 level)
{
    
    if (level == 0) return packet;
    u32 mode = 1;
    if (level < 0) {
        level = -level;
        mode = 2;
    }
    geom_far(0, 0, 0);
    const u32 run = gr_pos();
    dr_state(0xE1000200u | ((mode & 3u) << 5));
    dr_rect(hazed(0x62FFFFFFu, (s16)(0x1000 - level)), mem_r32(rect), mem_r32(rect + 4));
    return dr_link(ot, run, packet);
}

/* 80084318: a rectangle of noise, from random places of the noise picture,
 * rgb fade / 4096 of the way to nearly black */
void noise_sprites(u32 clut_word, u32 xy, u32 wh, u32 rgb, s32 fade)
{
    
    GUEST_FRAME(f, 64);
    geom_far(0x30, 0x30, 0x30);
    const s32 x0 = ((s16)(xy));
    mem_w32(FRAME_AT(f, 0x10), ((u32)(x0)));
    s32 y = ((s32)(xy)) >> 16;
    const s32 w0 = ((s16)(wh));
    s32 h = ((s32)(wh)) >> 16;
    mem_w32(FRAME_AT(f, 0x14), ((u32)(w0)));
    const u32 color = hazed(rgb, (s16)fade);
    for (; h > 0; h -= 0x30, y += 0x30) {
        s32 w = mem_r32s(FRAME_AT(f, 0x14));
        s32 x = mem_r32s(FRAME_AT(f, 0x10));
        for (; w > 0; w -= 0x20, x += 0x20) {
            GsRect *r = dr_rect(color, dr_pt(x, y), (w < 0x20 ? w : 0x20) | (u32)(h < 0x30 ? h : 0x30) << 16);
            r->uv = (u16)((u32)lib_rand() & (clut_word == 0x4696 ? 0x7C7Eu : 0x7E7Fu));
            r->clut = (u16)clut_word;
        }
    }
}

/* the noise picture's page and window, and back */
static u32 noise_open(u32 page, u32 window)
{
    const u32 run = gr_pos();
    dr_state(page);
    dr_state(window);
    return run;
}
static u32 noise_close(u32 ot, u32 packet, u32 run)
{
    dr_state(0xE1000220u);
    dr_state(0xE2000000u);
    return dr_link(ot, run, packet);
}

u32 noise_screen(u32 ot, u32 packet, s32 level, u32 rgb)
{
    if (level == 0) return packet;
    u32 mode = 1;
    if (level < 0) {
        mode = 2;
        level = -level;
    }
    const u32 run = noise_open((mode << 5) | 0xE1000218u, 0xE20C4318u);
    noise_sprites(0x46D6, 0xFF88FF60u, 0xF00140u, rgb, 0x1000 - level);
    return noise_close(ot, packet, run);
}

/* 80084474 */
u32 noise_overlay(u32 ot, u32 packet, s32 level)
{
    
    GUEST_FRAME(f, 32);
    return noise_screen(ot, packet, level, 0x66838383u);
}

/* 8008488C */
u32 noise_overlay_green(u32 ot, u32 packet, s32 level)
{
    
    GUEST_FRAME(f, 32);
    return noise_screen(ot, packet, level, 0x66008300u);
}

/* 800846CC */
u32 noise_rect_1(u32 ot, u32 packet, u32 rect, u32 level)
{
    
    GUEST_FRAME(f, 32);
    if (mem_r16s(rect + 4) <= 0 || mem_r16s(rect + 6) <= 0) return packet;
    const u32 run = noise_open(0xE1000218u, 0xE20C6318u);
    noise_sprites(0x4696, mem_r32(rect), mem_r32(rect + 4), 0x64838383u, (s32)level);
    return noise_close(ot, packet, run);
}

/* 800847A8 (the loading screens') */
u32 noise_rect_0(u32 ot, u32 packet, u32 rect, s32 level)
{
    GUEST_FRAME(f, 0x20);
    if (mem_r16s(rect + 4) <= 0 || mem_r16s(rect + 6) <= 0) return packet;
    const u32 run = noise_open(0xE1000218u, 0xE20C4318u);
    noise_sprites(0x46D6, mem_r32(rect), mem_r32(rect + 4), 0x64838383u, 0x1000 - level);
    return noise_close(ot, packet, run);
}

/* 80084560: noise coming in from black: its palette written first, the
 * brightest n of 16 colours in it */
u32 noise_fade(u32 ot, u32 packet, s32 level)
{
    GUEST_FRAME(f, 32);
    const s32 n = level >> 8;
    if (n <= 0) return packet;
    const u32 run = gr_pos();
    dr_state(0xE6000000u);
    uint32_t *palette = dr_upload(0x010001D0u, 0x00010010u);
    for (s32 i = 0; palette && i < 16; i += 2) palette[i / 2] = (i < 16 - n ? 0u : 0x8000u) | (i + 1 < 16 - n ? 0u : 0x80000000u);
    dr_state(0xE1000238u);
    dr_state(0xE20C4318u);
    noise_sprites(0x401D, 0xFF88FF60u, 0xF00140u, 0x64838383u, 0);
    return noise_close(ot, packet, run);
}

/* The port's two, for any part of a screen. In front of all of it by much / 16
 * of its dots, in all greys; the palette is noise_fade's. */
void noise_dissolve(u32 ot, u32 xy, u32 wh, s32 much)
{
    if (much <= 0) return;
    const u32 run = gr_pos();
    dr_state(0xE6000000u);
    uint32_t *palette = dr_upload(0x010001D0u, 0x00010010u);
    for (u32 i = 0; palette && i < 16; i += 2) {
        u32 two = 0;
        for (u32 k = 0; k < 2; ++k) if ((s32)(i + k) >= 16 - much) two |= (0x8000u | ((i + k) * 7 & 15u) * 2u * 0x421u) << 16 * k;
        palette[i / 2] = two;
    }
    dr_state(0xE1000238u);
    dr_state(0xE20C4318u);
    noise_sprites(0x401D, xy, wh, 0x64838383u, 0);
    noise_close(ot, 0, run);
}
/* ... and added to what is there */
void noise_over(u32 ot, u32 xy, u32 wh, s32 level)
{
    const u32 run = noise_open(0xE1000238u, 0xE20C4318u);
    noise_sprites(0x46D6, xy, wh, 0x66838383u, 0x1000 - level);
    noise_close(ot, 0, run);
}

/* 800928F4 */
void screen_flash_update(u32 st)
{
    
    GUEST_FRAME(f, 32);
    if (!mem_r32(st)) return;
    const s32 t = mem_r16s(st + 6);
    if (!(t < 0x31)) {
        mem_w32(st, 0);
        return;
    }
    mem_w16(st + 6, ((u32)(t + 1)));
    if (((u32)(t - 4)) < 0xD) {
        const u32 size = t < 8 ? ((u32)(8 - t)) << 8 : ((u32)(t - 8)) << 6;
        spark_add(st + 0x20, st + 0x14, size & 0xFFFFu, 2);
    }
    if (((u32)(t - 4)) < 5) {
        const s32 level = ((s32)(wrap_sar(0x400, ((u32)(t - 4))))) + 0x100;
        mem_w16(G_SCRATCH, ((u32)(-160)));
        mem_w16(G_SCRATCH + 2, ((u32)(-120)));
        mem_w16(G_SCRATCH + 4, 0x140);
        mem_w16(G_SCRATCH + 6, 0xF0);
        const u32 w = mem_r32(G_WORLD);
        const u32 p = flash_tile(mem_r32(w + 16) + 8, mem_r32(w + 20), G_SCRATCH, level);
        mem_w32(mem_r32(G_WORLD) + 20, p);
    }
    if (t == 9) {
        const u32 e = pool_take(mem_r32(K_FX) + 0x33C0, 1, 6);
        if (e) {
            mem_w16(e, 0);
            mem_w16(e + 2, ((u32)((lib_rand() & 7) + 0x3C)));
            mem_w32(e + 4, mem_r32(st + 8));
            mem_w32(e + 8, mem_r32(st + 12));
            const u32 z = mem_r32(st + 16);
            mem_w16(e + 0x10, 0x400);
            mem_w16(e + 0x12, 0);
            mem_w16(e + 0x14, 1);
            mem_w32(e + 12, z);
            mem_w16(e + 0x16, ((u32)((lib_rand() & 0xFF) + 0x7D0)));
        }
    }
    if (t < 16) return;
    const s32 k = (0x30 - t) << 5;
    const s32 r = lib_rand();
    const u32 w = mem_r32(G_WORLD);
    const u32 p = noise_overlay(mem_r32(w + 16) + 8, mem_r32(w + 20), k + (r & 0x1FF));
    mem_w32(mem_r32(G_WORLD) + 20, p);
}

/* 800850D8 */
void sim_step8(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 world = mem_r32(G_WORLD);
    if (mem_r32(world) & 2u) {
        const u32 p = slot(0);
        water_wake(p + 8, p + 56, -mem_r32s(mem_r32(K_SEA) + 4));
        if (mem_r16s(slot(0) + 78) > 0)
            player_exhaust(mem_r16s(mem_r32(G_SCENE) + 908), mem_r16s(mem_r32(G_SCENE) + 910));
    }
    if (mem_r16(mem_r32(G_SCENE) + 908) == 42 && mem_r16s(slot(0) + 78) > 0) sea_spray(slot(0) + 8, slot(0) + 56);
    flares_tick();
    tls_tick();
    callback_effects_update(mem_r32(K_FX) + 14020);
    particles_update(mem_r32(K_FX) + 1536, 3);
    particles_update(mem_r32(K_FX) + 4248, 10);
    timed_effects_update(mem_r32(K_FX) + 13248);
    gun_update(mem_r32(K_FX) + 14664);
    sparks_update(mem_r32(K_FX) + 14692);
    screen_flash_update(mem_r32(K_FX) + 15144);
}
