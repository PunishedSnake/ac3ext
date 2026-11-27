/*
 * common.c - translated from upstream AC3-decomp engine/sim/game/common.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

void rotation_from_angles(u32 ang, u32 out, const u8 layout[9])
{
    s32 t(u32 i) { return ((s32)(mem_r16s(G_SIN_COS + 2u * i))); }
    const u32 ax = mem_r16(ang) & 0x3FFFu, ay = mem_r16(ang + 2) & 0x3FFFu, az = mem_r16(ang + 4) & 0x3FFFu;
    const s32 cx = t(ax + 0x1000), cz = t(az + 0x1000), sy = t(ay), sz = t(az), sx = t(ax);
    void set_ir(s32 ir0, s32 ir1, s32 ir2, s32 ir3) {
        gte_mtc2(8, ((u32)(ir0)));
        gte_mtc2(9, ((u32)(ir1)));
        gte_mtc2(10, ((u32)(ir2)));
        gte_mtc2(11, ((u32)(ir3)));
    }
    s32 mac(u32 n) { return ((s32)(gte_mfc2(24 + n))); }
    void put(s32 k, s32 v) { mem_w16(out + layout[k], ((u32)(v))); }

    set_ir(cx, sy, sz, cz);
    gte_op(0x190003D);
    const s32 cy = t(ay + 0x1000);
    const s32 cx_sy = mac(1), cx_sz = mac(2), cx_cz = mac(3);
    set_ir(cy, sz, cz, cx);
    put(0, cx_sy >> 16);
    gte_op(0x190003D);
    put(1, cx_sz >> 16);
    put(2, cx_cz >> 16);
    const s32 cy_sz = mac(1), cy_cz = mac(2), cy_cx = mac(3);
    gte_mtc2(8, ((u32)(sy)));
    gte_mtc2(9, ((u32)(cz)));
    gte_mtc2(10, ((u32)(sz)));
    put(3, cy_cx >> 16);
    gte_op(0x190003D);
    put(4, -sx >> 2);
    const s32 sy_cz = mac(1), sy_sz = mac(2);
    set_ir(sx, sy_cz >> 14, cy_sz >> 14, cy_cz >> 14);
    gte_op(0x190003D);
    const s32 a = mac(1), b = mac(2), c = mac(3);
    gte_mtc2(8, ((u32)(sx)));
    gte_mtc2(9, ((u32)(sy_sz >> 14)));
    put(5, (a - cy_sz) >> 16);
    gte_op(0x190003D);
    put(6, (b - sy_cz) >> 16);
    put(7, (sy_sz + c) >> 16);
    put(8, (cy_cz + ((s32)(gte_mfc2(25)))) >> 16);
}

/* 80030778 */
void rot_matrix_yxz(u32 ang, u32 out)
{
    
    static const u8 layout[9] = {4, 6, 8, 16, 10, 2, 12, 14, 0};
    rotation_from_angles(ang, out, layout);
}

/* 800308F0 */
void rot_matrix_yxz_t(u32 ang, u32 out)
{
    
    static const u8 layout[9] = {12, 2, 8, 16, 14, 6, 4, 10, 0};
    rotation_from_angles(ang, out, layout);
}

void load_scratch_rotation(void)
{
    for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(G_SCRATCH + 4 * r));
}

static s32 sqrt_of_sum(Gte* gte, u32 scale_shift)
{
    const s32 sum = ((s32)(gte_mfc2(25))) + ((s32)(gte_mfc2(26))) + ((s32)(gte_mfc2(27)));
    gte_mtc2(30, ((u32)(sum)));
    if (sum <= 0) return 0;
    const s32 lz = ((s32)(gte_mfc2(31))) & 0xFE;
    const s32 top = lz < 0x18 ? wrap_sar(sum, ((u32)(0x18 - lz)))
                              : ((s32)(wrap_shl(((u32)(sum)), ((u32)(lz - 0x18)))));
    const s32 t = mem_r16s(G_SQRT_TABLE + ((u32)((top - 0x40) * 2)));
    const s32 up = (0x1F - lz) >> 1;
    return ((s32)(wrap_shl(((u32)(((s32)(wrap_shl(((u32)(t)), ((u32)(up))))) >> 12)),
                                      scale_shift)));
}

