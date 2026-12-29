/*
 * gs/gs_imgcache.c - part of the GS backend (runtime/src/gs_backend.c):
 * the optional Images cache. Pages is the default and shares this arena
 * for terrain mip chains when enabled.
 *
 * The page cache (gs_texcache.c) holds whole PS1 texture pages: a 4-bit page
 * takes a 32 KB slot, an 8-bit one two, a 15-bit one four, however little of
 * it a frame samples. At 720p (since dropped) only 11 slots were left, and a
 * flight in Mission 1 reloaded about a page a field (587 pages, 19 MB in
 * 600 fields).
 * Here a polygon or sprite is drawn from just the part of its page it
 * samples, kept in GS memory at its own size and reloaded alone when its
 * VRAM changes.
 *
 * - The image: the smaller of (a) the aligned block of the page (64, 128 or
 *   256 texels a side) holding the primitive's texels and (b) the largest
 *   upload or VRAM copy holding them (the registry below), cut to the page.
 *   The game loads most model and effect textures as whole-page atlases,
 *   so (a) is what usually splits a page up. An image held inside a larger
 *   one already cached is drawn from that one.
 * - Memory: slots borrowed from the page cache, marked there (tpx -2) with
 *   the newest use of their images: one LRU over pages and images, so the
 *   older goes, whatever the memory map. Within a slot, power-of-two runs of
 *   GS blocks (256 bytes): a run of 2^k blocks at a multiple of 2^k is a
 *   whole texture of the shape the GS's block order gives it (PSMT4: 32x16,
 *   32x32, 64x32 ... 128x128; PSMT8 and PSMCT16 likewise), so small images
 *   share GS pages; up to 128 blocks (a slot).
 * - Versions: the image's 64x64 VRAM tiles' versions, as for the pages;
 *   GS-drawn tiles are read back first, as for the pages.
 * - What stays on the pages: a texture window, the screen as a texture,
 *   a primitive whose coordinates run past the page's edge (it wraps), an
 *   image larger than a slot or as large as its page, the VU1 terrain (its
 *   materials are whole pages), and anything that changes several times
 *   within half a second (the sky's strips: the page cache writes those
 *   through). A page the page cache already drew from this frame is used
 *   from there.
 *
 * Images are sampled with their coordinates moved to their corner and
 * clamped to them (REGION_CLAMP): with FILTERING on, their edges no longer
 * blend in the neighbouring texels (about 0.01-0.08% of a frame's pixels).
 */

#include <stdlib.h>
int g_gs_imgcache = CACHE_PAGES;   /* setting, latched in imgc_layout */
static int s_img_on = -1;  /* the setting the layout was made for */
static uint32_t s_img_frame;
static uint32_t s_imgc_epoch = 1;   /* bumped whenever an image goes (page_mips' frame memo) */

/* ---- the registry: images the game put into VRAM ---- */
#define IREG_N 512
#define IREG_TILE 8
typedef struct { int16_t x, y, w, h; uint16_t gen; } IRect;
static IRect s_ireg[IREG_N];
static int s_ireg_next;
static uint32_t s_ireg_epoch = 1;          /* bumped at every change (the polygon memo) */
static struct { uint16_t id[IREG_TILE], gen[IREG_TILE]; uint8_t rr; } s_itile[128];

static inline int irect_live(int t, int k) { const uint16_t id = s_itile[t].id[k]; return id < IREG_N && s_ireg[id].gen == s_itile[t].gen[k]; }
static inline int irect_holds(const IRect *r, int x, int y, int w, int h)
{
    return x >= r->x && y >= r->y && x + w <= r->x + r->w && y + h <= r->y + r->h;
}

static void imgreg_reset(void)
{
    for (int t = 0; t < 128; t++) for (int k = 0; k < IREG_TILE; k++) s_itile[t].id[k] = 0xFFFF;
    s_ireg_epoch++;
}

