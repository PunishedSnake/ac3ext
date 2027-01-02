/*
 * title_new.c - translated from upstream AC3-decomp engine/sim/game/title_new.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "logic/screen_draw.h"

#define K_DISPLAY (0x800BCE48u)

#define K_SCREENS (0x800DD9DCu)

#define K_STATE (0x800DD9D0u)

#define K_CARDS (0x800DDA48u)

#define K_ACCOUNT (0x800DDA44u)

#define K_QUEUE (0x800DDA60u)

#define K_SOUND_ITEM (0x800DD4C0u)

#define K_SAVE_SUM (0x41434533u)

#define K_PAD (0x12C)
#define K_PAD_HELD (0x128)
#define K_PAD_REPEAT (0x130)

static u32 scene(void)
{ return mem_r32(G_SCENE); }

static u32 pilot(void)
{ return scene() + 0x95C; }

/* 800D0AEC */
void t1_new_sub(u32 fn)
{
    switch (fn) {
    case 0x800CE518u: t1_name_init(); return;
    case 0x800CE5ACu: t1_name_run(); return;
    case 0x800CEB20u: t1_n1_init(); return;
    case 0x800CEB90u: t1_n1_run(); return;
    case 0x800CEC70u: t1_n2_init(); return;
    case 0x800CECF8u: t1_difficulty(); return;
    case 0x800CEECCu: t1_n3_init(); return;
    case 0x800CEF44u: t1_n3_run(); return;
    case 0x800CF004u: t1_n4_init(); return;
    case 0x800CF06Cu: t1_sound_settings(); return;
    case 0x800CF750u: t1_n5_init(); return;
    case 0x800CF7B4u: t1_screen_position(); return;
    case 0x800CFA34u: t1_n6_init(); return;
    case 0x800CFA94u: t1_n6_run(); return;
    case 0x800CFB2Cu: t1_n7_init(); return;
    case 0x800CFBD0u: t1_n7_run(); return;
    case 0x800CFC38u: t1_n8_init(); return;
    case 0x800CFC94u: t1_n8_run(); return;
    case 0x800CFD28u: t1_n9_init(); return;
    case 0x800CFD60u: t1_n9_run(); return;
    case 0x800CFDCCu: t1_n10_init(); return;
    case 0x800CFEA4u: t1_n10_run(); return;
    case 0x800CFF90u: t1_n11_init(); return;
    case 0x800D0074u: t1_slot_select(); return;
    case 0x800D02DCu: t1_n12_init(); return;
    case 0x800D0384u: t1_confirm_run(0x800D0384u); return;
    case 0x800D0460u: t1_n13_init(); return;
    case 0x800D0548u: t1_n13_run(); return;
    case 0x800D061Cu: t1_n13_format(); return;
    case 0x800D0668u: t1_n14_0(); return;
    case 0x800D06D4u: t1_n14_1(); return;
    case 0x800D076Cu: t1_confirm_run(0x800D076Cu); return;
    case 0x800D0848u: t1_n14_3(); return;
    case 0x800D08DCu: t1_n14_4(); return;
    case 0x800D0978u: t1_n14_5(); return;
    case 0x800D0A10u: t1_confirm_run(0x800D0A10u); return;
    case 0x800D0AECu:
        
        mem_w16(mem_r32(K_STATE) + 0x4E, mem_r16(mem_r32(K_STATE) + 0x4E) + 1);
        return;
    case 0x800D0B0Cu: t1_n15_1(); return;
    case 0x800D0BFCu: t1_n15_2(); return;
    case 0x800D0CECu: t1_confirm_run(0x800D0CECu); return;
    case 0x800D0DC8u: t1_n16_init(); return;
    case 0x800D0E54u: t1_pilot_select(); return;
    case 0x800D1080u: t1_n17_init(); return;
    case 0x800D1108u: t1_n17_run(); return;
    case 0x800D12A4u: t1_n18_0(); return;
    case 0x800D1300u: t1_n18_1(); return;
    case 0x800D13B8u: t1_n18_2(); return;
    case 0x800D1488u: t1_n18_3(); return;
    case 0x800D1554u: t1_n18_4(); return;
    case 0x800D15C4u: t1_n19_0(); return;
    case 0x800D1618u: t1_n19_1(); return;
    case 0x800D16D4u: t1_n19_2(); return;
    case 0x800D1738u: t1_n19_3(); return;
    default:
        call_by_address(fn, "a sub-state of overlay 1's new account", 0, 0, 0, 0);
    }
}

void t1_goto(u32 major)
{ mem_w32(mem_r32(K_STATE) + 0x4C, major); }

void t1_minor_add(s32 n)
{
    const u32 st = mem_r32(K_STATE);
    mem_w16(st + 0x4E, mem_r16(st + 0x4E) + ((u32)(n)));
}

static u32 pad_bits(u32 at)
{ return mem_r32(scene() + at); }

void t1_confirm_run(u32 fn)
{
    
    GUEST_FRAME(f, 0x18);
    const s32 v = t1_card_status(mem_r8(mem_r32(K_STATE) + 0x5A));
    if (v == 2 || v == 6) {
        t1_goto(9);
        return;
    }
    const u32 pad = pad_bits(K_PAD);
    if (pad & 0x10u) {
        t1_goto(19);
        t1_stats_reset();
        mem_w16(scene() + 0x954, 2);
        mem_w32(scene() + 0x968, t1_clock());
        t1_name_to_scene();
        sound_play(0x59);
    } else if (pad & 0x20u) {
        t1_goto(7);
        sound_play(0x3B);
    }
}

/* 800CE518 */
void t1_name_init(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 st = mem_r32(K_STATE);
    mem_w16(st + 0x10, 0);
    mem_w32(st + 0x48, 0);
    mem_w16(st + 0x4E, mem_r16(st + 0x4E) + 1);
    t1_sprite_reset(0xB);
    t1_sprite_reset(6);
    t1_set_1c(0x85E);
    t1_fade_set(0xF, 1, 0, 0x3C);
    t1_flag(1, 0xF);
    t1_flag(4, 0x16);
    t1_cursor(0x6F, 0x96, 1, 1);
    t1_anim_push(0xE);
}

/* 800CE5AC */
void t1_name_run(void)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 S = K_STATE;
    if (mem_r8(mem_r32(S) + 0x5B) >= 52) mem_w8(mem_r32(S) + 0x5B, 0);
    if (mem_r8(mem_r32(S) + 0x5C) >= 2) mem_w8(mem_r32(S) + 0x5C, 0);
    t1_flag(2, mem_r8(mem_r32(S) + 0x5B));
    const u32 name = t1_name_buf(0);
    mem_w8(name + 8, 0);
    const s32 n = (s32)libc_strlen(name);
    const u32 rep = pad_bits(K_PAD_REPEAT);
    u8 key(void) { return mem_r8(mem_r32(S) + 0x5B); }
    void set_key(u32 v) { mem_w8(mem_r32(S) + 0x5B, v); }
    s32 snd = -1;
    if (rep & 8u) {
        const u32 k = key();
        if (k < 14) set_key(k == 13 ? 0 : k + 1);
        else if (k < 27) set_key(k == 26 ? 14 : k + 1);
        else if (k < 39) set_key(k == 38 ? 26 : k + 1);
        else if (k < 50) set_key(k == 49 ? 39 : k + 1);
        else if (k < 52) set_key(k == 51 ? 50 : k + 1);
        snd = 0x3D;
    } else if (rep & 4u) {
        const u32 k = key();
        if (k < 14) set_key(k == 0 ? 13 : k - 1);
        else if (k < 27) set_key(k == 14 ? 26 : k - 1);
        else if (k < 39) set_key(k == 27 ? 26 : k - 1);
        else if (k < 50) set_key(k == 39 ? 49 : k - 1);
        else if (k < 52) set_key(k == 50 ? 51 : k - 1);
        snd = 0x3D;
    } else if (rep & 2u) {
        const u32 k = key();
        if (k < 14) set_key(k == 13 ? k + 13 : k + 14);
        else if (k < 27) set_key(k == 26 ? k + 23 : k + 13);
        else if (k < 39) set_key(k == 38 ? k + 11 : k + 12);
        else if (k < 48) set_key(50);
        else if (k < 50) set_key(51);
        else if (k < 51) set_key(2);
        else if (k < 52) set_key(9);
        snd = 0x3D;
    } else if (rep & 1u) {
        const u32 k = key();
        if (k < 9) set_key(50);
        else if (k < 14) set_key(51);
        else if (k < 27) set_key(k - 14);
        else if (k < 39) set_key(k - 13);
        else if (k < 50) set_key(k - 12);
        else if (k < 51) set_key(41);
        else if (key() < 52) set_key(48);
        snd = 0x3D;
    } else {
        const u32 pad = pad_bits(K_PAD);
    void finish(void) {
            if (n > 0) {
                mem_w16(mem_r32(S) + 0x4C, 1);
                mem_w16(mem_r32(S) + 0x4E, 0);
                snd = 0x59;
            } else {
                snd = 0x30;
            }
        }
    void erase(void) {
            sound_play(0x2E);
            mem_w8(name + ((u32)(n - 1)), 0);
        }
        if (pad & 0x40u) {
            finish();
        } else if (pad & 0x300u) {
            mem_w8(mem_r32(S) + 0x5C, mem_r8(mem_r32(S) + 0x5C) ^ 1u);
            snd = 0x2F;
        } else if (pad & 0x10u) {
            const u32 k = mem_r8(mem_r32(S) + 0x5B);
            if (k == 26) {
                finish();
            } else if (k < 27 && k == 13) {
                if (n > 0) erase();
                else mem_w8(name + ((u32)(n)), 0);
            } else if (k == 49) {
                mem_w8(mem_r32(S) + 0x5C, mem_r8(mem_r32(S) + 0x5C) ^ 1u);
                snd = 0x2F;
            } else if (k == 51) {
                const u32 st = mem_r32(S);
                mem_w8(st + 0x5B, 0);
                mem_w16(mem_r32(S) + 0xC, 2);
                mem_w16(mem_r32(S) + 0xE, 0);
                mem_w16(mem_r32(S) + 0x10, 0);
                t1_sprite_reset(7);
                t1_sprite_reset(9);
                t1_set_1c(0xBE);
                sound_play(0x3B);
                heap_set(mem_r32(0x800DDA30u));
            } else if (n < 8) {
                const u32 st = mem_r32(S);
                const u32 c = mem_r8(mem_r32(st + 4 * mem_r8(st + 0x5C) + 0x64) + 8 * mem_r8(st + 0x5B) + 4);
                if (c == 0x20 && n == 0) {
                    snd = 0x30;
                } else {
                    mem_w8(name + ((u32)(n)), c);
                    mem_w8(name + ((u32)(n)) + 1, 0);
                    snd = 0x2F;
                }
            }
        } else if (pad & 0x20u) {
            if (n > 0) {
                erase();
            } else if (key() != 51) {
                set_key(51);
                snd = 0x3D;
            }
        }
    }
    if (snd >= 0) sound_play(((u32)(snd)));
    const u32 st = mem_r32(S);
    mem_w32(st + 0x48, mem_r32(st + 0x48) + 1);
}

