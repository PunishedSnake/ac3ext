/*
 * o2_load.c - translated from upstream AC3-decomp engine/sim/game/o2_load.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_O (0x80112DC4u)

#define K_DISPLAY (0x800BCE48u)

#define K_P2 (0x80112DF0u)
#define K_BRIEF (0x80112DC8u)
#define K_CARDS (0x80112DECu)

#define K_LOADER (0x80112E0Cu)
#define K_HANGAR (0x80112DA8u)

#define K_RECORD_LOADED (0x8009B904u)

static u32 O(void)
{ return mem_r32(K_O); }

static u32 sc(void)
{ return mem_r32(G_SCENE); }

static u32 req_list(void)
{ return mem_r32(G_EXIT) + 0x60; }

/* 800ECD4C */
s32 o2_dir_entries(u32 dirp, u32 out)
{
    
    const u32 d = mem_r32(dirp);
    const s32 n = mem_r32s(d);
    for (s32 i = 0; i < n; ++i) mem_w32(out + 4 * ((u32)(i)), d + 4 * ((u32)(mem_r32s(d + 4 + 4 * ((u32)(i))) / 4)));
    return n;
}

/* 800ECDA8 */
u32 o2_upload_pack(u32 pack)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 buf = mem_alloc(0x30000);
    u32 dir, n;
    if (mem_r32(pack) == 0x1A7A6C55u) {
        ulz_decode(pack, buf);
        dir = ld_relocate_dir(buf);
        n = mem_r32(buf);
    } else {
        dir = ld_relocate_dir(pack);
        n = mem_r32(pack);
    }
    ld_upload_tims(dir, ((s32)(n)));
    heap_set(buf);
    return 1;
}

/* 800ECF88 */
u32 o2_upload_tim(u32 tim)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 buf = mem_alloc(0x9000);
    u32 t = tim;
    if (mem_r32(tim) == 0x1A7A6C55u) {
        ulz_decode(tim, buf);
        t = buf;
    }
    load_tim(t);
    return heap_set(buf);
}

/* 800E37F8 */
void o2_pilots_alloc(void)
{
    
    GUEST_FRAME(f, 0x20);
    mem_w32(K_P2, mem_alloc(0x360));
    mem_w32(mem_r32(K_P2) + 0x2E8, mem_alloc(0x80));
    for (u32 i = 0; i < 4; ++i) {
        const u32 b = mem_alloc(0x480);
        if (i < 3) mem_w32(mem_r32(K_P2) + 4 * i + 0x2EC, b);
        else mem_w32(mem_r32(K_P2) + 0x2F8, b);
    }
    for (u32 i = 0; i < 7; ++i) {
        const u32 b = mem_alloc(0x180);
        if (i >= 6) mem_w32(mem_r32(K_P2) + 0x314, b);
        else mem_w32(mem_r32(K_P2) + 4 * i + 0x2FC, b);
    }
}

