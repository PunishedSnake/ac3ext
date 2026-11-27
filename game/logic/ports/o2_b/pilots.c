/*
 * ports/o2_b/pilots.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/pilots.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_PILOTS (0x80112DF0u)

#define K_HEADER (744)
#define K_SLOTS (748)
#define K_ACTIVE (760)
#define K_RECORDS (764)

#define K_POLL_ENABLED (40)
#define K_NAME (8)
#define K_PROGRESS_BITS (22)

/* 800E25D4 */
u32 o2_cards_poll_begin(void)
{
    
    const u32 pilots = mem_r32(K_PILOTS);
    mem_w8(pilots + 844, 1); mem_w32(pilots + K_POLL_ENABLED, 1);
    mem_w8(pilots + 840, 0); mem_w8(pilots + 842, 0); mem_w8(pilots + 848, 0);
    mem_w16(pilots + 48, 0);
    mem_w8(pilots + 845, 1);
    mem_w8(pilots + 841, 0); mem_w8(pilots + 843, 0); mem_w8(pilots + 849, 0);
    mem_w16(pilots + 50, 0); mem_w32(pilots + 852, 0);
    return 1;
}

/* 800E264C */
u32 o2_cards_poll_end(void)
{
    
    const u32 pilots = mem_r32(K_PILOTS);
    const u32 first = mem_r8(pilots + 844);
    mem_w32(pilots + K_POLL_ENABLED, 0);
    return first == 0 && mem_r8(pilots + 845) == 0;
}

/* 800E2874 */
u32 o2_card_events_software(void)
{
    
    GUEST_FRAME(frame, 24);
    u32 result = 0;
    for (u32 field = 4; field <= 16; field += 4)
        result = psx_test_event(mem_r32(mem_r32(K_PILOTS) + field));
    return result;
}

/* 800E28E0 */
u32 o2_card_events_hardware(void)
{
    
    GUEST_FRAME(frame, 24);
    u32 result = 0;
    for (u32 field = 20; field <= 32; field += 4)
        result = psx_test_event(mem_r32(mem_r32(K_PILOTS) + field));
    return result;
}

/* 800E2A2C */
u32 o2_card_clock(void)
{
    
    return mem_r32(mem_r32(G_SCENE) + 32);
}

/* 800E2A44 */
u32 o2_pilot_name_load(void)
{
    
    GUEST_FRAME(frame, 24);
    return libc_strcpy(mem_r32(G_SCENE) + 2376, mem_r32(mem_r32(K_PILOTS) + K_ACTIVE) + K_NAME);
}

/* 800E2A7C */
u32 o2_pilot_name_store(void)
{
    
    GUEST_FRAME(frame, 24);
    return libc_strcpy(mem_r32(mem_r32(K_PILOTS) + K_ACTIVE) + K_NAME, mem_r32(G_SCENE) + 2376);
}

/* 800E30A4 */
u32 o2_pilot_slot_load(u32 slot)
{
    
    const u32 pilots = mem_r32(K_PILOTS);
    const u32 source = mem_r32(pilots + K_SLOTS + 4 * slot);
    const u32 destination = mem_r32(pilots + K_ACTIVE);
    for (u32 offset = 0; offset < 1152; offset += 16) {
        const u32 words[] = {mem_r32(source + offset), mem_r32(source + offset + 4),
                             mem_r32(source + offset + 8), mem_r32(source + offset + 12)};
        for (u32 word = 0; word < 4; ++word) mem_w32(destination + offset + 4 * word, words[word]);
    }
    return destination + 1152;
}

/* 800E3640 */
u32 o2_pilot_slots_clear(void)
{
    
    const u32 header = mem_r32(mem_r32(K_PILOTS) + K_HEADER);
    mem_w8(header + 8, 0);
    return header;
}

