/*
 * ports/lib/libgpu.c - translated from upstream AC3-decomp engine/sim/game/ports/lib/libgpu.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_GPU_PRINTF (0x800BB960u)

#define K_QUEUE_MODE (0x800BB965u)

#define K_GRAPH_DEBUG (0x800BB966u)

#define K_SCREEN_W (0x800BB968u)

#define K_SCREEN_H (0x800BB96Au)

#define K_DRAWING (0x800BB96Cu)

#define K_DRAW_CALLBACK (0x800BB970u)

#define K_GP0 (0x800BBA68u)
#define K_GP1 (0x800BBA6Cu)

#define K_DMA2_MADR (0x800BBA70u)
#define K_DMA2_BCR (0x800BBA74u)
#define K_DMA2_CHCR (0x800BBA78u)

#define K_DMA6_MADR (0x800BBA7Cu)
#define K_DMA6_BCR (0x800BBA80u)
#define K_DMA6_CHCR (0x800BBA84u)

#define K_DPCR (0x800BBA88u)

#define K_STAT_READY (0x04000000u)

#define K_STAT_DATA (0x08000000u)

#define K_DMA_BUSY (0x01000000u)

#define K_QUEUE_HEAD (0x800BBA8Cu)
#define K_QUEUE_TAIL (0x800BBA90u)

#define K_MASK_ADD (0x800BBA94u)
#define K_MASK_RUN (0x800BBA98u)
#define K_MASK_RESET (0x800BBA9Cu)

#define K_QUEUE (0x800CA458u)

#define K_ENTRY_SIZE (96u)
#define K_ENTRY_FN (0)
#define K_ENTRY_ARG0 (4)
#define K_ENTRY_ARG1 (8)
#define K_ENTRY_DATA (12)

#define K_QUEUE_WRAP (0x3Fu)

#define K_RUN_QUEUE_FN (0x800AA1DCu)

#define K_DEADLINE (0x800BBAA0u)

#define K_POLLS (0x800BBAA4u)

#define K_MAX_POLLS (0xF0000)

#define K_CTL_SHADOW (0x800CA350u)

#define K_CLEAR_PACKET (0x800CA308u)

#define K_RESTORE_PACKET (0x800CA330u)

#define K_FMT_BAD_RECT (0x80025154u)
#define K_FMT_NAME (0x80025174u)
#define K_FMT_RECT (0x80025160u)

/* 800A808C */
u32 get_graph_debug(void)
{
    
    return mem_r8(K_GRAPH_DEBUG);
}

/* 800A81FC */
void gpu_check_rect(u32 name, u32 rect)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 level = mem_r8(K_GRAPH_DEBUG);
    u32 fmt = K_FMT_NAME;
    if (level == 1) {
        const s32 w = mem_r16s(rect + 4), max_w = mem_r16s(K_SCREEN_W);
        bool bad = max_w < w;
        s32 x = 0, y = 0, h = 0;
        if (!bad) {
            x = mem_r16s(rect);
            bad = max_w < w + x;
        }
        if (!bad) {
            y = mem_r16s(rect + 2);
            const s32 max_h = mem_r16s(K_SCREEN_H);
            bad = max_h < y;
            if (!bad) {
                h = mem_r16s(rect + 6);
                bad = max_h < y + h;
            }
        }
        if (!bad && w > 0 && x >= 0 && y >= 0 && h > 0) return;
        fmt = K_FMT_BAD_RECT;
    } else if (level != 2) {
        return;
    }
    lib_call(mem_r32(K_GPU_PRINTF), fmt, name, 0, 0);
    const u32 x = ((u32)(((s32)(mem_r16s(rect)))));
    const u32 y = ((u32)(((s32)(mem_r16s(rect + 2)))));
    const u32 w = ((u32)(((s32)(mem_r16s(rect + 4)))));
    mem_w32(FRAME_AT(f, 0x10), ((u32)(((s32)(mem_r16s(rect + 6))))));
    lib_call(mem_r32(K_GPU_PRINTF), K_FMT_RECT, x, y, w);
}

