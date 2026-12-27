/*
 * mission_init.c - translated from upstream AC3-decomp engine/sim/game/mission_init.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/planes.h"
#include "logic/skins.h"
#include "logic/extra_units.h"
#include "logic/seat.h"
#include "logic/tls.h"
#include "logic/port.h"
#include "logic/vapour.h"
#include "logic/dogfight.h"
#include "logic/flares.h"
#include "logic/map_editor.h"
#include "logic/own_mission.h"
#include "logic/tile_sets.h"

#define K_DISPLAY (0x800BCE48u)

#define K_MSN_FILE (0x800BCF50u)

#define K_MG (0x800BCE98u)

#define K_RADAR_BLIPS (0x800C67A0u)

#define K_PLAYER_BLOCKS (0x800BD088u)

#define K_CAM_STATE (0x800BD098u)

#define K_HEAP_TOP (0x801FB700u)

/* 800A7718 */
u32 rot_matrix_yxz_fast(u32 ang, u32 out)
{
    
    const u32 kTable = 0x800B7104u;
    void sc(s32 a, s32* s, s32* c) {
        const u32 e = mem_r32(kTable + 4 * (((u32)(a < 0 ? -a : a)) & 0xFFFu));
        const s32 v = ((s16)(e));
        *s = a < 0 ? -v : v;
        *c = ((s32)(e)) >> 16;
    }
    s32 sx, cx, sy, cy, sz, cz;
    sc(mem_r16s(ang), &sx, &cx);
    sc(mem_r16s(ang + 2), &sy, &cy);
    sc(mem_r16s(ang + 4), &sz, &cz);
    s32 mul12(s32 a, s32 b) { return wrap_mul(a, b) >> 12; }
    mem_w16(out + 0xA, ((u32)(-sx)));
    mem_w16(out + 4, ((u32)(mul12(sy, cx))));
    mem_w16(out + 0x10, ((u32)(mul12(cy, cx))));
    mem_w16(out + 6, ((u32)(mul12(sz, cx))));
    mem_w16(out + 8, ((u32)(mul12(cz, cx))));
    const s32 sysx = mul12(sy, sx), cysx = mul12(cy, sx);
    mem_w16(out + 0, ((u32)(mul12(cy, cz) + mul12(sysx, sz))));
    mem_w16(out + 2, ((u32)(-mul12(cy, sz) + mul12(sysx, cz))));
    mem_w16(out + 0xE, ((u32)(mul12(sy, sz) + mul12(cysx, cz))));
    mem_w16(out + 0xC, ((u32)(-mul12(sy, cz) + mul12(cysx, sz))));
    return out;
}

/* 800A6E78 */
u32 apply_matrix_sv(u32 mat, u32 v, u32 out)
{
    
    geom_rot_at(mat);
    v3_put(out, v3_short(in_view(v3_at(v))));
    return out;
}

/* 800A7138 */
void set_geom_screen(s32 h)
{
    
    geom.h = h;
}

/* 80027538 */
u32 heap_set(u32 at)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 sc = mem_r32(G_SCENE);
    const u32 base = mem_r32(sc + 24);
    mem_w32(sc + 28, at);
    if (at < base) return 0;
    return at;
}

/* 80027584 */
u32 heap_free(void)
{
    
    return K_HEAP_TOP - mem_r32(mem_r32(G_SCENE) + 28);
}

/* The light on everything, from the sky's record (also when the Mission Builder changes that). */
void sky_light_setup(void)
{
    GUEST_FRAME(f, 0x30);
    const u32 s3 = mem_r32(G_WORLD);
    const u32 z = FRAME_AT(f, 0x18), ang = FRAME_AT(f, 0x20), mat = FRAME_AT(f, 0x28);
    mem_w16(z, 0);
    mem_w16(z + 2, 0);
    mem_w16(z + 4, 0x1000);
    const u32 md = mem_r32(s3 + 580);
    mem_w16(s3 + 0x8C, mem_r16(md + 0x40));
    mem_w16(s3 + 0x92, mem_r16(md + 0x42));
    mem_w16(s3 + 0x98, mem_r16(md + 0x44));
    mem_w16(s3 + 0x8E, mem_r16(md + 0x50));
    mem_w16(s3 + 0x94, mem_r16(md + 0x52));
    mem_w16(s3 + 0x90, 0);
    mem_w16(s3 + 0x96, 0);
    mem_w16(s3 + 0x9C, 0);
    mem_w16(s3 + 0x9A, mem_r16(md + 0x54));
    for (u32 k = 0; k < 18; k += 2) mem_w16(s3 + 0x6C + k, 0);
    mem_w32(s3 + 0xAC, ((u32)(mem_r16s(md + 0x46))));
    mem_w32(s3 + 0xB0, ((u32)(mem_r16s(md + 0x48))));
    mem_w32(s3 + 0xB4, ((u32)(mem_r16s(md + 0x4A))));
    mem_w16(ang, mem_r16(md + 0x3C));
    mem_w16(ang + 4, 0);
    mem_w16(ang + 2, mem_r16(md + 0x3E));
    rot_matrix_yxz_fast(ang, mat);
    apply_matrix_sv(mat, z, s3 + 0x6C);
    mem_w16(ang, mem_r16(md + 0x4C));
    mem_w16(ang + 4, 0);
    mem_w16(ang + 2, mem_r16(md + 0x4E));
    rot_matrix_yxz_fast(ang, mat);
    apply_matrix_sv(mat, z, s3 + 0x72);
}

