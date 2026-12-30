/* GS-native PS1 GPU backend (EE build).
 *
 * There is no EE copy of PS1 VRAM: its pixels live in GS memory (gs/gs_vram.c
 * has the whole story) and the EE keeps a small cache of 64x64 tiles for
 * what the CPU side reads. GS memory holds:
 *
 *   - render targets: one per PS1 framebuffer the game displays, at 2x (or
 *     1x with RESOLUTION 240 LINES), the truth for the framebuffer area.
 *     Every primitive draws straight into the target its draw area belongs
 *     to (drawing context 2). What the CPU puts into a framebuffer (uploads,
 *     copies, fills) is scaled into the target through a staging area. A
 *     target covers its framebuffer down to the next 256-line edge (the game
 *     draws the radar map in the rows under the shown ones). Outside every
 *     target there is only clearing (gpu.c, draw_outside).
 *   - the PS1 VRAM image: the texture area (x 320..1023) as CT16, the truth
 *     there; every palette is read from it (CSM2),
 *   - the Z buffer of the 3D world,
 *   - a texture cache: 4/8-bit pages (PS1 index bytes are the GS PSMT4/PSMT8
 *     layout) and 15-bit pages (PSMCT16 = the PS1 pixel) in 32 KB slots,
 *     uploaded from the EE tile cache, and a palette cache (CSM2 rows) for
 *     palettes outside the image,
 *   - the movie frames (24-bit screens, written as the game uploads).
 *
 * PS1 rules mapped to GS features:
 *   texel 0000h transparent      TEXA AEM=1 (black with A=0 -> alpha 0) + alpha test
 *   STP texels blend, others not PABE (blend only when alpha MSB set): TA1=80h, TA0=40h
 *   semi-transparency modes 0-3  ALPHA with FIX = 40h/80h/80h/20h
 *   mask set / mask check        FBA / DATE (DATM=0)
 *   texture window               CLAMP REGION_REPEAT
 *   dithering                    DTHE with the PS1 matrix in DIMX
 *   draw area / offset           SCISSOR / vertex offset
 */
#ifdef _EE
#include <string.h>
#include <math.h>
#include <kernel.h>
#include <dma.h>
#include <gs_gp.h>
#include <gs_privileged.h>
#include <gs_psm.h>
#include "ac3rt.h"
#include "devices.h"
#include "gpu_internal.h"
#include "ac3/scratchpad.h"
#include "ac3/zone.h"
#include "gs_backend.h"
#if defined(_EE) && defined(AC3_NATIVE_PS2)
#include "ac3/emotion_pool.h"
#endif


/* The backend in parts (runtime/src/gs/), in dependency order. */
#include "gs/gs_core.c"
#ifdef AC3_EMOTION_POOL_H
#include "ac3/far_vu.h"
#include "gs/gs_terrain_demand.h"
#include "gs/gs_trace.h"
#endif
#include "gs/gs_check.c"
#include "gs/gs_vu1.c"
#include "gs/gs_texcache.c"
#include "gs/gs_fogpal.c"
#include "gs/gs_tile_pages.c"
#include "gs/gs_state.c"
#include "gs/gs_targets.c"
#include "gs/gs_debug.c"
#include "gs/gs_texrep.c"
#include "gs/gs_imgcache.c"
#include "gs/gs_cut.c"
#include "gs/gs_polygon.c"
#include "gs/gs_native.c"
#include "gs/gs_detail.c"
#include "gs/gs_vu1_far.c"
#include "gs/gs_far_mesh.c"
#include "gs/gs_prims2d.c"
#include "gs/gs_clouds.c"
#include "gs/gs_samples.c"
#include "gs/gs_canvas.c"
#include "gs/gs_post.c"
#include "gs/gs_display.c"
#include "gs/gs_vram.c"

#endif /* _EE */
