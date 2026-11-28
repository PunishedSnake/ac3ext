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
typedef struct { uint32_t w[12]; uint16_t next; uint8_t n, fvalid, fade, band; uint8_t frac[4]; int32_t depth; uint16_t vz[4]; } NativePoly;
void gsb_native_polys(RasterState *rs, const NativePoly *pool, uint16_t head, uint8_t *done);
/* Z buffer on: all opaque, unfaded native polygons of a frame in one batch
 * sorted by texture (done[] marks what is drawn); is the Z buffer in use? */
void gsb_native_world(RasterState *rs, const NativePoly *pool, int count, uint8_t *done);
int gsb_world_z(void);
/* Fade bands for native polygons (vz units of their band): alpha 1 at start,
 * 0 at end, per vertex. Band 1: the game's terrain (set with the terrain
 * fade), band 2: far terrain. */
void gsb_set_fade_band(int band, int start, int end);
/* Z buffer for the 3D world (2x): cleared per frame, used while the list walk
 * is inside the world's ordering-table entries. */
void gsb_z_frame(void);
void gsb_set_world_z(int on);
void gsb_polygon(RasterState *rs, const uint32_t *cmd);
void gsb_rect(RasterState *rs, const uint32_t *cmd);
void gsb_line(RasterState *rs, uint32_t c0, uint32_t xy0, uint32_t c1, uint32_t xy1, int gouraud, int semi);
void gsb_fill(int x, int y, int w, int h, uint32_t rgb);
int  gsb_copy(int sx, int sy, int dx, int dy, int w, int h);   /* 1: the source was GS-drawn (EE copy stale) */
void gsb_upload(int x, int y, int w, int h);       /* after the EE copy holds the pixels */
void gsb_present(uint32_t disp_start, uint32_t disp_mode, int disp_off);
void gsb_display_start(uint32_t disp_start);         /* GP1 05h: show a drawn framebuffer now */
void gsb_flush(void);
void gsb_set_mirrored(int on);                     /* 24-bit screen: next draws go to g_vram only */
extern int g_gs_dropped;                           /* the last primitive was not drawn on the GS: rasterize it */
int  gsb_sync_ee(int x, int y, int w, int h);       /* read GS-only pixels back into the EE copy */
#endif
