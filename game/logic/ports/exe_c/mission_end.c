/*
 * ports/exe_c/mission_end.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/mission_end.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_STATUS (0x800BD058u)
#define K_PHASE_KIND (0x800BCEA8u)

static u32 mission(void)
{ return mem_r32(G_MISSION); }

static u32 world(void)
{ return mem_r32(G_WORLD); }

static u32 scene(void)
{ return mem_r32(G_SCENE); }

/* 8005BC64 */
u32 mission_ending(u32 retainedPhrase)
{
    
    GUEST_FRAME(frame, 0x20);
    const u32 status = mem_r32(K_STATUS);
    if (mem_r8(mission() + 63) == 1 && (status & 0x6000u) && mem_r32s(world() + 12) < 16) {
        const u32 packet = noise_fade(mem_r32(world() + 16) + 8, mem_r32(world() + 20), ((s32)(4096u - (mem_r32(world() + 12) << 8))));
        mem_w32(world() + 20, packet);
    }
    if (mem_r32s(world() + 12) >= 61 && !radio_busy()) {
        if (status & 0x8000u) player_mode_800762D0();
        else player_mode_first_stage();
        u32 phrase = retainedPhrase;
        if (status & 0x300u) phrase = 11;
        else if (status & 0x400u) phrase = 19;
        else if (status & 0x800u) phrase = 29;
        else if (status & 0x2000u) phrase = 15;
        else if (status & 0x4000u) phrase = 27;
        else if (status & 0x1000u) phrase = 39;
        else if (status & 0x8000u) phrase = 45;
        message_show(phrase); request_exit(0x800u, mem_r32(world() + 8));
    }
    if (!(player_mode() & 0x7000u)) return 0;
    radio_stop(); mem_w8(mission() + 37, mem_r8(mission() + 40)); request_exit(0x2000u, 1);
    const u32 flags = mem_r32(scene()) | 0x10000000u;
    mem_w32(scene(), flags); return flags;
}

/* 8005BE0C */
u32 mission_end_transition(u32 retainedEvent, u32 retainedDelay)
{
    
    GUEST_FRAME(frame, 0x28);
    u32 mode = player_mode(), phrase = 255;
    const u32 variant = mem_r32(world() + 8);
    __auto_type handoff = [&] {
        radio_stop(); mem_w8(mission() + 37, mem_r8(mission() + 40));
        mem_w32(world() + 8, mem_r8(mission() + 40)); request_exit(0x2000u, 1);
        const u32 flags = mem_r32(scene()) | 0x10000000u;
        mem_w32(scene(), flags); return flags;
    };
    __auto_type animation = [&] {
        mem_w8(mission() + 49, 2); mem_w8(mission() + 48, 1);
        mem_w16(mission() + 50, 30); mem_w16(mission() + 26, 0);
    };
    __auto_type finish = [&] {
        wingmen_route_reset();
        if (mem_r8(mission() + 41)) sound_reset(); else snd_nothing_b();
        mission_end();
    };
    const u32 status = mem_r32(K_STATUS);
    if (variant & 2u) {
        if (mode & 0x7000u) return handoff();
        u32 event = retainedEvent, delay = retainedDelay;
        if (status & 0x300u) {
            phrase = 12; event = delay = 270;
            if (!mem_r32(world() + 12)) {
                voice_level(0, 0, 150); voice_level(1, 30, 150); voice_level(2, 20, 150);
            }
        } else if (status & 0x400u) { phrase = 20; event = delay = 360; }
        else if (status & 0x800u) { phrase = 43; event = delay = 360; }
        else if (status & 0x6000u) { phrase = 49; event = 0xFFFFFFFFu; delay = 120; }
        else if (status & 0x1000u) { phrase = 47; event = delay = 180; }
        else if (status & 0x8000u) { event = delay = 90; mode = 0x200; }
        if (mem_r32(world() + 12) == event) animation();
        if ((mode & 0x200u) && mem_r32s(world() + 12) > ((s32)(delay))
            && !radio_busy() && !mem_r8(mission() + 48)) finish();
    } else if (variant & 0x20u) {
        if (mode & 0x7000u) handoff();
        if (mem_r32(world() + 12) == 120) animation();
        if (mem_r32s(world() + 12) >= 120 && !radio_busy() && !mem_r8(mission() + 48)) finish();
    } else if (variant) {
        if (status & 0x300u) phrase = 41;
        else if (status & 0x400u) phrase = 42;
        else if (status & 0x800u) phrase = 44;
        else if (status & 0x1000u) phrase = 48;
        if (!mem_r32(world() + 12)) radio_stop();
        if (mem_r32s(world() + 12) >= 120) {
            wingmen_route_reset(); sound_reset(); radio_stop();
            mem_w8(mission() + 37, mem_r8(mission() + 40));
            request_exit(0x1000u, mem_r8(mission() + 40)); view_player();
        }
    } else if (mem_r32s(world() + 12) >= 150 && !radio_busy()) finish();
    if (!mem_r32(world() + 12) && phrase != 255) { message_show(phrase); return 0; }
    return 255;
}

