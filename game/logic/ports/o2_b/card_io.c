/*
 * ports/o2_b/card_io.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/card_io.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_PILOTS (0x80112DF0u)
#define K_CARD_ICONS (0x80112DECu)

#define K_FILE (60)
#define K_NAMES (692)
#define K_HEADER (744)

#define K_TRANSFER (822)
#define K_RETRIES (856)
#define K_OPERATION (858)

#define K_HEADER_OFFSET (640)
#define K_HEADER_BYTES (128)
#define K_CHECKSUM_SEED (0x41434533u)

static u32 pilots(void)
{ return mem_r32(K_PILOTS); }

static void begin_operation(void)
{
    const u32 state = pilots();
    if (!mem_r16(state + K_OPERATION)) {
        mem_w16(state + K_OPERATION, 1);
        mem_w16(state + K_RETRIES, 0);
    }
}

static bool retry(void)
{
    const u32 state = pilots();
    if (mem_r16s(state + K_RETRIES) >= 3) return false;
    mem_w16(state + K_RETRIES, mem_r16(state + K_RETRIES) + 1);
    return true;
}

static u32 header_checksum(void)
{
    const u32 header = mem_r32(pilots() + K_HEADER);
    u32 checksum = K_CHECKSUM_SEED;
    for (u32 offset = 4; offset < K_HEADER_BYTES; offset += 4) checksum ^= mem_r32(header + offset);
    return checksum;
}

/* 800E4EF0 */
u32 o2_card_header_read(u32 port, u32 resumePolling)
{
    
    GUEST_FRAME(frame, 32);
    if (!o2_cards_poll_end()) return 0;
    begin_operation();
    if (!mem_r8(pilots() + K_TRANSFER)) {
        const u32 handle = psx_file_open(pilots() + K_NAMES + 26 * port, 0x8001);
        mem_w32(pilots() + K_FILE, handle);
        if (handle == 0xFFFFFFFFu) {
            if (retry()) return 0;
            o2_cards_poll_begin();
            mem_w16(pilots() + K_OPERATION, 0);
            return 0xFFFFFFFFu;
        }
        psx_file_lseek(handle, K_HEADER_OFFSET, 0);
        psx_file_read(mem_r32(pilots() + K_FILE), mem_r32(pilots() + K_HEADER), K_HEADER_BYTES);
        mem_w8(pilots() + K_TRANSFER, 1);
    }
    const u32 event = o2_card_event_software(port, 0);
    if (event == 0xFFFFFFFFu) return 0;
    psx_file_close(mem_r32(pilots() + K_FILE));
    mem_w8(pilots() + K_TRANSFER, 0);
    const u32 checksum = header_checksum(), header = mem_r32(pilots() + K_HEADER);
    if (mem_r32(header) != checksum || mem_r32(header + 4) != 0x00990426u) {
        o2_cards_poll_begin();
        mem_w16(pilots() + K_OPERATION, 0);
        return 2;
    }
    if (event != 0) {
        if (retry()) return 0;
        mem_w16(pilots() + K_OPERATION, 0);
        o2_cards_poll_begin();
        return 0xFFFFFFFFu;
    }
    mem_w16(pilots() + K_OPERATION, 0);
    if (resumePolling == 1) o2_cards_poll_begin();
    return 1;
}

/* 800E5664 */
u32 o2_card_icons_write(u32 port, u32 resumePolling)
{
    
    GUEST_FRAME(frame, 32);
    if (!o2_cards_poll_end()) return 0;
    begin_operation();
    if (!mem_r8(pilots() + K_TRANSFER)) {
        const u32 handle = psx_file_open(pilots() + K_NAMES + 26 * port, 0x8002);
        mem_w32(pilots() + K_FILE, handle);
        if (handle == 0xFFFFFFFFu) {
            if (retry()) return 0;
            o2_cards_poll_begin();
            mem_w16(pilots() + K_OPERATION, 0);
            return 0xFFFFFFFFu;
        }
        psx_file_write(handle, mem_r32(K_CARD_ICONS), K_HEADER_OFFSET);
        mem_w8(pilots() + K_TRANSFER, 1);
    }
    const u32 event = o2_card_event_software(port, 0);
    if (event == 0xFFFFFFFFu) return 0;
    psx_file_close(mem_r32(pilots() + K_FILE));
    mem_w8(pilots() + K_TRANSFER, 0);
    if (event != 0) {
        if (retry()) return 0;
        mem_w16(pilots() + K_OPERATION, 0);
        o2_cards_poll_begin();
        return 0xFFFFFFFFu;
    }
    if (resumePolling == 1) o2_cards_poll_begin();
    return 1;
}

