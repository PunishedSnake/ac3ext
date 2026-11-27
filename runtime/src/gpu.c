/* PS1 GPU front end: GPUSTAT, GP0/GP1 packet parsing, VRAM transfers, DMA2.
 *
 * Primitives are drawn by the reference software rasteriser (gpu_raster.c)
 * into a 1024x512x16 VRAM model. Host builds can dump VRAM (AC3_VRAM_DUMP=N)
 * or the visible display area (AC3_SCREEN_DUMP=N) every N frames.
 */
#include <stdlib.h>
#include <string.h>
#if defined(AC3_CALLGRIND) && !defined(_EE)
#include <valgrind/callgrind.h>
#endif
#include "ac3rt.h"
#include "devices.h"
#include "gpu_internal.h"
#include "ac3/zone.h"
#if defined(_EE) && !defined(AC3_SWRAST)
#define AC3_GS 1
#include "gs_backend.h"
#else
static inline void gsb_set_fade(int a) { (void)a; }
static inline void gsb_set_terrain_fade(int c) { (void)c; }
typedef struct { uint32_t w[12]; uint16_t next; uint8_t n, fvalid, fade, band; uint8_t frac[4]; int32_t depth; uint16_t vz[4]; } NativePoly;
#endif

#define VRAM_W 1024
#define VRAM_H 512

uint16_t g_vram[VRAM_W * VRAM_H] __attribute__((aligned(64)));
#define s_vram g_vram
static RasterState s_rs = { .clip_x1 = 1023, .clip_y1 = 511 };
static int s_pl_gouraud, s_pl_semi, s_pl_have_color;
static uint32_t s_pl_c, s_pl_xy, s_pl_next_c;
static uint32_t s_cmd[16];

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

static void vram_put(uint32_t x, uint32_t y, uint16_t v) { s_vram[(y & 511) * VRAM_W + (x & 1023)] = v; }
static uint16_t vram_get(uint32_t x, uint32_t y) { return s_vram[(y & 511) * VRAM_W + (x & 1023)]; }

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
        for (int y = a; y <= b; y++) for (int x = 0; x < 1024; x++) h = h * 31 + s_vram[y * VRAM_W + x];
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
static int draws_on_display(const RasterState *rs)
{
    int x0 = (int)(s_disp_start & 0x3FF), y0 = (int)((s_disp_start >> 10) & 0x1FF);
    int w = 640, h = (s_disp_mode & 0x24) == 0x24 ? 480 : 240;   /* 24-bit rows span up to 1.5x the width */
    return rs->clip_x1 >= x0 && rs->clip_x0 < x0 + w && rs->clip_y1 >= y0 && rs->clip_y0 < y0 + h;
}
static void gs_line(RasterState *rs, uint32_t c0, uint32_t xy0, uint32_t c1, uint32_t xy1, int gouraud, int semi)
{
    if (s_disp_mode & 0x10) {                           /* 24-bit display reads the EE copy */
        RasterState keep = *rs;
        int on = draws_on_display(&keep);
        gsb_set_mirrored(on);
        gsb_line(rs, c0, xy0, c1, xy1, gouraud, semi);
        gsb_set_mirrored(0);
        if (on) raster_line(&keep, c0, xy0, c1, xy1, gouraud, semi);
    } else gsb_line(rs, c0, xy0, c1, xy1, gouraud, semi);
}
#define LINE gs_line
#else
#define LINE raster_line
#endif

