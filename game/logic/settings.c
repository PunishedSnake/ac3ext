/*
 * logic/settings.c - Re-Sublimation settings: table, values, AC3EXT.CFG text.
 *
 * See settings.h. The table is the single list of options: the menu pages,
 * the config file and the apply step all walk it, so a new option is one row
 * here plus whatever reads its value.
 */
#include "logic/port.h"
#include "logic/settings.h"

static const char *const k_off_on[] = { "OFF", "ON" };
static const char *const k_screen[] = { "4:3", "16:9" };
static const char *const k_lines[] = { "240 LINES", "480 LINES" };
static const char *const k_output[] = { "480I", "480P", "1080I" };
static const char *const k_textures[] = { "PS1", "CORRECT" };
static const char *const k_edge[] = { "POP IN", "FADE" };
static const char *const k_distance[] = { "ORIGINAL", "4X", "8X", "16X" };   /* (the far mesh's reach) */
static const char *const k_fixes[] = { "ORIGINAL", "FIXED" };
static const char *const k_hud_width[] = { "4:3", "WIDER", "FULL" };
static const char *const k_menu_music[] = { "ORIGINAL", "SKY MIX" };
static const char *const k_depth[] = { "CLASSIC", "MODERN" };
static const char *const k_controls[] = { "ORIGINAL", "MODERN" };
static const char *const k_high_g[] = { "OFF", "ON", "NO FALLOFF" };
static const char *const k_stick[] = { "ORIGINAL", "LINEAR", "SMOOTH", "PRECISE" };
static const char *const k_rumble[] = { "OFF", "LOW", "FULL" };
static const char *const k_bloom[] = { "OFF", "SOFT", "STRONG" };
static const char *const k_mblur[] = { "OFF", "LOW", "HIGH" };
static const char *const k_detail[] = { "ORIGINAL", "HIGH", "MAXIMUM" };
static const char *const k_texcache[] = { "PAGES", "IMAGES" };
static const char *const k_variety[] = { "OFF", "COLOUR", "TEXTURE TOO" };
static const char *const k_tdraw[] = { "GAME", "VU1" };
static const char *const k_rate[] = { "30", "60" };
static const char *const k_precision[] = { "16-BIT", "24-BIT Z", "32-BIT" };
/* 4:3 keeps the HUD's shape on a 16:9 picture; the radar's art is a little
 * taller than wide (about 0.92), so 13/16 makes it round, the rest of the HUD
 * 8% wider; full: the HUD across the whole 16:9 width */
const s32 k_hud_squeeze[3] = { 0xC000, 0xD000, 0x10000 };

