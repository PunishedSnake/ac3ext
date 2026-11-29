/*
 * platform/ps2/language.c - installed languages and the language menu shown
 * at boot.
 *
 * The game folder always holds the Japanese game (ACE3.BIN, DISC1.BIN).
 * tools/resub_build.py adds each translation patch the user supplied as a
 * language: LANG/LANGS.TXT lists them, one "ID|NAME" line each, and each has
 *
 *   LANG/<ID>.EXE   the translated ACE3.BIN
 *   LANG/<ID>.DLT   the translated disc as a sector delta of DISC1.BIN
 *                   (platform/ps2/disc.c)
 *
 * Language 0 is the Japanese original; 1.. follow LANGS.TXT. The choice is
 * the "language" setting. With more than one language installed and the
 * LANGUAGE MENU setting on, a menu asks at every boot (cursor on the last
 * choice); otherwise the game starts in the saved language.
 *
 * The menu runs before the game starts, so it needs no game data: it is a
 * plain PS1 screen drawn through the GPU front end with its own small font.
 */
#include "logic/port.h"
#include "logic/settings.h"
#include "platform/machine.h"

#include <stdio.h>
#include <string.h>

FILE *storage_open_mode(const char *name, const char *mode);
void rt_log(const char *fmt, ...);
void ps2_pad_poll(u32 field, struct psx_pad pads[2]);
int disc_open_language(const char *delta_path);
void gpu_write(u32 port, u32 value);
void gpu_vblank(void);

#define MAX_LANGUAGES 16

static struct { char id[16]; char name[40]; } s_lang[MAX_LANGUAGES] = { { "JP", "JAPANESE" } };
static int s_count = 1;

const char *platform_language_name(int i)
{
    return i >= 0 && i < s_count ? s_lang[i].name : NULL;
}

/* LANG/LANGS.TXT: "ID|NAME" per line, '#' comments. */
static void read_languages(void)
{
    FILE *f = storage_open_mode("LANG/LANGS.TXT", "r");
    if (!f) return;
    char line[96];
    while (s_count < MAX_LANGUAGES && fgets(line, sizeof line, f)) {
        char *bar = strchr(line, '|');
        if (line[0] == '#' || !bar) continue;
        *bar = 0;
        char *name = bar + 1, *end = name + strcspn(name, "\r\n");
        *end = 0;
        snprintf(s_lang[s_count].id, sizeof s_lang[0].id, "%s", line);
        snprintf(s_lang[s_count].name, sizeof s_lang[0].name, "%s", name);
        s_count++;
    }
    fclose(f);
}

/* ---- the boot menu ------------------------------------------------------- */

/* A plain 5x7 dot-matrix font for the menu's capitals, digits and a little
 * punctuation (row bits 4..0 = left..right). */
static const char k_glyph_chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789():/-.,'!?";
static const u8 k_glyphs[][7] = {
    {0x0E,0x11,0x11,0x1F,0x11,0x11,0x11}, {0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E}, {0x0E,0x11,0x10,0x10,0x10,0x11,0x0E},
    {0x1E,0x11,0x11,0x11,0x11,0x11,0x1E}, {0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F}, {0x1F,0x10,0x10,0x1E,0x10,0x10,0x10},
    {0x0E,0x11,0x10,0x17,0x11,0x11,0x0F}, {0x11,0x11,0x11,0x1F,0x11,0x11,0x11}, {0x0E,0x04,0x04,0x04,0x04,0x04,0x0E},
    {0x07,0x02,0x02,0x02,0x02,0x12,0x0C}, {0x11,0x12,0x14,0x18,0x14,0x12,0x11}, {0x10,0x10,0x10,0x10,0x10,0x10,0x1F},
    {0x11,0x1B,0x15,0x15,0x11,0x11,0x11}, {0x11,0x11,0x19,0x15,0x13,0x11,0x11}, {0x0E,0x11,0x11,0x11,0x11,0x11,0x0E},
    {0x1E,0x11,0x11,0x1E,0x10,0x10,0x10}, {0x0E,0x11,0x11,0x11,0x15,0x12,0x0D}, {0x1E,0x11,0x11,0x1E,0x14,0x12,0x11},
    {0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E}, {0x1F,0x04,0x04,0x04,0x04,0x04,0x04}, {0x11,0x11,0x11,0x11,0x11,0x11,0x0E},
    {0x11,0x11,0x11,0x11,0x11,0x0A,0x04}, {0x11,0x11,0x11,0x15,0x15,0x15,0x0A}, {0x11,0x11,0x0A,0x04,0x0A,0x11,0x11},
    {0x11,0x11,0x0A,0x04,0x04,0x04,0x04}, {0x1F,0x01,0x02,0x04,0x08,0x10,0x1F}, {0x0E,0x11,0x13,0x15,0x19,0x11,0x0E},
    {0x04,0x0C,0x04,0x04,0x04,0x04,0x0E}, {0x0E,0x11,0x01,0x02,0x04,0x08,0x1F}, {0x1F,0x02,0x04,0x02,0x01,0x11,0x0E},
    {0x02,0x06,0x0A,0x12,0x1F,0x02,0x02}, {0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E}, {0x06,0x08,0x10,0x1E,0x11,0x11,0x0E},
    {0x1F,0x01,0x02,0x04,0x08,0x08,0x08}, {0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E}, {0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C},
    {0x02,0x04,0x08,0x08,0x08,0x04,0x02}, {0x08,0x04,0x02,0x02,0x02,0x04,0x08}, {0x00,0x0C,0x0C,0x00,0x0C,0x0C,0x00},
    {0x01,0x01,0x02,0x04,0x08,0x10,0x10}, {0x00,0x00,0x00,0x1F,0x00,0x00,0x00}, {0x00,0x00,0x00,0x00,0x00,0x0C,0x0C},
    {0x00,0x00,0x00,0x00,0x0C,0x04,0x08}, {0x0C,0x04,0x08,0x00,0x00,0x00,0x00}, {0x04,0x04,0x04,0x04,0x04,0x00,0x04},
    {0x0E,0x11,0x01,0x02,0x04,0x00,0x04},
};

