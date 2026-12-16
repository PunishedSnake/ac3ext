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
} FarMeshFrame;

#endif
