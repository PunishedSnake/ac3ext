/*
 * ai.c - translated from upstream AC3-decomp engine/sim/game/ai.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "logic/aces.h"
#include "logic/dogfight.h"
#include "logic/seat.h"

#define K_ALERT_FLAG (0x800C6ECCu)

#define K_AREA (0x800BCEB0u)

#define K_ROUTES (0x800BCF48u)

#define K_FORMATION_COUNT (0x800BCEDEu)

#define K_FORMATION_DEFS (0x800BCEECu)

#define K_FORMATION_STATE (0x800BCEF4u)

#define K_FORMATION_SLOTS (0x800B1880u)

#define K_FORMATION_OFFSETS (0x800B17F0u)

#define K_PATHS (0x800C7110u)

#define K_TRACKS (0x800C6E90u)

#define K_HUD_MESSAGE (0x800BCFD8u)

#define K_SPAWN_X (0x800B2048u)

#define K_SPAWN_Z (0x800B2060u)

#define K_BREAK_TURN (0x800B2028u)

#define K_BREAK_SHIFT (0x800B2038u)

static u32 ai_rec(u32 i)
{ return mem_r32(G_AI_INFO) + 184 * i; }

static u32 srec(u32 i)
{ return mem_r32(G_SLOT_RECORDS) + 64 * i; }

static u32 sflag(u32 i)
{ return G_SLOT_FLAGS + 4 * i; }

static void spill(u32 at, u32 value)
{ mem_w32(at, value); }

static bool flying(u32 e)
{ return (~mem_r32(e) & 0xC000u) == 0; }

static s32 mission(void)
{ return mem_r16s(mem_r32(G_SCENE) + 908); }

static u32 tick(void)
{ return mem_r32(mem_r32(G_WORLD) + 12); }

static s32 absv(s32 v)
{ return v < 0 ? -v : v; }

static s32 sin_at(s32 i)
{ return mem_r16s(G_SIN_COS + 2 * ((u32)(i & 0x3FFF))); }

static s32 cos_at(s32 i)
{ return mem_r16s(G_SIN_COS + 0x2000 + 2 * ((u32)(i & 0x3FFF))); }

static bool sea_mission(s32 mi)
{ return mi == 32 || mi == 47 || mi == 53; }

static void set_bits(u32 a, u32 bits)
{ mem_w32(a, mem_r32(a) | bits); }

static void clear_bits(u32 a, u32 bits)
{ mem_w32(a, mem_r32(a) & ~bits); }

static void copy_words(u32 to, u32 from, u32 n)
{
    for (u32 k = 0; k < n; ++k) mem_w32(to + 4 * k, mem_r32(from + 4 * k));
}

/* 80038A3C */
void sim_step3(void)
{
    
    GUEST_FRAME(f, 24);
    ai_flags_update();
    aces_tick();
    seat_before_ai();
    ai_update();
    seat_after_ai();
    ai_move();
}

/* 80038100 */
void ai_flags_update(void)
{
    
    for (u32 i = 2; i < 32; ++i) {
        const u32 e = slot(i);
        const u32 w = mem_r32(e) & ~0x8000u;
        mem_w32(e, w);
        if (~w & 0x4000u) continue;
        const u32 sf = sflag(i);
        const u32 v = mem_r32(sf) & ~0x40000u;
        mem_w32(sf, v);
        if (mem_r16s(e + 78) >= 10000 && (v & 0x800000u) && (mem_r32(e) & 0x80u)) mem_w32(sf, v | 0x40000u);
        if (mem_r32(sf) & 0x400000u) continue;
        if (!(mem_r32(sf) & 1u)) {
            if (mem_r32(sf) & 2u) set_bits(e, 0x8000u);
            continue;
        }
        if ((mem_r32(sf) & 0x10u) || (mem_r32(mem_r32(G_RELATION + 4 * i)) & 0x80u) || mem_r16s(slot(i) + 78) <= 0 ||
            !mem_r8(ai_rec(i) + 96))
            set_bits(e, 0x8000u);
        const u32 p = G_PAIRS + 4 * i;
        const u32 a = mem_r8(p + 2);
        if (a != 255 && (mem_r32(slot(a)) & 0x40u)) set_bits(e, 0x8000u);
        const u32 b = mem_r8(p + 3);
        if (b != 255 && (mem_r32(slot(b)) & 0x40u)) set_bits(e, 0x8000u);
    }
}

/* 8003809C */
void ai_update(void)
{
    
    GUEST_FRAME(f, 24);
    mem_w32(K_ALERT_FLAG, mem_r32(K_ALERT_FLAG) & ~1u);
    ai_deaths();
    ai_routes();
    ai_goals();
    ai_behaviours();
    ai_states();
    ai_engine_sounds();
    radio_message_update();
}

/* 800383AC */
void ai_move(void)
{
    
    GUEST_FRAME(f, 40);
    for (u32 i = 2; i < 32; ++i) {
        const u32 e = slot(i);
        if (!flying(e)) continue;
        if (mem_r32(e + 84) & 0x800000u) attitude_integrate(e + 24, e + 48);
        if (mem_r32(e + 84) & 0x400000u) rotate_by_angles(e + 32, e + 48, e + 56);
        if (mem_r32(e + 84) & 0x200000u) rotate_by_angles(e + 32, e + 24, e + 56);
        u32 q = mem_r32(e + 84);
        if (((s32)(q)) < 0) {
            mem_w32(e + 8, mem_r32(e + 8) + mem_r32(e + 56));
            mem_w32(e + 12, mem_r32(e + 12) + mem_r32(e + 60));
            mem_w32(e + 16, mem_r32(e + 16) + mem_r32(e + 64));
            q = mem_r32(e + 84);
        }
        mem_w32(e + 84, q & 0xFF000000u);
    }
    if (mem_r32(mem_r32(G_WORLD) + 4) == 4) ai_weapons();
    const s32 mi = mission();
    if (sea_mission(mi)) {
        for (u32 i = 2; i < 32; ++i) {
            const u32 e = slot(i);
            if (!flying(e)) continue;
            if (mem_r32s(e + 12) < -11878400) mem_w32(e + 12, ((u32)(-11878400)));
            if (mem_r32s(e + 12) > -409600) mem_w32(e + 12, ((u32)(-409600)));
        }
    }
    if (mi == 6) {
        for (u32 i = 2; i < 32; ++i) {
            const u32 e = slot(i);
            if (flying(e)) water_wake(e + 8, e + 56, -mem_r32s(mem_r32(K_AREA) + 4));
        }
    }
    const u32 tk = mem_r8(mem_r32(G_WORLD) + 12);
    if ((mi == 17 || mi == 31 || mi == 38 || mi == 46) && mem_r8(mem_r32(G_MISSION) + 60) >= 3) {
        for (u32 i = 2; i < 32; ++i) {
            const u32 e = slot(i);
            if (flying(e) && mem_r16(e + 72) == 45 && (mem_r32(sflag(i)) & 0x200000u)) {
                smoke(e + 8, e + 56, tk + i, 3);
                break;
            }
        }
    }
    if (((u32)(mi - 31)) < 3 || mi == 38 || mi == 46 || mi == 47 || mi == 48 || mi == 53) {
        for (u32 i = 2; i < 32; ++i) {
            const u32 e = slot(i);
            if (!flying(e)) continue;
            s32 kind = wing_type(i);
            if (kind == 26) {
                const s32 hp = mem_r16s(e + 78);
                if (((mi == 33 || mi == 48 || mi == 53) && hp < 201 && hp > 0) ||
                    (mi == 38 && mem_r32(mem_r32(G_WORLD) + 8) == 1)) {
                    smoke(e + 8, e + 56, tk + i, 2);
                    mem_w8(e + 5, mem_r8(e + 5) & ~8u);
                } else if (!(mem_r8(mem_r32(G_MISSION)) & 2u) && !(mi == 38 && mem_r32s(mem_r32(G_WORLD) + 8) > 0) &&
                           !(mi == 48 && mem_r32s(mem_r32(G_WORLD) + 8) >= 2) && (mem_r8(e + 5) & 8u)) {
                    puff_spawn_recorded(e + 8, e + 56, 2);
                    mem_w8(e + 5, mem_r8(e + 5) & ~8u);
                }
                kind = wing_type(i);
            }
            if (kind == 27 && (mi == 33 || mi == 46 || mi == 53)) {
                const s32 hp = mem_r16s(e + 78);
                if (hp < 201 && hp > 0) {
                    smoke(e + 8, e + 56, tk + i, 2);
                    mem_w8(e + 5, mem_r8(e + 5) & ~8u);
                }
            }
        }
    }
    if (mi == 34 || mi == 54) {
        for (u32 i = 2; i < 32; ++i) {
            const u32 e = slot(i);
            if (flying(e) && wing_type(i) == 25 && (mem_r8(e + 5) & 8u)) {
                puff_spawn_recorded(e + 8, e + 56, 3);
                mem_w8(e + 5, mem_r8(e + 5) & ~8u);
            }
        }
    }
    if (mi == 27) {
        for (u32 i = 2; i < 32; ++i) {
            const u32 e = slot(i);
            const u32 sf = mem_r32(sflag(i));
            if (flying(e) && (sf & 1u) && mem_r16(e + 72) == 39 && (sf & 0x200000u)) spark_shower(e + 8, e + 56);
        }
    }
    if (mi == 58) {
        for (u32 i = 2; i < 32; ++i) {
            const u32 e = slot(i);
            if (flying(e)) puff_spawn_recorded(e + 8, e + 56, 4);
        }
    }
}

/* 80046600 */
void ai_deaths(void)
{
    
    GUEST_FRAME(f, 40);
    for (u32 i = 2; i < 32; ++i) {
        const u32 e = slot(i);
        const u32 sf = sflag(i);
        if (!(mem_r32(sf) & 1u) || mem_r16s(e + 78) > 0) continue;
        const u32 msn = mem_r32(G_MISSION);
        if (mem_r32(sf) & 0x100u) mem_w8(msn + 32, mem_r8(msn + 32) + 1);
        if (mem_r32(sf) & 0x200u) mem_w8(msn + 33, mem_r8(msn + 33) + 1);
        if (mem_r32(sf) & 0x80000u) {
            spill(FRAME_AT(f, 0) - 80 + 0x38, g_ac3.saved_s4);
            msn_vm_exec(mem_r32(mem_r32(G_MISSION_DATA) + 340));
            mem_w16(e + 78, mem_r16(mem_r32(srec(i) + 16)));
            const u32 v = mem_r32(sf) & ~0x80000u;
            mem_w32(sf, v);
            const s32 mi = mission();
            if (wing_type(i) == 27 && (mi == 33 || mi == 58)) {
                mem_w32(sf, v | 0x800u);
                mission_log_kill(i);
            }
            continue;
        }
        if ((mem_r32(sf) & 0x800u) && !(mem_r32(e + 80) & 0x3Fu) && !(mem_r32(e) & 0x40u) && mem_r16(e + 72) != 44) {
            if (mem_r8(mem_r32(G_SCENE) + 925) & 1u) kill_camera(mem_r32(e));
            if (mem_r32(e) & 0x80u) { message_show((tick() & 7u) ? 7 : 6); rumble_kick(0, 255, 5); }
        }
        mission_log_kill(i);
        ai_slot_dead(i);
        { const u32 script = mem_r32(srec(i) + 52); if (script) {
            spill(FRAME_AT(f, 0) - 80 + 0x38, g_ac3.saved_s4);
            msn_vm_exec(script);
        } }
    }
}

