/*
 * o2_screens.c - translated from upstream AC3-decomp engine/sim/game/o2_screens.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/screen_draw.h"

#define K_O (0x80112DC4u)

#define K_SCR (0x80112DB4u)

#define K_Q_ADDR (0x80112DC0u)

/* 800DE79C */
void o2_prims_setup(void)
{
    
    GUEST_FRAME(f, 8);
    {
        u32 q = mem_r32(K_Q_ADDR);
        for (u32 i = 0; i < 32; ++i, q += 4) {
            mem_w32(q + 0xF0, 0);
            mem_w32(q + 0x70, 0);
        }
    }
    const u32 q = mem_r32(K_Q_ADDR);
    const u32 flags = mem_r32(q + 0x5C);
    mem_w16(q + 0x170, 0);
    mem_w16(q + 0x172, 0);
    mem_w8(flags + 2, 0);
}

/* 800DE924 */
void o2_screens_setup(void)
{
    
    GUEST_FRAME(f, 0x20);
    mem_w32(K_Q_ADDR, mem_alloc(0x5718));
    for (u32 k = 0; k < 3; ++k) {
        const u32 a = mem_alloc(0xD8);
        mem_w32(mem_r32(K_Q_ADDR) + 4 * k + 0x20, a);
        const u32 b = mem_alloc(0x48);
        const u32 v1 = mem_r32(K_Q_ADDR) + 4 * k;
        mem_w32(v1 + 0x2C, b);
        for (u32 i = 0; i < 18; ++i) {
            mem_w16(mem_r32(v1 + 0x20) + 12 * i, 0);
            mem_w16(mem_r32(v1 + 0x20) + 12 * i + 2, 0);
        }
    }
    for (u32 k = 0; k < 2; ++k) {
        const u32 a = mem_alloc(0x40);
        mem_w32(mem_r32(K_Q_ADDR) + 4 * k + 0x14, a);
    }
    const u32 o = mem_r32(K_O), q = mem_r32(K_Q_ADDR);
    mem_w32(q + 0x60, 0);
    mem_w16(o + 0x184, 0x30);
    mem_w16(o + 0x188, 0x56);
    mem_w16(o + 0x18C, 0x7C);
    mem_w16(o + 0x186, 0x83);
    mem_w16(o + 0x18A, 0x58);
    mem_w16(o + 0x18E, 0x83);
    mem_w16(o + 0x190, 0xA2);
    mem_w16(o + 0x192, 0x58);
    for (u32 i = 0; i < 4; ++i) {
        mem_w16(o + 0x194 + 2 * i, 0xE00);
        mem_w16(o + 0x19C + 2 * i, 0);
    }
    const u32 q2 = mem_r32(K_Q_ADDR);
    mem_w32(q2 + 0x3C, q2 + 0x40);
    mem_w16(q2 + 0x40 + 0xE, 1);
    mem_w16(mem_r32(q2 + 0x3C) + 0xA, 0);
    mem_w32(mem_r32(K_Q_ADDR) + 0x50, mem_alloc(0x20));
    mem_w32(mem_r32(K_Q_ADDR) + 0x58, mem_alloc(0x20));
    mem_w32(mem_r32(K_Q_ADDR) + 0x54, mem_alloc(0x20));
    const u32 q3 = mem_r32(K_Q_ADDR);
    for (u32 i = 0; i < 16; ++i) {
        mem_w16(mem_r32(q3 + 0x50) + 2 * i, 0);
        mem_w16(mem_r32(q3 + 0x58) + 2 * i, 0);
        mem_w16(mem_r32(q3 + 0x54) + 2 * i, 0);
    }
    mem_w32(mem_r32(K_Q_ADDR) + 0x5C, mem_alloc(0x40));
    for (u32 i = 0; i < 64; ++i) mem_w8(mem_r32(mem_r32(K_Q_ADDR) + 0x5C) + i, 0);
    o2_prims_setup();
    mem_w32(mem_r32(K_Q_ADDR) + 0x1C, 0);
}

