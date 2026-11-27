/*
 * ports/o2_b/brief_lines.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/brief_lines.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_BRIEFING (0x80112DB0u)
#define K_MENU (0x80112DC4u)

#define K_STATE (134)
#define K_TIMER (16)
#define K_LAYOUT (40)

static s32 narrow(s32 value)
{ return ((s16)(value)); }

/* 800EE9E4 */
void o2_brief_lines(void)
{
    
    GUEST_FRAME(frame, 112);
    const s32 state = mem_r16s(mem_r32(K_MENU) + K_STATE);
    if ((state >= 0 && state < 3) || state == 15) return;
    bool settled(void) {
        const u32 phase = mem_r16(mem_r32(K_MENU) + K_STATE);
        return phase - 5u < 9u;
    }
    s32 timer(void) { return mem_r32s(mem_r32(K_BRIEFING) + K_TIMER); }
    void tile(s32 x, s32 y, s32 width) {
        mem_w32(FRAME_AT(frame, 16), 0);
        o2_menu_tile(((u32)(x)), ((u32)(y)), ((u32)(width)), 2, 0);
    }
    void line(s32 x, s32 y0, s32 y1) {
        o2_menu_line(((u32)(x)), ((u32)(y0)), ((u32)(x)), ((u32)(y1)));
    }
    if (!settled() && timer() < 23) {
        const s32 width = 160 * timer() / 23;
        tile(160 - width, 240, width);
        tile(160, 240, 160 * timer() / 23);
        line(160, 240 - 240 * timer() / 23, 240);
        line(160, 240, 240 + 240 * timer() / 23);
    } else {
        tile(0, 240, 160); tile(160, 240, 160);
        line(160, 0, 240); line(160, 240, 480);
    }
    if (mem_r32(mem_r32(K_BRIEFING) + K_LAYOUT) == 1) {
        if (!settled() && timer() < 11) {
            const s32 width = narrow(120 * timer() / 11), height = narrow(160 * timer() / 11);
            tile(140 - width, 220, width); tile(180, 220, width);
            tile(140 - width, 260, width); tile(180, 260, width);
            line(140, 220 - height, 220); line(180, 220 - height, 220);
            line(140, 260, 260 + height); line(180, 260, 260 + height);
        } else if (!settled() && timer() < 23) {
            const s32 height = narrow(160 * (timer() - 11) / 12);
            const s32 width = narrow(10 * (timer() - 11));
            tile(20, 220, 120); tile(180, 220, 120);
            tile(20, 260, 120); tile(180, 260, 120);
            line(140, 60, 220); line(180, 60, 220);
            line(140, 260, 420); line(180, 260, 420);
            tile(140 - width, 60, width); tile(180, 60, width);
            tile(140 - width, 420, width); tile(180, 420, width);
            line(20, 220 - height, 220); line(300, 220 - height, 220);
            line(20, 260, 260 + height); line(300, 260, 260 + height);
        } else {
            tile(20, 220, 120); tile(180, 220, 120);
            tile(20, 260, 120); tile(180, 260, 120);
            line(140, 60, 220); line(180, 60, 220);
            line(140, 260, 420); line(180, 260, 420);
            tile(20, 60, 120); tile(180, 60, 120);
            tile(20, 420, 120); tile(180, 420, 120);
            line(20, 60, 220); line(300, 60, 220);
            line(20, 260, 420); line(300, 260, 420);
        }
    }
    if (mem_r32(mem_r32(K_BRIEFING) + K_LAYOUT) != 0) return;
    if (!settled() && timer() < 7) {
        const s32 width = 80 * timer() / 7;
        tile(160 - width, 290, width); tile(160, 290, 80 * timer() / 7);
    } else { tile(80, 290, 80); tile(160, 290, 80); }
    if (settled() || timer() >= 30) {
        tile(80, 73, 80); tile(160, 73, 80);
    } else if (timer() >= 23) {
        tile(80, 73, 80 * (timer() - 23) / 7);
        const s32 width = 80 * (timer() - 23) / 7;
        tile(240 - width, 73, width);
    }
    const s32 count = settled() ? 16 : timer() < 7 ? 0 : timer() < 23 ? timer() - 7 : 16;
    mem_w32(FRAME_AT(frame, 24), ((u32)(count)));
    mem_w16(FRAME_AT(frame, 40), 80); mem_w16(FRAME_AT(frame, 56), 80);
    mem_w16(FRAME_AT(frame, 64), 291);
    mem_w16(FRAME_AT(frame, 32), 240); mem_w16(FRAME_AT(frame, 48), 240);
    mem_w32(FRAME_AT(frame, 28), 1);
    s32 lowerY = 290;
    for (s32 segment = 1; segment <= count; ++segment) {
        const s32 angle = 3072 - 128 * segment;
        const s32 radiusX = 54 * rcos(angle) / 4096;
        const s32 radiusY = 108 * rsin(angle) / 4096;
        const s32 x = narrow(radiusX), y = 182 - narrow(radiusY);
        o2_menu_line(((u32)(mem_r16s(FRAME_AT(frame, 40)))), ((u32)(narrow(lowerY))), ((u32)(80 + x)), ((u32)(y)));
        o2_menu_line(((u32)(mem_r16s(FRAME_AT(frame, 32)))), ((u32)(narrow(lowerY))), ((u32)(240 - x)), ((u32)(y)));
        mem_w16(FRAME_AT(frame, 40), ((u32)(80 + radiusX)));
        mem_w16(FRAME_AT(frame, 32), ((u32)(240 - radiusX)));
        lowerY = 182 - radiusY;
        const s32 upperRadius = 109 * rsin(angle) / 4096;
        const s32 upperY = 182 - narrow(upperRadius);
        const s32 previousY = mem_r16s(FRAME_AT(frame, 64));
        o2_menu_line(((u32)(mem_r16s(FRAME_AT(frame, 56)))), ((u32)(previousY)), ((u32)(80 + x)), ((u32)(upperY)));
        o2_menu_line(((u32)(mem_r16s(FRAME_AT(frame, 48)))), ((u32)(previousY)), ((u32)(240 - x)), ((u32)(upperY)));
        mem_w16(FRAME_AT(frame, 56), ((u32)(80 + radiusX)));
        mem_w16(FRAME_AT(frame, 48), ((u32)(240 - radiusX)));
        mem_w16(FRAME_AT(frame, 64), ((u32)(182 - upperRadius)));
        mem_w32(FRAME_AT(frame, 28), ((u32)(segment + 1)));
    }
}
