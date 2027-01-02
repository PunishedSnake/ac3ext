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
 * side reads: texture pages for the texture cache, StoreImage, copies, the
 * far mesh's texel colours. A
 * tile not cached is fetched from the image or from the target over it (a
 * GS -> EE transfer: the stream drains first); writes go to cached tiles
 * too, so a cached tile never goes stale except where the GS draws, which
 * the tile flags say (s_tile_gs: read back from the target first). A
 * framebuffer tile no target holds (before the first frame is shown) stays
 * in the cache, pinned.
 *
 * Compiled as part of gs_backend.c; not built on its own.
 */


#define VT_N 32
static uint16_t s_vt[VT_N][64 * 64] __attribute__((aligned(64)));
static int8_t   s_vt_tile[VT_N];               /* slot -> tile, -1 free */
static uint32_t s_vt_use[VT_N], s_vt_clock;
static uint8_t  s_vt_pin[VT_N];                /* framebuffer tile with nothing behind it: only here */
static int      s_img_ready, s_movie;
static uint32_t s_img_from_target;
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

/* Small unaligned palette writes expand to a complete pair of cached
 * rows. Replace the payload only while its TEXFLUSH is still the last
 * command in this unsent chain. Any intervening draw, REF or transfer
 * advances s_n. gsb_flush invalidates the offset before buffer reuse. */
static int s_pair_x, s_pair_y, s_pair_data;
static int img_replace_pair(int x, int y, const uint16_t *src)
{
    if (!s_pair_tail || s_pair_tail != s_n || x != s_pair_x || y != s_pair_y) return 0;
    cp16((uint16_t *)&s_pkt[s_cur][s_pair_data], src, 128);
    return 1;
}

/* (x, y, w, h) of the image from src rows (stride in pixels; 0: one row
 * repeated). x and w multiples of 4, the whole qword-aligned in size. */
static void img_put(int x, int y, int w, int h, const uint16_t *src, int stride)
{
    const int pair = w == 64 && h == 2 && stride == 64;
    if (pair && img_replace_pair(x, y, src)) return;
    world_writes_image(x, y, w, h);
    const int max_rows = 4096 / w > 0 ? 4096 / w : 1;     /* 8 KB a packet piece */
    for (int y0 = 0; y0 < h; ) {
        const int rows = h - y0 < max_rows ? h - y0 : max_rows;
        const int qw = (w * rows * 2 + 15) / 16;
        image_begin(GS_SET_BITBLTBUF(0, 0, 0, IMG_BLK, IMG_FBW, GS_PSM_16), x - IMG_X0, y + y0, w, rows, qw);
        if (pair) s_pair_data = s_n;
        uint16_t *d = (uint16_t *)&s_pkt[s_cur][s_n];
        for (int j = 0; j < rows; j++, d += w) cp16(d, src + (size_t)(y0 + j) * stride, w);
        s_n += qw;
        y0 += rows;
    }
    const int buffer = s_cur;
    ad(GS_REG_TEXFLUSH, 0);
    if (pair && buffer == s_cur) {
        s_pair_x = x;
        s_pair_y = y;
        s_pair_tail = s_n;
    }
    s_tex0 = ~0ull;                                       /* (CLD=1: palettes reload at the next TEX0) */
    s_img_writes++;
    s_img_bytes += (uint32_t)(w * h * 2);
}

static inline int img_put_ok(int x, int w, int h) { return !(x & 3) && !(w & 3) && !((w * h) & 7); }

/* A tile must have entered the primary cache as a full clean read,
 * and have remained untouched since. */
