/*
 * loading.c - translated from upstream AC3-decomp engine/sim/game/loading.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_LOAD_SCREEN (0x800BCBE0u)

#define K_DISPLAY (0x800BCE48u)

#define K_MISSION_RECORDS (0x800B0B08u)

#define K_BRIEFING_RECORDS (0x800B0B84u)

#define K_LEVEL_NAMES (0x800B0D90u)

#define K_MISSION_NAMES (0x800B0CA0u)

#define K_CURSOR (0x800BCC0Cu)

#define K_ZOOM_SIZES (0x800239A0u)

#define K_SAVED (0x1F800008u)

static s32 mul_local(s32 a, s32 b)
{ return ((s32)(((u32)(a)) * ((u32)(b)))); }

void lib_srand(u32 seed)
{ mem_w32(0x800CBF58u, seed); }

/* 800357C0 */
u32 loading_frame(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 at = cd_current();
    const u32 sc = mem_r32(G_SCENE);
    u32 kind = 0;
    if (at == ((u32)(mem_r16s(K_MISSION_RECORDS + 2u * ((u32)(mem_r16s(sc + SC_MISSION))))))) kind = 1;
    else if (at == ((u32)(mem_r16s(K_BRIEFING_RECORDS + 2u * ((u32)(mem_r16s(sc + SC_AIRCRAFT))))))) kind = 2;
    if (kind) {
        mem_w8(mem_r32(K_LOAD_SCREEN) + 6, kind);
        mem_w16(mem_r32(K_LOAD_SCREEN) + 2, ((u32)(load_progress(0))));
    }
    if (mem_r16s(mem_r32(K_LOAD_SCREEN)) <= 0) loading_start();
    if (mem_r16(mem_r32(K_LOAD_SCREEN)) - 1u < 2u) {
        const u32 s = mem_r32(G_SCENE);
        mem_w32(s + 20, loading_clear(mem_r32(s + 12), mem_r32(s + 20), 0));
    }
    if (mem_r16s(mem_r32(K_LOAD_SCREEN)) >= 3) loading_draw();
    const u32 l = mem_r32(K_LOAD_SCREEN);
    const u32 r = mem_r32(l + 8) == 0 ? 0x04000000u : 0u;
    mem_w16(l, mem_r16(l) + 1);
    return r;
}

/* 80037070 */
void loading_start(void)
{
    
    GUEST_FRAME(f, 0x18);
    mem_w8(mem_r32(K_LOAD_SCREEN) + 5, 0);
    const u32 k = mem_r8(mem_r32(K_LOAD_SCREEN) + 4);
    if (k == 0 || k == 1) {
        loading_reset();
    } else if (k == 2) {
        const u32 sc = mem_r32(G_SCENE);
        mem_w32(mem_r32(G_SCENE) + 20, loading_copy(mem_r32(sc + 12), mem_r32(sc + 20)));
    }
}

/* 80037108 */
void loading_draw(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 k = mem_r8(mem_r32(K_LOAD_SCREEN) + 4);
    if (k > 2) return;
    const u32 sc = mem_r32(G_SCENE);
    u32 p;
    if (k == 0) p = loading_panel(mem_r32(sc + 8), mem_r32(sc + 20));
    else if (k == 1) p = loading_zoom(mem_r32(sc + 8), mem_r32(sc + 20));
    else p = loading_stars(mem_r32(sc + 8), mem_r32(sc + 20));
    mem_w32(mem_r32(G_SCENE) + 20, p);
}

/* 800369C8 */
void loading_reset(void)
{
    
    const u32 d = mem_r32(K_DISPLAY);
    mem_w8(d + 16, 0);
    mem_w32(d, mem_r32(d) | 8u);
    mem_w8(mem_r32(K_DISPLAY) + 17, 0xC);
    mem_w8(mem_r32(K_DISPLAY) + 18, 0);
    const u32 l = mem_r32(K_LOAD_SCREEN);
    mem_w32(l + 0x10, 0xF8000000u);
    mem_w32(l + 0x14, 0x00A00000u);
    mem_w32(l + 0x1C, 0xC7);
    mem_w32(l + 0x20, 4);
    mem_w8(l + 0x28, 0);
    mem_w32(l + 0x38, 0);
    mem_w32(l + 0x0C, 0);
    mem_w32(l + 0x18, 0);
    mem_w32(l + 0x24, 0);
    mem_w32(l + 0x34, 0x2C3B2);
    mem_w16(l + 0x32, 0);
    mem_w8(l + 0x29, 0xFF);
    mem_w8(l + 0x2A, 0);
    mem_w8(l + 0x2C, 0);
    mem_w8(l + 0x2D, 0x83);
    mem_w8(l + 0x2E, 0);
    mem_w16(l + 0x30, 0);
}

