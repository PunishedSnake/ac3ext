/*
 * ports/exe_b/hud_radar.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_b/hud_radar.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_RADAR_BLOCKS (0x800BCFA8u)

#define K_RADAR_PRIMS (0x800BCFACu)

#define K_RADAR_CENTER (0x800BCFB0u)

#define K_RADAR_RANGE (0x800C6D7Cu)

#define K_HUD_COLOR (0x800C6D68u)

#define K_MARKS (0x800C6A60u)

#define K_MISSILE_MARKS (0x800C68E0u)

#define K_BEACON (0x80023DECu)

#define K_BEACON_ARMS (0x800BCC68u)

#define K_MAP_TILES (0x800BCC70u)

static void link_area(u32 ot, u32 p)
{
    mem_w32(p, mem_r32(ot) | 0x02000000u);
    mem_w32(ot, p & 0x00FFFFFFu);
}

static void link_chain(u32 ot, u32 first, u32 last)
{
    mem_w32(last, (mem_r32(last) & 0xFF000000u) | (mem_r32(ot) & 0x00FFFFFFu));
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (first & 0x00FFFFFFu));
}

/* 8003C650 */
u32 radar_begin(void)
{
    
    const u32 blocks = mem_r32(K_RADAR_BLOCKS);
    const u32 buffer = mem_r32(mem_r32(G_SCENE) + 4);
    mem_w32(blocks + 20, 0);
    mem_w32(blocks + 16, 0);
    mem_w32(blocks + 12, 0);
    mem_w32(blocks + 8, 0);
    mem_w32(blocks + 24, 0);
    const u32 block = mem_r32(blocks + 4 * buffer);
    mem_w32(K_RADAR_PRIMS, block);
    return block;
}

/* 8003D458 */
void radar_frame_draw(void)
{
    
    u32 t = mem_r32(K_RADAR_PRIMS) + 16 * mem_r32(mem_r32(K_RADAR_BLOCKS) + 16) + 2328;
    mem_w8(t + 4, mem_r8(K_HUD_COLOR) >> 1);
    mem_w8(t + 5, mem_r8(K_HUD_COLOR + 1) >> 1);
    mem_w16(t + 8, 0);
    mem_w16(t + 10, 45);
    mem_w16(t + 14, 45);
    mem_w8(t + 6, mem_r8(K_HUD_COLOR + 2) >> 1);
    mem_w16(t + 12, 5);
    u32 blocks = mem_r32(K_RADAR_BLOCKS);
    mem_w32(blocks + 16, mem_r32(blocks + 16) + 1);
    t += 16;
    mem_w8(t + 4, mem_r8(K_HUD_COLOR) >> 1);
    mem_w8(t + 5, mem_r8(K_HUD_COLOR + 1) >> 1);
    mem_w16(t + 8, 86);
    mem_w8(t + 6, mem_r8(K_HUD_COLOR + 2) >> 1);
    blocks = mem_r32(K_RADAR_BLOCKS);
    mem_w16(t + 10, 14);
    mem_w16(t + 12, 320);
    mem_w16(t + 14, 14);
    mem_w32(blocks + 16, mem_r32(blocks + 16) + 1);
    const u32 label = mem_r32(K_RADAR_PRIMS) + 3084;
    mem_w8(label + 4, mem_r8(K_HUD_COLOR + 3));
    mem_w8(label + 5, mem_r8(K_HUD_COLOR + 4));
    mem_w8(label + 6, mem_r8(K_HUD_COLOR + 5));
    const u32 scale = mem_r32(K_RADAR_PRIMS) + 3104;
    mem_w8(scale + 4, mem_r8(K_HUD_COLOR + 3) >> 1);
    mem_w8(scale + 5, mem_r8(K_HUD_COLOR + 4) >> 1);
    mem_w8(scale + 6, mem_r8(K_HUD_COLOR + 5) >> 1);
    const s32 range = mem_r32s(K_RADAR_RANGE);
    mem_w8(scale + 12, range < 16385 ? 24u : range > 0x8000 ? 0u : 12u);
}

