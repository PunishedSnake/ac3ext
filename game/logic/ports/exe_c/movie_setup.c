/*
 * ports/exe_c/movie_setup.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/movie_setup.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_STREAM_PLAYER (0x800BD054u)

#define K_VIDEO_WORK (0x800BD050u)

#define K_VIDEO_OPTIONS (0x800BCDA0u)

#define K_SAVED_IMAGES (0x800BCDB4u)

#define K_STREAM (204)
#define K_RING_BYTES (208)
#define K_RING (212)

#define K_DECODER_MODE (161)

#define K_RECORD_GROUPS (2)
#define K_RECORDS_PER_GROUP (5)
#define K_RECORD_STRIDE (14)

/* 800586AC */
u32 stream_player_reset(u32 configuration)
{
    
    const u32 player = mem_r32(K_STREAM_PLAYER);
    mem_w32(player + K_STREAM, mem_r32(configuration + 4));
    mem_w32(player + K_RING_BYTES, mem_r32(configuration + 8));
    mem_w32(player + K_RING, mem_r32(configuration + 12));
    mem_w8(player + K_DECODER_MODE, mem_r8(configuration));
    mem_w8(player + 158, 0); mem_w8(player + 159, 0); mem_w8(player + 160, 0);
    mem_w8(player + 10, 0); mem_w8(player + 1, 0);
    mem_w32(player + 12, 0); mem_w32(player + 4, 0);
    mem_w8(player, 0); mem_w8(player + 16, 0); mem_w16(player + 8, 0);
    for (u32 group = 0; group < K_RECORD_GROUPS; ++group) {
        for (u32 index = 0; index < K_RECORDS_PER_GROUP; ++index) {
            const u32 record = player + 18 + K_RECORD_STRIDE * (group * K_RECORDS_PER_GROUP + index);
            mem_w8(record, 0);
            mem_w16(record + 2, 0); mem_w16(record + 4, 0);
            for (u32 sector = 0; sector < 4; ++sector) mem_w16(record + 6 + 2 * sector, 0xFFFF);
        }
    }
    for (u32 index = 0; index < 40; ++index) mem_w8(player + 162 + index, 0);
    return 0;
}

/* 8005860C */
u32 stream_player_setup(u32 stream, u32 mode, u32 player, u32 bytes, u32 x0, u32 y0, u32 w0, u32 h0, u32 x1, u32 y1, u32 w1, u32 h1)
{
    
    GUEST_FRAME(frame, 0x38);
    mem_w32(K_STREAM_PLAYER, player);
    const u32 ring = player + 216, alignedBytes = (bytes + 3u) & ~3u;
    const u32 configuration = FRAME_AT(frame, 0x10);
    mem_w32(configuration, mode); mem_w32(configuration + 4, stream);
    mem_w32(configuration + 8, alignedBytes); mem_w32(configuration + 12, ring);
    mem_w16(FRAME_AT(frame, 0x20), x0); mem_w16(FRAME_AT(frame, 0x22), y0);
    mem_w16(FRAME_AT(frame, 0x24), w0); mem_w16(FRAME_AT(frame, 0x26), h0);
    mem_w16(FRAME_AT(frame, 0x28), x1); mem_w16(FRAME_AT(frame, 0x2A), y1);
    mem_w16(FRAME_AT(frame, 0x2C), w1); mem_w16(FRAME_AT(frame, 0x2E), h1);
    stream_player_reset(configuration);
    cd_reset(0, 0);
    return ring + alignedBytes;
}

/* 8005B5BC */
u32 video_restore_image(void)
{
    
    GUEST_FRAME(frame, 0x20);
    cd_reset(0, 0);
    const u32 rectangle = FRAME_AT(frame, 0x10);
    mem_w16(rectangle, 0); mem_w16(rectangle + 2, 0);
    mem_w16(rectangle + 4, 320); mem_w16(rectangle + 6, 480);
    psx_clear_image(rectangle, 0, 0, 0);
    psx_load_image(K_SAVED_IMAGES + 16, mem_r32(mem_r32(K_VIDEO_WORK) + 88));
    if (mem_r32(mem_r32(K_VIDEO_OPTIONS) + 4)) radio_face(255, 0, 0);
    return 1;
}

/* 8005B234 */
u32 video_restore_mission(void)
{
    
    GUEST_FRAME(frame, 0x20);
    cd_reset(0, 0);
    heap_set(mem_r32(mem_r32(G_WORLD) + 696));
    display_buffers_alloc_recorded(mem_r32(mem_r32(G_WORLD) + 696));
    const u32 rectangle = FRAME_AT(frame, 0x10);
    mem_w16(rectangle, 0); mem_w16(rectangle + 2, 0);
    mem_w16(rectangle + 4, 320); mem_w16(rectangle + 6, 480);
    psx_clear_image(rectangle, 0, 0, 0);
    psx_load_image(K_SAVED_IMAGES, mem_r32(mem_r32(K_VIDEO_WORK) + 88));
    psx_load_image(K_SAVED_IMAGES + 8, mem_r32(mem_r32(K_VIDEO_WORK) + 92));
    if (mem_r32(mem_r32(K_VIDEO_OPTIONS) + 4)) radio_face(255, 0, 0);
    mission_end();
    return 0;
}
