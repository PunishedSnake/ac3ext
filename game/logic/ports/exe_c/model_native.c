/*
 * ports/exe_c/model_native.c - the models' polygon lists, straight to the renderer
 *
 * The game has six routines (80062D68h to 8006358Ch): triangles and quads
 * with stored, faded and lit colours. This is their work in one:
 *
 * - a polygon is kept when its area, with the vertices' sub-pixel
 *   fractions, faces the camera (model_area); of a bent quad on a page the
 *   larger half says;
 * - its place in the ordering table comes from its vertices' depths, summed
 *   as the game sums them (a triangle's by geom.zsf3, a plain average for a
 *   quad);
 * - a lit corner's colour depends on its normal only: each normal of a
 *   model is lit once, however many corners name it.
 */
#include "logic/port.h"
#include "model_polygons.h"
#include "ac3/layers.h"

int g_layer_quads = !!(LAYER_DEFAULT & LAYER_QUADS);
u32 g_quad_high;
static inline s32 model_quad_depth(const u32 *z, u32 shift)
{
    /* Projected SZ is unsigned, including when a model uses extra precision. */
    if (__builtin_expect((z[0] | z[1] | z[2] | z[3]) >= 32768, 0)) {
        ++g_quad_high;
        if (!g_layer_quads)
            return ((s16)z[0] + (s16)z[1] + (s16)z[2] + (s16)z[3]) >> 2 >> shift;
    }
    return (s32)((z[0] + z[1] + z[2] + z[3]) >> 2 >> shift);
}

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
        const s32 one = model_area(a, b, c, f[0], f[1], f[2]), other = quad ? -model_area(d, b, c, f[3], f[1], f[2]) : 0;
        if (one <= 0 && other <= 0) continue;
        const bool page = path == Stored && g_model_on_page;
        if (page && one + other < 0) continue;

        u32 z[4];
        for (u32 k = 0; k < corners; ++k) z[k] = w->z[v[k]];
        const s32 depth = quad ? model_quad_depth(z, shift)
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
        ModelPoly *const m = path == Stored && !page ? NULL : model_poly_next();
        if ((path != Stored || page) && !m) return;                             /* (the list is full: counted there) */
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

        /* Each corner's depth, as the model has it: 2^shift times the
         * world's, the shift its table entry is found with too. The renderer
         * divides (NativePoly.zs): cut to the world's units here, the whole
         * of the player's aircraft had some sixty depths. */
        u16 vz[4] = { 0, 0, 0, 0 };
        for (u32 k = 0; k < corners; ++k) vz[k] = (u16)z[k];
        if (!m) display_native_poly(w->table, (u32)slot, out, words, f, vz, shift | 16);   /* (ZS_STANDS, gs_backend.h) */
        else {
            for (u32 k = 0; k < 4; ++k) { m->f[k] = f[k]; m->vz[k] = vz[k]; }
            m->n = (u8)words; m->zs = (u8)shift;
            m->local = (u8)(19 + slot);                               /* (the local table's centre is entry 19) */
            m->far = quad ? 3 * (z[0] + z[1] + z[2] + z[3]) : 4 * (z[0] + z[1] + z[2]);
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
