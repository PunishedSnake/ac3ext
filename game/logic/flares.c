/*
 * logic/flares.c - flares for the player's aircraft (L3 + R3, FLARES), and for
 * the enemy's that carry some (dogfight.c).
 *
 * As Ace Combat 7 and 8 have them: both sticks pressed together let a salvo
 * go, three pairs in a third of a second, and a missile on its way to the
 * aircraft goes after them. An aircraft carries few, the older ones more than
 * the newest (k_carried). They burn for three seconds and draw for two: a
 * missile further off than REACH at the time sees the aircraft again when it
 * comes, so they are for the last moment, not for the warning.
 *
 * A fooled missile gives its target up exactly as one does at its end
 * (weapons_expire: the lock's count, and the target's bit when it was the
 * last), which is what the warning and the enemy's next shot go by. It
 * steers for the flare then (wpn_homing asks flares_lead), and flies on
 * straight when that is out.
 *
 * The enemy's work the same way on the player's side's missiles. Each flare
 * draws what is after the aircraft it came from, nothing else.
 *
 * Where the enemy's pilots are aggressive (ENEMIES, from NORMAL up) clouds are
 * cover, as in Ace Combat 7 (docs/PLATFORM.md has the sources): a missile inside
 * of one turns 30% slower, until it is out again. What it is after has to do the
 * rest: a missile in a cloud that has its target more than 75 degrees off its
 * nose has lost it. That goes for everything that steers, both sides' missiles
 * and special weapons, at the ground too; bombs, rockets and the homing laser
 * fly straight once they are off.
 *
 * What is seen is the round glow of the game's explosions (page 17h) in their
 * fire palette, small, and a thin trail behind it as its missiles have one.
 * The flares have a pool of their own, so a fight's smoke is not cut short,
 * and their own random numbers: the game's go on as without them. For the
 * replay each is a moving puff of kind PUFF_FLARE (record_motion).
 */
#include "logic/world_sprite.h"
#include "logic/seat.h"
#include "logic/settings.h"
#include "logic/hud_draw.h"
#include "logic/flares.h"
#include "logic/dogfight.h"

enum { LIVE = 24, WEAPONS = 32, NONE = 255 };
#define CONE 0.2588f                    /* cosine of 75 degrees: how far to the side a missile sees */
enum { BURN = 90, DRAWS = 60, TRAIL = 20, STEP = 2, SHOWN = 60, CHORD = 4 };    /* (a trail's points: one each STEP ticks) */
#define REACH 7000.0f                   /* units, 0.2 m each: about 1,400 m */

typedef struct { s32 was[3], at[3], trail[TRAIL][3]; float v[3]; u8 age, seed, points, from; bool live; } Flare;
static Flare s_flare[LIVE];
static u8 s_after[WEAPONS];             /* the flare each weapon goes after, + 1; NONE: none any more; 0: not fooled */
static u8 s_blind[WEAPONS];             /* it is in a cloud */
static u8 s_left, s_salvo, s_next;
static u8 s_more[32];                   /* ticks to an enemy's second pair */
static u32 s_random = 1, s_shown;
static bool s_ask[2];

/* by the game's number (k_aircraft) */
static const u8 k_carried[37] = {
    4,  4, 5, 5,  5, 4, 3,  3, 3, 4,  4, 5, 4,  5, 4, 4,  4, 3,         /* F/A-18I .. SU-43 */
    4, 4, 3,  3, 3, 2,  2, 2,                                           /* R-101 .. XR-900 */
    2, 2, 3,  3, 3,  5, 3, 4,  3, 3, 2                                  /* X-49 .. R-311 C */
};

static u32 rnd(void) { s_random = s_random * 1664525u + 1013904223u; return s_random >> 16; }
static float spread(void) { return (float)(s32)(rnd() & 255u) / 128.0f - 1.0f; }

