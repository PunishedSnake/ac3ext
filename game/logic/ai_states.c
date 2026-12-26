/*
 * ai_states.c - translated from upstream AC3-decomp engine/sim/game/ai_states.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "logic/dogfight.h"

#define K_GHOST_TRACK (0x800C71A0u)

#define K_GHOST_LIVE (0x800C77A0u)

static u32 ai_rec(u32 i)
{ return mem_r32(G_AI_INFO) + 184 * i; }

static u32 srec(u32 i)
{ return mem_r32(G_SLOT_RECORDS) + 64 * i; }

static u32 limits(u32 i)
{ return mem_r32(srec(i) + 20); }

static u32 sflag(u32 i)
{ return G_SLOT_FLAGS + 4 * i; }

static bool flying(u32 e)
{ return (~mem_r32(e) & 0xC000u) == 0; }

static s32 mission(void)
{ return mem_r16s(mem_r32(G_SCENE) + 908); }

static bool sea_mission(s32 mi)
{ return mi == 32 || mi == 47 || mi == 53; }

static s32 absv(s32 v)
{ return v < 0 ? -v : v; }

static s32 sin_at(s32 i)
{ return mem_r16s(G_SIN_COS + 2 * ((u32)(i & 0x3FFF))); }

static s32 cos_at(s32 i)
{ return mem_r16s(G_SIN_COS + 0x2000 + 2 * ((u32)(i & 0x3FFF))); }

static void set_bits(u32 a, u32 bits)
{ mem_w32(a, mem_r32(a) | bits); }

static void spill(u32 at, u32 value)
{ mem_w32(at, value); }

static void zero_turns(u32 a)
{
    mem_w16(a + 128, 0);
    mem_w16(a + 130, 0);
    mem_w16(a + 132, 0);
}

static s32 angle_diff(s32 d)
{
    u32 v = ((u32)(d)) & 0x3FFFu;
    if (v >= 0x2000u) v |= 0xC000u;
    return ((s16)(v));
}

/* 8004701C */
void ai_states(void)
{
    
    GUEST_FRAME(f, 40);
    for (u32 i = 2; i < 32; ++i) {
        const u32 e = slot(i);
        const u32 a = ai_rec(i);
        if (!flying(e) || mem_r8(a + 28) == 6) continue;
        u32 st = mem_r8(a + 98);
        if (st != mem_r8(a + 99)) {
            const u32 flags = mem_r32(a);
            const u32 next = mem_r8(a + 99);
            mem_w8(a + 100, 0);
            mem_w16(a + 102, 0);
            mem_w32(a, flags & ~0x400000u);
            mem_w8(a + 98, next);
            mem_w16(e + 48, 0);
            mem_w16(e + 50, 0);
            mem_w16(e + 52, 0);
            st = mem_r8(a + 98);
        }
        const u32 r = srec(i);
        switch (st) {
        case 0: st_level(i); break;
        case 4: {
            if (mem_r32(mem_r32(r + 20)) == 1) {
                st_approach(i);
                break;
            }
            const s32 mi = mission();
            if ((mem_r8(a + 60) != 3 && !mem_r8(mem_r32(r + 24))) || sea_mission(mi))
                st_fly_to(i);
            else
                st_track(i);
            break;
        }
        case 5: {
            const u32 k = mem_r32(mem_r32(r + 20));
            if (k == 1) st_approach(i);
            else if (k == 3) st_climb_to(i);
            else st_turn_toward(i);
            break;
        }
        case 6: st_approach(i); break;
        case 7: st_formation(i); break;
        case 8: st_scripted(i); break;
        case 9: st_attack_turn(i); break;
        case 10: st_loop(i); break;
        case 11: st_half_loop(i); break;
        case 12: st_break(i); break;
        case 13: st_roll_away(i); break;
        case 14: st_roll_drop(i); break;
        case 15: case 16: case 17: st_split(i); break;
        case 25: st_circle(i); break;
        case 26: st_fall(i); break;
        case 27: st_ghost(i); break;
        case 30: st_level_band(i); break;
        case 31: st_turn_back(i); break;
        case 40: st_explode(i); break;
        case 41: st_crash_smoke(i); break;
        case 42: st_crash_spin(i); break;
        case 43: st_crash_dive(i); break;
        case 50: st_park(i); break;
        case 51: st_taxi(i); break;
        case 52: st_takeoff(i); break;
        default: break;
        }
        const u32 next = mem_r8(a + 99);
        mem_w16(a + 102, mem_r16(a + 102) + 1u);
        if (next == 255) {
            const u32 v = mem_r8(a + 99);
            set_bits(a, 0x400000u);
            mem_w8(a + 98, v);
            mem_w16(e + 48, 0);
            mem_w16(e + 50, 0);
            mem_w16(e + 52, 0);
        }
    }
    for (u32 i = 2; i < 32; ++i)
        if (flying(slot(i)) && mem_r8(ai_rec(i) + 28) != 6) ai_steer(i);
    for (u32 i = 2; i < 32; ++i)
        if (flying(slot(i)) && mem_r8(ai_rec(i) + 28) != 6) ai_speed(i);
}

static void end_or_restart(u32 a, u32 ph, u32 last)
{
    if (ph == last)
        mem_w8(a + 99, 255);
    else
        mem_w8(a + 100, 0);
}

/* 80049E28 */
void st_level(u32 i)
{
    
    GUEST_FRAME(f, 32);
    const u32 a = ai_rec(i);
    const u32 ph = mem_r8(a + 100);
    if (ph == 1) return;
    if (ph >= 2) {
        end_or_restart(a, ph, 2);
        return;
    }
    if (!turn_level(i)) mem_w8(a + 100, 1);
}

/* 8004960C */
void st_track(u32 i)
{
    
    GUEST_FRAME(f, 32);
    set_bits(sflag(i), 0x20u);
    const u32 a = ai_rec(i);
    turn_toward(i, a + 140, mem_r16(a + 156), FRAME_AT(f, 0x10));
}

