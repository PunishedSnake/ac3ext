/*
 * gs/gs_vram.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * PS1 VRAM without a 1 MB EE copy (docs/VRAM_FREE.md):
 *
 *   - the texture area (x 320..1023, all 512 lines) lives in GS memory, a
 *     CT16 image (the PS1 pixel is the GS's PSMCT16 pixel) 704x512 at pages
 *     IMG_PAGE.. (88 pages, the top of GS memory, the same in every memory
 *     map; movies use the pages below). It is the truth for those pixels:
 *     CPU uploads, fills and EE copies go into it in the GS stream, so the
 *     draws after them see them; palettes are read from it (CSM2).
 *   - the EE keeps a cache of its 64x64 tiles (VT_N of the 88, 8 KB each)
 *     for what the CPU side reads: texture pages for the texture cache, the
 *     software draws (the radar's work area), StoreImage, the far mesh's
 *     texel colours. A tile not in the cache is read back from the image
 *     (a GS -> EE transfer: the stream drains first). Writes go to cached
 *     tiles too (write-through), so a cached tile never goes stale.
 *   - the framebuffer area (x 0..319) stays on the EE (s_fbv, 320 KB): the
 *     targets hold it at 2x (or more), and the uploads into it are scaled
 *     into them from here.
 *
 * The software rasteriser changes cached tiles on the EE (dirty); gpu.c
 * calls gsb_vram_written after each such primitive, which sends them into
 * the image. A dirty tile leaving the cache is sent first.
 *
 * Compiled as part of gs_backend.c; not built on its own.
 */

#define IMG_X0   320                           /* VRAM x of the image's left edge */
#define IMG_FBW  11                            /* 704 / 64 */
#define IMG_BLK  (IMG_PAGE * 32)
#define FBV_W    320

static uint16_t s_fbv[512 * FBV_W] __attribute__((aligned(64)));
#define VT_N 32
static uint16_t s_vt[VT_N][64 * 64] __attribute__((aligned(64)));
static int8_t   s_vt_of[128];                  /* tile -> slot + 1 (0: not cached) */
static int8_t   s_vt_tile[VT_N];               /* slot -> tile, -1 free */
static uint32_t s_vt_use[VT_N], s_vt_clock;
static uint8_t  s_vt_dirty[VT_N];              /* changed on the EE, not yet in the image */
static int      s_img_ready;
static uint32_t s_vt_reads, s_vt_read_bytes, s_img_writes, s_img_bytes, s_clut_img, s_clut_cache;

static inline int img_tile(int t) { return (t & 15) >= IMG_X0 / 64; }

/* (x, y, w, h) of the image from src rows (stride in pixels; 0: one row
 * repeated). x and w multiples of 4, the whole qword-aligned in size. */
static void img_put(int x, int y, int w, int h, const uint16_t *src, int stride)
{
    const int max_rows = 4096 / w > 0 ? 4096 / w : 1;     /* 8 KB a packet piece */
    for (int y0 = 0; y0 < h; ) {
        const int rows = h - y0 < max_rows ? h - y0 : max_rows;
        const int qw = (w * rows * 2 + 15) / 16;
        image_begin(GS_SET_BITBLTBUF(0, 0, 0, IMG_BLK, IMG_FBW, GS_PSM_16), x - IMG_X0, y + y0, w, rows, qw);
        uint16_t *d = (uint16_t *)&s_pkt[s_cur][s_n];
        for (int j = 0; j < rows; j++, d += w) memcpy(d, src + (size_t)(y0 + j) * stride, (size_t)w * 2);
        s_n += qw;
        y0 += rows;
    }
    ad(GS_REG_TEXFLUSH, 0);
    s_tex0 = ~0ull;                                       /* (CLD=1: palettes reload at the next TEX0) */
    s_img_writes++;
    s_img_bytes += (uint32_t)(w * h * 2);
}

static inline int img_put_ok(int x, int w, int h) { return !(x & 3) && !(w & 3) && !((w * h) & 7); }

static void vt_send(int s)
{
    const int t = s_vt_tile[s];
    img_put((t & 15) * 64, (t >> 4) * 64, 64, 64, s_vt[s], 64);
    s_vt_dirty[s] = 0;
}

