/* PS1 GPU front end: GPUSTAT, GP0/GP1 packet parsing, VRAM transfers, DMA2.
 *
 * M1 status: VRAM transfers and fills are applied to a 1024x512x16 VRAM model;
 * drawing primitives are parsed and counted but not rasterised yet (the GS
 * backend comes next). Host builds can dump VRAM with AC3_VRAM_DUMP=<frames>.
 */
#include <stdlib.h>
#include <string.h>
#include "ac3rt.h"
#include "devices.h"

#define VRAM_W 1024
#define VRAM_H 512

static uint16_t s_vram[VRAM_W * VRAM_H];
static uint32_t s_cmd[16];
static int      s_cmd_len, s_cmd_need;
static uint32_t s_texpage, s_draw_area_tl, s_draw_area_br, s_draw_offset, s_mask_bits, s_tex_window;
static uint32_t s_disp_start, s_disp_mode, s_hrange, s_vrange, s_dma_dir;
static int      s_disp_off = 1, s_odd, s_irq;
static uint32_t s_gpuread;

/* image transfer state (A0 CPU->VRAM, C0 VRAM->CPU) */
static int      s_xfer;                /* 0 none, 1 to VRAM, 2 from VRAM */
static uint32_t s_x0, s_y0, s_w, s_h, s_px;
static int      s_polyline;

/* per-frame statistics */
static uint32_t s_frame, s_prims, s_uploads, s_fills;

static void vram_put(uint32_t x, uint32_t y, uint16_t v) { s_vram[(y & 511) * VRAM_W + (x & 1023)] = v; }
static uint16_t vram_get(uint32_t x, uint32_t y) { return s_vram[(y & 511) * VRAM_W + (x & 1023)]; }

