/*
 * gmv.c - translated from upstream AC3-decomp engine/sim/game/gmv.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DISPLAY (0x800BCE48u)

#define K_CTX (0x800BD048u)
#define K_PLAYER (0x800BD044u)
#define K_PHASE_COUNT (0x800BD040u)

#define K_CLEAR_RECT (0x800BD038u)

#define K_PAGE (0x800BCD90u)

#define K_MOVIE_WAIT (0x800BCE80u)

#define K_SUBS (0x800BCD8Cu)

#define K_MOVIES (0x800BCD94u)

#define K_SAVE_RECT (0x800BCD98u)

#define K_STRM (0x800BCBACu)
#define K_FLAG (0x800BCBB0u)
#define K_RING_STATE (0x800BCBB4u)
#define K_REQ (0x800BCBBCu)

#define K_KCD (0x800BCBA8u)

#define K_FACE (0x800BCE88u)

/* 8002B9EC */
u32 kcd_ring_get(u32 data_out, u32 sector_out)
{
    
    const u32 s = mem_r32(K_STRM);
    const u32 r0 = mem_r32(K_RING_STATE);
    if (mem_r32(s + 0x20) != 64 || mem_r32s(r0 + 0x34) <= 0) {
        if (mem_r32(s) & 0x8000u) {
            const u32 f = mem_r32(K_FLAG);
            mem_w32(f, mem_r32(f) & ~(1u << (mem_r8(s + 0x1D) & 31)));
        }
        return 1;
    }
    u32 t1 = mem_r32(r0 + 0x3C);
    u32 v1 = mem_r8(t1);
    if (v1 == 4) {
        mem_w8(t1, 0);
        const u32 r = mem_r32(K_RING_STATE);
        const u32 first = mem_r32(r + 0x10);
        mem_w32(r + 0x3C, first);
        t1 = first;
        mem_w32(r + 0x38, 0);
        mem_w32(r + 0x40, mem_r32(r + 0x14));
        v1 = mem_r8(t1);
    }
    if (v1 != 2) return 1;
    const u32 s2 = mem_r32(K_STRM);
    if (mem_r32(s2) & 0x8000u) {
        const u32 ch = mem_r8(s2 + 0x1D);
        const u32 f = mem_r32(K_FLAG);
        mem_w32(f, mem_r32(f) | (1u << (ch & 31)));
        for (u32 i = 0; i < 4; ++i) mem_w32(f + 16 * ch + 4 + 4 * i, mem_r32(t1 + 16 + 4 * i));
    }
    const u32 r = mem_r32(K_RING_STATE);
    mem_w32(sector_out, mem_r32(r + 0x3C));
    mem_w32(data_out, mem_r32(r + 0x40));
    const u32 at = mem_r32s(r + 0x38) + mem_r8(t1 + 2);
    mem_w32(r + 0x38, at);
    if (((s32)(at)) >= mem_r32s(r + 0xC)) {
        mem_w32(r + 0x38, 0);
        mem_w32(r + 0x3C, mem_r32(r + 0x10));
        mem_w32(r + 0x40, mem_r32(r + 0x14));
    } else {
        const u32 step = 4 * mem_r32(r), step2 = 4 * mem_r32(r + 4);
        for (u32 i = 0; i < mem_r8(t1 + 2); ++i) {
            mem_w32(r + 0x3C, mem_r32(r + 0x3C) + step);
            mem_w32(r + 0x40, mem_r32(r + 0x40) + step2);
        }
    }
    mem_w32(r + 0x34, mem_r32(r + 0x34) - 1);
    return 0;
}

/* 8002BBE0 */
u32 kcd_ring_free(u32 rec)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 n = mem_r8(rec + 2);
    u32 p = rec;
    for (u32 i = 0; i < n; ++i) {
        if (mem_r8(p) != 2) {
            mem_w32(FRAME_AT(f, 0x10), mem_r8(p));
            mem_w32(FRAME_AT(f, 0x14), mem_r8(p + 1));
            mem_w32(FRAME_AT(f, 0x18), mem_r8(p + 2));
            psx_cd_control_b(9, 0, mem_r32(K_KCD) + 0x28);
            unported(0x800A239Cu, "StopCallback (a KCd ring error)");
            return 1;
        }
        mem_w8(p, 0);
        p += 4 * mem_r32(mem_r32(K_RING_STATE));
    }
    return 0;
}

/* 8002C928 */
u32 kcd_request_video(u32 id, u32 ring, u32 size, u32 flags, u32 done)
{
    
    const u32 q = mem_r32(K_REQ);
    const u32 n = mem_r32(q + 4);
    mem_w32(q + 4, n + 1);
    const u32 e = q + 20 * (n & 0xF) + 8;
    mem_w8(e, 4);
    mem_w16(e + 2, id);
    mem_w32(e + 4, ring);
    mem_w32(e + 8, size);
    mem_w32(e + 0xC, flags);
    mem_w8(e + 1, 0);
    mem_w32(e + 0x10, done);
    return 4;
}

