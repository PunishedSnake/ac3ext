/*
 * ports/o2_c/aircraft_camera.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/aircraft_camera.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MENU (0x80112DC4u)
#define K_PANEL (0x80112DACu)

/* 80102184 */
u32 o2_aircraft_camera(void)
{
    
    GUEST_FRAME(frame, 120);
    u32 menu = mem_r32(K_MENU), entries = mem_r32(menu + 0x16C);
    set_geom_offset(mem_r16s(entries + 0x40) + 154, mem_r16s(entries + 0x42) + 154);
    u32 panel = mem_r32(K_PANEL);
    const s32 timer = mem_r32s(mem_r32(K_MENU) + 0x50);
    s32 screenX, screenY;
    if (!mem_r8(panel + 0x9D4) && timer >= 82 && timer < 114) {
        mem_w16(panel + 0x18, 1024 - (timer - 82) * 16);
        mem_w16(panel + 0x1C, 0);
        mem_w16(panel + 0x1A, timer * 8 + 1392);
        mem_w32(panel + 0x70, 32768 - (timer - 82) * 28068 / 32);
        menu = mem_r32(K_MENU); entries = mem_r32(menu + 0x16C);
        const s32 remaining = 114 - mem_r32s(menu + 0x50);
        const s32 x = wrap_mul(mem_r32s(panel + 0x20) / 256, remaining) / 32;
        const s32 z = wrap_mul(mem_r32s(panel + 0x28) / 256, remaining) / 32;
        screenX = wrap_add(x, mem_r16s(entries + 0x40) + 154);
        screenY = wrap_sub(mem_r16s(entries + 0x42) + 154, wrap_mul(z, 2));
    } else {
        panel = mem_r32(K_PANEL);
        mem_w16(panel + 0x18, 512); mem_w16(panel + 0x1A, 2304); mem_w16(panel + 0x1C, 0);
        mem_w32(panel + 0x70, 4700);
        entries = mem_r32(mem_r32(K_MENU) + 0x16C);
        screenX = mem_r16s(entries + 0x40) + 154; screenY = mem_r16s(entries + 0x42) + 154;
    }
    set_geom_offset(screenX, screenY);
    panel = mem_r32(K_PANEL);
    const u32 offset = FRAME_AT(frame, 0x30), matrix = FRAME_AT(frame, 0x38), negative = FRAME_AT(frame, 0x10), inverseOffset = FRAME_AT(frame, 0x20);
    mem_w16(offset, 0); mem_w16(offset + 2, 0); mem_w16(offset + 4, mem_r16(panel + 0x70));
    rot_matrix_yxz_gte(panel + 0x18, matrix);
    trans_matrix(matrix, mem_r32(K_PANEL) + 0x20);
    for (u32 word = 0; word < 8; ++word) gte_ctc2(word, mem_r32(matrix + 4 * word));
    gte_mtc2(0, mem_r32(offset)); gte_mtc2(1, mem_r32(offset + 4));
    gte_op(0x480012u);
    panel = mem_r32(K_PANEL);
    for (u32 component = 0; component < 3; ++component) mem_w32(panel + 8 + 4 * component, gte_mfc2(25 + component));
    mem_w32(FRAME_AT(frame, 0x58), gte_cfc2(31));
    panel = mem_r32(K_PANEL);
    const s32 dx = wrap_sub(mem_r32s(panel + 0x20), mem_r32s(panel + 8)),
              dz = wrap_sub(mem_r32s(panel + 0x28), mem_r32s(panel + 0x10)),
              dy = wrap_sub(mem_r32s(panel + 0x24), mem_r32s(panel + 12));
    const s32 horizontal = square_root0(wrap_add(wrap_mul(dx, dx), wrap_mul(dz, dz)));
    const u32 pitch = ((u32)(ratan2_lib(dy, horizontal)));
    mem_w16(mem_r32(K_PANEL), 0u - pitch);
    const u32 yaw = ((u32)(ratan2_lib(dx, dz)));
    panel = mem_r32(K_PANEL);
    mem_w16(panel + 2, yaw); mem_w16(panel + 4, 0);
    rot_matrix_yxz_gte(panel, panel + 0x30);
    panel = mem_r32(K_PANEL);
    for (u32 component = 0; component < 3; ++component) mem_w32(negative + 4 * component, 0u - mem_r32(panel + 8 + 4 * component));
    trans_matrix(panel + 0x30, negative);
    panel = mem_r32(K_PANEL);
    for (u32 word = 0; word < 8; ++word) mem_w32(panel + 0x50 + 4 * word, mem_r32(panel + 0x30 + 4 * word));
    transpose_matrix(panel + 0x30, panel + 0x50);
    o2_aircraft_light_half(mem_r32(K_PANEL) + 0x50);
    apply_matrix_lv(mem_r32(K_PANEL) + 0x50, negative, inverseOffset);
    return trans_matrix(mem_r32(K_PANEL) + 0x50, inverseOffset);
}

/* 80102658 */
u32 o2_aircraft_marker_add(u32 timestamp)
{
    
    const u32 panel = mem_r32(K_PANEL), command = mem_r32(panel + 0x9C8);
    const u32 slot = mem_r8(command + 3), marker = mem_r32(panel + 0x9DC + 4 * slot);
    mem_w32(panel + 0x9D0, mem_r32(panel + 0x9D0) | (1u << (slot & 31)));
    mem_w16(marker + 4, timestamp + 15); mem_w16(marker + 6, timestamp + 15);
    mem_w16(marker + 2, mem_r8(command + 2));
    mem_w16(marker, mem_r16(mem_r32(panel + 0x9C8) + 4));
    mem_w16(marker + 12, (mem_r16s(mem_r32(panel + 0x9C8) + 6) - 128) * 128);
    mem_w16(marker + 14, -mem_r16s(mem_r32(panel + 0x9C8) + 8) / 10);
    const s32 z = (mem_r16s(mem_r32(panel + 0x9C8) + 10) - 128) * 128;
    mem_w16(marker + 20, 0); mem_w16(marker + 16, z); mem_w16(marker + 24, 0);
    mem_w16(marker + 22, mem_r16s(mem_r32(panel + 0x9C8) + 12) * 4096 / 360);
    for (u32 buffer = 0; buffer < 2; ++buffer) {
        const u32 packets = mem_r32(mem_r32(K_MENU) + 0x38 + 4 * buffer);
        const u32 icon = packets + 0xB8C + 40 * mem_r8(mem_r32(mem_r32(K_PANEL) + 0x9C8) + 3);
        mem_w16(icon + 14, 0x303F);
        for (u32 corner = 0; corner < 4; ++corner) {
            const s32 tileX = (mem_r16s(marker) % 10) * 16, tileY = (mem_r16s(marker) / 10) * 16;
            mem_w8(icon + 12 + 8 * corner, tileX + ((corner & 1) ? 47 : 32));
            mem_w8(icon + 13 + 8 * corner, tileY + (corner >= 2 ? -49 : -64));
        }
    }
    return 0;
}
