/*
 * player_weapons.c - translated from upstream AC3-decomp engine/sim/game/player_weapons.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_PLAYER_WEAPONS (0x800BD098u)

#define K_GUN_MUZZLE (0x800C7BC8u)

#define K_FX (0x800BCF90u)

static u32 P(void)
{ return mem_r32(G_PLAYER); }

static u32 CS(void)
{ return mem_r32(K_PLAYER_WEAPONS); }

/* 80090110 */
void gun_flash(u32 code)
{
    
    GUEST_FRAME(f, 24);
    const u32 fx = mem_r32(K_FX);
    mem_w32(fx + 14668, code);
    mem_w32(fx + 14664, 1);
    record_gun_flash(code & 0xFu, ((u32)(((s32)(code)) >> 16)));
}

/* 8007EFBC */
u32 record_gun_flash(u32 kind, u32 t)
{
    
    GUEST_FRAME(f, 32);
    const u32 r = recorder_alloc(1);
    mem_w32(r, (mem_r32(r) & 0xE0000000u) | 0x31u | ((kind & 0xFFu) << 9) | ((t & 0xFFFu) << 17));
    return r;
}

/* 800713B0 */
void gun_fire(u32 gun)
{
    
    GUEST_FRAME(f, 0x40);
    const u32 e = slot(0);
    const u32 at = mem_r32(mem_r32(G_EXIT) + 0xC) + 0x90;
    const u32 rot = FRAME_AT(f, 0x10);
    rot_matrix_yxz(e + 0x18, rot);
    for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(rot + 4 * r));
    gte_mtc2(0, mem_r32(at));
    gte_mtc2(1, mem_r32(at + 4));
    gte_op(0x486012);
    mem_w32(K_GUN_MUZZLE, gte_mfc2(25));
    mem_w32(K_GUN_MUZZLE + 4, gte_mfc2(26));
    mem_w32(K_GUN_MUZZLE + 8, gte_mfc2(27));
    for (u32 k = 0; k < 12; k += 4) mem_w32(K_GUN_MUZZLE + k, mem_r32(K_GUN_MUZZLE + k) << 4);
    mem_w32(K_GUN_MUZZLE, mem_r32(K_GUN_MUZZLE) + mem_r32(e + 8));
    mem_w32(K_GUN_MUZZLE + 4, mem_r32(K_GUN_MUZZLE + 4) + mem_r32(e + 12));
    mem_w32(K_GUN_MUZZLE + 8, mem_r32(K_GUN_MUZZLE + 8) + mem_r32(e + 16));
    mem_w16(K_GUN_MUZZLE + 0x10, mem_r16(e + 0x18));
    mem_w16(K_GUN_MUZZLE + 0x12, mem_r16(e + 0x1A));
    mem_w16(K_GUN_MUZZLE + 0x14, mem_r16(e + 0x1C));
    bullet_request(mem_r32(e), K_GUN_MUZZLE, e + 0x38, gun);
}

void gun_simple(u32 fn, u32 gun, u32 snd, u32 cue, u32 flash, u32 refire)
{
    
    GUEST_FRAME(f, 24);
    if (mem_r16(P() + 86)) return;
    mem_w32(P() + 16, mem_r32(P() + 16) | 0x2000u);
    gun_fire(gun);
    sound_play(snd);
    hud_alert_gun(cue);
    gun_flash(flash);
    mem_w16(P() + 86, refire);
}

/* 8007167C */
void gun_rapid(void)
{
    
    GUEST_FRAME(f, 24);
    const s32 t = mem_r16s(P() + 86);
    if (mem_r16(P() + 86)) {
        if (t >= 17 && !(t & 1)) gun_fire(4);
        return;
    }
    mem_w32(P() + 16, mem_r32(P() + 16) | 0x2000u);
    gun_flash(1048581);
    gun_fire(4);
    mem_w16(P() + 86, 32);
    sound_play(21);
    hud_alert_gun(5);
}

bool player_gun(u32 fn)
{
    switch (fn) {
    case 0x800714E0u: gun_simple(fn, 0, 17, 1, 0x20000, 2); return true;
    case 0x80071544u: gun_simple(fn, 1, 18, 2, 196609, 3); return true;
    case 0x800715ACu: gun_simple(fn, 2, 19, 3, 196610, 6); return true;
    case 0x80071614u: gun_simple(fn, 3, 20, 4, 262147, 2); return true;
    case 0x8007167Cu: gun_rapid(); return true;
    case 0x80071708u: gun_simple(fn, 5, 21, 6, 262148, 3); return true;
    default: return false;
    }
}

