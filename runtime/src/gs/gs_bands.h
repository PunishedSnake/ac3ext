/*
 * gs/gs_bands.h - part of the GS backend (runtime/src/gs_backend.c): which bands
 * of the screen a call to VU1 can reach (EDGE SMOOTHING, gs_samples.c).
 *
 * The same packets go to VU1 once a band. A call that says which bands it can
 * reach is over after seven instructions in the others. The word it says it with
 * has a bit a band from 8 on; VU1 holds the band's own beside the places
 * (VU_PLACES, y). Without bands all four bits are set on either side.
 *
 * Where two bands meet, the eye and that row of the screen span a plane. What lies
 * on one side of it is not seen on the other, so a thing is asked how far it
 * reaches along the plane's normal: a few products a plane, no division, and no
 * case of its own for what comes close to the eye. Nothing is ever left out that
 * could be seen; how well a box fits only costs time.
 */
#define BANDS_ALL 0xF00u
typedef struct {
    int lines;                          /* where bands meet: one fewer than bands; 0: no bands */
    float near_by;                      /* a few rows of room at depth 1, for the samples' places and the rounding */
    float depth[3];                     /* the view's third axis, in the world's */
    struct {
        float k;                        /* the normal in the view: (0, 1, k) */
        float x, y, z;                  /* ... and in the world */
        float down, up;                 /* y x 64, or 0: the one that is above 0, the one below */
        float around;                   /* how far a tile reaches level, along it */
    } line[5];                          /* ... and behind them the view's upper and lower edge */
    /* the same of up to three lines side by side, as VU0 takes them (band_sides) */
    float ks[4], downs[4], ups[4], arounds[4], room[4];
} __attribute__((aligned(16))) BandLines;
/* middle: the row of what is straight ahead; y0, y1: the first and the last that is drawn */
static void band_view(BandLines *b, const float r[3][3], float h, float middle, int y0, int y1)
{
    b->lines = world_kept() && !s_world.turns ? s_world.bands - 1 : 0;
    const float scale = 1.0f / h;
    b->near_by = 2.0f * scale;
    float rows[5];
    if (b->lines) {                             /* (the bands' rows are the target's) */
        const float sy = 65536.0f / (float)s_sfy;
        for (int i = 0; i < b->lines; ++i) rows[i] = (float)s_hr[s_world.t].y + (float)(s_world.y0 + (i + 1) * s_world.rows) * sy;
    }
    rows[b->lines] = (float)y0; rows[b->lines + 1] = (float)(y1 + 1);
    for (int i = 0; i < 3; ++i) b->depth[i] = r[2][i];
    for (int i = 0; i < b->lines + 2; ++i) {
        __typeof__(b->line[0]) *const l = &b->line[i];
        l->k = (middle - rows[i]) * scale;
        l->x = r[1][0] + l->k * r[2][0]; l->y = r[1][1] + l->k * r[2][1]; l->z = r[1][2] + l->k * r[2][2];
        l->down = l->y > 0.0f ? 64.0f * l->y : 0.0f; l->up = l->y > 0.0f ? 0.0f : 64.0f * l->y;
        l->around = FAR_VU_AROUND * sqrtf(l->x * l->x + l->z * l->z);
        if (i < 3) { b->ks[i] = l->k; b->downs[i] = l->down; b->ups[i] = l->up; b->arounds[i] = l->around + 12000.0f * b->near_by; }
    }
    b->room[0] = b->near_by;
}
/* above, below: a bit a line, something of it lies on that side: the first band is what lies
 * above the first line, the last what lies below the last */
static inline __attribute__((always_inline)) uint32_t band_word(int lines, uint32_t above, uint32_t below)
{
    return ((above | 1u << lines) & (below << 1 | 1u)) << 8;
}
/* Which sides of the lines a tile reaches: above, and below << 3. y and z of its middle in
 * the view, its heights in 64ths. */
static inline __attribute__((always_inline)) uint32_t band_sides_c(const BandLines *b, float y, float z, int top, int foot)
{
    const float t = (float)top, f = (float)foot, room = b->room[0] * (z > 0.0f ? z : 0.0f);
    uint32_t bits = 0;
    for (int i = 0; i < b->lines; ++i) {
        const float at = y + b->ks[i] * z, more = b->arounds[i] + room;
        bits |= (uint32_t)(at + t * b->downs[i] + f * b->ups[i] < more) << i | (uint32_t)(at + f * b->downs[i] + t * b->ups[i] > -more) << (3 + i);
    }
    return bits;
}
#if defined(_EE) && !defined(HOST_GS)
/* The same on VU0, all lines at once: 20 operations for what the FPU does in
 * ten a line, each waiting for the one before. (A sum of exactly 0 counts as below.) */