uint32_t g_gp0_cyc[8], g_gp0_cnt[8], g_ll_cyc;
static void exec_gp0_impl(void);
static void exec_gp0(void)
{
    ZONE(Z_G_EXEC);
    PROF_D(uint32_t t0 = prof_now(); uint32_t op = s_cmd[0] >> 24;)
    exec_gp0_impl();
    PROF_D(int c = op < 0x20 ? 0 : op < 0x40 ? 1 : op < 0x60 ? 2 : op < 0x80 ? 3 : op < 0xE0 ? 4 : 5;
           g_gp0_cyc[c] += prof_now() - t0; g_gp0_cnt[c]++;)
}
static void exec_gp0_impl(void)
{
    uint32_t op = s_cmd[0] >> 24;
    trace_cmd();
    if (((op >= 0x20 && op < 0x80)) && fast_forward()) {     /* primitives only: VRAM state stays exact */
        if (op >= 0x40 && op < 0x60 && (op & 0x08)) { s_pl_gouraud = (op & 0x10) != 0; s_pl_have_color = 0; }
        s_prims++;
        return;
    }
    if (op == 0x02) {                                  /* fill */
        uint32_t c = s_cmd[0];
        uint16_t px = (uint16_t)(((c >> 3) & 0x1F) | (((c >> 11) & 0x1F) << 5) | (((c >> 19) & 0x1F) << 10));
        uint32_t x = s_cmd[1] & 0x3F0, y = (s_cmd[1] >> 16) & 0x1FF;
        uint32_t w = ((s_cmd[2] & 0x3FF) + 15) & ~15u, h = (s_cmd[2] >> 16) & 0x1FF;
        /* x is 16-aligned and w a multiple of 16: rows of 64-bit stores, wrapping at 1024 / 512 */
        uint64_t pat = px * 0x0001000100010001ull;
        for (uint32_t j = 0; j < h; j++) {
            uint64_t *row = (uint64_t *)&s_vram[((y + j) & 511) * VRAM_W];
            for (uint32_t i = 0; i < w; i += 4) row[((x + i) & 1023) >> 2] = pat;
        }
#ifdef AC3_GS
        gsb_fill((int)x, (int)y, (int)w, (int)h, c & 0xFFFFFF);
#endif
        s_fills++;
    } else if (op >= 0x20 && op < 0x40) {
#ifdef AC3_GS
        if (s_disp_mode & 0x10) {                           /* 24-bit display reads the EE copy */
            RasterState keep = s_rs;
            int on = draws_on_display(&keep);
            gsb_set_mirrored(on);                           /* the EE copy gets the same pixels */
            uint32_t tg = prof_now(); PROF_IN(3); gsb_polygon(&s_rs, s_cmd); PROF_OUT(); prof_add(PROF_GSB, tg);
            gsb_set_mirrored(0);
            if (on) { uint32_t t0 = prof_now(); raster_polygon(&keep, s_cmd); prof_add(PROF_RASTER, t0); }
        } else { uint32_t tg = prof_now(); PROF_IN(3); gsb_polygon(&s_rs, s_cmd); PROF_OUT(); prof_add(PROF_GSB, tg); }
#else
        { uint32_t t0 = prof_now(); raster_polygon(&s_rs, s_cmd); prof_add(PROF_RASTER, t0); }
#endif
        s_prims++;
    } else if (op >= 0x60 && op < 0x80) {
#ifdef AC3_GS
        if (s_disp_mode & 0x10) {
            RasterState keep = s_rs;
            int on = draws_on_display(&keep);
            gsb_set_mirrored(on);
            uint32_t tg = prof_now(); PROF_IN(3); gsb_rect(&s_rs, s_cmd); PROF_OUT(); prof_add(PROF_GSB, tg);
            gsb_set_mirrored(0);
            if (on) { uint32_t t0 = prof_now(); raster_rect(&keep, s_cmd); prof_add(PROF_RASTER, t0); }
        } else { uint32_t tg = prof_now(); PROF_IN(3); gsb_rect(&s_rs, s_cmd); PROF_OUT(); prof_add(PROF_GSB, tg); }
#else
        { uint32_t t0 = prof_now(); raster_rect(&s_rs, s_cmd); prof_add(PROF_RASTER, t0); }
#endif
        s_prims++;
    } else if (op >= 0x40 && op < 0x60) {
        int g = (op & 0x10) != 0, semi = (op & 0x02) != 0;
        if (g) LINE(&s_rs, s_cmd[0], s_cmd[1], s_cmd[2], s_cmd[3], 1, semi);
        else LINE(&s_rs, s_cmd[0], s_cmd[1], s_cmd[0], s_cmd[2], 0, semi);
        if (op & 0x08) {                                   /* polyline: keep the last vertex */
            s_pl_gouraud = g; s_pl_semi = semi; s_pl_have_color = 0;
            s_pl_c = g ? s_cmd[2] : s_cmd[0];
            s_pl_xy = g ? s_cmd[3] : s_cmd[2];
        }
        s_prims++;
    } else if (op >= 0x80 && op < 0xA0) {              /* VRAM -> VRAM copy */
        uint32_t sx = s_cmd[1] & 0x3FF, sy = (s_cmd[1] >> 16) & 0x1FF;
        uint32_t dx = s_cmd[2] & 0x3FF, dy = (s_cmd[2] >> 16) & 0x1FF;
        uint32_t w = ((s_cmd[3] - 1) & 0x3FF) + 1, h = (((s_cmd[3] >> 16) - 1) & 0x1FF) + 1;
        int ee = 1;
#ifdef AC3_GS
        ee = !gsb_copy((int)sx, (int)sy, (int)dx, (int)dy, (int)w, (int)h);   /* GS-drawn source: EE copy stays stale */
#endif
        if (ee) {
            int overlap = sx < dx + w && dx < sx + w && sy < dy + h && dy < sy + h;
            if (!overlap && sx + w <= 1024 && dx + w <= 1024 && sy + h <= 512 && dy + h <= 512)
                for (uint32_t j = 0; j < h; j++)
                    memcpy(&s_vram[((dy + j) & 511) * VRAM_W + dx], &s_vram[((sy + j) & 511) * VRAM_W + sx], w * 2);
            else
                for (uint32_t j = 0; j < h; j++) for (uint32_t i = 0; i < w; i++) vram_put(dx + i, dy + j, vram_get(sx + i, sy + j));
        }
    } else if (op >= 0xA0 && op < 0xE0) {
        s_x0 = s_cmd[1] & 0x3FF; s_y0 = (s_cmd[1] >> 16) & 0x1FF;
        s_w = ((s_cmd[2] - 1) & 0x3FF) + 1; s_h = (((s_cmd[2] >> 16) - 1) & 0x1FF) + 1;
        s_px = 0; s_ux = 0; s_uy = 0;
        s_xfer = (op < 0xC0) ? 1 : 2;
#ifdef AC3_GS
        if (s_xfer == 2) gsb_sync_ee((int)s_x0, (int)s_y0, (int)s_w, (int)s_h);   /* VRAM -> CPU */
#endif
        if (s_xfer == 1) s_uploads++;
    } else switch (op) {
        case 0xE1:
            s_texpage = s_cmd[0] & 0x3FFF;
            gpu_set_texpage(&s_rs, s_texpage);
            s_rs.flip_x = (s_cmd[0] >> 12) & 1; s_rs.flip_y = (s_cmd[0] >> 13) & 1;
#ifdef AC3_GS
            gsb_set_dither((int)((s_cmd[0] >> 9) & 1));
#endif
            break;
        case 0xE2:
            s_tex_window = s_cmd[0] & 0xFFFFF;
            s_rs.tw_mask_x = (int)(s_tex_window & 31); s_rs.tw_mask_y = (int)((s_tex_window >> 5) & 31);
            s_rs.tw_off_x = (int)((s_tex_window >> 10) & 31); s_rs.tw_off_y = (int)((s_tex_window >> 15) & 31);
            break;
        case 0xE3: s_draw_area_tl = s_cmd[0] & 0xFFFFF;
            s_rs.clip_x0 = (int)(s_draw_area_tl & 0x3FF); s_rs.clip_y0 = (int)((s_draw_area_tl >> 10) & 0x1FF); break;
        case 0xE4: s_draw_area_br = s_cmd[0] & 0xFFFFF;
            s_rs.clip_x1 = (int)(s_draw_area_br & 0x3FF); s_rs.clip_y1 = (int)((s_draw_area_br >> 10) & 0x1FF); break;
        case 0xE5: s_draw_offset = s_cmd[0] & 0x3FFFFF;
            s_rs.off_x = (int32_t)(s_draw_offset << 21) >> 21; s_rs.off_y = (int32_t)(s_draw_offset << 10) >> 21; break;
        case 0xE6: s_mask_bits = s_cmd[0] & 3; s_rs.mask_set = s_mask_bits & 1; s_rs.mask_check = (s_mask_bits >> 1) & 1; break;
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
            vram_put(s_x0 + s_ux, s_y0 + s_uy, (uint16_t)(w >> (16 * k)));
            if (++s_ux == s_w) { s_ux = 0; s_uy++; }
        }
        if (s_px >= total) {
            s_xfer = 0;
#ifdef AC3_GS
            gsb_upload((int)s_x0, (int)s_y0, (int)s_w, (int)s_h);
#endif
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
    case 0x05: s_disp_start = w & 0x7FFFF; break;
    case 0x06: if (s_hrange != (w & 0xFFFFFF)) rt_log("gpu: hrange %u..%u\n", (unsigned)(w & 0xFFF), (unsigned)((w >> 12) & 0xFFF)); s_hrange = w & 0xFFFFFF; break;
    case 0x07: if (s_vrange != (w & 0xFFFFF)) rt_log("gpu: vrange %u..%u\n", (unsigned)(w & 0x3FF), (unsigned)((w >> 10) & 0x3FF)); s_vrange = w & 0xFFFFF; break;
    case 0x08: if (s_disp_mode != (w & 0xFF)) rt_log("gpu: display mode %02X\n", (unsigned)(w & 0xFF)); s_disp_mode = w & 0xFF; break;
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
            uint16_t *row = &s_vram[((s_y0 + s_uy) & 511) * VRAM_W];
            uint32_t x = (s_x0 + s_ux) & 1023;
            if (x + run <= 1024) memcpy(row + x, h, run * 2);
            else for (uint32_t i = 0; i < run; i++) row[(x + i) & 1023] = h[i];
            h += run; avail -= run; s_px += run; s_ux += run;
            if (s_ux == s_w) { s_ux = 0; s_uy++; }
        }
        if (s_px >= total) {
            s_xfer = 0;
#ifdef AC3_GS
            gsb_upload((int)s_x0, (int)s_y0, (int)s_w, (int)s_h);
#endif
        }
    }
    return used;
}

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

