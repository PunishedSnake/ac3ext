/*
 * o2_screens.c - translated from upstream AC3-decomp engine/sim/game/o2_screens.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_O (0x80112DC4u)

#define K_SCR (0x80112DB4u)

#define K_Q_ADDR (0x80112DC0u)

/* 800DE79C */
void o2_prims_setup(void)
{
    
    GUEST_FRAME(f, 8);
    {
        u32 q = mem_r32(K_Q_ADDR);
        for (u32 i = 0; i < 32; ++i, q += 4) {
            mem_w32(q + 0xF0, 0);
            mem_w32(q + 0x70, 0);
        }
    }
    const u32 q = mem_r32(K_Q_ADDR);
    const u32 flags = mem_r32(q + 0x5C);
    mem_w16(q + 0x170, 0);
    mem_w16(q + 0x172, 0);
    mem_w8(flags + 2, 0);
    u32 t4 = 0x178, t5 = 0x56C8;
    for (u32 set = 0; set < 2; ++set) {
        u32 v1 = mem_r32(K_Q_ADDR) + t4 + 0xE;
        for (u32 n = 0; n < 0x111; ++n, v1 += 0x28) {
            mem_w8(v1 - 0xB, 9);
            mem_w8(v1 - 7, 0x2E);
            mem_w8(v1 - 0xA, 0x80);
            mem_w8(v1 - 9, 0x80);
            mem_w8(v1 - 8, 0x80);
            mem_w8(v1 - 2, 0xF0);
            mem_w8(v1 - 1, 0x7E);
            mem_w8(v1 + 6, 0xF8);
            mem_w8(v1 + 7, 0x7E);
            mem_w8(v1 + 0xE, 0xF0);
            mem_w8(v1 + 0xF, 0x8A);
            mem_w8(v1 + 0x16, 0xF8);
            mem_w8(v1 + 0x17, 0x8A);
            mem_w16(v1 + 8, 0x47);
            mem_w16(v1, 0x2D8);
        }
        t4 += 0x2AA8;
        const u32 a1 = mem_r32(K_Q_ADDR) + t5;
        t5 += 0x28;
        mem_w8(a1 + 7, 0x2C);
        mem_w8(a1 + 0xD, 0x1B);
        mem_w8(a1 + 0x15, 0x1B);
        mem_w8(a1 + 0x1D, 0x2F);
        mem_w8(a1 + 0x25, 0x2F);
        mem_w16(a1 + 0x16, 7);
        mem_w16(a1 + 0xE, 0x358);
        mem_w8(a1 + 3, 9);
        mem_w8(a1 + 4, 0x80);
        mem_w8(a1 + 5, 0x80);
        mem_w8(a1 + 6, 0x80);
        mem_w8(a1 + 0xC, 0xD4);
        mem_w8(a1 + 0x14, 0xE0);
        mem_w8(a1 + 0x1C, 0xD4);
        mem_w8(a1 + 0x24, 0xE0);
    }
}