/* 80056B1C */
u32 gmv_first_page(void)
{
    
    return mem_r8(mem_r32(K_CTX) + 2) == 0 ? 1u : 0u;
}

/* 80056B30 */
void gmv_decoder_init(void)
{
    
    GUEST_FRAME(f, 0x18);
    psx_dec_dct_reset(0);
    dct_vlc_size(0);
    psx_dec_dct_out_callback(0x80057170u);
    dct_vlc_build(mem_r32(K_CTX) + 0x30);
    mem_w8(mem_r32(K_CTX) + 4, 0);
    mem_w8(mem_r32(K_CTX) + 3, 1);
}

/* 80056B88 */
void gmv_setup(u32 d)
{
    
    const u32 c = mem_r32(K_CTX);
    mem_w32(c + 0x11038, mem_r32(d + 4));
    mem_w32(c + 0x1103C, mem_r32(d + 8));
    mem_w32(c + 0x11040, mem_r32(d + 0xC));
    mem_w32(c + 8, mem_r32(d + 0x10));
    mem_w32(c + 0xC, mem_r32(d + 0x14));
    mem_w32(c + 0x10, mem_r32(d + 0x18));
    mem_w32(c + 0x14, mem_r32(d + 0x1C));
    mem_w8(c + 5, mem_r8(d));
    const u32 c2 = mem_r32(K_CTX);
    mem_w16(c2 + 0x18, mem_r16(d + 0x20));
    mem_w16(c2 + 0x1A, mem_r16(d + 0x22));
    mem_w16(c2 + 0x20, mem_r16(d + 0x24));
    mem_w16(c2 + 0x1C, 0);
    mem_w16(c2 + 0x1E, 0);
    mem_w16(c2 + 0x24, 0);
    mem_w16(c2 + 0x26, 0);
    mem_w16(c2 + 0x22, mem_r16(d + 0x26));
    mem_w16(c2 + 0x28, mem_r16(d + 0x20));
    mem_w16(c2 + 0x2A, mem_r16(d + 0x22));
    mem_w16(c2 + 0x2C, mem_r32(d) ? 24u : 16u);
    const u32 c3 = mem_r32(K_CTX);
    mem_w8(c3 + 1, 0);
    mem_w8(c3, 0);
    mem_w16(c3 + 0x2E, 0);
    mem_w16(c3 + 0x11032, 0);
    mem_w16(c3 + 0x11030, 0);
    mem_w16(c3 + 0x11036, 0);
    mem_w8(c3 + 2, 0);
    mem_w8(mem_r32(K_CTX) + 3, 0);
}

/* 80056CAC */
u32 gmv_open(u32 stream, u32 bits24, u32 base, u32 ring, u32 vlc, u32 strip, u32 x0, u32 y0, u32 x1, u32 y1)
{
    
    GUEST_FRAME(f, 0x40);
    mem_w32(K_CTX, base);
    const u32 d = FRAME_AT(f, 0x10);
    const u32 ring4 = ((ring + 3) >> 2) << 2;
    const u32 vlc4 = ((vlc + 3) >> 2) << 2, strip4 = ((strip + 3) >> 2) << 2;
    u32 p = base + 0x11044;
    mem_w32(d, bits24);
    mem_w32(d + 4, stream);
    mem_w32(d + 8, ring4);
    mem_w32(d + 0xC, p);
    p += ring4;
    mem_w32(d + 0x10, p);
    p += vlc4;
    mem_w32(d + 0x14, p);
    p += vlc4;
    mem_w32(d + 0x18, p);
    p += strip4;
    mem_w32(d + 0x1C, p);
    p += strip4;
    mem_w16(d + 0x20, x0);
    mem_w16(d + 0x22, y0);
    mem_w16(d + 0x24, x1);
    mem_w16(d + 0x26, y1);
    gmv_setup(d);
    gmv_decoder_init();
    cd_reset(0, 0);
    return p;
}

/* 80056D7C */
u32 gmv_request(void)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 c = mem_r32(K_CTX);
    u32 flags = (mem_r32(mem_r32(K_SUBS) + 4) != 0 ? 1u : 0u) << 14;
    if (mem_r8(c + 5)) flags |= 0x800u;
    mem_w32(FRAME_AT(f, 0x10), 0x80056C9Cu);
    return kcd_request_video(mem_r32(c + 0x11038), mem_r32(c + 0x11040), mem_r32(c + 0x1103C), flags, 0x80056C9Cu);
}

