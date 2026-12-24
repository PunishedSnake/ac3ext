/*
 * ports/o2_a/dialog_entry.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/dialog_entry.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MENU (0x80112DC4u)
#define K_DIALOG (0x80112DDCu)

#define K_PRESSED_BUTTONS (300)
#define K_HELD_BUTTONS (296)
#define K_ENTRY_MODE (2399)

/* 800D240C */
void o2_dialog_page_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_upload_pack(mem_r32(mem_r32(K_MENU) + 152));
    o2_group_set(0, 3);
    if (mem_r8(mem_r32(K_DIALOG) + 5) == 0) {
        o2_group_set(2, 1); mem_w8(mem_r32(K_DIALOG) + 1, 1);
    } else {
        o2_group_set(2, 2); mem_w8(mem_r32(K_DIALOG) + 1, 4);
    }
    o2_fade_set(1, 1, 0, 40); o2_fade_set(2, 1, 0, 40);
    o2_flag(1, 4); o2_flag(5, mem_r8(mem_r32(K_DIALOG) + 4)); o2_flag(62, 1);
}

/* 800DA4F4 */
void o2_options_dialog_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_upload_pack(mem_r32(mem_r32(K_MENU) + 160));
    mem_w8(mem_r32(K_DIALOG) + 1, 1);
    o2_entry_reset(2, 12);
    o2_group_set(0, 1); o2_group_set(2, 0x1000);
    mem_w8(mem_r32(K_DIALOG) + 256, 0);
    mem_w8(mem_r32(K_DIALOG) + 257, mem_r8(mem_r32(G_SCENE) + 922) & 1);
    mem_w8(mem_r32(K_DIALOG) + 258, mem_r8(mem_r32(G_SCENE) + 920));
    mem_w8(mem_r32(K_DIALOG) + 259, mem_r8(mem_r32(G_SCENE) + 921));
    mem_w8(mem_r32(K_DIALOG) + 3, 0);
    o2_flag(5, mem_r8(mem_r32(K_DIALOG) + 6)); o2_flag(6, 0);
    o2_fade_set(1, 1, 0, 30);
    o2_voice_script(0x8010AC60u);
}

/* 800DE078 */
void o2_dialog_launch_input(void)
{
    
    GUEST_FRAME(frame, 24);
    if (g_settings_menu) { o2x_movie_page(); return; }      /* (movie_page.c: with titles and a choice) */
    u32 scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + K_PRESSED_BUTTONS) & 16) && !(mem_r32(scene + K_HELD_BUTTONS) & 0x2F)) {
        mem_w32(mem_r32(K_MENU) + 284, 1);
        mem_w8(scene + K_ENTRY_MODE, 1);
        mem_w8(mem_r32(G_SCENE) + 936, mem_r8(0x8010A3A8u));
    }
    scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + K_PRESSED_BUTTONS) & 32) && !(mem_r32(scene + K_HELD_BUTTONS) & 0x5F)) {
        o2_entry_enter(0, 1);
        mem_w8(mem_r32(K_DIALOG), 0); mem_w8(mem_r32(K_DIALOG) + 1, 0);
        const u32 menu = mem_r32(K_MENU);
        mem_w16(menu + 132, 0); mem_w16(menu + 134, 0);
        mem_w8(mem_r32(G_SCENE) + K_ENTRY_MODE, 0);
        heap_set(mem_r32(mem_r32(K_MENU) + 40));
        mem_w32(mem_r32(G_SCENE) + K_PRESSED_BUTTONS, 0);
    }
    mem_w32(mem_r32(G_WORLD) + 4, 0);
}
