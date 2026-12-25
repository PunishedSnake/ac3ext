/*
 * gs/gs_canvas.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * The port's own page over the finished world (canvas.h). Its letters are
 * pages of 16 greys: the texture's colour is the vertex's, the grey how much
 * of it shows, so one page serves every colour. The palette for that has eight
 * bits of alpha and lies in the last block of the first page, a corner of the
 * picture nobody uses. The slots are the ground's (gs_texcache.c): what is not
 * drawn any more makes room by itself.
 *
 * Compiled as part of gs_backend.c; not built on its own.
 */
#include "canvas.h"
CanvasPages g_canvas_pages;
const Canvas *volatile g_canvas;

enum { CV_LETTERS = 1024, CV_PICTURES = 1040, CV_RAMP = 127 };     /* TexSlot.tpy, beside the ground's (gs_tile_pages.c) */

static int canvas_slot(int from)
{
    const int letter = from < CANVAS_PICTURE, n = letter ? from - CANVAS_LETTER : from - CANVAS_PICTURE;
    const int id = (letter ? CV_LETTERS : CV_PICTURES) + n;
    const uint32_t ver = letter ? 1 : g_canvas_pages.version[n];
    const void *const src = letter ? (const void *)g_canvas_pages.letters[n] : g_canvas_pages.picture[n];
    if (!src) return -1;
    int i = -1;
    for (int k = 0; k < TEXC_SLOTS && i < 0; k++)
        if (s_slots[k].valid && s_slots[k].tpx == TP_SLOT && s_slots[k].tpy == id) i = k;
    if (i >= 0 && s_slots[i].ver == ver) { s_slots[i].used = ++s_use_clock; return TEXC_BLOCK0 + i * TEXC_SLOT_BLKS; }
    if (i < 0) i = texture_slot_free(1);
    TexSlot *s = &s_slots[i];
    s->tpx = TP_SLOT; s->tpy = id; s->depth = 0; s->ver = ver; s->valid = 1; s->used = ++s_use_clock; s->head = i;
    memset(s->tver, 0, sizeof s->tver);
    const int blk = TEXC_BLOCK0 + i * TEXC_SLOT_BLKS;
    const int square = !letter && g_canvas_pages.square[n];
    for (int half = 0; half < 2; half++)
        if (square) tp_put(blk, 2, 0, 64 * half, 128, 64, GS_PSM_16, (const uint8_t *)src + 16384 * half, 16384);
        else tp_put(blk, 4, 0, (letter ? 128 : 32) * half, 256, letter ? 128 : 32, letter ? GS_PSM_4 : GS_PSM_16, (const uint8_t *)src + 16384 * half, 16384);
    if (letter && n == 0) {
        static uint32_t ramp[16] __attribute__((aligned(16)));
        for (int k = 0; k < 16; k++) ramp[k] = 0x808080u | (uint32_t)(k * 128 / 15) << 24;
        tp_put(blk + CV_RAMP, 1, 0, 0, 8, 2, GS_PSM_32, ramp, 64);
    }
    ad(GS_REG_TEXFLUSH, 0);
    return blk;
}

static void gs_canvas(const Canvas *c, int W, int H)
{
    ad(GS_REG_COLCLAMP, 1);
    ad(GS_REG_TEXA, GS_SET_TEXA(0, 0, 0x80));               /* (16 bits: nothing where bit 15 is not set) */
    ad(GS_REG_ALPHA_2, GS_SET_ALPHA(0, 1, 0, 1, 0));        /* Cs As + Cd (1 - As) */
    ad(GS_REG_TEX1_2, GS_SET_TEX1(1, 0, 1, 1, 0, 0, 0));
    enum { MIDDLE = 2048 << 4 };                            /* what is left of the page or above it has to be a number as well */
    ad(GS_REG_XYOFFSET_2, GS_SET_XYOFFSET(MIDDLE, MIDDLE));
    const int ramp = canvas_slot(CANVAS_LETTER);
    const CanvasVertex *v = c->vertex;
    for (uint32_t r = 0; r < c->runs; r++) {
        const CanvasRun *const run = &c->run[r];
        const CanvasVertex *const end = v + run->count;
        const int tme = run->from != CANVAS_FLAT;
        if (tme) {
            const int blk = canvas_slot(run->from);
            if (blk < 0 || ramp < 0) { v = end; continue; }
            if (run->from < CANVAS_PICTURE) ad(GS_REG_TEX0_2, GS_SET_TEX0(blk, 4, GS_PSM_4, 8, 8, 1, 0, ramp + CV_RAMP, GS_PSM_32, 0, 0, 1));
            else if (g_canvas_pages.square[run->from - CANVAS_PICTURE]) ad(GS_REG_TEX0_2, GS_SET_TEX0(blk, 2, GS_PSM_16, 7, 7, 1, 0, 0, 0, 0, 0, 0));
            else ad(GS_REG_TEX0_2, GS_SET_TEX0(blk, 4, GS_PSM_16, 8, 6, 1, 0, 0, 0, 0, 0, 0));
        }
        static const int k_prim[] = { 3, 6, 1 };
        ad(GS_REG_PRIM, GS_SET_PRIM(k_prim[run->what], run->what == CANVAS_TRIANGLES, tme, 0, 1, 0, 1, 1, 0));
        for (; v < end; v++) {
            const int x = MIDDLE + v->x * W / CANVAS_W, y = MIDDLE + v->y * H / CANVAS_H_LINES;
            uint32_t rgba;
            memcpy(&rgba, v->rgba, 4);
            qword *q = ad_reserve(tme ? 3 : 2);
            AD_PUT(q, GS_REG_RGBAQ, (uint64_t)rgba);
            if (tme) AD_PUT(q, GS_REG_UV, GS_SET_UV(v->u, v->v));
            AD_PUT(q, GS_REG_XYZ2, GS_SET_XYZ(x, y, 0));
        }
    }
    ad(GS_REG_XYOFFSET_2, GS_SET_XYOFFSET(0, 0));
    s_texa = ~0ull; texa_fade(0);
    s_tex1_2 = ~0ull;
}
