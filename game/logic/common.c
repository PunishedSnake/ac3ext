/*
 * common.c - translated from upstream AC3-decomp engine/sim/game/common.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

static s32 times(s32 a, s32 b) { return (s16)a * (s16)b; }

/* the matrix of three angles (16384 to a turn), 1 << (28 - shift) to one;
 * layout: where each of its elements goes */
void rotation_from_angles(u32 ang, u32 out, const u8 layout[9], u32 shift)
{
    s32 t(u32 i) { return ((s32)(mem_r16s(G_SIN_COS + 2u * i))); }
    const u32 ax = mem_r16(ang) & 0x3FFFu, ay = mem_r16(ang + 2) & 0x3FFFu, az = mem_r16(ang + 4) & 0x3FFFu;
    const s32 sx = t(ax), cx = t(ax + 0x1000), sy = t(ay), cy = t(ay + 0x1000), sz = t(az), cz = t(az + 0x1000);
    const s32 cy_sz = times(cy, sz), cy_cz = times(cy, cz), sy_sz = times(sy, sz), sy_cz = times(sy, cz);
    const s32 m[9] = { times(cx, sy), times(cx, sz), times(cx, cz), times(cy, cx), -sx * 16384,
                       times(sx, sy_cz >> 14) - cy_sz, times(sx, cy_sz >> 14) - sy_cz, sy_sz + times(sx, cy_cz >> 14), cy_cz + times(sx, sy_sz >> 14) };
    for (u32 k = 0; k < 9; ++k) mem_w16(out + layout[k], (u32)(m[k] >> shift));
}

/* 80030778 */
void rot_matrix_yxz(u32 ang, u32 out)
{
    
    static const u8 layout[9] = {4, 6, 8, 16, 10, 2, 12, 14, 0};
    rotation_from_angles(ang, out, layout, 16);
}

/* 800308F0 */
void rot_matrix_yxz_t(u32 ang, u32 out)
{
    
    static const u8 layout[9] = {12, 2, 8, 16, 14, 6, 4, 10, 0};
    rotation_from_angles(ang, out, layout, 16);
}

void load_scratch_rotation(void) { geom_rot_at(G_SCRATCH); }

/* the root of a sum of squares, times 1 << scale_shift, by the game's table */
static s32 root_of(s32 sum, u32 scale_shift)
{
    if (sum <= 0) return 0;
    const s32 lz = sign_bits((u32)sum) & 0xFE;
    const s32 top = lz < 0x18 ? wrap_sar(sum, ((u32)(0x18 - lz)))
                              : ((s32)(wrap_shl(((u32)(sum)), ((u32)(lz - 0x18)))));
    const s32 t = mem_r16s(G_SQRT_TABLE + ((u32)((top - 0x40) * 2)));
    const s32 up = (0x1F - lz) >> 1;
    return ((s32)(wrap_shl(((u32)(((s32)(wrap_shl(((u32)(t)), ((u32)(up))))) >> 12)),
                                      scale_shift)));
}
static s32 squares(s32 x, s32 y, s32 z) { return wrap_add(wrap_add(times(x, x), times(y, y)), times(z, z)); }

/* 80083DFC */
s32 vec_distance(u32 a, u32 b)
{
    
    const s32 dx = mem_r32s(a) - mem_r32s(b), dy = mem_r32s(a + 4) - mem_r32s(b + 4), dz = mem_r32s(a + 8) - mem_r32s(b + 8);
    const s32 x = dx >> 12, y = dy >> 12, z = dz >> 12;
    const s32 manhattan = (x < 0 ? -x : x) + (y < 0 ? -y : y) + (z < 0 ? -z : z);
    if (0x58000 < manhattan) return 0x100000;
    if (0xB000 < manhattan) return root_of(squares(dx >> 15, dy >> 15, dz >> 15), 3);
    return root_of(squares(x, y, z), 0);
}

/* 80083F40 */
s32 length3(s32 x, s32 y, s32 z)
{
    return root_of(squares(x, y, z), 0);
}

