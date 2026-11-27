/*
 * mission.c - translated from upstream AC3-decomp engine/sim/game/mission.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_SAVED_HP (0x800BD018u)

#define K_BLIPS (0x800C67A0u)

#define K_MARKS (0x800C6A60u)

#define K_SOUND_QUEUE (0x800C6570u)

#define K_RADIO_QUEUE (0x800BD020u)

#define K_MUSIC_TABLE (0x800B2334u)

#define K_CD_STATE (0x800BCBBCu)

static u32 sflag(u32 k)
{ return G_SLOT_FLAGS + 4 * k; }

static u32 ms_base(void)
{ return mem_r32(G_MISSION); }

/* 80056148 */
s32 msn_s16(u32 pc)
{
    
    return ((s16)(mem_r8(pc) | (mem_r8(pc + 1) << 8)));
}

/* 80056164 */
u32 msn_u32(u32 pc)
{
    
    return mem_r8(pc) | (mem_r8(pc + 1) << 8) | (mem_r8(pc + 2) << 16) | (((u32)(mem_r8(pc + 3))) << 24);
}

/* 80055C4C */
u32 msn_if_less(u32 pc, s32 value)
{
    
    GUEST_FRAME(f, 32);
    const s32 v = ((s32)(msn_u32(pc)));
    pc += 4;
    const u32 end = pc + mem_r8(pc);
    const u32 p = pc + 1;
    msn_vm_exec(v < value ? p + mem_r8(p) : p + 1);
    return end;
}

/* 80055CBC */
u32 msn_if_score(u32 pc)
{
    
    GUEST_FRAME(f, 32);
    const s32 v = ((s32)(msn_u32(pc)));
    pc += 4;
    const u32 end = pc + mem_r8(pc);
    const u32 p = pc + 1;
    msn_vm_exec(mem_r32s(ms_base() + 4) < v ? p + mem_r8(p) : p + 1);
    return end;
}

u32 msn_if_counter(u32 pc, u32 addr, u32 fn, bool counter_first)
{
    
    GUEST_FRAME(f, 24);
    const u32 end = pc + mem_r8(pc + 1) + 1;
    const u32 c = mem_r8(ms_base() + addr);
    const bool take = counter_first ? c < mem_r8(pc) : mem_r8(pc) < c;
    msn_vm_exec(take ? pc + mem_r8(pc + 2) + 2 : pc + 3);
    return end;
}

/* 80055E64 */
u32 msn_if_flag47(u32 pc)
{
    
    GUEST_FRAME(f, 32);
    msn_u32(pc);
    pc += 4;
    const u32 end = pc + mem_r8(pc);
    const u32 p = pc + 1;
    msn_vm_exec(mem_r8(ms_base() + 47) == 1 ? p + 1 : p + mem_r8(p));
    return end;
}

/* 80055ED8 */
u32 msn_if_kills(u32 pc)
{
    
    GUEST_FRAME(f, 24);
    const u32 end = pc + mem_r8(pc);
    const u32 ms = ms_base();
    msn_vm_exec(mem_r8(ms + 45) >= mem_r8(ms + 46) ? pc + mem_r8(pc + 1) + 1 : pc + 2);
    return end;
}

/* 80055F3C */
u32 msn_if_scene_flag(u32 pc)
{
    
    GUEST_FRAME(f, 24);
    const u32 end = pc + mem_r8(pc + 1) + 1;
    msn_vm_exec(mem_r8(mem_r8(pc) + mem_r32(G_SCENE) + 3340) ? pc + 3 : pc + mem_r8(pc + 2) + 2);
    return end;
}

/* 80055FA4 */
u32 msn_if_random(u32 pc)
{
    
    GUEST_FRAME(f, 32);
    const u32 end = pc + mem_r8(pc);
    const u32 p = pc + 1;
    const s32 r = lib_rand();
    msn_vm_exec((r & 1) ? p + 1 : p + mem_r8(p));
    return end;
}

/* 80056004 */
u32 msn_if_hp(u32 pc)
{
    
    GUEST_FRAME(f, 24);
    const u32 end = pc + mem_r8(pc + 2) + 2;
    const bool take = mem_r16s(slot(mem_r8(pc)) + 78) < ((s32)(mem_r8(pc + 1)));
    msn_vm_exec(take ? pc + mem_r8(pc + 3) + 3 : pc + 4);
    return end;
}

u32 msn_if_equal(u32 pc, u32 value, u32 fn)
{
    
    GUEST_FRAME(f, 24);
    const u32 end = pc + mem_r8(pc + 1) + 1;
    msn_vm_exec(mem_r8(pc) == value ? pc + 3 : pc + mem_r8(pc + 2) + 2);
    return end;
}

/* 8004E0FC */
void air_show(u32 k)
{
    
    const u32 e = slot(k);
    mem_w32(e, mem_r32(e) | 0x10000u);
}

/* 8004E900 */
void ground_show(u32 k)
{
    
    const u32 e = slot(k + 32);
    if (mem_r8(mem_r32(mem_r32(G_GROUND_RECORDS) + 40 * k + 8) + 2) != 255) mem_w32(e, mem_r32(e) | 0x10000u);
}

