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

static void restore_view(void)
{
    for (u32 reg = 0; reg < 5; ++reg) gte_ctc2(reg, mem_r32(K_VIEW + 4 * reg));
}

static WeatherPosition weather_space(u32 depth, u32 shift, bool scroll)
{
    for (u32 reg = 0; reg < 5; ++reg) mem_w32(K_VIEW + 4 * reg, gte_cfc2(reg));
    const u32 world = mem_r32(G_WORLD);
    for (u32 reg = 0; reg < 5; ++reg) gte_ctc2(reg, mem_r32(world + 44 + 4 * reg));
    gte_mtc2(0, 0); gte_mtc2(1, depth); gte_op(0x486012u);
    u32 offset(u32 axis) {
        const s32 camera = wrap_neg(((s32)(mem_r32(G_SCRATCH + 8 + 4 * axis)))) >> shift;
        return ((u32)(camera)) - gte_mfc2(25 + axis);
    }
    WeatherPosition position = {offset(0), offset(1), offset(2)};
    if (scroll) position.y += mem_r32(mem_r32(G_SCENE) + 40) << 7;
    restore_view(); gte_ctc2(7, depth);
    return position;
}

static void weather_vertex(u32 out, WeatherPosition position, u32 noise, u32 shift, u32 mask)
{
    mem_w16(out, ((position.x + noise) & mask) - ((mask + 1) / 2));
    const s32 y_noise = ((s32)(noise)) >> shift, z_noise = y_noise >> shift;
    mem_w16(out + 2, ((position.y + ((u32)(y_noise))) & mask) - ((mask + 1) / 2));
    mem_w16(out + 4, ((position.z + ((u32)(z_noise))) & mask) - ((mask + 1) / 2));
}

static void load_vertex(u32 out, u32 slot)
{
    gte_mtc2(2 * slot, mem_r32(out)); gte_mtc2(2 * slot + 1, mem_r32(out + 4));
}

/* the records from run on at an entry of the picture */
static void link_weather(u32 run, u32 ot_offset)
{
    mem_w32(G_SCRATCH + 4, dr_link(mem_r32(G_SCRATCH) + ot_offset, run, mem_r32(G_SCRATCH + 4)));
}

/* count streaks of three lines each: every vertex where it is, then where it
 * was a moment ago */
