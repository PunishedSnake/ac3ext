/*
 * replay_shots.c - translated from upstream AC3-decomp engine/sim/game/replay_shots.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

static u32 scene_clock(void)
{ return mem_r32(mem_r32(G_SCENE) + 0x24); }

u32 replay_shot(u32 fn, u32 args, u32 s, s32 len)
{
    switch (fn) {
    case 0x8007A0F0u: return shot_ahead(args, s, len);
    case 0x8007A260u: return shot_flyby(args, s, len);
    case 0x8007A3B4u: return shot_crane(args, s, len);
    case 0x8007A52Cu: return shot_pass(args, s, len);
    case 0x8007A6CCu: return shot_orbit(args, s, len);
    case 0x8007A8C4u: return shot_chase(args, s, len);
    case 0x8007AAB4u: return shot_side(args, s, len);
    case 0x8007AC50u: return shot_sweep(args, s, len);
    default: return call_by_address(fn, "replay camera shot", args, s, ((u32)(len)), 0);
    }
}

/* 80031CD8 */
void vector_angles(u32 v, u32 out)
{
    
    GUEST_FRAME(f, 0x28);
    const s32 x = mem_r32s(v) >> 12, y = mem_r32s(v + 4) >> 12, z = mem_r32s(v + 8) >> 12;
    const s32 sum = (x < 0 ? -x : x) + (z < 0 ? -z : z);
    s32 h;
    if (0xAFFFF < sum) {
        h = 0x100000;
    } else {
        s32 hx = x, hz = z;
        u32 sh = 0;
        if (0xB000 < sum) {
            hx = mem_r32s(v) >> 16;
            hz = mem_r32s(v + 8) >> 16;
            sh = 4;
        }
        h = ((s32)(wrap_shl(((u32)(length3(hx, 0, hz))), sh)));
    }
    s32 pitch = ratan2(wrap_neg(y), h);
    s32 yaw = ratan2(x, z);
    if (pitch >= 4097) {
        pitch = 0x2000 - pitch;
        yaw += 0x2000;
    }
    if (pitch < -0x1000) {
        pitch = -0x2000 - pitch;
        yaw += 0x2000;
    }
    if (yaw >= 0x2000) yaw -= 0x4000;
    if (yaw < -0x2000) yaw += 0x4000;
    mem_w16(out, ((u32)(pitch)));
    mem_w16(out + 2, ((u32)(yaw)));
    mem_w16(out + 4, 0);
}

/* 8007995C */
void shot_lead_point(u32 args, s32 t, u32 out)
{
    
    const u32 vel = mem_r32(args + 8);
    gte_mtc2(8, ((u32)(t)));
    gte_mtc2(9, ((u32)(mem_r32s(vel) >> 5)));
    gte_mtc2(10, ((u32)(mem_r32s(vel + 4) >> 5)));
    gte_mtc2(11, ((u32)(mem_r32s(vel + 8) >> 5)));
    gte_op(0x190003D);
    const u32 o = mem_r32(args);
    mem_w32(out + 4, gte_mfc2(26) + mem_r32(o + 4));
    mem_w32(out + 8, gte_mfc2(27) + mem_r32(o + 8));
    mem_w32(out, gte_mfc2(25) + mem_r32(o));
}

/* 800799D4 */
void shot_heading_point(u32 args, s32 d, s32 t, u32 out)
{
    
    GUEST_FRAME(f, 0x60);
    const u32 o = mem_r32(args);
    const u32 rot = FRAME_AT(f, 0x20), v = FRAME_AT(f, 0x40), mac = FRAME_AT(f, 0x10);
    rot_matrix_yxz(o + 16, rot);
    for (u32 k = 0; k < 5; ++k) gte_ctc2(k, mem_r32(rot + 4 * k));
    mem_w16(v, 0);
    mem_w16(v + 2, 0);
    mem_w16(v + 4, ((u32)(d >> 5)));
    gte_mtc2(0, mem_r32(v));
    gte_mtc2(1, mem_r32(v + 4));
    gte_op(0x486012);
    mem_w32(mac, gte_mfc2(25));
    mem_w32(mac + 4, gte_mfc2(26));
    mem_w32(mac + 8, gte_mfc2(27));
    gte_mtc2(8, ((u32)(t)));
    gte_mtc2(9, mem_r32(mac));
    gte_mtc2(10, mem_r32(mac + 4));
    gte_mtc2(11, mem_r32(mac + 8));
    gte_op(0x190003D);
    mem_w32(out, gte_mfc2(25) + mem_r32(o));
    mem_w32(out + 4, gte_mfc2(26) + mem_r32(o + 4));
    mem_w32(out + 8, gte_mfc2(27) + mem_r32(o + 8));
}

