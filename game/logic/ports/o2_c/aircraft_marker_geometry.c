/*
 * ports/o2_c/aircraft_marker_geometry.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/aircraft_marker_geometry.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/screen_draw.h"

extern s16 g_aircraft_icon[32];     /* (aircraft_camera.c) */

/* 80103100 */
u32 o2_aircraft_marker_geometry(void)
{
    
    GUEST_FRAME(frame, 216);
    const u32 kMenu = 0x80112DC4u, kPanel = 0x80112DACu;
    const u32 corners = FRAME_AT(frame, 16), projected = FRAME_AT(frame, 48), local = FRAME_AT(frame, 80),
              position = FRAME_AT(frame, 144);
    s32 magnitude(s32 value) { return value < 0 ? wrap_neg(value) : value; }
    for (u32 slot = 0; slot < 32; ++slot) {
        u32 panel = mem_r32(kPanel);
        if (!(mem_r32(panel + 0x9D0) & (1u << slot))) continue;
        const u32 marker = mem_r32(panel + 0x9DC + 4 * slot);
        mem_w16(marker + 28, 0xFFFF); mem_w16(marker + 30, 0xFFFF);
        if (magnitude(wrap_sub(mem_r16s(marker + 12), mem_r32s(panel + 0x20))) > 1024) continue;
        if (magnitude(wrap_sub(mem_r16s(marker + 16), mem_r32s(panel + 0x28))) > 1024) continue;
        s32 extent = 128;
        if (mem_r16s(marker + 2) == 1 && mem_r16s(marker + 4) > 0) {
            const s32 total = mem_r16s(marker + 6), remaining = mem_r16s(marker + 4);
            if (!total) unported(0x80103218u, "marker growth divides by zero");
            extent = (total - remaining) * 128 / total;
            mem_w16(marker + 4, mem_r16(marker + 4) - 1);
        }
        const s32 x[] = {-extent, extent, -extent, extent}, z[] = {extent, extent, -extent, -extent};
        for (u32 corner = 0; corner < 4; ++corner) {
            mem_w16(corners + 8 * corner, x[corner]); mem_w16(corners + 8 * corner + 2, 0);
            mem_w16(corners + 8 * corner + 4, z[corner]);
        }
        rot_matrix_fast(marker + 20, local);
        for (u32 component = 0; component < 3; ++component) mem_w32(position + 4 * component, mem_r16s(marker + 12 + 2 * component));
        trans_matrix(local, position);
        panel = mem_r32(kPanel);
        geom_view_at(panel + 0x50);
        s16 turn[9];
        matrix_at(turn, local);
        const V3 at = seen_at(v3(mem_r16s(local + 20), mem_r16s(local + 24), mem_r16s(local + 28)));
        matrix_mul(geom.rot, geom.rot, turn);
        geom_move(at.x, at.y, at.z);
        Corner place[4];
        for (u32 corner = 0; corner < 4; ++corner) {
            Spot on;
            geom_project(&on, v3_at(corners + 8 * corner));
            mem_w32(projected + 8 * corner, on.xy);
            place[corner] = corner_at(&on, 0);
        }
        mem_w16(marker + 28, (mem_r16s(projected) + mem_r16s(projected + 24)) / 2);
        mem_w16(marker + 30, (mem_r16s(projected + 2) + mem_r16s(projected + 26)) / 2);
        const s32 icon = g_aircraft_icon[slot], u = icon % 10 * 16, v = icon / 10 * 16;
        const u32 run = gr_pos();
        GsPoly *q = dr_poly(0x2C808080u);
        dr_at4(q, NOTE_FRACTIONS | NOTE_PERSPECTIVE, place[0], place[1], place[2], place[3]);
        dr_image(q, (u32)(u + 32), (u32)(v - 64), (u32)(u + 47), (u32)(v - 49), 0x303F, 15);
        dr_put(mem_r32(mem_r32(kMenu) + 0x14), run);
    }
    return 0;
}
