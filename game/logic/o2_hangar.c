/*
 * o2_hangar.c - translated from upstream AC3-decomp engine/sim/game/o2_hangar.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_H (0x80112DA8u)

/* 800FF390 */
void o2_hangar_camera(u32 h)
{
    
    GUEST_FRAME(f, 0x28);
    mem_w32(h + 0x78, 200);
    mem_w16(h + 0x70, 0x100);
    mem_w16(h + 0x108, 0x200);
    mem_w16(h + 0x6C, 0);
    mem_w32(h + 0x7C, 0);
    mem_w16(h + 0x72, 0);
    mem_w16(h + 0x10A, 0);
    mem_w32(h + 0xC, 0);
    const u32 rect = FRAME_AT(f, 0x10);
    mem_w32(rect, mem_r32(0x800CD76Cu));
    mem_w32(rect + 4, mem_r32(0x800CD770u));
    mem_w16(h + 0xB0, 0xF);
    mem_w16(h + 0xB2, 0x347F);
    mem_w16(h + 0xB6, 0xC0);
    mem_w16(h + 0xB4, 0);
    mem_w16(h + 0xB8, 0x1F);
    mem_w16(h + 0xBA, 0x1F);
    psx_store_image(rect, h + 0xBC);
    for (u32 k = 0; k < 2; ++k) mem_w32(h + 4 * k, mem_alloc(0x400));
    for (u32 i = 0; i < 64; ++i) {
        mem_w32(mem_r32(h + 0x80) + 8 * i, 0);
        mem_w32(mem_r32(h + 0x80) + 8 * i + 4, 0);
        mem_w32(mem_r32(h + 0x84) + 16 * i, 0);
        mem_w32(mem_r32(h + 0x84) + 16 * i + 4, 0);
        const s32 a = ((s32)(8 * 0xC35 * i));
        mem_w32(mem_r32(h + 0x84) + 16 * i + 8, ((u32)(0x5DA8 - (a >> 6))));
    }
}

/* 801009AC */
void o2_hangar_stars(u32 h)
{
    
    GUEST_FRAME(f, 0x28);
    for (u32 i = 0; i < 48; ++i) {
        mem_w16(mem_r32(h + 0xDC) + 2 * i, ((u32)(lib_rand() % 64)));
        const s32 c = rcos(lib_rand() & 0xFFF);
        const s32 rc = lib_rand() % 1536;
        mem_w32(mem_r32(h + 0xE0) + 16 * i, ((u32)(c * rc / 4096)));
        const s32 s = rsin(lib_rand() & 0xFFF);
        const s32 rs = lib_rand() % 1536;
        mem_w32(mem_r32(h + 0xE0) + 16 * i + 4, ((u32)(s * rs / 4096)));
        mem_w32(mem_r32(h + 0xE0) + 16 * i + 8, ((u32)(lib_rand() % 1562)));
        const u32 p = mem_r32(h + 0xE0) + 16 * i;
        const s32 x = mem_r32s(p);
        mem_w32(p, ((u32)(x >= 0 ? x + 384 : x - 384)));
        const s32 y = mem_r32s(p + 4);
        mem_w32(p + 4, ((u32)(y >= 0 ? y + 384 : y - 384)));
    }
}

