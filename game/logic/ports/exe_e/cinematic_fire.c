/*
 * ports/exe_e/cinematic_fire.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/cinematic_fire.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_EFFECTS_POINTER (0x800BCF90u)
#define K_SMOKE_POOL (1536)
#define K_DEBRIS_POOL (4248)

/* 80093D1C */
u32 emit_cinematic_fire(u32 x, u32 y, u32 z, u32 phase)
{
    
    GUEST_FRAME(frame, 40);
    if (phase & 1) {
        const u32 smoke = pool_take(mem_r32(K_EFFECTS_POINTER) + K_SMOKE_POOL, 3, 7);
        if (smoke) {
            const bool bright = (lib_rand() & 1) != 0;
            mem_w16(smoke, 0xFFFFu);
            mem_w16(smoke + 2, (lib_rand() & 7) + (bright ? 12 : 30));
            mem_w32(smoke + 4, x + ((((u32)(lib_rand())) - 16384u) << 9));
            mem_w32(smoke + 8, y);
            mem_w32(smoke + 12, z + ((((u32)(lib_rand())) - 16384u) << 9));
            mem_w16(smoke + 22, 0); mem_w16(smoke + 24, bright ? 256 : 528);
            mem_w16(smoke + 26, (lib_rand() & (bright ? 511 : 255)) + (bright ? 1000 : 1600));
        }
    }
    if (lib_rand() & 1) {
        const u32 debris = pool_take(mem_r32(K_EFFECTS_POINTER) + K_DEBRIS_POOL, 10, 7);
        if (debris) {
            mem_w16(debris, 0); mem_w16(debris + 2, (lib_rand() & 15) + 60);
            mem_w32(debris + 4, x + ((((u32)(lib_rand())) - 16384u) << 9));
            mem_w32(debris + 8, y - 3276800u);
            mem_w32(debris + 12, z + ((((u32)(lib_rand())) - 16384u) << 9));
            mem_w16(debris + 22, 152);
            mem_w16(debris + 16, ((s32)(lib_rand() & 255)) - 128);
            mem_w16(debris + 20, ((s32)(lib_rand() & 255)) - 128);
            mem_w16(debris + 18, 0); mem_w16(debris + 24, 0);
            mem_w16(debris + 26, (lib_rand() & 255) + 240);
        }
    }
    const u32 spark = pool_take(mem_r32(K_EFFECTS_POINTER) + K_DEBRIS_POOL, 10, 7);
    if (!spark) return 30;
    mem_w16(spark, 30); mem_w16(spark + 2, (lib_rand() & 7) + 80);
    const s32 offset_x = ((s32)((((u32)(lib_rand())) - 16384u) << 9)) >> 1;
    mem_w32(spark + 4, x + offset_x); mem_w32(spark + 8, y - 819200u);
    const s32 offset_z = ((s32)((((u32)(lib_rand())) - 16384u) << 9)) >> 1;
    mem_w32(spark + 12, z + offset_z); mem_w16(spark + 22, 152);
    mem_w16(spark + 16, ((s32)(lib_rand() & 127)) - 64);
    mem_w16(spark + 20, ((s32)(lib_rand() & 127)) - 64);
    mem_w16(spark + 18, 0); mem_w16(spark + 24, 7684);
    const u32 size = (lib_rand() & 1023) + 2000;
    mem_w16(spark + 26, size);
    return size;
}

/* 80093FC0 */
u32 cinematic_fire_update(s32 age)
{
    
    GUEST_FRAME(frame, 24);
    if (age < 11) return 1;
    if (age >= 736) return 0;
    s32 pulse = rsin(age * 64);
    if (pulse < 0) pulse = -pulse;
    if (age >= 390) pulse = (pulse >> 1) + 2048;
    u32 world = mem_r32(G_WORLD);
    const u32 next = effect_red_flash(mem_r32(world + 16) + 8, mem_r32(world + 20), 4096 - pulse);
    mem_w32(mem_r32(G_WORLD) + 20, next);
    mem_w32(mem_r32(K_EFFECTS_POINTER) + 1480, 1);
    if (age >= 391) return 0;
    const u32 noise = ((u32)(lib_rand()));
    if (noise & 1) {
        world = mem_r32(G_WORLD);
        mem_w16(world + 656, mem_r16(world + 656) + ((noise >> 1) & 1));
        mem_w16(world + 658, mem_r16(world + 658) + ((noise >> 3) & 7));
    }
    if (!(age & 1)) return age < 111 ? 1 : 0;
    s32 x, y, z;
    if (age < 111) {
        x = -9500; y = -2400; z = -5000;
    } else if (age < 201) {
        x = -7000; y = -2500; z = -3500;
    } else if (age < 281) {
        const s32 progress = (age - 220) * 4096 / 50;
        x = -1000 * progress / 4096 - 16000;
        y = 500 * progress / 4096 - 2500;
        z = 12000 * progress / 4096 + 55000;
    } else {
        const s32 progress = (age - 320) * 4096 / 40;
        x = 1000 * progress / 4096 - 18000;
        y = 800 * progress / 4096 - 2500;
        z = 7000 * progress / 4096 + 63000;
    }
    return emit_cinematic_fire(((u32)(x)) << 12, ((u32)(y)) << 12, ((u32)(z)) << 12, ((u32)(age >> 1)));
}
