/*
 * gpu.c - the renderer's front end: the picture's records and tables on
 * their way to the GS backend (gs_backend.c), images between the game's
 * memory and its texture store, the display's registers.
 *
 * Records are ac3/gs_rec.h's, tables gpu/draw_tables.c's. The texture store
 * is the PS1's VRAM by its coordinates (1024 x 512 texels of 16 bits): on
 * the PS2 in GS memory (gs/gs_vram.c), in host tests an array here.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ac3/scratchpad.h"
#include "ac3rt.h"
#include "devices.h"
#include "gpu_internal.h"
#include "ac3/zone.h"
#include "ac3/gs_rec.h"
#ifdef AC3_DEBUG
void dbg_walk_trace(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
#define WALK_TRACE(...) dbg_walk_trace(__VA_ARGS__)
#else
#define WALK_TRACE(...) do { } while (0)
#endif
#include "ac3/far_vu.h"
#include "tile_pages.h"
#include "ac3/far_mesh.h"

/* A texel as the GPU would read it (far_mesh.c sums up tile colours with
 * it): RGB, bit 24 set for a transparent one. tpage and clut as in a
 * polygon's UV words. */
uint32_t display_texel(uint32_t tpage, uint32_t clut, uint32_t u, uint32_t v)
{
    const uint32_t x = (tpage & 15) * 64, y = ((tpage >> 4) & 1) * 256 + (v & 255), depth = (tpage >> 7) & 3;
    const uint32_t cx = (clut & 63) * 16, cy = (clut >> 6) & 511;
    uint16_t p;
    if (tile_page_named(tpage)) {
        const uint16_t *pal = tile_palette(clut, 0);
        p = pal ? pal[tile_texel(tpage, u, v)] : 0;
    } else if (depth == 0) {
        const uint16_t w = vram_px((int)(x + (u >> 2)), (int)y);
        p = vram_px((int)(cx + ((w >> ((u & 3) * 4)) & 15)), (int)cy);
    } else if (depth == 1) {
        const uint16_t w = vram_px((int)(x + (u >> 1)), (int)y);
        p = vram_px((int)(cx + ((w >> ((u & 1) * 8)) & 255)), (int)cy);
    } else p = vram_px((int)(x + u), (int)y);
    if (!p) return 1u << 24;
    return ((p & 31u) << 3) | (((p >> 5) & 31u) << 11) | (((p >> 10) & 31u) << 19);
}
/* the sixteen colours at clut as display_texel gives them, and one texel's
 * index in a 4-bit page: what a caller that samples many texels of a quad
 * needs once and every time */
void display_palette(uint32_t clut, uint32_t out[16])
{
    const int cx = (int)(clut & 63) * 16, cy = (int)((clut >> 6) & 511);
    const uint16_t *const own = clut & TILE_PALETTE ? tile_palette(clut, 0) : 0;
    for (int i = 0; i < 16; i++) {
        const uint16_t p = clut & TILE_PALETTE ? own ? own[i] : 0 : vram_px(cx + i, cy);
        out[i] = !p ? 1u << 24 : ((p & 31u) << 3) | (((p >> 5) & 31u) << 11) | (((p >> 10) & 31u) << 19);
    }
}
uint32_t display_index4(uint32_t tpage, uint32_t u, uint32_t v)
{
    if (tile_page_named(tpage)) return tile_texel(tpage, u, v);
    return (uint32_t)(vram_px((int)((tpage & 15) * 64 + (u >> 2)), (int)(((tpage >> 4) & 1) * 256 + v)) >> ((u & 3) * 4)) & 15u;
}
#include "gs_backend.h"

#define VRAM_W 1024
#define VRAM_H 512

