/*
 * ports/exe_c/particle_triangles.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/particle_triangles.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"

#define K_SCRATCH (0x1F800000u)
#define K_TRIG (0x800B7104u)

#define K_ORIENTATION (0x40)
#define K_SIZE (0x70)
#define K_DEPTH (0x68)
#define K_MAGNIFICATION (0x6C)

static s32 absolute(s32 x)
{ return x < 0 ? wrap_neg(x) : x; }

static bool relative_position(u32 particle, u32 view, u32 rotation, Spot *at)
{
    const s32 x = wrap_sub(mem_r32(particle + 4), mem_r32(view + 8)) >> 12;
    if (((u32)(x)) + 32768u > 65535u) return false;
    const s32 y = wrap_sub(mem_r32(particle + 8), mem_r32(view + 12)) >> 12;
    if (((u32)(y)) + 32768u > 65535u) return false;
    const s32 z = wrap_sub(mem_r32(particle + 12), mem_r32(view + 16)) >> 12;
    if (((u32)(z)) + 32768u > 65535u) return false;
    geom_rot_at(rotation);
    geom_move(0, 0, 0);
    geom_project(at, v3(x, y, z));
    return true;
}

static u32 layer(s32 depth)
{ return ((u32)(AC3_CLAMP(depth >> 3, 0, 4094))); }

static void link_run(u32 view, u32 run, u32 bucket)
{ mem_w32(view + 4, dr_link(mem_r32(view) + 4 * bucket, run, mem_r32(view + 4))); }

static s32 low_component(u32 v)
{ return ((s32)(v << 21)) >> 21; }

static s32 middle_component(u32 v)
{ return ((s32)(v << 11)) >> 21; }

static s32 high_component(u32 v)
{ return ((s32)(v)) >> 21; }

/* The random numbers as triangles: three words are nine numbers of eleven
 * bits, taken in one order for a mesh's odd halves and in another for its
 * even ones. As points_project has them: x y, x y, x y, z z, z. */
static void mesh_stream(u32 mesh, u32 *to, bool second)
{
    const u32 a = mem_r32(mesh), b = mem_r32(mesh + 4), c = mem_r32(mesh + 8);
    const s32 al = low_component(a), am = middle_component(a), ah = high_component(a);
    const s32 bl = low_component(b), bm = middle_component(b), bh = high_component(b);
    const s32 cl = low_component(c), cm = middle_component(c), ch = high_component(c);
    if (second) { to[0] = dr_pt(ah, am); to[1] = dr_pt(bm, bl); to[2] = dr_pt(cl, ch); to[3] = dr_pt(al, bh); to[4] = (u32)cm; }
    else { to[0] = dr_pt(am, al); to[1] = dr_pt(bl, bh); to[2] = dr_pt(ch, cm); to[3] = dr_pt(ah, bm); to[4] = (u32)cl; }
}

/* 80086320 */
u32 particle_debris(u32 particle, u32 view, u32 context)
{
    
    GUEST_FRAME(frame, 0x30);
    Spot at;
    if (!relative_position(particle, view, context, &at)) return 1;
    const u32 seed = mem_r32(mem_r32(K_GP + 0x41C) + (particle & 0x1FCu));
    mem_w32(context + K_ORIENTATION, seed);
    mem_w16(context + K_ORIENTATION + 4, (mem_r16(particle + 22) & 256u) ? (u32)half_ticks(mem_r16s(particle)) << 7 : 0);
    const s32 size = mem_r16s(particle + 26), nearPlane = mem_r16s(view + 26);
    mem_w32(context + K_SIZE, size);
    const s32 depth = at.z;
    if (depth <= 0) return ((u32)(nearPlane));
    const s32 radius = ((s32)(wrap_div(wrap_mul(size, nearPlane), depth).lo));
    const s32 front = wrap_sub(depth, radius);
    if (front < (nearPlane >> 4)) return 1;
    const u32 screen = at.xy;
    if (absolute(((s32)(screen)) >> 16) > wrap_add(radius, 120)) return 1;
    if (absolute(((s16)(screen))) > wrap_add(radius, 160)) return 1;
    const u32 run = gr_pos();
    if (radius < 3) {
        const u32 phase = seed + ((u32)(((s32)(seed)) >> 16))
            + ((u32)(mem_r16s(context + K_ORIENTATION + 4)));
        dr_rect((phase & 2048u) ? 0x68636363u : 0x68181818u, screen, 0);
        link_run(view, run, layer(depth));
        return mem_r32(view + 4);
    }
    mem_w32(context + 0x74, radius); mem_w32(context + K_DEPTH, depth);
    const u32 enlargement = front < nearPlane ? 4u : 0u;
    mem_w32(context + K_MAGNIFICATION, enlargement);
    if (enlargement) mem_w32(context + K_SIZE, ((u32)(size)) << 4);
    particle_rotation(context + K_ORIENTATION, mem_r32(context + K_SIZE), context + 32);
    particle_compose_rotation(context + 32);
    geom_move((s32)((u32)at.view.x << enlargement), (s32)((u32)at.view.y << enlargement), (s32)((u32)at.view.z << enlargement));
    const V3 shard[3] = { v3(0, 0, -2048), v3(0, 1024, 512), v3(0, -768, (mem_r16(context + K_ORIENTATION) & 7) << 9) };
    Spot corner[3];
    geom_project3(corner, shard);
    const bool textured = ((s32)(mem_r32(context + 0x74))) >= 7;
    const u32 a = corner[0].xy, b = corner[1].xy, c = corner[2].xy;
    GsPoly *q = dr_poly((textured ? 0x24000000u : 0x20000000u) | (screen_area(a, b, c) < 0 ? 0x636363u : 0x181818u));
    dr_at3(q, NOTE_FRACTIONS | NOTE_DEPTHS, corner_at(&corner[0], enlargement), corner_at(&corner[1], enlargement), corner_at(&corner[2], enlargement));
    if (textured) dr_tex(q, (mem_r16(context + K_ORIENTATION) & 1u) ? 0x45D610E0u : 0x45D61FEFu, 0x003810EFu, 0x1FE0, 0);
    link_run(view, run, layer(((s32)(mem_r32(context + K_DEPTH)))));
    return mem_r32(view + 4);
}

