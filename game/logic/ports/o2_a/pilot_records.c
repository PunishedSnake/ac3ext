/*
 * ports/o2_a/pilot_records.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/pilot_records.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/aces.h"
#include "logic/files_best.h"
#include "logic/menu_kit.h"
#include "logic/menu_words.h"
#include "logic/port.h"

#define K_DIALOG (0x80112DDCu)
#define K_MENU (0x80112DC4u)
#define K_LIST (0x80112DBCu)
#define K_PANEL (0x80112DC0u)

#define K_HELD (296)
#define K_PRESSED (300)
#define K_REPEAT (304)

static u32 scene(void)
{ return mem_r32(G_SCENE); }

static u32 list(void)
{ return mem_r32(K_LIST); }

static u32 mission(void)
{ return mem_r8(list() + mem_r8(list() + 0x3F)); }

static u32 panel(void)
{ return mem_r32(mem_r32(K_PANEL) + 0x5C); }

/* 800DC43C */
u32 o2_pilot_records(void)
{
    
    GUEST_FRAME(frame, 0x40);
    const u32 records = scene() + 0x95C;
    const u32 kind = o2_brief_kind(((s32)(mission())));
    
    void time(u32 format, s32 t) {
        o2_text_printf_zero(format, ((u32)(t / 1800)), ((u32)(t / 30 - 60 * (t / 1800))), ((u32)(100 * (t % 30) / 30)));
    }
    o2_text_font(4);
    o2_text_semi(2);
    o2_text_rgb(0x80, 0x80, 0x80);
    o2_text_at(0x1D, 0x41);
    o2_text_printf(scene() + 0x948, 0, 0, 0);
    o2_text_semi(-1);
    o2_text_font(8);
    const u32 difficulty = mem_r32(scene() + 0x394);
    const u32 table = difficulty == 0 ? 0x68u : difficulty == 1 ? 0xE0u : difficulty == 3 ? 0x1D0u : 0x158u;
    o2_text_at(0xEA, 0x98);
    time(0x800CC800u, mem_r16(records + table + 2 * mission()));
    o2_text_font(3);
    o2_text_semi(2);
    o2_text_at(0xB4, 0x6E);
    o2_text_printf(0x800CC80Cu, mem_r32(records + 0x6D4), 0, 0);
    o2_text_at(0xB4, 0x80);
    o2_text_printf(0x800CC80Cu, mem_r32(records + 0x6D8), 0, 0);
    o2_text_at(0xB4, 0x93);
    o2_text_printf(0x800CC810u, mem_r8(list() + 0x3D), 20, 0);
    o2_text_at(0xB4, 0xA7);
    o2_text_printf(0x800CC810u, mem_r8(list() + 0x3E), 13, 0);
    o2_text_at(0x91, 0xD7);
    o2_text_printf(mem_r32(0x8010A3BCu + 4 * mission()), 0, 0, 0);
    o2_text_at(0x5E, 0xFD);
    o2_text_printf(mem_r32(0x8010A4B0u + 4 * kind), 0, 0, 0);
    o2_text_semi(1);
    o2_text_at(0xFD, 0xFB);
    time(0x800CC818u, mem_r16(records + 0x248 + 2 * mission()));
    o2_text_at(0xAF, 0x11A);
    o2_text_printf(0x800CC80Cu, mem_r32(records + 0x4F0 + 4 * mission()), 0, 0);
    o2_text_at(0xAF, 0x12F);
    o2_text_printf(0x800CC80Cu, mem_r32(records + 0x5E0 + 4 * mission()), 0, 0);
    o2_text_font(8);
    o2_text_semi(2);
    o2_text_at(0x91, 0x167);
    const s32 total = AC3_CLAMP(mem_r32s(records + 0x6D0), 0, 0x66FF2FF);
    o2_text_printf_zero(0x800CC828u, ((u32)(total / 108000)), ((u32)(total / 1800 - 60 * (total / 108000))), ((u32)(total / 30 - 60 * (total / 1800))));
    mem_w8(panel() + 0x32, mem_r8(records + 0x3B0 + mission()));
    mem_w8(panel() + 0x33, level_shown(mem_r8(scene() + 0x394)));
    mem_w8(panel() + 0x35, mem_r8(records + 1));
    const s32 cursor = mem_r8(list() + 0x3F), last = ((s32)(mem_r8(list() + 0x3C))) - 1;
    o2_flag(0x31, (cursor < last ? 2u : 0u) | (cursor ? 1u : 0u));
    mem_w8(panel() + 0x34, 0);
    const u32 repeat = mem_r32(scene() + K_REPEAT);
    u32 step = 0;
    if (repeat & 8) {
        if (cursor < last) {
            mem_w8(list() + 0x3F, ((u32)(cursor + 1)));
            sound_play(0x3D);
            step = 1;
        }
    } else if (repeat & 4) {
        if (cursor) {
            mem_w8(list() + 0x3F, ((u32)(cursor - 1)));
            sound_play(0x3D);
            step = 2;
        }
    } else if ((mem_r32(scene() + K_PRESSED) & 0x20) && !(mem_r32(scene() + K_HELD) & 0x5F)) {
        files_best_away();
        o2_entry_enter(0, 1);
        mem_w8(mem_r32(K_DIALOG), 0);
        mem_w8(mem_r32(K_DIALOG) + 1, 0);
        heap_set(mem_r32(mem_r32(K_MENU) + 0x28));
        sound_play(0x3B);
        mem_w32(scene() + K_PRESSED, 0);
    }
    /* (the port's own: O leads on to the aces, aces_page.c) */
    if (g_settings_menu && kit_ready(true)) {
        kit_text_in(26, 72, 24, menu_word("O ACES"), KIT_WHITE);
        kit_button(24, 14, 76, 32, KIT_ORANGE);
        if ((mem_r32(scene() + K_PRESSED) & 0x10) && !(mem_r32(scene() + K_HELD) & 0x2F)) {
            files_best_away();
            mem_w8(mem_r32(K_DIALOG), K_ENGINE_PAGE + ENGINE_ACES);
            mem_w8(mem_r32(K_DIALOG) + 1, 0);
            heap_set(mem_r32(mem_r32(K_MENU) + 0x28));
            mem_w32(scene() + K_PRESSED, 0);
            step = 0;
        }
    }
    if (step) {
        mem_w8(panel() + 0x34, step);
        const u32 picture = o2_brief_kind(((s32)(mission())));
        mem_w32(FRAME_AT(frame, 0x10), 1);
        o2_upload_tim_positioned(mem_r32(mem_r32(mem_r32(K_MENU) + 0x1DC) + 4 * picture), 0x3C0, 0x100, 0x300, 1);
    }
    const u32 shown = mem_r8(scene() + 0x95D);
    mem_w8(panel() + 0x35, shown);
    return shown;
}
