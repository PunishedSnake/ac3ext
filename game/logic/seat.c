/*
 * logic/seat.c - the second player's place (docs/MODES.md, "Two players").
 *
 * The game has one of everything that is a player's: the stick and how far it
 * has come, the state of his flight, his weapons, his approach, the pad as the
 * layout maps it. The code finds them by pointers and calls slot 0 "the player"
 * in some 85 places. It is not given a second set of all that to choose from:
 * when it is the second player's turn, his things are put where the first's are
 * and slot 0 is his aircraft (seat_turn), and the same code runs for him. After
 * it both are back in their places. With one player nothing here runs.
 *
 * His aircraft is Ahab's: one more in every mission (extra_units.c), a wingman
 * by the game's count, or his place in a match (versus.c). He has it from the
 * moment it is there, if there is a second pad; SELECT and START together give it
 * to the AI and take it back, START alone is the pause, as on the first pad.
 * The AI goes on thinking for it, so that the mission's scripts and the other
 * aircraft find what they expect, but what it decides does not move it
 * (seat_before_ai, seat_after_ai). When he is shot down he is back ten seconds
 * later, behind Nemo.
 *
 * What he fires is his aircraft's, as when the AI fires it: slot numbers inside
 * the game's records are the ones they are when it is nobody's turn, but for an
 * aircraft's own and the camera's, which seat_turn exchanges. It does the damage
 * a player's weapons do, and he takes a player's (step2.c, damage_apply). His
 * special weapon is the one chosen for him on the hangar's page of wingmen.
 *
 * Still the first player's alone: TLS, the missile camera, voices.
 */
#include "logic/seat.h"
#include "logic/duo.h"
#include "logic/settings.h"
#include "logic/versus.h"
#include "logic/own_mission.h"
#include "logic/planes.h"
#include "logic/flares.h"
#include "logic/extra_units.h"
#include "logic/dogfight.h"

#define K_ARMS  0x800BD098u
#define K_SIGHT 0x800C6D68u
#define K_WARNED 0x800C6ECCu
enum {
    SIGHT = 24, S_TARGET = 6, S_LOCKED = 10, S_SHOWN = 11,             /* (slot numbers; 255: none) */
    SLOT_BYTES = 88, E_PLACE = 8, E_MOTION = 60,        /* an aircraft's record: from its place to its speed */
    E_FLAGS = 84, E_HP = 78, E_TYPE = 72,
    FLIES = 0x80000000, HITS = 0x7FFF, MISSED = 0x8000, SIDES = 0x1C0, SOLID = 0x400, NEAR = 0x2000,
    PAD_MAPPED = 288, PAD_BYTES = 60, PAD_CONFIG = 348, PRESSED = 300, MAPPED_START = 0x40, MAPPED_FIRE = 0x1000,
    PS1_SELECT = 0x0001, PS1_START = 0x0008, PAUSED = 0x20000000, FLIGHT_BEGUN = 0x1C000,
    BACK_AGAIN = 300,                   /* ticks */
};
/* what is the player's in the game's memory: a pointer to it (0: it is at `at`), how far in, how much */
static const struct { u32 pointer, at, bytes; } k_his[] = {
    { 0x800BD088u, 0, 8 },              /* the stick, as far as it has come */
    { 0x800BD08Cu, 0, 16 },             /* the controls as flown */
    { 0x800BD090u, 0, 16 },             /* the surfaces */
    { G_PLAYER,    0, 112 },            /* his flight */
    { K_ARMS,      0, 60 },             /* his weapons, and his aircraft's flight record */
    { 0x800BD0A0u, 0, 56 },             /* his approach */
    { G_SCENE, PAD_MAPPED, PAD_BYTES }, /* his pad */
    { 0, K_SIGHT, SIGHT },              /* the HUD's colours, his target, the radar's range */
    { 0, 0x800BCEC8u, 8 },              /* the seeker and its box */
    { 0, 0x800BCF98u, 4 },              /* how long the target has been out of sight */
    { 0, K_WARNED, 4 },                 /* a missile is near: the HUD's warning */
    { 0, 0x800C7180u, 16 }, { 0, 0x800BCFC0u, 4 }, { 0, 0x800C6D64u, 4 },       /* which warning is up, for how long; the blinking after a hit */
    { 0, 0x800C79C8u, 512 }, { 0, 0x800BD070u, 4 },     /* where his gun has pointed: the ring of the gunsight */
    { 0, G_NEAR_ANGLE, 4 }, { 0, G_NEAR_DIST, 4 },      /* how far his weapon reaches */
};
enum { HIS = sizeof k_his / sizeof k_his[0], HIS_BYTES = 8 + 16 + 16 + 112 + 60 + 56 + PAD_BYTES + SIGHT + 8 + 4 + 4 + 16 + 4 + 4 + 512 + 4 + 8 };
enum { RELATION = 40 };                 /* where an aircraft or a ground target is from him: G_RELATION's records */
extern unsigned g_highg_ticks;
static int *const k_ints[] = { (int *)&g_highg_gain_p, (int *)&g_highg_strain, &g_highg_on, &g_highg_stall, &g_highg_request, (int *)&g_highg_ticks, &g_radar_zoom };
enum { INTS = sizeof k_ints / sizeof k_ints[0] };