/* 8004966C */
void st_fly_to(u32 i)
{
    
    GUEST_FRAME(f, 72);
    const u32 e = slot(i);
    set_bits(sflag(i), 0x20u);
    const u32 a = ai_rec(i);
    switch (mem_r8(a + 100)) {
    case 0: {
        const s32 gx = mem_r32s(a + 104) >> 12, gz = mem_r32s(a + 112) >> 12;
        mem_w32(FRAME_AT(f, 0x10), ((u32)(gx)));
        mem_w32(FRAME_AT(f, 0x18), ((u32)(gz)));
        const s32 d = absv(mem_r32s(e + 12) - ratan2(gx, gz));
        mem_w8(a + 100, d < 1025 ? 2 : 1);
        break;
    }
    case 1: {
        const u32 goal = FRAME_AT(f, 0x10), local = FRAME_AT(f, 0x20), out = FRAME_AT(f, 0x30);
        mem_w32(goal, mem_r32(a + 104));
        mem_w32(goal + 4, mem_r32(e + 12));
        mem_w32(goal + 8, mem_r32(a + 112));
        to_local(e + 8, goal, local);
        const s32 len = ((s16)(off_axis_angle(local)));
        turn_toward(i, local, ((u32)(len)), out);
        if (absv(mem_r16s(out)) < 16 && absv(mem_r16s(out + 2)) < 16) mem_w8(a + 100, 2);
        break;
    }
    case 2:
        if (!turn_level(i)) mem_w8(a + 100, 3);
        break;
    case 3:
        climb_toward(i, a + 104);
        if (absv(mem_r32s(e + 12) - mem_r32s(a + 108)) <= 0x7FFFF) mem_w8(a + 100, 4);
        break;
    case 4: mem_w8(a + 99, 255); break;
    default: mem_w8(a + 100, 0); break;
    }
}

/* 80049A1C */
void st_turn_toward(u32 i)
{
    
    GUEST_FRAME(f, 32);
    set_bits(sflag(i), 0x20u);
    const u32 a = ai_rec(i);
    const u32 ph = mem_r8(a + 100);
    if (ph == 1) {
        turn_toward(i, a + 140, mem_r16(a + 156), FRAME_AT(f, 0x10));
        return;
    }
    if (ph >= 2) {
        if (ph == 2) {
            if (!turn_level(i)) mem_w8(a + 100, 3);
        } else {
            end_or_restart(a, ph, 3);
        }
        return;
    }
    mem_w8(a + 100, 1);
}

/* 80049F38 */
void st_attack_turn(u32 i)
{
    
    GUEST_FRAME(f, 32);
    set_bits(sflag(i), 0x20u);
    const u32 a = ai_rec(i);
    const u32 ph = mem_r8(a + 100);
    mem_w8(a + 97, 1);
    if (ph == 1) {
        turn_toward(i, a + 140, mem_r16(a + 156), FRAME_AT(f, 0x10));
        return;
    }
    if (ph >= 2) {
        if (ph == 2) {
            if (!turn_level(i)) mem_w8(a + 100, 3);
        } else {
            end_or_restart(a, ph, 3);
        }
        return;
    }
    mem_w8(a + 100, 1);
}

/* 80049C4C */
void st_climb_to(u32 i)
{
    
    GUEST_FRAME(f, 32);
    const u32 e = slot(i);
    const u32 fp = limits(i);
    set_bits(sflag(i), 0x20u);
    const u32 a = ai_rec(i);
    const u32 ph = mem_r8(a + 100);
    if (ph == 1) {
        const s32 h = ratan2((mem_r32s(a + 104) - mem_r32s(e + 8)) >> 12, (mem_r32s(a + 112) - mem_r32s(e + 16)) >> 12);
        const u32 yaw = mem_r16(e + 26);
        const s32 d = angle_diff(h - ((s32)(yaw)));
        const s32 rate = mem_r16s(fp + 30);
        if (absv(d) < rate) mem_w16(e + 26, yaw + ((u32)(d)));
        else if (d > 0) mem_w16(e + 26, yaw + ((u32)(rate)));
        else if (d < 0) mem_w16(e + 26, yaw - ((u32)(rate)));
        const s32 y = mem_r32s(e + 12);
        const s32 dy = mem_r32s(a + 108) - y;
        if (dy < 20481) mem_w32(e + 12, dy >= -20480 ? mem_r32(a + 108) : ((u32)(y - 20480)));
        else mem_w32(e + 12, ((u32)(y + 20480)));
        return;
    }
    if (ph >= 2) {
        if (ph == 2) {
            if (!turn_level(i)) mem_w8(a + 100, 0);
        } else if (ph == 3) {
            if (!turn_level(i)) mem_w8(a + 99, 255);
            mem_w8(a + 100, 0);
        } else {
            mem_w8(a + 100, 0);
        }
        return;
    }
    mem_w16(e + 52, 0);
    mem_w16(e + 50, 0);
    mem_w16(e + 48, 0);
    mem_w16(a + 132, 0);
    mem_w16(a + 130, 0);
    mem_w16(a + 128, 0);
    mem_w8(a + 100, 1);
}

/* 80049AF8 */
void st_approach(u32 i)
{
    
    GUEST_FRAME(f, 32);
    const u32 e = slot(i);
    set_bits(sflag(i), 0x20u);
    const u32 a = ai_rec(i);
    switch (mem_r8(a + 100)) {
    case 0: if (!turn_level(i)) mem_w8(a + 100, 1); break;
    case 1: if (!heading_toward(i, a + 104)) mem_w8(a + 100, 2); break;
    case 2: if (!turn_level(i)) mem_w8(a + 100, 3); break;
    case 3:
        climb_toward(i, a + 104);
        if (absv(mem_r32s(e + 12) - mem_r32s(a + 108)) <= 0x3FFFF) mem_w8(a + 100, 0);
        break;
    case 4: if (!turn_level(i)) mem_w8(a + 99, 255); break;
    default: mem_w8(a + 100, 0); break;
    }
}

/* 8004986C */
void st_formation(u32 i)
{
    
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    const u32 t = slot(mem_r8(a + 63));
    set_bits(sflag(i), 0x20u);
    const u32 ph = mem_r8(a + 100);
    if (ph == 1) {
        for (size_t _i1 = 0; _i1 < 3; ++_i1) { const u32 k = ((const u32[]){24u, 28u, 26u})[_i1]; 
            s32 d = ((s32)((mem_r16(t + k) - mem_r16(e + k)) & 0x3FFFu));
            if (d >= 0x2001) d -= 0x4000;
            mem_w16(e + k, mem_r16(e + k) + ((u32)(d / 4)));
         }
        for (u32 k = 0; k < 12; k += 4) {
            const s32 p = mem_r32s(e + 8 + k);
            mem_w32(e + 8 + k, ((u32)(p + ((mem_r32s(a + 104 + k) - p) >> 8))));
        }
        return;
    }
    if (ph >= 2) end_or_restart(a, ph, 2);
    else mem_w8(a + 100, 1);
}

/* 80049EC4 */
void st_scripted(u32 i)
{
    
    const u32 a = ai_rec(i);
    const u32 ph = mem_r8(a + 100);
    if (ph == 1) return;
    if (ph >= 2) end_or_restart(a, ph, 2);
    else mem_w8(a + 100, 1);
}

