/*
 * logic/wingmen.c - orders for the wingmen.
 *
 * The original's wingmen follow the mission's own plan and nothing else: most
 * keep a place beside the player or another aircraft, look for an enemy near
 * it once in a while, never touch what is marked TGT, and have to keep an
 * enemy in front of them for five to twenty seconds without a break before
 * they fire. So they seldom do. Orders on the D-pad, as Ace Combat 5 and Zero
 * have them and 8 again (https://acecombat.fandom.com/wiki/Wingman_Command):
 *
 *   up     ATTACK     the player's own target, all of them; without one, what
 *                     is in front of him
 *   down   COVER      whoever is after the player or near him; else they stay
 *                     close
 *   left   DISPERSE   each looks for a target of its own; again: only
 *                     aircraft, only what is on the ground (Zero)
 *   right  SP WEAPON  off or on, whatever the order is (on at first): each
 *                     has a special weapon, so many times a mission, and its
 *                     name stands on the HUD when one goes off
 *
 * AS BRIEFED, how a mission begins, is the mission's plan, to the last bit the
 * original's. The pause menu's ORDERS has it, the orders for each pilot, and
 * one more: FORM UP, in formation with the player and weapons cold.
 *
 * An order chooses the target and one of the game's own behaviours in place of
 * the mission's goal (ai_goals), and with it they fly as dogfight.c has it; all
 * that comes before that stays the game's: a missile to evade, the ground, the edge
 * of the area. The goal itself is not touched, so AS BRIEFED goes on with it,
 * and while a script flies them (a path, a take-off) they do not hear orders.
 *
 * What they carry and fly can be chosen, with their first order: in the hangar
 * before the mission (wing_hangar.c), and any time later behind the pause
 * menu's ORDERS. The special weapon is kept for each pilot in AC3EXT.CFG.
 *
 * The D-pad gives orders with Modern controls and while there is somebody to
 * hear them; the sign shows for three seconds what was asked for.
 */
#include "logic/dogfight.h"
#include "logic/versus.h"
#include "logic/duo.h"
#include "logic/extra_units.h"
#include "logic/seat.h"
#include "logic/port.h"
#include "logic/hud_draw.h"
#include "logic/menu_words.h"
#include "logic/planes.h"
#include "logic/settings.h"
#include "logic/wing_planes.h"

#define K_PLAYER_TARGET 0x800C6D6Eu
#define K_MARKS 0x800C67A0u
#define K_FORMATION_OFFSETS 0x800B17F0u
#define NOBODY 255u

enum { PAD_UP = 0x10, PAD_RIGHT = 0x20, PAD_DOWN = 0x40, PAD_LEFT = 0x80 };   /* (PS1 button bits) */
enum { A_GOAL = 28, A_BEHAVIOUR = 60, A_NEXT = 61, A_WHOM = 63, A_OFFSET = 68, A_TARGET = 96, A_TO_GOAL = 136, A_TO_TARGET = 160, A_TIRED = 182 };
enum { PURSUE = 1, FORMATION = 3, CLOSE_ATTACK = 4 };
enum { LOCK = 60, RELOAD = 210 };       /* ticks: an enemy kept in front before a missile, and between two of one wingman's */


static u8 s_order[32], s_wait[32], s_store[32];     /* (s_store: special weapons left) */
static bool s_special;
static s32 s_panel;                     /* ticks the orders are still shown */
static u32 s_last;                      /* the last order for all, and */
static bool s_was_special;              /* it was SP WEAPON, for the sign */
static u16 s_pad;

enum { FULL = 255, SAID = 80 };
typedef struct { u32 flight; s16 type, size; u8 model; bool kept; } Was;
typedef struct {
    Was was[32];                        /* the slots' aircraft as the mission has them */
    u8 flies[32];                       /* the one chosen that it is now, by the lists' numbers; 0: the mission's */
    bool set;
    u8 who;                             /* whose special weapon went off last, and */
    s16 said;                           /* the ticks its name is shown */
    u8 plane[8];                        /* by pilot: the aircraft chosen, 0 the mission's (from here on kept from mission to mission) */
    u8 order[8];                        /* the orders given in the hangar: again when the mission is flown again */
    s16 mission;                        /* that they are for */
} Crew;
static Crew s_crew;
static const char *const k_pilot[8] = { "", "DISION", "KEITH", "ERICH", "RENA", "FIONA", "CYNTHIA", "NEMO" };     /* (as the HUD has them: lock_pilot) */

static u32 rec(u32 i) { return mem_r32(G_AI_INFO) + 184 * i; }
static u32 weapons(u32 i) { return mem_r32(G_SLOT_RECORDS) + 64 * i; }
static u32 flag_word(u32 i) { return G_SLOT_FLAGS + 4 * i; }
static u32 pilot(u32 i) { return mem_r8(mem_r32(weapons(i) + 16) + 3); }

