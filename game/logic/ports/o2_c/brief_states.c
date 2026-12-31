/*
 * ports/o2_c/brief_states.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/brief_states.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_BRIEF (0x80112DB0u)

#define K_MENU (0x80112DC4u)

#define K_SCREENS (0x80112DC0u)

#define K_PAGE_RECORDS (0x8010B400u)

#define K_MINOR_STATE (0x86)

#define K_ANIMATION_TICK (0x10)

#define K_TIMEOUT (0xF44)

#define K_VOICE_AVAILABLE (0x1698)

#define K_CURRENT_PAGE (0x189C)

static u32 pageRecord(u32 brief)
{
    const u32 page = mem_r16(mem_r32(brief + K_CURRENT_PAGE));
    return K_PAGE_RECORDS + 8 * (page < (0x8010B9B4u - K_PAGE_RECORDS) / 8 ? page : 0);
}

/* 800F0898 */
u32 o2_brief_begin(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 allocated = mem_alloc(0x18A0);
    mem_w16(allocated, 0); mem_w16(allocated + 2, 1); mem_w32(allocated + K_ANIMATION_TICK, 0);
    mem_w32(K_BRIEF, allocated);
    u32 scene = mem_r32(G_SCENE);
    mem_w32(scene + 0x96C, (mem_r32(scene + 0x96C) | 0x40u) & ~0x80u);
    kcd_voice_reset();
    scene = mem_r32(G_SCENE);
    u32 brief = mem_r32(K_BRIEF);
    const u32 missionList = mem_r32(mem_r32(K_MENU) + 0x120);
    const u32 pages = mem_r32(missionList + 4 * mem_r8(scene + 0x956) + 4);
    mem_w32(brief + 8, pages);
    mem_w32(brief + 0x18, pages + 4);
    mem_w32(brief + 12, mem_r32(pages));
    const u32 skipped = AC3_MIN(mem_r8(scene + 0x95E), mem_r32(pages));
    mem_w32(brief + K_CURRENT_PAGE, pages + 4 + 4 * skipped);
    mem_w32(brief + 12, mem_r32(brief + 12) - skipped);
    o2_page_request();
    mem_w8(mem_r32(K_BRIEF) + 0xF2E, 0);
    brief = mem_r32(K_BRIEF);
    mem_w32(brief + 0xF38, 0);
    const u32 kPictureBank = 0x52C, kPictureStride = 0xA0;
    for (u32 count = 16; count; --count) mem_w16(brief + kPictureBank + kPictureStride * (count - 1), 0);
    brief = mem_r32(K_BRIEF);
    const u32 kLabelBank = 0x1450, kLabelStride = 0x20;
    for (u32 count = 16; count; --count) mem_w16(brief + kLabelBank + kLabelStride * (count - 1), 0);
    if (mem_r32(mem_r32(K_BRIEF) + 12)) {
        mem_w16(mem_r32(K_MENU) + K_MINOR_STATE, 1);
        o2_group_set(0, 0);
    } else {
        mem_w16(mem_r32(K_MENU) + K_MINOR_STATE, 3);
        o2_entry_enter(0, 15);
        o2_group_set(0, 0x8000);
    }
    brief = mem_r32(K_BRIEF);
    mem_w32(brief + 0xF30, 0x8000);
    if (!mem_r32(brief + 12)) return sound_play(90);
    mem_w32(brief + 0x28, o2_page_has_picture(mem_r8(pageRecord(brief) + 6)));
    brief = mem_r32(K_BRIEF);
    mem_w32(brief + 0x1C, o2_page_layout(mem_r8(pageRecord(brief) + 6)));
    return sound_play(90);
}

