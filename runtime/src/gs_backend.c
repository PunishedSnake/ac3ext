/* GS-native PS1 GPU backend (EE build).
 *
 * PS1 VRAM lives in GS memory as a 1024x512 PSMCT16 buffer (1 MB at page 0).
 * A PSMCT16 pixel has the PS1 bit layout (5:5:5 + top bit), so:
 *   - every primitive draws straight into that buffer (FRAME = the mirror),
 *   - 15-bit textures and render-to-texture sample the same buffer,
 *   - the display reads the PS1 framebuffer in place (no per-frame upload).
 * 4/8-bit CLUT textures: a PS1 texture page's index bytes are the GS
 * PSMT4/PSMT8 byte layout, so the page uploads raw (from the EE-side VRAM
 * copy, which tracks CPU uploads, fills and copies) into a texture cache;
 * palettes load straight from the mirror (TEX0 CSM2: CLUT X in units of 16
 * pixels, the PS1 CLUT addressing).
 *
 * PS1 rules mapped to GS features:
 *   texel 0000h transparent      TEXA AEM=1 (black with A=0 -> alpha 0) + alpha test
 *   STP texels blend, others not PABE (blend only when alpha MSB set): TA1=80h, TA0=40h
 *   semi-transparency modes 0-3  ALPHA with FIX = 40h/80h/80h/20h
 *   mask set / mask check        FBA / DATE (DATM=0)
 *   texture window               CLAMP REGION_REPEAT
 *   dithering                    DTHE with the PS1 matrix in DIMX
 *   draw area / offset           SCISSOR / vertex offset
 * The EE-side VRAM copy (g_vram) stays authoritative for CPU-written data
 * (CLUT texture pages, 24-bit FMV display, VRAM->CPU reads).
 */
#ifdef _EE
#include <string.h>
#include <kernel.h>
#include <dma.h>
#include <gs_gp.h>
#include <gs_privileged.h>
#include <gs_psm.h>
#include "ac3rt.h"
#include "devices.h"
#include "gpu_internal.h"
#include "ac3/zone.h"
#include "gs_backend.h"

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
#define TEXC_SLOTS     28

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
static int s_hr_off;                 /* 24-bit display: the FMV overwrote the targets */
static int s_hr_cur = -1;            /* target of the current draw state */
static uint64_t s_scissor2 = ~0ull;
static void hires_select(int clip_x0, int clip_y0, int clip_x1, int clip_y1);
static void hires_resolve(int x, int y, int w, int h);
#endif

