/*
 * gs/gs_core.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * GS memory map, the GIF packet buffer, the register cache, the PS1 VRAM tile
 * bookkeeping (versions, GS-drawn tiles) and image transfers EE <-> GS.
 *
 * Compiled as part of gs_backend.c (one translation unit: the parts share
 * the backend's private state); not built on its own.
 */
/* ---- GS memory map (8 KB pages / 256-byte blocks) ---- */
#define MIRROR_FBP     0          /* 1024x512 CT16: pages 0..127 */
#define FMV_FBP        128        /* 640x480 CT24: pages 128..277 */
#ifdef AC3_GS_HIRES
/* 2x display targets share the FMV pages (128..287); the cache moves up */
#define HIRES_FBP0     128        /* 640x480 CT16: pages 128..207 */
#define HIRES_FBP1     208        /* 640x480 CT16: pages 208..287 */
#define TEXC_BLOCK0    (288 * 32) /* texture cache from page 288 (to 511) */
#else
#define TEXC_BLOCK0    (280 * 32) /* texture cache from page 280 */
#endif
#define TEXC_SLOT_BLKS 256        /* 64 KB per slot: 256x256 PSMT8 (or PSMT4) */
#ifdef AC3_GS_HIRES
#define TEXC_SLOTS     18         /* pages 288..431 */
#define ZBUF_FBP       432        /* 640x480 Z16 for the 2x world: pages 432..511 */
#else
#define TEXC_SLOTS     28
#endif

/* ---- packet buffer: one GIF A+D stream ---- */
#define PKT_QW 16384
typedef struct { uint64_t lo, hi; } __attribute__((aligned(16))) qword;
static qword s_pkt[2][PKT_QW] __attribute__((aligned(64)));
static int s_cur, s_n;                    /* current buffer, qwords used (incl. tag at 0) */
static int s_tag;                         /* index of the open A+D tag, -1 = none */
static int s_dma_busy;

#define GIF_TAG(nloop, eop, pre, prim, flg, nreg) \
    ((uint64_t)(nloop) | (uint64_t)(eop) << 15 | (uint64_t)(pre) << 46 | (uint64_t)(prim) << 47 | \
     (uint64_t)(flg) << 58 | (uint64_t)(nreg) << 60)
#define GIF_AD 0x0E

static void close_tag(void)
{
    if (s_tag >= 0) {
        int n = s_n - s_tag - 1;
        s_pkt[s_cur][s_tag].lo = GIF_TAG(n, 0, 0, 0, 0, 1);
        s_pkt[s_cur][s_tag].hi = GIF_AD;
        s_tag = -1;
    }
}

void gsb_flush(void)
{
    ZONE(Z_G_FLUSH);
    close_tag();
    if (!s_n) return;
    /* end-of-packet: an empty EOP tag */
    s_pkt[s_cur][s_n].lo = GIF_TAG(0, 1, 0, 0, 0, 0);
    s_pkt[s_cur][s_n].hi = 0;
    s_n++;
    if (s_dma_busy) dma_channel_wait(DMA_CHANNEL_GIF, 0);
    FlushCache(0);
    dma_channel_send_normal(DMA_CHANNEL_GIF, s_pkt[s_cur], s_n, 0, 0);
    s_dma_busy = 1;
    s_cur ^= 1;
    s_n = 0;
}

static inline void room(int qw)
{
    if (s_n + qw + 2 >= PKT_QW) gsb_flush();
}

static inline void ad(uint64_t reg, uint64_t val)
{
    if (__builtin_expect(s_n + 3 >= PKT_QW, 0)) gsb_flush();      /* closes the tag */
    if (s_tag < 0) s_tag = s_n++;
    qword *q = &s_pkt[s_cur][s_n++];
    q->lo = val; q->hi = reg;
    if (s_n - s_tag - 1 >= 0x7000) close_tag();
}

/* room for k A+D register writes in the open tag; then ad_put() needs no checks */
static inline qword *ad_reserve(int k)
{
    if (__builtin_expect(s_n + k + 3 >= PKT_QW, 0)) gsb_flush();
    if (s_tag < 0) s_tag = s_n++;
    else if (__builtin_expect(s_n - s_tag - 1 + k >= 0x7000, 0)) { close_tag(); s_tag = s_n++; }
    qword *q = &s_pkt[s_cur][s_n];
    s_n += k;
    return q;
}
#define AD_PUT(q, reg, val) do { (q)->lo = (val); (q)->hi = (reg); (q)++; } while (0)