/* 800DE908 */
void o2_set_scripts(u32 table, u32 g)
{
    
    mem_w32(mem_r32(K_O) + 4 * (g & 0xFF) + 0x160, table);
}

/* 800DEB5C */
void o2_entry_set(u32 g, u32 i, u32 a, u32 x, u32 y, u32 z)
{
    
    const u32 group = mem_r32(K_O) + 4 * g;
    mem_w16(mem_r32(group + 0x16C) + 12 * i + 0xA, a);
    mem_w16(mem_r32(group + 0x16C) + 12 * i + 4, x);
    mem_w16(mem_r32(group + 0x16C) + 12 * i + 6, y);
    mem_w16(mem_r32(group + 0x16C) + 12 * i + 8, z);
}

/* 800DECA8 */
void o2_entry_reset(u32 g, u32 i)
{
    
    GUEST_FRAME(f, 0x20);
    mem_w32(FRAME_AT(f, 0x10), 0);
    mem_w32(FRAME_AT(f, 0x14), 0);
    o2_entry_set(g, i, 1, 0, 0, 0);
}

/* 800DEDF0 */
void o2_group_set(u32 g, u32 bits)
{
    
    mem_w32(mem_r32(K_O) + 4 * g + 0x178, bits);
}

/* 800DEE08 */
u32 o2_fade_set(u32 i, u32 state, s32 value, s32 end)
{
    
    const u32 q = mem_r32(K_Q_ADDR);
    u32 target = mem_r32(q + 0x58) + 2 * i;
    mem_w16(target, state);
    if (end >= 0) { target = mem_r32(q + 0x54) + 2 * i; mem_w16(target, ((u32)(end))); }
    if (value >= 0) { target = mem_r32(mem_r32(K_Q_ADDR) + 0x50) + 2 * i; mem_w16(target, ((u32)(value))); }
    return target;
}

/* 800DEE84 */
s32 o2_fade_state(u32 i)
{
    
    return mem_r16s(mem_r32(mem_r32(K_Q_ADDR) + 0x58) + 2 * i);
}

/* 800DEECC */
void o2_fades(void)
{
    
    const u32 q = mem_r32(K_Q_ADDR);
    for (u32 i = 0; i < 16; ++i) {
        const u32 st = mem_r32(q + 0x58) + 2 * i;
        if (mem_r16(st) == 1) {
            const u32 v = mem_r32(q + 0x50) + 2 * i;
            if (mem_r16s(v) >= mem_r16s(mem_r32(q + 0x54) + 2 * i)) mem_w16(st, 2);
            else mem_w16(v, mem_r16(v) + 1);
        }
        const u32 st2 = mem_r32(q + 0x58) + 2 * i;
        if (mem_r16(st2) == 3) {
            const u32 v = mem_r32(q + 0x50) + 2 * i;
            if (mem_r16s(v) <= 0) mem_w16(st2, 0);
            else mem_w16(v, mem_r16(v) - 1);
        }
    }
}

/* 800DEF94 */
void o2_flag(u32 i, u32 v)
{
    
    mem_w8(mem_r32(mem_r32(K_Q_ADDR) + 0x5C) + i, v);
}

/* The simulator's main menu has two choices more here, Free Flight and
 * Options. The game's own script draws all of it: its images for the menu's
 * four circles, their labels and the title in the corner are each kept for one
 * value of flag 44 (1..4 a choice of the campaign's, 5..8 its screen open; 9
 * and 10 the simulator's two, with the other two circles dark). So each circle
 * takes the value whose images show what it should: the third and the fourth
 * one the campaign's. The third one's label and title are the campaign's too:
 * o2x_free_flight_label writes others where they would be. The Mission Builder
 * is a fifth choice with none of the circles: a button of its own beside them
 * (builder_page.c). */
