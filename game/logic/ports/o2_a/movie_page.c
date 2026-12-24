/*
 * ports/o2_a/movie_page.c - the Movie Player of the options' EXTRA.
 *
 * The game has EXTRA nearly whole and no way to it: a second row of the
 * options' page with a music player, a model display and a movie player
 * (dialog_choices.c opens it). The first two are finished. The third has its
 * page, a list's four frames with their arrows, the box for a picture beside
 * it, the numbers of the movies it was to have (8010A3A8h) and all it takes to
 * play one and come back; but no titles, and O plays the first, whatever is
 * chosen. Here is the rest: the list. The AppenDisc that came with the
 * soundtrack has a player like it for the two game discs, and the titles are
 * the ones it gives them.
 *
 * The AppenDisc has a film of its own, nine minutes about the X-49. When the
 * image builder had that disc, it is one more stream here (number 487, which
 * the game does not have), and the last in the list (gmv.c plays it).
 *
 * A pilot finds a movie here once the mission it belongs to is done; the
 * Mission Simulator has them all.
 */
#include "logic/menu_kit.h"
#include "logic/menu_words.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define K_DIALOG 0x80112DDCu
#define K_MENU   0x80112DC4u
#define PAD_UP     0x01u
#define PAD_DOWN   0x02u
#define PAD_OK     0x10u
#define PAD_BACK   0x20u
#define K_MOVIES   0x800BCD94u          /* -> the table of movies: a stream, ... in 8 bytes each (gmv.c) */
#define DONE       3340u                /* scene: a byte per mission, not 0: this pilot has done it */

/* movie: scene + 936, a number of the game's table of movies (gmv.c); the
 * missions after which a pilot has seen it, 0: none more */
static const struct { u8 movie, after[3]; const char *title; } k_movie[] = {
    { 1,  { 0 },          "MOVIE OPENING" },
    { 2,  { 1 },          "MOVIE WORLD TOPICS" },
    { 4,  { 9 },          "MOVIE UPEO JET" },
    { 6,  { 13 },         "MOVIE NANOBYTES" },
    { 7,  { 14, 15 },     "MOVIE MEMORIES 1" },
    { 8,  { 16 },         "MOVIE REUNION" },
    { 9,  { 18 },         "MOVIE NIGHT SKY" },
    { 10, { 24 },         "MOVIE UPEO JET 2" },
    { 11, { 31, 46, 51 }, "MOVIE MEGAFLOAT" },
    { 12, { 33 },         "MOVIE MEMORIES 2" },
    { 16, { 37 },         "MOVIE MEMORIES 3" },
    { 18, { 44 },         "MOVIE OPPOSING VIEWS" },
    { 19, { 45 },         "MOVIE IDEAL AND REALITY" },
    { 21, { 48 },         "MOVIE SIMON" },
    { 23, { 53 },         "MOVIE SURVIVOR" },
    { 25, { 34, 54 },     "MOVIE RENDEZVOUS" },
    { 27, { 37, 57 },     "MOVIE LABORATORY" },
    { 28, { 39, 58 },     "MOVIE NOT FOUND" },
    { 30, { 18, 34, 39 }, "MOVIE STAFF" },
    { MOVIE_X49, { 0 },   "MOVIE X-49" },
};
enum { MOVIES = AC3_COUNT(k_movie), SHOWN = 4 };
/* those there are: the streams' index says how many it has, right ahead of them */
static u32 movies(void) { return mem_r32(kcd_entry(0x800u) - 4u) > (STREAM_X49 & 0x7FFu) ? MOVIES : MOVIES - 1; }
static u32 s_at, s_first;

/* The box's pictures: THUMBS.BIN beside the game (tools/ac3lib/
 * movie_pictures.py), read when the page opens; the one chosen goes to a part
 * of the texture memory that the options have no use for. What was there is
 * put back when the page is left. Without the file the box stays empty. */
enum { PIC_W = 56, PIC_H = 84, PIC_BYTES = 2 * PIC_W * PIC_H, PIC_X = 576, PIC_Y = 256, MOST = 40 };
#define PIC_MAGIC 0x54334341u           /* "AC3T" */
FILE *storage_open(const char *name);
static u32 *s_pictures;                 /* the file as it is */
static u32 s_shown;                     /* the movie whose picture is there, 0: none */
static u8 *s_under;
static bool s_open;

static void pictures_place(bool out, void *at)
{
    GUEST_FRAME(f, 0x20);
    const u32 rect = FRAME_AT(f, 0x10), buf = mem_alloc(PIC_BYTES);
    mem_w16(rect, PIC_X); mem_w16(rect + 2, PIC_Y); mem_w16(rect + 4, PIC_W); mem_w16(rect + 6, PIC_H);
    const u16 *const from = at;
    u16 *const to = at;
    if (out) {
        psx_store_image(rect, buf);
        for (u32 k = 0; k < PIC_W * PIC_H; ++k) to[k] = (u16)mem_r16(buf + 2 * k);
    } else {
        for (u32 k = 0; k < PIC_W * PIC_H; ++k) mem_w16(buf + 2 * k, from[k]);
        psx_load_image(rect, buf);
    }
    heap_set(buf);
}
static void pictures_open(void)
{
    s_open = true;
    s_shown = 0;
    FILE *const f = storage_open("THUMBS.BIN");
    if (!f) return;
    u32 head[2] = { 0, 0 };
    const bool ok = fread(head, 4, 2, f) == 2 && head[0] == PIC_MAGIC && head[1] && head[1] <= MOST;
    const size_t size = 8 + head[1] * (4u + PIC_BYTES);
    s_pictures = ok ? malloc(size) : NULL;
    s_under = s_pictures ? malloc(PIC_BYTES) : NULL;
    if (s_under) { memcpy(s_pictures, head, 8); if (fread(s_pictures + 2, 1, size - 8, f) != size - 8) s_pictures[1] = 0; pictures_place(true, s_under); }
    else { free(s_pictures); s_pictures = NULL; }
    fclose(f);
}
static void pictures_close(void)
{
    if (s_pictures) { if (s_shown) pictures_place(false, s_under); free(s_pictures); free(s_under); }
    s_pictures = NULL; s_under = NULL; s_open = false; s_shown = 0;
}
static bool picture_of(u32 movie)
{
    if (!s_pictures) return false;
    if (s_shown == movie) return true;
    for (u32 k = 0; k < s_pictures[1]; ++k)
        if (s_pictures[2 + k] == movie) {
            pictures_place(false, (u8 *)(s_pictures + 2 + s_pictures[1]) + k * PIC_BYTES);
            s_shown = movie;
            return true;
        }
    return false;
}