/* 80083DFC */
s32 vec_distance(u32 a, u32 b)
{
    
    const s32 dx = mem_r32s(a) - mem_r32s(b), dy = mem_r32s(a + 4) - mem_r32s(b + 4), dz = mem_r32s(a + 8) - mem_r32s(b + 8);
    const s32 x = dx >> 12, y = dy >> 12, z = dz >> 12;
    gte_mtc2(9, ((u32)(x)));
    gte_mtc2(10, ((u32)(y)));
    gte_mtc2(11, ((u32)(z)));
    gte_op(0xA00428);
    const s32 manhattan = (x < 0 ? -x : x) + (y < 0 ? -y : y) + (z < 0 ? -z : z);
    if (0x58000 < manhattan) return 0x100000;
    u32 shift = 0;
    if (0xB000 < manhattan) {
        gte_mtc2(9, ((u32)(dx >> 15)));
        gte_mtc2(10, ((u32)(dy >> 15)));
        gte_mtc2(11, ((u32)(dz >> 15)));
        shift = 3;
        gte_op(0xA00428);
    }
    return sqrt_of_sum(&(g_gte), shift);
}

/* 80083F40 */
s32 length3(s32 x, s32 y, s32 z)
{
    
    gte_mtc2(9, ((u32)(x)));
    gte_mtc2(10, ((u32)(y)));
    gte_mtc2(11, ((u32)(z)));
    gte_op(0xA00428);
    return sqrt_of_sum(&(g_gte), 0);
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
    s32 t(u32 i) { return ((s32)(mem_r16s(G_SIN_COS + 2u * i))); }
    const u32 ax = mem_r16(ang) & 0x3FFFu, ay = mem_r16(ang + 2) & 0x3FFFu, az = mem_r16(ang + 4) & 0x3FFFu;
    const s32 cx = t(ax + 0x1000), cz = t(az + 0x1000), sy = t(ay), sz = t(az), sx = t(ax);
    void set_ir(s32 ir0, s32 ir1, s32 ir2, s32 ir3) {
        gte_mtc2(8, ((u32)(ir0)));
        gte_mtc2(9, ((u32)(ir1)));
        gte_mtc2(10, ((u32)(ir2)));
        gte_mtc2(11, ((u32)(ir3)));
    }
    s32 mac(u32 n) { return ((s32)(gte_mfc2(24 + n))); }
    set_ir(cx, sy, sz, cz);
    gte_op(0x190003D);
    const s32 cy = t(ay + 0x1000);
    const s32 cx_sy = mac(1), cx_sz = mac(2), cx_cz = mac(3);
    set_ir(cy, sz, cz, cx);
    mem_w16(out + 4, ((u32)(cx_sy >> 14)));
    gte_op(0x190003D);
    mem_w16(out + 6, ((u32)(cx_sz >> 14)));
    mem_w16(out + 8, ((u32)(cx_cz >> 14)));
    const s32 cy_sz = mac(1), cy_cz = mac(2), cy_cx = mac(3);
    gte_mtc2(8, ((u32)(sy)));
    gte_mtc2(9, ((u32)(cz)));
    gte_mtc2(10, ((u32)(sz)));
    mem_w16(out + 16, ((u32)(cy_cx >> 14)));
    gte_op(0x190003D);
    mem_w16(out + 10, ((u32)(-sx)));
    const s32 sy_cz = mac(1), sy_sz = mac(2);
    set_ir(sx, sy_cz >> 14, cy_sz >> 14, cy_cz >> 14);
    gte_op(0x190003D);
    const s32 a = mac(1), b = mac(2), c = mac(3);
    gte_mtc2(8, ((u32)(sx)));
    gte_mtc2(9, ((u32)(sy_sz >> 14)));
    mem_w16(out + 2, ((u32)((a - cy_sz) >> 14)));
    gte_op(0x190003D);
    mem_w16(out + 12, ((u32)((b - sy_cz) >> 14)));
    mem_w16(out + 14, ((u32)((sy_sz + c) >> 14)));
    mem_w16(out + 0, ((u32)((cy_cz + mac(1)) >> 14)));
}

