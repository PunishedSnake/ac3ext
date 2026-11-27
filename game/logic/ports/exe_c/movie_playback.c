/*
 * ports/exe_c/movie_playback.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/movie_playback.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_PLAYER (0x800BD054u)
#define K_WORK (0x800BD050u)

#define K_RECTANGLES (0x800C7800u)
#define K_PIXELS (0x800C78A0u)

static u32 cue(u32 player)
{ return player + 70 * mem_r8(player + 159) + 14 * mem_r8(player + 16); }

/* 80058938 */
u32 movie_poll(u32 player)
{
    
    GUEST_FRAME(frame, 0x28);
    if (kcd_ring_get(FRAME_AT(frame, 0x10), FRAME_AT(frame, 0x14))) return 0;
    const u32 data = mem_r32(FRAME_AT(frame, 0x10)), sector = mem_r32(FRAME_AT(frame, 0x14));
    if (!mem_r16(sector + 6)) mem_w8(player + 160, 1);
    const u32 header = mem_r8(sector + 12), event = header >> 4, encoding = header & 15u;
    const u32 firstFrame = mem_r8(sector + 13), strip = mem_r8(sector + 15), finalStrip = mem_r8(sector + 19) & 15u;
    if (strip >= 2) {
        for (u32 word = 573; word < 1125; ++word) mem_w32(data + 4 * word, mem_r32(data + 4 * (word + 1)));
    } else {
        for (u32 index = 0; index < 256; ++index) {
            const u32 color = data + 20 + 2 * index;
            if (mem_r16(color)) mem_w16(color, mem_r16(color) | 0x8000u);
        }
    }
    if (strip == finalStrip + 15) {
        mem_w8(player + 158, mem_r8(player + 158) == 0);
        if (firstFrame == 1) mem_w8(player + 158, 0);
        for (u32 index = 0; index < 5; ++index) {
            __auto_type record = [&] { return player + 70 * mem_r8(player + 158) + 14 * index; };
            mem_w8(record() + 18, 0);
            mem_w16(record() + 20, 0xFFFF); mem_w16(record() + 22, 0xFFFF);
            for (u32 parameter = 0; parameter < 4; ++parameter) mem_w16(record() + 24 + 2 * parameter, 0);
        }
    }
    if (strip >= 2 && strip <= 17) {
        const u32 palette = mem_r8(sector + 19) >> 4;
        mem_w8(player + 20 * mem_r8(player + 158) + 179 - strip, palette);
        if (strip <= 5) mem_w8(player + 20 * mem_r8(player + 158) + 183 - strip, mem_r8(sector + 19) >> 4);
    }
    const u32 cueHeader = mem_r8(sector + 16), cueIndex = cueHeader >> 4;
    if ((cueHeader & 15u) == 1) {
        __auto_type record = [&] { return player + 70 * mem_r8(player + 158) + 14 * cueIndex; };
        mem_w8(record() + 18, mem_r8(sector + 17) & 15u);
        mem_w16(record() + 20, mem_r16(sector + 20));
        mem_w16(record() + 22, mem_r16(sector + 22));
        for (u32 parameter = 0; parameter < 4; ++parameter)
            mem_w16(record() + 24 + 2 * parameter, mem_r16(sector + 24 + 2 * parameter));
    }
    if (!encoding) {
        const u32 rectangle = K_RECTANGLES + 8 * strip;
        if (strip < 2) {
            mem_w16(rectangle, 768); mem_w16(rectangle + 4, 256); mem_w16(rectangle + 6, 1);
            const u32 bank = mem_r8(player + 158);
            if (strip == 0) mem_w16(K_RECTANGLES + 2, bank ? 283 : 281);
            else mem_w16(K_RECTANGLES + 10, bank ? 282 : 280);
        } else {
            const s32 column = ((s32)(strip)) - 2, band = column / 4;
            mem_w16(rectangle, (mem_r8(player + 158) ? 896u : 768u) - 32u * ((u32)(column % 4 - 3)));
            mem_w16(rectangle + 2, ((u32)(-70 * (band - 3))));
            mem_w16(rectangle + 4, 32); mem_w16(rectangle + 6, 70);
        }
        mem_w32(K_PIXELS + 4 * strip, data + 20);
        psx_load_image(rectangle, data + 20);
    }
    if (event == 1) mem_w8(player, firstFrame == 1 ? 2u : 1u);
    kcd_ring_free(sector);
    return 1;
}

