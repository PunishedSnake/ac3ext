/*
 * logic/dogfight.c - how aircraft fight: the enemy's (ENEMIES: AGGRESSIVE), and
 * wingmen with an order (wingmen.c), who fly by the same rules at whoever they
 * were sent after.
 *
 * The game's difficulty is in the damage, in who may go after the player (one
 * on EASY, two otherwise) and in how good a missile is. How its aircraft fly
 * is the same on all four levels, and tame. An aircraft that has been near its
 * target for a few seconds gives it up (ai_goals, + 182 against the skill's
 * + 20: one to four seconds), the one the player has marked never goes for him
 * (pair_add), one he is behind flies on ahead of him for up to three quarters
 * of a minute and then does one trick (beh_attack_player), and in a pass from
 * ahead the seconds are over before a missile's two to sixty are.
 *
 * Here, from NORMAL on, they fight. Only what lies between the mission's
 * orders and the stick is new:
 *
 *   whom       those next to the player go for him, two to four at a time by
 *              the level, whoever he is after, and stay with him; one he has
 *              been behind for a moment turns on him whatever it was doing,
 *              an escort too, and goes back to its charge afterwards
 *   how        he is led, not followed; two or more come from both sides;
 *              after a pass they turn, pull over the top or run and come back;
 *              with him behind them they break, roll, reverse from side to
 *              side at low speed, pull down and away
 *   weapons    in a pass from ahead too; their gun when it would hit; on HARD
 *              and VERY HARD more than one missile on its way, and special
 *              weapons by the aircraft
 *   flares     against a missile that is nearly there, a few aboard
 *
 * What the skill in the mission's own record (0 to 3) and the level add up to
 * decides how much of it one can (skill()).
 *
 * The missions' scripts are as they were. An aircraft on a path, on a track,
 * with a special task, called away, held by the script or not yet in play is
 * none of these (enemy_keen), nor is the player hunted further from an
 * aircraft's post than `leash` times what the mission allows. The goal's kind,
 * its subject, the counts and flags the scripts ask for are never written;
 * the behaviour's number stays the game's pursuit (1) or attack (4), and
 * level-out, return and evasion come before all this (ai_goals). Missions in
 * tunnels, in space and in the net, and EASY, are the game's own.
 *
 * A wingman flies as an enemy of skill 2 or better would; his order says who,
 * and wingmen.c when he fires.
 *
 * How far an aircraft pulls and rolls, and how fast it can be, stays what its
 * record says; only its engine answers (fight_push).
 */
#include "logic/dogfight.h"
#include "logic/flares.h"
#include "logic/settings.h"

enum { A_GOAL = 28, A_SUBJECT = 31, A_POST = 32, A_ROOM = 48, A_BEHAVIOUR = 60, A_NEXT = 61, A_PHASE = 62, A_WHOM = 63,
       A_OFFSET = 68, A_GUN = 92, A_AIMED = 94, A_TARGET = 96, A_THROTTLE = 97, A_STATE = 99, A_AIM = 104, A_FIGURE = 120, A_TIRED = 182 };
enum { PURSUE = 1, CLOSE_ATTACK = 4, NOBODY = 255 };
enum { CRUISE = 0, FULL = 1, SLOW = 2, WITH_HIM = 6 };          /* the throttle's ways (ai_speed) */
enum { FLY_TO = 4, TURN_TO = 5, OVER_THE_TOP = 11, BREAK = 12, COBRA = 15, ENDED = 255 };       /* the stick's (ai_states) */
enum { EASY, NORMAL, HARD, VERY_HARD };
enum { SKILLS = 6 };

typedef enum { CHASE, TURN, SCISSORS, RUN, PASS, OVERSHOT, FIGURE } Mode;

