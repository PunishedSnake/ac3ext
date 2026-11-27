/*
 * title_accounts.c - translated from upstream AC3-decomp engine/sim/game/title_accounts.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DISPLAY (0x800BCE48u)

#define K_SCREENS (0x800DD9DCu)

#define K_STATE (0x800DD9D0u)

#define K_CARDS (0x800DDA48u)

#define K_SCRATCH_PTR (0x800DD9D8u)

#define K_ANIM (0x800DDA68u)

#define K_FLOW (0x800DD910u)

#define K_KCD (0x800BCBBCu)

#define K_EV_SW_CARD (0xF4000001u)
#define K_EV_HW_CARD (0xF0000011u)

#define K_EV_MD_NO_INTR (0x2000u)

static u32 scene(void)
{ return mem_r32(G_SCENE); }

/* 800CC764 */
u32 t1_phase3(void)
{
    
    GUEST_FRAME(f, 0x20);
    {
        const u32 st = mem_r32(K_STATE);
        mem_w32(st + 0x44, mem_r32(st + 0x44) + 1);
        mem_w32(st + 8, mem_r32(st + 4 * mem_r32(scene() + 4)));
        t1_screens_frame(mem_r32(scene() + 8) + 4);
    }
    
    t1_text_frame(mem_r32(mem_r32(K_SCREENS) + 0x10) + 4);
    t1_prim_origin(0x32, 0x12C);
    t1_prim_rgb(0x40, 0x40, 0x40);
    if (mem_r32(mem_r32(K_STATE) + 0x18)) t1_card_poll();
    t1_screens_run();
    {
        const u32 st = mem_r32(K_STATE);
        const u32 tbl = mem_r32(0x800DCB10u + 4u * ((u32)(mem_r16s(st + 0xC))));
        if (tbl) t1_state(mem_r32(tbl + 4u * ((u32)(mem_r16s(st + 0xE)))));
    }
    const u32 st = mem_r32(K_STATE);
    if (mem_r32s(st + 0x78) >= 0x259) {
        if (mem_r32(st + 0x18)) t1_events_close();
        const u32 sc = scene();
        mem_w32(sc + 0x3A0, 4);
        mem_w8(sc + 0x3A8, 0);
        return 0x60000005u;
    }
    if (!mem_r8(st + 0x58)) return 0;
    cd_reset(0, 0);
    if (mem_r32(mem_r32(K_STATE) + 0x18)) t1_events_close();
    const u32 sc = scene();
    mem_w16(sc + 0x954, (mem_r32(sc + 0x96C) & 0x10u) ? 0u : 2u);
    const u32 d = mem_r32(K_DISPLAY);
    mem_w32(d, mem_r32(d) | 4u);
    return 0x60000003u;
}

void t1_state(u32 fn)
{
    switch (fn) {
    case 0x800CCC90u: t1_title_init(); return;
    case 0x800CCD48u: t1_title_run(); return;
    case 0x800CD9A8u: t1_menu_init(); return;
    case 0x800CDB64u: t1_menu_run(); return;
    case 0x800D1798u: t1_new_init(); return;
    case 0x800D181Cu: t1_new_run(); return;
    case 0x800D75E4u: t1_exit_init(); return;
    case 0x800D7600u: t1_exit_run(); return;
    default:
        call_by_address(fn, "a state of overlay 1's account screen", 0, 0, 0, 0);
    }
}

/* 800CCC90 */
void t1_title_init(void)
{
    
    GUEST_FRAME(f, 0x20);
    {
        const u32 st = mem_r32(K_STATE);
        mem_w32(st + 0x48, 0);
        mem_w16(st + 0x10, 0);
        mem_w16(st + 0xE, 1);
    }
    t1_set_1c(1);
    const u32 d = mem_r32(K_DISPLAY);
    const u32 flags = mem_r32(d);
    mem_w8(d + 0x10, 0xE5);
    mem_w32(d, flags | 8u);
    mem_w8(mem_r32(K_DISPLAY) + 0x11, 0xE4);
    mem_w8(mem_r32(K_DISPLAY) + 0x12, 0xDE);
    t1_ranks(mem_r32(K_STATE) + 0x94);
    for (u32 i = 0; i < 52; ++i) t1_flag(i + 1, mem_r8(mem_r32(K_STATE) + i + 0x94));
}

/* 800CC938 */
void t1_ranks(u32 out)
{
    
    GUEST_FRAME(f, 0x18);
    for (s32 i = 5; i >= 0; --i) mem_w32(FRAME_AT(f, 4u * ((u32)(i))), 0);
    for (u32 k = 1; k < 56; ++k) {
        if (k == 19 || k == 49 || k == 54) continue;
        const u32 a = scene() + k;
        u32 v = 5;
        if (mem_r8(a + 0xC1C)) v = mem_r8(a + 0xC1C);
        const u32 b = mem_r8(a + 0xC58);
        if (b && b < v) v = b;
        const u32 c = mem_r8(a + 0xC94);
        if (c && c < v) v = c;
        const u32 slot = FRAME_AT(f, 4 * v);
        mem_w32(slot, mem_r32(slot) + 1);
    }
    u32 n = 0;
    for (u32 r = 1; r <= 5; ++r)
        for (s32 i = 0; i < mem_r32s(FRAME_AT(f, 4 * r)); ++i) mem_w8(out + n++, r);
    for (; n < 52; ++n) mem_w8(out + n, 5);
}

/* 800CCD48 */
void t1_title_run(void)
{
    
    GUEST_FRAME(f, 0x20);
    t1_press_start(mem_r32(scene() + 8), mem_r32(mem_r32(K_STATE) + 8));
    if (!(mem_r32(scene() + 0x12C) & 0x40u)) {
        const u32 st = mem_r32(K_STATE);
        mem_w32(st + 0x78, mem_r32(st + 0x78) + 1);
        return;
    }
    {
        const u32 st = mem_r32(K_STATE);
        mem_w16(st + 0xC, 2);
        mem_w16(st + 0xE, 0);
        mem_w16(st + 0x10, 0);
    }
    const u32 d = mem_r32(K_DISPLAY);
    const u32 flags = mem_r32(d);
    mem_w8(d + 0x10, 0);
    mem_w32(d, flags | 8u);
    mem_w8(mem_r32(K_DISPLAY) + 0x11, 0x70);
    mem_w8(mem_r32(K_DISPLAY) + 0x12, 0x78);
    sound_play(0x58);
    for (u32 i = 1; i < 56; ++i) t1_flag(i, 0);
    mem_w32(mem_r32(K_STATE) + 0x78, 0);
}