/* 800572C8 */
u32 gmv_vlc_next(u32 c)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 data = FRAME_AT(f, 0x10), sector = FRAME_AT(f, 0x14);
    if (kcd_ring_get(data, sector)) return 0;
    const u32 sec = mem_r32(sector);
    if (!mem_r16(sec + 6)) mem_w8(c + 4, 1);
    const u32 hi = c + 0x10000;
    mem_w16(hi + 0x1034, mem_r16(sec + 6));
    const s32 h = mem_r16s(sec + 0xA);
    if (mem_r16s(hi + 0x1032) != h) {
        mem_w16(hi + 0x1032, ((u32)(h)));
        mem_w16(hi + 0x1036, ((u32)((h * mem_r16s(c + 0x2C)) >> 1)));
        mem_w16(c + 0x2E, ((u32)(h)));
        mem_w16(c + 0x26, ((u32)(h)));
        mem_w16(c + 0x1E, ((u32)(h)));
    }
    s32 w = mem_r16s(mem_r32(sector) + 8);
    if (mem_r16s(hi + 0x1030) != w) {
        mem_w16(hi + 0x1030, ((u32)(w)));
        if (mem_r8(c + 5)) w = (3 * w) >> 1;
        mem_w16(c + 0x24, ((u32)(w)));
        mem_w16(c + 0x1C, ((u32)(w)));
    }
    const u32 b = mem_r8(c) ^ 1u;
    mem_w8(c, b);
    dct_vlc2(mem_r32(data), mem_r32(c + 4 * b + 8), c + 0x30);
    kcd_ring_free(mem_r32(sector));
    return 1;
}

/* 80056DDC */
u32 gmv_first_vlc(u32 once)
{
    
    GUEST_FRAME(f, 0x28);
    if (once) return gmv_vlc_next(mem_r32(K_CTX)) ? 1u : 0u;
    mem_w32(FRAME_AT(f, 0x10), 120);
    for (;;) {
        if (gmv_vlc_next(mem_r32(K_CTX))) return 1;
        kcd_pump();
        psx_vsync(0);
        const s32 t = mem_r32s(FRAME_AT(f, 0x10)) - 1;
        mem_w32(FRAME_AT(f, 0x10), ((u32)(t)));
        if (t < 0) break;
    }
    mem_w8(mem_r32(K_CTX) + 4, 1);
    return 1;
}

/* 80056E8C */
u32 gmv_close(void)
{
    
    GUEST_FRAME(f, 0x18);
    cd_reset(0, 0);
    psx_dec_dct_out_callback(0);
    return 1;
}

/* 80057084 */
u32 gmv_wait_dct(u32 c, u32 poll)
{
    
    GUEST_FRAME(f, 0x20);
    mem_w32(FRAME_AT(f, 0x10), 0x40000);
    if (poll) return mem_r8(c + 3);
    while (!mem_r8(c + 3)) {
        const u32 stop = mem_r8(mem_r32(K_CTX) + 4);
        mem_w32(FRAME_AT(f, 0x14), stop);
        const s32 t = mem_r32s(FRAME_AT(f, 0x10)) - 1;
        mem_w32(FRAME_AT(f, 0x10), ((u32)(t)));
        if (t > 0 && !stop) continue;
        const u32 page = mem_r8(c + 2) == 0 ? 1u : 0u;
        mem_w8(c + 2, page);
        mem_w8(c + 3, 1);
        const u32 y = mem_r16(c + 8 * page + 0x18);
        mem_w16(c + 0x28, y);
        mem_w16(c + 0x2A, mem_r16(c + 8 * mem_r8(c + 2) + 0x1A));
    }
    return 1;
}

/* 80056EB8 */
u32 gmv_decode(u32 poll)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 c = mem_r32(K_CTX);
    if (mem_r8(c + 4)) return 1;
    mem_w8(c + 3, 0);
    const u32 c1 = mem_r32(K_CTX);
    psx_dec_dct_in(mem_r32(c1 + 4 * mem_r8(c1) + 8), mem_r8(c1 + 5) | 2u);
    const u32 c2 = mem_r32(K_CTX);
    psx_dec_dct_out(mem_r32(c2 + 4 * mem_r8(c2 + 1) + 0x10), ((u32)(mem_r16s(c2 + 0x11036))));
    mem_w32(FRAME_AT(f, 0x10), 0x40000);
    for (;;) {
        if (gmv_vlc_next(mem_r32(K_CTX))) break;
        if (mem_r8(mem_r32(K_CTX) + 4) == 1) break;
        const s32 t = mem_r32s(FRAME_AT(f, 0x10)) - 1;
        mem_w32(FRAME_AT(f, 0x10), ((u32)(t)));
        if (t > 0) continue;
        break;
    }
    if (mem_r32s(FRAME_AT(f, 0x10)) <= 0) mem_w8(mem_r32(K_CTX) + 4, 1);
    gmv_wait_dct(mem_r32(K_CTX), poll);
    return 0;
}

