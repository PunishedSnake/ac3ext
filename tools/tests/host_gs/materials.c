/*
 * host_gs/materials.c - the materials of random batches: does each one's TEX0
 * name the page it asked for? (materials.py)
 *
 * vuf_batch keeps what it found for a material in a small table, two places a
 * key. With a third for the same two in one batch, one that was looked up took
 * the place of one that was known before that was read, and a wall was drawn
 * with its neighbour's page for a picture.
 *
 * A whole set of materials is kept as well, over many pictures (VufHead). What
 * a kept one holds has to be what the same batch gets that puts it together
 * anew, palettes and levels included, with pages and palettes written between.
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
    uint32_t sets = 0, other = 0;
    host_init();
    /* the "map": the levels of every page and palette asked for below */
    gsb_mip_map_begin();
    for (uint32_t c = 0; c < 12; ++c)
        for (uint32_t p = 5; p < 16; ++p)
            for (uint32_t y = 0; y < 2; ++y) {
                const uint32_t at = (c & 3) * 64 | (c >> 2) * 64 << 8;              /* (each palette its part of the page) */
                gsb_mip_map_quad((c & 1 ? 336u / 16 : 320u / 16) << 16 | (256 + 32 * (c >> 1)) << 22 | at, (p | y << 4) << 16 | (at + 63), (at + 0x3F00) | (at + 0x3F3F) << 16);
            }
    gsb_mip_map_end();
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
        for (uint32_t m = 0; m < FAR_VU_MATS; ++m) { quads[m][0] = 0x03020100; quads[m][8] = m; quads[m][4] = 0x80808080; }
        const FarVuTile t = { .o = { 0, 0, 3000 }, .verts = verts, .nv = 4, .quads = quads[0], .nq = f.nmat };
        gsb_z_frame();
        gsb_set_world_z(1);
        gsb_set_entry(4093);
        /* (few materials twice: the sets come back) */
        static FarVuFrame past[24];
        const uint32_t which = RND(24);
        if (RND(4) && past[which].nmat) f = past[which]; else past[which] = f;
        const uint32_t kept = g_vuf_heads_kept;
        gsb_vu_far(&s_rs, &f, &t, 1);
        if (g_vuf_heads_kept != kept) {
            const VufHead *k = NULL;
            for (int i = 0; i < VUF_HEADS && !k; ++i)
                if (s_vuf_heads[i].epoch == s_page_epoch + 1 && s_vuf_heads[i].nm == f.nmat && s_vuf_heads[i].frame == s_img_frame && !memcmp(s_vuf_heads[i].key, f.mat_key, f.nmat * sizeof f.mat_key[0])) k = &s_vuf_heads[i];
            g_vuf_heads_off = 1;
            gsb_vu_far(&s_rs, &f, &t, 1);
            g_vuf_heads_off = 0;
            ++sets;
            other += !k || memcmp(k->e, &s_vuf_head[1 + VUF_MAT0], f.nmat * VUF_MATQ * sizeof(qword));
        }
        else for (uint32_t m = 0; m < f.nmat; ++m) {
            const uint64_t tex0 = s_vuf_head[1 + VUF_MAT0 + VUF_MATQ * m + 2].lo;
            const int page = texture_slot((int)(f.mat_key[m] & 15) * 64, (int)(f.mat_key[m] >> 4 & 1) * 256, 0);
            ++looked;
            wrong += (int)(tex0 & 0x3FFF) != page;
        }
        if (!RND(3)) { gsb_flush(); present(0); }
        if (!RND(40)) {                                                 /* a palette, or some of a page */
            static uint16_t to[64 * 64];
            for (int i = 0; i < 64 * 64; ++i) to[i] = (uint16_t)RND(65536);
            if (RND(2)) vs_put(320 + 16 * (int)RND(2), 256 + 32 * (int)RND(6), 16, 1, to, 16);
            else vs_put(320 + 64 * (int)RND(11), 64 * (int)RND(8), 64, 64, to, 64);
        }
    }
    printf("materials: %u, of %d batches: %u wrong\n", looked, rounds, wrong);
    printf("kept sets: %u drawn from (%u made), %u not as made anew\n", sets, g_vuf_heads_made, other);
    return wrong || other || sets < (uint32_t)rounds / 10;
}