/* 80100FDC */
void o2_hangar_streak(u32 k, u32 h)
{
    
    GUEST_FRAME(f, 0x30);
    const s32 z = lib_rand() & 0x3FFF;
    const s32 xe = 160 * z / 250, ye = 240 * z / 250;
    const s32 edge = lib_rand() & 3;
    const u32 pos = mem_r32(mem_r32(h + 0xF4) + 4 * k), rot = mem_r32(mem_r32(h + 0xF0) + 4 * k);
    void set_pos(s32 x, s32 y) {
        const u32 p = mem_r32(mem_r32(h + 0xF4) + 4 * k);
        mem_w32(p, ((u32)(x)));
        mem_w32(mem_r32(mem_r32(h + 0xF4) + 4 * k) + 4, ((u32)(y)));
        mem_w32(mem_r32(mem_r32(h + 0xF4) + 4 * k) + 8, ((u32)(z)));
    }
    (void)pos;
    (void)rot;
    u32 a0, a1;
    if (edge == 1) {
        const s32 x = -((s32)(((s16)(xe))));
        const s32 r = lib_rand();
        set_pos(x, (r % 480 - 240) * z / 250);
        a0 = lib_rand() & 0x1FF;
        mem_w16(mem_r32(mem_r32(h + 0xF0) + 4 * k), a0);
        a1 = lib_rand() & 0x5FF;
    } else if (edge == 2 || edge == 3) {
        const s32 r = lib_rand();
        const s32 x = (r % 320 - 160) * z / 250;
        const s32 y = edge == 2 ? ((s16)(ye)) : -((s32)(((s16)(ye))));
        set_pos(x, y);
        a0 = lib_rand() & (edge == 2 ? 0xDFFu : 0x5FFu);
        mem_w16(mem_r32(mem_r32(h + 0xF0) + 4 * k), a0);
        a1 = lib_rand() & 0xFFF;
    } else {
        const s32 x = ((s16)(xe));
        const s32 r = lib_rand();
        set_pos(x, (r % 480 - 240) * z / 250);
        a0 = lib_rand() & 0x1FF;
        mem_w16(mem_r32(mem_r32(h + 0xF0) + 4 * k), a0);
        a1 = lib_rand() & 0xDFF;
    }
    mem_w16(mem_r32(mem_r32(h + 0xF0) + 4 * k) + 2, a1);
    mem_w16(mem_r32(mem_r32(h + 0xF0) + 4 * k) + 4, 0);
    for (u32 i = 1; i < 15; ++i) {
        const u32 r = mem_r32(mem_r32(h + 0xF0) + 4 * k) + 8 * i;
        mem_w16(r, mem_r16(r - 8));
        mem_w16(r + 2, mem_r16(r - 6));
        mem_w16(r + 4, mem_r16(r - 4));
        const u32 p = mem_r32(mem_r32(h + 0xF4) + 4 * k) + 16 * i;
        mem_w32(p, mem_r32(p - 16));
        mem_w32(p + 4, mem_r32(p - 12));
        mem_w32(p + 8, mem_r32(p - 8));
    }
}

/* 80101570 */
void o2_hangar_streaks(u32 h)
{
    
    GUEST_FRAME(f, 0x28);
    mem_w32(h + 0xF0, mem_alloc(12));
    mem_w32(h + 0xF4, mem_alloc(12));
    mem_w32(h + 0xF8, mem_alloc(40));
    for (u32 k = 0; k < 3; ++k) {
        mem_w32(mem_r32(h + 0xF0) + 4 * k, mem_alloc(120));
        const u32 b = mem_alloc(240);
        mem_w32(mem_r32(h + 0xF4) + 4 * k, b);
        o2_hangar_streak(k, h);
    }
    mem_w32(mem_r32(h + 0xF8), 0);
    mem_w32(mem_r32(h + 0xF8) + 4, 0);
    s32 a = -512;
    for (u32 i = 1; i < 5; ++i, a += 1024) {
        const s32 c = rcos(a), s = rsin(a);
        mem_w32(mem_r32(h + 0xF8) + 8 * i, (((u32)(c / 32)) & 0xFFFFu) | (((u32)(s / 32)) << 16));
        mem_w32(mem_r32(h + 0xF8) + 8 * i + 4, 0);
    }
    mem_w32(h + 0xFC, 0);
    mem_w32(h + 0x100, 512);
}

