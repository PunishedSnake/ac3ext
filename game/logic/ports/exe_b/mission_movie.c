/*
 * ports/exe_b/mission_movie.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_b/mission_movie.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DISPLAY (0x800BCE48u)

#define K_PLAYER (0x800BD044u)

#define K_CTX (0x800BD048u)

#define K_CLEAR_RECT (0x800BD038u)

#define K_SUBS (0x800BCD8Cu)

#define K_MOVIES (0x800BCD94u)

#define K_PHASE_KIND (0x800BCEA8u)

#define K_START_KINDS (0x800B1FC4u)

/* 8004E060 */
void wingmen_route_reset(void)
{
    
    const u32 rec = K_START_KINDS + 4 * mem_r32(K_PHASE_KIND);
    for (u32 i = 0; i < 2; ++i) {
        const u32 s = mem_r8(rec + 2 + i);
        if (!s) continue;
        const u32 ai = mem_r32(G_AI_INFO) + 184 * s;
        const u32 kind = mem_r8(mem_r32((s << 6) + mem_r32(G_SLOT_RECORDS) + 48));
        const u32 flags = mem_r32(ai);
        mem_w8(ai + 29, 0);
        mem_w8(ai + 30, 0);
        mem_w32(ai + 56, 0);
        mem_w8(ai + 61, 0xFF);
        mem_w8(ai + 60, 0xFF);
        mem_w32(ai, flags | 0x200000u);
        mem_w8(ai + 28, kind);
    }
}

/* 80056FD8 */
u32 gmv_decode_ready(u32 poll)
{
    
    GUEST_FRAME(f, 0x18);
    if (mem_r8(mem_r32(K_CTX) + 4)) return 1;
    if (!gmv_vlc_next(mem_r32(K_CTX))) return 0;
    mem_w8(mem_r32(K_CTX) + 3, 0);
    const u32 c1 = mem_r32(K_CTX);
    psx_dec_dct_in(mem_r32(c1 + 4 * mem_r8(c1) + 8), mem_r8(c1 + 5) | 2u);
    const u32 c2 = mem_r32(K_CTX);
    psx_dec_dct_out(mem_r32(c2 + 4 * mem_r8(c2 + 1) + 0x10), ((u32)(mem_r16s(c2 + 0x11036))));
    gmv_wait_dct(mem_r32(K_CTX), poll);
    return 0;
}