int g_seat;
static struct {
    u32 world, who;                     /* the mission and the slot he flies in; 0: he does not */
    u8 kept[HIS_BYTES] __attribute__((aligned(4)));     /* the things of the one whose turn it is not */
    int ints[INTS];
    u8 relations[64][RELATION] __attribute__((aligned(4)));
    u32 near[2];                        /* the slots near him, a bit each */
    s32 looks;                          /* the target he looks at while the button is held */
    u8 motion[E_MOTION] __attribute__((aligned(4)));
    u16 held;                           /* his pad, a frame ago */
    bool reconnect;                     /* wait for released buttons before retaking the seat */
    bool given;                         /* he has left it to the AI */
    bool special;                       /* the special weapon is on the button, */
    u8 store, flares;                   /* so many of it are left; 255: all he came with */
    u8 shown, burnt;                    /* ticks its name is bright, their number is there */
    u16 gone;                           /* ticks since he was shot down */
    u32 came;                           /* the mission he came to */
} s_two;
u8 g_pad_two[2];                        /* the second pad's motors, small and big (machine.c) */

static void swap(u8 *a, u8 *b, u32 n)
{
    u32 *p = (u32 *)a, *q = (u32 *)b;
    for (u32 i = 0; i < n / 4; ++i) { const u32 t = p[i]; p[i] = q[i]; q[i] = t; }
}
/* an aircraft's own number, in its record and in the camera's: 0 and his are exchanged */
static void swap_number(u32 at)
{
    const u32 v = mem_r32(at), n = v & 63u;
    if (n == 0 || n == s_two.who) mem_w32(at, (v & ~63u) | (n ? 0 : s_two.who));
}
static void swap_words(u32 a, u32 b) { const u32 t = mem_r32(a); mem_w32(a, mem_r32(b)); mem_w32(b, t); }

void seat_turn(int whose)
{
    if (whose == g_seat || !s_two.who) return;
    g_seat = whose;
    u8 *at = s_two.kept;
    for (u32 i = 0; i < HIS; at += k_his[i++].bytes) swap(mem_ptr((k_his[i].pointer ? mem_r32(k_his[i].pointer) : 0) + k_his[i].at, k_his[i].bytes), at, k_his[i].bytes);
    for (u32 i = 2; i < 64; ++i) {
        const u32 r = mem_r32(G_RELATION + 4 * i);
        if (r) swap(mem_ptr(r, RELATION), s_two.relations[i], RELATION);
    }
    for (u32 i = 0; i < INTS; ++i) { const int t = *k_ints[i]; *k_ints[i] = s_two.ints[i]; s_two.ints[i] = t; }
    const u32 view = mem_r32(s_two.world + 40);
    swap_number(slot(0)); swap_number(slot(s_two.who));
    swap_number(view);
    for (u32 k = 196; k <= 200; k += 4) if (mem_r32(view + k) < 64) swap_number(view + k);
    swap_words(mem_r32(G_SLOTS), mem_r32(G_SLOTS) + 4 * s_two.who);
    if (versus_sides()) {               /* (each is his own side's, and the other the enemy) */
        const u32 a = slot(0), b = slot(s_two.who), x = (mem_r32(a) ^ mem_r32(b)) & SIDES;
        mem_w32(a, mem_r32(a) ^ x); mem_w32(b, mem_r32(b) ^ x);
    }
}
/* the word his weapons know him by: with his own number and side */
u32 seat_shooter(u32 e) { return g_seat ? (mem_r32(e) & ~(63u | SIDES)) | (mem_r32(versus_sides() ? slot(s_two.who) : e) & SIDES) | s_two.who : mem_r32(e); }
s32 seat_shown(void) { return s_two.looks; }

