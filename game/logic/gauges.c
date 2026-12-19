/*
 * gauges.c - translated from upstream AC3-decomp engine/sim/game/gauges.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DIGIT_KINDS (0x800B1074u)

#define K_GAUGE_FLASH (0x800C6D6Fu)

int display_link(u32 node, u32 packet);   /* (runtime/src/gpu/gpu_hooks.c) */
int display_link_chain(u32 node, u32 first, u32 last);
/* A chain the caller linked through its packets' tags (first ... last)
 * goes after the node: natively when it can, else in guest RAM (last
 * takes the node's link, the node points at first). */
int gr_staged(u32 a, u32 *at);
int gr_stage_link(u32 node, u32 first, u32 last);
void rt_log(const char *fmt, ...);
/* staged packets (logic/draw_records.c): a staged link to a table's node,
 * or linked in the stage's (or the scratchpad's) memory as the PS1 links */
/* 1: done; 2: link in memory (the stage's or the scratchpad's), never
 * natively; 0: not staged packets */
static int staged_link(u32 *ot, u32 *first, u32 *last)
{
    u32 f, l, o;
    if (!gr_staged(*first, &f) || !gr_staged(*last, &l)) return 0;
    *first = f; *last = l;
    if (gr_staged(*ot, &o)) { *ot = o; return 2; }   /* (a staged table's entry, or a staged packet) */
    if (gr_stage_link(*ot, f, l)) return 1;
    /* Scratch buckets are temporary chains consumed at stage close.
     * A guest OT, however, cannot dereference a low-24-bit EE address.
     * Keep its existing chain intact if native insertion failed. */
    if (mem_in_ram(*ot, 4)) {
        static u32 rejected;
        if (++rejected <= 4 || !(rejected & 255))
            rt_log("stage refused guest splice %08X -> %08X count %u\n", *ot, f, rejected);
        return 1;
    }
    return 2;
}
void ot_link_chain(u32 ot, u32 first, u32 last)
{
    const int st = staged_link(&ot, &first, &last);
    if (st == 1) return;
    if (!st && display_link_chain(ot, first, last)) return;
    mem_w32(last, (mem_r32(last) & 0xFF000000u) | (mem_r32(ot) & 0x00FFFFFFu));
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (first & 0x00FFFFFFu));
}
/* libgpu AddPrim: the packet goes after the node. Natively (kept outside
 * guest RAM, drawn when the walk reaches the node) when the node is in a
 * cleared ordering table or a natively linked packet; else in guest RAM. */
void ot_link(u32 ot, u32 p)
{
    u32 l = p;
    const int st = staged_link(&ot, &p, &l);
    if (st == 1) return;
    if (!st && display_link(ot, p)) return;
    mem_w32(p, (mem_r32(p) & 0xFF000000u) | (mem_r32(ot) & 0x00FFFFFFu));
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (p & 0x00FFFFFFu));
}

/* 8003B7B0 */
void hud_digit(s32 n, u32 x, u32 y, u32 kind, u32 p, u32 mode)
{
    
    const u32 t = K_DIGIT_KINDS + 8u * (kind == 0 ? 0u : kind == 1 ? 1u : 2u);
    if (mode == 0) pkt_rgb(p, 0, 0x83, 0);
    else if (mode == 1) pkt_rgb(p, 0x83, 0, 0);
    else if (mode == 2) pkt_rgb(p, 0x83, 0x83, 0);
    else if (mode == 3) pkt_rgb(p, 0x83, 0x83, 0x83);
    if (n == 10) {
        mem_w16(p + 10, y + 3);
        mem_w16(p + 16, 4);
        mem_w16(p + 8, x);
        mem_w16(p + 18, 3);
        mem_w8(p + 12, 0);
        mem_w8(p + 13, 0);
        return;
    }
    if (n == 11) {
        mem_w16(p + 10, y + 2);
        mem_w16(p + 16, 6);
        mem_w16(p + 18, 2);
        mem_w16(p + 8, x);
        mem_w8(p + 12, 0x2C);
        mem_w8(p + 13, 10);
        return;
    }
    if (n == -1) {
        mem_w16(p + 16, 4);
        mem_w16(p + 8, x);
        mem_w16(p + 10, y);
        mem_w16(p + 18, 6);
        mem_w8(p + 12, 0x28);
        mem_w8(p + 13, 6);
        return;
    }
    mem_w16(p + 8, x);
    mem_w16(p + 10, y);
    mem_w16(p + 16, mem_r16(t + 4));
    mem_w16(p + 18, mem_r8(t + 3));
    mem_w8(p + 12, mem_r8(t) + ((u32)(n)) * mem_r32(t + 4));
    mem_w8(p + 13, mem_r8(t + 1));
}

