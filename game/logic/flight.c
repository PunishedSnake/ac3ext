/*
 * flight.c - translated from upstream AC3-decomp engine/sim/game/flight.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "logic/settings.h"

#define K_CTL_STICK (0x800BD088u)

#define K_CTL (0x800BD08Cu)

#define K_CTL_SURF (0x800BD090u)

static s32 q12(s32 x)
{ return x / 4096; }

static s32 absv(s32 v)
{ return v < 0 ? wrap_neg(v) : v; }

static s32 clampv(s32 v, s32 lo, s32 hi)
{ return v < lo ? lo : hi < v ? hi : v; }

void stick_ease(u32 stick, s32 decay, s32 t_pitch, s32 t_yaw, s32 t_roll, s32 t_thr)
{
    void ease(u32 at, s32 target, s32 div) {
        const s32 v = mem_r16s(at);
        if (absv(target) < absv(v)) mem_w16(at, ((u32)((v * 128) / div)));
    }
    ease(stick, t_pitch, decay);
    ease(stick + 2, t_yaw, decay);
    ease(stick + 4, t_roll, decay);
    ease(stick + 6, t_thr, 140);
}

void surfaces_chase(u32 surf, s32 a, s32 b, s32 c, s32 thr)
{
    s32 step(u32 at, s32 target) {
        const s32 v = mem_r16s(at);
        return wrap_add((wrap_sub(v, target) < 0 ? wrap_sub(target, v) : wrap_sub(v, target)) >> 2, 2);
    }
    const s32 sa = step(surf, a), sb = step(surf + 2, b), sc = step(surf + 4, c);
    void move(u32 at, s32 target, s32 st) {
        if (target < mem_r16s(at)) mem_w16(at, mem_r16(at) - ((u32)(st)));
        if (mem_r16s(at) < target) mem_w16(at, mem_r16(at) + ((u32)(st)));
    }
    move(surf, a, sa);
    move(surf + 2, b, sb);
    move(surf + 4, c, sc);
    void snap(u32 at, s32 target, s32 st) {
        const s32 v = mem_r16s(at);
        if (wrap_sub(v, target) < 0 ? wrap_sub(target, v) < st : wrap_sub(v, target) < st) mem_w16(at, ((u32)(target)));
    }
    snap(surf, a, sa);
    snap(surf + 2, b, sb);
    snap(surf + 4, c, sc);
    const s32 brake = thr < -2048 ? wrap_mul(-2, wrap_add(thr, 2048)) : 0;
    if (mem_r16s(surf + 8) < brake) mem_w16(surf + 8, mem_r16(surf + 8) + 128u);
    if (brake < mem_r16s(surf + 8)) mem_w16(surf + 8, mem_r16(surf + 8) - 128u);
}

void stick_integrate(u32 stick, u32 ctl, u32 surf, s32 pitch, s32 yaw, s32 roll, s32 thr, s32 lp, s32 ly, s32 lr, u32 sh_p, u32 sh_y, u32 sh_r)
{
    mem_w16(surf + 6, ((u32)((mem_r16s(stick + 6) + 4096) >> 1)));
    mem_w16(stick, mem_r16(stick) + ((u32)(pitch >> sh_p)));
    mem_w16(stick + 2, mem_r16(stick + 2) + ((u32)(yaw >> sh_y)));
    mem_w16(stick + 4, mem_r16(stick + 4) + ((u32)(roll >> sh_r)));
    mem_w16(stick + 6, mem_r16(stick + 6) + ((u32)(thr >> 5)));
    void lim(u32 at, s32 l) {
        if (mem_r16s(at) < wrap_neg(l)) mem_w16(at, ((u32)(wrap_neg(l))));
        if (l < mem_r16s(at)) mem_w16(at, ((u32)(l)));
    }
    lim(stick, lp);
    lim(stick + 2, ly);
    lim(stick + 4, lr);
    if (mem_r16s(stick + 6) < -4096) mem_w16(stick + 6, ((u32)(-4096)));
    if (mem_r16s(stick + 6) >= 4097) mem_w16(stick + 6, 4096);
    mem_w16(ctl + 4, mem_r16(stick));
    mem_w16(ctl + 6, mem_r16(stick + 2));
    mem_w16(ctl + 8, mem_r16(stick + 4));
    mem_w16(ctl + 14, mem_r16(stick + 6));
}

/* 80073B18 */
void controls_level(u32 e, u32 stick, u32 ctl, u32 surf, u32 hold)
{
    
    s32 thr = 0, pitch = 0;
    s32 roll = -4 * mem_r16s(e + 28);
    if (mem_r32s(e + 12) >= -12288000 && hold) {
        if (absv(mem_r16s(e + 28)) < 2048) {
            const s32 p = mem_r16s(e + 24);
            if (p < 2048) pitch = 16 * (2048 - p);
            thr = 4096;
        }
    } else {
        if (absv(mem_r16s(e + 28)) < 2048) pitch = -16 * mem_r16s(e + 24);
        if (absv(mem_r16s(e + 24)) < 182) pitch >>= 1;
    }
    controls_level_tail(e, stick, ctl, surf, pitch, roll, thr);
}