/* 800E57F0 */
u32 o2_card_header_write(u32 port, s32 slot, u32 resumePolling)
{
    
    GUEST_FRAME(frame, 32);
    if (!o2_cards_poll_end()) return 0;
    begin_operation();
    if (!mem_r8(pilots() + K_TRANSFER)) {
        u32 header = mem_r32(pilots() + K_HEADER);
        if (slot < 0) {
            mem_w8(header + 8, 0);
            mem_w32(mem_r32(pilots() + K_HEADER) + 12, 0);
        } else {
            mem_w8(header + 8, mem_r8(header + 8) | (1u << (((u32)(slot)) & 31)));
            header = mem_r32(pilots() + K_HEADER);
            mem_w32(header + 12, mem_r32(header + 12) + 1);
        }
        const u32 checksum = header_checksum();
        mem_w32(mem_r32(pilots() + K_HEADER), checksum);
        const u32 handle = psx_file_open(pilots() + K_NAMES + 26 * port, 0x8002);
        mem_w32(pilots() + K_FILE, handle);
        if (handle == 0xFFFFFFFFu) {
            if (retry()) return 0;
            o2_cards_poll_begin();
            mem_w16(pilots() + K_OPERATION, 0);
            return 0xFFFFFFFFu;
        }
        psx_file_lseek(handle, K_HEADER_OFFSET, 0);
        psx_file_write(mem_r32(pilots() + K_FILE), mem_r32(pilots() + K_HEADER), K_HEADER_BYTES);
        mem_w8(pilots() + K_TRANSFER, 1);
    }
    const u32 event = o2_card_event_software(port, 0);
    if (event == 0xFFFFFFFFu) return 0;
    psx_file_close(mem_r32(pilots() + K_FILE));
    mem_w8(pilots() + K_TRANSFER, 0);
    if (event != 0) {
        if (retry()) return 0;
        o2_cards_poll_begin();
        mem_w16(pilots() + K_OPERATION, 0);
        return 0xFFFFFFFFu;
    }
    if (resumePolling == 1) o2_cards_poll_begin();
    return 1;
}

/* 800E5100 */
u32 o2_card_slots_read(u32 port, u32 resumePolling)
{
    
    GUEST_FRAME(frame, 32);
    if (!o2_cards_poll_end()) return 0;
    const u32 kIndex = 80, G_SLOTS = 748, kBytes = 1152;
    const u32 state = pilots(), index = ((u32)(mem_r16s(state + kIndex)));
    if ((mem_r8(mem_r32(state + K_HEADER) + 8) >> (index & 31)) & 1) {
        if (!o2_cards_poll_end()) return 0;
        begin_operation();
        if (!mem_r8(pilots() + K_TRANSFER)) {
            const u32 handle = psx_file_open(pilots() + K_NAMES + 26 * port, 0x8001);
            mem_w32(pilots() + K_FILE, handle);
            if (handle == 0xFFFFFFFFu) {
                if (retry()) return 0;
                o2_cards_poll_begin();
                mem_w16(pilots() + K_OPERATION, 0); mem_w16(pilots() + kIndex, 0);
                return 0xFFFFFFFFu;
            }
            const u32 slot = ((u32)(mem_r16s(pilots() + kIndex)));
            psx_file_lseek(handle, 768 + kBytes * slot, 0);
            const u32 current = pilots(), currentSlot = ((u32)(mem_r16s(current + kIndex)));
            psx_file_read(mem_r32(current + K_FILE), mem_r32(current + G_SLOTS + 4 * currentSlot), kBytes);
            mem_w8(pilots() + K_TRANSFER, 1);
        }
        const u32 event = o2_card_event_software(port, 0);
        if (event == 0xFFFFFFFFu) return 0;
        psx_file_close(mem_r32(pilots() + K_FILE));
        mem_w8(pilots() + K_TRANSFER, 0);
        if (event != 0) {
            if (retry()) return 0;
            o2_cards_poll_begin();
            mem_w16(pilots() + K_OPERATION, 0); mem_w16(pilots() + kIndex, 0);
            return 0xFFFFFFFFu;
        }
        const u32 record = mem_r32(pilots() + G_SLOTS + 4 * ((u32)(mem_r16s(pilots() + kIndex))));
        u32 checksum = K_CHECKSUM_SEED;
        for (u32 offset = 4; offset < kBytes; offset += 4) checksum ^= mem_r32(record + offset);
        const u32 completedRecord = mem_r32(pilots() + G_SLOTS + 4 * ((u32)(mem_r16s(pilots() + kIndex))));
        if (mem_r32(completedRecord) != checksum) {
            o2_cards_poll_begin();
            mem_w16(pilots() + K_OPERATION, 0); mem_w16(pilots() + kIndex, 0);
            return 2;
        }
    }
    const u32 current = pilots();
    if (mem_r16s(current + kIndex) < 2) {
        mem_w16(current + kIndex, mem_r16(current + kIndex) + 1);
        return 0;
    }
    mem_w16(current + kIndex, 0);
    if (resumePolling == 1) o2_cards_poll_begin();
    return 1;
}

