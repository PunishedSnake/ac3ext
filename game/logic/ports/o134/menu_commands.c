/*
 * ports/o134/menu_commands.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/menu_commands.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_SCREENS (0x800DD9DCu)
#define K_CARDS (0x800DDA48u)

#define K_STATE (0x800DD9D0u)
#define K_PRIMS (0x800DDA58u)

#define K_ANIMATION_FLAGS (76)
#define K_TEXT_ITEMS (32)

#define K_FADE_STATES (72)
#define K_FADE_STEPS (68)
#define K_FADE_VALUES (64)

/* 800DA9A8 */
u32 o1_animation_command(u32 index, u32 value)
{
    
    if (index >= 64) return 0x800E0000u;
    const u32 entry = mem_r32(mem_r32(K_SCREENS) + K_ANIMATION_FLAGS) + index;
    mem_w8(entry, value);
    return entry;
}

/* 800D5A38 */
u32 o1_card_operation_bit(u32 bit)
{
    
    if (bit >= 3) return 0xFFFFFFFFu;
    return (mem_r8(mem_r32(mem_r32(K_CARDS) + 744) + 8) >> bit) & 1;
}

/* 800DAC98 */
u32 o1_clip_fade_done(void)
{
    
    const u32 screens = mem_r32(K_SCREENS), clip = mem_r32(screens + 44);
    const u32 index = ((u32)(mem_r16s(clip + 12)));
    return mem_r16s(mem_r32(screens + K_FADE_STATES) + 2 * index) == 2;
}

/* 800CFD28 */
u32 o1_title_animation_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + 78, mem_r16(state + 78) + 1);
    return o1_animation_command(1, 26);
}

/* 800D4158 */
u32 o1_save_name_to_scene(void)
{
    
    GUEST_FRAME(frame, 24);
    return libc_strcpy(mem_r32(G_SCENE) + 2376, mem_r32(mem_r32(K_CARDS) + 760) + 8);
}

/* 800DA49C */
u32 o1_animation_history_push(u32 command)
{
    
    GUEST_FRAME(frame, 24);
    const u32 history = mem_r32(0x800DDA68u);
    for (u32 count = 8; count != 0; --count)
        mem_w8(history + count, mem_r8(history + count - 1));
    mem_w8(history, command);
    return o1_menu_delay();
}

/* 800D2954 */
u32 o1_account_command_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + 78, mem_r16(state + 78) + 1);
    o1_animation_command(1, 12);
    return o1_animation_history_push(12);
}

/* 800CD930 */
u32 o1_resource_allocate(u32 size)
{
    
    const u32 aligned = ((size + 3) >> 2) << 2, block = mem_r32(0x800DDA20u);
    mem_w32(0x800DDA24u, block);
    const u32 used = mem_r32(0x800DDA2Cu);
    mem_w32(0x800DDA20u, block + aligned);
    mem_w32(0x800DDA2Cu, used + aligned);
    return block;
}

/* 800D5A70 */
u32 o1_card_account_type(u32 slot)
{
    
    const u32 profile = mem_r32(mem_r32(K_CARDS) + 764 + 4 * (slot & 255));
    return mem_r32(0x800DD7F0u + 4 * mem_r8(profile + 274));
}

/* 800D5BF4 */
u32 o1_card_secondary_type(u32 slot)
{
    
    const u32 profile = mem_r32(mem_r32(K_CARDS) + 764 + 4 * (slot & 255));
    return mem_r32(0x800DD6A4u + 4 * mem_r8(profile + 275));
}

/* 800CE24C */
u32 o1_title_selection_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_STATE), scene = mem_r32(G_SCENE);
    mem_w32(state + 224, 0);
    mem_w16(state + 14, mem_r16(state + 14) + 1);
    return o1_flow_auxiliary(((u32)(mem_r16s(scene + 908))));
}

/* 800DA6B8 */
u32 o1_drive_transition(void)
{
    
    GUEST_FRAME(frame, 24);
    if (kcd_drive_state() != 1) return 0;
    const u32 flow = mem_r32(0x800DD910u);
    mem_w32(flow, 1); mem_w32(flow + 4, 1);
    return 4;
}

/* 800CFC38 */
u32 o1_title_attract_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    o1_animation_command(2, 2); o1_animation_command(1, 23);
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + 78, mem_r16(state + 78) + 1);
    o1_animation_history_push(22);
    return o1_animation_command(4, 22);
}

/* 800D5970 */
u32 o1_save_name_address(u32 slot)
{
    
    if (slot == 0) return mem_r32(mem_r32(K_CARDS) + 760) + 8;
    if (((s32)(slot)) < 4) return mem_r32(mem_r32(K_CARDS) + 748 + 4 * (slot - 1)) + 8;
    return 0x800CC504u;
}

/* 800D7C88 */
u32 o1_text_style(u32 style)
{
    
    const bool enabled = ((s16)(style)) != -1;
    mem_w8(mem_r32(K_PRIMS) + 64, enabled);
    const u32 prims = mem_r32(K_PRIMS);
    mem_w8(prims + 65, enabled ? style : 0);
    return prims;
}

/* 800D12A4 */
u32 o1_account_selection_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_STATE);
    mem_w16(state + 78, mem_r16(state + 78) + 1);
    o1_animation_command(1, 39); o1_animation_command(4, 24);
    const u32 clock = t1_clock();
    mem_w32(mem_r32(G_SCENE) + 2408, clock);
    return o1_save_name_to_scene();
}

/* 800DA838 */
u32 o1_fade_set(u32 index, u32 state, u32 value, u32 step)
{
    
    if (index >= 16) return 0;
    const u32 screens = mem_r32(K_SCREENS), offset = 2 * index;
    u32 entry = mem_r32(screens + K_FADE_STATES) + offset;
    mem_w16(entry, state);
    if (((s32)(step)) >= 0) {
        entry = mem_r32(screens + K_FADE_STEPS) + offset;
        mem_w16(entry, step);
    }
    if (((s32)(value)) >= 0) {
        entry = mem_r32(mem_r32(K_SCREENS) + K_FADE_VALUES) + offset;
        mem_w16(entry, value);
    }
    return entry;
}

/* 800DA714 */
u32 o1_text_item_set(u32 index, u32 state, u32 x, u32 y, u32 extra)
{
    
    if (index >= 32) return 0x800E0000u;
    const u32 screens = mem_r32(K_SCREENS), offset = 12 * index;
    mem_w16(mem_r32(screens + K_TEXT_ITEMS) + offset + 10, state);
    mem_w16(mem_r32(screens + K_TEXT_ITEMS) + offset + 4, x);
    mem_w16(mem_r32(screens + K_TEXT_ITEMS) + offset + 6, y);
    const u32 records = mem_r32(screens + K_TEXT_ITEMS);
    mem_w16(records + offset + 8, extra);
    return records;
}

/* 800DA77C */
u32 o1_text_item_enable(u32 index)
{
    
    GUEST_FRAME(frame, 32);
    mem_w32(FRAME_AT(frame, 16), 0);
    return o1_text_item_set(index, 1, 0, 0, 0);
}

/* 800D3A8C */
u32 o1_account_drive_transition(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 drive = kcd_drive_state();
    if (drive != 1) return drive;
    o1_animation_command(1, 73); o1_animation_history_push(38);
    const u32 state = mem_r32(K_STATE), timer = mem_r16(state + 78) - 2;
    mem_w32(state + 212, 31); mem_w16(state + 78, timer);
    return timer;
}
