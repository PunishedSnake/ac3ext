/*
 * logic/versus.c - Versus: Nemo and Ahab against each other, over any of the
 * game's open maps (docs/MODES.md, "Versus").
 *
 * A match is a mission of one's own (own_mission.c) that nobody has built: the
 * map is the game's, the units are dealt here when the flight begins, and what
 * decides it is counted here.
 *
 *   DUEL  one against one, to a number of hits or until the time is up.
 *   HUNT  28 enemies, in the air and, where there is flat ground or open water,
 *         on it. Eight aircraft at most are up at once; as one goes down the
 *         next comes. Over when all are down or the time is up. Who shot down
 *         more has won, or who has more points: each kind has its worth.
 *
 * Ahab is unit 29, in slot 31, as seat.c has it: an ally in a hunt, an enemy in
 * a duel. In his turn the two change sides (versus_sides), so that his sight,
 * radar and seeker show Nemo as Nemo's show him. Without a second pad the AI
 * flies him, and counts.
 *
 * Whoever is shot down, or flies into something, is back at once: elsewhere,
 * whole, and for three seconds nothing can hurt him. In a duel it is a hit for
 * the other one, whatever brought him down; in a hunt it costs points.
 */
#include "logic/versus.h"
#include "logic/duo.h"
#include "logic/flares.h"
#include "logic/free_flight.h"
#include "logic/hud_draw.h"
#include "logic/map_editor.h"
#include "logic/menu_words.h"
#include "logic/own_mission.h"
#include "logic/seat.h"
#include "logic/settings.h"
#include "logic/tile_sets.h"
#include "logic/wing_planes.h"

#include <time.h>

enum { TILE = 2048, BLOCK = 16, EDGE = 12, SPREAD = 14000 };                /* world units; tiles */
enum { ENEMIES = 28, UP_AT_ONCE = 8, AHAB = 29, LARGE = 2, ON_GROUND = 9, SOON = 250, TICKS = 30 };
enum { E_HP = 78, E_HITS = 84, E_BY = 80, HITS = 0x7FFF };
enum { SPARED = 3 * TICKS, FALL_COSTS = 100, SHOWN = 12 * TICKS };

Versus g_versus = { .mode = VERSUS_DUEL, .minutes = 5, .to = 5, .skill = 1, .set = -1, .plane = { 16, 17 } };

static struct {
    bool on, begun, failed;
    u32 ticks, over;                    /* ticks since it was decided */
    u8  count[2], falls[2], spared[2], said, ground;       /* said: ticks a word about the last fall is shown */
    s32 points[2];
    s8  fell;                           /* who that was */
    u16 again;                          /* the AI's Ahab: ticks since he went down */
    u32 left;                           /* enemies yet to be shot down */
    u32 came;                           /* a bit each, of the aircraft: it has been up */
    s32 middle[2];                      /* x, z, units */
} s_match;
static bool s_waits;

static u32 s_random;
static u32 rnd(u32 below) { s_random = s_random * 1664525u + 1013904223u; return (s_random >> 16) * below >> 16; }

/* ---- the page's ---- */

bool versus_place_ok(u32 set)
{
    const TileSetRecord *const r = tile_set_record(set);
    if (!r || r->missions[0] == 255 || !free_flight_mission_ok(r->missions[0])) return false;
    switch (r->missions[0]) {
    case 13:                                        /* Bug Hunt */
    case 32: case 47: case 53: case 55:             /* Geofront's tunnels */
    case 42: case 56: case 57: case 58: return false;      /* space, and the net */
    default: return true;
    }
}
bool versus_start(void)
{
    const BuilderStart how = { .from = FROM_GAME, .set = g_versus.set, .aircraft = g_versus.plane[0], .fly = true };
    if (!versus_place_ok((u32)g_versus.set) || !unit_models() || !builder_start(&how)) return false;
    memset(&s_match, 0, sizeof s_match);
    s_match.on = true;
    return true;
}
void versus_off(void) { s_match.on = false; }
bool versus_on(void) { return s_match.on && builder_active(); }
void versus_wait(void) { s_waits = true; }
bool versus_waits(void) { const bool was = s_waits; s_waits = false; return was && duo_versus(); }