/* 80057170 */
void gmv_strip_done(void)
{
    
    GUEST_FRAME(f, 0x18);
    if (mem_r8(mem_r32(K_CTX) + 5) && mem_r32s(K_MOVIE_WAIT) > 0) {
        kcd_stream_reader();
        mem_w32(K_MOVIE_WAIT, 0);
    }
    const u32 c = mem_r32(K_CTX);
    psx_load_image(c + 0x28, mem_r32(c + 4 * mem_r8(c + 1) + 0x10));
    const u32 c1 = mem_r32(K_CTX);
    mem_w8(c1 + 1, mem_r8(c1 + 1) ^ 1u);
    const u32 c2 = mem_r32(K_CTX);
    const u32 x = (mem_r16(c2 + 0x28) + mem_r16(c2 + 0x2C)) & 0xFFFFu;
    const u32 pg = mem_r8(c2 + 2);
    mem_w16(c2 + 0x28, x);
    if (((s16)(x)) < mem_r16s(c2 + 8 * pg + 0x18) + mem_r16s(c2 + 8 * pg + 0x1C)) {
        psx_dec_dct_out(mem_r32(c2 + 4 * mem_r8(c2 + 1) + 0x10), ((u32)(mem_r16s(c2 + 0x11036))));
        return;
    }
    mem_w8(c2 + 3, 1);
    const u32 c3 = mem_r32(K_CTX);
    mem_w8(c3 + 2, mem_r8(c3 + 2) ^ 1u);
    const u32 c4 = mem_r32(K_CTX);
    const u32 r = c4 + 8 * mem_r8(c4 + 2);
    mem_w16(c4 + 0x28, mem_r16(r + 0x18));
    mem_w16(c4 + 0x2A, mem_r16(c4 + 8 * mem_r8(c4 + 2) + 0x1A));
}

void gmv_show(u32 page)
{
    const u32 d = mem_r32(K_DISPLAY);
    mem_w32(d, mem_r32(d) | 0x30u);
    const u32 p = mem_r32(K_PLAYER);
    mem_w32(K_PAGE, page);
    set_def_disp_env(d + 0x18, mem_r16s(p + 4 * page + 0x24), mem_r16s(p + 4 * page + 0x26), mem_r16s(p + 0x2C), mem_r16s(p + 0x2E));
    mem_w8(mem_r32(K_DISPLAY) + 0x28, 0);
    mem_w8(mem_r32(K_DISPLAY) + 0x29, mem_r8(mem_r32(K_PLAYER) + 0x38));
    const u32 d2 = mem_r32(K_DISPLAY), p2 = mem_r32(K_PLAYER);
    mem_w16(d2 + 0x20, mem_r16(d2 + 8));
    mem_w16(d2 + 0x22, mem_r16(d2 + 0xC));
    const u32 other = page ^ 1u;
    const s32 w = mem_r32(p2 + 0x38) ? (mem_r16s(p2 + 0x2C) * 3) >> 1 : mem_r16s(p2 + 0x2C);
    set_def_draw_env(d2 + 0x2C, mem_r16s(p2 + 4 * other + 0x24), mem_r16s(p2 + 4 * other + 0x26), w, mem_r16s(p2 + 0x2E));
    const u32 d3 = mem_r32(K_DISPLAY);
    mem_w8(d3 + 0x44, 1);
    mem_w8(d3 + 0x45, 0);
    mem_w8(d3 + 0x46, 0);
    mem_w8(d3 + 0x47, 0);
}