/* 800382D4 */
void ai_slot_dead(u32 i)
{
    
    mem_w32(sflag(i), (mem_r32(sflag(i)) & 0xFFEF8FFCu) | 2u);
}

/* 80046854 */
void ai_routes(void)
{
    
    GUEST_FRAME(f, 40);
    for (u32 i = 2; i < 32; ++i) {
        const u32 a = ai_rec(i);
        if (flying(slot(i)) && mem_r8(a + 28) == 255 && !route_next(i)) {
            mem_w8(a + 61, 255);
            mem_w8(a + 60, 255);
            mem_w8(a + 99, 255);
            mem_w8(a + 98, 255);
        }
    }
    if (mem_r32(mem_r32(G_WORLD) + 4) & 0xEu) formations_update();
    link_flags_update();
}

/* 80046928 */
u32 route_next(u32 i)
{
    
    const u32 r = srec(i);
    const s32 n = mem_r32s(r + 36);
    if (n >= 7) return 1;
    const u32 k = ((u32)(n + 1));
    const u32 b = mem_r8(r + k + 40);
    if (b == 255) return 1;
    mem_w32(r + 36, k);
    const u32 ent = mem_r32(K_ROUTES) + 32 * b;
    mem_w32(r + 48, ent);
    const u32 a = ai_rec(i);
    const u32 kind = mem_r8(ent);
    mem_w8(a + 29, 0);
    mem_w8(a + 30, 0);
    mem_w8(a + 28, kind);
    mem_w8(a + 31, mem_r8(ent + 1));
    copy_words(a + 32, ent + 8, 4);
    mem_w32(a + 48, mem_r32(ent + 24));
    mem_w32(a + 52, mem_r32(ent + 28));
    return 0;
}

/* 8004BA0C */
void formations_update(void)
{
    
    GUEST_FRAME(f, 32);
    for (u32 k = 0; k < mem_r8(K_FORMATION_COUNT); ++k)
        if (mem_r32(mem_r32(K_FORMATION_STATE) + 12 * k) & 1u) formation_update(k);
}

/* 8004BA7C */
void formation_update(u32 k)
{
    
    GUEST_FRAME(f, 48);
    const u32 def = mem_r32(K_FORMATION_DEFS) + 12 * k;
    const u32 st = mem_r32(K_FORMATION_STATE) + 12 * k;
    const u32 members = FRAME_AT(f, 0x10);
    u32 n = 0;
    for (u32 j = 0; j < mem_r16(def + 2); ++j) {
        const u32 s = mem_r8(def + 4 + j);
        if (!(mem_r32(sflag(s)) & 1u)) continue;
        if (n) {
            set_bits(sflag(s), 0x100000u);
        } else {
            mem_w8(st + 6, s);
            clear_bits(sflag(mem_r8(def + 4 + j)), 0x100000u);
        }
        mem_w8(members + n, mem_r8(def + 4 + j));
        ++n;
        if (mem_r8(st + 7) != 1 && (mem_r32(mem_r32(G_WEAPONS)) & (1u << (mem_r8(def + 4 + j) & 31u)))) {
            mem_w8(st + 7, 1);
            mem_w32(st + 8, 0);
        }
    }
    mem_w16(st + 4, n);
    if ((n & 0xFFFFu) < 2) formation_break(k);
    const u32 rel = mem_r32(G_RELATION + 4 * mem_r8(st + 6));
    if (!rel) return;
    if (mem_r8(st + 7) != 1 && (mem_r32(rel) & 0x20u)) {
        mem_w8(st + 7, 1);
        mem_w32(st + 8, 0);
    }
    for (u32 j = 1; j < mem_r16(st + 4); ++j) {
        const u32 a = ai_rec(mem_r8(members + j));
        if (mem_r8(st + 7) == 1) {
            if (!mem_r32(st + 8)) {
                const s32 off = mem_r32s(a + 68);
                mem_w8(a + 99, 12);
                mem_w8(a + 61, 23);
                mem_w8(a + 97, 0);
                mem_w32(a + 120, 4096);
                mem_w16(a + 124, ((u32)(off >> 7)));
            }
            if (mem_r32(a) & 0x400000u) {
                formation_break(k);
                mem_w8(a + 61, 255);
                mem_w8(a + 99, 255);
            }
        } else {
            mem_w8(a + 61, 3);
            mem_w8(a + 63, mem_r8(st + 6));
            formation_slot(mem_r16(st + 4), j, a + 68);
        }
    }
    mem_w32(st + 8, mem_r32(st + 8) + 1);
}

/* 8004BD18 */
void formation_slot(u32 n, u32 j, u32 out)
{
    
    const u32 src = K_FORMATION_OFFSETS + 16 * mem_r8(K_FORMATION_SLOTS + 8 * n - 16 + j);
    copy_words(out, src, 4);
}

/* 8004BDA8 */
void formation_break(u32 k)
{
    
    const u32 def = mem_r32(K_FORMATION_DEFS) + 12 * k;
    clear_bits(mem_r32(K_FORMATION_STATE) + 12 * k, 1u);
    for (u32 j = 0; j < mem_r16(def + 2); ++j) clear_bits(sflag(mem_r8(def + 4 + j)), 0x100000u);
}

/* 8004BE34 */
void link_flags_update(void)
{
    
    const u32 n = mem_r8(G_LINK_COUNT);
    for (u32 k = 0; k < n; ++k) {
        if (!(mem_r32(mem_r32(G_LINK_FLAGS) + 4 * k) & 1u)) continue;
        const u32 link = mem_r32(G_LINKS) + 20 * k;
        set_bits(sflag(mem_r8(link + 2)), 0x200000u);
        set_bits(sflag(mem_r8(link + 3)), 0x400000u);
    }
}

/* 800469EC */
void ai_goals(void)
{
    
    GUEST_FRAME(f, 56);
    for (u32 i = 2; i < 32; ++i) {
        const u32 e = slot(i);
        const u32 a = ai_rec(i);
        const u32 sf = sflag(i);
        if (!flying(e)) continue;
        const u32 v = mem_r32(sf);
        if (v & 2u) {
            mem_w32(sf, v & ~0x100000u);
            mem_w8(a + 61, 12);
            if (mem_r8(a + 28) == 6) mem_w8(a + 28, 0);
            continue;
        }
        switch (mem_r8(a + 28)) {
        case 5: mem_w32(sf, v & ~0x100000u); ai_follow_path(i); continue;
        case 6: mem_w32(sf, v & ~0x100000u); ai_follow_track(i); continue;
        case 7: ai_special(i); continue;
        case 8: ai_wait_end(i); continue;
        default: break;
        }
        const bool ordered = wing_ordered(i);       /* (Re-Sublimation: the player's orders, wingmen.c) */
        if ((v & 0x100000u) && !ordered) continue;
        ai_check_home(i);
        if (mem_r8(a + 60) == 11) continue;
        if (ai_out_of_area(i)) {
            mem_w8(a + 61, 11);
            const u32 t = pair_drop_target(i);
            mem_w8(a + 96, t);
            mem_w8(a + 63, mem_r8(a + 31));
            copy_words(a + 68, a + 32, 4);
            continue;
        }
        if (mem_r8(a + 60) == 10) continue;
        if (ai_near_ceiling(i) || (!fight_low(i) && ai_near_floor(i))) {
            mem_w8(a + 61, 10);
            const u32 t = pair_drop_target(i);
            mem_w8(a + 96, t);
            mem_w8(a + 63, mem_r8(a + 31));
            continue;
        }
        const u32 b = mem_r8(a + 60);
        if (b == 7) continue;
        if (mem_r32(mem_r32(G_WEAPONS)) & (1u << i)) {
            mem_w8(a + 61, 7);
            mem_w8(a + 96, pair_drop_target(i));
            continue;
        }
        if (enemy_goal(i)) continue;                /* (Re-Sublimation: it fights, dogfight.c) */
        if (b == 5) continue;
        if ((mem_r32(e) & 0x1C0u) != 0x40u && (mem_r32(mem_r32(G_RELATION + 4 * i)) & 0x2000000u) &&
            mem_r32(mem_r32(G_SCENE) + 916) != 3) {
            mem_w8(a + 61, 5);
            mem_w8(a + 96, pair_drop_target(i));
            continue;
        }
        if (ordered) { wing_goal(i); continue; }
        switch (mem_r8(a + 28)) {
        case 2: case 4: ai_goal_escort(i); break;
        case 9: case 10: ai_goal_chase(i); break;
        default: ai_goal_default(i); break;
        }
        if (mem_r8(a + 96) == 255 || ((u32)(mem_r8(a + 28) - 9)) < 2) continue;
        if (mem_r16s(mem_r32(srec(i) + 24) + 20) < mem_r16s(a + 182)) {
            mem_w8(a + 96, pair_drop_target(i));
            continue;
        }
        const u32 t = mem_r8(a + 96);
        if (!t || (mem_r32(sflag(t)) & 1u)) {
            if (mem_r8(G_PAIRS + 4 * i + 1) == 255)
                mem_w8(a + 96, 255);
            else
                set_bits(sflag(i), 0x10000u);
        } else {
            mem_w8(a + 96, 255);
        }
    }
}

/* 8004781C */
void ai_check_home(u32 i)
{
    
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    const u32 kind = mem_r8(a + 28);
    set_bits(a, 0x3000000u);
    const u32 c = kind == 2 || kind == 4 || kind == 9 || kind == 10 ? slot(mem_r8(a + 31)) + 8 : a + 32;
    const s32 cx = mem_r32s(c), cy = mem_r32s(c + 4), cz = mem_r32s(c + 8);
    const s32 x = mem_r32s(e + 8), y = mem_r32s(e + 12), z = mem_r32s(e + 16);
    const s32 r = mem_r32s(a + 48);
    if (cx + r >= x && x >= cx - r && cz + r >= z && z >= cz - r) clear_bits(a, 0x1000000u);
    const u32 k2 = mem_r8(a + 28);
    const s32 r2 = mem_r32s(a + 52);
    if (cx + r2 < x || x < cx - r2 || cz + r2 < z || z < cz - r2) return;
    if ((k2 == 2 || k2 == 4 || k2 == 9 || k2 == 10) && (cy + 0x800000 < y || y < cy - 0x800000)) return;
    clear_bits(a, 0x2000000u);
}