static inline void set_reg(uint64_t reg, uint64_t val, uint64_t *shadow)
{
    if (*shadow != val) {
        *shadow = val;
        ad(reg, val);
#ifdef AC3_GS_HIRES
        /* the same state for context 2 (scissor is set per target instead) */
        if (reg == GS_REG_TEX0_1 || reg == GS_REG_CLAMP_1 || reg == GS_REG_TEST_1 || reg == GS_REG_ALPHA_1)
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

/* ---- texture cache for 4/8-bit pages ---- */
typedef struct { int tpx, tpy, depth; uint32_t ver; uint32_t used; int valid; } TexSlot;
static TexSlot s_slots[TEXC_SLOTS];
static uint32_t s_use_clock;
static uint32_t s_warn_gs_texture;

static uint32_t page_version(int tpx, int tpy, int depth)
{
    int cols = depth == 0 ? 1 : 2;
    uint32_t v = 0;
    for (int ty = 0; ty < 4; ty++)
        for (int c = 0; c < cols; c++) {
            int t = ((tpy >> 6) + ty) % 8 * 16 + ((tpx >> 6) + c) % 16;
            v = v * 31 + s_tile_ver[t];
            if (t < 64) s_marked_lo &= ~(1u << t); else s_marked_hi &= ~(1u << (t - 64));   /* observed */
            if (s_tile_gs[t]) {                             /* rendered by the GS: fetch it first */
                if (s_warn_gs_texture++ < 4) rt_log("gs: CLUT texture page %d,%d reads GS-rendered tile %d back\n", tpx, tpy, t);
                readback_tile(t);
            }
        }
    return v;
}

/* Returns the GS block address of a cached 256x256 index texture for the page. */
static void page_mask(int tpx, int tpy, int depth, uint32_t *lo, uint32_t *hi)
{
    *lo = *hi = 0;
    for (int ty = 0; ty < 4; ty++)
        for (int c = 0; c < (depth == 0 ? 1 : 2); c++) {
            int t = ((tpy >> 6) + ty) % 8 * 16 + ((tpx >> 6) + c) % 16;
            if (t < 64) *lo |= 1u << t; else *hi |= 1u << (t - 64);
        }
}

static int texture_slot_lookup(int tpx, int tpy, int depth);
static int texture_slot(int tpx, int tpy, int depth)
{
    ZONE(Z_G_TEX);
    for (int m = 0; m < TMEMO_N; m++)
        if (s_tmemos[m].valid && s_tmemos[m].tpx == tpx && s_tmemos[m].tpy == tpy && s_tmemos[m].depth == depth) {
            s_slots[s_tmemos[m].slot].used = ++s_use_clock;
            return s_tmemos[m].blk;
        }
    int blk = texture_slot_lookup(tpx, tpy, depth);
    const int slot = (blk - TEXC_BLOCK0) / TEXC_SLOT_BLKS;
    for (int m = 0; m < TMEMO_N; m++)          /* a reloaded slot no longer holds what others noted */
        if (s_tmemos[m].valid && s_tmemos[m].slot == slot) s_tmemos[m].valid = 0;
    int m = s_tmemo_next;
    s_tmemo_next = (s_tmemo_next + 1) % TMEMO_N;
    s_tmemos[m].tpx = tpx; s_tmemos[m].tpy = tpy; s_tmemos[m].depth = depth; s_tmemos[m].blk = blk;
    s_tmemos[m].slot = slot;
    page_mask(tpx, tpy, depth, &s_tmemos[m].lo, &s_tmemos[m].hi);
    s_tmemos[m].valid = 1;
    return blk;
}

static int texture_slot_lookup(int tpx, int tpy, int depth)
{
    uint32_t ver = page_version(tpx, tpy, depth);
    int lru = -1;
    for (int i = 0; i < TEXC_SLOTS; i++) {
        TexSlot *s = &s_slots[i];
        if (s->valid && s->tpx == tpx && s->tpy == tpy && s->depth == depth) {
            if (s->ver == ver) { s->used = ++s_use_clock; return TEXC_BLOCK0 + i * TEXC_SLOT_BLKS; }
            lru = i;                                         /* stale: reload in place */
            break;
        }
    }
    if (lru < 0) {
        lru = 0;
        for (int i = 0; i < TEXC_SLOTS; i++) {
            if (!s_slots[i].valid) { lru = i; break; }
            if (s_slots[i].used < s_slots[lru].used) lru = i;
        }
    }
    TexSlot *s = &s_slots[lru];
    s->tpx = tpx; s->tpy = tpy; s->depth = depth; s->ver = ver; s->valid = 1; s->used = ++s_use_clock;
    int blk = TEXC_BLOCK0 + lru * TEXC_SLOT_BLKS;
    /* 256 rows of 128 (PSMT4) or 256 (PSMT8) bytes, straight from the VRAM rows */
    int row_bytes = depth == 0 ? 128 : 256;
    int psm = depth == 0 ? GS_PSM_4 : GS_PSM_8;
    for (int half = 0; half < 2; half++) {                  /* two 128-row chunks keep packets small */
        int qw = row_bytes * 128 / 16;
        image_begin(GS_SET_BITBLTBUF(0, 0, 0, blk, 4, psm), 0, half * 128, 256, 128, qw);
        uint8_t *d = (uint8_t *)&s_pkt[s_cur][s_n];
        for (int j = 0; j < 128; j++) {
            int vy = (tpy + half * 128 + j) & 511;
            const uint16_t *row = &g_vram[vy * 1024];
            int hw = row_bytes / 2;
            if (tpx + hw <= 1024) memcpy(d, &row[tpx], (size_t)row_bytes);
            else for (int k = 0; k < hw; k++) ((uint16_t *)d)[k] = row[(tpx + k) & 1023];
            d += row_bytes;
        }
        s_n += qw;
    }
    ad(GS_REG_TEXFLUSH, 0);
    return blk;
}

/* Widescreen HUD: GS X coordinates (12.4, offset 1024) squeezed around the
 * screen centre while the GPU draws the HUD part of the list. */
static int s_sq, s_sq_c, s_sq_part, s_sq_cx;
static inline void squeeze_begin(const RasterState *rs)
{
    int c;
    s_sq = gpu_hud_squeeze(rs, &c, &s_sq_part);
    s_sq_cx = c;
    s_sq_c = (c + 1024) << 4;
}

/* The draw area (scissor) X range: squeezed with the HUD when it clips a
 * panel (the radar map is cut to its frame this way). */
static inline int clip_x0_of(const RasterState *rs)
{
    if (!s_sq || !s_sq_part) return rs->clip_x0;
    return s_sq_cx + (int)(((int64_t)(rs->clip_x0 - s_sq_cx) * s_sq) >> 16);
}
static inline int clip_x1_of(const RasterState *rs)
{
    if (!s_sq || !s_sq_part) return rs->clip_x1;
    return s_sq_cx + (int)(((int64_t)(rs->clip_x1 + 1 - s_sq_cx) * s_sq + 0xFFFF) >> 16) - 1;
}
static inline int sqx(int x16)
{
    return s_sq ? s_sq_c + (int)(((int64_t)(x16 - s_sq_c) * s_sq) >> 16) : x16;
}

/* ---- primitive state ---- */
typedef struct { int textured, raw, semi, gouraud, dither_ok; int tpx, tpy, depth, clutx, cluty, fade; } PrimState;

static void apply_state(const RasterState *rs, const PrimState *p, int sprite)
{
    ZONE(Z_G_STATE);
    /* draw area -> scissor (mirror coordinates) */
    const int cx0 = clip_x0_of(rs), cx1 = clip_x1_of(rs);
    set_reg(GS_REG_SCISSOR_1, GS_SET_SCISSOR(cx0, cx1, rs->clip_y0, rs->clip_y1), &s_scissor);
#ifdef AC3_GS_HIRES
    if (p->textured) {
        int tw = p->depth == 0 ? 64 : p->depth == 1 ? 128 : 256;
        hires_sync_mirror(p->tpx, p->tpy, tw, 256);
        hires_sync_mirror(p->clutx, p->cluty, p->depth == 1 ? 256 : 16, 1);
    }
    hires_select(cx0, rs->clip_y0, cx1, rs->clip_y1);
    if (s_hr_draw < 0)   /* a 1x draw where a twin may be ahead of the mirror */
        hires_sync_mirror(cx0, rs->clip_y0, cx1 - cx0 + 1, rs->clip_y1 - rs->clip_y0 + 1);
    set_reg(GS_REG_SCISSOR_1, GS_SET_SCISSOR(cx0, cx1, rs->clip_y0, rs->clip_y1), &s_scissor);
#endif
    set_flag(GS_REG_FBA, rs->mask_set, &s_fba);
    set_flag(GS_REG_DTHE, (!sprite && p->dither_ok) ? 1 : 0, &s_dthe);

    if (p->textured) {
        uint64_t tex0;
        int tfx = p->raw ? 1 : 0;                           /* 0 MODULATE, 1 DECAL */
        if (p->depth >= 2) {
            need_texflush_for(p->tpx, p->tpy, 256, 256);
            tex0 = GS_SET_TEX0(MIRROR_FBP * 32, 16, GS_PSM_16, 10, 9, 1, tfx, 0, 0, 0, 0, 0);
            set_reg(GS_REG_CLAMP_1, GS_SET_CLAMP(1, 1, 0, 0, 0, 0), &s_clamp);   /* clamp: page coords are absolute */
        } else {
            int blk = texture_slot(p->tpx, p->tpy, p->depth);
            need_texflush_for(p->clutx, p->cluty, p->depth == 0 ? 16 : 256, 1);
            int psm = p->depth == 0 ? GS_PSM_4 : GS_PSM_8;
            tex0 = GS_SET_TEX0(blk, 4, psm, 8, 8, 1, tfx, MIRROR_FBP * 32, GS_PSM_16, 1, 0, 1);
            set_reg(GS_REG_TEXCLUT, GS_SET_TEXCLUT(16, p->clutx >> 4, p->cluty), &s_texclut);
            if (rs->tw_mask_x || rs->tw_mask_y) {
                int minu = ~(rs->tw_mask_x * 8) & 0xFF, maxu = (rs->tw_off_x & rs->tw_mask_x) * 8;
                int minv = ~(rs->tw_mask_y * 8) & 0xFF, maxv = (rs->tw_off_y & rs->tw_mask_y) * 8;
                set_reg(GS_REG_CLAMP_1, GS_SET_CLAMP(3, 3, minu, maxu, minv, maxv), &s_clamp);
            } else {
                set_reg(GS_REG_CLAMP_1, GS_SET_CLAMP(0, 0, 0, 0, 0, 0), &s_clamp);  /* repeat within the page */
            }
            /* CLD=1 reloads the CLUT on every TEX0 write: rewrite when the palette may have changed */
            if (!s_cmemo.valid || s_cmemo.x != p->clutx || s_cmemo.y != p->cluty || s_cmemo.depth != p->depth) {
                s_tex0 = ~0ull;
                s_cmemo.x = p->clutx; s_cmemo.y = p->cluty; s_cmemo.depth = p->depth;
                s_cmemo.lo = s_cmemo.hi = 0;
                int w = p->depth == 0 ? 16 : 256;
                for (int tx = p->clutx >> 6; tx <= ((p->clutx + w - 1) >> 6) && tx < 16; tx++) {
                    int t = ((p->cluty >> 6) & 7) * 16 + tx;
                    if (t < 64) s_cmemo.lo |= 1u << t; else s_cmemo.hi |= 1u << (t - 64);
                }
                s_cmemo.valid = 1;
            }
        }
        set_reg(GS_REG_TEX0_1, tex0, &s_tex0);
        /* discard transparent texels (alpha 0) */
        set_reg(GS_REG_TEST_1, GS_SET_TEST(1, 6, 0, 0, rs->mask_check, 0, 1, 1), &s_test);   /* ATST GREATER 0 */
        set_flag(GS_REG_PABE, 1, &s_pabe);
    } else {
        set_reg(GS_REG_TEST_1, GS_SET_TEST(0, 0, 0, 0, rs->mask_check, 0, 1, 1), &s_test);
        set_flag(GS_REG_PABE, 0, &s_pabe);
    }
    if (p->semi) {
        static const uint64_t modes[4] = {
            GS_SET_ALPHA(0, 1, 2, 1, 0x40), GS_SET_ALPHA(0, 2, 2, 1, 0x80),
            GS_SET_ALPHA(1, 0, 2, 2, 0x80), GS_SET_ALPHA(0, 2, 2, 1, 0x20) };
        set_reg(GS_REG_ALPHA_1, modes[rs->semi_mode & 3], &s_alpha);
    } else if (p->fade) {          /* fade: Cs * f + Cd * (1 - f), every pixel */
        set_reg(GS_REG_ALPHA_1, GS_SET_ALPHA(0, 1, 2, 1, p->fade), &s_alpha);
        set_flag(GS_REG_PABE, 0, &s_pabe);
    }
}

static inline uint64_t prim_bits(int type, const PrimState *p)
{
    return GS_SET_PRIM(type, p->gouraud, p->textured, 0, p->semi || p->fade, 0, 1, 0, 0);
}

static inline int sx11(uint32_t w) { return (int32_t)(w << 21) >> 21; }

static int s_mirrored;
void gsb_set_mirrored(int on) { s_mirrored = on; }

/* a draw the EE copy also gets: textures / CLUTs there change, nothing goes stale */
static void tile_both_draw(int t)
{
    s_tile_ver[t]++;
    mark_tex_dirty(t);
    tile_changed(t);
}

static void mark_drawn(const RasterState *rs)
{
    static int kx0 = -1, ky0, kx1, ky1;
    static uint32_t mlo, mhi;
    if (rs->clip_x0 != kx0 || rs->clip_y0 != ky0 || rs->clip_x1 != kx1 || rs->clip_y1 != ky1) {
        kx0 = rs->clip_x0; ky0 = rs->clip_y0; kx1 = rs->clip_x1; ky1 = rs->clip_y1;
        mlo = mhi = 0;
        if (kx1 >= kx0 && ky1 >= ky0) {
            int tx0 = (kx0 & 1023) >> 6, ty0 = (ky0 & 511) >> 6, tx1 = (kx1 & 1023) >> 6, ty1 = (ky1 & 511) >> 6;
            if (kx1 - kx0 + 1 + kx0 > 1024) { tx0 = 0; tx1 = 15; }
            if (ky1 - ky0 + 1 + ky0 > 512) { ty0 = 0; ty1 = 7; }
            for (int ty = ty0; ty <= ty1; ty++)
                for (int tx = tx0; tx <= tx1; tx++) { int t = ty * 16 + tx; if (t < 64) mlo |= 1u << t; else mhi |= 1u << (t - 64); }
        }
    }
    if (s_mirrored) {                                       /* rare (24-bit screens): no shortcut */
        for (int t = 0; t < 128; t++) if (in_mask(t, mlo, mhi)) tile_both_draw(t);
        return;
    }
    uint32_t nlo = mlo & ~s_marked_lo, nhi = mhi & ~s_marked_hi;
    if (!(nlo | nhi)) return;
    for (int t = 0; t < 128; t++) if (in_mask(t, nlo, nhi)) tile_gs_draw(t, 0, NULL);
    s_marked_lo |= mlo; s_marked_hi |= mhi;
}

#ifdef AC3_GS_HIRES
static inline uint64_t xyz_2x(uint64_t v)
{
    uint64_t x = v & 0xFFFF, y = (v >> 16) & 0xFFFF;
    x = (2 * x - (1024 << 4)) & 0xFFFF;
    y = (2 * y - (1024 << 4)) & 0xFFFF;
    return (v & ~0xFFFFFFFFull) | (y << 16) | x;
}

/* Context 2 now draws into target t (frame, offset, scissor). */
static void hires_bind(int t, int cx0, int cy0, int cx1, int cy1)
{
    const HiresTarget *h = &s_hr[t];
    if (s_hr_cur != t) {
        s_hr_cur = t;
        ad(GS_REG_FRAME_2, GS_SET_FRAME(h->fbp, 10, GS_PSM_16, 0));
        ad(GS_REG_XYOFFSET_2, GS_SET_XYOFFSET((1024 + 2 * h->x) << 4, (1024 + 2 * h->y) << 4));
        s_scissor2 = ~0ull;
    }
    int x0 = 2 * (cx0 - h->x), x1 = 2 * (cx1 - h->x) + 1, y0 = 2 * (cy0 - h->y), y1 = 2 * (cy1 - h->y) + 1;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > 2 * h->w - 1) x1 = 2 * h->w - 1;
    if (y1 > 2 * h->h - 1) y1 = 2 * h->h - 1;
    uint64_t sc = GS_SET_SCISSOR(x0, x1, y0, y1);
    if (sc != s_scissor2) { s_scissor2 = sc; ad(GS_REG_SCISSOR_2, sc); }
}

static int hires_target_of(int x0, int y0, int x1, int y1)
{
    for (int t = 0; t < 2; t++) {
        const HiresTarget *h = &s_hr[t];
        if (h->valid && !s_hr_off && x0 >= h->x && y0 >= h->y && x1 < h->x + h->w && y1 < h->y + h->h) return t;
    }
    return -1;
}

/* Draw state for a primitive with this clip rect (s_hr_draw: -1 = no twin). */
static void hires_select(int cx0, int cy0, int cx1, int cy1)
{
    s_hr_draw = hires_target_of(cx0, cy0, cx1, cy1);
    if (s_hr_draw >= 0) hires_bind(s_hr_draw, cx0, cy0, cx1, cy1);
}

/* Turns the primitive written since (buf, start) into a context 2 draw at 2x:
 * it is drawn only into the twin, and the twin's region of the 1x mirror is
 * stale until something reads it (hires_sync_mirror). */
static void hires_dup(int buf, int start)
{
    if (s_hr_draw < 0 || buf != s_cur || start > s_n || (s_tag >= start)) return;
    for (int i = start; i < s_n; i++) {
        qword *q = &s_pkt[s_cur][i];
        uint64_t reg = q->hi & 0xFF;
        if (reg == GS_REG_PRIM) q->lo |= 1ull << 9;                       /* CTXT = 2 */
        else if (reg == GS_REG_XYZ2 || reg == GS_REG_XYZ3) q->lo = xyz_2x(q->lo);
    }
    s_hr[s_hr_draw].stale = 1;
}

/* Brings the 1x mirror up to date where (x, y, w, h) overlaps a stale twin:
 * the twin scaled down by 2 into it. Needed before the region is used as a
 * texture, copied, read back by the EE, shown 1x or drawn into at 1x. */
static uint64_t s_tex1_dummy;
static void hires_sync_mirror(int x, int y, int w, int h)
{
    ZONE(Z_G_SYNC);
    for (int t = 0; t < 2; t++) {
        HiresTarget *r = &s_hr[t];
        if (!r->valid || !r->stale || x >= r->x + r->w || r->x >= x + w || y >= r->y + r->h || r->y >= y + h) continue;
        r->stale = 0;
        ad(GS_REG_TEXFLUSH, 0);
        ad(GS_REG_SCISSOR_1, GS_SET_SCISSOR(r->x, r->x + r->w - 1, r->y, r->y + r->h - 1));
        ad(GS_REG_TEX0_1, GS_SET_TEX0(r->fbp * 32, 10, GS_PSM_16, 10, 9, 1, 1, 0, 0, 0, 0, 0));
        ad(GS_REG_CLAMP_1, GS_SET_CLAMP(1, 1, 0, 0, 0, 0));
        ad(GS_REG_TEST_1, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
        ad(GS_REG_FBA_1, 0);
        ad(GS_REG_PABE, 0);
        ad(GS_REG_DTHE, 0);
        ad(GS_REG_PRIM, GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 0, 0));
        ad(GS_REG_RGBAQ, GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0));
        ad(GS_REG_UV, GS_SET_UV(0, 0));
        ad(GS_REG_XYZ2, GS_SET_XYZ((r->x + 1024) << 4, (r->y + 1024) << 4, 0));
        ad(GS_REG_UV, GS_SET_UV((2 * r->w) << 4, (2 * r->h) << 4));
        ad(GS_REG_XYZ2, GS_SET_XYZ((r->x + r->w + 1024) << 4, (r->y + r->h + 1024) << 4, 0));
        tiles_rect(r->x, r->y, r->w, r->h, tile_gs_draw, NULL);
        /* context 1 state is unknown now: re-emit everything next time */
        s_tex0 = s_clamp = s_test = s_alpha = s_scissor = ~0ull;
        s_fba = s_dthe = s_pabe = -1;
        (void)s_tex1_dummy;
    }
}

