/*
 * ports/o2_c/hangar_edges.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/hangar_edges.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MENU (0x80112DC4u)
#define K_HANGAR (0x80112DA8u)

#define K_SELECTION (0x80112E30u)
#define K_FRONT_STATE (0x80112DDCu)

#define K_DISPLAY (0x800BCE48u)
#define K_RECORDS (0x800BCE50u)

#define K_FADE_TICKS (0x80112BF4u)
#define K_MODEL_TABLE (0x80112C08u)

#define K_GPU_ADDRESS (0x00FFFFFFu)
#define K_GPU_TAG (0xFF000000u)

/* 800FF100 */
u32 o2_hangar_ot_link(u32 ot)
{
    
    GUEST_FRAME(frame, 32);
    const u32 hangar = mem_r32(K_HANGAR);
    const u32 table = mem_r32(hangar + 4 * mem_r32(mem_r32(G_SCENE) + 4));
    mem_w32(hangar + 8, table);
    gpu_clear_otag_r(table, 256);
    const u32 active = mem_r32(mem_r32(K_HANGAR) + 8);
    mem_w32(active, (mem_r32(active) & K_GPU_TAG) | (mem_r32(ot) & K_GPU_ADDRESS));
    const u32 tail = (active + 255 * 4) & K_GPU_ADDRESS;
    mem_w32(ot, (mem_r32(ot) & K_GPU_TAG) | tail);
    return tail;
}

/* 800FF2F0 */
u32 o2_hangar_depart(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 hangar = mem_r32(K_HANGAR);
    mem_w32(hangar + 0x14, 3);
    mem_w32(hangar + 0x20, 0);
    sound_play(99);
    u32 result = 0;
    for (u32 voice = 0; voice < 5; ++voice)
        result = voice_release(mem_r32(mem_r32(K_MENU) + 0x130 + 4 * voice));
    return result;
}

/* 80107200 */
u32 o2_front_fade_wait(void)
{
    
    if (mem_r32(mem_r32(K_HANGAR) + 0x14)) return 0x80110000u;
    const u32 state = mem_r32(K_FRONT_STATE);
    mem_w8(state + 1, mem_r8(state + 1) + 1);
    const u32 ticks = mem_r8(mem_r32(K_DISPLAY) + 0x10) < 143 ? 1u : 32u;
    mem_w32(K_FADE_TICKS, ticks);
    return ticks;
}

/* 80107270 */
u32 o2_front_fade_tick(void)
{
    
    const u32 remaining = mem_r32(K_FADE_TICKS) - 1;
    mem_w32(K_FADE_TICKS, remaining);
    if (remaining == 0) {
        const u32 state = mem_r32(K_FRONT_STATE);
        mem_w8(state + 1, mem_r8(state + 1) + 1);
    }
    const s32 channels[] = {143, 135, 83};
    for (u32 channel = 0; channel < 3; ++channel) {
        const s32 ticks = mem_r32s(K_FADE_TICKS);
        mem_w8(mem_r32(K_DISPLAY) + 0x10 + channel, wrap_mul(ticks, channels[channel]) / 32);
    }
    const u32 display = mem_r32(K_DISPLAY), flags = mem_r32(display) | 8u;
    mem_w32(display, flags);
    return flags;
}

/* 80108298 */
u32 o2_selector_model_request(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 entry = K_MODEL_TABLE + 8 * mem_r8(mem_r32(K_SELECTION) + 0x4000);
    const u32 record = mem_r32(K_RECORDS) + 0x60;
    mem_w32(record, ((u32)(mem_r16s(entry))));
    const u32 destination = mem_alloc(records_size(record, 1));
    mem_w32(mem_r32(G_SCENE) + 0x44, 1);
    request_records(mem_r32(K_RECORDS) + 0x60, 1, destination, 0x8009B904u);
    const u32 selection = mem_r32(K_SELECTION);
    mem_w8(selection + 0x4001, 1);
    return selection;
}