/* 800476F0 */
u32 ai_out_of_area(u32 i)
{
    
    const u32 e = slot(i);
    const u32 area = mem_r32(K_AREA);
    const s32 x0 = mem_r32s(area + 16), x1 = mem_r32s(area + 20), z0 = mem_r32s(area + 24), z1 = mem_r32s(area + 28);
    const s32 x = mem_r32s(e + 8), z = mem_r32s(e + 16);
    if (x < x0 || x1 < x || z < z0 || z1 < z) return 2;
    const s32 nx = x + (mem_r32s(e + 56) << 8), nz = z + (mem_r32s(e + 64) << 8);
    if (nx < x0 || x1 < nx || nz < z0 || z1 < nz) return 1;
    const s32 ny = mem_r32s(e + 12) + (mem_r32s(e + 60) << 8);
    if (mem_r16(mem_r32(G_SCENE) + 908) == 42 && (ny > 61440000 || ny < -245760000)) return 1;
    if (mem_r16(mem_r32(G_SCENE) + 908) == 58) return ny > -3145728 ? 1 : 0;
    return 0;
}

/* 800475B0 */
u32 ai_near_ceiling(u32 i)
{
    
    const u32 e = slot(i);
    const u32 r = srec(i);
    const s32 y = mem_r32s(e + 12);
    const s32 top = mem_r32s(mem_r32(r + 24) + 4);
    const u32 fp = mem_r32(r + 20);
    if (y < top) return 2;
    const s32 vy = mem_r32s(e + 60);
    if (vy >= 0) return 0;
    const s32 t = wrap_div(top - y, vy).lo;
    if (t < 0) return 2;
    const s32 roll = absv(wrap_div(mem_r16s(e + 28), mem_r16s(fp + 24) >> 1).lo);
    s32 pitch = wrap_div(-mem_r16s(e + 24), mem_r16s(fp + 28) >> 1).lo;
    if (pitch < 0) pitch = 0;
    return roll + 2 + pitch >= t ? 1 : 0;
}

/* 80047470 */
u32 ai_near_floor(u32 i)
{
    
    const u32 e = slot(i);
    const u32 r = srec(i);
    const s32 y = mem_r32s(e + 12);
    const s32 bottom = mem_r32s(mem_r32(r + 24) + 8);
    const u32 fp = mem_r32(r + 20);
    if (bottom < y) return 2;
    const s32 vy = mem_r32s(e + 60);
    if (vy <= 0) return 0;
    const s32 t = wrap_div(bottom - y, vy).lo;
    if (t < 0) return 2;
    const s32 roll = absv(wrap_div(mem_r16s(e + 28), mem_r16s(fp + 24) >> 1).lo);
    s32 pitch = wrap_div(-mem_r16s(e + 24), mem_r16s(fp + 26) >> 1).lo;
    if (pitch < 0) pitch = 0;
    return roll + 2 + pitch >= t ? 1 : 0;
}

/* How near a target must be for the close attack: as near as i's missile
 * reaches. An aircraft with guns only has no record of one, and the game reads
 * from address 0 on: what a PlayStation has there is a copy of its exception
 * handler's first words, and the third, 03400008h, is farther than any target.
 * So it always closes in. (Nothing is there on a PS2, and with 0 it never did.) */
static u32 missile_range(u32 i)
{
    const u32 missile = mem_r32(srec(i) + 28);
    return missile ? mem_r32(missile + 8) : 0x03400008u;
}

/* 80050720 */
void ai_goal_default(u32 i)
{
    
    GUEST_FRAME(f, 32);
    spill(FRAME_AT(f, 0x18), 0x80046CDCu);
    const u32 a = ai_rec(i);
    const u32 range = missile_range(i);
    if (mem_r8(a + 96) != 255) {
        const u32 b = mem_r8(a + 60);
        if (!b) return;
        if (b == 1) {
            if (!(mem_r32(a) & 0x1000000u)) {
                if (mem_r32(a + 160) < range) mem_w8(a + 61, 4);
                return;
            }
        } else if (b == 4 && !(mem_r32(a) & 0x1000000u)) {
            if (range < mem_r32(a + 160)) mem_w8(a + 61, 1);
            return;
        }
        mem_w8(a + 96, pair_drop_target(i));
        mem_w8(a + 61, 0);
        mem_w8(a + 63, 255);
        copy_words(a + 68, a + 32, 4);
        return;
    }
    mem_w8(a + 61, 0);
    mem_w8(a + 63, 255);
    copy_words(a + 68, a + 32, 4);
    if (mem_r32(a) & 0x2000000u) return;
    const u32 t = ground_pick_target(i) & 0xFFu;
    mem_w8(a + 96, t);
    if (t == 255) return;
    mem_w8(a + 61, 1);
    mem_w32(a + 76, 0);
    mem_w32(a + 72, 0);
    mem_w32(a + 68, 0);
    mem_w8(a + 63, mem_r8(a + 96));
}

/* 80050BB4 */
void ai_goal_chase(u32 i)
{
    
    const u32 a = ai_rec(i);
    const u32 t = mem_r8(a + 31);
    if (mem_r16s(slot(t) + 78) <= 0) {
        mem_w8(a + 28, 255);
        return;
    }
    mem_w8(a + 63, t);
    mem_w8(a + 96, mem_r8(a + 31));
    set_bits(sflag(i), 0x10000u);
    void weave(void) {
        mem_w8(a + 61, 1);
        mem_w32(a + 68, 0);
        mem_w32(a + 72, 0);
        mem_w8(a + 63, mem_r8(a + 31));
        u32 z;
        if (mem_r8(a + 29)) {
            mem_w8(a + 29, 0);
            z = (2 * tick() - 20000) << 12;
        } else {
            mem_w8(a + 29, 1);
            z = tick() << 13;
        }
        mem_w32(a + 76, z);
    }
    const u32 n = mem_r32(a + 56);
    if (!n) {
        weave();
        mem_w32(a + 56, mem_r32(a + 56) + 1);
        return;
    }
    if (((s32)(n)) == mem_r16s(mem_r32(srec(i) + 24) + 20)) {
        mem_w8(a + 61, 0);
        copy_words(a + 68, slot(0) + 8, 4);
        mem_w32(a + 56, mem_r32(a + 56) + 1);
        return;
    }
    const u32 b = mem_r8(a + 60);
    const u32 range = missile_range(i);
    if (b == 1) {
        if (mem_r32(a + 160) < range) mem_w8(a + 61, 4);
        mem_w32(a + 56, mem_r32(a + 56) + 1);
        return;
    }
    if (b == 4) {
        if (range < mem_r32(a + 160)) mem_w8(a + 61, 1);
        mem_w32(a + 56, mem_r32(a + 56) + 1);
        return;
    }
    if (b) {
        weave();
        mem_w32(a + 56, 0);
    }
}

/* 800508D0 */
void ai_goal_escort(u32 i)
{
    
    GUEST_FRAME(f, 40);
    spill(FRAME_AT(f, 0x20), 0x80046CBCu);
    const u32 a = ai_rec(i);
    const u32 t = mem_r8(a + 31);
    if (mem_r16s(slot(t) + 78) <= 0) {
        mem_w8(a + 28, 255);
        return;
    }
    if (mem_r8(a + 28) == 4 && mem_r8(a + 60) == 2 && (mem_r32(a) & 0x2000000u) && mem_r8(a + 63) == t) return;
    if (!(mem_r32(a) & 0x1000000u)) {
        if (mem_r8(a + 96) == 255) {
            if (mem_r8(a + 28) == 2) mem_w8(a + 96, pair_add(i, mem_r8(a + 31)));
            bool have = mem_r8(a + 96) != 255;
            if (!have) {
                mem_w8(a + 96, ground_pick_target(i));
                have = mem_r8(a + 96) != 255;
            }
            if (have) {
                mem_w8(a + 61, 1);
                mem_w32(a + 68, 0);
                mem_w32(a + 72, 0);
                mem_w32(a + 76, 0);
                mem_w8(a + 63, mem_r8(a + 96));
                return;
            }
            escort_position(i);
            return;
        }
        const u32 b = mem_r8(a + 60);
        const u32 range = missile_range(i);
        if (b == 1) {
            if (mem_r32(a + 160) < range) mem_w8(a + 61, 4);
            return;
        }
        if (b == 4) {
            if (range < mem_r32(a + 160)) mem_w8(a + 61, 1);
            return;
        }
        if (b == 2) return;
    }
    mem_w8(a + 96, pair_drop_target(i));
    escort_position(i);
}

/* 80050AC0 */
void escort_position(u32 i)
{
    
    GUEST_FRAME(f, 32);
    const u32 a = ai_rec(i);
    mem_w8(a + 63, mem_r8(a + 31));
    if (mem_r8(a + 61) == 2) return;
    const u32 kind = mem_r8(a + 28);
    mem_w8(a + 61, 2);
    if (kind == 2) {
        mem_w32(a + 68, 0);
        mem_w32(a + 72, ((u32)(((lib_rand() & 0x1FF) - 256) << 7)));
        mem_w32(a + 76, 0x1000000);
    } else if (kind == 4) {
        const s32 k = ((s32)((i & 0xFu) << 10));
        mem_w32(a + 68, ((u32)(sin_at(k) << 7)));
        const s32 r = ((s16)(lib_rand()));
        const s32 c = cos_at(k);
        mem_w32(a + 72, ((u32)(((r & 0x1FF) - 256) << 7)));
        mem_w32(a + 76, ((u32)(c << 7)));
    }
}

/* 80050DE8 */
void ai_follow_path(u32 i)
{
    
    GUEST_FRAME(f, 24);
    const u32 a = ai_rec(i);
    spill(FRAME_AT(f, 0x10), a);
    const u32 path = mem_r32(K_PATHS + 4 * mem_r8(mem_r32(srec(i) + 48) + 2));
    if (!mem_r8(a + 29)) {
        mem_w32(a + 56, 0);
        mem_w8(a + 29, 1);
        path_point(a, path + 32 * mem_r32(a + 56));
        return;
    }
    if (mem_r16(slot(i) + 72) == 44 && mem_r16s(slot(0) + 78) < 0) {
        mem_w8(a + 99, 50);
        mem_w8(a + 97, 9);
        return;
    }
    const u32 pt = path + 32 * mem_r32(a + 56);
    if (!(mem_r32(a) & 0x400000u)) {
        const u32 c = mem_r8(pt + 3);
        if (c == 1) {
            if (mem_r32s(a + 136) < mem_r32s(pt + 4)) set_bits(a, 0x400000u);
        } else if (c == 2 && mem_r16s(a + 102) >= mem_r32s(pt + 4)) {
            set_bits(a, 0x400000u);
        }
    }
    if (mem_r32(a) & 0x400000u) {
        const u32 n = mem_r32(a + 56) + 1;
        mem_w32(a + 56, n);
        path_point(a, path + 32 * n);
        if (mem_r8(a + 99) == 255) {
            mem_w8(a + 28, 255);
            return;
        }
        clear_bits(a, 0x400000u);
    }
    mem_w8(a + 61, 13);
}