/* 80032754 */
u32 mission_init(void)
{
    
    GUEST_FRAME(f, 0x88);
    if (!mem_r16(mem_r32(G_SCENE) + 940)) loading_frame();
    {
        const u32 d = mem_r32(K_DISPLAY);
        mem_w32(d + 20, 2);
        mem_w32(d + 4, 0);
        mem_w32(d, mem_r32(d) | 5u);
        const u32 sc = mem_r32(G_SCENE), x = mem_r32(G_EXIT);
        mem_w32(sc, mem_r32(sc) | 0x10000000u);
        mem_w32(x + 112, mem_r32(sc + 944));
        mem_w32(x + 116, mem_r32(sc + 948));
    }
    heap_set(mem_r32(mem_r32(G_EXIT) + 92));
    const u32 w = mem_alloc(700);
    mem_w32(G_WORLD, w);
    mem_w32(w, 0);
    mem_w32(w + 4, 0);
    mem_w32(w + 8, 0);
    mem_w32(w + 12, 0);
    mem_w16(w + 668, 0);
    mem_w16(w + 670, 0);
    for (u32 k = 0; k < 3; ++k) {
        mem_w32(w + 672 + 8 * k, 0x80000001u);
        mem_w32(w + 676 + 8 * k, 0x7FFFFFFFu);
    }
    {
        const u32 x = mem_r32(G_EXIT);
        for (u32 k = 0; k < 68; k += 4) mem_w32(w + 580 + k, mem_r32(x + 24 + k));
        mem_w32(mem_r32(w + 592) + 12, mem_r32(x + 8));
    }
    const u32 slots = mem_alloc(256);
    mem_w32(G_SLOTS, slots);
    mem_w32(G_GROUND_SLOTS, slots + 128);
    for (u32 i = 0; i < 2; ++i) mem_w32(mem_r32(G_SLOTS) + 4 * i, mem_alloc(88));
    for (u32 i = 2; i < 32; ++i) mem_w32(mem_r32(G_SLOTS) + 4 * i, mem_alloc(92));
    for (u32 i = 0; i < 32; ++i) mem_w32(mem_r32(G_GROUND_SLOTS) + 4 * i, mem_alloc(148));
    for (u32 i = 0; i < 64; ++i) {
        const u32 e = slot(i);
        mem_w32(e, 0);
        mem_w8(e + 4, 0);
        mem_w8(e + 5, 0);
        mem_w16(e + 6, 0);
        mem_w32(e + 8, 0);
        mem_w32(e + 12, 0);
        mem_w32(e + 16, 0);
        mem_w16(e + 24, 0);
        mem_w16(e + 26, 0);
        mem_w16(e + 28, 0);
    }
    for (u32 i = 0; i < 64; ++i) {
        const u32 e = slot(i);
        for (size_t _i1 = 0; _i1 < 8; ++_i1) { const u32 k = ((const u32[]){32u, 36u, 40u, 56u, 60u, 64u, 80u, 84u})[_i1]; mem_w32(e + k, 0); }
        for (size_t _i2 = 0; _i2 < 7; ++_i2) { const u32 k = ((const u32[]){48u, 50u, 52u, 72u, 74u, 76u, 78u})[_i2]; mem_w16(e + k, 0); }
    }
    mem_w8(slot(0) + 5, mem_r8(slot(0) + 5) | 1u);
    {
        const u32 wo = mem_r32(G_WORLD);
        const u32 md = mem_r32(wo + 580);
        mem_w32(wo + 40, wo + 184);
        const u32 angles = mem_r32(mem_r32(G_EXIT) + 12) + 4;
        mem_w32(FRAME_AT(f, 0x10), angles);
        view_init(mem_r32(wo + 40), 296, ((u32)(mem_r16s(md + 12))), ((u32)(mem_r16s(md + 14))), angles);
    }
    {
        const u32 wo = mem_r32(G_WORLD);
        for (size_t _i3 = 0; _i3 < 6; ++_i3) { const u32 k = ((const u32[]){72u, 68u, 64u, 104u, 100u, 96u})[_i3]; mem_w32(wo + k, 0); }
    }
    set_geom_offset(0, 0);
    {
        const u32 v = mem_r32(mem_r32(G_WORLD) + 40);
        set_geom_screen(mem_r16s(v + 36));
        depth_cue(mem_r16s(v + 40), mem_r16s(v + 42), mem_r16s(v + 36));
    }
    {
        const u32 t = mem_alloc(36);
        const u32 wo = mem_r32(G_WORLD);
        mem_w32(wo + 648, t);
        const u32 md = mem_r32(wo + 580);
        fog_table(mem_r16s(md + 12), mem_r16s(md + 14), t);
    }
    sky_light_setup();
    messages_alloc();
    world_setup();
    {
        const u32 tbl = FRAME_AT(f, 0x48);
        for (u32 k = 0; k < 32; k += 4) mem_w32(tbl + k, mem_r32(0x800234F8u + k));
        mem_w32(tbl + 32, mem_r32(0x80023518u));
        mem_w8(tbl + 36, mem_r8(0x8002351Cu));
        mem_w8(tbl + 37, mem_r8(0x8002351Du));
        const u32 p = slot(0);
        mem_w8(p + 4, 0);
        mem_w16(p + 72, mem_r8(tbl + ((u32)(mem_r16s(mem_r32(G_SCENE) + 910)))));
    }
    hud_setup();
    trails_alloc();
    effects_setup();
    weapons_alloc();
    player_setup(slot(0));
    player_start();
    for (u32 i = 2; i < 64; ++i) {
        const u32 e = slot(i);
        const u32 fl = mem_r32(e);
        if (!(fl & 0x4000u)) continue;
        const u32 k = mem_r8(e + 4);
        const u32 sc = mem_r32(G_SCENE), wo = mem_r32(G_WORLD);
        s32 v;
        if ((fl & 0x20u) && !(mem_r8(e + 5) & 2u)) {
            if (((s32)(k)) >= mem_r32s(sc + 0x1044)) continue;
            v = mem_r16s(mem_r32(mem_r32(wo + 600) + 4 * k) + 2);
        } else {
            if (((s32)(4 * k)) >= mem_r32s(sc + 0x103C)) continue;
            v = ((s16)(mem_r16(mem_r32(mem_r32(wo + 592) + 16 * k) + 2))) >> 2;
            if (v < 15) v = 15;
        }
        if (mem_r32(e) & 0x20u) {
            if (mem_r16s(e + 0x4A) <= 0) mem_w16(e + 0x4A, ((u32)(v)) - mem_r16(e + 0x4A));
            if (mem_r16s(e + 0x4C) <= 0) mem_w16(e + 0x4C, ((u32)(v)) - mem_r16(e + 0x4C));
        } else {
            mem_w16(e + 0x4A, mem_r16(e + 0x4A) + ((u32)(v)));
            mem_w16(e + 0x4C, mem_r16(e + 0x4C) + ((u32)(v)));
        }
    }
    for (u32 i = 0; i < 2; ++i) {
        mem_w16(slot(i) + 0x4A, 0x36);
        mem_w16(slot(i) + 0x4C, 0x36);
    }
    view_flag(1);
    mission_view_limits(((u32)(mem_r16s(mem_r32(G_SCENE) + 908))));
#ifdef AC3_NATIVE_PS2
    /* The grid and model pointers are relocated and the world's flags set
     * (mission_view_limits: a split map is read as one). Defer palette
     * sampling until the first world pass has installed the flight CLUT. */
    if (g_setting[SET_VIEW_DISTANCE] && (g_setting[SET_NATIVE_BATCH] & 16)) {
        extern void terrain_prepare_grid(void);
        terrain_prepare_grid();
    }
    {
        extern void terrain_prepare_levels(void);
        terrain_prepare_levels();
    }
#endif
    const u32 free_at = mem_peek(0);
    mem_w32(mem_r32(G_WORLD) + 696, free_at);
    if (mem_r8(mem_r32(G_SCENE) + 933)) {
        display_buffers_alloc(free_at);
        const u32 x = mem_r32(G_EXIT);
        mem_w32(x + 112, 0x4000000u);
        mem_w32(x + 116, 0);
    } else {
        display_buffers_alloc_recorded(free_at);
    }
    {
        const u32 x = mem_r32(G_EXIT), wo = mem_r32(G_WORLD);
        mem_w32(wo + 4, mem_r32(x + 112));
        mem_w32(wo + 8, mem_r32(x + 116));
    }
    builder_begins();           /* (an own map's sky and its player's start) */
    return phase_change(0, 0);
}

/* 800324AC */
void display_buffers_alloc(u32 at)
{
    
    GUEST_FRAME(f, 0x20);
    heap_set(at);
    for (u32 i = 0; i < 2; ++i) {
        mem_w32(mem_r32(G_WORLD) + 24 + 4 * i, mem_alloc(0x4000));
        mem_w32(mem_r32(G_WORLD) + 32 + 4 * i, mem_alloc(0x1B800));
    }
}

/* 800323F8 */
void display_buffers_alloc_recorded(u32 at)
{
    
    GUEST_FRAME(f, 0x20);
    heap_set(at);
    for (u32 i = 0; i < 2; ++i) {
        mem_w32(mem_r32(G_WORLD) + 24 + 4 * i, mem_alloc(0x4000));
        mem_w32(mem_r32(G_WORLD) + 32 + 4 * i, mem_alloc(0x1B800));
    }
    for (u32 i = 0; i < 64; ++i) {
        const u32 e = slot(i);
        const u32 fl = mem_r32(e);
        if (fl & 0x4000u) mem_w32(e, fl | 0x2000u);
    }
    recorder_alloc_heap();
}

/* 8007DB30 */
void recorder_alloc_heap(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 r = mem_alloc(0x2054);
    mem_w32(0x800BD0B8u, r);
    mem_w32(r, 0);
    mem_w32(r + 0x1018, 0);
    mem_w32(r + 0x184C, 0xFFFFFFFFu);
    const u32 size = heap_free() - 0x8000u;
    mem_w32(mem_r32(0x800BD0B8u) + 0x2050, size);
    const u32 ring = mem_alloc(size);
    const u32 q = mem_r32(0x800BD0B8u);
    mem_w32(q + 4, ring);
    mem_w32(q + 8, ring + ((mem_r32(q + 0x2050) >> 2) << 2) - 0x40);
    mem_w32(q + 16, mem_r32(q + 4));
    mem_w32(q + 12, mem_r32(q + 4));
    for (u32 j = 0; j < 64; ++j) mem_w32(q + 0x18 + 32 * j, 0);
}

