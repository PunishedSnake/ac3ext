/*
 * ports/exe_c/particle_triangles.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/particle_triangles.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_SCRATCH (0x1F800000u)
#define K_TRIG (0x800B7104u)

#define K_ORIENTATION (0x40)
#define K_SIZE (0x70)
#define K_DEPTH (0x68)
#define K_MAGNIFICATION (0x6C)

static s32 absolute(s32 x)
{ return x < 0 ? wrap_neg(x) : x; }

static bool relative_position(Gte* gte, u32 particle, u32 view, u32 rotation)
{
    const s32 x = wrap_sub(mem_r32(particle + 4), mem_r32(view + 8)) >> 12;
    if (((u32)(x)) + 32768u > 65535u) return false;
    const s32 y = wrap_sub(mem_r32(particle + 8), mem_r32(view + 12)) >> 12;
    if (((u32)(y)) + 32768u > 65535u) return false;
    const s32 z = wrap_sub(mem_r32(particle + 12), mem_r32(view + 16)) >> 12;
    if (((u32)(z)) + 32768u > 65535u) return false;
    for (u32 i = 0; i < 5; ++i) gte_ctc2(i, mem_r32(rotation + 4 * i));
    for (u32 i = 5; i < 8; ++i) gte_ctc2(i, 0);
    gte_mtc2(0, (((u32)(x)) & 65535u) | (((u32)(y)) << 16));
    gte_mtc2(1, z);
    return true;
}

static u32 layer(s32 depth)
{ return ((u32)(AC3_CLAMP(depth >> 3, 0, 4094))); }

static void link(u32 view, u32 packet, u32 bucket, u32 words)
{
    const u32 head = mem_r32(view) + 4 * bucket;
    mem_w32(packet, mem_r32(head) | (words << 24));
    mem_w32(head, packet & 0xFFFFFFu);
}

static s32 low_component(u32 v)
{ return ((s32)(v << 21)) >> 21; }

static s32 middle_component(u32 v)
{ return ((s32)(v << 11)) >> 21; }

static s32 high_component(u32 v)
{ return ((s32)(v)) >> 21; }

static void mesh_half(u32 mesh, u32 context, bool second)
{
    const u32 a = mem_r32(mesh), b = mem_r32(mesh + 4), c = mem_r32(mesh + 8);
    mem_w16(context + 0x78, second ? high_component(a) : middle_component(a));
    mem_w16(context + 0x7A, second ? middle_component(a) : low_component(a));
    mem_w16(context + 0x7C, second ? low_component(a) : high_component(a));
    mem_w16(context + 0x80, second ? middle_component(b) : low_component(b));
    mem_w16(context + 0x82, second ? low_component(b) : high_component(b));
    mem_w16(context + 0x84, second ? high_component(b) : middle_component(b));
    mem_w16(context + 0x88, second ? low_component(c) : high_component(c));
    mem_w16(context + 0x8A, second ? high_component(c) : middle_component(c));
    mem_w16(context + 0x8C, second ? middle_component(c) : low_component(c));
}

static void mesh_vectors(Gte* gte, u32 context)
{
    gte_mtc2(0, mem_r32(context + 0x78)); gte_mtc2(1, mem_r32(context + 0x7C));
    gte_mtc2(2, mem_r32(context + 0x80)); gte_mtc2(3, mem_r32(context + 0x84));
    gte_mtc2(4, mem_r32(context + 0x88)); gte_mtc2(5, mem_r32(context + 0x8C));
}

/* 80086320 */
u32 particle_debris(u32 particle, u32 view, u32 context)
{
    
    GUEST_FRAME(frame, 0x30);
    if (!relative_position(&(g_gte), particle, view, context)) return 1;
    const u32 seed = mem_r32(mem_r32(K_GP + 0x41C) + (particle & 0x1FCu));
    gte_op(0x180001u);
    mem_w32(context + K_ORIENTATION, seed);
    mem_w16(context + K_ORIENTATION + 4, (mem_r16(particle + 22) & 256u) ? mem_r16(particle) << 8 : 0);
    const s32 size = mem_r16s(particle + 26), nearPlane = mem_r16s(view + 26);
    mem_w32(context + K_SIZE, size);
    const s32 depth = ((s32)(gte_mfc2(19)));
    if (depth <= 0) return ((u32)(nearPlane));
    const s32 radius = ((s32)(wrap_div(wrap_mul(size, nearPlane), depth).lo));
    const s32 front = wrap_sub(depth, radius);
    if (front < (nearPlane >> 4)) return 1;
    const u32 screen = gte_mfc2(14);
    if (absolute(((s32)(screen)) >> 16) > wrap_add(radius, 120)) return 1;
    if (absolute(((s16)(screen))) > wrap_add(radius, 160)) return 1;
    const u32 packet = mem_r32(view + 4);
    if (radius < 3) {
        link(view, packet, layer(depth), 2);
        const u32 phase = seed + ((u32)(((s32)(seed)) >> 16))
            + ((u32)(mem_r16s(context + K_ORIENTATION + 4)));
        mem_w32(packet + 4, (phase & 2048u) ? 0x68636363u : 0x68181818u);
        mem_w32(packet + 8, screen);
        mem_w32(view + 4, packet + 12);
        return packet + 12;
    }
    mem_w32(context + 0x74, radius); mem_w32(context + K_DEPTH, depth);
    const u32 enlargement = front < nearPlane ? 4u : 0u;
    mem_w32(context + K_MAGNIFICATION, enlargement);
    if (enlargement) mem_w32(context + K_SIZE, ((u32)(size)) << 4);
    const u32 tx = gte_mfc2(25) << enlargement, ty = gte_mfc2(26) << enlargement, tz = gte_mfc2(27) << enlargement;
    particle_rotation(context + K_ORIENTATION, mem_r32(context + K_SIZE), context + 32);
    particle_compose_rotation(context + 32);
    gte_ctc2(5, tx); gte_ctc2(6, ty); gte_ctc2(7, tz);
    gte_mtc2(0, 0); gte_mtc2(1, -2048);
    gte_mtc2(2, 0x04000000); gte_mtc2(3, 512);
    gte_mtc2(4, 0xFD000000); gte_mtc2(5, (mem_r16(context + K_ORIENTATION) & 7u) << 9);
    gte_op(0x280030u);
    const bool textured = ((s32)(mem_r32(context + 0x74))) >= 7;
    link(view, packet, layer(((s32)(mem_r32(context + K_DEPTH)))), textured ? 7 : 4);
    if (textured) {
        mem_w32(packet + 12, (mem_r16(context + K_ORIENTATION) & 1u) ? 0x45D610E0u : 0x45D61FEFu);
        mem_w32(packet + 20, 0x003810EFu); mem_w16(packet + 28, 0x1FE0);
        mem_w32(packet + 8, gte_mfc2(12)); mem_w32(packet + 16, gte_mfc2(13)); mem_w32(packet + 24, gte_mfc2(14));
    } else {
        mem_w32(packet + 8, gte_mfc2(12)); mem_w32(packet + 12, gte_mfc2(13)); mem_w32(packet + 16, gte_mfc2(14));
    }
    gte_op(0x1400006u);
    mem_w32(packet + 4, (textured ? 0x24000000u : 0x20000000u)
        | (((s32)(gte_mfc2(24))) < 0 ? 0x636363u : 0x181818u));
    const u32 end = packet + (textured ? 32 : 20);
    mem_w32(view + 4, end);
    return end;
}

