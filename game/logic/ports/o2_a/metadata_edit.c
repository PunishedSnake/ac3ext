/*
 * ports/o2_a/metadata_edit.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/metadata_edit.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DIALOG (0x80112DDCu)
#define K_SCREENS (0x80112DC0u)

#define K_CATEGORY (12)
#define K_LABEL_SELECTION (31)
#define K_LABEL_CHOICE (33)
#define K_EDIT_STAGE (35)

static u32 dialog(void)
{ return mem_r32(K_DIALOG); }

static u32 scene(void)
{ return mem_r32(G_SCENE); }

static u32 flags(void)
{ return mem_r32(mem_r32(K_SCREENS) + 92); }

static bool pressed(u32 button, u32 blocked)
{
    const u32 state = scene(); return (mem_r32(state + 300) & button) && !(mem_r32(state + 296) & blocked);
}

void o2_metadata_edit_close(bool clearPressed)
{
    mem_w8(dialog() + K_EDIT_STAGE, 0);
    o2_fade_set(1, 3, -1, -1); o2_fade_set(2, 3, -1, -1);
    if (clearPressed) mem_w32(scene() + 300, 0);
}

void o2_metadata_presence_flags(void)
{
    for (u32 i = 10; i < 31; ++i) mem_w8(flags() + i, 0);
    mem_w8(flags() + 33, 0); mem_w8(flags() + 35, 0);
    for (u32 i = 0; i < 15; ++i) {
        const u32 current = dialog(), category = ((u32)(mem_r16s(current + K_CATEGORY)));
        const u32 mapping = mem_r32(current + 200 + 4 * category);
        const u32 label = mem_r8(current + 36 + 16 * category + mem_r8(mapping + i));
        u32 flag = label + 10;
        if (flag == 21) flag = 33;
        if (flag == 11) flag = 35;
        mem_w8(flags() + flag, 1);
    }
    for (u32 i = 0; i < 4; ++i) {
        const u32 current = dialog(), category = ((u32)(mem_r16s(current + K_CATEGORY)));
        const u32 palette = mem_r8(current + 132 + 4 * category + i);
        if (palette >= 8) continue;
        if (palette == 0) { mem_w8(flags() + 10, 1); mem_w8(flags() + 35, 1); }
        else { mem_w8(flags() + palette + 10, 1); mem_w8(flags() + palette + 11, 1); }
    }
}

/* 800D5D64 */
void o2_metadata_unlock_input(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 original = dialog(), choice = mem_r8(original + K_LABEL_CHOICE);
    const u32 unlock = choice == 14 || choice == 15 ? 181 : choice == 19 ? 180 : 0;
    if (unlock) {
        if (pressed(16, 0x6F)) { mem_w8(original + unlock, 1); sound_play(60); }
        if (pressed(32, 0x5F)) { sound_play(60); mem_w8(dialog() + unlock, 0); }
    }
    if (pressed(16, 0x6F) || pressed(32, 0x5F)) o2_metadata_edit_close(true);
    o2_metadata_presence_flags();
}

/* 800D60FC */
void o2_metadata_label_edit(void)
{
    
    GUEST_FRAME(frame, 40);
    const u32 original = dialog(), category = ((u32)(mem_r16s(original + K_CATEGORY)));
    const u32 labels = original + 36 + 16 * category, palettes = original + 132 + 4 * category;
    if (pressed(32, 0x5F)) { sound_play(59); o2_metadata_edit_close(true); }
    if (mem_r32(scene() + 304) & 2) {
        sound_play(61); const u32 current = dialog(), choice = mem_r8(current + K_LABEL_CHOICE);
        mem_w8(current + K_LABEL_CHOICE, choice < 20 ? choice + 1 : 0);
    }
    if (mem_r32(scene() + 304) & 1) {
        sound_play(61); const u32 current = dialog(), choice = mem_r8(current + K_LABEL_CHOICE);
        mem_w8(current + K_LABEL_CHOICE, choice ? choice - 1 : 20);
    }
    if (pressed(16, 0x6F)) {
        sound_play(60);
        for (u32 i = 0; i < 15; ++i)
            if (mem_r8(labels + i) == mem_r8(dialog() + K_LABEL_CHOICE)) mem_w8(labels + i, 20);
        for (u32 i = 0; i < 4; ++i) {
            const u32 choice = mem_r8(dialog() + K_LABEL_CHOICE), palette = mem_r8(palettes + i);
            if (palette == (choice & 0xFE) && palette < 8) mem_w8(palettes + i, 12);
        }
        u32 current = dialog(), currentCategory = ((u32)(mem_r16s(current + K_CATEGORY)));
        const u32 mapping = mem_r32(current + 200 + 4 * currentCategory);
        const u32 index = mem_r8(mapping + mem_r8(current + K_LABEL_SELECTION) - 1);
        mem_w8(labels + index, mem_r8(current + K_LABEL_CHOICE));
        current = dialog(); const u32 choice = mem_r8(current + K_LABEL_CHOICE);
        if (choice == 14 || choice == 19 || choice == 15) mem_w8(dialog() + K_EDIT_STAGE, 2);
        else o2_metadata_edit_close(false);
    }
    u32 current = dialog();
    mem_w8(flags() + 9, mem_r8(current + K_EDIT_STAGE) ? mem_r8(current + K_LABEL_CHOICE) + 1 : 0);
    current = dialog(); mem_w8(flags() + 7, mem_r8(current + K_LABEL_CHOICE) + 48);
    o2_metadata_presence_flags();
}