/* the bits of a float, for ST and Q */
static inline uint32_t fbits(float f) { union { float f; uint32_t u; } c = { f }; return c.u; }

int g_gs_perspective = 1;
int g_gs_480p;                       /* VIDEO OUTPUT setting: 480p instead of 480i (2x screens) */            /* TEXTURES setting: perspective-correct native polygons */

/* ---- GS register state cache ---- */
static uint64_t s_tex0 = ~0ull, s_clamp = ~0ull, s_test = ~0ull, s_alpha = ~0ull, s_scissor = ~0ull, s_texclut = ~0ull;
static int s_fba = -1, s_dthe = -1, s_pabe = -1;

#ifdef AC3_GS_HIRES
/* ---- 2x rendering of the display buffers ----
 * The PS1 framebuffers (the VRAM rectangles the game displays) get a twice
 * as large twin in GS memory. A primitive drawn inside one of them is drawn
 * again through drawing context 2 at doubled coordinates into its twin, with
 * the same texture state (textures still come from the 1x mirror, the PS1
 * VRAM). Uploads, copies and fills into a framebuffer are scaled into the
 * twin. The display shows the twin, in 480-line frame mode. */
/* stale: drawn only at 2x since the 1x mirror was last brought up to date */
typedef struct { int valid, x, y, w, h, fbp, stale; } HiresTarget;
static HiresTarget s_hr[2] = { { 0, 0, 0, 0, 0, HIRES_FBP0, 0 }, { 0, 0, 0, 0, 0, HIRES_FBP1, 0 } };
static void hires_sync_mirror(int x, int y, int w, int h);
static int s_hr_draw = -1;
static int s_hr_off;                 /* no twins: 24-bit display (the FMV overwrote them) or 2x off */
extern int g_gs_hires;               /* the RESOLUTION setting (gs_hires.c) */
static int s_hr_cur = -1;            /* target of the current draw state */
static uint64_t s_scissor2 = ~0ull;
static void hires_select(int clip_x0, int clip_y0, int clip_x1, int clip_y1);
static void hires_resolve(int x, int y, int w, int h);
#endif

#ifdef AC3_GS_HIRES
/* ---- Z buffer (2x world only, context 2) ----
 * The 3D world's primitives whose vertices have a known depth are drawn with
 * a Z test (GEQUAL: Z holds 65535 - depth / 4, nearer is larger) and, unless
 * semi-transparent, a Z write; everything else (sky, HUD, 2D, unknown depth)
 * with the test set to ALWAYS and no write, in the game's own order. Mode:
 * 0 no Z, 1 test and write, 2 test only. Context 1 (the 1x mirror) never
 * uses Z. */
static int s_zmode_cur = -1;
static int s_world_z;                /* the list walk is inside the 3D world's entries */
static inline uint64_t ztest_bits(int mode) { return (1ull << 16) | (uint64_t)(mode ? 2 : 1) << 17; }
static void z_apply(int mode)
{
    if (mode == s_zmode_cur) return;
    s_zmode_cur = mode;
    ad(GS_REG_TEST_2, (s_test == ~0ull ? 0 : s_test) | ztest_bits(mode));
    ad(GS_REG_ZBUF_2, GS_SET_ZBUF(ZBUF_FBP, 2, mode != 1));
}
static inline uint32_t zval(int depth4) { return 65535u - (uint32_t)(depth4 < 0 ? 0 : depth4 > 65534 ? 65534 : depth4); }
#endif

static inline void set_reg(uint64_t reg, uint64_t val, uint64_t *shadow)
{
    if (*shadow != val) {
        *shadow = val;
        ad(reg, val);
#ifdef AC3_GS_HIRES
        /* the same state for context 2 (scissor is set per target instead;
         * the test gets context 2's Z bits) */
        if (reg == GS_REG_TEST_1) ad(GS_REG_TEST_2, val | ztest_bits(s_zmode_cur > 0 ? s_zmode_cur : 0));
        else if (reg == GS_REG_TEX0_1 || reg == GS_REG_CLAMP_1 || reg == GS_REG_ALPHA_1)
            ad(reg + 1, val);
#endif
    }
}
static inline void set_flag(uint64_t reg, int val, int *shadow)
{
    if (*shadow != val) {
        *shadow = val;
        ad(reg, (uint64_t)val);
#ifdef AC3_GS_HIRES
        if (reg == GS_REG_FBA_1)
            ad(GS_REG_FBA_2, (uint64_t)val);
#endif
    }
}

