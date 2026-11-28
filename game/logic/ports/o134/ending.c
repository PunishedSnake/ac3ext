/*
 * ports/o134/ending.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/ending.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_WORK (0x800BD050u)
#define K_PLAYER (0x800BD054u)

#define K_DISPLAY (0x800BCE48u)
#define K_MOVIES (0x800BCD94u)

#define K_PRESSED (0x12C)

static u32 scene(void)
{ return mem_r32(G_SCENE); }

static u32 work(void)
{ return mem_r32(K_WORK); }

static u32 player(void)
{ return mem_r32(K_PLAYER); }

static u32 cue_record(u32 p, u32 bank, u32 cue)
{ return p + 70 * bank + 14 * cue; }

static void link_fresh(u32 ot, u32 p, u32 words)
{
    mem_w32(p, mem_r32(ot) | (words << 24));
    mem_w32(ot, (p << 8) >> 8);
}

static void link_mode(u32 ot, u32 p, u32 mode)
{
    mem_w8(p + 3, 1);
    mem_w32(p + 4, mode);
    mem_w32(p, (mem_r32(p) & 0xFF000000u) | (mem_r32(ot) & 0xFFFFFFu));
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (p & 0xFFFFFFu));
}

static u32 pair(u32 high, u32 low)
{ return (high << 16) | ((u32)(((s32)(((s16)(low)))))); }

static u32 grey(u32 c)
{ return (c << 16) | (c << 8) | c; }

/* 8011B328 */
u32 o3_block_reset(u32 b)
{
    
    mem_w16(b + 4, 0x10);
    mem_w16(b + 6, 0x18);
    mem_w8(b + 0xC, 0x80);
    mem_w8(b + 0xD, 0x80);
    mem_w8(b + 0xE, 0x80);
    mem_w16(b, 0);
    mem_w16(b + 2, 0);
    mem_w8(b + 0xF, 0x60);
    mem_w32(b + 0x10, 0);
    mem_w32(b + 0x2D0, 0);
    mem_w32(b + 0x2D4, 0);
    mem_w8(b + 0x2D8, 0);
    mem_w32(b + 0x2DC, 0);
    mem_w32(b + 0x2E0, 0);
    for (u32 i = 0; i < 100; ++i) {
        mem_w16(b + 0x1A4 + 2 * i, 0);
        mem_w8(b + 0x26C + i, 0);
    }
    mem_w32(b + 0x2E4, 0);
    return 0;
}

/* 8011B39C */
u32 o3_credits_setup(u32 t)
{
    
    GUEST_FRAME(frame, 0x12D0);
    const u32 table = FRAME_AT(frame, 0);
    for (u32 k = 0; k < 0x128A; k += 2) mem_w16(table + k, mem_r16(0x80119FCCu + k));
    for (u32 k = 0; k < 0x1A; k += 2) mem_w16(FRAME_AT(frame, 0x1290) + k, mem_r16(0x8011B258u + k));
    for (u32 k = 0; k < 0x1A; k += 2) mem_w16(FRAME_AT(frame, 0x12B0) + k, mem_r16(0x8011B274u + k));
    mem_w16(t + 0x1532, 0);
    mem_w16(t + 0x1534, 0);
    static const u32 kPages[13] = {0x27, 0x2A, 0x2B, 0x2C, 0x3B, 0x37, 0x3A, 0x2D, 0x2E, 0x3C, 0x2F, 0x3D, 0x3E};
    for (u32 i = 0; i < 339; ++i) {
        const u32 e = table + 14 * i;
        mem_w32(t + 4 * i, ((u32)(mem_r16s(e))));
        mem_w32(t + 4 * i + 0x54C, ((u32)(mem_r16s(e + 2) + 0x2A8)));
        mem_w16(t + 2 * i + 0xA98, mem_r16(e + 4));
        mem_w16(t + 2 * i + 0xD3E, mem_r16(e + 6));
        mem_w8(t + i + 0xFE4, mem_r8(e + 0xA));
        mem_w8(t + i + 0x1137, mem_r8(e + 0xC));
        mem_w16(t + 0x1530, (mem_r16(0x8011E8F8u) << 6) | ((((u32)(mem_r32s(0x8011E8F4u) >> 4))) & 0x3Fu));
        const u32 page = ((u32)(mem_r16s(e + 8)));
        if (page < 13) mem_w16(t + 2 * i + 0x128A, kPages[page]);
    }
    mem_w32(t + 0x1538, 0);
    return 0;
}