static s32 menu_value(s32 x, s32 v)
{
    const s32 chosen = v == 9 ? 1 : v == 10 ? 2 : v == O2_SIM_FREE_FLIGHT ? 3 : v == O2_SIM_OPTIONS ? 4 : v == O2_SIM_BUILDER ? 5 : 0;
    const s32 open = v == O2_SIM_FREE_FLIGHT_OPEN ? 7 : v == O2_SIM_OPTIONS_OPEN ? 8 : v == O2_SIM_BUILDER_OPEN ? 9 : v == 5 ? 5 : 0;
    if (x == 20 || x == 48 || x == 32) return chosen == 1 || chosen == 2 ? v : chosen ? 10 : open > 5 ? 8 : v;       /* Mission */
    if (x == 58 || x == 86 || x == 70 || x == 71) return chosen == 1 || chosen == 2 ? v : chosen ? 9 : open > 5 ? 5 : v;       /* Title */
    if (x == 108) return chosen ? 1 : open == 7 ? 7 : open ? 6 : v;                                                  /* (its label: there is none for 5) */
    if (x == 96 || x == 124) return chosen ? (chosen == 3 ? 3 : 1) : open == 7 ? 7 : open ? 5 : v;                    /* Free Flight */
    if (x == 134 || x == 162 || x == 146) return chosen ? (chosen == 4 ? 4 : 1) : open == 8 ? 8 : open ? 6 : v;       /* Options */
    /* the title in the corner: the builder has Free Flight's place, and its own words (free_flight_page.c) */
    return chosen == 1 || chosen == 2 ? v : chosen ? (chosen == 5 ? 3 : chosen) : open > 5 ? (open == 9 ? 7 : open) : v;
}

bool o2_op_on(u32 a, u32 at)
{
    const s32 fl = mem_r16s(a + at);
    if (!fl) return true;
    s32 v = ((s32)(mem_r8(mem_r32(mem_r32(K_Q_ADDR) + 0x5C) + ((u32)(fl)))));
    if (fl == 44 && (mem_r32(mem_r32(G_SCENE) + 0x96C) & 0x10u)) v = menu_value(mem_r16s(a), v);
    return mem_r16s(a + at + 2) == v;
}

u32 o2_op_slot(u32 ot)
{
    return ot + 4u * ((u32)(mem_r16s(mem_r32(mem_r32(K_Q_ADDR) + 0x3C) + 0xE)));
}

/* 800DEFEC */
bool o2_clip(void)
{
    const u32 c = mem_r32(mem_r32(K_Q_ADDR) + 0x3C);
    switch (mem_r16s(c + 0xA)) {
    case 0:  return true;
    case 1: return o2_clip_wipe();
    case 4: return o2_clip_ease(true);
    case 5: return o2_clip_ease(false);
    default: {
        const u32 fn = mem_r32(0x8010AEACu + 4u * ((u32)(mem_r16s(c + 0xA))));
        u32 out = 0;
        out = call_by_address(fn, "a clip function of overlay 2", 0, 0, 0, 0);
        return out != 0;
    }
    }
}

