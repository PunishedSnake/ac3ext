/*
 * mission_flow.c - translated from upstream AC3-decomp engine/sim/game/mission_flow.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/draw.h"
#include "logic/map_editor.h"

#define K_CD_RING (0x800BCBBCu)

#define K_PHASE_KIND (0x800BCEA8u)

#define K_MISSION_PARAMS (0x800BCEB0u)

#define K_END_TIMERS (0x800BCED0u)

#define K_AIR_STARTS (0x800BCF00u)

#define K_FX (0x800BCF90u)

#define K_MESSAGES (0x800BCFECu)

#define K_RADIO_QUEUE (0x800BD020u)

#define K_RADIO_STATE (0x800BD028u)

#define K_RADIO_STREAM (0x800BD01Cu)

#define K_RADIO_SCRIPTS (0x800BD02Cu)

#define K_RADIO_SCRIPT (0x800BD030u)

#define K_RADIO_CALLS (0x800BD034u)

#define K_RADIO_HOLD (0x800BCFD4u)

#define K_SUBTITLE_LINE (0x800BCE8Eu)

#define K_FACE (0x800BCE88u)

#define K_WARNING (0x800C7180u)

#define K_WRECK_TIMER (0x800C70D0u)

#define K_PLAYER_WEAPONS (0x800BD098u)

#define K_HEAP_LIMIT (0x801FB700u)

static u32 ms_of(void)
{ return mem_r32(G_MISSION); }

static u32 md_of(void)
{ return mem_r32(G_MISSION_DATA); }

static u32 params_of(void)
{ return mem_r32(K_MISSION_PARAMS); }

static u32 world_of(void)
{ return mem_r32(G_WORLD); }

static u32 scene_of(void)
{ return mem_r32(G_SCENE); }

static s32 mission_of(void)
{ return mem_r16s(mem_r32(G_SCENE) + 908); }

static bool paused(void)
{ return (mem_r32(mem_r32(G_SCENE)) & 0x20000000u) != 0; }

static void scene_or(u32 v)
{ mem_w32(mem_r32(G_SCENE), mem_r32(mem_r32(G_SCENE)) | v); }

/* 8002C6F4 */
void cd_pause(u32 on)
{
    
    const u32 r = mem_r32(K_CD_RING);
    mem_w8(r + 0x14C, 6);
    mem_w32(r + 0x148, 1);
    mem_w32(r + 0x150, on);
    mem_w32(r + 0x15C, 0);
    mem_w8(r + 0x14D, 0);
}

/* 8002C6A8 */
void cd_reset(u32 a, u32 b)
{
    
    for (u32 k = 0; k < 16; ++k) mem_w8(mem_r32(K_CD_RING) + 8 + 20 * k, 0);
    const u32 r = mem_r32(K_CD_RING);
    mem_w8(r + 0x14C, 1);
    mem_w32(r + 0x148, 1);
    mem_w32(r + 0x150, a);
    mem_w32(r + 0x15C, b);
    mem_w8(r + 0x14D, 0);
}

/* 80034718 */
void pause_menu(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 w = world_of();
    const u32 cur = w + 668;
    mem_w32(w, mem_r32(w) | 0x40u);
    if (g_pause_page) { pause_page_step(); return; }
    if (mem_r32(scene_of() + 304) & 1u) mem_w16(cur, mem_r16(cur) - 1u);
    if (mem_r32(scene_of() + 304) & 2u) mem_w16(cur, mem_r16(cur) + 1u);
    if (mem_r16s(cur) < 0) mem_w16(cur, 4 + pause_rows());
    if (mem_r16s(cur) >= (s32)(5 + pause_rows())) mem_w16(cur, 0);
    if (mem_r16(cur) == 1 && (mem_r32(scene_of() + 304) & 0xCu)) mem_w8(scene_of() + 925, mem_r8(scene_of() + 925) == 0);
    if (mem_r16(cur) == 2 && (mem_r32(scene_of() + 304) & 0xCu)) {
        mem_w8(scene_of() + 926, mem_r8(scene_of() + 926) == 0);
        view_flag(mem_r8(scene_of() + 926) == 0);
    }
    if (mem_r32(scene_of() + 300) & 0x40u) mem_w16(cur, 0);
    if (!(mem_r32(scene_of() + 300) & 0x10u)) return;
    const s32 c = mem_r16s(cur);
    if (c >= 5) {
        pause_page_open((u32)c - 5);
    } else if (c == 3) {
        scene_or(0x8000000u);
        mem_w32(world_of(), mem_r32(world_of()) | 0x40000000u);
    } else if (c == 0) {
        scene_or(0x8000000u);
    } else if (c == 4) {
        scene_or(0x8000000u);
        mem_w32(world_of(), mem_r32(world_of()) | 0x80000000u);
    }
}

/* 80034360 */
u32 pause_text(u32 x, u32 y, u32 ot, u32 p, u32 uv, u32 level)
{
    
    const u32 run = gr_pos(), tex = mem_r32(uv);
    GsRect *r = dr_rect(level | (level << 8) | (level << 16) | 0x66000000u, dr_pt(x, y), mem_r32(uv + 4));
    r->uv = (u16)tex; r->clut = (u16)(tex >> 16);
    return dr_link(ot, run, p);
}

/* 800346C0 */
u32 pause_mode(u32 ot, u32 p, u32 mode)
{
    
    const u32 run = gr_pos();
    dr_state((mode & 0x9FFu) | 0xE1000000u);
    return dr_link(ot, run, p);
}

/* 800343C8 */
u32 pause_box(u32 ot, u32 p, u32 rect, u32 kind)
{
    
    GUEST_FRAME(f, 16);
    const u32 x = mem_r16(rect), y = mem_r16(rect + 2), w = mem_r16(rect + 4), h = mem_r16(rect + 6);
    u32 clut, corner, edge, fill;
    if (kind == 1) {
        clut = 0x5DD6;
        corner = 0x76808080u;
        edge = 0x62000000u;
        fill = 0x62484848u;
    } else if (kind == 2) {
        clut = 0x5D56;
        corner = 0x76808080u;
        edge = 0x62000098u;
        fill = 0x620030F8u;
    } else {
        clut = 0x5D56;
        corner = 0x74808080u;
        edge = 0x60000098u;
        fill = 0x600030F8u;
    }
    const u32 run = gr_pos();
    void corner_at(u32 sx, u32 sy, u32 uv) {
        GsRect *r = dr_rect(corner, dr_pt(sx, sy), 0);
        r->uv = (u16)uv; r->clut = (u16)clut;
    }
    void rectangle(u32 col, u32 rx, u32 ry, u32 rw, u32 rh) { dr_rect(col, dr_pt(rx, ry), dr_pt(rw, rh)); }
    rectangle(fill, x + 8, y + h - 8, w - 16, 6);
    rectangle(fill, x + 2, y + 8, w - 4, h - 16);
    rectangle(fill, x + 8, y + 2, w - 16, 6);
    rectangle(edge, x + 8, y + h - 2, w - 16, 2);
    rectangle(edge, x + 8, y, w - 16, 2);
    rectangle(edge, x + w - 2, y + 8, 2, h - 16);
    rectangle(edge, x, y + 8, 2, h - 16);
    corner_at(x + w - 8, y + h - 8, 0x50F8);
    corner_at(x, y + h - 8, 0x50E8);
    corner_at(x + w - 8, y, 0x40F8);
    corner_at(x, y, 0x40E8);
    return dr_link(ot, run, p);
}