/* 800D5970 */
u32 t1_name_buf(s32 k)
{
    
    if (k == 0) return mem_r32(mem_r32(K_CARDS) + 0x2F8) + 8;
    if (k < 4) return mem_r32(mem_r32(K_CARDS) + 4u * ((u32)(k - 1)) + 0x2EC) + 8;
    return 0x800CC504u;
}

/* 800DBF6C */
void t1_cursor(u32 x, u32 y, u32 on, u32 frame)
{
    
    const u32 t = mem_r32(K_SCREENS);
    mem_w16(t + 0x50, x);
    mem_w16(t + 0x52, y);
    mem_w32(t + 0x54, on == 1 ? (mem_r32(t + 0x54) | 1u) : (mem_r32(t + 0x54) & ~1u));
    const u32 t2 = mem_r32(K_SCREENS);
    mem_w32(t2 + 0x54, frame == 1 ? (mem_r32(t2 + 0x54) | 4u) : (mem_r32(t2 + 0x54) & ~4u));
}

/* 800CEB20 */
void t1_n1_init(void)
{
    
    GUEST_FRAME(f, 0x18);
    t1_minor_add(1);
    t1_sprite_reset(0xC);
    t1_set_1c(0x105E);
    t1_flag(1, 0x10);
    t1_flag(4, 0x16);
    t1_cursor(0x6F, 0x96, 1, 0);
    t1_anim_push(0xE);
}

/* 800CEB90 */
void t1_n1_run(void)
{
    
    GUEST_FRAME(f, 0x18);
    if ((pad_bits(K_PAD_HELD) & 0x10u) && (pad_bits(K_PAD) & 0x10u)) {
        mem_w16(mem_r32(K_STATE) + 0x4C, 2);
        mem_w16(mem_r32(K_STATE) + 0x4E, 0);
        t1_name_to_scene();
        t1_pilot_reset();
        mem_w32(scene() + 0x964, mem_r32(scene() + 0x964) & ~1u);
        sound_play(0x59);
    }
    if ((pad_bits(K_PAD_HELD) & 0x20u) && (pad_bits(K_PAD) & 0x20u)) {
        mem_w16(mem_r32(K_STATE) + 0x4C, 0);
        mem_w16(mem_r32(K_STATE) + 0x4E, 0);
        sound_play(0x3B);
    }
}

/* 800CE3F4 */
void t1_pilot_reset(void)
{
    
    const u32 P = pilot();
    mem_w8(P, 0);
    mem_w8(P + 1, 6);
    mem_w8(P + 2, 0);
    for (u32 i = 0; i < 60; ++i)
        for (size_t _i1 = 0; _i1 < 5; ++_i1) { const u32 o = ((const u32[]){0x68u, 0xE0u, 0x158u, 0x1D0u, 0x248u})[_i1]; mem_w16(P + o + 2 * i, 0x8CA0); }
    for (u32 i = 0; i < 60; ++i)
        for (size_t _i2 = 0; _i2 < 5; ++_i2) { const u32 o = ((const u32[]){0x2C0u, 0x2FCu, 0x338u, 0x374u, 0x3B0u})[_i2]; mem_w8(P + o + i, 0); }
    for (u32 i = 0; i < 60; ++i) mem_w8(P + 0x3EC + i, 0);
    for (u32 i = 0; i < 180; ++i) mem_w8(P + 0x43C + i, 0);
    for (u32 i = 0; i < 60; ++i) {
        mem_w32(P + 0x4F0 + 4 * i, 0);
        mem_w32(P + 0x5E0 + 4 * i, 0);
    }
    mem_w32(P + 0x6D0, 0);
    mem_w32(P + 0x6D4, 0);
    mem_w32(P + 0x6D8, 0);
    for (u32 i = 0; i < 64; ++i) mem_w8(P + 0x18 + i, 0);
    for (u32 i = 0; i < 16; ++i) mem_w8(P + 0x58 + i, 0);
    mem_w32(scene() + 0x96C, mem_r32(scene() + 0x96C) & ~0x10u);
}

/* 800CEC70 */
void t1_n2_init(void)
{
    
    GUEST_FRAME(f, 0x18);
    mem_w32(mem_r32(K_STATE) + 0x48, 0);
    t1_minor_add(1);
    t1_sprite_reset(10);
    t1_set_1c(0x43E);
    t1_fade_set(0xF, 1, 0, 0x3C);
    t1_flag(1, 0xB);
    t1_flag(4, 6);
    t1_cursor(0x40, 0x32, 1, 0);
    t1_anim_push(0x10);
}

/* 800CECF8 */
void t1_difficulty(void)
{
    
    GUEST_FRAME(f, 0x30);
    s32 v = mem_r32s(scene() + 0x394);
    const u32 rep = pad_bits(K_PAD_REPEAT), pad = pad_bits(K_PAD);
    if (v < 0) v = 0;
    else if (v >= 3) v = 2;
    t1_prim_mode(4);
    t1_prim_rgb(0x80, 0x80, 0x80);
    t1_text_semi(2);
    t1_prim_origin(0x6A, 0xA6);
    t1_printf(0x800CBFF4u, 0, 0, 0);
    t1_prim_origin(0x6A, 0xDA);
    t1_printf(0x800CBFFCu, 0, 0, 0);
    t1_prim_origin(0x6A, 0x10E);
    t1_printf(0x800CC004u, 0, 0, 0);
    if (pad & 0x20u) {
        mem_w16(mem_r32(K_STATE) + 0x4C, 0);
        mem_w16(mem_r32(K_STATE) + 0x4E, 0);
        sound_play(0x3B);
    } else if (pad & 0x10u) {
        mem_w16(mem_r32(K_STATE) + 0x4C, 3);
        mem_w16(mem_r32(K_STATE) + 0x4E, 0);
        sound_play(0x59);
    } else if (rep & 3u) {
        if (rep & 2u) v = (v + 1) % 3;
        if (rep & 1u) v = (v + 2) % 3;
        mem_w32(scene() + 0x394, ((u32)(v)));
        sound_play(0x3D);
    }
    for (s32 i = 0; i < 3; ++i) t1_flag(6 + ((u32)(i)), i != v ? 1u : 0u);
    const u32 st = mem_r32(K_STATE);
    mem_w32(st + 0x48, mem_r32(st + 0x48) + 1);
}

/* 800CEECC */
void t1_n3_init(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 st = mem_r32(K_STATE);
    mem_w32(st + 0x50, 0);
    mem_w32(st + 0x48, 0);
    t1_minor_add(1);
    t1_sprite_reset(13);
    t1_set_1c(0x2056);
    t1_flag(1, 0x11);
    t1_flag(4, 0x17);
    t1_cursor(0x40, 0x32, 1, 0);
    t1_anim_push(0x11);
}

/* 800CEF44 */
void t1_n3_run(void)
{
    
    GUEST_FRAME(f, 0x18);
    void go(u32 major, u32 snd) {
        mem_w16(mem_r32(K_STATE) + 0x4C, major);
        mem_w16(mem_r32(K_STATE) + 0x4E, 0);
        sound_play(snd);
    }
    if ((pad_bits(K_PAD_HELD) & 0x10u) && (pad_bits(K_PAD) & 0x10u)) go(4, 0x59);
    else if ((pad_bits(K_PAD_HELD) & 0x20u) && (pad_bits(K_PAD) & 0x20u)) go(7, 0x3B);
    const u32 st = mem_r32(K_STATE);
    mem_w32(st + 0x48, mem_r32(st + 0x48) + 1);
}

/* 800CF004 */
void t1_n4_init(void)
{
    
    GUEST_FRAME(f, 0x18);
    mem_w32(mem_r32(K_STATE) + 0x48, 0);
    t1_minor_add(1);
    t1_sprite_reset(14);
    t1_set_1c(0x4016);
    t1_flag(1, 0x12);
    t1_cursor(0x40, 0x32, 1, 0);
    t1_anim_push(0x12);
}

/* 800D9400 */
u32 t1_tile(u32 d, u32 p, u32 ot)
{
    shape_box(d, ot);
    return p;
}

/* 800DA2A8 */
u32 t1_decoded(s32 k)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 q = mem_r32(K_QUEUE);
    const u32 half = psx_spu_read_decoded_data(q + 0x18, 5);
    psx_spu_is_transfer_completed(1);
    const u32 l = half ? q + 0x18 : q + 0xE0, r = half ? q + 0x418 : q + 0x4E0;
    if (k == 0) return l;
    if (k == 1) return r;
    return 1;
}