/* 800DE924 */
void o2_screens_setup(void)
{
    
    GUEST_FRAME(f, 0x20);
    mem_w32(K_Q_ADDR, mem_alloc(0x5718));
    for (u32 k = 0; k < 3; ++k) {
        const u32 a = mem_alloc(0xD8);
        mem_w32(mem_r32(K_Q_ADDR) + 4 * k + 0x20, a);
        const u32 b = mem_alloc(0x48);
        const u32 v1 = mem_r32(K_Q_ADDR) + 4 * k;
        mem_w32(v1 + 0x2C, b);
        for (u32 i = 0; i < 18; ++i) {
            mem_w16(mem_r32(v1 + 0x20) + 12 * i, 0);
            mem_w16(mem_r32(v1 + 0x20) + 12 * i + 2, 0);
        }
    }
    for (u32 k = 0; k < 2; ++k) {
        const u32 a = mem_alloc(0x40);
        mem_w32(mem_r32(K_Q_ADDR) + 4 * k + 0x14, a);
    }
    const u32 o = mem_r32(K_O), q = mem_r32(K_Q_ADDR);
    mem_w32(q + 0x60, 0);
    mem_w16(o + 0x184, 0x30);
    mem_w16(o + 0x188, 0x56);
    mem_w16(o + 0x18C, 0x7C);
    mem_w16(o + 0x186, 0x83);
    mem_w16(o + 0x18A, 0x58);
    mem_w16(o + 0x18E, 0x83);
    mem_w16(o + 0x190, 0xA2);
    mem_w16(o + 0x192, 0x58);
    for (u32 i = 0; i < 4; ++i) {
        mem_w16(o + 0x194 + 2 * i, 0xE00);
        mem_w16(o + 0x19C + 2 * i, 0);
    }
    const u32 q2 = mem_r32(K_Q_ADDR);
    mem_w32(q2 + 0x3C, q2 + 0x40);
    mem_w16(q2 + 0x40 + 0xE, 1);
    mem_w16(mem_r32(q2 + 0x3C) + 0xA, 0);
    mem_w32(mem_r32(K_Q_ADDR) + 0x50, mem_alloc(0x20));
    mem_w32(mem_r32(K_Q_ADDR) + 0x58, mem_alloc(0x20));
    mem_w32(mem_r32(K_Q_ADDR) + 0x54, mem_alloc(0x20));
    const u32 q3 = mem_r32(K_Q_ADDR);
    for (u32 i = 0; i < 16; ++i) {
        mem_w16(mem_r32(q3 + 0x50) + 2 * i, 0);
        mem_w16(mem_r32(q3 + 0x58) + 2 * i, 0);
        mem_w16(mem_r32(q3 + 0x54) + 2 * i, 0);
    }
    mem_w32(mem_r32(K_Q_ADDR) + 0x5C, mem_alloc(0x40));
    for (u32 i = 0; i < 64; ++i) mem_w8(mem_r32(mem_r32(K_Q_ADDR) + 0x5C) + i, 0);
    o2_prims_setup();
    mem_w32(mem_r32(K_Q_ADDR) + 0x1C, 0);
}

/* 800DE908 */
void o2_set_scripts(u32 table, u32 g)
{
    
    mem_w32(mem_r32(K_O) + 4 * (g & 0xFF) + 0x160, table);
}

/* 800DEB5C */
void o2_entry_set(u32 g, u32 i, u32 a, u32 x, u32 y, u32 z)
{
    
    const u32 group = mem_r32(K_O) + 4 * g;
    mem_w16(mem_r32(group + 0x16C) + 12 * i + 0xA, a);
    mem_w16(mem_r32(group + 0x16C) + 12 * i + 4, x);
    mem_w16(mem_r32(group + 0x16C) + 12 * i + 6, y);
    mem_w16(mem_r32(group + 0x16C) + 12 * i + 8, z);
}

/* 800DECA8 */
void o2_entry_reset(u32 g, u32 i)
{
    
    GUEST_FRAME(f, 0x20);
    mem_w32(FRAME_AT(f, 0x10), 0);
    mem_w32(FRAME_AT(f, 0x14), 0);
    o2_entry_set(g, i, 1, 0, 0, 0);
}

/* 800DEDF0 */
void o2_group_set(u32 g, u32 bits)
{
    
    mem_w32(mem_r32(K_O) + 4 * g + 0x178, bits);
}

/* 800DEE08 */
u32 o2_fade_set(u32 i, u32 state, s32 value, s32 end)
{
    
    const u32 q = mem_r32(K_Q_ADDR);
    u32 target = mem_r32(q + 0x58) + 2 * i;
    mem_w16(target, state);
    if (end >= 0) { target = mem_r32(q + 0x54) + 2 * i; mem_w16(target, ((u32)(end))); }
    if (value >= 0) { target = mem_r32(mem_r32(K_Q_ADDR) + 0x50) + 2 * i; mem_w16(target, ((u32)(value))); }
    return target;
}

/* 800DEE84 */
s32 o2_fade_state(u32 i)
{
    
    return mem_r16s(mem_r32(mem_r32(K_Q_ADDR) + 0x58) + 2 * i);
}

