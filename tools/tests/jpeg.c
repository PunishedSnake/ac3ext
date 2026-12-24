/* runtime/src/jpeg.c against a decoder of its own: a picture goes in, what
 * comes out has to be that picture again, near enough. The decoder is the
 * plain one (a sum of cosines) and reads the tables from the file. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../runtime/src/jpeg.c"

static const uint8_t *s_at, *s_end;
static uint32_t s_have;
static int s_n;
static int bit(void)
{
    if (!s_n) { s_have = s_at < s_end ? *s_at++ : 0; if (s_have == 255) ++s_at; s_n = 8; }
    return (int)(s_have >> --s_n & 1);
}
typedef struct { uint8_t bits[16], values[256]; } Table;
static int symbol(const Table *t)
{
    int code = 0, first = 0, index = 0;
    for (int n = 0; n < 16; ++n) {
        code |= bit();
        if (code - first < t->bits[n]) return t->values[index + code - first];
        index += t->bits[n]; first = (first + t->bits[n]) << 1; code <<= 1;
    }
    return -1;
}
static int value(int n) { int v = 0; for (int k = 0; k < n; ++k) v = v << 1 | bit(); return n && v < 1 << (n - 1) ? v - (1 << n) + 1 : v; }

int main(void)
{
    enum { W = 53, H = 37 };            /* (no whole number of blocks) */
    static uint8_t in[H][W][3];
    for (int y = 0; y < H; ++y) for (int x = 0; x < W; ++x) {
        in[y][x][0] = (uint8_t)(x * 255 / W); in[y][x][1] = (uint8_t)(y * 255 / H); in[y][x][2] = (uint8_t)(128 + 100 * sin(x * 0.2) * cos(y * 0.15));
    }
    Jpeg *j = jpeg_begin(W, H, 90);
    for (int y = 0; y < H; y += 16) jpeg_rows(j, in[y][0], sizeof in[0], H - y < 16 ? H - y : 16);
    uint32_t size;
    uint8_t *file = jpeg_end(j, &size);
    if (!file || file[0] != 0xFF || file[1] != 0xD8 || file[size - 2] != 0xFF || file[size - 1] != 0xD9) return printf("no JPEG\n"), 1;
    Table dc[2], ac[2];
    int quant[2][64], at = 2;
    for (;;) {
        const int mark = file[at + 1], length = file[at + 2] << 8 | file[at + 3];
        const uint8_t *p = file + at + 4;
        if (mark == 0xDB) for (int k = 0; k < 64; ++k) quant[p[0]][k_zigzag[k]] = p[1 + k];
        if (mark == 0xC4) { Table *t = p[0] >> 4 ? &ac[p[0] & 15] : &dc[p[0] & 15]; memcpy(t->bits, p + 1, 16); memcpy(t->values, p + 17, (size_t)length - 19); }
        if (mark == 0xC0 && ((p[1] << 8 | p[2]) != H || (p[3] << 8 | p[4]) != W)) return printf("wrong size\n"), 1;
        at += 2 + length;
        if (mark == 0xDA) break;
    }
    s_at = file + at; s_end = file + size - 2;
    static double plane[3][64][64];
    int last[3] = { 0 };
    for (int my = 0; my < (H + 15) / 16; ++my) for (int mx = 0; mx < (W + 15) / 16; ++mx) for (int b = 0; b < 6; ++b) {
        const int part = b < 4 ? 0 : b - 3, t = part != 0;
        double c[64] = { 0 };
        last[part] += value(symbol(&dc[t])); c[0] = last[part] * quant[t][0];
        for (int k = 1; k < 64; ++k) {
            const int s = symbol(&ac[t]);
            if (s < 0) return printf("a code that is none\n"), 1;
            if (!s) break;
            k += s >> 4;
            if (s != 0xF0) c[k_zigzag[k]] = value(s & 15) * quant[t][k_zigzag[k]];
        }
        const int x0 = b < 4 ? 16 * mx + 8 * (b & 1) : 8 * mx, y0 = b < 4 ? 16 * my + 8 * (b >> 1) : 8 * my;
        for (int y = 0; y < 8; ++y) for (int x = 0; x < 8; ++x) {
            double sum = 0;
            for (int v = 0; v < 8; ++v) for (int u = 0; u < 8; ++u)
                sum += (u ? 1 : sqrt(0.5)) * (v ? 1 : sqrt(0.5)) * c[8 * v + u] * cos((2 * x + 1) * u * M_PI / 16) * cos((2 * y + 1) * v * M_PI / 16);
            plane[part][y0 + y][x0 + x] = sum / 4;
        }
    }
    double worst = 0, all = 0;
    for (int y = 0; y < H; ++y) for (int x = 0; x < W; ++x) {
        const double l = plane[0][y][x] + 128, cb = plane[1][y / 2][x / 2], cr = plane[2][y / 2][x / 2];
        const double out[3] = { l + 1.402 * cr, l - 0.344136 * cb - 0.714136 * cr, l + 1.772 * cb };
        for (int k = 0; k < 3; ++k) { const double d = fabs(out[k] - in[y][x][k]); worst = d > worst ? d : worst; all += d; }
    }
    free(file);
    printf("jpeg: %u bytes, %.2f off on average, %.1f at most\n", (unsigned)size, all / (3 * W * H), worst);
    return !(all / (3 * W * H) < 5 && worst < 40);
}