/* 800DA340 */
s32 t1_level(void)
{
    
    GUEST_FRAME(f, 0x20);
    u32 l = t1_decoded(0);
    u32 r = t1_decoded(1);
    s32 sl = 0, sr = 0;
    for (u32 i = 0; i < 100; ++i, l += 2, r += 2) {
        const s32 a = mem_r16s(l), b = mem_r16s(r);
        sl += a < 0 ? -a : a;
        sr += b < 0 ? -b : b;
    }
    const s32 v = sl / 100 + sr / 100;
    return ((s32)((((u32)(v)) + (((u32)(v)) >> 31)) << 15)) >> 16;
}

/* 800CF06C */
void t1_sound_settings(void)
{
    
    GUEST_FRAME(f, 0x60);
    
    const u32 ot = mem_r32(mem_r32(K_SCREENS) + 0x10);
    const s32 level = t1_level();
    const u32 meter = FRAME_AT(f, 0x28);
    mem_w16(meter, 0x44);
    mem_w16(meter + 2, 0xE0);
    mem_w16(meter + 6, 0xC);
    mem_w8(meter + 8, 0xC8);
    mem_w8(meter + 9, 0xC8);
    mem_w8(meter + 0xA, 0xC8);
    mem_w16(meter + 4, ((u32)(7 * ((15 * level) / 0x7FFF))));
    mem_w32(mem_r32(K_STATE) + 8, t1_tile(meter, mem_r32(mem_r32(K_STATE) + 8), ot));
    const bool mono = (mem_r8(scene() + 0x39A) & 1u) != 0;
    const s32 item = mem_r32s(K_SOUND_ITEM);
    t1_flag(6, mono ? 2u : (item ? 1u : 0u));
    const s32 item2 = mem_r32s(K_SOUND_ITEM);
    t1_flag(7, (mem_r8(scene() + 0x39A) & 1u) ? (item2 ? 1u : 0u) : 2u);
    mem_w32(mem_r32(0x800BCBBCu) + 0x160, (mem_r8(scene() + 0x39A) & 1u) ? 1u : 0u);
    kcd_cd_volume(mem_r32s(mem_r32(0x800BCBBCu) + 0x164), mem_r32(mem_r32(0x800BCBBCu) + 0x160));
    const u32 d = FRAME_AT(f, 0x10);
    void bars(u32 vol_at, u32 y, s32 which) {
        const s32 w = (221 * ((s32)(mem_r8(scene() + vol_at)))) / 255;
        mem_w16(d + 2, y);
        mem_w8(d + 0xA, 0);
        mem_w8(d + 9, 0);
        mem_w8(d + 8, 0);
        mem_w16(d + 4, 4);
        mem_w16(d + 6, 0x40);
        mem_w16(d, ((u32)(w + 0x45)));
        mem_w32(mem_r32(K_STATE) + 8, t1_tile(d, mem_r32(mem_r32(K_STATE) + 8), ot + 4));
        mem_w16(d, 0x46);
        mem_w16(d + 2, y);
        if (mem_r32s(K_SOUND_ITEM) == which) {
            mem_w8(d + 8, 0xC8);
            mem_w8(d + 9, 0xC8);
            mem_w8(d + 0xA, 0xC8);
        } else {
            mem_w8(d + 8, 8);
            mem_w8(d + 9, 0xC8);
            mem_w8(d + 0xA, 0xC0);
        }
        mem_w16(d + 6, 0x40);
        mem_w16(d + 4, ((u32)((221 * ((s32)(mem_r8(scene() + vol_at)))) / 255)));
        mem_w32(mem_r32(K_STATE) + 8, t1_tile(d, mem_r32(mem_r32(K_STATE) + 8), ot + 4));
    }
    bars(0x398, 0xE5, 1);
    bars(0x399, 0x133, 2);
    const u32 rep = pad_bits(K_PAD_REPEAT);
    if (rep & 2u) {
        const s32 v = mem_r32s(K_SOUND_ITEM);
        mem_w32(K_SOUND_ITEM, v < 2 ? ((u32)(v + 1)) : 0u);
        sound_play(0x3D);
    }
    if (pad_bits(K_PAD_REPEAT) & 1u) {
        const s32 v = mem_r32s(K_SOUND_ITEM);
        mem_w32(K_SOUND_ITEM, v > 0 ? ((u32)(v - 1)) : 2u);
        sound_play(0x3D);
    }
    const u32 lr = pad_bits(K_PAD_REPEAT);
    if (lr & 0xCu) {
        const s32 it = mem_r32s(K_SOUND_ITEM);
        if (it == 0) {
            if (lr & 8u) mem_w8(scene() + 0x39A, mem_r8(scene() + 0x39A) ^ 1u);
            if (lr & 4u) mem_w8(scene() + 0x39A, mem_r8(scene() + 0x39A) ^ 1u);
            sound_play(0x3D);
        } else if (it == 1 || it == 2) {
            const u32 at = it == 1 ? 0x398u : 0x399u;
            s32 v = mem_r8(scene() + at);
            if (lr & 8u) v += 0x10;
            if (lr & 4u) v -= 0x10;
            if (v >= 0x100) v = 0xFF;
            else if (v < 0) v = 0;
            if (((s32)(mem_r8(scene() + at))) != v) {
                sound_play(0x2E);
                mem_w8(scene() + at, ((u32)(v)));
            }
        }
    }
    const u32 pad = pad_bits(K_PAD);
    if (pad & 0x10u) {
        mem_w16(mem_r32(K_STATE) + 0x4C, 6);
        mem_w16(mem_r32(K_STATE) + 0x4E, 0);
        sound_play(0x59);
    } else if (pad & 0x20u) {
        mem_w16(mem_r32(K_STATE) + 0x4C, 3);
        mem_w16(mem_r32(K_STATE) + 0x4E, 0);
        sound_play(0x3B);
    }
    t1_flag(8, 0);
    t1_flag(9, 0);
    t1_flag(0xA, 0);
    t1_flag(mem_r32(K_SOUND_ITEM) + 8, 1);
    const u32 st = mem_r32(K_STATE);
    mem_w32(st + 0x48, mem_r32(st + 0x48) + 1);
}

/* 800CF750 */
void t1_n5_init(void)
{
    
    GUEST_FRAME(f, 0x18);
    t1_minor_add(1);
    t1_sprite_reset(15);
    t1_set_1c(0x8010);
    t1_flag(1, 0x14);
    t1_cursor(0x40, 0x32, 0, 0);
    t1_anim_push(0x13);
}

/* 800CF7B4 */
void t1_screen_position(void)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 rep = pad_bits(K_PAD_REPEAT);
    const u32 d = mem_r32(K_DISPLAY);
    const s32 x = mem_r32s(d + 8), y = mem_r32s(d + 0xC);
    s32 dx = 0, dy = 0;
    if (rep & 0xFu) {
        if (rep & 8u) dx = x < 12 ? 1 : 0;
        if ((rep & 4u) && !(x < -11)) dx = -1;
        if ((rep & 2u) && y < 8) dy = 1;
        if ((rep & 1u) && y > 0) dy = -1;
        if (dx || dy) {
            sound_play(0x2E);
            const u32 d2 = mem_r32(K_DISPLAY);
            mem_w32(d2 + 8, ((u32)(x + dx)));
            mem_w32(d2 + 0xC, ((u32)(y + dy)));
        }
    }
    t1_flag(6, dy == -1 ? 1u : 0u);
    t1_flag(7, dx == 1 ? 1u : 0u);
    t1_flag(8, dy == 1 ? 1u : 0u);
    t1_flag(9, dx == -1 ? 1u : 0u);
    const u32 sc = scene();
    if (mem_r32(sc + 0x124) & 0x10u) {
        if (mem_r16s(sc + 0x68) >= 0x81) {
            const u32 d2 = mem_r32(K_DISPLAY);
            mem_w32(d2 + 8, 0xFFFFFFFEu);
            mem_w32(d2 + 0xC, 0);
        }
    } else if (mem_r16(sc + 0x60) & 0x1000u) {
        const u32 d2 = mem_r32(K_DISPLAY);
        mem_w32(d2 + 8, 0xFFFFFFFEu);
        mem_w32(d2 + 0xC, 0);
        sound_play(0x30);
    }
    const u32 pad = pad_bits(K_PAD);
    if (pad & 0x30u) {
        const u32 d2 = mem_r32(K_DISPLAY);
        mem_w32(d2, mem_r32(d2) | 2u);
        if (pad & 0x10u) {
            mem_w16(mem_r32(K_STATE) + 0x4C, 7);
            mem_w16(mem_r32(K_STATE) + 0x4E, 0);
            sound_play(0x59);
        } else {
            mem_w16(mem_r32(K_STATE) + 0x4C, 6);
            mem_w16(mem_r32(K_STATE) + 0x4E, 0);
            sound_play(0x3B);
        }
    }
}

/* 800CFA34 */
void t1_n6_init(void)
{
    
    GUEST_FRAME(f, 0x18);
    t1_minor_add(1);
    t1_set_1c(0x10016);
    t1_flag(1, 0x13);
    t1_cursor(0x40, 0x32, 1, 0);
    t1_anim_push(0x14);
}

/* 800CFA94 */
void t1_n6_run(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 pad = pad_bits(K_PAD);
    if (pad & 0x10u) {
        const u32 st = mem_r32(K_STATE), d = mem_r32(K_DISPLAY);
        mem_w16(st + 0x4C, 5);
        mem_w16(st + 0x4E, 0);
        mem_w16(st + 0xDC, mem_r16(d + 8));
        mem_w16(st + 0xDE, mem_r16(d + 0xC));
        sound_play(0x59);
    } else if (pad & 0x20u) {
        t1_goto(4);
        sound_play(0x3B);
    }
    t1_colour_bars();
}