/* 8007407C */
void controls_hold(u32 e, u32 stick, u32 ctl, u32 surf)
{
    
    s32 thr = 0, pitch = 0;
    const s32 roll = -4 * mem_r16s(e + 28);
    if (absv(mem_r16s(e + 28)) < 2048) {
        const s32 p = mem_r16s(e + 24);
        if (p != 2048) pitch = 16 * (2048 - p);
        thr = 4096;
    }
    controls_level_tail(e, stick, ctl, surf, pitch, roll, thr);
}

void controls_level_tail(u32 e, u32 stick, u32 ctl, u32 surf, s32 pitch, s32 roll, s32 thr)
{
    const s32 ar = absv(mem_r16s(e + 28));
    if (ar < 455) roll >>= 1;
    if (ar < 273) roll >>= 1;
    if (ar < 136) roll >>= 1;
    pitch = clampv(pitch, -4096, 4096);
    roll = clampv(roll, -4096, 4096);
    const s32 lp = absv(pitch), lr = absv(roll);
    void ease(u32 at, s32 lim, s32 div, bool any) {
        const s32 v = mem_r16s(at);
        if (any ? absv(v) > 0 : lim < absv(v)) mem_w16(at, ((u32)((v * 128) / div)));
    }
    ease(stick, lp, 200, false);
    ease(stick + 2, 0, 200, true);
    ease(stick + 4, lr, 200, false);
    ease(stick + 6, thr, 140, false);
    s32 step(u32 at, s32 target) {
        const s32 v = mem_r16s(at);
        return wrap_add((wrap_sub(v, target) < 0 ? wrap_sub(target, v) : wrap_sub(v, target)) >> 2, 2);
    }
    const s32 sa = step(surf, roll), sb = step(surf + 2, pitch);
    const s32 v2 = mem_r16s(surf + 4);
    const s32 sc = (v2 < 0 ? (-v2) >> 2 : v2 >> 2) + 2;
    if (roll < mem_r16s(surf)) mem_w16(surf, mem_r16(surf) - ((u32)(sa)));
    if (mem_r16s(surf) < roll) mem_w16(surf, mem_r16(surf) + ((u32)(sa)));
    if (pitch < mem_r16s(surf + 2)) mem_w16(surf + 2, mem_r16(surf + 2) - ((u32)(sb)));
    if (mem_r16s(surf + 2) < pitch) mem_w16(surf + 2, mem_r16(surf + 2) + ((u32)(sb)));
    if (mem_r16s(surf + 4) > 0) mem_w16(surf + 4, mem_r16(surf + 4) - ((u32)(sc)));
    if (mem_r16s(surf + 4) < 0) mem_w16(surf + 4, mem_r16(surf + 4) + ((u32)(sc)));
    void snap(u32 at, s32 target, s32 st) {
        const s32 v = mem_r16s(at);
        if (wrap_sub(v, target) < 0 ? wrap_sub(target, v) < st : wrap_sub(v, target) < st) mem_w16(at, ((u32)(target)));
    }
    snap(surf, roll, sa);
    snap(surf + 2, pitch, sb);
    const s32 v4 = mem_r16s(surf + 4);
    if (v4 < 0 ? -v4 < sc : v4 < sc) mem_w16(surf + 4, 0);
    if (mem_r16s(surf + 8) < 0) mem_w16(surf + 8, mem_r16(surf + 8) + 128u);
    if (mem_r16s(surf + 8) > 0) mem_w16(surf + 8, mem_r16(surf + 8) - 128u);
    mem_w16(surf + 6, ((u32)((mem_r16s(stick + 6) + 4096) >> 1)));
    mem_w16(stick, mem_r16(stick) + ((u32)(pitch >> 3)));
    mem_w16(stick + 4, mem_r16(stick + 4) + ((u32)(roll >> 5)));
    mem_w16(stick + 6, mem_r16(stick + 6) + ((u32)(thr >> 5)));
    if (mem_r16s(stick) < -lp) mem_w16(stick, ((u32)(-lp)));
    if (lp < mem_r16s(stick)) mem_w16(stick, ((u32)(lp)));
    if (mem_r16s(stick + 2) < 0) mem_w16(stick + 2, 0);
    if (mem_r16s(stick + 2) > 0) mem_w16(stick + 2, 0);
    if (mem_r16s(stick + 4) < -lr) mem_w16(stick + 4, ((u32)(-lr)));
    if (lr < mem_r16s(stick + 4)) mem_w16(stick + 4, ((u32)(lr)));
    if (mem_r16s(stick + 6) < -4096) mem_w16(stick + 6, ((u32)(-4096)));
    if (mem_r16s(stick + 6) >= 4097) mem_w16(stick + 6, 4096);
    mem_w16(ctl + 4, mem_r16(stick));
    mem_w16(ctl + 6, mem_r16(stick + 2));
    mem_w16(ctl + 8, mem_r16(stick + 4));
    mem_w16(ctl + 14, mem_r16(stick + 6));
}