/* 8004E124 */
void air_activate(u32 k)
{
    
    GUEST_FRAME(f, 32);
    const u32 rec = mem_r32(G_SLOT_RECORDS) + (k << 6);
    const u32 fl = sflag(k);
    const u32 e = slot(k);
    const u32 def = mem_r32(rec + 12);
    const u32 old = mem_r32(fl);
    const u32 pl = mem_r32(rec + 16);
    mem_w32(fl, old | 1u);
    if (mem_r8(def + 28) & 1u) mem_w32(fl, old | 0x101u);
    if (mem_r8(def + 28) & 2u) mem_w32(fl, mem_r32(fl) | 0x200u);
    if (mem_r8(def + 28) & 4u) mem_w32(fl, mem_r32(fl) | 0x80000u);
    if (mem_r8(pl + 7)) mem_w32(fl, mem_r32(fl) | 0x1000u);
    if (mem_r8(pl + 8)) mem_w32(fl, mem_r32(fl) | 0x2000u);
    if (mem_r8(pl + 6) & 2u) mem_w32(fl, mem_r32(fl) | 0x4000u);
    if (mem_r8(pl + 6) & 1u) mem_w32(fl, mem_r32(fl) | 0x8000u);
    if (!mem_r8(pl + 10)) mem_w32(fl, mem_r32(fl) | 0x10u);
    if (mem_r8(pl + 3) != 255) mem_w32(fl, mem_r32(fl) | 0x800000u);
    if (!mem_r8(pl + 4)) mem_w32(fl, mem_r32(fl) | 0x400u);
    if ((mem_r32(fl) & 0x1000u) && mem_r16(e + 72)) mem_w32(fl, mem_r32(fl) | 0x800u);
    blip_setup(k, pl);
    map_mark_setup(k, pl);
    const u32 kind = mem_r8(pl + 9);
    if (kind == 1) mem_w32(e, mem_r32(e) | 0x800u);
    else if (kind == 2) mem_w32(e, mem_r32(e) | 0x1000u);
    if (mem_r16s(pl + 12) == -1) {
        mem_w16(e + 74, 0);
    } else {
        const u32 v = mem_r32(e);
        mem_w16(e + 74, mem_r16(pl + 12));
        mem_w32(e, v | 0x200u);
    }
    if (mem_r16s(pl + 14) == -1) {
        mem_w16(e + 76, 0);
    } else {
        const u32 v = mem_r32(e);
        mem_w16(e + 76, mem_r16(pl + 14));
        mem_w32(e, v | 0x400u);
    }
}

/* 8004C2C8 */
void link_engage(u32 k)
{
    
    const u32 lf = mem_r32(G_LINK_FLAGS) + 4 * k;
    mem_w32(lf, mem_r32(lf) | 1u);
    const u32 l = mem_r32(G_LINKS) + 20 * k;
    mem_w32(sflag(mem_r8(l + 2)), mem_r32(sflag(mem_r8(l + 2))) | 0x200000u);
    mem_w32(sflag(mem_r8(l + 3)), mem_r32(sflag(mem_r8(l + 3))) | 0x400000u);
}

/* 80056234 */
void radio_queue(u32 kind, s32 delay)
{
    
    for (u32 k = 0; k < 4; ++k) {
        if (mem_r8(mem_r32(K_RADIO_QUEUE) + k + 20) != 255) continue;
        mem_w8(mem_r32(K_RADIO_QUEUE) + k + 20, kind);
        const u32 q = mem_r32(K_RADIO_QUEUE) + 2 * k;
        mem_w16(q + 12, ((u32)(delay)));
        mem_w16(q + 4, 0);
        return;
    }
}

/* 8002F294 */
void sound_queue_push(u32 id, u32 arg)
{
    
    const u32 n = mem_r8(0x800BCE99u);
    const u32 p = K_SOUND_QUEUE + 4 * n;
    mem_w16(p + 2, id);
    mem_w8(p, arg);
    mem_w8(0x800BCE99u, (mem_r8(0x800BCE99u) + 1) & 0x1Fu);
}

/* 8002CAD0 */
u32 cd_current(void)
{
    
    return mem_r32(mem_r32(K_CD_STATE) + 0x174);
}

/* 8005697C */
void music_play(u32 k)
{
    
    GUEST_FRAME(f, 32);
    if (k == 255) {
        cd_cancel_streams();
        return;
    }
    const u32 p = mem_r32(K_MUSIC_TABLE + 4 * k);
    if ((mem_r16(p) & 0x7FFu) == (cd_current() & 0x7FFu)) return;
    cd_cancel_streams();
    cd_request_stream(mem_r32(K_MUSIC_TABLE + 4 * k), 0, 0);
}

/*
 * Mission script command 37h ("play the mission's music") under the Load
 * Word Team English patch. LWT's ACE3.BIN redirects that one call site
 * (80055A3C, the 37h handler; 38h and the mission-flow call are untouched)
 * to its own routine at 80025178: FFh still cancels the streams, but while
 * the byte at 800BF65C is 1Eh the selector is forced to 4 before the usual
 * already-playing check. The native game follows whichever executable it
 * loaded: the redirect is used only when that call site holds LWT's jal.
 */
#define MUSIC_37H_CALL_SITE   0x80055A3Cu
#define LWT_MUSIC_37H_JAL     0x0C00945Eu   /* jal 80025178 */
#define LWT_MUSIC_STATE       0x800BF65Cu
#define LWT_MUSIC_STATE_FORCE 0x1Eu
#define LWT_MUSIC_FORCED      4u

static void music_play_command_37h(u32 k)
{
    if (mem_r32(MUSIC_37H_CALL_SITE) == LWT_MUSIC_37H_JAL && k != 255 &&
        mem_r8(LWT_MUSIC_STATE) == LWT_MUSIC_STATE_FORCE)
        k = LWT_MUSIC_FORCED;
    music_play(k);
}

/* 8005F0E4 */
void world_flag4(u32 on)
{
    
    const u32 w = mem_r32(G_WORLD);
    mem_w32(w, on ? (mem_r32(w) | 4u) : (mem_r32(w) & ~4u));
}

