#include <stdio.h>
/* PS1 GPU front end: GPUSTAT, GP0/GP1 packet parsing, VRAM transfers, DMA2.
 *
 * Primitives are drawn by the reference software rasteriser (gpu_raster.c)
 * into a 1024x512x16 VRAM model. Host builds can dump VRAM (AC3_VRAM_DUMP=N)
 * or the visible display area (AC3_SCREEN_DUMP=N) every N frames.
 */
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
static int s_pl_gouraud, s_pl_semi, s_pl_have_color;
static uint32_t s_pl_c, s_pl_xy, s_pl_next_c;
static uint32_t s_cmd[16];
int g_direct_packets = 1;
int g_ordered_queue = 1;
uint32_t g_ordered_state, g_ordered_lines, g_ordered_runs, g_ordered_changed;
uint32_t g_buffered_kind[8];  /* high three opcode bits, completed commands only */
uint32_t g_render_route[6]; /* direct, buffered, polygon, rect, line, words */

static int      s_cmd_len, s_cmd_need;
static uint32_t s_texpage, s_draw_area_tl, s_draw_area_br, s_draw_offset, s_mask_bits, s_tex_window;
static uint32_t s_disp_start, s_disp_mode, s_hrange, s_vrange, s_dma_dir;
static int      s_disp_off = 1, s_odd, s_irq;
static uint32_t s_gpuread;

/* image transfer state (A0 CPU->VRAM, C0 VRAM->CPU) */
static int      s_xfer;                /* 0 none, 1 to VRAM, 2 from VRAM */
static uint32_t s_x0, s_y0, s_w, s_h, s_px;
static uint32_t s_ux, s_uy;            /* CPU -> VRAM write position (no per-pixel divide) */
static int      s_polyline;

/* per-frame statistics */
static uint32_t s_frame, s_prims, s_uploads, s_fills;

static uint16_t vram_get(uint32_t x, uint32_t y) { return vram_px((int)x, (int)y); }

/* CPU -> VRAM transfers arrive a pixel pair at a time; they are kept here
 * and stored in bands of whole rows. */
#define LD_PIX 16384
static uint16_t s_ld[LD_PIX] __attribute__((aligned(16)));
static uint32_t s_ld_row0;                 /* the band's first row (of the transfer) */
static void ld_flush(void)
{
    if (s_uy > s_ld_row0) vram_store((int)s_x0, (int)(s_y0 + s_ld_row0), (int)s_w, (int)(s_uy - s_ld_row0), s_ld, (int)s_w);
    s_ld_row0 = s_uy;
}
static inline uint32_t ld_rows(void) { return LD_PIX / s_w; }

void gpu_set_texpage(RasterState *rs, uint32_t tp)
{
    rs->tp_x = (int)(tp & 15) * 64;
    rs->tp_y = (int)((tp >> 4) & 1) * 256;
    rs->semi_mode = (int)((tp >> 5) & 3);
    rs->tp_depth = (int)((tp >> 7) & 3);
}

static int gp0_length(uint32_t w)
{
    uint32_t op = w >> 24;
    if (op >= 0x20 && op < 0x40) {                     /* polygon */
        int n = (op & 0x08) ? 4 : 3, tex = (op & 0x04) != 0, g = (op & 0x10) != 0;
        return 1 + n + (tex ? n : 0) + (g ? n - 1 : 0);
    }
    if (op >= 0x40 && op < 0x60) {                     /* line / polyline */
        s_polyline = (op & 0x08) != 0;
        return (op & 0x10) ? 4 : 3;                    /* first segment; polylines continue below */
    }
    if (op >= 0x60 && op < 0x80) {                     /* rectangle */
        int size = (op >> 3) & 3, tex = (op & 0x04) != 0;
        return 2 + (tex ? 1 : 0) + (size == 0 ? 1 : 0);
    }
    if (op >= 0x80 && op < 0xA0) return 4;            /* VRAM -> VRAM */
    if (op >= 0xA0 && op < 0xE0) return 3;            /* CPU <-> VRAM header */
    if (op == 0x02) return 3;                         /* fill rectangle */
    return 1;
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

#ifndef _EE
static uint32_t s_trace_frame = 0xFFFFFFFFu;
static void trace_cmd(void)
{
    if (s_trace_frame == 0xFFFFFFFFu) { const char *e = getenv("AC3_GP0_TRACE"); s_trace_frame = e ? (uint32_t)atoi(e) : 0xFFFFFFFEu; }
    if (s_frame != s_trace_frame && s_frame != s_trace_frame + 1) return;
    { const char *w = getenv("AC3_GP0_WATCH_ROWS");                 /* "y0,y1": report commands that changed those rows */
      static uint32_t last; if (w) { int a = 0, b = 0; sscanf(w, "%d,%d", &a, &b); uint32_t h = 0;
        for (int y = a; y <= b; y++) for (int x = 0; x < 1024; x++) h = h * 31 + g_vram[y * VRAM_W + x];
        if (h != last) rt_log("gp0 rows %d..%d changed before this command\n", a, b);
        last = h; } }
    char line[256]; int n = snprintf(line, sizeof line, "gp0[%" PRIu32 "]", s_frame);
    for (int i = 0; i < s_cmd_len && n < 240; i++) n += snprintf(line + n, sizeof line - n, " %08" PRIX32, s_cmd[i]);
    rt_log("%s\n", line);
}
#else
static void trace_cmd(void) {}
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
    if (g_gs_dropped) { ++g_render_route[4]; raster_line(&keep, c0, xy0, c1, xy1, gouraud, semi);
        gsb_vram_written(keep.clip_x0, keep.clip_y0, keep.clip_x1 - keep.clip_x0 + 1, keep.clip_y1 - keep.clip_y0 + 1); }
}
#define LINE gs_line
#else
#define LINE raster_line
#endif