/* Scales a mirror rectangle into every twin it touches (after uploads and
 * copies, which only the 1x mirror received). */
static void hires_resolve(int x, int y, int w, int h)
{
    int any = 0;
    for (int t = 0; t < 2; t++) {
        const HiresTarget *r = &s_hr[t];
        if (!r->valid || s_hr_off) continue;
        int x0 = x > r->x ? x : r->x, y0 = y > r->y ? y : r->y;
        int x1 = (x + w < r->x + r->w ? x + w : r->x + r->w), y1 = (y + h < r->y + r->h ? y + h : r->y + r->h);
        if (x1 <= x0 || y1 <= y0) continue;
        if (!any) {
            ad(GS_REG_TEXFLUSH, 0);
            ad(GS_REG_TEX0_2, GS_SET_TEX0(MIRROR_FBP * 32, 16, GS_PSM_16, 10, 9, 1, 1, 0, 0, 0, 0, 0));
            ad(GS_REG_CLAMP_2, GS_SET_CLAMP(1, 1, 0, 0, 0, 0));
            ad(GS_REG_TEST_2, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
            ad(GS_REG_FBA_2, 0);
            any = 1;
        }
        hires_bind(t, r->x, r->y, r->x + r->w - 1, r->y + r->h - 1);
        ad(GS_REG_PRIM, GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 1, 0));
        ad(GS_REG_RGBAQ, GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0));
        ad(GS_REG_UV, GS_SET_UV(x0 << 4, y0 << 4));
        ad(GS_REG_XYZ2, xyz_2x(GS_SET_XYZ((x0 + 1024) << 4, (y0 + 1024) << 4, 0)));
        ad(GS_REG_UV, GS_SET_UV(x1 << 4, y1 << 4));
        ad(GS_REG_XYZ2, xyz_2x(GS_SET_XYZ((x1 + 1024) << 4, (y1 + 1024) << 4, 0)));
    }
    if (any) {   /* context 2 follows context 1's state again */
        if (s_tex0 != ~0ull) ad(GS_REG_TEX0_2, s_tex0);
        if (s_clamp != ~0ull) ad(GS_REG_CLAMP_2, s_clamp);
        if (s_test != ~0ull) ad(GS_REG_TEST_2, s_test);
        if (s_fba >= 0) ad(GS_REG_FBA_2, (uint64_t)s_fba);
        s_hr_draw = -1;
    }
}
#define HIRES_BEGIN int hr_buf = s_cur, hr_start = s_n
#define HIRES_END() hires_dup(hr_buf, hr_start)
#else
#define HIRES_BEGIN do { } while (0)
#define HIRES_END() do { } while (0)
#endif

/* Sub-pixel vertex fractions from the GTE (game/platform/gte.c in the native
 * build); none elsewhere. */
__attribute__((weak)) int subpixel_lookup(uint32_t xy, int *fx, int *fy) { (void)xy; (void)fx; (void)fy; return 0; }
__attribute__((weak)) int gte_packet_frac(uint32_t cmd_addr, int i, int *fx, int *fy) { (void)cmd_addr; (void)i; (void)fx; (void)fy; return 0; }
extern uint32_t g_gpu_cmd_addr;

/* ---- fades ----
 * Explicit (far terrain from the GPU front end) or by depth for the game's
 * own terrain tiles (the GTE keeps each terrain vertex's SZ): a tile whose
 * centre just crossed the cut has its nearest corner about FADE_REACH in
 * front of it, so polygons are gone from there on and fully drawn
 * FADE_LENGTH nearer, and tiles appear gradually instead of as squares. */
