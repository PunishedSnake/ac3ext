/*
 * camera.c - translated from upstream AC3-decomp engine/sim/game/camera.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_HIT_NORMAL (0x800BD0C0u)

#define K_HIT_FLAGS (0x800BD0C4u)

#define K_DIRECTOR (0x800BD0A8u)

#define K_SHOT_ORDER (0x800B4104u)

#define K_DEBUG_TEXT (0x800BCB98u)

#define K_HEX_DIGITS (0x80010124u)

static s32 absv(s32 v)
{ return v < 0 ? -v : v; }

/* 800A7448 */
void transpose_matrix(u32 mat, u32 out)
{
    
    const u32 w0 = mem_r32(mat), w1 = mem_r32(mat + 4);
    mem_w32(out + 4, w0);
    mem_w32(out, w1);
    mem_w16(out, w0);
    const u32 w2 = mem_r32(mat + 8), w3 = mem_r32(mat + 12);
    mem_w32(out + 12, w2);
    mem_w32(out + 8, w3);
    mem_w16(out + 12, w1);
    mem_w16(out + 8, w2);
    const u32 m22 = mem_r16(mat + 16);
    mem_w16(out + 4, w3);
    mem_w16(out + 16, m22);
}

/* 800332E4 */
void view_matrices(u32 view, u32 out, u32 out_t)
{
    
    GUEST_FRAME(f, 32);
    rot_matrix_yxz(view + 20, out);
    transpose_matrix(out, out_t);
}

/* 8007B438 */
void view_update(u32 v)
{
    
    GUEST_FRAME(f, 56);
    const u32 old = FRAME_AT(f, 0x10);
    mem_w32(old, mem_r32(v + 4));
    mem_w32(old + 4, mem_r32(v + 8));
    mem_w32(old + 8, mem_r32(v + 12));
    mem_w16(FRAME_AT(f, 0x20), mem_r16(v + 20));
    mem_w16(FRAME_AT(f, 0x22), mem_r16(v + 22));
    mem_w16(FRAME_AT(f, 0x24), mem_r16(v + 24));
    if (absv(mem_r16s(v + 180)) >= 49 || absv(mem_r16s(v + 182)) >= 49 || absv(mem_r16s(v + 184)) >= 49)
        mem_w32(v, mem_r32(v) | 0x200u);
    else
        mem_w32(v, mem_r32(v) & ~0x200u);
    const u32 world = mem_r32(G_WORLD);
    if (mem_r32(world) & 0x40u) {
        const u32 sc = mem_r32(G_SCENE);
        mem_w32(world, mem_r32(world) & ~0x40u);
        const u32 a = mem_r32(sc + 296), c = mem_r32(sc + 304);
        mem_w32(sc + 296, a & 0xFFF0FFFFu);
        const u32 b = mem_r32(sc + 300);
        mem_w32(sc + 304, c & 0xFFF0FFFFu);
        mem_w32(sc + 300, b & 0xFFF0FFFFu);
    }
    const u32 sc = mem_r32(G_SCENE);
    const s32 mode = mem_r32s(v + 80);
    u32 next_slot(u32 k) {
        while (k < 64 && (~mem_r16(slot(k)) & 0x4000u)) ++k;
        return k;
    }
    switch (mode) {
    case 256: cam_orbit_sway(v); break;
    case 16: cam_orbit_turn(v); break;
    case 64: cam_orbit_pull(v); break;
    case 32: cam_orbit_rise(v); break;
    case 4: cam_spin(v); break;
    case 2:
        cam_look(v);
        if (mem_r32(sc + 300) & 0x4000u) {
            view_set(v, 1, slot(0));
            mem_w8(mem_r32(G_SCENE) + 927, 0);
        }
        break;
    case 1:
        cam_chase(v);
        if (mem_r32(sc + 300) & 0x4000u) {
            view_set(v, 2, slot(mem_r32(v) & 0x3Fu));
            mem_w8(mem_r32(G_SCENE) + 927, 1);
        }
        break;
    case 1024: cam_chase(v); break;
    case 512:
        replay_director(v);
        replay_look(v);
        if (!mem_r8(mem_r32(G_SCENE) + 933)) mem_w32(v, mem_r32(v) | 0x800u);
        break;
    case 2048: {
        cam_target(v, mem_r32(v + 192));
        const u32 s2 = mem_r32(G_SCENE);
        const u32 held = mem_r32(s2 + 300) & 0x60F800u;
        if (mem_r32(s2) & 0x20000000u) break;
        const s32 n = mem_r32s(v + 208) + 1;
        mem_w32(v + 208, ((u32)(n)));
        if (n < 181 && !held) break;
        view_set(v, mem_r8(s2 + 927) ? 2 : 1, slot(0));
        view_flag(1);
        break;
    }
    case 0x20000000: {
        const u32 pad = mem_r16(sc + 94);
        if (pad & 0x8000u) cam_debug_orbit(v, pad);
        else cam_look(v);
        if (!(mem_r32(mem_r32(G_SCENE) + 300) & 0x4000u)) break;
        u32 k = (mem_r32(v) & 0x3Fu) + 1;
        if (k < 64) {
            k = next_slot(k);
            if (k < 64) view_set(v, mem_r32(v + 80), slot(k));
        }
        if (k == 64) {
            view_set(v, 1, slot(0));
            view_flag(1);
        }
        break;
    }
    case 0x40000000: {
        cam_debug_free(v + 4, v + 100, v + 84, mem_r16(sc + 94));
        if (!(mem_r32(mem_r32(G_SCENE) + 300) & 0x4000u)) break;
        u32 k = (mem_r32(v) & 0x3Fu) + 1;
        if (k >= 64) break;
        for (u32 p = k;;) {
            ++k;
            if (!(~mem_r16(slot(p)) & 0x4000u)) {
                view_set(v, 0x20000000u, slot(p));
                break;
            }
            ++p;
            if (k >= 64) break;
        }
        break;
    }
    default: break;
    }
    if (mem_r32(v) & 0x100u) {
        const u32 s = mem_r32(v + 52);
        mem_w32(v + 4, mem_r32(s));
        mem_w32(v + 8, mem_r32(s + 4));
        mem_w32(v + 12, mem_r32(s + 8));
        mem_w32(v + 4, mem_r32(v + 4) + mem_r32(v + 56));
        mem_w32(v + 8, mem_r32(v + 8) + mem_r32(v + 60));
        mem_w32(v + 12, mem_r32(v + 12) + mem_r32(v + 64));
        mem_w16(v + 20, mem_r16(s + 16));
        mem_w16(v + 22, mem_r16(s + 18));
        mem_w16(v + 24, mem_r16(s + 20));
        mem_w16(v + 20, mem_r16(v + 20) + mem_r16(v + 72));
        mem_w16(v + 22, mem_r16(v + 22) + mem_r16(v + 74));
        const s32 p = mem_r16s(v + 20);
        mem_w16(v + 24, mem_r16(v + 24) + mem_r16(v + 76));
        if (p >= 4097) {
            mem_w16(v + 20, ((u32)(0x2000 - p)));
            const u32 r = mem_r16(v + 24) + 0x2000u;
            mem_w16(v + 22, mem_r16(v + 22) + 0x2000u);
            mem_w16(v + 24, r);
        }
        if (mem_r16s(v + 20) < -4096) {
            mem_w16(v + 20, ((u32)(-8192 - mem_r16s(v + 20))));
            const u32 r = mem_r16(v + 24) + 0x2000u;
            mem_w16(v + 22, mem_r16(v + 22) + 0x2000u);
            mem_w16(v + 24, r);
        }
        for (size_t _i1 = 0; _i1 < 2; ++_i1) { const u32 o = ((const u32[]){22u, 24u})[_i1]; 
            if (mem_r16s(v + o) >= 0x2000) mem_w16(v + o, mem_r16(v + o) - 0x4000u);
            if (mem_r16s(v + o) < -8192) mem_w16(v + o, mem_r16(v + o) + 0x4000u);
         }
    }
    if ((mem_r32(v) & 0x800u) && (~mem_r32(v) & 0x1000u)) {
        mem_w32(v, mem_r32(v) & ~0x800u);
        if (~mem_r8(mem_r32(G_WORLD)) & 0x10u)
            mem_w32(v + 8, mem_r32(v + 8) + ((u32)(view_ground_clearance(v + 4))));
        else
            view_clamp_box(v + 124, v + 140, v + 4);
    }
    if (~mem_r16(v) & 0x400u) {
        mem_w32(v + 156, mem_r32(v + 4) - mem_r32(old));
        mem_w32(v + 160, mem_r32(v + 8) - mem_r32(old + 4));
        mem_w32(v + 164, mem_r32(v + 12) - mem_r32(old + 8));
        mem_w16(v + 172, mem_r16(v + 20) - mem_r16(FRAME_AT(f, 0x20)));
        mem_w16(v + 174, mem_r16(v + 22) - mem_r16(FRAME_AT(f, 0x22)));
        mem_w16(v + 176, mem_r16(v + 24) - mem_r16(FRAME_AT(f, 0x24)));
    } else {
        mem_w32(v, mem_r32(v) & ~0x400u);
        for (size_t _i2 = 0; _i2 < 3; ++_i2) { const u32 o = ((const u32[]){156u, 160u, 164u})[_i2]; mem_w32(v + o, 0); }
        for (size_t _i3 = 0; _i3 < 3; ++_i3) { const u32 o = ((const u32[]){172u, 174u, 176u})[_i3]; mem_w16(v + o, 0); }
    }
    if (mem_r32(mem_r32(G_SCENE)) & 1u) debug_view_text(v);
}

