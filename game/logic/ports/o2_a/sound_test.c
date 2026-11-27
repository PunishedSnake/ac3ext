/*
 * ports/o2_a/sound_test.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/sound_test.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DIALOG (0x80112DDCu)
#define K_MENU (0x80112DC4u)
#define K_PANEL (0x80112DC0u)

#define K_SCREEN (0x80112DD8u)

#define K_PLAYER (0x80112E0Cu)

#define K_HELD (296)
#define K_PRESSED (300)
#define K_REPEAT (304)

static u32 scene(void)
{ return mem_r32(G_SCENE); }

static u32 screen(void)
{ return mem_r32(K_SCREEN); }

static u32 player(void)
{ return mem_r32(K_PLAYER); }

static u32 buffer(void)
{ return mem_r32(scene() + 4); }

static u32 panel(void)
{ return mem_r32(mem_r32(K_PANEL) + 0x5C); }

static void add_prim(u32 prim)
{
    const u32 entry = mem_r32(mem_r32(K_MENU) + 8) + 4;
    mem_w32(prim, (mem_r32(prim) & 0xFF000000u) | (mem_r32(entry) & 0xFFFFFFu));
    mem_w32(entry, (mem_r32(entry) & 0xFF000000u) | (prim & 0xFFFFFFu));
}

static s32 magnitude(s32 v)
{ return v < 0 ? -v : v; }

static u32 random_track(void)
{ return ((u32)(mem_r32s(scene() + 0x20) % 32)); }

/* 800DD1D0 */
u32 o2_sound_test(void)
{
    
    GUEST_FRAME(frame, 0x90);
    const u32 bands = FRAME_AT(frame, 0x10), command = FRAME_AT(frame, 0x60);
    mem_w32(command, 0);
    for (u32 k = 0; k < 18; ++k) mem_w32(bands + 4 * k, 0);
    u32 left = o2_voice_samples(0), right = o2_voice_samples(1), band = bands;
    for (s32 i = 0; i < 100; ++i) {
        s32 sum = mem_r32s(band) + magnitude(mem_r16s(left));
        mem_w32(band, ((u32)(sum)));
        sum += magnitude(mem_r16s(right));
        mem_w32(band, ((u32)(sum)));
        left += 2;
        right += 2;
        if (i % 5 != 4) continue;
        mem_w32(band, ((u32)(sum / 10)));
        mem_w32(band, ((u32)(7 * (sum / 10) / 32768)));
        if (i / 5 < 18) band += 4;
    }
    const u32 bars = screen() + 2160 * buffer(), tops = bars + 0x10E0;
    
    void each_bar(u32 base) {
        for (u32 k = 0; k < 18; ++k)
            for (s32 j = 0; j < mem_r32s(bands + 4 * k); ++j) add_prim(base + 20 * (6 * k + ((u32)(j))));
    }
    each_bar(bars);
    add_prim(screen() + 12 * buffer() + 0x21C0);
    each_bar(tops);
    add_prim(screen() + 12 * buffer() + 0x21D8);
    u32 mark = screen() + 100 * buffer() + 0x21F0;
    o2_voice_amplitude();
    for (u32 t = 0; t < 5; ++t, mark += 20) {
        const s32 speed = mem_r16s(screen() + 0x23AC + 2 * t);
        const s32 rx = mem_r16s(screen() + 0x2398 + 2 * t), ry = mem_r16s(screen() + 0x23A2 + 2 * t);
        const s32 c = rcos(wrap_mul(mem_r16s(screen() + 0x23B6), speed));
        mem_w16(mark + 8, ((u32)(((s32)(wrap_div(76 * c, rx).lo)) / 4096 + 0x25)));
        const s32 s = rsin(wrap_mul(mem_r16s(screen() + 0x23B6), speed));
        mem_w16(mark + 10, ((u32)(((s32)(wrap_div(84 * s, ry).lo)) / 4096 + 0x12E)));
        add_prim(mark);
    }
    add_prim(screen() + 12 * buffer() + 0x2380);
    const u32 cursor_at = screen() + 0x23B8;
    if (mem_r32(scene() + K_REPEAT) & 8) {
        const u32 c = mem_r8(cursor_at);
        mem_w8(cursor_at, c == 1 ? 0u : c == 7 ? 2u : c + 1);
    }
    if (mem_r32(scene() + K_REPEAT) & 4) {
        const u32 c = mem_r8(cursor_at);
        mem_w8(cursor_at, c == 0 ? 1u : c == 2 ? 7u : c - 1);
    }
    if (mem_r32(scene() + K_REPEAT) & 3) {
        static const u8 kVertical[8] = {2, 4, 0, 0, 1, 1, 1, 1};
        const u32 c = mem_r8(cursor_at);
        if (c < 8) mem_w8(cursor_at, kVertical[c]);
    }
    
    void next_track(bool step, u32 delta) {
        if (step && !mem_r8(screen() + 0x23B9)) mem_w32(player() + 8, mem_r32(player() + 8) + delta);
        if (mem_r8(screen() + 0x23B9) == 1) mem_w32(player() + 8, random_track());
    }
    
    u32 leave(u32 voices) {
        o2_entry_enter(0, 1);
        mem_w8(mem_r32(K_DIALOG), 0);
        mem_w8(mem_r32(K_DIALOG) + 1, 0);
        cd_reset(0, 0);
        u32 voice = sound_play(0x5D);
        for (u32 n = 0; n + 1 < voices; ++n) {
            mem_w32(mem_r32(K_MENU) + 0x130 + 4 * n, voice);
            voice = sound_play(0x5E + n);
        }
        mem_w32(mem_r32(K_MENU) + 0x130 + 4 * (voices - 1), voice);
        return voice;
    }
    if ((mem_r32(scene() + K_REPEAT) & 0x10) && !(mem_r32(scene() + K_HELD) & 0x20)) {
        switch (mem_r8(cursor_at)) {
        case 0: next_track(true, 0xFFFFFFFFu); break;
        case 1: next_track(true, 1); break;
        case 2: mem_w8(screen() + 0x23B9, 0); break;
        case 3: mem_w8(screen() + 0x23B9, 1); break;
        case 4: mem_w32(command, 1); break;
        case 5: mem_w32(command, 3); break;
        case 6: mem_w32(command, 2); break;
        case 7: leave(5); break;
        default: break;
        }
    }
    mem_w8(panel() + 1, mem_r8(cursor_at));
    if (!cd_pending(1) && (mem_r32(player()) & 1)) next_track(true, 1);
    {
        const s32 track = mem_r32s(player() + 8);
        if (track < 0) mem_w32(player() + 8, 32);
        else if (track >= 33) mem_w32(player() + 8, 0);
    }
    if (kcd_stream_flags() & 0x40000000u) mem_w32(player(), mem_r32(player()) | 2u);
    else mem_w32(player(), mem_r32(player()) & ~2u);
    o2_voice_control(mem_r32(command), mem_r32(player() + 8));
    const s32 played = ((s32)(stream_played()));
    o2_text_font(3);
    o2_text_semi(2);
    o2_text_rgb(0x80, 0x80, 0x80);
    o2_text_at(0x66, 0x90);
    o2_text_printf_zero(0x800CC834u, mem_r32(player() + 8), 0, 0);
    o2_text_at(0x7C, 0x90);
    o2_text_printf(mem_r32(0x8010A568u + 4 * mem_r32(player() + 8)), 0, 0, 0);
    o2_text_font(4);
    o2_text_semi(2);
    o2_text_at(0xC8, 0x18A);
    bool shown = true;
    if (kcd_stream_flags() & 0x40000000u) {
        const s32 r = mem_r32s(scene() + 0x20) % 60;
        shown = ((wrap_mult(r, ((s32)(0x88888889u))).hi + r) >> 4) != (r >> 31);
    }
    if (shown)
        o2_text_printf_zero(0x800CC838u, ((u32)(played / 3600)), ((u32)(played / 60 - 60 * (played / 3600))), ((u32)(100 * (played % 60) / 60)));
    if (!(kcd_stream_flags() & 0x2000000u) || (kcd_stream_flags() & 0x40000000u))
        mem_w16(screen() + 0x23B6, mem_r16(screen() + 0x23B6) + 1);
    const u32 now = scene();
    if (!(mem_r32(now + K_PRESSED) & 0x20)) return 0;
    { const u32 held = mem_r32(now + K_HELD) & 0x5F; if (held) return held; }
    const u32 voice = leave(3);
    mem_w32(scene() + K_PRESSED, 0);
    return voice;
}