uint32_t g_gp0_cyc[8], g_gp0_cnt[8], g_ll_cyc;
static void exec_gp0_impl(const uint32_t *cmd);
#if defined(_EE) && defined(AC3_PROF_NATIVE)
extern uint32_t g_gpu_cmd_addr;
uint32_t g_exec_by_pass[Z_COUNT + 1][2];   /* emulated primitives per pass that made them: cycles, count */
uint32_t g_exec_by_op[8][2];
#endif
static void exec_gp0(void)
{
    ZONE(Z_G_EXEC);
#if defined(_EE) && defined(AC3_PROF_NATIVE)
    extern u32 g_zone_packet_range[][2];
    const uint32_t ec0 = zone_now();
    struct ExecTail { uint32_t c0, op; };
    void exec_tail(struct ExecTail *t) {
        int z = Z_COUNT;
        for (int k = 0; k < Z_COUNT; k++)
            if (g_gpu_cmd_addr >= g_zone_packet_range[k][0] && g_gpu_cmd_addr < g_zone_packet_range[k][1]) { z = k; break; }
        const uint32_t d = zone_now() - t->c0;
        g_exec_by_pass[z][0] += d; g_exec_by_pass[z][1]++;
        const uint32_t op = t->op;
        const int c = op < 0x20 ? 0 : op < 0x40 ? (op & 0x08 ? 2 : 1) : op < 0x60 ? 3 : op < 0x80 ? 4 : op < 0xE0 ? 5 : 6;
        g_exec_by_op[c][0] += d; g_exec_by_op[c][1]++;
    }
    struct ExecTail et __attribute__((cleanup(exec_tail))) = { ec0, s_cmd[0] >> 24 };
#endif
    PROF_D(uint32_t t0 = prof_now(); uint32_t op = s_cmd[0] >> 24;)
    ++g_render_route[1];
#ifndef AC3_NO_LOG
    ++g_buffered_kind[s_cmd[0] >> 29];
#endif
    exec_gp0_impl(s_cmd);
    PROF_D(int c = op < 0x20 ? 0 : op < 0x40 ? 1 : op < 0x60 ? 2 : op < 0x80 ? 3 : op < 0xE0 ? 4 : 5;
           g_gp0_cyc[c] += prof_now() - t0; g_gp0_cnt[c]++;)
}
#ifdef AC3_HUD_SKIP
static int s_in_hud;
#endif
/* Ordered command sink. Both native producers and still-mutable templates
 * reach GS as typed draws. Preserve original words for a software target
 * if supplied, synthesizing them only for a native record on that target. */
static inline void submit_shape(const GsRec *r, const uint32_t *raw)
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
    PROF_IN(3);
    if (poly) gsb_poly(&s_rs, &r->poly);
    else gsb_rect_rec(&s_rs, &r->rect);
    PROF_OUT();
    prof_add(PROF_GSB, tg);
    gsb_set_mirrored(0);
    if (g_gs_dropped) {
        ++g_render_route[poly ? 2 : 3];
        RasterState *rs = &keep;
#else
    {
        RasterState *rs = &s_rs;
#endif
        uint32_t w[16];
        if (!raw) {
            if (poly) gs_poly_words(&r->poly,w);
            else gs_rect_words(&r->rect,w);
            raw = w;
        }
        uint32_t t0 = prof_now();
        if (poly) raster_polygon(rs, raw);
        else raster_rect(rs, raw);
        prof_add(PROF_RASTER,t0);
#ifdef AC3_GS
        gsb_vram_written(keep.clip_x0, keep.clip_y0, keep.clip_x1 - keep.clip_x0 + 1, keep.clip_y1 - keep.clip_y0 + 1);
#endif
    }
    ++s_prims;
}

static inline void submit_draw(const uint32_t *cmd, uint32_t op)
{
#ifdef AC3_HUD_SKIP
    if (s_in_hud) return;
#endif
    if (op < 0x40 || op >= 0x60) {
        GsRec r;
        if (gs_rec_from_words(&r,cmd)) submit_shape(&r,cmd);
        return;
    }
    const int g = (op & 0x10) != 0, semi = (op & 0x02) != 0;
    if (g) LINE(&s_rs, cmd[0], cmd[1], cmd[2], cmd[3], 1, semi);
    else LINE(&s_rs, cmd[0], cmd[1], cmd[0], cmd[2], 0, semi);
    if (op & 0x08) {
        s_pl_gouraud = g; s_pl_semi = semi; s_pl_have_color = 0;
        s_pl_c = g ? cmd[2] : cmd[0];
        s_pl_xy = g ? cmd[3] : cmd[2];
    }
    ++s_prims;
}

