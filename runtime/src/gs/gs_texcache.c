/*
 * gs/gs_texcache.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * Texture cache in GS memory, filled from g_vram (the PS1 VRAM): 4/8-bit
 * pages (PSMT4/PSMT8, one slot), 15-bit pages (PSMCT16, two slots), and the
 * palettes (one CT16 row each, read with CSM2). Eight remembered lookups.
 *
 * Compiled as part of gs_backend.c (one translation unit: the parts share
 * the backend's private state); not built on its own.
 */
/* ---- texture cache for 4/8-bit pages ---- */
typedef struct {
    int tpx, tpy, depth; uint32_t ver; uint32_t used; int valid;
    uint32_t tver[16];   /* the tile versions it was loaded from (row * 4 + column) */
} TexSlot;
static TexSlot s_slots[TEXC_SLOTS_MAX];
static uint32_t s_use_clock;
static uint32_t pinned_slots;  /* transient during VU material resolution */
static uint32_t s_warn_gs_texture;

static uint32_t page_version(int tpx, int tpy, int depth)
{
    const int cols = depth == 0 ? 1 : depth == 1 ? 2 : 4;
    uint32_t v = 0;
    int dirty = 0;
    for (int ty = 0; ty < 4; ty++)
        for (int c = 0; c < cols; c++) {
            const int t = ((tpy >> 6) + ty) % 8 * 16 + ((tpx >> 6) + c) % 16;
            v = v * 31 + s_tile_ver[t];
            s_marked.word[t >> 5] &= ~(1u << (t & 31));
            dirty |= s_tile_gs[t];
        }
    if (dirty) {
        if (s_warn_gs_texture++ < 4) rt_log("gs: texture page %d,%d reads GS-rendered tiles back\n", tpx, tpy);
#ifdef AC3_NATIVE_PS2
        const uint32_t before = hw_stats.reads;
#endif
        target_readback(tpx, tpy, cols * 64, 256);
#ifdef AC3_NATIVE_PS2
        hw_stats.read_page += hw_stats.reads - before;
#endif
    }
    return v;
}

/* The page's tile versions, row * 4 + column (columns: 1, 2 or 4 by depth). */
static void page_tile_versions(int tpx, int tpy, int depth, uint32_t out[16])
{
    const int cols = depth == 0 ? 1 : depth == 1 ? 2 : 4;
    for (int ty = 0; ty < 4; ty++)
        for (int c = 0; c < cols; c++)
            out[ty * 4 + c] = s_tile_ver[((tpy >> 6) + ty) % 8 * 16 + ((tpx >> 6) + c) % 16];
}

/* Reloads only the 64x64 VRAM tiles of a cached page whose versions moved
 * (bit row * 4 + column of changed). PS1 games rewrite small parts of a page
 * between draws -- AC3's sky recomposes a 16x64 strip of its page for each
 * depth band, ~16 times a frame -- and the whole page (32-128 KB) used to be
 * sent again each time; a tile is 8 KB. */
static void upload_tiles(int blk, int tpx, int tpy, int depth, uint32_t changed)
{
    const int cols = depth == 0 ? 1 : depth == 1 ? 2 : 4;
    const int psm = depth == 0 ? GS_PSM_4 : depth == 1 ? GS_PSM_8 : GS_PSM_16;
    const int texels = depth == 0 ? 256 : depth == 1 ? 128 : 64;   /* across one 64-px VRAM column */
    const int qw = 128 * 64 / 16;                                  /* 64 rows of 128 bytes */
    for (int ty = 0; ty < 4; ty++)
        for (int c = 0; c < cols; c++) {
            if (!((changed >> (ty * 4 + c)) & 1)) continue;
            image_begin(GS_SET_BITBLTBUF(0, 0, 0, blk, 4, psm), c * texels, ty * 64, texels, 64, qw);
            uint8_t *d = (uint8_t *)&s_pkt[s_cur][s_n];
            const int x = (tpx + c * 64) & 1023;
            for (int j = 0; j < 64; j++) {
                memcpy(d, &g_vram[((tpy + ty * 64 + j) & 511) * 1024 + x], 128);
                d += 128;
            }
            s_n += qw;
        }
    ad(GS_REG_TEXFLUSH, 0);
#ifdef AC3_NATIVE_PS2
    hw_stats.tex_bytes += 8192u * (uint32_t)__builtin_popcount(changed);
#endif
}