/* 800E38DC */
void o2_cards_setup(u32 dirp, u32 pal)
{
    
    GUEST_FRAME(f, 0x30);
    const u32 b = mem_alloc(0x280);
    mem_w32(K_CARDS, b);
    mem_w16(b, mem_r16(0x800CCD38u));
    mem_w8(b + 2, mem_r8(0x800CCD3Au));
    mem_w8(mem_r32(K_CARDS) + 2, 19);
    mem_w8(mem_r32(K_CARDS) + 3, 2);
    u32 d = mem_r32(K_CARDS) + 4, s = 0x800CCD3Cu;
    for (; s != 0x800CCD5Cu; s += 16, d += 16)
        for (u32 k = 0; k < 16; k += 4) mem_w32(d + k, mem_r32(s + k));
    mem_w32(d, mem_r32(s));
    mem_w16(d + 4, mem_r16(s + 4));
    mem_w8(d + 6, mem_r8(s + 6));
    for (u32 k = 0; k < 3; ++k) mem_w32(mem_r32(K_CARDS) + 0x44 + 4 * k, 0);
    const u32 c = mem_r32(K_CARDS);
    mem_w16(c + 0x50, 1);
    for (u32 k = 0; k < 4; ++k) mem_w8(c + 0x52 + k, mem_r8(0x800CCD64u + k));
    mem_w8(c + 0x56, 0);
    mem_w8(mem_r32(K_CARDS) + 0x57, 0);
    mem_w32(mem_r32(K_CARDS) + 0x58, 0);
    mem_w32(mem_r32(K_CARDS) + 0x5C, 0);
    const u32 ents = FRAME_AT(f, 0x10);
    const s32 n = o2_dir_entries(dirp, ents);
    mem_w8(mem_r32(K_CARDS) + 2, ((u32)(n + 16)));
    for (u32 k = 0; k < 8; ++k) mem_w32(mem_r32(K_CARDS) + 0x60 + 4 * k, mem_r32(mem_r32(ents) + 0x14 + 4 * k));
    for (s32 j = 0; j < n; ++j)
        for (u32 k = 0; k < 32; ++k)
            mem_w32(mem_r32(K_CARDS) + 0x80 + 128 * ((u32)(j)) + 4 * k, mem_r32(mem_r32(ents + 4 * ((u32)(j))) + 0x40 + 4 * k));
    for (u32 k = 0; k < 32; ++k) mem_w32(mem_r32(K_CARDS) + 0x200 + 4 * k, mem_r32(pal + 4 * k));
}

/* 800F74C8 */
void o2_voice_alloc(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 b = mem_alloc(0x101C);
    mem_w32(b + 0xC, 0x3FFF);
    mem_w32(b + 4, 0);
    mem_w32(b + 8, 0);
    mem_w32(b, 0);
    mem_w32(b + 0x10, 255);
    mem_w32(b + 0x14, 0);
    mem_w32(K_LOADER, b);
}

/* 800F7514 */
void o2_voice_script(u32 s)
{
    
    mem_w32(mem_r32(K_LOADER) + 0x1018, s);
}

/* 800FB2A0 */
u32 o2_brief_kind(s32 mission)
{
    
    if (!mission) {
        mem_w32(O() + 0x80, 1);
        return 1;
    }
    if (mission < 20) return 0;
    if (mission < 35) return 1;
    if (mission < 40) return 3;
    if (mission < 45) return 2;
    if (mission < 49) return 3;
    if (mission < 54) return 2;
    if (mission == 54) return 1;
    if (mission < 57) return 2;
    if (mission < 59) return 3;
    return 0;
}

/* 800F7244 */
u32 o2_poly_g4(u32 d, u32 p, u32 ot)
{
    
    mem_w8(p + 3, 8);
    mem_w8(p + 7, 0x38);
    mem_w8(p + 7, mem_r8(d + 0x13) ? 0x3Au : 0x38u);
    for (u32 k = 0; k < 4; ++k) {
        mem_w8(p + 4 + 8 * k, mem_r8(d + 0x10 + 4 * k));
        mem_w8(p + 5 + 8 * k, mem_r8(d + 0x11 + 4 * k));
        mem_w8(p + 6 + 8 * k, mem_r8(d + 0x12 + 4 * k));
    }
    for (u32 k = 0; k < 4; ++k) {
        mem_w16(p + 8 + 8 * k, mem_r16(d + 4 * k));
        mem_w16(p + 10 + 8 * k, mem_r16(d + 2 + 4 * k));
    }
    ot_link(ot, p);
    return p + 36;
}

u32 o2_load_bar(u32 packet)
{ return o2_loading_progress(packet); }

/* 800FB4F0 */
u32 o2_ld_common(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 list = req_list();
    mem_w32(list, 0x71);
    const u32 buf = mem_alloc(records_size(list, 1));
    mem_w32(sc() + 0x44, 1);
    request_records(req_list(), 1, buf, K_RECORD_LOADED);
    mem_w32(O() + 0x1C8, 1);
    mem_w32(O() + 0x1CC, 0);
    return 1;
}

/* 800FB574 */
u32 o2_ld_wait(void)
{
    
    return mem_r32(sc() + 0x44) == 0 ? 1u : 0u;
}