/* ---- who is worth what ---- */

static u32 worth(const OwnUnit *u)
{
    static const u8 k_flies[31] = {     /* tens of points, by the game's number */
        14, 10, 10, 10, 12, 10, 16, 14, 16, 18, 12, 10, 10, 10, 12, 10, 14, 16, 12, 10, 14, 14, 18, 14, 20, 24, 30, 30, 16, 16, 18 };
    static const struct { u8 type, tens; } k_stands[] = {
        { 48, 5 }, { 49, 8 }, { 51, 4 }, { 54, 5 }, { 52, 8 }, { 57, 20 }, { 59, 24 }, { 60, 16 } };
    if (u->kind == UNIT_FLIES) return u->type < 31 ? 10u * k_flies[u->type] : 250;
    for (u32 k = 0; k < AC3_COUNT(k_stands); ++k) if (k_stands[k].type == u->type) return 10u * k_stands[k].tens;
    return 50;
}

/* ---- where ---- */

static s32 inside(s32 at) { enum { MOST = (128 - EDGE) * TILE }; return AC3_CLAMP(at, -MOST, MOST); }
static const TileRecord *tile_at(s32 cx, s32 cz) { return (u32)cx < 256 && (u32)cz < 256 ? map_tile(map_grid()[256 * cz + cx]) : NULL; }
static bool flat(const TileRecord *t) { return t && !t->water && t->foot - t->top < 48; }
static bool open_water(const TileRecord *t) { return t && t->water == 255; }

/* The middle of it: near where the mission begins, but over a part of the map
 * that is there, and in a hunt one with room for something on the ground. */
static void find_middle(void)
{
    const s32 x0 = mem_r32s(slot(0) + 8) >> 12, z0 = mem_r32s(slot(0) + 16) >> 12;
    s32 best = -0x7FFFFFFF;
    s_match.middle[0] = inside(x0); s_match.middle[1] = inside(z0);
    for (s32 bz = 1; bz < 256 / BLOCK - 1; ++bz) for (s32 bx = 1; bx < 256 / BLOCK - 1; ++bx) {
        s32 there = 0, ground = 0;
        for (s32 j = 0; j < BLOCK; j += 2) for (s32 i = 0; i < BLOCK; i += 2) {
            const TileRecord *const t = tile_at(bx * BLOCK + i, bz * BLOCK + j);
            there += t != NULL; ground += flat(t);
        }
        const s32 x = (bx * BLOCK + BLOCK / 2 - 128) * TILE, z = (bz * BLOCK + BLOCK / 2 - 128) * TILE;
        const float dx = (float)(x - x0), dz = (float)(z - z0);
        const s32 score = 4 * there + (g_versus.mode == VERSUS_HUNT ? 6 * AC3_MIN(ground, 20) : 0) - (s32)(sqrtf(dx * dx + dz * dz) / 400) + (s32)rnd(40);
        if (score > best) { best = score; s_match.middle[0] = x; s_match.middle[1] = z; }
    }
}
/* so far from the middle, that way (256 the full turn, 0 north, which is z, 64 east, x), looking at it */
static void put(OwnUnit *u, u32 way, s32 far, s32 up)
{
    const float a = (float)way * 0.0245437f;
    u->x = (s16)(inside(s_match.middle[0] + (s32)(sinf(a) * (float)far)) / 16);
    u->z = (s16)(inside(s_match.middle[1] + (s32)(cosf(a) * (float)far)) / 16);
    u->up = (s16)(up / 4);
    u->turn = (u8)(way + 128);
}
/* a height to fight at: over the hills */
static s32 s_hills;
static s32 height(void) { return AC3_MAX(s_hills + 900, 2500) + (s32)rnd(2500); }

