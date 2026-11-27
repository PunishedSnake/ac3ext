/*
 * ports/exe_e/emitters.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/emitters.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_EFFECTS_POINTER (0x800BCF90u)

#define K_SMOKE_POOL (1536)
#define K_DEBRIS_POOL (4248)
#define K_BILLBOARD_POOL (13248)

#define K_FLAGS (0)
#define K_PHASE (2)
#define K_VELOCITY (4)
#define K_SCALE (10)
#define K_POSITION (12)

#define K_PARTICLE_KIND (0)
#define K_LIFE (2)
#define K_PARTICLE_POSITION (4)

#define K_PARTICLE_VELOCITY (16)
#define K_DRAG (22)
#define K_STYLE (24)
#define K_SIZE (26)

static u32 fire_debris(u32 source, const u32 (position)[3] )
{
    if (!(mem_r32(source + K_FLAGS) & (1u << 13))) return 0;
    if (!(lib_rand() & 1)) return 0;
    const u32 debris = pool_take(mem_r32(K_EFFECTS_POINTER) + K_DEBRIS_POOL, 10, 7);
    if (!debris) return 0;
    s32 velocity[3];
    for (u32 axis = 0; axis < 3; ++axis) velocity[axis] = mem_r16s(source + K_VELOCITY + 2 * axis);
    mem_w16(debris + K_PARTICLE_KIND, 0);
    mem_w16(debris + K_LIFE, (lib_rand() & 7) + 20);
    mem_w16(debris + K_STYLE, 0);
    mem_w16(debris + K_SIZE, (lib_rand() & 7) + 12);
    for (u32 axis = 0; axis < 3; ++axis) mem_w32(debris + K_PARTICLE_POSITION + 4 * axis, position[axis] + velocity[axis]);
    for (u32 axis = 0; axis < 3; ++axis)
        mem_w16(debris + K_PARTICLE_VELOCITY + 2 * axis, (velocity[axis] >> 1) + ((s32)(lib_rand() & 255)) - 128);
    mem_w16(debris + K_DRAG, 392);
    return 392;
}

/* 80092D90 */
u32 emit_fire_smoke(u32 source)
{
    
    GUEST_FRAME(frame, 48);
    const u32 phase = (mem_r32(mem_r32(G_WORLD) + 12) + mem_r16s(source + K_PHASE)) & 1;
    if (phase) return phase;
    const s32 scale = mem_r16s(source + K_SCALE);
    u32 position[3];
    for (u32 axis = 0; axis < 3; ++axis) {
        const s32 noise = ((s32)(lib_rand() & 255)) - 128;
        position[axis] = mem_r32(source + K_POSITION + 4 * axis) + (scale * noise >> 2);
    }
    if ((mem_r32(source + K_FLAGS) & (1u << 14)) && (lib_rand() & 3)) {
        const u32 particle = pool_take(mem_r32(K_EFFECTS_POINTER) + K_SMOKE_POOL, 3, 7);
        if (particle) {
            mem_w16(particle + K_LIFE, 10);
            mem_w16(particle + K_PARTICLE_KIND, 0);
            for (u32 axis = 0; axis < 3; ++axis) mem_w32(particle + K_PARTICLE_POSITION + 4 * axis, position[axis]);
            mem_w16(particle + K_DRAG, 0);
            mem_w16(particle + K_STYLE, 256);
            mem_w16(particle + K_SIZE, scale * ((s32)((lib_rand() & 63) + 58)) >> 12);
        }
    }
    const u32 smoke = pool_take(mem_r32(K_EFFECTS_POINTER) + K_SMOKE_POOL, 3, 7);
    if (smoke) {
        mem_w16(smoke + K_PARTICLE_KIND, ((u32)(-3)));
        mem_w16(smoke + K_LIFE, 40);
        for (u32 axis = 0; axis < 3; ++axis) mem_w32(smoke + K_PARTICLE_POSITION + 4 * axis, position[axis]);
        mem_w16(smoke + K_DRAG, 0);
        mem_w16(smoke + K_STYLE, 528);
        mem_w16(smoke + K_SIZE, scale * ((s32)((lib_rand() & 127) + 76)) >> 12);
    }
    return fire_debris(source, position);
}