/* 8003D5C0 */
void radar_ground_draw(void)
{
    
    GUEST_FRAME(f, 8);
    const u32 c = mem_r32(K_RADAR_CENTER);
    const s32 range = mem_r32s(K_RADAR_RANGE);
    const s32 cx = mem_r32s(c), cz = mem_r32s(c + 4);
    s32 x0 = ((cx - range) >> 12) << 12;
    s32 x1 = (((cx + range) >> 12) << 12) + 4096;
    s32 z0 = (((cz + range) >> 12) << 12) + 4096;
    s32 z1 = ((cz - range) >> 12) << 12;
    if (x0 > 0x3FFFF) x0 = 0x3FFFF;
    if (x0 < -262144) x0 = -262144;
    if (x1 > 0x3FFFF) x1 = 0x3FFFF;
    if (x1 < -262144) x1 = -262144;
    if (z0 > 0x40000) z0 = 0x40000;
    if (!(z0 > -262144)) z0 = -262143;
    if (z1 > 0x40000) z1 = 0x40000;
    if (!(z1 > -262144)) z1 = -262143;
    const s32 cs = mem_r32s(c + 12), sn = mem_r32s(c + 8);
    const s32 dx0 = x0 - cx, dx1 = x1 - cx, dz0 = cz - z0, dz1 = cz - z1;
    u32 sx(s32 dx, s32 dz) { return wrap_div(32 * ((dx * cs + dz * sn) >> 12), range).lo; }
    u32 sy(s32 dx, s32 dz) { return wrap_div(32 * ((-dx * sn + dz * cs) >> 12), range).lo; }
    const s32 ax = sx(dx0, dz0), ay = sy(dx0, dz0);
    const s32 bx = sx(dx1, dz0), by = sy(dx1, dz0);
    const s32 ex = sx(dx0, dz1), ey = sy(dx0, dz1);
    const s32 fx = sx(dx1, dz1), fy = sy(dx1, dz1);
    const u32 q = mem_r32(K_RADAR_PRIMS) + 2724;
    mem_w16(q + 8, ((u32)(ax + 44)));
    mem_w16(q + 10, ((u32)(ay + 46)));
    mem_w16(q + 16, ((u32)(bx + 44)));
    mem_w16(q + 18, ((u32)(by + 46)));
    mem_w16(q + 24, ((u32)(ex + 44)));
    mem_w16(q + 26, ((u32)(ey + 46)));
    mem_w16(q + 32, ((u32)(fx + 44)));
    mem_w16(q + 34, ((u32)(fy + 46)));
    const u32 u0 = ((u32)(((dx0 + mem_r32s(c)) >> 12) + 64));
    mem_w8(q + 28, u0);
    mem_w8(q + 12, u0);
    const u32 u1 = ((u32)(((dx1 + mem_r32s(mem_r32(K_RADAR_CENTER))) >> 12) + 64));
    mem_w8(q + 36, u1);
    mem_w8(q + 20, u1);
    const u32 v0 = ((u32)(((dz0 - mem_r32s(mem_r32(K_RADAR_CENTER) + 4)) >> 12) + 64));
    mem_w8(q + 21, v0);
    mem_w8(q + 13, v0);
    const u32 v1 = ((u32)(((dz1 - mem_r32s(mem_r32(K_RADAR_CENTER) + 4)) >> 12) + 64));
    mem_w8(q + 37, v1);
    mem_w8(q + 29, v1);
}

/* 8003D9C8 */
void radar_marks_place(void)
{
    
    GUEST_FRAME(f, 24);
    radar_marks();
    if (mem_r32s(K_RADAR_RANGE) <= 0x8000) radar_missile_marks();
}