/* Both the compatibility parser and native records use the same GS
 * ownership, fog, overlap, mask and image-cache rules. */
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

static void begin_image(uint32_t op, uint32_t dest, uint32_t size)
{
    s_x0 = dest & 0x3FF; s_y0 = (dest >> 16) & 0x1FF;
    s_w = ((size - 1) & 0x3FF) + 1; s_h = (((size >> 16) - 1) & 0x1FF) + 1;
    s_px = 0; s_ux = 0; s_uy = 0; s_ld_row0 = 0;
    s_xfer = (op < 0xC0) ? 1 : 2;
#ifdef AC3_GS
    if (s_xfer == 2) gsb_sync_ee((int)s_x0, (int)s_y0, (int)s_w, (int)s_h);   /* VRAM -> CPU */
#endif
    if (s_xfer == 1) s_uploads++;
#ifdef AC3_GS
    if (s_xfer == 1) gsb_note_image((int)s_x0, (int)s_y0, (int)s_w, (int)s_h);   /* (an image: the image cache's registry) */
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

static void exec_gp0_impl(const uint32_t *cmd)
{
    uint32_t op = cmd[0] >> 24;
    trace_cmd();
#ifdef AC3_HUD_SKIP
    if (s_in_hud && op >= 0x20 && op < 0x80) return;
#endif
    if (((op >= 0x20 && op < 0x80)) && fast_forward()) {     /* primitives only: VRAM state stays exact */
        if (op >= 0x40 && op < 0x60 && (op & 0x08)) { s_pl_gouraud = (op & 0x10) != 0; s_pl_have_color = 0; }
        s_prims++;
        return;
    }
    if (op == 0x02) {
        fill_region(cmd[0], cmd[1], cmd[2]);
    } else if (op >= 0x20 && op < 0x80) {
        submit_draw(cmd,op);
    } else if (op >= 0x80 && op < 0xA0) {              /* VRAM -> VRAM copy */
        copy_region(cmd[1], cmd[2], cmd[3]);
    } else if (op >= 0xA0 && op < 0xE0) {
        begin_image(op, cmd[1], cmd[2]);
    } else if (op >= 0xe1 && op <= 0xe6) {
        apply_draw_state(gs_state_decode(cmd[0]));
    } else switch (op) {
        case 0x1F: s_irq = 1; irq_raise(RT_IRQ_GPU); break;
        default: break;                                /* 00 nop, 01 clear cache */
    }
}

extern uint32_t g_prof_gp0;
static void gp0(uint32_t w)
{
    g_prof_gp0++;
    if (s_xfer == 1) {                                 /* pixel data for CPU -> VRAM */
        uint32_t total = s_w * s_h;
        for (int k = 0; k < 2 && s_px < total; k++, s_px++) {
            s_ld[(s_uy - s_ld_row0) * s_w + s_ux] = (uint16_t)(w >> (16 * k));
            if (++s_ux == s_w) { s_ux = 0; s_uy++; if (s_uy - s_ld_row0 == ld_rows()) ld_flush(); }
        }
        if (s_px >= total) {
            s_xfer = 0;
            ld_flush();
        }
        return;
    }
    if (s_polyline && s_cmd_len >= s_cmd_need) {                /* polyline continues until terminator */
        if ((w & 0xF000F000u) == 0x50005000u) { s_polyline = 0; s_cmd_len = 0; return; }
        if (s_pl_gouraud && !s_pl_have_color) { s_pl_next_c = w; s_pl_have_color = 1; return; }
        uint32_t c = s_pl_gouraud ? s_pl_next_c : s_pl_c;
        LINE(&s_rs, s_pl_c, s_pl_xy, c, w, s_pl_gouraud, s_pl_semi);
        s_pl_c = c; s_pl_xy = w; s_pl_have_color = 0;
        return;
    }
    if (s_cmd_len == 0) s_cmd_need = gp0_length(w);
    s_cmd[s_cmd_len++] = w;
    if (s_cmd_len >= s_cmd_need) {
        exec_gp0();
        if (!s_polyline) s_cmd_len = 0;
    }
}

static void gp1(uint32_t w)
{
    switch (w >> 24) {
    case 0x00: s_disp_off = 1; s_dma_dir = 0; s_cmd_len = 0; s_xfer = 0; s_texpage = 0; break;
    case 0x01: s_cmd_len = 0; s_xfer = 0; s_polyline = 0; break;
    case 0x02: s_irq = 0; break;
    case 0x03: s_disp_off = w & 1; break;
    case 0x04: s_dma_dir = w & 3; break;
    case 0x05:
        s_disp_start = w & 0x7FFFF;
#ifdef AC3_GS
        if (!(s_disp_mode & 0x10)) gsb_display_start(s_disp_start);
#endif
        break;
    case 0x06: if (s_hrange != (w & 0xFFFFFF)) rt_log("gpu: hrange %u..%u\n", (unsigned)(w & 0xFFF), (unsigned)((w >> 12) & 0xFFF)); s_hrange = w & 0xFFFFFF; break;
    case 0x07: if (s_vrange != (w & 0xFFFFF)) rt_log("gpu: vrange %u..%u\n", (unsigned)(w & 0x3FF), (unsigned)((w >> 10) & 0x3FF)); s_vrange = w & 0xFFFFF; break;
    case 0x08: if (s_disp_mode != (w & 0xFF)) rt_log("gpu: display mode %02X\n", (unsigned)(w & 0xFF)); s_disp_mode = w & 0xFF;
#ifdef AC3_GS
        gsb_set_depth24((s_disp_mode & 0x10) != 0);
#endif
        break;
    case 0x10:
        switch (w & 7) {
        case 2: s_gpuread = s_tex_window; break;
        case 3: s_gpuread = s_draw_area_tl; break;
        case 4: s_gpuread = s_draw_area_br; break;
        case 5: s_gpuread = s_draw_offset; break;
        case 7: s_gpuread = 2; break;                  /* GPU version */
        }
        break;
    }
}

static uint32_t gpustat(void)
{
    uint32_t st = s_texpage & 0x7FF;
    st |= (s_mask_bits & 3) << 11;
    st |= (s_disp_mode & 0x3F) << 17;
    st |= ((s_disp_mode >> 6) & 1) << 16;
    st |= (uint32_t)s_disp_off << 23;
    st |= (uint32_t)s_irq << 24;
    st |= 1u << 26;                                    /* ready for command */
    st |= (uint32_t)(s_xfer == 2) << 27;               /* ready to send VRAM to CPU */
    st |= 1u << 28;                                    /* ready for DMA block */
    st |= s_dma_dir << 29;
    st |= (uint32_t)s_odd << 31;
    if (s_dma_dir == 1 || s_dma_dir == 2) st |= 1u << 25;
    if (s_dma_dir == 3) st |= (uint32_t)(s_xfer == 2) << 25;
    return st;
}

uint32_t gpu_read(uint32_t port)
{
    if (port == 4) return gpustat();
    if (s_xfer == 2) {
        uint32_t v = 0;
        for (int k = 0; k < 2 && s_px < s_w * s_h; k++, s_px++)
            v |= (uint32_t)vram_get(s_x0 + s_px % s_w, s_y0 + s_px / s_w) << (16 * k);
        if (s_px >= s_w * s_h) s_xfer = 0;
        return v;
    }
    return s_gpuread;
}

void gpu_write(uint32_t port, uint32_t value)
{
    if (port == 0) gp0(value); else gp1(value);
}

/* Bulk CPU -> VRAM pixel data (DMA2 block mode during an A0h transfer):
 * row runs copied straight from guest RAM. */
static uint32_t xfer_bulk(uint32_t addr, uint32_t words)
{
    static uint32_t chunk[512];
    uint32_t used = 0, total = s_w * s_h;
    while (used < words && s_xfer == 1) {
        uint32_t want = (total - s_px + 1) / 2;              /* words this transfer still needs */
        uint32_t k = words - used;
        if (k > want) k = want;
        if (k > 512) k = 512;
        ram_read_block(addr + 4 * used, chunk, k);
        used += k;
        g_prof_gp0 += k;
        const uint16_t *h = (const uint16_t *)chunk;
        uint32_t avail = k * 2;
        if (avail > total - s_px) avail = total - s_px;
        while (avail) {
            uint32_t run = s_w - s_ux;
            if (run > avail) run = avail;
            memcpy(&s_ld[(s_uy - s_ld_row0) * s_w + s_ux], h, run * 2);
            h += run; avail -= run; s_px += run; s_ux += run;
            if (s_ux == s_w) { s_ux = 0; s_uy++; if (s_uy - s_ld_row0 == ld_rows()) ld_flush(); }
        }
        if (s_px >= total) {
            s_xfer = 0;
            ld_flush();
        }
    }
    return used;
}

#ifdef AC3_NATIVE_PS2
int g_native_images;
uint32_t g_image_calls[5]; /* load, store, move, clear, busy */

/* The upload path retains the usual band boundaries, hence the same
 * cache invalidations. Use the existing aligned scratch as the only
 * staging buffer. Guest DMA wraps on a word boundary, but a band may
 * have an odd pixel count. Split the byte range, never round a band. */
static void image_bands(uint32_t addr, int upload)
{
    uint32_t at = addr & (PSX_RAM_SIZE - 4u);
    const uint32_t rows = ld_rows();
    while (s_uy < s_h) {
        const uint32_t h = s_h - s_uy < rows ? s_h - s_uy : rows;
        const uint32_t pixels = h * s_w, bytes = 2 * pixels;
        const uint32_t first = bytes < PSX_RAM_SIZE - at ? bytes : PSX_RAM_SIZE - at;
        uint8_t *band = (uint8_t *)s_ld;
        if (upload) {
            memcpy(band, g_ram + at, first);
            if (first < bytes) memcpy(band + first, g_ram, bytes - first);
        } else {
            vram_read(s_x0, s_y0 + s_uy, s_w, h, s_ld, s_w);
            memcpy(g_ram + at, band, first);
            if (first < bytes) memcpy(g_ram, band + first, bytes - first);
        }
        at = (at + bytes) & (PSX_RAM_SIZE - 1u);
        s_px += pixels;
        s_uy += h;
        if (upload) ld_flush();
    }
    if (!upload && (s_px & 1u)) memset(g_ram + at, 0, 2);
    s_xfer = 0;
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
        g_prof_gp0 += 5;
    } else {
        const GsRec r = { .kind = GR_RECT, .rect = { .op = 0x60, .rgb = rgb, .xy = xy,
            .w = wh & 1023u, .h = (wh >> 16) & 511u } };
        if (fast_forward()) ++s_prims;
        else submit_shape(&r, NULL);
        apply_draw_state((GsDrawState){GS_DRAW_MIN, tl});
        apply_draw_state((GsDrawState){GS_DRAW_MAX, br});
        apply_draw_state((GsDrawState){GS_DRAW_OFFSET, off});
        g_prof_gp0 += 11;
    }
}

