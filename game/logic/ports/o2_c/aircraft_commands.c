/*
 * ports/o2_c/aircraft_commands.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/aircraft_commands.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_PANEL (0x80112DACu)
#define K_MENU (0x80112DC4u)

#define K_COMMAND (0x9C8)
#define K_MARKER_TABLE (0x9DC)
#define K_CAPTIONS (0xA5C)

#define K_CAPTION_COUNT (0x9CE)
#define K_COMMAND_TABLE (0x80112B9Cu)

/* 80102AA8 */
u32 o2_aircraft_marker_move(void)
{
    
    GUEST_FRAME(frame, 40);
    const u32 panel = mem_r32(K_PANEL), command = mem_r32(panel + K_COMMAND);
    const u32 marker = mem_r32(panel + K_MARKER_TABLE + 4 * mem_r8(command + 3));
    mem_w16(marker + 2, mem_r8(command + 2));
    mem_w16(marker + 4, mem_r16(mem_r32(mem_r32(K_PANEL) + K_COMMAND) + 4));
    mem_w16(marker + 6, mem_r16(mem_r32(mem_r32(K_PANEL) + K_COMMAND) + 4));
    const u32 current = mem_r32(mem_r32(K_PANEL) + K_COMMAND);
    const s32 targetX = (mem_r16s(current + 6) - 128) * 128;
    const s32 targetZ = (mem_r16s(current + 10) - 128) * 128;
    const s32 heading = ratan2_lib(((s16)(targetX)) - mem_r16s(marker + 12), ((s16)(targetZ)) - mem_r16s(marker + 16));
    const s32 dx = ((s16)(targetX - mem_r16(marker + 12)));
    const s32 dz = ((s16)(targetZ - mem_r16(marker + 16)));
    mem_w16(marker + 22, heading);
    const s32 distance = square_root0(wrap_add(wrap_mul(dx, dx), wrap_mul(dz, dz)));
    const s32 duration = mem_r16s(mem_r32(mem_r32(K_PANEL) + K_COMMAND) + 4);
    if (duration == 0) unported(0x80102BB8u, "marker movement division break");
    if (distance == (-2147483647 - 1) && duration == -1)
        unported(0x80102BD0u, "marker movement division overflow break");
    const u32 speed = wrap_div(distance, duration).lo;
    mem_w16(marker + 8, speed);
    return speed;
}

/* 80102BFC */
u32 o2_aircraft_caption_add(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 panel = mem_r32(K_PANEL), slot = mem_r8(panel + K_CAPTION_COUNT);
    mem_w16(panel + 0x9CC, mem_r16(panel + 0x9CC) | (1u << (slot & 31u)));
    const u32 caption = mem_r32(panel + K_CAPTIONS + 4 * slot);
    mem_w8(caption, mem_r8(mem_r32(panel + K_COMMAND) + 4));
    mem_w8(caption + 1, mem_r8(mem_r32(mem_r32(K_PANEL) + K_COMMAND) + 3));
    const u32 current = mem_r32(K_PANEL);
    mem_w8(current + K_CAPTION_COUNT, mem_r8(current + K_CAPTION_COUNT) + 1);
    o2_fade_set(2, 1, 0, 30);
    o2_flag(5, mem_r8(caption));
    if (mem_r8(mem_r32(K_PANEL) + K_CAPTION_COUNT) >= 2) {
        o2_fade_set(3, 1, 0, 30);
        o2_flag(6, mem_r8(caption - 4));
    }
    if (mem_r8(mem_r32(K_PANEL) + K_CAPTION_COUNT) >= 3) {
        o2_fade_set(4, 1, 0, 30);
        o2_flag(7, mem_r8(caption - 8));
    }
    return sound_play(100);
}

/* 80102D1C */
u32 o2_aircraft_wipe_begin(void)
{
    
    const u32 panel = mem_r32(K_PANEL), command = mem_r32(panel + K_COMMAND);
    mem_w32(panel + 0x8C, ((u32)(mem_r16s(command + 4))));
    const u32 height = mem_r16(command + 12);
    mem_w32(panel + 0x88, 0);
    mem_w16(panel + 0x84, height);
    for (u32 buffer = 0; buffer < 2; ++buffer) {
        const u32 packets = mem_r32(mem_r32(K_MENU) + 0x38 + 4 * buffer);
        mem_w16(packets + 0x1274, 32); mem_w16(packets + 0x1276, 300);
        mem_w16(packets + 0x127C, 288); mem_w16(packets + 0x127E, 300);
        mem_w16(packets + 0x1284, 32); mem_w16(packets + 0x128C, 288);
        mem_w16(packets + 0x1286, 300 + 24 * mem_r16s(mem_r32(K_PANEL) + 0x84));
        mem_w16(packets + 0x128E, 300 + 24 * mem_r16s(mem_r32(K_PANEL) + 0x84));
        mem_w8(packets + 0x1278, 0); mem_w8(packets + 0x1280, 255);
        mem_w8(packets + 0x1279, 12 * mem_r16s(mem_r32(K_PANEL) + 0x86));
        mem_w8(packets + 0x1288, 0);
        mem_w8(packets + 0x1281, 12 * mem_r16s(mem_r32(K_PANEL) + 0x86));
        mem_w8(packets + 0x1290, 255);
        mem_w8(packets + 0x1289, 12 * (mem_r16s(mem_r32(K_PANEL) + 0x86) + mem_r16s(mem_r32(K_PANEL) + 0x84)) - 2);
        mem_w8(packets + 0x1291, 12 * (mem_r16s(mem_r32(K_PANEL) + 0x86) + mem_r16s(mem_r32(K_PANEL) + 0x84)) - 2);
    }
    return 0;
}

