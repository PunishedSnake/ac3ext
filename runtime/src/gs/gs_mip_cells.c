/*
 * gs/gs_mip_cells.c - part of the GS backend (included by gs_imgcache.c).
 *
 * One set of smaller levels for all of a terrain page's palettes.
 *
 * A level holds palette indices, chosen from the colours of the palette it
 * will be shown with, so each page and palette pair had a set of its own. A
 * city shows its 8 pages with 125 palettes, 36 of them in one view: at 10.5
 * KB a set they never fitted the 21 texture slots of the 24-bit Z buffer
 * (AC3LOG 22 Dec 2026, mission 8: 122,364 of 126,774 materials drawn without
 * their levels, a build refused every frame).
 *
 * But each part of a page is only ever shown with one palette or two. The
 * map's tile models say which (terrain_prepare_grid, far_terrain.c): the page
 * is divided into cells of 8 x 8 texels, one texel of the last level, and
 * pairs that share no cell go into one layer, each cell worked out with its
 * own palette (mip_cells, gs_mip.h). The city's 125 pairs are 9 layers, the
 * canyon's 53 are 5: three slots, resident for good.
 */
#include <stdlib.h>
int g_mip_shared = 1;                 /* 0 (native_batch +2048): a set for each pair */
#define MPL_MAX 24                    /* layers of a map */
#define MPL_PALS 64                   /* palettes of a layer */
#define MPL_PAIRS 384                 /* page and palette pairs of a map */
#define MPL_TILES 4                   /* VRAM tiles a layer's palettes lie in */
#define MPL_SETTLE 8                  /* frames new colours stand before the levels follow */
typedef struct {
    uint8_t page, npal, ntile, tile[MPL_TILES], made, pending;
    uint16_t clut[MPL_PALS];          /* the PS1's palette words (x / 16 | y << 6) */
    uint8_t cell[1024];               /* each cell's palette */
    uint32_t layout, seen, hash, next, since, frame;
    uint32_t lv_ver, lv_page;         /* what its levels in s_mpl_lv were made from: page and colours, the page */
    uint8_t lv_ok;
    uint16_t waiting; /* uses that fell back while this layer was unpublished */
} MipLayer;
static MipLayer *s_mpl;
static int s_nmpl;
#define MPL_BYTES (8192 + 2048 + 512) /* the three levels of a layer */
static uint8_t *s_mpl_lv;             /* every layer's, kept for the map */
#ifdef AC3_EMOTION_POOL_H
static EpHandle s_layer_owner[MPL_MAX], s_pack_owner[2];
static void *s_layer_store[MPL_MAX], *s_pack_store[2];
#endif
static inline uint8_t *mpl_levels(int li)
{
#ifdef AC3_EMOTION_POOL_H
    if (s_layer_owner[0]) return s_layer_store[li];
#endif
    return s_mpl_lv + li * MPL_BYTES;
}
typedef struct { uint16_t page, clut; uint32_t bits[32]; } MipPair;
static MipPair *s_mpp;                /* while a map is read */
static int s_nmpp;
static struct { uint32_t key; uint8_t layer; } s_mpk[1024];   /* page and palette -> layer (key + 1, 0: empty) */
uint32_t g_mip_layers_made;           /* (cumulative) */
uint32_t g_mip_layers, g_mip_layer_pairs, g_mip_pairs_alone;   /* (of the map; the last: pairs without a layer) */

/* The levels of one layer at a time, a slice of about 1 ms a frame: a page
 * of the city takes 5 (the EE worked one out whole, 4 to 5 ms, in each of
 * the first frames of a mission). Drawn from the page itself until then. */
#define MPL_SLICE 14000
#define MPL_FIRST 56000               /* in a map's first pictures: about 4 ms */
static int s_mpl_first, s_mpl_turn;
static uint16_t s_mp_page[64 * 256] __attribute__((aligned(16)));
/* Shared refresh and unlayered build scratch. All three destinations
 * are disjoint, aligned and in the same order as the resident EE copy. */
static uint8_t s_mp_lv[MPL_BYTES] __attribute__((aligned(16)));
static uint16_t s_mp_pals[MPL_PALS][16], s_mp_order[1024];
static struct { int layer, at, ready; uint32_t ver; } s_mpj;             /* layer + 1, 0: none */
static int s_mpl_waits;                                                  /* frames to wait for a first fog copy */
static uint32_t s_mpl_wait_frame, s_mpl_pumped=~0u;