/* 8005C270 */
u32 mission_end_dispatch(u32 retainedEvent, u32 retainedDelay)
{
    
    GUEST_FRAME(frame, 0x28);
    const u32 record = 0x800B1FC4u + 4 * mem_r32(K_PHASE_KIND);
    const u32 phase = mem_r32(world() + 4);
    if (phase == 0x400u) return mission_ending(retainedDelay);
    if (phase == 0x2000u) return mission_end_transition(retainedEvent, retainedDelay);
    if (phase == 0x1000u) return 0x1000u;
    const u32 mode = player_mode(), kind = mem_r8(record);
    const bool offer = kind == 2 || kind == 3 ||
        ((kind < 2 || kind == 4 || kind == 5 || kind == 6) && mem_r32s(world() + 12) < 300);
    if (kind != 7 && !(mode & 0x200u) && offer && !(mode & 0x40u)) {
        if (mem_r32(scene() + 300) & 0x40u) {
            player_mode_second_stage(); hud_message(9); rumble_clear();
            mem_w32(mission() + 20, 0); mem_w8(mission() + 28, 255);
        }
        if (mem_r32(world() + 12) & 0x10u) {
            mem_w32(FRAME_AT(frame, 0x10), 33536); mem_w32(FRAME_AT(frame, 0x14), 0x80024548u);
            const u32 first = text_line(mem_r32(world() + 16), mem_r32(world() + 20), 80, 208, 33536, 0x80024548u);
            mem_w32(world() + 20, first);
            mem_w32(FRAME_AT(frame, 0x10), 33536); mem_w32(FRAME_AT(frame, 0x14), 0x8002455Cu);
            const u32 second = text_line(mem_r32(world() + 16), mem_r32(world() + 20), 96, 216, 33536, 0x8002455Cu);
            mem_w32(world() + 20, second);
        }
    }
    if (mem_r32(world() + 12) == 3600) message_show(10);
    u32 queue(u32 outcome) { request_exit(0x2000u, outcome); return 0u; }
    if (mode & 0x7000u) return queue(1);
    if (mem_r32s(world() + 12) >= 5400) return queue(4);
    if (mode & 0x80u) return queue(2);
    if (mode & 0x100u) return queue(16);
    if (mode & 0x200u) return queue(0);
    if (mem_r8(record) != 7) return 7;
    if (mem_r16s(mission() + 8) >= 390) { queue(2); mem_w8(mission() + 47, 1); }
    if (mem_r16s(mission() + 8) < 0) { queue(32); mem_w8(mission() + 47, 0); }
    if (mem_r32(world() + 12) != 900) return 900;
    const bool success = mem_r8(mission() + 10) == 1;
    queue(success ? 2u : 32u); const u32 config = mission(); mem_w8(config + 47, success);
    return config;
}
