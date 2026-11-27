/*
 * ground_fx.c - translated from upstream AC3-decomp engine/sim/game/ground_fx.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_FX (0x800BCF90u)

static s32 u8of(s32 v)
{ return v & 0xFF; }

static s32 mix(s32 r)
{ return (r >> 8) | (r << 7); }

u32 fx_flashes(void)
{ return pool_take(mem_r32(K_FX) + 1536, 3, 7); }

u32 fx_debris(void)
{ return pool_take(mem_r32(K_FX) + 4248, 10, 7); }

u32 fx_light(void)
{ return pool_take(mem_r32(K_FX) + 13248, 1, 6); }

u32 fx_timed(void)
{ return pool_take(mem_r32(K_FX) + 14020, 1, 5); }

void fx_timed_add(u32 head, s32 x, s32 y, s32 z, u32 fn)
{
    const u32 p = fx_timed();
    if (!p) return;
    mem_w32(p, head);
    mem_w32(p + 4, ((u32)(x)));
    mem_w32(p + 8, ((u32)(y)));
    mem_w32(p + 12, ((u32)(z)));
    mem_w32(p + 16, fn);
}

/* 80087168 */
void fx_light_at(s32 x, s32 y, s32 z, u32 look)
{
    
    GUEST_FRAME(f, 32);
    const u32 p = fx_light();
    if (!p) return;
    const s32 r = u8of(lib_rand());
    mem_w16(p + 2, (look & 0xFFu) + ((u32)(r & 3)));
    mem_w16(p, 1);
    mem_w32(p + 4, ((u32)(x)));
    mem_w32(p + 8, ((u32)(y)));
    mem_w32(p + 12, ((u32)(z)));
    mem_w16(p + 20, 1);
    mem_w16(p + 22, (look >> 16) + ((u32)(r)));
    mem_w32(p + 16, 1024);
}

/* 8008721C */
void fx_8008721C(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 48);
    s32 vy = -100;
    { const u32 p = fx_flashes(); if (p) {
        const s32 r = lib_rand();
        mem_w32(p, 2686975);
        mem_w16(p + 22, 134);
        mem_w16(p + 16, ((u32)(((r >> 2) & 0x7F) - 64)));
        mem_w16(p + 18, ((u32)(-240)));
        mem_w16(p + 20, ((u32)(((r >> 5) & 0x7F) - 64)));
        mem_w16(p + 24, 528);
        mem_w32(p + 4, ((u32)(x)));
        mem_w32(p + 8, ((u32)(y)));
        mem_w32(p + 12, ((u32)(z)));
        mem_w16(p + 26, ((u32)((r & 0x7F) + 436)));
    } }
    for (s32 k = 0; k < 5; ++k) {
        const u32 q = fx_flashes();
        if (!q) break;
        const s32 r = lib_rand();
        mem_w16(q, 0xFFFF);
        mem_w16(q + 2, ((u32)(k + (r & 1) + 18)));
        mem_w32(q + 4, ((u32)(x + ((u8of(r) - 128) << 11))));
        mem_w32(q + 8, ((u32)(y + ((u8of(r >> 3) - 128) << 11))));
        mem_w32(q + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 11))));
        const s32 s = lib_rand();
        mem_w16(q + 18, ((u32)(vy)));
        vy -= 80;
        mem_w16(q + 16, ((u32)(u8of(s) - 128)));
        mem_w16(q + 20, ((u32)(u8of(s >> 7) - 128)));
        mem_w16(q + 22, 133);
        mem_w16(q + 24, 256);
        mem_w16(q + 26, ((u32)((k << 6) + ((s >> 4) & 0x7F) + 116)));
    }
}

/* 800873E0 */
void fx_800873E0(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 40);
    for (s32 k = 0; k < 16; ++k) {
        const u32 p = fx_debris();
        if (!p) break;
        const s32 r = lib_rand();
        const s32 lo = r & 0xF;
        const s32 a = u8of(r) - 128, c = u8of(r >> 6) - 128, b = u8of(r >> 3);
        s32 vy = 4 * (b - 224);
        mem_w32(p + 8, ((u32)(y + (a << 8))));
        mem_w16(p + 16, ((u32)(4 * a)));
        mem_w32(p + 4, ((u32)(x + (c << 8))));
        mem_w16(p + 20, ((u32)(4 * c)));
        mem_w32(p + 12, ((u32)(z + ((b - 128) << 8))));
        u32 look;
        if (k >= 8) {
            mem_w16(p + 26, ((u32)(lo + 25)));
            look = 405;
            mem_w16(p, 0);
            mem_w16(p + 2, ((u32)(lo + 30)));
            mem_w16(p + 24, 0);
        } else {
            vy -= 384;
            mem_w16(p + 2, ((u32)(lo + 24)));
            mem_w16(p + 24, 5636);
            look = 139;
            mem_w16(p, 0);
            mem_w16(p + 26, ((u32)(4 * lo + 600)));
        }
        mem_w16(p + 22, look);
        mem_w16(p + 18, ((u32)(vy)));
    }
}

/* 80088D60 */
void fx_80088D60(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 40);
    for (s32 k = 0; k < 18; ++k) {
        const u32 p = fx_debris();
        if (!p) break;
        const s32 r = lib_rand();
        const s32 a = u8of(r) - 128, c = u8of(r >> 6) - 128, b = u8of(r >> 3) - 128;
        s32 vy = 4 * b - 384;
        mem_w32(p + 8, ((u32)(y + (a << 8))));
        mem_w16(p + 16, ((u32)(4 * a)));
        mem_w32(p + 4, ((u32)(x + (c << 8))));
        mem_w16(p + 20, ((u32)(4 * c)));
        mem_w32(p + 12, ((u32)(z + (b << 8))));
        u32 look;
        if (k < 12) {
            vy -= 32 * k;
            mem_w16(p, 8);
            mem_w16(p + 2, ((u32)((r & 0xF) + k + 44)));
            mem_w16(p + 24, 6148);
            mem_w16(p + 26, ((u32)(u8of(r) + 600)));
            look = 141;
        } else {
            mem_w16(p + 26, ((u32)((r & 0xF) + 25)));
            look = 405;
            mem_w16(p, 0);
            mem_w16(p + 2, ((u32)((r & 0xF) + 36)));
            mem_w16(p + 24, 0);
        }
        mem_w16(p + 22, look);
        mem_w16(p + 18, ((u32)(vy)));
    }
}

