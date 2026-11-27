/*
 * raycast.c - translated from upstream AC3-decomp engine/sim/game/raycast.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_HIT_NORMAL (0x800BD0C0u)

#define K_HIT_FLAGS (0x800BD0C4u)

/* 80083D88 */
s32 isqrt(s32 a)
{
    
    gte_mtc2(30, ((u32)(a)));
    if (a <= 0) return 0;
    const s32 lz = ((s32)(gte_mfc2(31))) & 0x1E;
    const s32 top = lz < 0x18 ? wrap_sar(a, ((u32)(0x18 - lz)))
                              : ((s32)(wrap_shl(((u32)(a)), ((u32)(lz - 0x18)))));
    const s32 t = mem_r16s(G_SQRT_TABLE + ((u32)((top - 0x40) * 2)));
    return ((s32)(wrap_shl(((u32)(t)), ((u32)((0x1F - lz) >> 1))))) >> 12;
}

/* 80098C68 */
bool ray_plane_clip(u32 start, u32 d, s32 y, u32 out)
{
    
    const s32 sy = mem_r32s(start + 4);
    const s32 dx = mem_r16s(d), dy = mem_r16s(d + 2), dz = mem_r16s(d + 4);
    const s32 k = wrap_sub(y, sy);
    if (dy > 0 || dy < 0) {
        if (dy > 0 ? y < sy : sy < y) return false;
        const s32 px = ((s32)(wrap_div(((s32)(((u32)(dx)) * ((u32)(k)))), dy).lo));
        mem_w32(out + 4, ((u32)(k)));
        mem_w32(out, ((u32)(px)));
        mem_w32(out + 8, wrap_div(((s32)(((u32)(dz)) * ((u32)(k)))), dy).lo);
    } else {
        if (y != sy) return false;
        mem_w32(out, ((u32)(dx)));
        mem_w32(out + 8, ((u32)(dz)));
        mem_w32(out + 4, ((u32)(k)));
    }
    if (dx < 0 ? mem_r32s(out) < dx : dx < mem_r32s(out)) {
        mem_w32(out, ((u32)(dx)));
        mem_w32(out + 4, ((u32)(dy)));
    }
    if (dz < 0 ? mem_r32s(out + 8) < dz : dz < mem_r32s(out + 8)) {
        mem_w32(out + 8, ((u32)(dz)));
        mem_w32(out + 4, ((u32)(dy)));
    }
    return mem_r32s(out + 4) != dy;
}

