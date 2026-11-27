/*
 * ports/o2_a/metadata_draw.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/metadata_draw.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DIALOG (0x80112DDCu)
#define K_SCREENS (0x80112DC0u)
#define K_MENU (0x80112DC4u)

#define K_LABEL_RECTS (0x8010A7C0u)
#define K_ICON_RECTS (0x8010A880u)

#define K_LABEL_SELECTION (31)
#define K_ICON_SELECTION (30)

typedef struct LabelPlacement {
    u16 index, x, y;
} LabelPlacement;

static u32 selection(u32 field)
{ return 1u << (mem_r8(mem_r32(K_DIALOG) + field) & 31); }

void o2_metadata_label_at(struct guest_frame* frame, u32 labels, u32 mask, u32 index, u32 bit, u32 x, u32 y)
{
    const u32 label = o2_metadata_label(mem_r8(labels + index));
    const u32 packet = mem_r32(mem_r32(K_DIALOG) + 8);
    mem_w32(FRAME_AT(*frame, 16), packet);
    const u32 next = o2_metadata_quad(x, y, K_LABEL_RECTS + 8 * label, 1 + ((mask >> bit) & 1), packet);
    mem_w32(mem_r32(K_DIALOG) + 8, next);
}

/* 800D3388 */
void o2_metadata_labels_full(void)
{
    
    GUEST_FRAME(frame, 48);
    const u32 dialog = mem_r32(K_DIALOG), labels = dialog + 36, palettes = dialog + 132;
    const bool markLabels = mem_r8(dialog + 35) != 0;
    auto flags(void) { return mem_r32(mem_r32(K_SCREENS) + 92); }
    for (u32 i = 10; i < 32; ++i) mem_w8(flags() + i, 0);
    if (markLabels) {
        for (u32 i = 0; i < 15; ++i) {
            const u32 table = flags();
            mem_w8(table + 10 + mem_r8(labels + i), 1);
        }
        for (u32 i = 0; i < 4; ++i) if (mem_r8(palettes + i) < 8) {
            u32 table = flags(); mem_w8(table + 10 + mem_r8(palettes + i), 1);
            table = flags(); mem_w8(table + 11 + mem_r8(palettes + i), 1);
        }
    }
    const u32 mask = selection(K_LABEL_SELECTION);
    const LabelPlacement layout[] = {
        {0,40,149}, {1,40,183}, {2,40,216}, {3,40,249}, {4,40,282}, {5,40,315}, {6,40,348},
        {7,252,138}, {8,252,169}, {9,252,199}, {10,252,229}, {11,252,259}, {12,252,289},
        {13,252,319}, {14,252,349}
    };
    for (u32 i = 0; i < 15; ++i)
        o2_metadata_label_at(&(frame), labels, mask, layout[i].index, i + 1, layout[i].x, layout[i].y);
}

/* 800D38EC */
void o2_metadata_labels_first(void)
{
    
    GUEST_FRAME(frame, 48);
    const u32 dialog = mem_r32(K_DIALOG), labels = dialog + 52;
    const u32 mask = selection(K_LABEL_SELECTION);
    for (u32 i = 0; i < 10; ++i) {
        const u32 column = i / 5, row = i % 5, index = column ? row + 8 : row + 1;
        o2_metadata_label_at(&(frame), labels, mask, index, i + 1, column ? 252 : 40, 183 + 33 * row);
    }
}

/* 800D3BE0 */
void o2_metadata_labels_second(void)
{
    
    GUEST_FRAME(frame, 48);
    const u32 dialog = mem_r32(K_DIALOG), labels = dialog + 68;
    const u32 mask = selection(K_LABEL_SELECTION);
    const LabelPlacement layout[] = {
        {0,40,160}, {1,40,193}, {2,40,226}, {3,40,259}, {4,40,292}, {5,40,325},
        {7,252,149}, {8,252,180}, {9,252,211}, {10,252,242}, {11,252,273}, {12,252,304}, {14,252,335}
    };
    for (u32 i = 0; i < 13; ++i)
        o2_metadata_label_at(&(frame), labels, mask, layout[i].index, i + 1, layout[i].x, layout[i].y);
}