/* 80034930 */
u32 pause_draw(u32 ot, u32 p)
{
    
    if (g_pause_page) return pause_page_draw(ot, p);
    GUEST_FRAME(f, 64);
    const u32 box = FRAME_AT(f, 0x18), menu = FRAME_AT(f, 0x20);
    mem_w32(box, mem_r32(0x800BCBC0u));
    mem_w32(box + 4, mem_r32(0x800BCBC4u));
    mem_w32(menu, mem_r32(0x800BCBC8u));
    mem_w32(menu + 4, mem_r32(0x800BCBCCu));
    const u32 cur = world_of() + 668;
    const u32 kRowY = 0x800B0AE0u;
    void text(s32 dx, u32 row, u32 uv, u32 level) {
        mem_w32(FRAME_AT(f, 0x10), uv);
        mem_w32(FRAME_AT(f, 0x14), level);
        const u32 x = ((u32)(mem_r16s(menu) + dx));
        const u32 y = ((u32)(mem_r16s(menu + 2))) + mem_r32(kRowY + 4 * row) + 5;
        p = pause_text(x, y, ot, p, uv, level);
    }
    void rows_end(u32 row) { p = pause_mode(ot, p, mem_r16s(cur) == ((s32)(row)) ? 0x35 : 0x55); }
    u32 lit(u32 row) { return mem_r16s(cur) == ((s32)(row)) ? 0x60u : 0x40u; }
    text(6, 0, 0x800B0A60u, lit(0));
    rows_end(0);
    const u32 l1 = lit(1);
    text(6, 1, 0x800B0A98u, l1);
    text(51, 1, 0x800B0A90u, l1);
    text(113, 1, 0x800B0A70u + 8 * mem_r8(scene_of() + 925), l1);
    rows_end(1);
    const u32 l2 = lit(2);
    text(6, 2, 0x800B0A68u, l2);
    text(114, 2, mem_r8(scene_of() + 926) ? 0x800B0A70u : 0x800B0A78u, l2);
    rows_end(2);
    const u32 l3 = lit(3);
    text(6, 3, 0x800B0AA0u, l3);
    text(25, 3, 0x800B0AA8u, l3);
    text(80, 3, 0x800B0A88u, l3);
    rows_end(3);
    const u32 l4 = lit(4);
    text(6, 4, 0x800B0A80u, l4);
    text(80, 4, 0x800B0A88u, l4);
    rows_end(4);
    /* (pause_pages.c: eleven lines a row, as the game's own) */
    u32 row_y(u32 row) { return row < 5 ? mem_r32(kRowY + 4 * row) : mem_r32(kRowY + 16) + 11 * (row - 4); }
    for (u32 k = 0; k < pause_rows(); ++k) {
        p = pause_word(ot, p, (u32)mem_r16s(menu) + 6, (u32)mem_r16s(menu + 2) + row_y(5 + k) + 5, lit(5 + k), pause_row_name(k));
        rows_end(5 + k);
    }
    mem_w16(box + 6, mem_r16(box + 6) + 11 * pause_rows());
    mem_w16(menu + 2, mem_r16(menu + 2) + row_y((u32)mem_r16s(cur)));
    p = pause_box(ot, p, menu, 1);
    p = pause_mode(ot, p, 0x55);
    p = pause_box(ot, p, box, 2);
    mem_w32(FRAME_AT(f, 0x10), 0x800B0A58u);
    mem_w32(FRAME_AT(f, 0x14), 0xC0);
    p = pause_text(0x7D, 0x4A, ot, p, 0x800B0A58u, 0xC0);
    return pause_mode(ot, p, 0x15);
}

/* 80033DC0 */
int g_tail_drew;        /* a tick's end drew over its picture (noise): the picture before the next tick's cannot have it (smooth.c) */
u32 world_frame(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 run = gr_pos();
    if (!mem_r8(scene_of() + 933)) mission_mode_update();
    g_tail_drew = gr_pos() != run;
    if (!paused()) mem_w32(world_of() + 12, mem_r32(world_of() + 12) + 1);
    const u32 wf = mem_r32(world_of());
    if (wf & 0x40000000u) {
        mem_w32(world_of(), wf & 0xBFFFFFFFu);
        request_exit(0x10000000u, 0);
    } else if (wf & 0x80000000u) {
        mem_w8(scene_of() + 2391, 1);
        mem_w32(world_of(), mem_r32(world_of()) & 0x7FFFFFFFu);
        request_exit(0x800000u, 0);
    }
    const u32 w = world_of();
    if (!(mem_r32(w) & 0x20000000u)) return 0;
    const u32 x = mem_r32(G_EXIT);
    const u32 old = mem_r32(w + 4), old_k = mem_r32(w + 8);
    mem_w32(w, mem_r32(w) & ~0x20000000u);
    mem_w32(w + 4, mem_r32(x + 112));
    mem_w32(w + 12, 0);
    mem_w32(w + 8, mem_r32(x + 116));
    return phase_change(old, old_k);
}

/* 80032080 */
u32 phase_change(u32 old, u32 old_k)
{
    
    GUEST_FRAME(f, 40);
    const u32 now = mem_r32(world_of() + 4), k = mem_r32(world_of() + 8);
    u32 flow = 0;
    if (old == 64) phase_leave_64();
    if (now == 2) phase_enter_intro(k);
    if (now == 16) phase_enter_16(k);
    if (now == 128) phase_enter_128();
    if (now == 1024) phase_enter_restart(k);
    if (now == 0x4000) phase_enter_4000(k);
    if (now == 8) phase_script_8(old_k);
    if (now == 64) phase_script_64(old_k);
    if (now == 0x2000) phase_script_2000(old_k);
    if (now == 0x10000 || now == 0x80000) phase_script_end(old_k);
    u32 leave(u32 code) {
        sound_reset();
        cd_reset(0, 0);
        return code;
    }
    if (now == 1) {
        flow = mem_r32(0x800B09D4u);
        cd_reset(0, 0);
    }
    if (now == 2) flow = mem_r32(0x800B09D8u);
    if (now == 16) flow = mem_r32(0x800B09DCu);
    if (now == 128) flow = mem_r32(0x800B09E0u);
    if (now == 1024) flow = mem_r32(0x800B09E4u);
    if (now == 0x4000) flow = mem_r32(0x800B09E8u);
    if (now == 0x20000) flow = mem_r32(0x800B09ECu);
    if (now == 0x100000) flow = mem_r32(0x800B09F0u);
    if (now == 0x200000) flow = mem_r32(0x800B09F4u);
    if (now == 0x4000000) flow = mem_r32(0x800B0A0Cu);
    if (now == 0x10000000) {
        const u32 c = scene_of() + 940;
        const u32 code = mem_r32(0x800B0A00u);
        mem_w16(c, mem_r16(c) + 1u);
        flow = leave(code);
    }
    if (now == 0x400000) flow = leave(mem_r32(0x800B09F8u));
    if (now == 0x800000) flow = leave(mem_r32(0x800B09FCu));
    if (now == 0x1000000) flow = leave(mem_r32(0x800B0A04u));
    if (now == 0x2000000) flow = leave(mem_r32(0x800B0A08u));
    return flow;
}

/* 80031E64 */
void phase_enter_intro(u32 k)
{
    
    GUEST_FRAME(f, 24);
    msn_vm_exec(mem_r32(md_of() + 4 * k + 8));
    intro_setup();
}

/* 80031EA4 */
void phase_enter_16(u32 k)
{
    
    GUEST_FRAME(f, 24);
    msn_vm_exec(mem_r32(md_of() + 4 * k + 472));
    phase16_setup();
}

/* 80031F24 */
void phase_enter_restart(u32 k)
{
    
    GUEST_FRAME(f, 24);
    msn_vm_exec(mem_r32(md_of() + 4 * k + 568));
    restart_setup();
}

/* 80031F64 */
void phase_enter_4000(u32 k)
{
    
    GUEST_FRAME(f, 24);
    view_reset();
    msn_vm_exec(mem_r32(md_of() + 4 * k + 536));
}

/* 800798A8 */
void view_reset(void)
{
    
    GUEST_FRAME(f, 32);
    const u32 w = world_of();
    const u32 a = mem_r32(w + 580);
    view_init(mem_r32(w + 40), 296, mem_r16(a + 12), mem_r16(a + 14), mem_r32(mem_r32(G_EXIT) + 12) + 4);
}

/* 80077880 */
void view_init(u32 v, u32 h, u32 a3, u32 a4, u32 angles)
{
    
    GUEST_FRAME(f, 24);
    mem_w16(v + 28, ((u32)(-160)));
    mem_w16(v + 30, ((u32)(-120)));
    mem_w32(v, 0);
    mem_w16(v + 36, h);
    mem_w32(v + 196, 0);
    mem_w32(v + 200, 0);
    mem_w16(v + 32, 320);
    mem_w16(v + 34, 240);
    mem_w16(v + 40, a3);
    mem_w16(v + 42, a4);
    mem_w16(v + 44, mem_r16(angles) << 6);
    mem_w16(v + 46, mem_r16(angles + 2) << 6);
    const u32 az = mem_r16(angles + 4);
    mem_w32(v + 8, ((u32)(-4915200)));
    mem_w32(v + 4, 0);
    mem_w32(v + 12, 0);
    for (size_t _i1 = 0; _i1 < 6; ++_i1) { const u32 o = ((const u32[]){20u, 22u, 24u, 180u, 182u, 184u})[_i1]; mem_w16(v + o, 0); }
    mem_w32(v + 188, 0xFFFFFFFFu);
    mem_w32(v + 192, 0xFFFFFFFFu);
    mem_w32(v + 236, 0);
    mem_w32(v + 240, 0);
    for (size_t _i2 = 0; _i2 < 3; ++_i2) { const u32 o = ((const u32[]){284u, 286u, 288u})[_i2]; mem_w16(v + o, 0); }
    mem_w16(v + 48, az << 6);
    for (size_t _i3 = 0; _i3 < 3; ++_i3) { const u32 o = ((const u32[]){268u, 272u, 276u})[_i3]; mem_w32(v + o, 0); }
    for (size_t _i4 = 0; _i4 < 3; ++_i4) { const u32 o = ((const u32[]){324u, 326u, 328u})[_i4]; mem_w16(v + o, 0); }
    for (size_t _i5 = 0; _i5 < 9; ++_i5) { const u32 o = ((const u32[]){308u, 312u, 316u, 292u, 296u, 300u, 332u, 336u, 340u})[_i5]; mem_w32(v + o, 0); }
    mem_w16(v + 348, 0);
    mem_w16(v + 350, 0);
    mem_w32(v + 80, mem_r8(scene_of() + 927) ? 2u : 1u);
    view_set(v, mem_r32(v + 80), slot(mem_r32(v + 200)));
}

