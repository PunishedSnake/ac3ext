/*
 * ports/exe_c/movie_flow.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/movie_flow.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_WORK (0x800BD050u)
#define K_PLAYER (0x800BD054u)

#define K_OPTIONS (0x800BCDA0u)
#define K_VIDEO_TABLE (0x800BCD94u)

#define K_SAVED_RECTANGLE (0x800BCDACu)

#define K_DISPLAY (0x800BCE48u)

static void rectangle(u32 at, u32 height)
{
    mem_w16(at, 0); mem_w16(at + 2, 0); mem_w16(at + 4, 320); mem_w16(at + 6, height);
}

void movie_initialize(u32 saved, u32 clear, bool mission)
{
    const u32 work = mem_alloc(100);
    mem_w32(K_WORK, work);
    mem_w32(work + 4, mem_alloc(0x2000));
    mem_w32(work + 8, mem_alloc(0x2000));
    mem_w32(work, 0); mem_w16(work + 76, 320); mem_w16(work + 78, 480);
    if (mission) mem_w32(work + 96, 120);
    const u32 scene = mem_r32(G_SCENE);
    const u32 entry = mem_r32(K_VIDEO_TABLE) + 8 * mem_r8(scene + 936);
    mem_w32(work + 84, 0); mem_w32(work + 80, ((u32)(mem_r16s(entry))));
    mem_w32(saved, mem_r32(K_SAVED_RECTANGLE)); mem_w32(saved + 4, mem_r32(K_SAVED_RECTANGLE + 4));
    const u32 image = mem_alloc(10240);
    mem_w32(work + 88, image); psx_store_image(saved, image);
    if (mission) {
        mem_w16(saved, 768); mem_w16(saved + 2, 0); mem_w16(saved + 4, 256); mem_w16(saved + 6, 284);
        const u32 strips = mem_alloc(145408);
        mem_w32(work + 92, strips); psx_store_image(saved, strips);
    }
    rectangle(clear, mission ? 496 : 480);
    psx_clear_image(clear, 0, 0, 0);
    const bool captions = (mem_r8(scene + 924) & mem_r8(scene + 935)) && mem_r16s(entry + 2) == 1;
    mem_w32(mem_r32(K_OPTIONS) + 4, captions);
    if (captions) radio_face(10, 0, 0);
}

/* 800582F8 */
u32 movie_phase(void)
{
    
    GUEST_FRAME(frame, 0x48);
    const u32 work = mem_r32(K_WORK);
    switch (mem_r32(work)) {
    case 0: {
        const u32 player = mem_peek(0);
        for (u32 dimension = 0; dimension < 8; ++dimension)
            mem_w32(FRAME_AT(frame, 0x10 + 4 * dimension), ((u32)(mem_r16s(work + 60 + 2 * dimension))));
        stream_player_setup(mem_r32(work + 80), mem_r32(work + 84), player, 18368, mem_r32(FRAME_AT(frame, 0x10)), mem_r32(FRAME_AT(frame, 0x14)), mem_r32(FRAME_AT(frame, 0x18)), mem_r32(FRAME_AT(frame, 0x1C)), mem_r32(FRAME_AT(frame, 0x20)), mem_r32(FRAME_AT(frame, 0x24)), mem_r32(FRAME_AT(frame, 0x28)), mem_r32(FRAME_AT(frame, 0x2C)));
        stream_video_request(); mem_w32(mem_r32(K_WORK), 1); break;
    }
    case 1:
        if (!mem_r32(mem_r32(G_SCENE) + 4)) {
            mem_w32(mem_r32(G_SCENE) + 4, 0);
            if (movie_wait(1)) mem_w32(mem_r32(K_WORK), 2);
            else {
                const u32 timeout = mem_r32(mem_r32(K_WORK) + 96) - 1;
                mem_w32(mem_r32(K_WORK) + 96, timeout);
                if (((s32)(timeout)) <= 0) mem_w8(mem_r32(K_PLAYER) + 160, 1);
                if (mem_r8(mem_r32(K_PLAYER) + 160)) {
                    if (mem_r32(mem_r32(K_OPTIONS) + 4)) radio_face(255, 0, 0);
                    mem_w32(mem_r32(K_WORK), 3);
                }
            }
        }
        mem_w32(mem_r32(K_PLAYER) + 4, mem_r32(mem_r32(K_PLAYER) + 4) + 1); break;
    case 2:
        if (mem_r32(mem_r32(G_SCENE) + 300) & 0x40u) mem_w8(mem_r32(K_PLAYER) + 160, 1);
        if (movie_tick()) { mem_w32(mem_r32(K_WORK), 3); mem_w32(mem_r32(K_PLAYER) + 4, 0); }
        break;
    case 3:
        stream_video_reset(); stream_video_ready();
        rectangle(FRAME_AT(frame, 0x30), 480); psx_clear_image(FRAME_AT(frame, 0x30), 0, 0, 0);
        if (!mem_r32(mem_r32(G_SCENE) + 4)) mem_w32(mem_r32(K_WORK), 4);
        break;
    case 4:
        rectangle(FRAME_AT(frame, 0x38), 480); psx_clear_image(FRAME_AT(frame, 0x38), 0, 0, 0);
        mem_w32(mem_r32(K_WORK), 5); break;
    case 5: mem_w32(mem_r32(K_WORK), 6); break;
    case 6: {
        const u32 scene = mem_r32(G_SCENE), display = mem_r32(K_DISPLAY);
        mem_w32(scene, mem_r32(scene) & ~0x10000000u);
        const u32 flags = mem_r32(display);
        mem_w32(display + 20, 2); mem_w32(display + 4, 0); mem_w32(display, flags | 5);
        mem_w32(mem_r32(K_WORK), 7); break;
    }
    case 7: mem_w32(mem_r32(K_WORK), 8); break;
    case 8: mem_w32(mem_r32(K_WORK), 9); break;
    case 9: return 1;
    default: break;
    }
    return 0;
}