/* 80032518 */
void mission_view_limits(u32 mission)
{
    
    const u32 w = mem_r32(G_WORLD);
    const u32 v = mem_r32(w + 40);
    void world_box(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f2) {
        mem_w32(w + 0x2A0, a);
        mem_w32(w + 0x2A4, b);
        mem_w32(w + 0x2A8, c);
        mem_w32(w + 0x2AC, d);
        mem_w32(w + 0x2B0, e);
        mem_w32(w + 0x2B4, f2);
    }
    void view_box(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f2) {
        mem_w32(v + 0x7C, a);
        mem_w32(v + 0x80, b);
        mem_w32(v + 0x84, c);
        mem_w32(v + 0x8C, d);
        mem_w32(v + 0x90, e);
        mem_w32(v + 0x94, f2);
    }
    const u32 kLo = 0x80000001u, kHi = 0x7FFFFFFFu;
    switch (mission) {
    case 6:
        world_box(kLo, kHi, kLo, 0, kLo, kHi);
        mem_w32(w, mem_r32(w) | 0x18u);
        view_box(kLo, 0xFF6E0000u, kLo, kHi, 0xFFEF8000u, kHi);
        break;
    case 32: case 47: case 53:
        world_box(kLo, kHi, 0xFF48A000u, 0x01770000u, kLo, kHi);
        mem_w32(w, mem_r32(w) | 0x10u);
        view_box(0xDE96E000u, 0xFF5D4000u, 0xEA906000u, 0x056F0000u, 0xFFEF8000u, 0x11764000u);
        break;
    case 55:
        world_box(kLo, kHi, 0xFF48A000u, 0x01770000u, kLo, kHi);
        mem_w32(w, mem_r32(w) | 0x10u);
        view_box(kLo, 0xFF5D4000u, kLo, kHi, 0xFFEF8000u, kHi);
        break;
    case 42: case 58:
        world_box(kLo, kHi, kLo, kHi, kLo, kHi);
        view_box(kLo, kLo, kLo, kHi, kHi, kHi);
        mem_w32(v, mem_r32(v) | 0x1000u);
        mem_w32(w, mem_r32(w) | 0x300u);
        break;
    default:
        view_box(kLo, kLo, kLo, kHi, 0, kHi);
        world_box(kLo, kHi, kLo, kHi, kLo, kHi);
        break;
    }
}

/* 8004C6EC */
void messages_alloc(void)
{
    
    GUEST_FRAME(f, 0x20);
    mem_w32(0x800BCFECu, mem_alloc(0x120));
    const u32 b = mem_r32(0x800BCFECu);
    for (u32 i = 0; i < 32; ++i) mem_w8(b + 8 + 8 * i, 0);
    mem_w32(b + 0x10C, 0);
    mem_w32(b + 0x108, 0);
    mem_w32(b + 0x110, 0);
    mem_w32(b + 0x114, 0);
    mem_w32(b + 0x118, 0);
    mem_w32(b + 0x11C, 0xFF);
}

/* 8003A008 */
void hud_setup(void)
{
    
    GUEST_FRAME(f, 0x18);
    mem_w32(0x800C6D60u, 0);
    mem_w8(0x800C6D6Eu, 0xFF);
    mem_w8(0x800C6D72u, 0xFF);
    mem_w8(0x800C6D73u, 0xFF);
    mem_w8(0x800C6D6Fu, 0);
    mem_w16(0x800C6D66u, 0);
    mem_w32(G_FAR_DIST, 3200);
    radar_blips_clear();
    radar_center_reset();
    radio_hold_reset();
    subtitle_reset();
    warning_reset();
    prompt_reset();
}

/* 8007DA98 */
void trails_alloc(void)
{
    
    GUEST_FRAME(f, 0x18);
    mem_w32(G_TRAILS, mem_alloc(0x1C248));
    trails_reset();
}

/* 8006C588 */
void weapons_alloc(void)
{
    
    GUEST_FRAME(f, 0x18);
    mem_w32(G_WEAPONS, mem_alloc(0x3564));
    weapons_reset();
}

/* 80084A6C */
void effects_setup(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 fx = mem_alloc(0x3B54);
    mem_w32(0x800BCF90u, fx);
    noise_tables(fx);
    sun_directions(mem_r32(0x800BCF90u) + 0x5C8);
    weather_colours(mem_r32(0x800BCF90u) + 0x3948);
    effects_reset();
    special_fit();
    const u32 sc = mem_r32(G_SCENE);
    if (!(mem_r32(sc + 0x96C) & 0x10u)) return;
    const s32 mission = mem_r16s(sc + SC_MISSION);
    const u32 fl = mem_r16(sc + 0x5E);
    if (mission == 13 || mission == 42 || mission == 56) return;
    if ((fl & 0x1008u) == 0x1008u && mission != 32 && mission != 47 && mission != 53 && mission != 55) {
        mem_w8(sc + 0x3AA, 7);
        mem_w8(sc + 0x3AB, 7);
    } else if ((fl & 0x4008u) == 0x4008u) {
        mem_w8(sc + 0x3AA, 10);
        mem_w8(sc + 0x3AB, 10);
    } else if ((fl & 0x8008u) == 0x8008u) {
        mem_w8(sc + 0x3AA, 5);
        mem_w8(sc + 0x3AB, 5);
    } else if ((fl & 0x2008u) == 0x2008u) {
        mem_w8(sc + 0x3AB, 9);
    }
}

/* 80084B84 */
void noise_tables(u32 p)
{
    
    GUEST_FRAME(f, 0x30);
    for (u32 i = 0; i < 0x210; ++i) {
        s32 v = lib_rand();
        if (lib_rand() & 1) v = -v;
        mem_w16(p + 2 * i, ((u32)(v)));
    }
    s32 sum4(void) {
        const s32 a = lib_rand() & 0x7FF, b = lib_rand() & 0x7FF, c = lib_rand() & 0x7FF, d = lib_rand() & 0x7FF;
        return (a + b + c + d) >> 2;
    }
    for (u32 i = 0; i < 0x6A; ++i) {
        const s32 x = sum4(), y = sum4(), z = sum4();
        const u32 w = (((u32)(x - 0x400)) & 0x7FFu) | ((((u32)(y - 0x400)) & 0x7FEu) << 10) |
                      (((u32)(z - 0x400)) << 21);
        mem_w32(p + 0x420 + 4 * i, w);
    }
}

/* 8008B178 */
void sun_directions(u32 p)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 v = G_SCRATCH + 0x1C, mat = G_SCRATCH + 0x24;
    mem_w32(v, mem_r32(mem_r32(mem_r32(G_WORLD) + 580) + 0x3C));
    mem_w16(v + 4, 0);
    rot_matrix_yxz_fast(v, mat);
    geom_rot_at(mat);
    void turn(u32 xy, u32 z, u32 out) {
        v3_put(out, v3_short(in_view(v3((s16)xy, (s32)xy >> 16, (s16)z))));
    }
    mem_w32(p, 0);
    turn(0, 0x4000, v);
    mem_w32(p + 8, mem_r32(v));
    mem_w32(p + 12, mem_r32(v + 4));
    for (u32 k = 0; k < 4; ++k) {
        const s32 x = ((((s32)(k & 1u)) << 1) - 1) * 442;
        const s32 y = (((s32)(k & 2u)) - 1) * 442;
        mem_w16(v, ((u32)(x)));
        mem_w16(v + 2, ((u32)(y)));
        mem_w16(v + 4, 0x4000);
        turn(mem_r32(v), mem_r32(v + 4), p + 16 + 8 * k);
    }
    turn(0, 0x1000, v);
    mem_w32(p + 48, mem_r32(v));
    mem_w32(p + 52, mem_r32(v + 4));
}

