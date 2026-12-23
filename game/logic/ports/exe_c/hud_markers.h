/*
 * ports/exe_c/hud_markers.h - the HUD's marks on the world, collected by
 * hud_attitude.c, hud_scales.c and hud_markers.c while they work them out;
 * hud_markers.c draws them. The numbers are the original's.
 */
#ifndef AC3_LOGIC_PORTS_EXE_C_HUD_MARKERS_H
#define AC3_LOGIC_PORTS_EXE_C_HUD_MARKERS_H

#include "logic/hud_draw.h"

typedef struct { u32 rgb[2], at[2]; } HudEdge;
typedef struct { u32 rgb[3]; Corner at[3]; } HudFace;
typedef struct {
    u32 lines, edges, faces, letters, digits;
    HudEdge line[64], edge[8];              /* one colour; from one colour to another */
    HudFace face[4];                        /* the attitude's four faces */
    GsRec letter[12], digit[8];             /* the compass's; the pitch in degrees */
    u32 ring, ring_at;                      /* the gun's ring: its palette (0: none), its corner */
    u32 arrow, arrow_at[3];                 /* to the target */
} HudMarkers;
extern HudMarkers g_markers;

AC3_INLINE void marker_line(u32 rgb, u32 a, u32 b)
{
    HudMarkers *const m = &g_markers;
    if (m->lines < AC3_COUNT(m->line)) m->line[m->lines++] = (HudEdge){ { rgb, rgb }, { a, b } };
}
/* the record written last into list (room for max), instead of the picture */
AC3_INLINE void marker_keep(GsRec *list, u32 *n, u32 max)
{
    const u32 at = gr_pos() - 1;
    if (*n < max) list[(*n)++] = *gr_at(at);
    gr_drop(at);
}

#endif