/* 800DBB30 */
void t1_colour_bars(void)
{
    
    GUEST_FRAME(f, 0x58);
    const u32 d = FRAME_AT(f, 0x10);
    const u32 c[4][3] = {{0xFF, 0, 0}, {0, 0xFF, 0}, {0, 0, 0xFF}, {0xFF, 0xFF, 0xFF}};
    const u32 x0[4] = {90, 102, 113, 129};
    for (u32 k = 0; k < 4; ++k) {
        mem_w16(d + 4, x0[k] + 5);
        mem_w16(d + 0xC, x0[k] + 5);
        mem_w16(d, x0[k]);
        mem_w16(d + 8, x0[k]);
        mem_w16(d + 2, 0xD5);
        mem_w16(d + 6, 0xD5);
        mem_w16(d + 0xA, 0x17D);
        mem_w16(d + 0xE, 0x17D);
        if (k == 0) {
            mem_w8(d + 0x13, 0);
            for (u32 i = 0; i < 3; ++i) {
                mem_w8(d + 0x10 + i, 0);
                mem_w8(d + 0x14 + i, 0);
            }
        }
        for (u32 i = 0; i < 3; ++i) {
            mem_w8(d + 0x18 + i, c[k][i]);
            mem_w8(d + 0x1C + i, c[k][i]);
        }
        mem_w32(mem_r32(K_STATE) + 8, t1_poly_g4(d, mem_r32(mem_r32(K_STATE) + 8), mem_r32(mem_r32(K_SCREENS) + 0x10)));
    }
}

/* 800CFB2C */
void t1_n7_init(void)
{
    
    GUEST_FRAME(f, 0x18);
    t1_minor_add(1);
    t1_sprite_reset(0x11);
    t1_set_1c(0x20056);
    t1_fade_set(2, 3, 0xFFFFFFFFu, 0xFFFFFFFFu);
    t1_flag(2, 1);
    t1_flag(1, 0x16);
    t1_flag(4, 0x16);
    t1_cursor(0x40, 0x32, 1, 0);
    t1_anim_push(0x15);
    mem_w8(mem_r32(K_STATE) + 0xD1, 1);
}

/* 800CFBD0 */
void t1_n7_run(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 pad = pad_bits(K_PAD);
    if (pad & 0x10u) {
        mem_w16(mem_r32(K_STATE) + 0x4C, 9);
        mem_w16(mem_r32(K_STATE) + 0x4E, 0);
        sound_play(0x59);
    } else if (pad & 0x20u) {
        mem_w16(mem_r32(K_STATE) + 0x4C, 8);
        mem_w16(mem_r32(K_STATE) + 0x4E, 0);
        sound_play(0x3B);
    }
}

/* 800CFC38 */
void t1_n8_init(void)
{
    
    GUEST_FRAME(f, 0x18);
    t1_flag(2, 2);
    t1_flag(1, 0x17);
    t1_minor_add(1);
    t1_anim_push(0x16);
    t1_flag(4, 0x16);
}

/* 800CFC94 */
void t1_n8_run(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 pad = pad_bits(K_PAD);
    if (pad & 0x10u) {
        t1_goto(19);
        t1_stats_reset();
        mem_w16(scene() + 0x954, 2);
        mem_w32(scene() + 0x968, t1_clock());
        t1_name_to_scene();
        sound_play(0x59);
    } else if (pad & 0x20u) {
        mem_w16(mem_r32(K_STATE) + 0x4C, 0);
        mem_w16(mem_r32(K_STATE) + 0x4E, 0);
        sound_play(0x3B);
    }
}

/* 800CFD28 */
void t1_n9_init(void)
{
    
    GUEST_FRAME(f, 0x18);
    t1_minor_add(1);
    t1_flag(1, 0x1A);
}

/* 800CFD60 */
void t1_n9_run(void)
{
    
    GUEST_FRAME(f, 0x18);
    const s32 a = t1_card_status(0), b = t1_card_status(1);
    if (a && a != 6 && b && b != 6) {
        t1_goto(10);
        t1_flag(4, 0x15);
    }
}

/* 800CFDCC */
void t1_n10_init(void)
{
    
    GUEST_FRAME(f, 0x18);
    const s32 a = t1_card_status(0), b = t1_card_status(1);
    if ((a == 2 || a == 6) && (b == 2 || b == 6)) {
        t1_fade_set(1, 3, 0xFFFFFFFFu, 0xFFFFFFFFu);
        t1_fade_set(2, 1, 0, 0x14);
        t1_minor_add(1);
        t1_flag(1, 0x18);
        t1_anim_push(0x17);
        mem_w8(mem_r32(K_STATE) + 0xD1, 1);
        t1_set_1c(0x20056);
    } else {
        t1_goto(11);
    }
}

/* 800CFEA4 */
void t1_n10_run(void)
{
    
    GUEST_FRAME(f, 0x18);
    const s32 a = t1_card_status(0), b = t1_card_status(1);
    if (!((a == 2 || a == 6) && (b == 2 || b == 6))) {
        t1_goto(9);
        return;
    }
    const u32 pad = pad_bits(K_PAD);
    if (pad & 0x10u) {
        t1_goto(19);
        t1_stats_reset();
        mem_w16(scene() + 0x954, 2);
        mem_w32(scene() + 0x968, t1_clock());
        t1_name_to_scene();
        sound_play(0x59);
    } else if (pad & 0x20u) {
        t1_goto(7);
        sound_play(0x3B);
    }
}

/* 800CFF90 */
void t1_n11_init(void)
{
    
    GUEST_FRAME(f, 0x20);
    const s32 a = t1_card_status(0), b = t1_card_status(1);
    t1_minor_add(1);
    t1_sprite_reset(0x12);
    t1_set_1c(0x40036);
    t1_fade_set(4, 1, 0, 0x3C);
    t1_flag(1, 0x19);
    t1_flag(4, 2);
    t1_cursor(0x40, 0x32, 1, 0);
    t1_anim_push(0x18);
    if (a != 5 && b == 5) mem_w8(mem_r32(K_STATE) + 0x5A, 1);
    mem_w8(mem_r32(K_STATE) + 0xD1, 0);
}

/* 800D0074 */
void t1_slot_select(void)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 old = mem_r8(mem_r32(K_STATE) + 0x5A);
    if (pad_bits(K_PAD_REPEAT) & 3u) mem_w8(mem_r32(K_STATE) + 0x5A, old ^ 1u);
    const s32 a = t1_card_status(0), b = t1_card_status(1);
    if ((a == 2 || a == 6) && (b == 2 || b == 6)) {
        mem_w8(mem_r32(K_STATE) + 0xD1, 1);
        t1_goto(10);
        t1_sprite_reset(0x11);
        t1_set_1c(0x20056);
        t1_fade_set(2, 1, 0, 0x14);
        t1_fade_set(1, 3, 0xFFFFFFFFu, 0xFFFFFFFFu);
        return;
    }
    u8 slot(void) { return mem_r8(mem_r32(K_STATE) + 0x5A); }
    if (!a || a == 2 || a == 6) mem_w8(mem_r32(K_STATE) + 0x5A, 1);
    if (!b || b == 2 || b == 6) mem_w8(mem_r32(K_STATE) + 0x5A, 0);
    if (slot() != old) sound_play(0x3D);
    if (!slot()) {
        t1_flag(6, 0);
        t1_flag(7, 1);
    }
    if (slot() == 1) {
        t1_flag(6, 1);
        t1_flag(7, 0);
    }
    if (!a || a == 2) t1_flag(6, 2);
    if (!b || b == 2) t1_flag(7, 2);
    const u32 pad = pad_bits(K_PAD);
    if (pad & 0x10u) {
        t1_goto(12);
        sound_play(0x59);
        t1_anim_push(0x19);
    } else if (pad & 0x20u) {
        t1_goto(7);
        sound_play(0x3B);
    }
}

/* 800D02DC */
void t1_n12_init(void)
{
    
    GUEST_FRAME(f, 0x18);
    t1_flag(1, 0x1A);
    if (t1_card_status(mem_r8(mem_r32(K_STATE) + 0x5A)) != 1) {
        mem_w16(mem_r32(K_STATE) + 0x4C, 13);
        return;
    }
    t1_minor_add(1);
    t1_sprite_reset(0x11);
    t1_set_1c(0x20056);
    t1_flag(1, 0x1C);
    t1_flag(4, 0x15);
    t1_anim_push(0x1A);
}

/* 800D0460 */
void t1_n13_init(void)
{
    
    GUEST_FRAME(f, 0x18);
    if (t1_card_status(mem_r8(mem_r32(K_STATE) + 0x5A)) != 3) {
        mem_w16(mem_r32(K_STATE) + 0x4C, 14);
        return;
    }
    t1_minor_add(1);
    t1_sprite_reset(0x13);
    t1_set_1c(0x80056);
    t1_fade_set(1, 3, 0xFFFFFFFFu, 0xFFFFFFFFu);
    t1_fade_set(2, 3, 0xFFFFFFFFu, 0xFFFFFFFFu);
    t1_fade_set(3, 3, 0xFFFFFFFFu, 0xFFFFFFFFu);
    t1_fade_set(4, 1, 0, 0x14);
    t1_flag(1, 0x1E);
    t1_flag(4, 0x15);
    t1_anim_push(0x1B);
}

/* 800D0548 */
void t1_n13_run(void)
{
    
    GUEST_FRAME(f, 0x18);
    const s32 v = t1_card_status(mem_r8(mem_r32(K_STATE) + 0x5A));
    if (v == 2 || v == 6) {
        t1_goto(9);
        return;
    }
    if (!v) return;
    if (v != 3) {       /* another card than the one that was asked about: which one to take is a new question */
        t1_goto(9);
        return;
    }
    const u32 pad = pad_bits(K_PAD);
    if (pad & 0x40u) {
        t1_flag(1, 0x20);
        t1_minor_add(1);
        sound_play(0x59);
        t1_anim_push(0x1C);
    } else if (pad & 0x20u) {
        t1_goto(7);
        sound_play(0x3B);
    }
}

