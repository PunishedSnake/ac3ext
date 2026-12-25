/*
 * logic/editor_screen.c - the Mission Builder's own page over the land
 * (editor_state.h, editor_kit.h): six tabs, lists with pictures, what is in
 * hand, the map, what each button does now.
 *
 * LAND and UNITS: groups at the left, their tiles or units with a picture each
 * at the right. TASK, SKY, RANDOM, FILE: columns of things to choose, with the
 * land still to be seen beside them, so that what is chosen shows at once.
 */
#include "logic/editor_state.h"
#include "logic/editor_kit.h"
#include "logic/mission_names.h"
#include "logic/photo.h"
#include "logic/port.h"
#include "tile_pages.h"

#include <stdlib.h>

enum { TILE_PLACES = 128 };
enum { L = 26, R = 614, TOP = 18, BODY = 50, FOOT = 418, END = 462, LIST_W = 184, GRID_X = L + LIST_W + 8, CELL = 63, ACROSS = 6, DOWN_ROWS = 5, PAGE = ACROSS * DOWN_ROWS };

static const char *const k_tab[TABS] = { "LAND", "UNITS", "TASK", "SKY", "RANDOM MAP", "FILE" };
static const char *const k_group[TILE_GROUPS] = { "SEA", "SHALLOWS", "COAST", "PLAINS", "FOREST", "HILLS", "MOUNTAINS", "RIVERS", "DESERT", "SNOW AND ICE", "CITY", "HIGH-RISES",
                                                  "INDUSTRY", "HARBOUR", "AIRFIELD", "ROADS AND BRIDGES", "FACILITIES", "UNDERGROUND" };
static const char *const k_unit_group[UNIT_GROUPS] = { "FIGHTERS", "ATTACKERS", "LARGE AIRCRAFT", "HELICOPTERS", "AIR DEFENCE", "SHIPS", "BUILDINGS" };
static const char *const k_side[UNIT_SIDES] = { "ALLY", "ENEMY", "NEUTRAL" };
static const u32 k_side_colour[UNIT_SIDES] = { EK_BLUE, EK_RED, EK_CREAM };
static const char *const k_order[UNIT_ORDERS] = { "PATROL", "ATTACK", "ESCORT", "HOLD" };
static const char *const k_armour[4] = { "WEAK", "NORMAL", "STRONG", "ACE" };
static const char *const k_goal[GOALS] = { "FREE FLIGHT", "DESTROY ALL ENEMIES", "DESTROY THE TARGETS", "DEFEND THE TARGETS", "SURVIVE", "REACH THE PLACE" };
static const char *const k_goal_says[GOALS] = { "NOBODY SAYS WHEN IT IS OVER.", "EVERY ENEMY OF EVERY WAVE.", "ONLY THE ENEMIES MARKED TGT.", "NO ALLY MARKED TGT MAY BE LOST UNTIL THE TIME IS UP.",
                                                "STAY IN THE AIR UNTIL THE TIME IS UP.", "BE AT THE MARKED PLACE IN TIME." };
static const u8 k_goals_shown[] = { GOAL_FREE, GOAL_ALL, GOAL_TARGETS, GOAL_DEFEND, GOAL_SURVIVE, GOAL_REACH };
static const char *const k_form[LAND_FORMS] = { "ISLANDS", "ONE ISLAND", "COAST", "BAY", "LAKES", "NO SEA" };
static const char *const k_waves[WAVES] = { "FROM THE START", "SECOND", "THIRD", "FOURTH", "FIFTH", "SIXTH" };

/* ---- names ---- */

const char *place_name(s32 record)
{
    const TileSetRecord *const r = record < 0 ? NULL : tile_set_record((u32)record);
    const u32 m = r ? r->missions[0] : 255;
    static const char *const k_late[] = { "EXPO CITY", "LAMBERT MOUNTAINS", "WHITE VALLEY", "COMONA ISLANDS", "NORTH POINT" };        /* (54 to 58: no names in the game's own list) */
    return ew(m < MISSION_NAMES ? k_missions[m].place : m >= 54 && m < 59 ? k_late[m - 54] : "UNKNOWN");
}
const char *place_hour(s32 record)
{
    static u8 s_hour[TILE_PLACES];            /* 1 night, 2 dusk, 3 day */
    static const char *const k_hour[3] = { "NIGHT", "DUSK", "DAY" };
    if (record < 0 || record >= TILE_PLACES) return "";
    if (!s_hour[record]) { u8 sky[SKY_BYTES]; s_hour[record] = map_sky((u32)record, sky) ? (u8)(1 + sky_light_of(sky)) : 3; }
    return ew(k_hour[s_hour[record] - 1]);
}
const char *kind_name(u8 kind)
{
    static char s_text[48];
    const TileKind *const k = land_kind(kind);
    if (!k) return "";
    const s32 high = (g_map.level - (k->high + g_map.level - tile_set_record((u32)g_map.set[kind >> 4].record)->level));
    if (k->group == TG_SEA || high < 20) snprintf(s_text, sizeof s_text, "%s", ew(k_group[k->group]));
    else snprintf(s_text, sizeof s_text, "%s %d M", ew(k_group[k->group]), (int)high);
    return s_text;
}
/* which side of a tile the water is on, from its corners: "NW"; "" */
static const char *water_side(const u8 c[4])
{
    static const char *const k_way[9] = { "SW", "S", "SE", "W", "", "E", "NW", "N", "NE" };
    s32 x = 0, z = 0, wet = 0;
    for (u32 k = 0; k < 4; ++k) {
        const TileKind *const kind = land_kind(c[k]);
        if (!kind || kind->group != TG_SEA) continue;
        ++wet; x += k & 1 ? 1 : -1; z += k & 2 ? 1 : -1;
    }
    if (!wet || wet == 4) return "";
    if (wet == 2 && x && z) return "";
    return k_way[(z > 0 ? 2 : z < 0 ? 0 : 1) * 3 + (x > 0 ? 2 : x < 0 ? 0 : 1)];
}
void tile_name(u32 tile, char *to, u32 size)
{
    u8 corner[4];
    const MadeTile m = map_recipe(tile);
    const u32 base = m.what ? m.a : tile, group = map_note(tile, corner);
    const s32 set = map_tile_set(base);
    if (set < 0 || group >= TILE_GROUPS) { snprintf(to, size, "?"); return; }
    u32 n = 1;                                      /* the how many-th of its group there */
    const TileGuide *const g = g_map.set[set].guide;
    for (u32 k = g_map.set[set].first; k < base; ++k) n += g->note[k - g_map.set[set].first].group == g->note[base - g_map.set[set].first].group;
    const char *const way = water_side(corner);
    snprintf(to, size, "%s %s%s%s %u", place_name(g_map.set[set].record), ew(k_group[group]), way[0] ? " " : "", way, (unsigned)n);
}

/* ---- the lists with pictures ---- */

enum { IT_NOTHING, IT_KIND, IT_STAMP, IT_TILE, IT_PLACE, IT_UNIT, IT_PLACED };
typedef struct { u8 what, set; u16 value; } Item;
static Item s_item[MAP_TILES + 8];
static u32 s_items;
typedef struct { u8 what, group; u16 count; } Group;      /* what: which list */
static Group s_group[TILE_GROUPS + 4];
static u32 s_groups;
static struct { s32 group, item, from; bool grid; } s_at[2];              /* LAND, UNITS */
static s16 s_only = -1;                             /* LAND: one place's only; -1: all of the map's */
static u32 s_shown;                                 /* pictures of the page that are drawn */
static s32 s_row[TABS + 1], s_column[TABS + 1];     /* the other tabs; the last: a unit's sheet */
static bool s_help;