/* 800362A0 */
u32 loading_clear(u32 ot, u32 p, s32 level)
{
    
    mem_w32(p, (((p + 0xC) << 8) >> 8) | 0x02000000u);
    mem_w32(p + 4, 0xE6000001u);
    mem_w32(p + 8, 0);
    u32 mode = 0xE1000220u;
    if (level < 0) {
        level = -level;
        mode = 0xE1000240u;
    }
    mem_w32(p + 0xC, (((p + 0x14) << 8) >> 8) | 0x01000000u);
    mem_w32(p + 0x10, mode);
    const u32 t = p + 0x14;
    const u32 lv = ((u32)(level));
    mem_w32(t, 0x03000000u);
    mem_w32(t + 4, lv | (lv << 8) | (lv << 16) | 0x62000000u);
    mem_w16(t + 0xC, 0x140);
    mem_w16(t + 0xE, 0xF0);
    mem_w32(t + 0x10, 0x02000000u);
    mem_w16(t + 8, 0);
    mem_w16(t + 0xA, 0);
    mem_w32(t + 0x14, 0xE6000000u);
    mem_w32(t + 0x18, 0);
    ot_link(ot, t + 0x10);
    ot_link(ot, t);
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (p & 0x00FFFFFFu));
    return t + 0x1C;
}

/* 80036440 */
u32 loading_copy(u32 ot, u32 p)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 d = mem_r32(K_DISPLAY);
    mem_w32(d, mem_r32(d) | 4u);
    const bool second = mem_r32(mem_r32(G_SCENE) + 4) != 0;
    const u32 sy = second ? 0x100u : 0u, dy = second ? 0u : 0x100u;
    mem_w32(FRAME_AT(f, 0x10), 0);
    mem_w32(FRAME_AT(f, 0x14), dy);
    mem_w32(FRAME_AT(f, 0x18), 0x140);
    mem_w32(FRAME_AT(f, 0x1C), 0xF0);
    return vram_copy_packet(ot, p, 0, sy, 0, dy, 0x140, 0xF0);
}

/* 800364C4 */
u32 loading_stars(u32 ot, u32 p)
{
    
    GUEST_FRAME(f, 0x58);
    const u32 t = mem_r32(mem_r32(G_SCENE) + 0x20);
    const u32 ang = FRAME_AT(f, 0x10), mat = FRAME_AT(f, 0x18);
    const u32 s = mem_r16(G_SIN_COS + ((t << 2) & 0x7FFCu));
    mem_w16(ang, s);
    mem_w16(ang + 2, s);
    mem_w16(ang + 4, s);
    rot_matrix_yxz(ang, mat);
    for (u32 i = 0; i < 5; ++i) gte_ctc2(i, mem_r32(mat + 4 * i));
    const u32 sx = mem_r16(G_SIN_COS + ((t << 4) & 0x7FF0u));
    const u32 sz = mem_r16(G_SIN_COS + 2 * ((t << 4) & 0x3FFFu));
    const s32 ty = ((s16)(s)) >> 1, tx = ((s16)(sx)) >> 1, tz = ((s16)(sz)) >> 1;
    mem_w16(ang + 2, ((u32)(ty)));
    mem_w16(ang, ((u32)(tx)));
    mem_w16(ang + 4, ((u32)(tz)));
    gte_ctc2(5, ((u32)(tx)));
    gte_ctc2(6, ((u32)(ty)));
    gte_ctc2(7, ((u32)(tz)));
    gte_ctc2(26, ((u32)((rcos(((s32)(t << 4))) >> 6) + 300)));
    set_geom_offset(160, 120);
    return starfield(ot, p);
}

