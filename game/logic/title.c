/*
 * title.c - translated from upstream AC3-decomp engine/sim/game/title.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DISPLAY (0x800BCE48u)

#define K_SCREENS (0x800DD9DCu)

#define K_PRIMS (0x800DDA58u)

#define K_STATE (0x800DD9D0u)

#define K_SCENE_LOADED (0x8009B904u)

#define K_ACCOUNT (0x800DDA44u)

#define K_ANIM (0x800DDA68u)

#define K_SCRATCH_PTR (0x800DD9D8u)

#define K_ULZ_MAGIC (0x1A7A6C55u)

#define K_CARDS (0x800DDA48u)

#define K_SPRITES (0x800DDA18u)

#define K_QUEUE (0x800DDA60u)

u32 run_title_phase(u32 fn)
{
    switch (fn) {
    case 0x800CCE98u: return t1_phase0();
    case 0x800CD07Cu: return t1_phase1();
    case 0x800CC5D8u: return t1_phase2();
    case 0x800CC764u: return t1_phase3();
    default: return call_by_address(fn, "a phase of overlay 1", 0, 0, 0, 0);
    }
}

/* 800CCE98 */
u32 t1_phase0(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 d = mem_r32(K_DISPLAY);
    mem_w32(d + 4, 1);
    const u32 flags = mem_r32(d);
    mem_w8(d + 0x10, 0);
    mem_w32(d + 0x14, 0);
    mem_w32(d, flags | 9u);
    mem_w8(mem_r32(K_DISPLAY) + 0x11, 0);
    mem_w8(mem_r32(K_DISPLAY) + 0x12, 0);
    cd_reset(0, 0);
    t1_screens_setup();
    mem_w32(mem_r32(K_SCREENS) + 0x24, ld_relocate_dir(0x800DCE68u));
    t1_set_1c((mem_r32(mem_r32(G_SCENE) + 0x96C) & 2u) ? 1u : 0u);
    t1_prims_setup();
    const u32 x = mem_r32(G_EXIT);
    mem_w32(x + 0x60, 0x70);
    const u32 at = mem_alloc(records_size(x + 0x60, 1));
    mem_w32(mem_r32(G_SCENE) + 0x44, 1);
    request_records(mem_r32(G_EXIT) + 0x60, 1, at, K_SCENE_LOADED);
    mem_w32((mem_r32(K_STATE) | 0x80000000u) + 0x48, 0x78);    /* (no state yet: in the RAM's first bytes) */
    return 0x04000000u;
}

/* 800DC810 */
void t1_screens_setup(void)
{
    
    GUEST_FRAME(f, 0x20);
    mem_w32(K_SCREENS, mem_alloc(0x58));
    mem_w32(mem_r32(K_SCREENS) + 0x20, mem_alloc(0x180));
    mem_w32(mem_r32(K_SCREENS) + 0x24, mem_alloc(0x80));
    {
        const u32 t = mem_r32(K_SCREENS);
        for (u32 i = 0; i < 32; ++i) {
            mem_w16(mem_r32(t + 0x20) + 12 * i, 0);
            mem_w16(mem_r32(t + 0x20) + 12 * i + 2, 0);
        }
    }
    for (u32 i = 0; i < 2; ++i) {
        const u32 a = mem_alloc(0x40);
        mem_w32(mem_r32(K_SCREENS) + 4 * i + 0x14, a);
        const u32 b = mem_alloc(0x8000);
        mem_w32(mem_r32(K_SCREENS) + 4 * i + 8, b);
    }
    {
        const u32 t = mem_r32(K_SCREENS);
        mem_w16(t + 0x3E, 1);
        for (u32 o = 0x30; o <= 0x3C; o += 2) mem_w16(t + o, 0);
        mem_w32(t + 0x2C, t + 0x30);
    }
    mem_w32(mem_r32(K_SCREENS) + 0x40, mem_alloc(0x20));
    mem_w32(mem_r32(K_SCREENS) + 0x48, mem_alloc(0x20));
    mem_w32(mem_r32(K_SCREENS) + 0x44, mem_alloc(0x20));
    {
        const u32 t = mem_r32(K_SCREENS);
        for (u32 i = 0; i < 16; ++i) {
            mem_w16(mem_r32(t + 0x40) + 2 * i, 0);
            mem_w16(mem_r32(t + 0x48) + 2 * i, 0);
            mem_w16(mem_r32(t + 0x44) + 2 * i, 0);
        }
    }
    mem_w32(mem_r32(K_SCREENS) + 0x4C, mem_alloc(0x40));
    for (u32 i = 0; i < 64; ++i) mem_w8(mem_r32(mem_r32(K_SCREENS) + 0x4C) + i, 0);
    mem_w32(mem_r32(K_SCREENS) + 0x1C, 0);
    mem_w32(mem_r32(K_SCREENS) + 0x54, 0);
    for (u32 i = 0; i < 32; ++i) t1_sprite_reset(i);
}

