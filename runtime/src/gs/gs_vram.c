/*
 * gs/gs_vram.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * PS1 VRAM without an EE copy (docs/VRAM_FREE.md). Where its pixels live:
 *
 *   - the texture area (x 320..1023, all 512 lines): a CT16 image in GS
 *     memory (the PS1 pixel is the GS's PSMCT16 pixel), 704x512 at pages
 *     IMG_PAGE.. (88 pages, the top of GS memory in every memory map). CPU
 *     uploads, fills and EE copies are written into it in the GS stream, so
 *     the draws after them see them; palettes are read from it (CSM2).
 *   - the framebuffer area (x 0..319): the render targets (gs_targets.c),
 *     at 2x or more; uploads into it are scaled into them.
 *   - 24-bit screens (movies): two CT24 frames (mov_put below).
 *
 * The EE keeps a cache of 64x64 tiles (VT_N, 8 KB each) for what the CPU
 * side reads: texture pages for the texture cache, the software draws (the
 * radar's work area), StoreImage, copies, the far mesh's texel colours. A
 * tile not cached is fetched from the image or from the target over it (a
 * GS -> EE transfer: the stream drains first); writes go to cached tiles
 * too, so a cached tile never goes stale except where the GS draws, which
 * the tile flags say (s_tile_gs: read back from the target first). A
 * framebuffer tile no target holds (before the first frame is shown) stays
 * in the cache, pinned. The software rasteriser changes cached tiles on the
 * EE (dirty); gpu.c calls gsb_vram_written after each such primitive, which
 * sends them into the image.
 *
 * Compiled as part of gs_backend.c; not built on its own.
 */

#define IMG_X0   320                           /* VRAM x of the image's left edge */
#define IMG_FBW  11                            /* 704 / 64 */
#define IMG_BLK  (IMG_PAGE * 32)

#define VT_N 32
static uint16_t s_vt[VT_N][64 * 64] __attribute__((aligned(64)));
static int8_t   s_vt_tile[VT_N];               /* slot -> tile, -1 free */
static uint32_t s_vt_use[VT_N], s_vt_clock;
static uint8_t  s_vt_dirty[VT_N];              /* image tile changed on the EE, not yet in the image */
static uint8_t  s_vt_pin[VT_N];                /* framebuffer tile with nothing behind it: only here */
static int      s_img_ready, s_movie;
static uint32_t s_vt_reads, s_vt_read_bytes, s_vt_fb_reads, s_img_writes, s_img_bytes, s_clut_img, s_clut_cache, s_vt_pins, s_vt_lost;

static int target_holding(int x, int y, int w, int h);
static inline int fb_backed(int t) { return target_holding((t & 15) * 64, (t >> 4) * 64, 64, 64) >= 0; }

/* n pixels: rows of a tile are short (16..64 pixels), a memcpy call each
 * cost more than the copy */
static inline void cp16(uint16_t *d, const uint16_t *s, int n)
{
    if (!(((uintptr_t)d | (uintptr_t)s | (unsigned)n) & 3) && !((((uintptr_t)d | (uintptr_t)s) & 7))) {
        uint64_t *dq = (uint64_t *)d; const uint64_t *sq = (const uint64_t *)s;
        for (int i = 0; i < n / 4; i++) dq[i] = sq[i];
    } else memcpy(d, s, (size_t)n * 2);
}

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
        for (int j = 0; j < rows; j++, d += w) cp16(d, src + (size_t)(y0 + j) * stride, w);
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
        if (s_vt_tile[s] < 0) { best = s; age = 0; break; }
        if (!s_vt_pin[s] && s_vt_use[s] < age) { age = s_vt_use[s]; best = s; }
    }
    if (best < 0) {                                      /* (all pinned: the oldest goes, its pixels lost) */
        for (int s = 0; s < VT_N; s++) if (best < 0 || s_vt_use[s] < s_vt_use[best]) best = s;
        s_vt_lost++;
    }
    if (s_vt_tile[best] >= 0) {
        if (s_vt_dirty[best]) vt_send(best);
        s_vt_of[s_vt_tile[best]] = 0;
    }
    s_vt_tile[best] = (int8_t)t;
    s_vt_of[t] = (int8_t)(best + 1);
    s_vt_dirty[best] = 0;
    s_vt_pin[best] = 0;
    s_vt_use[best] = ++s_vt_clock;
    return best;
}