/* 8007542C */
void controls_launch(u32 e, u32 st, u32 stick, u32 ctl, u32 surf)
{
    
    s32 thr = 0, pitch = 0, roll = 0;
    const s32 phase = mem_r32s(st + 8);
    if (phase == 1) {
        thr = -2048;
        const s32 c = mem_r32s(st + 12);
        if (c < 76) {
            mem_w32(st + 12, ((u32)(c + 1)));
        } else {
            mem_w32(st + 8, 2);
            mem_w32(st + 12, 0);
        }
    } else if (phase == 0) {
        mem_w32(st + 8, 1);
        mem_w32(st + 12, 0);
        mem_w16(stick, 0);
        mem_w16(stick + 2, 0);
        mem_w16(stick + 4, 0);
        mem_w16(stick + 6, 0);
    } else if (phase == 2) {
        thr = -2048;
        const s32 c = mem_r32s(st + 12);
        pitch = 2 * (1820 - mem_r16s(e + 28));
        if (c < 121) {
            mem_w32(st + 12, ((u32)(c + 1)));
        } else {
            mem_w32(st + 8, 3);
            mem_w32(st + 12, 0);
        }
    } else if (phase == 3) {
        pitch = -2 * mem_r16s(e + 28);
        roll = -16 * mem_r16s(e + 24);
    }
    roll = clampv(roll, -4096, 4096);
    pitch = clampv(pitch, -4096, 4096);
    const s32 lr = absv(roll), lp = absv(pitch);
    void ease(u32 at, s32 lim, s32 div, bool any) {
        const s32 v = mem_r16s(at);
        if (any ? absv(v) > 0 : lim < absv(v)) mem_w16(at, ((u32)((v * 128) / div)));
    }
    ease(stick, lr, 200, false);
    ease(stick + 2, 0, 200, true);
    ease(stick + 4, lp, 200, false);
    ease(stick + 6, absv(thr), 140, false);
    s32 step(u32 at, s32 target) {
        const s32 v = mem_r16s(at);
        return wrap_add((wrap_sub(v, target) < 0 ? wrap_sub(target, v) : wrap_sub(v, target)) >> 2, 2);
    }
    const s32 sa = step(surf, pitch), sb = step(surf + 2, roll);
    const s32 v2 = mem_r16s(surf + 4);
    const s32 sc = (v2 < 0 ? (-v2) >> 2 : v2 >> 2) + 2;
    if (pitch < mem_r16s(surf)) mem_w16(surf, mem_r16(surf) - ((u32)(sa)));
    if (mem_r16s(surf) < pitch) mem_w16(surf, mem_r16(surf) + ((u32)(sa)));
    if (roll < mem_r16s(surf + 2)) mem_w16(surf + 2, mem_r16(surf + 2) - ((u32)(sb)));
    if (mem_r16s(surf + 2) < roll) mem_w16(surf + 2, mem_r16(surf + 2) + ((u32)(sb)));
    if (mem_r16s(surf + 4) > 0) mem_w16(surf + 4, mem_r16(surf + 4) - ((u32)(sc)));
    if (mem_r16s(surf + 4) < 0) mem_w16(surf + 4, mem_r16(surf + 4) + ((u32)(sc)));
    void snap(u32 at, s32 target, s32 st2) {
        const s32 v = mem_r16s(at);
        if (v - target < 0 ? target - v < st2 : v - target < st2) mem_w16(at, ((u32)(target)));
    }
    snap(surf, pitch, sa);
    snap(surf + 2, roll, sb);
    const s32 v4 = mem_r16s(surf + 4);
    if (v4 < 0 ? -v4 < sc : v4 < sc) mem_w16(surf + 4, 0);
    const s32 brake = thr < -2048 ? wrap_mul(-2, wrap_add(thr, 2048)) : 0;
    if (mem_r16s(surf + 8) < brake) mem_w16(surf + 8, mem_r16(surf + 8) + 128u);
    if (brake < mem_r16s(surf + 8)) mem_w16(surf + 8, mem_r16(surf + 8) - 128u);
    mem_w16(surf + 6, ((u32)((mem_r16s(stick + 6) + 4096) >> 1)));
    mem_w16(stick, mem_r16(stick) + ((u32)(roll >> 3)));
    mem_w16(stick + 4, mem_r16(stick + 4) + ((u32)(pitch >> 5)));
    mem_w16(stick + 6, mem_r16(stick + 6) + ((u32)(thr >> 5)));
    if (mem_r16s(stick) < -lr) mem_w16(stick, ((u32)(-lr)));
    if (lr < mem_r16s(stick)) mem_w16(stick, ((u32)(lr)));
    if (mem_r16s(stick + 2) < 0) mem_w16(stick + 2, 0);
    if (mem_r16s(stick + 2) > 0) mem_w16(stick + 2, 0);
    if (mem_r16s(stick + 4) < -lp) mem_w16(stick + 4, ((u32)(-lp)));
    if (lp < mem_r16s(stick + 4)) mem_w16(stick + 4, ((u32)(lp)));
    if (mem_r16s(stick + 6) < -4096) mem_w16(stick + 6, ((u32)(-4096)));
    if (mem_r16s(stick + 6) >= 4097) mem_w16(stick + 6, 4096);
    mem_w16(ctl + 4, mem_r16(stick));
    mem_w16(ctl + 6, mem_r16(stick + 2));
    mem_w16(ctl + 8, mem_r16(stick + 4));
    mem_w16(ctl + 14, mem_r16(stick + 6));
}

