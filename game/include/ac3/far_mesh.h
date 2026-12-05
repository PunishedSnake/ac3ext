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

#endif