/* 800CCB38 */
u32 t1_press_start(u32 ot, u32 p)
{
    
    mem_w8(p + 3, 3);
    mem_w8(p + 7, 0x60);
    mem_w16(p + 8, 0x6E);
    mem_w16(p + 0xA, 0xE5);
    mem_w16(p + 0xC, 8);
    mem_w16(p + 0xE, 0x10);
    const s32 t = mem_r32s(scene() + 0x20);
    s32 a = t - (t / 120) * 120 - 0x3C;
    if (a < 0) a = -a;
    mem_w8(p + 4, ((u32)(-29 * a / 60 + 0xE5)));
    mem_w8(p + 5, ((u32)(-132 * a / 60 + 0xE4)));
    mem_w8(p + 6, ((u32)(-198 * a / 60 + 0xDE)));
    ot_link(ot, p);
    return p + 16;
}

/* 800CD9A8 */
void t1_menu_init(void)
{
    
    GUEST_FRAME(f, 0x48);
    {
        const u32 st = mem_r32(K_STATE);
        mem_w8(st + 0x5E, 0);
        mem_w16(st + 0xE, 1);
        mem_w32(st + 0x48, 0);
        if (!mem_r32(st + 0x18)) {
            t1_events_open();
            t1_card_flags_reset();
        }
    }
    mem_w32(mem_r32(K_STATE) + 0x18, 1);
    t1_fade_set(1, 1, 0, 0x3C);
    t1_fade_set(3, 1, 0, 0x3C);
    t1_fade_set(0xF, 1, 0, 0x3C);
    
    const u32 ot = mem_r32(mem_r32(K_SCREENS) + 0x10);
    const u32 d = FRAME_AT(f, 0x10);
    const u32 xy[8] = {0x10A, 0x1C, 0x137, 0x1C, 0x10A, 0x94, 0x137, 0x94};
    for (u32 i = 0; i < 8; ++i) mem_w16(d + 2 * i, xy[i]);
    for (u32 k = 0; k < 4; ++k) {
        mem_w8(d + 0x10 + 4 * k, 0);
        mem_w8(d + 0x11 + 4 * k, 0x70);
        mem_w8(d + 0x12 + 4 * k, 0x78);
    }
    mem_w8(d + 0x13, 0);
    mem_w32(mem_r32(K_STATE) + 8, t1_poly_g4(d, mem_r32(mem_r32(K_STATE) + 8), ot + 0x38));
    t1_flag(5, (mem_r32(scene() + 0x124) & 0x10u) ? 1u : 0u);
    t1_set_1c(0xBE);
    t1_flag(4, 1);
    {
        const u32 st = mem_r32(K_STATE);
        mem_w16(st + 0x7C, 0x83D);
        mem_w16(st + 0x7E, 0);
        mem_w16(st + 0x80, 0);
        mem_w16(st + 0x82, 0);
        mem_w32(st + 0x84, 0);
    }
    t1_anim_push(2);
    mem_w8(mem_r32(K_STATE) + 0xD1, 1);
    t1_flag(0x10, 2);
}

/* 800CDB64 */
void t1_menu_run(void)
{
    
    GUEST_FRAME(f, 0x80);
    mem_w32(FRAME_AT(f, 0x40), ((u32)(t1_card_status(0))));
    const s32 c0 = mem_r32s(FRAME_AT(f, 0x40));
    mem_w32(FRAME_AT(f, 0x44), ((u32)(t1_card_status(1))));
    const s32 c1 = mem_r32s(FRAME_AT(f, 0x44));
    
    const u32 ot = mem_r32(mem_r32(K_SCREENS) + 0x10);
    const u32 d = FRAME_AT(f, 0x10);
    for (u32 k = 0; k < 3; ++k) {
        mem_w8(d + 0x11 + 4 * k, 0x70);
        mem_w8(d + 0x12 + 4 * k, 0x78);
    }
    mem_w8(d + 0x13, 0);
    mem_w8(d + 0x10, 0);
    mem_w8(d + 0x14, 0);
    mem_w8(d + 0x18, 0);
    mem_w32(FRAME_AT(f, 0x48), mem_r32(scene() + 0x964) & 1u);
    const bool reopen = mem_r32(FRAME_AT(f, 0x48)) != 0;
    if (mem_r8(mem_r32(K_STATE) + 0x5E) < 0x1E) {
        for (s32 r = 0; r < 5; ++r) {
            const s32 y = 100 - 18 * r;
            for (s32 c = 0; c < 5; ++c) {
                const s32 k = 2 * (c + r) + 0x1E - ((s32)(mem_r8(mem_r32(K_STATE) + 0x5E)));
                if (k < 0) continue;
                mem_w16(d, ((u32)(9 * c - (k - 0x113))));
                mem_w16(d + 2, ((u32)(y)));
                mem_w16(d + 4, ((u32)(0x113 + 9 * c)));
                mem_w16(d + 6, ((u32)(y)));
                mem_w16(d + 8, ((u32)(0x113 + 9 * c)));
                mem_w16(d + 0xA, ((u32)(2 * k + 100 - 18 * r)));
                mem_w32(mem_r32(K_STATE) + 8, t1_poly_g3(d, mem_r32(mem_r32(K_STATE) + 8), ot + 0x38));
            }
        }
        const u32 st = mem_r32(K_STATE);
        mem_w8(st + 0x5E, mem_r8(st + 0x5E) + 1);
    }
    {
        const s32 t = mem_r32s(scene() + 0x20);
        const s32 a = (t - ((t < 0 ? t + 0x3F : t) >> 6 << 6)) << 6;
        mem_w32(mem_r32(K_STATE) + 8, t1_logo(0x46, 0x19A, a, mem_r32(mem_r32(K_STATE) + 8)));
    }
    const s32 fade = t1_fade_state(1);
    const u32 pad = mem_r32(scene() + 0x12C);
    bool go_on = true;
    if ((pad & 0x10u) || fade == 0) {
        if (((u32)(fade - 1)) < 2u) {
            t1_fade_set(1, 3, 0xFFFFFFFFu, 0xFFFFFFFFu);
            t1_fade_set(3, 3, 0xFFFFFFFFu, 0xFFFFFFFFu);
            t1_fade_set(8, 3, 0xFFFFFFFFu, 0xFFFFFFFFu);
            sound_play(0x59);
        } else {
            t1_fade_set(1, 0, 0, 0);
            t1_fade_set(3, 0, 0, 0);
            t1_fade_set(8, 0, 0, 0);
            const u32 st = mem_r32(K_STATE);
            if (mem_r8(st + 0x59) == 2) {
                mem_w16(st + 0xE, mem_r16(st + 0xE) + 1);
            } else {
                const u32 item = mem_r8(st + 0x59);
                mem_w16(st + 0xE, 0);
                mem_w16(st + 0x10, 0);
                mem_w16(st + 0xC, item + 3);
            }
        }
    } else if (pad & 0x20u) {
        const u32 st = mem_r32(K_STATE);
        mem_w16(st + 0xC, 1);
        mem_w16(st + 0xE, 0);
        mem_w32(st + 0x78, 0);
        sound_play(0x3B);
        cd_reset(0, 0);
        mem_w32(mem_r32(K_STATE) + 0x18, 0);
        t1_events_close();
        t1_card_flags_reset();
        go_on = false;
    }
    if (!go_on) return;
    const u32 old = mem_r8(mem_r32(K_STATE) + 0x59);
    const s32 f1 = t1_fade_state(1);
    u8 item(void) { return mem_r8(mem_r32(K_STATE) + 0x59); }
    void set_item(u32 v) { mem_w8(mem_r32(K_STATE) + 0x59, v); }
    const bool dl = c0 == 5 || c1 == 5;
    if ((mem_r32(scene() + 0x12C) & 2u) && f1 == 2) {
        set_item(item() < 2 ? item() + 1 : 0);
        if (item() == 1 && !dl) set_item(2);
        if (item() == 2 && !reopen) set_item(0);
    }
    if ((mem_r32(scene() + 0x12C) & 1u) && f1 == 2) {
        set_item(item() ? item() - 1 : 2);
        if (item() == 2 && !reopen) set_item(1);
        if (item() == 1 && !dl) set_item(0);
    }
    if (item() != old) sound_play(0x3D);
    if (item() == 1 && !dl && t1_fade_state(1) == 2) set_item(0);
    t1_flag(6, item() ? 1u : 0u);
    t1_flag(7, dl ? (item() == 1 ? 0u : 1u) : 2u);
    t1_flag(8, reopen ? (item() == 2 ? 0u : 1u) : 2u);
    t1_flag(1, 1);
    {
        const u32 st = mem_r32(K_STATE);
        mem_w32(st + 0x48, mem_r32(st + 0x48) + 1);
    }
    t1_flag(5, (mem_r32(scene() + 0x124) & 0x10u) ? 1u : 0u);
    t1_music();
}