#ifndef AC3_VRAM_GS
uint16_t g_vram[VRAM_W * VRAM_H] __attribute__((aligned(64)));
static void vram_read(int x, int y, int w, int h, uint16_t *dst, int stride)
{
    for (int j = 0; j < h; j++)
        for (int i = 0; i < w; i++) dst[(size_t)j * stride + i] = g_vram[((y + j) & 511) * VRAM_W + ((x + i) & 1023)];
}
static void vram_store(int x, int y, int w, int h, const uint16_t *src, int stride)
{
    for (int j = 0; j < h; j++) {
        uint16_t *row = &g_vram[((y + j) & 511) * VRAM_W];
        const uint16_t *q = src + (size_t)j * stride;
        if ((x & 1023) + w <= 1024) memcpy(row + (x & 1023), q, (size_t)w * 2);
        else for (int i = 0; i < w; i++) row[(x + i) & 1023] = q[i];
    }
}
static void vram_fill(int x, int y, int w, int h, uint16_t px, const uint16_t gs_only[8])
{
    /* rows of 64-bit stores, wrapping at 1024 / 512; whole 64x64 tiles in
     * gs_only are left to the GS (a render target holds them) */
    const uint64_t pat = px * 0x0001000100010001ull;
    for (int j = 0; j < h; j++) {
        const int vy = (y + j) & 511;
        const uint32_t skip = gs_only[vy >> 6];
        uint64_t *row = (uint64_t *)&g_vram[vy * VRAM_W];
        for (int i = 0; i < w; i += 4) {
            const int vx = (x + i) & 1023;
            if ((skip >> (vx >> 6)) & 1) { i += 60 - (vx & 63); continue; }   /* to the next tile */
            row[vx >> 2] = pat;
        }
    }
}
#endif
static RasterState s_rs AC3_HOT_INIT = { .clip_x1 = 1023, .clip_y1 = 511 };
static uint32_t s_texpage, s_draw_area_tl, s_draw_area_br, s_draw_offset, s_mask_bits, s_tex_window;
static uint32_t s_disp_start, s_disp_mode;
static int      s_disp_off = 1;

/* the image transfer under way: its place, how many of its rows are done */
static uint32_t s_x0, s_y0, s_w, s_h, s_uy;

/* per-frame statistics */
static uint32_t s_frame, s_prims, s_uploads, s_fills;
/* outside every render target: rectangles filled in the texture store, and
 * what is not drawn there (nothing the game does; the first few are logged) */
uint32_t g_outside[2];

/* CPU -> VRAM transfers are stored in bands of whole rows through this. */
#define LD_PIX 16384
static uint16_t s_ld[LD_PIX] __attribute__((aligned(16)));

void gpu_set_texpage(RasterState *rs, uint32_t tp)
{
    rs->tp_x = (int)(tp & 15) * 64;
    rs->tp_y = (int)((tp >> 4) & 1) * 256;
    rs->semi_mode = (int)((tp >> 5) & 3);
    rs->tp_depth = (int)((tp >> 7) & 3);
    if (tp & UNIT_PAGE) { rs->tp_x = (int)(tp & 15) % UNIT_PAGES; rs->tp_y = 0; rs->tp_depth = UNIT_DEPTH; }
}

static inline int sx11(uint32_t v) { return (int32_t)(v << 21) >> 21; }
/* The last primitive hit no render target. The game clears places of the
 * texture store with a plain rectangle; anything else has no business there. */
static void draw_outside(const RasterState *rs, const GsRect *q)
{
    if (!q || (q->op & 6) || !q->w || !q->h) {
        if (g_outside[1]++ < 8) rt_log("GPU: not drawn, outside every target: op %02X clip %d,%d..%d,%d\n", q ? q->op : 0, rs->clip_x0, rs->clip_y0, rs->clip_x1, rs->clip_y1);
        return;
    }
    ++g_outside[0];
    const int x = sx11(q->xy) + rs->off_x, y = sx11(q->xy >> 16) + rs->off_y;
    const int x0 = x > rs->clip_x0 ? x : rs->clip_x0, x1 = x + q->w - 1 < rs->clip_x1 ? x + q->w - 1 : rs->clip_x1;
    const int y0 = y > rs->clip_y0 ? y : rs->clip_y0, y1 = y + q->h - 1 < rs->clip_y1 ? y + q->h - 1 : rs->clip_y1;
    if (x1 < x0 || y1 < y0) return;
    const uint32_t c = q->rgb;
    const uint16_t px = (uint16_t)((c >> 3 & 31) | (c >> 11 & 31) << 5 | (c >> 19 & 31) << 10 | (rs->mask_set ? 0x8000 : 0));
    for (int i = 0; i <= x1 - x0; ++i) s_ld[i] = px;
    vram_store(x0, y0, x1 - x0 + 1, y1 - y0 + 1, s_ld, 0);                /* (one row for all) */
}