/* ---- the deal ---- */

static bool there_is(u32 kind, u32 type) { return unit_model_of(kind, type) >= 0; }
static u32 enemy_type(void)
{
    static const u8 k_pool[4][12] = {
        { 1, 2, 3, 4, 5, 11, 12, 13, 14, 15, 18, 19 }, { 2, 4, 7, 10, 11, 14, 16, 18, 20, 21, 1, 3 },
        { 6, 8, 10, 16, 17, 20, 21, 22, 23, 28, 29, 4 }, { 6, 8, 16, 17, 22, 23, 24, 25, 26, 28, 29, 30 } };
    for (u32 k = 0; k < 40; ++k) { const u32 t = k_pool[g_versus.skill & 3u][rnd(12)]; if (there_is(UNIT_FLIES, t)) return t; }
    return 1;
}
static void ground_units(void)
{
    static const u8 k_land[3][3] = { { 49, 48, 48 }, { 49, 54, 54 }, { 51, 48, 49 } }, k_sea[3] = { 52, 60, 57 };
    u32 n = 0;
    for (u32 tries = 0; tries < 600 && n < ON_GROUND; ++tries) {
        const s32 cx = (s_match.middle[0] / TILE) + 128 + (s32)rnd(20) - 10, cz = (s_match.middle[1] / TILE) + 128 + (s32)rnd(20) - 10;
        const TileRecord *const t = tile_at(cx, cz);
        const bool land = flat(t);
        if (!land && !(open_water(t) && open_water(tile_at(cx + 1, cz)) && open_water(tile_at(cx, cz + 1)))) continue;
        if (!land && n < 3 && tries < 200) continue;               /* (what stands on land is looked for first) */
        const u8 *const group = k_land[rnd(3)];
        for (u32 k = 0; k < (land ? 3u : 1u) && n < ON_GROUND; ++k) {
            const u32 type = land ? group[k] : k_sea[rnd(3)];
            if (!there_is(UNIT_STANDS, type)) continue;
            OwnUnit *const u = &g_own_mission.unit[OWN_AIR + n];
            *u = (OwnUnit){ .kind = UNIT_STANDS, .type = (u8)type, .side = SIDE_ENEMY, .order = ORDER_ATTACK, .turn = (u8)rnd(256), .armour = 1 };
            u->x = (s16)(((cx - 128) * TILE + 400 + 600 * (s32)k) / 16);
            u->z = (s16)(((cz - 128) * TILE + 500 + 500 * (s32)(k & 1)) / 16);
            ++n;
        }
    }
    s_match.ground = (u8)n;
}
void versus_deal(void)
{
    if (!versus_on()) return;
    const Versus v = g_versus;
    memset(&s_match, 0, sizeof s_match);
    s_match.on = true; s_match.fell = -1;
    s_random = (u32)clock() * 2654435761u ^ mem_r32(mem_r32(G_SCENE) + 4);
    for (u32 i = 0; i < OWN_UNITS; ++i) g_own_mission.unit[i] = (OwnUnit){ .kind = 255 };
    s_hills = own_highest();
    find_middle();
    const u32 way = rnd(256);
    const bool duel = v.mode == VERSUS_DUEL;
    const s32 up = height();
    OwnUnit nemo = { 0 }, *const ahab = &g_own_mission.unit[AHAB];
    put(&nemo, way, duel ? 7000 : 9000, up);
    const s32 lib = wing_plane_lib((u32)v.plane[1]);
    const UnitModel *const m = lib < 0 ? NULL : unit_model((u32)lib);
    *ahab = (OwnUnit){ .kind = UNIT_FLIES, .type = m ? m->type : 16, .side = duel ? SIDE_ENEMY : SIDE_ALLY, .order = ORDER_ATTACK, .armour = (u8)AC3_MIN(v.skill + 1u, 3u) };
    put(ahab, duel ? way + 128 : way, duel ? 7000 : 9000, up);
    if (!duel) {                                        /* (side by side) */
        ahab->x = (s16)(ahab->x + (s32)(cosf((float)way * 0.0245437f) * 25)); ahab->z = (s16)(ahab->z - (s32)(sinf((float)way * 0.0245437f) * 25));
    }
    g_own_mission.goal = (OwnGoal){ .kind = GOAL_ALL, .minutes = v.minutes, .start = 1, .start_x = nemo.x, .start_z = nemo.z, .start_up = nemo.up, .start_turn = nemo.turn };
    if (duel) return;
    ground_units();
    /* four kinds of fighters and one of something large: more would be no more to look at, and there is room for so many models */
    u32 kind[4];
    for (u32 k = 0; k < 4; ++k) kind[k] = enemy_type();
    static const u8 k_large[3] = { 33, 34, 31 };
    const u32 large = k_large[rnd(3)], up_there = ENEMIES - s_match.ground;
    for (u32 i = 0; i < up_there; ++i) {
        const bool big = i % (up_there / LARGE) == 3 && there_is(UNIT_FLIES, large);
        const s32 good = (s32)v.skill + (i % 5 == 4) - (i % 5 == 2);
        g_own_mission.unit[i] = (OwnUnit){ .kind = UNIT_FLIES, .type = (u8)(big ? large : kind[i % 4]), .side = SIDE_ENEMY, .order = big ? ORDER_PATROL : ORDER_ATTACK,
                                           .armour = (u8)AC3_CLAMP(good, 0, 3), .wave = WAVES };
        put(&g_own_mission.unit[i], rnd(256), 3000 + (s32)rnd(9000), height());
    }
    s_match.left = ENEMIES;
}

