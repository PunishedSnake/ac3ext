/*
 * ports/lib/native.c - translated from upstream AC3-decomp engine/sim/game/ports/lib/native.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

u32 get_tpage(u32 tp, u32 abr, u32 x, u32 y)
{
    return (((tp & 3u) << 7) | ((abr & 3u) << 5) | ((y & 0x100u) >> 4) | ((x & 0x3FFu) >> 6) | ((y & 0x200u) << 2)) &
           0xFFFFu;
}

