/* Shared GS arena for terrain mip chains and optional Hybrid quadrants.
 * Full pages keep their normal slot lifetime. A borrowed slot has tpx=-2,
 * with one-based record owners at GS block granularity. Page reuse retires
 * the records via imgc_slot_drop before any overlapping transfer. */
#include <stdlib.h>
int g_gs_imgcache = CACHE_PAGES;   /* setting, latched in imgc_layout */
static int s_img_on = -1;  /* the setting the layout was made for */
static uint32_t s_img_frame;
static uint32_t s_imgc_epoch = 1;   /* bumped whenever an image goes (page_mips' frame memo) */

#define IMGC_N 512   /* (record numbers + 1 in 16 bits: the owner map, the mip chains) */
typedef struct {
    int16_t x, y, w, h;          /* the VRAM rectangle (cut to its page, widened to whole transfers) */
    int8_t depth, valid;
    uint8_t order, tbw;
    uint16_t gen;
    int32_t off;                 /* its first block (from TEXC_BLOCK0) */
    uint32_t ver, used;
    uint32_t frame;              /* mip levels: the frame they were last drawn with (imgc_kept) */
#if defined(AC3_TEST_SCRIPT) && !defined(AC3_NO_MIP_CHECK)
    uint32_t made_page, made_pal, made_lv;   /* (test builds: hashes of the page, palette and level made from) */
#endif
} ImgEnt;
static ImgEnt s_imgc[IMGC_N];
/* One-based links. A bucket contains all levels for a page and palette. */
static uint16_t s_mip_head[128], s_mip_next[IMGC_N];
static inline unsigned mip_bucket(int x, int y, int k)
{
    return ((uint32_t)((x >> 6) | (y >> 8) << 4 | (uint32_t)k << 5) * 2654435761u) >> 25;   /* (k below 0: a layer) */
}
static inline void mip_link(int i)
{
    ImgEnt *g = &s_imgc[i];
    unsigned b = mip_bucket(g->x, g->y, g->h);
    s_mip_next[i] = s_mip_head[b];
    s_mip_head[b] = (uint16_t)(i + 1);
}
static uint16_t s_img_owner[TEXC_SLOTS_MAX * TEXC_SLOT_BLKS];   /* entry + 1 per block, 0 free */
static inline void owner_fill(int off, int n, int value)
{
    for (int b = 0; b < n; b++) s_img_owner[off + b] = (uint16_t)value;
}
static void imgc_layout(void)
{
    s_hybrid = g_gs_imgcache == CACHE_HYBRID || g_gs_imgcache == CACHE_HYBRID_OLD;
    if (s_hybrid) adaptive_reset();
    s_img_on = g_gs_imgcache;
}

/* A miss is only valid for the exact page and palette generations.
 * An animated CLUT can change back to a resident chain within a frame.
 * Demand is a hint only, never a texture handle or a grant to evict. */
int g_texture_recovery;
typedef struct { uint32_t frame, epoch, key, votes, versions[5]; } MipWait;
static uint32_t s_popular, s_prefer, s_votes;
static int s_preferred;

static void mip_demand_frame(void)
{
    s_preferred = s_votes > 1;
    s_prefer = s_popular;
    s_votes = 0;
}

static int mip_waiting(const MipWait *w, uint32_t key, const uint32_t *versions)
{
    return w->votes && w->frame == s_img_frame && w->epoch == s_imgc_epoch &&
           w->key == key && !memcmp(w->versions, versions, sizeof w->versions);
}

static void mip_wait(MipWait *w, uint32_t key, const uint32_t *versions, int rank)
{
    if (!mip_waiting(w, key, versions)) {
        w->frame = s_img_frame;
        w->epoch = s_imgc_epoch;
        w->key = key;
        memcpy(w->versions, versions, sizeof w->versions);
        w->votes = 0;
    }
    ++w->votes;
    if (rank && w->votes > s_votes) {
        s_votes = w->votes;
        s_popular = key;
    }
}

static void imgc_reset(void)
{
    s_votes = s_preferred = 0;
    memset(s_mip_head, 0, sizeof s_mip_head);
    for (int i = 0; i < IMGC_N; i++) { s_imgc[i].valid = 0; s_imgc[i].gen++; }
    s_imgc_epoch++;
    memset(s_img_owner, 0, sizeof s_img_owner);
}

/* why the next mip records go (hw_stats.mip_free): set around each freeing
 * path, MF_OTHER otherwise */
enum { MF_LANE, MF_PAGE, MF_IMAGE, MF_OTHER, MF_STALE };
static int s_mip_free_why = MF_OTHER;
static inline void imgc_free(ImgEnt *g)
{
    if (g->valid && g->frame == s_img_frame) world_spoilt(SPOILT_SLOT);
#ifdef AC3_NATIVE_PS2
    if (g->valid && g->depth == 8) ++hw_stats.mip_free[s_mip_free_why];
#endif
    if (g->valid && g->depth == 8) {
        const int i = (int)(g - s_imgc);
        uint16_t *link = &s_mip_head[mip_bucket(g->x, g->y, g->h)];
        while (*link && *link != i + 1) link = &s_mip_next[*link - 1];
        if (*link) *link = s_mip_next[i];
    }
    s_imgc_epoch++;
    owner_fill(g->off, 1 << g->order, 0);
    g->valid = 0;
    s_page_epoch++;
    g->gen++;
}