/* An aircraft on the player's side with a pilot who has a name. */
static bool wingman(u32 i)
{
    const u32 e = slot(i), w = mem_r32(e);
    return (w & 0x4040u) == 0x4040u && (mem_r32(flag_word(i)) & 0x800001u) == 0x800001u && mem_r16s(e + 78) > 0;
}
static u32 next_wingman(u32 i)          /* after i; 32: no more */
{
    if (!is_flight_phase(g_ac3.phase_fn)) return 32;    /* (the pad is read from power-on, and in the menus: no world then) */
    if (!(mem_r32(mem_r32(G_WORLD) + 4) & 4u) || !mem_r32(G_SLOT_RECORDS)) return 32;
    while (++i < 32 && !wingman(i)) {}
    return i;
}
bool wing_present(void) { return next_wingman(1) < 32; }

void wing_reset(void)
{
    memset(s_order, 0, sizeof s_order);
    memset(s_wait, 0, sizeof s_wait);
    for (u32 i = 0; i < 32; ++i) s_store[i] = FULL;
    s_special = true;
    s_was_special = false;
    memset(&s_crew, 0, offsetof(Crew, plane));
    s_panel = 0;
    s_last = 0;
}

/* ---- what they do ---- */

/* What the player's own search would take (target_search), wherever it is.
 * Those no weapon hurts are the story's own; only the player picks them. */
static bool foe(u32 k, bool picked)
{
    const u32 e = slot(k), w = mem_r32(e), f = mem_r32(flag_word(k));
    const s32 hp = mem_r16s(e + 78);
    if ((w & 0x4140u) != 0x4000u || (f & 0x8001u) != 0x8001u || hp <= 0) return false;
    if ((f & 0x40000u) && !(f & 0x100u)) return false;
    return picked || hp < 10000;
}
static bool taken(u32 k, u32 but)       /* another wingman is after it */
{
    for (u32 i = next_wingman(1); i < 32; i = next_wingman(i))
        if (i != but && mem_r8(rec(i) + A_TARGET) == k) return true;
    return false;
}
/* (vec_distance is for what is not too far: its squares) */
static s32 distance(u32 from, u32 to)
{
    const s32 dx = AC3_ABS((mem_r32s(to + 8) - mem_r32s(from + 8)) >> 12), dz = AC3_ABS((mem_r32s(to + 16) - mem_r32s(from + 16)) >> 12);
    return AC3_MAX(dx, dz) + AC3_MIN(dx, dz) / 2;
}
/* The one next to `from`, first among those nobody has yet. */
enum { ANY, AHEAD, AFTER_PLAYER, IN_THE_AIR, ON_THE_GROUND };
static bool fits(u32 k, u32 which, s32 dx, s32 dz, s32 d)
{
    const u32 p = slot(0);
    switch (which) {
    case AHEAD: {                       /* within 45 degrees of the way the player flies */
        const s64 vx = mem_r32s(p + 56) >> 4, vz = mem_r32s(p + 64) >> 4, on = dx * vx + dz * vz, off = dx * vz - dz * vx;
        return on > 0 && (off < 0 ? -off : off) <= on;
    }
    case AFTER_PLAYER: return d <= 9000 || (d < 30000 && k < 32 && mem_r8(rec(k) + A_TARGET) == 0);
    case IN_THE_AIR: return k < 32;
    case ON_THE_GROUND: return k >= 32;
    default: return true;
    }
}
static u32 nearest(u32 from, u32 i, u32 which)
{
    u32 best = NOBODY, spare = NOBODY;
    s32 best_d = 0x7FFFFFFF, spare_d = 0x7FFFFFFF;
    for (u32 k = 2; k < 64; ++k) {
        if (!foe(k, false)) continue;
        const s32 dx = (mem_r32s(slot(k) + 8) - mem_r32s(from + 8)) >> 12, dz = (mem_r32s(slot(k) + 16) - mem_r32s(from + 16)) >> 12, d = distance(from, slot(k));
        if (!fits(k, which, dx, dz, d)) continue;
        if (d < spare_d) { spare_d = d; spare = k; }
        if (d < best_d && !taken(k, i)) { best_d = d; best = k; }
    }
    return best != NOBODY ? best : spare;
}
/* who it goes for next, by its order; `t` is whom it has, NOBODY: none */
static u32 prey(u32 i, u32 order, u32 t, bool look)
{
    if (t != NOBODY && !(look && order <= WING_COVER)) {
        if (order == WING_DISPERSE_AIR && t >= 32) t = NOBODY;
        else if (order == WING_DISPERSE_GROUND && t < 32) t = NOBODY;
        else return t;
    }
    switch (order) {
    case WING_ATTACK: t = nearest(slot(0), i, AHEAD); return t != NOBODY ? t : nearest(slot(0), i, ANY);
    case WING_COVER: return nearest(slot(0), i, AFTER_PLAYER);
    case WING_DISPERSE: return nearest(slot(i), i, ANY);
    case WING_DISPERSE_AIR: return nearest(slot(i), i, IN_THE_AIR);
    case WING_DISPERSE_GROUND: return nearest(slot(i), i, ON_THE_GROUND);
    default: return NOBODY;
    }
}