/* 80030D54 */
s32 ratan2(s32 x, s32 y)
{
    
    GUEST_FRAME(f, 32);
    s32 base[8];
    for (u32 i = 0; i < 8; ++i) {
        base[i] = mem_r32s(G_ATAN_OCTANT + 4 * i);
        mem_w32(FRAME_AT(f, 4 * i), ((u32)(base[i])));
    }
    if (y == 0 && x == 0) return 0;
    s32 oct = 0;
    bool neg = false;
    if (x < 0) {
        oct = 4;
        x = -x;
        neg = true;
    }
    bool steep = x < y;
    if (y < 0) {
        oct += 2;
        y = -y;
        neg = !neg;
        steep = x < y;
    }
    s32 q = 0;
    if (steep) {
        q = ((s32)(wrap_div(((s32)(((u32)(x)) << 11)), y).lo));
    } else {
        if (y != x) {
            ++oct;
            neg = !neg;
        }
        q = ((s32)(wrap_div(((s32)(((u32)(y)) << 11)), x).lo));
    }
    s32 a = mem_r16s(G_ATAN_TABLE + ((u32)(q * 2)));
    if (neg) a = -a;
    a += base[oct & 7];
    if (a >= 0x2000) a -= 0x4000;
    return a;
}

/* 80045090 */
s32 off_axis_angle(u32 v)
{
    
    const s32 x = mem_r32s(v), y = mem_r32s(v + 4);
    const s32 manhattan = (x < 0 ? -x : x) + (y < 0 ? -y : y);
    s32 r;
    if (manhattan > 360447) {
        r = 0x100000;
    } else {
        const u32 sh = manhattan <= 45055 ? 0u : 3u;
        const s32 xs = x >> sh, ys = y >> sh;
        r = ((s32)(wrap_shl(((u32)(square_root0(xs * xs + ys * ys))), sh)));
    }
    const s32 a = ratan2(r, mem_r32s(v + 8));
    return a < 0 ? -a : a;
}

/* 80044F94 */
void to_local(u32 obj, u32 target, u32 out)
{
    
    GUEST_FRAME(f, 80);
    const u32 mat = FRAME_AT(f, 0x10), v = FRAME_AT(f, 0x30);
    rot_matrix_yxz_t(obj + 16, mat);
    mem_w32(v, ((u32)((mem_r32s(target) - mem_r32s(obj)) >> 12)));
    mem_w32(v + 4, ((u32)((mem_r32s(target + 4) - mem_r32s(obj + 4)) >> 12)));
    mem_w32(v + 8, ((u32)((mem_r32s(target + 8) - mem_r32s(obj + 8)) >> 12)));
    apply_matrix_lv(mat, v, out);
}

/* 80045024 */
void to_frame(u32 origin, u32 mat, u32 target, u32 out)
{
    
    GUEST_FRAME(f, 40);
    const u32 v = FRAME_AT(f, 0x10);
    mem_w32(v, ((u32)((mem_r32s(target) - mem_r32s(origin)) >> 12)));
    mem_w32(v + 4, ((u32)((mem_r32s(target + 4) - mem_r32s(origin + 4)) >> 12)));
    mem_w32(v + 8, ((u32)((mem_r32s(target + 8) - mem_r32s(origin + 8)) >> 12)));
    apply_matrix_lv(mat, v, out);
}

/* 800451AC */
void from_local(u32 obj, u32 offset, u32 out)
{
    
    GUEST_FRAME(f, 64);
    const u32 mat = FRAME_AT(f, 0x10);
    rot_matrix_yxz(obj + 16, mat);
    apply_matrix_lv(mat, offset, out);
    mem_w32(out, mem_r32(out) + mem_r32(obj));
    const u32 z = mem_r32(out + 8);
    mem_w32(out + 4, mem_r32(out + 4) + mem_r32(obj + 4));
    mem_w32(out + 8, z + mem_r32(obj + 8));
}

/* 80030A68 */
void rot_matrix_yxz_14(u32 ang, u32 out)
{
    static const u8 layout[9] = {4, 6, 8, 16, 10, 2, 12, 14, 0};
    rotation_from_angles(ang, out, layout, 14);
}