/* 80079CFC */
void view_clamp_box(u32 lo, u32 hi, u32 pos)
{
    
    if (mem_r32s(pos) < mem_r32s(lo)) mem_w32(pos, mem_r32(lo));
    if (mem_r32s(pos + 4) < mem_r32s(lo + 4)) mem_w32(pos + 4, mem_r32(lo + 4));
    if (mem_r32s(pos + 8) < mem_r32s(lo + 8)) mem_w32(pos + 8, mem_r32(lo + 8));
    if (mem_r32s(hi) < mem_r32s(pos)) mem_w32(pos, mem_r32(hi));
    if (mem_r32s(hi + 4) < mem_r32s(pos + 4)) mem_w32(pos + 4, mem_r32(hi + 4));
    if (mem_r32s(hi + 8) < mem_r32s(pos + 8)) mem_w32(pos + 8, mem_r32(hi + 8));
}

/* 80079CB0 */
s32 view_ground_clearance(u32 pos)
{
    
    GUEST_FRAME(f, 40);
    const s32 d = ground_probe(pos, FRAME_AT(f, 0x10), FRAME_AT(f, 0x18)) - 540672 - mem_r32s(pos + 4);
    return d < 0 ? d : 0;
}

/* 80079B1C */
s32 ground_probe(u32 pos, u32 normal, u32 flags)
{
    
    GUEST_FRAME(f, 80);
    const s32 px = mem_r32s(pos), pz = mem_r32s(pos + 8);
    s32 x = (px >> 23) + 128, z = (pz >> 23) + 128;
    if (x < 0) x &= 7;
    if (z < 0) z &= 7;
    if (x >= 256) x = (x & 7) + 248;
    const s32 zz = (z >= 256 ? (z & 7) + 248 : z) << 8;
    __auto_type no_normal = [&] {
        if (!normal) return;
        mem_w16(normal, 0);
        mem_w16(normal + 2, 0xF000);
        mem_w16(normal + 4, 0);
    };
    if (!(mem_r16(mem_r32(mem_r32(G_WORLD) + 584) + 2 * ((u32)(x + zz))) & 0x1FFu)) {
        no_normal();
        return 0;
    }
    const u32 a = FRAME_AT(f, 0x10), b = FRAME_AT(f, 0x20), out = FRAME_AT(f, 0x30);
    mem_w32(a, ((u32)(px)));
    mem_w32(a + 4, ((u32)(-12288000)));
    mem_w32(a + 8, mem_r32(pos + 8));
    mem_w32(b + 4, 0);
    mem_w32(b, mem_r32(pos));
    mem_w32(b + 8, mem_r32(pos + 8));
    if (ray_cell(a, b, out, G_SCRATCH) > 0x7FFFFFFE) {
        no_normal();
        if (flags) mem_w32(flags, 0);
        return 0;
    }
    if (normal) {
        const u32 n = mem_r32(K_HIT_NORMAL);
        mem_w16(normal, mem_r16(n));
        mem_w16(normal + 2, mem_r16(n + 2));
        mem_w16(normal + 4, mem_r16(n + 4));
    }
    if (flags) mem_w32(flags, mem_r32(K_HIT_FLAGS));
    return mem_r32s(out + 4);
}

