/*
 * gs/gs_texrep.c - part of the GS backend (runtime/src/gs_backend.c):
 * drawing the texture pack's replacement images (docs/ASSETS.md, stage 1b).
 *
 * The game side (game/platform/ps2/texpack.c) knows which of the pack's
 * images sit where in PS1 VRAM and which palette rows hold what. Here, a
 * textured polygon whose texture coordinates all fall inside one such
 * image, sampled through the palette the replacement was made with, is
 * drawn from the replacement instead: a texture 1, 2 or 4 times the
 * original's size (PSMT4 or PSMT8 with a 15-bit palette, or PSMCT16), its
 * coordinates moved to the image's corner and scaled. Everything else (other palettes, a texture window, polygons
 * reaching across images, the screen as a texture) keeps the original.
 *
 * The VU1 terrain draws whole texture pages (its coordinates are fractions
 * of the page), so for it a 4-bit page holding 2x replacements in the game's
 * own palette becomes a 2x page: the page's texels doubled (from the EE's
 * VRAM copy), the replacements laid over them, uploaded as one 512x512
 * PSMT4 texture (four slots) and drawn with the page's palette: HD ground.
 *
 * GS memory: when the pack has replacements, the last REP_SLOTS of the
 * texture slots (32 KB each) are taken from the page cache for them. The
 * first holds the palettes (CSM1, a 16x16 CT16 block each, four to a page),
 * the others the images, one to four adjacent slots each (up to 512x512
 * PSMT4, 512x256 PSMT8, 256x256 PSMCT16), least recently used first.
 */

#define REP_SLOTS 20
#define REP_MEMO_N 64

typedef struct {
    int32_t rec;
    int16_t x, y, tw, th, scale, fmt, pal_n;
    uint64_t pal_hash;
    const uint16_t *pixels;
} TexRepInfo;   /* (as game/platform/ps2/texpack.c) */

extern int texpack_has_replacements(void) __attribute__((weak));
extern int texpack_lookup(int, int, int, int, int, TexRepInfo *) __attribute__((weak));
extern uint32_t texpack_version(void) __attribute__((weak));
extern int texpack_page_images(int, int, int, int, TexRepInfo *, int) __attribute__((weak));

static int s_rep_asked;
static struct { int32_t rec; uint32_t used; int8_t span, head; } s_rep[REP_SLOTS];
static uint32_t s_rep_clock;
static struct { int16_t x0, y0, x1, y1, cx, cy; int8_t depth, ok; uint32_t ver; TexRepInfo info; } s_rep_memo[REP_MEMO_N];

/* at a frame's start: reserve the slots once, if the pack has replacements */
static void texrep_frame(void)
{
    if (s_rep_asked || !texpack_has_replacements) return;
    s_rep_asked = 1;
    if (!texpack_has_replacements()) return;
    s_rep_slots = REP_SLOTS;
    for (int i = 0; i < REP_SLOTS; i++) s_rep[i].rec = -1;
    texcache_reset();
    rt_log("gs: %d texture slots kept for replacement images\n", REP_SLOTS);
}

static inline int log2_ceil(int v) { int l = 0; while ((1 << l) < v) l++; return l; }

/* upload w x h of psm from src (rows of row_bytes) to blk, buffer width tbw, at (0, y0) */
static void texrep_upload(int blk, int tbw, int psm, int y0, int w, int h, const uint8_t *src, int row_bytes)
{
    const int rows = 16384 / row_bytes < h ? 16384 / row_bytes : h;   /* (at most 16 KB a transfer) */
    for (int y = 0; y < h; y += rows) {
        const int n = y + rows <= h ? rows : h - y;
        const int qw = (row_bytes * n + 15) / 16;
        image_begin(GS_SET_BITBLTBUF(0, 0, 0, blk, tbw, psm), 0, y0 + y, w, n, qw);
        memcpy(&s_pkt[s_cur][s_n], src + (size_t)y * row_bytes, (size_t)row_bytes * n);
        s_n += qw;
    }
}

/* the block of run i's palette in the palette slot: 16x16 CT16 blocks at
 * y = 16 i of a 64-wide buffer (block numbers of a PSMCT16 page) */
static inline int texrep_cbp(int i)
{
    static const uint8_t k_blk[4] = { 0, 4, 16, 20 };
    return TEXC_BLOCK0 + TEXC_SLOTS * TEXC_SLOT_BLKS + (i >> 2) * 32 + k_blk[i & 3];
}