void t1_music(void)
{
    if (!kcd_stream_on_this_disc(((u32)(mem_r16s(mem_r32(K_STATE) + 0x7C))))) return;
    if (mem_r16s(mem_r32(K_STATE) + 0xC) != 2) return;
    if (cd_pending(1)) return;
    cd_request_stream(mem_r32(K_STATE) + 0x7C, 1, 0);
}

/* 8002C580 */
u32 cd_pending(u32 peek)
{
    
    GUEST_FRAME(f, 0x18);
    if (peek) return mem_r32(mem_r32(K_KCD) + 4) - mem_r32(mem_r32(K_KCD));
    while (mem_r32(mem_r32(K_KCD) + 4) != mem_r32(mem_r32(K_KCD))) {
        kcd_pump();
        psx_vsync(0);
    }
    return 0;
}

/* 800D75E4 */
void t1_exit_init(void)
{
    
    const u32 st = mem_r32(K_STATE);
    mem_w32(st + 0x48, 0);
    mem_w16(st + 0x10, 0);
    mem_w16(st + 0xE, 1);
}

/* 800D7600 */
void t1_exit_run(void)
{
    
    GUEST_FRAME(f, 0x18);
    if (!t1_cards_idle()) return;
    t1_events_close();
    const u32 st = mem_r32(K_STATE);
    mem_w32(st + 0x18, 0);
    mem_w8(st + 0x58, 1);
}

/* 800D3D60 */
bool t1_cards_idle(void)
{
    
    const u32 b = mem_r32(K_CARDS);
    mem_w32(b + 0x28, 0);
    if (mem_r8(b + 0x34C)) return false;
    return mem_r8(b + 0x34D) == 0;
}

/* 800D1798 */
void t1_new_init(void)
{
    
    GUEST_FRAME(f, 0x18);
    {
        const u32 st = mem_r32(K_STATE);
        mem_w32(st + 0x48, 0);
        mem_w16(st + 0x10, 0);
        mem_w16(st + 0xE, 1);
    }
    const u32 a = mem_alloc(4);
    mem_w32(0x800DDA30u, a);
    mem_w8(a, 0);
    mem_w8(mem_r32(0x800DDA30u) + 1, 0);
    mem_w8(mem_r32(K_STATE) + 0xD2, 0);
    {
        const u32 st = mem_r32(K_STATE);
        mem_w16(st + 0x4C, 0);
        mem_w16(st + 0x4E, 0);
    }
    t1_card_dir_reset();
    t1_card_states_reset();
    
}

/* 800D181C */
void t1_new_run(void)
{
    
    GUEST_FRAME(f, 0x18);
    if (disc_number() == 0) {
        const u32 sc = scene();
        mem_w32(sc + 0x12C, 0);
        mem_w32(sc + 0x128, 0);
    }
    {
        const s32 k = ((s16)(mem_r16(mem_r32(K_STATE) + 0x4C) - 1));
        s32 x = -1, y = 0;
        if (k == 0 || k == 2 || (k >= 6 && k <= 9)) x = 0xF9, y = 0x169;
        else if (k == 1 || k == 10) x = 0x46, y = 0x19A;
        else if (k == 3) x = 0x3A, y = 0x172;
        if (x >= 0) {
            const s32 t = mem_r32s(scene() + 0x20);
            const s32 a = (t - ((t < 0 ? t + 0x3F : t) >> 6 << 6)) << 6;
            mem_w32(mem_r32(K_STATE) + 8, t1_logo(x, y, a, mem_r32(mem_r32(K_STATE) + 8)));
        }
    }
    {
        const u32 st = mem_r32(K_STATE);
        const u32 tbl = mem_r32(0x800DD598u + 4u * ((u32)(mem_r16s(st + 0x4C))));
        t1_new_sub(mem_r32(tbl + 4u * ((u32)(mem_r16s(st + 0x4E)))));
    }
    t1_new_pilot();
    t1_new_flags(1, mem_r8(mem_r32(K_STATE) + 0xD2));
    t1_flag(0x11, mem_r8(mem_r32(K_STATE) + 0xD0));
    {
        const u32 st = mem_r32(K_STATE);
        t1_flag(0x10, mem_r8(st + 0xD1) == 1 ? 2u : mem_r8(st + 0x5A));
    }
    t1_flag(3, mem_r32(scene() + 0x394));
    t1_flag(5, (mem_r32(scene() + 0x124) & 0x10u) ? 1u : 0u);
    if (!cd_pending(1)) cd_request_stream(mem_r32(K_STATE) + 0x7C, 1, 0);
}