/* 8011B690 */
u32 o3_pictures_upload(void)
{
    
    GUEST_FRAME(frame, 0x18);
    static const u32 kSize[18] = {0x8011E85Cu, 0x8011E86Cu, 0x8011E87Cu, 0x8011E88Cu, 0x8011E89Cu, 0x8011E8ACu,
                                      0x8011E8BCu, 0x8011E8D4u, 0x8011E8E4u, 0x8011E8FCu, 0x8011E90Cu, 0x8011E91Cu,
                                      0x8011E92Cu, 0x8011E93Cu, 0x8011E94Cu, 0x8011E95Cu, 0x8011E96Cu, 0x8011E97Cu};
    static const u32 kData[18] = {0x800CBFECu, 0x800CFBECu, 0x800D37ECu, 0x800D73ECu, 0x800DAFECu, 0x800E27ECu,
                                      0x800EA00Cu, 0x800F180Cu, 0x800F902Cu, 0x8010082Cu, 0x8010802Cu, 0x8010F82Cu,
                                      0x8011702Cu, 0x80117A4Cu, 0x801181CCu, 0x801189CCu, 0x801191CCu, 0x801195CCu};
    const u32 kRects = 0x8011E99Cu;
    for (u32 i = 0; i < 18; ++i) {
        const u32 s = kSize[i], r = kRects + 8 * i;
        mem_w16(r, mem_r16(s + 8));
        mem_w16(r + 2, mem_r16(s + 0xC));
        mem_w16(r + 4, mem_r16(s));
        mem_w16(r + 6, mem_r16(s + 4));
        psx_load_image(r, kData[i]);
    }
    const u32 r = kRects + 0x90;
    mem_w16(r + 4, 0x10);
    mem_w16(r + 6, 1);
    mem_w16(r, mem_r16(0x8011E8F4u));
    mem_w16(r + 2, mem_r16(0x8011E8F8u));
    psx_load_image(r, 0x800F900Cu);
    return 0;
}

/* 8011BB7C */
u32 o3_phase0(void)
{
    
    GUEST_FRAME(frame, 0x40);
    if (!mem_r32(scene() + 4)) return 0;
    const u32 d = mem_r32(K_DISPLAY);
    mem_w8(d + 0x10, 0);
    mem_w32(d + 4, 1);
    mem_w32(d + 0x14, 0);
    mem_w8(mem_r32(K_DISPLAY) + 0x11, 0);
    mem_w8(mem_r32(K_DISPLAY) + 0x12, 0);
    mem_w32(mem_r32(K_DISPLAY), mem_r32(mem_r32(K_DISPLAY)) | 9u);
    mem_w32(scene(), mem_r32(scene()) | 0x10000000u);
    mem_w32(K_WORK, mem_alloc(0x1894));
    mem_w32(work() + 4, mem_alloc(0x2000));
    mem_w32(work() + 8, mem_alloc(0x2000));
    {
        const u32 w = work();
        mem_w16(w + 0x54, 0x140);
        mem_w32(w, 0);
        mem_w16(w + 0x56, 0xF0);
        mem_w32(w + 0x5C, 0);
        mem_w32(w + 0x58, ((u32)(mem_r16s(mem_r32(K_MOVIES) + 0xF0))));
    }
    const u32 rect = FRAME_AT(frame, 0x10), screen = FRAME_AT(frame, 0x18);
    mem_w32(rect, mem_r32(0x8011B2C8u));
    mem_w32(rect + 4, mem_r32(0x8011B2CCu));
    mem_w32(work() + 0x60, mem_alloc(0x28000));
    psx_store_image(rect, mem_r32(work() + 0x60));
    mem_w16(rect, 0x1E0);
    mem_w16(rect + 2, 0x100);
    mem_w16(rect + 4, 0x60);
    mem_w16(rect + 6, 0x100);
    mem_w32(work() + 0x64, mem_alloc(0xC000));
    psx_store_image(rect, mem_r32(work() + 0x64));
    mem_w16(screen, 0);
    mem_w16(screen + 2, 0);
    mem_w16(screen + 4, 0x1E0);
    mem_w16(screen + 6, 0xF0);
    psx_clear_image(screen, 0, 0, 0);
    mem_w16(screen, 0);
    mem_w16(screen + 2, 0x100);
    psx_clear_image(screen, 0, 0, 0);
    o3_pictures_upload();
    {
        const u32 w = work();
        mem_w32(w + 0x68, 1);
        mem_w32(w + 0x1890, mem_r32(scene() + 0x24));
        o3_block_reset(w + 0x6C);
    }
    o3_credits_setup(work() + 0x354);
    return 0x4000000;
}

/* 8011C05C */
u32 o3_player_open(u32 id, u32 mode, u32 base, u32 size)
{
    
    GUEST_FRAME(frame, 0x38);
    mem_w32(K_PLAYER, base);
    const u32 ring = base + 0xD8, words = (size + 3) >> 2 << 2;
    const u32 d = FRAME_AT(frame, 0x10);
    mem_w32(d + 0xC, ring);
    mem_w32(d + 4, id);
    mem_w32(d + 8, words);
    mem_w32(d, mode);
    o3_player_reset(d);
    cd_reset(0, 0);
    return ring + words;
}

