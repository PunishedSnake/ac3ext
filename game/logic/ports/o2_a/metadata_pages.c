/*
 * ports/o2_a/metadata_pages.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/metadata_pages.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DIALOG (0x80112DDCu)
#define K_SCREENS (0x80112DC0u)
#define K_MENU (0x80112DC4u)

#define K_CATEGORY (12)
#define K_FOCUS (14)
#define K_PAGE (16)
#define K_COMPACT (28)
#define K_PRESET (29)

#define K_LABEL_COUNTS (0x8010AC5Cu)

static u32 dialog(void)
{ return mem_r32(K_DIALOG); }

static u32 scene(void)
{ return mem_r32(G_SCENE); }

static s32 focus(void)
{ return mem_r16s(dialog() + K_FOCUS); }

static s32 category(void)
{ return mem_r16s(dialog() + K_CATEGORY); }

static u32 flags(void)
{ return mem_r32(mem_r32(K_SCREENS) + 92); }

static bool pressed(u32 button, u32 blocked)
{
    const u32 state = scene(); return (mem_r32(state + 300) & button) && !(mem_r32(state + 296) & blocked);
}

static bool repeat(u32 button)
{ return (mem_r32(scene() + 304) & button) != 0; }

void o2_metadata_parent(u32 group)
{
    if (group == 0 || group == 2) { o2_entry_enter(0, 1); mem_w8(dialog(), 0); }
    if (group == 1 || group == 3) { o2_group_set(2, 8); mem_w8(dialog(), 2); }
    mem_w8(dialog() + 1, 0);
}

/* 800D4F78 */
u32 o2_metadata_summary_input(void)
{
    
    GUEST_FRAME(frame, 40);
    const s32 group = category();
    if (group == 2 && mem_r16(dialog() + K_FOCUS) - 2u < 2) mem_w16(dialog() + K_FOCUS, 0);
    if (pressed(64, 0x2F) && focus() != 4) {
        sound_play(60); mem_w32(scene() + 300, 0);
        const u32 current = dialog(); mem_w8(current + 30, 0); mem_w16(current + K_FOCUS, 4); mem_w8(dialog() + 31, 0);
    }
    if (group < 4) {
        if (repeat(2)) {
            sound_play(61);
            const u32 current = dialog(); mem_w16(current + K_FOCUS, focus() < 4 ? mem_r16(current + K_FOCUS) + 1 : 0);
            if (group == 2 && focus() == 2) mem_w16(dialog() + K_FOCUS, mem_r16(dialog() + K_FOCUS) + 2);
        }
        if (repeat(1)) {
            sound_play(61);
            const u32 current = dialog(); mem_w16(current + K_FOCUS, focus() > 0 ? mem_r16(current + K_FOCUS) - 1 : 4);
            if (group == 2 && focus() == 3) mem_w16(dialog() + K_FOCUS, mem_r16(dialog() + K_FOCUS) - 2);
        }
    } else mem_w16(dialog() + K_FOCUS, 0);
    for (size_t _i1 = 0; _i1 < 2; ++_i1) { const u32 direction = ((const u32[]){8u, 4u})[_i1]; if (repeat(direction)) {
        if (focus() < 4) sound_play(61);
        if (focus() == 0 && group < 4) o2_metadata_layout_reset();
        if (focus() == 1) {
            const u32 current = dialog(); mem_w8(current + 20, o2x_control_step(mem_r8(current + 20), direction == 8 ? 1 : -1, g_settings_menu && group == 0));
        }
        if (focus() == 2) {
            const u32 target = dialog() + 21 + ((u32)(group)), old = mem_r8(target);
            mem_w8(target, direction == 8 ? (old < 2 ? old + 1 : 0) : (old ? old - 1 : 2));
        }
        if (focus() == 3) {
            const u32 target = dialog() + 27, old = mem_r8(target);
            mem_w8(target, direction == 8 ? (old < 2 ? old + 1 : 0) : (old ? old - 1 : 2));
        }
    }
    if (pressed(16, 0x2F) && focus() == 4) {
        if (g_settings_menu) o2x_control_keep();
        o2_campaign_presets_apply(); sound_play(60); o2_metadata_parent(((u32)(group)));
    }
    if (pressed(32, 0x5F)) {
        sound_play(59); o2_entry_enter(0, 1); mem_w8(dialog(), 0); mem_w8(dialog() + 1, 0); mem_w32(scene() + 300, 0);
    }
    mem_w8(flags() + 1, mem_r8(dialog() + K_FOCUS)); }
    void choiceFlag(u32 flag, u32 field, u32 value, s32 row) {
        const u32 current = dialog();
        mem_w8(flags() + flag, mem_r8(current + field) == value ? (mem_r16s(current + K_FOCUS) == row ? 2 : 0) : 1);
    }
    choiceFlag(2, 20, 0, 1); choiceFlag(3, 20, 1, 1);
    if (g_settings_menu && group == 0) {                /* the third choice (control_page.c) */
        if (o2x_control_modern(true)) mem_w8(flags() + 3, 1);
        o2x_control_draw(true, focus() == 1);
    }
    for (u32 value = 0; value < 3; ++value) choiceFlag(4 + value, 21 + ((u32)(group)), value, 2);
    choiceFlag(7, 27, 0, 3); choiceFlag(34, 27, 1, 3); choiceFlag(9, 27, 2, 3);
    mem_w8(flags() + 10, focus() == 4 ? 2 : 0);
    if (((u32)(group)) < 2 || group == 3) for (size_t _i2 = 0; _i2 < 3; ++_i2) { const u32 flag = ((const u32[]){12u, 13u, 14u})[_i2]; mem_w8(flags() + flag, 0); }
    if (group == 2) {
        mem_w8(flags() + 12, 0);
        for (size_t _i3 = 0; _i3 < 8; ++_i3) { const u32 flag = ((const u32[]){13u, 14u, 4u, 5u, 6u, 7u, 34u, 9u})[_i3]; mem_w8(flags() + flag, 1); }
    }
    if (((u32)(group)) - 4u < 2) for (size_t _i4 = 0; _i4 < 11; ++_i4) { const u32 flag = ((const u32[]){12u, 13u, 14u, 2u, 3u, 4u, 5u, 6u, 7u, 34u, 9u})[_i4]; mem_w8(flags() + flag, 1); }
    if (group < 4) {
        switch (focus()) {
        case 0: mem_w8(flags() + 20, 0); break;
        case 1: mem_w8(flags() + 20, mem_r8(dialog() + 20) + 1); break;
        case 2: mem_w8(flags() + 20, mem_r8(dialog() + 21 + ((u32)(group))) + 3); break;
        case 3: mem_w8(flags() + 20, mem_r8(dialog() + 27) + 101); break;
        case 4: mem_w8(flags() + 20, group == 1 ? 9 : 8); break;
        default: break;
        }
    } else if (group == 4 || group == 5) mem_w8(flags() + 20, group == 4 ? 86 : 87);
    if (group < 4) return focus() == 4 ? (group == 1 ? 9u : 8u) : 4u;
    return group == 4 ? 86u : group == 5 ? 87u : 5u;
}