/* 800FB58C */
u32 o2_ld_common_unpack(void)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 d = ld_relocate_dir(mem_r32(req_list()));
    o2_upload_pack(mem_r32(d));
    if (!mem_r32(O() + 0x80)) o2_upload_pack(mem_r32(d + 8));
    if (mem_r32(O() + 0x80) == 1) o2_upload_pack(mem_r32(d + 0xC));
    if (mem_r32(O() + 0x80) == 2) o2_upload_pack(mem_r32(d + 0x10));
    if (mem_r32(O() + 0x80) == 3) o2_upload_pack(mem_r32(d + 0x14));
    snd_load_bank(mem_r32(d + 4));
    heap_set(mem_r32(d + 4));
    if (!mem_r16(O() + 0x1C6)) o2_group_set(2, (1u << ((mem_r32(O() + 0x80) + 2) & 31)) | 2u);
    const u32 v = sound_play(mem_r32(0x80111700u + 4 * mem_r32(O() + 0x80)));
    mem_w32(O() + 0x130, v);
    return 1;
}

/* 800FB6E8 */
u32 o2_ld_brief(void)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 list = req_list();
    mem_w32(list, ((u32)(mem_r16s(0x80111688u + 2 * ((u32)(mem_r16s(sc() + SC_MISSION)))))));
    const u32 size = records_size(list, 1);
    mem_w32(O() + 0x1C8, mem_r32(O() + 0x1C8) + size);
    const u32 buf = mem_alloc(size);
    mem_w32(O() + 0x1D0, buf);
    mem_w32(O() + 0x1CC, 0);
    mem_w32(sc() + 0x44, 1);
    request_records(req_list(), 1, buf, K_RECORD_LOADED);
    return 1;
}

/* 800FB7A4 */
u32 o2_ld_progress(void)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 at = FRAME_AT(f, 0x10);
    load_progress(at);
    const u32 now = mem_r32(at), last = mem_r32(O() + 0x1D0);
    mem_w32(O() + 0x1D0, now);
    mem_w32(O() + 0x1CC, mem_r32(O() + 0x1CC) + now - last);
    return mem_r32(sc() + 0x44) == 0 ? 1u : 0u;
}

/* 800FB7F4 */
u32 o2_ld_brief_unpack(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 d = ld_relocate_dir(mem_r32(req_list()));
    mem_w32(O() + 0x20, d);
    mem_w32(O() + 0x1C0, mem_r32(d + 8));
    const u32 b = mem_r32(O() + 0x20);
    mem_w32(K_BRIEF, mem_r32(b));
    o2_upload_pack(mem_r32(b + 0x1C));
    o2_upload_pack(mem_r32(mem_r32(O() + 0x20) + 0x20));
    const u32 k = 0x8010E674u + 8u * ((u32)(mem_r16s(sc() + SC_MISSION))) + 1 + 2u * mem_r8(sc() + 0x956);
    u32 pic = 0;
    if (!mem_r8(k)) pic = mem_r32(mem_r32(O() + 0x20) + 0x10);
    else if (mem_r8(k) == 1) pic = mem_r32(mem_r32(O() + 0x20) + 0x14);
    if (mem_r8(k) <= 1) {
        const u32 dd = ld_relocate_dir(pic);
        o2_upload_tim(mem_r32(dd));
    }
    heap_set(mem_r32(mem_r32(O() + 0x20) + 0x1C));
    mem_w32(O() + 0x120, ld_relocate_dir(mem_r32(mem_r32(O() + 0x20) + 4)));
    return 1;
}

/* 800FB948 */
u32 o2_ld_hangar(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 list = req_list();
    mem_w32(list, 0x72);
    const u32 buf = mem_alloc(records_size(list, 1));
    mem_w32(O() + 0x1D0, buf);
    mem_w32(sc() + 0x44, 1);
    request_records(req_list(), 1, buf, K_RECORD_LOADED);
    return 1;
}

/* 800FB9C4 */
u32 o2_ld_hangar_wait(void)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 at = FRAME_AT(f, 0x10);
    load_progress(at);
    const u32 now = mem_r32(at), last = mem_r32(O() + 0x1D0);
    mem_w32(O() + 0x1D0, now);
    mem_w32(O() + 0x1CC, mem_r32(O() + 0x1CC) + now - last);
    if (mem_r32(sc() + 0x44)) return 0;
    voice_release(mem_r32(O() + 0x130));
    return 1;
}

