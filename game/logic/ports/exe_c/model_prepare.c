/*
 * ports/exe_c/model_prepare.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/model_prepare.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "logic/terrain_variety.h"

#define K_DISPLAY_STRIDE (16)
#define K_SUBMESH_STRIDE (56)
#define K_AIRCRAFT_STRIDE (160)
#define K_STATIC_STRIDE (20)

#define K_SUBMESH_CALLBACKS (0x800B2C48u)
#define K_AIRCRAFT_CALLBACKS (0x800B2C60u)

/* The original Manhattan gate cuts through large, multipart scenery
 * on diagonal approaches. Beyond it, project the origin without packing
 * the world delta into signed halfwords. The static entry has a spare
 * halfword at +14, so its Z translation can use the full word at +12. */
static int scenery_origin(const s32 v[3], const s16 r[9], s32 out[3],
                          s32 radius, s32 h, s32 hw, s32 hh)
{
    for (int i = 0; i < 3; ++i)
        out[i] = (s32)(((s64)r[3*i] * v[0] + (s64)r[3*i+1] * v[1] + (s64)r[3*i+2] * v[2]) >> 12);
    if (out[2] <= 0 || out[2] >= SCENERY_LIMIT || h <= 0) return 0;
    for (int i = 0; i < 2; ++i) {
        if (out[i] < -32768 || out[i] > 32767) return 0;
        const s32 half = i ? hh : hw;
        if ((s64)AC3_ABS(out[i]) * h > (s64)half * out[2] + (s64)(h + half) * radius) return 0;
    }
    return 1;
}

/* The aircraft the camera flies behind is not drawn as it lies in the air: it
 * leans with the stick, ahead of the camera, which takes a while to follow.
 * How it is turned from the eye, into angles; thrust: how the stick is held
 * (its nozzles). Its place from the eye is -view[44..48] / 64. */
static void lean_angles(u32 view, u32 thrust, u32 angles)
{
    const s32 damp = 4096 - AC3_MIN(4096, 4 * (AC3_ABS(mem_r16s(view + 180)) + AC3_ABS(mem_r16s(view + 182))));
    const s32 pitch = wrap_mul(mem_r16s(thrust + 2) >> 4, damp) / 4096;
    const s32 yaw = wrap_mul(mem_r16s(thrust + 4) >> 6, damp) / 4096;
    const s32 roll = wrap_mul(mem_r16s(thrust) >> 3, damp) / 4096;
    mem_w16(angles, mem_r16(view + 180) - (u32)pitch);
    mem_w16(angles + 2, mem_r16(view + 182) - (u32)yaw);
    mem_w16(angles + 4, mem_r16(view + 184) - (u32)roll);
}
/* Is entity i drawn so? Then its matrix (nine halfwords, from the aircraft to the eye). */
bool aircraft_leans(u32 i, u32 matrix)
{
    const u32 view = mem_r32(mem_r32(G_WORLD) + 40);
    if (mem_r32(view + 200) != i || !(mem_r32(view + 80) & 6u) || !(mem_r8(slot(i) + 5) & 1u)) return false;   /* (display_aircraft_list) */
    GUEST_FRAME(f, 0x20);
    lean_angles(view, mem_r32(0x800BD090u), FRAME_AT(f, 0x10));
    rot_matrix_yxz_t(FRAME_AT(f, 0x10), matrix);
    return true;
}