void weather_streak_mesh(u32 x, u32 y, u32 z, s32 count, u32 velocity_shift, s32 fall)
{
    const WeatherPosition position = {x, y, z};
    const u32 first = gr_pos(), noise = mem_r32(K_EFFECTS);
    weather_vertex(K_VERTEX, position, 0, 8, 8191);
    for (s32 streak = 0; streak < count; ++streak) {
        for (u32 vertex = 0; vertex < 3; ++vertex) {
            load_vertex(K_VERTEX, 0); const u32 random = mem_r32(noise + 4 * (3 * streak + vertex));
            gte_op(0x180001u); weather_vertex(K_VERTEX, position, random, 8, 8191);
            const s32 depth = ((s32)(gte_mfc2(19))), fade = AC3_MIN(4096, AC3_ABS(depth - 8192));
            const u32 screen = gte_mfc2(14);
            gte_mtc2(8, fade); gte_op(0x780010u);
            dr_line(gte_mfc2(22), screen, 0x00030303u, 0);
        }
    }
    const u32 params = mem_r32(mem_r32(G_WORLD) + 40);
    for (u32 axis = 0; axis < 3; ++axis)
        mem_w16(K_VERTEX + 2 * axis, mem_r16(G_SCRATCH + 20 + 2 * axis) - mem_r16(params + 172 + 2 * axis));
    rot_matrix_yxz_t(K_VERTEX, K_MOTION);
    for (u32 reg = 0; reg < 5; ++reg) gte_ctc2(reg, mem_r32(K_MOTION + 4 * reg));
    for (u32 axis = 0; axis < 3; ++axis) {
        s32 speed = ((s32)(mem_r32(params + 156 + 4 * axis))) >> velocity_shift;
        if (axis == 1) speed += fall;
        mem_w16(K_VERTEX + 2 * axis, speed);
    }
    load_vertex(K_VERTEX, 0); gte_op(0x486012u);
    gte_ctc2(5, gte_mfc2(25)); gte_ctc2(6, gte_mfc2(26));
    gte_ctc2(7, gte_mfc2(27) + 8192);
    weather_vertex(K_VERTEX, position, 0, 8, 8191);
    weather_vertex(K_VERTEX + 8, position, mem_r32(noise), 8, 8191);
    weather_vertex(K_VERTEX + 16, position, mem_r32(noise + 4), 8, 8191);
    for (s32 streak = 0; streak < count; ++streak) {
        for (u32 vertex = 0; vertex < 3; ++vertex) load_vertex(K_VERTEX + 8 * vertex, vertex);
        const u32 next_noise = mem_r32(noise + 4 * (2 + 3 * streak));
        gte_op(0x280030u);
        weather_vertex(K_VERTEX, position, next_noise, 8, 8191);
        weather_vertex(K_VERTEX + 8, position, mem_r32(noise + 4 * (3 + 3 * streak)), 8, 8191);
        weather_vertex(K_VERTEX + 16, position, mem_r32(noise + 4 * (4 + 3 * streak)), 8, 8191);
        for (u32 vertex = 0; vertex < 3; ++vertex) gr_at(first + 3 * streak + vertex)->line.xy[1] = gte_mfc2(12 + vertex);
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
        gte_ctc2(21, 48); gte_ctc2(22, 0); gte_ctc2(23, 0); gte_mtc2(6, 0x6203135Fu);
        gte_mtc2(8, AC3_MAX(0, 4224 - 2 * blend));
        gte_op(0x780010u);
        const u32 run = gr_pos();
        dr_rect(gte_mfc2(22), 0xFF88FF60u, 0x00F00140u);
        link_weather(run, 4);
    }
    gte_mtc2(6, 0x52534333u); gte_ctc2(21, 3120); gte_ctc2(22, 2864); gte_ctc2(23, 496);
    gte_mtc2(8, blend); gte_op(0x780010u);
    const u32 colour = gte_mfc2(22);
    gte_ctc2(21, 48); gte_ctc2(22, 48); gte_ctc2(23, 48); gte_mtc2(6, colour);
    const u32 run = gr_pos();
    weather_streak_mesh(position.x, position.y, position.z, 64, 9, 0);
    link_weather(run, 16376);
    restore_view(); gte_ctc2(5, 0); gte_ctc2(6, 0); gte_ctc2(7, 0);
}

/* 8008EB58 */
void draw_rain_streaks(void)
{
    
    GUEST_FRAME(frame, 48);
    const u32 descriptor = mem_r32(mem_r32(G_WORLD) + 616);
    s32 count = mem_r8(descriptor + 29); if (!count) return;
    gte_ctc2(21, 48); gte_ctc2(22, 48); gte_ctc2(23, 48); gte_mtc2(6, 0x5225211Du);
    const s32 fade = ((s32)(mem_r32(descriptor + 28))) >> 16; gte_mtc2(8, fade);
    if (fade >= 4096) return;
    gte_op(0x780010u);
    const s32 camera_y = ((s32)(mem_r32(G_SCRATCH + 12)));
    const s32 height = wrap_add(camera_y, ((s32)(mem_r32(mem_r32(K_CAMERA_ENTITY) + 4))));
    count = AC3_MIN(count, 85);
    const u32 layer = mem_r32(descriptor + 12);
    const s32 altitude = height >= 0 ? height >> 8 :
        wrap_sub(((s16)(layer)), ((s32)(((layer >> 17) & 127) * (layer >> 24)))) - ((camera_y >> 12) + 2048);
    const u32 colour = gte_mfc2(22); if (altitude >= 4096) return;
    gte_mtc2(8, altitude); gte_mtc2(6, colour);
    if (altitude > 0) {
        gte_op(0x780010u); count -= (count * altitude) / 4096;
        const u32 faded = gte_mfc2(22); if (count <= 0) return;
        gte_mtc2(6, faded);
    }
    mem_w32(G_SCRATCH + 144, count);
    const WeatherPosition position = weather_space(8192, 8, true);
    const u32 run = gr_pos();
    weather_streak_mesh(position.x, position.y, position.z, count, 8, -128);
    link_weather(run, 112);
    restore_view(); gte_ctc2(5, 0); gte_ctc2(6, 0); gte_ctc2(7, 0);
}

