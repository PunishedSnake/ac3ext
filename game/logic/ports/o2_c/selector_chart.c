/*
 * ports/o2_c/selector_chart.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/selector_chart.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* (part of o2_selector_chart; the MODEL DISPLAY writes them as well, and has
 * models of over 99,999 kg, and some with no speed of their own) */
void o2x_measures_text(const s32 numbers[5])
{
    const s32 remaining = wrap_sub(25, o2_fade_value(1)), slide = wrap_neg(wrap_mul(wrap_mul(remaining, remaining), 325)) / 625;
    o2_text_font(7); o2_text_semi(0xFFFFFFFFu); o2_text_fold(1, 0, 1); o2_text_frame_mode(1);
    if (o2_flag_value(1) == 1) o2_text_rgb(225, 95, 10);
    else if (o2_flag_value(1) == 0) o2_text_rgb(229, 229, 213);
    static const u8 k_order[3] = { 1, 0, 2 };
    for (u32 line = 0; line < 3; ++line) {
        const s32 value = numbers[k_order[line]];
        o2_text_at(slide + (value >= 10000 ? 64 : 70), 258 + 11 * line);
        o2_text_printf(0x800CD384u, value / 100, 0, 0);
        o2_text_at(slide + 91, 258 + 11 * line);
        o2_text_printf_zero(0x800CD38Cu, value % 100, 0, 0);
    }
    o2_text_at(slide + (numbers[3] >= 100000 ? 64 : 70), 291); o2_text_printf(0x800CD390u, numbers[3], 0, 0);
    if (numbers[4]) { o2_text_at(slide + 60, 302); o2_text_printf(0x800CD390u, numbers[4], 0, 0); }
}