/* 80067494 */
u32 prepare_model_entries(u32 models, u32 display, u32 submeshes, u32 selectedAircraft, u32 otherAircraft, u32 statics, u32 hitList)
{
    
    GUEST_FRAME(frame, 0x98);
    const u32 world = mem_r32(G_WORLD), view = mem_r32(world + 40);
    const s32 projection = mem_r16s(view + 36), nearDistance = 12 * projection;
    s32 halfWidth = mem_r16s(view + 32) >> 1, halfHeight = mem_r16s(view + 34) >> 1;
    /* MODEL DETAIL (Re-Sublimation; the PC port's setting): the distances at
     * which aircraft and ground objects switch to their simpler models,
     * 1x (the game's), 2x or 4x farther. The picture is 2x the PS1's, so the
     * simpler models showed at twice the size they were made for. */
    const s32 lod = 1 << g_setting[SET_MODEL_DETAIL];
    const u32 statics0 = statics;
    const u32 objectMatrix = FRAME_AT(frame, 0x10), cockpitAngles = FRAME_AT(frame, 0x30);
    mem_w32(FRAME_AT(frame, 0x98), models);
    mem_w32(FRAME_AT(frame, 0x48), ((u32)(projection))); mem_w32(FRAME_AT(frame, 0x44), ((u32)(nearDistance)));
    mem_w32(FRAME_AT(frame, 0x38), view + 4); mem_w32(FRAME_AT(frame, 0x3C), world + 76); mem_w32(FRAME_AT(frame, 0x40), world + 108);
    mem_w32(FRAME_AT(frame, 0x4C), ((u32)(halfWidth))); mem_w32(FRAME_AT(frame, 0x50), ((u32)(halfHeight)));
    
    Spot at;                    /* where the model is */
    void projectOrigin(s32 x, s32 y, s32 z) {
        geom_rot_at(world + 76);
        geom_project(&at, v3((s16)x, (s16)y, (s16)z));
    }
    void storeTranslation(u32 entry) {
        v3_long_put(entry, at.view);
    }
    void composeRotation(u32 output) {
        s16 m[9];
        matrix_at(m, objectMatrix);
        matrix_mul(m, geom.rot, m);
        for (u32 k = 0; k < 9; ++k) mem_w16(output + 2 * k, (u32)m[k]);
    }
    void rememberCallLocals(void) {
        mem_w32(FRAME_AT(frame, 0x58), view); mem_w32(FRAME_AT(frame, 0x5C), statics + 12);
        mem_w32(FRAME_AT(frame, 0x64), submeshes); mem_w32(FRAME_AT(frame, 0x68), display);
    }
    bool screenVisible(s32 depth, s32 radius) {
        if (depth < -radius) return false;
        const u32 screen = at.xy;
        s32 margin = ((s32)(wrap_div(wrap_mul(radius, projection), AC3_MAX(1, depth)).lo));
        if (wrap_mul(radius, 16) < margin) margin = wrap_mul(radius, 4);
        return wrap_add(halfWidth, margin) >= AC3_ABS(((s16)(screen)))
            && wrap_add(halfHeight, margin) >= AC3_ABS(((s32)(screen)) >> 16);
    }
    void appendHit(void) {
        const u32 entity = mem_r32(display + 12);
        if (!entity) return;
        const u32 count = mem_r32(hitList), screen = at.xy, out = hitList + 8 * count;
        mem_w32(out + 4, entity); mem_w16(out + 8, screen); mem_w16(out + 10, screen >> 16);
        mem_w32(hitList, count + 1);
    }
    while (mem_r8(display) != 255) {
        const u32 position = mem_r32(display + 8);
        const s32 dx = wrap_sub(mem_r32s(position), mem_r32s(view + 4));
        const s32 dy = wrap_sub(mem_r32s(position + 4), mem_r32s(view + 8));
        const s32 dz = wrap_sub(mem_r32s(position + 8), mem_r32s(view + 12));
        const s32 distance = AC3_ABS(dx >> 10) + AC3_ABS(dy >> 10) + AC3_ABS(dz >> 10);
        const u32 kind = mem_r8(display + 4);
        const int extra = distance > 139288;
        if (!extra || (!(kind & 15) && g_view_distance)) {
            if (kind & 15) {
                const u32 thrust = mem_r32(0x800BD090u);
                mem_w32(FRAME_AT(frame, 0x6C), thrust);
                const u32 modelIndex = 4 * mem_r8(display) + (wrap_mul(nearDistance, 4 * lod) < distance ? 2u
                                                          : wrap_mul(nearDistance, 2 * lod) < distance ? 1u : 0u);
                const u32 model = mem_r32(mem_r32(models + 12) + 4 * modelIndex);
                const u32 detail = nearDistance < distance ? 0u : (nearDistance >> 1) < distance ? 1u : 2u;
                const u32 shift = 2 - detail, vertices = mem_r32(model + 4 + 4 * detail);
                projectOrigin((dx >> 10) >> shift, (dy >> 10) >> shift, (dz >> 10) >> shift);
                if (kind & 9) {
                    mem_w8(submeshes, mem_r8(display + 1)); mem_w16(submeshes + 2, mem_r16(display + 2));
                    mem_w32(submeshes + 8, detail); mem_w32(submeshes + 16, model); mem_w32(submeshes + 12, vertices);
                    mem_w32(submeshes + 4, mem_r32(models + 12) + 4 * modelIndex);
                    mem_w32(submeshes + 52, mem_r32(K_SUBMESH_CALLBACKS + 4 * mem_r8(display + 6)));
                    storeTranslation(submeshes + 40);
                }
                const bool selected = (kind & 2) != 0;
                const u32 aircraft = selected ? selectedAircraft : otherAircraft;
                mem_w32(aircraft + 152, selected ? thrust : 0);
                mem_w32(aircraft + 156, selected ? mem_r32(K_AIRCRAFT_CALLBACKS + 4 * mem_r8(display + 7)) : 0);
                const u32 parts = mem_r32(mem_r32(models + 12) + 12);
                for (u32 part = 0; part < 2; ++part) {
                    const u32 header = mem_r32(parts + 4 * part);
                    mem_w32(aircraft + 4 + 4 * part, mem_r32(header + 4 + 4 * detail));
                    mem_w32(aircraft + 24 + 4 * part, header);
                }
                mem_w32(aircraft + 32, mem_r32(parts + 8)); mem_w32(aircraft + 36, mem_r32(parts + 28)); mem_w32(aircraft + 40, mem_r32(parts + 36));
                if (selected) {
                    for (u32 control = 0; control < 10; ++control) {
                        const u32 stream = mem_r32(mem_r32(parts + 8 + 4 * control) + 4 + 4 * detail);
                        mem_w32(aircraft + 44 + 4 * control, stream);
                        if (control == 0) mem_w32(aircraft + 12, stream);
                        if (control == 5) mem_w32(aircraft + 16, stream);
                        if (control == 7) mem_w32(aircraft + 20, stream);
                    }
                } else {
                    const u32 front = mem_r32(mem_r32(parts + 8) + 4 + 4 * detail);
                    const u32 middle = mem_r32(mem_r32(parts + 28) + 4 + 4 * detail);
                    mem_w32(aircraft + 20, mem_r32(mem_r32(parts + 36) + 4 + 4 * detail));
                    mem_w32(aircraft + 12, front); mem_w32(aircraft + 16, middle);
                }
                mem_w32(aircraft, detail); storeTranslation(aircraft + 108);
                const s32 depth = at.view.z >> detail, radius = mem_r16s(model + 2) >> shift;
                if (depth >= -radius) {
                    if (selected || (kind & 4)) mem_w32(aircraft + 84, ((u32)(depth)));
                    if (screenVisible(depth, radius)) {
                        rememberCallLocals(); rot_matrix_yxz(position + 16, objectMatrix);
                        appendHit();
                        if (kind & 9) {
                            composeRotation(submeshes + 20); submeshes += K_SUBMESH_STRIDE;
                        } else {
                            if (selected && mem_r8(display + 5)) {
                                rememberCallLocals();
                                lean_angles(view, thrust, cockpitAngles);
                                rot_matrix_yxz_t(cockpitAngles, aircraft + 88);
                                for (u32 axis = 0; axis < 3; ++axis)
                                    mem_w32(aircraft + 108 + 4 * axis, ((u32)(-mem_r16s(view + 44 + 2 * axis) >> (6 - detail))));
                            } else composeRotation(aircraft + 88);
                            geom_rot_at(world + 108);
                            composeRotation(aircraft + 120);
                            if (selected) selectedAircraft += K_AIRCRAFT_STRIDE; else otherAircraft += K_AIRCRAFT_STRIDE;
                        }
                    }
                }
            } else {
                const int wide = extra || (g_view_distance &&
                    (AC3_ABS(dx >> 12) >= 32768 || AC3_ABS(dy >> 12) >= 32768 || AC3_ABS(dz >> 12) >= 32768));
                if (!extra) projectOrigin(dx >> 12, dy >> 12, dz >> 12);
                mem_w8(statics, mem_r8(display + 1)); mem_w16(statics + 2, mem_r16(display + 2));
                const u32 modelRef = mem_r32(models + 20) + 4 * mem_r8(display), model = mem_r32(modelRef);
                mem_w32(statics + 4, modelRef); mem_w32(statics + 16, model);
                tv_note_static((statics - statics0) / K_STATIC_STRIDE, mem_r32s(position) >> 12, mem_r32s(position + 8) >> 12);   /* (TERRAIN VARIETY) */
                s32 origin[3];
                int visible;
                if (wide) {
                    if (!extra && screenVisible(at.view.z, mem_r16s(model + 2))) appendHit();
                    const s32 v[3] = { dx >> 12, dy >> 12, dz >> 12 };
                    s16 r[9];
                    for (int j = 0; j < 9; ++j) r[j] = mem_r16s(world + 76 + 2*j);
                    visible = scenery_origin(v, r, origin, mem_r16(model + 2), projection, halfWidth, halfHeight);
                } else {
                    origin[0] = at.view.x; origin[1] = at.view.y; origin[2] = at.view.z;
                    visible = screenVisible(origin[2], mem_r16s(model + 2));
                }
                if (visible) {
                    mem_w16(statics + 8, (u32)origin[0]);
                    mem_w16(statics + 10, (u32)origin[1]);
                    mem_w32(statics + 12, (u32)origin[2]);
                    statics += K_STATIC_STRIDE;
                    mem_w32(FRAME_AT(frame, 0xAC), statics);
                    if (!wide) appendHit();
                }
            }
        }
        display += K_DISPLAY_STRIDE;
    }
    mem_w32(submeshes + 8, 0xFFFFFFFFu); mem_w32(selectedAircraft, 0xFFFFFFFFu); mem_w32(otherAircraft, 0xFFFFFFFFu);
    mem_w32(statics + 16, 0);
    return 0xFFFFFFFFu;
}

