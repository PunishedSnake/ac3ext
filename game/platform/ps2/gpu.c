/*
 * platform/ps2/gpu.c - the screen as the game's code asks for it (its
 * libgpu calls), for the native renderer.
 *
 *   PutDrawEnv(env)     where the picture is drawn, whether it is cleared
 *   PutDispEnv(env)     what part of VRAM is shown, and in which mode
 *   Load/Store/MoveImage, ClearImage   VRAM transfers, copies and fills
 */
#include "core/mem.h"
#include "ac3/gs_rec.h"
#include "platform/machine.h"
#include "devices.h"

#include <stdint.h>
#include <string.h>

#define DRAWENV_BYTES 92u
#define DISPENV_BYTES 20u

static u8 current_draw[DRAWENV_BYTES], current_disp[DISPENV_BYTES];

void dev_gpu_draw_table(u32 ot) { gpu_draw_table(ot); }

static s32 within(s32 v, s32 hi) { return v < 0 ? 0 : v > hi ? hi : v; }

/* DRAWENV: the area (x, y, w, h), the offset, the texture window's RECT at
 * +12, +20 the page, +22 dither, +23 draw while shown, +24 clear to +25 */
void dev_gpu_put_draw_env(u32 env)
{
    const s32 x = mem_r16s(env), y = mem_r16s(env + 2), w = mem_r16s(env + 4), h = mem_r16s(env + 6);
    const u32 tw = env + 12;
    const s32 x0 = within(x, 1023), y0 = within(y, 511), x1 = within((s16)(x + w - 1), 1023), y1 = within((s16)(y + h - 1), 511);
    const GsDrawEnv e = {
        .x = x0, .y = y0, .w = x1 - x0 + 1, .h = y1 - y0 + 1, .off_x = mem_r16s(env + 8), .off_y = mem_r16s(env + 10),
        .page = (mem_r8(env + 22) ? 0x200u : 0u) | (mem_r8(env + 23) ? 0x400u : 0u) | (mem_r16(env + 20) & 0x9FFu),
        .window = ((u32)mem_r8(tw + 2) >> 3) << 15 | ((u32)mem_r8(tw) >> 3) << 10 | (((u32)-mem_r16s(tw + 6) << 2) & 0x3E0u) | (((u32)-mem_r16s(tw + 4) & 0xFFu) >> 3),
        .clear = mem_r8(env + 24), .rgb = mem_r8(env + 25) | (u32)mem_r8(env + 26) << 8 | (u32)mem_r8(env + 27) << 16,
    };
    gpu_draw_env(&e);
    for (u32 i = 0; i < DRAWENV_BYTES; i++) current_draw[i] = mem_r8(env + i);
}

/* DISPENV: disp RECT (x, y, w, h), screen RECT, isinter, isrgb24. */
void dev_gpu_put_disp_env(u32 env)
{
    s32 x = (s16)mem_r16(env), y = (s16)mem_r16(env + 2);
    s32 w = (s16)mem_r16(env + 4), h = (s16)mem_r16(env + 6);
    u32 mode;
    if (w < 281)      mode = 0;      /* 256 */
    else if (w < 353) mode = 1;      /* 320 */
    else if (w < 401) mode = 0x40;   /* 368 */
    else if (w < 561) mode = 2;      /* 512 */
    else              mode = 3;      /* 640 */
    if (h >= 257)
        mode |= 0x04 | 0x20;         /* 480 lines, interlaced */
    else if (mem_r8(env + 16))
        mode |= 0x20;
    if (mem_r8(env + 17))
        mode |= 0x10;                /* 24-bit colour (movies) */
    gpu_display_start((u32)x, (u32)y);
    gpu_display_mode(mode);
    for (u32 i = 0; i < DISPENV_BYTES; i++)
        current_disp[i] = mem_r8(env + i);
}

void dev_gpu_get_draw_env(u32 env)
{
    for (u32 i = 0; i < DRAWENV_BYTES; i++)
        mem_w8(env + i, current_draw[i]);
}

void dev_gpu_get_disp_env(u32 env)
{
    for (u32 i = 0; i < DISPENV_BYTES; i++)
        mem_w8(env + i, current_disp[i]);
}

/* Clamps a RECT's size to VRAM (libgpu writes the clamped size back);
 * returns whether there is anything of it. */
static int clamp_rect(u32 rect, s32 max_w, s32 max_h)
{
    const s32 w = within((s16)mem_r16(rect + 4), max_w), h = within((s16)mem_r16(rect + 6), max_h);
    mem_w16(rect + 4, (u32)w);
    mem_w16(rect + 6, (u32)h);
    return w && h;
}

void dev_gpu_load_image(u32 rect, u32 src)
{
    if (!clamp_rect(rect, 1024, 512)) return;
    gpu_image(GI_LOAD, mem_r32(rect), mem_r32(rect + 4), src);
    {   /* (texpack.c: is it one of the pack's images?) */
        void texpack_note(int x, int y, int w, int h, u32 src);
        texpack_note((s16)mem_r16(rect) & 1023, (s16)mem_r16(rect + 2) & 511, (s16)mem_r16(rect + 4), (s16)mem_r16(rect + 6), src);
    }
}

void dev_gpu_store_image(u32 rect, u32 dst)
{
    if (!clamp_rect(rect, 1024, 512)) return;
#ifdef AC3_TEST_SCRIPT
    {   /* (docs/NATIVE_RENDER.md: what the game reads back from VRAM) */
        void rt_log(const char *fmt, ...);
        rt_log("vram read: StoreImage %d,%d %dx%d\n", (s16)mem_r16(rect), (s16)mem_r16(rect + 2), (s16)mem_r16(rect + 4), (s16)mem_r16(rect + 6));
    }
#endif
    gpu_image(GI_STORE, mem_r32(rect), mem_r32(rect + 4), dst);
}

void dev_gpu_move_image(u32 rect, u32 x, u32 y)
{
    if (!mem_r16(rect + 4) || !mem_r16(rect + 6))
        return;
#ifdef AC3_TEST_SCRIPT
    {
        void rt_log(const char *fmt, ...);
        rt_log("vram read: MoveImage %d,%d %dx%d -> %u,%u\n", (s16)mem_r16(rect), (s16)mem_r16(rect + 2), (s16)mem_r16(rect + 4), (s16)mem_r16(rect + 6), x, y);
    }
#endif
    gpu_image(GI_MOVE, mem_r32(rect), mem_r32(rect + 4), y << 16 | (x & 0xFFFF));
}

/* ClearImage: a rectangle in one colour, whatever the drawing area is */
void dev_gpu_clear_image(u32 rect, u32 r, u32 g, u32 b)
{
    clamp_rect(rect, 1023, 511);
    gpu_image(GI_CLEAR, mem_r32(rect), mem_r32(rect + 4), (r & 0xFF) | (g & 0xFF) << 8 | (b & 0xFF) << 16);
}

/* ResetGraph(mode): 0 and 5 reset the GPU; 0, 3 and 5 forget the envs. */
void dev_gpu_reset_graph(u32 mode)
{
    mode &= 7;
    if (mode == 0 || mode == 5) gpu_reset();
    if (mode == 0 || mode == 3 || mode == 5) {
        memset(current_draw, 0xFF, sizeof current_draw);
        memset(current_disp, 0xFF, sizeof current_disp);
    }
}

/* SetDispMask(on): display enable. */
void dev_gpu_set_disp_mask(u32 on) { gpu_display_on(on != 0); }