/* 8008F1B8 */
void draw_snow_flakes(void)
{
    
    const u32 descriptor = mem_r32(mem_r32(G_WORLD) + 616);
    s32 count = mem_r8(descriptor + 29); if (!count) return;
    gte_ctc2(21, 0); gte_ctc2(22, 0); gte_ctc2(23, 0); gte_mtc2(6, 0x2E838383u);
    const s32 fade = ((s32)(mem_r32(descriptor + 28))) >> 16; gte_mtc2(8, fade);
    if (fade >= 4096) return;
    gte_op(0x780010u);
    const s32 altitude = mem_r16s(descriptor + 8) - (((s32)(mem_r32(G_SCRATCH + 12))) >> 12);
    const u32 colour = gte_mfc2(22); if (altitude >= 4096) return;
    gte_mtc2(6, colour); gte_mtc2(8, altitude);
    if (altitude > 0) {
        gte_op(0x780010u); count -= (count * altitude) / 4096;
        const u32 faded = gte_mfc2(22); if (count <= 0) return;
        gte_mtc2(6, faded);
    }
    gte_ctc2(21, 256); gte_ctc2(22, 256); gte_ctc2(23, 256);
    const WeatherPosition position = weather_space(14336, 8, true);
    const u32 noise = mem_r32(K_EFFECTS), run = gr_pos();
    weather_vertex(K_VERTEX, position, 0, 9, 16383);
    for (s32 flake = 0; flake < count; ++flake) {
        load_vertex(K_VERTEX, 0); const u32 random = mem_r32(noise + 4 * flake); gte_op(0x180001u);
        weather_vertex(K_VERTEX, position, random, 9, 16383);
        const s32 depth = ((s32)(gte_mfc2(19))); mem_w32(K_SCREEN, gte_mfc2(14));
        gte_mtc2(8, AC3_MIN(4096, AC3_ABS(depth - 7168) >> 2));
        const s32 size = AC3_MAX(2, (23686 - depth) >> 12); gte_op(0x780010u);
        const s32 x = mem_r16s(K_SCREEN), y = mem_r16s(K_SCREEN + 2);
        if (AC3_ABS(x) - size >= 161 || AC3_ABS(y) - size >= 121) continue;
        const s32 left = x - (size >> 1), top = y - (size >> 1);
        GsPoly *q = dr_poly(gte_mfc2(22));
        dr_xy4(q, dr_pt(left, top), dr_pt(left + size, top), dr_pt(left, top + size), dr_pt(left + size, top + size));
        dr_tex(q, 0x461610F0u, 0x003810FFu, 0x1FF0, 0x1FFF);
    }
    link_weather(run, 112);
    restore_view(); gte_ctc2(7, 0);
}

/* The farthest entry an effect with its own depth may take. On the PS1 what
 * is past the table's end goes into the last entry, the sky's, before all
 * terrain (which ends at 16384). With depth tested that entry is a backdrop:
 * a patch of the water's shine hid behind every bank there and came out in
 * front of them one entry nearer, one picture this, the next that. The last
 * entry of the world keeps the depth test. */
u32 effect_slot(u32 slot) { return AC3_MIN(slot, g_own_depth && g_setting[SET_ZBUFFER] && gte_fast_on ? 4093u : 4094u); }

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

/* A patch's entry: at its nearest corner, less the entries a ground quad's
 * own depth may lie before its far side (see below). */
static u32 fleck_slot(u32 depth, u32 nearest) { return g_setting[SET_ZBUFFER] ? (u32)AC3_MAX((s32)(nearest >> 3) - 200, 64) : depth >> 2; }

/* The patches as squares on the ground, projected here: the rules of
 * draw_large_flecks with its own depths (every comparison on whole pixels
 * and depths, as there). The four corners differ by the view's X and Z
 * columns alone. */
