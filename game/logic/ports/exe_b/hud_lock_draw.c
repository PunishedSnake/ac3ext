/*
 * ports/exe_b/hud_lock_draw.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_b/hud_lock_draw.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#include "logic/ports/exe_b/hud_packets.h"

/* uses the lock-on HUD packet helpers (hud_packets.h) */

/* 8003F018 */
u32 lock_draw_begin(void)
{
    
    const u32 state = mem_r32(K_LOCK_BLOCKS);
    for (size_t _i1 = 0; _i1 < 4; ++_i1) { const u32 off = ((const u32[]){20u, 16u, 12u, 8u})[_i1]; mem_w32(state + off, 0); }
    const u32 packet = mem_r32(state + 4 * mem_r32(mem_r32(G_SCENE) + 4));
    mem_w32(K_LOCK_PRIMS, packet);
    return packet;
}

/* 8003F054 */
u32 lock_draw_link(void)
{
    
    const u32 ot = mem_r32(mem_r32(G_WORLD) + 16);
    typedef struct Pool {
    u32 count, start, stride;
} Pool;
    for (size_t _i2 = 0; _i2 < 4; ++_i2) { const Pool pool = ((const Pool[]){(Pool){8, 8, 16}, {12, 0x408, 24}, {16, 0x1008, 20}, {20, 0x1508, 20}})[_i2]; 
        const u32 state = mem_r32(K_LOCK_BLOCKS);
        if (mem_r32s(state + pool.count) <= 0) continue;
        const u32 packets = mem_r32(K_LOCK_PRIMS);
        for (s32 i = 0; i < mem_r32s(state + pool.count); ++i)
            ot_link(ot, packets + pool.start + ((u32)(i)) * pool.stride);
     }
    ot_link(ot, mem_r32(K_LOCK_PRIMS));
    return mem_r32(ot);
}

/* 8003FA80 */
u32 lock_draw_rectangle(u32 index, u32 rgb)
{
    
    GUEST_FRAME(frame, 16);
    const u32 blip = mem_r32(K_BLIPS + 4 * index);
    if (!blip) return 1;
    const u32 relation = mem_r32(K_RELATIONS + 4 * index);
    if (!relation) return 1;
    const s32 radius = mem_r16s(blip + 6), x = mem_r16s(blip + 8), y = mem_r16s(blip + 10);
    const s32 left = x - radius, right = x + radius, top = y - radius, bottom = y + radius;
    mem_w32(FRAME_AT(frame, 0), ((u32)(left))); mem_w32(FRAME_AT(frame, 4), ((u32)(right)));
    mem_w32(FRAME_AT(frame, 8), ((u32)(top))); mem_w32(FRAME_AT(frame, 12), ((u32)(bottom)));
    if (mem_r32(relation) & 0x100u) {
        polyline(rgb, (Point){left, bottom}, (Point){left, top}, (Point){right, top});
        return polyline(rgb, (Point){right, top}, (Point){right, bottom}, (Point){left, bottom});
    }
    const s32 length = radius >> 2;
    polyline(rgb, (Point){left + length, top}, (Point){left, top}, (Point){left, top + length});
    polyline(rgb, (Point){right - length, top}, (Point){right, top}, (Point){right, top + length});
    polyline(rgb, (Point){left + length, bottom}, (Point){left, bottom}, (Point){left, bottom - length});
    return polyline(rgb, (Point){right - length, bottom}, (Point){right, bottom}, (Point){right, bottom - length});
}