/* ---- the match ---- */

u32 versus_ahab(void) { return versus_on() && g_own_mission.unit[AHAB].kind != 255 ? AHAB + 2 : 0; }
bool versus_sides(void) { return versus_on() && g_versus.mode == VERSUS_DUEL; }
u32 versus_prey(u32 unit) { return unit != AHAB && unit & 1 ? versus_ahab() : 0; }

static bool alive(u32 i) { const u32 e = slot(i); return (mem_r32(e) & 0x4000u) && mem_r16s(e + E_HP) > 0; }
static s32 whole(void)                  /* hit points, as the first player's */
{
    return mem_r32s(mem_r32(G_SCENE) + 916) >= 2 ? 30 : mem_r32s(player_def((s32)ahab_type()) + 132);
}
static bool deploy(u32 i, bool active)
{
    if (own_unit_show(i, active)) return true;
    s_match.failed = true;
    s_match.over = 1;
    return false;
}
static void ahab_up(void)
{
    if (!deploy(AHAB, true)) return;
    wing_order(AHAB + 2, WING_ATTACK);
    mem_w16(slot(AHAB + 2) + E_HP, (u32)whole());
    s_match.again = 0;
}
void versus_begin(void)
{
    if (!versus_on()) return;
    s_match.begun = true;
    /* every model there will be, now: nothing is read from the disc in the fight */
    for (u32 i = 0; i < OWN_AIR; ++i) if (i != AHAB && g_own_mission.unit[i].kind != 255) {
        if (!deploy(i, false)) return;
        own_unit_hide(i);
    }
    for (u32 i = OWN_AIR; i < OWN_UNITS; ++i) if (g_own_mission.unit[i].kind != 255 && !deploy(i, true)) return;
    ahab_up();
}