/* 80050FA8 */
void path_point(u32 a, u32 pt)
{
    
    mem_w8(a + 99, mem_r8(pt + 1));
    copy_words(a + 104, pt + 8, 4);
    copy_words(a + 120, pt + 24, 2);
    mem_w8(a + 97, ((u32)(mem_r8(a + 99) - 50)) < 2 ? 9 : 0);
}

/* 80051010 */
void ai_follow_track(u32 i)
{
    
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    if (mem_r16(mem_r32(G_SCENE) + 908) == 3) mem_w8(e + 5, mem_r8(e + 5) | 8u);
    const s32 n = mem_r32s(a + 56);
    const u32 base = mem_r32(K_TRACKS + 4 * mem_r8(mem_r32(srec(i) + 48) + 2));
    const s32 fr = n % 8;
    const u32 p0 = base + ((u32)(20 * (n / 8)));
    const u32 p1 = p0 + 20;
    if (mem_r32(p1) == 0xFFFFFFFFu) {
        mem_w8(a + 28, 255);
        return;
    }
    GUEST_FRAME(f, 16);
    copy_words(FRAME_AT(f, 0), e + 8, 4);
    for (u32 k = 0; k < 12; k += 4) {
        const s32 v0 = mem_r32s(p0 + k), v1 = mem_r32s(p1 + k);
        mem_w32(e + 56 + k, ((u32)((v1 - v0) * fr / 8 + v0 - mem_r32s(e + 8 + k))));
    }
    s32 dp = mem_r16s(p1 + 12) - mem_r16s(p0 + 12);
    s32 dy = mem_r16s(p1 + 14) - mem_r16s(p0 + 14);
    s32 dr = mem_r16s(p1 + 16) - mem_r16s(p0 + 16);
    if (((u32)((dy & 0x3FFF) - 7169)) < 0x7FFu) {
        dy += dy <= 0 ? 0x2000 : -0x2000;
        dp = 0x2000 - mem_r16s(p0 + 12) - mem_r16s(p1 + 12);
        dr = mem_r16s(p1 + 16) + mem_r16s(p0 + 16) - 0x2000;
    }
    s32 wrap_half(s32 v) {
        if (v >= 0x2000) v -= 0x4000;
        if (v < -8192) v += 0x4000;
        return v;
    }
    dp = wrap_half(dp);
    dy = wrap_half(dy);
    dr = wrap_half(dr);
    mem_w16(e + 24, ((u32)(mem_r16(p0 + 12) + dp * fr / 8)));
    mem_w16(e + 26, ((u32)(mem_r16(p0 + 14) + dy * fr / 8)));
    mem_w16(e + 28, ((u32)(mem_r16(p0 + 16) + dr * fr / 8)));
    mem_w8(a + 61, 13);
    mem_w8(a + 99, 8);
    mem_w8(a + 97, 9);
    mem_w32(a + 56, ((u32)(n + 1)));
}

/* 80051304 */
void ai_special(u32 i)
{
    
    const u32 a = ai_rec(i);
    const u32 k = mem_r32(mem_r32(srec(i) + 20));
    const s32 mi = mission();
    switch (k) {
    case 7: mem_w8(a + 61, 14); return;
    case 8: mem_w8(a + 61, 15); return;
    case 6:
        if (mi == 28 || mi == 36) {
            mem_w8(a + 61, mi == 28 ? 16 : 17);
            mem_w8(a + 63, mem_r8(a + 31));
        }
        return;
    default:
        if (mi == 6 || mi == 55) {
            mem_w8(a + 61, 18);
            mem_w8(a + 63, mem_r8(a + 31));
        }
        return;
    }
}

/* 800513D8 */
void ai_wait_end(u32 i)
{
    
    const u32 a = ai_rec(i);
    if (mem_r8(a + 61) == 255) mem_w8(a + 28, 255);
}

/* 80046DFC */
void ai_behaviours(void)
{
    
    GUEST_FRAME(f, 40);
    for (u32 i = 2; i < 32; ++i) {
        const u32 a = ai_rec(i);
        if (!flying(slot(i)) || mem_r8(a + 28) == 6) continue;
        const u32 next = mem_r8(a + 61);
        if (mem_r8(a + 60) != next) {
            mem_w8(a + 60, next);
            mem_w8(a + 62, 0);
        }
        switch (mem_r8(a + 60)) {
        case 0: beh_patrol(i); break;
        case 1: beh_pursue(i); break;
        case 2: beh_station(i); break;
        case 3: beh_formation(i); break;
        case 4: beh_attack(i); break;
        case 5: beh_attack_player(i); break;
        case 7: beh_evade(i); break;
        case 10: beh_level_out(i); break;
        case 11: beh_return(i); break;
        case 12: beh_leave(i); break;
        case 14: beh_dive(i); break;
        case 15: beh_drop(i); break;
        case 16: beh_arrive(i); break;
        case 17: beh_close_in(i); break;
        case 18: beh_ghost(i); break;
        case 19: beh_hold(i); break;
        case 20: beh_timed_exit(i); break;
        case 21: beh_escort_count(i); break;
        case 22: beh_turn_away(i); break;
        default: break;
        }
        if (mem_r8(a + 61) == 255) {
            const u32 v = mem_r32(a);
            mem_w8(a + 60, 255);
            mem_w32(a, v | 0x200000u);
        }
    }
}

/* 800505DC */
void goal_clamp(u32 i, u32 p)
{
    
    GUEST_FRAME(f, 24);
    goal_clamp_y(i, p);
    const u32 area = mem_r32(K_AREA);
    s32 lo = mem_r32s(area + 16) + 0x4000000;
    if (mem_r32s(p) < lo) mem_w32(p, ((u32)(lo)));
    s32 hi = mem_r32s(area + 20) - 0x4000000;
    if (hi < mem_r32s(p)) mem_w32(p, ((u32)(hi)));
    lo = mem_r32s(area + 24) + 0x4000000;
    if (mem_r32s(p + 8) < lo) mem_w32(p + 8, ((u32)(lo)));
    hi = mem_r32s(area + 28) - 0x4000000;
    if (hi < mem_r32s(p + 8)) mem_w32(p + 8, ((u32)(hi)));
}

/* 80050690 */
void goal_clamp_y(u32 i, u32 p)
{
    
    const u32 sk = mem_r32(srec(i) + 24);
    const s32 bottom = mem_r32s(sk + 8);
    if (bottom < mem_r32s(p + 4)) mem_w32(p + 4, ((u32)(bottom)));
    const s32 top = mem_r32s(sk + 4);
    if (mem_r32s(p + 4) < top) mem_w32(p + 4, ((u32)(top)));
}

/* 8004F4D8 */
void beh_patrol(u32 i)
{
    
    GUEST_FRAME(f, 24);
    const u32 a = ai_rec(i);
    if (!mem_r8(a + 62)) {
        mem_w8(a + 62, 1);
        copy_words(a + 104, a + 68, 4);
        goal_clamp(i, a + 104);
        mem_w8(a + 97, 0);
    }
    mem_w8(a + 99, (mem_r32(a) & 0x2000000u) ? 5 : 0);
}

/* 8004ED9C */
void beh_pursue(u32 i)
{
    
    GUEST_FRAME(f, 24);
    const u32 a = ai_rec(i);
    const u32 t = slot(mem_r8(a + 63));
    if (fight_flies(i)) return;                     /* (dogfight.c) */
    if (!mem_r8(a + 62)) mem_w8(a + 62, 1);
    for (u32 k = 0; k < 12; k += 4) mem_w32(a + 104 + k, mem_r32(t + 8 + k) + mem_r32(t + 56 + k));
    copy_words(a + 120, t + 24, 2);
    goal_clamp(i, a + 104);
    mem_w8(a + 99, 4);
    mem_w8(a + 97, 4);
}

/* 8004EE68 */
void beh_station(u32 i)
{
    
    GUEST_FRAME(f, 40);
    spill(FRAME_AT(f, 0x10), i);
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    const u32 t = slot(mem_r8(a + 63));
    if (!mem_r8(a + 62)) mem_w8(a + 62, 1);
    from_local(t + 8, a + 68, a + 104);
    goal_clamp(i, a + 104);
    if (mem_r32s(a + 136) >= 0x2000) {
        mem_w8(a + 99, 4);
    } else {
        set_bits(sflag(i), 0x20u);
        mem_w8(a + 99, 0);
    }
    u32 mode = 7;
    if (!(mem_r8(e) & 0x40u) && !mem_r8(a + 63)) mode = 4;
    mem_w8(a + 97, mode);
}

/* 8004EF80 */
void beh_formation(u32 i)
{
    
    GUEST_FRAME(f, 32);
    const u32 a = ai_rec(i);
    const u32 t = slot(mem_r8(a + 63));
    if (!mem_r8(a + 62)) mem_w8(a + 62, 1);
    from_local(t + 8, a + 68, a + 104);
    goal_clamp(i, a + 104);
    mem_w8(a + 99, mem_r32s(a + 136) >= 0x2000 ? 4 : 7);
    mem_w8(a + 97, 5);
}

/* 8004F034 */
void beh_attack(u32 i)
{
    
    GUEST_FRAME(f, 24);
    const u32 a = ai_rec(i);
    const u32 t = slot(mem_r8(a + 63));
    if (fight_flies(i)) return;                     /* (dogfight.c) */
    if (!mem_r8(a + 62)) mem_w8(a + 62, 1);
    copy_words(a + 104, t + 8, 4);
    goal_clamp(i, a + 104);
    mem_w8(a + 99, 4);
    mem_w8(a + 97, 6);
}

