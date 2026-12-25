/*
 * logic/start_screen.c - the first screen: which language, and which shape the
 * television has (platform/ps2/language.c shows it before the game starts).
 *
 * Nothing of the game is loaded yet, so it is drawn with the port's own kit
 * (editor_kit.h) in the manner of the title screen that follows: pale, with grey
 * lines and round corners, black above, orange for what is chosen. The aircraft that turns on the disc
 * is the one of the memory card's icon, which the builder made from the
 * player's own discs (tools/ac3lib/card_icon.py): the MiG-33, and once a pilot
 * has come to the Mission Simulator the X-49. Without the file the disc is
 * empty. All but the ground is squeezed as the flight will be with 16:9, so the
 * disc is round when the shape is right.
 */
#include "logic/editor_kit.h"
#include "logic/port.h"
#include "logic/settings.h"
#include "platform/machine.h"

#include <malloc.h>
#include <stdlib.h>

FILE *storage_open_mode(const char *name, const char *mode);
void ps2_pad_poll(u32 field, struct psx_pad pads[2]);
void gpu_display_mode(u32 mode), gpu_display_start(u32 x, u32 y), gpu_display_on(int on), gpu_vblank(void), gpu_canvas_now(int x, int y);

#define PALE      0xE2E2D8u
#define KEY       0xCFCFC4u
#define LINE      0xACACA4u
#define INK       0x0C0C0Au
#define ORANGE    0xD06018u

/* ---- the aircraft: a PS2 memory card icon ---- */

typedef struct IconCorner { s16 at[4], normal[4], uv[2]; u8 rgba[4]; } IconCorner;       /* (of an icon with one shape; more shapes stand first) */
enum { MOST_TRIANGLES = 700 };
static struct { u8 *file; u32 triangles, stride; const char *model, *name; float dark; } s_icon;

static void icon_read(const char *name)
{
    FILE *const f = storage_open_mode(name, "rb");
    if (!f) return;
    fseek(f, 0, SEEK_END);
    const long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    u8 *const file = size > 32768 + 20 && size < 400000 ? memalign(64, (size_t)size) : NULL;
    u16 *const room = file ? ek_picture_room(0) : NULL;
    if (room && fread(file, 1, (size_t)size, f) == (size_t)size) {
        const u32 *const head = (const u32 *)(const void *)file;           /* id, shapes, texture kind, 1.0, corners */
        const u32 stride = 8 * head[1] + 16, n = head[4] / 3;
        if (head[0] == 0x10000 && head[1] && head[1] < 9 && n && n <= MOST_TRIANGLES && 20 + (u64)stride * 3 * n + 32768 <= (u64)size) {
            memcpy(room, file + size - 32768, 32768);
            for (u32 i = 0; i < 16384; ++i) room[i] |= 0x8000u;             /* (there is something) */
            ek_picture_square(0, true);
            ek_picture_done(0);
            s_icon.file = file; s_icon.triangles = n; s_icon.stride = stride;
        }
    }
    if (!s_icon.file) free(file);
    fclose(f);
}

static int farther(const void *a, const void *b)
{
    const float d = *(const float *)b - *(const float *)a;
    return d > 0 ? 1 : d < 0 ? -1 : 0;
}
static void icon_draw(float x, float y, float size, float turn)
{
    if (!s_icon.file) return;
    static struct { float far; u16 which; } s_order[MOST_TRIANGLES];
    static float s_at[MOST_TRIANGLES][3][3];
    const float cs = cosf(turn), sn = sinf(turn), ct = cosf(0.22f), st = sinf(0.22f);
    u32 n = 0;
    for (u32 t = 0; t < s_icon.triangles; ++t) {
        float mean = 0;
        for (u32 k = 0; k < 3; ++k) {
            const s16 *const p = (const s16 *)(const void *)(s_icon.file + 20 + s_icon.stride * (3 * t + k));
            const float px = p[0] / 4096.0f, py = p[1] / 4096.0f + 1.95f, pz = p[2] / 4096.0f;
            const float rx = px * cs + pz * sn, rz = pz * cs - px * sn, ry = py * ct + rz * st, z = rz * ct - py * st + 11, w = size * 11 / z;
            s_at[t][k][0] = x + rx * w; s_at[t][k][1] = y + ry * w; s_at[t][k][2] = z;
            mean += z;
        }
        s_order[n].far = mean; s_order[n++].which = (u16)t;
    }
    qsort(s_order, n, sizeof s_order[0], farther);
    for (u32 i = 0; i < n; ++i) {
        const u32 t = s_order[i].which;
        const float (*const a)[3] = (const float (*)[3])s_at[t];
        if ((a[1][0] - a[0][0]) * (a[2][1] - a[0][1]) - (a[2][0] - a[0][0]) * (a[1][1] - a[0][1]) <= 0) continue;
        float at[3][2];
        u16 uv[3][2];
        u32 rgb[3];
        for (u32 k = 0; k < 3; ++k) {
            const s16 *const m = (const s16 *)(const void *)(s_icon.file + 20 + s_icon.stride * (3 * t + k + 1) - 16);
            const float nx = m[0] / 4096.0f, ny = m[1] / 4096.0f, nz = m[2] / 4096.0f;
            const float lx = nx * cs + nz * sn, lz = nz * cs - nx * sn;
            const float lit = s_icon.dark * (74 + 110 * fmaxf(0, -0.75f * ny - 0.45f * lx - 0.5f * lz) + 40 * fmaxf(0, 0.8f * lx - 0.4f * lz));
            const u32 grey = (u32)AC3_MIN(255, (s32)lit);
            at[k][0] = a[k][0]; at[k][1] = a[k][1];
            uv[k][0] = (u16)(m[4] >> 1); uv[k][1] = (u16)(m[5] >> 1);        /* (4096: the whole of 128 texels) */
            rgb[k] = grey << 16 | grey << 8 | grey;
        }
        ek_textured(0, (const float (*)[2])at, (const u16 (*)[2])uv, rgb);
    }
}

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