/* 800DA9A8 */
void t1_flag(u32 i, u32 v)
{
    
    if (i >= 64) return;
    mem_w8(mem_r32(mem_r32(K_SCREENS) + 0x4C) + i, v);
}

/* 800DA838 */
void t1_fade_set(u32 i, u32 state, u32 value, u32 end)
{
    
    if (i >= 16) return;
    const u32 t = mem_r32(K_SCREENS);
    mem_w16(mem_r32(t + 0x48) + 2 * i, state);
    if (((s32)(end)) >= 0) mem_w16(mem_r32(t + 0x44) + 2 * i, end);
    if (((s32)(value)) >= 0) mem_w16(mem_r32(mem_r32(K_SCREENS) + 0x40) + 2 * i, value);
}

/* 800DA898 */
s32 t1_fade_state(u32 i)
{
    
    return mem_r16s(mem_r32(mem_r32(K_SCREENS) + 0x48) + 2 * i);
}

/* 800DA8BC */
s32 t1_fade_value(u32 i)
{
    
    return mem_r16s(mem_r32(mem_r32(K_SCREENS) + 0x40) + 2 * i);
}

/* 800DA49C */
void t1_anim_push(u32 v)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 a = mem_r32(K_ANIM);
    for (s32 i = 7; i >= 0; --i) mem_w8(a + ((u32)(i)) + 1, mem_r8(a + ((u32)(i))));
    mem_w8(a, v);
    
}

/* 800DA4DC */
u32 t1_flow(void)
{
    
    return mem_r32(mem_r32(K_FLOW));
}

/* 800DA4F4 */
void t1_flow_set8(u32 v)
{
    
    mem_w32(mem_r32(K_FLOW) + 8, v);
}

/* 800D94C4 */
u32 t1_poly_g4(u32 d, u32 p, u32 ot)
{
    
    mem_w8(p + 3, 8);
    mem_w8(p + 7, 0x38);
    mem_w8(p + 7, mem_r8(d + 0x13) ? 0x3Au : 0x38u);
    for (u32 k = 0; k < 4; ++k) pkt_rgb(p + 8 * k, mem_r8(d + 0x10 + 4 * k), mem_r8(d + 0x11 + 4 * k), mem_r8(d + 0x12 + 4 * k));
    for (u32 k = 0; k < 4; ++k) {
        mem_w16(p + 8 + 8 * k, mem_r16(d + 4 * k));
        mem_w16(p + 0xA + 8 * k, mem_r16(d + 4 * k + 2));
    }
    ot_link(ot, p);
    return p + 0x24;
}

/* 800D9624 */
u32 t1_poly_g3(u32 d, u32 p, u32 ot)
{
    
    mem_w8(p + 3, 6);
    mem_w8(p + 7, 0x30);
    mem_w8(p + 7, mem_r8(d + 0x13) ? 0x32u : 0x30u);
    for (u32 k = 0; k < 3; ++k) pkt_rgb(p + 8 * k, mem_r8(d + 0x10 + 4 * k), mem_r8(d + 0x11 + 4 * k), mem_r8(d + 0x12 + 4 * k));
    for (u32 k = 0; k < 3; ++k) {
        mem_w16(p + 8 + 8 * k, mem_r16(d + 4 * k));
        mem_w16(p + 0xA + 8 * k, mem_r16(d + 4 * k + 2));
    }
    ot_link(ot, p);
    return p + 0x1C;
}

/* 800D9748 */
u32 t1_poly_ft4(u32 d, u32 p, u32 ot)
{
    
    mem_w8(p + 3, 9);
    mem_w8(p + 7, 0x2C);
    mem_w8(p + 7, mem_r8(d + 0x13) ? 0x2Eu : 0x2Cu);
    pkt_rgb(p, mem_r8(d + 0x10), mem_r8(d + 0x11), mem_r8(d + 0x12));
    for (u32 k = 0; k < 4; ++k) {
        mem_w16(p + 8 + 8 * k, mem_r16(d + 4 * k));
        mem_w16(p + 0xA + 8 * k, mem_r16(d + 4 * k + 2));
    }
    const u32 u = ((u32)(((s16)(mem_r16s(d + 0x20) % 64)))) << 2;
    const u32 v = ((u32)(mem_r16s(d + 0x22) % 256));
    const u32 w = mem_r8(d + 0x24), h = mem_r8(d + 0x26);
    mem_w8(p + 0xC, u);
    mem_w8(p + 0xD, v);
    mem_w8(p + 0x14, w + u);
    mem_w8(p + 0x15, v);
    mem_w8(p + 0x1C, u);
    mem_w8(p + 0x1D, v + h);
    mem_w8(p + 0x24, w + u);
    mem_w8(p + 0x25, v + h);
    const u32 py = mem_r16(d + 0x22), px = mem_r16(d + 0x20);
    mem_w16(p + 0x16, ((mem_r8(d + 0x17) & 3u) << 5) | ((py & 0x100u) >> 4) | ((px & 0x3FFu) >> 6) | ((py & 0x200u) << 2));
    mem_w16(p + 0xE, (mem_r16(d + 0x2A) << 6) | ((mem_r16(d + 0x28) >> 4) & 0x3Fu));
    ot_link(ot, p);
    return p + 0x28;
}

