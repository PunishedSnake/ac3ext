/*
 * ports/o2_b/pilot_snapshot.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/pilot_snapshot.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_PILOTS (0x80112DF0u)
#define K_AUDIO (0x800BCE48u)
#define K_ACTIVE (760)

#define K_SELECTED_PILOT (2396)
#define K_CONTROLLERS (708)
#define K_CONTROLLER_BYTES (68)

typedef struct SavedArray {
    u32 record, selected;
} SavedArray;

static const SavedArray K_MISSION_STATS[] = {{34,104}, {154,224}, {274,344}, {394,464}};

static const SavedArray K_MISSION_NIBBLES[] = {{514,704}, {544,764}, {574,824}, {604,884}};

static void word_group(u32 dst, u32 src, u32 count)
{
    u32 words[4];
    for (u32 word = 0; word < count; ++word) words[word] = mem_r32(src + 4 * word);
    for (u32 word = 0; word < count; ++word) mem_w32(dst + 4 * word, words[word]);
}

static void pack_fields(u32 dst, u32 src, u32 bytes, u32 bits)
{
    const u32 perByte = 8 / bits, mask = (1u << bits) - 1;
    for (u32 byte = 0; byte < bytes; ++byte) {
        mem_w8(dst + byte, 0);
        for (u32 field = 0; field < perByte; ++field) {
            const u32 value = mem_r8(src + byte * perByte + field) & mask;
            mem_w8(dst + byte, mem_r8(dst + byte) | (value << (bits * field)));
        }
    }
}

static void unpack_fields(u32 dst, u32 src, u32 bytes, u32 bits)
{
    const u32 perByte = 8 / bits, mask = (1u << bits) - 1;
    for (u32 byte = 0; byte < bytes; ++byte)
        for (u32 field = 0; field < perByte; ++field)
            mem_w8(dst + byte * perByte + field, (mem_r8(src + byte) >> (bits * field)) & mask);
}

/* 800E2AB4 */
u32 o2_pilot_snapshot_store(void)
{
    
    GUEST_FRAME(frame, 8);
    const u32 record = mem_r32(mem_r32(K_PILOTS) + K_ACTIVE), selected = mem_r32(G_SCENE) + K_SELECTED_PILOT;
    mem_w32(record + 4, mem_r32(mem_r32(G_SCENE) + 2408));
    for (u32 pad = 0; pad < 6; ++pad) {
        const u32 controller = record + K_CONTROLLERS + K_CONTROLLER_BYTES * pad;
        const u32 scene = mem_r32(G_SCENE);
        for (u32 binding = 0; binding < 20; ++binding)
            mem_w16(controller + 2 * binding, mem_r16(scene + 370 + 92 * pad + 2 * binding));
        const u32 source = mem_r32(G_SCENE) + 412 + 92 * pad;
        word_group(controller + 40, source, 4);
        word_group(controller + 56, source + 16, 2);
        mem_w32(controller + 64, mem_r32(mem_r32(G_SCENE) + 436 + 92 * pad));
        mem_w8(record + 1124, (mem_r32(mem_r32(G_SCENE) + 288) & 4) ? 0u : 1u);
    }
    pack_fields(record + 26, selected + 24, 8, 1);
    pack_fields(record + 24, selected + 88, 2, 1);
    for (u32 mission = 0; mission < 60; ++mission)
        for (size_t _i1 = 0; _i1 < AC3_COUNT(K_MISSION_STATS); ++_i1) { __auto_type array = (K_MISSION_STATS)[_i1]; mem_w16(record + array.record + 2 * mission, mem_r16(selected + array.selected + 2 * mission)); }
    for (u32 pair = 0; pair < 30; ++pair)
        for (size_t _i2 = 0; _i2 < AC3_COUNT(K_MISSION_NIBBLES); ++_i2) { __auto_type array = (K_MISSION_NIBBLES)[_i2]; 
            const u32 low = mem_r8(selected + array.selected + 2 * pair) & 15;
            const u32 high = mem_r8(selected + array.selected + 2 * pair + 1) & 15;
            mem_w8(record + array.record + pair, low | (high << 4));
         }
    pack_fields(record + 634, selected + 1004, 20, 2);
    pack_fields(record + 654, selected + 1084, 45, 2);
    const u32 audio = mem_r32(K_AUDIO);
    mem_w16(record + 1120, mem_r16(audio + 8)); mem_w16(record + 1122, mem_r16(audio + 12));
    mem_w8(record + 1117, mem_r8(mem_r32(G_SCENE) + 920));
    mem_w8(record + 1118, mem_r8(mem_r32(G_SCENE) + 921));
    mem_w8(record + 1116, mem_r8(mem_r32(G_SCENE) + 922));
    mem_w16(record + 704, mem_r16(selected + 1748)); mem_w16(record + 706, mem_r16(selected + 1752));
    mem_w32(record + 1128, 0); mem_w16(record + 20, mem_r8(selected + 1));
    if (mem_r8(mem_r32(G_SCENE) + 924) & 1) mem_w32(record + 1128, 1);
    if (mem_r32(mem_r32(G_SCENE) + 288) & 1) mem_w32(record + 1128, mem_r32(record + 1128) | 2);
    if (mem_r32(mem_r32(G_SCENE) + 288) & 2) mem_w32(record + 1128, mem_r32(record + 1128) | 4);
    u32 result = 1;
    if (mem_r8(mem_r32(G_SCENE) + 2394) == 1) {
        result = mem_r32(record + 1128) | 8;
        mem_w32(record + 1128, result);
    }
    for (s32 byte = 16; byte >= 0; --byte) mem_w8(record + 1132 + ((u32)(byte)), 0);
    return result;
}