/* 800FBA30 */
u32 o2_ld_hangar_unpack(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 d = ld_relocate_dir(mem_r32(req_list()));
    mem_w32(O() + 0x18, d);
    snd_load_bank(mem_r32(d + 0x20));
    o2_upload_pack(mem_r32(mem_r32(O() + 0x18) + 0x1C));
    heap_set(mem_r32(mem_r32(O() + 0x18) + 0x1C));
    mem_w32(O() + 0xAC, mem_r32(mem_r32(O() + 0x18) + 0x14));
    mem_w32(O() + 0x154, mem_alloc(0x80));
    const u32 t = mem_alloc(0x10);
    const u32 d2 = mem_r32(O() + 0x18);
    mem_w32(O() + 0x1BC, t);
    o2_dir_entries(d2 + 0x10, t);
    mem_w32(O() + 0x158, ld_relocate_dir(mem_r32(mem_r32(O() + 0x18) + 0xC)));
    const u32 s = ld_relocate_dir(mem_r32(mem_r32(O() + 0x18) + 8));
    mem_w32(O() + 0x15C, s);
    o2_set_scripts(s, 0);
    o2_cards_setup(mem_r32(O() + 0x18), mem_r32(mem_r32(O() + 0x18) + 4));
    o2_hangar_alloc();
    return 1;
}

/* 800FBB74 */
u32 o2_ld_done(void)
{
    
    GUEST_FRAME(f, 0x18);
    if (o2_fade_state(1) == 2 ||
        ((mem_r32(sc() + 0x12C) & 0x10u) && !(mem_r32(sc() + 0x128) & 0x2Fu))) {
        o2_group_set(2, 0);
        return 2;
    }
    return 0;
}

/* 800FBBE0 */
u32 o2_ld_fade(void)
{
    
    GUEST_FRAME(f, 0x18);
    o2_fade_set(1, 1, 0, 10);
    return 2;
}

u32 o2_ld_state(u32 fn)
{
    switch (fn) {
    case 0x800FB4F0u: return o2_ld_common();
    case 0x800FB574u: return o2_ld_wait();
    case 0x800FB58Cu: return o2_ld_common_unpack();
    case 0x800FB6E8u: return o2_ld_brief();
    case 0x800FB7A4u: return o2_ld_progress();
    case 0x800FB7F4u: return o2_ld_brief_unpack();
    case 0x800FB948u: return o2_ld_hangar();
    case 0x800FB9C4u: return o2_ld_hangar_wait();
    case 0x800FBA30u: return o2_ld_hangar_unpack();
    case 0x800FBB74u: return o2_ld_done();
    case 0x800FBBE0u: return o2_ld_fade();
    default: {
        u32 out = 0;
        out = call_by_address(fn, "a loading state of overlay 2", 0, 0, 0, 0);
        return out;
    }
    }
}