/* 80072938 */
/* ---- High-G turn (CONTROLS Modern, HIGH-G TURN on) ----
 * Both triggers past half pressure while pulling the stick, as in AC6-AC8:
 * pitch authority up to 1.6x and roll 1.2x (flight_model.c scales the
 * player's pitch gain and roll limit), extra deceleration with the pull,
 * and a strain meter that fills in 3 s of High-G and drains in 2 s: the
 * extra agility falls off as (1 - strain)^2. Near the stall speed (+10%)
 * the turn ends. The big motor follows the strain (main_loop.c). */
s32 g_highg_gain_p = 4096, g_highg_gain_r = 4096, g_highg_strain;
int g_highg_on, g_highg_stall;

static void highg_update(void)
{
    const int mode = g_setting[SET_CONTROLS] ? g_setting[SET_HIGH_G] : 0;
    const s32 pull = mem_r16s(mem_r32(K_CTL) + 4);
    g_highg_on = mode && g_highg_request && (pull < 0 ? -pull : pull) >= 1024 && !g_highg_stall;
    g_highg_strain = clampv(g_highg_strain + (g_highg_on ? 23 : -34), 0, 4096);
    const s32 t = 4096 - g_highg_strain, fall = mode == 2 ? 4096 : t * t >> 12;
    g_highg_gain_p = g_highg_on ? 4096 + (0x999 * fall >> 12) : 4096;
    g_highg_gain_r = g_highg_on ? 4096 + (0x333 * fall >> 12) : 4096;
}