/* 8011C100 */
u32 o3_player_reset(u32 d)
{
    
    const u32 p = player();
    mem_w32(p + 0xCC, mem_r32(d + 4));
    mem_w32(p + 0xD0, mem_r32(d + 8));
    mem_w32(p + 0xD4, mem_r32(d + 0xC));
    mem_w8(p + 0xA1, mem_r8(d));
    for (size_t _i1 = 0; _i1 < 5; ++_i1) { const u32 o = ((const u32[]){0x9Eu, 0x9Fu, 0xA0u, 0xAu, 0x1u})[_i1]; mem_w8(player() + o, 0); }
    mem_w32(player() + 0xC, 0);
    mem_w32(player() + 4, 0);
    mem_w8(player(), 0);
    mem_w8(player() + 0x10, 0);
    mem_w16(player() + 8, 0);
    mem_w8(player() + 0x10, 0);
    for (u32 bank = 0; bank < 2; ++bank)
        for (u32 cue = 0; cue < 5; ++cue) {
            const u32 c = cue_record(player(), bank, cue);
            mem_w8(c + 0x12, 0);
            mem_w16(c + 0x14, 0);
            mem_w16(c + 0x16, 0);
            for (u32 k = 0; k < 4; ++k) mem_w16(c + 0x18 + 2 * k, 0xFFFF);
        }
    for (u32 bank = 0; bank < 2; ++bank)
        for (u32 k = 0; k < 20; ++k) mem_w8(player() + 0xA2 + 20 * bank + k, 0);
    return 0;
}

/* 8011C260 */
u32 o3_player_request(void)
{
    
    GUEST_FRAME(frame, 0x20);
    const u32 p = player();
    mem_w32(FRAME_AT(frame, 0x10), 0x8011C2A0u);
    return kcd_request_video(mem_r32(p + 0xCC), mem_r32(p + 0xD4), mem_r32(p + 0xD0), 0x2000, 0x8011C2A0u);
}

/* 8011C2A0 */
u32 o3_player_done(void)
{
    
    mem_w8(player() + 0xA0, 1);
    return 1;
}

/* 8011C2B4 */
u32 o3_player_stop(void)
{
    
    GUEST_FRAME(frame, 0x18);
    cd_reset(0, 0);
    return 1;
}

/* 8011C2D8 */
u32 o3_player_first(void)
{
    
    return mem_r8(player() + 0x9E) < 1 ? 1u : 0u;
}

/* 8011C2F0 */
u32 o3_player_wait(u32 once)
{
    
    GUEST_FRAME(frame, 0x28);
    if (once) return o3_sector(player()) ? 1u : 0u;
    const u32 count = FRAME_AT(frame, 0x10);
    mem_w32(count, 0x78);
    do {
        if (o3_sector(player())) return 1;
        kcd_pump();
        psx_vsync(0);
        mem_w32(count, mem_r32(count) - 1);
    } while (mem_r32s(count) >= 0);
    mem_w8(player() + 0xA0, 1);
    return 1;
}

/* 8011C39C */
u32 o3_sector(u32 p)
{
    
    GUEST_FRAME(frame, 0x28);
    const u32 data_at = FRAME_AT(frame, 0x10), sector_at = FRAME_AT(frame, 0x14);
    if (kcd_ring_get(data_at, sector_at)) return 0;
    
    u32 sector(void) { return mem_r32(sector_at); }
    if (!mem_r16(sector() + 6)) mem_w8(p + 0xA0, 1);
    const u32 flags = mem_r8(sector() + 0xC), last = mem_r8(sector() + 0xD), strip = mem_r8(sector() + 0xF);
    const u32 base_cue = mem_r8(sector() + 0x13) & 0xFu;
    if (!strip) {
        for (u32 k = 0, at = mem_r32(data_at) + 0x14; k < 256; ++k, at += 2)
            if (mem_r16s(at)) mem_w16(at, mem_r16(at) | 0x8000u);
    } else {
        const u32 data = mem_r32(data_at);
        for (s32 i = 0; i < 5158; ++i) {
            const s32 skip = ((s16)(i / 573));
            mem_w32(data + 4 * ((u32)(i)), mem_r32(data + 4 * ((u32)(i + skip))));
        }
    }
    
    u32 record(u32 cue) { return cue_record(p, mem_r8(p + 0x9E), cue); }
    if (strip == base_cue + 7) {
        mem_w8(p + 0x9E, mem_r8(p + 0x9E) < 1 ? 1 : 0);
        if (last == 1) mem_w8(p + 0x9E, 0);
        for (u32 cue = 0; cue < 5; ++cue) {
            mem_w8(record(cue) + 0x12, 0);
            mem_w16(record(cue) + 0x14, 0xFFFF);
            mem_w16(record(cue) + 0x16, 0xFFFF);
            for (u32 k = 0; k < 4; ++k) mem_w16(record(cue) + 0x18 + 2 * k, 0);
        }
    }
    if (strip - 2u < 16u) {
        const u32 c = strip - 2, at = p + 20 * mem_r8(p + 0x9E) + 0xB1 - c;
        mem_w8(at, mem_r8(sector() + 0x13) >> 4);
        if (c < 4) mem_w8(at + 4, mem_r8(sector() + 0x13) >> 4);
    }
    {
        const u32 s = sector(), cue = mem_r8(s + 0x10);
        if ((cue & 0xFu) == 1) {
            const u32 k = cue >> 4;
            mem_w8(record(k) + 0x12, mem_r8(s + 0x11) & 0xFu);
            mem_w16(record(k) + 0x14, mem_r16(s + 0x14));
            mem_w16(record(k) + 0x16, mem_r16(s + 0x16));
            for (u32 j = 0; j < 4; ++j) mem_w16(record(k) + 0x18 + 2 * j, mem_r16(s + 0x18 + 2 * j));
        }
    }
    if (!(flags & 0xFu)) {
        const u32 kRects = 0x8011EA4Cu, kSources = 0x8011EA9Cu;
        const u32 rect = kRects + 8 * strip;
        if (strip) {
            const s32 x0 = mem_r8(p + 0x9E) ? 0x200 : 0x140, n = ((s32)(strip)) - 1, row = n >> 2;
            mem_w16(rect, ((u32)(x0 - 40 * (n - 4 * row - 3))));
            mem_w16(rect + 2, ((u32)(-240 * (row - 1))));
            mem_w16(rect + 4, 0x28);
            mem_w16(rect + 6, 0xF0);
        } else {
            mem_w16(rect, 0);
            mem_w16(rect + 4, 0x100);
            mem_w16(rect + 6, 1);
            mem_w16(rect + 2, mem_r8(p + 0x9E) ? 0x1FFu : 0x1FEu);
        }
        mem_w32(kSources + 4 * strip, mem_r32(data_at) + 0x14);
        psx_load_image(rect, mem_r32(data_at) + 0x14);
    }
    if ((flags >> 4) == 1) mem_w8(p, last == 1 ? 2 : 1);
    kcd_ring_free(mem_r32(sector_at));
    return 1;
}

