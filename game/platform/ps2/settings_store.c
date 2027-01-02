/*
 * platform/ps2/settings_store.c - the Re-Sublimation settings on the PS2:
 * AC3EXT.CFG in the game folder, and the switches of the GS backend and the
 * projection that the settings drive.
 *
 * AC3EXT.CFG holds "key=value" lines (logic/settings.c lists the keys, and
 * logic/game_options.c the game's own options). It is read once at boot and
 * rewritten whenever the settings pages close with a change, and by SAVE in
 * the Mission Simulator; editing it by hand still works. A missing file means
 * defaults, and the screen's shape from the console's own configuration.
 */
#include "logic/port.h"
#include "logic/settings.h"

#include <osd_config.h>
#include <stdio.h>

FILE *storage_open_mode(const char *name, const char *mode);
int storage_read_only(void);
int storage_recover_settings(void);
int storage_save_settings(const char *text, u32 size);
int card_store_read_settings(char *out, u32 max);
int card_store_write_settings(const char *text, u32 size);
void rt_log(const char *fmt, ...);

extern int g_gs_hires, g_gs_dither, g_gs_output, g_gs_wide, g_gs_filter;                     /* runtime/src/gs */

#define CFG_NAME "AC3EXT.CFG"

int g_settings_kept;                    /* there was a file: not the first start */

void settings_load(void)
{
    settings_defaults();
    g_setting[SET_WIDESCREEN] = configGetTvScreenType() == TV_SCREEN_169;
    if (storage_read_only()) {   /* a disc: the card's copy, else the disc's */
        static char text[SETTINGS_TEXT];
        if (card_store_read_settings(text, sizeof text) > 0) {
            for (char *line = text, *end; *line; line = end) {
                end = line;
                while (*end && *end != '\n') end++;
                const char keep = *end;
                *end = 0;
                settings_parse_line(line);
                *end = keep;
                if (*end) end++;
            }
            rt_log("settings: from the memory card (the game runs from a disc)\n");
            g_settings_menu = 1;
            g_settings_kept = 1;
            g_settings_dirty = 0;
            settings_apply();
            return;
        }
    }
    /* (a save that broke off and cannot be finished is no reason to go without the file) */
    if (storage_recover_settings() != 0) rt_log("settings: the last save of " CFG_NAME " could not be finished\n");
    FILE *f = storage_open_mode(CFG_NAME, "r");
    if (f) {
        char line[256];                 /* (a pad's line: 147) */
        while (fgets(line, sizeof line, f))
            settings_parse_line(line);
        fclose(f);
        g_settings_kept = 1;
    }
    g_settings_menu = 1;
    g_settings_dirty = 0;
    settings_apply();
}

int platform_settings_save(void)
{
    static char text[SETTINGS_TEXT];
    const int n = settings_format(text, sizeof text);
    if (storage_read_only()) {
        const int ok = card_store_write_settings(text, (u32)n);
        if (!ok) rt_log("settings: could not write " CFG_NAME " to the memory card in slot 1\n");
        return ok;
    }
    const int ok = storage_save_settings(text, (u32)n);
    if (!ok) rt_log("settings: could not write " CFG_NAME "\n");
    return ok;
}

void platform_settings_apply(void)
{
    rt_log("settings: bloom %d shafts %d motion %d\n", g_setting[SET_BLOOM], g_setting[SET_LIGHT_SHAFTS], g_setting[SET_MOTION_BLUR]);
    g_gs_hires = g_setting[SET_HIRES];
    { extern int g_gs_bloom, g_gs_mblur, g_gs_scanlines, g_gs_shafts;   /* (runtime/src/gs/gs_post.c) */
      g_gs_shafts = g_setting[SET_LIGHT_SHAFTS];
      { extern int g_gs_detail; g_gs_detail = g_setting[SET_GROUND_DETAIL]; }
      g_gs_bloom = g_setting[SET_BLOOM]; g_gs_mblur = g_setting[SET_MOTION_BLUR]; g_gs_scanlines = g_setting[SET_SCANLINES]; }
    { extern int g_gs_mipmaps; g_gs_mipmaps = g_setting[SET_MIPMAPS]; }   /* (gs_texrep.c) */
    { extern int g_gs_drawpath; g_gs_drawpath = g_setting[SET_DRAWPATH]; }   /* (debug overlay, gs_core.c) */
    {
        extern int g_gs_samples;
        static const int k_samples[3] = { 1, 2, 4 };
        g_gs_samples = k_samples[g_setting[SET_EDGE_SMOOTHING]];
    }
    rt_log("settings: edge_smoothing %d frame_rate %d smooth_sky %d ground_detail %d dither %d mipmaps %d\n",
           g_setting[SET_EDGE_SMOOTHING], g_setting[SET_FRAME_RATE], g_setting[SET_SMOOTH_SKY], g_setting[SET_GROUND_DETAIL],
           g_setting[SET_DITHER], g_setting[SET_MIPMAPS]);
    g_gs_dither = g_setting[SET_DITHER];
    g_gs_output = g_setting[SET_OUTPUT] == 2 ? 3 : g_setting[SET_OUTPUT];   /* (runtime codes: 0 480i, 1 480p, 3 1080i) */
    g_gs_wide = g_setting[SET_WIDESCREEN];
    g_gs_filter = g_setting[SET_FILTER];
    rt_log("settings: widescreen %d, 480 lines %d, terrain fade %d, view distance %d\n",
           g_setting[SET_WIDESCREEN], g_setting[SET_HIRES], g_setting[SET_TERRAIN_FADE], g_setting[SET_VIEW_DISTANCE]);
}