/* 80087AD0 */
void fx_80087AD0(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 40);
    for (s32 k = 0; k < 20; ++k) {
        const u32 p = fx_debris();
        if (!p) break;
        const s32 r = lib_rand();
        const s32 a = u8of(r) - 128, c = u8of(r >> 6) - 128, b = u8of(r >> 3) - 128;
        s32 vy = 4 * b - 384;
        mem_w32(p + 8, ((u32)(y + (a << 8))));
        mem_w16(p + 16, ((u32)(4 * a)));
        mem_w32(p + 4, ((u32)(x + (c << 8))));
        mem_w16(p + 20, ((u32)(4 * c)));
        mem_w32(p + 12, ((u32)(z + (b << 8))));
        u32 look;
        if (k < 15) {
            vy -= (k << 6) + 400;
            mem_w16(p + 2, ((u32)((r & 0xF) + k + 24)));
            mem_w16(p + 24, 6148);
            mem_w16(p + 26, ((u32)(u8of(r) + 700)));
            look = 141;
            mem_w16(p, 0);
        } else {
            mem_w16(p + 26, ((u32)((r & 0xF) + 25)));
            look = 405;
            mem_w16(p, 0);
            mem_w16(p + 2, ((u32)((r & 0xF) + 30)));
            mem_w16(p + 24, 0);
        }
        mem_w16(p + 22, look);
        mem_w16(p + 18, ((u32)(vy)));
    }
}

/* 80087520 */
void fx_80087520(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 32);
    fx_8008721C(x, y, z);
    fx_800873E0(x, y, z);
    fx_light_at(x, y, z, 85196816);
}

/* 80087584 */
void fx_80087584(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 40);
    fx_8008721C(x, y, z);
    fx_800873E0(x, y, z);
    const u32 p = fx_light();
    if (!p) return;
    const s32 r = u8of(lib_rand());
    mem_w16(p, 0);
    mem_w16(p + 2, ((u32)((r & 3) + 12)));
    mem_w32(p + 4, ((u32)(x)));
    mem_w32(p + 8, ((u32)(y)));
    mem_w32(p + 12, ((u32)(z)));
    mem_w16(p + 20, 0);
    mem_w16(p + 22, ((u32)(r + 1200)));
}

/* 80089504 */
void fx_80089504(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 48);
    for (s32 k = 0; k < 6; ++k) {
        const u32 p = fx_flashes();
        if (!p) break;
        const s32 r = lib_rand();
        const s32 v13 = (r << 8) | (r >> 7);
        mem_w32(p + 4, ((u32)(x + ((u8of(r) - 128) << 11))));
        mem_w16(p, ((u32)(~k)));
        mem_w16(p + 16, ((u32)(2 * (u8of(v13) - 128))));
        mem_w16(p + 18, ((u32)(2 * (u8of(v13 >> 3) - 128))));
        mem_w16(p + 20, ((u32)(2 * (u8of(v13 >> 6) - 128))));
        mem_w16(p + 22, 133);
        mem_w16(p + 24, 256);
        mem_w16(p + 2, ((u32)((r & 7) + 24)));
        mem_w32(p + 8, ((u32)(y + ((u8of(r >> 3) - 128) << 11))));
        mem_w32(p + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 11))));
        mem_w16(p + 26, ((u32)(u8of(v13) + 300)));
    }
    { const u32 q = fx_light(); if (q) {
        const s32 r = u8of(lib_rand());
        mem_w16(q, 0);
        mem_w16(q + 2, ((u32)((r & 3) + 20)));
        mem_w32(q + 4, ((u32)(x)));
        mem_w32(q + 8, ((u32)(y)));
        mem_w32(q + 12, ((u32)(z)));
        mem_w16(q + 20, 0);
        mem_w16(q + 22, ((u32)(r + 1600)));
    } }
    s32 life = 580;
    for (s32 k = 0; k < 24; ++k, life += 32) {
        const u32 p = fx_debris();
        if (!p) break;
        mem_w16(p, 0);
        mem_w16(p + 2, ((u32)(k + 50)));
        const s32 r = lib_rand();
        const s32 r2 = mix(r);
        mem_w16(p + 16, ((u32)(u8of(r2) - 128)));
        mem_w16(p + 18, ((u32)(u8of(r2 >> 3) - 128)));
        mem_w16(p + 20, ((u32)(u8of(r2 >> 6) - 128)));
        mem_w32(p + 4, ((u32)(x + ((u8of(r) - 128) << 11))));
        mem_w32(p + 8, ((u32)(y + ((u8of(r >> 3) - 128) << 11))));
        mem_w32(p + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 11))));
        if (k & 1) {
            mem_w16(p + 22, 135);
            mem_w16(p + 24, 6148);
            mem_w16(p + 26, ((u32)(life)));
        } else {
            mem_w16(p + 22, 384);
            mem_w16(p + 24, 0);
            mem_w16(p + 26, ((u32)(k + 30)));
        }
    }
}

/* 80089488 */
void fx_80089488(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 32);
    fx_80087520(x, y, z);
    fx_timed_add(6160383, x, y, z, 0x80089378u);
}

/* 800892FC */
void fx_800892FC(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 32);
    fx_80087520(x, y, z);
    fx_timed_add(6160383, x, y, z, 0x800891ECu);
}

