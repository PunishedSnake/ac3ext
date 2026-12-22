/* gs_mip.h - one mipmap level down (the GS backend, gs_texrep.c and
 * gs_imgcache.c; and tools/tests/mip_lut.c, which checks mip_down4 against
 * mip_down). Header only, no state shared outside the functions.
 *
 * mip_down is the rule; mip_down4 gives the same bytes faster for 4-bit
 * pages. A 4-bit 2 x 2 block's result depends only on its four indices and
 * the palette, and a terrain page repeats few patterns: the four indices
 * make a 16-bit key (the bytes of the two rows: k0..k3 are its nibbles), and
 * the index each key gives is worked out once per palette, on first use. */
#ifndef AC3_GS_MIP_H
#define AC3_GS_MIP_H
#include <stdint.h>
#include <string.h>

static inline uint32_t mip_rgb(uint16_t c) { return (c & 31) | ((c >> 5) & 31) << 8 | ((c >> 10) & 31) << 16; }

/* one level down: src (w x h texels of fmt) -> dst (w/2 x h/2); pal: 16 or
 * 256 colours for the indexed formats */
static __attribute__((unused)) void mip_down(int fmt, const uint8_t *src, int w, int h, uint8_t *dst, const uint16_t *pal)
{
    const int dw = w / 2, dh = h / 2;
    for (int y = 0; y < dh; y++)
        for (int x = 0; x < dw; x++) {
            uint32_t idx[4];
            uint16_t col[4];
            for (int k = 0; k < 4; k++) {
                const int sx = 2 * x + (k & 1), sy = 2 * y + (k >> 1);
                if (fmt == 0) { col[k] = ((const uint16_t *)src)[sy * w + sx]; idx[k] = 0; }
                else if (fmt == 1 || fmt == 4) { idx[k] = src[sy * w + sx]; col[k] = pal[idx[k]]; }
                else { idx[k] = (src[(sy * w + sx) >> 1] >> (4 * (sx & 1))) & 15; col[k] = pal[idx[k]]; }
            }
            int n = 0;
            uint32_t r = 0, g = 0, b = 0, stp = 0;
            for (int k = 0; k < 4; k++)
                if (col[k]) { const uint32_t c = mip_rgb(col[k]); r += c & 255; g += (c >> 8) & 255; b += c >> 16; stp |= col[k] & 0x8000; n++; }
            int pick = 0;
            if (n < 3) { pick = -1; for (int k = 0; k < 4 && pick < 0; k++) if (!col[k]) pick = k; }   /* (mostly transparent) */
            else {
                r /= (uint32_t)n; g /= (uint32_t)n; b /= (uint32_t)n;
                uint32_t best = ~0u;
                for (int k = 0; k < 4; k++) {
                    if (!col[k]) continue;
                    const uint32_t c = mip_rgb(col[k]);
                    const int dr = (int)(c & 255) - (int)r, dg = (int)((c >> 8) & 255) - (int)g, db = (int)(c >> 16) - (int)b;
                    const uint32_t d = (uint32_t)(dr * dr + dg * dg + db * db);
                    if (d < best) { best = d; pick = k; }
                }
            }
            if (fmt == 0) ((uint16_t *)dst)[y * dw + x] = n < 3 ? col[pick] : (uint16_t)(r | g << 5 | b << 10 | stp);
            else if (fmt == 1 || fmt == 4) dst[y * dw + x] = (uint8_t)idx[pick];
            else {
                uint8_t *d = &dst[(y * dw + x) >> 1];
                if (x & 1) *d = (uint8_t)((*d & 15) | idx[pick] << 4); else *d = (uint8_t)idx[pick];
            }
        }
}