/* 80086A0C */
u32 particle_smoke(u32 particle, u32 view, u32 context)
{
    
    GUEST_FRAME(frame, 0x30);
    if (!relative_position(&(g_gte), particle, view, context)) return 1;
    const u32 randomTable = mem_r32(K_GP + 0x41C);
    gte_op(0x180001u);
    const u32 seed = mem_r32(randomTable + (particle & 0x1FCu));
    mem_w32(context + K_ORIENTATION, seed);
    const s32 age = mem_r16s(particle), lifetime = mem_r16s(particle + 2);
    mem_w16(context + K_ORIENTATION + 4, (mem_r16(particle + 22) & 256u) ? ((u32)(age)) << 6 : 0);
    u32 mesh = randomTable + 0x420 + ((((s32)(seed)) >> 4) & 28u);
    u32 noise = randomTable + 4 * (seed & 63u);
    const s32 progress = ((s32)(wrap_div(((s32)(((u32)(age)) << 12)), lifetime ? lifetime : 1).lo));
    mem_w32(context + 0x90, progress);
    if (progress >= 2731) noise += (((u32)(age)) << 1) & 12u;
    s32 product = wrap_mul(mem_r16s(particle + 26), mem_r16s(K_TRIG + ((u32)(progress >> 2)) * 4));
    if (product < 0) product = wrap_add(product, 4095);
    const s32 size = product >> 12;
    const s32 depth = ((s32)(gte_mfc2(19)));
    mem_w32(context + K_SIZE, size);
    if (depth <= 0) return ((u32)(product));
    const s32 nearPlane = mem_r16s(view + 26);
    const s32 radius = ((s32)(wrap_div(wrap_mul(size, nearPlane), depth).lo));
    const s32 front = wrap_sub(depth, radius);
    if (front < (nearPlane >> 4)) return 1;
    const u32 screen = gte_mfc2(14);
    if (absolute(((s32)(screen)) >> 16) > wrap_add(radius, 120)) return 1;
    if (absolute(((s16)(screen))) > wrap_add(radius, 160)) return ((u32)(depth - 1024));
    s32 fade = (depth - 1024) >> 2;
    if (fade >= 4096) return 0;
    fade = AC3_MAX(fade, 0);
    gte_mtc2(8, fade);
    mem_w32(context + 0x58, gte_mfc2(25)); mem_w32(context + 0x5C, gte_mfc2(26)); mem_w32(context + 0x60, gte_mfc2(27));
    gte_ctc2(21, 48); gte_ctc2(22, 48); gte_ctc2(23, 48); gte_mtc2(6, 0x6A000000);
    const u32 kind = mem_r16(particle + 24);
    const u32 palette = 0x800B43ACu + 12 * AC3_MIN(kind & 255u, 6u);
    for (u32 i = 0; i < 3; ++i) gte_mtc2(20 + i, mem_r32(palette + 4 * i));
    u32 triangles = (kind >> 8) & 31u;
    gte_op(0xF8002Au);
    const u32 enlargement = front < nearPlane ? 4u : 0u;
    mem_w32(context + K_MAGNIFICATION, enlargement);
    if (enlargement) mem_w32(context + K_SIZE, ((u32)(size)) << 4);
    if (triangles & 16u) triangles = AC3_MIN(triangles & 15u, ((u32)(AC3_MAX((radius - 4) >> 1, 1))));
    mem_w32(context + K_DEPTH, layer(depth));
    for (u32 i = 0; i < 3; ++i) mem_w32(context + 0x94 + 4 * i, gte_mfc2(20 + i));
    particle_rotation(context + K_ORIENTATION, mem_r32(context + K_SIZE) << 2, context + 32);
    particle_compose_rotation(context + 32);
    const u32 tx = mem_r32(context + 0x58) << enlargement;
    gte_ctc2(5, tx); gte_ctc2(6, mem_r32(context + 0x5C) << enlargement); gte_ctc2(7, mem_r32(context + 0x60) << enlargement);
    noise += 4;
    const u32 baseFade = mem_r32(context + 0x90) - 512;
    u32 currentFade = baseFade + (tx & 1023u), packet = mem_r32(view + 4);
    for (u32 n = 0; n < triangles; ++n) {
        gte_mtc2(8, currentFade);
        for (u32 i = 0; i < 3; ++i) gte_mtc2(20 + i, mem_r32(context + 0x94 + 4 * i));
        gte_op(0xF8002Au);
        mesh_half(mesh, context, false); mesh += 12;
        for (u32 i = 0; i < 3; ++i) {
            const u32 color = gte_mfc2(20 + i);
            mem_w32(packet + 4 + 16 * i, color); mem_w32(packet + 12 + 16 * i, color);
        }
        mesh_vectors(&(g_gte), context); gte_op(0x280030u);
        mesh_half(mesh, context, true); mesh += 12;
        mem_w32(packet + 8, gte_mfc2(12)); mem_w32(packet + 16, gte_mfc2(13)); mem_w32(packet + 24, gte_mfc2(14));
        mesh_vectors(&(g_gte), context);
        mem_w32(packet, ((packet + 52) & 0xFFFFFFu) | 0x0C000000u);
        gte_op(0x280030u);
        currentFade = baseFade + (mem_r32(noise) & 1023u); noise += 4;
        mem_w32(packet + 32, gte_mfc2(12)); mem_w32(packet + 40, gte_mfc2(13)); mem_w32(packet + 48, gte_mfc2(14));
        packet += 52;
    }
    const u32 head = mem_r32(view) + 4 * mem_r32(context + K_DEPTH);
    const u32 tail = packet - 52;
    mem_w32(tail, (mem_r32(tail) & 0xFF000000u) | (mem_r32(head) & 0xFFFFFFu));
    const u32 start = mem_r32(view + 4);
    mem_w32(head, (mem_r32(head) & 0xFF000000u) | (start & 0xFFFFFFu));
    mem_w32(view + 4, packet);
    return start << 8;
}

