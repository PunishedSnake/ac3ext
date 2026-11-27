/*
 * ports/exe_b/small.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_b/small.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_ZONE_TIMERS (0x800BCFFCu)

#define K_ZONE (0x800BD008u)

#define K_SCRIPTS_RUN (0x800BD004u)

#define K_PROMPT (0x800BCFD8u)

#define K_HOLD (0x800BCFD4u)

#define K_HOLD_COUNTER (0x800BCFD0u)

#define K_SUBTITLE (0x800C7170u)

#define K_RADIO_SCRIPT (0x800BD030u)

#define K_RADIO_STREAM_DONE (0x800BD01Cu)

#define K_MOVIE (0x800BD048u)

#define K_SAVED_VIEW (0x800BCF58u)

#define K_HEAP_MARK (0x800BCF5Cu)

#define K_SUBTITLE_LOAD (0x800BCD8Cu)

/* 80038AD4 */
void ground_units_init_all(void)
{
    
    GUEST_FRAME(f, 0x18);
    ground_units_setup();
}

/* 80038C28 */
void intro_setup(void)
{
    
    GUEST_FRAME(f, 24);
    mission_timer_setup();
    air_phase_units();
    ground_phase_units();
    alert_channels_init();
    const u32 sc = mem_r32(G_SCENE);
    mem_w32(sc, mem_r32(sc) | 0x10000000u);
}

/* 80038C78 */
void phase16_setup(void)
{
    
    GUEST_FRAME(f, 32);
    const u32 sc = mem_r32(G_SCENE);
    mem_w32(sc, mem_r32(sc) | 0x10000000u);
    weapons_reset();
    mem_w32(K_HEAP_MARK, mem_peek(0));
    const u32 buf = mem_alloc(2444);
    mem_w32(K_SAVED_VIEW, buf);
    word_copy(buf, mem_r32(mem_r32(G_WORLD) + 40), 99);
    for (u32 i = 0; i < 64; ++i) word_copy(mem_r32(K_SAVED_VIEW) + 396 + 32 * i, slot(i), 8);
}

/* 80041640 */
void radio_hold_reset(void)
{
    
    mem_w8(K_HOLD, 0);
    mem_w32(K_HOLD_COUNTER, 0);
    mem_w16(K_HOLD + 2, 0);
}

/* 80041900 */
u32 subtitle_reset(void)
{
    
    mem_w8(K_SUBTITLE + 3, 0xFF);
    mem_w8(K_SUBTITLE + 4, 0xFF);
    mem_w8(K_SUBTITLE + 2, 0);
    mem_w16(K_SUBTITLE, 0);
    return 0x800C0000u;
}

/* 800428EC */
void prompt_reset(void)
{
    
    mem_w8(K_PROMPT, 0);
}

/* 80053B5C */
u32 zone_timers_reset(void)
{
    
    mem_w16(K_ZONE_TIMERS + 4, 0x4000);
    mem_w16(K_ZONE_TIMERS + 2, 0x4000);
    mem_w16(K_ZONE_TIMERS, 0x4000);
    mem_w16(K_ZONE, 0);
    return 0x4000;
}

/* 80053B78 */
u32 run_script_328(void)
{
    
    GUEST_FRAME(f, 24);
    return msn_vm_exec(mem_r32(mem_r32(G_MISSION_DATA) + 328));
}

/* 80053BA0 */
void scripts_run_reset(void)
{
    
    mem_w32(K_SCRIPTS_RUN, 0);
}

/* 800566F0 */
void radio_script_alloc(void)
{
    
    GUEST_FRAME(f, 0x18);
    mem_w32(K_RADIO_SCRIPT, mem_alloc(16));
    radio_play_script(0);
}

/* 80056A44 */
u32 radio_stream_ended(void)
{
    
    mem_w32(K_RADIO_STREAM_DONE, 1);
    return 1;
}

/* 80056AC8 */
u32 gmv_page_rect(u32 out)
{
    
    const u32 c = mem_r32(K_MOVIE);
    const u32 page = c + (mem_r8(c + 2) ? 0u : 8u);
    mem_w16(out, mem_r16(page + 0x18));
    mem_w16(out + 2, mem_r16(page + 0x1A));
    mem_w16(out + 4, mem_r16(c + 0x1C));
    mem_w16(out + 6, mem_r16(c + 0x1E));
    return 1;
}

/* 80056C9C */
u32 gmv_stream_ended(void)
{
    
    mem_w8(mem_r32(K_MOVIE) + 4, 1);
    return 1;
}

/* 80057CC4 */
u32 gmv_subtitles_loaded(void)
{
    
    const u32 p = mem_r32(K_SUBTITLE_LOAD);
    mem_w32(p + 8, 0);
    return p;
}
