/*
 * platform/ps2/language.c - installed languages; the first screen, which asks
 * for one, is logic/start_screen.c.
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
 * LANGUAGE MENU setting on, the first screen asks at every boot (cursor on the
 * last choice; at the very first start on the console's own language);
 * otherwise the game starts in the saved language.
 */
#include "logic/port.h"
#include "logic/settings.h"

#include <osd_config.h>
#include <stdio.h>
#include <string.h>

FILE *storage_open_mode(const char *name, const char *mode);
void rt_log(const char *fmt, ...);
int disc_open_language(const char *delta_path);
int start_screen(int count, int current);          /* logic/start_screen.c */
extern int g_settings_kept;                         /* settings_store.c */

#define MAX_LANGUAGES 16

static struct { char id[16]; char name[40]; } s_lang[MAX_LANGUAGES] = { { "JP", "JAPANESE" } };
static int s_count = 1;

const char *platform_language_name(int i)
{
    return i >= 0 && i < s_count ? s_lang[i].name : NULL;
}

const char *platform_language_id(int i) { return i >= 0 && i < s_count ? s_lang[i].id : NULL; }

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
        const size_t n = (size_t)(bar - line);
        if (!n || n >= sizeof s_lang[0].id ||
            strspn(line, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_-") != n) continue;
        char *name = bar + 1, *end = name + strcspn(name, "\r\n");
        *end = 0;
        memcpy(s_lang[s_count].id, line, n + 1);
        snprintf(s_lang[s_count].name, sizeof s_lang[0].name, "%s", name);
        s_count++;
    }
    fclose(f);
}

/* ---- the first start ---- */

/* The language of the console's own configuration, if one is installed. */
static int console_language(void)
{
    static const struct { u8 of; const char *id[2]; } k_id[] = {
        { LANGUAGE_ENGLISH, { "ENG", "ENG" } }, { LANGUAGE_FRENCH, { "FRA", "FRE" } }, { LANGUAGE_SPANISH, { "SPA", "ESP" } },
        { LANGUAGE_GERMAN, { "GER", "DEU" } }, { LANGUAGE_ITALIAN, { "ITA", "ITA" } }, { LANGUAGE_PORTUGUESE, { "POR", "PTB" } },
    };
    const int own = configGetLanguage();
    for (u32 k = 0; k < AC3_COUNT(k_id); ++k)
        for (int i = 1; own == k_id[k].of && i < s_count; ++i)
            if (!strncmp(s_lang[i].id, k_id[k].id[0], 3) || !strncmp(s_lang[i].id, k_id[k].id[1], 3)) return i;
    return 0;
}

/* Picks the language (menu or setting) and opens its disc. Call after
 * settings_load(), before the game's display starts. Returns 0 if the disc
 * cannot be opened. */
int language_start(void)
{
    read_languages();
    int lang = g_setting[SET_LANGUAGE] < s_count ? g_setting[SET_LANGUAGE] : 0;
    if (!g_settings_kept) lang = console_language();
    if (!g_settings_kept || (s_count > 1 && g_setting[SET_LANGUAGE_MENU])) {      /* (the first time for the screen's shape, whatever there is) */
        lang = start_screen(s_count, lang);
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
