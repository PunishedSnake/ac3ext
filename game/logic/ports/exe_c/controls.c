/*
 * ports/exe_c/controls.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/controls.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

static s32 absv(s32 value)
{ return value < 0 ? wrap_neg(value) : value; }

static s32 q12(s32 value)
{ return value / 4096; }

static s32 clampv(s32 value, s32 lo, s32 hi)
{ return value < lo ? lo : value > hi ? hi : value; }

static s32 pad_axis(u32 pad, u32 live_bit, u32 axis, u32 plus, u32 minus, s32* limit, bool minus_first)
{
    s32 v = 0;
    if (mem_r32(pad + 24) & live_bit) {
        v = mem_r32s(pad + 28 + 4 * axis);
        (*limit) = absv(v);
        return v;
    }
    const u32 b = mem_r32(pad + 8);
    if (minus_first) {
        if (b & minus) v = -4096;
        if (b & plus) v += 4096;
    } else {
        if (b & plus) v = 4096;
        if (b & minus) v -= 4096;
    }
    return v;
}

/* Rate-limit added deflection once per simulation tick. Unloading an
 * axis is immediate and a reversal starts from neutral. The two axes
 * share a step so a hard diagonal pull keeps the pilot's angle. */
static void modern_attack(u32 stick, s32 *pitch, s32 *roll)
{
    const s32 p = clampv(mem_r16s(stick), AC3_MIN(*pitch, 0), AC3_MAX(*pitch, 0));
    const s32 r = clampv(mem_r16s(stick + 4), AC3_MIN(*roll, 0), AC3_MAX(*roll, 0));
    const s32 dp = *pitch - p, dr = *roll - r;
    const s32 distance2 = dp * dp + dr * dr;
    enum { STEP = 4096 / 4 };
    /* Rounding the target and three vectors can add up to
     * 4 * sqrt(0.5) Q12 units. Finish even those diagonals on tick four. */
    if (distance2 <= (STEP + 3) * (STEP + 3)) return;
    const float scale = STEP / sqrtf((float)distance2);
    *pitch = p + (s32)lroundf(dp * scale);
    *roll = r + (s32)lroundf(dr * scale);
}

/* 8006D0DC */
bool controls_standard(u32 pad, u32 stick, u32 ctl, u32 surf)
{
    
    s32 lp = 4096, ly = 4096, lr = 4096;
    s32 pitch = pad_axis(pad, 1, 0, 0x800000, 0x1000000, &(lp), false);
    const s32 yaw = pad_axis(pad, 4, 2, 0x40000000, 0x20000000, &ly, true);
    s32 roll = pad_axis(pad, 2, 1, 0x4000000, 0x2000000, &lr, true);
    s32 dummy = 0;
    const s32 thr = pad_axis(pad, 8, 3, 0x8000000, 0x10000000, &dummy, false);
    const u32 kind = mem_r32(pad + 4);
    const bool radial = g_setting[SET_CONTROLS] && (kind == 2 || kind == 4) &&
                        (mem_r32(pad + 24) & 3u) == 3u;
    if (radial) modern_attack(stick, &pitch, &roll);
    stick_ease(stick, 200, pitch, yaw, roll, thr);
    surfaces_chase(surf, roll, pitch, yaw, thr);
    stick_integrate(stick, ctl, surf, pitch, yaw, roll, thr, lp, ly, lr,
                    radial ? 0 : 3, 2, radial ? 0 : 5);
    return radial;
}

void controls_ground(u32 pad, u32 stick, u32 ctl, u32 surf)
{
    controls_ground_result(pad, stick, ctl, surf);
}