/* 800A9448 */
u32 gpu_mode_word(u32 dfe, u32 dtd, u32 tpage)
{
    
    u32 w = (dtd ? 0xE1000200u : 0xE1000000u) | (tpage & 0x9FFu);
    if (dfe) w |= 0x400u;
    return w;
}

u32 gpu_clip_word(u32 fn, u32 x, u32 y)
{
    u32 inside(u32 v, u32 size_at) {
        const s32 s = ((s16)(v));
        if (s < 0) return 0;
        if (mem_r16s(size_at) - 1 < s) return mem_r16(size_at) - 1u;
        return v;
    }
    const u32 cx = inside(x, K_SCREEN_W), cy = inside(y, K_SCREEN_H);
    return (fn == 0x800A9468u ? 0xE3000000u : 0xE4000000u) | ((cy & 0x3FFu) << 10) | (cx & 0x3FFu);
}

/* 800A9598 */
u32 gpu_offset_word(u32 x, u32 y)
{
    
    return 0xE5000000u | ((y & 0x7FFu) << 11) | (x & 0x7FFu);
}

/* 800A95B4 */
u32 gpu_window_word(u32 rect)
{
    
    GUEST_FRAME(f, 0x10);
    if (!rect) return 0;
    u32 mask(s32 size) { return ((u32)(-size & 0xFF)) >> 3; }
    const u32 x = mem_r8(rect) >> 3;
    mem_w32(FRAME_AT(f, 0), x);
    const u32 w = mask(mem_r16s(rect + 4));
    mem_w32(FRAME_AT(f, 8), w);
    const u32 y = mem_r8(rect + 2) >> 3;
    mem_w32(FRAME_AT(f, 4), y);
    const u32 h = mask(mem_r16s(rect + 6));
    mem_w32(FRAME_AT(f, 12), h);
    return 0xE2000000u | (y << 15) | (x << 10) | (h << 5) | w;
}

u32 gpu_set_draw_env(u32 fn, u32 dr, u32 env)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 rect = FRAME_AT(f, 0x10);
    u32 sx(u32 at) { return ((u32)(((s32)(mem_r16s(at))))); }
    u32 s16of(u32 v) { return ((u32)(((s32)(((s16)(v)))))); }
    mem_w32(dr + 4, gpu_clip_word(0x800A9468u, sx(env), sx(env + 2)));
    const u32 right = s16of(mem_r16(env + 4) + mem_r16(env) - 1u);
    const u32 bottom = s16of(mem_r16(env + 2) + mem_r16(env + 6) - 1u);
    mem_w32(dr + 8, gpu_clip_word(0x800A9500u, right, bottom));
    mem_w32(dr + 12, gpu_offset_word(sx(env + 8), sx(env + 10)));
    mem_w32(dr + 16, gpu_mode_word(mem_r8(env + 0x17), mem_r8(env + 0x16), mem_r16(env + 0x14)));
    mem_w32(dr + 20, gpu_window_word(env + 12));
    mem_w32(dr + 24, 0xE6000000u);
    u32 words = 7;
    if (mem_r8(env + 0x18)) {
    u32 inside(u32 v, u32 size_at) {
            const s32 s = ((s16)(v));
            if (s < 0) return 0;
            if (mem_r16s(size_at) - 1 < s) return mem_r16(size_at) - 1u;
            return v;
        }
        mem_w16(rect, mem_r16(env));
        mem_w16(rect + 2, mem_r16(env + 2));
        mem_w16(rect + 4, mem_r16(env + 4));
        mem_w16(rect + 6, mem_r16(env + 6));
        mem_w16(rect + 4, inside(mem_r16(rect + 4), K_SCREEN_W));
        mem_w16(rect + 6, inside(mem_r16(rect + 6), K_SCREEN_H));
        const bool fill = fn == 0x800A91D8u && !(mem_r16(rect) & 0x3Fu) && !(mem_r16(rect + 4) & 0x3Fu);
        if (!fill) {
            mem_w16(rect, mem_r16(rect) - mem_r16(env + 8));
            mem_w16(rect + 2, mem_r16(rect + 2) - mem_r16(env + 10));
        }
        const u32 colour = (((u32)(mem_r8(env + 0x1B))) << 16) | (((u32)(mem_r8(env + 0x1A))) << 8) |
                           mem_r8(env + 0x19);
        mem_w32(dr + 28, (fill ? 0x02000000u : 0x60000000u) | colour);
        mem_w32(dr + 32, mem_r32(rect));
        mem_w32(dr + 36, mem_r32(rect + 4));
        words = 10;
    }
    mem_w8(dr + 3, words - 1);
    return words - 1;
}

