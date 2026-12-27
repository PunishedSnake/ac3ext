/*
 * ports/o2_a/aces_page.c - ACES, behind RECORDS (O there): who there is, what
 * he flies and in which colours, where he is met, what brings him, and whether
 * he has been shot down (logic/aces.c).
 *
 * The aircraft turns: it is drawn from the player's own model and palette by
 * the processor (logic/plane_picture.c) and goes to a part of the texture
 * memory that the options have no use for, as the movies' pictures do. What was
 * there is put back when the page is left.
 */
#include "logic/aces.h"
#include "logic/menu_kit.h"
#include "logic/menu_words.h"
#include "logic/mission_names.h"
#include "logic/plane_picture.h"
#include "logic/skins.h"

#include <stdlib.h>

#define K_DIALOG 0x80112DDCu
enum { PAD_UP = 1, PAD_DOWN = 2, PAD_LEFT = 4, PAD_RIGHT = 8, PAD_OK = 0x10, PAD_BACK = 0x20 };
enum { PIC_X = 576, PIC_Y = 256, PIC_W = 96, PIC_H = 128, ROW = 64 };
enum { LEFT = 24, WIDE = 222 };

static u32 s_at;
static bool s_there;                                /* the picture's aircraft could be read */
static u32 s_since;
static u16 *s_picture, *s_under;

/* (the texture memory has 64 texels in a row for it: what is wider lies below) */
static void pictures(bool out, u16 *at)
{
    GUEST_FRAME(f, 0x20);
    const u32 rect = FRAME_AT(f, 0x10), buf = mem_alloc(2 * ROW * PIC_H);
    u16 *const guest = (u16 *)(void *)mem_ptr(buf, 2 * ROW * PIC_H);
    for (u32 part = 0; part < PIC_W; part += ROW) {
        const u32 w = AC3_MIN((u32)ROW, PIC_W - part);
        mem_w16(rect, PIC_X); mem_w16(rect + 2, PIC_Y + part / ROW * PIC_H); mem_w16(rect + 4, w); mem_w16(rect + 6, PIC_H);
        if (out) psx_store_image(rect, buf);
        for (u32 y = 0; y < PIC_H; ++y) {
            if (out) memcpy(at + PIC_W * y + part, guest + w * y, 2 * w); else memcpy(guest + w * y, at + PIC_W * y + part, 2 * w);
        }
        if (!out) psx_load_image(rect, buf);
    }
    heap_set(buf);
}
static void chosen(void) { s_there = plane_picture_open(ace(s_at)->plane, &ace(s_at)->paint); s_since = 0; }

/* a text over several lines; how many */
static u32 lines(s32 x, s32 y, s32 w, const char *text, u32 rgb)
{
    u32 n = 0;
    while (*text) {
        char line[64];
        u32 fits = 0;
        for (u32 k = 1; k < sizeof line; ++k) {
            if (text[k] && text[k] != ' ') continue;
            memcpy(line, text, k); line[k] = 0;
            if (kit_width(line) > w && fits) break;
            fits = k;
            if (!text[k]) break;
        }
        memcpy(line, text, fits); line[fits] = 0;
        kit_text(x, y + 18 * (s32)n++, line, rgb);
        text += fits;
        while (*text == ' ') ++text;
    }
    return n;
}

