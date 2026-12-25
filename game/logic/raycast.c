/*
 * raycast.c - translated from upstream AC3-decomp engine/sim/game/raycast.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "ac3/tile_model.h"
#include "logic/tile_sets.h"

#define K_HIT_NORMAL (0x800BD0C0u)

#define K_HIT_FLAGS (0x800BD0C4u)

/* 80083D88 */
s32 isqrt(s32 a)
{
    if (a <= 0) return 0;
    const s32 lz = sign_bits((u32)a) & 0x1E;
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

    const u32 from = (fx << 16) | fz;
    const u32 to = (((fx + ((u32)(mem_r16s(d)))) & 0xFFFFu) << 16) | ((fz + ((u32)(mem_r16s(d + 4)))) & 0xFFFFu);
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
                const s32 side = screen_area(from, to, sz | (clamp16(xc) << 16));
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
                                      ((u32)(((s16)(iz)) * 512))) & g_tile_mask;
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

/* 80099428: the matrix that turns the ray's direction onto Z: about X by its
 * climb, then about Y by its heading */
void ray_matrix(u32 mat, u32 dir)
{
    const s32 x = mem_r16s(dir), y = mem_r16s(dir + 2), z = mem_r16s(dir + 4), flat = length3(x, 0, z);
    s16 m[9] = { 4096, 0, 0, 0, (s16)flat, (s16)-y, 0, (s16)y, (s16)flat };
    if (flat) {
        const s16 s = (s16)(x * 4096 / flat), c = (s16)(z * 4096 / flat);
        const s16 heading[9] = { c, 0, (s16)-s, 0, 4096, 0, s, 0, c };
        matrix_mul(m, m, heading);
    }
    matrix_put(mat, m);
}

/* 80099750 */
void tile_transform(u32 vb, u32 offset, u32 out)
{
    
    const s32 ox = mem_r16s(offset), oy = mem_r16s(offset + 2), oz = mem_r16s(offset + 4);
    s32 n = mem_r32s(vb);
    u32 grp = vb + 4;
    void put(u32 xy, u32 z) {
        v3_put(out, v3_short(in_view(v3((s16)(mem_r16s(xy) + ox), (s16)(mem_r16s(xy + 2) + oy), (s16)(mem_r16s(z) + oz)))));
        out += 8;
    }
    do {
        put(grp, grp + 12);
        put(grp + 4, grp + 14);
        put(grp + 8, grp + 16);
        grp += 20;
        n -= 3;
    } while (n > 0);
}