/* 800900A4 */
void weather_colours(u32 p)
{
    
    const u32 src = mem_r32(mem_r32(G_EXIT) + 12);
    for (u32 k = 0; k < 20; k += 4) mem_w32(p + 8 + k, mem_r32(src + 0x7C + k));
}

/* 8006CCE0 */
void player_blocks_alloc(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 a = mem_alloc(8);
    mem_w32(K_PLAYER_BLOCKS, a);
    for (u32 k = 0; k < 8; k += 2) mem_w16(a + k, 0);
    const u32 b = mem_alloc(16);
    mem_w32(0x800BD090u, b);
    for (u32 k = 0; k < 12; k += 2) mem_w16(b + k, 0);
    mem_w32(b + 12, 0);
    mem_w32(0x800BD08Cu, mem_alloc(16));
    mem_w32(0x800BD094u, mem_alloc(112));
    mem_w32(K_CAM_STATE, mem_alloc(60));
    mem_w32(0x800BD0A0u, mem_alloc(56));
}

/* 8006CD6C */
u32 player_def(s32 model)
{
    const bool nemo = !g_seat && model == mem_r16s(slot(0) + 72);       /* (the second player may sit in the same aircraft) */
    if (nemo && plane_flying()) return plane_flying();
    
    u32 k;
    switch (model) {
    case 1: case 12: k = 3; break;
    case 2: case 13: k = 4; break;
    case 3: k = 7; break;
    case 4: k = 8; break;
    case 5: k = 9; break;
    case 6: k = 10; break;
    case 7: k = 11; break;
    case 8: case 28: k = 19; break;
    case 9: k = 12; break;
    case 10: k = 1; break;
    case 11: k = 2; break;
    case 14: case 18: k = 5; break;
    case 15: case 19: k = 6; break;
    case 16: k = 13; break;
    case 17: case 29: k = 18; break;
    case 20: k = 15; break;
    case 21: k = 16; break;
    case 22: case 30: k = 20; break;
    case 23: k = 14; break;
    case 24: k = 17; break;
    case 25: k = 22; break;
    case 26: k = 21; break;
    case 27: k = 23; break;
    default: k = 0; break;
    }
    const u32 record = mem_r32(0x800B3AC8u + 4 * k);
    return nemo ? skin_flying(record, false) : g_seat && seat_who() == seat_ahab() ? skin_flying(record, true) : record;
}

/* 8006CE70 */
void player_state(u32 e)
{
    
    GUEST_FRAME(f, 0x20);
    const s32 model = mem_r16s(e + 72);
    const u32 p = slot(0);
    const u32 def = player_def(model);
    mem_w32(p + 32, 0);
    mem_w32(p + 36, 0);
    mem_w32(p + 40, 0x20000);
    mem_w16(p + 48, 0);
    mem_w16(p + 50, 0);
    mem_w16(p + 52, 0);
    rotate_by_angles(p + 32, p + 24, p + 56);
    const u32 c = mem_r32(G_PLAYER);
    mem_w32(p + 84, 0x80000000u);
    mem_w32(c, 0);
    mem_w32(c + 4, 2);
    for (size_t _i4 = 0; _i4 < 7; ++_i4) { const u32 k = ((const u32[]){8u, 12u, 16u, 28u, 32u, 36u, 44u})[_i4]; mem_w32(c + k, 0); }
    for (size_t _i5 = 0; _i5 < 12; ++_i5) { const u32 k = ((const u32[]){20u, 22u, 24u, 48u, 50u, 52u, 56u, 58u, 60u, 64u, 66u, 68u})[_i5]; mem_w16(c + k, 0); }
    mem_w16(c + 76, 0x1000);
    mem_w16(c + 84, 0);
    mem_w16(c + 86, 0);
    mem_w32(c + 72, mem_r32(p + 40));
    for (u32 i = 0; i < 12; ++i) mem_w8(mem_r32(G_PLAYER) + 88 + i, 0);
    for (u32 i = 0; i < 12; ++i) mem_w8(mem_r32(G_PLAYER) + 100 + i, 0);
    const u32 cs = mem_r32(K_CAM_STATE);
    mem_w32(cs, def);
    const u32 ammo = mem_r32(def + 132);
    mem_w32(cs + 20, ammo);
    mem_w16(p + 78, ammo);
    if (mem_r32s(mem_r32(G_SCENE) + 916) >= 2) {
        mem_w32(cs + 20, 30);
        mem_w16(p + 78, 30);
    }
    const u32 cs2 = mem_r32(K_CAM_STATE);
    mem_w32(cs2 + 8, mem_r32(def + 116));
    mem_w32(cs2 + 12, ((u32)(mem_r16s(def + 128))));
    mem_w32(cs2 + 24, 0xFFFFFFFFu);
    mem_w32(cs2 + 16, ((u32)(mem_r16s(def + 130))));
    mem_w32(cs2 + 28, mem_r32(def + 120));
    const s32 lim = mem_r16s(def + 124);
    mem_w32(cs2 + 4, ((u32)(lim)));
    const s32 cap = mem_r16s(0x800B3B28u + 2 * mem_r8(mem_r32(G_SCENE) + 938));
    if (cap < lim) mem_w32(cs2 + 4, ((u32)(cap)));
    const u32 cs3 = mem_r32(K_CAM_STATE);
    mem_w32(cs3 + 32, 0);
    mem_w32(cs3 + 36, 0);
    mem_w32(cs3 + 40, 0);
    mem_w32(cs3 + 44, 0x7FFFFFFFu);
    mem_w16(cs3 + 48, 0);
    mem_w16(cs3 + 50, 0);
    mem_w16(cs3 + 52, 0);
    mem_w32(cs3 + 56, 0);
}
void player_setup(u32 e)
{
    player_blocks_alloc();
    player_state(e);
    alert_levels_reset();
}

/* 8004D794 */
void player_start(void)
{
    
    GUEST_FRAME(f, 0x30);
    seat_reset(); special_reset(); wing_reset(); enemies_reset(); tls_fit();
    flares_fit(); vapour_reset();
    const u32 src = mem_r32(mem_r32(G_SLOT_RECORDS) + 12);
    const u32 a = FRAME_AT(f, 0x10);
    for (u32 k = 0; k < 24; k += 4) mem_w32(a + k, mem_r32(src + 4 + k));
#ifdef AC3_SCRIPTED
    {   /* (test builds: STARTPOS.TXT, pad.c) */
        int test_start_pos(s32 out[3]);
        s32 p[3];
        if (test_start_pos(p) == 3)
            for (u32 k = 0; k < 3; ++k) mem_w32(a + 4 * k, (u32)p[k] << 12);
    }
#endif
    player_place(a);
}

/* 80038B2C */
void world_setup(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 file = mem_r32(mem_r32(G_WORLD) + 608);
    mem_w32(K_MSN_FILE, file);
    if (mem_r32(file) == 3) {
        const s32 k = lib_rand() % 3;
        mem_w32(K_MSN_FILE, file + mem_r32(mem_r32(K_MSN_FILE) + 4 * ((u32)(k)) + 4));
    }
    mem_w32(K_MSN_FILE, own_mission_file(mem_r32(K_MSN_FILE)));
    units_parse();
    scripts_parse();
    mission_state_init();
    kcd_voice_reset();
    radio_setup();
    message_reset();
    mem_w8(0x800BD05Cu, 0);
    
    flight_log_init();
    air_units_init();
    ground_units_init_all();
    pairs_reset();
    view_attach_player(mem_r32(mem_r32(G_WORLD) + 40));
    lock_target_reset();
    lock_reset();
#if defined(AC3_TEST_SCRIPT) || defined(AC3_DEBUG)
    mission_records_dump();
#endif
}