/* 8004A2D8 */
void st_loop(u32 i)
{
    
    GUEST_FRAME(f, 32);
    const u32 a = ai_rec(i);
    const u32 ph = mem_r8(a + 100);
    if (ph == 1) {
        if (!mem_r16(a + 128)) mem_w8(a + 100, 2);
        return;
    }
    if (ph >= 2) {
        end_or_restart(a, ph, 2);
        return;
    }
    if (!turn_level(i)) {
        mem_w8(a + 100, 1);
        mem_w16(a + 128, 0x4000);
    }
}

/* 8004A394 */
void st_half_loop(u32 i)
{
    
    GUEST_FRAME(f, 32);
    const u32 a = ai_rec(i);
    const u32 ph = mem_r8(a + 100);
    if (ph == 1) {
        if (!mem_r16(a + 128)) mem_w8(a + 100, 2);
        return;
    }
    if (ph >= 2) {
        if (ph == 2) {
            if (!turn_level(i)) mem_w8(a + 100, 3);
        } else {
            end_or_restart(a, ph, 3);
        }
        return;
    }
    if (!turn_level(i)) {
        mem_w8(a + 100, 1);
        mem_w16(a + 128, 0x2000);
    }
}

/* 8004A678 */
void st_break(u32 i)
{
    
    const u32 a = ai_rec(i);
    const bool novice = mem_r8(mem_r32(srec(i) + 24)) < 2;
    const u32 ph = mem_r8(a + 100);
    if (novice || sea_mission(mission())) {
        if (ph == 2 || ph == 0) {
            if (ph == 0) {
                mem_w16(a + 130, 0);
                mem_w16(a + 128, 0);
                mem_w8(a + 100, 2);
                mem_w16(a + 132, mem_r16(a + 124));
            }
            if (!mem_r16(a + 132)) {
                mem_w8(a + 100, 3);
                mem_w16(a + 128, mem_r16(a + 120));
            }
            return;
        }
        if (ph == 1) {
            mem_w8(a + 100, 0);
            return;
        }
        if (ph != 3) {
            if (ph == 4) mem_w8(a + 99, 255);
            else mem_w8(a + 100, 0);
            return;
        }
        if (!mem_r16(a + 128)) mem_w8(a + 100, 4);
        return;
    }
    if (ph != 1) {
        if (ph >= 2) {
            if (ph == 4) mem_w8(a + 99, 255);
            else mem_w8(a + 100, 0);
            return;
        }
        mem_w32(a + 128, mem_r32(a + 120));
        mem_w32(a + 132, mem_r32(a + 124));
        mem_w8(a + 100, 1);
    }
    if (mem_r16(a + 128)) return;
    if (!mem_r16(a + 132)) mem_w8(a + 100, 4);
}

static u32 roll_to_centre(u32 e)
{
    const s32 z = mem_r32s(e + 16);
    if (z > 0) return ((u32)(-16384 - mem_r16(e + 28)));
    if (z < 0) return ((u32)(0x4000 - mem_r16(e + 28)));
    return (mem_r32(e + 8) & 1u) ? ((u32)(-16384)) : 0x4000u;
}

/* 8004A474 */
void st_roll_away(u32 i)
{
    
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    const u32 ph = mem_r8(a + 100);
    if (ph >= 2) {
        end_or_restart(a, ph, 2);
        return;
    }
    if (ph == 0) {
        mem_w16(a + 132, roll_to_centre(e));
        mem_w8(a + 100, 1);
    }
    if (!mem_r16(a + 132)) mem_w8(a + 100, 2);
}

/* 8004A56C */
void st_roll_drop(u32 i)
{
    
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    const u32 ph = mem_r8(a + 100);
    if (ph >= 2) {
        end_or_restart(a, ph, 2);
        return;
    }
    if (ph == 0) {
        mem_w16(a + 132, roll_to_centre(e));
        mem_w8(a + 100, 1);
    }
    mem_w32(e + 36, ((u32)(-86016)));
    set_bits(e + 84, 0x200000u);
    if (!mem_r16(a + 132)) {
        mem_w32(e + 36, 0);
        mem_w8(a + 100, 2);
    }
}

/* 8004A7E8 */
void st_split(u32 i)
{
    
    GUEST_FRAME(f, 32);
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    const u32 fp = limits(i);
    switch (mem_r8(a + 100)) {
    case 0:
        mem_w8(a + 97, 0);
        if (!turn_level(i)) {
            mem_w8(a + 97, 9);
            mem_w32(e + 40, 0);
            mem_w32(e + 36, 0);
            mem_w32(e + 32, 0);
            mem_w8(a + 100, 1);
            mem_w16(a + 132, mem_r16(a + 124));
        }
        break;
    case 1:
        if (!mem_r16(a + 132)) mem_w8(a + 100, 2);
        break;
    case 2: {
        const s32 vx = mem_r32s(e + 56);
        if (absv(vx) > 40960) mem_w32(e + 56, ((u32)(vx >> 1)));
        const s32 vz = mem_r32s(e + 64);
        if (absv(vz) > 40960) mem_w32(e + 64, ((u32)(vz >> 1)));
        s32 step = 2 * mem_r16s(fp + 26);
        if (mem_r16s(a + 120) < step) step = mem_r16s(a + 120);
        mem_w16(e + 24, mem_r16(e + 24) + ((u32)(step)));
        const u32 left = mem_r16(a + 120) - ((u32)(step));
        mem_w16(a + 120, left);
        if (!(left & 0xFFFFu)) mem_w8(a + 100, 3);
        break;
    }
    case 3: {
        mem_w8(a + 97, 10);
        const s32 p = mem_r16s(e + 24);
        if (p <= 0 || absv(mem_r16s(e + 28)) >= 4096) {
            if (mem_r16s(e + 24) >= -4095) mem_w16(e + 24, mem_r16(e + 24) - mem_r16(fp + 26));
        } else if (mem_r16s(fp + 26) < p) {
            mem_w16(e + 24, mem_r16(e + 24) - mem_r16(fp + 26));
        }
        if (mem_r32s(e + 40) >= mem_r32s(fp + 12)) {
            if (!mem_r16(a + 122) && turn_level(i)) return;
            mem_w8(a + 100, 4);
        }
        break;
    }
    case 4: mem_w8(a + 99, 255); break;
    default: mem_w8(a + 100, 0); break;
    }
}

