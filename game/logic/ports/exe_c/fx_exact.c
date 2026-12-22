/*
 * ports/exe_c/fx_exact.c - sub-pixel positions for effect primitives.
 *
 * Glows, flashes and lens discs are drawn around one projected centre: the
 * game projects the centre with the GTE and places every corner at whole-pixel
 * offsets from its integer position, scaled by a radius it also rounds. Its
 * code hands us the centre's exact projection and the ratio of the exact
 * radius to the rounded one around what it draws (fx_begin, fx_records,
 * fx_end). Here each corner's exact position is
 *
 *     centre_exact + (corner - centre_integer) * ratio
 *
 * and its 1/16 pixel fraction over the integer corner goes to the GS backend
 * with the record, so the effect moves and grows smoothly instead of in whole
 * pixels.
 * Only active in the native build (gte_fast_on).
 */
#include "logic/draw.h"

static struct { bool on; s32 cx, cy; float ex, ey, ratio; } s_fx;

void fx_begin(u32 word, const Exact *centre, float ratio)
{
    s_fx.on = gte_fast_on && centre->ok;
    if (!s_fx.on) return;
    s_fx.cx = (s16)word;
    s_fx.cy = (s16)(word >> 16);
    s_fx.ex = centre->sx;
    s_fx.ey = centre->sy;
    s_fx.ratio = ratio;
}

/* 1/16 fraction (0x100 | fx | fy << 4) of one corner over its integer position */
static u16 corner_frac(u32 xy)
{
    const s32 x = (s16)xy, y = (s16)(xy >> 16);
    const float ex = s_fx.ex + (float)(x - s_fx.cx) * s_fx.ratio;
    const float ey = s_fx.ey + (float)(y - s_fx.cy) * s_fx.ratio;
    s32 fx = (s32)((ex - (float)x) * 16.0f + 1024.0f) - 1024;   /* floor */
    s32 fy = (s32)((ey - (float)y) * 16.0f + 1024.0f) - 1024;
    fx = fx < 0 ? 0 : fx > 15 ? 15 : fx;
    fy = fy < 0 ? 0 : fy > 15 ? 15 : fy;
    return (u16)(0x100 | fx | fy << 4);
}

/* the polygons of the records from run to the newest (before they are
 * linked) */
void fx_records(u32 run)
{
    if (!s_fx.on) return;
    for (const u32 end = gr_pos(); run < end; ++run) {
        GsRec *r = gr_at(run);
        if (r->kind != GR_POLY) continue;
        u16 f[4];
        for (int i = 0; i < r->poly.n; ++i) f[i] = corner_frac(r->poly.xy[i]);
        dr_notes(&r->poly, f, NULL, NOTE_DEPTH_ENTRY);   /* (placed corners: no depth of their own) */
    }
}

void fx_end(void) { s_fx.on = false; }
