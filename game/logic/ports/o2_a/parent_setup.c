/*
 * ports/o2_a/parent_setup.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/parent_setup.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DIALOG (0x80112DDCu)
#define K_MENU (0x80112DC4u)

#define K_SETUP_DELAY (624)
#define K_LOAD_STAGE (454)

void o2_dialog_metadata_tables(void)
{
    o2_hangar_effect2_exit();
    const u32 dialog = mem_r32(K_DIALOG);
    const u32 labelPointers[] = {0x8010A784u, 0x8010A794u, 0x8010A7A0u, 0x8010A7B0u};
    const u32 iconPointers[] = {0x8010A8F0u, 0x8010A9E0u, 0x8010AA80u, 0x8010AB50u};
    for (u32 i = 0; i < 4; ++i) mem_w32(dialog + 200 + 4 * i, labelPointers[i]);
    for (u32 i = 0; i < 3; ++i) mem_w32(dialog + 184 + 4 * i, iconPointers[i]);
    const u32 category = ((u32)(mem_r16s(dialog + 12)));
    mem_w32(dialog + 228, 0); mem_w32(dialog + 196, iconPointers[3]);
    if (((s32)(category)) < 4)
        o2_upload_tim(mem_r32(mem_r32(mem_r32(K_MENU) + 444) + 4 * category));
    o2_dialog_preset_full(); o2_dialog_preset_first();
    o2_dialog_preset_second(); o2_dialog_preset_third();
}

/* 800DE188 */
void o2_parent_dialog_setup(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 menu = mem_r32(K_MENU), delay = mem_r32(menu + K_SETUP_DELAY) + 1;
    mem_w32(menu + K_SETUP_DELAY, delay);
    if (((s32)(delay)) < 2) return;
    const u32 first = mem_r32(K_DIALOG);
    mem_w32(menu + K_SETUP_DELAY, 0); mem_w8(first, 0);
    const u32 next = mem_r32(K_DIALOG);
    mem_w16(first + 12, 0); mem_w8(next + 1, 0);
    for (size_t _i1 = 0; _i1 < 5; ++_i1) { const u32 field = ((const u32[]){4u, 5u, 6u, 2u, 28u})[_i1]; mem_w8(mem_r32(K_DIALOG) + field, 0); }
    const u32 target = mem_r32(K_DIALOG), flagsTarget = mem_r32(K_DIALOG);
    mem_w32(target + 320, 0); mem_w32(target + 16, 0); mem_w8(flagsTarget + 29, 0);
    for (u32 field = 30; field < 36; ++field) mem_w8(mem_r32(K_DIALOG) + field, 0);
    o2_dialog_metadata_tables();
    const u32 activeMenu = mem_r32(K_MENU);
    mem_w8(activeMenu + 125, 1);
    const u32 stageMenu = mem_r32(K_MENU), loader = mem_r32(0x800BCE50u);
    mem_w32(activeMenu + 80, 0); mem_w16(stageMenu + K_LOAD_STAGE, 0);
    const u32 entries = ld_relocate_dir(mem_r32(loader + 96));
    mem_w32(mem_r32(K_MENU) + 28, entries);
    o2_set_scripts(ld_relocate_dir(mem_r32(entries + 4)), 2);
    const u32 loadedMenu = mem_r32(K_MENU), directory = mem_r32(loadedMenu + 28);
    const u32 directoryAgain = mem_r32(loadedMenu + 28);
    mem_w32(loadedMenu + 152, mem_r32(directory + 8));
    mem_w32(loadedMenu + 160, mem_r32(directoryAgain + 16));
    mem_w32(loadedMenu + 164, mem_r32(directoryAgain + 20));
    mem_w32(loadedMenu + 168, mem_r32(directoryAgain + 24));
}

/* 800DE540 */
void o2_parent_dialog_resume(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 stage = ((u32)(mem_r16s(mem_r32(K_MENU) + K_LOAD_STAGE)));
    call_guest(mem_r32(0x8010984Cu + 4 * stage), 0, 0);
    if (mem_r16s(mem_r32(K_MENU) + K_LOAD_STAGE) != 3) return;
    mem_w8(mem_r32(K_DIALOG), 9); mem_w8(mem_r32(K_DIALOG) + 1, 0);
    const u32 first = mem_r32(K_DIALOG);
    mem_w8(first + 4, 0);
    const u32 second = mem_r32(K_DIALOG);
    mem_w16(first + 12, 0); mem_w8(second + 5, 0);
    for (size_t _i2 = 0; _i2 < 3; ++_i2) { const u32 field = ((const u32[]){6u, 2u, 28u})[_i2]; mem_w8(mem_r32(K_DIALOG) + field, 0); }
    const u32 target = mem_r32(K_DIALOG), flagsTarget = mem_r32(K_DIALOG);
    mem_w32(target + 16, 0); mem_w8(flagsTarget + 29, 0);
    for (u32 field = 30; field < 36; ++field) mem_w8(mem_r32(K_DIALOG) + field, 0);
    o2_dialog_metadata_tables();
    const u32 menu = mem_r32(K_MENU);
    mem_w32(menu + 80, 0); mem_w8(menu + 125, 1);
}

/* 800CDD84 */
void o2_frontend_diagnostics(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 menu = mem_r32(K_MENU);
    mem_w16(menu + 438, mem_r16(menu + 436));
    mem_w16(mem_r32(K_MENU) + 436, psx_vsync(1));
    o2_text_font(1); o2_text_semi(2); o2_text_fold(1, 1, 1);
    o2_text_frame_mode(1); o2_text_at(10, 10); o2_text_rgb(128, 128, 128);
    u32 percentage(u32 ticks) { return ((u32)(((s32)(ticks * 100u)) / 240)); }
    u32 state = mem_r32(G_SCENE), ticks = mem_r32(state + 72);
    o2_text_printf(0x800CBFECu, percentage(ticks), ticks, 0);
    state = mem_r32(G_SCENE); ticks = mem_r32(state + 76);
    o2_text_printf(0x800CBFFCu, percentage(ticks), ticks, 0);
    state = mem_r32(G_SCENE);
    const u32 start = mem_r32(state + 24), end = mem_r32(state + 28);
    o2_text_printf(0x800CC00Cu, start, end, end - start);
    ticks = mem_r32(mem_r32(K_MENU) + 440);
    o2_text_printf(0x800CC028u, percentage(ticks), ticks, 0);
    o2_text_printf(0x800CC038u, ((u32)(mem_r16s(mem_r32(K_MENU) + 438))), 0, 0);
    const u32 now = psx_vsync(1), currentMenu = mem_r32(K_MENU);
    mem_w16(currentMenu + 436, now - mem_r16(currentMenu + 436));
}