/* the page cache takes slot back: its images go */
static void imgc_slot_drop(int slot)
{
    const int o = slot * TEXC_SLOT_BLKS;
    s_mip_free_why = MF_PAGE;   /* (the page cache's LRU wants the slot) */
    for (int b = 0; b < TEXC_SLOT_BLKS; b++) {
        const int e = s_img_owner[o + b];
        if (e) imgc_free(&s_imgc[e - 1]);
    }
    s_mip_free_why = MF_OTHER;
    s_slots[slot].valid = 0;
    s_page_epoch++;
}

/* sky_copy_strips switches the live CLUT at (320,256) between
 * sixteen bands. Only use the nearest source after observing the map's
 * strip copies this field. Other palettes retain their own coordinates. */
static int s_fog_strips;
static int s_fog_recent;   /* (frames since one: gs_mip_cells.c) */
int g_stable_mip_palette = 1;
void gsb_note_fog_copy(int sx, int sy, int dx, int dy, int w, int h)
{
    if (dx != 320 || dy != 256 || w != 16) return;
    s_fog_strips = (h == 64 && (sy == 384 || sy == 448) && sx >= 320 && sx <= 368 && !(sx & 15))
                || (h == 16 && (sy == 240 || sy == 496) && sx < 256 && !(sx & 63));
    if (s_fog_strips) s_fog_recent = 3;
}

static int mip_palette_y(int cx, int cy)
{
    return g_stable_mip_palette && s_fog_strips && cx == 320 && cy >= 256 && cy < 320
        ? cy + 128 : cy;
}

/* The regular build reports at the flight heartbeat. Scripted runs also
 * verify the source addresses, on their existing 300-picture cadence. */
void gsb_report_cache(void)
{
    if (!s_hybrid) return;
    rt_log("adaptive: evictions %u candidates %u loads %u bytes %u hits %u escapes %u busy %u changed %u"
#ifdef AC3_TEST_SCRIPT
           " checked %u bad %u\n",
#else
           " verification off\n",
#endif
           s_adaptive.stats.evictions, s_adaptive.stats.eligible, s_adaptive.stats.loads, s_adaptive.stats.bytes,
           s_adaptive.stats.hits, s_adaptive.stats.escapes, s_adaptive.stats.busy, s_adaptive.stats.changed
#ifdef AC3_TEST_SCRIPT
           , s_adaptive.stats.checked, s_adaptive.stats.bad
#endif
    );
    memset(&s_adaptive.stats, 0, sizeof s_adaptive.stats);
}

/* at a frame's start (gs_display.c) */
static void imgc_frame(void)
{
    s_img_frame++;
    mip_demand_frame();
    s_fog_strips = 0;
    if (s_fog_recent) --s_fog_recent;
#ifdef AC3_NATIVE_PS2
    void texpack_end_burst(void);
    texpack_end_burst();
#endif
    if (s_img_on != g_gs_imgcache) texcache_reset();   /* (the setting changed) */
    if (s_hybrid) adaptive_frame();
#ifdef AC3_TEST_SCRIPT
    if (!(s_img_frame % 300)) gsb_report_cache();
#endif
}

static inline int imgc_per(int depth) { return depth == 0 ? 4 : depth == 1 ? 2 : 1; }   /* texels per VRAM pixel */

/* A VU material may already name this mip level. Protect both its
 * blocks and its image record until the whole batch has been resolved.
 * Free space in the same slot is still usable. */
static inline int imgc_pinned(const ImgEnt *g)
{
    return g->depth == 8 && ((pinned_slots >> (g->off / TEXC_SLOT_BLKS)) & 1);
}
/* Terrain page mip levels drawn with in this or the last two frames stay
 * while anything else can go: the terrain asks for the same few dozen
 * page and palette pairs every frame, and the one LRU over pages, images
 * and levels, a little over capacity at the longer view distances, evicted
 * exactly the levels the next frame needed (built again ~3 times a frame).
 * Which records stay changes nothing drawn. g_mip_keep 0: the old LRU. */
int g_mip_keep = 1;
static int s_keep_pass;          /* (1 while choosing with the levels kept) */
static inline int imgc_kept(const ImgEnt *g)
{
    return s_keep_pass && g->depth == 8 && g->frame + 2 >= s_img_frame;
}

static int imgc_record(void)
{
    for (s_keep_pass = g_mip_keep; s_keep_pass >= 0; --s_keep_pass) {
        int best = -1;
        uint32_t age = ~0u;
        for (int i = 0; i < IMGC_N; ++i) {
            const ImgEnt *g = &s_imgc[i];
            if (!g->valid) { s_keep_pass = 0; return i; }
            if (g->used < age && !imgc_pinned(g) && !imgc_kept(g)) { age = g->used; best = i; }
        }
        if (best >= 0) {
#ifdef AC3_NATIVE_PS2
            if (!s_keep_pass && g_mip_keep) ++hw_stats.mip_kept_lost;
#endif
            s_keep_pass = 0;
            return best;
        }
    }
    s_keep_pass = 0;
    return -1;
}

/* the run of 2^order blocks (order <= 7: within a slot) to load into: a
 * free one in the slots held; else the older of (a) the held run whose
 * newest use is oldest and (b) the page-cache slot used least recently,
 * which is taken (its page goes); whatever the run overlaps goes */
