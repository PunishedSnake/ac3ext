/*
 * weapons.c - translated from upstream AC3-decomp engine/sim/game/weapons.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "logic/dogfight.h"
#include "logic/flares.h"
#include "ac3/tile_model.h"

#define K_HIT_NORMAL (0x800BD0C0u)

#define K_HIT_FLAGS (0x800BD0C4u)

#define K_SIDE_NORMALS (0x800245C8u)

static u32 weapons_base(void)
{ return mem_r32(G_WEAPONS); }

u32 record_weapon(u32 kind, u32 slot_i, u32 a3, u32 a4, u32 a5)
{
    static const u32 kWrappers[4] = {0x8007E8C4u, 0x8007E900u, 0x8007E930u, 0x8007E968u};
    GUEST_FRAME(wrapper, 32);
    mem_w32(FRAME_AT(wrapper, 0x10), a5);
    return record_weapon_kind(kind, slot_i, a3, a4, a5);
}

/* 8007E2B0 */
u32 record_weapon_kind(u32 kind, u32 slot_i, u32 a3, u32 a4, u32 a5)
{
    
    GUEST_FRAME(f, 88);
    void pack(u32 obj, u32 at) {
        const u32 y = ((((u32)(mem_r16(obj + 18))) >> 2) & 0xFFFu) | ((u32)((mem_r32s(obj + 4) >> 12) << 12));
        const u32 az = ((u32)(mem_r16(obj + 20)));
        const s32 z = mem_r32s(obj + 8);
        mem_w32(at, ((((u32)(mem_r16(obj + 16))) >> 2) & 0xFFFu) | ((u32)((mem_r32s(obj) >> 12) << 12)));
        mem_w32(at + 4, y);
        mem_w32(at + 8, ((az >> 2) & 0xFFFu) | ((u32)((z >> 12) << 12)));
    }
    u32 out = ((s32)(kind)) < 2 ? 1u : 3u;
    switch (kind) {
    case 0: {
        const u32 r = recorder_alloc(6);
        out = r;
        mem_w32(r + 20, a5);
        mem_w32(r, (mem_r32(r) & 0xFFFF0000u) | 0x26u | ((slot_i & 0x7Fu) << 9));
        const s32 vy = mem_r32s(a4 + 4), vz = mem_r32s(a4 + 8) >> 6;
        mem_w16(r + 2, ((u32)(mem_r32s(a4) >> 6)));
        mem_w16(r + 6, ((u32)(vz)));
        mem_w16(r + 4, ((u32)(vy >> 6)));
        pack(a3, r + 8);
        break;
    }
    case 1: {
        const u32 r = recorder_alloc(1);
        out = r;
        const u32 v = (mem_r32(r) & 0xFFFFFE00u) | 0xA1u;
        mem_w32(r, (v & 0xFFFF01FFu) | ((slot_i & 0x7Fu) << 9));
        break;
    }
    case 2: {
        const u32 r = recorder_alloc(4);
        out = r;
        mem_w32(r, (mem_r32(r) & 0xFFFF0000u) | 0x124u | ((slot_i & 0x7Fu) << 9));
        mem_w16(r + 2, a3);
        pack(a4, r + 4);
        break;
    }
    case 3: {
        const u32 r = recorder_alloc(1);
        out = r;
        const u32 v = (mem_r32(r) & 0xFFFFFE00u) | 0x1A1u;
        mem_w32(r, (v & 0xFFFF01FFu) | ((slot_i & 0x7Fu) << 9));
        break;
    }
    default: break;
    }
    return out;
}

/* 80068454 */
void damage_queue_add(u32 owner, u32 target_flags, u32 kind, s32 delay)
{
    
    const u32 w = weapons_base();
    const u32 mask = mem_r32(w + 13280);
    if (mask == 0xFFFFFFFFu) return;
    u32 k = 0;
    if (mask & 1u) {
        k = 1;
        while (mask & wrap_shl(1u, k)) ++k;
    }
    const u32 e = w + 12 * k + 13284;
    mem_w32(w + 13280, mask | wrap_shl(1u, k));
    mem_w16(e, ((u32)(delay)));
    mem_w16(e + 2, kind);
    mem_w32(e + 4, target_flags);
    mem_w32(e + 8, owner);
}

