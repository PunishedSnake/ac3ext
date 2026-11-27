/*
 * ports/exe_a/far_terrain.c - upstream's view-distance enhancement (PC only).
 *
 * Upstream AC3-decomp draws extra terrain rings beyond the original draw
 * distance and a shoreline mesh for its Vulkan renderer. Both depend on PC
 * settings and on the renderer's exact-vertex data, and leave the game's own
 * state untouched. On the PS2 these are not used: the calls below are only
 * reached with those settings on, and the PS2 renderer will get its own
 * view-distance work (docs/NATIVE.md, native rendering).
 */
#include "logic/port.h"

/* Reached only with the view-distance setting on. */
void far_terrain(u32 position, u32 rings, s32 near_cut)
{
    (void)position; (void)rings; (void)near_cut;
}

/* Reached only while far statics are being cut (view-distance setting). */
double far_tile_depth(u32 position)
{
    (void)position;
    return 0.0;
}

/* Builds the renderer's shoreline mesh; returns at once without exact-vertex data. */
void water_shore(void) {}