/* 80057720 */
u32 gmv_play(void)
{
    
    GUEST_FRAME(f, 0x30);
    const u32 p = mem_r32(K_PLAYER);
    switch (mem_r32(p)) {
    case 0: {
        const u32 base = mem_peek(0);
        const u32 pl = mem_r32(K_PLAYER);
        const u32 strip = mem_r32(pl + 0x38) ? 0x2100u : 0x1600u;
        const u32 x0 = ((u32)(mem_r16s(pl + 0x24) + mem_r16s(pl + 0x30)));
        const u32 y0 = ((u32)(mem_r16s(pl + 0x26) + mem_r16s(pl + 0x32)));
        const u32 x1 = ((u32)(mem_r16s(pl + 0x28) + mem_r16s(pl + 0x30)));
        const u32 y1 = ((u32)(mem_r16s(pl + 0x2A) + mem_r16s(pl + 0x32)));
        mem_w32(FRAME_AT(f, 0x10), 0x1B804);
        mem_w32(FRAME_AT(f, 0x14), strip);
        mem_w32(FRAME_AT(f, 0x18), x0);
        mem_w32(FRAME_AT(f, 0x1C), y0);
        mem_w32(FRAME_AT(f, 0x20), x1);
        mem_w32(FRAME_AT(f, 0x24), y1);
        gmv_open(mem_r32(pl + 0x34), mem_r32(pl + 0x38), base, 0x12300, 0x1B804, strip, x0, y0, x1, y1);
        gmv_request();
        mem_w32(mem_r32(K_PLAYER), 1);
        return 0;
    }
    case 1: {
        if (mem_r32(mem_r32(G_SCENE) + 4)) return 0;
        if (gmv_first_vlc(1)) {
            mem_w32(mem_r32(K_PLAYER), 2);
            gmv_show(gmv_first_page());
            return 0;
        }
        const u32 pl = mem_r32(K_PLAYER);
        const s32 t = mem_r32s(pl + 0x40) - 1;
        mem_w32(pl + 0x40, ((u32)(t)));
        if (t <= 0) mem_w8(mem_r32(K_CTX) + 4, 1);
        if (!mem_r8(mem_r32(K_CTX) + 4)) return 0;
        if (mem_r32(mem_r32(K_SUBS) + 4)) radio_face(0xFF, 0, 0);
        gmv_close();
        mem_w32(mem_r32(K_PLAYER), 3);
        return 0;
    }
    case 2: {
        if (mem_r32(mem_r32(G_SCENE) + 0x12C) & 0x40u) mem_w8(mem_r32(K_CTX) + 4, 1);
        if (!gmv_decode(0)) {
            gmv_show(gmv_first_page());
            return 0;
        }
        gmv_close();
        const u32 page = gmv_first_page();
        const u32 pl = mem_r32(K_PLAYER);
        mem_w16(K_CLEAR_RECT, mem_r16(pl + 4 * page + 0x24));
        mem_w16(K_CLEAR_RECT + 2, mem_r16(pl + 4 * page + 0x26));
        mem_w16(K_CLEAR_RECT + 6, mem_r16(pl + 0x2E));
        mem_w32(K_PAGE, page);
        if (mem_r32(pl + 0x38)) mem_w16(K_CLEAR_RECT + 4, ((u32)((mem_r16s(pl + 0x2C) * 3) >> 1)));
        else mem_w16(K_CLEAR_RECT + 4, mem_r16(pl + 0x2C));
        psx_clear_image(K_CLEAR_RECT, 1, 1, 1);
        if (mem_r32(mem_r32(K_SUBS) + 4)) radio_face(0xFF, 0, 0);
        mem_w32(mem_r32(K_PLAYER), 3);
        return 0;
    }
    case 3:
        mem_w32(mem_r32(K_PLAYER), 4);
        return 0;
    case 4: return 1;
    default: return 0;
    }
}

/* 80057CD0 */
u32 gmv_phase0(void)
{
    
    GUEST_FRAME(f, 0x18);
    mem_w32(K_PHASE_COUNT, 0);
    cd_reset(0, 0);
    mem_w8(mem_r32(K_DISPLAY) + 0x10, 0);
    mem_w8(mem_r32(K_DISPLAY) + 0x11, 0);
    mem_w8(mem_r32(K_DISPLAY) + 0x12, 0);
    const u32 d = mem_r32(K_DISPLAY);
    mem_w32(d, mem_r32(d) | 8u);
    u32 sc = mem_r32(G_SCENE);
    if (!mem_r8(sc + 0x3A8)) {
        mem_w8(sc + 0x3A4, mem_r8(sc + 0x3A4) + 1);
        sc = mem_r32(G_SCENE);
        if ((mem_r8(sc + 0x3A4) & 3u) != 1) {
            mem_w8(sc + 0x3A5, (mem_r32(sc + 0x128) & 0x300u) == 0x300u ? 2u : 1u);
            return 0x60000002u;
        }
    }
    sc = mem_r32(G_SCENE);
    const u32 on = mem_r8(sc + 0x39C) & mem_r8(sc + 0x3A7);
    const u32 subs = mem_r32(K_SUBS);
    mem_w32(subs + 4, on);
    const u32 rec = ((u32)(mem_r16s(mem_r32(K_MOVIES) + 8 * mem_r8(sc + 0x3A8) + 4)));
    if (on && rec) {
        const u32 buf = mem_alloc(ld_record_size(rec));
        const u32 s = mem_r32(K_SUBS);
        mem_w32(s, buf);
        mem_w32(s + 8, 1);
        ld_request_record(rec, buf, 0x80057CC4u);
        return 0x4000000u;
    }
    mem_w32(mem_r32(K_SUBS), 0);
    mem_w32(mem_r32(K_SUBS) + 4, 0);
    return 0x4000000u;
}

