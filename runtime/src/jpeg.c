/* A baseline JPEG encoder: a picture's rows go in from the top, 16 at a time,
 * and a file in memory comes out (PHOTO MODE, gs/gs_photo.c).
 *
 * YCbCr, colour at half the size each way, the standard's own Huffman tables
 * (ITU-T T.81, annex K). The transform is Arai, Agui and Nakajima's: five
 * multiplications for eight values, with their scale taken into the
 * quantiser's. */
#include <stdlib.h>
#include <string.h>
#include "jpeg.h"

static const uint8_t k_zigzag[64] = {
    0, 1, 8, 16, 9, 2, 3, 10, 17, 24, 32, 25, 18, 11, 4, 5, 12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13, 6, 7, 14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51, 58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63,
};
/* how coarse each frequency may be, at quality 50: brightness, colour */
static const uint8_t k_quant[2][64] = {
    { 16, 11, 10, 16, 24, 40, 51, 61, 12, 12, 14, 19, 26, 58, 60, 55, 14, 13, 16, 24, 40, 57, 69, 56, 14, 17, 22, 29, 51, 87, 80, 62,
      18, 22, 37, 56, 68, 109, 103, 77, 24, 35, 55, 64, 81, 104, 113, 92, 49, 64, 78, 87, 103, 121, 120, 101, 72, 92, 95, 98, 112, 100, 103, 99 },
    { 17, 18, 24, 47, 99, 99, 99, 99, 18, 21, 26, 66, 99, 99, 99, 99, 24, 26, 56, 99, 99, 99, 99, 99, 47, 66, 99, 99, 99, 99, 99, 99,
      99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99 },
};
/* codes of each length 1..16, and what they stand for */
static const uint8_t k_dc_bits[2][16] = { { 0, 1, 5, 1, 1, 1, 1, 1, 1 }, { 0, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1 } };
static const uint8_t k_dc_values[12] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 };
static const uint8_t k_ac_bits[2][16] = { { 0, 2, 1, 3, 3, 2, 4, 3, 5, 5, 4, 4, 0, 0, 1, 125 }, { 0, 2, 1, 2, 4, 4, 3, 4, 7, 5, 4, 4, 0, 1, 2, 119 } };
static const uint8_t k_ac_values[2][162] = {
    { 0x01, 0x02, 0x03, 0x00, 0x04, 0x11, 0x05, 0x12, 0x21, 0x31, 0x41, 0x06, 0x13, 0x51, 0x61, 0x07, 0x22, 0x71, 0x14, 0x32, 0x81, 0x91, 0xA1, 0x08,
      0x23, 0x42, 0xB1, 0xC1, 0x15, 0x52, 0xD1, 0xF0, 0x24, 0x33, 0x62, 0x72, 0x82, 0x09, 0x0A, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x25, 0x26, 0x27, 0x28,
      0x29, 0x2A, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59,
      0x5A, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7A, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89,
      0x8A, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9A, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6,
      0xB7, 0xB8, 0xB9, 0xBA, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0xDA, 0xE1, 0xE2,
      0xE3, 0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xE9, 0xEA, 0xF1, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8, 0xF9, 0xFA },
    { 0x00, 0x01, 0x02, 0x03, 0x11, 0x04, 0x05, 0x21, 0x31, 0x06, 0x12, 0x41, 0x51, 0x07, 0x61, 0x71, 0x13, 0x22, 0x32, 0x81, 0x08, 0x14, 0x42, 0x91,
      0xA1, 0xB1, 0xC1, 0x09, 0x23, 0x33, 0x52, 0xF0, 0x15, 0x62, 0x72, 0xD1, 0x0A, 0x16, 0x24, 0x34, 0xE1, 0x25, 0xF1, 0x17, 0x18, 0x19, 0x1A, 0x26,
      0x27, 0x28, 0x29, 0x2A, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58,
      0x59, 0x5A, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7A, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87,
      0x88, 0x89, 0x8A, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9A, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xB2, 0xB3, 0xB4,
      0xB5, 0xB6, 0xB7, 0xB8, 0xB9, 0xBA, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0xDA,
      0xE2, 0xE3, 0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xE9, 0xEA, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8, 0xF9, 0xFA },
};