/* 8003DFF8 */
u32 radar_mark_draw(u32 mark)
{
    
    const u32 flags = mem_r8(mark);
    if (!(flags & 1u)) return 0;
    const u32 p = mem_r32(K_RADAR_PRIMS) + 20 * mem_r32(mem_r32(K_RADAR_BLOCKS) + 8) + 24;
    mem_w16(p + 14, 32664);
    void dot(u32 size) {
        mem_w8(p + 12, 98);
        mem_w8(p + 13, 6);
        mem_w16(p + 16, size);
        mem_w16(p + 18, size);
    }
    if (flags & 8u) {
        dot(mem_r8(mark + 2) == 1 ? 3u : 2u);
    } else {
        const u32 kind = mem_r8(mark + 1);
        if (kind == 0) {
            const u32 band = mem_r8(mark + 5), heading = mem_r8(mark + 4);
            if (band == 0) {
                mem_w8(p + 13, 51);
                mem_w16(p + 16, 4);
                mem_w16(p + 18, 4);
                mem_w8(p + 12, 4 * heading + 62);
            } else if (band == 1) {
                mem_w8(p + 13, 11);
                mem_w16(p + 16, 6);
                mem_w16(p + 18, 6);
                mem_w8(p + 12, 6 * heading);
            } else if (band == 2) {
                mem_w8(p + 13, 17);
                mem_w16(p + 16, 8);
                mem_w16(p + 18, 8);
                mem_w8(p + 12, 8 * heading);
            }
        } else if (kind == 1) {
            dot(mem_r8(mark + 5) + 2u);
        } else if (kind == 2) {
            dot(1);
        }
    }
    u32 level = (mem_r8(mark) & 0x10u) ? mem_r8(mark + 3) : 131u;
    if ((mem_r8(mark) & 4u) && (mem_r32(mem_r32(G_WORLD) + 12) & 2u)) level >>= 3;
    switch (mem_r8(mark + 2)) {
    case 0: pkt_rgb(p, level >> 1, level >> 1, level >> 1); break;
    case 1: pkt_rgb(p, level, 0, 0); break;
    case 2: pkt_rgb(p, 0, 0, level); break;
    case 3: pkt_rgb(p, level, level, 0); break;
    default: break;
    }
    const s32 half_h = mem_r16s(p + 18) >> 1;
    mem_w16(p + 8, mem_r8(mark + 6) - ((u32)(mem_r16s(p + 16) >> 1)));
    const u32 blocks = mem_r32(K_RADAR_BLOCKS);
    mem_w16(p + 10, mem_r8(mark + 7) - ((u32)(half_h)));
    mem_w32(blocks + 8, mem_r32(blocks + 8) + 1);
    return 0;
}

