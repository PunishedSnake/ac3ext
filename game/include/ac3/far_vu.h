/*
 * ac3/far_vu.h - the far terrain rings (view distance option) for VU1.
 *
 * game/logic/ports/exe_a/far_terrain.c picks the tiles past the game's
 * terrain cut and hands them over as they are: each tile's model (float
 * vertices, quads as words) and its origin in view space. The renderer
 * (runtime/src/gs/gs_vu1_far.c, runtime/src/vu/vu1_far.vsm) projects,
 * culls, depth-cues and fades them on VU1. Shared by both sides.
 */
#ifndef AC3_FAR_VU_H
#define AC3_FAR_VU_H

#include <stdint.h>

#define FAR_VU_MATS 8              /* materials per map (each opaque and fading) */

typedef struct {
    float r[3][3];                 /* view rotation (the GTE's, / 4096) */
    float h, squeeze, ofx, ofy;    /* projection plane distance, widescreen X squeeze, screen offset */
    float A, qmax, K1, K0;         /* depth cue: ir0 = K0 + K1 min(A / vz, qmax), 0..4096 */
    int32_t fc[3];                 /* the GTE far colour */
    float fade_from, farthest;     /* the last stretch fades out (view depth) */
    uint32_t mat_key[FAR_VU_MATS]; /* the materials the quads name: texture page | palette << 16 */
    uint8_t mat_op[FAR_VU_MATS];   /* (op & 3: semi-transparent, raw) */
    uint32_t nmat;
    uint32_t fog;                  /* 1: GS fog (XYZF2, F = the depth cue's ir0 / 16, colours left as they are) */
    uint32_t fogcol;               /* its colour (FOGCOL: r | g << 8 | b << 16) */
} FarVuFrame;

/* A quad: indices (one byte each), uv0 (with the palette), uv1 (with the
 * texture page), uv2 | uv3 << 16, colours c0..c3 (code byte in c0), then
 * the vertex whose depth sets the cue << 8 | its material (FarVuFrame). */
#define FAR_VU_QUAD_WORDS 9

typedef struct {
    float o[3];                    /* the tile's origin in view space */
    uint32_t fade;                 /* 1: it reaches into the fading stretch */
    const float *verts;            /* nv x (x, y, z, 1), 16-byte aligned */
    uint32_t nv;
    const uint32_t *quads;         /* nq x FAR_VU_QUAD_WORDS */
    uint32_t nq;
} FarVuTile;

#endif
