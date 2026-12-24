/*
 * ports/o2_a/route_page.c - the ROUTE MAP of the options, and the two buttons
 * that lead there and to EXTRA.
 *
 * All 52 missions and the five endings as one chart, a lane for each path. The
 * D-pad goes from mission to mission along the chart's own lines, up and down
 * where a path forks. What a pilot has done is in the colour of its path, what
 * comes next blinks, and the rest is dark: its number, but no title and
 * nothing of how to get there. The Mission Simulator shows all of it. A small
 * picture of the whole chart is in the black column.
 *
 * The missions done are the game's own record (a byte each at scene + 3340).
 * The chart is the one the story has; the numbers in the circles are those the
 * missions have in the game's texts, which leave out the two that no path
 * leads to (mission_names.c).
 */
#include "logic/menu_kit.h"
#include "logic/menu_words.h"
#include "logic/mission_names.h"

#define K_DIALOG 0x80112DDCu
#define PAD_UP     0x01u
#define PAD_DOWN   0x02u
#define PAD_LEFT   0x04u
#define PAD_RIGHT  0x08u
#define PAD_OK     0x10u
#define PAD_BACK   0x20u
#define DONE       3340u

enum { ENDING = 60 };                   /* and up: the endings 1 to 5 */
enum { UPEO, GR, NEUCOM, OURO, COLOURS };
static const u32 k_colour[COLOURS] = { 0x4890F0, 0xE04838, 0x30B890, 0xA070E0 };

