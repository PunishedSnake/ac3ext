/*
 * ports/o2_a/screen_adjust.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/screen_adjust.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DIALOG (0x80112DDCu)
#define K_VIEW (0x800BCE48u)
#define K_MENU (0x80112DC4u)

static u32 scene(void)
{ return mem_r32(G_SCENE); }

static u32 view(void)
{ return mem_r32(K_VIEW); }

/* 800DB3F8 */
void o2_alignment_test(void)
{
    
    GUEST_FRAME(frame, 40);
    if (mem_r32(scene() + 300) & 48) {
        o2_fade_set(1, 1, 0, 30); mem_w8(mem_r32(K_DIALOG) + 1, 1);
        o2_group_set(2, 0x1000); sound_play(59);
    }
    mem_w8(mem_r32(K_DIALOG) + 285, 0);
    u32 dialog = mem_r32(K_DIALOG);
    mem_w16(dialog + 266, 60); mem_w16(dialog + 274, 60); mem_w8(dialog + 282, 0);
    const u32 colourTarget = mem_r32(K_DIALOG);
    mem_w16(dialog + 268, 152); mem_w16(dialog + 270, 65); mem_w16(dialog + 272, 152);
    mem_w16(dialog + 276, 320); mem_w16(dialog + 278, 65); mem_w16(dialog + 280, 320);
    mem_w8(colourTarget + 283, 0);
    for (size_t _i1 = 0; _i1 < 4; ++_i1) { const u32 field = ((const u32[]){284u, 286u, 287u, 288u})[_i1]; mem_w8(mem_r32(K_DIALOG) + field, 0); }
    const u16 left[] = {60,72,83,99}, right[] = {65,77,88,104};
    const u8 colours[][3] = {{255,0,0},{0,255,0},{0,0,255},{255,255,255}};
    for (u32 bar = 0; bar < 4; ++bar) {
        if (bar != 0) {
            dialog = mem_r32(K_DIALOG); mem_w8(dialog + 290, colours[bar][0]);
            const u32 greenTarget = mem_r32(K_DIALOG);
            mem_w16(dialog + 266, left[bar]); mem_w16(dialog + 268, 152);
            mem_w16(dialog + 270, right[bar]); mem_w16(dialog + 272, 152);
            mem_w16(dialog + 274, left[bar]); mem_w16(dialog + 276, 320);
            mem_w16(dialog + 278, right[bar]); mem_w16(dialog + 280, 320);
            mem_w8(greenTarget + 291, colours[bar][1]);
            mem_w8(mem_r32(K_DIALOG) + 292, colours[bar][2]);
        } else {
            mem_w8(mem_r32(K_DIALOG) + 290, colours[bar][0]);
            mem_w8(mem_r32(K_DIALOG) + 291, colours[bar][1]);
            mem_w8(mem_r32(K_DIALOG) + 292, colours[bar][2]);
        }
        for (u32 channel = 0; channel < 3; ++channel) mem_w8(mem_r32(K_DIALOG) + 294 + channel, colours[bar][channel]);
        dialog = mem_r32(K_DIALOG);
        const u32 next = o2_poly_g4(dialog + 266, mem_r32(dialog + 8), mem_r32(mem_r32(K_MENU) + 8) + 4);
        mem_w32(mem_r32(K_DIALOG) + 8, next);
    }
}

/* 800DB714 */
void o2_screen_adjust_input(void)
{
    
    GUEST_FRAME(frame, 32);
    bool sounded = false;
    typedef struct Direction {
    u32 button, field, flag;
    s32 bound, delta;
} Direction;
    const Direction directions[] = {{8,8,7,12,1},{4,8,9,-12,-1},{2,12,8,8,1},{1,12,6,0,-1}};
    for (size_t _i2 = 0; _i2 < AC3_COUNT(directions); ++_i2) { __auto_type direction = (directions)[_i2]; 
        bool moved = false;
        if (mem_r32(scene() + 304) & direction.button) {
            const u32 currentView = view(), value = mem_r32(currentView + direction.field);
            const bool within = direction.delta > 0 ? ((s32)(value)) < direction.bound
                                                    : ((s32)(value)) > direction.bound;
            if (within) { mem_w32(currentView + direction.field, value + ((u32)(direction.delta))); moved = true; }
        }
        o2_flag(direction.flag, moved ? 1 : 0);
        if (moved && !sounded) { sound_play(46); sounded = true; }
     }
    u32 state = scene();
    auto finish(void) {
        o2_fade_set(1, 1, 0, 30); mem_w8(mem_r32(K_DIALOG) + 1, 1);
        o2_group_set(0, 3); o2_group_set(2, 0x1000);
        const u32 currentView = view(); mem_w32(currentView, mem_r32(currentView) | 2);
    }
    if ((mem_r32(state + 300) & 16) && !(mem_r32(state + 296) & 0x2F)) {
        finish(); sound_play(60); return;
    }
    state = scene();
    if ((mem_r32(state + 300) & 32) && !(mem_r32(state + 296) & 0x5F)) {
        const u32 dialog = mem_r32(K_DIALOG), currentView = view();
        mem_w32(currentView + 8, ((u32)(mem_r16s(dialog + 262))));
        mem_w32(currentView + 12, ((u32)(mem_r16s(dialog + 264))));
        finish(); sound_play(59); mem_w32(scene() + 300, 0); return;
    }
    state = scene();
    if (mem_r32(state + 292) & 16) {
        if (mem_r16s(state + 104) >= 129) {
            const u32 currentView = view(); mem_w32(currentView + 8, -2); mem_w32(currentView + 12, 0);
        }
        if (mem_r32(scene() + 292) & 16) return;
    }
    if (mem_r16(scene() + 96) & 0x1000) {
        const u32 currentView = view(); mem_w32(currentView + 8, -2); mem_w32(currentView + 12, 0);
        sound_play(48);
    }
}
