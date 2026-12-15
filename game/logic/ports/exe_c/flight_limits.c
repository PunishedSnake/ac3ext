/*
 * ports/exe_c/flight_limits.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/flight_limits.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

static s32 scaled(s32 value, u32 shift)
{ return ((s32)(((u32)(value)) << shift)); }

static s32 sine(s32 phase)
{
    return mem_r16s(G_SIN_COS + (((u32)(phase)) & 0x7FFEu));
}

/* 8006E908 */
s32 flight_thrust(s32 speed, s32 stall, s32 maximum, s32 throttle, s32 altitude, s32 acceleration, s32 deceleration)
{
    
    if (speed < 0) speed = 0;
    if (maximum < speed) speed = maximum;
    const bool upperBand = stall < speed;
    const s32 numerator = scaled(upperBand ? wrap_sub(speed, stall) : speed, 12);
    const s32 denominator = upperBand ? wrap_sub(maximum, stall) : stall;
    /* (a zero or overflowing division: the last result again, logged; the
     * PS1 would trap, the EE gives a wrong value for that frame) */
    static s32 s_last_thrust;
    if (!denominator) {
        unported(upperBand ? 0x8006E948u : 0x8006E988u, "throttle division by zero");
        return s_last_thrust;
    }
    if (denominator == -1 && ((u32)(numerator)) == 0x80000000u) {
        unported(upperBand ? 0x8006E960u : 0x8006E9A0u, "throttle division overflow");
        return s_last_thrust;
    }
    s32 normalized = ((s32)(wrap_div(numerator, denominator).lo)) >> 1;
    if (upperBand) normalized = wrap_add(normalized, 2048);
    if (normalized > 4096) normalized = 4096;
    if (normalized < -4096) normalized = -4096;
    const s32 demand = wrap_sub(wrap_add(throttle, 4096) >> 1, normalized);
    const s32 response = wrap_mul(demand > 0 ? acceleration : deceleration, demand) / 4096;
    s32 height = altitude >> 12;
    if (height < -54822) height = -54822;
    const s32 density = 4096 - (2867 * height) / -54822;
    return s_last_thrust = wrap_mul(response, density) / 4096;
}

/* 8006EA88 */
s32 flight_envelope(s32 altitude, s32 speed, u32 definition, u32 stallOut, u32 cruiseOut, u32 topOut)
{
    
    (void)speed;
    const u32 kCeiling = 44, kHighStall = 48, kBaseTop = 52, kBaseStall = 56;
    const u32 kHighTop = 60, kTopCap = 64, kBaseCruise = 68;
    const s32 ceiling = mem_r32s(definition + kCeiling);
    const s32 highStall = mem_r32s(definition + kHighStall), baseTop = mem_r32s(definition + kBaseTop);
    const s32 baseStall = mem_r32s(definition + kBaseStall), highTop = mem_r32s(definition + kHighTop);
    const s32 topCap = mem_r32s(definition + kTopCap), baseCruise = mem_r32s(definition + kBaseCruise);
    s32 height = altitude >> 12;
    if (height > 0) height = 0;
    if (height < ceiling) height = ceiling;
    /* (a zero or overflowing division: that division's last result, logged) */
    static s32 s_last_div[3];
    s32 divide(s32 numerator, s32 divisor, u32 zero, u32 overflow, u32 which) {
        if (!divisor) { unported(zero, "flight envelope division by zero"); return s_last_div[which]; }
        if (divisor == -1 && ((u32)(numerator)) == 0x80000000u) {
            unported(overflow, "flight envelope division overflow");
            return s_last_div[which];
        }
        return s_last_div[which] = ((s32)(wrap_div(numerator, divisor).lo));
    }
    const s32 descent = divide(wrap_neg(scaled(wrap_sub(height, ceiling), 14)), ceiling,
                              0x8006EAE4u, 0x8006EAFCu, 0);
    const s32 topDelta = wrap_sub(highTop, baseTop);
    const s32 ascent = divide(scaled(height, 14), ceiling, 0x8006EB2Cu, 0x8006EB44u, 1);
    const s32 stallDelta = wrap_sub(highStall, baseStall) >> 2;
    const s32 liftBias = wrap_mul(stallDelta, ascent) >> 12;
    const s32 stallWave = wrap_mul(sine(ascent), stallDelta) >> 14;
    const s32 stallSpeed = wrap_sub(wrap_add(liftBias, baseStall), stallWave);
    s32 topSpeed = wrap_add(wrap_add(wrap_mul(topDelta, descent) >> 14, baseTop),
        wrap_mul(sine(wrap_mul(5, descent) >> 2), topDelta >> 2) >> 13);
    const s32 cap = wrap_add(wrap_sub(stallSpeed, baseStall), topCap);
    if (cap < topSpeed) topSpeed = cap;
    const s32 quarter = ceiling >> 2;
    const s32 fade = divide(scaled(wrap_sub(height, wrap_sub(ceiling, quarter)), 12),
                           quarter, 0x8006EBECu, 0x8006EC04u, 2);
    const s32 cruiseDelta = wrap_sub(wrap_add(highStall, baseTop) >> 1, baseCruise) >> 2;
    const s32 cruiseSpeed = wrap_add(wrap_mul(cruiseDelta, ascent) >> 12, baseCruise);
    mem_w32(stallOut, ((u32)(stallSpeed)));
    mem_w32(topOut, ((u32)(topSpeed)));
    mem_w32(cruiseOut, ((u32)(cruiseSpeed)));
    s32 lift = wrap_sub(4096, fade);
    if (lift > 4096) lift = 4096;
    return lift < 0 ? 0 : lift;
}

/* 8006EC70 */
s32 speed_limits(s32 altitude, u32 stallOut, u32 cruiseOut, u32 topOut)
{
    
    const s32 kCeiling = -50000;
    s32 height = altitude >> 12;
    if (height > 0) height = 0;
    if (height < kCeiling) height = kCeiling;
    const s32 ascent = (height * 16384) / kCeiling;
    const s32 descent = (-16384 * (height - kCeiling)) / kCeiling;
    const s32 stallWave = 47104 * sine(ascent);
    s32 topSpeed = ((28672 * descent) >> 14) + 335872
        + ((7168 * sine((5 * descent) >> 2)) >> 13);
    const s32 cap = ((47104 * ascent) >> 12) + 356352 - (stallWave >> 14);
    if (cap < topSpeed) topSpeed = cap;
    mem_w32(stallOut, ((u32)(((47104 * ascent) >> 12) + 53248 - (stallWave >> 14))));
    mem_w32(topOut, ((u32)(topSpeed)));
    mem_w32(cruiseOut, ((u32)(((41472 * ascent) >> 12) + 122880)));
    const s32 power = 4096 - ((height + 37500) * 4096) / -12500;
    return power > 4096 ? 4096 : power;
}