/* 800DEFF4 */
bool o2_clip_wipe(void)
{
    
    GUEST_FRAME(f, 8);
    const u32 q0 = mem_r32(K_Q_ADDR);
    const u32 c0 = mem_r32(q0 + 0x3C);
    const s32 v = mem_r16s(mem_r32(q0 + 0x50) + 2u * ((u32)(mem_r16s(c0 + 0xC))));
    mem_w32(FRAME_AT(f, 0), mem_r16(c0 + 4) | (((u32)(mem_r16s(c0 + 6))) << 16));
    mem_w32(FRAME_AT(f, 4), mem_r16(c0 + 8));
    const u32 c = c0;
    const s32 st = mem_r16s(mem_r32(q0 + 0x58) + 2u * ((u32)(mem_r16s(c + 0xC))));
    const u32 q = mem_r32(K_SCR);
    if (st == 0) return false;
    if (st == 2) return true;
    const s32 t0 = mem_r16s(FRAME_AT(f, 0));
    if (v < t0) return false;
    const s32 t1 = mem_r16s(FRAME_AT(f, 2));
    if (v < t1) {
        mem_w16(q, mem_r16(c) + ((u32)(((mem_r16s(q) - mem_r16s(c)) * (v - t0)) / (t1 - t0))));
        const u32 c2 = mem_r32(mem_r32(K_Q_ADDR) + 0x3C);
        const s32 dy = mem_r16s(q + 2) - mem_r16s(c2 + 2);
        const s32 ady = dy < 0 ? -dy : dy;
        if (!ady) {
            unported(0x800DF134u, "screen wipe division by zero");
            return false;
        }
        mem_w16(q + 2, mem_r16(c2 + 2) + ((u32)(dy / ady)));
        mem_w16(q + 4, ((u32)((mem_r16s(q + 4) * (v - t0)) / (t1 - t0))));
        mem_w16(q + 6, 2);
        return true;
    }
    const s32 t2 = mem_r16s(FRAME_AT(f, 4));
    if (!(v < t2)) return true;
    mem_w16(q + 2, mem_r16(c + 2) + ((u32)(((mem_r16s(q + 2) - mem_r16s(c + 2)) * (v - t1)) / (t2 - t1))));
    mem_w16(q + 6, ((u32)((mem_r16s(q + 6) * (v - t1)) / (t2 - t1))));
    return true;
}

/* 800DF5D8 */
bool o2_clip_ease(bool quad)
{

    GUEST_FRAME(f, 8);
    const u32 q0 = mem_r32(K_Q_ADDR);
    const u32 c = mem_r32(q0 + 0x3C);
    const s32 v = mem_r16s(mem_r32(q0 + 0x50) + 2u * ((u32)(mem_r16s(c + 0xC))));
    mem_w32(FRAME_AT(f, 0), mem_r16(c + 4) | (((u32)(mem_r16s(c + 6))) << 16));
    mem_w32(FRAME_AT(f, 4), mem_r16(c + 8));
    const u32 q = mem_r32(K_SCR);
    const s32 st = mem_r16(mem_r32(mem_r32(K_Q_ADDR) + 0x58) + 2u * ((u32)(mem_r16s(c + 0xC))));
    if (!st) return false;
    if (st == 2) return true;
    const s32 t0 = mem_r16s(FRAME_AT(f, 0)), t1 = mem_r16s(FRAME_AT(f, 2));
    if (v < t0) return false;
    if (!(v < t1)) return true;
    if (quad) {
        const s32 d = (t1 - v) * (t1 - v), dd = (t1 - t0) * (t1 - t0);
        mem_w16(q, mem_r16(q) + ((u32)((mem_r16s(c) * d) / dd)));
        mem_w16(q + 2, mem_r16(q + 2) + ((u32)((mem_r16s(mem_r32(mem_r32(K_Q_ADDR) + 0x3C) + 2) * d) / dd)));
    } else {
        mem_w16(q, mem_r16(q) + ((u32)((mem_r16s(c) * (t1 - v)) / (t1 - t0))));
        mem_w16(q + 2, mem_r16(q + 2) + ((u32)((mem_r16s(mem_r32(mem_r32(K_Q_ADDR) + 0x3C) + 2) * (t1 - v)) / (t1 - t0))));
    }
    return true;
}

static bool s_levels;                   /* the page of the simulator's levels (cinematic_textures.c) */