/* 800E3658 */
u32 o2_pilot_slot_reset(s32 slot)
{
    
    GUEST_FRAME(frame, 24);
    if (slot >= 3) return 0x80110000u;
    const u32 pointer = mem_r32(K_PILOTS) + (slot == -1 ? K_ACTIVE : K_SLOTS + 4 * ((u32)(slot)));
    mem_w16(mem_r32(pointer) + K_PROGRESS_BITS, 0);
    return libc_strcpy(mem_r32(pointer) + K_NAME, mem_r32(G_SCENE) + 2376);
}

/* 800E3AE8 */
u32 o2_pilot_header_reset(void)
{
    
    mem_w32(mem_r32(mem_r32(K_PILOTS) + K_HEADER) + 4, 0x00990426u);
    mem_w8(mem_r32(mem_r32(K_PILOTS) + K_HEADER) + 8, 0);
    mem_w8(mem_r32(mem_r32(K_PILOTS) + K_HEADER) + 9, 0);
    for (u32 byte = 0; byte < 112; ++byte)
        mem_w8(mem_r32(mem_r32(K_PILOTS) + K_HEADER) + 16 + byte, 0);
    const u32 header = mem_r32(mem_r32(K_PILOTS) + K_HEADER);
    mem_w32(header + 12, 0);
    return header;
}

/* 800E3B5C */
u32 o2_pilot_header_init(void)
{
    
    GUEST_FRAME(frame, 24);
    return o2_pilot_header_reset();
}

/* 800E415C */
u32 o2_cards_poll_disable(void)
{
    
    const u32 pilots = mem_r32(K_PILOTS);
    mem_w32(pilots + K_POLL_ENABLED, 0);
    return pilots;
}

/* 800E419C */
u32 o2_card_events_close(void)
{
    
    GUEST_FRAME(frame, 24);
    psx_enter_critical_section();
    for (u32 field = 4; field <= 28; field += 4)
        psx_close_event(mem_r32(mem_r32(K_PILOTS) + field));
    return psx_exit_critical_section();
}

/* 800E425C */
u32 o2_pilot_name(u32 slot)
{
    
    if (slot == 0) return mem_r32(mem_r32(K_PILOTS) + K_ACTIVE) + K_NAME;
    if (((s32)(slot)) < 4)
        return mem_r32(mem_r32(K_PILOTS) + K_SLOTS + 4 * (slot - 1)) + K_NAME;
    return 0x800CCDB4u;
}

/* 800E42AC */
u32 o2_pilot_progress_bit(u32 slot, u32 bit)
{
    
    const u32 field = slot == 0xFFFFFFFFu ? K_ACTIVE : K_SLOTS + 4 * slot;
    const s32 bits = mem_r16s(mem_r32(mem_r32(K_PILOTS) + field) + K_PROGRESS_BITS);
    return ((u32)(bits >> (bit & 31))) & 1;
}

/* 800E430C */
u32 o2_card_selection(void)
{
    
    return ((u32)(mem_r16s(mem_r32(K_PILOTS) + 78)));
}

/* 800E4324 */
u32 o2_pilot_slot_used(u32 slot)
{
    
    if (slot >= 3) return 0xFFFFFFFFu;
    return (mem_r8(mem_r32(mem_r32(K_PILOTS) + K_HEADER) + 8) >> slot) & 1;
}

/* 800E435C */
u32 o2_pilot_record_name(u32 index)
{
    
    const u32 record = mem_r32(mem_r32(K_PILOTS) + K_RECORDS + 4 * (index & 255));
    return mem_r32(0x8010B1B8u + 4 * mem_r8(record + 274));
}

/* 800E4394 */
u32 o2_pilot_record_code(void)
{
    
    return mem_r8(mem_r32(mem_r32(K_PILOTS) + 788) + 274);
}

/* 800E44E0 */
u32 o2_pilot_record_label(u32 index)
{
    
    const u32 record = mem_r32(mem_r32(K_PILOTS) + K_RECORDS + 4 * (index & 255));
    return mem_r32(0x8010B06Cu + 4 * mem_r8(record + 275));
}