enum { CARD_IS_ANOTHER = -2 };          /* of t1_card_format: nothing was done */

/* 800D061C */
void t1_n13_format(void)
{
    
    GUEST_FRAME(f, 0x18);
    const s32 v = t1_card_format(mem_r8(mem_r32(K_STATE) + 0x5A));
    if (!v) return;
    if (v == CARD_IS_ANOTHER) {
        t1_goto(9);
        return;
    }
    mem_w16(mem_r32(K_STATE) + 0x4C, 14);
    mem_w16(mem_r32(K_STATE) + 0x4E, 3);
    if (v != 1) {       /* (the disc's went on to create its file, to fail there: the same message) */
        mem_w16(mem_r32(K_STATE) + 0x4E, 6);
        t1_flag(1, 0x23);
        t1_anim_push(0x20);
        t1_set_1c(0x20016);
    }
}

/* 800D0668 */
void t1_n14_0(void)
{
    
    GUEST_FRAME(f, 0x18);
    if (t1_card_status(mem_r8(mem_r32(K_STATE) + 0x5A)) == 4) {
        t1_minor_add(1);
        return;
    }
    mem_w16(mem_r32(K_STATE) + 0x4C, 15);
    t1_flag(1, 0x1A);
}

/* 800D06D4 */
void t1_n14_1(void)
{
    
    GUEST_FRAME(f, 0x18);
    const s32 v = t1_card_free(mem_r8(mem_r32(K_STATE) + 0x5A));
    if (v == -1) return;
    if (v >= 2) {
        t1_minor_add(2);
        return;
    }
    t1_minor_add(1);
    t1_flag(1, 0x22);
    t1_anim_push(0x1E);
    t1_set_1c(0x20016);
}

/* 800D0848 */
void t1_n14_3(void)
{
    
    GUEST_FRAME(f, 0x18);
    const s32 v = t1_save_create(mem_r8(mem_r32(K_STATE) + 0x5A));
    if (v == 1) {
        t1_minor_add(1);
    } else if (v == -1) {
        t1_minor_add(3);
        t1_flag(1, 0x23);
        t1_anim_push(0x20);
        t1_set_1c(0x20016);
    }
}

/* 800D08DC */
void t1_n14_4(void)
{
    
    GUEST_FRAME(f, 0x20);
    const s32 v = t1_save_header(mem_r8(mem_r32(K_STATE) + 0x5A), 1);
    if (v == -1) {
        t1_minor_add(2);
        t1_flag(1, 0x23);
        t1_anim_push(0x20);
        t1_set_1c(0x20016);
    }
    if (v == 1) t1_minor_add(1);
}

/* 800D0978 */
void t1_n14_5(void)
{
    
    GUEST_FRAME(f, 0x20);
    const s32 v = t1_save_dir(mem_r8(mem_r32(K_STATE) + 0x5A), -1, 1);
    if (v == -1) {
        t1_minor_add(1);
        t1_flag(1, 0x23);
        t1_anim_push(0x20);
        t1_set_1c(0x20016);
    }
    if (v == 1) t1_goto(16);
}

/* 800D0B0C */
void t1_n15_1(void)
{
    
    GUEST_FRAME(f, 0x20);
    const s32 v = t1_save_read_dir(mem_r8(mem_r32(K_STATE) + 0x5A), 1);
    void fail(u32 msg) {
        t1_minor_add(2);
        t1_flag(1, msg);
        t1_set_1c(0x20056);
        t1_anim_push(0x20);
        t1_flag(4, 0x15);
    }
    if (v == -1) fail(0x23);
    if (v == 2) fail(0x25);
    if (v == 1) t1_minor_add(1);
}

/* 800D0BFC */
void t1_n15_2(void)
{
    
    GUEST_FRAME(f, 0x20);
    const s32 v = t1_save_read_pilots(mem_r8(mem_r32(K_STATE) + 0x5A), 1);
    if (v == -1) {
        t1_minor_add(1);
        t1_flag(1, 0x23);
        t1_set_1c(0x20056);
        t1_anim_push(0x20);
        t1_flag(4, 0x15);
    }
    if (v == 2) {
        t1_minor_add(1);
        t1_flag(1, 0x25);
        t1_sprite_reset(6);
        t1_set_1c(0x20056);
        t1_anim_push(0x20);
        t1_flag(4, 0x15);
    }
    if (v == 1) t1_goto(16);
}

/* 800D0DC8 */
void t1_n16_init(void)
{
    
    GUEST_FRAME(f, 0x18);
    mem_w32(mem_r32(K_STATE) + 0x48, 0);
    t1_minor_add(1);
    t1_sprite_reset(0x14);
    t1_set_1c(0x100056);
    t1_flag(1, 0x24);
    t1_flag(4, 0x16);
    t1_list_mode(1);
    mem_w8(mem_r32(K_STATE) + 0xD2, 0);
    t1_cursor(0x40, 0x32, 1, 0);
    t1_anim_push(0x1F);
}

/* 800D0E54 */
void t1_pilot_select(void)
{
    
    GUEST_FRAME(f, 0x18);
    const s32 v = t1_card_status(mem_r8(mem_r32(K_STATE) + 0x5A));
    if (v == 2 || v == 6) {
        t1_goto(9);
        t1_list_mode(0);
        return;
    }
    if (pad_bits(K_PAD_REPEAT) & 2u) {
        const u32 k = mem_r8(mem_r32(K_STATE) + 0x5D);
        mem_w8(mem_r32(K_STATE) + 0x5D, k >= 2 ? 0u : k + 1);
        sound_play(0x3D);
    }
    if (pad_bits(K_PAD_REPEAT) & 1u) {
        const u32 k = mem_r8(mem_r32(K_STATE) + 0x5D);
        mem_w8(mem_r32(K_STATE) + 0x5D, k ? k - 1 : 2u);
        sound_play(0x3D);
    }
    const u32 k = mem_r8(mem_r32(K_STATE) + 0x5D);
    t1_flag(6, k != 0 ? 1u : 0u);
    t1_flag(7, mem_r8(mem_r32(K_STATE) + 0x5D) != 1 ? 1u : 0u);
    t1_flag(8, mem_r8(mem_r32(K_STATE) + 0x5D) != 2 ? 1u : 0u);
    const u32 pad = pad_bits(K_PAD);
    if (pad & 0x40u) {
        if (t1_pilot_saved(mem_r8(mem_r32(K_STATE) + 0x5D))) {
            mem_w16(mem_r32(K_STATE) + 0x4C, 17);
        } else {
            mem_w16(mem_r32(K_STATE) + 0x4C, 18);
            mem_w8(mem_r32(K_STATE) + 0xD2, 1);
        }
        mem_w16(mem_r32(K_STATE) + 0x4E, 0);
        sound_play(0x59);
    } else if (pad & 0x20u) {
        t1_goto(11);
        t1_list_mode(0);
        sound_play(0x3B);
    }
}

/* 800D1080 */
void t1_n17_init(void)
{
    
    GUEST_FRAME(f, 0x18);
    t1_minor_add(1);
    t1_sprite_reset(0x15);
    t1_set_1c(0x200056);
    t1_flag(1, 0x26);
    t1_flag(4, 0x18);
    t1_fade_set(mem_r8(mem_r32(K_STATE) + 0x5D) + 6, 1, 0, 10);
    t1_list_mode(2);
    t1_anim_push(0x21);
}

/* 800D1108 */
void t1_n17_run(void)
{
    
    GUEST_FRAME(f, 0x18);
    const s32 v = t1_card_status(mem_r8(mem_r32(K_STATE) + 0x5A));
    if (v == 2 || v == 6) {
        t1_goto(9);
        t1_list_mode(0);
        return;
    }
    t1_flag(6, mem_r8(mem_r32(K_STATE) + 0x5D) != 0 ? 1u : 0u);
    t1_flag(7, mem_r8(mem_r32(K_STATE) + 0x5D) != 1 ? 1u : 0u);
    t1_flag(8, mem_r8(mem_r32(K_STATE) + 0x5D) != 2 ? 1u : 0u);
    const u32 pad = pad_bits(K_PAD);
    if (pad & 0x40u) {
        const u32 k = mem_r8(mem_r32(K_STATE) + 0x5D);
        t1_goto(18);
        t1_fade_set(k + 6, 0, 0, 0);
        sound_play(0x59);
    } else if (pad & 0x20u) {
        const u32 k = mem_r8(mem_r32(K_STATE) + 0x5D);
        t1_goto(16);
        t1_fade_set(k + 6, 0, 0, 0);
        sound_play(0x3B);
    }
    const u32 st = mem_r32(K_STATE);
    mem_w32(st + 0x48, mem_r32(st + 0x48) + 1);
}

/* 800D12A4 */
void t1_n18_0(void)
{
    
    GUEST_FRAME(f, 0x18);
    t1_minor_add(1);
    t1_flag(1, 0x27);
    t1_flag(4, 0x18);
    mem_w32(scene() + 0x968, t1_clock());
    t1_name_to_scene();
}

/* 800D1300 */
void t1_n18_1(void)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 st = mem_r32(K_STATE);
    const s32 v = t1_save_dir(mem_r8(st + 0x5A), ((s32)(mem_r8(st + 0x5D))), 1);
    if (v == -1) {
        t1_minor_add(2);
        t1_flag(1, 0x28);
        t1_set_1c(0x20016);
        t1_anim_push(0x23);
        t1_list_mode(0);
    }
    if (v == 1) {
        t1_name_to_scene();
        t1_pilot_serialise();
        t1_minor_add(1);
    }
}