/* beside the player: a place in the game's own formation, or a wider one */
static void stay(u32 i, bool close)
{
    static const u8 place[5] = { 1, 2, 3, 5, 7 };
    const u32 a = rec(i), e = slot(i);
    u32 n = 0;
    for (u32 k = next_wingman(1); k < i; k = next_wingman(k)) ++n;
    const u32 at = K_FORMATION_OFFSETS + 16 * place[AC3_MIN(n, 4u)];
    for (u32 k = 0; k < 12; k += 4) mem_w32(a + A_OFFSET + k, mem_r32(at + k) * (close ? 1u : 5u));
    mem_w32(a + A_OFFSET + 12, 0);
    mem_w8(a + A_NEXT, FORMATION);
    mem_w8(a + A_WHOM, 0);
    /* the game's formation closes in by a 256th a tick, for leaders that fly
     * straight: with the player it takes a hand */
    if (mem_r8(a + A_BEHAVIOUR) != FORMATION || mem_r32s(a + A_TO_GOAL) >= 0x1000) return;
    for (u32 k = 0; k < 12; k += 4) {
        const s32 p = mem_r32s(e + 8 + k), by = (mem_r32s(a + 104 + k) - p) >> 5, most = 9 << 12;
        mem_w32(e + 8 + k, (u32)(p + AC3_MAX(-most, AC3_MIN(most, by))));
    }
}

bool wing_ordered(u32 i) { return s_order[i] && wingman(i); }

/* ai_goals, in place of the mission's goal */
void wing_goal(u32 i)
{
    const u32 a = rec(i), order = s_order[i], mine = mem_r8(K_PLAYER_TARGET), old = mem_r8(a + A_TARGET);
    const bool look = ((mem_r32(mem_r32(G_WORLD) + 12) + 5 * i) & 15u) == 0;
    bool picked = order == WING_ATTACK && mine != NOBODY && foe(mine, true);
    u32 t = old;
    if (s_wait[i]) --s_wait[i];
    if (t != NOBODY && !foe(t, t == mine && picked)) t = NOBODY;
    /* (the player's target is a long way off, and somebody else is not: him first) */
    if (picked && (look || t != mine) && distance(slot(i), slot(mine)) > 20000) {
        const u32 here = t != NOBODY && t != mine ? t : nearest(slot(i), i, ANY);
        if (here != NOBODY && here != mine && distance(slot(i), slot(here)) < 12000) { t = here; picked = false; }
    }
    if (order == WING_FORM_UP) t = NOBODY;
    else if (picked) t = mine;
    else if (order != WING_ATTACK || t == NOBODY || mine == NOBODY) t = prey(i, order, t, look);
    /* (nor is it sent across the map while somebody else is near) */
    if (t != NOBODY && t != mine && order != WING_COVER && distance(slot(i), slot(t)) > 25000) {
        const u32 here = nearest(slot(i), i, order == WING_DISPERSE_AIR ? IN_THE_AIR : order == WING_DISPERSE_GROUND ? ON_THE_GROUND : ANY);
        if (here != NOBODY && distance(slot(i), slot(here)) < 15000) t = here;
    }
    if (t != old) {
        /* (the game's list of who is after whom wakes the enemy up; it has
         * two places each, and no more are needed) */
        pair_drop_target(i);
        if (t != NOBODY) pair_add(i, t);
        mem_w8(a + A_TARGET, t);
        mem_w16(a + A_TIRED, 0);
        mem_w16(a + 94, 0);
    }
    if (t == NOBODY) { stay(i, order == WING_FORM_UP); return; }
    const u32 missile = mem_r32(weapons(i) + 28), now = mem_r8(a + A_BEHAVIOUR);
    const u32 reach = missile ? mem_r32(missile + 8) : 2000u;
    const bool near_by = t == old && mem_r32(a + A_TO_TARGET) < reach;
    mem_w8(a + A_NEXT, near_by && (now == PURSUE || now == CLOSE_ATTACK) ? CLOSE_ATTACK : PURSUE);
    mem_w8(a + A_WHOM, t);
    for (u32 k = 0; k < 12; k += 4) mem_w32(a + A_OFFSET + k, 0);
    if (t == old) mem_w32(flag_word(i), mem_r32(flag_word(i)) | 0x10000u);      /* (weapons free: ai_weapons) */
}