/* 8004F0C8 */
void beh_attack_player(u32 i)
{
    
    GUEST_FRAME(f, 24);
    const u32 a = ai_rec(i);
    const u32 r = srec(i);
    const u32 e = slot(i);
    const u32 pl = slot(0);
    const u32 sk = mem_r32(r + 24);
    const u32 fp = mem_r32(r + 20);
    const u32 ph = mem_r8(a + 62);
    const u32 diff = mem_r32(mem_r32(G_SCENE) + 916);
    if (!ph) {
        mem_w8(a + 62, 1);
        const u32 t = mem_r16(sk + 14);
        mem_w16(a + 64, t);
        if (((s32)(diff)) >= 2) mem_w16(a + 64, ((u32)(((s16)(t)) >> 1)));
        mem_w32(a + 108, mem_r32(pl + 12));
        return;
    }
    if (ph == 1) {
        mem_w8(a + 63, 0);
        const s32 tb = mem_r8(mem_r32(G_WORLD) + 12);
        mem_w32(a + 104, mem_r32(pl + 8) + (mem_r32(pl + 56) << 12));
        mem_w32(a + 112, mem_r32(pl + 16) + (mem_r32(pl + 64) << 12));
        if (((s32)(mem_r32(mem_r32(G_SCENE) + 916))) >= 2) {
            const s32 k = (tb << 6) & 0x3FFF;
            const s32 reach = mem_r8(sk + 1);
            mem_w32(a + 104, mem_r32(a + 104) + ((u32)((sin_at(k) * reach) << 12)));
            mem_w32(a + 112, mem_r32(a + 112) + ((u32)((cos_at(k) * reach) << 12)));
        }
        goal_clamp(i, a + 104);
        mem_w8(a + 99, 4);
        mem_w8(a + 97, 3);
        const u32 t = mem_r16(a + 64) - 1u;
        mem_w16(a + 64, t);
        if (!(t & 0xFFFFu)) mem_w8(a + 62, 2);
        return;
    }
    if (ph == 3) {
        if (mem_r32(a) & 0x400000u) mem_w8(a + 61, 255);
        return;
    }
    if (ph != 2) return;
    mem_w8(a + 62, 3);
    const u32 kind = mem_r32(fp);
    if (kind == 3) return;
    u32 st = 12;
    const u32 tk = tick();
    const s32 mi = mission();
    if (kind == 1) {
        s32 turn = mem_r16s(fp + 20);
        if (!turn) turn = 4096;
        if (!(tk & 1u)) turn = -turn;
        mem_w16(a + 120, 2048);
        mem_w16(a + 122, 0);
        mem_w16(a + 124, ((u32)(turn)));
    } else if (sea_mission(mi)) {
        mem_w16(a + 120, 0x2000);
        mem_w16(a + 122, 0);
        mem_w16(a + 124, ((u32)(((tk & 1u) ? -4096 : 4096) - mem_r16(e + 28))));
    } else if (mem_r8(sk) < 2 || (tk & 7u)) {
        if (mem_r8(sk) && (tk & 7u) == 1) {
            static const u32 kTricks[4] = {10, 11, 13, 14};
            st = kTricks[mem_r32(e + 8) & 3u];
        } else {
            mem_w32(a + 120, 0x2000);
            mem_w16(a + 124, ((u32)((lib_rand() & 0x3FFF) - 0x2000)));
        }
    } else {
        st = 15;
        switch (mem_r32(e + 8) & 3u) {
        case 0: mem_w16(a + 120, 4096); mem_w16(a + 122, 0); mem_w16(a + 124, 0); break;
        case 1: mem_w16(a + 120, 0x2000); mem_w16(a + 122, 0); mem_w16(a + 124, 0); break;
        case 2: mem_w32(a + 120, 4096); mem_w16(a + 124, 4096); break;
        default:
            mem_w16(a + 122, 0);
            mem_w16(a + 120, (mem_r16(e + 12) & 0x1FFFu) + 0x2000);
            mem_w16(a + 124, mem_r16(e + 16) & 0x1FFFu);
            break;
        }
    }
    mem_w8(a + 99, st);
    mem_w8(a + 97, 0);
}

/* 8004F570 */
void beh_evade(u32 i)
{
    
    GUEST_FRAME(f, 48);
    spill(FRAME_AT(f, 0x18), 184 * i);
    const u32 r = srec(i);
    const u32 sk = mem_r32(r + 24);
    const u32 fp = mem_r32(r + 20);
    const u32 a = ai_rec(i);
    const u32 wobj = mem_r32(G_WEAPONS) + 164 * mem_r8(mem_r32(G_WEAPONS) + i + 8);
    const u32 wp = wobj + 200;
    const u32 e = slot(i);
    if (!mem_r8(a + 62)) {
        const u32 k = mem_r32(fp);
        if (k && k != 5 && k != 2 && k != 1) mem_w8(a + 61, 255);
        mem_w8(a + 62, 1);
        mem_w16(a + 64, mem_r16(sk + 18) + mem_r16(sk + 16) - (mem_r8(sk + 1) - 22u));
        if (~mem_r32(sflag(i)) & 0x800000u) {
            const u32 w = mem_r32(wobj + 308);
            if ((w & 0x3Fu) && (w & 0x40u)) mem_w8(a + 62, 16);
        }
        if (mem_r8(a + 28) == 10 && (tick() & 3u)) mem_w8(a + 62, 7);
    }
    const u32 t = mem_r16(a + 64) - 1u;
    mem_w16(a + 64, t);
    if (((s16)(t)) <= 0) mem_w8(a + 61, 255);
    if (mem_r8(a + 62) == 16) {
        mem_w8(e + 5, mem_r8(e + 5) | 8u);
        mem_w8(a + 99, 0);
        mem_w8(a + 97, 0);
        return;
    }
    if (mem_r16s(sk + 18) < mem_r16s(a + 64)) return;
    mem_w8(e + 5, mem_r8(e + 5) | 8u);
    const u32 ph = mem_r8(a + 62);
    if (ph == 7) {
        const u32 pl = slot(0);
        copy_words(a + 104, pl + 8, 4);
        copy_words(a + 120, pl + 24, 2);
        mem_w8(a + 99, 4);
        mem_w8(a + 97, 6);
        return;
    }
    if (ph == 3) {
        switch (mem_r32(mem_r32(G_SCENE) + 916)) {
        case 3: mem_w8(a + 62, 1); break;
        case 2: mem_w8(a + 99, 0); if (mem_r16s(a + 102) == 60) mem_w8(a + 62, 1); break;
        case 1: mem_w8(a + 99, 0); if (mem_r16s(a + 102) == 90) mem_w8(a + 62, 1); break;
        case 0: mem_w8(a + 99, 0); break;
        default: break;
        }
    }
    if (mem_r8(a + 62) == 2 && mem_r8(a + 99) == 255) {
        mem_w8(a + 99, 50);
        mem_w8(a + 97, mem_r8(a + 28) == 10 ? 1 : 0);
        mem_w8(a + 62, 3);
    }
    if (mem_r8(a + 62) != 1 || mem_r16s(sk + 18) < mem_r16s(a + 64)) return;
    mem_w8(a + 62, 2);
    const u32 dd = mem_r32(mem_r32(G_SCENE) + 916) & 3u;
    const s32 rnd = ((s16)((lib_rand() & 0x3FFF) - 0x2000));
    const u32 k = mem_r32(fp);
    s32 turn = rnd;
    if (k == 1) {
        s32 v = mem_r16s(fp + 20);
        if (!v) v = 4096;
        if (!(tick() & 1u)) v = -v;
        mem_w16(a + 124, ((u32)(v)));
        mem_w16(a + 120, 2048);
        mem_w8(a + 99, 12);
        mem_w16(a + 122, 0);
        mem_w8(a + 97, mem_r8(a + 28) == 10 ? k : 0);
        return;
    }
    const s32 mi = mission();
    if (sea_mission(mi)) {
        turn = ((tick() & 1u) ? -4096 : 4096) - mem_r16(e + 28);
    } else if (dd == 3) {
        const s32 d = mem_r32s(wp + 104);
        if (d < 1024) turn = rnd >> 3;
        else if (d < 2048) turn = rnd >> 2;
        else if (d < 4096) turn = rnd >> 1;
    } else if (!((dd || mem_r8(sk) == 3) && mem_r8(sk))) {
        const s32 roll = mem_r16s(e + 28);
        if (absv(roll) >= 4097) {
            mem_w16(a + 120, 0);
            mem_w16(a + 122, 0);
            mem_w8(a + 99, 12);
            mem_w16(a + 124, ((u32)(-roll)));
            mem_w8(a + 97, mem_r8(a + 28) == 10 ? 1 : 0);
            return;
        }
        turn = (roll <= 0 ? 4096 : -4096) - roll;
    }
    const u32 reach = mem_r8(sk + 1);
    const u32 shift = mem_r32(K_BREAK_SHIFT + 4 * dd);
    const u32 base = mem_r32(K_BREAK_TURN + 4 * dd);
    mem_w8(a + 99, 12);
    mem_w16(a + 120, base + (reach << (shift & 31u)));
    mem_w16(a + 122, 0);
    mem_w16(a + 124, ((u32)(turn)));
    mem_w8(a + 97, mem_r8(a + 28) == 10 ? 1 : 0);
}

/* 8004FB28 */
void beh_level_out(u32 i)
{
    
    const u32 a = ai_rec(i);
    if (mem_r8(a + 62)) {
        if (mem_r32(a) & 0x400000u) mem_w8(a + 61, 255);
    } else {
        mem_w8(a + 62, 1);
        mem_w8(a + 99, 30);
    }
    mem_w8(a + 97, mem_r8(a + 100) ? 0 : 2);
}

/* 8004FBA4 */
void beh_return(u32 i)
{
    
    const u32 a = ai_rec(i);
    if (mem_r8(a + 62)) {
        if (mem_r32(a) & 0x400000u) mem_w8(a + 61, 255);
    } else {
        mem_w8(a + 62, 1);
        mem_w8(a + 99, 31);
    }
}

/* 8004FC04 */
void beh_leave(u32 i)
{
    
    GUEST_FRAME(f, 24);
    const u32 a = ai_rec(i);
    if (!mem_r8(a + 62)) {
        const u32 k = mem_r32(mem_r32(srec(i) + 20));
        s32 st;
        if (k == 1 || k == 3) {
            st = 43;
        } else {
            const s32 kind = wing_type(i);
            if (kind == 26) st = 42;
            else if (kind == 44) st = 40;
            else st = lib_rand() % 3 + 40;
        }
        mem_w8(a + 99, ((u32)(st)));
        mem_w8(a + 62, 1);
    }
    mem_w8(a + 97, 9);
}

/* 8004FCF0 */
void beh_dive(u32 i)
{
    
    const u32 a = ai_rec(i);
    if (!mem_r8(a + 62)) {
        mem_w8(a + 62, 1);
        mem_w8(a + 99, 25);
    }
    mem_w8(a + 97, 9);
}

/* 8004FD38 */
void beh_drop(u32 i)
{
    
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    if (!mem_r8(a + 62)) {
        mem_w8(a + 62, 1);
        mem_w32(e + 12, mem_r32(e + 12) - 0x1000000u);
        mem_w8(a + 99, 26);
    }
    mem_w8(a + 97, 9);
}

