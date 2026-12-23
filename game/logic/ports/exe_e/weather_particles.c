/*
 * ports/exe_e/weather_particles.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_e/weather_particles.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"
#include "logic/view_proj.h"
#include "logic/settings.h"

#define K_VIEW (G_SCRATCH + 28)
#define K_VERTEX (G_SCRATCH + 60)

#define K_MOTION (G_SCRATCH + 92)
#define K_SCREEN (G_SCRATCH + 140)

#define K_EFFECTS (0x800BCF90u)
#define K_CAMERA_ENTITY (0x800BCEB0u)

typedef struct WeatherPosition {
    u32 x, y, z;
} WeatherPosition;

static WeatherPosition weather_space(u32 depth, u32 shift, bool scroll)
{
    matrix_put(K_VIEW, geom.rot);
    const u32 back = mem_r32(G_WORLD) + 44;     /* (view to world: its third column is ahead) */
    u32 offset(u32 axis) {
        const s32 camera = wrap_neg(((s32)(mem_r32(G_SCRATCH + 8 + 4 * axis)))) >> shift;
        return ((u32)(camera)) - (u32)(mem_r16s(back + 6 * axis + 4) * (s32)depth >> 12);
    }
    WeatherPosition position = {offset(0), offset(1), offset(2)};
    if (scroll) position.y += mem_r32(mem_r32(G_SCENE) + 40) << 7;
    geom.move[2] = (s32)depth;
    return position;
}

static void weather_vertex(u32 out, WeatherPosition position, u32 noise, u32 shift, u32 mask)
{
    mem_w16(out, ((position.x + noise) & mask) - ((mask + 1) / 2));
    const s32 y_noise = ((s32)(noise)) >> shift, z_noise = y_noise >> shift;
    mem_w16(out + 2, ((position.y + ((u32)(y_noise))) & mask) - ((mask + 1) / 2));
    mem_w16(out + 4, ((position.z + ((u32)(z_noise))) & mask) - ((mask + 1) / 2));
}

/* the records from run on at an entry of the picture */
static void link_weather(u32 run, u32 ot_offset)
{
    mem_w32(G_SCRATCH + 4, dr_link(mem_r32(G_SCRATCH) + ot_offset, run, mem_r32(G_SCRATCH + 4)));
}

/* count streaks of three lines each: every vertex where it is, then where it
 * was a moment ago */
void weather_streak_mesh(u32 x, u32 y, u32 z, s32 count, u32 velocity_shift, s32 fall, u32 colour)
{
    const WeatherPosition position = {x, y, z};
    const u32 first = gr_pos(), noise = mem_r32(K_EFFECTS);
    weather_vertex(K_VERTEX, position, 0, 8, 8191);
    for (s32 streak = 0; streak < count; ++streak) {
        for (u32 vertex = 0; vertex < 3; ++vertex) {
            Spot at;
            geom_project(&at, v3_at(K_VERTEX));
            weather_vertex(K_VERTEX, position, mem_r32(noise + 4 * (3 * streak + vertex)), 8, 8191);
            dr_line(hazed(colour, AC3_MIN(4096, AC3_ABS(at.z - 8192))), at.xy, 0x00030303u, 0);
        }
    }
    const u32 params = mem_r32(mem_r32(G_WORLD) + 40);
    for (u32 axis = 0; axis < 3; ++axis)
        mem_w16(K_VERTEX + 2 * axis, mem_r16(G_SCRATCH + 20 + 2 * axis) - mem_r16(params + 172 + 2 * axis));
    rot_matrix_yxz_t(K_VERTEX, K_MOTION);
    geom_rot_at(K_MOTION);
    for (u32 axis = 0; axis < 3; ++axis) {
        s32 speed = ((s32)(mem_r32(params + 156 + 4 * axis))) >> velocity_shift;
        if (axis == 1) speed += fall;
        mem_w16(K_VERTEX + 2 * axis, speed);
    }
    const V3 moved = in_view(v3_at(K_VERTEX));
    geom_move(moved.x, moved.y, moved.z + 8192);
    weather_vertex(K_VERTEX, position, 0, 8, 8191);
    weather_vertex(K_VERTEX + 8, position, mem_r32(noise), 8, 8191);
    weather_vertex(K_VERTEX + 16, position, mem_r32(noise + 4), 8, 8191);
    for (s32 streak = 0; streak < count; ++streak) {
        const V3 was[3] = { v3_at(K_VERTEX), v3_at(K_VERTEX + 8), v3_at(K_VERTEX + 16) };
        Spot at[3];
        geom_project3(at, was);
        weather_vertex(K_VERTEX, position, mem_r32(noise + 4 * (2 + 3 * streak)), 8, 8191);
        weather_vertex(K_VERTEX + 8, position, mem_r32(noise + 4 * (3 + 3 * streak)), 8, 8191);
        weather_vertex(K_VERTEX + 16, position, mem_r32(noise + 4 * (4 + 3 * streak)), 8, 8191);
        for (u32 vertex = 0; vertex < 3; ++vertex) gr_at(first + 3 * streak + vertex)->line.xy[1] = at[vertex].xy;
    }
}