void gauge_digit(u32 sp_args, s32 n, u32 x, u32 y, u32 kind, u32 p, u32 mode)
{
    mem_w32(sp_args, p);
    mem_w32(sp_args + 4, mode);
    hud_digit(n, x, y, kind, p, mode);
}

/* 8005E40C */
u32 gauges_build(u32 st, u32 ot, u32 b)
{
    
    GUEST_FRAME(f, 0x20);
    gauge_templates(b);
    gauges_draw(st, ot, b);
    return b + 0x424;
}

/* 8005E178 */
void gauges_draw(u32 st, u32 ot, u32 b)
{
    
    GUEST_FRAME(f, 0x20);
    if (mem_r32(st) & 1u) gauge_speed_fill(st, ot, b + 8);
    if (mem_r32(st) & 2u) gauge_altitude_fill(st, ot, b + 0x9C);
    if (mem_r32(st) & 4u) gauge_heading_fill(st, ot, b + 0x1B8);
    if (mem_r32(st) & 0x10u) gauge_throttle_fill(st, ot, b + 0x30C);
    if (mem_r32(st) & 8u) gauge_weapons_fill(st, ot, b + 0x244);
    if (mem_r32(st) & 0x40u) gauge_damage_fill(st, ot, b + 0x384);
    if (mem_r32(st) & 0x80u) gauge_timer_fill(st, ot, b + 0x3DC);
    ot_link(ot, b);
}

/* 8005C680 */
void gauge_speed_fill(u32 st, u32 ot, u32 a)
{
    
    GUEST_FRAME(f, 0x40);
    u32 p = a + 0x14;
    u32 x = 0x40;
    s32 v = ((s32)(((u32)(mem_r32s(st + 8))) * 28u)) >> 12;
    for (s32 i = 0;;) {
        const s32 q = v / 10;
        gauge_digit(FRAME_AT(f, 0x10), v - q * 10, x, 0x89, 1, p, ((u32)(mem_r16s(st + 36))));
        v = q;
        ot_link(ot, p);
        if (!v) break;
        x -= 10;
        if (++i >= 4) break;
        p += 0x14;
    }
    pkt_rgb(a, mem_r8(st + 32), mem_r8(st + 33), mem_r8(st + 34));
    const u32 q0 = a + 0x64, q1 = a + 0x7C;
    const u32 ang = (mem_r32(st + 8) << 2) & 0x3FFFu;
    s32 sn(u32 i) { return ((s32)(mem_r16s(G_SIN_COS + 2 * i))); }
    s32 cs(u32 i) { return ((s32)(mem_r16s(G_SIN_COS + 2 * (i + 0x1000)))); }
    s32 scale(s32 s) { return ((s32)(((u32)(s)) * 37u)) >> 16; }
    s32 nscale(s32 s) { return ((s32)(0u - ((u32)(s)) * 37u)) >> 16; }
    const u32 a0 = (ang - 0x600u) & 0x3FFFu, a2 = (ang + 0x600u) & 0x3FFFu;
    pkt_rgb(q1, mem_r8(st + 28), mem_r8(st + 29), mem_r8(st + 30));
    pkt_rgb(q0, mem_r8(st + 28), mem_r8(st + 29), mem_r8(st + 30));
    s32 t = scale(sn(a0));
    mem_w16(q0 + 8, ((u32)(t + 20)));
    mem_w16(q1 + 8, ((u32)(20 - t)));
    t = nscale(cs(a0));
    mem_w16(q0 + 10, ((u32)(t + 0x89)));
    mem_w16(q1 + 10, ((u32)(0x89 - t)));
    t = scale(sn(ang));
    mem_w16(q0 + 12, ((u32)(t + 20)));
    mem_w16(q1 + 12, ((u32)(20 - t)));
    t = nscale(cs(ang));
    mem_w16(q0 + 14, ((u32)(t + 0x89)));
    mem_w16(q1 + 14, ((u32)(0x89 - t)));
    mem_w16(q1 + 16, 20);
    mem_w16(q0 + 16, 20);
    mem_w16(q1 + 18, 0x89);
    mem_w16(q0 + 18, 0x89);
    t = scale(sn(a2));
    mem_w16(q0 + 20, ((u32)(t + 20)));
    mem_w16(q1 + 20, ((u32)(20 - t)));
    t = nscale(cs(a2));
    mem_w16(q0 + 22, ((u32)(t + 0x89)));
    mem_w16(q1 + 22, ((u32)(0x89 - t)));
    ot_link_chain(ot, q0, a);
}