static bool carried(void)
{
    const s32 mission = mem_r16s(mem_r32(G_SCENE) + SC_MISSION);
    return g_setting[SET_FLARES] && mission != 42 && mission != 56;     /* (in space nothing burns) */
}

void flares_reset(void)
{
    memset(s_flare, 0, sizeof s_flare);
    memset(s_after, 0, sizeof s_after);
    memset(s_blind, 0, sizeof s_blind);
    memset(s_more, 0, sizeof s_more);
    s_salvo = s_next = 0;
    s_shown = 0;
    s_ask[0] = s_ask[1] = false;
}

u8 flares_carried(s32 type) { return type >= 0 && type < (s32)AC3_COUNT(k_carried) ? (u8)(k_carried[type] + 1) : 4; }
/* A flight begins: what the aircraft carries. */
void flares_fit(void)
{
    flares_reset();
    const s32 type = mem_r16s(slot(0) + 72);
    s_left = flares_carried(type);
}

/* ---- the pad ---- */

/* Both sticks at once are the flares and neither stick's own button. So one
 * alone waits CHORD reads for the other, a tenth of a second, and counts when
 * the other did not come or it is let go. Once a read of the pad. */
u32 flares_buttons(u32 buttons)
{
    enum { L3 = 2, R3 = 4, BOTH = L3 | R3 };
    static struct { u8 wait, tap; bool both, through; } s_pad[2];       /* (a second player has a pad of his own) */
    const u32 me = g_seat != 0, held = buttons & BOTH;
    if (!carried() || (mem_r32(mem_r32(G_SCENE)) & 0x20000000u)) {
        s_pad[me].wait = s_pad[me].tap = 0;
        s_pad[me].both = s_pad[me].through = false;
        return buttons;
    }
    buttons &= ~(u32)BOTH;
    if (held == BOTH && !s_pad[me].through) {
        if (!s_pad[me].both) s_ask[me] = true;
        s_pad[me].both = true;
        s_pad[me].wait = 0;
        return buttons;
    }
    if (!held) {
        const u32 tap = s_pad[me].wait ? s_pad[me].tap : 0;             /* (let go before the wait was over: a tap) */
        s_pad[me].both = s_pad[me].through = false;
        s_pad[me].wait = 0;
        return buttons | tap;
    }
    if (s_pad[me].both) return buttons;                         /* (the second thumb leaves later) */
    s_pad[me].tap = (u8)held;
    if (!s_pad[me].through && ++s_pad[me].wait < CHORD) return buttons;
    s_pad[me].through = true;
    s_pad[me].wait = 0;
    return buttons | held;
}

/* the second player's, once (seat.c) */
bool flares_his(void) { const bool asked = s_ask[1]; s_ask[1] = false; return asked; }

/* ---- the flight ---- */

static void put(u32 from, const s32 at[3], const float v[3])
{
    Flare *const f = &s_flare[s_next++ % LIVE];
    f->from = (u8)from;
    for (u32 k = 0; k < 3; ++k) { f->was[k] = f->at[k] = at[k]; f->v[k] = v[k]; }
    f->age = f->points = 0; f->seed = (u8)rnd(); f->live = true;
}

/* one from the replay's record; velocity in units a tick, 20.12 */
void flares_put(u32 pos, u32 vel)
{
    const s32 at[3] = { mem_r32s(pos), mem_r32s(pos + 4), mem_r32s(pos + 8) };
    const float v[3] = { mem_r32s(vel) / 4096.0f, mem_r32s(vel + 4) / 4096.0f, mem_r32s(vel + 8) / 4096.0f };
    put(0, at, v);
}

