/* game_vars.h - game state outside guest RAM (generated) */
#ifndef AC3_GAME_VARS_H
#define AC3_GAME_VARS_H

extern bool g_engine_miss;
extern u32 g_engine_miss_fn;
extern u32 g_inherited_restart_heading;
extern u32 g_o2x_cursor;
extern u32 g_o2x_scroll;
extern s32 g_terrain_far;
extern u32 g_terrain_kind;
extern s32 g_terrain_near_cut;
extern u32 g_terrain_row;
extern bool g_terrain_tiles;
extern float g_terrain_widen;
extern int g_widescreen;
extern int g_terrain_fade, g_terrain_tag, g_view_distance;
extern s32 g_haze_shift;
void display_terrain_fade(s32 cut);
void display_far_list(u32 ot_entry, const u32 *owner);
void display_hud_hint(u32 ot_entry, s32 x, s32 y, s32 w, s32 h, s32 squeeze);
extern u32 g_unported_hits;

#endif