/* 800DF760 */
u32 o2_op(u32 op, u32 a, u32 ot, u32 e, u32 inheritedScale)
{
    void rect_in(u32 x, u32 wh) {
        const u32 q = mem_r32(K_SCR);
        mem_w32(q, dr_pt_at(a + x));
        mem_w32(q + 4, dr_pt_at(a + wh));
    }
    u32 xy(s32 dx, s32 dy) {
        const u32 q = mem_r32(K_SCR);
        if (s_levels) dy += o2x_level_move(mem_r16s(a), mem_r16s(a + 2));
        return dr_pt((u32)(mem_r16s(q) + mem_r16s(e + 4) + dx), (u32)(mem_r16s(q + 2) + mem_r16s(e + 6) + dy));
    }
    if (s_levels && op < 2) o2x_level_again(op, a, o2_op_slot(ot));
    switch (op) {
    case 0:
        if (!o2_op_on(a, 0xC)) return a + 20;
        rect_in(0, 4);
        if (o2_clip()) screen_box(o2_op_slot(ot), a, xy(0, 0), dr_pt_at(mem_r32(K_SCR) + 4));
        return a + 20;
    case 1:
        if (!o2_op_on(a, 0x14)) return a + 0x1C;
        rect_in(0, 0x10);
        if (mem_r16(a + 0x14) == 44 && o2x_free_flight_label(mem_r16s(a), xy(0, 0))) return a + 0x1C;
        if (o2_clip()) screen_sprite(o2_op_slot(ot), a, xy(0, 0));
        return a + 0x1C;
    case 2:
        screen_blend(o2_op_slot(ot), a);
        return a + 12;
    case 3: {
        if (!o2_op_on(a, 0x18)) return a + 0x20;
        rect_in(0, 0x14);
        if (!o2_clip()) return a + 0x20;
        const u32 depth = mem_r8(a + 0x1E), q = mem_r32(K_SCR);
        const s32 w = mem_r16s(q + 4), h = mem_r16s(q + 6);
        screen_image(o2_op_slot(ot), a, depth == 0 ? 4 : depth == 1 ? 2 : (s32)inheritedScale,
                     (const u32[4]){ xy(0, 0), xy(w, 0), xy(0, h), xy(w, h) });
        return a + 0x20;
    }
    case 4:
        return a + 16;
    case 5:
        mem_w32(mem_r32(K_Q_ADDR) + 0x3C, a);
        return a + 16;
    case 6: return o2_line_command(a, ot, e);
    case 8: o2_markers(); return 0;
    case 7: case 9: case 10: case 11:
        return 0x800E11E4u;
    default:
        return call_by_address(mem_r32(0x8010AEC4u + 4 * op), "a screen command of overlay 2", a, ot, e, 0);
    }
}

/* 800E1B48 */
void o2_markers(void)
{
    
    const u32 ot = mem_r32(mem_r32(K_O) + 8);
    for (u32 i = 0; i < 4; ++i) {
        const u32 o = mem_r32(K_O);
        if (i == mem_r8(o + 0x7E)) {
            const u32 s = mem_r16(o + 2 * i + 0x19C);
            if (s < 0x80) mem_w16(o + 2 * i + 0x19C, s + 1);
        } else {
            if (mem_r16s(o + 2 * i + 0x19C) > 0) mem_w16(o + 2 * i + 0x19C, mem_r16(o + 2 * i + 0x19C) - 1);
            const u32 o2 = mem_r32(K_O);
            if (mem_r16(o2 + 2 * i + 0x19C) == 5) mem_w16(o2 + 2 * i + 0x194, mem_r16(o2 + 2 * i + 0x194) - 32);
            const u32 o3 = mem_r32(K_O);
            if (mem_r16s(o3 + 2 * i + 0x19C) < 5) mem_w16(o3 + 2 * i + 0x19C, 0);
        }
        const u32 ob = mem_r32(K_O);
        mem_w16(ob + 2 * i + 0x194, mem_r16(ob + 2 * i + 0x194) + mem_r16(ob + 2 * i + 0x19C));
        const u32 o4 = mem_r32(K_O);
        const s32 ang = mem_r16s(o4 + 2 * i + 0x194);
        const u32 x = mem_r16(o4 + 4 * i + 0x184), y = mem_r16(o4 + 4 * i + 0x186);
        const u32 el = mem_r32(o4 + 0x16C);
        const u32 ex = mem_r16(el + 0x10), ey = mem_r16(el + 0x12);
        const s32 a0 = ang - 128, a1 = ang + 128;
        const u32 at_x = x + ex, at_y = y + ey, run = gr_pos();
        GsPoly *mark = dr_poly(0x28000000u);
        dr_xy4(mark, dr_pt((u32)(22 * rcos(a0) / 4096) + at_x, (u32)(40 * rsin(a0) / 4096) + at_y),
               dr_pt((u32)(22 * rcos(a1) / 4096) + at_x, (u32)(40 * rsin(a1) / 4096) + at_y),
               dr_pt((u32)(18 * rcos(a0) / 4096) + at_x, (u32)(29 * rsin(a0) / 4096) + at_y),
               dr_pt((u32)(18 * rcos(a1) / 4096) + at_x, (u32)(29 * rsin(a1) / 4096) + at_y));
        dr_put(ot + 4u * ((u32)(mem_r16s(mem_r32(mem_r32(K_Q_ADDR) + 0x3C) + 0xE))), run);
    }
}