/* 80057E34 */
u32 gmv_phase1(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 s = mem_r32(K_SUBS);
    if (!mem_r32(s + 4) || !mem_r32(s)) return 0x4000000u;
    if (mem_r32(s + 8)) return 0;
    const u32 dir = ld_relocate_dir(mem_r32(s));
    const u32 list = ld_relocate_dir(mem_r32(dir));
    ld_upload_tims(list, mem_r32s(mem_r32(dir)));
    return 0x4000000u;
}

/* 80057EBC */
u32 gmv_phase2(void)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 k = mem_r8(mem_r32(G_SCENE) + 0x3A8);
    if (k == 7 || k == 16 || k == 12) return 0x60000006u;
    if (k == 29) return 0x60000008u;
    if (k == 30) return 0x60000007u;
    u32 n = mem_r32(K_PHASE_COUNT);
    if (!n) {
        const u32 d = mem_r32(K_DISPLAY);
        mem_w8(d + 0x10, 0);
        mem_w32(d + 4, 0);
        mem_w32(d + 0x14, 0);
        mem_w8(d + 0x11, 0);
        mem_w8(mem_r32(K_DISPLAY) + 0x12, 0);
        const u32 d2 = mem_r32(K_DISPLAY);
        mem_w32(d2, mem_r32(d2) | 9u);
        const u32 sc = mem_r32(G_SCENE);
        mem_w32(sc, mem_r32(sc) | 0x10000004u);
        n = mem_r32(K_PHASE_COUNT);
    }
    ++n;
    mem_w32(K_PHASE_COUNT, n);
    if (((s32)(n)) < 3) return 0;
    if (!mem_r32(mem_r32(G_SCENE) + 4)) return 0;
    mem_w32(K_PLAYER, mem_alloc(0x44));
    mem_w32(mem_r32(K_PLAYER) + 4, mem_alloc(0x400));
    const u32 b = mem_alloc(0x400);
    const u32 p = mem_r32(K_PLAYER);
    mem_w32(p + 8, b);
    mem_w16(p + 0x2C, 320);
    mem_w32(p, 0);
    mem_w16(p + 0x24, 0);
    mem_w16(p + 0x26, 0);
    mem_w16(p + 0x28, 0);
    mem_w16(p + 0x2A, 256);
    mem_w16(p + 0x2E, 240);
    mem_w16(p + 0x30, 0);
    mem_w16(p + 0x32, 32);
    mem_w32(K_MOVIE_WAIT, 0);
    mem_w32(p + 0x38, 1);
    mem_w32(p + 0x40, 120);
    mem_w32(p + 0x34, ((u32)(mem_r16s(mem_r32(K_MOVIES) + 8 * mem_r8(mem_r32(G_SCENE) + 0x3A8)))));
    const u32 rect = FRAME_AT(f, 0x10);
    mem_w32(rect, mem_r32(K_SAVE_RECT));
    mem_w32(rect + 4, mem_r32(K_SAVE_RECT + 4));
    const u32 save = mem_alloc(0x26C00);
    mem_w32(mem_r32(K_PLAYER) + 0x3C, save);
    psx_store_image(rect, save);
    mem_w16(K_CLEAR_RECT, 0);
    mem_w16(K_CLEAR_RECT + 2, 0);
    mem_w16(K_CLEAR_RECT + 4, 480);
    mem_w16(K_CLEAR_RECT + 6, 240);
    psx_clear_image(K_CLEAR_RECT, 1, 1, 1);
    mem_w16(K_CLEAR_RECT, 0);
    mem_w16(K_CLEAR_RECT + 2, 256);
    psx_clear_image(K_CLEAR_RECT, 1, 1, 1);
    if (mem_r32(mem_r32(K_SUBS) + 4)) radio_face(9, 0, 0);
    return 0x4000000u;
}

/* 80058134 */
void gmv_end(void)
{
    
    GUEST_FRAME(f, 0x20);
    cd_reset(0, 0);
    psx_dec_dct_out_callback(0);
    const u32 rect = FRAME_AT(f, 0x10);
    mem_w32(rect, mem_r32(K_SAVE_RECT));
    mem_w32(rect + 4, mem_r32(K_SAVE_RECT + 4));
    psx_vsync(0);
    psx_load_image(rect, mem_r32(mem_r32(K_PLAYER) + 0x3C));
    const u32 sc = mem_r32(G_SCENE);
    mem_w32(sc, mem_r32(sc) & ~4u);
}