typedef struct { u8 mission, shown, column, lane, path; const char *how; } Node;
static const Node k_node[] = {
    { 1, 1, 0, 3, UPEO, 0 }, { 2, 2, 1, 3, UPEO, 0 }, { 3, 3, 2, 3, UPEO, 0 }, { 4, 4, 3, 3, UPEO, 0 }, { 5, 5, 4, 3, UPEO, 0 }, { 6, 6, 5, 3, UPEO, 0 },
    { 7, 7, 6, 3, UPEO, 0 }, { 8, 8, 6, 4, UPEO, "HOW NTGT" }, { 9, 9, 7, 3, UPEO, 0 }, { 10, 10, 8, 3, UPEO, 0 }, { 11, 11, 9, 3, UPEO, 0 }, { 12, 12, 10, 3, UPEO, 0 },
    { 13, 13, 11, 3, UPEO, 0 }, { 14, 14, 12, 3, UPEO, 0 }, { 15, 15, 13, 3, UPEO, 0 }, { 16, 16, 14, 3, UPEO, 0 }, { 17, 17, 15, 3, UPEO, 0 }, { 18, 18, 16, 3, UPEO, 0 },
    { ENDING, 1, 17, 3, UPEO, 0 },
    { 20, 19, 3, 2, GR, "HOW DEFECT 3" }, { 21, 20, 4, 2, GR, 0 }, { 22, 21, 5, 2, GR, 0 }, { 23, 22, 5, 1, GR, "HOW SPEEDBOAT" }, { 24, 23, 6, 2, GR, 0 }, { 25, 24, 7, 2, GR, 0 },
    { 26, 25, 8, 1, GR, "HOW WINGMAN" }, { 27, 26, 8, 2, GR, 0 }, { 28, 27, 9, 1, GR, 0 }, { 29, 28, 10, 2, GR, 0 }, { 30, 29, 11, 2, GR, "HOW STAY" }, { 31, 30, 12, 2, GR, 0 },
    { 32, 31, 13, 1, GR, "HOW DAMAGE" }, { 33, 32, 14, 2, GR, 0 }, { 34, 33, 15, 2, GR, 0 }, { ENDING + 1, 2, 16, 2, GR, 0 },
    { 35, 34, 12, 0, OURO, "HOW HELICOPTER" }, { 36, 35, 13, 0, OURO, 0 }, { 37, 36, 14, 0, OURO, 0 }, { 38, 37, 15, 0, OURO, 0 }, { 39, 38, 16, 0, OURO, 0 }, { ENDING + 2, 3, 17, 0, OURO, 0 },
    { 40, 39, 8, 5, NEUCOM, "HOW DISOBEY" }, { 41, 40, 9, 5, NEUCOM, "HOW FOLLOW" }, { 42, 41, 9, 4, NEUCOM, 0 }, { 43, 42, 10, 5, NEUCOM, 0 }, { 44, 43, 11, 5, NEUCOM, 0 },
    { 50, 48, 12, 5, NEUCOM, "HOW STAY" }, { 51, 49, 13, 4, NEUCOM, "HOW DAMAGE" }, { 52, 50, 14, 5, NEUCOM, 0 }, { 55, 51, 15, 5, NEUCOM, 0 }, { 53, 52, 16, 5, NEUCOM, 0 },
    { ENDING + 4, 5, 17, 5, NEUCOM, 0 },
    { 45, 44, 12, 6, OURO, "HOW DEFECT 43" }, { 46, 45, 13, 6, OURO, 0 }, { 47, 46, 14, 6, OURO, 0 }, { 48, 47, 15, 6, OURO, 0 }, { ENDING + 3, 4, 16, 6, OURO, 0 },
};
/* from, to: the first way on from a mission is the one the right button takes */
static const u8 k_way[][2] = {
    { 1, 2 }, { 2, 3 }, { 3, 4 }, { 3, 20 }, { 4, 5 }, { 5, 6 }, { 6, 7 }, { 6, 8 }, { 7, 9 }, { 7, 8 }, { 8, 9 }, { 9, 10 }, { 9, 40 }, { 10, 11 }, { 11, 12 }, { 12, 13 },
    { 13, 14 }, { 14, 15 }, { 15, 16 }, { 16, 17 }, { 17, 18 }, { 18, ENDING },
    { 20, 21 }, { 21, 22 }, { 21, 23 }, { 22, 24 }, { 23, 24 }, { 24, 25 }, { 25, 27 }, { 25, 26 }, { 26, 28 }, { 27, 29 }, { 28, 29 }, { 29, 30 }, { 29, 35 }, { 30, 31 }, { 30, 35 },
    { 31, 33 }, { 31, 32 }, { 32, 33 }, { 33, 34 }, { 34, ENDING + 1 },
    { 35, 36 }, { 36, 37 }, { 37, 38 }, { 38, 39 }, { 39, ENDING + 2 },
    { 40, 41 }, { 40, 42 }, { 41, 43 }, { 42, 44 }, { 43, 44 }, { 44, 50 }, { 44, 45 }, { 50, 52 }, { 50, 51 }, { 51, 52 }, { 52, 55 }, { 55, 53 }, { 53, ENDING + 4 },
    { 45, 46 }, { 46, 47 }, { 47, 48 }, { 48, ENDING + 3 },
};
enum { NODES = AC3_COUNT(k_node), WAYS = AC3_COUNT(k_way), COLUMNS = 18, LANES = 7 };

static u32 s_at;                        /* the node chosen */
static s32 s_left;                      /* how far the chart is scrolled */

static u32 node_of(u32 mission)
{
    for (u32 k = 0; k < NODES; ++k) if (k_node[k].mission == mission) return k;
    return 0;
}
static bool simulator(void) { return mem_r32(mem_r32(G_SCENE) + 0x96C) & 0x10u; }
/* an ending is seen when the mission before it is done */
static bool done(u32 k)
{
    static const u8 k_last[5] = { 18, 34, 39, 48, 53 };
    const u32 m = k_node[k].mission;
    return mem_r8(mem_r32(G_SCENE) + DONE + (m >= ENDING ? k_last[m - ENDING] : m)) != 0;
}
static bool next_up(u32 k) { return !simulator() && (u32)mem_r16s(mem_r32(G_SCENE) + SC_MISSION) == k_node[k].mission; }
static bool known(u32 k) { return simulator() || done(k) || next_up(k); }

