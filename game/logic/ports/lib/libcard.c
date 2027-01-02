/*
 * ports/lib/libcard.c - translated from upstream AC3-decomp engine/sim/game/ports/lib/libcard.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DIRECTORY (0x800CBC98u)

#define K_BROKEN_SECTORS (0x800CBE78u)

#define K_FRAME (0x800CBED8u)

#define K_FRAME_SIZE (128u)

#define K_DIR_ENTRIES (15u)
#define K_DIR_ENTRY_SIZE (32u)
#define K_BROKEN_ENTRIES (20u)

#define K_DIR_FIRST_FRAME (1u)
#define K_BROKEN_FIRST_FRAME (16u)

#define K_ENTRY_FREE (0xA0u)

#define K_NO_LINK (0xFFFFu)

#define K_PATCH_VECTOR (0x0000DFFCu)

#define K_PATCH_ENTRY_A (0xA000DFACu)
#define K_PATCH_ENTRY_B (0xA000DF80u)

void card_frame_checksum(void)
{
    u32 x = 0;
    for (u32 k = 0; k < K_FRAME_SIZE - 1; ++k) x ^= mem_r8(K_FRAME + k);
    mem_w8(K_FRAME + K_FRAME_SIZE - 1, x);
}

bool card_frame_write(u32 chan, u32 frame)
{
    return psx_card_write(chan, frame, K_FRAME) == 1;
}

/* 1, or 0 if there is no unformatted card any more or a write failed. Only
 * then has the PS2's card been formatted as well (platform/ps2/card_store.c). */
u32 card_format(u32 fn, u32 chan)
{
    (void)fn;
    GUEST_FRAME(f, 0x38);
    if (!psx_card_blank(chan)) return 0;
    for (u32 i = 0; i < K_DIR_ENTRIES; ++i) {
        const u32 entry = K_DIRECTORY + K_DIR_ENTRY_SIZE * i;
        mem_fill(K_FRAME, 0, K_FRAME_SIZE);
        mem_fill(entry, 0, K_DIR_ENTRY_SIZE);
        mem_w32(entry, K_ENTRY_FREE);
        mem_w32(entry + 4, 0);
        mem_w16(entry + 8, K_NO_LINK);
        mem_copy(K_FRAME, entry, 16);
        mem_copy(K_FRAME + 16, entry + 16, 16);
        card_frame_checksum();
        if (!card_frame_write(chan, K_DIR_FIRST_FRAME + i)) return psx_card_format_commit(chan);
    }
    for (u32 i = 0; i < K_BROKEN_ENTRIES; ++i) {
        const u32 entry = K_BROKEN_SECTORS + 4 * i;
        mem_w32(entry, 0xFFFFFFFFu);
        mem_fill(K_FRAME, 0, K_FRAME_SIZE);
        mem_copy(K_FRAME, entry, 4);
        card_frame_checksum();
        if (!card_frame_write(chan, K_BROKEN_FIRST_FRAME + i)) return psx_card_format_commit(chan);
    }
    mem_fill(K_FRAME, 0, K_FRAME_SIZE);
    mem_w8(K_FRAME, 'M');
    mem_w8(K_FRAME + 1, 'C');
    card_frame_checksum();
    if (!card_frame_write(chan, 0)) return psx_card_format_commit(chan);
    mem_fill(K_FRAME, 0, K_FRAME_SIZE);
    if (psx_card_read(chan, 0, K_FRAME) != 1) return 0;
    if (psx_card_load(chan) != 1) return 0;
    return psx_card_format_commit(chan);
}

