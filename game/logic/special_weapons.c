/*
 * logic/special_weapons.c - the special weapon as the later games have it
 * (Modern controls, SPECIAL WEAPONS).
 *
 * The hangar's second choice is one weapon for whatever is not a gun's work.
 * The game has two entries for it, one against aircraft (scene + 938) and one
 * against ground targets (+ 939), and picks by the target: with bombs aboard
 * it fires missiles at aircraft, and with most other choices the common
 * missile (1) is not there at all.
 *
 * Here an aircraft has both, as in every game since Ace Combat 04: the common
 * missile, and the special weapon if the hangar's choice was another one.
 * SELECT changes between them at any time, whatever the target is; the
 * mission begins with missiles. Each has its own launchers (player + 88 and
 * + 100, twelve timers each, as the game has them for its two entries), so one
 * can be fired while the other is being reloaded. They share the count on the
 * MSSL gauge, the aircraft's one store. With the common missile chosen in the
 * hangar there is nothing to change to, and SELECT does nothing.
 *
 * Two missions are about their weapon: Bug Hunt (the anti-nanobite bomb) and
 * Zero Gravity (the beam the R-352 has in space). The campaign's hangar has no
 * other there. Whoever comes another way, from the simulator with what was
 * aboard last, gets it too (special_fit), and it is the only one: no
 * missiles, and nothing for SELECT to change.
 */
#include "logic/port.h"
#include "logic/seat.h"
#include "logic/settings.h"
#include "logic/hud_draw.h"
#include "logic/tls.h"

enum { MISSILE = 1, KINDS = 13 };
static bool s_on, s_button;
static u32 s_shown;                     /* ticks the name stays bright after a change */

static u32 kind(void)
{
    const u32 scene = mem_r32(G_SCENE), ground = mem_r8(scene + 939), air = mem_r8(scene + 938);
    return ground != MISSILE ? ground : air;
}

/* one is aboard, and shown */
static bool fitted(void)
{
    const u32 k = kind();
    return g_setting[SET_CONTROLS] && g_setting[SET_SPECIAL_WEAPONS] && k > MISSILE && k < KINDS;
}
/* the mission's one weapon, or 0 */
static u32 only(void)
{
    if (g_free_flight.active) return 0;
    switch (mem_r16s(mem_r32(G_SCENE) + SC_MISSION)) {
    case 13: return 6;                  /* Bug Hunt */
    case 42: case 56: return 10;        /* Zero Gravity, and its second half */
    default: return 0;
    }
}
/* the mission is being set up (mission_init.c), its count not yet taken */
void special_fit(void)
{
    const u32 k = only(), scene = mem_r32(G_SCENE);
    if (k) { mem_w8(scene + 938, k); mem_w8(scene + 939, k); }
}
/* there is something to change to */
bool special_aboard(void) { return !g_seat && fitted() && !only(); }
bool special_chosen(void) { return s_on && special_aboard(); }

/* the weapon the fire button has, 1..12; ground: for a target that is no aircraft */
u32 special_weapon(bool ground)
{
    if (g_seat) return only() ? only() : MISSILE;       /* (his other weapon leaves as a wingman's does: seat.c) */
    if (tls_aboard() && !tls_charges()) return MISSILE;             /* (spent: what every aircraft has) */
    if (special_aboard()) return s_on ? kind() : MISSILE;
    return mem_r8(mem_r32(G_SCENE) + (ground ? 939 : 938));
}

void special_reset(void)
{
    s_on = false;
    s_shown = 0;
}

/* What he would fire at an aircraft needs a lock: all but the bombs and the rocket. */
bool special_locks(void)
{
    const u32 k = special_weapon(false);
    return k != 5 && k != 6 && k != 9;
}

/* SELECT, from the pad (main_loop.c): once a press */
void special_button(bool down)
{
    if (g_seat) return;                 /* (the second player's: seat.c) */
    if (down && !s_button && !(mem_r32(mem_r32(G_SCENE)) & 0x20000000u)) {
        s_on = !s_on;
        s_shown = 45;
        sound_play(s_on ? 62 : 54);
    }
    s_button = down;
}

/* the second player's: the name and how many, in one line */
static u32 his_draw(void)
{
    enum { RIGHT = 316, LINE = 153 };
    u32 left;
    bool bright;
    const char *const name = seat_special(&left, &bright);
    if (!name) return 0;
    char line[24];
    snprintf(line, sizeof line, strcmp(name, "MISSILE") ? "%s %u" : "%s", name, (unsigned)left);
    const u32 rgb = hud_rgb_at(HUD_COLOR), world = mem_r32(G_WORLD);
    u32 step(char c) { return c == '.' ? 4 : 8; }
    u32 x = RIGHT;
    for (u32 n = 0; line[n]; ++n) x -= step(line[n]);
    for (u32 n = 0; line[n]; x += step(line[n++]))
        mem_w32(world + 20, text_chars(mem_r32(world + 16), mem_r32(world + 20), x, LINE, bright ? rgb & 0xFFFFFFu : (rgb >> 1) & 0x7F7F7Fu, (const char[2]){ line[n], 0 }));
    return 1;
}

/* What is chosen, by the name on its card in the hangar, in the free strip
 * between the altitude and the panel with the count (the lock's and the
 * target's marks do not come there): one line or two, at the panel's right end.
 * Rockets and the last two have no card. Returns the lines it took. */
u32 special_draw(void)
{
    if (g_seat) return his_draw();
    const bool tls = tls_aboard();
    if (!fitted() && !tls) return 0;
    static const char *const k_name[KINDS][2] = {
        { "", "" }, { "", "MISSILE" }, { "SHORT RANGE", "MISSILE" }, { "GROUND", "MISSILE" }, { "", "M.I.R.V." }, { "SPREAD", "BOMB" },
        { "ANTI-NANOBITE", "BOMB" }, { "", "O.S.L." }, { "HOMING", "LASER" }, { "", "ROCKET" }, { "PLASMA", "BEAM" }, { "SPECIAL", "WEAPON" }, { "", "MISSILE" },
    };
    enum { RIGHT = 316, LINE = 153, STEP = 9 };
    if (s_shown && !g_smooth_half && !(mem_r32(mem_r32(G_SCENE)) & 0x20000000u)) --s_shown;
    const bool on = s_on || only() || (tls && !g_setting[SET_CONTROLS]);
    if (!on && !s_shown) return 0;
    const u32 rgb = hud_rgb_at(HUD_COLOR), dim = (rgb >> 1) & 0x7F7F7Fu, world = mem_r32(G_WORLD);
    /* (letter by letter: the font's full stop is as wide as an O) */
    u32 step(char c) { return c == '.' ? 4 : 8; }
    for (u32 k = 0; k < 2; ++k) {
        char left[12];
        snprintf(left, sizeof left, "TLS %u", (unsigned)tls_charges());
        const char *const name = on && tls ? k ? left : "" : k_name[on ? kind() : MISSILE][k];
        u32 x = RIGHT;
        for (u32 n = 0; name[n]; ++n) x -= step(name[n]);
        for (u32 n = 0; name[n]; x += step(name[n++]))
            mem_w32(world + 20, text_chars(mem_r32(world + 16), mem_r32(world + 20), x, LINE - STEP * (1 - k), s_shown & 4u ? rgb & 0xFFFFFFu : dim, (const char[2]){ name[n], 0 }));
    }
    return !(on && tls) && k_name[on ? kind() : MISSILE][0][0] ? 2 : 1;
}
