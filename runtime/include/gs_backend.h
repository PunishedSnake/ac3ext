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
typedef struct { uint32_t w[12]; uint16_t next, slot; uint8_t n, fvalid, fade, band; uint8_t frac[4]; int32_t depth; uint16_t vz[4]; } NativePoly;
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
/* VU1 terrain (gs_vu1_terrain.c): the terrain's far quads, gathered by the
 * terrain pass and drawn by VU1 (Z buffer on) during the list walk, in
 * stretches between the entries with anything else to draw (the game
 * rewrites the terrain's palette between entries). A quad: its four
 * vertices ((x 16 + fx) | (y 16 + fy) << 16, sz | ir0 << 16), then uv0,
 * uv1, uv2 | uv3 << 16 (with the palette and texture page as in the PS1's
 * words), colours c0..c3 (code byte in c0) and its material index. */
#define VUT_MATS 8
typedef struct { uint32_t v[8], r[8]; } __attribute__((aligned(16))) VutQuad;
typedef struct {
    uint32_t key[VUT_MATS];                    /* texture page | palette << 16 */
    uint8_t op[VUT_MATS];                      /* (op & 3: semi-transparent, raw) */
    int n;
    int32_t fc[3];                             /* the GTE far colour of the depth cue */
} VutMaterials;
int  gsb_vu_terrain_ok(void);                  /* VU1 can draw them now */
void gsb_vu_terrain(RasterState *rs, const VutQuad *const *quads, int n, const VutMaterials *mats);
int  gsb_terrain_band_start(void);
#include "ac3/far_vu.h"
#include "ac3/far_mesh.h"
void gsb_far_land(RasterState *rs, const FarLandStrip *s, uint32_t n, const FarMeshFrame *f);   /* (vu1_land.vsm) */
void gsb_far_mesh(RasterState *rs, const FarMeshVert *v, uint32_t nv, const uint16_t *strips, uint32_t nstrips, const FarMeshFrame *f);   /* f: vertices are FarMeshVertV, VU1 projects */
int  gsb_vu_far_ok(void);                      /* the far terrain rings can go to VU1 */
void gsb_vu_far(RasterState *rs, const FarVuFrame *f, const FarVuTile *tiles, int n);             /* the terrain fade band's start depth, 0 = none */
void gsb_set_depth24(int on);                      /* GP1 08h: 24-bit screen (movie): framebuffer writes go to its CT24 frames */
void gsb_set_mirrored(int on);                     /* 24-bit screen: next draws are done in software only */
extern int g_gs_dropped;                           /* the last primitive was not drawn on the GS: rasterize it */
int  gsb_sync_ee(int x, int y, int w, int h);       /* read GS-only pixels back into the EE copy */
#endif