enum { SHOWN = 4, ROW = 54, FIRST = 116, LEFT = 74, WIDE = 268, HIGH = 44, CARD_X = 402, CARD_W = 196, DISC_X = 500, DISC_Y = 222, DISC_R = 85 };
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
    ek_box(-200, 404, AC3_MIN(run, 200 + 354), 3, LINE, 128);
    for (u32 k = 0; k < 3; ++k) bow(354, 380.5f, 23.5f + (float)k, 0, 1.5707963f, 12, LINE, 128);
    ek_box(378, 126, 3, 255, LINE, 128);
    for (u32 k = 0; k < 3; ++k) bow(404.5f, 126, 23.5f + (float)k, 3.1415927f, 1.5707963f, 12, LINE, 128);
    ek_box(404, 100, AC3_MIN(run, 436), 3, LINE, 128);

    /* the card with the disc, a scale round it that turns, and what stands on it */
    plate(CARD_X, 118, CARD_W, 262, 20, 2, LINE, PALE);
    /* (480i shows 448 of the 480 lines as high as the screen: a line is higher
     * than a point is wide) */
    if (!g_setting[SET_OUTPUT]) ek_widen(480 / 448.0f, DISC_X);
    const float turn = (float)field * 0.004f, grow = DISC_R * (0.75f + 0.25f * come);
    ek_ring(DISC_X, DISC_Y, 0, grow, INK, 128);
    bow(DISC_X, DISC_Y, grow - 5, 0, 6.2831853f, 48, EK_GREY, 100);
    bow(DISC_X, DISC_Y, grow * 0.5f, 0, 6.2831853f, 36, EK_GREY, 45);
    ek_line(DISC_X - grow + 5, DISC_Y, DISC_X + grow - 5, DISC_Y, EK_GREY, 40);
    ek_line(DISC_X, DISC_Y - grow + 5, DISC_X, DISC_Y + grow - 5, EK_GREY, 40);
    for (u32 k = 0; k < 36; ++k) {
        const float a = turn + 6.2831853f * (float)k / 36, c = cosf(a), s = sinf(a), in = grow - (k % 9 ? 9 : 16), out = grow - 5;
        ek_line(DISC_X + in * c, DISC_Y + in * s, DISC_X + out * c, DISC_Y + out * s, k % 9 ? EK_GREY : ORANGE, 120);
    }
    icon_draw(DISC_X, DISC_Y + 4, 38 * (0.8f + 0.2f * come), 0.6f - (float)field * 0.012f);
    ek_widen(1, 0);
    if (s_icon.file) {
        ek_middle(EF_HEAD, CARD_X, CARD_W, 334, s_icon.model, INK);
        ek_middle(EF_TEXT, CARD_X, CARD_W, 354, s_icon.name, 0x787870u);
    }

    /* the languages: keys, and round the one chosen the frame that PRESS START has */
    const s32 rows = AC3_MIN(count, SHOWN), top = FIRST + (SHOWN - rows) * ROW / 2;
    for (s32 r = 0; r < rows; ++r) {
        const int i = first + r;
        const bool on = i == choice;
        s_lit[i] += ((on ? 1.0f : 0.0f) - s_lit[i]) * 0.3f;
        const float in = ease(((float)field - 4 * (float)r) / 24), x = LEFT - 420 * (1 - in) + 6 * s_lit[i], y = (float)(top + ROW * r);
        if (on) {
            if (field % 48 < 34) ek_box((s32)x - 34, (s32)y + 13, 18, 18, ORANGE, 128);
            else ek_box((s32)x - 34, (s32)y + 13, 18, 18, ORANGE, 40);
            plate(x, y, WIDE, HIGH, 9, 2.5f, ORANGE, PALE);
        } else plate(x, y, WIDE, HIGH, 9, 1.5f, LINE, KEY);
        Tongue t;
        tongue_of(i, &t);
        const s32 left = (s32)x + 16, name = AC3_MIN(ek_width(EF_BIG, t.name), 220), rest = WIDE - 16 - name - 12 - 14;
        ek_say(EF_BIG, left, (s32)y + 22, 220, t.name, on ? ORANGE : 0x585850u);
        if (rest > 40) ek_say(EF_TEXT, left + name + 12, (s32)y + 26, rest, i ? t.by : ew("THE ORIGINAL"), on ? 0x985018u : 0x787870u);
    }
    if (first > 0) ek_triangle((const float[3][2]){ { LEFT + 128, 112 }, { LEFT + 140, 112 }, { LEFT + 134, 105 } }, ORANGE, 128);
    if (first + rows < count) ek_triangle((const float[3][2]){ { LEFT + 128, FIRST + SHOWN * ROW - 6 }, { LEFT + 140, FIRST + SHOWN * ROW - 6 }, { LEFT + 134, FIRST + SHOWN * ROW + 1 } }, ORANGE, 128);

    /* the screen's shape: two keys more */
    enum { SHAPE_Y = 352, KEY_W = 92 };
    static const char *const k_shape[2] = { "4:3", "16:9" };
    ek_say(EF_HEAD, LEFT, SHAPE_Y + 17, 72, ew("SCREEN"), 0x585850u);
    for (u32 k = 0; k < 2; ++k) {
        const float x = LEFT + 80 + (KEY_W + 6) * (float)k;
        const bool on = wide == (k == 1);
        const s32 tv = k ? 28 : 21;             /* a television of that shape */
        if (on) plate(x, SHAPE_Y, KEY_W, 34, 8, 2.5f, ORANGE, PALE);
        else plate(x, SHAPE_Y, KEY_W, 34, 8, 1.5f, LINE, KEY);
        ek_box((s32)x + 13, SHAPE_Y + 9, tv, 16, on ? ORANGE : 0x787870u, 128);
        ek_box((s32)x + 15, SHAPE_Y + 11, tv - 4, 12, on ? PALE : KEY, 128);
        ek_say(EF_HEAD, (s32)x + 21 + tv, SHAPE_Y + 17, 0, k_shape[k], on ? ORANGE : 0x585850u);
    }

    /* what the buttons do, on the grey band */
    ek_box(-200, 415, 1040, 26, LINE, 128);
    ek_box(-200, 441, 1040, 40, INK, 128);
    char keys[200];
    snprintf(keys, sizeof keys, S_PAD " %s, %s    " S_CIRCLE " %s", ew("LANGUAGE"), ew("SCREEN"), ew("START THE GAME"));
    ek_say(EF_TEXT, 60, 428, 300, keys, INK);
    ek_middle(EF_TEXT, 384, 210, 428, ew("PICK THE SHAPE THAT SHOWS A ROUND DISC."), INK);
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