static int vt_slot_for(int t)
{
    int best = -1;
    uint32_t age = ~0u;
    for (int s = 0; s < VT_N; s++) {
        if (s_vt_tile[s] < 0) { best = s; break; }
        if (s_vt_use[s] < age) { age = s_vt_use[s]; best = s; }
    }
    if (s_vt_tile[best] >= 0) {
        if (s_vt_dirty[best]) vt_send(best);
        s_vt_of[s_vt_tile[best]] = 0;
    }
    s_vt_tile[best] = (int8_t)t;
    s_vt_of[t] = (int8_t)(best + 1);
    s_vt_dirty[best] = 0;
    return best;
}

static int target_readback(int x, int y, int w, int h);
static const uint16_t *gs_read_raw(uint64_t bitbltbuf, int ax, int ly, int tw, int th);

/* tile t of the image, cached on the EE (read back if it was not) */
static uint16_t *vt_tile(int t)
{
    const int s0 = s_vt_of[t] - 1;
    if (s0 >= 0) { s_vt_use[s0] = ++s_vt_clock; return s_vt[s0]; }
    if (s_tile_gs[t] && !s_rb_busy) target_readback((t & 15) * 64, (t >> 4) * 64, 64, 64);   /* (a target over the image: into it first) */
    const int s = vt_slot_for(t);
    s_vt_use[s] = ++s_vt_clock;
    const uint16_t *src = gs_read_raw(GS_SET_BITBLTBUF(IMG_BLK, IMG_FBW, GS_PSM_16, 0, 0, 0), (t & 15) * 64 - IMG_X0, (t >> 4) * 64, 64, 64);
    memcpy(s_vt[s], src, sizeof s_vt[s]);
    s_vt_reads++;
    s_vt_read_bytes += sizeof s_vt[s];
    return s_vt[s];
}

/* The image tiles of (x, y, w, h) into the EE cache now: before an image
 * transfer is opened to copy them into the stream (a readback in the
 * middle of one would send it half written). At most VT_N tiles. */
static void vram_prefetch(int x, int y, int w, int h)
{
    if (w <= 0 || h <= 0) return;
    x &= 1023; y &= 511;
    const int tx0 = x >> 6, tx1 = (x + w - 1) >> 6, ty0 = y >> 6, ty1 = (y + h - 1) >> 6;
    for (int ty = ty0; ty <= ty1; ty++)
        for (int tx = tx0; tx <= tx1; tx++) {
            const int t = (ty & 7) * 16 + (tx & 15);
            if (img_tile(t)) vt_tile(t);
        }
}

/* A pixel (any). */
uint16_t vram_px(int x, int y)
{
    x &= 1023; y &= 511;
    if (x < FBV_W) return s_fbv[y * FBV_W + x];
    return vt_tile((y >> 6) * 16 + (x >> 6))[(y & 63) * 64 + (x & 63)];
}

/* A pixel the EE changes (software draws); gsb_vram_written afterwards. */
uint16_t *vram_px_w(int x, int y)
{
    x &= 1023; y &= 511;
    if (x < FBV_W) return &s_fbv[y * FBV_W + x];
    const int t = (y >> 6) * 16 + (x >> 6);
    uint16_t *p = vt_tile(t);
    s_vt_dirty[s_vt_of[t] - 1] = 1;
    return &p[(y & 63) * 64 + (x & 63)];
}

/* A rectangle (wrapping) into dst. */
void vram_read(int x, int y, int w, int h, uint16_t *dst, int stride)
{
    for (int j = 0; j < h; j++) {
        const int vy = (y + j) & 511;
        uint16_t *d = dst + (size_t)j * stride;
        for (int i = 0; i < w; ) {
            const int vx = (x + i) & 1023;
            int run;
            const uint16_t *src;
            if (vx < FBV_W) { run = FBV_W - vx; src = &s_fbv[vy * FBV_W + vx]; }
            else { run = 64 - (vx & 63); src = &vt_tile((vy >> 6) * 16 + (vx >> 6))[(vy & 63) * 64 + (vx & 63)]; }
            if (run > w - i) run = w - i;
            memcpy(d + i, src, (size_t)run * 2);
            i += run;
        }
    }
}

/* Pixels into the EE side and the image, nothing else (no versions, no
 * targets): a piece inside 0..1023 x 0..511. */
