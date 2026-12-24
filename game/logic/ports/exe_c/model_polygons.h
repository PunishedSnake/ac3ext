/* model_polygons.c (the translation) and model_native.c (the native lists) */
#ifndef AC3_MODEL_POLYGONS_H
#define AC3_MODEL_POLYGONS_H
#include <stddef.h>
#include "logic/port.h"

#define K_SCREENS (16)

#define K_DEPTHS (676)

#define K_NORMALS (1008)

#define K_CENTER_DEPTH (1014)

#define K_LOCAL_ORDER_TABLE (1016)

enum ColourPath { Stored, DepthCued, Lit };

/* a polygon of an aircraft, kept until its model is done (model_polygons.c) */
typedef struct { u32 w[12]; u16 f[4], vz[4]; u8 local, n, zs; u32 far; } ModelPoly;      /* (vz: 2^zs times the terrain's) */
ModelPoly *model_poly_next(void);                /* the next free one, or NULL: full */

/* Twice a triangle's area on the screen, in the GS's sixteenths: signed
 * 11-bit screens with paired 4-bit fractions, as gs_native.c draws them.
 * Differences fit 15 magnitude bits, so both products and their difference
 * fit s32. */
static inline s32 model_area(u32 a, u32 b, u32 c, u16 fa, u16 fb, u16 fc)
{
    if (!(fa & 256)) fa = 0;
    if (!(fb & 256)) fb = 0;
    if (!(fc & 256)) fc = 0;
    const s32 x = (s16)a * 16 + (fa & 15), y = (s16)(a >> 16) * 16 + ((fa >> 4) & 15);
    const s32 bx = (s16)b * 16 + (fb & 15), by = (s16)(b >> 16) * 16 + ((fb >> 4) & 15);
    const s32 cx = (s16)c * 16 + (fc & 15), cy = (s16)(c >> 16) * 16 + ((fc >> 4) & 15);
    return (bx - x) * (cy - y) - (by - y) * (cx - x);
}

/* a model on a page (the hangar's): see model_polygons.c */
extern bool g_model_on_page;
void model_page_flush(u32 ot);

void model_native_list(u32 work, bool quad, u32 path);   /* model_native.c */
void model_lights_forget(void);
extern s32 g_model_haze;                         /* model_draw.c */

#endif