/* 800779C8 */
void look_angles(u32 pos, s32 k, u32 out)
{
    
    GUEST_FRAME(f, 24);
    if (k > 0) {
        const u32 e = slot(((u32)(k)));
        if (mem_r32(e) & 0x4000u) {
            aim_angles(pos, e + 8, out);
            mem_w16(out + 4, 0);
            return;
        }
    }
    mem_w16(out, 0);
    mem_w16(out + 2, 0);
    mem_w16(out + 4, 0);
}

/* 800317F0 */
s32 aim_angles(u32 obj, u32 target, u32 out)
{
    
    GUEST_FRAME(f, 96);
    const u32 mat = FRAME_AT(f, 0x10), v = FRAME_AT(f, 0x30);
    rot_matrix_yxz_t(obj + 16, mat);
    for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(mat + 4 * r));
    s32 dx = (mem_r32s(obj) - mem_r32s(target)) >> 12;
    s32 dy = (mem_r32s(obj + 4) - mem_r32s(target + 4)) >> 12;
    s32 dz = (mem_r32s(obj + 8) - mem_r32s(target + 8)) >> 12;
    s32 dist = 0x100000;
    if (!(0xAFFF < absv(dx) + absv(dy) + absv(dz))) dist = length3(dx, dy, dz);
    mem_w32(v, ((u32)(dx)));
    mem_w32(v + 4, ((u32)(dy)));
    mem_w32(v + 8, ((u32)(dz)));
    apply_rot_matrix_lv(v, v);
    dx = mem_r32s(v);
    dy = mem_r32s(v + 4);
    dz = mem_r32s(v + 8);
    const s32 h = absv(dx) + absv(dz);
    s32 flat = 0x100000;
    if (!(0x57FFF < h)) {
        const s32 sh = 0xAFFF < h ? 3 : 0;
        flat = length3(dx >> sh, 0, dz >> sh) << sh;
    }
    mem_w16(out, ((u32)(ratan2(dy, flat))));
    mem_w16(out + 2, ((u32)(-ratan2(dx, -dz))));
    const s32 roll = -ratan2(dx, dy);
    const bool behind = absv(mem_r16s(out + 2)) >= 4097;
    mem_w16(out + 4, ((u32)(roll)));
    return behind ? -dist : dist;
}

static s32 ease_step(s32 cur, s32 want, bool gap_first)
{
    const s32 d = absv(cur - want);
    return gap_first ? (d + 2) >> 2 : (d >> 2) + 2;
}

void ease_look(u32 v, s32 p, s32 y, s32 r, bool gap_first)
{
    const s32 q0 = ease_step(mem_r16s(v + 180), p, gap_first);
    const s32 q1 = ease_step(mem_r16s(v + 182), y, gap_first);
    const s32 q2 = ease_step(mem_r16s(v + 184), r, gap_first);
    const s32 want[3] = {p, y, r}, q[3] = {q0, q1, q2};
    for (u32 k = 0; k < 3; ++k) {
        const u32 at = v + 180 + 2 * k;
        if (mem_r16s(at) < want[k]) mem_w16(at, mem_r16(at) + ((u32)(q[k])));
        if (want[k] < mem_r16s(at)) mem_w16(at, mem_r16(at) - ((u32)(q[k])));
    }
    for (u32 k = 0; k < 3; ++k) {
        const u32 at = v + 180 + 2 * k;
        const s32 d = mem_r16s(at) - want[k];
        if (d >= 0 ? d < q[k] : want[k] - mem_r16s(at) < q[k]) mem_w16(at, ((u32)(want[k])));
    }
}

void look_buttons(s32* p, s32* y)
{
    const u32 sc = mem_r32(G_SCENE);
    const u32 k = mem_r32(sc + 312);
    if (k & 0x10u) (*p) -= mem_r32s(sc + 332);
    if (k & 0x20u) (*y) += mem_r32s(sc + 336);
    const u32 b = mem_r32(sc + 296);
    if (b & 0x100000u) (*y) += 0x2000;
    if (b & 0x10000u) (*p) += 0x1000;
    if (b & 0x20000u) (*p) -= 0x1000;
    if (b & 0x40000u) (*y) -= 0x1000;
    if (b & 0x80000u) (*y) += 0x1000;
}

void look_wrap_yaw(u32 v, s32 y)
{
    if (mem_r16s(v + 182) - y < -8192) mem_w16(v + 182, mem_r16(v + 182) + 0x4000u);
    if (mem_r16s(v + 182) - y >= 8193) mem_w16(v + 182, mem_r16(v + 182) - 0x4000u);
}