/* how long an enemy has to be in front of it before a missile leaves
 * (ai_missile): the mission's own, or an order's */
s32 wing_patience(u32 i, s32 briefed)
{
    if (!wing_ordered(i)) return briefed;
    return s_wait[i] ? 0x7FFF : AC3_MIN(briefed, LOCK);
}
/* ---- the special weapon ---- */

static const char *const k_weapon[SPECIALS] = { "", "TWO MISSILES", "M.I.R.V.", "HOMING LASER", "SHORT RANGE", "GROUND MISSILE", "O.S.L.", "SPREAD BOMB" };
/* how many a mission. (The O.S.L. never misses and leaves nothing: it is for the one that matters.) */
static const u16 k_store[SPECIALS] = { 0, 10, 8, 8, 12, 10, 2, 8 };

/* what a pilot has in an aircraft of that number: the choice, or the aircraft's */
static u32 fitted(s32 type)
{
    const u32 own = special_of(type);
    return own ? own : SPECIAL_SALVO;
}
u32 wing_weapon(u32 who, s32 type)
{
    const u32 what = (u32)g_setting[SET_WING_WEAPONS] >> 3 * (who & 7u) & 7u;
    return what && what < SPECIALS ? what : fitted(type);
}
void wing_weapon_step(u32 who, s32 type, s32 by)
{
    const u32 at = 3 * (who & 7u);
    u32 what = wing_weapon(who, type);
    what = by < 0 ? (what == 1 ? SPECIALS - 1u : what - 1u) : what == SPECIALS - 1u ? 1u : what + 1u;
    if (what == fitted(type)) what = 0;                 /* (as fitted, whatever it flies next) */
    settings_set(SET_WING_WEAPONS, (int)(((u32)g_setting[SET_WING_WEAPONS] & ~(7u << at)) | what << at));
}
const char *wing_weapon_word(u32 what) { return k_weapon[what < SPECIALS ? what : 0]; }
u32 wing_weapon_store(u32 what) { return k_store[what < SPECIALS ? what : 0]; }

static u32 chosen(u32 i) { return wing_weapon(pilot(i), mem_r16s(slot(i) + 72)); }
static u32 left(u32 i)
{
    if (s_store[i] == FULL) s_store[i] = (u8)k_store[chosen(i)];
    return s_store[i];
}
/* It has one for this target. The O.S.L. is for the mission's targets and for
 * the one the player has marked; bombs leave on a run of their own (wing_bombs). */
static bool special_for(u32 i, u32 target)
{
    if (!s_special || !s_order[i] || target == NOBODY || !wingman(i) || !left(i)) return false;
    switch (chosen(i)) {
    case SPECIAL_GROUND: return target >= 32;
    case SPECIAL_SHORT: return target < 32;
    case SPECIAL_OSL: return foe(target, false) && ((mem_r32(flag_word(target)) & 0x100u) || target == mem_r8(K_PLAYER_TARGET));
    case SPECIAL_BOMB: return false;
    default: return true;
    }
}
/* how far away it fires */
s32 wing_reach(u32 i, s32 reach)
{
    if (!wing_ordered(i) || !special_for(i, mem_r8(rec(i) + A_TARGET))) return reach;
    return chosen(i) == SPECIAL_SHORT ? reach / 2 : reach + reach / 2;
}
static void uses(u32 i, u32 target)
{
    s_wait[i] = RELOAD;
    --s_store[i];
    special_launch(i, target, chosen(i));
    s_crew.said = SAID;
    s_crew.who = (u8)i;
}
/* One leaves: a special weapon in the missile's place, then true. */
bool wing_fired(u32 i, u32 target)
{
    if (!wing_ordered(i)) return false;
    s_wait[i] = RELOAD;
    if (!special_for(i, target)) return false;
    uses(i, target);
    return true;
}
/* a target on the ground is one for its bombs (dogfight.c, bomb_run); it lets one go: true if it was ready */
bool wing_bombs(u32 i) { return s_special && wing_ordered(i) && chosen(i) == SPECIAL_BOMB && left(i); }
bool wing_drops(u32 i, u32 target)
{
    enum { NEXT = 45 };
    if (s_wait[i]) return false;
    uses(i, target);
    s_wait[i] = NEXT;                   /* (it has nothing to aim again) */
    return true;
}
/* one of the enemy's that they may shoot at without being told to */
bool wing_may(u32 k) { return foe(k, false); }