/* 80030BDC */
void rot_matrix_xzy_14(u32 ang, u32 out)
{
    s32 t(u32 i) { return ((s32)(mem_r16s(G_SIN_COS + 2u * i))); }
    const u32 ax = mem_r16(ang) & 0x3FFFu, ay = mem_r16(ang + 2) & 0x3FFFu, az = mem_r16(ang + 4) & 0x3FFFu;
    const s32 sx = t(ax), cx = t(ax + 0x1000), sy = t(ay), cy = t(ay + 0x1000), sz = t(az), cz = t(az + 0x1000);
    const s32 cz_cy = times(cz, cy), cz_sy = times(cz, sy), sz_cy = times(sz, cy), sz_sy = times(sz, sy);
    const s32 m[9] = { cz_cy - times(sx, sz_sy >> 14), -times(cx, sz), cz_sy + times(sx, sz_cy >> 14),
                       sz_cy + times(sx, cz_sy >> 14), times(cz, cx), sz_sy - times(sx, cz_cy >> 14),
                       -times(cx, sy), sx * 16384, times(cx, cy) };
    for (u32 k = 0; k < 9; ++k) mem_w16(out + 2 * k, (u32)(m[k] >> 14));
}

/* 80030EB8 */
s32 asin_table(s32 v)
{
    
    s32 a = v < 0 ? -v : v;
    if (a >= 16385) a = 0x4000;
    const s32 r = mem_r16s(0x8001B4B4u + 2u * ((u32)(a)));
    return v < 0 ? -r : r;
}

/* 80030EF8 */
void rotate_by_angles(u32 vec, u32 ang, u32 out)
{
    
    GUEST_FRAME(f, 64);
    const u32 mat = FRAME_AT(f, 0x10);
    rot_matrix_yxz_14(ang, mat);
    apply_matrix_lv(mat, vec, out);
    const s32 z = mem_r32s(out + 8);
    mem_w32(out, ((u32)(mem_r32s(out) >> 2)));
    const s32 y = mem_r32s(out + 4);
    mem_w32(out + 8, ((u32)(z >> 2)));
    mem_w32(out + 4, ((u32)(y >> 2)));
}

/* 80030F64 */
void attitude_integrate(u32 ang, u32 rates)
{
    
    attitude_step(ang, rates, ang);
}

/* 800313A8 */
void attitude_integrate_to(u32 ang, u32 rates, u32 out)
{
    
    attitude_step(ang, rates, out);
}