/* 800A9634 */
u32 gpu_status(void)
{
    
    return mem_r32(mem_r32(K_GP1));
}

/* 800A9E18 */
u32 gpu_ctl(u32 command)
{
    
    mem_w32(mem_r32(K_GP1), command);
    mem_w8(K_CTL_SHADOW + (command >> 24), command);
    return command >> 24;
}

/* 800A9E3C */
u32 gpu_ctl_last(u32 top)
{
    
    return mem_r8(K_CTL_SHADOW + top);
}

/* 800A9E50 */
u32 gpu_write_words(u32 p, u32 n)
{
    
    mem_w32(mem_r32(K_GP1), 0x04000000u);
    for (; n; --n, p += 4) mem_w32(mem_r32(K_GP0), mem_r32(p));
    return 0;
}

/* 800A9E90 */
u32 gpu_send_list(u32 p)
{
    
    mem_w32(mem_r32(K_GP1), 0x04000002u);
    mem_w32(mem_r32(K_DMA2_MADR), p);
    mem_w32(mem_r32(K_DMA2_BCR), 0);
    const u32 chcr = mem_r32(K_DMA2_CHCR);
    mem_w32(chcr, 0x01000401u);
    return chcr;
}

/* 800A9ED8 */
u32 gpu_read_info(u32 n)
{
    
    mem_w32(mem_r32(K_GP1), n | 0x10000000u);
    return mem_r32(mem_r32(K_GP0)) & 0xFFFFFFu;
}

/* 800AAD20 */
u32 gpu_memset(u32 p, u32 c, u32 n)
{
    
    for (; n; --n, ++p) mem_w8(p, c);
    return 0xFFFFFFFFu;
}

/* 800AA6C8 */
u32 gpu_timeout_start(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 deadline = psx_vsync(-1) + 0xF0u;
    mem_w32(K_DEADLINE, deadline);
    mem_w32(K_POLLS, 0);
    return deadline;
}

/* 800AA6FC */
s32 gpu_timeout_check(void)
{
    
    GUEST_FRAME(f, 0x20);
    if (!(mem_r32s(K_DEADLINE) < ((s32)(psx_vsync(-1))))) {
        const s32 polls = mem_r32s(K_POLLS);
        mem_w32(K_POLLS, ((u32)(polls)) + 1);
        if (!(K_MAX_POLLS < polls)) return 0;
    }
    mem_w32(FRAME_AT(f, 0x10), mem_r32(mem_r32(K_DMA2_MADR)));
    const u32 mask = psx_set_intr_mask(0);
    mem_w32(K_QUEUE_TAIL, 0);
    mem_w32(K_MASK_RESET, mask);
    mem_w32(K_QUEUE_HEAD, mem_r32(K_QUEUE_TAIL));
    mem_w32(mem_r32(K_DMA2_CHCR), 0x401u);
    const u32 dpcr = mem_r32(K_DPCR);
    mem_w32(dpcr, mem_r32(dpcr) | 0x800u);
    mem_w32(mem_r32(K_GP1), 0x02000000u);
    mem_w32(mem_r32(K_GP1), 0x01000000u);
    psx_set_intr_mask(mem_r32(K_MASK_RESET));
    return -1;
}