/* 800DEECC */
void o2_fades(void)
{
    
    const u32 q = mem_r32(K_Q_ADDR);
    for (u32 i = 0; i < 16; ++i) {
        const u32 st = mem_r32(q + 0x58) + 2 * i;
        if (mem_r16(st) == 1) {
            const u32 v = mem_r32(q + 0x50) + 2 * i;
            if (mem_r16s(v) >= mem_r16s(mem_r32(q + 0x54) + 2 * i)) mem_w16(st, 2);
            else mem_w16(v, mem_r16(v) + 1);
        }
        const u32 st2 = mem_r32(q + 0x58) + 2 * i;
        if (mem_r16(st2) == 3) {
            const u32 v = mem_r32(q + 0x50) + 2 * i;
            if (mem_r16s(v) <= 0) mem_w16(st2, 0);
            else mem_w16(v, mem_r16(v) - 1);
        }
    }
}

/* 800DEF94 */
void o2_flag(u32 i, u32 v)
{
    
    mem_w8(mem_r32(mem_r32(K_Q_ADDR) + 0x5C) + i, v);
}

/* The simulator's main menu has a third choice here, Options. The game's own
 * script draws all of it: its images for the menu's four circles, their labels
 * and the title in the corner are each kept for one value of flag 44 (1..4 a
 * choice of the campaign's, 5..8 its screen open; 9 and 10 the simulator's two,
 * with the other two circles dark). So each circle takes the value whose
 * images show what it should: the fourth one the campaign's. */
static s32 menu_value(s32 x, s32 v)
{
    if (x == 20 || x == 48 || x == 32) return v == O2_SIM_OPTIONS ? 10 : v == O2_SIM_OPTIONS_OPEN ? 8 : v;    /* Mission */
    if (x == 58 || x == 86 || x == 70 || x == 71) return v == O2_SIM_OPTIONS ? 9 : v == O2_SIM_OPTIONS_OPEN ? 5 : v;    /* Title */
    if (x == 96 || x == 124 || x == 108) return v == O2_SIM_OPTIONS ? 9 : v == O2_SIM_OPTIONS_OPEN ? 5 : v;   /* (none) */
    if (x == 134 || x == 162 || x == 146) return v == O2_SIM_OPTIONS ? 4 : v == O2_SIM_OPTIONS_OPEN ? 8 : v == 5 ? 6 : v == 9 || v == 10 ? 1 : v;   /* Options */
    return v == O2_SIM_OPTIONS ? 4 : v == O2_SIM_OPTIONS_OPEN ? 8 : v;
}

bool o2_op_on(u32 a, u32 at)
{
    const s32 fl = mem_r16s(a + at);
    if (!fl) return true;
    s32 v = ((s32)(mem_r8(mem_r32(mem_r32(K_Q_ADDR) + 0x5C) + ((u32)(fl)))));
    if (fl == 44 && (mem_r32(mem_r32(G_SCENE) + 0x96C) & 0x10u)) v = menu_value(mem_r16s(a), v);
    return mem_r16s(a + at + 2) == v;
}

u32 o2_op_slot(u32 ot)
{
    return ot + 4u * ((u32)(mem_r16s(mem_r32(mem_r32(K_Q_ADDR) + 0x3C) + 0xE)));
}

/* 800DEFEC */
bool o2_clip(void)
{
    const u32 c = mem_r32(mem_r32(K_Q_ADDR) + 0x3C);
    switch (mem_r16s(c + 0xA)) {
    case 0:  return true;
    case 1: return o2_clip_wipe();
    case 4: return o2_clip_ease(true);
    case 5: return o2_clip_ease(false);
    default: {
        const u32 fn = mem_r32(0x8010AEACu + 4u * ((u32)(mem_r16s(c + 0xA))));
        u32 out = 0;
        out = call_by_address(fn, "a clip function of overlay 2", 0, 0, 0, 0);
        return out != 0;
    }
    }
}