/* the replacement's GS block address (and palette's), uploaded if it is not there */
static int texrep_resident(const TexRepInfo *t, int *cbp)
{
    const int psm = t->fmt == 1 || t->fmt == 4 ? GS_PSM_8 : t->fmt == 2 || t->fmt == 3 ? GS_PSM_4 : GS_PSM_16;
    const int pw = t->fmt == 0 ? 64 : 128, ph = psm == GS_PSM_4 ? 128 : 64;   /* (a GS page of the format) */
    const int pages = ((t->tw + pw - 1) / pw) * ((t->th + ph - 1) / ph);
    const int span = (pages + 3) >> 2;
    if (span > 4) return -1;
    const int first = TEXC_SLOTS + 1;   /* (the palette slot, then the images) */
    const int n = REP_SLOTS - 1;
    for (int i = 0; i < n; i++)
        if (s_rep[i].rec == t->rec && s_rep[i].head == i) {
            s_rep[i].used = ++s_rep_clock;
            *cbp = texrep_cbp(i);
            return TEXC_BLOCK0 + (first + i) * TEXC_SLOT_BLKS;
        }
    int best = -1;
    uint32_t age = ~0u;
    for (int i = 0; i + span <= n; i++) {   /* the run whose newest use is oldest */
        uint32_t a = 0;
        for (int k = 0; k < span; k++) if (s_rep[i + k].rec != -1 && s_rep[i + k].used > a) a = s_rep[i + k].used;
        if (a < age) { age = a; best = i; }
    }
    for (int k = 0; k < span; k++) {   /* (whatever the run overlaps goes, whole) */
        const int h = s_rep[best + k].rec != -1 ? s_rep[best + k].head : -1;
        if (h >= 0) for (int d = h; d < h + s_rep[h].span; d++) s_rep[d].rec = -1;
    }
    for (int k = 0; k < span; k++) { s_rep[best + k].rec = t->rec; s_rep[best + k].head = (int8_t)best; s_rep[best + k].span = (int8_t)span; s_rep[best + k].used = ++s_rep_clock; }
    const int blk = TEXC_BLOCK0 + (first + best) * TEXC_SLOT_BLKS;
    const int tbw = t->fmt == 0 ? (t->tw + 63) >> 6 : ((t->tw + 127) >> 7) * 2;
    const uint8_t *data = (const uint8_t *)t->pixels;
    *cbp = texrep_cbp(best);
    if (t->fmt == 1 || t->fmt == 2) {   /* the palette, as CSM1 wants it: 256 colours in a 16x16 block, entries 8-15 and 16-23 of every 32 swapped; 16 as 8x2 */
        static uint16_t pal[256] __attribute__((aligned(16)));
        const uint16_t *src = (const uint16_t *)data;
        if (t->fmt == 1) {
            for (int e = 0; e < 256; e++) pal[(e & ~0x18) | ((e & 8) << 1) | ((e & 16) >> 1)] = src[e];
            texrep_upload(TEXC_BLOCK0 + TEXC_SLOTS * TEXC_SLOT_BLKS, 1, GS_PSM_16, 16 * best, 16, 16, (const uint8_t *)pal, 32);
        } else {
            memcpy(pal, src, 32);
            texrep_upload(TEXC_BLOCK0 + TEXC_SLOTS * TEXC_SLOT_BLKS, 1, GS_PSM_16, 16 * best, 8, 2, (const uint8_t *)pal, 16);
        }
        data += t->fmt == 1 ? 512 : 32;
    }
    texrep_upload(blk, tbw, psm, 0, t->tw, t->th, data, psm == GS_PSM_16 ? t->tw * 2 : psm == GS_PSM_8 ? t->tw : t->tw / 2);
    ad(GS_REG_TEXFLUSH, 0);
    return blk;
}

/* A textured polygon on page p with texture coordinates u[], v[] (n of
 * them): its replacement, if it has one. Gives TEX0 (TFX of tfx) and the
 * coordinate mapping: u' = (u - u0) * scale. */
typedef struct { uint64_t tex0; int u0, v0, scale, tw_log, th_log; } TexRepUse;