/* 800684D4 */
void damage_queue_update(void)
{
    
    const u32 w = weapons_base();
    u32 mask = mem_r32(w + 13280);
    if (!mask) return;
    for (u32 i = 0; i < 32; ++i) {
        if (!(mask & wrap_shl(1u, i))) continue;
        const u32 e = w + 13284 + 12 * i;
        const s16 d = ((s16)(mem_r16(e) - 1u));
        mem_w16(e, ((u32)(d)));
        if (d >= 0) continue;
        const u32 t = slot(mem_r32(e + 4) & 0x3Fu);
        mask &= ~wrap_shl(1u, i);
        const u32 tf = mem_r32(t);
        if ((tf & 0x4200u) == 0x4200u && !(tf & mem_r32(e + 8) & 0x1C0u)) {
            mem_w32(t + 84, mem_r32(t + 84) | mem_r16(e + 2));
            mem_w32(t + 80, mem_r32(e + 8));
        }
    }
    mem_w32(weapons_base() + 13280, mask);
}

/* 8006A978 */
void blast_damage(u32 obj, s32 radius)
{
    
    GUEST_FRAME(f, 56);
    const s32 reach = ((s32)(3u * ((u32)(radius))));
    const s32 x = mem_r32s(obj + 28), y = mem_r32s(obj + 32), z = mem_r32s(obj + 36);
    const u32 team = mem_r32(obj + 108) & 0x1C0u;
    for (u32 i = 0; i < 64; ++i) {
        const u32 e = slot(i);
        const u32 ef = mem_r32(e);
        if ((ef & 0x4200u) != 0x4200u || (ef & team)) continue;
        s32 dx = ((s32)(mem_r32(e + 8) - ((u32)(x)))) >> 12;
        s32 dy = ((s32)(mem_r32(e + 12) - ((u32)(y)))) >> 12;
        s32 dz = ((s32)(mem_r32(e + 16) - ((u32)(z)))) >> 12;
        dx = dx < 0 ? -dx : dx;
        dy = dy < 0 ? -dy : dy;
        dz = dz < 0 ? -dz : dz;
        if (!(reach >= dx + dy + dz + mem_r16s(e + 74))) continue;
        const s32 d = vec_distance(e + 8, obj + 28);
        if (radius >= d) {
            const s32 divisor = mem_r32s(obj + 160);
            if (!divisor) unported(0x8006AA8Cu, "blast delay division by zero");
            if (divisor == -1 && d == (-2147483647 - 1))
                unported(0x8006AAA4u, "blast delay division overflow");
            missile_cam_hit(obj, e);
            damage_queue_add(mem_r32(obj + 108), ef, mem_r16(obj + 26), ((s32)(wrap_div(d, mem_r32s(obj + 160)).lo)));
        }
    }
}

/* 8006AAFC */
void direct_damage(u32 obj)
{
    
    GUEST_FRAME(f, 24);
    if (mem_r32(obj) & 1u) return;
    const u32 tf = mem_r32(slot(mem_r32(obj + 112) & 0x3Fu));
    if ((tf & 0x4200u) != 0x4200u) return;
    const u32 owner = mem_r32(obj + 108);
    if (tf & 0xFFFFu & owner & 0x1C0u) return;
    const s32 blastSize = mem_r32s(obj + 156), divisor = mem_r32s(obj + 160);
    if (!divisor) unported(0x8006AB7Cu, "direct delay division by zero");
    if (divisor == -1 && blastSize == (-2147483647 - 1))
        unported(0x8006AB94u, "direct delay division overflow");
    missile_cam_hit(obj, slot(mem_r32(obj + 112) & 0x3Fu));
    damage_queue_add(owner, tf, mem_r16(obj + 26), ((s32)(wrap_div(mem_r32s(obj + 156), mem_r32s(obj + 160)).lo)));
}

void weapon_thrust(u32 w, u32 accel_at)
{
    if (mem_r32s(w + 80) < mem_r32s(w + 128)) mem_w32(w + 96, mem_r32(w + 96) + mem_r32(accel_at));
    mem_w32(w + 80, mem_r32(w + 96) + mem_r32(w + 100));
}

void weapon_level_roll(u32 w)
{
    if (!(mem_r32(w) & 8u)) return;
    const s32 roll = mem_r16s(w + 48);
    const s32 lim = 4 * mem_r16s(w + 124);
    if (lim >= (roll < 0 ? -roll : roll)) {
        mem_w16(w + 92, 0u - mem_r16(w + 48));
        mem_w32(w, mem_r32(w) & ~8u);
    } else {
        mem_w16(w + 92, ((u32)(roll >= 0 ? -lim : lim)));
    }
    mem_w32(w, mem_r32(w) | 0x2000u);
}

