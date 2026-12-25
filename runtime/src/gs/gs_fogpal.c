/*
 * gs/gs_fogpal.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * The terrain's fog palettes without moving them.
 *
 * The game has one place in VRAM for the terrain's 64 palettes (320..335,
 * 256..319) and copies another set there for each of 16 depth bands, between
 * the bands' tiles in the ordering table (ports/exe_e/sky_copy.c): 40 copies,
 * a rectangle in the sky's colour, and a pixel per blinking light and band
 * (ports/exe_c/palette_depth.c). The sets themselves lie elsewhere in VRAM
 * and never change during a mission:
 *
 *   even bands i: 16 x 64 pixels at (320 + 8 (i & 6), 384 + 8 (i & 8)),
 *                 in the image, where the GS reads palettes directly;
 *   odd bands i:  four times 16 x 16 at (32 (i & 6) + 16 part,
 *                 240 + 32 (i & 8)), under the framebuffers.
 *
 * So a copy only notes, for each of the 64 rows, which set's row it now is
 * (s_fr), and a palette is looked up at its source: an even band's in the
 * image, an odd one's in its own place in the palette area (rows 32..63,
 * loaded once). A row a light changes keeps its colours here and goes through
 * the palette cache like any other. TEX0 and TEXCLUT of a material therefore
 * are the same in every picture, and no tile's version moves.
 *
 * Whoever else reads the 64 rows gets their colours (fogpal_read) or has
 * them written first (fogpal_real); whoever writes a set while rows still
 * stand for it leaves them its old colours (fogpal_written).
 *
 * Compiled as part of gs_backend.c (one translation unit: the parts share
 * the backend's private state); not built on its own.
 */
#define FP_X 320
#define FP_Y 256
#define FP_TILE 69                           /* the 64x64 tile the rows lie in */
#define FP_ROW0 32                           /* the odd bands' place in the palette area */
enum { FR_VRAM = 0, FR_SET = 1, FR_OWN = 1025, FR_FLAT = 1100 };   /* s_fr: the row is in VRAM; row (n - 1) & 63 of set (n - 1) >> 6; its own colours; the sky's */
int g_fog_palettes = 1;                      /* 0 (native_batch +262144): copied as before */
static uint16_t s_fr[64] AC3_HOT;
static int s_fr_any;                         /* rows that are not in VRAM */
#define FP_FLAT 16
static int s_fp_band, s_fp_band_kept;        /* the band whose palettes are due (the newest copy's), FP_FLAT: beyond them (gs_tile_pages.c) */
static uint16_t s_fr_own[64][16] __attribute__((aligned(16))), s_fr_flat[16] __attribute__((aligned(16)));
static struct { uint32_t gen; int16_t slot; } s_fr_slot[65];                  /* the palette slot of a row's own colours (64: the flat ones) */
static uint16_t s_fp_col[16][64][16] __attribute__((aligned(16)));            /* the sets' colours */
static uint32_t s_fp_known, s_fp_loaded;     /* a bit a set: colours here, and (odd ones) in the palette area */
static uint32_t s_fp_copies, s_fp_fallback, s_fp_reals, s_fp_lights, s_fp_serves;

static int clut_by_colours(const uint16_t *col, int x, int y, uint32_t ver);  /* gs_texcache.c */
static int readback_tile(int tx, int ty, int x, int y, int w, int h);         /* gs_display.c */

static inline void fr_put(int r, uint16_t v) { s_fr_any += (v != 0) - (s_fr[r] != 0); s_fr[r] = v; }

static const uint16_t *fogpal_colours(int r)
{
    const int v = s_fr[r];
    return v == FR_FLAT ? s_fr_flat : v >= FR_OWN ? s_fr_own[r] : s_fp_col[(v - 1) >> 6][(v - 1) & 63];
}

/* Rows r0..r1 written to VRAM where they are not there: somebody reads the
 * texture page over them, or changes part of a row. */
