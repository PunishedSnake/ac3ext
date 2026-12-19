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
void ot_link(u32 ot, u32 p);   /* (game/logic/gauges.c) */

#define OT_TERMINATOR  0x00FFFFFFu   /* end-of-list link */
#define LINK_MASK      0x00FFFFFFu   /* primitive tag: low 24 bits link to the next */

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
    gpu_clear_otag_r(buffer + DISPLAY_BUFFER_OT, DISPLAY_BUFFER_OT_ENTRIES);
}

/* 800278A8: link the queued 6x6 sprites (markers drawn over the frame) into ordering table entry `ot`,
 * writing primitives from `packet`, then a texture-page reset. Empties the
 * queue. Returns the next free packet address. */
u32 display_add_overlay_sprites(u32 ot, u32 packet)
{
    /* Queue: u32 count, then { u32 xy0, u32 uv_clut } per sprite. */
    const u32 queue = mem_r32(G_OVERLAY_SPRITES);
    const s32 count = mem_r32s(queue);
    u32 entry = queue + 4;
    for (s32 i = 0; i < count; i++, entry += 8, packet += 20) {
        /* SPRT_8-style textured sprite: tag, colour+code, xy, uv/clut, wh */
        mem_w32(packet + 4, 0x64808080u);           /* GP0 64h, neutral colour */
        mem_w32(packet + 8, mem_r32(entry));
        mem_w32(packet + 16, 0x00060006u);          /* 6 x 6 pixels */
        mem_w32(packet + 12, mem_r32(entry + 4));
        mem_w32(packet, 0x04000000u);               /* 4 words, linked after ot */
        ot_link(ot, packet);
    }
    /* DR_TPAGE: draw mode with texture page 0x15 */
    mem_w8(packet + 3, 1);
    mem_w32(packet + 4, 0xE1000015u);
    mem_w32(G_TEXPAGE_SCRATCH, 0x00100010u);
    ot_link(ot, packet);
    mem_w32(queue, 0);
    return packet + 8;
}

static s32 clamp_s32(s32 v, s32 lo, s32 hi) { return v < lo ? lo : v > hi ? hi : v; }

/* GP0 E3/E4 drawing-area word from a VRAM position. */
static u32 drawing_area_word(u32 command, s32 x, s32 y)
{
    return (command << 24) | (((u32)clamp_s32(y, 0, 511) & 0x3FFu) << 10) | ((u32)clamp_s32(x, 0, 1023) & 0x3FFu);
}

/* libgpu SetDrawEnv: prepare the DR_ENV packet of the DRAWENV at `env`
 * (called by PutDrawEnv before sending it). */