/* gpu.c (an upload) and gs_vram.c (a VRAM copy): an image at (x, y), w x h */
static void imgreg_note(int x, int y, int w, int h)
{
    if (w < 4 || h < 2 || x < 0 || y < 0 || x + w > 1024 || y + h > 512) return;
    const int tx0 = x >> 6, tx1 = (x + w - 1) >> 6, ty0 = y >> 6, ty1 = (y + h - 1) >> 6;
    for (int ty = ty0; ty <= ty1; ty++)           /* inside an image: an update of it */
        for (int tx = tx0; tx <= tx1; tx++)
            for (int k = 0; k < IREG_TILE; k++)
                if (irect_live(ty * 16 + tx, k) && irect_holds(&s_ireg[s_itile[ty * 16 + tx].id[k]], x, y, w, h)) return;
    const IRect nr = { (int16_t)x, (int16_t)y, (int16_t)w, (int16_t)h, 0 };
    for (int ty = ty0; ty <= ty1; ty++)           /* images inside it: it replaces them */
        for (int tx = tx0; tx <= tx1; tx++)
            for (int k = 0; k < IREG_TILE; k++) {
                const int t = ty * 16 + tx;
                if (!irect_live(t, k)) continue;
                IRect *r = &s_ireg[s_itile[t].id[k]];
                if (irect_holds(&nr, r->x, r->y, r->w, r->h)) { if (!++r->gen) r->gen = 1; }
            }
    const int id = s_ireg_next;
    s_ireg_next = (s_ireg_next + 1) % IREG_N;
    IRect *r = &s_ireg[id];
    const uint16_t gen = r->gen == 0xffffu ? 1 : (uint16_t)(r->gen + 1);
    *r = nr;
    r->gen = gen;
    for (int ty = ty0; ty <= ty1; ty++)
        for (int tx = tx0; tx <= tx1; tx++) {
            const int t = ty * 16 + tx;
            int k = 0;
            while (k < IREG_TILE && irect_live(t, k)) k++;
            if (k == IREG_TILE) { k = s_itile[t].rr; s_itile[t].rr = (uint8_t)((k + 1) % IREG_TILE); }
            s_itile[t].id[k] = (uint16_t)id;
            s_itile[t].gen[k] = gen;
        }
    s_ireg_epoch++;
}

void gsb_note_image(int x, int y, int w, int h) { imgreg_note(x, y, w, h); }

/* the largest image holding VRAM (x0..x1, y0..y1); 0 if none */
static int imgreg_find(int x0, int y0, int x1, int y1, IRect *out)
{
    const int t = (y0 >> 6) * 16 + (x0 >> 6);
    int best = -1, area = 0;
    for (int k = 0; k < IREG_TILE; k++) {
        if (!irect_live(t, k)) continue;
        const IRect *r = &s_ireg[s_itile[t].id[k]];
        if (irect_holds(r, x0, y0, x1 - x0 + 1, y1 - y0 + 1) && r->w * r->h > area) { area = r->w * r->h; best = s_itile[t].id[k]; }
    }
    if (best < 0) return 0;
    *out = s_ireg[best];
    return 1;
}

/* ---- the arena: slots borrowed from the page cache ----
 * A slot the image cache holds is marked in the page cache's table (tpx -2,
 * its use the newest of its images'): one LRU over pages and images, so
 * whichever is older goes, whatever the memory map. */