/* 800DEFF4 */
bool o2_clip_wipe(void)
{
    
    GUEST_FRAME(f, 8);
    const u32 q0 = mem_r32(K_Q_ADDR);
    const u32 c0 = mem_r32(q0 + 0x3C);
    const s32 v = mem_r16s(mem_r32(q0 + 0x50) + 2u * ((u32)(mem_r16s(c0 + 0xC))));
    mem_w32(FRAME_AT(f, 0), mem_r16(c0 + 4) | (((u32)(mem_r16s(c0 + 6))) << 16));
    mem_w32(FRAME_AT(f, 4), mem_r16(c0 + 8));
    const u32 c = c0;
    const s32 st = mem_r16s(mem_r32(q0 + 0x58) + 2u * ((u32)(mem_r16s(c + 0xC))));
    const u32 q = mem_r32(K_SCR);
    if (st == 0) return false;
    if (st == 2) return true;
    const s32 t0 = mem_r16s(FRAME_AT(f, 0));
    if (v < t0) return false;
    const s32 t1 = mem_r16s(FRAME_AT(f, 2));
    if (v < t1) {
        mem_w16(q, mem_r16(c) + ((u32)(((mem_r16s(q) - mem_r16s(c)) * (v - t0)) / (t1 - t0))));
        const u32 c2 = mem_r32(mem_r32(K_Q_ADDR) + 0x3C);
        const s32 dy = mem_r16s(q + 2) - mem_r16s(c2 + 2);
        const s32 ady = dy < 0 ? -dy : dy;
        if (!ady) {
            unported(0x800DF134u, "screen wipe division by zero");
            return false;
        }
        mem_w16(q + 2, mem_r16(c2 + 2) + ((u32)(dy / ady)));
        mem_w16(q + 4, ((u32)((mem_r16s(q + 4) * (v - t0)) / (t1 - t0))));
        mem_w16(q + 6, 2);
        return true;
    }
    const s32 t2 = mem_r16s(FRAME_AT(f, 4));
    if (!(v < t2)) return true;
    mem_w16(q + 2, mem_r16(c + 2) + ((u32)(((mem_r16s(q + 2) - mem_r16s(c + 2)) * (v - t1)) / (t2 - t1))));
    mem_w16(q + 6, ((u32)((mem_r16s(q + 6) * (v - t1)) / (t2 - t1))));
    return true;
}

/* 800DF5D8 */
bool o2_clip_ease(bool quad)
{

    GUEST_FRAME(f, 8);
    const u32 q0 = mem_r32(K_Q_ADDR);
    const u32 c = mem_r32(q0 + 0x3C);
    const s32 v = mem_r16s(mem_r32(q0 + 0x50) + 2u * ((u32)(mem_r16s(c + 0xC))));
    mem_w32(FRAME_AT(f, 0), mem_r16(c + 4) | (((u32)(mem_r16s(c + 6))) << 16));
    mem_w32(FRAME_AT(f, 4), mem_r16(c + 8));
    const u32 q = mem_r32(K_SCR);
    const s32 st = mem_r16(mem_r32(mem_r32(K_Q_ADDR) + 0x58) + 2u * ((u32)(mem_r16s(c + 0xC))));
    if (!st) return false;
    if (st == 2) return true;
    const s32 t0 = mem_r16s(FRAME_AT(f, 0)), t1 = mem_r16s(FRAME_AT(f, 2));
    if (v < t0) return false;
    if (!(v < t1)) return true;
    if (quad) {
        const s32 d = (t1 - v) * (t1 - v), dd = (t1 - t0) * (t1 - t0);
        mem_w16(q, mem_r16(q) + ((u32)((mem_r16s(c) * d) / dd)));
        mem_w16(q + 2, mem_r16(q + 2) + ((u32)((mem_r16s(mem_r32(mem_r32(K_Q_ADDR) + 0x3C) + 2) * d) / dd)));
    } else {
        mem_w16(q, mem_r16(q) + ((u32)((mem_r16s(c) * (t1 - v)) / (t1 - t0))));
        mem_w16(q + 2, mem_r16(q + 2) + ((u32)((mem_r16s(mem_r32(mem_r32(K_Q_ADDR) + 0x3C) + 2) * (t1 - v)) / (t1 - t0))));
    }
    return true;
}