void attitude_step(u32 ang, u32 rates, u32 out)
{
    GUEST_FRAME(f, 152);
    const u32 r = FRAME_AT(f, 0x30), mat = FRAME_AT(f, 0x10), va = FRAME_AT(f, 0x38), vb = FRAME_AT(f, 0x48), a = FRAME_AT(f, 0x58), b = FRAME_AT(f, 0x68);
    for (u32 k = 0; k < 16; k += 4) mem_w32(va + k, mem_r32(0x800234D8u + k));
    for (u32 k = 0; k < 16; k += 4) mem_w32(vb + k, mem_r32(0x800234E8u + k));
    const u32 r0 = mem_r16(rates);
    mem_w16(r, r0);
    mem_w16(r + 2, mem_r16(rates + 2));
    mem_w16(r + 4, mem_r16(rates + 4));
    s32 pitch(void) {
        const s32 p = mem_r16s(ang);
        return p < 0 ? -p : p;
    }
    void boost(u32 at, s32 limit) {
        const s32 v = mem_r16s(at);
        if ((v < 0 ? -v : v) < limit) mem_w16(at, ((u32)(mem_r16(at) << 1)));
    }
    if (pitch() >= 0xF91) {
        const s32 v = ((s16)(r0));
        if ((v < 0 ? -v : v) < 8) mem_w16(r, r0 << 1);
    }
    if (pitch() >= 0xF89) boost(r + 2, 8);
    if (pitch() >= 0xFC9) boost(r, 0xC);
    if (pitch() >= 0xFC1) boost(r + 2, 0xC);
    if (pitch() >= 0xFE1) boost(r, 0x10);
    if (pitch() >= 0xFDB) boost(r + 2, 0x10);
    rot_matrix_yxz_14(r, mat);
    geom_rot_at(mat);
    apply_rot_matrix_lv(va, a);
    apply_rot_matrix_lv(vb, b);
    rot_matrix_yxz_14(ang, mat);
    geom_rot_at(mat);
    apply_rot_matrix_lv(a, a);
    apply_rot_matrix_lv(b, b);
    const s32 ay = -mem_r32s(a + 4) >> 4;
    mem_w32(b, ((u32)(mem_r32s(b) >> 4)));
    mem_w32(b + 8, ((u32)(mem_r32s(b + 8) >> 4)));
    mem_w32(b + 4, ((u32)(mem_r32s(b + 4) >> 4)));
    s32 p = asin_table(ay);
    const s32 heading = ratan2(-mem_r32s(a), mem_r32s(a + 8));
    s32 h = -heading;
    mem_w16(r, ((u32)(-p)));
    mem_w16(r + 2, ((u32)(heading)));
    mem_w16(r + 4, 0);
    rot_matrix_xzy_14(r, mat);
    geom_rot_at(mat);
    apply_rot_matrix_lv(b, b);
    const s32 bx = mem_r32s(b) >> 2, by = mem_r32s(b + 4) >> 2, bz = mem_r32s(b + 8) >> 2;
    mem_w32(b, ((u32)(bx)));
    mem_w32(b + 4, ((u32)(by)));
    mem_w32(b + 8, ((u32)(bz)));
    s32 roll = ratan2(bx, -by);
    if (p > 0x1000) {
        p = 0x2000 - p;
        h += 0x2000;
        roll += 0x2000;
    }
    if (p < -0x1000) {
        p = -0x2000 - p;
        h += 0x2000;
        roll += 0x2000;
    }
    if (h >= 0x2000) h -= 0x4000;
    if (h < -0x2000) h += 0x4000;
    if (roll >= 0x2000) roll -= 0x4000;
    if (roll < -0x2000) roll += 0x4000;
    mem_w16(out, ((u32)(p)));
    mem_w16(out + 2, ((u32)(h)));
    mem_w16(out + 4, ((u32)(roll)));
}

/* 800319C8 */
s32 steer_to(u32 obj, u32 target, u32 turn)
{
    
    GUEST_FRAME(f, 104);
    const u32 ang = FRAME_AT(f, 0x40), mat = FRAME_AT(f, 0x10), v = FRAME_AT(f, 0x30);
    mem_w16(ang, mem_r16(obj + 0x10));
    mem_w16(ang + 4, 0);
    mem_w16(ang + 2, mem_r16(obj + 0x12));
    rot_matrix_yxz_t(ang, mat);
    geom_rot_at(mat);
    s32 dx = (mem_r32s(obj) - mem_r32s(target)) >> 12;
    s32 dy = (mem_r32s(obj + 4) - mem_r32s(target + 4)) >> 12;
    s32 dz = (mem_r32s(obj + 8) - mem_r32s(target + 8)) >> 12;
    s32 dist = 0x100000;
    if (!(0xAFFF < (dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy) + (dz < 0 ? -dz : dz))) dist = length3(dx, dy, dz);
    mem_w32(v, ((u32)(dx)));
    mem_w32(v + 4, ((u32)(dy)));
    mem_w32(v + 8, ((u32)(dz)));
    apply_rot_matrix_lv(v, v);
    dx = mem_r32s(v);
    dy = mem_r32s(v + 4);
    dz = mem_r32s(v + 8);
    const s32 flat = (dx < 0 ? -dx : dx) + (dz < 0 ? -dz : dz);
    s32 horiz = 0x100000;
    if (!(0x57FFF < flat)) {
        const u32 sh = 0xAFFF < flat ? 3u : 0u;
        horiz = ((s32)(wrap_shl(((u32)(length3(wrap_sar(dx, sh), 0, wrap_sar(dz, sh)))), sh)));
    }
    mem_w16(turn, ((u32)(ratan2(dy, horiz))));
    mem_w16(turn + 2, ((u32)(-ratan2(dx, -dz))));
    mem_w16(turn + 4, ((u32)(-ratan2(dx, dy))));
    const s32 yaw = mem_r16s(turn + 2);
    if ((yaw < 0 ? -yaw : yaw) > 0x1000) dist = -dist;
    return dist;
}
