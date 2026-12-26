/*
 * logic/aces.c - named enemies (docs/ACES.md).
 *
 * Most missions of the story have one of ours, and some a guest of another Ace
 * Combat as well. Each is an aircraft of the player's disc in colours of his
 * own (paint.c), comes when a condition is met, and is nobody's target: the
 * mission does not wait for him. RECORDS says who there is, what brings him, and
 * who has been shot down (ports/o2_a/aces_page.c).
 *
 *   On EASY nobody comes. Ours come from NORMAL up; a guest on HARD and VERY
 *   HARD, once the mission's own ace is on the list of those shot down.
 *
 * The colours of the guests: docs/ACES.md says where each was looked up. Their
 * emblems are not here.
 */
#include "logic/aces.h"
#include "logic/extra_units.h"
#include "logic/hud_draw.h"
#include "logic/menu_words.h"
#include "logic/own_mission.h"
#include "logic/seat.h"
#include "logic/settings.h"
#include "logic/wing_planes.h"

#include <stdlib.h>

enum { FT_500 = 773, FT_1000 = 1547 };  /* world units, by what the HUD says */
enum { E_HP = 78, TARGET = 0x100, TICKS = 30, FAR = 12000 };

#define __ NO_PAINT
/* the colours: base, second, third, under, band, nose, tips, fins, spine, left, right */
#define PLAIN(...)       { PATTERN_NONE, 0, { __VA_ARGS__ } }
#define CAMO(size, ...)  { PATTERN_CAMOUFLAGE, size, { __VA_ARGS__ } }
#define LINES(size, ...) { PATTERN_STRIPES, size, { __VA_ARGS__ } }
#define CHECK(size, ...) { PATTERN_CHECKED, size, { __VA_ARGS__ } }
#define REAR(size, ...)  { PATTERN_REAR, size, { __VA_ARGS__ } }
#define HALVES(...)      { PATTERN_HALF, 0, { __VA_ARGS__ } }