static struct { uint32_t version[VT_N]; uint8_t clean[VT_N]; } vt_source;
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
        const int old = s_vt_tile[best];
        if (!s_vt_pin[best] && img_tile(old) && !s_tile_gs[old] &&
            vt_source.clean[best] && vt_source.version[best]==s_tile_ver[old] && !s_movie && !fb_backed(old))
            ep_victim_save(old,s_tile_ver[old],s_vt[best],t);
        vt_source.clean[best]=0;
        s_vt_of[old] = 0;
    }
    s_vt_tile[best] = (int8_t)t;
    s_vt_of[t] = (int8_t)(best + 1);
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
        if (!s_tile_gs[t] && !s_rb_busy) ep_victim_read();
        if (s_tile_gs[t] && !s_rb_busy) target_readback((t & 15) * 64, (t >> 4) * 64, 64, 64);   /* (a target over the image: into it first) */
        const int s = vt_slot_for(t);
        const int clean = !s_tile_gs[t] && !s_rb_busy && !s_movie && !fb_backed(t);
        vt_source.clean[s]=clean;
        vt_source.version[s]=s_tile_ver[t];
        const int restored=clean && ep_victim_take(t,s_tile_ver[t],s_vt[s]);
#ifndef AC3_TEST_SCRIPT
        if (restored) return s_vt[s];
#endif
        const uint16_t *src = gs_read_raw(GS_SET_BITBLTBUF(IMG_BLK, IMG_FBW, GS_PSM_16, 0, 0, 0), (t & 15) * 64 - IMG_X0, (t >> 4) * 64, 64, 64);
#ifdef AC3_TEST_SCRIPT
        /* Test every promoted tile before it can be consumed. */
        if (restored && memcmp(s_vt[s],src,sizeof s_vt[s])) ++ep_stats.victim_bad;
#endif
        memcpy(s_vt[s], src, sizeof s_vt[s]);
        s_vt_reads++;
#ifdef AC3_NATIVE_PS2
        hw_stats.vt_reads++;
#endif
        s_vt_read_bytes += sizeof s_vt[s];
        return s_vt[s];
    }
    const int s = vt_slot_for(t);
    if (!s_rb_busy && fb_backed(t)) {                    /* the target's pixels (written into the slot) */
        memset(s_vt[s], 0, sizeof s_vt[s]);
        target_tile_read(t);
        s_vt_fb_reads++;
#ifdef AC3_NATIVE_PS2
        hw_stats.vt_fb_reads++;
#endif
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
    /* (and the terrain's palettes that are only noted: written while the
     * transfer was open, their own went into the middle of it, and the GIF
     * waited for ever for an end. The menu's page over them, at a pause.) */
    if (s_fr_any) fogpal_ready(x, y, w, h);
    const int tx0 = x >> 6, tx1 = (x + w - 1) >> 6, ty0 = y >> 6, ty1 = (y + h - 1) >> 6;
    for (int ty = ty0; ty <= ty1; ty++)
        for (int tx = tx0; tx <= tx1; tx++) vt_tile((ty & 7) * 16 + (tx & 15));
}