static inline unsigned mpk_slot(uint32_t key) { return (key * 2654435761u) >> 22; }
static int mpl_find(uint32_t page, uint32_t clut)
{
    if (!s_nmpl) return -1;
    const uint32_t key = (page << 16 | clut) + 1;
    for (unsigned h = mpk_slot(key); s_mpk[h].key; h = (h + 1) & 1023)
        if (s_mpk[h].key == key) return s_mpk[h].layer;
    return -1;
}

/* a map's terrain: begin, every quad of its tile models, end */
void gsb_mip_map_begin(void)
{
#ifdef AC3_TERRAIN_DEMAND_H
    _Static_assert(MPL_MAX == DEMAND_LAYERS, "demand mask must cover shared layers");
    if (demand_enabled()) demand_reset();
    if (ep_mode & EP_COST) memset(s_heat, 0, sizeof s_heat);
#endif
    s_nmpl = 0; s_nmpp = 0;
    s_mpj.ready = 0;
    s_mpj.layer = 0;   /* even a map without layers must release the previous build's scratch */
    s_mpl_wait_frame = s_img_frame - 1;
    free(s_mpl);
#ifdef AC3_EMOTION_POOL_H
    /* texrep_upload copies to the packet. No REF points to these bytes. */
    if (s_layer_owner[0]) ep_group_release(s_layer_owner, MPL_MAX);
    else
#endif
        free(s_mpl_lv);
    s_mpl = NULL; s_mpl_lv = NULL;
    memset(s_mpk, 0, sizeof s_mpk);
    g_mip_layers = g_mip_layer_pairs = g_mip_pairs_alone = 0;
#ifdef AC3_EMOTION_POOL_H
    if (!s_mpp && (ep_mode & EP_POOL)) {
        const uint32_t bytes[] = { MPL_PAIRS * sizeof *s_mpp, MPL_MAX * 32 * sizeof(uint32_t) };
        if (ep_group(s_pack_owner, s_pack_store, bytes, 2, EP_WORK)) s_mpp = s_pack_store[0];
    }
#endif
    if (!s_mpp) s_mpp = malloc(MPL_PAIRS * sizeof *s_mpp);
}
/* uv0, uv1: the words with the palette and the page over them; uv2: two corners */
void gsb_mip_map_quad(uint32_t uv0, uint32_t uv1, uint32_t uv2)
{
    if (!s_mpp || (uv1 & (0x01800000u | TILE_PAGE << 16))) return;      /* (4-bit pages; ours bring their levels) */
    const uint16_t page = (uint16_t)((uv1 >> 16) & 31), clut = (uint16_t)((uv0 >> 16) & 0x7FFF);
    static int last;
    int i = last;
    if (i >= s_nmpp || s_mpp[i].page != page || s_mpp[i].clut != clut) {
        for (i = 0; i < s_nmpp && (s_mpp[i].page != page || s_mpp[i].clut != clut); i++) { }
        if (i == MPL_PAIRS) { ++g_mip_pairs_alone; return; }
        if (i == s_nmpp) {
            memset(&s_mpp[s_nmpp++], 0, sizeof *s_mpp);
            s_mpp[i].page = page; s_mpp[i].clut = clut;
        }
        last = i;
    }
    const uint32_t uv[4] = { uv0 & 0xFFFF, uv1 & 0xFFFF, uv2 & 0xFFFF, uv2 >> 16 };
    uint32_t u0 = 255, u1 = 0, v0 = 255, v1 = 0;
    for (int k = 0; k < 4; k++) {
        const uint32_t u = uv[k] & 255, v = uv[k] >> 8;
        if (u < u0) u0 = u;
        if (u > u1) u1 = u;
        if (v < v0) v0 = v;
        if (v > v1) v1 = v;
    }
    const uint32_t row = (u1 >> 3 == 31 ? ~0u : (1u << ((u1 >> 3) + 1)) - 1u) & ~((1u << (u0 >> 3)) - 1u);
    for (uint32_t y = v0 >> 3; y <= v1 >> 3; y++) s_mpp[i].bits[y] |= row;
}
static int mpl_takes(const MipLayer *l, const uint32_t (*held)[32], int li, const MipPair *p, int tile)
{
    if (l->page != p->page || l->npal == MPL_PALS) return 0;
    for (int y = 0; y < 32; y++) if (held[li][y] & p->bits[y]) return 0;
    for (int t = 0; t < l->ntile; t++) if (l->tile[t] == tile) return 1;
    return l->ntile < MPL_TILES;
}
void gsb_mip_map_end(void)
{
    if (!s_mpp) return;
    s_mpl = malloc(MPL_MAX * sizeof *s_mpl);
    uint32_t (*held)[32] =
#ifdef AC3_EMOTION_POOL_H
        s_pack_owner[0] ? s_pack_store[1] :
#endif
        malloc(MPL_MAX * sizeof *held);
    if (s_mpl && held) {
        /* the pairs with most cells first: the small ones fill in after */
        static uint16_t order[MPL_PAIRS], cells[MPL_PAIRS];
        for (int i = 0; i < s_nmpp; i++) {
            int n = 0;
            for (int y = 0; y < 32; y++) n += __builtin_popcount(s_mpp[i].bits[y]);
            int j = i;
            for (; j > 0 && cells[j - 1] < n; j--) { cells[j] = cells[j - 1]; order[j] = order[j - 1]; }
            cells[j] = (uint16_t)n; order[j] = (uint16_t)i;
        }
        for (int o = 0; o < s_nmpp; o++) {
            const MipPair *p = &s_mpp[order[o]];
            const int tile = (p->clut >> 12 & 7) * 16 + ((p->clut & 63) >> 2);
            int li = 0;
            while (li < s_nmpl && !mpl_takes(&s_mpl[li], (const uint32_t (*)[32])held, li, p, tile)) li++;
            if (li == MPL_MAX) { ++g_mip_pairs_alone; continue; }
            MipLayer *l = &s_mpl[li];
            if (li == s_nmpl) {
                ++s_nmpl;
                memset(l, 0, sizeof *l);      /* (cells nothing shows: the first palette) */
                memset(held[li], 0, sizeof held[li]);
                l->page = (uint8_t)p->page;
                l->frame = ~0u;
            }
            int t = 0;
            while (t < l->ntile && l->tile[t] != tile) t++;
            if (t == l->ntile) l->tile[l->ntile++] = (uint8_t)tile;
            for (int k = 0; k < 1024; k++)
                if (p->bits[k >> 5] >> (k & 31) & 1) l->cell[k] = l->npal;
            for (int y = 0; y < 32; y++) held[li][y] |= p->bits[y];
            l->clut[l->npal++] = p->clut;
            const uint32_t key = ((uint32_t)p->page << 16 | p->clut) + 1;
            unsigned h = mpk_slot(key);
            while (s_mpk[h].key) h = (h + 1) & 1023;
            s_mpk[h].key = key; s_mpk[h].layer = (uint8_t)li;
            ++g_mip_layer_pairs;
        }
        /* A grid revision can reassign cells without changing the page
         * or palette bytes. Include ownership once, outside the draw loop. */
        for (int i = 0; i < s_nmpl; ++i) {
            uint32_t seed = 2166136261u;
            for (int k = 0; k < 1024; ++k) seed = (seed ^ s_mpl[i].cell[k]) * 16777619u;
            s_mpl[i].layout = seed;
        }
    }
    /* Retire the packing workspaces before requesting the largest block. */
#ifdef AC3_EMOTION_POOL_H
    if (s_pack_owner[0]) ep_group_release(s_pack_owner, 2);
    else
#endif
    {
        free(held);
        free(s_mpp);
    }
    s_mpp = NULL;
    if (s_nmpl) {
        MipLayer *fit = realloc(s_mpl, (size_t)s_nmpl * sizeof *s_mpl);
        if (fit) s_mpl = fit;
#ifdef AC3_EMOTION_POOL_H
        if (ep_mode & EP_POOL) {
            uint32_t sizes[MPL_MAX];
            for (int i = 0; i < s_nmpl; ++i) sizes[i] = MPL_BYTES;
            if (ep_group(s_layer_owner, s_layer_store, sizes, s_nmpl, EP_MIP))
                s_mpl_lv = s_layer_store[0];
        } else
#endif
            s_mpl_lv = malloc((size_t)s_nmpl * MPL_BYTES);
    }
    if (!s_mpl_lv) {
        /* No memory or no shared pairs. On-demand builds use the same
         * scratch, so leave no pending work or misleading layer counts. */
        free(s_mpl); s_mpl = NULL;
        s_nmpl = 0;
        g_mip_pairs_alone += g_mip_layer_pairs;
        g_mip_layer_pairs = 0;
    }
    g_mip_layers = (uint32_t)s_nmpl;
    s_mpl_waits = 2; s_mpl_turn = 0; s_mpl_first = 60;
}