/* 80101EE4 */
void o2_hangar_alloc(void)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 h = mem_alloc(0x110);
    mem_w32(K_H, h);
    mem_w32(h + 0x80, mem_alloc(0x200));
    mem_w32(h + 0x84, mem_alloc(0x400));
    mem_w32(h + 0xDC, mem_alloc(0x60));
    mem_w32(h + 0xE0, mem_alloc(0x300));
    mem_w32(h + 0x104, mem_alloc(0x80));
    for (u32 i = 0; i < 16; ++i) {
        mem_w16(mem_r32(h + 0x104) + 8 * i, ((u32)(rcos(((s32)(i << 8))) / 2)));
        mem_w16(mem_r32(h + 0x104) + 8 * i + 2, ((u32)(rsin(((s32)(i << 8))) / 2)));
        mem_w16(mem_r32(h + 0x104) + 8 * i + 4, 0);
    }
    mem_w32(h + 0xC, 0);
    mem_w32(h + 0x14, 0);
    mem_w32(h + 0x18, 0);
    mem_w32(h + 0x1C, 0);
    o2_hangar_camera(h);
    o2_hangar_stars(h);
    o2_hangar_streaks(h);
}

/* 800FF100 */
void o2_hangar_frame(u32 ot)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 h = mem_r32(K_H);
    const u32 t = mem_r32(h + 4 * mem_r32(mem_r32(G_SCENE) + 4));
    mem_w32(h + 8, t);
    gpu_clear_otag_r(t, 256);
    const u32 t0 = mem_r32(mem_r32(K_H) + 8);
    mem_w32(t0, (mem_r32(t0) & 0xFF000000u) | (mem_r32(ot) & 0x00FFFFFFu));
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | ((t0 + 1020) & 0x00FFFFFFu));
}

/* 800FF2BC */
u32 o2_hangar_fly(void)
{
    
    GUEST_FRAME(f, 0x18);
    sound_play(98);
    const u32 h = mem_r32(K_H);
    mem_w32(h + 0x14, 1);
    mem_w32(h + 0x20, 0);
    return 1;
}

/* 8010097C */
u32 o2_hangar_effect2(u32 state)
{
    
    const u32 h = mem_r32(K_H);
    mem_w32(h + 0x18, state);
    mem_w32(h + 0x24, 0);
    return state;
}

/* 8010084C */
u32 o2_hangar_flight(u32 h, u32 s, u32 p)
{
    
    GUEST_FRAME(f, 0x20);
    o2_hangar_tunnel_camera(h, s);
    p = o2_hangar_tunnel_draw(h, s, p);
    p = o2_hangar_lights_draw(h, s, p);
    const u32 st = mem_r32(h + 0x14);
    if (st == 1) {
        if (mem_r32s(h + 0x20) / 8 < 12) return p;
        mem_w32(h + 0x20, 0);
        mem_w32(h + 0x14, 2);
        for (u32 k = 0; k < 5; ++k) mem_w32(mem_r32(0x80112DC4u) + 0x130 + 4 * k, sound_play(93 + k));
        return p;
    }
    if (st == 3 && mem_r32s(h + 0x20) / 8 >= 12) {
        mem_w32(h + 0x20, 0);
        mem_w32(h + 0x14, 0);
    }
    return p;
}

/* 80101FEC */
u32 o2_hangar_draw(u32 p)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 h = mem_r32(K_H);
    gte_ctc2(24, 0xA00000);
    gte_ctc2(25, 0xF00000);
    gte_ctc2(26, 250);
    gte_ctc2(27, ((u32)(-11184)));
    gte_ctc2(28, 0x1555000);
    const u32 e1 = mem_r32(h + 0x14), e2 = mem_r32(h + 0x18);
    if (e1) p = o2_hangar_flight(h, G_SCRATCH, p);
    if (e2) p = o2_hangar_stars_draw(h, G_SCRATCH, p);
    if (!e1 && !e2 && mem_r32(h + 0x1C)) p = o2_hangar_trails_tick(h, G_SCRATCH, p);
    mem_w32(h + 0xC, mem_r32(h + 0xC) + 1);
    return p;
}