typedef struct { uint16_t code[256]; uint8_t length[256]; } Codes;
struct Jpeg {
    uint8_t *data;
    uint32_t size, room;
    int width, height, bad;
    uint32_t bits;                      /* waiting, the oldest highest */
    int waiting, last[3];               /* how many; each component's last DC */
    float step[2][64];                  /* what a coefficient is multiplied by, scale of the transform included */
    Codes dc[2], ac[2];
};

static void put(Jpeg *j, uint32_t byte)
{
    if (j->size == j->room) {
        uint8_t *const more = j->bad ? NULL : realloc(j->data, j->room + 0x10000);
        if (!more) { j->bad = 1; return; }
        j->data = more; j->room += 0x10000;
    }
    j->data[j->size++] = (uint8_t)byte;
}
static void put2(Jpeg *j, uint32_t v) { put(j, v >> 8); put(j, v); }
static void put_bits(Jpeg *j, uint32_t code, int n)
{
    j->bits = j->bits << n | code;      /* (at most 7 + 16 of them) */
    for (j->waiting += n; j->waiting >= 8; j->waiting -= 8) {
        const uint32_t byte = j->bits >> (j->waiting - 8) & 255;
        put(j, byte);
        if (byte == 255) put(j, 0);
    }
}
static void codes_make(Codes *c, const uint8_t bits[16], const uint8_t *values)
{
    uint32_t code = 0;
    memset(c, 0, sizeof *c);
    for (int n = 1; n <= 16; ++n, code <<= 1)
        for (int k = 0; k < bits[n - 1]; ++k) { c->code[*values] = (uint16_t)code++; c->length[*values++] = (uint8_t)n; }
}
static void put_codes(Jpeg *j, int id, const uint8_t bits[16], const uint8_t *values)
{
    int n = 0;
    for (int k = 0; k < 16; ++k) n += bits[k];
    put2(j, 0xFFC4); put2(j, 19u + (uint32_t)n); put(j, (uint32_t)id);
    for (int k = 0; k < 16; ++k) put(j, bits[k]);
    for (int k = 0; k < n; ++k) put(j, values[k]);
}

Jpeg *jpeg_begin(int width, int height, int quality)
{
    static const float k_scale[8] = { 1, 1.387039845f, 1.306562965f, 1.175875602f, 1, 0.785694958f, 0.541196100f, 0.275899379f };
    Jpeg *const j = calloc(1, sizeof *j);
    if (!j) return NULL;
    j->width = width; j->height = height;
    const int scale = quality < 50 ? 5000 / quality : 200 - 2 * quality;
    put2(j, 0xFFD8);
    static const uint8_t k_jfif[] = { 0xFF, 0xE0, 0, 16, 'J', 'F', 'I', 'F', 0, 1, 1, 0, 0, 1, 0, 1, 0, 0 };
    for (unsigned k = 0; k < sizeof k_jfif; ++k) put(j, k_jfif[k]);
    for (int t = 0; t < 2; ++t) {
        put2(j, 0xFFDB); put2(j, 67); put(j, (uint32_t)t);
        for (int k = 0; k < 64; ++k) {
            const int at = k_zigzag[k], v = (k_quant[t][at] * scale + 50) / 100, q = v < 1 ? 1 : v > 255 ? 255 : v;
            put(j, (uint32_t)q);
            j->step[t][at] = 1 / ((float)q * 8 * k_scale[at >> 3] * k_scale[at & 7]);
        }
    }
    put2(j, 0xFFC0); put2(j, 17); put(j, 8); put2(j, (uint32_t)height); put2(j, (uint32_t)width); put(j, 3);
    static const uint8_t k_parts[9] = { 1, 0x22, 0, 2, 0x11, 1, 3, 0x11, 1 };
    for (int k = 0; k < 9; ++k) put(j, k_parts[k]);
    for (int t = 0; t < 2; ++t) {
        put_codes(j, t, k_dc_bits[t], k_dc_values);
        put_codes(j, 0x10 + t, k_ac_bits[t], k_ac_values[t]);
        codes_make(&j->dc[t], k_dc_bits[t], k_dc_values);
        codes_make(&j->ac[t], k_ac_bits[t], k_ac_values[t]);
    }
    static const uint8_t k_scan[] = { 0xFF, 0xDA, 0, 12, 3, 1, 0, 2, 0x11, 3, 0x11, 0, 63, 0 };
    for (unsigned k = 0; k < sizeof k_scan; ++k) put(j, k_scan[k]);
    return j;
}