/* 80083FE0 */
u32 starfield(u32 ot, u32 p)
{
    
    GUEST_FRAME(f, 0x38);
    const u32 s = G_SCRATCH;
    for (u32 i = 0; i < 5; ++i) mem_w32(K_SAVED + 4 * i, gte_cfc2(i));
    gte_mtc2(0, 0);
    gte_mtc2(1, 0x1C00);
    gte_op(0x480012);
    mem_w32(p, (((p + 0x14) << 8) >> 8) | 0x04000000u);
    mem_w32(p + 4, 0xE1000240u);
    mem_w32(p + 8, 0x620F1F1Fu);
    mem_w32(p + 0xC, 0);
    mem_w32(p + 0x10, 0x00F00140u);
    mem_w32(p + 0x14, (((p + 0x1C) << 8) >> 8) | 0x01000000u);
    mem_w32(p + 0x18, 0xE1000220u);
    mem_w32(s + 0x28, ((u32)(lib_rand())));
    lib_srand(0x2FD);
    transpose_matrix(K_SAVED, K_SAVED);
    const u32 cx = 0u - gte_mfc2(25), cy = 0u - gte_mfc2(26), cz = 0u - gte_mfc2(27);
    mem_w16(s, (cx & 0x1FFFu) - 0x1000u);
    mem_w16(s + 2, (cy & 0x1FFFu) - 0x1000u);
    mem_w32(s + 0x1C, cx);
    mem_w32(s + 0x20, cy);
    mem_w32(s + 0x24, cz);
    mem_w16(s + 4, (cz & 0x1FFFu) - 0x1000u);
    for (u32 i = 0; i < 5; ++i) gte_ctc2(i, mem_r32(K_SAVED + 4 * i));
    gte_ctc2(5, 0);
    gte_ctc2(6, 0);
    gte_ctc2(7, 0x1C00);
    gte_ctc2(21, 0x360);
    gte_ctc2(22, 0x370);
    gte_ctc2(23, 0x380);
    gte_mtc2(6, 0x6AC0B0A0u);
    u32 n = 0, q = p + 0x1C;
    for (u32 i = 0; i < 0x200; ++i) {
        gte_mtc2(0, mem_r32(s));
        gte_mtc2(1, mem_r32(s + 4));
        const u32 bx = mem_r32(s + 0x1C), by = mem_r32(s + 0x20);
        gte_op(0x180001);
        mem_w16(s, ((bx + ((u32)(lib_rand()))) & 0x1FFFu) - 0x1000u);
        mem_w16(s + 2, ((by + ((u32)(lib_rand()))) & 0x1FFFu) - 0x1000u);
        mem_w16(s + 4, ((mem_r16(s + 0x24) + ((u32)(lib_rand()))) & 0x1FFFu) - 0x1000u);
        const u32 sxy = gte_mfc2(14);
        const s32 sz = ((s32)(gte_mfc2(19)));
        if (((u32)(((s32)(sxy)) >> 16)) >= 0xF1u) continue;
        if (((u32)(((s32)(((s16)(sxy)))))) >= 0x141u) continue;
        s32 d = sz - 0x1C00;
        if (d < 0) d = 0x1C00 - sz;
        if (d >= 0x1000) continue;
        gte_mtc2(8, ((u32)(d)));
        const u32 e = q + 4 + 8 * n;
        gte_op(0x780010);
        mem_w32(e + 4, sxy);
        if (++n >= 7) {
            mem_w32(q, (((q + 0x3C) << 8) >> 8) | 0x0E000000u);
            q += 0x3C;
            n = 0;
        }
        mem_w32(e, gte_mfc2(22));
    }
    u32 end;
    if (n) {
        end = q + 8 * n + 4;
        mem_w32(q, n << 25);
    } else {
        end = q;
        q = p + 0x14;
        if (q + 8 != end) q = end - 0x3C;
    }
    ot_link(ot, q);
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (p & 0x00FFFFFFu));
    lib_srand(mem_r32(s + 0x28));
    return end;
}