/* the index mip_down picks for four 4-bit indices (k0..k3 the nibbles of key) */
static inline uint8_t mip_pick4(uint32_t key, const uint16_t *pal)
{
    uint32_t idx[4];
    uint16_t col[4];
    for (int k = 0; k < 4; k++) { idx[k] = (key >> (4 * k)) & 15; col[k] = pal[idx[k]]; }
    int n = 0;
    uint32_t r = 0, g = 0, b = 0;
    for (int k = 0; k < 4; k++)
        if (col[k]) { const uint32_t c = mip_rgb(col[k]); r += c & 255; g += (c >> 8) & 255; b += c >> 16; n++; }
    int pick = 0;
    if (n < 3) { pick = -1; for (int k = 0; k < 4 && pick < 0; k++) if (!col[k]) pick = k; }
    else {
        r /= (uint32_t)n; g /= (uint32_t)n; b /= (uint32_t)n;
        uint32_t best = ~0u;
        for (int k = 0; k < 4; k++) {
            if (!col[k]) continue;
            const uint32_t c = mip_rgb(col[k]);
            const int dr = (int)(c & 255) - (int)r, dg = (int)((c >> 8) & 255) - (int)g, db = (int)(c >> 16) - (int)b;
            const uint32_t d = (uint32_t)(dr * dr + dg * dg + db * db);
            if (d < best) { best = d; pick = k; }
        }
    }
    return (uint8_t)idx[pick];
}

/* mip_down(2, ...) by table: w a multiple of 4, h even. The table belongs
 * to one palette: a call with another palette starts it again. */
static uint8_t s_mip4_lut[65536];
static uint32_t s_mip4_known[65536 / 32];
static uint16_t s_mip4_pal[16];
static uint8_t s_mip4_rgb[16][4];   /* (its colours; [3]: 1 not transparent) */
static int s_mip4_valid;
static uint32_t s_mip4_misses;   /* (keys worked out: a test-build statistic) */
static inline void mip4_palette(const uint16_t *pal)
{
    if (s_mip4_valid && !memcmp(s_mip4_pal, pal, sizeof s_mip4_pal)) return;
    memcpy(s_mip4_pal, pal, sizeof s_mip4_pal);
    memset(s_mip4_known, 0, sizeof s_mip4_known);
    for (int i = 0; i < 16; i++) {
        s_mip4_rgb[i][0] = pal[i] & 31; s_mip4_rgb[i][1] = (pal[i] >> 5) & 31; s_mip4_rgb[i][2] = (pal[i] >> 10) & 31;
        s_mip4_rgb[i][3] = pal[i] != 0;
    }
    s_mip4_valid = 1;
}
/* mip_pick4 of a new key without its divisions (a page works out 4,000 to
 * 10,000 of them): a sum of three 5-bit channels x 171 >> 9 is its third */
static uint8_t mip4_work_out(uint32_t key)
{
    const uint8_t *c[4] = { s_mip4_rgb[key & 15], s_mip4_rgb[(key >> 4) & 15], s_mip4_rgb[(key >> 8) & 15], s_mip4_rgb[(key >> 12) & 15] };
    const int n = c[0][3] + c[1][3] + c[2][3] + c[3][3];
    int pick = 0;
    if (n < 3) while (c[pick][3]) pick++;
    else {
        int r = 0, g = 0, b = 0;   /* (a transparent entry is colour 0: nothing to the sums) */
        for (int k = 0; k < 4; k++) { r += c[k][0]; g += c[k][1]; b += c[k][2]; }
        if (n == 4) { r >>= 2; g >>= 2; b >>= 2; }
        else { r = r * 171 >> 9; g = g * 171 >> 9; b = b * 171 >> 9; }
        int best = 1 << 30;
        for (int k = 0; k < 4; k++) {
            if (!c[k][3]) continue;
            const int dr = c[k][0] - r, dg = c[k][1] - g, db = c[k][2] - b, d = dr * dr + dg * dg + db * db;
            if (d < best) { best = d; pick = k; }
        }
    }
    s_mip4_known[key >> 5] |= 1u << (key & 31);
    ++s_mip4_misses;
    return s_mip4_lut[key] = (uint8_t)((key >> (4 * pick)) & 15);
}
static inline uint32_t mip4_index(uint32_t key)
{
    return s_mip4_known[key >> 5] & (1u << (key & 31)) ? s_mip4_lut[key] : mip4_work_out(key);
}
static __attribute__((unused)) void mip_down4(const uint8_t *src, int w, int h, uint8_t *dst, const uint16_t *pal)
{
    mip4_palette(pal);
    const int dw = w / 2, dh = h / 2, row = w / 2;    /* (bytes per source row) */
    for (int y = 0; y < dh; y++) {
        const uint8_t *r0 = src + (2 * y) * row, *r1 = r0 + row;
        uint8_t *d = dst + y * (dw / 2);
        for (int x = 0; x < dw; x += 2)
            d[x >> 1] = (uint8_t)(mip4_index((uint32_t)r0[x] | (uint32_t)r1[x] << 8) |
                                  mip4_index((uint32_t)r0[x + 1] | (uint32_t)r1[x + 1] << 8) << 4);
    }
}