static int imgc_alloc_pass(int order)
{
    const int size = 1 << order, per_slot = TEXC_SLOT_BLKS / size;
    int best = -1;
    uint32_t best_age = ~0u;
    for (int sl = 0; sl < TEXC_SLOTS; sl++) {
        if (!s_slots[sl].valid || s_slots[sl].tpx != -2) continue;
        for (int r = 0; r < per_slot; r++) {
            const int o = sl * TEXC_SLOT_BLKS + r * size;
            uint32_t age = 0;
            int last = 0;
            for (int b = 0; b < size; b++) {
                const int e = s_img_owner[o + b];
                if (e && e != last) {
                    const ImgEnt *g = &s_imgc[e - 1];
                    if (imgc_pinned(g) || imgc_kept(g)) { age = ~0u; break; }
                    last = e;
                    if (g->used > age) age = g->used;
                }
            }
            if (!age) return o;
            if (age < best_age) { best_age = age; best = o; }
        }
    }
    /* a page-cache slot older than that (free: age 0) */
    int conv = -1;
    uint32_t conv_age = best_age;
    for (int sl = 0; sl < TEXC_SLOTS; sl++) {
        const TexSlot *q = &s_slots[sl];
        if (q->valid && q->tpx == -2) continue;
        if ((pinned_slots >> sl) & 1) continue;
        const uint32_t age = !q->valid ? 0 : s_slots[q->tpx == -1 ? q->head : sl].used;
        if (age < conv_age || (age == 0 && conv < 0)) { conv_age = age; conv = sl; if (!age) break; }
    }
    if (conv >= 0) {
        const TexSlot *q = &s_slots[conv];
        if (q->valid) {                             /* (its page goes, whole) */
            const int h = q->tpx == -1 ? q->head : conv;
            for (int d = h; d < h + slot_span(s_slots[h].depth) && d < TEXC_SLOTS; d++) {
                s_slots[d].valid = 0;
                s_page_epoch++;
                for (int m = 0; m < TMEMO_N; m++)
                    if (s_tmemos[m].valid && s_tmemos[m].slot == d) s_tmemos[m].valid = 0;
            }
        }
        TexSlot *t = &s_slots[conv];
        memset(t, 0, sizeof *t);
        t->valid = 1; t->tpx = t->tpy = -2; t->head = conv; t->used = ++s_use_clock;
        owner_fill(conv * TEXC_SLOT_BLKS, TEXC_SLOT_BLKS, 0);
        return conv * TEXC_SLOT_BLKS;
    }
    if (best < 0) return -1;
    s_mip_free_why = MF_IMAGE;
    for (int b = 0; b < size; b++) {
        const int e = s_img_owner[best + b];
        if (e) imgc_free(&s_imgc[e - 1]);
    }
    s_mip_free_why = MF_OTHER;
    return best;
}
/* first with the recent mip levels kept (imgc_kept), then without */
static int imgc_alloc(int order)
{
    int off = -1;
    for (s_keep_pass = g_mip_keep; s_keep_pass >= 0 && off < 0; --s_keep_pass) {
        off = imgc_alloc_pass(order);
#ifdef AC3_NATIVE_PS2
        if (off >= 0 && !s_keep_pass && g_mip_keep) ++hw_stats.mip_kept_lost;
#endif
    }
    s_keep_pass = 0;
    return off;
}

/* Three complete PSMT4 chains in one 128-block slot. Group by size
 * for alignment. All three regions are claimed as one transaction.
 * Never displace a live base page or recently sampled chain to add
 * optional levels. Whole-slot page reclamation still uses imgc_slot_drop. */
int g_mip_lanes = 1;
/* Stable lanes (native_batch +64 off): mips are optional, base pages are
 * not. Converting a page merely not drawn *yet* this frame (a model page
 * drawn after the terrain) made the page cache reload it later in the
 * frame (GS-resident tiles: target readbacks), its LRU then dropped a mip
 * slot, the next frame built a chain again: one build every frame. And a
 * lane idle for 3 frames went to the next pair: a pair seen every few
 * frames (a turn, a palette flash) lost its levels and built them again.
 * Only a page idle for MIP_IDLE_FRAMES whole frames becomes lanes now, and
 * only a lane idle that long changes pair; with no room the pair stays
 * without levels, the same way each frame, until one is. */
int g_mip_stable = 1;
#define MIP_IDLE_FRAMES 8
static int mip_lane(int off[3])
{
    int vacant = -1, cold = -1, stale = -1;
    uint32_t oldest = 0;
    const uint32_t idle_before = g_mip_stable ? clock_frames_ago(MIP_IDLE_FRAMES) : s_clut_frame;
    const uint32_t cold_after = g_mip_stable ? MIP_IDLE_FRAMES : 2;
    for (int sl = TEXC_SLOTS - 1; sl >= 0; --sl) {
        if ((pinned_slots >> sl) & 1) continue;
        const TexSlot *s = &s_slots[sl];
        if (!s->valid) { if (vacant < 0) vacant = sl; continue; }
        /* A full menu cache may leave no empty slot at mission entry.
         * Reclaim only a single page idle since before this frame. */
        if (s->tpx >= 0 && !s->depth && s->used < idle_before &&
            (stale < 0 || s->used < s_slots[stale].used)) stale = sl;
        if (s->tpx != -2) continue;
        for (int j = 0; j < 3; ++j) {
            const int base = sl * TEXC_SLOT_BLKS;
            const int pos[] = { base + j*32, base + 96 + j*8, base + 120 + j*2 };
            uint32_t age = ~0u;
            for (int k = 0; k < 3 && age; ++k) {
                for (int b = 0; b < (32 >> (2*k)); ++b) {
                    const int id = s_img_owner[pos[k]+b];
                    if (!id) continue;
                    const ImgEnt *g = &s_imgc[id-1];
                    if (g->depth != 8) { age = 0; break; }
                    const uint32_t a = s_img_frame - g->frame;
                    if (a < age) age = a;
                }
            }
            if (age > cold_after && age > oldest) {
                cold = sl * 3 + j; oldest = age;
                if (age == ~0u) goto found;
            }
        }
    }
found:
    if (vacant < 0 && cold < 0) {
        vacant = stale;
#ifdef AC3_NATIVE_PS2
        if (stale >= 0) ++hw_stats.mip_conv_pages;   /* (a base page idle this frame becomes three lanes) */
#endif
    }
    if (vacant >= 0 && oldest != ~0u) {
        TexSlot *s = &s_slots[vacant];
        s_page_epoch++;
        for (int m = 0; m < TMEMO_N; ++m)
            if (s_tmemos[m].slot == vacant) s_tmemos[m].valid = 0;
        memset(s, 0, sizeof *s);
        s->valid = 1; s->tpx = s->tpy = -2; s->head = vacant;
        owner_fill(vacant * TEXC_SLOT_BLKS, TEXC_SLOT_BLKS, 0);
        cold = vacant * 3;
    }
    if (cold < 0) return 0;
    const int base = (cold / 3) * TEXC_SLOT_BLKS, j = cold % 3;
    off[0] = base + j*32; off[1] = base + 96 + j*8; off[2] = base + 120 + j*2;
    s_mip_free_why = MF_LANE;
    for (int k = 0; k < 3; ++k)
        for (int b = 0; b < (32 >> (2*k)); ++b) {
            const int id = s_img_owner[off[k]+b];
            if (id) imgc_free(&s_imgc[id-1]);
        }
    s_mip_free_why = MF_OTHER;
    return 1;
}

