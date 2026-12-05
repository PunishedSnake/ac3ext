/* Shared state between the GPU front end (gpu.c) and the rasteriser (gpu_raster.c). */
#ifndef AC3_GPU_INTERNAL_H
#define AC3_GPU_INTERNAL_H

#include <stdint.h>

/* PS1 VRAM. Host builds (and the EE software-rasteriser build) keep it all
 * in g_vram; the EE GS build keeps its texture area in GS memory and a
 * cache of it on the EE (runtime/src/gs/gs_vram.c). Everything reads and
 * writes it through these. */
#if defined(_EE) && !defined(AC3_SWRAST)
#define AC3_VRAM_GS 1
uint16_t vram_px(int x, int y);                                   /* a pixel */
uint16_t *vram_px_w(int x, int y);                                /* a pixel to change (software draws; gsb_vram_written after) */
void vram_read(int x, int y, int w, int h, uint16_t *dst, int stride);      /* a rectangle (wrapping) */
void vram_store(int x, int y, int w, int h, const uint16_t *src, int stride);  /* CPU writes (stride 0: one row for all) */
void vram_fill(int x, int y, int w, int h, uint16_t px, const uint16_t gs_only[8]);
#else
extern uint16_t g_vram[1024 * 512];
static inline uint16_t vram_px(int x, int y) { return g_vram[(y & 511) * 1024 + (x & 1023)]; }
static inline uint16_t *vram_px_w(int x, int y) { return &g_vram[(y & 511) * 1024 + (x & 1023)]; }
#endif

typedef struct {
    int tp_x, tp_y, tp_depth, semi_mode, flip_x, flip_y;
    int clut_x, clut_y, raw;
    int tw_mask_x, tw_mask_y, tw_off_x, tw_off_y;
    int clip_x0, clip_y0, clip_x1, clip_y1;
    int off_x, off_y;
    int mask_set, mask_check;
} RasterState;

void gpu_set_texpage(RasterState *rs, uint32_t tp);
/* Widescreen HUD: X squeeze (16.16, 0 = none) for a primitive drawn now. */
int gpu_hud_squeeze(const RasterState *rs, int *centre, int *part);
void raster_polygon(RasterState *rs, const uint32_t *cmd);
void raster_rect(RasterState *rs, const uint32_t *cmd);
void raster_line(RasterState *rs, uint32_t c0, uint32_t xy0, uint32_t c1, uint32_t xy1, int gouraud, int semi);

#endif
