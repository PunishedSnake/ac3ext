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
 *   right  SP WEAPON  on or off, whatever the order is: two missiles at once,
 *                     from farther away and better guided, ten times a mission
 *
 * AS BRIEFED, how a mission begins, is the mission's plan, to the last bit the
 * original's. The pause menu's ORDERS has it, the orders for each pilot, and
 * one more: FORM UP, in formation with the player and weapons cold.
 *
 * How they fly and shoot stays the game's: an order chooses the target and
 * one of the game's own behaviours in place of the mission's goal (ai_goals),
 * after all that comes before that: a missile to evade, the ground, the edge
 * of the area. The goal itself is not touched, so AS BRIEFED goes on with it,
 * and while a script flies them (a path, a take-off) they do not hear orders.
 *
 * The D-pad gives orders with Modern controls and while there is somebody to
 * hear them. In every layout L3 shows the last one, and again: the next.
 */
#include "logic/port.h"
#include "logic/hud_draw.h"
#include "logic/menu_words.h"

#define K_PLAYER_TARGET 0x800C6D6Eu
#define K_FORMATION_OFFSETS 0x800B17F0u
#define NOBODY 255u

enum { PAD_L3 = 0x2, PAD_UP = 0x10, PAD_RIGHT = 0x20, PAD_DOWN = 0x40, PAD_LEFT = 0x80 };   /* (PS1 button bits) */
enum { A_GOAL = 28, A_BEHAVIOUR = 60, A_NEXT = 61, A_WHOM = 63, A_OFFSET = 68, A_TARGET = 96, A_TO_GOAL = 136, A_TO_TARGET = 160, A_TIRED = 182 };
enum { PURSUE = 1, FORMATION = 3, CLOSE_ATTACK = 4 };
enum { LOCK = 60, RELOAD = 210 };       /* ticks: an enemy kept in front before a missile, and between two of one wingman's */

enum { SALVOS = 10 };                   /* with SP WEAPON, a mission */

static u8 s_order[32], s_wait[32], s_salvo[32];
static bool s_special;
static s32 s_panel;                     /* ticks the orders are still shown */
static u32 s_last;                      /* the last order for all, and */
static bool s_was_special;              /* it was SP WEAPON, for the sign */
static u16 s_pad;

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
    memset(s_salvo, SALVOS, sizeof s_salvo);
    s_special = s_was_special = false;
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
/* SP WEAPON: how far its missiles are fired from */
bool wing_special(u32 i) { return s_special && s_order[i] && s_salvo[i] && wingman(i); }
s32 wing_reach(u32 i, s32 reach) { return wing_special(i) ? reach + reach / 2 : reach; }
/* One has left; with SP WEAPON two, one from under each wing. at: 32 bytes of
 * the caller's frame. True: they are gone. */
bool wing_fired(u32 i, u32 target, u32 at)
{
    s_wait[i] = RELOAD;
    if (!wing_special(i)) return false;
    enum { GUIDED = 66050 };            /* (the best of the game's four ways, ai_missile) */
    const u32 e = slot(i);
    --s_salvo[i];
    for (s32 side = -1; side <= 1; side += 2) {
        mem_w32(at, (u32)(side * 9) << 12); mem_w32(at + 4, 3u << 12); mem_w32(at + 8, 0); mem_w32(at + 12, 0);
        from_local(e + 8, at, at + 16);
        spawn_weapon(mem_r32(e), at + 16, e + 56, (s32)mem_r32(slot(target)), GUIDED);
    }
    return true;
}

/* ---- giving them ---- */
static const char *const k_order[WING_ORDERS] = { "AS BRIEFED", "ATTACK", "COVER", "DISPERSE", "DISPERSE AIR", "DISPERSE GROUND", "FORM UP" };

static void order_all(u32 order)
{
    for (u32 i = 0; i < 32; ++i) s_order[i] = (u8)order;
    s_last = order;
}