/* Three levels down of a 256 x 256 4-bit page whose parts are shown with
 * different palettes: cell[32 y + x] is the palette of its 8 x 8 texels at
 * (8 x, 8 y), one texel of the last level. Each cell comes out as mip_down
 * gives it with its own palette. l1 128 x 128, l2 64 x 64, l3 32 x 32 texels.
 * mip_cells_order: the cells palette by palette (each starts the table again);
 * mip_cells_run: the cells from order[at] on, until they have cost budget
 * (a new key 8, a cell 21: about 20 EE cycles each) or none is left (1024).
 * Returns where it stopped: a page's levels take several frames. */
static __attribute__((unused)) void mip_cells_order(const uint8_t *cell, uint16_t *order)
{
    uint16_t start[257] = {0};
    for (int k = 0; k < 1024; k++) start[cell[k] + 1]++;
    for (int p = 0; p < 256; p++) start[p + 1] = (uint16_t)(start[p + 1] + start[p]);
    for (int k = 0; k < 1024; k++) order[start[cell[k]]++] = (uint16_t)k;
}
static __attribute__((unused)) int mip_cells_run(const uint8_t *src, const uint8_t *cell, const uint16_t (*pals)[16], const uint16_t *order,
                                                 int at, int budget, uint8_t *l1, uint8_t *l2, uint8_t *l3)
{
    int last = -1;
    while (at < 1024 && budget > 0) {
        const int k = order[at++], cx = k & 31, cy = k >> 5;
        const uint32_t before = s_mip4_misses;
        if (cell[k] != last) mip4_palette(pals[last = cell[k]]);
        uint8_t *a = l1 + cy * 256 + cx * 2, *b = l2 + cy * 64 + cx, *c = l3 + cy * 16 + (cx >> 1);
        const uint8_t *s = src + cy * 1024 + cx * 4;
        for (int y = 0; y < 4; y++, s += 256)
            for (int x = 0; x < 2; x++)
                a[64 * y + x] = (uint8_t)(mip4_index((uint32_t)s[2 * x] | (uint32_t)s[2 * x + 128] << 8) |
                                          mip4_index((uint32_t)s[2 * x + 1] | (uint32_t)s[2 * x + 129] << 8) << 4);
        for (int y = 0; y < 2; y++)
            b[32 * y] = (uint8_t)(mip4_index((uint32_t)a[128 * y] | (uint32_t)a[128 * y + 64] << 8) |
                                  mip4_index((uint32_t)a[128 * y + 1] | (uint32_t)a[128 * y + 65] << 8) << 4);
        const uint32_t v = mip4_index((uint32_t)b[0] | (uint32_t)b[32] << 8);
        *c = (uint8_t)(cx & 1 ? (*c & 0x0F) | v << 4 : (*c & 0xF0) | v);
        budget -= 21 + 8 * (int)(s_mip4_misses - before);
    }
    return at;
}
#endif