static int by_use(const void *a, const void *b)
{
    const Item *const x = a, *const y = b;
    if (x->set != y->set) return (int)x->set - y->set;
    const TileGuide *const g = g_map.set[x->set].guide;
    const u32 p = g->note[x->value - g_map.set[x->set].first].often, q = g->note[y->value - g_map.set[y->set].first].often;
    return p != q ? (int)q - (int)p : (int)x->value - y->value;
}
static u32 lists_make(Group *to)
{
    u32 n = 0;
    if (g_editor.tab == TAB_LAND) {
        u8 kinds[64];
        u16 count[TILE_GROUPS] = { 0 };
        u32 stamps = 0, grounds = 0;
        const u32 many = land_kinds(kinds, 64);
        for (u32 k = 0; k < many; ++k) grounds += s_only < 0 || kinds[k] >> 4 == s_only;
        for (u32 set = 0; set < g_map.nsets; ++set) {
            if (s_only >= 0 && s_only != (s32)set) continue;
            stamps += g_map.set[set].guide->stamps;
            for (u32 t = 0; t < g_map.set[set].count; ++t) if (g_map.set[set].tiles[t].quads) ++count[g_map.set[set].guide->note[t].group];
        }
        to[n++] = (Group){ IT_KIND, 0, (u16)grounds };
        to[n++] = (Group){ IT_STAMP, 0, (u16)stamps };
        for (u32 g = 0; g < TILE_GROUPS; ++g) if (count[g]) to[n++] = (Group){ IT_TILE, (u8)g, count[g] };
        to[n++] = (Group){ IT_PLACE, 0, (u16)tile_library() };
    } else {
        u16 count[UNIT_GROUPS] = { 0 };
        u32 placed = 0;
        for (u32 k = 0; k < unit_models(); ++k) ++count[unit_group(k)];
        for (u32 k = 0; k < OWN_UNITS; ++k) placed += g_own_mission.unit[k].kind != 255;
        for (u32 g = 0; g < UNIT_GROUPS; ++g) if (count[g]) to[n++] = (Group){ IT_UNIT, (u8)g, count[g] };
        to[n++] = (Group){ IT_PLACED, 0, (u16)placed };
    }
    return n;
}
static void items_make(void)
{
    s32 *const at = &s_at[g_editor.tab].group;
    s_groups = lists_make(s_group);
    *at = AC3_CLAMP(*at, 0, (s32)s_groups - 1);
    const Group g = s_group[*at];
    s_items = s_shown = 0;
    if (g.what == IT_KIND) {
        u8 kinds[64];
        const u32 many = land_kinds(kinds, 64);
        for (u32 k = 0; k < many; ++k) if (s_only < 0 || kinds[k] >> 4 == s_only) s_item[s_items++] = (Item){ IT_KIND, (u8)(kinds[k] >> 4), kinds[k] };
    }
    for (u32 set = 0; set < g_map.nsets && (g.what == IT_STAMP || g.what == IT_TILE); ++set) {
        if (s_only >= 0 && s_only != (s32)set) continue;
        if (g.what == IT_STAMP) for (u32 k = 0; k < g_map.set[set].guide->stamps; ++k) s_item[s_items++] = (Item){ IT_STAMP, (u8)set, (u16)k };
        else for (u32 t = 0; t < g_map.set[set].count; ++t)
            if (g_map.set[set].tiles[t].quads && g_map.set[set].guide->note[t].group == g.group) s_item[s_items++] = (Item){ IT_TILE, (u8)set, (u16)(g_map.set[set].first + t) };
    }
    if (g.what == IT_TILE) qsort(s_item, s_items, sizeof *s_item, by_use);
    if (g.what == IT_PLACE) for (u32 k = 0; k < tile_library(); ++k) s_item[s_items++] = (Item){ IT_PLACE, 0, (u16)k };
    if (g.what == IT_UNIT) for (u32 k = 0; k < unit_models(); ++k) if (unit_group(k) == g.group) s_item[s_items++] = (Item){ IT_UNIT, 0, (u16)k };
    if (g.what == IT_PLACED) for (u32 k = 0; k < OWN_UNITS; ++k) if (g_own_mission.unit[k].kind != 255) s_item[s_items++] = (Item){ IT_PLACED, 0, (u16)k };
    if (s_at[g_editor.tab].item >= (s32)s_items) s_at[g_editor.tab].item = 0;
}
static const char *group_name(const Group *g)
{
    static const char *const k_name[] = { "", "GROUND BRUSHES", "STRUCTURES", "", "ADD A PLACE", "", "ON THIS MAP" };
    return ew(g->what == IT_TILE ? k_group[g->group] : g->what == IT_UNIT ? k_unit_group[g->group] : k_name[g->what]);
}
static void item_name(const Item *i, char *to, u32 size)
{
    to[0] = 0;
    if (i->what == IT_KIND) snprintf(to, size, "%s  %s", kind_name((u8)i->value), place_name(g_map.set[i->set].record));
    if (i->what == IT_STAMP) {
        const TileStamp *const s = &g_map.set[i->set].guide->stamp[i->value];
        snprintf(to, size, "%s  %s  %ux%u", place_name(g_map.set[i->set].record), ew(k_group[s->group]), (unsigned)s->w, (unsigned)s->h);
    }
    if (i->what == IT_TILE) tile_name(i->value, to, size);
    if (i->what == IT_PLACE) snprintf(to, size, "%s  %s", place_name(i->value), place_hour(i->value));
    if (i->what == IT_UNIT) snprintf(to, size, "%s", unit_name(i->value));
    if (i->what == IT_PLACED) {
        const OwnUnit *const u = &g_own_mission.unit[i->value];
        const s32 m = unit_model_of(u->kind, u->type);
        snprintf(to, size, "%s  %s  %s", m >= 0 ? unit_name((u32)m) : "?", ew(k_side[u->side]), ew(k_order[u->order]));
    }
}
static void item_picture(u32 place, const Item *i)
{
    if (i->what == IT_KIND) shot_kind(place, (u8)i->value);
    if (i->what == IT_STAMP) shot_stamp(place, i->set, i->value);
    if (i->what == IT_TILE) shot_tile(place, i->value);
    if (i->what == IT_UNIT) shot_unit(place, i->value, SIDE_ENEMY);
    if (i->what == IT_PLACED) { const OwnUnit *const u = &g_own_mission.unit[i->value]; const s32 m = unit_model_of(u->kind, u->type); if (m >= 0) shot_unit(place, (u32)m, u->side); }
}
static bool as_text(void) { return s_group[s_at[g_editor.tab].group].what == IT_PLACE; }

static void to_the_map(void) { g_editor.panel = false; g_editor.sheet = -1; g_editor.blink = 0; }
static void choose(const Item *i)
{
    sound_play(SND_OK);
    if (i->what == IT_KIND) { editor_hand_kind((u8)i->value); to_the_map(); }
    if (i->what == IT_STAMP) { editor_hand_stamp(i->set, i->value); to_the_map(); }
    if (i->what == IT_TILE) { editor_hand_tile(i->value); to_the_map(); }
    if (i->what == IT_UNIT) { editor_hand_unit(i->value); to_the_map(); }
    if (i->what == IT_PLACED) {
        const OwnUnit *const u = &g_own_mission.unit[i->value];
        editor_look_at((float)u->x * 16, (float)u->z * 16);
        editor_drop_unit();
        to_the_map();
    }
    if (i->what == IT_PLACE) {
        for (u32 k = 0; k < g_map.nsets; ++k) if (g_map.set[k].record == i->value) { s_only = (s16)k; s_at[TAB_LAND].group = 0; items_make(); return; }
        g_editor.work = WORK_ADD; g_editor.work_on = (s16)i->value;
    }
}

