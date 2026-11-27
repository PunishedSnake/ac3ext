/*
 * ports/o2_a/screen_queries.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/screen_queries.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MENU (0x80112DC4u)
#define K_SCREENS (0x80112DC0u)

#define K_ENTRIES (364)
#define K_CLIP (60)
#define K_FADE_VALUES (80)
#define K_FADE_STATES (88)
#define K_FLAGS (92)

/* 800DED38 */
s32 o2_entry_state(u32 group, u32 index)
{
    
    const u32 entries = mem_r32(mem_r32(K_MENU) + K_ENTRIES + 4 * group);
    return mem_r16s(entries + 12 * index + 10);
}

/* 800DEE60 */
u32 o2_flag_value(u32 index)
{
    
    return mem_r8(mem_r32(mem_r32(K_SCREENS) + K_FLAGS) + index);
}

/* 800DEEA8 */
s32 o2_fade_value(u32 index)
{
    
    return mem_r16s(mem_r32(mem_r32(K_SCREENS) + K_FADE_VALUES) + 2 * index);
}

/* 800DEFEC */
u32 o2_clip_accept(void)
{
    
    return 1;
}

/* 800DF2B0 */
u32 o2_clip_fade_complete(void)
{
    
    const u32 screens = mem_r32(K_SCREENS), clip = mem_r32(screens + K_CLIP);
    const u32 index = ((u32)(mem_r16s(clip + 12)));
    return mem_r16s(mem_r32(screens + K_FADE_STATES) + 2 * index) == 2;
}