/* A pixel (any): a framebuffer tile nothing holds and not cached reads 0. */
uint16_t vram_px(int x, int y)
{
    x &= 1023; y &= 511;
    const int t = (y >> 6) * 16 + (x >> 6);
    if (t == FP_TILE && s_fr_any && x < FP_X + 16 && s_fr[y - FP_Y]) return fogpal_colours(y - FP_Y)[x - FP_X];
    if (!s_vt_of[t] && !img_tile(t) && !fb_backed(t)) return 0;
    return vt_tile(t)[(y & 63) * 64 + (x & 63)];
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
    if (s_fr_any && fogpal_read(x, y, w, h, dst, stride)) return;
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
void gsb_set_depth24(int on)
{
    /* A movie starts: both CT24 frames black. Their pages are shared with
     * the texture slots the rest of the time, and until the first frame is
     * decoded the screen showed those textures as noise. */
    if (on && !s_movie) {
        for (int f = 0; f < 2; f++) {
            ad(GS_REG_FRAME_2, GS_SET_FRAME(MOV_PAGE(f * 256), MOV_FBW, GS_PSM_24, 0));
            ad(GS_REG_ZBUF_2, GS_SET_ZBUF(400, 2, 1));
            ad(GS_REG_XYOFFSET_2, GS_SET_XYOFFSET(0, 0));
            ad(GS_REG_SCISSOR_2, GS_SET_SCISSOR(0, MOV_FBW * 64 - 1, 0, 255));
            ad(GS_REG_TEST_2, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
            ad(GS_REG_PRIM, GS_SET_PRIM(6, 0, 0, 0, 0, 0, 0, 1, 0));   /* sprite, flat, context 2 */
            ad(GS_REG_RGBAQ, GS_SET_RGBAQ(0, 0, 0, 0x80, 0));
            ad(GS_REG_XYZ2, GS_SET_XYZ(0, 0, 0));
            ad(GS_REG_XYZ2, GS_SET_XYZ((MOV_FBW * 64) << 4, 256 << 4, 0));
        }
        ad(GS_REG_TEXFLUSH, 0);
        state_forget();
    }
    s_movie = on;
}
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
#define HAZE_SLOTS 16                    /* the heat haze's palettes (img_from_target) */
#define HAZE_SLOT0 (CLUT_ROWS * 16 - HAZE_SLOTS)
static void haze_forget(int x, int y, int w, int h);
static int haze_slot_of(int x, int y);
static void vs_put_piece(int x, int y, int w, int h, const uint16_t *src, int stride)
{
    haze_forget(x, y, w, h);
    if (s_fr_any | s_fp_known) fogpal_written(x, y, w, h);
    if (s_movie && x < 480 && !s_rb_busy) {               /* a 24-bit screen (not the old targets read back as it begins) */
        mov_put(x, y, w, h, src, stride);
        if (x + w <= IMG_X0) return;
    }
    /* cached tiles: written through; framebuffer tiles nothing holds: kept here */
    for (int ty = y >> 6; ty <= (y + h - 1) >> 6; ty++)
        for (int tx = x >> 6; tx <= (x + w - 1) >> 6; tx++) {
            const int t = ty * 16 + tx;
            int s = s_vt_of[t] - 1;
            ep_victim_drop(t);
            if (s>=0) vt_source.clean[s]=0;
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
            vt_source.clean[s_vt_of[t]-1]=0;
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

/* A palette at (x, y), n entries, from the image: TEXCLUT (CSM2) into
 * *texclut, the CBP returned; 0 when it is not there (the framebuffer
 * area, or a target drew over it: the palette cache serves it). */
/* Tiles the game copies palettes into while it draws (VRAM -> VRAM copies:
 * the terrain's fog palettes, a set per depth band, rewritten between
 * ordering-table entries): their palettes go through the palette cache,
 * which keys them by their colours. Taken from the image, a band's palette
 * kept the CLUT of the band before wherever the draw state was not set again
 * for an unchanged palette position (batched terrain): looking down, the
 * near ground came out in the far bands' fog colour, untextured. */
static uint8_t s_tile_copied[128];
void gsb_note_copy_dest(int x, int y, int w, int h)
{
    if (w <= 0 || h <= 0) return;
    for (int ty = y >> 6; ty <= (y + h - 1) >> 6; ty++)
        for (int tx = x >> 6; tx <= (x + w - 1) >> 6; tx++) s_tile_copied[(ty & 7) * 16 + (tx & 15)] = 1;
}

static int vram_image_clut(int x, int y, int n, uint64_t *texclut)
{
    if (n == 16) {
        const int k = haze_slot_of(x, y & 511);
        if (k >= 0) { *texclut = GS_SET_TEXCLUT(256 / 64, (HAZE_SLOT0 + k) & 15, (HAZE_SLOT0 + k) >> 4); return CLUT_BLK; }
    }
    if (x < IMG_X0 || x + n > 1024) { s_clut_cache++; return 0; }
    y &= 511;
    for (int tx = x >> 6; tx <= (x + n - 1) >> 6; tx++)
        if (s_tile_gs[(y >> 6) * 16 + tx] || s_tile_copied[(y >> 6) * 16 + tx]) { s_clut_cache++; return 0; }
    s_clut_img++;
    world_reads_image(x, y, n);
    *texclut = GS_SET_TEXCLUT(IMG_FBW, (x - IMG_X0) >> 4, y);
    return IMG_BLK;
}

/* The engines' heat haze: behind every exhaust puff the game copies 16
 * pixels of the picture into a palette (one row of VRAM) and draws the puff
 * through it. Read back to the EE, that was a GS drain per puff, dozens a
 * second with the plane in view (and a GPU sync each in PCSX2's hardware
 * renderers). Drawn by the GS into the image instead, PCSX2's hardware
 * renderers took the image page for a render target and textured the
 * player's aircraft and the sun's flare from that copy: noise and flicker.
 * So the GS draws the 16 colours into one of the palette area's last 16
 * slots (texcache, kept out of its own use), and palette lookups of that
 * position use it (vram_image_clut) until VRAM there is written again.
 * The EE's VRAM never holds those colours: nothing reads them back. */
static struct { int16_t x, y; uint8_t valid; uint32_t used; } s_haze[HAZE_SLOTS];  /* keep palette-copy metadata in ordinary EE RAM */
static uint32_t s_haze_clock;
static uint32_t s_haze_live;     /* a bit for each valid one: most of the time none, and every palette asks */
_Static_assert(HAZE_SLOTS <= 32, "a bit a slot");

static uint32_t s_haze_forgot, s_haze_hits;
static void haze_forget(int x, int y, int w, int h)
{
    for (int i = 0; s_haze_live >> i; i++)
        if (s_haze[i].valid && s_haze[i].y >= y && s_haze[i].y < y + h && s_haze[i].x + 16 > x && s_haze[i].x < x + w)
            s_haze[i].valid = 0, s_haze_live &= ~(1u << i), s_haze_forgot++;
}

static int haze_slot_of(int x, int y)
{
    for (int i = 0; s_haze_live >> i; i++)
        if (s_haze[i].valid && s_haze[i].x == x && s_haze[i].y == y) { s_haze[i].used = ++s_haze_clock; s_haze_hits++; return i; }
    return -1;
}

/* May everything drawn through the 16 colours at (x, y) be blended? The PS1
 * blends the texels with the STP bit and draws the others as they are (PABE,
 * which goes by the texel's alpha). Most palettes for smoke, glows and
 * streaks have no colour without it, so the question need not be asked of
 * each texel. That is the same picture, until somebody filters it: PCSX2's
 * Anisotropic Filtering mixes the alpha at a puff's edge with the nothing
 * around it, and PABE then draws an opaque black rim. 0 if it is not known. */
static struct { int16_t x, y; uint16_t seg; uint8_t set, all; uint32_t tile; } s_blends[32];
static int palette_blends(int x, int y)
{
    y &= 511;
    if (x < 0 || x > 1024 - 16 || (x == 320 && s_fr_any && (unsigned)(y - 256) < 64u)) return 0;
    const int t = (y >> 6) * 16 + (x >> 6);
    if (s_tile_gs[t]) return 0;
    for (int i = 0; s_haze_live >> i; i++) if (s_haze[i].valid && s_haze[i].x == x && s_haze[i].y == y) return 0;
    __typeof__(s_blends[0]) *const m = &s_blends[((unsigned)x >> 4 ^ (unsigned)y * 5u) & 31u];
    const uint16_t seg = (uint16_t)s_seg_ver[y][x >> 4];
    if (!m->set || m->x != x || m->y != y || m->seg != seg || m->tile != s_tile_coarse[t]) {
        uint16_t colour[16];
        vram_read(x, y, 16, 1, colour, 16);
        m->all = 1;
        for (int i = 0; i < 16; i++) if (colour[i] && !(colour[i] & 0x8000)) m->all = 0;
        m->x = (int16_t)x; m->y = (int16_t)y; m->seg = seg; m->tile = s_tile_coarse[t]; m->set = 1;
    }
    return m->all;
}

/* The next few looks, known before the first (gpu.c, draw_records): all of them are
 * taken with the first, side by side, and moved at once. The puffs are then drawn
 * from the picture without one another, a difference nobody sees in a shimmer; but
 * an emulator's graphics card had to hand back 16 pixels for every puff of every
 * sample, 126 times a picture with two afterburners lit, and be waited for. */
static struct { int n, at, slot, t; uint32_t source[16]; } s_looks;
void gsb_looks_ahead(const uint32_t *source, int n)
{
    s_looks.n = n; s_looks.at = 0;
    memcpy(s_looks.source, source, (size_t)n * sizeof *source);
}
static void haze_take(int k, int x, int y)
{
    s_haze[k].x = (int16_t)x; s_haze[k].y = (int16_t)y; s_haze[k].valid = 1; s_haze_live |= 1u << k; s_haze[k].used = ++s_haze_clock;
}

static int img_from_target(int t, int sx, int sy, int dx, int dy, int w, int h, int mask_set)
{
    if (h != 1 || w != 16 || (dx & 15) || dx < IMG_X0 || dx + w > 1024 || dy >= 512 || s_movie) return 0;
    {   int drawn = 0;
        for (int tx = sx >> 6; tx <= (sx + w - 1) >> 6; tx++) drawn |= s_tile_gs[((sy >> 6) & 7) * 16 + (tx & 15)];
        if (!drawn) return 0; }
    if (s_tile_gs[(dy >> 6) * 16 + (dx >> 6)]) return 0;      /* (a target over the image there) */
    /* A new slot for every copy, the least recently used, even when the
     * same palette row was copied to a moment ago (the haze copies every
     * puff to the one row 352,299): with the same palette address again,
     * PCSX2 keeps the palette it already loaded however TEX0 asks (its
     * CLUT cache sees no write to that address in a GS-local copy), and
     * every puff after the first was drawn with the first one's colours:
     * the flame's white in blocks far below it. */
    const int old = haze_slot_of(dx, dy);
    if (old >= 0) { s_haze[old].valid = 0; s_haze_live &= ~(1u << old); }
    const uint32_t source = (uint32_t)(sx | sy << 16);
    if (s_looks.at && s_looks.at < s_looks.n && s_looks.t == t && (s_looks.source[s_looks.at] & 0x1FF03FFu) == source) {
        haze_take(s_looks.slot + s_looks.at++, dx, dy);        /* (taken with the first) */
        draw_begin();
        state_forget();
        return 1;
    }
    int k = old == 0 ? 1 : 0, looks = 1;
    for (int i = 0; i < HAZE_SLOTS; i++)
        if (i != old && (!s_haze[i].valid || (s_haze[k].valid && s_haze[i].used < s_haze[k].used))) k = i;
    if (!s_looks.at && s_looks.n > 1 && (s_looks.source[0] & 0x1FF03FFu) == source) {
        static int next;
        while (looks < s_looks.n && target_holding((int)(s_looks.source[looks] & 1023), (int)(s_looks.source[looks] >> 16 & 511), w, h) == t) ++looks;
        if (next + looks > HAZE_SLOTS) next = 0;
        k = next; next += looks;
        for (int i = k; i < k + looks; ++i) { s_haze[i].valid = 0; s_haze_live &= ~(1u << i); }
        s_looks.n = looks; s_looks.at = 1; s_looks.slot = k; s_looks.t = t;
    } else s_looks.n = 0;
    haze_take(k, dx, dy);
    const int slot = HAZE_SLOT0 + k;
    const HiresTarget *a = &s_hr[t];
    const int px = (slot & 15) * 16, py = slot >> 4;
    /* The 16 pixels drawn into the staging area at 1x (each PS1 pixel's
     * target pixel), then moved into the slot. The PS1's copy sets bit 15
     * of what it writes while the set-mask bit is on (GP0 E6h), as it is
     * for the haze: STP on every colour, so the puff is drawn half
     * transparent over what is behind it. Without it the puffs came out as
     * solid blocks of the flame's white. TEXA keeps the source's own bit
     * otherwise (00h / 80h, black not transparent); FBA sets it. */
    const int c = !world_kept();                            /* (in a world with samples: each one's own picture, context 1: world_screen) */
    if (!c) world_screen();
    ad(GS_REG_TEXFLUSH, 0);
    ad(GS_REG_TEXA, GS_SET_TEXA(0x00, 0, 0x80));
    ad(GS_REG_FRAME_1 + c, GS_SET_FRAME(STAGE_BLK / 32, STAGE_W / 64, GS_PSM_16, 0));
    ad(GS_REG_ZBUF_1 + c, GS_SET_ZBUF(400, 2, 1));         /* (never written) */
    if (c) ad(GS_REG_XYOFFSET_2, GS_SET_XYOFFSET(0, 0));
    ad(GS_REG_SCISSOR_1 + c, GS_SET_SCISSOR(0, 16 * looks - 1, 0, 0));
    ad(GS_REG_TEST_1 + c, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
    ad(GS_REG_FBA_1 + c, mask_set ? 1 : 0);
    ad(GS_REG_PABE, 0);
    ad(GS_REG_DTHE, 0);
    if (c) {
        ad(GS_REG_TEX0_2, GS_SET_TEX0(a->fbp * 32, target_fbw(), T_PSM, 10, 10, 1, 1, 0, 0, 0, 0, 0));   /* (its alpha byte, bit 7 the mask bit) */
        ad(GS_REG_CLAMP_2, GS_SET_CLAMP(0, 0, 0, 0, 0, 0));
    }
    ad(GS_REG_TEX1_1 + c, GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0));
    ad(GS_REG_PRIM, GS_SET_PRIM(6, 0, 1, 0, 0, 0, c, c, 0));      /* sprite, textured (UV or ST), no blending */
    if (!c) ad(GS_REG_RGBAQ, GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, fbits(1.0f)));
    for (int i = 0; i < looks; ++i) {
        if (i) { sx = (int)(s_looks.source[i] & 1023); sy = (int)(s_looks.source[i] >> 16 & 511); }
        const int u0 = sxp(sx - a->x), v0 = syp(sy - a->y), u1 = sxp(sx + w - a->x), v1 = syp(sy + h - a->y), at = 16 * i;
        if (c) {
            ad(GS_REG_UV, GS_SET_UV(u0 << 4, v0 << 4));
            ad(GS_REG_XYZ2, GS_SET_XYZ(at << 4, 0, 0));
            ad(GS_REG_UV, GS_SET_UV(u1 << 4, v1 << 4));
            ad(GS_REG_XYZ2, GS_SET_XYZ((at + 16) << 4, 1 << 4, 0));
        } else {                                            /* (each sample shows the line with its own row: world_screen) */
            const float tex = 1 / 1024.0f, in = 1 / 8.0f;   /* (a little way into the texel) */
            ad(GS_REG_ST, GS_SET_ST(fbits((u0 + in) * tex), fbits((v0 + in - SCREEN_ROW) * tex)));
            ad(GS_REG_XYZ2, GS_SET_XYZ(at << 4, 0, 0));
            ad(GS_REG_ST, GS_SET_ST(fbits((u1 + in) * tex), fbits((v0 + in + SCREEN_ROW) * tex)));
            ad(GS_REG_XYZ2, GS_SET_XYZ((at + 16) << 4, 2 * SCREEN_ROW << 4, 0));
        }
    }
    ad(GS_REG_BITBLTBUF, GS_SET_BITBLTBUF(STAGE_BLK, STAGE_W / 64, GS_PSM_16, CLUT_BLK, 256 / 64, GS_PSM_16));
    ad(GS_REG_TRXPOS, GS_SET_TRXPOS(0, 0, px, py, 0));
    ad(GS_REG_TRXREG, GS_SET_TRXREG(16 * looks, 1));
    ad(GS_REG_TRXDIR, 2);
    ad(GS_REG_TEXFLUSH, 0);
    if (s_texa != ~0ull) ad(GS_REG_TEXA, s_texa);              /* (the fade's TEXA back) */
    state_forget();                                          /* (TEX0 written again: the palette reloaded) */
    s_img_from_target += (uint32_t)looks;
    return 1;
}

#ifdef AC3_SCRIPTED
/* Test builds: the whole PS1 VRAM as the CPU side would read it, into
 * VRAM_<n>.BIN in the game folder (1024x512 little-endian 15-bit). */
#include <stdio.h>
FILE *storage_open_mode(const char *name, const char *mode);
void gsb_debug_dump_vram(unsigned n)
{
    static uint16_t row[1024];
    char name[32];
    snprintf(name, sizeof name, "VRAM_%u.BIN", n);
    FILE *f = storage_open_mode(name, "wb");
    if (!f) return;
    target_readback(0, 0, 1024, 512);
    for (int y = 0; y < 512; y++) { vram_read(0, y, 1024, 1, row, 1024); fwrite(row, 2, 1024, f); }
    fclose(f);
    /* and each render target at its own scale, as the GS drew it (the
     * golden-frame tests compare these: tools/tests/golden_frames.py):
     * TARGET_<n>_<t>.BIN, a 16-byte header (magic "AC3T", width, height,
     * the target's PS1 x, y as 16-bit) then 15-bit pixels */
    for (int t = 0; t < 2; t++) {
        const HiresTarget *h = &s_hr[t];
        if (!h->valid || s_hr_off) continue;
        snprintf(name, sizeof name, "TARGET_%u_%d.BIN", n, t);
        FILE *g = storage_open_mode(name, "wb");
        if (!g) continue;
        const int tw = sxp(h->w), th = syp(h->h);
        const uint16_t hdr[8] = { 0x4341, 0x5433, (uint16_t)tw, (uint16_t)th, (uint16_t)h->x, (uint16_t)h->y, 0, 0 };
        fwrite(hdr, 2, 8, g);
        static uint16_t band[640 * 32];
        for (int y = 0; y < th; y += 32) {
            const int bh = th - y < 32 ? th - y : 32;
            for (int x = 0; x < tw; x += 320) {
                const int bw = tw - x < 320 ? tw - x : 320;
                const uint16_t *src = gs_read_target16(h->fbp, x, y, bw, bh);
                for (int j = 0; j < bh; j++) memcpy(&band[j * 640 + x], src + j * bw, (size_t)bw * 2);
            }
            for (int j = 0; j < bh; j++) fwrite(&band[j * 640], 2, (size_t)tw, g);
        }
        fclose(g);
    }
    state_forget();
    dbg_dump(n);   /* (debug builds: Z buffer and the rest, gs_debug.c) */
}
#endif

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
        if (s_vt_tile[s] < 0 || !img_tile(s_vt_tile[s])) continue;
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
        rt_log("vram store: %u tiles checked, %u differ; tiles read back %u from the image (%u KB), %u from targets; %u pinned, %u lost; %u image writes (%u KB); palettes %u from the image, %u cached; %u copies from targets on the GS (haze: %u used, %u dropped)\n",
               checked, differ, s_vt_reads, s_vt_read_bytes >> 10, s_vt_fb_reads, s_vt_pins, s_vt_lost, s_img_writes, s_img_bytes >> 10, s_clut_img, s_clut_cache, s_img_from_target, s_haze_hits, s_haze_forgot);
}
#else
static void vram_store_check(void) {}
#endif

static void vram_image_frame(void) { vram_store_check(); }
