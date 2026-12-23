/*
 * ports/exe_b/hud_radar.c - the radar in the corner and the mission's map
 * (Select). 8003C5B0..8003EC0C of the original; what is where is computed in
 * logic/hud.c (radar_marks, radar_missile_marks).
 */
#include "logic/hud_draw.h"

#define K_RADAR_CENTER (0x800BCFB0u)
#define K_RADAR_RANGE (0x800C6D7Cu)
#define K_MARKS (0x800C6A60u)
#define K_MISSILE_MARKS (0x800C68E0u)
#define K_BEACON (0x80023DECu)
#define K_BEACON_ARMS (0x800BCC68u)
#define K_FRAME_XY (0x800B108Cu)
#define K_FRAME_UV (0x800B10ACu)
#define K_MAP_SHAPES (0x800BCC2Cu)
#define K_MAP_TILES (0x800BCC70u)

/* 8003D5C0: the ground under the disc, a quad of the map's own picture */
static void radar_ground(void)
{
    const u32 c = mem_r32(K_RADAR_CENTER);
    const s32 range = mem_r32s(K_RADAR_RANGE);
    const s32 cx = mem_r32s(c), cz = mem_r32s(c + 4);
    s32 x0 = ((cx - range) >> 12) << 12, x1 = (((cx + range) >> 12) << 12) + 4096;
    s32 z0 = (((cz + range) >> 12) << 12) + 4096, z1 = ((cz - range) >> 12) << 12;
    x0 = AC3_CLAMP(x0, -262144, 0x3FFFF); x1 = AC3_CLAMP(x1, -262144, 0x3FFFF);
    z0 = AC3_CLAMP(z0, -262143, 0x40000); z1 = AC3_CLAMP(z1, -262143, 0x40000);
    const s32 cs = mem_r32s(c + 12), sn = mem_r32s(c + 8);
    u32 corner(s32 x, s32 z) {
        const s32 dx = x - cx, dz = cz - z;
        return dr_pt((u32)(wrap_div(32 * ((dx * cs + dz * sn) >> 12), range).lo + 44),
                     (u32)(wrap_div(32 * ((-dx * sn + dz * cs) >> 12), range).lo + 46));
    }
    /* (a texel is a cell of the map; the map's north is up) */
    const u32 u0 = (u32)((x0 >> 12) + 64), u1 = (u32)((x1 >> 12) + 64), v0 = (u32)((-z0 >> 12) + 64), v1 = (u32)((-z1 >> 12) + 64);
    GsPoly *q = hud_image(0x636363, 0x5714, 5, hud_uv(u0, v0), hud_uv(u1, v0), hud_uv(u0, v1), hud_uv(u1, v1));
    dr_xy4(q, corner(x0, z0), corner(x1, z0), corner(x0, z1), corner(x1, z1));
}

/* 8003DFF8 */
static void radar_mark(u32 mark)
{
    const u32 flags = mem_r8(mark), side = mem_r8(mark + 2);
    if (!(flags & 1u)) return;
    u32 u = 98, v = 6, size = 0;               /* a dot */
    if (flags & 8u) size = side == 1 ? 3u : 2u;
    else {
        const u32 kind = mem_r8(mark + 1), band = mem_r8(mark + 5), heading = mem_r8(mark + 4);
        if (kind == 0 && band < 3) {           /* an aircraft: below, level, above */
            static const u8 glyph[3][3] = { { 4, 62, 51 }, { 6, 0, 11 }, { 8, 0, 17 } };
            size = glyph[band][0]; u = glyph[band][1] + size * heading; v = glyph[band][2];
        } else if (kind == 1) size = band + 2u;
        else if (kind == 2) size = 1;
    }
    u32 level = (flags & 0x10u) ? mem_r8(mark + 3) : 131u;
    if ((flags & 4u) && (mem_r32(mem_r32(G_WORLD) + 12) & 2u)) level >>= 3;      /* (the target blinks) */
    const u32 rgb = side == 0 ? hud_rgb(level >> 1, level >> 1, level >> 1) : side == 1 ? hud_rgb(level, 0, 0)
                  : side == 2 ? hud_rgb(0, 0, level) : side == 3 ? hud_rgb(level, level, 0) : 0;
    hud_sprite(rgb, mem_r8(mark + 6) - (size >> 1), mem_r8(mark + 7) - (size >> 1), u, v, size, size, HUD_CLUT);
}

