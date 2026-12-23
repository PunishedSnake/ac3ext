/*
 * ports/o2_b/brief_panels.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/brief_panels.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "brief_quads.h"

#define K_BRIEFING (0x80112DB0u)
#define K_MENU (0x80112DC4u)

#define K_PANEL_TABLE (1324)
#define K_PANEL_BYTES (160)

#define K_KIND (0)
#define K_BEGIN (2)
#define K_MIDDLE (4)
#define K_END (6)

#define K_START_RECT (8)
#define K_END_RECT (16)

enum PanelKind { kHidden, kHorizontalThenVertical, kStatic,
                      kInterpolateRect, kVerticalThenHorizontal, kFlipbook };

/* 800EF4F4 */
u32 o2_brief_panels(u32 previousResult)
{
    
    GUEST_FRAME(frame, 32);
    const u32 ot = mem_r32(mem_r32(K_MENU) + 8);
    for (u32 index = 0; index < 16; ++index) {
        const u32 briefing = mem_r32(K_BRIEFING);
        const u32 record = briefing + K_PANEL_TABLE + K_PANEL_BYTES * index;
        const s32 kind = mem_r16s(record + K_KIND);
        if (kind <= kHidden || kind > kFlipbook) continue;
        void show(s32 x, s32 y, s32 w, s32 h) {
            const GsPoly *kept = brief_panel(index);
            if (!kept->op) return;                /* (no image given to it yet) */
            const u32 run = gr_pos();
            GsPoly *q = dr_poly((u32)kept->op << 24);
            *q = *kept;
            q->n = 4;
            dr_corners(q, (u32)x, (u32)y, (u32)(x + w), (u32)(y + h));
            dr_put(ot, run);
        }
    s32 rect(u32 offset, u32 field) { return ((s32)(mem_r16(record + offset + 2 * field))); }
    s32 interpolate(u32 field, s32 now, s32 from, s32 until) {
            const s32 start = mem_r16s(record + K_START_RECT + 2 * field);
            const s32 finish = mem_r16s(record + K_END_RECT + 2 * field);
            const s32 product = (finish - start) * (now - from);
            const s32 divisor = until - from;
            if (!divisor) {
                unported(0x800EF4F4u, "zero panel interpolation interval");
                return ((s32)(mem_r16(record + K_START_RECT + 2 * field))) + (product >= 0 ? -1 : 1);
            }
            if (product == ((s32)(0x80000000u)) && divisor == -1) {
                unported(0x800EF4F4u, "overflowing panel interpolation");
                return ((s32)(mem_r16(record + K_START_RECT + 2 * field))) + product;
            }
            return ((s32)(mem_r16(record + K_START_RECT + 2 * field))) + product / divisor;
        }
        if (kind == kFlipbook) {
            const s32 delay = mem_r16s(record + 26), elapsed = mem_r16s(record + 30);
            if (elapsed < delay) mem_w16(record + 30, mem_r16(record + 30) + 1);
            else {
                mem_w16(record + 28, mem_r16(record + 28) + 1);
                const s32 frames = mem_r16s(record + 24);
                mem_w16(record + 30, 0);
                if (mem_r16s(record + 28) >= frames) mem_w16(record + 28, 0);
            }
            const u32 updated = mem_r32(K_BRIEFING) + K_PANEL_TABLE + K_PANEL_BYTES * index;
            const u32 cel = updated + 32 + 16 * ((u32)(mem_r16s(updated + 28)));
            brief_panel_cel(brief_panel(index), cel);
            show(mem_r16(updated + K_START_RECT), mem_r16(updated + K_START_RECT + 2), mem_r16(updated + K_START_RECT + 4), mem_r16(updated + K_START_RECT + 6));
            continue;
        }
        if (kind == kStatic) {
            show(rect(K_END_RECT, 0), rect(K_END_RECT, 1), rect(K_END_RECT, 2), rect(K_END_RECT, 3));
            continue;
        }
        const s32 now = mem_r32s(mem_r32(K_BRIEFING) + 16);
        const s32 begin = mem_r16s(record + K_BEGIN), middle = mem_r16s(record + K_MIDDLE), end = mem_r16s(record + K_END);
        if (now < begin) continue;
        if (now >= end) {
            show(rect(K_END_RECT, 0), rect(K_END_RECT, 1), rect(K_END_RECT, 2), rect(K_END_RECT, 3));
            mem_w16(record + K_KIND, kind == kVerticalThenHorizontal ? kHidden : kStatic);
            continue;
        }
        s32 x, y, w, h;
        if (kind == kInterpolateRect) {
            x = interpolate(0, now, begin, end); y = interpolate(1, now, begin, end);
            w = interpolate(2, now, begin, end); h = interpolate(3, now, begin, end);
        } else {
            const bool horizontal = kind == kHorizontalThenVertical ? now < middle : now >= middle;
            const s32 from = now < middle ? begin : middle, until = now < middle ? middle : end;
            if (horizontal) {
                x = interpolate(0, now, from, until); w = interpolate(2, now, from, until);
                y = rect(kind == kHorizontalThenVertical ? K_START_RECT : K_END_RECT, 1); h = 2;
            } else {
                x = rect(kind == kHorizontalThenVertical ? K_END_RECT : K_START_RECT, 0);
                w = rect(kind == kHorizontalThenVertical ? K_END_RECT : K_START_RECT, 2);
                y = interpolate(1, now, from, until); h = interpolate(3, now, from, until);
            }
        }
        show(x, y, w, h);
    }
    const u32 briefing = mem_r32(K_BRIEFING), mode = mem_r32(briefing + 3896);
    if (mode == 1) {
        const u32 done = o2_image_frame(mem_r32(mem_r32(K_MENU) + 8) + 8, briefing + 3904);
        const u32 current = mem_r32(mem_r32(K_BRIEFING) + 6300);
        const u32 mission = ((u32)(mem_r16s(current)));
        if (!mem_r8(0x8010B400u + 8 * mission + 6)) o2_brief_progress_draw();
        return done;
    }
    return mode == 2 ? 2u : previousResult;
}