/* 800F1D04 */
u32 o2_brief_page_tick(void)
{
    
    GUEST_FRAME(frame, 48);
    o2_brief_lines();
    if (mem_r8(pageRecord(mem_r32(K_BRIEF)) + 6) == 8)
        o2_brief_choices_final_tick();
    if (mem_r8(pageRecord(mem_r32(K_BRIEF)) + 6) == 11)
        o2_brief_choices_tick();
    u32 panelContext = 0x80110000u;
    if (mem_r32(mem_r32(K_MENU) + 0x114)) {
        const u32 skip = mem_r8(pageRecord(mem_r32(K_BRIEF)) + 6) == 9 ? 64u : 16u;
        o2_panel_movie_dispatch(skip);
        if (!mem_r32(mem_r32(K_MENU) + 0x128)) {
            for (s32 quad = 0; quad < 4 && quad < mem_r32s(mem_r32(K_BRIEF) + 0x1650); ++quad) {
                const u32 brief = mem_r32(K_BRIEF), menu = mem_r32(K_MENU);
                const u32 packet = o2_panel_movie_quad(mem_r32(menu + 0x274), mem_r32(menu + 8) + 8, brief + 0x1654 + 8 * ((u32)(quad)), brief + 0x1674 + 8 * ((u32)(quad)));
                mem_w32(mem_r32(K_MENU) + 0x274, packet);
                panelContext = 0x1654 + 8 * (((u32)(quad)) + 1);
            }
        }
    }
    const u32 panelResult = o2_brief_panels(panelContext);
    if (panelResult == 1) mem_w32(mem_r32(K_BRIEF) + 0xF38, 2);
    else if (panelResult == 2) {
        o2_restore_frontend_heap();
        mem_w32(mem_r32(K_BRIEF) + 0xF38, 0);
        mem_w32(mem_r32(K_MENU) + 0x128, 1);
    }
    u32 brief = mem_r32(K_BRIEF);
    if (mem_r32(brief + 0xF38) == 1 && (mem_r32(mem_r32(G_SCENE) + 0x12C) & 16u))
        mem_w32(brief + 0xF38, 2);
    u32 menu = mem_r32(K_MENU);
    const u32 facePacket = face_draw(mem_r32(menu + 8), mem_r32(menu + 0x274));
    menu = mem_r32(K_MENU); brief = mem_r32(K_BRIEF);
    mem_w32(menu + 0x274, facePacket);
    if (mem_r16s(brief + 2) && mem_r32(menu + 0x128) != 1) {
        const u32 tick = mem_r32(brief + K_ANIMATION_TICK) + 1;
        mem_w32(brief + K_ANIMATION_TICK, tick);
        return tick;
    }
    const s32 page = mem_r16s(mem_r32(brief + K_CURRENT_PAGE));
    mem_w16(menu + K_MINOR_STATE, 12);
    mem_w32(brief + 0x24, mem_r8(pageRecord(brief) + 6));
    if ((u32)page < 0xE4C - 0xD98) {
        const u32 progress = mem_r32(G_SCENE) + 0xD98 + (u32)page;
        const u32 oldProgress = mem_r8(progress);
        if (oldProgress == 1) mem_w8(progress, 2);
        else if (!oldProgress && page != 88 && page != 167 && page != 127 && page != 149)
            mem_w8(progress, 1);
    }
    const u32 rectangle = FRAME_AT(frame, 16);
    for (u32 word = 0; word < 2; ++word) mem_w32(rectangle + 4 * word, mem_r32(0x800CCF68u + 4 * word));
    const u32 palette = mem_r32(mem_r32(K_BRIEF) + 0x1694);
    if (palette) psx_load_image(rectangle, palette);
    brief = mem_r32(K_BRIEF);
    u32 scene = mem_r32(G_SCENE);
    if (mem_r16s(pageRecord(brief)) == 0x153 && (mem_r32(scene + 0x96C) & 32u)) {
        mem_w32(mem_r32(K_MENU) + 0x94, 0x60000005u);
        mem_w32(scene + 0x3A0, 3); mem_w8(scene + 0x3A8, 29); mem_w16(scene + 0x954, 1);
        mem_w8(mem_r32(G_SCENE) + 0x95E, 0);
        return 1;
    }
    mem_w32(brief + K_CURRENT_PAGE, mem_r32(brief + K_CURRENT_PAGE) + 4);
    mem_w16(brief, mem_r16(brief) + 1);
    scene = mem_r32(G_SCENE);
    mem_w8(scene + 0x95E, mem_r8(scene + 0x95E) + 1);
    brief = mem_r32(K_BRIEF);
    mem_w16(brief + 2, 1); mem_w32(brief + K_ANIMATION_TICK, 0);
    o2_entry_leave(0, mem_r32(brief + 0x1C));
    mem_w32(mem_r32(K_MENU) + 0x1A4, 60);
    o2_fade_set(1, 3, -1, -1);
    const u32 extraFade = mem_r32(mem_r32(K_BRIEF) + 0x16AC);
    if (extraFade) o2_fade_set(extraFade, 3, -1, -1);
    mem_w32(mem_r32(K_BRIEF) + 0xF38, 0);
    heap_set(mem_r32(mem_r32(K_MENU) + 0x28));
    brief = mem_r32(K_BRIEF);
    mem_w32(brief + 12, mem_r32(brief + 12) - 1);
    o2_brief_voice_stop();
    sound_play(101);
    u32 result = 0;
    for (u32 voice = 0; voice < 5; ++voice)
        result = voice_level(mem_r32(mem_r32(K_MENU) + 0x130 + 4 * voice), 100, 30);
    return result;
}