/* 800D3FA0 */
void o2_metadata_labels_third(void)
{
    
    GUEST_FRAME(frame, 48);
    const u32 dialog = mem_r32(K_DIALOG), labels = dialog + 84;
    const u32 mask = selection(K_LABEL_SELECTION);
    const LabelPlacement layout[] = {
        {1,41,150}, {8,41,181}, {0,41,238}, {7,41,268}, {14,41,340},
        {2,144,145}, {3,144,177}, {4,144,208}, {5,144,241},
        {11,252,150}, {12,252,181}, {10,252,238}, {9,252,268}
    };
    for (u32 i = 0; i < 13; ++i)
        o2_metadata_label_at(&(frame), labels, mask, layout[i].index, i + 1, layout[i].x, layout[i].y);
    if (o2_fade_state(6) == 2) o2_text_ordering_table(mem_r32(mem_r32(K_MENU) + 8));
    o2_text_ordering_table(0xFFFFFFFFu);
}

void o2_metadata_icons_at(struct guest_frame* frame, u32 palettes, u32 options, u32 entry)
{
    for (u32 i = 0; i < 4; ++i) {
        const u32 preset = mem_r8(palettes + i);
        const u32 offset = preset == 0 || preset == 6 || preset == 8 ? mem_r8(options + i) : 0;
        mem_w32(FRAME_AT(*frame, 32 + 4 * i), offset);
    }
    const u32 mask = selection(K_ICON_SELECTION);
    o2_entry_position_read(2, entry, FRAME_AT(*frame, 24));
    typedef struct IconPlacement {
    s16 x;
    u16 y, pair;
    bool right;
} IconPlacement;
    const IconPlacement layout[] = {
        {45,155,0,false}, {45,304,0,true}, {-1,231,1,false}, {82,231,1,true},
        {235,155,2,false}, {235,304,2,true}, {188,231,3,false}, {271,231,3,true}
    };
    u32 packet = mem_r32(mem_r32(K_DIALOG) + 8);
    for (size_t _i1 = 0; _i1 < AC3_COUNT(layout); ++_i1) { __auto_type item = (layout)[_i1]; 
        const u32 x = ((u32)(((s32)(((s16)(mem_r16(FRAME_AT(*frame, 24)) + item.x))))));
        const u32 preset = mem_r8(palettes + item.pair), offset = mem_r32(FRAME_AT(*frame, 32 + 4 * item.pair));
        const u32 icon = item.right ? preset + 1 - offset : preset + offset;
        mem_w32(FRAME_AT(*frame, 16), packet);
        packet = o2_metadata_quad(x, item.y, K_ICON_RECTS + 8 * icon, 1 + ((mask >> (item.pair + 1)) & 1), packet);
        mem_w32(mem_r32(K_DIALOG) + 8, packet);
     }
}

/* 800D4430 */
void o2_metadata_icons_full(void)
{
    
    GUEST_FRAME(frame, 72);
    const u32 dialog = mem_r32(K_DIALOG);
    o2_metadata_icons_at(&(frame), dialog + 132, dialog + 156, 9);
}

/* 800D48F8 */
void o2_metadata_icons_third(void)
{
    
    GUEST_FRAME(frame, 72);
    const u32 dialog = mem_r32(K_DIALOG);
    o2_metadata_icons_at(&(frame), dialog + 144, dialog + 168, 11);
}

/* 800D4394 */
void o2_metadata_labels_draw(void)
{
    
    GUEST_FRAME(frame, 24);
    if (mem_r16s(mem_r32(K_DIALOG) + 12) == 0) o2_metadata_labels_full();
    if (mem_r16s(mem_r32(K_DIALOG) + 12) == 1) o2_metadata_labels_first();
    if (mem_r16s(mem_r32(K_DIALOG) + 12) == 2) o2_metadata_labels_second();
    if (mem_r16s(mem_r32(K_DIALOG) + 12) == 3) o2_metadata_labels_third();
}

/* 800D4CA4 */
void o2_metadata_icons_draw(u32 inheritedOffset)
{
    
    GUEST_FRAME(frame, 24);
    if (mem_r16s(mem_r32(K_DIALOG) + 12) == 0) o2_metadata_icons_full();
    if (mem_r16s(mem_r32(K_DIALOG) + 12) == 1) o2_metadata_icon_pair(inheritedOffset);
    if (mem_r16s(mem_r32(K_DIALOG) + 12) == 3) o2_metadata_icons_third();
}
