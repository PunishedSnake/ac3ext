/*
 * o2_menu.c - translated from upstream AC3-decomp engine/sim/game/o2_menu.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_O (0x80112DC4u)
#define K_Q (0x80112DC0u)

#define K_DISPLAY (0x800BCE48u)

#define K_SEL (0x80112DB0u)

#define K_RECORD_LOADED (0x8009B904u)

static u32 O(void)
{ return mem_r32(K_O); }

static u32 sc(void)
{ return mem_r32(G_SCENE); }

/* 8002DDE0 */
void voices_off(void)
{
    
    GUEST_FRAME(f, 24);
    for (u32 v = 0; v < 24; ++v) voice_clear(v);
    spu_set_key(0, 0xFFFFFF);
}

/* 800CDF40 */
u32 o2_phase8(void)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 k = mem_r32(sc() + 4);
    {
        const u32 o = O();
        mem_w32(o + 0x40, mem_r32(o + 4 * k + 0x38));
        mem_w32(o + 0x274, mem_r32(o + 4 * k + 0x278));
        const u32 ot = mem_r32(o + 4 * k);
        mem_w32(o + 8, ot);
        gpu_clear_otag_r(ot, 16);
    }
    {
        const u32 o = O(), top = mem_r32(sc() + 8);
        const u32 ot = mem_r32(o + 8);
        mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (mem_r32(top) & 0x00FFFFFFu));
        mem_w32(top, (mem_r32(top) & 0xFF000000u) | ((ot + 0x3C) & 0x00FFFFFFu));
        o2_text_frame(ot);
    }
    o2_hangar_frame(mem_r32(O() + 8) + 0x3C);
    {
        const u32 o = O();
        const u32 t = mem_r32(o + 4 * mem_r32(sc() + 4) + 0xC);
        mem_w32(o + 0x14, t);
        gpu_clear_otag_r(t, 256);
        const u32 o2 = O();
        const u32 t2 = mem_r32(o2 + 0x14), ot = mem_r32(o2 + 8);
        mem_w32(t2, (mem_r32(t2) & 0xFF000000u) | (mem_r32(ot + 4) & 0x00FFFFFFu));
        mem_w32(ot + 4, (mem_r32(ot + 4) & 0xFF000000u) | ((t2 + 0x3FC) & 0x00FFFFFFu));
    }
    {
        const u32 w = mem_r32(G_WORLD), kk = mem_r32(sc() + 4);
        mem_w32(w + 0x10, mem_r32(w + 4 * kk + 0x18));
        mem_w32(w + 0x14, mem_r32(w + 4 * kk + 0x20));
    }
    for (size_t _i1 = 0; _i1 < 3; ++_i1) { const u32 r = ((const u32[]){13u, 14u, 15u})[_i1]; gte_ctc2(r, 0xC00); }
    for (size_t _i2 = 0; _i2 < 3; ++_i2) { const u32 r = ((const u32[]){21u, 22u, 23u})[_i2]; gte_ctc2(r, 0x600); }
    gte_ctc2(27, 0xFFFF8800u);
    gte_ctc2(28, 0x3000000);
    gte_ctc2(8, 0x8000000);
    gte_ctc2(9, 0x4000000);
    gte_ctc2(10, 0x400);
    gte_ctc2(11, 0x400FC00);
    gte_ctc2(12, 0);
    gte_ctc2(16, 0x2000400);
    gte_ctc2(17, 0x4000200);
    gte_ctc2(18, 0x2000200);
    gte_ctc2(19, 0x2000400);
    gte_ctc2(20, 0x200);
    o2_flag(20, (mem_r32(sc() + 0x124) & 0x10u) ? 1u : 0u);
    mem_w8(mem_r32(mem_r32(K_Q) + 0x5C) + 0x20, mem_r8(sc() + 0x394));
    o2_state(mem_r32(mem_r32(0x80109814u + 4 * mem_r8(O() + 0x7C)) + 4 * mem_r8(O() + 0x7D)));
    {
        const u32 o = O();
        bool set = true;
        u32 v = 0;
        if (mem_r32(sc() + 0x96C) & 0x10u) {
            if (mem_r16s(o + 0x84) == 6) set = false;
            else v = mem_r8(o + 0x7C) ? 5u : mem_r8(o + 0x7E) + 9u;
        } else {
            if (mem_r8(o + 0x7C) == 1 || mem_r16s(o + 0x84) == 6) set = false;
            else v = mem_r8(o + 0x7C) ? mem_r8(o + 0x7E) + 5u : mem_r8(o + 0x7E) + 1u;
        }
        if (set) o2_flag(0x2C, v);
    }
    {
        const u32 p = o2_hangar_draw(mem_r32(O() + 0x274));
        mem_w32(O() + 0x274, p);
        mem_w32(O() + 0x274, o2_screens_frame(p));
    }
    mem_w32(O() + 0x4C, mem_r32(O() + 0x4C) + 1);
    mem_w8(mem_r32(mem_r32(K_Q) + 0x5C) + 0x28, (mem_r32(sc() + 0x124) & 0x10u) ? 1u : 0u);
    const u32 o = O();
    if (mem_r32(o + 0x94)) {
        for (u32 i = 0; i < 5; ++i) voice_release(mem_r32(O() + 0x130 + 4 * i));
        reverb_off();
        voices_off();
        cd_reset(0, 0);
        const u32 d = mem_r32(K_DISPLAY);
        mem_w32(d, mem_r32(d) | 4u);
        if (mem_r8(O() + 0x94) == 4) {
            const u32 s = sc();
            const u32 a = mem_r16(s + SC_MISSION), b = mem_r16(s + SC_AIRCRAFT);
            mem_w16(s + 0x390, a);
            mem_w16(s + 0x392, b);
        }
        return mem_r32(O() + 0x94);
    }
    if (mem_r8(o + 0x7F) == 1) {
        voices_off();
        cd_reset(0, 0);
        const u32 d = mem_r32(K_DISPLAY);
        mem_w32(d, mem_r32(d) | 4u);
        const u32 s = sc();
        const u32 a = mem_r16(s + SC_MISSION), b = mem_r16(s + SC_AIRCRAFT);
        mem_w16(s + 0x390, a);
        mem_w16(s + 0x392, b);
        return 0x60000004u;
    }
    if (mem_r32(o + 0x11C) == 1) {
        voices_off();
        cd_reset(0, 0);
        const u32 d = mem_r32(K_DISPLAY);
        mem_w32(sc() + 0x3A0, 3);
        mem_w32(d, mem_r32(d) | 4u);
        return 0x60000005u;
    }
    return 0;
}

