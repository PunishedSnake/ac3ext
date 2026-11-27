/*
 * ports/o2_c/brief_helpers.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/brief_helpers.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_BRIEFING (0x80112DB0u)
#define K_MENU (0x80112DC4u)

#define K_VOICE_AVAILABLE (0x1698)
#define K_VOICE_REQUEST (0x169C)

#define K_VOICE_STREAM_OVERRIDE (0x12C)
#define K_DEFAULT_VOICE_STREAM (0x912)

#define K_SEQUENCE (0x80112E04u)
#define K_SEQUENCE_SOURCE (0x80112E08u)

#define K_SEQUENCE_DURATIONS (0x8010E634u)

#define K_SEQUENCE_TIME (0x3D4)
#define K_SEQUENCE_FINISHED (0x3D2)

#define K_AIRCRAFT_PANEL (0x80112DACu)
#define K_PANEL_BOUNDS (0x9C8)

#define K_MOVIE_PANEL (0x80112E18u)

/* 800F072C */
u32 o2_brief_voice_request(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 briefing = mem_r32(K_BRIEFING);
    if (!mem_r32(briefing + K_VOICE_AVAILABLE)) return 0;
    const u32 menu = mem_r32(K_MENU);
    const u32 stream = mem_r32(menu + K_VOICE_STREAM_OVERRIDE)
        ? mem_r16(menu + K_VOICE_STREAM_OVERRIDE) : K_DEFAULT_VOICE_STREAM;
    const u32 request = briefing + K_VOICE_REQUEST;
    mem_w16(request, stream);
    for (size_t _i1 = 0; _i1 < 3; ++_i1) { const u32 field = ((const u32[]){2u, 4u, 6u})[_i1]; mem_w16(request + field, 0); }
    mem_w32(request + 8, 0);
    cd_request_stream(request, 1, 0);
    return 1;
}

/* 800F07B0 */
u32 o2_brief_voice_stop(void)
{
    
    GUEST_FRAME(frame, 24);
    if (!mem_r32(mem_r32(K_BRIEFING) + K_VOICE_AVAILABLE)) return 0;
    cd_reset(0, 0);
    return 1;
}

/* 800F59B4 */
u32 o2_sequence_tick(void)
{
    
    const u32 sequence = mem_r32(K_SEQUENCE);
    const u32 stage = mem_r8(sequence);
    const u32 time = mem_r16(sequence + K_SEQUENCE_TIME) + 1;
    mem_w16(sequence + K_SEQUENCE_TIME, time);
    if (((s16)(time)) < mem_r16s(K_SEQUENCE_DURATIONS + 2 * stage)) return 1;
    if (stage == 0) mem_w8(sequence, 1);
    else mem_w8(sequence + K_SEQUENCE_FINISHED, 1);
    const u32 current = mem_r32(K_SEQUENCE);
    mem_w16(current + K_SEQUENCE_TIME, 0);
    return current;
}

/* 800F5A24 */
u32 o2_sequence_seconds(void)
{
    
    const u32 sequence = mem_r32(K_SEQUENCE);
    if (!mem_r8(sequence)) return 0;
    const u32 seconds = mem_r16(mem_r32(G_SCENE) + 0x3BA) / 30;
    if (mem_r16s(sequence + 2) >= ((s32)(seconds))) return 0;
    const u32 time = mem_r16(sequence + 2) + 1;
    mem_w16(sequence + 2, time);
    return time;
}

/* 800F5AC4 */
u32 o2_sequence_reset(void)
{
    
    mem_w32(K_SEQUENCE_SOURCE, mem_r32(G_SCENE) + 0x3B8);
    for (u32 entry = 0; entry < 64; ++entry)
        mem_w8(mem_r32(K_SEQUENCE) + 0x13 + 4 * entry, 0);
    return 0;
}

/* 800FC854 */
u32 o2_panel_video_request(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 kReadyCallback = 0x800FC750u;
    mem_w32(FRAME_AT(frame, 16), kReadyCallback);
    const u32 panel = mem_r32(K_MOVIE_PANEL);
    return kcd_request_video(mem_r32(panel + 0x11058), mem_r32(panel + 0x11060), mem_r32(panel + 0x1105C), 0x1000, kReadyCallback);
}

/* 80102F5C */
u32 o2_aircraft_panel_centre(void)
{
    
    const u32 panel = mem_r32(K_AIRCRAFT_PANEL);
    const u32 bounds = mem_r32(panel + K_PANEL_BOUNDS);
    mem_w32(panel + 0x24, 0);
    mem_w32(panel + 0x20, ((u32)(mem_r16s(bounds + 6) - 128)) << 7);
    const u32 z = ((u32)(mem_r16s(bounds + 10) - 128)) << 7;
    mem_w32(panel + 0x28, z);
    return z;
}

/* 800F5FF8 */
u32 o2_sequence_clear_banks(void)
{
    
    for (size_t _i2 = 0; _i2 < 2; ++_i2) { const u32 bank = ((const u32[]){0x110u, 0x270u})[_i2]; for (u32 entry = 0; entry < 8; ++entry)
            for (size_t _i3 = 0; _i3 < 3; ++_i3) { const u32 field = ((const u32[]){41u, 40u, 0u})[_i3]; mem_w8(mem_r32(K_SEQUENCE) + bank + 44 * entry + field, 0); } }
    mem_w8(mem_r32(K_SEQUENCE) + 0x3D0, 0);
    const u32 sequence = mem_r32(K_SEQUENCE);
    mem_w8(sequence + 0x3D1, 0);
    return sequence;
}