static bool seen(u32 k)
{
    const u32 scene = mem_r32(G_SCENE);
    if (mem_r32(scene + 0x96C) & 0x10u) return true;                /* (the simulator) */
    if (!k_movie[k].after[0]) return true;
    for (u32 n = 0; n < 3; ++n) if (k_movie[k].after[n] && mem_r8(scene + DONE + k_movie[k].after[n])) return true;
    return false;
}

/* a piece of film for the box beside the list, 56 x 84 at 241, 253 */
void o2x_box_film(void)
{
    enum { X = 251, Y = 263, W = 36, H = 64, HOLES = 7 };
    for (s32 k = 0; k < HOLES; ++k) {
        kit_box(X + 2, Y + 3 + 9 * k, 3, 4, KIT_WHITE);
        kit_box(X + W - 5, Y + 3 + 9 * k, 3, 4, KIT_WHITE);
    }
    kit_box(X + 8, Y + 4, W - 16, 26, KIT_WHITE);
    kit_box(X + 8, Y + 34, W - 16, 26, KIT_WHITE);
    kit_box(X, Y, W, H, KIT_BLACK);
}

void o2x_movie_page(void)
{
    const u32 d = mem_r32(K_DIALOG), scene = mem_r32(G_SCENE);
    if (!s_open) { pictures_open(); o2_group_set(0, 1); }           /* (the bar at the foot; after a movie it is not there) */
    const u32 repeat = mem_r32(scene + 304), pressed = mem_r32(scene + 300), held = mem_r32(scene + 296);
    const u32 all = movies();
    if (s_at >= all) s_at = 0;
    if (repeat & PAD_DOWN) { s_at = (s_at + 1) % all; sound_play(61); }
    if (repeat & PAD_UP) { s_at = (s_at + all - 1) % all; sound_play(61); }
    if (s_at < s_first) s_first = s_at;
    if (s_at >= s_first + SHOWN) s_first = s_at - SHOWN + 1;
    if ((pressed & PAD_OK) && !(held & 0x2F)) {
        if (seen(s_at)) {
            sound_play(60);
            pictures_close();
            mem_w32(mem_r32(K_MENU) + 284, 1);
            mem_w8(scene + 2399, 1);
            mem_w8(scene + 936, k_movie[s_at].movie);
            if (k_movie[s_at].movie == MOVIE_X49) mem_w16(mem_r32(K_MOVIES) + 8 * MOVIE_X49, STREAM_X49);
        } else sound_play(59);
    }
    if ((pressed & PAD_BACK) && !(held & 0x5F)) {                   /* (as the original does) */
        sound_play(59);
        pictures_close();
        o2_entry_enter(0, 1);
        mem_w8(d, 0); mem_w8(d + 1, 0);
        mem_w8(d + 4, 6); mem_w8(d + 5, 3);                         /* (to EXTRA: after a movie the dialog is a new one) */
        const u32 menu = mem_r32(K_MENU);
        mem_w16(menu + 132, 0); mem_w16(menu + 134, 0);
        mem_w8(scene + 2399, 0);
        heap_set(mem_r32(mem_r32(K_MENU) + 40));
        mem_w32(scene + 300, 0);
    }
    mem_w32(mem_r32(G_WORLD) + 4, 0);

    /* the page's own flags: the arrows held, the row chosen, each row's frame */
    enum { ARROWS = 51, CHOSEN, FRAMES };
    o2_flag(ARROWS, (held & PAD_UP) ? 1 : (held & PAD_DOWN) ? 2 : 0);
    o2_flag(CHOSEN, s_at - s_first);
    for (u32 k = 0; k < SHOWN; ++k) o2_flag(FRAMES + k, 1);
    if (!kit_ready(false)) return;
    for (u32 k = 0; k < SHOWN && s_first + k < all; ++k) {
        enum { TOP = 230, STEP = 43 };
        const u32 which = s_first + k;
        char number[4];
        snprintf(number, sizeof number, "%u", (unsigned)which + 1);
        const s32 middle = TOP + STEP * (s32)k;
        const s32 wide = AC3_MIN(10, kit_face_width(FACE_HEAD, number));
        kit_face(FACE_HEAD, 34 - wide / 2, middle, 10, number, KIT_BLACK);
        kit_say(57, middle, 146, seen(which) ? menu_say(k_movie[which].title) : "- - -", KIT_BLACK);
    }
    if (seen(s_at) && s_open && picture_of(k_movie[s_at].movie)) kit_picture(PIC_X, PIC_Y, PIC_W, PIC_H, 241, 253);
    else o2x_box_film();
}