/* A busy city can request more palette variants than fit in GS memory.
 * Charge even failed reservations. Hits stay available after the budget
 * runs out and the VU material already has a valid base texture on miss. */
static int pmip_admit(void)
{
    static uint32_t last;
    static int started;
    if (started && last == s_img_frame) return 0;
    started = 1;
    last = s_img_frame;
    return 1;
}

static void imgc_upload(const ImgEnt *g)
{
    const int psm = g->depth == 0 ? GS_PSM_4 : g->depth == 1 ? GS_PSM_8 : GS_PSM_16;
    const int blk = TEXC_BLOCK0 + g->off, row_bytes = g->w * 2, tw = g->w * imgc_per(g->depth);
    const int rows = 16384 / row_bytes < g->h ? 16384 / row_bytes & ~1 : g->h;
    for (int y = 0; y < g->h; y += rows) {
        const int n = y + rows <= g->h ? rows : g->h - y;
        const int qw = (row_bytes * n + 15) / 16;
        vram_prefetch(g->x, g->y + y, g->w, n);
        image_begin(GS_SET_BITBLTBUF(0, 0, 0, blk, g->tbw, psm), 0, y, tw, n, qw);
        vram_read(g->x, g->y + y, g->w, n, (uint16_t *)&s_pkt[s_cur][s_n], g->w);
        s_n += qw;
    }
    ad(GS_REG_TEXFLUSH, 0);
#ifdef AC3_NATIVE_PS2
    hw_stats.tex_uploads[g->depth >= 2 ? 2 : g->depth]++;
    hw_stats.tex_bytes += (uint32_t)(row_bytes * g->h);
#endif
}

#include "gs_adaptive_bind.h"

static inline void tex_raw(uint64_t tex0, uint64_t clamp)
{
    if (s_tex0 != tex0) { s_tex0 = tex0; ad(GS_REG_TEX0_2, tex0); }
    if (s_clamp != clamp) { s_clamp = clamp; ad(GS_REG_CLAMP_2, clamp); }
}

static inline void tex_page(void)
{
    if (s_page_lazy) {
        const int blk = texture_slot(s_lazy_tpx, s_lazy_tpy, s_lazy_depth);
        s_tex0_want = (s_tex0_want & ~0x3FFFull) | (uint64_t)blk;
        s_page_lazy = 0;
    }
    if (s_tex0 != s_tex0_want) { s_tex0 = s_tex0_want; ad(GS_REG_TEX0_2, s_tex0_want); }
    if (s_clamp != s_page_clamp) { s_clamp = s_page_clamp; ad(GS_REG_CLAMP_2, s_page_clamp); }
}

/* TEX1 for a mipmapped replacement: the GS takes the level as log2(1 / Q)
 * + K (Q = 1 / depth for ST primitives; a fixed K otherwise). K from the
 * primitive itself: half log2 of its texels per pixel (texture area over
 * screen area, at the image's scale), less log2 of its mean depth. */
static void tex_mip(const TexRepUse *use, const int *u, const int *v, int n)
{
    const int lin = (int)((s_tex1_base >> 5) & 1);
    float lod = 0.0f;
    if (s_bind_n >= 3 && n >= 3) {
        static const int k_ord[4] = { 0, 1, 3, 2 };   /* (a quad's corners as a strip: around it 0 1 3 2) */
        float as = 0.0f, at = 0.0f;
        const int m = n == 4 && s_bind_n == 4 ? 4 : 3;
        for (int i = 0; i < m; i++) {
            const int a = m == 4 ? k_ord[i] : i, b = m == 4 ? k_ord[(i + 1) % 4] : (i + 1) % 3;
            as += s_bind_x[a] * s_bind_y[b] - s_bind_x[b] * s_bind_y[a];
            at += (float)u[a] * (float)v[b] - (float)u[b] * (float)v[a];
        }
        as = fabsf(as) * ((float)s_sfx / 65536.0f) * ((float)s_sfy / 65536.0f);
        at = fabsf(at) * (float)(use->scale * use->scale);
        if (as > 0.5f && at > 0.0f) lod = 0.5f * log2f(at / as);
        if (s_bind_persp) {
            float z = 0.0f;
            for (int i = 0; i < s_bind_n; i++) z += s_bind_z[i];
            z /= (float)s_bind_n;
            if (z > 1.0f) lod -= log2f(z);
        }
    }
    int k = (int)(lod * 16.0f);
    k = k < -2047 ? -2047 : k > 2047 ? 2047 : k;
    if (s_miptbp != use->miptbp) { s_miptbp = use->miptbp; ad(GS_REG_MIPTBP1_2, use->miptbp); }
    const uint64_t t1 = GS_SET_TEX1(s_bind_persp ? 0 : 1, use->levels, lin, lin ? 5 : 2, 0, 0, (unsigned)k & 0xFFF);
    if (s_tex1_2 != t1) { s_tex1_2 = t1; ad(GS_REG_TEX1_2, t1); }
}