/* 8004AA3C */
void st_circle(u32 i)
{
    
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    s32 period = 7200, sink = 0x4000;
    if (mem_r16(mem_r32(G_SCENE) + 908) == 26) {
        period = 2700;
        sink = 20480;
    }
    const u32 ph = mem_r8(a + 100);
    mem_w8(a + 97, 9);
    if (ph == 1) {
        const s32 k = wrap_div(mem_r16s(a + 102) << 15, period).lo & 0x3FFF;
        const s32 z = -212025344 - (cos_at(k) << 11);
        mem_w32(e + 8, ((u32)(-37879808 - (sin_at(k) << 11))));
        mem_w32(e + 16, ((u32)(z)));
        const s32 t = mem_r16s(a + 102);
        if (t != period) {
            mem_w32(e + 12, ((u32)(-10903552 - sink * (period - t))));
        } else {
            mem_w32(e + 12, ((u32)(-10903552)));
            mem_w8(a + 100, 2);
        }
        mem_w16(e + 26, ((u32)(k - 4096)));
        const s32 left = period - mem_r16s(a + 102);
        if (left < mem_r16s(e + 28)) mem_w16(e + 28, ((u32)(left)));
        return;
    }
    if (ph >= 2) {
        if (ph == 2) {
            const s32 y = mem_r32s(e + 12);
            const s32 run = 304 - (mem_r16s(a + 102) - period);
            mem_w32(e + 8, mem_r32(e + 8) - ((u32)(run << 9)));
            if (y > -4612096) mem_w32(e + 12, ((u32)(-4612096)));
            else if (y < -4612096) mem_w32(e + 12, ((u32)(y + 0x8000)));
            mem_w32(e + 16, ((u32)(-245579776)));
            if (!run) mem_w8(a + 100, 3);
        } else if (ph != 3) {
            mem_w8(a + 100, 0);
        }
        return;
    }
    mem_w32(e + 8, ((u32)(-37879808)));
    mem_w32(e + 16, ((u32)(-245579776)));
    mem_w16(e + 24, 0);
    mem_w16(e + 26, 0);
    mem_w16(e + 28, 1024);
    for (size_t _i2 = 0; _i2 < 6; ++_i2) { const u32 k = ((const u32[]){56u, 60u, 64u, 32u, 36u, 40u})[_i2]; mem_w32(e + k, 0); }
    mem_w32(e + 12, ((u32)(-10903552 - sink * period)));
    mem_w8(a + 100, 1);
}

/* 8004AC90 */
void st_fall(u32 i)
{
    
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    const u32 fp = limits(i);
    const u32 ph = mem_r8(a + 100);
    mem_w8(a + 97, 9);
    if (ph == 1) {
        const s32 vy = mem_r32s(e + 60);
        if (-mem_r32s(fp + 4) < vy) mem_w32(e + 60, ((u32)(vy - mem_r32s(fp + 16))));
        if (mem_r32s(e + 12) < -419430400) mem_w8(a + 100, 2);
        return;
    }
    if (ph >= 2) {
        if (ph == 2) mem_w32(e + 60, 0);
        else end_or_restart(a, ph, 3);
        return;
    }
    for (size_t _i3 = 0; _i3 < 6; ++_i3) { const u32 k = ((const u32[]){56u, 60u, 64u, 32u, 36u, 40u})[_i3]; mem_w32(e + k, 0); }
    mem_w8(a + 100, 1);
}

/* 8004AD98 */
void st_ghost(u32 i)
{
    
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    const u32 pl = slot(0);
    const u32 ph = mem_r8(a + 100);
    mem_w8(a + 97, 9);
    if (ph == 1) {
        const u32 k = mem_r32(mem_r32(G_SCENE) + 36) & 0x3Fu;
        const u32 rec = K_GHOST_TRACK + 24 * k;
        for (u32 w = 0; w < 24; w += 4) mem_w32(e + 8 + w, mem_r32(rec + w));
        if (!mem_r8(K_GHOST_LIVE + k)) mem_w16(e + 78, 0);
        for (u32 w = 0; w < 24; w += 4) mem_w32(rec + w, mem_r32(pl + 8 + w));
        mem_w8(K_GHOST_LIVE + k, mem_r16s(pl + 78) > 0 ? 1 : 0);
        for (u32 w = 0; w < 16; w += 4) mem_w32(e + 56 + w, mem_r32(pl + 56 + w));
        return;
    }
    if (ph >= 2) {
        end_or_restart(a, ph, 2);
        return;
    }
    for (u32 k = 0; k < 64; ++k) {
        const u32 rec = K_GHOST_TRACK + 24 * k;
        const u32 back = 64 - k;
        mem_w32(rec, mem_r32(pl + 8) - mem_r32(pl + 56) * back);
        mem_w32(rec + 4, mem_r32(pl + 12) - mem_r32(pl + 60) * back);
        mem_w32(rec + 8, mem_r32(pl + 16) - mem_r32(pl + 64) * back);
        mem_w32(rec + 16, mem_r32(pl + 24));
        mem_w32(rec + 20, mem_r32(pl + 28));
        mem_w8(K_GHOST_LIVE + k, 1);
    }
    mem_w8(a + 100, 1);
}

/* 8004AFAC */
void st_level_band(u32 i)
{
    
    GUEST_FRAME(f, 56);
    spill(FRAME_AT(f, 0x20), i);
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    const u32 sk = mem_r32(srec(i) + 24);
    const u32 ph = mem_r8(a + 100);
    const s32 bottom = mem_r32s(sk + 8), top = mem_r32s(sk + 4);
    if (ph == 1) {
        const s32 y = mem_r32s(e + 12);
        const u32 goal = FRAME_AT(f, 0x10);
        if (bottom < y || y < top) {
            mem_w32(goal + 8, 0);
            mem_w32(goal, 0);
            mem_w32(goal + 4, ((u32)(bottom < y ? top : bottom)));
            climb_toward(i, goal);
            return;
        }
        mem_w8(a + 100, 2);
        return;
    }
    if (ph >= 2) {
        end_or_restart(a, ph, 2);
        return;
    }
    if (level_off(i)) return;
    const s32 y = mem_r32s(e + 12);
    mem_w8(a + 100, (bottom < y || y < top) ? 1 : 2);
}