void fx_replay_marker(u32 head, s32 x, s32 y, s32 z, u32 fn, bool halves)
{
    if (!(mem_r32(mem_r32(G_WORLD)) & 2u)) return;
    const u32 p = fx_timed();
    if (!p) return;
    if (halves) {
        mem_w16(p + 2, head >> 16);
        mem_w16(p, head & 0xFFFFu);
    } else {
        mem_w32(p, head);
    }
    mem_w32(p + 4, ((u32)(x)));
    mem_w32(p + 8, ((u32)(y)));
    mem_w32(p + 12, ((u32)(z)));
    mem_w32(p + 16, fn);
}

/* 800890D8 */
void fx_800890D8(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 32);
    fx_8008721C(x, y, z);
    fx_800873E0(x, y, z);
    fx_light_at(x, y, z, 117964824);
    { const u32 p = fx_timed(); if (p) {
        mem_w32(p + 8, ((u32)(y + 2007040)));
        mem_w32(p, 9961471);
        mem_w32(p + 4, ((u32)(x)));
        mem_w32(p + 12, ((u32)(z - 2457600)));
        mem_w32(p + 16, 0x80088A84u);
    } }
    fx_replay_marker(3600u << 16, x, y, z, 0x80089C40u, true);
}

/* 80088FBC */
void fx_80088FBC(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 32);
    fx_8008721C(x, y, z);
    fx_800873E0(x, y, z);
    fx_light_at(x, y, z, 117964824);
    { const u32 p = fx_timed(); if (p) {
        mem_w32(p + 4, ((u32)(x - 2457600)));
        mem_w32(p + 12, ((u32)(z + 1638400)));
        mem_w32(p, 9306111);
        mem_w32(p + 8, ((u32)(y + 4096000)));
        mem_w32(p + 16, 0x80088A84u);
    } }
    fx_replay_marker(3600u << 16, x, y, z, 0x80089C40u, true);
}

/* 80088968 */
void fx_80088968(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 56);
    const s32 yy = y + 819200;
    s32 zz = z;
    for (s32 k = 0; k < 2; ++k) {
        fx_80087584(x, yy + 819200, zz);
        fx_8008721C(x - 7372800, yy, zz);
        fx_8008721C(x + 7372800, yy, zz);
        zz -= 6144000;
    }
    fx_timed_add(6422527, x, y, z, 0x80088748u);
}

/* 80088B48 */
void fx_80088B48(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 48);
    s32 top = y, vy = -100, k = 0, yy = y;
    for (;;) {
        const u32 p = fx_flashes();
        if (!p) return;
        const s32 r = lib_rand();
        mem_w16(p + 18, ((u32)(vy)));
        vy -= 220;
        mem_w32(p + 8, ((u32)(yy)));
        yy -= 0x100000;
        const s32 a = 2 * k, b = k << 8;
        ++k;
        mem_w16(p, 0xFFFF);
        mem_w16(p + 2, ((u32)(a + (r & 7) + 40)));
        mem_w16(p + 16, ((u32)(u8of(r) - 128)));
        mem_w16(p + 20, ((u32)(u8of(r >> 7) - 128)));
        mem_w16(p + 22, 135);
        mem_w16(p + 24, 528);
        mem_w32(p + 4, ((u32)(x)));
        mem_w32(p + 12, ((u32)(z)));
        mem_w16(p + 26, ((u32)(b + u8of(r) + 500)));
        if (k >= 2) break;
    }
    s32 v2 = -100;
    for (s32 n = 0; n < 5; ++n) {
        const u32 q = fx_flashes();
        if (!q) return;
        const s32 r = lib_rand();
        const s32 r2 = mix(r);
        mem_w16(q + 18, ((u32)(v2)));
        v2 = v2 - 110 - ((r >> 8) & 7);
        const s32 qy = top + ((u8of(r >> 3) - 128) << 12);
        top -= 368640;
        mem_w16(q, 0xFFFF);
        mem_w16(q + 16, ((u32)(u8of(r2) - 128)));
        mem_w16(q + 20, ((u32)(u8of(r2 >> 7) - 128)));
        mem_w16(q + 22, 133);
        mem_w16(q + 24, 256);
        mem_w16(q + 2, ((u32)(n + (r & 3) + 24)));
        mem_w32(q + 4, ((u32)(x + ((u8of(r) - 128) << 12))));
        mem_w32(q + 8, ((u32)(qy)));
        mem_w32(q + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 12))));
        mem_w16(q + 26, ((u32)((n << 7) + ((r2 >> 4) & 0x7F) + 240)));
    }
}

/* 80088EA8 */
void fx_80088EA8(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 32);
    fx_80088B48(x, y, z);
    fx_80088D60(x, y, z);
    fx_light_at(x, y, z, 117964824);
    { const u32 p = fx_timed(); if (p) {
        mem_w32(p + 4, ((u32)(x + 3686400)));
        mem_w32(p, 7995391);
        mem_w32(p + 8, ((u32)(y + 4096000)));
        mem_w32(p + 12, ((u32)(z)));
        mem_w32(p + 16, 0x80088A84u);
    } }
    fx_replay_marker(58982401, x, y, z, 0x80089C40u, false);
}

/* 80089880 */
void fx_80089880(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 32);
    fx_80087520(x, y, z);
    { const u32 p = fx_timed(); if (p) {
        mem_w32(p + 4, ((u32)(x + 1024000)));
        mem_w32(p + 12, ((u32)(z - 1638400)));
        mem_w32(p, 5898239);
        mem_w32(p + 8, ((u32)(y + 2252800)));
        mem_w32(p + 16, 0x80088A84u);
    } }
    fx_replay_marker(58982401, x, y, z, 0x80089C40u, false);
}

/* 8008978C */
void fx_8008978C(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 32);
    fx_80087520(x, y, z);
    { const u32 p = fx_timed(); if (p) {
        mem_w32(p + 4, ((u32)(x + 819200)));
        mem_w32(p + 12, ((u32)(z - 1638400)));
        mem_w32(p, 6029311);
        mem_w32(p + 8, ((u32)(y + 737280)));
        mem_w32(p + 16, 0x80088A84u);
    } }
    fx_replay_marker(19660801, x, y, z, 0x80089C40u, false);
}