/* 800E4518 */
u32 o2_pilot_record_category(u32 index)
{
    
    const u32 record = mem_r32(mem_r32(K_PILOTS) + K_RECORDS + 4 * (index & 255));
    const u32 category = mem_r8(0x8010B178u + mem_r8(record + 275));
    return mem_r32(0x8010B160u + 4 * category);
}

/* 800E4560 */
u32 o2_pilot_default_name(void)
{
    
    return 0x800CCDB4u;
}

/* 800E456C */
u32 o2_pilot_slot_mask(void)
{
    
    return mem_r8(mem_r32(mem_r32(K_PILOTS) + K_HEADER) + 8);
}

/* 800E458C */
u32 o2_pilot_progress(void)
{
    
    return ((u32)(mem_r16s(mem_r32(mem_r32(K_PILOTS) + K_ACTIVE) + K_PROGRESS_BITS)));
}

/* 800E45AC */
u32 o2_pilot_ending_label(u32 slot)
{
    
    const u32 record = mem_r32(mem_r32(K_PILOTS) + K_SLOTS + 4 * slot);
    return mem_r32(0x8010B1C8u + 4 * mem_r8(record + 1124));
}

/* 800E45E0 */
u32 o2_pilot_option_first(void)
{
    
    return mem_r32(mem_r32(K_PILOTS) + K_ACTIVE) + 1116;
}

/* 800E45F8 */
u32 o2_pilot_option_second(void)
{
    
    return mem_r32(mem_r32(K_PILOTS) + K_ACTIVE) + 1117;
}

/* 800E4610 */
u32 o2_pilot_option_third(void)
{
    
    return mem_r32(mem_r32(K_PILOTS) + K_ACTIVE) + 1118;
}

/* 800E4628 */
u32 o2_pilot_option_fourth(void)
{
    
    return mem_r32(mem_r32(K_PILOTS) + K_ACTIVE) + 1120;
}

/* 800E4640 */
u32 o2_pilot_record_code_set(u32 value)
{
    
    const u32 record = mem_r32(mem_r32(K_PILOTS) + 788);
    mem_w8(record + 274, value);
    return record;
}

/* 800E4658 */
u32 o2_pilot_option_first_set(u32 value)
{
    
    const u32 record = mem_r32(mem_r32(K_PILOTS) + K_ACTIVE);
    mem_w8(record + 1116, value);
    return record;
}

/* 800E4670 */
u32 o2_pilot_option_second_set(u32 value)
{
    
    const u32 record = mem_r32(mem_r32(K_PILOTS) + K_ACTIVE);
    mem_w8(record + 1117, value);
    return record;
}

/* 800E4688 */
u32 o2_pilot_option_third_set(u32 value)
{
    
    const u32 record = mem_r32(mem_r32(K_PILOTS) + K_ACTIVE);
    mem_w8(record + 1118, value);
    return record;
}

/* 800E46A0 */
u32 o2_pilot_slot_find(void)
{
    
    GUEST_FRAME(frame, 40);
    for (u32 slot = 0; slot < 3; ++slot) {
        const u32 pilots = mem_r32(K_PILOTS);
        if (!(mem_r8(mem_r32(pilots + K_HEADER) + 8) & (1u << slot))) continue;
        const u32 record = mem_r32(pilots + K_SLOTS + 4 * slot);
        if (libc_strcmp(record + K_NAME, mem_r32(G_SCENE) + 2376)) continue;
        const u32 selected = mem_r32(mem_r32(K_PILOTS) + K_SLOTS + 4 * slot);
        if (mem_r32(selected + 4) == mem_r32(mem_r32(G_SCENE) + 2408)) return slot;
    }
    return 0xFFFFFFFFu;
}