/* 80053DA0 */
void mission_timer_setup(void)
{
    
    const u32 ms = ms_of(), k = mem_r32(world_of() + 8);
    mem_w32(ms + 16, 0);
    mem_w8(ms + 28, mem_r8(params_of() + k + 52));
    const u32 k2 = mem_r32(world_of() + 8);
    if (mem_r8(params_of() + k2 + 52) == 1) mem_w32(ms_of() + 20, mem_r32(params_of() + 4 * k2 + 56));
}

/* 8004DB40 */
void air_phase_units(void)
{
    
    GUEST_FRAME(f, 40);
    const u32 want = mem_r8(0x800B1FC0u + mem_r32(world_of() + 8));
    const u32 any = want & 0xF0u;
    for (u32 k = 2; k < 32; ++k) {
        const u32 e = slot(k);
        if (!(mem_r32(e) & 0x4000u) || mem_r16s(e + 78) <= 0) continue;
        const u32 d = mem_r32(mem_r32(G_SLOT_RECORDS) + (k << 6) + 12);
        const u32 a = mem_r8(d + 29);
        if (a == want || a == any) air_show(k);
        const u32 b = mem_r8(d + 30);
        if (b == want || b == any) air_activate(k);
    }
}

/* 8004E620 */
void ground_phase_units(void)
{
    
    GUEST_FRAME(f, 40);
    const u32 want = mem_r8(0x800B2024u + mem_r32(world_of() + 8));
    const u32 any = want & 0xF0u;
    for (u32 k = 0; k < 32; ++k) {
        const u32 e = slot(32 + k);
        if (!(mem_r32(e) & 0x4000u) || mem_r16s(e + 78) <= 0) continue;
        const u32 d = mem_r32(mem_r32(G_GROUND_RECORDS) + 40 * k + 8);
        const u32 a = mem_r8(d + 29);
        if (a == want || a == any) ground_show(k);
        const u32 b = mem_r8(d + 30);
        if (b == want || b == any) ground_activate(k);
    }
    const u32 k = mem_r32(world_of() + 8);
    if (mem_r16(scene_of() + 908) == 13 && !k) zone_timers_reset();
    if (mem_r16(scene_of() + 908) == 21 && mem_r32(world_of() + 8) == 1) run_script_328();
    if (mem_r16(scene_of() + 908) == 43 && !mem_r32(world_of() + 8)) scripts_run_reset();
    if (mem_r16(scene_of() + 908) == 55 && !mem_r32(world_of() + 8)) ground_shuffle();
    lock_reset();
}

/* 80051824 */
void lock_reset(void)
{
    
    mem_w8(0x800BCFF0u, 0xFF);
    mem_w8(0x800BCFF1u, 0xFF);
    mem_w32(0x800BCFF4u, 0x100000);
}

/* 80053B24 */
void ground_swap(u32 a, u32 b)
{
    
    const u32 p = mem_r32(G_GROUND_RECORDS) + 40 * a + 24;
    const u32 q = mem_r32(G_GROUND_RECORDS) + 40 * b + 24;
    const u32 t = mem_r32(p);
    mem_w32(p, mem_r32(q));
    mem_w32(q, t);
}

/* 800539D0 */
void ground_shuffle(void)
{
    
    GUEST_FRAME(f, 48);
    for (u32 i = 0; i < 4; ++i) {
        const u32 a = mem_r8(0x800B20C8u + i);
        if (lib_rand() & 1) ground_swap(a, a + 1);
    }
    for (u32 i = 0; i < 6; ++i) {
        const u32 a = mem_r8(0x800B20CCu + i);
        switch (lib_rand() % 6) {
        case 1: ground_swap(a + 1, a + 2); break;
        case 2: ground_swap(a, a + 1); break;
        case 3:
            ground_swap(a, a + 1);
            ground_swap(a + 1, a + 2);
            break;
        case 4:
            ground_swap(a + 1, a + 2);
            ground_swap(a, a + 1);
            break;
        case 5: ground_swap(a, a + 2); break;
        default: break;
        }
    }
}

/* 80030464 */
void alert_channels_init(void)
{
    
    GUEST_FRAME(f, 24);
    alert_levels_reset();
    alert_channels_open(2);
}

/* 80030178 */
void alert_levels_reset(void)
{
    
    mem_w32(0x800BCEA0u, 0xFFFFFF00u);
    mem_w16(0x800BCEA4u, 0x5400);
    mem_w8(0x800BCEA6u, 0x55);
}

/* 8002F500 */
void alert_channels_open(u32 n)
{
    
    GUEST_FRAME(f, 56);
    mem_w32(0x800C6610u, n);
    u32 k = 0;
    for (; ((s32)(k)) < ((s32)(n)); ++k) {
        const u32 c = 0x800C6610u + k;
        mem_w8(c + 4, 6 + 3 * k);
        mem_w8(c + 8, 7 + 3 * k);
        mem_w8(c + 12, 8 + 3 * k);
        const u32 a = 0x800C6630u + 92 * k;
        mem_w32(a, 0);
        mem_w32(a + 8, 0xFFFFFFFFu);
        fade_reset(0x800C6654u + 92 * k);
        mem_w8(a + 48, 0);
        for (u32 o = 80; o <= 90; o += 2) mem_w16(a + o, 0);
    }
    for (; k < 4; ++k) {
        const u32 c = 0x800C6610u + k;
        mem_w8(c + 4, 0xFF);
        mem_w8(c + 8, 0xFF);
        mem_w8(c + 12, 0xFF);
    }
}

/* 8002F620 */
void alert_channels_stop(void)
{
    
    GUEST_FRAME(f, 48);
    mem_w32(0x800C6610u, 0);
    for (u32 k = 0; k < 4; ++k) {
        const u32 c = 0x800C6610u + k;
        voice_release(mem_r8(c + 4));
        voice_release(mem_r8(c + 8));
        voice_release(mem_r8(c + 12));
        mem_w8(c + 4, 255);
        mem_w8(c + 8, 255);
        mem_w8(c + 12, 255);
        const u32 a = 0x800C6630u + 92 * k;
        mem_w32(a, 0);
        mem_w32(a + 8, 0xFFFFFFFFu);
        fade_reset(0x800C6654u + 92 * k);
        mem_w8(a + 48, 0);
    }
}

/* 8006C530 */
void weapons_reset(void)
{
    
    const u32 wp = mem_r32(G_WEAPONS);
    mem_w32(wp + 4, 0);
    mem_w32(wp, 0);
    for (u32 k = 0; k < 64; ++k) {
        mem_w8(wp + 8 + k, 0xFF);
        mem_w8(wp + 72 + k, 0);
        mem_w8(wp + 136 + k, 0);
    }
    mem_w32(wp + 5452, 0);
    for (u32 o = 13276; o >= 13264; o -= 4) mem_w32(wp + o, 0);
    mem_w32(wp + 5448, 0);
    mem_w32(wp + 13280, 0);
}

/* 80027410 */
u32 mem_alloc(u32 n)
{
    
    GUEST_FRAME(f, 24);
    const u32 c = mem_r32(scene_of() + 28);
    const u32 size = ((n + 3) >> 2) << 2;
    mem_w32(scene_of() + 28, c + size);
    if (K_HEAP_LIMIT >= c + size) return c;
    unported(0x800ADFB8u, "MemAlloc's overflow message");
    return 0;
}

/* 80027478 */
u32 mem_peek(u32 n)
{
    
    GUEST_FRAME(f, 24);
    const u32 size = ((n + 3) >> 2) << 2;
    const u32 end = mem_r32(scene_of() + 28) + size;
    if (K_HEAP_LIMIT >= end) return mem_r32(scene_of() + 28);
    unported(0x800ADFB8u, "MemNoAlloc's overflow message");
    return 0;
}

/* 8002759C */
u32 word_copy(u32 dst, u32 src, u32 n)
{
    
    for (s32 i = 0; i < ((s32)(n)); ++i, dst += 4, src += 4) mem_w32(dst, mem_r32(src));
    return dst;
}

/* 80073928 */
void player_start_mode(u32 start)
{
    
    const s32 type = mem_r16s(slot(0) + 72);
    const u32 i = start & 0xFFu;
    const u32 rec = 0x800B3B94u + 56 * i;
    void runway(u32 kind) {
        mem_w32(0x800BCE14u, kind);
        mem_w32(0x800BCE1Cu, 0x800B3E6Cu + 20 * i);
        mem_w32(0x800BCE20u, 0x800B3EBCu + ((u32)(16 * type)));
    }
    if (start & 0x100u) {
        mem_w32(0x800BCE14u, 0);
        mem_w32(0x800BCE18u, rec);
    } else if (start & 0x200u) {
        mem_w32(0x800BCE14u, 1);
        mem_w32(0x800BCE18u, rec);
    } else if (start & 0x400u) {
        runway(2);
    } else if (start & 0x800u) {
        runway(3);
    } else if (start & 0x1000u) {
        mem_w32(0x800BCE14u, 4);
    } else if (start & 0x2000u) {
        mem_w32(0x800BCE14u, 5);
        mem_w32(0x800BCE18u, rec);
    } else if (start & 0x4000u) {
        mem_w32(0x800BCE14u, 6);
        mem_w32(0x800BCE18u, rec);
    }
}