static const Ace k_ace[] = {
    /* ours */
    { "DIALTONE",   NULL,  1, 18, 1, 0, WHEN_KILLS, 3, 90,  PLAIN(0xEEE, __, __, __, 0x25D, __, __, 0x25D, __, __, __) },
    { "MOTHBALL",   NULL,  2, 19, 1, 0, WHEN_LOW, 15, 0,    CAMO(20, 0x998, 0x776, 0xBBA, __, __, __, 0x665, __, __, __, __) },
    { "CRASHDIET",  NULL,  3, 18, 1, 0, WHEN_TIME, 120, 0,  PLAIN(0xF71, __, __, 0x222, __, __, __, 0x222, __, __, __) },
    { "LANTERN",    NULL,  4, 21, 1, 0, WHEN_OTHERS, 3, 0,  PLAIN(0x275, __, __, __, __, 0xFC1, __, 0x163, __, __, __) },
    { "GREENHORN",  NULL,  5,  2, 1, 0, WHEN_CLEAN, 3, 0,   CAMO(40, 0x9B5, 0x8A4, 0xBC8, __, __, __, __, 0xCA6, __, __, __) },
    { "CANDLE",     NULL,  6,  5, 1, 0, WHEN_LOW, 20, 0,    PLAIN(0x222, __, __, __, __, 0x911, __, __, __, __, __) },
    { "NIGHTBUS",   NULL,  7,  1, 1, 0, WHEN_GUN, 1, 0,     PLAIN(0x136, __, __, __, 0xFE8, __, __, __, 0xFE8, __, __) },
    { "HAZMAT",     NULL,  8, 19, 1, 0, WHEN_SAVE, 4, 6,    LINES(24, 0xFC1, 0x222, __, __, __, __, __, __, __, __, __) },
    { "FERRYMAN",   NULL,  9,  4, 2, 0, WHEN_GUN, 1, 0,     PLAIN(0x667, __, __, __, 0xEEE, __, __, __, __, __, __) },
    { "SNOWBLIND",  NULL, 10, 20, 2, 0, WHEN_TIME, 90, 0,   CAMO(50, 0xFFF, 0xDEE, 0xEEF, __, __, __, __, __, __, __, __) },
    { "PADLOCK",    NULL, 11,  7, 2, 0, WHEN_OTHERS, 3, 0,  PLAIN(0x889, __, __, __, __, __, __, 0xB83, __, __, __) },
    { "STOWAWAY",   NULL, 12,  3, 2, 0, WHEN_LOW, 15, 0,    CAMO(60, 0xDB8, 0xB95, __, 0xEDB, __, __, __, __, __, __, __) },
    { "CHECKSUM",   NULL, 13, 18, 2, 0, WHEN_LOW, 10, 0,    CHECK(20, 0x3A4, 0x283, __, __, __, __, 0x111, __, __, __, __) },
    { "EN PASSANT", NULL, 14, 10, 2, 0, WHEN_KILLS, 3, 60,  CHECK(26, 0xEED, 0x322, __, __, __, 0x322, __, __, __, __, __) },
    { "BYSTANDER",  NULL, 15, 22, 2, 0, WHEN_OTHERS, 4, 0,  REAR(130, 0xDDD, 0xD21, __, __, __, __, 0xD21, 0xD21, __, __, __) },
    { "BLACK ICE",  NULL, 16, 17, 2, 0, WHEN_CLEAN, 4, 0,   PLAIN(0x223, __, __, __, __, 0xCEF, 0xCEF, 0xCEF, __, __, __) },
    { "REMORA",     NULL, 17, 23, 2, 0, WHEN_LOW, 15, 0,    PLAIN(0x259, __, __, 0xEEE, __, __, __, __, __, __, __) },
    { "CURFEW",     NULL, 18, 16, 3, 0, WHEN_GUN, 1, 0,     LINES(12, 0x114, 0x115, __, __, 0xEC5, __, __, __, 0xEC5, __, __) },
    { "OVERDRAFT",  NULL, 20, 20, 1, 0, WHEN_TIME, 120, 0,  LINES(16, 0xEEE, 0xD33, __, __, __, __, __, 0xD33, __, __, __) },
    { "TIDEMARK",   NULL, 21, 21, 1, 0, WHEN_TIME, 120, 0,  PLAIN(0x4AD, __, __, 0x147, __, __, __, 0x147, __, __, __) },
    { "APERTURE",   NULL, 22,  9, 2, 0, WHEN_HIGH, 25, 0,   PLAIN(0x222, __, __, __, __, 0xEEE, __, __, __, __, __) },
    { "THIRDWHEEL", NULL, 23, 15, 1, 0, WHEN_WINGS, 1, 0,   PLAIN(0xB62, __, __, 0x631, __, __, 0xD95, 0xD95, __, __, __) },
    { "WITNESS",    NULL, 24, 12, 2, 0, WHEN_SAVE, 3, 4,    PLAIN(0xFFF, __, __, __, __, __, __, __, __, __, __) },
    { "THIN AIR",   NULL, 25, 23, 2, 0, WHEN_KILLS, 3, 60,  PLAIN(0xADF, __, __, 0xDEF, __, __, __, __, __, __, __) },
    { "DOORBELL",   NULL, 26, 18, 2, 0, WHEN_KILLS, 3, 60,  PLAIN(0xCA3, __, __, __, __, 0xD11, __, __, __, __, __) },
    { "PATENT",     NULL, 27, 22, 2, 0, WHEN_LOW, 15, 0,    LINES(10, 0x149, 0x25B, __, __, __, 0xEEF, 0xEEF, 0xEEF, __, __, __) },
    { "CANARY",     NULL, 28, 20, 2, 0, WHEN_KILLS, 3, 90,  PLAIN(0xFD2, __, __, __, __, __, __, 0xF91, __, __, __) },
    { "COINTOSS",   NULL, 29, 21, 2, 0, WHEN_GUN, 1, 0,     PLAIN(0x998, __, __, __, __, __, __, __, __, 0xEB3, 0xDDE) },
    { "GALLOWS",    NULL, 30, 23, 2, 0, WHEN_OTHERS, 4, 0,  LINES(14, 0x322, 0xB96, __, __, __, __, __, __, __, __, __) },
    { "ANTIVENOM",  NULL, 31,  6, 3, 0, WHEN_CLEAN, 4, 0,   CHECK(10, 0x4A3, 0x272, __, 0xCD8, __, __, __, __, __, __, __) },
    { "EPITAPH",    NULL, 33, 17, 3, 0, WHEN_SAVE, 4, 6,    CAMO(24, 0xA9A, 0x878, 0xBBB, __, __, __, __, 0x656, __, __, __) },
    { "PIGEON",     NULL, 34, 25, 3, 0, WHEN_KILLS, 4, 60,  PLAIN(0x89A, __, __, 0xBBC, __, __, 0x334, __, 0x485, __, __) },
    { "BYPASS",     NULL, 35, 19, 2, 0, WHEN_LOW, 20, 0,    LINES(30, 0x444, 0xEEE, __, __, __, __, 0xFC1, __, __, __, __) },
    { "FIRESALE",   NULL, 36, 20, 2, 0, WHEN_TIME, 120, 0,  PLAIN(0xE22, __, __, 0xFE3, __, __, __, 0xFE3, __, __, __) },
    { "NOTARY",     NULL, 37, 10, 3, 0, WHEN_OTHERS, 3, 0,  PLAIN(0xEDC, __, __, __, __, 0xA12, __, 0xA12, __, __, __) },
    { "PARITY",     NULL, 38, 16, 3, 0, WHEN_CLEAN, 4, 0,   HALVES(0xEEE, 0x222, __, __, __, __, __, __, __, __, __) },
    { "GHOSTBIT",   NULL, 39, 27, 3, 0, WHEN_HIGH, 20, 0,   LINES(8, 0x121, 0x3E5, __, __, __, __, __, __, __, __, __) },
    { "METER",      NULL, 40,  4, 2, 0, WHEN_TIME, 120, 0,  PLAIN(0x998, __, __, __, 0xE31, __, 0xFC2, 0x4B4, __, __, __) },
    { "HALO",       NULL, 41,  6, 2, 0, WHEN_WINGS, 1, 0,   PLAIN(0xEEE, __, __, __, 0xEC4, __, __, 0xEC4, __, __, __) },
    { "SALVAGE",    NULL, 43,  7, 2, 0, WHEN_CLEAN, 3, 0,   CAMO(30, 0xA52, 0x742, 0x887, __, __, __, __, __, __, __, __) },
    { "SNOOZE",     NULL, 44,  5, 2, 0, WHEN_LOW, 15, 0,    PLAIN(0x99B, __, __, __, 0x668, __, __, __, __, __, __) },
    { "MIRAGE 2",   NULL, 45,  1, 2, 0, WHEN_KILLS, 3, 90,  CAMO(90, 0x757, 0x535, 0x879, __, __, __, __, __, __, __, __) },
    { "ENCORE",     NULL, 46, 21, 3, 0, WHEN_OTHERS, 4, 0,  PLAIN(0x911, __, __, 0x511, __, 0xEC4, 0xEC4, __, __, __, __) },
    { "TURING",     NULL, 48, 25, 3, 0, WHEN_GUN, 1, 0,     PLAIN(0xFFF, __, __, __, __, __, 0x222, __, 0x222, __, __) },
    { "OHM",        NULL, 50, 20, 3, 0, WHEN_TIME, 120, 0,  PLAIN(0xCA7, __, __, __, 0xC22, 0x831, 0x92B, 0xEC2, __, __, __) },
    { "MUTE",       NULL, 51, 18, 3, 0, WHEN_SAVE, 4, 5,    PLAIN(0x111, __, __, __, __, __, __, __, __, __, __) },
    { "INTEREST",   NULL, 52,  6, 3, 0, WHEN_KILLS, 4, 90,  REAR(90, 0xEEE, 0x2A4, __, __, __, __, 0x2A4, 0x2A4, __, __, __) },
    /* guests */
    { "CIPHER",     "ZERO",  5,  4, 3, 0, WHEN_CLEAN, 5, 0,  PLAIN(0xAAB, __, __, __, __, __, 0x25B, 0x25B, __, __, __) },
    { "GRABACR 1",  "5",     9, 17, 3, 1, WHEN_GUN, 2, 0,    CAMO(80, 0x445, 0x223, 0x657, __, __, __, __, __, __, __, __) },
    { "ZOE",        "2",    14,  4, 3, 0, WHEN_TIME, 90, 0,  PLAIN(0xD11, __, __, __, __, __, __, 0x811, __, __, __) },
    { "PIXY",       "ZERO", 16,  4, 3, 0, WHEN_KILLS, 4, 60, PLAIN(0xAAB, __, __, __, __, __, __, __, __, __, 0xD11) },
    { "SOL 1",      "7",    17, 16, 3, 0, WHEN_GUN, 2, 0,    PLAIN(0x445, __, __, 0xDDD, __, __, 0xF81, 0xF81, __, __, __) },
    { "YELLOW 13",  "04",   21, 16, 3, 1, WHEN_KILLS, 4, 90, CAMO(90, 0x9AB, 0x887, 0xBCC, 0xEB2, __, 0xEEE, 0xEB2, 0xEB2, __, __, __) },
    { "MOBIUS 1",   "04",   27,  6, 3, 0, WHEN_CLEAN, 5, 0,  CAMO(90, 0x9BD, 0x7AC, __, __, __, __, 0x36C, 0x47C, __, __, __) },
    { "OFNIR 1",    "5",    28, 16, 3, 1, WHEN_SAVE, 5, 5,   CAMO(70, 0xBCC, 0x9AB, 0xDDD, __, __, __, __, __, __, __, __) },
    { "PASTERNAK",  "6",    33,  8, 3, 0, WHEN_OTHERS, 4, 0, REAR(120, 0x222, 0xA11, __, __, __, __, 0xA11, 0x222, 0xA11, __, __) },
    { "HUGIN",      "7",    34, 25, 3, 0, WHEN_TIME, 60, 0,  PLAIN(0x334, __, __, 0x223, __, __, 0xE71, __, __, __, __) },
    { "ARES",       "8",    35, 17, 3, 1, WHEN_SAVE, 5, 6,   PLAIN(0x222, __, __, __, 0xE71, 0xA11, __, 0xA11, __, __, __) },
    { "SELENE",     "8",    36, 26, 3, 0, WHEN_HIGH, 30, 0,  PLAIN(0x222, __, __, __, 0xE71, __, 0xA11, __, 0xA11, __, __) },
    { "SOL 2",      "7",    38, 16, 3, 1, WHEN_TIME, 90, 0,  PLAIN(0x445, __, __, 0x8BD, __, __, __, __, __, __, __) },
    { "TRIGGER",    "7",    46,  6, 3, 0, WHEN_KILLS, 5, 90, CAMO(100, 0x99A, 0x778, __, __, __, __, __, 0xEEE, __, __, __) },
    { "RAZGRIZ 1",  "5",    52,  4, 3, 3, WHEN_CLEAN, 5, 0,  PLAIN(0x223, __, __, __, __, __, 0x911, __, __, __, __) },
};
#undef __
_Static_assert(AC3_COUNT(k_ace) <= 64, "two words of the file");
static u32 s_beaten[2];