/* 8006D678 */
u32 controls_ground_result(u32 pad, u32 stick, u32 ctl, u32 surf)
{
    
    GUEST_FRAME(f, 32);
    const u32 e = slot(0);
    if (mem_r32s(pad + 8) < 0) {
        const bool autopilot = mem_r32(mem_r32(G_SCENE) + 4) != 0 || absv(mem_r16s(e + 28)) >= 547;
        if (autopilot) {
            if (mem_r32(mem_r32(G_PLAYER) + 4) == 0x1000000) controls_level(e, stick, ctl, surf, 0);
            else controls_hold(e, stick, ctl, surf);
            return mem_r16(stick + 6);
        }
    }
    s32 lp = 4096, ly = 4096, lr = 4096;
    const s32 pitch = pad_axis(pad, 1, 0, 0x800000, 0x1000000, &(lp), false);
    const s32 roll = pad_axis(pad, 4, 2, 0x40000000, 0x20000000, &(lr), true);
    const s32 yaw = pad_axis(pad, 2, 1, 0x4000000, 0x2000000, &(ly), true);
    s32 dummy = 0;
    const s32 thr = pad_axis(pad, 8, 3, 0x8000000, 0x10000000, &(dummy), false);
    stick_ease(stick, 220, pitch, roll, yaw, thr);
    surfaces_chase(surf, yaw, pitch, roll, thr);
    mem_w16(surf + 6, ((u32)((mem_r16s(stick + 6) + 4096) >> 1)));
    mem_w16(stick, mem_r16(stick) + ((u32)(pitch >> 5)));
    mem_w16(stick + 2, mem_r16(stick + 2) + ((u32)(roll >> 5)));
    mem_w16(stick + 4, mem_r16(stick + 4) + ((u32)(yaw >> 5)));
    mem_w16(stick + 6, mem_r16(stick + 6) + ((u32)(thr >> 5)));
    void lim(u32 at, s32 l) {
        if (mem_r16s(at) < wrap_neg(l)) mem_w16(at, ((u32)(wrap_neg(l))));
        if (l < mem_r16s(at)) mem_w16(at, ((u32)(l)));
    }
    lim(stick, lp);
    lim(stick + 2, lr);
    lim(stick + 4, ly);
    if (mem_r16s(stick + 6) < -4096) mem_w16(stick + 6, ((u32)(-4096)));
    if (mem_r16s(stick + 6) >= 4097) mem_w16(stick + 6, 4096);
    mem_w16(ctl + 14, mem_r16(stick + 6));
    mem_w16(ctl + 4, mem_r16(stick));
    if (easy_controls()) {
        mem_w16(ctl + 6, mem_r16(stick + 4));
        const s16 r = ((s16)(mem_r16(stick + 2) + ((u32)(mem_r16s(stick + 4) >> 5))));
        mem_w16(ctl + 8, ((u32)(r)));
        if (r >= 4097) mem_w16(ctl + 8, 4096);
        if (mem_r16s(ctl + 8) < -4096) mem_w16(ctl + 8, ((u32)(-4096)));
        const u32 p = slot(0);
        if (mem_r16s(p + 28) >= 13) mem_w16(p + 28, mem_r16(p + 28) - 12u);
        const u32 nextRoll = mem_r16(p + 28) + 12u;
        if (mem_r16s(p + 28) < -12) mem_w16(p + 28, nextRoll);
        return nextRoll;
    } else {
        mem_w16(ctl + 6, mem_r16(stick + 2));
        mem_w16(ctl + 8, mem_r16(stick + 4));
        return mem_r16(stick + 4);
    }
}

