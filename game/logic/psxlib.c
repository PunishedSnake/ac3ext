/*
 * psxlib.c - translated from upstream AC3-decomp engine/sim/game/psxlib.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_SIN_TABLE (0x800B65C4u)

#define K_SQRT_TABLE (0x800B6DD4u)

#define K_RSQRT_TABLE (0x800B6F78u)

#define K_RAND_SEED (0x800CBF58u)

/* 800A6134 */
s32 sin_1(s32 a)
{
    s32 t(s32 i) { return ((s32)(mem_r16s(K_SIN_TABLE + 2u * ((u32)(i))))); }
    if (a < 0x801) return a < 0x401 ? t(a) : t(0x800 - a);
    return a < 0xC01 ? -t(a - 0x800) : -t(0x1000 - a);
}

/* 800A60F8 */
s32 rsin(s32 a)
{
    
    GUEST_FRAME(f, 0x18);
    if (a >= 0) return sin_1(a & 0xFFF);
    return wrap_neg(sin_1(wrap_neg(a) & 0xFFF));
}

/* 800A61C8 */
s32 rcos(s32 a)
{
    s32 t(s32 i) { return ((s32)(mem_r16s(K_SIN_TABLE + 2u * ((u32)(i))))); }
    if (a < 0) a = wrap_neg(a);
    a &= 0xFFF;
    if (a < 0x801) return a < 0x401 ? t(0x400 - a) : -t(a - 0x400);
    return a < 0xC01 ? -t(0xC00 - a) : t(a - 0xC00);
}

/* 800A62F8 */
s32 square_root0(s32 a)
{
    
    const s32 lz = sign_bits((u32)a);
    if (lz == 32) return 0;
    const s32 even = lz & ~1;
    const s32 up = (31 - even) >> 1;
    const s32 k = even - 24;
    const s32 top = k >= 0 ? ((s32)(wrap_shl(((u32)(a)), ((u32)(k)))))
                           : wrap_sar(a, ((u32)(24 - even)));
    const s32 i = wrap_shl(((u32)(top - 0x40)), 1);
    const s32 t = mem_r16s(K_SQRT_TABLE + ((u32)(i)));
    return ((s32)(wrap_shl(((u32)(t)), ((u32)(up))) >> 12));
}

/* 800A6488 */
s32 normalize_ss(s32* x, s32* y, s32* z)
{
    const V3 v = v3((s16)*x, (s16)*y, (s16)*z);
    const s32 sum = wrap_add(wrap_add(v.x * v.x, v.y * v.y), v.z * v.z);
    const s32 even = sign_bits((u32)sum) & ~1;
    const s32 down = (31 - even) >> 1;
    const s32 k = even - 24;
    const s32 top = k >= 0 ? ((s32)(wrap_shl(((u32)(sum)), ((u32)(k)))))
                           : wrap_sar(sum, ((u32)(24 - even)));
    const s32 i = wrap_shl(((u32)(top - 0x40)), 1);
    const V3 whole = v3_times(v, mem_r16s(K_RSQRT_TABLE + ((u32)(i))));
    (*x) = wrap_sar(whole.x, ((u32)(down)));
    (*y) = wrap_sar(whole.y, ((u32)(down)));
    (*z) = wrap_sar(whole.z, ((u32)(down)));
    return sum;
}

/* 800A6458 */
s32 vector_normal_ss(u32 v, u32 out)
{
    
    return normal_to_short(mem_r16s(v), mem_r16s(v + 2), mem_r16s(v + 4), out);
}

/* a vector of words turned by the view: its high bits and its low fifteen apart */
void split_apply(s32 x, s32 y, s32 z, u32 out)
{
    s32 hi[3], lo[3];
    const s32 in[3] = {x, y, z};
    for (int i = 0; i < 3; ++i) {
        if (in[i] >= 0) {
            hi[i] = wrap_sar(in[i], 15);
            lo[i] = in[i] & 0x7FFF;
        } else {
            const s32 n = wrap_neg(in[i]);
            hi[i] = wrap_neg(wrap_sar(n, 15));
            lo[i] = wrap_neg(n & 0x7FFF);
        }
    }
    const V3 high = turned_whole(geom.rot, v3((s16)hi[0], (s16)hi[1], (s16)hi[2])), low = in_view(v3_long(lo));
    mem_w32(out, (u32)low.x + ((u32)high.x << 3));
    mem_w32(out + 4, (u32)low.y + ((u32)high.y << 3));
    mem_w32(out + 8, (u32)low.z + ((u32)high.z << 3));
}

