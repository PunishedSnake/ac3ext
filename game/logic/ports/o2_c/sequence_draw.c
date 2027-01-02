/*
 * ports/o2_c/sequence_draw.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/sequence_draw.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 800F56D8 */
u32 o2_sequence_labels(u32 extraArg2, u32 extraArg3)
{
    
    GUEST_FRAME(frame, 48);
    const u32 kSequence = 0x80112E04u, kRecordBytes = 44, kCountInRecord = 41;
    for (u32 bank = 0; bank < 2; ++bank) {
        const u32 records = bank ? 0x270 : 0x110;
        const u32 labelY = bank ? 216 : 54, countY = bank ? 223 : 59;
        for (u32 row = 0; row < 8; ++row) {
            const u32 record = records + kRecordBytes * row;
            if (!mem_r8(mem_r32(kSequence) + record + kCountInRecord)) break;
            o2_text_at(178, labelY + 22 * row);
            o2_text_printf(mem_r32(kSequence) + record, labelY + 22 * row, extraArg2, extraArg3);
            o2_text_at(270, countY + 22 * row);
            o2_text_printf_zero(0x800CD14Cu, mem_r8(mem_r32(kSequence) + record + kCountInRecord), extraArg2, extraArg3);
        }
    }
    return 0;
}

/* 800F5834 */
u32 o2_sequence_clock_draw(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 kSequence = 0x80112E04u, kSeconds = 2, kRunning = 0;
    const u32 sequence = mem_r32(kSequence);
    const u32 ticks = mem_r16(mem_r32(G_SCENE) + 0x3BA);
    u32 hundredths = 0;
    if (mem_r8(sequence + kRunning)) {
        if (mem_r16s(sequence + kSeconds) < ((s32)(ticks / 30)))
            hundredths = ((u32)(lib_rand() % 30 + 30));
        else
            hundredths = (ticks % 30) * 100 / 30;
    }
    o2_text_at(30, 339);
    const s32 seconds = mem_r16s(mem_r32(kSequence) + kSeconds);
    const s32 minutes = seconds / 60;
    return o2_text_printf_zero(0x800CD154u, ((u32)(((s16)(minutes % 60)))), ((u32)(((s16)(seconds % 60)))), hundredths & 255u);
}

/* 800F5018 */
u32 o2_sequence_events(void)
{
    
    GUEST_FRAME(frame, 40);
    const u32 kSequence = 0x80112E04u, kSource = 0x80112E08u;
    const u32 kEventCursor = 1, kEvents = 0x390, kEventBytes = 8;
    const u32 kRecordBytes = 44, kLabelId = 40, kLabelCount = 41;
    u32 sequence = mem_r32(kSequence), source = mem_r32(kSource);
    u32 index = mem_r8(sequence + kEventCursor), total = mem_r8(source + 10);
    if (index >= total || index >= 64) return 0;
    u32 event = source + kEvents + kEventBytes * index;
    u32 destination = sequence + 16 + 4 * index;
    if (mem_r16s(sequence + 2) < mem_r16s(event + 2)) return 1;
    for (;;) {
        sequence = mem_r32(kSequence);
        if (mem_r8(sequence + kEventCursor) >= mem_r8(mem_r32(kSource) + 10)) return 1;
        const u32 id = mem_r8(event);
        const u32 category = id < 48 ? 1u : (id - 112u < 5 ? 2u : 0u);
        mem_w8(destination + 3, 1);
        mem_w8(destination, mem_r8(event + 4));
        mem_w8(destination + 1, mem_r8(event + 5));
        mem_w8(destination + 2, mem_r8(event + 1));
        sequence = mem_r32(kSequence);
        mem_w8(sequence + kEventCursor, mem_r8(sequence + kEventCursor) + 1);
        if (category) {
            const u32 bank = category == 1 ? 0x110u : 0x270u;
            const u32 countField = category == 1 ? 0x3D0u : 0x3D1u;
            sequence = mem_r32(kSequence);
            const u32 count = AC3_MIN(mem_r8(sequence + countField), 8u);
            u32 row = 0;
            while (row < count && mem_r8(sequence + bank + kRecordBytes * row + kLabelId) != id) ++row;
            if (row < count) {
                const u32 record = sequence + bank + kRecordBytes * row;
                mem_w8(record + kLabelCount, mem_r8(record + kLabelCount) + 1);
            } else if (row < 8) {
                mem_w8(sequence + bank + kRecordBytes * row + kLabelId, id);
                const u32 labels = category == 1 ? 0x8010E560u : 0x8010E620u;
                const u32 labelIndex = category == 1 ? id : id - 112u;
                const u32 src = mem_r32(labels + 4 * labelIndex), dst = sequence + bank + kRecordBytes * row;
                u32 n = 0;
                while (src && n + 1 < kLabelId && mem_r8(src + n)) {
                    mem_w8(dst + n, mem_r8(src + n));
                    ++n;
                }
                mem_w8(dst + n, 0);
                mem_w8(mem_r32(kSequence) + bank + kRecordBytes * row + kLabelCount, 1);
                sequence = mem_r32(kSequence);
                mem_w8(sequence + countField, mem_r8(sequence + countField) + 1);
            }
            sound_play(category == 1 ? 46 : 47);
        }
        sequence = mem_r32(kSequence); source = mem_r32(kSource);
        index = mem_r8(sequence + kEventCursor); total = mem_r8(source + 10);
        if (index >= total || index >= 64) return 1;
        event = source + kEvents + kEventBytes * index;
        destination = sequence + 16 + 4 * index;
        if (mem_r16s(sequence + 2) < mem_r16s(event + 2)) return 1;
    }
}