/* ---- giving them ---- */
static const char *const k_order[WING_ORDERS] = { "AS BRIEFED", "ATTACK", "COVER", "DISPERSE", "DISPERSE AIR", "DISPERSE GROUND", "FORM UP" };

void wing_order(u32 i, u32 order) { s_order[i & 31u] = (u8)order; }
static void order_all(u32 order)
{
    for (u32 i = 0; i < 32; ++i) s_order[i] = (u8)order;
    s_last = order;
}

/* The pad of MODERN (main_loop.c), once a tick: true if the D-pad was for
 * them. With the game's own controls orders are the pause menu's. */
bool wing_buttons(u32 buttons)
{
    if (g_seat) return false;           /* (the orders are the first player's) */
    const u32 fresh = buttons & (u32)~s_pad;
    s_pad = (u16)buttons;
    if (!wing_present() || (mem_r32(mem_r32(G_SCENE)) & 0x20000000u)) return false;
    enum { SHOWN = 90 };
    u32 order = WING_ORDERS;
    bool special = false;
    if (fresh & PAD_UP) order = WING_ATTACK;
    else if (fresh & PAD_DOWN) order = WING_COVER;
    else if (fresh & PAD_LEFT) order = s_last >= WING_DISPERSE && s_last < WING_DISPERSE_GROUND ? s_last + 1 : WING_DISPERSE;
    else special = fresh & PAD_RIGHT;
    if (order < WING_ORDERS) order_all(order);
    else if (!special) return true;
    else if (s_last) s_special = !s_special;
    else { s_special = true; order_all(WING_COVER); }       /* (it is for those with an order) */
    s_was_special = special;
    s_panel = SHOWN;
    sound_play(order < WING_ORDERS || s_special ? 62 : 54);
    return true;
}

/* The sign: at the bottom, over the HUD's long line and beside the clock, a
 * D-pad with the way that was pressed, and what it means, as the later games
 * have it: the order's name in dark letters on a bright plate like the HUD's
 * own MSSL and DMG, and SP WEAPON under it, a plate while it is on. */
static void plate(u32 rgb, u32 x, u32 y, const char *text, bool lit)
{
    const u32 world = mem_r32(G_WORLD), wide = 8 * (u32)strlen(text) + 5;
    /* (what is put there last is drawn first; 0x56: taken from what is under it) */
    mem_w32(world + 20, text_chars_onto(mem_r32(world + 16), mem_r32(world + 20), x + 3, y + 1, lit ? 0xFFFFFFu : hud_dim(rgb, 1), text, lit ? 0x56 : 0x36));
    const u32 run = gr_pos();
    hud_page(0x36);
    if (lit) hud_box(rgb, x, y, wide, 9);
    else {
        const u32 a = dr_pt(x, y), b = dr_pt(x + wide - 1, y), c = dr_pt(x + wide - 1, y + 8), d = dr_pt(x, y + 8), dim = hud_dim(rgb, 1);
        hud_line2(dim, a, b, c); hud_line2(dim, c, d, a);
    }
    hud_put(run);
}
/* "RENA  M.I.R.V.", where the orders' sign is when it is not there */
static void say(void)
{
    enum { X = 101, Y = 203 };
    if (!s_crew.said) return;
    if (!g_smooth_half && !(mem_r32(mem_r32(G_SCENE)) & 0x20000000u)) --s_crew.said;
    const u32 i = s_crew.who, rgb = hud_rgb_at(HUD_COLOR) & 0xFFFFFFu;
    if (s_panel || !wingman(i)) return;
    plate(rgb, X, Y, wing_pilot(pilot(i)), false);
    plate(rgb, X, Y + 11, menu_hud_word(k_weapon[chosen(i)]), !(s_crew.said > SAID - 12 && (s_crew.said & 2)));
}
void wing_draw(void)
{
    say();
    if (!s_panel) return;
    if (!g_smooth_half && !(mem_r32(mem_r32(G_SCENE)) & 0x20000000u)) --s_panel;
    if (!wing_present()) { s_panel = 0; return; }
    enum { X = 78, Y = 203, LABEL = X + 23, ARM = 6 };
    const u32 rgb = hud_rgb_at(HUD_COLOR) & 0xFFFFFFu, dim = hud_dim(rgb, 1);
    const bool dark = s_panel > 72 && (s_panel & 4);            /* it blinks twice */
    const u32 after = gr_pos();
    hud_page(0x36);                     /* (put first, so drawn last: what the rest of the HUD goes on with) */
    hud_put(after);
    plate(rgb, LABEL, Y, menu_hud_word(k_order[s_last]), !(dark && !s_was_special));
    plate(rgb, LABEL, Y + 11, menu_hud_word("SP WEAPON"), s_special && !(dark && s_was_special));
    const u32 way = s_was_special ? 3 : s_last == WING_ATTACK ? 0 : s_last == WING_COVER ? 1 : s_last >= WING_DISPERSE && s_last <= WING_DISPERSE_GROUND ? 2 : 4;
    const u32 run = gr_pos();
    hud_page(0x36);
    for (u32 k = 0; k < 4; ++k) {       /* up, down, left, right: a key that points to the middle */
        static const s8 k_way[4][2] = { { 0, -1 }, { 0, 1 }, { -1, 0 }, { 1, 0 } };
        const s32 wx = k_way[k][0], wy = k_way[k][1];
        u32 at(s32 out, s32 across) { return dr_pt((u32)(X + 10 + wx * out + wy * across), (u32)(Y + 10 + wy * out + wx * across)); }
        if (k == way && !dark) {
            hud_quad(rgb, at(10, -3), at(10, 3), at(5, -3), at(5, 3));
            hud_quad(rgb, at(5, -3), at(5, 3), at(2, 0), at(2, 0));
        }
        const u32 c = k == way ? rgb : dim;
        hud_line2(c, at(10, -3), at(10, 3), at(5, 3));
        hud_line2(c, at(5, 3), at(2, 0), at(5, -3));
        hud_line(c, at(5, -3), at(10, -3));
    }
    hud_put(run);
}