/* 8004FD9C */
void beh_arrive(u32 i)
{
    
    GUEST_FRAME(f, 32);
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    if (!mem_r8(a + 62)) {
        s32 base = 0;
        const s32 s = last_wave_slot();
        if (s != -1 && mem_r32s(slot(((u32)(s))) + 8) < 0) base = 3;
        const u32 k = ((u32)(base + lib_rand() % 3));
        mem_w32(e + 8, mem_r32(K_SPAWN_X + 4 * k));
        const u32 z = mem_r32(K_SPAWN_Z + 4 * k);
        mem_w16(e + 24, 4096);
        mem_w16(e + 26, 0x2000);
        mem_w16(e + 28, 0);
        mem_w32(e + 16, z);
        mem_w8(a + 62, 1);
    }
    u32 ph = mem_r8(a + 62);
    if (ph == 1) {
        mem_w8(a + 97, 9);
        mem_w8(a + 99, 26);
        if (mem_r32s(e + 12) < -20971520) mem_w8(a + 62, 2);
        ph = mem_r8(a + 62);
    }
    if (ph == 2) {
        mem_w8(a + 97, 0);
        mem_w8(a + 99, 0);
        if (mem_r32s(e + 16) < -536870912) {
            mem_w8(a + 62, 3);
            mem_w32(a + 108, ((u32)(-419430400)));
            mem_w32(a + 112, ((u32)(-956301312)));
            mem_w32(a + 104, mem_r32(e + 8));
        }
    }
    if (mem_r8(a + 62) == 3) {
        mem_w8(a + 97, 0);
        mem_w8(a + 99, 5);
        if (mem_r32s(e + 12) < -419430400) {
            mem_w8(a + 62, 4);
            msn_vm_exec(mem_r32(mem_r32(G_MISSION_DATA) + 328));
        }
    }
}

/* 80048A80 */
s32 last_wave_slot(void)
{
    
    const u32 sc = mem_r32(G_SCENE);
    s32 n = ((s32)(mem_r8(sc + 962))) - 1;
    if (n < 0) return -1;
    for (u32 at = ((u32)(8 * n + 1864));; at -= 8) {
        --n;
        if (!mem_r8(sc + at + 1)) return mem_r8(sc + at + 6);
        if (n < 0) return -1;
    }
}

/* 8004FF88 */
void beh_close_in(u32 i)
{
    
    GUEST_FRAME(f, 24);
    const u32 a = ai_rec(i);
    const u32 e = slot(i);
    const u32 t = slot(mem_r8(a + 63));
    u32 ph = mem_r8(a + 62);
    if (!ph) {
        mem_w8(a + 62, 1);
        mem_w8(a + 99, 4);
        mem_w8(a + 97, 0);
        ph = mem_r8(a + 62);
    }
    if (ph != 1) return;
    copy_words(a + 104, t + 8, 4);
    if (mem_r32s(a + 136) >= 8193) {
        const s32 s = mem_r16s(G_SIN_COS + ((tick() << 8) & 0x7F00u));
        const s32 yaw = mem_r16(e + 26);
        const s32 dz = cos_at(yaw) * s;
        mem_w32(e + 8, mem_r32(e + 8) + ((u32)((sin_at(yaw) * s) >> 14)));
        mem_w32(e + 16, mem_r32(e + 16) + ((u32)(dz >> 14)));
    }
    if (mem_r32s(a + 136) < 512) msn_vm_exec(mem_r32(mem_r32(G_MISSION_DATA) + 328));
}

/* 800500EC */
void beh_ghost(u32 i)
{
    
    const u32 a = ai_rec(i);
    if (!mem_r8(a + 62)) {
        mem_w8(a + 99, 27);
        mem_w8(a + 97, 9);
        mem_w8(a + 62, 1);
    }
}

/* 80050134 */
void beh_hold(u32 i)
{
    
    const u32 a = ai_rec(i);
    if (!mem_r8(a + 62)) {
        mem_w16(a + 128, 0);
        mem_w16(a + 130, 0);
        mem_w16(a + 132, 0);
        mem_w8(a + 62, 1);
    }
    mem_w8(a + 97, 8);
    mem_w8(a + 99, 0);
}

/* 80050184 */
void beh_timed_exit(u32 i)
{
    
    const u32 a = ai_rec(i);
    const u32 ph = mem_r8(a + 62);
    if (ph == 1) {
        if (!mem_r16(a + 64)) mem_w8(a + 62, 2);
    } else if (ph == 2) {
        mem_w8(a + 99, 52);
        mem_w32(a + 108, 0);
        mem_w32(a + 104, 0);
        mem_w32(a + 112, mission() == 31 ? 0x200000u : 0x800000u);
        mem_w8(a + 62, 3);
    } else if (ph) {
        if (mem_r32(a) & 0x400000u) {
            mem_w8(a + 61, 255);
            mem_w32(srec(i) + 36, 0xFFFFFFFFu);
        }
    } else {
        const s32 mi = mission();
        mem_w8(a + 99, 50);
        u32 t;
        switch (mi) {
        case 7: t = 150; break;
        case 31: t = 360; break;
        case 41: t = i == 2 ? 240 : 420; break;
        default: t = mi == 50 ? 210 : 40; break;
        }
        mem_w16(a + 64, t);
        mem_w8(a + 62, 1);
    }
    mem_w8(a + 97, 9);
    if (mem_r16s(a + 64) > 0) mem_w16(a + 64, mem_r16(a + 64) - 1u);
}

/* 800502D4 */
void beh_escort_count(u32 i)
{
    
    GUEST_FRAME(f, 24);
    const u32 a = ai_rec(i);
    const u32 ph = mem_r8(a + 62);
    const u32 w4 = mem_r32(G_WORLD) + 4;
    if (ph) {
        if (ph == 1) {
            mem_w8(a + 99, 12);
            mem_w16(a + 124, 2048);
            mem_w16(a + 120, 1024);
            mem_w16(a + 122, 0);
            mem_w8(a + 62, 2);
        } else if (ph == 2) {
            if (mem_r32(a) & 0x400000u) mem_w8(a + 62, 3);
        } else if (ph == 3) {
            mem_w8(a + 99, 0);
        }
    } else {
        mem_w8(a + 99, 0);
        if (mem_r32(w4) & 0x800u) mem_w16(a + 64, mem_r16(a + 64) + 1u);
        if (mem_r16s(a + 64) >= 151) mem_w8(a + 62, 1);
    }
    const s32 mi = mission();
    if (mem_r32(w4) & 0x800u) {
        const u32 rel = mem_r32(G_RELATION + 4 * i);
        const u32 msn = mem_r32(G_MISSION);
        if (mem_r32s(rel + 4) < 4097 || (mem_r32(rel) & 2u)) {
            if (!(mem_r16(msn + 8) & 0xFu)) hud_message(mi == 7 ? 7 : mi == 44 ? 8 : 6);
            mem_w8(mem_r32(G_MISSION) + 10, 1);
            const u32 msn2 = mem_r32(G_MISSION);
            mem_w16(msn2 + 8, mem_r16(msn2 + 8) + 1u);
        } else {
            mem_w8(msn + 10, 0);
            const u32 msn2 = mem_r32(G_MISSION);
            mem_w16(msn2 + 8, mem_r16(msn2 + 8) - 1u);
        }
    }
    if ((mem_r32(w4) & 0x2000u) && mem_r8(mem_r32(G_MISSION) + 47) == 1 && !(tick() & 0xFu))
        hud_message(mi == 7 ? 15 : mi == 44 ? 16 : 14);
    mem_w8(a + 97, 8);
}

/* 8004291C */
void hud_message(u32 k)
{
    
    mem_w8(K_HUD_MESSAGE, 1);
    mem_w8(K_HUD_MESSAGE + 1, k + 12);
    mem_w16(K_HUD_MESSAGE + 2, 0);
}

/* 80050534 */
void beh_turn_away(u32 i)
{
    
    const u32 a = ai_rec(i);
    const u32 ph = mem_r8(a + 62);
    if (!ph) {
        mem_w8(a + 99, 0);
        mem_w8(a + 62, 1);
    } else if (ph == 1) {
        mem_w8(a + 99, 12);
        mem_w16(a + 124, ((u32)(-2048)));
        mem_w16(a + 120, 2048);
        mem_w16(a + 122, 0);
        mem_w8(a + 62, 2);
    } else if (ph == 2) {
        if (mem_r32(a) & 0x400000u) mem_w8(a + 62, 3);
    } else if (ph == 3) {
        mem_w8(a + 99, 0);
    }
    mem_w8(a + 97, 8);
}

/* 80047A54 */
void ai_weapons(void)
{
    
    GUEST_FRAME(f, 32);
    for (u32 i = 2; i < 32; ++i) {
        const u32 sf = sflag(i);
        if (~mem_r32(sf) & 0x10000u) continue;
        mem_w32(sf, mem_r32(sf) & ~0x10000u);
        if (mem_r8(ai_rec(i) + 96) == 255) return;
        if (ai_gun(i) == 1 || fight_fires_near(i)) ai_missile(i);      /* (dogfight.c) */
    }
}

/* 80047B00 */
u32 ai_gun(u32 i)
{
    
    GUEST_FRAME(f, 40);
    u32 hits = 0;
    const u32 a = ai_rec(i);
    const u32 r = srec(i);
    const u32 gun = mem_r32(r + 32);
    const u32 e = slot(i);
    if (!gun) return 1;
    if (mem_r32(a + 160) >= mem_r32(gun + 4)) {
        mem_w16(a + 92, 0);
        return 1;
    }
    const u32 level = mem_r8(mem_r32(r + 24));
    const u32 off = mem_r16(a + 180);
    if (level == 1) {
        if (off - 257u < 0xEFFu) hits = 1;
    } else if (level == 2 || level == 3) {
        if (mem_r16s(a + 180) < 4096) hits = 1;
    } else if (level == 0) {
        if (off - 2049u < 0x17FFu) hits = 1;
    }
    const s32 aimed = fight_gun(i);                 /* (dogfight.c) */
    if (aimed >= 0) hits = (u32)aimed;
    const u32 cnt = mem_r32(a + 92);
    switch (mem_r16(gun)) {
    case 1: case 4: if ((cnt & 0x41u) == 64) ++hits; break;
    case 2: if ((cnt & 0x43u) == 64) ++hits; break;
    case 3: if ((cnt & 0x27u) == 32) ++hits; break;
    case 5:
        if ((cnt & 0x50u) == 0x50u) {
            if (mem_r16(a + 92) & 1u) ++hits;
            gun_ray(e + 8, e + 24, (mem_r16(a + 92) & 0xFu) << 6, 0);
            if (!(mem_r16(a + 92) & 0xFu)) sound_at(13, e + 8, 0);
        }
        break;
    case 6: if ((cnt & 0x13u) == 16) ++hits; break;
    default: break;
    }
    if (hits == 2) bullet_request(mem_r32(e), e + 8, e + 56, mem_r16(gun) - 1u);
    mem_w16(a + 92, mem_r16(a + 92) + 1u);
    return 0;
}

