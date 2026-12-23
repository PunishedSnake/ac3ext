/*
 * ports/exe_e/horizon_fan.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/horizon_fan.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"

/* 8008C9D4 */
u32 draw_horizon_fan(u32 context)
{
    
    GUEST_FRAME(frame, 56);
    const u32 kSavedView = 16, kRotation = 48, kScale = 80, kCentre = 128, kRim = 136;
    const u32 descriptor = mem_r32(mem_r32(G_WORLD) + 580), colour = mem_r32(descriptor + 112);
    if (!(mem_r32(mem_r32(0x800BCF90u) + 1480) & 4) || !colour) return descriptor;
    geom_view_put(context + kSavedView);
    for (u32 k = 0; k < 4; ++k) mem_w16(context + kCentre + 2 * k, (u32)geom.light[k]);     /* (the sun's direction) */
    mem_w32(context + kCentre, surface_angles(context + kCentre)); mem_w16(context + kCentre + 4, 0);
    rot_matrix_yxz_fast(context + kCentre, context + kRotation);
    mem_w32(context + kScale, 4096); mem_w32(context + kScale + 4, 0);
    mem_w32(context + kScale + 8, 2457); mem_w32(context + kScale + 12, 0);
    mem_w32(context + kScale + 16, 3072);
    mul_matrix2(context + kScale, context + kRotation);
    mem_w16(context + kCentre, 0); mem_w16(context + kCentre + 2, 0); mem_w16(context + kCentre + 4, 240);
    apply_matrix_sv(context + kRotation, context + kCentre, context + kCentre);
    for (u32 vertex = 0; vertex < 16; ++vertex) {
        const u32 point = context + kRim + 8 * vertex, trig = 0x800B7104u + 1024 * vertex;
        mem_w16(point, mem_r16s(trig) / 64); mem_w16(point + 2, (96 * mem_r16s(trig + 2)) / 4096);
        mem_w16(point + 4, 220);
        apply_matrix_sv(context + kRotation, point, point);
    }
    geom_rot_at(context + kSavedView);
    Spot at;
    geom_project(&at, v3_at(context + kCentre));
    const Corner middle = corner_at(&at, 0);
    Corner rim[16];
    const u32 anchor = mem_r32(context + 1016);
    u32 run = gr_pos();
    dr_state(0xE6000000u);
    const u32 packet = dr_link(anchor + 76, run, mem_r32(context + 4));
    run = gr_pos();
    dr_state(0xE6000002u);
    const u32 centre = at.xy;
    mem_w32(context + kCentre, centre);
    for (u32 vertex = 0; vertex < 16; ++vertex) {
        const u32 point = context + kRim + 8 * vertex;
        geom_project(&at, v3_at(point));
        mem_w32(point - 4, screen_outcode(point - 8)); mem_w32(point, at.xy);
        rim[vertex] = corner_at(&at, 0);
    }
    mem_w32(context + 260, screen_outcode(context + 256));
    mem_w32(context + 264, mem_r32(context + kRim)); mem_w32(context + 268, mem_r32(context + kRim + 4));
    u32 previous = mem_r32(context + kRim), previous_code = mem_r32(context + kRim + 4);
    const u32 centre_code = mem_r32(context + kCentre + 4);
    for (u32 vertex = 0; vertex < 16; ++vertex) {
        const u32 point = context + kRim + 8 * (vertex + 1), next = mem_r32(point), next_code = mem_r32(point + 4);
        if (!(centre_code & previous_code & next_code)) {
            if (screen_area(centre, previous, next) > 0) {
                GsPoly *q = dr_poly(0x32030303u);
                dr_at3(q, NOTE_FRACTIONS, rim[vertex], rim[(vertex + 1) & 15], middle);
                dr_rgb3(q, 0x00030303u, colour);
            }
        }
        previous = next; previous_code = next_code;
    }
    dr_state(0xE6000000u);
    mem_w32(context + 4, dr_link(anchor - 76, run, packet));   /* (the fan, then the mask reset) */
    return mem_r32(context + 4);
}