/* 8003DE5C: missiles, then friend and foe, the neutral ones on top */
static void radar_marks_draw(void)
{
    void aircraft(bool neutral) {
        for (u32 k = 64; k-- > 2; ) {
            const u32 mark = K_MARKS + 12 * k;
            if ((mem_r16(G_SLOT_FLAGS + 4 * k) & 0x2000u) && !mem_r8(mark + 2) == neutral) radar_mark(mark);
        }
    }
    if (mem_r32s(K_RADAR_RANGE) <= 0x8000)
        for (u32 k = 32; k-- > 0; ) radar_mark(K_MISSILE_MARKS + 12 * k);
    aircraft(false);
    aircraft(true);
}

/* 8003E274: a beacon's two arms on the radar, and three triangles over it in
 * the world, when it is near */
typedef struct { bool arms, near; u32 arm[2][2], tri[3][3], level[3]; } Beacon;
static void radar_beacon(Beacon *out, u32 beacon)
{
    GUEST_FRAME(f, 0x58);
    const u32 c = mem_r32(K_RADAR_CENTER), camera = mem_r32(mem_r32(G_WORLD) + 40);
    const s32 dx = (mem_r32s(beacon) >> 12) - mem_r32s(c), dz = mem_r32s(c + 4) - (mem_r32s(beacon + 8) >> 12);
    const s32 ax = AC3_ABS(dx), az = AC3_ABS(dz), range = mem_r32s(K_RADAR_RANGE);
    s32 d;
    if (ax >= 0x4000 || az >= 0x4000) d = 16 * square_root0((dx >> 4) * (dx >> 4) + (dz >> 4) * (dz >> 4));
    else d = square_root0(dx * dx + dz * dz);
    if (range < d) return;
    const s32 cs = mem_r32s(c + 12), sn = mem_r32s(c + 8);
    const s32 px = wrap_div(32 * ((dx * cs + dz * sn) >> 12), range).lo, py = wrap_div(32 * ((-dx * sn + dz * cs) >> 12), range).lo;
    if ((u32)(px + 31) >= 0x3Fu || (u32)(py + 31) >= 0x3Fu) return;
    const u32 x = (u32)(px + 44), y = (u32)(py + 46);
    out->arms = true;
    for (u32 i = 0; i < 2; ++i) {
        const u32 shift = mem_r8(K_BEACON_ARMS + 4 + i) & 31u;
        const u32 a = (mem_r16(K_BEACON_ARMS + 2 * i) + mem_r16(c + 16) - mem_r16(beacon + 18)) & 0x3FFFu;
        out->arm[i][0] = dr_pt(x, y);
        out->arm[i][1] = dr_pt(x + (u32)(mem_r16s(G_SIN_COS + 2 * a) >> shift), y + (u32)(mem_r16s(G_SIN_COS + 0x2000 + 2 * a) >> shift));
    }
    const s32 away = vec_distance(beacon, camera + 4);
    if (away > 0x7FFF) return;
    const u32 mat = FRAME_AT(f, 0x10), v = FRAME_AT(f, 0x30), sxy = FRAME_AT(f, 0x38), p = FRAME_AT(f, 0x40), flag = FRAME_AT(f, 0x44);
    for (u32 axis = 0; axis < 3; ++axis) {
        mem_w16(v + 2 * axis, (u32)((mem_r32s(beacon + 4 * axis) - mem_r32s(camera + 4 + 4 * axis)) >> 12));
        mem_w32(mat + 20 + 4 * axis, 0);
    }
    set_rot_matrix(mem_r32(G_WORLD) + 76);
    set_trans_matrix(mat);
    rot_trans_pers(v, sxy, p, flag);
    if (mem_r32s(flag) < 0) return;
    const u32 size = (u32)AC3_CLAMP((0x8000 - away) >> 10, 2, 8), sx = mem_r16(sxy), sy = mem_r16(sxy + 2);
    out->near = true;
    for (u32 k = 0; k < 3; ++k) {
        const u32 level = (k + ((u32)(mem_r32s(mem_r32(G_WORLD) + 12) >> 2) & 3u)) << 6, base = sy - (2 * k + 2) * size;
        out->level[k] = hud_rgb(level, (level & 0xC0u) >> 1, 0);
        out->tri[k][0] = dr_pt(sx, sy - (2 * k + 1) * size);
        out->tri[k][1] = dr_pt(sx + size, base);
        out->tri[k][2] = dr_pt(sx - size, base);
    }
}

/* the disc's round edge: four corners of 32 x 32, i 0 to 3 */
static void radar_edge(void)
{
    for (u32 i = 0; i < 4; ++i) {
        const u32 x = mem_r16(K_FRAME_XY + 8 * i), y = mem_r16(K_FRAME_XY + 8 * i + 4), us = K_FRAME_UV + 4 * i;
        u32 uv(u32 corner) { return hud_uv(mem_r8(us + corner), mem_r8(us + 16 + corner)); }
        hud_at(hud_image(0x808080, 0x7F99, 0x36, uv(0), uv(1), uv(2), uv(3)), x, y, x + 32, y + 32);
    }
}