/* 800E53A0 */
u32 o2_card_records_read(u32 port, u32 slot, u32 resumePolling)
{
    
    GUEST_FRAME(frame, 40);
    if (!o2_cards_poll_end()) return 0;
    const u32 kIndex = 80, G_SLOTS = 748, kRecords = 764, kBytes = 384;
    const u32 state = pilots(), pilot = mem_r32(state + G_SLOTS + 4 * slot);
    const u32 shift = ((u32)(mem_r16s(state + kIndex))) & 31;
    if ((mem_r16s(pilot + 22) >> shift) & 1) {
        if (!o2_cards_poll_end()) return 0;
        begin_operation();
        if (!mem_r8(pilots() + K_TRANSFER)) {
            const u32 handle = psx_file_open(pilots() + K_NAMES + 26 * port, 0x8001);
            mem_w32(pilots() + K_FILE, handle);
            if (handle == 0xFFFFFFFFu) {
                if (retry()) return 0;
                mem_w16(pilots() + K_OPERATION, 0);
                o2_cards_poll_begin();
                mem_w16(pilots() + kIndex, 0);
                return 0xFFFFFFFFu;
            }
            const u32 index = ((u32)(mem_r16s(pilots() + kIndex)));
            psx_file_lseek(handle, 4224 + 2304 * slot + kBytes * index, 0);
            const u32 current = pilots(), currentIndex = ((u32)(mem_r16s(current + kIndex)));
            psx_file_read(mem_r32(current + K_FILE), mem_r32(current + kRecords + 4 * currentIndex), kBytes);
            mem_w8(pilots() + K_TRANSFER, 1);
        }
        const u32 event = o2_card_event_software(port, 0);
        if (event == 0xFFFFFFFFu) return 0;
        psx_file_close(mem_r32(pilots() + K_FILE));
        mem_w8(pilots() + K_TRANSFER, 0);
        if (event != 0) {
            if (retry()) return 0;
            mem_w16(pilots() + K_OPERATION, 0);
            o2_cards_poll_begin();
            mem_w16(pilots() + kIndex, 0);
            return 0xFFFFFFFFu;
        }
        const u32 record = mem_r32(pilots() + kRecords + 4 * ((u32)(mem_r16s(pilots() + kIndex))));
        u32 checksum = K_CHECKSUM_SEED;
        for (u32 offset = 4; offset < kBytes; offset += 4) checksum ^= mem_r32(record + offset);
        const u32 completedRecord = mem_r32(pilots() + kRecords + 4 * ((u32)(mem_r16s(pilots() + kIndex))));
        if (mem_r32(completedRecord) != checksum) {
            o2_cards_poll_begin();
            mem_w16(pilots() + K_OPERATION, 0); mem_w16(pilots() + kIndex, 0);
            return 2;
        }
    }
    const u32 current = pilots();
    if (mem_r16s(current + kIndex) < 6) {
        mem_w16(current + kIndex, mem_r16(current + kIndex) + 1);
        return 0;
    }
    if (resumePolling == 1) o2_cards_poll_begin();
    mem_w16(pilots() + K_OPERATION, 0); mem_w16(pilots() + kIndex, 0);
    return 1;
}