/* ---- widescreen HUD ----
 * The game (draw_passes) names the ordering-table entry where its HUD starts
 * and the screen rectangle; everything the GPU draws from that entry to the
 * end of the list is squeezed horizontally into the middle of the screen by
 * the GS backend, so the HUD keeps its 4:3 shape on a 16:9 picture. The hint
 * lapses after a few lists without it (menus reuse the same memory). */
static uint32_t s_hud_ot[2];
static int s_hud_x, s_hud_y, s_hud_w, s_hud_h, s_hud_squeeze, s_hud_lists, s_in_hud;

void display_hud_hint(uint32_t ot_entry, int32_t x, int32_t y, int32_t w, int32_t h, int32_t squeeze)
{
    if (s_hud_ot[0] != ot_entry && s_hud_ot[1] != ot_entry) { s_hud_ot[1] = s_hud_ot[0]; s_hud_ot[0] = ot_entry; }
    s_hud_x = x; s_hud_y = y; s_hud_w = w; s_hud_h = h; s_hud_squeeze = squeeze;
    s_hud_lists = 3;
}

/* Squeeze (16.16) for a primitive drawn now, 0 if none; centre in pixels;
 * *part: the draw area is only part of the screen's width (a panel's clip). */
int gpu_hud_squeeze(const RasterState *rs, int *centre, int *part)
{
    if (!s_in_hud || rs->clip_x0 < s_hud_x || rs->clip_x1 >= s_hud_x + s_hud_w ||
        rs->clip_y0 < s_hud_y || rs->clip_y1 >= s_hud_y + s_hud_h)
        return 0;
    *centre = s_hud_x + s_hud_w / 2;
    *part = rs->clip_x0 > s_hud_x || rs->clip_x1 < s_hud_x + s_hud_w - 1;
    return s_hud_squeeze;
}