/* 8004B108 */
void st_turn_back(u32 i)
{
    
    GUEST_FRAME(f, 48);
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    const u32 ph = mem_r8(a + 100);
    if (ph == 1) {
        if (!mem_r16(a + 132)) {
            mem_w8(a + 100, 2);
            mem_w16(a + 128, mem_r16(a + 120));
        }
        mem_w8(a + 97, 2);
        return;
    }
    if (ph == 0) {
        s32 x = mem_r32s(e + 8) >> 12, z = mem_r32s(e + 16) >> 12;
        if (sea_mission(mission())) {
            x += 57344;
            z += 0x2000;
        }
        mem_w32(FRAME_AT(f, 0x10), ((u32)(x)));
        mem_w32(FRAME_AT(f, 0x18), ((u32)(z)));
        const s32 d = angle_diff(ratan2(x, z) - mem_r16(e + 26) - 0x2000);
        mem_w16(a + 120, ((u32)(d)));
        mem_w16(a + 130, 0);
        mem_w16(a + 128, 0);
        if (d > 0) mem_w16(a + 132, ((u32)(4096 - mem_r16(e + 28))));
        else if (d < 0) mem_w16(a + 132, ((u32)(-4096 - mem_r16(e + 28))));
        else mem_w16(a + 132, 0);
        const u32 r = mem_r16(a + 132) & 0x3FFFu;
        mem_w16(a + 132, r);
        if (r >= 0x2000u) mem_w16(a + 132, r - 0x4000u);
        mem_w8(a + 100, 1);
        mem_w8(a + 97, 2);
        return;
    }
    if (ph == 2) {
        mem_w8(a + 97, 2);
        if (!mem_r16(a + 128)) {
            mem_w8(a + 100, 3);
            mem_w8(a + 97, 0);
        }
    } else if (ph == 3) {
        mem_w8(a + 97, 0);
        mem_w8(a + 99, 255);
    } else {
        mem_w8(a + 100, 0);
    }
}

/* 8004B308 */
void st_explode(u32 i)
{
    
    GUEST_FRAME(f, 24);
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    const u32 ph = mem_r8(a + 100);
    if (ph == 1) {
        mem_w8(a + 100, 2);
    } else if (ph >= 2) {
        if (ph == 2) entity_destroy(i);
        else mem_w8(a + 100, 0);
    } else {
        mem_w8(a + 100, 1);
        explosion_fall(e + 8, e + 56, mem_r16s(e + 72) == 44 ? 1 : 0);
    }
}

/* 8004B3C8 */
void st_crash_smoke(u32 i)
{
    
    GUEST_FRAME(f, 40);
    spill(FRAME_AT(f, 0x10), i);
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    const u32 ph = mem_r8(a + 100);
    if (ph == 1) {
        smoke(e + 8, e + 56, mem_r16(a + 102), 1);
        if (mem_r16s(a + 102) >= ((s32)((mem_r32(e + 8) & 0x1Fu) + 16))) {
            explosion_fall(e + 8, e + 56, 0);
            sound_at(27, e + 8, 0);
            mem_w8(a + 100, 2);
        }
    } else if (ph >= 2) {
        if (ph == 2) entity_destroy(i);
        else mem_w8(a + 100, 0);
    } else {
        mem_w8(a + 100, 1);
    }
}

/* 8004B4D8 */
void st_crash_spin(u32 i)
{
    
    GUEST_FRAME(f, 32);
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    const u32 ph = mem_r8(a + 100);
    if (ph == 1) {
        mem_w32(e + 60, mem_r32(e + 60) + 1024);
        set_bits(e + 84, 0x800000u);
        smoke(e + 8, e + 56, mem_r16(a + 102), 0);
        const s32 floor = sea_mission(mission()) ? 0 : -8388608;
        if (floor < mem_r32s(e + 12)) {
            explosion_fall(e + 8, e + 56, 0);
            sound_at(27, e + 8, 0);
            mem_w8(a + 100, 2);
        }
        return;
    }
    if (ph >= 2) {
        if (ph == 2) entity_destroy(i);
        else mem_w8(a + 100, 0);
        return;
    }
    for (size_t _i4 = 0; _i4 < 6; ++_i4) { const u32 k = ((const u32[]){132u, 130u, 128u, 8u, 6u, 4u})[_i4]; mem_w16(a + k, 0); }
    const u32 q = mem_r32(e + 84);
    mem_w32(e + 40, 0);
    mem_w32(e + 36, 0);
    mem_w32(e + 32, 0);
    mem_w16(e + 48, 0);
    mem_w16(e + 50, 0);
    mem_w16(e + 52, 0);
    mem_w32(e + 84, q | 0x800000u);
    const s32 r = ((s16)(lib_rand()));
    switch (mem_r32(mem_r32(G_WORLD) + 12) & 3u) {
    case 0: mem_w16(e + 52, ((u32)((r & 0x3FF) - 512))); break;
    case 1: mem_w16(e + 50, ((u32)((r & 0xFF) - 128))); break;
    case 2: mem_w16(e + 48, ((u32)((r & 0xFF) - 128))); break;
    default: mem_w16(e + 48, ((u32)(-16))); break;
    }
    mem_w8(a + 100, 1);
}

/* 8004B6E4 */
void st_crash_dive(u32 i)
{
    
    GUEST_FRAME(f, 40);
    spill(FRAME_AT(f, 0x10), i);
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    const u32 ph = mem_r8(a + 100);
    if (ph != 1) {
        if (ph >= 2) {
            if (ph == 2) entity_destroy(i);
            else mem_w8(a + 100, 0);
            return;
        }
        for (size_t _i5 = 0; _i5 < 6; ++_i5) { const u32 k = ((const u32[]){132u, 130u, 128u, 8u, 6u, 4u})[_i5]; mem_w16(a + k, 0); }
        mem_w32(e + 40, 0);
        mem_w32(e + 36, 0);
        mem_w32(e + 32, 0);
        mem_w8(a + 100, 1);
        return;
    }
    const s32 roll = mem_r16s(e + 28);
    const u32 roll_u = mem_r16(e + 28);
    if (roll >= 0 && roll_u < 0x400u) {
        mem_w16(e + 28, roll_u + 4);
    } else if (roll < 0 && roll >= -1023) {
        mem_w16(e + 28, roll_u - 4);
    } else {
        const s32 pitch = mem_r16s(e + 24);
        if (pitch >= -2047 && pitch < 0x800) mem_w16(e + 24, mem_r16(e + 24) - 4u);
    }
    const u32 vy = mem_r32(e + 60) + 669;
    set_bits(e + 84, 0x800000u);
    mem_w32(e + 60, vy);
    smoke(e + 8, e + 56, mem_r16(a + 102), 0);
    if (mem_r32s(e + 12) > -8388608) {
        explosion_fall(e + 8, e + 56, 0);
        sound_at(27, e + 8, 0);
        mem_w8(a + 100, 2);
    }
}

