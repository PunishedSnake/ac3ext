/*
 * ports/o2_c/model_classify.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/model_classify.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 80107518 */
u32 o2_model_classify(u32 view, u32 objects, u32 submeshes, u32 aircraft, u32 overlays, u32 models, u32 captions)
{
    
    GUEST_FRAME(frame, 144);
    mem_w32(FRAME_AT(frame, 144), view);
    const u32 world = mem_r32(G_WORLD), camera = mem_r32(world + 40);
    const s32 screen = mem_r16s(camera + 36), distanceStep = wrap_mul(screen, 12);
    const s32 halfWidth = mem_r16s(camera + 32) >> 1, halfHeight = mem_r16s(camera + 34) >> 1;
    const u32 rotation = FRAME_AT(frame, 16), jitter = FRAME_AT(frame, 48);
    s32 absolute(s32 value) { return value < 0 ? wrap_neg(value) : value; }
    void loadRotation(u32 matrix) {
        for (u32 word = 0; word < 5; ++word) gte_ctc2(word, mem_r32(matrix + 4 * word));
    }
    void composeRotation(u32 destination) {
        for (u32 column = 0; column < 3; ++column) {
            for (u32 row = 0; row < 3; ++row) gte_mtc2(9 + row, mem_r16(rotation + 6 * row + 2 * column));
            gte_op(0x49E012u);
            for (u32 row = 0; row < 3; ++row) mem_w16(destination + 6 * row + 2 * column, gte_mfc2(9 + row));
        }
    }
    for (u32 entry = objects; mem_r8(entry) != 255; entry += 16) {
        const u32 position = mem_r32(entry + 8);
        s32 delta[3];
        s32 distance = 0;
        for (u32 component = 0; component < 3; ++component) {
            delta[component] = wrap_sub(mem_r32s(position + 4 * component), mem_r32s(camera + 4 + 4 * component)) >> 10;
            distance = wrap_add(distance, absolute(delta[component]));
        }
        if (distance > 0x2C000) continue;
        const u32 flags = mem_r8(entry + 4);
        if (!(flags & 15)) continue;
        const u32 bank = 4 * mem_r8(entry) + (distance > wrap_mul(distanceStep, 4) ? 2u :
                                          distance > wrap_mul(distanceStep, 2) ? 1u : 0u);
        const u32 tableEntry = mem_r32(view + 12) + 4 * bank, descriptor = mem_r32(tableEntry);
        const u32 lod = distance > distanceStep ? 0u : distance > (distanceStep >> 1) ? 1u : 2u;
        const u32 mesh = mem_r32(descriptor + 4 + 4 * lod);
        const u32 shift = 2 - lod;
        loadRotation(world + 0x4C);
        gte_mtc2(0, (((u32)(delta[0] >> shift)) & 0xFFFFu) |
                    (((u32)(delta[1] >> shift)) << 16));
        gte_mtc2(1, delta[2] >> shift); gte_op(0x180001u);
        if (flags & 9) {
            mem_w8(submeshes, mem_r8(entry + 1)); mem_w16(submeshes + 2, mem_r16(entry + 2));
            mem_w32(submeshes + 8, lod); mem_w32(submeshes + 16, descriptor);
            mem_w32(submeshes + 12, mesh); mem_w32(submeshes + 52, 0); mem_w32(submeshes + 4, tableEntry);
            for (u32 component = 0; component < 3; ++component) mem_w32(submeshes + 40 + 4 * component, gte_mfc2(25 + component));
        } else {
            mem_w32(overlays + 152, 0);
            const u32 destination = (flags & 2) ? aircraft : overlays;
            const u32 bundle = mem_r32(mem_r32(view + 12) + 12);
            for (u32 part = 0; part < 2; ++part) {
                const u32 partDescriptor = mem_r32(bundle + 4 * part);
                mem_w32(destination + 4 + 4 * part, mem_r32(partDescriptor + 4 + 4 * lod));
                mem_w32(destination + 24 + 4 * part, partDescriptor);
            }
            const u32 special[] = {8, 28, 36};
            for (u32 part = 0; part < 3; ++part) mem_w32(destination + 32 + 4 * part, mem_r32(bundle + special[part]));
            if (flags & 2) {
                for (u32 part = 0; part < 10; ++part) {
                    const u32 selectedMesh = mem_r32(mem_r32(bundle + 8 + 4 * part) + 4 + 4 * lod);
                    mem_w32(destination + 44 + 4 * part, selectedMesh);
                    if (part == 0) mem_w32(destination + 12, selectedMesh);
                    if (part == 5) mem_w32(destination + 16, selectedMesh);
                    if (part == 7) mem_w32(destination + 20, selectedMesh);
                }
            } else for (u32 part = 0; part < 3; ++part)
                mem_w32(destination + 12 + 4 * part, mem_r32(mem_r32(bundle + special[part]) + 4 + 4 * lod));
            mem_w32(destination, lod);
            for (u32 component = 0; component < 3; ++component) mem_w32(destination + 108 + 4 * component, gte_mfc2(25 + component));
        }
        const s32 depth = ((s32)(gte_mfc2(27))) >> lod;
        const s32 radius = mem_r16s(descriptor + 2) >> shift;
        if (depth < -radius) continue;
        const u32 screenPoint = gte_mfc2(14);
        if (flags & 2) mem_w32(aircraft + 84, depth);
        else if (flags & 4) mem_w32(overlays + 84, depth);
        s32 extent = wrap_mul(radius, screen) / (depth > 0 ? depth : 1);
        if (extent > wrap_mul(radius, 16)) extent = wrap_mul(radius, 4);
        const s32 x = ((s16)(screenPoint)), y = ((s16)(screenPoint >> 16));
        if (absolute(x) > wrap_add(halfWidth, extent) || absolute(y) > wrap_add(halfHeight, extent)) continue;
        rot_matrix_yxz(position + 16, rotation);
        { const u32 caption = mem_r32(entry + 12); if (caption) {
            const u32 count = mem_r32(captions), record = captions + 8 * count;
            mem_w32(record + 4, caption); mem_w16(record + 8, x); mem_w16(record + 10, y);
            mem_w32(captions, count + 1);
        } }
        if (flags & 9) {
            composeRotation(submeshes + 20); submeshes += 56;
        } else if (flags & 2) {
            if (mem_r8(entry + 5)) {
                s32 movement = 4 * (absolute(mem_r16s(camera + 0xB4)) + absolute(mem_r16s(camera + 0xB6)));
                if (movement > 4096) movement = 4096;
                const s32 amount = 4096 - movement;
                const u32 drift = mem_r32(0x800BD090u);
                const u32 offsets[] = {2, 4, 0}, shifts[] = {4, 5, 3};
                for (u32 angle = 0; angle < 3; ++angle) {
                    const s32 correction = wrap_mul(mem_r16s(drift + offsets[angle]) >> shifts[angle], amount) / 4096;
                    mem_w16(jitter + 2 * angle, mem_r16(camera + 0xB4 + 2 * angle) - ((u32)(correction)));
                }
                rot_matrix_yxz_t(jitter, aircraft + 88);
                for (u32 component = 0; component < 3; ++component)
                    mem_w32(aircraft + 108 + 4 * component, -mem_r16s(camera + 44 + 2 * component) >> (6 - lod));
            } else composeRotation(aircraft + 88);
            loadRotation(world + 0x6C); composeRotation(aircraft + 120);
            aircraft += 160;
        } else {
            composeRotation(overlays + 88); loadRotation(world + 0x6C); composeRotation(overlays + 120);
            overlays += 160;
        }
    }
    mem_w32(submeshes + 8, 0xFFFFFFFFu); mem_w32(aircraft, 0xFFFFFFFFu); mem_w32(overlays, 0xFFFFFFFFu);
    mem_w32(models + 16, 0);
    return models;
}