static void lists_step(u16 pressed, u32 repeat)
{
    s32 *const group = &s_at[g_editor.tab].group, *const item = &s_at[g_editor.tab].item;
    bool *const grid = &s_at[g_editor.tab].grid;
    const s32 across = as_text() ? 1 : ACROSS, rows = as_text() ? 18 : DOWN_ROWS, page = across * rows, many = (s32)s_items;
    s32 other = 0;
    if (pressed & B_L2) other = -1;
    if (pressed & B_R2) other = 1;
    if (!*grid && (repeat & (UP | DOWN))) other = repeat & UP ? -1 : 1;
    if (other) {
        *group = (*group + other + (s32)s_groups) % (s32)s_groups;
        *item = 0;
        items_make();
        sound_play(SND_MOVE);
        return;
    }
    if (!*grid) {
        if (((repeat & RIGHT) || (pressed & B_CIRCLE)) && many) { *grid = true; sound_play(SND_MOVE); }
    } else if (repeat & 15u) {
        s32 to = *item;
        if (repeat & LEFT) { if (to % across == 0) { *grid = false; sound_play(SND_MOVE); return; } --to; }
        if (repeat & RIGHT) { if (across == 1) return; ++to; }
        if (repeat & UP) to -= across;
        if (repeat & DOWN) to = to + across >= many && to / across < (many - 1) / across ? many - 1 : to + across;
        if (to >= 0 && to < many && to != *item) {
            if (to / page != *item / page) s_shown = 0;
            *item = to;
            sound_play(SND_MOVE);
        }
    } else if ((pressed & B_CIRCLE) && *item < many) choose(&s_item[*item]);
    if (g_editor.tab == TAB_LAND && (pressed & B_SQUARE)) {         /* one place after another */
        s_only = (s16)(s_only + 1 >= g_map.nsets ? -1 : s_only + 1);
        items_make();
        sound_play(SND_SET);
    }
    if (g_editor.tab == TAB_UNITS && (pressed & B_SQUARE) && *grid && s_group[*group].what == IT_PLACED && *item < many) {
        g_editor.sheet = (s16)s_item[*item].value;
        sound_play(SND_OK);
    }
}

/* ---- the columns of the other tabs ---- */

enum { ROW_CHOICE, ROW_VALUE, ROW_DOES, ROW_SAYS };
typedef struct { char label[56], value[28]; u8 kind; bool on; } Row;
enum { ROWS_MOST = 18, SHEET = TABS };

static void row(Row *to, u32 *n, u32 kind, const char *label, const char *value, bool on)
{
    Row *const r = &to[(*n)++];
    snprintf(r->label, sizeof r->label, "%s", label);
    snprintf(r->value, sizeof r->value, "%s", value ? value : "");
    r->kind = (u8)kind; r->on = on;
}
static const char *number(s32 n, const char *unit) { static char s_text[24]; snprintf(s_text, sizeof s_text, "%d%s", (int)n, unit); return s_text; }
static const char *bar(u32 n) { static char s_text[12]; for (u32 k = 0; k < 10; ++k) s_text[k] = k < n ? '|' : '.'; s_text[10] = 0; return s_text; }