/* ---- write-through: small VRAM writes into cached pages ----
 * A small rectangle written on the EE copy (a VRAM copy or upload) that
 * lies inside a cached page the slot is current for goes straight into the
 * slot, and the slot takes the tiles' new versions: the page stays valid
 * instead of reloading the tiles at its next use. AC3's sky rewrites a
 * 16x64 strip of its page before each depth band (2 KB instead of 8). */
static int wt_fits(const TexSlot *s, int x, int y, int w, int h)
{
    const int cols = s->depth == 0 ? 1 : s->depth == 1 ? 2 : 4;
    return x >= s->tpx && x + w <= s->tpx + cols * 64 && y >= s->tpy && y + h <= s->tpy + 256 &&
           s->tpx + cols * 64 <= 1024 && ((x - s->tpx) & 3) == 0 && (w & 3) == 0 && (w * 2 * h) % 16 == 0;
}

/* Is the slot current for every tile the rectangle touches? */
static int wt_current(const TexSlot *s, int x, int y, int w, int h)
{
    for (int ty = (y - s->tpy) >> 6; ty <= (y + h - 1 - s->tpy) >> 6; ty++)
        for (int c = (x - s->tpx) >> 6; c <= (x + w - 1 - s->tpx) >> 6; c++) {
            const int t = ((s->tpy >> 6) + ty) % 8 * 16 + ((s->tpx >> 6) + c) % 16;
            if (s->tver[ty * 4 + c] != s_tile_ver[t] || s_tile_gs[t]) return 0;
        }
    return 1;
}

static int texcache_write_through_begin(int x, int y, int w, int h, uint32_t *slots)
{
    *slots = 0;
    if (w * h > 64 * 64) return 0;   /* larger writes: the tiles reload at the next use */
    for (int i = 0; i < TEXC_SLOTS; i++) {
        const TexSlot *s = &s_slots[i];
        if (s->valid && s->tpx >= 0 && wt_fits(s, x, y, w, h) && wt_current(s, x, y, w, h)) *slots |= 1u << i;
    }
    return *slots != 0;
}

static void texcache_write_through_end(int x, int y, int w, int h, uint32_t slots)
{
    for (int i = 0; i < TEXC_SLOTS; i++) {
        if (!((slots >> i) & 1)) continue;
        TexSlot *s = &s_slots[i];
        const int blk = TEXC_BLOCK0 + i * TEXC_SLOT_BLKS;
        const int psm = s->depth == 0 ? GS_PSM_4 : s->depth == 1 ? GS_PSM_8 : GS_PSM_16;
        const int scale = s->depth == 0 ? 4 : s->depth == 1 ? 2 : 1;   /* texels per VRAM pixel */
        const int qw = (w * 2 * h + 15) / 16;
        image_begin(GS_SET_BITBLTBUF(0, 0, 0, blk, 4, psm), (x - s->tpx) * scale, y - s->tpy, w * scale, h, qw);
        uint8_t *d = (uint8_t *)&s_pkt[s_cur][s_n];
        for (int j = 0; j < h; j++) {
            memcpy(d, &g_vram[(y + j) * 1024 + x], (size_t)w * 2);
            d += w * 2;
        }
        s_n += qw;
        ad(GS_REG_TEXFLUSH, 0);
        for (int ty = (y - s->tpy) >> 6; ty <= (y + h - 1 - s->tpy) >> 6; ty++)   /* only the tiles written */
            for (int c = (x - s->tpx) >> 6; c <= (x + w - 1 - s->tpx) >> 6; c++)
                s->tver[ty * 4 + c] = s_tile_ver[((s->tpy >> 6) + ty) % 8 * 16 + ((s->tpx >> 6) + c) % 16];
        uint32_t v = 0;
        const int cols = s->depth == 0 ? 1 : s->depth == 1 ? 2 : 4;
        for (int ty = 0; ty < 4; ty++)
            for (int c = 0; c < cols; c++) v = v * 31 + s->tver[ty * 4 + c];
        s->ver = v;
        if (s->depth >= 2) { s_slots[i + 1].ver = v; memcpy(s_slots[i + 1].tver, s->tver, sizeof s->tver); }
#ifdef AC3_NATIVE_PS2
        hw_stats.tex_bytes += (uint32_t)(w * h * 2);
#endif
    }
}

