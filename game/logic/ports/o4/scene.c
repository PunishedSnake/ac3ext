/*
 * ports/o4/scene.c - translated from upstream AC3-decomp engine/sim/game/ports/o4/scene.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_STATE (0x800D1544u)

#define K_SCENE_STATE (0)
#define K_CURSOR_LOOK (0x452)
#define K_BLINK (0x453)
#define K_PACKETS (0x454)
#define K_PACKET_CURSOR (0x45C)
#define K_DELAY (0x460)
#define K_COMMAND (0x462)

#define K_TABLES (0x800D1548u)

#define K_PURGE_LINE (0x800D1520u)

#define K_FADE (0x800D1524u)

#define K_OPENING_FRAME (0x800D1528u)

#define K_PICTURE_TPAGES (0x800D1530u)

#define K_BUFFER_RECTS (0x800D1504u)

#define K_FONT_TIM (0x800CF4D0u)

#define K_DEFAULT_NAME (0x800CD6FCu)

#define K_SCRIPT (0x800D0D50u)
#define K_TEXTS (0x800D0D10u)

#define K_DISPLAY (0x800BCE48u)

#define K_PLAYER_NAME (0x948)
#define K_NEXT_GROUP (0x3A0)

#define K_TAG (0x00FFFFFFu)

#define K_FADE_BLACK (-0x1000)

static void link_new(u32 ot, u32 p, u32 words)
{
    mem_w32(p, mem_r32(ot) | (words << 24));
    mem_w32(ot, p & K_TAG);
}

static void link_sized(u32 ot, u32 p)
{
    mem_w32(p, (mem_r32(p) & ~K_TAG) | (mem_r32(ot) & K_TAG));
    mem_w32(ot, (mem_r32(ot) & ~K_TAG) | (p & K_TAG));
}

/* 800CD734 */
u32 o4_music_init(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_alloc(24);
    mem_w32(state + 12, 0x3FFF);
    mem_w32(state + 4, 0);
    mem_w32(state + 8, 0);
    mem_w32(state, 0);
    mem_w32(state + 16, 0xFF);
    mem_w32(state + 20, 0);
    mem_w32(0x800D1518u, state);
    return state;
}

