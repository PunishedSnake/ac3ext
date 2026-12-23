/*
 * logic/geom.h - the game's geometry: 4.12 matrices, vectors, the view and
 * its projection, colours fading into the haze.
 *
 * What a function needs comes in and what it finds goes out; only the view
 * itself is kept (`geom`), since the game sets it up in one place and draws
 * through it in many. Fixed point as the game's data are: a matrix element
 * is s16, 4096 to the unit. The results are the PS1's to the bit
 * (tools/tests/geom.c holds them against its coprocessor), the corners'
 * places below the whole pixel come on top.
 */
#ifndef AC3_LOGIC_GEOM_H
#define AC3_LOGIC_GEOM_H

#include "ac3/types.h"
#include "ac3/bit_scan.h"
#include "core/mem.h"

typedef struct { s32 x, y, z; } V3;

typedef struct {
    s16 rot[9], pad0;           /* model or world to view, by rows */
    s32 move[3];
    s16 light[9], pad1;         /* the lights' directions, by rows */
    s32 back[3];                /* the light that is everywhere, 16 to a colour step */
    s16 tint[9], pad2;          /* the lights' colours: a row each of red, green, blue */
    s32 far[3];                 /* what the haze fades to, 16 to a colour step */
    s32 cx, cy;                 /* the screen's centre, 16.16 pixels */
    s32 h;                      /* the projection plane's distance, pixels */
    s32 dqa, dqb;               /* the haze: (dqa h / z + dqb) / 4096, 0 to 4096 */
    s32 zsf3, zsf4, pad3;       /* a third and a quarter of an order step */
} Geom;
extern Geom geom;

extern s32 g_view_squeeze;      /* the world's X about the centre, 16.16 (widescreen: logic/ports/exe_a/frame_draw.c) */
extern s32 g_haze_shift;        /* the haze as if everything were 2^this nearer (VIEW DISTANCE) */

/* ---- the view ---- */
/* a matrix as the game keeps it: nine halfwords, two bytes, then (at 20) where it moves to */
AC3_INLINE void matrix_at(s16 m[9], u32 at) { for (u32 k = 0; k < 9; ++k) m[k] = mem_r16s(at + 2 * k); }
AC3_INLINE void matrix_put(u32 at, const s16 m[9])
{
    for (u32 k = 0; k < 4; ++k) mem_w32(at + 4 * k, (u32)(u16)m[2 * k] | (u32)(u16)m[2 * k + 1] << 16);
    mem_w32(at + 16, (u32)(s32)m[8]);
}
AC3_INLINE void geom_rot_at(u32 at) { matrix_at(geom.rot, at); }
AC3_INLINE void geom_move(s32 x, s32 y, s32 z) { geom.move[0] = x; geom.move[1] = y; geom.move[2] = z; }
AC3_INLINE void geom_move_at(u32 at) { geom_move(mem_r32s(at), mem_r32s(at + 4), mem_r32s(at + 8)); }
AC3_INLINE void geom_view_at(u32 at) { geom_rot_at(at); geom_move_at(at + 20); }
/* the view, kept at `at` as geom_view_at reads it */
AC3_INLINE void geom_view_put(u32 at)
{
    matrix_put(at, geom.rot);
    for (u32 k = 0; k < 3; ++k) mem_w32(at + 20 + 4 * k, (u32)geom.move[k]);
}
AC3_INLINE void geom_back(s32 r, s32 g, s32 b) { geom.back[0] = r; geom.back[1] = g; geom.back[2] = b; }
/* one light alone, white, k / 4096 of it */
AC3_INLINE void geom_one_light(s32 k) { for (u32 i = 0; i < 9; ++i) geom.tint[i] = (s16)(i % 3 ? 0 : k); }
AC3_INLINE void geom_far(s32 r, s32 g, s32 b) { geom.far[0] = r; geom.far[1] = g; geom.far[2] = b; }

/* a turn about the view's axis, by the sine and cosine */
AC3_INLINE void geom_turn(s32 sine, s32 cosine)
{
    geom.rot[0] = geom.rot[4] = (s16)cosine; geom.rot[1] = (s16)-sine; geom.rot[3] = (s16)sine;
    geom.rot[2] = geom.rot[5] = geom.rot[6] = geom.rot[7] = 0; geom.rot[8] = 4096;
}