/* the nearest node that way: along the lines first, then whatever is there */
static u32 step(u32 from, u32 pad)
{
    const Node *const a = &k_node[from];
    if (pad & (PAD_LEFT | PAD_RIGHT)) {
        u32 best = from;
        for (u32 w = 0; w < WAYS; ++w) {
            const u32 here = k_way[w][(pad & PAD_LEFT) ? 1 : 0], there = k_way[w][(pad & PAD_LEFT) ? 0 : 1];
            if (here != a->mission) continue;
            const u32 k = node_of(there);
            if (best == from || (k_node[k].lane == a->lane && k_node[best].lane != a->lane)) best = k;
        }
        return best;
    }
    u32 best = from;
    s32 least = 1 << 20;
    for (u32 k = 0; k < NODES; ++k) {
        const s32 down = (s32)k_node[k].lane - a->lane, across = (s32)k_node[k].column - a->column;
        if ((pad & PAD_DOWN) ? down <= 0 : down >= 0) continue;
        const s32 far = (down < 0 ? -down : down) * 2 + (across < 0 ? -across : across) * 3;
        if (far < least) { least = far; best = k; }
    }
    return best;
}

enum { PITCH_X = 45, PITCH_Y = 38, NODE_W = 36, NODE_H = 30, LEFT = 10, TOP = 84, RIGHT = 263 };
static s32 node_x(u32 k) { return LEFT + PITCH_X * k_node[k].column - s_left; }
static s32 node_y(u32 k) { return TOP + PITCH_Y * k_node[k].lane; }

static void bar(s32 x, s32 y, s32 w, s32 h, u32 rgb)               /* (in the chart's window only) */
{
    if (x < 0) { w += x; x = 0; }
    if (x + w > RIGHT) w = RIGHT - x;
    kit_box(x, y, w, h, rgb);
}
static void way(u32 a, u32 b, u32 rgb)
{
    const s32 x0 = node_x(a) + NODE_W, y0 = node_y(a) + NODE_H / 2 - 1, x1 = node_x(b), y1 = node_y(b) + NODE_H / 2 - 1;
    if (k_node[a].column == k_node[b].column) {                     /* (7 to 8, right below it) */
        bar(node_x(a) + NODE_W / 2, node_y(a) + NODE_H, 2, node_y(b) - node_y(a) - NODE_H, rgb);
        return;
    }
    const s32 middle = x0 + (PITCH_X - NODE_W) / 2 - 1;
    if (y0 == y1) { bar(x0, y0, x1 - x0, 2, rgb); return; }
    /* it leaves a lane at once and goes on in the other one, unless that is in the way there */
    bool there = true;
    for (u32 k = 0; k < NODES; ++k) if (k_node[k].lane == k_node[b].lane && k_node[k].column > k_node[a].column && k_node[k].column < k_node[b].column) there = false;
    const s32 turn = there ? middle : x1 - (PITCH_X - NODE_W) / 2 - 1;
    bar(x0, y0, turn - x0 + 2, 2, rgb);
    bar(turn, AC3_MIN(y0, y1), 2, (y0 < y1 ? y1 - y0 : y0 - y1) + 2, rgb);
    bar(turn, y1, x1 - turn, 2, rgb);
}

