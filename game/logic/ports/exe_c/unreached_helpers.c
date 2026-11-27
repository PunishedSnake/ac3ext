/*
 * ports/exe_c/unreached_helpers.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/unreached_helpers.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_STREAM_PLAYER (0x800BD054u)

#define K_MOVIE_OPTIONS (0x800BCDA0u)

static void projectTriple(Gte* gte, u32 vertices)
{
    for (u32 vertex = 0; vertex < 3; ++vertex) gte_mtc2(2 * vertex, mem_r32(vertices + 4 * vertex));
    const u32 firstDepths = mem_r32(vertices + 12);
    gte_mtc2(5, mem_r32(vertices + 16));
    gte_mtc2(1, firstDepths); gte_mtc2(3, ((u32)(((s32)(firstDepths)) >> 16)));
    gte_op(0x280030u);
}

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

/* 800616B0 */
u32 terrain_project_model(u32 vertices, u32 origin, u32 output)
{
    
    gte_mtc2(0, mem_r32(origin)); gte_mtc2(1, mem_r32(origin + 4));
    gte_op(0x480012u);
    s32 remaining = mem_r32s(vertices);
    const u32 x = gte_mfc2(25), y = gte_mfc2(26), z = gte_mfc2(27);
    gte_ctc2(5, x); gte_ctc2(6, y); gte_ctc2(7, z);
    if (((s32)(z)) >= 28673) return 0;
    vertices += 4;
    u32 last = output;
    do {
        projectTriple(&(g_gte), vertices); vertices += 20;
        remaining = wrap_sub(remaining, 3);
        for (u32 i = 0; i < 3; ++i) {
            mem_w32(output + 16 * i, gte_mfc2(12 + i));
            mem_w32(output + 16 * i + 4, gte_mfc2(17 + i));
            mem_w32(output + 16 * i + 8, gte_mfc2(8));
        }
        last = output; output += 48;
    } while (remaining > 0);
    return last;
}

/* 80062828 */
u32 model_project_screens(u32 vertices, u32 work)
{
    
    s32 remaining = mem_r32s(vertices);
    vertices += 4;
    u32 screen = work, depth = work + 0x294, result;
    do {
        projectTriple(&(g_gte), vertices); vertices += 20;
        remaining = wrap_sub(remaining, 3);
        for (u32 i = 0; i < 3; ++i) mem_w32(screen + 4 * i, gte_mfc2(12 + i));
        for (u32 i = 0; i < 3; ++i) {
            result = gte_mfc2(17 + i); mem_w16(depth + 2 * i, result);
        }
        screen += 12; depth += 6;
    } while (remaining > 0);
    return result;
}

/* 80069018 */
u32 weapon_set_position(u32 weapon, u32 position)
{
    
    u32 value = 0;
    for (u32 axis = 0; axis < 3; ++axis) {
        value = mem_r32(position + 4 * axis); mem_w32(weapon + 0x48 + 4 * axis, value);
    }
    return value;
}

/* 80069FC0 */
void weapon_unused_callback(void)
{
    
}