static void draw_line(const GsLine *l)
{
    WALK_TRACE("line %06X %08X %06X %08X g%d s%d", (unsigned)l->rgb[0], (unsigned)l->xy[0],
               (unsigned)l->rgb[1], (unsigned)l->xy[1], !!(l->op & 16), !!(l->op & 2));
    g_gs_dropped = 0;
    gsb_set_mirrored((s_disp_mode & 0x10) != 0);
    gsb_line(&s_rs, l);
    gsb_set_mirrored(0);
    if (g_gs_dropped) draw_outside(&s_rs, NULL);
    s_prims++;
}

/* a polygon or a rectangle */
static inline void submit_shape(const GsRec *r)
{
    const int poly = r->kind == GR_POLY;
    ++s_prims;
    if (!poly && r->rect.op == 0x60 && s_rs.off_x == 320 && s_rs.off_y == 256 && !s_rs.mask_check &&
        s_rs.clip_x0 == 320 && s_rs.clip_x1 == 335 && s_rs.clip_y0 == 256 && s_rs.clip_y1 == 319) {
        /* the terrain's palettes beyond the last band: one colour (sky_copy_strips) */
        int gsb_fog_flat(int x, int y, int w, int h, uint16_t px);
        const uint32_t c = r->rect.rgb;
        if (!(r->rect.xy & 0x07FF07FFu) &&
            gsb_fog_flat(320, 256, r->rect.w, r->rect.h, (uint16_t)((c >> 3 & 31) | (c >> 11 & 31) << 5 | (c >> 19 & 31) << 10 | (s_rs.mask_set ? 0x8000 : 0)))) return;
    }
    const RasterState keep = s_rs;
    g_gs_dropped = 0;
    gsb_set_mirrored((s_disp_mode & 0x10) != 0);
    const uint32_t t0 = prof_now();
    if (poly) gsb_poly(&s_rs, &r->poly);
    else gsb_rect_rec(&s_rs, &r->rect);
    prof_add(PROF_GSB, t0);
    gsb_set_mirrored(0);
    if (g_gs_dropped) draw_outside(&keep, poly ? NULL : &r->rect);
}

static void fill_region(uint32_t color, uint32_t dst, uint32_t size)
{
    uint32_t c = color;
    uint16_t px = (uint16_t)(((c >> 3) & 0x1F) | (((c >> 11) & 0x1F) << 5) | (((c >> 19) & 0x1F) << 10));
    uint32_t x = dst & 0x3F0, y = (dst >> 16) & 0x1FF;
    uint32_t w = ((size & 0x3FF) + 15) & ~15u, h = (size >> 16) & 0x1FF;
    /* Whole 64x64 tiles inside a render target are filled on the GS only (gsb_fill):
     * clearing the frame no longer rewrites the EE copy of it (1.5 ms a clear). */
    uint16_t gs_only[8] = { 0 };
    gsb_fill((int)x, (int)y, (int)w, (int)h, c & 0xFFFFFF, gs_only);
    vram_fill((int)x, (int)y, (int)w, (int)h, px, gs_only);
    s_fills++;
}