/* 8006EE38 */
void player_view_angles(u32 e, u32 st)
{
    
    GUEST_FRAME(f, 0x78);
    const u32 rt = FRAME_AT(f, 0x10), r2 = FRAME_AT(f, 0x30), v = FRAME_AT(f, 0x50), off = FRAME_AT(f, 0x60);
    mem_w32(off, mem_r32(0x800BCE0Cu));
    mem_w32(off + 4, mem_r32(0x800BCE10u));
    rot_matrix_yxz_t(e + 0x18, rt);
    rot_matrix_yxz(st + 0x40, r2);
    mul_matrix(rt, r2);
    for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(rt + 4 * r));
    gte_mtc2(0, mem_r32(off));
    gte_mtc2(1, mem_r32(off + 4));
    gte_op(0x486012);
    mem_w32(v, gte_mfc2(25));
    mem_w32(v + 4, gte_mfc2(26));
    mem_w32(v + 8, gte_mfc2(27));
    mem_w16(st + 0x38, ((u32)(ratan2(-mem_r32s(v + 4), mem_r32s(v + 8)))));
    mem_w16(st + 0x3A, ((u32)(ratan2(mem_r32s(v), mem_r32s(v + 8)))));
    mem_w16(st + 0x3C, 0);
}

/* 80072780 */
void player_place(u32 params)
{
    
    GUEST_FRAME(f, 0x58);
    const u32 rot = FRAME_AT(f, 0x18), v = FRAME_AT(f, 0x10), out = FRAME_AT(f, 0x38);
    const u32 e = slot(0);
    const u32 st = mem_r32(G_PLAYER);
    const u32 c88 = mem_r32(0x800BD088u), c8c = mem_r32(0x800BD08Cu), c90 = mem_r32(0x800BD090u);
    mem_w32(e, mem_r32(e) | 0x1C000u);
    for (size_t _i1 = 0; _i1 < 6; ++_i1) { const u32 o = ((const u32[]){0x30u, 0x32u, 0x34u, 0x38u, 0x3Au, 0x3Cu})[_i1]; mem_w16(st + o, 0); }
    mem_w16(st + 0x4C, 0x1000);
    for (size_t _i2 = 0; _i2 < 5; ++_i2) { const u32 o = ((const u32[]){4u, 6u, 8u, 0xAu, 0xCu})[_i2]; mem_w16(c8c + o, 0); }
    mem_w16(c8c + 0xE, 0x1000);
    for (size_t _i3 = 0; _i3 < 5; ++_i3) { const u32 o = ((const u32[]){0u, 2u, 4u, 6u, 8u})[_i3]; mem_w16(c90 + o, 0); }
    mem_w32(c90 + 0xC, 0);
    for (size_t _i4 = 0; _i4 < 4; ++_i4) { const u32 o = ((const u32[]){0u, 2u, 4u, 6u})[_i4]; mem_w16(c88 + o, 0); }
    for (u32 k = 0; k < 16; k += 4) mem_w32(e + 8 + k, mem_r32(params + k));
    mem_w32(e + 0x18, mem_r32(params + 0x10));
    mem_w32(e + 0x1C, mem_r32(params + 0x14));
    mem_w32(st + 0x48, 0x21000);
    mem_w16(v, 0);
    mem_w16(v + 2, 0);
    mem_w16(v + 4, 0x1080);
    rot_matrix_yxz(e + 0x18, rot);
    for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(rot + 4 * r));
    gte_mtc2(0, mem_r32(v));
    gte_mtc2(1, mem_r32(v + 4));
    gte_op(0x486012);
    mem_w32(out, gte_mfc2(25));
    mem_w32(out + 4, gte_mfc2(26));
    mem_w32(out + 8, gte_mfc2(27));
    for (u32 k = 0; k < 12; k += 4) mem_w32(out + k, mem_r32(out + k) << 5);
    mem_w32(e + 0x38, mem_r32(out));
    mem_w32(e + 0x3C, mem_r32(out + 4));
    mem_w32(e + 0x40, mem_r32(out + 8));
    mem_w32(mem_r32(G_PLAYER) + 0x10, 0);
    mem_w32(mem_r32(0x800BD098u) + 0x24, 0);
    player_view_angles(e, st);
}

/* 80048758 */
void mission_log_kill(u32 k)
{
    
    const u32 sc = mem_r32(G_SCENE);
    const u32 lg = sc + 952;
    const u32 e = slot(k);
    const u32 p = sc + 8 * mem_r8(sc + 962) + 1864;
    const u32 ms = ms_base();
    mem_w8(p, mem_r8(e + 72));
    if (!(mem_r32(sflag(k)) & 0x800u)) return;
    if (mem_r16(e + 72) == 45) {
        const s32 mission = mem_r16s(sc + 908);
        mem_w8(ms + 60, mem_r8(ms + 60) + 1u);
        if (mem_r8(ms + 60) < 4) return;
        if (mission != 17 && mission != 31 && mission != 38 && mission != 46 && mission != 52) return;
    }
    if (!(mem_r32(e) & 0x80u)) {
        mem_w8(p, 116);
    } else {
        const u32 t = mem_r8(p);
        if (t == 48) mem_w8(p, 114);
        else if (t == 49) mem_w8(p, 115);
        else if (t >= 49) mem_w8(p, (mem_r32(sflag(k)) & 0x400u) ? 112u : 113u);
    }
    bool friendly = false, counted_46 = false;
    if (mem_r16(sc + 908) == 33 && mem_r16(e + 72) == 27) {
        friendly = true;
    } else if (!(mem_r32(sflag(k)) & 0x100u)) {
        if (mem_r32(e) & 0x100u) {
            mem_w8(p + 1, 3);
            if (!(mem_r32(e + 80) & 0x3Fu)) mem_w8(ms + 11, mem_r8(ms + 11) + 1u);
        } else if (!(mem_r32(e + 80) & 0x3Fu)) {
            mem_w8(p + 1, 0);
            counted_46 = true;
        } else if (mem_r32(e) & 0x40u) {
            mem_w8(p + 1, 2);
        } else {
            friendly = true;
        }
    } else if (mem_r32(e + 80) & 0x3Fu) {
        friendly = true;
    } else {
        mem_w8(p + 1, 4);
        counted_46 = true;
    }
    if (friendly) {
        mem_w8(p + 1, 1);
        mem_w8(ms + 45, mem_r8(ms + 45) + 1u);
    }
    if (counted_46) mem_w8(ms + 46, mem_r8(ms + 46) + 1u);
    mem_w8(p + 6, k);
    u32 cell(s32 v) {
        const s32 c = ((v >> 12) + 0x40000) >> 11;
        return c < 0 ? 0u : c >= 256 ? 255u : ((u32)(c));
    }
    mem_w8(p + 4, cell(mem_r32s(e + 8)));
    mem_w8(p + 5, cell(mem_r32s(e + 16)));
    mem_w16(p + 2, mem_r16(lg + 2) / 30u);
    mem_w8(lg + 10, mem_r8(lg + 10) + 1u);
}