const SettingInfo k_settings[SETTING_COUNT] = {
    [SET_WIDESCREEN]    = { "SCREEN",        "widescreen",    PAGE_DISPLAY, 2, 0, k_screen },
    [SET_HIRES]         = { "RESOLUTION",    "hires",         PAGE_DISPLAY, 2, 1, k_lines },
    [SET_ZBUFFER]       = { "DEPTH BUFFER",  "zbuffer",       PAGE_DISPLAY, 2, 1, k_off_on },
    [SET_PERSPECTIVE]   = { "TEXTURES",      "perspective",   PAGE_DISPLAY, 2, 1, k_textures },
    [SET_DITHER]        = { "DITHER",        "dither",        PAGE_DISPLAY, 2, 1, k_off_on },
    [SET_FILTER]        = { "FILTERING",     "filter",        PAGE_DISPLAY, 2, 0, k_off_on },
    [SET_OUTPUT]        = { "VIDEO OUTPUT",  "video_output",  PAGE_DISPLAY, 3, 0, k_output },   /* (720p dropped: the old key "output" is read below) */
    [SET_TERRAIN_FADE]  = { "TERRAIN EDGE",  "terrain_fade",  PAGE_EXTRAS,  2, 1, k_edge },
    [SET_VIEW_DISTANCE] = { "VIEW DISTANCE", "view_distance", PAGE_EXTRAS,  4, 1, k_distance },   /* (off: the far land past the cut is untextured, coarse, and starts where the game's textured tiles would) */
    [SET_LANGUAGE]      = { "LANGUAGE",      "language",      PAGE_HIDDEN, 16, 0, NULL },
    [SET_LANGUAGE_MENU] = { "LANGUAGE MENU", "language_menu", PAGE_EXTRAS,  2, 1, k_off_on },
    [SET_FIXES]         = { "BUG FIXES",     "fixes",         PAGE_EXTRAS,  2, 1, k_fixes },
    [SET_PRESSURE]      = { "PRESSURE THROTTLE", "pressure",  PAGE_EXTRAS,  2, 1, k_off_on },
    [SET_HUD_WIDTH]     = { "HUD WIDTH",     "hud_width",     PAGE_EXTRAS,  3, 1, k_hud_width },
    [SET_MENU_MUSIC]    = { "MENU MUSIC",    "menu_music",    PAGE_EXTRAS,  2, 1, k_menu_music },   /* (Linkage (Sky mix): from the 2024 soundtrack, new with Re-Sublimation) */
    [SET_DEPTH]         = { "DEPTH MODE",    "depth",         PAGE_DISPLAY, 2, 1, k_depth },   /* (runtime/src/gs/gs_core.c, zval_sz) */
    [SET_CONTROLS]      = { "CONTROLS",      "controls",      PAGE_EXTRAS,  2, 0, k_controls },   /* (main_loop.c, input_map) */
    [SET_HIGH_G]        = { "HIGH-G TURN",   "high_g",        PAGE_EXTRAS,  3, 1, k_high_g },     /* (flight.c, both layouts) */
    [SET_STICK]         = { "STICK RESPONSE", "stick",        PAGE_EXTRAS,  4, 0, k_stick },      /* (main_loop.c; the menu draws the curve) */
    [SET_RUMBLE]        = { "VIBRATION",     "rumble",        PAGE_EXTRAS,  3, 2, k_rumble },
    [SET_BLOOM]         = { "BLOOM",         "bloom",         PAGE_DISPLAY, 3, 0, k_bloom },     /* (runtime/src/gs/gs_post.c) */
    [SET_LIGHT_SHAFTS]  = { "LIGHT SHAFTS",  "light_shafts",  PAGE_DISPLAY, 2, 0, k_off_on },    /* (runtime/src/gs/gs_post.c; off by default, as the other post effects) */
    [SET_MOTION_BLUR]   = { "MOTION BLUR",   "motion_blur",   PAGE_DISPLAY, 3, 0, k_mblur },
    [SET_SCANLINES]     = { "SCANLINES",     "scanlines",     PAGE_DISPLAY, 2, 0, k_off_on },
    [SET_MODEL_DETAIL]  = { "MODEL DETAIL",  "model_detail",  PAGE_DISPLAY, 3, 1, k_detail },   /* (logic/ports/exe_c/model_prepare.c) */
    [SET_AUTOLEVEL]     = { "AUTOPILOT", "autolevel",  PAGE_EXTRAS,  2, 1, k_off_on },   /* (logic/flight.c, player_controls) */
    [SET_TEXCACHE]      = { "TEXTURE CACHE", "texcache",      PAGE_DISPLAY, 2, 0, k_texcache },   /* (runtime/src/gs/gs_imgcache.c) */
    [SET_TERRAIN_VARIETY] = { "TERRAIN VARIETY", "terrain_variety", PAGE_DISPLAY, 3, 2, k_variety },   /* (logic/terrain_variety.c) */
    [SET_TERRAIN_DRAW]  = { "TERRAIN DRAW",  "terrain_draw",  PAGE_DISPLAY, 2, 1, k_tdraw },     /* (logic/ports/exe_c/terrain_tiles.c) */
    [SET_MIPMAPS]       = { "MIPMAPS",       "mipmaps",       PAGE_DISPLAY, 2, 1, k_off_on },   /* (HD texture packs: runtime/src/gs/gs_texrep.c) */
    [SET_GROUND_DETAIL] = { "GROUND DETAIL", "ground_detail", PAGE_DISPLAY, 2, 0, k_off_on },   /* (runtime/src/gs/gs_detail.c; off by default: see there) */
    [SET_FAR_DETAIL]    = { "FAR DETAIL",    "far_detail",    PAGE_DISPLAY, 2, 1, k_off_on },   /* (VIEW DISTANCE: logic/ports/exe_a/far_terrain.c) */
    [SET_PRECISION]     = { "PRECISION",     "precision",     PAGE_DISPLAY, 3, 0, k_precision },   /* (480 lines: runtime/src/gs/gs_core.c) */
    [SET_FRAME_RATE]    = { "FRAME RATE",    "frame_rate",    PAGE_DISPLAY, 2, 0, k_rate },   /* (480 lines, in flight: runtime/src/gs/gs_between.c) */
    [SET_SMOOTH_SKY]    = { "SMOOTH SKY",    "smooth_sky",    PAGE_DISPLAY, 2, 0, k_off_on },
    [SET_NATIVE_BATCH]  = { "NATIVE BATCH",  "native_batch",  PAGE_HIDDEN, 16777216, 31, NULL },   /* (+32 to +8388608: older rules back, for comparisons: settings_store.c) */
    [SET_RENDER_RECOVERY] = { "RENDER RECOVERY", "render_recovery", PAGE_HIDDEN, 128, 0, NULL },
    [SET_RENDER_BATCH]  = { "RENDER BATCH",  "render_batch",  PAGE_HIDDEN, 128, 127, NULL },
    [SET_DRAWPATH]      = { "DRAW PATH",     "drawpath",      PAGE_HIDDEN,  3, 0, NULL },   /* (debug overlay, runtime/src/gs/gs_core.c) */
    [SET_RESEARCH_MISSION] = { "RESEARCH MISSION", "research_mission", PAGE_HIDDEN, 61, 0, NULL },   /* (test and debug builds: mission_load.c) */
};