void display_build_draw_env_packet(u32 env)
{
    const u32 packet = env + DRAWENV_PACKET;
    const s32 clip_x = mem_r16s(env + DRAWENV_CLIP_X), clip_y = mem_r16s(env + DRAWENV_CLIP_Y);
    const s32 clip_w = mem_r16s(env + DRAWENV_CLIP_W), clip_h = mem_r16s(env + DRAWENV_CLIP_H);
    const s32 offset_x = mem_r16s(env + DRAWENV_OFS_X), offset_y = mem_r16s(env + DRAWENV_OFS_Y);
    u32 words = 6;

    mem_w32(packet + 4, drawing_area_word(0xE3u, clip_x, clip_y));
    mem_w32(packet + 8, drawing_area_word(0xE4u, sext16((u32)(clip_x + clip_w - 1)), sext16((u32)(clip_y + clip_h - 1))));
    mem_w32(packet + 12, (0xE5u << 24) | (((u32)offset_y & 0x7FFu) << 11) | ((u32)offset_x & 0x7FFu));
    {
        const u32 tpage = mem_r16(env + DRAWENV_TPAGE);
        const u32 dither = mem_r8(env + DRAWENV_DTD), draw_displayed = mem_r8(env + DRAWENV_DFE);
        mem_w32(packet + 16, (0xE1u << 24) | (dither ? 0x200u : 0u) | (draw_displayed ? 0x400u : 0u) | (tpage & 0x9FFu));
    }
    {
        /* texture window: mask and offset in 8-pixel units */
        const u32 tw = env + DRAWENV_TW;
        const u32 tw_x = mem_r8(tw), tw_y = mem_r8(tw + 2);
        const s32 tw_w = mem_r16s(tw + 4), tw_h = mem_r16s(tw + 6);
        mem_w32(packet + 20, (0xE2u << 24) | ((tw_y >> 3) << 15) | ((tw_x >> 3) << 10) |
                                 (((u32)-tw_h << 2) & 0x3E0u) | (((u32)-tw_w & 0xFFu) >> 3));
    }
    mem_w32(packet + 24, 0xE6000000u);   /* mask bits off */

    if (mem_r8(env + DRAWENV_ISBG)) {
        const s32 width = clamp_s32(clip_w, 0, 1023), height = clamp_s32(clip_h, 0, 511);
        const u32 rgb = mem_r8(env + DRAWENV_BG_RGB) | (mem_r8(env + DRAWENV_BG_RGB + 1) << 8) |
                        (mem_r8(env + DRAWENV_BG_RGB + 2) << 16);
        const u32 size = ((u32)(u16)height << 16) | (u16)width;
        if ((clip_x & 0x3F) || (width & 0x3F)) {
            /* not 64-pixel aligned: a flat rectangle, drawn relative to the offset */
            const u16 x = (u16)(clip_x - offset_x), y = (u16)(clip_y - offset_y);
            mem_w32(packet + 28, 0x60000000u | rgb);
            mem_w32(packet + 32, ((u32)y << 16) | x);
        } else {
            /* aligned: the GPU's fast VRAM fill */
            mem_w32(packet + 28, 0x02000000u | rgb);
            mem_w32(packet + 32, ((u32)(u16)clip_y << 16) | (u16)clip_x);
        }
        mem_w32(packet + 36, size);
        words = 9;
    }
    mem_w8(packet + 3, words);
}

/* libgpu ClearOTagR(ot, n): link the n entries backwards (entry i -> i-1),
 * entry 0 to libgpu's terminator node. */
void display_links_clear(u32 ot, u32 n);   /* (runtime/src/gpu/gpu_hooks.c: native links) */
void gpu_clear_otag_r(u32 ot, u32 entries)
{
    /* (a table in the stage, logic/draw_records.c: linked in its memory, read
     * as records with the chain that joins it; not a range for native links) */
    if ((ot >> 24) != 0x81) display_links_clear(ot, entries);
    if (entries && mem_in_kseg0_ram(ot, 4 * entries) && !(ot & 3)) {
        /* the usual case, a table in main RAM: straight stores (4096 entries a frame) */
        u32 *e = (u32 *)(void *)(g_mem_ram + (ot - 0x80000000u));
        u32 link = ot & LINK_MASK;
        e[0] = OT_TERMINATOR;
        u32 i = 1;
#if defined(_EE) || (defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
        /* Pack two guest links per aligned EE store. KSEG0 RAM is 2 MiB,
         * so advancing the low link cannot carry into the upper word. */
        if (entries >= 16) {
            if ((uintptr_t)(e + i) & 7) { e[i++] = link; link += 4; }
            u64 pair = (u64)(link + 4) << 32 | link;
            const u64 step = ((u64)8 << 32) | 8;
            u32 *dst = __builtin_assume_aligned(e + i, 8);
            for (; i + 1 < entries; i += 2, dst += 2) {
                memcpy(dst, &pair, sizeof pair);
                pair += step;
            }
            link = (u32)pair;
        }
#endif
        for (; i < entries; ++i, link += 4) e[i] = link;
    } else {
        for (u32 i = 0; i < entries; i++)
            mem_w32(ot + 4 * i, i ? ((ot + 4 * (i - 1)) & LINK_MASK) : OT_TERMINATOR);
    }
    if (!entries) return;
    mem_w32(LIBGPU_OT_TAIL, (4u << 24) | (LIBGPU_OT_TAIL_NEXT & LINK_MASK));
    mem_w32(LIBGPU_OT_TAIL_NEXT, (4u << 24) | OT_TERMINATOR);
    mem_w32(ot, LIBGPU_OT_TAIL & LINK_MASK);
}