/* 800885DC */
void fx_800885DC(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 48);
    fx_80087584(x + 122880, y + 1556480, z);
    for (s32 k = 0; k < 8; ++k) {
        const s32 r = lib_rand();
        const u32 p = fx_debris();
        if (!p) break;
        mem_w16(p + 2, ((u32)((r & 0xF) + 40)));
        mem_w16(p, 0);
        mem_w32(p + 4, ((u32)((k & 1) ? x + 0x400000 : x - 0x800000)));
        mem_w16(p + 16, ((u32)(u8of(r) - 128)));
        mem_w16(p + 18, ((u32)(u8of(r >> 3) - 176)));
        mem_w16(p + 20, ((u32)(u8of(r >> 6) - 128)));
        mem_w16(p + 22, 136);
        mem_w16(p + 24, 6148);
        mem_w32(p + 8, ((u32)(y)));
        mem_w32(p + 12, ((u32)(z)));
        mem_w16(p + 26, ((u32)(u8of(r) + 300)));
    }
    fx_timed_add(6029311, x, y, z, 0x80088454u);
}

/* 800878B4 */
void fx_800878B4(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 48);
    s32 top = y, vy = 0, k = 0, yy = y;
    for (;;) {
        const u32 p = fx_flashes();
        if (!p) return;
        const s32 r = lib_rand();
        mem_w16(p + 18, ((u32)(vy)));
        vy -= 220;
        mem_w32(p + 8, ((u32)(yy)));
        yy -= 0x100000;
        const s32 a = 2 * k, b = k << 8;
        ++k;
        mem_w16(p, 0xFFFF);
        mem_w16(p + 2, ((u32)(a + (r & 7) + 40)));
        mem_w16(p + 16, ((u32)(u8of(r) - 128)));
        mem_w16(p + 20, ((u32)(u8of(r >> 7) - 128)));
        mem_w16(p + 22, 135);
        mem_w16(p + 24, 528);
        mem_w32(p + 4, ((u32)(x)));
        mem_w32(p + 12, ((u32)(z)));
        mem_w16(p + 26, ((u32)(b + u8of(r) + 500)));
        if (k >= 3) break;
    }
    s32 v2 = -140;
    for (s32 n = 0; n < 8; ++n) {
        const u32 q = fx_flashes();
        if (!q) return;
        const s32 r = lib_rand();
        const s32 r2 = mix(r);
        const s32 base = v2 - 128;
        v2 -= 110;
        const s32 qy = top + ((u8of(r >> 3) - 128) << 13);
        top -= 327680;
        mem_w16(q, 0xFFFF);
        mem_w16(q + 16, ((u32)(u8of(r2) - 128)));
        mem_w16(q + 20, ((u32)(u8of(r2 >> 6) - 128)));
        mem_w16(q + 22, 133);
        mem_w16(q + 24, 256);
        mem_w16(q + 2, ((u32)(n + (r & 3) + 22)));
        mem_w32(q + 4, ((u32)(x + ((u8of(r) - 128) << 13))));
        mem_w32(q + 8, ((u32)(qy)));
        mem_w32(q + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 13))));
        mem_w16(q + 18, ((u32)(base + u8of(r2 >> 3))));
        mem_w16(q + 26, ((u32)((n << 7) + ((r2 >> 4) & 0x7F) + 260)));
    }
}

/* 80087C18 */
void fx_80087C18(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 32);
    fx_800878B4(x, y, z);
    fx_80087AD0(x, y, z);
    fx_light_at(x, y, z, 117964824);
}

/* 80089B24 */
void fx_80089B24(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 32);
    fx_80087C18(x, y, z);
    fx_replay_marker(353894400, x, y, z, 0x80089CD8u, false);
}

/* 80089A94 */
void fx_80089A94(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 32);
    fx_80087520(x, y, z);
    fx_replay_marker(589824000, x, y, z, 0x80089C40u, false);
}

/* 80089A04 */
void fx_80089A04(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 32);
    fx_80087520(x, y, z);
    fx_replay_marker(58982400, x, y, z, 0x80089CD8u, false);
}

/* 80089974 */
void fx_80089974(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 32);
    fx_800877FC(x, y, z);
    fx_replay_marker(58982400, x, y, z, 0x80089C40u, false);
}

/* 8008762C */
void fx_8008762C(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 40);
    for (s32 k = 0; k < 8; ++k) {
        const u32 p = fx_debris();
        if (!p) break;
        const s32 r = lib_rand();
        const s32 lo = r & 0xFF;
        const s32 a = u8of(r) - 128;
        mem_w16(p + 16, ((u32)(a)));
        const s32 c = u8of(r >> 6) - 128;
        const s32 b = u8of(r >> 3);
        mem_w16(p + 20, ((u32)(c)));
        const s32 vy = b - 272;
        mem_w32(p + 8, ((u32)(y + (a << 8))));
        mem_w32(p + 4, ((u32)(x + (c << 8))));
        mem_w32(p + 12, ((u32)(z + ((b - 128) << 8))));
        u32 look;
        if (k >= 4) {
            mem_w16(p + 26, ((u32)((lo & 0xF) + 25)));
            look = 400;
            mem_w16(p, 0);
            mem_w16(p + 2, ((u32)((lo & 0xF) + 30)));
            mem_w16(p + 24, 0);
        } else {
            mem_w16(p + 2, ((u32)((lo & 0xF) + 26)));
            mem_w16(p + 24, 6148);
            mem_w16(p + 26, ((u32)((lo & 0x7F) + 280)));
            look = 141;
            mem_w16(p, 0);
        }
        mem_w16(p + 22, look);
        mem_w16(p + 18, ((u32)(vy)));
    }
}