/* 800F60F0 */
u32 o2_phase0(void)
{
    
    GUEST_FRAME(f, 0x40);
    const u32 dp = mem_r32(K_DISPLAY);
    mem_w8(dp + 0x44, 1);
    mem_w32(dp + 4, 1);
    mem_w32(dp + 0x14, 0);
    mem_w32(dp, mem_r32(dp) | 9u);
    cd_reset(0, 0);
    mem_w8(mem_r32(K_DISPLAY) + 0x10, 0);
    mem_w8(mem_r32(K_DISPLAY) + 0x11, 0);
    mem_w8(mem_r32(K_DISPLAY) + 0x12, 0);
    kcd_voice_reset();
    mem_w32(K_O, mem_alloc(0x284));
    for (u32 k = 0; k < 2; ++k) {
        const u32 b = mem_alloc(0x8000);
        mem_w32(O() + 4 * k + 0x278, b);
    }
    {
        const u32 s = sc();
        if (mem_r8(s + 0x3BC) == 0x36) mem_w8(s + 0x3BC, 0x22);
        if (mem_r8(sc() + 0x3BC) == 0x3A) mem_w8(sc() + 0x3BC, 0x27);
        if (mem_r8(sc() + 0x3BD) == 0x38) mem_w8(sc() + 0x3BD, 0x2A);
        if (mem_r8(sc() + 0x3BD) == 0x39) mem_w8(sc() + 0x3BD, 0x25);
        const u32 s2 = sc();
        if (mem_r8(s2 + 0x957) == 1) {
            const u32 v = mem_r8(0x8010E638u + ((u32)(mem_r16s(s2 + SC_MISSION))));
            mem_w16(s2 + 0x954, 0);
            mem_w16(s2 + SC_MISSION, v);
        }
    }
    mem_w32(O() + 0x80, o2_brief_kind(mem_r16s(sc() + SC_MISSION)));
    for (u32 gi = 0; gi < 3; ++gi) {
        const u32 b = mem_alloc(0x180);
        mem_w32(O() + 4 * gi + 0x16C, b);
        for (u32 i = 0; i < 32; ++i) {
            const u32 e = mem_r32(O() + 4 * gi + 0x16C) + 12 * i;
            mem_w16(e, 0);
            mem_w16(mem_r32(O() + 4 * gi + 0x16C) + 12 * i + 2, 0);
            o2_entry_reset(gi, i);
        }
    }
    {
        const u32 b = mem_alloc(0x10);
        mem_w32(O() + 0x1AC, b);
        mem_w16(b + 0xA, 0xFFFF);
    }
    for (u32 k = 0; k < 2; ++k) {
        mem_w32(O() + 4 * k, mem_alloc(0x40));
        const u32 b = mem_alloc(0x400);
        mem_w32(O() + 4 * k + 0xC, b);
    }
    for (u32 k = 0; k < 2; ++k) {
        const u32 b = mem_alloc(0x129C);
        mem_w32(O() + 4 * k + 0x38, b);
    }
    o2_screens_setup();
    o2_set_scripts(ld_relocate_dir(0x8010BBF0u), 2);
    o2_group_set(0, 0);
    o2_group_set(1, 0);
    o2_group_set(2, 1);
    o2_text_setup();
    mem_w32(G_WORLD, mem_alloc(0x2BC));
    o2_pilots_alloc();
    o2_voice_alloc();
    o2_voice_script(0x8010E854u);
    mem_w16(O() + 0x1C6, 0);
    reverb_on();
    {
        const u32 s = sc();
        if (mem_r32(s + 0x96C) & 0x10u) {
            mem_w32(O() + 0xC4, 0);
            if (mem_r16s(s + 0x954) == 1) mem_w16(s + 0x954, 3);
            const u32 s2 = sc();
            if (mem_r32(s2 + 0x96C) & 0x10u) mem_w16(s2 + SC_MISSION, 0x3B);
        }
    }
    {
        const u32 s = sc();
        if (mem_r16s(s + 0x954) == 1) {
            switch (mem_r8(s + 0x3BC)) {
            case 0x12: case 0x22: case 0x27: case 0x30: case 0x35: {
                mem_w32(s + 0x96C, mem_r32(s + 0x96C) | 8u);
                mem_w32(O() + 0xE0, 2);
                if (o2_mission_saved(mem_r8(s + 0x3BC))) {
                    const u32 s2 = sc();
                    const u32 v = mem_r32(s2 + 0x96C);
                    if (v & 0x20u) {
                        mem_w32(s2 + 0x96C, v & ~0x20u);
                        mem_w32(O() + 0xE0, 3);
                    } else {
                        mem_w32(s2 + 0x96C, v | 0x20u);
                    }
                }
                break;
            }
            default:
                mem_w32(s + 0x96C, mem_r32(s + 0x96C) & ~8u);
                break;
            }
            if (mem_r32(sc() + 0x96C) & 8u) {
                o2_shop_reset();
                return 0x4000000u;
            }
        }
    }
    const u32 s = sc();
    if (mem_r8(s + 0x95F) == 1) return 0x4000000u;
    if (mem_r32(s + 0x96C) & 1u) return 0x4000000u;
    if (mem_r8(s + 0x957) == 1) return 0x4000000u;
    const s32 st = mem_r16s(s + 0x954);
    if (st == 1) {
        mem_w16(s + SC_MISSION, mem_r8(s + 0x3BD));
        if (mem_r32(s + 0x96C) & 0x10u) mem_w16(s + SC_MISSION, 0x3B);
    } else if (st == 0 || st == 2) {
        if (mem_r32(s + 0x96C) & 0x10u) mem_w16(s + SC_MISSION, 0x3B);
        return 0x4000000u;
    } else if (st == 3) {
        mem_w16(s + SC_MISSION, 0x3B);
    }
    o2_shop_reset();
    o2_sequence_setup(FRAME_AT(f, 16));
    return 0x4000000u;
}