/* 80098DBC */
void ray_cells(u32 start, u32 end, u32 corners, u32 list, u32 grid)
{
    
    GUEST_FRAME(f, 0xE0);
    const u32 d = FRAME_AT(f, 0x10), p0 = FRAME_AT(f, 0x18), p1 = FRAME_AT(f, 0x28), marks = FRAME_AT(f, 0x38);
    if (mem_r32s(start + 4) < -3000 && mem_r32s(end + 4) < -3000) {
        mem_w32(list + 8, 0x200000);
        return;
    }
    mem_w16(d, mem_r16(end) - mem_r16(start));
    const u32 d_y = mem_r16(end + 4) - mem_r16(start + 4);
    mem_w16(d + 2, d_y);
    mem_w16(d + 4, mem_r16(end + 8) - mem_r16(start + 8));
    void copy3(u32 to, u32 from) {
        for (u32 k = 0; k < 12; k += 4) mem_w32(to + k, mem_r32(from + k));
    }
    void add3(u32 to, u32 from) {
        for (u32 k = 0; k < 12; k += 4) mem_w32(to + k, mem_r32(to + k) + mem_r32(from + k));
    }
    bool clip_p1_from_start = false;
    if (!(mem_r32s(start + 4) < -2999) && ((s16)(d_y)) < 0) {
        copy3(p0, start);
        clip_p1_from_start = true;
        if (!ray_plane_clip(start, d, -3000, p1)) copy3(p1, end);
        else add3(p1, start);
    }
    if (!clip_p1_from_start) {
        if (!ray_plane_clip(start, d, -3000, p0)) copy3(p0, start);
        else add3(p0, start);
        if (!ray_plane_clip(start, d, 0, p1)) copy3(p1, end);
        else add3(p1, start);
    }

    const u32 dx = mem_r16(p1) - mem_r16(p0);
    const s32 dxs = ((s16)(dx));
    const s32 adx = dxs < 0 ? -dxs : dxs;
    const u32 dz = mem_r16(p1 + 8) - mem_r16(p0 + 8);
    mem_w16(d, dx);
    mem_w16(d + 4, dz);
    mem_w16(d + 2, mem_r16(p1 + 4) - mem_r16(p0 + 4));
    const u32 fx = mem_r32(p0) & 0x7FFu, fz = mem_r32(p0 + 8) & 0x7FFu;
    const s32 cx = adx >> 11;
    s32 nx = cx + 2;
    const s32 dzs = ((s16)(dz));
    s32 nz = ((dzs < 0 ? -dzs : dzs) >> 11) + 2;
    s32 x0, z0;
    if (dxs < 0) {
        x0 = ((s16)(dx & 0xF800u));
        nx = cx + 1;
    } else if (fx != 0) {
        x0 = 0;
        nx = cx + 1;
    } else {
        x0 = -2048;
    }
    if (mem_r16s(d + 4) < 0) {
        z0 = ((s16)(mem_r16(d + 4) & 0xF800u));
        nz -= 1;
    } else if (fz != 0) {
        z0 = 0;
        nz -= 1;
    } else {
        z0 = -2048;
    }
    for (u32 k = 0; k < 32; ++k) mem_w32(marks + 4 * k, 0);

    gte_mtc2(12, (fx << 16) | fz);
    gte_mtc2(13, (((fx + ((u32)(mem_r16s(d)))) & 0xFFFFu) << 16) |
                     ((fz + ((u32)(mem_r16s(d + 4)))) & 0xFFFFu));
    u32 clamp16(s32 v) {
        if (0x7FFF < v) return 0x7FFF;
        if (v < -0x8000) return 0x8000;
        return ((u32)(v)) & 0xFFFFu;
    }
    if (nz + 1 >= 0) {
        const bool no_x = nx + 1 < 0;
        s32 zc = z0;
        for (s32 r = 0; r <= nz + 1; ++r, zc += 0x800) {
            const u32 sz = clamp16(zc);
            if (no_x) continue;
            s32 xc = x0;
            u32 at = ((u32)(r));
            for (s32 c = 0; c <= nx + 1; ++c, xc += 0x800, at += 0x20) {
                gte_mtc2(14, sz | (clamp16(xc) << 16));
                gte_op(0x1400006);
                const s32 side = ((s32)(gte_mfc2(24)));
                mem_w8(corners + at, side > 0 ? 1u : side < 0 ? 0xFFu : 0u);
            }
        }
    }
    if (nz >= 0) {
        for (s32 r = 0; r <= nz; ++r) {
            if (nx < 0) continue;
            for (s32 c = 0; c <= nx; ++c) {
                const u32 at = corners + ((u32)(r)) + 32 * ((u32)(c));
                const u32 a = mem_r8(at), b = mem_r8(at + 1), cc = mem_r8(at + 32), dd = mem_r8(at + 33);
                if (a == b && a == cc && a == dd && (a & b & cc & dd & 0xFFu)) continue;
                const u32 w = marks + 4 * ((u32)(r));
                mem_w32(w, mem_r32(w) | wrap_shl(1u, ((u32)(c))));
            }
        }
    }
    const s32 p0x = mem_r32s(p0), p0z = mem_r32s(p0 + 8);
    const s32 cell_x = (p0x >> 11) + 0x80, cell_z = (p0z >> 11) + 0x80;
    const s32 fxs = p0x & 0x7FF, fzs = p0z & 0x7FF;
    const u32 neg_y = 0u - mem_r32(start + 4);
    u32 out = list;
    if (nz >= 0) {
        s32 zc = z0;
        for (s32 r = 0; r <= nz; ++r, zc += 0x800) {
            if (nx < 0) continue;
            s32 xc = x0;
            const u32 w = mem_r32(marks + 4 * ((u32)(r)));
            for (s32 c = 0; c <= nx; ++c, xc += 0x800) {
                if (!(w & wrap_shl(1u, ((u32)(c))))) continue;
                u32 gx = ((u32)(cell_x + ((xc < 0 ? xc + 0x7FF : xc) >> 11)));
                u32 gz = ((u32)(cell_z + ((zc < 0 ? zc + 0x7FF : zc) >> 11)));
                u32 ix = ((s16)(gx)) < 0 ? (gx & 7u) : gx;
                u32 iz = ((s16)(gz)) < 0 ? (gz & 7u) : gz;
                if (((s16)(ix)) >= 0x100) ix = (ix & 7u) | 0xF8u;
                if (((s16)(iz)) >= 0x100) iz = (iz & 7u) | 0xF8u;
                const u32 tile = mem_r16(grid + ((u32)(((s16)(ix)) * 2)) +
                                      ((u32)(((s16)(iz)) * 512))) & 0x1FFu;
                if (!tile) continue;
                mem_w16(out, ((u32)(xc - fxs)) + mem_r16(p0) + 0x400u - mem_r16(start));
                mem_w16(out + 2, neg_y);
                mem_w32(out + 8, tile);
                mem_w16(out + 4, ((u32)(zc - fzs)) + mem_r16(p0 + 8) + 0x400u - mem_r16(start + 8));
                out += 12;
            }
        }
    }
    mem_w32(out + 8, 0x200000);
}

