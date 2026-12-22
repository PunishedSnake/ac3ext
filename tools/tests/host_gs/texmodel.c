/* What the GS holds after the stream so far (transfers only, each buffer in its own linear texels), and a random
 * run of uploads, copies and fills of the texture area against the pages and palettes the renderer hands out. */
typedef struct { int base, blks, psm, bw, live; uint32_t *px; } Buf;   /* px: 1024 x 512 texels, ~0u undefined */
static Buf s_buf[512]; static int s_nbuf;
static uint64_t s_mreg[256]; static unsigned m_trans, m_copies;
static int m_blocks(int psm, int bw, int y1) { /* blocks a buffer's rows up to y1 touch (whole pages) */
    const int pw = psm == GS_PSM_4 || psm == GS_PSM_8 ? 128 : 64, ph = psm == GS_PSM_4 ? 128 : 64;
    return (bw * 64 / pw ? bw * 64 / pw : 1) * ((y1 + ph - 1) / ph) * 32; }
static Buf *m_buf(int base, int psm, int bw, int blks)
{
    Buf *hit = NULL;
    for (int i = 0; i < s_nbuf; i++) { Buf *b = &s_buf[i]; if (!b->live) continue;
        if (b->base == base && b->psm == psm && b->bw == bw) { hit = b; if (blks > b->blks) b->blks = blks; continue; }
    }
    if (!hit) { int i = 0; while (i < s_nbuf && s_buf[i].live) i++; if (i == 512) abort(); if (i == s_nbuf) s_nbuf++; hit = &s_buf[i];
        if (!hit->px) hit->px = malloc(1024 * 512 * 4); memset(hit->px, 0xFF, 1024 * 512 * 4); *hit = (Buf){ base, blks, psm, bw, 1, hit->px }; }
    for (int i = 0; i < s_nbuf; i++) { Buf *b = &s_buf[i]; if (b == hit || !b->live) continue; if (b->base < base + blks && base < b->base + b->blks) b->live = 0; }
    return hit;
}
static void m_image(const uint8_t *d, int bytes)
{
    const uint64_t blt = s_mreg[GS_REG_BITBLTBUF], pos = s_mreg[GS_REG_TRXPOS], reg = s_mreg[GS_REG_TRXREG];
    const int dbp = blt >> 32 & 0x3FFF, dbw = blt >> 48 & 63, psm = blt >> 56 & 63, x = pos >> 32 & 0x7FF, y = pos >> 48 & 0x7FF, w = reg & 0xFFF, h = reg >> 32 & 0xFFF;
    const int bpp = psm == GS_PSM_4 ? 4 : psm == GS_PSM_8 ? 8 : psm == GS_PSM_16 || psm == GS_PSM_16S ? 16 : 0; if (!bpp) { printf("psm %d\n", psm); abort(); }
    if ((w * h * bpp + 7) / 8 > bytes) { printf("transfer %dx%d psm %d has %d bytes\n", w, h, psm, bytes); abort(); }
    Buf *b = m_buf(dbp, psm, dbw, dbp == IMG_BLK ? 88 * 32 : dbp == CLUT_BLK ? 128 : m_blocks(psm, dbw, y + h) > 128 && psm == GS_PSM_4 ? 128 : psm == GS_PSM_4 && dbw == 2 ? (w * h / 512 ? w * h / 512 : 1) : m_blocks(psm, dbw, y + h));
    ++m_trans;
    for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) { const long k = (long)j * w + i; b->px[(y + j) * 1024 + x + i] = bpp == 4 ? d[k >> 1] >> (4 * (k & 1)) & 15 : bpp == 8 ? d[k] : ((uint16_t *)d)[k]; }
}
static void m_local(void)
{
    const uint64_t blt = s_mreg[GS_REG_BITBLTBUF], pos = s_mreg[GS_REG_TRXPOS], reg = s_mreg[GS_REG_TRXREG];
    const int sbp = blt & 0x3FFF, sbw = blt >> 16 & 63, spsm = blt >> 24 & 63, dbp = blt >> 32 & 0x3FFF, dbw = blt >> 48 & 63, psm = blt >> 56 & 63;
    if (spsm != GS_PSM_16 || psm != GS_PSM_16) return; ++m_copies;
    Buf *s = m_buf(sbp, spsm, sbw, 1), *d = m_buf(dbp, psm, dbw, 1); const int sx = pos & 0x7FF, sy = pos >> 16 & 0x7FF, dx = pos >> 32 & 0x7FF, dy = pos >> 48 & 0x7FF, w = reg & 0xFFF, h = reg >> 32 & 0xFFF;
    for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) d->px[(dy + j) * 1024 + dx + i] = s->px[(sy + j) * 1024 + sx + i];
}
static void m_chain(const uint64_t *c, int n)
{
    static uint32_t *st; static int cap; int nst = 0;
    #define PUT(p, k) do { if (nst + (k) > cap) st = realloc(st, 4ul * (cap = 2 * (nst + (k)) + 65536)); memcpy(st + nst, p, 4ul * (k)); nst += (k); } while (0)
    for (int i = 0; i < n;) { const uint64_t t = c[2 * i]; const int id = t >> 28 & 7, qwc = t & 0xFFFF; PUT(&c[2 * i + 1], 2);
        if (id == 1) { PUT(&c[2 * i + 2], 4 * qwc); i += 1 + qwc; } else if (id == 3) { PUT((void *)(uintptr_t)(uint32_t)(t >> 32), 4 * qwc); i++; } else break; }
    for (int i = 0; i < nst;) { const uint32_t v = st[i++], cmd = v >> 24, num = v >> 16 & 255, imm = v & 0xFFFF;
        if (cmd == 0x4A) { i += 2 * (num ? num : 256); continue; }
        if (cmd >= 0x60 && cmd < 0x80) { const int vl = cmd & 3, vn = cmd >> 2 & 3; i += ((num ? num : 256) * (vn + 1) * (vl == 0 ? 4 : vl == 1 ? 2 : 1) + 3) / 4; continue; }
        if (cmd != 0x50) continue;
        const uint64_t *q = (uint64_t *)(st + i); const int k = imm ? imm : 65536; i += 4 * k;
        for (int j = 0; j < k;) { const uint64_t g = q[2 * j]; const int nl = g & 0x7FFF, flg = g >> 58 & 3, nr = g >> 60 ? g >> 60 : 16; ++j;
            if (flg == 2) { m_image((uint8_t *)&q[2 * j], nl * 16); j += nl; continue; }
            if (flg == 0) { if (nr == 1 && (q[2 * (j - 1) + 1] & 15) == 14) for (int a = 0; a < nl; a++) { const int r = q[2 * (j + a) + 1] & 255; s_mreg[r] = q[2 * (j + a)]; if (r == GS_REG_TRXDIR && (s_mreg[r] & 3) == 2) m_local(); } j += nl * nr; }
            else j += (nl * nr + 1) / 2; } }
}
static uint32_t t_rng = 5; static uint32_t t_rnd(uint32_t n) { t_rng = t_rng * 1664525u + 1013904223u; return (t_rng >> 8) % n; }
static int t_settle; static unsigned t_pages, t_cluts, t_levels, t_bad;
static void t_store(int x, int y, int w, int h, const uint16_t *src) { gsb_note_image(x, y, w, h); vram_store(x, y, w, h, src, w); for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) g_dump[(y + j) & 511][(x + i) & 1023] = src[j * w + i]; }
static void t_copy(int sx, int sy, int dx, int dy, int w, int h)
{
    static uint16_t b[256 * 256]; gsb_note_fog_copy(sx, sy, dx, dy, w, h); gsb_note_copy_dest(dx, dy, w, h);
    if (gsb_copy(sx, sy, dx, dy, w, h, 0)) abort();
    vram_read(sx, sy, w, h, b, w); for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) if (b[j * w + i] != g_dump[sy + j][sx + i]) { ++t_bad; }
    vram_store(dx, dy, w, h, b, w); for (int j = 0; j < h; j++) memcpy(&g_dump[dy + j][dx], b + j * w, 2 * w);
}
static void t_page(int tpx, int tpy, int depth)
{
    const int blk = texture_slot(tpx, tpy, depth); gsb_flush(); ++t_pages; Buf *b = NULL;
    for (int i = 0; i < s_nbuf; i++) if (s_buf[i].live && s_buf[i].base == blk && s_buf[i].psm == (depth == 0 ? GS_PSM_4 : depth == 1 ? GS_PSM_8 : GS_PSM_16) && s_buf[i].bw == 4) b = &s_buf[i];
    if (!b) { printf("page %d,%d depth %d: nothing at its block %d\n", tpx, tpy, depth, blk); ++t_bad; return; }
    unsigned bad = 0;
    for (int v = 0; v < 256; v++) for (int u = 0; u < 256; u++) { const uint16_t *row = g_dump[(tpy + v) & 511]; const uint32_t want = depth == 0 ? row[(tpx + (u >> 2)) & 1023] >> (4 * (u & 3)) & 15 : depth == 1 ? row[(tpx + (u >> 1)) & 1023] >> (8 * (u & 1)) & 255 : row[(tpx + u) & 1023]; bad += b->px[v * 1024 + u] != want; }
    if (bad) { if (t_bad++ < 10) printf("page %d,%d depth %d: %u texels differ\n", tpx, tpy, depth, bad); }
}
static void t_clut(int x, int y, int n)
{
    uint64_t tc = 0; const int cbp = clut_ref(x, y, n, &tc); gsb_flush(); ++t_cluts; Buf *b = NULL;
    for (int i = 0; i < s_nbuf; i++) if (s_buf[i].live && s_buf[i].base == cbp && s_buf[i].psm == GS_PSM_16) b = &s_buf[i];
    const int cou = (tc >> 6 & 63) * 16, cov = tc >> 12 & 1023; unsigned bad = !b;
    for (int i = 0; b && i < n; i++) bad += b->px[cov * 1024 + cou + i] != g_dump[y][x + i];
    if (bad && t_bad++ < 10) printf("palette %d,%d (%d): %u colours differ (cbp %d cou %d cov %d)\n", x, y, n, bad, cbp, cou, cov);
}
/* a page's levels against the rule with the palettes that show each cell */
static void t_mips(int li)
{
    MipLayer *l = &s_mpl[li]; const int tpx = (l->page & 15) * 64, tpy = (l->page >> 4) * 256, p = (int)t_rnd(l->npal), cx = (l->clut[p] & 63) * 16, cy = l->clut[p] >> 6; int b3[3]; uint64_t used = 0;
    if (!page_mips(tpx, tpy, cx, cy, b3, &used)) return;
    gsb_flush(); ++t_levels; static uint8_t page[32768], a[3][8192]; for (int v = 0; v < 256; v++) memcpy(page + 128 * v, &g_dump[tpy + v][tpx], 128);
    for (int k = 0; k < l->npal; k++) { const int x = (l->clut[k] & 63) * 16, y = mpl_row(x, l->clut[k] >> 6); mip_down(2, page, 256, 256, a[0], &g_dump[y][x]); mip_down(2, a[0], 128, 128, a[1], &g_dump[y][x]); mip_down(2, a[1], 64, 64, a[2], &g_dump[y][x]);
        for (int m = 0; m < 3; m++) { Buf *b = NULL; for (int i = 0; i < s_nbuf; i++) if (s_buf[i].live && s_buf[i].base == b3[m] && s_buf[i].psm == GS_PSM_4 && s_buf[i].bw == 2) b = &s_buf[i];
            if (!b) { if (t_bad++ < 10) printf("level %d of layer %d not at %d\n", m + 1, li, b3[m]); return; }
            const int w = 128 >> m, c = 3 - m - 1; unsigned bad = 0;
            for (int v = 0; v < w; v++) for (int u = 0; u < w; u++) if (l->cell[(v >> c) * 32 + (u >> c)] == k) bad += b->px[v * 1024 + u] != (a[m][(v * w + u) >> 1] >> (4 * (u & 1)) & 15);
            if (bad && t_bad++ < 10) printf("layer %d level %d palette %d: %u texels differ\n", li, m + 1, k, bad); } }
}
void tex_random(int rounds)
{
    extern void (*g_on_chain)(const uint64_t *, int); g_on_chain = m_chain; static uint16_t src[256 * 256];
    { static uint16_t row[704 * 64]; for (int y = 0; y < 512; y += 16) { for (int j = 0; j < 16; j++) memcpy(row + 704 * j, &g_dump[y + j][320], 1408); vram_store(320, y, 704, 16, row, 704); } }
    for (int r = 0; r < rounds; r++) {
        if (t_rnd(3) == 0) {   /* a write */
            const int kind = (int)t_rnd(6);
            if (kind == 0) { const int w = 1 + (int)t_rnd(120), h = 1 + (int)t_rnd(100), x = 320 + (int)t_rnd(704 - w), y = (int)t_rnd(512 - h); for (int i = 0; i < w * h; i++) src[i] = (uint16_t)t_rnd(65536); t_store(x, y, w, h, src); }
            else if (kind < 3) { src[0] = (uint16_t)t_rnd(65536); t_store(320 + (int)t_rnd(16), 256 + (int)t_rnd(64), 1, 1, src); }
            else if (kind == 3) t_copy(320 + 16 * (int)t_rnd(4), 384 + 64 * (int)t_rnd(2), 320, 256, 16, 64);
            else if (kind == 4) { for (int i = 0; i < 16; i++) src[i] = (uint16_t)t_rnd(65536); t_store(320 + 16 * (int)t_rnd(44), (int)t_rnd(512), 16, 1, src); }
            else { const int w = 1 + (int)t_rnd(64), h = 1 + (int)t_rnd(64); t_copy(320 + (int)t_rnd(640), (int)t_rnd(448), 320 + (int)t_rnd(640), (int)t_rnd(448), w, h); }
        }
        const int k = (int)t_rnd(10);
        if (k < 4) { const int d = t_rnd(8) ? 0 : 1 + (int)t_rnd(2); t_page(320 + 64 * (int)t_rnd(d == 0 ? 11 : d == 1 ? 10 : 8), 256 * (int)t_rnd(2), d); }
        else if (k < 8 || !s_nmpl) t_clut(320 + 16 * (int)t_rnd(44), t_rnd(2) ? 256 + (int)t_rnd(64) : (int)t_rnd(512), 16);
        else t_mips((int)t_rnd((uint32_t)s_nmpl));
        if (t_rnd(12) == 0) { present(0); }
    }
    /* the levels: the walk's fog copies and blinking colours each frame; now and then a page or its colours change for good */
    for (int f = 0; f < rounds; f++) {
        for (int b = 0; b < 8; b++) { t_copy(320 + 16 * (b & 3), 384 + 64 * (b >> 2), 320, 256, 16, 64); src[0] = (uint16_t)t_rnd(65536); t_store(320 + (int)t_rnd(16), 256 + (int)t_rnd(64), 1, 1, src); }
        if (t_rnd(150) == 0) { const int k = (int)t_rnd(2); if (k) { for (int i = 0; i < 16; i++) src[i] = (uint16_t)t_rnd(65536); t_store(320, 384 + (int)t_rnd(64), 16, 1, src); }
            else { const int li = (int)t_rnd((uint32_t)s_nmpl), x = (s_mpl[li].page & 15) * 64, y = (s_mpl[li].page >> 4) * 256; for (int i = 0; i < 400; i++) src[i] = (uint16_t)t_rnd(65536); t_store(x + (int)t_rnd(44), y + (int)t_rnd(236), 20, 20, src); }
            t_settle = 12; }
        if (t_settle) --t_settle;
        for (int k = 0; k < 6; k++) { const int li = (int)t_rnd((uint32_t)s_nmpl); if (t_settle) { MipLayer *l = &s_mpl[li]; int b3[3]; uint64_t u = 0; page_mips((l->page & 15) * 64, (l->page >> 4) * 256, (l->clut[0] & 63) * 16, l->clut[0] >> 6, b3, &u); } else t_mips(li); }
        t_page((s_mpl[f % s_nmpl].page & 15) * 64, (s_mpl[f % s_nmpl].page >> 4) * 256, 0);
        present(0);
    }
    printf("textures: %u pages, %u palettes, %u level sets looked up, %u transfers, %u copies on the GS, %u wrong\n", t_pages, t_cluts, t_levels, m_trans, m_copies, t_bad);
}