/* 8007961C */
void view_start(u32 start)
{
    
    GUEST_FRAME(f, 24);
    const u32 mode = (start & 0x6300u) ? 1024u : mem_r8(scene_of() + 927) ? 2u : 1u;
    view_set(mem_r32(world_of() + 40), mode, slot(0));
    view_flag(1);
}

/* 800794D8 */
void view_follow_player(u32 alt)
{
    
    GUEST_FRAME(f, 24);
    const u32 v = mem_r32(world_of() + 40);
    if (mem_r32(v + 80) & 0x800u) return;
    view_set(v, alt ? 2u : 1u, slot(0));
    view_flag(1);
}

/* 80076290 */
void player_mode_80076290(void)
{
    
    const u32 p = mem_r32(G_PLAYER);
    mem_w32(p, 1);
    mem_w32(p + 4, 0x1000000);
    mem_w32(p + 8, 0);
}

/* 800762B0 */
void player_mode_800762B0(void)
{
    
    const u32 p = mem_r32(G_PLAYER);
    mem_w32(p, 1);
    mem_w32(p + 4, 0x2000000);
    mem_w32(p + 8, 0);
}

/* 800762D0 */
void player_mode_800762D0(void)
{
    
    const u32 p = mem_r32(G_PLAYER);
    mem_w32(p, 2048);
    mem_w32(p + 4, 4);
    mem_w32(p + 8, 0);
}

/* 80076DBC */
void player_mode_80076DBC(void)
{
    
    const u32 p = mem_r32(G_PLAYER);
    mem_w32(p + 16, 0);
    mem_w32(mem_r32(K_PLAYER_WEAPONS) + 36, 0);
    mem_w32(p, 1024);
    mem_w32(p + 4, 0x2000);
    mem_w32(p + 8, 0);
}

/* 800762F0 */
void player_mode_hold(u32 a)
{
    
    const u32 p = mem_r32(G_PLAYER);
    const u32 v = mem_r32(p);
    mem_w32(p + 4, a ? 2u : 0x400000u);
    mem_w32(p + 8, 0);
    mem_w32(p, v | 0x40u);
}

/* 8004CE9C */
void message_reset(void)
{
    
    const u32 p = mem_r32(K_MESSAGES);
    mem_w32(p + 272, 0);
    mem_w32(p + 284, 255);
}

/* 800849EC */
void effects_reset(void)
{
    
    const u32 fx = mem_r32(K_FX);
    for (u32 k = 0; k < 3; ++k) {
        mem_w32(fx + 1536 + 4 * k, 0);
        mem_w32(fx + 4236 + 4 * k, 0);
    }
    for (s32 k = 9; k >= 0; --k) mem_w32(fx + 4248 + 4 * ((u32)(k)), 0);
    mem_w32(fx + 14020, 0);
    for (s32 k = 31; k >= 0; --k) mem_w32(fx + 14040 + 20 * ((u32)(k)), 0);
    mem_w32(fx + 13248, 0);
    mem_w32(fx + 14664, 0);
    mem_w32(fx + 14668, 0);
    mem_w32(fx + 14692, 0);
    mem_w32(fx + 15144, 0);
}

/* 8003A07C */
void target_hud_reset(void)
{
    
    mem_w8(0x800C6D69u, 0xFF);
    mem_w8(0x800C6D6Fu, 0);
    mem_w16(0x800C6D66u, 0);
    mem_w8(0x800C6D68u, 0);
    mem_w8(0x800C6D6Au, 0);
    mem_w8(0x800C6D6Bu, 0);
    mem_w8(0x800C6D6Cu, 0x83);
    mem_w8(0x800C6D6Du, 0);
    mem_w8(0x800C6D71u, 0);
}

/* 8004E80C */
void ground_start_units(void)
{
    
    GUEST_FRAME(f, 40);
    if (mem_r8(0x800B1FC4u + 4 * mem_r32(K_PHASE_KIND)) - 5u >= 2u) return;
    for (u32 k = 0; k < 32; ++k) {
        const u32 e = slot(32 + k);
        if (!(mem_r32(e) & 0x4000u) || mem_r16s(e + 78) <= 0) continue;
        const u32 t = mem_r8(mem_r32(mem_r32(G_GROUND_RECORDS) + 40 * k + 8) + 29);
        if (t == 17 || t == 16) ground_show(k);
    }
}

/* 8004DC38 */
void wingmen_start(void)
{
    
    GUEST_FRAME(f, 48);
    const u32 rec = 0x800B1FC4u + 4 * mem_r32(K_PHASE_KIND);
    const u32 kind = mem_r8(rec);
    bool stand_down = true;
    if (kind - 2u >= 2u && kind >= 2 && (kind != 7 || mission_of() == 7)) stand_down = false;
    if (stand_down) {
        for (u32 k = 2; k < 32; ++k) {
            const u32 e = slot(k);
            const u32 v = mem_r32(e);
            if ((v & 0x40u) && (mem_r32(G_SLOT_FLAGS + 4 * k) & 0x400000u)) mem_w32(e, v & 0xFFFFFBFFu);
            else mem_w32(e, mem_r32(e) & 0xFFFFBFFFu);
        }
    }
    for (u32 i = 0; i < 2; ++i) {
        const u32 s = mem_r8(rec + 2 + i);
        if (!s) continue;
        const u32 e = slot(s);
        mem_w32(e, mem_r32(e) | 0x4000u);
        const u32 ai = mem_r32(G_AI_INFO) + 184 * s;
        air_show(s);
        air_activate(s);
        mem_w8(ai + 28, 8);
        mem_w8(ai + 29, 0);
        mem_w8(ai + 30, 0);
        mem_w32(ai + 56, 0);
        mem_w8(ai + 62, 0);
        mem_w8(ai + 100, 0);
        const u32 fl = G_SLOT_FLAGS + 4 * s;
        mem_w32(fl, mem_r32(fl) & ~0x100000u);
        for (size_t _i6 = 0; _i6 < 3; ++_i6) { const u32 o = ((const u32[]){4u, 6u, 8u})[_i6]; mem_w16(ai + o, 0); }
        for (size_t _i7 = 0; _i7 < 3; ++_i7) { const u32 o = ((const u32[]){12u, 16u, 20u})[_i7]; mem_w32(ai + o, 0); }
        for (size_t _i8 = 0; _i8 < 3; ++_i8) { const u32 o = ((const u32[]){128u, 130u, 132u})[_i8]; mem_w16(ai + o, 0); }
        switch (mem_r8(rec)) {
        case 2:
        case 3: {
            const u32 w = slot(s), p = slot(0);
            for (u32 o = 8; o <= 20; o += 4) mem_w32(w + o, mem_r32(p + o));
            mem_w32(w + 16, mem_r32(w + 16) + 0x1000000u);
            mem_w32(w + 12, mem_r32(w + 12) - 0x100000u);
            if (mem_r32s(scene_of() + 916) >= 2) {
                mem_w32(w + 8, (lib_rand() & 1) ? mem_r32(w + 8) + 0x400000u : mem_r32(w + 8) - 0x400000u);
            }
            mem_w32(w + 24, mem_r32(p + 24));
            mem_w32(w + 28, mem_r32(p + 28));
            for (u32 o = 56; o <= 68; o += 4) mem_w32(w + o, mem_r32(p + o));
            mem_w32(w + 40, mem_r32(p + 64));
            mem_w8(ai + 61, 19);
            break;
        }
        case 5:
        case 6: {
            const u32 r = mem_r32(K_AIR_STARTS) + 44 * s;
            for (u32 o = 0; o < 24; o += 4) mem_w32(e + 8 + o, mem_r32(r + 4 + o));
            mem_w8(ai + 61, 20);
            break;
        }
        case 7: {
            const u32 w = slot(s), p = slot(0);
            for (u32 o = 8; o <= 20; o += 4) mem_w32(w + o, mem_r32(p + o));
            mem_w32(w + 8, mem_r32(w + 8) + 150u * mem_r32(p + 56));
            mem_w32(w + 16, mem_r32(w + 16) + 150u * mem_r32(p + 64));
            mem_w32(w + 24, mem_r32(p + 24));
            mem_w32(w + 28, mem_r32(p + 28));
            mem_w8(ai + 61, i ? 22 : 21);
            break;
        }
        default: break;
        }
    }
}

/* 8006CB30 */
u32 player_mode(void)
{
    
    return mem_r32(mem_r32(G_PLAYER));
}