/* 800581C4 */
u32 gmv_phase3(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 k = mem_r32(mem_r32(G_SCENE) + 4);
    const u32 p = mem_r32(K_PLAYER);
    const u32 ot = p + 8 * k + 0xC;
    mem_w32(p + 0x20, ot);
    mem_w32(p + 0x1C, mem_r32(p + 4 * k + 4));
    gpu_clear_otag_r(ot, 2);
    if (gmv_play()) {
        gmv_end();
        const u32 sc = mem_r32(G_SCENE);
        if (!(mem_r32(sc + 0x96C) & 0x10u)) {
            switch (mem_r8(sc + 0x3A8)) {
            case 9: case 21: case 23: case 25: case 28: return 0x60000007u;
            default: break;
            }
        }
        return mem_r32(mem_r32(G_SCENE) + 0x3A0) | 0x60000000u;
    }
    if (mem_r32(mem_r32(K_SUBS) + 4)) {
        const u32 pl = mem_r32(K_PLAYER);
        const u32 np = face_draw(mem_r32(pl + 0x20), mem_r32(pl + 0x1C));
        mem_w32(mem_r32(K_PLAYER) + 0x1C, np);
    }
    psx_draw_otag(mem_r32(mem_r32(K_PLAYER) + 0x20) + 4);
    return 0;
}

u32 run_gmv_phase(u32 fn)
{
    switch (fn) {
    case 0x80057CD0u: return gmv_phase0();
    case 0x80057E34u: return gmv_phase1();
    case 0x80057EBCu: return gmv_phase2();
    case 0x800581C4u: return gmv_phase3();
    default: unported(fn, "a phase of group 5"); return 0;
    }
}

/* 8002D3F4 */
u32 face_draw(u32 ot, u32 p)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 word = FRAME_AT(f, 0x10);
    if (stream_face_word(word)) {
        const u32 v = mem_r32(word);
        if (v != 0xFFFFFFFFu && mem_r32(0x800BCE90u) != v) {
            mem_w8(0x800BCE94u, v >> 25);
            mem_w8(0x800BCE95u, (v >> 18) & 0x7Fu);
            mem_w8(0x800BCE96u, (v >> 11) & 0x7Fu);
            mem_w8(0x800BCE8Eu, (v >> 5) & 0x3Fu);
            mem_w8(0x800BCE8Fu, (v >> 2) & 7u);
        }
        mem_w32(0x800BCE90u, v);
    }
    face_animate();
    const u32 st = mem_r32(mem_r32(K_FACE));
    if (st < 2 || st == 7 || st == 10 || st == 9) {
        if (mem_r8(mem_r32(G_SCENE) + 0x39C) != 1) return p;
    }
    if (mem_r8(0x800BCE8Cu) != 1) return p;
    const u32 st2 = mem_r32(mem_r32(K_FACE));
    if (st2 == 9) return face_copy(ot, p);
    if (st2 == 10) return face_quads(ot, p);
    return face_sprites(ot, p);
}

/* 8002D330 */
u32 face_copy(u32 ot, u32 p)
{
    
    const u32 fc = mem_r32(K_FACE);
    if (!mem_r8(fc + 4)) return p;
    const u32 y = mem_r32(K_PAGE) == 1 ? 0x1D6u : 0xD6u;
    mem_w32(p, 0x05000000u);
    mem_w32(p + 4, 0x01000000u);
    mem_w32(p + 8, 0x80000000u);
    mem_w32(p + 0x14, 0xA0180u);
    mem_w32(p + 0x10, (y << 16) | 0x36u);
    const u32 line = mem_r8(fc + 4) - 1;
    mem_w32(p + 0xC, ((5 * line) << 17) | 0x240u);
    ot_link(ot, p);
    return p + 0x18;
}

/* 8002CE70 */
u32 face_sprites(u32 ot, u32 p)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 st = mem_r32(mem_r32(K_FACE));
    const u32 t = 0x800B03ACu + 20 * st;
    if (!st && mem_r32(mem_r32(G_SCENE) + 0x2C) == 2 && (mem_r32(mem_r32(G_WORLD)) & 1u)) return p;
    u32 drawn = 0;
    for (u32 i = 0; i < 3; ++i) {
        const u32 fr = mem_r8(mem_r32(K_FACE) + i + 4);
        if (!fr) continue;
        const s32 n = ((s32)(fr)) - 1, per = ((s32)(mem_r8(t + 2)));
        const s32 q = n / per, rem = n % per;
        const u32 v = ((u32)(rem)) * mem_r8(t + 1);
        ++drawn;
        mem_w8(p + 3, 4);
        mem_w8(p + 7, mem_r8(t + 6) ? 0x66u : 0x64u);
        mem_w8(p + 4, mem_r8(t + 3));
        mem_w8(p + 5, mem_r8(t + 4));
        mem_w8(p + 6, mem_r8(t + 5));
        mem_w16(p + 8, mem_r8(t + 7));
        mem_w8(p + 0xC, 0);
        mem_w16(p + 0xA, mem_r16(t + 8 + 2 * i));
        mem_w16(p + 0x10, mem_r8(t));
        mem_w16(p + 0x12, mem_r8(t + 1));
        if (mem_r32(mem_r32(K_FACE)) == 6 && i == 1) mem_w16(p + 0x12, 0x8A);
        mem_w16(mem_r32(K_FACE) + 0x1E, 0x4A16);
        mem_w16(p + 0xE, ((((u32)(q)) & 7u) << 6) + 0x4A16);
        mem_w8(p + 0xD, v);
        ot_link(ot, p);
        const u32 tp = p + 0x14;
        mem_w8(tp + 3, 1);
        mem_w32(tp + 4, ((mem_r16(mem_r32(K_FACE) + 0x1C) + ((u32)(q >> 1))) & 0x9FFu) | 0xE1000200u);
        ot_link(ot, tp);
        p += 0x1C;
    }
    if ((mem_r8(t + 0xF) & 0x10u) && drawn > 0) {
        const u32 label = mem_r8(0x800BCE8Eu);
        if (label) p = face_label(ot, p, label - 1);
    }
    return p;
}