static void copy_region(uint32_t src, uint32_t dst, uint32_t size)
{
    uint32_t sx = src & 0x3FF, sy = (src >> 16) & 0x1FF;
    uint32_t dx = dst & 0x3FF, dy = (dst >> 16) & 0x1FF;
    uint32_t w = ((size - 1) & 0x3FF) + 1, h = (((size >> 16) - 1) & 0x1FF) + 1;
    /* A copy onto itself changes nothing (this copy ignores the mask bits);
     * the game issues 2x1 ones at 0,0 as a GPU sync, ~1900 in a flight,
     * each of which read the GS-drawn tile back first. */
    if (sx == dx && sy == dy) return;
#ifdef AC3_TEST_SCRIPT
    {   static uint32_t key[64][6]; static int nk;
        const uint32_t k[6] = { sx, sy, w, h, dx, dy };
        int seen = 0;
        for (int i = 0; i < nk; i++) if (!memcmp(key[i], k, sizeof k)) { seen = 1; break; }
        if (!seen && nk < 64) { memcpy(key[nk++], k, sizeof k); rt_log("vram read: copy %u,%u %ux%u -> %u,%u\n", (unsigned)sx, (unsigned)sy, (unsigned)w, (unsigned)h, (unsigned)dx, (unsigned)dy); }
    }
#endif
    int ee = 1;
    { void gsb_note_fog_copy(int, int, int, int, int, int);
      gsb_note_fog_copy((int)sx, (int)sy, (int)dx, (int)dy, (int)w, (int)h); }
    { int gsb_fog_copy(int, int, int, int, int, int);                 /* (the terrain's palettes: noted, no pixel moves) */
      if (gsb_fog_copy((int)sx, (int)sy, (int)dx, (int)dy, (int)w, (int)h)) return; }
    { void gsb_note_copy_dest(int x, int y, int w, int h); gsb_note_copy_dest((int)dx, (int)dy, (int)w, (int)h); }
    ee = !gsb_copy((int)sx, (int)sy, (int)dx, (int)dy, (int)w, (int)h, (int)(s_mask_bits & 1));   /* GS-drawn source: EE copy stays stale */
    if (ee) {
        /* through a buffer, in bands of rows (whole bands when the
         * rectangles do not overlap; a row at a time when they do) */
        static uint16_t buf[LD_PIX] __attribute__((aligned(16)));
        const int overlap = sx < dx + w && dx < sx + w && sy < dy + h && dy < sy + h;
        const uint32_t band = overlap ? 1 : LD_PIX / w;
        if (overlap && dy > sy)                         /* (downwards: from the bottom row up) */
            for (uint32_t j = h; j-- > 0; ) { vram_read((int)sx, (int)(sy + j), (int)w, 1, buf, (int)w); vram_store((int)dx, (int)(dy + j), (int)w, 1, buf, (int)w); }
        else
            for (uint32_t j = 0; j < h; j += band) {
                const uint32_t n = h - j < band ? h - j : band;
                vram_read((int)sx, (int)(sy + j), (int)w, (int)n, buf, (int)w);
                vram_store((int)dx, (int)(dy + j), (int)w, (int)n, buf, (int)w);
            }
    }
}

/* an image of size at dest, to VRAM (upload) or from it, is about to move */
static void begin_image(int upload, uint32_t dest, uint32_t size)
{
    s_x0 = dest & 0x3FF; s_y0 = (dest >> 16) & 0x1FF;
    s_w = ((size - 1) & 0x3FF) + 1; s_h = (((size >> 16) - 1) & 0x1FF) + 1;
    s_uy = 0;
    if (upload) s_uploads++;
    else gsb_sync_ee((int)s_x0, (int)s_y0, (int)s_w, (int)s_h);
}

static inline void apply_draw_state(GsDrawState state)
{
    switch (state.reg) {
        case GS_DRAW_PAGE:
            s_texpage = state.value & 0x3FFF;
            /* E1 bits 12/13 flip sprites. Only polygon texture words can
             * use those bits as private aircraft and terrain page tags. */
            gpu_set_texpage(&s_rs, s_texpage & 0xFFFu);
            s_rs.flip_x = (state.value >> 12) & 1; s_rs.flip_y = (state.value >> 13) & 1;
            gsb_set_dither((int)((state.value >> 9) & 1));
            break;
        case GS_DRAW_WINDOW:
            s_tex_window = state.value & 0xFFFFF;
            s_rs.tw_mask_x = (int)(s_tex_window & 31); s_rs.tw_mask_y = (int)((s_tex_window >> 5) & 31);
            s_rs.tw_off_x = (int)((s_tex_window >> 10) & 31); s_rs.tw_off_y = (int)((s_tex_window >> 15) & 31);
            break;
        case GS_DRAW_MIN: s_draw_area_tl = state.value & 0xFFFFF;
            s_rs.clip_x0 = (int)(s_draw_area_tl & 0x3FF); s_rs.clip_y0 = (int)((s_draw_area_tl >> 10) & 0x1FF); break;
        case GS_DRAW_MAX: s_draw_area_br = state.value & 0xFFFFF;
            s_rs.clip_x1 = (int)(s_draw_area_br & 0x3FF); s_rs.clip_y1 = (int)((s_draw_area_br >> 10) & 0x1FF); break;
        case GS_DRAW_OFFSET: s_draw_offset = state.value & 0x3FFFFF;
            s_rs.off_x = (int32_t)(s_draw_offset << 21) >> 21; s_rs.off_y = (int32_t)(s_draw_offset << 10) >> 21; break;
        case GS_DRAW_MASK: s_mask_bits = state.value & 3; s_rs.mask_set = s_mask_bits & 1; s_rs.mask_check = (s_mask_bits >> 1) & 1; break;
    }
}

