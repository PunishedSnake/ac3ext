/*
 * gs/gs_texcache.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * 4/8-bit texture page cache in GS memory (pages uploaded from the EE copy,
 * eight remembered lookups).
 *
 * Compiled as part of gs_backend.c (one translation unit: the parts share
 * the backend's private state); not built on its own.
 */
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