/* 80036A84 */
u32 loading_panel(u32 ot, u32 p)
{
    
    GUEST_FRAME(f, 0x30);
    const u32 k = mem_r8(mem_r32(K_LOAD_SCREEN) + 6);
    s32 v = k == 1 ? mem_r16s(mem_r32(K_LOAD_SCREEN) + 2) : (k == 2 ? 0x1000 : 0);
    p = loading_text(ot, p);
    if (v > 0x1000) v = 0x1000;
    const s32 rest = 0x1000 - v;
    mem_w8(mem_r32(K_LOAD_SCREEN) + 0x29, ((u32)(mul_local(v, 255) / 4096)));
    mem_w8(mem_r32(K_LOAD_SCREEN) + 0x2D, ((u32)(mul_local(v, 131) / 4096)));
    const u32 l = mem_r32(K_LOAD_SCREEN);
    if (mem_r32s(l + 0x38) < 0xA00) mem_w32(l + 0xC, 0);
    if (v >= 0x401) mem_w32(l + 0xC, mem_r32(l + 0xC) | 0x80u);
    if (v >= 0x501) {
        mem_w32(l + 0x14, ((u32)(mul_local(rest, 0xA00))));
        mem_w32(l + 0xC, mem_r32(l + 0xC) | 1u);
    }
    if (v >= 0x601) {
        const s32 alt = -mul_local(rest, 0x8000);
        mem_w32(l + 0x10, ((u32)(alt)));
        mem_w32(l + 0xC, mem_r32(l + 0xC) | 2u);
        if (alt > 0) mem_w32(l + 0x10, 0);
    }
    if (v >= 0x701) {
        mem_w32(l + 0xC, mem_r32(l + 0xC) | 4u);
        mem_w32(l + 0x34, ((u32)(mul_local(rest, 181170) / 4096)));
    }
    if (v >= 0x801) mem_w32(l + 0xC, mem_r32(l + 0xC) | 0x40u);
    if (v >= 0x901) {
        mem_w32(l + 0x18, ((u32)(v)));
        mem_w32(l + 0xC, mem_r32(l + 0xC) | 0x18u);
        mem_w32(l + 0x1C, ((u32)(mul_local(rest, 199) / 4096)));
        mem_w32(l + 0x20, ((u32)(rest / 1024)));
        mem_w32(l + 0x24, ((u32)(v % 5)));
        if (mem_r32s(l + 0x20) < mem_r32s(l + 0x24)) mem_w32(l + 0x24, mem_r32(l + 0x20));
    }
    if (!mem_r8(mem_r32(G_SCENE) + 0x39E)) p = gauges_build(mem_r32(K_LOAD_SCREEN) + 0xC, ot, p);
    s32 a = ((s32)(((u32)(v)) << 12)) / 768;
    if (a > 0x1000) a = 0x1000;
    const s32 sv = ((s16)(mem_r16(G_SIN_COS + 2 * (((u32)(a)) & 0x3FFFu)))) >> 2;
    const u32 r = FRAME_AT(f, 0x18);
    mem_w16(r + 4, ((u32)(mul_local(sv, 1280) / 4096)));
    if (mem_r16s(r + 4) > 0x140) mem_w16(r + 4, 0x140);
    const s32 h = mul_local(sv, 240) / 4096;
    mem_w16(r + 6, ((u32)(h)));
    mem_w16(r + 2, ((u32)((0xF0 - ((s16)(h))) >> 1)));
    mem_w16(r, ((u32)((0x140 - mem_r16s(r + 4)) >> 1)));
    p = noise_rect_0(ot, p, r, rest * 2);
    s32 lv = mem_r16s(mem_r32(K_LOAD_SCREEN)) << 6;
    if (lv > 0x1000) lv = 0x1000;
    const u32 c0 = (((u32)(mul_local(0x1000 - lv, 131))) >> 4) & 0xFF00u;
    const u32 c1 = ((u32)(((s32)(c0)) >> 1)) & 0xFF00u;
    mem_w32(FRAME_AT(f, 0x10), c1);
    p = loading_bars(ot, p, lv, c0, c1);
    const u32 l2 = mem_r32(K_LOAD_SCREEN);
    mem_w32(l2 + 0x38, mem_r32(l2 + 0x38) + 1);
    return p;
}

/* 80036E84 */
u32 loading_zoom(u32 ot, u32 p)
{
    
    GUEST_FRAME(f, 0x70);
    const u32 tab = FRAME_AT(f, 0x18);
    for (u32 i = 0; i < 17; ++i) mem_w32(tab + 4 * i, mem_r32(K_ZOOM_SIZES + 4 * i));
    const u32 k = mem_r8(mem_r32(K_LOAD_SCREEN) + 6);
    s32 v = k == 1 ? mem_r16s(mem_r32(K_LOAD_SCREEN) + 2) : (k == 2 ? 0x1000 : 0);
    if (v > 0x1000) v = 0x1000;
    const s32 rest = 0x1000 - v;
    p = loading_text(ot, p);
    s32 i = mem_r32s(mem_r32(K_LOAD_SCREEN) + 0x38);
    if (i < 0) i = 0;
    if (i > 0x10) i = 0x10;
    const u32 e = tab + 4u * ((u32)(i));
    const s32 w = mul_local(mem_r16s(e), 320) / 4096;
    mem_w16(FRAME_AT(f, 0x14), ((u32)(w)));
    const s32 h = mul_local(mem_r16s(e + 2), 240) / 4096;
    mem_w16(FRAME_AT(f, 0x10), ((u32)((0x140 - w) >> 1)));
    mem_w16(FRAME_AT(f, 0x16), ((u32)(h)));
    mem_w16(FRAME_AT(f, 0x12), ((u32)((0xF0 - h) >> 1)));
    p = noise_rect_0(ot, p, FRAME_AT(f, 0x10), rest * 2);
    const u32 l = mem_r32(K_LOAD_SCREEN);
    mem_w32(l + 0x38, mem_r32(l + 0x38) + 1);
    return p;
}

