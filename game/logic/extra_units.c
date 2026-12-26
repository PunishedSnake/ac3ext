/*
 * logic/extra_units.c - aircraft of ours in the story's missions: the second
 * player's, Ahab (seat.c), and an ace (aces.c).
 *
 * A mission's file says how many aircraft it has, 32 at most, and has a row in
 * its tables for each: what it is, how it flies, what it can do, how it
 * thinks. The game makes a record for each of them, with pointers into those
 * tables, and everything else asks the records. Ours are more records, whose
 * pointers go to rows of our own (extra_record). They sleep until they are asked
 * to come (extra_comes), as units of the mission's own do.
 *
 * What an aircraft looks like and how it flies is the library's (UNITS.BIN);
 * how high it keeps above the ground is what the mission's own pilots have been
 * told.
 *
 * A map of the player's own has all of its places from the start (own_mission.c),
 * and nothing here has to do with it.
 */
#include "logic/extra_units.h"
#include "logic/aces.h"
#include "logic/duo.h"
#include "logic/free_flight.h"
#include "logic/own_mission.h"
#include "logic/tile_sets.h"
#include "logic/wing_planes.h"

#define K_UNITS     0x800BCF00u         /* the aircraft's rows in the mission's tables (units_parse) */
enum { ROW = 44, HIT = 16, FLIGHT = 40, ARMS = 24, MORE = 20, MIND = 32 };
enum { AT_ROW = 0, AT_HIT = AT_ROW + ROW, AT_FLIGHT = AT_HIT + HIT, AT_ARMS = AT_FLIGHT + FLIGHT, AT_MORE = AT_ARMS + ARMS, AT_MIND = AT_MORE + MORE, BYTES = AT_MIND + MIND };
enum { ASLEEP = 0x14000 };

static struct { u32 at; u8 slot[EXTRAS]; u8 first; } s_ours;     /* at: our rows, in the game's memory */

u32 extra_units(u32 count)
{
    memset(&s_ours, 0, sizeof s_ours);
    aces_fit(NULL);
    if ((g_map.on && !g_map.as_mission) || g_free_flight.active || !unit_models()) return count;
    s_ours.first = (u8)count;
    const s32 mission = mem_r16s(mem_r32(G_SCENE) + SC_MISSION);
    if (duo_on() && mission != 42 && count < 32) s_ours.slot[EXTRA_AHAB] = (u8)count++;          /* (in orbit nobody flies along) */
    const Ace *const ace = ace_of_mission(mission);
    aces_fit(ace);
    if (ace) for (u32 k = 0; k <= ace->others && count < 32; ++k) s_ours.slot[EXTRA_ACE + k] = (u8)count++;
    if (count == s_ours.first) return count;
    s_ours.at = mem_alloc(BYTES * EXTRAS);
    for (u32 k = 0; k < BYTES * EXTRAS; k += 4) mem_w32(s_ours.at + k, 0);
    return count;
}
u32 extra_slot(u32 who) { return who < EXTRAS ? s_ours.slot[who] : 0; }

static u32 row(u32 who) { return s_ours.at + BYTES * who; }
bool extra_record(u32 i)
{
    u32 who = 0;
    while (who < EXTRAS && s_ours.slot[who] != i) ++who;
    if (i < 2 || who == EXTRAS) return false;
    const u32 r = mem_r32(G_SLOT_RECORDS) + 64 * i, own = row(who);
    if (!mem_r16(own + AT_HIT)) {       /* asleep, and nobody yet: a neutral one of the first model there is */
        mem_w8(own + AT_ROW, SIDE_NEUTRAL);
        if (s_ours.first > 2) mem_w8(own + AT_ROW + 2, mem_r8(mem_r32(K_UNITS) + ROW * 2 + 2));
        mem_w8(own + AT_ROW + 29, 255); mem_w8(own + AT_ROW + 30, 255);
        mem_w32(own + AT_ROW + 36, 0xFFFFFF00u); mem_w32(own + AT_ROW + 40, ~0u);
        mem_w16(own + AT_HIT, 1); mem_w8(own + AT_HIT + 3, 255);
    }
    mem_w32(r + 4, slot(i));
    mem_w32(r + 8, mem_r32(G_AI_INFO) + 184 * i);
    mem_w32(r + 12, own + AT_ROW);
    mem_w32(r + 16, own + AT_HIT);
    mem_w32(r + 20, own + AT_FLIGHT);
    mem_w32(r + 24, own + AT_ARMS);
    mem_w32(r + 28, own + AT_MORE);
    mem_w32(r + 32, own + AT_MORE + 12);
    mem_w32(r + 36, 0);
    mem_w32(r + 40, mem_r32(own + AT_ROW + 36));
    mem_w32(r + 44, mem_r32(own + AT_ROW + 40));
    mem_w32(r + 48, own + AT_MIND);
    for (u32 k = 52; k <= 60; k += 4) mem_w32(r + k, 0);
    return true;
}