typedef struct {
    u8 mode, was;                       /* what it is doing; + 1: a figure's state number */
    u8 flip, flares, special;
    u8 side;                            /* the one it comes from */
    s16 left, turn;                     /* ticks of the mode, and to the next reversal */
    s16 behind, stuck;                  /* ticks its opponent has been behind it; that it has not got its nose on him */
    s16 angry, reload, rest;            /* ticks it is after him for what he did; to its next missile; after a turn at him */
    bool fitted;
} Pilot;
static Pilot s_pilot[32];
static struct {
    u32 rolled;                         /* weapons in the air an aircraft has made up its mind about */
    u32 gap;                            /* ticks to the next launch at the player */
    u32 random;
} s_all = { .random = 1 };

static u32 rnd(u32 n) { s_all.random = s_all.random * 1664525u + 1013904223u; return (s_all.random >> 16) % n; }
static u32 rec(u32 i) { return mem_r32(G_AI_INFO) + 184 * i; }
static u32 fit(u32 i) { return mem_r32(G_SLOT_RECORDS) + 64 * i; }
static u32 flags(u32 i) { return mem_r32(G_SLOT_FLAGS + 4 * i); }

/* ---- how much of it ---- */

static u32 level(void)
{
    if (!g_setting[SET_ENEMIES]) return EASY;
    switch (mem_r16s(mem_r32(G_SCENE) + SC_MISSION)) {
    case 0: case 6: case 13: case 58:           /* no fights, or the story's own */
    case 32: case 47: case 53: case 55:         /* Geofront's tunnels */
    case 42: case 56:                           /* space */
        return EASY;
    default: return mem_r32(mem_r32(G_SCENE) + 916) & 3u;
    }
}
/* 0 to 5: the mission's record of the pilot and the level; a wingman's: 2 to 5 */
static u32 skill(u32 i)
{
    const u32 briefed = AC3_MIN(mem_r8(mem_r32(fit(i) + 24)), 3u);
    return (mem_r32(slot(i)) & 0x40u) ? briefed + 2u : briefed + level() - 1u;
}

/* (one record each: tables of eight bytes or less would go into the scratchpad,
 * which is full) */
static const struct {
    u8 hunters;                         /* after the player at a time */
    u8 coming;                          /* missiles at him */
    u8 gap;                             /* ticks between two launches at him, whoever's */
    u8 specials;                        /* special weapons an aircraft has */
    s16 reload;                         /* ticks between two of one aircraft's, and up to half of it more */
    float leash;                        /* of what the mission gives it around its post */
    float gun;                          /* cosine: how well it aims before it fires */
} k_level[4] = {
    { 0, 0, 0, 0, 0, 1.0f, 1.0f }, { 2, 1, 210, 1, 420, 1.25f, 0.988f }, { 3, 2, 150, 2, 300, 1.6f, 0.982f }, { 4, 3, 110, 4, 210, 2.2f, 0.975f }
};
static const struct {
    u8 aim;                             /* ticks he is in front before a missile leaves; half of it from ahead */
    u8 notices;                         /* ticks he is behind before it does something */
    u8 flares, wary;                    /* salvos aboard; used, of a hundred missiles */
    u8 does[6];                         /* of a hundred: break, reverse, roll, down, over, run (shake_off) */
} k_skill[SKILLS] = {
    { 130, 90, 0,  0, { 60,  0,  0,  0,  0, 40 } }, { 100, 60, 1, 30, { 45, 10, 20,  0,  5, 20 } },
    {  75, 45, 1, 45, { 30, 25, 18, 12,  8,  7 } }, {  60, 30, 2, 60, { 22, 30, 16, 16, 12,  4 } },
    {  45, 22, 2, 75, { 18, 34, 14, 18, 14,  2 } }, {  35, 15, 3, 85, { 15, 36, 14, 19, 14,  2 } }
};