/* 800F0F5C */
u32 o2_brief_background_in(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 brief = mem_r32(K_BRIEF);
    const s32 tick = mem_r32s(brief + K_ANIMATION_TICK);
    mem_w32(brief + K_ANIMATION_TICK, ((u32)(tick)) + 1);
    if (tick < 32) {
        const s32 step = ((s32)(mem_r32(brief + K_ANIMATION_TICK) + 1));
        const u32 display = mem_r32(0x800BCE48u);
        mem_w8(display + 16, wrap_mul(step, 143) / 32);
        mem_w8(display + 17, wrap_mul(step, 135) / 32);
        mem_w8(display + 18, wrap_mul(step, 83) / 32);
        const u32 flags = mem_r32(display) | 8u;
        mem_w32(display, flags);
        return flags;
    }
    o2_hangar_fly();
    mem_w32(mem_r32(K_BRIEF) + K_ANIMATION_TICK, 0);
    mem_w16(mem_r32(K_MENU) + K_MINOR_STATE, 2);
    return 2;
}

/* 800F1430 */
u32 o2_brief_page_unpack(void)
{
    
    GUEST_FRAME(frame, 56);
    o2_brief_lines();
    if (mem_r32(mem_r32(G_SCENE) + 0x44)) return 0;
    const u32 source = mem_r32(mem_r32(0x800BCE50u) + 0x60);
    const u32 page = ld_relocate_dir(source);
    mem_w32(mem_r32(K_MENU) + 0x28, source);
    const u32 soundData = mem_r32(page + 12);
    if (mem_r32(soundData))
        snd_nothing_a();
    const u32 brief = mem_r32(K_BRIEF);
    mem_w32(brief + 0xF34, mem_r32(page));
    mem_w8(mem_r32(mem_r32(K_SCREENS) + 0x5C) + 51, mem_r8(pageRecord(brief) + 5));
    const u32 images = mem_r32(page + 4);
    const s32 imageCount = mem_r32s(images);
    const u32 savedRect = FRAME_AT(frame, 16), movedRect = FRAME_AT(frame, 24);
    mem_w32(savedRect, mem_r32(0x800CCF60u));
    mem_w32(savedRect + 4, mem_r32(0x800CCF64u));
    mem_w32(mem_r32(K_MENU) + 0xB0, 0);
    mem_w32(mem_r32(K_MENU) + 0xB4, 0);
    const u32 imageTable = ld_relocate_dir(images);
    mem_w32(movedRect, mem_r32(0x800CCF68u));
    mem_w32(movedRect + 4, mem_r32(0x800CCF6Cu));
    psx_move_image(movedRect, 0x340, 0x100);
    mem_w32(mem_r32(K_BRIEF) + 0x1694, 0);
    if (imageCount >= 1 && imageCount <= 4)
        for (s32 image = 0; image < imageCount; ++image)
            o2_upload_tim(mem_r32(imageTable + 4 * ((u32)(image))));
    const u32 textData = mem_r32(page + 8);
    if (mem_r32(textData)) {
        o2_upload_pack_sized(textData, 0x4000);
        o2_brief_choices_init();
    }
    heap_set(mem_r32(imageTable));
    const u32 savedImage = mem_alloc(0x8100);
    mem_w32(mem_r32(K_BRIEF) + 0x1694, savedImage);
    psx_store_image(savedRect, savedImage);
    mem_w16(mem_r32(K_MENU) + K_MINOR_STATE, 6);
    return 6;
}