/* where he comes back: some way off the other one, looking at him */
static void place_again(u32 who, OwnUnit *u)
{
    const u32 other = who ? slot(g_seat ? versus_ahab() : 0) : slot(versus_ahab());        /* (in Ahab's turn Nemo is where Ahab is else) */
    const s32 kept[2] = { s_match.middle[0], s_match.middle[1] };
    if (g_versus.mode == VERSUS_DUEL) { s_match.middle[0] = mem_r32s(other + 8) >> 12; s_match.middle[1] = mem_r32s(other + 16) >> 12; }
    put(u, rnd(256), 8500, height());
    s_match.middle[0] = kept[0]; s_match.middle[1] = kept[1];
}
static void fell(u32 who)
{
    if (s_match.over || !s_match.begun) return;
    if (s_match.falls[who] < 255) ++s_match.falls[who];
    if (g_versus.mode == VERSUS_DUEL) { if (s_match.count[!who] < 255) ++s_match.count[!who]; }
    else s_match.points[who] -= FALL_COSTS;
    s_match.fell = (s8)who; s_match.said = 90;
}
bool versus_falls(void)
{
    if (!versus_on() || !s_match.begun) return false;
    const u32 who = g_seat ? 1 : 0, e = slot(0);
    explosion_air(e + 8, e + 56, 0);
    player_explosion(e + 8, e + 56);
    fell(who);
    OwnUnit u = { 0 };
    place_again(who, &u);
    weapons_forget(who ? versus_ahab() : 0);
    const OwnGoal was = g_own_mission.goal;
    g_own_mission.goal.start_x = u.x; g_own_mission.goal.start_z = u.z; g_own_mission.goal.start_up = u.up; g_own_mission.goal.start_turn = u.turn;
    own_mission_place();
    g_own_mission.goal = was;
    mem_w16(e + E_HP, mem_r32(mem_r32(0x800BD098u) + 20));
    mem_w32(e + E_HITS, mem_r32(e + E_HITS) & ~(u32)HITS);
    warning_reset();
    s_match.spared[who] = SPARED;
    return true;
}
bool versus_spared(void) { return versus_on() && (s_match.spared[g_seat ? 1 : 0] || s_match.over); }

void versus_down(u32 i, u32 by)
{
    if (!versus_on() || s_match.over) return;
    if (i == versus_ahab()) { fell(1); return; }        /* (the AI's) */
    const OwnUnit *const u = &g_own_mission.unit[i - 2];
    if (u->side != SIDE_ENEMY || (by && by != versus_ahab())) return;
    const u32 who = by != 0;
    ++s_match.count[who];
    s_match.points[who] += (s32)worth(u);
}

static void hunt(void)
{
    u32 up = 0, left = 0;
    s32 next = -1;
    for (u32 i = 0; i < OWN_UNITS; ++i) {
        if (i == AHAB || g_own_mission.unit[i].kind == 255) continue;
        const bool waits = i < OWN_AIR && !(s_match.came >> i & 1u), lives = !waits && alive(i + 2);
        left += waits || lives;
        up += i < OWN_AIR && lives;
        if (waits && next < 0) next = (s32)i;
    }
    s_match.left = left;
    if (up >= UP_AT_ONCE || next < 0) return;
    if (s_match.ticks > 10) {           /* (the first of them are there; the others come from afar) */
        if (s_match.ticks % 45) return;
        put(&g_own_mission.unit[next], rnd(256), SPREAD, height());
    }
    if (deploy((u32)next, true)) s_match.came |= 1u << next;
}
void versus_tick(void)
{
    const Versus *const v = &g_versus;
    if (!versus_on() || !s_match.begun) return;
    const u32 world = mem_r32(G_WORLD), pressed = mem_r32(mem_r32(G_SCENE) + 300);
    if (s_match.over) {
        if (++s_match.over >= SHOWN || (s_match.over > 3 * TICKS && (pressed & 0x10u))) {
            versus_wait();
            mem_w32(world, mem_r32(world) | 0x80000000u);       /* out */
        }
        return;
    }
    ++s_match.ticks;
    if (s_match.said) --s_match.said;
    for (u32 k = 0; k < 2; ++k) if (s_match.spared[k]) --s_match.spared[k];
    if (!seat_taken() && !alive(versus_ahab()) && ++s_match.again >= SPARED) {     /* the AI's: he comes as a unit does */
        OwnUnit *const u = &g_own_mission.unit[AHAB];
        place_again(1, u);
        ahab_up();
        if (s_match.failed) return;
    }
    if (v->mode == VERSUS_HUNT) hunt();
    if (s_match.failed) return;
    const bool late = v->minutes && s_match.ticks >= v->minutes * 60u * TICKS;
    if (late || (v->mode == VERSUS_HUNT ? !s_match.left && s_match.ticks > SOON : s_match.count[0] >= v->to || s_match.count[1] >= v->to)) {
        s_match.over = 1;
        sound_play(62);
    }
}