#define FADE_REACH  1500
#define FADE_VERTEX 255     /* fade marker: per-vertex alpha instead of FIX */
#define FADE_LENGTH 6000
__attribute__((weak)) int gte_poly_notes(uint32_t cmd_addr, const uint32_t *xy, int n, int *fx, int *fy, int *zmax)
{
    (void)cmd_addr; (void)xy; (void)n; (void)fx; (void)fy;
    *zmax = -1;
    return 0;
}
static int s_fade, s_tfade_end;
void gsb_set_fade(int alpha) { s_fade = alpha; }
static int s_band[3][2];
void gsb_set_fade_band(int band, int start, int end)
{
    if (band > 0 && band < 3) { s_band[band][0] = start; s_band[band][1] = end; }
}
void gsb_set_terrain_fade(int cut)
{
    s_tfade_end = cut ? cut - FADE_REACH : 0;
    gsb_set_fade_band(1, cut ? s_tfade_end - FADE_LENGTH : 0, s_tfade_end);
}

/* 0 = opaque, -1 = invisible, else alpha 1..127, for a terrain polygon whose
 * farthest vertex has depth zmax */
static int terrain_fade_z(int zmax)
{
    if (zmax <= s_tfade_end - FADE_LENGTH) return 0;
    if (zmax >= s_tfade_end) return -1;
    int a = (s_tfade_end - zmax) * 128 / FADE_LENGTH;
    return a < 1 ? 1 : a > 127 ? 0 : a;
}

/* ---- primitives ---- */
static int s_dither;
void gsb_set_dither(int on) { s_dither = on; }

void gsb_polygon(RasterState *rs, const uint32_t *cmd)
{
    ZONE(Z_G_POLY);
    uint32_t op = cmd[0] >> 24;
    int quad = (op & 0x08) != 0, tex = (op & 0x04) != 0, g = (op & 0x10) != 0;
    int n = quad ? 4 : 3;
    PrimState p = { tex, tex && (op & 0x01), (op & 0x02) != 0, g, 0, 0, 0, 0, 0, 0 };
    int vx[4], vy[4], vu[4] = { 0 }, vv[4] = { 0 }, fx[4] = { 0 }, fy[4] = { 0 };
    uint32_t col[4], xys[4];
    int k = 1, found, tz = -1;
#ifdef AC3_TEST_SCRIPT
    int sp_hits = 0, sp_exact = 0;
#endif
    { ZONE(Z_G_LOOK);
    for (int i = 0; i < n; i++) {
        col[i] = (i == 0) ? cmd[0] : (g ? cmd[k++] : cmd[0]);
        uint32_t xy = cmd[k++];
        xys[i] = xy;
        vx[i] = sx11(xy) + rs->off_x; vy[i] = sx11(xy >> 16) + rs->off_y;
        if (tex) {
            uint32_t uv = cmd[k++];
            vu[i] = (int)(uv & 0xFF); vv[i] = (int)((uv >> 8) & 0xFF);
            if (i == 0) { rs->clut_x = (int)((uv >> 16) & 0x3F) * 16; rs->clut_y = (int)((uv >> 22) & 0x1FF); }
            if (i == 1) gpu_set_texpage(rs, (uv >> 16) & 0xFFFF);
        }
    }
    found = gte_poly_notes(g_gpu_cmd_addr, xys, n, fx, fy, &tz);
    if (n == 4 && (found & 0xF) == 3) {
        /* a quad whose fourth corner the game completed as a parallelogram
         * (corner = a + b - c of the three projected ones): its exact position
         * is the same sum of exact ones, so its offset from the integer
         * corner is fa + fb - fc (may leave 0..15: GS coordinates take it) */
        static const int other[4][3] = { { 1, 2, 3 }, { 0, 3, 2 }, { 0, 3, 1 }, { 1, 2, 0 } };   /* m = a + b - c */
        const int m = (found & 0x10) == 0 ? 0 : (found & 0x20) == 0 ? 1 : (found & 0x40) == 0 ? 2 : 3;
        const int a = other[m][0], b = other[m][1], c = other[m][2];
        if (vx[m] == vx[a] + vx[b] - vx[c] && vy[m] == vy[a] + vy[b] - vy[c]) {
            fx[m] = fx[a] + fx[b] - fx[c];
            fy[m] = fy[a] + fy[b] - fy[c];
            found = (found & ~0xFF) | 4 | 0xF0;
        }
    }
#ifdef AC3_TEST_SCRIPT
    sp_hits = found & 0xF;
    sp_exact = found & 0x100 ? n : 0;
#endif
    }
#ifdef AC3_TEST_SCRIPT
    {   /* sub-pixel coverage: polygons with all, some or none of their vertices found */
        static unsigned all, some, none, exact, polys;
        if (sp_hits == n) all++; else if (sp_hits) some++; else none++;
#ifdef AC3_PROF_NATIVE
        {   /* by the pass whose packets this command is in */
            extern u32 g_zone_packet_range[][2], g_zone_subpx[][3];
            for (int z = 0; z < Z_COUNT; z++)
                if (g_gpu_cmd_addr >= g_zone_packet_range[z][0] && g_gpu_cmd_addr < g_zone_packet_range[z][1]) {
                    g_zone_subpx[z][sp_hits == n ? 0 : sp_hits ? 1 : 2]++;
                    {   static unsigned logged;
                        if (sp_hits && sp_hits < n && logged < 40 && g_zone_packet_range[z][1] - g_zone_packet_range[z][0] > 0) {
                            logged++;
                            rt_log("subpx partial: zone %d op %02X hits %d/%d xy %08X %08X %08X\n", z, (unsigned)op, sp_hits, n,
                                   (unsigned)xys[0], (unsigned)xys[1], (unsigned)xys[2]);
                        }
                    }
                    break;
                }
        }
#endif
        if (sp_exact == n) exact++;
        if (++polys % 200000 == 0) rt_log("subpx: polygons all %u (by packet %u), some %u, none %u\n", all, exact, some, none);
    }
#endif
    /* the PS1 drops polygons wider than 1023 or taller than 511 */
    int minx = vx[0], maxx = vx[0], miny = vy[0], maxy = vy[0];
    for (int i = 1; i < n; i++) {
        if (vx[i] < minx) minx = vx[i];
        if (vx[i] > maxx) maxx = vx[i];
        if (vy[i] < miny) miny = vy[i];
        if (vy[i] > maxy) maxy = vy[i];
    }
    if (maxx - minx > 1023 || maxy - miny > 511) return;
    if (maxx < rs->clip_x0 || minx > rs->clip_x1 + 1 || maxy < rs->clip_y0 || miny > rs->clip_y1 + 1) return;
    if (tex) { p.tpx = rs->tp_x; p.tpy = rs->tp_y; p.depth = rs->tp_depth; p.clutx = rs->clut_x; p.cluty = rs->clut_y; }
    p.dither_ok = s_dither && (g || (tex && !p.raw));
    if (!p.semi) {
        if (s_fade) p.fade = s_fade;
        else if (s_tfade_end && tz >= 0) {
            int f = terrain_fade_z(tz);
            if (f < 0) return;
            p.fade = f;
        }
    }
    squeeze_begin(rs);
    apply_state(rs, &p, 0);
    { ZONE(Z_G_MARK); mark_drawn(rs); }
    ZONE(Z_G_EMIT);
    qword *q = ad_reserve(1 + n * (tex ? 3 : 2));
    /* 2x: drawn straight into the twin through context 2 (doubled
     * coordinates), the 1x mirror left stale (see hires_dup) */
#ifdef AC3_GS_HIRES
    const int twin = s_hr_draw >= 0;
    if (twin) s_hr[s_hr_draw].stale = 1;
#else
    const int twin = 0;
#endif
    AD_PUT(q, GS_REG_PRIM, prim_bits(quad ? 4 : 3, &p) | (twin ? 1ull << 9 : 0));   /* quad = strip 0-1-2, 1-2-3 */
    int base_u = (tex && p.depth >= 2) ? p.tpx : 0, base_v = (tex && p.depth >= 2) ? p.tpy : 0;
    uint32_t a = (tex ? 0x80u : 0u);
    for (int i = 0; i < n; i++) {
        uint32_t c = g ? col[i] : col[0];
        uint32_t r = c & 0xFF, gg = (c >> 8) & 0xFF, b = (c >> 16) & 0xFF;
        if (p.raw) r = gg = b = 0x80;
        AD_PUT(q, GS_REG_RGBAQ, GS_SET_RGBAQ(r, gg, b, a, 0));
        if (tex) AD_PUT(q, GS_REG_UV, GS_SET_UV((base_u + vu[i]) << 4, (base_v + vv[i]) << 4));
        int x16 = sqx(((vx[i] + 1024) << 4) + fx[i]), y16 = ((vy[i] + 1024) << 4) + fy[i];
        if (twin) { x16 = (2 * x16 - (1024 << 4)) & 0xFFFF; y16 = (2 * y16 - (1024 << 4)) & 0xFFFF; }
        AD_PUT(q, GS_REG_XYZ2, GS_SET_XYZ(x16, y16, 0));
    }
}

