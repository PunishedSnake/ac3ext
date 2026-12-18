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
static int s_mip4_valid;
static uint32_t s_mip4_misses;   /* (keys worked out: a test-build statistic) */
static __attribute__((unused)) void mip_down4(const uint8_t *src, int w, int h, uint8_t *dst, const uint16_t *pal)
{
    if (!s_mip4_valid || memcmp(s_mip4_pal, pal, sizeof s_mip4_pal)) {
        memcpy(s_mip4_pal, pal, sizeof s_mip4_pal);
        memset(s_mip4_known, 0, sizeof s_mip4_known);
        s_mip4_valid = 1;
    }
    const int dw = w / 2, dh = h / 2, row = w / 2;    /* (bytes per source row) */
    for (int y = 0; y < dh; y++) {
        const uint8_t *r0 = src + (2 * y) * row, *r1 = r0 + row;
        uint8_t *d = dst + y * (dw / 2);
        for (int x = 0; x < dw; x += 2) {
            uint8_t out[2];
            for (int j = 0; j < 2; j++) {
                const uint32_t key = (uint32_t)r0[x + j] | (uint32_t)r1[x + j] << 8;
                if (!(s_mip4_known[key >> 5] & (1u << (key & 31)))) {
                    s_mip4_lut[key] = mip_pick4(key, pal);
                    s_mip4_known[key >> 5] |= 1u << (key & 31);
                    ++s_mip4_misses;
                }
                out[j] = s_mip4_lut[key];
            }
            d[x >> 1] = (uint8_t)(out[0] | out[1] << 4);
        }
    }
}
#endif