/* 80099428 */
void ray_matrix(u32 mat, u32 dir)
{
    
    GUEST_FRAME(f, 0x40);
    const u32 tmp = FRAME_AT(f, 0x10);
    void identity(u32 at) {
        for (u32 k = 0; k < 9; ++k) mem_w16(at + 2 * k, (k % 4 == 0) ? 0x1000u : 0u);
    }
    __auto_type multiply = [&] {
        for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(mat + 4 * r));
        for (u32 c = 0; c < 3; ++c) {
            gte_mtc2(9, mem_r16(tmp + 2 * c));
            gte_mtc2(10, mem_r16(tmp + 2 * c + 6));
            gte_mtc2(11, mem_r16(tmp + 2 * c + 12));
            gte_op(0x49E012);
            mem_w16(mat + 2 * c, gte_mfc2(9));
            mem_w16(mat + 2 * c + 6, gte_mfc2(10));
            mem_w16(mat + 2 * c + 12, gte_mfc2(11));
        }
    };
    identity(mat);
    const s32 flat = length3(mem_r16s(dir), 0, mem_r16s(dir + 4));
    const s32 y = mem_r16s(dir + 2);
    identity(tmp);
    mem_w16(tmp + 8, ((u32)(flat)));
    mem_w16(tmp + 16, ((u32)(flat)));
    mem_w16(tmp + 10, ((u32)(-y)));
    mem_w16(tmp + 14, ((u32)(y)));
    multiply();
    if (flat == 0) return;
    const s32 s = ((s32)(wrap_div(((s32)(((u32)(mem_r16s(dir))) << 12)), flat).lo));
    const s32 c = ((s32)(wrap_div(((s32)(((u32)(mem_r16s(dir + 4))) << 12)), flat).lo));
    identity(tmp);
    mem_w16(tmp + 4, ((u32)(-s)));
    mem_w16(tmp + 12, ((u32)(s)));
    mem_w16(tmp + 0, ((u32)(c)));
    mem_w16(tmp + 16, ((u32)(c)));
    multiply();
}