static void vs_put_piece(int x, int y, int w, int h, const uint16_t *src, int stride)
{
    if (x < FBV_W) {                                       /* the framebuffer area */
        const int fw = x + w <= FBV_W ? w : FBV_W - x;
        for (int j = 0; j < h; j++) memcpy(&s_fbv[(y + j) * FBV_W + x], src + (size_t)j * stride, (size_t)fw * 2);
        if (fw == w) return;
        src += fw; x += fw; w -= fw;
    }
    /* cached tiles: written through */
    for (int ty = y >> 6; ty <= (y + h - 1) >> 6; ty++)
        for (int tx = x >> 6; tx <= (x + w - 1) >> 6; tx++) {
            const int s = s_vt_of[ty * 16 + tx] - 1;
            if (s < 0) continue;
            const int x0 = x > tx * 64 ? x : tx * 64, x1 = x + w < tx * 64 + 64 ? x + w : tx * 64 + 64;
            const int y0 = y > ty * 64 ? y : ty * 64, y1 = y + h < ty * 64 + 64 ? y + h : ty * 64 + 64;
            for (int j = y0; j < y1; j++)
                memcpy(&s_vt[s][(j & 63) * 64 + (x0 & 63)], src + (size_t)(j - y) * stride + (x0 - x), (size_t)(x1 - x0) * 2);
        }
    if (img_put_ok(x, w, h)) { img_put(x, y, w, h, src, stride); return; }
    /* not a transfer the GS takes: through the cached tiles, whole tile rows */
    for (int ty = y >> 6; ty <= (y + h - 1) >> 6; ty++)
        for (int tx = x >> 6; tx <= (x + w - 1) >> 6; tx++) {
            const int t = ty * 16 + tx;
            uint16_t *p = vt_tile(t);                       /* (read back: then written below) */
            const int x0 = x > tx * 64 ? x : tx * 64, x1 = x + w < tx * 64 + 64 ? x + w : tx * 64 + 64;
            const int y0 = y > ty * 64 ? y : ty * 64, y1 = y + h < ty * 64 + 64 ? y + h : ty * 64 + 64;
            for (int j = y0; j < y1; j++)
                memcpy(&p[(j & 63) * 64 + (x0 & 63)], src + (size_t)(j - y) * stride + (x0 - x), (size_t)(x1 - x0) * 2);
            int r0 = y0 & ~1, r1 = (y1 + 1) & ~1;              /* (64-wide rows: any even count is qword-sized) */
            if (r1 > ty * 64 + 64) r1 = ty * 64 + 64;
            img_put(tx * 64, r0, 64, r1 - r0, &p[(r0 & 63) * 64], 64);
        }
}

/* the same, any rectangle (wrapping) */
static void vs_put(int x, int y, int w, int h, const uint16_t *src, int stride)
{
    if (w <= 0 || h <= 0) return;
    x &= 1023; y &= 511;
    const int rw = x + w <= 1024 ? w : 1024 - x, bh = y + h <= 512 ? h : 512 - y;
    vs_put_piece(x, y, rw, bh, src, stride);
    if (rw < w) vs_put_piece(0, y, w - rw, bh, src + rw, stride);
    if (bh < h) {
        const uint16_t *s2 = src + (size_t)bh * stride;
        vs_put_piece(x, 0, rw, h - bh, s2, stride);
        if (rw < w) vs_put_piece(0, 0, w - rw, h - bh, s2 + rw, stride);
    }
}

/* A fill on the EE side and the image (GP0 02h; the targets get theirs
 * from gsb_fill): tiles in gs_only (whole tiles inside a target) are left
 * to the GS there. */