/* 80047D68 */
void ai_missile(u32 i)
{
    
    GUEST_FRAME(f, 48);
    const u32 a = ai_rec(i);
    const u32 r = srec(i);
    const u32 e = slot(i);
    const u32 t = slot(mem_r8(a + 96));
    const u32 ms = mem_r32(r + 28);
    const u32 sk = mem_r32(r + 24);
    if (!ms || !mem_r16(ms)) return;
    if (mission() == 23 && !mem_r32(mem_r32(G_WORLD) + 8)) {
        if (mem_r32s(e + 12) > -62914560) return;
        if (absv(mem_r32s(e + 8)) <= 155647999) return;
        if (absv(mem_r32s(e + 16)) <= 155647999) return;
    }
    const u32 w = mem_r32(G_WEAPONS);
    const u32 tg = mem_r8(a + 96);
    if (tg >= 32) {
        if (mem_r32(w + 4) & (1u << ((tg - 32) & 31u))) {
            mem_w16(a + 94, 0);
            return;
        }
    } else if ((mem_r32(w) & (1u << tg)) && !enemy_joins(i)) {     /* (dogfight.c) */
        mem_w16(a + 94, 0);
        return;
    }
    const u32 reach = (u32)wing_reach(i, mem_r32s(ms + 8)), far = mem_r32(a + 160);
    if (!(mem_r16s(a + 180) < mem_r32s(ms + 4) && reach >= far) || (far > reach / 5 * 4 && (u32)cloud_reach((s32)reach, t + 8) < far)) {
        mem_w16(a + 94, 0);
        return;
    }
    mem_w16(a + 94, mem_r16(a + 94) + 1u);
    s32 interval = mem_r16s(sk + 22);
    if (mem_r32(e) & 0x80u) {
        const s32 d = mem_r32s(mem_r32(G_SCENE) + 916);
        if (!d) interval *= 2;
        if (d >= 2) {
            interval >>= 1;
            if (interval < 60) interval = 60;
        }
    }
    interval = enemy_patience(i, wing_patience(i, interval));
    if (interval < 0x7FFF && cloud_cover(e + 8)) interval += interval / 2;      /* (from inside a cloud it takes longer: hud.c) */
    if (mem_r16s(a + 94) >= interval || (mem_r8(a + 96) && (~mem_r16(sflag(mem_r8(a + 96))) & 0x400u))) {
        u32 k = mem_r16(ms);
        if (k == 3 && (mem_r32(sflag(mem_r8(a + 96))) & 0x400u)) k = 1;
        const u32 owner = mem_r32(e), target = mem_r32(t);
        switch (wing_fired(i, mem_r8(a + 96)) || enemy_fired(i, mem_r8(a + 96)) ? 0 : k) {
        case 1: case 4: {
            u32 lv = 0;
            if (mem_r32(mem_r32(G_SCENE) + 916) || !(mem_r32(e) & 0x80u)) lv = mem_r8(mem_r32(srec(i) + 24));
            u32 flags;
            if (lv == 1) flags = 258;
            else if (lv == 2) flags = 65794;
            else if (lv == 3) flags = ((mem_r32(e) & 0x40u) || mem_r32(mem_r32(G_SCENE) + 916) == 3) ? 131586 : 66050;
            else if (lv == 0) flags = 134217730;
            else flags = 66050;
            spawn_weapon(owner, e + 8, e + 56, ((s32)(target)), flags);
            break;
        }
        case 2: launch_sam_12(owner, e + 8, e + 56, target); break;
        case 3: launch_sam_13(owner, e + 8, e + 56, target); break;
        case 8: launch_rocket_18(owner, e + 8, e + 56, target); break;
        case 9: launch_rocket_19(owner, e + 8, e + 56, target); break;
        default: break;
        }
        mem_w16(a + 94, 0);
        if (mem_r32(sflag(i)) & 0x800000u) {
            if ((mem_r32(slot(i)) & 0x40u) && mem_r8(a + 96) < 32) radio_call(3, 0, mem_r8(mem_r32(srec(i) + 16) + 3), 0);
            if (mem_r32(slot(i)) & 0x80u) radio_call(7, 0, mem_r8(mem_r32(srec(i) + 16) + 3), 0);
        }
        if (mem_r8(a + 96)) return;
    } else if (mem_r8(a + 96)) {
        return;
    }
    s32 n = mem_r16s(a + 94);
    const s32 quarter = interval >> 2;
    if ((interval >> 1) < n) {
        if (n < mem_r16s(sk + 22)) mem_w32(K_ALERT_FLAG, mem_r32(K_ALERT_FLAG) | 1u);
        n = mem_r16s(a + 94);
    }
    if (n != quarter) return;
    if ((mem_r32(sflag(i)) & 0x800000u) && (mem_r32(e) & 0x80u))
        radio_call(6, 0, mem_r8(mem_r32(mem_r32(G_SLOT_RECORDS) + 64 * i + 16) + 3), 0);
    else
        radio_call(0, 0, 0, 0);
}

/* 80082D38 */
void spark_shower(u32 pos, u32 vel)
{
    
    GUEST_FRAME(f, 32);
    record_motion(4, 8, pos, vel);
    spark_shower_fx(pos, vel);
}

/* 80082C1C */
void spark_shower_fx(u32 pos, u32 vel)
{
    
    GUEST_FRAME(g2, 40);
    const u32 p = fx_flashes();
    if (!p) return;
    const s32 vx = mem_r32s(vel), vy = mem_r32s(vel + 4), vz = mem_r32s(vel + 8);
    mem_w32(p + 4, ((u32)(mem_r32s(pos) - vx)));
    mem_w32(p + 8, ((u32)(mem_r32s(pos + 4) - vy)));
    mem_w16(p + 22, 135);
    mem_w32(p + 12, ((u32)(mem_r32s(pos + 8) - vz)));
    const s32 r = lib_rand();
    mem_w16(p, ((u32)((r & 1) + 4)));
    mem_w16(p + 2, ((u32)((r & 3) + 40)));
    mem_w16(p + 16, ((u32)(((0 - vx) >> 6) - 64 + (r & 0x7F))));
    mem_w16(p + 18, ((u32)(((0 - vy) >> 6) - 64 + ((r >> 3) & 0x7F))));
    mem_w16(p + 20, ((u32)(((0 - vz) >> 6) - 64 + ((r >> 6) & 0x7F))));
    mem_w16(p + 24, 273);
    mem_w16(p + 26, ((u32)((r & 0x3F) + 240)));
}

/* 80081C30 */
void smoke(u32 pos, u32 vel, u32 c, u32 kind)
{
    
    GUEST_FRAME(f, 32);
    u32 k = kind;
    if (k < 2 && (mem_r32(mem_r32(G_WORLD)) & 0x100u)) {
        k = 1;
        c = 0;
    }
    switch (k) {
    case 1: if (c & 1u) return; break;
    case 0: if (c & 3u) return; break;
    case 2: if ((c & 3u) || (lib_rand() & 1)) return; break;
    case 3: if ((c & 1u) || !(lib_rand() & 3)) return; break;
    default: break;
    }
    mem_w8(record_motion(4, 2, pos, vel) + 2, k);
    smoke_fx(pos, vel, k);
}

/* 80081BC8 */
void smoke_fx(u32 pos, u32 vel, u32 k)
{
    
    GUEST_FRAME(g2, 40);
    static const u32 kFns[4] = {0x8008136Cu, 0x8008158Cu, 0x80081760u, 0x80081994u};
    for (u32 j = 0; j < 4; ++j) mem_w32(FRAME_AT(g2, 0x10 + 4 * j), kFns[j]);
    switch (k) {
    case 0: smoke_fire(pos, vel); break;
    case 1: smoke_flash(pos, vel); break;
    case 2: smoke_black(pos, vel); break;
    case 3: smoke_trail_light(pos, vel); break;
    default: break;
    }
}

static s32 u8of(s32 v)
{ return v & 0xFF; }

static s32 mix(s32 r)
{ return (r >> 8) | (r << 7); }

/* 8008136C */
void smoke_fire(u32 pos, u32 vel)
{
    
    GUEST_FRAME(f, 56);
    const s32 vx = mem_r32s(vel), vy = mem_r32s(vel + 4), vz = mem_r32s(vel + 8);
    const s32 x = mem_r32s(pos) + ((lib_rand() & 0x7F) << 11);
    const s32 y = mem_r32s(pos + 4) + ((lib_rand() & 0x7F) << 11);
    const s32 z = mem_r32s(pos + 8) + ((lib_rand() & 0x7F) << 11);
    const s32 r = lib_rand();
    { const u32 p = fx_flashes(); if (p) {
        mem_w32(p, 2621440);
        mem_w16(p + 24, 528);
        mem_w32(p + 4, ((u32)(x)));
        mem_w32(p + 8, ((u32)(y)));
        mem_w32(p + 12, ((u32)(z)));
        mem_w16(p + 22, 0);
        mem_w16(p + 26, ((u32)((r & 0x3F) + 128)));
    } }
    if (r & 1) {
        { const u32 p = fx_flashes(); if (p) {
            mem_w32(p, 851967);
            mem_w32(p + 4, ((u32)(x - vx)));
            mem_w32(p + 8, ((u32)(y - vy)));
            mem_w32(p + 12, ((u32)(z - vz)));
            mem_w16(p + 24, 256);
            mem_w16(p + 22, 0);
            mem_w16(p + 26, ((u32)(((r >> 3) & 0x3F) + 88)));
        } }
    }
    if (!(r & 3)) return;
    const u32 d = fx_debris();
    if (!d) return;
    mem_w32(d + 4, ((u32)(x)));
    mem_w32(d + 8, ((u32)(y)));
    mem_w32(d + 12, ((u32)(z)));
    const s32 s = lib_rand();
    mem_w16(d + 16, ((u32)((vx >> 8) - 128 + u8of(s))));
    mem_w16(d + 18, ((u32)((vy >> 8) - 128 + u8of(s >> 3))));
    mem_w16(d + 20, ((u32)((vz >> 8) - 128 + u8of(s >> 6))));
    if (s & 1) {
        mem_w32(d, 1179648);
        mem_w16(d + 22, 139);
        mem_w16(d + 24, 5380);
        mem_w16(d + 26, ((u32)((s & 0x1F) + 100)));
    } else {
        mem_w32(d, 1966080);
        mem_w16(d + 22, 396);
        mem_w16(d + 24, 0);
        mem_w16(d + 26, ((u32)((s & 7) + 20)));
    }
}

