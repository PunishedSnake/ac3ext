/*
 * platform/ps2/settings_store.c - the Re-Sublimation settings on the PS2:
 * AC3EXT.CFG in the game folder, and the switches of the GS backend and the
 * GTE that the settings drive.
 *
 * AC3EXT.CFG holds "key=value" lines (logic/settings.c lists the keys). It is
 * read once at boot and rewritten whenever the settings pages close with a
 * change; editing it by hand still works. A missing file means defaults.
 */
#include "logic/port.h"
#include "logic/settings.h"

#include <stdio.h>

FILE *storage_open_mode(const char *name, const char *mode);
int storage_read_only(void);
int card_store_read_settings(char *out, u32 max);
int card_store_write_settings(const char *text, u32 size);
void rt_log(const char *fmt, ...);

extern int gte_subpixel_on, gte_note_on, gte_fast_on;   /* platform/gte */
extern int g_gs_depth, g_gs_zbuffer, g_gs_hires, g_gs_perspective, g_gs_dither, g_gs_output, g_gs_wide, g_gs_filter;                     /* runtime/src/gs */

#define CFG_NAME "AC3EXT.CFG"

void settings_load(void)
{
    settings_defaults();
    if (storage_read_only()) {   /* a disc: the card's copy, else the disc's */
        static char text[1024];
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
            g_settings_dirty = 0;
            settings_apply();
            return;
        }
    }
    FILE *f = storage_open_mode(CFG_NAME, "r");
    if (f) {
        char line[96];
        while (fgets(line, sizeof line, f))
            settings_parse_line(line);
        fclose(f);
    }
    g_settings_menu = 1;
    g_settings_dirty = 0;
    settings_apply();
}

void platform_settings_save(void)
{
    char text[1024];
    const int n = settings_format(text, sizeof text);
    if (storage_read_only()) {
        if (!card_store_write_settings(text, (u32)n))
            rt_log("settings: could not write " CFG_NAME " to the memory card in slot 1\n");
        return;
    }
    FILE *f = storage_open_mode(CFG_NAME, "w");
    if (!f || fwrite(text, 1, (size_t)n, f) != (size_t)n)
        rt_log("settings: could not write " CFG_NAME "\n");
    if (f) fclose(f);
}