static int gp0_length(uint32_t w)
{
    uint32_t op = w >> 24;
    if (op >= 0x20 && op < 0x40) {                     /* polygon */
        int n = (op & 0x08) ? 4 : 3, tex = (op & 0x04) != 0, g = (op & 0x10) != 0;
        return 1 + n + (tex ? n : 0) + (g ? n - 1 : 0);
    }
    if (op >= 0x40 && op < 0x60) {                     /* line / polyline */
        s_polyline = (op & 0x08) != 0;
        return s_polyline ? 3 : ((op & 0x10) ? 4 : 3);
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

static void exec_gp0(void)
{
    uint32_t op = s_cmd[0] >> 24;
    if (op == 0x02) {                                  /* fill */
        uint32_t c = s_cmd[0];
        uint16_t px = (uint16_t)(((c >> 3) & 0x1F) | (((c >> 11) & 0x1F) << 5) | (((c >> 19) & 0x1F) << 10));
        uint32_t x = s_cmd[1] & 0x3F0, y = (s_cmd[1] >> 16) & 0x1FF;
        uint32_t w = ((s_cmd[2] & 0x3FF) + 15) & ~15u, h = (s_cmd[2] >> 16) & 0x1FF;
        for (uint32_t j = 0; j < h; j++) for (uint32_t i = 0; i < w; i++) vram_put(x + i, y + j, px);
        s_fills++;
    } else if (op >= 0x20 && op < 0x80) {
        s_prims++;
    } else if (op >= 0x80 && op < 0xA0) {              /* VRAM -> VRAM copy */
        uint32_t sx = s_cmd[1] & 0x3FF, sy = (s_cmd[1] >> 16) & 0x1FF;
        uint32_t dx = s_cmd[2] & 0x3FF, dy = (s_cmd[2] >> 16) & 0x1FF;
        uint32_t w = ((s_cmd[3] - 1) & 0x3FF) + 1, h = (((s_cmd[3] >> 16) - 1) & 0x1FF) + 1;
        for (uint32_t j = 0; j < h; j++) for (uint32_t i = 0; i < w; i++) vram_put(dx + i, dy + j, vram_get(sx + i, sy + j));
    } else if (op >= 0xA0 && op < 0xE0) {
        s_x0 = s_cmd[1] & 0x3FF; s_y0 = (s_cmd[1] >> 16) & 0x1FF;
        s_w = ((s_cmd[2] - 1) & 0x3FF) + 1; s_h = (((s_cmd[2] >> 16) - 1) & 0x1FF) + 1;
        s_px = 0;
        s_xfer = (op < 0xC0) ? 1 : 2;
        if (s_xfer == 1) s_uploads++;
    } else switch (op) {
        case 0xE1: s_texpage = s_cmd[0] & 0x3FFF; break;
        case 0xE2: s_tex_window = s_cmd[0] & 0xFFFFF; break;
        case 0xE3: s_draw_area_tl = s_cmd[0] & 0xFFFFF; break;
        case 0xE4: s_draw_area_br = s_cmd[0] & 0xFFFFF; break;
        case 0xE5: s_draw_offset = s_cmd[0] & 0x3FFFFF; break;
        case 0xE6: s_mask_bits = s_cmd[0] & 3; break;
        case 0x1F: s_irq = 1; irq_raise(RT_IRQ_GPU); break;
        default: break;                                /* 00 nop, 01 clear cache */
    }
}

static void gp0(uint32_t w)
{
    if (s_xfer == 1) {                                 /* pixel data for CPU -> VRAM */
        for (int k = 0; k < 2 && s_px < s_w * s_h; k++, s_px++)
            vram_put(s_x0 + s_px % s_w, s_y0 + s_px / s_w, (uint16_t)(w >> (16 * k)));
        if (s_px >= s_w * s_h) s_xfer = 0;
        return;
    }
    if (s_polyline && s_cmd_len >= 3) {                /* polyline continues until terminator */
        if ((w & 0xF000F000u) == 0x50005000u) { s_polyline = 0; s_cmd_len = 0; s_prims++; }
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
    case 0x06: s_hrange = w & 0xFFFFFF; break;
    case 0x07: s_vrange = w & 0xFFFFF; break;
    case 0x08: s_disp_mode = w & 0xFF; break;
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

void gpu_dma_block(uint32_t addr, uint32_t words, int to_gpu)
{
    for (uint32_t i = 0; i < words; i++) {
        uint32_t a = 0x80000000u | ((addr + 4 * i) & 0x1FFFFC);
        if (to_gpu) gp0(psx_read_word(a));
        else psx_write_word(a, gpu_read(0));
    }
}

void gpu_dma_linked_list(uint32_t addr)
{
    for (int guard = 0; guard < 0x40000; guard++) {
        uint32_t hdr = psx_read_word(0x80000000u | (addr & 0x1FFFFC));
        uint32_t n = hdr >> 24;
        for (uint32_t i = 1; i <= n; i++) gp0(psx_read_word(0x80000000u | ((addr + 4 * i) & 0x1FFFFC)));
        if (hdr & 0x800000u) return;                   /* end marker 0xFFFFFF */
        addr = hdr & 0xFFFFFF;
    }
    rt_log("gpu: DMA2 linked list did not terminate\n");
}

#ifndef _EE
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
    if (s_prims || s_uploads || s_fills) {
        static uint32_t logged;
        if (logged++ < 40)
            rt_log("frame %" PRIu32 ": %" PRIu32 " prims, %" PRIu32 " uploads, %" PRIu32 " fills, display %s at %" PRIu32 ",%" PRIu32 "\n",
                   s_frame, s_prims, s_uploads, s_fills, s_disp_off ? "off" : "on",
                   s_disp_start & 0x3FF, (s_disp_start >> 10) & 0x1FF);
    }
#ifndef _EE
    static int every = -1;
    if (every < 0) { const char *e = getenv("AC3_VRAM_DUMP"); every = e ? atoi(e) : 0; }
    if (every > 0 && s_frame % (uint32_t)every == 0) dump_vram(s_frame);
#endif
    s_prims = s_uploads = s_fills = 0;
}