/* 800A964C */
s32 gpu_clear_otag(u32 ot, u32 n)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 dpcr = mem_r32(K_DPCR);
    mem_w32(dpcr, mem_r32(dpcr) | 0x08000000u);
    mem_w32(mem_r32(K_DMA6_CHCR), 0);
    mem_w32(mem_r32(K_DMA6_MADR), ot + 4 * n - 4);
    mem_w32(mem_r32(K_DMA6_BCR), n);
    mem_w32(mem_r32(K_DMA6_CHCR), 0x11000002u);
    gpu_timeout_start();
    while (mem_r32(mem_r32(K_DMA6_CHCR)) & K_DMA_BUSY)
        if (gpu_timeout_check()) return -1;
    return ((s32)(n));
}

/* 800A972C */
u32 gpu_clear_image(u32 rect, u32 colour)
{
    
    GUEST_FRAME(f, 0x20);
    u32 inside(u32 at, u32 size_at) {
        const s32 s = mem_r16s(at);
        const u32 v = mem_r16(at);
        if (s < 0) return 0;
        if (mem_r16s(size_at) - 1 < s) return mem_r16(size_at) - 1u;
        return v;
    }
    mem_w16(rect + 4, inside(rect + 4, K_SCREEN_W));
    mem_w16(rect + 6, inside(rect + 6, K_SCREEN_H));
    const u32 dfe = (colour >> 31) << 10;
    if ((mem_r16(rect) & 0x3Fu) || (mem_r16(rect + 4) & 0x3Fu)) {
        mem_w32(K_CLEAR_PACKET, (K_RESTORE_PACKET & 0xFFFFFFu) | 0x08000000u);
        mem_w32(K_CLEAR_PACKET + 0x10, 0xE6000000u);
        mem_w32(K_CLEAR_PACKET + 4, 0xE3000000u);
        mem_w32(K_CLEAR_PACKET + 8, 0xE4FFFFFFu);
        mem_w32(K_CLEAR_PACKET + 12, 0xE5000000u);
        const u32 stat = mem_r32(mem_r32(K_GP1));
        mem_w32(K_CLEAR_PACKET + 0x18, (colour & 0xFFFFFFu) | 0x60000000u);
        mem_w32(K_CLEAR_PACKET + 0x14, (stat & 0x7FFu) | 0xE1000000u | dfe);
        mem_w32(K_CLEAR_PACKET + 0x1C, mem_r32(rect));
        mem_w32(K_RESTORE_PACKET, 0x03FFFFFFu);
        mem_w32(K_CLEAR_PACKET + 0x20, mem_r32(rect + 4));
        mem_w32(K_RESTORE_PACKET + 4, gpu_read_info(3) | 0xE3000000u);
        mem_w32(K_RESTORE_PACKET + 8, gpu_read_info(4) | 0xE4000000u);
        mem_w32(K_RESTORE_PACKET + 12, gpu_read_info(5) | 0xE5000000u);
    } else {
        mem_w32(K_CLEAR_PACKET, 0x05FFFFFFu);
        mem_w32(K_CLEAR_PACKET + 4, 0xE6000000u);
        const u32 stat = mem_r32(mem_r32(K_GP1));
        mem_w32(K_CLEAR_PACKET + 12, (colour & 0xFFFFFFu) | 0x02000000u);
        mem_w32(K_CLEAR_PACKET + 8, (stat & 0x7FFu) | 0xE1000000u | dfe);
        mem_w32(K_CLEAR_PACKET + 0x10, mem_r32(rect));
        mem_w32(K_CLEAR_PACKET + 0x14, mem_r32(rect + 4));
    }
    gpu_send_list(K_CLEAR_PACKET);
    return 0;
}