/* 800D9A08 */
u32 t1_logo(s32 x, s32 y, s32 a, u32 p)
{
    
    GUEST_FRAME(f, 0x68);
    
    const u32 ot = mem_r32(mem_r32(K_SCREENS) + 0x10);
    const u32 d = FRAME_AT(f, 0x10);
    mem_w16(d + 0x20, 0x2E3);
    mem_w16(d + 0x22, 0x94);
    mem_w16(d + 0x24, 7);
    mem_w16(d + 0x26, 0xF);
    mem_w16(d + 0x28, 0x180);
    mem_w16(d + 0x2A, 0xA);
    mem_w8(d + 0x10, 0x80);
    mem_w8(d + 0x11, 0x80);
    mem_w8(d + 0x12, 0x80);
    mem_w8(d + 0x13, 0);
    mem_w8(d + 0x17, 0);
    void quad(s32 k, s32 ang) {
        const s32 c = rcos(ang), s = rsin(ang);
    s32 q(s32 v) { return v / 4096; }
    s32 half(s32 v) { return v / 2; }
        mem_w16(d + 0x0, ((u32)(x + half(q(-k * c) + q(-k * s)))));
        mem_w16(d + 0x2, ((u32)(y + q(k * s) + q(-k * c))));
        mem_w16(d + 0x4, ((u32)(x + half(q(k * c) + q(-k * s)))));
        mem_w16(d + 0x6, ((u32)(y + q(-k * s) + q(-k * c))));
        mem_w16(d + 0x8, ((u32)(x + half(q(-k * c) + q(k * s)))));
        mem_w16(d + 0xA, ((u32)(y + q(k * s) + q(k * c))));
        mem_w16(d + 0xC, ((u32)(x + half(q(k * c) + q(k * s)))));
        mem_w16(d + 0xE, ((u32)(y + q(-k * s) + q(k * c))));
    }
    quad(7, a);
    p = t1_poly_ft4(d, p, ot);
    mem_w16(d + 0x20, 0x2E2);
    mem_w16(d + 0x22, 0xA4);
    mem_w16(d + 0x24, 0xD);
    mem_w16(d + 0x26, 0x1B);
    quad(13, -a);
    return t1_poly_ft4(d, p, ot);
}

/* 800D56E0 */
void t1_events_open(void)
{
    
    GUEST_FRAME(f, 0x18);
    psx_enter_critical_section();
    const u32 sw[4] = {4, 0x8000, 0x100, 0x2000}, hwc[3] = {4, 0x8000, 0x100};
    for (u32 i = 0; i < 4; ++i) mem_w32(mem_r32(K_CARDS) + 4 + 4 * i, psx_open_event(K_EV_SW_CARD, sw[i], K_EV_MD_NO_INTR, 0));
    for (u32 i = 0; i < 3; ++i) mem_w32(mem_r32(K_CARDS) + 0x14 + 4 * i, psx_open_event(K_EV_HW_CARD, hwc[i], K_EV_MD_NO_INTR, 0));
    for (u32 i = 0; i < 7; ++i) psx_enable_event(mem_r32(mem_r32(K_CARDS) + 4 + 4 * i));
    psx_exit_critical_section();
}

/* 800D58B0 */
void t1_events_close(void)
{
    
    GUEST_FRAME(f, 0x18);
    psx_enter_critical_section();
    for (u32 i = 0; i < 7; ++i) psx_close_event(mem_r32(mem_r32(K_CARDS) + 4 + 4 * i));
    psx_exit_critical_section();
}

/* 800D3EA8 */
s32 t1_card_wait(u32 base, u32 slot, u32 next)
{
    
    GUEST_FRAME(f, 0x28);
    for (u32 i = 0; i < 4; ++i) {
        if (psx_test_event(mem_r32(mem_r32(K_CARDS) + base + 4 * i)) == 1) {
            mem_w8(mem_r32(K_CARDS) + slot + 0x34C, next);
            return ((s32)(i));
        }
    }
    return -1;
}

/* 800D3F88 */
void t1_card_drain(u32 base)
{
    
    GUEST_FRAME(f, 0x18);
    for (u32 i = 0; i < 4; ++i) psx_test_event(mem_r32(mem_r32(K_CARDS) + base + 4 * i));
}

/* 800D5F6C */
void t1_card_poll(void)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 s = mem_r32(mem_r32(K_CARDS) + 0x354);
    u32 B(void) { return mem_r32(K_CARDS); }
    u32 state(void) { return B() + s + 0x34C; }
    void swap(void) { mem_w32(B() + 0x354, 1u - mem_r32(B() + 0x354)); }
    void retry(void) {
        const u32 b = B() + s;
        if (mem_r8(b + 0x350) < 0x11) {
            mem_w8(b + 0x348, 0);
            mem_w8(B() + s + 0x350, mem_r8(B() + s + 0x350) + 1);
        } else {
            mem_w8(b + 0x348, 1);
        }
    }
    switch (mem_r8(state())) {
    case 0:
        swap();
        return;
    case 1:
        t1_card_drain(4);
        psx_card_info(s << 4);
        mem_w8(state(), 2);
        mem_w32(B() + 0x318, 0x12C);
        return;
    case 2: {
        const s32 r = t1_card_wait(4, s, 3);
        mem_w8(B() + s + 0x34E, ((u32)(r)));
        const s32 t = mem_r32s(B() + 0x318);
        if (t >= 0) mem_w32(B() + 0x318, ((u32)(t - 1)));
        else mem_w8(B() + s + 0x34C, 1);
        return;
    }
    case 3: {
        const u32 r = mem_r8(B() + s + 0x34E);
        mem_w16(B() + 2 * s + 0x2C, r);
        if (r == 1) {
            retry();
            mem_w8(B() + s + 0x34C, mem_r32(B() + 0x28) == 1 ? 1u : 0u);
            swap();
        } else if (r == 0) {
            if (mem_r8(B() + s + 0x348) == 1) {
                mem_w8(B() + s + 0x34C, mem_r32(B() + 0x28) ? 1u : 0u);
                swap();
            } else {
                t1_card_drain(0x14);
                psx_card_clear(s << 4);
                mem_w8(B() + s + 0x34C, 4);
            }
        } else if (r == 2) {
            retry();
            mem_w8(B() + s + 0x34C, mem_r32(B() + 0x28) ? 1u : 0u);
            mem_w32(B() + 0x354, 1u - mem_r32(B() + 0x354));
            mem_w8(B() + s + 0x34A, 0);
        } else if (r == 3) {
            mem_w16(B() + 2 * s + 0x2C, 0);
            t1_card_drain(0x14);
            psx_card_clear(s << 4);
            mem_w8(B() + s + 0x34C, 4);
            mem_w8(B() + s + 0x348, 0);
            mem_w8(B() + s + 0x350, 0);
        } else {
            mem_w8(B() + s + 0x348, 1);
            mem_w8(B() + s + 0x34C, 1);
            swap();
        }
        return;
    }
    case 4:
        do {
            mem_w8(B() + s + 0x34E, ((u32)(t1_card_wait(0x14, s, 5))));
        } while (mem_r8(B() + s + 0x34E) == 0xFF);
        return;
    case 5:
        mem_w16(B() + 2 * s + 0x2C, mem_r8(B() + s + 0x34E));
        t1_card_drain(4);
        psx_card_load(s << 4);
        mem_w8(B() + s + 0x34C, 6);
        return;
    case 6:
        mem_w8(B() + s + 0x34E, ((u32)(t1_card_wait(4, s, 7))));
        return;
    case 7: {
        mem_w16(B() + 2 * s + 0x30, mem_r8(B() + s + 0x34E));
        mem_w8(B() + s + 0x348, 1);
        const s32 v = mem_r16s(B() + 2 * s + 0x30);
        if (v < 3) {
            if (v > 0) {
                retry();
                mem_w8(B() + s + 0x34C, 1);
            } else if (v == 0) {
                mem_w8(B() + s + 0x34C, 8);
            }
        } else if (v == 3) {
            mem_w8(B() + s + 0x348, 1);
            mem_w8(B() + s + 0x34C, 1);
            swap();
        }
        return;
    }
    case 8: {
        const u32 fd = psx_file_open(B() + 26 * s + 0x2B4, 0x8001);
        mem_w32(B() + 0x3C, fd);
        if (fd != 0xFFFFFFFFu) mem_w8(B() + s + 0x34A, 1);
        psx_file_close(mem_r32(B() + 0x3C));
        mem_w8(B() + s + 0x34C, 1);
        mem_w8(B() + s + 0x348, 1);
        swap();
        return;
    }
    default: return;
    }
}