/* 8008775C */
void fx_8008775C(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 32);
    const u32 p = fx_flashes();
    if (!p) return;
    const s32 r = u8of(lib_rand());
    mem_w16(p, 0xFFFF);
    mem_w16(p + 2, ((u32)((r & 7) + 20)));
    mem_w32(p + 4, ((u32)(x)));
    mem_w32(p + 8, ((u32)(y)));
    mem_w32(p + 12, ((u32)(z)));
    mem_w16(p + 22, 0);
    mem_w16(p + 24, 256);
    mem_w16(p + 26, ((u32)((r & 0x7F) + 220)));
}

/* 800877FC */
void fx_800877FC(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 40);
    fx_8008775C(x, y, z);
    fx_8008762C(x, y, z);
    const u32 p = fx_light();
    if (!p) return;
    const s32 r = lib_rand();
    mem_w16(p + 2, ((u32)((r & 3) + 10)));
    mem_w16(p + 20, 1);
    mem_w16(p, 0);
    mem_w32(p + 4, ((u32)(x)));
    mem_w32(p + 8, ((u32)(y)));
    mem_w32(p + 12, ((u32)(z)));
    mem_w16(p + 22, ((u32)((r & 0x7F) + 600)));
    mem_w16(p + 16, ((u32)(r)));
    mem_w16(p + 18, ((u32)(lib_rand())));
}

/* 80087EE0 */
void fx_80087EE0(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 48);
    s32 vy = -300;
    for (s32 k = 0; k < 16; ++k) {
        const u32 p = fx_debris();
        if (!p) break;
        const s32 r = lib_rand();
        const s32 r2 = mix(r);
        const s32 v11 = vy + 4 * (u8of(r2 >> 3) - 128);
        vy -= 100;
        mem_w16(p, 10);
        mem_w16(p + 16, ((u32)(4 * (u8of(r2) - 128))));
        mem_w16(p + 20, ((u32)(4 * (u8of(r2 >> 6) - 128))));
        mem_w16(p + 22, 150);
        mem_w16(p + 24, 7172);
        mem_w16(p + 2, ((u32)(k + 74)));
        mem_w32(p + 4, ((u32)(x + ((u8of(r) - 128) << 12))));
        mem_w32(p + 8, ((u32)(y + ((u8of(r >> 3) - 128) << 12))));
        mem_w32(p + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 12))));
        mem_w16(p + 18, ((u32)(v11)));
        mem_w16(p + 26, ((u32)(32 * k + u8of(r2 >> 1) + 1200)));
    }
    for (s32 k = 0; k < 8; ++k) {
        const u32 p = fx_debris();
        if (!p) break;
        const s32 r = lib_rand();
        const s32 r2 = mix(r);
        mem_w16(p + 2, ((u32)(k + 50)));
        mem_w16(p + 16, ((u32)(2 * (u8of(r2) - 128))));
        mem_w16(p + 18, ((u32)(2 * (u8of(r2 >> 3) - 128) - 256)));
        mem_w16(p + 20, ((u32)(2 * (u8of(r2 >> 6) - 128))));
        mem_w16(p + 22, 149);
        mem_w16(p, 0);
        mem_w32(p + 4, ((u32)(x + ((u8of(r) - 128) << 12))));
        mem_w32(p + 8, ((u32)(y + ((u8of(r >> 3) - 128) << 12))));
        mem_w32(p + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 12))));
        mem_w16(p + 24, 0);
        mem_w16(p + 26, ((u32)(2 * k + (r2 & 0x1F) + 40)));
    }
}

/* 80087C7C */
void fx_80087C7C(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 48);
    s32 vy = -384, k = 0, yy = y;
    for (;;) {
        const u32 p = fx_flashes();
        if (!p) return;
        const s32 r = lib_rand();
        mem_w16(p, 0xFFFF);
        mem_w16(p + 2, ((u32)(k + 42)));
        mem_w32(p + 4, ((u32)(x + ((u8of(r) - 128) << 13))));
        mem_w32(p + 8, ((u32)(yy + ((u8of(r >> 3) - 128) << 13))));
        mem_w32(p + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 13))));
        const s32 s = lib_rand();
        const s32 base = vy - 128;
        vy -= 100;
        yy -= 0x100000;
        ++k;
        mem_w16(p + 16, ((u32)(u8of(s) - 128)));
        mem_w16(p + 20, ((u32)(u8of(s >> 6) - 128)));
        mem_w16(p + 22, 134);
        mem_w16(p + 24, 528);
        mem_w16(p + 18, ((u32)(base + u8of(s >> 3))));
        mem_w16(p + 26, ((u32)(u8of(s) + 900)));
        if (k >= 3) break;
    }
    s32 v2 = -340, cap = y + 2048000;
    for (s32 n = 0; n < 9; ++n) {
        const u32 q = fx_flashes();
        if (!q) return;
        const s32 r = lib_rand();
        mem_w16(q, 0xFFFF);
        mem_w32(q + 4, ((u32)(x + ((u8of(r) - 128) << 14))));
        mem_w32(q + 8, ((u32)(cap + ((u8of(r >> 3) - 128) << 14))));
        mem_w16(q + 2, ((u32)(2 * n + (r & 7) + 24)));
        mem_w32(q + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 14))));
        const s32 s = lib_rand();
        mem_w16(q + 18, ((u32)(v2)));
        v2 = v2 - 98 - (s & 7);
        cap -= 327680;
        mem_w16(q + 16, ((u32)(2 * (u8of(s) - 128))));
        mem_w16(q + 20, ((u32)(2 * (u8of(s >> 7) - 128))));
        mem_w16(q + 22, 133);
        mem_w16(q + 24, 256);
        mem_w16(q + 26, ((u32)((n << 7) + ((s >> 2) & 0x7F) + 496)));
    }
}

