/*
 * flow/display.c - display buffers, ordering tables and display changes.
 *
 * Ported from upstream AC3-decomp (sim/game/main_loop.cpp, frame.cpp).
 * Original functions (ACE3.BIN, JP v1.1) are named at each definition.
 */
#include "flow/display.h"
#include <string.h>

#include "core/guest.h"
#include "core/mem.h"
#include "core/stack.h"
#include "flow/scene.h"
#include "logic/draw.h"

/* ---- display change requests (G_DISPLAY_REQUESTS) ------------------------ */
#define REQ_FLAGS        0
#define REQ_MODE         4    /* 0: two buffers, 1: one buffer */
#define REQ_SCREEN_X     8    /* display position, copied to the DISPENVs */
#define REQ_SCREEN_Y    12
#define REQ_CLEAR_RGB   16    /* background colour: r, g, b bytes */
#define REQ_VSYNC       20    /* VSync interval used at frame end */
#define REQ_DISPENV     24    /* a caller-supplied DISPENV */
#define REQ_DRAWENV     44    /* a caller-supplied DRAWENV */

#define REQ_USE_DRAWENVS     0x01u  /* select the standard DRAWENVs for REQ_MODE */
#define REQ_SET_POSITION     0x02u  /* copy REQ_SCREEN_X/Y into the DISPENVs */
#define REQ_CLEAR_OFF        0x04u  /* stop clearing the background */
#define REQ_CLEAR_ON         0x08u  /* clear the background to REQ_CLEAR_RGB */
#define REQ_CUSTOM_DISPENV   0x10u  /* use the DISPENV at REQ_DISPENV */
#define REQ_CUSTOM_DRAWENV   0x20u  /* use the DRAWENV at REQ_DRAWENV */
#define REQ_USE_DISPENVS     0x40u  /* select the standard DISPENVs for REQ_MODE */

/* Standard environments of the executable. */
#define DRAWENV_DOUBLE_0  0x800BD0D0u
#define DRAWENV_DOUBLE_1  0x800BD12Cu
#define DRAWENV_SINGLE    0x800BD188u
#define DISPENV_DOUBLE_0  0x800BD1E4u
#define DISPENV_DOUBLE_1  0x800BD1F8u
#define DISPENV_SINGLE    0x800BD20Cu

/* PsyQ DRAWENV / DISPENV fields used here */
#define DRAWENV_CLIP_X      0
#define DRAWENV_CLIP_Y      2
#define DRAWENV_CLIP_W      4
#define DRAWENV_CLIP_H      6
#define DRAWENV_OFS_X       8
#define DRAWENV_OFS_Y      10
#define DRAWENV_TW         12    /* texture window RECT */
#define DRAWENV_TPAGE      20
#define DRAWENV_DTD        22    /* dither */
#define DRAWENV_DFE        23    /* draw to the displayed area */
#define DRAWENV_ISBG       24    /* clear the background */
#define DRAWENV_BG_RGB     25
#define DRAWENV_PACKET     28    /* DR_ENV: the prepared GPU packet */
#define DISPENV_SCREEN_X    8
#define DISPENV_SCREEN_Y   10