void o2x_aces_page(bool opened)
{
    const u32 d = mem_r32(K_DIALOG), scene = mem_r32(G_SCENE), all = aces();
    if (opened) {
        sound_play(90);
        s_picture = malloc(2 * PIC_W * PIC_H); s_under = malloc(2 * PIC_W * PIC_H);
        if (s_under) pictures(true, s_under);
        chosen();
        o2_group_set(0, 1); o2_group_set(2, 0);     /* (the backdrop alone) */
        settings_commit();                          /* (who has been shot down since, for good) */
    }
    const u32 repeat = mem_r32(scene + 304), pressed = mem_r32(scene + 300), held = mem_r32(scene + 296);
    const u32 was = s_at;
    if (repeat & PAD_DOWN) s_at = (s_at + 1) % all;
    if (repeat & PAD_UP) s_at = (s_at + all - 1) % all;
    if (repeat & PAD_RIGHT) s_at = (s_at + 10) % all;
    if (repeat & PAD_LEFT) s_at = (s_at + all - 10) % all;
    if (s_at != was) { sound_play(61); chosen(); }
    if ((pressed & PAD_BACK) && !(held & 0x5F)) {
        plane_picture_close();
        if (s_under) pictures(false, s_under);
        free(s_picture); free(s_under); s_picture = s_under = NULL;
        o2_entry_enter(0, 1);
        mem_w8(d, 0); mem_w8(d + 1, 0);
        sound_play(59);
        mem_w32(scene + 300, 0);
        return;
    }
    ++s_since;
    if (s_there && s_picture && s_since % 2 == 1) {
        plane_picture(s_picture, PIC_W, PIC_H, 2.6f + (float)s_since * 0.012f, 0.5f, 2);
        pictures(false, s_picture);
    }

    if (!kit_ready(true)) return;
    const Ace *const a = ace(s_at);
    char text[96];
    u32 down = 0;
    for (u32 k = 0; k < all; ++k) down += ace_beaten(k);
    /* the aircraft */
    if (s_there && s_picture) for (s32 x = 0; x < PIC_W; x += ROW)
        kit_picture(PIC_X, (u32)(PIC_Y + x / ROW * PIC_H), (u32)AC3_MIN(ROW, PIC_W - x), PIC_H, LEFT + 5 + x, 90);
    kit_box(LEFT + 1, 88, PIC_W + 8, PIC_H + 4, 0x40484Cu);
    kit_frame(LEFT, 86, PIC_W + 10, PIC_H + 8, KIT_BLACK);
    /* who, what, where */
    enum { RIGHT = LEFT + PIC_W + 18, ROOM = 104 };
    void line(s32 y, const char *is, u32 rgb) { if (kit_width(is) <= ROOM) kit_text(RIGHT, y, is, rgb); else kit_text_run(RIGHT, ROOM, y, is, rgb, s_since); }
    kit_text(RIGHT, 90, a->name, KIT_ORANGE);
    line(110, ace_plane_name(a), KIT_WHITE);
    if (a->game) { snprintf(text, sizeof text, "ACE COMBAT %s", a->game); line(130, text, KIT_WHITE); }
    snprintf(text, sizeof text, "%s", mission_title(a->mission));
    line(158, text, KIT_WHITE);
    line(176, k_missions[a->mission].place ? k_missions[a->mission].place : "", 0xA8A8A8u);
    line(204, menu_word(ace_beaten(s_at) ? "SHOT DOWN" : "STILL FLYING"), ace_beaten(s_at) ? KIT_ORANGE : KIT_WHITE);
    kit_box(RIGHT - 6, 86, WIDE - PIC_W - 12, PIC_H + 8, KIT_BLACK);
    /* what brings him */
    ace_condition(a, text, sizeof text);
    lines(LEFT + 8, 238, WIDE - 16, text, KIT_WHITE);
    const Ace *const first = a->game ? ace_before(a) : NULL;
    if (first) snprintf(text, sizeof text, "%s %s %s", menu_word("ON HARD OR VERY HARD, ONCE"), first->name, menu_word("HAS BEEN SHOT DOWN"));
    else snprintf(text, sizeof text, "%s", menu_word("ON NORMAL, HARD OR VERY HARD"));
    if (skin(SKIN_FIRST + (s32)s_at)) snprintf(text, sizeof text, "%s", menu_word("HIS AIRCRAFT IS IN YOUR HANGAR"));
    lines(LEFT + 8, 292, WIDE - 16, text, 0xA8A8A8u);
    kit_box(LEFT, 226, WIDE, 116, KIT_BLACK);
    snprintf(text, sizeof text, "%u / %u", (unsigned)s_at + 1, (unsigned)all);
    kit_text(LEFT + 8, 352, text, KIT_BLACK);
    snprintf(text, sizeof text, "%s: %u", menu_word("SHOT DOWN"), (unsigned)down);
    kit_text(LEFT + WIDE - 8 - kit_width(text), 352, text, KIT_BLACK);
    kit_page(menu_say(a->game ? "GUESTS" : "ACES"), menu_word("RECORDS"), (s32)(held & 3u));
}