/* where a palette's own colours are: the fog bands are copied over rows
 * 256..319 from the nearest band's (mip_palette_y), before and after the
 * first copy of a frame alike */
static int s_fog_recent;
static inline int mpl_row(int cx, int cy)
{
    return g_stable_mip_palette && s_fog_recent && cx == 320 && cy >= 256 && cy < 320 ? cy + 128 : cy;
}
/* a map's first frames: the nearest band's rows are known once the walk has
 * copied a band. Levels made before that would be made twice */
static int mpl_early(const MipLayer *l)
{
    if (s_fog_recent || !g_stable_mip_palette || (!s_mpl_waits && s_mpl_wait_frame != s_img_frame)) return 0;
    int t = 0;
    while (t < l->ntile && l->tile[t] != 69) t++;
    if (t == l->ntile) return 0;
    if (s_mpl_wait_frame != s_img_frame) { s_mpl_wait_frame = s_img_frame; --s_mpl_waits; }
    return 1;
}
static void mpl_colours(const MipLayer *l, uint16_t (*pals)[16])
{
    for (int p = 0; p < l->npal; p++) {
        const int cx = (l->clut[p] & 63) * 16;
        vram_read(cx, mpl_row(cx, l->clut[p] >> 6), 16, 1, pals[p], 16);
    }
}
/* the version of the layer's colours, looked at once a frame. Lights that
 * blink change a palette at every frame (palette_animate): the levels
 * follow only new colours that stay */