/* ---- the display ---- */
void gpu_reset(void) { s_disp_off = 1; s_texpage = 0; }
void gpu_display_on(int on) { s_disp_off = !on; }
void gpu_display_start(uint32_t x, uint32_t y)
{
    s_disp_start = (x & 0x3FF) | (y & 0x1FF) << 10;
    if (!(s_disp_mode & 0x10)) gsb_display_start(s_disp_start);
}
/* mode: bits 0-1 the width (256, 320, 512, 640), 0x40: 368; 0x24 480 lines
 * interlaced; 0x10 24-bit pixels */
void gpu_display_mode(uint32_t mode)
{
    if (s_disp_mode != (mode & 0xFF)) rt_log("gpu: display mode %02X\n", (unsigned)(mode & 0xFF));
    s_disp_mode = mode & 0xFF;
    gsb_set_depth24((s_disp_mode & 0x10) != 0);
}

/* ---- images between guest RAM and VRAM ---- */
/* In bands of whole rows. Guest addresses wrap at the end of RAM; a band may
 * have an odd number of pixels. */
static void image_bands(uint32_t addr, int upload)
{
    uint32_t at = addr & (PSX_RAM_SIZE - 4u), done = 0;
    const uint32_t rows = LD_PIX / s_w;
    while (s_uy < s_h) {
        const uint32_t h = s_h - s_uy < rows ? s_h - s_uy : rows;
        const uint32_t pixels = h * s_w, bytes = 2 * pixels;
        const uint32_t first = bytes < PSX_RAM_SIZE - at ? bytes : PSX_RAM_SIZE - at;
        uint8_t *band = (uint8_t *)s_ld;
        if (upload) {
            memcpy(band, g_ram + at, first);
            if (first < bytes) memcpy(band + first, g_ram, bytes - first);
            vram_store((int)s_x0, (int)(s_y0 + s_uy), (int)s_w, (int)h, s_ld, (int)s_w);
        } else {
            vram_read((int)s_x0, (int)(s_y0 + s_uy), (int)s_w, (int)h, s_ld, (int)s_w);
            memcpy(g_ram + at, band, first);
            if (first < bytes) memcpy(g_ram, band + first, bytes - first);
        }
        at = (at + bytes) & (PSX_RAM_SIZE - 1u);
        done += pixels;
        s_uy += h;
    }
    if (!upload && (done & 1u)) memset(g_ram + at, 0, 2);
}
/* pixels that are here already, at most one band of them */
static void upload_inline(uint32_t xy, uint32_t wh, const uint32_t *data, uint32_t pixels)
{
    begin_image(1, xy, wh);
    if (pixels == 1) s_ld[0] = (uint16_t)*data;
    else memcpy(s_ld, data, pixels * sizeof *s_ld);
    vram_store((int)s_x0, (int)s_y0, (int)s_w, (int)s_h, s_ld, (int)s_w);
}

static void clear_image(uint32_t xy, uint32_t wh, uint32_t rgb)
{
    const int aligned = !((xy | wh) & 63u);
    const uint32_t tl = s_draw_area_tl, br = s_draw_area_br, off = s_draw_offset;
    if (!aligned) {
        apply_draw_state((GsDrawState){GS_DRAW_MIN, 0});
        apply_draw_state((GsDrawState){GS_DRAW_MAX, 0xffffff});
        apply_draw_state((GsDrawState){GS_DRAW_OFFSET, 0});
    }
    apply_draw_state((GsDrawState){GS_DRAW_MASK, 0});
    apply_draw_state((GsDrawState){GS_DRAW_PAGE, s_texpage & 0x7ff});
    if (aligned) {
        fill_region(rgb, xy, wh);
    } else {
        const GsRec r = { .kind = GR_RECT, .rect = { .op = 0x60, .rgb = rgb, .xy = xy,
            .w = wh & 1023u, .h = (wh >> 16) & 511u } };
        submit_shape(&r);
        apply_draw_state((GsDrawState){GS_DRAW_MIN, tl});
        apply_draw_state((GsDrawState){GS_DRAW_MAX, br});
        apply_draw_state((GsDrawState){GS_DRAW_OFFSET, off});
    }
}

uint32_t g_image_calls[4];   /* load, store, move, clear */
void gpu_image(GsImageOp op, uint32_t xy, uint32_t wh, uint32_t argument)
{
    ++g_image_calls[op];
    if (op == GI_MOVE) copy_region(xy, argument, wh);
    else if (op == GI_CLEAR) clear_image(xy, wh, argument);
    else {
        const uint32_t t0 = prof_now();
        begin_image(op == GI_LOAD, xy, wh);
        image_bands(argument, op == GI_LOAD);
        prof_add(PROF_UPLOAD, t0);
    }
}

