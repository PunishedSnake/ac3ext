/*
 * ports/o134/profile_text.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/profile_text.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_CARDS (0x800DDA48u)
#define K_STATE (0x800DD9D0u)

#define K_DIFFICULTY (0x800DD5F0u)
#define K_TIME_TEXT (0x800DDA38u)

/* 800D5AC8 */
u32 o1_profile_time_text(u32 rank)
{
    
    GUEST_FRAME(frame, 32);
    const u32 profile = mem_r32(mem_r32(K_CARDS) + 764 + 4 * (rank & 255u));
    s32 ticks = mem_r32s(profile + 276);
    if (ticks > 0x066FF2FF) ticks = 0x066FF2FF;
    if (ticks < 0) ticks = 0;
    const u32 seconds = ((u32)(ticks)) / 30;
    const u32 minutes = seconds / 60, hours = minutes / 60;
    mem_w32(FRAME_AT(frame, 16), seconds % 60);
    libc_sprintf(K_TIME_TEXT, 0x800CC52Cu, (const u32[]){hours, minutes % 60, seconds % 60}, 3);
    for (u32 i = 0; i < 12; ++i)
        if (mem_r8(K_TIME_TEXT + i) == ' ') mem_w8(K_TIME_TEXT + i, '0');
    return K_TIME_TEXT;
}

/* 800D2C84 */
u32 o1_profile_details(u32 pilot, u32 rank)
{
    
    GUEST_FRAME(frame, 32);
    t1_prim_mode(4); o1_text_style(2); o1_text_fold_set(1, 10, 20);
    o1_text_fold_position(t1_fade_value(15)); o1_text_rgb_set(128, 128, 128);
    o1_text_origin_set(64, 50); t1_printf(o1_save_name_address(0), 0, 0, 0);
    t1_prim_mode(3);
    rank &= 255u;
    if (rank == 6 || rank == 7) {
        o1_text_origin_set(140, 327); t1_printf(rank == 6 ? 0x800CC038u : 0x800CC044u, 0, 0, 0);
    } else {
        pilot &= 255u;
        if (o1_save_flag_test(pilot, rank)) {
            o1_text_origin_set(106, 280); t1_printf(o1_card_secondary_type(rank), 0, 0, 0);
            o1_text_origin_set(106, 320); t1_printf(0x800CC050u, 0, 0, 0);
            o1_text_origin_set(150, 320); t1_printf(o1_card_account_type(rank), 0, 0, 0);
            o1_text_origin_set(106, 340); t1_printf(0x800CC058u, 0, 0, 0);
            o1_text_origin_set(150, 340); t1_printf(o1_profile_time_text(rank), 0, 0, 0);
            o1_text_origin_set(106, 360); t1_printf(0x800CC060u, 0, 0, 0);
            o1_text_origin_set(150, 360); t1_printf(o1_card_profile_type(rank), 0, 0, 0);
            o1_text_origin_set(106, 380); t1_printf(0x800CC068u, 0, 0, 0);
            o1_text_origin_set(150, 380); t1_printf(o1_save_route(pilot), 0, 0, 0);
        } else {
            o1_text_origin_set(140, 327); t1_printf(0x800CC070u, 0, 0, 0);
        }
    }
    return 0;
}

/* 800D3584 */
u32 o1_new_pilot_difficulty(void)
{
    
    GUEST_FRAME(frame, 40);
    const s32 cardStatus = t1_card_status(mem_r8(mem_r32(K_STATE) + 90));
    t1_prim_mode(4); o1_text_rgb_set(128, 128, 128); o1_text_style(2);
    for (u32 i = 0; i < 3; ++i) {
        o1_text_origin_set(106, 166 + 52 * i); t1_printf(0x800CC078u + 8 * i, 0, 0, 0);
    }
    if (mem_r32(mem_r32(G_SCENE) + 304) & 2u) {
        mem_w16(K_DIFFICULTY, mem_r16s(K_DIFFICULTY) < 2 ? mem_r16(K_DIFFICULTY) + 1u : 0u); sound_play(61);
    }
    if (mem_r32(mem_r32(G_SCENE) + 304) & 1u) {
        mem_w16(K_DIFFICULTY, mem_r16s(K_DIFFICULTY) > 0 ? mem_r16(K_DIFFICULTY) - 1u : 2u); sound_play(61);
    }
    const u32 buttons = mem_r32(mem_r32(G_SCENE) + 300);
    if (buttons & 16u) {
        mem_w32(mem_r32(G_SCENE) + 916, ((u32)(mem_r16s(K_DIFFICULTY))));
        for (u32 i = 0; i < 60; ++i) {
            mem_w8(mem_r32(G_SCENE) + 3340 + i, 0);
            const u32 scene = mem_r32(G_SCENE);
            mem_w16(scene + 2980 + 2 * i, 0xD2F0);
            mem_w32(scene + 3660 + 4 * i, 0); mem_w32(scene + 3900 + 4 * i, 0);
        }
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + 76, 11); mem_w16(state + 78, 0); sound_play(89);
        const u32 scene = mem_r32(G_SCENE);
        mem_w16(scene + 2388, 2); mem_w16(scene + 908, 1);
    } else if (buttons & 32u) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + 76, 9); mem_w16(state + 78, 0); sound_play(59);
    }
    for (u32 i = 0; i < 3; ++i) t1_flag(6 + i, ((s32)(i)) == mem_r16s(K_DIFFICULTY) ? 0 : 1);
    if (cardStatus == 2 || cardStatus == 6) {
        const u32 state = mem_r32(K_STATE);
        mem_w16(state + 76, 2); mem_w16(state + 78, 0);
        return o1_marker_set(111, 148, 0, 0);
    }
    return 6;
}

/* 800DA0E0 */
u32 o1_screenshot(u32 arguments)
{
    
    GUEST_FRAME(frame, 120);
    const u32 kCapture = 0x80200000u;
    const u32 rect = FRAME_AT(frame, 16), filename = FRAME_AT(frame, 24);
    mem_w32(rect, mem_r32(0x800CC58Cu)); mem_w32(rect + 4, mem_r32(0x800CC590u));
    mem_w32(kCapture, 0x10); mem_w32(kCapture + 4, 2);
    mem_w32(kCapture + 8, 0x2580C); mem_w32(kCapture + 12, 0); mem_w32(kCapture + 16, 0x1E00140);
    mem_w16(rect + 2, 0); psx_store_image(rect, kCapture + 20);
    lib_vsprintf(filename, 0x800CC594u, arguments);
    const u32 file = psx_file_open(filename, 0x202);
    psx_file_write(file, kCapture, 0x4B014);
    return psx_file_close(file);
}