/* 80040530 */
u32 lock_draw_heading(u32 index)
{
    
    GUEST_FRAME(frame, 16);
    const u32 blip = mem_r32(K_BLIPS + 4 * index);
    if (!blip) return 1;
    const u32 entity = slot(index), view = mem_r32(mem_r32(G_WORLD) + 40);
    const u32 angle = (mem_r16(entity + 26) - mem_r16(view + 22)) & 0x3FFFu;
    const u32 kSine = 0x800104ACu;
    const s32 sine = mem_r16s(kSine + 2 * angle), cosine = mem_r16s(kSine + 2 * (angle + 0x1000));
    const s32 radius = mem_r16s(blip + 6), half = radius >> 1;
    const s32 dx = (cosine - sine) * half >> 14, dy = (sine + cosine) * half >> 14;
    point(FRAME_AT(frame, 0), 0, (Point){0, radius - 4});
    point(FRAME_AT(frame, 0), 4, (Point){4, radius + 4});
    point(FRAME_AT(frame, 0), 8, (Point){-4, radius + 4});
    for (size_t _i3 = 0; _i3 < 3; ++_i3) { const u32 off = ((const u32[]){0u, 4u, 8u})[_i3]; 
        const s32 x = mem_r16s(FRAME_AT(frame, off)), y = mem_r16s(FRAME_AT(frame, off + 2));
        point(FRAME_AT(frame, 0), off, (Point){
            ((s32)(mem_r16(blip + 8))) + ((cosine * x - sine * y) >> 14) + dx,
            ((s32)(mem_r16(blip + 10))) + ((sine * x + cosine * y) >> 14) + dy});
     }
    
    Point p(u32 off) { return (Point){mem_r16s(FRAME_AT(frame, off)), mem_r16s(FRAME_AT(frame, off + 2))}; }
    line(K_LOCK_BLOCKS, K_LOCK_PRIMS, 8, 8, p(0), p(4), 0x00FF00);
    line(K_LOCK_BLOCKS, K_LOCK_PRIMS, 8, 8, p(0), p(8), 0x00FF00);
    return 0;
}

/* 80040740 */
u32 lock_draw_status(u32 kind, s32 x, s32 y, u32 previous)
{
    
    kind &= 255;
    if (!kind) return previous;
    const u32 entry = 0x800B10CCu + 4 * kind;
    const u32 rgb = kind == 1 ? 0x000083 : kind == 2 ? 0x008383 : kind == 3 ? 0x832300 : 0xFFFFFFFFu;
    return sprite(entry, x - mem_r8(entry + 2) - 2, y, rgb);
}

/* 8004084C */
u32 lock_draw_type(u32 kind, s32 x, s32 y)
{
    
    const u32 entry = 0x800B10DCu + 4 * kind;
    if (!mem_r8(entry + 2)) return 0;
    return sprite(entry, x - mem_r8(entry + 2) - 2, y, 0x008300);
}

/* 80040900 */
u32 lock_draw_character(u32 kind, s32 x, s32 y)
{
    
    const u32 entry = 0x800B1234u + 4 * kind;
    if (!mem_r8(entry + 2)) return 0;
    return sprite(entry, x + 2, y, 0x008300);
}

/* 80040E70 */
u32 lock_draw_acquisition(void)
{
    
    const u32 kLock = 0x800BCEC8u;
    if (!mem_r8(kLock)) return 0;
    const s32 radius = mem_r16s(kLock + 2), x = mem_r16s(kLock + 4), y = mem_r16s(kLock + 6);
    if (mem_r8(kLock + 1) < 32) {
        const s32 extent = radius + (radius >> 3);
        polyline(0x0000FF, (Point){x, y - extent}, (Point){x + extent, y}, (Point){x, y + extent});
        return polyline(0x0000FF, (Point){x, y - extent}, (Point){x - extent, y}, (Point){x, y + extent});
    }
    const s32 inset = radius >> 2;
    const s32 left = x - radius, right = x + radius, top = y - radius, bottom = y + radius;
    const s32 innerLeft = x - inset, innerRight = x + inset, innerTop = y - inset, innerBottom = y + inset;
    
    void draw(Point a, Point b) { line(K_LOCK_BLOCKS, K_LOCK_PRIMS, 8, 8, a, b, 0x0000FF); }
    draw((Point){x, top}, (Point){x, innerTop}); draw((Point){x, bottom}, (Point){x, innerBottom});
    draw((Point){left, y}, (Point){innerLeft, y}); draw((Point){right, y}, (Point){innerRight, y});
    draw((Point){innerLeft, top}, (Point){innerRight, top}); draw((Point){innerLeft, bottom}, (Point){innerRight, bottom});
    draw((Point){left, innerTop}, (Point){left, innerBottom});
    return line(K_LOCK_BLOCKS, K_LOCK_PRIMS, 8, 8, (Point){right, innerTop}, (Point){right, innerBottom}, 0x0000FF);
}