bool gpu_image_size(u32 rect, u32* rest, u32* blocks)
{
    u32 inside(u32 at, u32 size_at) {
        const s32 s = mem_r16s(at);
        const u32 v = mem_r16(at);
        if (s < 0) return 0;
        if (mem_r16s(size_at) < s) return mem_r16(size_at);
        return v;
    }
    mem_w16(rect + 4, inside(rect + 4, K_SCREEN_W));
    const u32 h = inside(rect + 6, K_SCREEN_H);
    const s32 pixels = mem_r16s(rect + 4) * ((s32)(((s16)(h))));
    mem_w16(rect + 6, h);
    s32 up = pixels + 1;
    up += ((s32)(((u32)(up)) >> 31));
    const s32 words = up >> 1;
    if (words <= 0) return false;
    (*blocks) = ((u32)(up >> 5));
    (*rest) = ((u32)(words)) - ((*blocks) << 4);
    return true;
}

bool gpu_wait_status(u32 bit)
{
    while (!(mem_r32(mem_r32(K_GP1)) & bit))
        if (gpu_timeout_check()) return false;
    return true;
}

/* 800A995C */
s32 gpu_load_image(u32 rect, u32 src)
{
    
    GUEST_FRAME(f, 0x30);
    gpu_timeout_start();
    u32 rest = 0, blocks = 0;
    if (!gpu_image_size(rect, &(rest), &(blocks))) return -1;
    if (!gpu_wait_status(K_STAT_READY)) return -1;
    mem_w32(mem_r32(K_GP1), 0x04000000u);
    mem_w32(mem_r32(K_GP0), 0x01000000u);
    mem_w32(mem_r32(K_GP0), 0xA0000000u);
    mem_w32(mem_r32(K_GP0), mem_r32(rect));
    mem_w32(mem_r32(K_GP0), mem_r32(rect + 4));
    for (; rest; --rest, src += 4) mem_w32(mem_r32(K_GP0), mem_r32(src));
    if (blocks) {
        mem_w32(mem_r32(K_GP1), 0x04000002u);
        mem_w32(mem_r32(K_DMA2_MADR), src);
        mem_w32(mem_r32(K_DMA2_BCR), (blocks << 16) | 0x10u);
        mem_w32(mem_r32(K_DMA2_CHCR), 0x01000201u);
    }
    return 0;
}

/* 800A9B98 */
s32 gpu_store_image(u32 rect, u32 dst)
{
    
    GUEST_FRAME(f, 0x28);
    gpu_timeout_start();
    u32 rest = 0, blocks = 0;
    if (!gpu_image_size(rect, &(rest), &(blocks))) return -1;
    if (!gpu_wait_status(K_STAT_READY)) return -1;
    mem_w32(mem_r32(K_GP1), 0x04000000u);
    mem_w32(mem_r32(K_GP0), 0x01000000u);
    mem_w32(mem_r32(K_GP0), 0xC0000000u);
    mem_w32(mem_r32(K_GP0), mem_r32(rect));
    mem_w32(mem_r32(K_GP0), mem_r32(rect + 4));
    if (!gpu_wait_status(K_STAT_DATA)) return -1;
    for (; rest; --rest, dst += 4) mem_w32(dst, mem_r32(mem_r32(K_GP0)));
    if (blocks) {
        mem_w32(mem_r32(K_GP1), 0x04000003u);
        mem_w32(mem_r32(K_DMA2_MADR), dst);
        mem_w32(mem_r32(K_DMA2_BCR), (blocks << 16) | 0x10u);
        mem_w32(mem_r32(K_DMA2_CHCR), 0x01000200u);
    }
    return 0;
}

