/* Which of the map's layers the far tiles ask for, and which batches need none
 * of a page's smaller levels (part of gs_backend.c). A layer's number is all
 * that is kept: no pointer or GS address survives a draw. */
#ifndef AC3_TERRAIN_DEMAND_H
#define AC3_TERRAIN_DEMAND_H
enum { DEMAND_LAYERS = 24 };
static struct { uint32_t requests, previous; } s_demand;     /* (this picture's, the last one's) */

static void demand_reset(void) { memset(&s_demand, 0, sizeof s_demand); }
static inline int demand_pressure(void) { return ep_stats.pressure >= EP_HIGH; }
static inline void demand_request(unsigned layer) { if (layer < DEMAND_LAYERS) s_demand.requests |= 1u << layer; }
static void demand_finish(void)
{
    if (s_demand.requests) ++ep_stats.pictures;
    s_demand.previous = s_demand.requests;
    s_demand.requests = 0;
}

/* Model-space spheres also cover split material runs. Allow for the
 * quantized view basis, and decline the shortcut on a scaled matrix. */
static inline int demand_basis(const FarVuFrame *f)
{
    const float *z = f->r[2];
    return z[0]*z[0] + z[1]*z[1] + z[2]*z[2] <= 1.02f;
}
static inline float demand_extent(const FarVuTile *t) { return 1.02f * 256.0f * (float)t->radius + 4.f; }

/* Negative GS LOD across the entire batch, even with linear filtering.
 * Stay a quarter of the transition distance below the first boundary. */
static int demand_near(const FarVuFrame *f, const FarVuTile *tiles, int n, int sfy)
{
    const float cutoff = 24.f * f->h * ((float)sfy / 65536.f);
    if (!(cutoff > 0 && cutoff < 1.e8f) || n < 1 || !demand_basis(f)) return 0;
    for (int i = 0; i < n; ++i) {
        const FarVuTile *t = &tiles[i];
        const float dz = demand_extent(t);
        if (!t->radius || t->clip || !t->verts || !t->nv || t->nv > 256 ||
            !(t->o[2] > dz && t->o[2] + dz < cutoff)) return 0;
    }
    return 1;
}

#endif