void o2_metadata_connectors(struct guest_frame* frame)
{
    for (u32 i = 28; i < 33; ++i) mem_w8(FRAME_AT(*frame, i), 0);
    for (u32 i = 0; i < mem_r8(K_LABEL_COUNTS + ((u32)(category()))); ++i) {
        const u32 current = dialog(), group = ((u32)(mem_r16s(current + K_CATEGORY)));
        const u32 record = mem_r32(current + 184 + 4 * group) + 16 * i, fade = mem_r32(record);
        if (fade != 0 && o2_fade_state(fade) != 2) continue;
        const u32 packet = mem_r32(dialog() + 8);
        for (u32 word = 0; word < 3; ++word) mem_w32(FRAME_AT(*frame, 16 + 4 * word), mem_r32(record + 4 + 4 * word));
        const u32 next = o2_polyline3_double(FRAME_AT(*frame, 16), packet, mem_r32(mem_r32(K_MENU) + 8) + 4);
        mem_w32(dialog() + 8, next);
    }
    if (category() != 3) return;
    for (u32 i = 56; i < 61; ++i) mem_w8(FRAME_AT(*frame, i), 0);
    for (u32 i = 0; i < 3; ++i) {
        const u32 record = 0x8010AC20u + 20 * i, fade = mem_r32(record);
        if (fade != 0 && o2_fade_state(fade) != 2) continue;
        const u32 packet = mem_r32(dialog() + 8);
        for (u32 word = 0; word < 4; ++word) mem_w32(FRAME_AT(*frame, 40 + 4 * word), mem_r32(record + 4 + 4 * word));
        const u32 next = o2_polyline4_double(FRAME_AT(*frame, 40), packet, mem_r32(mem_r32(K_MENU) + 8) + 4);
        mem_w32(dialog() + 8, next);
    }
}

