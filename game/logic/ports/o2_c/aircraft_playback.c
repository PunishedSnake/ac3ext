/*
 * ports/o2_c/aircraft_playback.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/aircraft_playback.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 801065C8 */
u32 o2_aircraft_playback_tick(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 kMenu = 0x80112DC4u, kPanel = 0x80112DACu;
    o2_aircraft_camera();
    o2_aircraft_script_tick();
    o2_aircraft_markers_draw();
    o2_aircraft_captions_draw();
    if (!stream_played()) {
        const u32 menu = mem_r32(kMenu), timer = mem_r32(menu + 0x14C);
        if (((s32)(timer)) >= 0) {
            mem_w32(menu + 0x14C, timer - 1);
            return 0;
        }
    }
    const u32 menu = mem_r32(kMenu);
    const u32 packet = face_draw(mem_r32(menu + 8), mem_r32(menu + 0x274));
    mem_w32(mem_r32(kMenu) + 0x274, packet);
    const u32 played = stream_played_of(((u32)(o2_selected_id())));
    u32 startGuard(void) {
        const u32 scene = mem_r32(G_SCENE);
        return mem_r32(scene + 0x128) & 0x2Fu;
    }
    if (played != 0xFFFFFFFFu) {
        if (!(mem_r32(mem_r32(G_SCENE) + 0x12C) & 16)) return 0;
        const u32 held = startGuard();
        if (held) return held;
    }
    const u32 panel = mem_r32(kPanel);
    mem_w8(panel + 0x9D4, mem_r8(panel + 0x9D4) + 1);
    mem_w8(mem_r32(kPanel) + 0x9D5, 0); mem_w8(mem_r32(kPanel) + 0x9D6, 1);
    o2_entry_leave(0, 5); o2_entry_leave(0, 7);
    o2_fade_set(1, 3, 0xFFFFFFFFu, 0xFFFFFFFFu);
    sound_play(91);
    if (!(mem_r32(mem_r32(G_SCENE) + 0x12C) & 16)) return 0;
    const u32 held = startGuard();
    if (held) return held;
    return sound_play(60);
}

/* 8010606C */
u32 o2_aircraft_preview_tick(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 kMenu = 0x80112DC4u, kPanel = 0x80112DACu;
    o2_aircraft_camera();
    const s32 timer = mem_r32s(mem_r32(kMenu) + 0x50);
    mem_w8(mem_r32(kPanel) + 0x9D9, timer < 40 ? 1 : timer < 270 ? 2 : 0);
    const u32 hint = timer < 30 ? 0 : timer < 35 ? 1 : timer < 45 ? 2 : timer < 50 ? 3 : timer < 55 ? 4 : 0;
    mem_w8(mem_r32(kPanel) + 0x9D8, hint);
    o2_flag(1, mem_r8(mem_r32(kPanel) + 0x9D8));
    if (mem_r32s(mem_r32(kMenu) + 0x50) >= 121) {
        const u32 panel = mem_r32(kPanel);
        mem_w8(panel + 0x9D4, mem_r8(panel + 0x9D4) + 1);
        mem_w8(mem_r32(kPanel) + 0x9D5, 0);
    }
    if (mem_r32s(mem_r32(kMenu) + 0x50) < 121) {
        const u32 scene = mem_r32(G_SCENE);
        if ((mem_r32(scene + 0x12C) & 16) && !(mem_r32(scene + 0x128) & 0x2F)) {
            const u32 panel = mem_r32(kPanel);
            mem_w8(panel + 0x9D4, mem_r8(panel + 0x9D4) + 1); mem_w8(mem_r32(kPanel) + 0x9D5, 0);
            o2_entry_reset(0, 5); o2_entry_reset(0, 7);
            o2_fade_set(1, 2, 120, 120);
            o2_flag(1, 0); o2_flag(2, 0);
            mem_w32(mem_r32(kMenu) + 0x1A4, 400);
        }
    }
    const u32 menu = mem_r32(kMenu), next = mem_r32(menu + 0x50) + 1;
    mem_w32(menu + 0x50, next);
    return next;
}