#if defined(AC3_TEST_SCRIPT) || defined(AC3_DEBUG)
/* (test and debug builds) the mission's unit records, decoded, to the log:
 * the research for docs/MISSION_BUILDER.md. The values are the user's game
 * data: the log stays on their machine. */
void rt_log(const char *fmt, ...);
static void dump_bytes(const char *what, u32 i, u32 at, u32 n)
{
    char line[400];
    int k = snprintf(line, sizeof line, "msn: %s %u:", what, (unsigned)i);
    for (u32 b = 0; b < n && k < (int)sizeof line - 4; ++b) k += snprintf(line + k, sizeof line - (size_t)k, "%s%02X", (b & 3) ? "" : " ", (unsigned)mem_r8(at + b));
    rt_log("%s\n", line);
}
void mission_records_dump(void)
{
    const u32 na = mem_r8(K_MG + 0x50), ng = mem_r8(K_MG + 0x58);
    rt_log("msn: mission %d: %u areas, %u links, %u aircraft, %u ground units, patch sets at %08X\n",
           (int)mem_r16s(mem_r32(G_SCENE) + 908), (unsigned)mem_r8(K_MG + 0x46), (unsigned)mem_r8(K_MG + 0x59), (unsigned)na, (unsigned)ng,
           (unsigned)mem_r32(K_MG + 0x84));
    for (u32 i = 0; i < na; ++i) {
        const u32 rec = mem_r32(K_MG + 0x60) + 64 * i, def = mem_r32(rec + 12);
        rt_log("msn: air %u: side %u model %u hp? %u pos %d %d %d ang %d %d %d flags %02X type %u beh %u t33 %u t34 %u t35 %u w36 %08X w40 %08X\n",
               (unsigned)i, (unsigned)mem_r8(def), (unsigned)mem_r8(def + 2), (unsigned)mem_r8(def + 1),
               (int)(mem_r32s(def + 4) >> 12), (int)(mem_r32s(def + 8) >> 12), (int)(mem_r32s(def + 12) >> 12),
               (int)mem_r16s(def + 16), (int)mem_r16s(def + 18), (int)mem_r16s(def + 20),
               (unsigned)mem_r8(def + 28), (unsigned)mem_r8(def + 32), (unsigned)mem_r8(def + 3), (unsigned)mem_r8(def + 33),
               (unsigned)mem_r8(def + 34), (unsigned)mem_r8(def + 35), (unsigned)mem_r32(def + 36), (unsigned)mem_r32(def + 40));
        dump_bytes("air type", i, mem_r32(rec + 16), 16);
        dump_bytes("air beh", i, mem_r32(rec + 20), 40);
        dump_bytes("air ai", i, mem_r32(rec + 48), 32);
    }
    u32 d = mem_r32(K_MG + 0x6C);
    for (u32 i = 0; i < ng; ++i, d += 36) {
        dump_bytes("ground", i, d, 36);
        dump_bytes("ground type", i, mem_r32(K_MG + 0x94) + 16 * mem_r8(d + 32), 16);
        dump_bytes("ground route", i, mem_r32(K_MG + 0x98) + 48 * mem_r8(d + 34), 48);
    }
    {   /* which map and tile set. The grid hash names the map. A tile model is a header (word 0 the counts;
           words 1-4 pointers: vertices, self, GPU packets, end), the vertices (s16, position-independent) and
           the GPU packets, whose texture page, CLUT, UVs and colours the game sets per mission (VRAM placement,
           time-of-day tint): so a model's identity is the hash of word 0 and its vertices, and two missions share
           a tile set when most of their models' hashes agree. One line per 16 models; 0 = no model. */
        const u32 wo = mem_r32(G_WORLD), grid = mem_r32(wo + 584), models = mem_r32(wo + 588), sc = mem_r32(G_SCENE);
        u32 gh = 2166136261u, used[16] = { 0 }, nused = 0, nmodels = 0, geo[16];
        if (grid) for (u32 k = 0; k < 256 * 256; ++k) {
            const u32 v = mem_r16(grid + 2 * k) & 511u;
            gh = (gh ^ v) * 16777619u;
            if (!(used[v >> 5] & (1u << (v & 31)))) { used[v >> 5] |= 1u << (v & 31); ++nused; }
        }
        for (u32 k = 0; k < 512; ++k) {
            const u32 m = (models && k) ? mem_r32(models + 4 * k) : 0;
            u32 h = 0;
            if (m >= 0x80000000u && m < 0x80200000u) {
                const u32 v0 = mem_r32(m + 4), v1 = mem_r32(m + 12);
                h = (2166136261u ^ mem_r32(m)) * 16777619u;
                if (v0 >= m && v1 >= v0 && v1 < m + 0x10000u)
                    for (u32 a = v0; a < v1; a += 4) h = (h ^ mem_r32(a)) * 16777619u;
                if (!h) h = 1;
                ++nmodels;
            }
            geo[k & 15] = h;
            if ((k & 15) == 15)
                rt_log("msn: tile geo %3u: %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X\n",
                       (unsigned)(k - 15), geo[0], geo[1], geo[2], geo[3], geo[4], geo[5], geo[6], geo[7],
                       geo[8], geo[9], geo[10], geo[11], geo[12], geo[13], geo[14], geo[15]);
        }
        rt_log("msn: map grid %08X (%u tiles used), %u tile models, air models %d, ground models %d, records %d\n",
               (unsigned)gh, (unsigned)nused, (unsigned)nmodels, (int)(mem_r32s(sc + 0x103C) / 4), (int)mem_r32s(sc + 0x1044),
               (int)mem_r16s(0x800B0B08u + 2u * (u32)mem_r16s(sc + 908)));
    }
    for (u32 i = 0; i < mem_r8(K_MG + 0x46); ++i) dump_bytes("area", i, mem_r32(K_MG + 0x54) + 12 * i, 12);
    for (u32 i = 0; i < mem_r8(K_MG + 0x59); ++i) dump_bytes("link", i, mem_r32(K_MG + 0x74) + 20 * i, 20);
}
#endif