/* 8003E274 */
u32 radar_beacon_draw(u32 beacon)
{
    
    GUEST_FRAME(f, 0x58);
    const u32 c = mem_r32(K_RADAR_CENTER);
    const s32 dx = (mem_r32s(beacon) >> 12) - mem_r32s(c);
    const s32 dz = mem_r32s(c + 4) - (mem_r32s(beacon + 8) >> 12);
    const s32 ax = dx < 0 ? mem_r32s(c) - (mem_r32s(beacon) >> 12) : dx;
    const s32 az = dz < 0 ? (mem_r32s(beacon + 8) >> 12) - mem_r32s(c + 4) : dz;
    s32 d;
    if (ax >= 0x4000 || az >= 0x4000) d = 16 * square_root0((dx >> 4) * (dx >> 4) + (dz >> 4) * (dz >> 4));
    else d = square_root0(dx * dx + dz * dz);
    const s32 range = mem_r32s(K_RADAR_RANGE);
    if (range < d) return 0;
    const u32 c1 = mem_r32(K_RADAR_CENTER);
    const s32 cs = mem_r32s(c1 + 12), sn = mem_r32s(c1 + 8);
    const s32 px = wrap_div(32 * ((dx * cs + dz * sn) >> 12), range).lo;
    const s32 py = wrap_div(32 * ((-dx * sn + dz * cs) >> 12), range).lo;
    if (((u32)(px + 31)) >= 0x3Fu) return 0;
    if (((u32)(py + 31)) >= 0x3Fu) return 0;
    const u32 x = ((u32)(px + 44)), y = ((u32)(py + 46));
    for (u32 i = 0; i < 2; ++i) {
        const u32 arm = mem_r16(K_BEACON_ARMS + 2 * i);
        const u32 shift = mem_r8(K_BEACON_ARMS + 4 + i) & 31u;
        const u32 line = mem_r32(K_RADAR_PRIMS) + 3156 + 16 * i;
        const u32 heading = mem_r16(mem_r32(K_RADAR_CENTER) + 16);
        mem_w8(line + 5, 0);
        mem_w8(line + 6, 0);
        mem_w16(line + 8, x);
        mem_w16(line + 10, y);
        const u32 a = (arm + heading - mem_r16(beacon + 18)) & 0x3FFFu;
        const s32 sa = mem_r16s(G_SIN_COS + 2 * a);
        mem_w8(line + 4, 0xFF);
        mem_w16(line + 14, y + ((u32)(mem_r16s(G_SIN_COS + 0x2000 + 2 * a) >> shift)));
        mem_w16(line + 12, x + ((u32)(sa >> shift)));
    }
    mem_w32(mem_r32(K_RADAR_BLOCKS) + 24, 1);
    const u32 w = mem_r32(G_WORLD);
    const s32 away = vec_distance(beacon, mem_r32(w + 40) + 4);
    if (away > 0x7FFF) return 0;
    const u32 mat = FRAME_AT(f, 0x10), v = FRAME_AT(f, 0x30), sxy = FRAME_AT(f, 0x38), p = FRAME_AT(f, 0x40), flag = FRAME_AT(f, 0x44);
    mem_w16(v, ((u32)((mem_r32s(beacon) - mem_r32s(mem_r32(mem_r32(G_WORLD) + 40) + 4)) >> 12)));
    mem_w16(v + 2, ((u32)((mem_r32s(beacon + 4) - mem_r32s(mem_r32(mem_r32(G_WORLD) + 40) + 8)) >> 12)));
    const s32 bz = mem_r32s(beacon + 8), vz = mem_r32s(mem_r32(mem_r32(G_WORLD) + 40) + 12);
    mem_w32(mat + 28, 0);
    mem_w32(mat + 24, 0);
    mem_w32(mat + 20, 0);
    mem_w16(v + 4, ((u32)((bz - vz) >> 12)));
    set_rot_matrix(mem_r32(G_WORLD) + 76);
    set_trans_matrix(mat);
    rot_trans_pers(v, sxy, p, flag);
    if (mem_r32s(flag) < 0) return 0;
    s32 size = (0x8000 - away) >> 10;
    if (size >= 9) size = 8;
    else if (size < 2) size = 2;
    for (u32 k = 0; k < 3; ++k) {
        const u32 t = mem_r32(K_RADAR_PRIMS) + 3188 + 20 * k;
        const u32 tick = ((u32)(mem_r32s(mem_r32(G_WORLD) + 12) >> 2));
        mem_w8(t + 6, 0);
        const u32 level = (k + (tick & 3u)) << 6;
        mem_w8(t + 4, level);
        mem_w8(t + 5, (level & 0xC0u) >> 1);
        mem_w16(t + 8, mem_r16(sxy));
        mem_w16(t + 10, mem_r16(sxy + 2) - (2 * k + 1) * ((u32)(size)));
        mem_w16(t + 12, mem_r16(sxy) + ((u32)(size)));
        mem_w16(t + 16, mem_r16(sxy) - ((u32)(size)));
        const u32 base_y = mem_r16(sxy + 2) - (2 * k + 2) * ((u32)(size));
        mem_w16(t + 18, base_y);
        mem_w16(t + 14, base_y);
    }
    const u32 blocks = mem_r32(K_RADAR_BLOCKS);
    mem_w32(blocks + 24, mem_r32(blocks + 24) | 2u);
    return 0;
}

/* 8003DE5C */
void radar_marks_draw(void)
{
    
    GUEST_FRAME(f, 0x38);
    for (u32 k = 2; k < 64; ++k)
        if ((mem_r16(G_SLOT_FLAGS + 4 * k) & 0x2000u) && !mem_r8(K_MARKS + 12 * k + 2)) radar_mark_draw(K_MARKS + 12 * k);
    for (u32 k = 2; k < 64; ++k)
        if ((mem_r16(G_SLOT_FLAGS + 4 * k) & 0x2000u) && mem_r8(K_MARKS + 12 * k + 2)) radar_mark_draw(K_MARKS + 12 * k);
    if (mem_r32s(K_RADAR_RANGE) <= 0x8000)
        for (u32 k = 0; k < 32; ++k) radar_mark_draw(K_MISSILE_MARKS + 12 * k);
    const s32 mission = mem_r16s(mem_r32(G_SCENE) + 908);
    if ((mission == 18 || mission == 37) && mem_r32(mem_r32(G_WORLD) + 8) == 1) {
        const u32 beacon = FRAME_AT(f, 0x10);
        for (u32 k = 0; k < 24; k += 4) mem_w32(beacon + k, mem_r32(K_BEACON + k));
        radar_beacon_draw(beacon);
    }
}