/* ---- VRAM tiles: 64x64 halfwords, 16 x 8. Versions bump on EE-side writes;
 * "drawn" marks tiles the GS rendered into since the last TEXFLUSH / ever. */
static uint32_t s_tile_ver[128];
static uint8_t  s_tile_gs[128];          /* 1 = GS rendered into it: EE copy stale */
static uint32_t s_drawn_lo, s_drawn_hi;  /* tiles drawn since the last TEXFLUSH (bitmask) */

static void tiles_rect(int x, int y, int w, int h, void (*fn)(int t, int full, void *), void *arg)
{
    if (w <= 0 || h <= 0) return;
    int tx0 = (x & 1023) >> 6, ty0 = (y & 511) >> 6;
    int tx1 = ((x + w - 1) & 1023) >> 6, ty1 = ((y + h - 1) & 511) >> 6;
    if (x + w > 1024) { tx0 = 0; tx1 = 15; }
    if (y + h > 512) { ty0 = 0; ty1 = 7; }
    for (int ty = ty0; ty <= ty1; ty++)
        for (int tx = tx0; tx <= tx1; tx++) {
            int full = x <= tx * 64 && x + w >= tx * 64 + 64 && y <= ty * 64 && y + h >= ty * 64 + 64;
            fn(ty * 16 + tx, full, arg);
        }
}
static inline void mark_tex_dirty(int t) { if (t < 64) s_drawn_lo |= 1u << t; else s_drawn_hi |= 1u << (t - 64); }
static inline int in_mask(int t, uint32_t lo, uint32_t hi) { return t < 64 ? (lo >> t) & 1 : (hi >> (t - 64)) & 1; }

/* Per-polygon bookkeeping shortcuts. Each is dropped by any change to the
 * tiles it depends on:
 *  - s_marked: tiles already marked GS-drawn with nobody looking at their
 *    versions / drawn bits since (marking them again changes nothing visible);
 *  - the texture memo: the last page looked up and its slot;
 *  - the CLUT memo: the palette the GS last loaded is still current. */
static uint32_t s_marked_lo, s_marked_hi;
/* texture pages recently looked up (terrain alternates between a few):
 * each entry is dropped when a tile of its page changes */
#define TMEMO_N 8
static struct { int valid, tpx, tpy, depth, slot, blk; uint32_t lo, hi; } s_tmemos[TMEMO_N];
static int s_tmemo_next;
static struct { int valid, x, y, depth; uint32_t lo, hi; } s_cmemo;

static inline void tile_changed(int t)
{
    for (int m = 0; m < TMEMO_N; m++)
        if (s_tmemos[m].valid && in_mask(t, s_tmemos[m].lo, s_tmemos[m].hi)) s_tmemos[m].valid = 0;
    if (s_cmemo.valid && in_mask(t, s_cmemo.lo, s_cmemo.hi)) s_cmemo.valid = 0;
}
/* written identically on the EE copy and the GS (uploads, fills, copies of EE-valid data) */
static void tile_ee_write(int t, int full, void *a)
{
    (void)a; s_tile_ver[t]++; if (full) s_tile_gs[t] = 0; mark_tex_dirty(t);
    if (t < 64) s_marked_lo &= ~(1u << t); else s_marked_hi &= ~(1u << (t - 64));
    tile_changed(t);
}
/* drawn by the GS only: the EE copy is stale there */
static void tile_gs_draw(int t, int full, void *a)
{
    (void)full; (void)a;
    s_tile_gs[t] = 1;
    s_tile_ver[t]++;
    mark_tex_dirty(t);
    tile_changed(t);
}
static int s_any_gs;
static void tile_probe_gs(int t, int full, void *a) { (void)full; (void)a; s_any_gs |= s_tile_gs[t]; }

static void need_texflush_for(int x, int y, int w, int h)
{
    /* tile mask of the area: two small caches (texture page, CLUT) since each
     * textured polygon asks for both */
    static struct { int x, y, w, h; uint32_t lo, hi; } c[2] = { { -1, 0, 0, 0, 0, 0 }, { -1, 0, 0, 0, 0, 0 } };
    int k = h == 1;
    if (c[k].x != x || c[k].y != y || c[k].w != w || c[k].h != h) {
        uint32_t lo = 0, hi = 0;
        int tx0 = x >> 6, ty0 = y >> 6, tx1 = (x + w - 1) >> 6, ty1 = (y + h - 1) >> 6;
        if (tx1 > 15) tx1 = 15;
        if (ty1 > 7) ty1 = 7;
        for (int ty = ty0; ty <= ty1; ty++)
            for (int tx = tx0; tx <= tx1; tx++) { int t = ty * 16 + tx; if (t < 64) lo |= 1u << t; else hi |= 1u << (t - 64); }
        c[k].x = x; c[k].y = y; c[k].w = w; c[k].h = h; c[k].lo = lo; c[k].hi = hi;
    }
    uint32_t lo = c[k].lo, hi = c[k].hi;
    if ((lo & s_drawn_lo) || (hi & s_drawn_hi)) {
        ad(GS_REG_TEXFLUSH, 0);
        s_drawn_lo = s_drawn_hi = 0;
        s_marked_lo = s_marked_hi = 0;                   /* the drawn bits must be set again */
    }
}

