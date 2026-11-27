/*
 * ports/o2_b/pilot_init.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/pilot_init.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_PILOTS (0x80112DF0u)

#define K_CONTROLLER_DEFAULTS (348)
#define K_CONTROLLER_STRIDE (92)

#define K_SAVED_CONTROLLERS (708)
#define K_SAVED_CONTROLLER_STRIDE (68)

static void copy_word_group(u32 destination, u32 source, u32 count)
{
    u32 words[4];
    for (u32 i = 0; i < count; ++i) words[i] = mem_r32(source + 4 * i);
    for (u32 i = 0; i < count; ++i) mem_w32(destination + 4 * i, words[i]);
}

/* 800E267C */
u32 o2_card_status(u32 port)
{
    
    const u32 pilots = mem_r32(K_PILOTS);
    const s32 primary = mem_r16s(pilots + 44 + 2 * port);
    if (!mem_r8(pilots + 840 + port)) return primary == 2 ? 6u : 0u;
    if (primary == 1 || primary == 2) return ((u32)(primary));
    if (primary != 0 && primary != 3) return 0xFFFFFFFFu;
    const u32 current = mem_r32(K_PILOTS);
    const s32 secondary = mem_r16s(current + 48 + 2 * port);
    if (secondary >= 1 && secondary <= 3) return ((u32)(secondary));
    if (secondary != 0) return 0xFFFFFFFFu;
    const u32 format = mem_r8(current + 842 + port);
    return format == 1 ? 5u : format == 0 ? 4u : 1u;
}

/* 800E2794 */
u32 o2_card_event_software(u32 port, u32 pending)
{
    
    GUEST_FRAME(frame, 40);
    for (u32 event = 0; event < 4; ++event) {
        if (psx_test_event(mem_r32(mem_r32(K_PILOTS) + 4 + 4 * event)) != 1) continue;
        mem_w8(mem_r32(K_PILOTS) + 844 + port, pending);
        return event;
    }
    return 0xFFFFFFFFu;
}

/* 800E294C */
u32 o2_card_event_hardware(u32 port, u32 pending)
{
    
    GUEST_FRAME(frame, 40);
    for (u32 event = 0; event < 4; ++event) {
        if (psx_test_event(mem_r32(mem_r32(K_PILOTS) + 20 + 4 * event)) != 1) continue;
        mem_w8(mem_r32(K_PILOTS) + 844 + port, pending);
        return event;
    }
    return 0xFFFFFFFFu;
}

/* 800E3B7C */
u32 o2_pilot_records_reset(void)
{
    
    GUEST_FRAME(frame, 8);
    for (u32 slot = 0; slot < 4; ++slot) {
        const u32 record = mem_r32(mem_r32(K_PILOTS) + 748 + 4 * slot);
        const u32 name = mem_r32(0x800CCD6Cu), last = mem_r8(0x800CCD70u);
        mem_w32(record + 8, name); mem_w8(record + 12, last);
        mem_w16(record + 20, 0); mem_w16(record + 22, 0);
        for (u32 mission = 0; mission < 60; ++mission) {
            for (u32 campaign = 0; campaign < 4; ++campaign)
                mem_w16(record + 34 + 120 * (3 - campaign) + 2 * mission, 0);
            for (u32 campaign = 0; campaign < 4; ++campaign)
                mem_w8(record + 514 + 30 * campaign + mission, 0);
        }
        mem_w16(record + 704, 0); mem_w16(record + 706, 0);
        for (u32 pad = 0; pad < 6; ++pad) {
            const u32 scene = mem_r32(G_SCENE);
            const u32 controller = record + K_SAVED_CONTROLLERS + K_SAVED_CONTROLLER_STRIDE * pad;
            for (u32 binding = 0; binding < 20; ++binding)
                mem_w16(controller + 2 * binding,
                      mem_r16(scene + K_CONTROLLER_DEFAULTS + 22 + K_CONTROLLER_STRIDE * pad + 2 * binding));
            const u32 source = mem_r32(G_SCENE) + 412 + K_CONTROLLER_STRIDE * pad;
            copy_word_group(controller + 40, source, 4);
            copy_word_group(controller + 56, source + 16, 2);
            mem_w32(controller + 64, mem_r32(mem_r32(G_SCENE) + 436 + K_CONTROLLER_STRIDE * pad));
        }
        mem_w8(record + 1116, 0); mem_w8(record + 1117, 204); mem_w8(record + 1118, 204);
        mem_w16(record + 1122, 0); mem_w16(record + 1120, 0); mem_w16(record + 22, 0);
        mem_w8(record + 1124, (mem_r32(mem_r32(G_SCENE) + 288) & 4) ? 0u : 1u);
        mem_w32(record + 1128, 0);
        if (mem_r8(mem_r32(G_SCENE) + 924) & 1) mem_w32(record + 1128, 1);
        if (mem_r32(mem_r32(G_SCENE) + 288) & 1) mem_w32(record + 1128, mem_r32(record + 1128) | 2);
        if (mem_r32(mem_r32(G_SCENE) + 288) & 2) mem_w32(record + 1128, mem_r32(record + 1128) | 4);
        if (mem_r8(mem_r32(G_SCENE) + 2394) == 1) mem_w32(record + 1128, mem_r32(record + 1128) | 8);
        for (s32 byte = 16; byte >= 0; --byte) mem_w8(record + 1132 + ((u32)(byte)), 0);
    }
    return 0;
}

