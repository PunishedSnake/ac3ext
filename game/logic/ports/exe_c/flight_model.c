/*
 * ports/exe_c/flight_model.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/flight_model.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

static s32 q12(s32 x)
{ return x / 4096; }

static s32 q13(s32 x)
{ return x / 8192; }

static s32 scaled(s32 x, u32 shift)
{ return ((s32)(((u32)(x)) << shift)); }

static s32 absv(s32 x)
{ return x < 0 ? wrap_neg(x) : x; }

static s32 clampv(s32 x, s32 lo, s32 hi)
{ return x < lo ? lo : x > hi ? hi : x; }

/* 8006EF30 */
void flight_model(u32 e, u32 ctl, u32 fp, u32 st)
{
    s32 divide(s32 numerator, s32 denominator, u32 zeroTrap, u32 overflowTrap) {
        if (!denominator) unported(zeroTrap, "flight division by zero");
        if (denominator == -1 && ((u32)(numerator)) == 0x80000000u)
            unported(overflowTrap, "flight division overflow");
        return ((s32)(wrap_div(numerator, denominator).lo));
    }
    GUEST_FRAME(f, 0x158);
    mem_w32(g_ac3.sp + 0x158, e);
    mem_w32(g_ac3.sp + 0x15C, ctl);
    mem_w32(g_ac3.sp + 0x164, st);
    const u32 acceleration = FRAME_AT(f, 0x28), inverseRotation = FRAME_AT(f, 0x40), velocityShort = FRAME_AT(f, 0x38), localVelocity = FRAME_AT(f, 0x60);
    const u32 angleOfAttack = st + 0x38;
    mem_w32(FRAME_AT(f, 0x114), angleOfAttack);
    const u32 attitude = e + 0x18;
    lib_memset(acceleration, 0, 16);
    rot_matrix_yxz_t(attitude, inverseRotation);
    for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(inverseRotation + 4 * r));
    mem_w16(velocityShort, ((u32)(wrap_neg(mem_r32s(e + 0x38)) >> 5)));
    mem_w16(velocityShort + 2, ((u32)(wrap_neg(mem_r32s(e + 0x3C)) >> 5)));
    mem_w16(velocityShort + 4, ((u32)(wrap_neg(mem_r32s(e + 0x40)) >> 5)));
    gte_mtc2(0, mem_r32(velocityShort));
    gte_mtc2(1, mem_r32(velocityShort + 4));
    gte_op(0x486012);
    mem_w32(localVelocity, gte_mfc2(25));
    mem_w32(localVelocity + 4, gte_mfc2(26));
    mem_w32(localVelocity + 8, gte_mfc2(27));
    s32 speed = scaled(absv(mem_r32s(localVelocity + 8)), 5);
    mem_w32(FRAME_AT(f, 0x118), ((u32)(speed)));
    if (mem_r32s(fp + 0x3C) < speed) {
        const s32 k = divide(scaled(mem_r32s(fp + 0x3C), 6), speed, 0x8006F06Cu, 0x8006F084u);
        mem_w32(e + 0x38, ((u32)(mem_r32s(e + 0x38) * k / 64)));
        mem_w32(e + 0x3C, ((u32)(mem_r32s(e + 0x3C) * k / 64)));
        mem_w32(e + 0x40, ((u32)(mem_r32s(e + 0x40) * k / 64)));
        speed = mem_r32s(fp + 0x3C);
        mem_w32(FRAME_AT(f, 0x118), ((u32)(speed)));
    }
    const u32 stallOut = FRAME_AT(f, 0x108), cruiseOut = FRAME_AT(f, 0x10C), topOut = FRAME_AT(f, 0x110);
    mem_w32(FRAME_AT(f, 0x10), cruiseOut);
    mem_w32(FRAME_AT(f, 0x120), 0);
    mem_w32(FRAME_AT(f, 0x14), topOut);
    const s32 lift = flight_envelope(mem_r32s(e + 0xC), speed, fp, stallOut, cruiseOut, topOut);
    s32 liftAcceleration = -669;
    mem_w32(FRAME_AT(f, 0x11C), ((u32)(lift)));
    s32 stall = mem_r32s(stallOut);
    if (!(0x1CFFF < stall)) stall = 0x1D000;
    s32 liftRatio = wrap_mul(2, divide(scaled(speed, 11), stall, 0x8006F184u, 0x8006F19Cu));
    s32 alpha = mem_r16s(angleOfAttack);
    s32 rate;
    if (alpha < 0) {
        const s32 lim = mem_r32s(fp + 0x54);
        if (alpha < lim) alpha = lim;
        rate = divide(wrap_mul(wrap_sub(mem_r32s(fp + 0x5C), 4096), alpha), lim, 0x8006F220u, 0x8006F238u);
    } else {
        const s32 lim = mem_r32s(fp + 0x58);
        if (lim < alpha) alpha = lim;
        rate = divide(wrap_mul(wrap_sub(mem_r32s(fp + 0x60), 4096), alpha), lim, 0x8006F220u, 0x8006F238u);
    }
    const s32 angleScale = rate + 0x1000;
    liftRatio = q12(liftRatio * angleScale);
    if (liftRatio + angleScale >= 0x2321 && liftRatio >= 0x1801 && angleScale >= 0x1401) mem_w32(st + 0x10, mem_r32(st + 0x10) | 0x1000u);
    s32 liftAuthority;
    if (liftRatio < mem_r32s(fp + 0x64)) {
        mem_w32(FRAME_AT(f, 0x120), 0x1000);
        liftAuthority = 0;
    } else {
        liftAuthority = q12((liftRatio - mem_r32s(fp + 0x64)) * mem_r32s(fp + 0x68));
        if (liftAuthority >= 0x1001) liftAuthority = q12((liftAuthority - 0x1000) * mem_r32s(fp + 0x6C)) + 0x1000;
        if (mem_r32s(fp + 0x5C) < liftAuthority) liftAuthority = mem_r32s(fp + 0x5C);
        const s32 over = liftRatio - mem_r32s(fp + 0x64);
        if (over < 0x100) mem_w32(FRAME_AT(f, 0x120), ((u32)(0x1000 - scaled(over, 4))));
    }
    mem_w32(FRAME_AT(f, 0x124), ((u32)(liftAuthority)));
    if (liftAuthority >= 0x1001) mem_w32(FRAME_AT(f, 0x124), 0x1000);
    const s32 authority = mem_r32s(FRAME_AT(f, 0x124));
    s32 bankAuthority = liftRatio;
    mem_w16(st + 0x4C, ((u32)(authority)));
    if (bankAuthority >= 0x1001) bankAuthority = 0x1000;
    bankAuthority = q12((0x1000 - absv(mem_r16s(attitude))) * bankAuthority);
    const u32 ri = mem_r16(attitude + 4) & 0x3FFFu;
    s32 c = mem_r16s(G_SIN_COS + 2 * (ri + 0x1000));
    const s32 sn = mem_r16s(G_SIN_COS + 2 * ri);
    if (absv(c) < 0x401) c = c >= 0 ? 0x400 : -0x400;
    const s32 tn = divide(scaled(sn, 12), c, 0x8006F408u, 0x8006F420u);
    const s32 bank = q12(bankAuthority * absv(tn));
    const s32 maxBankAuthority = 0x1785 < liftRatio ? 0x1785 : liftRatio;
    if (maxBankAuthority < bank) {
        bankAuthority = maxBankAuthority;
    } else {
        bankAuthority = length3(bank, bankAuthority, 0);
        if (maxBankAuthority < bankAuthority) bankAuthority = maxBankAuthority;
    }
    const u32 m2 = FRAME_AT(f, 0x88), sv = FRAME_AT(f, 0x70), out = FRAME_AT(f, 0x78);
    rot_matrix_yxz(attitude, m2);
    for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(m2 + 4 * r));
    if (lift < 0x1000) liftAcceleration = q12(liftAcceleration * lift);
    liftAcceleration = q12(liftAcceleration * bankAuthority);
    mem_w16(sv, 0);
    mem_w16(sv + 2, ((u32)(liftAcceleration)));
    mem_w16(sv + 4, 0);
    gte_mtc2(0, mem_r32(sv));
    gte_mtc2(1, mem_r32(sv + 4));
    gte_op(0x486012);
    mem_w32(out, gte_mfc2(25));
    mem_w32(out + 4, gte_mfc2(26));
    mem_w32(out + 8, gte_mfc2(27));
    const s32 fall = 669 * (0x1000 - lift);
    const s32 ax = mem_r32s(acceleration) + mem_r32s(out), ay = mem_r32s(acceleration + 4) + mem_r32s(out + 4), az = mem_r32s(acceleration + 8) + mem_r32s(out + 8);
    mem_w32(acceleration, ((u32)(ax)));
    mem_w32(acceleration + 4, ((u32)(ay)));
    mem_w32(acceleration + 8, ((u32)(az)));
    const s32 g = q12(fall) + 0x29D;
    mem_w32(FRAME_AT(f, 0xAC), ((u32)(g)));
    mem_w32(FRAME_AT(f, 0xA8), 0);
    mem_w32(FRAME_AT(f, 0xB0), 0);
    mem_w32(acceleration, ((u32)(ax)));
    mem_w32(acceleration + 4, ((u32)(ay + g)));
    mem_w32(acceleration + 8, ((u32)(az)));
    const s32 yaw_gain = mem_r32s(fp + 0x24);
    mem_w32(FRAME_AT(f, 0x128), ((u32)(yaw_gain)));
    s32 k_pitch = mem_r32s(fp + 0x20), k_roll = mem_r32s(fp + 0x28);
    const s32 lim_p = mem_r32s(fp + 0x14), lim_y = mem_r32s(fp + 0x18), lim_r = mem_r32s(fp + 0x1C);
    const s32 stallFade = mem_r32s(FRAME_AT(f, 0x120));
    if (stallFade) {
        k_pitch += stallFade;
        if (k_pitch >= 0x1001) k_pitch = 0x1000;
        k_roll += stallFade;
        if (k_roll >= 0x1001) k_roll = 0x1000;
    }
    mem_w16(sv, 0);
    mem_w16(sv + 2, 0);
    mem_w16(sv + 4, mem_r16(attitude + 4));
    rot_matrix_yxz(sv, m2);
    for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(m2 + 4 * r));
    gte_mtc2(0, mem_r32(angleOfAttack));
    gte_mtc2(1, mem_r32(angleOfAttack + 4));
    gte_op(0x486012);
    mem_w32(out, gte_mfc2(25));
    mem_w32(out + 4, gte_mfc2(26));
    mem_w32(out + 8, gte_mfc2(27));
    if (mem_r32(st + 4) & 0xC108u) k_pitch >>= 2;
    s32 dp = q12(mem_r32s(out) * k_pitch);
    s32 dy = q12(mem_r32s(out + 4) * yaw_gain);
    s32 dr = q12(mem_r32s(out + 8) * k_roll);
    s32 limitTurn(s32 value, s32 limit) {
        if (value < wrap_neg(limit)) value = wrap_neg(limit);
        if (limit < value) value = limit;
        return value;
    }
    dp = limitTurn(dp, lim_p);
    dy = limitTurn(dy, lim_y);
    dr = limitTurn(dr, lim_r);
    if (!(mem_r32(st + 0x10) & 2u)) {
        mem_w16(attitude, mem_r16(attitude) + ((u32)(dp)));
        mem_w16(attitude + 4, mem_r16(attitude + 4) + ((u32)(dr)));
        mem_w16(attitude + 2, mem_r16(attitude + 2) + ((u32)(dy)));
    }
    const s32 stalling = mem_r32s(FRAME_AT(f, 0x120));
    if (stalling && !(mem_r32(st + 0x10) & 0xBu)) {
        const s32 drop = q12(-(stalling * 37));
        if (-0x1000 - drop < mem_r16s(attitude)) mem_w16(attitude, mem_r16(attitude) + ((u32)(drop)));
    }
    s32 cp = mem_r16s(ctl + 4);
    const s32 cy = mem_r16s(ctl + 6);
    s32 cr = mem_r16s(ctl + 8);
    s32 pitchGain = cp < 0 ? mem_r32s(fp + 4) : mem_r32s(fp);
    const bool player = e == slot(0);
    s32 rollCap = mem_r32s(fp + 0xC);
    if (player && g_highg_on) {                       /* (High-G turn: flight.c) */
        pitchGain = q12(pitchGain * g_highg_gain_p);
        rollCap = q12(rollCap * g_highg_gain_r);
    }
    {
        s32 v = q13(mem_r16s(angleOfAttack) * (speed >> 1));
        v = absv(v);
        if (0x3200 < v) v = 0x3200;
        const s32 red = 0xC78 - ((s32)(wrap_div(v * 0xC78, 0x3200).lo));
        const s32 acp = absv(cp);
        pitchGain += q12(pitchGain * q12(red * acp));
        const s32 sum = acp + absv(cr);
        s32 wp = 0, wr = 0;
        if (sum) {
            wp = ((s32)(wrap_div(scaled(acp, 12), sum).lo));
            wr = ((s32)(wrap_div(scaled(absv(cr), 12), sum).lo));
        }
        cp = q12(q12(cp * wp) * liftAuthority);
        cr = q12(q12(cr * wr) * liftAuthority);
    }
    const s32 cyaw = q12(cy * (0x1000 - stalling));
    const s32 pitchTarget = q12(cp * pitchGain);
    const s32 yawTarget = q12(cyaw * mem_r32s(fp + 8));
    const s32 rollTarget = q12(cr * rollCap);
    const s32 resp = mem_r32s(fp + 0x10);
    s32 rp = mem_r16s(st + 0x30) + q12(pitchTarget * resp);
    s32 ry = mem_r16s(st + 0x32) + q12(yawTarget * resp);
    s32 rr = mem_r16s(st + 0x34) + q12(rollTarget * resp);
    rp = clampv(rp, -pitchGain, pitchGain);
    ry = clampv(ry, -mem_r32s(fp + 8), mem_r32s(fp + 8));
    rr = clampv(rr, -rollCap, rollCap);
    mem_w16(FRAME_AT(f, 0x20), ((u32)(rp)));
    mem_w16(FRAME_AT(f, 0x22), ((u32)(ry)));
    mem_w16(FRAME_AT(f, 0x24), ((u32)(rr)));
    s32 damp;
    if (liftAuthority >= 0x1001) {
        damp = 0x1000 - resp;
    } else {
        damp = 0x1000 - q12(resp * liftAuthority);
        if (damp >= 0xFFD) damp = 0xFFC;
    }
    s32 settle(s32 r, s32 target) {
        if (absv(target) < absv(r)) {
            r = q12(r * damp);
            if (absv(r) < absv(target)) r = target;
        }
        return r;
    }
    rp = settle(rp, pitchTarget);
    ry = settle(ry, yawTarget);
    rr = settle(rr, rollTarget);
    if (lift < 0x1000) {
        const s32 k = lift < 0x80 ? 0x80 : lift;
        rp = q12(rp * k);
        ry = q12(ry * k);
        rr = q12(rr * k);
    }
    const u32 mode = mem_r32(st + 4);
    mem_w16(st + 0x30, ((u32)(rp)));
    mem_w16(st + 0x32, ((u32)(ry)));
    mem_w16(st + 0x34, ((u32)(rr)));
    s32 accel = mem_r32s(fp + 0x48);
    if (mode & 8u) {
        accel >>= 1;
        mem_w32(stallOut, 0xA000);
        mem_w32(cruiseOut, 0x10000);
        mem_w32(topOut, 0x1A000);
    } else if (mode & 0x100u) {
        mem_w32(stallOut, 0x8000);
        mem_w32(cruiseOut, 0x19A00);
        mem_w32(topOut, 0x37000);
    } else if (mode & 0xC000u) {
        accel >>= 1;
        mem_w32(stallOut, 0x1000);
        mem_w32(cruiseOut, 0xF000);
        mem_w32(topOut, 0x3C000);
    }
    if (mem_r32s(stallOut) < 0) mem_w32(stallOut, 0);
    s32 thr = mem_r16s(ctl + 0xE);
    if (thr >= 0 && authority >= 0x1000) {
        thr += absv(mem_r16s(angleOfAttack)) << 2;
        thr = clampv(thr, -0x1000, 0x1000);
    } else {
        thr = mem_r16s(ctl + 0xE);
    }
    mem_w32(FRAME_AT(f, 0x10), mem_r32(e + 0xC));
    mem_w32(FRAME_AT(f, 0x14), ((u32)(accel)));
    mem_w32(FRAME_AT(f, 0x18), ((u32)(accel)));
    s32 push = clampv(flight_thrust(speed, mem_r32s(cruiseOut), mem_r32s(topOut), thr, mem_r32s(e + 0xC), accel, accel), -0x2000, 0x2000);
    const s32 sp_ = mem_r16s(G_SIN_COS + 2 * (mem_r16(attitude) & 0x3FFFu)) >> 2;
    const s32 lean = 0x1000 - sp_;
    s32 cap = mem_r32s(fp + 0x4C);
    if (mem_r16s(attitude) > 0) cap = q12((mem_r32s(fp + 0x4C) - mem_r32s(fp + 0x50)) * lean) + mem_r32s(fp + 0x50);
    if (cap < push) push = cap;
    if (push < -cap) push = -cap;
    push = q12(push * authority);
    if (e == slot(0)) {   /* High-G: the stall guard, and the speed the pull bleeds off */
        g_highg_stall = speed < mem_r32s(stallOut) + mem_r32s(stallOut) / 10;
        if (g_highg_on) {
            const s32 pull = mem_r16s(ctl + 4);
            push -= q12(40 * (pull < 0 ? -pull : pull));   /* (cruise thrust is about 50 a field) */
        }
    }
    const u32 tv = FRAME_AT(f, 0xA8), m3 = FRAME_AT(f, 0xB8), tout = FRAME_AT(f, 0xD8);
    mem_w16(tv, 0);
    mem_w16(tv + 2, 0);
    mem_w16(tv + 4, ((u32)(push)));
    rot_matrix_yxz(attitude, m3);
    for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(m3 + 4 * r));
    gte_mtc2(0, mem_r32(tv));
    gte_mtc2(1, mem_r32(tv + 4));
    gte_op(0x486012);
    mem_w32(tout, gte_mfc2(25));
    mem_w32(tout + 4, gte_mfc2(26));
    mem_w32(tout + 8, gte_mfc2(27));
    if (mem_r32s(tout + 4) < 0 && lift < 0x1000) mem_w32(tout + 4, ((u32)(q12(mem_r32s(tout + 4) * lift))));
    mem_w32(acceleration, mem_r32(acceleration) + mem_r32(tout));
    mem_w32(acceleration + 4, mem_r32(acceleration + 4) + mem_r32(tout + 4));
    mem_w32(acceleration + 8, mem_r32(acceleration + 8) + mem_r32(tout + 8));
    mem_w32(st + 0x48, ((u32)(speed)));
    const s32 drag = q12(scaled(mem_r32s(fp + 0x70), 12));
    mem_w32(tv, ((u32)(q12(-mem_r32s(e + 0x38) * drag))));
    mem_w32(tv + 4, ((u32)(q12(-mem_r32s(e + 0x3C) * drag))));
    const u32 m4 = FRAME_AT(f, 0xE8);
    mem_w32(tv + 8, ((u32)(q12(-mem_r32s(e + 0x40) * drag))));
    rot_matrix_yxz(attitude, m4);
    for (u32 r = 0; r < 5; ++r) gte_ctc2(r, mem_r32(m4 + 4 * r));
    const s32 dl = length3(mem_r32s(tv) >> 1, mem_r32s(tv + 4) >> 1, mem_r32s(tv + 8) >> 1);
    const u32 dv = FRAME_AT(f, 0xB8), dout = FRAME_AT(f, 0xC0);
    mem_w16(dv + 4, ((u32)(dl)));
    mem_w16(dv, 0);
    mem_w16(dv + 2, 0);
    gte_mtc2(0, mem_r32(dv));
    gte_mtc2(1, mem_r32(dv + 4));
    gte_op(0x486012);
    mem_w32(dout, gte_mfc2(25));
    mem_w32(dout + 4, gte_mfc2(26));
    mem_w32(dout + 8, gte_mfc2(27));
    mem_w32(dout, mem_r32(dout) << 1);
    mem_w32(dout + 4, mem_r32(dout + 4) << 1);
    mem_w32(dout + 8, mem_r32(dout + 8) << 1);
    if (lift < 0x1000 && mem_r32s(dout + 4) < 0) mem_w32(dout + 4, ((u32)(q12(mem_r32s(dout + 4) * lift))));
    mem_w32(acceleration, mem_r32(acceleration) + mem_r32(dout));
    mem_w32(acceleration + 4, mem_r32(acceleration + 4) + mem_r32(dout + 4));
    mem_w32(acceleration + 8, mem_r32(acceleration + 8) + mem_r32(dout + 8));
    if (lift < 0x1000 && mem_r32s(tv + 4) < 0) mem_w32(tv + 4, ((u32)(q12(mem_r32s(tv + 4) * lift))));
    mem_w32(acceleration, mem_r32(acceleration) + mem_r32(tv));
    mem_w32(acceleration + 8, mem_r32(acceleration + 8) + mem_r32(tv + 8));
    mem_w32(acceleration + 4, mem_r32(acceleration + 4) + mem_r32(tv + 4));
    mem_w32(e + 0x38, mem_r32(e + 0x38) + mem_r32(acceleration));
    mem_w32(e + 0x3C, mem_r32(e + 0x3C) + mem_r32(acceleration + 4));
    mem_w32(e + 0x40, mem_r32(e + 0x40) + mem_r32(acceleration + 8));
    vec_to_angles(e + 0x38, st + 0x40);
    mem_w16(e + 0x30, mem_r16(FRAME_AT(f, 0x20)));
    mem_w16(e + 0x32, mem_r16(FRAME_AT(f, 0x22)));
    mem_w16(e + 0x34, mem_r16(FRAME_AT(f, 0x24)));
    attitude_integrate(e + 0x18, e + 0x30);
    player_view_angles(e, st);
    hud_alert_speed(0x1000 - authority);
}