/* The pad (main_loop.c), once a tick. modern: the D-pad is not a stick; it
 * is true if the D-pad was for them. free_l3: the layout has nothing on L3. */
bool wing_buttons(u32 buttons, bool modern, bool free_l3)
{
    const u32 fresh = buttons & (u32)~s_pad;
    s_pad = (u16)buttons;
    if (!wing_present() || (mem_r32(mem_r32(G_SCENE)) & 0x20000000u)) return false;
    enum { SHOWN = 90 };
    u32 order = WING_ORDERS;
    bool special = false;
    if (modern) {
        if (fresh & PAD_UP) order = WING_ATTACK;
        else if (fresh & PAD_DOWN) order = WING_COVER;
        else if (fresh & PAD_LEFT) order = s_last >= WING_DISPERSE && s_last < WING_DISPERSE_GROUND ? s_last + 1 : WING_DISPERSE;
        else special = fresh & PAD_RIGHT;
    }
    if (free_l3 && (fresh & PAD_L3)) {
        if (s_panel) order = (s_last + 1) % WING_FORM_UP;
        else { s_panel = SHOWN; s_was_special = false; }        /* (a thumb that slips gives no order) */
    }
    if (order < WING_ORDERS) order_all(order);
    else if (special) s_special = !s_special;
    else return modern;
    /* (SP WEAPON alone changes nothing for who flies as briefed) */
    if (special && s_special && !s_last) order_all(WING_COVER);
    s_was_special = special;
    s_panel = SHOWN;
    sound_play(order < WING_ORDERS || s_special ? 62 : 54);
    return modern;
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
void wing_draw(void)
{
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

/* ---- the pause menu's ORDERS ---- */
static u32 of_row(u32 row)              /* 0: all of them; else a wingman's slot, 32: SP WEAPON */
{
    u32 i = 1;
    while (row--) i = next_wingman(i);
    return i;
}
static const char *row_name(u32 row)
{
    /* (as the HUD has them beside their marks: lock_pilot) */
    static const char *const k_pilot[8] = { "", "DISION", "KEITH", "ERICH", "RENA", "FIONA", "CYNTHIA", "NEMO" };
    const u32 i = of_row(row);
    return !row ? menu_hud_word("ALL WINGMEN") : i < 32 ? k_pilot[pilot(i) & 7u] : menu_hud_word("SP WEAPON");
}
static const char *row_value(u32 row)
{
    if (row) {
        const u32 i = of_row(row);
        return menu_hud_word(i < 32 ? k_order[s_order[i]] : s_special ? "ON" : "OFF");
    }
    u32 first = next_wingman(1);
    for (u32 i = first; i < 32; i = next_wingman(i)) if (s_order[i] != s_order[first]) return "-";
    return menu_hud_word(k_order[s_order[first]]);
}
static u32 rows(void)
{
    u32 n = 2;
    for (u32 i = next_wingman(1); i < 32; i = next_wingman(i)) ++n;
    return n;
}
void wing_page_step(s32 *row, u32 repeat, u32 pressed)
{
    const s32 n = (s32)rows();
    if (repeat & 1u) *row = (*row + n - 1) % n;
    if (repeat & 2u) *row = (*row + 1) % n;
    const u32 by = (repeat & 4u) ? WING_ORDERS - 1 : (repeat & 8u) || (pressed & 0x10u) ? 1 : 0;
    if (!by) return;
    const u32 i = *row ? of_row((u32)*row) : next_wingman(1);
    if (i >= 32) {
        if (*row) s_special = !s_special;
        for (u32 k = next_wingman(1); k < 32; k = next_wingman(k)) if (s_order[k]) return;
        if (s_special) order_all(WING_COVER);   /* (it is for those with orders) */
        return;
    }
    const u32 order = (s_order[i] + by) % WING_ORDERS;
    if (*row) { s_order[i] = (u8)order; s_last = order; }
    else order_all(order);
}
u32 wing_page_draw(u32 ot, u32 p, s32 row) { return pause_list(ot, p, rows(), (u32)row, row_name, row_value); }