/* Palette switch for a 4/8-bit textured polygon whose state differs from
 * the one just set only in its CLUT: the CLUT's mirror area brought up to
 * date, flushed if drawn, TEXCLUT moved and TEX0 written again (CLD=1 loads
 * the palette on every TEX0 write). Everything else stays. */
static void clut_switch(RasterState *rs, PrimState *p, uint32_t uv0)
{
    ZONE(Z_G_CLUT);
    rs->clut_x = (int)((uv0 >> 16) & 0x3F) * 16; rs->clut_y = (int)((uv0 >> 22) & 0x1FF);
    p->clutx = rs->clut_x; p->cluty = rs->clut_y;
#ifdef AC3_GS_HIRES
    hires_sync_mirror(p->clutx, p->cluty, p->depth == 1 ? 256 : 16, 1);
#endif
    need_texflush_for(p->clutx, p->cluty, p->depth == 0 ? 16 : 256, 1);
    set_reg(GS_REG_TEXCLUT, GS_SET_TEXCLUT(16, p->clutx >> 4, p->cluty), &s_texclut);
    s_cmemo.x = p->clutx; s_cmemo.y = p->cluty; s_cmemo.depth = p->depth;
    s_cmemo.lo = s_cmemo.hi = 0;
    const int w = p->depth == 0 ? 16 : 256;
    for (int tx = p->clutx >> 6; tx <= ((p->clutx + w - 1) >> 6) && tx < 16; tx++) {
        const int t = ((p->cluty >> 6) & 7) * 16 + tx;
        if (t < 64) s_cmemo.lo |= 1u << t; else s_cmemo.hi |= 1u << (t - 64);
    }
    s_cmemo.valid = 1;
    const uint64_t tex0 = s_tex0;
    s_tex0 = ~0ull;
    set_reg(GS_REG_TEX0_1, tex0, &s_tex0);
}

static inline uint32_t native_key(const NativePoly *np)
{
    const uint32_t op = np->w[0] >> 24;
    const int g = (op & 0x10) != 0;
    return ((op & 0x07) << 16) | ((op & 0x04) ? ((g ? np->w[5] : np->w[4]) >> 16) & 0xFFFF : 0);
}

/* A list of native polygons for one ordering-table entry (textured quads of
 * the world: never in the HUD, never 24-bit). Same results as gsb_polygon
 * per polygon, but the draw state is only set again when a polygon's texture
 * page, palette or kind differs from the one before it, and the fractions
 * and depth come with the polygon. */
void gsb_native_polys(RasterState *rs, const NativePoly *pool, uint16_t head)
{
    ZONE(Z_G_NATIVE);
    uint32_t key0 = 0, key1 = 0, key2 = 0;
    int have_state = 0, fade_prev = -2;
    PrimState p;
    s_sq = 0;
    /* grouped by texture page and kind (order inside one ordering-table entry
     * is free): fewer full state changes */
    static const NativePoly *list[512];
    int count = 0;
    for (uint16_t i = head; i && count < 512; i = pool[i - 1].next) list[count++] = &pool[i - 1];
    if (count > 2 && count <= 48) {      /* (the far list arrives grouped already) */
        uint32_t key[48];
        for (int k = 0; k < count; k++) key[k] = native_key(list[k]);
        for (int a = 0; a < count; ) {
            const uint32_t ka = key[a];
            int end = a + 1;
            for (int b = a + 1; b < count; b++)
                if (key[b] == ka) {
                    const NativePoly *t = list[b];
                    for (int c = b; c > end; c--) { list[c] = list[c - 1]; key[c] = key[c - 1]; }
                    list[end] = t; key[end] = ka;
                    end++;
                }
            a = end;
        }
    }
    for (int li = 0; li < count; li++) {
        const NativePoly *np = list[li];
        const uint32_t *cmd = np->w;
        const uint32_t op = cmd[0] >> 24;
        const int g = (op & 0x10) != 0, tex = (op & 0x04) != 0, quad = (op & 0x08) != 0;
        const int n = quad ? 4 : 3;
        int vx[4], vy[4];
        int minx = 1 << 20, maxx = -(1 << 20), miny = 1 << 20, maxy = -(1 << 20);
        /* vertex words: flat textured: c xy uv xy uv ...; Gouraud: c xy uv c xy uv ... */
        for (int v = 0; v < n; v++) {
            const uint32_t xy = g ? cmd[3 * v + 1] : cmd[2 * v + 1];
            vx[v] = sx11(xy) + rs->off_x; vy[v] = sx11(xy >> 16) + rs->off_y;
            if (vx[v] < minx) minx = vx[v];
            if (vx[v] > maxx) maxx = vx[v];
            if (vy[v] < miny) miny = vy[v];
            if (vy[v] > maxy) maxy = vy[v];
        }
        if (maxx - minx > 1023 || maxy - miny > 511) continue;
        if (maxx < rs->clip_x0 || minx > rs->clip_x1 + 1 || maxy < rs->clip_y0 || miny > rs->clip_y1 + 1) continue;
        /* fade by depth, per vertex: the GS blends with each vertex's alpha
         * (interpolated across the polygon), so the edge of the drawn ground
         * is a smooth gradient instead of whole polygons or tiles */
        int av[4] = { 256, 256, 256, 256 }, vfade = 0;
        if (np->band && !(op & 0x02)) {
            const int bs = s_band[np->band][0], be = s_band[np->band][1];
            if (be > bs) {
                int all_gone = 1;
                for (int v = 0; v < n; v++) {
                    const int z = np->vz[v];
                    av[v] = z <= bs ? 256 : z >= be ? 0 : (be - z) * 256 / (be - bs);
                    if (av[v] < 256) vfade = 1;
                    if (av[v] > 0) all_gone = 0;
                }
                if (all_gone) continue;
            }
        }
        int fade = vfade ? FADE_VERTEX : np->fade ? np->fade : s_fade;
        const uint32_t uv0 = tex ? cmd[2] : 0, uv1 = tex ? (g ? cmd[5] : cmd[4]) : 0;
        /* only what changed: a texture page or blending kind needs the full
         * state; palette, shading and fade have their own cheap switches */
        const int page_change = !have_state || tex != (int)p.textured || (op & 0x03) != (key0 & 0x03) ||
                                (uv1 >> 16) != key2 || (!tex && op != key0);
        if (page_change) {
            key0 = op; key1 = uv0 >> 16; key2 = uv1 >> 16; fade_prev = fade;
            if (tex) {
                rs->clut_x = (int)((uv0 >> 16) & 0x3F) * 16; rs->clut_y = (int)((uv0 >> 22) & 0x1FF);
                gpu_set_texpage(rs, (uv1 >> 16) & 0xFFFF);
            }
            PrimState q = { tex, tex && (op & 0x01), (op & 0x02) != 0, g, 0, 0, 0, 0, 0, 0, 0 };
            if (tex) { q.tpx = rs->tp_x; q.tpy = rs->tp_y; q.depth = rs->tp_depth; q.clutx = rs->clut_x; q.cluty = rs->clut_y; }
            q.dither_ok = s_dither && (g || (tex && !q.raw));
            if (!q.semi) q.fade = fade;
            apply_state(rs, &q, 0);
            if (q.fade == FADE_VERTEX)               /* Cs * As + Cd * (1 - As), As from the vertices */
                set_reg(GS_REG_ALPHA_1, GS_SET_ALPHA(0, 1, 0, 1, 0), &s_alpha);
            if (!have_state) mark_drawn(rs);
            p = q;
            have_state = 1;
        } else {
            if (g != p.gouraud) {                   /* Gouraud or flat: dithering only */
                p.gouraud = g;
                p.dither_ok = s_dither && (g || (tex && !p.raw));
                set_flag(GS_REG_DTHE, p.dither_ok ? 1 : 0, &s_dthe);
            }
            key0 = op;
            if ((uv0 >> 16) != key1) {
                key1 = uv0 >> 16;
                if (p.depth < 2) clut_switch(rs, &p, uv0);
            }
            if (fade != fade_prev && !p.semi) {     /* fade: the blend factor only */
                fade_prev = fade;
                p.fade = fade;
                if (fade == FADE_VERTEX) {
                    set_reg(GS_REG_ALPHA_1, GS_SET_ALPHA(0, 1, 0, 1, 0), &s_alpha);
                    set_flag(GS_REG_PABE, 0, &s_pabe);
                } else if (fade) {
                    set_reg(GS_REG_ALPHA_1, GS_SET_ALPHA(0, 1, 2, 1, fade), &s_alpha);
                    set_flag(GS_REG_PABE, 0, &s_pabe);
                } else {
                    set_flag(GS_REG_PABE, tex ? 1 : 0, &s_pabe);
                }
            }
        }
#ifdef AC3_TEST_SCRIPT
        {
            static unsigned total, exact;
            total++; exact += np->fvalid;
            if (total % 100000 == 0) rt_log("subpx: native polygons %u, exact %u\n", total, exact);
        }
#endif
        qword *qw = ad_reserve(1 + n * (tex ? 3 : 2));
#ifdef AC3_GS_HIRES
        const int twin = s_hr_draw >= 0;
        if (twin) s_hr[s_hr_draw].stale = 1;
#else
        const int twin = 0;
#endif
        AD_PUT(qw, GS_REG_PRIM, prim_bits(quad ? 4 : 3, &p) | (twin ? 1ull << 9 : 0));
        const int base_u = (tex && p.depth >= 2) ? p.tpx : 0, base_v = (tex && p.depth >= 2) ? p.tpy : 0;
        for (int v = 0; v < n; v++) {
            /* vertex alpha: textured, As = texel alpha (40h) x A / 128, so A
             * up to FFh gives 1; untextured, As = A / 128 */
            const uint32_t a = fade == FADE_VERTEX ? (tex ? (uint32_t)(av[v] > 255 ? 255 : av[v]) : (uint32_t)av[v] >> 1)
                                                   : (tex ? 0x80u : 0u);
            const uint32_t c = g ? cmd[3 * v] : cmd[0];
            uint32_t r = c & 0xFF, gg = (c >> 8) & 0xFF, b = (c >> 16) & 0xFF;
            if (p.raw) r = gg = b = 0x80;
            AD_PUT(qw, GS_REG_RGBAQ, GS_SET_RGBAQ(r, gg, b, a, 0));
            if (tex) {
                const uint32_t uv = g ? cmd[3 * v + 2] : cmd[2 * v + 2];
                AD_PUT(qw, GS_REG_UV, GS_SET_UV((base_u + (int)(uv & 0xFF)) << 4, (base_v + (int)((uv >> 8) & 0xFF)) << 4));
            }
            int fx = 0, fy = 0;
            if (np->fvalid) { fx = np->frac[v] & 15; fy = np->frac[v] >> 4; }
            int x16 = ((vx[v] + 1024) << 4) + fx, y16 = ((vy[v] + 1024) << 4) + fy;
            if (twin) { x16 = (2 * x16 - (1024 << 4)) & 0xFFFF; y16 = (2 * y16 - (1024 << 4)) & 0xFFFF; }
            AD_PUT(qw, GS_REG_XYZ2, GS_SET_XYZ(x16, y16, 0));
        }
    }
}