/* 8008158C */
void smoke_flash(u32 pos, u32 vel)
{
    
    GUEST_FRAME(f, 56);
    const s32 vx = mem_r32s(vel), vy = mem_r32s(vel + 4), vz = mem_r32s(vel + 8);
    const s32 x = mem_r32s(pos) + vx, z = mem_r32s(pos + 8) + vz, y = mem_r32s(pos + 4) + vy;
    const s32 r = lib_rand();
    { const u32 p = fx_flashes(); if (p) {
        mem_w16(p, 0xFFFF);
        mem_w16(p + 2, ((u32)((r & 7) + 9)));
        mem_w32(p + 4, ((u32)(x + ((u8of(r) - 128) << 9))));
        mem_w32(p + 8, ((u32)(y + ((u8of(r >> 3) - 128) << 9))));
        mem_w32(p + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 9))));
        mem_w16(p + 24, 256);
        mem_w16(p + 22, 0);
        mem_w16(p + 26, ((u32)((r & 0x3F) + 90)));
    } }
    if (!(r & 1)) return;
    const u32 d = fx_debris();
    if (!d) return;
    mem_w16(d, 0);
    mem_w16(d + 2, ((u32)((r & 7) + 16)));
    mem_w32(d + 4, ((u32)(x)));
    mem_w32(d + 8, ((u32)(y)));
    mem_w32(d + 12, ((u32)(z)));
    const s32 s = lib_rand();
    mem_w16(d + 16, ((u32)((vx >> 8) - 64 + (s & 0x7F))));
    mem_w16(d + 18, ((u32)((vy >> 8) - 64 + ((s >> 3) & 0x7F))));
    mem_w16(d + 20, ((u32)((vz >> 8) - 64 + ((s >> 6) & 0x7F))));
    if (s & 1) {
        mem_w16(d + 22, 141);
        mem_w16(d + 24, 5380);
        mem_w16(d + 26, ((u32)((s & 0x3F) + 150)));
    } else {
        mem_w16(d + 22, 396);
        mem_w16(d + 24, 0);
        mem_w16(d + 26, ((u32)((s & 7) + 20)));
    }
}

/* 80081760 */
void smoke_black(u32 pos, u32 vel)
{
    
    GUEST_FRAME(f, 48);
    const s32 vx = mem_r32s(vel), vy = mem_r32s(vel + 4), vz = mem_r32s(vel + 8);
    const s32 x = mem_r32s(pos) + vx, y = mem_r32s(pos + 4) + vy, z = mem_r32s(pos + 8) + vz;
    const s32 dx = (0 - vx) >> 11, dy = (0 - vy) >> 11, dz = (0 - vz) >> 11;
    { const u32 p = fx_flashes(); if (p) {
        const s32 r = lib_rand();
        const s32 q = mix(r);
        mem_w32(p + 4, ((u32)(x + ((u8of(r) - 128) << 9))));
        mem_w16(p + 16, ((u32)(dx - 128 + u8of(q))));
        mem_w16(p + 18, ((u32)(dy - 256)));
        mem_w16(p + 22, 132);
        mem_w16(p + 24, 528);
        mem_w16(p, 0);
        mem_w16(p + 2, ((u32)((r & 0x1F) + 30)));
        mem_w32(p + 8, ((u32)(y + ((u8of(r >> 3) - 128) << 9))));
        mem_w32(p + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 9))));
        mem_w16(p + 20, ((u32)(dz - 128 + u8of(q >> 7))));
        mem_w16(p + 26, ((u32)(((r >> 8) & 0x7F) + 120)));
    } }
    const u32 d = fx_debris();
    if (!d) return;
    const s32 r = lib_rand();
    const s32 q = mix(r);
    mem_w32(d + 4, ((u32)(x + ((u8of(r) - 128) << 9))));
    mem_w16(d + 16, ((u32)(dx - 64 + ((r >> 8) & 0x7F))));
    mem_w16(d + 18, ((u32)(dy - 256)));
    mem_w16(d + 22, 131);
    mem_w16(d + 24, 5636);
    mem_w16(d, 0);
    mem_w16(d + 2, ((u32)((r & 0xF) + 18)));
    mem_w32(d + 8, ((u32)(y + ((u8of(r >> 3) - 128) << 9))));
    mem_w32(d + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 9))));
    mem_w16(d + 20, ((u32)(dz - 64 + ((q >> 7) & 0x7F))));
    mem_w16(d + 26, ((u32)(((r >> 8) & 0x3F) + 100)));
}

/* 80081994 */
void smoke_trail_light(u32 pos, u32 vel)
{
    
    GUEST_FRAME(f, 56);
    const s32 vx = mem_r32s(vel), vy = mem_r32s(vel + 4), vz = mem_r32s(vel + 8);
    const s32 x = mem_r32s(pos) - vx, y = mem_r32s(pos + 4) - vy, z = mem_r32s(pos + 8) - vz;
    const s32 dx = (0 - vx) >> 7, dy = (0 - vy) >> 7, dz = (0 - vz) >> 7;
    s32 r = lib_rand();
    const u32 d = fx_debris();
    const s32 life = r & 0xF;
    if (d) {
        const s32 b0 = u8of(r), b3 = r >> 3, b6 = r >> 6;
        r = mix(r);
        mem_w32(d + 4, ((u32)(x + ((b0 - 128) << 8))));
        mem_w32(d + 8, ((u32)(y + ((u8of(b3) - 128) << 8))));
        mem_w16(d + 16, ((u32)(dx - 128 + u8of(r))));
        mem_w16(d + 18, ((u32)(dy - 192)));
        mem_w16(d + 22, 134);
        mem_w16(d, 0);
        mem_w16(d + 2, ((u32)(life + 30)));
        mem_w32(d + 12, ((u32)(z + ((u8of(b6) - 128) << 8))));
        mem_w16(d + 20, ((u32)(dz - 128 + u8of(r >> 7))));
        mem_w16(d + 24, 6148);
        mem_w16(d + 26, ((u32)(u8of(r) + 200)));
    }
    if (!(r & 1)) return;
    const u32 p = fx_flashes();
    if (!p) return;
    const s32 s = lib_rand();
    mem_w16(p, 0xFFFF);
    mem_w32(p + 8, ((u32)(y + ((u8of(s >> 3) - 128) << 8))));
    mem_w16(p + 16, ((u32)(dx - 64 + ((s >> 8) & 0x7F))));
    mem_w32(p + 4, ((u32)(x + ((u8of(s) - 128) << 8))));
    mem_w16(p + 18, ((u32)(dy - 192)));
    mem_w16(p + 22, 135);
    mem_w16(p + 2, ((u32)((s & 0x1F) + 50)));
    mem_w32(p + 12, ((u32)(z + ((u8of(s >> 6) - 128) << 8))));
    mem_w16(p + 20, ((u32)(dz - 64 + ((mix(s) >> 7) & 0x7F))));
    mem_w16(p + 24, 528);
    mem_w16(p + 26, ((u32)(((s >> 8) & 0x7F) + 200)));
}

/* 80081298 */
void explosion_fall(u32 pos, u32 vel, u32 small)
{
    
    GUEST_FRAME(f, 32);
    if (mem_r32(mem_r32(G_WORLD)) & 0x100u) small = 1;
    mem_w8(record_motion(4, 1, pos, vel) + 2, small);
    explosion_fall_fx(pos, vel, small);
}

/* 80080F70 */
void explosion_fall_fx(u32 pos, u32 vel, u32 small)
{
    
    GUEST_FRAME(g2, 56);
    const s32 x = mem_r32s(pos), y = mem_r32s(pos + 4), z = mem_r32s(pos + 8);
    if (small == 1) {
        fx_80089504(x, y, z);
        return;
    }
    { const u32 p = fx_flashes(); if (p) {
        const s32 r = lib_rand();
        mem_w32(p, 1900543);
        mem_w32(p + 4, ((u32)(x)));
        mem_w32(p + 8, ((u32)(y)));
        mem_w32(p + 12, ((u32)(z)));
        mem_w16(p + 22, 0);
        mem_w16(p + 24, 528);
        mem_w16(p + 26, ((u32)((r & 0x3F) + 588)));
    } }
    for (s32 n = 0; n < 4; ++n) {
        const u32 q = fx_flashes();
        if (!q) break;
        const s32 r = lib_rand();
        mem_w16(q, ((u32)(-(r & 1) - 2 * n)));
        mem_w16(q + 2, ((u32)(((r >> 1) & 3) + 15)));
        mem_w32(q + 4, ((u32)(x + ((u8of(r) - 128) << 12))));
        mem_w32(q + 8, ((u32)(y + ((u8of(r >> 3) - 128) << 12))));
        mem_w32(q + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 12))));
        mem_w16(q + 24, 256);
        mem_w16(q + 26, ((u32)(((r >> 7) & 0x7F) + 300 - 32 * n)));
        mem_w16(q + 22, 0);
    }
    { const u32 l = fx_light(); if (l) {
        const s32 r = u8of(lib_rand());
        mem_w16(l, 0);
        mem_w16(l + 2, ((u32)((r & 3) + 16)));
        mem_w32(l + 4, ((u32)(x)));
        mem_w32(l + 8, ((u32)(y)));
        mem_w32(l + 12, ((u32)(z)));
        mem_w16(l + 20, 0);
        mem_w16(l + 22, ((u32)(r + 1600)));
    } }
    const s32 dx = mem_r32s(vel) >> 9, dy = mem_r32s(vel + 4) >> 9, dz = (mem_r32s(vel + 8) >> 9) - 128;
    for (s32 n = 0; n < 16; ++n) {
        const u32 d = fx_debris();
        if (!d) break;
        mem_w16(d, 0);
        mem_w16(d + 2, ((u32)(n + 28)));
        const s32 r = lib_rand();
        const s32 q = mix(r);
        mem_w32(d + 4, ((u32)(x + ((u8of(r) - 128) << 9))));
        mem_w16(d + 16, ((u32)(dx - 128 + u8of(q))));
        mem_w16(d + 18, ((u32)(dy + u8of(q >> 3) - 192)));
        mem_w16(d + 20, ((u32)(dz + u8of(q >> 6))));
        mem_w32(d + 8, ((u32)(y + ((u8of(r >> 3) - 128) << 9) - 163840)));
        mem_w32(d + 12, ((u32)(z + ((u8of(r >> 6) - 128) << 9))));
        if (n >= 3) {
            mem_w16(d + 22, 392);
            mem_w16(d + 24, 0);
            mem_w16(d + 26, ((u32)(n + 24)));
        } else {
            mem_w16(d + 22, 140);
            mem_w16(d + 24, 5380);
            const u32 v = mem_r16(d + 18);
            mem_w16(d + 26, ((u32)(32 * n + 280)));
            mem_w16(d + 18, v - 128u);
        }
    }
}