void ray_hit_list(u32 list, u32 stride, RayState* st)
{
    const s32 count = mem_r32s(list);
    u32 e = list + 4;
    u32 vtx(u32 i) { return (*st).verts + 8 * i; }
    u32 normal(u32 ref) { return (*st).normals + (ref << (*st).step); }
    V3 turned_normal(u32 normal) { return v3_short(in_view(v3_at(normal))); }
    /* where the ray meets the plane through v, along itself */
    s32 meets(V3 n, u32 v) {
        const s16 back[3] = { (s16)-mem_r16s(v), (s16)-mem_r16s(v + 2), (s16)-mem_r16s(v + 4) };
        return (s32)wrap_div((s32)(0u - ((u32)(s32)(dot3(back, n) >> 12) << 12)), n.z).lo;
    }
    /* which side of the edge from a to b the ray passes */
    s32 beside(u32 a, u32 b) { return screen_area(mem_r32(a), mem_r32(b), 0); }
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
            const u32 n0 = normal(mem_r16(e + 4));
            const V3 v0 = turned_normal(n0);
            const u32 a3 = vtx(idx & 0xFF);
            if (v0.z < 0) {
                (*st).s1 = vtx((idx >> 8) & 0xFF);
                const u32 a0 = vtx((idx >> 16) & 0xFF);
                if (beside(a3, (*st).s1) >= 0 && beside(a0, (*st).s1) <= 0 && beside(a0, a3) >= 0) consider(meets(v0, a3), n0, flags);
            }
            const u32 n1 = normal(mem_r16(e + 6));
            const V3 v1 = turned_normal(n1);
            if (v1.z >= 0) continue;
            const s32 q = meets(v1, (*st).s1);
            u32 bits = idx >> 8;
            (*st).s1 = vtx(bits & 0xFF);
            bits >>= 8;
            const u32 a0 = vtx(bits & 0xFF);
            const u32 a1 = vtx(bits >> 8);
            if (beside((*st).s1, a0) > 0 || beside(a1, a0) < 0 || beside(a1, (*st).s1) > 0) continue;
            consider(q, n1, mem_r32(e));
            continue;
        }
        const u32 n0 = normal(mem_r16(e + 4));
        const V3 v0 = turned_normal(n0);
        const u32 a3 = vtx(idx & 0xFF);
        if (v0.z >= 0) continue;
        (*st).s1 = vtx((idx >> 8) & 0xFF);
        const u32 a0 = vtx((idx >> 16) & 0xFF);
        const u32 a1 = vtx(idx >> 24);
        if (beside(a3, (*st).s1) < 0) continue;
        if (flags & 0x100u) {
            if (beside(a0, (*st).s1) > 0 || beside(a0, a3) < 0) continue;
        } else if (beside(a1, (*st).s1) > 0 || beside(a1, a0) < 0 || beside(a3, a0) > 0) continue;
        consider(meets(v0, a3), n0, mem_r32(e));
    }
}

/* the ray's direction and length, and the view down it (the game multiplied
 * by the identity here) */
s32 ray_frame(u32 delta, u32 dir, u32 mat)
{
    mem_w16(dir, mem_r16(delta));
    mem_w16(dir + 2, mem_r16(delta + 4));
    mem_w16(dir + 4, mem_r16(delta + 8));
    const s32 len = isqrt(vector_normal_ss(dir, dir));
    ray_matrix(mat, dir);
    geom_rot_at(mat);
    geom_move(0, 0, 0);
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
    const s32 len = ray_frame(delta, dir, FRAME_AT(f, 0x18));

    RayState st;
    st.verts = verts;
    st.max = len;
    st.best = 0x7FFFFFFF;
    st.s1 = stale;
    for (u32 cell = list; !(mem_r32(cell + 8) & 0x200000u); cell += 12) {
        const u32 tile = mem_r32(table + 4 * (mem_r32(cell + 8) & g_tile_mask));
        mem_w32(FRAME_AT(f, 0x58), tile);
        tile_transform(mem_r32(tile + 4), cell, verts);
        st.normals = g_map.on ? map_normals() : mem_r32(mem_r32(G_WORLD) + 0x25C);
        st.step = g_map.on ? 3 : 0;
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
    const u32 tile = mem_r16(grid + 2u * ((u32)(cx)) + 512u * ((u32)(cz))) & g_tile_mask;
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
    s32 n = mem_r32s(from);
    mem_w32(out, ((u32)(n)));
    u32 a = from + 4, b = to + 4, o = out + 4;
    void lerp(u32 at, u32 zat) {
        const V3 v = v3_short(v3_between(v3(mem_r16s(a + at), mem_r16s(a + at + 2), mem_r16s(a + zat)), v3(mem_r16s(b + at), mem_r16s(b + at + 2), mem_r16s(b + zat)), (s16)t));
        mem_w16(o + at, (u32)v.x);
        mem_w16(o + at + 2, (u32)v.y);
        mem_w16(o + zat, (u32)v.z);
    }
    do {
        lerp(0, 12);
        lerp(4, 14);
        lerp(8, 16);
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
    const s32 len = ray_frame(delta, dir, FRAME_AT(f, 0x18));
    tile_transform(verts, offset, work);
    RayState st;
    st.verts = work;
    st.normals = mem_r32(mem_r32(G_WORLD) + 0x25C);
    st.step = 0;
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
