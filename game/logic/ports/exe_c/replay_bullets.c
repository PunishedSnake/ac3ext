/*
 * ports/exe_c/replay_bullets.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/replay_bullets.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_BULLET_RECORDS (0x15D0u)

#define K_BULLET_MASKS (0x33D0u)

#define K_BULLET_STRIDE (60)

#define K_NO_DRAG (1)

#define K_NO_GRAVITY (2)

#define K_LIFETIME (4)

#define K_POSITION (8)

#define K_TRAIL_END (24)

#define K_VELOCITY (40)

/* 8006C9B8 */
u32 bullet_replay_update(void)
{
    
    gte_mtc2(8, 4000);
    const u32 maskBase = mem_r32(G_WEAPONS) + K_BULLET_MASKS;
    for (u32 bank = 0; bank < 4; ++bank) {
        const u32 maskAddress = maskBase + 4 * bank;
        u32 active = mem_r32(maskAddress);
        if (!active) continue;
        for (u32 index = 0; index < 32; ++index) {
            const u32 bit = 1u << index;
            if (!(active & bit)) continue;
            const u32 bullet = mem_r32(G_WEAPONS) + K_BULLET_RECORDS
                + K_BULLET_STRIDE * (32 * bank + index);
            const s32 remaining = wrap_sub(mem_r32s(bullet + K_LIFETIME), 1);
            mem_w32(bullet + K_LIFETIME, ((u32)(remaining)));
            if (remaining < 0) {
                active &= ~bit;
                continue;
            }
            s32 vx = mem_r32s(bullet + K_VELOCITY);
            s32 vy = mem_r32s(bullet + K_VELOCITY + 4);
            s32 vz = mem_r32s(bullet + K_VELOCITY + 8);
            mem_w32(bullet + K_POSITION, mem_r32(bullet + K_POSITION) + ((u32)(vx)));
            mem_w32(bullet + K_POSITION + 8, mem_r32(bullet + K_POSITION + 8) + ((u32)(vz)));
            mem_w32(bullet + K_POSITION + 4, mem_r32(bullet + K_POSITION + 4) + ((u32)(vy)));
            mem_w32(bullet + K_TRAIL_END + 4, mem_r32(bullet + K_TRAIL_END + 4) + ((u32)(vy)));
            mem_w32(bullet + K_TRAIL_END, mem_r32(bullet + K_TRAIL_END) + ((u32)(vx)));
            const u32 flags = mem_r32(bullet);
            mem_w32(bullet + K_TRAIL_END + 8, mem_r32(bullet + K_TRAIL_END + 8) + ((u32)(vz)));
            if (!(flags & K_NO_GRAVITY)) vy = wrap_add(vy, 0x444);
            vx >>= 6; vy >>= 6; vz >>= 6;
            if (!(flags & K_NO_DRAG)) {
                gte_mtc2(9, ((u32)(vx)));
                gte_mtc2(10, ((u32)(vy)));
                gte_mtc2(11, ((u32)(vz)));
                gte_op(0x198003Du);
                vx = ((s32)(gte_mfc2(25)));
                vy = ((s32)(gte_mfc2(26)));
                vz = ((s32)(gte_mfc2(27)));
            }
            mem_w32(bullet + K_VELOCITY, ((u32)(vx)) << 6);
            mem_w32(bullet + K_VELOCITY + 4, ((u32)(vy)) << 6);
            mem_w32(bullet + K_VELOCITY + 8, ((u32)(vz)) << 6);
        }
        mem_w32(maskAddress, active);
    }
    return 0;
}
