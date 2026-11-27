/*
 * ports/o134/drawing_state.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/drawing_state.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_PRIMS (0x800DDA58u)
#define K_SCREENS (0x800DD9DCu)

#define K_STATE (0x800DD9D0u)
#define K_CARDS (0x800DDA48u)

#define K_ORIGIN_X (32)
#define K_ORIGIN_Y (34)
#define K_CURSOR_X (36)
#define K_CURSOR_Y (38)

/* 800D5548 */
void o1_empty_5548(void)
{  }

/* 800DA9D4 */
u32 o1_draw_complete(void)
{  return 1; }

/* 800D7CD4 */
u32 o1_text_fold_position(u32 position)
{
    
    const u32 prims = mem_r32(K_PRIMS);
    mem_w16(prims + 72, position);
    return prims;
}

/* 800DA4F4 */
u32 o1_flow_auxiliary(u32 value)
{
    
    const u32 flow = mem_r32(0x800DD910u);
    mem_w32(flow + 8, value);
    return flow;
}

/* 800DA828 */
u32 o1_screen_text_select(u32 value)
{
    
    const u32 screens = mem_r32(K_SCREENS);
    mem_w32(screens + 28, value);
    return screens;
}

/* 800DA6FC */
u32 o1_animation_table(void)
{
    
    return mem_r32(mem_r32(K_SCREENS) + 16);
}

/* 800DB910 */
u32 o1_clip_select(u32 clip)
{
    
    mem_w32(mem_r32(K_SCREENS) + 44, clip);
    return clip + 16;
}

/* 800D0AEC */
u32 o1_menu_timer_advance(void)
{
    
    const u32 state = mem_r32(K_STATE), next = mem_r16(state + 78) + 1;
    mem_w16(state + 78, next);
    return next;
}

/* 800D5C80 */
u32 o1_card_operation_status(void)
{
    
    return mem_r8(mem_r32(mem_r32(K_CARDS) + 744) + 8);
}

/* 800DA484 */
u32 o1_menu_delay(void)
{
    
    return 0xFFFFFFFEu;
}

/* 800D75E4 */
u32 o1_account_exit_begin(void)
{
    
    const u32 state = mem_r32(K_STATE);
    mem_w32(state + 72, 0);
    mem_w16(state + 16, 0);
    mem_w16(state + 14, 1);
    return state;
}

/* 800D7C40 */
u32 o1_text_origin_set(u32 x, u32 y)
{
    
    const u32 prims = mem_r32(K_PRIMS);
    mem_w16(prims + K_ORIGIN_X, x); mem_w16(prims + K_CURSOR_X, x);
    mem_w16(prims + K_ORIGIN_Y, y); mem_w16(prims + K_CURSOR_Y, y);
    return prims;
}

/* 800D7CE4 */
u32 o1_text_fold_set(u32 enabled, u32 from, u32 to)
{
    
    mem_w8(mem_r32(K_PRIMS) + 67, enabled);
    const u32 prims = mem_r32(K_PRIMS);
    mem_w16(prims + 68, from); mem_w16(prims + 70, to);
    return prims;
}

/* 800D7C60 */
u32 o1_text_rgb_set(u32 red, u32 green, u32 blue)
{
    
    mem_w8(mem_r32(K_PRIMS) + 12, red);
    mem_w8(mem_r32(K_PRIMS) + 13, green);
    const u32 prims = mem_r32(K_PRIMS);
    mem_w8(prims + 14, blue);
    return prims;
}

/* 800D8094 */
u32 o1_text_origin_get(u32 x, u32 y)
{
    
    mem_w16(x, mem_r16(mem_r32(K_PRIMS) + K_ORIGIN_X));
    const u32 originY = mem_r16(mem_r32(K_PRIMS) + K_ORIGIN_Y);
    mem_w16(y, originY);
    return originY;
}