static bool flies(u32 i)                /* there, and on the player's side unless it is a duel */
{
    const u32 is = 0x14000u | (versus_sides() ? 0 : 0x40u);
    return (mem_r32(slot(i)) & is) == is && mem_r16s(slot(i) + E_HP) > 0;
}
bool seat_taken(void) { return s_two.who && s_two.world == mem_r32(G_WORLD); }
bool seat_has(u32 i) { return i && i == s_two.who && seat_taken(); }
static u32 ahab(void) { return versus_on() ? versus_ahab() : extra_slot(EXTRA_AHAB); }
u32 seat_ahab(void) { return ahab(); }
u32 seat_slot(void)
{
    if (seat_taken()) return s_two.who;
    if (ahab() && flies(ahab())) return ahab();
    if (ahab()) return 0;
    for (u32 i = 2; i < 32; ++i) if (flies(i)) return i;
    return 0;
}
void seat_reset(void)
{
    seat_turn(0);
    s_two.who = s_two.came = 0;
    s_two.given = s_two.special = false;
    s_two.shown = s_two.burnt = 0;
    s_two.held = 0;
    s_two.reconnect = false;
    s_two.gone = 0;
    s_two.store = s_two.flares = 255;
    g_pad_two[0] = g_pad_two[1] = 0;
}

/* Ahab, beside Nemo and a little behind him, as fast and the same way. */
static bool ahab_comes(void)
{
    const u32 p = slot(0), i = extra_slot(EXTRA_AHAB);
    if (!i || (mem_r32(p) & FLIGHT_BEGUN) != FLIGHT_BEGUN) return false;
    ExtraUnit a = { .plane = (u8)ahab_plane(), .side = SIDE_ALLY, .skill = 2, .pilot = 7, .seeks = 255 };
    const float vx = (float)mem_r32s(p + 56), vz = (float)mem_r32s(p + 64), v = sqrtf(vx * vx + vz * vz) + 1.0f, side = 70.0f * 4096, back = 90.0f * 4096;
    a.at[0] = mem_r32s(p + 8) + (s32)(vz / v * side - vx / v * back);
    a.at[1] = mem_r32s(p + 12);
    a.at[2] = mem_r32s(p + 16) + (s32)(-vx / v * side - vz / v * back);
    a.turn = (u16)mem_r16(p + 26);
    a.points = (s16)mem_r32(player_def((s32)ahab_type()) + 132);
    if (mem_r32s(mem_r32(G_SCENE) + 916) >= 2) a.points = 30;   /* (as Nemo: player_state) */
    if (!extra_comes(EXTRA_AHAB, &a)) return false;
    const u32 e = slot(i);
    for (u32 k = 24; k < 32; k += 4) mem_w32(e + k, mem_r32(p + k));
    for (u32 k = 56; k < 68; k += 4) mem_w32(e + k, mem_r32(p + k));
    return true;
}
static void ahab_tick(void)
{
    const u32 i = extra_slot(EXTRA_AHAB), world = mem_r32(G_WORLD);
    if (!i || versus_on()) return;
    if (s_two.came != world) {
        if (mem_r32(world + 12) > 2 && ahab_comes()) s_two.came = world;
        return;
    }
    if (flies(i)) { s_two.gone = 0; return; }
    if (++s_two.gone < BACK_AGAIN || mem_r16s(slot(0) + E_HP) <= 0 || (player_mode() & 0x7000u)) return;
    extra_goes(EXTRA_AHAB);
    if (ahab_comes()) s_two.gone = 0;
}

/* The aircraft of slot `who` is his from here on, in the middle of its flight. */
static void take(u32 who)
{
    const u32 e = slot(who);
    u8 was[SLOT_BYTES];
    memcpy(was, mem_ptr(e, SLOT_BYTES), SLOT_BYTES);
    memset(s_two.kept, 0, sizeof s_two.kept);
    memset(s_two.ints, 0, sizeof s_two.ints);
    memset(s_two.relations, 0, sizeof s_two.relations);
    s_two.ints[0] = 4096;
    s_two.looks = -1;
    u8 *at = s_two.kept;
    for (u32 i = 0; i < HIS; at += k_his[i++].bytes) if (!k_his[i].pointer) memcpy(at, mem_ptr(k_his[i].at, k_his[i].bytes), k_his[i].bytes);
    s_two.world = mem_r32(G_WORLD); s_two.who = who;
    seat_turn(1);
    player_state(e);
    memcpy(mem_ptr(e + 4, SLOT_BYTES - 4), was + 4, SLOT_BYTES - 4);
    const u32 p = mem_r32(G_PLAYER);
    mem_w32(p + 4, 1);
    mem_w32(p + 72, (u32)length3(mem_r32s(e + 56), mem_r32s(e + 60), mem_r32s(e + 64)));
    for (u32 k = 0; k < 6; k += 2) mem_w16(p + 64 + k, mem_r16(e + 24 + k));
    const u32 arms = mem_r32(K_ARMS);
    if (who != ahab()) mem_w32(arms + 20, (u32)AC3_MAX(mem_r16s(e + E_HP), 1));     /* (all he can take: what the wingman has) */
    mem_w32(arms + 24, ~0u);
    mem_w8(K_SIGHT + S_TARGET, 255); mem_w8(K_SIGHT + S_LOCKED, 255); mem_w8(K_SIGHT + S_SHOWN, 255);
    radar_center_reset();
    warning_reset();
    seat_turn(0);
}

