/*
 * ports/exe_a/alerts.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_a/alerts.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_SOUND_QUEUE (0x800C6570u)

#define K_QUEUE_HEAD (0x800BCE98u)

/* 800295CC */
void hud_alert_k3(void)
{
    
    GUEST_FRAME(f, 24);
    hud_alert(20, 3, 230);
}

/* 80029604 */
void hud_alert_k15(void)
{
    
    GUEST_FRAME(f, 24);
    hud_alert(30, 15, 250);
}

/* 8002963C */
void hud_alert_k60(void)
{
    
    GUEST_FRAME(f, 24);
    hud_alert(250, 60, 255);
}

/* 80029674 */
void hud_alert_burning(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 p = hud_alert_take(160);
    if (!p) return;
    mem_w8(p, 1);
    mem_w8(p + 2, ((u32)((lib_rand() & 0x3F) + 65)));
}

/* 800296B8 */
void hud_alert_k9(void)
{
    
    GUEST_FRAME(f, 24);
    hud_alert(180, 9, 255);
}

/* 8002F140 */
void snd_delayed_reset(void)
{
    
    GUEST_FRAME(f, 24);
    for (u32 k = 0; k < 8; ++k) snd_delayed_clear(k);
}

/* 8002F254 */
void sound_queue_reset(void)
{
    
    mem_w8(K_QUEUE_HEAD, 0);
    mem_w8(K_QUEUE_HEAD + 1, 0);
    for (u32 k = 0; k < 32; ++k) {
        const u32 p = K_SOUND_QUEUE + 4 * k;
        mem_w8(p, 255);
        mem_w8(p + 1, 255);
        mem_w16(p + 2, 0xFFFF);
    }
}