int gpu_immediate_image(GsImageOp op, uint32_t xy, uint32_t wh, uint32_t argument)
{
    if (!g_native_images || (unsigned)op > GI_CLEAR) return 0;
    if (s_cmd_len || s_polyline || s_xfer) { ++g_image_calls[4]; return 0; }
    ++g_image_calls[op];
    if (op == GI_MOVE) {
        copy_region(xy, argument, wh);
        g_prof_gp0 += 4;
    } else if (op == GI_CLEAR) {
        clear_image(xy, wh, argument);
    } else {
        const int upload = op == GI_LOAD;
        begin_image(upload ? 0xa0 : 0xc0, xy, wh);
        const uint32_t t0 = prof_now();
        image_bands(argument, upload);
        g_prof_gp0 += 3 + (upload ? (s_px + 1) / 2 : 0);
        prof_add(PROF_UPLOAD, t0);
    }
    return 1;
}
#endif

/* Drawing state the libgpu layer of the native game needs to restore after
 * an unaligned ClearImage (platform/ps2/gpu.c). */
void gpu_draw_state(uint32_t *texpage, uint32_t *area_tl, uint32_t *area_br, uint32_t *offset)
{
    *texpage = s_texpage; *area_tl = s_draw_area_tl; *area_br = s_draw_area_br; *offset = s_draw_offset;
}