/* 800E47B0 */
u32 o2_card_file_create(u32 port)
{
    
    GUEST_FRAME(frame, 32);
    if (!o2_cards_poll_end()) return 0;
    const u32 handle = psx_file_open(mem_r32(K_PILOTS) + 692 + 26 * port, 0x20200u);
    mem_w32(mem_r32(K_PILOTS) + 60, handle);
    psx_file_close(handle);
    o2_cards_poll_begin();
    return handle == 0xFFFFFFFFu ? 0xFFFFFFFFu : 1u;
}

/* 800E4760 */
u32 o2_card_format(u32 slot)
{
    
    GUEST_FRAME(frame, 24);
    if (!o2_cards_poll_end()) return 0;
    const u32 result = card_format(0x800AD808u, slot << 4);
    o2_cards_poll_begin();
    return result == 1 ? 1u : 0xFFFFFFFFu;
}

/* 800E5EA0 */
u32 o2_pilot_name_assign(u32 name)
{
    
    GUEST_FRAME(frame, 24);
    return libc_strcpy(mem_r32(mem_r32(K_PILOTS) + K_ACTIVE) + K_NAME, name);
}

/* 800E2F44 */
void o2_pilot_summary_store(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 selected = mem_r32(G_SCENE) + 2396;
    const u32 record = mem_r32(mem_r32(K_PILOTS) + K_RECORDS + 6 * 4);
    mem_w32(record + 276, mem_r32(selected + 1744));
    mem_w8(record + 275, mem_r8(mem_r32(G_SCENE) + 908));
    mem_w8(record + 274, mem_r8(mem_r32(G_SCENE) + 916));
    for (u32 mission = 0; mission < 60; ++mission) {
        mem_w16(record + 4 + 2 * mission, mem_r16(selected + 584 + 2 * mission));
        mem_w8(record + 154 + mission, mem_r8(selected + 1264 + 4 * mission));
        mem_w8(record + 214 + mission, mem_r8(selected + 1504 + 4 * mission));
        mem_w8(record + 280, mem_r8(mem_r32(G_SCENE) + 910));
        mem_w8(record + 281, mem_r8(mem_r32(G_SCENE) + 937));
        mem_w8(record + 282, mem_r8(mem_r32(G_SCENE) + 938));
        mem_w8(record + 283, mem_r8(mem_r32(G_SCENE) + 939));
    }
    for (u32 pair = 0; pair < 30; ++pair) {
        const u32 low = mem_r8(selected + 944 + 2 * pair) & 15;
        const u32 high = mem_r8(selected + 945 + 2 * pair) & 15;
        mem_w8(record + 124 + pair, low | (high << 4));
    }
    for (s32 byte = 99; byte >= 0; --byte) mem_w8(record + 284 + ((u32)(byte)), 0);
}

/* 800E4DB0 */
u32 o2_card_directory(u32 port)
{
    
    GUEST_FRAME(frame, 104);
    if (!o2_cards_poll_end()) return 0xFFFFFFFFu;
    const u32 pattern = FRAME_AT(frame, 16), entry = FRAME_AT(frame, 32);
    mem_w16(mem_r32(K_PILOTS) + 84 + 2 * port, 15);
    libc_sprintf(pattern, 0x800CCE10u, (const u32[]){port}, 1);
    u32 files = 0;
    if (psx_first_file(pattern, entry)) {
        do {
            libc_strcpy(mem_r32(K_PILOTS) + 92 + 300 * port + 20 * files, entry);
            const s32 roundedSize = ((s32)(mem_r32(FRAME_AT(frame, 56)) + 8191u));
            const u32 freeBlocks = mem_r32(K_PILOTS) + 84 + 2 * port;
            mem_w16(freeBlocks, mem_r16(freeBlocks) - ((u32)(roundedSize / 8192)));
            ++files;
        } while (psx_next_file(entry));
    }
    mem_w16(mem_r32(K_PILOTS) + 88 + 2 * port, files);
    o2_cards_poll_begin();
    return ((u32)(mem_r16s(mem_r32(K_PILOTS) + 84 + 2 * port)));
}