void player_controls(u32 e, u32 fp)
{
    
    GUEST_FRAME(f, 40);
    const u32 pad = mem_r32(G_SCENE) + 288;
    if (mem_r32s(pad + 8) < 0) {
        controls_level(e, mem_r32(K_CTL_STICK), mem_r32(K_CTL), mem_r32(K_CTL_SURF), 0);
        return;
    }
    /* AUTO-LEVEL: both rudder buttons together (L2 + R2 in the game's
     * layout, L1 + R1 in a modern one; held together they would only cancel
     * out) level the aircraft as in AC6-AC7:
     * the game's own levelling autopilot rolls the wings level (through the
     * shorter way, inverted included) and eases the nose to the horizon,
     * while the throttle stays the player's */
    if (g_setting[SET_AUTOLEVEL] && (mem_r32(pad + 8) & 0x60000000u) == 0x60000000u) {
        const s32 bank = mem_r16s(e + 28), nose = mem_r16s(e + 24);
        s32 pitch = 0, thr = 0;
        if ((bank < 0 ? -bank : bank) < 2048) pitch = -16 * nose;
        if ((nose < 0 ? -nose : nose) < 182) pitch >>= 1;
        if (mem_r32(pad + 24) & 8u) thr = mem_r32s(pad + 40);
        else {
            if (mem_r32(pad + 8) & 0x8000000u) thr = 4096;
            if (mem_r32(pad + 8) & 0x10000000u) thr -= 4096;
        }
        controls_level_tail(e, mem_r32(K_CTL_STICK), mem_r32(K_CTL), mem_r32(K_CTL_SURF), pitch, -4 * bank, thr);
        return;
    }
    if (mem_r32(pad) & 4u) {
        controls_novice(pad, mem_r32(K_CTL_STICK), mem_r32(K_CTL), mem_r32(K_CTL_SURF), e, fp, mem_r32(G_PLAYER));
        return;
    }
    controls_standard(pad, mem_r32(K_CTL_STICK), mem_r32(K_CTL), mem_r32(K_CTL_SURF));
    highg_update();
}

void scale_by_speed(s32 speed, u32 at, u32 fn)
{
    
    const s32 k = speed > 86015 ? 4096 : speed / 21;
    const s32 c = mem_r16s(at + 4) * k / 4096;
    const s32 a = mem_r16s(at) * k;
    mem_w16(at + 2, ((u32)(mem_r16s(at + 2) * k / 4096)));
    mem_w16(at + 4, ((u32)(c)));
    mem_w16(at, ((u32)(a / 4096)));
}

