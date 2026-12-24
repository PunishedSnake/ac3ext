/*
 * ports/o2_a/campaign_presets.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/campaign_presets.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DIALOG (0x80112DDCu)
#define K_SCENE_PROGRESS (348)
#define K_PROGRESS_STRIDE (92)

#define K_GROUP_ORDER (0x8010A520u)
#define K_MISSION_LABELS (0x8010A508u)

#define K_LABEL_MASKS (0x8010A540u)
#define K_ICON_KINDS (0x8010A560u)

/* 800D1B6C */
void o2_campaign_presets(void)
{
    
    GUEST_FRAME(frame, 48);
    const s32 selected = ((s32)(o2_selection_bit_index(mem_r32(mem_r32(G_SCENE) + 292))));
    for (u32 row = 0; row < 5; ++row) {
        const u32 group = mem_r8(K_GROUP_ORDER + row);
        const u32 labels = mem_r32(K_DIALOG) + 36 + 16 * group;
        for (s32 i = 14; i >= 0; --i) mem_w8(labels + ((u32)(i)), 20);
        for (u32 mission = 11; mission < 31; ++mission) {
            for (u32 i = 0; i < 15; ++i) {
                const u32 state = mem_r32(G_SCENE);
                const u32 mask = ((u32)(mem_r16s(K_LABEL_MASKS + 2 * i)));
                if (mask & mem_r16(state + K_SCENE_PROGRESS + K_PROGRESS_STRIDE * row + 2 * mission))
                    mem_w8(labels + i, mem_r8(K_MISSION_LABELS + mission - 11));
            }
        }
        const u32 progress = mem_r32(G_SCENE) + K_SCENE_PROGRESS + K_PROGRESS_STRIDE * row + 64;
        const u32 iconGroup = mem_r8(K_GROUP_ORDER + row), dialog = mem_r32(K_DIALOG);
        const u32 icons = dialog + 132 + 4 * iconGroup, options = dialog + 156 + 4 * iconGroup;
        for (s32 i = 3; i >= 0; --i) mem_w8(icons + ((u32)(i)), 12);
        for (u32 kind = 0; kind < 6; ++kind) for (u32 slot = 0; slot < 4; ++slot) {
            if (mem_r16s(K_ICON_KINDS + 2 * slot) != mem_r8(progress + 18 + kind)) continue;
            const u32 icon = 2 * kind;
            mem_w8(icons + slot, icon);
            if (icon == 0) mem_w8(options + slot, (mem_r16(progress + 16) & 4) ? 0 : 1);
            if (icon == 6) mem_w8(options + slot, (mem_r16(progress + 16) & 8) ? 0 : 1);
            if (icon == 8) mem_w8(options + slot, (mem_r16(progress + 16) & 16) ? 1 : 0);
        }
        const u32 completion = mem_r16(progress + 16);
        const u32 target = mem_r32(K_DIALOG), targetGroup = mem_r8(K_GROUP_ORDER + row);
        mem_w8(target + 21 + targetGroup, (completion & 2) ? 0 : (completion & 1) ? 2 : 1);
    }
    const bool complete = (mem_r32(mem_r32(G_SCENE) + 288) & 4) != 0;
    mem_w8(mem_r32(K_DIALOG) + 20, complete ? 0 : 1);
    if (selected < 0) return;
    u32 state = mem_r32(G_SCENE), progress = state + 412 + K_PROGRESS_STRIDE * ((u32)(selected));
    const u32 category = mem_r32(state + 292) == 4 ? mem_r8(progress + 3) / 38 : mem_r8(progress + 3) >> 4;
    mem_w8(mem_r32(K_DIALOG) + 27, category - 1);
    state = mem_r32(G_SCENE);
    const u32 unlocked = mem_r32(state + 436 + K_PROGRESS_STRIDE * ((u32)(selected)));
    mem_w8(mem_r32(K_DIALOG) + 180, (unlocked & 8) ? 1 : 0);
    mem_w8(mem_r32(K_DIALOG) + 181, (unlocked & 16) ? 1 : 0);
}

/* 800D3088 */
void o2_campaign_dialog_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 dialog = mem_r32(K_DIALOG);
    mem_w8(dialog + 1, mem_r8(dialog + 1) + 1); mem_w8(mem_r32(K_DIALOG) + 2, 0);
    o2_fade_set(1, 0, 0, 0); o2_fade_set(2, 0, 0, 0);
    o2_group_set(2, 12); o2_group_set(0, 1);
    o2_entry_reset(2, 2); o2_entry_reset(2, 3);
    o2_upload_pack(mem_r32(mem_r32(mem_r32(0x80112DC4u) + 28) + 12));
    const u32 current = mem_r32(K_DIALOG);
    mem_w16(current + 14, 0); mem_w8(current + 20, 0);
    for (u32 i = 0; i < 4; ++i) mem_w8(mem_r32(K_DIALOG) + 21 + i, 0);
    const u32 target = mem_r32(K_DIALOG), screens = mem_r32(0x80112DC0u);
    mem_w32(target + 224, 1); mem_w8(mem_r32(screens + 92) + 11, 4);
    mem_w8(mem_r32(mem_r32(0x80112DC0u) + 92) + 10, 0);
    o2_flag(62, 0); o2_campaign_presets();
    o2x_control_open();
}