/* 8008E4F8 */
void draw_high_cloud_streaks(void)
{
    
    GUEST_FRAME(frame, 48);
    const WeatherPosition position = weather_space(8192, 10, false);
    const s32 height = wrap_add(((s32)(mem_r32(G_SCRATCH + 12))), ((s32)(mem_r32(mem_r32(K_CAMERA_ENTITY) + 4))));
    const s32 blend = AC3_CLAMP(height >> 14, 0, 4096);
    if (blend > 0) {
        geom_far(48, 0, 0);
        const u32 run = gr_pos();
        dr_rect(hazed(0x6203135Fu, AC3_MAX(0, 4224 - 2 * blend)), 0xFF88FF60u, 0x00F00140u);
        link_weather(run, 4);
    }
    geom_far(3120, 2864, 496);
    const u32 colour = hazed(0x52534333u, blend);
    geom_far(48, 48, 48);
    const u32 run = gr_pos();
    weather_streak_mesh(position.x, position.y, position.z, 64, 9, 0, colour);
    link_weather(run, 16376);
    geom_rot_at(K_VIEW); geom_move(0, 0, 0);
}

/* 8008EB58 */
void draw_rain_streaks(void)
{
    
    GUEST_FRAME(frame, 48);
    const u32 descriptor = mem_r32(mem_r32(G_WORLD) + 616);
    s32 count = mem_r8(descriptor + 29); if (!count) return;
    geom_far(48, 48, 48);
    const s32 fade = ((s32)(mem_r32(descriptor + 28))) >> 16;
    if (fade >= 4096) return;
    const s32 camera_y = ((s32)(mem_r32(G_SCRATCH + 12)));
    const s32 height = wrap_add(camera_y, ((s32)(mem_r32(mem_r32(K_CAMERA_ENTITY) + 4))));
    count = AC3_MIN(count, 85);
    const u32 layer = mem_r32(descriptor + 12);
    const s32 altitude = height >= 0 ? height >> 8 :
        wrap_sub(((s16)(layer)), ((s32)(((layer >> 17) & 127) * (layer >> 24)))) - ((camera_y >> 12) + 2048);
    if (altitude >= 4096) return;
    u32 colour = hazed(0x5225211Du, fade);
    if (altitude > 0) {
        colour = hazed(colour, altitude); count -= (count * altitude) / 4096;
        if (count <= 0) return;
    }
    mem_w32(G_SCRATCH + 144, count);
    const WeatherPosition position = weather_space(8192, 8, true);
    const u32 run = gr_pos();
    weather_streak_mesh(position.x, position.y, position.z, count, 8, -128, colour);
    link_weather(run, 112);
    geom_rot_at(K_VIEW); geom_move(0, 0, 0);
}