/* by the aircraft's number (free_flight.c, k_aircraft) */
enum { SALVO = SPECIAL_SALVO, MIRV = SPECIAL_MIRV, LASER = SPECIAL_LASER };
static const u8 k_special[37] = {
    0, SALVO, SALVO, SALVO, MIRV, SALVO, MIRV, SALVO, MIRV, MIRV, SALVO, SALVO, SALVO, SALVO, SALVO, SALVO, MIRV, MIRV,
    SALVO, SALVO, LASER, SALVO, LASER, MIRV, 0, LASER, LASER, LASER, MIRV, MIRV, LASER, MIRV, MIRV, MIRV, LASER, LASER, MIRV
};

void enemies_reset(void)
{
    memset(s_pilot, 0, sizeof s_pilot);
    s_all.rolled = 0;
    s_all.gap = 0;
}

/* one of the enemy's that flies and fights, and that no script has in hand */
static bool keen(u32 i)
{
    if (!level()) return false;
    const u32 e = slot(i), f = flags(i), r = fit(i);
    if ((mem_r32(e) & 0x41C0u) != 0x4080u || !(f & 1u) || (f & 0x500002u) || mem_r16s(e + 78) <= 0) return false;
    if (mem_r8(rec(i) + A_GOAL) - 5u < 6u) return false;                /* (5 to 10: a path, a track, a task, a chase) */
    const u32 kind = mem_r32(mem_r32(r + 20));
    return (kind == 0 || kind == 2 || kind == 5) && (mem_r32(r + 28) || mem_r32(r + 32));
}
/* whom it fights by these rules: an aircraft's slot, or NOBODY */
static u32 opponent(u32 i)
{
    const u32 t = mem_r8(rec(i) + A_TARGET);
    if (!t) return keen(i) ? 0 : NOBODY;
    if (t >= 32 || !wing_ordered(i)) return NOBODY;
    const u32 kind = mem_r32(mem_r32(fit(i) + 20));
    return kind == 0 || kind == 2 || kind == 5 ? t : NOBODY;
}
static Pilot *pilot(u32 i)
{
    Pilot *const p = &s_pilot[i];
    if (!p->fitted) {
        *p = (Pilot){ .fitted = true, .side = (u8)rnd(2), .reload = (s16)rnd(90) };
        if (keen(i)) {
            p->flares = k_skill[skill(i)].flares;
            p->special = k_level[level()].specials;
        }
    }
    return p;
}

/* ---- where they are ---- */

typedef struct { float at[3], way[3], v[3], speed; } Craft;
typedef struct {
    Craft me, him;
    float to[3], d;                     /* the way to him, and how far */
    float ahead, seen;                  /* cosines: he from my nose, I from his */
    float closing;                      /* units a tick */
} Look;

static float dot(const float a[3], const float b[3]) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
static Craft craft(u32 i)
{
    const u32 e = slot(i);
    Craft c;
    for (u32 k = 0; k < 3; ++k) {
        c.at[k] = (float)mem_r32s(e + 8 + 4 * k) / 4096.0f;
        c.v[k] = (float)mem_r32s(e + 56 + 4 * k) / 4096.0f;
    }
    c.speed = sqrtf(dot(c.v, c.v));
    for (u32 k = 0; k < 3; ++k) c.way[k] = c.speed > 0.01f ? c.v[k] / c.speed : k == 2;
    return c;
}
static Look look(u32 i, u32 at)
{
    Look l = { .me = craft(i), .him = craft(at) };
    float way[3];
    for (u32 k = 0; k < 3; ++k) { l.to[k] = l.him.at[k] - l.me.at[k]; way[k] = l.me.v[k] - l.him.v[k]; }
    l.d = AC3_MAX(sqrtf(dot(l.to, l.to)), 1.0f);
    for (u32 k = 0; k < 3; ++k) l.to[k] /= l.d;
    l.ahead = dot(l.me.way, l.to);
    l.seen = -dot(l.him.way, l.to);
    l.closing = dot(way, l.to);
    return l;
}

/* is he behind it? */
static void feel(Pilot *p, const Look *l)
{
    if (l->seen > 0.83f && l->ahead < 0.1f && l->d < 8192.0f) p->behind = (s16)AC3_MIN(p->behind + 1, 300);
    else if (p->behind) --p->behind;
}

