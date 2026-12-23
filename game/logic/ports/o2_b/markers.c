/*
 * ports/o2_b/markers.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/markers.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/screen_draw.h"

#define K_SCREENS (0x80112DC0u)
#define K_MENU (0x80112DC4u)

#define K_TIMER (368)
#define K_STATE (370)
#define K_ROW (372)
#define K_BIT (374)

#define K_STAGING (112)
#define K_VISIBLE (240)

static u32 fade_value(u32 fade)
{
    return ((u32)(mem_r16s(mem_r32(mem_r32(K_SCREENS) + 80) + 2 * fade)));
}

/* 800E1258 */
u32 o2_marker_tick(void)
{
    
    GUEST_FRAME(frame, 24);
    u32 screens = mem_r32(K_SCREENS);
    const s32 state = mem_r16s(screens + K_STATE);
    if (state == 0 || state == 2) return 0;
    if (state == 1) {
        if (mem_r16s(screens + K_TIMER) < 120) mem_w16(screens + K_TIMER, mem_r16(screens + K_TIMER) + 1);
        else {
            mem_w16(screens + K_STATE, 2);
            o2_hangar_effect2_begin();
        }
    }
    screens = mem_r32(K_SCREENS);
    if (mem_r16s(screens + K_STATE) == 3) {
        if (mem_r16s(screens + K_TIMER) > 0) mem_w16(screens + K_TIMER, mem_r16(screens + K_TIMER) - 1);
        else mem_w16(screens + K_STATE, 0);
    }
    screens = mem_r32(K_SCREENS);
    const u32 flags = mem_r32(screens + 92);
    const bool visible = mem_r16s(screens + K_TIMER) >= 31;
    mem_w8(flags + 2, visible ? 1u : 0u);
    return visible ? 1u : flags;
}

/* 800E1334 */
u32 o2_marker_spread(void)
{
    
    GUEST_FRAME(frame, 8);
    const u32 screens = mem_r32(K_SCREENS);
    if (mem_r16s(screens + K_STATE) != 1) return 0;
    for (u32 row = 0; row < 32; ++row) {
        const u32 staging = screens + K_STAGING + 4 * row;
        const u32 visible = mem_r32(screens + K_VISIBLE + 4 * row);
        u32 previous = mem_r32(staging - 4), current = mem_r32(staging), next = mem_r32(staging + 4);
        current |= (visible << 1) | (visible >> 1);
        const u32 wide = visible | (visible << 1) | (visible >> 1);
        if (row & 1) {
            if (row < 31) next |= visible;
            if (row > 0) previous |= wide;
        } else {
            if (row < 31) next |= wide;
            if (row > 0) previous |= visible;
        }
        mem_w32(staging - 4, previous); mem_w32(staging, current); mem_w32(staging + 4, next);
    }
    const u32 updated = mem_r32(K_SCREENS);
    for (u32 row = 0; row < 32; ++row) {
        mem_w32(updated + K_VISIBLE + 4 * row, mem_r32(updated + K_VISIBLE + 4 * row) | mem_r32(updated + K_STAGING + 4 * row));
        mem_w32(updated + K_STAGING + 4 * row, 0);
    }
    return 0;
}

/* 800E14D0 */
void o2_marker_map_draw(void)
{
    const u32 screens = mem_r32(K_SCREENS), ot = o2_op_slot(mem_r32(mem_r32(K_MENU) + 8));
    void cell(u32 word, u32 x, u32 y, u32 w, u32 h, u32 u, u32 v, u32 clut, u32 page) {
        const u32 run = gr_pos();
        GsPoly *q = dr_poly(word);
        dr_corners(q, x, y, x + w, y + h);
        dr_image(q, u, v, u + (w == 8 ? 8 : 12), v + (w == 8 ? 12 : 20), clut, page);
        dr_put(ot, run);
    }
    const s32 row = mem_r16s(screens + K_ROW), bit = mem_r16s(screens + K_BIT);
    s32 pulse = 64 - mem_r32s(mem_r32(G_SCENE) + 32) % 128;
    if (pulse < 0) pulse = -pulse;
    cell(0x2C000000u | dr_grey((u32)(2 * pulse)), (u32)(150 + 5 * row), (u32)(190 + 10 * bit + 5 * ((row + 1) % 2)), 12, 20, 0xD4, 0x1B, 0x358, 7);
    const s32 timer = mem_r16s(screens + K_TIMER);
    const u32 colour = dr_grey((u32)(timer >= 31 ? 128 - (128 * (timer - 30)) / 90 : 128));
    for (u32 r = 0; r < 32; ++r) {
        const u32 cells = mem_r32(0x8010AD2Cu + 4 * r) & mem_r32(screens + K_VISIBLE + 4 * r);
        for (u32 b = 0; b < 32; ++b)
            if (cells & (1u << b)) cell(0x2E000000u | colour, 150 + 5 * r, 190 + 5 * ((r + 1) % 2) + 10 * b, 8, 12, 0xF0, 0x7E, 0x2D8, 0x47);
    }
}

/* 800E18B8 */
void o2_marker_grid_draw(void)
{
    
    GUEST_FRAME(frame, 40);
    const s32 value = ((s32)(fade_value(2)));
    const s32 state = o2_fade_state(2);
    if (state != 1 && state != 2 && state != 3) return;
    const bool full = state == 2;
    for (s32 i = 0; i < 17 && (full || i <= value); ++i) {
        s32 width = full ? 140 : 7 * (value - i);
        if (width >= 141) width = 140;
        mem_w32(FRAME_AT(frame, 16), 0);
        o2_menu_tile(168, ((u32)(258 + 9 * i)), ((u32)(((s16)(width)))), 2, 0);
    }
    s32 width = full ? 75 : (75 * value) / 17;
    if (width >= 76) width = 75;
    mem_w32(FRAME_AT(frame, 16), 0);
    o2_menu_tile(232, 160, ((u32)(((s16)(width)))), 2, 0);
    for (s32 i = 0; i < 16 && (full || i <= value); ++i) {
        s32 height = full ? 242 : (242 * (value - i)) / 20;
        if (height >= 243) height = 242;
        const u32 x = ((u32)(232 + 5 * i));
        o2_menu_line(x, 160, x, ((u32)(((s16)(height + 160)))));
    }
    s32 height = full ? 144 : (144 * value) / 17;
    if (height >= 145) height = 144;
    o2_menu_line(168, 258, 168, ((u32)(((s16)(height + 258)))));
}