/* 8004D1AC */
void units_parse(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 file = mem_r32(K_MSN_FILE);
    const u32 t = file + mem_r32(file + 4);
    mem_w8(K_MG + 0x46, mem_r8(t));
    mem_w8(K_MG + 0x59, mem_r8(t + 4));
    mem_w8(K_MG + 0x50, extra_units(mem_r8(t + 8)));          /* (with ours: extra_units.c) */
    mem_w8(K_MG + 0x58, mem_r8(t + 12));
    static const u32 kPtrs[][2] = {
        {0x54, 0x10}, {0x74, 0x14}, {0x68, 0x18}, {0x94, 0x1C}, {0xB0, 0x20}, {0xAC, 0x24},
        {0xA0, 0x28}, {0xA8, 0x2C}, {0x6C, 0x30}, {0x90, 0x34}, {0x98, 0x38}, {0x88, 0x3C},
    };
    for (size_t k_ = 0; k_ < AC3_COUNT(kPtrs); ++k_) { const __auto_type dst = kPtrs[k_][0]; const __auto_type src = kPtrs[k_][1]; mem_w32(K_MG + dst, t + 4 * mem_r32(t + src)); }
    {
        const u32 list = t + 4 * mem_r32(t + 0x40);
        const u32 base = list + 0x40;
        for (u32 i = 0; i < 16; ++i) {
            const u32 v = mem_r32(list + 4 * i);
            mem_w32(0x800C7110u + 4 * i, v == 0xFFFFFFFFu ? 0u : base + 32 * v);
        }
    }
    {
        const u32 list = t + 4 * mem_r32(t + 0x44);
        for (u32 i = 0; i < 4; ++i) {
            const u32 v = mem_r32(list + 4 * i);
            mem_w32(0x800C6E90u + 4 * i, v == 0xFFFFFFFFu ? 0u : list + v);
        }
    }
    mem_w32(K_MG + 0x5C, mem_alloc(12 * mem_r8(K_MG + 0x46)));
    for (u32 i = 0; i < mem_r8(K_MG + 0x46); ++i) {
        const u32 d = mem_r32(K_MG + 0x5C) + 12 * i, s = mem_r32(K_MG + 0x54) + 12 * i;
        mem_w32(d, 1);
        mem_w16(d + 4, mem_r16(s + 2));
        mem_w8(d + 6, mem_r8(s + 4));
        mem_w8(mem_r32(K_MG + 0x5C) + 12 * i + 7, 0);
        mem_w32(mem_r32(K_MG + 0x5C) + 12 * i + 8, 0);
    }
    const u32 flags = mem_alloc(4 * mem_r8(K_MG + 0x59));
    mem_w32(K_MG + 0x80, flags);
    {
        const u32 n = mem_r8(K_MG + 0x59);
        u32 link = mem_r32(K_MG + 0x74);
        for (u32 i = 0; i < n; ++i, link += 20) {
            const u32 at = flags + 4 * i;
            if (mem_r16(link) == 4) mem_w32(at, 0);
            else mem_w32(at, mem_r32(at) | 1u);
        }
    }
    mem_w32(K_MG + 0x8C, file + mem_r32(file + 8));
    aircraft_records();
    ground_records();
    for (u32 i = 0; i < 64; ++i) {
        mem_w32(K_RADAR_BLIPS + 4 * i, 0);
        mem_w32(G_RELATION + 4 * i, 0);
    }
    const u32 patches = mem_r32(mem_r32(G_WORLD) + 612);
    mem_w32(K_MG + 0x84, patches);
    mem_w32(K_MG + 0x48, patches + 32);
    terrain_patches_all();
}

/* 8004D4D0 */
void aircraft_records(void)
{
    
    GUEST_FRAME(f, 0x18);
    mem_w32(K_MG + 0x60, mem_alloc(((u32)(mem_r8(K_MG + 0x50))) << 6));
    mem_w32(K_MG + 0x28, mem_alloc(0x1700));
    for (u32 i = 0; i < mem_r8(K_MG + 0x50); ++i) aircraft_record(i);
}
void aircraft_record(u32 i)                 /* (also when the Mission Builder has another unit in the slot) */
{
    if (extra_record(i)) return;
    {
        const u32 r = mem_r32(K_MG + 0x60) + 64 * i;
        const u32 e = mem_r32(mem_r32(G_SLOTS) + 4 * i);
        const u32 d = mem_r32(K_MG + 0x68) + 44 * i;
        mem_w32(r + 8, mem_r32(K_MG + 0x28) + 184 * i);
        mem_w32(r + 12, d);
        mem_w32(r + 4, e);
        mem_w32(r + 16, mem_r32(K_MG + 0x94) + 16 * mem_r8(d + 32));
        mem_w32(r + 20, mem_r32(K_MG + 0x8C) + 40 * mem_r8(d + 3));
        mem_w32(r + 24, mem_r32(K_MG + 0xAC) + 24 * mem_r8(d + 33));
        const u32 a = mem_r8(d + 34);
        mem_w32(r + 28, a == 0xFF ? 0u : mem_r32(K_MG + 0xA0) + 12 * a);
        const u32 b = mem_r8(mem_r32(K_MG + 0x68) + 44 * i + 35);
        mem_w32(mem_r32(K_MG + 0x60) + 64 * i + 32, b == 0xFF ? 0u : mem_r32(K_MG + 0xA8) + 8 * b);
        const u32 r2 = mem_r32(K_MG + 0x60) + 64 * i;
        const u32 d2 = mem_r32(K_MG + 0x68) + 44 * i;
        mem_w32(r2 + 36, 0);
        mem_w32(r2 + 40, mem_r32(d2 + 36));
        const u32 v11 = mem_r32(d2 + 40);
        const u32 k = mem_r8(r2 + 40);
        mem_w32(r2 + 60, 0);
        mem_w32(r2 + 56, 0);
        mem_w32(r2 + 52, 0);
        mem_w32(r2 + 44, v11);
        mem_w32(r2 + 48, mem_r32(K_MG + 0xB0) + 32 * k);
    }
}

/* 8004D680 */
void ground_records(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 n = mem_r8(K_MG + 0x58);
    const u32 base = mem_alloc(40 * n);
    mem_w32(K_MG + 0x64, base);
    for (u32 i = 0; i < mem_r8(K_MG + 0x58); ++i) ground_record(i);
}
void ground_record(u32 i)
{
    const u32 base = mem_r32(K_MG + 0x64), d = mem_r32(K_MG + 0x6C) + 36 * i;
    {
        const u32 r = base + 40 * i;
        mem_w32(r + 8, d);
        mem_w32(r + 4, mem_r32(mem_r32(G_GROUND_SLOTS) + 4 * i));
        mem_w32(r + 12, mem_r32(K_MG + 0x94) + 16 * mem_r8(d + 32));
        const u32 a = mem_r8(d + 33);
        mem_w32(r + 16, a == 0xFF ? 0u : mem_r32(K_MG + 0x90) + 24 * a);
        mem_w32(r + 20, mem_r32(K_MG + 0x98) + 48 * mem_r8(d + 34));
        const u32 b = mem_r8(d + 35);
        mem_w32(r + 24, b != 0xFF ? mem_r32(K_MG + 0x88) + 16 * b : 0u);
        mem_w32(r + 36, 0);
        mem_w32(r + 32, 0);
        mem_w32(r + 28, 0);
    }
}

/* 80048B48 */
void terrain_patches_all(void)
{
    
    GUEST_FRAME(f, 0x20);
    if (g_map.on && !g_map.as_mission) return;      /* (they name the mission's own tiles) */
    for (u32 i = 0; i < 32; ++i) {
        u32 p = mem_r32(K_MG + 0x48) + 8 * mem_r8(mem_r32(K_MG + 0x84) + i);
        while (mem_r16(p)) {
            tile_set(mem_r8(p + 2), mem_r8(p + 3), mem_r16s(p + 4));
            p += 8;
        }
    }
}

/* 80053E08 */
void scripts_parse(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 file = mem_r32(K_MSN_FILE);
    const u32 s = file + mem_r32(file + 12);
    mem_w32(K_MG + 0x20, s);
    const u32 t = mem_alloc(600);
    mem_w32(K_MG + 0x14, t);
    mem_w32(t, s + ((u32)(mem_r16s(s + 4))));
    mem_w32(t + 4, s + ((u32)(mem_r16s(s + 6))));
    for (u32 i = 0; i < 4; ++i) {
        const u32 h = s + 2 * i;
        mem_w32(t + 8 + 4 * i, s + ((u32)(mem_r16s(h + 8))));
        mem_w32(t + 24 + 4 * i, s + ((u32)(mem_r16s(h + 16))));
        mem_w32(t + 40 + 4 * i, s + ((u32)(mem_r16s(h + 24))));
        mem_w32(t + 56 + 4 * i, s + ((u32)(mem_r16s(h + 32))));
        mem_w32(t + 328 + 4 * i, s + ((u32)(mem_r16s(h + 168))));
        for (u32 j = 0; j < 16; ++j) {
            mem_w32(t + 72 + 64 * i + 4 * j, s + ((u32)(mem_r16s(s + 32 * i + 2 * j + 40))));
            mem_w16(t + 344 + 32 * i + 2 * j, mem_r16(s + 32 * i + 2 * j + 176));
        }
    }
    for (u32 i = 0; i < 8; ++i) {
        mem_w32(t + 472 + 4 * i, s + ((u32)(mem_r16s(s + 304 + 2 * i))));
        mem_w32(t + 504 + 4 * i, s + ((u32)(mem_r16s(s + 320 + 2 * i))));
    }
    for (u32 i = 0; i < 4; ++i) {
        mem_w32(t + 536 + 4 * i, s + ((u32)(mem_r16s(s + 336 + 2 * i))));
        mem_w32(t + 552 + 4 * i, s + ((u32)(mem_r16s(s + 344 + 2 * i))));
    }
    for (u32 i = 0; i < 4; ++i) {
        mem_w32(t + 568 + 4 * i, s + ((u32)(mem_r16s(s + 352 + 2 * i))));
        mem_w32(t + 584 + 4 * i, s + ((u32)(mem_r16s(s + 360 + 2 * i))));
    }
    const u32 air = mem_r32(K_MG + 0x60), gnd = mem_r32(K_MG + 0x64);
    for (s32 i = 0; i < mem_r32s(mem_r32(K_MG + 0x20) + 368); ++i) {
        const u32 h = mem_r32(K_MG + 0x20) + 372 + 4 * ((u32)(i));
        const u32 who = mem_r8(h), kind = mem_r8(h + 1);
        const u32 at = s + ((u32)(mem_r16s(h + 2)));
        u32 off;
        if (kind == 1) off = 0;
        else if (kind == 2) off = 4;
        else if (kind == 4) off = 8;
        else continue;
        if (who >= 32) mem_w32(gnd + 40 * (who - 32) + 28 + off, at);
        else mem_w32(air + 64 * who + 52 + off, at);
    }
}