/* ---- whom an enemy goes for ---- */

static bool he_flies(void)
{
    const u32 e = slot(0);
    return (mem_r32(e) & 0x4000u) && mem_r16s(e + 78) > 0 && !(mem_r32(mem_r32(G_PLAYER)) & 0x7000u);
}
static u32 hunters(u32 but)
{
    u32 n = 0;
    for (u32 i = 2; i < 32; ++i) n += i != but && (~mem_r32(slot(i)) & 0xC080u) == 0 && mem_r8(rec(i) + A_TARGET) == 0;
    return n;
}
/* the square around its post, or around whom it guards, that the mission gives it (ai_check_home) */
static bool in_reach(u32 i, u32 where, float more)
{
    const u32 a = rec(i), kind = mem_r8(a + A_GOAL), post = kind == 2 || kind == 4 ? slot(mem_r8(a + A_SUBJECT)) + 8 : a + A_POST;
    const float room = (float)mem_r32s(a + A_ROOM) * more;
    return fabsf((float)mem_r32s(where) - (float)mem_r32s(post)) <= room && fabsf((float)mem_r32s(where + 8) - (float)mem_r32s(post + 8)) <= room;
}

static void let_go(u32 i)
{
    pair_drop_target(i);
    mem_w8(rec(i) + A_TARGET, NOBODY);
    s_pilot[i].angry = s_pilot[i].behind = 0;
    s_pilot[i].rest = 240;
}
/* One he is behind turns on him; if that is one too many, those furthest from
 * him take a rest. */
static void relieve(u32 but)
{
    while (hunters(but) >= k_level[level()].hunters) {
        u32 who = NOBODY;
        float far = 0;
        for (u32 i = 2; i < 32; ++i) {
            if (i == but || (~mem_r32(slot(i)) & 0xC080u) || mem_r8(rec(i) + A_TARGET) || !keen(i)) continue;
            const float d = look(i, 0).d + (s_pilot[i].behind ? 0 : 6000.0f);
            if (d > far) { far = d; who = i; }
        }
        if (who == NOBODY) return;
        let_go(who);
    }
}

bool enemy_goal(u32 i)
{
    if (!keen(i)) return false;
    enum { ANGRY = 600, NEAR = 9000 };
    Pilot *const p = pilot(i);
    const u32 a = rec(i), had = mem_r8(a + A_TARGET), kind = mem_r8(a + A_GOAL), lv = level();
    if (p->reload) --p->reload;
    if (p->rest) --p->rest;
    if (!he_flies()) return false;
    const Look l = look(i, 0);
    feel(p, &l);
    if (p->behind > k_skill[skill(i)].notices) p->angry = ANGRY;
    else if (p->angry) --p->angry;

    if (!in_reach(i, slot(i) + 8, k_level[lv].leash)) { p->angry = 0; return false; }     /* (too far: the game sends it home) */
    if (!p->angry) {
        if (kind == 2 || kind == 4) return false;                       /* (an escort, left alone) */
        if (hunters(i) >= k_level[lv].hunters) {                              /* (enough of them; the game's own pick may have been him) */
            if (!had) let_go(i);
            return false;
        }
        if (had && (p->rest || !in_reach(i, slot(0) + 8, k_level[lv].leash))) return false;
        if (had && had != NOBODY && (lv < HARD || l.d > (float)NEAR)) return false;     /* (busy with another) */
    }
    if (had) {
        if (p->angry) relieve(i);
        /* the game's list has two places for who is after whom; more are after him without one */
        pair_drop_target(i);
        if (pair_add(i, 0) == NOBODY) mem_w8(G_PAIRS + 4 * i + 1, 0);
        mem_w8(a + A_TARGET, 0);
        mem_w16(a + A_AIMED, 0);
        p->mode = CHASE;
        p->stuck = 0;
        p->side ^= 1u;
    }
    const u32 missile = mem_r32(fit(i) + 28);
    mem_w8(a + A_NEXT, l.d < (missile ? (float)mem_r32(missile + 8) : 3000.0f) ? CLOSE_ATTACK : PURSUE);
    mem_w8(a + A_WHOM, 0);
    for (u32 k = 0; k < 12; k += 4) mem_w32(a + A_OFFSET + k, 0);
    mem_w16(a + A_TIRED, 0);
    mem_w32(G_SLOT_FLAGS + 4 * i, flags(i) | 0x10000u);                 /* (weapons free: ai_weapons) */
    return true;
}

