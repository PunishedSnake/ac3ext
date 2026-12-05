/*
 * gs/gs_vram.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * PS1 VRAM in GS memory, stage 1 of docs/VRAM_FREE.md: the texture area of
 * PS1 VRAM (x 320..1023, all 512 lines) as a CT16 image (the PS1 pixel is
 * the GS's PSMCT16 pixel), 704x512 at page s_map.vram, 11 pages wide.
 * Written in the GS stream where g_vram is written (vi_write: uploads, EE
 * copies, fills, software draws), so it is in step with the draws around
 * it; a tile whose version moved without such a write (a path not covered)
 * is stale until the end of the frame, when every stale tile is uploaded.
 * Palettes are read from it (CSM2 TEXCLUT into the image) wherever their
 * tiles are current; otherwise the palette cache serves them as before.
 * Test builds check it against g_vram: a few tiles a frame read back and
 * compared, the totals logged every 600 frames.
 *
 * Compiled as part of gs_backend.c; built with AC3_GS_VRAM (480 lines only:
 * the other GS memory maps have no room for it yet).
 */
#ifdef AC3_GS_VRAM

#define VI_TX0 (VRAM_IMG_X0 / 64)              /* the first tile column in the image */
static uint32_t s_vi_ver[128];                 /* tile versions the image holds */
static uint8_t  s_vi_ok[128];                  /* 1 = the tile is in the image */
static uint32_t s_vi_uploads, s_vi_bytes, s_vi_writes, s_vi_clut_hits, s_vi_clut_misses;

static void vram_image_reset(void)
{
    memset(s_vi_ok, 0, sizeof s_vi_ok);
}

/* tile t of g_vram into the image */
static void vi_upload_tile(int t)
{
    const int x = (t & 15) * 64, y = (t >> 4) * 64;
    image_begin(GS_SET_BITBLTBUF(0, 0, 0, s_map.vram * 32, VRAM_IMG_FBW, GS_PSM_16), x - VRAM_IMG_X0, y, 64, 64, 64 * 64 * 2 / 16);
    uint8_t *d = (uint8_t *)&s_pkt[s_cur][s_n];
    for (int j = 0; j < 64; j++, d += 128) memcpy(d, &g_vram[(y + j) * 1024 + x], 128);
    s_n += 64 * 64 * 2 / 16;
    s_vi_ver[t] = s_tile_ver[t];
    s_vi_ok[t] = 1;
    s_vi_uploads++;
    s_vi_bytes += 64 * 64 * 2;
}

/* g_vram's (x, y, w, h) into the image, after the EE wrote it: in the
 * stream, so draws after it see it. Tiles that were current before this
 * write (their version one behind: the write's own bump) stay current. */
static void vi_write(int x, int y, int w, int h)
{
    if (!s_map.vram || s_hr_off || w <= 0 || h <= 0) return;
    if (x + w > 1024 || y + h > 512 || y < 0) return;          /* (wrapping writes: synced at the frame's end) */
    if (x < VRAM_IMG_X0) { w -= VRAM_IMG_X0 - x; x = VRAM_IMG_X0; if (w <= 0) return; }
    {   int any = 0;                                              /* (all inside targets: drawn there, not here) */
        for (int ty = y >> 6; ty <= (y + h - 1) >> 6 && !any; ty++)
            for (int tx = x >> 6; tx <= (x + w - 1) >> 6; tx++) if (!s_tile_gs[ty * 16 + tx]) { any = 1; break; }
        if (!any) return; }
    const int x0 = x & ~7, x1 = (x + w + 7) & ~7;               /* whole qwords a row */
    const int tw = x1 - x0;
    for (int y0 = y; y0 < y + h; ) {                              /* in parts that fit the packet buffer */
        const int rows = (y + h - y0) < (8192 / tw) ? (y + h - y0) : (8192 / tw);
        const int qw = tw * rows * 2 / 16;
        image_begin(GS_SET_BITBLTBUF(0, 0, 0, s_map.vram * 32, VRAM_IMG_FBW, GS_PSM_16), x0 - VRAM_IMG_X0, y0, tw, rows, qw);
        uint8_t *d = (uint8_t *)&s_pkt[s_cur][s_n];
        for (int j = 0; j < rows; j++, d += tw * 2) memcpy(d, &g_vram[(y0 + j) * 1024 + x0], (size_t)tw * 2);
        s_n += qw;
        y0 += rows;
    }
    ad(GS_REG_TEXFLUSH, 0);
    s_tex0 = ~0ull;                                               /* (CLD=1: palettes reload at the next TEX0) */
    for (int ty = y >> 6; ty <= (y + h - 1) >> 6; ty++)
        for (int tx = x >> 6; tx <= (x + w - 1) >> 6; tx++) {
            const int t = ty * 16 + tx;
            if (s_vi_ok[t] && s_vi_ver[t] + 1 == s_tile_ver[t]) s_vi_ver[t] = s_tile_ver[t];
        }
    s_vi_writes++;
    s_vi_bytes += (uint32_t)(tw * h * 2);
}

