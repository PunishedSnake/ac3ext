/*
 * logic/start_screen.c - the first screen: which language, which shape the
 * television has, and whose controls (platform/ps2/language.c shows it before
 * the game starts).
 *
 * Nothing of the game is loaded yet, so it is drawn with the port's own kit
 * (editor_kit.h) in the manner of the title screen that follows: pale, with grey
 * lines and round corners, black above, orange for what is chosen. All but the
 * ground is squeezed as the flight will be with 16:9, so the letters have their
 * right width when the shape is right.
 */
#include "logic/editor_kit.h"
#include "logic/port.h"
#include "logic/settings.h"
#include "platform/machine.h"

void ps2_pad_poll(u32 field, struct psx_pad pads[2]);
void gpu_display_mode(u32 mode), gpu_display_start(u32 x, u32 y), gpu_display_on(int on), gpu_vblank(void), gpu_canvas_now(int x, int y);

#define PALE      0xE2E2D8u
#define KEY       0xCFCFC4u
#define LINE      0xACACA4u
#define INK       0x0C0C0Au
#define ORANGE    0xD06018u

/* ---- the page ---- */

typedef struct Tongue { char name[32], by[32]; } Tongue;

/* "ENGLISH (PROJECT NEMO)": its name, and who made it */
static void tongue_of(int i, Tongue *t)
{
    memset(t, 0, sizeof *t);
    if (!i) { snprintf(t->name, sizeof t->name, "日本語"); return; }
    const char *const whole = platform_language_name(i), *const open = strstr(whole, " (");
    const u32 n = open ? (u32)(open - whole) : (u32)strlen(whole);
    snprintf(t->name, sizeof t->name, "%.*s", (int)AC3_MIN(n, 30u), whole);
    if (open) { snprintf(t->by, sizeof t->by, "%s", open + 2); t->by[strcspn(t->by, ")")] = 0; }
    static const char *const k_right[][2] = { { "FRANCAIS", "FRANÇAIS" }, { "ESPANOL", "ESPAÑOL" }, { "PORTUGUES", "PORTUGUÊS" } };
    for (u32 k = 0; k < AC3_COUNT(k_right); ++k) if (!strcmp(t->name, k_right[k][0])) snprintf(t->name, sizeof t->name, "%s", k_right[k][1]);
}

static float ease(float t) { t = t < 0 ? 0 : t > 1 ? 1 : t; return 1 - (1 - t) * (1 - t) * (1 - t); }

/* a thin circle, or a part of one */
static void bow(float x, float y, float r, float from, float turn, u32 steps, u32 rgb, u32 much)
{
    for (u32 k = 0; k < steps; ++k) {
        const float a = from + turn * (float)k / (float)steps, b = from + turn * (float)(k + 1) / (float)steps;
        ek_line(x + r * cosf(a), y + r * sinf(a), x + r * cosf(b), y + r * sinf(b), rgb, much);
    }
}
/* a plate with an edge; the edge's own colour shows all round it */
static void plate(float x, float y, float w, float h, float r, float edge, u32 line, u32 inside)
{
    ek_round(x, y, w, h, r, line, 128);
    ek_round(x + edge, y + edge, w - 2 * edge, h - 2 * edge, r - edge, inside, 128);
}

enum { SHOWN = 4, ROW = 49, FIRST = 106, LEFT = 160, WIDE = 300, HIGH = 41, LINE_X = LEFT + WIDE + 36 };
static float s_lit[32];                         /* how far each row has come to the front */