/* ---- how it flies ---- */

/* the room a half circle up or down takes, in units */
static float circle(u32 i, const Look *l)
{
    const float rate = (float)AC3_MAX(mem_r16s(mem_r32(fit(i) + 20) + 26), 8) * (6.2832f / 16384.0f);
    return 2.4f * l->me.speed / rate;
}
/* y is down: the floor is the greater */
static bool room_below(u32 i, const Look *l) { return l->me.at[1] + circle(i, l) < (float)mem_r32s(mem_r32(fit(i) + 24) + 8) / 4096.0f; }
static bool room_above(u32 i, const Look *l) { return l->me.at[1] - circle(i, l) > (float)mem_r32s(mem_r32(fit(i) + 24) + 4) / 4096.0f; }

static void begin(Pilot *p, Mode mode, s32 ticks) { p->mode = (u8)mode; p->left = (s16)ticks; p->turn = 0; p->behind = 0; p->stuck = 0; }

/* One of the game's own figures: pull `pitch`, roll `roll` (ai_states). */
static void figure(u32 i, Pilot *p, u32 state, s32 pitch, s32 roll, u32 throttle)
{
    const u32 a = rec(i);
    mem_w16(a + A_FIGURE, (u32)pitch);
    mem_w16(a + A_FIGURE + 2, 0);
    mem_w16(a + A_FIGURE + 4, (u32)roll);
    mem_w8(a + A_STATE, state);
    mem_w8(a + A_THROTTLE, throttle);
    begin(p, FIGURE, 300);
}
static void split_s(u32 i, Pilot *p) { figure(i, p, BREAK, 0x2000, 0x2000 - mem_r16s(slot(i) + 28), CRUISE); }
static void over_the_top(u32 i, Pilot *p) { figure(i, p, OVER_THE_TOP, 0, 0, FULL); }

/* He is behind it. */
static void shake_off(u32 i, Pilot *p, const Look *l, u32 s)
{
    u32 r = rnd(100), what = 0;         /* (what does not fit is a break) */
    while (what < 5 && r >= k_skill[s].does[what]) r -= k_skill[s].does[what++];
    if (s >= 4 && l->d < 1800.0f && l->closing < -2.0f && mem_r8(mem_r32(fit(i) + 24)) >= 2 && rnd(4) == 0) {
        figure(i, p, COBRA, 4096, 0, CRUISE);                           /* (nose up, and he is past) */
        return;
    }
    switch (what) {
    case 1: begin(p, SCISSORS, 150 + (s32)rnd(100)); p->flip = (u8)rnd(2); return;
    case 2: figure(i, p, BREAK, 1500 + (s32)rnd(900), rnd(2) ? 0x3FF0 : -0x3FF0, CRUISE); return;
    case 3: if (room_below(i, l)) { split_s(i, p); return; } break;
    case 4: if (room_above(i, l)) { over_the_top(i, p); return; } break;
    case 5: if (l->d > 3500.0f) { begin(p, RUN, 200); return; } break;
    default: break;
    }
    begin(p, TURN, 60 + (s32)rnd(50));
}