/* 80099750 */
void tile_transform(u32 vb, u32 offset, u32 out)
{
    
    const s32 ox = mem_r16s(offset), oy = mem_r16s(offset + 2), oz = mem_r16s(offset + 4);
    s32 n = mem_r32s(vb);
    u32 grp = vb + 4;
    u32 xy(u32 at) {
        return (((u32)(mem_r16s(at) + ox)) & 0xFFFFu) | (((u32)(mem_r16s(at + 2) + oy)) << 16);
    }
    __auto_type put = [&] {
        mem_w16(out, gte_mfc2(9));
        mem_w16(out + 2, gte_mfc2(10));
        mem_w16(out + 4, gte_mfc2(11));
        out += 8;
    };
    gte_mtc2(0, xy(grp));
    gte_mtc2(1, ((u32)(mem_r16s(grp + 12) + oz)));
    do {
        gte_op(0x486012);
        gte_mtc2(2, xy(grp + 4));
        gte_mtc2(3, ((u32)(mem_r16s(grp + 14) + oz)));
        put();
        gte_op(0x48E012);
        gte_mtc2(4, xy(grp + 8));
        gte_mtc2(5, ((u32)(mem_r16s(grp + 16) + oz)));
        put();
        gte_op(0x496012);
        grp += 20;
        n -= 3;
        gte_mtc2(0, xy(grp));
        gte_mtc2(1, ((u32)(mem_r16s(grp + 12) + oz)));
        put();
    } while (n > 0);
}

void ray_hit_list(u32 list, u32 stride, RayState* st)
{
    const s32 count = mem_r32s(list);
    u32 e = list + 4;
    u32 vtx(u32 i) { return (*st).verts + 8 * i; }
    void set_plane_from(u32 v) {
        gte_ctc2(8, (((u32)(-mem_r16s(v))) & 0xFFFFu) | (((u32)(-mem_r16s(v + 2))) << 16));
        gte_ctc2(9, ((u32)(-mem_r16s(v + 4))));
    }
    s32 normal_into_v0(u32 normal) {
        gte_mtc2(0, mem_r32(normal));
        gte_mtc2(1, mem_r32(normal + 4));
        gte_op(0x486012);
        const u32 x = gte_mfc2(9), y = gte_mfc2(10);
        const s32 z = ((s32)(gte_mfc2(11)));
        gte_mtc2(1, ((u32)(z)));
        gte_mtc2(0, (x & 0xFFFFu) | (y << 16));
        return z;
    }
    __auto_type nclip = [&] {
        gte_op(0x1400006);
        return ((s32)(gte_mfc2(24)));
    };
    void consider(s32 t, u32 normal, u32 flags) {
        if (t < 0 || (*st).max < t || !(t < (*st).best)) return;
        (*st).best = t;
        (*st).normal = normal;
        (*st).flags = flags;
    }
    for (s32 k = 0; k < count; ++k, e += stride) {
        const u32 flags = mem_r32(e);
        const u32 idx = mem_r32(e + 16);
        if (flags & 0x200u) {
            const u32 n0 = (*st).normals + mem_r16(e + 4);
            const s32 nz0 = normal_into_v0(n0);
            const u32 a3 = vtx(idx & 0xFF);
            if (nz0 < 0) {
                set_plane_from(a3);
                (*st).s1 = vtx((idx >> 8) & 0xFF);
                gte_op(0x4A6412);
                const u32 a0 = vtx((idx >> 16) & 0xFF);
                gte_mtc2(12, mem_r32(a3));
                gte_mtc2(13, mem_r32((*st).s1));
                const s32 q = ((s32)(wrap_div(((s32)(0u - (gte_mfc2(25) << 12))), nz0).lo));
                s32 side = nclip();
                gte_mtc2(12, mem_r32(a0));
                const s32 s2 = nclip();
                if (!(side < 0)) {
                    side = s2;
                    gte_mtc2(13, mem_r32(a3));
                    const s32 s3 = nclip();
                    if (!(side > 0) && !(s3 < 0)) consider(q, n0, flags);
                }
            }
            const u32 n1 = (*st).normals + mem_r16(e + 6);
            const s32 nz1 = normal_into_v0(n1);
            if (nz1 >= 0) continue;
            set_plane_from((*st).s1);
            u32 bits = idx >> 8;
            (*st).s1 = vtx(bits & 0xFF);
            gte_op(0x4A6412);
            bits >>= 8;
            const u32 a0 = vtx(bits & 0xFF);
            const u32 a1 = vtx(bits >> 8);
            gte_mtc2(12, mem_r32((*st).s1));
            gte_mtc2(13, mem_r32(a0));
            const s32 q = ((s32)(wrap_div(((s32)(0u - (gte_mfc2(25) << 12))), nz1).lo));
            const s32 side = nclip();
            gte_mtc2(12, mem_r32(a1));
            const s32 s2 = nclip();
            if (side > 0) continue;
            gte_mtc2(13, mem_r32((*st).s1));
            const s32 s3 = nclip();
            if (s2 < 0 || s3 > 0) continue;
            consider(q, n1, mem_r32(e));
            continue;
        }
        const u32 n0 = (*st).normals + mem_r16(e + 4);
        const s32 nz = normal_into_v0(n0);
        const u32 a3 = vtx(idx & 0xFF);
        if (nz >= 0) continue;
        set_plane_from(a3);
        (*st).s1 = vtx((idx >> 8) & 0xFF);
        gte_op(0x4A6412);
        const u32 a0 = vtx((idx >> 16) & 0xFF);
        const u32 a1 = vtx(idx >> 24);
        gte_mtc2(12, mem_r32(a3));
        gte_mtc2(13, mem_r32((*st).s1));
        const s32 q = ((s32)(wrap_div(((s32)(0u - (gte_mfc2(25) << 12))), nz).lo));
        if (flags & 0x100u) {
            const s32 s1v = nclip();
            gte_mtc2(12, mem_r32(a0));
            const s32 s2v = nclip();
            if (s1v < 0) continue;
            gte_mtc2(13, mem_r32(a3));
            const s32 s3v = nclip();
            if (s2v > 0) continue;
            if (!(s3v >= 0)) continue;
        } else {
            const s32 s1v = nclip();
            gte_mtc2(12, mem_r32(a1));
            const s32 s2v = nclip();
            if (s1v < 0) continue;
            gte_mtc2(13, mem_r32(a0));
            const s32 s3v = nclip();
            if (s2v > 0) continue;
            gte_mtc2(12, mem_r32(a3));
            const s32 s4v = nclip();
            if (s3v < 0) continue;
            if (s4v > 0) continue;
        }
        consider(q, (*st).normals + mem_r16(e + 4), mem_r32(e));
    }
}

