/*
 * logic/settings.h - Re-Sublimation settings (the options added to the game).
 *
 * Every enhancement is a run-time setting: a row in k_settings, shown on one of
 * the extra tabs of the Data Swallow options dialog (ports/o2_a/
 * engine_pages.c) and kept in AC3EXT.CFG in the game folder. The original
 * game's own options (sound, controls, ...) are untouched; these sit next to
 * them.
 *
 * The logic side owns the values and the table. What a value does is up to
 * whoever reads it: settings_apply() copies them into the variables the
 * renderer and the projection read each frame, partly here (logic variables) and
 * partly through platform_settings_apply() (the GS switches of the PS2
 * build). Storage is the platform's too (platform_settings_save()).
 *
 * The reference (host) build never opens the pages: g_settings_menu stays 0
 * there, so the dialog behaves exactly as the original game.
 */
#ifndef AC3_LOGIC_SETTINGS_H
#define AC3_LOGIC_SETTINGS_H

#include "ac3/types.h"

/* One value per setting, in table order. */
enum SettingId {
    SET_WIDESCREEN,      /* 0 4:3, 1 16:9 (anamorphic) */
    SET_HIRES,           /* 0 PS1 resolution, 1 twice the resolution (480 lines) */
    SET_DITHER,          /* 0 no dithering, 1 the PS1's dither pattern where the game asks for it */
    SET_OUTPUT,          /* 0 480i, 1 480p, 2 1080i (component / D-terminal); 720p was dropped */
    SET_FILTER,          /* 0 sharp texels, 1 bilinear filtering for the 3D world */
    SET_TERRAIN_FADE,    /* 0 tiles pop in, 1 tiles fade in at the draw distance */
    SET_VIEW_DISTANCE,   /* 0 original, 1..3: terrain to 2x, 4x, 8x the distance */
    SET_LANGUAGE,        /* index into the installed languages (LANG/LANGS.TXT); chosen at boot */
    SET_LANGUAGE_MENU,   /* 0 boot straight into the chosen language, 1 ask at every boot */
    SET_FAST_LOADING,    /* 0 data comes at the PS1 drive's two times speed, 1 as fast as this console's disc, HDD or USB gives it (platform/cd.c) */
    SET_FIXES,           /* 0 original behaviour, 1 legacy bugs fixed (docs/ENHANCEMENTS.md) */
    SET_PRESSURE,        /* 0 on/off throttle buttons, 1 analog from the DualShock 2's button pressure (EASY, NORMAL) */
    SET_HUD_WIDTH,       /* 16:9 only: the HUD at 4:3 (0), a little wider (1: the radar round), full width (2) */
    SET_HUD_SIZE,        /* 0 all of the screen as the game has it, 1..3 smaller about its middle, for screens that cut the edge off */
    SET_SOUNDTRACK,      /* 0 the disc's music, 1 the 2024 remaster where the game folder has it (platform/ps2/music.c) */
    SET_MENU_MUSIC,      /* 0 Linkage in the menus, 1 Linkage (Sky mix) when the soundtrack has it */
    SET_AUTOLEVEL,       /* 0 off, 1 both rudder buttons (Modern's L1 + R1) invoke Select autopilot (main_loop.c) */
    SET_CONTROLS,        /* 0 the game's layout, 1 Modern (at first): L2/R2 analog brake/throttle, L1/R1 analog rudder, Square pressure map (main_loop.c) */
    SET_HIGH_G,          /* High-G turn as in Ace Combat 7 and 8: 0 off, 1 TYPE A (accelerate + brake and pull), 2 TYPE B (brake and pull) (flight.c) */
    SET_STICK,           /* 0 the game's stick handling, 1 linear, 2 smooth, 3 precise: radial dead zone and response curve (main_loop.c) */
    SET_RUMBLE,          /* 0 off, 1 low, 2 the game's own strength */
    SET_BLOOM,           /* 0 off, 1 soft, 2 strong (runtime/src/gs/gs_post.c) */
    SET_LIGHT_SHAFTS,    /* 0 off, 1 on: rays from the sun past what hides it (gs_post.c) */
    SET_MOTION_BLUR,     /* 0 off, 1 low, 2 high */
    SET_SCANLINES,       /* 0 off, 1 on (480-line pictures) */
    SET_MODEL_DETAIL,    /* models' detail-switch distances: 0 the game's, 1 2x, 2 4x (logic/ports/exe_c/model_prepare.c) */
    SET_TEXCACHE,        /* 0 Pages, 1 Hybrid (old 2 clamps to 1) (runtime/src/gs/gs_imgcache.c) */
    SET_TERRAIN_VARIETY, /* 0 off, 1 colour (macro variation), 2 colour and texture turns (logic/terrain_variety.c) */
    SET_MIPMAPS,         /* 0 off, 1 smaller levels of HD texture pack images (runtime/src/gs/gs_texrep.c) */
    SET_GROUND_DETAIL,   /* 0 off, 1 on: a fine detail texture over the near ground (runtime/src/gs/gs_detail.c) */
    SET_FAR_DETAIL,      /* 0 the far mesh alone past the cut, 1 the game's tiles on VU1 (mipmapped) out to 1.75-2.5x the cut first (logic/ports/exe_a/far_terrain.c) */
    SET_DRAWPATH,        /* (debug, not on a page) 0 off, 1 tint by draw path, 2 by texture source (runtime/src/gs/gs_core.c) */
    SET_SPECIAL_WEAPONS,
    SET_RESEARCH_TILES,  /* (the same) the mission over its ground from TILES.BIN (tile_sets.c) */
    SET_RESEARCH_MISSION,/* (test and debug builds, not on a page) 0 off, n: every mission load loads mission n - 1 (mission_load.c) */
    SET_RESEARCH_AIRCRAFT, /* (the same) the player's aircraft, by its number in the lists (planes.h) */
    SET_RESEARCH_SIMULATOR, /* (test and debug builds, not on a page) 1: the Mission Simulator is open to every pilot (account_panels.c) */
    SET_SMOOTH_SKY,      /* rebalance the two upper dark-sky gradients */
    SET_NATIVE_BATCH,    /* Pages mips, topology, span packing, ordered draws, loading */
    SET_RENDER_BATCH,    /* diagnostic bit mask, see docs/RENDER_CONTRACT.md */
    SET_RENDER_RECOVERY, /* independently qualified renderer changes */
    SET_EDGE_SMOOTHING,  /* the 3D world drawn once, two or four times, a part of a pixel apart, and averaged (gs_samples.c) */
    SET_MISSILE_CAM,     /* 0 off, 1 on: Modern controls, fire held after a launch follows the missile (missile_cam.c) */
    SET_FRAME_RATE,      /* 0 the game's 30 pictures a second, 1 one more between each two in flight (smooth.c) */
    SET_FLARES,          /* 0 off, 1 on: L3 + R3 (flares.c) */
    SET_CLOUDS,          /* 0 the original's flat ones, 1 volumes (clouds.c) */
    SET_VAPOUR,          /* 0 off, 1 on: condensation at the aircraft (vapour.c) */
    SET_ENEMIES,         /* 0 the original's, 1 they fight, by the level (dogfight.c) */
    SET_WING_PAGE,       /* 0 off, 1 on: a mission with wingmen begins with their page (wingmen.c) */
    SET_WING_WEAPONS,    /* reserved for old configurations, no longer applied */
    SET_SPLIT_SCREEN,    /* (on no page yet) 1: two views, one above the other (split.c) */
    SET_LAYER_RULES,     /* diagnostic comparisons, docs/RENDER_CONTRACT.md */
    SET_EMOTION_POOL,    /* boot-only allocator and renderer experiments */
    SET_RENDERER_STAGES, /* independent boot mask for T through Z and AA/AE/AF/AI/AC/AB probes */
    SET_RENDERER_POLICY, /* boot-time refinements with independent rollback */
    SETTING_COUNT
};