/* 8005CB48 */
void gauge_altitude_fill(u32 st, u32 ot, u32 a)
{
    
    GUEST_FRAME(f, 0x50);
    mem_w32(FRAME_AT(f, 0x54), ot);
    s32 v = ((s32)(0u - ((u32)(mem_r32s(st + 4) >> 12)) * 2u)) / 3;
    s32 tens = (v / 10) % 10;
    if (v > 99999) v = 99999;
    else if (v < -9999) v = -9999;
    u32 p = a + 0x8C;
    if (v < 0) {
        gauge_digit(FRAME_AT(f, 0x10), 11, 0xF3, 0x67, 0, a + 0xF0, ((u32)(mem_r16s(st + 36))));
        v = -v;
        ot_link(ot, a + 0xF0);
    }
    u32 x = 0x11B;
    for (s32 i = 0;;) {
        const s32 q = v / 10;
        mem_w32(FRAME_AT(f, 0x20), 0xFF000000u);
        gauge_digit(FRAME_AT(f, 0x10), v - q * 10, x, 0x66, 1, p, ((u32)(mem_r16s(st + 36))));
        v = q;
        ot_link(ot, p);
        if (!v) break;
        x -= 10;
        if (++i >= 5) break;
        p += 0x14;
    }
    pkt_rgb(a, mem_r8(st + 32), mem_r8(st + 33), mem_r8(st + 34));
    pkt_rgb(a + 0x14, mem_r8(st + 32), mem_r8(st + 33), mem_r8(st + 34));
    if (tens < 0) tens += 10;
    for (s32 i = 0; i < 5; ++i) {
        const u32 s = a + 0x28 + 20u * ((u32)(i));
        pkt_rgb(s, mem_r8(st + 32), mem_r8(st + 33), mem_r8(st + 34));
        mem_w16(s + 10, ((u32)(tens + 0x60 - 10 + 10 * i)));
    }
    const u32 r = FRAME_AT(f, 0x18);
    mem_w16(r, 0x12E);
    mem_w16(r + 2, 0x60);
    mem_w16(r + 4, 6);
    mem_w16(r + 6, 0x28);
    if (mem_r32(mem_r32(G_SCENE) + 4) == 1) mem_w16(r + 2, 0x160);
    set_draw_area(a + 0x104, r);
    mem_w16(r + 4, 0x140);
    mem_w16(r, 0);
    mem_w16(r + 2, 0);
    mem_w16(r + 6, 0xF0);
    if (mem_r32(mem_r32(G_SCENE) + 4) == 1) mem_w16(r + 2, 0x100);
    set_draw_area(a + 0x110, r);
    cat_prim(a + 0x14, a + 0x104);
    cat_prim(a + 0x104, a + 0x28);
    cat_prim(a + 0x78, a + 0x110);
    ot_link_chain(ot, a, a + 0x110);
}

