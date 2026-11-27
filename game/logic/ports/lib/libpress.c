/*
 * ports/lib/libpress.c - translated from upstream AC3-decomp engine/sim/game/ports/lib/libpress.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_VLC_SIZE (0x800BBC04u)

#define K_VLC_STATE (0x800BBC08u)

#define K_VLC_END (0x800BBC2Cu)

#define K_VLC_PACKED (0x800BBC34u)

#define K_DMA0_MADR (0x800BBBC4u)
#define K_DMA0_BCR (0x800BBBC8u)
#define K_DMA0_CHCR (0x800BBBCCu)

#define K_DMA1_MADR (0x800BBBD0u)
#define K_DMA1_BCR (0x800BBBD4u)
#define K_DMA1_CHCR (0x800BBBD8u)

#define K_MDEC_DATA (0x800BBBF4u)

#define K_MDEC_CTRL (0x800BBBF8u)

#define K_DMA_DPCR (0x800BBBFCu)

#define K_QUANT_TABLE (0x800BBAB4u)
#define K_SCALE_TABLE (0x800BBB38u)

#define K_MDEC_RESET (0x80000000u)
#define K_MDEC_ENABLE (0x60000000u)

#define K_MDEC_IN_BUSY (0x20000000u)

#define K_DMA_BUSY (0x01000000u)

#define K_SYNC_POLLS (0x100000u)

#define K_ALL (0xFFFFFFu)

#define K_END_OF_BLOCK (0xFE00u)

#define K_ESCAPE (0x7C1Fu)

#define K_END_V2 (0x1FFu)
#define K_END_V3 (0x3FFu)

#define K_LUMA_DC (0x000u)

#define K_CHROMA_DC (0x400u)

#define K_AC (0x800u)

#define K_AC_LONG (0x10800u)

#define K_TABLE_HALFWORDS (0x8800u)

typedef struct Vlc {
    u32 src;
    u32 dst;
    u32 bits;
    u32 fill;
    u32 qscale;
    u32 block;
    u32 dc[3];
} Vlc;

/* 800ACEA4 */
u32 mdec_timeout(u32 )
{
    
    GUEST_FRAME(f, 0x18);
    mem_w32(mem_r32(K_MDEC_CTRL), K_MDEC_RESET);
    mem_w32(mem_r32(K_DMA0_CHCR), 0);
    mem_w32(mem_r32(K_DMA1_CHCR), 0);
    (void)mem_r32(mem_r32(K_DMA1_CHCR));
    mem_w32(mem_r32(K_MDEC_CTRL), K_MDEC_ENABLE);
    return 0;
}

s32 mdec_wait(u32 reg_ptr, u32 busy, u32 name)
{
    GUEST_FRAME(f, 0x20);
    const u32 polls = FRAME_AT(f, 0x10);
    mem_w32(polls, K_SYNC_POLLS);
    if (!(mem_r32(mem_r32(reg_ptr)) & busy)) return 0;
    do {
        mem_w32(polls, mem_r32(polls) - 1);
        if (mem_r32(polls) == 0xFFFFFFFFu) {
            mdec_timeout(name);
            return -1;
        }
    } while (mem_r32(mem_r32(reg_ptr)) & busy);
    return 0;
}

/* 800ACD64 */
s32 mdec_in_sync(void)
{
    
    return mdec_wait(K_MDEC_CTRL, K_MDEC_IN_BUSY, 0x80025124u);
}

/* 800ACDF8 */
s32 mdec_out_sync(void)
{
    
    return mdec_wait(K_DMA1_CHCR, K_DMA_BUSY, 0x80025134u);
}

/* 800ACE8C */
u32 mdec_status(void)
{
    
    return mem_r32(mem_r32(K_MDEC_CTRL));
}

/* 800ACC48 */
u32 mdec_in(u32 buf, u32 words)
{
    
    GUEST_FRAME(f, 0x20);
    mdec_in_sync();
    const u32 dpcr = mem_r32(K_DMA_DPCR);
    mem_w32(dpcr, mem_r32(dpcr) | 0x88u);
    mem_w32(mem_r32(K_DMA0_MADR), buf + 4);
    mem_w32(mem_r32(K_DMA0_BCR), ((words >> 5) << 16) | 0x20u);
    mem_w32(mem_r32(K_MDEC_DATA), mem_r32(buf));
    const u32 chcr = mem_r32(K_DMA0_CHCR);
    mem_w32(chcr, 0x01000201u);
    return chcr;
}