/* Tabs of the options dialog's own pages (ports/o2_a/engine_pages.c). */
enum SettingPage {
    PAGE_GRAPHICS,                  /* the preset, and what no preset decides: the screen, the frame rate */
    PAGE_DETAILS,                   /* everything the preset sets, one by one */
    PAGE_SOUND, PAGE_CONTROL, PAGE_GAME,
    SETTING_PAGES,
    PAGE_HIDDEN = SETTING_PAGES     /* stored, not on a page (the language: picked at boot) */
};

typedef struct SettingInfo {
    const char *name;               /* menu label (the game's small font: capitals) */
    const char *key;                /* AC3EXT.CFG key */
    u8 page;                        /* enum SettingPage */
    u32 count;                      /* number of values: 0 .. count - 1 */
    u8 def;                         /* default; for those with a plain value, GRAPHICS ENHANCED */
    const char *const *labels;      /* count labels, or NULL to show the number */
    s8 plain;                       /* 1 + its value with GRAPHICS ORIGINAL; 0: the preset leaves it alone */
} SettingInfo;

/* GRAPHICS, which is no value of its own: what the settings with a plain value
 * add up to. */
enum { RUMBLE_EXTENDED = 3 };     /* SET_RUMBLE */
enum { GRAPHICS_ORIGINAL, GRAPHICS_ENHANCED, GRAPHICS_CUSTOM };
int  settings_graphics(void);
void settings_graphics_set(int preset);
extern const SettingInfo k_settings[SETTING_COUNT];
extern int g_setting[SETTING_COUNT];
extern int g_settings_menu;         /* the pages are available (set by the platform) */
extern int g_settings_dirty;        /* changed since the last save */