static u32 columns_of(u32 tab) { return tab == TAB_FILE || tab == SHEET ? 1 : 2; }
static u32 rows_of(u32 tab, u32 column, Row *to)
{
    u32 n = 0;
    const OwnGoal *const g = &g_own_mission.goal;
    if (tab == TAB_TASK && !column) for (u32 k = 0; k < AC3_COUNT(k_goals_shown); ++k) row(to, &n, ROW_CHOICE, ew(k_goal[k_goals_shown[k]]), "", g->kind == k_goals_shown[k]);
    if (tab == TAB_TASK && column) {
        row(to, &n, ROW_VALUE, ew(g->kind == GOAL_DEFEND || g->kind == GOAL_SURVIVE ? "FOR HOW LONG" : "TIME LIMIT"), g->minutes ? number(g->minutes, " MIN") : ew("NONE"), false);
        if (g->kind == GOAL_REACH) {
            row(to, &n, ROW_DOES, ew("THE PLACE IS HERE"), "", false);
            row(to, &n, ROW_VALUE, ew("HOW NEAR"), number(g->radius ? g->radius : 8, " KM"), false);
        }
        row(to, &n, ROW_DOES, ew("THE PLAYER STARTS HERE"), "", false);
        row(to, &n, ROW_VALUE, ew("START ALTITUDE"), number(feet_of(own_start_up()), " FT"), false);
    }
    if (tab == TAB_SKY && !column) for (u32 k = 0; k < SKY_TIMES; ++k) row(to, &n, ROW_CHOICE, ew(sky_time_name(k)), "", g_own_sky.time == k);
    if (tab == TAB_SKY && column) {
        for (u32 k = 0; k < WEATHER_KINDS; ++k) row(to, &n, ROW_CHOICE, ew(sky_weather_name(k)), "", (g_own_sky.weather & 15u) == k);
        row(to, &n, ROW_VALUE, ew("CLOUDS"), ew(g_own_sky.weather & SKY_CLOUDS ? "ON" : g_own_sky.weather & SKY_NO_CLOUDS ? "OFF" : "AS THE PLACE HAS IT"), false);
    }
    if (tab == TAB_RANDOM && !column) for (u32 k = 0; k < PRESETS; ++k) row(to, &n, ROW_CHOICE, ew(k_presets[k].name), "", g_editor.preset == k);
    if (tab == TAB_RANDOM && column) {
        const LandPlan *const p = &g_editor.plan;
        row(to, &n, ROW_VALUE, ew("SHAPE"), ew(k_form[p->form]), false);
        row(to, &n, ROW_VALUE, ew("HOW MUCH LAND"), bar(p->land), false);
        row(to, &n, ROW_VALUE, ew("HOW HIGH"), bar(p->height), false);
        row(to, &n, ROW_VALUE, ew("CITIES"), bar(p->city), false);
        row(to, &n, ROW_VALUE, ew("STRUCTURES"), bar(p->buildings), false);
        row(to, &n, ROW_VALUE, ew("NUMBER"), number((s32)(p->seed % 1000000), ""), false);
        row(to, &n, ROW_DOES, ew("ANOTHER NUMBER"), "", false);
        row(to, &n, ROW_DOES, ew("MAKE THE MAP"), "", false);
    }
    if (tab == TAB_FILE) {
        row(to, &n, ROW_DOES, ew("TEST FLIGHT"), "", false);
        row(to, &n, ROW_DOES, ew("SAVE"), g_editor.number ? number(g_editor.number, "") : ew("NEW"), false);
        row(to, &n, ROW_DOES, ew("SAVE AS A NEW MAP"), "", false);
        row(to, &n, ROW_VALUE, ew("BORDERS FIT BY THEMSELVES"), ew(g_editor.no_borders ? "OFF" : "ON"), false);
        row(to, &n, ROW_DOES, ew("ALL BUTTONS"), "", false);
        row(to, &n, ROW_DOES, ew("LEAVE THE BUILDER"), g_editor.changed ? ew("UNSAVED") : "", false);
    }
    if (tab == SHEET && g_editor.sheet >= 0) {
        const OwnUnit *const u = &g_own_mission.unit[g_editor.sheet];
        row(to, &n, ROW_VALUE, ew("SIDE"), ew(k_side[u->side]), false);
        row(to, &n, ROW_VALUE, ew("ORDER"), ew(k_order[u->order]), false);
        row(to, &n, ROW_VALUE, ew("STRENGTH"), ew(k_armour[u->armour & 3]), false);
        row(to, &n, ROW_VALUE, ew("ALTITUDE"), u->kind == UNIT_STANDS ? ew("ON THE GROUND") : number(feet_of(u->up), " FT"), false);
        row(to, &n, ROW_VALUE, ew("HEADING"), number(u->turn * 360 / 256, "\xC2\xB0"), false);
        row(to, &n, ROW_VALUE, ew("WAVE"), ew(k_waves[u->wave % WAVES]), false);
        row(to, &n, ROW_VALUE, ew("TARGET (TGT)"), ew(u->flags & UNIT_TARGET ? "YES" : "NO"), false);
        row(to, &n, ROW_DOES, ew("TAKE IT AWAY"), "", false);
        row(to, &n, ROW_DOES, ew("DONE"), "", false);
    }
    return n;
}
static void preset_plan(void)
{
    const Preset *const p = &k_presets[g_editor.preset];
    LandPlan *const q = &g_editor.plan;
    q->form = p->form; q->land = p->land; q->height = p->height; q->city = p->city; q->buildings = p->buildings;
}
static void step_u8(u8 *v, s32 by, s32 lo, s32 hi) { *v = (u8)AC3_CLAMP((s32)*v + by, lo, hi); }
/* by: 0 the button, else one more or less */
static void act(u32 tab, u32 column, s32 at, s32 by)
{
    OwnGoal *const g = &g_own_mission.goal;
    if (tab == TAB_TASK && !column && !by) { g->kind = k_goals_shown[at]; if (g->kind == GOAL_REACH && !g->x && !g->z) editor_task_here(); if ((g->kind == GOAL_DEFEND || g->kind == GOAL_SURVIVE) && !g->minutes) g->minutes = 5; g_editor.changed = true; }
    if (tab == TAB_TASK && column) {
        if (at == 0) step_u8(&g->minutes, by ? by : 1, g->kind == GOAL_DEFEND || g->kind == GOAL_SURVIVE ? 1 : 0, 30);
        if (g->kind != GOAL_REACH && at) at += 2;
        if (at == 1 && !by) { editor_task_here(); editor_tell("THE PLACE IS HERE"); }
        if (at == 2) { if (!g->radius) g->radius = 8; step_u8(&g->radius, by ? by : 1, 2, 60); }
        if (at == 3 && !by) { editor_start_here(); editor_tell("THE PLAYER STARTS HERE"); }
        if (at == 4) g->start_up = feet_step(own_start_up(), by ? by : 1);
        g_editor.changed = true;
    }
    if (tab == TAB_SKY && !column && !by) { g_own_sky.time = (u8)at; editor_sky(); }
    if (tab == TAB_SKY && column) {
        u8 *const w = &g_own_sky.weather;
        if (at < WEATHER_KINDS) { if (by) return; *w = (u8)((*w & 0xC0u) | (u32)at); }
        else { const u32 is = *w & SKY_CLOUDS ? 1 : *w & SKY_NO_CLOUDS ? 2 : 0, to = (is + (by < 0 ? 2 : 1)) % 3; *w = (u8)((*w & 15u) | (to == 1 ? SKY_CLOUDS : to == 2 ? SKY_NO_CLOUDS : 0)); }
        editor_sky();
    }
    if (tab == TAB_RANDOM && !column && !by) { g_editor.preset = (u8)at; preset_plan(); s_column[TAB_RANDOM] = 1; s_row[TAB_RANDOM] = 7; }
    if (tab == TAB_RANDOM && column) {
        LandPlan *const p = &g_editor.plan;
        const s32 d = by ? by : 1;
        if (at == 0) p->form = (u8)((p->form + (d < 0 ? LAND_FORMS - 1 : 1)) % LAND_FORMS);
        if (at == 1) step_u8(&p->land, d, 1, 10);
        if (at == 2) step_u8(&p->height, d, 0, 10);
        if (at == 3) step_u8(&p->city, d, 0, 10);
        if (at == 4) step_u8(&p->buildings, d, 0, 10);
        if (at == 5) p->seed = (p->seed % 1000000 + (u32)(1000000 + d)) % 1000000;
        if (at == 6 && !by) p->seed = (p->seed * 1103515245u + 12345u) % 1000000;
        if (at == 7 && !by) g_editor.work = WORK_RANDOM;
    }
    static bool s_sure;
    if (tab == TAB_FILE) {
        const bool sure = s_sure;
        s_sure = false;
        if (at == 0 && !by) { editor_test_flight(); return; }
        if (at == 1 && !by) g_editor.work = WORK_SAVE;
        if (at == 2 && !by) g_editor.work = WORK_SAVE_NEW;
        if (at == 3) g_editor.no_borders = !g_editor.no_borders;
        if (at == 4 && !by) s_help = true;
        if (at == 5 && !by) {
            if (g_editor.changed && !sure) { s_sure = true; editor_tell("NOT SAVED. ONCE MORE TO LEAVE"); }
            else { editor_leave(); g_editor.open = false; screen_close(); return; }
        }
    }
    if (tab == SHEET && g_editor.sheet >= 0) {
        OwnUnit *const u = &g_own_mission.unit[g_editor.sheet];
        const s32 d = by ? by : 1;
        if (at == 0) u->side = (u8)((u->side + (d < 0 ? UNIT_SIDES - 1 : 1)) % UNIT_SIDES);
        if (at == 1) u->order = (u8)((u->order + (d < 0 ? UNIT_ORDERS - 1 : 1)) % UNIT_ORDERS);
        if (at == 2) u->armour = (u8)((u->armour + (d < 0 ? 3 : 1)) & 3);
        if (at == 3 && u->kind != UNIT_STANDS) u->up = feet_step(u->up, d);
        if (at == 4) u->turn = (u8)(u->turn + d * 8);
        if (at == 5) u->wave = (u8)((u->wave + (d < 0 ? WAVES - 1 : 1)) % WAVES);
        if (at == 6) u->flags ^= UNIT_TARGET;
        if (at == 7 && !by) { u->kind = 255; editor_unit_changed(g_editor.sheet); to_the_map(); return; }
        if (at == 8 && !by) { to_the_map(); return; }
        editor_unit_changed(g_editor.sheet);
    }
}
static void columns_step(u32 tab, u16 pressed, u32 repeat)
{
    Row rows[ROWS_MOST];
    s32 *const at = &s_row[tab], *const column = &s_column[tab];
    u32 n = rows_of(tab, (u32)*column, rows);
    *at = AC3_CLAMP(*at, 0, (s32)n - 1);
    if (repeat & (UP | DOWN)) { *at = (*at + ((repeat & UP) ? (s32)n - 1 : 1)) % (s32)n; sound_play(SND_MOVE); return; }
    const Row *const r = &rows[*at];
    if (repeat & (LEFT | RIGHT)) {
        const s32 by = repeat & LEFT ? -1 : 1;
        if (r->kind == ROW_VALUE) { act(tab, (u32)*column, *at, by); sound_play(SND_SET); return; }
        const s32 to = *column + by;
        if (to >= 0 && to < (s32)columns_of(tab)) { *column = to; n = rows_of(tab, (u32)to, rows); *at = AC3_MIN(*at, (s32)n - 1); sound_play(SND_MOVE); }
        return;
    }
    if ((pressed & B_SQUARE) && columns_of(tab) > 1) { *column ^= 1; *at = 0; sound_play(SND_MOVE); return; }
    if (pressed & B_CIRCLE) { act(tab, (u32)*column, *at, 0); sound_play(SND_OK); }
}

/* ---- */

void screen_open(void) { s_shown = 0; s_only = -1; s_help = false; items_make(); }
void screen_close(void) { ek_close(); s_help = false; }