/* 80054DBC */
u32 mission_grade(void)
{
    
    const u32 ms = ms_base();
    const u32 rule = mem_r8(ms + 52);
    if (rule == 255) return 5;
    if (rule == 0) return 4;
    if (rule == 1) {
        if (mem_r8(ms + 55) >= mem_r8(ms + 11) + mem_r8(ms + 33)) {
            const u32 v = mem_r8(ms + 46) + mem_r8(ms + 45);
            if (v >= mem_r8(ms + 54)) return v < mem_r8(ms + 53) ? 2u : 1u;
        }
        return 3;
    }
    if (rule == 2) {
        const s32 t = mem_r32s(ms + 12);
        if (t >= ((s32)(mem_r16(ms + 56)))) return t < ((s32)(mem_r16(ms + 58))) ? 2u : 3u;
        return 1;
    }
    if (rule == 4) {
        const s32 s = mem_r32s(ms + 4);
        if (s >= ((s32)(mem_r16(ms + 56)))) return 1;
        return s >= ((s32)(mem_r16(ms + 58))) ? 2u : 3u;
    }
    return 4;
}

/* 80048A40 */
void mission_result(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 lg = mem_r32(G_SCENE) + 952;
    mem_w8(lg + 11, mission_grade());
    mem_w16(lg + 2, mem_r16(ms_base() + 12));
}

/* 80032F18 */
void request_exit(u32 what, u32 arg)
{
    
    const u32 x = mem_r32(G_EXIT);
    mem_w32(x + 112, what);
    mem_w32(x + 116, arg);
    const u32 w = mem_r32(G_WORLD);
    mem_w32(w, mem_r32(w) | 0x20000000u);
}

/* 80038078 */
void set_next_936(s32 mission, u32 k)
{
    
    mem_w8(mem_r32(G_SCENE) + 936, mem_r8(0x800B0E94u + ((u32)(2 * mission)) + k));
}

/* 80038054 */
void set_next_4152(s32 mission, u32 k)
{
    
    mem_w32(mem_r32(G_SCENE) + 4152, mem_r8(0x800B0DA0u + ((u32)(4 * mission)) + k));
}

/* 8002E834 */
void fade_reset(u32 a)
{
    
    mem_w32(a + 4, 0);
    mem_w32(a, 0x100000);
    mem_w16(a + 8, 0);
    mem_w16(a + 10, 0);
}

/* 8002E5B4 */
void voice_clear(u32 v)
{
    
    if (v == 255) return;
    const u32 p = G_VOICES + 20 * v;
    mem_w16(p, 255);
    mem_w8(p + 2, 0);
    mem_w8(p + 16, 0x80);
    mem_w8(p + 17, 0x80);
    mem_w16(p + 18, 0);
    mem_w8(p + 3, 0);
}

/* 8003048C */
void sound_reset(void)
{
    
    GUEST_FRAME(f, 24);
    engine_voices_stop();
    alert_channels_stop();
    {
        
        GUEST_FRAME(g3, 24);
        for (u32 v = 0; v < 24; ++v) voice_clear(v);
        spu_set_key(0, 0xFFFFFF);
    }
    snd_delayed_reset();
    sound_queue_reset();
}

/* 8007786C */
void view_mark(u32 cam)
{
    
    mem_w32(cam, mem_r32(cam) | 0x400u);
}

/* 800793C4 */
void view_set(u32 cam, u32 mode, u32 subject)
{
    
    GUEST_FRAME(f, 40);
    u32 follow = 0xFFFFFFFFu;
    view_mark(cam);
    if (mode & 0x401u) follow = mem_r32(subject) & 0x3Fu;
    if (mode & 0xDFFu) {
        const u32 c = mem_r32(cam) & 0xFFFFFFC0u;
        mem_w32(cam, c);
        mem_w32(cam, c | 0x100u | (mem_r32(subject) & 0x3Fu));
        const u32 s = mem_r32(subject);
        mem_w32(cam + 52, subject + 8);
        mem_w32(cam + 56, 0);
        mem_w32(cam + 60, 0);
        mem_w32(cam + 64, 0);
        mem_w16(cam + 72, 0);
        mem_w16(cam + 74, 0);
        mem_w16(cam + 76, 0);
        mem_w32(cam + 200, s & 0x3Fu);
        mem_w32(cam + 196, follow);
        mem_w32(cam + 200, mem_r32(subject) & 0x3Fu);
    } else {
        const u32 c = mem_r32(cam);
        mem_w32(cam + 196, 0xFFFFFFFFu);
        mem_w32(cam, c & 0xFFFFFEFFu);
    }
    mem_w32(cam + 80, mode);
    mem_w32(cam + 208, 0);
    mem_w32(cam + 204, 0);
    mem_w16(cam + 212, 0);
    mem_w16(cam + 214, 0);
    mem_w16(cam + 216, 0);
    mem_w32(cam + 220, 0);
    mem_w32(cam + 224, 0);
    mem_w32(cam + 228, 0);
}