static uint32_t mpl_version(MipLayer *l)
{
    if (l->frame == s_img_frame) return l->hash;
    l->frame = s_img_frame;
    uint32_t v = s_fog_recent ? 0x80000000u : 0;
    for (int t = 0; t < l->ntile; t++) {
        const int tile = l->tile[t];
        v += s_tile_ver[tile == 69 && g_stable_mip_palette && s_fog_recent ? 101 : tile];
    }
    if (!l->made || v != l->seen) {
        static uint16_t pals[MPL_PALS][16];
        mpl_colours(l, pals);
        uint32_t h = l->layout;
        for (int p = 0; p < l->npal; p++) for (int i = 0; i < 16; i++) h = (h ^ pals[p][i]) * 16777619u;
        l->seen = v;
        if (!l->made) { l->made = 1; l->hash = h; }
        else if (h == l->hash) l->pending = 0;
        else if (!l->pending || h != l->next) { l->pending = 1; l->next = h; l->since = s_img_frame; }
    }
    if (l->pending && s_img_frame - l->since >= MPL_SETTLE) { l->pending = 0; l->hash = l->next; }
    return l->hash;
}

/* Some of the work on layer li's levels (version ver), up to
 * budget; what is left of it. s_mpj.at 1024: they are done. */
static int mpl_work(const MipLayer *l, int li, int tpx, int tpy, uint32_t ver, int budget)
{
    if (s_mpj.layer != li + 1 || s_mpj.ver != ver) {
        vram_prefetch(tpx, tpy, 64, 256);
        vram_read(tpx, tpy, 64, 256, s_mp_page, 64);
        mpl_colours(l, s_mp_pals);
        mip_cells_order(l->cell, s_mp_order);
        s_mpj.layer = li + 1; s_mpj.ver = ver; s_mpj.at = 0;
    }
    const uint32_t misses = s_mip4_misses;
    const int at = s_mpj.at;
    /* First publication has no readers. Write straight to its allocated
     * store. Refreshes still stage until the last cell so an animated
     * palette cannot expose a mixture of generations. */
    uint8_t *first = l->lv_ok ? s_mp_lv : mpl_levels(li);
    uint8_t *rest = first + 8192;
    s_mpj.at = mip_cells_run((const uint8_t *)s_mp_page, l->cell, (const uint16_t (*)[16])s_mp_pals, s_mp_order,
                             at, budget, first, rest, rest + 2048);
    return budget - 21 * (s_mpj.at - at) - 8 * (int)(s_mip4_misses - misses);
}
#ifdef AC3_CLOCK_H
/* AA. A VIF gate can end before any layer is staged. Also use a
 * field wait that already exists after FINISH. Never start a new page,
 * reset a palette, issue GS work, allocate or publish from either wait.
 * Deadline checks use unsigned COP0 deltas across counter wrap. */
static inline int mpl_wait_open(const volatile uint32_t *field, uint32_t expected)
{
    return field ? *field==expected : s_flip_pending;
}

