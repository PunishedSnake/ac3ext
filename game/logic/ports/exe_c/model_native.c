/*
 * ports/exe_c/model_native.c - the models' polygon lists, straight to the renderer
 *
 * The game has six routines (80062D68h to 8006358Ch): triangles and quads
 * with stored, faded and lit colours. This is their work in one:
 *
 * - a polygon is kept when its area, with the vertices' sub-pixel
 *   fractions, faces the camera (model_area);
 * - its place in the ordering table comes from its vertices' depths, summed
 *   as the game sums them (a triangle's by geom.zsf3, a plain average for a
 *   quad);
 * - a lit corner's colour depends on its normal only: each normal of a
 *   model is lit once, however many corners name it.
 */
#include "logic/port.h"
#include "model_polygons.h"

u32 g_model_lit, g_model_lit_kept;               /* corners lit, and found lit */

/* ---- colours ---- */

/* a model's normals by number: lit in this model when the stamp says so */
static struct { u32 stamp, rgb; } s_lit[256];
static u32 s_lit_stamp = 1, s_lit_normals;

void model_lights_forget(void)                   /* (the next model: other lights) */
{
    if (!++s_lit_stamp) { memset(s_lit, 0, sizeof s_lit); s_lit_stamp = 1; }
    s_lit_normals = 0;
}

/* ---- the lists ---- */

/* The work area the original keeps in the scratchpad: the projected
 * vertices' screens and depths (project_part in model_draw.c). */
typedef struct { u32 table, packet, list, shift; u32 xy[165]; u16 z[165]; } ModelWork;
_Static_assert(offsetof(ModelWork, xy) == 16 && offsetof(ModelWork, z) == 676, "the original's work area");

static __attribute__((always_inline)) inline void native_list(u32 work, const bool quad, const u32 path)
{
    const ModelWork *const w = (const ModelWork *)mem_ptr(work, 1020);
    if (!w || (work & 3)) return;
    const u32 stride = path == Lit ? 6 : quad ? 9 : 8;                /* words */
    const u32 *const head = (const u32 *)mem_ptr(w->list, 4);
    if (!head) return;
    const s32 count = (s32)head[0];
    if (count <= 0) return;
    const u32 *p = (const u32 *)mem_ptr(w->list + 4, (u32)count * stride * 4);
    if (!p || (w->list & 3) || count > 0xFFFF) return;
    const u32 shift = w->shift & 31u;
    const u32 corners = quad ? 4 : 3, words = quad ? 12 : 9;
    const s32 centre = path == Stored ? 0 : mem_r16s(work + K_CENTER_DEPTH) - (path == DepthCued ? 4 : 0);
    const s32 zsf3 = (s16)geom.zsf3;
    const u32 *normals = NULL;
    if (path == Lit) {
        const u32 at = mem_r32(work + K_NORMALS);
        normals = (const u32 *)mem_ptr(at, 8 * 256);
        if (!normals) return;
        if (at != s_lit_normals) { model_lights_forget(); s_lit_normals = at; }
    }
    const s32 haze = g_model_haze;
    for (s32 i = 0; i < count; ++i, p += stride) {
        const u32 index = p[1];
        const u32 v[4] = { index & 255u, index >> 8 & 255u, quad ? index >> 16 & 255u : index >> 16, index >> 24 };
        if (__builtin_expect(v[0] >= 165 || v[1] >= 165 || v[2] >= 165 || (quad && v[3] >= 165), 0)) continue;   /* (past the work area: no model has one) */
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
        if (path != Stored && !m) return;                             /* (the list is full: counted there) */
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
                    s_lit[at].rgb = rgb_of(light_on(v3((s16)normals[2 * at], (s32)normals[2 * at] >> 16, (s16)normals[2 * at + 1])), 0);
                    ++g_model_lit;
                } else ++g_model_lit_kept;
                o[3 * k] = code | s_lit[at].rgb;
            }
        } else if (path == DepthCued) {
            const u32 code = p[2] & 0xFF000000u;
            for (u32 k = 0; k < corners; ++k) o[3 * k] = code | hazed(p[2 + k] & 0xFFFFFFu, haze);
        } else for (u32 k = 0; k < corners; ++k) o[3 * k] = p[2 + k];

        /* Each vertex's depth in the world's units. A model's are kept
         * scaled up by its depth shift, the one its table entry is found
         * with; unscaled, a plane's Z was 2^shift times too far, and the
         * terrain and clouds behind it showed through. 0 reads as "no
         * depth", so one that is there stays at least 1. */
        u16 vz[4] = { 0, 0, 0, 0 };
        for (u32 k = 0; k < corners; ++k) {
            u32 s = z[k] >> shift;
            if (z[k] && !s) s = 1;
            vz[k] = (u16)s;
        }
        if (path == Stored) display_native_poly(w->table, (u32)slot, out, words, f, vz, 0);
        else {
            for (u32 k = 0; k < 4; ++k) { m->f[k] = f[k]; m->vz[k] = vz[k]; }
            m->n = (u8)words;
            m->local = (u8)(19 + slot);                               /* (the local table's centre is entry 19) */
        }
    }
}

/* the polygons of the list at work + 8, coloured by path */
void model_native_list(u32 work, bool quad, u32 path)
{
    switch (path * 2 + quad) {
    case Stored * 2:        native_list(work, false, Stored); break;
    case Stored * 2 + 1:    native_list(work, true, Stored); break;
    case DepthCued * 2:     native_list(work, false, DepthCued); break;
    case DepthCued * 2 + 1: native_list(work, true, DepthCued); break;
    case Lit * 2:           native_list(work, false, Lit); break;
    default:                native_list(work, true, Lit); break;
    }
}