/* 800D65BC */
void o2_metadata_label_input(void)
{
    
    GUEST_FRAME(frame, 32);
    const s32 category = mem_r16s(dialog() + K_CATEGORY);
    if (category >= 0 && category <= 2 && pressed(16, 0x2F)) {
        if (category == 1) { o2_fade_set(1, 1, 0, 10); sound_play(60); }
        else { sound_play(60); o2_fade_set(1, 1, 0, 10); }
    }
    if (category == 3) {
    void transfer(u32 selected, u32 from, u32 to) {
            if (mem_r8(dialog() + K_LABEL_SELECTION) != selected) return;
            o2_fade_set(from, 3, -1, -1); o2_fade_set(to, 1, 0, 10);
        }
        if (mem_r32(scene() + 304) & 2) {
            sound_play(61); transfer(2,4,6); transfer(4,6,4); transfer(11,5,7); transfer(13,7,5);
        }
        if (mem_r32(scene() + 304) & 1) {
            sound_play(61); transfer(5,4,6); transfer(3,6,4); transfer(12,7,5);
        }
        if (pressed(16, 0x2F)) {
            sound_play(60);
            if (mem_r8(dialog() + K_LABEL_SELECTION) - 6u >= 4) o2_fade_set(1, 1, 0, 20);
            if (mem_r8(dialog() + K_LABEL_SELECTION) - 6u < 4) o2_fade_set(2, 1, 0, 20);
        }
    }
    if (mem_r32(scene() + 304) & 2) {
        const u32 current = dialog(), currentCategory = ((u32)(mem_r16s(current + K_CATEGORY)));
        const u32 selected = mem_r8(current + K_LABEL_SELECTION);
        if (selected < mem_r8(0x8010AC5Cu + currentCategory)) mem_w8(current + K_LABEL_SELECTION, selected + 1);
        else { mem_w8(current + K_LABEL_SELECTION, 0); mem_w16(dialog() + 14, 0); }
        sound_play(61);
    }
    if (mem_r32(scene() + 304) & 1) {
        sound_play(61); const u32 current = dialog(), selected = mem_r8(current + K_LABEL_SELECTION);
        if (selected >= 2) mem_w8(current + K_LABEL_SELECTION, selected - 1);
        else { mem_w8(current + K_LABEL_SELECTION, 0); mem_w16(dialog() + 14, 2); }
    }
    if (pressed(16, 0x2F)) {
        sound_play(60); mem_w8(dialog() + K_EDIT_STAGE, 1);
        const u32 current = dialog(), currentCategory = ((u32)(mem_r16s(current + K_CATEGORY)));
        const u32 mapping = mem_r32(current + 200 + 4 * currentCategory);
        const u32 index = mem_r8(mapping + mem_r8(current + K_LABEL_SELECTION) - 1);
        mem_w8(current + K_LABEL_CHOICE, mem_r8(current + 36 + 16 * currentCategory + index));
    }
    mem_w8(flags() + 8, mem_r8(dialog() + K_LABEL_SELECTION));
}

void o2_metadata_icon_presence(u32 labelPairFlag)
{
    for (u32 i = 10; i < 18; ++i) mem_w8(flags() + i, 0);
    const u32 initial = dialog(), category = ((u32)(mem_r16s(initial + K_CATEGORY)));
    if (category == 1) {
        u32 flag = (mem_r8(initial + 139) >> 1) + 10;
        if (flag == 11) flag = 17;
        mem_w8(flags() + flag, 1);
    } else for (u32 i = 0; i < 4; ++i) {
        const u32 current = dialog(), currentCategory = ((u32)(mem_r16s(current + K_CATEGORY)));
        u32 flag = (mem_r8(current + 132 + 4 * currentCategory + i) >> 1) + 10;
        if (flag == 11) flag = 17;
        mem_w8(flags() + flag, 1);
    }
    for (u32 i = 0; ; ++i) {
        const u32 current = dialog(), currentCategory = ((u32)(mem_r16s(current + K_CATEGORY)));
        if (i >= mem_r8(0x8010AC5Cu + currentCategory)) break;
        const u32 mapping = mem_r32(current + 200 + 4 * currentCategory);
        const u32 label = mem_r8(current + 36 + 16 * currentCategory + mem_r8(mapping + i));
        if (label >= 8) continue;
        u32 flag = (label >> 1) + 10;
        if (flag == 11) flag = labelPairFlag;
        mem_w8(flags() + flag, 1);
    }
}