/* 800DF760 */
u32 o2_op(u32 op, u32 a, u32 ot, u32 e, u32 inheritedScale)
{
    u32 take(u32 n) {
        const u32 q = mem_r32(K_Q_ADDR);
        const u32 p = mem_r32(q + 4);
        mem_w32(q + 4, p + n);
        return p;
    }
    void head(u32 p, u32 len) {
        const u32 slot = o2_op_slot(ot);
        mem_w32(p, mem_r32(slot) | (len << 24));
        mem_w32(o2_op_slot(ot), p & 0x00FFFFFFu);
    }
    void rect_in(u32 x, u32 wh) {
        const u32 q = mem_r32(K_SCR);
        mem_w32(q, mem_r16(a + x) | (((u32)(mem_r16s(a + x + 2))) << 16));
        mem_w32(q + 4, mem_r16(a + wh) | (((u32)(mem_r16s(a + wh + 2))) << 16));
    }
    u32 xy(s32 dx, s32 dy) {
        const u32 q = mem_r32(K_SCR);
        return (((u32)(mem_r16s(q) + mem_r16s(e + 4) + dx)) & 0xFFFFu) |
               (((u32)(mem_r16s(q + 2) + mem_r16s(e + 6) + dy)) << 16);
    }
    switch (op) {
    case 0: {
        
        GUEST_FRAME(f, 0x30);
        if (!o2_op_on(a, 0xC)) return a + 20;
        const u32 p = take(16);
        rect_in(0, 4);
        if (!o2_clip()) return a + 20;
        const u32 q = mem_r32(K_SCR);
        mem_w32(p + 8, xy(0, 0));
        mem_w32(p + 0xC, mem_r16(q + 4) | (((u32)(mem_r16s(q + 6))) << 16));
        mem_w8(p + 3, 3);
        mem_w32(p + 4, mem_r8(a + 8) | (mem_r8(a + 9) << 8) | (mem_r8(a + 0xA) << 16));
        mem_w8(p + 7, mem_r8(a + 0xB) ? 0x62u : 0x60u);
        head(p, 3);
        return a + 20;
    }
    case 1: {
        
        GUEST_FRAME(f, 0x30);
        if (!o2_op_on(a, 0x14)) return a + 0x1C;
        const u32 p = take(20);
        rect_in(0, 0x10);
        if (!o2_clip()) return a + 0x1C;
        mem_w32(p + 8, xy(0, 0));
        mem_w32(p + 0x10, ((((u32)(mem_r16s(a + 0x10))) << 2) & 0xFFFFu) |
                            (((u32)(mem_r16s(a + 0x12))) << 16));
        const u32 u = ((u32)(((s32)(((s16)(mem_r16s(a + 0xC) % 64)))) << 2));
        const u32 v = ((u32)(((s32)(((s16)(mem_r16s(a + 0xE) % 256)))) << 8));
        const u32 clut = (((u32)(mem_r16s(a + 0xA))) << 6) | ((mem_r16(a + 8) >> 4) & 0x3Fu);
        mem_w32(p + 0xC, u | v | (clut << 16));
        mem_w8(p + 3, 4);
        mem_w32(p + 4, mem_r8(a + 4) | (mem_r8(a + 5) << 8) | (mem_r8(a + 6) << 16));
        mem_w8(p + 7, mem_r8(a + 7) ? 0x66u : 0x64u);
        head(p, 4);
        return a + 0x1C;
    }
    case 2: {
        
        GUEST_FRAME(f, 0x30);
        const u32 p = take(12);
        const u32 py = mem_r16(a + 2), px = mem_r16(a);
        const u32 tp = ((mem_r8(a + 7) & 3u) << 5) | ((py & 0x100u) >> 4) | ((px & 0x3FFu) >> 6) | ((py & 0x200u) << 2);
        mem_w32(FRAME_AT(f, 0x10), 0);
        set_draw_mode(p, 0, 0, tp, 0);
        ot_link(o2_op_slot(ot), p);
        return a + 12;
    }
    case 3: {
        
        GUEST_FRAME(f, 0x38);
        if (!o2_op_on(a, 0x18)) return a + 0x20;
        const u32 p = take(40);
        const bool semi = mem_r8(a + 7) != 0xFF;
        const u32 abr = semi ? mem_r8(a + 7) : 0u;
        rect_in(0, 0x14);
        if (!o2_clip()) return a + 0x20;
        const u32 depth = mem_r8(a + 0x1E);
        const s32 k = depth == 0 ? 4 : depth == 1 ? 2 : ((s32)(inheritedScale));
        s32 u0 = ((s16)(mem_r16s(a + 0xC) % 64)) * k;
        if (mem_r16s(a + 0x14) < 0) u0 -= 1;
        s32 v0 = mem_r16s(a + 0xE) % 256;
        if (mem_r16s(a + 0x16) < 0) v0 -= 1;
        const s32 wk = mem_r16s(a + 0x10) * k;
        s32 w = wk - 1;
        if (mem_r16s(a + 0x14) == wk) w = mem_r16s(a + 0x14);
        s32 h = ((s32)(mem_r16(a + 0x12))) - 1;
        if (mem_r16s(a + 0x16) == mem_r16s(a + 0x12)) h = mem_r16(a + 0x12);
        if (((s16)(u0)) + ((s16)(w)) == 0x100) w -= 1;
        if (((s16)(v0)) + ((s16)(h)) == 0x100) h -= 1;
        mem_w8(p + 3, 9);
        mem_w32(p + 4, mem_r8(a + 4) | (mem_r8(a + 5) << 8) | (mem_r8(a + 6) << 16));
        mem_w8(p + 7, semi ? 0x2Eu : 0x2Cu);
        const s32 u = ((s16)(u0)), vv = ((s16)(v0));
        const u32 t0 = ((u32)(vv << 8));
        const u32 clut = (((u32)(mem_r16s(a + 0xA))) << 6) | ((mem_r16(a + 8) >> 4) & 0x3Fu);
        mem_w32(p + 0xC, ((u32)(u)) | t0 | (clut << 16));
        const u32 vb = ((u32)((vv + ((s16)(h))) << 8));
        mem_w32(p + 0x1C, ((u32)(u)) | vb);
        const s32 ur = u + ((s16)(w));
        mem_w32(p + 0x24, ((u32)(ur)) | vb);
        const u32 py = mem_r16(a + 0xE), px = mem_r16(a + 0xC);
        const u32 tp = ((mem_r8(a + 0x1E) & 3u) << 7) | ((abr & 3u) << 5) | ((py & 0x100u) >> 4) | ((px & 0x3FFu) >> 6) |
                       ((py & 0x200u) << 2);
        mem_w32(p + 0x14, (((u32)(ur)) | t0) | (tp << 16));
        const u32 q = mem_r32(K_SCR);
        const s32 qw = mem_r16s(q + 4), qh = mem_r16s(q + 6);
        mem_w32(p + 8, xy(0, 0));
        mem_w32(p + 0x10, xy(qw, 0));
        mem_w32(p + 0x18, xy(0, qh));
        mem_w32(p + 0x20, xy(qw, qh));
        head(p, 9);
        return a + 0x20;
    }
    case 4:
        
        return a + 16;
    case 5:
        
        mem_w32(mem_r32(K_Q_ADDR) + 0x3C, a);
        return a + 16;
    case 6: return o2_line_command(a, ot, e);
    case 8: o2_markers(); return 0;
    case 7: case 9: case 10: case 11:
        
        return 0x800E11E4u;
    default:
        return call_by_address(mem_r32(0x8010AEC4u + 4 * op), "a screen command of overlay 2", a, ot, e, 0);
    }
}