/* a pair, to the left and to the right behind the engines, and down */
static void eject(u32 i)
{
    GUEST_FRAME(f, 0x60);
    const u32 e = slot(i), m = FRAME_AT(f, 0x10), pos = FRAME_AT(f, 0x30), vel = FRAME_AT(f, 0x40);
    rot_matrix_yxz(e + 24, m);
    float r[3][3];
    for (u32 k = 0; k < 9; ++k) r[k / 3][k % 3] = (float)mem_r16s(m + 2 * k) / 4096.0f;
    for (s32 side = -1; side <= 1; side += 2) {
        const float out = (float)side * (3.4f + 0.6f * spread()), down = 1.5f + 0.7f * spread(), slow = 0.955f + 0.015f * spread();
        for (u32 k = 0; k < 3; ++k) {
            const float place = r[k][0] * (float)side * 5.0f + r[k][1] * 3.0f - r[k][2] * 22.0f;
            const s32 speed = mem_r32s(e + 56 + 4 * k);
            mem_w32(pos + 4 * k, mem_r32(e + 8 + 4 * k) + (u32)(s32)(place * 4096.0f));
            /* (whole units: as the record keeps them) */
            mem_w32(vel + 4 * k, (u32)((s32)((float)speed * slow + (r[k][0] * out + r[k][1] * down) * 4096.0f) >> 12) << 12);
        }
        mem_w8(record_motion(4, 6, pos, vel) + 2, PUFF_FLARE);
        flares_put(pos, vel);
        s_flare[(u8)(s_next - 1) % LIVE].from = (u8)i;
    }
}
/* an enemy's: two pairs */
u32 g_flares_thrown;                    /* (for tools/tests/fight_bench.py) */
void flares_throw(u32 i)
{
    if (!g_setting[SET_FLARES]) return;
    ++g_flares_thrown;
    eject(i);
    sound_at(25, slot(i) + 8, 0);
    s_more[i % 32] = 6;
}

/* Every tick of a flight and of a replay: they fall and burn. */
void flares_tick(void)
{
    if (s_ask[0]) {
        s_ask[0] = false;
        if (carried() && !(mem_r32(mem_r32(G_PLAYER)) & 0x7000u) && mem_r16s(slot(0) + 78) > 0 && !s_salvo) {
            s_shown = SHOWN;
            if (s_left) { --s_left; s_salvo = 11; }
            else sound_play(54);
        }
    }
    if (s_salvo) {
        if (s_salvo % 4 == 3) {
            eject(0);
            sound_play(25);
        }
        --s_salvo;
    }
    for (u32 i = 2; i < 32; ++i)
        if (s_more[i] && !--s_more[i] && (mem_r32(slot(i)) & 0x4000u)) eject(i);
    for (u32 i = 0; i < LIVE; ++i) {
        Flare *const f = &s_flare[i];
        if (!f->live) continue;
        if (++f->age >= BURN + TRAIL * STEP) { f->live = false; continue; }      /* (out, and its trail gone) */
        if (f->age % STEP == 0) {
            memmove(f->trail[1], f->trail[0], sizeof f->trail - sizeof f->trail[0]);
            memcpy(f->trail[0], f->at, sizeof f->at);
            f->points = (u8)AC3_MIN(f->points + 1u, TRAIL);
        }
        for (u32 k = 0; k < 3; ++k) {
            f->was[k] = f->at[k];
            if (f->age >= BURN) continue;
            f->at[k] = (s32)((u32)f->at[k] + (u32)(s32)(f->v[k] * 4096.0f));
            f->v[k] *= f->age < 12 ? 0.985f : 0.955f;                   /* (thrown, then stopped by the air) */
        }
        f->v[1] += 0.10f;                                               /* (y down; it falls 2 units a tick in the end) */
    }
}

/* ---- the missiles ---- */

static u32 weapon_at(u32 i) { return mem_r32(G_WEAPONS) + 200 + 164 * i; }
static u32 weapon_number(u32 w) { return (w - mem_r32(G_WEAPONS) - 200) / 164; }

/* a weapon's place is taken by a new one (weapon_alloc) */
void flares_launched(u32 w) { s_after[weapon_number(w) % WEAPONS] = s_blind[weapon_number(w) % WEAPONS] = 0; }