static int texrep_poly(const RasterState *rs, const PrimState *p, const int *u, const int *v, int n, uint64_t page_tex0, TexRepUse *out)
{
    const int tfx = (int)((page_tex0 >> 35) & 3);
    if (!s_rep_slots || s_fb_t >= 0 || rs->tw_mask_x || rs->tw_mask_y) return 0;
    int u0 = u[0], u1 = u[0], v0 = v[0], v1 = v[0];
    for (int i = 1; i < n; i++) {
        if (u[i] < u0) u0 = u[i]; if (u[i] > u1) u1 = u[i];
        if (v[i] < v0) v0 = v[i]; if (v[i] > v1) v1 = v[i];
    }
    if (u1 > u0) u1--;   /* (the right and bottom edges' texels are not sampled) */
    if (v1 > v0) v1--;
    const int per = p->depth == 0 ? 4 : p->depth == 1 ? 2 : 1;
    const int x0 = p->tpx + u0 / per, x1 = p->tpx + u1 / per, y0 = p->tpy + v0, y1 = p->tpy + v1;
    const uint32_t ver = texpack_version();
    const unsigned m = ((unsigned)(x0 * 31 + y0 * 17 + p->clutx + p->cluty * 7 + p->depth)) & (REP_MEMO_N - 1);
    if (!(s_rep_memo[m].ver == ver && s_rep_memo[m].x0 == x0 && s_rep_memo[m].y0 == y0 && s_rep_memo[m].x1 == x1 &&
          s_rep_memo[m].y1 == y1 && s_rep_memo[m].cx == p->clutx && s_rep_memo[m].cy == p->cluty && s_rep_memo[m].depth == p->depth)) {
        s_rep_memo[m].ver = ver; s_rep_memo[m].x0 = (int16_t)x0; s_rep_memo[m].y0 = (int16_t)y0; s_rep_memo[m].x1 = (int16_t)x1;
        s_rep_memo[m].y1 = (int16_t)y1; s_rep_memo[m].cx = (int16_t)p->clutx; s_rep_memo[m].cy = (int16_t)p->cluty;
        s_rep_memo[m].depth = (int8_t)p->depth;
        s_rep_memo[m].ok = (int8_t)texpack_lookup(x0, y0, x1, y1, p->depth, &s_rep_memo[m].info);
    }
    if (s_rep_memo[m].ok && s_rep_memo[m].info.pal_n) {   /* colours of its own: only through the palette they were made with (as it is now) */
        uint16_t pal[256] __attribute__((aligned(8)));
        const int pn = s_rep_memo[m].info.pal_n;
        vram_read(p->clutx, p->cluty, pn, 1, pal, pn);
        uint64_t h = 0xcbf29ce484222325ull;   /* (texpack.c's pixel_hash) */
        for (int i = 0; i < pn; i += 4) {
            uint64_t w;
            memcpy(&w, &pal[i], 8);
            h = (h ^ w) * 0x100000001b3ull;
        }
        if (h != s_rep_memo[m].info.pal_hash) return 0;
    }
#ifdef AC3_TEST_SCRIPT
    { static uint32_t asked, hits; asked++; hits += s_rep_memo[m].ok;
      if (!(asked & 0xFFFF)) rt_log("texrep: %u textured polygons asked, %u replaced\n", (unsigned)asked, (unsigned)hits); }
#endif
    if (!s_rep_memo[m].ok) return 0;
    const TexRepInfo *t = &s_rep_memo[m].info;
    int cbp = 0;
    const int blk = texrep_resident(t, &cbp);
    if (blk < 0) return 0;
    out->u0 = (t->x - p->tpx) * per;
    out->v0 = t->y - p->tpy;
    out->scale = t->scale;
    out->tw_log = log2_ceil(t->tw);
    out->th_log = log2_ceil(t->th);
    if (t->fmt == 0) out->tex0 = GS_SET_TEX0(blk, (t->tw + 63) >> 6, GS_PSM_16, out->tw_log, out->th_log, 1, tfx, 0, 0, 0, 0, 0);
    else if (t->fmt <= 2) out->tex0 = GS_SET_TEX0(blk, ((t->tw + 127) >> 7) * 2, t->fmt == 1 ? GS_PSM_8 : GS_PSM_4, out->tw_log, out->th_log, 1, tfx,
                                 cbp, GS_PSM_16, 0, 0, 1);   /* (CSM1, the palette loads with this TEX0) */
    else   /* the game's palette: the page's palette fields (CBP, CPSM, CSM, CSA, CLD) as they are */
        out->tex0 = (GS_SET_TEX0(blk, ((t->tw + 127) >> 7) * 2, t->fmt == 4 ? GS_PSM_8 : GS_PSM_4, out->tw_log, out->th_log, 1, tfx, 0, 0, 0, 0, 0)
                     & ((1ull << 37) - 1)) | (page_tex0 & ~((1ull << 37) - 1));
    return 1;
}

/* ---- 2x pages for the VU1 terrain ---- */
#define REP_PAGES 4
static struct { int16_t tpx, tpy; uint32_t pver, tver; int8_t run; } s_rep_page[REP_PAGES] = { { 0, 0, 0, 0, -1 }, { 0, 0, 0, 0, -1 }, { 0, 0, 0, 0, -1 }, { 0, 0, 0, 0, -1 } };
static uint32_t s_rep_batch;   /* s_rep_clock when the current terrain batch began: runs used since are in use */

/* the GS block of 4-bit page (tpx, tpy) at 2x, built if it has 2x
 * replacements; -1 if not (the page as it is, then) */