/* 80035740 */
void view_flag(u32 a)
{
    
    const u32 w = mem_r32(G_WORLD);
    if (!a || mem_r8(mem_r32(G_SCENE) + 926) || (mem_r32(mem_r32(w + 40) + 80) & 0x800u)) mem_w32(w, mem_r32(w) | 1u);
    else mem_w32(w, mem_r32(w) & 0xFFFFFFFEu);
}

/* 80079924 */
void view_player(void)
{
    
    GUEST_FRAME(f, 24);
    view_set(mem_r32(mem_r32(G_WORLD) + 40), 0x2000, mem_r32(mem_r32(G_SLOTS)));
    view_flag(0);
}

/* 800797FC */
void kill_camera(u32 who)
{
    
    GUEST_FRAME(f, 24);
    if (!(mem_r32(mem_r32(G_PLAYER)) & 1u) || ((s32)(who)) < 0) return;
    if (!mem_r8(mem_r32(G_SCENE) + 925)) return;
    const u32 k = who & 0x3Fu;
    if (!(mem_r32(slot(k)) & 0x4000u)) return;
    const u32 cam = mem_r32(mem_r32(G_WORLD) + 40);
    mem_w32(cam + 192, k);
    view_set(cam, 2048, mem_r32(mem_r32(G_SLOTS)));
    view_flag(0);
}

/* 80037E50 */
void mission_end(void)
{
    
    GUEST_FRAME(f, 40);
    const u32 ms = ms_base();
    mem_w8(ms + 63, mem_r8(ms + 63) + 1u);
    const u32 fl = mem_r8(ms + 42);
    if (fl & 1u) {
        mem_w8(ms + 42, fl & 0xFEu);
        request_exit(128, 0);
        return;
    }
    if (mem_r8(ms + 42) & 2u) {
        mem_w8(ms + 42, fl & 0xFDu);
        request_exit(0x100000, 0);
        return;
    }
    if (mem_r8(ms + 42) & 4u) {
        mem_w8(ms + 42, fl & 0xFBu);
        view_player();
        request_exit(0x200000, 0);
        return;
    }
    const u32 how = mem_r8(ms + 41);
    const u32 sc = mem_r32(G_SCENE);
    if (!how) {
        const u32 v = mem_r8(ms + 35);
        mem_w8(ms + 61, v);
        request_exit(2, v);
        return;
    }
    switch (how) {
    case 1: {
        const u32 v = mem_r8(ms + 36);
        set_next_4152(mem_r16s(sc + 908), v);
        request_exit(16, v);
        return;
    }
    case 2: {
        const u32 v = mem_r8(ms + 38);
        set_next_936(mem_r16s(sc + 908), v);
        request_exit(0x4000, v);
        return;
    }
    case 3:
        request_exit(1024, mem_r8(ms + 37));
        return;
    case 4:
        mem_w32(sc + 928, 3);
        set_next_936(mem_r16s(sc + 908), mem_r8(ms + 38));
        mission_result();
        sound_reset();
        request_exit(0x1000000, 0);
        return;
    case 5:
        mission_result();
        mem_w16(sc + 908, mem_r8(sc + 957));
        sound_reset();
        if (mem_r8(ms + 41) == 5 && mem_r16(sc + 908) == 54) {
            mem_w8(sc + 937, 5);
            mem_w16(sc + 910, 25);
            mem_w8(sc + 938, 1);
            mem_w8(sc + 939, 1);
        }
        request_exit(0x2000000, 0);
        return;
    case 9:
        mission_result();
        sound_reset();
        request_exit(0x800000, 0);
        return;
    default:
        unported(0x80037E50u, "mission_end with an unknown ending");
        return;
    }
}

