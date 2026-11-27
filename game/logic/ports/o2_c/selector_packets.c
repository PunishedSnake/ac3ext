/*
 * ports/o2_c/selector_packets.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/selector_packets.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 800F8AC4 */
u32 o2_selector_packets_init(void)
{
    
    GUEST_FRAME(frame, 72);
    const u32 kSelector = 0x80112E10u, kSpriteBytes = 20, kBankBytes = 40;
    for (u32 bank = 0; bank < 2; ++bank) {
        for (u32 slot = 0; slot < 2; ++slot) {
            for (u32 side = 0; side < 2; ++side) {
                const u32 sprite = mem_r32(kSelector) + (side ? 0x68 : 0x18)
                                   + kBankBytes * bank + kSpriteBytes * slot;
                mem_w8(sprite + 3, 4);
                mem_w8(sprite + 7, 0x66);
                for (u32 channel = 0; channel < 3; ++channel) mem_w8(sprite + 4 + channel, 128);
                if (!side) mem_w16(sprite + 14, 0xA18);
                mem_w16(sprite + 16, 48);
                mem_w16(sprite + 18, 88);
                if (side) mem_w16(sprite + 14, 0xA58);
            }
            mem_w32(FRAME_AT(frame, 16), 0);
            mem_w32(FRAME_AT(frame, 24), 0x66);
            mem_w32(FRAME_AT(frame, 28), 4);
            set_draw_mode(mem_r32(kSelector) + 0xB8 + 12 * bank, 0, 0, 0x4C, 0);
        }
    }
    return 0;
}