/* ---- the page: the pause menu's ORDERS ---- */

/* Those it is about: the wingmen in play, with their names. (A mission's
 * second half can have the same pilots again, in what its scenes need them
 * to fly: they are on the page behind the pause menu once they are there.) */
static bool named(u32 i)
{
    if (!wingman(i)) return false;
    const u32 who = pilot(i), kind = mem_r32(mem_r32(weapons(i) + 20));
    return who > 0 && (who < 7 || i == seat_ahab()) && !seat_has(i) && (kind == 0 || kind == 2 || kind == 5);
}
static u32 next_named(u32 i)
{
    if (!mem_r32(G_SLOT_RECORDS)) return 32;
    while (++i < 32 && !named(i)) {}
    return i;
}

/* The aircraft. In the story a wingman can have what the player could take
 * himself on this mission, and the one he is known for; in the simulator and
 * after the JAILBREAK any there is (wing_hangar.c puts the list together). Its
 * model is one the mission has for its own units or out of the library
 * (wing_planes.c); without the library only the first. */
enum { CHOICES = 96 };
static struct { s16 mission; u8 n, id[CHOICES]; } s_offer;
static const u8 k_known_for[8] = { 0, 27, 8, 16, 26, 22, 22, 0 };       /* by pilot */

void wing_offer(s32 mission, const u8 *id, u32 n)
{
    s_offer.mission = (s16)mission;
    s_offer.n = (u8)AC3_MIN(n, (u32)CHOICES);
    memcpy(s_offer.id, id, s_offer.n);
}
/* What he can choose from, the mission's own (0) first. own: what that is;
 * here: is there a model of that type without the library? */
static u32 choices(u32 who, u32 own, bool (*here)(u32 type), u8 to[CHOICES + 2])
{
    u32 n = 0;
    to[n++] = 0;
    void add(u32 id) {
        const u32 type = id < 37 ? wing_kind(id) : 0;
        if (id < 37) id = type;
        if (!id || id == own || (wing_plane_lib(id) < 0 && !(type && here(type)))) return;
        for (u32 k = 1; k < n; ++k) if (to[k] == id) return;
        to[n++] = (u8)id;
    }
    add(k_known_for[who & 7u]);
    if (s_offer.n && s_offer.mission == s_crew.mission) for (u32 k = 0; k < s_offer.n; ++k) add(s_offer.id[k]);
    else for (u32 type = 1; type < 31; ++type) if (here(type)) add(type);           /* (no hangar came before this flight) */
    return n;
}
/* the next one after `now`, or, by 0, `now` itself if he can have it here; 0: the mission's */
u32 wing_choice(u32 who, u32 own, u32 now, s32 by, bool (*here)(u32 type))
{
    u8 id[CHOICES + 2];
    const u32 n = choices(who, own, here, id);
    if (now && now < 37) now = wing_kind(now);
    u32 at = 0;
    while (at < n && id[at] != now) ++at;
    if (at == n) return 0;
    return id[(at + (by < 0 ? n - 1 : by ? 1 : 0)) % n];
}

/* May that slot's model be another's too? (Not the player's: that is made of
 * parts, and no unit of the mission's can have it.) */
