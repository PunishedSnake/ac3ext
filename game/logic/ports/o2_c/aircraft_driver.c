/*
 * ports/o2_c/aircraft_driver.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/aircraft_driver.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/screen_draw.h"

/* 80106A34 */
u32 o2_aircraft_preview_driver(void)
{
    
    GUEST_FRAME(frame, 64);
    const u32 kPanel = 0x80112DACu, kMenu = 0x80112DC4u;
    const u32 panel = mem_r32(kPanel), table = mem_r32(0x80112BE0u + 4 * mem_r8(panel + 0x9D4));
    const u32 callback = mem_r32(table + 4 * mem_r8(panel + 0x9D5));
    switch (callback) {
    case 0x80106000u: o2_aircraft_preview_begin(); break;
    case 0x8010606Cu: o2_aircraft_preview_tick(); break;
    case 0x801062B8u: o2_aircraft_playback_setup(); break;
    case 0x8010655Cu: o2_aircraft_intro(); break;
    case 0x801065C8u: o2_aircraft_playback_tick(); break;
    case 0x8010673Cu: o2_aircraft_outro(); break;
    case 0x80106780u: o2_aircraft_idle_draw(); break;
    default:
        if (callback >= 0x800F0000u && callback < 0x8010A000u) unported(callback, "invalid aircraft preview callback");
        call_by_address(callback, "aircraft preview callback outside o2_c", panel, 0, 0, 0); break;
    }
    if (!mem_r8(mem_r32(kPanel) + 0x9D6)) {
        const u32 menu = mem_r32(kMenu);
        mem_w32(mem_r32(kMenu) + 0x274, o2_aircraft_terrain(mem_r32(menu + 0x274)));
    }
    u32 menu = mem_r32(kMenu);
    mem_w32(mem_r32(kMenu) + 0x274, o2_aircraft_timer_draw(mem_r32(menu + 0x274), 0));
    put_area_at(mem_r32(mem_r32(kMenu) + 0x14), 0x800CD784u);
    const u32 currentPanel = mem_r32(kPanel);
    if (mem_r8(currentPanel + 0x9D4) && mem_r8(currentPanel + 0x9D5)) {
        const s32 centreX = wrap_add(mem_r32s(currentPanel + 32) / 128, 128);
        const s32 centreY = wrap_add(wrap_neg(mem_r32s(currentPanel + 40)) / 128, 128);
        const s32 originX = ((s16)(centreX)) - 128;
        const u32 ot = mem_r32(mem_r32(kMenu) + 0x14);
        const bool closing = mem_r8(currentPanel + 0x9D6) != 0;
        const u32 colours[] = {0xC86038, 0xC86038, 0xFFFFFF, 0xFFFFFF, 0x68D0E8, 0x68D0E8,
                                   0x6850F0, 0x6850F0, 0xD0D090, 0, 0xC86038};
        for (u32 slot = 0; slot < 32; ++slot) {
            const u32 activePanel = mem_r32(kPanel);
            if (!(mem_r32(activePanel + 0x9D0) & (1u << slot))) continue;
            const u32 marker = mem_r32(activePanel + 0x9DC + 4 * slot);
            const s32 icon = mem_r16s(marker);
            if (icon == 9 || icon >= 11) continue;
            if (!closing)
                put_box(ot, 0x60000000u | (icon >= 0 ? colours[icon] : 0u),
                        dr_pt((u32)((mem_r16s(marker + 12) / 128 - originX) / 2 + 275),
                              (u32)wrap_add(wrap_sub(-mem_r16s(marker + 16) / 128, centreY), 292)), dr_pt(3, 6));
        }
        if (!closing) {
            const s32 halfX = ((s16)(centreX)) / 2;
            const u32 run = gr_pos();
            GsPoly *q = dr_poly(0x2C808080u);
            dr_corners(q, (u32)(275 - halfX), (u32)wrap_sub(164, centreY), (u32)(403 - halfX), (u32)wrap_sub(420, centreY));
            dr_image(q, 0, 0, 128, 128, 0x5714, 5);
            dr_put(ot, run);
        }
    }
    put_area_at(mem_r32(mem_r32(kMenu) + 0x14), 0x800CD78Cu);
    const u32 scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 0x12C) & 32) && !(mem_r32(scene + 0x128) & 0x5F)) {
        radio_face(255, 0, 0);
        const u32 entry = mem_r32(mem_r32(kMenu) + 0x16C);
        if (mem_r16s(entry + 0x46) == 2) {
            mem_w16(entry + 0x46, 3); o2_fade_set(1, 0, 0, 0);
        } else {
            o2_hangar_effect2_begin(); o2_fade_set(1, 3, -1, -1);
            menu = mem_r32(kMenu);
            s32 ticks = 29;
            if (!mem_r8(mem_r32(kPanel) + 0x9D4)) {
                const s32 kind = mem_r16s(mem_r32(menu + 0x16C) + 0x46);
                if (!kind) ticks = 0;
                else if (kind == 1) {
                    ticks = wrap_mul(wrap_sub(mem_r32s(menu + 0x1A4), 258), 29) / 64;
                    if (ticks < 0) ticks = 0;
                    if (ticks >= 30) ticks = 29;
                }
            }
            mem_w32(menu + 0x1A4, ticks);
            o2_entry_leave(0, 5); o2_entry_leave(0, 7); sound_play(91); sound_play(59);
        }
        mem_w8(mem_r32(kPanel) + 0x9D6, 2);
    }
    if (mem_r16s(mem_r32(mem_r32(kMenu) + 0x16C) + 0x46) != 3) return 3;
    if (mem_r8(mem_r32(kPanel) + 0x9D6) == 1) {
        o2_voice_control(3, mem_r16s(mem_r32(G_SCENE) + SC_MISSION));
        menu = mem_r32(kMenu); mem_w16(menu + 0x84, 2); mem_w16(menu + 0x86, 0);
    }
    if (mem_r8(mem_r32(kPanel) + 0x9D6) == 2) {
        for (size_t _i1 = 0; _i1 < 3; ++_i1) { const u32 offset = ((const u32[]){0x7Cu, 0x7Du, 0x7Eu})[_i1]; mem_w8(mem_r32(kMenu) + offset, 0); }
        o2_entry_enter(0, 1); o2_voice_control(3, mem_r16s(mem_r32(G_SCENE) + SC_MISSION));
    }
    return o2_aircraft_panel_release();
}