/* 800E3E14 */
u32 o2_pilot_records_init(void)
{
    
    GUEST_FRAME(frame, 24);
    return o2_pilot_records_reset();
}

/* 800E3E3C */
u32 o2_pilot_state_init(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 initial = mem_r32(K_PILOTS);
    mem_w16(initial + 856, 0); mem_w16(initial + 858, 0); mem_w16(initial + 860, 0);
    o2_pilot_header_reset(); o2_pilot_records_reset();
    
    o2_cards_poll_begin();
    const u32 pilots = mem_r32(K_PILOTS);
    mem_w8(pilots + 822, 0); mem_w32(pilots + 800, 0);
    for (u32 status = 76; status <= 82; status += 2) mem_w16(pilots + status, 0);
    mem_w8(mem_r32(K_PILOTS) + 820, 0);
    const u32 state = mem_r32(K_PILOTS);
    copy_word_group(state + 824, 0x800CCD74u, 3);
    mem_w16(state + 836, mem_r16(0x800CCD80u));
    const u32 firstName = mem_r32(K_PILOTS) + 692;
    copy_word_group(firstName, 0x800CCD84u, 3);
    copy_word_group(firstName + 12, 0x800CCD90u, 2);
    mem_w16(firstName + 20, mem_r16(0x800CCD98u)); mem_w8(firstName + 22, mem_r8(0x800CCD9Au));
    const u32 secondName = mem_r32(K_PILOTS) + 718;
    copy_word_group(secondName, 0x800CCD9Cu, 3);
    copy_word_group(secondName + 12, 0x800CCDA8u, 2);
    mem_w16(secondName + 20, mem_r16(0x800CCDB0u)); mem_w8(secondName + 22, mem_r8(0x800CCDB2u));
    for (u32 port = 0; port < 2; ++port) {
        mem_w16(state + 44 + 2 * port, 2); mem_w16(state + 48 + 2 * port, 2);
    }
    return 0;
}

/* 800E3FCC */
u32 o2_card_events_open(void)
{
    
    GUEST_FRAME(frame, 24);
    psx_enter_critical_section();
    const u32 specifications[] = {4, 0x8000, 0x100, 0x2000, 4, 0x8000, 0x100};
    for (u32 event = 0; event < 7; ++event) {
        const u32 handle = psx_open_event(event < 4 ? 0xF4000001u : 0xF0000011u,
                                        specifications[event], 0x2000, 0);
        mem_w32(mem_r32(K_PILOTS) + 4 + 4 * event, handle);
    }
    for (u32 event = 0; event < 7; ++event) psx_enable_event(mem_r32(mem_r32(K_PILOTS) + 4 + 4 * event));
    return psx_exit_critical_section();
}

/* 800E416C */
u32 o2_pilots_init(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_pilots_alloc(); o2_card_events_open();
    return o2_pilot_state_init();
}