/* 8004A018 */
void st_park(u32 i)
{
    
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    const u32 ph = mem_r8(a + 100);
    if (ph == 1) return;
    if (ph >= 2) {
        end_or_restart(a, ph, 2);
        return;
    }
    mem_w8(a + 100, 1);
    for (size_t _i6 = 0; _i6 < 6; ++_i6) { const u32 k = ((const u32[]){56u, 60u, 64u, 32u, 36u, 40u})[_i6]; mem_w32(e + k, 0); }
    zero_turns(a);
}

/* 8004A0C0 */
void st_taxi(u32 i)
{
    
    GUEST_FRAME(f, 32);
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    const u32 ph = mem_r8(a + 100);
    if (ph == 1) {
        const s32 h = ratan2((mem_r32s(a + 104) - mem_r32s(e + 8)) >> 12, (mem_r32s(a + 112) - mem_r32s(e + 16)) >> 12);
        const u32 yaw = mem_r16(e + 26);
        const s32 d = angle_diff(h - ((s32)(yaw)));
        u32 ny;
        if (d >= 65) ny = yaw + 64;
        else if (d >= -64) ny = yaw + ((u32)(d));
        else ny = yaw - 64;
        mem_w16(e + 26, ny);
        if (!d) mem_w8(a + 100, 2);
        return;
    }
    if (ph >= 2) {
        if (ph == 2) {
            const u32 yaw = mem_r16(e + 26) & 0x3FFFu;
            const s32 x = mem_r32s(e + 8) + ((5 * sin_at(((s32)(yaw)))) >> 2);
            const s32 z0 = mem_r32s(e + 16);
            const s32 dz = (5 * cos_at(((s32)(yaw)))) >> 2;
            mem_w32(e + 8, ((u32)(x)));
            const s32 z = z0 + dz;
            mem_w32(e + 16, ((u32)(z)));
            const s32 gx = mem_r32s(a + 104);
            if (absv((gx - x) >> 12) < 5 && absv((mem_r32s(a + 112) - z) >> 12) < 5) {
                mem_w32(e + 8, ((u32)(gx)));
                mem_w32(e + 16, mem_r32(a + 112));
                mem_w8(a + 100, 3);
            }
        } else {
            end_or_restart(a, ph, 3);
        }
        return;
    }
    mem_w8(a + 100, 1);
    for (size_t _i7 = 0; _i7 < 6; ++_i7) { const u32 k = ((const u32[]){56u, 60u, 64u, 32u, 36u, 40u})[_i7]; mem_w32(e + k, 0); }
    zero_turns(a);
}

/* 8004B88C */
void st_takeoff(u32 i)
{
    
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    const u32 fp = limits(i);
    const u32 ph = mem_r8(a + 100);
    if (ph == 1) {
        const u32 v = mem_r32(e + 40) + mem_r32(a + 20);
        mem_w32(e + 40, v);
        if (((s32)(v)) >= mem_r32s(fp + 12)) {
            mem_w8(a + 100, 2);
            mem_w16(a + 128, 1024);
        }
    } else if (ph >= 2) {
        if (ph == 2) {
            if (mem_r32s(e + 12) < mem_r32s(mem_r32(srec(i) + 24) + 8)) mem_w8(a + 100, 3);
        } else if (ph == 3) {
            mem_w8(a + 99, 255);
        } else {
            mem_w8(a + 100, 0);
        }
    } else {
        for (size_t _i8 = 0; _i8 < 6; ++_i8) { const u32 k = ((const u32[]){64u, 60u, 56u, 40u, 36u, 32u})[_i8]; mem_w32(e + k, 0); }
        const s32 top = mem_r32s(fp + 12);
        const s32 n = wrap_div(2 * mem_r32s(a + 112), top).lo;
        const s32 accel = wrap_div(top, n).lo;
        mem_w8(a + 100, 1);
        mem_w32(a + 20, ((u32)(accel)));
    }
    set_bits(e + 84, 0x200000u);
}

/* 80044034 */
u32 turn_level(u32 i)
{
    
    const u32 e = slot(i);
    const u32 a = ai_rec(i);
    const u32 roll = (0u - mem_r16(e + 28)) & 0xFFFFu;
    mem_w16(a + 132, roll);
    if (roll) return 1;
    const u32 pitch = mem_r16(e + 24);
    mem_w16(a + 128, 0u - pitch);
    return pitch ? 1 : 0;
}

/* 8004409C */
u32 level_off(u32 i)
{
    
    const u32 e = slot(i);
    const u32 fp = limits(i);
    const u32 a = ai_rec(i);
    zero_turns(a);
    s32 d = -mem_r16s(e + 28);
    if (mem_r16(e + 28)) {
        const s32 rate = mem_r16s(fp + 24);
        if (rate < d) d = rate;
        if (d < -rate) d = -rate;
        mem_w16(e + 28, mem_r16(e + 28) + ((u32)(d)));
        return 1;
    }
    d = -mem_r16s(e + 24);
    if (!mem_r16(e + 24)) return 0;
    if (mem_r16s(fp + 26) < d) d = mem_r16s(fp + 26);
    if (d < mem_r16s(fp + 28)) d = mem_r16s(fp + 28);
    mem_w16(e + 24, mem_r16(e + 24) + ((u32)(d)));
    return 1;
}

/* 80044188 */
u32 turn_toward(u32 i, u32 vec, u32 len, u32 out)
{
    
    GUEST_FRAME(f, 40);
    const s32 n = ((s16)(len));
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    if (n < 128) return 0;
    mem_w16(out, ((u32)(ratan2(-mem_r32s(vec + 4), mem_r32s(vec + 8)))));
    mem_w16(out + 2, ((u32)(ratan2(mem_r32s(vec), mem_r32s(vec + 8)))));
    if (n < 0x300) {
        mem_w16(out + 4, 0u - mem_r16(e + 28));
    } else if (n >= 0x1FFF) {
        mem_w16(out + 4, 0);
    } else {
        const s32 r = ratan2(mem_r32s(vec), -mem_r32s(vec + 4));
        mem_w16(out + 4, ((u32)(r)));
        const s32 p = mem_r16s(out);
        if (p < 0 && p >= -1023) {
            const s32 y = mem_r16s(out + 2);
            if (y < 0x200 && y >= -511) mem_w16(out + 4, ((u32)(r + 0x2000)));
        }
        mem_w16(out + 4, mem_r16(out + 4) & 0x3FFFu);
        const bool low = mem_r16s(out + 4) < 0x2000;
        mem_w16(out, mem_r16(out) & 0x3FFFu);
        if (!low) mem_w16(out + 4, mem_r16(out + 4) - 0x4000u);
        if (mem_r16s(out) >= 0x2000) mem_w16(out, mem_r16(out) - 0x4000u);
    }
    mem_w16(a + 132, mem_r16(out + 4));
    if (((mem_r16(out + 4) + 0x7Fu) & 0xFFFFu) < 0xFFu) {
        mem_w16(a + 128, mem_r16(out));
        if (((mem_r16(out) + 0x7Fu) & 0xFFFFu) < 0xFFu) mem_w16(a + 130, mem_r16(out + 2));
    }
    return 1;
}