/* 800CD780 */
u32 o4_music_update(void)
{
    
    GUEST_FRAME(frame, 0x50);
    const __auto_type state = [&] { return mem_r32(0x800D1518u); };
    
    u32 pad(u32 offset) { return mem_r32(mem_r32(G_SCENE) + offset); }
    const u32 kHeld = 0x128, kPressed = 0x12C, kRepeat = 0x130;
    const u32 kTracks = 0x800CF2B0u;
    if (pad(kRepeat) & 4) mem_w32(state() + 8, mem_r32(state() + 8) - 1);
    if (pad(kRepeat) & 8) mem_w32(state() + 8, mem_r32(state() + 8) + 1);
    s32 volume = mem_r32s(state() + 0xC);
    if (pad(kHeld) & 1) volume += 0x80;
    if (pad(kHeld) & 2) volume -= 0x80;
    s32 stream = ((s32)(req_volume()));
    if (pad(kHeld) & 0x100) --stream;
    if (pad(kHeld) & 0x200) ++stream;
    u32 mono = req_stereo();
    if (pad(kPressed) & 0x800) mono ^= 1;
    u32 command = 0;
    if (pad(kPressed) & 0x10) command = (mem_r32(state()) & 1) ? 2 : 1;
    if ((pad(kPressed) & 0x80) && (mem_r32(state()) & 1)) command = 3;
    const u32 pending = cd_pending(1);
    if (!pending && (mem_r32(state()) & 1)) mem_w32(state() + 8, mem_r32(state() + 8) + 1);
    if (mem_r32s(state() + 8) < 0) mem_w32(state() + 8, 33);
    if (mem_r32s(state() + 8) >= 34) mem_w32(state() + 8, 0);
    volume = AC3_CLAMP(volume, 0, 0x7FFF);
    if (((u32)(volume)) != mem_r32(state() + 0xC)) {
        snd_cd_volume(((u32)(volume)));
        mem_w32(state() + 0xC, ((u32)(volume)));
    }
    if (((u32)(stream)) != mem_r32(state() + 0x10)) {
        stream = AC3_CLAMP(stream, 0, 255);
        req_volume_set(stream);
        req_volume_apply();
        mem_w32(state() + 0x10, ((u32)(stream)));
    }
    if (mem_r32(state() + 0x14) != mono) {
        req_stereo_set(mono);
        req_volume_apply();
        mem_w32(state() + 0x14, mono);
    }
    if (kcd_stream_flags() & 0x40000000u) mem_w32(state(), mem_r32(state()) | 2u);
    else mem_w32(state(), mem_r32(state()) & ~2u);
    const __auto_type play = [&] {
        cd_request_stream(kTracks + 12 * mem_r32(state() + 8), 1, 0);
        const u32 s = state(), flags = mem_r32(s) | 1u;
        mem_w32(s + 4, mem_r32(s + 8));
        return flags;
    };
    if (command == 2) {
        cd_pause((mem_r32(state()) & 2) ? 0 : 1);
    } else if (command == 1) {
        if (!pending) mem_w32(state(), play());
    } else if (command == 3) {
        cd_cancel_streams();
        mem_w32(state(), mem_r32(state()) & ~3u);
    }
    if (mem_r32(state() + 4) != mem_r32(state() + 8) && ((s32)(pending)) < 2 && !(pad(kHeld) & 0xC)
        && command == 0) {
        cd_cancel_streams();
        mem_w32(state(), play() & ~2u);
    }
    debug_print(0x800CC0FCu, 0, 0, 0);
    const u32 s = state();
    u32 label = 0x800CC148u;
    if (mem_r32(s) & 1) {
        if (mem_r32(s) & 2) label = 0x800CC118u;
        else if (mem_r32(s + 4) == mem_r32(s + 8)) label = 0x800CC124u;
        else label = (pad(0x20) & 4) ? 0x800CC130u : 0x800CC13Cu;
    }
    debug_print(label, 0, 0, 0);
    if (!(mem_r32(state()) & 2) || (pad(0x20) & 0x10)) {
        const s32 played = ((s32)(stream_played()));
        mem_w32(FRAME_AT(frame, 0x10), mem_r32(0x800CF448u + 4 * mem_r32(state() + 4)));
        debug_print(0x800CC154u, mem_r32(state() + 8), ((u32)(played / 3600)), ((u32)(played / 60 - 60 * (played / 3600))));
    }
    debug_print(0x800CC170u, 0, 0, 0);
    const s32 cd = mem_r32s(state() + 0xC);
    debug_print(0x800CC174u, ((u32)(100 * cd / 32767)), ((u32)(cd)), 0);
    const s32 at = mem_r32s(state() + 0x10);
    debug_print(0x800CC18Cu, ((u32)(100 * at / 255)), ((u32)(at)), mem_r32(state() + 0x14) ? 0x800CC1A8u : 0x800CC1B0u);
    const u32 record = stream_face_record();
    if (!record) return 0;
    mem_w32(FRAME_AT(frame, 0x10), ((u32)(mem_r16s(record + 8))));
    for (u32 k = 0; k < 6; ++k) mem_w32(FRAME_AT(frame, 0x14 + 4 * k), mem_r8(record + 0xA + k));
    return debug_print(0x800CC1B8u, mem_r16(record), ((u32)(mem_r16s(record + 2))), mem_r32(record + 4));
}

/* 800CE9B4 */
void o4_picture_keep(void)
{
    
    GUEST_FRAME(f, 24);
    psx_move_image(K_BUFFER_RECTS + (mem_r32(mem_r32(G_SCENE) + 4) << 3), 0x2C0, 0);
}