/* 800D6B3C */
u32 o2_metadata_icon_option(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 original = dialog(), category = ((u32)(mem_r16s(original + K_CATEGORY)));
    if (category >= 6 || mem_r8(original + 30) - 1u >= 4) return 0;
    const u32 option = original + 156 + 4 * category + mem_r8(original + 30) - 1;
    if (pressed(32, 0x5F)) {
        mem_w8(original + 34, 1); mem_w8(flags() + 62, 0); mem_w8(flags() + 63, 0);
        sound_play(60); mem_w32(scene() + 300, 0); return 0;
    }
    if ((mem_r32(scene() + 304) & 3) && ((mem_r8(dialog() + 30) - 1u) & 1) == 0) {
        sound_play(61); mem_w8(option, 1 - mem_r8(option)); mem_w32(scene() + 304, 0);
    }
    if ((mem_r32(scene() + 304) & 12) && (((s32)(mem_r8(dialog() + 30))) - 1) % 2 == 1) {
        sound_play(61); mem_w8(option, 1 - mem_r8(option)); mem_w32(scene() + 304, 0);
    }
    if (pressed(16, 0x6F)) {
        mem_w8(dialog() + 34, 0);
        if (mem_r8(dialog() + 30) - 1u < 2) o2_fade_set(1, 3, -1, -1);
        if (mem_r8(dialog() + 30) - 3u < 2) o2_fade_set(2, 3, -1, -1);
        o2_fade_set(1, 3, -1, -1); o2_fade_set(2, 3, -1, -1);
        mem_w8(flags() + 62, 0); mem_w8(flags() + 63, 0); sound_play(60); return 0;
    }
    mem_w8(flags() + 7, 5 * mem_r8(dialog() + 32) + 18);
    const s32 currentCategory = mem_r16s(dialog() + K_CATEGORY);
    u32 base_flag(void) {
        return currentCategory == 1 || currentCategory == 2 ? 15u
            : ((u32)(7 * ((((s32)(mem_r8(dialog() + 30))) - 1) % 2) + 1));
    }
    if (mem_r8(option) == 0) {
        mem_w8(flags() + 62, base_flag());
        mem_w8(flags() + 63, base_flag() + 1 + mem_r8(dialog() + 32));
    } else {
        mem_w8(flags() + 63, base_flag());
        mem_w8(flags() + 62, base_flag() + 1 + mem_r8(dialog() + 32));
    }
    o2_metadata_icon_presence(35);
    return 1;
}

/* 800D7194 */
void o2_metadata_icon_edit(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 original = dialog(), category = ((u32)(mem_r16s(original + K_CATEGORY)));
    if (category >= 6 || mem_r8(original + 30) - 1u >= 4) return;
    const u32 palettes = original + 132 + 4 * category, labels = original + 36 + 16 * category;
    if (pressed(32, 0x5F)) {
        mem_w8(original + 34, 0); o2_fade_set(1, 3, -1, -1); o2_fade_set(2, 3, -1, -1);
        sound_play(59); mem_w32(scene() + 300, 0);
    }
    if (mem_r32(scene() + 304) & 2) {
        sound_play(61); const u32 current = dialog(), choice = mem_r8(current + 32);
        mem_w8(current + 32, choice < 6 ? choice + 1 : 0);
    }
    if (mem_r32(scene() + 304) & 1) {
        sound_play(61); const u32 current = dialog(), choice = mem_r8(current + 32);
        mem_w8(current + 32, choice ? choice - 1 : 6);
    }
    if (pressed(16, 0x6F)) {
        sound_play(60);
        for (u32 i = 0; i < 4; ++i)
            if (mem_r8(palettes + i) == 2 * mem_r8(dialog() + 32)) mem_w8(palettes + i, 12);
        for (u32 i = 0; ; ++i) {
            u32 current = dialog(), currentCategory = ((u32)(mem_r16s(current + K_CATEGORY)));
            if (i >= mem_r8(0x8010AC5Cu + currentCategory)) break;
            const u32 pair = 2 * mem_r8(current + 32);
            if (pair >= 8) continue;
            u32 mapping = mem_r32(current + 200 + 4 * currentCategory), slot = labels + mem_r8(mapping + i);
            if (mem_r8(slot) == pair) mem_w8(slot, 20);
            current = dialog(); currentCategory = ((u32)(mem_r16s(current + K_CATEGORY)));
            mapping = mem_r32(current + 200 + 4 * currentCategory); slot = labels + mem_r8(mapping + i);
            if (mem_r8(slot) == 2 * mem_r8(current + 32) + 1) mem_w8(slot, 20);
        }
        u32 current = dialog(); mem_w8(palettes + mem_r8(current + 30) - 1, 2 * mem_r8(current + 32));
        current = dialog(); const u32 choice = mem_r8(current + 32);
        if (choice == 0 || choice == 3 || choice == 4) mem_w8(dialog() + 34, 2);
        else { mem_w8(current + 34, 0); o2_fade_set(1, 3, -1, -1); o2_fade_set(2, 3, -1, -1); }
    }
    u32 current = dialog();
    mem_w8(flags() + 9, mem_r8(current + 34) ? mem_r8(current + 32) + 1 : 0);
    const u32 choice = mem_r8(dialog() + 32);
    mem_w8(flags() + 7, choice == 6 ? 68 : 5 * choice + 17);
    o2_metadata_icon_presence(17);
}
