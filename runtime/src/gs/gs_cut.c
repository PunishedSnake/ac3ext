/*
 * gs/gs_cut.c - part of the GS backend (runtime/src/gs_backend.c): lines and
 * polygons that reach further than the GS counts (past_reach, gs_core.c),
 * cut where it ends. That is far outside every picture, so nothing seen
 * changes but what used to come in again on the other side.
 */
#define CUT_LOW  16.0f                  /* 12.4, in the targets' pixels */
#define CUT_HIGH 65519.0f

/* a line's two ends; 0: none of it is left */
static int line_cut(float at[2][2], float rgb[2][3], uint32_t z[2])
{
    const float d[2] = { at[1][0] - at[0][0], at[1][1] - at[0][1] };
    float from = 0, to = 1;
    for (int axis = 0; axis < 2; ++axis) {
        if (d[axis] == 0) {
            if (at[0][axis] < CUT_LOW || at[0][axis] > CUT_HIGH) return 0;
            continue;
        }
        float a = (CUT_LOW - at[0][axis]) / d[axis], b = (CUT_HIGH - at[0][axis]) / d[axis];
        if (a > b) { const float t = a; a = b; b = t; }
        if (a > from) from = a;
        if (b < to) to = b;
    }
    if (from >= to) return 0;
    float a[2][2], c[2][3];
    for (int end = 0; end < 2; ++end) {
        const float t = end ? to : from;
        for (int k = 0; k < 2; ++k) a[end][k] = at[0][k] + d[k] * t;
        for (int k = 0; k < 3; ++k) c[end][k] = rgb[0][k] + (rgb[1][k] - rgb[0][k]) * t;
    }
    /* Clip the GS depth plane at precisely the colour/position parameters. */
    const float z0 = (float)z[0], dz = (float)z[1] - z0;
    z[0] = (uint32_t)(z0 + from * dz);
    z[1] = (uint32_t)(z0 + to * dz);
    memcpy(at, a, sizeof a); memcpy(rgb, c, sizeof c);
    return 1;
}

/* A corner: where it is, its colour, its texture coordinates times q (1 / z
 * with perspective, else 1), GS Z (legacy: 1 / z) for the depth. All of it runs evenly over the
 * screen, so a cut mixes it. */
typedef struct { float at[2], rgb[3], u, v, q, depth; } CutCorner;
#define CUT_WORDS (sizeof(CutCorner) / sizeof(float))
#define CUT_CORNERS 7                   /* a triangle and one more for each of four sides */

static int cut_side(const CutCorner *in, int n, CutCorner *out, int axis, float limit, float sign)
{
    int m = 0;
    for (int i = 0; i < n; ++i) {
        const CutCorner *a = &in[i], *b = &in[(i + 1) % n];
        const float da = (a->at[axis] - limit) * sign, db = (b->at[axis] - limit) * sign;
        if (da >= 0) out[m++] = *a;
        if ((da >= 0) == (db >= 0)) continue;
        const float t = da / (da - db);
        for (unsigned k = 0; k < CUT_WORDS; ++k)
            ((float *)&out[m])[k] = ((const float *)a)[k] + (((const float *)b)[k] - ((const float *)a)[k]) * t;
        ++m;
    }
    return m;
}
/* a triangle; how many corners are left (0, or 3 and more: a fan) */
static int triangle_cut(CutCorner c[CUT_CORNERS])
{
    CutCorner other[CUT_CORNERS];
    int n = cut_side(c, 3, other, 0, CUT_LOW, 1);
    n = cut_side(other, n, c, 0, CUT_HIGH, -1);
    n = cut_side(c, n, other, 1, CUT_LOW, 1);
    return cut_side(other, n, c, 1, CUT_HIGH, -1);
}

/* Only the two triangles of the last clipped effect. A hit saves the
 * four clipping passes, never a texture bind, state change or draw. The
 * key is everything triangle_cut sees, after projection and UV remapping.
 * Flat colours are constant through every cut and can be supplied again.
 * No object pointer, screen contents or frame-specific state is retained. */
uint32_t g_cut_shared, g_cut_tests, g_cut_hits;

static int effect_cut(CutCorner *out, const CutCorner *in, int part, int flat, int reuse)
{
    typedef struct {
        CutCorner key[3], fan[CUT_CORNERS];
        int valid, count;
    } CutMemo;
    static CutMemo memo[2];
    memcpy(out, in, 3 * sizeof *in);
    if (!reuse) return triangle_cut(out);

    CutMemo *m = &memo[part];
    if (flat)
        for (int i = 0; i < 3; ++i) memset(out[i].rgb, 0, sizeof out[i].rgb);

    ++g_cut_tests;
    if (m->valid && !memcmp(m->key, out, sizeof m->key)) {
        ++g_cut_hits;
        memcpy(out, m->fan, m->count * sizeof *out);
    } else {
        memcpy(m->key, out, sizeof m->key);
        m->count = triangle_cut(out);
        memcpy(m->fan, out, m->count * sizeof *out);
        m->valid = 1;
    }
    if (flat)
        for (int i = 0; i < m->count; ++i) memcpy(out[i].rgb, in->rgb, sizeof out[i].rgb);
    return m->count;
}
