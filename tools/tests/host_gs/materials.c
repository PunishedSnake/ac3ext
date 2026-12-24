/*
 * host_gs/materials.c - the materials of random batches: does each one's TEX0
 * name the page it asked for? (materials.py)
 *
 * vuf_batch keeps what it found for a material in a small table, two places a
 * key. With a third for the same two in one batch, one that was looked up took
 * the place of one that was known before that was read, and a wall was drawn
 * with its neighbour's page for a picture.
 */
#include "renderer.c"
#include <stdio.h>
#include <stdlib.h>


int main(int argc, char **argv)
{
    const int rounds = argc > 1 ? atoi(argv[1]) : 20000;
    static float verts[4][4] __attribute__((aligned(16))) = { { -50, -50, 0, 1 }, { 50, -50, 0, 1 }, { -50, 50, 0, 1 }, { 50, 50, 0, 1 } };
    static uint32_t quads[FAR_VU_MATS][FAR_VU_QUAD_WORDS];
    uint32_t r = 12345, looked = 0, wrong = 0;
    host_init();
    for (int k = 0; k < rounds; ++k) {
        #define RND(n) ((r = r * 1103515245u + 12345u, r >> 16) % (n))
        static FarVuFrame f;
        memset(&f, 0, sizeof f);
        for (int i = 0; i < 3; ++i) f.r[i][i] = 1;
        f.h = 296; f.squeeze = 1; f.nmat = 1 + RND(FAR_VU_MATS);
        /* few pages and palettes, so that their places meet; none twice in a batch */
        for (uint32_t m = 0; m < f.nmat; ++m)
            for (uint32_t same = 1; same; ) {
                f.mat_key[m] = (5 + RND(11)) | RND(2) << 4 | ((RND(2) ? 336u / 16 : 320u / 16) | (256 + 32 * RND(6)) << 6) << 16;
                same = 0;
                for (uint32_t p = 0; p < m; ++p) same |= f.mat_key[p] == f.mat_key[m];
            }
        for (uint32_t m = 0; m < f.nmat; ++m) { quads[m][0] = 0x03020100; quads[m][8] = m; quads[m][4] = 0x80808080; }
        const FarVuTile t = { .o = { 0, 0, 3000 }, .verts = verts, .nv = 4, .quads = quads[0], .nq = f.nmat };
        gsb_z_frame();
        gsb_set_world_z(1);
        gsb_set_entry(4093);
        gsb_vu_far(&s_rs, &f, &t, 1);
        for (uint32_t m = 0; m < f.nmat; ++m) {
            const uint64_t tex0 = s_vuf_head[1 + VUF_MAT0 + VUF_MATQ * m + 2].lo;
            const int page = texture_slot((int)(f.mat_key[m] & 15) * 64, (int)(f.mat_key[m] >> 4 & 1) * 256, 0);
            ++looked;
            wrong += (int)(tex0 & 0x3FFF) != page;
        }
        if (!RND(3)) { gsb_flush(); present(0); }
    }
    printf("materials: %u, of %d batches: %u wrong\n", looked, rounds, wrong);
    return wrong != 0;
}