void o2_state(u32 fn)
{
    switch (fn) {
    case 0x800E6658u: o2_menus_init(); return;
    case 0x800E6954u: o2_menus_run(); return;
    default:
        call_guest(fn, O(), (mem_r32(sc() + 292) & 16) ? 1u : 0u);
    }
}

/* 800E6658 */
void o2_menus_init(void)
{
    
    const u32 o = O();
    mem_w8(o + 0x7E, 0);
    mem_w8(o + 0x7D, 1);
    const s32 st = mem_r16s(sc() + 0x954);
    const u32 flags = mem_r32(sc() + 0x96C);
    u32 major = 7;
    if (st == 1) major = 5;
    else if (st == 0) major = 1;
    else if (st == 2) major = (flags & 0x80u) ? 7u : (flags & 0x40u) ? 5u : 7u;
    else if (st == 3) major = 8;
    mem_w16(O() + 0x84, major);
    const u32 f2 = mem_r32(sc() + 0x96C);
    if (f2 & 0x20u) {
        mem_w32(O() + 0x84, 5);
    } else if (f2 & 8u) {
        mem_w16(O() + 0x84, 6);
    } else if (mem_r16s(sc() + SC_MISSION) == 59) {
        mem_w16(O() + 0x84, 8);
    }
    mem_w16(O() + 0x86, 0);
}

/* 800E6954 */
void o2_menus_run(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 o = O();
    const u32 fn = mem_r32(mem_r32(0x8010B1E8u + 4u * ((u32)(mem_r16s(o + 0x84)))) + 4u * ((u32)(mem_r16s(o + 0x86))));
    switch (fn) {
    case 0x800F0A7Cu: o2_brief_init(); return;
    case 0x800F108Cu: o2_brief_fade_in(); return;
    case 0x800F11BCu: o2_brief_arrive(); return;
    case 0x800F1384u: o2_brief_screen_in(); return;
    default:
        call_guest(fn, o, 0);
    }
}

/* 800DEBB8 */
void o2_entry_enter(u32 g, u32 i)
{
    
    GUEST_FRAME(f, 0x20);
    s32 x = 0, y = 0, v = 0;
    switch (i) {
    case 0: y = 55; v = 10; break;
    case 1: x = -329; v = 25; break;
    case 5: y = -504; v = 31; break;
    case 8: case 13: x = 325; v = -25; break;
    case 15: y = 512; v = -31; break;
    default: break;
    }
    mem_w32(FRAME_AT(f, 0x10), ((u32)(y)));
    mem_w32(FRAME_AT(f, 0x14), ((u32)(v)));
    o2_entry_set(g, i, 0, ((u32)(x)), ((u32)(y)), ((u32)(v)));
    mem_w32(O() + 0x1A4, 0);
}