void gsb_rect(RasterState *rs, const uint32_t *cmd)
{
    ZONE(Z_G_RECT);
    uint32_t op = cmd[0] >> 24;
    int tex = (op & 0x04) != 0, size = (op >> 3) & 3;
    int k = 1;
    uint32_t xy = cmd[k++];
    int x = sx11(xy) + rs->off_x, y = sx11(xy >> 16) + rs->off_y;
    int u = 0, v = 0;
    if (tex) {
        uint32_t uv = cmd[k++];
        u = (int)(uv & 0xFF); v = (int)((uv >> 8) & 0xFF);
        rs->clut_x = (int)((uv >> 16) & 0x3F) * 16; rs->clut_y = (int)((uv >> 22) & 0x1FF);
    }
    int w, h;
    switch (size) {
    case 0: w = (int)(cmd[k] & 0x3FF); h = (int)((cmd[k] >> 16) & 0x1FF); break;
    case 1: w = h = 1; break;
    case 2: w = h = 8; break;
    default: w = h = 16; break;
    }
    if (w <= 0 || h <= 0) return;
    if (x + w <= rs->clip_x0 || x > rs->clip_x1 || y + h <= rs->clip_y0 || y > rs->clip_y1) return;
    PrimState p = { tex, tex && (op & 0x01), (op & 0x02) != 0, 0, 0, rs->tp_x, rs->tp_y, rs->tp_depth, rs->clut_x, rs->clut_y };
    squeeze_begin(rs);
    if (s_sq && !s_sq_part && w >= rs->clip_x1 - rs->clip_x0 + 1) s_sq = 0;   /* (full-width bars stay) */
    apply_state(rs, &p, 1);
    mark_drawn(rs);
    uint32_t c = cmd[0];
    uint32_t r = c & 0xFF, g = (c >> 8) & 0xFF, b = (c >> 16) & 0xFF;
    if (p.raw) r = g = b = 0x80;
    ad_reserve(0);                                   /* (an open tag before the copy point) */
    room(8);
    HIRES_BEGIN;
    ad(GS_REG_PRIM, prim_bits(6, &p));
    ad(GS_REG_RGBAQ, GS_SET_RGBAQ(r, g, b, tex ? 0x80 : 0, 0));
    if (tex) {
        int bu = p.depth >= 2 ? p.tpx : 0, bv = p.depth >= 2 ? p.tpy : 0;
        int u0 = u, u1 = u + w, v0 = v, v1 = v + h;
        if (rs->flip_x) { u0 = u + 1; u1 = u + 1 - w; }
        if (rs->flip_y) { v0 = v + 1; v1 = v + 1 - h; }
        ad(GS_REG_UV, GS_SET_UV((bu + u0) << 4, (bv + v0) << 4));
        ad(GS_REG_XYZ2, GS_SET_XYZ(sqx((x + 1024) << 4), (y + 1024) << 4, 0));
        ad(GS_REG_UV, GS_SET_UV((bu + u1) << 4, (bv + v1) << 4));
    } else {
        ad(GS_REG_XYZ2, GS_SET_XYZ(sqx((x + 1024) << 4), (y + 1024) << 4, 0));
    }
    ad(GS_REG_XYZ2, GS_SET_XYZ(sqx((x + w + 1024) << 4), (y + h + 1024) << 4, 0));
    HIRES_END();
}

void gsb_line(RasterState *rs, uint32_t c0, uint32_t xy0, uint32_t c1, uint32_t xy1, int gouraud, int semi)
{
    PrimState p = { 0, 0, semi, gouraud, 0, 0, 0, 0, 0, 0 };
    p.dither_ok = s_dither && gouraud;
    int x0 = sx11(xy0) + rs->off_x, y0 = sx11(xy0 >> 16) + rs->off_y;
    int x1 = sx11(xy1) + rs->off_x, y1 = sx11(xy1 >> 16) + rs->off_y;
    int dx = x1 - x0, dy = y1 - y0;
    if (dx > 1023 || dx < -1023 || dy > 511 || dy < -511) return;
    squeeze_begin(rs);
    apply_state(rs, &p, 0);
    mark_drawn(rs);
    ad_reserve(0);
    room(8);
    HIRES_BEGIN;
    ad(GS_REG_PRIM, prim_bits(1, &p));
    ad(GS_REG_RGBAQ, GS_SET_RGBAQ(c0 & 0xFF, (c0 >> 8) & 0xFF, (c0 >> 16) & 0xFF, 0, 0));
    ad(GS_REG_XYZ2, GS_SET_XYZ(sqx((x0 + 1024) << 4), (y0 + 1024) << 4, 0));
    uint32_t c = gouraud ? c1 : c0;
    ad(GS_REG_RGBAQ, GS_SET_RGBAQ(c & 0xFF, (c >> 8) & 0xFF, (c >> 16) & 0xFF, 0, 0));
    /* PS1 lines include the end point; GS lines stop one short */
    int ex = x1 + (dx > 0) - (dx < 0), ey = y1 + (dy > 0) - (dy < 0);
    if (!dx && !dy) ex = x1 + 1;
    ad(GS_REG_XYZ2, GS_SET_XYZ(sqx((ex + 1024) << 4), (ey + 1024) << 4, 0));
    HIRES_END();
}

/* GP0 02h: unaffected by draw area, offset and mask; clears the mask bit. */
void gsb_fill(int x, int y, int w, int h, uint32_t rgb)
{
    if (w <= 0 || h <= 0) return;
    tiles_rect(x, y, w, h, tile_ee_write, NULL);            /* gpu.c fills the EE copy too */
    set_reg(GS_REG_SCISSOR_1, GS_SET_SCISSOR(0, 1023, 0, 511), &s_scissor);
    set_reg(GS_REG_TEST_1, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), &s_test);
    set_flag(GS_REG_FBA, 0, &s_fba);
    set_flag(GS_REG_DTHE, 0, &s_dthe);
    set_flag(GS_REG_PABE, 0, &s_pabe);
    for (int pass = 0; pass < 4; pass++) {                    /* wrap around the VRAM edges */
        int px = pass & 1 ? 0 : x, py = pass & 2 ? 0 : y;
        int pw = pass & 1 ? x + w - 1024 : (x + w > 1024 ? 1024 - x : w);
        int ph = pass & 2 ? y + h - 512 : (y + h > 512 ? 512 - y : h);
        if (pw <= 0 || ph <= 0) continue;
        ad(GS_REG_PRIM, GS_SET_PRIM(6, 0, 0, 0, 0, 0, 0, 0, 0));
        ad(GS_REG_RGBAQ, GS_SET_RGBAQ(rgb & 0xF8, (rgb >> 8) & 0xF8, (rgb >> 16) & 0xF8, 0, 0));
        ad(GS_REG_XYZ2, GS_SET_XYZ((px + 1024) << 4, (py + 1024) << 4, 0));
        ad(GS_REG_XYZ2, GS_SET_XYZ((px + pw + 1024) << 4, (py + ph + 1024) << 4, 0));
    }