/* 8008F1B8 */
void draw_snow_flakes(void)
{
    
    const u32 descriptor = mem_r32(mem_r32(G_WORLD) + 616);
    s32 count = mem_r8(descriptor + 29); if (!count) return;
    geom_far(0, 0, 0);
    const s32 fade = ((s32)(mem_r32(descriptor + 28))) >> 16;
    if (fade >= 4096) return;
    const s32 altitude = mem_r16s(descriptor + 8) - (((s32)(mem_r32(G_SCRATCH + 12))) >> 12);
    if (altitude >= 4096) return;
    u32 colour = hazed(0x2E838383u, fade);
    if (altitude > 0) {
        colour = hazed(colour, altitude); count -= (count * altitude) / 4096;
        if (count <= 0) return;
    }
    geom_far(256, 256, 256);
    const WeatherPosition position = weather_space(14336, 8, true);
    const u32 noise = mem_r32(K_EFFECTS), run = gr_pos();
    weather_vertex(K_VERTEX, position, 0, 9, 16383);
    for (s32 flake = 0; flake < count; ++flake) {
        Spot at;
        geom_project(&at, v3_at(K_VERTEX));
        weather_vertex(K_VERTEX, position, mem_r32(noise + 4 * flake), 9, 16383);
        const s32 depth = at.z; mem_w32(K_SCREEN, at.xy);
        const s32 size = AC3_MAX(2, (23686 - depth) >> 12);
        const s32 x = mem_r16s(K_SCREEN), y = mem_r16s(K_SCREEN + 2);
        if (AC3_ABS(x) - size >= 161 || AC3_ABS(y) - size >= 121) continue;
        const s32 left = x - (size >> 1), top = y - (size >> 1);
        GsPoly *q = dr_poly(hazed(colour, AC3_MIN(4096, AC3_ABS(depth - 7168) >> 2)));
        dr_xy4(q, dr_pt(left, top), dr_pt(left + size, top), dr_pt(left, top + size), dr_pt(left + size, top + size));
        dr_tex(q, 0x461610F0u, 0x003810FFu, 0x1FF0, 0x1FFF);
        dr_fine(q, (u8)spot_frac(&at));
    }
    link_weather(run, 112);
    geom_rot_at(K_VIEW); geom.move[2] = 0;
}

/* The farthest entry an effect with its own depth may take. On the PS1 what
 * is past the table's end goes into the last entry, the sky's, before all
 * terrain (which ends at 16384). With depth tested that entry is a backdrop:
 * a patch of the water's shine hid behind every bank there and came out in
 * front of them one entry nearer, one picture this, the next that. The last
 * entry of the world keeps the depth test. */
u32 effect_slot(u32 slot) { return AC3_MIN(slot, g_setting[SET_ZBUFFER] ? 4093u : 4094u); }

/* The patches lie on the ground plane: level land at that height is drawn
 * over them (on the PS1 always: their entry is twice their depth). A little
 * farther than they are: no contest of equal depths. */
static u16 fleck_z(u32 sz) { return (u16)AC3_MIN(sz + (sz >> 5) + 8, 65535u); }

/* A patch leaves the 16384-unit box on one side and comes back on the other;
 * only ahead does its depth fade it. At the box's sides it faded nothing: on
 * a wide picture it vanished in view. The last 1024 units of the box fade. */
static s32 fleck_edge_fade(u32 x, u32 z)
{
    const s32 ax = AC3_ABS((s16)x), az = AC3_ABS((s16)z);
    const s32 in = 8192 - AC3_MAX(ax, az);
    return in >= 1024 ? 0 : 4096 - 4 * in;
}

/* A patch's entry. The game's is twice the patch's depth: whatever lies within
 * twice its distance is drawn over it. On the river that is the walls'
 * reflection, quad by quad: a patch came out from under one as the camera
 * closed in, or as the reflection's palette band moved, and went under the
 * next. With its own depth tested it is filed at its nearest corner, less the
 * entries a ground quad's own depth may lie before its far side: after
 * everything behind it, always. */
static u32 fleck_slot(u32 depth, u32 nearest) { return g_setting[SET_ZBUFFER] ? (u32)AC3_MAX((s32)(nearest >> 3) - 200, 64) : depth >> 2; }