/* 8006903C */
void wpn_dropped_then_thrust(u32 w)
{
    
    const s16 ph = mem_r16s(w + 8);
    if (ph == 1 || ph == 0) {
        if (ph == 0) mem_w16(w + 8, 1);
        if (mem_r16s(w + 126) < mem_r16s(w + 10)) {
            if (mem_r32(w) & 1u) {
                mem_w16(w + 8, mem_r16(w + 8) + 1u);
            } else {
                mem_w8(w + 4, 1);
                mem_w16(w + 8, 0);
                mem_w16(w + 10, 0xFFFF);
            }
        }
        const u32 thrust = mem_r32(w + 96) + mem_r32(w + 132);
        mem_w32(w + 96, thrust);
        mem_w32(w + 80, thrust + mem_r32(w + 100));
        mem_w32(w, mem_r32(w) | 0x4000u);
    }
    weapon_level_roll(w);
}

/* 80069158 */
void wpn_dropped_falling(u32 w)
{
    
    const s32 ph = mem_r16s(w + 8);
    if (ph == 1 || (ph < 2 && mem_r16(w + 8) == 0)) {
        if (ph != 1) mem_w16(w + 8, mem_r16(w + 8) + 1u);
        if (mem_r16s(w + 126) < mem_r16s(w + 10)) {
            if (mem_r32(w) & 1u) {
                mem_w16(w + 8, mem_r16(w + 8) + 1u);
            } else {
                mem_w8(w + 4, 1);
                mem_w16(w + 8, 0);
                mem_w16(w + 10, 0xFFFF);
            }
            mem_w32(w + 76, 0);
        }
        if (mem_r16s(w + 10) >= 7) weapon_thrust(w, w + 132);
        else mem_w32(w + 76, mem_r32(w + 76) + 669u);
        mem_w32(w, mem_r32(w) | 0x4000u);
    }
    weapon_level_roll(w);
}

/* 80069D18 */
void wpn_bomb(u32 w)
{
    
    if (mem_r16(w + 8)) {
        if (mem_r16(w + 8) != 1) return;
    } else {
        mem_w16(w + 8, mem_r16(w + 8) + 1u);
    }
    const bool steep = mem_r16s(w + 44) < -2047;
    mem_w32(w + 60, mem_r32(w + 60) + 669u);
    if (!steep) mem_w16(w + 44, mem_r16(w + 44) - 32u);
}

/* 80069F48 */
void wpn_rocket(u32 w)
{
    
    if (mem_r16(w + 8)) {
        if (mem_r16(w + 8) != 1) return;
    } else {
        mem_w16(w + 8, mem_r16(w + 8) + 1u);
    }
    weapon_thrust(w, w + 132);
    mem_w32(w, mem_r32(w) | 0x4000u);
}

/* 80069D6C */
void wpn_inert(u32 w)
{
    
    if (!mem_r16(w + 8)) mem_w16(w + 8, 1);
}

void wpn_homing(u32 w, bool may_skip_lead)
{
    GUEST_FRAME(f, 40);
    const u32 lead = FRAME_AT(f, 0x10);
    const s32 speed = mem_r32s(w + 80);
    if (speed == -1 && (mem_r32(w + 104) << 12) == 0x80000000u)
        unported(may_skip_lead ? 0x8006951Cu : 0x80069AECu, "missile lead division overflow");
    s32 t = 1;
    if (speed) t = ((s32)(wrap_div(((s32)(((u32)(mem_r32(w + 104))) << 12)), speed).lo));
    if (may_skip_lead && (mem_r32(w) & 0x100u)) t = 0;
    if (!flares_lead(w, lead)) {
        const u32 tv = mem_r32(w + 120), tp = mem_r32(w + 116);
        const u32 arrival = ((u32)(t));
        const u32 leadY = mem_r32(tv + 4) * arrival, leadZ = mem_r32(tv + 8) * arrival;
        mem_w32(lead, mem_r32(tp) + mem_r32(tv) * arrival);
        mem_w32(lead + 4, mem_r32(tp + 4) + leadY);
        mem_w32(lead + 8, mem_r32(tp + 8) + leadZ);
    }
    const s32 d = steer_to(w + 28, lead, w + 88);
    const s32 lim = cloud_turn(w, mem_r16s(w + 124));
    mem_w32(w + 104, ((u32)(d)));
    mem_w16(w + 92, 0);
    void clamp(u32 at) {
        const s32 v = mem_r16s(at);
        mem_w16(at, ((u32)(v < -lim ? -lim : lim < v ? lim : v)));
    }
    clamp(w + 88);
    clamp(w + 90);
    if (mem_r32s(w + 80) < mem_r32s(w + 128)) mem_w32(w + 96, mem_r32(w + 96) + mem_r32(w + 136));
    mem_w32(w + 80, mem_r32(w + 96) + mem_r32(w + 100));
    mem_w32(w, mem_r32(w) | 0x5000u);
    weapon_level_roll(w);
}