/* ---- vectors ---- */
AC3_INLINE V3 v3(s32 x, s32 y, s32 z) { return (V3){ x, y, z }; }
AC3_INLINE V3 v3_long(const s32 v[3]) { return (V3){ v[0], v[1], v[2] }; }
/* three halfwords; three words */
AC3_INLINE V3 v3_at(u32 at) { return (V3){ mem_r16s(at), mem_r16s(at + 2), mem_r16s(at + 4) }; }
AC3_INLINE V3 v3_long_at(u32 at) { return (V3){ mem_r32s(at), mem_r32s(at + 4), mem_r32s(at + 8) }; }
AC3_INLINE void v3_put(u32 at, V3 v) { mem_w16(at, (u32)v.x); mem_w16(at + 2, (u32)v.y); mem_w16(at + 4, (u32)v.z); }
AC3_INLINE void v3_long_put(u32 at, V3 v) { mem_w32(at, (u32)v.x); mem_w32(at + 4, (u32)v.y); mem_w32(at + 8, (u32)v.z); }
AC3_INLINE s32 short_of(s32 v) { return v < -0x8000 ? -0x8000 : v > 0x7FFF ? 0x7FFF : v; }
AC3_INLINE V3 v3_short(V3 v) { return (V3){ short_of(v.x), short_of(v.y), short_of(v.z) }; }
AC3_INLINE V3 v3_add(V3 a, V3 b) { return (V3){ (s32)((u32)a.x + (u32)b.x), (s32)((u32)a.y + (u32)b.y), (s32)((u32)a.z + (u32)b.z) }; }
/* k / 4096 of it; k (a halfword) times it, in whole */
AC3_INLINE V3 v3_scale(V3 v, s32 k) { return (V3){ v.x * k >> 12, v.y * k >> 12, v.z * k >> 12 }; }
AC3_INLINE V3 v3_times(V3 v, s32 k) { return (V3){ v.x * k, v.y * k, v.z * k }; }

/* ---- matrices (vectors of halfwords; three products can pass 31 bits) ---- */
AC3_INLINE s64 dot3(const s16 *m, V3 v) { return (s64)(m[0] * v.x) + m[1] * v.y + m[2] * v.z; }
AC3_INLINE V3 turned(const s16 m[9], V3 v) { return (V3){ (s32)(dot3(m, v) >> 12), (s32)(dot3(m + 3, v) >> 12), (s32)(dot3(m + 6, v) >> 12) }; }
/* the vector at v (halfwords), by the matrix at mat */
AC3_INLINE V3 turned_at(u32 mat, u32 v) { s16 m[9]; matrix_at(m, mat); return turned(m, v3_at(v)); }
/* the same, not divided by 4096: the low 32 bits */
AC3_INLINE V3 turned_whole(const s16 m[9], V3 v) { return (V3){ (s32)dot3(m, v), (s32)dot3(m + 3, v), (s32)dot3(m + 6, v) }; }
/* through the view: turned; turned and moved */
AC3_INLINE V3 in_view(V3 v) { return turned(geom.rot, v); }
AC3_INLINE V3 seen_at(V3 v)
{
    const V3 t = turned(geom.rot, v);
    return (V3){ (s32)((u32)t.x + (u32)geom.move[0]), (s32)((u32)t.y + (u32)geom.move[1]), (s32)((u32)t.z + (u32)geom.move[2]) };
}
/* out = a b, columns clamped to halfwords (out may be a or b) */
void matrix_mul(s16 out[9], const s16 a[9], const s16 b[9]);

/* ---- the projection ---- */
/* what went past its range on the way */
enum {
    PAST_FOG = 1u << 12, PAST_SCREEN_Y = 1u << 13, PAST_SCREEN_X = 1u << 14, PAST_LOW = 1u << 15, PAST_HIGH = 1u << 16,
    PAST_NEAR = 1u << 17,       /* nearer than half the plane's distance: the divide's end */
    PAST_DEPTH = 1u << 18,      /* behind the eye, or 65536 and farther */
    PAST_VIEW_Z = 1u << 22, PAST_VIEW_Y = 1u << 23, PAST_VIEW_X = 1u << 24,     /* 32768 and more from the axis */
    PAST_SUMS = 0x7E000000u,
    PAST_COUNTS = 0x7F87E000u,  /* those that set: */
    PAST_BAD = 1u << 31
};
typedef struct {
    u32 xy;                     /* on the screen, whole pixels from its corner: x | y << 16, -1024 to 1023 */
    s32 z;                      /* depth, 0 to 65535 */
    s32 fog;                    /* 0 to 4096: how far into the haze */
    u32 past;                   /* PAST_...; of three, the last has them all */
    s32 ex, ey;                 /* on the screen, 4096 to the pixel */
    V3 view;                    /* in the view */
} Spot;
void geom_project(Spot *out, V3 v);
void geom_project3(Spot out[3], const V3 v[3]);     /* (fog: the last's alone) */
/* a stream of vertices, in threes of five words (platform/points.c) */
void points_project(const u32 *src, u32 count, u32 *xy, u16 *z, u16 *frac);
void points_project_hazed(const u32 *src, u32 count, u32 (*out)[4], u16 *frac);
AC3_INLINE bool spot_ok(const Spot *p) { return !(p->past & PAST_BAD); }
/* where in its pixel: 0x100 | sixteenths of x | of y << 4 (0: not known) */
AC3_INLINE u16 spot_frac(const Spot *p) { return (u16)(0x100 | (p->ex >> 8 & 15) | (p->ey >> 8 & 15) << 4); }