/* what next, while it is after him */
static void choose(u32 i, Pilot *p, const Look *l, u32 s)
{
    if (p->behind > k_skill[s].notices) { shake_off(i, p, l, s); return; }
    if (l->ahead > 0.5f && l->seen > 0.5f && l->closing > 35.0f && l->d < l->closing * 22.0f) {
        begin(p, PASS, 24 + (s32)(l->d / l->closing));                  /* (past each other, not into) */
        return;
    }
    if (l->ahead > 0.6f && l->seen < -0.4f && l->d < 1100.0f && l->closing > 5.0f) { begin(p, OVERSHOT, 40); return; }
    p->stuck = (s16)(l->ahead < 0.6f && l->d < 6000.0f ? p->stuck + 1 : 0);
    if (p->stuck > 170 && s) {                                          /* (round and round) */
        const u32 r = rnd(3);
        if (r == 0 && room_above(i, l)) over_the_top(i, p);
        else if (r == 1 && room_below(i, l)) split_s(i, p);
        else begin(p, RUN, 170 + (s32)rnd(80));
    }
}
static void after_the_pass(u32 i, Pilot *p, const Look *l, u32 s)
{
    const u32 r = s ? rnd(100) : 99;
    if (r < 28 && room_above(i, l)) over_the_top(i, p);
    else if (r < 40 && room_below(i, l)) split_s(i, p);
    else if (r < 68) begin(p, RUN, 150 + (s32)rnd(90));
    else begin(p, TURN, 40);
}

static void unit(float v[3]) { const float n = sqrtf(dot(v, v)); for (u32 k = 0; k < 3; ++k) v[k] = n > 0.001f ? v[k] / n : 0; }

/* the behaviours that go after somebody (ai_behaviours) */
bool fight_flies(u32 i)
{
    const u32 a = rec(i), him = opponent(i);
    if (him == NOBODY || mem_r8(a + A_WHOM) != him) return false;
    Pilot *const p = pilot(i);
    const Look l = look(i, him);
    if (him) feel(p, &l);               /* (enemy_goal has) */
    const u32 s = skill(i);
    mem_w8(a + A_PHASE, 1);
    if (p->mode == FIGURE) {
        if (--p->left > 0 && mem_r8(a + A_STATE) != ENDED) return true;
        begin(p, CHASE, 0);
    } else if (p->mode != CHASE && --p->left <= 0) {
        const bool passed = p->mode == PASS;
        begin(p, CHASE, 0);
        if (passed) after_the_pass(i, p, &l, s);
    }
    if (p->mode == CHASE) choose(i, p, &l, s);
    if (p->mode == RUN && (l.d > 9000.0f || p->behind > 45)) begin(p, CHASE, 0);
    if (p->mode == FIGURE) return true;

    float right[3] = { l.me.way[2], 0, -l.me.way[0] }, aim[3];          /* (to one side of its way, level) */
    unit(right);
    u32 throttle = CRUISE;
    switch (p->mode) {
    case SCISSORS:
        if (--p->turn <= 0) { p->flip ^= 1u; p->turn = (s16)(26 + rnd(16)); }
        for (u32 k = 0; k < 3; ++k) aim[k] = l.me.at[k] + l.me.way[k] * 1200.0f + right[k] * (p->flip ? 3500.0f : -3500.0f);
        aim[1] += p->flip ? -700.0f : 500.0f;
        throttle = SLOW;
        break;
    case RUN: {
        float away[3];
        for (u32 k = 0; k < 3; ++k) away[k] = l.me.way[k] - (l.ahead > 0.0f ? 1.2f : 0.4f) * l.to[k];
        away[1] *= 0.3f;
        unit(away);
        for (u32 k = 0; k < 3; ++k) aim[k] = l.me.at[k] + away[k] * 9000.0f;
        throttle = FULL;
        break;
    }
    case PASS:
        for (u32 k = 0; k < 3; ++k) aim[k] = l.me.at[k] + l.me.way[k] * 3000.0f + right[k] * (p->side ? 700.0f : -700.0f);
        aim[1] -= 350.0f;
        throttle = FULL;
        break;
    case OVERSHOT:
        for (u32 k = 0; k < 3; ++k) aim[k] = l.him.at[k] - l.him.way[k] * 600.0f;
        aim[1] -= 1200.0f;
        throttle = SLOW;
        break;
    default: {
        /* in the gun's reach where its bullets meet him (they fly 170 units a
         * tick), further off where it meets him itself */
        const bool gun = l.d < 2600.0f;
        const float t = gun ? l.d / 170.0f : AC3_MIN(l.d / AC3_MAX(1.2f * l.me.speed + l.closing, 40.0f), 60.0f);
        for (u32 k = 0; k < 3; ++k) aim[k] = l.him.at[k] + (l.him.v[k] - (gun ? l.me.v[k] : 0)) * t;
        if (l.d > 5000.0f && s && (him || hunters(i))) {
            float across[3] = { l.to[2], 0, -l.to[0] };
            const float out = AC3_MIN((l.d - 5000.0f) * 0.5f, 3500.0f) * (p->side ? 1.0f : -1.0f);
            for (u32 k = 0; k < 3; ++k) aim[k] += across[k] * out;
            aim[1] -= p->side ? 900.0f : 0;
        }
        throttle = l.ahead < 0.2f ? CRUISE : l.d > 5000.0f ? FULL : WITH_HIM;
        break;
    }
    }
    for (u32 k = 0; k < 3; ++k) mem_w32(a + A_AIM + 4 * k, (u32)(s32)AC3_CLAMP(aim[k] * 4096.0f, -2.1e9f, 2.1e9f));
    goal_clamp(i, a + A_AIM);
    mem_w8(a + A_STATE, s ? TURN_TO : FLY_TO);
    mem_w8(a + A_THROTTLE, throttle);
    return true;
}

