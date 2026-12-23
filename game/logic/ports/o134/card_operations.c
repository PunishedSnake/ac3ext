/*
 * ports/o134/card_operations.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/card_operations.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_CARDS (0x800DDA48u)
#define K_STATE (0x800DD9D0u)

#define K_SOFTWARE_CARD (0xF4000001u)
#define K_HARDWARE_CARD (0xF0000011u)

#define K_EVENT_NO_INTERRUPT (0x2000)

/* 800D5EC4 */
u32 o1_card_file_create(u32 slot)
{
    
    GUEST_FRAME(frame, 32);
    if (!t1_cards_idle()) return 0;
    const u32 kCreateOneBlock = 0x00020200u;
    const u32 file = psx_file_open(mem_r32(K_CARDS) + 692 + 26 * slot, kCreateOneBlock);
    mem_w32(mem_r32(K_CARDS) + 60, file);
    psx_file_close(file);
    t1_card_flags_reset();
    return file == 0xFFFFFFFFu ? 0xFFFFFFFFu : 1;
}

/* 800D5E74 */
u32 o1_card_format(u32 slot)
{
    
    GUEST_FRAME(frame, 24);
    if (!t1_cards_idle()) return 0;
    const u32 result = card_format(0x800AD808u, slot << 4);
    t1_card_flags_reset();
    return result == 1 ? 1 : 0xFFFFFFFFu;
}

/* 800D061C */
u32 o1_account_card_format_poll(void)
{
    
    GUEST_FRAME(frame, 24);
    if (o1_card_format(mem_r8(mem_r32(K_STATE) + 90)) == 0) return 0;
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + 76, 14); mem_w16(state + 78, 3);
    return state;
}