/* 8003D458, 8003C690 */
void radar_draw(void)
{
    const u32 lines = hud_rgb_at(HUD_COLOR), signs = hud_rgb_at(HUD_COLOR + 3);
    const u32 x = mem_r16(K_FRAME_XY), y = mem_r16(K_FRAME_XY + 4);
    const s32 range = mem_r32s(K_RADAR_RANGE), mission = mem_r16s(mem_r32(G_SCENE) + 908);
    Beacon beacon = { false };
    if ((mission == 18 || mission == 37) && mem_r32(mem_r32(G_WORLD) + 8) == 1) radar_beacon(&beacon, K_BEACON);
    const u32 run = gr_pos();
    /* the disc: its edge sets the mask bit outside of it, the ground is
     * drawn where the bit is not set */
    hud_page(0x236);
    hud_area(12, 14, 64, 64);
    hud_mask(0);
    hud_box(0, x, y, 0x40, 0x40);
    radar_edge();
    hud_mask(2);
    radar_ground();
    hud_page(0x236);
    hud_mask(0);
    hud_box(0, x, y, 0x40, 0x40);
    radar_edge();
    hud_mask(2);
    radar_marks_draw();
    if (beacon.arms) for (u32 k = 2; k-- > 0; ) hud_line(0xFF, beacon.arm[k][0], beacon.arm[k][1]);
    hud_mask(0);
    hud_area(0, 0, 320, 240);
    hud_sprite(hud_dim(signs, 1), 0xA, 0xC, range < 16385 ? 24u : range > 0x8000 ? 0u : 12u, 0x2D, 0xC, 0xA, HUD_CLUT);
    hud_sprite(signs, 6, 0xC, 0, 0x37, 0x50, 0x49, 0x7F18);
    hud_line(hud_dim(lines, 1), dr_pt(86, 14), dr_pt(320, 14));
    hud_line(hud_dim(lines, 1), dr_pt(0, 45), dr_pt(5, 45));
    if (beacon.near) for (u32 k = 3; k-- > 0; ) dr_xy3(dr_poly(0x22000000u | beacon.level[k]), beacon.tri[k][0], beacon.tri[k][1], beacon.tri[k][2]);
    hud_put(run);
}

/* 8003EC0C: a place on the map's 128 x 128 window at scroll; false: outside */
static bool map_place(u32 pos, const s32 scroll[2], s32 out[2])
{
    out[0] = AC3_CLAMP((mem_r32s(pos) >> 23) + 128, 0, 255) - scroll[0];
    out[1] = AC3_CLAMP((-mem_r32s(pos + 8) >> 23) + 128, 0, 255) - scroll[1];
    return (u32)out[0] < 128u && (u32)out[1] < 128u;
}