/* Asks; the language comes back, the shape is set. */
int start_screen(int count, int current)
{
    enum { LEAVE = 14 };
    const int was = g_setting[SET_LANGUAGE];
    gpu_display_mode(1);                        /* 320 x 240, drawn twice as fine */
    gpu_display_start(0, 0);
    gpu_display_on(1);
    const bool raven = g_setting[SET_JAILBREAK] != 0;
    ek_most(9000);
    icon_read(raven ? "RAVEN.ICN" : "RESUB.ICN");
    s_icon.model = raven ? "X-49" : "MIG-33"; s_icon.name = raven ? "NIGHT RAVEN" : "FULCRUM SS";
    s_icon.dark = raven ? 1.6f : 1;             /* (the X-49 is nearly black, and so is the disc) */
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
            if (hit & (PAD_CROSS | PAD_CIRCLE | PAD_START)) gone = 1;
        } else if (++gone > LEAVE) break;
        if (choice < first) first = choice;
        if (choice >= first + SHOWN) first = choice - SHOWN + 1;
        g_setting[SET_LANGUAGE] = choice;       /* (the page speaks the one it stands on) */
        page(count, choice, first, field, (float)gone / LEAVE);
        show();
    }
    ek_close();
    ek_most(0);
    show();                                     /* (black) */
    show();
    free(s_icon.file);
    memset(&s_icon, 0, sizeof s_icon);
    g_setting[SET_LANGUAGE] = was;
    return choice;
}
