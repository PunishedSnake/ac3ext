/*
 * ac3/far_mesh.h - the far terrain mesh (view distance option): the land
 * past the detailed tiles as a low-detail height field fading into the fog,
 * out to the horizon.
 *
 * game/logic/ports/exe_a/far_mesh.c builds it each frame, projected and
 * coloured, as triangle strips; the renderer (runtime/src/gs/gs_far_mesh.c)
 * draws them first in the world, behind everything else, in the order given
 * (far to near). Shared by both sides.
 */
#ifndef AC3_FAR_MESH_H
#define AC3_FAR_MESH_H

#include <stdint.h>

typedef struct {
    int32_t x16, y16;              /* screen position, 1/16 pixel (no drawing offset) */
    uint32_t rgba;                 /* colour, alpha 0..128 (128 opaque) */
    uint32_t pad;
} FarMeshVert;

/* VU1 (runtime/src/vu/vu1_mesh.vsm): the vertices go unprojected, relative
 * to the camera (world axes), with their colour; the renderer projects and
 * hazes them with the frame's numbers (display_far_mesh_frame, before
 * display_far_mesh for the same entry). Same size as FarMeshVert. */
typedef struct {
    float x, y, z;                 /* relative to the camera, world axes (y down) */
    uint32_t rgb;                  /* colour before the haze */
} FarMeshVertV;
typedef struct {
    float r[3][3];                 /* the view rotation (rows) */
    float h, ofx, ofy, squeeze;    /* projection: screen = of + v / vz h (x: times squeeze) */
    float band0, band_inv;         /* the haze: (vz - band0) band_inv, 0..1 */
    float alpha0, alpha_inv;       /* the fade to the sky: (vz - alpha0) alpha_inv, 0..1 */
    uint32_t haze;                 /* its colour (r | g << 8 | b << 16) */
    /* aerial perspective toward the sun: the haze moves toward a warmer,
     * brighter colour by tint x (cos of the angle to the sun)^2 x the haze
     * amount; sun: unit direction, world axes; tint 0 when off */
    float sun[3], tint[3];
    uint32_t arena_bit;            /* what the EE made for it lies there (GROUND_ARENA) */
} FarMeshFrame;

/* The land from baked grids (runtime/src/vu/vu1_land.vsm): each strip is
 * two rows of a level's grid, read by DMA where they lie (heights V2-16:
 * y | coarser level's y << 16; colours V4-8 and the coarser level's colour
 * at that vertex), VU1 placing, morphing, projecting and hazing every
 * vertex. Row arrays start 16-byte aligned; vertex `skip` is the first
 * drawn. Drawn with a FarMeshFrame (display_far_mesh_frame). */
/* Tile faces drawn from where they were baked: n corners, four a face, each a
 * 16-bit place in its model and 2048 where no triangle ends (the first two of
 * a face) or 0, and their colours. at: the model's place, relative to the
 * camera, which the VIF adds as it unpacks them. Both arrays on 16 bytes. */
typedef struct {
    const int16_t *corners;
    const uint32_t *rgb;
    uint16_t n;
    int8_t top, foot;              /* its heights (far_vu_heights) */
    int32_t at[3];
} FarPatchRun;

typedef struct {
    const uint32_t *h[2], *c[2], *cc[2];   /* rows A and B (A first in the strip) */
    uint16_t skip, cols;                   /* the first vertex drawn in the rows, columns drawn (>= 2) */
    const FarPatchRun *runs;               /* cols == 0: tile faces in runs, read where they lie; skip is their vertex count */
    uint32_t nruns;
    float top, foot;                       /* no vertex of it lies higher or lower than these from its level (y down) */
    float org[4];                          /* the first A vertex at height 0: relative to the camera (x, ground y, z), - */
    float ab[4];                           /* from an A vertex to its B vertex (world axes), - */
    float ba[4];                           /* from a B vertex to the next A vertex, - */
    float morph[4];                        /* (-, -, view depth where the morph starts, 1 / its length): 0..1 toward the coarser level */
} FarLandStrip;

/* What the mesh is asked for (far_terrain.c, far_mesh.c) */
typedef struct { float r[3][3]; int32_t x, y, z; } FarEyeAt;
typedef struct {
    FarEyeAt eye;
    const FarEyeAt *other;                 /* the tick's other picture takes the same land: its camera, or none */
    uint32_t arena, buf;                   /* where its own corners go (0, 1); the picture's buffer */
    int32_t lift;
    float h, ofx, ofy, squeeze, dqa, dqb, fog_k;
    const int *fc;
    float inner, outer, tan_x, tan_y;      /* view depths it goes from and to; the view's sides */
} FarMeshView;

#endif