void gpu_dma_block(uint32_t addr, uint32_t words, int to_gpu)
{
    uint32_t t0 = prof_now();
    if (to_gpu && s_xfer == 1) {
        uint32_t used = xfer_bulk(addr, words);
        addr += 4 * used; words -= used;
    }
    for (uint32_t i = 0; i < words; i++) {
        uint32_t a = 0x80000000u | ((addr + 4 * i) & 0x1FFFFC);
        if (to_gpu) gp0(psx_read_word(a));
        else psx_write_word(a, gpu_read(0));
    }
    prof_add(PROF_UPLOAD, t0);
}

#include "gpu/gpu_hooks.c"
#include "gpu/draw_list.c"

/* Guest address of the command being executed from a DMA list (0: none);
 * the GS backend finds the packet's sub-pixel fractions by it. */
uint32_t g_gpu_cmd_addr;
uint32_t g_prof_links;
static void gpu_dma_linked_list_impl(uint32_t addr);
/* The GTE's per-vertex notes (sub-pixel fractions, terrain depth) are kept
 * for the list being drawn: a new generation after each list. */
__attribute__((weak)) void gte_subpixel_frame(void) {}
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
void gpu_dma_linked_list(uint32_t addr) { ZONE(Z_GPU_LIST); PROF_D(uint32_t t0 = prof_now();) PROF_IN(4); gpu_dma_linked_list_impl(addr); gte_subpixel_frame();
#if defined(AC3_TEST_SCRIPT) && defined(AC3_GS)
    debug_vram_dumps();
#endif
 PROF_OUT(); PROF_D(g_ll_cyc += prof_now() - t0;) }

/* the n words of the packet at addr (after its tag), as the GPU takes them
 * (the walk of a guest table, and the draw list's packet items) */
/* Staged uploads and single-link inline images share a synchronous
 * commit. The caller has proved that the payload fits the band. The
 * upper half of the last word of an odd transfer is padding. */
static void upload_inline(uint32_t xy, uint32_t wh, const uint32_t *data, uint32_t pixels)
{
    begin_image(0xa0, xy, wh);
    if (pixels == 1) s_ld[0] = (uint16_t)*data;
    else memcpy(s_ld, data, pixels * sizeof *s_ld);
    s_px = pixels;
    s_uy = s_h;
    s_xfer = 0;
    ld_flush();
}

