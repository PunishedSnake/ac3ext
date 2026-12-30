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
#include "ac3/layers.h"
#include "ac3/emotion_pool.h"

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
    /* Resources can outlive a settings menu. Change ownership policy
     * only at boot, before opening the disc. */
    static int booted;
    if (!booted) {
        ep_mode = (unsigned)g_setting[SET_EMOTION_POOL];
        ep_stats.stages = (unsigned)g_setting[SET_RENDERER_STAGES];
        ep_stats.policy = (unsigned)g_setting[SET_RENDERER_POLICY];
        booted = 1;
    }
    rt_log("settings: renderer_policy %u\n", ep_stats.policy);
    rt_log("settings: renderer_stages %u\n", ep_stats.stages);
    rt_log("settings: bloom %d shafts %d motion %d\n", g_setting[SET_BLOOM], g_setting[SET_LIGHT_SHAFTS], g_setting[SET_MOTION_BLUR]);
    rt_log("settings: emotion_pool %u\n", ep_mode);
    g_gs_hires = g_setting[SET_HIRES];
    { extern int g_gs_bloom, g_gs_mblur, g_gs_scanlines, g_gs_shafts;   /* (runtime/src/gs/gs_post.c) */
      g_gs_shafts = g_setting[SET_LIGHT_SHAFTS];
      { extern int g_gs_detail; g_gs_detail = g_setting[SET_GROUND_DETAIL]; }
      g_gs_bloom = g_setting[SET_BLOOM]; g_gs_mblur = g_setting[SET_MOTION_BLUR]; g_gs_scanlines = g_setting[SET_SCANLINES]; }
    { extern int g_gs_imgcache; g_gs_imgcache = g_setting[SET_TEXCACHE]; }   /* (runtime/src/gs/gs_imgcache.c) */
    { extern int g_gs_mipmaps; g_gs_mipmaps = g_setting[SET_MIPMAPS]; }   /* (gs_texrep.c) */
    { extern int g_gs_drawpath; g_gs_drawpath = g_setting[SET_DRAWPATH]; }   /* (debug overlay, gs_core.c) */
    /* A/B the same ELF, without changing user-facing quality settings. */
    extern int g_detail_context_cache, g_vu_wide_groups, g_vu_join_local;
    extern int g_near_wide, g_detail_wide, g_detail_neutral, g_vu_material_delta;
    extern int g_land_topology, g_mip_lanes, g_compact_spans, g_land_rules, g_mip_stable, g_land_banks, g_mip_shared, g_material_tables;
    const int layers = g_setting[SET_LAYER_RULES];
    extern int g_layer_clip, g_layer_quads, g_layer_intervals, g_layer_palette_guard;
    g_layer_intervals = g_layer_palette_guard = !!(layers & LAYER_INTERVALS);
    extern int g_layer_particles;
    g_layer_particles = !!(layers & LAYER_PARTICLES);
    extern int g_trail_depth;
    g_trail_depth = !(layers & LAYER_LEGACY_TRAILS);
    g_layer_clip = !!(layers & LAYER_CLIP);
    g_layer_quads = !!(layers & LAYER_QUADS);
    rt_log("settings: layer_rules %d\n", layers);
    const int recovery = g_setting[SET_RENDER_RECOVERY];
    extern int g_land_recovery, g_texture_recovery;
    extern int g_vu_remap;
    g_vu_remap = recovery & 8;
    g_texture_recovery = recovery & 4;
    extern int g_cache_rescue;
    g_cache_rescue = recovery & 16;
    g_land_recovery = recovery & 19;
    rt_log("settings: render_recovery %d\n", recovery);
    const int native = g_setting[SET_NATIVE_BATCH];
    g_mip_lanes = native & 1;
    /* (32, 64: older rules back, for comparisons: 32 the far land's cells
     * and patches, 64 the mip lanes, both as at cd731a4) */
    g_land_rules = !(native & 32);
    g_mip_stable = !(native & 64);
    { extern int g_mip_room; g_mip_room = !(native & 128); }   /* compare to 42b9989's staging and lane policy */
    /* (256: as at 214310b: the far land's banks; 2048 a set of mip levels for each page
     * and palette; 4096 each terrain model's materials numbered on its own;
     * 65536 each packet waits for the one before it and for the blank,
     * gs_core.c; 262144 the fog's palettes copied, gs_fogpal.c;
     * 1048576 the near ground band by band, gpu_hooks.c; 4194304 VU1's tiles
     * by fade first, then by table, far_vu.h;
     * 8388608 the GS packets through the data cache, gs_core.c) */
    g_land_banks = !(native & 256);
    g_mip_shared = !(native & 2048);
    g_material_tables = !(native & 4096);
    { extern int g_packet_queue; g_packet_queue = !(native & 65536); }
    { extern int g_fog_palettes; g_fog_palettes = !(native & 262144); }
    { extern int g_near_at_once; g_near_at_once = !(native & 1048576); }
    { extern int g_vu_table_order; g_vu_table_order = !(native & 4194304); }
    { extern int g_packet_window; g_packet_window = !(native & 8388608); }
    {   /* (512: EDGE SMOOTHING's passes all in one place, 1024: one of them) */
        extern int g_gs_samples, g_samples_test;
        static const int k_samples[3] = { 1, 2, 4 };
        g_gs_samples = k_samples[g_setting[SET_EDGE_SMOOTHING]];
        g_samples_test = native & 1024 ? 2 : !!(native & 512);
        rt_log("settings: edge_smoothing %d frame_rate %d\n", g_setting[SET_EDGE_SMOOTHING], g_setting[SET_FRAME_RATE]);
    }
    g_land_topology = !!(native & 2);
    g_compact_spans = !!(native & 4);
    rt_log("settings: native_batch %d\n", native);
    const int batch = g_setting[SET_RENDER_BATCH];
    g_detail_context_cache = !!(batch & 1);
    g_vu_wide_groups = g_vu_join_local = !!(batch & 2);
    g_near_wide = !!(batch & 4);
    g_detail_wide = !!(batch & 8);
    g_detail_neutral = !!(batch & 16);
    g_vu_material_delta = !!(batch & 32);
    rt_log("settings: render_batch %d smooth_sky %d ground_detail %d dither %d\n",
           batch, g_setting[SET_SMOOTH_SKY], g_setting[SET_GROUND_DETAIL],
           g_setting[SET_DITHER]);
    g_gs_dither = g_setting[SET_DITHER];
    g_gs_output = g_setting[SET_OUTPUT] == 2 ? 3 : g_setting[SET_OUTPUT];   /* (runtime codes: 0 480i, 1 480p, 3 1080i) */
    g_gs_wide = g_setting[SET_WIDESCREEN];
    g_gs_filter = g_setting[SET_FILTER];
    rt_log("settings: texcache %d mipmaps %d\n", g_setting[SET_TEXCACHE], g_setting[SET_MIPMAPS]);
    rt_log("settings: widescreen %d, 480 lines %d, terrain fade %d, view distance %d\n",
           g_setting[SET_WIDESCREEN], g_setting[SET_HIRES], g_setting[SET_TERRAIN_FADE], g_setting[SET_VIEW_DISTANCE]);
}