/* ---- image transfers ---- */
static void image_begin(uint64_t bitbltbuf, int x, int y, int w, int h, int qwords)
{
    ad(GS_REG_BITBLTBUF, bitbltbuf);
    ad(GS_REG_TRXPOS, GS_SET_TRXPOS(0, 0, x, y, 0));
    ad(GS_REG_TRXREG, GS_SET_TRXREG(w, h));
    ad(GS_REG_TRXDIR, 0);
    close_tag();
    room(qwords + 2);
    s_pkt[s_cur][s_n].lo = GIF_TAG(qwords, 0, 0, 0, 2, 0);   /* IMAGE */
    s_pkt[s_cur][s_n].hi = 0;
    s_n++;
}

/* Upload a rectangle of the EE VRAM copy to the mirror. Image transfers use a
 * width that is a multiple of 8 pixels (whole qwords per row, within the
 * PSMCT16 width rule); leftover columns go as single points. */
static void put_points(int x, int y, int w, int h);

void gsb_upload(int x, int y, int w, int h)
{
    if (w <= 0 || h <= 0) return;
    tiles_rect(x, y, w, h, tile_ee_write, NULL);
    if (x + w > 1024) { gsb_upload(x, y, 1024 - x, h); gsb_upload(0, y, x + w - 1024, h); return; }
    if (y + h > 512) { gsb_upload(x, y, w, 512 - y); gsb_upload(x, 0, w, y + h - 512); return; }
    int aw = w & ~7;
    if (aw) {
        int rows_per_chunk = (PKT_QW / 2) * 8 / aw;          /* keep each image chunk well inside a buffer */
        if (rows_per_chunk < 1) rows_per_chunk = 1;
        for (int r = 0; r < h; ) {
            int rh = h - r < rows_per_chunk ? h - r : rows_per_chunk;
            int qw = aw * rh / 8;
            image_begin(GS_SET_BITBLTBUF(0, 0, 0, MIRROR_FBP * 32, 16, GS_PSM_16), x, y + r, aw, rh, qw);
            uint16_t *d = (uint16_t *)&s_pkt[s_cur][s_n];
            for (int j = 0; j < rh; j++) {
                memcpy(d, &g_vram[(y + r + j) * 1024 + x], (size_t)aw * 2);
                d += aw;
            }
            s_n += qw;
            r += rh;
        }
    }
    if (aw < w) put_points(x + aw, y, w - aw, h);
#ifdef AC3_GS_HIRES
    hires_resolve(x, y, w, h);
#endif
}

/* Single pixels as GS points (exact: 8-bit = 5-bit << 3, truncated back on write). */
static void put_points(int x, int y, int w, int h)
{
    set_reg(GS_REG_TEST_1, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), &s_test);
    set_reg(GS_REG_SCISSOR_1, GS_SET_SCISSOR(0, 1023, 0, 511), &s_scissor);
    set_flag(GS_REG_FBA, 0, &s_fba);
    set_flag(GS_REG_DTHE, 0, &s_dthe);
    for (int j = 0; j < h; j++)
        for (int i = 0; i < w; i++) {
            int px = (x + i) & 1023, py = (y + j) & 511;
            uint16_t c = g_vram[py * 1024 + px];
            ad(GS_REG_PRIM, GS_SET_PRIM(0, 0, 0, 0, 0, 0, 0, 0, 0));
            ad(GS_REG_RGBAQ, GS_SET_RGBAQ((c & 31) << 3, ((c >> 5) & 31) << 3, ((c >> 10) & 31) << 3, (c & 0x8000) ? 0x80 : 0, 0));
            ad(GS_REG_XYZ2, GS_SET_XYZ((px + 1024) << 4, (py + 1024) << 4, 0));
        }
}

static void readback_tile(int t);
extern uint32_t g_gs_readbacks;