/* 800F1848 */
u32 o2_brief_picture_begin(void)
{
    
    GUEST_FRAME(frame, 32);
    const s32 fade = o2_fade_state(3);
    o2_brief_lines();
    u32 result = mem_r32(mem_r32(K_BRIEF) + K_VOICE_AVAILABLE);
    if (result) {
        if (!stream_played()) {
            const u32 brief = mem_r32(K_BRIEF);
            if (mem_r32s(brief + K_TIMEOUT) > 0) {
                mem_w32(brief + K_TIMEOUT, mem_r32(brief + K_TIMEOUT) - 1);
                return 0;
            }
        }
        result = 0x80110000u;
        if (mem_r32(mem_r32(K_BRIEF) + K_VOICE_AVAILABLE)) {
            const u32 stream = mem_r32(mem_r32(K_MENU) + 0x12C);
            const u32 status = stream_played_of(stream);
            if (status == 0xFFFFFFFFu) {
                o2_fade_set(3, 3, -1, -1);
                result = mem_r32(mem_r32(K_SCREENS) + 0x58) + 6;
            } else {
                result = mem_r32(mem_r32(G_SCENE) + 0x12C) & 16u;
                if (result) {
                    o2_fade_set(3, 3, -1, -1);
                    cd_reset(0, 0);
                    result = 0;
                }
            }
        }
    }
    if (fade) return result;
    o2_brief_voice_stop();
    const u32 brief = mem_r32(K_BRIEF);
    o2_group_set(0, mem_r32(brief + 0xF30) | (1u << (mem_r32(brief + 0x1C) & 31)));
    const u32 pictureFade = o2_brief_picture_fade(mem_r8(pageRecord(mem_r32(K_BRIEF)) + 6));
    mem_w32(mem_r32(K_BRIEF) + 0x16AC, pictureFade);
    o2_fade_set(1, 1, 0, 15);
    const u32 selectedFade = mem_r32(mem_r32(K_BRIEF) + 0x16AC);
    if (selectedFade) o2_fade_set(selectedFade, 1, 0, 15);
    sound_play(100);
    const u32 kind = mem_r8(pageRecord(mem_r32(K_BRIEF)) + 6);
    if (kind <= 1) mem_w8(mem_r32(mem_r32(K_SCREENS) + 0x5C) + 50, kind);
    mem_w16(mem_r32(K_MENU) + K_MINOR_STATE, 8);
    return 8;
}

/* 800F2240 */
u32 o2_brief_outro_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_brief_lines();
    if (mem_r32(mem_r32(G_SCENE) + 0x12C) & 16u) o2_fade_set(1, 0, 0, 0);
    if (o2_fade_state(1)) return 1;
    const u32 brief = mem_r32(K_BRIEF);
    o2_group_set(0, mem_r32(brief + 0xF30));
    mem_w32(mem_r32(K_BRIEF) + K_VOICE_AVAILABLE, 1);
    const u32 previous = mem_r32(mem_r32(K_BRIEF) + K_CURRENT_PAGE) - 4;
    const s32 record = mem_r16s(K_PAGE_RECORDS + 8 * ((u32)(mem_r16s(previous))));
    switch (record) {
    case 270: case 331: case 349: mem_w32(mem_r32(K_MENU) + 0x12C, 0x914); break;
    case 309: mem_w32(mem_r32(K_MENU) + 0x12C, 0x916); break;
    default: mem_w32(mem_r32(K_BRIEF) + K_VOICE_AVAILABLE, 0); break;
    }
    if (o2_brief_voice_request()) {
        o2_group_set(0, 0x808000);
        o2_fade_set(3, 1, 0, 10);
        mem_w8(mem_r32(mem_r32(K_SCREENS) + 0x5C) + 50, 1);
    } else {
        o2_fade_set(3, 0, 0, 0);
    }
    mem_w16(mem_r32(K_MENU) + K_MINOR_STATE, 13);
    mem_w32(mem_r32(K_BRIEF) + K_TIMEOUT, 180);
    return 180;
}

/* 800F13DC */
u32 o2_brief_arrival_wait(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 brief = mem_r32(K_BRIEF);
    if (mem_r32s(brief + K_ANIMATION_TICK) < 60)
        mem_w32(brief + K_ANIMATION_TICK, mem_r32(brief + K_ANIMATION_TICK) + 1);
    else
        mem_w16(mem_r32(K_MENU) + K_MINOR_STATE, 5);
    o2_brief_lines();
    return 0;
}

