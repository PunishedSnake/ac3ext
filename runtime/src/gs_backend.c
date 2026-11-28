/* GS-native PS1 GPU backend (EE build).
 *
 * PS1 VRAM lives in GS memory as a 1024x512 PSMCT16 buffer (1 MB at page 0).
 * A PSMCT16 pixel has the PS1 bit layout (5:5:5 + top bit), so:
 *   - every primitive draws straight into that buffer (FRAME = the mirror),
 *   - 15-bit textures and render-to-texture sample the same buffer,
 *   - the display reads the PS1 framebuffer in place (no per-frame upload).
 * 4/8-bit CLUT textures: a PS1 texture page's index bytes are the GS
 * PSMT4/PSMT8 byte layout, so the page uploads raw (from the EE-side VRAM
 * copy, which tracks CPU uploads, fills and copies) into a texture cache;
 * palettes load straight from the mirror (TEX0 CSM2: CLUT X in units of 16
 * pixels, the PS1 CLUT addressing).
 *
 * PS1 rules mapped to GS features:
 *   texel 0000h transparent      TEXA AEM=1 (black with A=0 -> alpha 0) + alpha test
 *   STP texels blend, others not PABE (blend only when alpha MSB set): TA1=80h, TA0=40h
 *   semi-transparency modes 0-3  ALPHA with FIX = 40h/80h/80h/20h
 *   mask set / mask check        FBA / DATE (DATM=0)
 *   texture window               CLAMP REGION_REPEAT
 *   dithering                    DTHE with the PS1 matrix in DIMX
 *   draw area / offset           SCISSOR / vertex offset
 * The EE-side VRAM copy (g_vram) stays authoritative for CPU-written data
 * (CLUT texture pages, 24-bit FMV display, VRAM->CPU reads).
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
#include "gs/gs_texcache.c"
#include "gs/gs_state.c"
#include "gs/gs_hires.c"
#include "gs/gs_fade.c"
#include "gs/gs_polygon.c"
#include "gs/gs_native.c"
#include "gs/gs_prims2d.c"
#include "gs/gs_display.c"

#endif /* _EE */