/* 8003C690 */
void radar_link(void)
{
    
    const u32 ot = mem_r32(mem_r32(G_WORLD) + 16);
    if (mem_r32(mem_r32(K_RADAR_BLOCKS) + 24) & 2u)
        for (u32 k = 0; k < 3; ++k) ot_link(ot, mem_r32(K_RADAR_PRIMS) + 3188 + 20 * k);
    const u32 blocks = mem_r32(K_RADAR_BLOCKS);
    for (s32 k = 0; k < mem_r32s(blocks + 16); ++k) ot_link(ot, mem_r32(K_RADAR_PRIMS) + 2328 + 16 * ((u32)(k)));
    const u32 b = mem_r32(K_RADAR_PRIMS);
    ot_link(ot, b + 3084);
    ot_link(ot, b + 3104);
    ot_link(ot, b + 12);
    link_area(ot, b + 2696);
    if (mem_r32(mem_r32(K_RADAR_BLOCKS) + 24) & 1u)
        for (u32 k = 0; k < 2; ++k) ot_link(ot, mem_r32(K_RADAR_PRIMS) + 3156 + 16 * k);
    const u32 blocks1 = mem_r32(K_RADAR_BLOCKS);
    for (s32 k = 0; k < mem_r32s(blocks1 + 20); ++k) ot_link(ot, mem_r32(K_RADAR_PRIMS) + 2456 + 24 * ((u32)(k)));
    const u32 blocks2 = mem_r32(K_RADAR_BLOCKS);
    for (s32 k = 0; k < mem_r32s(blocks2 + 8); ++k) ot_link(ot, mem_r32(K_RADAR_PRIMS) + 24 + 20 * ((u32)(k)));
    link_area(ot, mem_r32(K_RADAR_PRIMS) + 2684);
    const u32 b1 = mem_r32(K_RADAR_PRIMS);
    link_chain(ot, b1 + 2924, b1 + 3044);
    ot_link(ot, b1 + 3140);
    link_area(ot, b1 + 2672);
    const u32 b2 = mem_r32(K_RADAR_PRIMS);
    ot_link(ot, b2 + 2708);
    ot_link(ot, b2 + 2724);
    link_area(ot, b2 + 2660);
    const u32 b3 = mem_r32(K_RADAR_PRIMS);
    link_chain(ot, b3 + 2764, b3 + 2884);
    ot_link(ot, b3 + 3124);
    link_area(ot, b3 + 2648);
    const u32 b4 = mem_r32(K_RADAR_PRIMS);
    ot_link(ot, b4);
    ot_link(ot, b4 + 2716);
}

/* 8003EC0C */
s32 map_place(u32 pos, u32 out, u32 scroll)
{
    
    s32 x = (mem_r32s(pos) >> 23) + 128;
    s32 y = (-mem_r32s(pos + 8) >> 23) + 128;
    if (x >= 256) x = 255;
    if (x < 0) x = 0;
    if (y >= 256) y = 255;
    if (y < 0) y = 0;
    mem_w16(out, ((u32)(x)) - mem_r16(scroll));
    const s32 sx = mem_r16s(out);
    const s32 sy = ((s16)(((u32)(y)) - mem_r16(scroll + 2)));
    mem_w16(out + 2, ((u32)(sy)));
    if (sx < 0 || sy < 0) return -1;
    if (sx >= 128) return -1;
    return sy < 128 ? 0 : -1;
}