/* 8005D000 */
void gauge_heading_fill(u32 st, u32 ot, u32 a)
{
    
    GUEST_FRAME(f, 0x40);
    const bool limit = mem_r16s(st + 38) == 1;
    s32 hi, lo;
    if (limit && mem_r32s(st + 40) < 1800) {
        const s32 t = mem_r32s(st + 40);
        hi = t / 30;
        lo = (100 * (t - 30 * hi)) / 30;
    } else {
        const s32 t = mem_r32s(st + 40);
        hi = t / 1800;
        lo = t / 30 - 60 * hi;
    }
    const u32 mode = limit ? 1u : (mem_r8(st + 32) ? 1u : 0u);
    gauge_digit(FRAME_AT(f, 0x10), hi / 10, 0x18, 0xD3, 1, a + 0x28, mode);
    gauge_digit(FRAME_AT(f, 0x10), hi % 10, 0x22, 0xD3, 1, a + 0x3C, mode);
    gauge_digit(FRAME_AT(f, 0x10), 10, 0x2C, 0xD3, 1, a + 0x50, mode);
    gauge_digit(FRAME_AT(f, 0x10), lo / 10, 0x31, 0xD3, 1, a + 0x64, mode);
    gauge_digit(FRAME_AT(f, 0x10), lo % 10, 0x3B, 0xD3, 1, a + 0x78, mode);
    if (limit) pkt_rgb(a, 0x83, 0, 0);
    else pkt_rgb(a, mem_r8(st + 32), mem_r8(st + 33), mem_r8(st + 34));
    const u32 s = a + 0x14;
    bool dark;
    if (limit) {
        if (mem_r32(st + 40) & 4u) {
            dark = true;
        } else {
            pkt_rgb(s, 0x83, 0, 0);
            dark = false;
        }
    } else {
        dark = (((s32)(mem_r32(st + 40) << 1)) / 15) & 1;
        if (!dark) pkt_rgb(s, mem_r8(st + 32), mem_r8(st + 33), mem_r8(st + 34));
    }
    if (dark) pkt_rgb(s, 0, 0, 0);
    ot_link_chain(ot, a, a + 0x78);
}

/* 8005D468 */
void gauge_throttle_fill(u32 st, u32 ot, u32 a)
{
    
    GUEST_FRAME(f, 0x30);
    const s32 raw = mem_r32s(st + 12);
    const s32 v = raw >= 0x1001 ? 0x1000 : (raw < 0 ? 0 : raw);
    pkt_rgb(a, mem_r8(st + 32), mem_r8(st + 33), mem_r8(st + 34));
    s32 pct = (v * 100) >> 12;
    const u32 bar = a + 0x14;
    u32 r = 0, g = 0;
    const bool flash = mem_r8(K_GAUGE_FLASH) != 0;
    if (flash && (mem_r32(st) & 0x20u)) {
        pkt_rgb(bar, mem_r8(st + 32), mem_r8(st + 33), mem_r8(st + 34));
    } else {
        const s32 k = (131 * pct) / 100;
        r = ((u32)(0x83 - k));
        g = ((u32)(k));
        if (pct < 20 && (mem_r32(st + 40) & 1u)) r = (r & 0xFFu) >> 2;
        mem_w8(bar + 4, r);
        mem_w8(bar + 5, g);
        mem_w8(bar + 6, 0);
    }
    s32 c = 15 - (v >> 8);
    if (c < 0) c = 0;
    mem_w16(bar + 14, ((u32)((c & 3) + ((c & 0xC) << 4) + 0x7E18)));
    ot_link_chain(ot, a, bar);
    if (mem_r32(st) & 0x20u) {
        const u32 s = a + 0x28;
        if (mem_r8(K_GAUGE_FLASH)) {
            pkt_rgb(s, mem_r8(st + 32), mem_r8(st + 33), mem_r8(st + 34));
        } else {
            mem_w8(s + 4, r);
            mem_w8(s + 5, g);
            mem_w8(s + 6, 0);
        }
        ot_link(ot, s);
    }
    pct = 100 - pct;
    u32 p = a + 0x3C;
    const u32 mode = ((u32)(mem_r16s(st + 36)));
    if (pct >= 100) {
        gauge_digit(FRAME_AT(f, 0x10), 1, 0xEE, 0xDB, 1, p, mode);
        ot_link(ot, p);
        p = a + 0x50;
    }
    if (pct >= 10) {
        gauge_digit(FRAME_AT(f, 0x10), (pct / 10) % 10, 0xF4, 0xDB, 1, p, ((u32)(mem_r16s(st + 36))));
        ot_link(ot, p);
        p += 0x14;
    }
    gauge_digit(FRAME_AT(f, 0x10), pct % 10, 0xFC, 0xDB, 1, p, ((u32)(mem_r16s(st + 36))));
    ot_link(ot, p);
}