/* 800D7DB0 */
u32 o2_metadata_detail_input(void)
{
    
    GUEST_FRAME(frame, 88);
    const s32 originalGroup = category();
    if (pressed(64, 0x2F) && (focus() != 2 || mem_r8(dialog() + K_PRESET) == 1) && !(mem_r32(dialog() + 32) & 0xFFFF0000u)) {
        sound_play(60); mem_w32(scene() + 300, 0);
        const u32 current = dialog(); mem_w8(current + 30, 0); mem_w16(current + K_FOCUS, 2); mem_w8(dialog() + 31, 0); mem_w8(dialog() + K_PRESET, 0);
        const s32 group = category();
        if (group == 0 || group == 3) o2_entry_position(2, group == 0 ? 9 : 11, 0, 0);
        mem_w8(flags() + 8, 0);
    }
    if (focus() < 3) {
        if (repeat(2)) {
            sound_play(61);
            const u32 current = dialog(); mem_w16(current + K_FOCUS, mem_r16(current + K_FOCUS) + 1);
            if (focus() == 3) {
                if (mem_r8(current + K_COMPACT) == 0) mem_w8(current + 30, category() == 1 ? 4 : 1);
                else mem_w8(current + 31, 1);
            }
        }
        if (repeat(1)) {
            sound_play(61);
            const u32 current = dialog();
            if (focus() > 0) mem_w16(current + K_FOCUS, mem_r16(current + K_FOCUS) - 1);
            else {
                mem_w16(current + K_FOCUS, 3);
                const u32 compact = mem_r8(current + K_COMPACT);
                if (compact == 0) mem_w8(current + 30, 4);
                if (compact == 1) {
                    mem_w8(current + 31, mem_r8(K_LABEL_COUNTS + ((u32)(mem_r16s(current + K_CATEGORY)))));
                    if (category() == 3) { o2_fade_set(5, 3, -1, -1); o2_fade_set(7, 1, 0, 10); }
                }
            }
        }
        const bool preset = focus() == 2 && mem_r8(dialog() + K_PRESET) == 1;
        if (preset && pressed(16, 0x6F)) {
            sound_play(60);
            if (category() == 0) o2_dialog_preset_full();
            if (category() == 1) o2_dialog_preset_first();
            if (category() == 2) o2_dialog_preset_second();
            if (category() == 3) o2_dialog_preset_third();
        } else if ((!preset || (mem_r32(scene() + 300) & 16)) && pressed(16, 0x2F) && focus() == 2) {
            sound_play(60); o2_campaign_presets_apply(); o2_metadata_parent(((u32)(originalGroup))); mem_w32(dialog() + K_PAGE, 0);
        }
    } else if (mem_r8(dialog() + K_COMPACT) == 0) {
        switch (mem_r8(dialog() + 34)) {
        case 0: o2_metadata_icon_input(); break;
        case 1: o2_metadata_icon_edit(); break;
        case 2: o2_metadata_icon_option(); break;
        default: break;
        }
    } else {
        switch (mem_r8(dialog() + 35)) {
        case 0: o2_metadata_label_input(); break;
        case 1: o2_metadata_label_edit(); break;
        case 2: o2_metadata_unlock_input(); break;
        default: break;
        }
        const u32 current = dialog(), stage = mem_r8(current + 35);
        u32 caption = 48;
        if (stage == 1) caption += mem_r8(current + 33);
        else if (stage == 0 || stage == 2) {
            const u32 group = ((u32)(mem_r16s(current + K_CATEGORY))), selection = mem_r8(current + 31);
            const u32 mapping = mem_r32(current + 200 + 4 * group);
            caption += mem_r8(current + 36 + 16 * group + mem_r8(mapping + selection - 1));
        }
        if (stage == 2) {
            const bool unlocked = (mem_r32(scene() + 292) & 16) != 0;
            if (caption == 62 || caption == 63) caption = unlocked ? 93 : 88;
            if (caption == 67) caption = unlocked ? 94 : 89;
        } else {
            if (caption == 62 && mem_r8(current + 181) == 1) caption = 91;
            if (caption == 63 && mem_r8(dialog() + 181) == 1) caption = 92;
            if (caption == 67 && mem_r8(dialog() + 180) == 1) caption = 90;
        }
        mem_w8(flags() + 7, caption);
    }
    if (pressed(32, 0x5F)) {
        sound_play(59); o2_entry_enter(0, 1); mem_w8(dialog(), 0); mem_w8(dialog() + 1, 0); mem_w32(dialog() + K_PAGE, 0); mem_w32(scene() + 300, 0);
    }
    if (mem_r8(dialog() + K_COMPACT) == 1) o2_metadata_connectors(&(frame));
    for (size_t _i5 = 0; _i5 < 2; ++_i5) { const u32 direction = ((const u32[]){8u, 4u})[_i5]; if (repeat(direction)) {
        if (focus() < 3 && mem_r32(dialog() + K_CATEGORY) != 0x00010002u) sound_play(61);
        if (focus() == 0) {
            mem_w32(dialog() + K_PAGE, 0); o2_entry_reset(2, 2); o2_entry_reset(2, 3); o2_group_set(2, 12);
            mem_w8(flags() + 7, 0); mem_w8(flags() + 20, 0);
        }
        if (focus() == 1) o2_metadata_layout_toggle();
        if (focus() == 2) { const u32 current = dialog(); mem_w8(current + K_PRESET, 1 - mem_r8(current + K_PRESET)); }
    }
    if (focus() != 2) mem_w8(dialog() + K_PRESET, 0); }
    mem_w8(flags() + 1, mem_r8(dialog() + K_FOCUS));
    mem_w8(flags() + 59, category() == 2 ? 1 : 0);
    mem_w8(flags() + 2, focus() == 0 ? 0 : 1);
    void choiceFlag(u32 flag, u32 field, u32 value, s32 row) {
        const u32 current = dialog();
        mem_w8(flags() + flag, mem_r8(current + field) == value ? (mem_r16s(current + K_FOCUS) == row ? 2 : 0) : 1);
    }
    choiceFlag(3, K_COMPACT, 0, 1); choiceFlag(4, K_COMPACT, 1, 1);
    choiceFlag(5, K_PRESET, 0, 2); choiceFlag(6, K_PRESET, 1, 2);
    mem_w8(flags() + 21, 0);
    if (focus() == 0) mem_w8(flags() + 21, 11);
    if (focus() == 1) mem_w8(flags() + 21, mem_r8(dialog() + K_COMPACT) == 0 ? 12 : 13);
    if (focus() == 2) mem_w8(flags() + 21, mem_r8(dialog() + K_PRESET) != 0 ? 16 : (mem_r32(scene() + 292) & 16) ? 10 : 9);
    if (focus() < 3) mem_w8(flags() + 7, 0);
    return focus() < 3 ? flags() : 0;
}

