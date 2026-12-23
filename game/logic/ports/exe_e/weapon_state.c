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
    const u32 kAircraftRotation = 112;
    rot_matrix_yxz(slot(0) + 24, work + kAircraftRotation);
    s16 aircraft[9];
    matrix_at(aircraft, work + kAircraftRotation);
    v3_put(mem_r32(G_WORLD) + 120, turned(aircraft, v3(0, -100, 3896)));
    static const u16 kLight[6][4] = {
        {2560, 1536, 768, 11}, {2560, 1536, 768, 11},
        {3584, 2048, 512, 11}, {2048, 1536, 2560, 10},
        {512, 1024, 3584, 10}, {512, 3072, 512, 8},
    };
    geom_far(0, 0, 0);
    const V3 glow = v3_between(v3(kLight[kind][0], kLight[kind][1], kLight[kind][2]), v3(0, 0, 0), (s16)((u32)age << kLight[kind][3]));
    geom.tint[2] = (s16)glow.x; geom.tint[5] = (s16)glow.y; geom.tint[8] = (s16)glow.z;     /* (the third light) */
}
