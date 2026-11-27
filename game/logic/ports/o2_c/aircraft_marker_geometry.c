/*
 * ports/o2_c/aircraft_marker_geometry.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/aircraft_marker_geometry.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 80103100 */
u32 o2_aircraft_marker_geometry(void)
{
    
    GUEST_FRAME(frame, 216);
    const u32 kMenu = 0x80112DC4u, kPanel = 0x80112DACu;
    const u32 packets = mem_r32(mem_r32(kMenu) + 0x40);
    const u32 corners = FRAME_AT(frame, 16), projected = FRAME_AT(frame, 48), local = FRAME_AT(frame, 80),
              composed = FRAME_AT(frame, 112), position = FRAME_AT(frame, 144);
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
        rot_matrix_gte(marker + 20, local);
        for (u32 component = 0; component < 3; ++component) mem_w32(position + 4 * component, mem_r16s(marker + 12 + 2 * component));
        trans_matrix(local, position);
        panel = mem_r32(kPanel);
        for (u32 word = 0; word < 5; ++word) gte_ctc2(word, mem_r32(panel + 0x50 + 4 * word));
        for (u32 column = 0; column < 3; ++column) {
            for (u32 row = 0; row < 3; ++row) gte_mtc2(9 + row, mem_r16(local + 6 * row + 2 * column));
            gte_op(0x49E012u);
            for (u32 row = 0; row < 3; ++row) mem_w16(composed + 6 * row + 2 * column, gte_mfc2(9 + row));
        }
        panel = mem_r32(kPanel);
        for (u32 component = 0; component < 3; ++component) gte_ctc2(5 + component, mem_r32(panel + 0x64 + 4 * component));
        gte_mtc2(0, mem_r16(local + 20) | (mem_r16(local + 24) << 16));
        gte_mtc2(1, mem_r32(local + 28));
        gte_op(0x480012u);
        for (u32 component = 0; component < 3; ++component) mem_w32(composed + 20 + 4 * component, gte_mfc2(25 + component));
        for (u32 word = 0; word < 8; ++word) gte_ctc2(word, mem_r32(composed + 4 * word));
        for (u32 corner = 0; corner < 3; ++corner) {
            gte_mtc2(2 * corner, mem_r32(corners + 8 * corner));
            gte_mtc2(2 * corner + 1, mem_r32(corners + 8 * corner + 4));
        }
        gte_op(0x280030u);
        for (u32 corner = 0; corner < 3; ++corner) mem_w32(projected + 8 * corner, gte_mfc2(12 + corner));
        mem_w32(FRAME_AT(frame, 160), gte_mfc2(8)); mem_w32(FRAME_AT(frame, 164), gte_cfc2(31));
        mem_w32(FRAME_AT(frame, 168), ((s32)(gte_mfc2(19))) >> 2);
        gte_mtc2(0, mem_r32(corners + 24)); gte_mtc2(1, mem_r32(corners + 28));
        gte_op(0x180001u);
        mem_w32(projected + 24, gte_mfc2(14));
        mem_w32(FRAME_AT(frame, 160), gte_mfc2(8)); mem_w32(FRAME_AT(frame, 164), gte_cfc2(31));
        mem_w32(FRAME_AT(frame, 168), ((s32)(gte_mfc2(19))) >> 2);
        mem_w16(marker + 28, (mem_r16s(projected) + mem_r16s(projected + 24)) / 2);
        mem_w16(marker + 30, (mem_r16s(projected + 2) + mem_r16s(projected + 26)) / 2);
        const u32 packet = packets + 0xB8C + 40 * slot;
        for (u32 corner = 0; corner < 4; ++corner) {
            mem_w16(packet + 8 + 8 * corner, mem_r16(projected + 8 * corner));
            mem_w16(packet + 10 + 8 * corner, mem_r16(projected + 8 * corner + 2));
        }
        const u32 menu = mem_r32(kMenu), ot = mem_r32(menu + 0x14);
        mem_w32(packet, (mem_r32(packet) & 0xFF000000u) | (mem_r32(ot) & 0x00FFFFFFu));
        const u32 currentOt = mem_r32(menu + 0x14);
        mem_w32(currentOt, (mem_r32(currentOt) & 0xFF000000u) | (packet & 0x00FFFFFFu));
    }
    return 0;
}