/* Texture for a primitive of page p with coordinates u[], v[] (n): a
 * replacement (gs_texrep.c), an image, or the page. 1 when *use moves the
 * coordinates (u' = (u - u0) * scale, sampled over 2^tw_log x 2^th_log). */
static int tex_bind(const RasterState *rs, const PrimState *p, const int *u, const int *v, int n, TexRepUse *use)
{
    s_tex_src = 0;
    if (s_fb_t >= 0) { s_bind_n = 0; return 0; }   /* screen as a texture */
    if (p->depth == UNIT_DEPTH) {                  /* an aircraft of ours: its page is there (apply_state) */
        if (s_tex1_2 != s_tex1_base && s_tex1_base != ~0ull) { s_tex1_2 = s_tex1_base; ad(GS_REG_TEX1_2, s_tex1_base); }
        s_bind_n = 0;
        tex_page();
        return 0;
    }
    const uint64_t page_tex0 = s_tex0_want;
    /* a sprite past the page's edge wraps around it (the sky's strips are
     * composed that way): only the page repeats */
    for (int i = 0; i < n; i++)
        if ((unsigned)u[i] > 256 || (unsigned)v[i] > 256) {
            if (s_hybrid) adaptive_keep_full(p->tpx, p->tpy, p->depth);
            /* The previous primitive may have selected mipmapped TEX1.
             * A wrapping page has no replacement levels. */
            if (s_tex1_2 != s_tex1_base && s_tex1_base != ~0ull) {
                s_tex1_2 = s_tex1_base;
                ad(GS_REG_TEX1_2, s_tex1_base);
            }
            s_bind_n = 0;
            tex_page();
            return 0;
        }
    if (texrep_poly(rs, p, u, v, n, page_tex0, use)) {
        tex_raw(use->tex0, GS_SET_CLAMP(1, 1, 0, 0, 0, 0));
        s_tex_src = 1;
        if (use->levels) tex_mip(use, u, v, n);
        else if (s_tex1_2 != s_tex1_base) { s_tex1_2 = s_tex1_base; ad(GS_REG_TEX1_2, s_tex1_base); }
        s_bind_n = 0;
        return 1;
    }
    if (s_tex1_2 != s_tex1_base && s_tex1_base != ~0ull) { s_tex1_2 = s_tex1_base; ad(GS_REG_TEX1_2, s_tex1_base); }
    s_bind_n = 0;
    uint64_t clamp;
    AdaptivePage *a = s_hybrid ? adaptive_observe(p, rs, u, v, n) : NULL;
    int compact = a && s_page_lazy && adaptive_bind(a, p, page_tex0, use, &clamp);
#ifdef AC3_TEST_SCRIPT
    if (compact) compact = adaptive_check(a, p, u, v, n, use, page_tex0);
#endif
    if (compact) {
        tex_raw(use->tex0, clamp);
        s_tex_src = 2;
        return 1;
    }
    tex_page();
    s_tex_src = 0;
    return 0;
}

/* ---- terrain page mipmaps (MIPMAPS, gs_vu1_far.c) ----
 * The smaller levels of a 4-bit terrain page, 128, 64 and 32 texels a side,
 * kept in the arena like images (records of depth 8, never a polygon's):
 * each texel the index, of the 2 x 2 above it, whose colour in the page's
 * palette is nearest their mean (gs_texrep.c, mip_down; the fog bands swap
 * the palette's colours, not which index is which). Made again when the
 * page's VRAM changes. Levels 1-3 of the page, or 2-3 under an HD page
 * (whose level 1 is the page itself). */
/* 1: the levels' texels by table (mip_down4); 0: mip_down (the old path) */
#ifndef AC3_MIP_TABLE
#define AC3_MIP_TABLE 1
#endif
int g_mip_table = AC3_MIP_TABLE;
#include "gs_mip_cells.c"
static int pmip_find(int tpx, int tpy, int ckey, uint32_t ver, int e[3])
{
    e[0] = e[1] = e[2] = -1;
    int n = 0;
    for (int id = s_mip_head[mip_bucket(tpx, tpy, ckey)]; id && n < 3; id = s_mip_next[id - 1]) {
        const int i = id - 1;
        ImgEnt *g = &s_imgc[i];
        if (g->valid && g->depth == 8 && g->x == tpx && g->y == tpy && g->h == ckey && g->ver == ver && g->w >= 1 && g->w <= 3) {
            g->used = ++s_use_clock;
            s_slots[g->off / TEXC_SLOT_BLKS].used = g->used;
            if (e[g->w - 1] < 0) n++;
            e[g->w - 1] = i;
        }
    }
    return n == 3;
}

