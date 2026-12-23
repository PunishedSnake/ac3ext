/*
 * ports/o134/card_helpers.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/card_helpers.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_CARDS (0x800DDA48u)
#define K_SCREENS (0x800DD9DCu)

#define K_RESOURCE_BUFFERS (0x800DDA18u)
#define K_RESOURCE_TOP (0x800DDA20u)

#define K_RESOURCE_BASE (0x800DDA28u)
#define K_RESOURCE_USED (0x800DDA2Cu)

#define K_SAVE_SLOTS (748)
#define K_LOADED_SAVE (760)
#define K_CARD_PROFILES (764)
#define K_ACCOUNT (788)

/* 800D5CA0 */
u32 o1_save_flags(void)
{
    
    return ((u32)(mem_r16s(mem_r32(mem_r32(K_CARDS) + K_LOADED_SAVE) + 22)));
}

/* 800DA504 */
u32 o1_flow_clear(void)
{
    
    const u32 flow = mem_r32(0x800DD910u); mem_w32(flow + 4, 0); mem_w32(flow, 0); return 1;
}

/* 800DA694 */
u32 o1_drive_ready(void)
{
    
    GUEST_FRAME(frame, 24);
    return kcd_drive_state() == 3;
}

/* 800D5CC0 */
u32 o1_save_route(u32 slot)
{
    
    const u32 save = mem_r32(mem_r32(K_CARDS) + K_SAVE_SLOTS + 4 * slot);
    return mem_r32(0x800DD800u + 4 * mem_r8(save + 1124));
}

/* 800D59C0 */
u32 o1_save_flag_test(u32 slot, u32 bit)
{
    
    const u32 cards = mem_r32(K_CARDS), save = mem_r32(cards + (slot == 0xFFFFFFFFu ? K_LOADED_SAVE : K_SAVE_SLOTS + 4 * slot));
    return (((u32)(mem_r16s(save + 22))) >> (bit & 31u)) & 1;
}

/* 800D5C2C */
u32 o1_card_profile_type(u32 slot)
{
    
    const u32 profile = mem_r32(mem_r32(K_CARDS) + K_CARD_PROFILES + 4 * (slot & 255));
    const u32 type = mem_r8(0x800DD7B0u + mem_r8(profile + 275));
    return mem_r32(0x800DD798u + 4 * type);
}

/* 800D47B8 */
u32 o1_save_slot_load(u32 slot)
{
    
    const u32 cards = mem_r32(K_CARDS), source = mem_r32(cards + K_SAVE_SLOTS + 4 * slot), save = mem_r32(cards + K_LOADED_SAVE);
    for (u32 offset = 0; offset < 1152; offset += 16) {
        const u32 a = mem_r32(source + offset), b = mem_r32(source + offset + 4);
        const u32 c = mem_r32(source + offset + 8), d = mem_r32(source + offset + 12);
        mem_w32(save + offset, a); mem_w32(save + offset + 4, b);
        mem_w32(save + offset + 8, c); mem_w32(save + offset + 12, d);
    }
    return save + 1152;
}