/* 800DA714 */
void t1_sprite_set(u32 i, u32 a1, u32 a2, u32 a3, u32 a4)
{
    
    if (i >= 32) return;
    const u32 e = mem_r32(mem_r32(K_SCREENS) + 0x20) + 12 * i;
    mem_w16(e + 0xA, a1);
    mem_w16(e + 4, a2);
    mem_w16(e + 6, a3);
    mem_w16(e + 8, a4);
}

/* 800DA77C */
void t1_sprite_reset(u32 i)
{
    
    GUEST_FRAME(f, 0x20);
    mem_w32(FRAME_AT(f, 0x10), 0);
    t1_sprite_set(i, 1, 0, 0, 0);
}

/* 800DA828 */
void t1_set_1c(u32 v)
{
    
    mem_w32(mem_r32(K_SCREENS) + 0x1C, v);
}

/* 800D80C0 */
void t1_prims_setup(void)
{
    
    GUEST_FRAME(f, 0x28);
    mem_w32(K_PRIMS, mem_alloc(0x4C));
    for (u32 k = 0; k < 2; ++k) {
        mem_w32(mem_r32(K_PRIMS) + 4 * k, mem_alloc(40000));
        const u32 w = mem_alloc(4);
        const u32 d = mem_r32(K_PRIMS);
        const u32 s = d + 4 * k;
        const u32 buf = mem_r32(s);
        mem_w32(s + 0x14, w);
        mem_w8(d + 0x40, 0);
        mem_w32(d + 8, buf);
        mem_w8(mem_r32(K_PRIMS) + 0x41, 0);
        t1_prim_mode(4);
        for (u32 i = 0; i < 1000; ++i) {
            const u32 d2 = mem_r32(K_PRIMS);
            mem_w8(mem_r32(d2 + 8) + 3, 9);
            mem_w8(mem_r32(d2 + 8) + 7, 0x2C);
            mem_w32(d2 + 8, mem_r32(d2 + 8) + 40);
        }
    }
    const u32 d = mem_r32(K_PRIMS);
    mem_w32(d + 0x10, 0);
    mem_w8(d + 0x43, 0);
    t1_prim_origin(10, 0xC8);
    t1_prim_rgb(0x80, 0x80, 0x80);
}

/* 800D7D08 */
void t1_prim_mode(s32 k)
{
    
    const u32 d = mem_r32(K_PRIMS);
    void set(u32 b38, u32 b39, u32 h2c, u32 h2e, u32 x, u32 y, u32 cx, u32 cy, u32 b3a) {
        mem_w8(d + 0x38, b38);
        mem_w8(d + 0x39, b39);
        mem_w16(d + 0x2C, h2c);
        mem_w16(d + 0x2E, h2e);
        mem_w16(d + 0x30, x);
        mem_w16(d + 0x32, y);
        mem_w16(d + 0x34, cx);
        mem_w16(d + 0x36, cy);
        mem_w8(d + 0x3A, b3a);
        const u32 py = mem_r16(d + 0x32), px = mem_r16(d + 0x30);
        mem_w16(d + 0x28, ((py & 0x100u) >> 4) | ((px & 0x3FFu) >> 6) | ((py & 0x200u) << 2));
        mem_w16(d + 0x2A, (mem_r16(d + 0x36) << 6) | ((mem_r16(d + 0x34) >> 4) & 0x3Fu));
    }
    switch (k) {
    case 1:
        set(6, 6, 0x10, 2, 0x140, 0x140, 0x140, 0x158, 0x20);
        mem_w8(mem_r32(K_PRIMS) + 0x3B, 0);
        break;
    case 2:
        set(6, 6, 0x20, 2, 0x188, 0x119, 0x180, 0x1FE, 0x20);
        mem_w8(mem_r32(K_PRIMS) + 0x3B, 0);
        break;
    case 3:
    case 4:
        set(0x10, 0x15, 0x10, 1, 0x300, k == 3 ? 0x17Eu : 0x100u, 0x190, 0x2D, 0x21);
        mem_w8(mem_r32(K_PRIMS) + 0x3B, 1);
        mem_w32(mem_r32(K_PRIMS) + 0x3C, k == 3 ? 0x800DD870u : 0x800DD810u);
        mem_w8(mem_r32(K_PRIMS) + 0x42, 4);
        break;
    case 7:
        set(6, 0xA, 0x19, 1, 0x180, 0x180, 0x190, 0x1FF, 0x30);
        mem_w8(mem_r32(K_PRIMS) + 0x3B, 0);
        mem_w8(mem_r32(K_PRIMS) + 0x42, 6);
        mem_w8(mem_r32(K_PRIMS) + 0x40, 0);
        mem_w8(mem_r32(K_PRIMS) + 0x41, 0);
        break;
    default: break;
    }
}