/* 80025BC8 */
void display_apply_requests(void)
{
    static const u32 drawenvs[3] = { DRAWENV_DOUBLE_0, DRAWENV_DOUBLE_1, DRAWENV_SINGLE };
    static const u32 dispenvs[3] = { DISPENV_DOUBLE_0, DISPENV_DOUBLE_1, DISPENV_SINGLE };
    const u32 requests = mem_r32(G_DISPLAY_REQUESTS);
    const u32 buffers = mem_r32(G_DISPLAY_BUFFERS);
    const u32 buffer1 = buffers + DISPLAY_BUFFER_SIZE;
    u32 flags = mem_r32(requests + REQ_FLAGS);
    if (!flags) return;

    if (flags & REQ_USE_DISPENVS) {
        const u32 mode = mem_r32(requests + REQ_MODE);
        mem_w32(requests + REQ_FLAGS, flags & ~REQ_USE_DISPENVS);
        if (mode == 0) {
            mem_w32(buffers + DISPLAY_BUFFER_DISPENV, DISPENV_DOUBLE_0);
            mem_w32(buffer1 + DISPLAY_BUFFER_DISPENV, DISPENV_DOUBLE_1);
        } else if (mode == 1) {
            mem_w32(buffers + DISPLAY_BUFFER_DISPENV, DISPENV_SINGLE);
            mem_w32(buffer1 + DISPLAY_BUFFER_DISPENV, DISPENV_SINGLE);
        }
        flags = mem_r32(requests + REQ_FLAGS);
    }
    if (flags & REQ_USE_DRAWENVS) {
        /* Choosing new DRAWENVs also re-selects the matching DISPENVs next frame. */
        const u32 mode = mem_r32(requests + REQ_MODE);
        mem_w32(requests + REQ_FLAGS, (flags & ~REQ_USE_DRAWENVS) | REQ_USE_DISPENVS);
        if (mode == 0) {
            mem_w32(buffers + DISPLAY_BUFFER_DRAWENV, DRAWENV_DOUBLE_0);
            mem_w32(buffer1 + DISPLAY_BUFFER_DRAWENV, DRAWENV_DOUBLE_1);
        } else if (mode == 1) {
            mem_w32(buffers + DISPLAY_BUFFER_DRAWENV, DRAWENV_SINGLE);
            mem_w32(buffer1 + DISPLAY_BUFFER_DRAWENV, DRAWENV_SINGLE);
        }
    }
    flags = mem_r32(requests + REQ_FLAGS);
    if (flags & REQ_CUSTOM_DISPENV) {
        mem_w32(requests + REQ_FLAGS, flags & ~REQ_CUSTOM_DISPENV);
        mem_w32(buffers + DISPLAY_BUFFER_DISPENV, requests + REQ_DISPENV);
        mem_w32(buffer1 + DISPLAY_BUFFER_DISPENV, requests + REQ_DISPENV);
        mem_w32(requests + REQ_FLAGS, mem_r32(requests + REQ_FLAGS) | REQ_USE_DRAWENVS);
        flags = mem_r32(requests + REQ_FLAGS);
    }
    if (flags & REQ_CUSTOM_DRAWENV) {
        mem_w32(requests + REQ_FLAGS, flags & ~REQ_CUSTOM_DRAWENV);
        mem_w32(buffers + DISPLAY_BUFFER_DRAWENV, requests + REQ_DRAWENV);
        mem_w32(buffer1 + DISPLAY_BUFFER_DRAWENV, requests + REQ_DRAWENV);
        mem_w32(requests + REQ_FLAGS, mem_r32(requests + REQ_FLAGS) | REQ_USE_DRAWENVS);
    }
    if (mem_r32(requests + REQ_FLAGS) & REQ_SET_POSITION) {
        mem_w32(requests + REQ_FLAGS, mem_r32(requests + REQ_FLAGS) & ~REQ_SET_POSITION);
        for (int i = 0; i < 3; i++) {
            mem_w16(dispenvs[i] + DISPENV_SCREEN_X, mem_r16(requests + REQ_SCREEN_X));
            mem_w16(dispenvs[i] + DISPENV_SCREEN_Y, mem_r16(requests + REQ_SCREEN_Y));
        }
    }
    flags = mem_r32(requests + REQ_FLAGS);
    if (flags & REQ_CLEAR_OFF) {
        mem_w32(requests + REQ_FLAGS, flags & ~REQ_CLEAR_OFF);
        mem_w8(DRAWENV_SINGLE + DRAWENV_ISBG, 0);
        mem_w8(DRAWENV_DOUBLE_1 + DRAWENV_ISBG, 0);
        mem_w8(DRAWENV_DOUBLE_0 + DRAWENV_ISBG, 0);
        flags = mem_r32(requests + REQ_FLAGS);
    }
    if (flags & REQ_CLEAR_ON) {
        const u32 red = mem_r8(requests + REQ_CLEAR_RGB);
        const u32 green = mem_r8(requests + REQ_CLEAR_RGB + 1);
        const u32 blue = mem_r8(requests + REQ_CLEAR_RGB + 2);
        mem_w32(requests + REQ_FLAGS, flags & ~REQ_CLEAR_ON);
        for (int i = 0; i < 3; i++) {
            /* drawenvs[] runs 0, 1, single; the original writes them in this order */
            const u32 env = drawenvs[i];
            mem_w8(env + DRAWENV_ISBG, 1);
            mem_w8(env + DRAWENV_BG_RGB, red);
            mem_w8(env + DRAWENV_BG_RGB + 1, green);
            mem_w8(env + DRAWENV_BG_RGB + 2, blue);
        }
    }
}

/* The VSync interval the current screen asked for (frame pacing). */
s32 display_vsync_interval(void)
{
    return mem_r32s(mem_r32(G_DISPLAY_REQUESTS) + REQ_VSYNC);
}

/* 80026050: start building the other display buffer. */
void display_flip_buffers(void)
{
    GUEST_FRAME(frame, 0x18);
    const u32 sc = scene();
    const u32 index = mem_r32(sc + SCENE_BUFFER_INDEX) ^ 1u;
    const u32 buffer = mem_r32(G_DISPLAY_BUFFERS) + DISPLAY_BUFFER_SIZE * index;
    mem_w32(sc + SCENE_BUFFER_INDEX, index);
    mem_w32(sc + SCENE_OT_MIDDLE, buffer + DISPLAY_BUFFER_OT + 4);
    mem_w32(sc + SCENE_OT_FRONT, buffer + DISPLAY_BUFFER_OT);
    mem_w32(sc + SCENE_OT_BACK, buffer + DISPLAY_BUFFER_OT + 8);
    mem_w32(sc + SCENE_PACKET_CURSOR, buffer + DISPLAY_BUFFER_PACKETS);
    display_picture_begin();
    draw_table_open(buffer + DISPLAY_BUFFER_OT, DISPLAY_BUFFER_OT_ENTRIES);
}

/* 800278A8: the queued 6x6 sprites (markers drawn over the frame) at table
 * entry `ot`, on texture page 0x15. Empties the queue. */
void display_add_overlay_sprites(u32 ot)
{
    /* Queue: u32 count, then { u32 xy0, u32 uv_clut } per sprite. */
    const u32 queue = mem_r32(G_OVERLAY_SPRITES), run = gr_pos();
    dr_state(0xE1000015u);
    for (s32 i = mem_r32s(queue); i-- > 0; ) {
        const u32 entry = queue + 4 + 8 * (u32)i, texel = mem_r32(entry + 4);
        GsRect *t = dr_rect(0x64808080u, mem_r32(entry), 0x00060006u);
        t->uv = (u16)texel;
        t->clut = (u16)(texel >> 16);
    }
    display_link_records(ot, run);
    mem_w32(G_TEXPAGE_SCRATCH, 0x00100010u);
    mem_w32(queue, 0);
}