/* 800D13B8 */
void t1_n18_2(void)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 st = mem_r32(K_STATE);
    const s32 v = t1_save_pilot(mem_r8(st + 0x5A), mem_r8(st + 0x5D), 6, 1);
    if (v == -1) {
        t1_minor_add(1);
        t1_flag(1, 0x28);
        t1_set_1c(0x20056);
        t1_anim_push(0x23);
        t1_list_mode(0);
    }
    if (v == 1) {
        const u32 s2 = mem_r32(K_STATE);
        const u32 minor = mem_r16(s2 + 0x4E);
        mem_w32(s2 + 0x88, 120);
        mem_w16(s2 + 0x4E, minor + 2);
        t1_stats_reset();
        mem_w16(scene() + 0x954, 2);
        mem_w16(mem_r32(K_STATE) + 0x10, 0);
        t1_anim_push(0x24);
    }
}

/* 800D1488 */
void t1_n18_3(void)
{
    
    GUEST_FRAME(f, 0x20);
    const s32 v = t1_card_status(mem_r8(mem_r32(K_STATE) + 0x5A));
    if (v == 2 || v == 6) {
        mem_w16(mem_r32(K_STATE) + 0x4C, 9);
        mem_w16(mem_r32(K_STATE) + 0x4E, 0);
        return;
    }
    t1_flag(1, 0x28);
    const u32 pad = pad_bits(K_PAD);
    if (pad & 0x10u) {
        t1_goto(19);
        t1_stats_reset();
        mem_w16(scene() + 0x954, 2);
        mem_w16(mem_r32(K_STATE) + 0x10, 0);
    } else if (pad & 0x20u) {
        mem_w16(mem_r32(K_STATE) + 0x4C, 11);
        mem_w16(mem_r32(K_STATE) + 0x4E, 0);
    }
}

/* 800D1554 */
void t1_n18_4(void)
{
    
    GUEST_FRAME(f, 0x18);
    t1_flag(1, 0x2A);
    const s32 t = mem_r32s(mem_r32(K_STATE) + 0x88);
    if (t < 0 || (pad_bits(K_PAD) & 0x30u)) {
        t1_goto(19);
        return;
    }
    mem_w32(mem_r32(K_STATE) + 0x88, ((u32)(t - 1)));
}

/* 800D15C4 */
void t1_n19_0(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 st = mem_r32(K_STATE);
    mem_w32(st + 0xD4, 0);
    mem_w16(st + 0x4E, mem_r16(st + 0x4E) + 1);
    mem_w16(scene() + SC_MISSION, 1);
    t1_cursor(0x6F, 0x96, 0, 1);
}

/* 800D1618 */
void t1_n19_1(void)
{
    
    GUEST_FRAME(f, 0x18);
    const s32 v = disc_number();
    if (v == 0) t1_flag(1, 0x49);
    if (v == 3 || v == 1) {
        mem_w32(mem_r32(K_STATE) + 0xC, 6);
        return;
    }
    if (v == 4 || v == -1 || v == 2) {
        t1_flag(1, mem_r32(mem_r32(K_STATE) + 0xD4) + 0x46);
        kcd_open_drive();
        t1_minor_add(1);
        t1_anim_push(0x25);
    }
}

/* 800D16D4 */
void t1_n19_2(void)
{
    
    GUEST_FRAME(f, 0x18);
    t1_set_1c(0x400036);
    t1_flag(4, 4);
    t1_list_mode(0);
    if (kcd_drive_state() == 3) t1_minor_add(1);
}

/* 800D1738 */
void t1_n19_3(void)
{
    
    GUEST_FRAME(f, 0x18);
    if (kcd_drive_state() != 1) return;
    t1_flag(1, 0x49);
    t1_minor_add(-2);
    t1_anim_push(0x26);
    mem_w32(mem_r32(K_STATE) + 0xD4, 0x1F);
}

/* 8002B428 */
void kcd_open_drive(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 k = mem_r32(0x800BCBA8u);
    if (mem_r32(k)) return;
    kcd_stop(1);
    const u32 k2 = mem_r32(0x800BCBA8u);
    mem_w32(k2, 2);
    mem_w32(k2 + 4, 0);
}

/* 8002B528 */
u32 kcd_drive_state(void)
{
    
    const u32 k = mem_r32(0x800BCBA8u);
    const u32 s = mem_r32(k);
    if (s == 2) return mem_r32(k + 4) == s ? 2u : 1u;
    if (s == 3) return mem_r32(k + 4) ? 1u : 3u;
    return s == 4 ? 1u : 0u;
}

/* 800D4140 */
u32 t1_clock(void)
{
    
    return mem_r32(scene() + 0x20);
}

/* 800D4158 */
void t1_name_to_scene(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 src = t1_name_buf(0), dst = scene() + 0x948;
    u32 n = 0;
    while (n < 8 && mem_r8(src + n)) {
        mem_w8(dst + n, mem_r8(src + n));
        ++n;
    }
    mem_w8(dst + n, 0);
}

/* 800DA1B8 */
void t1_stats_reset(void)
{
    
    const u32 P = pilot();
    for (u32 i = 0; i < 180; ++i) mem_w8(P + 0x43C + i, 0);
    for (u32 i = 0; i < 80; ++i) mem_w8(P + 0x3EC + i, 0);
    for (u32 i = 0; i < 60; ++i) {
        for (size_t _i3 = 0; _i3 < 5; ++_i3) { const u32 o = ((const u32[]){0x374u, 0x338u, 0x2FCu, 0x2C0u, 0x3B0u})[_i3]; mem_w8(P + i + o, 0); }
        for (size_t _i4 = 0; _i4 < 5; ++_i4) { const u32 o = ((const u32[]){0x1D0u, 0x158u, 0xE0u, 0x68u, 0x248u})[_i4]; mem_w16(P + o + 2 * i, 0xD2F0); }
        mem_w32(P + 0x4F0 + 4 * i, 0);
        mem_w32(P + 0x5E0 + 4 * i, 0);
    }
    mem_w32(P + 0x6D0, 0);
    mem_w32(P + 0x6D4, 0);
    mem_w32(P + 0x6D8, 0);
}

/* 800D41C8 */
void t1_pilot_serialise(void)
{
    
    GUEST_FRAME(f, 8);
    const u32 p = mem_r32(mem_r32(K_CARDS) + 0x2F8), sc = scene(), P = pilot();
    mem_w32(p + 4, mem_r32(sc + 0x968));
    for (u32 k = 0; k < 6; ++k) {
        const u32 t = p + 0x2C4 + 0x44 * k, s = sc + 0x5C * k;
        for (u32 i = 0; i < 20; ++i) mem_w16(t + 2 * i, mem_r16(s + 0x172 + 2 * i));
        for (u32 o = 0; o < 0x1C; o += 4) mem_w32(t + 0x28 + o, mem_r32(s + 0x19C + o));
        mem_w8(p + 0x464, (mem_r32(sc + 0x120) & 4u) ? 0u : 1u);
    }
    for (u32 j = 0; j < 8; ++j) {
        mem_w8(p + 0x1A + j, 0);
        for (u32 b = 0; b < 8; ++b) mem_w8(p + 0x1A + j, mem_r8(p + 0x1A + j) | ((mem_r8(P + 8 * j + b + 0x18) & 1u) << b));
    }
    for (u32 j = 0; j < 2; ++j) {
        mem_w8(p + 0x18 + j, 0);
        for (u32 b = 0; b < 8; ++b) mem_w8(p + 0x18 + j, mem_r8(p + 0x18 + j) | ((mem_r8(P + 8 * j + b + 0x58) & 1u) << b));
    }
    for (u32 i = 0; i < 60; ++i) {
        mem_w16(p + 0x22 + 2 * i, mem_r16(P + 0x68 + 2 * i));
        mem_w16(p + 0x9A + 2 * i, mem_r16(P + 0xE0 + 2 * i));
        mem_w16(p + 0x112 + 2 * i, mem_r16(P + 0x158 + 2 * i));
        mem_w16(p + 0x18A + 2 * i, mem_r16(P + 0x1D0 + 2 * i));
    }
    for (u32 j = 0; j < 30; ++j) {
        const u32 o[4] = {0x2C0, 0x2FC, 0x338, 0x374}, d[4] = {0x202, 0x220, 0x23E, 0x25C};
        for (u32 k = 0; k < 4; ++k)
            mem_w8(p + d[k] + j, (mem_r8(P + o[k] + 2 * j) & 0xFu) | ((mem_r8(P + o[k] + 2 * j + 1) & 0xFu) << 4));
    }
    for (u32 j = 0; j < 20; ++j) {
        mem_w8(p + 0x27A + j, 0);
        for (u32 b = 0; b < 4; ++b)
            mem_w8(p + 0x27A + j, mem_r8(p + 0x27A + j) | ((mem_r8(P + 4 * j + b + 0x3EC) & 3u) << (2 * b)));
    }
    for (u32 j = 0; j < 45; ++j) {
        mem_w8(p + 0x28E + j, 0);
        for (u32 b = 0; b < 4; ++b)
            mem_w8(p + 0x28E + j, mem_r8(p + 0x28E + j) | ((mem_r8(P + 4 * j + b + 0x43C) & 3u) << (2 * b)));
    }
    const u32 d = mem_r32(K_DISPLAY);
    mem_w16(p + 0x460, mem_r16(d + 8));
    mem_w16(p + 0x462, mem_r16(d + 0xC));
    mem_w8(p + 0x45D, mem_r8(sc + 0x398));
    mem_w8(p + 0x45E, mem_r8(sc + 0x399));
    mem_w8(p + 0x45C, mem_r8(sc + 0x39A));
    mem_w16(p + 0x2C0, mem_r16(P + 0x6D4));
    mem_w16(p + 0x2C2, mem_r16(P + 0x6D8));
    mem_w32(p + 0x468, 0);
    mem_w16(p + 0x14, mem_r8(P + 1));
    if (mem_r8(sc + 0x39C) & 1u) mem_w32(p + 0x468, 1);
    if (mem_r32(sc + 0x120) & 1u) mem_w32(p + 0x468, mem_r32(p + 0x468) | 2u);
    if (mem_r32(sc + 0x120) & 2u) mem_w32(p + 0x468, mem_r32(p + 0x468) | 4u);
    if (mem_r8(sc + 0x95A) == 1) mem_w32(p + 0x468, mem_r32(p + 0x468) | 8u);
    for (s32 i = 16; i >= 0; --i) mem_w8(p + 0x46C + ((u32)(i)), 0);
}

