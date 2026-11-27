/*
 * ports/lib/libetc.c - translated from upstream AC3-decomp engine/sim/game/ports/lib/libetc.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_VIDEO_MODE (0x800B61B4u)

#define K_INTR_INIT (0x800B50ACu)

#define K_INTR_BUSY (0x800B50AEu)

#define K_INTR_HANDLERS (0x800B50B0u)

#define K_INTR_MASK (0x800B50DCu)

#define K_INTR_SAVED_MASK (0x800B50DEu)

#define K_INTR_SAVED_DPCR (0x800B50E0u)

#define K_INTR_JMP_BUF (0x800B50E4u)

#define K_INTR_STACK_TOP (0x800B60C4u)

#define K_INTR_WORDS (0x41Au)

#define K_INTR_TABLE (0x800B6134u)

#define K_I_STAT_PTR (0x800B6138u)

#define K_I_MASK_PTR (0x800B613Cu)

#define K_DPCR_PTR (0x800B6140u)

#define K_INTR_STALL (0x800B6144u)

#define K_INTR_SOURCES (11u)

#define K_STALL_LIMIT (0x800)

#define K_VSYNC_CALLBACKS (0x800B6154u)

#define K_VSYNC_COUNT (0x800B6174u)

#define K_DICR_PTR (0x800B6184u)

#define K_DMA_CALLBACKS (0x800B6188u)

#define K_DMA_BASE_PTR (0x800B61A8u)

#define K_DMA_CHANNELS (7u)

u32 lib_call(u32 fn, u32 a0, u32 a1, u32 a2, u32 a3)
{
    u32 regs[34] = {};
    regs[4] = a0;
    regs[5] = a1;
    regs[6] = a2;
    regs[7] = a3;
    regs[28] = K_GP;
    regs[29] = g_ac3.sp;
    u32 out = 0;
    if (port_call_lib(fn, regs, &(out))) {
        g_port_regs.mask = 0;
        return out;
    }
    return call_by_address(fn, "a function called through a library pointer", a0, a1, a2, a3);
}

u32 lib_clear_words(u32 fn, u32 p, u32 n)
{
    
    for (; n; --n, p += 4) mem_w32(p, 0);
    return 0xFFFFFFFFu;
}

/* 800A2210 */
void vsync_wait(s32 target, u32 timeout)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 polls = FRAME_AT(f, 0x10);
    mem_w32(polls, timeout << 15);
    if (mem_r32s(K_VSYNC_COUNT) >= target) return;
    do {
        mem_w32(polls, mem_r32(polls) - 1);
        if (mem_r32(polls) == 0xFFFFFFFFu) break;
    } while (mem_r32s(K_VSYNC_COUNT) < target);
}

/* 800A243C */
u32 intr_install(const u32* regs)
{
    
    GUEST_FRAME(f, 0x18);
    if (mem_r16(K_INTR_INIT)) return 0;
    const u32 istat = mem_r32(K_I_STAT_PTR), imask = mem_r32(K_I_MASK_PTR);
    mem_w16(imask, 0);
    mem_w16(istat, mem_r16(imask));
    mem_w32(mem_r32(K_DPCR_PTR), 0x33333333u);
    lib_clear_words(0x800A2944u, K_INTR_INIT, K_INTR_WORDS);
    const u32 saved[8] = {K_INTR_INIT, regs[17], regs[18], regs[19], regs[20], regs[21], regs[22], regs[23]};
    if (libc_setjmp(K_INTR_JMP_BUF, 0x800A24A4u, g_ac3.sp, regs[30], saved, regs[28])) intr_dispatch();
    mem_w32(K_INTR_JMP_BUF + 4, K_INTR_STACK_TOP);
    mem_w16(K_INTR_INIT, 1);
    mem_w32(mem_r32(K_INTR_TABLE) + 20, 0);
    mem_w32(mem_r32(K_INTR_TABLE) + 4, 0);
    psx_exit_critical_section();
    return K_INTR_INIT;
}

/* 800A2514 */
void intr_dispatch(void)
{
    
    GUEST_FRAME(f, 0x28);
    if (!mem_r16(K_INTR_INIT)) {
        (void)mem_r16(mem_r32(K_I_STAT_PTR));
    }
    u32 istat = mem_r32(K_I_STAT_PTR);
    u32 mask = mem_r16(K_INTR_MASK);
    mem_w16(K_INTR_BUSY, 1);
    u32 imask = mem_r32(K_I_MASK_PTR);
    u32 pending = mask & mem_r16(istat) & mem_r16(imask);
    while (pending) {
        for (u32 n = 0; pending && n < K_INTR_SOURCES; ++n, pending >>= 1) {
            if (!(pending & 1u)) continue;
            mem_w16(mem_r32(K_I_STAT_PTR), ~(1u << n));
            { const u32 handler = mem_r32(K_INTR_HANDLERS + 4 * n); if (handler) lib_call(handler, 0, 0, 0, 0); }
        }
        istat = mem_r32(K_I_STAT_PTR);
        mask = mem_r16(K_INTR_MASK);
        imask = mem_r32(K_I_MASK_PTR);
        pending = mask & mem_r16(istat) & mem_r16(imask);
    }
    istat = mem_r32(K_I_STAT_PTR);
    imask = mem_r32(K_I_MASK_PTR);
    if (mem_r16(istat) & mem_r16(imask)) {
        const s32 stalls = mem_r32s(K_INTR_STALL);
        mem_w32(K_INTR_STALL, ((u32)(stalls)) + 1);
        if (stalls > K_STALL_LIMIT) {
            (void)mem_r16(istat);
            (void)mem_r16(imask);
            const u32 ack = mem_r32(K_I_STAT_PTR);
            mem_w32(K_INTR_STALL, 0);
            mem_w16(ack, 0);
        }
    } else {
        mem_w32(K_INTR_STALL, 0);
    }
    mem_w16(K_INTR_BUSY, 0);
}