/* 800D7C40 */
void t1_prim_origin(u32 x, u32 y)
{
    
    const u32 d = mem_r32(K_PRIMS);
    mem_w16(d + 0x20, x);
    mem_w16(d + 0x24, x);
    mem_w16(d + 0x22, y);
    mem_w16(d + 0x26, y);
}

/* 800D7C60 */
void t1_prim_rgb(u32 r, u32 g, u32 b)
{
    
    mem_w8(mem_r32(K_PRIMS) + 0xC, r);
    mem_w8(mem_r32(K_PRIMS) + 0xD, g);
    mem_w8(mem_r32(K_PRIMS) + 0xE, b);
}

/* 800CD07C */
u32 t1_phase1(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 st = mem_r32(K_STATE) | 0x80000000u;
    const s32 left = mem_r32s(st + 0x48) - 1;
    mem_w32(st + 0x48, ((u32)(left)));
    const u32 sc = mem_r32(G_SCENE);
    bool wait = mem_r32(sc + 0x44) != 0;
    if (!wait && (mem_r32(sc + 0x96C) & 2u) && !(mem_r32(sc + 0x12C) & 0x10u) && left >= 0) wait = true;
    if (!wait) return t1_unpack();
    t1_text_frame(mem_r32(mem_r32(G_SCENE) + 8));
    t1_prim_mode(7);
    t1_text_semi(-1);
    t1_text_fold(1, 1, 1);
    t1_text_fold_at(1);
    t1_prim_rgb(0x18, 0xB8, 0xD0);
    if (mem_r32(mem_r32(G_SCENE) + 0x96C) & 2u) {
        t1_prim_origin(0xE9, 0x91);
        t1_printf(0x800CBFECu, 0, 0, 0);
    }
    t1_screens_frame(mem_r32(mem_r32(G_SCENE) + 8));
    t1_screens_run();
    return 0;
}

/* 800CCFA4 */
u32 t1_unpack(void)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 d = ld_relocate_dir(mem_r32(mem_r32(G_EXIT) + 0x60));
    snd_load_bank(mem_r32(d + 0x20));
    reverb_on();
    mem_w32(mem_r32(K_SCREENS), mem_r32(mem_r32(d)));
    mem_w32(mem_r32(K_SCREENS) + 0x24, ld_relocate_dir(mem_r32(d)));
    t1_account_setup(d + 4, mem_r32(d + 8));
    t1_tims(mem_r32(d + 0x10));
    t1_tim(mem_r32(d + 0x18));
    heap_set(mem_r32(d + 0x10));
    t1_anim_setup(mem_r32(d + 0xC));
    const u32 sc = mem_r32(G_SCENE);
    mem_w32(sc + 0x96C, mem_r32(sc + 0x96C) & ~2u);
    return 0x04000000u;
}

/* 8002DA94 */
void reverb_on(void)
{
    
    GUEST_FRAME(f, 0x20);
    psx_spu_clear_reverb_work_area(mem_r32(0x800C65F4u));
    mem_w32(0x800C65F0u, 6);
    psx_spu_set_reverb_depth(0x800C65F0u);
    psx_spu_set_reverb(1);
    psx_spu_set_reverb_voice(1, 0xFFFFFF);
}

/* 800CCE38 */
s32 dir_pointers(u32 pp, u32 out)
{
    
    const u32 d = mem_r32(pp);
    const s32 n = mem_r32s(d);
    for (s32 i = 0; i < mem_r32s(d); ++i, out += 4) {
        const s32 o = mem_r32s(d + 4 + 4u * ((u32)(i)));
        mem_w32(out, d + (((u32)((o < 0 ? o + 3 : o) >> 2)) << 2));
    }
    return n;
}