/* The menu is drawn as a PS1 screen through the GPU front end (and so the GS
 * backend, at 2x): flat rectangles, one per lit run of a glyph row. */
static void gp0(u32 w) { gpu_write(0, w); }
static u32 bgr(u32 rgb) { return (rgb >> 16 & 0xFF) | (rgb & 0xFF00) | (rgb & 0xFF) << 16; }

static void rect(int x, int y, int w, int h, u32 rgb)
{
    gp0(0x60000000u | bgr(rgb));
    gp0((u32)y << 16 | (u32)x);
    gp0((u32)h << 16 | (u32)w);
}

/* Text at (x, y) with each dot s x s pixels; returns the width. */
static int text(int x, int y, const char *str, u32 rgb, int s)
{
    const int x0 = x;
    for (; *str; str++, x += 6 * s) {
        const char *at = strchr(k_glyph_chars, *str >= 'a' && *str <= 'z' ? *str - 32 : *str);
        if (*str == ' ' || !at) continue;
        const u8 *g = k_glyphs[at - k_glyph_chars];
        for (int row = 0; row < 7; row++)
            for (int col = 0; col < 5;) {
                if (!(g[row] >> (4 - col) & 1)) { col++; continue; }
                int run = 1;
                while (col + run < 5 && (g[row] >> (4 - col - run) & 1)) run++;
                rect(x + col * s, y + row * s, run * s, s, rgb);
                col += run;
            }
    }
    return x - x0;
}

static u16 pad_now(u32 field)
{
    struct psx_pad pads[2];
    ps2_pad_poll(field, pads);
    return pads[0].connected ? pads[0].buttons : 0;
}

static int boot_menu(int current)
{
    gpu_write(4, 0x08000001u);                 /* 320x240 */
    gpu_write(4, 0x05000000u);                 /* display from (0, 0) */
    gpu_write(4, 0x03000000u);                 /* display on */
    gp0(0xE3000000u);                          /* drawing area (0,0)-(319,239), no offset */
    gp0(0xE4000000u | 239u << 10 | 319u);
    gp0(0xE5000000u);
    const u32 white = 0xD8D8D8, dim = 0x707070, accent = 0xF08818, bar = 0x3A1C06;
    const int left = 40, top = 92, step = 20;
    u16 last = 0xFFFF;                         /* ignore buttons held at boot */
    int choice = current, painted = -1;
    for (u32 field = 0;; field++) {
        const u16 now = pad_now(field), hit = now & ~last;
        last = now;
        if (hit & PAD_DOWN) choice = (choice + 1) % s_count;
        if (hit & PAD_UP) choice = (choice + s_count - 1) % s_count;
        if (hit & (PAD_CROSS | PAD_CIRCLE | PAD_START)) break;

        if (choice != painted) {
            gp0(0x02000000u);                      /* clear */
            gp0(0);
            gp0(240u << 16 | 320u);
            text(left, 32, "ACE COMBAT 3: ELECTROSPHERE", dim, 1);
            text(left, 46, "RE-SUBLIMATION", accent, 2);
            rect(left - 6, top - 4 + step * choice, 320 - 2 * (left - 6), 15, bar);
            rect(left - 6, top - 4 + step * choice, 2, 15, accent);
            for (int i = 0; i < s_count; i++)
                text(left + 4, top + step * i, s_lang[i].name, i == choice ? accent : white, 1);
            text(left, 212, "UP/DOWN: LANGUAGE   O/X/START: PLAY", dim, 1);
            painted = choice;
        }
        gpu_vblank();                          /* shows the frame (and waits for the TV) */
    }
    gp0(0x02000000u);                          /* leave a black screen */
    gp0(0);
    gp0(240u << 16 | 320u);
    gpu_vblank();
    return choice;
}

/* Picks the language (menu or setting) and opens its disc. Call after
 * settings_load(), before the game's display starts. Returns 0 if the disc
 * cannot be opened. */
int language_start(void)
{
    read_languages();
    int lang = g_setting[SET_LANGUAGE] < s_count ? g_setting[SET_LANGUAGE] : 0;
    if (s_count > 1 && g_setting[SET_LANGUAGE_MENU]) {
        lang = boot_menu(lang);
        settings_set(SET_LANGUAGE, lang);
        settings_commit();
    }
    rt_log("language: %s (%d of %d installed)\n", s_lang[lang].name, lang + 1, s_count);
    if (lang == 0) return disc_open_language(NULL);
    char path[48];
    snprintf(path, sizeof path, "LANG/%s.DLT", s_lang[lang].id);
    return disc_open_language(path);
}

/* The executable of the chosen language. */
const char *language_executable(void)
{
    static char path[48];
    const int lang = g_setting[SET_LANGUAGE] < s_count ? g_setting[SET_LANGUAGE] : 0;
    if (lang == 0) return "ACE3.BIN";
    snprintf(path, sizeof path, "LANG/%s.EXE", s_lang[lang].id);
    return path;
}