/* 800E08D4 */
void o2_entry_motion(u32 i)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 e = mem_r32(mem_r32(K_O) + 0x16C) + 12 * i;
    s16 h(u32 off) { return mem_r16s(e + off); }
    void set(u32 off, s32 v) { mem_w16(e + off, ((u32)(v))); }
    void settle_up(void) {
        if (h(8) < 0) set(8, h(8) + 1);
        if (!mem_r16(e + 8)) set(0xA, 1);
    }
    switch (i) {
    case 0: return;
    case 1: o2_slide_screen_side(i); return;
    case 5: o2_slide_screen_top(i); return;
    case 7: o2_slide_screen_bottom(i); return;
    case 11: {
        const s32 st = h(0xA);
        if (st == 2) {
            set(4, h(4) + h(8));
            set(8, h(8) + 1);
            if (h(8) >= 26) set(0xA, 3);
        } else if (st == 0) {
            set(4, h(4) + h(8));
            settle_up();
        }
        return;
    }
    case 12: {
        const s32 st = h(0xA);
        if (st == 2) {
            set(4, h(4) + h(8));
            set(8, h(8) - 1);
            if (h(8) < -24) set(0xA, 3);
        } else if (st == 0) {
            set(4, h(4) + h(8));
            if (h(8) > 0) set(8, h(8) - 1);
            if (!mem_r16(e + 8)) set(0xA, 1);
            const u32 sc = mem_r32(G_SCENE);
            if ((mem_r32(sc + 0x128) & 8u) && (mem_r32(sc + 0x12C) & 8u)) {
                set(8, -h(8));
                set(0xA, 2);
            }
            if ((mem_r32(sc + 0x128) & 4u) && (mem_r32(sc + 0x12C) & 4u)) {
                set(8, -h(8));
                set(0xA, 2);
            }
        }
        return;
    }
    case 13: {
        const s32 st = h(0xA);
        if (st == 2) {
            set(4, h(4) + h(8));
            set(8, h(8) + 1);
        } else if (st == 0) {
            set(4, h(4) + h(8));
            settle_up();
        }
        return;
    }
    case 14: {
        const s32 st = h(0xA);
        if (st == 0) {
            set(6, h(6) + h(8));
            if (h(8) <= 0) set(0xA, 1);
            else set(8, h(8) - 1);
        } else if (st == 2) {
            set(6, h(6) + h(8));
            if (h(8) >= -24) set(8, h(8) - 1);
            else set(0xA, 3);
        }
        return;
    }
    case 15: {
        const s32 st = h(0xA);
        const u32 o = mem_r32(K_O);
        if (st == 0) {
            const s32 c = mem_r32s(o + 0x1A4);
            if (c >= 38) {
                set(0xA, 1);
            } else if (c >= 36) {
                if (c == 36) sound_play(92);
                set(6, h(6) + 4);
            } else if (c >= 33) {
                set(6, h(6) - 8);
            } else {
                set(6, h(6) + h(8));
                if (h(8) < 0) set(8, h(8) + 1);
            }
            const u32 o2 = mem_r32(K_O);
            mem_w32(o2 + 0x1A4, mem_r32(o2 + 0x1A4) + 1);
        } else if (st == 2) {
            set(6, h(6) + h(8));
            if (h(6) >= 480) set(0xA, 3);
            else set(8, h(8) + 2);
            const u32 o2 = mem_r32(K_O);
            if (mem_r32s(o2 + 0x1A4) > 0) mem_w32(o2 + 0x1A4, mem_r32(o2 + 0x1A4) - 1);
        }
        return;
    }
    default: return;
    }
}