u32 aces(void) { return AC3_COUNT(k_ace); }
const Ace *ace(u32 k) { return k < AC3_COUNT(k_ace) ? &k_ace[k] : NULL; }
bool ace_beaten(u32 k) { return k < 64 && s_beaten[k / 32] >> k % 32 & 1u; }
bool ace_guest(u32 k) { return k_ace[k].game != NULL; }
static u32 number(const Ace *a) { return (u32)(a - k_ace); }
const Ace *ace_before(const Ace *guest)
{
    for (u32 k = 0; k < AC3_COUNT(k_ace); ++k) if (!k_ace[k].game && k_ace[k].mission == guest->mission) return &k_ace[k];
    return NULL;
}
const char *ace_plane_name(const Ace *a) { return a->plane == 27 ? "UI-4054" : k_aircraft[a->plane].model; }

void ace_condition(const Ace *a, char *to, u32 size)
{
    static const char *const k_says[] = {
        [WHEN_KILLS] = "SHOOT DOWN %u ENEMIES WITHIN %u SECONDS", [WHEN_TIME] = "DESTROY A TARGET IN THE FIRST %u SECONDS",
        [WHEN_CLEAN] = "SHOOT DOWN %u ENEMIES WITHOUT BEING HIT", [WHEN_OTHERS] = "DESTROY %u ENEMIES THAT ARE NOT TARGETS",
        [WHEN_GUN] = "SHOOT DOWN %u ENEMIES WITH THE GUN", [WHEN_SAVE] = "DESTROY %u ENEMIES WITH %u MISSILES AT MOST",
        [WHEN_LOW] = "FLY BELOW 500 FT FOR %u SECONDS IN ALL", [WHEN_HIGH] = "CLIMB ABOVE %u000 FT", [WHEN_WINGS] = "LET A WINGMAN SHOOT DOWN AN ENEMY" };
    snprintf(to, size, menu_word(a->when == WHEN_GUN && a->n == 1 ? "SHOOT DOWN AN ENEMY WITH THE GUN" : k_says[a->when]), a->n, a->m);
}