/* 800E5A28 */
u32 o2_card_slot_write(u32 port, u32 slot, u32 ending, u32 resumePolling)
{
    
    GUEST_FRAME(frame, 40);
    if (!o2_cards_poll_end()) return 0;
    begin_operation();
    if (ending < 6) {
        mem_w16(mem_r32(pilots() + 760) + 20, ending);
        const u32 saved = mem_r32(pilots() + 748 + 4 * slot);
        mem_w16(mem_r32(pilots() + 760) + 22, mem_r16(saved + 22));
        const u32 active = mem_r32(pilots() + 760);
        mem_w16(active + 22, mem_r16(active + 22) | (1u << ending));
    } else if (ending == 6) {
        mem_w16(mem_r32(pilots() + 760) + 20, 0);
        mem_w16(mem_r32(pilots() + 760) + 22, 0);
    }
    if (!mem_r8(pilots() + K_TRANSFER)) {
        const u32 active = mem_r32(pilots() + 760);
        u32 checksum = K_CHECKSUM_SEED;
        for (u32 offset = 4; offset < 1152; offset += 4) checksum ^= mem_r32(active + offset);
        mem_w32(active, checksum);
        const u32 handle = psx_file_open(pilots() + K_NAMES + 26 * port, 0x8002);
        mem_w32(pilots() + K_FILE, handle);
        if (handle == 0xFFFFFFFFu) {
            if (retry()) return 0;
            o2_cards_poll_begin();
            mem_w16(pilots() + K_OPERATION, 0);
            return 0xFFFFFFFFu;
        }
        psx_file_lseek(handle, 768 + 1152 * slot, 0);
        psx_file_write(mem_r32(pilots() + K_FILE), mem_r32(pilots() + 760), 1152);
        mem_w8(pilots() + K_TRANSFER, 1);
    }
    const u32 event = o2_card_event_software(port, 0);
    if (event == 0xFFFFFFFFu) return 0;
    psx_file_close(mem_r32(pilots() + K_FILE));
    mem_w8(pilots() + K_TRANSFER, 0);
    if (event) {
        if (retry()) return 0;
        mem_w16(pilots() + K_OPERATION, 0);
        o2_cards_poll_begin();
        return 0xFFFFFFFFu;
    }
    if (resumePolling == 1) o2_cards_poll_begin();
    return 1;
}

/* 800E5CA4 */
u32 o2_card_record_write(u32 port, u32 slot, u32 ending, u32 resumePolling)
{
    
    GUEST_FRAME(frame, 40);
    if (!o2_cards_poll_end()) return 0;
    begin_operation();
    if (!mem_r8(pilots() + K_TRANSFER)) {
        const u32 record = mem_r32(pilots() + 788);
        u32 checksum = K_CHECKSUM_SEED;
        for (u32 offset = 4; offset < 384; offset += 4) checksum ^= mem_r32(record + offset);
        mem_w32(record, checksum);
        const u32 handle = psx_file_open(pilots() + K_NAMES + 26 * port, 0x8002);
        mem_w32(pilots() + K_FILE, handle);
        if (handle == 0xFFFFFFFFu) {
            if (retry()) return 0;
            o2_cards_poll_begin();
            mem_w16(pilots() + K_OPERATION, 0);
            return 0xFFFFFFFFu;
        }
        psx_file_lseek(handle, 4224 + 2304 * slot + 384 * ending, 0);
        psx_file_write(mem_r32(pilots() + K_FILE), mem_r32(pilots() + 788), 384);
        mem_w8(pilots() + K_TRANSFER, 1);
    }
    const u32 event = o2_card_event_software(port, 0);
    if (event == 0xFFFFFFFFu) return 0;
    psx_file_close(mem_r32(pilots() + K_FILE));
    mem_w8(pilots() + K_TRANSFER, 0);
    if (event) {
        if (retry()) return 0;
        o2_cards_poll_begin();
        mem_w16(pilots() + K_OPERATION, 0);
        return 0xFFFFFFFFu;
    }
    if (resumePolling == 1) o2_cards_poll_begin();
    return 1;
}