/* 800AA1DC */
u32 gpu_run_queue(void)
{
    
    GUEST_FRAME(f, 0x20);
    if (mem_r32(mem_r32(K_DMA2_CHCR)) & K_DMA_BUSY) return 1;
    mem_w32(K_MASK_RUN, psx_set_intr_mask(0));
    while (mem_r32(K_QUEUE_HEAD) != mem_r32(K_QUEUE_TAIL) && !(mem_r32(mem_r32(K_DMA2_CHCR)) & K_DMA_BUSY)) {
        if (((mem_r32(K_QUEUE_TAIL) + 1) & K_QUEUE_WRAP) == mem_r32(K_QUEUE_HEAD) && !mem_r32(K_DRAW_CALLBACK))
            psx_dma_callback(2, 0);
        const u32 gp1 = mem_r32(K_GP1);
        while (!(mem_r32(gp1) & K_STAT_READY)) {
        }
        const u32 entry = K_QUEUE + K_ENTRY_SIZE * mem_r32(K_QUEUE_TAIL);
        const u32 arg0 = mem_r32(entry + K_ENTRY_ARG0), arg1 = mem_r32(entry + K_ENTRY_ARG1);
        lib_call(mem_r32(entry + K_ENTRY_FN), arg0, arg1, 0, 0);
        mem_w32(K_QUEUE_TAIL, (mem_r32(K_QUEUE_TAIL) + 1) & K_QUEUE_WRAP);
    }
    psx_set_intr_mask(mem_r32(K_MASK_RUN));
    if (mem_r32(K_QUEUE_HEAD) == mem_r32(K_QUEUE_TAIL) && !(mem_r32(mem_r32(K_DMA2_CHCR)) & K_DMA_BUSY) && mem_r32(K_DRAWING)) {
        { const u32 callback = mem_r32(K_DRAW_CALLBACK); if (callback) {
            mem_w32(K_DRAWING, 0);
            lib_call(callback, 0, 0, 0, 0);
        } }
    }
    return (mem_r32(K_QUEUE_HEAD) - mem_r32(K_QUEUE_TAIL)) & K_QUEUE_WRAP;
}

/* 800A9F2C */
s32 gpu_add_queue(u32 fn, u32 p, u32 size, u32 arg)
{
    
    GUEST_FRAME(f, 0x28);
    gpu_timeout_start();
    while (((mem_r32(K_QUEUE_HEAD) + 1) & K_QUEUE_WRAP) == mem_r32(K_QUEUE_TAIL)) {
        if (gpu_timeout_check()) return -1;
        gpu_run_queue();
    }
    mem_w32(K_MASK_ADD, psx_set_intr_mask(0));
    const bool queued = mem_r8(K_QUEUE_MODE) != 0;
    mem_w32(K_DRAWING, 1);
    if (!queued || (mem_r32(K_QUEUE_HEAD) == mem_r32(K_QUEUE_TAIL) && !(mem_r32(mem_r32(K_DMA2_CHCR)) & K_DMA_BUSY) &&
                    !mem_r32(K_DRAW_CALLBACK))) {
        const u32 gp1 = mem_r32(K_GP1);
        while (!(mem_r32(gp1) & K_STAT_READY)) {
        }
        lib_call(fn, p, arg, 0, 0);
        psx_set_intr_mask(mem_r32(K_MASK_ADD));
        return 0;
    }
    psx_dma_callback(2, K_RUN_QUEUE_FN);
    if (size) {
        const s32 words = ((s32)(size)) / 4;
        for (s32 i = 0; i < words; ++i)
            mem_w32(K_QUEUE + K_ENTRY_SIZE * mem_r32(K_QUEUE_HEAD) + K_ENTRY_DATA + 4 * ((u32)(i)),
                  mem_r32(p + 4 * ((u32)(i))));
        const u32 entry = K_QUEUE + K_ENTRY_SIZE * mem_r32(K_QUEUE_HEAD);
        mem_w32(entry + K_ENTRY_ARG0, entry + K_ENTRY_DATA);
    } else {
        mem_w32(K_QUEUE + K_ENTRY_SIZE * mem_r32(K_QUEUE_HEAD) + K_ENTRY_ARG0, p);
    }
    mem_w32(K_QUEUE + K_ENTRY_SIZE * mem_r32(K_QUEUE_HEAD) + K_ENTRY_ARG1, arg);
    mem_w32(K_QUEUE + K_ENTRY_SIZE * mem_r32(K_QUEUE_HEAD) + K_ENTRY_FN, fn);
    const u32 mask = mem_r32(K_MASK_ADD);
    mem_w32(K_QUEUE_HEAD, (mem_r32(K_QUEUE_HEAD) + 1) & K_QUEUE_WRAP);
    psx_set_intr_mask(mask);
    gpu_run_queue();
    return ((s32)((mem_r32(K_QUEUE_HEAD) - mem_r32(K_QUEUE_TAIL)) & K_QUEUE_WRAP));
}