void screen_step(u16 pressed, u16 held, u32 repeat)
{
    (void)held;
    static s32 s_was = -1;
    static u32 s_sets, s_left;
    if (s_help) { if (pressed) { s_help = false; sound_play(SND_BACK); } return; }
    /* the left stick goes through lists as well */
    u32 stick = 0;
    if (g_pad_sticks[1] < 48) stick = UP; else if (g_pad_sticks[1] > 208) stick = DOWN;
    else if (g_pad_sticks[0] < 48) stick = LEFT; else if (g_pad_sticks[0] > 208) stick = RIGHT;
    static u32 s_stick, s_held;
    if (stick != s_stick) { s_stick = stick; s_held = 0; repeat |= stick; }
    else if (stick && ++s_held > 9 && s_held % 3 == 0) repeat |= stick;
    if (g_editor.sheet >= 0) {
        if (pressed & (B_CROSS | B_TRIANGLE | B_START)) { to_the_map(); sound_play(SND_BACK); return; }
        columns_step(SHEET, pressed, repeat);
        return;
    }
    if (pressed & (B_L1 | B_R1)) {
        g_editor.tab = (u8)((g_editor.tab + ((pressed & B_R1) ? 1 : TABS - 1)) % TABS);
        sound_play(SND_SET);
    }
    if (pressed & (B_CROSS | B_TRIANGLE | B_START)) {
        to_the_map();
        sound_play(SND_BACK);
        return;
    }
    if (pressed & B_SELECT) { s_help = true; sound_play(SND_OK); return; }
    if (g_editor.tab > TAB_UNITS) { s_was = -1; columns_step(g_editor.tab, pressed, repeat); return; }
    u32 left = 0;
    for (u32 k = 0; k < OWN_UNITS; ++k) left += g_own_mission.unit[k].kind != 255;
    if (s_was != g_editor.tab || s_sets != g_map.born * 16 + g_map.nsets || left != s_left) {
        if (s_sets != g_map.born * 16 + g_map.nsets) { if (s_was == TAB_LAND && g_map.nsets > 1) { s_only = (s16)(g_map.nsets - 1); s_at[TAB_LAND].group = 0; } else s_only = -1; }
        s_was = g_editor.tab; s_sets = g_map.born * 16 + g_map.nsets; s_left = left;
        items_make();
    }
    lists_step(pressed, repeat);
}

/* ---- drawing ---- */

