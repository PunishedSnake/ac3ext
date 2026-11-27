/* GS-native PS1 GPU backend (EE builds); see runtime/src/gs_backend.c. */
#ifndef AC3_GS_BACKEND_H
#define AC3_GS_BACKEND_H
#include <stdint.h>
#include "gpu_internal.h"

int  gsb_init(void);
void gsb_set_dither(int on);
/* Fades: next polygons blended at alpha/128 (0 = opaque, as the PS1 drew it);
 * terrain tiles faded by depth near a draw-distance cut (0 = off). */
void gsb_set_fade(int alpha);
void gsb_set_terrain_fade(int cut);
/* Native polygons: PS1 polygon command words kept outside guest RAM with
 * their vertices' sub-pixel fractions (fx | fy << 4) and depth; a list is
 * linked by 1-based next indices. */
typedef struct { uint32_t w[12]; uint16_t next; uint8_t n, fvalid, fade, pad; uint8_t frac[4]; int32_t depth; } NativePoly;
void gsb_native_polys(RasterState *rs, const NativePoly *pool, uint16_t head);
void gsb_polygon(RasterState *rs, const uint32_t *cmd);
void gsb_rect(RasterState *rs, const uint32_t *cmd);
void gsb_line(RasterState *rs, uint32_t c0, uint32_t xy0, uint32_t c1, uint32_t xy1, int gouraud, int semi);
void gsb_fill(int x, int y, int w, int h, uint32_t rgb);
int  gsb_copy(int sx, int sy, int dx, int dy, int w, int h);   /* 1: the source was GS-drawn (EE copy stale) */
void gsb_upload(int x, int y, int w, int h);       /* after the EE copy holds the pixels */
void gsb_present(uint32_t disp_start, uint32_t disp_mode, int disp_off);
void gsb_flush(void);
void gsb_set_mirrored(int on);                     /* next draws are also rasterized on the EE copy */
int  gsb_sync_ee(int x, int y, int w, int h);       /* read GS-only pixels back into the EE copy */
#endif