/* ---- a mission ---- */

enum { RECENT = 8 };
static struct {
    const Ace *who;                     /* who may come */
    bool ready, met, came, beaten;
    u32 ticks, low, hp, missiles;
    u32 kills, others, guns, wings;     /* what has been done so far */
    bool hit, target;                   /* the player has been hit; a target is down */
    u32 at[RECENT];                     /* when: the last eight */
    u32 said;                           /* ticks his name is still shown */
    u32 again;                          /* ticks until he tries to come once more */
} s_ace;

const Ace *ace_of_mission(s32 mission)
{
    const s32 level = mem_r32s(mem_r32(G_SCENE) + 916);         /* 0 EASY, 1 NORMAL, 2 HARD, 3 VERY HARD */
    const Ace *own = NULL, *guest = NULL;
    if (level < 1) return NULL;
    for (u32 k = 0; k < AC3_COUNT(k_ace); ++k) if (k_ace[k].mission == mission) { if (k_ace[k].game) guest = &k_ace[k]; else own = &k_ace[k]; }
    return own && guest && level >= 2 && ace_beaten(number(own)) ? guest : own;
}
void aces_fit(const Ace *a)
{
    memset(&s_ace, 0, sizeof s_ace);
    s_ace.who = a;
}
void aces_ready(void)
{
    if (!s_ace.who || !extra_slot(EXTRA_ACE)) { s_ace.who = NULL; return; }
    s_ace.ready = extra_ready(EXTRA_ACE, s_ace.who->plane, &s_ace.who->paint);
    if (!s_ace.ready) s_ace.who = NULL;                         /* (no UNITS.BIN, or no such aircraft in it) */
}

