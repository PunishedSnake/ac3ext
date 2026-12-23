/*
 * ports/exe_e/weapon_state.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/weapon_state.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 80090210 */
void muzzle_light(s32 age, u32 kind, u32 work)
{
    
    GUEST_FRAME(frame, 40);
    if (age < 0 || kind >= 6) return;
    const u32 kSavedView = 80, kAircraftRotation = 112;
    for (u32 i = 0; i < 8; ++i) mem_w32(work + kSavedView + 4 * i, gte_cfc2(i));
    rot_matrix_yxz(slot(0) + 24, work + kAircraftRotation);
    for (u32 i = 0; i < 5; ++i) gte_ctc2(i, mem_r32(work + kAircraftRotation + 4 * i));
    gte_mtc2(0, 0xFF9C0000u);
    gte_mtc2(1, 3896);
    gte_op(0x486012u);
    const u32 world = mem_r32(G_WORLD);
    for (u32 i = 0; i < 3; ++i) mem_w16(world + 120 + 2 * i, gte_mfc2(25 + i));
    for (u32 i = 0; i < 5; ++i) gte_ctc2(i, mem_r32(work + kSavedView + 4 * i));
    static const u16 kLight[6][4] = {
        {2560, 1536, 768, 11}, {2560, 1536, 768, 11},
        {3584, 2048, 512, 11}, {2048, 1536, 2560, 10},
        {512, 1024, 3584, 10}, {512, 3072, 512, 8},
    };
    for (u32 i = 0; i < 3; ++i) gte_mtc2(9 + i, kLight[kind][i]);
    gte_mtc2(8, ((u32)(age)) << kLight[kind][3]);
    for (u32 i = 21; i < 24; ++i) gte_ctc2(i, 0);
    const u32 red_green = gte_cfc2(17), green_blue = gte_cfc2(18);
    gte_op(0x980011u);
    gte_ctc2(17, (red_green & 0xFFFF0000u) | (gte_mfc2(25) & 0xFFFFu));
    gte_ctc2(18, (green_blue & 0xFFFFu) | (gte_mfc2(26) << 16));
    gte_ctc2(20, gte_mfc2(27));
}