bool look_snap_held(void)
{
    const u32 sc = mem_r32(G_SCENE);
    return (mem_r32(sc + 300) & 0x100000u) || (mem_r32(sc + 308) & 0x100000u);
}

void look_relative(u32 v, u32 out)
{
    if (mem_r32(v) & 0x100u) {
        attitude_integrate_to(mem_r32(v + 52) + 16, v + 180, out);
        const u32 s = mem_r32(v + 52);
        mem_w16(v + 72, mem_r16(out) - mem_r16(s + 16));
        mem_w16(v + 74, mem_r16(out + 2) - mem_r16(s + 18));
        mem_w16(v + 76, mem_r16(out + 4) - mem_r16(s + 20));
    } else {
        attitude_integrate_to(v + 20, v + 180, out);
        mem_w16(v + 72, mem_r16(out) - mem_r16(v + 20));
        mem_w16(v + 74, mem_r16(out + 2) - mem_r16(v + 22));
        mem_w16(v + 76, mem_r16(out + 4) - mem_r16(v + 24));
    }
}

/* 80077A30 */
void cam_chase(u32 v)
{
    
    GUEST_FRAME(f, 32);
    const u32 out = FRAME_AT(f, 0x10);
    s32 k = -1;
    if (mem_r32(mem_r32(G_SCENE) + 296) & 0x2000u) k = mem_r32s(v + 188);
    look_angles((mem_r32(v) & 0x100u) ? mem_r32(v + 52) : v + 4, k, out);
    s32 p = mem_r16s(out), y = mem_r16s(out + 2);
    const s32 r = mem_r16s(out + 4);
    look_buttons(&(p), &(y));
    look_wrap_yaw(v, y);
    if (look_snap_held()) {
        mem_w16(v + 180, ((u32)(p)));
        mem_w16(v + 182, ((u32)(y)));
        mem_w16(v + 184, ((u32)(r)));
        view_mark(v);
    } else {
        ease_look(v, p, y, r, false);
    }
    look_relative(v, out);
}

void look_camera(u32 v, s32 k)
{
    GUEST_FRAME(f, 128);
    const u32 ang = FRAME_AT(f, 0x10), vec = FRAME_AT(f, 0x18), ma = FRAME_AT(f, 0x28), mb = FRAME_AT(f, 0x48);
    look_angles((mem_r32(v) & 0x100u) ? mem_r32(v + 52) : v + 4, k, ang);
    s32 p = mem_r16s(ang), y = mem_r16s(ang + 2);
    const s32 r = mem_r16s(ang + 4);
    look_buttons(&(p), &(y));
    look_wrap_yaw(v, y);
    if (look_snap_held()) {
        mem_w16(v + 180, ((u32)(p)));
        mem_w16(v + 182, ((u32)(y)));
        mem_w16(v + 184, ((u32)(r)));
        view_mark(v);
    } else {
        ease_look(v, p, y, r, true);
    }
    rot_matrix_yxz(mem_r32(v + 52) + 16, ma);
    rot_matrix_yxz(v + 180, mb);
    mul_matrix(ma, mb);
    for (u32 i = 0; i < 5; ++i) gte_ctc2(i, mem_r32(ma + 4 * i));
    gte_mtc2(0, mem_r32(v + 44));
    gte_mtc2(1, mem_r32(v + 48));
    gte_op(0x486012);
    mem_w32(vec, gte_mfc2(25));
    mem_w32(vec + 4, gte_mfc2(26));
    mem_w32(vec + 8, gte_mfc2(27));
    mem_w32(v + 56, mem_r32(vec) << 6);
    mem_w32(v + 60, mem_r32(vec + 4) << 6);
    mem_w32(v + 64, mem_r32(vec + 8) << 6);
    look_relative(v, ang);
}

/* 80077DD0 */
void cam_look(u32 v)
{
    
    look_camera(v, (mem_r32(mem_r32(G_SCENE) + 296) & 0x2000u) ? mem_r32s(v + 188) : -1);
}

/* 80078234 */
void cam_target(u32 v, u32 k)
{
    
    look_camera(v, ((s32)(k)));
}

/* 8007895C */
void cam_spin(u32 v)
{
    
    GUEST_FRAME(f, 136);
    const u32 ma = FRAME_AT(f, 0x28), mb = FRAME_AT(f, 0x48), vv = FRAME_AT(f, 0x68), vec = FRAME_AT(f, 0x18), ang = FRAME_AT(f, 0x10);
    mem_w16(v + 184, 0);
    const u32 k = (mem_r32(mem_r32(G_WORLD) + 12) << 7) & 0x1F80u;
    const s32 s = mem_r16s(G_SIN_COS + k) >> 2;
    const s32 w = 0x1000 - s;
    mem_w16(v + 180, ((u32)(-w)));
    mem_w16(v + 182, ((u32)(w << 1)));
    rot_matrix_yxz(mem_r32(v + 52) + 16, ma);
    rot_matrix_yxz(v + 180, mb);
    mul_matrix(ma, mb);
    mem_w16(vv, mem_r16(v + 44));
    mem_w16(vv + 2, mem_r16(v + 46));
    mem_w16(vv + 4, mem_r16(v + 48));
    for (u32 i = 0; i < 5; ++i) gte_ctc2(i, mem_r32(ma + 4 * i));
    gte_mtc2(0, mem_r32(vv));
    gte_mtc2(1, mem_r32(vv + 4));
    gte_op(0x486012);
    mem_w32(vec, gte_mfc2(25));
    mem_w32(vec + 4, gte_mfc2(26));
    mem_w32(vec + 8, gte_mfc2(27));
    mem_w32(v + 56, mem_r32(vec) << 6);
    mem_w32(v + 60, mem_r32(vec + 4) << 6);
    mem_w32(v + 64, mem_r32(vec + 8) << 6);
    look_relative(v, ang);
}