/* 800D3D90 */
s32 t1_card_status(u32 slot)
{
    
    const u32 b = mem_r32(K_CARDS);
    if (!mem_r8(b + slot + 0x348)) return mem_r16s(b + 2 * slot + 0x2C) == 2 ? 6 : 0;
    const s32 info = mem_r16s(b + 2 * slot + 0x2C);
    if (info == 1) return 1;
    if (info == 2) return 2;
    if (info != 0 && info != 3) return -1;
    const s32 load = mem_r16s(mem_r32(K_CARDS) + 2 * slot + 0x30);
    if (load == 1) return 1;
    if (load == 2) return 2;
    if (load == 3) return 3;
    if (load != 0) return -1;
    const u32 has = mem_r8(mem_r32(K_CARDS) + slot + 0x34A);
    if (has == 1) return 5;
    if (has == 0) return 4;
    return 1;
}

bool t1_op_on(u32 args, u32 at)
{
    const s32 fl = mem_r16s(args + at);
    if (!fl) return true;
    return mem_r16s(args + at + 2) == ((s32)(mem_r8(mem_r32(mem_r32(K_SCREENS) + 0x4C) + ((u32)(fl)))));
}

u32 t1_op_slot(u32 ot)
{ return ot + 4u * ((u32)(mem_r16s(mem_r32(mem_r32(K_SCREENS) + 0x2C) + 0xE))); }

/* 800DA9D4 */
bool t1_clip(void)
{
    const u32 c = mem_r32(mem_r32(K_SCREENS) + 0x2C);
    switch (mem_r16s(c + 0xA)) {
    case 0:  return true;
    case 1: return t1_clip_wipe();
    case 2: {
        
        const u32 t = mem_r32(K_SCREENS);
        return mem_r16s(mem_r32(t + 0x48) + 2u * ((u32)(mem_r16s(mem_r32(t + 0x2C) + 0xC)))) == 2;
    }
    case 3: return t1_clip_open();
    default:
        unported(0x800DD924u, "a clip function past overlay 1's table");
        return false;
    }
}