s32 ray_frame(u32 delta, u32 dir, u32 mat, u32 m3)
{
    mem_w16(dir, mem_r16(delta));
    mem_w16(dir + 2, mem_r16(delta + 4));
    mem_w16(dir + 4, mem_r16(delta + 8));
    const s32 len = isqrt(vector_normal_ss(dir, dir));
    ray_matrix(mat, dir);
    mem_w32(mat + 0x1C, 0);
    mem_w32(mat + 0x18, 0);
    mem_w32(mat + 0x14, 0);
    for (u32 k = 0; k < 9; ++k) mem_w16(m3 + 2 * k, (k % 4 == 0) ? 0x1000u : 0u);
    mem_w32(m3 + 0x1C, 0);
    mem_w32(m3 + 0x18, 0);
    mem_w32(m3 + 0x14, 0);
    for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(mat + 4 * r));
    for (u32 c = 0; c < 3; ++c) {
        gte_mtc2(9, mem_r16(m3 + 2 * c));
        gte_mtc2(10, mem_r16(m3 + 2 * c + 6));
        gte_mtc2(11, mem_r16(m3 + 2 * c + 12));
        gte_op(0x49E012);
        mem_w16(m3 + 2 * c, gte_mfc2(9));
        mem_w16(m3 + 2 * c + 6, gte_mfc2(10));
        mem_w16(m3 + 2 * c + 12, gte_mfc2(11));
    }
    gte_ctc2(5, mem_r32(mat + 0x14));
    gte_ctc2(6, mem_r32(mat + 0x18));
    gte_ctc2(7, mem_r32(mat + 0x1C));
    const u32 t = m3 + 0x14;
    gte_mtc2(0, mem_r16(t) | (((u32)(mem_r16(t + 4))) << 16));
    gte_mtc2(1, mem_r32(t + 8));
    gte_op(0x480012);
    mem_w32(t, gte_mfc2(25));
    mem_w32(t + 4, gte_mfc2(26));
    mem_w32(t + 8, gte_mfc2(27));
    for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(m3 + 4 * r));
    gte_ctc2(5, mem_r32(m3 + 0x14));
    gte_ctc2(6, mem_r32(m3 + 0x18));
    gte_ctc2(7, mem_r32(m3 + 0x1C));
    gte_mtc2(14, 0);
    return len;
}

