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
    } line[3];
} BandLines;
static void band_view(BandLines *b, const float r[3][3], float h, float middle)
{
    b->lines = world_kept() ? s_world.bands - 1 : 0;
    if (!b->lines) return;
    const float sy = (float)s_sfy / 65536.0f, scale = 1.0f / (h * sy);
    const float at = (middle - (float)s_hr[s_world.t].y) * sy - (float)s_world.y0;      /* (the row of what is straight ahead) */
    b->near_by = 3.0f * scale;
    for (int i = 0; i < 3; ++i) b->depth[i] = r[2][i];
    for (int i = 0; i < b->lines; ++i) {
        __typeof__(b->line[0]) *const l = &b->line[i];
        l->k = (at - (float)((i + 1) * s_world.rows)) * scale;
        l->x = r[1][0] + l->k * r[2][0]; l->y = r[1][1] + l->k * r[2][1]; l->z = r[1][2] + l->k * r[2][2];
        l->down = l->y > 0.0f ? 64.0f * l->y : 0.0f; l->up = l->y > 0.0f ? 0.0f : 64.0f * l->y;
        l->around = FAR_VU_AROUND * sqrtf(l->x * l->x + l->z * l->z);
    }
}
/* above, below: something of it lies on that side of line i */
static inline __attribute__((always_inline)) uint32_t band_word(const BandLines *b, const uint32_t *above, const uint32_t *below)
{
    uint32_t bits = above[0];                                   /* (the first band: what is above the first line) */
    for (int i = 1; i < b->lines; ++i) bits |= (below[i - 1] & above[i]) << i;
    return (bits | below[b->lines - 1] << b->lines) << 8;
}
/* A tile of ground (FarVuTile.o, its heights): y and z of its middle in the view.
 * Without heights it may reach anywhere. */
static inline __attribute__((always_inline)) uint32_t band_tile(const BandLines *b, float y, float z, int top, int foot)
{
    if (!b->lines || !(top | foot)) return BANDS_ALL;
    const float t = (float)top, f = (float)foot, room = b->near_by * ((z > 0.0f ? z : 0.0f) + 12000.0f);
    uint32_t above[3], below[3];
    for (int i = 0; i < b->lines; ++i) {
        const __typeof__(b->line[0]) *const l = &b->line[i];
        const float at = y + l->k * z, more = l->around + room;
        above[i] = at + t * l->down + f * l->up < more;
        below[i] = at + f * l->down + t * l->up > -more;
    }
    return band_word(b, above, below);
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
/* A piece of far land: it begins at o, goes along a and along n times c, and up and down by height. */
static inline uint32_t band_strip(const BandLines *b, const float o[3], const float a[3], const float c[3], float n, float height)
{
    if (!b->lines) return BANDS_ALL;
    const float ax = 0.5f * a[0], az = 0.5f * a[2], cx = 0.5f * n * c[0], cz = 0.5f * n * c[2];
    const float x = o[0] + ax + cx, y = o[1], z = o[2] + az + cz;
    const float deep = b->depth[0] * x + b->depth[1] * y + b->depth[2] * z, room = b->near_by * ((deep > 0.0f ? deep : 0.0f) + fabsf(ax) + fabsf(az) + fabsf(cx) + fabsf(cz) + 12000.0f);
    uint32_t above[3], below[3];
    for (int i = 0; i < b->lines; ++i) {
        const __typeof__(b->line[0]) *const l = &b->line[i];
        const float at = l->x * x + l->y * y + l->z * z;
        const float more = fabsf(l->x * ax + l->z * az) + fabsf(l->x * cx + l->z * cz) + fabsf(l->y) * height + room;
        above[i] = at < more;
        below[i] = at > -more;
    }
    return band_word(b, above, below);
}
