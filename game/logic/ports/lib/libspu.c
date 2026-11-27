/*
 * ports/lib/libspu.c - translated from upstream AC3-decomp engine/sim/game/ports/lib/libspu.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_SPU_REGS (0x800B47C4u)

#define K_SPU_DMA_CHCR (0x800B47D8u)

#define K_TRANSFER_ADDR (0x800B47DCu)

#define K_SEMITONES (0x800B4C34u)

#define K_FINE_STEPS (0x800B4C4Cu)

#define K_REG_TRANSFER_ADDR (0x1A6u)
#define K_REG_FIFO (0x1A8u)
#define K_REG_CNT (0x1AAu)
#define K_REG_STAT (0x1AEu)

#define K_CNT_TRANSFER_MODE (0x30u)
#define K_CNT_MANUAL_WRITE (0x10u)

#define K_STAT_BUSY (0x400u)
#define K_STAT_MODE (0x7FFu)

#define K_BLOCK (64u)

#define K_TIMEOUT (0xF00u)

/* 8009F458 */
void spu_write_by_io(u32 src, u32 size)
{
    
    GUEST_FRAME(f, 0x28);
    u32 spu = mem_r32(K_SPU_REGS);
    const u32 addr = mem_r16(K_TRANSFER_ADDR);
    const u32 mode = mem_r16(spu + K_REG_STAT) & K_STAT_MODE;
    mem_w16(spu + K_REG_TRANSFER_ADDR, addr);
    while (size) {
        const u32 n = size < K_BLOCK + 1 ? size : K_BLOCK;
        if (((s32)(n)) > 0) {
            spu = mem_r32(K_SPU_REGS);
            for (u32 i = 0; ((s32)(i)) < ((s32)(n)); i += 2, src += 2)
                mem_w16(spu + K_REG_FIFO, mem_r16(src));
        }
        spu = mem_r32(K_SPU_REGS);
        mem_w16(spu + K_REG_CNT, (mem_r16(spu + K_REG_CNT) & ~K_CNT_TRANSFER_MODE & 0xFFFFu) | K_CNT_MANUAL_WRITE);
        if (mem_r16(mem_r32(K_SPU_REGS) + K_REG_STAT) & K_STAT_BUSY) {
            for (u32 polls = 1;; ++polls) {
                if (polls > K_TIMEOUT) break;
                if (!(mem_r16(mem_r32(K_SPU_REGS) + K_REG_STAT) & K_STAT_BUSY)) break;
            }
        }
        size -= n;
    }
    spu = mem_r32(K_SPU_REGS);
    mem_w16(spu + K_REG_CNT, mem_r16(spu + K_REG_CNT) & ~K_CNT_TRANSFER_MODE & 0xFFFFu);
    if ((mem_r16(spu + K_REG_STAT) & K_STAT_MODE) != mode) {
        for (u32 polls = 1;; ++polls) {
            if (polls > K_TIMEOUT) break;
            if ((mem_r16(mem_r32(K_SPU_REGS) + K_REG_STAT) & K_STAT_MODE) == mode) break;
        }
    }
}

void spu_dma_start(u32 mode_bits)
{
    const u32 chcr = mem_r32(K_SPU_DMA_CHCR);
    mem_w32(chcr, (mem_r32(chcr) & 0xF0FFFFFFu) | mode_bits);
}

/* 8009FC60 */
void spu_dma_start_a(void)
{
    
    spu_dma_start(0x20000000u);
}

/* 8009FC88 */
void spu_dma_start_b(void)
{
    
    spu_dma_start(0x22000000u);
}

/* 800A1E98 */
u32 spu_note2pitch(u32 cen_hi, u32 cen_lo, u32 note, u32 fine)
{
    
    const u32 tune = (fine + cen_lo) & 0xFFFFu;
    const s32 semis = ((s16)(note + (tune >> 7) - cen_hi));
    const s32 octave = semis / 12;
    s32 rem = semis - octave * 12;
    s32 shift = octave - 2;
    if (((s16)(rem)) < 0) {
        rem += 12;
        shift = octave - 3;
    }
    const u32 semitone = mem_r16(K_SEMITONES + 2u * ((u32)(((s16)(rem)))));
    const u32 step = mem_r16(K_FINE_STEPS + 2u * (tune & 0x7Fu));
    u32 pitch = ((u32)(((s32)(semitone * step)) >> 16));
    shift = ((s16)(shift));
    if (shift >= 0) {
        pitch = 0x3FFF;
    } else {
        const u32 down = ((u32)(-shift));
        pitch = wrap_shr(pitch + wrap_shl(1u, down - 1), down);
    }
    return pitch & 0xFFFFu;
}

/* 800A1F68 */
u32 spu_pitch2note(u32 cen_hi, u32 cen_lo, u32 pitch, u32 t2_in, u32 t1_in)
{
    
    if ((pitch & 0xFFFFu) >= 0x4000u) pitch = 0x3FFF;
    const u32 p = pitch & 0xFFFFu;
    u32 top = 0;
    for (u32 b = 0; b < 14; ++b)
        if ((p >> b) & 1u) top = b;
    const u32 norm = (p << (15 - top)) & 0xFFFFu;
    u32 semitone = t2_in;
    for (s32 k = 11; k >= 0; --k) {
        if (norm >= mem_r16(K_SEMITONES + 2u * ((u32)(k)))) {
            semitone = ((u32)(k));
            break;
        }
    }
    const u32 rest = wrap_divu(norm << 15, mem_r16(K_SEMITONES + 2u * (semitone & 0xFFFFu))).lo & 0xFFFFu;
    u32 step = t1_in;
    for (s32 k = 0x7F; k >= 0; --k) {
        if (rest >= mem_r16(K_FINE_STEPS + 2u * ((u32)(k)))) {
            step = ((u32)(k));
            break;
        }
    }
    const u32 tune = cen_lo + step + 1;
    const u32 note = cen_hi + (top - 12) * 12 + semitone + ((tune & 0xFFFFu) >> 7);
    return ((note & 0xFFFFu) << 8) | (tune & 0x7Eu);
}