#ifdef AC3_GS_HIRES
    hires_resolve(x, y, w, h);
#endif
}

/* GP0 80h: VRAM -> VRAM. Local-to-local transfer when the width allows it,
 * otherwise a 1:1 textured sprite from the mirror. */
int gsb_copy(int sx, int sy, int dx, int dy, int w, int h)
{
    if (w <= 0 || h <= 0) return 0;
#ifdef AC3_GS_HIRES
    hires_sync_mirror(sx, sy, w, h);
#endif
    s_any_gs = 0;                                           /* gpu.c copies the EE side too: exact unless the source was GS-drawn */
    tiles_rect(sx, sy, w, h, tile_probe_gs, NULL);
    tiles_rect(dx, dy, w, h, s_any_gs ? tile_gs_draw : tile_ee_write, NULL);
    if (sx + w > 1024 || dx + w > 1024 || sy + h > 512 || dy + h > 512) {
        static uint32_t warned;
        if (warned++ < 4) rt_log("gs: wrapping VRAM copy %d,%d -> %d,%d %dx%d (clipped)\n", sx, sy, dx, dy, w, h);
        if (sx + w > 1024) w = 1024 - sx;
        if (dx + w > 1024) w = 1024 - dx;
        if (sy + h > 512) h = 512 - sy;
        if (dy + h > 512) h = 512 - dy;
    }
    if ((w & 3) == 0) {
        int dir = (dy > sy || (dy == sy && dx > sx)) ? 3 : 0;      /* overlap: copy from the far corner */
        ad(GS_REG_BITBLTBUF, GS_SET_BITBLTBUF(MIRROR_FBP * 32, 16, GS_PSM_16, MIRROR_FBP * 32, 16, GS_PSM_16));
        ad(GS_REG_TRXPOS, GS_SET_TRXPOS(sx, sy, dx, dy, dir));
        ad(GS_REG_TRXREG, GS_SET_TRXREG(w, h));
        ad(GS_REG_TRXDIR, 2);
#ifdef AC3_GS_HIRES
        hires_resolve(dx, dy, w, h);
#endif
        return s_any_gs;
    }
    need_texflush_for(sx, sy, w, h);
    set_reg(GS_REG_SCISSOR_1, GS_SET_SCISSOR(0, 1023, 0, 511), &s_scissor);
    set_reg(GS_REG_TEST_1, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), &s_test);
    set_flag(GS_REG_FBA, 0, &s_fba);
    set_flag(GS_REG_DTHE, 0, &s_dthe);
    set_flag(GS_REG_PABE, 0, &s_pabe);
    set_reg(GS_REG_TEX0_1, GS_SET_TEX0(MIRROR_FBP * 32, 16, GS_PSM_16, 10, 9, 1, 1, 0, 0, 0, 0, 0), &s_tex0);
    set_reg(GS_REG_CLAMP_1, GS_SET_CLAMP(1, 1, 0, 0, 0, 0), &s_clamp);
    ad(GS_REG_PRIM, GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 0, 0));
    ad(GS_REG_RGBAQ, GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0));
    ad(GS_REG_UV, GS_SET_UV(sx << 4, sy << 4));
    ad(GS_REG_XYZ2, GS_SET_XYZ((dx + 1024) << 4, (dy + 1024) << 4, 0));
    ad(GS_REG_UV, GS_SET_UV((sx + w) << 4, (sy + h) << 4));
    ad(GS_REG_XYZ2, GS_SET_XYZ((dx + w + 1024) << 4, (dy + h + 1024) << 4, 0));
#ifdef AC3_GS_HIRES
    hires_resolve(dx, dy, w, h);
#endif
    return s_any_gs;
}


/* ---- display ---- */
static int s_crt_mode = -1;                 /* 0 = 240p, 1 = 480i */

/* Pacing: a VSync interrupt counts real frames; each present advances the guest
 * frame count. We wait only while the guest is ahead of real time, so a frame
 * that overruns is made up by the next light one (the game runs at 30 fps:
 * heavy and light guest frames alternate). More than two frames behind, the
 * baseline resets instead of fast-forwarding. */
static volatile uint32_t s_vsyncs;
static uint32_t s_presented;

static int vsync_handler(int cause)
{
    (void)cause;
    s_vsyncs++;
    ExitHandler();
    return 0;
}

extern int g_behind;
static void wait_vsync(void)
{
    s_presented++;
    int32_t ahead = (int32_t)(s_presented - s_vsyncs);
    g_behind = ahead < -1;                              /* SPU drops to linear interpolation */
    if (ahead < -6) s_presented = s_vsyncs;            /* far behind (>100 ms): don't try to catch up */
    while ((int32_t)(s_presented - s_vsyncs) > 0) { }
}

static void fmv_upload(int x0, int y0, int w, int h)
{
    /* 24-bit display: R,G,B bytes packed in the PS1 VRAM rows; PSMCT24 takes the same order */
    int row_bytes = w * 3;
    int rows_per = (PKT_QW / 2) * 16 / row_bytes;
    for (int r = 0; r < h; ) {
        int rh = h - r < rows_per ? h - r : rows_per;
        int bytes = row_bytes * rh;
        int qw = (bytes + 15) / 16;
        image_begin(GS_SET_BITBLTBUF(0, 0, 0, FMV_FBP * 32, 10, GS_PSM_24), 0, r, w, rh, qw);
        uint8_t *d = (uint8_t *)&s_pkt[s_cur][s_n];
        for (int j = 0; j < rh; j++) {
            const uint8_t *row = (const uint8_t *)&g_vram[((y0 + r + j) & 511) * 1024];
            int start = x0 * 2;
            if (start + row_bytes <= 2048) memcpy(d, row + start, (size_t)row_bytes);
            else for (int b = 0; b < row_bytes; b++) d[b] = row[(start + b) & 2047];
            d += row_bytes;
        }
        s_n += qw;
        r += rh;
    }
}

/* ---- GS -> EE readback ----
 * Copies a rectangle of the mirror back into the EE VRAM copy (local->host
 * transfer through the VIF1 FIFO). Used when the display switches to 24-bit:
 * that path shows the EE copy, which misses what only the GS drew before. */
#define VIF1_STAT ((volatile uint32_t *)0x10003C00)
static qword s_rb[64 * 64 * 2 / 16] __attribute__((aligned(64)));

static void readback_tile(int t)
{
    int x = (t % 16) * 64, y = (t / 16) * 64;
#ifdef AC3_GS_HIRES
    hires_sync_mirror(x, y, 64, 64);
#endif
    gsb_flush();
    dma_channel_wait(DMA_CHANNEL_GIF, 0);
    s_dma_busy = 0;
    *GS_REG_CSR = 2;                                        /* clear FINISH */
    ad(GS_REG_BITBLTBUF, GS_SET_BITBLTBUF(MIRROR_FBP * 32, 16, GS_PSM_16, 0, 0, 0));
    ad(GS_REG_TRXPOS, GS_SET_TRXPOS(x, y, 0, 0, 0));
    ad(GS_REG_TRXREG, GS_SET_TRXREG(64, 64));
    ad(GS_REG_FINISH, 0);
    ad(GS_REG_TRXDIR, GS_SET_TRXDIR(1));
    gsb_flush();
    dma_channel_wait(DMA_CHANNEL_GIF, 0);
    s_dma_busy = 0;
    while (!(*GS_REG_CSR & 2)) { }                          /* GS done with everything before */
    while (*VIF1_STAT & 0x1F000000u) { }                    /* VIF1 FIFO empty */
    *VIF1_STAT = 1u << 23;                                  /* FDR: VIF1 FIFO GS -> memory */
    *GS_REG_BUSDIR = GS_SET_BUSDIR(1);
    FlushCache(0);
    dma_channel_receive_normal(DMA_CHANNEL_VIF1, s_rb, (int)sizeof s_rb, 0, 0);   /* size in bytes here */
    dma_channel_wait(DMA_CHANNEL_VIF1, 0);
    __asm__ volatile("sync.l");
    *VIF1_STAT = 0;
    *GS_REG_BUSDIR = GS_SET_BUSDIR(0);
    *GS_REG_CSR = 2;
    const uint16_t *src = (const uint16_t *)((uintptr_t)s_rb | 0x20000000u);   /* uncached view */
    for (int j = 0; j < 64; j++) memcpy(&g_vram[(y + j) * 1024 + x], &src[j * 64], 128);
    s_tile_gs[t] = 0;
    g_gs_readbacks++;
}