static void fogpal_real(int r0, int r1)
{
    static uint16_t buf[64][16] __attribute__((aligned(16)));
    for (int r = r0; r <= r1; ) {
        int n = 0;
        for (; r + n <= r1 && s_fr[r + n]; n++) memcpy(buf[n], fogpal_colours(r + n), 32);
        for (int k = 0; k < n; k++) fr_put(r + k, FR_VRAM);
        if (n) { s_fp_reals++; vram_store(FP_X, FP_Y + r, 16, n, buf[0], 16); }
        r += n + 1;
    }
}

/* the rows a rectangle touches; 0: none */
static inline int fogpal_rows(int x, int y, int w, int h, int *r0, int *r1)
{
    if (x >= FP_X + 16 || x + w <= FP_X || y >= FP_Y + 64 || y + h <= FP_Y) return 0;
    *r0 = y > FP_Y ? y - FP_Y : 0;
    *r1 = y + h < FP_Y + 64 ? y + h - FP_Y - 1 : 63;
    return 1;
}

/* can a rectangle over the rows be read here, without VRAM? */
static int fogpal_serves(int x, int w, int h, int r0, int r1)
{
    int all = x >= FP_X && x + w <= FP_X + 16 && r1 - r0 + 1 == h;
    for (int r = r0; all && r <= r1; r++) all = s_fr[r] != 0;
    return all;
}
/* before a rectangle is read in a place where nothing may be written */
static void fogpal_ready(int x, int y, int w, int h)
{
    int r0, r1;
    if (fogpal_rows(x, y, w, h, &r0, &r1) && !fogpal_serves(x, w, h, r0, r1)) fogpal_real(r0, r1);
}

/* vram_read (no wrapping): answered here (1), or the rows made real first */
static int fogpal_read(int x, int y, int w, int h, uint16_t *dst, int stride)
{
    int r0, r1;
    if (!fogpal_rows(x, y, w, h, &r0, &r1)) return 0;
    if (!fogpal_serves(x, w, h, r0, r1)) { fogpal_real(r0, r1); return 0; }
    s_fp_serves++;
    for (int r = r0; r <= r1; r++, dst += stride) memcpy(dst, fogpal_colours(r) + (x - FP_X), (size_t)w * 2);
    return 1;
}

/* The sets whose pixels lie in a rectangle: bits (over all of the odd ones' 64 x 16) */
static uint32_t fogpal_sets(int x, int y, int w, int h)
{
    uint32_t m = 0;
    if (x < 384 && x + w > 320 && y + h > 384)
        for (int c = 0; c < 4; c++)
            if (x < 336 + 16 * c && x + w > 320 + 16 * c) m |= (y < 448 ? 1u << 2 * c : 0) | (y + h > 448 ? 1u << (2 * c + 8) : 0);
    if (x < 256 && ((y < 256 && y + h > 240) || y + h > 496))
        for (int c = 0; c < 4; c++)
            if (x < 64 + 64 * c && x + w > 64 * c) m |= (y < 256 && y + h > 240 ? 1u << (2 * c + 1) : 0) | (y + h > 496 ? 1u << (2 * c + 9) : 0);
    return m;
}

/* These sets' pixels change: rows standing for them keep the old colours */
static void fogpal_drop(uint32_t sets)
{
    for (int r = 0; s_fr_any && r < 64; r++)
        if (s_fr[r] && s_fr[r] < FR_OWN && ((sets >> ((s_fr[r] - 1) >> 6)) & 1)) {
            memcpy(s_fr_own[r], fogpal_colours(r), 32);
            s_fr_slot[r].gen = 0;
            fr_put(r, (uint16_t)(FR_OWN + r));
        }
    s_fp_known &= ~sets; s_fp_loaded &= ~sets;
    s_state_epoch++;
}

/* VRAM (x, y, w, h) (no wrapping) is about to be written */
static void fogpal_written(int x, int y, int w, int h)
{
    const uint32_t sets = s_fp_known ? fogpal_sets(x, y, w, h) & s_fp_known : 0;
    if (sets) fogpal_drop(sets);
    int r0, r1;
    if (!s_fr_any || !fogpal_rows(x, y, w, h, &r0, &r1)) return;
    if (x <= FP_X && x + w >= FP_X + 16) for (int r = r0; r <= r1; r++) fr_put(r, FR_VRAM);
    else fogpal_real(r0, r1);
}

