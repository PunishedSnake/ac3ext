/*
 * ports/exe_c/model_native.c - the models' polygon lists, straight to the renderer
 *
 * The game has six routines (80062D68h to 8006358Ch): triangles and quads
 * with stored, depth-cued and lit colours. model_polygons.c is their
 * translation, command by command through the GTE's register file. This is
 * the same work as plain C on host memory, for the native build:
 *
 * - a polygon is kept when its area, with the vertices' sub-pixel
 *   fractions, faces the camera (model_area: the test of the translation);
 * - its place in the ordering table comes from its vertices' depths, with
 *   the GTE's own sums (AVSZ3 for a triangle, a plain average for a quad);
 * - a lit corner's colour depends on its normal only: each normal of a
 *   model is lit once, however many corners name it. The colours are the
 *   GTE's to the bit (NCS/NCT, DPCS/DPCT with sf = 1).
 *
 * The GTE's registers are not left as the original leaves them: every
 * reader (model_draw.c, model_prepare.c) runs an operation of its own first.
 */
#include "logic/port.h"
#include "model_polygons.h"

int g_model_native_list = 1;                     /* 0 (native_batch +2097152): the translation */
u32 g_model_lit, g_model_lit_kept;               /* corners lit, and found lit */

/* ---- colours ---- */

static inline u32 channel(s32 mac)               /* a MAC's colour byte */
{
    const s32 v = mac >> 4;
    return v < 0 ? 0u : v > 255 ? 255u : (u32)v;
}

/* light matrix (C8-C12), background (C13-C15), light colours (C16-C20) */
typedef struct { s16 dir[3][3], rgb[3][3]; s32 back[3]; } Lights;

static void lights_read(Lights *l)
{
    for (u32 i = 0; i < 9; ++i) {
        const u32 d = gte_cfc2(8 + (i >> 1)), c = gte_cfc2(16 + (i >> 1));
        l->dir[i / 3][i % 3] = (s16)(i & 1 ? d >> 16 : d);
        l->rgb[i / 3][i % 3] = (s16)(i & 1 ? c >> 16 : c);
    }
    for (u32 i = 0; i < 3; ++i) l->back[i] = (s32)gte_cfc2(13 + i);
}

static u32 light(const Lights *l, u32 xy, u32 zw)
{
    const s32 x = (s16)xy, y = (s16)(xy >> 16), z = (s16)zw;
    s32 in[3];
    for (u32 i = 0; i < 3; ++i) {
        const s64 dot = (s64)(l->dir[i][0] * x) + l->dir[i][1] * y + l->dir[i][2] * z;
        const s32 v = (s32)(dot >> 12);
        in[i] = v < 0 ? 0 : v > 0x7FFF ? 0x7FFF : v;
    }
    u32 rgb = 0;
    for (u32 i = 0; i < 3; ++i) {
        const s64 sum = (s64)l->back[i] * 4096 + l->rgb[i][0] * in[0] + (s64)(l->rgb[i][1] * in[1]) + l->rgb[i][2] * in[2];
        rgb |= channel((s32)(sum >> 12)) << (8 * i);
    }
    return rgb;
}

/* a model's normals by number: lit in this model when the stamp says so */
static struct { u32 stamp, rgb; } s_lit[256];
static u32 s_lit_stamp = 1, s_lit_normals;

void model_lights_forget(void)                   /* (the next model: other lights) */
{
    if (!++s_lit_stamp) { memset(s_lit, 0, sizeof s_lit); s_lit_stamp = 1; }
    s_lit_normals = 0;
}

/* towards the far colour (C21-C23) by IR0 */
static inline u32 cued(u32 colour, const s32 far[3], s32 by)
{
    u32 rgb = 0;
    for (u32 i = 0; i < 3; ++i) {
        const s32 c = (s32)(colour >> (8 * i) & 255u) << 4;
        s32 d = far[i] - c;
        d = d < -0x8000 ? -0x8000 : d > 0x7FFF ? 0x7FFF : d;
        rgb |= channel((d * by + c * 4096) >> 12) << (8 * i);
    }
    return rgb;
}

/* ---- the lists ---- */

/* The work area the original keeps in the scratchpad: the projected
 * vertices' screens and depths (project_checked in model_draw.c). */
typedef struct { u32 table, packet, list, shift; u32 xy[165]; u16 z[165]; } ModelWork;
_Static_assert(offsetof(ModelWork, xy) == 16 && offsetof(ModelWork, z) == 676, "the original's work area");

