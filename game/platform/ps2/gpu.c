/*
 * platform/ps2/gpu.c - libgpu entry points for the native renderer.
 *
 *   DrawOTag(ot)        walk the ordering table (linked list of packets)
 *   PutDrawEnv(env)     the DRAWENV's prebuilt E1..E6 packet (dr_env at +28)
 *   PutDispEnv(env)     GP1 display start and mode from the DISPENV
 *   Load/Store/MoveImage, ClearImage   VRAM transfers, copies and fills
 *
 * Image calls can submit directly at command boundaries. The streaming
 * parser still owns incomplete transfers and mutable packet lists.
 */
#include "core/mem.h"
#include "ac3/gs_rec.h"
#include "platform/machine.h"

#include <stdint.h>
#include <string.h>

void gpu_write(uint32_t port, uint32_t value);          /* 0 = GP0, 4 = GP1 */
void gpu_dma_block(uint32_t addr, uint32_t words, int to_gpu);
void gpu_dma_linked_list(uint32_t addr);
void gpu_draw_state(uint32_t *texpage, uint32_t *area_tl, uint32_t *area_br, uint32_t *offset);

#define DRAWENV_BYTES 92u
#define DISPENV_BYTES 20u
#define DRAWENV_PACKET 28u   /* DRAWENV.dr_env: tag + E1..E6 commands */

static u8 current_draw[DRAWENV_BYTES], current_disp[DISPENV_BYTES];

static void gp0(u32 w) { gpu_write(0, w); }
static void gp1(u32 w) { gpu_write(4, w); }

void dev_gpu_draw_otag(u32 ot) { gpu_dma_linked_list(ot); }

/* DrawPrim: one packet, without following its link. */
void dev_gpu_draw_prim(u32 prim)
{
    u32 words = mem_r32(prim) >> 24;
    for (u32 i = 1; i <= words; i++)
        gp0(mem_r32(prim + 4 * i));
}

void dev_gpu_put_draw_env(u32 env)
{
    gpu_dma_linked_list(env + DRAWENV_PACKET);
    for (u32 i = 0; i < DRAWENV_BYTES; i++)
        current_draw[i] = mem_r8(env + i);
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
    gp1(0x05000000u | (u32)(y & 0x1FF) << 10 | (u32)(x & 0x3FF));
    gp1(0x08000000u | mode);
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

/* Clamps a RECT's size to VRAM (libgpu writes the clamped size back) and
 * returns the transfer length in 32-bit words. */
static u32 clamp_rect(u32 rect, s32 max_w, s32 max_h)
{
    s32 w = (s16)mem_r16(rect + 4), h = (s16)mem_r16(rect + 6);
    w = w < 0 ? 0 : w > max_w ? max_w : w;
    h = h < 0 ? 0 : h > max_h ? max_h : h;
    mem_w16(rect + 4, (u32)w);
    mem_w16(rect + 6, (u32)h);
    return (u32)(w * h + 1) / 2;
}

void dev_gpu_load_image(u32 rect, u32 src)
{
    u32 words = clamp_rect(rect, 1024, 512);
    if (!words)
        return;
    const u32 xy = mem_r32(rect), wh = mem_r32(rect + 4);
    if (!gpu_immediate_image(GI_LOAD, xy, wh, src)) {
        gp0(0xA0000000u);
        gp0(xy);
        gp0(wh);
        gpu_dma_block(src, words, 1);
    }
    {   /* (texpack.c: is it one of the pack's images?) */
        void texpack_note(int x, int y, int w, int h, u32 src);
        texpack_note((s16)mem_r16(rect) & 1023, (s16)mem_r16(rect + 2) & 511, (s16)mem_r16(rect + 4), (s16)mem_r16(rect + 6), src);
    }
}

void dev_gpu_store_image(u32 rect, u32 dst)
{
    u32 words = clamp_rect(rect, 1024, 512);
    if (!words)
        return;
#ifdef AC3_TEST_SCRIPT
    {   /* (docs/NATIVE_RENDER.md: what the game reads back from VRAM) */
        void rt_log(const char *fmt, ...);
        rt_log("vram read: StoreImage %d,%d %dx%d\n", (s16)mem_r16(rect), (s16)mem_r16(rect + 2), (s16)mem_r16(rect + 4), (s16)mem_r16(rect + 6));
    }
#endif
    const u32 xy = mem_r32(rect), wh = mem_r32(rect + 4);
    if (gpu_immediate_image(GI_STORE, xy, wh, dst)) return;
    gp0(0xC0000000u);
    gp0(xy);
    gp0(wh);
    gpu_dma_block(dst, words, 0);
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
    const u32 xy = mem_r32(rect), wh = mem_r32(rect + 4);
    if (gpu_immediate_image(GI_MOVE, xy, wh, y << 16 | (x & 0xFFFF))) return;
    gp0(0x80000000u);
    gp0(xy);
    gp0(y << 16 | (x & 0xFFFF));
    gp0(wh);
}

/* ClearImage: the GPU's fill command needs a 16-pixel aligned rectangle
 * (libgpu uses it when x and w are multiples of 64); otherwise a flat
 * rectangle drawn with the drawing area and offset opened up. */
void dev_gpu_clear_image(u32 rect, u32 r, u32 g, u32 b)
{
    clamp_rect(rect, 1023, 511);
    u32 rgb = (r & 0xFF) | (g & 0xFF) << 8 | (b & 0xFF) << 16;
    u32 xy = mem_r32(rect), wh = mem_r32(rect + 4);
    if (gpu_immediate_image(GI_CLEAR, xy, wh, rgb)) return;
    uint32_t texpage, area_tl, area_br, offset;
    gpu_draw_state(&texpage, &area_tl, &area_br, &offset);
    if (!(xy & 0x3F) && !(wh & 0x3F)) {
        gp0(0xE6000000u);
        gp0(0xE1000000u | (texpage & 0x7FF));
        gp0(0x02000000u | rgb);
        gp0(xy);
        gp0(wh);
        return;
    }
    gp0(0xE3000000u);
    gp0(0xE4FFFFFFu);
    gp0(0xE5000000u);
    gp0(0xE6000000u);
    gp0(0xE1000000u | (texpage & 0x7FF));
    gp0(0x60000000u | rgb);
    gp0(xy);
    gp0(wh & 0x01FF03FFu);
    gp0(0xE3000000u | area_tl);
    gp0(0xE4000000u | area_br);
    gp0(0xE5000000u | offset);
}

/* ResetGraph(mode): 0 and 5 reset the GPU; 0, 3 and 5 forget the envs. */
void dev_gpu_reset_graph(u32 mode)
{
    mode &= 7;
    if (mode == 0 || mode == 5) {
        gp1(0x00000000u);
        gp1(0x01000000u);
    }
    if (mode == 0 || mode == 3 || mode == 5) {
        memset(current_draw, 0xFF, sizeof current_draw);
        memset(current_disp, 0xFF, sizeof current_disp);
    }
}

/* SetDispMask(on): GP1(03) display enable (0 = on). */
void dev_gpu_set_disp_mask(u32 on) { gp1(0x03000000u | (on ? 0 : 1)); }