/* A VRAM copy: 1 when it is one of the bands' and has been noted. */
int gsb_fog_copy(int sx, int sy, int dx, int dy, int w, int h)
{
    if (dx != FP_X || w != 16 || dy < FP_Y || dy + h > FP_Y + 64 || !g_fog_palettes) return 0;
    int set, row = dy - FP_Y;
    if (h == 64 && (sy == 384 || sy == 448) && sx >= 320 && sx < 384 && !(sx & 15)) {
        set = (sx - 320) >> 3 | (sy - 384) >> 3;
        if (s_tile_gs[(sy >> 6) * 16 + 5]) { s_fp_fallback++; fogpal_drop(1u << set); return 0; }
        if (!((s_fp_known >> set) & 1)) vram_read(sx, sy, 16, 64, s_fp_col[set][0], 16);
    } else if (h == 16 && (sy == 240 || sy == 496) && sx < 256 && (sx & 63) == row && !(row & 15)) {
        const int tx = sx >> 6;
        set = tx * 2 + 1 + (sy == 496 ? 8 : 0);
        if (readback_tile(tx, sy >> 6, sx, sy, 16, 16)) { s_fp_fallback++; fogpal_drop(1u << set); return 0; }
        if (!((s_fp_known >> set) & 1))
            for (int part = 0; part < 4; part++) vram_read(tx * 64 + 16 * part, sy, 16, 16, s_fp_col[set][16 * part], 16);
    } else return 0;
    s_fp_known |= 1u << set;
    s_fp_band = set;
    s_fp_copies++;
    s_state_epoch++;
    for (int r = row; r < row + h; r++) fr_put(r, (uint16_t)(FR_SET + set * 64 + r));
    return 1;
}

/* One pixel stored over a row that is not in VRAM (a light): 1 when kept here. */
static int fogpal_pixel(int x, int y, uint16_t px)
{
    const int r = y - FP_Y;
    if (!s_fr[r]) return 0;
    if (s_fr[r] != FR_OWN + r) {
        memcpy(s_fr_own[r], fogpal_colours(r), 32);
        fr_put(r, (uint16_t)(FR_OWN + r));
    }
    s_fr_own[r][x - FP_X] = px;
    s_fr_slot[r].gen = 0;
    s_fp_lights++;
    s_state_epoch++;
    return 1;
}

/* A rectangle in one colour over exactly the 64 rows (the band beyond the
 * last one): 1 when noted, no pixel drawn. */
int gsb_fog_flat(int x, int y, int w, int h, uint16_t px)
{
    if (x != FP_X || y != FP_Y || w != 16 || h != 64 || !g_fog_palettes) return 0;
    if (s_fr_flat[0] != px) {
        /* (rows still standing for the last colour) */
        for (int r = 0; r < 64; r++)
            if (s_fr[r] == FR_FLAT) { memcpy(s_fr_own[r], s_fr_flat, 32); s_fr_slot[r].gen = 0; fr_put(r, (uint16_t)(FR_OWN + r)); }
        for (int i = 0; i < 16; i++) s_fr_flat[i] = px;
        s_fr_slot[64].gen = 0;
    }
    for (int r = 0; r < 64; r++) fr_put(r, FR_FLAT);
    s_fp_band = FP_FLAT;
    s_state_epoch++;
    return 1;
}

/* the sky's one colour as a palette (0: it was never said) */
static int fogpal_flat_clut(uint64_t *texclut)
{
    if (!s_fr_flat[0]) return 0;
    int slot = s_fr_slot[64].slot;
    if (s_fr_slot[64].gen && s_clut[slot].valid && s_clut[slot].gen == s_fr_slot[64].gen) s_clut[slot].used = ++s_use_clock;
    else {
        slot = clut_by_colours(s_fr_flat, FP_X, FP_Y, 0);
        s_fr_slot[64].slot = (int16_t)slot;
        s_fr_slot[64].gen = s_clut[slot].gen;
    }
    *texclut = clut_texclut(slot);
    return CLUT_BLK;
}