static u32 of_his(u32 i)                                     /* 1: he himself, 2 and on those with him, 0: neither */
{
    for (u32 k = EXTRA_ACE; s_ace.came && k < EXTRAS; ++k) if (i && extra_slot(k) == i) return k - EXTRA_ACE + 1;
    return 0;
}
const char *ace_name(u32 i) { return of_his(i) == 1 ? s_ace.who->name : NULL; }

void aces_shot(void) { ++s_ace.missiles; }
void aces_down(u32 i, u32 by, u32 hits)
{
    if (!s_ace.who) return;
    if (of_his(i)) {
        if (of_his(i) != 1) return;
        s_ace.beaten = true; s_ace.said = 5 * TICKS;
        s_beaten[number(s_ace.who) / 32] |= 1u << number(s_ace.who) % 32;
        g_settings_dirty = 1;                                   /* (written once there is time: aces_format) */
        sound_play(62);
        return;
    }
    if (!(mem_r32(slot(i)) & 0x80u)) return;                 /* (no enemy) */
    if (by) { if (by < 32 && (mem_r32(slot(by)) & 0x40u)) ++s_ace.wings; return; }
    s_ace.at[s_ace.kills++ % RECENT] = s_ace.ticks;
    if (mem_r32(G_SLOT_FLAGS + 4 * i) & TARGET) s_ace.target = true; else ++s_ace.others;
    if ((hits & 0x3Fu) && !(hits & 0x7FC0u)) ++s_ace.guns;
}

static bool met(void)
{
    const Ace *const a = s_ace.who;
    switch (a->when) {
    case WHEN_KILLS:  return s_ace.kills >= a->n && s_ace.at[(s_ace.kills - 1) % RECENT] - s_ace.at[(s_ace.kills - a->n) % RECENT] <= (u32)a->m * TICKS;
    case WHEN_TIME:   return s_ace.target && s_ace.ticks <= (u32)a->n * TICKS;
    case WHEN_CLEAN:  return s_ace.kills >= a->n && !s_ace.hit;
    case WHEN_OTHERS: return s_ace.others >= a->n;
    case WHEN_GUN:    return s_ace.guns >= a->n;
    case WHEN_SAVE:   return s_ace.kills >= a->n && s_ace.missiles <= a->m;
    case WHEN_LOW:    return s_ace.low >= (u32)a->n * TICKS;
    case WHEN_HIGH:   return -(mem_r32s(slot(0) + 12) >> 12) >= a->n * FT_1000;
    default:          return s_ace.wings >= a->n;
    }
}