uint32_t g_live_upload, g_live_single, g_live_stream;

/* Only terminated, complete polylines. A terminator in the middle of
 * a Gouraud colour/position pair stays with the streaming parser. */
static inline uint32_t ordered_line(const uint32_t *p, uint32_t available, uint32_t op)
{
    const int g = !!(op & 16);
    const uint32_t first = g ? 4 : 3;
    uint32_t end = first;
    while (end < available && (p[end] & 0xf000f000u) != 0x50005000u) ++end;
    if (end >= available || (g && (end & 1))) return 0;
    submit_draw(p,op);
    for (uint32_t j=first; j<end; j+=1+g) {
        const uint32_t color = g ? p[j] : p[0], xy = p[j+g];
        LINE(&s_rs,s_pl_c,s_pl_xy,color,xy,g,s_pl_semi);
        s_pl_c = color;
        s_pl_xy = xy;
    }
    ++g_ordered_lines;
    return end + 1;
}

static void walk_packet(uint32_t addr, uint32_t n)
{
    const uint32_t *ram = (const uint32_t *)g_ram;
    WALK_TRACE("pkt %06X n%u %08X", addr & 0xFFFFFF, n, n ? ram[((addr + 4) & 0x1FFFFC) >> 2] : 0);
    for (uint32_t i = 1; i <= n; ) {
        uint32_t w = ram[((addr + 4 * i) & 0x1FFFFC) >> 2];
        /* whole command inside the packet: hand it over at once (same as word by word) */
        if (s_cmd_len == 0 && !s_xfer && !s_polyline) {
            uint32_t op = w >> 24;
#if defined(AC3_NATIVE_PS2) && defined(AC3_GS) && !defined(AC3_PROF_NATIVE) && !defined(AC3_HUD_SKIP)
            /* Consume the live register after hooks and late edits. An
             * in-progress upload, polyline or partial command owns its data. */
            if ((op & 0xe0) == 0xa0 && g_native_images && g_ordered_queue && g_direct_packets) {
                /* A link holds at most 255 words. An inline transfer
                 * can never exceed 504 pixels. Respect the live header,
                 * order and any command after it (notably cache clear).
                 * Leave split, wrapped and partial images to gp0. */
                const uint32_t first = ((addr >> 2) + i) & 0x7ffff;
                const uint32_t left = n-i+1, room = 0x80000-first;
                if (left >= 4 && room >= 4) {
                    const uint32_t *p = ram + first;
                    const uint32_t pixels = gs_upload_pixels(p[2]);
                    const uint32_t len = 3 + (pixels + 1) / 2;
                    if (len <= left && len <= room && pixels <= LD_PIX) {
                        upload_inline(p[1], p[2], p+3, pixels);
                        ++g_live_upload;
                        g_live_single += pixels == 1;
                        ++g_render_route[0];
                        g_render_route[5] += len;
                        g_prof_gp0 += len;
                        i += len;
                        continue;
                    }
                }
                ++g_live_stream;
            }
            if (g_ordered_queue && g_direct_packets && op >= 0xe1 && op <= 0xe6) {
                ++g_render_route[0];
                ++g_render_route[5];
                ++g_prof_gp0;
                ++g_ordered_state;
                trace_cmd();
                apply_draw_state(gs_state_decode(w));
                ++i;
                continue;
            }
            if (g_ordered_queue && g_direct_packets && (op & 0xe8) == 0x48) {
                const uint32_t first = ((addr >> 2) + i) & 0x7ffff;
                const uint32_t left = n-i+1, room = 0x80000-first;
                const uint32_t len = ordered_line(ram+first, left < room ? left : room, op);
                if (len) {
                    ++g_render_route[0];
                    g_render_route[5] += len;
                    g_prof_gp0 += len;
                    i += len;
                    continue;
                }
            }
#endif
            int need = gp0_length(w);
            if (!s_polyline && (op < 0xA0 || op >= 0xE0) && i + (uint32_t)need - 1 <= n) {
                /* The command word is already live. Only wrap the tail
                 * when this command actually straddles guest RAM. */
                const uint32_t first = ((addr >> 2) + i) & 0x7FFFF;
    #if defined(AC3_NATIVE_PS2) && defined(AC3_GS) && !defined(AC3_PROF_NATIVE)
                /* Read at consumption time, after every late edit. IRQ
                 * and image streams retain their parser and ownership. */
                const int draw = op >= 0x20 && op < 0x80;
                const int state = op <= 2 || (op >= 0x80 && op < 0xA0) || (op >= 0xE1 && op <= 0xE6);
                if (g_direct_packets && (draw || (g_ordered_queue && state)) && first + (uint32_t)need <= 0x80000) {
                    ++g_render_route[0];
                    g_render_route[5] += need;
                    g_prof_gp0 += need;
                    g_gpu_cmd_addr = (addr + 4*i) & 0xFFFFFF;
                    if (draw) submit_draw(ram + first, op);
                    else { ++g_ordered_state; exec_gp0_impl(ram + first); }
                    g_gpu_cmd_addr = 0;
                    i += need;
                    continue;
                }
    #endif
                s_cmd[0] = w;
                if (first + (uint32_t)need <= 0x80000) {
                    for (int k = 1; k < need; ++k) s_cmd[k] = ram[first + k];
                } else {
                    for (int k = 1; k < need; ++k) s_cmd[k] = ram[(first + k) & 0x7FFFF];
                }
                s_cmd_need = need; s_cmd_len = need;
                g_prof_gp0 += (uint32_t)need;
                g_gpu_cmd_addr = (addr + 4 * i) & 0xFFFFFF;   /* (packet side channel) */
                exec_gp0();
                g_gpu_cmd_addr = 0;
                if (!s_polyline) s_cmd_len = 0;
                i += (uint32_t)need;
                continue;
            }
        }
        gp0(w);
        i++;
    }
}

