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
 * The second player has a wingman's aircraft. START on the second pad takes it
 * over in flight and gives it back. The AI goes on thinking for it, so that the
 * mission's scripts and the other aircraft find what they expect, but what it
 * decides does not move it (seat_before_ai, seat_after_ai).
 *
 * What he fires is his aircraft's, as when the AI fires it: slot numbers inside
 * the game's records are the ones they are when it is nobody's turn, but for an
 * aircraft's own and the camera's, which seat_turn exchanges.
 *
 * Still the first player's alone: the special weapon of the loadout, TLS, flares,
 * the missile camera, warnings, voices, the motors in the pad.
 */
#include "logic/seat.h"
#include "logic/settings.h"

#define K_ARMS  0x800BD098u
#define K_SIGHT 0x800C6D68u
enum {
    SIGHT = 24, S_TARGET = 6, S_LOCKED = 10, S_SHOWN = 11,             /* (slot numbers; 255: none) */
    SLOT_BYTES = 88, E_PLACE = 8, E_MOTION = 60,        /* an aircraft's record: from its place to its speed */
    E_FLAGS = 84, E_HP = 78, E_TYPE = 72,
    FLIES = 0x80000000, HITS = 0x7FFF, SOLID = 0x400, NEAR = 0x2000,
    PAD_MAPPED = 288, PAD_BYTES = 60, PAD_CONFIG = 348, PS1_START = 0x0008,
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
    { 0, 0x800C79C8u, 512 }, { 0, 0x800BD070u, 4 },     /* where his gun has pointed: the ring of the gunsight */
    { 0, G_NEAR_ANGLE, 4 }, { 0, G_NEAR_DIST, 4 },      /* how far his weapon reaches */
};
enum { HIS = sizeof k_his / sizeof k_his[0], HIS_BYTES = 8 + 16 + 16 + 112 + 60 + 56 + PAD_BYTES + SIGHT + 8 + 4 + 512 + 4 + 8 };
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
    s32 shown;                          /* the target he looks at while the button is held */
    u8 motion[E_MOTION] __attribute__((aligned(4)));
    bool start;
} s_two;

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
}
u32 seat_shooter(u32 e) { return g_seat ? (mem_r32(e) & ~63u) | s_two.who : mem_r32(e); }
s32 seat_shown(void) { return s_two.shown; }

static bool flies(u32 i) { return (mem_r32(slot(i)) & 0x14040u) == 0x14040u && mem_r16s(slot(i) + E_HP) > 0; }
u32 seat_slot(void)
{
    if (seat_taken()) return s_two.who;
    for (u32 i = 2; i < 32; ++i) if (flies(i)) return i;
    return 0;
}
bool seat_taken(void) { return s_two.who && s_two.world == mem_r32(G_WORLD); }

void seat_reset(void) { seat_turn(0); s_two.who = 0; }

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
    s_two.shown = -1;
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
    mem_w32(arms + 20, (u32)AC3_MAX(mem_r16s(e + E_HP), 1));    /* (all he can take: what the wingman has) */
    mem_w32(arms + 24, ~0u);
    mem_w8(K_SIGHT + S_TARGET, 255); mem_w8(K_SIGHT + S_LOCKED, 255); mem_w8(K_SIGHT + S_SHOWN, 255);
    radar_center_reset();
    seat_turn(0);
}

void seat_pad(void)
{
    if (!g_setting[SET_SPLIT_SCREEN]) return;
    if (s_two.who && (!seat_taken() || g_ac3.phase_fn != 0x80033EF0u)) s_two.who = 0;      /* (the flight is over) */
    const u32 scene = mem_r32(G_SCENE), raw = pad_state(4);
    if (!raw) return;
    const bool start = mem_r8(raw + 12) && (mem_r16(raw + 14) & PS1_START), pressed = start && !s_two.start;
    s_two.start = start;
    if (pressed && g_ac3.phase_fn == 0x80033EF0u && !(mem_r32(scene) & 0x20000000u)) {
        const u32 who = seat_taken() ? 0 : seat_slot();
        if (who) take(who); else s_two.who = 0;
    }
    if (!seat_taken()) return;
    seat_turn(1);
    g_pad_port = 1;
    input_map(raw, scene + PAD_MAPPED, scene + PAD_CONFIG);
    g_pad_port = 0;
    seat_turn(0);
}

void seat_before_ai(void)
{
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
    player_arms(8);
    mem_w32(e, mem_r32(e) | solid);
    seat_turn(0);
    mem_w32(e + E_FLAGS, flags & 0x7FFFFF);     /* (the AI's own moves: none) */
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
    s_two.shown = target_shown();
    seat_turn(0);
}
void seat_relations_done(void)
{
    if (!seat_taken()) return;
    for (u32 i = 2; i < 64; ++i) if (s_two.near[i >> 5] >> (i & 31) & 1u) mem_w32(slot(i), mem_r32(slot(i)) | NEAR);
}
