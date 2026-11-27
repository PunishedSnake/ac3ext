/* game_vars.h - game state outside guest RAM (generated) */
#ifndef AC3_GAME_VARS_H
#define AC3_GAME_VARS_H

extern bool g_engine_miss;
extern u32 g_engine_miss_fn;
/* std::vector<FarStatic> far_statics_: C++ container, see port.h */
extern s32 g_far_statics_cut;
extern s32 g_far_statics_tr[3];
extern float g_frame_fraction;
extern u32 g_frame_owner;
extern Exact g_fx_centre;
extern bool g_fx_on;
extern double g_fx_ratio;
extern u32 g_fx_word;
extern u32 g_inherited_restart_heading;
extern u32 g_last_covered;
extern bool g_model_depth;
extern Exact g_model_exact[256];
extern bool g_model_exact_on;
extern bool g_model_fx;
extern u32 g_o2x_cursor;
extern u32 g_o2x_scroll;
extern Exact g_patch_exact[8][4];
/* SmoothState* smooth_: C++ container, see port.h */
extern bool g_sun_on_screen;
extern double g_terrain_delta[3];
extern Exact g_terrain_exact[64];
extern bool g_terrain_exact_on;
extern s32 g_terrain_far;
extern u32 g_terrain_kind;
extern s32 g_terrain_near_cut;
extern u32 g_terrain_row;
extern Exact g_terrain_rows_exact[2][32];
extern Exact g_terrain_shared_exact;
extern bool g_terrain_tiles;
extern float g_terrain_widen;
extern int gte_widescreen_on;
extern int g_terrain_fade, gte_terrain_tag, g_view_distance;
extern s32 gte_fog_shift;
void display_terrain_fade(s32 cut);
void display_far_list(u32 ot_entry, const u32 *words, u32 count);
void gte_note_vertex(u32 key, float sx, float sy);
void display_hud_hint(u32 ot_entry, s32 x, s32 y, s32 w, s32 h, s32 squeeze);
extern u32 g_unported_hits;

#endif
