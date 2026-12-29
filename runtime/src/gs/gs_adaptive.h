/* Adaptive Pages. Included after PrimState in gs_state.c.
 * Decide once per picture. Only a miss can turn a full page into a
 * compact one. A draw can veto that choice immediately. */
enum { CACHE_PAGES, CACHE_HYBRID, CACHE_HYBRID_OLD };
enum { HY_STABLE = 3, HY_COOLDOWN = 12, HY_PRESSURE = 3, HY_BUDGET = 2 };
typedef struct {
    uint64_t coverage;           /* 8 x 8 cells of 32 x 32 texels */
    uint32_t version[2];         /* two VRAM tiles cover an entire quadrant */
    uint16_t entry, gen;         /* one-based image handle, always rechecked */
    uint8_t quadrant, stable, cooldown, compact;
    uint8_t evicted, misses, seen, tile, resident;
} AdaptivePage;
static AdaptivePage s_adapt[64];
static struct {
    unsigned pressure, admissions;
    struct {
        unsigned evictions, eligible, loads, hits, escapes, busy, changed, bytes, checked, bad;
    } stats;
} s_adaptive;

static inline int adaptive_key(int x, int y, int d)
{
    /* Exclude screen storage, wrapped pages, native maps and direct colour. */
    if ((unsigned)d > 1 || !page_indexable(x,y,d) || x < IMG_X0 || x + (64 << d) > 1024) return -1;
    return (x >> 6) | (y >> 4) | (d << 5);
}

static inline void adaptive_pin(AdaptivePage *a)
{
    a->entry = 0;
    a->cooldown = HY_COOLDOWN;
    a->compact = a->stable = a->misses = 0;
}

static inline void adaptive_keep_full(int x, int y, int d)
{
    const int k = adaptive_key(x,y,d);
    if (k >= 0) adaptive_pin(&s_adapt[k]);
}

static inline void adaptive_evict(const TexSlot *s)
{
    int k = adaptive_key(s->tpx, s->tpy, s->depth);
    if (k >= 0) {
        s_adapt[k].resident = 0;
        s_adapt[k].evicted = 1;
        ++s_adaptive.stats.evictions;
    }
}

static inline int adaptive_lazy(const PrimState *p, const RasterState *rs)
{
    const int k = adaptive_key(p->tpx, p->tpy, p->depth);
    return k >= 0 && s_adapt[k].compact && !s_adapt[k].resident && !rs->tw_mask_x && !rs->tw_mask_y;
}

static void adaptive_reset(void)
{
    memset(s_adapt, 0, sizeof s_adapt);
    memset(&s_adaptive.stats, 0, sizeof s_adaptive.stats);
    s_adaptive.pressure = s_adaptive.admissions = 0;
}

/* Index data alone controls residency. CLUT changes still go through the
 * normal palette path. Never try to synchronise an active target here. */
static inline int adaptive_current(const AdaptivePage *a)
{
    int t = a->tile;
    return !s_tile_gs[t] && !s_tile_gs[t+16] &&
           a->version[0] == s_tile_ver[t] && a->version[1] == s_tile_ver[t+16];
}

static void adaptive_frame(void)
{
    unsigned pressure = 0;
    s_adaptive.admissions = 0;
    for (int k = 0; k < 64; ++k) pressure += s_adapt[k].evicted;
    if (pressure) { if (s_adaptive.pressure < 8) ++s_adaptive.pressure; }
    else if (s_adaptive.pressure) --s_adaptive.pressure;

    for (int k = 0; k < 64; ++k) {
        AdaptivePage *a = &s_adapt[k];
        if (a->cooldown) --a->cooldown;
        else if (a->seen) {
            if (!adaptive_current(a)) adaptive_pin(a);
            else if (a->stable < HY_STABLE) ++a->stable;
            if (a->evicted && a->misses < 2) ++a->misses;
        } else if (a->stable) --a->stable;
        if (!a->stable) a->entry = a->compact = a->misses = 0;
        if (!a->cooldown && a->stable >= HY_STABLE && a->misses >= 2 &&
            s_adaptive.pressure >= HY_PRESSURE) a->compact = 1;
        /* Once admitted leave a useful hit alone even if the resulting
         * reduction in churn takes pressure below the admission threshold. */
        s_adaptive.stats.eligible += a->compact;
        a->coverage = 0;
        a->seen = a->evicted = a->resident = 0;
    }
    /* Full residents finish their natural lifetime. A material that uses
     * texture_slot directly is never redirected to a compact handle. */
    for (int i = 0; i < TEXC_SLOTS; ++i) {
        const TexSlot *s = &s_slots[i];
        if (s->valid && s->tpx >= 0) {
            const int k = adaptive_key(s->tpx,s->tpy,s->depth);
            if (k >= 0) s_adapt[k].resident = 1;
        }
    }
}

/* Include a texel on either side for bilinear taps and rounding. Each
 * admitted footprint fits one fixed GS-aligned quarter of the page. */
static inline uint64_t adaptive_box(const int *u, const int *v, int n)
{
    int x0=u[0], x1=x0, y0=v[0], y1=y0;
    for (int i=1; i<n; ++i) {
        if (u[i]<x0) x0=u[i];
        if (u[i]>x1) x1=u[i];
        if (v[i]<y0) y0=v[i];
        if (v[i]>y1) y1=v[i];
    }
    if (x0<1 || y0<1 || x1>254 || y1>254) return ~0ull;
    const unsigned left=(x0-1)>>5, right=(x1+1)>>5;
    const uint64_t row = ((2u << right) - (1u << left));
    uint64_t box = 0;
    for (int j=(y0-1)>>5; j<=((y1+1)>>5); ++j) box |= row << (8*j);
    return box;
}

static AdaptivePage *adaptive_observe(const PrimState *p, const RasterState *rs,
                                      const int *u, const int *v, int n)
{
    const int k = adaptive_key(p->tpx,p->tpy,p->depth);
    if (k < 0) return NULL;
    AdaptivePage *a = &s_adapt[k];
    if (a->cooldown || (!s_adaptive.pressure && !a->compact)) return NULL;
    if (rs->tw_mask_x || rs->tw_mask_y || n < 2 || n > 4) {
        adaptive_pin(a);
        return NULL;
    }
    a->coverage |= adaptive_box(u,v,n);
    const unsigned q = ((unsigned)u[0] >> 7 & 1) | ((unsigned)v[0] >> 6 & 2);
    const unsigned shift = (q & 1)*4 + (q >> 1)*32;
    if ((a->coverage & ~(0x0f0f0f0full << shift)) ||
        ((a->stable || a->compact) && q != a->quadrant)) {
        s_adaptive.stats.escapes += a->compact;
        adaptive_pin(a);
        return NULL;
    }
    if (!a->stable && !a->seen) {
        a->quadrant = q;
        a->tile = (p->tpy >> 6)*16 + (p->tpx >> 6) + (q >> 1)*32 + ((q & 1) && p->depth);
        a->version[0] = s_tile_ver[a->tile];
        a->version[1] = s_tile_ver[a->tile+16];
    }
    a->seen = 1;
    if (!adaptive_current(a)) {
        ++s_adaptive.stats.changed;
        adaptive_pin(a);
        return NULL;
    }
    return a->compact ? a : NULL;
}