void o2_screen_cb(u32 g, u32 i)
{
    const u32 fn = mem_r32(mem_r32(0x8010B060u + 4 * g) + 4 * i);
    switch (fn) {
    case 0x800E03CCu: case 0x800E11ECu:
    case 0x800E1F04u: case 0x800E1F0Cu: case 0x800E1F14u: case 0x800E1F1Cu:
    case 0x800E1F24u: case 0x800E1F2Cu: case 0x800E1F34u: case 0x800E1F3Cu:
    case 0x800E1F44u: case 0x800E1F4Cu: case 0x800E1F5Cu: case 0x800E1F64u:
    case 0x800E1F74u: case 0x800E1F7Cu:
    case 0x800E11E4u: case 0x800E1F54u: case 0x800E1F6Cu:
    case 0x800E1F84u: case 0x800E1F8Cu:
        
        return;
    case 0x800E1B48u: o2_markers(); return;
    case 0x800E2124u: o2_marker_scan_draw(); return;
    default:
        call_by_address(fn, "a screen callback of overlay 2", 0, 0, 0, 0);
    }
}

/* 800E22E4 */
void o2_screen(u32 i, u32 g)
{
    
    GUEST_FRAME(f, 0x30);
    const u32 o = mem_r32(K_O);
    const u32 ot = mem_r32(o + 8);
    u32 at = mem_r32(mem_r32(o + 4 * g + 0x160) + 4 * i);
    if (!g) o2_entry_motion(i);
    s_levels = o2x_level_page(i, g);
    while (mem_r32(at) != 0xFFFFFFFFu) {
        const u32 op = mem_r32(at);
        const u32 e = mem_r32(mem_r32(K_O) + 4 * g + 0x16C) + 12 * i;
        const u32 fn = mem_r32(0x8010AEC4u + 4 * op);
        if (op <= 3 || (fn >= 0x800E0000u && fn < 0x800F0000u)) at = o2_op(op, at + 4, ot, e, g);
        else at = call_by_address(fn, "a screen primitive of package o2_a", at + 4, ot, e, 0);
    }
    s_levels = false;
    o2_screen_cb(g, i);
}

/* 800E23FC */
void o2_screens_run(void)
{
    
    GUEST_FRAME(f, 0x28);
    for (u32 g = 0; g < 3; ++g)
        for (u32 i = 0; i < 32; ++i)
            if (mem_r32(mem_r32(K_O) + 4 * g + 0x178) & (1u << i)) o2_screen(i, g);
}

/* 800E2494 */
u32 o2_screens_frame(u32 p)
{
    mem_w32(K_SCR, G_SCRATCH);
    psx_vsync(1);
    mem_w32(mem_r32(K_Q_ADDR) + 4, p);
    put_mode(mem_r32(mem_r32(K_O) + 8), 0, 0, 0);
    o2_screens_run();
    put_mode(mem_r32(mem_r32(K_O) + 8), 0, 0, 0);
    o2_fades();
    return p;
}
