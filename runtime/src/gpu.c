/*
 * gpu.c - the renderer's front end: the picture's records and tables on
 * their way to the GS backend, PS1 VRAM as the game sees it (LoadImage and
 * its kin), the display's registers.
 *
 * Nothing here is the PS1's GPU any more: no command words but in the
 * packets that the menus' screens still write (draw_packet), no GP0/GP1
 * ports, no DMA. Records are ac3/gs_rec.h's, tables gpu/draw_tables.c's.
 *
 * What is drawn outside the GS's render targets goes to the software
 * rasteriser (gpu_raster.c) and into VRAM. Host builds can dump VRAM
 * (AC3_VRAM_DUMP=N) or the visible display area (AC3_SCREEN_DUMP=N) every N
 * frames.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ac3/scratchpad.h"
#if defined(AC3_CALLGRIND) && !defined(_EE)
#include <valgrind/callgrind.h>
#endif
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
#include "ac3/far_mesh.h"

/* A texel as the GPU would read it (far_mesh.c sums up tile colours with
 * it): RGB, bit 24 set for a transparent one. tpage and clut as in a
 * polygon's UV words. */
uint32_t display_texel(uint32_t tpage, uint32_t clut, uint32_t u, uint32_t v)
{
    const uint32_t x = (tpage & 15) * 64, y = ((tpage >> 4) & 1) * 256 + (v & 255), depth = (tpage >> 7) & 3;
    const uint32_t cx = (clut & 63) * 16, cy = (clut >> 6) & 511;
    uint16_t p;
    if (depth == 0) {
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
    for (int i = 0; i < 16; i++) {
        const uint16_t p = vram_px(cx + i, cy);
        out[i] = !p ? 1u << 24 : ((p & 31u) << 3) | (((p >> 5) & 31u) << 11) | (((p >> 10) & 31u) << 19);
    }
}
uint32_t display_index4(uint32_t tpage, uint32_t u, uint32_t v)
{
    return (uint32_t)(vram_px((int)((tpage & 15) * 64 + (u >> 2)), (int)(((tpage >> 4) & 1) * 256 + v)) >> ((u & 3) * 4)) & 15u;
}
#if (defined(_EE) || defined(AC3_GS)) && !defined(AC3_SWRAST)
#define AC3_GS 1
#include "gs_backend.h"
#else
static inline void gsb_set_fade(int a) { (void)a; }
static inline void gsb_set_terrain_fade(int c) { (void)c; }
static inline void gsb_set_world_z(int on) { (void)on; }
static inline void gsb_set_entry(int slot) { (void)slot; }
static inline int gsb_world_z(void) { return 0; }
static inline void gsb_z_frame(void) {}
typedef struct { uint32_t w[12]; uint16_t next, slot; uint8_t n, fvalid, fade, band; uint8_t frac[4]; int32_t depth; uint16_t vz[4]; } NativePoly;
typedef struct { uint32_t v[8], r[8]; } __attribute__((aligned(16))) VutQuad;
#define VUT_MATS 8
static inline int gsb_vu_terrain_ok(void) { return 0; }
typedef struct { uint32_t key[8]; uint8_t op[8]; int n; int32_t fc[3]; } VutMaterials;
static inline int gsb_terrain_band_start(void) { return 0; }
#endif

#define VRAM_W 1024
#define VRAM_H 512

#ifndef AC3_VRAM_GS
/* PS1 VRAM, all of it here (gpu_internal.h: the EE GS build keeps it in GS
 * memory instead) */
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
/* by the software rasteriser: polygons, rectangles, lines */
uint32_t g_soft_draws[3];

static uint16_t vram_get(uint32_t x, uint32_t y) { return vram_px((int)x, (int)y); }

/* CPU -> VRAM transfers are stored in bands of whole rows through this. */
#define LD_PIX 16384
static uint16_t s_ld[LD_PIX] __attribute__((aligned(16)));

void gpu_set_texpage(RasterState *rs, uint32_t tp)
{
    rs->tp_x = (int)(tp & 15) * 64;
    rs->tp_y = (int)((tp >> 4) & 1) * 256;
    rs->semi_mode = (int)((tp >> 5) & 3);
    rs->tp_depth = (int)((tp >> 7) & 3);
}

#ifndef _EE
static uint32_t s_fast_until = 0xFFFFFFFFu;     /* host: AC3_FAST_UNTIL=N skips drawing before frame N */
static int fast_forward(void)
{
    if (s_fast_until == 0xFFFFFFFFu) { const char *e = getenv("AC3_FAST_UNTIL"); s_fast_until = e ? (uint32_t)atoi(e) : 0; }
    return s_frame < s_fast_until;
}
#else
static int fast_forward(void) { return 0; }
#endif

#ifdef AC3_GS
/* In 24-bit display mode the screen comes from the EE copy: primitives whose
 * draw area overlaps the displayed VRAM region are rasterised there too. */
static void gs_line(RasterState *rs, uint32_t c0, uint32_t xy0, uint32_t c1, uint32_t xy1, int gouraud, int semi)
{
    RasterState keep = *rs;                             /* outside the targets (or 24-bit): on g_vram */
    WALK_TRACE("line %06X %08X %06X %08X g%d s%d", (unsigned)(c0 & 0xFFFFFF), (unsigned)xy0, (unsigned)(gouraud ? c1 & 0xFFFFFF : c0 & 0xFFFFFF), (unsigned)xy1, gouraud, semi);
    g_gs_dropped = 0;
    gsb_set_mirrored((s_disp_mode & 0x10) != 0);
    gsb_line(rs, c0, xy0, c1, xy1, gouraud, semi);
    gsb_set_mirrored(0);
    if (g_gs_dropped) { ++g_soft_draws[2]; raster_line(&keep, c0, xy0, c1, xy1, gouraud, semi);
        gsb_vram_written(keep.clip_x0, keep.clip_y0, keep.clip_x1 - keep.clip_x0 + 1, keep.clip_y1 - keep.clip_y0 + 1); }
}
#define LINE gs_line
#else
#define LINE raster_line
#endif

/* A polygon or a rectangle: to the GS, or, outside its targets, to the
 * software rasteriser (which takes the PS1's command words). */
static inline void submit_shape(const GsRec *r)
{
    const int poly = r->kind == GR_POLY;
#ifdef AC3_GS
    if (!poly && r->rect.op == 0x60 && s_rs.off_x == 320 && s_rs.off_y == 256 && !s_rs.mask_check &&
        s_rs.clip_x0 == 320 && s_rs.clip_x1 == 335 && s_rs.clip_y0 == 256 && s_rs.clip_y1 == 319) {
        /* the terrain's palettes beyond the last band: one colour (sky_copy_strips) */
        int gsb_fog_flat(int x, int y, int w, int h, uint16_t px);
        const uint32_t c = r->rect.rgb;
        if (!(r->rect.xy & 0x07FF07FFu) &&
            gsb_fog_flat(320, 256, r->rect.w, r->rect.h, (uint16_t)((c >> 3 & 31) | (c >> 11 & 31) << 5 | (c >> 19 & 31) << 10 | (s_rs.mask_set ? 0x8000 : 0)))) {
            ++s_prims;
            return;
        }
    }
    RasterState keep = s_rs;
    g_gs_dropped = 0;
    gsb_set_mirrored((s_disp_mode & 0x10) != 0);
    uint32_t tg = prof_now();
    if (poly) gsb_poly(&s_rs, &r->poly);
    else gsb_rect_rec(&s_rs, &r->rect);
    prof_add(PROF_GSB, tg);
    gsb_set_mirrored(0);
    if (g_gs_dropped) {
        ++g_soft_draws[!poly];
        RasterState *rs = &keep;
#else
    {
        RasterState *rs = &s_rs;
#endif
        uint32_t w[16];
        if (poly) gs_poly_words(&r->poly, w);
        else gs_rect_words(&r->rect, w);
        uint32_t t0 = prof_now();
        if (poly) raster_polygon(rs, w);
        else raster_rect(rs, w);
        prof_add(PROF_RASTER,t0);
#ifdef AC3_GS
        gsb_vram_written(keep.clip_x0, keep.clip_y0, keep.clip_x1 - keep.clip_x0 + 1, keep.clip_y1 - keep.clip_y0 + 1);
#endif
    }
    ++s_prims;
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
#ifdef AC3_GS
    gsb_fill((int)x, (int)y, (int)w, (int)h, c & 0xFFFFFF, gs_only);
#endif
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
#ifdef AC3_GS
    { void gsb_note_fog_copy(int, int, int, int, int, int);
      gsb_note_fog_copy((int)sx, (int)sy, (int)dx, (int)dy, (int)w, (int)h); }
    { int gsb_fog_copy(int, int, int, int, int, int);                 /* (the terrain's palettes: noted, no pixel moves) */
      if (gsb_fog_copy((int)sx, (int)sy, (int)dx, (int)dy, (int)w, (int)h)) return; }
    { void gsb_note_copy_dest(int x, int y, int w, int h); gsb_note_copy_dest((int)dx, (int)dy, (int)w, (int)h); }
    ee = !gsb_copy((int)sx, (int)sy, (int)dx, (int)dy, (int)w, (int)h, (int)(s_mask_bits & 1));   /* GS-drawn source: EE copy stays stale */
#endif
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
#ifdef AC3_GS
    if (upload) gsb_note_image((int)s_x0, (int)s_y0, (int)s_w, (int)s_h);   /* (the image cache's registry) */
    else gsb_sync_ee((int)s_x0, (int)s_y0, (int)s_w, (int)s_h);
#endif
}

static inline void apply_draw_state(GsDrawState state)
{
    switch (state.reg) {
        case GS_DRAW_PAGE:
            s_texpage = state.value & 0x3FFF;
            gpu_set_texpage(&s_rs, s_texpage);
            s_rs.flip_x = (state.value >> 12) & 1; s_rs.flip_y = (state.value >> 13) & 1;
#ifdef AC3_GS
            gsb_set_dither((int)((state.value >> 9) & 1));
#endif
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
#ifdef AC3_GS
    if (!(s_disp_mode & 0x10)) gsb_display_start(s_disp_start);
#endif
}
/* mode: bits 0-1 the width (256, 320, 512, 640), 0x40: 368; 0x24 480 lines
 * interlaced; 0x10 24-bit pixels */
void gpu_display_mode(uint32_t mode)
{
    if (s_disp_mode != (mode & 0xFF)) rt_log("gpu: display mode %02X\n", (unsigned)(mode & 0xFF));
    s_disp_mode = mode & 0xFF;
#ifdef AC3_GS
    gsb_set_depth24((s_disp_mode & 0x10) != 0);
#endif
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
        if (fast_forward()) ++s_prims;
        else submit_shape(&r);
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
void gpu_draw_env(const GsDrawEnv *e)
{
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
    if (fast_forward()) ++s_prims;
    else submit_shape(&r);
}

#include "gpu/draw_tables.c"
static void draw_records(uint32_t start, uint32_t count);
static void draw_packet(uint32_t addr, uint32_t n);
#include "gpu/gpu_hooks.c"

/* The GTE's per-vertex notes (sub-pixel fractions, terrain depth) are kept
 * for the list being drawn: a new generation after each list. */
__attribute__((weak)) void gte_subpixel_frame(void) {}
/* Guest address of the packet command being drawn (0: none); the GS backend
 * finds its sub-pixel fractions by it. */
uint32_t g_gpu_cmd_addr;
#if defined(AC3_TEST_SCRIPT) && defined(AC3_GS)
/* Test builds: VRAMDUMP.TXT in the game folder lists fields ("6600" per
 * line); the VRAM is written after the first list drawn at or past each. */
void gsb_debug_dump_vram(unsigned n);
uint32_t psx_field_count(void);
FILE *storage_open_mode(const char *name, const char *mode);
static void debug_vram_dumps(void)
{
    static int loaded; static unsigned at[16]; static int n, next;
    if (!loaded) {
        loaded = 1;
        FILE *f = storage_open_mode("VRAMDUMP.TXT", "r");
        if (f) { unsigned v; while (n < 16 && fscanf(f, "%u", &v) == 1) at[n++] = v; fclose(f); }
    }
    extern int debug_dump_ready(void) __attribute__((weak));   /* (pad.c: an even game frame) */
    static unsigned waited;
    if (next < n && psx_field_count() >= at[next] && (!debug_dump_ready || debug_dump_ready() || ++waited > 4)) {
        waited = 0;
        WALK_TRACE("# the dump (field %u)", (unsigned)psx_field_count());
        gsb_debug_dump_vram(at[next]);
        extern void debug_dump_ram(unsigned) __attribute__((weak));   /* (game/platform/ps2/pad.c: guest RAM, for asset work) */
        if (debug_dump_ram) debug_dump_ram(at[next]);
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

/* one-texel rectangles, each as its own */
static void draw_dots(const GsDots *d)
{
    const uint32_t *w = gr_words_at(d->at, 2 * d->n);
    GsRec dot = { .kind = GR_RECT };
    for (uint32_t i = 0; w && i < d->n; ++i, w += 2) {
        dot.rect.op = (uint8_t)(w[0] >> 24); dot.rect.rgb = w[0] & 0xFFFFFF; dot.rect.xy = w[1];
        submit_shape(&dot);
    }
}

static void draw_line(const GsLine *l)
{
    const int g = (l->op & 0x10) != 0, semi = (l->op & 0x02) != 0;
    const uint32_t c0 = l->rgb[0] | (uint32_t)l->op << 24;
    LINE(&s_rs, c0, l->xy[0], g ? l->rgb[1] : c0, l->xy[1], g, semi);
    s_prims++;
}

static void draw_record(const GsRec *r)
{
    switch (r->kind) {
    case GR_STATE: apply_draw_state(r->state); return;
    case GR_FILL: case GR_COPY: case GR_UPLOAD: draw_transfer(r); return;
    }
    if (fast_forward()) { s_prims++; return; }
    switch (r->kind) {
    case GR_DOTS: draw_dots(&r->dots); return;
    case GR_LINE: draw_line(&r->line); return;
    case GR_WORLD_QUAD:
#ifdef AC3_GS
        {
            void gsb_world_quad(RasterState *rs, const GsWorldQuad *q);
            gsb_set_mirrored((s_disp_mode & 0x10) != 0);
            gsb_world_quad(&s_rs, &r->quad);
            gsb_set_mirrored(0);
        }
#endif
        s_prims++;
        return;
    default: submit_shape(r); return;
    }
}
static void draw_records(uint32_t start, uint32_t count)
{
    g_gpu_cmd_addr = 0;             /* (records carry their own fractions) */
    for (const GsRec *r = &s_gr[start], *end = r + count; r < end; ++r) draw_record(r);
}

/* ---- the menus' packets ----
 * n command words behind the tag at addr: whole primitives, state, fills,
 * copies and small uploads, each made a record and drawn. */
static void draw_packet(uint32_t addr, uint32_t n)
{
    const uint32_t *ram = (const uint32_t *)g_ram, first = ((addr & 0x1FFFFC) >> 2) + 1;
    uint32_t w[256 + 4] = { 0 };
    WALK_TRACE("pkt %06X n%u %08X", (unsigned)(addr & 0xFFFFFF), (unsigned)n, n ? (unsigned)ram[first & 0x7FFFF] : 0u);
    for (uint32_t i = 0; i < n; ++i) w[i] = ram[(first + i) & 0x7FFFF];
    for (uint32_t i = 0; i < n; ) {
        const uint32_t op = w[i] >> 24;
        GsRec r;
        if (op >= 0x40 && op < 0x60) {                  /* a line, or several */
            const uint32_t g = (op >> 4) & 1;
            r.kind = GR_LINE; r.line.op = (uint8_t)(op & ~8u);
            r.line.rgb[1] = w[i] & 0xFFFFFF; r.line.xy[1] = w[i + 1];
            i += 2;
            do {
                if ((op & 8) && (w[i] & 0xF000F000u) == 0x50005000u) { ++i; break; }
                r.line.rgb[0] = r.line.rgb[1]; r.line.xy[0] = r.line.xy[1];
                if (g) r.line.rgb[1] = w[i++] & 0xFFFFFF;
                r.line.xy[1] = w[i++];
                draw_record(&r);
            } while ((op & 8) && i < n);
            continue;
        }
        if (gs_rec_from_words(&r, w + i)) {
            const uint32_t textured = (op >> 2) & 1, corners = op & 8 ? 4 : 3;
            g_gpu_cmd_addr = (addr + 4 + 4 * i) & 0xFFFFFF;
            draw_record(&r);
            g_gpu_cmd_addr = 0;
            i += r.kind == GR_STATE ? 1 : r.kind == GR_RECT ? 2 + textured + !(op & 0x18)
                                        : corners * (1 + textured) + (op & 0x10 ? corners : 1);
        } else if (op == 0x02) { fill_region(w[i], w[i + 1], w[i + 2]); i += 3; }
        else if (op >= 0x80 && op < 0xA0) { copy_region(w[i + 1], w[i + 2], w[i + 3]); i += 4; }
        else if (op >= 0xA0 && op < 0xC0) {
            const uint32_t pixels = gs_upload_pixels(w[i + 2]), k = (pixels + 1) / 2;
            if (i + 3 + k > n) { ++g_transfer_lost; return; }
            upload_inline(w[i + 1], w[i + 2], w + i + 3, pixels);
            i += 3 + k;
        } else ++i;                                     /* (nothing, or a cache clear) */
    }
}

#ifndef _EE
static void dump_screen(uint32_t frame)
{
    static const int widths[4] = { 256, 320, 512, 640 };
    int w = (s_disp_mode & 0x40) ? 368 : widths[s_disp_mode & 3];
    int h = (s_disp_mode & 0x24) == 0x24 ? 480 : 240;
    int x0 = (int)(s_disp_start & 0x3FF), y0 = (int)((s_disp_start >> 10) & 0x1FF);
    char name[64];
    snprintf(name, sizeof name, "screen_%05" PRIu32 ".ppm", frame);
    FILE *f = fopen(name, "wb");
    if (!f) return;
    fprintf(f, "P6\n%d %d\n255\n", w, h);
    int depth24 = (s_disp_mode & 0x10) != 0;              /* 24-bit display (FMVs) */
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            uint8_t rgb[3];
            if (depth24) {
                for (int k = 0; k < 3; k++) {             /* byte (3x+k) of the row, halfword-packed */
                    int byte = x * 3 + k;
                    uint16_t hw = vram_get((uint32_t)(x0 + byte / 2), (uint32_t)(y0 + y));
                    rgb[k] = (uint8_t)(byte & 1 ? hw >> 8 : hw);
                }
            } else {
                uint16_t p = vram_get((uint32_t)(x0 + x), (uint32_t)(y0 + y));
                rgb[0] = (uint8_t)((p & 31) << 3); rgb[1] = (uint8_t)(((p >> 5) & 31) << 3); rgb[2] = (uint8_t)(((p >> 10) & 31) << 3);
            }
            fwrite(rgb, 1, 3, f);
        }
    fclose(f);
}

static void dump_vram(uint32_t frame)
{
    char name[64];
    snprintf(name, sizeof name, "vram_%05" PRIu32 ".ppm", frame);
    FILE *f = fopen(name, "wb");
    if (!f) return;
    fprintf(f, "P6\n%d %d\n255\n", VRAM_W, VRAM_H);
    for (int i = 0; i < VRAM_W * VRAM_H; i++) {
        uint16_t p = g_vram[i];
        uint8_t rgb[3] = { (uint8_t)((p & 31) << 3), (uint8_t)(((p >> 5) & 31) << 3), (uint8_t)(((p >> 10) & 31) << 3) };
        fwrite(rgb, 1, 3, f);
    }
    fclose(f);
}
#endif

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
#ifndef _EE
    static int every = -1;
    if (every < 0) { const char *e = getenv("AC3_VRAM_DUMP"); every = e ? atoi(e) : 0; }
    if (every > 0 && s_frame % (uint32_t)every == 0) dump_vram(s_frame);
    { static int ram_at = -1;
      if (ram_at < 0) { const char *e = getenv("AC3_RAM_DUMP"); ram_at = e ? atoi(e) : 0; }
      if (ram_at && s_frame == (uint32_t)ram_at) { FILE *f = fopen("ram.bin", "wb"); if (f) { fwrite(g_ram, 1, 0x200000, f); fclose(f); } } }
    static int severy = -1;
    if (severy < 0) { const char *e = getenv("AC3_SCREEN_DUMP"); severy = e ? atoi(e) : 0; }
    if (severy > 0 && s_frame % (uint32_t)severy == 0 && !s_disp_off) dump_screen(s_frame);
#endif
#if defined(AC3_CALLGRIND) && !defined(_EE)
    {   /* host profiling: collect only frames [AC3_CG_FROM, AC3_CG_TO), then exit */
        static int from = -1, to;
        if (from < 0) { const char *e = getenv("AC3_CG_FROM"); from = e ? atoi(e) : 0; e = getenv("AC3_CG_TO"); to = e ? atoi(e) : 0; }
        if (from && s_frame == (uint32_t)from) { CALLGRIND_ZERO_STATS; CALLGRIND_START_INSTRUMENTATION; }
        if (to && s_frame == (uint32_t)to) { CALLGRIND_STOP_INSTRUMENTATION; exit(0); }
    }
#endif
    display_present(s_disp_start, s_disp_mode, s_disp_off);
    prof_frame();
    s_prims = s_uploads = s_fills = 0;
}