/* 80054EBC */
u32 msn_vm_exec(u32 pc)
{
    
    GUEST_FRAME(f, 80);
    
    const u32 sc = mem_r32(G_SCENE);
    u32 ms(void) { return ms_base(); }
    void setb(u32 off) { mem_w8(ms() + off, mem_r8(pc)); ++pc; }
    void sf_or(u32 k, u32 bit) { mem_w32(sflag(k), mem_r32(sflag(k)) | bit); }
    void sf_clr(u32 k, u32 bit) { mem_w32(sflag(k), mem_r32(sflag(k)) & ~bit); }
    for (u32 op = mem_r8(pc); op; op = mem_r8(pc)) {
        
        ++pc;
        switch (op) {
        case 0x01: {
            mem_w8(ms() + 41, mem_r8(pc));
            const u32 mode = mem_r32(mem_r32(G_WORLD) + 4);
            ++pc;
            if (mode == 4) {
                request_exit(8, mem_r8(ms() + 39));
                mem_w32(sc, mem_r32(sc) | 0x10000000u);
                if (mem_r8(ms() + 41)) cd_cancel_streams();
            } else if (mode == 0) {
                mission_end();
                const u32 w = mem_r32(G_WORLD);
                mem_w32(w, mem_r32(w) & 0xDFFFFFFFu);
            }
            break;
        }
        case 0x02: setb(36); break;
        case 0x03: setb(35); break;
        case 0x04: setb(37); break;
        case 0x05: setb(38); break;
        case 0x06: {
            static const u8 kMap[8] = {0, 1, 2, 8, 4, 16, 32, 64};
            const u32 v = mem_r8(pc);
            if (v < 8) mem_w8(ms() + 39, kMap[v]);
            ++pc;
            break;
        }
        case 0x07:
            mem_w8(ms() + 42, mem_r8(ms() + 42) | 4u);
            mem_w8(ms() + 41, 9);
            break;
        case 0x08:
            mem_w8(ms() + 41, 9);
            mem_w8(sc + 957, mem_r8(pc));
            ++pc;
            break;
        case 0x09: mem_w8(ms() + 42, mem_r8(ms() + 42) | 1u); break;
        case 0x0A:
            mem_w8(sc + 2390, mem_r8(pc));
            ++pc;
            break;
        case 0x0B: pc = msn_if_less(pc, mem_r32s(ms() + 16)); break;
        case 0x0C: pc = msn_if_score(pc); break;
        case 0x0D: pc = msn_if_counter(pc, 34, 0x80055D2Cu, true); break;
        case 0x0E: pc = msn_if_counter(pc, 33, 0x80055D94u, false); break;
        case 0x0F: pc = msn_if_counter(pc, 32, 0x80055DFCu, true); break;
        case 0x10: pc = msn_if_flag47(pc); break;
        case 0x11: pc = msn_if_kills(pc); break;
        case 0x12: pc = msn_if_scene_flag(pc); break;
        case 0x13: pc = msn_if_random(pc); break;
        case 0x14: pc = msn_if_hp(pc); break;
        case 0x15: {
            const u32 k = mem_r8(pc);
            ++pc;
            if (k >= 32) {
                ground_show(k - 32);
                ground_activate(k - 32);
            } else {
                air_show(k);
                air_activate(k);
            }
            break;
        }
        case 0x16: {
            const u32 k = mem_r8(pc);
            ++pc;
            const u32 e = slot(k);
            mem_w32(e, mem_r32(e) & ~0x4000u);
            if (k < 32) mem_w32(slot(k), mem_r32(slot(k)) & 0xFFFEFFFFu);
            break;
        }
        case 0x17:
        case 0x19: ++pc; break;
        case 0x18: {
            const u32 k = mem_r8(pc);
            ++pc;
            const u32 e = slot(k);
            const s32 v = msn_s16(pc);
            if (v == -1) {
                const u32 p = k >= 32 ? mem_r32(mem_r32(G_GROUND_RECORDS) + 40 * k - 1268)
                                      : mem_r32((k << 6) + mem_r32(G_SLOT_RECORDS) + 16);
                mem_w16(e + 78, mem_r16(p));
            } else if (v == -2) {
                mem_w16(e + 78, mem_r16(K_SAVED_HP));
            } else if (v == -3) {
                mem_w16(K_SAVED_HP, mem_r16(e + 78));
            } else {
                mem_w16(e + 78, ((u32)(v)));
            }
            pc += 2;
            break;
        }
        case 0x1A: {
            const u32 k = mem_r8(pc);
            ++pc;
            sf_or(k, 0x20000u);
            break;
        }
        case 0x1B: {
            const u32 k = mem_r8(pc);
            ++pc;
            if (mem_r8(pc) == 1) {
                const u32 e = slot(k);
                sf_or(k, 0x100u);
                mem_w32(e, mem_r32(e) & 0xFFFFFE3Fu);
                mem_w32(e, mem_r32(e) | 0x80u);
                mem_w8(mem_r32(K_BLIPS + 4 * k) + 5, 1);
                mem_w8(K_MARKS + 12 * k + 2, 1);
                sf_clr(k, 0x200u);
            } else if (mem_r8(pc) == 0) {
                sf_clr(k, 0x100u);
                mem_w8(mem_r32(K_BLIPS + 4 * k) + 5, 0);
                mem_w8(K_MARKS + 12 * k + 2, 0);
            }
            ++pc;
            break;
        }
        case 0x1C: {
            const u32 k = mem_r8(pc);
            ++pc;
            if (mem_r8(pc) == 1) {
                const u32 e = slot(k);
                sf_or(k, 0x200u);
                mem_w32(e, mem_r32(e) & 0xFFFFFE3Fu);
                mem_w32(e, mem_r32(e) | 0x40u);
                mem_w8(mem_r32(K_BLIPS + 4 * k) + 5, 3);
                mem_w8(K_MARKS + 12 * k + 2, 2);
                sf_clr(k, 0x100u);
                if (k == mem_r8(G_CURRENT_TARGET)) mem_w8(G_CURRENT_TARGET, pair_drop_target(0));
            } else if (mem_r8(pc) == 0) {
                sf_clr(k, 0x200u);
                mem_w8(mem_r32(K_BLIPS + 4 * k) + 5, 0);
                mem_w8(K_MARKS + 12 * k + 2, 0);
            }
            ++pc;
            break;
        }
        case 0x1D: {
            const u32 k = mem_r8(pc);
            const u32 v = mem_r8(pc + 1);
            if (v & 2u) sf_or(k, 0x4000u);
            else sf_clr(k, 0x4000u);
            if (v & 1u) sf_or(k, 0x8000u);
            else mem_w32(sflag(k), mem_r32(sflag(k)) & 0xFFFF7FFFu);
            pc += 2;
            if (mem_r8(G_CURRENT_TARGET) == k) {
                mem_w8(G_CURRENT_TARGET, 255);
                pair_drop_target(0);
                pair_add(0, 255);
            }
            break;
        }
        case 0x1E: pc += 2; break;
        case 0x1F: {
            const u32 k = mem_r8(pc);
            const u32 v = mem_r8(pc + 1);
            pc += 2;
            mem_w8(184 * k + mem_r32(G_AI_INFO) + 28, 255);
            mem_w32((k << 6) + mem_r32(G_SLOT_RECORDS) + 36, v - 1);
            break;
        }
        case 0x20: {
            const u32 k = mem_r8(pc), r = mem_r8(pc + 1);
            pc += 2;
            mem_w32(40 * k + mem_r32(G_GROUND_RECORDS) + 20, mem_r32(0x800BCF30u) + 48 * r);
            break;
        }
        case 0x21: {
            const u32 k = mem_r8(pc);
            ++pc;
            const u32 v = mem_r8(pc);
            const u32 at = (k << 6) + mem_r32(G_SLOT_RECORDS) + 20;
            if (v == 1) mem_w32(at, 0x800B20D4u);
            else if (v == 2) mem_w32(at, 0x800B20FCu);
            else mem_w32(at, mem_r32(0x800BCF24u) + 40 * mem_r8(44 * k + mem_r32(0x800BCF00u) + 3));
            ++pc;
            break;
        }
        case 0x22:
        case 0x23: {
            const u32 k = mem_r8(pc);
            ++pc;
            const u32 bit = op == 0x22 ? 0x1000u : 0x2000u;
            if (mem_r8(pc) == 1) sf_or(k, bit);
            else sf_clr(k, bit);
            ++pc;
            break;
        }
        case 0x24: {
            const u32 k = mem_r8(pc);
            const u32 v = mem_r8(pc + 1);
            pc += 2;
            if (v == 1) link_engage(k);
            else link_release(k);
            break;
        }
        case 0x25: {
            const u32 k = mem_r8(pc);
            u32 p = pc + 1;
            const u32 buf = FRAME_AT(f, 0x10);
            mem_w32(buf, msn_u32(p) << 12);
            p += 4;
            mem_w32(buf + 4, msn_u32(p) << 12);
            p += 4;
            mem_w32(buf + 8, msn_u32(p) << 12);
            p += 4;
            mem_w16(buf + 0x10, ((u32)(msn_s16(p))));
            p += 2;
            mem_w16(buf + 0x12, ((u32)(msn_s16(p))));
            p += 2;
            mem_w16(buf + 0x14, ((u32)(msn_s16(p))));
            pc = p + 2;
            if (k) {
                const u32 e = slot(k);
                for (u32 o = 0; o < 24; o += 4) mem_w32(e + 8 + o, mem_r32(buf + o));
            } else {
                player_place(buf);
            }
            break;
        }
        case 0x29: {
            const u32 kind = mem_r8(pc);
            const s32 delay = msn_s16(pc + 1);
            pc += 3;
            radio_queue(kind, delay);
            break;
        }
        case 0x2A: {
            const u32 a = mem_r8(pc), b = mem_r8(pc + 1);
            pc += 2;
            sound_queue_push(a, b);
            break;
        }
        case 0x2B: {
            const u32 n = mem_r8(pc);
            ++pc;
            for (u32 k = 0; k < n; ++k) {
                const u32 a = mem_r8(pc), b = mem_r8(pc + 1);
                pc += 2;
                sound_queue_push(a, b);
            }
            break;
        }
        case 0x2D: setb(30); break;
        case 0x2E: mem_w8(ms() + 32, 0); break;
        case 0x2F: setb(31); break;
        case 0x30: mem_w8(ms() + 33, 0); break;
        case 0x31: mem_w8(ms() + 34, mem_r8(ms() + 34) + 1u); break;
        case 0x32: mem_w8(ms() + 34, 0); break;
        case 0x33: message_show(mem_r8(ms() + 43)); break;
        case 0x34: setb(43); break;
        case 0x35: mem_w8(ms() + 32, mem_r8(ms() + 32) * 2u); break;
        case 0x36: setb(44); break;
        case 0x37: music_play_command_37h(mem_r8(ms() + 44)); break;
        case 0x38:
            music_play(mem_r8(pc));
            ++pc;
            break;
        case 0x39: setb(28); break;
        case 0x3A: {
            const s32 v = msn_s16(pc);
            pc += 2;
            mem_w32(ms() + 20, ((u32)(v)));
            break;
        }
        case 0x3B: world_flag4(1); break;
        case 0x3C: pc = msn_if_less(pc, mem_r32s(ms() + 12)); break;
        case 0x3D: pc = msn_if_equal(pc, mem_r8(mem_r32(G_WORLD) + 8), 0x80056080u); break;
        case 0x3E: pc = msn_if_equal(pc, mem_r8(sc + 916), 0x800560E4u); break;
        case 0x46:
            mem_w8(ms() + 42, mem_r8(ms() + 42) | 2u);
            setb(62);
            break;
        case 0x47:
            ++pc;
            mem_w8(ms() + 42, mem_r8(ms() + 42) | 4u);
            break;
        case 0x48: {
            mem_w8(ms() + 49, mem_r8(pc));
            const s32 v = msn_s16(pc + 1);
            pc += 3;
            mem_w16(ms() + 50, ((u32)(v)));
            break;
        }
        case 0x49:
            mem_w8(ms() + 48, 1);
            mem_w16(ms() + 26, 0);
            break;
        case 0x4A:
            for (u32 k = 0; k < 4; ++k) mem_w8(ms() + 52 + k, mem_r8(pc + k));
            pc += 4;
            break;
        case 0x4B: {
            const s32 v = msn_s16(pc);
            pc += 2;
            mem_w32(ms() + 4, mem_r32(ms() + 4) + ((u32)(v)));
            break;
        }
        case 0x4C: {
            mem_w8(ms() + 52, mem_r8(pc));
            const s32 a = msn_s16(pc + 1);
            mem_w16(ms() + 56, ((u32)(a)));
            const s32 b = msn_s16(pc + 3);
            pc += 5;
            mem_w16(ms() + 58, ((u32)(b)));
            break;
        }
        default: break;
        }
    }
    
    return pc;
}