/* 800D4FF0 */
void t1_account_setup(u32 icons, u32 names)
{
    
    GUEST_FRAME(f, 0x30);
    const u32 a = mem_alloc(0x280);
    mem_w32(K_ACCOUNT, a);
    mem_w16(a, mem_r16(0x800CC488u));
    mem_w8(a + 2, mem_r8(0x800CC48Au));
    mem_w8(mem_r32(K_ACCOUNT) + 2, 0x13);
    mem_w8(mem_r32(K_ACCOUNT) + 3, 2);
    {
        const u32 t = mem_r32(K_ACCOUNT) + 4;
        for (u32 o = 0; o < 0x20; o += 4) mem_w32(t + o, mem_r32(0x800CC48Cu + o));
        mem_w32(t + 0x20, mem_r32(0x800CC4ACu));
        mem_w16(t + 0x24, mem_r16(0x800CC4B0u));
        mem_w8(t + 0x26, mem_r8(0x800CC4B2u));
    }
    {
        const u32 t = mem_r32(K_ACCOUNT);
        for (u32 o = 0x4C; o >= 0x44; o -= 4) mem_w32(t + o, 0);
        mem_w16(t + 0x50, 1);
        mem_w16(t + 0x52, mem_r16(0x800CC4B4u)); mem_w16(t + 0x54, mem_r16(0x800CC4B6u));
        mem_w8(t + 0x56, mem_r8(0x800CC4B8u));
        mem_w8(t + 0x56, 0);
        mem_w8(mem_r32(K_ACCOUNT) + 0x57, 0);
        mem_w32(mem_r32(K_ACCOUNT) + 0x58, 0);
        mem_w32(mem_r32(K_ACCOUNT) + 0x5C, 0);
    }
    const u32 ptrs = FRAME_AT(f, 0x10);
    const s32 n = dir_pointers(icons, ptrs);
    mem_w8(mem_r32(K_ACCOUNT) + 2, ((u32)(n + 0x10)));
    for (u32 i = 0; i < 8; ++i) mem_w32(mem_r32(K_ACCOUNT) + 0x60 + 4 * i, mem_r32(mem_r32(ptrs) + 4 * i + 0x14));
    for (s32 k = 0; k < n; ++k)
        for (u32 i = 0; i < 32; ++i)
            mem_w32(mem_r32(K_ACCOUNT) + (((u32)(k)) << 7) + 0x80 + 4 * i,
                  mem_r32(mem_r32(ptrs + 4u * ((u32)(k))) + 4 * i + 0x40));
    for (u32 i = 0; i < 32; ++i) mem_w32(mem_r32(K_ACCOUNT) + 0x200 + 4 * i, mem_r32(names + 4 * i));
}

/* 800D8BA8 */
u32 t1_tims(u32 src)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 buf = mem_alloc(0x30000);
    u32 dir = src;
    s32 n = mem_r32s(src);
    if (mem_r32(src) == K_ULZ_MAGIC) {
        ulz_decode(src, buf);
        n = mem_r32s(buf);
        dir = buf;
    }
    ld_upload_tims(ld_relocate_dir(dir), n);
    heap_set(buf);
    return 1;
}

/* 800D8CEC */
void t1_tim(u32 src)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 buf = mem_alloc(0x10000);
    u32 tim = src;
    if (mem_r32(src) == K_ULZ_MAGIC) {
        ulz_decode(src, buf);
        tim = buf;
    }
    load_tim(tim);
    heap_set(buf);
}

/* 800271A0 */
void load_tim(u32 tim)
{
    
    GUEST_FRAME(f, 0x30);
    const u32 img = FRAME_AT(f, 0x10);
    open_tim(tim);
    read_tim(img);
    if (mem_r32(img + 0x10)) psx_load_image(mem_r32(img + 0xC), mem_r32(img + 0x10));
    if (mem_r32(img + 8)) psx_load_image(mem_r32(img + 4), mem_r32(img + 8));
}

/* 800DA418 */
void t1_anim_setup(u32 dir)
{
    
    GUEST_FRAME(f, 0x18);
    mem_w32(K_ANIM, mem_alloc(0xC));
    mem_w32(mem_r32(K_ANIM) + 8, ld_relocate_dir(dir));
    for (u32 i = 0; i < 8; ++i) mem_w8(mem_r32(K_ANIM) + i, 0);
    
}

/* 800D81F0 */
void t1_text_frame(u32 ot)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 d = mem_r32(K_PRIMS), b = mem_r32(mem_r32(G_SCENE) + 4);
    mem_w32(d + 8, mem_r32(d + 4 * b));
    const u32 t = mem_r32(d + 4 * b + 0x14);
    mem_w32(d + 0x1C, t);
    gpu_clear_otag_r(t, 1);
    ot_link(ot, mem_r32(mem_r32(K_PRIMS) + 0x1C));
}

/* 800D7C88 */
void t1_text_semi(s32 abr)
{
    
    if (((s16)(abr)) == -1) {
        mem_w8(mem_r32(K_PRIMS) + 0x40, 0);
        mem_w8(mem_r32(K_PRIMS) + 0x41, 0);
    } else {
        mem_w8(mem_r32(K_PRIMS) + 0x40, 1);
        mem_w8(mem_r32(K_PRIMS) + 0x41, ((u32)(abr)));
    }
}

/* 800D7CD4 */
void t1_text_fold_at(u32 t)
{
    
    mem_w16(mem_r32(K_PRIMS) + 0x48, t);
}