/* 80036824 */
u32 loading_text(u32 ot, u32 p)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 sc = mem_r32(G_SCENE);
    if (mem_r16s(mem_r32(K_LOAD_SCREEN)) < 0x28) {
        const u32 s = mem_r32(K_LEVEL_NAMES + 4 * (mem_r32(sc + 0x394) & 3u));
        mem_w32(FRAME_AT(f, 0x10), 0x4000);
        mem_w32(FRAME_AT(f, 0x14), s);
        p = text_line(ot, p, 0xBE, 0x12, 0x4000, s);
    }
    const u32 l = mem_r32(K_LOAD_SCREEN);
    const u32 k = mem_r8(l + 6);
    if (!((k == 1 && mem_r16s(l + 2) > 0) || k == 2)) return p;
    const u32 s = mem_r32(K_MISSION_NAMES + 4u * ((u32)(mem_r16s(mem_r32(G_SCENE) + SC_MISSION))));
    u32 n = 0;
    while (mem_r8(s + n)) ++n;
    const s32 x = ((s32)(0x140u - 8u * n)) >> 1;
    s32 v = mem_r8(l + 6) == 1 ? mem_r16s(l + 2) : 0x1000 - mem_r16s(l + 2);
    if (v < 0) v += 31;
    const u32 color = (((u32)(v >> 5)) & 0xFFu) << 8;
    mem_w32(FRAME_AT(f, 0x10), color);
    mem_w32(FRAME_AT(f, 0x14), s);
    p = text_line(ot, p, ((u32)(x)), 0x76, color, s);
    if (mem_r32(mem_r32(G_SCENE) + 0x20) & 0x10u) {
        mem_w32(FRAME_AT(f, 0x10), color);
        mem_w32(FRAME_AT(f, 0x14), K_CURSOR);
        p = text_line(ot, p, ((u32)(x - 12)), 0x76, color, K_CURSOR);
    }
    return p;
}

/* 800365FC */
u32 loading_bars(u32 ot, u32 p, s32 level, u32 c0, u32 c1)
{
    
    GUEST_FRAME(f, 8);
    const s32 w = mul_local(level, 160) / 4096, h = mul_local(level, 120) / 4096;
    const s32 r = 0x140 - w, b = 0xF0 - h;
    const s32 xy[4][8] = {
        {0, 0, 0x140, 0, w, h, r, h},
        {0x140, 0xF0, 0, 0xF0, r, b, w, b},
        {0, 0xF0, 0, 0, w, b, w, h},
        {0x140, 0, 0x140, 0xF0, r, h, r, b},
    };
    for (u32 i = 0; i < 4; ++i) {
        const u32 q = p + 0x24 * i;
        mem_w8(q + 3, 8);
        mem_w8(q + 7, 0x38);
        mem_w32(q + 4, c0 | 0x38000000u);
        mem_w32(q + 0xC, c0);
        mem_w32(q + 0x14, c1);
        mem_w32(q + 0x1C, c1);
        for (u32 j = 0; j < 4; ++j) {
            mem_w16(q + 8 + 8 * j, ((u32)(xy[i][2 * j])));
            mem_w16(q + 10 + 8 * j, ((u32)(xy[i][2 * j + 1])));
        }
        ot_link(ot, q);
    }
    return p + 0x90;
}

/* 800847A8 */
u32 noise_rect_0(u32 ot, u32 p, u32 rect, s32 level)
{
    
    GUEST_FRAME(f, 0x20);
    if (mem_r16s(rect + 4) <= 0 || mem_r16s(rect + 6) <= 0) return p;
    mem_w32(p, (((p + 0x10) << 8) >> 8) | 0x03000000u);
    mem_w32(p + 4, 0xE1000218u);
    mem_w32(p + 8, 0xE20C4318u);
    mem_w32(p + 0xC, 0);
    gte_mtc2(6, 0x64838383u);
    gte_mtc2(8, ((u32)(0x1000 - level)));
    const u32 q = noise_sprites(p + 0x10, 0x46D6, mem_r32(rect), mem_r32(rect + 4));
    mem_w32(q + 4, 0xE1000220u);
    mem_w32(q, 0x03000000u);
    mem_w32(q + 8, 0xE2000000u);
    mem_w32(q + 0xC, 0);
    ot_link(ot, q);
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (p & 0x00FFFFFFu));
    return q + 0x10;
}