/* 8005D998 */
void gauge_weapons_fill(u32 st, u32 ot, u32 a)
{
    
    GUEST_FRAME(f, 0x30);
    pkt_rgb(a, mem_r8(st + 32), mem_r8(st + 33), mem_r8(st + 34));
    ot_link(ot, a);
    u32 p = a + 0x14;
    const s32 spent = mem_r32s(st + 20) - mem_r32s(st + 16);
    if (mem_r32s(st + 20) > 0) {
        for (s32 i = 0; i < mem_r32s(st + 20); ++i, p += 0x14) {
            if (i < mem_r32s(st + 24) || i < spent)
                pkt_rgb(p, mem_r8(st + 32) >> 2, mem_r8(st + 33) >> 2, mem_r8(st + 34) >> 2);
            else
                pkt_rgb(p, mem_r8(st + 32), mem_r8(st + 33), mem_r8(st + 34));
            ot_link(ot, p);
        }
    }
    if (mem_r32s(st + 16) >= 100) {
        gauge_digit(FRAME_AT(f, 0x10), 1, 0xED, 0xC8, 1, a + 0x8C, ((u32)(mem_r16s(st + 36))));
        ot_link(ot, a + 0x8C);
    }
    const s32 n = mem_r32s(st + 16);
    if (n >= 10) {
        gauge_digit(FRAME_AT(f, 0x10), (n / 10) % 10, 0xF3, 0xC8, 1, a + 0xA0, ((u32)(mem_r16s(st + 36))));
        ot_link(ot, a + 0xA0);
    }
    gauge_digit(FRAME_AT(f, 0x10), mem_r32s(st + 16) % 10, 0xFB, 0xC8, 1, a + 0xB4, ((u32)(mem_r16s(st + 36))));
    ot_link(ot, a + 0xB4);
}

/* 8005DE40 */
void gauge_damage_fill(u32 st, u32 ot, u32 a)
{
    
    for (u32 i = 0; i < 2; ++i) pkt_rgb(a + 20 * i, mem_r8(st + 32), mem_r8(st + 33), mem_r8(st + 34));
    for (u32 i = 0; i < 3; ++i) pkt_rgb(a + 0x28 + 16 * i, mem_r8(st + 28) >> 1, mem_r8(st + 29) >> 1, mem_r8(st + 30) >> 1);
    ot_link_chain(ot, a, a + 0x48);
}

/* 8005E018 */
void gauge_timer_fill(u32 st, u32 ot, u32 a)
{
    
    pkt_rgb(a + 0x28, mem_r8(st + 28) >> 1, mem_r8(st + 29) >> 1, mem_r8(st + 30) >> 1);
    pkt_rgb(a + 0x38, mem_r8(st + 28) >> 1, mem_r8(st + 29) >> 1, mem_r8(st + 30) >> 1);
    pkt_rgb(a, mem_r8(st + 32) >> 1, mem_r8(st + 33) >> 1, mem_r8(st + 34) >> 1);
    pkt_rgb(a + 0x14, mem_r8(st + 32) >> 1, mem_r8(st + 33) >> 1, mem_r8(st + 34) >> 1);
    ot_link_chain(ot, a + 0x28, a + 0x14);
}