/* The palette of row y: TEXCLUT and the CLUT buffer; 0 when VRAM has it. */
static int fogpal_clut(int y, uint64_t *texclut)
{
    const int r = y - FP_Y, v = s_fr[r];
    if (!v) return 0;
    if (v < FR_OWN) {
        const int set = (v - 1) >> 6, row = (v - 1) & 63;
        if (!(set & 1)) {
            world_reads_image(IMG_X0, 384 + 8 * (set & 8) + row, 16);
            *texclut = GS_SET_TEXCLUT(IMG_FBW, (set & 6) >> 1, 384 + 8 * (set & 8) + row);
            return IMG_BLK;
        }
        const int n = (set >> 1) * 64;
        if (!((s_fp_loaded >> set) & 1)) {
            world_loads_fog(set);
            image_begin(GS_SET_BITBLTBUF(0, 0, 0, CLUT_BLK, 256 / 64, GS_PSM_16), 0, FP_ROW0 + n / 16, 256, 4, 128);
            memcpy(&s_pkt[s_cur][s_n], s_fp_col[set], 2048);
            s_n += 128;
            ad(GS_REG_TEXFLUSH, 0);
            s_tex0 = ~0ull;
            s_fp_loaded |= 1u << set;
        }
        world_reads_fog(set);
        *texclut = GS_SET_TEXCLUT(256 / 64, (n + row) & 15, FP_ROW0 + ((n + row) >> 4));
        return CLUT_BLK;
    }
    const int k = v == FR_FLAT ? 64 : r;
    int slot = s_fr_slot[k].slot;
    if (s_fr_slot[k].gen && s_clut[slot].valid && s_clut[slot].gen == s_fr_slot[k].gen) s_clut[slot].used = ++s_use_clock;
    else {
        slot = clut_by_colours(v == FR_FLAT ? s_fr_flat : s_fr_own[r], FP_X, y, 0);
        s_fr_slot[k].slot = (int16_t)slot;
        s_fr_slot[k].gen = s_clut[slot].gen;
    }
    *texclut = clut_texclut(slot);
    return CLUT_BLK;
}

/* The rows as they stand at another band's turn (gpu_hooks.c, near_all): set
 * n's and the lights of its shade, each place << 16 | colour, place = row << 4
 * | x. 0: that set has not been seen yet. fogpal_keep/back: as they were. */
static uint16_t s_fr_kept[64], s_fr_own_kept[64][16] __attribute__((aligned(16)));
static int s_fr_own_any;
void gsb_fog_keep(void)
{
    memcpy(s_fr_kept, s_fr, sizeof s_fr);
    s_fp_band_kept = s_fp_band;
    s_fr_own_any = 0;
    for (int r = 0; r < 64; r++) s_fr_own_any |= s_fr[r] == FR_OWN + r;
    if (s_fr_own_any) memcpy(s_fr_own_kept, s_fr_own, sizeof s_fr_own);
}
void gsb_fog_back(void)
{
    s_fp_band = s_fp_band_kept;
    for (int r = 0; r < 64; r++) {
        fr_put(r, s_fr_kept[r]);
        if (s_fr_kept[r] == FR_OWN + r) { memcpy(s_fr_own[r], s_fr_own_kept[r], 32); s_fr_slot[r].gen = 0; }
    }
    s_state_epoch++;
}
int gsb_fog_use(int set, const uint32_t *lights, int n)
{
    if (!g_fog_palettes || !((s_fp_known >> set) & 1) || !s_fr_any) return 0;
    for (int r = 0; r < 64; r++) fr_put(r, (uint16_t)(FR_SET + set * 64 + r));
    s_fp_band = set;
    for (int i = 0; i < n; i++) fogpal_pixel(FP_X + (int)(lights[i] >> 16 & 15), FP_Y + (int)(lights[i] >> 20 & 63), (uint16_t)lights[i]);
    return 1;
}

/* the memory map changed: the palette area is somebody else's until now */
static void fogpal_reset(void) { s_fp_loaded = 0; }

#ifdef AC3_NATIVE_PS2
void gsb_fogpal_stats(uint32_t out[5])
{
    out[0] = s_fp_copies; out[1] = s_fp_fallback; out[2] = s_fp_reals; out[3] = s_fp_lights; out[4] = s_fp_serves;
}
#endif