/* 80079AE8 */
s32 shot_speed(u32 args)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 vel = mem_r32(args + 8);
    return ((s32)(((u32)(length3(mem_r32s(vel), mem_r32s(vel + 4), mem_r32s(vel + 8)))) << 3));
}

/* 80079DAC */
void shot_offset_look(u32 args, u32 off, u32 out)
{
    
    GUEST_FRAME(f, 0x60);
    const u32 d = FRAME_AT(f, 0x38), rot = FRAME_AT(f, 0x10), v = FRAME_AT(f, 0x30);
    const u32 a = mem_r32(args), b = mem_r32(args + 4);
    mem_w32(d, mem_r32(b) - mem_r32(a));
    mem_w32(d + 4, mem_r32(b + 4) - mem_r32(a + 4));
    mem_w32(d + 8, mem_r32(b + 8) - mem_r32(a + 8));
    vector_angles(d, out + 16);
    rot_matrix_yxz(out + 16, rot);
    for (u32 k = 0; k < 5; ++k) gte_ctc2(k, mem_r32(rot + 4 * k));
    const u32 vo = mem_r32(args + 12);
    mem_w16(v, ((u32)(mem_r16s(vo) + (mem_r32s(off) >> 6))));
    mem_w16(v + 2, ((u32)(mem_r16s(vo + 2) + (mem_r32s(off + 4) >> 6))));
    mem_w16(v + 4, ((u32)(mem_r16s(vo + 4) + (mem_r32s(off + 8) >> 6))));
    gte_mtc2(0, mem_r32(v));
    gte_mtc2(1, mem_r32(v + 4));
    gte_op(0x486012);
    mem_w32(d, gte_mfc2(25));
    mem_w32(d + 4, gte_mfc2(26));
    mem_w32(d + 8, gte_mfc2(27));
    const u32 o = mem_r32(args);
    mem_w32(out, (mem_r32(d) << 6) + mem_r32(o));
    mem_w32(out + 4, (mem_r32(d + 4) << 6) + mem_r32(o + 4));
    mem_w32(out + 8, (mem_r32(d + 8) << 6) + mem_r32(o + 8));
}

/* 80079F2C */
void shot_orbit_point(u32 args, s32 r, u32 ang, u32 out)
{
    
    GUEST_FRAME(f, 0x58);
    s32 z = wrap_mul(mem_r16s(mem_r32(args + 12) + 4), r) >> 18;
    if (0x7FFF < z) z = 0x7FFF;
    if (z < -0x8000) z = -0x8000;
    const u32 v = FRAME_AT(f, 0x30), rot = FRAME_AT(f, 0x10), mac = FRAME_AT(f, 0x38);
    mem_w16(v, 0);
    mem_w16(v + 2, 0);
    mem_w16(v + 4, ((u32)(z)));
    rot_matrix_yxz(ang, rot);
    for (u32 k = 0; k < 5; ++k) gte_ctc2(k, mem_r32(rot + 4 * k));
    gte_mtc2(0, mem_r32(v));
    gte_mtc2(1, mem_r32(v + 4));
    gte_op(0x486012);
    mem_w32(mac, gte_mfc2(25));
    mem_w32(mac + 4, gte_mfc2(26));
    mem_w32(mac + 8, gte_mfc2(27));
    const u32 o = mem_r32(args);
    mem_w16(out + 16, mem_r16(ang));
    mem_w16(out + 18, mem_r16(ang + 2));
    mem_w32(out, mem_r32(o) + (mem_r32(mac) << 12));
    mem_w32(out + 4, mem_r32(o + 4) + (mem_r32(mac + 4) << 12));
    mem_w32(out + 8, mem_r32(o + 8) + (mem_r32(mac + 8) << 12));
    mem_w16(out + 20, mem_r16(ang + 4));
}

/* 8007A060 */
void shot_look_at(u32 args, u32 pos, u32 out)
{
    
    GUEST_FRAME(f, 0x30);
    const u32 d = FRAME_AT(f, 0x10);
    const u32 o = mem_r32(args);
    mem_w32(d + 4, mem_r32(o + 4) - mem_r32(pos + 4));
    mem_w32(d, mem_r32(o) - mem_r32(pos));
    mem_w32(d + 8, mem_r32(o + 8) - mem_r32(pos + 8));
    vector_angles(d, out + 16);
    mem_w32(out, mem_r32(pos));
    mem_w32(out + 4, mem_r32(pos + 4));
    mem_w32(out + 8, mem_r32(pos + 8));
}

