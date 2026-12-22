/* mip_lut.c - mip_down4 (by table) against mip_down (the rule), gs_mip.h.
 * gcc -O2 -Iruntime/src/gs tools/tests/mip_lut.c -o /tmp/mip_lut && /tmp/mip_lut
 * Random 4-bit pages (uniform, patchy and noisy) and palettes with
 * transparent entries and repeated colours, every level 256 -> 32, the
 * palette changing between pages and staying the same. */
#include <stdio.h>
#include <stdlib.h>
#include "gs_mip.h"

static uint32_t rng = 12345;
static uint32_t rnd(void) { rng = rng * 1664525u + 1013904223u; return rng >> 8; }

int main(void)
{
    static uint8_t page[256 * 256 / 2], a[2][128 * 128 / 2], b[2][128 * 128 / 2];
    uint16_t pal[16];
    long levels = 0, bad = 0;
    for (int t = 0; t < 600; t++) {
        if (t % 3 == 0)   /* (a new palette two pages in three) */
            for (int i = 0; i < 16; i++) {
                const uint32_t r = rnd();
                pal[i] = r % 7 == 0 ? 0 : r % 5 == 0 ? pal[(i + 15) & 15] : (uint16_t)(r & 0xFFFF);
            }
        const int kind = t % 3;
        for (int i = 0; i < (int)sizeof page; i++) {
            const uint32_t r = rnd();
            page[i] = kind == 0 ? (uint8_t)(r & 255)
                    : kind == 1 ? (uint8_t)((i / 512 % 4) * 0x11 + (r % 9 == 0 ? (r >> 4) & 0x33 : 0))
                    : (uint8_t)((r % 3) * 0x11);
        }
        const uint8_t *sa = page, *sb = page;
        int w = 256;
        for (int l = 0; l < 3; l++) {
            mip_down(2, sa, w, w, a[l & 1], pal);
            mip_down4(sb, w, w, b[l & 1], pal);
            const size_t n = (size_t)(w / 2) * (w / 2) / 2;
            levels++;
            if (memcmp(a[l & 1], b[l & 1], n)) { if (bad++ < 5) printf("page %d level %d differs\n", t, l + 1); }
            sa = a[l & 1]; sb = b[l & 1]; w /= 2;
        }
    }
    /* mip_cells: each cell as mip_down gives it with the cell's palette, the
     * whole page at once with every palette (the levels nest within cells) */
    long cells = 0;
    for (int t = 0; t < 40; t++) {
        enum { N = 37 };
        static uint16_t pals[N][16];
        static uint8_t cell[1024], l1[8192], l2[2048], l3[512], r1[8192], r2[2048], r3[512];
        for (int i = 0; i < N * 16; i++) { const uint32_t r = rnd(); pals[i >> 4][i & 15] = r % 6 == 0 ? 0 : (uint16_t)r; }
        for (int i = 0; i < 1024; i++) cell[i] = (uint8_t)((t & 1 ? rnd() : (uint32_t)(i / 8 + i / 256)) % N);
        for (int i = 0; i < (int)sizeof page; i++) page[i] = (uint8_t)(t % 3 ? rnd() : (rnd() % 3) * 0x11);
        memset(l3, 0x55 * (t & 3), sizeof l3);
        uint16_t order[1024];
        mip_cells_order(cell, order);
        for (int i = 1; i < 1024; i++) if (cell[order[i]] < cell[order[i - 1]] || (cell[order[i]] == cell[order[i - 1]] && order[i] <= order[i - 1])) bad++;
        /* in slices, another palette's table between them (every third page) */
        for (int at = 0, runs = 0; at < 1024; runs++) {
            const int now = mip_cells_run(page, cell, (const uint16_t (*)[16])pals, order, at, t & 1 ? 1 << 30 : 1 + (int)(rnd() % 9000), l1, l2, l3);
            if (now <= at || runs > 1024) { bad++; break; }
            at = now;
            if (t % 3 == 0) mip_down4(page, 256, 8, r1, pals[rnd() % N]);
        }
        for (int p = 0; p < N; p++) {
            mip_down(2, page, 256, 256, r1, pals[p]); mip_down(2, r1, 128, 128, r2, pals[p]); mip_down(2, r2, 64, 64, r3, pals[p]);
            for (int k = 0; k < 1024; k++) {
                if (cell[k] != p) continue;
                const int x = k & 31, y = k >> 5;
                int same = ((l3[y * 16 + x / 2] ^ r3[y * 16 + x / 2]) >> (4 * (x & 1)) & 15) == 0;
                for (int j = 0; j < 2; j++) same &= l2[(2 * y + j) * 32 + x] == r2[(2 * y + j) * 32 + x];
                for (int j = 0; j < 4; j++) same &= !memcmp(&l1[(4 * y + j) * 64 + 2 * x], &r1[(4 * y + j) * 64 + 2 * x], 2);
                cells++;
                if (!same && bad++ < 5) printf("page %d cell %d differs\n", t, k);
            }
        }
    }
    printf("%ld cells by their own palettes; ", cells);
    printf("%ld levels, %ld differ, %u keys worked out\n", levels, bad, s_mip4_misses);
    return bad != 0;
}