int g_setting[SETTING_COUNT];
int g_settings_menu;
int g_settings_dirty;

__attribute__((weak)) void platform_settings_apply(void) {}
__attribute__((weak)) void platform_settings_save(void) {}
__attribute__((weak)) u32 platform_button_pressure(u32 ps1_bit) { (void)ps1_bit; return 255; }
__attribute__((weak)) const char *platform_language_name(int i) { return i == 0 ? "JAPANESE" : NULL; }

void settings_defaults(void)
{
    for (int i = 0; i < SETTING_COUNT; i++)
        g_setting[i] = k_settings[i].def;
}

static int clamp_value(int id, int v)
{
    const int n = (int)k_settings[id].count;
    return v < 0 ? 0 : v >= n ? n - 1 : v;
}

int settings_parse_line(const char *line)
{
    while (*line == ' ' || *line == '\t') line++;
    if (*line == '#' || *line == 0) return 0;
    /* the old VIDEO OUTPUT key (0 480i, 1 480p, 2 720p, 3 1080i): 720p,
     * which no longer exists, becomes 480p */
    if (strncmp(line, "output", 6) == 0) {
        const char *p = line + 6;
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '=') {
            static const int k_old[4] = { 0, 1, 1, 2 };
            const int v = atoi(p + 1);
            g_setting[SET_OUTPUT] = k_old[v < 0 ? 0 : v > 3 ? 3 : v];
            return 1;
        }
    }
    for (int i = 0; i < SETTING_COUNT; i++) {
        const size_t n = strlen(k_settings[i].key);
        if (strncmp(line, k_settings[i].key, n) != 0) continue;
        const char *p = line + n;
        while (*p == ' ' || *p == '\t') p++;
        if (*p++ != '=') continue;
        g_setting[i] = clamp_value(i, atoi(p));
        return 1;
    }
    return 0;
}

int settings_format(char *buf, int size)
{
    int n = snprintf(buf, (size_t)size, "# Ace Combat 3: Electrosphere Re-Sublimation settings\n"
                                        "# (also changed in game: OPTIONS, DISPLAY and EXTRAS)\n");
    for (int i = 0; i < SETTING_COUNT && n < size; i++)
        if (i != SET_RESEARCH_MISSION)   /* (a test-only redirect: for the run it was set for, never saved) */
            n += snprintf(buf + n, (size_t)(size - n), "%s=%d\n", k_settings[i].key, g_setting[i]);
    return n < size ? n : size - 1;
}

void settings_apply(void)
{
    gte_widescreen_on = g_setting[SET_WIDESCREEN];
    g_terrain_fade = g_setting[SET_TERRAIN_FADE];
    g_view_distance = g_setting[SET_VIEW_DISTANCE];
    platform_settings_apply();
}

void settings_set(int id, int v)
{
    v = clamp_value(id, v);
    if (g_setting[id] == v) return;
    g_setting[id] = v;
    g_settings_dirty = 1;
    settings_apply();
}

void settings_commit(void)
{
    if (!g_settings_dirty) return;
    platform_settings_save();
    g_settings_dirty = 0;
}

const char *settings_label(int id)
{
    static char number[12];
    if (id == SET_LANGUAGE) {
        const char *name = platform_language_name(g_setting[id]);
        return name ? name : "?";
    }
    if (k_settings[id].labels) return k_settings[id].labels[g_setting[id]];
    snprintf(number, sizeof number, "%d", g_setting[id]);
    return number;
}