/* 8006DD5C */
void controls_novice(u32 pad, u32 stick, u32 ctl, u32 surf, u32 e, u32 fp, u32 st)
{
    
    GUEST_FRAME(f, 32);
    s32 lyaw = 4096, yawv = 0, thr = 0, pitch = 0, bank = 0;
    const u32 buttons = mem_r32(pad + 8);
    const u32 live = mem_r32(pad + 24);
    if (live & 2) {
        bank = mem_r32s(pad + 32);
    } else {
        if (buttons & 0x2000000) bank = -4096;
        if (buttons & 0x4000000) bank += 4096;
    }
    if (live & 1) {
        pitch = mem_r32s(pad + 28);
    } else {
        if (buttons & 0x800000) pitch = 4096;
        if (buttons & 0x1000000) pitch -= 4096;
    }
    const u32 ap = e + 24;
    const s32 ab = absv(bank);
    const s32 roll = mem_r16s(e + 28);
    const s32 aroll = absv(roll);
    const s32 k = 4096 - absv(mem_r16s(ap));
    s32 t = 0;
    if (ab < 2048) t = q12(wrap_mul(wrap_mul(wrap_neg(roll), wrap_sub(2048, ab)) / 2048, k));
    if (roll >= 2049) t = wrap_sub(t, wrap_mul(aroll - 2048, k) / 4096);
    if (roll < -2048) t = wrap_add(t, wrap_mul(aroll - 2048, k) / 4096);
    s32 rollcmd = q12(wrap_mul(t, wrap_sub(4096, absv(pitch))));
    s32 scale, grav;
    if ((roll <= 0 || bank <= 0) && (roll >= 0 || bank >= 0)) {
        scale = mem_r32s(fp + 4);
        grav = ((s32)(((u32)(bank)) << 12));
    } else {
        s32 w = 4096;
        if (aroll >= 1024) w = 4096 - ((aroll - 1024) << 12) / 1024;
        w = clampv(w, 0, 4096);
        scale = mem_r32s(fp);
        grav = wrap_mul(w, bank);
    }
    rollcmd = wrap_add(rollcmd, q12(grav));
    s32 sn = mem_r16s(G_SIN_COS + 2u * (((u32)(roll)) & 0x3FFFu)) >> 2;
    s32 lift;
    if (sn >= 4097) {
        lift = wrap_mul(4096, scale);
    } else if (sn < -4096) {
        lift = wrap_mul(-4096, scale);
    } else {
        lift = wrap_mul(sn, scale);
    }
    const s32 turn = q12(wrap_mul(lift / 4096, mem_r16s(st + 76)));
    mem_w16(e + 26, mem_r16(e + 26) + ((u32)(turn)));
    const bool both = 0 /* PC setting */ != 0;
    s32 w2 = 4096;
    if (aroll >= 2048 && !both) w2 = 4096 - ((aroll - 2048) << 12) / 2048;
    const s32 pv = wrap_mul(w2, pitch);
    s32 pitchcmd = aroll >= 4096 ? pv / -4096 : pv / 4096;
    s32 over = 0;
    if (aroll >= 2048 && !both) over = ((aroll - 2048) << 12) / 2048;
    const s32 cross = q12(wrap_mul(roll >= 0 ? -over : over, absv(pitch)));
    if (aroll < 4096) rollcmd = wrap_add(rollcmd, wrap_mul(cross, 4096 - absv(mem_r16s(ap))) / 4096);
    const s32 v50 = q12(wrap_mul(absv(mem_r16s(ap)), absv(pitch)));
    s32 v51 = mem_r32s(fp + 4);
    if (aroll >= 4097) v51 = wrap_neg(v51);
    const s32 v53 = q12(wrap_mul(v51, mem_r16s(st + 76)));
    mem_w16(ap, mem_r16(ap) + ((u32)(q12(wrap_mul(v53, v50)))));
    const s32 lpitch = absv(pitchcmd);
    const s32 lroll = absv(rollcmd);
    if (live & 4) {
        yawv = mem_r32s(pad + 36);
        lyaw = absv(yawv);
    } else {
        if (buttons & 0x20000000) yawv = -4096;
        if (buttons & 0x40000000) yawv += 4096;
    }
    yawv = clampv(yawv, -4096, 4096);
    lyaw = clampv(lyaw, -4096, 4096);
    if (live & 8) {
        thr = mem_r32s(pad + 40);
    } else {
        if (buttons & 0x8000000) thr = 4096;
        if (buttons & 0x10000000) thr -= 4096;
    }
    stick_ease(stick, 200, pitchcmd, yawv, rollcmd, thr);
    surfaces_chase(surf, rollcmd, pitchcmd, yawv, thr);
    stick_integrate(stick, ctl, surf, pitchcmd, yawv, rollcmd, thr, lpitch, lyaw, lroll, 3, 2, 5);
}
