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
 *              it is an attack at a time: in, a missile, out again at full
 *              speed, and back from further off. Nobody turns circles with him:
 *              one that cannot get its nose round goes for the place behind
 *              him, slower and so tighter, and if that does not help it leaves
 *              and comes again
 *   evading    with him behind them one manoeuvre at a time: a break, a roll,
 *              a reversal, down and away. It costs them: for some seconds after
 *              it they fly on, at full speed and towards a friend if there is
 *              one, and can be shot at (`winded`)
 *   weapons    in a pass from ahead too; their gun when it would hit; on HARD
 *              and VERY HARD more than one missile on its way, and special
 *              weapons by the aircraft
 *   flares     one throw of the dice for an attack, however many missiles it
 *              has: seldom against the first at an aircraft, likelier against
 *              the second and the third, never out of a manoeuvre. One salvo
 *              aboard, two for the best, a long pause between them, and never
 *              two aircraft shortly after one another (`quiet`)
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
 * and wingmen.c when he fires. With bombs aboard he also flies at what is on
 * the ground, which the game's own approach does for all others (bomb_run).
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
    s16 winded, spent;                  /* to its next manoeuvre; to its next flares */
    s16 attack; u8 attacks;             /* ticks in which one more missile is the same attack; how many it has seen, to WARY */
    bool fitted;
} Pilot;
static Pilot s_pilot[32];
static struct {
    u32 rolled;                         /* weapons in the air an aircraft has made up its mind about */
    u32 gap;                            /* ticks to the next launch at the player */
    u32 quiet;                          /* and to the next flares, whoever's */
    u32 random;
} s_all = { .random = 1 };

/* where the last bomb of each is on its way to: nothing more there until it has burst (bomb_run) */
static struct { float x, z; s32 left; } s_hole[32];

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
bool enemies_fight(void) { return level() > EASY; }
bool cloud_cover(u32 pos) { return enemies_fight() && clouds_about(pos) > 0.5f; }
s32 cloud_reach(s32 reach, u32 pos) { return cloud_cover(pos) ? reach * 4 / 5 : reach; }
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
    s16 quiet;                          /* ticks between the flares of two aircraft */
    float leash;                        /* of what the mission gives it around its post */
    float gun;                          /* cosine: how well it aims before it fires */
} k_level[4] = {
    { 0, 0, 0, 0, 0, 0, 1.0f, 1.0f }, { 2, 1, 210, 1, 420, 900, 1.25f, 0.988f }, { 3, 2, 150, 2, 300, 750, 1.6f, 0.982f }, { 4, 3, 110, 4, 210, 600, 2.2f, 0.975f }
};
static const struct {
    u8 aim;                             /* ticks he is in front before a missile leaves; half of it from ahead */
    u8 notices;                         /* ticks he is behind before it does something */
    u8 flares, wary;                    /* salvos aboard; used, of a hundred attacks from the third on */
    u8 stuck;                           /* ticks it tries to get its nose on him before it leaves */
    u8 does[6];                         /* of a hundred: break, reverse, roll, down, over, run (shake_off) */
    s16 winded;                         /* ticks after a manoeuvre before it has another */
} k_skill[SKILLS] = {
    { 130, 90, 0,  0, 210, { 60,  0,  0,  0,  0, 40 }, 450 }, { 100, 60, 0,  0, 190, { 45, 10, 20,  0,  5, 20 }, 390 },
    {  75, 45, 1, 30, 180, { 30, 25, 18, 12,  8,  7 }, 330 }, {  60, 30, 1, 40, 160, { 22, 30, 16, 16, 12,  4 }, 270 },
    {  45, 22, 1, 50, 140, { 18, 34, 14, 18, 14,  2 }, 210 }, {  35, 15, 2, 55, 120, { 15, 36, 14, 19, 14,  2 }, 165 }
};
enum { FLARES_PAUSE = 750, ATTACK = 90, WARY = 3 };     /* ticks between two salvos of one aircraft; of one attack; attacks until it is as wary as it gets */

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
    s_all.gap = s_all.quiet = 0;
    memset(s_hole, 0, sizeof s_hole);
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