/* 8005AE8C */
u32 movie_mission_init(void)
{
    
    GUEST_FRAME(frame, 0x30);
    const u32 scene = mem_r32(G_SCENE);
    mem_w32(scene, mem_r32(scene) | 0x10000000u); mem_w32(mem_r32(K_DISPLAY) + 20, 0);
    heap_set(mem_r32(mem_r32(G_WORLD) + 696));
    const u32 display = mem_r32(K_DISPLAY);
    mem_w8(display + 16, 0); mem_w32(display + 4, 1); mem_w8(display + 17, 0); mem_w8(display + 18, 0);
    mem_w32(display, mem_r32(display) | 9);
    movie_initialize(FRAME_AT(frame, 0x10), FRAME_AT(frame, 0x18), true);
    const u32 video = mem_r8(scene + 936);
    const bool skip = mem_r16(scene + 940) && (video == 12 || video == 27);
    if (skip) {
        mem_w32(display + 20, 2); mem_w32(display + 4, 0);
        mem_w32(display, mem_r32(display) | 5);
    }
    request_exit(skip ? 0x80000u : 0x40000u, mem_r32(mem_r32(G_WORLD) + 8));
    return 0;
}

/* 8005B308 */
u32 movie_standalone_init(void)
{
    
    GUEST_FRAME(frame, 0x30);
    const u32 scene = mem_r32(G_SCENE);
    if (!mem_r32(scene + 4)) return 0;
    mem_w32(scene, mem_r32(scene) | 0x10000000u);
    const u32 display = mem_r32(K_DISPLAY);
    mem_w8(display + 16, 0); mem_w32(display + 20, 0); mem_w32(display + 4, 1);
    mem_w8(display + 17, 0); mem_w8(display + 18, 0); mem_w32(display, mem_r32(display) | 9);
    movie_initialize(FRAME_AT(frame, 0x10), FRAME_AT(frame, 0x18), false);
    return 0x4000000u;
}

/* 8005B124 */
u32 movie_mission_draw(void)
{
    
    GUEST_FRAME(frame, 0x18);
    const u32 mode = mem_r32(mem_r32(G_WORLD) + 4);
    if (mode == 0x20000u) return movie_mission_init();
    if (mode == 0x80000u) return video_restore_mission();
    const u32 field = mem_r32(mem_r32(G_SCENE) + 4), work = mem_r32(K_WORK);
    mem_w32(work + 56, work + 12 + 20 * field); mem_w32(work + 52, mem_r32(work + 4 + 4 * field));
    gpu_clear_otag_r(work + 12 + 20 * field, 5);
    if (movie_phase()) {
        const u32 world = mem_r32(G_WORLD);
        request_exit(0x80000u, mem_r32(world + 8)); return 0;
    }
    if (mem_r32(mem_r32(K_OPTIONS) + 4)) {
        const u32 packet = face_draw(mem_r32(mem_r32(K_WORK) + 56), mem_r32(mem_r32(K_WORK) + 52));
        mem_w32(mem_r32(K_WORK) + 52, packet);
    }
    psx_draw_otag(mem_r32(mem_r32(K_WORK) + 56) + 16); return 0;
}

/* 8005B4E4 */
u32 movie_standalone_draw(void)
{
    
    GUEST_FRAME(frame, 0x18);
    const u32 field = mem_r32(mem_r32(G_SCENE) + 4), work = mem_r32(K_WORK);
    mem_w32(work + 56, work + 12 + 20 * field); mem_w32(work + 52, mem_r32(work + 4 + 4 * field));
    gpu_clear_otag_r(work + 12 + 20 * field, 5);
    if (movie_phase()) {
        video_restore_image(); return mem_r32(mem_r32(G_SCENE) + 928) | 0x60000000u;
    }
    if (mem_r32(mem_r32(K_OPTIONS) + 4)) {
        const u32 packet = face_draw(mem_r32(mem_r32(K_WORK) + 56), mem_r32(mem_r32(K_WORK) + 52));
        mem_w32(mem_r32(K_WORK) + 52, packet);
    }
    psx_draw_otag(mem_r32(mem_r32(K_WORK) + 56) + 16); return 0;
}