/* 80044360 */
u32 climb_toward(u32 i, u32 goal)
{
    
    GUEST_FRAME(f, 32);
    const u32 e = slot(i);
    const u32 a = ai_rec(i);
    const u32 roll = (0u - mem_r16(e + 28)) & 0xFFFFu;
    mem_w16(a + 132, roll);
    if (roll) return 1;
    s32 p = ratan2(-((mem_r32s(goal + 4) - mem_r32s(e + 12)) >> 12), 0x800);
    s32 lim = mem_r16s(limits(i) + 22);
    if (!lim) lim = 0xE38;
    if (lim < p) p = lim;
    if (p < -lim) p = -lim;
    if (((u32)(p - 1)) < 7u) p = 8;
    if (p < 0 && p >= -7) p = -8;
    mem_w16(a + 128, ((u32)(p)) - mem_r16(e + 24));
    return 1;
}

/* 80044474 */
u32 heading_toward(u32 i, u32 goal)
{
    
    GUEST_FRAME(f, 40);
    const u32 fp = limits(i);
    u32 bank = mem_r16(fp + 20);
    const u32 e = slot(i);
    const u32 a = ai_rec(i);
    if (mem_r16s(fp + 20) >= 4097) bank = 4096;
    if (!bank) bank = 4096;
    const s32 h = ratan2((mem_r32s(goal) - mem_r32s(e + 8)) >> 12, (mem_r32s(goal + 8) - mem_r32s(e + 16)) >> 12);
    const u32 raw = ((u32)(h - mem_r16(e + 26))) & 0x3FFFu;
    if (!raw) return 0;
    u32 d = raw >= 0x2000u ? (raw | 0xC000u) : raw;
    const s32 ds = ((s16)(d));
    const s32 bs = ((s16)(bank));
    if (ds < -bs) d = 0u - bank;
    else if (bs < ds) d = bank;
    mem_w16(a + 132, d - mem_r16(e + 28));
    u32 turn = ((u32)((mem_r16s(fp + 26) * mem_r16s(e + 28)) >> 12));
    const s32 ts = ((s16)(turn));
    if (absv(ts) < mem_r16s(fp + 30)) {
        turn = mem_r16(fp + 30);
        if (ts < 0) turn = 0u - mem_r16(fp + 30);
    }
    if (absv(((s16)(d))) < absv(((s16)(turn)))) turn = d;
    mem_w16(e + 26, mem_r16(e + 26) + turn);
    return 1;
}

/* 80044A6C */
void ai_steer(u32 i)
{
    
    GUEST_FRAME(f, 32);
    const u32 e = slot(i);
    const u32 a = ai_rec(i);
    const u32 rel = mem_r32(G_RELATION + 4 * i);
    if (!rel || mem_r32s(rel + 4) >= 0x4000) {
        mem_w8(e + 5, mem_r8(e + 5) & ~8u);
    } else {
        if (mem_r16s(a + 128) >= 2048) mem_w8(e + 5, mem_r8(e + 5) | 8u);
        if (absv(mem_r16s(a + 132)) >= 4096) mem_w8(e + 5, mem_r8(e + 5) | 8u);
        if (!mem_r16(a + 128) && !mem_r16(a + 132)) mem_w8(e + 5, mem_r8(e + 5) & ~8u);
    }
    const s32 p = turn_pitch(i, mem_r16s(a + 128));
    if (p) {
        mem_w16(e + 48, ((u32)(p)));
        set_bits(e + 84, 0x800000u);
        mem_w16(a + 128, mem_r16(a + 128) - ((u32)(p)));
    }
    const s32 r = turn_roll(i, mem_r16s(a + 132));
    if (r) {
        mem_w16(e + 28, mem_r16(e + 28) + ((u32)(r)));
        mem_w16(a + 132, mem_r16(a + 132) - ((u32)(r)));
    }
    const s32 y = turn_yaw(i, mem_r16s(a + 130));
    if (y) {
        mem_w16(e + 50, ((u32)(y)));
        set_bits(e + 84, 0x800000u);
        mem_w16(a + 130, mem_r16(a + 130) - ((u32)(y)));
    }
    angles_wrap(e + 24);
}

/* 8004463C */
void angles_wrap(u32 p)
{
    
    if (mem_r16s(p) >= 4097) {
        mem_w16(p, 0x2000u - mem_r16(p));
        const u32 r = mem_r16(p + 4) + 0x2000u;
        mem_w16(p + 2, mem_r16(p + 2) + 0x2000u);
        mem_w16(p + 4, r);
    }
    if (mem_r16s(p) < -4096) {
        mem_w16(p, ((u32)(-8192 - mem_r16s(p))));
        const u32 r = mem_r16(p + 4) + 0x2000u;
        mem_w16(p + 2, mem_r16(p + 2) + 0x2000u);
        mem_w16(p + 4, r);
    }
    for (size_t _i9 = 0; _i9 < 2; ++_i9) { const u32 k = ((const u32[]){2u, 4u})[_i9]; 
        if (mem_r16s(p + k) >= 0x2000) mem_w16(p + k, mem_r16(p + k) - 0x4000u);
        if (mem_r16s(p + k) < -8192) mem_w16(p + k, mem_r16(p + k) + 0x4000u);
     }
}

/* 80044884 */
s32 turn_pitch(u32 i, s32 v)
{
    
    const u32 a = ai_rec(i);
    const u32 r = srec(i);
    const u32 fp = mem_r32(r + 20);
    const u32 reaction = mem_r8(mem_r32(r + 24) + 1);
    const u32 slow = mem_r32(mem_r32(G_WORLD) + 12) & 3u;
    const u32 cur = mem_r16(a + 4);
    const s32 c = ((s16)(cur));
    if (v >= 0) {
        bool store = true;
        s32 nv = c >> 1;
        if (c >= -1) {
            nv = v >> 1;
            if (2 * c < v) {
                if (v >= mem_r16s(fp + 26)) v = mem_r16s(fp + 26);
                if (reaction < slow) store = false;
                nv = ((s32)(cur)) + 1 + (v >> 4);
            }
        }
        if (store) mem_w16(a + 4, ((u32)(nv)));
        if (mem_r16s(fp + 26) < mem_r16s(a + 4)) mem_w16(a + 4, mem_r16(fp + 26));
    } else {
        bool store = true;
        s32 nv;
        if (c <= 0) {
            nv = v >> 1;
            if (v < 2 * c) {
                if (mem_r16s(fp + 28) >= v) v = mem_r16s(fp + 28);
                if (reaction < slow) store = false;
                nv = ((s32)(cur)) + (v >> 4);
            }
        } else {
            nv = c >> 1;
        }
        if (store) mem_w16(a + 4, ((u32)(nv)));
        if (mem_r16s(a + 4) < mem_r16s(fp + 28)) mem_w16(a + 4, mem_r16(fp + 28));
    }
    return mem_r16s(a + 4);
}

