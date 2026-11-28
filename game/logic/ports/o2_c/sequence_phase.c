/*
 * ports/o2_c/sequence_phase.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/sequence_phase.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MENU (0x80112DC4u)
#define K_SEQUENCE (0x80112E04u)

#define K_LOADERS (0x80111710u)
#define K_VOICE_CHOICES (0x8010E674u)

static u32 voiceChoice(void)
{
    const u32 scene = mem_r32(G_SCENE);
    return K_VOICE_CHOICES + 2 * (4 * ((u32)(mem_r16s(scene + SC_MISSION))) + mem_r8(scene + 0x956));
}

void o2_sequence_setup(u32 rects)
{
    const u32 sequence = mem_alloc(0x3D8);
    mem_w32(K_SEQUENCE, sequence);
    mem_w8(sequence, 0); mem_w8(sequence + 1, 0); mem_w16(sequence + 2, 0);
    mem_w8(mem_r32(K_SEQUENCE), 0);
    mem_w16(mem_r32(K_SEQUENCE) + 0x3D4, 0);
    mem_w32(mem_r32(K_MENU) + 0x268, 0);
    for (u32 buffer = 0; buffer < 2; ++buffer) {
        const u32 allocated = mem_alloc(0x1000);
        mem_w32(mem_r32(K_SEQUENCE) + 4 + 4 * buffer, allocated);
    }
    o2_sequence_reset();
    o2_sequence_clear_banks();
    o2_text_font(7);
    o2_text_semi(1);
    o2_text_fold(1, 1, 1);
    o2_text_frame_mode(1);
    mem_w32(rects, mem_r32(0x800CD184u));
    mem_w32(rects + 4, mem_r32(0x800CD188u));
    mem_w32(rects + 8, mem_r32(0x800CD18Cu));
    mem_w32(rects + 12, mem_r32(0x800CD190u));
    psx_move_image(rects, 960, 256);
    psx_move_image(rects + 8, 960, 384);
}

u32 o2_front_loader_call(u32 callback)
{
    switch (callback) {
    case 0x800FB4F0u: return o2_ld_common();
    case 0x800FB574u: return o2_ld_wait();
    case 0x800FB58Cu: return o2_ld_common_unpack();
    case 0x800FB6E8u: return o2_ld_brief();
    case 0x800FB7A4u: return o2_ld_progress();
    case 0x800FB7F4u: return o2_ld_brief_unpack();
    case 0x800FB948u: return o2_ld_hangar();
    case 0x800FB9C4u: return o2_ld_hangar_wait();
    case 0x800FBA30u: return o2_ld_hangar_unpack();
    case 0x800FBB74u: return o2_ld_done();
    case 0x800FBBE0u: return o2_ld_fade();
    case 0x800FBC0Cu: return o2_loader_fade_ready();
    case 0x800FBC40u: return o2_loader_idle();
    default:
        if (callback >= 0x800F0000u && callback < 0x80110000u)
            unported(callback, "invalid front-end loading table entry");
        return call_by_address(callback, "front-end loader outside o2_c", 0, 0, 0, 0);
    }
}

u32 o2_sequence_phase(void)
{
    o2_text_rgb(5, 50, 53);
    o2_text_frame(mem_r32(mem_r32(K_MENU) + 8));
    const s32 mode = mem_r16s(mem_r32(K_MENU) + 0x1C6);
    const u32 loaded = o2_front_loader_call(mem_r32(K_LOADERS + 4 * ((u32)(mode))));
    const u32 choice = mem_r8(voiceChoice());
    if (loaded - 1 < 2) {
        const u32 menu = mem_r32(K_MENU), next = mem_r16(menu + 0x1C6) + 1;
        mem_w16(menu + 0x1C6, next);
        if (((s16)(next)) == 7 && choice) {
            o2_voice_control(1, mem_r8(voiceChoice()));
            const u32 current = mem_r32(K_MENU);
            mem_w32(current + 0x268, 1);
            if (mem_r8(voiceChoice() + 1) == 0)
                o2_upload_packed_tims(mem_r32(mem_r32(current + 0x20) + 0x10));
            if (mem_r8(voiceChoice() + 1) == 1)
                o2_upload_packed_tims(mem_r32(mem_r32(mem_r32(K_MENU) + 0x20) + 0x14));
        }
    }
    u32 menu = mem_r32(K_MENU);
    const u32 faceState = mem_r32(menu + 0x268);
    if (faceState == 1) {
        if (stream_played()) {
            radio_face(3, 0, 0);
            mem_w32(mem_r32(K_MENU) + 0x268, 2);
        }
    } else if (faceState == 2) {
        const u32 packet = face_draw(mem_r32(menu + 8), mem_r32(menu + 0x274));
        mem_w32(mem_r32(K_MENU) + 0x274, packet);
    }
    menu = mem_r32(K_MENU);
    u32 packet = o2_screens_frame(mem_r32(menu + 0x274));
    mem_w32(mem_r32(K_MENU) + 0x274, packet);
    o2_sequence_events();
    o2_sequence_labels(0, 0);
    o2_sequence_clock_draw();
    packet = o2_menu_draw_area(mem_r32(mem_r32(K_MENU) + 0x274), 0);
    mem_w32(mem_r32(K_MENU) + 0x274, packet);
    packet = o2_sequence_markers(packet);
    mem_w32(mem_r32(K_MENU) + 0x274, packet);
    packet = o2_sequence_trace(packet);
    mem_w32(mem_r32(K_MENU) + 0x274, packet);
    packet = o2_sequence_map(packet);
    mem_w32(mem_r32(K_MENU) + 0x274, packet);
    packet = o2_menu_draw_area(packet, 1);
    mem_w32(mem_r32(K_MENU) + 0x274, packet);
    o2_text_at(20, 41); o2_text_printf(0x800CD224u, 0, 0, 0);
    o2_text_at(139, 343); o2_text_printf(0x800CD230u, 0, 0, 0);
    o2_sequence_tick();
    const u32 scene = mem_r32(G_SCENE);
    if (mem_r32(scene + 0x12C) && !(mem_r32(scene + 0x128) & 15u) && mem_r16s(mem_r32(K_MENU) + 0x1C6) == 7) {
        o2_group_set(2, 0);
        o2_fade_set(1, 0, 0, 0);
        cd_reset(0, 0);
        return 0x04000000u;
    }
    o2_sequence_seconds();
    return 0;
}
