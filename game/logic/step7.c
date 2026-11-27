/*
 * step7.c - translated from upstream AC3-decomp engine/sim/game/step7.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_WORLD (0x800BCE54u)

#define K_SLOTS (0x800BCE5Cu)

#define K_WEAPONS (0x800BD080u)

#define K_TRAILS (0x800BD0B0u)

#define K_RING_A (2312u)
#define K_RING_B (1288u)

#define K_POOL_B (74020u)

#define K_HANDLES_A (73988u)
#define K_HANDLES_B (115240u)

#define K_SCRATCH (0x1F800000u)

static s32 lowest_free(u32 mask)
{
    if (!(mask & 1u)) return 0;
    s32 k = 1;
    while (mask & (1u << k)) ++k;
    return k;
}

/* 8007BC88 */
s32 trail_a_push(s32 ring, u32 sample)
{
    
    const u32 pool = mem_r32(K_TRAILS);
    const u32 mask = mem_r32(pool);
    u32 r;
    if (ring == -1) {
        if (mask == 0xFFFFFFFFu) return -1;
        ring = lowest_free(mask);
        r = pool + 4 + K_RING_A * ((u32)(ring));
        mem_w32(r + 4, 0);
        mem_w32(r, 0);
        mem_w32(pool, mask | wrap_shl(1u, ((u32)(ring))));
    } else {
        if (~mask & wrap_shl(1u, ((u32)(ring)))) return -1;
        r = pool + 4 + K_RING_A * ((u32)(ring));
    }
    const s32 head = mem_r32s(r);
    if (head - mem_r32s(r + 4) >= 32) return ring;
    const u32 i = ((u32)(head)) & 0x1Fu;
    mem_w32(r + 8 + 4 * i, 0);
    mem_w32(r + 136 + 4 * i, 90);
    mem_w32(r, ((u32)(head + 1)));
    const u32 e = r + 264 + 64 * i;
    for (size_t _i1 = 0; _i1 < 12; ++_i1) { const u32 w = ((const u32[]){0u, 1u, 2u, 4u, 5u, 6u, 8u, 9u, 10u, 12u, 13u, 14u})[_i1]; mem_w32(e + 4 * w, mem_r32(sample + 4 * w)); }
    return ring;
}

/* 8007BE3C */
s32 trail_a_replace(s32 ring, u32 sample)
{
    
    const u32 pool = mem_r32(K_TRAILS);
    if (ring < 0 || (~mem_r32(pool) & wrap_shl(1u, ((u32)(ring))))) return -1;
    const u32 r = pool + 4 + K_RING_A * ((u32)(ring));
    const u32 e = r + 264 + 64 * ((((u32)(mem_r8(r))) - 1u) & 0x1Fu);
    for (size_t _i2 = 0; _i2 < 12; ++_i2) { const u32 w = ((const u32[]){0u, 1u, 2u, 4u, 5u, 6u, 8u, 9u, 10u, 12u, 13u, 14u})[_i2]; mem_w32(e + 4 * w, mem_r32(sample + 4 * w)); }
    return ring;
}

/* 8007CC6C */
s32 trail_b_push(s32 ring, u32 sample)
{
    
    const u32 pool = mem_r32(K_TRAILS);
    const u32 mask = mem_r32(pool + K_POOL_B);
    u32 r;
    if (ring == -1) {
        if (mask == 0xFFFFFFFFu) return -1;
        ring = lowest_free(mask);
        r = mem_r32(K_TRAILS) + K_POOL_B + 4 + K_RING_B * ((u32)(ring));
        mem_w32(r + 4, 0);
        mem_w32(r, 0);
        mem_w32(mem_r32(K_TRAILS) + K_POOL_B, mask | wrap_shl(1u, ((u32)(ring))));
    } else {
        if (~mem_r32(pool + K_POOL_B) & wrap_shl(1u, ((u32)(ring)))) return -1;
        r = pool + K_POOL_B + 4 + K_RING_B * ((u32)(ring));
    }
    const s32 head = mem_r32s(r);
    if (head - mem_r32s(r + 4) >= 32) return ring;
    const u32 i = ((u32)(head)) & 0x1Fu;
    mem_w32(r + 8 + 4 * i, 0);
    mem_w32(r + 136 + 4 * i, 63);
    mem_w32(r, ((u32)(head + 1)));
    const u32 e = r + 264 + 32 * i;
    for (size_t _i3 = 0; _i3 < 6; ++_i3) { const u32 w = ((const u32[]){0u, 1u, 2u, 4u, 5u, 6u})[_i3]; mem_w32(e + 4 * w, mem_r32(sample + 4 * w)); }
    return ring;
}

/* 8007CDF8 */
s32 trail_b_replace(s32 ring, u32 sample)
{
    
    const u32 pool = mem_r32(K_TRAILS);
    if (ring < 0 || (~mem_r32(pool + K_POOL_B) & wrap_shl(1u, ((u32)(ring))))) return -1;
    const u32 r = pool + K_POOL_B + 4 + K_RING_B * ((u32)(ring));
    const u32 e = r + 264 + 32 * ((((u32)(mem_r8(r))) - 1u) & 0x1Fu);
    for (size_t _i4 = 0; _i4 < 6; ++_i4) { const u32 w = ((const u32[]){0u, 1u, 2u, 4u, 5u, 6u})[_i4]; mem_w32(e + 4 * w, mem_r32(sample + 4 * w)); }
    return ring;
}