/* 8011D59C */
u32 o3_movie_tiles(u32 p, u32 pk, u32 ot)
{
    
    GUEST_FRAME(frame, 8);
    const u32 effect = mem_r8(p + 0xA);
    s32 level = 0x80;
    if (effect == 4 || effect == 5) {
        const u32 c = cue_record(p, mem_r8(p + 0x9F), mem_r8(p + 0x10));
        const s32 length = mem_r16s(c + 0x16) - mem_r16s(c + 0x14), t = ((s32)(mem_r32(p + 0xC) << 7));
        s32 v = effect == 4 ? ((s32)(wrap_div(wrap_neg(t), length).lo)) + 0x80
                            : ((s32)(wrap_div(t, length).lo));
        v = ((s16)(v));
        level = v > 128 ? 128 : v < 0 ? 0 : v;
    }
    const u32 colour = grey(((u32)(level)));
    typedef struct Tile {
    u32 w, h, x, y, page0, page1;
} Tile;
    static const Tile kTiles[4] = {{0x100, 0x100, 0, 0, 0x85, 0x88}, {0x40, 0x100, 0x100, 0, 0x87, 0x8A},
                                       {0x100, 0xE0, 0, 0x100, 0x95, 0x98}, {0x40, 0xE0, 0x100, 0x100, 0x97, 0x9A}};
    for (u32 t = 0; t < 4; ++t, pk += 24) {
        const Tile tile = kTiles[t];
        const bool second = mem_r8(p + 0x9F) != 0;
        mem_w32(pk + 4, second ? tile.page1 : tile.page0);
        mem_w32(pk + 0xC, pair(tile.y, tile.x));
        mem_w32(pk + 0x10, (second ? 0x7FC0u : 0x7F80u) << 16);
        mem_w32(pk + 8, colour);
        mem_w8(pk + 0xB, 0x64);
        mem_w32(pk + 0x14, pair(tile.h, tile.w));
        mem_w8(pk + 7, 0xE1);
        mem_w8(pk + 6, 0);
        const u32 entry = ot + (mem_r16s(p + 8) == 0x17 ? 8u : 0x10u);
        mem_w32(pk, mem_r32(entry) | 0x5000000u);
        mem_w32(entry, pk & 0xFFFFFFu);
    }
    return pk;
}

/* 8011D474 */
u32 o3_cue(u32 p, u32 pk, u32 ot)
{
    
    GUEST_FRAME(frame, 0x18);
    {
        const u32 c = cue_record(p, mem_r8(p + 0x9F), mem_r8(p + 0x10));
        if (mem_r32(p + 4) == ((u32)(mem_r16s(c + 0x16) + mem_r16s(c + 0x1E)))) {
            mem_w8(p + 0xA, 0);
            mem_w32(p + 0xC, 0);
            mem_w8(p + 0x10, mem_r8(p + 0x10) + 1);
        }
    }
    {
        const u32 c = cue_record(p, mem_r8(p + 0x9F), mem_r8(p + 0x10));
        if (mem_r32(p + 4) == ((u32)(mem_r16s(c + 0x14)))) {
            mem_w32(p + 0xC, 0);
            mem_w8(p + 0xA, mem_r8(c + 0x12));
        }
    }
    const u32 effect = mem_r8(p + 0xA);
    if (effect >= 6) return pk;
    pk = o3_movie_tiles(p, pk, ot);
    if (effect) mem_w32(p + 0xC, mem_r32(p + 0xC) + 1);
    return pk;
}

