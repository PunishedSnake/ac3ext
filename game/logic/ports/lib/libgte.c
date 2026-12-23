/*
 * ports/lib/libgte.c - translated from upstream AC3-decomp engine/sim/game/ports/lib/libgte.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_RSQRT_TABLE (0x800B6F78u)

#define K_INIT_GEOM_RA (0x800B6F54u)

#define K_SR_CU2 (0x40000000u)

#define K_RTPT (0x280030u)

#define K_RT_NO_PERS (0x480012u)

#define K_RT_COLUMN (0x486012u)

#define K_NCLIP (0x1400006u)

#define K_OUTER_PRODUCT12 (0x178000Cu)

#define K_OUTER_PRODUCT0 (0x170000Cu)

#define K_SQUARE12 (0xA80428u)

#define K_SQUARE0 (0xA00428u)

#define K_AVERAGE_Z3 (0x158002Du)

#define K_AVERAGE_Z4 (0x168002Eu)

#define K_LIGHT_COLOR (0x4DA412u)

#define K_DPCL (0x680029u)

#define K_DPCT (0xF8002Au)

#define K_INTPL (0x980011u)

#define K_VXY0 (0)
#define K_VZ0 (1)
#define K_VXY1 (2)
#define K_VZ1 (3)
#define K_VXY2 (4)
#define K_VZ2 (5)
#define K_RGBC (6)
#define K_OTZ (7)

#define K_IR0 (8)
#define K_IR1 (9)
#define K_IR2 (10)
#define K_IR3 (11)
#define K_SXY0 (12)
#define K_SXY1 (13)
#define K_SXY2 (14)

#define K_SZ0 (16)
#define K_SZ1 (17)
#define K_SZ2 (18)
#define K_SZ3 (19)
#define K_RGB0 (20)
#define K_RGB1 (21)
#define K_RGB2 (22)

#define K_MAC0 (24)
#define K_MAC1 (25)
#define K_MAC2 (26)
#define K_MAC3 (27)
#define K_LZCS (30)
#define K_LZCR (31)

#define K_R11_R12 (0)
#define K_R22_R23 (2)
#define K_R33 (4)
#define K_RBK (13)
#define K_OFX (24)
#define K_OFY (25)
#define K_H (26)

#define K_DQA (27)
#define K_DQB (28)
#define K_ZSF3 (29)
#define K_ZSF4 (30)
#define K_FLAG (31)
#define K_LR1_LR2 (16)

/* 800A6270 */
u32 init_geom(u32 ra)
{
    
    mem_w32(K_INIT_GEOM_RA, ra);
    g_ac3.cop0[12] |= K_SR_CU2;
    gte_ctc2(K_ZSF3, 0x155u);
    gte_ctc2(K_ZSF4, 0x100u);
    gte_ctc2(K_H, 0x3E8u);
    gte_ctc2(K_DQA, 0xFFFFEF9Eu);
    gte_ctc2(K_DQB, 0x1400000u);
    gte_ctc2(K_OFX, 0);
    gte_ctc2(K_OFY, 0);
    return g_ac3.cop0[12];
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
    for (u32 k = 0; k < 5; ++k) gte_ctc2(k, mem_r32(m0 + 4 * k));
    void column(u32 xy, u32 z) {
        gte_mtc2(K_VXY0, xy);
        gte_mtc2(K_VZ0, z);
        gte_op(K_RT_COLUMN);
    }
    column(mem_r16(m1) | (mem_r32(m1 + 4) & 0xFFFF0000u), mem_r32(m1 + 12));
    const u32 c0x = gte_mfc2(K_IR1), c0y = gte_mfc2(K_IR2), c0z = gte_mfc2(K_IR3);
    column(mem_r16(m1 + 2) | (mem_r32(m1 + 8) << 16), ((u32)(((s32)(mem_r16s(m1 + 14))))));
    const u32 c1x = gte_mfc2(K_IR1), c1y = gte_mfc2(K_IR2), c1z = gte_mfc2(K_IR3);
    column(mem_r16(m1 + 4) | (mem_r32(m1 + 8) & 0xFFFF0000u), mem_r32(m1 + 16));
    mem_w32(out, (c1x << 16) | (c0x & 0xFFFFu));
    mem_w32(out + 12, (c1z << 16) | (c0z & 0xFFFFu));
    mem_w32(out + 4, (c0y << 16) | (gte_mfc2(K_IR1) & 0xFFFFu));
    mem_w32(out + 8, (gte_mfc2(K_IR2) << 16) | (c1y & 0xFFFFu));
    mem_w32(out + 16, gte_mfc2(K_IR3));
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
    
    for (u32 k = 0; k < 5; ++k) gte_ctc2(K_LR1_LR2 + k, mem_r32(mat + 4 * k));
}

