/* Shared state between the GPU front end (gpu.c) and the rasteriser (gpu_raster.c). */
#ifndef AC3_GPU_INTERNAL_H
#define AC3_GPU_INTERNAL_H

#include <stdint.h>

extern uint16_t g_vram[1024 * 512];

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