/* they are set up as the others are, and gone again until somebody asks */
void extra_goes(u32 who)
{
    const u32 i = extra_slot(who);
    if (!i) return;
    const u32 e = slot(i);
    mem_w32(e, mem_r32(e) & ~(u32)ASLEEP);
    mem_w32(G_SLOT_FLAGS + 4 * i, 0);
    wing_plane_off(i);
}
void extra_begins(void)
{
    for (u32 k = 0; k < EXTRAS; ++k) extra_goes(k);
    aces_ready();
}
bool extra_ready(u32 who, u32 plane, const Paint *paint)
{
    WingPlane is;
    return extra_slot(who) && wing_plane_painted(extra_slot(who), plane, 0, paint, &is);
}

/* how low and how high the mission's own pilots go: the first enemy's, or the first there is */
static void band(u8 *arms)
{
    s32 to[2] = { -30000 * 4096, -1500 * 4096 };
    bool found = false;
    for (u32 i = 2; i < s_ours.first; ++i) {
        const u32 r = mem_r32(G_SLOT_RECORDS) + 64 * i, from = mem_r32(r + 24), units = mem_r32(r + 12);
        if (!from || !units) continue;
        const s32 high = mem_r32s(from + 4), low = mem_r32s(from + 8);
        if (high >= low || low > 0) continue;
        if (!found || mem_r8(units) == SIDE_ENEMY) { to[0] = high; to[1] = low; found = true; }
        if (mem_r8(units) == SIDE_ENEMY) break;
    }
    memcpy(arms + 4, to, 8);
}

bool extra_comes(u32 who, const ExtraUnit *how)
{
    const u32 i = extra_slot(who);
    const s32 lib = i ? wing_plane_lib(how->plane) : -1;
    WingPlane is;
    if (lib < 0) return false;
    const UnitModel *const m = unit_model((u32)lib);
    if (!wing_plane_painted(i, how->plane, 0, how->paint, &is)) return false;
    /* (level, reach, aim, patience, ...: own_mission.c has them for its pilots) */
    static const struct { u8 level, reach; s16 v[6]; } k_skill[4] = {
        { 0, 2, { 55, 1550, 0, 280, 600, 360 } }, { 1, 4, { 80, 1300, 0, 200, 900, 330 } },
        { 2, 6, { 130, 800, 0, 100, 1400, 250 } }, { 3, 7, { 180, 300, 0, 60, 1800, 150 } } };
    const u32 skill = how->skill & 3u;
    u8 def[ROW], hit[HIT], arms[ARMS], mind[MIND];
    memcpy(def, m->def, ROW);
    def[0] = how->side; def[1] = (u8)is.type; def[2] = is.number;
    memcpy(def + 4, how->at, 12);
    memset(def + 16, 0, 12);
    memcpy(def + 22, &how->turn, 2);
    def[28] = 0; def[29] = def[30] = 255;
    def[34] = m->has & 2 ? 0 : 255; def[35] = m->has & 4 ? 0 : 255;
    memset(def + 36, 255, 8); def[36] = 0;
    memcpy(hit, m->hit, HIT);
    u32 points = how->points ? (u32)how->points : hit[0] | (u32)hit[1] << 8;
    if (!points || points > 20000) points = 140;
    hit[0] = (u8)points; hit[1] = (u8)(points >> 8);
    hit[3] = how->pilot;
    hit[4] = 0; hit[5] = how->side == SIDE_ENEMY; hit[6] = 3; hit[7] = hit[8] = 1; hit[9] = hit[10] = 0;
    if (how->side == SIDE_ALLY) hit[14] = hit[15] = 255;        /* (friends in formation do not run into each other: as the story's) */
    memcpy(arms, m->arms, ARMS);
    arms[0] = k_skill[skill].level; arms[1] = k_skill[skill].reach;
    memcpy(arms + 12, k_skill[skill].v, 12);
    band(arms);
    memcpy(mind, m->mind, MIND);
    mind[0] = how->seeks != 255 ? 2 : how->side == SIDE_ALLY ? 4 : 1;
    mind[1] = how->seeks != 255 ? how->seeks : how->side == SIDE_ALLY ? 0 : 255;
    mind[2] = 255;
    memcpy(mind + 8, how->at, 12);
    memcpy(mind + 24, (const s32[2]){ 50000 * 4096, 40000 * 4096 }, 8);

    const u32 own = row(who);
    void put(u32 at, const void *from, u32 bytes) { memcpy(mem_ptr(own + at, bytes), from, bytes); }
    put(AT_ROW, def, ROW); put(AT_HIT, hit, HIT); put(AT_ARMS, arms, ARMS); put(AT_MORE, m->more, MORE); put(AT_MIND, mind, MIND);
    for (u32 k = 0; k < FLIGHT; k += 4) mem_w32(own + AT_FLIGHT + k, mem_r32(is.flight + k));
    if (how->side == SIDE_ALLY) mem_w32(own + AT_FLIGHT, 0);
    extra_record(i);
    if (def[34] == 255) mem_w32(mem_r32(G_SLOT_RECORDS) + 64 * i + 28, 0);
    if (def[35] == 255) mem_w32(mem_r32(G_SLOT_RECORDS) + 64 * i + 32, 0);
    air_unit_setup(i);
    air_activate(i);
    mem_w32(slot(i), mem_r32(slot(i)) | ASLEEP);
    return true;
}
