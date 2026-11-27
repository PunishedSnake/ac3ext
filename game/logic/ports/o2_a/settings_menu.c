/*
 * ports/o2_a/settings_menu.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/settings_menu.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_SCREENS (0x80112DC0u)
#define K_DIALOG (0x80112DDCu)

#define K_HELD (296)
#define K_PRESSED (300)
#define K_REPEAT (304)

static u32 flags(void)
{ return mem_r32(mem_r32(K_SCREENS) + 92); }

void o2_settings_flags(u32 settings, bool showDirection)
{
    const u32 row = mem_r8(settings + 3);
    if (row < 3) mem_w8(flags() + 50, mem_r8(settings + row) + (row == 0 ? 0 : row == 1 ? 2 : 5));
    u32 direction = 0;
    if (showDirection) {
        const u32 held = mem_r32(mem_r32(G_SCENE) + K_HELD);
        direction = (held & 1) ? 1 : (held & 2) ? 2 : 0;
    }
    mem_w8(flags() + 51, direction);
    for (u32 i = 0; i < 4; ++i) mem_w8(flags() + 52 + i, mem_r8(settings + i));
}

/* 800DBAEC */
u32 o2_settings_menu_begin(u32 settings)
{
    
    GUEST_FRAME(frame, 24);
    mem_w8(settings, mem_r8(mem_r32(G_SCENE) + 924) == 1 ? 0 : 1);
    const u32 controlFlags = mem_r32(mem_r32(G_SCENE) + 288);
    mem_w8(settings + 1, (controlFlags & 1) ? ((controlFlags & 2) ? 0 : 1) : 2);
    const u32 last = mem_r8(mem_r32(G_SCENE) + 2394);
    if (last <= 1) mem_w8(settings + 2, last);
    mem_w8(settings + 3, 0);
    o2_entry_reset(2, 16); o2_group_set(2, 0x10000);
    o2_settings_flags(settings, false);
    return 1;
}

/* 800DBC94 */
u32 o2_settings_menu_input(u32 settings)
{
    
    GUEST_FRAME(frame, 32);
    const u32 repeat = mem_r32(mem_r32(G_SCENE) + K_REPEAT);
    if (repeat & 15) {
        sound_play(61);
        if (repeat & 2) mem_w8(settings + 3, (mem_r8(settings + 3) + 1) % 3);
        if (repeat & 1) mem_w8(settings + 3, (mem_r8(settings + 3) + 2) % 3);
        if (repeat & 12) {
            switch (mem_r8(settings + 3)) {
            case 0: mem_w8(settings, mem_r8(settings) ^ 1); break;
            case 1: mem_w8(settings + 1, (mem_r8(settings + 1) + ((repeat & 8) ? 1 : 2)) % 3); break;
            case 2: mem_w8(settings + 2, mem_r8(settings + 2) == 0 ? 1 : 0); break;
            default: break;
            }
        }
    }
    u32 scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + K_PRESSED) & 16) && !(mem_r32(scene + K_HELD) & 0x2F)) {
        sound_play(60); return 1;
    }
    scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + K_PRESSED) & 32) && !(mem_r32(scene + K_HELD) & 0x5F)) {
        sound_play(59); mem_w32(mem_r32(G_SCENE) + K_PRESSED, 0); return 2;
    }
    o2_settings_flags(settings, true);
    return 0;
}

/* 800DC0A0 */
void o2_settings_dialog_tick(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 dialog = mem_r32(K_DIALOG), settings = dialog + 314;
    const u32 result = call_guest(mem_r32(0x8010ACACu + 4 * mem_r32(dialog + 320)), settings, 0);
    if (result == 1) {
        const u32 current = mem_r32(K_DIALOG);
        mem_w32(current + 320, mem_r32(current + 320) + 1);
    } else if (result == 2) {
        const u32 current = mem_r32(K_DIALOG);
        mem_w8(current + 1, 1); mem_w32(current + 320, 0);
        o2_fade_set(1, 1, 0, 30); o2_group_set(2, 0x1000);
    }
}