static bool seat_ready(u32 raw)
{
    if (!raw || !mem_r8(raw + 12)) {
        if (s_two.who) s_two.reconnect = true;
        s_two.who = s_two.held = 0;
        g_pad_two[0] = g_pad_two[1] = 0;
        return false;
    }
    if (s_two.reconnect && mem_r16(raw + 14)) return false;
    s_two.reconnect = false;
    return true;
}

void seat_pad(void)
{
    if (!duo_on()) return;
    if (s_two.who && (!seat_taken() || g_ac3.phase_fn != 0x80033EF0u)) s_two.who = 0;      /* (the flight is over) */
    const u32 scene = mem_r32(G_SCENE), raw = pad_state(4);
    if (!seat_ready(raw)) return;
    const bool flight = g_ac3.phase_fn == 0x80033EF0u, paused = mem_r32(scene) & PAUSED;
    const u16 now = (u16)mem_r16(raw + 14), fresh = (u16)(now & ~s_two.held);
    s_two.held = now;
    if (!flight) return;
    if ((fresh & PS1_START) && (now & PS1_SELECT)) { if (!paused) { s_two.given = seat_taken(); if (s_two.given) s_two.who = 0; } }
    else if (fresh & PS1_START) mem_w32(scene + PRESSED, mem_r32(scene + PRESSED) | MAPPED_START);
    if (!paused && !seat_taken() && !s_two.given) {
        const u32 who = seat_slot();
        if (who && (who != ahab() || mem_r32s(slot(who) + 56) || mem_r32s(slot(who) + 64))) take(who);
    }
    if (!seat_taken()) return;
    const bool modern = g_setting[SET_CONTROLS] && mem_r8(raw + 12) == 0x73;
    if (!paused && modern && g_setting[SET_SPECIAL_WEAPONS] && (fresh & PS1_SELECT) && !(now & PS1_START)) {
        s_two.special = !s_two.special; s_two.shown = 45;
        sound_play(s_two.special ? 62 : 54);
    }
    seat_turn(1);
    g_pad_port = 1;
    input_map(raw, scene + PAD_MAPPED, scene + PAD_CONFIG);
    g_pad_port = 0;
    seat_turn(0);
    u32 left;
    if (!flares_his()) return;
    seat_flares(&left);
    s_two.burnt = 90;
    if (left) { s_two.flares = (u8)(left - 1); flares_throw(s_two.who); }
    else sound_play(54);
}

/* ---- his tick ---- */

void seat_before_ai(void)
{
    if (!duo_on()) return;
    ahab_tick();
    if (!seat_taken()) return;
    if (!flies(s_two.who)) { s_two.who = 0; return; }
    memcpy(s_two.motion, mem_ptr(slot(s_two.who) + E_PLACE, E_MOTION), E_MOTION);
}