/* The terrain's pages into their slots while the map loads. The first picture
 * of a mission read their tiles back from the GS one by one, the stream
 * drained for each (54 of them, AC3LOG 22 Dec 2026: a 22 ms submission). */
uint32_t g_terrain_pages;     /* (of the map) */
void gsb_terrain_pages(void)
{
    uint32_t done = 0;
    g_terrain_pages = 0;
    for (int i = 0; i < s_nmpl && (int)g_terrain_pages < TEXC_SLOTS / 2; i++) {
        const int page = s_mpl[i].page;
        if (done >> page & 1) continue;
        done |= 1u << page;
        if (s_hybrid) adaptive_keep_full((page & 15) * 64, (page >> 4) * 256, 0);
        texture_slot((page & 15) * 64, (page >> 4) * 256, 0);
        ++g_terrain_pages;
    }
}

/* the levels' MIPTBP1 for page (tpx, tpy) with the palette at (cx, cy):
 * *blk3 gets the three levels' blocks; 0 if they cannot be made now */
static int page_mips(int tpx, int tpy, int cx, int cy, int blk3[3], uint64_t *slots_used)
{
    if (!g_mip_lanes || !g_gs_mipmaps) return 0;
    /* the page's set for this palette's layer (gs_mip_cells.c), or its own */
    const int li = g_mip_shared ? mpl_find((uint32_t)((tpx >> 6) | (tpy >> 8) << 4), (uint32_t)(cy << 6 | cx >> 4)) : -1;
    MipLayer *const layer = li >= 0 ? &s_mpl[li] : NULL;
    if (layer) mpl_pump();
    if (layer && mpl_early(layer)) {
#ifdef AC3_NATIVE_PS2
        ++hw_stats.mip_asks;
        ++hw_stats.mip_missing;
#endif
        return 0;
    }
    cy = mip_palette_y(cx, cy);
    const int ckey = layer ? -1 - li : cy * 64 + cx / 16;
    /* a memo of the last levels found for a page and palette (searching the
     * arena for every material of every batch cost 1.8 ms a field); within a
     * frame, while no image went, its answer stands as it is */
    static struct { int16_t x, y, k; int16_t e[3]; uint16_t gen[3]; uint32_t frame, epoch, versions[5]; int blk[3]; uint64_t used; } memo[256];
    const uint32_t mk = (uint32_t)((tpx >> 6) | (tpy >> 8) << 4 | (uint32_t)ckey << 5) * 2654435761u;
    const int mh = (int)(mk >> 24);   /* (each page comes with a palette for every fog band) */
    /* A palette copy can follow another draw within the same field. */
    const int top = (tpy >> 6) * 16 + (tpx >> 6);
    const uint32_t versions[5] = { s_tile_ver[top], s_tile_ver[top+16],
        s_tile_ver[top+32], s_tile_ver[top+48], layer ? mpl_version(layer) : s_tile_ver[(cy >> 6)*16 + (cx >> 6)] };
    if (memo[mh].frame == s_img_frame && memo[mh].epoch == s_imgc_epoch && memo[mh].x == tpx && memo[mh].y == tpy && memo[mh].k == ckey &&
        !memcmp(memo[mh].versions, versions, sizeof versions)) {
        blk3[0] = memo[mh].blk[0]; blk3[1] = memo[mh].blk[1]; blk3[2] = memo[mh].blk[2];
        *slots_used |= memo[mh].used;
        return 1;   /* (frame already stamped: the memo is from this frame) */
    }
    /* Once admission is spent, a deferred chain cannot become resident
     * this frame. Use the same invalidation boundary as positive hits.
     * Keep the previous successful record hints intact for next frame. */
    static MipWait deferred[128];
    MipWait *wait = &deferred[mh & 127];
    const int rank = g_texture_recovery && g_mip_stable && g_mip_lanes;
    if (mip_waiting(wait, mk, versions)) {
        mip_wait(wait, mk, versions, rank);
#ifdef AC3_NATIVE_PS2
        ++hw_stats.mip_asks;
        ++hw_stats.mip_deferred;
        ++hw_stats.mip_missing;
#endif
        return 0;
    }
    /* The levels hold index choices made from the palette's colours (the
     * nearest to each block's mean): they stand for the page's texels and
     * the palette's colours as they are now, not for its position, which
     * the fog bands copy different colours into. Both go into the version. */
    uint32_t ver;
    if (layer) {
        const uint32_t pv = page_version(tpx, tpy, 0);
        ver = pv ^ versions[4];
        /* (new colours: the levels made for the last ones until theirs are done) */
        if (layer->lv_ok && layer->lv_ver != ver && layer->lv_page == pv) ver = layer->lv_ver;
    }
    else {
        uint16_t pv[16];
#ifdef AC3_NATIVE_PS2
        const uint32_t rb0 = hw_stats.reads, vt0 = hw_stats.vt_reads;
#endif
        vram_read(cx, cy, 16, 1, pv, 16);
#ifdef AC3_NATIVE_PS2
        hw_stats.mip_rb_palette += hw_stats.reads - rb0; hw_stats.mip_vt_palette += hw_stats.vt_reads - vt0;
#endif
        uint32_t ph = 2166136261u;
        for (int i = 0; i < 16; i++) ph = (ph ^ pv[i]) * 16777619u;
        ver = page_version(tpx, tpy, 0) ^ ph;
    }
    int e[3], have = 1, why = 0;   /* (why rebuilt: 1 the page changed, 2 a level was evicted, 0 new) */
    if (memo[mh].x == tpx && memo[mh].y == tpy && memo[mh].k == ckey) {
        for (int l = 0; l < 3; l++) {
            const ImgEnt *g = &s_imgc[memo[mh].e[l]];
            if (!g->valid || g->gen != memo[mh].gen[l] || g->depth != 8 || g->ver != ver ||
                g->x != tpx || g->y != tpy || g->h != ckey || g->w != l + 1) {
                have = 0; why = g->valid && g->gen == memo[mh].gen[l] && g->ver != ver ? 1 : 2; break;
            }
        }
        if (have)
            for (int l = 0; l < 3; l++) {
                ImgEnt *g = &s_imgc[e[l] = memo[mh].e[l]];
                g->used = ++s_use_clock;
                s_slots[g->off / TEXC_SLOT_BLKS].used = g->used;
            }
    } else have = 0;
    if (!have) have = pmip_find(tpx, tpy, ckey, ver, e);
#ifdef AC3_NATIVE_PS2
    {   /* distinct pages and page+palette pairs asked for in this window (the heartbeat clears mip_asks) */
        static uint32_t pairs[2048], pages[64];
        if (!hw_stats.mip_asks) { memset(pairs, 0, sizeof pairs); memset(pages, 0, sizeof pages); }
        const uint32_t pg = (uint32_t)((tpx >> 6) | (tpy >> 8) << 4);   /* (32 pages) */
        const uint32_t pk = (pg * 4093u + (uint32_t)ckey * 2654435761u) >> 16;
        if (!(pairs[pk >> 5] & (1u << (pk & 31)))) { pairs[pk >> 5] |= 1u << (pk & 31); ++hw_stats.mip_pairs; }
        if (!(pages[pg >> 5] & (1u << (pg & 31)))) { pages[pg >> 5] |= 1u << (pg & 31); ++hw_stats.mip_pages; }
    }
    ++hw_stats.mip_asks;

#endif
    /* texrep_upload copies to the packet. Scripted checks can share
     * scratch with the mutually exclusive build branch, never with DMA. */
    uint16_t *const page = s_mp_page;            /* (gs_mip_cells.c: not while a layer's are worked out in them) */
    uint8_t (*const lv)[128 * 128 / 2] = s_mp_lv;
#if defined(AC3_TEST_SCRIPT) && !defined(AC3_NO_MIP_CHECK)
    static uint8_t l1[128 * 128 / 2];
#endif
    if (!have) {
        uint16_t pal[16];
        const int postpone = rank && s_preferred && s_prefer != mk;
        if (layer ? !layer->lv_ok || layer->lv_ver != ver : postpone || s_mpj.layer != 0 || !pmip_admit()) {
            mip_wait(wait, mk, versions, rank);
#ifdef AC3_NATIVE_PS2
            hw_stats.mip_priority_wait += postpone;
            ++hw_stats.mip_deferred;
            ++hw_stats.mip_missing;
#endif
            return 0;
        }
        /* Remove incomplete levels before allocating any replacements.
         * Otherwise a later stale e[l] can free a newly reused record. */
        for (int l = 0; l < 3; ++l)
            if (e[l] >= 0 && imgc_pinned(&s_imgc[e[l]])) {
#ifdef AC3_NATIVE_PS2
                ++hw_stats.mip_missing;   /* (drawn without its levels this time) */
#endif
                return 0;
            }
        s_mip_free_why = MF_STALE;
        for (int l = 0; l < 3; ++l)
            if (e[l] >= 0) imgc_free(&s_imgc[e[l]]);
        s_mip_free_why = MF_OTHER;
        const uint64_t saved_pins = pinned_slots;
        int lane[3];
        if (g_mip_lanes && !mip_lane(lane)) {
            mip_wait(wait, mk, versions, rank);
#ifdef AC3_NATIVE_PS2
            ++hw_stats.mip_missing;
            ++hw_stats.mip_pressure;
#endif
            return 0;
        }
        /* Reserve the entire chain before reading or filtering any pixels. */
        for (int l = 0; l < 3; l++) {
            const int order = l == 0 ? 5 : l == 1 ? 3 : 1;   /* (PSMT4 128x128, 64x64, 32x32: k_ishape) */
            const int off = g_mip_lanes ? lane[l] : imgc_alloc(order);
            const int r = off < 0 ? -1 : imgc_record();
            if (r < 0) {
                pinned_slots = saved_pins;
                for (int j = 0; j < l; ++j) imgc_free(&s_imgc[e[j]]);
#ifdef AC3_NATIVE_PS2
                ++hw_stats.mip_missing;   /* (no room: drawn without its levels this time) */
#endif
                return 0;
            }
            ImgEnt *g = &s_imgc[r];
            if (g->valid) imgc_free(g);
            g->x = (int16_t)tpx; g->y = (int16_t)tpy; g->w = (int16_t)(l + 1); g->h = (int16_t)ckey; g->depth = 8;
            g->order = (uint8_t)order; g->tbw = 2; g->off = off; g->valid = 1; g->gen++; g->ver = ver;
            mip_link(r);
            g->used = ++s_use_clock;
            s_slots[off / TEXC_SLOT_BLKS].used = g->used;
            owner_fill(off, 1 << order, r + 1);
            e[l] = r;
            pinned_slots |= 1ull << (off / TEXC_SLOT_BLKS);
        }
#ifdef AC3_NATIVE_PS2
        const uint32_t rb0 = hw_stats.reads, vt0 = hw_stats.vt_reads;
#endif
        if (!layer) {                            /* (a layer's are in RAM: mpl_pump) */
            vram_prefetch(tpx, tpy, 64, 256);
            vram_read(tpx, tpy, 64, 256, page, 64);
            vram_read(cx, cy, 16, 1, pal, 16);
        }
#ifdef AC3_NATIVE_PS2
        hw_stats.mip_rb_page += hw_stats.reads - rb0; hw_stats.mip_vt_page += hw_stats.vt_reads - vt0;
#endif
        const uint8_t *src = (const uint8_t *)page;
        int w = 256;
        for (int l = 0; l < 3; l++) {
            uint8_t *dst = layer ? mpl_levels(li) + (l == 0 ? 0 : l == 1 ? 8192 : 8192 + 2048) : lv[l & 1];
            if (layer) { }   /* (above, all three) */
            else if (g_mip_table) mip_down4(src, w, w, dst, pal);   /* (mip_down's bytes by table, gs_mip.h) */
            else mip_down(2, src, w, w, dst, pal);
#if defined(AC3_TEST_SCRIPT) && !defined(AC3_NO_MIP_CHECK)
            if (!layer) {   /* the check: the rule itself on the same page, compared */
                static uint32_t checked, differ;
                mip_down(2, src, w, w, l1, pal);
                ++checked;
                if (memcmp(l1, dst, (size_t)(w / 2) * (size_t)(w / 2) / 2)) {
                    if (differ++ < 8) rt_log("mip check: page %d,%d palette %d level %d differs\n", tpx, tpy, ckey, l + 1);
                }
                if (!(checked & 255)) rt_log("mip check: %u levels, %u differ, %u keys worked out\n", checked, differ, s_mip4_misses);
            }
#endif
            w /= 2;
            texrep_upload(TEXC_BLOCK0 + s_imgc[e[l]].off, 2, GS_PSM_4, 0, w, w, dst, w / 2);
            src = dst;
        }
        pinned_slots = saved_pins;
#ifdef AC3_NATIVE_PS2
        ++hw_stats.mip_builds[why];
#endif
        ad(GS_REG_TEXFLUSH, 0);
#if defined(AC3_TEST_SCRIPT) && !defined(AC3_NO_MIP_CHECK)
        if (!layer) {   /* what the levels were made from, for the reuse check below */
            uint32_t hp = 2166136261u, hq = 2166136261u, hl = 2166136261u;
            for (int i = 0; i < 64 * 256; i++) hp = (hp ^ page[i]) * 16777619u;
            for (int i = 0; i < 16; i++) hq = (hq ^ pal[i]) * 16777619u;
            mip_down(2, (const uint8_t *)page, 256, 256, l1, pal);
            for (int i = 0; i < (int)sizeof l1; i++) hl = (hl ^ l1[i]) * 16777619u;
            s_imgc[e[0]].made_page = hp; s_imgc[e[0]].made_pal = hq; s_imgc[e[0]].made_lv = hl;
        }
#endif
    }
#if defined(AC3_TEST_SCRIPT) && !defined(AC3_NO_MIP_CHECK)
    else if (!layer) {   /* kept levels: made now from the page and palette as they are, would they be the same? */
        static uint32_t reuse, stale_page, stale_pal, stale_lv;
        if (!(++reuse & 15)) {
            uint16_t pal2[16];
            vram_prefetch(tpx, tpy, 64, 256);
            vram_read(tpx, tpy, 64, 256, page, 64);
            vram_read(cx, cy, 16, 1, pal2, 16);
            uint32_t hp = 2166136261u, hq = 2166136261u, hl = 2166136261u;
            for (int i = 0; i < 64 * 256; i++) hp = (hp ^ page[i]) * 16777619u;
            for (int i = 0; i < 16; i++) hq = (hq ^ pal2[i]) * 16777619u;
            mip_down(2, (const uint8_t *)page, 256, 256, l1, pal2);
            for (int i = 0; i < (int)sizeof l1; i++) hl = (hl ^ l1[i]) * 16777619u;
            const ImgEnt *g = &s_imgc[e[0]];
            if (hl != g->made_lv) {
                stale_lv++; stale_page += hp != g->made_page; stale_pal += hq != g->made_pal;
                if (stale_lv < 12) rt_log("mip reuse check: page %d,%d palette %d,%d: level differs (page %s, palette %s, version %08X)\n",
                                          tpx, tpy, cx, cy, hp != g->made_page ? "changed" : "same", hq != g->made_pal ? "changed" : "same", (unsigned)ver);
            }
            if (!(reuse & 4095)) rt_log("mip reuse check: %u checked, %u stale (page changed %u, palette changed %u)\n", reuse / 16, stale_lv, stale_page, stale_pal);
        }
    }
#endif
    memo[mh].x = (int16_t)tpx; memo[mh].y = (int16_t)tpy; memo[mh].k = (int16_t)ckey;
    for (int l = 0; l < 3; l++) { memo[mh].e[l] = (int16_t)e[l]; memo[mh].gen[l] = s_imgc[e[l]].gen; s_imgc[e[l]].frame = s_img_frame; }
    memo[mh].used = 0;
    for (int l = 0; l < 3; l++) {
        blk3[l] = memo[mh].blk[l] = TEXC_BLOCK0 + s_imgc[e[l]].off;
        memo[mh].used |= 1ull << (s_imgc[e[l]].off / TEXC_SLOT_BLKS);
    }
    *slots_used |= memo[mh].used;
    memcpy(memo[mh].versions, versions, sizeof versions);
    memo[mh].frame = s_img_frame; memo[mh].epoch = s_imgc_epoch;
    return 1;
}
