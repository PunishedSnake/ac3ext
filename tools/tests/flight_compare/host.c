/* flight_compare/host.c - the devices the game's code calls: none */
#include <stdint.h>
#define NOTHING(name) long name(void); long name(void) { return 0; }
NOTHING(dev_audio_submit) NOTHING(dev_gpu_clear_image) NOTHING(dev_gpu_draw_prim) NOTHING(dev_gpu_get_disp_env)
NOTHING(dev_gpu_get_draw_env) NOTHING(dev_gpu_load_image) NOTHING(dev_gpu_move_image) NOTHING(dev_gpu_put_disp_env)
NOTHING(dev_gpu_put_draw_env) NOTHING(dev_gpu_reset_graph) NOTHING(dev_gpu_set_disp_mask) NOTHING(dev_gpu_store_image)
NOTHING(disc_both) NOTHING(disc_find) NOTHING(disc_follow) NOTHING(disc_note_read) NOTHING(disc_present) NOTHING(disc_read)
NOTHING(disc_sector_count) NOTHING(display_far_land) NOTHING(display_ordered_run) NOTHING(vram_read)
NOTHING(gsb_mip_map_begin) NOTHING(gsb_mip_map_end) NOTHING(gsb_mip_map_quad) NOTHING(gsb_terrain_pages)
NOTHING(display_fog_bands) NOTHING(display_fog_light)
/* (builds before the draw list: no native links) */
NOTHING(display_link) NOTHING(display_links_clear) NOTHING(display_staged_done) NOTHING(display_staged_first)
int32_t display_link_staged(uint32_t node, uint32_t first, uint32_t last);
int32_t display_link_staged(uint32_t node, uint32_t first, uint32_t last) { (void)node; (void)first; (void)last; return -1; }

/* the renderer's switches the game's side asks for (here there is none) */
int g_vu_near_grid = 1, g_vu_table_order = 1;