/* 800702D8 */
void flight_simple(u32 e, u32 ctl, u32 fp, u32 st)
{
    
    GUEST_FRAME(f, 0xC8);
    const u32 A = FRAME_AT(f, 0x18), rates = FRAME_AT(f, 0x10);
    lib_memset(A, 0, 16);
    const s32 t0 = q12(mem_r16s(ctl + 4) * mem_r32s(fp));
    const s32 t1 = q12(mem_r16s(ctl + 6) * mem_r32s(fp + 8));
    const s32 t2 = q12(mem_r16s(ctl + 8) * mem_r32s(fp + 0xC));
    s32 rp = clampv(mem_r16s(st + 0x30) + t0, -mem_r32s(fp), mem_r32s(fp));
    s32 ry = clampv(mem_r16s(st + 0x32) + t1, -mem_r32s(fp + 8), mem_r32s(fp + 8));
    s32 rr = clampv(mem_r16s(st + 0x34) + t2, -mem_r32s(fp + 0xC), mem_r32s(fp + 0xC));
    mem_w16(rates, ((u32)(rp)));
    mem_w16(rates + 2, ((u32)(ry)));
    mem_w16(rates + 4, ((u32)(rr)));
    s32 settle(s32 r, s32 target) {
        if (absv(target) < absv(r)) {
            r = q12(r * 0xF7F);
            if (absv(r) < absv(target)) r = target;
        }
        return r;
    }
    rp = settle(rp, t0);
    ry = settle(ry, t1);
    rr = settle(rr, t2);
    mem_w16(st + 0x30, ((u32)(rp)));
    mem_w16(st + 0x32, ((u32)(ry)));
    mem_w16(st + 0x34, ((u32)(rr)));
    mem_w16(e + 0x30, mem_r16(rates));
    mem_w16(e + 0x32, mem_r16(rates + 2));
    mem_w16(e + 0x34, mem_r16(rates + 4));
    attitude_integrate(e + 0x18, e + 0x30);
    const s32 speed = length3((0 - mem_r32s(e + 0x38)) >> 6, (0 - mem_r32s(e + 0x3C)) >> 6, (0 - mem_r32s(e + 0x40)) >> 6) << 6;
    const u32 mat = FRAME_AT(f, 0x30), vv = FRAME_AT(f, 0x28), lv = FRAME_AT(f, 0x50);
    rot_matrix_yxz_t(e + 0x18, mat);
    for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(mat + 4 * r));
    mem_w16(vv, ((u32)(mem_r32s(e + 0x38) >> 6)));
    mem_w16(vv + 2, ((u32)(mem_r32s(e + 0x3C) >> 6)));
    mem_w16(vv + 4, ((u32)(mem_r32s(e + 0x40) >> 6)));
    gte_mtc2(0, mem_r32(vv));
    gte_mtc2(1, mem_r32(vv + 4));
    gte_op(0x486012);
    mem_w32(lv, gte_mfc2(25));
    mem_w32(lv + 4, gte_mfc2(26));
    mem_w32(lv + 8, gte_mfc2(27));
    const s32 fwd = mem_r32s(lv + 8) << 6;
    s32 push = (mem_r16s(ctl + 0xE) * mem_r32s(fp + 0x48)) >> 12;
    if (fwd < 0 && push < 0) push = 0;
    if (mem_r32s(fp + 0x3C) < fwd && push > 0) push = 0;
    const u32 tv = FRAME_AT(f, 0x60), m2 = FRAME_AT(f, 0x68), tout = FRAME_AT(f, 0x88);
    mem_w16(tv, 0);
    mem_w16(tv + 2, 0);
    mem_w16(tv + 4, ((u32)(push)));
    rot_matrix_yxz(e + 0x18, m2);
    for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(m2 + 4 * r));
    gte_mtc2(0, mem_r32(tv));
    gte_mtc2(1, mem_r32(tv + 4));
    gte_op(0x486012);
    mem_w32(tout, gte_mfc2(25));
    mem_w32(tout + 4, gte_mfc2(26));
    mem_w32(tout + 8, gte_mfc2(27));
    s32 ax = mem_r32s(A) + mem_r32s(tout), az = mem_r32s(A + 8) + mem_r32s(tout + 8), ay = mem_r32s(A + 4) + mem_r32s(tout + 4);
    mem_w32(A, ((u32)(ax)));
    mem_w32(A + 8, ((u32)(az)));
    mem_w32(A + 4, ((u32)(ay)));
    const s32 dx = (0 - mem_r32s(e + 0x38)) >> 8;
    mem_w32(FRAME_AT(f, 0x98), ((u32)(dx)));
    const s32 dy = (0 - mem_r32s(e + 0x3C)) >> 8;
    ax += dx;
    mem_w32(FRAME_AT(f, 0x9C), ((u32)(dy)));
    ay += dy;
    mem_w32(A, ((u32)(ax)));
    mem_w32(A + 4, ((u32)(ay)));
    const s32 dz = (0 - mem_r32s(e + 0x40)) >> 8;
    az += dz;
    mem_w32(FRAME_AT(f, 0xA0), ((u32)(dz)));
    mem_w32(A + 8, ((u32)(az)));
    mem_w32(e + 0x38, mem_r32(e + 0x38) + ((u32)(ax)));
    mem_w32(e + 0x3C, mem_r32(e + 0x3C) + ((u32)(ay)));
    mem_w32(e + 0x40, mem_r32(e + 0x40) + ((u32)(az)));
    for (u32 o = 0x38; o <= 0x40; o += 4) {
        if (0xB4000 < mem_r32s(e + o)) mem_w32(e + o, 0xB4000);
        if (mem_r32s(e + o) < -0xB4000) mem_w32(e + o, ((u32)(-0xB4000)));
    }
    mem_w32(st + 0x48, ((u32)(speed)));
    vec_to_angles(e + 0x38, st + 0x40);
    player_view_angles(e, st);
    mem_w16(st + 0x4C, 0x1000);
}
