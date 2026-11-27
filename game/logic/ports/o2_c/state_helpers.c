/*
 * ports/o2_c/state_helpers.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/state_helpers.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 800F60E8 */
void o2_sequence_idle(void)
{  }

/* 800F6CB4 */
void o2_primitive_idle(void)
{  }

/* 800FBC40 */
u32 o2_loader_idle(void)
{  return 0; }

/* 80102650 */
void o2_aircraft_material_idle(void)
{  }

/* 80105E18 */
void o2_aircraft_script_idle(void)
{  }

/* 800FEEE0 */
u32 o2_transition_state(void)
{
    
    const u32 kTransition = 0x8011278Cu;
    return mem_r32(mem_r32(kTransition));
}

/* 800FEEF8 */
u32 o2_transition_duration(u32 ticks)
{
    
    const u32 transition = mem_r32(0x8011278Cu);
    mem_w32(transition + 8, ticks);
    return transition;
}

/* 800FEF08 */
u32 o2_transition_reset(void)
{
    
    const u32 transition = mem_r32(0x8011278Cu);
    mem_w32(transition + 4, 0);
    mem_w32(transition, 0);
    return 1;
}

/* 80100FAC */
u32 o2_hangar_effect3_begin(void)
{
    
    const u32 effects = mem_r32(0x80112DA8u);
    mem_w32(effects + 0x1C, 1);
    mem_w32(effects + 0x28, 0);
    return 1;
}

/* 80100FC4 */
u32 o2_hangar_effect3_exit(void)
{
    
    const u32 effects = mem_r32(0x80112DA8u);
    mem_w32(effects + 0x1C, 3);
    mem_w32(effects + 0x28, 0);
    return 3;
}

/* 800FE564 */
u32 o2_brief_advance(void)
{
    
    const u32 menu = mem_r32(0x80112DC4u);
    const u32 next = mem_r16(menu + 0x86) + 1u;
    mem_w16(menu + 0x86, next);
    return next;
}

/* 800F3EF4 */
u32 o2_text_ordering_table(u32 table)
{
    
    const u32 text = mem_r32(0x80112E00u);
    const u32 kOrderingTable = 0xA8DC, kDefaultTable = 0xA8E0;
    mem_w32(text + kOrderingTable, table == 0xFFFFFFFFu ? mem_r32(text + kDefaultTable) : table);
    return text + 0x8000;
}

/* 800F34F4 */
u32 o2_text_alternate_palette(u32 enabled)
{
    
    const u32 text = mem_r32(0x80112E00u);
    const u32 kBlend = 0xA909, kSemi = 0xA908, kClutY = 0xA8FE, kClutX = 0xA8FC;
    if (enabled) {
        mem_w8(text + kSemi, 1);
        mem_w16(text + kClutY, 21);
        mem_w8(mem_r32(0x80112E00u) + kBlend, 2);
    } else {
        mem_w16(text + kClutY, 19);
        mem_w8(text + kSemi, 0);
    }
    const u32 current = mem_r32(0x80112E00u), textureY = mem_r16(current + 0xA8F6);
    const u32 page = ((mem_r8(current + kBlend) & 3u) << 5) | ((textureY & 0x100u) >> 4)
                     | ((mem_r16(current + 0xA8F4) & 0x3FFu) >> 6) | ((textureY & 0x200u) << 2);
    const u32 clutX = (mem_r16(current + kClutX) >> 4) & 63u;
    mem_w16(current + 0xA8EC, page);
    mem_w16(current + 0xA8EE, (mem_r16(current + kClutY) << 6) | clutX);
    return clutX;
}