/* true: the page is left */
bool o2x_route_page(bool opened)
{
    const u32 scene = mem_r32(G_SCENE);
    if (opened) {
        s_at = 0;
        for (u32 k = 0; k < NODES; ++k) if (next_up(k)) s_at = k;
        s_left = AC3_MAX(0, PITCH_X * k_node[s_at].column - 100);
        o2_group_set(0, 1); o2_group_set(2, 0);
        sound_play(90);
    }
    const u32 repeat = mem_r32(scene + 304), pressed = mem_r32(scene + 300), held = mem_r32(scene + 296);
    if (repeat & 15u) {
        const u32 to = step(s_at, repeat & 15u);
        if (to != s_at) { s_at = to; sound_play(61); }
    }
    if ((pressed & PAD_BACK) && !(held & 0x5F)) return true;

    const s32 most = LEFT + PITCH_X * COLUMNS - RIGHT + 4, want = AC3_MAX(0, AC3_MIN(most, PITCH_X * k_node[s_at].column - 104));
    const s32 off = want - s_left;
    s_left += off > 0 ? (off + 5) / 6 : (off - 5) / 6;
    if (!kit_ready(true)) return false;

    /* the black column over whatever of the chart is past the edge, and on it the whole of it, small */
    enum { SMALL_X = 265, SMALL_Y = 190, DOT_X = 3, DOT_Y = 8 };
    const bool lit = mem_r32(scene + 32) & 16u;
    kit_frame(SMALL_X + s_left * DOT_X / PITCH_X, SMALL_Y - 5, (RIGHT - LEFT) * DOT_X / PITCH_X, LANES * DOT_Y + 6, KIT_GREY);
    for (u32 k = 0; k < NODES; ++k)
        kit_box(SMALL_X + DOT_X * k_node[k].column, SMALL_Y + DOT_Y * k_node[k].lane, 2, 4,
                k == s_at ? KIT_ORANGE : done(k) || (next_up(k) && lit) ? k_colour[k_node[k].path] : 0x484848u);
    kit_box(RIGHT, 76, 320 - RIGHT, 318, KIT_BLACK);

    /* where it is and how to get there, under the chart */
    const Node *const n = &k_node[s_at];
    const char *const how = n->how && known(s_at) ? menu_say(n->how) : "";
    if (*how) kit_say(12, 368, 246, how, KIT_BLACK);
    if (n->mission < ENDING && known(s_at)) kit_text(12, 344, k_missions[n->mission].place, KIT_BLACK);

    for (u32 k = 0; k < NODES; ++k) {
        const s32 x = node_x(k), y = node_y(k);
        if (x > RIGHT || x + NODE_W < 0) continue;
        const bool end = k_node[k].mission >= ENDING, on = k == s_at, have = done(k), now = next_up(k) && lit;
        char text[8];
        if (end) snprintf(text, sizeof text, "END %u", (unsigned)k_node[k].shown);
        else snprintf(text, sizeof text, "%02u", (unsigned)k_node[k].shown);
        const u32 letters = on ? KIT_ORANGE : have || simulator() ? KIT_WHITE : 0x686868u;
        const u32 ring = on ? KIT_ORANGE : have || now ? k_colour[k_node[k].path] : simulator() ? KIT_GREY : 0x404040u;
        kit_text_in(x + 4, NODE_W - 7, y + 8, text, letters);
        kit_button(x, y, NODE_W, NODE_H, ring);
    }
    for (u32 w = 0; w < WAYS; ++w) {
        const u32 a = node_of(k_way[w][0]), b = node_of(k_way[w][1]);
        if (done(a) && done(b)) way(a, b, k_colour[k_node[b].path]);
    }
    for (u32 w = 0; w < WAYS; ++w) {
        const u32 a = node_of(k_way[w][0]), b = node_of(k_way[w][1]);
        if (!(done(a) && done(b))) way(a, b, KIT_BLACK);
    }

    char title[40];
    if (n->mission >= ENDING) snprintf(title, sizeof title, "%s %u", menu_say("ENDING"), (unsigned)n->shown);
    else snprintf(title, sizeof title, "%02u  %s", (unsigned)n->shown, known(s_at) ? mission_title(n->mission) : "- - -");
    kit_page(title, menu_word("ROUTE MAP"), 4);
    return false;
}

/* The first page's two buttons under its picture, in the row below BACK TO
 * TITLE; dialog_choices.c has the way to them. The picture's box is empty when
 * one of them is chosen: a piece of film goes there, or the chart. */
void o2x_extra_buttons(void)
{
    enum { X = 210, Y = 388, W = 51, H = 32, GAP = 3 };
    const u32 choice = mem_r8(mem_r32(K_DIALOG) + 4);
    if (!g_settings_menu || !kit_ready(true)) return;
    if (choice == 6) o2x_box_film();
    if (choice == 7) for (u32 k = 0; k < NODES; ++k) {
        const s32 x = 242 + 3 * k_node[k].column, y = 266 + 9 * k_node[k].lane;
        kit_box(x, y, 2, 5, KIT_BLACK);
        if (k_node[k].mission < ENDING) kit_box(x + 2, y + 2, 1, 1, KIT_BLACK);
    }
    for (u32 k = 0; k < 2; ++k) {
        const bool on = choice == 6 + k;
        const s32 x = X + (W + GAP) * (s32)k;
        kit_text_in(x + 6, W - 12, Y + 9, menu_word(k ? "ROUTES" : "EXTRA"), on ? KIT_ORANGE : KIT_WHITE);
        kit_button(x, Y, W, H, on ? KIT_ORANGE : KIT_GREY);
    }
}