void wpn_cruise(u32 w)
{
    weapon_cruise(w);
}

/* 80068E28 */
u32 submunition_spawn(u32 owner, u32 pos, u32 vel, u32 target)
{
    
    GUEST_FRAME(f, 32);
    const u32 o = weapon_alloc(owner, pos, vel, ((s32)(target)));
    if (!o) return 0;
    const u32 b53 = mem_r8(o + 53);
    mem_w16(o + 26, 256);
    mem_w8(o + 52, 2);
    mem_w16(o + 6, 4);
    mem_w8(o + 5, 0);
    mem_w8(o + 53, b53 | 0x18u);
    mem_w16(o + 126, ((u32)(lib_rand() & 3)));
    mem_w16(o + 48, mem_r16(o + 48) - 512u + ((u32)(lib_rand() & 0x3FF)));
    if (target & 0x20u) {
        mem_w16(o + 24, 150);
        mem_w16(o + 124, 24);
        mem_w32(o + 132, 4096);
        mem_w32(o + 136, 4096);
        mem_w32(o + 156, 640);
        const u32 fl = mem_r32(o);
        mem_w32(o + 128, 245760);
        mem_w32(o + 160, 192);
        mem_w32(o, fl | 0x10u);
    } else {
        mem_w16(o + 24, 240);
        mem_w16(o + 124, 48);
        mem_w32(o + 132, 512);
        mem_w32(o + 128, 450560);
        mem_w32(o + 136, 3072);
    }
    return o;
}

void wpn_cluster(u32 w)
{
    weapon_split(w);
}

void wpn_explode(u32 w)
{
    weapon_explode(w);
}

void wpn_blast(u32 w, u32 size, u32 ground_sound)
{
    weapon_blast(w, size, ground_sound);
}

void wpn_explode_on_target(u32 w)
{
    weapon_explode_target(w);
}

/* 800694CC */
void call_weapon_handler(u32 fn, u32 w)
{
    switch (fn) {
    case 0x8006903Cu: wpn_dropped_then_thrust(w); break;
    case 0x80069158u: wpn_dropped_falling(w); break;
    case 0x80069D18u: wpn_bomb(w); break;
    case 0x80069F48u: wpn_rocket(w); break;
    case 0x80069D6Cu: wpn_inert(w); break;
    case 0x800694CCu:  wpn_homing(w, true); break;
    case 0x800692C4u:  wpn_homing(w, true); break;
    case 0x800696D4u: wpn_cruise(w); break;
    case 0x80069900u: wpn_cluster(w); break;
    case 0x80069A9Cu:  wpn_homing(w, false); break;
    case 0x80069C8Cu: wpn_explode(w); break;
    case 0x80069D88u:  wpn_blast(w, 0, 37); break;
    case 0x80069E10u: wpn_explode_on_target(w); break;
    case 0x80069EC0u:  wpn_blast(w, 1, 29); break;
    case 0x80069FC0u: break;
    default: call_by_address(fn, "weapon behaviour", w, 0, 0, 0); break;
    }
}

/* 80069FC8 */
void weapons_behave(void)
{
    
    GUEST_FRAME(f, 56);
    const u32 mask = mem_r32(weapons_base() + 5448);
    if (!mask) return;
    for (u32 i = 0; i < 32; ++i) {
        if (!(mask & wrap_shl(1u, i))) continue;
        const u32 w = weapons_base() + 200 + 164 * i;
        const u32 kind = mem_r8(w + 4);
        u32 fn;
        if (kind == 1) fn = mem_r32(0x800B2C94u + 4 * mem_r8(w + 6));
        else if (kind == 2) fn = mem_r32(0x800B2CA8u + 4 * mem_r8(w + 7));
        else if (kind == 0) fn = mem_r32(0x800B2C80u + 4 * mem_r8(w + 5));
        else fn = 0x80069FC0u;
        call_weapon_handler(fn, w);
        mem_w16(w + 10, mem_r16(w + 10) + 1u);
    }
}

