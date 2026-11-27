/*
 * ports/exe_e/horizon_fan.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/horizon_fan.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 8008C9D4 */
u32 draw_horizon_fan(u32 context)
{
    
    GUEST_FRAME(frame, 56);
    const u32 kSavedView = 16, kRotation = 48, kScale = 80, kCentre = 128, kRim = 136;
    const u32 descriptor = mem_r32(mem_r32(G_WORLD) + 580), colour = mem_r32(descriptor + 112);
    if (!(mem_r32(mem_r32(0x800BCF90u) + 1480) & 4) || !colour) return descriptor;
    for (u32 reg = 0; reg < 8; ++reg) mem_w32(context + kSavedView + 4 * reg, gte_cfc2(reg));
    mem_w32(context + kCentre, gte_cfc2(8)); mem_w32(context + kCentre + 4, gte_cfc2(9));
    mem_w32(context + kCentre, surface_angles(context + kCentre)); mem_w16(context + kCentre + 4, 0);
    rot_matrix_yxz_gte(context + kCentre, context + kRotation);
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
    for (u32 reg = 0; reg < 5; ++reg) gte_ctc2(reg, mem_r32(context + kSavedView + 4 * reg));
    gte_mtc2(0, mem_r32(context + kCentre)); gte_mtc2(1, mem_r32(context + kCentre + 4));
    const u32 mask = mem_r32(context + 4), anchor = mem_r32(context + 1016);
    mem_w32(mask + 4, 0xE6000000u); gte_op(0x180001u);
    mem_w32(mask, mem_r32(anchor + 76) | 0x01000000u); mem_w32(anchor + 76, mask & 0xFFFFFFu);
    const u32 first = mask + 8;
    mem_w32(first, 0x01000000u | ((first + 8) & 0xFFFFFFu)); mem_w32(first + 4, 0xE6000002u);
    const u32 centre = gte_mfc2(14);
    mem_w32(context + kCentre, centre);
    for (u32 vertex = 0; vertex < 16; ++vertex) {
        const u32 point = context + kRim + 8 * vertex;
        gte_mtc2(0, mem_r32(point)); gte_mtc2(1, mem_r32(point + 4)); gte_op(0x180001u);
        mem_w32(point - 4, screen_outcode(point - 8)); mem_w32(point, gte_mfc2(14));
    }
    mem_w32(context + 260, screen_outcode(context + 256));
    mem_w32(context + 264, mem_r32(context + kRim)); mem_w32(context + 268, mem_r32(context + kRim + 4));
    gte_mtc2(12, centre);
    u32 packet = first + 8, previous = mem_r32(context + kRim), previous_code = mem_r32(context + kRim + 4);
    const u32 centre_code = mem_r32(context + kCentre + 4);
    for (u32 vertex = 0; vertex < 16; ++vertex) {
        const u32 point = context + kRim + 8 * (vertex + 1), next = mem_r32(point), next_code = mem_r32(point + 4);
        if (!(centre_code & previous_code & next_code)) {
            gte_mtc2(13, previous); gte_mtc2(14, next);
            mem_w32(packet + 8, previous); gte_op(0x1400006u);
            mem_w32(packet + 16, next); mem_w32(packet + 24, centre);
            mem_w32(packet + 12, 0x00030303u); mem_w32(packet + 20, colour);
            if (((s32)(gte_mfc2(24))) > 0) {
                mem_w32(packet, 0x06000000u | ((packet + 28) & 0xFFFFFFu));
                mem_w32(packet + 4, 0x32030303u); packet += 28;
            }
        }
        previous = next; previous_code = next_code;
    }
    mem_w32(packet, 0x01000000u); mem_w32(packet + 4, 0xE6000000u);
    for (u32 byte = 0; byte < 3; ++byte) {
        mem_w8(packet + byte, mem_r8(anchor - 76 + byte)); mem_w8(anchor - 76 + byte, first >> (8 * byte));
    }
    mem_w32(context + 4, packet + 8);
    return packet + 8;
}