/* 800F6848 */
u32 o2_phase1(void)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 s = sc();
    const u32 o = O();
    mem_w32(o + 8, mem_r32(o + 4 * mem_r32(s + 4)));
    gpu_clear_otag_r(mem_r32(O() + 8), 16);
    {
        const u32 o2 = O(), s2 = sc();
        const u32 ot = mem_r32(o2 + 8), top = mem_r32(s2 + 8);
        mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (mem_r32(top) & 0x00FFFFFFu));
        mem_w32(top, (mem_r32(top) & 0xFF000000u) | ((ot + 60) & 0x00FFFFFFu));
        mem_w32(o2 + 0x274, mem_r32(o2 + 4 * mem_r32(s2 + 4) + 0x278));
    }
    const u32 v = mem_r32(sc() + 0x96C);
    if (v & 1u) return 0x4000000u;
    if (v & 8u) return 0x4000000u;
    if (mem_r8(sc() + 0x95F) == 1) return 0x4000000u;
    const s32 st = mem_r16s(sc() + 0x954);
    if (st != 1 && st != 3) return 0x4000000u;
    if (mem_r8(sc() + 0x957) == 1) return 0x4000000u;
    return o2_sequence_phase();
}

/* 800FBC48 */
u32 o2_phase2(void)
{
    
    GUEST_FRAME(f, 0x20);
    mem_w8(O() + 0x7C, 0);
    mem_w8(O() + 0x7D, 0);
    mem_w32(O() + 0x274, mem_r32(O() + 4 * mem_r32(sc() + 4) + 0x278));
    o2_set_scripts(ld_relocate_dir(0x8010ED18u), 2);
    o2_group_set(2, 0);
    mem_w32(FRAME_AT(f, 0x10), 0);
    o2_fade_set(1, 1, 0, 120);
    if (mem_r8(sc() + 0x957) == 1) {
        o2_group_set(2, 64);
        const u32 s = sc();
        mem_w32(O() + 0x50, 120);
        const u32 at = s + 4 * ((u32)(mem_r16s(s + SC_MISSION))) + 0xF3C;
        mem_w32(at, mem_r32(at) + ((u32)(mem_r16s(s + 0x958))));
        mem_w32(s + 0x1034, mem_r32(s + 0x1034) + ((u32)(mem_r16s(s + 0x958))));
    }
    if (mem_r32(sc() + 0x96C) & 1u) {
        o2_group_set(2, 128);
        mem_w32(O() + 0x50, 120);
    }
    return 0x4000000u;
}

u32 o2_phase3(void)
{ return o2_result_screen(); }