/* 8011D8F4 */
u32 o3_trail(u32 b, u32 ot, u32 pk)
{
    
    GUEST_FRAME(frame, 0x20);
    const u32 local = FRAME_AT(frame, 0);
    mem_w32(local, 0x30FC);
    mem_w32(local + 4, 0x3AC0);
    mem_w16(local + 8, 0x136);
    mem_w16(local + 0xA, 0xFFE0);
    mem_w16(local + 0x10, 0xB4);
    mem_w16(local + 0x12, 0x50);
    
    u32 segment(void) { return mem_r32(b + 0x10); }
    
    s32 clock(void) { return mem_r32s(b + 0x2E4); }
    
    s32 start(void) { return mem_r32s(local + 8 * segment()); }
    
    s32 end(void) { return mem_r32s(local + 8 * segment() + 4); }
    
    void add_point(u32 brightness) {
        const u32 x = mem_r16(b), n = mem_r32(b + 0x2D0) + 1;
        mem_w32(b + 0x2D0, n);
        mem_w16(b + 0x14 + 2 * n, x);
        mem_w16(b + 0xDC + 2 * mem_r32(b + 0x2D0), mem_r16(b + 2));
        mem_w8(b + 0x26C + mem_r32(b + 0x2D0), brightness);
        mem_w16(b + 0x1A4 + 2 * mem_r32(b + 0x2D0), 1);
    }
    if (!(clock() < start()) && clock() < end()) {
        const u32 k = segment(), xs = local + 8 + 4 * k, ys = local + 0x10 + 4 * k;
        const u32 time = local + 8 * k;
        const s32 span = ((s16)(mem_r16(time + 4) - mem_r16(time)));
        const s32 dx = ((s16)(mem_r16(xs + 2) - mem_r16(xs))), dy = ((s16)(mem_r16(ys + 2) - mem_r16(ys)));
        const s32 elapsed = ((s16)(mem_r16(b + 0x2E4) - mem_r16(time)));
        if (elapsed == 0x41A) {
            mem_w8(b + 0x2D8, 1);
            mem_w32(b + 0x2DC, mem_r32(b + 0x2E4));
        }
        const s32 ox = ((s32)(wrap_div(wrap_mul(dx, elapsed), span).lo));
        const s32 oy = ((s32)(wrap_div(wrap_mul(dy, elapsed), span).lo));
        mem_w16(b, mem_r16(local + 8 + 4 * segment()) + ((u32)(ox)));
        mem_w16(b + 2, mem_r16(local + 0x10 + 4 * segment()) + ((u32)(oy)));
        mem_w32(pk + 4, mem_r32(b + 0xC));
        mem_w32(pk + 8, (((u32)(mem_r16s(b + 2))) << 16) | mem_r16(b));
        mem_w32(pk + 0xC, (((u32)(mem_r16s(b + 6))) << 16) | ((u32)(mem_r16s(b + 4))));
        pk += 0x10;
        if (elapsed % 100 == 0 && elapsed != 0) add_point(0x40);
    }
    if (clock() == start()) {
        mem_w32(b + 0x2D0, 0);
        mem_w32(b + 0x2D4, 1);
        mem_w8(b + 0x2D8, 0);
        mem_w32(b + 0x2DC, 0);
        mem_w16(b + 0x14, mem_r16(local + 8 + 4 * segment()));
        mem_w16(b + 0xDC, mem_r16(local + 0x10 + 4 * segment()));
        mem_w8(b + 0x26C, 0x40);
        mem_w16(b + 0x1A4, 1);
    }
    if (clock() == end()) {
        mem_w32(b + 0x10, segment() + 1);
        if (!mem_r8(b + 0x2D8)) {
            mem_w8(b + 0x2D8, 1);
            mem_w32(b + 0x2DC, mem_r32(b + 0x2E4));
        }
        add_point(0x40);
    }
    if (mem_r8(b + 0x2D8) == 1) {
        const s32 age = clock() - mem_r32s(b + 0x2DC);
        s32 a = age;
        for (s32 i = 0; i < mem_r32s(b + 0x2D4); ++i, a -= 100) {
            s32 v = 0x40 - wrap_mul(a, 61) / 200;
            if (((s16)(v)) < 3) v = 3;
            mem_w8(b + 0x26C + ((u32)(i)), ((u32)(v)));
            if (a >= 100) {
                s32 w = wrap_mul(a - 100, 2) / 100 + 1;
                if (((s16)(w)) >= 4) w = 3;
                mem_w16(b + 0x1A4 + 2 * ((u32)(i)), ((u32)(w)));
            }
        }
        if (age % 100 == 0 && age != 0 && !(mem_r32s(b + 0x2D0) < mem_r32s(b + 0x2D4)))
            mem_w32(b + 0x2D4, mem_r32(b + 0x2D4) + 1);
    }
    
    u32 half(u32 at) { const s32 v = mem_r16s(at); return ((u32)((v + (v < 0 ? 1 : 0)) >> 1)); }
    
    u32 xy(u32 x, u32 y) { return (y << 16) | (x & 0xFFFFu); }
    
    void quad(u32 q, u32 c0, u32 c1) {
        mem_w32(q + 4, c0 | 0x3A000000u);
        mem_w32(q + 0xC, c1);
        mem_w32(q + 0x14, grey(3));
        mem_w32(q + 0x1C, grey(3));
    }
    
    void link_quad(u32 q) {
        mem_w32(q, mem_r32(ot + 0xC) | 0x8000000u);
        mem_w32(ot + 0xC, (q << 8) >> 8);
    }
    u32 q = pk;
    if (!(clock() < start()) && !(end() < clock())) {
        for (u32 side = 0; side < 2; ++side, q += 0x24) {
            const u32 n = mem_r32(b + 0x2D0), hx = half(b + 4), hy = half(b + 6);
            quad(q, grey(0x40), grey(mem_r8(b + 0x26C + n)));
            const u32 cx = mem_r16(b) + hx, cy = mem_r16(b + 2) + hy;
            const u32 px = mem_r16(b + 0x14 + 2 * n) + hx, py = mem_r16(b + 0xDC + 2 * n) + hy;
            mem_w32(q + 8, xy(cx, cy));
            mem_w32(q + 0x10, xy(px, py));
            const u32 w = mem_r16(b + 0x1A4 + 2 * mem_r32(b + 0x2D0));
            if (side == 0) {
                mem_w32(q + 0x18, xy(cx + 1, cy - 1));
                mem_w32(q + 0x20, xy(w + px, py - w));
            } else {
                mem_w32(q + 0x18, xy(cx - 1, cy + 1));
                mem_w32(q + 0x20, xy(px - w, w + py));
            }
            link_quad(q);
        }
    }
    if (mem_r32s(b + 0x2D0) > 0)
        for (s32 i = 0; i < mem_r32s(b + 0x2D0); ++i)
            for (u32 side = 0; side < 2; ++side, q += 0x24) {
                const u32 a = b + 2 * ((u32)(i)), c = a + 2;
                quad(q, grey(mem_r8(b + 0x26C + ((u32)(i)) + 1)), grey(mem_r8(b + 0x26C + ((u32)(i)))));
                const u32 hx = half(b + 4), hy = half(b + 6);
                const u32 x1 = mem_r16(c + 0x14) + hx, y1 = mem_r16(c + 0xDC) + hy, w1 = mem_r16(c + 0x1A4);
                const u32 x0 = mem_r16(a + 0x14) + hx, y0 = mem_r16(a + 0xDC) + hy, w0 = mem_r16(a + 0x1A4);
                mem_w32(q + 8, xy(x1, y1));
                mem_w32(q + 0x10, xy(x0, y0));
                if (side == 0) {
                    mem_w32(q + 0x18, xy(w1 + x1, y1 - w1));
                    mem_w32(q + 0x20, xy(w0 + x0, y0 - w0));
                } else {
                    mem_w32(q + 0x18, xy(x1 - w1, w1 + y1));
                    mem_w32(q + 0x20, xy(x0 - w0, w0 + y0));
                }
                link_quad(q);
            }
    if (mem_r32s(b + 0x2D0) < ((s32)(mem_r8(b + 0x2D8)))) {
        mem_w8(b + 0x2D8, 0);
        mem_w32(b + 0x2DC, 0);
    }
    link_mode(ot + 0xC, q, 0xE1000020u);
    return q + 8;
}

