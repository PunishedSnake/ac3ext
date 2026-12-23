/*
 * platform/points.c - whole streams of vertices through the view (logic/geom.h)
 * on VU0: the ground objects' and the aircraft's.
 *
 * A stream has its vertices in threes, five words each: x y, x y, x y, z z, z.
 * What comes out is what geom_project3 finds, to within a sixteenth or two of
 * a pixel (the divide has 24 bits, not 17); it is only ever drawn. On the
 * host the same arithmetic in C; with POINTS_EXACT, geom_project3 itself.
 */
#include "logic/geom.h"

enum { FROM = 2048 };           /* added on the way: a truncation then rounds down */

/* sixteenths of a pixel, FROM and all, to the packed place and the fraction */
static inline __attribute__((always_inline)) u32 place(s32 x16, s32 y16, u16 *frac)
{
    s32 x = (x16 >> 4) - FROM, y = (y16 >> 4) - FROM;
    x = x < -0x400 ? -0x400 : x > 0x3FF ? 0x3FF : x;
    y = y < -0x400 ? -0x400 : y > 0x3FF ? 0x3FF : y;
    *frac = (u16)(0x100 | (x16 & 15) | (y16 & 15) << 4);
    return (u32)y << 16 | ((u32)x & 0xFFFF);
}
/* h / z, 65536 to one, to the haze */
static inline u32 haze(float q)
{
#ifdef POINTS_EXACT
    return (u32)q;
#endif
    u32 k = (u32)(q * 65536.0f);
    if (k > 0x1FFFF) k = 0x1FFFF;
    const s64 fog = ((s64)(s16)geom.dqa * (s32)(k << g_haze_shift) + geom.dqb) >> 12;
    return fog < 0 ? 0 : fog > 0x1000 ? 0x1000 : (u32)fog;
}

#ifdef _EE
typedef float Quad[4] __attribute__((aligned(16)));

/* the view into vf20 to vf28, where three() finds it */
static void load_view(Quad v[8])
{
    const float k = 1.0f / 4096.0f;
    for (int col = 0; col < 3; ++col) {
        v[col][0] = geom.rot[col] * k; v[col][1] = geom.rot[3 + col] * k; v[col][2] = geom.rot[6 + col] * k; v[col][3] = 0;
        v[3][col] = (float)geom.move[col];
    }
    v[3][3] = 0;
    v[4][0] = (float)(u16)geom.h; v[4][1] = v[4][2] = v[4][3] = 0;
    v[5][0] = (float)g_view_squeeze / 65536.0f; v[5][1] = v[5][2] = v[5][3] = 1.0f;
    v[6][0] = (float)geom.cx / 65536.0f + FROM; v[6][1] = (float)geom.cy / 65536.0f + FROM; v[6][2] = 65535.0f; v[6][3] = 0;
    v[7][0] = v[7][1] = 32767.0f; v[7][2] = 1e9f; v[7][3] = 131071.0f / 65536.0f;
    __asm__ volatile(
        "lqc2 $vf20, 0x00(%0)\n"
        "lqc2 $vf21, 0x10(%0)\n"
        "lqc2 $vf22, 0x20(%0)\n"
        "lqc2 $vf23, 0x30(%0)\n"
        "lqc2 $vf24, 0x40(%0)\n"
        "lqc2 $vf25, 0x50(%0)\n"
        "lqc2 $vf26, 0x60(%0)\n"
        "lqc2 $vf27, 0x70(%0)\n"
        "vsub.xyzw $vf28, $vf0, $vf27\n"          /* -limits */
        : : "r"(v) : "memory");
}