/* 800881BC */
void fx_800881BC(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 32);
    fx_80087C7C(x, y, z);
    fx_80087EE0(x, y, z);
    fx_light_at(x, y, z, 196608030);
    { const u32 p = fx_timed(); if (p) {
        mem_w32(p, 1638399);
        mem_w32(p + 16, 0x8008812Cu);
    } }
}

/* 80083554 */
void fx_80083554(u32 pos, u32 puff)
{
    
    GUEST_FRAME(f, 48);
    const s32 x = mem_r32s(pos), z = mem_r32s(pos + 8);
    s32 y = mem_r32s(pos + 4) - 4300800;
    { const u32 p = fx_debris(); if (p) {
        const s32 r = lib_rand();
        mem_w16(p, 10);
        mem_w16(p + 2, ((u32)((r & 0xF) + 40)));
        mem_w16(p + 16, ((u32)(r & 0x3F)));
        mem_w16(p + 18, ((u32)(-352)));
        mem_w16(p + 20, ((u32)((r >> 6) & 0x3F)));
        mem_w16(p + 22, 133);
        mem_w32(p + 4, ((u32)(x)));
        mem_w32(p + 8, ((u32)(y)));
        mem_w32(p + 12, ((u32)(z)));
        mem_w16(p + 24, 6148);
        mem_w16(p + 26, ((u32)((r & 0x7F) + 200)));
    } }
    if (!puff) return;
    s32 vy = -320, life = 200;
    for (s32 k = 0; k < 5; ++k) {
        const u32 q = fx_flashes();
        if (!q) return;
        const s32 r = lib_rand();
        const s32 r2 = mix(r);
        const s32 qy = y + ((u8of(r >> 3) - 128) << 8);
        y -= 327680;
        const s32 base = vy - 128;
        vy = vy - 96 - ((r >> 8) & 0xF);
        const s32 l = life + ((r >> 8) & 0x3F);
        life += 70 + ((r >> 8) & 7);
        mem_w16(q, 0xFFFF);
        mem_w16(q + 16, ((u32)(u8of(r2) - 128)));
        mem_w16(q + 20, ((u32)(u8of(r2 >> 6) - 128)));
        mem_w16(q + 22, 133);
        mem_w16(q + 24, 256);
        mem_w16(q + 2, ((u32)(4 * k + (r & 3) + 16)));
        mem_w32(q + 4, ((u32)(x + ((u8of(r) - 128) << 8))));
        mem_w32(q + 8, ((u32)(qy)));
        mem_w32(q + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 8))));
        mem_w16(q + 18, ((u32)(base + u8of(r2 >> 3))));
        mem_w16(q + 26, ((u32)(l)));
    }
}

/* 80083764 */
void fx_80083764(u32 pos)
{
    
    GUEST_FRAME(f, 48);
    s32 life = 220;
    const s32 x = mem_r32s(pos), z = mem_r32s(pos + 8), y = mem_r32s(pos + 4) - 983040;
    for (s32 k = 0; k < 2; ++k) {
        const u32 p = fx_debris();
        if (!p) break;
        const s32 r = u8of(lib_rand());
        const s32 l = life + (r & 0x7F);
        life += 80;
        mem_w16(p + 2, ((u32)(k + (r & 3) + 30)));
        mem_w16(p + 22, 397);
        mem_w16(p + 24, 7680);
        mem_w16(p, 0);
        mem_w32(p + 4, ((u32)(x)));
        mem_w32(p + 8, ((u32)(y)));
        mem_w32(p + 12, ((u32)(z)));
        mem_w16(p + 16, 0);
        mem_w16(p + 18, 0);
        mem_w16(p + 20, 0);
        mem_w16(p + 26, ((u32)(l)));
    }
}

void fx_smoke(u32 pos, u32 puff, bool large)
{
    
    GUEST_FRAME(f, 40);
    const s32 x = mem_r32s(pos), y = mem_r32s(pos + 4), z = mem_r32s(pos + 8);
    { const u32 p = fx_debris(); if (p) {
        const s32 r = lib_rand();
        const s32 r2 = mix(r);
        mem_w16(p, 10);
        mem_w16(p + 16, ((u32)((u8of(r2) + 20) & 0x7F)));
        mem_w16(p + 20, ((u32)((u8of(r2 >> 6) + 50) & 0x7F)));
        mem_w16(p + 18, ((u32)(-400)));
        mem_w16(p + 22, 135);
        mem_w16(p + 24, large ? 6660u : 6404u);
        mem_w16(p + 2, ((u32)(large ? (r & 0xF) + 40 : (r & 7) + 30)));
        mem_w32(p + 4, ((u32)(x + ((u8of(r) - 128) << 10))));
        mem_w32(p + 8, ((u32)(y + ((u8of(r >> 3) - 128) << 10))));
        mem_w32(p + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 10))));
        mem_w16(p + 26, ((u32)(((r >> 8) & 0x7F) + (large ? 500 : 400))));
    } }
    if (!puff) return;
    const u32 q = fx_flashes();
    if (!q) return;
    const s32 r = lib_rand();
    const u32 sh = large ? 11 : 10;
    mem_w16(q, large ? 10u : 8u);
    mem_w16(q + 2, ((u32)(large ? (r & 0xF) + 100 : (r & 7) + 68)));
    mem_w32(q + 4, ((u32)(x + ((u8of(r) - 128) << sh))));
    mem_w32(q + 8, ((u32)(y + ((u8of(r >> 3) - 128) << sh))));
    mem_w32(q + 12, ((u32)(z + ((u8of(r >> 6) - 128) << sh))));
    const s32 s = lib_rand();
    mem_w16(q + 16, ((u32)((s & 0x7F) + 20)));
    mem_w16(q + 20, ((u32)(((s >> 7) & 0x7F) + 50)));
    mem_w16(q + 18, ((u32)(-400 - (s & (large ? 0xF : 0x1F)))));
    mem_w16(q + 22, 128);
    mem_w16(q + 24, 528);
    mem_w16(q + 26, ((u32)(((s >> 4) & 0x7F) + (large ? 500 : 400))));
}

