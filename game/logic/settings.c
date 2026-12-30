/*
 * logic/settings.c - Re-Sublimation settings: table, values, AC3EXT.CFG text.
 *
 * See settings.h. The table is the single list of options: the menu pages,
 * the config file and the apply step all walk it, so a new option is one row
 * here plus whatever reads its value.
 */
#include "logic/port.h"
#include "ac3/layers.h"
#include "logic/aces.h"
#include "logic/settings.h"

/* A two-label array fits -G8. Keep menu pointers in ordinary EE
 * read-only data, leaving scratchpad space for the scripted renderer.
 * The shared settings flags retain their normal $gp addressing. */
#ifdef AC3_NATIVE_PS2
#define MENU_LABELS __attribute__((section(".rodata.settings_labels")))
#else
#define MENU_LABELS
#endif
static const char *const k_off_on[] MENU_LABELS = { "OFF", "ON" };
static const char *const k_screen[] MENU_LABELS = { "4:3", "16:9" };
static const char *const k_lines[] MENU_LABELS = { "240 LINES", "480 LINES" };
static const char *const k_output[] MENU_LABELS = { "480I", "480P", "1080I" };
static const char *const k_edge[] MENU_LABELS = { "POP IN", "FADE" };
static const char *const k_distance[] MENU_LABELS = { "NORMAL", "EXTENDED" };             /* (far_terrain.c) */
static const char *const k_fixes[] MENU_LABELS = { "ORIGINAL", "FIXED" };
static const char *const k_hud_width[] MENU_LABELS = { "4:3", "WIDER", "FULL" };
static const char *const k_hud_size[] MENU_LABELS = { "FULL", "95%", "90%", "85%" };
static const char *const k_menu_music[] MENU_LABELS = { "ORIGINAL", "SKY MIX" };
static const char *const k_soundtrack[] MENU_LABELS = { "ORIGINAL", "REMASTERED" };
static const char *const k_enemies[] MENU_LABELS = { "ORIGINAL", "AGGRESSIVE" };
static const char *const k_controls[] MENU_LABELS = { "ORIGINAL", "MODERN" };
static const char *const k_clouds[] MENU_LABELS = { "FLAT", "VOLUMETRIC" };
static const char *const k_high_g[] MENU_LABELS = { "OFF", "TYPE A", "TYPE B" };
static const char *const k_stick[] MENU_LABELS = { "ORIGINAL", "LINEAR", "SMOOTH", "PRECISE" };
static const char *const k_rumble[] MENU_LABELS = { "OFF", "LOW", "FULL", "EXTENDED" };
static const char *const k_bloom[] MENU_LABELS = { "OFF", "SOFT", "STRONG" };
static const char *const k_mblur[] MENU_LABELS = { "OFF", "LOW", "HIGH" };
static const char *const k_detail[] MENU_LABELS = { "ORIGINAL", "HIGH", "MAXIMUM" };
static const char *const k_texcache[] MENU_LABELS = { "PAGES", "HYBRID" };
static const char *const k_variety[] MENU_LABELS = { "OFF", "COLOUR", "TEXTURE TOO" };
static const char *const k_rate[] MENU_LABELS = { "30", "60" };
static const char *const k_samples[] MENU_LABELS = { "OFF", "2X", "4X" };
#undef MENU_LABELS

/* 4:3 keeps the HUD's shape on a 16:9 picture; the radar's art is a little
 * taller than wide (about 0.92), so 13/16 makes it round, the rest of the HUD
 * 8% wider; full: the HUD across the whole 16:9 width */
const s32 k_hud_squeeze[3] = { 0xC000, 0xD000, 0x10000 };

/* HUD SIZE: about the middle of the screen, both ways */
const s32 k_hud_sizes[4] = { 0x10000, 0xF333, 0xE666, 0xD99A };