static void large_flecks_native(WeatherPosition position, const u32 *noise, s32 count)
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
    gte_mtc2(6, 0x2E838383u); gte_ctc2(21, 48); gte_ctc2(22, 48); gte_ctc2(23, 48);
    const WeatherPosition position = weather_space(9216, 12, false);
    const u32 descriptor = mem_r32(mem_r32(G_WORLD) + 616), noise = mem_r32(K_EFFECTS);
    const s32 count = AC3_MAX(1, ((s32)(mem_r8(descriptor + 28))));
    if (world_quads()) {
        large_flecks_native(position, (const u32 *)(const void *)mem_ptr(noise, 4u * (u32)count), count);
        restore_view(); gte_ctc2(7, 0);
        return;
    }
    u32 packet = mem_r32(G_SCRATCH + 4);
    weather_vertex(K_VERTEX, position, 0, 9, 16383);
    for (u32 vertex = 0; vertex < 3; ++vertex) mem_w16(K_VERTEX + 8 * vertex + 2, position.y);
    for (s32 flake = 0; flake < count; ++flake) {
        load_vertex(K_VERTEX, 0); const u32 random = mem_r32(noise + 4 * flake); gte_op(0x180001u);
        const u32 old_x = mem_r16(K_VERTEX), old_z = mem_r16(K_VERTEX + 4);
        mem_w16(K_VERTEX, ((position.x + random) & 16383) - 8192);
        mem_w16(K_VERTEX + 8, old_x); mem_w16(K_VERTEX + 12, old_z);
        mem_w16(K_VERTEX + 16, old_x + (random & 255) + 800);
        mem_w16(K_VERTEX + 20, old_z + ((random >> 16) & 255) + 800);
        const s32 shifted = ((s32)(random)) >> 9;
        mem_w16(K_VERTEX + 4, ((position.z + ((u32)(shifted))) & 16383) - 8192);
        const s32 depth = ((s32)(gte_mfc2(19))); mem_w32(K_SCREEN, gte_mfc2(14));
        if (depth <= 0 || AC3_ABS(mem_r16s(K_SCREEN + 2)) >= 161 || AC3_ABS(mem_r16s(K_SCREEN)) >= 251) continue;
        s32 fade = depth < 2192 ? 2 * (2192 - depth) : (depth - 4415) >> 2;
        const bool own = g_own_depth && gte_fast_on;
        if (own) fade = AC3_MAX(fade, fleck_edge_fade(old_x, old_z));
        if (fade >= 4097) continue;
        const u32 corner_frac = own ? gte_value_frac(mem_r32(K_SCREEN)) : 0;
        gte_mtc2(1, mem_r32(K_VERTEX + 20)); gte_mtc2(2, mem_r32(K_VERTEX + 16));
        gte_mtc2(3, mem_r32(K_VERTEX + 12)); gte_mtc2(4, mem_r32(K_VERTEX + 16)); gte_mtc2(5, mem_r32(K_VERTEX + 20));
        gte_op(0x280030u);
        const u32 left = (shifted & 1) ? 0 : 63, right = 63 - left;
        const u32 top = (shifted & 2) ? 128 : 191, bottom = 319 - top;
        /* The game's entry is twice the patch's depth: whatever lies within
         * twice its distance is drawn over it. On the river that is the
         * walls' reflection, quad by quad: a patch came out from under one as
         * the camera closed in, or as the reflection's palette band moved,
         * and went under the next. With its own depth tested it is filed at
         * its nearest corner, less the entries a ground quad's own depth may
         * lie before its far side: after everything behind it, always. */
        u32 slot = (u32)depth >> 2;
        if (own) {
            u32 nearest = (u32)depth;
            for (u32 k = 17; k < 20; ++k) nearest = AC3_MIN(nearest, gte_mfc2(k));
            slot = fleck_slot((u32)depth, nearest);
        }
        const u32 ot = mem_r32(G_SCRATCH) + 4 * effect_slot(slot);
        if (((s32)(gte_mfc2(19))) <= 0) continue;
        /* (a corner behind the eye lands anywhere: such a patch flashed across the picture) */
        if (own && (!gte_mfc2(17) || !gte_mfc2(18))) continue;
        const u32 run = gr_pos();
        GsPoly *q = dr_poly(0x2E838383u);
        dr_xy4(q, mem_r32(K_SCREEN), gte_mfc2(13), gte_mfc2(12), gte_mfc2(14));
        dr_tex(q, 0x4ED60000u | top << 8 | left, 57u << 16 | top << 8 | right, bottom << 8 | left, bottom << 8 | right);
        if (own) {
            const u16 fr[4] = { (u16)corner_frac, (u16)gte_value_frac(gte_mfc2(13)), (u16)gte_value_frac(gte_mfc2(12)), (u16)gte_value_frac(gte_mfc2(14)) };
            const u16 vz[4] = { fleck_z((u32)depth), fleck_z(gte_mfc2(18)), fleck_z(gte_mfc2(17)), fleck_z(gte_mfc2(19)) };
            dr_notes(q, fr, vz, NOTE_DEPTH_OWN);
        }
        if (fade > 0) { gte_mtc2(8, fade); gte_op(0x780010u); dr_tint(q, gte_mfc2(22)); }
        packet = dr_link(ot, run, packet);
    }
    mem_w32(G_SCRATCH + 4, packet); restore_view(); gte_ctc2(7, 0);
}