void call_effect_fn(u32 fn, s32 x, s32 y, s32 z)
{
    switch (fn) {
    case 0x80087520u: fx_80087520(x, y, z); break;
    case 0x800877FCu: fx_800877FC(x, y, z); break;
    case 0x80087C18u: fx_80087C18(x, y, z); break;
    case 0x800881BCu: fx_800881BC(x, y, z); break;
    case 0x80089974u: fx_80089974(x, y, z); break;
    case 0x80089A04u: fx_80089A04(x, y, z); break;
    case 0x80089A94u: fx_80089A94(x, y, z); break;
    case 0x80089B24u: fx_80089B24(x, y, z); break;
    case 0x800885DCu: fx_800885DC(x, y, z); break;
    case 0x8008978Cu: fx_8008978C(x, y, z); break;
    case 0x80089880u: fx_80089880(x, y, z); break;
    case 0x80088EA8u: fx_80088EA8(x, y, z); break;
    case 0x80088968u: fx_80088968(x, y, z); break;
    case 0x80088FBCu: fx_80088FBC(x, y, z); break;
    case 0x800890D8u: fx_800890D8(x, y, z); break;
    case 0x800892FCu: fx_800892FC(x, y, z); break;
    case 0x80089488u: fx_80089488(x, y, z); break;
    case 0x80089504u: fx_80089504(x, y, z); break;
    case 0x80087584u: fx_80087584(x, y, z); break;
    default: call_by_address(fn, "destruction effect", ((u32)(x)), ((u32)(y)), ((u32)(z)), 0); break;
    }
}

void call_scenery_fn(u32 fn, u32 pos, u32 variant)
{
    switch (fn) {
    case 0x80083554u: fx_80083554(pos, variant); break;
    case 0x80083764u: fx_80083764(pos); break;
    case 0x80083844u: fx_smoke(pos, variant, true); break;
    case 0x80083A40u: fx_smoke(pos, variant, false); break;
    default: call_by_address(fn, "scenery effect", pos, variant, 0, 0); break;
    }
}

/* 80088254 */
void fx_80088254(s32 x, s32 y, s32 z)
{
    
    GUEST_FRAME(f, 40);
    { const u32 p = fx_flashes(); if (p) {
        const s32 r = lib_rand();
        mem_w16(p, ((u32)(~(r & 3))));
        mem_w16(p + 2, ((u32)((r & 0x1F) + 32)));
        mem_w32(p + 4, ((u32)(x + ((u8of(r) - 128) << 12))));
        mem_w32(p + 8, ((u32)(y + ((u8of(r >> 3) - 128) << 12))));
        mem_w32(p + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 12))));
        const s32 s = lib_rand();
        mem_w16(p + 16, ((u32)((s & 0x7F) - 64)));
        mem_w16(p + 18, ((u32)(((s >> 3) & 0x7F) - 320)));
        mem_w16(p + 20, ((u32)(((s >> 6) & 0x7F) - 64)));
        mem_w16(p + 22, 132);
        mem_w16(p + 24, 528);
        mem_w16(p + 26, ((u32)(u8of(s) + 600)));
    } }
    for (s32 k = 0; k < 3; ++k) {
        const u32 q = fx_debris();
        if (!q) break;
        const s32 r = lib_rand();
        const s32 r2 = mix(r);
        mem_w16(q, 8);
        mem_w16(q + 16, ((u32)(((r >> 8) & 0x7F) - 64)));
        mem_w16(q + 18, ((u32)(((r2 >> 3) & 0x7F) - 560)));
        mem_w16(q + 20, ((u32)(((r2 >> 6) & 0x7F) - 64)));
        mem_w16(q + 22, 141);
        mem_w16(q + 24, 6148);
        mem_w16(q + 26, ((u32)(u8of(r2) + 700)));
        mem_w16(q + 2, ((u32)((r & 0x1F) + 48)));
        mem_w32(q + 4, ((u32)(x + ((u8of(r) - 128) << 12))));
        mem_w32(q + 8, ((u32)(y + ((u8of(r >> 3) - 128) << 12))));
        mem_w32(q + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 12))));
    }
}

/* 80093C90 */
u32 flash_red(u32 ot, u32 packet, s32 level)
{
    
    if (!level) return packet;
    gte_ctc2(21, 0x30);
    gte_ctc2(22, 0);
    gte_ctc2(23, 0);
    gte_mtc2(6, 0x6203135Fu);
    gte_mtc2(8, ((u32)(0x1000 - level)));
    gte_op(0x780010);
    mem_w32(packet, mem_r32(ot) | 0x3000000u);
    mem_w32(ot, packet & 0xFFFFFFu);
    mem_w32(packet + 8, 0xFF88FF60u);
    mem_w32(packet + 12, 0xF00140u);
    mem_w32(packet + 4, gte_mfc2(22));
    return packet + 0x10;
}

/* 8008812C */
void cb_8008812C(s32 age, u32 e)
{
    
    GUEST_FRAME(f, 24);
    const s32 level = ((s32)(wrap_div(2560 * (24 - age), 24).lo));
    if (level >= 256) {
        const u32 w = mem_r32(G_WORLD);
        mem_w32(w + 20, flash_red(mem_r32(w + 16) + 8, mem_r32(w + 20), level));
        mem_w32(mem_r32(K_FX) + 1480, 1);
    } else {
        mem_w16(e, mem_r16(e + 2));
    }
}

/* 80089CD8 */
void cb_wreck_smoke(s32 age, u32 e, u32 mode)
{
    
    GUEST_FRAME(f, 32);
    if (age & 7) return;
    const u32 variant = ((u32)((age >> 3) & 1));
    if (mem_r32(mem_r32(G_WORLD)) & 2u) {
        if (vec_distance(e + 4, slot(0) + 8) <= 0x7FFF) scenery_effect_timed(e + 4, variant, mode);
    } else {
        scenery_effect(e + 4, variant, mode);
    }
}