/* He is behind it. One manoeuvre, and then none for a while. */
static void shake_off(u32 i, Pilot *p, const Look *l, u32 s)
{
    if (p->winded) { begin(p, RUN, 90); return; }
    p->winded = (s16)(k_skill[s].winded + (s32)rnd(90));
    u32 r = rnd(100), what = 0;         /* (what does not fit is a break) */
    while (what < 5 && r >= k_skill[s].does[what]) r -= k_skill[s].does[what++];
    if (s >= 4 && l->d < 1800.0f && l->closing < -2.0f && mem_r8(mem_r32(fit(i) + 24)) >= 2 && rnd(4) == 0) {
        figure(i, p, COBRA, 4096, 0, CRUISE);                           /* (nose up, and he is past) */
        return;
    }
    switch (what) {
    case 1: begin(p, SCISSORS, 100 + (s32)rnd(60)); p->flip = (u8)rnd(2); return;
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
    /* round and round with him, or he is about to go past in front of its wing: out, and in again */
    const bool off = l->ahead < 0.6f && l->d < 6000.0f;
    p->stuck = (s16)(off ? p->stuck + (l->ahead < 0.1f && l->seen > 0.2f ? 2 : 1) : AC3_MAX(p->stuck - 2, 0));
    if (p->stuck <= k_skill[s].stuck) return;
    if (s >= 3 && !p->winded && rnd(3) == 0) {                          /* (or, the good ones, over the top or under him) */
        p->winded = k_skill[s].winded;
        if (room_above(i, l)) { over_the_top(i, p); return; }
        if (room_below(i, l)) { split_s(i, p); return; }
    }
    begin(p, RUN, 130 + (s32)rnd(70));
}
static void after_the_pass(u32 i, Pilot *p, const Look *l, u32 s)
{
    const u32 r = s ? rnd(100) : 0;
    if (p->winded || r < 55) begin(p, RUN, 120 + (s32)rnd(80));
    else if (r < 80 && room_above(i, l)) { p->winded = k_skill[s].winded; over_the_top(i, p); }
    else if (r < 90 && room_below(i, l)) { p->winded = k_skill[s].winded; split_s(i, p); }
    else begin(p, CHASE, 0);
}

static void unit(float v[3]) { const float n = sqrtf(dot(v, v)); for (u32 k = 0; k < 3; ++k) v[k] = n > 0.001f ? v[k] / n : 0; }

/* what it is about (for tools/tests/fight_bench.py): 0 after him, 1 getting away from him, 2 on its way out and back, 3 past him */
u32 fight_doing(u32 i)
{
    static const u8 k_about[] = { [CHASE] = 0, [TURN] = 1, [SCISSORS] = 1, [RUN] = 2, [PASS] = 3, [OVERSHOT] = 3, [FIGURE] = 1 };
    return k_about[s_pilot[i % 32].mode];
}

/* the next of its own side that could take him off its back, or NOBODY */
static u32 friend_of(u32 i, const Look *l)
{
    const u32 side = mem_r32(slot(i)) & 0x1C0u;
    u32 best = NOBODY;
    float near = 14000.0f;
    for (u32 k = 0; k < 32; ++k) {
        const u32 e = slot(k);
        if (k == i || (~mem_r32(e) & (0x4000u | side)) || mem_r16s(e + 78) <= 0 || (k > 1 && !(flags(k) & 1u))) continue;
        const Craft c = craft(k);
        const float to[3] = { c.at[0] - l->me.at[0], c.at[1] - l->me.at[1], c.at[2] - l->me.at[2] }, d = sqrtf(dot(to, to));
        if (d < 2000.0f || d > near || dot(to, l->me.way) < 0.2f * d) continue;         /* (ahead of it: it does not turn into his guns) */
        near = d;
        best = k;
    }
    return best;
}

/* the behaviours that go after somebody (ai_behaviours) */
static bool bomb_run(u32 i);
bool fight_flies(u32 i)
{
    if (bomb_run(i)) return true;
    const u32 a = rec(i), him = opponent(i);
    if (him == NOBODY || mem_r8(a + A_WHOM) != him) return false;
    Pilot *const p = pilot(i);
    const Look l = look(i, him);
    if (him) feel(p, &l);               /* (enemy_goal has) */
    const u32 s = skill(i);
    if (p->winded) --p->winded;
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
    if (p->mode == RUN && (l.d > 9000.0f || (p->behind > 45 && !p->winded))) begin(p, CHASE, 0);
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
        const u32 with = l.seen > 0.5f ? friend_of(i, &l) : NOBODY;     /* (he is behind it: past a friend with him) */
        const Craft c = craft(with == NOBODY ? i : with);
        for (u32 k = 0; k < 3; ++k) away[k] = with != NOBODY ? c.at[k] - l.me.at[k] : l.me.way[k] - (l.ahead > 0.0f ? 1.2f : 0.4f) * l.to[k];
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
        /* beside or behind him with the nose far off: for the place behind him, not for where he will be */
        const bool wide = s >= 2 && p->mode == CHASE && l.ahead < 0.55f && l.seen < 0.3f && l.d < 4500.0f;
        if (wide) for (u32 k = 0; k < 3; ++k) aim[k] = l.him.at[k] - l.him.way[k] * AC3_MIN(0.6f * l.d, 1400.0f);
        if (l.d > 5000.0f && s && (him || hunters(i))) {
            float across[3] = { l.to[2], 0, -l.to[0] };
            const float out = AC3_MIN((l.d - 5000.0f) * 0.5f, 3500.0f) * (p->side ? 1.0f : -1.0f);
            for (u32 k = 0; k < 3; ++k) aim[k] += across[k] * out;
            aim[1] -= p->side ? 900.0f : 0;
        }
        /* (it turns at the same rate at any speed: slower is tighter) */
        throttle = wide || (s && l.ahead < 0.5f && l.d < 6000.0f) ? SLOW : l.ahead < 0.2f ? CRUISE : l.d > 5000.0f ? FULL : WITH_HIM;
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

/* ---- a wingman's bombs ---- */

/* The game's bombs leave with one and a half times the aircraft's speed and
 * fall by 669 / 4096 of a unit a tick more each tick (wpn_bomb); within 1,024
 * units of where they burst everything is hit. So it comes in level, some 400 m
 * over the target, lets one go where it will come down there, flies on, and
 * turns round for the next when it has the room to. What else it comes over on
 * its way gets one too.
 *
 * The missions keep most wingmen higher than that, some at three and a half
 * kilometres. For this they may go lower (fight_low: ai_goals) and look at the
 * ground ahead themselves; done, the game's own rule has them climb back. */
static u32 bombed(u32 i)                /* what it is to bomb: a slot, or NOBODY */
{
    const u32 t = mem_r8(rec(i) + A_TARGET);
    return t >= 32 && t != NOBODY && wing_bombs(i) ? t : NOBODY;
}
bool fight_low(u32 i) { return bombed(i) != NOBODY; }

/* y of the way over the ground: `clear` above what is next on its way (y down) */
static float over_ground(const Look *l, float clear)
{
    GUEST_FRAME(f, 0x20);
    const u32 at = FRAME_AT(f, 0x10);
    float highest = 1e9f;
    for (u32 k = 0; k < 5; ++k) {
        for (u32 n = 0; n < 3; ++n) mem_w32(at + 4 * n, (u32)(s32)((l->me.at[n] + l->me.v[n] * 24.0f * (float)k) * 4096.0f));
        highest = AC3_MIN(highest, (float)ground_height(at, 0, 0) / 4096.0f);
    }
    return highest - clear;
}
/* a bomb let go now, and a target on the ground: how far that is along its way and beside it, how far the bomb comes, in how many ticks */
typedef struct { float on, beside, reach, ticks, flat; } Fall;
static Fall fall_at(const Craft *me, u32 k)
{
    const Craft him = craft(k);
    const float x = him.at[0] - me->at[0], z = him.at[2] - me->at[2], pull = 669.0f / 4096.0f, down = 1.5f * me->v[1], h = AC3_MAX(him.at[1] - me->at[1], 1.0f);
    Fall f = { .flat = AC3_MAX(sqrtf(me->v[0] * me->v[0] + me->v[2] * me->v[2]), 1.0f) };
    f.on = (x * me->v[0] + z * me->v[2]) / f.flat;
    f.beside = fabsf(x * me->v[2] - z * me->v[0]) / f.flat;
    f.ticks = (sqrtf(down * down + 2.0f * pull * h) - down) / pull;
    f.reach = 1.5f * f.flat * f.ticks;
    return f;
}
static bool under_it(u32 i, u32 k, const Fall *f)
{
    enum { BESIDE = 420, LATE = 700, ALIVE = 235, HOLE = 800 };
    if (f->on >= f->reach + f->flat || f->on <= f->reach - (float)LATE || f->beside >= (float)BESIDE || f->ticks >= (float)ALIVE) return false;
    const Craft c = craft(k);
    return !s_hole[i].left || fabsf(c.at[0] - s_hole[i].x) + fabsf(c.at[2] - s_hole[i].z) > (float)HOLE;
}
static bool bomb_run(u32 i)
{
    enum { HIGH = 2000, LATE = 700, NEXT = 3000 };
    const u32 a = rec(i), t = bombed(i);
    if (t == NOBODY || mem_r8(a + A_WHOM) != t) return false;
    Pilot *const p = pilot(i);
    const Look l = look(i, t);
    const Fall f = fall_at(&l.me, t);
    const float x = l.him.at[0] - l.me.at[0], z = l.him.at[2] - l.me.at[2], flat = f.flat;
    const float away = AC3_MAX(sqrtf(x * x + z * z), 1.0f), room = f.reach + 1.3f * circle(i, &l);
    mem_w8(a + A_PHASE, 1);
    if (s_hole[i].left) --s_hole[i].left;
    /* it, or whatever else it comes over on the way there and out again */
    u32 at = under_it(i, t, &f) ? t : NOBODY;
    if (at == NOBODY && ((mem_r32(mem_r32(G_WORLD) + 12) + i) & 1u))
        for (u32 k = 32; k < 64 && at == NOBODY; ++k) {
            if (k == t || !wing_may(k)) continue;
            const Fall other = fall_at(&l.me, k);
            if (under_it(i, k, &other)) at = k;
        }
    const bool gone = at != NOBODY && wing_drops(i, at);
    if (gone) {
        const Craft c = craft(at);
        s_hole[i].x = c.at[0]; s_hole[i].z = c.at[2]; s_hole[i].left = 240;
    }
    if (p->mode != RUN) {
        p->mode = CHASE;
        if (gone && at == t) begin(p, RUN, 150);
        else if (f.on < f.reach - (float)LATE && away < room) begin(p, RUN, 60);        /* (too near for this one) */
    } else if (--p->left <= 0 && away > room) begin(p, CHASE, 0);
    /* a point a little ahead: towards it, or straight on, and up or down to its height as steeply as it may */
    const bool out = p->mode == RUN;
    const float level = AC3_MIN(l.him.at[1] - (float)HIGH, over_ground(&l, 900.0f)), steep = 0.42f * (float)NEXT;
    float aim[3] = { l.me.at[0] + (float)NEXT * (out ? l.me.v[0] / flat : x / away), l.me.at[1] + AC3_CLAMP(level - l.me.at[1], -steep, steep),
                     l.me.at[2] + (float)NEXT * (out ? l.me.v[2] / flat : z / away) };
    aim[1] = AC3_MAX(aim[1], (float)mem_r32s(mem_r32(fit(i) + 24) + 4) / 4096.0f);       /* (its ceiling) */
    for (u32 k = 0; k < 3; ++k) mem_w32(a + A_AIM + 4 * k, (u32)(s32)AC3_CLAMP(aim[k] * 4096.0f, -2.1e9f, 2.1e9f));
    const u32 y = mem_r32(a + A_AIM + 4);
    goal_clamp(i, a + A_AIM);           /* (the area; not its floor) */
    mem_w32(a + A_AIM + 4, y);
    mem_w8(a + A_STATE, TURN_TO);
    mem_w8(a + A_THROTTLE, out ? FULL : CRUISE);
    return true;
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
    case SPECIAL_BOMB: launch_bomb(0x80068A58u, mem_r32(e), e + 8, e + 56, him, 512, 3, 1024, false); return;     /* (as the player's: player_weapons.c) */
    case SPECIAL_OSL:
        sound_at(25, slot(target) + 8, 0);
        launch_68F34(mem_r32(e), e + 8, e + 56, him);
        laser_beam(slot(target) + 8, slot(target) + 56);
        return;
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
    if (p->mode == CHASE && mem_r32(rec(i) + 160) < 4000u && rnd(100) < 60) begin(p, RUN, 120 + (s32)rnd(60));     /* (that was it, and out again) */
    if (!what || !p->special || skill(i) < 2 || rnd(100) >= 45 || mem_r32(rec(i) + 160) < 3000u) return false;
    --p->special;
    special_launch(i, 0, what);
    return true;
}

/* ---- flares ---- */

void enemies_launched(u32 n) { s_all.rolled &= ~(1u << (n & 31u)); }

/* Every tick, before the weapons act: one of the player's side is nearly at
 * an aircraft of these, and it throws flares or not. Two missiles at once, or
 * the parts of a M.I.R.V., are one attack and one throw of the dice. One that
 * is in a manoeuvre has made its choice: that, and no flares. */
void enemies_tick(void)
{
    for (u32 i = 2; i < 32; ++i)
        if (!(mem_r32(slot(i)) & 0x4000u) || !(flags(i) & 1u)) s_pilot[i].fitted = false;       /* (the place's next one is another) */
    if (!level()) return;
    if (s_all.gap) --s_all.gap;
    if (s_all.quiet) --s_all.quiet;
    for (u32 i = 2; i < 32; ++i) {
        if (s_pilot[i].spent) --s_pilot[i].spent;
        if (s_pilot[i].attack) --s_pilot[i].attack;
    }
    enum { NEARLY = 2600, WEAPONS = 32 };
    const u32 base = mem_r32(G_WEAPONS), mask = mem_r32(base + 5448);
    s_all.rolled &= mask;
    for (u32 n = 0; n < WEAPONS; ++n) {
        const u32 w = base + 200 + 164 * n, target = mem_r32(w + 112), i = target & 0x3Fu;
        if (!(mask >> n & 1u) || (s_all.rolled >> n & 1u) || target == 0xFFFFFFFFu || i < 2 || i >= 32) continue;
        if (!(mem_r32(w + 108) & 0x40u) || mem_r8(w + 5) > 1 || mem_r32s(w + 104) > NEARLY || !keen(i)) continue;
        Pilot *const p = pilot(i);
        s_all.rolled |= 1u << n;
        if (p->attack) continue;
        p->attack = ATTACK;
        if (p->attacks < WARY) ++p->attacks;
        if (!p->flares || p->spent || s_all.quiet || p->mode == TURN || p->mode == SCISSORS || p->mode == FIGURE) continue;
        if (rnd(100 * WARY) >= (u32)k_skill[skill(i)].wary * p->attacks) continue;
        --p->flares;
        p->spent = FLARES_PAUSE;
        s_all.quiet = (u32)k_level[level()].quiet;
        flares_throw(i);
    }
}