/* 800D1F54 */
u32 o2_campaign_presets_apply(void)
{
    
    GUEST_FRAME(frame, 24);
    const s32 selected = ((s32)(o2_selection_bit_index(mem_r32(mem_r32(G_SCENE) + 292))));
    const u32 kMissionFromLabel = 0x8010A528u;
    for (u32 row = 0; row < 5; ++row) {
        const u32 group = mem_r8(K_GROUP_ORDER + row), labels = mem_r32(K_DIALOG) + 36 + 16 * group;
        const u32 clearRecord = mem_r32(G_SCENE) + K_SCENE_PROGRESS + K_PROGRESS_STRIDE * row;
        for (u32 mission = 11; mission <= 31; ++mission) mem_w16(clearRecord + 2 * mission, 0);
        const u32 record = mem_r32(G_SCENE) + K_SCENE_PROGRESS + K_PROGRESS_STRIDE * row;
        for (u32 i = 0; i < 15; ++i) {
            const u32 mission = mem_r8(kMissionFromLabel + mem_r8(labels + i));
            if (mission != 31) mem_w16(record + 2 * mission, mem_r16(K_LABEL_MASKS + 2 * i));
        }
        const u32 tail = mem_r32(G_SCENE) + K_SCENE_PROGRESS + K_PROGRESS_STRIDE * row + 64;
        const u32 iconGroup = mem_r8(K_GROUP_ORDER + row), current = mem_r32(K_DIALOG);
        const u32 icons = current + 132 + 4 * iconGroup, options = current + 156 + 4 * iconGroup;
        for (s32 kind = 5; kind >= 0; --kind) mem_w8(tail + 18 + ((u32)(kind)), 255);
        for (u32 slot = 0; slot < 4; ++slot) {
            const u32 kind = mem_r8(icons + slot) >> 1;
            if (kind >= 6) continue;
            mem_w8(tail + 18 + kind, mem_r8(K_ICON_KINDS + 2 * slot));
            const u32 icon = mem_r8(icons + slot);
            const u32 bit = icon == 0 ? 4 : icon == 6 ? 8 : icon == 8 ? 16 : 0;
            if (bit) {
                const bool set = mem_r8(options + slot) == (icon == 8 ? 1u : 0u);
                const u32 old = mem_r16(tail + 16);
                mem_w16(tail + 16, set ? old | bit : old & ~bit);
            }
        }
        mem_w16(tail + 16, mem_r16(tail + 16) & ~3u);
        const u32 completion = mem_r8(mem_r32(K_DIALOG) + 21 + mem_r8(K_GROUP_ORDER + row));
        if (completion == 0) mem_w16(tail + 16, mem_r16(tail + 16) | 2);
        if (completion == 2) mem_w16(tail + 16, mem_r16(tail + 16) | 1);
    }
    const u32 state = mem_r32(G_SCENE), completion = mem_r32(state + 288) & ~4u;
    mem_w32(state + 288, completion);
    if (mem_r8(mem_r32(K_DIALOG) + 20) == 0) mem_w32(state + 288, completion | 4);
    if (selected < 0) return completion | 4;
    const u32 record = mem_r32(G_SCENE) + K_SCENE_PROGRESS + K_PROGRESS_STRIDE * ((u32)(selected));
    for (u32 option = 0; option < 2; ++option) {
        const u32 bit = 8u << option, old = mem_r32(record + 88);
        mem_w32(record + 88, mem_r8(mem_r32(K_DIALOG) + 180 + option) == 1 ? old | bit : old & ~bit);
    }
    const u32 currentState = mem_r32(G_SCENE), category = mem_r8(mem_r32(K_DIALOG) + 27);
    if (category < 3) {
        const u32 value = (category + 1) * (mem_r32(currentState + 292) == 4 ? 38 : 16);
        const u32 target = currentState + K_SCENE_PROGRESS + K_PROGRESS_STRIDE * ((u32)(selected));
        for (size_t _i1 = 0; _i1 < 4; ++_i1) { const u32 field = ((const u32[]){79u, 75u, 71u, 67u})[_i1]; mem_w8(target + field, value); }
        return target + 60;
    }
    return 4;
}
