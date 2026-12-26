/*
 * ports/exe_e/weather.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/weather.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"
#include "logic/view_proj.h"
#include "logic/settings.h"

static inline u16 cloud_z(u32 sz) { return (u16)AC3_MIN(2 * sz, 65535u); }
/* One layer's clouds: each a flat square of its own size around the eye's
 * box, its corners apart by the view's X and Z columns alone. Near ones have
 * the whole picture of a cloud, far ones its small version. The layers are
 * projected at half the terrain's scale (camera >> 13): the entry says so (an
 * average depth of four times the slot, where a tile's is eight), and so must
 * the depths (cloud_z). */
static u32 cloud_layer(u32 layer, u32 count, u32 colour, u32 page, s32 camera_x, s32 camera_z, u32 height, u32 slope, u32 packet)
{
    ViewProj p;
    view_proj(&p);
    const u32 *sample = (const u32 *)(const void *)mem_ptr(mem_r32(0x800BCF90u), 4u * count);
    const u32 table = mem_r32(G_SCRATCH);
    const u32 mean = (u32)geom.zsf4;                     /* (the order step of four depths) */
    for (u32 n = count; n; --n, height += slope) {
        const u32 noise = *sample++;
        const float x = (float)(s32)(((noise - (u32)camera_x) & 0x7fffu) - 0x4000u);
        const float z = (float)(s32)((((noise >> 16) - (u32)camera_z) & 0x7fffu) - 0x4000u);
        const float y = (float)(s16)height;
        float a[3];
        ViewPoint c[4];
        view_at(&p, x, y, z, a);
        if (!view_screen(&p, a, &c[0]) || AC3_ABS(c[0].x >> 4) >= 241 || AC3_ABS(c[0].y >> 4) >= 201) continue;
        const float dx = (float)(1365 + 16 * (n & 15u)), wide = (float)(618 + 16 * (n & 7u)), dz = (n & 1u) ? -wide : wide;
        const float b[3] = { a[0] + p.r[0][0] * dx, a[1] + p.r[1][0] * dx, a[2] + p.r[2][0] * dx };
        const float az[3] = { p.r[0][2] * dz, p.r[1][2] * dz, p.r[2][2] * dz };
        const float d[3] = { a[0] + az[0], a[1] + az[1], a[2] + az[2] }, e[3] = { b[0] + az[0], b[1] + az[1], b[2] + az[2] };
        if (!view_screen(&p, b, &c[1]) || !view_screen(&p, d, &c[2]) || !view_screen(&p, e, &c[3])) continue;
        u32 depth = ((u32)(c[0].z + c[1].z + c[2].z + c[3].z) * (mean & 0xFFFFu)) >> 12, word = colour;
        if (depth >= 557) depth = effect_slot(depth);
        else {
            if (depth < 300) continue;
            word = depth_colour(colour, 0, 0, 0, (s32)(556 - depth) << 4);
        }
        const u32 u = depth < 1536 ? (n & 3u) << 6 : 0x2000u | (n & 3u) << 5;
        const u32 across = depth < 1536 ? 63 : 31, down = depth < 1536 ? 0x1F00u : 0x0F00u;
        const u32 run = gr_pos();
        GsWorldQuad *q = dr_world_quad(0x2E000000u | (word & 0xFFFFFFu), page, 0x4DD6u + (layer << 6) + ((s32)height > 0 ? 128u : 0u));
        for (int i = 0; i < 4; ++i) { q->x[i] = c[i].x; q->y[i] = c[i].y; q->z[i] = cloud_z((u32)c[i].z); }
        q->uv[0] = (u16)u; q->uv[1] = (u16)(u + across); q->uv[2] = (u16)(u | down); q->uv[3] = (u16)((u + across) | down);
        packet = dr_link(table + 4 * depth, run, packet);
    }
    return packet;
}