/* 8005650C */
u32 radio_busy(void)
{
    
    return mem_r32(K_RADIO_STATE);
}

/* 800304CC */
void alert_channels_stop_frame(void)
{
    
    GUEST_FRAME(f, 24);
    alert_channels_stop();
}

/* 80042524 */
void warning_reset(void)
{
    
    mem_w32(K_WARNING, 0xFFFFFFFFu);
    mem_w32(K_WARNING + 4, 0);
    mem_w8(K_WARNING + 8, 0);
    mem_w8(K_WARNING + 12, 0);
}

/* 8004287C */
void warning_raise(u32 k)
{
    
    const s32 cur = mem_r32s(K_WARNING);
    if (cur != -1 && !(((s32)(k)) < cur)) return;
    const u32 e = 0x800B149Cu + 4 * k;
    mem_w32(K_WARNING, k);
    mem_w8(K_WARNING + 8, 1);
    mem_w32(K_WARNING + 4, ((u32)(mem_r16s(e))));
    mem_w16(K_WARNING + 10, 0);
    mem_w8(K_WARNING + 9, mem_r8(e + 2));
    mem_w8(K_WARNING + 12, 1);
    mem_w16(K_WARNING + 14, 0);
    mem_w8(K_WARNING + 13, mem_r8(e + 3));
}

/* 8004596C */
void wrecks_clear(void)
{
    
    GUEST_FRAME(f, 32);
    for (u32 k = 2; k < 32; ++k)
        if (mem_r32(G_SLOT_FLAGS + 4 * k) & 2u) entity_destroy(k);
    for (u32 k = 2; k < 64; ++k) {
        const u32 e = slot(k);
        const u32 fl = G_SLOT_FLAGS + 4 * k;
        if (!(mem_r32(fl) & 4u)) continue;
        mem_w8(K_WRECK_TIMER + k, 0);
        mem_w32(fl, mem_r32(fl) & ~4u);
        mem_w32(e, mem_r32(e) & ~0x4000u);
    }
}

/* 8009423C */
void scenery_fires(u32 k)
{
    
    GUEST_FRAME(f, 48);
    u32 t, n;
    switch (k) {
    case 0: t = 0x800B445Cu; n = 7; break;
    case 1: t = 0x800B445Cu; n = 5; break;
    case 2: t = 0x800B44B0u; n = 5; break;
    case 3: t = 0x800B44ECu; n = 12; break;
    case 4: t = 0x800B457Cu; n = 10; break;
    default: return;
    }
    for (u32 i = 0; i < n; ++i, t += 12) {
        const u32 e = pool_take(mem_r32(K_FX) + 14020, 1, 5);
        if (!e) break;
        mem_w16(e, 2 * i + ((u32)(lib_rand() & 1)));
        mem_w16(e + 2, 0x7FFF);
        mem_w32(e + 4, mem_r32(t));
        mem_w32(e + 8, mem_r32(t + 4));
        mem_w32(e + 16, 0x80089CD8u);
        mem_w32(e + 12, mem_r32(t + 8));
    }
}

/* 800371C4 */
void mission_mode_update(void)
{
    
    GUEST_FRAME(f, 56);
    const u32 player = slot(0);
    mission_frame();
    const u32 w = world_of();
    const u32 sub = mem_r32(w + 4);
    void abort_to(u32 arg) {
        mem_w8(ms_of() + 42, 5);
        mem_w8(ms_of() + 41, 9);
        request_exit(8, arg);
        scene_or(0x10000000u);
    }
    if (sub & 2u) {
        const u32 ms = ms_of();
        scene_or(0x10000000u);
        if (!mem_r32(w + 8)) wing_begin();
#if defined(AC3_SCRIPTED) || defined(AC3_DEBUG)
        if (!mem_r32(w + 8) && mem_r32s(w + 12) == 4) palette_fades_check();
#endif
        if (mem_r8(ms + 63) == 1 && !mem_r32(w + 8)) {
            const s32 t = mem_r32s(w + 12);
            if (t < 16 && !builder_opening()) mem_w32(world_of() + 20, noise_fade(mem_r32(w + 16) + 4, mem_r32(w + 20), 4096 - (t << 8)));
        }
        if (!mem_r32(world_of() + 12)) {
            const s32 mission = mission_of();
            if (mission == 42) player_mode_800762B0();
            else if (!mem_r32(world_of() + 8) && (mission == 6 || mission == 14 || mission == 44)) player_mode_hold(0);
            else player_mode_800762D0();
            view_follow_player_by_option();
        }
        if (player_mode() & 0x7000u) {
            mem_w8(ms_of() + 41, 9);
            mem_w8(ms_of() + 42, 5);
            request_exit(8, 1);
            scene_or(0x10000000u);
            radio_stop();
            cd_cancel_streams();
            return;
        }
        if (mem_r32s(world_of() + 12) >= 61 && !radio_busy()) {
            if (mission_of() == 42) player_mode_80076290();
            else player_mode_flying();
            view_follow_player(mem_r8(scene_of() + 927));
            request_exit(4, mem_r32(world_of() + 8));
            const u32 w2 = world_of();
            mem_w32(scene_of(), mem_r32(scene_of()) & ~0x10000000u);
            if (!g_free_flight.active) message_show(mem_r8(params_of() + mem_r32(w2 + 8) + 72));
        }
        return;
    }
    if ((sub & 4u) && g_free_flight.active) { if (!paused()) free_flight_tick(); return; }
    if (sub & 4u) {
        bool stop_radio = false, stop_cd = false;
        if (player_mode() & 0x7000u) {
            abort_to(1);
            stop_radio = stop_cd = true;
        } else if (mem_r32(ms_of() + 16) == mem_r32(params_of() + 4 * mem_r32(world_of() + 8) + 36)) {
            abort_to(4);
            stop_radio = stop_cd = true;
        } else {
            const u32 pr = params_of();
            const s32 x = mem_r32s(player + 8), z = mem_r32s(player + 16);
            const s32 mission = mission_of();
            const bool out = x < mem_r32s(pr + 16) || mem_r32s(pr + 20) < x || z < mem_r32s(pr + 24) ||
                             mem_r32s(pr + 28) < z || (mission == 58 && mem_r32s(player + 12) > -3145728) ||
                             (mission == 42 && mem_r32(player + 12) + 245760000u > 0x124F8000u);
            if (out) {
                const s32 mi = mission_of();
                if (mi != 32 && mi != 47 && mi != 53) {
                    abort_to(8);
                    stop_radio = stop_cd = true;
                }
            } else if (mem_r8(ms_of() + 41) == 9) {
                request_exit(8, mem_r8(ms_of() + 39));
                const s32 mi = mission_of();
                scene_or(0x10000000u);
                stop_radio = mi == 6;
                stop_cd = true;
            }
        }
        if (stop_radio) radio_stop();
        if (stop_cd) cd_cancel_streams();
        s32 left = mem_r32s(params_of() + 4 * mem_r32(world_of() + 8) + 36) - mem_r32s(ms_of() + 16);
        bool beep = left < 1800;
        if (left == 1800) {
            message_show(10);
            mem_w8(ms_of() + 28, 1);
            mem_w32(ms_of() + 20, 1800);
            beep = false;
        }
        if (!beep && mem_r8(ms_of() + 28) == 1) {
            const s32 t = mem_r32s(ms_of() + 20);
            if (t < 1800) {
                left = t;
                beep = true;
            }
        }
        if (beep && left == 30 * (left / 30)) sound_play(left < 301 ? 57 : 56);
        return;
    }
    if (sub & 8u) {
        scene_or(0x10000000u);
        const u32 k = mem_r32(w + 8);
        if (!((k & 0x62u) == 0 && k)) {
            if (player_mode() & 0x7000u) {
                mem_w8(ms_of() + 41, 9);
                request_exit(8, 1);
                const u32 ms = ms_of();
                scene_or(0x10000000u);
                mem_w8(ms + 48, 0);
                radio_stop();
                mem_w8(ms_of() + 42, 5);
                return;
            }
        }
        if (mem_r32(world_of() + 8)) {
            const u32 kk = mem_r32(world_of() + 8);
            const u32 msg = (kk & 2u) ? 0u : (kk & 0x20u) ? 1u : (kk & 0x40u) ? 50u : 2u;
            if (!mem_r32(world_of() + 12)) {
                if (mission_of() == 58 && (mem_r32(world_of() + 8) & 8u)) player_mode_hold(0);
                else if (!(mem_r32(world_of() + 8) & 1u)) {
                    if (mission_of() == 42) player_mode_800762B0();
                    else player_mode_800762D0();
                }
                mem_w8(K_END_TIMERS + 12, 0);
            }
            u32 done;
            if (mission_of() == 6) {
                mem_w32(K_END_TIMERS + 4, 60);
                mem_w32(K_END_TIMERS + 8, 0);
                done = 90;
            } else {
                mem_w32(K_END_TIMERS + 8, 60);
                mem_w32(K_END_TIMERS + 4, 180);
                done = 210;
            }
            mem_w32(K_END_TIMERS, done);
            if (mem_r32(world_of() + 12) == mem_r32(K_END_TIMERS + 8)) message_show(msg);
            if (mem_r32s(world_of() + 12) >= mem_r32s(K_END_TIMERS + 4) && !mem_r8(K_END_TIMERS + 12) && !radio_busy()) {
                mem_w8(ms_of() + 49, 2);
                mem_w8(ms_of() + 48, 1);
                const u32 ms = ms_of();
                mem_w8(K_END_TIMERS + 12, 1);
                mem_w16(ms_of() + 50, 30);
                mem_w16(ms + 26, 0);
            }
            if (mem_r32s(world_of() + 12) >= mem_r32s(K_END_TIMERS) && mem_r8(K_END_TIMERS + 12) == 1 && !radio_busy() &&
                !mem_r8(ms_of() + 48)) {
                if (mem_r8(ms_of() + 41)) sound_reset();
                else alert_channels_stop_frame();
                radio_stop();
                warning_reset();
                mission_end();
            }
            return;
        }
        if (!mem_r32(world_of() + 12)) {
            s32 first = -1, done = 90;
            if (mem_r8(ms_of() + 41)) {
                const s32 mission = mission_of();
                player_mode_800762D0();
                if (mission == 6 && (mem_r8(ms_of() + 42) & 2u)) {
                    first = 0;
                    done = 30;
                } else if (mission == 23) {
                    first = 120;
                    done = 150;
                } else {
                    first = 60;
                }
            }
            mem_w32(K_END_TIMERS + 4, ((u32)(first)));
            mem_w32(K_END_TIMERS, ((u32)(done)));
        }
        if (mem_r32(world_of() + 12) == mem_r32(K_END_TIMERS + 4)) {
            mem_w8(ms_of() + 49, 2);
            mem_w8(ms_of() + 48, 1);
            const u32 ms = ms_of();
            mem_w16(ms_of() + 50, 30);
            mem_w16(ms + 26, 0);
        }
        if (mem_r32s(world_of() + 12) >= mem_r32s(K_END_TIMERS) && !radio_busy() && !mem_r8(ms_of() + 48)) {
            if (mem_r8(ms_of() + 41)) {
                sound_reset();
                effects_reset();
                wrecks_clear();
            } else {
                alert_channels_stop_frame();
            }
            warning_reset();
            radio_stop();
            mission_end();
        }
        return;
    }
    if (sub & 0x10u) {
        if (!mem_r32(world_of() + 12) && mission_of() == 46 && mem_r32(world_of() + 8) == 2) terrain_patch_1(0);
        return;
    }
    if (sub & 0x0021FFE0u) return;
    if (!(sub & 0x100000u)) return;
    if (!mem_r32(world_of() + 12)) {
        mem_w8(K_END_TIMERS + 13, 0);
        const s32 mission = mission_of();
        const u32 pl = FRAME_AT(f, 0x10);
        if (mission == 6 || mission == 9) {
            if (mission == 6) {
                mem_w32(pl, 0xC7C00000u);
                mem_w32(pl + 8, 0xD7C00000u);
                mem_w32(pl + 4, 0xFF448000u);
                mem_w16(pl + 16, 0);
                mem_w16(pl + 18, ((u32)(-8192)));
            } else {
                mem_w32(pl, 0);
                mem_w32(pl + 4, 0xFE2B4000u);
                mem_w32(pl + 8, 0);
                mem_w16(pl + 16, 0);
                mem_w16(pl + 18, 0);
            }
            mem_w16(pl + 20, 0);
            player_place(pl);
        }
        player_mode_hold(0);
        view_follow_player(mem_r8(scene_of() + 927));
        alert_channels_init();
    }
    if (mem_r32(world_of() + 12) == 30) radio_queue(mem_r8(ms_of() + 62), 0);
    if (!mem_r8(K_END_TIMERS + 13) && mem_r32s(world_of() + 12) >= 151) mem_w8(K_END_TIMERS + 13, radio_busy() == 0);
    if (mem_r8(K_END_TIMERS + 13) == 1) {
        mem_w8(ms_of() + 49, 2);
        mem_w8(ms_of() + 48, 1);
        mem_w8(K_END_TIMERS + 13, 2);
        const u32 ms = ms_of();
        mem_w16(ms_of() + 50, 30);
        mem_w16(ms + 26, 0);
    }
    if (mem_r8(K_END_TIMERS + 13) == 2 && !mem_r8(ms_of() + 48)) {
        mission_end();
        sound_reset();
    }
}