bool screen_point(float x, float y, float z, float *to)
{
    const float turn = g_editor.map.turn * (float)M_PI / 2048, tilt = editor_tilt() * (float)M_PI / 2048;
    const float sn = sinf(turn), cs = cosf(turn), st = sinf(tilt), ct = cosf(tilt);
    const float d[3] = { x - (float)g_editor_eye[0] / 4096, y - (float)g_editor_eye[1] / 4096, z - (float)g_editor_eye[2] / 4096 };
    const float on = d[0] * sn + d[2] * cs, away = on * ct + d[1] * st;
    if (away < 60) return false;
    const float k = 592 / away;
    to[0] = 320 + (d[0] * cs - d[2] * sn) * k * (float)g_view_squeeze / 65536;
    to[1] = 240 + (d[1] * ct - on * st) * k;
    to[2] = away;
    return true;
}
float screen_ground(float x, float z)
{
    GUEST_FRAME(f, 0x20);
    const u32 at = FRAME_AT(f, 0x10);
    mem_w32(at, (u32)(s32)(x * 4096)); mem_w32(at + 4, 0xF0000000u); mem_w32(at + 8, (u32)(s32)(z * 4096));
    return (float)(ground_height(at, 0, 0) >> 12);
}
static void line_at(const float a[3], const float b[3], u32 rgb, u32 much)
{
    float p[3], q[3];
    bool there = screen_point(a[0], a[1], a[2], p), also = screen_point(b[0], b[1], b[2], q);
    if (!there && !also) return;
    if (!there || !also) {                          /* one end is behind the eye: as much of it as is not */
        float in[3], out[3];
        memcpy(in, there ? a : b, sizeof in); memcpy(out, there ? b : a, sizeof out);
        for (u32 k = 0; k < 7; ++k) {
            const float half[3] = { (in[0] + out[0]) / 2, (in[1] + out[1]) / 2, (in[2] + out[2]) / 2 };
            float at[3];
            const bool seen = screen_point(half[0], half[1], half[2], at);
            memcpy(seen ? in : out, half, sizeof half);
            if (seen) memcpy(there ? q : p, at, sizeof at);
            there |= seen; also |= seen;
        }
        if (!there || !also) return;
    }
    { ek_line(p[0], p[1], q[0], q[1], rgb, much); ek_line(p[0], p[1] + 1, q[0], q[1] + 1, rgb, much); }
}
/* a line along the ground */
static void on_ground(float x0, float z0, float x1, float z1, u32 rgb)
{
    const float length = sqrtf((x1 - x0) * (x1 - x0) + (z1 - z0) * (z1 - z0));
    const u32 n = AC3_CLAMP((s32)(length / 700), 1, 24);
    float a[3] = { x0, screen_ground(x0, z0) - 16, z0 };
    for (u32 k = 1; k <= n; ++k) {
        const float t = (float)k / (float)n, x = x0 + (x1 - x0) * t, z = z0 + (z1 - z0) * t;
        const float b[3] = { x, screen_ground(x, z) - 16, z };
        line_at(a, b, rgb, 110);
        memcpy(a, b, sizeof a);
    }
}
static void ring(float x, float z, float r, u32 rgb)
{
    for (u32 k = 0; k < 20; ++k) {
        const float a = (float)k * 0.314159f, b = a + 0.314159f;
        on_ground(x + r * sinf(a), z + r * cosf(a), x + r * sinf(b), z + r * cosf(b), rgb);
    }
}
static void cursor_draw(void)
{
    const u32 rgb = g_editor.hand_is == HAND_KIND ? EK_GREEN : EK_ORANGE;
    const float x = g_editor.map.x, z = g_editor.map.z;
    if (g_editor.hand_is == HAND_KIND && g_editor.tab != TAB_UNITS) {
        const float cx = floorf(x / TILE + 0.5f) * TILE, cz = floorf(z / TILE + 0.5f) * TILE, r = ((float)(editor_size() - 1) * 0.5f + 0.5f) * TILE;
        ring(cx, cz, r, rgb);
        return;
    }
    if (g_editor.hand_is == HAND_UNIT || g_editor.tab == TAB_UNITS) {
        const float r = g_editor.map.far * 0.03f;
        on_ground(x - r, z, x + r, z, EK_CREAM); on_ground(x, z - r, x, z + r, EK_CREAM);
        return;
    }
    const bool one = g_editor.hand.w * g_editor.hand.h == 1 || g_editor.hand.sea;
    const s32 w = one ? (s32)editor_size() : g_editor.hand.w, h = one ? (s32)editor_size() : g_editor.hand.h;
    const float x0 = (floorf(x / TILE) - (float)((w - 1) / 2)) * TILE, z0 = (floorf(z / TILE) - (float)((h - 1) / 2)) * TILE, x1 = x0 + (float)w * TILE, z1 = z0 + (float)h * TILE;
    on_ground(x0, z0, x1, z0, rgb); on_ground(x1, z0, x1, z1, rgb); on_ground(x1, z1, x0, z1, rgb); on_ground(x0, z1, x0, z0, rgb);
}
/* four corners round a thing */
static void corners(s32 x, s32 y, s32 half, u32 rgb)
{
    const s32 arm = half / 3 + 3;
    for (u32 k = 0; k < 4; ++k) {
        const s32 cx = k & 1 ? x + half : x - half, cy = k & 2 ? y + half : y - half;
        ek_box(k & 1 ? cx - arm : cx, cy, arm + 1, 1, rgb, 128);
        ek_box(cx, k & 2 ? cy - arm : cy, 1, arm + 1, rgb, 128);
    }
}
static void unit_draw(const OwnUnit *u, float x, float z, bool chosen)
{
    const u32 rgb = k_side_colour[u->side];
    const s32 m = unit_model_of(u->kind, u->type);
    const UnitModel *const model = m >= 0 ? unit_model((u32)m) : NULL;
    const float ground = screen_ground(x, z), y = u->kind == UNIT_STANDS ? ground : (float)-u->up * 4, a = (float)u->turn * 0.0245437f, wide = !model ? 100 : u->kind == UNIT_STANDS ? (float)model->radius : (float)model->radius / 4;    /* (an aircraft's model is in quarters) */
    float p[3];
    if (u->kind != UNIT_STANDS) line_at((float[3]){ x, y, z }, (float[3]){ x, ground, z }, rgb, 70);
    if (!screen_point(x, y, z, p) || p[0] < -40 || p[0] > 680 || p[1] < -40 || p[1] > 480) return;
    /* round it as large as it looks, and which way it goes: an arrow ahead of it, at its height */
    const s32 half = AC3_CLAMP((s32)(wide * 592 / p[2]) + 5, 8, 90);
    const float unit = p[2] / 592, r = 7 * unit, on = ((float)half + 9) * unit * 1.2f;
    const float nose[3] = { x + sinf(a) * (on + 2 * r), y, z + cosf(a) * (on + 2 * r) }, tx = x + sinf(a) * on, tz = z + cosf(a) * on;
    float n[3], l[3], q[3];
    if (screen_point(nose[0], nose[1], nose[2], n) && screen_point(tx + cosf(a) * r, y, tz - sinf(a) * r, l) && screen_point(tx - cosf(a) * r, y, tz + sinf(a) * r, q))
        ek_triangle((const float[3][2]){ { n[0], n[1] }, { l[0], l[1] }, { q[0], q[1] } }, rgb, chosen ? 128 : 80);
    corners((s32)p[0], (s32)p[1], half, chosen ? EK_CREAM : rgb);
    if (!chosen && p[2] > 45000) return;
    char text[64];
    snprintf(text, sizeof text, "%s%s", m >= 0 ? unit_name((u32)m) : "?", u->flags & UNIT_TARGET ? "  TGT" : "");
    ek_say(EF_TEXT, (s32)p[0] + half + 7, (s32)p[1] - 5, 0, text, rgb);
    if (chosen) {
        snprintf(text, sizeof text, "%s  %s", ew(k_order[u->order]), ew(k_armour[u->armour & 3]));
        if (u->kind != UNIT_STANDS) snprintf(text + strlen(text), sizeof text - strlen(text), "  %d FT", feet_of(u->up));
        ek_say(EF_TEXT, (s32)p[0] + half + 7, (s32)p[1] + 10, 0, text, EK_CREAM);
    }
}
/* where the player begins, and which way */
static void start_draw(void)
{
    const OwnGoal *const g = &g_own_mission.goal;
    const float x = (float)g->start_x * 16, z = (float)g->start_z * 16, ground = screen_ground(x, z), y = fminf((float)own_start_up() * -4, ground - 300);
    const float a = (float)g->start_turn * 0.0245437f, r = 500;
    float n[3], l[3], q[3];
    line_at((float[3]){ x, y, z }, (float[3]){ x, ground, z }, EK_CREAM, 90);
    if (!screen_point(x + sinf(a) * r, y, z + cosf(a) * r, n) || !screen_point(x + sinf(a + 2.5f) * r, y, z + cosf(a + 2.5f) * r, l) || !screen_point(x + sinf(a - 2.5f) * r, y, z + cosf(a - 2.5f) * r, q)) return;
    ek_triangle((const float[3][2]){ { n[0], n[1] }, { l[0], l[1] }, { q[0], q[1] } }, EK_CREAM, 100);
    ek_say(EF_TEXT, (s32)fmaxf(l[0], fmaxf(q[0], n[0])) + 6, (s32)n[1], 0, ew("PLAYER"), EK_CREAM);
}
static void plan_draw(void)
{
    enum { SIZE = 116 };
    const s32 x = R - SIZE, y = TOP;
    ek_box(x - 2, y - 2, SIZE + 4, SIZE + 4, EK_BLACK, 120);
    shot_map_draw(x, y, SIZE);
    const float k = (float)SIZE / (256 * TILE), cx = (float)x + SIZE / 2 + g_editor.map.x * k, cy = (float)y + SIZE / 2 - g_editor.map.z * k, a = g_editor.map.turn * (float)M_PI / 2048;
    for (u32 i = 0; i < OWN_UNITS; ++i) {
        const OwnUnit *const u = &g_own_mission.unit[i];
        if (u->kind != 255) ek_box(x + SIZE / 2 + (s32)((float)u->x * 16 * k) - 1, y + SIZE / 2 - (s32)((float)u->z * 16 * k) - 1, 3, 3, k_side_colour[u->side], 128);
    }
    if (g_own_mission.goal.start == 1) ek_box(x + SIZE / 2 + (s32)((float)g_own_mission.goal.start_x * 16 * k) - 2, y + SIZE / 2 - (s32)((float)g_own_mission.goal.start_z * 16 * k) - 2, 5, 5, EK_CREAM, 128);
    if (g_own_mission.goal.kind == GOAL_REACH) ek_frame(x + SIZE / 2 + (s32)((float)g_own_mission.goal.x * 16 * k) - 3, y + SIZE / 2 - (s32)((float)g_own_mission.goal.z * 16 * k) - 3, 7, 7, EK_GREEN);
    ek_triangle((const float[3][2]){ { cx + sinf(a) * 7, cy - cosf(a) * 7 }, { cx + sinf(a + 2.5f) * 6, cy - cosf(a + 2.5f) * 6 }, { cx + sinf(a - 2.5f) * 6, cy - cosf(a - 2.5f) * 6 } }, EK_ORANGE, 128);
    ek_frame(x - 2, y - 2, SIZE + 4, SIZE + 4, EK_GREY);
}
static void message_draw(void)
{
    const char *const say = g_editor.work ? ew("ONE MOMENT...") : g_editor.told ? g_editor.say : NULL;
    if (!say) return;
    const s32 w = ek_width(EF_HEAD, say) + 36;
    ek_box(320 - w / 2, 218, w, 34, EK_BLACK, 122); ek_frame(320 - w / 2, 218, w, 34, EK_ORANGE);
    ek_middle(EF_HEAD, 320 - w / 2, w, 235, say, EK_ORANGE);
}
static void tabs_draw(void)
{
    ek_box(0, 0, 640, TOP + 26, EK_BLACK, 112);
    ek_say(EF_TEXT, L, TOP + 11, 0, S_L1, EK_CREAM);
    s32 wide[TABS], all = 0;
    for (u32 k = 0; k < TABS; ++k) all += wide[k] = ek_width(EF_HEAD, ew(k_tab[k])) + 20;
    const s32 room = R - L - 48, gap = (room - all) / TABS;
    s32 x = L + 24;
    for (u32 k = 0; k < TABS; ++k) {
        const bool on = k == g_editor.tab;
        const s32 w = wide[k] + gap - 4;
        ek_box(x, TOP, w, 23, on ? EK_ORANGE : EK_DARK, on ? 128 : 100);
        ek_middle(EF_HEAD, x, w, TOP + 12, ew(k_tab[k]), on ? EK_BLACK : EK_CREAM);
        x += w + 4;
    }
    ek_right(EF_TEXT, R, TOP + 11, S_R1, EK_CREAM);
}
static void foot_draw(const char *title, const char *hints)
{
    ek_box(0, FOOT, 640, 480 - FOOT, EK_BLACK, 112);
    ek_box(L, FOOT, R - L, 1, EK_GREY, 90);
    ek_say(EF_HEAD, L, FOOT + 13, R - L, title, EK_ORANGE);
    ek_say(EF_TEXT, L, FOOT + 33, R - L, hints, EK_CREAM);
}
static void lists_draw(void)
{
    const s32 group = s_at[g_editor.tab].group, item = s_at[g_editor.tab].item;
    const bool grid = s_at[g_editor.tab].grid;
    char text[96];
    ek_panel(L, BODY, LIST_W, FOOT - BODY - 6, NULL);
    for (u32 k = 0; k < s_groups; ++k) {
        const s32 y = BODY + 3 + 17 * (s32)k;
        const bool on = (s32)k == group;
        if (on) ek_box(L + 2, y, LIST_W - 4, 16, grid ? EK_DARK : EK_ORANGE, 128);
        const u32 rgb = on ? (grid ? EK_ORANGE : EK_BLACK) : s_group[k].what == IT_TILE || s_group[k].what == IT_UNIT ? EK_CREAM : EK_GREEN;
        snprintf(text, sizeof text, "%u", (unsigned)s_group[k].count);
        ek_say(EF_TEXT, L + 8, y + 8, LIST_W - 50, group_name(&s_group[k]), rgb);
        ek_right(EF_TEXT, L + LIST_W - 7, y + 8, text, on && !grid ? EK_BLACK : EK_GREY);
    }
    const s32 w = R - GRID_X;
    ek_panel(GRID_X, BODY, w, FOOT - BODY - 6, NULL);
    /* its head: whose tiles, and which page */
    const bool words = as_text();
    const s32 page = words ? 18 : PAGE, pages = AC3_MAX(1, ((s32)s_items + page - 1) / page), at = item / page;
    if (g_editor.tab == TAB_LAND) snprintf(text, sizeof text, S_SQUARE " %s", s_only < 0 ? ew("ALL PLACES OF THIS MAP") : place_name(g_map.set[s_only].record));
    else snprintf(text, sizeof text, "%s", group_name(&s_group[group]));
    ek_say(EF_TEXT, GRID_X + 8, BODY + 12, w - 80, text, EK_ORANGE);
    snprintf(text, sizeof text, "%d/%d", (int)at + 1, (int)pages);
    ek_right(EF_TEXT, R - 8, BODY + 12, text, EK_GREY);
    for (s32 k = 0; k < page && at * page + k < (s32)s_items; ++k) {
        const Item *const i = &s_item[at * page + k];
        const bool on = grid && at * page + k == item;
        if (words) {
            const s32 y = BODY + 26 + 18 * k;
            bool here = false;
            for (u32 s = 0; s < g_map.nsets; ++s) here |= g_map.set[s].record == i->value;
            if (on) ek_box(GRID_X + 4, y, w - 8, 17, EK_ORANGE, 128);
            const TileSetRecord *const r = tile_set_record(i->value);
            snprintf(text, sizeof text, "M%02u", (unsigned)r->missions[0]);
            ek_say(EF_TEXT, GRID_X + 12, y + 9, 0, text, on ? EK_BLACK : EK_GREY);
            ek_say(EF_TEXT, GRID_X + 52, y + 9, 170, place_name(i->value), on ? EK_BLACK : EK_CREAM);
            ek_say(EF_TEXT, GRID_X + 236, y + 9, 60, place_hour(i->value), on ? EK_BLACK : EK_CREAM);
            if (here) ek_right(EF_TEXT, R - 12, y + 9, ew("IN USE"), on ? EK_BLACK : EK_GREEN);
            continue;
        }
        const s32 x = GRID_X + 8 + (CELL + 1) * (k % ACROSS), y = BODY + 25 + (CELL + 1) * (k / ACROSS);
        ek_box(x, y, CELL, CELL, on ? EK_DARK : 0x181814u, 118);
        if (k < (s32)s_shown) shot_draw((u32)k, x, y, CELL);
        if (i->what == IT_PLACED) ek_box(x, y + CELL - 4, CELL, 4, k_side_colour[g_own_mission.unit[i->value].side], 128);
        if (on) { ek_frame(x - 1, y - 1, CELL + 2, CELL + 2, EK_ORANGE); ek_frame(x - 2, y - 2, CELL + 4, CELL + 4, EK_ORANGE); }
    }
    /* a few of the page's pictures in each step */
    for (u32 k = 0; k < 2 && !words && s_shown < PAGE && at * page + (s32)s_shown < (s32)s_items; ++k, ++s_shown) item_picture(s_shown, &s_item[at * page + (s32)s_shown]);
    text[0] = 0;
    if (item < (s32)s_items) item_name(&s_item[item], text, sizeof text);
    foot_draw(grid ? text : group_name(&s_group[group]),
              ew(g_editor.tab == TAB_LAND ? S_PAD " CHOOSE  " S_L2 S_R2 " GROUP  " S_SQUARE " PLACE  " S_CIRCLE " TAKE  " S_CROSS " BACK  " S_SELECT " HELP"
                                          : S_PAD " CHOOSE  " S_L2 S_R2 " GROUP  " S_SQUARE " SETTINGS  " S_CIRCLE " TAKE  " S_CROSS " BACK  " S_SELECT " HELP"));
}
static void columns_draw(u32 tab)
{
    static const char *const k_title[TABS + 1][2] = { { 0 }, { 0 }, { "TASK", "SETTINGS" }, { "TIME OF DAY", "WEATHER" }, { "KIND OF LAND", "SETTINGS" }, { "FILE", 0 }, { 0 } };
    s32 x = L;
    char title[64] = "";
    for (u32 c = 0; c < columns_of(tab); ++c) {
        Row rows[ROWS_MOST];
        const u32 n = rows_of(tab, c, rows);
        const s32 w = columns_of(tab) == 1 ? 330 : c ? 262 : 214, high = 28 + 19 * (s32)n;
        if (tab == SHEET) { const OwnUnit *const u = &g_own_mission.unit[g_editor.sheet]; const s32 m = unit_model_of(u->kind, u->type); snprintf(title, sizeof title, "%s", m >= 0 ? unit_name((u32)m) : ""); }
        else snprintf(title, sizeof title, "%s", ew(k_title[tab][c]));
        ek_panel(x, BODY, w, high, title);
        for (u32 k = 0; k < n; ++k) {
            const s32 y = BODY + 25 + 19 * (s32)k;
            const bool on = (s32)c == s_column[tab] && (s32)k == s_row[tab];
            const u32 rgb = on ? EK_BLACK : EK_CREAM;
            if (on) ek_box(x + 3, y, w - 6, 18, EK_ORANGE, 128);
            if (rows[k].kind == ROW_CHOICE) {
                ek_frame(x + 11, y + 5, 9, 9, on ? EK_BLACK : EK_GREY);
                if (rows[k].on) ek_box(x + 13, y + 7, 5, 5, on ? EK_BLACK : EK_ORANGE, 128);
                ek_say(EF_TEXT, x + 28, y + 9, w - 38, rows[k].label, rgb);
                continue;
            }
            const s32 right = rows[k].value[0] ? AC3_MIN(130, ek_width(EF_TEXT, rows[k].value)) + (rows[k].kind == ROW_VALUE ? 26 : 0) : 0;
            ek_say(EF_TEXT, x + 11, y + 9, w - 26 - right, rows[k].label, rows[k].kind == ROW_DOES && !on ? EK_GREEN : rgb);
            if (!rows[k].value[0]) continue;
            const s32 vx = x + w - 10 - right + (rows[k].kind == ROW_VALUE ? 13 : 0);
            ek_say(EF_TEXT, vx, y + 9, 130, rows[k].value, on ? EK_BLACK : EK_ORANGE);
            if (rows[k].kind == ROW_VALUE) {
                const float yy = (float)y + 9, a = (float)vx - 5, b = (float)(x + w - 10) - 8;
                ek_triangle((const float[3][2]){ { a - 6, yy }, { a, yy - 5 }, { a, yy + 5 } }, on ? EK_BLACK : EK_GREY, 128);
                ek_triangle((const float[3][2]){ { b + 6, yy }, { b, yy - 5 }, { b, yy + 5 } }, on ? EK_BLACK : EK_GREY, 128);
            }
        }
        x += w + 8;
    }
    const char *says = "";
    if (tab == TAB_TASK) says = ew(k_goal_says[g_own_mission.goal.kind % GOALS]);
    else if (tab == TAB_RANDOM) says = ew("COASTS, SLOPES AND BORDERS FIT BY THEMSELVES. IT TAKES THE PLACE OF THE MAP.");
    else if (tab == TAB_SKY) says = ew("ANY LIGHT AND WEATHER OF THE GAME OVER ANY LAND.");
    else if (tab == TAB_FILE) { static char s_text[80]; snprintf(s_text, sizeof s_text, "%s %u/8   %s %u/2047   %u KB", ew("PLACES"), (unsigned)g_map.nsets, ew("TILES"), (unsigned)(g_map.ntiles - 1u + g_map.nmade), (unsigned)(g_map.used >> 10)); says = s_text; }
    else says = title;
    foot_draw(says, ew(S_PAD " CHOOSE  " S_CIRCLE " DO IT  " S_L1 S_R1 " TAB  " S_CROSS " BACK TO THE MAP  " S_SELECT " HELP"));
    if (tab == TAB_RANDOM) {                        /* the map as it is, under the settings */
        enum { SIZE = 164 };
        const s32 y = BODY + 28 + 19 * 8 + 8, mx = L + 214 + 8;
        ek_box(mx - 2, y - 2, SIZE + 4, SIZE + 4, EK_BLACK, 112);
        shot_map_draw(mx, y, SIZE);
        ek_frame(mx - 2, y - 2, SIZE + 4, SIZE + 4, EK_GREY);
    }
}
static void help_draw(void)
{
    static const char *const k_land[] = { S_LEFT " MOVE", S_RIGHT " LOOK ROUND", S_L2 S_R2 " FARTHER, NEARER", S_PAD " ONE SQUARE", S_CIRCLE " PUT DOWN (HOLD: PAINT)", S_SQUARE " TAKE FROM THE MAP",
                                          S_CROSS " UNDO", S_TRIANGLE " TILES AND TABS", S_L1 S_R1 " TURN THE PIECE", S_L3 " MIRROR IT", S_R3 " FROM ABOVE", S_SELECT " SIZE", S_START " FILE, TEST FLIGHT" };
    static const char *const k_units[] = { S_LEFT " MOVE", S_CIRCLE " PUT DOWN, PICK UP", S_SQUARE " SETTINGS", S_CROSS " TAKE AWAY", S_L1 S_R1 " HEADING", S_PAD " UP, DOWN: ALTITUDE", S_PAD " LEFT, RIGHT: SIDE",
                                           S_L3 " TARGET YES, NO", S_SELECT " ORDER", S_TRIANGLE " UNITS AND TABS" };
    ek_box(0, 0, 640, 480, EK_BLACK, 104);
    ek_panel(L + 6, 60, 282, 320, ew("LAND"));
    for (u32 k = 0; k < AC3_COUNT(k_land); ++k) ek_say(EF_TEXT, L + 20, 98 + 21 * (s32)k, 256, ew(k_land[k]), EK_CREAM);
    ek_panel(L + 300, 60, 282, 320, ew("UNITS"));
    for (u32 k = 0; k < AC3_COUNT(k_units); ++k) ek_say(EF_TEXT, L + 314, 98 + 21 * (s32)k, 256, ew(k_units[k]), EK_CREAM);
}
static void hand_draw(void)
{
    const bool units = g_editor.tab == TAB_UNITS || g_editor.hand_is == HAND_UNIT;
    ek_box(0, FOOT, 640, 480 - FOOT, EK_BLACK, 104);
    ek_box(L, FOOT, R - L, 1, EK_GREY, 90);
    s32 x = L;
    char text[96] = "";
    const s32 here = units && g_editor.hand_is != HAND_UNIT ? editor_unit_here() : -1;
    if (!units || g_editor.hand_is == HAND_UNIT) {
        ek_box(L, FOOT - 22, 60, 60, EK_BLACK, 128);
        shot_draw(SHOT_HAND, L, FOOT - 22, 60);
        ek_frame(L, FOOT - 22, 60, 60, g_editor.hand_is == HAND_UNIT ? k_side_colour[g_editor.unit.side] : EK_ORANGE);
        x += 70;
    }
    if (units && g_editor.hand_is != HAND_UNIT) {
        if (here >= 0) { const OwnUnit *const u = &g_own_mission.unit[here]; const s32 m = unit_model_of(u->kind, u->type); snprintf(text, sizeof text, "%s", m >= 0 ? unit_name((u32)m) : ""); }
        else snprintf(text, sizeof text, "%s", ew("NO UNIT HERE"));
    } else if (g_editor.hand_is == HAND_UNIT) {
        const OwnUnit *const u = &g_editor.unit;
        snprintf(text, sizeof text, "%s   %s  %s", g_editor.hand_name, ew(k_side[u->side]), ew(k_order[u->order]));
    } else {
        const u32 n = editor_size();
        const bool one = g_editor.hand_is == HAND_KIND || g_editor.hand.sea || g_editor.hand.w * g_editor.hand.h == 1;
        snprintf(text, sizeof text, one ? "%s   %ux%u" : "%s", g_editor.hand_name, (unsigned)n, (unsigned)n);
    }
    ek_say(EF_HEAD, x, FOOT + 13, R - x, text, units && here < 0 && g_editor.hand_is != HAND_UNIT ? EK_GREY : EK_ORANGE);
    const char *const k_hint = !units ? S_CIRCLE " PUT  " S_SQUARE " TAKE  " S_CROSS " UNDO  " S_L1 S_R1 " TURN  " S_L3 " MIRROR  " S_SELECT " SIZE  " S_TRIANGLE " TILES"
                               : g_editor.hand_is == HAND_UNIT ? S_CIRCLE " PUT  " S_L1 S_R1 " HEADING  " S_PAD " HEIGHT, SIDE  " S_SELECT " ORDER  " S_CROSS " DROP"
                                                               : S_CIRCLE " PICK UP  " S_SQUARE " SETTINGS  " S_CROSS " TAKE AWAY  " S_TRIANGLE " UNITS";
    ek_say(EF_TEXT, x, FOOT + 33, R - x, ew(k_hint), EK_CREAM);
    /* where one is */
    snprintf(text, sizeof text, "%s   X %d  Z %d", ew(k_tab[g_editor.tab == TAB_UNITS ? TAB_UNITS : TAB_LAND]), (int)floorf(g_editor.map.x / TILE) + 128, (int)floorf(g_editor.map.z / TILE) + 128);
    ek_box(L - 6, TOP - 2, ek_width(EF_TEXT, text) + 12, 20, EK_BLACK, 90);
    ek_say(EF_TEXT, L, TOP + 8, 0, text, EK_CREAM);
}