static float distance(const s32 at[3], u32 pos)
{
    float d = 0;
    for (u32 k = 0; k < 3; ++k) { const float x = (float)((at[k] >> 12) - (mem_r32s(pos + 4 * k) >> 12)); d += x * x; }
    return sqrtf(d);
}

/* the newest of an aircraft's that still draws, or -1 */
static s32 lure_of(u32 i)
{
    s32 lure = -1;
    for (u32 k = 0; k < LIVE; ++k)
        if (s_flare[k].live && s_flare[k].from == i && s_flare[k].age < DRAWS && (lure < 0 || s_flare[k].age < s_flare[lure].age)) lure = (s32)k;
    return lure;
}
/* no weapon is after him any more: they fly straight on */
void weapons_forget(u32 who)
{
    const u32 base = mem_r32(G_WEAPONS), mask = mem_r32(base + 5448);
    for (u32 i = 0; i < WEAPONS; ++i) {
        const u32 w = weapon_at(i), target = mem_r32(w + 112);
        if (!(mask >> i & 1u) || target == 0xFFFFFFFFu || (target & 63u) != who || mem_r8(w + 4) == 2) continue;
        s_after[i] = NONE;
        mem_w32(w + 112, 0xFFFFFFFFu);
        mem_w8(base + 136 + who, 0);
        const u32 bits = base + (who & 32u ? 4 : 0);
        mem_w32(bits, mem_r32(bits) & ~(1u << (who & 31u)));
    }
}

/* A weapon gives up the aircraft it is after. */
static void give_up(u32 w, u32 at)
{
    const u32 base = mem_r32(G_WEAPONS), count = base + 136 + at, bits = base + (at & 32u ? 4 : 0), n = (mem_r8(count) - 1u) & 0xFFu;
    mem_w32(w + 112, 0xFFFFFFFFu);
    mem_w8(count, n);
    if (n) return;
    mem_w32(bits, mem_r32(bits) & ~(1u << (at & 31u)));
    if (at) {                                                           /* (a miss, as at the end of its flight: weapons_expire) */
        const u32 e = slot(at), hits = mem_r32(e + 84);
        if (!(hits & 0x7FC0u)) { mem_w32(e + 84, hits | 0x8000u); mem_w32(e + 80, mem_r32(w + 108)); }
    }
}

/* (its target is further to the side than it sees) */
static bool out_of_sight(u32 w, u32 at)
{
    float dot = 0, far = 0, fast = 0;
    for (u32 k = 0; k < 3; ++k) {
        const float way = (float)((mem_r32s(slot(at) + 8 + 4 * k) >> 12) - (mem_r32s(w + 28 + 4 * k) >> 12)), v = (float)mem_r32s(w + 56 + 4 * k) / 4096.0f;
        dot += way * v; far += way * way; fast += v * v;
    }
    return dot < CONE * sqrtf(far) * sqrtf(fast);
}

/* Before the weapons act (weapons_update): who goes after a flare from now on,
 * who is in a cloud, and who has lost his target there. */
u32 g_clouds_lost;                      /* (missiles that have; for the log and the tests) */
void flares_decoy(void)
{
    const u32 base = mem_r32(G_WEAPONS), mask = mem_r32(base + 5448);
    const bool clouds = mask && enemies_fight();
    for (u32 i = 0; i < WEAPONS; ++i) {
        if (!(mask >> i & 1u)) { s_after[i] = s_blind[i] = 0; continue; }
        const u32 w = weapon_at(i), target = mem_r32(w + 112), at = target & 0x3Fu;
        if (s_after[i] && s_after[i] != NONE) {
            const Flare *const f = &s_flare[s_after[i] - 1];
            if (!f->live || f->age >= BURN || distance(f->at, w + 28) < 90.0f) s_after[i] = NONE;                 /* (out, or past it) */
            continue;
        }
        if (s_after[i] || target == 0xFFFFFFFFu || mem_r8(w + 4) == 2) continue;       /* (2: it has hit) */
        const bool steers = mem_r8(w + 5) < 2;                          /* (the others: bombs, rockets, the homing laser) */
        s_blind[i] = clouds && steers && cloud_cover(w + 28);
        if (s_blind[i] && out_of_sight(w, at)) { s_after[i] = NONE; give_up(w, at); ++g_clouds_lost; continue; }
        if (at >= 32 || (at && !steers)) continue;                      /* (an enemy's fool missiles alone) */
        const s32 lure = lure_of(at);
        if (lure < 0 || distance(s_flare[lure].at, w + 28) > REACH) continue;
        s_after[i] = (u8)(lure + 1);
        give_up(w, at);
    }
}