/* 800A26E4 */
u32 intr_callback_set(u32 n, u32 fn)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 slot = K_INTR_HANDLERS + 4 * n;
    const u32 old = mem_r32(slot);
    if (fn == old || !mem_r16(K_INTR_INIT)) return old;
    const u32 imask = mem_r32(K_I_MASK_PTR);
    u32 enabled = mem_r16(imask);
    mem_w16(imask, 0);
    const u32 bit = 1u << (n & 31u);
    if (fn) {
        mem_w32(slot, fn);
        enabled |= bit;
        mem_w16(K_INTR_MASK, mem_r16(K_INTR_MASK) | bit);
    } else {
        mem_w32(slot, 0);
        enabled &= ~bit;
        mem_w16(K_INTR_MASK, mem_r16(K_INTR_MASK) & ~bit);
    }
    mem_w16(mem_r32(K_I_MASK_PTR), enabled);
    return old;
}

/* 800A282C */
u32 intr_stop(void)
{
    
    GUEST_FRAME(f, 0x18);
    if (!mem_r16(K_INTR_INIT)) return 0;
    psx_enter_critical_section();
    const u32 imask = mem_r32(K_I_MASK_PTR);
    u32 dpcr = mem_r32(K_DPCR_PTR);
    mem_w16(K_INTR_SAVED_MASK, mem_r16(imask));
    const u32 channels = mem_r32(dpcr);
    const u32 istat = mem_r32(K_I_STAT_PTR);
    mem_w32(K_INTR_SAVED_DPCR, channels);
    mem_w16(imask, 0);
    mem_w16(istat, mem_r16(imask));
    dpcr = mem_r32(K_DPCR_PTR);
    mem_w32(dpcr, mem_r32(dpcr) & 0x77777777u);
    mem_w16(K_INTR_INIT, 0);
    return K_INTR_INIT;
}

/* 800A28CC */
u32 intr_restart(void)
{
    
    GUEST_FRAME(f, 0x18);
    if (mem_r16(K_INTR_INIT)) return 0;
    const u32 imask = mem_r32(K_I_MASK_PTR);
    const u32 enabled = mem_r16(K_INTR_SAVED_MASK);
    mem_w16(K_INTR_INIT, 1);
    mem_w16(imask, enabled);
    mem_w32(mem_r32(K_DPCR_PTR), mem_r32(K_INTR_SAVED_DPCR));
    psx_exit_critical_section();
    return K_INTR_INIT;
}

/* 800A29C0 */
void vsync_intr(void)
{
    
    GUEST_FRAME(f, 0x20);
    mem_w32(K_VSYNC_COUNT, mem_r32(K_VSYNC_COUNT) + 1);
    for (u32 k = 0; k < 8; ++k)
        { const u32 callback = mem_r32(K_VSYNC_CALLBACKS + 4 * k); if (callback) lib_call(callback, 0, 0, 0, 0); }
}

/* 800A2A2C */
u32 vsync_callback_set(u32 n, u32 fn)
{
    
    const u32 slot = K_VSYNC_CALLBACKS + 4 * n;
    const u32 old = mem_r32(slot);
    if (fn != old) mem_w32(slot, fn);
    return old;
}

/* 800A2AD4 */
void dma_intr(void)
{
    
    GUEST_FRAME(f, 0x30);
    auto flags(void) { return (mem_r32(mem_r32(K_DICR_PTR)) >> 24) & 0x7Fu; }
    for (u32 pending = flags(); pending; pending = flags()) {
        for (u32 ch = 0; pending && ch < K_DMA_CHANNELS; ++ch, pending >>= 1) {
            if (!(pending & 1u)) continue;
            const u32 dicr = mem_r32(K_DICR_PTR);
            mem_w32(dicr, mem_r32(dicr) & ((1u << (ch + 24)) | 0xFFFFFFu));
            { const u32 callback = mem_r32(K_DMA_CALLBACKS + 4 * ch); if (callback) lib_call(callback, 0, 0, 0, 0); }
        }
    }
    const u32 dicr = mem_r32(K_DICR_PTR);
    if ((mem_r32(dicr) & 0xFF000000u) == 0x80000000u || (mem_r32(dicr) & 0x8000u)) {
        (void)mem_r32(dicr);
        for (u32 ch = 0; ch < K_DMA_CHANNELS; ++ch)
            (void)mem_r32(mem_r32(K_DMA_BASE_PTR) + 16 * ch);
    }
}

/* 800A2C54 */
u32 dma_callback_set(u32 ch, u32 fn)
{
    
    const u32 slot = K_DMA_CALLBACKS + 4 * ch;
    const u32 old = mem_r32(slot);
    if (fn == old) return old;
    const u32 dicr = mem_r32(K_DICR_PTR);
    const u32 enable = 1u << ((ch + 16) & 31u);
    if (fn) {
        mem_w32(slot, fn);
        mem_w32(dicr, (mem_r32(dicr) & 0xFFFFFFu) | enable | 0x800000u);
    } else {
        mem_w32(slot, 0);
        mem_w32(dicr, ((mem_r32(dicr) & 0xFFFFFFu) | 0x800000u) & ~enable);
    }
    return old;
}

/* 800A2D28 */
u32 set_video_mode(u32 mode)
{
    
    const u32 old = mem_r32(K_VIDEO_MODE);
    mem_w32(K_VIDEO_MODE, mode);
    return old;
}

/* 800A2D3C */
u32 get_video_mode(void)
{
    
    return mem_r32(K_VIDEO_MODE);
}