static int texrep_page(int tpx, int tpy)
{
    if (!s_rep_slots || !texpack_page_images) return -1;
    const uint32_t tver = texpack_version(), pver = page_version(tpx, tpy, 0);
    for (int i = 0; i < REP_PAGES; i++)
        if (s_rep_page[i].run >= 0 && s_rep_page[i].tpx == tpx && s_rep_page[i].tpy == tpy) {
            const int run = s_rep_page[i].run;
            if (s_rep[run].rec == -2 - i && s_rep[run].head == run && s_rep_page[i].pver == pver && s_rep_page[i].tver == tver) {
                s_rep[run].used = ++s_rep_clock;
                return TEXC_BLOCK0 + (TEXC_SLOTS + 1 + run) * TEXC_SLOT_BLKS;
            }
            s_rep_page[i].run = -1;   /* (stale or evicted: built again) */
        }
    static TexRepInfo imgs[64];
    const int n = texpack_page_images(tpx, tpy, tpx + 63, tpy + 255, imgs, 64);
    if (n <= 0) return -1;
    /* a page record (a free one, else the least recently used), and the
     * run of four slots used least recently, not by this terrain batch */
    int pi = -1;
    for (int i = 0; i < REP_PAGES && pi < 0; i++) if (s_rep_page[i].run < 0) pi = i;
    for (int i = 0; i < REP_PAGES && pi < 0; i++) {
        const int r = s_rep_page[i].run;
        if (s_rep[r].used < s_rep_batch) { pi = i; break; }
    }
    if (pi < 0) return -1;
    const int span = 4, first = TEXC_SLOTS + 1;
    const int32_t key = -2 - pi;
    int best = -1;
    uint32_t age = ~0u;
    for (int i = 0; i + span <= REP_SLOTS - 1; i++) {
        uint32_t a = 0;
        for (int k = 0; k < span; k++) if (s_rep[i + k].rec != -1 && s_rep[i + k].used > a) a = s_rep[i + k].used;
        if (a < age && a < s_rep_batch) { age = a; best = i; }
    }
    if (best < 0) return -1;
    for (int k = 0; k < span; k++) {
        const int h = s_rep[best + k].rec != -1 ? s_rep[best + k].head : -1;
        if (h >= 0) for (int d = h; d < h + s_rep[h].span; d++) s_rep[d].rec = -1;
    }
    for (int k = 0; k < span; k++) { s_rep[best + k].rec = key; s_rep[best + k].head = (int8_t)best; s_rep[best + k].span = span; s_rep[best + k].used = ++s_rep_clock; }
    /* the page doubled, then the replacements over it (PSMT4: two texels a
     * byte, the left one low) */
    static uint8_t buf[256 * 512] __attribute__((aligned(16)));
    static uint16_t src[64 * 256] __attribute__((aligned(16)));
    vram_prefetch(tpx, tpy, 64, 256);
    vram_read(tpx, tpy, 64, 256, src, 64);
    for (int y = 0; y < 256; y++) {
        const uint16_t *s = src + y * 64;
        uint8_t *d0 = buf + (size_t)(2 * y) * 256;
        for (int x = 0; x < 64; x++) {   /* four texels a halfword: each twice across */
            const uint32_t h = s[x];
            const uint8_t a = (uint8_t)(h & 15), b = (uint8_t)((h >> 4) & 15), c = (uint8_t)((h >> 8) & 15), e = (uint8_t)(h >> 12);
            d0[4 * x] = (uint8_t)(a | a << 4); d0[4 * x + 1] = (uint8_t)(b | b << 4);
            d0[4 * x + 2] = (uint8_t)(c | c << 4); d0[4 * x + 3] = (uint8_t)(e | e << 4);
        }
        memcpy(d0 + 256, d0, 256);   /* (and twice down) */
    }
    for (int i = 0; i < n; i++) {
        const TexRepInfo *t = &imgs[i];
        const int ox = (t->x - tpx) * 8, oy = (t->y - tpy) * 2;   /* (texels of the 2x page) */
        if (ox < 0 || oy < 0 || ox + t->tw > 512 || oy + t->th > 512) continue;
        const uint8_t *p = (const uint8_t *)t->pixels;
        for (int y = 0; y < t->th; y++) memcpy(buf + (size_t)(oy + y) * 256 + ox / 2, p + (size_t)y * (t->tw / 2), (size_t)t->tw / 2);
    }
    const int blk = TEXC_BLOCK0 + (first + best) * TEXC_SLOT_BLKS;
    texrep_upload(blk, 8, GS_PSM_4, 0, 512, 512, buf, 256);
    ad(GS_REG_TEXFLUSH, 0);
    s_rep_page[pi].tpx = (int16_t)tpx; s_rep_page[pi].tpy = (int16_t)tpy; s_rep_page[pi].pver = pver; s_rep_page[pi].tver = tver;
    s_rep_page[pi].run = (int8_t)best;
    return blk;
}