/* 80092B80 */
u32 emit_hot_puff(u32 source)
{
    
    GUEST_FRAME(frame, 48);
    const s32 scale = mem_r16s(source + K_SCALE);
    u32 position[3];
    for (u32 axis = 0; axis < 3; ++axis) {
        const s32 noise = ((s32)(lib_rand() & 255)) - 128;
        position[axis] = mem_r32(source + K_POSITION + 4 * axis) + (scale * noise >> 3);
    }
    const u32 particle = pool_take(mem_r32(K_EFFECTS_POINTER) + K_SMOKE_POOL, 3, 7);
    if (particle) {
        mem_w16(particle + K_LIFE, 10); mem_w16(particle + K_PARTICLE_KIND, 0);
        for (u32 axis = 0; axis < 3; ++axis) mem_w32(particle + K_PARTICLE_POSITION + 4 * axis, position[axis]);
        mem_w16(particle + K_DRAG, 0); mem_w16(particle + K_STYLE, 256);
        mem_w16(particle + K_SIZE, scale * ((s32)((lib_rand() & 63) + 78)) >> 12);
    }
    return fire_debris(source, position);
}

/* 80093324 */
u32 emit_travelling_debris(u32 source, u32 mode)
{
    
    GUEST_FRAME(frame, 32);
    const u32 particle = pool_take(mem_r32(K_EFFECTS_POINTER) + K_DEBRIS_POOL, 10, 7);
    if (!particle) return 0;
    mem_w16(particle + K_PARTICLE_KIND, 0);
    s32 velocity[3];
    for (u32 axis = 0; axis < 3; ++axis) velocity[axis] = mem_r16s(source + K_VELOCITY + 2 * axis);
    for (u32 axis = 0; axis < 3; ++axis) mem_w16(particle + K_PARTICLE_VELOCITY + 2 * axis, velocity[axis]);
    for (u32 axis = 0; axis < 3; ++axis)
        mem_w32(particle + K_PARTICLE_POSITION + 4 * axis, mem_r32(source + K_POSITION + 4 * axis) - ((u32)(320 * velocity[axis])));
    const s32 scale = mem_r16s(source + K_SCALE);
    mem_w16(particle + K_SIZE, ((s32)((lib_rand() & 127) + 160)) * scale / 4096);
    const s32 duration = mem_r16s(source + K_PHASE);
    const u32 style = mode == 2 ? 2564 : mode ? 5635 : 5632;
    mem_w16(particle + K_LIFE, mode == 2 ? duration / 256 : 80 * duration / 4096);
    mem_w16(particle + K_DRAG, mode == 2 ? 140 : 397);
    mem_w16(particle + K_STYLE, style);
    return style;
}

/* 800935AC */
void emit_seeded_cloud(u32 source, s32 count, u32 mode)
{
    
    GUEST_FRAME(frame, 72);
    if (count <= 0) return;
    const u32 saved_seed = ((u32)(lib_rand()));
    mem_w32(g_ac3.sp + 28, saved_seed);
    lib_srand(((u32)(mem_r16s(source + K_PHASE))));
    for (u32 axis = 0; axis < 3; ++axis) mem_w32(g_ac3.sp + 16 + 4 * axis, mem_r32(source + K_POSITION + 4 * axis));
    const s32 age = mem_r16s(source + 4), spread = mem_r16s(source + 6), scale = mem_r16s(source + K_SCALE);
    for (s32 index = 0; index < count; ++index) {
        const u32 choice = ((u32)(lib_rand()));
        const s32 particle_age = wrap_sub(age, wrap_add(index, ((s32)(choice & (mode ? 3 : 1)))));
        const s32 life = mode ? ((s32)((choice >> 2) & 7)) + 20 : ((s32)(choice & 7)) + 8;
        if (particle_age < 0 || particle_age >= life) {
            lib_rand(); lib_rand();
            continue;
        }
        const u32 particle = transient_particle_alloc();
        if (!particle) continue;
        mem_w32(particle, ((u32)(particle_age)) | (((u32)(life)) << 16));
        const u32 noise = ((u32)(lib_rand()));
        mem_w16(particle + K_DRAG, 0);
        for (u32 axis = 0; axis < 3; ++axis) {
            const s32 displacement = (((s32)((noise >> (2 * axis)) & 511)) - 256) * spread;
            mem_w32(particle + K_PARTICLE_POSITION + 4 * axis, mem_r32(g_ac3.sp + 16 + 4 * axis) + (((u32)(displacement)) << 4));
        }
        const u32 size_noise = ((u32)(lib_rand()));
        mem_w16(particle + K_SIZE, scale * ((s32)(((size_noise >> 3) & 2047) + 3072)) >> 12);
        mem_w16(particle + K_STYLE, mode ? (mode == 1 ? 272 : 528) : ((size_noise & 3) ? 256 : 0));
    }
    lib_srand(mem_r32(g_ac3.sp + 28));
}

