/*
 * ports/exe_c/weapon_spawn.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/weapon_spawn.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "logic/aces.h"
#include "logic/seat.h"
#include "logic/dogfight.h"
#include "logic/flares.h"

#define K_ACTIVE_MASK (0x1548)
#define K_FIRST_WEAPON (200)
#define K_WEAPON_STRIDE (164)

#define K_SHORT_TURN (0x800BCDDCu)
#define K_SHORT_GUIDANCE (0x800BCDE4u)
#define K_SHORT_LIFE (0x800BCDECu)

#define K_LONG_TURN (0x800BCDF4u)
#define K_LONG_GUIDANCE (0x800BCDFCu)
#define K_LONG_LIFE (0x800BCE04u)

/* 800685C0 */
u32 weapon_alloc(u32 owner, u32 position, u32 velocity, s32 target)
{
    
    GUEST_FRAME(frame, 0x28);
    const u32 work = mem_r32(G_WEAPONS), mask = mem_r32(work + K_ACTIVE_MASK);
    if (mask == 0xFFFFFFFFu) return 0;
    const u32 index = ((u32)(AC3_CTO32(mask)));
    mem_w32(work + K_ACTIVE_MASK, mask | (1u << index));
    const u32 ownerCount = work + 72 + (owner & 63u);
    mem_w8(ownerCount, mem_r8(ownerCount) + 1);
    const u32 weapon = mem_r32(G_WEAPONS) + K_FIRST_WEAPON + K_WEAPON_STRIDE * index;
    missile_cam_launched(weapon, owner);
    if (!(owner & 63u) || seat_has(owner & 63u)) aces_shot();
    flares_launched(weapon);
    enemies_launched(index);
    mem_w8(weapon + 4, 0);
    mem_w16(weapon + 8, 0); mem_w16(weapon + 10, 0);
    mem_w32(weapon, 0);
    mem_w8(weapon + 52, 1); mem_w8(weapon + 53, 0);
    mem_w16(weapon + 26, 64); mem_w32(weapon + 108, owner);
    for (u32 axis = 0; axis < 3; ++axis) mem_w32(weapon + 28 + 4 * axis, mem_r32(position + 4 * axis));
    for (u32 axis = 0; axis < 3; ++axis) mem_w16(weapon + 44 + 2 * axis, mem_r16(position + 16 + 2 * axis));
    for (u32 axis = 0; axis < 3; ++axis) mem_w32(weapon + 56 + 4 * axis, mem_r32(velocity + 4 * axis));
    const u32 speed = ((u32)(length3(mem_r32s(weapon + 56) >> 12, mem_r32s(weapon + 60) >> 12, mem_r32s(weapon + 64) >> 12))) << 12;
    mem_w32(weapon + 100, speed); mem_w32(weapon + 80, speed);
    mem_w32(weapon + 96, 0); mem_w32(weapon + 72, 0); mem_w32(weapon + 76, 0);
    for (u32 axis = 0; axis < 3; ++axis) mem_w16(weapon + 88 + 2 * axis, 0);
    mem_w32(weapon + 104, 120000); mem_w32(weapon + 112, ((u32)(target)));
    u32 targetPosition, targetVelocity;
    if (target == -1) {
        targetPosition = targetVelocity = weapon + 28;
        mem_w32(weapon, mem_r32(weapon) | 1u);
    } else {
        u32 targetIndex = ((u32)(target)) & 63u;
        const u32 entity = slot(targetIndex);
        targetPosition = entity + 8; targetVelocity = entity + 56;
        if (g_seat && targetIndex == seat_who()) {      /* (the second player's turn: he sees the first in his own slot) */
            targetIndex = 0;
            mem_w32(weapon + 112, (u32)target & ~63u);
        }
        const u32 count = mem_r32(G_WEAPONS) + 136 + targetIndex;
        mem_w8(count, mem_r8(count) + 1); mem_w8(mem_r32(G_WEAPONS) + 8 + targetIndex, index);
        const u32 bits = mem_r32(G_WEAPONS) + ((((u32)(target)) & 32u) ? 4u : 0u);
        mem_w32(bits, mem_r32(bits) | (1u << (targetIndex & 31u)));
    }
    mem_w32(weapon + 116, targetPosition); mem_w32(weapon + 120, targetVelocity);
    return weapon;
}

/* 80068800 */
u32 spawn_weapon(u32 owner, u32 position, u32 velocity, s32 target, u32 flags)
{
    
    GUEST_FRAME(frame, 0x28);
    const u32 weapon = weapon_alloc(owner, position, velocity, target);
    if (!weapon) return 0;
    if (!(flags & 0x01000000u)) mem_w8(weapon + 53, mem_r8(weapon + 53) | 8u);
    mem_w8(weapon + 53, mem_r8(weapon + 53) | ((flags & 0x02000000u) ? 32u : 16u));
    if (flags & 0x04000000u) mem_w32(weapon, mem_r32(weapon) | 0x80u);
    if (flags & 0x08000000u) mem_w32(weapon, mem_r32(weapon) | 0x100u);
    mem_w8(weapon + 6, 0); mem_w8(weapon + 7, 0); mem_w32(weapon, mem_r32(weapon) | 8u);
    u32 range = flags & 255u;
    if (range == 2) range = vec_distance(position, mem_r32(weapon + 116)) >= 5000 ? 1 : 0;
    if (range > 1) return weapon;
    const bool longRange = range == 1;
    const u32 model = (flags >> 8) & 255u, performance = (flags >> 16) & 255u;
    mem_w8(weapon + 5, range);
    mem_w16(weapon + 24, mem_r16((longRange ? K_LONG_LIFE : K_SHORT_LIFE) + 2 * model));
    mem_w16(weapon + 124, mem_r16((longRange ? K_LONG_TURN : K_SHORT_TURN) + 2 * performance));
    const u32 guidance = mem_r16((longRange ? K_LONG_GUIDANCE : K_SHORT_GUIDANCE) + 2 * performance);
    mem_w32(weapon + 128, longRange ? 491520 : 327680);
    mem_w32(weapon + 132, longRange ? 5120 : 7680);
    mem_w32(weapon + 136, longRange ? 5120 : 3584); mem_w16(weapon + 126, guidance);
    return weapon;
}