/* 800A70E8 */
u32 read_geom_screen(void)
{
    
    return gte_cfc2(K_H);
}

/* 800A70F8 */
void set_back_color(u32 r, u32 g, u32 b)
{
    
    gte_ctc2(K_RBK, r << 4);
    gte_ctc2(K_RBK + 1, g << 4);
    gte_ctc2(K_RBK + 2, b << 4);
}

void outer_product(u32 a, u32 b, u32 out, u32 command)
{
    const u32 r11r12 = gte_cfc2(K_R11_R12), r22r23 = gte_cfc2(K_R22_R23), r33 = gte_cfc2(K_R33);
    gte_ctc2(K_R11_R12, mem_r32(a));
    gte_ctc2(K_R22_R23, mem_r32(a + 4));
    gte_ctc2(K_R33, mem_r32(a + 8));
    gte_mtc2(K_IR3, mem_r32(b + 8));
    gte_mtc2(K_IR1, mem_r32(b));
    gte_mtc2(K_IR2, mem_r32(b + 4));
    gte_op(command);
    for (u32 k = 0; k < 3; ++k) mem_w32(out + 4 * k, gte_mfc2(K_MAC1 + k));
    gte_ctc2(K_R11_R12, r11r12);
    gte_ctc2(K_R22_R23, r22r23);
    gte_ctc2(K_R33, r33);
}

/* 800A72E4 */
void outer_product0(u32 a, u32 b, u32 out)
{
    
    outer_product(a, b, out, K_OUTER_PRODUCT0);
}

/* 800A7388 */
s32 rot_trans_pers3(u32 v0, u32 v1, u32 v2, u32 sxy0, u32 sxy1, u32 sxy2, u32 p, u32 flag)
{
    
    gte_mtc2(K_VXY0, mem_r32(v0));
    gte_mtc2(K_VZ0, mem_r32(v0 + 4));
    gte_mtc2(K_VXY1, mem_r32(v1));
    gte_mtc2(K_VZ1, mem_r32(v1 + 4));
    gte_mtc2(K_VXY2, mem_r32(v2));
    gte_mtc2(K_VZ2, mem_r32(v2 + 4));
    gte_op(K_RTPT);
    mem_w32(sxy0, gte_mfc2(K_SXY0));
    mem_w32(sxy1, gte_mfc2(K_SXY1));
    mem_w32(sxy2, gte_mfc2(K_SXY2));
    mem_w32(p, gte_mfc2(K_IR0));
    const u32 f = gte_cfc2(K_FLAG);
    const s32 z = ((s32)(gte_mfc2(K_SZ3)));
    mem_w32(flag, f);
    return z >> 2;
}

/* 800A73E8 */
u32 rot_trans(u32 v, u32 out, u32 flag)
{
    
    gte_mtc2(K_VXY0, mem_r32(v));
    gte_mtc2(K_VZ0, mem_r32(v + 4));
    gte_op(K_RT_NO_PERS);
    for (u32 k = 0; k < 3; ++k) mem_w32(out + 4 * k, gte_mfc2(K_MAC1 + k));
    const u32 f = gte_cfc2(K_FLAG);
    mem_w32(flag, f);
    return f;
}