/* 800D7CE4 */
void t1_text_fold(u32 on, u32 from, u32 to)
{
    
    mem_w8(mem_r32(K_PRIMS) + 0x43, on);
    mem_w16(mem_r32(K_PRIMS) + 0x44, from);
    mem_w16(mem_r32(K_PRIMS) + 0x46, to);
}

/* 800D8AA0 */
void t1_printf(u32 fmt, u32 a1, u32 a2, u32 a3)
{
    
    mem_w32(g_ac3.sp, fmt);
    mem_w32(g_ac3.sp + 4, a1);
    mem_w32(g_ac3.sp + 8, a2);
    mem_w32(g_ac3.sp + 12, a3);
    GUEST_FRAME(f, 0x218);
    const u32 buf = FRAME_AT(f, 0x10);
    mem_w32(mem_r32(K_PRIMS) + 0x10, lib_vsprintf(buf, fmt, FRAME_AT(f, 0x21C)));
    t1_text(buf);
}

/* 800D8980 */
void t1_text(u32 s)
{
    
    GUEST_FRAME(f, 0x20);
    for (s32 i = 0; i < mem_r32s(mem_r32(K_PRIMS) + 0x10); ++i) {
        const u32 c = mem_r8(s + ((u32)(i)));
        const u32 d = mem_r32(K_PRIMS);
        if (c == 10) {
            const u32 dy = mem_r8(d + 0x39) * ((u32)(mem_r16s(d + 0x2E)));
            const u32 x0 = mem_r16(d + 0x24), y = mem_r16(d + 0x22);
            mem_w16(d + 0x20, x0);
            mem_w16(d + 0x22, y + dy);
        } else if (c == 9) {
            mem_w16(d + 0x20, mem_r16(d + 0x24));
        } else if (c == 0x20) {
            const u32 w = mem_r8(d + 0x3B) ? mem_r8(d + 0x42) : mem_r8(d + 0x38);
            mem_w16(d + 0x20, mem_r16(d + 0x20) + w);
        } else {
            o1_glyph(c);
        }
    }
}

/* 800D82A4 */
void t1_glyph(u32 c)
{
    
    const u32 d = mem_r32(K_PRIMS);
    const u32 k = (c - mem_r8(d + 0x3A)) & 0xFFu;
    const s32 cols = mem_r16s(d + 0x2C);
    const s32 q = ((s32)(k)) / cols, r = ((s32)(k)) % cols;
    const u32 W = mem_r8(d + 0x38), H = mem_r8(d + 0x39);
    const u32 u = ((u32)(r)) * W + (((u32)(((s16)(mem_r16s(d + 0x30) % 64)))) << 2);
    const u32 v = ((u32)(q)) * H + ((u32)(mem_r16s(d + 0x32) % 256));
    const u32 p = mem_r32(d + 8);
    mem_w8(p + 0xC, u);
    mem_w8(p + 0xD, v);
    mem_w8(p + 0x14, W + u + 0xFF);
    mem_w8(p + 0x15, v);
    mem_w8(p + 0x1C, u);
    mem_w8(p + 0x1D, H + v + 0xFF);
    mem_w8(p + 0x24, W + u + 0xFF);
    mem_w8(p + 0x25, H + v + 0xFF);
    mem_w8(p + 7, mem_r8(d + 0x40) ? (mem_r8(p + 7) | 2u) : (mem_r8(p + 7) & 0xFDu));
    pkt_rgb(p, mem_r8(d + 0xC), mem_r8(d + 0xD), mem_r8(d + 0xE));
    const u32 py = mem_r16(d + 0x32), px = mem_r16(d + 0x30);
    mem_w16(p + 0x16, ((mem_r8(d + 0x41) & 3u) << 5) | ((py & 0x100u) >> 4) | ((px & 0x3FFu) >> 6) | ((py & 0x200u) << 2));
    mem_w16(p + 0xE, mem_r16(d + 0x2A));
    const u32 X = mem_r16(d + 0x20), Y = mem_r16(d + 0x22);
    const s32 L = mem_r16s(d + 0x2E);
    u32 y0 = Y, y1 = Y + (H - 1) * ((u32)(L));
    if (mem_r8(d + 0x43) == 1) {
        const s32 T = mem_r16s(d + 0x48), A = mem_r16s(d + 0x44), B = mem_r16s(d + 0x46);
        if (T < A) return;
        if (T < B) {
            const s32 hh = ((s32)(H)) * L;
            const s32 half = (hh + ((s32)(((u32)(hh)) >> 31))) >> 1;
            y0 = Y + ((u32)((half * (B - T)) / (B - A)));
            y1 = y0 + ((u32)(((((s32)(H)) - 1) * L * (T - A)) / (B - A)));
        }
    }
    mem_w16(p + 8, X);
    mem_w16(p + 0xA, y0);
    mem_w16(p + 0x10, X + W - 1);
    mem_w16(p + 0x12, y0);
    mem_w16(p + 0x18, X);
    mem_w16(p + 0x1A, y1);
    mem_w16(p + 0x20, X + W - 1);
    mem_w16(p + 0x22, y1);
    ot_link(mem_r32(d + 0x1C), p);
    const u32 adv = mem_r8(d + 0x3B) ? mem_r8(mem_r32(d + 0x3C) + k) : W;
    mem_w16(d + 0x20, mem_r16(d + 0x20) + adv);
    mem_w32(d + 8, mem_r32(d + 8) + 40);
}