/* ---- far terrain (view distance) ----
 * game/logic far_terrain.c builds PS1 polygon commands for the terrain past
 * the game's cut, outside guest RAM, sorted far to near, and names the
 * ordering-table entry before which they are drawn (the world's farthest:
 * after the sky, before the game's terrain). Two lists, one per frame
 * buffer; each lapses like the HUD hint. */
static struct { uint32_t node; const uint32_t *words; uint32_t count; int lists; } s_far[2];
static int s_hooks;            /* any of the hooks below may be active */

void display_far_list(uint32_t ot_entry, const uint32_t *words, uint32_t count)
{
    int k = s_far[0].node == ot_entry ? 0 : s_far[1].node == ot_entry ? 1 : (s_far[0].lists <= s_far[1].lists ? 0 : 1);
    s_far[k].node = ot_entry; s_far[k].words = words; s_far[k].count = count; s_far[k].lists = 3;
    s_hooks = 1;
}

/* Far terrain's fade band (depth / 4) */
void display_far_band(int32_t start, int32_t end)
{
#ifdef AC3_GS
    gsb_set_fade_band(2, start, end);
#else
    (void)start; (void)end;
#endif
}

/* Terrain fade near the original cut (0 = off); lapses like the hints. */
static int s_fade_lists;
void display_terrain_fade(int32_t cut)
{
    gsb_set_terrain_fade(cut);
    s_fade_lists = cut ? 3 : 0;
}