void orbit_offset(u32 v, u32 frame_sp, u32 shift)
{
    const u32 e = mem_r32(v + 52);
    const s32 p = mem_r16s(v + 212), y = mem_r16s(v + 214), r = mem_r16s(v + 216);
    const s32 ep = mem_r16s(e + 16), ey = mem_r16s(e + 18), er = mem_r16s(e + 20);
    const u32 mat = frame_sp + 0x10, vv = frame_sp + 0x30, vec = frame_sp + 0x38;
    mem_w16(vv, 0);
    mem_w16(vv + 2, 0);
    mem_w16(vv + 4, ((u32)((0 - mem_r32s(v + 228)) >> shift)));
    rot_matrix_yxz(v + 212, mat);
    for (u32 i = 0; i < 5; ++i) gte_ctc2(i, mem_r32(mat + 4 * i));
    gte_mtc2(0, mem_r32(vv));
    gte_mtc2(1, mem_r32(vv + 4));
    gte_op(0x486012);
    mem_w32(vec, gte_mfc2(25));
    mem_w32(vec + 4, gte_mfc2(26));
    mem_w32(vec + 8, gte_mfc2(27));
    mem_w32(v + 56, mem_r32(vec) << shift);
    mem_w32(v + 60, mem_r32(vec + 4) << shift);
    mem_w16(v + 72, ((u32)(p - ep)));
    mem_w16(v + 74, ((u32)(y - ey)));
    mem_w16(v + 76, ((u32)(r - er)));
    mem_w32(v + 64, mem_r32(vec + 8) << shift);
}

static void roll_decay(u32 v)
{
    if (mem_r16s(v + 216) >= 0x11) mem_w16(v + 216, mem_r16(v + 216) - 0x10u);
    if (mem_r16s(v + 216) < -0x10) mem_w16(v + 216, mem_r16(v + 216) + 0x10u);
    if (absv(mem_r16s(v + 216)) < 0x10) mem_w16(v + 216, 0);
}

static s32 ramp(u32 v)
{
    s32 a = mem_r32s(v + 208) << 7;
    if (a >= 0x1001) a = 0x1000;
    return a;
}

static void pull_back(u32 v, s32 limit, s32 a, s32 mul)
{
    const s32 d = mem_r32s(v + 228);
    if (limit < d) return;
    s32 t = a * mul;
    t = (t < 0 ? t + 0xFFF : t) >> 12;
    mem_w32(v + 228, ((u32)(d + (t << 12))));
}

/* 80078B28 */
void cam_orbit_turn(u32 v)
{
    
    GUEST_FRAME(f, 96);
    if (mem_r32(mem_r32(G_SCENE)) & 0x20000000u) return;
    const u32 n = mem_r32(v + 208);
    const s32 a = ramp(v);
    if (!n) {
        mem_w32(v + 228, ((u32)((0 - mem_r16s(v + 48)) << 6)));
        const u32 y = mem_r16(v + 22);
        mem_w16(v + 214, y + 0x2000u);
        if (((s16)(y + 0x2000u)) < -0x2000) mem_w16(v + 214, y + 0x6000u);
        if (mem_r16s(v + 214) >= 0x2001) mem_w16(v + 214, mem_r16(v + 214) - 0x4000u);
    }
    pull_back(v, 0xAEFFFF, a, 10);
    if (!(mem_r16s(v + 212) < -0x7FF)) mem_w16(v + 212, mem_r16(v + 212) - ((u32)(a >> 7)));
    const u32 y = mem_r16(v + 214) + ((u32)(a >> 7));
    mem_w16(v + 214, y);
    if (((s16)(y)) >= 0x2001) mem_w16(v + 214, y - 0x4000u);
    mem_w32(v + 208, mem_r32(v + 208) + 1);
    orbit_offset(v, FRAME_AT(f, 0), 9);
}

/* 80078D70 */
void cam_orbit_rise(u32 v)
{
    
    GUEST_FRAME(f, 96);
    if (mem_r32(mem_r32(G_SCENE)) & 0x20000000u) return;
    const u32 n = mem_r32(v + 208);
    const s32 a = ramp(v);
    if (!n) {
        mem_w32(v + 228, ((u32)(0x190000 - (mem_r16s(v + 48) << 6))));
        mem_w16(v + 214, mem_r16(v + 22));
        mem_w16(v + 216, mem_r16(v + 24));
    }
    pull_back(v, 0xAEFFFF, a, 20);
    if (!(mem_r16s(v + 212) < -0x7FF)) mem_w16(v + 212, mem_r16(v + 212) - ((u32)(a >> 7)));
    roll_decay(v);
    const u32 y = mem_r16(v + 214) + ((u32)(a >> 7));
    mem_w16(v + 214, y);
    if (((s16)(y)) >= 0x2001) mem_w16(v + 214, y - 0x4000u);
    mem_w32(v + 208, mem_r32(v + 208) + 1);
    orbit_offset(v, FRAME_AT(f, 0), 9);
}

/* 80078FDC */
void cam_orbit_pull(u32 v)
{
    
    GUEST_FRAME(f, 96);
    if (mem_r32(mem_r32(G_SCENE)) & 0x20000000u) return;
    const u32 n = mem_r32(v + 208);
    const s32 a = ramp(v);
    if (!n) {
        mem_w32(v + 228, ((u32)(0x190000 - (mem_r16s(v + 48) << 6))));
        mem_w16(v + 214, mem_r16(v + 22));
        mem_w16(v + 216, mem_r16(v + 24));
    }
    pull_back(v, 0x3E7FFF, a, 10);
    roll_decay(v);
    mem_w32(v + 208, mem_r32(v + 208) + 1);
    orbit_offset(v, FRAME_AT(f, 0), 9);
}