/* 800DC9EC */
void t1_screens_frame(u32 ot)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 t = mem_r32(K_SCREENS), b = mem_r32(mem_r32(G_SCENE) + 4);
    mem_w32(t + 0x10, mem_r32(t + 4 * b + 0x14));
    mem_w32(t + 4, mem_r32(t + 4 * b + 8));
    gpu_clear_otag_r(mem_r32(t + 0x10), 16);
    const u32 o = mem_r32(mem_r32(K_SCREENS) + 0x10);
    ot_link_chain(ot, o + 0x3C, o);
}

/* 800DCAA4 */
void t1_screens_run(void)
{
    
    GUEST_FRAME(f, 0x18);
    mem_w32(K_SCRATCH_PTR, G_SCRATCH);
    psx_vsync(1);
    const u32 t = mem_r32(K_SCREENS);
    mem_w32(t + 4, mem_r32(t + 4 * mem_r32(mem_r32(G_SCENE) + 4) + 8));
    t1_screens_scripts();
    t1_fades();
}

/* 800DC7AC */
void t1_screens_scripts(void)
{
    
    GUEST_FRAME(f, 0x20);
    u32 bits = mem_r32(mem_r32(K_SCREENS) + 0x1C);
    for (u32 i = 0; i < 32 && bits; ++i, bits >>= 1)
        if (bits & 1u) t1_screen(i);
}

/* 800DC6C4 */
void t1_screen(u32 i)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 t = mem_r32(K_SCREENS);
    u32 at = mem_r32(mem_r32(t + 0x24) + 4 * i);
    const u32 ot = mem_r32(t + 0x10);
    while (mem_r32(at) != 0xFFFFFFFFu) {
        const u32 op = mem_r32(at);
        if (op >= 7) {
            unported(0x800DC6C4u, "a screen command past the table (the original spins)");
            return;
        }
        at = t1_op(op, at + 4, ot, mem_r32(mem_r32(K_SCREENS) + 0x20) + 12 * i);
    }
    t1_screen_cb(i);
}

/* 800DA8E0 */
void t1_fades(void)
{
    
    const u32 t = mem_r32(K_SCREENS);
    for (u32 i = 0; i < 16; ++i) {
        const u32 st = mem_r32(t + 0x48) + 2 * i, v = mem_r32(t + 0x40) + 2 * i;
        if (mem_r16s(st) == 1) {
            if (mem_r16s(v) < mem_r16s(mem_r32(t + 0x44) + 2 * i)) mem_w16(v, mem_r16(v) + 1);
            else mem_w16(st, 2);
        }
        const u32 st2 = mem_r32(t + 0x48) + 2 * i;
        if (mem_r16s(st2) == 3) {
            const u32 v2 = mem_r32(t + 0x40) + 2 * i;
            if (mem_r16s(v2) > 0) mem_w16(v2, mem_r16(v2) - 1);
            else mem_w16(st2, 0);
        }
    }
}

/* 8002877C */
u32 lib_vsprintf(u32 buf, u32 fmt, u32 args)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 cursor = FRAME_AT(f, 0x10);
    mem_w32(cursor + 4, buf);
    mem_w32(cursor, buf);
    const u32 n = text_format(fmt, args, cursor);
    mem_w8(buf + n, 0);
    return n;
}