/* 800ACCD8 */
u32 mdec_out(u32 buf, u32 words)
{
    
    GUEST_FRAME(f, 0x20);
    mdec_out_sync();
    const u32 dpcr = mem_r32(K_DMA_DPCR);
    mem_w32(dpcr, mem_r32(dpcr) | 0x88u);
    mem_w32(mem_r32(K_DMA1_CHCR), 0);
    mem_w32(mem_r32(K_DMA1_MADR), buf);
    mem_w32(mem_r32(K_DMA1_BCR), ((words >> 5) << 16) | 0x20u);
    const u32 chcr = mem_r32(K_DMA1_CHCR);
    mem_w32(chcr, 0x01000200u);
    return chcr;
}

/* 800ACB58 */
u32 mdec_reset(u32 mode)
{
    
    GUEST_FRAME(f, 0x18);
    if (mode == 0) {
        mem_w32(mem_r32(K_MDEC_CTRL), K_MDEC_RESET);
        mem_w32(mem_r32(K_DMA0_CHCR), 0);
        mem_w32(mem_r32(K_DMA1_CHCR), 0);
        mem_w32(mem_r32(K_MDEC_CTRL), K_MDEC_ENABLE);
        mdec_in(K_QUANT_TABLE, 0x20);
        return mdec_in(K_SCALE_TABLE, 0x20);
    }
    if (mode == 1) {
        mem_w32(mem_r32(K_MDEC_CTRL), K_MDEC_RESET);
        mem_w32(mem_r32(K_DMA0_CHCR), 0);
        mem_w32(mem_r32(K_DMA1_CHCR), 0);
        (void)mem_r32(mem_r32(K_DMA1_CHCR));
        mem_w32(mem_r32(K_MDEC_CTRL), K_MDEC_ENABLE);
        return K_MDEC_ENABLE;
    }
    return 0;
}

/* 800ACF28 */
u32 dct_vlc_size(u32 n)
{
    
    const u32 old = mem_r32(K_VLC_SIZE);
    mem_w32(K_VLC_SIZE, ((s32)(n - 1)) <= 0 ? K_ALL : 2 * n);
    return old;
}

/* 800AD2A8 */
void dct_vlc_build(u32 table)
{
    
    const u32 kEnd = 0xF00u;
    u32 src = K_VLC_PACKED, dst = table, back = 0;
    do {
        const u32 c = mem_r8(src++);
        if (c < 0xF0u) {
            for (u32 i = 0; i <= c; ++i, ++dst) mem_w8(dst, back ? mem_r8(dst - back) : mem_r8(src++));
        } else {
            back = 0;
            if (c != 0xF0u) back = ((c << 8) | mem_r8(src++)) - 0xF0FFu;
        }
    } while (back != kEnd);
    for (u32 i = 4; i < K_TABLE_HALFWORDS; ++i) {
        const u32 h = table + 2 * i;
        mem_w16(h, mem_r16(h) ^ mem_r16(h - 8));
    }
}