static int target_readback(int x, int y, int w, int h);
static void target_tile_read(int t);
static const uint16_t *gs_read_raw(uint64_t bitbltbuf, int ax, int ly, int tw, int th);
static int s_rb_busy;

/* tile t cached on the EE, fetched if it was not: from the image (a
 * texture-area tile), the target over it (a framebuffer tile), or black
 * (a framebuffer tile nothing holds) */
static uint16_t *vt_tile(int t)
{
    const int s0 = s_vt_of[t] - 1;
    if (s0 >= 0) { s_vt_use[s0] = ++s_vt_clock; return s_vt[s0]; }
    if (img_tile(t)) {
        if (s_tile_gs[t] && !s_rb_busy) target_readback((t & 15) * 64, (t >> 4) * 64, 64, 64);   /* (a target over the image: into it first) */
        const int s = vt_slot_for(t);
        const uint16_t *src = gs_read_raw(GS_SET_BITBLTBUF(IMG_BLK, IMG_FBW, GS_PSM_16, 0, 0, 0), (t & 15) * 64 - IMG_X0, (t >> 4) * 64, 64, 64);
        memcpy(s_vt[s], src, sizeof s_vt[s]);
        s_vt_reads++;
        s_vt_read_bytes += sizeof s_vt[s];
        return s_vt[s];
    }
    const int s = vt_slot_for(t);
    if (!s_rb_busy && fb_backed(t)) {                    /* the target's pixels (written into the slot) */
        memset(s_vt[s], 0, sizeof s_vt[s]);
        target_tile_read(t);
        s_vt_fb_reads++;
    } else {
        memset(s_vt[s], 0, sizeof s_vt[s]);
        s_vt_pin[s] = !s_rb_busy;                        /* (written next: only here) */
        if (s_vt_pin[s]) s_vt_pins++;
    }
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
        for (int tx = tx0; tx <= tx1; tx++) vt_tile((ty & 7) * 16 + (tx & 15));
}

/* A pixel (any): a framebuffer tile nothing holds and not cached reads 0. */
uint16_t vram_px(int x, int y)
{
    x &= 1023; y &= 511;
    const int t = (y >> 6) * 16 + (x >> 6);
    if (!s_vt_of[t] && !img_tile(t) && !fb_backed(t)) return 0;
    return vt_tile(t)[(y & 63) * 64 + (x & 63)];
}

/* A pixel the EE changes (software draws); gsb_vram_written afterwards. */
uint16_t *vram_px_w(int x, int y)
{
    x &= 1023; y &= 511;
    const int t = (y >> 6) * 16 + (x >> 6);
    uint16_t *p = vt_tile(t);
    const int s = s_vt_of[t] - 1;
    if (img_tile(t)) s_vt_dirty[s] = 1;
    else if (!fb_backed(t)) s_vt_pin[s] = 1;
    return &p[(y & 63) * 64 + (x & 63)];
}