void shot_roll(u32 args, u32 s)
{
    const u32 fl = mem_r32(s + 0x24);
    if (!(fl & 8u)) return;
    const u32 roll = mem_r16(mem_r32(args) + 0x14);
    mem_w16(s + 0x18, (fl & 4u) ? roll : 0u - roll);
}

u32 shot_count(u32 s, s32 len)
{
    const s32 n = mem_r32s(s + 0x1C) + 1;
    mem_w32(s + 0x1C, ((u32)(n)));
    if (n < mem_r32s(s + 0x20)) return 0;
    if (len > 0) return 1;
    mem_w32(s, 0);
    return 0;
}

void shot_offset_back(u32 args, u32 s)
{
    const u32 o = mem_r32(args + 12);
    mem_w32(s + 4, mem_r32(s + 4) - ((u32)(mem_r16s(o) << 6)));
    mem_w32(s + 8, mem_r32(s + 8) - ((u32)(mem_r16s(o + 2) << 6)));
    mem_w32(s + 12, mem_r32(s + 12) - ((u32)(mem_r16s(o + 4) << 6)));
}

/* 8007A0F0 */
u32 shot_ahead(u32 args, u32 s, s32 len)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 st = mem_r32(s);
    if (st == 1) {
        const s32 n = mem_r32s(s + 0x1C) + 1;
        mem_w32(s + 0x1C, ((u32)(n)));
        if (n < mem_r32s(s + 0x20)) return 0;
        if (len > 0) return 1;
        mem_w32(s, 0);
        return 0;
    }
    if (st != 0) return 0;
    mem_w32(s + 0x1C, 0);
    const u32 o = mem_r32(args);
    mem_w16(s + 0x14, mem_r16(o + 0x10));
    mem_w16(s + 0x16, mem_r16(o + 0x12));
    mem_w16(s + 0x18, mem_r16(o + 0x14));
    s32 lead;
    if (len > 0) {
        lead = len < 13 ? len >> 1 : 12;
        mem_w32(s + 0x20, ((u32)(len - lead)));
    } else {
        lead = ((s32)(scene_clock() & 0xFu));
        mem_w32(s + 0x20, ((u32)(lead + 0x32)));
    }
    shot_lead_point(args, lead << 5, s + 4);
    const u32 vo = mem_r32(args + 12);
    mem_w32(s + 4, mem_r32(s + 4) + ((u32)(mem_r16s(vo) << 6)));
    mem_w32(s + 8, mem_r32(s + 8) + ((u32)(mem_r16s(vo + 2) << 6)));
    mem_w32(s, 1);
    mem_w32(s + 12, mem_r32(s + 12) + ((u32)(mem_r16s(vo + 4) << 6)));
    return 0;
}

/* 8007A260 */
u32 shot_flyby(u32 args, u32 s, s32 len)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 st = mem_r32(s);
    if (st == 0) {
        mem_w32(s + 0x1C, 0);
        s32 lead;
        if (len > 0) {
            lead = len < 31 ? len >> 1 : 30;
            mem_w32(s + 0x20, ((u32)(len - lead)));
        } else {
            lead = ((s32)(scene_clock() & 0x1Fu)) + 0x1E;
            mem_w32(s + 0x20, ((u32)(lead + 0x5A)));
        }
        shot_lead_point(args, lead << 5, s + 4);
        const u32 vo = mem_r32(args + 12);
        mem_w32(s + 4, mem_r32(s + 4) + ((u32)(mem_r16s(vo) << 5)));
        mem_w32(s + 8, mem_r32(s + 8) + ((u32)(mem_r16s(vo + 2) << 5)));
        mem_w32(s, 1);
        mem_w32(s + 12, mem_r32(s + 12) + ((u32)(mem_r16s(vo + 4) << 5)));
    } else if (st != 1) {
        return 0;
    }
    shot_look_at(args, s + 4, s + 4);
    return shot_count(s, len);
}

