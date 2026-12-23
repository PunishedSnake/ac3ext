/*
 * ports/exe_c/unreached_helpers.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/unreached_helpers.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_STREAM_PLAYER (0x800BD054u)

#define K_MOVIE_OPTIONS (0x800BCDA0u)

/* 80058800 */
u32 stream_video_request(void)
{
    
    GUEST_FRAME(frame, 0x20);
    const u32 flags = mem_r32(mem_r32(K_MOVIE_OPTIONS) + 4) ? 0x3000 : 0x2000;
    const u32 player = mem_r32(K_STREAM_PLAYER);
    mem_w32(FRAME_AT(frame, 0x10), 0x80058854u);
    return kcd_request_video(mem_r32(player + 0xCC), mem_r32(player + 0xD4), mem_r32(player + 0xD0), flags, 0x80058854u);
}

/* 80058854 */
u32 stream_video_complete(void)
{
    
    mem_w8(mem_r32(K_STREAM_PLAYER) + 0xA0, 1);
    return 1;
}

/* 80058864 */
u32 stream_video_reset(void)
{
    
    GUEST_FRAME(frame, 0x18);
    cd_reset(0, 0);
    return 1;
}

/* 80058888 */
u32 stream_video_ready(void)
{
    
    return mem_r8(mem_r32(K_STREAM_PLAYER) + 0x9E) == 0;
}

/* 80069FC0 */
void weapon_unused_callback(void)
{
    
}