/* 8006ABB8 */
void weapons_move(void)
{
    
    const u32 mask = mem_r32(weapons_base() + 5448);
    if (!mask) return;
    for (u32 i = 0; i < 32; ++i) {
        if (!(mask & wrap_shl(1u, i))) continue;
        const u32 p = weapons_base() + 236 + 164 * i;
        const u32 vy = mem_r32(p + 24), vz = mem_r32(p + 28);
        mem_w32(p - 8, mem_r32(p - 8) + mem_r32(p + 20));
        const u32 z = mem_r32(p) + vz;
        mem_w32(p - 4, mem_r32(p - 4) + vy);
        mem_w32(p, z);
    }
}

/* 8006AC34 */
void weapons_expire(void)
{
    
    GUEST_FRAME(f, 56);
    const u32 w0 = weapons_base();
    u32 mask = mem_r32(w0 + 5448);
    if (!mask) return;
    for (u32 i = 0; i < 32; ++i) {
        const u32 bit = wrap_shl(1u, i);
        const u32 w = weapons_base() + 200 + 164 * i;
        if (!(mask & bit)) continue;
        u32 fl = mem_r32(w);
        if (fl & 0x2000u) {
            fl &= ~0x2000u;
            mem_w16(w + 48, mem_r16(w + 48) + mem_r16(w + 92));
        }
        if (fl & 0x1000u) {
            attitude_integrate(w + 44, w + 88);
            fl &= ~0x1000u;
        }
        if (fl & 0x4000u) {
            rotate_by_angles(w + 72, w + 44, w + 56);
            fl &= ~0x4000u;
        }
        if (fl & 0x40u) puff_spawn_recorded(w + 28, w + 56, 0);
        if (fl & 0x80u) puff_spawn_recorded(w + 28, w + 56, 1);
        mem_w32(w, fl);
        const s16 life = ((s16)(mem_r16(w + 24) - 1u));
        mem_w16(w + 24, ((u32)(life)));
        if (life >= 0) {
            if (mem_r32(w + 108) & 0x2000u) record_weapon(2, i, ((u32)(mem_r16s(w + 52))), w + 28, 0);
            continue;
        }
        if (mem_r32(w) & 0x10u) blast_damage(w, mem_r32s(w + 156));
        if (mem_r32(w) & 0x20u) direct_damage(w);
        if (mem_r32(w + 108) & 0x2000u) record_weapon(3, i, 0, 0, 0);
        const u32 owner_count = weapons_base() + (mem_r32(w + 108) & 0x3Fu) + 72;
        mem_w8(owner_count, mem_r8(owner_count) - 1u);
        const u32 target = mem_r32(w + 112);
        mask &= ~bit;
        if (target == 0xFFFFFFFFu) continue;
        const u32 locks = weapons_base() + (target & 0x3Fu) + 136;
        const u32 n = (mem_r8(locks) - 1u) & 0xFFu;
        mem_w8(locks, n);
        if (n) continue;
        const u32 tb = wrap_shl(1u, target & 0x1Fu);
        if (target & 0x20u) mem_w32(weapons_base() + 4, mem_r32(weapons_base() + 4) & ~tb);
        else mem_w32(weapons_base(), mem_r32(weapons_base()) & ~tb);
        if (!(mem_r8(w) & 2u)) {
            const u32 te = slot(target & 0x3Fu);
            const u32 hits = mem_r32(te + 84);
            if (!(hits & 0x7FC0u)) {
                mem_w32(te + 84, hits | 0x8000u);
                mem_w32(te + 80, mem_r32(w + 108));
            }
        }
    }
    mem_w32(weapons_base() + 5448, mask);
}

static u32 hit_candidates(u32 radii)
{
    u32 n = 0, at = G_SCRATCH;
    for (u32 i = 0; i < 64; ++i) {
        const u32 e = slot(i);
        const u32 ef = mem_r32(e);
        if ((ef & 0x4200u) != 0x4200u) continue;
        ++n;
        const s32 r = mem_r16s(e + 0x4A);
        mem_w32(at, ((u32)(mem_r32s(e + 8) >> 12)));
        mem_w32(at + 4, ((u32)(mem_r32s(e + 12) >> 12)));
        mem_w32(at + 8, ((u32)(mem_r32s(e + 16) >> 12)));
        mem_w32(at + 12, ef);
        at += 16;
        mem_w32(radii, ((u32)(3 * r)));
        mem_w32(radii + 4, ((u32)(r * r)));
        radii += 8;
    }
    return n;
}