/* 800E1B48 */
void o2_markers(void)
{
    
    GUEST_FRAME(f, 0x40);
    const u32 ot = mem_r32(mem_r32(K_O) + 8);
    for (u32 i = 0; i < 4; ++i) {
        const u32 o = mem_r32(K_O);
        if (i == mem_r8(o + 0x7E)) {
            const u32 s = mem_r16(o + 2 * i + 0x19C);
            if (s < 0x80) mem_w16(o + 2 * i + 0x19C, s + 1);
        } else {
            if (mem_r16s(o + 2 * i + 0x19C) > 0) mem_w16(o + 2 * i + 0x19C, mem_r16(o + 2 * i + 0x19C) - 1);
            const u32 o2 = mem_r32(K_O);
            if (mem_r16(o2 + 2 * i + 0x19C) == 5) mem_w16(o2 + 2 * i + 0x194, mem_r16(o2 + 2 * i + 0x194) - 32);
            const u32 o3 = mem_r32(K_O);
            if (mem_r16s(o3 + 2 * i + 0x19C) < 5) mem_w16(o3 + 2 * i + 0x19C, 0);
        }
        const u32 ob = mem_r32(K_O);
        mem_w16(ob + 2 * i + 0x194, mem_r16(ob + 2 * i + 0x194) + mem_r16(ob + 2 * i + 0x19C));
        const u32 q = mem_r32(K_Q_ADDR);
        const u32 p = mem_r32(q + 4);
        mem_w32(q + 4, p + 24);
        mem_w8(p + 3, 5);
        mem_w8(p + 7, 0x28);
        mem_w8(p + 4, 0);
        mem_w8(p + 5, 0);
        mem_w8(p + 6, 0);
        const u32 o4 = mem_r32(K_O);
        const s32 ang = mem_r16s(o4 + 2 * i + 0x194);
        const u32 x = mem_r16(o4 + 4 * i + 0x184), y = mem_r16(o4 + 4 * i + 0x186);
        const u32 el = mem_r32(o4 + 0x16C);
        const u32 ex = mem_r16(el + 0x10), ey = mem_r16(el + 0x12);
        const s32 a0 = ang - 128, a1 = ang + 128;
        mem_w16(p + 8, ((u32)(22 * rcos(a0) / 4096)) + x + ex);
        mem_w16(p + 10, ((u32)(40 * rsin(a0) / 4096)) + y + ey);
        mem_w16(p + 12, ((u32)(22 * rcos(a1) / 4096)) + x + ex);
        mem_w16(p + 14, ((u32)(40 * rsin(a1) / 4096)) + y + ey);
        mem_w16(p + 16, ((u32)(18 * rcos(a0) / 4096)) + x + ex);
        mem_w16(p + 18, ((u32)(29 * rsin(a0) / 4096)) + y + ey);
        mem_w16(p + 20, ((u32)(18 * rcos(a1) / 4096)) + x + ex);
        mem_w16(p + 22, ((u32)(29 * rsin(a1) / 4096)) + y + ey);
        ot_link(ot + 4u * ((u32)(mem_r16s(mem_r32(mem_r32(K_Q_ADDR) + 0x3C) + 0xE))), p);
    }
}