/* What a picture starts with (the game's DRAWENV): where it is drawn, the
 * page and texture window until something else is said, and whether the area
 * is cleared first. */
static int world_waits(void);
void gsb_world_begin(int x, int y, int w, int h);
void gpu_draw_env(const GsDrawEnv *e)
{
    if (world_waits()) gsb_world_begin(e->x, e->y, e->w, e->h);       /* (EDGE SMOOTHING: runtime/src/gs/gs_samples.c) */
    apply_draw_state((GsDrawState){ GS_DRAW_MIN, (uint32_t)e->y << 10 | (uint32_t)e->x });
    apply_draw_state((GsDrawState){ GS_DRAW_MAX, (uint32_t)(e->y + e->h - 1) << 10 | (uint32_t)(e->x + e->w - 1) });
    apply_draw_state((GsDrawState){ GS_DRAW_OFFSET, ((uint32_t)e->off_y & 0x7FFu) << 11 | ((uint32_t)e->off_x & 0x7FFu) });
    apply_draw_state((GsDrawState){ GS_DRAW_PAGE, e->page });
    apply_draw_state((GsDrawState){ GS_DRAW_WINDOW, e->window });
    apply_draw_state((GsDrawState){ GS_DRAW_MASK, 0 });
    if (!e->clear) return;
    const uint32_t size = (uint32_t)e->h << 16 | (uint32_t)e->w;
    if (!((e->x | e->w) & 63)) { fill_region(e->rgb, (uint32_t)e->y << 16 | (uint32_t)e->x, size); return; }
    const GsRec r = { .kind = GR_RECT, .rect = { .op = 0x60, .rgb = e->rgb,
        .xy = ((uint32_t)(e->x - e->off_x) & 0xFFFFu) | (uint32_t)(e->y - e->off_y) << 16, .w = (uint16_t)e->w, .h = (uint16_t)e->h } };
    submit_shape(&r);
}

#include "gpu/draw_tables.c"
static void draw_records(uint32_t start, uint32_t count);
#include "gpu/gpu_hooks.c"

#ifdef AC3_SCRIPTED
/* Test builds: VRAMDUMP.TXT in the game folder lists fields ("6600" per
 * line); the VRAM is written after the first list drawn at or past each. */
void gsb_debug_dump_vram(unsigned n);
uint32_t psx_field_count(void);
FILE *storage_open_mode(const char *name, const char *mode);
static void debug_vram_dumps(void)
{
    static int loaded; static unsigned at[64]; static int n, next;
    if (!loaded) {
        loaded = 1;
        FILE *f = storage_open_mode("VRAMDUMP.TXT", "r");
        if (f) { unsigned v; while (n < 64 && fscanf(f, "%u", &v) == 1) at[n++] = v; fclose(f); }
    }
    extern int debug_dump_ready(void) __attribute__((weak));   /* (pad.c: an even game frame) */
    static unsigned waited;
    if (next < n && psx_field_count() >= at[next] && (!debug_dump_ready || debug_dump_ready() || ++waited > 4)) {
        waited = 0;
        WALK_TRACE("# the dump (field %u)", (unsigned)psx_field_count());
#ifdef AC3_PROFILE_GEN
        void profile_write(unsigned n);                               /* (platform/ps2/profile.c) */
        profile_write(at[next]);
#else
        gsb_debug_dump_vram(at[next]);
        extern void debug_dump_ram(unsigned) __attribute__((weak));   /* (game/platform/ps2/pad.c: guest RAM, for asset work) */
        if (debug_dump_ram) debug_dump_ram(at[next]);
#endif
        next++;
    }
}
#endif
#include "gpu/draw_list.c"

/* ---- records drawn ---- */
uint32_t g_transfer_lost;           /* uploads without their pixels, or too large for one band */

static void draw_transfer(const GsRec *r)
{
    const GsTransfer *t = &r->transfer;
    const uint32_t pixels = r->kind == GR_UPLOAD ? gs_upload_pixels(t->size) : 0;
    const uint32_t n = (pixels + 1) / 2;
    const uint32_t *data = n ? gr_words_at(t->at, n) : NULL;
    if ((n && !data) || pixels > LD_PIX) { ++g_transfer_lost; return; }
    if (r->kind == GR_FILL) fill_region(t->color, t->dest, t->size);
    else if (r->kind == GR_COPY) copy_region(t->source, t->dest, t->size);
    else upload_inline(t->dest, t->size, data, pixels);
}