static inline __attribute__((always_inline)) uint32_t band_sides(const BandLines *b, float y, float z, int top, int foot)
{
    uint32_t above, below, t, u;
    __asm__ volatile(
        "mfc1   %2, %4\n"
        "mfc1   %3, %5\n"
        "lqc2   $vf5, 0(%8)\n"                    /* ks, downs, ups, arounds, room */
        "lqc2   $vf6, 16(%8)\n"
        "qmtc2  %2, $vf1\n"
        "lqc2   $vf7, 32(%8)\n"
        "qmtc2  %3, $vf2\n"
        "lqc2   $vf8, 48(%8)\n"
        "qmtc2  %6, $vf3\n"
        "lqc2   $vf9, 64(%8)\n"
        "qmtc2  %7, $vf4\n"
        "vmaxx.x   $vf10, $vf2, $vf0x\n"
        "vitof0.x  $vf3, $vf3\n"
        "vitof0.x  $vf4, $vf4\n"
        "vaddax.xyz  $ACC, $vf0, $vf1x\n"
        "vmaddx.xyz  $vf11, $vf5, $vf2x\n"        /* at */
        "vmulx.x     $vf10, $vf9, $vf10x\n"
        "vaddx.xyz   $vf12, $vf8, $vf10x\n"       /* more */
        "vsuba.xyz   $ACC, $vf11, $vf12\n"
        "vmaddax.xyz $ACC, $vf6, $vf3x\n"
        "vmaddx.xyz  $vf13, $vf7, $vf4x\n"        /* below 0: above the line */
        "vadda.xyz   $ACC, $vf11, $vf12\n"
        "vmaddax.xyz $ACC, $vf6, $vf4x\n"
        "vmaddx.xyz  $vf14, $vf7, $vf3x\n"        /* not below 0: below it */
        "qmfc2  %0, $vf13\n"
        "qmfc2  %1, $vf14\n"
        "psrlw  %0, %0, 31\n"                     /* the signs, a word each */
        "psrlw  %1, %1, 31\n"
        "pcpyud %2, %0, $0\n"
        "pcpyud %3, %1, $0\n"
        "dsll   %2, %2, 2\n"
        "dsll   %3, %3, 2\n"
        "or     %2, %2, %0\n"
        "or     %3, %3, %1\n"
        "dsrl   %0, %0, 31\n"
        "dsrl   %1, %1, 31\n"
        "or     %0, %0, %2\n"
        "or     %1, %1, %3\n"
        : "=&r"(above), "=&r"(below), "=&r"(t), "=&r"(u)
        : "f"(y), "f"(z), "r"(top), "r"(foot), "r"(b->ks), "m"(*(const float (*)[20])b->ks));
    return (above & 7u) | (~below & 7u) << 3;
}
#else
#define band_sides band_sides_c
#endif
#ifdef AC3_TEST_SCRIPT
uint32_t g_band_tests, g_band_wrong;            /* (log: VU0 left a side out that the FPU has) */
#endif
/* A tile of ground (FarVuTile.o, its heights): y and z of its middle in the view.
 * Without heights it may reach anywhere. */
static inline __attribute__((always_inline)) uint32_t band_tile(const BandLines *b, float y, float z, int top, int foot)
{
    if (!b->lines || !(top | foot)) return BANDS_ALL;
    const uint32_t sides = band_sides(b, y, z, top, foot), mask = (1u << b->lines) - 1;
#ifdef AC3_TEST_SCRIPT
    ++g_band_tests; g_band_wrong += (((sides ^ band_sides_c(b, y, z, top, foot)) & (mask | mask << 3)) != 0);
#endif
    return band_word(b->lines, sides & mask, sides >> 3 & mask);
}
/* ... its middle in the world, as far as the eye is from it */
static inline uint32_t band_ground(const BandLines *b, const int32_t at[3], int top, int foot)
{
    if (!b->lines) return BANDS_ALL;
    const float x = (float)at[0], y = (float)at[1], z = (float)at[2];
    const float deep = b->depth[0] * x + b->depth[1] * y + b->depth[2] * z;
    const __typeof__(b->line[0]) *const l = &b->line[0];
    return band_tile(b, l->x * x + l->y * y + l->z * z - l->k * deep, deep, top, foot);
}
/* A piece of far land: it begins at o, goes along a and along n times c; top, foot: its heights.
 * 0: it lies above or below the picture. */
static inline uint32_t band_strip(const BandLines *b, const float o[3], const float a[3], const float c[3], float n, float top, float foot)
{
    const float ax = 0.5f * a[0], az = 0.5f * a[2], cx = 0.5f * n * c[0], cz = 0.5f * n * c[2];
    const float x = o[0] + ax + cx, y = o[1], z = o[2] + az + cz, t = top * (1.0f / 64.0f), f = foot * (1.0f / 64.0f);
    const float deep = b->depth[0] * x + b->depth[1] * y + b->depth[2] * z, room = b->near_by * ((deep > 0.0f ? deep : 0.0f) + fabsf(ax) + fabsf(az) + fabsf(cx) + fabsf(cz) + 12000.0f);
    uint32_t above = 0, below = 0;
    for (int i = 0; i < b->lines + 2; ++i) {
        const __typeof__(b->line[0]) *const l = &b->line[i];
        const float at = l->x * x + l->y * y + l->z * z;
        const float more = fabsf(l->x * ax + l->z * az) + fabsf(l->x * cx + l->z * cz) + room;
        above |= (uint32_t)(at + t * l->down + f * l->up < more) << i;
        below |= (uint32_t)(at + f * l->down + t * l->up > -more) << i;
    }
    if (!(above >> (b->lines + 1)) || !(below >> b->lines & 1)) return 0;
    const uint32_t mask = (1u << b->lines) - 1;
    return b->lines ? band_word(b->lines, above & mask, below & mask) : BANDS_ALL;
}