const SettingInfo k_settings[SETTING_COUNT] = {
    /* GRAPHICS: the preset is drawn above these (engine_pages.c) */
    [SET_FRAME_RATE]    = { "FRAME RATE",    "frame_rate",    PAGE_GRAPHICS, 2, 1, k_rate, 0 },   /* (in flight: smooth.c) */
    [SET_WIDESCREEN]    = { "SCREEN",        "widescreen",    PAGE_GRAPHICS, 2, 0, k_screen, 0 },
    [SET_HUD_WIDTH]     = { "HUD WIDTH",     "hud_width",     PAGE_GRAPHICS, 3, 1, k_hud_width, 0 },
    [SET_HUD_SIZE]      = { "HUD SIZE",      "hud_size",      PAGE_GRAPHICS, 4, 0, k_hud_size, 0 },
    [SET_OUTPUT]        = { "VIDEO OUTPUT",  "video_output",  PAGE_GRAPHICS, 3, 0, k_output, 0 },   /* (720p dropped: the old key "output" is read below) */
    [SET_SCANLINES]     = { "SCANLINES",     "scanlines",     PAGE_GRAPHICS, 2, 0, k_off_on, 0 },
    /* DETAILS: default (ENHANCED), ..., 1 + ORIGINAL */
    [SET_HIRES]         = { "RESOLUTION",    "hires",         PAGE_DETAILS, 2, 1, k_lines, 1 },
    [SET_EDGE_SMOOTHING] = { "EDGE SMOOTHING", "edge_smoothing", PAGE_DETAILS, 3, 1, k_samples, 1 },   /* (480 lines: runtime/src/gs/gs_samples.c) */
    [SET_VIEW_DISTANCE] = { "VIEW DISTANCE", "view_distance", PAGE_DETAILS, 2, 1, k_distance, 1 },   /* (off: the far land past the cut is untextured, coarse, and starts where the game's textured tiles would) */
    [SET_FAR_DETAIL]    = { "FAR DETAIL",    "far_detail",    PAGE_DETAILS, 2, 1, k_off_on, 1 },   /* (VIEW DISTANCE: logic/ports/exe_a/far_terrain.c) */
    [SET_TERRAIN_FADE]  = { "TERRAIN EDGE",  "terrain_fade",  PAGE_DETAILS, 2, 1, k_edge, 1 },
    [SET_TERRAIN_VARIETY] = { "TERRAIN VARIETY", "terrain_variety", PAGE_DETAILS, 3, 2, k_variety, 1 },   /* (logic/terrain_variety.c) */
    [SET_GROUND_DETAIL] = { "GROUND DETAIL", "ground_detail", PAGE_DETAILS, 2, 0, k_off_on, 1 },   /* (runtime/src/gs/gs_detail.c; off by default: see there) */
    [SET_MODEL_DETAIL]  = { "MODEL DETAIL",  "model_detail",  PAGE_DETAILS, 3, 1, k_detail, 1 },   /* (logic/ports/exe_c/model_prepare.c) */
    [SET_FILTER]        = { "FILTERING",     "filter",        PAGE_DETAILS, 2, 1, k_off_on, 1 },
    [SET_MIPMAPS]       = { "MIPMAPS",       "mipmaps",       PAGE_DETAILS, 2, 1, k_off_on, 1 },   /* (HD texture packs: runtime/src/gs/gs_texrep.c) */
    [SET_SMOOTH_SKY]    = { "SMOOTH SKY",    "smooth_sky",    PAGE_DETAILS, 2, 1, k_off_on, 1 },
    [SET_DITHER]        = { "DITHER",        "dither",        PAGE_DETAILS, 2, 1, k_off_on, 2 },
    [SET_CLOUDS]        = { "CLOUDS",        "clouds",        PAGE_DETAILS, 2, 1, k_clouds, 1 },   /* (clouds.c) */
    [SET_VAPOUR]        = { "VAPOUR",        "vapour",        PAGE_DETAILS, 2, 1, k_off_on, 1 },   /* (vapour.c) */
    [SET_BLOOM]         = { "BLOOM",         "bloom",         PAGE_DETAILS, 3, 0, k_bloom, 1 },     /* (runtime/src/gs/gs_post.c) */
    [SET_LIGHT_SHAFTS]  = { "LIGHT SHAFTS",  "light_shafts",  PAGE_DETAILS, 2, 0, k_off_on, 1 },    /* (runtime/src/gs/gs_post.c; off by default, as the other post effects) */
    [SET_MOTION_BLUR]   = { "MOTION BLUR",   "motion_blur",   PAGE_DETAILS, 3, 0, k_mblur, 1 },
    [SET_TEXCACHE]      = { "TEXTURE CACHE", "texcache",      PAGE_DETAILS, 2, 1, k_texcache, 1 },   /* (runtime/src/gs/gs_imgcache.c) */
    /* SOUND */
    [SET_SOUNDTRACK]    = { "SOUNDTRACK",    "soundtrack",    PAGE_SOUND,   2, 1, k_soundtrack, 0 },   /* (platform/ps2/music.c) */
    [SET_MENU_MUSIC]    = { "MENU MUSIC",    "menu_music",    PAGE_SOUND,   2, 1, k_menu_music, 0 },   /* (Linkage (Sky mix): from the 2024 soundtrack, new with Re-Sublimation) */
    /* CONTROL: the control type itself is on the game's own Controller page */
    [SET_CONTROLS]      = { "CONTROL TYPE",  "controls",      PAGE_HIDDEN,  2, 1, k_controls, 0 },   /* (main_loop.c, input_map; ports/o2_a/metadata_pages.c) */
    [SET_HIGH_G]        = { "HIGH-G TURN",   "high_g",        PAGE_CONTROL, 3, 1, k_high_g, 0 },     /* (flight.c; this and the next four with MODERN only: settings_modern_only) */
    [SET_MISSILE_CAM]   = { "MISSILE CAMERA", "missile_camera", PAGE_CONTROL, 2, 1, k_off_on, 0 },   /* (missile_cam.c) */
    [SET_SPECIAL_WEAPONS] = { "SPECIAL WEAPONS", "special_weapons", PAGE_CONTROL, 2, 1, k_off_on, 0 },   /* (special_weapons.c) */
    [SET_FLARES]        = { "FLARES",        "flares",        PAGE_CONTROL, 2, 1, k_off_on, 0 },   /* (flares.c) */
    [SET_AUTOLEVEL]     = { "AUTOPILOT",     "autolevel",     PAGE_CONTROL, 2, 1, k_off_on, 0 },   /* (logic/flight.c, player_controls) */
    [SET_PRESSURE]      = { "PRESSURE THROTTLE", "pressure_throttle", PAGE_CONTROL, 2, 0, k_off_on, 0 },   /* (EASY and NORMAL; it was on by itself once, under the key "pressure", which is not read any more) */
    [SET_STICK]         = { "STICK RESPONSE", "stick",        PAGE_CONTROL, 4, 0, k_stick, 0 },      /* (main_loop.c; the menu draws the curve) */
    [SET_RUMBLE]        = { "VIBRATION",     "rumble",        PAGE_CONTROL, 4, RUMBLE_EXTENDED, k_rumble, 0 },   /* (EXTENDED: rumble_more.c) */
    /* GAME */
    [SET_ENEMIES]       = { "ENEMIES",       "enemies",       PAGE_GAME,    2, 1, k_enemies, 0 },   /* (dogfight.c) */
    [SET_WING_PAGE]     = { "WINGMEN PAGE",  "wing_page",     PAGE_GAME,    2, 1, k_off_on, 0 },   /* (wingmen.c) */
    [SET_FIXES]         = { "BUG FIXES",     "fixes",         PAGE_GAME,    2, 1, k_fixes, 0 },
    [SET_FAST_LOADING]  = { "FAST LOADING",  "fast_loading",  PAGE_GAME,    2, 1, k_off_on, 0 },   /* (platform/cd.c) */
    [SET_LANGUAGE_MENU] = { "LANGUAGE MENU", "language_menu", PAGE_GAME,    2, 1, k_off_on, 0 },
    /* on no page */
    [SET_WING_WEAPONS]  = { "WINGMEN WEAPONS", "wing_weapons", PAGE_HIDDEN, 16777216, 0, NULL, 0 },   /* (wingmen.c) */
    [SET_LANGUAGE]      = { "LANGUAGE",      "language",      PAGE_HIDDEN, 16, 0, NULL, 0 },
    [SET_NATIVE_BATCH]  = { "NATIVE BATCH",  "native_batch",  PAGE_HIDDEN, 16777216, 31, NULL, 0 },   /* (+32 to +8388608: older rules back, for comparisons: settings_store.c) */
    [SET_RENDERER_STAGES] = { "RENDERER STAGES", "renderer_stages", PAGE_HIDDEN, 8192, 8191, NULL, 0 },
    [SET_RENDERER_POLICY] = { "RENDERER POLICY", "renderer_policy", PAGE_HIDDEN, 256, 255, NULL, 0 },
    [SET_EMOTION_POOL]  = { "EMOTION POOL",  "emotion_pool",  PAGE_HIDDEN, 16, 15, NULL, 0 },
    [SET_LAYER_RULES]   = { "LAYER RULES",    "layer_rules",     PAGE_HIDDEN, 32, LAYER_DEFAULT, NULL, 0 },
    [SET_RENDER_RECOVERY] = { "RENDER RECOVERY", "render_recovery", PAGE_HIDDEN, 128, 0, NULL, 0 },
    [SET_RENDER_BATCH]  = { "RENDER BATCH",  "render_batch",  PAGE_HIDDEN, 128, 127, NULL, 0 },
    [SET_DRAWPATH]      = { "DRAW PATH",     "drawpath",      PAGE_HIDDEN,  3, 0, NULL, 0 },   /* (debug overlay, runtime/src/gs/gs_core.c) */
    [SET_RESEARCH_AIRCRAFT] = { "RESEARCH AIRCRAFT", "research_aircraft", PAGE_HIDDEN, 256, 0, NULL, 0 },   /* (test and debug builds: mission_load.c) */
    [SET_RESEARCH_SIMULATOR] = { "RESEARCH SIMULATOR", "research_simulator", PAGE_HIDDEN, 2, 0, NULL, 0 },   /* (test and debug builds: account_panels.c) */
    [SET_SPLIT_SCREEN]  = { "SPLIT SCREEN",  "split_screen",  PAGE_HIDDEN, 2, 0, k_off_on, 0 },   /* (docs/MODES.md, "Two players") */
    [SET_RESEARCH_TILES] = { "RESEARCH TILES", "research_tiles", PAGE_HIDDEN, 5, 0, NULL, 0 },   /* (test and debug builds: mission_load.c) */
    [SET_RESEARCH_MISSION] = { "RESEARCH MISSION", "research_mission", PAGE_HIDDEN, 61, 0, NULL, 0 },   /* (test and debug builds: mission_load.c) */
};

