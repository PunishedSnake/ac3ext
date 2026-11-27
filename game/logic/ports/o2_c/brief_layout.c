/*
 * ports/o2_c/brief_layout.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/brief_layout.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_BRIEF (0x80112DB0u)
#define K_MENU (0x80112DC4u)
#define K_PAGE_RECORDS (0x8010B400u)

#define K_PICTURES (0x1654)
#define K_TEXTURES (0x1674)
#define K_PICTURE_COUNT (0x1650)

#define K_VOICE_AVAILABLE (0x1698)
#define K_HAS_PICTURE (0xF38)

static void picture(u32 brief, u32 index, u32 x, u32 y, u32 w, u32 h, u32 u, u32 v, u32 textureW, u32 textureH)
{
    const u32 bounds = brief + K_PICTURES + 8 * index, uv = brief + K_TEXTURES + 8 * index;
    mem_w16(bounds, x); mem_w16(bounds + 2, y); mem_w16(bounds + 4, w); mem_w16(bounds + 6, h);
    mem_w16(uv, u); mem_w16(uv + 2, v); mem_w16(uv + 4, textureW); mem_w16(uv + 6, textureH);
}

static u32 pageRecord(u32 brief)
{
    return K_PAGE_RECORDS + 8 * ((u32)(mem_r16s(mem_r32(brief + 0x189C))));
}

/* 800F0244 */
u32 o2_brief_layout_init(u32 pageKind)
{
    
    GUEST_FRAME(frame, 32);
    const u32 menu = mem_r32(K_MENU), brief = mem_r32(K_BRIEF);
    mem_w32(menu + 0x114, 0);
    mem_w32(brief + K_HAS_PICTURE, 0);
    mem_w32(menu + 0x114, 0);
    mem_w32(brief + K_VOICE_AVAILABLE, 0);
    o2_unlock_by_id(mem_r16s(mem_r32(brief + 0x189C)));
    const s32 kind = ((s16)(pageKind));
    __auto_type voicePicture = [&] {
        mem_w32(brief + K_HAS_PICTURE, 1);
        mem_w32(brief + K_VOICE_AVAILABLE, 1);
        o2_brief_image_open(((u32)(kind)));
    };
    switch (kind) {
    case 0: case 1: case 2:
        mem_w32(brief + K_HAS_PICTURE, 1); mem_w32(brief + K_VOICE_AVAILABLE, 1);
        mem_w32(brief + K_PICTURE_COUNT, kind == 2 ? 2 : 1);
        picture(brief, 0, kind == 2 ? 70 : 120, 93, 80, 160, 0, 0, 80, 80);
        if (kind == 2) picture(brief, 1, 170, 93, 80, 160, 80, 0, 80, 80);
        o2_brief_image_open(((u32)(kind)));
        return sound_play(kind == 0 ? 106 : 103);
    case 3: {
        mem_w32(brief + K_PICTURE_COUNT, 2);
        picture(brief, 0, 74, 99, 48, 96, 0, 0, 48, 48);
        picture(brief, 1, 150, 99, 96, 128, 48, 0, 96, 64);
        const u32 mode = mem_r8(pageRecord(brief) + 7);
        if (mode == 2) voicePicture();
        else if (mode == 1) mem_w32(mem_r32(K_MENU) + 0x114, 0x4000);
        const u32 currentMenu = mem_r32(K_MENU);
        radio_face(5, mem_r32(currentMenu + 0xB0), mem_r32(currentMenu + 0xB4));
        return 0;
    }
    case 4:
        mem_w32(brief + K_PICTURE_COUNT, 1);
        picture(brief, 0, 96, 70, 128, 192, 0, 0, 128, 96);
        if (mem_r8(pageRecord(brief) + 7) == 2) { voicePicture(); return 0; }
        mem_w32(mem_r32(K_MENU) + 0x114, 0x4000);
        return 0x4000;
    case 5:
        mem_w32(brief + K_PICTURE_COUNT, 3);
        picture(brief, 0, 52, 93, 48, 96, 0, 0, 48, 48);
        picture(brief, 1, 221, 93, 48, 96, 112, 0, 48, 48);
        picture(brief, 2, 128, 115, 64, 128, 48, 0, 64, 64);
        voicePicture(); return 0;
    case 6:
        mem_w32(brief + K_PICTURE_COUNT, 1);
        picture(brief, 0, 120, 87, 80, 160, 0, 0, 80, 80);
        voicePicture(); return 0;
    case 7: case 11:
        mem_w32(brief + K_VOICE_AVAILABLE, 1); return 1;
    case 8: return 0x800F0718u;
    case 9:
        mem_w32(brief + K_PICTURE_COUNT, 1);
        picture(brief, 0, 96, 100, 128, 192, 0, 0, 128, 96);
        mem_w32(mem_r32(K_MENU) + 0x114, 0x4000); return 0x4000;
    case 10: {
        mem_w32(mem_r32(K_MENU) + 0x11C, 1);
        u32 scene = mem_r32(G_SCENE);
        mem_w8(scene + 0x95E, mem_r8(scene + 0x95E) + 1u);
        mem_w16(mem_r32(G_SCENE) + 0x954, 2); return 2;
    }
    default: return 0x800D0000u;
    }
}

/* 800F1B8C */
u32 o2_brief_page_start(void)
{
    
    GUEST_FRAME(frame, 32);
    o2_brief_lines();
    o2_brief_layout_init(mem_r8(pageRecord(mem_r32(K_BRIEF)) + 6));
    const u32 brief = mem_r32(K_BRIEF), menu = mem_r32(K_MENU);
    mem_w32(menu + 0x12C, ((u32)(mem_r16s(pageRecord(brief) + 2))));
    mem_w32(brief + 0x10, 0);
    radio_face(mem_r8(pageRecord(brief) + 4), mem_r32(menu + 0xB0), mem_r32(menu + 0xB4));
    if (o2_brief_voice_request()) {
        mem_w16(mem_r32(K_MENU) + 0x86, 10);
        mem_w32(mem_r32(K_BRIEF) + 0xF44, 180);
    } else mem_w16(mem_r32(K_MENU) + 0x86, 11);
    mem_w32(mem_r32(K_MENU) + 0x128, 0);
    return 1;
}
