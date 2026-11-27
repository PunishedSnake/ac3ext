/*
 * ports/o2_b/card_poll.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/card_poll.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_PILOTS (0x80112DF0u)

#define K_ENABLED (40)
#define K_INFO (44)
#define K_LOAD (48)
#define K_FILE (60)
#define K_NAMES (692)

#define K_TIMER (792)
#define K_PRESENT (840)
#define K_FORMATTED (842)

#define K_STAGE (844)
#define K_RESULT (846)
#define K_RETRIES (848)
#define K_PORT (852)

static u32 pilots(void)
{ return mem_r32(K_PILOTS); }

static void alternate(void)
{
    const u32 state = pilots();
    mem_w32(state + K_PORT, 1u - mem_r32(state + K_PORT));
}

static void note_retry(u32 port)
{
    const u32 state = pilots() + port;
    if (mem_r8(state + K_RETRIES) >= 17) mem_w8(state + K_PRESENT, 1);
    else {
        mem_w8(state + K_PRESENT, 0);
        const u32 current = pilots() + port;
        mem_w8(current + K_RETRIES, mem_r8(current + K_RETRIES) + 1);
    }
}

/* 800E4858 */
void o2_card_poll(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 port = mem_r32(pilots() + K_PORT);
    switch (mem_r8(pilots() + port + K_STAGE)) {
    case 0: alternate(); break;
    case 1:
        o2_card_events_software(); psx_card_info(port << 4);
        mem_w8(pilots() + port + K_STAGE, 2);
        mem_w32(pilots() + K_TIMER, 300);
        break;
    case 2: {
        const u32 result = o2_card_event_software(port, 3);
        mem_w8(pilots() + port + K_RESULT, result);
        const u32 state = pilots(), timer = mem_r32(state + K_TIMER);
        if (((s32)(timer)) < 0) mem_w8(state + port + K_STAGE, 1);
        else mem_w32(state + K_TIMER, timer - 1);
        break;
    }
    case 3: {
        const u32 state = pilots(), result = mem_r8(state + port + K_RESULT);
        mem_w16(state + K_INFO + 2 * port, result);
        if (result == 0) {
            if (mem_r8(state + port + K_PRESENT) == 1) {
                mem_w8(state + port + K_STAGE, mem_r32(state + K_ENABLED) != 0);
                alternate();
            } else {
                o2_card_events_hardware(); psx_card_clear(port << 4);
                mem_w8(pilots() + port + K_STAGE, 4);
            }
        } else if (result == 1 || result == 2) {
            note_retry(port);
            const u32 enabled = mem_r32(pilots() + K_ENABLED);
            mem_w8(pilots() + port + K_STAGE, result == 1 ? enabled == 1 : enabled != 0);
            alternate();
            if (result == 2) mem_w8(pilots() + port + K_FORMATTED, 0);
        } else if (result == 3) {
            mem_w16(state + K_INFO + 2 * port, 0);
            o2_card_events_hardware(); psx_card_clear(port << 4);
            mem_w8(pilots() + port + K_STAGE, 4);
            mem_w8(pilots() + port + K_PRESENT, 0);
            mem_w8(pilots() + port + K_RETRIES, 0);
        } else {
            mem_w8(pilots() + port + K_PRESENT, 1);
            mem_w8(pilots() + port + K_STAGE, 1);
            alternate();
        }
        break;
    }
    case 4:
        do {
            const u32 result = o2_card_event_hardware(port, 5);
            mem_w8(pilots() + port + K_RESULT, result);
        } while (mem_r8(pilots() + port + K_RESULT) == 255);
        break;
    case 5:
        mem_w16(pilots() + K_INFO + 2 * port, mem_r8(pilots() + port + K_RESULT));
        o2_card_events_software(); psx_card_load(port << 4);
        mem_w8(pilots() + port + K_STAGE, 6);
        break;
    case 6: {
        const u32 result = o2_card_event_software(port, 7);
        mem_w8(pilots() + port + K_RESULT, result);
        break;
    }
    case 7: {
        const u32 state = pilots(), result = mem_r8(state + port + K_RESULT);
        mem_w16(state + K_LOAD + 2 * port, result);
        mem_w8(state + port + K_PRESENT, 1);
        if (!result) mem_w8(pilots() + port + K_STAGE, 8);
        else if (result == 1 || result == 2) {
            note_retry(port);
            mem_w8(pilots() + port + K_STAGE, 1);
        } else if (result == 3) {
            mem_w8(pilots() + port + K_PRESENT, 1);
            mem_w8(pilots() + port + K_STAGE, 1);
            alternate();
        }
        break;
    }
    case 8: {
        const u32 handle = psx_file_open(pilots() + K_NAMES + 26 * port, 0x8001);
        mem_w32(pilots() + K_FILE, handle);
        if (handle != 0xFFFFFFFFu) mem_w8(pilots() + port + K_FORMATTED, 1);
        psx_file_close(mem_r32(pilots() + K_FILE));
        mem_w8(pilots() + port + K_STAGE, 1);
        mem_w8(pilots() + port + K_PRESENT, 1);
        alternate();
        break;
    }
    default: break;
    }
}
