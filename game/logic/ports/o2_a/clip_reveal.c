/*
 * ports/o2_a/clip_reveal.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/clip_reveal.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 800DF2E8 */
bool o2_clip_reveal_width(void)
{
    
    GUEST_FRAME(frame, 8);
    const u32 kScreens = 0x80112DC0u, G_SCRATCH = 0x80112DB4u;
    const u32 screens = mem_r32(kScreens), initial = mem_r32(screens + 60);
    const u32 fade = ((u32)(mem_r16s(initial + 12)));
    const s32 value = mem_r16s(mem_r32(screens + 80) + 2 * fade);
    mem_w32(FRAME_AT(frame, 0), mem_r16(initial + 4) | (((u32)(mem_r16s(initial + 6))) << 16));
    mem_w32(FRAME_AT(frame, 4), mem_r16(mem_r32(screens + 60) + 8));
    const u32 clip = mem_r32(screens + 60), scratch = mem_r32(G_SCRATCH);
    const s32 state = mem_r16s(mem_r32(screens + 88) + 2 * ((u32)(mem_r16s(clip + 12))));
    if (state == 0) return false;
    if (state == 2) return true;
    const s32 start = mem_r16s(FRAME_AT(frame, 0)), end = mem_r16s(FRAME_AT(frame, 2));
    if (value < start) return false;
    if (value >= end) return true;
    const u32 distance = ((u32)(mem_r16s(scratch) - mem_r16s(clip)));
    const s32 product = ((s32)(distance * ((u32)(value - start))));
    mem_w16(scratch, mem_r16(clip) + ((u32)(product / (end - start))));
    const s32 nextStart = mem_r16s(FRAME_AT(frame, 0)), nextEnd = mem_r16s(FRAME_AT(frame, 2));
    const s32 widthProduct = ((s32)(((u32)(mem_r16s(scratch + 4))) * ((u32)(value - nextStart))));
    const s32 duration = nextEnd - nextStart;
    if (!duration) unported(0x800DF42Cu, "zero duration in horizontal clip reveal");
    if (duration == -1 && widthProduct == (-2147483647 - 1))
        unported(0x800DF444u, "overflow in horizontal clip reveal");
    mem_w16(scratch + 4, ((u32)(widthProduct / duration)));
    return true;
}