void platform_settings_apply(void)
{
    gte_subpixel_on = g_setting[SET_SUBPIXEL];
    /* the GTE notes projected vertices for any of the enhancements that use them */
    gte_note_on = g_setting[SET_SUBPIXEL] || g_setting[SET_TERRAIN_FADE] || g_setting[SET_VIEW_DISTANCE];
    gte_fast_on = g_setting[SET_SUBPIXEL];   /* VU0 projection, which keeps the exact fractions */
    g_gs_hires = g_setting[SET_HIRES];
    g_gs_zbuffer = g_setting[SET_ZBUFFER];
    g_gs_perspective = g_setting[SET_PERSPECTIVE];
    g_gs_depth = g_setting[SET_DEPTH];
    { extern int g_gs_bloom, g_gs_mblur, g_gs_scanlines, g_gs_shafts;   /* (runtime/src/gs/gs_post.c) */
      g_gs_shafts = g_setting[SET_LIGHT_SHAFTS];
      { extern int g_gs_detail; g_gs_detail = g_setting[SET_GROUND_DETAIL]; }
      g_gs_bloom = g_setting[SET_BLOOM]; g_gs_mblur = g_setting[SET_MOTION_BLUR]; g_gs_scanlines = g_setting[SET_SCANLINES]; }
    { extern int g_gs_imgcache; g_gs_imgcache = g_setting[SET_TEXCACHE]; }   /* (runtime/src/gs/gs_imgcache.c) */
    { extern int g_gs_mipmaps; g_gs_mipmaps = g_setting[SET_MIPMAPS]; }   /* (gs_texrep.c) */
    { extern int g_gs_z24, g_gs_w32; g_gs_z24 = g_setting[SET_PRECISION] == 1; g_gs_w32 = g_setting[SET_PRECISION] == 2; }   /* (gs_core.c: the 480-line Z24 or W/F map) */
    { extern int g_gs_drawpath; g_gs_drawpath = g_setting[SET_DRAWPATH]; }   /* (debug overlay, gs_core.c) */
    /* A/B the same ELF, without changing user-facing quality settings. */
    extern int g_detail_context_cache, g_vu_wide_groups, g_vu_join_local;
    extern int g_near_wide, g_detail_wide, g_detail_neutral, g_vu_material_delta, g_light_list_cache;
    extern int g_ordered_queue, g_land_topology, g_mip_lanes, g_compact_spans, g_land_rules, g_mip_stable, g_own_depth, g_land_banks, g_second_vu, g_native_patches, g_mip_shared, g_material_tables, g_draw_list;
    const int recovery = g_setting[SET_RENDER_RECOVERY];
    extern int g_land_recovery, g_texture_recovery;
    extern int g_vu_remap, g_native_images;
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
    /* (128, 256: as at 214310b: 128 depths of staged polygons by screen
     * position and the water's far patches behind the land, 256 the far
     * land's banks; 512 the terrain's second view on the EE; 1024 the
     * subdivided ground as packets; 2048 a set of mip levels for each page
     * and palette; 4096 each terrain model's materials numbered on its own;
     * 8192 image transfers and palette uploads word by word through the
     * GP0 parser unless render_recovery has 64; 16384 the flight's ordering
     * table and packets in guest RAM, gpu/draw_list.c; 32768 the ground
     * around the camera cut up by the EE, vu1_clip.vsm; 65536 each packet
     * waits for the one before it and for the blank, gs_core.c; 131072 the
     * sound uploads waited for, spu2.c; 262144 the fog's palettes copied,
     * gs_fogpal.c; 524288 clouds and flecks as polygons, gs_polygon.c;
     * 1048576 the near ground band by band, gpu_hooks.c; 2097152 the models'
     * lists through the GTE's registers, model_native.c; 4194304 VU1's tiles
     * by fade first, then by table, far_vu.h;
     * 8388608 the GS packets through the data cache, gs_core.c) */
    { extern int gte_own_depth; g_own_depth = gte_own_depth = !(native & 128); }
    g_land_banks = !(native & 256);
    g_second_vu = !(native & 512);
    g_native_patches = !(native & 1024);
    g_mip_shared = !(native & 2048);
    g_material_tables = !(native & 4096);
    g_draw_list = !(native & 16384);
    { extern int g_near_clip; g_near_clip = !(native & 32768); }
    { extern int g_packet_queue; g_packet_queue = !(native & 65536); }
    { extern int g_sound_queue; g_sound_queue = !(native & 131072); }
    { extern int g_fog_palettes; g_fog_palettes = !(native & 262144); }
    { extern int g_world_quads_on; g_world_quads_on = !(native & 524288); }
    { extern int g_near_at_once; g_near_at_once = !(native & 1048576); }
    { extern int g_model_native_list; g_model_native_list = !(native & 2097152); }
    { extern int g_vu_table_order; g_vu_table_order = !(native & 4194304); }
    { extern int g_packet_window; g_packet_window = !(native & 8388608); }
    g_native_images = (recovery & 64) || !(native & 8192);
    g_land_topology = !!(native & 2);
    g_ordered_queue = !!(native & 8);
    g_compact_spans = !!(native & 4);
    rt_log("settings: native_batch %d\n", native);
    const int batch = g_setting[SET_RENDER_BATCH];
    g_detail_context_cache = !!(batch & 1);
    g_vu_wide_groups = g_vu_join_local = !!(batch & 2);
    g_near_wide = !!(batch & 4);
    g_detail_wide = !!(batch & 8);
    g_detail_neutral = !!(batch & 16);
    g_vu_material_delta = !!(batch & 32);
    g_light_list_cache = !!(batch & 64);
    rt_log("settings: render_batch %d smooth_sky %d ground_detail %d precision %d dither %d\n",
           batch, g_setting[SET_SMOOTH_SKY], g_setting[SET_GROUND_DETAIL],
           g_setting[SET_PRECISION], g_setting[SET_DITHER]);
    g_gs_dither = g_setting[SET_DITHER];
    g_gs_output = g_setting[SET_OUTPUT] == 2 ? 3 : g_setting[SET_OUTPUT];   /* (runtime codes: 0 480i, 1 480p, 3 1080i) */
    g_gs_wide = g_setting[SET_WIDESCREEN];
    g_gs_filter = g_setting[SET_FILTER];
    rt_log("settings: texcache %d mipmaps %d\n", g_setting[SET_TEXCACHE], g_setting[SET_MIPMAPS]);
    rt_log("settings: widescreen %d, 480 lines %d, sub-pixel %d, Z buffer %d, terrain fade %d, view distance %d\n",
           g_setting[SET_WIDESCREEN], g_setting[SET_HIRES], g_setting[SET_SUBPIXEL], g_setting[SET_ZBUFFER],
           g_setting[SET_TERRAIN_FADE], g_setting[SET_VIEW_DISTANCE]);
}