/* The patches as squares on the ground (every comparison on whole pixels and
 * depths, as the game's). The four corners differ by the view's X and Z
 * columns alone. */
static void large_flecks(WeatherPosition position, const u32 *noise, s32 count)
{
    ViewProj p;
    view_proj(&p);
    const u32 table = mem_r32(G_SCRATCH);
    const s32 y = (s16)position.y;
    s32 x0 = (s16)((position.x & 16383) - 8192), z0 = (s16)((position.z & 16383) - 8192);
    u32 packet = mem_r32(G_SCRATCH + 4);
    for (s32 flake = 0; flake < count; ++flake) {
        const u32 random = noise[flake];
        const s32 shifted = ((s32)random) >> 9, x = x0, z = z0;
        x0 = (s16)(((position.x + random) & 16383) - 8192);
        z0 = (s16)(((position.z + (u32)shifted) & 16383) - 8192);
        float a[3];
        view_at(&p, (float)x, (float)y, (float)z, a);
        if (a[2] < 1.0f) continue;
        const s32 depth = (s32)a[2];
        const s32 fade = AC3_MAX(depth < 2192 ? 2 * (2192 - depth) : (depth - 4415) >> 2, fleck_edge_fade((u32)x, (u32)z));
        if (fade >= 4097) continue;
        ViewPoint c[4];
        if (!view_screen(&p, a, &c[0]) || AC3_ABS(c[0].y >> 4) >= 161 || AC3_ABS(c[0].x >> 4) >= 251) continue;
        const float dx = (float)((random & 255) + 800), dz = (float)(((random >> 16) & 255) + 800);
        const float ax[3] = { p.r[0][0] * dx, p.r[1][0] * dx, p.r[2][0] * dx }, az[3] = { p.r[0][2] * dz, p.r[1][2] * dz, p.r[2][2] * dz };
        const float b[3] = { a[0] + ax[0], a[1] + ax[1], a[2] + ax[2] }, d[3] = { a[0] + az[0], a[1] + az[1], a[2] + az[2] };
        const float e[3] = { b[0] + az[0], b[1] + az[1], b[2] + az[2] };
        if (!view_screen(&p, b, &c[1]) || !view_screen(&p, d, &c[2]) || !view_screen(&p, e, &c[3])) continue;
        const u32 left = (shifted & 1) ? 0 : 63, right = 63 - left;
        const u32 top = (shifted & 2) ? 128 : 191, bottom = 319 - top;
        const u32 nearest = (u32)AC3_MIN(AC3_MIN(c[0].z, c[1].z), AC3_MIN(c[2].z, c[3].z));
        const u32 run = gr_pos();
        GsWorldQuad *q = dr_world_quad(0x2E000000u | (fade > 0 ? depth_colour(0x838383u, 48, 48, 48, fade) : 0x838383u), 57u, 0x4ED6u);
        for (int i = 0; i < 4; ++i) { q->x[i] = c[i].x; q->y[i] = c[i].y; q->z[i] = fleck_z((u32)c[i].z); }
        q->uv[0] = (u16)(top << 8 | left); q->uv[1] = (u16)(top << 8 | right);
        q->uv[2] = (u16)(bottom << 8 | left); q->uv[3] = (u16)(bottom << 8 | right);
        packet = dr_link(table + 4 * effect_slot(fleck_slot((u32)depth, nearest)), run, packet);
    }
    mem_w32(G_SCRATCH + 4, packet);
}

/* 8008F580 */
void draw_large_flecks(void)
{
    
    GUEST_FRAME(frame, 8);
    geom_far(48, 48, 48);
    const WeatherPosition position = weather_space(9216, 12, false);
    const u32 descriptor = mem_r32(mem_r32(G_WORLD) + 616), noise = mem_r32(K_EFFECTS);
    const s32 count = AC3_MAX(1, ((s32)(mem_r8(descriptor + 28))));
    large_flecks(position, (const u32 *)(const void *)mem_ptr(noise, 4u * (u32)count), count);
    geom_rot_at(K_VIEW); geom.move[2] = 0;
}