/* A rectangle (wrapping) into dst. */
void vram_read(int x, int y, int w, int h, uint16_t *dst, int stride)
{
    if (w <= 0 || h <= 0) return;
    x &= 1023; y &= 511;
    if (x + w > 1024 || y + h > 512) {                       /* (wrapping: in pieces) */
        const int rw = x + w <= 1024 ? w : 1024 - x, bh = y + h <= 512 ? h : 512 - y;
        vram_read(x, y, rw, bh, dst, stride);
        if (rw < w) vram_read(0, y, w - rw, bh, dst + rw, stride);
        if (bh < h) {
            vram_read(x, 0, rw, h - bh, dst + (size_t)bh * stride, stride);
            if (rw < w) vram_read(0, 0, w - rw, h - bh, dst + (size_t)bh * stride + rw, stride);
        }
        return;
    }
    for (int ty = y >> 6; ty <= (y + h - 1) >> 6; ty++)
        for (int tx = x >> 6; tx <= (x + w - 1) >> 6; tx++) {
            const int t = ty * 16 + tx;
            const int x0 = x > tx * 64 ? x : tx * 64, x1 = x + w < tx * 64 + 64 ? x + w : tx * 64 + 64;
            const int y0 = y > ty * 64 ? y : ty * 64, y1 = y + h < ty * 64 + 64 ? y + h : ty * 64 + 64;
            uint16_t *d = dst + (size_t)(y0 - y) * stride + (x0 - x);
            if (!s_vt_of[t] && !img_tile(t) && !fb_backed(t)) {
                for (int j = y0; j < y1; j++, d += stride) memset(d, 0, (size_t)(x1 - x0) * 2);
                continue;
            }
            const uint16_t *p = vt_tile(t) + (y0 & 63) * 64 + (x0 & 63);
            for (int j = y0; j < y1; j++, d += stride, p += 64) cp16(d, p, x1 - x0);
        }
}

/* ---- movies: 24-bit screens straight into CT24 frames ----
 * While the display is 24-bit (GP1 08h), what lands in the framebuffer
 * area (x < 480: 320 24-bit pixels) goes into one of two CT24 frames in GS
 * memory, for VRAM rows 0..255 and 256..511 (the movie's double buffer),
 * which are shown (or scaled) from there. AC3's movies only upload whole
 * MDEC columns (x and width multiples of 24) and clear the screen. */
void gsb_set_depth24(int on) { s_movie = on; }
static void mov_put(int x, int y, int w, int h, const uint16_t *src, int stride)
{
    if (x >= 480) return;
    if (x + w > 480) w = 480 - x;
    if (x % 3 || w % 3) {
        static int n; if (n++ < 8) rt_log("gs: 24-bit upload %d,%d %dx%d not on whole pixels: dropped\n", x, y, w, h);
        return;
    }
    const int px = x * 2 / 3, pw = w * 2 / 3, row_bytes = w * 2;
    for (int j = 0; j < h; ) {
        const int vy = y + j;
        int rows = 256 - (vy & 255) < h - j ? 256 - (vy & 255) : h - j;   /* (one frame at a time) */
        const int per = 8192 / row_bytes > 0 ? 8192 / row_bytes : 1;
        if (rows > per) rows = per;
        while (rows > 1 && (row_bytes * rows) & 15) rows--;
        const int qw = (row_bytes * rows + 15) / 16;
        image_begin(GS_SET_BITBLTBUF(0, 0, 0, MOV_PAGE(vy) * 32, MOV_FBW, GS_PSM_24), px, vy & 255, pw, rows, qw);
        uint8_t *d = (uint8_t *)&s_pkt[s_cur][s_n];
        for (int k = 0; k < rows; k++, d += row_bytes) memcpy(d, src + (size_t)(j + k) * stride, (size_t)row_bytes);
        s_n += qw;
        j += rows;
    }
}

/* Pixels into the EE side and the image, nothing else (no versions, no
 * targets): a piece inside 0..1023 x 0..511. gs_only (or NULL): tiles a
 * target holds that a fill leaves to the GS. */