/* 8005889C */
u32 movie_wait(u32 once)
{
    
    GUEST_FRAME(frame, 0x20);
    if (once) return movie_poll(mem_r32(K_PLAYER)) != 0;
    mem_w32(FRAME_AT(frame, 0x10), 120);
    while (!movie_poll(mem_r32(K_PLAYER))) {
        kcd_pump();
        psx_vsync(0);
        const s32 remaining = wrap_sub(mem_r32s(FRAME_AT(frame, 0x10)), 1);
        mem_w32(FRAME_AT(frame, 0x10), ((u32)(remaining)));
        if (remaining < 0) { mem_w8(mem_r32(K_PLAYER) + 160, 1); break; }
    }
    return 1;
}

/* 800592E0 */
u32 movie_draw_cues(u32 player, u32 packet, u32 ot)
{
    
    GUEST_FRAME(frame, 0x20);
    u32 record = cue(player);
    if (mem_r32s(player + 4) == mem_r16s(record + 22) + mem_r16s(record + 30)) {
        mem_w8(player + 10, 0); mem_w32(player + 12, 0);
        mem_w8(player + 16, mem_r8(player + 16) + 1u);
    }
    record = cue(player);
    if (mem_r32s(player + 4) == mem_r16s(record + 20)) {
        mem_w32(player + 12, 0); mem_w8(player + 10, mem_r8(record + 18));
    }
    const u32 effect = mem_r8(player + 10);
    switch (effect) {
    case 0: packet = movie_draw_bank(player, packet, ot); break;
    case 1: packet = movie_draw_crossfade(player, movie_draw_bank(player, packet, ot), ot); break;
    case 2: case 3: case 4: case 5: packet = movie_draw_fade(player, movie_draw_bank(player, packet, ot), ot); break;
    case 6: packet = movie_draw_zoom(player, packet, ot); break;
    case 7: packet = movie_draw_shrink(player, packet, ot); break;
    case 8: case 9: packet = movie_draw_bank(player, packet, ot); break;
    default: break;
    }
    if (effect >= 1 && effect <= 9) mem_w32(player + 12, mem_r32(player + 12) + 1u);
    return movie_draw_border(packet, ot);
}

/* 8005911C */
u32 movie_tick(void)
{
    
    GUEST_FRAME(frame, 0x20);
    const u32 player = mem_r32(K_PLAYER);
    if (mem_r8(player)) {
        if (mem_r8(player) == 1) { mem_w8(player + 159, mem_r8(player + 159) ^ 1u); mem_w16(player + 8, mem_r16(player + 8) + 1u); }
        else { mem_w8(player + 159, 0); mem_w16(player + 8, 0); mem_w8(player + 1, 1); }
        mem_w8(player, 0); mem_w8(player + 16, 0); mem_w32(player + 4, 0); mem_w8(player + 10, 0);
    }
    u32 packet;
    if (mem_r8(player + 1) == 1) {
        packet = movie_draw_cues(player, mem_r32(mem_r32(K_WORK) + 52), mem_r32(mem_r32(K_WORK) + 56));
    } else {
        mem_w32(FRAME_AT(frame, 0x10), mem_r32(0x800BCDA4u)); mem_w32(FRAME_AT(frame, 0x14), mem_r32(0x800BCDA8u));
        const u32 age = mem_r32(player + 4);
        if (age - 30u < 181u) {
            s32 alpha = age - 30u < 64u ? 4096 - ((s32)((age - 30u) << 6)) :
                age - 94u < 52u ? 0 : age - 146u < 64u ? ((s32)((age - 146u) << 6)) : 4096;
            if (alpha < 0) alpha = 0;
            mem_w32(mem_r32(K_WORK) + 52, noise_rect_0(mem_r32(mem_r32(K_WORK) + 56) + 12, mem_r32(mem_r32(K_WORK) + 52), FRAME_AT(frame, 0x10), ((u32)(alpha))));
        }
        packet = movie_draw_border(mem_r32(mem_r32(K_WORK) + 52), mem_r32(mem_r32(K_WORK) + 56));
    }
    mem_w32(mem_r32(K_WORK) + 52, packet);
    movie_poll(mem_r32(K_PLAYER));
    const u32 finished = mem_r8(mem_r32(K_PLAYER) + 160) == 1;
    mem_w32(mem_r32(K_PLAYER) + 4, mem_r32(mem_r32(K_PLAYER) + 4) + 1u);
    return finished;
}
