/*
 * ports/lib/libgte.c - translated from upstream AC3-decomp engine/sim/game/ports/lib/libgte.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_INIT_GEOM_RA (0x800B6F54u)

/* 800A6270 */
u32 init_geom(u32 ra)
{
    
    mem_w32(K_INIT_GEOM_RA, ra);
    geom.zsf3 = 0x155;
    geom.zsf4 = 0x100;
    geom.h = 1000;
    geom.dqa = -4194;
    geom.dqb = 0x1400000;
    geom.cx = geom.cy = 0;
    return 0;
}

/* 800A6464 */
s32 normal_to_short(s32 x, s32 y, s32 z, u32 out)
{
    
    const s32 sq = normalize_ss(&(x), &(y), &(z));
    mem_w16(out, ((u32)(x)));
    mem_w16(out + 2, ((u32)(y)));
    mem_w16(out + 4, ((u32)(z)));
    return sq;
}

u32 mul_matrix_into(u32 m0, u32 m1, u32 out)
{
    s16 b[9];
    geom_rot_at(m0);
    matrix_at(b, m1);
    matrix_mul(b, geom.rot, b);
    matrix_put(out, b);
    return out;
}

/* 800A6638 */
u32 mul_matrix0(u32 m0, u32 m1, u32 out)
{
    
    return mul_matrix_into(m0, m1, out);
}

/* 800A6D68 */
u32 mul_matrix2(u32 m0, u32 m1)
{
    
    return mul_matrix_into(m0, m1, m1);
}

/* 800A6F08 */
u32 scale_matrix(u32 mat, u32 scale)
{
    
    const s32 s[3] = {mem_r32s(scale), mem_r32s(scale + 4), mem_r32s(scale + 8)};
    s32 scaled(s32 e, s32 k) { return wrap_mul(e, k) >> 12; }
    for (u32 w = 0; w < 4; ++w) {
        const u32 word = mem_r32(mat + 4 * w);
        const s32 lo = scaled(((s16)(word)), s[(2 * w) % 3]);
        const s32 hi = scaled(((s32)(word)) >> 16, s[(2 * w + 1) % 3]);
        mem_w32(mat + 4 * w, (((u32)(hi)) << 16) | (((u32)(lo)) & 0xFFFFu));
    }
    mem_w32(mat + 16, ((u32)(scaled(((s16)(mem_r32(mat + 16))), s[2]))));
    return mat;
}

/* 800A7078 */
void set_color_matrix(u32 mat)
{
    matrix_at(geom.tint, mat);
}

/* 800A70E8 */
u32 read_geom_screen(void)
{
    return (u32)(s16)geom.h;
}

/* 800A70F8 */
void set_back_color(u32 r, u32 g, u32 b)
{
    geom_back((s32)(r << 4), (s32)(g << 4), (s32)(b << 4));
}

/* 800A72E4 */
void outer_product0(u32 a, u32 b, u32 out)
{
    const V3 p = v3(mem_r16s(a), mem_r16s(a + 4), mem_r16s(a + 8)), q = v3(mem_r16s(b), mem_r16s(b + 4), mem_r16s(b + 8));
    v3_long_put(out, v3(p.y * q.z - p.z * q.y, p.z * q.x - p.x * q.z, p.x * q.y - p.y * q.x));
}

/* 800A7388 */
s32 rot_trans_pers3(u32 v0, u32 v1, u32 v2, u32 sxy0, u32 sxy1, u32 sxy2, u32 p, u32 flag)
{
    const V3 v[3] = { v3_at(v0), v3_at(v1), v3_at(v2) };
    Spot at[3];
    geom_project3(at, v);
    mem_w32(sxy0, at[0].xy);
    mem_w32(sxy1, at[1].xy);
    mem_w32(sxy2, at[2].xy);
    mem_w32(p, (u32)at[2].fog);
    mem_w32(flag, at[2].past);
    return at[2].z >> 2;
}

/* 800A73E8 (nobody reads whether it left its range) */
u32 rot_trans(u32 v, u32 out, u32 flag)
{
    v3_long_put(out, seen_at(v3_at(v)));
    mem_w32(flag, 0);
    return 0;
}