static __attribute__((always_inline)) inline int native_list(u32 work, const bool quad, const u32 path)
{
    const ModelWork *const w = (const ModelWork *)mem_ptr(work, 1020);
    if (!w || (work & 3)) return 0;
    const u32 stride = path == Lit ? 6 : quad ? 9 : 8;                /* words */
    const u32 *const head = (const u32 *)mem_ptr(w->list, 4);
    if (!head) return 0;
    const s32 count = (s32)head[0];
    if (count <= 0) return 1;
    const u32 *p = (const u32 *)mem_ptr(w->list + 4, (u32)count * stride * 4);
    if (!p || (w->list & 3) || count > 0xFFFF) return 0;
    const u32 shift = w->shift & 31u;
    const u32 corners = quad ? 4 : 3, words = quad ? 12 : 9;
    const s32 centre = path == Stored ? 0 : mem_r16s(work + K_CENTER_DEPTH) - (path == DepthCued ? 4 : 0);
    const s32 zsf3 = (s16)gte_cfc2(29);
    Lights lights;
    const u32 *normals = NULL;
    if (path == Lit) {
        const u32 at = mem_r32(work + K_NORMALS);
        normals = (const u32 *)mem_ptr(at, 8 * 256);
        if (!normals) return 0;
        if (at != s_lit_normals) { model_lights_forget(); s_lit_normals = at; }
        lights_read(&lights);
    }
    s32 far[3] = { 0, 0, 0 }, by = 0;
    if (path == DepthCued) {
        for (u32 i = 0; i < 3; ++i) far[i] = (s32)gte_cfc2(21 + i);
        by = (s16)gte_mfc2(8);
    }
    for (s32 i = 0; i < count; ++i, p += stride) {
        const u32 index = p[1];
        const u32 v[4] = { index & 255u, index >> 8 & 255u, quad ? index >> 16 & 255u : index >> 16, index >> 24 };
        if (__builtin_expect(v[0] >= 165 || v[1] >= 165 || v[2] >= 165 || (quad && v[3] >= 165), 0)) return i ? -i : 0;
        u16 f[4] = { g_model_frac[v[0]], g_model_frac[v[1]], g_model_frac[v[2]], g_model_frac[v[3]] };
        const u32 a = w->xy[v[0]], b = w->xy[v[1]], c = w->xy[v[2]], d = quad ? w->xy[v[3]] : 0;
        if (model_area(a, b, c, f[0], f[1], f[2]) <= 0 && (!quad || model_area(d, b, c, f[3], f[1], f[2]) >= 0)) continue;

        u32 z[4];
        for (u32 k = 0; k < corners; ++k) z[k] = w->z[v[k]];
        const s32 depth = quad ? ((s16)z[0] + (s16)z[1] + (s16)z[2] + (s16)z[3]) >> 2 >> shift
                               : (s32)((u32)zsf3 * (z[0] + z[1] + z[2])) >> ((shift + 10) & 31u);
        s32 slot;
        if (path == Stored) {
            if ((u32)depth - 31u >= 0x77D9u) continue;
            slot = depth >> 3;
        } else {
            const s32 from_centre = depth - centre;
            if ((u32)from_centre + 75u >= 152u) continue;
            slot = from_centre >> 2;
        }

        u32 out[12];
        ModelPoly *const m = path == Stored ? NULL : model_poly_next();
        if (path != Stored && !m) return 1;                           /* (the list is full: counted there) */
        u32 *const o = m ? m->w : out;
        o[1] = a; o[4] = b; o[7] = c;
        const u32 *const uv = p + (path == Lit ? 3 : quad ? 6 : 5);
        o[2] = uv[0]; o[5] = uv[1]; o[8] = uv[2];
        if (quad) { o[10] = d; o[11] = uv[2] >> 16; }
        if (path == Lit) {
            const u32 code = quad ? 0x3C000000u : 0x34000000u;
            for (u32 k = 0, n = p[2]; k < corners; ++k, n >>= 8) {
                const u32 at = n & 255u;
                if (s_lit[at].stamp != s_lit_stamp) {
                    s_lit[at].stamp = s_lit_stamp;
                    s_lit[at].rgb = light(&lights, normals[2 * at], normals[2 * at + 1]);
                    ++g_model_lit;
                } else ++g_model_lit_kept;
                o[3 * k] = code | s_lit[at].rgb;
            }
        } else if (path == DepthCued) {
            const u32 code = p[2] & 0xFF000000u;
            for (u32 k = 0; k < corners; ++k) o[3 * k] = code | cued(p[2 + k], far, by);
        } else for (u32 k = 0; k < corners; ++k) o[3 * k] = p[2 + k];

        /* Each vertex's depth in the world's units. A model's are kept
         * scaled up by its depth shift, the one its table entry is found
         * with; unscaled, a plane's Z was 2^shift times too far, and the
         * terrain and clouds behind it showed through. 0 reads as "no
         * depth", so one that is there stays at least 1. */
        u16 vz[4] = { 0, 0, 0, 0 };
        u32 deepest = 0;
        for (u32 k = 0; k < corners; ++k) {
            u32 s = z[k] >> shift;
            if (z[k] && !s) s = 1;
            vz[k] = (u16)s;
            if (s > deepest) deepest = s;
        }
        if (path == Stored) display_native_poly(w->table, (u32)slot, out, words, f, (s32)deepest, 0, vz, 0);
        else {
            for (u32 k = 0; k < 4; ++k) { m->f[k] = f[k]; m->vz[k] = vz[k]; }
            m->depth = (s32)deepest; m->n = (u8)words;
            m->local = (u8)(19 + slot);                               /* (the local table's centre is entry 19) */
        }
    }
    return 1;
}

/* 1: the whole list is drawn; 0: nothing of it (the caller's way); -n: its
 * first n polygons are (an index past the work area: the rest is the
 * caller's). */
int model_native_list(u32 work, bool quad, u32 path)
{
    if (!g_model_native_list || !g_native_polys || !gte_fast_on || !g_model_subpixel_cull) return 0;
    switch (path * 2 + quad) {
    case Stored * 2:        return native_list(work, false, Stored);
    case Stored * 2 + 1:    return native_list(work, true, Stored);
    case DepthCued * 2:     return native_list(work, false, DepthCued);
    case DepthCued * 2 + 1: return native_list(work, true, DepthCued);
    case Lit * 2:           return native_list(work, false, Lit);
    default:                return native_list(work, true, Lit);
    }
}
