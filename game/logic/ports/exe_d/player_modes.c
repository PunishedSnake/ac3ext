/*
 * ports/exe_d/player_modes.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_d/player_modes.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_PLAYER_WEAPONS (0x800BD098u)

#define K_START_KIND (0x800BCE14u)

/* 80073A30 */
void player_mode_second_stage(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 p = mem_r32(G_PLAYER);
    mem_w32(p + 16, 0);
    mem_w32(mem_r32(K_PLAYER_WEAPONS) + 36, 0);
    const u32 kind = mem_r32(K_START_KIND);
    switch (mem_r32(p + 4)) {
    case 8: player_mode_from_carrier(kind ? 1 : 0, 1); break;
    case 256: player_mode_from_refuel(kind != 256 ? 1 : 0, 1); break;
    case 0x4000: player_mode_from_launch(0, 1); break;
    case 0x8000: player_mode_from_launch(1, 1); break;
    case 0x4000000: player_mode_end(1); break;
    default: break;
    }
}

/* 80076338 */
void player_mode_level(void)
{
    
    const u32 p = mem_r32(G_PLAYER);
    const u32 state = mem_r32(p);
    mem_w32(p + 4, 0x200000);
    mem_w32(p + 8, 0);
    mem_w32(p, state | 0x40u);
}

/* 80076408 */
void player_mode_idle(void)
{
    
    const u32 p = mem_r32(G_PLAYER);
    mem_w32(p, 32);
    mem_w32(p + 4, 0x20000000);
    mem_w32(p + 8, 0);
}

/* 80076F04 */
void player_mode_first_stage(void)
{
    
    GUEST_FRAME(f, 24);
    switch (mem_r32(K_START_KIND)) {
    case 0: player_mode_from_carrier(0, 0); break;
    case 1: player_mode_from_carrier(1, 0); break;
    case 2: player_mode_from_refuel(0, 0); break;
    case 3: player_mode_from_refuel(1, 0); break;
    case 4: player_mode_end(0); break;
    case 5: player_mode_from_launch(0, 0); break;
    case 6: player_mode_from_launch(1, 0); break;
    default: break;
    }
}

/* 80077768 */
void view_projection(u32 view, u32 h)
{
    
    GUEST_FRAME(f, 32);
    mem_w16(view + 36, h);
    set_geom_screen(((s32)(h)));
    depth_cue(mem_r16s(view + 40), mem_r16s(view + 42), ((s32)(h)));
}

/* 800777B0 */
bool view_fog(u32 view, s32 near, s32 far, s32 h, u32 table)
{
    
    GUEST_FRAME(f, 40);
    if (far < near) return false;
    if (near < 1000) near = 1000;
    if (near >= 31768) near = 31767;
    if (far < 1000) far = 1000;
    if (far >= 31768) far = 31767;
    fog_table(near, far, table);
    mem_w16(view + 40, ((u32)(near)));
    mem_w16(view + 42, ((u32)(far)));
    if (!h) h = mem_r16s(view + 36);
    view_projection(view, ((u32)(h)));
    return true;
}

/* 800798EC */
void view_fixed(void)
{
    
    GUEST_FRAME(f, 24);
    view_set(mem_r32(mem_r32(G_WORLD) + 40), 4096, mem_r32(mem_r32(G_SLOTS)));
    view_flag(0);
}

/* 8007953C */
void view_follow_player_by_option(void)
{
    
    GUEST_FRAME(f, 24);
    view_follow_player(mem_r8(mem_r32(G_SCENE) + 927));
}
