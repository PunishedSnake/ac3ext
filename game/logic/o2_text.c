/*
 * o2_text.c - translated from upstream AC3-decomp engine/sim/game/o2_text.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_E (0x80112E00u)

static u32 E(void)
{ return mem_r32(K_E); }

/* 800F33A8 */
void o2_text_at(u32 x, u32 y)
{
    
    const u32 v = (x & 0xFFFFu) | (y << 16);
    mem_w32(E() + 0xA8E4, v);
    mem_w32(E() + 0xA8E8, v);
}

/* 800F33D0 */
void o2_text_rgb(u32 r, u32 g, u32 b)
{
    
    mem_w32(E() + 0xA8CC, r | (g << 8) | (b << 16));
}

void o2_text_tpage(void)
{
    const u32 e = E();
    const u32 ty = mem_r16(e + 0xA8F6), tx = mem_r16(e + 0xA8F4);
    mem_w16(e + 0xA8EC, ((mem_r8(e + 0xA909) & 3u) << 5) | ((ty & 0x100u) >> 4) | ((tx & 0x3FFu) >> 6) | ((ty & 0x200u) << 2));
}

/* 800F33F8 */
void o2_text_semi(s32 abr)
{
    
    if (((s16)(abr)) == -1) {
        mem_w8(E() + 0xA908, 0);
        mem_w8(E() + 0xA909, 0);
    } else {
        mem_w8(E() + 0xA908, 1);
        mem_w8(E() + 0xA909, ((u32)(abr)));
    }
    o2_text_tpage();
}

/* 800F34B0 */
void o2_text_frame_mode(u32 v)
{
    
    mem_w16(E() + 0xA910, v);
}

/* 800F34C8 */
void o2_text_fold(u32 on, u32 a, u32 b)
{
    
    mem_w8(E() + 0xA90B, on);
    mem_w16(E() + 0xA90C, a);
    mem_w16(E() + 0xA90E, b);
}

/* 800F35B8 */
void o2_text_font(u32 k)
{
    
    const u32 e = E();
    void base(u32 w, u32 h, u32 row, u32 a903, u32 tx, u32 ty, u32 cx, u32 cy) {
        mem_w8(e + 0xA900, w);
        mem_w8(e + 0xA901, h);
        mem_w8(e + 0xA902, row);
        mem_w8(e + 0xA903, a903);
        mem_w16(e + 0xA8F4, tx);
        mem_w16(e + 0xA8F6, ty);
        mem_w16(e + 0xA8FC, cx);
        mem_w16(e + 0xA8FE, cy);
    }
    switch (k) {
    case 1:
        base(6, 6, 32, 0, 320, 320, 320, 344);
        mem_w16(e + 0xA8F0, 16);
        mem_w16(e + 0xA8F2, 2);
        mem_w8(e + 0xA908, 0);
        mem_w8(e + 0xA909, 0);
        break;
    case 2:
        base(6, 6, 32, 0, 392, 280, 384, 510);
        mem_w16(e + 0xA8F2, 2);
        mem_w16(e + 0xA8F0, 32);
        mem_w8(e + 0xA908, 0);
        mem_w8(e + 0xA909, 0);
        break;
    case 3: case 4:
        base(16, 21, 33, 1, 768, k == 3 ? 382u : 256u, 400, 45);
        mem_w16(e + 0xA8F0, 16);
        mem_w16(e + 0xA8F2, 1);
        mem_w8(e + 0xA90A, 4);
        mem_w32(e + 0xA904, k == 3 ? 0x8010BB38u : 0x8010BAD8u);
        mem_w8(e + 0xA908, 1);
        mem_w8(e + 0xA909, 2);
        break;
    case 5:
        base(12, 16, 33, 1, 832, 0, 416, 19);
        mem_w16(e + 0xA8F0, 21);
        mem_w16(e + 0xA8F2, 1);
        mem_w8(e + 0xA90A, 4);
        mem_w32(e + 0xA904, 0x8010BBB0u);
        mem_w8(e + 0xA908, 0);
        mem_w8(e + 0xA909, 0);
        break;
    case 6:
        base(12, 16, 33, 1, 832, 0, 416, 21);
        mem_w16(e + 0xA8F0, 21);
        mem_w16(e + 0xA8F2, 1);
        mem_w8(e + 0xA90A, 4);
        mem_w32(e + 0xA904, 0x8010BBB0u);
        mem_w8(e + 0xA908, 1);
        mem_w8(e + 0xA909, 2);
        break;
    case 7:
        base(6, 10, 48, 0, 384, 384, 400, 511);
        mem_w16(e + 0xA8F0, 25);
        mem_w16(e + 0xA8F2, 1);
        mem_w8(e + 0xA90A, 6);
        mem_w8(e + 0xA908, 0);
        mem_w8(e + 0xA909, 0);
        break;
    case 8: case 9:
        base(8, 29, 48, 1, k == 8 ? 918u : 896u, 384, 432, k == 8 ? 47u : 48u);
        mem_w16(e + 0xA8F0, 12);
        mem_w16(e + 0xA8F2, 1);
        mem_w8(e + 0xA90A, 6);
        mem_w8(e + 0xA908, 0);
        mem_w8(e + 0xA909, 0);
        mem_w32(e + 0xA904, k == 8 ? 0x8010BB98u : 0x8010BBA4u);
        break;
    default: break;
    }
    o2_text_tpage();
    const u32 e2 = E();
    mem_w16(e2 + 0xA8EE, (mem_r16(e2 + 0xA8FE) << 6) | ((mem_r16(e2 + 0xA8FC) >> 4) & 0x3Fu));
    mem_w16(e2 + 0xA8F8, ((u32)(((s32)(((s16)(mem_r16s(e2 + 0xA8F4) % 64)))) << 2)));
    mem_w16(e2 + 0xA8FA, ((u32)(mem_r16s(e2 + 0xA8F6) % 256)));
}