/* How far a weapon may turn in a tick, of what it can (wpn_homing). */
s32 cloud_turn(u32 w, s32 most)
{
    const u32 i = weapon_number(w);
    return i < WEAPONS && s_blind[i] ? most * 7 / 10 : most;
}

/* Where a fooled missile steers; false: it is none (wpn_homing). */
bool flares_lead(u32 w, u32 lead)
{
    const u32 i = weapon_number(w);
    if (i >= WEAPONS || !s_after[i]) return false;
    for (u32 k = 0; k < 3; ++k)
        mem_w32(lead + 4 * k, s_after[i] == NONE ? mem_r32(w + 28 + 4 * k) + 8u * mem_r32(w + 56 + 4 * k)
                                                 : (u32)s_flare[s_after[i] - 1].at[k]);
    return true;
}

/* ---- the picture ---- */

/* A point of a trail: its place on the screen, half as wide as the smoke is
 * there (sixteenths), its colour. */
typedef struct { float x, y, wide; u32 z, rgb; bool ok; } Wisp;
static Wisp wisp(const ViewProj *p, const float at[3], u32 age)
{
    float view[3];
    ViewPoint c;
    Wisp w = { .ok = false };
    view_at(p, at[0] * NEAR, at[1] * NEAR, at[2] * NEAR, view);
    if (!view_screen(p, view, &c) || AC3_ABS(c.x) > 300 * 16 || AC3_ABS(c.y) > 240 * 16) return w;
    const float wide = 0.7f + 0.11f * (float)age;                       /* (it spreads) */
    w.ok = true;
    w.x = c.x; w.y = c.y; w.z = (u32)c.z;
    w.wide = AC3_MAX(wide * NEAR * 16.0f * p->h / view[2], 10.0f);
    w.rgb = dr_grey(age < TRAIL * STEP ? 42u * (TRAIL * STEP - age) / (TRAIL * STEP) : 0);
    return w;
}
static Corner side_of_wisp(const Wisp *w, float nx, float ny)
{
    const s32 x = (s32)(w->x + nx * w->wide), y = (s32)(w->y + ny * w->wide);
    return (Corner){ dr_pt((u32)(x >> 4), (u32)(y >> 4)), (u16)w->z, (u8)((x & 15) | (y & 15) << 4), NEAR_BITS };
}
static void stretch(const Wisp *a, const Wisp *b)
{
    if (!a->ok || !b->ok) return;
    const float dx = b->x - a->x, dy = b->y - a->y, len = sqrtf(dx * dx + dy * dy);
    if (len < 1.0f) return;
    const float nx = -dy / len, ny = dx / len;
    for (s32 side = -1; side <= 1; side += 2) {                         /* bright in the middle, nothing at its edges */
        GsPoly *const q = dr_poly(0x3A000000u | a->rgb);
        dr_rgb4(q, 0, b->rgb, 0);
        dr_at4(q, NOTE_FRACTIONS | NOTE_DEPTHS, side_of_wisp(a, 0, 0), side_of_wisp(a, nx * (float)side, ny * (float)side),
               side_of_wisp(b, 0, 0), side_of_wisp(b, nx * (float)side, ny * (float)side));
    }
}