/* 800A68A8 */
u32 apply_matrix_lv(u32 mat, u32 v, u32 out)
{
    geom_rot_at(mat);
    split_apply(mem_r32s(v), mem_r32s(v + 4), mem_r32s(v + 8), out);
    return out;
}

/* 800A6B18 */
u32 apply_rot_matrix_lv(u32 v, u32 out)
{
    
    split_apply(mem_r32s(v), mem_r32s(v + 4), mem_r32s(v + 8), out);
    return out;
}

/* 800A6C58 */
u32 mul_matrix(u32 m0, u32 m1)
{
    
    return mul_matrix_into(m0, m1, m0);
}

/* 800A6A08 */
void set_mul_matrix(u32 m0, u32 m1)
{
    s16 a[9], b[9];
    matrix_at(a, m0);
    matrix_at(b, m1);
    matrix_mul(geom.rot, a, b);
}

/* 800A7048 */
void set_rot_matrix(u32 mat)
{
    geom_rot_at(mat);
}

/* 800A70A8 */
void set_trans_matrix(u32 mat)
{
    geom_move_at(mat + 0x14);
}

/* 800A7118 */
void set_geom_offset(s32 x, s32 y)
{
    geom.cx = (s32)((u32)x << 16);
    geom.cy = (s32)((u32)y << 16);
}

/* 800A7358 */
s32 rot_trans_pers(u32 v, u32 sxy, u32 p, u32 flag)
{
    Spot at;
    geom_project(&at, v3_at(v));
    mem_w32(sxy, at.xy);
    mem_w32(p, (u32)at.fog);
    mem_w32(flag, at.past);
    return at.z >> 2;
}

u32 lib_memset(u32 dst, s32 c, s32 n)
{
    if (dst == 0 || n <= 0) return 0;
    for (u32 p = dst; n > 0; --n) mem_w8(p++, ((u32)(c)));
    return dst;
}

u32 libc_strlen(u32 s)
{
    u32 n = 0;
    while (mem_r8(s + n)) ++n;
    return n;
}

u32 libc_strcpy(u32 d, u32 s)
{
    u32 i = 0;
    for (;; ++i) {
        const u32 c = mem_r8(s + i);
        mem_w8(d + i, c);
        if (!c) break;
    }
    return d;
}

/* libc_sprintf(..., initializer_list): C callers pass an array (libc_sprintf) */

u32 libc_sprintf(u32 buf, u32 fmt, const u32* av, size_t an)
{
    size_t argn = 0;
    u32 arg(void) { return argn < an ? av[argn++] : (++argn, 0u); }
    u32 n = 0;
    void emit(char c) { mem_w8(buf + n++, ((u8)(c))); }
    u32 p = fmt;
    for (;;) {
        const u32 c = mem_r8(p++);
        if (!c) break;
        if (c != '%') {
            emit(((char)(c)));
            continue;
        }
        char spec[32];
        int si = 0;
        spec[si++] = '%';
        char conv = 0;
        while (si < 31) {
            const u32 d = mem_r8(p++);
            if (!d) break;
            spec[si++] = ((char)(d));
            if (strchr("diouxXcspfgeEG%", ((s32)(d)))) {
                conv = ((char)(d));
                break;
            }
        }
        spec[si] = 0;
        if (!conv) break;
        char tmp[128];
        switch (conv) {
        case '%': emit('%'); break;
        case 'd': case 'i': case 'o': case 'u': case 'x': case 'X': {
            const u32 v = arg();
            char host[34];
            int k2 = 0;
            for (int k = 0; k < si; ++k) {
                if (spec[k] == 'l') continue;
                if (k == si - 1) host[k2++] = 'l';
                host[k2++] = spec[k];
            }
            host[k2] = 0;
            if (conv == 'd' || conv == 'i') snprintf(tmp, sizeof tmp, host, ((long)(((s32)(v)))));
            else snprintf(tmp, sizeof tmp, host, ((unsigned long)(v)));
            for (const char* q = tmp; *q; ++q) emit(*q);
            break;
        }
        case 'c': emit(((char)(arg()))); break;
        case 's': {
            const u32 sa = arg();
            char sbuf[512];
            u32 i = 0;
            for (; i < sizeof sbuf - 1; ++i) {
                const u32 ch = mem_r8(sa + i);
                if (!ch) break;
                sbuf[i] = ((char)(ch));
            }
            sbuf[i] = 0;
            snprintf(tmp, sizeof tmp, spec, sbuf);
            for (const char* q = tmp; *q; ++q) emit(*q);
            break;
        }
        case 'p': {
            snprintf(tmp, sizeof tmp, "%08lx", ((unsigned long)(arg())));
            for (const char* q = tmp; *q; ++q) emit(*q);
            break;
        }
        default: arg(); break;
        }
    }
    mem_w8(buf + n, 0);
    return n;
}