/* Returns the GS block address of a cached 256x256 index texture for the page. */
static void page_mask(int tpx, int tpy, int depth, TileMask *mask)
{
    *mask = (TileMask){0};
    for (int ty = 0; ty < 4; ty++)
        for (int c = 0; c < (depth == 0 ? 1 : depth == 1 ? 2 : 4); c++) {
            int t = ((tpy >> 6) + ty) % 8 * 16 + ((tpx >> 6) + c) % 16;
            mask->word[t >> 5] |= 1u << (t & 31);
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
    page_mask(tpx, tpy, depth, &s_tmemos[m].mask);
    s_tmemos[m].valid = 1;
    return blk;
}

static int texture_slot_lookup(int tpx, int tpy, int depth)
{
    uint32_t ver = page_version(tpx, tpy, depth);
    const int span = depth >= 2 ? 2 : 1;           /* a 15-bit page: two slots, starting at an even one */
    int lru = -1;
    for (int i = 0; i < TEXC_SLOTS; i++) {
        TexSlot *s = &s_slots[i];
        if (s->valid && s->tpx == tpx && s->tpy == tpy && s->depth == depth) {
            if (s->ver == ver) { s->used = ++s_use_clock; return TEXC_BLOCK0 + i * TEXC_SLOT_BLKS; }
            /* stale: reload the tiles that changed, in place */
            uint32_t now[16], changed = 0;
            page_tile_versions(tpx, tpy, depth, now);
            for (int k = 0; k < 16; k++)
                if (now[k] != s->tver[k]) changed |= 1u << k;
            const int blk = TEXC_BLOCK0 + i * TEXC_SLOT_BLKS;
            upload_tiles(blk, tpx, tpy, depth, changed);
            memcpy(s->tver, now, sizeof now);
            s->ver = ver;
            s->used = ++s_use_clock;
            if (depth >= 2) { s_slots[i + 1].ver = ver; memcpy(s_slots[i + 1].tver, now, sizeof now); }
#ifdef AC3_NATIVE_PS2
            hw_stats.tex_uploads[depth >= 2 ? 2 : depth]++;
#endif
            return blk;
        }
    }
    if (lru < 0) {
        uint32_t best = ~0u;
        for (int i = 0; i + span <= TEXC_SLOTS; i += span) {
            if (pinned_slots & (((1u << span) - 1u) << i)) continue;
            uint32_t age = 0;                                /* the newest use among the slots it covers */
            for (int k = 0; k < span; k++)
                if (s_slots[i + k].valid && s_slots[i + k].used > age) age = s_slots[i + k].used;
            if (age < best) { best = age; lru = i; }
        }
    }
    if (lru < 0) rt_fatal("GS: material set exceeds texture cache");
    for (int k = 0; k < span; k++) {                        /* (what the slots held is gone, pairs whole) */
        const int i = lru + k;
        int drop[2] = { i, -1 };
        if (s_slots[i].valid && s_slots[i].depth >= 2)
            drop[1] = s_slots[i].tpx == -1 ? i - 1 : i + 1;   /* the other half of a 15-bit page */
        for (int d = 0; d < 2; d++) {
            if (drop[d] < 0 || drop[d] >= TEXC_SLOTS) continue;
            s_slots[drop[d]].valid = 0;
            for (int m = 0; m < TMEMO_N; m++)
                if (s_tmemos[m].valid && s_tmemos[m].slot == drop[d]) s_tmemos[m].valid = 0;
        }
    }
    TexSlot *s = &s_slots[lru];
    s->tpx = tpx; s->tpy = tpy; s->depth = depth; s->ver = ver; s->valid = 1; s->used = ++s_use_clock;
    page_tile_versions(tpx, tpy, depth, s->tver);
    if (span == 2) { s_slots[lru + 1] = *s; s_slots[lru + 1].tpx = -1; }   /* reserved by the pair */
    int blk = TEXC_BLOCK0 + lru * TEXC_SLOT_BLKS;
#ifdef AC3_NATIVE_PS2
    hw_stats.tex_uploads[depth >= 2 ? 2 : depth]++;
    hw_stats.tex_bytes += (depth >= 2 ? 512u : depth == 1 ? 256u : 128u) * 256u;
#endif
    if (depth >= 2) {                                        /* 256x256 PSMCT16, four 64-row chunks */
        for (int part = 0; part < 4; part++) {
            const int qw = 256 * 64 * 2 / 16;
            image_begin(GS_SET_BITBLTBUF(0, 0, 0, blk, 4, GS_PSM_16), 0, part * 64, 256, 64, qw);
            uint16_t *d = (uint16_t *)&s_pkt[s_cur][s_n];
            for (int j = 0; j < 64; j++) {
                const uint16_t *row = &g_vram[((tpy + part * 64 + j) & 511) * 1024];
                if (tpx + 256 <= 1024) memcpy(d, &row[tpx], 512);
                else for (int k = 0; k < 256; k++) d[k] = row[(tpx + k) & 1023];
                d += 256;
            }
            s_n += qw;
        }
        ad(GS_REG_TEXFLUSH, 0);
        return blk;
    }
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

/* ---- palettes ----
 * Each palette in use gets a row of the palette area (CT16, 256 wide), read
 * with CSM2 (TEXCLUT row). Keyed by position, size and the versions of the
 * tiles it lies in. */
typedef struct { int x, y, n; uint32_t ver; uint32_t used; int valid; } ClutRow;
static ClutRow s_clut[CLUT_ROWS];

static uint32_t clut_version(int x, int y, int n, TileMask *mask)
{
    *mask = (TileMask){0};
    uint32_t v = 0;
    for (int tx = x >> 6; tx <= ((x + n - 1) >> 6); tx++) {
        const int t = ((y >> 6) & 7) * 16 + (tx & 15);
        mask->word[t >> 5] |= 1u << (t & 31);
        s_marked.word[t >> 5] &= ~(1u << (t & 31));
        if (s_tile_gs[t]) {
#ifdef AC3_NATIVE_PS2
            const uint32_t before = hw_stats.reads;
#endif
            target_readback((tx & 15) * 64, (y >> 6) * 64, 64, 64);
#ifdef AC3_NATIVE_PS2
            hw_stats.read_clut += hw_stats.reads - before;
#endif
        }
        v = v * 31 + s_tile_ver[t];
    }
    return v;
}

/* The palette-area row holding the palette at (x, y), n entries. */
static int clut_row(int x, int y, int n, TileMask *mask)
{
    const uint32_t ver = clut_version(x, y, n, mask);
    int lru = 0;
    for (int r = 0; r < CLUT_ROWS; r++) {
        ClutRow *c = &s_clut[r];
        if (c->valid && c->x == x && c->y == y && c->n == n) {
            if (c->ver == ver) { c->used = ++s_use_clock; return r; }
            lru = r;
            goto load;
        }
        if (!c->valid || c->used < s_clut[lru].used) lru = r;
    }
load:;
    for (int m = 0; m < CMEMO_N; m++)                        /* the row is reused: memos of it go */
        if (s_cmemos[m].valid && s_cmemos[m].row == lru) s_cmemos[m].valid = 0;
    ClutRow *c = &s_clut[lru];
    c->x = x; c->y = y; c->n = n; c->ver = ver; c->valid = 1; c->used = ++s_use_clock;
    const int w = n < 16 ? 16 : n;                           /* (qword multiple) */
    const int qw = w * 2 / 16;
    image_begin(GS_SET_BITBLTBUF(0, 0, 0, CLUT_BLK, 256 / 64, GS_PSM_16), 0, lru, w, 1, qw);
    uint16_t *d = (uint16_t *)&s_pkt[s_cur][s_n];
    const uint16_t *row = &g_vram[(y & 511) * 1024];
    for (int k = 0; k < w; k++) d[k] = row[(x + k) & 1023];
    s_n += qw;
    ad(GS_REG_TEXFLUSH, 0);
    s_tex0 = ~0ull;                                          /* CLD=1: reload at the next TEX0 */
    return lru;
}

/* Palettes inside one 64x64 tile (all 16-colour ones, most 256-colour ones
 * do not qualify): a 64-entry table checked against that tile's version and
 * the row it was loaded into, so nothing has to drop entries when VRAM
 * changes; the scene uses more palettes than the eight memos below hold. */
static struct { int16_t x, y, n, row; uint32_t tver, cver; } s_cfast[64];

static int clut_row_memo_slow(int x, int y, int n);
/* clut_row through the memos (most polygons reuse a recent palette). */
static int clut_row_memo(int x, int y, int n)
{
    const int one_tile = (x & 63) + n <= 64;
    const int t = ((y >> 6) & 7) * 16 + ((x >> 6) & 15);
    const unsigned slot = ((unsigned)x >> 4 ^ (unsigned)y * 5u ^ (unsigned)n) & 63u;
    if (one_tile) {
        const int row = s_cfast[slot].row;
        if (s_cfast[slot].x == x && s_cfast[slot].y == y && s_cfast[slot].n == n &&
            s_cfast[slot].tver == s_tile_ver[t] && !s_tile_gs[t] && s_clut[row].valid && s_clut[row].x == x &&
            s_clut[row].y == y && s_clut[row].n == n && s_clut[row].ver == s_cfast[slot].cver) {
            s_clut[row].used = ++s_use_clock;
            return row;
        }
    }
    const int row = clut_row_memo_slow(x, y, n);
    if (one_tile) {
        s_cfast[slot].x = (int16_t)x; s_cfast[slot].y = (int16_t)y; s_cfast[slot].n = (int16_t)n;
        s_cfast[slot].row = (int16_t)row; s_cfast[slot].tver = s_tile_ver[t]; s_cfast[slot].cver = s_clut[row].ver;
    }
    return row;
}

static int clut_row_memo_slow(int x, int y, int n)
{
    for (int m = 0; m < CMEMO_N; m++)
        if (s_cmemos[m].valid && s_cmemos[m].x == x && s_cmemos[m].y == y && s_cmemos[m].n == n) {
            s_clut[s_cmemos[m].row].used = ++s_use_clock;
            return s_cmemos[m].row;
        }
    TileMask mask;
    const int row = clut_row(x, y, n, &mask);
    const int m = s_cmemo_next;
    s_cmemo_next = (s_cmemo_next + 1) % CMEMO_N;
    s_cmemos[m].x = x; s_cmemos[m].y = y; s_cmemos[m].n = n; s_cmemos[m].row = row;
    s_cmemos[m].mask = mask;
    s_cmemos[m].valid = 1;
    return row;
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


/* The memory map changed (480 lines <-> 720p): nothing cached is where it was. */
static void texcache_reset(void)
{
    for (int i = 0; i < TEXC_SLOTS_MAX; i++) s_slots[i].valid = 0;
    for (int r = 0; r < CLUT_ROWS; r++) s_clut[r].valid = 0;
    for (int m = 0; m < TMEMO_N; m++) s_tmemos[m].valid = 0;
    for (int m = 0; m < CMEMO_N; m++) s_cmemos[m].valid = 0;
}