int g_setting[SETTING_COUNT];
int g_settings_menu;
int g_settings_dirty;

__attribute__((weak)) void platform_settings_apply(void) {}
__attribute__((weak)) int platform_settings_save(void) { return 0; }
__attribute__((weak)) int aces_format(char *to, int size) { if (size) *to = 0; return 0; }       /* (tests of the renderer have no aces.c) */
__attribute__((weak)) int aces_parse_line(const char *line) { (void)line; return 0; }
/* (game_options.c: the game's own options in the same file; not in the host tests of the renderer) */
__attribute__((weak)) int game_options_parse_line(const char *line) { (void)line; return 0; }
__attribute__((weak)) int game_options_format(char *buf, int size) { (void)buf; (void)size; return 0; }
__attribute__((weak)) int g_pad_port;
__attribute__((weak)) u32 platform_button_pressure(u32 ps1_bit) { (void)ps1_bit; return 255; }
__attribute__((weak)) const char *platform_language_name(int i) { return i == 0 ? "JAPANESE" : NULL; }

bool settings_modern_only(int id)
{
    return id == SET_HIGH_G || id == SET_SPECIAL_WEAPONS || id == SET_FLARES || id == SET_MISSILE_CAM || id == SET_AUTOLEVEL;
}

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
    return aces_parse_line(line) || game_options_parse_line(line);
}