static void mpl_slice(uint32_t start, const volatile uint32_t *field, uint32_t expected)
{
    if (!s_mpj.ready || !s_mpj.layer || s_mpj.layer>s_nmpl || ep_stats.pressure ||
        ep_stats.job_over || ep_stats.job_crossed || !mpl_wait_open(field,expected)) return;
    const int li=s_mpj.layer-1;
    MipLayer *l=&s_mpl[li];
    if (l->lv_ok || s_mpj.at>=1024) return;
    uint8_t *dst=mpl_levels(li);
    const int begin=s_mpj.at;
    /* At most one four-cell slice at VIF retirement. At a real field
     * wait, reuse up to 320 us in independently timed four-cell slices. */
    /* Charge time already spent entering the wait. Reserve the tail for
     * returning to the caller, even when the previous slice ran long. */
    const uint32_t allowance=ep_stats.job_peak>8847u ? ep_stats.job_peak : 8847u;
    const int slices=field ? 16 : 1;
    for (int i=0; i<slices && s_mpj.at<1024; ++i) {
        const uint32_t t=i ? prof_now() : start;
        if (t-start>=94371u-allowance) break; /* 320 us including the final slice */
        const int at=s_mpj.at;
        for (; s_mpj.at<1024 && s_mpj.at-at<4; ) {
            if (!mpl_wait_open(field,expected) || prof_now()-t>=8847u) break;
            const unsigned p=l->cell[s_mp_order[s_mpj.at]];
            if (!s_mip4_valid || memcmp(s_mip4_pal,s_mp_pals[p],sizeof s_mip4_pal)) {
                ++ep_stats.job_palette;
                break;
            }
            s_mpj.at=mip_cells_run((const uint8_t *)s_mp_page,l->cell,
                         (const uint16_t (*)[16])s_mp_pals,s_mp_order,s_mpj.at,1,dst,dst+8192,dst+10240);
        }
        if (s_mpj.at==at) break;
        const uint32_t spent=prof_now()-t;
        if (spent>ep_stats.job_peak) ep_stats.job_peak=spent;
        if (spent>14745u) ++ep_stats.job_over;
        if (!mpl_wait_open(field,expected)) ++ep_stats.job_crossed;
        if (ep_stats.job_over || ep_stats.job_crossed || s_mpj.at-at<4) break;
    }
    s_mpj.ready=0;
    if (begin==s_mpj.at) return;
    ++ep_stats.jobs;
    if (field) ++ep_stats.job_paced;
    ep_stats.job_cells+=s_mpj.at-begin;
}
static inline void mpl_idle(uint32_t start) { mpl_slice(start,NULL,0); }
#endif

#ifdef AC3_TERRAIN_DEMAND_H
/* A partial layer always goes first. For the remaining first builds,
 * prefer actual unsatisfied draws over binary visibility. Break ties in
 * round-robin order and retain the same aggregate foreground budget. */
static void mpl_vote(MipLayer *l)
{
    if (l && !l->lv_ok && l->waiting<65535 && (ep_stats.policy & EP_JOBS) &&
        (ep_stats.stages & EP_PRIORITY)) ++l->waiting;
}
/* Count real misses first. Today's batch beats history. The six-picture
 * persistence signal only breaks ties and never initiates a readback. */
static inline unsigned mpl_score(unsigned li, uint32_t forecast)
{
    const MipLayer *l=&s_mpl[li];
    if (l->lv_ok) return 0;
    return l->waiting*8u + (((s_demand.requests>>li)&1u)<<2)
         + (((s_demand.previous>>li)&1u)<<1) + ((forecast>>li)&1u);
}
static void mpl_order(uint8_t *order, int turn)
{
    const uint32_t forecast=(ep_mode & EP_FORECAST) && s_demand.filled>=6 ?
        s_demand.history[(s_demand.at-6u)&15u] : 0;
    const int first=s_mpj.layer!=0;
    for (int k=0; k<s_nmpl; ++k) {
        const int li=(turn+k)%s_nmpl;
        const unsigned score=mpl_score(li,forecast);
        int j=k;
        while (j>first && score) {
            const int a=order[j-1];
            if (mpl_score(a,forecast)>=score) break;
            order[j]=order[j-1]; --j;
        }
        order[j]=(uint8_t)li;
    }
    if (!first && order[0]!=turn && (forecast & (1u<<order[0])) &&
        mpl_score(order[0],0)==mpl_score(turn,0)) ++ep_stats.predicted_first;
}
#endif