void screen_draw(void)
{
    if (!g_editor.open || !ek_begin()) return;
    const s32 here = g_editor.tab == TAB_UNITS && g_editor.hand_is != HAND_UNIT && !g_editor.panel ? editor_unit_here() : g_editor.sheet;
    const bool lists = g_editor.panel && g_editor.sheet < 0 && g_editor.tab <= TAB_UNITS;
    if (!lists) {
        for (s32 i = 0; i < OWN_UNITS; ++i) { const OwnUnit *const u = &g_own_mission.unit[i]; if (u->kind != 255) unit_draw(u, (float)u->x * 16, (float)u->z * 16, i == here); }
        if (g_own_mission.goal.kind == GOAL_REACH) ring((float)g_own_mission.goal.x * 16, (float)g_own_mission.goal.z * 16, (g_own_mission.goal.radius ? g_own_mission.goal.radius : 8) * 1000.0f, EK_GREEN);
        if (g_own_mission.goal.start == 1) start_draw();
        if (!g_editor.panel) { cursor_draw(); if (g_editor.hand_is == HAND_UNIT) unit_draw(&g_editor.unit, g_editor.map.x, g_editor.map.z, true); }
    }
    if (!g_editor.panel) { hand_draw(); plan_draw(); }
    else if (g_editor.sheet >= 0) columns_draw(SHEET);
    else {
        if (lists) { if (!s_groups) items_make(); lists_draw(); }
        else columns_draw(g_editor.tab);
        tabs_draw();
    }
    if (s_help) help_draw();
    message_draw();
    ek_end();
}
