/*
 * ports/o2_a/menu_helpers.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/menu_helpers.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MENU (0x80112DC4u)
#define K_SCREENS (0x80112DC0u)
#define K_SELECTOR (0x80112DD0u)

#define K_LOAD_PHASE (454)
#define K_ENTRY_TABLES (364)
#define K_FLAGS (92)

static u32 menu(void)
{ return mem_r32(K_MENU); }

static void ready_when_idle(u32 stage)
{
    if (mem_r32(mem_r32(G_SCENE) + 68) != 1) mem_w16(menu() + K_LOAD_PHASE, stage);
}

static void metadata_font(void)
{ o2_text_font(6); o2_text_rgb(128, 128, 128); }

/* 800CED08 */
void o2_aircraft_request_ready(void)
{
    
    ready_when_idle(3);
}

/* 800CF6B0 */
void o2_selector_completion_clear(void)
{
    
    mem_w8(mem_r32(K_SELECTOR) + 4, 0);
}

/* 800D0828 */
u32 o2_selector_idle(u32 previous)
{
    
    return previous;
}

/* 800D1410 */
u32 o2_frontend_idle(u32 previous)
{
    
    return previous;
}

/* 800D14A0 */
void o2_frontend_request_ready(void)
{
    
    ready_when_idle(0);
}

/* 800D1558 */
void o2_frontend_secondary_ready(void)
{
    
    ready_when_idle(0);
}

/* 800D1B04 */
u32 o2_selection_bit_index(u32 mask)
{
    
    for (u32 bit = 0; bit < 6; ++bit) if (mask & (1u << bit)) return bit;
    return 0xFFFFFFFFu;
}

/* 800D31A8 */
u32 o2_metadata_idle(u32 previous)
{
    
    return previous;
}

/* 800D31B0 */
void o2_metadata_font_first(void)
{
    
    GUEST_FRAME(frame, 24);
    metadata_font();
}

/* 800D31E0 */
void o2_metadata_font_second(void)
{
    
    GUEST_FRAME(frame, 24);
    metadata_font();
}

/* 800D3210 */
void o2_metadata_font_third(void)
{
    
    GUEST_FRAME(frame, 24);
    metadata_font();
}

/* 800D32DC */
void o2_metadata_palette_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_text_alternate_palette(1);
}

/* 800DE718 */
void o2_frontend_reset(void)
{
    
    const u32 state = menu();
    mem_w8(state + 126, 0);
    const u32 current = menu();
    mem_w32(state + 80, 0); mem_w8(current + 125, 1);
}

/* 800DE73C */
void o2_frontend_cancel(void)
{
    
    const u32 scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 300) & 32) && !(mem_r32(scene + 296) & 0x5F)) {
        mem_w8(menu() + 124, 0); mem_w8(menu() + 125, 0); mem_w8(menu() + 126, 4);
    }
}

/* 800DE8F0 */
u32 o2_menu_order_table(void)
{
    
    return mem_r32(menu() + 8);
}

/* 800DED68 */
void o2_entry_position(u32 group, u32 index, u32 x, u32 y)
{
    
    GUEST_FRAME(frame, 32);
    const u32 signedX = ((u32)(((s16)(x)))), signedY = ((u32)(((s16)(y))));
    mem_w32(FRAME_AT(frame, 16), signedY); mem_w32(FRAME_AT(frame, 20), 0);
    o2_entry_set(group, index, 1, signedX, signedY, 0);
}

/* 800DEDA0 */
u32 o2_entry_position_read(u32 group, u32 index, u32 output)
{
    
    const u32 table = menu() + K_ENTRY_TABLES + 4 * group;
    mem_w16(output, mem_r16(mem_r32(table) + 12 * index + 4));
    mem_w16(output + 2, mem_r16(mem_r32(table) + 12 * index + 6));
    return 1;
}

/* 800DEFB4 */
void o2_flags_clear(void)
{
    
    for (u32 flag = 0; flag < 64; ++flag) mem_w8(mem_r32(mem_r32(K_SCREENS) + K_FLAGS) + flag, 0);
}