/* 800FC5A8 */
u32 o2_panel_decoder_init(void)
{
    
    GUEST_FRAME(frame, 24);
    psx_dec_dct_reset(0);
    psx_dec_dct_out_callback(0x800FCB44u);
    dct_vlc_build(mem_r32(K_MOVIE_PANEL) + 0x50);
    mem_w8(mem_r32(K_MOVIE_PANEL) + 4, 0);
    mem_w8(mem_r32(K_MOVIE_PANEL) + 3, 1);
    return 1;
}

/* 800FEBB8 */
u32 o2_aircraft_label(u32 category, u32 aircraft, u32 mode, u32 variant)
{
    
    const u32 kAircraftLabels = 0x80111A54u;
    if (aircraft >= 37) aircraft = 0;
    const u32 record = kAircraftLabels + 12 * aircraft;
    if (mode == 0) {
        if (variant >= 4) variant = 0;
        return mem_r8(record + 4 + variant);
    }
    u32 label;
    if (category == 13) label = 8;
    else {
        const u32 primary = mem_r8(record + 1);
        if (variant == primary + 1) label = 6;
        else if (variant == primary) label = 7;
        else {
            if (variant >= 4) variant = 0;
            label = mem_r8(record + 8 + variant);
        }
    }
    return mode == 2 ? label + 6 : label;
}

/* 800F3218 */
u32 o2_hangar_sounds_restart(u32 pitchOffset)
{
    
    GUEST_FRAME(frame, 32);
    const u32 kSounds = 0x130, kFirstSound = 93;
    for (u32 voice = 0; voice < 5; ++voice)
        voice_release(mem_r32(mem_r32(K_MENU) + kSounds + 4 * voice));
    for (u32 voice = 0; voice < 5; ++voice) {
        const u32 handle = sound_play(kFirstSound + voice);
        mem_w32(mem_r32(K_MENU) + kSounds + 4 * voice, handle);
    }
    u32 result = 0;
    for (u32 voice = 0; voice < 5; ++voice) {
        const u32 pitch = (pitchOffset + ((u32)(((s16)(sound_def_8(kFirstSound + voice)))))) & 0xFFFF;
        result = voice_pitch(mem_r32(mem_r32(K_MENU) + kSounds + 4 * voice), ((s32)(pitch)));
    }
    return result;
}

/* 800F78B0 */
u32 o2_campaign_rank_mask(void)
{
    
    const u32 scene = mem_r32(G_SCENE);
    u32 mask = 15;
    for (u32 mission = 1; mission < 56; ++mission) {
        if (mission == 19 || mission == 49 || mission == 54) continue;
        u32 rank = mem_r8(scene + 0xC1C + mission);
        if (!rank) rank = 5;
        for (size_t _i4 = 0; _i4 < 2; ++_i4) { const u32 bank = ((const u32[]){0xC58u, 0xC94u})[_i4]; 
            const u32 candidate = mem_r8(scene + bank + mission);
            if (candidate && candidate < rank) rank = candidate;
         }
        if (rank == 5) return 0;
        if (rank >= 2) mask &= ~8u;
        if (rank >= 3) mask &= ~4u;
        if (rank >= 4) mask &= ~2u;
    }
    return mask;
}

/* 800FCA70 */
u32 o2_panel_strip_wait(u32 panel, u32 poll)
{
    
    GUEST_FRAME(frame, 8);
    const u32 kStripTimeout = 0x40000;
    mem_w32(FRAME_AT(frame, 0), kStripTimeout);
    if (poll || mem_r8(panel + 3)) return mem_r8(panel + 3);
    do {
        mem_w32(FRAME_AT(frame, 4), mem_r8(mem_r32(K_MOVIE_PANEL) + 4));
        mem_w32(FRAME_AT(frame, 0), mem_r32(FRAME_AT(frame, 0)) - 1);
        if (mem_r32s(FRAME_AT(frame, 0)) <= 0 || mem_r32(FRAME_AT(frame, 4))) {
            const u32 page = mem_r8(panel + 2) == 0 ? 1 : 0;
            mem_w8(panel + 3, 1);
            mem_w8(panel + 2, page);
            const u32 x = mem_r16(panel + 0x38 + 8 * page);
            const u32 y = mem_r16(panel + 0x3A + 8 * mem_r8(panel + 2));
            mem_w16(panel + 0x48, x);
            mem_w16(panel + 0x4A, y);
        }
    } while (!mem_r8(panel + 3));
    return mem_r8(panel + 3);
}

/* 800F0174 */
u32 o2_brief_picture_fade(u32 kind)
{
    
    GUEST_FRAME(frame, 24);
    for (u32 fade = 1; fade <= 5; ++fade) o2_fade_set(fade, 0, 0, 0);
    return kind >= 3 && kind <= 6 ? kind - 1 : 0;
}