/* 800A9F08 */
s32 gpu_add_queue_ptr(u32 fn, u32 p, u32 arg)
{
    
    GUEST_FRAME(f, 0x18);
    return gpu_add_queue(fn, p, 0, arg);
}

/* 800AA840 */
u32 gpu_version(u32 mode)
{
    
    mem_w32(mem_r32(K_GP1), 0x10000007u);
    const u32 gp0 = mem_r32(K_GP0);
    if ((mem_r32(gp0) & 0xFFFFFFu) != 2) {
        mem_w32(gp0, (mem_r32(mem_r32(K_GP1)) & 0x3FFFu) | 0xE1001000u);
        (void)mem_r32(mem_r32(K_GP0));
        return 0;
    }
    if (mode & 8u) {
        mem_w32(mem_r32(K_GP1), 0x09000001u);
        return 2;
    }
    return 1;
}

/* 800AA43C */
u32 gpu_reset(u32 mode)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 mask = psx_set_intr_mask(0);
    mem_w32(K_QUEUE_TAIL, 0);
    mem_w32(K_MASK_RESET, mask);
    mem_w32(K_QUEUE_HEAD, mem_r32(K_QUEUE_TAIL));
    const u32 kind = mode & 7u;
    if (kind == 0 || kind == 5) {
        mem_w32(mem_r32(K_DMA2_CHCR), 0x401u);
        const u32 dpcr = mem_r32(K_DPCR);
        mem_w32(dpcr, mem_r32(dpcr) | 0x800u);
        mem_w32(mem_r32(K_GP1), 0);
        gpu_memset(K_CTL_SHADOW, 0, 0x100);
        gpu_memset(K_QUEUE, 0, 0x1800);
    } else if (kind == 1 || kind == 3) {
        mem_w32(mem_r32(K_DMA2_CHCR), 0x401u);
        const u32 dpcr = mem_r32(K_DPCR);
        mem_w32(dpcr, mem_r32(dpcr) | 0x800u);
        mem_w32(mem_r32(K_GP1), 0x02000000u);
        mem_w32(mem_r32(K_GP1), 0x01000000u);
    }
    psx_set_intr_mask(mem_r32(K_MASK_RESET));
    return kind == 0 ? gpu_version(mode) : 0u;
}

/* 800AA58C */
s32 gpu_sync(u32 mode)
{
    
    GUEST_FRAME(f, 0x18);
    if (mode == 0) {
        gpu_timeout_start();
        while (mem_r32(K_QUEUE_HEAD) != mem_r32(K_QUEUE_TAIL)) {
            gpu_run_queue();
            if (gpu_timeout_check()) return -1;
        }
        while ((mem_r32(mem_r32(K_DMA2_CHCR)) & K_DMA_BUSY) || !(mem_r32(mem_r32(K_GP1)) & K_STAT_READY))
            if (gpu_timeout_check()) return -1;
        return 0;
    }
    const u32 queued = (mem_r32(K_QUEUE_HEAD) - mem_r32(K_QUEUE_TAIL)) & K_QUEUE_WRAP;
    if (queued) gpu_run_queue();
    if (!(mem_r32(mem_r32(K_DMA2_CHCR)) & K_DMA_BUSY) && (mem_r32(mem_r32(K_GP1)) & K_STAT_READY)) return ((s32)(queued));
    return queued ? ((s32)(queued)) : 1;
}