/* 800F16C4 */
u32 o2_brief_voice_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_brief_lines();
    const u32 brief = mem_r32(K_BRIEF);
    mem_w32(brief + K_VOICE_AVAILABLE, 1);
    const s32 record = mem_r16s(pageRecord(brief));
    switch (record) {
    case 331: case 270: mem_w32(mem_r32(K_MENU) + 0x12C, 0x913); break;
    case 309: mem_w32(mem_r32(K_MENU) + 0x12C, 0x915); break;
    case 372: case 362: case 376: mem_w32(mem_r32(K_MENU) + 0x12C, 0x912); break;
    default: mem_w32(brief + K_VOICE_AVAILABLE, 0); break;
    }
    if (o2_brief_voice_request()) {
        o2_group_set(0, mem_r32(mem_r32(K_BRIEF) + 0xF30) | 0x800000u);
        o2_fade_set(3, 1, 0, 10);
        mem_w8(mem_r32(mem_r32(K_SCREENS) + 0x5C) + 50, 0);
    }
    if (mem_r32(mem_r32(K_BRIEF) + K_VOICE_AVAILABLE)) sound_play(55);
    mem_w16(mem_r32(K_MENU) + K_MINOR_STATE, 7);
    mem_w32(mem_r32(K_BRIEF) + K_TIMEOUT, 180);
    return 180;
}

/* 800F1A7C */
u32 o2_brief_fade_wait(void)
{
    
    GUEST_FRAME(frame, 32);
    o2_brief_lines();
    if (o2_fade_state(1) == 2) {
        const u32 menu = mem_r32(K_MENU);
        mem_w16(menu + K_MINOR_STATE, 9);
        mem_w32(menu + 0x1A4, 0);
        mem_w32(mem_r32(K_BRIEF) + K_ANIMATION_TICK, 0xFFFFFFFFu);
        u32 result = 0;
        for (u32 voice = 0; voice < 5; ++voice)
            result = voice_level(mem_r32(mem_r32(K_MENU) + 0x130 + 4 * voice), 50, 30);
        return result;
    }
    const u32 menu = mem_r32(K_MENU);
    mem_w32(menu + 0x1A4, mem_r32(menu + 0x1A4) + 1);
    const u32 rect = FRAME_AT(frame, 16);
    mem_w32(rect, mem_r32(0x800CCF70u));
    mem_w32(rect + 4, mem_r32(0x800CCF74u));
    psx_clear_image(rect, 0, 0, 0);
    return 0;
}

/* 800F1C8C */
u32 o2_brief_voice_wait(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_brief_lines();
    if (stream_played()) {
        mem_w16(mem_r32(K_MENU) + K_MINOR_STATE, 11);
        return 11;
    }
    const u32 brief = mem_r32(K_BRIEF);
    const u32 remaining = mem_r32(brief + K_TIMEOUT) - 1;
    mem_w32(brief + K_TIMEOUT, remaining);
    if (((s32)(remaining)) >= 0) return remaining;
    mem_w16(mem_r32(K_MENU) + K_MINOR_STATE, 11);
    mem_w32(brief + 0xF38, 2);
    return 2;
}

/* 800F2618 */
u32 o2_brief_page_delay(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_brief_lines();
    const u32 brief = mem_r32(K_BRIEF);
    if (mem_r32s(brief + K_ANIMATION_TICK) > 0) {
        const u32 remaining = mem_r32(brief + K_ANIMATION_TICK) - 1;
        mem_w32(brief + K_ANIMATION_TICK, remaining);
        return remaining;
    }
    if (!mem_r32(brief + 12) || mem_r8(pageRecord(brief) + 6) == 10) {
        const u32 menu = mem_r32(K_MENU);
        mem_w16(menu + K_MINOR_STATE, mem_r16(menu + K_MINOR_STATE) + 1);
        o2_entry_leave(0, 15);
        return sound_play(91);
    }
    mem_w16(mem_r32(K_MENU) + K_MINOR_STATE, 4);
    mem_w32(brief + 0x28, 1 - mem_r32(brief + 0x28));
    o2_entry_enter(0, mem_r32(brief + 0x1C));
    return mem_r32(K_MENU);
}