static void run_far(const uint32_t *w, uint32_t n)
{
    for (uint32_t i = 0; i < n; ) {
        uint32_t len = w[i] & 0xFF, fade = w[i] >> 24;
        if (len == 0 || len > 16 || i + 1 + len > n) break;
        for (uint32_t k = 0; k < len; k++) s_cmd[k] = w[i + 1 + k];
        s_cmd_need = (int)len; s_cmd_len = (int)len;
        gsb_set_fade((int)fade);
        exec_gp0();
        s_cmd_len = 0;
        i += 1 + len;
    }
    gsb_set_fade(0);
}

/* ---- native polygons ----
 * Terrain polygons in the native build arrive here as command words for an
 * entry of the world's ordering table (display_native_poly) instead of guest
 * packets. They are drawn when the list walk reaches that entry, in one batch
 * per entry (gsb_native_polys). Two pools, one per ordering-table buffer; a
 * pool is emptied when its list has been drawn. */
int g_native_polys = 1;
#define NP_MAX 16384
typedef struct { uint32_t ot; int lists, count, drawn; uint16_t head[4096]; NativePoly p[NP_MAX]; } NativePool;
static NativePool s_np[2];

void display_native_poly(uint32_t ot, uint32_t slot, const uint32_t *words, uint32_t n, const uint16_t *frac, int32_t depth, uint32_t fade,
                         const uint16_t *vz, uint32_t band)
{
    ot &= 0xFFFFFF;
    int k = s_np[0].ot == ot ? 0 : s_np[1].ot == ot ? 1 : (s_np[0].lists <= s_np[1].lists ? 0 : 1);
    NativePool *pl = &s_np[k];
    if (pl->ot != ot || pl->drawn) { pl->ot = ot; pl->count = 0; pl->drawn = 0; memset(pl->head, 0, sizeof pl->head); }
    pl->lists = 3;
    if (pl->count >= NP_MAX || slot >= 4096 || n > 12) return;
    NativePoly *q = &pl->p[pl->count];
    q->n = (uint8_t)n;
    for (uint32_t i = 0; i < n; i++) q->w[i] = words[i];
    for (int i = 0; i < 4; i++) q->frac[i] = (uint8_t)frac[i];
    q->fvalid = (frac[0] & frac[1] & frac[2] & frac[3] & 0x100) != 0;
    q->depth = depth;
    q->fade = (uint8_t)fade;
    q->band = (uint8_t)band;
    for (int i = 0; i < 4; i++) q->vz[i] = vz ? vz[i] : 0;
    q->next = pl->head[slot];
    pl->head[slot] = (uint16_t)(++pl->count);
    s_hooks = 1;
}

static void native_node(NativePool *pl, uint32_t addr)
{
    const uint32_t slot = (addr - pl->ot) >> 2;
    if (slot >= 4096 || !pl->head[slot]) return;
#ifdef AC3_GS
    gsb_native_polys(&s_rs, pl->p, pl->head[slot]);
#endif
    pl->head[slot] = 0;
    pl->drawn = 1;
}

static uint32_t s_hook_lo, s_hook_span;   /* every hooked entry is in [lo, lo + span] */
static void hooks_range(void)
{
    uint32_t a[8] = { s_hud_ot[0], s_hud_ot[1], s_far[0].node, s_far[1].node,
                      s_np[0].count ? s_np[0].ot : 0, s_np[0].count ? s_np[0].ot + 4 * 4095 : 0,
                      s_np[1].count ? s_np[1].ot : 0, s_np[1].count ? s_np[1].ot + 4 * 4095 : 0 }, lo = 0xFFFFFF, hi = 0;
    for (int i = 0; i < 8; i++) if (a[i]) { if (a[i] < lo) lo = a[i]; if (a[i] > hi) hi = a[i]; }
    s_hook_lo = lo; s_hook_span = hi >= lo ? hi - lo : 0;
}