s32 ray_result(u32 dir, u32 out, const RayState* st)
{
    if (0x7FFF < (*st).best) {
        mem_w32(out + 8, 0);
        mem_w32(out + 4, 0);
        mem_w32(out, 0);
        mem_w32(K_HIT_NORMAL, 0);
    } else {
        mem_w32(out, ((u32)(mem_r16s(dir) * (*st).best)));
        mem_w32(out + 4, ((u32)(mem_r16s(dir + 2) * (*st).best)));
        mem_w32(K_HIT_NORMAL, (*st).normal);
        mem_w32(K_HIT_FLAGS, (*st).flags);
        mem_w32(out + 8, ((u32)(mem_r16s(dir + 4) * (*st).best)));
    }
    return (*st).best;
}

/* 80099894 */
s32 ray_hit_tiles(u32 delta, u32 out, u32 verts, u32 table, u32 list, u32 stale)
{
    
    GUEST_FRAME(f, 0x88);
    const u32 dir = FRAME_AT(f, 0x10);
    mem_w32(g_ac3.sp + 0x88 + 8, verts);
    mem_w32(g_ac3.sp + 0x88 + 12, table);
    const s32 len = ray_frame(delta, dir, FRAME_AT(f, 0x18), FRAME_AT(f, 0x38));

    RayState st;
    st.verts = verts;
    st.max = len;
    st.best = 0x7FFFFFFF;
    st.s1 = stale;
    for (u32 cell = list; !(mem_r32(cell + 8) & 0x200000u); cell += 12) {
        const u32 tile = mem_r32(table + 4 * (mem_r32(cell + 8) & 0x1FFu));
        mem_w32(FRAME_AT(f, 0x58), tile);
        tile_transform(mem_r32(tile + 4), cell, verts);
        st.normals = mem_r32(mem_r32(G_WORLD) + 0x25C);
        ray_hit_list(mem_r32(tile + 16), 48, &(st));
        ray_hit_list(mem_r32(tile + 12), 36, &(st));
    }
    return ray_result(dir, out, &(st));
}

/* 8009A800 */
s32 terrain_raycast(u32 a, u32 b, u32 out, u32 scratch)
{
    
    GUEST_FRAME(f, 0x290);
    const u32 s = FRAME_AT(f, 0x258), e = FRAME_AT(f, 0x268), cells = FRAME_AT(f, 0x18);
    const u32 env = mem_r32(G_WORLD) + 0x244;
    const u32 grid = mem_r32(env + 4);
    for (u32 k = 0; k < 12; k += 4) mem_w32(s + k, ((u32)(mem_r32s(a + k) >> 12)));
    for (u32 k = 0; k < 12; k += 4) mem_w32(e + k, ((u32)(mem_r32s(b + k) >> 12)));
    mem_w32(FRAME_AT(f, 0x10), grid);
    ray_cells(s, e, scratch, cells, grid);
    for (u32 k = 0; k < 12; k += 4) mem_w32(e + k, mem_r32(e + k) - mem_r32(s + k));
    mem_w32(FRAME_AT(f, 0x10), cells);
    const s32 r = ray_hit_tiles(e, out, scratch, mem_r32(env + 8), cells, a);
    for (u32 k = 0; k < 12; k += 4) mem_w32(out + k, mem_r32(out + k) + mem_r32(a + k));
    return r;
}

