/*
 * ports/o2_c/model_scene.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/model_scene.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_WORLD (0x800BCE54u)
#define K_OBJECTS (0x800BCE5Cu)

#define K_ACTIVE (0x14000u)
#define K_CAMERA (0x28)
#define K_HEIGHT_MAP (0x80112DC8u)

/* 801073B0 */
u32 o2_model_scene_list(u32 output)
{
    
    const u32 camera = mem_r32(mem_r32(K_WORLD) + K_CAMERA);
    const u32 excluded = mem_r32(camera + 0xC4), selected = mem_r32(camera + 0xC8);
    for (u32 slot = 0; slot < 32; ++slot) {
        const u32 object = mem_r32(mem_r32(K_OBJECTS) + 4 * slot);
        if ((mem_r32(object) & K_ACTIVE) != K_ACTIVE || slot == excluded) continue;
        u32 category = 1;
        if (mem_r8(object + 5) & 1u) {
            category = 4;
            if (slot == selected && (mem_r32(mem_r32(mem_r32(K_WORLD) + K_CAMERA) + 0x50) & 6u))
                category = 2;
        }
        mem_w8(output + 4, category);
        mem_w8(output, mem_r8(object + 4));
        mem_w8(output + 1, mem_r8(object + 5));
        mem_w32(output + 8, object + 8);
        mem_w16(output + 2, mem_r16(object + 6));
        mem_w32(output + 12, mem_r32(object));
        const s32 kind = mem_r16s(object + 0x48);
        const u32 material = kind == 43 ? 3 : kind == 35 ? 4 : kind == 36 ? 5 : 0;
        mem_w16(output + 6, material);
        mem_w8(output + 5, slot == selected ? 1 : 0);
        output += 16;
    }
    mem_w8(output, 255);
    return output;
}

/* 8010817C */
u32 o2_model_scene_draw(u32 view, u32 ot, u32 packet, u32 count)
{
    
    GUEST_FRAME(frame, 0x1740);
    const u32 objects = FRAME_AT(frame, 0x20), submeshes = FRAME_AT(frame, 0x420);
    const u32 aircraft = FRAME_AT(frame, 0x1220), overlays = FRAME_AT(frame, 0x1360);
    const u32 models = FRAME_AT(frame, 0x14A0);
    mem_w32(count, 0);
    o2_model_scene_list(objects);
    mem_w32(FRAME_AT(frame, 16), overlays);
    mem_w32(FRAME_AT(frame, 20), models);
    mem_w32(FRAME_AT(frame, 24), count);
    o2_model_classify(view, objects, submeshes, aircraft, overlays, models, count);
    const u32 scratch = 0x1F800000u;
    mem_w32(scratch, ot);
    mem_w32(scratch + 4, packet);
    animate_models(models, scratch);
    animate_submeshes(submeshes, scratch);
    animate_aircraft(aircraft, scratch);
    set_rot_matrix(mem_r32(K_WORLD) + 0x4C);
    terrain_models(models, scratch);
    draw_submeshes(submeshes, scratch);
    mem_w16(scratch + 0x3F4, mem_r16(mem_r32(K_WORLD) + 12));
    draw_aircraft_models(aircraft, scratch);
    draw_aircraft_models(overlays, scratch);
    return mem_r32(scratch + 4);
}

/* 801016A4 */
u32 o2_hangar_camera_reset(u32 hangar, u32 view)
{
    
    GUEST_FRAME(frame, 40);
    const u32 kAngles = 0x88, kPosition = 0x90, kCameraMatrix = 0x4C;
    const u32 kInverse = 0x2C, kInverseTranslation = 0xA0, kViewTranslation = 0xD8;
    for (u32 offset = kAngles; offset <= 0x98; offset += 4) mem_w32(hangar + offset, 0);
    rot_matrix(hangar + kAngles, hangar + kCameraMatrix);
    for (u32 component = 0; component < 3; ++component)
        mem_w32(view + kViewTranslation + 4 * component, 0u - mem_r32(hangar + kPosition + 4 * component));
    trans_matrix(hangar + kCameraMatrix, view + kViewTranslation);
    for (u32 word = 0; word < 8; ++word)
        mem_w32(hangar + kInverse + 4 * word, mem_r32(hangar + kCameraMatrix + 4 * word));
    transpose_matrix(hangar + kCameraMatrix, hangar + kInverse);
    apply_matrix_lv(hangar + kInverse, view + kViewTranslation, hangar + kInverseTranslation);
    return trans_matrix(hangar + kInverse, hangar + kInverseTranslation);
}

/* 80101A0C */
u32 o2_hangar_points_visible(u32 points)
{
    
    bool visible = false;
    for (u32 point = 0; point < 15; ++point) {
        const u32 position = points + 16 * point;
        const s32 x = mem_r32s(position), y = mem_r32s(position + 4), z = mem_r32s(position + 8);
        if (z < 4096 || z > 32768) continue;
        const s32 halfWidth = z * 160 / 250, halfHeight = z * 240 / 250;
        if (x >= -halfWidth && x <= halfWidth && y >= -halfHeight && y <= halfHeight)
            visible = true;
    }
    return visible ? 1 : 0;
}

/* 8010417C */
u32 o2_aircraft_height_sample(u32 x, u32 y, u32 corner)
{
    
    const s32 selectedCorner = ((s16)(corner));
    if (selectedCorner == 1 || selectedCorner == 3) ++x;
    if (selectedCorner == 2 || selectedCorner == 3) ++y;
    const s32 gridX = ((s16)(x)), gridY = ((s16)(y));
    const s32 pixel = gridX + 258 * (gridY + 128) + 128;
    const s32 byteOffset = ((s16)(pixel / 2));
    const u32 packed = mem_r8(mem_r32(K_HEIGHT_MAP) + ((u32)(byteOffset)));
    return ((packed >> ((x & 1u) * 4)) & 15u) * 128;
}
