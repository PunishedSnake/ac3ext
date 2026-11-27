/*
 * ports/exe_c/restart.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/restart.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_PHASE_KIND (0x800BCEA8u)
#define K_SIN_COS (0x800104ACu)

static u32 ms_of(void)
{ return mem_r32(G_MISSION); }

static u32 world_of(void)
{ return mem_r32(G_WORLD); }

static u32 scene_of(void)
{ return mem_r32(G_SCENE); }

static s32 mission_of(void)
{ return mem_r16s(scene_of() + 908); }

static void scene_or(u32 flags)
{ mem_w32(scene_of(), mem_r32(scene_of()) | flags); }

void restart_setup(void)
{ restart_setup_result(g_inherited_restart_heading); }

/* 8005B654 */
u32 restart_setup_result(u32 inheritedHeading)
{
    
    GUEST_FRAME(frame, 64);
    const u32 placement = FRAME_AT(frame, 0x10);
    const s32 missionId = mission_of();
    const u32 variant = mem_r32(world_of() + 8);
    mem_w8(ms_of() + 40, mem_r8(ms_of() + 37));
    u32 restartFlags = 0;
    bool holdControls = false;
    s32 phaseKind = -1;
    switch (missionId) {
    case 4:
        if (variant == 0) { mem_w32(K_PHASE_KIND, 0); restartFlags = 519; }
        else if (variant == 1) { mem_w32(K_PHASE_KIND, 1); restartFlags = 256; }
        else if (variant == 2) { mem_w32(K_PHASE_KIND, 2); restartFlags = 0x8000; }
        break;
    case 7:
        if (variant == 0) { restartFlags = 8193; holdControls = true; phaseKind = 3; }
        else if (variant == 1) { restartFlags = 0x8000; phaseKind = 4; }
        else if (variant == 2) { restartFlags = 257; phaseKind = 5; }
        break;
    case 9:
        if (variant == 0) { restartFlags = 1024; phaseKind = 6; }
        else if (variant == 1) { restartFlags = 1025; phaseKind = 7; }
        break;
    case 14: restartFlags = 257; phaseKind = 8; break;
    case 24: restartFlags = 1026; phaseKind = 9; break;
    case 25: restartFlags = 258; phaseKind = 10; break;
    case 29:
        if (variant == 0) { restartFlags = 520; phaseKind = 11; }
        else if (variant == 1) { restartFlags = 2051; phaseKind = 12; }
        else if (variant == 2) { restartFlags = 0x8000; phaseKind = 13; }
        break;
    case 31: restartFlags = 16393; holdControls = true; phaseKind = 14; break;
    case 33: restartFlags = 260; phaseKind = 15; break;
    case 34: restartFlags = 8195; holdControls = true; phaseKind = 16; break;
    case 41:
        if (variant == 0) { restartFlags = 8198; holdControls = true; phaseKind = 17; }
        else if (variant == 1) { restartFlags = 261; phaseKind = 18; }
        break;
    case 42: restartFlags = 4096; phaseKind = 19; break;
    case 44:
        if (variant == 0) { restartFlags = 2051; phaseKind = 20; }
        else if (variant == 1) { restartFlags = 523; phaseKind = 21; }
        else if (variant == 2) { restartFlags = 0x8000; phaseKind = 22; }
        break;
    case 50: restartFlags = 8195; holdControls = true; phaseKind = 23; break;
    default: break;
    }
    if (phaseKind >= 0) mem_w32(K_PHASE_KIND, ((u32)(phaseKind)));
    mem_w32(0x800BD058u, restartFlags);
    prompt_reset();
    const u32 missionState = ms_of();
    if (restartFlags & 0x6000u) {
        mem_w8(missionState + 28, 0xFF);
        mem_w32(missionState + 20, 0);
    } else if (restartFlags & 0x8000u) {
        mem_w8(missionState + 28, 0);
    } else {
        mem_w8(missionState + 28, 1);
        mem_w32(missionState + 20, 5400);
    }
    effects_reset();
    message_reset();
    if (!(restartFlags & 0x8000u)) player_start_mode(restartFlags);
    view_start(restartFlags);
    if (holdControls) player_mode_80076DBC();
    else if (restartFlags & 0x8000u) {
        player_mode_800762D0();
        mem_w16(ms_of() + 8, 0);
    } else if (restartFlags & 0x1000u) player_mode_800762B0();
    else player_mode_800762D0();
    scene_or(0x10000000u);
    alert_channels_init();
    radio_face(0, 0, 0);
    if (restartFlags & 0x300u) {
        const u32 startRecord = 0x800B3B94u + 56 * (restartFlags & 0xFFu);
        mem_w32(placement, mem_r32(startRecord));
        mem_w32(placement + 4, mem_r32(startRecord + 4) - 0x1000000u);
        mem_w32(placement + 8, mem_r32(startRecord + 8));
        mem_w16(placement + 16, 0);
        mem_w16(placement + 18, mem_r16(startRecord + 18));
        mem_w16(placement + 20, 0);
        const s32 startDistance = missionId == 33 ? 36864 : 24576;
        const s32 difficulty = mem_r32s(scene_of() + 916);
        u32 heading = inheritedHeading;
        if (difficulty == 0) {
            heading = mem_r16(startRecord + 18) + 0x2000u;
        } else if (difficulty == 1) {
            heading = mem_r16(startRecord + 18) + ((u32)(lib_rand() & 0x3FF)) + 7680u;
        } else if (difficulty >= 2) {
            heading = mem_r16(startRecord + 18) + ((u32)(lib_rand() & 0xFFF)) + 6144u;
            mem_w16(placement + 18, heading - 0x2000u);
        }
        const u32 angleIndex = heading & 0x3FFFu;
        const s32 cosine = mem_r16s(K_SIN_COS + 0x2000 + 2 * angleIndex);
        mem_w32(placement, ((u32)(mem_r32s(placement) + ((startDistance * mem_r16s(K_SIN_COS + 2 * angleIndex)) >> 2))));
        mem_w32(placement + 8, ((u32)(mem_r32s(placement + 8) + ((startDistance * cosine) >> 2))));
    } else if (restartFlags & 0x1C00u) {
        mem_w32(placement, 0);
        mem_w32(placement + 4, ((u32)(-40960000)));
        mem_w32(placement + 8, 0);
        mem_w32(placement + 16, 0);
        mem_w16(placement + 20, 0);
    } else {
        const u32 kSaved = 0x800C79B0u;
        if (mem_r8(0x800BD05Cu)) {
            for (u32 o = 0; o < 24; o += 4) mem_w32(placement + o, mem_r32(kSaved + o));
        } else {
            const u32 player = slot(0);
            mem_w32(placement, mem_r32(player + 8));
            mem_w32(placement + 8, mem_r32(player + 16));
            mem_w32(placement + 12, mem_r32(player + 20));
            mem_w32(placement + 4, ((u32)(-40960000)));
            mem_w16(placement + 16, 0);
            mem_w16(placement + 18, mem_r16(player + 26));
            mem_w16(placement + 20, 0);
            for (u32 o = 0; o < 24; o += 4) mem_w32(kSaved + o, mem_r32(placement + o));
        }
        mem_w8(0x800BD05Cu, mem_r8(0x800BD05Cu) + 1u);
    }
    if (!(restartFlags & 0x6000u)) player_place(placement);
    wingmen_start();
    ground_start_units();
    target_hud_reset();
    return 0;
}