static void page(int count, int choice, int first, u32 field, float leave)
{
    if (!ek_begin()) return;
    const bool wide = g_setting[SET_WIDESCREEN] != 0;
    const float come = ease((float)field / 30);
    ek_box(0, 0, 640, 480, PALE, 128);          /* (all of the screen, whatever its shape) */
    ek_squeeze(wide ? 0.75f : 1);

    /* the head */
    ek_box(-200, 0, 1040, 78, INK, 128);
    ek_box(-200, 78, 1040, 1, LINE, 128); ek_box(-200, 82, 1040, 2, LINE, 128);
    ek_say(EF_BIG, 60, 46, 0, "RE-SUBLIMATION", ORANGE);
    ek_right(EF_HEAD, 580, 38, "ACE COMBAT 3", EK_CREAM);
    ek_right(EF_HEAD, 580, 58, "ELECTROSPHERE", EK_GREY);

    /* the line that runs round the list, as on the title */
    const s32 run = (s32)(come * 1040);
    ek_box(-200, 404, AC3_MIN(run, 200 + LINE_X - 24), 3, LINE, 128);
    for (u32 k = 0; k < 3; ++k) bow(LINE_X - 24, 380.5f, 23.5f + (float)k, 0, 1.5707963f, 12, LINE, 128);
    ek_box(LINE_X, 126, 3, 255, LINE, 128);
    for (u32 k = 0; k < 3; ++k) bow(LINE_X + 26.5f, 126, 23.5f + (float)k, 3.1415927f, 1.5707963f, 12, LINE, 128);
    ek_box(LINE_X + 26, 100, AC3_MIN(run, 840 - LINE_X - 26), 3, LINE, 128);

    /* the languages: keys, and round the one chosen the frame that PRESS START has */
    const s32 rows = AC3_MIN(count, SHOWN), top = FIRST + (SHOWN - rows) * ROW / 2;
    for (s32 r = 0; r < rows; ++r) {
        const int i = first + r;
        const bool on = i == choice;
        s_lit[i] += ((on ? 1.0f : 0.0f) - s_lit[i]) * 0.3f;
        const float in = ease(((float)field - 4 * (float)r) / 24), x = LEFT - 520 * (1 - in) + 6 * s_lit[i], y = (float)(top + ROW * r);
        if (on) {
            if (field % 48 < 34) ek_box((s32)x - 34, (s32)y + 12, 18, 18, ORANGE, 128);
            else ek_box((s32)x - 34, (s32)y + 12, 18, 18, ORANGE, 40);
            plate(x, y, WIDE, HIGH, 9, 2.5f, ORANGE, PALE);
        } else plate(x, y, WIDE, HIGH, 9, 1.5f, LINE, KEY);
        Tongue t;
        tongue_of(i, &t);
        const s32 left = (s32)x + 16, name = AC3_MIN(ek_width(EF_BIG, t.name), 240), rest = WIDE - 16 - name - 12 - 14;
        ek_say(EF_BIG, left, (s32)y + HIGH / 2, 240, t.name, on ? ORANGE : 0x585850u);
        if (rest > 40) ek_say(EF_TEXT, left + name + 12, (s32)y + HIGH / 2 + 4, rest, i ? t.by : ew("THE ORIGINAL"), on ? 0x985018u : 0x787870u);
    }
    if (first > 0) ek_triangle((const float[3][2]){ { LEFT + 144, 103 }, { LEFT + 156, 103 }, { LEFT + 150, 96 } }, ORANGE, 128);
    if (first + rows < count) ek_triangle((const float[3][2]){ { LEFT + 144, FIRST + SHOWN * ROW - 6 }, { LEFT + 156, FIRST + SHOWN * ROW - 6 }, { LEFT + 150, FIRST + SHOWN * ROW + 1 } }, ORANGE, 128);

    /* the screen's shape, and the controls: two keys each */
    enum { SHAPE_Y = 313, HANDS_Y = 356, KEY_W = 107, KEY_H = 34 };
    static const char *const k_shape[2] = { "4:3", "16:9" }, *const k_hands[2] = { "CLASSIC", "MODERN" };
    ek_say(EF_HEAD, LEFT, SHAPE_Y + 17, 76, ew("SCREEN"), 0x585850u);
    ek_say(EF_HEAD, LEFT, HANDS_Y + 17, 76, ew("CONTROLS"), 0x585850u);
    for (u32 k = 0; k < 4; ++k) {
        const u32 side = k & 1, hands = k >> 1;
        const float x = LEFT + 80 + (KEY_W + 6) * (float)side, y = hands ? HANDS_Y : SHAPE_Y;
        const bool on = (hands ? g_setting[SET_CONTROLS] != 0 : wide) == (side == 1);
        const u32 ink = on ? ORANGE : 0x787870u;
        plate(x, y, KEY_W, KEY_H, 8, on ? 2.5f : 1.5f, on ? ORANGE : LINE, on ? PALE : KEY);
        if (hands) {
            const char *const word = ew(k_hands[side]);
            ek_say(EF_TEXT, (s32)x + (KEY_W - AC3_MIN(ek_width(EF_TEXT, word), KEY_W - 12)) / 2, (s32)y + 17, KEY_W - 12, word, on ? ORANGE : 0x585850u);
            continue;
        }
        const s32 tv = side ? 28 : 21;          /* a television of that shape */
        ek_box((s32)x + 13, (s32)y + 9, tv, 16, ink, 128);
        ek_box((s32)x + 15, (s32)y + 11, tv - 4, 12, on ? PALE : KEY, 128);
        ek_say(EF_HEAD, (s32)x + 21 + tv, (s32)y + 17, 0, k_shape[side], on ? ORANGE : 0x585850u);
    }

    /* what the buttons do, on the grey band */
    ek_box(-200, 415, 1040, 26, LINE, 128);
    ek_box(-200, 441, 1040, 40, INK, 128);
    char keys[200];
    snprintf(keys, sizeof keys, S_PAD " %s, %s    " S_TRIANGLE " %s    " S_CIRCLE " %s", ew("LANGUAGE"), ew("SCREEN"), ew("CONTROLS"), ew("START THE GAME"));
    ek_say(EF_TEXT, 60, 428, 520, keys, INK);
    ek_squeeze(1);
    if (leave > 0) ek_box(0, 0, 640, 480, EK_BLACK, (u32)(128 * AC3_MIN(leave, 1.0f)));
    ek_end();
}