static bool lends(u32 k)
{
    const u32 e = slot(k);
    if (!(mem_r32(e) & 0x4000u) && !mem_r32(weapons(k) + 12)) return false;
    const u32 flight = mem_r32(weapons(k) + 20);
    return s_crew.was[k].kept && s_crew.was[k].type > 0 && s_crew.was[k].type < 31 && flight && mem_r32(flight) == 0;
}
/* the slot that lends type's model, or NOBODY */
static u32 lender(u32 type)
{
    for (u32 k = 2; k < 32; ++k) if (lends(k) && s_crew.was[k].type == (s16)type) return k;
    return NOBODY;
}
static bool here(u32 type) { return lender(type) != NOBODY; }
static u32 own_type(u32 i) { return (u32)s_crew.was[i].type; }
/* how far a model reaches, as mission_init has it from the pack */
static s32 reach_of(u32 model)
{
    const s32 r = (s16)mem_r16(mem_r32(mem_r32(mem_r32(G_WORLD) + 592) + 16 * model) + 2) >> 2;
    return AC3_MAX(r, 15);
}
/* put on what was chosen for its pilot; 0: as the mission has it */
static void board(u32 i)
{
    const u32 e = slot(i);
    const Was *own = &s_crew.was[i];
    if (!own->kept) return;
    const u32 want = wing_choice(pilot(i), own_type(i), s_crew.plane[pilot(i) & 7u], 0, here);
    u32 model = own->model, flight = own->flight;
    s16 type = own->type;
    const u32 k = want && want < 37 ? lender(want) : NOBODY;
    WingPlane other;
    s_crew.flies[i] = (u8)want;
    if (k != NOBODY) {
        wing_plane_off(i);
        type = (s16)want;
        model = s_crew.was[k].model;
        flight = s_crew.was[k].flight;
    } else if (!want) wing_plane_off(i);
    else if (wing_plane_put(i, want, own->flight, &other)) { type = other.type; model = other.number; flight = other.flight; }
    else s_crew.flies[i] = 0;
    mem_w8(e + 4, model); mem_w16(e + 72, (u16)type);
    /* (0: nothing hits him, and so it stays) */
    mem_w16(e + 0x4A, (u16)(own->size <= 0 || model == own->model ? own->size : own->size + reach_of(model) - reach_of(own->model)));
    mem_w32(weapons(i) + 20, flight);
    const u32 mark = mem_r32(K_MARKS + 4 * i);
    if (mark) mem_w8(mark + 3, (u32)type);              /* (its name in the HUD's box) */
    s_store[i] = FULL;
}
/* what the scripts know an aircraft by: the type the mission has it in (ai.c) */
s32 wing_type(u32 i) { return i < 32 && s_crew.was[i].kept ? s_crew.was[i].type : mem_r16s(slot(i) + 72); }
/* the HUD's name of a wingman's aircraft if it is one of another game's, without the dashes, as the game's own signs are; NULL: the type's sign */
const char *wing_sign(u32 i)
{
    static char s_text[12];
    if (i >= 32 || s_crew.flies[i] < PLANE_FIRST) return NULL;
    u32 n = 0;
    for (const char *c = plane_model(s_crew.flies[i]); *c && *c != ' ' && n < sizeof s_text - 1; ++c) if (*c != '-') s_text[n++] = *c;
    s_text[n] = 0;
    return s_text;
}
/* As the mission has them: once they are set up, before anything flies. */
static void keep(void)
{
    if (s_crew.set) return;
    s_crew.set = true;
    for (u32 i = 2; i < 32; ++i) {
        const u32 e = slot(i), r = weapons(i);
        s_crew.was[i] = (Was){ mem_r32(r + 20), mem_r16s(e + 72), mem_r16s(e + 0x4A), mem_r8(e + 4), true };
    }
    for (u32 i = next_named(1); i < 32; i = next_named(i)) {
        board(i);
        const u32 order = s_crew.order[pilot(i) & 7u];
        if (order) s_last = s_order[i] = (u8)order;
    }
}
/* its rows: everybody's order; for each the order, the weapon, the aircraft; SP WEAPON */
enum { ROW_ALL, ROW_ORDER, ROW_WEAPON, ROW_PLANE, ROW_SPECIAL };
typedef struct { u8 what, i; } Row;
static u32 crew(void)
{
    u32 n = 0;
    for (u32 i = next_named(1); i < 32; i = next_named(i)) ++n;
    return n;
}
static u32 rows(void) { return 2 + 3 * crew(); }
static Row row_at(u32 row)
{
    const u32 n = crew();
    if (!row) return (Row){ ROW_ALL, 0 };
    if (row > 3 * n) return (Row){ ROW_SPECIAL, 0 };
    u32 i = next_named(1);
    for (u32 k = (row - 1) / 3; k--;) i = next_named(i);
    return (Row){ (u8)(ROW_ORDER + (row - 1) % 3), (u8)i };
}
static const char *row_name(u32 row)
{
    static char text[24];
    const Row r = row_at(row);
    switch (r.what) {
    case ROW_ALL: return menu_hud_word("ALL WINGMEN");
    case ROW_SPECIAL: return menu_hud_word("SP WEAPON");
    case ROW_ORDER: return wing_pilot(pilot(r.i));
    default: snprintf(text, sizeof text, "  %s", menu_hud_word(r.what == ROW_WEAPON ? "WEAPON" : "AIRCRAFT")); return text;
    }
}
static const char *row_value(u32 row)
{
    const Row r = row_at(row);
    switch (r.what) {
    case ROW_ORDER: return menu_hud_word(k_order[s_order[r.i]]);
    case ROW_WEAPON: return menu_hud_word(k_weapon[chosen(r.i)]);
    case ROW_PLANE: return wing_plane_name(s_crew.flies[r.i] ? s_crew.flies[r.i] : own_type(r.i));
    case ROW_SPECIAL: return menu_hud_word(s_special ? "ON" : "OFF");
    default: break;
    }
    const u32 first = next_named(1);
    for (u32 i = first; i < 32; i = next_named(i)) if (s_order[i] != s_order[first]) return "-";
    return first < 32 ? menu_hud_word(k_order[s_order[first]]) : "-";
}
void wing_page_step(s32 *row, u32 repeat, u32 pressed)
{
    const s32 n = (s32)rows();
    if (repeat & 1u) *row = (*row + n - 1) % n;
    if (repeat & 2u) *row = (*row + 1) % n;
    const Row r = row_at((u32)*row);
    const s32 by = (repeat & 4u) ? -1 : (repeat & 8u) || (pressed & 0x10u) ? 1 : 0;
    if (!by) return;
    u32 next(u32 order) { return (order + (by < 0 ? WING_ORDERS - 1u : 1u)) % WING_ORDERS; }
    switch (r.what) {
    case ROW_ALL: { const u32 first = next_named(1); if (first < 32) order_all(next(s_order[first])); break; }
    case ROW_ORDER: s_last = s_order[r.i] = (u8)next(s_order[r.i]); break;
    case ROW_SPECIAL: s_special = !s_special; break;
    case ROW_WEAPON:
        wing_weapon_step(pilot(r.i), mem_r16s(slot(r.i) + 72), by);
        s_store[r.i] = FULL;
        break;
    default:
        s_crew.plane[pilot(r.i) & 7u] = (u8)wing_choice(pilot(r.i), own_type(r.i), s_crew.flies[r.i], by, here);
        board(r.i);
        break;
    }
}
u32 wing_page_draw(u32 ot, u32 p, s32 row) { return pause_list(ot, p, rows(), (u32)row, row_name, row_value); }