/* Most of the missions' records let an aircraft change its speed by a hundredth
 * of what an engine can (+ 16: 1 to 110; 227 is one g): it had the one it came
 * with for the whole fight. */
s32 fight_push(u32 i, s32 most)
{
    const u32 him = opponent(i);
    return him == NOBODY || mem_r8(rec(i) + A_WHOM) != him ? most : AC3_MAX(most, 60 + 20 * (s32)skill(i));
}

/* ---- its weapons ---- */

static bool after_him(u32 i) { return !mem_r8(rec(i) + A_TARGET) && keen(i); }

/* The game's pilots of skill 1 do not fire when they aim well, those of 0 only
 * far beside, the others at whatever is not behind them. */
s32 fight_gun(u32 i)
{
    const u32 a = rec(i), him = opponent(i);
    if (him == NOBODY) return -1;
    const Look l = look(i, him);
    if (!mem_r16(a + A_GUN) && skill(i) >= 2) mem_w16(a + A_GUN, 40);   /* (its first burst is a second in coming) */
    float lead[3];
    for (u32 k = 0; k < 3; ++k) lead[k] = l.to[k] * l.d + (l.him.v[k] - l.me.v[k]) * l.d / 170.0f;
    unit(lead);
    return dot(l.me.way, lead) > k_level[him ? NORMAL : level()].gun;
}

/* The game keeps to the gun where the gun reaches, 1,000 m for some, aimed or
 * not. */
bool fight_fires_near(u32 i) { return opponent(i) != NOBODY && mem_r32(rec(i) + 160) > 1100u && !fight_gun(i); }

bool enemy_joins(u32 i) { return after_him(i) && mem_r8(mem_r32(G_WEAPONS) + 136) < k_level[level()].coming; }

s32 enemy_patience(u32 i, s32 briefed)
{
    if (!after_him(i)) return briefed;
    const Pilot *const p = pilot(i);
    if (p->reload || s_all.gap) return 0x7FFF;
    const Look l = look(i, 0);
    const s32 aim = k_skill[skill(i)].aim;
    return AC3_MIN(briefed, l.ahead > 0.7f && l.seen > 0.7f ? aim / 2 : aim);
}