static inline void hud_node(uint32_t addr)
{
    addr &= 0xFFFFFF;
    if (addr - s_hook_lo > s_hook_span) return;
    for (int k = 0; k < 2; k++)
        if (s_np[k].count && addr - s_np[k].ot < 4 * 4096 && !s_cmd_len) native_node(&s_np[k], addr);
    if (s_hud_lists && (addr == s_hud_ot[0] || addr == s_hud_ot[1])) s_in_hud = 1;
    for (int k = 0; k < 2; k++)
        if (s_far[k].lists && addr == s_far[k].node && s_far[k].count && !s_cmd_len) run_far(s_far[k].words, s_far[k].count);
}

/* Guest address of the command being executed from a DMA list (0: none);
 * the GS backend finds the packet's sub-pixel fractions by it. */
uint32_t g_gpu_cmd_addr;
uint32_t g_prof_links;
static void gpu_dma_linked_list_impl(uint32_t addr);
/* The GTE's per-vertex notes (sub-pixel fractions, terrain depth) are kept
 * for the list being drawn: a new generation after each list. */
__attribute__((weak)) void gte_subpixel_frame(void) {}
void gpu_dma_linked_list(uint32_t addr) { ZONE(Z_GPU_LIST); PROF_D(uint32_t t0 = prof_now();) PROF_IN(4); gpu_dma_linked_list_impl(addr); gte_subpixel_frame(); PROF_OUT(); PROF_D(g_ll_cyc += prof_now() - t0;) }
static void gpu_dma_linked_list_impl(uint32_t addr)
{
    const uint32_t *ram = (const uint32_t *)g_ram;
    s_in_hud = 0;
    if (s_hud_lists) s_hud_lists--;
    if (s_far[0].lists) s_far[0].lists--;
    if (s_far[1].lists) s_far[1].lists--;
    for (int k = 0; k < 2; k++) if (s_np[k].lists && !--s_np[k].lists) s_np[k].count = 0;
    if (s_fade_lists && !--s_fade_lists) gsb_set_terrain_fade(0);
    if (s_hud_lists || s_far[0].lists || s_far[1].lists || s_np[0].count || s_np[1].count) { s_hooks = 1; hooks_range(); }
    else s_hooks = 0;
    for (int guard = 0; guard < 0x40000; guard++) {
        uint32_t hdr = ram[(addr & 0x1FFFFC) >> 2];
        if (s_hooks) {      /* (slow path only while an enhancement hook is on) */
            hud_node(addr);
            while (!(hdr & 0xFF800000u) && ++guard < 0x40000) { addr = hdr; hud_node(addr); hdr = ram[(addr & 0x1FFFFC) >> 2]; }
        }
        /* empty ordering-table entries: follow them in a tight loop */
        while (!(hdr & 0xFF800000u) && ++guard < 0x40000) { addr = hdr; hdr = ram[(addr & 0x1FFFFC) >> 2]; }
        uint32_t n = hdr >> 24;
        for (uint32_t i = 1; i <= n; ) {
            uint32_t w = ram[((addr + 4 * i) & 0x1FFFFC) >> 2];
            /* whole command inside the packet: hand it over at once (same as word by word) */
            if (s_cmd_len == 0 && !s_xfer && !s_polyline) {
                uint32_t op = w >> 24;
                int need = gp0_length(w);
                if ((op < 0x40 || op >= 0x60) && (op < 0xA0 || op >= 0xE0) && i + (uint32_t)need - 1 <= n) {
                    for (int k = 0; k < need; k++) s_cmd[k] = ram[((addr + 4 * (i + (uint32_t)k)) & 0x1FFFFC) >> 2];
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
        if (hdr & 0x800000u) return;                   /* end marker 0xFFFFFF */
        addr = hdr & 0xFFFFFF;
    }
    rt_log("gpu: DMA2 linked list did not terminate\n");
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
        uint16_t p = s_vram[i];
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