/* 800FBF70 */
u32 o2_phase4(void)
{
    
    GUEST_FRAME(f, 0x28);
    mem_w32(O() + 0x274, mem_r32(O() + 4 * mem_r32(sc() + 4) + 0x278));
    mem_w8(sc() + 0x957, 0);
    const u32 v = mem_r32(sc() + 0x96C);
    mem_w32(sc() + 0x96C, v & ~1u);
    if (mem_r16(O() + 0x1C6)) {
        mem_w16(O() + 0x88, 0);
        mem_w16(O() + 0x8A, 0);
        return 0x4000000u;
    }
    if (v & 8u) return 0x4000000u;
    if (mem_r8(sc() + 0x95F) == 1) return 0x4000000u;
    if (mem_r8(sc() + 0x95E)) return 0x4000000u;
    if (mem_r16s(sc() + SC_MISSION) == 59) return 0x4000000u;
    const u32 r = o2_front_loader_call(mem_r32(0x80111730u + 4 * mem_r8(O() + 0x7D)));
    const u32 ot = mem_r32(O() + 4 * mem_r32(sc() + 4));
    mem_w32(O() + 8, ot);
    gpu_clear_otag_r(ot, 16);
    {
        const u32 o = O(), s = sc();
        const u32 t = mem_r32(o + 8), top = mem_r32(s + 8);
        mem_w32(t, (mem_r32(t) & 0xFF000000u) | (mem_r32(top) & 0x00FFFFFFu));
        mem_w32(top, (mem_r32(top) & 0xFF000000u) | ((t + 60) & 0x00FFFFFFu));
        const u32 p = o2_load_bar(mem_r32(o + 0x274));
        mem_w32(O() + 0x274, p);
        mem_w32(O() + 0x274, o2_screens_frame(p));
    }
    if (!r) return 0;
    if (r == 1) {
        mem_w8(O() + 0x7D, mem_r8(O() + 0x7D) + 1);
        return 0;
    }
    if (r == 2) {
        mem_w16(O() + 0x88, 0);
        mem_w16(O() + 0x8A, 0);
        mem_w16(O() + 0x1C6, 1);
        return 0x4000000u;
    }
    return 0;
}

/* 800FD634 */
u32 o2_phase5(void)
{
    
    mem_w8(O() + 0x7C, 0);
    mem_w8(O() + 0x7D, 0);
    const u32 v = mem_r32(sc() + 0x96C);
    if (v & 0x20u) mem_w16(sc() + SC_MISSION, 59);
    else if (v & 8u) mem_w16(O() + 0x1C6, 3);
    return 0x4000000u;
}

/* 800FD698 */
u32 o2_phase6(void)
{
    
    GUEST_FRAME(f, 0x18);
    if (mem_r16(O() + 0x1C6) && !(mem_r32(sc() + 0x96C) & 8u)) return 0x4000000u;
    const u32 r = o2_front_loader_call(mem_r32(0x80111710u + 4 * mem_r8(O() + 0x7D)));
    if (!r) return 0;
    if (r == 1) {
        mem_w8(O() + 0x7D, mem_r8(O() + 0x7D) + 1);
        return 0;
    }
    if (r == 2) {
        mem_w16(O() + 0x88, 0);
        mem_w16(O() + 0x8A, 0);
        mem_w16(O() + 0x1C6, 1);
        return 0x4000000u;
    }
    return 2;
}

/* 800CD7C0 */
u32 o2_p7_buffer(void)
{
    
    mem_w32(O() + 0x274, mem_r32(O() + 4 * mem_r32(sc() + 4) + 0x278));
    return 1;
}

