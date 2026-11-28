/*
 * ports/o2_c/aircraft_helpers.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/aircraft_helpers.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_AIRCRAFT_PANEL (0x80112DACu)
#define K_MENU (0x80112DC4u)

#define K_MODEL_MATRIX (0x50)
#define K_MOVE_SPEED (0x74)
#define K_MOVE_REMAINING (0x78)

#define K_YAW (0x7E)
#define K_MODEL_ID (0x9C4)
#define K_PREVIEW_STATE (0x9D5)

/* 80102120 */
u32 o2_aircraft_light_half(u32 matrix)
{
    
    s32 component = 0;
    for (size_t _i1 = 0; _i1 < 6; ++_i1) { const u32 offset = ((const u32[]){0u, 2u, 14u, 4u, 12u, 16u})[_i1]; 
        component = mem_r16s(matrix + offset) >> 1;
        mem_w16(matrix + offset, ((u32)(component)));
     }
    return ((u32)(component));
}

/* 80102564 */
u32 o2_aircraft_materials(void)
{
    
    GUEST_FRAME(frame, 16);
    const u32 colours[] = {
        0x804040, 0x606040, 0x608040, 0x408040, 0x408060,
        0x408080, 0x406080, 0x404080, 0x404060,
        0x849494, 0x90A0A0, 0xACB4B4, 0xB4C4C4,
        0xC8D2D2, 0xD2DCDC, 0xE6F0F0
    };
    const u32 panel = mem_r32(K_AIRCRAFT_PANEL);
    for (u32 colour = 0; colour < 16; ++colour)
        mem_w32(panel + 0x894 + 4 * colour, colours[colour]);
    return panel;
}

/* 80105C20 */
u32 o2_aircraft_timer_draw(u32 packet, u32 extraFormatArg)
{
    
    GUEST_FRAME(frame, 56);
    const u32 panel = mem_r32(K_AIRCRAFT_PANEL);
    if (mem_r32s(panel + K_MODEL_ID) < 0) return packet;
    for (u32 word = 0; word < 8; ++word) gte_ctc2(word, mem_r32(panel + K_MODEL_MATRIX + 4 * word));
    gte_mtc2(0, mem_r32(panel + 0x9BC));
    gte_mtc2(1, mem_r32(panel + 0x9C0));
    gte_op(0x180001u);
    const u32 screen = FRAME_AT(frame, 16);
    mem_w32(screen, gte_mfc2(14));
    mem_w32(FRAME_AT(frame, 24), gte_mfc2(8));
    mem_w32(FRAME_AT(frame, 28), gte_cfc2(31));
    mem_w32(FRAME_AT(frame, 32), ((u32)(((s32)(gte_mfc2(19))) >> 2)));
    o2_text_at(((u32)(mem_r16s(screen) - 10)), ((u32)(mem_r16s(screen + 2))));
    o2_text_rgb(128, 128, 128);
    const s32 seconds = mem_r32s(mem_r32(K_AIRCRAFT_PANEL) + K_MODEL_ID);
    o2_text_printf(0x800CD77Cu, ((u32)(seconds / 60)), ((u32)(seconds % 60)), extraFormatArg);
    return packet;
}

/* 80105D54 */
u32 o2_aircraft_move(void)
{
    
    GUEST_FRAME(frame, 32);
    if (mem_r32s(mem_r32(K_AIRCRAFT_PANEL) + K_MOVE_REMAINING) <= 0) return 0;
    const s32 sine = rsin(mem_r16s(mem_r32(K_AIRCRAFT_PANEL) + K_YAW));
    const s32 dx = wrap_mul(mem_r32s(mem_r32(K_AIRCRAFT_PANEL) + K_MOVE_SPEED), sine) / 4096;
    const s32 cosine = rcos(mem_r16s(mem_r32(K_AIRCRAFT_PANEL) + K_YAW));
    const u32 panel = mem_r32(K_AIRCRAFT_PANEL);
    const s32 dz = wrap_mul(mem_r32s(panel + K_MOVE_SPEED), cosine) / 4096;
    mem_w32(panel + 0x20, mem_r32(panel + 0x20) + ((u32)(dx)));
    mem_w32(panel + K_MOVE_REMAINING, mem_r32(panel + K_MOVE_REMAINING) - 1);
    mem_w32(panel + 0x28, mem_r32(panel + 0x28) + ((u32)(dz)));
    return 1;
}

/* 80106000 */
u32 o2_aircraft_preview_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    mem_w8(mem_r32(K_AIRCRAFT_PANEL) + K_PREVIEW_STATE, 1);
    mem_w32(mem_r32(K_MENU) + 0x50, 0);
    o2_fade_set(1, 1, 0, 120);
    for (u32 flag = 2; flag < 5; ++flag) o2_flag(flag, 0);
    return 0;
}

/* 80102FF0 */
u32 o2_aircraft_markers_move(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 kMarkers = 0x9DC, kType = 2, kRemaining = 4, kSpeed = 8, kHeading = 0x16;
    for (u32 slot = 0; slot < 32; ++slot) {
        const u32 marker = mem_r32(mem_r32(K_AIRCRAFT_PANEL) + kMarkers + 4 * slot);
        if (mem_r16s(marker + kType) != 2 || mem_r16s(marker + kRemaining) <= 0) continue;
        const s32 sine = rsin(mem_r16s(marker + kHeading));
        const s32 dx = wrap_mul(mem_r16s(marker + kSpeed), sine) / 4096;
        const s32 cosine = rcos(mem_r16s(marker + kHeading));
        const s32 dz = wrap_mul(mem_r16s(marker + kSpeed), cosine) / 4096;
        mem_w16(marker + 12, mem_r16(marker + 12) + ((u32)(dx)));
        mem_w16(marker + kRemaining, mem_r16(marker + kRemaining) - 1u);
        mem_w16(marker + 16, mem_r16(marker + 16) + ((u32)(dz)));
    }
    return 0;
}

/* 801030E0 */
u32 o2_aircraft_markers_tick(void)
{
    
    GUEST_FRAME(frame, 24);
    return o2_aircraft_markers_move();
}

/* 80103834 */
u32 o2_aircraft_markers_draw(void)
{
    
    GUEST_FRAME(frame, 24);
    return o2_aircraft_marker_geometry();
}

/* 8010655C */
u32 o2_aircraft_intro(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_voice_control(1, ((u32)(mem_r16s(mem_r32(G_SCENE) + SC_MISSION))));
    o2_aircraft_camera();
    o2_aircraft_markers_draw();
    o2_aircraft_captions_draw();
    mem_w32(mem_r32(K_MENU) + 0x14C, 180);
    const u32 panel = mem_r32(K_AIRCRAFT_PANEL), next = mem_r8(panel + K_PREVIEW_STATE) + 1;
    mem_w8(panel + K_PREVIEW_STATE, next);
    return next;
}

/* 8010673C */
u32 o2_aircraft_outro(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 panel = mem_r32(K_AIRCRAFT_PANEL);
    mem_w8(panel + K_PREVIEW_STATE, mem_r8(panel + K_PREVIEW_STATE) + 1);
    o2_aircraft_camera();
    o2_aircraft_markers_draw();
    return o2_aircraft_captions_draw();
}

/* 80106780 */
u32 o2_aircraft_idle_draw(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_aircraft_camera();
    o2_aircraft_markers_draw();
    return o2_aircraft_captions_draw();
}
