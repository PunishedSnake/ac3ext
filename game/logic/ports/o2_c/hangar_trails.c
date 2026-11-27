/*
 * ports/o2_c/hangar_trails.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/hangar_trails.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_VIEW_MATRIX (0x40)
#define K_PROJECTED_POINTS (0x60)
#define K_PREVIOUS_POINTS (0x74)

#define K_ANGLE_TRACKS (0xF0)
#define K_POSITION_TRACKS (0xF4)
#define K_CROSS_SECTION (0xF8)

#define K_SAMPLES (15)
#define K_CORNERS (5)
#define K_STRIPS (4)

/* 801017A8 */
u32 o2_hangar_project_mesh(u32 vertices, u32 view, u32 count)
{
    
    for (u32 word = 0; word < 8; ++word) gte_ctc2(word, mem_r32(view + K_VIEW_MATRIX + 4 * word));
    u32 processed = 0;
    for (;;) {
        const u32 first = processed;
        u32 loaded = 0;
        do {
            gte_mtc2(2 * loaded, mem_r32(vertices));
            gte_mtc2(2 * loaded + 1, mem_r32(vertices + 4));
            vertices += 8;
            ++loaded; ++processed;
        } while (loaded < 3 && ((s32)(processed)) < ((s32)(count)));
        gte_op(0x280030u);
        for (u32 vertex = 0; vertex < loaded; ++vertex)
            mem_w32(view + K_PROJECTED_POINTS + 4 * (first + vertex), gte_mfc2(12 + vertex));
        if (((s32)(processed)) >= ((s32)(count)))
            return loaded == 3 ? 0 : view + K_PROJECTED_POINTS + 4 * (processed - 1);
    }
}

/* 801018D8 */
u32 o2_hangar_trail_strip(u32 hangar, u32 points, u32 age, u32 packet)
{
    
    const u32 ot = mem_r32(hangar + 8);
    u32 shade(u32 step) {
        const s32 faded = 64 - ((s32)(step << 6)) / 15;
        const u32 value = ((u32)(((s16)(faded))));
        return value | (value << 8) | (value << 16);
    }
    const u32 nearColour = shade(age), farColour = shade(age + 1);
    for (u32 strip = 0; strip < K_STRIPS; ++strip) {
        mem_w32(packet + 4, nearColour); mem_w32(packet + 12, nearColour);
        mem_w32(packet + 20, farColour); mem_w32(packet + 28, farColour);
        mem_w32(packet + 8, mem_r32(points));
        mem_w32(packet + 16, mem_r32(points + 4 + 4 * strip));
        mem_w32(packet + 24, mem_r32(points + 20));
        mem_w32(packet + 32, mem_r32(points + 24 + 4 * strip));
        mem_w8(packet + 7, 0x3A);
        mem_w32(packet, mem_r32(ot) | 0x08000000u);
        mem_w32(ot, packet & 0x00FFFFFFu);
        packet += 36;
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
        for (u32 word = 0; word < 8; ++word) gte_ctc2(word, mem_r32(view + 4 * word));
        gte_mtc2(0, mem_r32(hangar + 0xFC));
        gte_mtc2(1, mem_r32(hangar + 0x100));
        gte_op(0x480012u);
        const u32 newest = mem_r32(mem_r32(hangar + K_POSITION_TRACKS) + track);
        for (u32 component = 0; component < 3; ++component) mem_w32(newest + 4 * component, gte_mfc2(25 + component));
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
            for (u32 corner = 0; corner < K_CORNERS; ++corner)
                mem_w32(view + K_PREVIOUS_POINTS + 4 * corner, mem_r32(view + K_PROJECTED_POINTS + 4 * corner));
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