/* 800ACF58 */
u32 dct_vlc2(u32 bs, u32 buf, u32 table)
{
    
    const u32 count = mem_r32(K_VLC_SIZE);
    Vlc s = {0};
    u32 limit;
    bool resume = bs == 0;
    if (resume) {
        s.src = mem_r32(K_VLC_STATE);
        s.dst = mem_r32(K_VLC_STATE + 4);
        s.bits = mem_r32(K_VLC_STATE + 8);
        s.fill = mem_r32(K_VLC_STATE + 12);
        s.qscale = mem_r32(K_VLC_STATE + 16);
        s.block = mem_r32(K_VLC_STATE + 20);
        for (u32 k = 0; k < 3; ++k) s.dc[k] = mem_r32(K_VLC_STATE + 24 + 4 * k);
        limit = s.dst + 2 * count;
    } else {
        limit = buf + 2 * count;
        const u32 header = mem_r32(bs);
        s.qscale = ((u32)(mem_r16(bs + 4))) << 10;
        const u32 version = mem_r16(bs + 6);
        const u32 hi = mem_r16(bs + 8), lo = mem_r16(bs + 10);
        s.block = ((s32)(version - 3)) >= 0 ? 1u : 0u;
        s.src = bs + 12;
        s.bits = (hi << 16) | lo;
        s.fill = 0;
        mem_w32(buf, header);
        mem_w32(K_VLC_END, buf + 4 + 4 * (header & 0xFFFFu));
        s.dst = buf + 4;
    }
    void use(u32 n) {
        s.fill += n;
        const bool refill = (s.fill & 0x10u) != 0;
        s.fill &= 0xFu;
        if (refill) {
            s.bits |= ((u32)(mem_r16(s.src))) << s.fill;
            s.src += 2;
        }
    }
    void put(u32 h) {
        mem_w16(s.dst, h);
        s.dst += 2;
    }

    for (;;) {
        if (!resume) {
            const u32 dc_slot = s.dst;
            const u32 code = s.bits >> 22;
            if (s.block == 0) {
                if (code == K_END_V2) break;
                s.bits <<= 10;
                use(10);
                put(s.qscale | code);
            } else {
                if (code == K_END_V3) break;
                const u32 e = table + (s.block < 3 ? K_CHROMA_DC : K_LUMA_DC) + 4 * (s.bits >> 24);
                const u32 length = mem_r16(e), size = mem_r16(e + 2);
                s.bits <<= length & 31u;
                u32 diff = 0;
                if (size) {
                    const u32 down = (32 - size) & 31u;
                    diff = s.bits >> down;
                    const bool negative = ((s32)(s.bits)) >= 0;
                    s.bits <<= size & 31u;
                    if (negative) diff -= 0xFFFFFFFFu >> down;
                    s.fill += size;
                }
                use(length);
                u32 *pred = s.block > 2 ? &s.dc[2] : &s.dc[s.block - 1];
                *pred += diff;
                put(s.qscale | ((*pred << 2) & 0x3FFu));
                if (++s.block == 7) s.block = 1;
            }
            if (((s32)(dc_slot - limit)) >= 0) {
                mem_w32(K_VLC_STATE, s.src);
                mem_w32(K_VLC_STATE + 4, s.dst);
                mem_w32(K_VLC_STATE + 8, s.bits);
                mem_w32(K_VLC_STATE + 12, s.fill);
                mem_w32(K_VLC_STATE + 16, s.qscale);
                mem_w32(K_VLC_STATE + 20, s.block);
                for (u32 k = 0; k < 3; ++k) mem_w32(K_VLC_STATE + 24 + 4 * k, s.dc[k]);
                return 1;
            }
        }
        resume = false;

        for (bool block_end = false; !block_end;) {
            u32 e = table + K_AC + 8 * (s.bits >> 19);
            u32 first = mem_r32(e), more = 0;
            if (first) {
                more = mem_r32(e + 4);
            } else {
                s.bits <<= 8;
                use(8);
                e = table + K_AC_LONG + 4 * (s.bits >> 23);
                first = mem_r32(e);
            }
            const u32 length = first & 0xFFu;
            s.bits <<= length & 31u;
            use(length);
            const u32 out[3] = {first >> 16, more & 0xFFFFu, more >> 16};
            for (u32 k = 0; k < 3; ++k) {
                if (k == 1 && !more) break;
                if (k == 2 && !out[2]) break;
                if (out[k] == K_ESCAPE) {
                    put(s.bits >> 16);
                    const u32 next = mem_r16(s.src);
                    s.src += 2;
                    s.bits = (s.bits << 16) | (next << s.fill);
                    break;
                }
                put(out[k]);
                if (out[k] == K_END_OF_BLOCK) {
                    block_end = true;
                    break;
                }
            }
        }
    }

    const u32 end = mem_r32(K_VLC_END);
    for (; ((s32)(s.dst - end)) < 0; s.dst += 2) mem_w16(s.dst, K_END_OF_BLOCK);
    return 0;
}