/* 80030BDC */
void rot_matrix_xzy_14(u32 ang, u32 out)
{
    s32 t(u32 i) { return ((s32)(mem_r16s(G_SIN_COS + 2u * i))); }
    const u32 ax = mem_r16(ang) & 0x3FFFu, ay = mem_r16(ang + 2) & 0x3FFFu, az = mem_r16(ang + 4) & 0x3FFFu;
    const s32 cx = t(ax + 0x1000), cy = t(ay + 0x1000), sy = t(ay), sz = t(az), sx = t(ax);
    void set_ir(s32 ir0, s32 ir1, s32 ir2, s32 ir3) {
        gte_mtc2(8, ((u32)(ir0)));
        gte_mtc2(9, ((u32)(ir1)));
        gte_mtc2(10, ((u32)(ir2)));
        gte_mtc2(11, ((u32)(ir3)));
    }
    s32 mac(u32 n) { return ((s32)(gte_mfc2(24 + n))); }
    set_ir(cx, sz, sy, cy);
    gte_op(0x190003D);
    const s32 cz = t(az + 0x1000);
    const s32 cx_sz = mac(1), cx_sy = mac(2), cx_cy = mac(3);
    set_ir(cz, cx, cy, sy);
    mem_w16(out + 2, ((u32)(-cx_sz >> 14)));
    gte_op(0x190003D);
    mem_w16(out + 12, ((u32)(-cx_sy >> 14)));
    mem_w16(out + 14, ((u32)(sx)));
    const s32 cz_cx = mac(1), cz_cy = mac(2), cz_sy = mac(3);
    gte_mtc2(8, ((u32)(sz)));
    gte_mtc2(9, ((u32)(cy)));
    gte_mtc2(10, ((u32)(sy)));
    mem_w16(out + 16, ((u32)(cx_cy >> 14)));
    gte_op(0x190003D);
    mem_w16(out + 8, ((u32)(cz_cx >> 14)));
    const s32 sz_sy = mac(2), sz_cy = mac(1);
    set_ir(sx, cz_sy >> 14, cz_cy >> 14, sz_sy >> 14);
    gte_op(0x190003D);
    const s32 a = mac(1), b = mac(2), c = mac(3);
    gte_mtc2(8, ((u32)(sx)));
    gte_mtc2(9, ((u32)(sz_cy >> 14)));
    mem_w16(out + 0, ((u32)((cz_cy - c) >> 14)));
    gte_op(0x190003D);
    mem_w16(out + 6, ((u32)((sz_cy + a) >> 14)));
    mem_w16(out + 10, ((u32)((sz_sy - b) >> 14)));
    mem_w16(out + 4, ((u32)((cz_sy + mac(1)) >> 14)));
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
    __auto_type pitch = [&] {
        const s32 p = mem_r16s(ang);
        return p < 0 ? -p : p;
    };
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
    __auto_type load_rt = [&] {
        for (u32 k = 0; k < 5; ++k) gte_ctc2(k, mem_r32(mat + 4 * k));
    };
    rot_matrix_yxz_14(r, mat);
    load_rt();
    apply_rot_matrix_lv(va, a);
    apply_rot_matrix_lv(vb, b);
    rot_matrix_yxz_14(ang, mat);
    load_rt();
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
    load_rt();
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
    for (u32 k = 0; k < 5; ++k) gte_ctc2(k, mem_r32(mat + 4 * k));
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