/* 800CE9F4 */
u32 o4_opening(u32 ot, u32 p)
{
    
    GUEST_FRAME(f, 0x38);
    const s32 n = mem_r32s(K_OPENING_FRAME);
    s32 half_width = 0x20;
    s32 half_height;
    u32 color;
    if (n < 11) {
        const s32 squeeze = rsin(((s32)(((u32)(n)) << 10)) / 10) * 240;
        half_height = 240 - squeeze / 4096;
        const u32 k = mem_r32(K_OPENING_FRAME);
        color = (k << 19) + (k << 11) + 0x808080u + (k << 3);
    } else {
        half_height = 1;
        half_width -= ((s32)((((u32)(n)) - 10) << 1));
        if (half_width < 2) {
            half_width = 1;
            mem_w32(mem_r32(K_STATE) + K_SCENE_STATE, 2);
        }
        color = 0xD8D8D8u;
    }
    const u32 top = ((u32)(240 - half_height)) << 16, bottom = ((u32)(half_height + 239)) << 16;
    if (half_height >= 2) {
        const u32 left = ((u32)(160 - 5 * half_width)), right = ((u32)(5 * half_width + 159));
        mem_w32(p + 4, 0x4EA0A0A0u);
        mem_w32(p + 8, left | top);
        mem_w32(p + 12, right | top);
        mem_w32(p + 16, right | bottom);
        mem_w32(p + 20, left | bottom);
        mem_w32(p + 24, 0x55555555u);
        link_new(ot, p, 6);
        mem_w32(p + 0x1C + 4, 0x42A0A0A0u);
        mem_w32(p + 0x1C + 8, left | top);
        mem_w32(p + 0x1C + 12, left | bottom);
        link_new(ot, p + 0x1C, 3);
        mem_w32(FRAME_AT(f, 0x10), 0);
        set_draw_mode(p + 0x2C, 0, 1, 0x120, 0);
        link_sized(ot, p + 0x2C);
        p += 0x38;
    }
    for (s32 i = 0; i < 5; ++i, p += 0x28) {
        mem_w32(p + 4, color | 0x2C000000u);
        mem_w32(p + 12, 0);
        mem_w32(p + 20, mem_r32(K_PICTURE_TPAGES + 4 * ((u32)(i))) | 0x40u);
        mem_w32(p + 28, 0xF000);
        mem_w32(p + 36, 0xF040);
        if (half_width < 2) half_width = i == 2 ? 1 : 0;
        const u32 x0 = ((u32)(2 * i * half_width - (5 * half_width - 160)));
        const u32 x1 = x0 + ((u32)(2 * half_width));
        mem_w32(p + 8, x0 | top);
        mem_w32(p + 16, x1 | top);
        mem_w32(p + 24, x0 | bottom);
        mem_w32(p + 32, x1 | bottom);
        link_new(ot, p, 9);
    }
    mem_w32(p + 4, 0x62000000u);
    mem_w32(p + 8, 0);
    mem_w32(p + 12, 0x01E00140u);
    link_new(ot, p, 3);
    mem_w32(FRAME_AT(f, 0x10), 0);
    set_draw_mode(p + 0x10, 0, 1, 0x100, 0);
    link_sized(ot, p + 0x10);
    return p + 0x1C;
}

/* 800CED74 */
u32 o4_phase0(void)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 d = mem_r32(K_DISPLAY), sc = mem_r32(G_SCENE);
    mem_w32(d + 4, 1);
    mem_w32(d + 20, 0);
    mem_w32(d, mem_r32(d) | 1u);
    mem_w32(sc, mem_r32(sc) | 0x10000000u);
    mem_w32(K_STATE, mem_alloc(0x464));
    mem_w32(K_TABLES, mem_alloc(12));
    for (u32 k = 0; k < 2; ++k) mem_w32(mem_r32(K_STATE) + K_PACKETS + 4 * k, mem_alloc(0x65F0));
    for (u32 k = 0; k < 2; ++k) mem_w32(mem_r32(K_TABLES) + 4 * k, mem_alloc(0x11C));
    o4_text_clear();
    const u32 st = mem_r32(K_STATE);
    mem_w8(st + K_CURSOR_LOOK, 0);
    mem_w32(st + K_SCENE_STATE, 0);
    mem_w8(st + K_BLINK, 0);
    mem_w16(st + K_DELAY, 0);
    mem_w16(st + K_COMMAND, 0);
    load_tim(K_FONT_TIM);
    const u32 scene = mem_r32(G_SCENE);
    if (!mem_r8(scene + K_PLAYER_NAME)) {
        mem_w32(scene + K_PLAYER_NAME, mem_r32(K_DEFAULT_NAME));
        mem_w8(scene + K_PLAYER_NAME + 4, mem_r8(K_DEFAULT_NAME + 4));
    }
    mem_w32(K_PURGE_LINE, 0);
    mem_w32(K_FADE, 0);
    mem_w32(K_OPENING_FRAME, 0);
    for (u32 i = 0; i < 5; ++i) mem_w32(K_PICTURE_TPAGES + 4 * i, get_tpage(2, 1, 0x2C0 + 0x40 * i, 0) << 16);
    o4_picture_keep();
    return 0x04000000u;
}