/* 800D5A38 */
s32 t1_pilot_saved(u32 k)
{
    
    if (k >= 3) return -1;
    return ((s32)(mem_r8(mem_r32(mem_r32(K_CARDS) + 0x2E8) + 8) >> k)) & 1;
}

/* 800D5C80 */
u32 t1_pilots_saved(void)
{
    
    return mem_r8(mem_r32(mem_r32(K_CARDS) + 0x2E8) + 8);
}

/* 800DC028 */
void t1_list_mode(u32 mode)
{
    
    const u32 t = mem_r32(K_SCREENS);
    if (mode == 2) mem_w32(t + 0x54, mem_r32(t + 0x54) | 0xAu);
    else if (mode == 1) mem_w32(t + 0x54, (mem_r32(t + 0x54) | 2u) & ~8u);
    else mem_w32(t + 0x54, mem_r32(t + 0x54) & ~0xAu);
}

static u32 save_path(u32 slot)
{ return mem_r32(K_CARDS) + 26 * slot + 0x2B4; }

void t1_io_begin(void)
{
    const u32 b = mem_r32(K_CARDS);
    if (!mem_r16(b + 0x35A)) {
        mem_w16(b + 0x35A, 1);
        mem_w16(b + 0x358, 0);
    }
}

s32 t1_io_retry(void)
{
    const u32 b = mem_r32(K_CARDS);
    if (mem_r16s(b + 0x358) < 3) {
        mem_w16(b + 0x358, mem_r16(b + 0x358) + 1);
        return 0;
    }
    t1_card_flags_reset();
    mem_w16(mem_r32(K_CARDS) + 0x35A, 0);
    return -1;
}

u32 t1_save_sum(u32 p, u32 n)
{
    u32 v = K_SAVE_SUM;
    for (u32 i = 0; i <= n; ++i) v ^= mem_r32(p + 4 + 4 * i);
    return v;
}

/* 800D5E74 */
s32 t1_card_format(u32 slot)
{
    
    GUEST_FRAME(f, 0x18);
    if (slot >= 2) return -1;
    if (!t1_cards_idle()) return 0;
    const bool asked = t1_card_status(slot) == 3;       /* (the check that was still running may have found another card) */
    const u32 r = asked ? card_format(0x800AD808u, slot << 4) : 0;
    t1_card_flags_reset();
    return !asked ? CARD_IS_ANOTHER : r == 1 ? 1 : -1;
}

/* 800D5EC4 */
s32 t1_save_create(u32 slot)
{
    
    GUEST_FRAME(f, 0x20);
    if (!t1_cards_idle()) return 0;
    const u32 fd = psx_file_open(save_path(slot), 0x20200);
    mem_w32(mem_r32(K_CARDS) + 0x3C, fd);
    psx_file_close(fd);
    t1_card_flags_reset();
    return fd == 0xFFFFFFFFu ? -1 : 1;
}

/* 800D64C4 */
s32 t1_card_free(u32 slot)
{
    
    GUEST_FRAME(f, 0x68);
    if (slot >= 2 || !t1_cards_idle()) return -1;
    mem_w16(mem_r32(K_CARDS) + 2 * slot + 0x54, 15);
    const u32 pat = FRAME_AT(f, 0x10), ent = FRAME_AT(f, 0x20);
    libc_sprintf(pat, 0x800CC55Cu, (const u32[]){slot}, 1);
    u32 n = 0;
    if (psx_first_file(pat, ent)) {
        do {
            /* BIOS names are fixed-width and may occupy all 20 bytes. */
            const u32 cards = mem_r32(K_CARDS);
            const u32 name = cards + 300 * slot + 92 + 20 * n++;
            for (u32 j = 0; j < 20; ++j) mem_w8(name + j, mem_r8(ent + j));
            const u32 size = mem_r32(ent + 0x18);
            const u32 blocks = (size >> 13) + !!(size & 0x1FFFu);
            const u32 b = cards + 2 * slot + 0x54, left = mem_r16(b);
            mem_w16(b, blocks < left ? left - blocks : 0);
        } while (n < 15 && psx_next_file(ent));
    }
    mem_w16(mem_r32(K_CARDS) + 2 * slot + 0x58, n);
    t1_card_flags_reset();
    return mem_r16s(mem_r32(K_CARDS) + 2 * slot + 0x54);
}

s32 t1_io_end(u32 slot, u32 reset, bool keep_on)
{
    const s32 r = t1_card_wait(4, slot, 0);
    if (r == -1) return 0;
    psx_file_close(mem_r32(mem_r32(K_CARDS) + 0x3C));
    mem_w8(mem_r32(K_CARDS) + 0x336, 0);
    if (r) {
        const u32 b = mem_r32(K_CARDS);
        if (mem_r16s(b + 0x358) < 3) {
            mem_w16(b + 0x358, mem_r16(b + 0x358) + 1);
            return 0;
        }
        mem_w16(mem_r32(K_CARDS) + 0x35A, 0);
        t1_card_flags_reset();
        return -1;
    }
    if (!keep_on) mem_w16(mem_r32(K_CARDS) + 0x35A, 0);
    if (reset == 1) t1_card_flags_reset();
    return 1;
}

/* 800D6D78 */
s32 t1_save_header(u32 slot, u32 reset)
{
    
    GUEST_FRAME(f, 0x20);
    if (!t1_cards_idle()) return 0;
    t1_io_begin();
    if (!mem_r8(mem_r32(K_CARDS) + 0x336)) {
        const u32 fd = psx_file_open(save_path(slot), 0x8002);
        mem_w32(mem_r32(K_CARDS) + 0x3C, fd);
        if (fd == 0xFFFFFFFFu) return t1_io_retry();
        psx_file_write(fd, mem_r32(K_ACCOUNT), 640);
        mem_w8(mem_r32(K_CARDS) + 0x336, 1);
    }
    return t1_io_end(slot, reset, true);
}

/* 800D6F04 */
s32 t1_save_dir(u32 slot, s32 k, u32 reset)
{
    
    GUEST_FRAME(f, 0x20);
    if (!t1_cards_idle()) return 0;
    t1_io_begin();
    if (!mem_r8(mem_r32(K_CARDS) + 0x336)) {
        const u32 d = mem_r32(mem_r32(K_CARDS) + 0x2E8);
        if (k < 0) {
            mem_w8(d + 8, 0);
            mem_w32(mem_r32(mem_r32(K_CARDS) + 0x2E8) + 0xC, 0);
        } else {
            mem_w8(d + 8, mem_r8(d + 8) | (1u << (((u32)(k)) & 31u)));
            const u32 d2 = mem_r32(mem_r32(K_CARDS) + 0x2E8);
            mem_w32(d2 + 0xC, mem_r32(d2 + 0xC) + 1);
        }
        const u32 d3 = mem_r32(mem_r32(K_CARDS) + 0x2E8);
        mem_w32(d3, t1_save_sum(d3, 30));
        const u32 fd = psx_file_open(save_path(slot), 0x8002);
        mem_w32(mem_r32(K_CARDS) + 0x3C, fd);
        if (fd == 0xFFFFFFFFu) return t1_io_retry();
        psx_file_lseek(fd, 640, 0);
        psx_file_write(mem_r32(mem_r32(K_CARDS) + 0x3C), mem_r32(mem_r32(K_CARDS) + 0x2E8), 128);
        mem_w8(mem_r32(K_CARDS) + 0x336, 1);
    }
    return t1_io_end(slot, reset, true);
}

/* 800D713C */
s32 t1_save_pilot(u32 slot, u32 k, u32 rank, u32 reset)
{
    
    GUEST_FRAME(f, 0x28);
    if (!t1_cards_idle()) return 0;
    t1_io_begin();
    if (rank < 6) {
        const u32 b = mem_r32(K_CARDS);
        mem_w16(mem_r32(b + 0x2F8) + 0x14, rank);
        mem_w16(mem_r32(b + 0x2F8) + 0x16, mem_r16(mem_r32(b + 4 * k + 0x2EC) + 0x16));
        mem_w16(mem_r32(b + 0x2F8) + 0x16, mem_r16(mem_r32(b + 0x2F8) + 0x16) | (1u << rank));
    } else if (rank == 6) {
        const u32 b = mem_r32(K_CARDS);
        mem_w16(mem_r32(b + 0x2F8) + 0x14, 0);
        mem_w16(mem_r32(b + 0x2F8) + 0x16, 0);
    }
    if (!mem_r8(mem_r32(K_CARDS) + 0x336)) {
        const u32 p = mem_r32(mem_r32(K_CARDS) + 0x2F8);
        mem_w32(p, t1_save_sum(p, 286));
        const u32 fd = psx_file_open(save_path(slot), 0x8002);
        mem_w32(mem_r32(K_CARDS) + 0x3C, fd);
        if (fd == 0xFFFFFFFFu) return t1_io_retry();
        psx_file_lseek(fd, 1152 * k + 768, 0);
        psx_file_write(mem_r32(mem_r32(K_CARDS) + 0x3C), mem_r32(mem_r32(K_CARDS) + 0x2F8), 1152);
        mem_w8(mem_r32(K_CARDS) + 0x336, 1);
    }
    return t1_io_end(slot, reset, true);
}