/* 800937D8 */
void emit_debris_burst(u32 source, s32 count)
{
    
    GUEST_FRAME(frame, 56);
    if (count <= 0) return;
    u32 position[3];
    for (u32 axis = 0; axis < 3; ++axis) position[axis] = mem_r32(source + K_POSITION + 4 * axis);
    const s32 spread = mem_r16s(source + 6), scale = mem_r16s(source + K_SCALE);
    u32 life = ((u32)(mem_r16s(source + 4)));
    for (s32 index = 0; index < count; ++index, life += 2) {
        const u32 particle = pool_take(mem_r32(K_EFFECTS_POINTER) + K_DEBRIS_POOL, 10, 7);
        if (!particle) break;
        mem_w32(particle, life << 16);
        const u32 noise = ((u32)(lib_rand()));
        const s32 x = (((s32)((noise >> 2) & 255)) - 128) * spread;
        const s32 y = (((s32)((noise >> 4) & 255)) - 128) * spread;
        const s32 z = (((s32)(noise & 255)) - 128) * spread >> 8;
        mem_w16(particle + K_DRAG, 392);
        mem_w32(particle + 4, position[0] + (((u32)(x >> 8)) << 9));
        mem_w32(particle + 8, position[1] + (((u32)(y >> 8)) << 9));
        mem_w16(particle + K_PARTICLE_VELOCITY + 2, (x >> 8) - (x >> 10));
        mem_w16(particle + K_PARTICLE_VELOCITY + 4, y >> 8);
        mem_w32(particle + 12, position[2] + (((u32)(z)) << 9));
        mem_w16(particle + K_PARTICLE_VELOCITY, z);
        mem_w16(particle + K_SIZE, scale * ((s32)((lib_rand() & 4095) + 2048)) / 4096);
    }
}

/* 80093040 */
u32 emit_rising_smoke(u32 source)
{
    
    GUEST_FRAME(frame, 32);
    const u32 phase = (mem_r32(mem_r32(G_WORLD) + 12) + mem_r16s(source + K_PHASE)) & 3;
    if (phase) return phase;
    const s32 scale = mem_r16s(source + K_SCALE);
    const u32 particle = pool_take(mem_r32(K_EFFECTS_POINTER) + K_SMOKE_POOL, 3, 7);
    if (!particle) return 0x00500000u;
    mem_w32(particle, 0x00500000u);
    for (u32 axis = 0; axis < 3; ++axis) {
        const s32 noise = ((s32)(lib_rand() & 63)) - 32;
        mem_w32(particle + K_PARTICLE_POSITION + 4 * axis, mem_r32(source + K_POSITION + 4 * axis) + (scale * noise >> 1));
    }
    const s32 x_velocity = scale * (((s32)(lib_rand() & 63)) - 32) >> 12;
    mem_w16(particle + K_PARTICLE_VELOCITY + 2, -144 * scale >> 12);
    mem_w16(particle + K_PARTICLE_VELOCITY, x_velocity);
    const s32 z_velocity = scale * (((s32)(lib_rand() & 63)) - 32) >> 12;
    mem_w16(particle + K_DRAG, 128);
    mem_w16(particle + K_STYLE, 528);
    mem_w16(particle + K_PARTICLE_VELOCITY + 4, z_velocity);
    const s32 size = scale * ((s32)((lib_rand() & 63) + 88)) >> 12;
    mem_w16(particle + K_SIZE, size);
    return ((u32)(size));
}