static bool sphere_hit(u32 k, u32 radii, s32 x, s32 y, s32 z, s32 reach, s32 reach_sq9, u32 squareScratch)
{
    const u32 at = G_SCRATCH + 16 * k;
    const s32 dx = mem_r32s(at) - x, dz = mem_r32s(at + 8) - z, dy = mem_r32s(at + 4) - y;
    const s32 man = (dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy) + (dz < 0 ? -dz : dz);
    if (wrap_add(mem_r32s(radii + 8 * k), reach) < man) return false;
    const s32 ySquared = wrap_mul(dy, dy);
    mem_w32(squareScratch, ((u32)(ySquared)));
    const s32 distanceSquared = wrap_add(wrap_add(wrap_mul(dx, dx), ySquared), wrap_mul(dz, dz));
    return wrap_add(mem_r32s(radii + 8 * k + 4), reach_sq9) >= distanceSquared;
}

/* Legacy fix (BUG FIXES setting): the original tests only where a weapon
 * will be after this frame, with a little slack, so a fast missile can jump
 * past a small target (helicopters, the launchers on Megafloat) between two
 * frames: the "ghost" hits the game is known for. This tests the whole step:
 * the distance from the target's centre to the segment the weapon travels. */
static bool swept_hit(u32 k, u32 radii, s32 x0, s32 y0, s32 z0, s32 x1, s32 y1, s32 z1)
{
    const u32 at = G_SCRATCH + 16 * k;
    const s32 cx = mem_r32s(at) - x0, cy = mem_r32s(at + 4) - y0, cz = mem_r32s(at + 8) - z0;
    const s32 dx = x1 - x0, dy = y1 - y0, dz = z1 - z0;
    const s32 abs_c = (cx < 0 ? -cx : cx) + (cy < 0 ? -cy : cy) + (cz < 0 ? -cz : cz);
    const s32 abs_d = (dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy) + (dz < 0 ? -dz : dz);
    if (abs_c > mem_r32s(radii + 8 * k) + abs_d) return false;   /* far from the whole step (3r bound) */
    const float fx = (float)dx, fy = (float)dy, fz = (float)dz;
    const float len2 = fx * fx + fy * fy + fz * fz;
    float t = (float)cx * fx + (float)cy * fy + (float)cz * fz;
    if (len2 <= 0.0f || t <= 0.0f) return false;   /* behind the start: the original test covers it */
    t = t > len2 ? 1.0f : t / len2;
    const float ex = (float)cx - fx * t, ey = (float)cy - fy * t, ez = (float)cz - fz * t;
    return ex * ex + ey * ey + ez * ez <= (float)mem_r32s(radii + 8 * k + 4);
}

