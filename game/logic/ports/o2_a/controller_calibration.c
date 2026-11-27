/*
 * ports/o2_a/controller_calibration.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/controller_calibration.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DIALOG (0x80112DDCu)
#define K_MENU (0x80112DC4u)
#define K_SCREENS (0x80112DC0u)

#define K_STAGE (252)
#define K_HIGH_AXES (236)
#define K_LOW_AXES (240)
#define K_SHAPE (266)

static u32 dialog(void)
{ return mem_r32(K_DIALOG); }

static u32 scene(void)
{ return mem_r32(G_SCENE); }

static u32 flags(void)
{ return mem_r32(mem_r32(K_SCREENS) + 92); }

static s32 axisOffset(s32 axis, s32 extent)
{ return (axis - 128) * extent / 128; }

u32 o2_calibration_shape(u32 shape, u32 kind)
{
    const u32 packet = mem_r32(dialog() + 8), table = mem_r32(mem_r32(K_MENU) + 8);
    u32 next = packet;
    if (kind == 0) next = o2_line_double(shape, packet, table);
    if (kind == 1) next = o2_poly_g4(shape, packet, table);
    if (kind == 2) next = o2_triangle_gouraud(shape, packet, table);
    if (kind == 3) next = o2_polyline4_double(shape, packet, table);
    mem_w32(dialog() + 8, next);
    return next;
}

/* 800D91FC */
u32 o2_controller_thresholds(void)
{
    
    GUEST_FRAME(frame, 80);
    const u32 original = dialog(), shape = original + K_SHAPE, stage = mem_r32(original + K_STAGE);
    const s32 axis = mem_r16s(scene() + 100);
    const bool confirm = (mem_r32(scene() + 300) & 64) != 0;
    if (stage == 0) {
        mem_w32(FRAME_AT(frame, 32), axis >= 128 ? ((u32)(axisOffset(axis, 70))) : 0);
        mem_w32(FRAME_AT(frame, 36), axis >= 128 ? 0 : ((u32)(axisOffset(axis, 70))));
        if (confirm && axis >= 145) { sound_play(60); mem_w8(dialog() + 237, axis); mem_w32(dialog() + K_STAGE, 1); }
    } else if (stage == 1) {
        mem_w32(FRAME_AT(frame, 32), ((u32)(axisOffset(mem_r8(original + 237), 70))));
        mem_w32(FRAME_AT(frame, 36), axis >= 128 ? 0 : ((u32)(axisOffset(axis, 70))));
        if (confirm && axis < 112) { sound_play(60); mem_w8(dialog() + 241, axis); mem_w32(dialog() + K_STAGE, 2); }
    } else if (stage == 2) {
        mem_w32(FRAME_AT(frame, 32), ((u32)(axisOffset(mem_r8(original + 237), 70))));
        mem_w32(FRAME_AT(frame, 36), ((u32)(axisOffset(mem_r8(original + 241), 70))));
        if (confirm) {
            sound_play(60);
            const u32 target = scene() + 780;
            mem_w8(target + 4, mem_r8(dialog() + 241)); mem_w8(target + 5, mem_r8(scene() + 100)); mem_w8(target + 6, mem_r8(dialog() + 237));
            mem_w8(dialog(), 0); mem_w8(dialog() + 1, 0); o2_entry_reset(2, 0); o2_entry_enter(0, 1);
        }
    }
    mem_w8(flags() + 20, mem_r8(dialog() + K_STAGE) + 74);
    for (u32 channel = 0; channel < 3; ++channel) mem_w8(FRAME_AT(frame, 24 + channel), 128);
    typedef struct Line {
    u16 x0, y0, x1, y1;
} Line;
    const Line outlines[] = {
        {130,40,150,40}, {130,110,150,110}, {130,180,150,180}, {130,40,130,180}, {150,40,150,180},
        {170,40,190,40}, {170,110,190,110}, {170,180,190,180}, {170,40,170,180}, {190,40,190,180}
    };
    for (size_t _i1 = 0; _i1 < AC3_COUNT(outlines); ++_i1) { __auto_type line = (outlines)[_i1]; 
        mem_w16(FRAME_AT(frame, 16), line.x0); mem_w16(FRAME_AT(frame, 18), line.y0);
        mem_w16(FRAME_AT(frame, 20), line.x1); mem_w16(FRAME_AT(frame, 22), line.y1);
        o2_calibration_shape(FRAME_AT(frame, 16), 0);
     }
    const s32 right = mem_r32s(FRAME_AT(frame, 32)), left = mem_r32s(FRAME_AT(frame, 36));
    u32 bar(u32 x0, u32 x1, s32 offset) {
        mem_w16(shape, x0); mem_w16(shape + 2, 110); mem_w16(shape + 4, x1); mem_w16(shape + 6, 110);
        mem_w16(shape + 8, x0); mem_w16(shape + 10, ((u32)(110 + offset)));
        mem_w16(shape + 12, x1); mem_w16(shape + 14, ((u32)(110 + offset)));
        return o2_calibration_shape(shape, 1);
    }
    mem_w8(shape + 24, 64); mem_w8(shape + 26, 0); mem_w8(shape + 28, 64); mem_w8(shape + 30, 0);
    mem_w8(shape + 25, 55); mem_w8(shape + 29, 55);
    bar(130, 150, right); bar(130, 150, left); bar(170, 190, -left); bar(170, 190, -right);
    const s32 current = axisOffset(mem_r16s(scene() + 100), 70);
    u32 marker(u32 x, u32 tip, s32 offset) {
        mem_w16(shape, x); mem_w16(shape + 2, ((u32)(110 + offset)));
        mem_w16(shape + 4, tip); mem_w16(shape + 6, ((u32)(100 + offset)));
        mem_w16(shape + 8, tip); mem_w16(shape + 10, ((u32)(120 + offset)));
        return o2_calibration_shape(shape, 2);
    }
    marker(130, 120, current);
    return marker(190, 200, -current);
}