/* 8002939C */
u32 hud_alert_take(u32 priority)
{
    
    u32 a = mem_r32(0x800BCBA4u);
    u32 pri = a + 1;
    for (u32 k = 0; k < 6; ++k, pri += 4, a += 4) {
        if (!mem_r8(a) || !(((s32)(priority)) < ((s32)(mem_r8(pri))))) {
            mem_w8(pri, priority);
            return a;
        }
    }
    return 0;
}

/* 80029588 */
void hud_alert_damage(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 p = hud_alert_take(16);
    if (!p) return;
    mem_w8(p, 10);
    mem_w8(p + 2, ((u32)((lib_rand() & 0x3F) + 168)));
}

/* 8006CB44 */
void rumble_add(u32 kind)
{
    
    const u32 w = mem_r32(G_WORLD);
    if (!(mem_r32(mem_r32(w + 40) + 80) & 3u)) return;
    const u32 k = mem_r32(mem_r32(G_SCENE) + 40) & 7u;
    void add(u32 v) {
        mem_w16(w + 652, mem_r16(w + 652) + mem_r16(v));
        mem_w16(w + 654, mem_r16(w + 654) + mem_r16(v + 2));
        mem_w16(w + 656, mem_r16(w + 656) + mem_r16(v));
        mem_w16(w + 658, mem_r16(w + 658) + mem_r16(v + 2));
    }
    if (kind == 1) add(0x800B2CBCu + 4 * k);
    add((kind ? 0x800B2CFCu : 0x800B2CDCu) + 4 * k);
    for (u32 o = 652; o <= 658; o += 2)
        if (mem_r16s(w + o) >= 7) mem_w16(w + o, 6);
}

