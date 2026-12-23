/* GS-native PS1 GPU backend (EE builds); see runtime/src/gs_backend.c. */
#ifndef AC3_GS_BACKEND_H
#define AC3_GS_BACKEND_H
#include <stdint.h>
#include "gpu_internal.h"

int  gsb_init(void);
void gsb_set_dither(int on);
/* Native polygons: PS1 polygon command words kept outside guest RAM with
 * their vertices' sub-pixel fractions (fx | fy << 4) and depths; a list is
 * linked by 1-based next indices. */
/* (one line of the cache; fvalid: corners with a fraction) */
typedef struct { uint32_t w[12]; uint16_t vz[4]; uint8_t frac[4]; uint16_t next; uint8_t fvalid; } __attribute__((aligned(64))) NativePoly;
void gsb_native_polys(RasterState *rs, const NativePoly *pool, uint16_t head, uint8_t *done);
/* is the Z buffer in use? */
int gsb_world_z(void);
/* Z buffer for the 3D world (2x): cleared per frame, used while the list walk
 * is inside the world's ordering-table entries. */
void gsb_z_frame(void);
void gsb_set_world_z(int on);      /* (2: what is drawn has been drawn before, at these very depths) */
void gsb_set_entry(int slot);       /* world ordering-table entry being walked, -1 none */
/* Typed primitives for both records and legacy templates. */
#include "ac3/gs_rec.h"
void gsb_poly(RasterState *rs, const GsPoly *q);
void gsb_rect_rec(RasterState *rs, const GsRect *t);
void gsb_line(RasterState *rs, uint32_t c0, uint32_t xy0, uint32_t c1, uint32_t xy1, int gouraud, int semi);
/* GP0 02h fill. Tiles (64x64) the fill covers whole and that lie inside a
 * render target are filled on the GS only and marked GS-drawn: their bits
 * are set in gs_only[tile row] (bit = tile column), and the caller leaves
 * them out of the EE copy of VRAM. */
void gsb_fill(int x, int y, int w, int h, uint32_t rgb, uint16_t gs_only[8]);
int  gsb_copy(int sx, int sy, int dx, int dy, int w, int h, int mask_set);   /* 1: the source was GS-drawn (EE copy stale) */
void gsb_note_image(int x, int y, int w, int h);  /* an upload: an image the game put there (gs_imgcache.c) */
void gsb_vram_written(int x, int y, int w, int h); /* the EE copy changed there (fills, software draws): PS1 VRAM in GS memory too */
void gsb_present(uint32_t disp_start, uint32_t disp_mode, int disp_off);
void gsb_display_start(uint32_t disp_start);         /* GP1 05h: show a drawn framebuffer now */
void gsb_flush(void);
/* The pictures between the game's (gs/gs_between.c): on now; the world is
 * complete; the picture is (1: draw what lies over the world again, for the
 * one between, then end that one); where the camera is. */
int  gsb_mid_on(void);
void gsb_mid_world_done(void);
int  gsb_mid_end(int between);
void gsb_mid_view(const float r[9], const float eye[3], float h, float cx, float cy, float squeeze, float ground, int cut);
extern int g_gs_between, g_gs_flight;
#include "ac3/far_vu.h"
#include "ac3/far_mesh.h"
void gsb_far_land(RasterState *rs, const FarLandStrip *s, uint32_t n, const FarMeshFrame *f);   /* (vu1_land.vsm) */
void gsb_far_mesh(RasterState *rs, const FarMeshVert *v, uint32_t nv, const uint16_t *strips, uint32_t nstrips, const FarMeshFrame *f);   /* f: vertices are FarMeshVertV, VU1 projects */
void gsb_vu_far(RasterState *rs, const FarVuFrame *f, const FarVuTile *tiles, int n);
void gsb_set_depth24(int on);                      /* GP1 08h: 24-bit screen (movie): framebuffer writes go to its CT24 frames */
void gsb_set_mirrored(int on);                     /* 24-bit screen: next draws are done in software only */
extern int g_gs_dropped;                           /* the last primitive was not drawn on the GS: rasterize it */
int  gsb_sync_ee(int x, int y, int w, int h);       /* read GS-only pixels back into the EE copy */
#endif