static void show(void)
{
    static u32 s_at;                            /* (two pictures take turns, as the game's) */
    s_at ^= 256;
    const GsDrawEnv screen = { .y = (s16)s_at, .off_y = (s16)s_at, .w = 320, .h = 240, .clear = 1 };
    gpu_draw_env(&screen);
    gpu_canvas_now(0, (int)s_at);
    gpu_display_start(0, s_at);
    gpu_vblank();                               /* shows it (and waits for the TV) */
}
static u16 pad_now(u32 field)
{
    struct psx_pad pads[2];
    ps2_pad_poll(field, pads);
    return pads[0].connected ? pads[0].buttons : 0;
}

/* Asks; the language comes back, the shape and the controls are set. */
int start_screen(int count, int current)
{
    enum { LEAVE = 14 };
    const int was = g_setting[SET_LANGUAGE];
    gpu_display_mode(1);                        /* 320 x 240, drawn twice as fine */
    gpu_display_start(0, 0);
    gpu_display_on(1);
    int choice = current, first = 0;
    u16 last = 0xFFFF;                          /* (what is held from before does not count) */
    u32 field = 0, gone = 0;
    for (;; ++field) {
        const u16 now = pad_now(field), hit = now & ~last;
        last = now;
        if (!gone) {
            if (hit & PAD_DOWN) choice = (choice + 1) % count;
            if (hit & PAD_UP) choice = (choice + count - 1) % count;
            if (hit & (PAD_LEFT | PAD_RIGHT)) settings_set(SET_WIDESCREEN, !g_setting[SET_WIDESCREEN]);
            if (hit & (PAD_TRIANGLE | PAD_SQUARE)) settings_set(SET_CONTROLS, !g_setting[SET_CONTROLS]);
            if (hit & (PAD_CROSS | PAD_CIRCLE | PAD_START)) gone = 1;
        } else if (++gone > LEAVE) break;
        if (choice < first) first = choice;
        if (choice >= first + SHOWN) first = choice - SHOWN + 1;
        g_setting[SET_LANGUAGE] = choice;       /* (the page speaks the one it stands on) */
        page(count, choice, first, field, (float)gone / LEAVE);
        show();
    }
    ek_close();
    show();                                     /* (black) */
    show();
    g_setting[SET_LANGUAGE] = was;
    return choice;
}