/* 800E08D4 */
void o2_entry_motion(u32 i)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 e = mem_r32(mem_r32(K_O) + 0x16C) + 12 * i;
    s16 h(u32 off) { return mem_r16s(e + off); }
    void set(u32 off, s32 v) { mem_w16(e + off, ((u32)(v))); }
    void settle_up(void) {
        if (h(8) < 0) set(8, h(8) + 1);
        if (!mem_r16(e + 8)) set(0xA, 1);
    }
    switch (i) {
    case 0: return;
    case 1: o2_slide_screen_side(i); return;
    case 5: o2_slide_screen_top(i); return;
    case 7: o2_slide_screen_bottom(i); return;
    case 11: {
        const s32 st = h(0xA);
        if (st == 2) {
            set(4, h(4) + h(8));
            set(8, h(8) + 1);
            if (h(8) >= 26) set(0xA, 3);
        } else if (st == 0) {
            set(4, h(4) + h(8));
            settle_up();
        }
        return;
    }
    case 12: {
        const s32 st = h(0xA);
        if (st == 2) {
            set(4, h(4) + h(8));
            set(8, h(8) - 1);
            if (h(8) < -24) set(0xA, 3);
        } else if (st == 0) {
            set(4, h(4) + h(8));
            if (h(8) > 0) set(8, h(8) - 1);
            if (!mem_r16(e + 8)) set(0xA, 1);
            const u32 sc = mem_r32(G_SCENE);
            if ((mem_r32(sc + 0x128) & 8u) && (mem_r32(sc + 0x12C) & 8u)) {
                set(8, -h(8));
                set(0xA, 2);
            }
            if ((mem_r32(sc + 0x128) & 4u) && (mem_r32(sc + 0x12C) & 4u)) {
                set(8, -h(8));
                set(0xA, 2);
            }
        }
        return;
    }
    case 13: {
        const s32 st = h(0xA);
        if (st == 2) {
            set(4, h(4) + h(8));
            set(8, h(8) + 1);
        } else if (st == 0) {
            set(4, h(4) + h(8));
            settle_up();
        }
        return;
    }
    case 14: {
        const s32 st = h(0xA);
        if (st == 0) {
            set(6, h(6) + h(8));
            if (h(8) <= 0) set(0xA, 1);
            else set(8, h(8) - 1);
        } else if (st == 2) {
            set(6, h(6) + h(8));
            if (h(8) >= -24) set(8, h(8) - 1);
            else set(0xA, 3);
        }
        return;
    }
    case 15: {
        const s32 st = h(0xA);
        const u32 o = mem_r32(K_O);
        if (st == 0) {
            const s32 c = mem_r32s(o + 0x1A4);
            if (c >= 38) {
                set(0xA, 1);
            } else if (c >= 36) {
                if (c == 36) sound_play(92);
                set(6, h(6) + 4);
            } else if (c >= 33) {
                set(6, h(6) - 8);
            } else {
                set(6, h(6) + h(8));
                if (h(8) < 0) set(8, h(8) + 1);
            }
            const u32 o2 = mem_r32(K_O);
            mem_w32(o2 + 0x1A4, mem_r32(o2 + 0x1A4) + 1);
        } else if (st == 2) {
            set(6, h(6) + h(8));
            if (h(6) >= 480) set(0xA, 3);
            else set(8, h(8) + 2);
            const u32 o2 = mem_r32(K_O);
            if (mem_r32s(o2 + 0x1A4) > 0) mem_w32(o2 + 0x1A4, mem_r32(o2 + 0x1A4) - 1);
        }
        return;
    }
    default: return;
    }
}