/* 8003E69C */
void map_draw(void)
{
    
    GUEST_FRAME(f, 0x40);
    const u32 place = FRAME_AT(f, 0x10), scroll = FRAME_AT(f, 0x18);
    const u32 player = mem_r32(mem_r32(G_SLOTS));
    s32 cell_x = (mem_r32s(player + 8) >> 23) + 128;
    s32 cell_y = (-mem_r32s(player + 16) >> 23) + 128;
    if (cell_x >= 256) cell_x = 255;
    if (cell_x < 0) cell_x = 0;
    if (cell_y >= 256) cell_y = 255;
    if (cell_y < 0) cell_y = 0;
    mem_w16(scroll, cell_x < 64 ? 0u : cell_x >= 193 ? 128u : ((u32)(cell_x - 64)));
    mem_w16(scroll + 2, cell_y < 64 ? 0u : cell_y >= 193 ? 128u : ((u32)(cell_y - 64)));
    const u32 half_x = ((u32)(mem_r16s(scroll) + ((s32)(mem_r16(scroll) >> 15)))) >> 1;
    const u32 half_y = ((u32)(mem_r16s(scroll + 2) + ((s32)(mem_r16(scroll + 2) >> 15)))) >> 1;
    for (u32 k = 0; k < 7; ++k) {
        const u32 q = mem_r32(K_RADAR_PRIMS) + 3284 + 40 * k;
        const u32 u = mem_r8(K_MAP_TILES + k), v = mem_r8(K_MAP_TILES + 8 + k);
        const u32 w = mem_r8(K_MAP_TILES + 16 + k), h = mem_r8(K_MAP_TILES + 24 + k);
        mem_w8(q + 12, u + half_x);
        mem_w8(q + 13, v + half_y);
        mem_w8(q + 20, w + u + half_x);
        mem_w8(q + 21, v + half_y);
        mem_w8(q + 28, u + half_x);
        mem_w8(q + 29, h + v + half_y);
        mem_w8(q + 36, w + u + half_x);
        mem_w8(q + 37, h + v + half_y);
    }
    const u32 arrow = mem_r32(K_RADAR_PRIMS) + 4092;
    map_place(player + 8, place, scroll);
    const u32 ax = mem_r16(place) + 96u, ay = mem_r16(place + 2) + 56u;
    mem_w16(arrow + 8, mem_r16(place) + 92u);
    mem_w16(arrow + 10, mem_r16(place + 2) + 52u);
    mem_w8(arrow + 13, 59);
    mem_w8(arrow + 12, (((0x4200u - (mem_r16(player + 26) & 0x3FFFu)) >> 7) & 0x78u) - 0x80u);
    u32 a = ((u32)(0x1AAC - mem_r16s(player + 26))) & 0x3FFFu;
    u32 sn(u32 i) { return ((u32)(mem_r16s(G_SIN_COS + 2 * i) >> 10)); }
    u32 cs(u32 i) { return ((u32)(mem_r16s(G_SIN_COS + 0x2000 + 2 * i) >> 10)); }
    for (u32 k = 0; k < 2; ++k) {
        const u32 q = mem_r32(K_RADAR_PRIMS) + 4044 + 24 * k;
        const u32 a0 = a & 0x3FFFu;
        const u32 a1 = (a + 682u) & 0x3FFFu;
        a = (a1 + 682u) & 0x3FFFu;
        mem_w16(q + 12, ax);
        mem_w16(q + 14, ay);
        mem_w16(q + 10, ay + cs(a0));
        mem_w16(q + 8, ax + sn(a0));
        mem_w16(q + 18, ay + cs(a1));
        mem_w16(q + 16, ax + sn(a1));
        mem_w16(q + 20, ax + sn(a));
        mem_w16(q + 22, ay + cs(a));
    }
    u32 t = mem_r32(K_RADAR_PRIMS) + 16 * mem_r32(mem_r32(K_RADAR_BLOCKS) + 12) + 1304;
    bool shown(u32 k) {
        const u32 sf = mem_r32(G_SLOT_FLAGS + 4 * k);
        return (mem_r16(slot(k)) & 0x4000u) && (sf & 1u) && (sf & 0x2000u);
    }
    for (u32 k = 2; k < 64; ++k) {
        const u32 e = slot(k);
        if (!(mem_r32(G_SLOT_FLAGS + 4 * k) & 0x100u) || !shown(k)) continue;
        if (map_place(e + 8, place, scroll) < 0) continue;
        mem_w16(t + 8, mem_r16(place) + 96u);
        pkt_rgb(t, 0xFF, 0x40, 0x40);
        mem_w16(t + 12, 2);
        mem_w16(t + 14, 2);
        mem_w8(t + 7, mem_r8(t + 7) & 0xFDu);
        const u32 blocks = mem_r32(K_RADAR_BLOCKS);
        mem_w16(t + 10, mem_r16(place + 2) + 56u);
        mem_w16(t + 8, mem_r16(t + 8) - 1u);
        mem_w16(t + 10, mem_r16(place + 2) + 56u - 1u);
        mem_w32(blocks + 12, mem_r32(blocks + 12) + 1);
        t += 16;
    }
    for (u32 k = 2; k < 64; ++k) {
        const u32 e = slot(k);
        if ((mem_r32(G_SLOT_FLAGS + 4 * k) & 0x100u) || !shown(k)) continue;
        if (map_place(e + 8, place, scroll) < 0) continue;
        mem_w16(t + 8, mem_r16(place) + 96u);
        mem_w16(t + 10, mem_r16(place + 2) + 56u);
        const u32 ef = mem_r32(e);
        if (ef & 0x40u) pkt_rgb(t, 0, 0, 0xFF);
        else if (ef & 0x100u) pkt_rgb(t, 0xFF, 0xFF, 0);
        else pkt_rgb(t, 0x40, 0x40, 0x40);
        mem_w16(t + 12, 2);
        mem_w16(t + 14, 2);
        mem_w8(t + 7, mem_r8(t + 7) | 2u);
        const u32 blocks = mem_r32(K_RADAR_BLOCKS);
        mem_w32(blocks + 12, mem_r32(blocks + 12) + 1);
        t += 16;
    }
}