/* 800791E8 */
void cam_orbit_sway(u32 v)
{
    
    GUEST_FRAME(f, 96);
    if (mem_r32(mem_r32(G_SCENE)) & 0x20000000u) return;
    s32 t = mem_r32s(v + 208) << 5;
    if (t >= 0x1001) t = 0x1000;
    s32 s = 0 - (rsin(t >> 1) << 9);
    s = ((s < 0 ? s + 0xFFF : s) >> 12) - 0xE00;
    const s32 a = 0x2000 - (rsin(t >> 2) << 1);
    mem_w16(v + 212, ((u32)(s)));
    const u32 y = mem_r16(mem_r32(v + 52) + 18) + ((u32)(a));
    mem_w16(v + 214, y);
    if (((s16)(y)) < -0x2000) mem_w16(v + 214, y + 0x4000u);
    if (mem_r16s(v + 214) >= 0x2001) mem_w16(v + 214, mem_r16(v + 214) - 0x4000u);
    mem_w32(v + 228, ((u32)(((0 - mem_r16s(v + 48)) << 10) - (a << 9))));
    mem_w32(v + 208, mem_r32(v + 208) + 1);
    orbit_offset(v, FRAME_AT(f, 0), 9);
}

/* 8007754C */
void cam_debug_orbit(u32 v, u32 pad)
{
    
    GUEST_FRAME(f, 96);
    if ((pad & 0x40u) && mem_r16s(v + 212) < 0x1000) mem_w16(v + 212, mem_r16(v + 212) + 0x80u);
    if ((pad & 0x10u) && !(mem_r16s(v + 212) < -0xFFF)) mem_w16(v + 212, mem_r16(v + 212) - 0x80u);
    if (pad & 0x80u) {
        const u32 y = mem_r16(v + 214);
        mem_w16(v + 214, y - 0x80u);
        if (((s16)(y - 0x80u)) < -0x2000) mem_w16(v + 214, y + 0x3F80u);
    }
    if (pad & 0x20u) {
        const u32 y = mem_r16(v + 214);
        mem_w16(v + 214, y + 0x80u);
        if (((s16)(y + 0x80u)) >= 0x2001) mem_w16(v + 214, y - 0x3F80u);
    }
    if ((pad & 0x400u) && !(0x31FFFF < mem_r32s(v + 228))) mem_w32(v + 228, mem_r32(v + 228) + 0xA000u);
    if ((pad & 0x800u) && mem_r32s(v + 228) > 0) mem_w32(v + 228, mem_r32(v + 228) - 0xA000u);
    orbit_offset(v, FRAME_AT(f, 0), 7);
}

/* 80077004 */
void cam_debug_free(u32 pos, u32 motion, u32 vel, u32 pad)
{
    
    GUEST_FRAME(f, 64);
    const u32 b = FRAME_AT(f, 0x10);
    memset(b, 0, 24);
    const s32 sh = (2 * ((s32)(pad))) & 4;
    void add16(u32 at, s32 d) { mem_w16(at, mem_r16(at) + ((u32)(d))); }
    void add32(u32 at, s32 d) { mem_w32(at, mem_r32(at) + ((u32)(d))); }
    if (pad & 0x10u) add16(b, -64);
    if (pad & 0x40u) add16(b, 64);
    if (pad & 0x20u) add16(b + 4, 64);
    if (pad & 0x80u) add16(b + 4, -64);
    if (pad & 0x200u) add16(b + 2, 64);
    if (pad & 0x100u) add16(b + 2, -64);
    if ((pad & 0x14u) == 0x14u) add16(b, 60);
    if ((pad & 0x44u) == 0x44u) add16(b, -60);
    if ((pad & 0x24u) == 0x24u) add16(b + 4, -60);
    if ((pad & 0x84u) == 0x84u) add16(b + 4, 60);
    if ((pad & 0x204u) == 0x204u) add16(b + 2, -60);
    if ((pad & 0x104u) == 0x104u) add16(b + 2, 60);
    for (size_t _i4 = 0; _i4 < 3; ++_i4) { const u32 o = ((const u32[]){0u, 4u, 2u})[_i4]; mem_w16(b + o, ((u32)(mem_r16s(b + o) << sh))); }
    if (pad & 0x1000u) add32(b + 16, 0x40000);
    if (pad & 0x4000u) add32(b + 16, -0x40000);
    if (((s16)(pad)) < 0) add32(b + 8, -0x40000);
    if (pad & 0x2000u) add32(b + 8, 0x40000);
    if (pad & 0x400u) add32(b + 12, -0x40000);
    if (pad & 0x800u) add32(b + 12, 0x40000);
    if ((pad & 0x1004u) == 0x1004u) add32(b + 16, -258048);
    if ((pad & 0x4004u) == 0x4004u) add32(b + 16, 258048);
    if ((pad & 0x8004u) == 0x8004u) add32(b + 8, 258048);
    if ((pad & 0x2004u) == 0x2004u) add32(b + 8, -258048);
    if ((pad & 0x404u) == 0x404u) add32(b + 12, 258048);
    if ((pad & 0x804u) == 0x804u) add32(b + 12, -258048);
    for (size_t _i5 = 0; _i5 < 3; ++_i5) { const u32 o = ((const u32[]){8u, 16u, 12u})[_i5]; mem_w32(b + o, ((u32)(mem_r32s(b + o) << sh))); }
    for (u32 k = 0; k < 4; ++k) mem_w32(motion + 4 * k, mem_r32(b + 8 + 4 * k));
    mem_w32(motion + 16, mem_r32(b));
    mem_w32(motion + 20, mem_r32(b + 4));
    attitude_integrate(pos + 16, motion + 16);
    rotate_by_angles(motion, pos + 16, vel);
    if ((pad & 0xC00u) == 0xC00u) {
        mem_w32(pos + 16, 0xF000);
        mem_w16(pos + 20, 0);
    }
    if ((pad & 6u) == 6u) {
        mem_w16(pos + 16, 0);
        mem_w16(pos + 18, 0);
        mem_w16(pos + 20, 0);
    }
    mem_w32(pos, mem_r32(pos) + mem_r32(vel));
    mem_w32(pos + 4, mem_r32(pos + 4) + mem_r32(vel + 4));
    mem_w32(pos + 8, mem_r32(pos + 8) + mem_r32(vel + 8));
}