/* 80086A0C */
u32 particle_smoke(u32 particle, u32 view, u32 context)
{
    
    GUEST_FRAME(frame, 0x30);
    Spot at;
    if (!relative_position(particle, view, context, &at)) return 1;
    const u32 randomTable = mem_r32(K_GP + 0x41C);
    const u32 seed = mem_r32(randomTable + (particle & 0x1FCu));
    mem_w32(context + K_ORIENTATION, seed);
    const s32 age = mem_r16s(particle), lifetime = mem_r16s(particle + 2);
    mem_w16(context + K_ORIENTATION + 4, (mem_r16(particle + 22) & 256u) ? (u32)half_ticks(age) << 5 : 0);
    u32 mesh = randomTable + 0x420 + ((((s32)(seed)) >> 4) & 28u);
    u32 noise = randomTable + 4 * (seed & 63u);
    const s32 progress = ((s32)(wrap_div((s32)((u32)half_ticks(age) << 11), lifetime ? lifetime : 1).lo));
    mem_w32(context + 0x90, progress);
    if (progress >= 2731) noise += (((u32)(age)) << 1) & 12u;
    s32 product = wrap_mul(mem_r16s(particle + 26), mem_r16s(K_TRIG + ((u32)(progress >> 2)) * 4));
    if (product < 0) product = wrap_add(product, 4095);
    const s32 size = product >> 12;
    const s32 depth = at.z;
    mem_w32(context + K_SIZE, size);
    if (depth <= 0) return ((u32)(product));
    const s32 nearPlane = mem_r16s(view + 26);
    const s32 radius = ((s32)(wrap_div(wrap_mul(size, nearPlane), depth).lo));
    const s32 front = wrap_sub(depth, radius);
    if (front < (nearPlane >> 4)) return 1;
    const u32 screen = at.xy;
    if (absolute(((s32)(screen)) >> 16) > wrap_add(radius, 120)) return 1;
    if (absolute(((s16)(screen))) > wrap_add(radius, 160)) return ((u32)(depth - 1024));
    s32 fade = (depth - 1024) >> 2;
    if (fade >= 4096) return 0;
    fade = AC3_MAX(fade, 0);
    v3_long_put(context + 0x58, at.view);
    geom_far(48, 48, 48);
    const u32 kind = mem_r16(particle + 24);
    const u32 palette = 0x800B43ACu + 12 * AC3_MIN(kind & 255u, 6u);
    u32 triangles = (kind >> 8) & 31u;
    const u32 enlargement = front < nearPlane ? 4u : 0u;
    mem_w32(context + K_MAGNIFICATION, enlargement);
    if (enlargement) mem_w32(context + K_SIZE, ((u32)(size)) << 4);
    if (triangles & 16u) triangles = AC3_MIN(triangles & 15u, ((u32)(AC3_MAX((radius - 4) >> 1, 1))));
    mem_w32(context + K_DEPTH, layer(depth));
    for (u32 i = 0; i < 3; ++i) mem_w32(context + 0x94 + 4 * i, hazed((mem_r32(palette + 4 * i) & 0xFFFFFFu) | 0x6A000000u, fade));
    particle_rotation(context + K_ORIENTATION, mem_r32(context + K_SIZE) << 2, context + 32);
    particle_compose_rotation(context + 32);
    const u32 tx = mem_r32(context + 0x58) << enlargement;
    geom_move((s32)tx, (s32)(mem_r32(context + 0x5C) << enlargement), (s32)(mem_r32(context + 0x60) << enlargement));
    noise += 4;
    const u32 baseFade = mem_r32(context + 0x90) - 512;
    u32 currentFade = baseFade + (tx & 1023u);
    /* six dots for each of its triangles' pairs, two of each colour */
    enum { MOST = 15 };
    static u32 stream[2 * MOST][5], place[6 * MOST];
    static u16 depths[6 * MOST], frac[6 * MOST];
    if (!triangles) return mem_r32(view + 4);
    for (u32 n = 0; n < 2 * triangles; ++n) mesh_stream(mesh + 12 * n, stream[n], n & 1);
    points_project(&stream[0][0], 6 * triangles, place, depths, frac);
    const u32 run = gr_pos();
    GsRec *const dots = dr_dots();
    uint32_t *w = dr_dots_room(dots, 6 * triangles);
    for (u32 n = 0; w && n < triangles; ++n, w += 12) {
        for (u32 i = 0; i < 3; ++i) {
            const u32 colour = hazed(mem_r32(context + 0x94 + 4 * i), (s16)currentFade);
            w[4 * i] = w[4 * i + 2] = colour;
            w[4 * i + 1] = place[6 * n + 2 * i]; w[4 * i + 3] = place[6 * n + 2 * i + 1];
        }
        currentFade = baseFade + (mem_r32(noise) & 1023u); noise += 4;
    }
    link_run(view, run, mem_r32(context + K_DEPTH));
    return mem_r32(view + 4);
}

/* 8008700C */
u32 particle_meshes_draw(u32 bank)
{
    
    GUEST_FRAME(frame, 0x38);
    const u32 context = K_SCRATCH + 28;
    matrix_put(context, geom.rot);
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
    geom_rot_at(context);
    geom_move(0, 0, 0);
    return 0;
}