/* 80076FA4 */
void zone_penalty(void)
{
    
    GUEST_FRAME(f, 24);
    if (mem_r32(mem_r32(G_PLAYER)) & 0x7000u) return;
    const u32 p = slot(0);
    mem_w16(p + 78, mem_r16(p + 78) - 1u);
    hud_alert_damage();
    rumble_add(2);
}

/* 8008FC9C */
u32 fade_overlay(u32 ot, u32 packet, s32 level)
{
    
    GUEST_FRAME(f, 48);
    if (level < 0) return packet;
    if (level >= 0x1001) level = 0x1000;
    gte_ctc2(21, 0);
    gte_ctc2(22, 0);
    gte_ctc2(23, 0);
    gte_mtc2(6, 0x62FFFFFFu);
    s32 ir0;
    if (level < 0x800) ir0 = 0x1000 - (rsin(level >> 1) >> 1);
    else ir0 = rsin(level >> 1) >> 1;
    gte_mtc2(8, ((u32)(ir0)));
    const u32 semi = mem_r32(mem_r32(G_SCENE) + 4) == 0 ? 0x100u : 0u;
    gte_op(0x780010);
    const u32 s2 = packet + 0xC;
    u32 s0 = packet + 0x1C;
    mem_w32(packet, (s2 & 0xFFFFFFu) | 0x2000000u);
    mem_w32(packet + 0xC, (s0 & 0xFFFFFFu) | 0x3000000u);
    mem_w32(packet + 4, 0xE6000001u);
    mem_w32(packet + 8, 0xE1000340u);
    mem_w32(s2 + 8, 0);
    mem_w32(s2 + 0xC, 0xF00140u);
    if (level < 0x1000) mem_w32(s2 + 4, gte_mfc2(22));
    else mem_w32(s2 + 4, 0x60000000u);
    u32 t0 = s0;
    if (level & 0xFFF) {
        gte_mtc2(8, ((u32)(0x1000 - rsin(level >> 1))));
        gte_mtc2(6, 0x2E7C7F7Du);
        t0 = s0 + 0xA0;
        gte_op(0x780010);
        const u32 tp = semi >> 4;
        for (u32 k = 0; k < 4; ++k, s0 += 0x28) {
            const u32 v1 = s0 + 0x1A;
            mem_w32(s0, (((s0 & 0xFFFFFFu) + 0x28) & 0xFFFFFFu) | 0x9000000u);
            mem_w16(v1 - 4, (k & 2u) | 0x120u | tp);
            if (k & 2u) {
                mem_w16(v1 - 2, 0xA0);
                mem_w16(v1 - 0x12, 0xA0);
                mem_w16(v1 + 6, 0x140);
                mem_w16(v1 - 0xA, 0x140);
            } else {
                mem_w16(v1 - 2, 0);
                mem_w16(v1 - 0x12, 0);
                mem_w16(v1 + 6, 0xA0);
                mem_w16(v1 - 0xA, 0xA0);
            }
            if (k & 1u) {
                mem_w16(v1 - 8, 0x78);
                mem_w16(v1 - 0x10, 0x78);
                mem_w16(v1 + 8, 0xF0);
                mem_w16(v1, 0xF0);
            } else {
                mem_w16(v1 - 8, 0);
                mem_w16(v1 - 0x10, 0);
                mem_w16(v1 + 8, 0x78);
                mem_w16(v1, 0x78);
            }
        }
        const u32 rgb = gte_mfc2(22);
        const u32 q = s2 + 0x10;
        mem_w32(q + 0x7C, rgb);
        mem_w32(q + 0x54, rgb);
        mem_w32(q + 0x2C, rgb);
        mem_w32(q + 4, rgb);
        static const u16 kUv[16][2] = {
            {0x0C, 0x203}, {0x14, 0x3A1}, {0x1C, 0x7905}, {0x24, 0x79A1}, {0x34, 0x7705}, {0x3C, 0x77A1},
            {0x44, 0xEE03}, {0x4C, 0xEDA1}, {0x5C, 0x31F}, {0x64, 0x2BD}, {0x6C, 0x791F}, {0x74, 0x79BB},
            {0x84, 0x771F}, {0x8C, 0x77BB}, {0x94, 0xED1F}, {0x9C, 0xEEBD},
        };
        for (size_t k_ = 0; k_ < AC3_COUNT(kUv); ++k_) { const __auto_type o = kUv[k_][0]; const __auto_type v = kUv[k_][1]; mem_w16(q + o, v); }
    }
    mem_w32(t0, ((t0 + 0xC) & 0xFFFFFFu) | 0x2000000u);
    mem_w32(t0 + 4, 0xE6000000u);
    mem_w32(t0 + 8, 0xE1000220u);
    mem_w32(t0, (mem_r32(t0) & 0xFF000000u) | (mem_r32(ot) & 0xFFFFFFu));
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (packet & 0xFFFFFFu));
    return t0 + 0xC;
}
