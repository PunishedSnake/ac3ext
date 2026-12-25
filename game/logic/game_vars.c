/* game_vars.c - generated */
#include "logic/port.h"

bool g_engine_miss;
u32 g_engine_miss_fn;
u32 g_inherited_restart_heading;
u32 g_o2x_cursor;
u32 g_o2x_scroll;
s32 g_terrain_far;
s32 g_terrain_near_cut;
float g_terrain_widen;
/* Widescreen option (AC3EXT.CFG) and the projection's current X squeeze (16.16):
 * 0x10000 except while draw_passes draws the 3D world with the option on. */
int g_widescreen;
s32 g_view_squeeze = 0x10000;
/* Tells the renderer which ordering-table entry starts the HUD this frame and
 * where the screen is, so it can squeeze the HUD into the middle (widescreen).
 * The native runtime provides it; elsewhere nothing to do. */
/* Terrain enhancements (AC3EXT.CFG): fade tiles in near the draw distance,
 * view distance in steps of 2x (far_terrain.c). */
int g_terrain_fade;
u16 g_proj_frac[256];
u16 g_model_frac[256];
s32 g_haze_shift;
__attribute__((weak)) void display_far_list(u32 ot_entry, const u32 *owner) { (void)ot_entry; (void)owner; }
__attribute__((weak)) void display_retire_geometry(void) {}
__attribute__((weak)) void photo_storage_ready(void) {}
__attribute__((weak)) FILE *storage_open(const char *name) { (void)name; return NULL; }
__attribute__((weak)) void display_begin_world(u32 ot, u32 buf) { (void)ot; (void)buf; }
__attribute__((weak)) void display_far_written(void) {}
__attribute__((weak)) void display_far_range(const void *p, u32 bytes) { (void)p; (void)bytes; display_far_written(); }
__attribute__((weak)) void display_view_h(s32 h) { (void)h; }
__attribute__((weak)) int display_room_between(void) { return 1; }
__attribute__((weak)) void display_sun(u32 key, s32 x, s32 y, int on) { (void)key; (void)x; (void)y; (void)on; }
__attribute__((weak)) u32 display_texel(u32 tpage, u32 clut, u32 u, u32 v) { (void)tpage; (void)clut; (void)u; (void)v; return 0x808080u; }
__attribute__((weak)) void display_palette(u32 clut, u32 out[16]) { (void)clut; for (int i = 0; i < 16; ++i) out[i] = 0x808080u; }
__attribute__((weak)) u32 display_index4(u32 tpage, u32 u, u32 v) { (void)tpage; (void)u; (void)v; return 1; }
__attribute__((weak)) void display_far_mesh_frame(u32 ot_entry, const FarMeshFrame *f) { (void)ot_entry; (void)f; }
__attribute__((weak)) int display_far_mesh_vu_ok(void) { return 0; }
__attribute__((weak)) void display_far_mesh(u32 ot_entry, const FarMeshVert *vs, u32 nv, const u16 *strips, u32 nstrips)
{ (void)ot_entry; (void)vs; (void)nv; (void)strips; (void)nstrips; }

__attribute__((weak)) void display_hud_hint(u32 ot_entry, s32 x, s32 y, s32 w, s32 h, s32 squeeze)
{
    (void)ot_entry; (void)x; (void)y; (void)w; (void)h; (void)squeeze;
}
u32 g_unported_hits;
PortRegs g_port_regs;

/* the pad as it is (platform/ps2/pad.c), as the photo mode and the replay read it */
u8 g_pad_sticks[4] = { 128, 128, 128, 128 };
u16 g_pad_raw;