/* 80053BAC */
void mission_state_init(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 file = mem_r32(K_MSN_FILE);
    mem_w32(K_MG + 0x18, file + mem_r32(file + 16));
    const u32 s = mem_alloc(64);
    mem_w32(K_MG + 0x1C, s);
    mem_w8(s + 10, 0);
    mem_w32(s, 0);
    mem_w32(s + 4, 0);
    mem_w16(s + 8, 0);
    mem_w8(s + 11, 0);
    mem_w8(s + 28, 0);
    mem_w32(s + 12, 0);
    mem_w32(s + 16, 0);
    mem_w32(s + 20, 0);
    mem_w8(s + 29, 0);
    mem_w16(s + 24, 0);
    mem_w16(s + 26, 0);
    for (u32 k = 30; k <= 42; ++k) mem_w8(s + k, 0);
    mem_w8(s + 61, 0);
    mem_w8(s + 43, 0xFF);
    mem_w8(s + 44, demo_stream(((u32)(mem_r16s(mem_r32(G_SCENE) + 908)))));
    for (u32 k = 45; k <= 49; ++k) mem_w8(s + k, 0);
    mem_w8(s + 52, 0);
    mem_w16(s + 50, 0);
    for (u32 k = 53; k <= 55; ++k) mem_w8(s + k, 0);
    mem_w8(s + 60, 0);
    mem_w16(s + 56, 0);
    mem_w16(s + 58, 0);
    mem_w8(s + 62, 0);
    mem_w8(s + 63, 0);
    msn_vm_exec(mem_r32(mem_r32(K_MG + 0x14)));
}

/* 8002CBCC */
void kcd_voice_reset(void)
{
    
    mem_w8(0x800BCE96u, 0);
    mem_w8(0x800BCE95u, 0);
    mem_w8(0x800BCE94u, 0);
    mem_w8(0x800BCE8Fu, 0);
    mem_w8(0x800BCE8Eu, 0);
    mem_w32(0x800BCE88u, 0x800C57E0u);
    for (u32 i = 0; i < 3; ++i) {
        const u32 b = mem_r32(0x800BCE88u);
        mem_w8(b + i + 4, 0);
        mem_w8(b + i + 7, 0);
        mem_w16(b + 2 * i + 10, 0);
    }
    const u32 b = mem_r32(0x800BCE88u);
    mem_w16(b + 30, 0x4A16);
    mem_w16(b + 28, 58);
}

/* 80056198 */
void radio_setup(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 file = mem_r32(K_MSN_FILE);
    const u32 r = file + mem_r32(file + 20);
    const u32 n = mem_r32(r);
    mem_w32(0x800BD034u, r + 4);
    mem_w32(0x800BD024u, n);
    mem_w32(0x800BD02Cu, r + 4 * (n + 1));
    const u32 st = mem_alloc(24);
    mem_w32(0x800BD020u, st);
    mem_w32(st, 0xFF);
    for (u32 i = 0; i < 4; ++i) {
        mem_w8(mem_r32(0x800BD020u) + i + 20, 0xFF);
        mem_w16(mem_r32(0x800BD020u) + 2 * i + 12, 0);
        mem_w16(mem_r32(0x800BD020u) + 2 * i + 4, 0);
    }
    radio_script_alloc();
    mem_w32(0x800BD028u, 0);
}

/* 8004856C */
void flight_log_init(void)
{
    
    const u32 sc = mem_r32(G_SCENE);
    const u32 a = sc + 0x3B8;
    mem_w8(a, 0);
    mem_w8(a + 1, 0);
    mem_w16(a + 2, 0);
    mem_w8(a + 4, mem_r8(sc + SC_MISSION));
    mem_w8(a + 11, 4);
    mem_w8(a + 10, 0);
    mem_w8(a + 5, mem_r8(mem_r32(G_SCENE) + SC_MISSION));
    mem_w16(a + 8, 0);
    mem_w8(mem_r32(G_SCENE) + 0x956, 0);
    const u32 pos = slot(0) + 8;
    u32 cell(s32 v) {
        s32 c = ((v >> 12) + 0x40000) >> 11;
        if (c < 0) c = 0;
        if (c >= 256) c = 0xFF;
        return ((u32)(c));
    }
    mem_w8(a + 12 + 2 * ((u32)(mem_r16s(a + 8))), cell(mem_r32s(pos)));
    mem_w8(a + 13 + 2 * ((u32)(mem_r16s(a + 8))), cell(mem_r32s(pos + 8)));
}

/* 8004D800 */
void relation_reset(u32 i)
{
    
    const u32 r = mem_r32(G_RELATION + 4 * i);
    mem_w32(r, 0);
    mem_w32(r + 4, 0x100000);
    mem_w32(r + 16, 0);
    mem_w32(r + 12, 0);
    mem_w32(r + 8, 0);
    mem_w16(r + 24, 0);
    mem_w16(r + 26, 0);
    mem_w16(r + 28, 0);
    mem_w16(r + 30, 0);
    mem_w32(r + 32, 0);
    mem_w32(r + 36, 0);
}

/* 80038A6C */
void air_units_init(void)
{
    
    GUEST_FRAME(f, 0x18);
    air_units_setup();
    extra_begins();
    free_flight_alone();
    const u32 p = slot(0);
    mem_w8(p + 4, 0);
    mem_w32(p, 0x1C240);
    mem_w32(p + 8, 0);
    mem_w32(p + 12, 0xFFB50000u);
    mem_w32(p + 16, 0);
    mem_w16(p + 24, 0);
    mem_w16(p + 26, 0);
    mem_w16(p + 28, 0);
    mem_w32(slot(1), 1);
}