/* 80072094 */
void fire_gun(u32 k)
{
    
    GUEST_FRAME(f, 24);
    const u32 fn = mem_r32(0x800B3B44u + 4 * k);
    if (fn && !player_gun(fn)) call_by_address(fn, "player gun", fn, 0, 0, 0);
}

/* 80071770 */
void missile_mount(u32 e, u32 out)
{
    
    GUEST_FRAME(f, 0x40);
    const u32 rot = FRAME_AT(f, 0x10);
    const u32 at = mem_r32(mem_r32(G_EXIT) + 0xC) + ((mem_r32(CS() + 0x1C) & 1u) << 3) + 0x98;
    rot_matrix_yxz(e + 0x18, rot);
    for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(rot + 4 * r));
    gte_mtc2(0, mem_r32(at));
    gte_mtc2(1, mem_r32(at + 4));
    gte_op(0x486012);
    mem_w32(out, gte_mfc2(25));
    mem_w32(out + 4, gte_mfc2(26));
    mem_w32(out + 8, gte_mfc2(27));
    const u32 x = mem_r32(out) << 4, z = mem_r32(out + 8) << 4;
    mem_w32(out, x);
    mem_w32(out + 8, z);
    mem_w32(out + 4, mem_r32(out + 4) << 4);
    mem_w32(out, mem_r32(out) + mem_r32(e + 8));
    mem_w32(out + 4, mem_r32(out + 4) + mem_r32(e + 12));
    mem_w32(out + 8, mem_r32(out + 8) + mem_r32(e + 16));
    mem_w16(out + 0x10, mem_r16(e + 0x18));
    mem_w16(out + 0x12, mem_r16(e + 0x1A));
    mem_w16(out + 0x14, mem_r16(e + 0x1C));
}

/* 80068FA8 */
u32 launch_68FA8(u32 owner, u32 pos, u32 vel, u32 target)
{
    
    GUEST_FRAME(f, 24);
    const u32 o = weapon_alloc(owner, pos, vel, ((s32)(target)));
    if (!o) return 0;
    mem_w16(o + 26, 0x4000);
    mem_w8(o + 5, 4);
    mem_w8(o + 7, 3);
    const u32 fl = mem_r32(o);
    mem_w8(o + 52, 0);
    mem_w16(o + 24, 0);
    mem_w32(o + 56, 0);
    mem_w32(o + 60, 0);
    mem_w32(o + 64, 0);
    mem_w32(o + 156, 1);
    mem_w32(o + 160, 1);
    mem_w32(o, fl | 0x20u);
    return o;
}

/* 80068F34 */
u32 launch_68F34(u32 owner, u32 pos, u32 vel, u32 target)
{
    
    GUEST_FRAME(f, 24);
    const u32 o = weapon_alloc(owner, pos, vel, ((s32)(target)));
    if (!o) return 0;
    mem_w16(o + 26, 2048);
    mem_w8(o + 5, 4);
    mem_w8(o + 7, 2);
    mem_w32(o + 156, 16);
    const u32 fl = mem_r32(o);
    mem_w8(o + 52, 0);
    mem_w16(o + 24, 0);
    mem_w32(o + 56, 0);
    mem_w32(o + 60, 0);
    mem_w32(o + 64, 0);
    mem_w32(o + 160, 1);
    mem_w32(o, fl | 0x20u);
    return o;
}

u32 launch_bomb(u32 fn, u32 owner, u32 pos, u32 vel, u32 target, u32 dmg, u32 kind7, u32 blast, bool extra_flag)
{
    
    GUEST_FRAME(f, 24);
    const u32 o = weapon_alloc(owner, pos, vel, ((s32)(target)));
    if (!o) return 0;
    const s32 vx = mem_r32s(o + 56);
    mem_w16(o + 26, dmg);
    mem_w8(o + 52, 4);
    mem_w8(o + 5, 2);
    mem_w8(o + 7, kind7);
    mem_w16(o + 24, 240);
    mem_w32(o + 156, blast);
    mem_w32(o + 160, 192);
    const s32 vy = mem_r32s(o + 60);
    mem_w8(o + 6, 0);
    mem_w32(o + 56, ((u32)(vx + (vx >> 1))));
    mem_w32(o + 60, ((u32)(vy + (vy >> 1))));
    const s32 vz = mem_r32s(o + 64);
    const u32 fl = mem_r32(o) | 0x10u;
    mem_w32(o, fl);
    mem_w32(o + 64, ((u32)(vz + (vz >> 1))));
    if (extra_flag) mem_w32(o, fl | 0x40u);
    return o;
}

