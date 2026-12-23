/*
 * ports/o2_c/hangar_trails.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/hangar_trails.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/screen_draw.h"

#define K_VIEW_MATRIX (0x40)
#define K_PROJECTED_POINTS (0x60)
#define K_PREVIOUS_POINTS (0x74)

#define K_ANGLE_TRACKS (0xF0)
#define K_POSITION_TRACKS (0xF4)
#define K_CROSS_SECTION (0xF8)

#define K_SAMPLES (15)
#define K_CORNERS (5)
#define K_STRIPS (4)

/* the cross section just projected and the one before it, beside their
 * pixels at view + 0x60 and + 0x74 */
static Corner s_section[K_CORNERS], s_section_before[K_CORNERS];

/* 801017A8 */
u32 o2_hangar_project_mesh(u32 vertices, u32 view, u32 count)
{
    geom_view_at(view + K_VIEW_MATRIX);
    for (u32 k = 0; k < count; ++k) {
        Spot at;
        geom_project(&at, v3_at(vertices + 8 * k));
        mem_w32(view + K_PROJECTED_POINTS + 4 * k, at.xy);
        if (k < K_CORNERS) s_section[k] = corner_at(&at, 0);
    }
    return 0;
}

/* 801018D8 */
u32 o2_hangar_trail_strip(u32 hangar, u32 points, u32 age, u32 packet)
{
    const u32 ot = mem_r32(hangar + 8);
    u32 shade(u32 step) {
        const u32 value = (u32)(s32)(s16)(64 - ((s32)(step << 6)) / 15);
        return (value | value << 8 | value << 16) & 0xFFFFFFu;
    }
    const u32 nearColour = shade(age), farColour = shade(age + 1);
    for (u32 strip = 0; strip < K_STRIPS; ++strip) {
        const u32 run = gr_pos();
        GsPoly *q = dr_poly(0x3A000000u | nearColour);
        dr_rgb4(q, nearColour, farColour, farColour);
        dr_at4(q, NOTE_FRACTIONS, s_section[0], s_section[1 + strip], s_section_before[0], s_section_before[1 + strip]);
        dr_put(ot, run);
    }
    return packet;
}

/* 80101AD4 */
u32 o2_hangar_trails(u32 hangar, u32 view, u32 packet)
{
    
    GUEST_FRAME(frame, 48);
    packet = o2_hangar_draw_mode(0, mem_r32(hangar + 8), packet);
    for (u32 trail = 0; trail < 3; ++trail) {
        const u32 track = 4 * trail;
        for (u32 sample = K_SAMPLES - 1; sample > 0; --sample) {
            for (u32 component = 0; component < 3; ++component) {
                const u32 position = mem_r32(mem_r32(hangar + K_POSITION_TRACKS) + track) + 16 * sample;
                mem_w32(position + 4 * component, mem_r32(position - 16 + 4 * component));
            }
            for (u32 component = 0; component < 3; ++component) {
                const u32 angles = mem_r32(mem_r32(hangar + K_ANGLE_TRACKS) + track) + 8 * sample;
                mem_w16(angles + 2 * component, mem_r16(angles - 8 + 2 * component));
            }
        }
        for (u32 component = 0; component < 3; ++component) {
            const u32 delta = ((u32)(lib_rand())) & 31;
            const u32 angles = mem_r32(mem_r32(hangar + K_ANGLE_TRACKS) + track);
            mem_w16(angles + 2 * component, mem_r16(angles + 2 * component) + delta);
        }
        rot_matrix(mem_r32(mem_r32(hangar + K_ANGLE_TRACKS) + track), view);
        trans_matrix(view, mem_r32(mem_r32(hangar + K_POSITION_TRACKS) + track) + 16);
        geom_view_at(view);
        const u32 newest = mem_r32(mem_r32(hangar + K_POSITION_TRACKS) + track);
        v3_long_put(newest, seen_at(v3_at(hangar + 0xFC)));
        if (!o2_hangar_points_visible(mem_r32(mem_r32(hangar + K_POSITION_TRACKS) + track))) {
            o2_hangar_streak(trail, hangar);
            continue;
        }
        for (u32 sample = 0; sample < K_SAMPLES; ++sample) {
            rot_matrix(mem_r32(mem_r32(hangar + K_ANGLE_TRACKS) + track) + 8 * sample, view);
            trans_matrix(view, mem_r32(mem_r32(hangar + K_POSITION_TRACKS) + track) + 16 * sample);
            comp_matrix(hangar + 0x2C, view, view + K_VIEW_MATRIX);
            o2_hangar_project_mesh(mem_r32(hangar + K_CROSS_SECTION), view, K_CORNERS);
            if (sample) packet = o2_hangar_trail_strip(hangar, view + K_PROJECTED_POINTS, sample - 1, packet);
            for (u32 corner = 0; corner < K_CORNERS; ++corner) {
                mem_w32(view + K_PREVIOUS_POINTS + 4 * corner, mem_r32(view + K_PROJECTED_POINTS + 4 * corner));
                s_section_before[corner] = s_section[corner];
            }
        }
    }
    return o2_hangar_draw_mode(1, mem_r32(hangar + 8) + 0x3FC, packet);
}

/* 80101E4C */
u32 o2_hangar_trails_tick(u32 hangar, u32 view, u32 packet)
{
    
    GUEST_FRAME(frame, 32);
    if (mem_r32(hangar + 0x1C) == 1) mem_w32(hangar + 0x1C, 2);
    if (mem_r32(hangar + 0x1C) == 3) {
        const u32 timer = mem_r32(hangar + 0x28);
        if (((s32)(timer)) < 60) mem_w32(hangar + 0x28, timer + 1);
        else mem_w32(hangar + 0x1C, 0);
    }
    o2_hangar_camera_reset(hangar, view);
    return o2_hangar_trails(hangar, view, packet);
}