/* 800D6604 */
s32 t1_save_read_dir(u32 slot, u32 reset)
{
    
    GUEST_FRAME(f, 0x20);
    if (!t1_cards_idle()) return 0;
    t1_io_begin();
    if (!mem_r8(mem_r32(K_CARDS) + 0x336)) {
        const u32 fd = psx_file_open(save_path(slot), 0x8001);
        mem_w32(mem_r32(K_CARDS) + 0x3C, fd);
        if (fd == 0xFFFFFFFFu) {
            const u32 b = mem_r32(K_CARDS);
            if (mem_r16s(b + 0x358) < 3) {
                mem_w16(b + 0x358, mem_r16(b + 0x358) + 1);
                return 0;
            }
            t1_card_flags_reset();
            mem_w16(mem_r32(K_CARDS) + 0x35A, 0);
            return -1;
        }
        psx_file_lseek(fd, 640, 0);
        psx_file_read(mem_r32(mem_r32(K_CARDS) + 0x3C), mem_r32(mem_r32(K_CARDS) + 0x2E8), 128);
        mem_w8(mem_r32(K_CARDS) + 0x336, 1);
    }
    const s32 r = t1_card_wait(4, slot, 0);
    if (r == -1) return 0;
    psx_file_close(mem_r32(mem_r32(K_CARDS) + 0x3C));
    mem_w8(mem_r32(K_CARDS) + 0x336, 0);
    const u32 d = mem_r32(mem_r32(K_CARDS) + 0x2E8);
    if (mem_r32(d) == t1_save_sum(d, 30) && mem_r32(d + 4) == 0x990426u) {
        if (r) {
            const u32 b = mem_r32(K_CARDS);
            if (mem_r16s(b + 0x358) < 3) {
                mem_w16(b + 0x358, mem_r16(b + 0x358) + 1);
                return 0;
            }
            mem_w16(mem_r32(K_CARDS) + 0x35A, 0);
            t1_card_flags_reset();
            return -1;
        }
        mem_w16(mem_r32(K_CARDS) + 0x35A, 0);
        if (reset == 1) t1_card_flags_reset();
        return 1;
    }
    t1_card_flags_reset();
    mem_w16(mem_r32(K_CARDS) + 0x35A, 0);
    return 2;
}

/* 800D6814 */
s32 t1_save_read_pilots(u32 slot, u32 reset)
{
    
    GUEST_FRAME(f, 0x20);
    if (!t1_cards_idle()) return 0;
    const u32 b0 = mem_r32(K_CARDS);
    if ((mem_r8(mem_r32(b0 + 0x2E8) + 8) >> (mem_r16(b0 + 0x50) & 31u)) & 1u) {
        if (!t1_cards_idle()) return 0;
        t1_io_begin();
    s32 fail(s32 r) {
            mem_w16(mem_r32(K_CARDS) + 0x35A, 0);
            mem_w16(mem_r32(K_CARDS) + 0x50, 0);
            return r;
        }
    s32 retry(void) {
            const u32 b = mem_r32(K_CARDS);
            if (mem_r16s(b + 0x358) < 3) {
                mem_w16(b + 0x358, mem_r16(b + 0x358) + 1);
                return 0;
            }
            t1_card_flags_reset();
            return fail(-1);
        }
        if (!mem_r8(mem_r32(K_CARDS) + 0x336)) {
            const u32 fd = psx_file_open(save_path(slot), 0x8001);
            mem_w32(mem_r32(K_CARDS) + 0x3C, fd);
            if (fd == 0xFFFFFFFFu) return retry();
            const u32 b = mem_r32(K_CARDS);
            psx_file_lseek(fd, 1152u * ((u32)(mem_r16s(b + 0x50))) + 768, 0);
            const u32 b2 = mem_r32(K_CARDS);
            psx_file_read(mem_r32(b2 + 0x3C), mem_r32(b2 + 4u * ((u32)(mem_r16s(b2 + 0x50))) + 0x2EC), 1152);
            mem_w8(mem_r32(K_CARDS) + 0x336, 1);
        }
        const s32 r = t1_card_wait(4, slot, 0);
        if (r == -1) return 0;
        psx_file_close(mem_r32(mem_r32(K_CARDS) + 0x3C));
        mem_w8(mem_r32(K_CARDS) + 0x336, 0);
        if (r) return retry();
        const u32 b = mem_r32(K_CARDS);
        const u32 p = mem_r32(b + 4u * ((u32)(mem_r16s(b + 0x50))) + 0x2EC);
        if (mem_r32(p) != t1_save_sum(p, 286)) {
            t1_card_flags_reset();
            return fail(2);
        }
    }
    const u32 b = mem_r32(K_CARDS);
    if (mem_r16s(b + 0x50) < 2) {
        mem_w16(b + 0x50, mem_r16(b + 0x50) + 1);
        return 0;
    }
    mem_w16(b + 0x50, 0);
    if (reset == 1) t1_card_flags_reset();
    return 1;
}

/* 800DBFE4 */
void t1_new_pilot(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 t = mem_r32(K_SCREENS);
    if (mem_r32(t + 0x54) & 1u) t1_pilot_name(mem_r16s(t + 0x50), mem_r16s(t + 0x52), 0);
}

/* 800DBD20 */
void t1_pilot_name(s32 x, s32 y, s32 k)
{
    
    GUEST_FRAME(f, 0x38);
    t1_prim_mode(4);
    t1_text_semi(2);
    t1_text_fold(1, 0x1E, 0x28);
    t1_text_fold_at(((u32)(t1_fade_value(0xF))));
    t1_prim_rgb(0x80, 0x80, 0x80);
    t1_prim_origin(((u32)(((s16)(x)))), ((u32)(((s16)(y)))));
    t1_printf(t1_name_buf(k), 0, 0, 0);
    if (!(mem_r32(mem_r32(K_SCREENS) + 0x54) & 4u)) return;
    const u32 d = FRAME_AT(f, 0x10), pen = FRAME_AT(f, 0x20);
    mem_w8(d + 0xB, 0);
    mem_w8(d + 8, 0x28);
    mem_w8(d + 9, 0x28);
    mem_w8(d + 0xA, 0x28);
    
    mem_w16(pen, mem_r16(mem_r32(0x800DDA58u) + 0x20));
    mem_w16(pen + 2, mem_r16(mem_r32(0x800DDA58u) + 0x22));
    const u32 X = mem_r16(pen), Y = mem_r16(pen + 2);
    const u32 seg[6][4] = {{X, Y, X + 8, Y},          {X, Y + 9, X + 8, Y + 9}, {X, Y + 18, X + 8, Y + 18},
                           {X, Y, X, Y + 18},          {X + 4, Y, X + 4, Y + 18}, {X + 8, Y, X + 8, Y + 18}};
    for (size_t _i5 = 0; _i5 < AC3_COUNT(seg); ++_i5) { __auto_type s = (seg)[_i5]; 
        mem_w16(d, s[0]);
        mem_w16(d + 2, s[1]);
        mem_w16(d + 4, s[2]);
        mem_w16(d + 6, s[3]);
        mem_w32(mem_r32(K_STATE) + 8, t1_line2(d, mem_r32(mem_r32(K_STATE) + 8), mem_r32(mem_r32(K_SCREENS) + 0x10)));
     }
}

/* 800D90E8 */
u32 t1_line2(u32 d, u32 p, u32 ot)
{
    
    GUEST_FRAME(f, 0x20);
    p = t1_line(d, p, ot);
    mem_w16(d + 2, mem_r16(d + 2) + 1);
    mem_w16(d + 6, mem_r16(d + 6) + 1);
    return t1_line(d, p, ot);
}

/* 800D9024 */
u32 t1_line(u32 d, u32 p, u32 ot)
{
    shape_line(d, ot);
    return p;
}

/* 800DC098 */
void t1_new_flags(u32 mode, u32 skip)
{
    
    GUEST_FRAME(f, 0x20);
    u32 saved = t1_pilots_saved();
    if (skip == 1) saved &= ~(1u << mem_r8(mem_r32(K_STATE) + 0x5D));
    if (!(mem_r32(mem_r32(K_SCREENS) + 0x54) & 2u)) return;
    if (mode == 0) {
        t1_prim_mode(4);
        t1_text_fold(1, 1, 1);
        t1_text_semi(2);
        t1_text_fold_at(1);
        const u32 y[3] = {0x96, 0xCC, 0x101};
        for (u32 k = 0; k < 3; ++k) {
            t1_prim_origin(0x6A, y[k]);
            if ((saved >> k) & 1u) {
                t1_prim_rgb(0x80, 0x80, 0x80);
                t1_printf(t1_name_buf(((s32)(k + 1))), 0, 0, 0);
            } else {
                t1_prim_rgb(0x40, 0x40, 0x40);
                t1_printf(0x800CC5B0u, 0, 0, 0);
            }
        }
    }
    if (mode == 1) {
        t1_prim_mode(4);
        t1_text_semi(2);
        t1_text_fold(1, 1, 1);
        t1_text_fold_at(1);
        const u32 y[3] = {0xBD, 0xF2, 0x125};
        for (u32 k = 0; k < 3; ++k) {
            const u32 x = (mem_r32(mem_r32(K_SCREENS) + 0x54) & 8u) ? 0x51u : 0x6Au;
            t1_prim_origin(x, y[k]);
            if ((saved >> k) & 1u) {
                t1_prim_rgb(0x80, 0x80, 0x80);
                if (k == 0) t1_flag(2, 0);
                if (k == 2) t1_flag(4, 0);
                t1_printf(t1_name_buf(((s32)(k + 1))), 0, 0, 0);
            } else {
                t1_prim_rgb(0x40, 0x40, 0x40);
                if (k == 0) t1_flag(2, 1);
                if (k == 2) t1_flag(4, 1);
                t1_printf(0x800CC5B0u, 0, 0, 0);
            }
        }
    }
}
