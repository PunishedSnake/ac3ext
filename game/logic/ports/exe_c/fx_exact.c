/*
 * ports/exe_c/fx_exact.c - sub-pixel positions for effect primitives.
 *
 * Glows, flashes and lens discs are drawn around one projected centre: the
 * game projects the centre and places every corner at whole-pixel
 * offsets from its integer position, scaled by a radius it also rounds. Its
 * code hands us the centre as projected (Spot) and the ratio of the exact
 * radius to the rounded one around what it draws (fx_begin, fx_records,
 * fx_end). Here each corner's exact position is
 *
 *     centre_exact + (corner - centre_integer) * ratio
 *
 * and its 1/16 pixel fraction over the integer corner goes to the GS backend
 * with the record, so the effect moves and grows smoothly instead of in whole
 * pixels.
 */
#include "logic/draw.h"

static struct { bool on; s32 cx, cy; float ex, ey, ratio; } s_fx;

void fx_begin(const Spot *centre, float ratio)
{
    s_fx.on = centre->z > 0;
    if (!s_fx.on) return;
    s_fx.cx = (s16)centre->xy;
    s_fx.cy = (s16)(centre->xy >> 16);
    s_fx.ex = (float)centre->ex * (1.0f / 4096.0f);
    s_fx.ey = (float)centre->ey * (1.0f / 4096.0f);
    s_fx.ratio = ratio;
}

/* 1/16 fraction (fx | fy << 4) of one corner over its integer position */
static u8 corner_frac(u32 xy)
{
    const s32 x = (s16)xy, y = (s16)(xy >> 16);
    const float ex = s_fx.ex + (float)(x - s_fx.cx) * s_fx.ratio;
    const float ey = s_fx.ey + (float)(y - s_fx.cy) * s_fx.ratio;
    s32 fx = (s32)((ex - (float)x) * 16.0f + 1024.0f) - 1024;   /* floor */
    s32 fy = (s32)((ey - (float)y) * 16.0f + 1024.0f) - 1024;
    fx = fx < 0 ? 0 : fx > 15 ? 15 : fx;
    fy = fy < 0 ? 0 : fy > 15 ? 15 : fy;
    return (u8)(fx | fy << 4);
}

/* the polygons of the records from run to the newest (before they are
 * linked) */
void fx_records(u32 run)
{
    if (!s_fx.on) return;
    for (const u32 end = gr_pos(); run < end; ++run) {
        GsRec *r = gr_at(run);
        if (r->kind != GR_POLY) continue;
        r->poly.notes = NOTE_FRACTIONS;                  /* (placed corners: no depth of their own) */
        for (int i = 0; i < r->poly.n; ++i) r->poly.frac[i] = corner_frac(r->poly.xy[i]);
    }
}

void fx_end(void) { s_fx.on = false; }
