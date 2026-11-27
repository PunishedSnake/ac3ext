/*
 * ports/o2_a/sound_settings.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/sound_settings.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DIALOG (0x80112DDCu)
#define K_MENU (0x80112DC4u)

#define K_HELD (296)
#define K_PRESSED (300)
#define K_REPEAT (304)

#define K_MUSIC (0x398)
#define K_EFFECTS (0x399)
#define K_MONO (0x39A)

static u32 scene(void)
{ return mem_r32(G_SCENE); }

static u32 dialog(void)
{ return mem_r32(K_DIALOG); }

static u32 slider(u32 v)
{ return 221 * v / 255; }

/* 800DAA6C */
u32 o2_sound_settings(void)
{
    
    GUEST_FRAME(frame, 0x38);
    const u32 state = scene();
    const u32 mono = mem_r8(state + K_MONO) & 1u;
    u32 action = 1;
    if (!mono) {
        req_stereo_set(0);
        req_volume_apply();
        o2_flag(6, mem_r8(dialog() + 0x100) ? 1 : 0);
    } else {
        o2_flag(6, 2);
    }
    if (mono == 1) {
        req_stereo_set(1);
        req_volume_apply();
        o2_flag(7, mem_r8(dialog() + 0x100) ? 1 : 0);
    } else {
        o2_flag(7, 2);
    }
    o2_flag(0x32, 0);
    
    void rectangle(u32 entry) {
        const u32 d = dialog();
        mem_w32(d + 8, o2_rectangle_flat(d + 0x12A, mem_r32(d + 8), mem_r32(mem_r32(K_MENU) + 8) + entry));
    }
    
    void colour(u32 r, u32 g, u32 b) {
        mem_w8(dialog() + 0x132, r);
        mem_w8(dialog() + 0x133, g);
        mem_w8(dialog() + 0x134, b);
    }
    for (u32 k = 1; k <= 2; ++k) {
        const u32 volume = state + (k == 1 ? K_MUSIC : K_EFFECTS), y = k == 1 ? 0xC2u : 0x10Cu;
        u32 d = dialog();
        colour(0, 0, 0);
        mem_w16(d + 0x12C, y);
        mem_w16(d + 0x12A, slider(mem_r8(volume)) + 0x37);
        mem_w16(d + 0x12E, 2);
        mem_w16(d + 0x130, 0x40);
        if (k == 1) mem_w8(d + 0x135, 0);
        rectangle(8);
        d = dialog();
        mem_w16(d + 0x12A, 0x38);
        mem_w16(d + 0x12C, y);
        if (mem_r8(d + 0x100) == k) {
            colour(0xCF, 0x8B, 0x17);
            o2_flag(0x32, k);
        } else {
            colour(0xE5, 0xE5, 0xD5);
        }
        mem_w16(dialog() + 0x130, 0x40);
        mem_w16(dialog() + 0x12E, slider(mem_r8(volume)));
        rectangle(8);
    }
    const s32 amplitude = ((s32)(o2_voice_amplitude() * 15u));
    {
        const u32 d = dialog();
        mem_w16(d + 0x12A, 0x32);
        mem_w16(d + 0x12C, 0xBD);
        mem_w16(d + 0x130, 0xC);
        mem_w16(d + 0x12E, ((u32)(7 * (amplitude / 32767))));
        colour(0xCF, 0x8B, 0x17);
        rectangle(4);
    }
    if (mem_r32(scene() + K_REPEAT) & 2) {
        const u32 k = mem_r8(dialog() + 0x100);
        mem_w8(dialog() + 0x100, k < 2 ? k + 1 : 0);
        sound_play(0x3D);
    }
    if (mem_r32(scene() + K_REPEAT) & 1) {
        const u32 k = mem_r8(dialog() + 0x100);
        mem_w8(dialog() + 0x100, k ? k - 1 : 2);
        sound_play(0x3D);
    }
    o2_flag(5, 0);
    const u32 held = mem_r32(scene() + K_HELD);
    if (held & 1) o2_flag(5, 1);
    else if (held & 2) o2_flag(5, 2);
    for (size_t _i1 = 0; _i1 < 2; ++_i1) { const bool up = ((const bool[]){true, false})[_i1]; 
        if (!(mem_r32(scene() + K_REPEAT) & (up ? 8u : 4u))) continue;
        const u32 k = mem_r8(dialog() + 0x100);
        if (k == 0) {
            mem_w8(state + K_MONO, mono ? 0 : mem_r8(state + K_MONO) | 1u);
            sound_play(0x3D);
        } else if (k == 1 || k == 2) {
            const u32 volume = state + (k == 1 ? K_MUSIC : K_EFFECTS), v = mem_r8(volume);
            if (up ? v == 0xFF : v == 0) continue;
            mem_w8(volume, up ? (v < 0xF0 ? v + 0x10 : 0xFF) : (v >= 0x11 ? v - 0x10 : 0));
            sound_play(0x2E);
        }
     }
    
    void leave(u32 cue) {
        o2_fade_set(1, 1, 0, 30);
        mem_w8(dialog() + 1, 1);
        o2_group_set(2, 0x1000);
        sound_play(cue);
        o2_flag(5, mem_r8(dialog() + 6));
        o2_flag(6, 0);
        u32 voice = sound_play(0x5D);
        for (u32 n = 0; n < 4; ++n) {
            mem_w32(mem_r32(K_MENU) + 0x130 + 4 * n, voice);
            voice = sound_play(0x5E + n);
        }
        mem_w32(mem_r32(K_MENU) + 0x140, voice);
        action = 3;
    }
    if ((mem_r32(scene() + K_PRESSED) & 0x10) && !(mem_r32(scene() + K_HELD) & 0x2F)) {
        mem_w8(dialog() + 0x101, mem_r8(scene() + K_MONO) & 1u);
        mem_w8(dialog() + 0x102, mem_r8(scene() + K_MUSIC));
        mem_w8(dialog() + 0x103, mem_r8(scene() + K_EFFECTS));
        leave(0x3C);
    }
    const u32 now = scene();
    if ((mem_r32(now + K_PRESSED) & 0x20) && !(mem_r32(now + K_HELD) & 0x5F)) {
        const u32 flags = mem_r8(now + K_MONO);
        mem_w8(now + K_MONO, mem_r8(dialog() + 0x101) == 1 ? flags | 1u : flags & 0xFEu);
        mem_w8(scene() + K_MUSIC, mem_r8(dialog() + 0x102));
        mem_w8(scene() + K_EFFECTS, mem_r8(dialog() + 0x103));
        leave(0x3B);
    }
    return o2_voice_control(action, 0);
}