/* 80068D0C */
u32 launch_dispenser(u32 owner, u32 pos, u32 vel, u32 target)
{
    
    GUEST_FRAME(f, 32);
    const u32 o = weapon_alloc(owner, pos, vel, ((s32)(target)));
    if (!o) return 0;
    mem_w16(o + 26, 256);
    mem_w8(o + 52, 2);
    mem_w8(o + 6, 3);
    mem_w8(o + 5, 1);
    mem_w16(o + 24, 150);
    mem_w16(o + 124, 30);
    mem_w16(o + 126, 7);
    mem_w32(o + 132, 4608);
    const u32 b53 = mem_r8(o + 53);
    mem_w32(o + 128, 294912);
    mem_w8(o + 7, 0);
    mem_w32(o + 136, 2560);
    mem_w8(o + 53, b53 | 0x18u);
    if (target != 0xFFFFFFFFu) {
        const s32 d = vec_distance(pos, slot(target & 0x3Fu) + 8);
        const u32 splitRange = (target & 0x20u)
            ? ((u32)((d >> 2) + (d >> 1)))
            : ((u32)(((s32)(972u * ((u32)(d)))) >> 10));
        mem_w32(o + 152, splitRange);
        mem_w32(o + 104, ((u32)(d)));
    }
    return o;
}

/* 8008350C */
void laser_beam(u32 pos, u32 vel)
{
    
    GUEST_FRAME(f, 32);
    record_motion(4, 9, pos, vel);
    laser_beam_fx(pos, vel);
}

/* 800833C8 */
void laser_beam_fx(u32 pos, u32 vel)
{
    
    GUEST_FRAME(g2, 64);
    const u32 fx = mem_r32(K_FX);
    const u32 b = fx + 15144;
    mem_w32(b, 1);
    mem_w16(b + 6, 0);
    const s32 vz = mem_r32s(vel + 8);
    const s32 x = mem_r32s(pos) + 8 * mem_r32s(vel);
    const s32 y = mem_r32s(pos + 4) + 8 * mem_r32s(vel + 4);
    const s32 z0 = mem_r32s(pos + 8);
    mem_w32(b + 8, ((u32)(x)));
    mem_w32(b + 12, ((u32)(y)));
    const s32 z = z0 + 8 * vz;
    mem_w32(b + 20, ((u32)(x - (x >> 8))));
    mem_w32(b + 24, ((u32)(y - 40960000)));
    mem_w32(b + 28, ((u32)(z - (z >> 8))));
    mem_w32(b + 32, ((u32)(x + (x >> 8))));
    mem_w32(b + 36, ((u32)(y + 40960000)));
    mem_w32(b + 16, ((u32)(z)));
    mem_w32(b + 40, ((u32)(z + (z >> 8))));
    const bool miss = terrain_raycast(fx + 15164, fx + 15176, FRAME_AT(g2, 0x10), G_SCRATCH) == 0x7FFFFFFF;
    if (!miss) {
        mem_w32(b + 32, mem_r32(FRAME_AT(g2, 0x10)));
        mem_w32(b + 36, mem_r32(FRAME_AT(g2, 0x14)));
        mem_w32(b + 40, mem_r32(FRAME_AT(g2, 0x18)));
    }
    mem_w32(b + 20, ((u32)(x - 8 * (x >> 8))));
    mem_w32(b + 24, ((u32)(y - 327680000)));
    mem_w32(b + 28, ((u32)(z - 8 * (z >> 8))));
}