/* 8009A5D0 */
s32 ray_cell(u32 a, u32 b, u32 out, u32 scratch)
{
    
    GUEST_FRAME(f, 0x70);
    const u32 env = mem_r32(G_WORLD) + 0x244;
    const u32 grid = mem_r32(env + 4);
    const s32 x = mem_r32s(a), z = mem_r32s(a + 8);
    mem_w32(FRAME_AT(f, 0x18), ((u32)(x >> 12)));
    mem_w32(FRAME_AT(f, 0x1C), ((u32)(mem_r32s(a + 4) >> 12)));
    mem_w32(FRAME_AT(f, 0x20), ((u32)(z >> 12)));
    for (u32 k = 0; k < 12; k += 4) mem_w32(FRAME_AT(f, 0x28 + k), ((u32)(mem_r32s(a + k) >> 12)));
    for (u32 k = 0; k < 12; k += 4) mem_w32(FRAME_AT(f, 0x38 + k), ((u32)(mem_r32s(b + k) >> 12)));
    s32 cx = (x >> 23) + 0x80, cz = (z >> 23) + 0x80;
    if (cx < 0) cx &= 7;
    if (cz < 0) cz &= 7;
    if (cx >= 0x100) cx = (cx & 7) | 0xF8;
    if (cz >= 0x100) cz = (cz & 7) | 0xF8;
    const u32 tile = mem_r16(grid + 2u * ((u32)(cx)) + 512u * ((u32)(cz))) & 0x1FFu;
    if (!tile) {
        mem_w32(out, mem_r32(a));
        mem_w32(out + 4, mem_r32(a + 4));
        mem_w32(out + 8, mem_r32(a + 8));
        return 0x7FFFFFFF;
    }
    const u32 cell = FRAME_AT(f, 0x48);
    mem_w16(cell, ((u32)(0x400 - ((x >> 12) & 0x7FF))));
    mem_w16(cell + 4, ((u32)(0x400 - ((z >> 12) & 0x7FF))));
    mem_w32(cell + 8, tile);
    mem_w16(cell + 2, ((u32)(((s32)(0u - mem_r32(a + 4))) >> 12)));
    mem_w32(cell + 0x14, 0x200000u);
    for (u32 k = 0; k < 12; k += 4) mem_w32(FRAME_AT(f, 0x18 + k), ((u32)(wrap_sub(mem_r32s(b + k), mem_r32s(a + k)) >> 12)));
    mem_w32(FRAME_AT(f, 0x10), cell);
    const s32 r = ray_hit_tiles(FRAME_AT(f, 0x18), out, scratch, mem_r32(env + 8), cell, out);
    for (u32 k = 0; k < 12; k += 4) mem_w32(out + k, mem_r32(out + k) + mem_r32(a + k));
    return r;
}