/* 8007C9E8 */
void trails_sample_weapons(void)
{
    
    const u32 base = mem_r32(K_WEAPONS);
    const u32 live = mem_r32(base + 5448);
    for (u32 i = 0; i < 32; ++i) {
        const u32 obj = base + 200 + 164 * i;
        const u32 handle = mem_r32(K_TRAILS) + i + K_HANDLES_A;
        if ((~live & (1u << i)) || !(mem_r8(obj + 53) & 8u)) {
            mem_w8(handle, 0xFF);
            continue;
        }
        rot_matrix_yxz(obj + 44, K_SCRATCH);
        load_scratch_rotation();
        const s32 px = mem_r32s(obj + 28), py = mem_r32s(obj + 32), pz = mem_r32s(obj + 36);
        for (u32 k = 0; k < 4; ++k) {
            gte_mtc2(0, mem_r32(0x800B4124u + 8 * k));
            gte_op(0x486012);
            mem_w32(K_SCRATCH + 0x20 + 16 * k, ((u32)((((s32)(gte_mfc2(25))) << 3) + px)));
            mem_w32(K_SCRATCH + 0x24 + 16 * k, ((u32)((((s32)(gte_mfc2(26))) << 3) + py)));
            mem_w32(K_SCRATCH + 0x28 + 16 * k, ((u32)((((s32)(gte_mfc2(27))) << 3) + pz)));
        }
        const s32 ring = mem_r8s(mem_r32(K_TRAILS) + i + K_HANDLES_A);
        if ((mem_r32(mem_r32(K_WORLD) + 12) & 3u) != (i & 3u) && ring >= 0) {
            trail_a_replace(ring, K_SCRATCH + 0x20);
            continue;
        }
        const s32 r = trail_a_push(ring, K_SCRATCH + 0x20);
        mem_w8(mem_r32(K_TRAILS) + i + K_HANDLES_A, ((u32)(r)));
    }
}

/* 8007D7E0 */
void trails_sample_aircraft(void)
{
    
    for (u32 i = 0; i < 32; ++i) {
        const u32 e = mem_r32(mem_r32(K_SLOTS) + 4 * i);
        const u32 handle = mem_r32(K_TRAILS) + i + K_HANDLES_B;
        if ((mem_r32(e) & 0x14000u) != 0x14000u || !(mem_r8(e + 5) & 8u)) {
            mem_w8(handle, 0xFF);
            continue;
        }
        const s32 type = mem_r16s(e + 72);
        if (!(2 * type < 62) || type < 0) continue;
        u32 offsets = 0x800B4144u + 16u * ((u32)(type));
        rot_matrix_yxz(e + 24, K_SCRATCH);
        load_scratch_rotation();
        const s32 px = mem_r32s(e + 8), py = mem_r32s(e + 12), pz = mem_r32s(e + 16);
        for (u32 k = 0; k < 2; ++k) {
            gte_mtc2(0, mem_r32(offsets));
            gte_mtc2(1, mem_r32(offsets + 4));
            gte_op(0x486012);
            mem_w32(K_SCRATCH + 0x40, gte_mfc2(25));
            mem_w32(K_SCRATCH + 0x44, gte_mfc2(26));
            mem_w32(K_SCRATCH + 0x48, gte_mfc2(27));
            offsets += 8;
            mem_w32(K_SCRATCH + 0x20 + 16 * k, ((u32)((mem_r32s(K_SCRATCH + 0x40) << 3) + px)));
            mem_w32(K_SCRATCH + 0x24 + 16 * k, ((u32)((mem_r32s(K_SCRATCH + 0x44) << 3) + py)));
            mem_w32(K_SCRATCH + 0x28 + 16 * k, ((u32)((mem_r32s(K_SCRATCH + 0x48) << 3) + pz)));
        }
        if ((mem_r32(mem_r32(K_WORLD) + 12) & 1u) == (i & 1u)) {
            const s32 r = trail_b_push(mem_r8s(mem_r32(K_TRAILS) + i + K_HANDLES_B), K_SCRATCH + 0x20);
            mem_w8(mem_r32(K_TRAILS) + i + K_HANDLES_B, ((u32)(r)));
        } else {
            const s32 ring = mem_r8s(mem_r32(K_TRAILS) + i + K_HANDLES_B);
            if (ring >= 0) trail_b_replace(ring, K_SCRATCH + 0x20);
        }
    }
}

void trails_age(u32 mask_at, u32 ring_bytes)
{
    u32 mask = mem_r32(mask_at);
    for (u32 k = 0; k < 32; ++k) {
        const u32 head = mask_at + 4 + ring_bytes * k;
        const u32 tail = head + 4;
        if (mask & (1u << k)) {
            for (s32 n = mem_r32s(tail); n < mem_r32s(head); ++n) {
                const u32 i = ((u32)(n)) & 0x1Fu;
                const s32 life = mem_r32s(head + 136 + 4 * i) - 1;
                mem_w32(head + 8 + 4 * i, mem_r32(head + 8 + 4 * i) + 1);
                mem_w32(head + 136 + 4 * i, ((u32)(life)));
            }
            if (mem_r32s(head + 136 + 4 * (mem_r32(tail) & 0x1Fu)) < 0) mem_w32(tail, mem_r32(tail) + 1);
            if (mem_r32s(tail) >= mem_r32s(head)) mask &= ~(1u << k);
        }
    }
    mem_w32(mask_at, mask);
}

/* 8007DAC8 */
u32 sim_step7(void)
{
    
    GUEST_FRAME(frame, 24);
    trails_sample_weapons();
    trails_age_weapons();
    trails_sample_aircraft();
    return trails_age_aircraft();
}