/* 8007A3B4 */
u32 shot_crane(u32 args, u32 s, s32 len)
{
    
    const u32 st = mem_r32(s);
    if (st == 0) {
        mem_w32(s + 0x1C, 0);
        mem_w32(s + 0x20, len > 0 ? ((u32)(len)) : 150u);
        mem_w32(s, 1);
    } else if (st != 1) {
        return 0;
    }
    s32 q = ((s32)(wrap_div(((s32)(mem_r32(s + 0x1C) << 14)), mem_r32s(s + 0x20)).lo));
    if (q >= 4097) q = 4096;
    const u32 i = (((u32)(q)) * 2 - 0x1000) & 0x3FFFu;
    const s32 k = (((s32)(((s16)(mem_r16(G_SIN_COS + 2 * i))))) >> 3) + 0x800;
    const u32 o = mem_r32(args);
    const s32 h = mem_r16s(mem_r32(mem_r32(G_WORLD) + 0x28) + 0x28);
    s32 y = (mem_r32s(o + 4) >> 12) + ((h - 1000) >> 1);
    if (y < 0) y = 0;
    if (0x7FFF < y) y = 0x7FFF;
    const s32 lift = (wrap_mul(y, k) >> 12) + 0xC8;
    mem_w32(s + 4, mem_r32(o));
    mem_w32(s + 8, mem_r32(mem_r32(args) + 4) - (((u32)(lift)) << 12));
    const s32 n = mem_r32s(s + 0x1C) + 1;
    mem_w16(s + 0x14, 0xF000);
    mem_w16(s + 0x16, 0);
    mem_w16(s + 0x18, 0);
    mem_w32(s + 0x1C, ((u32)(n)));
    mem_w32(s + 12, mem_r32(mem_r32(args) + 8));
    if (len <= 0) return 0;
    return n < mem_r32s(s + 0x20) ? 0u : 1u;
}

/* 8007A52C */
u32 shot_pass(u32 args, u32 s, s32 len)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 st = mem_r32(s);
    if (st == 0) {
        mem_w32(s + 0x1C, 0);
        mem_w32(s, 1);
        mem_w32(s + 0x20, len > 0 ? ((u32)(len)) : 0x1C2u);
        const s32 d = shot_speed(args);
        mem_w32(s + 0x28, ((u32)(d)));
        if (!(0x29FFF < d)) mem_w32(s + 0x28, 0x2A000);
    } else if (st != 1) {
        return 0;
    }
    const s32 half = mem_r32s(s + 0x20) >> 1;
    const s32 t = mem_r32s(s + 0x1C) - half;
    const s32 q = ((s32)(wrap_div(wrap_mul(t, 480), half).lo));
    shot_heading_point(args, mem_r32s(s + 0x28), wrap_neg(q), s + 4);
    shot_offset_back(args, s);
    shot_look_at(args, s + 4, s + 4);
    return shot_count(s, len);
}

/* 8007A6CC */
u32 shot_orbit(u32 args, u32 s, s32 len)
{
    
    GUEST_FRAME(f, 0x30);
    const u32 st = mem_r32(s);
    if (st == 0) {
        mem_w32(s + 0x1C, 0);
        mem_w32(s, 1);
        mem_w32(s + 0x20, len > 0 ? ((u32)(len)) : 0x140u);
        mem_w32(s + 0x24, mem_r8(mem_r32(G_SCENE) + 0x24));
    } else if (st != 1) {
        return 0;
    }
    const s32 half = mem_r32s(s + 0x20) >> 1;
    const s32 t = ((s32)(wrap_div(((s32)(((u32)(mem_r32s(s + 0x1C) - half)) << 12)), half).lo));
    const u32 fl = mem_r32(s + 0x24);
    const u32 i = (((u32)(t < 0 ? -t : t)) + 0x1000) & 0x3FFFu;
    const s32 c = mem_r16s(G_SIN_COS + 2 * i);
    const s32 r = wrap_mul(0x4000 - c, ((s32)((fl & 3u) + 1))) + 0x1000;
    s32 pitch = 0, yaw = 0;
    if (fl & 0x80u) pitch = (fl & 0x40u) ? t : -t;
    if (fl & 0x20u) yaw = (fl & 0x10u) ? t : -t;
    const u32 ang = FRAME_AT(f, 0x10);
    mem_w16(ang, ((u32)(pitch)));
    mem_w16(ang + 2, ((u32)(yaw)));
    mem_w16(ang + 4, 0);
    shot_orbit_point(args, r, ang, s + 4);
    shot_roll(args, s);
    return shot_count(s, len);
}