int settings_format(char *buf, int size)
{
    int n = snprintf(buf, (size_t)size, "# Ace Combat 3: Electrosphere Re-Sublimation settings\n"
                                        "# (also changed in game: OPTIONS, GRAPHICS and EXTRAS)\n");
    for (int i = 0; i < SETTING_COUNT && n < size; i++)
        if (i != SET_RESEARCH_MISSION && i != SET_RESEARCH_TILES && i != SET_RESEARCH_AIRCRAFT && i != SET_RESEARCH_SIMULATOR)   /* (a test-only redirect: for the run it was set for, never saved) */
            n += snprintf(buf + n, (size_t)(size - n), "%s=%d\n", k_settings[i].key, g_setting[i]);
    if (n < size) n += aces_format(buf + n, size - n);
    if (n < size) n += game_options_format(buf + n, size - n);
    return n < size ? n : size - 1;
}

void settings_apply(void)
{
    g_widescreen = g_setting[SET_WIDESCREEN];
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

int settings_graphics(void)
{
    bool plain = true, enhanced = true;
    for (int i = 0; i < SETTING_COUNT; i++) {
        if (!k_settings[i].plain) continue;
        plain = plain && g_setting[i] == k_settings[i].plain - 1;
        enhanced = enhanced && g_setting[i] == k_settings[i].def;
    }
    return enhanced ? GRAPHICS_ENHANCED : plain ? GRAPHICS_ORIGINAL : GRAPHICS_CUSTOM;
}

void settings_graphics_set(int preset)
{
    for (int i = 0; i < SETTING_COUNT; i++)
        if (k_settings[i].plain) g_setting[i] = preset == GRAPHICS_ORIGINAL ? k_settings[i].plain - 1 : k_settings[i].def;
    g_settings_dirty = 1;
    settings_apply();
}

void settings_commit(void)
{
    if (g_settings_dirty) settings_save();
}

int settings_save(void)
{
    const int ok = platform_settings_save();
    g_settings_dirty = !ok;
    return ok;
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