/* 8004470C */
s32 turn_roll(u32 i, s32 v)
{
    
    const u32 r = srec(i);
    const s32 q = mem_r8(mem_r32(r + 24) + 1) + 1;
    const u32 a = ai_rec(i);
    const s32 base = mem_r16s(mem_r32(r + 20) + 24);
    const s32 lim_raw = (3 * base + ((base * q) >> 3)) >> 2;
    const s32 lim = ((s16)(lim_raw));
    const u32 cur = mem_r16(a + 8);
    const s32 c = ((s16)(cur));
    if (v < 0) {
        s32 nv;
        if (c <= 0) {
            if (v < 2 * c) {
                const s32 t = -lim;
                nv = ((s32)(cur)) + (((t < v) ? v : t) * q >> 8);
            } else {
                nv = v >> 1;
            }
        } else {
            nv = c >> 1;
        }
        mem_w16(a + 8, ((u32)(nv)));
        if (mem_r16s(a + 8) < -lim) mem_w16(a + 8, ((u32)(-lim_raw)));
    } else {
        s32 nv = c >> 1;
        if (c >= -1) {
            if (2 * c < v) nv = ((s32)(cur)) + 1 + (((v < lim) ? v : lim) * q >> 8);
            else nv = v >> 1;
        }
        mem_w16(a + 8, ((u32)(nv)));
        if (lim < mem_r16s(a + 8)) mem_w16(a + 8, ((u32)(lim_raw)));
    }
    return mem_r16s(a + 8);
}

/* 800449DC */
s32 turn_yaw(u32 i, s32 v)
{
    
    const u32 a = ai_rec(i);
    const u32 fp = limits(i);
    const s32 lim = mem_r16s(fp + 30);
    if (!v) mem_w16(a + 6, 0);
    else if (v <= 0 && -lim >= v) mem_w16(a + 6, ((u32)(-lim)));
    else if (v > 0 && v >= lim) mem_w16(a + 6, ((u32)(lim)));
    else mem_w16(a + 6, ((u32)(v)));
    return mem_r16s(a + 6);
}

/* 80044C28 */
u32 ai_speed(u32 i)
{
    
    GUEST_FRAME(f, 56);
    spill(FRAME_AT(f, 0x20), i);
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    const u32 r = srec(i);
    const u32 fp = mem_r32(r + 20);
    if (!mem_r32(G_RELATION + 4 * i)) return 1;
    s32 accel = mem_r32s(fp + 16);
    s32 step = mem_r8(mem_r32(r + 24) + 1) + 1;
    speed_limits(mem_r32s(e + 12), FRAME_AT(f, 0x10), FRAME_AT(f, 0x14), FRAME_AT(f, 0x18));
    s32 lowest = mem_r32s(fp + 12);
    const s32 top = mem_r32s(fp + 8);
    s32 want = mem_r32s(fp + 4);
    const s32 cruise_here = mem_r32s(FRAME_AT(f, 0x14));
    s32 other_speed(void) { return mem_r32s(slot(mem_r8(a + 63)) + 40); }
    s32 offset(s32 base) {
        s32 d, s;
        if (mem_r32s(a + 148) >= 0) {
            d = mem_r32s(a + 136);
            s = d;
        } else {
            s = mem_r32s(a + 136);
            d = -s;
        }
        if (s >= 16385) d = (s32)((u32)d << 3);
        return (s32)((u32)base + (u32)d);
    }
    switch (mem_r8(a + 97)) {
    case 0: want = mem_r32s(fp + 4); break;
    case 1: want = mem_r32s(fp + 8); break;
    case 2: want = mem_r32s(fp + 12); break;
    case 3: want = cruise_here; break;
    case 4:
        if (mem_r8(a + 63) && mem_r8(a + 96)) {
            if (!(mem_r32(e) & 0x40u) || mem_r32s(a + 148) < 0) want = mem_r32s(fp + 4);
            else want = other_speed() + (s32)(8u * mem_r32(a + 136));
        } else if (mem_r32s(a + 148) < 0) {
            want = cruise_here;
        } else {
            want = cruise_here + (s32)(8u * mem_r32(a + 136));
        }
        break;
    case 5:
        accel = 256;
        step = 8;
        want = offset(mem_r8(a + 63) ? other_speed() : cruise_here);
        break;
    case 6:
        if (mem_r32s(a + 148) < 0) want = mem_r32s(fp + 4);
        else want = other_speed() + mem_r32s(a + 136);
        break;
    case 7: want = offset(mem_r8(a + 63) ? other_speed() : cruise_here); break;
    case 8:
        accel = 256;
        step = 8;
        want = cruise_here - (cruise_here >> 3);
        break;
    case 9: return 0;
    case 10:
        want = mem_r32s(fp + 12);
        lowest = 0;
        accel = 256;
        step = 8;
        break;
    default: break;
    }
    const s32 pushed = fight_push(i, accel);        /* (dogfight.c) */
    if (pushed != accel) { accel = pushed; step = AC3_MAX(step, 4); }
    if (top < want) want = top;
    else if (want < lowest) want = lowest;
    s32 d = mem_r32s(a + 20);
    const s32 gap = want - mem_r32s(e + 40);
    if (d < gap) {
        mem_w32(a + 20, ((u32)(d + step)));
        d = mem_r32s(a + 20);
    } else if (gap < d) {
        mem_w32(a + 20, ((u32)(d - step)));
        d = mem_r32s(a + 20);
    }
    if (accel < d) mem_w32(a + 20, ((u32)(accel)));
    else if (d < -accel) mem_w32(a + 20, ((u32)(-accel)));
    const s32 v = mem_r32s(e + 40);
    set_bits(e + 84, 0x200000u);
    const s32 nv = v + mem_r32s(a + 20);
    mem_w32(e + 40, ((u32)(nv)));
    if (top < nv) mem_w32(e + 40, ((u32)(top)));
    else if (nv < lowest) mem_w32(e + 40, ((u32)(lowest)));
    return 0;
}