void fire_missile(u32 fn, u32 racks, u32 reload, u32 snd, u32 cue, u32 frame, u32 mount_at, u32 which)
{
    
    GUEST_FRAME(f, frame);
    if (!mem_r32(CS() + 28)) return;
    if (!slot_take(racks, mem_r32s(CS() + 4), reload)) return;
    mem_w32(P() + 16, mem_r32(P() + 16) | 0x4000u);
    mem_w32(CS() + 28, mem_r32(CS() + 28) - 1);
    const u32 e = slot(0);
    sound_play(snd);
    hud_alert_launch(cue);
    const u32 mount = FRAME_AT(f, mount_at);
    missile_mount(e, mount);
    const u32 owner = mem_r32(e), vel = e + 0x38, target = mem_r32(CS() + 24);
    switch (which) {
    case 0: spawn_weapon(owner, mount, vel, ((s32)(target)), 65794); break;
    case 1: launch_sam_12(owner, mount, vel, target); break;
    case 2: launch_sam_13(owner, mount, vel, target); break;
    case 3: launch_dispenser(owner, mount, vel, target); break;
    case 4: launch_bomb(0x80068A58u, owner, mount, vel, target, 512, 3, 1024, false); break;
    case 5: launch_bomb(0x80068AFCu, owner, mount, vel, target, 1024, 1, 1260, true); break;
    case 6: launch_rocket_18(owner, mount, vel, target); break;
    case 7: launch_rocket_19(owner, mount, vel, target); break;
    case 8: spawn_weapon(owner, mount, vel, ((s32)(target)), 117506306); break;
    default: break;
    }
}

bool player_special(u32 fn, u32 racks)
{
    switch (fn) {
    case 0x80071950u: fire_missile(fn, racks, 150, 14, 1, 56, 0x18, 0); return true;
    case 0x80071AB0u: fire_missile(fn, racks, 75, 14, 2, 48, 0x10, 1); return true;
    case 0x80071B54u: fire_missile(fn, racks, 150, 16, 3, 48, 0x10, 2); return true;
    case 0x80071BF8u: fire_missile(fn, racks, 250, 14, 4, 48, 0x10, 3); return true;
    case 0x80071C9Cu: fire_missile(fn, racks, 180, 16, 5, 48, 0x10, 4); return true;
    case 0x80071D40u: fire_missile(fn, racks, 180, 15, 6, 48, 0x10, 5); return true;
    case 0x80071EBCu: fire_missile(fn, racks, 90, 14, 8, 48, 0x10, 6); return true;
    case 0x80071F60u: fire_missile(fn, racks, 180, 16, 9, 48, 0x10, 7); return true;
    case 0x80071A00u: fire_missile(fn, racks, 150, 26, 10, 56, 0x18, 8); return true;
    case 0x80071DE4u: {
        
        GUEST_FRAME(g2, 24);
        if (!mem_r32(CS() + 28) || mem_r32(CS() + 24) == 0xFFFFFFFFu) return true;
        if (!slot_take(racks, mem_r32s(CS() + 4), 180)) return true;
        mem_w32(P() + 16, mem_r32(P() + 16) | 0x4000u);
        mem_w32(CS() + 28, mem_r32(CS() + 28) - 1);
        const u32 e = slot(0);
        sound_play(25);
        hud_alert_launch(7);
        launch_68F34(mem_r32(e), e + 8, e + 0x38, mem_r32(CS() + 24));
        const u32 t = slot(mem_r32(CS() + 24) & 0x3Fu);
        laser_beam(t + 8, t + 56);
        return true;
    }
    case 0x80072004u: {
        
        GUEST_FRAME(g2, 24);
        if (!mem_r32(CS() + 28)) return true;
        if (!slot_take(racks, mem_r32s(CS() + 4), 180)) return true;
        mem_w32(P() + 16, mem_r32(P() + 16) | 0x4000u);
        mem_w32(CS() + 28, mem_r32(CS() + 28) - 1);
        const u32 e = slot(0);
        sound_play(88);
        launch_68FA8(mem_r32(e), e + 8, e + 0x38, mem_r32(CS() + 24));
        return true;
    }
    default: return false;
    }
}

/* 800720D4 */
void fire_special(u32 k, u32 racks)
{
    
    GUEST_FRAME(f, 24);
    const u32 fn = mem_r32(0x800B3B60u + 4 * k);
    if (fn && !player_special(fn, racks)) call_by_address(fn, "player special weapon", racks, 0, 0, 0);
}