void settings_defaults(void);
/* Whether it does something only with CONTROL on MODERN: EASY and NORMAL are the game's own. */
bool settings_modern_only(int id);
/* "key=value" (spaces allowed, '#' starts a comment); 1 if it set something. */
int  settings_parse_line(const char *line);
/* Writes every setting as "key=value\n" lines; returns the length. */
int  settings_format(char *buf, int size);
enum { SETTINGS_TEXT = 3072 };      /* the file at its longest, and some room: 6 lines of 147 with the pads */
/* Sets value v (clamped) and pushes it to the game; marks the settings dirty. */
void settings_set(int id, int v);
/* Pushes every value to the variables the game reads. */
void settings_apply(void);
/* Saves if anything changed (leaving the options pages). */
void settings_commit(void);
/* Saves; 0 if it could not be written. */
int settings_save(void);

/* The game's own options in the same file (game_options.c). */
void game_options_started(void), game_options_keep(void), game_options_pilot_loaded(void), game_options_pilot_saved(void);
int  game_options_parse_line(const char *line), game_options_format(char *buf, int size);
/* The label of a setting's current value. */
const char *settings_label(int id);

/* Platform hooks (weak no-ops in the logic). */
void platform_settings_apply(void);
int platform_settings_save(void);
/* Name of installed language i, or NULL past the last one. */
const char *platform_language_name(int i);
/* How hard a PS1-order button (one PAD_* bit) is pressed, 0-255 (weak: 255 when held). */
u32 platform_button_pressure(u32 ps1_bit);
extern int g_pad_port;                  /* whose it is: 0, 1 */

/* the stick response curve of SET_STICK k (1..3): output 0..4096 for an
 * input 0..4096 past the dead zone (main_loop.c; the menu draws it) */
s32 stick_response(int k, s32 in);
/* input_map updates radar zoom (Modern) and the accelerate + brake
 * chord (Modern) each game tick. */
extern int g_radar_zoom, g_highg_request;
/* High-G turn (flight.c): gains in 1/4096 for the player's pitch
 * authority this tick, and the strain meter 0..4096 */
extern s32 g_highg_gain_p, g_highg_strain;
void highg_reset(void);
extern int g_highg_on, g_highg_stall;

/* the missile camera (missile_cam.c) */
extern int g_missile_cam;
void missile_cam_launched(u32 weapon, u32 owner), missile_cam_hit(u32 weapon, u32 e), missile_cam_split(u32 weapon, u32 part), missile_cam_put_back(void), missile_cam_look(u32 view), missile_cam_reset(void);
void missile_cam_aside(bool aside);     /* the player's own view for a moment (hud_update) */

/* the HUD's X squeeze (16.16) for 16:9, by SET_HUD_WIDTH */
extern const s32 k_hud_squeeze[3];
/* and its size both ways, by SET_HUD_SIZE */
extern const s32 k_hud_sizes[4];

#endif