/* 8007867C */
void replay_look(u32 v)
{
    
    GUEST_FRAME(f, 24);
    s32 p = 0, y = 0;
    look_buttons(&(p), &(y));
    look_wrap_yaw(v, y);
    if (look_snap_held()) {
        mem_w16(v + 180, ((u32)(p)));
        mem_w16(v + 182, ((u32)(y)));
        mem_w16(v + 184, 0);
        view_mark(v);
    } else {
        const s32 q0 = (absv(mem_r16s(v + 180) - p) + 2) >> 2;
        const s32 q1 = (absv(mem_r16s(v + 182) - y) + 2) >> 2;
        const s32 q2 = (absv(mem_r16s(v + 184)) + 2) >> 2;
        if (mem_r16s(v + 180) < p) mem_w16(v + 180, mem_r16(v + 180) + ((u32)(q0)));
        if (p < mem_r16s(v + 180)) mem_w16(v + 180, mem_r16(v + 180) - ((u32)(q0)));
        if (mem_r16s(v + 182) < y) mem_w16(v + 182, mem_r16(v + 182) + ((u32)(q1)));
        if (y < mem_r16s(v + 182)) mem_w16(v + 182, mem_r16(v + 182) - ((u32)(q1)));
        if (mem_r16s(v + 184) < 0) mem_w16(v + 184, mem_r16(v + 184) + ((u32)(q2)));
        if (mem_r16s(v + 184) > 0) mem_w16(v + 184, mem_r16(v + 184) - ((u32)(q2)));
        const s32 dp = mem_r16s(v + 180) - p;
        if (dp < 0 ? p - mem_r16s(v + 180) < q0 : dp < q0) mem_w16(v + 180, ((u32)(p)));
        const s32 dy = mem_r16s(v + 182) - y;
        if (dy < 0 ? y - mem_r16s(v + 182) < q1 : dy < q1) mem_w16(v + 182, ((u32)(y)));
        const s32 r = mem_r16s(v + 184);
        if (r < 0 ? -r < q2 : r < q2) mem_w16(v + 184, 0);
    }
    attitude_integrate_to(v + 20, v + 180, v + 20);
}

/* 8007AFFC */
void replay_director(u32 v)
{
    
    GUEST_FRAME(f, 88);
    const u32 sc = mem_r32(G_SCENE);
    mem_w32(FRAME_AT(f, 0x10), v + 268);
    mem_w32(FRAME_AT(f, 0x18), v + 292);
    mem_w32(FRAME_AT(f, 0x14), v + 308);
    mem_w32(FRAME_AT(f, 0x1C), v + 332);
    s32 len = 450;
    s32 pick = -1;
    const bool cut = (mem_r32(sc + 300) & 0x209B80u) != 0;
    mem_w32(FRAME_AT(f, 0x20), cut);
    const u32 b = mem_r32(sc + 296);
    if (b & 0x209B00u) len = 0;
    mem_w32(FRAME_AT(f, 0x2C), ((u32)(len)));
    if (b & 0x100u) pick = 0;
    if (b & 0x200u) pick = 3;
    if (b & 0x800u) pick = 1;
    if (b & 0x1000u) pick = 2;
    if (b & 0x8000u) pick = 4;
    if (b & 0x200000u) pick = 5;
    mem_w32(FRAME_AT(f, 0x28), ((u32)(pick)));
    bool alt = mem_r16(v + 348) && (mem_r32(sc + 36) & 0x100u);
    if (mem_r16(v + 348) == 2) alt = false;
    mem_w32(FRAME_AT(f, 0x24), alt);
    const u32 args = FRAME_AT(f, 0x30);
    mem_w32(args + 12, v + 44);
    if (alt) {
        mem_w32(args, v + 308);
        mem_w32(args + 8, v + 332);
        mem_w32(args + 4, v + 268);
    } else {
        mem_w32(args, v + 268);
        mem_w32(args + 8, v + 292);
        mem_w32(args + 4, v + 308);
    }
    const u32 state = mem_r32(v + 204);
    if (state == 0) {
        view_mark(v);
        mem_w32(v + 352, 0);
        for (u32 k = 0; k < 12; k += 4) mem_w32(v + 244 + k, mem_r32(v + 4 + k));
        mem_w16(v + 260, mem_r16(v + 20));
        mem_w16(v + 262, mem_r16(v + 22));
        mem_w16(v + 264, mem_r16(v + 24));
        s32 shot = pick;
        if (shot < 0) {
            const u32 n = mem_r32(v + 240);
            mem_w32(v + 240, n + 1);
            shot = mem_r8(K_SHOT_ORDER + (n & 0x1Fu));
        }
        mem_w32(v + 236, ((u32)(shot)));
        const s32 s = mem_r32s(v + 236);
        u32 table;
        if (!(~mem_r8(mem_r32(G_WORLD)) & 0x10u)) {
            table = mem_r16(v + 348) ? 0x800BCE28u : 0x800B40ECu + 8 * ((u32)(s % 3));
        } else {
            table = mem_r16(v + 348) ? 0x800B40DCu + 8 * ((u32)(s % 2)) : 0x800B40ACu + 8 * ((u32)(s % 6));
        }
        mem_w32(K_DIRECTOR, table);
        mem_w32(v + 204, 1);
    } else if (state != 1) {
        copy_view_from_shot(v);
        return;
    }
    const u32 shot = mem_r32(K_DIRECTOR);
    const s32 cap = mem_r16s(shot + 4);
    const u32 done = replay_shot(mem_r32(shot), args, v + 352, cap < len ? cap : len);
    if (mem_r16(mem_r32(K_DIRECTOR) + 6) == 1) {
        replay_follow(v + 356, v + 244);
        mem_w32(v + 52, v + 244);
    } else {
        mem_w32(v + 52, v + 356);
    }
    if (done || mem_r32(FRAME_AT(f, 0x20)) || mem_r16(v + 350)) {
        mem_w16(v + 350, 0);
        mem_w32(FRAME_AT(f, 0x20), 0);
        mem_w32(v + 204, 0);
    }
    copy_view_from_shot(v);
}

