/* Stages T and U, observations only. One bit per shared terrain layer.
 * No pointer, GS address or speculative request survives a draw. */
#ifndef AC3_TERRAIN_DEMAND_H
#define AC3_TERRAIN_DEMAND_H
enum { DEMAND_LAYERS = 24, DEMAND_VERTICES = 2048, DEMAND_BATCHES = 256 };
static struct {
    uint32_t history[16], seen, missing, at, filled, ticks, vertices, batches;
    uint8_t levels[DEMAND_LAYERS];
    int paused;
} s_demand;

static void demand_reset(void) { memset(&s_demand, 0, sizeof s_demand); }

/* Bound the existing Q-based GS LOD rule across the batch. One tile is
 * 64 texels per 2048 units. Expand both ends for K quantization, include
 * both filter neighbours and union the ranges of all material uses.
 * This is a conservative proxy, not a way to observe actual GS fetches. */
static unsigned demand_range(const FarVuFrame *f, const FarVuTile *tiles, int n, int sfy)
{
    const float unit = 32.f * f->h * ((float)sfy / 65536.f);
    float lo = 1.e30f, hi = 0;
    if (!(unit > 0) || n < 1) return 15;
    for (int i = 0; i < n; ++i) {
        const FarVuTile *t = &tiles[i];
        if (!t->verts || !t->nv || t->nv > 256 || t->clip ||
            t->nv > DEMAND_VERTICES - s_demand.vertices) return 15;
        s_demand.vertices += t->nv;
        for (unsigned j = 0; j < t->nv; ++j) {
            float x, y, z;
            if (t->packed) {
                int16_t v[4];
                memcpy(v, (const uint8_t *)t->verts + sizeof(FarVertexRef) + j * sizeof v, sizeof v);
                x = v[0]; y = v[1]; z = v[2];
            } else {
                float v[3];
                memcpy(v, (const uint8_t *)t->verts + j * 4 * sizeof(float), sizeof v);
                x = v[0]; y = v[1]; z = v[2];
            }
            const float d = t->o[2] + (f->r[2][0]*x + f->r[2][1]*y + f->r[2][2]*z);
            if (!(d > 0 && d < 1.e30f)) return 15;
            if (d < lo) lo = d;
            if (d > hi) hi = d;
        }
    }
    lo *= 0.95f; hi *= 1.05f;
    return (lo <= 2*unit ? 1u : 0u) |
           (hi >= unit && lo <= 4*unit ? 2u : 0u) |
           (hi >= 2*unit && lo <= 8*unit ? 4u : 0u) |
           (hi >= 4*unit ? 8u : 0u);
}

static inline void demand_record(unsigned layer, unsigned levels, int resident)
{
    if (layer >= DEMAND_LAYERS) { ++ep_stats.untracked; return; }
    s_demand.seen |= 1u << layer;
    s_demand.levels[layer] |= (uint8_t)levels;
    if (!resident && (levels & 14)) s_demand.missing |= 1u << layer;
}

/* Limit work between batches. An incomplete picture must not appear
 * as a camera cut or count as a successful negative prediction. */
static int demand_ready(void)
{
    if (s_demand.paused) return 0;
    if (((ep_mode & EP_POOL) && ep_stats.pressure >= EP_HIGH) ||
        s_demand.ticks >= 117965u || s_demand.batches >= DEMAND_BATCHES) {
        s_demand.paused = 1;
        ++ep_stats.paused;
        return 0;
    }
    ++s_demand.batches;
    return 1;
}

static void demand_finish(void)
{
    if (s_demand.ticks > ep_stats.demand_peak) ep_stats.demand_peak = s_demand.ticks;
    if (s_demand.paused) { demand_reset(); return; }
    const uint32_t now = s_demand.seen;
    if (ep_mode & EP_LEVELS) {
        for (unsigned i = 0; i < DEMAND_LAYERS; ++i) {
            if (!(now & (1u << i))) continue;
            const unsigned mask = s_demand.levels[i];
            unsigned group = mask == 1 ? 0 : !(mask & 12) ? 1 :
                             mask == 8 ? 3 : !(mask & 3) ? 2 : 4;
            ++ep_stats.demand[group];
            ep_stats.absent += (s_demand.missing >> i) & 1;
        }
    }
    if (ep_mode & EP_FORECAST) {
        /* Persistence baseline. Compare the layers requested H pictures
         * ago against today's, even when today's set is empty. */
        static const uint32_t lead[] = {3,6,15};
        for (int i = 0; i < 3; ++i) {
            if (s_demand.filled < lead[i]) continue;
            const uint32_t pred = s_demand.history[(s_demand.at - lead[i]) & 15];
            ep_stats.useful[i] += __builtin_popcount(pred & now);
            ep_stats.unused[i] += __builtin_popcount(pred & ~now);
            ep_stats.missed[i] += __builtin_popcount(now & ~pred);
        }
        s_demand.history[s_demand.at] = now;
        s_demand.at = (s_demand.at + 1) & 15;
        if (s_demand.filled < 16) ++s_demand.filled;
    }
    if (now) ++ep_stats.pictures;
    s_demand.seen = s_demand.missing = s_demand.vertices = s_demand.batches = s_demand.ticks = 0;
    memset(s_demand.levels, 0, sizeof s_demand.levels);
}
#endif