/* 8006A11C */
void weapons_collide(void)
{
    
    GUEST_FRAME(f, 0x2A8);
    const u32 radii = FRAME_AT(f, 0x18), models = FRAME_AT(f, 0x218), end_pt = FRAME_AT(f, 0x258), hit = FRAME_AT(f, 0x268);
    const u32 mask = mem_r32(weapons_base() + 0x1548);
    mem_w32(FRAME_AT(f, 0x278), mask);
    u32 n_models = 0;
    if (!mask) return;
    const u32 n = hit_candidates(radii);
    u32 s4 = g_ac3.saved_s4;
    for (u32 i = 0; i < 32; ++i) {
        if (!(mask & wrap_shl(1u, i))) continue;
        const u32 w = weapons_base() + 200 + 164 * i;
        const s32 vx = mem_r32s(w + 56), vy = mem_r32s(w + 60), vz = mem_r32s(w + 64);
    s32 magnitude(s32 value) { return value < 0 ? wrap_neg(value) : value; }
        const s32 reach = wrap_add(wrap_add(magnitude(vx), magnitude(vy)), magnitude(vz)) >> 13;
        const s32 ny = wrap_add(mem_r32s(w + 32), vy) >> 12;
        const s32 nx = wrap_add(mem_r32s(w + 28), vx) >> 12;
        const s32 nz = wrap_add(mem_r32s(w + 36), vz) >> 12;
        const s32 reach9 = wrap_mul(reach, reach) / 9;
        if (!n) continue;
        s4 = ~(mem_r32(w + 108) & 0x1C0u) & 0x1C0u;
        for (u32 k = 0; k < n; ++k) {
            const u32 ef = mem_r32(G_SCRATCH + 16 * k + 12);
            if (!(ef & s4)) continue;
            if (!sphere_hit(k, radii, nx, ny, nz, reach, reach9, FRAME_AT(f, 0x27C)) &&
                !(g_setting[SET_FIXES] && swept_hit(k, radii, mem_r32s(w + 28) >> 12, mem_r32s(w + 32) >> 12,
                                                    mem_r32s(w + 36) >> 12, nx, ny, nz)))
                continue;
            const u32 e = slot(ef & 0x3Fu);
            if (ef & 0x1800u) {
                mem_w32(models + 8 * n_models, w);
                mem_w32(models + 8 * n_models + 4, e);
                if (n_models < 8) ++n_models;
                continue;
            }
            missile_cam_hit(w, e);
            mem_w32(e + 84, mem_r32(e + 84) | mem_r16(w + 26));
            mem_w32(e + 80, mem_r32(w + 108));
            const u32 ox = mem_r32(w + 56), oy = mem_r32(w + 60), oz = mem_r32(w + 64);
            mem_w32(w + 28, ((u32)(nx)) << 12);
            mem_w32(w + 32, ((u32)(ny)) << 12);
            mem_w32(w + 36, ((u32)(nz)) << 12);
            mem_w32(w + 56, 0);
            mem_w32(w + 60, 0);
            mem_w32(w + 64, 0);
            mem_w32(w + 140, ox);
            mem_w32(w + 144, oy);
            mem_w32(w + 148, oz);
            mem_w32(w, mem_r32(w) | 2u);
            mem_w16(w + 24, 0);
            mem_w8(w + 4, 2);
            mem_w16(w + 8, 0);
            mem_w16(w + 10, 0);
        }
    }
    for (u32 k = 0; k < n_models; ++k) {
        const u32 w = mem_r32(models + 8 * k), e = mem_r32(models + 8 * k + 4);
        s32 r;
        if ((mem_r32(e) & 0x1020u) == 0x1020u && !(mem_r8(e + 5) & 2u)) {
            mem_w32(FRAME_AT(f, 0x10), G_SCRATCH);
            r = model_raycast(w + 0x1C, w + 0x38, e, end_pt, G_SCRATCH, s4);
        } else {
            mem_w32(end_pt, mem_r32(w + 0x1C));
            mem_w32(end_pt + 4, mem_r32(w + 0x20));
            mem_w32(end_pt + 8, mem_r32(w + 0x24));
            r = 0;
        }
        if (0x7FFFFFFE < r) continue;
        missile_cam_hit(w, e);
        mem_w32(e + 0x54, mem_r32(e + 0x54) | mem_r16(w + 0x1A));
        mem_w32(e + 0x50, mem_r32(w + 0x6C));
        const u32 vx = mem_r32(w + 0x38), vy = mem_r32(w + 0x3C), vz = mem_r32(w + 0x40);
        mem_w32(w + 0x1C, mem_r32(end_pt));
        mem_w32(w + 0x20, mem_r32(end_pt + 4));
        const u32 z = mem_r32(end_pt + 8);
        const u32 fl = mem_r32(w);
        mem_w32(w + 0x8C, vx);
        mem_w32(w + 0x90, vy);
        mem_w32(w + 0x94, vz);
        mem_w32(w + 0x38, 0);
        mem_w32(w + 0x3C, 0);
        mem_w32(w + 0x40, 0);
        mem_w16(w + 0x18, 0);
        mem_w16(w + 8, 0);
        mem_w16(w + 0xA, 0);
        mem_w32(w, fl | 2u);
        mem_w8(w + 4, 2);
        mem_w32(w + 0x24, z);
    }
    const u32 world = mem_r32(G_WORLD);
    const u32 b = world + 0x2A0, grid = mem_r32(world + 0x244 + 4);
    for (u32 i = 0; i < 32; ++i) {
        if (!(mask & wrap_shl(1u, i))) continue;
        const u32 w = weapons_base() + 200 + 164 * i;
        const s32 x = mem_r32s(w + 28), y = mem_r32s(w + 32), z = mem_r32s(w + 36);
        s32 tx = wrap_add(mem_r32s(w + 56), x), ty = wrap_add(mem_r32s(w + 60), y), tz = wrap_add(mem_r32s(w + 64), z);
        u32 side = 0, surface = 0;
        if (tx < mem_r32s(b)) { side = 1; surface = 4; tx = mem_r32s(b); }
        if (mem_r32s(b + 4) < tx) { side = 2; surface = 4; tx = mem_r32s(b + 4); }
        if (ty < mem_r32s(b + 8)) { side = 3; surface = 3; ty = mem_r32s(b + 8); }
        if (mem_r32s(b + 12) < ty) { side = 4; surface = 1; ty = mem_r32s(b + 12); }
        if (tz < mem_r32s(b + 16)) { side = 5; surface = 4; tz = mem_r32s(b + 16); }
        if (mem_r32s(b + 20) < tz) { side = 6; surface = 4; tz = mem_r32s(b + 20); }
        if (side) {
            mem_w32(w, mem_r32(w) | 4u);
            const u32 nrm = K_SIDE_NORMALS + 8 * side;
            mem_w16(w + 24, 0);
            mem_w32(w + 28, ((u32)(tx)));
            mem_w32(w + 32, ((u32)(ty)));
            mem_w32(w + 36, ((u32)(tz)));
            const u32 vz = mem_r32(w + 64);
            mem_w16(w + 16, mem_r16(nrm));
            mem_w16(w + 18, mem_r16(nrm + 2));
            const u32 nz = mem_r16(nrm + 4);
            const u32 vx = mem_r32(w + 56), vy = mem_r32(w + 60);
            mem_w32(K_HIT_FLAGS, surface);
            mem_w32(w + 12, surface);
            mem_w32(w + 148, vz);
            mem_w32(w + 56, 0);
            mem_w32(w + 60, 0);
            mem_w32(w + 64, 0);
            mem_w16(w + 8, 0);
            mem_w16(w + 10, 0);
            mem_w32(w + 140, vx);
            mem_w32(w + 144, vy);
            mem_w8(w + 4, 2);
            mem_w16(w + 20, nz);
            continue;
        }
    s32 cell(s32 v) {
            s32 c = (v >> 23) + 0x80;
            if (c < 0) c &= 7;
            if (c >= 0x100) c = (c & 7) + 0xF8;
            return c;
        }
        const s32 c0 = cell(x) + (cell(z) << 8), c1 = cell(tx) + (cell(tz) << 8);
        mem_w32(end_pt, ((u32)(tx)));
        mem_w32(end_pt + 4, ((u32)(ty)));
        mem_w32(end_pt + 8, ((u32)(tz)));
        s32 r;
        if (c0 == c1) {
            const u32 tile = mem_r16(grid + 2u * ((u32)(c0))) & g_tile_mask;
            if (!tile) continue;
            const s32 top = mem_r16s(mem_r32(mem_r32(world + 0x244 + 8) + 4 * tile) + 0x16);
            if ((y >> 12) < top && (ty >> 12) < top) continue;
            r = ray_cell(w + 28, end_pt, hit, G_SCRATCH);
        } else {
            r = terrain_raycast(w + 28, end_pt, hit, G_SCRATCH);
        }
        if (0x7FFFFFFE < r) continue;
        const u32 nrm = mem_r32(K_HIT_NORMAL);
        mem_w32(w, mem_r32(w) | 4u);
        mem_w16(w + 24, 0);
        const u32 vx = mem_r32(w + 56), vz = mem_r32(w + 64);
        mem_w32(w + 28, mem_r32(hit));
        mem_w32(w + 32, mem_r32(hit + 4));
        const u32 hz = mem_r32(hit + 8);
        const u32 vy = mem_r32(w + 60);
        mem_w32(w + 140, vx);
        mem_w32(w + 148, vz);
        mem_w32(w + 56, 0);
        mem_w32(w + 60, 0);
        mem_w32(w + 64, 0);
        mem_w32(w + 144, vy);
        mem_w32(w + 36, hz);
        mem_w16(w + 16, mem_r16(nrm));
        mem_w16(w + 18, mem_r16(nrm + 2));
        const u32 fl = mem_r32(K_HIT_FLAGS);
        const u32 nz = mem_r16(nrm + 4);
        mem_w16(w + 8, 0);
        mem_w16(w + 10, 0);
        mem_w32(w + 12, fl);
        mem_w8(w + 4, 2);
        mem_w16(w + 20, nz);
    }
}

/* 8006AF20 */
void weapons_update(void)
{
    
    GUEST_FRAME(f, 24);
    weapons_collide();
    weapons_move();
    enemies_tick();
    flares_decoy();
    weapons_behave();
    weapons_expire();
}

/* 8006C5B4 */
void sim_step6(void)
{
    
    GUEST_FRAME(frame, 24);
    bullets_spawn();
    bullets_update();
    weapons_update();
    damage_queue_update();
}