/* 8004D84C */
void air_units_setup(void)
{
    
    GUEST_FRAME(f, 0x38);
    for (u32 i = 2; i < 32; ++i) {
        mem_w32(slot(i), i);
        mem_w32(G_SLOT_FLAGS + 4 * i, 0);
    }
    for (u32 i = 2; i < mem_r8(K_MG + 0x50); ++i) {
        mem_w32(K_RADAR_BLIPS + 4 * i, mem_alloc(12));
        mem_w32(G_RELATION + 4 * i, mem_alloc(40));
        air_unit_setup(i);
    }
}
void air_unit_setup(u32 i)
{
    mem_w32(slot(i), i);
    mem_w32(G_SLOT_FLAGS + 4 * i, 0);
    {
        const u32 e = slot(i);
        const u32 rec = mem_r32(K_MG + 0x60) + 64 * i;
        const u32 def = mem_r32(rec + 12), hp = mem_r32(rec + 16), ai_def = mem_r32(rec + 48);
        mem_w32(e, mem_r32(e) | 0x4000u);
        relation_reset(i);
        const u32 side = mem_r8(def);
        if (side == 0) mem_w32(e, mem_r32(e) | 0x40u);
        else if (side == 1) mem_w32(e, mem_r32(e) | 0x80u);
        else if (side == 2) mem_w32(e, mem_r32(e) | 0x100u);
        mem_w8(e + 4, mem_r8(def + 2));
        mem_w16(e + 0x4E, mem_r16(hp));
        mem_w16(e + 0x48, mem_r8(def + 1));
        for (u32 k = 0; k < 24; k += 4) mem_w32(e + 8 + k, mem_r32(def + 4 + k));
        mem_w32(mem_r32(G_RELATION + 4 * i) + 4, ((u32)(vec_distance(e + 8, slot(0) + 8))));
        mem_w32(e + 0x20, 0);
        mem_w32(e + 0x24, 0);
        const u32 a0 = mem_r32(mem_r32(mem_r32(K_MG + 0x60) + 64 * i + 0x14) + 4);
        mem_w16(e + 0x30, 0);
        mem_w16(e + 0x32, 0);
        mem_w16(e + 0x34, 0);
        mem_w32(e + 0x38, 0);
        mem_w32(e + 0x3C, 0);
        mem_w32(e + 0x40, 0);
        mem_w32(e + 0x54, 0x80200000u);
        mem_w32(e + 0x28, a0);
        const u32 ai = mem_r32(G_AI_INFO) + 184 * i;
        mem_w32(ai, 0);
        mem_w8(ai + 0x1D, 0);
        mem_w8(ai + 0x1E, 0);
        mem_w32(ai + 0x38, 0);
        mem_w8(ai + 0x1C, mem_r8(ai_def));
        mem_w8(ai + 0x1F, mem_r8(ai_def + 1));
        for (u32 k = 0; k < 16; k += 4) mem_w32(ai + 0x20 + k, mem_r32(ai_def + 8 + k));
        mem_w32(ai + 0x30, mem_r32(ai_def + 0x18));
        mem_w32(ai + 0x34, mem_r32(ai_def + 0x1C));
        mem_w8(ai + 0x3C, 0xFF);
        mem_w8(ai + 0x3D, 0xFF);
        mem_w8(ai + 0x3E, 0);
        mem_w16(ai + 0x40, 0);
        mem_w8(ai + 0x62, 0xFF);
        mem_w8(ai + 0x63, 0xFF);
        mem_w8(ai + 0x64, 0);
        mem_w8(ai + 0x3F, 0xFF);
        mem_w8(ai + 0x60, 0xFF);
        mem_w8(ai + 0x61, 0);
        for (size_t _i6 = 0; _i6 < 8; ++_i6) { const u32 k = ((const u32[]){0x66u, 0xB6u, 4u, 6u, 8u, 0x80u, 0x82u, 0x84u})[_i6]; mem_w16(ai + k, 0); }
        for (size_t _i7 = 0; _i7 < 3; ++_i7) { const u32 k = ((const u32[]){0xCu, 0x10u, 0x14u})[_i7]; mem_w32(ai + k, 0); }
    }
}

/* 8004E3A8 */
void ground_units_setup(void)
{
    
    GUEST_FRAME(g2, 0x38);
    for (u32 i = 0; i < 32; ++i) {
        mem_w32(mem_r32(mem_r32(G_GROUND_SLOTS) + 4 * i), 32 + i);
        mem_w32(G_SLOT_FLAGS + 0x80 + 4 * i, 0);
    }
    for (u32 i = 0; i < mem_r8(K_MG + 0x58); ++i) {
        mem_w32(K_RADAR_BLIPS + 0x80 + 4 * i, mem_alloc(12));
        mem_w32(G_RELATION + 0x80 + 4 * i, mem_alloc(40));
        ground_unit_setup(i);
    }
}
void ground_unit_setup(u32 i)
{
    mem_w32(mem_r32(mem_r32(G_GROUND_SLOTS) + 4 * i), 32 + i);
    mem_w32(G_SLOT_FLAGS + 0x80 + 4 * i, 0);
    {
        const u32 e = mem_r32(mem_r32(G_GROUND_SLOTS) + 4 * i);
        const u32 rec = mem_r32(K_MG + 0x64) + 40 * i;
        const u32 def = mem_r32(rec + 8), hp = mem_r32(rec + 12);
        mem_w32(e, mem_r32(e) | 0x4000u);
        relation_reset(32 + i);
        const u32 side = mem_r8(def);
        if (side == 0) mem_w32(e, mem_r32(e) | 0x40u);
        else if (side == 1) mem_w32(e, mem_r32(e) | 0x80u);
        else if (side == 2) mem_w32(e, mem_r32(e) | 0x100u);
        mem_w32(e + 0x54, 0);
        mem_w8(e + 5, 0);
        for (u32 k = 0; k < 24; k += 4) mem_w32(e + 8 + k, mem_r32(def + 4 + k));
        const u32 t = mem_r8(def + 2);
        mem_w8(e + 4, t == 0xFF ? 0u : t);
        if (mem_r8(def + 0x1F) == 1) mem_w8(e + 5, mem_r8(e + 5) | 2u);
        mem_w16(e + 6, 0);
        mem_w16(e + 0x48, mem_r8(def + 1));
        const u32 h = mem_r16(hp);
        for (size_t _i8 = 0; _i8 < 6; ++_i8) { const u32 k = ((const u32[]){0x20u, 0x24u, 0x28u, 0x38u, 0x3Cu, 0x40u})[_i8]; mem_w32(e + k, 0); }
        mem_w16(e + 0x30, 0);
        mem_w16(e + 0x32, 0);
        mem_w16(e + 0x34, 0);
        mem_w32(e + 0x54, 0x80000000u);
        mem_w16(e + 0x4E, h);
        mem_w32(mem_r32(G_RELATION + 0x80 + 4 * i) + 4, ((u32)(vec_distance(e + 8, slot(0) + 8))));
        mem_w8(e + 0x58, 0);
        mem_w8(e + 0x59, 0);
        mem_w8(e + 0x5A, 0);
        mem_w8(e + 0x5B, 0xFF);
        mem_w32(e + 0x5C, 0);
        mem_w32(e + 0x60, 0);
        mem_w32(e + 0x64, 0);
        mem_w32(e + 0x68, 1);
    }
}

/* 80045FF0 */
void pairs_reset(void)
{
    
    for (u32 i = 0; i < 64; ++i) {
        const u32 p = G_PAIRS + 4 * i;
        mem_w8(p, 0);
        mem_w8(p + 3, 0xFF);
        mem_w8(p + 2, 0xFF);
        mem_w8(p + 1, 0xFF);
    }
    mem_w8(G_PAIRS, 0xFF);
}

/* 80038AF4 */
void view_attach_player(u32 v)
{
    
    mem_w32(v, mem_r32(v) | 0x100u);
    mem_w32(v + 56, 0);
    mem_w32(v + 60, 0);
    mem_w32(v + 64, 0);
    mem_w16(v + 72, 0);
    mem_w16(v + 74, 0);
    mem_w16(v + 76, 0);
    mem_w32(v + 52, slot(0) + 8);
}

/* 80048BDC */
void lock_target_reset(void)
{
    
    mem_w16(0x800C7194u, 1);
    mem_w32(0x800C7190u, 0);
    mem_w8(0x800C7199u, 0xFF);
    mem_w16(0x800C7196u, 0xFFFF);
    mem_w8(0x800C7198u, 0xFF);
    mem_w8(0x800C719Au, 0);
}
