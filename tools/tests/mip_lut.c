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
    printf("%ld levels, %ld differ, %u keys worked out\n", levels, bad, s_mip4_misses);
    return bad != 0;
}