/* 800CC5D8 */
u32 t1_phase2(void)
{
    
    GUEST_FRAME(f, 0x20);
    {
        mem_w8(mem_r32(G_SCENE) + 0x95E, 0);
        mem_w8(mem_r32(G_SCENE) + 0x95F, 0);
        const u32 sc = mem_r32(G_SCENE);
        mem_w32(sc + 0x96C, mem_r32(sc + 0x96C) & ~8u);
        mem_w16(sc + SC_MISSION, mem_r16(sc + 0x390));
        mem_w16(sc + SC_AIRCRAFT, mem_r16(sc + 0x392));
    }
    mem_w32(K_STATE, mem_alloc(0xE4));
    for (u32 i = 0; i < 2; ++i) {
        const u32 b = mem_alloc(0x2000);
        mem_w32(mem_r32(K_STATE) + 4 * i, b);
    }
    t1_queue_setup();
    {
        const u32 st = mem_r32(K_STATE);
        mem_w8(st + 0x58, 0);
        mem_w16(st + 0xC, 1);
        mem_w16(st + 0xE, 0);
        mem_w32(st + 0x44, 0);
        mem_w16(st + 0x12, 0);
        mem_w32(st + 0x40, 0);
        mem_w32(st + 0x78, 0);
        for (size_t _i1 = 0; _i1 < 6; ++_i1) { const u32 o = ((const u32[]){0x59u, 0x5Au, 0x5Du, 0x5Fu, 0x60u, 0x5Eu})[_i1]; mem_w8(st + o, 0); }
        mem_w32(st + 0x64, 0x800DCB30u);
        mem_w8(st + 0x5C, 0);
        mem_w32(st + 0x68, 0x800DCCC8u);
        mem_w8(st + 0x5B, 0);
        mem_w8(st + 0xD0, 0);
        mem_w8(st + 0xD1, 1);
    }
    mem_w8(mem_r32(G_SCENE) + 0x971, 0);
    t1_cards_alloc();
    t1_cards_reset();
    mem_w32(mem_r32(K_STATE) + 0x18, 0);
    t1_prims_setup();
    t1_sprites_setup();
    return 0x04000000u;
}

/* 800DA25C */
void t1_queue_setup(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 q = mem_alloc(0x101C);
    mem_w32(q + 0xC, 0x3FFF);
    mem_w32(q + 4, 0);
    mem_w32(q + 8, 0);
    mem_w32(q, 0);
    mem_w32(q + 0x10, 0xFF);
    mem_w32(q + 0x14, 0);
    mem_w32(K_QUEUE, q);
}

/* 800D4F0C */
void t1_cards_alloc(void)
{
    
    GUEST_FRAME(f, 0x20);
    mem_w32(K_CARDS, mem_alloc(0x360));
    mem_w32(mem_r32(K_CARDS) + 0x2E8, mem_alloc(0x80));
    for (u32 i = 0; i < 4; ++i) {
        const u32 p = mem_alloc(0x480);
        mem_w32(mem_r32(K_CARDS) + 0x2EC + 4 * i, p);
    }
    for (u32 i = 0; i < 7; ++i) {
        const u32 p = mem_alloc(0x180);
        mem_w32(mem_r32(K_CARDS) + 0x2FC + 4 * i, p);
    }
}

/* 800D5550 */
void t1_cards_reset(void)
{
    
    GUEST_FRAME(f, 0x18);
    {
        const u32 b = mem_r32(K_CARDS);
        mem_w16(b + 0x358, 0);
        mem_w16(b + 0x35A, 0);
        mem_w16(b + 0x35C, 0);
    }
    t1_card_dir_reset();
    t1_card_states_reset();
    
    t1_card_flags_reset();
    const u32 b = mem_r32(K_CARDS);
    mem_w8(b + 0x336, 0);
    mem_w32(b + 0x320, 0);
    mem_w16(b + 0x4C, 0);
    mem_w16(b + 0x4E, 0);
    mem_w16(b + 0x50, 0);
    mem_w16(b + 0x52, 0);
    mem_w8(b + 0x334, 0);
    for (u32 o = 0; o < 12; o += 4) mem_w32(b + 0x338 + o, mem_r32(0x800CC4C4u + o));
    mem_w16(b + 0x344, mem_r16(0x800CC4D0u));
    for (u32 o = 0; o < 0x14; o += 4) mem_w32(b + 0x2B4 + o, mem_r32(0x800CC4D4u + o));
    mem_w16(b + 0x2C8, mem_r16(0x800CC4E8u));
    mem_w8(b + 0x2CA, mem_r8(0x800CC4EAu));
    for (u32 o = 0; o < 0x14; o += 2) mem_w16(b + 0x2CE + o, mem_r16(0x800CC4ECu + o));
    mem_w16(b + 0x2E2, mem_r16(0x800CC500u));
    mem_w8(b + 0x2E4, mem_r8(0x800CC502u));
    for (u32 i = 0; i < 2; ++i) {
        mem_w16(b + 2 * i + 0x2C, 2);
        mem_w16(b + 2 * i + 0x30, 2);
    }
}

/* 800D3CE8 */
void t1_card_flags_reset(void)
{
    
    const u32 b = mem_r32(K_CARDS);
    mem_w8(b + 0x34C, 1);
    mem_w32(b + 0x28, 1);
    mem_w8(b + 0x348, 0);
    mem_w8(b + 0x34A, 0);
    mem_w8(b + 0x350, 0);
    mem_w16(b + 0x30, 0);
    mem_w8(b + 0x34D, 1);
    mem_w8(b + 0x349, 0);
    mem_w8(b + 0x34B, 0);
    mem_w8(b + 0x351, 0);
    mem_w16(b + 0x32, 0);
    mem_w32(b + 0x354, 0);
}