/* 8003CB90 */
void map_link(void)
{
    
    const u32 ot = mem_r32(mem_r32(G_WORLD) + 16);
    if (mem_r32(mem_r32(G_WORLD) + 12) & 8u) ot_link(ot, mem_r32(K_RADAR_PRIMS) + 4092);
    const u32 b = mem_r32(K_RADAR_PRIMS);
    const u32 blocks = mem_r32(K_RADAR_BLOCKS);
    ot_link(ot, b + 4216);
    for (s32 k = 0; k < mem_r32s(blocks + 12); ++k) ot_link(ot, b + 1304 + 16 * ((u32)(k)));
    const u32 b1 = mem_r32(K_RADAR_PRIMS);
    ot_link(ot, b1 + 4208);
    for (u32 k = 0; k < 2; ++k) ot_link(ot, b1 + 4044 + 24 * k);
    const u32 b2 = mem_r32(K_RADAR_PRIMS);
    for (u32 k = 0; k < 4; ++k) ot_link(ot, b2 + 4112 + 20 * k);
    const u32 b3 = mem_r32(K_RADAR_PRIMS);
    ot_link(ot, b3 + 4200);
    for (u32 k = 0; k < 10; ++k) ot_link(ot, b3 + 3884 + 16 * k);
    const u32 b4 = mem_r32(K_RADAR_PRIMS);
    for (u32 k = 0; k < 4; ++k) ot_link(ot, b4 + 3788 + 24 * k);
    const u32 b5 = mem_r32(K_RADAR_PRIMS);
    for (u32 k = 0; k < 3; ++k) ot_link(ot, b5 + 3284 + 40 * k);
    link_area(ot, mem_r32(K_RADAR_PRIMS) + 3272);
    const u32 b6 = mem_r32(K_RADAR_PRIMS);
    for (u32 k = 3; k < 7; ++k) ot_link(ot, b6 + 3284 + 40 * k);
    link_area(ot, mem_r32(K_RADAR_PRIMS) + 3260);
    const u32 b7 = mem_r32(K_RADAR_PRIMS);
    for (u32 k = 0; k < 4; ++k) ot_link(ot, b7 + 3564 + 40 * k);
    const u32 b8 = mem_r32(K_RADAR_PRIMS);
    for (u32 k = 0; k < 4; ++k) ot_link(ot, b8 + 3724 + 16 * k);
    link_area(ot, mem_r32(K_RADAR_PRIMS) + 3248);
}