/* The guest holds a replayable mirror. A span is authoritative only
 * while its links still match. No shape, tail or payload is cached.
 * Replacement in this directory costs a miss and cannot discard a draw. */
typedef struct { uint32_t count, at[GS_ORDER_MAX]; } OrderedRun;
static OrderedRun s_runs[8];
static inline OrderedRun *order_slot(uint32_t first)
{
    return &s_runs[((first >> 4) ^ (first >> 9) ^ (first >> 12)) & 7];
}
void display_ordered_run(const uint32_t *order, uint32_t count)
{
    if (count < 2 || count > GS_ORDER_MAX) return;
    OrderedRun *r = order_slot(order[0]);
    for (uint32_t i=0; i<count; ++i) r->at[i] = order[i] & 0xffffff;
    r->count = count;
}

static inline const OrderedRun *ordered_match(const uint32_t *ram, uint32_t addr)
{
    OrderedRun *r = order_slot(addr);
    if (!r->count || r->at[0] != (addr & 0xffffff)) return NULL;
    for (uint32_t i=0; i<r->count; ++i) {
        const uint32_t tag = ram[(r->at[i] & 0x1ffffc) >> 2];
        if (!(tag >> 24) || (i+1 < r->count && (tag & 0xffffff) != r->at[i+1])) {
            ++g_ordered_changed;
            r->count = 0;
            return NULL;
        }
    }
    return r;
}

/* Brent cycle detection over visited tags. Consecutive empty table
 * entries skipped by idle_run strictly descend, so test the exit only. */
typedef struct { uint32_t anchor, span, steps; } WalkGuard;
static inline int walk_repeat(WalkGuard *g, uint32_t next)
{
    next &= 0x1ffffc;
    if (next == g->anchor) return 1;
    if (++g->steps == g->span) {
        g->anchor = next;
        g->steps = 0;
        g->span *= 2;
    }
    return 0;
}

