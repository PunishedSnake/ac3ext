/* GS-native PS1 GPU backend (EE build).
 *
 * The EE-side copy (g_vram) is the PS1 VRAM: CPU uploads, fills and copies
 * land there, and textures come from it. With GS_VRAM (480 lines) its
 * texture area is also an image in GS memory that every palette is read
 * from (gs/gs_vram.c, docs/VRAM_FREE.md). The GS holds what it draws and
 * what it samples:
 *
 *   - render targets: one per PS1 framebuffer the game displays, at 2x (or
 *     1x with RESOLUTION 240 LINES). Every primitive draws straight into the
 *     target its draw area belongs to (drawing context 2). What the CPU puts
 *     into a framebuffer (uploads, copies, fills) is scaled into the target
 *     from g_vram through a staging area. A framebuffer region the game reads
 *     back (or samples, or copies from) is read from the target into g_vram
 *     first. A target covers its framebuffer down to the next 256-line edge
 *     (the game draws the radar map in the rows under the shown ones).
 *     A primitive outside every target (the radar's 16x64 composition area)
 *     is drawn on g_vram by the software rasterizer, as are the few draws
 *     of the 24-bit (movie) screens.
 *   - the Z buffer of the 3D world,
 *   - a texture cache: 4/8-bit pages (PS1 index bytes are the GS PSMT4/PSMT8
 *     layout) and 15-bit pages (PSMCT16 = the PS1 pixel), uploaded from
 *     g_vram, and a palette cache (CSM2 rows),
 *   - the movie frame (24-bit display, uploaded from g_vram).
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
#include <kernel.h>
#include <dma.h>
#include <gs_gp.h>
#include <gs_privileged.h>
#include <gs_psm.h>
#include "ac3rt.h"
#include "devices.h"
#include "gpu_internal.h"
#include "ac3/zone.h"
#include "gs_backend.h"


/* The backend in parts (runtime/src/gs/), in dependency order. */
#include "gs/gs_core.c"
#include "gs/gs_vu1.c"
#include "gs/gs_texcache.c"
#include "gs/gs_state.c"
#include "gs/gs_targets.c"
#include "gs/gs_fade.c"
#include "gs/gs_polygon.c"
#include "gs/gs_native.c"
#include "gs/gs_vu1_terrain.c"
#include "gs/gs_vu1_far.c"
#include "gs/gs_far_mesh.c"
#include "gs/gs_prims2d.c"
#include "gs/gs_display.c"
#include "gs/gs_vram.c"

#endif /* _EE */
