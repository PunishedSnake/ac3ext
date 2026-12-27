/*
 * ports/exe_e/sun_cross.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/sun_cross.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"

/* 8008D678 */
u32 draw_sun_cross(u32 context)
{
    
    const u32 kSunColour = 0x00C04343u, kRayColour = 0x3A010101u;
    geom_far(0, 0, 0);
    mem_w32(context + 44, kSunColour);
    mem_w32(context + 48, hazed(kSunColour, 1118));
    Spot at;
    geom_project(&at, v3(0, 0, -32));
    mem_w32(context + 24, at.xy);
    const s32 depth = at.z >> (mem_r32(context + 12) & 31u);
    const u32 focal = (u32)(s16)geom.h;
    if (((u32)(depth)) - 31u >= 0x77D9u) return focal << 4;
    mem_w32(context + 40, wrap_div(((s32)(focal * 30u)), depth).lo);
    const u32 ot = mem_r32(context) + 4u * ((u32)(depth >> 3));
    if (mem_r32s(context + 40) < 8) mem_w32(context + 40, 8);
    const u32 cx = mem_r16(context + 24), cy = mem_r16(context + 26), centre = mem_r32(context + 24), run = gr_pos();
    dr_additive();
    const s32 radius = mem_r32s(context + 40);
    const s32 thin = (radius >> 4) ? radius >> 4 : 1, half = radius >> 1, quarter = radius >> 2;
    /* a ray: from one point through the centre to the other, a quad on each
     * side of it */
    void ray(u32 colour, s32 x0, s32 y0, s32 x1, s32 y1, s32 side_x, s32 side_y) {
        for (s32 side = 1; side >= -1; side -= 2) {
            GsPoly *q = dr_poly(kRayColour);
            dr_rgb4(q, colour, kRayColour, kRayColour);
            dr_xy4(q, dr_pt(cx + x0, cy + y0), centre, dr_pt(cx + side * side_x, cy + side * side_y), dr_pt(cx + x1, cy + y1));
        }
    }
    ray(mem_r32(context + 48), -radius, -radius, radius, radius, thin, -thin);
    ray(mem_r32(context + 48), half, -half, -half, half, -thin, -thin);
    ray(mem_r32(context + 44), -quarter, 0, quarter, 0, 0, -quarter);
    fx_begin(&at, (float)(s32)(focal * 30u) * (float)(1u << (mem_r32(context + 12) & 31u)) / (float)at.z / (float)radius);
    fx_records(run);
    fx_end();
    mem_w32(context + 4, dr_link(ot, run, mem_r32(context + 4)));
    return cy + quarter;
}