/* 801062B8 */
u32 o2_aircraft_playback_setup(void)
{
    
    GUEST_FRAME(frame, 64);
    const u32 kMenu = 0x80112DC4u, kPanel = 0x80112DACu;
    const u32 panel = mem_r32(kPanel), menu = mem_r32(kMenu);
    mem_w16(0x80112E2Eu, 0); mem_w16(0x80112E2Cu, 0);
    mem_w32(panel + 0x9D0, 0); mem_w32(menu + 0x50, 0);
    mem_w8(panel + 0x9D5, mem_r8(panel + 0x9D5) + 1); mem_w8(mem_r32(kPanel) + 0x9D8, 0);
    o2_voice_control(1, ((u32)(mem_r16s(mem_r32(G_SCENE) + SC_MISSION))));
    for (u32 buffer = 0; buffer < 2; ++buffer) {
        const u32 packets = mem_r32(mem_r32(kMenu) + 0x38 + 4 * buffer);
        for (u32 marker = 0; marker < 32; ++marker) {
            const u32 packet = packets + 0xB8C + 40 * marker;
            mem_w8(packet + 3, 9); mem_w8(packet + 7, 0x2C); mem_w16(packet + 22, 15);
            mem_w8(packet + 4, 128); mem_w8(packet + 5, 128); mem_w8(packet + 6, 128);
        }
    }
    void sprite(u32 packet, u32 command, u32 width, u32 height) {
        mem_w8(packet + 3, 4); mem_w8(packet + 7, command);
        mem_w8(packet + 4, 128); mem_w8(packet + 5, 128); mem_w8(packet + 6, 128);
        mem_w16(packet + 16, width); mem_w16(packet + 18, height);
    }
    for (u32 buffer = 0; buffer < 2; ++buffer) {
        const u32 current = mem_r32(kPanel), modes = current + 0x924 + buffer * 36;
        for (u32 mode = 0; mode < 3; ++mode) {
            mem_w32(FRAME_AT(frame, 16), 0);
            set_draw_mode(modes + 12 * mode, 0, 0, mode == 0 ? 0 : mode == 1 ? 0x4C : 0x0B, 0);
        }
        sprite(current + 0x8D4 + 40 * buffer, 0x66, 60, 69);
        sprite(current + 0x8E8 + 40 * buffer, 0x66, 60, 69);
    }
    for (u32 buffer = 0; buffer < 2; ++buffer) {
        const u32 current = mem_r32(kPanel);
        sprite(current + 0x96C + 40 * buffer, 0x64, 56, 12);
        sprite(current + 0x980 + 40 * buffer, 0x64, 56, 12);
    }
    o2_aircraft_camera(); o2_aircraft_markers_draw();
    return o2_aircraft_captions_draw();
}

/* 801067B0 */
u32 o2_aircraft_script_begin(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 kMenu = 0x80112DC4u, kPanel = 0x80112DACu, kScripts = 0x801127ACu;
    const s32 mission = mem_r16s(mem_r32(G_SCENE) + SC_MISSION);
    if (mem_r16s(kScripts + ((u32)(mission)) * 12) == -1) {
        const u32 menu = mem_r32(kMenu);
        mem_w16(menu + 0x84, mem_r16(menu + 0x84) + 1);
        return 0;
    }
    o2_aircraft_panel_alloc(); o2_aircraft_panel_records(); o2_aircraft_panel_slots(); o2_aircraft_panel_reset();
    o2_voice_script(kScripts);
    s16 faceMode(void) { return mem_r16s(0x80112AACu + ((u32)(mem_r16s(mem_r32(G_SCENE) + SC_MISSION))) * 4 + 2); }
    if (faceMode() == 1) {
        radio_face(2, 0, 0);
        snd_nothing_a();
    }
    if (faceMode() == 0) radio_face(2, 0, 0);
    o2_upload_packed_tims(mem_r32(mem_r32(mem_r32(kMenu) + 0x20) + 12));
    mem_w32(mem_r32(kPanel) + 0x9C8, mem_r32(mem_r32(kMenu) + 0x1C0));
    while (mem_r16s(mem_r32(mem_r32(kPanel) + 0x9C8)) == -1) {
        const u32 command = mem_r32(mem_r32(kPanel) + 0x9C8);
        o2_aircraft_command(mem_r32(0x80112B9Cu + 4 * mem_r8(command + 2)), 0xFFFFFFFFu);
        const u32 panel = mem_r32(kPanel);
        mem_w32(panel + 0x9C8, mem_r32(panel + 0x9C8) + 16);
    }
    mem_w8(mem_r32(kPanel) + 0x9CE, 0);
    o2_aircraft_materials();
    const u32 menu = mem_r32(kMenu);
    mem_w16(menu + 0x86, mem_r16(menu + 0x86) + 1);
    mem_w8(mem_r32(kPanel) + 0x9D4, 0); mem_w8(mem_r32(kPanel) + 0x9D5, 0); mem_w8(mem_r32(kPanel) + 0x9D6, 0);
    o2_fade_set(2, 0, 0, 0); o2_fade_set(3, 0, 0, 0); o2_fade_set(4, 0, 0, 0);
    o2_text_font(7); o2_text_semi(0xFFFFFFFFu); o2_text_fold(1, 1, 1); o2_text_frame_mode(1);
    return o2_hangar_sounds_restart(256);
}
