/* What the front end (gpu.c) and the GS backend share. */
#ifndef AC3_GPU_INTERNAL_H
#define AC3_GPU_INTERNAL_H

#include <stdint.h>

/* The game's texture store, the PS1's VRAM by its coordinates. On the PS2
 * its texture area is in GS memory and the EE keeps a cache of it
 * (runtime/src/gs/gs_vram.c); host tests have an array (g_vram, gpu.c).
 * Everything reads and writes it through these. */
#ifdef _EE
#define AC3_VRAM_GS 1
uint16_t vram_px(int x, int y);                                   /* a pixel */
void vram_read(int x, int y, int w, int h, uint16_t *dst, int stride);      /* a rectangle (wrapping) */
void vram_store(int x, int y, int w, int h, const uint16_t *src, int stride);  /* CPU writes (stride 0: one row for all) */
void vram_fill(int x, int y, int w, int h, uint16_t px, const uint16_t gs_only[8]);
#else
extern uint16_t g_vram[1024 * 512];
static inline uint16_t vram_px(int x, int y) { return g_vram[(y & 511) * 1024 + (x & 1023)]; }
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
int gpu_hud_squeeze(const RasterState *rs, int *centre, int *part, int *tall, int *middle);

#endif