#define IMGC_N 512   /* (record numbers + 1 in 16 bits: the owner map, the mip chains) */
typedef struct {
    int16_t x, y, w, h;          /* the VRAM rectangle (cut to its page, widened to whole transfers) */
    int8_t depth, valid;
    uint8_t order, tbw, tw_log, th_log;
    uint16_t gen;
    int32_t off;                 /* its first block (from TEXC_BLOCK0) */
    uint32_t ver, used, last_load;
    uint8_t hot;                 /* reloads in quick succession */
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
/* The EE puts independent <=8-byte objects in scarce scratchpad.
 * Keep cold image controls and diagnostics together in ordinary BSS. */
static struct {
    struct ImageMemo *memo;
    uint32_t created, reloads, hits, converted;
    int next_volatile;
} s_images;

/* rectangles that changed too often to keep (page path for a while) */
#define IVOL_N 8
static struct { int16_t x, y, w, h; int8_t depth; uint32_t until; } s_ivol[IVOL_N];

/* polygons' texel boxes -> their image's rectangle (ok 0: none) and entry */
#define IMEMO_N 512
typedef struct ImageMemo {
    int16_t x0, y0, x1, y1, rx, ry, rw, rh;
    int8_t depth, ok;
    int16_t ent;
    uint16_t gen, page;
    uint32_t epoch, page_frame;   /* (page_frame: the page cache held the page this frame) */
} IMemo;

/* Many polygon bounds select one 64x64 image. A hit can bypass the
 * 512-entry search and the cold admission quota, never rect_version.
 * Only accept the exact rectangle. A recycled index is merely a hint. */
static uint16_t s_img_hint[64];
static inline unsigned img_hint_slot(const IMemo *m)
{
    const unsigned key = ((unsigned)m->rx >> 2) | ((unsigned)m->ry << 8) |
                         ((unsigned)m->depth << 17);
    return ((key ^ ((unsigned)m->rw << 19) ^ ((unsigned)m->rh << 23)) * 2654435761u) >> 26;
}

static int img_hint_lookup(const IMemo *m)
{
    const int i = (int)s_img_hint[img_hint_slot(m)] - 1;
    if (i < 0) return -1;
    const ImgEnt *g = &s_imgc[i];
    return g->valid && g->depth == m->depth && g->x == m->rx && g->y == m->ry &&
           g->w == m->rw && g->h == m->rh ? i : -1;
}

static void imgc_layout(void)
{
    if (g_gs_imgcache == CACHE_IMAGES) {
        if (!s_images.memo) s_images.memo = malloc(IMEMO_N * sizeof *s_images.memo);
        if (!s_images.memo) rt_log("gs: Images memo unavailable, using Pages\n");
    } else if (s_images.memo) {
        free(s_images.memo);
        s_images.memo = NULL;
    }
    s_img_slots = s_images.memo != NULL;
    s_hybrid = g_gs_imgcache == CACHE_HYBRID;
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

static int image_attempt(int limited)
{
    static uint32_t frame, attempts;
    if (frame != s_img_frame) { frame = s_img_frame; attempts = 0; }
    return !limited || ++attempts <= 12;
}

static void imgc_reset(void)
{
    s_votes = s_preferred = 0;
    memset(s_img_hint, 0, sizeof s_img_hint);
    memset(s_mip_head, 0, sizeof s_mip_head);
    for (int i = 0; i < IMGC_N; i++) { s_imgc[i].valid = 0; s_imgc[i].gen++; }
    s_imgc_epoch++;
    memset(s_img_owner, 0, sizeof s_img_owner);
    if (s_images.memo) memset(s_images.memo, 0, IMEMO_N * sizeof *s_images.memo);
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
    if (!(s_img_frame % 300)) {
        if (s_hybrid) {
            rt_log("adaptive: evictions %u candidates %u loads %u bytes %u hits %u escapes %u busy %u changed %u checked %u bad %u\n",
                   s_adaptive.stats.evictions, s_adaptive.stats.eligible, s_adaptive.stats.loads, s_adaptive.stats.bytes,
                   s_adaptive.stats.hits, s_adaptive.stats.escapes, s_adaptive.stats.busy, s_adaptive.stats.changed,
                   s_adaptive.stats.checked, s_adaptive.stats.bad);
            memset(&s_adaptive.stats, 0, sizeof s_adaptive.stats);
        }
        int n = 0, blks = 0, sl = 0;
        for (int i = 0; i < IMGC_N; i++) if (s_imgc[i].valid) { n++; blks += 1 << s_imgc[i].order; }
        for (int i = 0; i < TEXC_SLOTS; i++) sl += s_slots[i].valid && s_slots[i].tpx == -2;
        rt_log("imgcache: %d of %d slots, %d images, %d blocks; new %u reloaded %u hits %u slots taken %u\n", sl, TEXC_SLOTS, n, blks,
               s_images.created, s_images.reloads, s_images.hits, s_images.converted);
        s_images.created = s_images.reloads = s_images.hits = s_images.converted = 0;
    }
#endif
}

static inline int imgc_per(int depth) { return depth == 0 ? 4 : depth == 1 ? 2 : 1; }   /* texels per VRAM pixel */

/* the VRAM tiles' versions (GS-drawn ones read back first, as for pages) */
static uint32_t rect_version(int x, int y, int w, int h)
{
    uint32_t v = 0;
    int dirty = 0;
    for (int ty = y >> 6; ty <= (y + h - 1) >> 6; ty++)
        for (int tx = x >> 6; tx <= (x + w - 1) >> 6; tx++) {
            const int t = (ty & 7) * 16 + (tx & 15);
            v = v * 31 + s_tile_ver[t];
            s_marked.word[t >> 5] &= ~(1u << (t & 31));
            dirty |= s_tile_gs[t];
        }
    if (dirty) {
#ifdef AC3_NATIVE_PS2
        const uint32_t before = hw_stats.reads;
#endif
        target_readback(x, y, w, h);
#ifdef AC3_NATIVE_PS2
        hw_stats.read_page += hw_stats.reads - before;
#endif
    }
    return v;
}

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
        s_images.converted++;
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
        ++s_images.converted;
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

/* the texture shape (log2 texels) of a run of 2^order blocks in psm: the
 * GS's block order within a page (PSMT4 and PSMCT16 share one, PSMT8 has
 * PSMCT32's) */
static const uint8_t k_ishape[3][6][2] = {
    { { 5, 4 }, { 5, 5 }, { 6, 5 }, { 6, 6 }, { 7, 6 }, { 7, 7 } },   /* PSMT4: 32x16 .. 128x128 */
    { { 4, 4 }, { 5, 4 }, { 5, 5 }, { 6, 5 }, { 6, 6 }, { 7, 6 } },   /* PSMT8: 16x16 .. 128x64 */
    { { 4, 3 }, { 4, 4 }, { 5, 4 }, { 5, 5 }, { 6, 5 }, { 6, 6 } },   /* PSMCT16: 16x8 .. 64x64 */
};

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

/* the entry for rectangle (x, y, w, h) at depth, loaded and current; -1: page path */
static int imgc_entry(int x, int y, int w, int h, int depth)
{
    for (int i = 0; i < IMGC_N; i++) {              /* (one holding it already: the same texels) */
        ImgEnt *g = &s_imgc[i];
        if (g->valid && g->depth == depth && x >= g->x && y >= g->y && x + w <= g->x + g->w && y + h <= g->y + g->h) return i;
    }
    /* its shape: within a GS page, the run its size needs; larger, whole pages */
    const int psm_i = depth == 0 ? 0 : depth == 1 ? 1 : 2;
    const int tw = w * imgc_per(depth), th = h;
    const int pw = psm_i == 2 ? 64 : 128, ph = psm_i == 0 ? 128 : 64;
    int order = -1, tbw;
    for (int k = 0; k < 6; k++)
        if ((1 << k_ishape[psm_i][k][0]) >= tw && (1 << k_ishape[psm_i][k][1]) >= th) { order = k; break; }
    if (order >= 0) tbw = pw / 64;
    else {
        const int pages = ((tw + pw - 1) / pw) * ((th + ph - 1) / ph);
        order = 5;
        while ((1 << order) < pages * 32) order++;
        tbw = ((tw + pw - 1) / pw) * (pw / 64);
        if (order > 7) return -1;                    /* (more than a slot: the page cache's) */
    }
    const int off = imgc_alloc(order);
    if (off < 0) return -1;
    const int e = imgc_record();
    if (e < 0) return -1;
    ImgEnt *g = &s_imgc[e];
    if (g->valid) imgc_free(g);
    g->x = (int16_t)x; g->y = (int16_t)y; g->w = (int16_t)w; g->h = (int16_t)h; g->depth = (int8_t)depth;
    g->order = (uint8_t)order; g->tbw = (uint8_t)tbw; g->off = off; g->valid = 1; g->gen++;
    int tl = 0, hl = 0;
    while ((1 << tl) < tw) tl++;
    while ((1 << hl) < th) hl++;
    g->tw_log = (uint8_t)tl; g->th_log = (uint8_t)hl;
    g->used = ++s_use_clock;
    s_slots[off / TEXC_SLOT_BLKS].used = g->used;
    g->hot = 0;
    g->last_load = s_img_frame;
    owner_fill(off, 1 << order, e + 1);
    g->ver = rect_version(x, y, w, h);
    imgc_upload(g);
    return e;
}

/* The image a textured polygon on page p samples, with texture coordinates
 * u[], v[] (n): TEX0 (TFX and palette fields from the page's page_tex0),
 * CLAMP and the coordinate shift (as gs_texrep.c's, scale 1). 0: page path. */
static int imgc_poly(const RasterState *rs, const PrimState *p, const int *u, const int *v, int n, uint64_t page_tex0, TexRepUse *out, uint64_t *clamp)
{
    if (!s_img_slots || s_fb_t >= 0 || rs->tw_mask_x || rs->tw_mask_y) return 0;
    int u0 = u[0], u1 = u[0], v0 = v[0], v1 = v[0];
    for (int i = 1; i < n; i++) {
        if (u[i] < u0) u0 = u[i]; if (u[i] > u1) u1 = u[i];
        if (v[i] < v0) v0 = v[i]; if (v[i] > v1) v1 = v[i];
    }
    if (u1 > u0) u1--;   /* (the right and bottom edges' texels are not sampled) */
    if (v1 > v0) v1--;
    /* 256 can be an exclusive end, never the first pixel. A constant
     * V of 256 on the lower page would address registry row eight. */
    if ((unsigned)u0 > 255 || (unsigned)v0 > 255) {
#ifdef AC3_NATIVE_PS2
        ++hw_stats.image_edges;
#endif
        return 0;
    }
    const int per = imgc_per(p->depth);
    const int x0 = p->tpx + u0 / per, x1 = p->tpx + u1 / per, y0 = p->tpy + v0, y1 = p->tpy + v1;
    /* 8/16-bit pages overlap in VRAM. A different page can require
     * a different cut even when the absolute texel bounds coincide. */
    const unsigned page = (p->tpx >> 6) | ((p->tpy >> 8) << 4);
    const unsigned m = ((unsigned)(x0 * 31 + y0 * 17 + x1 * 7 + y1 * 3 + p->depth) + page) & (IMEMO_N - 1);
    IMemo *mm = &s_images.memo[m];
    if (!(mm->epoch == s_ireg_epoch && mm->page == page && mm->x0 == x0 && mm->y0 == y0 && mm->x1 == x1 && mm->y1 == y1 && mm->depth == p->depth)) {
        /* the image: the smallest of (a) the aligned block of the page
         * (64, 128 or 256 texels a side) holding the texels and (b) the
         * largest image the game put there, cut to the page; widened to
         * whole transfers (4 VRAM pixels, 16 bytes a row pair). The game
         * loads most model and effect textures as whole-page atlases, so
         * (a) is what usually splits a page up. */
        IRect r;
        const int pw = 64 << (p->depth > 2 ? 2 : p->depth);   /* (the page in VRAM pixels: 64, 128, 256) */
        int ok = p->tpx + pw <= 1024, rx0 = 0, ry0 = 0, rx1 = 0, ry1 = 0, area = pw * 256;
        if (ok) {
            const int tu0 = u0 < 0 ? 0 : u0, tu1 = u1 > 255 ? 255 : u1;
            for (int lw = 6; lw <= 8; lw++)
                for (int lh = 6; lh <= 8; lh++) {
                    if ((tu0 >> lw) != (tu1 >> lw) || (v0 >> lh) != (v1 >> lh)) continue;
                    const int a = (1 << lw) / per * (1 << lh);
                    if (a < area || (a == area && lw > lh)) {
                        area = a;
                        rx0 = p->tpx + ((tu0 >> lw) << lw) / per; rx1 = rx0 + (1 << lw) / per;
                        ry0 = p->tpy + ((v0 >> lh) << lh); ry1 = ry0 + (1 << lh);
                    }
                }
            if (imgreg_find(x0, y0, x1, y1, &r)) {
                int ix0 = r.x > p->tpx ? r.x : p->tpx, iy0 = r.y > p->tpy ? r.y : p->tpy;
                int ix1 = r.x + r.w < p->tpx + pw ? r.x + r.w : p->tpx + pw, iy1 = r.y + r.h < p->tpy + 256 ? r.y + r.h : p->tpy + 256;
                ix0 &= ~3; ix1 = (ix1 + 3) & ~3;
                if (((ix1 - ix0) & 7) && ((iy1 - iy0) & 1)) { if (iy1 < p->tpy + 256) iy1++; else iy0--; }
                if ((ix1 - ix0) * (iy1 - iy0) < area) { area = (ix1 - ix0) * (iy1 - iy0); rx0 = ix0; ry0 = iy0; rx1 = ix1; ry1 = iy1; }
            }
            ok = area < pw * 256;    /* (the whole page: the page cache's) */
        }
        mm->x0 = (int16_t)x0; mm->y0 = (int16_t)y0; mm->x1 = (int16_t)x1; mm->y1 = (int16_t)y1; mm->depth = (int8_t)p->depth;
        mm->epoch = s_ireg_epoch; mm->page = (uint16_t)page; mm->ok = (int8_t)ok; mm->ent = -1; mm->page_frame = 0;
        mm->rx = (int16_t)rx0; mm->ry = (int16_t)ry0; mm->rw = (int16_t)(rx1 - rx0); mm->rh = (int16_t)(ry1 - ry0);
    }
    if (!mm->ok || mm->page_frame == s_img_frame) return 0;
    ImgEnt *g;
    int e = mm->ent;
    if (e < 0 || !s_imgc[e].valid || s_imgc[e].gen != mm->gen) {
        for (int i = 0; i < IVOL_N; i++)
            if (s_ivol[i].until > s_img_frame && s_ivol[i].x == mm->rx && s_ivol[i].y == mm->ry && s_ivol[i].w == mm->rw &&
                s_ivol[i].h == mm->rh && s_ivol[i].depth == p->depth) { mm->page_frame = s_img_frame; return 0; }
        /* a page the page cache holds and drew from this frame: from there */
        for (int i = 0; i < TEXC_SLOTS; i++)
            if (s_slots[i].valid && s_slots[i].tpx == p->tpx && s_slots[i].tpy == p->tpy && s_slots[i].depth == p->depth &&
                s_slots[i].used >= s_clut_frame) { mm->page_frame = s_img_frame; return 0; }
        e = g_texture_recovery ? img_hint_lookup(mm) : -1;
        if (e >= 0) {
#ifdef AC3_NATIVE_PS2
            ++hw_stats.image_resident;
#endif
        } else {
            if (!image_attempt(g_mip_lanes || g_texture_recovery)) {
#ifdef AC3_NATIVE_PS2
                ++hw_stats.image_pressure;
#endif
                mm->page_frame = s_img_frame;
                return 0;
            }
            e = imgc_entry(mm->rx, mm->ry, mm->rw, mm->rh, p->depth);
            s_images.created++;
            if (e < 0) {
#ifdef AC3_NATIVE_PS2
                ++hw_stats.image_no_room;
#endif
                /* Pins and arena pressure can change on the next frame. */
                if (g_texture_recovery) mm->page_frame = s_img_frame;
                else mm->ok = 0;
                return 0;
            }
            if (g_texture_recovery) s_img_hint[img_hint_slot(mm)] = (uint16_t)(e + 1);
        }
        mm->ent = (int16_t)e; mm->gen = s_imgc[e].gen;
    }
    g = &s_imgc[e];
    {
        const uint32_t ver = rect_version(g->x, g->y, g->w, g->h);
        if (ver != g->ver) {
            /* changed: loaded again; often, and it goes to the page path */
            g->hot = (uint8_t)(s_img_frame - g->last_load < 30 ? g->hot + 1 : 0);
            g->last_load = s_img_frame;
            if (g->hot >= 3) {
                s_ivol[s_images.next_volatile].x = g->x; s_ivol[s_images.next_volatile].y = g->y; s_ivol[s_images.next_volatile].w = g->w; s_ivol[s_images.next_volatile].h = g->h;
                s_ivol[s_images.next_volatile].depth = g->depth; s_ivol[s_images.next_volatile].until = s_img_frame + 600;
                s_images.next_volatile = (s_images.next_volatile + 1) % IVOL_N;
                imgc_free(g);
                return 0;
            }
            g->ver = ver;
            s_images.reloads++;
            imgc_upload(g);
        }
    }
    g->used = ++s_use_clock;
    s_slots[g->off / TEXC_SLOT_BLKS].used = g->used;
    s_images.hits++;
    const int blk = TEXC_BLOCK0 + g->off;
    const int psm = g->depth == 0 ? GS_PSM_4 : g->depth == 1 ? GS_PSM_8 : GS_PSM_16;
    out->u0 = (g->x - p->tpx) * per;
    out->v0 = g->y - p->tpy;
    out->scale = 1;
    out->levels = 0;
    out->tw_log = g->tw_log;
    out->th_log = g->th_log;
    out->tex0 = (page_tex0 & ~((1ull << 34) - 1)) |
                (GS_SET_TEX0(blk, g->tbw, psm, g->tw_log, g->th_log, 0, 0, 0, 0, 0, 0, 0) & ((1ull << 34) - 1));
    /* clamped to the rectangle asked for, not to the image that happens to
     * hold it (imgc_entry takes any larger one already loaded, img_hint_lookup
     * only the exact one): the filter at the rectangle's edge read the
     * neighbour in the one and not in the other, and five pixels of the
     * altitude scale followed the cache's history (render_recovery 4). */
    const int cu = (mm->rx - g->x) * per, cv = mm->ry - g->y;
    *clamp = GS_SET_CLAMP(2, 2, cu, cu + mm->rw * per - 1, cv, cv + mm->rh - 1);
    return 1;
}

/* ---- binding: every textured primitive, just before it is sent ----
 * With the image cache on, apply_state leaves the page unloaded (lazy):
 * only a primitive the page path draws loads it. */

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
    if (compact || (s_img_slots && imgc_poly(rs, p, u, v, n, page_tex0, use, &clamp))) {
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
    if ((!s_img_slots && !g_mip_lanes) || !g_gs_mipmaps) return 0;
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
    const int rank = g_texture_recovery && g_mip_stable && g_mip_lanes && !s_img_slots;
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