/* 800E30F4 */
u32 o2_pilot_snapshot_load(u32 selectionOut)
{
    
    GUEST_FRAME(frame, 40);
    const u32 record = mem_r32(mem_r32(K_PILOTS) + K_ACTIVE), selected = mem_r32(G_SCENE) + K_SELECTED_PILOT;
    mem_w8(selectionOut, mem_r8(record + 20));
    libc_strcpy(mem_r32(G_SCENE) + 2376, mem_r32(mem_r32(K_PILOTS) + K_ACTIVE) + 8);
    mem_w32(mem_r32(G_SCENE) + 2408, mem_r32(mem_r32(mem_r32(K_PILOTS) + K_ACTIVE) + 4));
    for (u32 mission = 0; mission < 60; ++mission)
        for (size_t _i3 = 0; _i3 < AC3_COUNT(K_MISSION_STATS); ++_i3) { __auto_type array = (K_MISSION_STATS)[_i3]; mem_w16(selected + array.selected + 2 * mission, mem_r16(record + array.record + 2 * mission)); }
    for (u32 pair = 0; pair < 30; ++pair)
        for (u32 half = 0; half < 2; ++half)
            for (size_t _i4 = 0; _i4 < AC3_COUNT(K_MISSION_NIBBLES); ++_i4) { __auto_type array = (K_MISSION_NIBBLES)[_i4]; mem_w8(selected + array.selected + 2 * pair + half, (mem_r8(record + array.record + pair) >> (4 * half)) & 15); }
    mem_w32(selected + 1748, ((u32)(mem_r16s(record + 704))));
    mem_w32(selected + 1752, ((u32)(mem_r16s(record + 706))));
    mem_w8(selected + 1, mem_r8(record + 20));
    for (u32 pad = 0; pad < 6; ++pad) {
        const u32 controller = record + K_CONTROLLERS + K_CONTROLLER_BYTES * pad;
        const u32 scene = mem_r32(G_SCENE);
        for (u32 binding = 0; binding < 20; ++binding)
            mem_w16(scene + 370 + 92 * pad + 2 * binding, mem_r16(controller + 2 * binding));
        const u32 destination = mem_r32(G_SCENE) + 412 + 92 * pad;
        word_group(destination, controller + 40, 4);
        word_group(destination + 16, controller + 56, 2);
        mem_w32(destination + 24, mem_r32(controller + 64));
    }
    u32 scene = mem_r32(G_SCENE);
    mem_w32(scene + 288, mem_r8(record + 1124) ? (mem_r32(scene + 288) & ~4u) : (mem_r32(scene + 288) | 4u));
    const u32 audio = mem_r32(K_AUDIO);
    mem_w32(audio + 8, ((u32)(mem_r16s(mem_r32(mem_r32(K_PILOTS) + K_ACTIVE) + 1120))));
    mem_w32(audio + 12, ((u32)(mem_r16s(mem_r32(mem_r32(K_PILOTS) + K_ACTIVE) + 1122))));
    mem_w8(mem_r32(G_SCENE) + 920, mem_r8(record + 1117));
    mem_w8(mem_r32(G_SCENE) + 921, mem_r8(record + 1118));
    mem_w8(mem_r32(G_SCENE) + 922, mem_r8(record + 1116));
    req_stereo_set(mem_r8(mem_r32(G_SCENE) + 922) & 1);
    req_volume_apply();
    unpack_fields(selected + 24, record + 26, 8, 1);
    unpack_fields(selected + 88, record + 24, 2, 1);
    unpack_fields(selected + 1004, record + 634, 20, 2);
    unpack_fields(selected + 1084, record + 654, 45, 2);
    scene = mem_r32(G_SCENE);
    mem_w8(scene + 924, (mem_r8(scene + 924) & ~1u) | (mem_r32(record + 1128) & 1));
    scene = mem_r32(G_SCENE);
    mem_w32(scene + 288, (mem_r32(scene + 288) & ~1u) | ((mem_r32(record + 1128) >> 1) & 1));
    scene = mem_r32(G_SCENE);
    mem_w32(scene + 288, (mem_r32(scene + 288) & ~2u) | ((mem_r32(record + 1128) >> 1) & 2));
    mem_w8(mem_r32(G_SCENE) + 2394, (mem_r32(record + 1128) & 8) ? 1u : 0u);
    const u32 updatedAudio = mem_r32(K_AUDIO), result = mem_r32(updatedAudio) | 2;
    mem_w32(updatedAudio, result);
    return result;
}