/* one vertex: its place in sixteenths and depth to at[], in the view to view[] */
static inline __attribute__((always_inline)) void vertex(u32 xy, u32 z, s32 *at, float *view)
{
    const u64 xyz = xy | (u64)(u16)z << 32;
    __asm__ volatile(
        "pcgth $8, $0, %0\n"                      /* (the halfwords' signs) */
        "pextlh $9, $8, %0\n"                     /* signed words */
        "qmtc2 $9, $vf11\n"
        "vitof0.xyz  $vf11, $vf11\n"
        "vmulax.xyz  $ACC, $vf20, $vf11\n"
        "vmadday.xyz $ACC, $vf21, $vf11\n"
        "vmaddaz.xyz $ACC, $vf22, $vf11\n"
        "vmaddw.xyz  $vf12, $vf23, $vf0\n"        /* view = R v + T */
        "vdiv        $Q, $vf24x, $vf12z\n"
        "vmini.xy    $vf13, $vf12, $vf27\n"       /* x, y as halfwords */
        "vmax.xy     $vf13, $vf13, $vf28\n"
        "vmaxx.z     $vf15, $vf12, $vf0x\n"       /* depth: 0 to 65535 */
        "vminiz.z    $vf15, $vf15, $vf26z\n"
        "vwaitq\n"
        "vaddq.x     $vf14, $vf0, $Q\n"
        "vminiw.x    $vf14, $vf14, $vf27\n"       /* the divide's end: 131071 / 65536 */
        "vmulx.xy    $vf15, $vf13, $vf14\n"
        "vmul.xy     $vf15, $vf15, $vf25\n"       /* the squeeze */
        "vadd.xy     $vf15, $vf15, $vf26\n"       /* + the centre */
        "vftoi4.xy   $vf15, $vf15\n"
        "vftoi0.z    $vf15, $vf15\n"
        "sqc2        $vf12, 0(%2)\n"
        "sqc2        $vf15, 0(%1)\n"
        : : "r"(xyz), "r"(at), "r"(view) : "$8", "$9", "memory");
}
/* the last divide, for the haze */
static inline float quotient(void)
{
    u32 q;
    __asm__ volatile("qmfc2 %0, $vf14" : "=r"(q));
    return ((union { u32 u; float f; }){ q }).f;
}
/* on or behind the eye: the divide's end, the picture's edge */
static __attribute__((noinline)) void behind(Quad v[8], s32 *at, const float *view)
{
    const float x = view[0] > 32767.0f ? 32767.0f : view[0] < -32768.0f ? -32768.0f : view[0];
    const float y = view[1] > 32767.0f ? 32767.0f : view[1] < -32768.0f ? -32768.0f : view[1];
    at[0] = (s32)((x * v[7][3] * v[5][0] + v[6][0]) * 16.0f);
    at[1] = (s32)((y * v[7][3] + v[6][1]) * 16.0f);
}
#define VIEW Quad v[8]; load_view(v)
static inline __attribute__((always_inline)) float three(Quad v[8], const u32 g[5], s32 (*at)[4], const bool fog)
{
    static float view[3][4] __attribute__((aligned(16)));
    vertex(g[0], g[3], at[0], view[0]);
    vertex(g[1], g[3] >> 16, at[1], view[1]);
    vertex(g[2], g[4], at[2], view[2]);
    const float q = fog ? quotient() : 0;
    for (int i = 0; i < 3; ++i) if (__builtin_expect(at[i][2] == 0, 0)) behind(v, at[i], view[i]);
    return fog && !at[2][2] ? v[7][3] : q;
}
#else
#define VIEW const int v = 0
static inline float three(int v, const u32 g[5], s32 (*at)[4], const bool fog)
{
    const float k = 1.0f / 4096.0f, h = (float)(u16)geom.h, squeeze = (float)g_view_squeeze / 65536.0f;
    const V3 in[3] = { { (s16)g[0], (s32)g[0] >> 16, (s16)g[3] }, { (s16)g[1], (s32)g[1] >> 16, (s32)g[3] >> 16 }, { (s16)g[2], (s32)g[2] >> 16, (s16)g[4] } };
    float q = 0;
    (void)v; (void)fog;
#ifdef POINTS_EXACT
    Spot p[3];
    geom_project3(p, in);
    for (int i = 0; i < 3; ++i) { at[i][0] = (p[i].ex >> 8) + FROM * 16; at[i][1] = (p[i].ey >> 8) + FROM * 16; at[i][2] = p[i].z; }
    q = (float)p[2].fog;
#else
    for (int i = 0; i < 3; ++i) {
        const s16 *const r = geom.rot;
        const float x = (float)(r[0] * in[i].x + r[1] * in[i].y + r[2] * in[i].z) * k + (float)geom.move[0];
        const float y = (float)(r[3] * in[i].x + r[4] * in[i].y + r[5] * in[i].z) * k + (float)geom.move[1];
        const float z = (float)(r[6] * in[i].x + r[7] * in[i].y + r[8] * in[i].z) * k + (float)geom.move[2];
        at[i][2] = z < 0 ? 0 : z > 65535.0f ? 65535 : (s32)z;
        q = h < 2 * z ? h / z : 131071.0f / 65536.0f;
        const float vx = x > 32767.0f ? 32767.0f : x < -32767.0f ? -32767.0f : x, vy = y > 32767.0f ? 32767.0f : y < -32767.0f ? -32767.0f : y;
        float sx = vx * q * squeeze + (float)geom.cx / 65536.0f, sy = vy * q + (float)geom.cy / 65536.0f;
        sx = sx < -1024 ? -1024 : sx > 1023 ? 1023 : sx;
        sy = sy < -1024 ? -1024 : sy > 1023 ? 1023 : sy;
        at[i][0] = (s32)((sx + FROM) * 16.0f); at[i][1] = (s32)((sy + FROM) * 16.0f);
    }
#endif
    return q;
}
#endif

/* an aircraft's: places, depths and fractions, each in its row */
void points_project(const u32 *src, u32 count, u32 *xy, u16 *z, u16 *frac)
{
    static s32 at[3][4] __attribute__((aligned(16)));
    VIEW;
    for (u32 n = 0; n < count; n += 3, src += 5, xy += 3, z += 3, frac += 3) {
        three(v, src, at, false);
        for (int i = 0; i < 3; ++i) { xy[i] = place(at[i][0], at[i][1], &frac[i]); z[i] = (u16)at[i][2]; }
    }
}

/* a ground object's: place, depth and haze (its three's last) in four words a vertex */
void points_project_hazed(const u32 *src, u32 count, u32 (*out)[4], u16 *frac)
{
    static s32 at[3][4] __attribute__((aligned(16)));
    VIEW;
    for (u32 n = 0; n < count; n += 3, src += 5, out += 3, frac += 3) {
        const u32 fog = haze(three(v, src, at, true));
        for (int i = 0; i < 3; ++i) { out[i][0] = place(at[i][0], at[i][1], &frac[i]); out[i][1] = (u32)at[i][2]; out[i][2] = fog; }
    }
}