/* 8011E474 */
u32 o3_credits(u32 t, u32 ot, u32 pk)
{
    
    GUEST_FRAME(frame, 0x10);
    mem_w32(0x8011EAC4u, 0x202);
    const u32 step = mem_r8(0x8011EAC4u);
    for (s32 i = mem_r16s(t + 0x1532); i < 338; ++i)
        if (!wrap_div(mem_r32s(t + 0x1538), 2).hi)
            mem_w32(t + 4 * ((u32)(i)) + 0x54C, mem_r32(t + 4 * ((u32)(i)) + 0x54C) - step);
    for (s32 i = mem_r16s(t + 0x1532); i < 338 && mem_r32s(t + 4 * ((u32)(i)) + 0x54C) < 501; ++i)
        mem_w16(t + 0x1534, ((u32)(i)));
    {
        const s32 last = mem_r16s(t + 0x1534);
        /* a line leaves the top at -49 (JP); the LWT credits use -112 (slti at 8011E580) */
        const s32 gone = patched_imm(0x8011E580u, 10, -49);
        if (last > 0)
            for (s32 i = 0; mem_r32s(t + 4 * ((u32)(i)) + 0x54C) < gone;) {
                mem_w16(t + 0x1532, ((u32)(i + 1)));
                if (!(++i < last)) break;
            }
    }
    u32 q = pk;
    for (s32 i = mem_r16s(t + 0x1532); !(mem_r16s(t + 0x1534) < i); ++i, q += 0x1C) {
        const u32 k = ((u32)(i));
        mem_w32(q + 4, 0x66808080u);
        mem_w32(q + 8, pair(mem_r16(t + 4 * k + 0x54C), mem_r16(t + 4 * k)));
        mem_w32(q + 0xC, (mem_r16(t + 0x1530) << 16) | (mem_r8(t + k + 0x1137) << 8) | mem_r8(t + k + 0xFE4));
        mem_w32(q + 0x10, pair(mem_r16(t + 2 * k + 0xD3E), mem_r16(t + 2 * k + 0xA98)));
        link_fresh(ot, q, 4);
        link_mode(ot, q + 0x14, (mem_r16(t + 2 * k + 0x128A) & 0x9FFu) | 0xE1000200u);
    }
    link_mode(ot, q, 0xE1000220u);
    return q + 8;
}