/* 800DA9DC */
bool t1_clip_wipe(void)
{
    
    GUEST_FRAME(f, 8);
    const u32 t = mem_r32(K_SCREENS);
    const u32 c0 = mem_r32(t + 0x2C);
    const s32 v = mem_r16s(mem_r32(t + 0x40) + 2u * ((u32)(mem_r16s(c0 + 0xC))));
    mem_w32(FRAME_AT(f, 0), mem_r16(c0 + 4) | (((u32)(mem_r16s(c0 + 6))) << 16));
    mem_w32(FRAME_AT(f, 4), mem_r16(mem_r32(t + 0x2C) + 8));
    const u32 c = mem_r32(t + 0x2C);
    const s32 st = mem_r16s(mem_r32(t + 0x48) + 2u * ((u32)(mem_r16s(c + 0xC))));
    const u32 q = mem_r32(K_SCRATCH_PTR);
    if (st == 0) return false;
    if (st == 2) return true;
    const s32 t0 = mem_r16s(FRAME_AT(f, 0));
    if (v < t0) return false;
    const s32 t1 = mem_r16s(FRAME_AT(f, 2));
    if (v < t1) {
        mem_w16(q, mem_r16(c) + ((u32)(((mem_r16s(q) - mem_r16s(c)) * (v - t0)) / (t1 - t0))));
        const u32 c2 = mem_r32(t + 0x2C);
        const s32 dy = mem_r16s(q + 2) - mem_r16s(c2 + 2);
        const s32 ady = dy < 0 ? -dy : dy;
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

/* 800DACD0 */
bool t1_clip_open(void)
{
    
    GUEST_FRAME(f, 8);
    const u32 t = mem_r32(K_SCREENS);
    const u32 c0 = mem_r32(t + 0x2C);
    const s32 v = mem_r16s(mem_r32(t + 0x40) + 2u * ((u32)(mem_r16s(c0 + 0xC))));
    mem_w32(FRAME_AT(f, 0), mem_r16(c0 + 4) | (((u32)(mem_r16s(c0 + 6))) << 16));
    mem_w32(FRAME_AT(f, 4), mem_r16(mem_r32(t + 0x2C) + 8));
    const u32 c = mem_r32(t + 0x2C);
    const s32 st = mem_r16s(mem_r32(t + 0x48) + 2u * ((u32)(mem_r16s(c + 0xC))));
    const u32 q = mem_r32(K_SCRATCH_PTR);
    if (st == 0) return false;
    if (st == 2) return true;
    const s32 t0 = mem_r16s(FRAME_AT(f, 0));
    if (v < t0) return false;
    const s32 t1 = mem_r16s(FRAME_AT(f, 2));
    if (!(v < t1)) return true;
    mem_w16(q, mem_r16(c) + ((u32)(((mem_r16s(q) - mem_r16s(c)) * (v - t0)) / (t1 - t0))));
    mem_w16(q + 4, ((u32)((mem_r16s(q + 4) * (v - t0)) / (t1 - t0))));
    return true;
}

/* 800DAE44 */
u32 t1_op(u32 op, u32 a, u32 ot, u32 e)
{
    const u32 T = K_SCREENS;
    u32 take(u32 n) {
        const u32 p = mem_r32(mem_r32(T) + 4);
        mem_w32(mem_r32(T) + 4, p + n);
        return p;
    }
    void head(u32 p, u32 len) {
        const u32 slot = t1_op_slot(ot);
        mem_w32(p, mem_r32(slot) | (len << 24));
        mem_w32(t1_op_slot(ot), p & 0x00FFFFFFu);
    }
    void rect_in(u32 x, u32 wh) {
        const u32 q = mem_r32(K_SCRATCH_PTR);
        mem_w32(q, mem_r16(a + x) | (((u32)(mem_r16s(a + x + 2))) << 16));
        mem_w32(q + 4, mem_r16(a + wh) | (((u32)(mem_r16s(a + wh + 2))) << 16));
    }
    u32 xy(s32 dx, s32 dy) {
        const u32 q = mem_r32(K_SCRATCH_PTR);
        return (((u32)(mem_r16s(q) + mem_r16s(e + 4) + dx)) & 0xFFFFu) |
               (((u32)(mem_r16s(q + 2) + mem_r16s(e + 6) + dy)) << 16);
    }
    switch (op) {
    case 0: {
        
        GUEST_FRAME(f, 0x30);
        if (!t1_op_on(a, 0xC)) return a + 20;
        const u32 p = take(16);
        rect_in(0, 4);
        if (!t1_clip()) return a + 20;
        const u32 q = mem_r32(K_SCRATCH_PTR);
        mem_w32(p + 8, xy(0, 0));
        mem_w32(p + 0xC, mem_r16(q + 4) | (((u32)(mem_r16s(q + 6))) << 16));
        mem_w8(p + 4, mem_r8(a + 8));
        mem_w8(p + 5, mem_r8(a + 9));
        mem_w8(p + 3, 3);
        mem_w8(p + 7, 0x60);
        mem_w8(p + 6, mem_r8(a + 0xA));
        mem_w8(p + 7, mem_r8(a + 0xB) ? 0x62u : 0x60u);
        head(p, 3);
        return a + 20;
    }
    case 1: {
        
        GUEST_FRAME(f, 0x28);
        if (!t1_op_on(a, 0x14)) return a + 0x1C;
        const u32 p = take(20);
        if (!t1_clip()) return a + 0x1C;
        mem_w32(p + 8, (((u32)(mem_r16s(a) + mem_r16s(e + 4))) & 0xFFFFu) |
                         (((u32)(mem_r16s(a + 2) + mem_r16s(e + 6))) << 16));
        mem_w32(p + 0x10, ((((u32)(mem_r16s(a + 0x10))) << 2) & 0xFFFFu) |
                            (((u32)(mem_r16s(a + 0x12))) << 16));
        const u32 u = ((u32)(((s32)(((s16)(mem_r16s(a + 0xC) % 64)))) << 2));
        const u32 v = ((u32)(((s32)(((s16)(mem_r16s(a + 0xE) % 256)))) << 8));
        const u32 clut = (((u32)(mem_r16s(a + 0xA))) << 6) | ((mem_r16(a + 8) >> 4) & 0x3Fu);
        mem_w32(p + 0xC, u | v | (clut << 16));
        mem_w8(p + 4, mem_r8(a + 4));
        mem_w8(p + 5, mem_r8(a + 5));
        mem_w8(p + 3, 4);
        mem_w8(p + 7, 0x64);
        mem_w8(p + 6, mem_r8(a + 6));
        mem_w8(p + 7, mem_r8(a + 7) ? 0x66u : 0x64u);
        head(p, 4);
        return a + 0x1C;
    }
    case 2: {
        
        GUEST_FRAME(f, 0x30);
        const u32 p = take(12);
        const u32 py = mem_r16(a + 2), px = mem_r16(a);
        const u32 tp = ((mem_r8(a + 7) & 3u) << 5) | ((py & 0x100u) >> 4) | ((px & 0x3FFu) >> 6) | ((py & 0x200u) << 2);
        mem_w32(FRAME_AT(f, 0x10), 0);
        set_draw_mode(p, 0, 0, tp, 0);
        ot_link(t1_op_slot(ot), p);
        return a + 12;
    }
    case 3: {
        
        GUEST_FRAME(f, 0x30);
        if (!t1_op_on(a, 0x18)) return a + 0x20;
        const u32 p = take(40);
        const bool semi = mem_r8(a + 7) != 0xFF;
        const u32 abr = semi ? mem_r8(a + 7) : 0u;
        rect_in(0, 0x14);
        if (!t1_clip()) return a + 0x20;
        const s32 k = mem_r8(a + 0x1E) ? 2 : 4;
        s32 u0 = ((s16)(mem_r16s(a + 0xC) % 64)) * k;
        if (mem_r16s(a + 0x14) < 0) u0 -= 1;
        s32 v0 = mem_r16s(a + 0xE) % 256;
        if (mem_r16s(a + 0x16) < 0) v0 -= 1;
        const s32 wk = mem_r16s(a + 0x10) * k;
        s32 w = wk - 1;
        if (mem_r16s(a + 0x14) == wk) w = mem_r16s(a + 0x14);
        s32 h = ((s32)(mem_r16(a + 0x12))) - 1;
        if (mem_r16s(a + 0x16) == mem_r16s(a + 0x12)) h = mem_r16(a + 0x12);
        if (((s16)(u0)) + ((s16)(w)) == 0x100) w -= 1;
        if (((s16)(v0)) + ((s16)(h)) == 0x100) h -= 1;
        mem_w8(p + 4, mem_r8(a + 4));
        mem_w8(p + 5, mem_r8(a + 5));
        mem_w8(p + 3, 9);
        mem_w8(p + 7, 0x2C);
        mem_w8(p + 6, mem_r8(a + 6));
        mem_w8(p + 7, semi ? 0x2Eu : 0x2Cu);
        const s32 u = ((s16)(u0)), vv = ((s16)(v0));
        const u32 t0 = ((u32)(vv << 8));
        const u32 clut = (((u32)(mem_r16s(a + 0xA))) << 6) | ((mem_r16(a + 8) >> 4) & 0x3Fu);
        mem_w32(p + 0xC, ((u32)(u)) | t0 | (clut << 16));
        const u32 vb = ((u32)((vv + ((s16)(h))) << 8));
        mem_w32(p + 0x1C, ((u32)(u)) | vb);
        const s32 ur = u + ((s16)(w));
        mem_w32(p + 0x24, ((u32)(ur)) | vb);
        const u32 py = mem_r16(a + 0xE), px = mem_r16(a + 0xC);
        const u32 tp = ((mem_r8(a + 0x1E) & 3u) << 7) | ((abr & 3u) << 5) | ((py & 0x100u) >> 4) | ((px & 0x3FFu) >> 6) |
                       ((py & 0x200u) << 2);
        mem_w32(p + 0x14, (((u32)(ur)) | t0) | (tp << 16));
        const u32 q = mem_r32(K_SCRATCH_PTR);
        const s32 qw = mem_r16s(q + 4), qh = mem_r16s(q + 6);
        mem_w32(p + 8, xy(0, 0));
        mem_w32(p + 0x10, xy(qw, 0));
        mem_w32(p + 0x18, xy(0, qh));
        mem_w32(p + 0x20, xy(qw, qh));
        head(p, 9);
        return a + 0x20;
    }
    case 4: {
        
        GUEST_FRAME(f, 0x30);
        const u32 p = take(12);
        const u32 r = FRAME_AT(f, 0x10);
        for (u32 i = 0; i < 4; ++i) mem_w16(r + 2 * i, mem_r16(a + 4 + 2 * i));
        set_draw_area(p, r);
        ot_link(ot + 4 * mem_r32(a + 0x10), p);
        return a + 20;
    }
    case 5:
        
        mem_w32(mem_r32(T) + 0x2C, a);
        return a + 16;
    case 6: {
        
        GUEST_FRAME(f, 0x28);
        if (!t1_op_on(a, 0xC)) return a + 20;
        const u32 p = take(16);
        rect_in(0, 4);
        if (!t1_clip()) return a + 20;
        const u32 q = mem_r32(K_SCRATCH_PTR);
        mem_w16(p + 8, mem_r16(q) + mem_r16(e + 4));
        mem_w16(p + 0xA, mem_r16(q + 2) + mem_r16(e + 6));
        mem_w16(p + 0xC, mem_r16(q + 4) + mem_r16(e + 4));
        mem_w16(p + 0xE, mem_r16(q + 6) + mem_r16(e + 6));
        mem_w8(p + 4, mem_r8(a + 8));
        mem_w8(p + 5, mem_r8(a + 9));
        mem_w8(p + 3, 3);
        mem_w8(p + 7, 0x40);
        mem_w8(p + 6, mem_r8(a + 0xA));
        mem_w8(p + 7, mem_r8(a + 0xB) ? 0x42u : 0x40u);
        ot_link(t1_op_slot(ot), p);
        return a + 20;
    }
    default: return a;
    }
}

void t1_screen_cb(u32 i)
{
    const u32 fn = mem_r32(0x800DD950u + 4 * i);
    switch (fn) {
    case 0x800DC42Cu: case 0x800DC5E4u: case 0x800DC694u: case 0x800DC69Cu:
    case 0x800DC6A4u: case 0x800DC6ACu: case 0x800DC6B4u: case 0x800DC6BCu:
        
        return;
    case 0x800DC434u: t1_menu_text(); return;
    case 0x800DC5ECu: t1_text_list(); return;
    default:
        call_by_address(fn, "a screen callback of overlay 1", 0, 0, 0, 0);
    }
}

/* 800DC434 */
void t1_menu_text(void)
{
    
    GUEST_FRAME(f, 0x20);
    const bool dl = t1_card_status(0) == 5 || t1_card_status(1) == 5;
    const bool reopen = (mem_r32(scene() + 0x964) & 1u) != 0;
    t1_prim_mode(4);
    t1_text_semi(2);
    t1_text_fold(1, 0x1E, 0x28);
    t1_text_fold_at(((u32)(t1_fade_value(3))));
    t1_prim_rgb(0x80, 0x80, 0x80);
    t1_prim_origin(0x6A, 0x96);
    t1_printf(0x800CC5B8u, 0, 0, 0);
    void entry(bool on, u32 y, u32 s) {
        t1_prim_origin(0x6A, y);
        if (on) {
            t1_printf(s, 0, 0, 0);
            return;
        }
        t1_text_semi(1);
        t1_prim_rgb(8, 0x30, 0x28);
        t1_printf(s, 0, 0, 0);
        t1_text_semi(2);
        t1_prim_rgb(0x80, 0x80, 0x80);
    }
    entry(dl, 0xCC, 0x800CC5C4u);
    entry(reopen, 0x101, 0x800CC5D0u);
    t1_text_fold(1, 0x1E, 0x28);
    t1_text_fold_at(((u32)(t1_fade_value(4))));
    t1_prim_rgb(0x80, 0x80, 0x80);
}

/* 800DC5EC */
void t1_text_list(void)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 st = mem_r32(K_STATE);
    u32 s = mem_r32(st + 4 * mem_r8(st + 0x5C) + 0x64);
    t1_prim_mode(3);
    t1_text_semi(2);
    t1_text_fold(1, 0x1E, 0x28);
    t1_text_fold_at(((u32)(t1_fade_value(0xF))));
    t1_prim_rgb(0x80, 0x80, 0x80);
    for (u32 i = 0; i < 0x32; ++i, s += 8) {
        t1_prim_origin(mem_r16(s), mem_r16(s + 2));
        t1_printf(s + 4, 0, 0, 0);
    }
}