/* 8007A8C4 */
u32 shot_chase(u32 args, u32 s, s32 len)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 st = mem_r32(s);
    if (st == 0) {
        mem_w32(s + 0x1C, 0);
        mem_w32(s, 1);
        mem_w32(s + 0x20, len > 0 ? ((u32)(len)) : 0xF0u);
        const s32 d = shot_speed(args);
        mem_w32(s + 0x28, ((u32)(d)));
        const u32 clock = scene_clock();
        mem_w32(s + 0x24, clock & 0xFu);
        if (clock & 1u) {
            if (mem_r32s(s + 0x28) < 0x4000) mem_w32(s + 0x28, 0x4000);
        } else if (!(0x30FFF < mem_r32s(s + 0x28))) {
            mem_w32(s + 0x28, 0x31000);
        }
    } else if (st != 1) {
        return 0;
    }
    const s32 t = (mem_r32(s + 0x24) & 1u) ? 0x80 : -0x80;
    shot_heading_point(args, mem_r32s(s + 0x28), t, s + 4);
    shot_offset_back(args, s);
    shot_look_at(args, s + 4, s + 4);
    shot_roll(args, s);
    const s32 n = mem_r32s(s + 0x1C) + 1;
    mem_w32(s + 0x1C, ((u32)(n)));
    if (len <= 0) return 0;
    return n < mem_r32s(s + 0x20) ? 0u : 1u;
}

/* 8007AAB4 */
u32 shot_side(u32 args, u32 s, s32 len)
{
    
    GUEST_FRAME(f, 0x38);
    const u32 st = mem_r32(s);
    if (st == 0) {
        mem_w32(s + 0x1C, 0);
        mem_w32(s, 1);
        mem_w32(s + 0x20, ((u32)(len)));
        mem_w32(s + 0x28, 0);
        mem_w32(s + 0x24, scene_clock() & 0xFu);
    } else if (st != 1) {
        return 0;
    }
    vec_distance(mem_r32(args), mem_r32(args + 4));
    if (mem_r32(s + 0x28)) mem_w32(s + 0x28, mem_r32(s + 0x28) - 1);
    const u32 o = mem_r32(args);
    const s32 sr = mem_r16s(G_SIN_COS + 2 * (mem_r16(o + 0x14) & 0x3FFFu));
    const s32 sp_ = mem_r16s(G_SIN_COS + 2 * (mem_r16(o + 0x10) & 0x3FFFu));
    const u32 off = FRAME_AT(f, 0x10);
    mem_w32(off + 8, 0xFFFB0000u);
    mem_w32(off, ((u32)(sr * 10)));
    mem_w32(off + 4, ((u32)(((sp_ * 15) >> 1) + ((s32)(0xFFFEC000u)))));
    shot_offset_look(args, off, s + 4);
    shot_roll(args, s);
    const s32 n = mem_r32s(s + 0x1C) + 1;
    mem_w32(s + 0x1C, ((u32)(n)));
    if (len == 0) return 0;
    return n < mem_r32s(s + 0x20) ? 0u : 1u;
}

/* 8007AC50 */
u32 shot_sweep(u32 args, u32 s, s32 len)
{
    
    GUEST_FRAME(f, 0x38);
    const u32 st = mem_r32(s);
    if (st == 0) {
        mem_w32(s + 0x1C, 0);
        mem_w32(s, 1);
        mem_w32(s + 0x24, scene_clock() & 0xFu);
        mem_w32(s + 0x20, len > 0 ? ((u32)(len)) : 0x3Cu);
    } else if (st != 1) {
        return 0;
    }
    const s32 q = ((s32)(wrap_div(((s32)(mem_r32(s + 0x1C) << 12)), mem_r32s(s + 0x20)).lo));
    const s32 a = 0x1000 - q;
    const u32 i = (((u32)(a)) * 2 - 0x1000) & 0x3FFFu;
    const s32 k = (((s32)(((s16)(mem_r16(G_SIN_COS + 2 * i))))) >> 3) + 0x800;
    const u32 fl = mem_r32(s + 0x24);
    s32 x = 0;
    if (fl & 2u) {
        const s32 w = ((s32)(((u32)(k * 15)) << 15));
        x = ((fl & 1u) ? w : wrap_neg(w)) >> 12;
    }
    const u32 off = FRAME_AT(f, 0x10);
    mem_w32(off + 8, 0xFFFB0000u);
    mem_w32(off, ((u32)(x)));
    mem_w32(off + 4, ((u32)(((s32)(0xFFFB0000u)) >> 2)));
    shot_offset_look(args, off, s + 4);
    shot_roll(args, s);
    const s32 n = mem_r32s(s + 0x1C);
    if (n < mem_r32s(s + 0x20)) mem_w32(s + 0x1C, ((u32)(n + 1)));
    if (len <= 0) return 0;
    return mem_r32s(s + 0x1C) < mem_r32s(s + 0x20) ? 0u : 1u;
}