/* 8003E69C, 8003CB90 */
void map_draw(void)
{
    const u32 player = mem_r32(mem_r32(G_SLOTS));
    s32 scroll[2] = { 0, 0 }, at[2];
    map_place(player + 8, scroll, at);
    for (u32 i = 0; i < 2; ++i) scroll[i] = at[i] < 64 ? 0 : at[i] >= 193 ? 128 : at[i] - 64;
    const u32 half_x = (u32)scroll[0] >> 1, half_y = (u32)scroll[1] >> 1;
    void tile(u32 k) {
        const u32 x = mem_r8(K_MAP_SHAPES + k), y = mem_r8(K_MAP_SHAPES + 8 + k), w = mem_r8(K_MAP_SHAPES + 16 + k), h = mem_r8(K_MAP_SHAPES + 24 + k);
        const u32 u = mem_r8(K_MAP_TILES + k) + half_x, v = mem_r8(K_MAP_TILES + 8 + k) + half_y;
        const u32 tw = mem_r8(K_MAP_TILES + 16 + k), th = mem_r8(K_MAP_TILES + 24 + k);
        hud_at(hud_image(0x838383, 0x5714, 5, hud_uv(u, v), hud_uv(u + tw, v), hud_uv(u, v + th), hud_uv(u + tw, v + th)), x, y, x + w, y + h);
    }
    bool shown(u32 k, bool wanted) {
        const u32 flags = mem_r32(G_SLOT_FLAGS + 4 * k);
        return ((flags & 0x100u) != 0) == wanted && (mem_r16(slot(k)) & 0x4000u) && (flags & 1u) && (flags & 0x2000u) && map_place(slot(k) + 8, scroll, at);
    }
    const u32 run = gr_pos();
    /* the window's round corners cut out by the mask bit, as the radar's */
    hud_mask(0);
    for (u32 k = 4; k-- > 0; ) hud_box(0, mem_r8(K_MAP_SHAPES + 0x20 + k), mem_r8(K_MAP_SHAPES + 0x24 + k), 16, 16);
    for (u32 k = 4; k-- > 0; ) {
        const u32 x = mem_r8(K_MAP_SHAPES + 0x20 + k), y = mem_r8(K_MAP_SHAPES + 0x24 + k);
        const u32 l = (k & 1) ? 0x7F : 0x70, r = (k & 1) ? 0x6F : 0x80, t = (k & 2) ? 0x46 : 0x37, b = (k & 2) ? 0x36 : 0x47;
        hud_at(hud_image(0x838383, 0x7F99, 0x36, hud_uv(l, t), hud_uv(r, t), hud_uv(l, b), hud_uv(r, b)), x, y, x + 16, y + 16);
    }
    hud_mask(2);
    for (u32 k = 7; k-- > 3; ) tile(k);
    hud_mask(0);
    for (u32 k = 3; k-- > 0; ) tile(k);
    /* its frame: corners, then ticks and edges */
    static const u8 corner[4][6] = {
        { 0x88, 0x58, 0x80, 0x58, 0x80, 0x60 }, { 0xB8, 0x58, 0xC0, 0x58, 0xC0, 0x60 },
        { 0x88, 0x98, 0x80, 0x98, 0x80, 0x90 }, { 0xB8, 0x98, 0xC0, 0x98, 0xC0, 0x90 },
    };
    static const u8 tick[10][4] = {
        { 0x9C, 0x58, 0xA4, 0x58 }, { 0x9C, 0x78, 0xA4, 0x78 }, { 0x9C, 0x98, 0xA4, 0x98 }, { 0x80, 0x78, 0x84, 0x78 }, { 0xBC, 0x78, 0xC0, 0x78 },
        { 0x80, 0x74, 0x80, 0x7C }, { 0xA0, 0x74, 0xA0, 0x7C }, { 0xC0, 0x74, 0xC0, 0x7C }, { 0xA0, 0x58, 0xA0, 0x5C }, { 0xA0, 0x98, 0xA0, 0x94 },
    };
    for (u32 k = 4; k-- > 0; ) hud_line2(0x00FF00, dr_pt(corner[k][0], corner[k][1]), dr_pt(corner[k][2], corner[k][3]), dr_pt(corner[k][4], corner[k][5]));
    for (u32 k = 10; k-- > 0; ) hud_line(0x00FF00, dr_pt(tick[k][0], tick[k][1]), dr_pt(tick[k][2], tick[k][3]));
    hud_page(0x236);
    for (u32 k = 4; k-- > 0; )
        hud_sprite(0x008300, mem_r16(K_MAP_SHAPES + 0x28 + 2 * k), mem_r16(K_MAP_SHAPES + 0x30 + 2 * k), mem_r8(K_MAP_SHAPES + 0x38 + k), 0x67, 12, 7, HUD_CLUT);
    /* the player's field of view */
    map_place(player + 8, scroll, at);
    const u32 ax = (u32)at[0] + 96u, ay = (u32)at[1] + 56u;
    u32 rim(u32 a) {
        a &= 0x3FFFu;
        return dr_pt(ax + (u32)(mem_r16s(G_SIN_COS + 2 * a) >> 10), ay + (u32)(mem_r16s(G_SIN_COS + 0x2000 + 2 * a) >> 10));
    }
    for (u32 k = 2; k-- > 0; ) {
        const u32 a = (u32)(0x1AAC - mem_r16s(player + 26)) + 1364u * k;
        hud_quad(0x102010, rim(a), dr_pt(ax, ay), rim(a + 682u), rim(a + 1364u));
    }
    hud_page(0x236);
    for (u32 k = 64; k-- > 2; )
        if (shown(k, false)) {
            const u32 flags = mem_r32(slot(k));
            hud_box(flags & 0x40u ? 0xFF0000 : flags & 0x100u ? 0x00FFFF : 0x404040, (u32)at[0] + 96u, (u32)at[1] + 56u, 2, 2);
        }
    for (u32 k = 64; k-- > 2; )                /* (the mission's targets, solid) */
        if (shown(k, true)) dr_rect(0x604040FFu, dr_pt((u32)at[0] + 95u, (u32)at[1] + 55u), 0x00020002u);
    hud_page(0x236);
    if (mem_r32(mem_r32(G_WORLD) + 12) & 8u)
        hud_sprite(0x838383, ax - 4, ay - 4, (((0x4200u - (mem_r16(player + 26) & 0x3FFFu)) >> 7) & 0x78u) - 0x80u, 59, 8, 9, HUD_CLUT);
    hud_put(run);
}