/* Once a frame, whether anything asks for them or not: the next layers
 * whose levels are not those of the page and colours as they are. Asked for
 * by the draws, one build a frame between all of them and each a frame's
 * consent after the other, a mission's first ten seconds went without
 * (AC3LOG 22 Dec 2026, mission 32: 28,298 of 31,093 materials), and each
 * chain the texture slots gave up later took half a second to come back:
 * the ground's texture changed between near and far. Now they are worked out
 * within a second of the first picture (MPL_FIRST) and stay in RAM. */
static void mpl_pump(void)
{
    if (s_mpl_pumped == s_img_frame || !s_nmpl) return;
    s_mpl_pumped = s_img_frame;
#ifdef AC3_CLOCK_H
    if (s_mpj.ready) ++ep_stats.job_missed;
#endif
    s_mpj.ready = 0; /* readbacks during setup must never run the old job */
    int left = MPL_SLICE;
    if (s_mpl_first) { --s_mpl_first; left = MPL_FIRST; }
    int turn = s_mpj.layer ? s_mpj.layer - 1 : s_mpl_turn;
#ifdef AC3_TERRAIN_DEMAND_H
    uint8_t order[MPL_MAX];
    const int rank=(ep_stats.policy & EP_JOBS) && (ep_stats.stages & EP_PRIORITY) &&
                   s_mpl_first && !demand_pressure();
    if (rank) {
        mpl_order(order,turn);
        if (order[0]!=turn) ++ep_stats.priority;
    } else if ((ep_stats.stages & EP_PRIORITY) && !s_mpj.layer && s_mpl_first && !demand_pressure()) {
        const uint32_t hot = s_demand.previous | s_demand.requests;
        for (int k = 0; k < s_nmpl; ++k) {
            const int li = (turn + k) % s_nmpl;
            if ((hot & (1u << li)) && !s_mpl[li].lv_ok) {
                if (turn != li) ++ep_stats.priority;
                turn = li;
                break;
            }
        }
    }
#endif
    for (int k = 0; k < s_nmpl && left > 0; k++) {
        int li = (turn + k) % s_nmpl;
#ifdef AC3_TERRAIN_DEMAND_H
        if (rank) li=order[k];
#endif
        MipLayer *l = &s_mpl[li];
        if (mpl_early(l)) continue;
        const int tpx = (l->page & 15) * 64, tpy = (l->page >> 4) * 256;
        const uint32_t page = page_version(tpx, tpy, 0), ver = page ^ mpl_version(l);
        if (l->lv_ok && l->lv_ver == ver) {
            if (s_mpj.layer == li + 1) s_mpj.layer = 0;
            continue;
        }
        if (s_mpj.layer == li + 1 && s_mpj.ver != ver) {   /* (a page that keeps changing gives way) */
            s_mpj.layer = 0;
#ifdef AC3_CLOCK_H
            ++ep_stats.job_cancelled;
#endif
            s_mpl_turn = (li + 1) % s_nmpl;
            continue;
        }
        left = mpl_work(l, li, tpx, tpy, ver, left);
        if (s_mpj.at < 1024) {
#ifdef AC3_CLOCK_H
            if (!l->lv_ok && (ep_stats.stages & EP_CLOCK) && (ep_stats.policy & EP_JOBS)) {
                s_mpj.ready=1;
                ++ep_stats.job_ready;
            }
#endif
            break;
        }
#ifdef AC3_TERRAIN_DEMAND_H
        if (rank && l->waiting) ++ep_stats.job_voted;
#endif
        l->waiting=0;
        if (l->lv_ok) memcpy(mpl_levels(li), s_mp_lv, MPL_BYTES);
        l->lv_ok = 1; l->lv_ver = ver; l->lv_page = page;
        s_mpj.layer = 0;
#ifdef AC3_EMOTION_POOL_H
        if ((ep_stats.stages & EP_TRACE) && (ep_stats.policy & EP_EQUAL)) {
            for (int j=0; j<s_nmpl; ++j) {
                if (j==li || !s_mpl[j].lv_ok || s_mpl[j].page!=l->page || s_mpl[j].lv_page!=page) continue;
                ++ep_stats.equal_checks;
                if (!memcmp(mpl_levels(j),mpl_levels(li),MPL_BYTES)) {
                    ++ep_stats.equal_matches;
                    ep_stats.equal_bytes += MPL_BYTES;
                    break;
                }
            }
        }
#endif
        ++g_mip_layers_made;
    }
}