/* 800CD7F0 */
u32 o2_p7_setup(void)
{
    
    GUEST_FRAME(f, 0x20);
    {
        const u32 o = O();
        const u32 b = mem_r32(o + 4 * mem_r32(sc() + 4) + 0x278);
        mem_w32(o + 0x4C, 0);
        mem_w32(o + 0x270, 0);
        mem_w32(o + 0x274, b);
    }
    mem_w32(mem_r32(G_WORLD) + 0x250, mem_alloc(0x100));
    for (u32 i = 0; i < 64; ++i) {
        const u32 b = mem_alloc(0x1C);
        mem_w32(mem_r32(mem_r32(G_WORLD) + 0x250) + 4 * i, b);
    }
    const s32 mission = mem_r16s(sc() + SC_MISSION);
    mem_w32(sc() + 0x964, mem_r32(sc() + 0x964) | 1u);
    o2_unlock_by_mission(mission);
    mem_w32(O() + 0x94, 0);
    mem_w16(mem_r32(K_HANGAR) + 0x6E, 0);
    set_geom_offset(160, 240);
    set_geom_screen(250);
    {
        const u32 o = O();
        mem_w16(o + 0x30, 0);
        mem_w16(o + 0x32, 0);
        mem_w32(o + 0x144, 0);
        mem_w32(o + 0x148, 1);
    }
    for (u32 k = 0; k < 5; ++k) mem_w32(O() + 0x130 + 4 * k, sound_play(93 + k));
    for (u32 k = 0; k < 5; ++k) voice_level(mem_r32(O() + 0x130 + 4 * k), 0, 1);
    mem_w8(O() + 0x7D, 0);
    const u32 s = sc();
    if (mem_r8(s + 0x95F) == 1) {
        mem_w8(O() + 0x7C, 4);
        mem_w8(O() + 0x7D, 2);
    } else if (mem_r32(s + 0x96C) & 8u) {
        mem_w8(O() + 0x7C, 1);
        mem_w8(O() + 0x7D, 0);
    } else {
        const s32 st = mem_r16s(s + 0x954);
        mem_w8(O() + 0x7C, (st && st != 3) ? 1u : 0u);
    }
    {
        const u32 o = O();
        mem_w8(o + 0x7E, 4);
        mem_w8(o + 0x7F, 0);
        mem_w8(o + 0x1B0, 0);
        mem_w32(o + 0x11C, 0);
        mem_w16(o + 0x34, 2);
        mem_w8(o + 0x1B1, 0);
        mem_w8(O() + 0x1B2, 0);
    }
    mem_w32(sc() + 0x103C, 12);
    o2_text_font(1);
    o2_text_semi(-1);
    o2_text_fold(1, 1, 1);
    o2_text_frame_mode(1);
    mem_w32(O() + 0x50, 0);
    const u32 s2 = sc();
    if (!(mem_r32(s2 + 0x96C) & 8u)) {
        const s32 st = mem_r16s(s2 + 0x954);
        if (!st || st == 3) return 1;
    }
    return 2;
}

/* 800CDCD4 */
u32 o2_phase7(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 fn = mem_r32(0x8010982Cu + 4 * ((u32)(mem_r16s(O() + 0x8A))));
    u32 r;
    switch (fn) {
    case 0x800CD7C0u: r = o2_p7_buffer(); break;
    case 0x800CD7F0u: r = o2_p7_setup(); break;
    case 0x800CDAF4u: r = o2_hangar_backdrop_fade(); break;
    case 0x800CDBF0u: r = o2_hangar_mode_begin(); break;
    case 0x800CDC68u: r = o2_hangar_mode_active(); break;
    default: r = call_guest(fn, 0, 0); break;
    }
    if (r == 1) {
        mem_w16(O() + 0x8A, mem_r16(O() + 0x8A) + 1);
        return 0;
    }
    if (((s32)(r)) < 2) return 0;
    if (r == 2) mem_w16(O() + 0x1C6, 0);
    return 0x4000000u;
}

/* 800FEDEC */
void o2_unlock_by_mission(s32 mission)
{
    
    for (u32 a = 0; a < 62; ++a)
        for (u32 k = 0; k < 4; ++k)
            if (((s32)(mem_r8(0x80112228u + 4 * a + k))) == mission && !mem_r8(sc() + a + 0xD48))
                mem_w8(sc() + a + 0xD48, 1);
}

/* 800FEE68 */
void o2_unlock_by_id(s32 id)
{
    
    for (u32 a = 0; a < 62; ++a)
        for (u32 k = 0; k < 8; ++k)
            if (mem_r16s(0x80112330u + 16 * a + 2 * k) == id && !mem_r8(sc() + a + 0xD48))
                mem_w8(sc() + a + 0xD48, 1);
}

u32 run_o2_phase(u32 fn)
{
    switch (fn) {
    case 0x800F60F0u: return o2_phase0();
    case 0x800F6848u: return o2_phase1();
    case 0x800FBC48u: return o2_phase2();
    case 0x800FBD74u: return o2_phase3();
    case 0x800FBF70u: return o2_phase4();
    case 0x800FD634u: return o2_phase5();
    case 0x800FD698u: return o2_phase6();
    case 0x800CDCD4u: return o2_phase7();
    case 0x800CDF40u: return o2_phase8();
    default: unported(fn, "a phase of overlay 2"); return 0;
    }
}

u32 o2_mission_saved(u32 mission)
{ return o2_campaign_milestones(mission); }

void o2_shop_reset(void)
{ o2_mission_result_store(); }