/* 80102E78 */
u32 o2_aircraft_move_to(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 panel = mem_r32(K_PANEL), command = mem_r32(panel + K_COMMAND);
    mem_w32(panel + 0x78, ((u32)(mem_r16s(command + 4))));
    const s32 dx = wrap_sub((mem_r16s(command + 6) - 128) * 128, mem_r32s(panel + 0x20));
    const s32 dz = wrap_sub((mem_r16s(command + 10) - 128) * 128, mem_r32s(panel + 0x28));
    const s32 distance = square_root0(wrap_add(wrap_mul(dx, dx), wrap_mul(dz, dz)));
    const u32 current = mem_r32(K_PANEL);
    const s32 duration = mem_r32s(current + 0x78);
    if (duration == 0) unported(0x80102F08u, "aircraft movement division break");
    if (distance == (-2147483647 - 1) && duration == -1)
        unported(0x80102F20u, "aircraft movement division overflow break");
    mem_w32(current + 0x74, wrap_div(distance, duration).lo);
    const s32 heading = ratan2_lib(dx, dz);
    mem_w16(mem_r32(K_PANEL) + 0x7E, heading);
    return ((u32)(heading));
}

void o2_aircraft_command(u32 callback, u32 timestamp)
{
    switch (callback) {
        case 0x80102650u: o2_aircraft_material_idle(); break;
        case 0x80102658u: o2_aircraft_marker_add(timestamp); break;
        case 0x80102AA8u: o2_aircraft_marker_move(); break;
        case 0x80102BFCu: o2_aircraft_caption_add(); break;
        case 0x80102D1Cu: o2_aircraft_wipe_begin(); break;
        case 0x80102E78u: o2_aircraft_move_to(); break;
        case 0x80102F5Cu: o2_aircraft_panel_centre(); break;
        case 0x80102F9Cu: o2_aircraft_bounds_apply(); break;
        case 0x80105E18u: o2_aircraft_script_idle(); break;
        case 0x80105E20u: o2_aircraft_script_tick(); break;
        case 0x80106000u: o2_aircraft_preview_begin(); break;
        case 0x8010606Cu: o2_aircraft_preview_tick(); break;
        case 0x801062B8u: o2_aircraft_playback_setup(); break;
        case 0x8010655Cu: o2_aircraft_intro(); break;
        case 0x801065C8u: o2_aircraft_playback_tick(); break;
        case 0x8010673Cu: o2_aircraft_outro(); break;
        case 0x80106780u: o2_aircraft_idle_draw(); break;
        default:
            if (callback >= 0x800F0000u && callback < 0x80110000u)
                unported(callback, "invalid aircraft script callback table entry");
            call_by_address(callback, "aircraft script callback outside o2_c", timestamp, 0, 0, 0);
    }
}

/* 80105E20 */
u32 o2_aircraft_script_tick(void)
{
    
    GUEST_FRAME(frame, 32);
    while (((u32)(mem_r16s(mem_r32(mem_r32(K_PANEL) + K_COMMAND)))) == mem_r32(mem_r32(K_MENU) + 0x50)) {
        const u32 command = mem_r32(mem_r32(K_PANEL) + K_COMMAND);
        o2_aircraft_command(mem_r32(K_COMMAND_TABLE + 4 * mem_r8(command + 2)), ((u32)(mem_r16s(command))));
        const u32 panel = mem_r32(K_PANEL);
        mem_w32(panel + K_COMMAND, mem_r32(panel + K_COMMAND) + 16);
    }
    o2_aircraft_move();
    o2_aircraft_markers_tick();
    const u32 menu = mem_r32(K_MENU), tick = mem_r32(menu + 0x50) + 1;
    mem_w32(menu + 0x50, tick);
    return tick;
}