/* 800540E0 */
void mission_frame(void)
{
    
    GUEST_FRAME(f, 40);
    const u32 sub = mem_r32(world_of() + 4);
    const u32 k = mem_r32(world_of() + 8);
    if (sub == 2 && !g_free_flight.active) {
        if (mem_r16(scene_of() + 908) == 15 && !k && !mem_r32(world_of() + 12)) scenery_fires(3);
        if (mem_r16(scene_of() + 908) == 35 && !mem_r32(world_of() + 8) && !mem_r32(world_of() + 12)) scenery_fires(4);
        if (mem_r16(scene_of() + 908) == 46 && !mem_r32(world_of() + 12)) {
            if (!mem_r32(world_of() + 8)) scenery_fires(1);
            if (mem_r32(world_of() + 8) == 1) scenery_fires(2);
        }
    }
    if (sub == 4 && !g_free_flight.active) mission_frame_flight(k);
    if (sub == 2048 && !paused()) {
        const u32 ms = ms_of();
        if (!mem_r8(ms + 28)) {
            mem_w32(ms + 20, mem_r32(ms + 12));
        } else if (mem_r8(ms + 28) != 1 || mem_r32s(ms + 20) <= 0) {
            mem_w32(ms + 20, 0);
        } else {
            mem_w32(ms + 20, mem_r32(ms + 20) - 1);
        }
    }
    if (mem_r32(world_of() + 4) & 0x102C0Eu) radio_update();
}

/* The two missions no path leads to (0 and 19) have Mission 1's rule, four
 * marked aircraft to shoot down, and one marked aircraft each: nobody could
 * finish them. Here every enemy aircraft that takes part (type + 10 clear, as
 * air_activate has it) is marked, and all of them down is the end. */
static void unused_mission_begin(void)
{
    u32 n = 0;
    for (u32 i = 2; i < 32; ++i) {
        const u32 e = slot(i), sf = G_SLOT_FLAGS + 4 * i;
        if ((mem_r32(e) & 0x14080u) != 0x14080u || (mem_r32(sf) & 0x11u) != 0x11u) continue;
        if (!(mem_r32(sf) & 0x100u)) msn_mark_target(i, true);
        ++n;
    }
    mem_w8(ms_of() + 30, n);
}
/* 0's script goes on to a second part that has no cutscene and no enemies:
 * this is what 19's does (06 02, 09, 08) */
static void unused_mission_won(void)
{
    const u32 ms = ms_of();
    mem_w8(ms + 39, 2);
    mem_w8(ms + 42, mem_r8(ms + 42) | 1u);
    mem_w8(ms + 41, 9);
    mem_w8(scene_of() + 957, 0);
}