/* 800F3C14 */
void o2_text_setup(void)
{
    
    GUEST_FRAME(f, 0x30);
    mem_w32(K_E, mem_alloc(0xA914));
    for (u32 k = 0; k < 2; ++k) {
        const u32 b = mem_alloc(4);
        const u32 e = E();
        mem_w32(e + 0xA8D4 + 4 * k, b);
        mem_w8(e + 0xA908, 0);
        mem_w32(e + 0x8CA4, e + 24004 + 6000 * k);
        mem_w8(E() + 0xA909, 0);
        o2_text_font(4);
        for (u32 i = 0; i < 300; ++i) {
            const u32 p = mem_r32(E() + 0x8CA4);
            mem_w8(p + 3, 4);
            mem_w8(p + 7, 100);
            mem_w8(p + 4, 0x80);
            mem_w8(p + 5, 0x80);
            mem_w8(p + 6, 0x80);
            mem_w32(E() + 0x8CA4, p + 20);
        }
    }
    mem_w32(E() + 0xA8D0, 0);
    mem_w8(E() + 0xA90B, 0);
    o2_text_at(10, 200);
    o2_text_rgb(128, 128, 128);
}

/* 800F3DB4 */
void o2_text_frame(u32 ot)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 k = mem_r32(mem_r32(G_SCENE) + 4);
    const u32 e = E();
    mem_w32(e + 0x5DC0, e + 12000 * k);
    mem_w32(e + 0x8CA4, e + 6000 * k + 24004);
    mem_w32(e + 0xA8C8, e + 3600 * k + 36008);
    const u32 t = mem_r32(e + 0xA8D4 + 4 * k);
    mem_w32(e + 0xA8DC, t);
    mem_w32(e + 0xA8E0, t);
    gpu_clear_otag_r(t, 1);
    const u32 e2 = E();
    const u32 tt = mem_r32(e2 + 0xA8DC);
    mem_w32(tt, (mem_r32(tt) & 0xFF000000u) | (mem_r32(ot) & 0x00FFFFFFu));
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (mem_r32(e2 + 0xA8DC) & 0x00FFFFFFu));
}