/* 80066A9C */
u32 morph_vertices(s32 t, u32 from, u32 to, u32 out)
{
    
    gte_mtc2(8, ((u32)(t)));
    s32 n = mem_r32s(from);
    mem_w32(out, ((u32)(n)));
    u32 a = from + 4, b = to + 4, o = out + 4;
    void lerp(u32 xy, s32 z, u32 txy, s32 tz, u32 ox, u32 oy, u32 oz) {
        gte_mtc2(9, ((u32)(((s32)(((s16)(xy)))))));
        gte_mtc2(10, ((u32)(((s32)(xy)) >> 16)));
        gte_mtc2(11, ((u32)(z)));
        gte_ctc2(21, ((u32)(((s32)(((s16)(txy)))))));
        gte_ctc2(22, ((u32)(((s32)(txy)) >> 16)));
        gte_ctc2(23, ((u32)(tz)));
        gte_op(0x980011);
        mem_w16(ox, gte_mfc2(9));
        mem_w16(oy, gte_mfc2(10));
        mem_w16(oz, gte_mfc2(11));
    }
    do {
        const u32 za = mem_r32(a + 12), zb = mem_r32(b + 12);
        lerp(mem_r32(a), ((s16)(za)), mem_r32(b), ((s16)(zb)), o, o + 2, o + 12);
        lerp(mem_r32(a + 4), ((s32)(za)) >> 16, mem_r32(b + 4), ((s32)(zb)) >> 16, o + 4, o + 6, o + 14);
        lerp(mem_r32(a + 8), mem_r16s(a + 16), mem_r32(b + 8), mem_r16s(b + 16), o + 8, o + 10, o + 16);
        a += 20;
        b += 20;
        o += 20;
        n -= 3;
    } while (n > 0);
    return o;
}

/* 8009A944 */
s32 model_hit_tiles(u32 delta, u32 out, u32 work, u32 model, u32 verts, u32 offset, u32 stale)
{
    
    GUEST_FRAME(f, 0x80);
    const u32 dir = FRAME_AT(f, 0x10);
    mem_w32(g_ac3.sp + 0x80 + 4, out);
    mem_w32(g_ac3.sp + 0x80 + 12, model);
    const s32 len = ray_frame(delta, dir, FRAME_AT(f, 0x18), FRAME_AT(f, 0x38));
    tile_transform(verts, offset, work);
    RayState st;
    st.verts = work;
    st.normals = mem_r32(mem_r32(G_WORLD) + 0x25C);
    st.max = len;
    st.best = 0x7FFFFFFF;
    st.s1 = stale;
    ray_hit_list(mem_r32(model + 16), 48, &(st));
    ray_hit_list(mem_r32(model + 12), 36, &(st));
    return ray_result(dir, out, &(st));
}

/* 8009B4EC */
s32 model_raycast(u32 start, u32 delta, u32 e, u32 out, u32 scratch, u32 stale)
{
    
    GUEST_FRAME(f, 0x48);
    const u32 d = FRAME_AT(f, 0x18), offset = FRAME_AT(f, 0x28);
    for (u32 k = 0; k < 12; k += 4) mem_w32(d + k, ((u32)(mem_r32s(delta + k) >> 12)));
    for (u32 k = 0; k < 3; ++k)
        mem_w16(offset + 2 * k, ((u32)(wrap_sub(mem_r32s(e + 8 + 4 * k), mem_r32s(start + 4 * k)) >> 12)));
    const u32 models = mem_r32(mem_r32(G_WORLD) + 0x258) + 4u * mem_r8(e + 4);
    u32 model, verts, work = scratch;
    if (mem_r8(e + 5) & 4u) {
        const u32 frame = mem_r16(e + 6);
        s32 k = ((s16)(frame)) >> 12;
        const s32 t = ((s32)(frame & 0xFFFu));
        if (k < 0) k = 0;
        if (k >= 5) k = 4;
        if (t) {
            const s32 k1 = k < 4 ? k + 1 : 4;
            model = mem_r32(models + 4u * ((u32)(k)));
            const u32 next = mem_r32(models + 4u * ((u32)(k1)));
            verts = scratch;
            work = morph_vertices(t, mem_r32(model + 4), mem_r32(next + 4), scratch);
        } else {
            model = mem_r32(models + 4u * ((u32)(k)));
            verts = mem_r32(model + 4);
        }
    } else {
        model = mem_r32(models);
        verts = mem_r32(model + 4);
    }
    mem_w32(FRAME_AT(f, 0x10), verts);
    mem_w32(FRAME_AT(f, 0x14), offset);
    const s32 r = model_hit_tiles(d, out, work, model, verts, offset, stale);
    for (u32 k = 0; k < 12; k += 4) mem_w32(out + k, mem_r32(out + k) + mem_r32(start + k));
    return r;
}