void mission_frame_flight(u32 k)
{
    const s32 number = mission_of();
    if ((number == 0 || number == 19) && mem_r32(world_of() + 12) == 1) unused_mission_begin();
    if (!paused()) {
        for (u32 i = 0; i < 16; ++i) {
            if (mem_r32(ms_of() + 16) == mem_r16(md_of() + 32 * k + 2 * i + 344))
                msn_vm_exec(mem_r32(md_of() + 64 * k + 4 * i + 72));
        }
        u32 ms = ms_of();
        if (mem_r8(ms + 30)) {
            if (mem_r8(ms + 30) == mem_r8(ms + 32) && number != 0) msn_vm_exec(mem_r32(md_of() + 4 * k + 40));
            else if (mem_r8(ms + 30) == mem_r8(ms + 32)) unused_mission_won();
            ms = ms_of();
        }
        if (mem_r8(ms + 31) && mem_r8(ms + 31) == mem_r8(ms + 33)) msn_vm_exec(mem_r32(md_of() + 4 * k + 56));
        if (mem_r16(scene_of() + 908) != 9 || !mem_r32(world_of() + 8)) mem_w32(ms_of() + 12, mem_r32(ms_of() + 12) + 1);
        ms = ms_of();
        const u32 mode = mem_r8(ms + 28);
        mem_w32(ms + 16, mem_r32(ms + 16) + 1);
        if (!mode) {
            mem_w32(ms + 20, mem_r32(ms + 12));
        } else if (mode == 1) {
            const s32 t = mem_r32s(ms + 20);
            mem_w32(ms + 20, t <= 0 ? 0u : ((u32)(t - 1)));
        }
    }
    const u32 ms0 = ms_of();
    mem_w32(ms0, mem_r32(ms0) & ~0x10u);
    if (mem_r16(scene_of() + 908) == 3 && !mem_r32(world_of() + 8)) {
        if (paused()) return;
        const s32 d = mem_r32s(mem_r32(G_RELATION + 8) + 4);
        if (d < 4096) {
            mem_w32(ms0 + 4, mem_r32(ms0 + 4) + (d < 256 ? 3u : d < 1024 ? 2u : 1u));
            mem_w32(ms_of(), mem_r32(ms_of()) | 0x10u);
        }
    }
    if (paused()) return;
    const s32 mission = mission_of();
    if ((mission == 14 || mission == 53) && !mem_r32(world_of() + 8)) {
        if (mem_r32(world_of() + 12) == 60) {
            if (mission == 14) mem_w16(ms_of() + 24, mem_r16(params_of() + 32) - 151u);
            if (mem_r16(scene_of() + 908) == 53) mem_w16(ms_of() + 24, mem_r16(params_of() + 32) - 121u);
            mem_w32(ms_of(), mem_r32(ms_of()) & ~2u);
        }
        const u32 ms = ms_of();
        const u32 up = mem_r32(ms) & 2u;
        mem_w16(ms + 24, mem_r16(ms + 24) + 1u);
        if (up) {
            mem_w8(ms + 28, 1);
            const u32 pr = params_of();
            mem_w32(ms_of() + 20, ((u32)(mem_r16s(pr + 34) - mem_r16s(ms_of() + 24))));
            if (mem_r16(scene_of() + 908) == 14) {
                if (mem_r16s(ms_of() + 24) == mem_r16s(pr + 34) - 600) msn_vm_exec(mem_r32(md_of() + 336));
                if (mem_r16s(ms_of() + 24) >= mem_r16s(params_of() + 34) - 600 && mem_r32s(slot(0) + 12) > -81920000)
                    warning_raise(6);
            }
            if (mem_r16s(ms_of() + 24) == mem_r16s(params_of() + 34)) {
                if (mem_r16(scene_of() + 908) == 53) msn_vm_exec(mem_r32(md_of() + 336));
                const u32 ms2 = ms_of();
                const u32 v = mem_r32(ms2);
                mem_w16(ms2 + 24, 0);
                mem_w32(ms2, v & 0xFFFFFFFDu);
            }
        } else {
            mem_w8(ms + 28, 0);
            if (mem_r16s(ms_of() + 24) == mem_r16s(params_of() + 32) - 150) msn_vm_exec(mem_r32(md_of() + 328));
            if (mem_r16s(ms_of() + 24) == mem_r16s(params_of() + 32)) {
                msn_vm_exec(mem_r32(md_of() + 332));
                const u32 ms2 = ms_of();
                const u32 v = mem_r32(ms2);
                mem_w16(ms2 + 24, 0);
                mem_w32(ms2, v | 2u);
                message_show(mem_r16(scene_of() + 908) == 53 ? 32u : 17u);
            }
        }
    }
    if (mem_r16(scene_of() + 908) == 14 && !mem_r32(world_of() + 8)) {
        const u32 v = mem_r32(ms_of());
        if (!(v & 1u)) {
            bool noise = (v & 2u) != 0;
            if (!noise) {
                if (mem_r32s(slot(0) + 12) > -81920000) {
                    const u32 md = md_of();
                    mem_w32(ms_of(), v | 1u);
                    msn_vm_exec(mem_r32(md + 340));
                }
                noise = (mem_r32(ms_of()) & 2u) != 0;
            }
            if (noise && mem_r32s(slot(0) + 12) > -81920000) {
                const u32 w = world_of();
                mem_w32(world_of() + 20, noise_overlay(mem_r32(w + 16) + 4, mem_r32(w + 20), 765));
            }
        }
    }
    if (mem_r16(scene_of() + 908) == 6 && mem_r32s(slot(0) + 12) < -10485760) {
        radio_stop();
        msn_vm_exec(mem_r32(md_of() + 328));
    }
    if (mem_r16(scene_of() + 908) == 13) {
        if (mem_r32(ms_of()) & 0x20u) mem_w32(0x800BD010u, mem_r32(0x800BD010u) + 1);
        else mem_w32(0x800BD010u, 0);
        if (mem_r32(0x800BD010u) == 18000) msn_vm_exec(mem_r32(md_of() + 328));
    }
    if (mem_r16(scene_of() + 908) == 44 && !mem_r32(world_of() + 8) && !(mem_r32(ms_of()) & 1u)) {
        const u32 p = slot(0);
        if (mem_r32s(p + 12) < -6291456) warning_raise(4);
        if (mem_r32s(p + 12) < -8388608) {
            const u32 md = md_of();
            mem_w32(ms_of(), mem_r32(ms_of()) | 1u);
            msn_vm_exec(mem_r32(md + 328));
        }
        if (mem_r32(p + 8) + 32767999u <= 0x7147FFEu) {
            const s32 z = mem_r32s(p + 16);
            if (z > -73728000 && z <= 20479999) {
                const u32 md = md_of();
                mem_w32(ms_of(), mem_r32(ms_of()) | 1u);
                msn_vm_exec(mem_r32(md + 332));
            }
        }
    }
    if (mem_r16(scene_of() + 908) == 30 && !mem_r32(world_of() + 8) && mem_r32(world_of() + 12) - 1200u < 0xA8Du) {
        const u32 kLevel = 0x800BD014u;
        const u32 r = ((u32)(lib_rand())) & 0xFFu;
        scene_or(0x10000000u);
        const s32 t = mem_r32s(world_of() + 12);
        const s32 lv = mem_r32s(kLevel);
        if (t == 1200) {
            music_briefing();
            mem_w32(kLevel, 0);
        } else if (t < 1320) {
            if (lv < 2048) mem_w32(kLevel, ((u32)(lv + 18)));
        } else if (t < 1440) {
            mem_w32(kLevel, 2048);
        } else if (t < 3150) {
            mem_w32(kLevel, r + 768);
        } else if (t < 3450) {
            if (lv < 2048) mem_w32(kLevel, ((u32)(lv + 8)));
        } else if (t < 3540) {
            if (lv < 2048) mem_w32(kLevel, ((u32)(lv + 16)));
        } else if (t < 3720) {
            mem_w32(kLevel, ((u32)(-2048)));
        } else if (t < 3900) {
            if (lv < 0) mem_w32(kLevel, ((u32)(lv + 16)));
        }
        const u32 w = world_of();
        mem_w32(world_of() + 20, noise_overlay(mem_r32(w + 16) + 4, mem_r32(w + 20), mem_r32s(kLevel)));
    }
    if (mem_r16(scene_of() + 908) == 42) {
        const s32 y = mem_r32s(slot(0) + 12);
        const u32 t = mem_r32(world_of() + 12) & 0x1Fu;
        if (y >= 0 && !t) zone_penalty();
        if (y > 20479999 && t == 16) zone_penalty();
        if (y > 32767999 && (t == 8 || t == 24)) zone_penalty();
    }
    const u32 ms = ms_of();
    const u32 v = mem_r32(ms) & 0xFFFFFFFBu;
    mem_w32(ms, v);
    if (mem_r16(scene_of() + 908) == 23 && !mem_r32(world_of() + 8)) {
        const s32 x = mem_r32s(slot(0) + 8);
        if ((x < 0 ? wrap_neg(x) : x) <= 155647999) {
            const s32 z = mem_r32s(slot(0) + 16);
            if ((z < 0 ? wrap_neg(z) : z) <= 155647999 && mem_r32s(slot(0) + 12) > -62914560) mem_w32(ms, v | 4u);
        }
    }
    if (mem_r16(scene_of() + 908) == 55) {
        if (mem_r32(scene_of() + 916)) {
            if (mem_r32s(slot(0) + 16) > 876544000) msn_vm_exec(mem_r32(md_of() + 328));
        } else if (mem_r32s(slot(0) + 16) > 299008000) {
            msn_vm_exec(mem_r32(md_of() + 332));
        }
    }
}

/* 80041654 */
void radio_hold(void)
{
    
    if (mem_r8(K_RADIO_HOLD) != 2) mem_w8(K_RADIO_HOLD, 1);
}

/* 8004167C */
void radio_unhold(void)
{
    
    if (mem_r8(K_RADIO_HOLD) == 2) mem_w8(K_RADIO_HOLD, 3);
}

/* 80041670 */
u32 radio_hold_state(void)
{
    
    return mem_r8(K_RADIO_HOLD);
}