/* one-texel rectangles: together, or where that cannot be each as its own */
static void draw_dots(const GsDots *d)
{
    const uint32_t *w = gr_words_at(d->at, 2 * d->n);
    if (!w) return;
    g_gs_dropped = 0;
    gsb_set_mirrored((s_disp_mode & 0x10) != 0);
    const uint32_t t0 = prof_now();
    const int all = gsb_dots(&s_rs, w, d->n);
    prof_add(PROF_GSB, t0);
    gsb_set_mirrored(0);
    if (all) { s_prims += d->n; return; }
    GsRec dot = { .kind = GR_RECT };
    for (uint32_t i = 0; i < d->n; ++i, w += 2) {
        dot.rect.op = (uint8_t)(w[0] >> 24); dot.rect.rgb = w[0] & 0xFFFFFF; dot.rect.xy = w[1];
        submit_shape(&dot);
    }
}

static void draw_record(const GsRec *r)
{
    switch (r->kind) {
    case GR_STATE: apply_draw_state(r->state); return;
    case GR_FILL: case GR_COPY: case GR_UPLOAD: draw_transfer(r); return;
    }
    switch (r->kind) {
    case GR_DOTS: draw_dots(&r->dots); return;
    case GR_LINE: draw_line(&r->line); return;
    case GR_PUFFS:
        {
            void gsb_puffs(RasterState *rs, const GsPuff *p, int n);
            const uint32_t *w = gr_words_at(r->dots.at, r->dots.n * (sizeof(GsPuff) / 4));
            gsb_set_mirrored((s_disp_mode & 0x10) != 0);
            if (w) gsb_puffs(&s_rs, (const GsPuff *)(const void *)w, (int)r->dots.n);
            gsb_set_mirrored(0);
        }
        s_prims += r->dots.n;
        return;
    case GR_WORLD_QUAD:
        {
            void gsb_world_quad(RasterState *rs, const GsWorldQuad *q);
            gsb_set_mirrored((s_disp_mode & 0x10) != 0);
            gsb_world_quad(&s_rs, &r->quad);
            gsb_set_mirrored(0);
        }
        s_prims++;
        return;
    default: submit_shape(r); return;
    }
}
static void draw_records(uint32_t start, uint32_t count)
{
    extern int g_gs_turns;
    const GsRec *ahead = NULL;
    for (const GsRec *r = &s_gr[start], *end = r + count; r < end; ++r) {
        /* (an exhaust's puffs: a copy of 16 pixels and a rectangle, and again. In an
         * emulator each copy costs a wait for the graphics card: gsb_looks_ahead) */
        if (r->kind == GR_COPY && g_gs_turns && r >= ahead && r->transfer.size == 0x00010010u) {
            void gsb_looks_ahead(const uint32_t *source, int n);
            uint32_t source[16];
            int n = 0;
            for (ahead = r; ahead < end && n < 16; ++ahead) {
                if (ahead->kind == GR_RECT) continue;
                if (ahead->kind != GR_COPY || ahead->transfer.size != r->transfer.size || ahead->transfer.dest != r->transfer.dest) break;
                source[n++] = ahead->transfer.source;
            }
            gsb_looks_ahead(source, n);
        }
        draw_record(r);
    }
}

void gpu_vblank(void)
{
    s_frame++;
    extern uint32_t g_mdec_decodes;
    static uint32_t last_mdec;
    uint32_t mdec = g_mdec_decodes - last_mdec;
    last_mdec = g_mdec_decodes;
    if (s_prims || s_uploads || mdec || s_frame % 300 == 0) {
        static uint32_t logged;
        if (logged++ < 200)
            rt_log("frame %" PRIu32 ": %" PRIu32 " prims, %" PRIu32 " uploads, %" PRIu32 " fills, %" PRIu32 " mdec, display %s at %" PRIu32 ",%" PRIu32 "\n",
                   s_frame, s_prims, s_uploads, s_fills, mdec, s_disp_off ? "off" : "on",
                   s_disp_start & 0x3FF, (s_disp_start >> 10) & 0x1FF);
    }
    display_present(s_disp_start, s_disp_mode, s_disp_off);
    prof_frame();
    s_prims = s_uploads = s_fills = 0;
}

