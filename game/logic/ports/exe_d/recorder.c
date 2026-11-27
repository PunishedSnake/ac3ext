/*
 * ports/exe_d/recorder.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_d/recorder.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 8007DBC4 */
u32 recorder_attach(u32 allocation)
{
    
    const u32 kRecorder = 0x800BD0B8u;
    const u32 kCapacity = 8272;
    const u32 kFoldClock = 4120;
    const u32 kSubject = 6220;
    const u32 recorder = mem_r32(allocation);
    const u32 buffer = mem_r32(allocation + 4);
    const s32 writeOffset = mem_r32s(recorder + 16);
    const u32 capacity = mem_r32(recorder + kCapacity) & ~3u;
    mem_w32(recorder + 4, buffer);
    const u32 base = mem_r32(recorder + 4);
    mem_w32(kRecorder, recorder);
    mem_w32(recorder + kFoldClock, 0);
    mem_w32(recorder + kSubject, 0xFFFFFFFFu);
    mem_w32(recorder + 8, buffer + capacity - 64);
    if (writeOffset >= 0) mem_w32(recorder + 16, base + ((u32)(writeOffset)));
    const s32 readOffset = mem_r32s(mem_r32(kRecorder) + 12);
    const u32 read = base + ((u32)(readOffset));
    if (readOffset >= 0) mem_w32(mem_r32(kRecorder) + 12, read);
    return read;
}