/* twice the area of a, b, c, packed screen points: > 0 clockwise */
AC3_INLINE s32 screen_area(u32 a, u32 b, u32 c)
{
    const s32 ax = (s16)a, ay = (s32)a >> 16, bx = (s16)b - ax, by = ((s32)b >> 16) - ay, cx = (s16)c - ax, cy = ((s32)c >> 16) - ay;
    return (s32)((u32)bx * (u32)cy - (u32)cx * (u32)by);
}

/* ---- colours ---- */
AC3_INLINE u32 byte_of(s32 v) { return (u32)(v < 0 ? 0 : v > 255 ? 255 : v); }
/* 16 to a step to bytes, under a top byte */
AC3_INLINE u32 rgb_of(V3 c16, u32 code) { return (code & 0xFF000000u) | byte_of(c16.x >> 4) | byte_of(c16.y >> 4) << 8 | byte_of(c16.z >> 4) << 16; }
/* one channel, 16 to a step, k / 4096 of the way to `far` */
AC3_INLINE s32 faded(s32 v16, s32 far, s32 k) { return (short_of((s32)((u32)far - (u32)v16)) * k + v16 * 4096) >> 12; }
/* r | g << 8 | b << 16, k / 4096 of the way into the haze; the top byte stays */
AC3_INLINE u32 hazed(u32 rgb, s32 k)
{
    u32 out = rgb & 0xFF000000u;
    for (u32 c = 0; c < 3; ++c) out |= byte_of(faded((s32)(rgb >> 8 * c & 255u) * 16, geom.far[c], k) >> 4) << 8 * c;
    return out;
}
/* the same for a pixel of five bits a channel */
AC3_INLINE u32 hazed15(u32 c, s32 k)
{
    u32 out = 0;
    for (u32 i = 0; i < 3; ++i) {
        const s32 v = faded((s32)(c >> 5 * i & 31u) << 7, geom.far[i], k) >> 7;
        out |= (u32)(v < 0 ? 0 : v > 31 ? 31 : v) << 5 * i;
    }
    return out;
}
/* what a surface facing n shows of the lights, 16 to a step; and a colour in that light */
V3 light_on(V3 n);
AC3_INLINE u32 lit(u32 rgb, V3 n)
{
    const V3 l = light_on(n);
    return rgb_of(v3(l.x * (s32)(rgb & 255u) >> 8, l.y * (s32)(rgb >> 8 & 255u) >> 8, l.z * (s32)(rgb >> 16 & 255u) >> 8), rgb);
}
/* a point k / 4096 of the way from a to b */
AC3_INLINE V3 v3_between(V3 a, V3 b, s32 k) { return v3(faded(a.x, b.x, k), faded(a.y, b.y, k), faded(a.z, b.z, k)); }
/* a vector k / 4096 of the way to geom.far */
AC3_INLINE V3 v3_faded(V3 v, s32 k) { return v3_short(v3_between(v, v3_long(geom.far), k)); }

/* ---- numbers ---- */
/* the order step of three or four depths */
AC3_INLINE s32 order_of(s32 zsf, s32 sum) { const s64 z = (s64)zsf * sum >> 12; return z < 0 ? 0 : z > 65535 ? 65535 : (s32)z; }
/* leading bits equal to the sign's, the sign with them: 1 to 32 */
AC3_INLINE s32 sign_bits(u32 v) { v ^= (u32)((s32)v >> 31); return v ? ac3_clz_nonzero(v) : 32; }

#endif
