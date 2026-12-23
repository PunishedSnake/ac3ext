/*
 * ports/o134/card_lifecycle.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/card_lifecycle.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_CARDS (0x800DDA48u)
#define K_STATE (0x800DD9D0u)

#define K_DIRECTORY (744)
#define K_SAVE_SLOTS (748)
#define K_LOADED_SAVE (760)

/* 800D51FC */
u32 o1_card_directory_reset(void)
{
    
    const u32 cards = mem_r32(K_CARDS);
    mem_w32(mem_r32(cards + K_DIRECTORY) + 4, 0x00990426u);
    mem_w8(mem_r32(cards + K_DIRECTORY) + 8, 0);
    mem_w8(mem_r32(mem_r32(K_CARDS) + K_DIRECTORY) + 9, 0);
    for (u32 i = 0; i < 112; ++i)
        mem_w8(mem_r32(mem_r32(K_CARDS) + K_DIRECTORY) + 16 + i, 0);
    const u32 directory = mem_r32(mem_r32(K_CARDS) + K_DIRECTORY);
    mem_w32(directory + 12, 0);
    return directory;
}

/* 800D1ADC */
u32 o1_card_initial_poll_finish(void)
{
    
    GUEST_FRAME(frame, 24);
    const s32 first = t1_card_status(0), second = t1_card_status(1);
    if (first == 0) return ((u32)(second));
    if (second == 0) return 0x800E0000u;
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + 76, 1); mem_w16(state + 78, 0);
    return 1;
}

/* 800D237C */
u32 o1_card_creation_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + 78, mem_r16(state + 78) + 1);
    o1_animation_command(1, 7);
    o1_card_directory_reset();
    t1_card_states_reset();
    o1_empty_5548();
    return 0;
}

/* 800D58B0 */
u32 o1_card_events_close(void)
{
    
    GUEST_FRAME(frame, 24);
    psx_enter_critical_section();
    for (u32 i = 0; i < 7; ++i) psx_close_event(mem_r32(mem_r32(K_CARDS) + 4 + 4 * i));
    return psx_exit_critical_section();
}

/* 800D7600 */
u32 o1_account_exit_poll(void)
{
    
    GUEST_FRAME(frame, 24);
    if (!t1_cards_idle()) return 0;
    o1_card_events_close();
    const u32 state = mem_r32(K_STATE);
    mem_w32(state + 24, 0); mem_w8(state + 88, 1);
    return 1;
}
