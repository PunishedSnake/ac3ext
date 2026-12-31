#ifndef AC3_TERRAIN_PAIR_H
#define AC3_TERRAIN_PAIR_H
/* AE. Measure selected coordinates, not model IDs or draw order. Only
 * consecutive, matching views may share a sample. No geometry retained. */
typedef struct {
    uint32_t frame, tick, world, grid, map, revision;
    int x, z;
    float forward[3];
    float sec_x, sec_y;
    uint32_t model_gen, bounded;
} PairView;
static struct {
    PairView view;
    uint32_t selected[512], count, common;
    int ready, mode;
} s_pair;

/* V/AE. The wrap rule repeats eight columns at either border. One
 * bit covers an aligned group, independently of camera, pass and LOD.
 * Never infer an empty group from the other view's visibility. */
static struct {
    uint32_t rows[256], valid[8], map, revision, grid, epoch;
    const uint16_t *base;
} s_clusters;
static inline void cluster_begin(const uint16_t *base, PairView v, uint32_t epoch)
{
    if (epoch!=s_clusters.epoch || base!=s_clusters.base || v.map!=s_clusters.map ||
        v.revision!=s_clusters.revision || v.grid!=s_clusters.grid) {
        memset(s_clusters.valid,0,sizeof s_clusters.valid);
        s_clusters.epoch=epoch;
        s_clusters.base=base;
        s_clusters.map=v.map;
        s_clusters.revision=v.revision;
        s_clusters.grid=v.grid;
    }
}
static inline uint32_t cluster_row(unsigned z)
{
    const uint32_t bit=1u<<(z&31);
    if (!(s_clusters.valid[z>>5]&bit)) {
        const uint16_t *row=s_clusters.base+256*z;
        uint32_t mask=0;
        for (unsigned x=0; x<256; x+=8) {
            for (unsigned j=0; j<8; ++j)
                if (row[x+j]) { mask|=1u<<(x>>3); break; }
        }
        s_clusters.rows[z]=mask;
        s_clusters.valid[z>>5]|=bit;
    }
    return s_clusters.rows[z];
}

static void pair_begin(PairView view, int between, int skip)
{
    const PairView *a = &s_pair.view;
    s_pair.mode = 0;
    if (s_pair.ready) {
        s_pair.ready = 0;
        if (!skip && !between && view.frame == a->frame+1 && view.tick == a->tick &&
            view.world == a->world && view.grid == a->grid && view.map == a->map &&
            view.revision == a->revision && abs(view.x-a->x) <= 2 && abs(view.z-a->z) <= 2 &&
            view.forward[0]*a->forward[0]+view.forward[1]*a->forward[1]+view.forward[2]*a->forward[2] > .98f) {
            s_pair.mode = 2;
            s_pair.common = 0;
        } else ++ep_stats.pair_reject;
    }
    if (!skip && between) {
        s_pair.mode = 1;
        s_pair.view = view;
        memset(s_pair.selected, 0, sizeof s_pair.selected);
        s_pair.count = 0;
    }
}

/* Only projection-invariant model metadata crosses the view boundary.
 * Matching coordinates alone are insufficient, especially after edits. */
static inline int pair_share(PairView b)
{
    const PairView *a=&s_pair.view;
    return s_pair.mode==2 && (ep_stats.policy & EP_SHARED) && a->model_gen==b.model_gen &&
           a->bounded==b.bounded && a->sec_x==b.sec_x && a->sec_y==b.sec_y;
}

static inline void pair_cell(int x, int z)
{
    const unsigned i = (unsigned)(x-s_pair.view.x+64), j = (unsigned)(z-s_pair.view.z+64);
    if (i >= 128 || j >= 128) {
        s_pair.mode = 0;
        ++ep_stats.pair_reject;
        return;
    }
    uint32_t *word = &s_pair.selected[4*j+i/32], mask = 1u << (i&31);
    if (s_pair.mode == 1) {
        if (!(*word & mask)) ++s_pair.count;
        *word |= mask;
    } else if (*word & mask) {
        *word &= ~mask;
        ++s_pair.common;
    }
}

static void pair_end(uint32_t count)
{
    if (s_pair.mode == 1) s_pair.ready = (count == s_pair.count);
    if (s_pair.mode == 2) {
        ++ep_stats.pairs;
        ep_stats.both += s_pair.common;
        ep_stats.first_only += s_pair.count-s_pair.common;
        ep_stats.second_only += count-s_pair.common;
    }
    s_pair.mode = 0;
}
#endif