/* 800F5388 */
u32 o2_sequence_markers(u32 packet)
{
    
    GUEST_FRAME(frame, 104);
    const u32 kSequence = 0x80112E04u, kSource = 0x80112E08u, kMenu = 0x80112DC4u;
    const s32 sample = mem_r16s(mem_r32(kSequence) + 2) / 4;
    const u32 point = mem_r32(kSource) + 12 + 2 * (u32)AC3_MAX(0, AC3_MIN(sample, (0x390 - 12) / 2 - 1));
    const s32 scrollX = mem_r8(point), scrollY = mem_r8(point + 1);
    const u32 line = FRAME_AT(frame, 16), mode = FRAME_AT(frame, 32);
    for (u32 index = 0; index < 64; ++index) {
        const u32 marker = mem_r32(kSequence) + 16 + 4 * index;
        if (!mem_r8(marker + 3)) break;
        const s32 x = ((s32)(mem_r8(marker))) - scrollX;
        const s32 y = 2 * (scrollY - ((s32)(mem_r8(marker + 1))));
        for (u32 byte = 0; byte < 8; ++byte) mem_w8(mode + byte, 0);
        packet = o2_draw_mode_packet(mode, packet, mem_r32(mem_r32(kMenu) + 8));
        const u8 colours[5][3] = {{255,255,255}, {0,0,255}, {0,0,0}, {255,255,0}, {255,0,0}};
        const u32 type = mem_r8(marker + 2);
        if (type < 5)
            for (u32 channel = 0; channel < 3; ++channel) mem_w8(line + 8 + channel, colours[type][channel]);
        for (u32 diagonal = 0; diagonal < 2; ++diagonal) {
            const s32 stripeOffsets[] = {80, 78, 79};
            if (diagonal)
                for (u32 channel = 0; channel < 3; ++channel)
                    mem_w8(line + 8 + channel, mem_r8(line + 8 + channel) >> 1);
            for (u32 stripe = 0; stripe < 3; ++stripe) {
                if (stripe == 2)
                    for (u32 channel = 0; channel < 3; ++channel)
                        mem_w8(line + 8 + channel, mem_r8(line + 8 + channel) << 1);
                mem_w8(line + 11, 1);
                mem_w16(line, ((u32)(x + stripeOffsets[stripe])));
                mem_w16(line + 2, ((u32)(y + (diagonal ? 200 : 184))));
                mem_w16(line + 4, ((u32)(x + stripeOffsets[stripe] + 8)));
                mem_w16(line + 6, ((u32)(y + (diagonal ? 184 : 200))));
                packet = o2_line_flat(line, packet, mem_r32(mem_r32(kMenu) + 8));
            }
        }
        mem_w8(mode + 3, 0);
        packet = o2_draw_mode_packet(mode, packet, mem_r32(mem_r32(kMenu) + 8));
    }
    return packet;
}