/* 800F23CC */
u32 o2_brief_outro_wait(void)
{
    
    GUEST_FRAME(frame, 32);
    const s32 fade = o2_fade_state(3);
    o2_brief_lines();
    u32 result = mem_r32(mem_r32(K_BRIEF) + K_VOICE_AVAILABLE);
    if (result) {
        if (!stream_played()) {
            const u32 brief = mem_r32(K_BRIEF);
            mem_w32(brief + K_TIMEOUT, mem_r32(brief + K_TIMEOUT) - 1u);
            return 0;
        }
        result = mem_r32(mem_r32(K_BRIEF) + K_VOICE_AVAILABLE);
        if (result) {
            const u32 stream = mem_r32(mem_r32(K_MENU) + 0x12C);
            const u32 status = stream_played_of(stream);
            if (status == 0xFFFFFFFFu) {
                o2_fade_set(3, 3, -1, -1);
                result = 0;
            } else {
                result = mem_r32(mem_r32(G_SCENE) + 0x12C) & 16u;
                if (result) {
                    o2_fade_set(3, 3, -1, -1);
                    cd_reset(0, 0);
                    result = 0;
                }
            }
        }
    }
    if (fade) return result;
    o2_brief_voice_stop();
    o2_page_request();
    u32 brief = mem_r32(K_BRIEF);
    const u32 kind = mem_r8(pageRecord(brief) + 6);
    mem_w32(brief + 0x1C, o2_page_layout(kind));
    if (!mem_r32(brief + 12) || kind == 10) {
        const u32 menu = mem_r32(K_MENU);
        mem_w16(menu + K_MINOR_STATE, 14);
        mem_w32(menu + 0x1A4, 30);
        return 0;
    }
    if (kind >= 12) return 0;
    const bool firstBank = mem_r32(brief + 0x24) < 3;
    const bool sameBank = kind <= 2 ? firstBank : !firstBank;
    if (sameBank) {
        mem_w16(mem_r32(K_MENU) + K_MINOR_STATE, 5);
        return 5;
    }
    mem_w16(mem_r32(K_MENU) + K_MINOR_STATE, 14);
    if (kind <= 2) mem_w32(mem_r32(K_BRIEF) + K_ANIMATION_TICK, 30);
    else mem_w32(mem_r32(K_MENU) + 0x1A4, 30);
    return 30;
}

/* 800F2820 */
u32 o2_brief_exit(void)
{
    
    GUEST_FRAME(frame, 32);
    const s32 fade = o2_fade_state(1);
    if (fade) return ((u32)(fade));
    for (size_t _i1 = 0; _i1 < 3; ++_i1) { const u32 offset = ((const u32[]){0x7Cu, 0x7Du, 0x7Eu})[_i1]; mem_w8(mem_r32(K_MENU) + offset, 0); }
    heap_set(mem_r32(K_BRIEF));
    o2_entry_enter(0, 1);
    o2_group_set(0, 3);
    o2_fade_set(15, 1, 0, 25);
    o2_hangar_effect2_begin();
    const u32 brief = mem_r32(K_BRIEF);
    if (mem_r32(brief + 12) && mem_r8(pageRecord(brief) + 6) == 10) {
        mem_w32(mem_r32(K_MENU) + 0x11C, 1);
        const u32 scene = mem_r32(G_SCENE);
        mem_w8(scene + 0x95E, mem_r8(scene + 0x95E) + 1u);
        mem_w16(scene + 0x954, 2);
        const s32 page = mem_r16s(mem_r32(mem_r32(K_BRIEF) + K_CURRENT_PAGE));
        const u32 mission = mem_r8(0x8010B360u + ((u32)(page)));
        o2_unlock_by_id(page);
        mem_w8(mem_r32(G_SCENE) + 0x3A8, mission);
        return 0;
    }
    mem_w8(mem_r32(G_SCENE) + 0x95E, 0);
    const u32 scene = mem_r32(G_SCENE);
    const u32 flags = mem_r32(scene + 0x96C) & ~0x80u;
    mem_w16(scene + 0x954, 0);
    mem_w32(scene + 0x96C, flags);
    return flags;
}