/* 800D9994 */
u32 o2_controller_extrema(void)
{
    
    GUEST_FRAME(frame, 80);
    const u32 original = dialog(), shape = original + K_SHAPE;
    for (u32 vertex = 0; vertex < 4; ++vertex) for (u32 channel = 0; channel < 3; ++channel) mem_w8(shape + 16 + 4 * vertex + channel, 128);
    void diamond(s32 centre, u32 xAxis, u32 yAxis) {
        const s32 x = axisOffset(mem_r16s(scene() + xAxis), 35), y = axisOffset(mem_r16s(scene() + yAxis), 70);
        const s32 points[] = {centre + x, 104 + y, centre + 3 + x, 110 + y, centre - 3 + x, 110 + y, centre + x, 116 + y};
        for (u32 i = 0; i < 8; ++i) mem_w16(shape + 2 * i, ((u32)(points[i])));
        o2_calibration_shape(shape, 1);
    }
    diamond(105, 104, 102); diamond(215, 100, 98);
    for (u32 i = 0; i < 4; ++i) {
        const s32 axis = mem_r16s(scene() + 98 + 2 * i);
        const u32 low = dialog() + K_LOW_AXES + i;
        if (axis < ((s32)(mem_r8(low)))) mem_w8(low, ((u32)(axis)));
        const u32 high = dialog() + K_HIGH_AXES + i;
        if (((s32)(mem_r8(high))) < axis) mem_w8(high, ((u32)(axis)));
    }
    mem_w8(shape + 16, 240); mem_w8(shape + 17, 110); mem_w8(shape + 18, 0);
    for (u32 vertex = 1; vertex < 3; ++vertex) {
        mem_w8(shape + 16 + 4 * vertex, 64); mem_w8(shape + 17 + 4 * vertex, 55); mem_w8(shape + 18 + 4 * vertex, 0);
    }
    typedef struct ExtremaPoint {
    u16 yField, xField;
} ExtremaPoint;
    const ExtremaPoint left[] = {{242,239}, {238,239}, {238,243}, {242,243}};
    const ExtremaPoint right[] = {{240,237}, {236,237}, {236,241}, {240,241}};
    void limitTriangle(u32 centre, u32 origin, ExtremaPoint point) {
        const u32 current = dialog(), y = 40 + mem_r8(current + point.yField) * 140 / 256;
        const u32 x = origin + mem_r8(current + point.xField) * 70 / 256;
        mem_w16(shape, centre); mem_w16(shape + 2, 110); mem_w16(shape + 4, centre); mem_w16(shape + 6, y);
        mem_w16(shape + 8, x); mem_w16(shape + 10, 110); o2_calibration_shape(shape, 2);
    }
    for (size_t _i2 = 0; _i2 < AC3_COUNT(left); ++_i2) { __auto_type point = (left)[_i2]; limitTriangle(105, 70, point); }
    for (size_t _i3 = 0; _i3 < AC3_COUNT(right); ++_i3) { __auto_type point = (right)[_i3]; limitTriangle(215, 180, point); }
    for (u32 channel = 0; channel < 3; ++channel) mem_w8(FRAME_AT(frame, 32 + channel), 128);
    mem_w8(FRAME_AT(frame, 35), 0); mem_w8(FRAME_AT(frame, 36), 0);
    const u16 outlines[][8] = {
        {105,40,140,110,105,180,70,110}, {105,180,105,40,70,110,140,110},
        {215,40,250,110,215,180,180,110}, {215,180,215,40,180,110,250,110}
    };
    for (size_t _i4 = 0; _i4 < AC3_COUNT(outlines); ++_i4) { __auto_type points = (outlines)[_i4]; 
        for (u32 i = 0; i < 8; ++i) mem_w16(FRAME_AT(frame, 16 + 2 * i), points[i]);
        o2_calibration_shape(FRAME_AT(frame, 16), 3);
     }
    const u32 current = dialog(), stage = mem_r32(current + K_STAGE);
    bool advance = false;
    if (stage == 0) advance = mem_r8(current + 240) < 64 && mem_r8(current + 242) < 64;
    if (stage == 1) advance = mem_r8(current + 236) >= 193 && mem_r8(current + 238) >= 193;
    if (stage == 2) advance = mem_r8(current + 241) < 64 && mem_r8(current + 243) < 64;
    if (stage == 3) advance = mem_r8(current + 237) >= 193 && mem_r8(current + 239) >= 193;
    if (advance) mem_w32(current + K_STAGE, stage + 1);
    if (stage == 4 && (mem_r32(scene() + 300) & 64)) {
        sound_play(60);
        const u32 target = scene() + 688;
        for (u32 i = 0; i < 4; ++i) {
            mem_w8(target + 4 * i, mem_r8(dialog() + K_LOW_AXES + i));
            mem_w8(target + 4 * i + 1, mem_r8(scene() + 98 + 2 * i));
            mem_w8(target + 4 * i + 2, mem_r8(dialog() + K_HIGH_AXES + i));
        }
        mem_w8(dialog(), 0); mem_w8(dialog() + 1, 0); o2_entry_reset(2, 0); o2_entry_enter(0, 1);
    }
    const u32 caption = mem_r8(dialog() + K_STAGE) + 69;
    mem_w8(flags() + 20, caption);
    return caption;
}

/* 800DA444 */
u32 o2_controller_calibration_tick(void)
{
    
    GUEST_FRAME(frame, 32);
    if (mem_r16s(dialog() + 12) == 1) o2_controller_thresholds();
    if (mem_r16s(dialog() + 12) == 3) o2_controller_extrema();
    const u32 state = scene(), previous = mem_r32(dialog() + 232);
    if (mem_r16s(state + 342) == 2 || mem_r32(state + 292) != previous) {
        mem_w8(dialog(), 1); const u32 current = dialog(); mem_w8(current + 1, 0); return current;
    }
    return previous;
}