/* 8002CC44 */
void radio_face(u32 k, u32 a, u32 b)
{
    
    mem_w8(0x800BCE96u, 0);
    mem_w8(0x800BCE95u, 0);
    mem_w8(0x800BCE94u, 0);
    mem_w8(0x800BCE8Fu, 0);
    mem_w8(K_SUBTITLE_LINE, 0);
    for (u32 i = 0; i < 3; ++i) {
        mem_w8(mem_r32(K_FACE) + i + 4, 0);
        mem_w8(mem_r32(K_FACE) + i + 7, 0);
        mem_w16(mem_r32(K_FACE) + 2 * i + 10, 0);
    }
    const u32 p = mem_r32(K_FACE);
    if (k == 255) {
        mem_w8(0x800BCE8Cu, 0);
        return;
    }
    mem_w8(0x800BCE8Cu, 1);
    const u32 t = 0x800B03ACu + 20 * k;
    mem_w32(p, k);
    mem_w32(p + 16, a);
    mem_w32(p + 20, b);
    mem_w16(p + 24, 4 * mem_r8(t + 2));
    mem_w16(p + 26, 6 * mem_r8(t + 2));
    const u32 h = mem_r16(t + 16);
    mem_w32(0x800BCE90u, 0xFFFFFFFFu);
    mem_w16(p + 28, ((h & 0x3FFu) >> 6) | 0x30u);
}

/* 8002D544 */
u32 radio_face_busy(void)
{
    
    return (mem_r32(mem_r32(K_FACE) + 4) & 0x00FFFFFFu) != 0;
}

/* 8005671C */
void radio_play_script(u32 script)
{
    
    GUEST_FRAME(f, 24);
    const u32 st = mem_r32(K_RADIO_SCRIPT);
    mem_w8(st + 7, 0xFF);
    mem_w8(st + 6, 0xFF);
    mem_w32(st, script);
    mem_w16(st + 4, 0);
    mem_w8(mem_r32(K_RADIO_SCRIPT) + 9, 0);
    mem_w8(mem_r32(K_RADIO_SCRIPT) + 8, 0);
    mem_w32(K_RADIO_STATE, 2);
    mem_w32(mem_r32(K_RADIO_SCRIPT) + 12, 0);
    radio_face(0, 0, 0);
}

/* 80056A54 */
void radio_stream_start(s32 mission, u32 k)
{
    
    GUEST_FRAME(f, 32);
    cd_cancel_streams();
    if (k == 255) return;
    cd_request_stream(mem_r32(0x800B29F4u + 4 * ((u32)(mission))) + 12 * k, 1, 0x80056A44u);
}

/* 800565E8 */
void radio_play_stream(u32 k)
{
    
    GUEST_FRAME(f, 24);
    mem_w32(K_RADIO_STATE, 1);
    const s32 mission = mission_of();
    mem_w32(K_RADIO_STREAM, 2);
    radio_stream_start(mission, k);
    radio_face(0, 0, 0);
}

/* 80056A10 */
void music_briefing(void)
{
    
    GUEST_FRAME(f, 24);
    cd_cancel_streams();
    cd_request_stream(0x800B2328u, 0, 0);
}

/* 80056518 */
void radio_stop(void)
{
    
    GUEST_FRAME(f, 24);
    switch (mem_r32(K_RADIO_STATE)) {
    case 1: cd_cancel_streams(); break;
    case 2:
        if (mem_r8(mem_r32(K_RADIO_SCRIPT) + 7) != 255) voice_release(mem_r8(mem_r32(K_RADIO_SCRIPT) + 7));
        radio_play_script(0);
        break;
    case 3:
        mem_w32(K_RADIO_STATE, 0);
        radio_unhold();
        break;
    default: break;
    }
    subtitle_close(0);
    mem_w32(mem_r32(K_RADIO_QUEUE), 255);
    for (u32 i = 0; i < 4; ++i) {
        const u32 q = mem_r32(K_RADIO_QUEUE);
        mem_w8(q + i + 20, 0xFF);
        mem_w16(q + 2 * i + 12, 0);
        mem_w16(q + 2 * i + 4, 0);
    }
}

/* 80056634 */
u32 radio_stream_update(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 s = mem_r32(K_RADIO_STREAM);
    if (s == 2) {
        subtitle_open(mem_r8(K_SUBTITLE_LINE), mem_r8(scene_of() + 924) == 1 ? 82u : 268u, 30);
        return 1;
    }
    if (s != 1) return 0;
    mem_w32(K_RADIO_STREAM, 0);
    radio_face(255, 0, 0);
    if (mem_r32(world_of() + 4) == 4) music_play(mem_r8(ms_of() + 44));
    subtitle_close(1);
    return 0;
}

/* 80056778 */
u32 radio_script_update(void)
{
    
    GUEST_FRAME(f, 32);
    u32 st = mem_r32(K_RADIO_SCRIPT);
    u32 p = mem_r32(st);
    if (!p) {
        const u32 v = mem_r8(st + 7);
        if (v != 255 && !voice_playing(v)) {
            radio_face(255, 0, 0);
            mem_w8(mem_r32(K_RADIO_SCRIPT) + 7, 0xFF);
            subtitle_close(1);
        }
        return 0;
    }
    if (mem_r16s(p) == mem_r16s(st + 4)) {
        for (;;) {
            const u32 op = mem_r8(p + 2), arg = mem_r8(p + 3);
            if (op == 0) {
                mem_w8(mem_r32(K_RADIO_SCRIPT) + 6, arg);
                const u32 v = sound_play(arg);
                mem_w8(mem_r32(K_RADIO_SCRIPT) + 7, v);
            } else if (op - 1u < 2u) {
                mem_w8(op + mem_r32(K_RADIO_SCRIPT) + 7, arg);
            } else if (op == 4) {
                mem_w8(K_SUBTITLE_LINE, arg);
                subtitle_open(mem_r8(K_SUBTITLE_LINE), mem_r8(scene_of() + 924) == 1 ? 82u : 268u, 30);
                mem_w32(mem_r32(K_RADIO_SCRIPT) + 12, mem_r8(p + 3));
            }
            st = mem_r32(K_RADIO_SCRIPT);
            p += 4;
            mem_w32(st, p);
            const s32 t = mem_r16s(p);
            if (t == -1) {
                mem_w32(st, 0);
                break;
            }
            if (t != mem_r16s(st + 4)) break;
        }
    }
    st = mem_r32(K_RADIO_SCRIPT);
    mem_w8(0x800BCE94u, mem_r8(st + 8));
    mem_w8(0x800BCE96u, 0);
    mem_w8(0x800BCE95u, mem_r8(mem_r32(K_RADIO_SCRIPT) + 9));
    if (mem_r32(mem_r32(K_RADIO_SCRIPT))) {
        const u32 s2 = mem_r32(K_RADIO_SCRIPT);
        const s32 t = ((s16)(mem_r16(s2 + 4) + 1u));
        mem_w16(s2 + 4, ((u32)(t)));
        if (mem_r16s(p) < t) mem_w32(st, 0);
    }
    return 1;
}

/* 8005628C */
void radio_update(void)
{
    
    GUEST_FRAME(f, 32);
    if (!paused()) {
        for (u32 i = 0; i < 4; ++i) {
            const u32 kind = mem_r8(mem_r32(K_RADIO_QUEUE) + i + 20);
            if (kind == 255) continue;
            const u32 q = mem_r32(K_RADIO_QUEUE) + 2 * i;
            if (mem_r16s(q + 4) != mem_r16s(q + 12)) {
                if (!paused()) mem_w16(mem_r32(K_RADIO_QUEUE) + 2 * i + 4, mem_r16(mem_r32(K_RADIO_QUEUE) + 2 * i + 4) + 1u);
                continue;
            }
            if (mem_r32(mem_r32(K_RADIO_QUEUE)) != 255) continue;
            bool go = mem_r8(scene_of() + 924) != 1;
            if (!go) {
                radio_hold();
                go = radio_hold_state() == 2;
            }
            if (!go) {
                mem_w32(K_RADIO_STATE, 3);
                continue;
            }
            const u32 c = mem_r32(K_RADIO_CALLS) + 4 * kind;
            if (mem_r8(c)) radio_play_script(mem_r32(K_RADIO_SCRIPTS) + 4 * ((u32)(mem_r16s(c + 2))));
            else radio_play_stream(mem_r8(c + 1));
            const u32 rq = mem_r32(K_RADIO_QUEUE);
            scene_or(0x10000000u);
            mem_w32(rq, kind);
            mem_w8(rq + i + 20, 0xFF);
        }
    }
    const u32 stream = radio_stream_update();
    const u32 script = radio_script_update();
    if (!stream && !script && !radio_face_busy() && mem_r32(K_RADIO_STATE) != 3) {
        if (mem_r32(K_RADIO_STATE) && (mem_r32(world_of() + 4) & 4u))
            mem_w32(scene_of(), mem_r32(scene_of()) & ~0x10000000u);
        mem_w32(K_RADIO_STATE, 0);
        mem_w32(mem_r32(K_RADIO_QUEUE), 255);
    }
    if (mem_r32(mem_r32(K_RADIO_QUEUE)) == 255 && mem_r8(K_SUBTITLE_LINE)) {
        mem_w8(K_SUBTITLE_LINE, 0);
        subtitle_close(1);
    }
    if (mem_r8(scene_of() + 924) == 1) {
        if (mem_r32(mem_r32(K_RADIO_QUEUE)) == 255) radio_unhold();
        else radio_hold();
    }
}