void vram_fill(int x, int y, int w, int h, uint16_t px, const uint16_t gs_only[8])
{
    static uint16_t row[1024] __attribute__((aligned(16)));
    for (int i = 0; i < w && i < 1024; i++) row[i] = px;
    for (int j = 0; j < h; j++) {                            /* the framebuffer area */
        const int vy = (y + j) & 511;
        for (int i = 0; i < w; ) {
            const int vx = (x + i) & 1023;
            if (vx >= FBV_W) { const int skip = 1024 - vx; i += skip < w - i ? skip : w - i; continue; }
            int run = FBV_W - vx < w - i ? FBV_W - vx : w - i;
            if (run > 64 - (vx & 63)) run = 64 - (vx & 63);
            if (!((gs_only[vy >> 6] >> (vx >> 6)) & 1)) for (int k = 0; k < run; k++) s_fbv[vy * FBV_W + vx + k] = px;
            i += run;
        }
    }
    /* the image area: the pieces of the rectangle right of x 320 */
    vram_store_init();
    for (int pass = 0; pass < 4; pass++) {
        int px0 = pass & 1 ? 0 : (x & 1023), py0 = pass & 2 ? 0 : (y & 511);
        int pw = pass & 1 ? (x & 1023) + w - 1024 : ((x & 1023) + w > 1024 ? 1024 - (x & 1023) : w);
        int ph = pass & 2 ? (y & 511) + h - 512 : ((y & 511) + h > 512 ? 512 - (y & 511) : h);
        if (pw <= 0 || ph <= 0) continue;
        if (px0 < IMG_X0) { pw -= IMG_X0 - px0; px0 = IMG_X0; }
        if (pw > 0) vs_put_piece(px0, py0, pw, ph, row, 0);
    }
}

/* Software draws changed cached tiles in (x, y, w, h): into the image. */
void gsb_vram_written(int x, int y, int w, int h)
{
    (void)x; (void)y; (void)w; (void)h;
    for (int s = 0; s < VT_N; s++)
        if (s_vt_dirty[s]) vt_send(s);
}

/* A palette at (x, y), n entries, from the image: TEXCLUT (CSM2) into
 * *texclut, the CBP returned; 0 when it is not there (the framebuffer
 * area, or a target drew over it: the palette cache serves it). */
static int vram_image_clut(int x, int y, int n, uint64_t *texclut)
{
    if (x < IMG_X0 || x + n > 1024) { s_clut_cache++; return 0; }
    y &= 511;
    for (int tx = x >> 6; tx <= (x + n - 1) >> 6; tx++)
        if (s_tile_gs[(y >> 6) * 16 + tx]) { s_clut_cache++; return 0; }
    s_clut_img++;
    *texclut = GS_SET_TEXCLUT(IMG_FBW, (x - IMG_X0) >> 4, y);
    return IMG_BLK;
}

/* Once: the image cleared (PS1 VRAM starts out black), the cache empty. */
static void vram_store_init(void)
{
    if (s_img_ready) return;
    s_img_ready = 1;
    for (int s = 0; s < VT_N; s++) s_vt_tile[s] = -1;
    static const uint16_t zero[704] __attribute__((aligned(16)));
    for (int y = 0; y < 512; y += 64) img_put(IMG_X0, y, 704, 64, zero, 0);
}

#if defined(AC3_TEST_SCRIPT) && !defined(AC3_NO_VRAM_CHECK)
/* Test builds: a cached clean tile compared with the image now and then. */
static void vram_store_check(void)
{
    static uint32_t frame, next, checked, differ, logged;
    frame++;
    if (frame & 1) return;
    for (int k = 0; k < VT_N; k++) {
        const int s = (int)(next++ % VT_N);
        if (s_vt_tile[s] < 0 || s_vt_dirty[s]) continue;
        const int t = s_vt_tile[s];
        if (s_tile_gs[t]) continue;
        const uint16_t *img = gs_read_raw(GS_SET_BITBLTBUF(IMG_BLK, IMG_FBW, GS_PSM_16, 0, 0, 0), (t & 15) * 64 - IMG_X0, (t >> 4) * 64, 64, 64);
        int bad = -1;
        for (int i = 0; i < 4096; i++) if (img[i] != s_vt[s][i]) { bad = i; break; }
        checked++;
        if (bad >= 0) {
            differ++;
            if (logged++ < 16) rt_log("vram store: tile %d,%d differs at +%d,+%d: image %04x, EE %04x\n",
                                      (t & 15) * 64, (t >> 4) * 64, bad & 63, bad >> 6, img[bad], s_vt[s][bad]);
        }
        break;
    }
    if (frame % 600 == 0)
        rt_log("vram store: %u tiles checked, %u differ; %u tiles read back (%u KB), %u image writes (%u KB); palettes %u from the image, %u cached\n",
               checked, differ, s_vt_reads, s_vt_read_bytes >> 10, s_img_writes, s_img_bytes >> 10, s_clut_img, s_clut_cache);
}
#else
static void vram_store_check(void) {}
#endif

static void vram_image_frame(void)
{
    gsb_vram_written(0, 0, 1024, 512);
    vram_store_check();
}