/* 800F7EA4 */
u32 o2_selector_chart(u32 packet)
{
    
    GUEST_FRAME(frame, 248);
    const u32 kSelector = 0x80112E10u, kMenu = 0x80112DC4u, kChartPoints = 0x8010EB24u;
    const u32 kLineColour = 64, kChartX = 236, kChartY = 308;
    const u32 selector = mem_r32(kSelector);
    if (!mem_r32(selector + 16)) return packet;
    const u32 specifications = mem_r32(selector + 8), previous = mem_r32(selector + 12);
    s32 fadeValue(u32 fade) { return o2_fade_value(fade); }
    s32 fade = fadeValue(6);
    if (fade > 20) fade = 20;
    const s32 remaining = wrap_sub(20, fade);
    s32 slide = wrap_mul(wrap_mul(remaining, remaining), 325) / 400;
    s32 ratings[5], numbers[5];
    const bool interpolate = o2_fade_state(2) == 1;
    if (interpolate) {
        mem_w8(FRAME_AT(frame, 16), mem_r8(specifications));
        for (u32 byte = 0; byte < 3; ++byte) mem_w8(FRAME_AT(frame, 34 + byte), mem_r8(specifications + 18 + byte));
        const s32 amount = fadeValue(2);
        for (u32 axis = 0; axis < 5; ++axis) {
            const s32 start = mem_r8(previous + 1 + axis), end = mem_r8(specifications + 1 + axis);
            ratings[axis] = wrap_add(wrap_mul(start, 25), wrap_mul(end - start, amount));
        }
        for (u32 field = 0; field < 5; ++field) {
            const u32 offsets[] = {6, 8, 10, 12, 16};
            const u32 offset = offsets[field];
            const s32 start = offset == 12 ? mem_r32s(previous + offset) : mem_r16s(previous + offset);
            const s32 end = offset == 12 ? mem_r32s(specifications + offset) : mem_r16s(specifications + offset);
            numbers[field] = wrap_add(start, wrap_mul(wrap_sub(end, start), amount) / 25);
        }
    } else {
        for (u32 axis = 0; axis < 5; ++axis) ratings[axis] = mem_r8(specifications + 1 + axis) * 25;
        numbers[0] = mem_r16s(specifications + 6); numbers[1] = mem_r16s(specifications + 8);
        numbers[2] = mem_r16s(specifications + 10); numbers[3] = mem_r32s(specifications + 12);
        numbers[4] = mem_r16s(specifications + 16);
    }
    mem_w32(FRAME_AT(frame, 136), ratings[0]); mem_w32(FRAME_AT(frame, 140), ratings[1]); mem_w32(FRAME_AT(frame, 144), ratings[4]);
    for (u32 field = 0; field < 5; ++field) mem_w32(FRAME_AT(frame, 148 + 4 * field), numbers[field]);
    const u32 vertices = FRAME_AT(frame, 40);
    mem_w16(vertices, mem_r16(kChartPoints) + kChartX); mem_w16(vertices + 2, mem_r16(kChartPoints + 2) + kChartY);
    const u32 pointForAxis[] = {1, 2, 4, 5, 3};
    for (u32 axis = 0; axis < 5; ++axis) {
        const u32 point = kChartPoints + 4 * pointForAxis[axis];
        const s32 rating = ((s16)(ratings[axis]));
        mem_w16(vertices + 8 + 8 * axis, wrap_mul(rating, mem_r16s(point)) / 375 + kChartX);
        mem_w16(vertices + 10 + 8 * axis, wrap_mul(rating, mem_r16s(point + 2)) / 375 + kChartY);
    }
    const u32 line = FRAME_AT(frame, 88);
    mem_w8(line + 8, kLineColour); mem_w8(line + 9, kLineColour); mem_w8(line + 10, kLineColour); mem_w8(line + 11, 0);
    void drawLine(u32 start, u32 end) {
        mem_w16(line, mem_r16(kChartPoints + 4 * start) + kChartX + ((u32)(slide)));
        mem_w16(line + 2, mem_r16(kChartPoints + 4 * start + 2) + kChartY);
        mem_w16(line + 4, mem_r16(kChartPoints + 4 * end) + kChartX + ((u32)(slide)));
        mem_w16(line + 6, mem_r16(kChartPoints + 4 * end + 2) + kChartY);
        packet = o2_line_double(line, packet, mem_r32(mem_r32(kMenu) + 8));
    }
    for (u32 point = 1; point <= 5; ++point) drawLine(0, point);
    for (u32 point = 1; point <= 5; ++point) drawLine(point, point % 5 + 1);
    if (mem_r32(mem_r32(kSelector) + 16) & 2) {
        const u32 triangle = FRAME_AT(frame, 104);
        for (u32 vertex = 0; vertex < 3; ++vertex) {
            mem_w8(triangle + 16 + 4 * vertex, 207); mem_w8(triangle + 17 + 4 * vertex, 139);
            mem_w8(triangle + 18 + 4 * vertex, 23);
        }
        mem_w8(triangle + 19, 0);
        const u32 triangles[][3] = {{0, 1, 2}, {0, 2, 5}, {0, 5, 3}, {0, 3, 4}, {0, 4, 1}};
        for (size_t _i1 = 0; _i1 < AC3_COUNT(triangles); ++_i1) { __auto_type points = (triangles)[_i1]; 
            for (u32 vertex = 0; vertex < 3; ++vertex) {
                const u32 point = vertices + 8 * points[vertex];
                mem_w16(triangle + 4 * vertex, mem_r16(point) + ((u32)(slide)));
                mem_w16(triangle + 4 * vertex + 2, mem_r16(point + 2));
            }
            packet = o2_triangle_gouraud(triangle, packet, mem_r32(mem_r32(kMenu) + 8));
         }
    }
    if (mem_r32(mem_r32(kSelector) + 16) & 1) {
        o2x_measures_text(numbers);
    }
    const u32 mode = o2_flag_value(1);
    o2_flag(6, mem_r8(specifications + 19)); o2_flag(1, 1);
    o2_flag(5, mem_r8(specifications + 18) + 3 * mode);
    return packet;
}