void copy_view_from_shot(u32 v)
{
    const u32 s = mem_r32(v + 52);
    for (u32 k = 0; k < 24; k += 4) mem_w32(v + 4 + k, mem_r32(s + k));
}

/* 8007AE40 */
void replay_follow(u32 a, u32 b)
{
    
    s32 p = mem_r16s(b + 16), y = mem_r16s(b + 18), r = mem_r16s(b + 20);
    const s32 ty = mem_r16s(a + 18), tp = mem_r16s(a + 16), tr = mem_r16s(a + 20);
    if (y - ty < -8192) y += 0x4000;
    if (y - ty >= 8193) y -= 0x4000;
    if (r - tr < -8192) r += 0x4000;
    if (r - tr >= 8193) r -= 0x4000;
    const s32 qp = (absv(p - tp) + 1) >> 4, qy = (absv(y - ty) + 1) >> 3, qr = (absv(r - tr) + 1) >> 4;
    if (p < tp) p += qp;
    if (tp < p) p -= qp;
    if (y < ty) y += qy;
    if (ty < y) y -= qy;
    if (r < tr) r += qr;
    if (tr < r) r -= qr;
    if (p - tp < 0 ? tp - p < qp : p - tp < qp) p = qp;
    if (y - ty < 0 ? ty - y < qy : y - ty < qy) y = qy;
    if (r - tr < 0 ? tr - r < qr : r - tr < qr) r = qr;
    mem_w16(b + 16, ((u32)(p)));
    mem_w16(b + 18, ((u32)(y)));
    mem_w16(b + 20, ((u32)(r)));
    mem_w32(b, mem_r32(a));
    mem_w32(b + 4, mem_r32(a + 4));
    mem_w32(b + 8, mem_r32(a + 8));
}

/* 80027608 */
u32 debug_text(u32 x, u32 y, u32 s)
{
    
    u32 c = mem_r8(s++);
    const u32 buf = mem_r32(K_DEBUG_TEXT);
    u32 n = mem_r32(buf);
    u32 at = buf + 8 * n + 4;
    const u32 font = mem_r32(buf + 4 * mem_r32(buf + 0xE20) + 0xE14);
    const u32 row = y << 16;
    while (c) {
        ++n;
        if (((s32)(n)) >= 451) {
            --n;
            break;
        }
        const s32 k = ((s32)(c)) - 32;
        const u32 col = 6 * ((u32)(k & 0xF));
        const u32 line = ((u32)(6 * (k >> 4) + 64)) << 8;
        mem_w32(at, (x & 0xFFFFu) | row);
        x += 6;
        mem_w32(at + 4, col | line | font);
        at += 8;
        c = mem_r8(s++);
    }
    mem_w32(mem_r32(K_DEBUG_TEXT), n);
    return x;
}

/* 800276C8 */
u32 debug_number(u32 x, u32 y, s32 value, u32 fmt)
{
    
    GUEST_FRAME(f, 40);
    const u32 digits = fmt & 0xFFu;
    const u32 fl = fmt & 0xF00u;
    if (digits >= 10) return 0xFFFFFFFFu;
    u32 at = FRAME_AT(f, 0x19);
    s32 v = absv(value);
    mem_w8(FRAME_AT(f, 0x19), 0);
    mem_w8(FRAME_AT(f, 0x18), '0');
    for (u32 i = 0; i < digits; ++i) {
        --at;
        if (v) {
            mem_w8(at, ((u32)(v % 10 + '0')));
            v /= 10;
        } else if (i) {
            if (fl & 0x400u) {
                ++at;
                break;
            }
            mem_w8(at, (fl & 0x100u) ? '0' : ' ');
        }
    }
    if (fl & 0x200u) {
        --at;
        mem_w8(at, value >= 0 ? '+' : '-');
    }
    return debug_text(x, y, at);
}

/* 800277F0 */
u32 debug_hex(u32 x, u32 y, u32 value, s32 n)
{
    
    GUEST_FRAME(f, 56);
    const u32 table = FRAME_AT(f, 0x10);
    for (u32 k = 0; k < 16; ++k) mem_w8(table + k, mem_r8(K_HEX_DIGITS + k));
    if (n >= 10) return 0xFFFFFFFFu;
    u32 at = FRAME_AT(f, 0x28);
    mem_w8(at, 0);
    s32 v = ((s32)(value));
    for (s32 i = 0; i < n; ++i) {
        --at;
        mem_w8(at, mem_r8(table + ((u32)(v & 0xF))));
        v >>= 4;
    }
    return debug_text(x, y, at);
}

/* 80077460 */
void debug_view_text(u32 v)
{
    
    GUEST_FRAME(f, 32);
    const u32 x = debug_text(230, 180, 0x800BCE24u) + 12;
    debug_hex(x, 180, mem_r32(v), 8);
    debug_hex(x, 186, mem_r32(v + 80), 8);
    debug_number(x, 192, mem_r32s(v + 4) >> 12, 519);
    debug_number(x, 198, mem_r32s(v + 8) >> 12, 519);
    debug_number(x, 204, mem_r32s(v + 12) >> 12, 519);
    debug_number(x, 210, mem_r16s(v + 20), 519);
    debug_number(x, 216, mem_r16s(v + 22), 519);
    debug_number(x, 222, mem_r16s(v + 24), 519);
}