/* ---- what there is to see ---- */

static void line(const char *text, u32 y, u32 rgb)
{
    const u32 world = mem_r32(G_WORLD);
    mem_w32(world + 20, text_chars(mem_r32(world + 16), mem_r32(world + 20), 160 - 4 * (u32)strlen(text), y, rgb, text));
}
static s32 ahead(void)                  /* 0 Nemo, 1 Ahab, -1 neither */
{
    const bool points = g_versus.mode == VERSUS_HUNT && g_versus.points;
    const s32 a = points ? s_match.points[0] : s_match.count[0], b = points ? s_match.points[1] : s_match.count[1];
    return a > b ? 0 : b > a ? 1 : -1;
}
void versus_draw(void)
{
    if (!s_match.begun || (mem_r32(mem_r32(G_SCENE)) & 0x20000000u)) return;       /* (not over the pause menu) */
    const u32 rgb = (hud_rgb_at(HUD_COLOR) >> 1) & 0x7F7F7Fu;
    const bool points = g_versus.mode == VERSUS_HUNT && g_versus.points;
    char text[64];
    if (s_match.over) {
        if (s_match.failed) { line("UNIT LOAD FAILED", 40, rgb); return; }
        const s32 who = ahead();
        if (who < 0) snprintf(text, sizeof text, "%s", menu_hud_word("A DRAW"));
        else snprintf(text, sizeof text, "%s %s", duo_name((u32)who), menu_hud_word("WINS"));
        if (s_match.over > 2 * TICKS || s_match.over / 6 % 2) line(text, 40, rgb);
        for (u32 k = 0; k < 2; ++k) {
            if (g_versus.mode == VERSUS_HUNT) snprintf(text, sizeof text, "%s  %2u  %5d %s", duo_name(k), s_match.count[k], (int)s_match.points[k], menu_hud_word("POINTS"));
            else snprintf(text, sizeof text, "%s  %2u", duo_name(k), s_match.count[k]);
            line(text, 52 + 11 * k, rgb);
        }
        return;
    }
    const u32 limit = g_versus.minutes * 60u * TICKS, left = limit > s_match.ticks ? (limit - s_match.ticks) / TICKS : 0;
    const s32 a = points ? s_match.points[0] : s_match.count[0], b = points ? s_match.points[1] : s_match.count[1];
    snprintf(text, sizeof text, "%s %d  %s %d", duo_name(0), (int)a, duo_name(1), (int)b);
    line(text, 22, rgb);
    text[0] = 0;
    u32 n = 0;
    if (g_versus.mode == VERSUS_HUNT) n = (u32)snprintf(text, sizeof text, "%s %u  ", menu_hud_word("ENEMIES"), (unsigned)s_match.left);
    if (limit) snprintf(text + n, sizeof text - n, "%u:%02u", (unsigned)(left / 60), (unsigned)(left % 60));
    line(text, 33, rgb);
    if (s_match.said && s_match.fell >= 0) {
        snprintf(text, sizeof text, "%s %s", duo_name((u32)s_match.fell), menu_hud_word("SHOT DOWN"));
        line(text, 50, rgb);
    }
}