void o2_screen_cb(u32 g, u32 i)
{
    const u32 fn = mem_r32(mem_r32(0x8010B060u + 4 * g) + 4 * i);
    switch (fn) {
    case 0x800E03CCu: case 0x800E11ECu:
    case 0x800E1F04u: case 0x800E1F0Cu: case 0x800E1F14u: case 0x800E1F1Cu:
    case 0x800E1F24u: case 0x800E1F2Cu: case 0x800E1F34u: case 0x800E1F3Cu:
    case 0x800E1F44u: case 0x800E1F4Cu: case 0x800E1F5Cu: case 0x800E1F64u:
    case 0x800E1F74u: case 0x800E1F7Cu:
    case 0x800E11E4u: case 0x800E1F54u: case 0x800E1F6Cu:
    case 0x800E1F84u: case 0x800E1F8Cu:
        
        return;
    case 0x800E1B48u: o2_markers(); return;
    case 0x800E2124u: o2_marker_scan_draw(); return;
    default:
        call_by_address(fn, "a screen callback of overlay 2", 0, 0, 0, 0);
    }
}

/* 800E22E4 */
void o2_screen(u32 i, u32 g)
{
    
    GUEST_FRAME(f, 0x30);
    const u32 o = mem_r32(K_O);
    const u32 ot = mem_r32(o + 8);
    u32 at = mem_r32(mem_r32(o + 4 * g + 0x160) + 4 * i);
    if (!g) o2_entry_motion(i);
    while (mem_r32(at) != 0xFFFFFFFFu) {
        const u32 op = mem_r32(at);
        const u32 e = mem_r32(mem_r32(K_O) + 4 * g + 0x16C) + 12 * i;
        const u32 fn = mem_r32(0x8010AEC4u + 4 * op);
        if (op <= 3 || (fn >= 0x800E0000u && fn < 0x800F0000u)) at = o2_op(op, at + 4, ot, e, g);
        else at = call_by_address(fn, "a screen primitive of package o2_a", at + 4, ot, e, 0);
    }
    o2_screen_cb(g, i);
}

/* 800E23FC */
void o2_screens_run(void)
{
    
    GUEST_FRAME(f, 0x28);
    for (u32 g = 0; g < 3; ++g)
        for (u32 i = 0; i < 32; ++i)
            if (mem_r32(mem_r32(K_O) + 4 * g + 0x178) & (1u << i)) o2_screen(i, g);
}

/* 800E2494 */
u32 o2_screens_frame(u32 p)
{
    
    GUEST_FRAME(f, 0x30);
    mem_w32(K_SCR, G_SCRATCH);
    psx_vsync(1);
    mem_w32(mem_r32(K_Q_ADDR) + 4, p + 0xC);
    mem_w32(FRAME_AT(f, 0x10), 0);
    set_draw_mode(p, 0, 0, 0, 0);
    ot_link(mem_r32(mem_r32(K_O) + 8), p);
    o2_screens_run();
    const u32 q = mem_r32(K_Q_ADDR);
    const u32 p2 = mem_r32(q + 4);
    mem_w32(q + 4, p2 + 0xC);
    mem_w32(FRAME_AT(f, 0x10), 0);
    set_draw_mode(p2, 0, 0, 0, 0);
    ot_link(mem_r32(mem_r32(K_O) + 8), p2);
    o2_fades();
    return mem_r32(mem_r32(K_Q_ADDR) + 4);
}