/* 8011CB5C */
u32 o3_frame(void)
{
    
    GUEST_FRAME(frame, 0x28);
    {
        const u32 p = player(), state = mem_r8(p);
        if (state) {
            if (state == 1) {
                mem_w8(p + 0x9F, mem_r8(p + 0x9F) ^ 1);
                mem_w16(player() + 8, mem_r16(player() + 8) + 1);
            } else {
                mem_w8(p + 0x9F, 0);
                mem_w16(player() + 8, 0);
                mem_w8(player() + 1, 1);
                mem_w32(work() + 0x1890, mem_r32(scene() + 0x24));
            }
            mem_w8(player(), 0);
            mem_w32(player() + 4, 0);
            mem_w8(player() + 0x10, 0);
            mem_w8(player() + 0xA, 0);
        }
    }
    
    void sprite(u32 q, u32 i, u32 colour, bool fixed_y) {
        const u32 w = work(), t = w + 0x354;
        mem_w32(q + 4, colour);
        mem_w32(q + 8, fixed_y ? (((u32)(((s32)(((s16)(mem_r16(t + 4 * i))))))) | 0x1900000u)
                             : pair(mem_r16(t + 4 * i + 0x54C), mem_r16(t + 4 * i)));
        mem_w32(q + 0xC, 0x78140000u | (mem_r8(t + i + 0x1137) << 8) | mem_r8(t + i + 0xFE4));
        mem_w32(q + 0x10, pair(mem_r16(t + 2 * i + 0xD3E), mem_r16(t + 2 * i + 0xA98)));
        link_fresh(mem_r32(w + 0x40), q, 4);
        link_mode(mem_r32(work() + 0x40), q + 0x14, (mem_r16(t + 2 * i + 0x128A) & 0x9FFu) | 0xE1000200u);
    }
    
    void banner(u32 q, u32 colour) {
        mem_w32(q + 0x10, 0x140100);
        mem_w32(q + 8, 0xC80020);
        mem_w32(q + 0xC, 0x78141400u);
        mem_w32(q + 4, colour);
        link_fresh(mem_r32(work() + 0x40), q, 4);
        link_mode(mem_r32(work() + 0x40), q + 0x14, 0xE100002Fu);
        mem_w32(work() + 0x3C, q + 0x1C);
    }
    const u32 p = player();
    if (mem_r8(p + 1) == 1) {
        {
            const u32 w = work();
            mem_w32(w + 0x350, mem_r32(scene() + 0x24) - mem_r32(w + 0x1890));
            mem_w32(w + 0x188C, mem_r32(scene() + 0x24) - mem_r32(w + 0x1890));
            mem_w32(w + 0x3C, o3_cue(p, mem_r32(w + 0x3C), mem_r32(w + 0x40)));
        }
        const u32 q = o3_trail(work() + 0x6C, mem_r32(work() + 0x40), mem_r32(work() + 0x3C));
        mem_w32(work() + 0x3C, q);
        if (!(mem_r32s(work() + 0xDE0) < 190)) {
            mem_w32(work() + 0x3C, o3_credits(work() + 0x354, mem_r32(work() + 0x40), q));
        } else if (mem_r16s(player() + 8) < 23) {
            sprite(q, 336, 0x66808080u, false);
            sprite(q + 0x1C, 337, 0x66808080u, false);
            mem_w32(work() + 0x3C, q + 0x38);
        } else if (mem_r32s(player() + 4) < 128) {
            const u32 c = grey((0u - 128u - mem_r8(player() + 4)) & 0xFFu) | 0x66000000u;
            sprite(q, 336, c, false);
            sprite(q + 0x1C, 337, c, false);
            mem_w32(work() + 0x3C, q + 0x38);
        } else {
            const u32 n = mem_r32(player() + 4);
            u32 c = 0;
            if (n - 200u < 0x40u) c = (n - 200u) << 1;
            else if (n - 264u < 0x2C8u) c = 0x80;
            else if (n - 976u < 0x40u) c = 0u - 128u - ((n - 976u) << 1);
            sprite(q, 338, grey(c & 0xFFu) | 0x66000000u, true);
            mem_w32(work() + 0x3C, q + 0x1C);
        }
        if (mem_r16s(player() + 8) == 0 && mem_r32s(player() + 4) < 128)
            banner(mem_r32(work() + 0x3C), grey((0u - 128u - mem_r8(player() + 4)) & 0xFFu) | 0x66000000u);
    } else {
        const u32 n = mem_r32(p + 4);
        u32 colour;
        if (n - 180u < 0x80u) colour = grey((mem_r8(p + 4) + 0x4Cu) & 0xFFu) | 0x66000000u;
        else colour = mem_r32s(p + 4) < 308 ? 0x66000000u : 0x66808080u;
        banner(mem_r32(work() + 0x3C), colour);
    }
    o3_sector(player());
    const u32 q = player();
    mem_w32(q + 4, mem_r32(q + 4) + 1);
    return (mem_r8(q + 0xA0) ^ 1u) < 1 ? 1u : 0u;
}