/* 800D8CA8 */
u32 o2_metadata_page_tick(u32 inheritedOffset)
{
    
    GUEST_FRAME(frame, 32);
    void reset(void) { mem_w32(dialog() + K_PAGE, 0); o2_entry_reset(2, 2); o2_entry_reset(2, 3); o2_group_set(2, 12); }
    if (mem_r16(scene() + 342) & 0xB) { mem_w32(dialog() + 224, 1); reset(); }
    if (mem_r32(dialog() + K_PAGE) == 0) o2_metadata_font_dispatch();
    if (mem_r32(dialog() + K_PAGE) == 1) {
        if (mem_r8(dialog() + K_COMPACT) == 0) o2_metadata_icons_draw(inheritedOffset);
        if (mem_r8(dialog() + K_COMPACT) == 1) o2_metadata_labels_draw();
    }
    if (mem_r32(dialog() + K_PAGE) == 0) o2_metadata_summary_input();
    else if (mem_r32(dialog() + K_PAGE) == 1) o2_metadata_detail_input();
    if (mem_r32(dialog() + 224) != 0) {
        if (mem_r16s(scene() + 342) == 0) {
            const u32 masks[] = {4, 2, 16, 1, 8, 32}, groups[] = {0, 0, 1, 2, 3, 5};
            for (u32 i = 0; i < 6; ++i) if (mem_r32(scene() + 292) & masks[i]) mem_w16(dialog() + K_CATEGORY, groups[i]);
            if (category() < 4) { mem_w32(dialog() + 228, 1); mem_w8(flags() + 11, 4); mem_w32(dialog() + 224, 0); }
            mem_w32(dialog() + 232, mem_r32(scene() + 292));
            if (mem_r32(scene() + 292) == 0) mem_w16(dialog() + K_CATEGORY, 4);
            return 0;
        }
        if (mem_r16(scene() + 342) & 8) mem_w8(flags() + 11, 5);
    } else if (mem_r16s(scene() + 342) != 0 || mem_r32(scene() + 292) != mem_r32(dialog() + 232)) mem_w32(dialog() + 224, 1);
    mem_w32(dialog() + 232, mem_r32(scene() + 292));
    if (mem_r32(scene() + 292) == 0) mem_w16(dialog() + K_CATEGORY, 4);
    if (mem_r32(dialog() + 228) != 0) {
        reset();
        if (category() < 4) o2_upload_tim(mem_r32(mem_r32(mem_r32(K_MENU) + 444) + 4 * ((u32)(category()))));
        mem_w8(flags() + 11, 4); mem_w8(dialog() + 31, 0); mem_w32(dialog() + 228, 0);
        for (size_t _i6 = 0; _i6 < 5; ++_i6) { const u32 field = ((const u32[]){30u, 34u, 35u, 32u, 33u})[_i6]; mem_w8(dialog() + field, 0); }
        mem_w16(dialog() + K_FOCUS, 0); o2_campaign_presets();
        mem_w8(flags() + 62, 0); mem_w8(flags() + 63, 0);
        o2_fade_set(1, 3, -1, -1); o2_fade_set(2, 3, -1, -1);
        return mem_r32(mem_r32(K_SCREENS) + 88) + 4;
    }
    const u32 group = mem_r8(dialog() + K_CATEGORY);
    mem_w8(flags() + 11, group);
    return group;
}