static void gpu_dma_linked_list_impl(uint32_t addr)
{
    ZONE(Z_G_WALK);
    const uint32_t start = addr;
    WalkGuard cycle = {addr & 0x1ffffc, 1, 0};
    const uint32_t *ram = (const uint32_t *)g_ram;
    s_in_hud = 0;
    /* Draw environment packets can trigger extra DMA walks in one field.
     * Age the double-buffer registrations once per observed field, never
     * from the VBlank callback itself while a list may be under construction. */
    static uint32_t last_field = ~0u;
    if (last_field != s_frame) {
        last_field = s_frame;
        if (s_hud_lists) s_hud_lists--;
        for (int k = 0; k < FAR_SLOTS; k++) if (s_far[k].lists) s_far[k].lists--;
        for (int k = 0; k < 2; k++) if (s_nears[k].lists) s_nears[k].lists--;
        for (int k = 0; k < 2; k++) if (s_np[k].lists && !--s_np[k].lists) { s_np[k].count = 0; vut_clear(&s_np[k]); }
        if (s_fade_lists && !--s_fade_lists) gsb_set_terrain_fade(0);
    }
    gsb_set_world_z(0); gsb_set_entry(-1); s_world_on = 0; s_walk_pl = NULL;
    if (pool_busy(&s_np[0]) || pool_busy(&s_np[1])) gsb_z_frame();   /* a 3D world frame: a clear Z buffer */
    if (s_hud_lists || s_far[0].lists || s_far[1].lists || s_far[2].lists || s_far[3].lists || pool_busy(&s_np[0]) || pool_busy(&s_np[1])) { s_hooks = 1; hooks_range(); }
    else s_hooks = 0;
    for (int guard = 0; guard < 0x40000; guard++) {
        if (list_top(addr)) {   /* the flight's world: its own list; its first entry's word leads on */
            draw_list_run();
            addr = ram[(s_dl.ot & 0x1FFFFC) >> 2] & 0xFFFFFF;
            if (addr & 0x800000u) return;
        }
        uint32_t hdr = ram[(addr & 0x1FFFFC) >> 2];
        if (s_hooks) {      /* (slow path only while an enhancement hook is on) */
            ZONE(Z_G_HOOK);
            hud_node(addr);
            while (!(hdr & 0xFF800000u) && !list_top(hdr) && ++guard < 0x40000) {
                addr = hdr; if (walk_repeat(&cycle, addr)) goto broken; hdr = ram[(addr & 0x1FFFFC) >> 2];
                if (!hook_idle(addr, hdr)) hud_node(addr);
                else if ((addr & 0x1FFFFC) == (addr & 0xFFFFFF)) {   /* (main RAM, as the table always is) */
                    int steps;
                    addr = idle_run(addr, &hdr, &steps);
                    guard += steps;
                }
            }
        }
        /* empty ordering-table entries: follow them in a tight loop */
        while (!(hdr & 0xFF800000u) && !list_top(hdr) && ++guard < 0x40000) { addr = hdr; if (walk_repeat(&cycle, addr)) goto broken; hdr = ram[(addr & 0x1FFFFC) >> 2]; }
        const OrderedRun *run = g_ordered_queue && (hdr >> 24)
            ? ordered_match(ram,addr) : NULL;
        if (run) {
            ++g_ordered_runs;
            for (uint32_t i=1; i<run->count; ++i) {
                walk_packet(addr,hdr >> 24);
                addr = run->at[i];
                if (++guard >= 0x40000 || walk_repeat(&cycle,addr)) goto broken;
                hdr = ram[(addr & 0x1ffffc) >> 2];
                if (s_hooks) hud_node(addr);
            }
        }
        walk_packet(addr, hdr >> 24);
        if (hdr & 0x800000u) { if (s_hooks) vut_finish(); return; }   /* end marker 0xFFFFFF */
        addr = hdr & 0xFFFFFF;
        if (walk_repeat(&cycle, addr)) goto broken;
    }
broken:
    if (s_hooks) vut_finish();
    {
        static uint32_t faults;
        if (++faults <= 8 || !(faults & 63))
            rt_log("gpu: DMA2 linked list did not terminate start %06X at %06X tag %08X field %u count %u\n",
                   start, addr, ram[(addr & 0x1ffffc) >> 2], s_frame, faults);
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
    s_odd ^= 1;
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

/* ---- draw records (ac3/gs_rec.h) ----
 * A run of records at its place in the list: primitives through the same
 * emission as parsed commands (submit_draw's way: the software rasteriser
 * when drawn outside the targets, the fast-forward skip), drawing state and
 * transfers through the GPU's own handling of them. */
uint32_t g_transfer_direct, g_transfer_stream, g_transfer_lost;

static void draw_transfer(const GsRec *r)
{
    const GsTransfer *t = &r->transfer;
    const uint32_t pixels = r->kind == GR_UPLOAD ? gs_upload_pixels(t->size) : 0;
    const uint32_t n = (pixels + 1) / 2;
    const uint32_t *data = n ? gr_words_at(t->at, n) : NULL;
    if (n && !data) { ++g_transfer_lost; return; }
    g_gpu_cmd_addr = 0;
    if (s_cmd_len || s_polyline || s_xfer || pixels > LD_PIX) {
        ++g_transfer_stream;
        if (r->kind == GR_COPY) { gp0(0x80000000u); gp0(t->source); }
        else gp0(r->kind == GR_UPLOAD ? 0xA0000000u : (0x02000000u | t->color));
        gp0(t->dest);
        gp0(t->size);
        for (uint32_t i = 0; i < n; ++i) gp0(data[i]);
        return;
    }
    ++g_transfer_direct;
    g_prof_gp0 += (r->kind == GR_COPY ? 4 : 3) + n;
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
        submit_shape(&dot, NULL);
    }
}

static void draw_records(uint32_t start, uint32_t count)
{
    g_gpu_cmd_addr = 0;   /* native records carry their own fractions */
    for (const GsRec *r = &s_gr[start], *end = r + count; r < end; ++r) {
        switch (r->kind) {
        case GR_STATE:
            trace_cmd();
            apply_draw_state(r->state);
            continue;
        case GR_FILL: case GR_COPY: case GR_UPLOAD:
            draw_transfer(r);
            continue;
        }
#ifdef AC3_HUD_SKIP
        if (s_in_hud) continue;
#endif
        if (fast_forward()) { s_prims++; continue; }
        if (r->kind == GR_DOTS) { draw_dots(&r->dots); continue; }
        if (r->kind == GR_WORLD_QUAD) {
#ifdef AC3_GS
            void gsb_world_quad(RasterState *rs, const GsWorldQuad *q);
            gsb_set_mirrored((s_disp_mode & 0x10) != 0);
            gsb_world_quad(&s_rs, &r->quad);
            gsb_set_mirrored(0);
#endif
            s_prims++;
            continue;
        }
        if (r->kind == GR_LINE) {
            const int g = (r->line.op & 0x10) != 0, semi = (r->line.op & 0x02) != 0;
            const uint32_t c0 = r->line.rgb[0] | (uint32_t)r->line.op << 24;
            LINE(&s_rs, c0, r->line.xy[0], g ? r->line.rgb[1] : c0, r->line.xy[1], g, semi);
            s_prims++;
            continue;
        }
        submit_shape(r,NULL);
    }
}