/* 8011BD94 */
u32 o3_step(void)
{
    
    GUEST_FRAME(frame, 0x38);
    switch (mem_r32(work())) {
    case 0: {
        const u32 base = mem_peek(0);
        const u32 w = work();
        for (u32 k = 0; k < 8; ++k) mem_w32(FRAME_AT(frame, 0x10 + 4 * k), ((u32)(mem_r16s(w + 0x44 + 2 * k))));
        o3_player_open(mem_r32(w + 0x58), mem_r32(w + 0x5C), base, 0xD740);
        o3_player_request();
        mem_w32(work(), 1);
        return 0;
    }
    case 1:
        if (!mem_r32(scene() + 4)) {
            mem_w32(scene() + 4, 0);
            if (o3_player_wait(1)) mem_w32(work(), 2);
            else if (mem_r8(player() + 0xA0) == 1) mem_w32(work(), 3);
        }
        mem_w32(player() + 4, mem_r32(player() + 4) + 1);
        return 0;
    case 2:
        if (mem_r32(scene() + K_PRESSED) & 0x40) mem_w8(player() + 0xA0, 1);
        if (o3_frame()) mem_w32(work(), 3);
        return 0;
    case 3: {
        o3_player_stop();
        o3_player_first();
        const u32 r = 0x8011EA3Cu;
        mem_w16(r, 0);
        mem_w16(r + 4, 0x140);
        mem_w16(r + 2, 0);
        mem_w16(r + 6, 0xF0);
        psx_clear_image(r, 0, 0, 0);
        if (!mem_r32(scene() + 4)) mem_w32(work(), 4);
        return 0;
    }
    case 4: {
        o3_player_first();
        const u32 r = 0x8011EA44u;
        mem_w16(r, 0);
        mem_w16(r + 4, 0x140);
        mem_w16(r + 2, 0);
        mem_w16(r + 6, 0xF0);
        psx_clear_image(r, 0, 0, 0);
        mem_w32(work(), 5);
        return 0;
    }
    case 5: {
        mem_w32(scene(), mem_r32(scene()) & 0xEFFFFFFFu);
        const u32 d = mem_r32(K_DISPLAY), flags = mem_r32(d);
        mem_w32(d + 4, 0);
        mem_w32(d + 0x14, 2);
        mem_w32(d, flags | 5u);
        return 1;
    }
    default: return 0;
    }
}

/* 8011E7FC */
u32 o3_end(void)
{
    
    GUEST_FRAME(frame, 0x18);
    cd_reset(0, 0);
    psx_load_image(0x8011E98Cu, mem_r32(work() + 0x60));
    psx_load_image(0x8011E994u, mem_r32(work() + 0x64));
    return 1;
}

/* 8011E744 */
u32 o3_phase1(void)
{
    
    GUEST_FRAME(frame, 0x20);
    const u32 b = mem_r32(scene() + 4), w = work();
    const u32 ot = w + 24 * b + 0xC;
    mem_w32(w + 0x40, ot);
    mem_w32(w + 0x3C, mem_r32(w + 4 * b + 4));
    gpu_clear_otag_r(ot, 6);
    if (!o3_step()) {
        psx_draw_otag(mem_r32(work() + 0x40) + 0x14);
        return 0;
    }
    o3_end();
    return mem_r32(scene() + 0x3A0) | 0x60000000u;
}
