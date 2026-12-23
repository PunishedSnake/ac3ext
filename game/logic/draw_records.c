/*
 * logic/draw_records.c - what a producer knows of its polygons' corners
 * (logic/draw.h).
 */
#include "logic/draw.h"

int g_world_quads_on = 1;       /* (native_batch +524288 off: draw.h) */
int g_own_depth = 1;            /* 0: depths by position, as before (native_batch +128) */
u32 g_own_depth_polys, g_entry_depth_polys;   /* (per heartbeat window) */

void dr_notes(GsPoly *q, const u16 *frac, const u16 *z, int kind)
{
    int have = frac != NULL;
    for (int i = 0; have && i < q->n; i++) if (!(frac[i] & 0x100)) have = 0;
    if (have) for (int i = 0; i < q->n; i++) q->frac[i] = (u8)frac[i];
    if (!g_own_depth) kind = NOTE_DEPTH_BY_POSITION;
    if (kind == NOTE_DEPTH_OWN) {
        for (int i = 0; i < q->n; i++) q->z[i] = z[i];
        ++g_own_depth_polys;
        if (gte_terrain_tag) kind |= NOTE_TERRAIN;
    } else if (kind == NOTE_DEPTH_ENTRY) ++g_entry_depth_polys;
    q->notes = (u8)(kind | (have ? NOTE_FRACTIONS : 0));
}