/* 80088454 */
void cb_80088454(s32 age, u32 e)
{
    
    GUEST_FRAME(f, 48);
    if (age < 38 && !(age & 3)) {
        const s32 r = lib_rand();
        { const u32 p = fx_debris(); if (p) {
            mem_w16(p, 0);
            mem_w16(p + 2, ((u32)((r & 0x1F) + 30)));
            mem_w32(p + 4, mem_r32(e + 4) - 0x800000u);
            mem_w32(p + 8, mem_r32(e + 8));
            const u32 z = mem_r32(e + 12);
            mem_w16(p + 16, ((u32)(u8of(r) - 128)));
            mem_w16(p + 18, ((u32)(u8of(r >> 3) - 144)));
            mem_w16(p + 20, ((u32)(u8of(r >> 6) - 128)));
            mem_w16(p + 22, 136);
            mem_w16(p + 24, 5892);
            mem_w16(p + 26, ((u32)(u8of(r) + 200)));
            mem_w32(p + 12, z);
        } }
    }
    if (age != 90) return;
    const s32 z = mem_r32s(e + 12);
    s32 x = mem_r32s(e + 4) - 0x200000, y = mem_r32s(e + 8) + 6184960;
    for (s32 k = 0; k < 5; ++k) {
        fx_80088254(x, y, z);
        x -= 1310720;
        y -= 491520;
    }
    if (mem_r32(mem_r32(G_WORLD)) & 2u) sound_at_repeat(24, e + 4, 1);
}

/* 80088748 */
void cb_80088748(s32 age, u32 e)
{
    
    GUEST_FRAME(f, 56);
    if (age == 80 && (mem_r32(mem_r32(G_WORLD)) & 2u)) sound_at_repeat(24, e + 4, 1);
    if (((u32)(age - 80)) < 16) {
        const s32 step = 460800 * (age - 80);
        s32 z = mem_r32s(e + 12), x = mem_r32s(e + 4) - step;
        const s32 y = mem_r32s(e + 8) + 4096000;
        for (s32 k = 0; k < 4; ++k) {
            const u32 p = fx_flashes();
            if (!p) break;
            const s32 r = lib_rand();
            mem_w16(p, 0xFFFF);
            mem_w16(p + 2, ((u32)((r & 0xF) + 20)));
            mem_w32(p + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 11))));
            mem_w16(p + 24, 304);
            mem_w32(p + 4, ((u32)(x + ((u8of(r) - 128) << 11))));
            mem_w32(p + 8, ((u32)(y)));
            mem_w16(p + 22, 0);
            mem_w16(p + 26, ((u32)(u8of(r) + 320)));
            if (k == 1) x += 2 * step;
            z += (k & 1) ? 6144000 : -6144000;
        }
        return;
    }
    if (!(age < 80)) return;
    const s32 r = ((s16)(lib_rand()));
    s32 z = mem_r32s(e + 12);
    if (r & 1) z -= 6144000;
    const s32 x = mem_r32s(e + 4) + (((r & 0xFFF) - 2048) << 11);
    const s32 y = mem_r32s(e + 8) + 49152 * age;
    if (r & 2) fx_8008775C(x, y, z);
    else if (age & 3) fx_8008762C(x, y, z);
    else fx_800873E0(x, y + 327680, z);
}

/* 80088A84 */
void cb_80088A84(s32 age, u32 e)
{
    
    GUEST_FRAME(f, 48);
    if (age != mem_r16s(e + 2) - 1) return;
    const s32 y = mem_r32s(e + 8), z = mem_r32s(e + 12);
    s32 x = mem_r32s(e + 4) - 2048000;
    for (s32 k = 0; k < 4; ++k) {
        fx_80088254(x, y, z);
        x += 1024000;
    }
    if (mem_r32(mem_r32(G_WORLD)) & 2u) sound_at_repeat(24, e + 4, 1);
}

void cb_burning(s32 age, u32 e, bool along_x)
{
    
    GUEST_FRAME(f, 32);
    if (age < 40 && !(age & 3)) {
        const s32 r = u8of(lib_rand());
        if (age < 20 || (r & 1)) {
            if (along_x) fx_8008762C(mem_r32s(e + 4) + ((r & 1) << 22), mem_r32s(e + 8), mem_r32s(e + 12) + ((r - 128) << 11));
            else fx_8008762C(mem_r32s(e + 4) + ((r - 128) << 11), mem_r32s(e + 8), mem_r32s(e + 12) + ((r & 1) << 22));
        }
    }
    u32 k = ((u32)(age - 82));
    if (age == 82) {
        if (mem_r32(mem_r32(G_WORLD)) & 2u) sound_at_repeat(24, e + 4, 1);
        k = 0;
    }
    if (!(k < 11 && (age & 1))) return;
    const s32 off = ((s32)(wrap_div(((s32)(k << 22)), 10).lo));
    if (along_x) fx_80088254(mem_r32s(e + 4) + off, mem_r32s(e + 8) + 2949120, mem_r32s(e + 12));
    else fx_80088254(mem_r32s(e + 4), mem_r32s(e + 8) + 2949120, mem_r32s(e + 12) + off);
}

bool call_timed_fx(u32 fn, s32 age, u32 e)
{
    switch (fn) {
    case 0x8008812Cu: cb_8008812C(age, e); return true;
    case 0x80089CD8u: cb_wreck_smoke(age, e, 2); return true;
    case 0x80089C40u: cb_wreck_smoke(age, e, 3); return true;
    case 0x80088454u: cb_80088454(age, e); return true;
    case 0x80088748u: cb_80088748(age, e); return true;
    case 0x80088A84u: cb_80088A84(age, e); return true;
    case 0x800891ECu: cb_burning(age, e, false); return true;
    case 0x80089378u: cb_burning(age, e, true); return true;
    default: return false;
    }
}