/* 800573E8 */
void mission_movie_begin(void)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 sc = mem_r32(G_SCENE);
    const u32 k = mem_r8(sc + 0x3A8);
    if (k == 7 || k == 16 || k == 12) {
        request_exit(0x20000, mem_r32(mem_r32(G_WORLD) + 8));
        return;
    }
    if (mem_r8(sc + 0x39C) & mem_r8(sc + 0x3A7))
        mem_w32(mem_r32(K_SUBS) + 4, mem_r16s(mem_r32(K_MOVIES) + 8 * mem_r8(sc + 0x3A8) + 2) == 1 ? 1u : 0u);
    else
        mem_w32(mem_r32(K_SUBS) + 4, 0);
    const u32 sc1 = mem_r32(G_SCENE);
    const u32 display = mem_r32(K_DISPLAY);
    const u32 world = mem_r32(G_WORLD);
    mem_w32(sc1, mem_r32(sc1) | 0x10000000u);
    mem_w32(display + 0x14, 0);
    heap_set(mem_r32(world + 0x2B8));
    mem_w32(K_PLAYER, mem_alloc(0x44));
    mem_w32(mem_r32(K_PLAYER) + 4, mem_alloc(0x400));
    const u32 b = mem_alloc(0x400);
    const u32 p = mem_r32(K_PLAYER);
    mem_w32(p + 8, b);
    mem_w32(p, 0);
    mem_w16(p + 0x24, 0);
    mem_w16(p + 0x26, 0);
    mem_w16(p + 0x28, 0);
    mem_w16(p + 0x2A, 256);
    mem_w16(p + 0x2C, 320);
    mem_w16(p + 0x2E, 240);
    mem_w16(p + 0x30, 0);
    mem_w16(p + 0x32, 32);
    const s32 stream = mem_r16s(mem_r32(K_MOVIES) + 8 * mem_r8(mem_r32(G_SCENE) + 0x3A8));
    mem_w32(p + 0x38, 0);
    mem_w32(p + 0x3C, 0);
    mem_w32(p + 0x40, 120);
    mem_w32(p + 0x34, ((u32)(stream)));
    mem_w16(K_CLEAR_RECT, 0);
    mem_w16(K_CLEAR_RECT + 2, 0);
    mem_w16(K_CLEAR_RECT + 4, 320);
    mem_w16(K_CLEAR_RECT + 6, 240);
    psx_clear_image(K_CLEAR_RECT, 1, 1, 1);
    mem_w16(K_CLEAR_RECT, 0);
    mem_w16(K_CLEAR_RECT + 2, 256);
    psx_clear_image(K_CLEAR_RECT, 1, 1, 1);
    if (mem_r32(mem_r32(K_SUBS) + 4)) radio_face(7, 0, 0);
    const u32 sc2 = mem_r32(G_SCENE);
    const u32 k2 = mem_r8(sc2 + 0x3A8);
    const bool skip = mem_r16(sc2 + 0x3AC) ? (k2 == 12 || k2 == 27) : (k2 - 29u < 2u);
    request_exit(skip ? 0x10000u : 0x8000u, mem_r32(mem_r32(G_WORLD) + 8));
}

/* 80057640 */
void mission_movie_end(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 sc = mem_r32(G_SCENE);
    mem_w32(sc, mem_r32(sc) & ~0x10000000u);
    mem_w32(mem_r32(K_DISPLAY) + 0x14, 2);
    if (mem_r32(mem_r32(K_SUBS) + 4)) radio_face(0xFF, 0, 0);
    heap_set(mem_r32(mem_r32(G_WORLD) + 0x2B8));
    display_buffers_alloc_recorded(mem_r32(mem_r32(G_WORLD) + 0x2B8));
    mem_w16(K_CLEAR_RECT + 4, 320);
    mem_w16(K_CLEAR_RECT, 0);
    mem_w16(K_CLEAR_RECT + 2, 0);
    mem_w16(K_CLEAR_RECT + 6, 240);
    psx_clear_image(K_CLEAR_RECT, 1, 1, 1);
    mem_w16(K_CLEAR_RECT, 0);
    mem_w16(K_CLEAR_RECT + 2, 256);
    psx_clear_image(K_CLEAR_RECT, 1, 1, 1);
    mission_end();
}

/* 80057BBC */
void mission_movie_tick(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 sub = mem_r32(mem_r32(G_WORLD) + 4);
    if (sub == 0x4000u) {
        mission_movie_begin();
        return;
    }
    if (sub == 0x10000u) {
        mission_movie_end();
        return;
    }
    const u32 buffer = mem_r32(mem_r32(G_SCENE) + 4);
    const u32 p = mem_r32(K_PLAYER);
    const u32 ot = p + 8 * buffer + 0xC;
    mem_w32(p + 0x20, ot);
    mem_w32(p + 0x1C, mem_r32(p + 4 * buffer + 4));
    gpu_clear_otag_r(ot, 2);
    if (gmv_play()) {
        request_exit(0x10000, mem_r32(mem_r32(G_WORLD) + 8));
        return;
    }
    if (mem_r32(mem_r32(K_SUBS) + 4)) {
        const u32 pl = mem_r32(K_PLAYER);
        const u32 np = face_draw(mem_r32(pl + 0x20), mem_r32(pl + 0x1C));
        mem_w32(mem_r32(K_PLAYER) + 0x1C, np);
    }
    psx_draw_otag(mem_r32(mem_r32(K_PLAYER) + 0x20) + 4);
}