/* Every tick of a mission's beginning, before the player has the stick: they
 * get what was chosen for them. */
void wing_begin(void) { keep(); }

/* ---- what the hangar chooses (wing_hangar.c), by pilot ---- */

const char *wing_pilot(u32 who) { return who == 7 ? duo_name(1) : k_pilot[who & 7u]; }
/* The second player's aircraft (seat.c) is chosen as a wingman's is, by the
 * number nobody of the story's crew has; until then it is of Nemo's kind. */
u32 ahab_own(void)
{
    const u32 his = wing_kind((u32)mem_r16s(mem_r32(G_SCENE) + SC_AIRCRAFT));
    return his && wing_plane_lib(his) >= 0 ? his : 16;
}
static bool nowhere(u32 type) { (void)type; return false; }
u32 ahab_plane(void)
{
    if (versus_on()) return (u32)g_versus.plane[1];
    const u32 plane = wing_choice(7, ahab_own(), s_crew.plane[7], 0, nowhere);
    return plane ? plane : ahab_own();
}
u32 ahab_type(void)                     /* the game's own, or the one of them it flies like */
{
    const Plane *const p = plane((s32)ahab_plane());
    return p ? wing_kind(p->like) : wing_kind(ahab_plane());
}
const char *wing_order_word(u32 order) { return k_order[order < WING_ORDERS ? order : 0]; }
u32 wing_first_order(u32 who) { return s_crew.order[who & 7u]; }
void wing_order_first(u32 who, u32 order) { s_crew.order[who & 7u] = (u8)order; }
u32 wing_plane(u32 who) { return s_crew.plane[who & 7u]; }
void wing_plane_set(u32 who, u32 type) { s_crew.plane[who & 7u] = (u8)type; }
/* The hangar is about this mission. Orders given for another one are gone. */
void wing_mission(s32 mission)
{
    if (s_crew.mission == mission) return;
    s_crew.mission = (s16)mission;
    memset(s_crew.order, 0, sizeof s_crew.order);
}