static void vs_put_piece(int x, int y, int w, int h, const uint16_t *src, int stride)
{
    if (s_movie && x < 480 && !s_rb_busy) {               /* a 24-bit screen (not the old targets read back as it begins) */
        mov_put(x, y, w, h, src, stride);
        if (x + w <= IMG_X0) return;
    }
    /* cached tiles: written through; framebuffer tiles nothing holds: kept here */
    for (int ty = y >> 6; ty <= (y + h - 1) >> 6; ty++)
        for (int tx = x >> 6; tx <= (x + w - 1) >> 6; tx++) {
            const int t = ty * 16 + tx;
            int s = s_vt_of[t] - 1;
            if (s < 0) {
                if (img_tile(t) || s_movie || s_rb_busy || fb_backed(t)) continue;
                vt_tile(t);                                     /* (black, pinned) */
                s = s_vt_of[t] - 1;
            }
            const int x0 = x > tx * 64 ? x : tx * 64, x1 = x + w < tx * 64 + 64 ? x + w : tx * 64 + 64;
            const int y0 = y > ty * 64 ? y : ty * 64, y1 = y + h < ty * 64 + 64 ? y + h : ty * 64 + 64;
            for (int j = y0; j < y1; j++)
                cp16(&s_vt[s][(j & 63) * 64 + (x0 & 63)], src + (size_t)(j - y) * stride + (x0 - x), x1 - x0);
        }
    if (x + w <= IMG_X0) return;
    if (x < IMG_X0) { src += IMG_X0 - x; w -= IMG_X0 - x; x = IMG_X0; }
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

/* The targets went: framebuffer tiles cached on the EE hold the only copy. */
static void vt_pin_unbacked(void)
{
    for (int s = 0; s < VT_N; s++)
        if (s_vt_tile[s] >= 0 && !img_tile(s_vt_tile[s]) && !fb_backed(s_vt_tile[s])) s_vt_pin[s] = 1;
}

/* A target now holds these framebuffer tiles (it was made from them): they
 * need not stay on the EE. */
static void vt_unpin_backed(void)
{
    for (int s = 0; s < VT_N; s++)
        if (s_vt_pin[s] && fb_backed(s_vt_tile[s])) s_vt_pin[s] = 0;
}

/* A fill (GP0 02h; the targets get theirs from gsb_fill): tiles in gs_only
 * (whole tiles inside a target) are left to the GS. */
void vram_fill(int x, int y, int w, int h, uint16_t px, const uint16_t gs_only[8])
{
    static uint16_t row[1024] __attribute__((aligned(16)));
    for (int i = 0; i < w && i < 1024; i++) row[i] = px;
    vram_store_init();
    for (int pass = 0; pass < 4; pass++) {                    /* (wrapping) */
        int px0 = pass & 1 ? 0 : (x & 1023), py0 = pass & 2 ? 0 : (y & 511);
        int pw = pass & 1 ? (x & 1023) + w - 1024 : ((x & 1023) + w > 1024 ? 1024 - (x & 1023) : w);
        int ph = pass & 2 ? (y & 511) + h - 512 : ((y & 511) + h > 512 ? 512 - (y & 511) : h);
        if (pw <= 0 || ph <= 0) continue;
        /* tile by tile, skipping the GS-only ones */
        for (int ty = py0 >> 6; ty <= (py0 + ph - 1) >> 6; ty++)
            for (int tx = px0 >> 6; tx <= (px0 + pw - 1) >> 6; tx++) {
                if ((gs_only[ty] >> tx) & 1) continue;
                const int x0 = px0 > tx * 64 ? px0 : tx * 64, x1 = px0 + pw < tx * 64 + 64 ? px0 + pw : tx * 64 + 64;
                const int y0 = py0 > ty * 64 ? py0 : ty * 64, y1 = py0 + ph < ty * 64 + 64 ? py0 + ph : ty * 64 + 64;
                vs_put_piece(x0, y0, x1 - x0, y1 - y0, row, 0);
            }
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
        if (s_vt_tile[s] < 0 || s_vt_dirty[s] || !img_tile(s_vt_tile[s])) continue;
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
        rt_log("vram store: %u tiles checked, %u differ; tiles read back %u from the image (%u KB), %u from targets; %u pinned, %u lost; %u image writes (%u KB); palettes %u from the image, %u cached\n",
               checked, differ, s_vt_reads, s_vt_read_bytes >> 10, s_vt_fb_reads, s_vt_pins, s_vt_lost, s_img_writes, s_img_bytes >> 10, s_clut_img, s_clut_cache);
}
#else
static void vram_store_check(void) {}
#endif

static void vram_image_frame(void)
{
    gsb_vram_written(0, 0, 1024, 512);
    vram_store_check();
}