/* 800D51FC */
void t1_card_dir_reset(void)
{
    
    const u32 p = mem_r32(mem_r32(K_CARDS) + 0x2E8);
    mem_w32(p + 4, 0x990426);
    mem_w8(p + 8, 0);
    mem_w8(p + 9, 0);
    for (u32 i = 0; i < 0x70; ++i) mem_w8(p + 0x10 + i, 0);
    mem_w32(p + 0xC, 0);
}

/* 800D5290 */
void t1_card_states_reset(void)
{
    
    GUEST_FRAME(f, 8);
    for (u32 k = 0; k < 4; ++k) {
        const u32 a = mem_r32(mem_r32(K_CARDS) + 0x2EC + 4 * k);
        mem_w32(a + 8, mem_r32(0x800CC4BCu));
        mem_w8(a + 0xC, mem_r8(0x800CC4C0u));
        mem_w16(a + 0x14, 0);
        mem_w16(a + 0x16, 0);
        for (u32 i = 0; i < 0x3C; ++i) {
            mem_w16(a + 2 * i + 0x18A, 0);
            mem_w16(a + 2 * i + 0x112, 0);
            mem_w16(a + 2 * i + 0x9A, 0);
            mem_w16(a + 2 * i + 0x22, 0);
            mem_w8(a + i + 0x202, 0);
            mem_w8(a + i + 0x220, 0);
            mem_w8(a + i + 0x23E, 0);
            mem_w8(a + i + 0x25C, 0);
        }
        mem_w16(a + 0x2C0, 0);
        mem_w16(a + 0x2C2, 0);
        for (u32 j = 0; j < 6; ++j) {
            const u32 t = a + 0x2C4 + 0x44 * j;
            const u32 sc = mem_r32(G_SCENE) + 0x5C * j;
            for (u32 i = 0; i < 0x14; ++i) mem_w16(t + 2 * i, mem_r16(sc + 0x172 + 2 * i));
            for (u32 o = 0; o < 0x1C; o += 4) mem_w32(t + 0x28 + o, mem_r32(sc + 0x19C + o));
        }
        mem_w8(a + 0x45C, 0);
        mem_w8(a + 0x45D, 0xCC);
        mem_w8(a + 0x45E, 0xCC);
        mem_w16(a + 0x462, 0);
        mem_w16(a + 0x460, 0);
        mem_w16(a + 0x16, 0);
        const u32 sc = mem_r32(G_SCENE);
        mem_w8(a + 0x464, (mem_r32(sc + 0x120) & 4u) ? 0u : 1u);
        u32 fl = (mem_r8(sc + 0x39C) & 1u) ? 1u : 0u;
        if (mem_r32(sc + 0x120) & 1u) fl |= 2u;
        if (mem_r32(sc + 0x120) & 2u) fl |= 4u;
        if (mem_r8(sc + 0x95A) == 1) fl |= 8u;
        mem_w32(a + 0x468, fl);
        for (s32 i = 0x10; i >= 0; --i) mem_w8(a + 0x46C + ((u32)(i)), 0);
    }
}

/* 800CD1A0 */
void t1_sprites_setup(void)
{
    
    GUEST_FRAME(f, 0x38);
    const u32 q = mem_alloc(0x24);
    mem_w32(K_SPRITES, q);
    mem_w32(q + 0x18, 0);
    mem_w32(q + 0x1C, 0);
    mem_w32(q + 0x20, 0);
    for (u32 k = 0; k < 2; ++k) {
        const u32 b = mem_alloc(0x4E20);
        mem_w32(mem_r32(K_SPRITES) + 4 * k, b);
        const u32 md = mem_alloc(0x4B0);
        const u32 e = mem_r32(K_SPRITES) + 4 * k;
        mem_w32(e + 0xC, md);
        u32 p = mem_r32(e);
        for (u32 i = 0; i < 1000; ++i, p += 20) {
            mem_w8(p + 3, 4);
            mem_w8(p + 7, 0x64);
            mem_w16(p + 0x10, 8);
            mem_w16(p + 0x12, 0xE);
            mem_w16(p + 0xE, 0x41A8);
        }
        u32 dm = mem_r32(mem_r32(K_SPRITES) + 4 * k + 0xC);
        for (u32 i = 0; i < 100; ++i, dm += 12) {
            mem_w32(FRAME_AT(f, 0x10), 0);
            set_draw_mode(dm, 0, 0, 0x1B, 0);
        }
    }
}