/* 8008D9F4 */
u32 draw_cloud_layers(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 kWork = G_SCRATCH + 28;
    const u32 kColour = 44, kCounts = 48, kHeights = 56, kSlopes = 64;
    u32 packet = mem_r32(G_SCRATCH + 4);
    const u32 settings = mem_r32(mem_r32(G_WORLD) + 616) + 8;
    const u32 altitude = 0u - ((u32)(mem_r32s(G_SCRATCH + 12) >> 12));
    for (u32 layer = 0; layer < 2; ++layer) {
        const u32 definition = mem_r32(settings + 4 * layer);
        const s32 height = ((s32)(altitude + ((u32)(mem_r16s(settings + 4 * layer)))));
        mem_w32(kWork + kHeights + 4 * layer, ((u32)(height >> (layer + 1))));
        mem_w32(kWork + kSlopes + 4 * layer, 0u - (definition >> 25));
        mem_w32(kWork + kCounts + 4 * layer, AC3_MIN(128u, (definition >> 16) & 255u));
    }
    const u32 cloud_colour = mem_r32(settings + 12);
    mem_w32(kWork + kColour, (cloud_colour & 0xFFFFFFu) | 0x2E000000u);
    const u32 page = (cloud_colour >> 24) ? 89u : 57u;
    geom_far(0, 0, 0);
    for (u32 layer = 0; layer < 2; ++layer) {
        if (clouds_take(layer)) continue;               /* (volumes: clouds.c) */
        s32 camera_x = mem_r32s(G_SCRATCH + 8) >> 13;
        s32 camera_z = mem_r32s(G_SCRATCH + 16) >> 13;
        if (!layer) {
            camera_x += mem_r32s(G_SCRATCH + 8) >> 15;
            camera_z += mem_r32s(G_SCRATCH + 16) >> 15;
        }
        u32 height = mem_r32(kWork + kHeights + 4 * layer);
        u32 colour = mem_r32(kWork + kColour);
        const s32 fade = ((s32)(height)) >> 2;
        if (fade >= 4096) continue;
        if (fade > 0) colour = hazed(colour, fade);
        if (!(colour & 0xFFFFFFu)) continue;
        mem_w32(kWork + 40, colour);
        const u32 count = mem_r32(kWork + kCounts + 4 * layer);
        packet = cloud_layer(layer, count, colour & 0xFFFFFFu, page, camera_x, camera_z, height, mem_r32(kWork + kSlopes + 4 * layer), packet);
    }
    mem_w32(G_SCRATCH + 4, packet);
    return 0;
}

/* 8008E038 */
u32 draw_speed_streaks(void)
{
    
    GUEST_FRAME(frame, 72);
    const u32 kWork = G_SCRATCH + 28;
    const u32 world = mem_r32(G_WORLD), view = mem_r32(world + 40);
    s32 speed = 0;
    for (u32 i = 0; i < 3; ++i) {
        const s32 velocity = mem_r32s(view + 156 + 4 * i) >> 7;
        speed += AC3_ABS(velocity);
        mem_w16(kWork + 2 * i, ((u32)(velocity)));
    }
    if (((u32)(speed)) - 512u >= 0x2E01u) return 0;
    u32 colour = 0x2E0F0F0Fu;
    geom_far(0, 0, 0);
    const s32 fade = 4 * (2048 - speed);
    if (fade > 0) colour = hazed(colour, fade);
    const u32 run = gr_pos(), samples = mem_r32(0x800BCF90u);
    const s32 width_scale = 140 * mem_r16s(G_SCRATCH + 26);
    u32 camera_relative[3];
    for (u32 i = 0; i < 3; ++i)     /* (4096 ahead of the eye: the matrix's third column) */
        camera_relative[i] = 0u - ((u32)(mem_r32s(G_SCRATCH + 8 + 4 * i) >> 9)) - (u32)mem_r16s(world + 44 + 6 * i + 4);
    geom_rot_at(world + 76);
    geom.move[2] = 4096;
    geom.h = 160 - AC3_CLAMP((speed - 2048) >> 8, 0, 10);
    for (u32 streak = 0; streak < 16; ++streak) {
        const u32 sample = samples + 8 * streak;
        for (u32 i = 0; i < 3; ++i)
            mem_w16(kWork + 8 + 2 * i, ((mem_r16(sample + 2 * i) + camera_relative[i]) & 0x3FFFu) - 0x2000u);
        for (u32 i = 0; i < 3; ++i) {
            mem_w16(kWork + 16 + 2 * i, mem_r16(kWork + 8 + 2 * i) - mem_r16(kWork + 2 * i));
            mem_w16(kWork + 24 + 2 * i, mem_r16(kWork + 8 + 2 * i) + mem_r16(kWork + 2 * i));
        }
        const V3 ends[3] = { v3_at(kWork + 8), v3_at(kWork + 16), v3_at(kWork + 24) };
        Spot at[3];
        geom_project3(at, ends);
        if (!spot_ok(&at[2])) continue;
        mem_w32(kWork + 40, at[1].xy);
        if (AC3_ABS(mem_r16s(kWork + 40)) >= 241 || AC3_ABS(mem_r16s(kWork + 42)) >= 201) continue;
        mem_w32(kWork + 44, at[2].xy);
        for (u32 i = 0; i < 2; ++i) {
            const s32 depth = at[1 + i].z;
            mem_w32(kWork + 48 + 4 * i, depth ? (u32)(width_scale / depth) : 0u);
        }
        const u32 u = (2 * streak) & 0xE0u;
        GsPoly *q = dr_poly(colour);
        beam_corners(q->xy, kWork + 32);
        dr_tex(q, 0x40D6C000u | u, 0x0037C000u | (u + 63), 0xFF00u | u, 0xFF00u | (u + 63));
    }
    const u32 result = gr_pos() != run ? mem_r32(G_SCRATCH) + 112 : 0;
    if (result) mem_w32(G_SCRATCH + 4, dr_link(result, run, mem_r32(G_SCRATCH + 4)));
    geom.h = mem_r16(G_SCRATCH + 26);
    geom.move[2] = 0;
    return result;
}