/* From ahead and to one side, those with him behind him */
static bool comes(void)
{
    const Ace *const a = s_ace.who;
    const u32 p = slot(0);
    const float turn = (float)(mem_r16(p + 26) & 0x3FFFu) * 0.000383495f + ((s_ace.ticks & 1u) ? 0.7f : -0.7f);
    GUEST_FRAME(f, 0x20);
    const u32 at = FRAME_AT(f, 0x10);
    for (u32 k = 0; k <= a->others; ++k) {
        const u32 who = EXTRA_ACE + k;
        if (!extra_slot(who)) break;
        ExtraUnit u = { .plane = a->plane, .side = SIDE_ENEMY, .skill = k ? 2 : a->skill, .pilot = 255, .seeks = 0, .paint = &a->paint };
        const float back = FAR + 500.0f * (float)((k + 1) / 2), side = (k & 1u ? 500.0f : -500.0f) * (float)((k + 1) / 2);
        u.at[0] = mem_r32s(p + 8) + (s32)((sinf(turn) * back + cosf(turn) * side) * 4096);
        u.at[2] = mem_r32s(p + 16) + (s32)((cosf(turn) * back - sinf(turn) * side) * 4096);
        mem_w32(at, (u32)u.at[0]); mem_w32(at + 4, 0xF0000000u); mem_w32(at + 8, (u32)u.at[2]);
        u.at[1] = AC3_MIN(mem_r32s(p + 12) - 300 * 4096, ground_height(at, 0, 0) - 1800 * 4096);
        u.turn = (u16)((s32)(turn * 2607.5945f) + 0x2000) & 0x3FFFu;            /* (towards the player) */
        const s32 lib = wing_plane_lib(a->plane);
        const UnitModel *const m = lib < 0 ? NULL : unit_model((u32)lib);
        const u32 usual = m ? m->hit[0] | (u32)m->hit[1] << 8 : 140;
        u.points = (s16)(k ? 0 : AC3_CLAMP(usual, 100u, 200u) * (a->game ? 3 : 2));
        if (!extra_comes(who, &u)) return k != 0;
    }
    return true;
}

void aces_tick(void)
{
    if (!s_ace.who || (mem_r32(slot(0)) & 0x1C000u) != 0x1C000u || mem_r32(mem_r32(G_WORLD) + 4) != 4) return;
    const u32 hp = (u32)mem_r16s(slot(0) + E_HP);
    if (s_ace.said) --s_ace.said;
    if (s_ace.came) return;
    if (!s_ace.ticks++) s_ace.hp = hp;
    if (hp < s_ace.hp) s_ace.hit = true;
    s_ace.hp = hp;
    if (s_ace.who->when == WHEN_LOW && ground_height(slot(0) + 8, 0, 0) - mem_r32s(slot(0) + 12) < FT_500 * 4096) ++s_ace.low;
    if (!s_ace.met && !(s_ace.met = met())) return;
    if (s_ace.again) { --s_ace.again; return; }
    if (comes()) { s_ace.came = true; s_ace.said = 5 * TICKS; sound_play(62); }
    else s_ace.again = 2 * TICKS;
}

void aces_draw(void)
{
    if (!s_ace.said || !s_ace.who || (mem_r32(mem_r32(G_SCENE)) & 0x20000000u) || g_seat) return;
    if (s_ace.said > 4 * TICKS && s_ace.said / 4 % 2) return;                   /* (blinks at first) */
    char line[48];
    if (s_ace.beaten) snprintf(line, sizeof line, "%s %s", s_ace.who->name, menu_hud_word("SHOT DOWN"));
    else snprintf(line, sizeof line, "%s  %s", menu_hud_word("ACE"), s_ace.who->name);
    const u32 world = mem_r32(G_WORLD), rgb = (hud_rgb_at(HUD_COLOR) >> 1) & 0x7F7F7Fu;
    mem_w32(world + 20, text_chars(mem_r32(world + 16), mem_r32(world + 20), 160 - 4 * (u32)strlen(line), 50, rgb, line));
}

/* ---- AC3EXT.CFG ---- */

int aces_format(char *to, int size)
{
    if (!s_beaten[0] && !s_beaten[1]) { if (size) *to = 0; return 0; }
    const int n = snprintf(to, (size_t)size, "aces=%X %X\n", (unsigned)s_beaten[0], (unsigned)s_beaten[1]);
    return n < size ? n : size - 1;
}
int aces_parse_line(const char *line)
{
    unsigned a, b;
    if (strncmp(line, "aces=", 5) || sscanf(line + 5, "%x %x", &a, &b) != 2) return 0;
    s_beaten[0] = a; s_beaten[1] = b;
    return 1;
}