void gsb_vram_written(int x, int y, int w, int h) { vi_write(x, y, w, h); }

/* A palette at (x, y), n entries, from the image: TEXCLUT (CSM2) returned,
 * and the CBP; 0 when its tiles are not current there (the palette cache
 * serves it). */
static int vram_image_clut(int x, int y, int n, uint64_t *texclut)
{
    if (!s_map.vram || s_hr_off || x < VRAM_IMG_X0 || x + n > 1024) return 0;
    y &= 511;
    for (int tx = x >> 6; tx <= (x + n - 1) >> 6; tx++) {
        const int t = (y >> 6) * 16 + tx;
        if (!s_vi_ok[t] || s_vi_ver[t] != s_tile_ver[t] || s_tile_gs[t]) { s_vi_clut_misses++; return 0; }
    }
    s_vi_clut_hits++;
    *texclut = GS_SET_TEXCLUT(VRAM_IMG_FBW, (x - VRAM_IMG_X0) >> 4, y);
    return s_map.vram * 32;
}

/* every changed tile into the image (end of frame) */
static void vram_image_sync(void)
{
    if (!s_map.vram || s_hr_off) return;
    for (int t = 0; t < 128; t++) {
        if ((t & 15) < VI_TX0 || s_tile_gs[t]) continue;     /* (left of the image: the targets) */
        if (!s_vi_ok[t] || s_vi_ver[t] != s_tile_ver[t]) {
#ifdef AC3_TEST_SCRIPT
            { static int n; if (s_vi_ok[t] && n++ < 40) rt_log("vram image: tile %d,%d stale at the frame's end (%u behind)\n", (t & 15) * 64, (t >> 4) * 64, s_tile_ver[t] - s_vi_ver[t]); }
#endif
            vi_upload_tile(t);
        }
    }
}

#if defined(AC3_TEST_SCRIPT) && !defined(AC3_NO_VRAM_CHECK)
/* a few image tiles read back and compared with g_vram */
static void vram_image_check(void)
{
    static uint32_t frame, next, checked, differ, first_logged;
    if (!s_map.vram || s_hr_off) return;
    frame++;
    for (int k = 0; k < 2; k++) {
        int t;
        do { next = (next + 37) & 127; t = (int)next; } while ((t & 15) < VI_TX0);
        if (!s_vi_ok[t]) continue;
        const int x = (t & 15) * 64, y = (t >> 4) * 64;
        const uint16_t *img = gs_read_raw(GS_SET_BITBLTBUF(s_map.vram * 32, VRAM_IMG_FBW, GS_PSM_16, 0, 0, 0), x - VRAM_IMG_X0, y, 64, 64);
        int bad = 0, bx = 0, by = 0;
        for (int j = 0; j < 64 && !bad; j++)
            for (int i = 0; i < 64; i++)
                if (img[j * 64 + i] != g_vram[(y + j) * 1024 + x + i]) { bad = 1; bx = i; by = j; break; }
        checked++;
        if (bad) {
            differ++;
            if (first_logged++ < 16)
                rt_log("vram image: tile %d,%d differs at +%d,+%d: %04x vs g_vram %04x\n", x, y, bx, by,
                       img[by * 64 + bx], g_vram[(y + by) * 1024 + x + bx]);
        }
    }
    if (frame % 600 == 0)
        rt_log("vram image: %u tiles checked, %u differ; %u writes, %u stale tiles at frame ends, %u KB; palettes %u from it, %u not\n",
               checked, differ, s_vi_writes, s_vi_uploads, s_vi_bytes >> 10, s_vi_clut_hits, s_vi_clut_misses);
}
#else
static void vram_image_check(void) {}
#endif

static void vram_image_frame(void)
{
    vram_image_sync();
    vram_image_check();
}

#else
static void vram_image_reset(void) {}
static void vram_image_frame(void) {}
static void vi_write(int x, int y, int w, int h) { (void)x; (void)y; (void)w; (void)h; }
static int vram_image_clut(int x, int y, int n, uint64_t *texclut) { (void)x; (void)y; (void)n; (void)texclut; return 0; }
void gsb_vram_written(int x, int y, int w, int h) { (void)x; (void)y; (void)w; (void)h; }
#endif /* AC3_GS_VRAM */