/* 8009319C */
u32 emit_trailing_smoke(u32 source)
{
    
    GUEST_FRAME(frame, 48);
    if (mem_r32(mem_r32(G_WORLD) + 12) & 1) return 1;
    const u32 particle = pool_take(mem_r32(K_EFFECTS_POINTER) + K_SMOKE_POOL, 3, 7);
    if (!particle) return 0;
    const s32 duration = mem_r16s(source + K_PHASE), scale = mem_r16s(source + K_SCALE);
    mem_w16(particle + K_PARTICLE_KIND, duration / 1024);
    mem_w16(particle + K_LIFE, ((s32)((lib_rand() & 15) + 64)) * duration / 4096);
    s32 velocity[3];
    for (u32 axis = 0; axis < 3; ++axis) velocity[axis] = mem_r16s(source + K_VELOCITY + 2 * axis);
    mem_w16(particle + K_DRAG, 6);
    for (u32 axis = 0; axis < 3; ++axis) mem_w16(particle + K_PARTICLE_VELOCITY + 2 * axis, velocity[axis]);
    u32 position[3];
    for (u32 axis = 0; axis < 3; ++axis)
        position[axis] = mem_r32(source + K_POSITION + 4 * axis) + (((u32)(velocity[axis])) << 9);
    for (u32 axis = 0; axis < 3; ++axis) {
        const s32 noise = ((s32)(lib_rand() & 255)) - 128;
        if (axis == 2) mem_w16(particle + K_STYLE, 273);
        mem_w32(particle + K_PARTICLE_POSITION + 4 * axis, position[axis] + (noise * scale >> 3));
    }
    const s32 size = ((s32)((lib_rand() & 15) + 240)) * scale >> 12;
    mem_w16(particle + K_SIZE, size);
    return ((u32)(size));
}

/* 80093484 */
u32 emit_billboard(u32 source, u32 oriented)
{
    
    GUEST_FRAME(frame, 32);
    const u32 record = pool_take(mem_r32(K_EFFECTS_POINTER) + K_BILLBOARD_POOL, 1, 6);
    if (!record) return 0;
    const u32 x = mem_r32(source + K_POSITION), y = mem_r32(source + K_POSITION + 4), z = mem_r32(source + K_POSITION + 8);
    mem_w32(record + 4, x); mem_w32(record + 8, y); mem_w32(record + 12, z);
    if (oriented) {
        const u32 orientation = mem_r32(source + 4);
        mem_w16(record + 20, 1);
        mem_w32(record + 16, orientation);
    } else {
        mem_w16(record + 20, 0);
    }
    const u32 kind = ((u32)(mem_r16s(source + K_PHASE))) | 0x10000000u;
    const u32 size = mem_r16(source + K_SCALE);
    mem_w32(record, kind);
    mem_w16(record + 22, size);
    return kind;
}

/* 8009351C */
u32 emit_transient_particle(u32 source, s32 mode)
{
    
    GUEST_FRAME(frame, 32);
    const u32 record = transient_particle_alloc();
    if (!record) return 0;
    const u32 x = mem_r32(source + K_POSITION), y = mem_r32(source + K_POSITION + 4);
    mem_w32(record + 4, x); mem_w32(record + 8, y);
    const u32 z = mem_r32(source + K_POSITION + 8), kind_and_life = mem_r32(source + 4);
    mem_w32(record + 12, z); mem_w32(record, kind_and_life);
    const u32 size = mem_r16(source + K_SCALE);
    mem_w16(record + K_DRAG, 0); mem_w16(record + K_SIZE, size);
    const u32 style = mode < 4 ? (((u32)(mode)) & 3) << 8 : (((((u32)(mode)) & 1) + 1) << 8) | 0x10;
    mem_w16(record + K_STYLE, style);
    return style;
}

/* 80093944 */
u32 emit_short_segment(u32 source)
{
    
    GUEST_FRAME(frame, 24);
    const u32 record = spark_take();
    if (!record) return 3;
    const u32 kind = mem_r16(source + 2);
    mem_w16(record + 2, 3); mem_w16(record, kind);
    const u32 x = mem_r32(source + 8), y = mem_r32(source + 12), z = mem_r32(source + 16);
    const u32 first_width = mem_r8(source + 4), second_width = mem_r16(source + 6) & 255;
    mem_w32(record + 4, (x & 0xFFFFFF00u) | first_width);
    mem_w32(record + 12, z);
    const u32 packed_y = (y & 0xFFFFFF00u) | second_width;
    mem_w32(record + 8, packed_y);
    const u32 end_x = mem_r32(source + 20), end_y = mem_r32(source + 24), end_z = mem_r32(source + 28);
    mem_w32(record + 16, end_x); mem_w32(record + 20, end_y); mem_w32(record + 24, end_z);
    return packed_y;
}