/* 8008700C */
u32 particle_meshes_draw(u32 bank)
{
    
    GUEST_FRAME(frame, 0x38);
    const u32 context = K_SCRATCH + 28;
    for (u32 i = 0; i < 5; ++i) mem_w32(context + 4 * i, gte_cfc2(i));
    mem_w32(K_SCRATCH + 0x3FC, g_ac3.sp); g_ac3.sp = K_SCRATCH + 0x3F8;
    const u32 saved = g_ac3.sp - 0x30;
    void prologue(u32 particle, u32 active, u32 group, u32 ret) {
        mem_w32(saved + 0x10, particle);
        mem_w32(saved + 0x14, active);
        mem_w32(saved + 0x18, context);
        mem_w32(saved + 0x1C, bank + 4 * group);
        mem_w32(saved + 0x20, 40 + 896 * group);
        mem_w32(saved + 0x24, group);
        mem_w32(saved + 0x28, ret);
    }
    for (u32 group = 0; group < 10; ++group) {
        u32 active = mem_r32(bank + 4 * group), particle = bank + 40 + 896 * group;
        while (active) {
            if (active & 1u) {
                if (mem_r16(particle + 24) == 0) {
                    prologue(particle, active, group, 0x800870C8u);
                    particle_debris(particle, K_SCRATCH, context);
                } else {
                    prologue(particle, active, group, 0x800870DCu);
                    particle_smoke(particle, K_SCRATCH, context);
                }
            }
            active >>= 1; particle += 28;
        }
    }
    g_ac3.sp = mem_r32(K_SCRATCH + 0x3FC);
    for (u32 i = 0; i < 5; ++i) gte_ctc2(i, mem_r32(context + 4 * i));
    for (u32 i = 5; i < 8; ++i) gte_ctc2(i, 0);
    return 0;
}