/* 800DECD4 */
void o2_entry_leave(u32 g, u32 i)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 e = mem_r32(O() + 4 * g + 0x16C) + 12 * i;
    const s32 x = mem_r16s(e + 4), y = mem_r16s(e + 6), v = mem_r16s(e + 8);
    mem_w32(FRAME_AT(f, 0x10), ((u32)(y)));
    mem_w32(FRAME_AT(f, 0x14), ((u32)(-v)));
    o2_entry_set(g, i, 2, ((u32)(x)), ((u32)(y)), ((u32)(-v)));
}

/* 800F108C */
void o2_brief_fade_in(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 s = mem_r32(K_SEL);
    const s32 t = mem_r32s(s + 0x10);
    mem_w32(s + 0x10, ((u32)(t + 1)));
    if (t >= 32) {
        o2_hangar_fly();
        mem_w32(mem_r32(K_SEL) + 0x10, 0);
        mem_w16(O() + 0x86, 2);
        return;
    }
    const u32 d = mem_r32(K_DISPLAY);
    mem_w8(d + 0x10, ((u32)(143 * (t + 2) / 32)));
    mem_w8(d + 0x11, ((u32)(135 * (mem_r32s(mem_r32(K_SEL) + 0x10) + 1) / 32)));
    mem_w8(d + 0x12, ((u32)(83 * (mem_r32s(mem_r32(K_SEL) + 0x10) + 1) / 32)));
    mem_w32(d, mem_r32(d) | 8u);
}

/* 800F11BC */
void o2_brief_arrive(void)
{
    
    GUEST_FRAME(f, 0x18);
    if (mem_r32(mem_r32(0x80112DA8u) + 0x14) != 2) return;
    const s32 st = mem_r16s(sc() + 0x954);
    if (st == 1) {
        if (mem_r32(mem_r32(K_SEL) + 0xC)) {
            o2_entry_enter(0, 15);
            o2_group_set(0, 0x8000);
            mem_w16(O() + 0x86, 3);
        } else {
            o2_entry_leave(0, 15);
            mem_w16(O() + 0x86, 15);
        }
        return;
    }
    if (((u16)(st - 2)) >= 2 || mem_r32(mem_r32(K_SEL) + 0xC)) {
        mem_w16(O() + 0x86, 3);
        o2_entry_enter(0, 15);
        o2_group_set(0, 0x8000);
        return;
    }
    const u32 o = O();
    mem_w8(o + 0x7C, 0);
    mem_w8(o + 0x7D, 0);
    mem_w8(o + 0x7E, 4);
    heap_set(mem_r32(K_SEL));
    o2_entry_enter(0, 0);
    o2_entry_enter(0, 1);
    o2_group_set(0, 3);
    o2_hangar_effect2(1);
    mem_w8(sc() + 0x95E, 0);
    mem_w16(sc() + 0x954, 0);
}

/* 800F1384 */
void o2_brief_screen_in(void)
{
    
    if (mem_r16(mem_r32(O() + 0x16C) + 190) != 1) return;
    const u32 s = mem_r32(K_SEL);
    if (mem_r32(s + 0xC)) {
        mem_w16(O() + 0x86, 4);
        mem_w32(s + 0x10, 0);
    } else {
        mem_w16(O() + 0x86, 15);
    }
}

/* 800F00A8 */
u32 o2_page_layout(u32 kind)
{
    
    switch (((s16)(kind))) {
    case 0: case 1: return 18;
    case 2: return 19;
    case 3: case 4: case 5: case 6: case 7: return 16;
    case 8: case 11: return 17;
    case 9: return 22;
    case 10: return 18;
    default: return 10;
    }
}

/* 800F0144 */
u32 o2_page_has_picture(s32 kind)
{
    
    return kind >= 3 && kind < 11 ? 1u : 0u;
}

/* 800F07F4 */
u32 o2_page_request(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 s = mem_r32(K_SEL);
    if (!mem_r32(s + 0xC)) return 0;
    const u32 list = mem_r32(G_EXIT) + 0x60;
    const s32 page = mem_r16s(mem_r32(s + 0x189C));
    mem_w32(list, ((u32)(mem_r16s(0x8010B400u + 8u * ((u32)(page))))));
    const u32 buf = mem_alloc(records_size(list, 1));
    mem_w32(sc() + 0x44, 1);
    request_records(mem_r32(G_EXIT) + 0x60, 1, buf, K_RECORD_LOADED);
    return 1;
}

void o2_brief_init(void)
{
    o2_campaign_brief_begin();
}
