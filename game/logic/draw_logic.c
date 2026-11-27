/*
 * draw_logic.c - translated from upstream AC3-decomp engine/sim/game/draw_logic.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_FX (0x800BCF90u)

static bool paused(void)
{ return (mem_r32(mem_r32(G_SCENE)) & 0x20000000u) != 0; }

/* 8009044C */
void gun_muzzle(u32 rec)
{
    
    const s32 kind = mem_r16s(rec + 4);
    const s32 t = mem_r32s(rec) - 2;
    const u32 view = mem_r32(mem_r32(G_WORLD) + 40);
    if (mem_r32(view + 80) == 1) return;
    
    GUEST_FRAME(f, 0x40);
    if (t < 0 || ((u32)(kind)) >= 6u) return;
    const u32 mat = FRAME_AT(f, 0x10);
    rot_matrix_yxz(slot(0) + 24, mat);
    set_rot_matrix(mat);
    gte_mtc2(0, 0xFF9C0000u);
    gte_mtc2(1, 0xF38u);
    gte_op(0x486012);
    const u32 w = mem_r32(G_WORLD);
    mem_w16(w + 120, gte_mfc2(25));
    mem_w16(w + 122, gte_mfc2(26));
    mem_w16(w + 124, gte_mfc2(27));
}

/* 8008FFAC */
void view_filters(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 sc = mem_r32(G_SCENE);
    const u32 fx = mem_r32(K_FX);
    u32 v = mem_r16(sc + 942);
    const u32 pad = mem_r16(sc + 96);
    if (v & 4u) {
        v &= ~4u;
        mem_w32(fx + 1480, mem_r32(fx + 1480) | 1u);
        mem_w16(sc + 942, v);
    }
    if (pad & 0x300u) {
        if (pad & 0x200u) v ^= 1u;
        if (pad & 0x100u) {
            if (v & 2u) v |= 4u;
            v ^= 2u;
        }
        mem_w16(sc + 942, v);
    }
    if (v & 6u) {
        mem_w32(fx + 1480, mem_r32(fx + 1480) | 1u);
        if (v & 2u) {
            
            
            for (s32 h = 0xF0; h > 0; h -= 0x30)
                for (s32 w = 0x140; w > 0; w -= 0x20) lib_rand();
        }
    }
}

/* 8008C0A0 */
void engine_flames(u32 st)
{
    
    const u32 def = mem_r32(mem_r32(G_EXIT) + 12);
    u32 n = mem_r8(def + 12);
    if (!n) return;
    if (n >= 3) n = 2;
    s32 thrust = mem_r16s(st + 6);
    if (thrust <= 0) return;
    if (thrust >= 4097) thrust = 4096;
    const bool stop = paused();
    u32 bits = mem_r32(st + 12);
    if (!stop) bits <<= 2;
    for (u32 i = 0; i < n; ++i)
        if (!stop && (lib_rand() & 0xFFF) >= 2 * (3966 - thrust)) bits |= 1u << i;
    if (!stop) mem_w32(st + 12, bits);
}
