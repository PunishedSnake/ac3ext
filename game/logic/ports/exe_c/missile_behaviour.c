/*
 * ports/exe_c/missile_behaviour.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/missile_behaviour.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "ac3/tile_model.h"

/* 800696D4 */
u32 weapon_cruise(u32 weapon)
{
    
    GUEST_FRAME(frame, 0x18);
    missile_home_second(weapon);
    const s32 kFollowRange = 4097, kLevelRoll = 227;
    if (mem_r32s(weapon + 104) < kFollowRange) return 1;
    const s32 roll = mem_r16s(weapon + 48);
    if ((roll < 0 ? -roll : roll) >= kLevelRoll) return 0;

    const u32 world = mem_r32(G_WORLD), bounds = world + 672;
    const u32 grid = mem_r32(world + 584);
    mem_w16(weapon + 88, 0);
    s32 ahead(u32 axis) {
        s32 coordinate = ((s32)(mem_r32(weapon + 28 + 4 * axis)
            + 20u * mem_r32(weapon + 56 + 4 * axis)));
        const s32 low = mem_r32s(bounds + 8 * axis), high = mem_r32s(bounds + 8 * axis + 4);
        if (coordinate < low) coordinate = low;
        if (coordinate > high) coordinate = high;
        return coordinate;
    }
    const s32 x = ahead(0), y = ahead(1), z = ahead(2);
    u32 tileCoordinate(s32 coordinate) {
        s32 cell = (coordinate >> 23) + 128;
        if (cell < 0) cell &= 7;
        if (cell >= 256) cell = (cell & 7) + 248;
        return ((u32)(cell));
    }
    const u32 tile = mem_r16(grid + 2u * (tileCoordinate(x) + 256u * tileCoordinate(z))) & g_tile_mask;
    if (!tile) return 0;
    const u32 tileData = mem_r32(mem_r32(world + 588) + 4u * tile);
    const s32 limit = mem_r16s(weapon + 124);
    const s32 heightError = (y >> 12) + 400 - mem_r16s(tileData + 22);
    const s32 scaledError = ((s32)(((u32)(heightError))
        * (4u * ((u32)(limit)))));
    mem_w16(weapon + 88, ((u32)(scaledError / 200)));
    if (mem_r16s(weapon + 88) < -16 * limit)
        mem_w16(weapon + 88, ((u32)(-16 * limit)));
    const bool aboveLimit = mem_r16s(weapon + 88) > 16 * limit;
    if (aboveLimit) mem_w16(weapon + 88, ((u32)(16 * limit)));
    return aboveLimit;
}

/* 80069900 */
u32 weapon_split(u32 weapon)
{
    
    GUEST_FRAME(frame, 0x38);
    missile_home_second(weapon);
    if (mem_r32s(weapon + 104) >= mem_r32s(weapon + 152)) return 0;
    const u32 mount = FRAME_AT(frame, 0x10), pitch = mount + 16, yaw = mount + 18, roll = mount + 20;
    for (u32 axis = 0; axis < 3; ++axis)
        mem_w32(mount + 4 * axis, mem_r32(weapon + 28 + 4 * axis));
    for (u32 axis = 0; axis < 3; ++axis)
        mem_w16(mount + 16 + 2 * axis, mem_r16(weapon + 44 + 2 * axis));
    void turn(u32 angle, s32 delta) { mem_w16(angle, mem_r16(angle) + ((u32)(delta))); }
    u32 spawn(void) {
        const u32 part = submunition_spawn(mem_r32(weapon + 108), mount, weapon + 56, mem_r32(weapon + 112));
        missile_cam_split(weapon, part);        /* (the first: it is no longer this weapon's after that) */
        return part;
    }
    if (mem_r32(weapon + 112) & 32u) {
        turn(pitch, 682); turn(yaw, 682); spawn();
        turn(yaw, -1365); spawn();
        turn(pitch, -682); spawn();
        turn(yaw, 1365);
    } else {
        mem_w16(roll, 0); spawn();
        turn(pitch, 1137); spawn();
        turn(pitch, -2275); turn(yaw, 2048); spawn();
        turn(yaw, -4096);
    }
    const u32 result = spawn();
    mem_w16(weapon + 24, 0);
    return result;
}