/* 800A7488 */
u32 rot_matrix(u32 ang, u32 out)
{
    
    const u32 kTable = 0x800B7104u;
    void sc(s32 a, s32* s, s32* c) {
        const u32 e = mem_r32(kTable + 4 * (((u32)(a < 0 ? -a : a)) & 0xFFFu));
        const s32 v = ((s16)(e));
        *s = a < 0 ? -v : v;
        *c = ((s32)(e)) >> 16;
    }
    s32 mul(s32 a, s32 b) { return ((s32)(((u32)(a)) * ((u32)(b)))); }
    s32 sx, cx, sy, cy, sz, cz;
    sc(mem_r16s(ang), &sx, &cx);
    sc(mem_r16s(ang + 2), &sy, &cy);
    const s32 az = mem_r16s(ang + 4);
    const s32 nsy = -sy;
    mem_w16(out + 4, ((u32)(sy)));
    mem_w16(out + 0xA, ((u32)(-mul(cy, sx) >> 12)));
    mem_w16(out + 0x10, ((u32)(mul(cy, cx) >> 12)));
    sc(az, &sz, &cz);
    mem_w16(out + 0, ((u32)(mul(cz, cy) >> 12)));
    mem_w16(out + 2, ((u32)(-mul(sz, cy) >> 12)));
    s32 t8 = mul(cz, nsy) >> 12;
    mem_w16(out + 6, ((u32)((mul(sz, cx) >> 12) - (mul(t8, sx) >> 12))));
    mem_w16(out + 0xC, ((u32)((mul(sz, sx) >> 12) + (mul(t8, cx) >> 12))));
    t8 = mul(sz, nsy) >> 12;
    mem_w16(out + 8, ((u32)((mul(cz, cx) >> 12) + (mul(t8, sx) >> 12))));
    mem_w16(out + 0xE, ((u32)((mul(cz, sx) >> 12) - (mul(t8, cx) >> 12))));
    return out;
}