static void eight(float *d, int by)
{
    const float s07 = d[0] + d[7 * by], d07 = d[0] - d[7 * by], s16 = d[by] + d[6 * by], d16 = d[by] - d[6 * by];
    const float s25 = d[2 * by] + d[5 * by], d25 = d[2 * by] - d[5 * by], s34 = d[3 * by] + d[4 * by], d34 = d[3 * by] - d[4 * by];
    const float e0 = s07 + s34, e3 = s07 - s34, e1 = s16 + s25, e2 = s16 - s25, m = (e2 + e3) * 0.707106781f;
    d[0] = e0 + e1; d[4 * by] = e0 - e1; d[2 * by] = e3 + m; d[6 * by] = e3 - m;
    const float a = d34 + d25, b = d25 + d16, c = d16 + d07, z5 = (a - c) * 0.382683433f;
    const float z2 = 0.541196100f * a + z5, z4 = 1.306562965f * c + z5, z3 = b * 0.707106781f, p = d07 + z3, q = d07 - z3;
    d[5 * by] = q + z2; d[3 * by] = q - z2; d[by] = p + z4; d[7 * by] = p - z4;
}
static int size_of(int v) { int n = 0; for (v = v < 0 ? -v : v; v; v >>= 1) ++n; return n; }
static void put_value(Jpeg *j, int v, int n) { if (n) put_bits(j, (uint32_t)(v < 0 ? v + (1 << n) - 1 : v), n); }
static void block(Jpeg *j, float d[64], int part)
{
    const int t = part != 0;
    int v[64], zeros = 0, last = 63;
    for (int k = 0; k < 8; ++k) eight(d + 8 * k, 1);
    for (int k = 0; k < 8; ++k) eight(d + k, 8);
    for (int k = 0; k < 64; ++k) {
        const float c = d[k_zigzag[k]] * j->step[t][k_zigzag[k]];
        v[k] = (int)(c < 0 ? c - 0.5f : c + 0.5f);
    }
    const int change = v[0] - j->last[part], n = size_of(change);
    j->last[part] = v[0];
    put_bits(j, j->dc[t].code[n], j->dc[t].length[n]);
    put_value(j, change, n);
    while (last && !v[last]) --last;
    for (int k = 1; k <= last; ++k) {
        if (!v[k]) { ++zeros; continue; }
        for (; zeros > 15; zeros -= 16) put_bits(j, j->ac[t].code[0xF0], j->ac[t].length[0xF0]);
        const int s = size_of(v[k]);
        put_bits(j, j->ac[t].code[zeros << 4 | s], j->ac[t].length[zeros << 4 | s]);
        put_value(j, v[k], s);
        zeros = 0;
    }
    if (last < 63) put_bits(j, j->ac[t].code[0], j->ac[t].length[0]);
}

void jpeg_rows(Jpeg *j, const uint8_t *rgb, int stride, int rows)
{
    for (int x = 0; x < j->width; x += 16) {
        float y[4][64], c[2][64];
        memset(c, 0, sizeof c);
        for (int r = 0; r < 16; ++r) for (int k = 0; k < 16; ++k) {
            const int px = x + k < j->width ? x + k : j->width - 1, py = r < rows ? r : rows - 1;       /* (past the edge: as at it) */
            const uint8_t *const p = rgb + py * stride + 3 * px;
            const float red = p[0], green = p[1], blue = p[2];
            y[(r >> 3) * 2 + (k >> 3)][(r & 7) * 8 + (k & 7)] = 0.299f * red + 0.587f * green + 0.114f * blue - 128;
            const int at = (r >> 1) * 8 + (k >> 1);
            c[0][at] += (-0.168736f * red - 0.331264f * green + 0.5f * blue) * 0.25f;
            c[1][at] += (0.5f * red - 0.418688f * green - 0.081312f * blue) * 0.25f;
        }
        for (int k = 0; k < 4; ++k) block(j, y[k], 0);
        block(j, c[0], 1); block(j, c[1], 2);
    }
}

uint8_t *jpeg_end(Jpeg *j, uint32_t *size)
{
    if (j->waiting) put_bits(j, (1u << (8 - j->waiting)) - 1, 8 - j->waiting);
    put2(j, 0xFFD9);
    uint8_t *data = j->data;
    *size = j->size;
    if (j->bad) { free(data); data = NULL; *size = 0; }
    free(j);
    return data;
}