/* 800CEEFC */
u32 o4_phase1(void)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 screen = G_SCRATCH;
    mem_w16(screen + 4, 320);
    mem_w16(screen + 6, 480);
    mem_w16(screen, 0);
    mem_w16(screen + 2, 0);
    const u32 scene = mem_r32(G_SCENE);
    const u32 buffer = mem_r32(scene + 4) << 2;
    const u32 s0 = mem_r32(K_STATE), tables = mem_r32(K_TABLES);
    mem_w32(s0 + K_PACKET_CURSOR, mem_r32(s0 + buffer + K_PACKETS));
    mem_w32(tables + 8, mem_r32(tables + buffer));
    mem_w32(FRAME_AT(f, 0x10), 0x808080);
    const u32 after_text = o4_draw_text(mem_r32(scene + 8), mem_r32(s0 + K_PACKET_CURSOR), 4, 40, 0x808080);
    const u32 st = mem_r32(K_STATE);
    const u32 state = mem_r32(st + K_SCENE_STATE);
    mem_w32(st + K_PACKET_CURSOR, after_text);
    void become(u32 next) { mem_w32(mem_r32(K_STATE) + K_SCENE_STATE, next); }
    __auto_type fade_color_clear = [&] {
        mem_w8(mem_r32(K_DISPLAY) + 16, 0);
        mem_w8(mem_r32(K_DISPLAY) + 17, 0);
        mem_w8(mem_r32(K_DISPLAY) + 18, 0);
    };
    switch (state) {
    case 0:
        mem_w32(K_FADE, 0);
        mem_w32(K_OPENING_FRAME, 0);
        become(1);
        break;
    case 1: {
        const u32 end = o4_opening(mem_r32(mem_r32(G_SCENE) + 8), mem_r32(mem_r32(K_TABLES) + 8));
        mem_w32(K_FADE, 0);
        mem_w32(mem_r32(K_TABLES) + 8, end);
        mem_w32(K_OPENING_FRAME, mem_r32(K_OPENING_FRAME) + 1);
        break;
    }
    case 2: {
        const s32 fade = mem_r32s(K_FADE) - 0x88;
        mem_w32(K_FADE, ((u32)(fade)));
        if (fade < K_FADE_BLACK) become(3);
        break;
    }
    case 3: {
        fade_color_clear();
        const u32 d = mem_r32(K_DISPLAY);
        mem_w32(K_FADE, ((u32)(K_FADE_BLACK)));
        mem_w32(d, mem_r32(d) | 8u);
        become(4);
        break;
    }
    case 4:
        mem_w32(K_FADE, ((u32)(K_FADE_BLACK)));
        become(5);
        break;
    case 5:
        o4_script_step(K_SCRIPT, K_TEXTS);
        mem_w32(K_FADE, ((u32)(K_FADE_BLACK)));
        become(6);
        mem_w8(mem_r32(K_STATE) + K_CURSOR_LOOK, 1);
        break;
    case 6: {
        mem_w8(mem_r32(K_STATE) + K_CURSOR_LOOK, 1);
        const s32 fade = mem_r32s(K_FADE) + 0x2A;
        mem_w32(K_FADE, ((u32)(fade)));
        if (fade < 0) break;
        mem_w32(K_FADE, 0);
        become(7);
        break;
    }
    case 7:
        if (o4_script_step(K_SCRIPT, K_TEXTS)) become(8);
        mem_w32(K_FADE, 0);
        break;
    case 8: {
        mem_w8(mem_r32(K_STATE) + K_CURSOR_LOOK, 1);
        const s32 fade = mem_r32s(K_FADE) - 0x2A;
        mem_w32(K_FADE, ((u32)(fade)));
        if (fade >= K_FADE_BLACK + 1) break;
        mem_w32(K_FADE, ((u32)(K_FADE_BLACK)));
        become(9);
        break;
    }
    case 9:
        mem_w32(K_FADE, ((u32)(K_FADE_BLACK)));
        become(10);
        break;
    case 10: {
        cd_reset(0, 0);
        const u32 d = mem_r32(K_DISPLAY);
        mem_w8(d + 16, 0);
        mem_w32(d + 4, 0);
        mem_w32(d + 20, 0);
        mem_w8(mem_r32(K_DISPLAY) + 17, 0);
        mem_w8(mem_r32(K_DISPLAY) + 18, 0);
        const u32 d2 = mem_r32(K_DISPLAY);
        mem_w32(K_FADE, ((u32)(K_FADE_BLACK)));
        mem_w32(d2, mem_r32(d2) | 9u);
        become(11);
        break;
    }
    case 11: return 0x60000000u | mem_r32(mem_r32(G_SCENE) + K_NEXT_GROUP);
    default: break;
    }
    const u32 s2 = mem_r32(K_STATE);
    const u32 end = effect_flash_tile(mem_r32(mem_r32(G_SCENE) + 12), mem_r32(s2 + K_PACKET_CURSOR), screen, mem_r32s(K_FADE));
    mem_w32(mem_r32(K_STATE) + K_PACKET_CURSOR, end);
    return 0;
}