/* 800A79A8 */
u32 rot_matrix_fast(u32 ang, u32 out)
{
    
    const u32 kTable = 0x800B7104u;
    u32 entry(s32 a) {
        const s32 s = a >> 31;
        const u32 e = mem_r32(kTable + (((((u32)((a + s) ^ s))) << 2) & 0x3FFCu));
        const u32 lo = ((u32)((((s32)(e << 16)) + s) ^ s)) >> 16;
        return ((((u32)(((s32)(e)) >> 16))) << 16) | lo;
    }
    const u32 w0 = mem_r32(ang);
    const u32 z = entry(mem_r16s(ang + 4));
    const u32 y = entry(((s32)(w0)) >> 16);
    const u32 x = entry(((s16)(w0)));
    const s32 cx = ((s32)(x)) >> 16, sx = ((s16)(x));
    const s32 cy = ((s32)(y)) >> 16, sy = ((s16)(y));
    const s32 cz = ((s32)(z)) >> 16, sz = ((s16)(z));
    void gpf(s32 k, s32 a, s32 b, s32 c, s32* r1, s32* r2, s32* r3) {
        const V3 v = v3_short(v3_scale(v3((s16)a, (s16)b, (s16)c), (s16)k));
        *r1 = v.x; *r2 = v.y; *r3 = v.z;
    }
    s32 cxsy, cxsz, cxcz, sxsy, sxsz, sxcz, a0, a1, a2, szcy, szsxsy, szcxsy;
    gpf(cx, sy, sz, cz, &cxsy, &cxsz, &cxcz);
    const s32 cycx = ((s32)(((u32)(cy)) * ((u32)(cx))));
    gpf(sx, sy, sz, cz, &sxsy, &sxsz, &sxcz);
    mem_w16(out + 16, ((u32)(cycx >> 12)));
    const s32 cysx = ((s32)(((u32)(cy)) * ((u32)(sx))));
    gpf(cz, cy, sxsy, cxsy, &a0, &a1, &a2);
    gpf(sz, cy, sxsy, cxsy, &szcy, &szsxsy, &szcxsy);
    mem_w32(out + 4, (((u32)(a1 + cxsz)) << 16) | (((u32)(sy)) & 0xFFFFu));
    mem_w32(out + 0, (((u32)(-szcy)) << 16) | (((u32)(a0)) & 0xFFFFu));
    mem_w32(out + 8, (((u32)(-(cysx >> 12))) << 16) | (((u32)(cxcz - szsxsy)) & 0xFFFFu));
    mem_w32(out + 0xC, (((u32)(sxcz + szcxsy)) << 16) | (((u32)(sxsz - a2)) & 0xFFFFu));
    return out;
}

/* 800A6748 */
u32 comp_matrix(u32 m0, u32 m1, u32 out)
{
    s16 b[9];
    geom_rot_at(m0);
    matrix_at(b, m1);
    const V3 moved = in_view(v3(mem_r16s(m1 + 20), mem_r16s(m1 + 24), mem_r16s(m1 + 28)));
    matrix_mul(b, geom.rot, b);
    v3_long_put(out + 20, v3_add(moved, v3_long_at(m0 + 20)));
    matrix_put(out, b);
    return out;
}

/* 800A6ED8 */
u32 trans_matrix(u32 mat, u32 v)
{
    
    const u32 x = mem_r32(v), y = mem_r32(v + 4), z = mem_r32(v + 8);
    mem_w32(mat + 20, x);
    mem_w32(mat + 24, y);
    mem_w32(mat + 28, z);
    return mat;
}

void set_def_disp_env(u32 env, s32 x, s32 y, s32 w, s32 h)
{
    for (u32 i = 0; i < 20; ++i) mem_w8(env + i, 0);
    mem_w16(env, ((u32)(x)));
    mem_w16(env + 2, ((u32)(y)));
    mem_w16(env + 4, ((u32)(w)));
    mem_w16(env + 6, ((u32)(h)));
}

void set_def_draw_env(u32 env, s32 x, s32 y, s32 w, s32 h)
{
    for (u32 i = 0; i < 28; ++i) mem_w8(env + i, 0);
    mem_w16(env, ((u32)(x)));
    mem_w16(env + 2, ((u32)(y)));
    mem_w16(env + 4, ((u32)(w)));
    mem_w16(env + 6, ((u32)(h)));
    mem_w16(env + 8, ((u32)(x)));
    mem_w16(env + 0xA, ((u32)(y)));
    mem_w8(env + 0x16, 1);
    mem_w8(env + 0x17, ((s16)(h)) < 257 ? 1u : 0u);
    mem_w16(env + 0x14, 10);
}

s32 lib_rand(void)
{
    const u32 s = mem_r32(K_RAND_SEED) * 0x41C64E6Du + 0x3039u;
    mem_w32(K_RAND_SEED, s);
    return ((s32)((s >> 16) & 0x7FFFu));
}

void spu_set_key(s32 on, u32 voices)
{
    if (PSX_HW_PRESENT) psx_spu_set_key(on, voices);
}

void unported(u32 addr, const char* what)
{
    if (g_unported_hits++ < 16) AC3_LOG_WARN("sim: {:08X} ({}) is not reimplemented yet", addr, what);
}