/* In effects_draw's work: the eye at scratch + 8, the view set. */
void flares_draw(void)
{
    ViewProj p;
    bool ready = false;
    const float part = smooth_share();
    bool relative(const s32 was[3], const s32 now[3], float out[3]) {
        float far = 0;
        for (u32 k = 0; k < 3; ++k) {
            const s32 at = now[k] - (s32)((float)(now[k] - was[k]) * (1.0f - part));
            out[k] = (float)(s32)((u32)at - mem_r32(G_SCRATCH + 8 + 4 * k)) / 4096.0f;
            far = AC3_MAX(far, AC3_ABS(out[k]));
        }
        return far < 4000.0f;                           /* (800 m: a spark there) */
    }
    for (u32 i = 0; i < LIVE; ++i) {
        const Flare *const f = &s_flare[i];
        float at[3];
        if (!f->live || !relative(f->was, f->at, at)) continue;
        if (!ready) { view_proj(&p); p.t[0] = p.t[1] = p.t[2] = 0; ready = true; }
        const u32 run = gr_pos();
        dr_state(0xE1000220u);
        Wisp last = f->age < BURN ? wisp(&p, at, 0) : (Wisp){ .ok = false };
        for (u32 k = 0; k < f->points; ++k) {
            float there[3];
            const u32 age = k * STEP + f->age % STEP;
            const Wisp next = relative(f->trail[k], f->trail[k], there) ? wisp(&p, there, age + 1) : (Wisp){ .ok = false };
            stretch(&last, &next);
            last = next;
        }
        const float ahead = p.r[2][0] * at[0] + p.r[2][1] * at[1] + p.r[2][2] * at[2];
        const u32 entry = (u32)AC3_CLAMP((s32)ahead >> 3, 12, 4094) - 12;
        mem_w32(G_SCRATCH + 4, dr_link(mem_r32(G_SCRATCH) + 4 * entry, run, mem_r32(G_SCRATCH + 4)));
        if (f->age >= BURN) continue;
        const u32 left = BURN - f->age, strong = left < 20 ? left * 160u / 20u : 160u;
        const float flicker = 1.0f + 0.12f * (float)((s32)((f->age * 97u + f->seed) % 7u) - 3) / 3.0f, grown = f->age < 4 ? 0.4f + 0.15f * (float)f->age : 1.0f;
        /* the round glow: wide and faint, and the burning point itself */
        world_sprite(&p, at, 20.0f * flicker * grown, 0, dr_grey(strong / 5), PUFF_FIRE, 32, 32, 32);
        world_sprite(&p, at, 6.5f * flicker * grown, 0, dr_grey(strong * 3 / 4), PUFF_FIRE, 32, 32, 32);
        world_sprite(&p, at, 3.0f * flicker * grown, f->seed * 16u + f->age * 200u, dr_grey(strong), PUFF_GREY, 32, 32, 32);
    }
}

/* The count, over the weapon's name (special_draw: its lines): for two seconds after a
 * salvo, blinking when there are none, and while something is on its way here. */
void flares_count_draw(u32 lines)
{
    if (!carried()) return;
    u32 left = s_left, shown = s_shown;
    if (g_seat) shown = seat_flares(&left);             /* (the second player's) */
    else if (s_shown && !g_smooth_half && !(mem_r32(mem_r32(G_SCENE)) & 0x20000000u)) --s_shown;
    if (!shown && !mem_r8(mem_r32(G_WEAPONS) + 136 + (g_seat ? seat_who() : 0))) return;
    if (!left && (mem_r32(mem_r32(G_WORLD) + 12) & 4u)) return;
    char text[16];
    snprintf(text, sizeof text, "FLARE %u", (unsigned)left);
    const u32 rgb = hud_rgb_at(HUD_COLOR) & 0xFFFFFFu, world = mem_r32(G_WORLD);
    mem_w32(world + 20, text_chars(mem_r32(world + 16), mem_r32(world + 20), 316 - 8 * (u32)strlen(text), 153 - 9 * lines, rgb, text));
}