/* 8002D10C */
u32 face_quads(u32 ot, u32 p)
{
    
    const u32 t = 0x800B03ACu + 20 * mem_r32(mem_r32(K_FACE));
    for (u32 i = 0; i < 3; ++i) {
        const u32 fr = mem_r8(mem_r32(K_FACE) + i + 4);
        if (!fr) continue;
        const s32 n = ((s32)(fr)) - 1, per = ((s32)(mem_r8(t + 2)));
        const s32 q = n / per, rem = n % per;
        const u32 v = ((u32)(rem)) * mem_r8(t + 1);
        const u32 x = mem_r8(t + 7), y = mem_r16(t + 8 + 2 * i);
        const u32 w = mem_r8(t), h = mem_r8(t + 1);
        mem_w8(p + 3, 9);
        mem_w8(p + 7, mem_r8(t + 6) ? 0x2Eu : 0x2Cu);
        mem_w8(p + 4, mem_r8(t + 3));
        mem_w8(p + 5, mem_r8(t + 4));
        mem_w8(p + 6, mem_r8(t + 5));
        mem_w16(p + 8, x);
        mem_w16(p + 0xA, y);
        mem_w16(p + 0x10, x + w);
        mem_w16(p + 0x12, y);
        mem_w16(p + 0x18, x);
        mem_w16(p + 0x1A, y - 1 + 2 * h);
        mem_w16(p + 0x20, x + w);
        mem_w8(p + 0xC, 0);
        mem_w8(p + 0xD, v);
        mem_w16(p + 0x22, y - 1 + 2 * h);
        mem_w8(p + 0x15, v);
        mem_w8(p + 0x1C, 0);
        mem_w8(p + 0x14, w);
        mem_w8(p + 0x1D, h + v);
        mem_w8(p + 0x24, w);
        mem_w8(p + 0x25, h + v);
        mem_w16(p + 0xE, ((((u32)(q)) & 7u) << 6) + 0x4A16);
        mem_w16(p + 0x16, mem_r16(mem_r32(K_FACE) + 0x1C) + ((u32)(q >> 1)));
        ot_link(ot, p);
        p += 0x28;
    }
    return p;
}

/* 8002D560 */
u32 face_label(u32 ot, u32 p, u32 k)
{
    
    const u32 st = mem_r32(mem_r32(K_FACE));
    const u32 t = 0x800B03ACu + 20 * st;
    mem_w8(p + 3, 4);
    mem_w8(p + 7, mem_r8(t + 6) ? 0x66u : 0x64u);
    mem_w8(p + 4, mem_r8(t + 3));
    mem_w8(p + 5, mem_r8(t + 4));
    mem_w8(p + 6, mem_r8(t + 5));
    if (!mem_r32(mem_r32(K_FACE))) {
        mem_w16(p + 8, 0x84);
        mem_w16(p + 0xA, 0x38);
    } else {
        mem_w16(p + 8, mem_r8(t + 7) - 4);
        mem_w16(p + 0xA, mem_r16(t + 8) - 6);
    }
    const u32 l = 0x800B0488u + 4 * k;
    mem_w8(p + 0xC, mem_r8(l));
    mem_w8(p + 0xD, mem_r8(l + 1));
    mem_w16(p + 0x10, mem_r8(l + 2));
    mem_w16(p + 0xE, 0x7FD8);
    mem_w16(p + 0x12, mem_r8(l + 3));
    ot_link(ot, p);
    const u32 tp = p + 0x14;
    mem_w8(tp + 3, 1);
    mem_w32(tp + 4, 0xE1000236u);
    ot_link(ot, tp);
    return p + 0x1C;
}
