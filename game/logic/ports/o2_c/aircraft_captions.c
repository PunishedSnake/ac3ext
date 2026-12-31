/*
 * ports/o2_c/aircraft_captions.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/aircraft_captions.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/screen_draw.h"

/* 80103854 */
u32 o2_aircraft_captions_draw(void)
{
    const u32 kPanel = 0x80112DACu, kMenu = 0x80112DC4u;
    const s32 newestState = o2_fade_state(2), firstState = o2_fade_state(3), secondState = o2_fade_state(4);
    const s32 firstTick = o2_fade_value(3), secondTick = o2_fade_value(4);
    const u32 ot = mem_r32(mem_r32(kMenu) + 8) + 4, panel = mem_r32(kPanel);
    const bool closing = mem_r8(panel + 0x9D6) != 0;
    const s32 count = mem_r8(panel + 0x9CE);
    /* up to two cards: an aircraft's picture and its name, sliding down as a newer one comes */
    struct { bool shown; s32 index, photoY, nameY; } card[2] = { { 0 } };
    void place(u32 k, s32 from, s32 slide, s32 photoY) {
        if (from < 0 || from >= 8) return;
        card[k].shown = true; card[k].index = from;
        card[k].photoY = wrap_add(slide, photoY); card[k].nameY = wrap_add(slide, photoY + 74);
    }
    if (count >= 2 || (count == 1 && newestState != 1)) {
        if (firstState == 0 || firstState == 2) place(0, count - 1, 0, 73);
        else place(0, count - 2, wrap_mul(firstTick, 107) / 30, 73);
    }
    if (count >= 3 || (count == 2 && firstState != 1)) {
        if (secondState == 0 || secondState == 2) place(1, count - 2, 0, 180);
        else place(1, count - 3, wrap_mul(secondTick, 311) / 30, 180);
    }
    put_mode(ot, 0, 0, 0);
    if (!closing) {
        for (u32 k = 0; k < 2; ++k) if (card[k].shown)
            put_sprite(ot, 0x66808080u, dr_pt(17, (u32)card[k].photoY),
                       dr_uv((u32)(card[k].index % 4 * 60), 187) | ((((u32)(card[k].index / 4 + 16)) << 6) | 27) << 16, dr_pt(60, 69));
        put_mode(ot, 0, 0, 0x4C);
        for (u32 k = 0; k < 2; ++k) if (card[k].shown)
            put_sprite(ot, 0x64808080u, dr_pt(17, (u32)card[k].nameY),
                       dr_uv((u32)(card[k].index % 4 * 56 + 32), 180) | ((((u32)(card[k].index / 4 + 51)) << 6) | 25) << 16, dr_pt(56, 12));
    }
    put_mode(ot, 0, 0, closing ? 0x4C : 0x0B);
    return 0;
}