/* 80068334 */
u32 draw_model_pass(u32 models, u32 orderTable, u32 packets, u32 hitList)
{
    
    GUEST_FRAME(frame, 0x1AD0);
    const u32 display = FRAME_AT(frame, 0x20), submeshes = FRAME_AT(frame, 0x620), selected = FRAME_AT(frame, 0x1458);
    const u32 other = FRAME_AT(frame, 0x1638), statics = FRAME_AT(frame, 0x1818);
    mem_w32(hitList, 0);
    display_ground_list(display_aircraft_list(display));
    mem_w32(FRAME_AT(frame, 0x18), hitList); mem_w32(FRAME_AT(frame, 0x10), other); mem_w32(FRAME_AT(frame, 0x14), statics);
    prepare_model_entries(models, display, submeshes, selected, other, statics, hitList);
    const u32 work = 0x1F800000u;
    mem_w32(work, orderTable); mem_w32(work + 4, packets);
    animate_models(statics, work); animate_submeshes(submeshes, work); animate_aircraft(selected, work);
    set_rot_matrix(mem_r32(G_WORLD) + 76);
    terrain_models(statics, work); draw_submeshes(submeshes, work);
    mem_w16(work + 1012, mem_r16(mem_r32(G_WORLD) + 12));
    draw_aircraft_models(selected, work);
    draw_aircraft_models(other, work);
    return mem_r32(work + 4);
}