/* Bring the EE copy of a VRAM rectangle up to date with the GS. */
int gsb_sync_ee(int x, int y, int w, int h)
{
    int n = 0;
    for (int ty = 0; ty < 8; ty++)
        for (int tx = 0; tx < 16; tx++) {
            int t = ty * 16 + tx;
            if (!s_tile_gs[t]) continue;
            int bx = tx * 64, by = ty * 64;
            /* rectangle overlap, with wrap-around taken as covering everything */
            int ox = (x + w > 1024) || (bx < x + w && bx + 64 > x);
            int oy = (y + h > 512) || (by < y + h && by + 64 > y);
            if (ox && oy) { readback_tile(t); n++; }
        }
    return n;
}

void gsb_present(uint32_t disp_start, uint32_t disp_mode, int disp_off)
{
    ZONE(Z_PRESENT);
    static const int widths[4] = { 256, 320, 512, 640 };
    int w = (disp_mode & 0x40) ? 368 : widths[disp_mode & 3];
    int interlaced = (disp_mode & 0x24) == 0x24;
    int h = interlaced ? 480 : 240;
    int x0 = (int)(disp_start & 0x3FF), y0 = (int)((disp_start >> 10) & 0x1FF);
    int depth24 = (disp_mode & 0x10) != 0;

    uint32_t t0 = prof_now();
#ifdef AC3_GS_HIRES
    if (depth24 || w > 320 || h > 240)   /* shown 1x: the mirror must be current */
        hires_sync_mirror(0, 0, 1024, 512);
#endif
    if (depth24 && !disp_off) gsb_sync_ee(x0, y0, (w * 3 + 1) / 2, h);   /* only GS-only (stale) tiles */
    if (depth24 && !disp_off) fmv_upload(x0, y0, w, h);
    gsb_flush();
    dma_channel_wait(DMA_CHANNEL_GIF, 0);
    s_dma_busy = 0;
    prof_add(PROF_PRESENT, t0);

    uint32_t t1 = prof_now();
    wait_vsync();
    prof_add(PROF_VSYNC_WAIT, t1);

#ifdef AC3_GS_HIRES
    /* 2x display: a 16-bit 320x240 (or smaller) framebuffer is shown from its
     * twin; a framebuffer seen for the first time gets one (filled from the
     * mirror). 24-bit screens (movies) use the twins' pages: they are dropped. */
    int hr = -1;
    if (depth24) {
        s_hr_off = 1;
        s_hr[0].valid = s_hr[1].valid = 0;
        s_hr_cur = -1;
    } else if (w <= 320 && h <= 240 && !disp_off) {
        s_hr_off = 0;
        for (int t = 0; t < 2; t++)
            if (s_hr[t].valid && s_hr[t].x == x0 && s_hr[t].y == y0 && s_hr[t].w == w && s_hr[t].h == h) hr = t;
        if (hr < 0) {
            static int s_hr_last;
            hr = !s_hr[0].valid ? 0 : !s_hr[1].valid ? 1 : 1 - s_hr_last;
            s_hr[hr] = (HiresTarget){ 1, x0, y0, w, h, hr ? HIRES_FBP1 : HIRES_FBP0 };
            if (s_hr_cur == hr) s_hr_cur = -1;
            hires_resolve(x0, y0, w, h);
            gsb_flush();
            dma_channel_wait(DMA_CHANNEL_GIF, 0);
            s_dma_busy = 0;
            s_hr_last = hr;
        }
    }
    if (hr >= 0) {
        if (s_crt_mode != 2) {
            s_crt_mode = 2;
            SetGsCrt(1, 2, 0);                                      /* NTSC interlaced, as the 480-line PS1 modes (all 480 lines) */
        }
        int magh2 = (2560 + w) / (2 * w) - 1;
        *GS_REG_PMODE = GS_SET_PMODE(1, 0, 1, 0, 0, 0xFF);
        *GS_REG_DISPFB1 = GS_SET_DISPFB(s_hr[hr].fbp, 10, GS_PSM_16, 0, 0);
        *GS_REG_DISPLAY1 = GS_SET_DISPLAY(652, 50, magh2, 0, 2 * w * (magh2 + 1) - 1, 2 * h - 1);
        *GS_REG_BGCOLOR = GS_SET_BGCOLOR(0, 0, 0);
        return;
    }
#endif
    if (interlaced != s_crt_mode) {
        s_crt_mode = interlaced;
        SetGsCrt(interlaced ? 1 : 0, 2, interlaced ? 0 : 0);       /* NTSC; FIELD mode when interlaced */
    }
    int magh = (2560 + w / 2) / w - 1;
    uint64_t dispfb = depth24 ? GS_SET_DISPFB(FMV_FBP, 10, GS_PSM_24, 0, 0)
                              : GS_SET_DISPFB(MIRROR_FBP, 16, GS_PSM_16, x0, y0);
    *GS_REG_PMODE = GS_SET_PMODE(disp_off ? 0 : 1, 0, 1, 0, 0, 0xFF);
    *GS_REG_DISPFB1 = dispfb;
    *GS_REG_DISPLAY1 = GS_SET_DISPLAY(652, interlaced ? 50 : 25, magh, 0, w * (magh + 1) - 1, h - 1);
    *GS_REG_BGCOLOR = GS_SET_BGCOLOR(0, 0, 0);
}

int gsb_init(void)
{
    AddIntcHandler(INTC_VBLANK_S, vsync_handler, 0);
    EnableIntc(INTC_VBLANK_S);
    dma_channel_initialize(DMA_CHANNEL_GIF, NULL, 0);
    dma_channel_fast_waits(DMA_CHANNEL_GIF);
    dma_channel_initialize(DMA_CHANNEL_VIF1, NULL, 0);
    *GS_REG_CSR = GS_SET_CSR(0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0);     /* reset */
    __asm__ volatile("sync.p");
    *GS_REG_CSR = 0;
    SetGsCrt(0, 2, 0);
    s_crt_mode = 0;
    s_tag = -1;
    /* fixed state */
    ad(GS_REG_FRAME_1, GS_SET_FRAME(MIRROR_FBP, 16, GS_PSM_16, 0));
    ad(GS_REG_ZBUF_1, GS_SET_ZBUF(0, 0, 1));
#ifdef AC3_GS_HIRES
    ad(GS_REG_ZBUF_2, GS_SET_ZBUF(0, 0, 1));
    ad(GS_REG_TEX1_2, GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0));
    ad(GS_REG_FRAME_2, GS_SET_FRAME(HIRES_FBP0, 10, GS_PSM_16, 0));
#endif
    ad(GS_REG_XYOFFSET_1, GS_SET_XYOFFSET(1024 << 4, 1024 << 4));
    ad(GS_REG_PRMODECONT, 1);
    ad(GS_REG_COLCLAMP, 1);
    ad(GS_REG_TEX1_1, GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0));        /* nearest */
    ad(GS_REG_TEXA, GS_SET_TEXA(0x40, 1, 0x80));                 /* AEM: black with A=0 -> alpha 0 */
    ad(GS_REG_DIMX, GS_SET_DIMX(4, 0, 5, 1, 2, 6, 3, 7, 5, 1, 4, 0, 3, 7, 2, 6));   /* PS1 matrix, 3-bit signed */
    /* clear the whole mirror */
    gsb_fill(0, 0, 1024, 512, 0);
    gsb_flush();
    dma_channel_wait(DMA_CHANNEL_GIF, 0);
    s_dma_busy = 0;
    {   /* readback self-test on tile 127 (bottom-right corner, unused at boot) */
        for (int j = 0; j < 64; j++) for (int i = 0; i < 64; i++) g_vram[(448 + j) * 1024 + 960 + i] = (uint16_t)(j * 64 + i + 1);
        gsb_upload(960, 448, 64, 64);
        for (int j = 0; j < 64; j++) for (int i = 0; i < 64; i++) g_vram[(448 + j) * 1024 + 960 + i] = 0;
        readback_tile(127);
        int ok = 0, first_bad = -1;
        for (int k = 0; k < 4096; k++) { if (g_vram[(448 + k / 64) * 1024 + 960 + k % 64] == (uint16_t)(k + 1)) ok++; else if (first_bad < 0) first_bad = k; }
        rt_log("gs: readback self-test: %d/4096 ok, first bad %d (got %04X)\n", ok, first_bad,
               first_bad >= 0 ? g_vram[(448 + first_bad / 64) * 1024 + 960 + first_bad % 64] : 0);
        for (int j = 0; j < 64; j++) for (int i = 0; i < 64; i++) g_vram[(448 + j) * 1024 + 960 + i] = 0;
        gsb_upload(960, 448, 64, 64);
        g_gs_readbacks = 0;
    }
    rt_log("gs: native backend: mirror CT16 1024x512 @page %d, FMV CT24 @page %d, %d texture slots%s\n",
           MIRROR_FBP, FMV_FBP, TEXC_SLOTS,
#ifdef AC3_GS_HIRES
           ", 2x display targets @pages 128/208"
#else
           ""
#endif
           );
    return 0;
}

#endif /* _EE */