/* His tick, as sim_step1 is the first player's. */
void seat_after_ai(void)
{
    if (!seat_taken()) return;
    const u32 e = slot(s_two.who), flags = mem_r32(e + E_FLAGS), solid = mem_r32(e) & SOLID;
    memcpy(mem_ptr(e + E_PLACE, E_MOTION), s_two.motion, E_MOTION);
    seat_turn(1);
    mem_w32(e + E_FLAGS, (flags & HITS) | FLIES);
    mem_w32(e, mem_r32(e) & ~solid);    /* (he does not run into himself) */
    player_flies(e);
    player_motion(e, 0x56);
    const u32 hp = mem_r16(e + E_HP);
    player_damage(e, mem_r32(mem_r32(K_ARMS)));
    const bool hurt = mem_r16(e + E_HP) != hp;
    /* the special weapon leaves as a wingman's does (dogfight.c), at what his seeker has */
    const u32 pressed = mem_r32(G_SCENE) + PRESSED, target = mem_r32(mem_r32(K_ARMS) + 24);
    const bool wants = s_two.special && (mem_r32(pressed) & MAPPED_FIRE);
    if (s_two.special) mem_w32(pressed, mem_r32(pressed) & ~(u32)MAPPED_FIRE);
    player_arms(8);
    const bool fired = mem_r32(mem_r32(G_PLAYER) + 16) & 0x2000u;
    mem_w32(e, mem_r32(e) | solid);
    seat_turn(0);
    mem_w32(e + E_FLAGS, flags & MISSED);       /* (the AI's own moves: none, or ai_move turns his speed to its own; the hits have been counted) */
    if (s_two.store == 255) s_two.store = (u8)AC3_MIN(wing_weapon_store(seat_weapon()), 200u);
    if (wants) {
        const u32 at = target == s_two.who ? 0 : target;
        if (target < 64 && s_two.store) { --s_two.store; s_two.shown = 45; special_launch(s_two.who, at, seat_weapon()); }
        else sound_play(54);
    }
    if (s_two.shown) --s_two.shown;
    if (s_two.burnt) --s_two.burnt;
    g_pad_two[0] = fired;
    g_pad_two[1] = hurt ? 255 : g_pad_two[1] > 24 ? (u8)(g_pad_two[1] - 24) : 0;
}

/* a missile has him for its target, and is near */
static bool missile_after(u32 who)
{
    const u32 w = mem_r32(G_WEAPONS), at = slot(0) + E_PLACE;       /* (his turn) */
    for (u32 live = mem_r32(w + 5448); live; live &= live - 1) {
        const u32 m = w + 200 + 164 * ac3_low_bit(live);
        if ((mem_r32(m + 112) & 63u) == who && mem_r32s(m + 112) != -1 && vec_distance(m + 28, at) < 0x2000) return true;
    }
    return false;
}

const char *seat_name(u32 i)
{
    if (!duo_on()) return NULL;
    if (seat_has(i)) return duo_name(!g_seat);
    return i && i == ahab() ? duo_name(1) : NULL;
}
const char *nemo_sign(void)
{
    static char s_text[12];
    const Plane *const p = plane_flown();
    if (!p) return NULL;
    u32 n = 0;
    for (const char *c = p->model; *c && *c != ' ' && n < sizeof s_text - 1; ++c) if (*c != '-') s_text[n++] = *c;
    s_text[n] = 0;
    return s_text;
}

/* what he has on the button besides missiles, by the wingmen's list; its name and how many, for the HUD */
u32 seat_who(void) { return s_two.who; }
u32 seat_flares(u32 *left) { *left = s_two.flares == 255 ? flares_carried((s32)ahab_type()) : s_two.flares; return s_two.burnt; }
u32 seat_weapon(void) { return wing_weapon(7, (s32)ahab_type()); }
const char *seat_special(u32 *left, bool *bright)
{
    if (!g_seat || (!s_two.special && !s_two.shown)) return NULL;
    *left = s_two.store == 255 ? wing_weapon_store(seat_weapon()) : s_two.store; *bright = s_two.shown & 4u;
    return s_two.special ? wing_weapon_word(seat_weapon()) : "MISSILE";
}

/* Where everything is from him, and which target he has: before the same is
 * worked out for the first player (step5.c), who has the last word on what the
 * two share, the mark of the aircraft that are near. */
void seat_relations(void)
{
    if (!seat_taken()) return;
    seat_turn(1);
    relations_to_player();
    relations_follow_links();
    relations_timers();
    s_two.near[0] = s_two.near[1] = 0;
    for (u32 i = 2; i < 64; ++i) if (i != s_two.who && (mem_r32(slot(i)) & NEAR)) s_two.near[i >> 5] |= 1u << (i & 31);
    target_update();
    const u32 arms = mem_r32(K_ARMS);
    mem_w32(G_NEAR_ANGLE, mem_r32(arms + 8));
    mem_w32(G_NEAR_DIST, mem_r32(arms + (target_is_lockable() ? 16 : 12)));
    mem_w32(arms + 24, (u32)locked_by());
    s_two.looks = target_shown();
    mem_w32(K_WARNED, missile_after(s_two.who) ? 2 : 0);
    seat_turn(0);
}
void seat_relations_done(void)
{
    if (!seat_taken()) return;
    for (u32 i = 2; i < 64; ++i) if (s_two.near[i >> 5] >> (i & 31) & 1u) mem_w32(slot(i), mem_r32(slot(i)) | NEAR);
}