/* A special weapon of the aircraft in slot i at another. */
void special_launch(u32 i, u32 target, u32 what)
{
    enum { BEST = 66050, GOOD = 65794 };        /* (of the game's four ways: ai_missile) */
    GUEST_FRAME(f, 0x40);
    const u32 out = FRAME_AT(f, 0x10), at = FRAME_AT(f, 0x20), e = slot(i), him = mem_r32(slot(target));
    switch (what) {
    case SPECIAL_MIRV: launch_dispenser(mem_r32(e), e + 8, e + 56, him); return;
    case SPECIAL_LASER: launch_rocket_18(mem_r32(e), e + 8, e + 56, him); return;
    case SPECIAL_SHORT: launch_sam_12(mem_r32(e), e + 8, e + 56, him); return;
    case SPECIAL_GROUND: launch_sam_13(mem_r32(e), e + 8, e + 56, him); return;
    default: break;
    }
    for (s32 side = -1; side <= 1; side += 2) {                         /* two, one from under each wing */
        mem_w32(out, (u32)(side * 9) << 12); mem_w32(out + 4, 3u << 12); mem_w32(out + 8, 0); mem_w32(out + 12, 0);
        from_local(e + 8, out, at);
        for (u32 k = 0; k < 8; k += 4) mem_w32(at + 16 + k, mem_r32(e + 24 + k));                   /* (a weapon takes the way it points from behind its place) */
        spawn_weapon(mem_r32(e), at, e + 56, (s32)him, mem_r32(e) & 0x40u ? BEST : GOOD);
    }
}
/* the one an aircraft of this kind has */
u32 special_of(s32 type) { return type > 0 && type < (s32)AC3_COUNT(k_special) ? k_special[type] : 0; }

bool enemy_fired(u32 i, u32 target)
{
    if (target || !after_him(i)) return false;
    Pilot *const p = pilot(i);
    const u32 wait = (u32)k_level[level()].reload, what = special_of(mem_r16s(slot(i) + 72));
    p->reload = (s16)(wait + rnd(wait / 2));
    s_all.gap = k_level[level()].gap;
    if (!what || !p->special || skill(i) < 2 || rnd(100) >= 45 || mem_r32(rec(i) + 160) < 3000u) return false;
    --p->special;
    special_launch(i, 0, what);
    return true;
}

/* ---- flares ---- */

void enemies_launched(u32 n) { s_all.rolled &= ~(1u << (n & 31u)); }

/* Every tick, before the weapons act: one of the player's side is nearly at
 * an aircraft of these, and it has seen it or not. */
void enemies_tick(void)
{
    for (u32 i = 2; i < 32; ++i)
        if (!(mem_r32(slot(i)) & 0x4000u) || !(flags(i) & 1u)) s_pilot[i].fitted = false;       /* (the place's next one is another) */
    if (!level()) return;
    if (s_all.gap) --s_all.gap;
    enum { NEARLY = 2600, WEAPONS = 32 };
    const u32 base = mem_r32(G_WEAPONS), mask = mem_r32(base + 5448);
    s_all.rolled &= mask;
    for (u32 n = 0; n < WEAPONS; ++n) {
        const u32 w = base + 200 + 164 * n, target = mem_r32(w + 112), i = target & 0x3Fu;
        if (!(mask >> n & 1u) || (s_all.rolled >> n & 1u) || target == 0xFFFFFFFFu || i < 2 || i >= 32) continue;
        if (!(mem_r32(w + 108) & 0x40u) || mem_r8(w + 5) > 1 || mem_r32s(w + 104) > NEARLY || !keen(i)) continue;
        Pilot *const p = pilot(i);
        s_all.rolled |= 1u << n;
        if (!p->flares || rnd(100) >= k_skill[skill(i)].wary) continue;
        --p->flares;
        flares_throw(i);
    }
}
