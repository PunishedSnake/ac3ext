/*
 * logic/map_editor.c - the Mission Builder over its map (map_editor.h).
 *
 * The flight is paused and the editor has its picture: a camera over the
 * land, with something in hand (a piece of tiles, a kind of ground on a
 * brush, a unit), and a page of tabs beside it (editor_screen.c). What is
 * changed is the map itself (tile_sets.c): the grid the game draws, flies over
 * and shoots at. Ground is made to fit by land.c, units are the game's own
 * (own_mission.c), the time of day another mission's (own_sky.c).
 */
#include "logic/editor_state.h"
#include "logic/versus.h"
#include "logic/editor_kit.h"
#include "logic/free_flight.h"
#include "logic/hud_draw.h"
#include "logic/menu_words.h"
#include "logic/mission_names.h"
#include "logic/photo.h"
#include "logic/port.h"
#include "own_files.h"

#include <malloc.h>
#include <stdlib.h>
#include <time.h>

enum { NEAR = 2500, NEAR_UNIT = 500, FAR = 40000 };

static BuilderStart s_from;
static u16 s_sea[4];                /* the map's open sea: for an even and an odd x, in an even row, then in an odd one */
Editor g_editor;
#define s_ed g_editor
const u8 k_editor_size[8] = { 1, 2, 3, 4, 6, 8, 12, 16 };
static u16 s_buttons;

/* what lies under the tiles in hand */
static struct { u16 tile[PIECE * PIECE]; s16 x, z; u8 w, h; bool on; } s_under;

/* the last things put down, for UNDO: where, what was there, with which stroke */
enum { UNDO = 8192 };
static struct { u16 at, was; u32 stroke; } s_undo[UNDO];
static u32 s_undo_at, s_undo_n;

/* changed squares the far land has not been told of: it takes a few in a picture (far_mesh.c) */
enum { WAITING = 1024, AT_ONCE = 24 };
static u16 s_wait[WAITING];
static u32 s_wait_from, s_wait_n;
static bool s_radar;                /* its picture is to be made again */

void far_grid_changed(u32 x, u32 z);
void rt_log(const char *fmt, ...);

void editor_tell(const char *what) { snprintf(s_ed.say, sizeof s_ed.say, "%s", ew(what)); s_ed.told = 150; }
static const char *trouble_name(enum MapTrouble t)
{
    static const char *const k_name[] = { NULL, "NO TILES.BIN: BUILD AGAIN", "NOT ENOUGH MEMORY", "EIGHT PLACES ARE THE MOST", "NO ROOM FOR MORE TILES", "TILES.BIN CANNOT BE READ" };
    return k_name[t];
}

/* random maps: the place whose ground they have, and what is made of it */
const Preset k_presets[PRESETS] = {
    { "ISLANDS",        11, 0,  FORM_ISLANDS, 4, 5, 0, 6, false }, { "GREEN ISLANDS", 16, 0,  FORM_ISLANDS, 5, 5, 0, 6, false },
    { "OCEAN BASES",    30, 0,  FORM_ISLANDS, 2, 4, 0, 9, false }, { "COASTLINE",      1, 0,  FORM_COAST,   6, 6, 0, 4, false },
    { "COAST CITY",      1, 0,  FORM_BAY,     6, 4, 7, 7, false }, { "METROPOLIS",    15, 0,  FORM_BAY,     7, 4, 6, 9, false },
    { "NIGHT HARBOUR",   8, 0,  FORM_BAY,     6, 4, 7, 7, false }, { "ICE COAST",     10, 0,  FORM_COAST,   6, 5, 0, 6, false },
    { "TABLE MOUNTAINS", 28, 0, FORM_INLAND, 10, 5, 0, 7, false }, { "MOUNTAINS",      2, 0,  FORM_INLAND, 10, 5, 0, 5, true },
    { "RIVERLAND",       3, 0,  FORM_INLAND, 10, 5, 0, 5, true },  { "DESERT",        12, 0,  FORM_INLAND, 10, 5, 0, 5, true },
    { "DESERT COAST",   12, 11, FORM_COAST,   6, 5, 0, 5, true },
};

/* ---- the map to begin with ---- */

/* the set whose sea is the least to carry, for places without one */
static s32 sea_set(void)
{
    s32 best = -1;
    u32 size = ~0u;
    for (u32 k = 0; k < tile_library(); ++k) {
        const TileSetRecord *const r = tile_set_record(k);
        if (r->sea[0] && r->tiles_size + 0x8000u * r->pages < size) { best = (s32)k; size = r->tiles_size + 0x8000u * r->pages; }
    }
    return best;
}
static void find_sea(void)
{
    memset(s_sea, 0, sizeof s_sea);
    for (u32 set = 0; set < g_map.nsets; ++set) if (map_sea(set, s_sea)) return;
}
void editor_hand_sea(void)
{
    if (!s_sea[0]) { editor_hand_tile(1); return; }
    memset(&s_ed.hand, 0, sizeof s_ed.hand);
    memcpy(s_ed.hand.tile, s_sea, sizeof s_sea);
    s_ed.hand.w = s_ed.hand.h = 2; s_ed.hand.sea = true;
    s_ed.hand_is = HAND_TILES; s_ed.hand_tile = (s16)s_sea[0];
    snprintf(s_ed.hand_name, sizeof s_ed.hand_name, "%s", ew("SEA"));
    shot_tile(SHOT_HAND, s_sea[0]);
}

static void no_units(void) { memset(&g_own_mission, 0, sizeof g_own_mission); for (u32 k = 0; k < OWN_UNITS; ++k) g_own_mission.unit[k].kind = 255; }

static void lift(void);
static u8 *file_of(u32 *size);

/* What was left without being saved (the pause menu's LEAVE MISSION asks nobody)
 * stays in memory until another map is saved or left like that: the page has it
 * in its list as one that is KEPT. */
static u8 *s_kept;
static u32 s_kept_size;
static u8 s_mission;                /* the base mission, whose sky the map began with */

static bool file_read(s32 number, s32 where, MapFile *head, u16 *grid, bool more)
{
    u8 *const file = memalign(64, MAP_FILE_MOST);
    if (!file) return false;
    int got = 0;
    if (where != KEPT) got = own_read(MAP_FILE_NAME, (int)number, (int)where, file, MAP_FILE_MOST);
    else if (s_kept) memcpy(file, s_kept, (size_t)(got = (int)s_kept_size));
    bool ok = got > 0 && map_file_ok(file, (u32)got, head) && (!grid || map_file_grid(file, (u32)got, grid));
    MadeTile *const made = ok && more ? malloc(sizeof(MadeTile) * MADE_MOST) : NULL;
    if (made) {
        ok = map_file_more(file, (u32)got, made, g_own_mission.unit);
        /* made again in the same order they have the same numbers */
        for (u32 k = 0; ok && k < head->made; ++k) ok = map_made(made[k]) == MAP_TILES - 1u - k;
    }
    free(made);
    free(file);
    return ok;
}

static void sea_all_over(u32 set)
{
    u16 four[4];
    if (!map_sea(set, four)) return;
    u16 *const grid = map_grid();
    for (u32 z = 0; z < 256; ++z) for (u32 x = 0; x < 256; ++x) grid[256 * z + x] = four[(z & 1) * 2 + (x & 1)];
}

static enum MapTrouble compose(void)
{
    const s32 mission_set = s_from.set;
    enum MapTrouble t;
    no_units();
    own_mission_forget();
    g_own_sky = (OwnSky){ 0, 0 };
    if (s_from.from == FROM_FILE) {
        MapFile head;
        if (!file_read(s_from.number, s_from.where, &head, NULL, false)) return MAP_READ_ERROR;
        if ((t = map_begin(head.level)) != MAP_FINE) return t;
        for (u32 k = 0; k < head.sets; ++k) {
            const s32 record = tile_set_by_id(head.set_id[k]);
            if (record < 0 || tile_set_record((u32)record)->tiles != head.set_tiles[k]) return MAP_NO_LIBRARY;
            if ((t = map_add_set((u32)record)) != MAP_FINE) return t;
        }
        u16 *const grid = map_grid();
        if (!file_read(s_from.number, s_from.where, &head, grid, true)) return MAP_READ_ERROR;
        for (u32 i = 0; i < MAP_CELLS; ++i) if (!map_tile(grid[i])) grid[i] = 0;
        s_ed.map.x = (float)head.x; s_ed.map.z = (float)head.z; s_ed.map.turn = head.turn;
        if (s_from.where == KEPT) s_ed.changed = true;              /* (it still is not saved) */
        else { s_ed.number = s_from.number; s_ed.where = s_from.where; }
        memcpy(s_ed.name, head.name, sizeof s_ed.name);
        g_own_mission.goal = head.goal;
        g_own_sky = (OwnSky){ head.time, head.weather };
        return MAP_FINE;
    }
    const bool sea = s_from.from == FROM_SEA;
    if ((t = map_begin(sea ? 0 : MAP_LEVEL_OF_SET)) != MAP_FINE || (t = map_add_set((u32)mission_set)) != MAP_FINE) return t;
    if (!sea) return map_read_grid((u32)mission_set, 0, map_grid()) ? MAP_FINE : MAP_READ_ERROR;
    u16 four[4];
    if (!map_sea(0, four) && (t = map_add_set((u32)sea_set())) != MAP_FINE) return t;
    sea_all_over(g_map.nsets - 1u);
    return MAP_FINE;
}
static void fresh_map(void)         /* the sets or the whole grid are others */
{
    s_undo_n = s_wait_n = 0;
    s_under.on = false;
    s_radar = true;
    find_sea();
    land_learn();
    shots_clear();
}

/* the mission's pack is there (tile_sets.c, map_unpacked) */
static bool make(void)
{
    s_ed.map.x = s_ed.map.z = 0; s_ed.map.turn = 0;
    const enum MapTrouble t = compose();
    s_ed.trouble = trouble_name(t);
    if (t != MAP_FINE) return false;
    s_mission = (u8)mem_r16s(mem_r32(G_SCENE) + SC_MISSION);
    s_ed.map.tilt = 480; s_ed.map.far = 15000;
    s_ed.asked = !s_from.fly;      /* (the editor opens as soon as the flight has begun) */
    fresh_map();
    return true;
}

bool builder_start(const BuilderStart *how)
{
    versus_off();
    memset(&s_ed, 0, sizeof s_ed);
    s_ed.size = 1;
    s_ed.sheet = s_ed.carried = -1;
    s_ed.unit = (OwnUnit){ .kind = 255, .side = SIDE_ENEMY, .order = ORDER_ATTACK, .up = 600, .armour = 1 };
    s_from = *how;
    s32 set = how->set;
    if (!tile_library()) { s_ed.trouble = trouble_name(MAP_NO_LIBRARY); return false; }
    if (how->from == FROM_FILE) {
        MapFile head;
        if (!file_read(how->number, how->where, &head, NULL, false)) { s_ed.trouble = "THE MAP CANNOT BE READ"; return false; }
        for (u32 k = 0; k < head.sets; ++k)
            if (tile_set_by_id(head.set_id[k]) < 0) { s_ed.trouble = "ITS TILES ARE NOT IN TILES.BIN"; return false; }
        set = tile_set_by_id(head.set_id[0]);
        if (set >= 0 && tile_set_of_mission(head.mission) >= 0) set = tile_set_of_mission(head.mission);
    }
    const TileSetRecord *const r = set < 0 ? NULL : tile_set_record((u32)set);
    if (!r || r->missions[0] == 255 || !free_flight_start(r->missions[0], how->aircraft, FF_MUSIC_MISSION)) { s_ed.trouble = "THERE IS NO SUCH PLACE"; return false; }
    if (how->from != FROM_FILE) s_from.set = (s16)set;
    const Preset *const p = &k_presets[0];
    s_ed.plan = (LandPlan){ .seed = ((u32)clock() * 2654435761u >> 9) % 1000000, .form = p->form, .land = p->land, .height = p->height, .city = p->city, .buildings = p->buildings, .sea = -1 };
    s_ed.active = true;
    own_files_ready();
    map_ask(make);
    return true;
}
const char *builder_trouble(void) { return s_ed.trouble; }
bool builder_active(void) { return s_ed.active; }
bool builder_is_open(void) { return s_ed.open; }
/* the flight is there, the editor not yet: a second or so */
bool builder_opening(void) { return s_ed.active && s_ed.asked && !s_ed.open && g_map.on && mem_r32(mem_r32(G_WORLD) + 12) < 90; }

/* From the first picture on it is the editor's: nothing of the flight under it
 * is heard, neither while it opens nor in it (sound_driver.c) */
bool builder_quiet(void) { return s_ed.active && (s_ed.asked || s_ed.open); }

void builder_stop(void)
{
    if (!s_ed.active) return;
    lift();
    if (s_ed.changed && g_map.on) {
        u32 size;
        u8 *const file = file_of(&size), *const less = file ? realloc(file, size) : NULL;
        if (file) { free(s_kept); s_kept = less ? less : file; s_kept_size = size; }
    }
    s_ed.active = s_ed.open = false;
    screen_close();
    land_forget();
    own_mission_forget();
    no_units();
    map_ask(NULL);
    map_end();
}

u32 builder_saved(SavedMap *to, u32 most)
{
    u32 n = 0;
    if (s_kept && most) { to[0].number = 0; to[0].where = KEPT; memcpy(&to[0].head, s_kept, sizeof(MapFile)); n = 1; }
    for (int where = 0; where < OWN_PLACES; ++where) {
        int there[MAP_FILES];
        const int found = own_list(MAP_FILE_NAME, where, MAP_FILES, there);
        for (int k = 0; k < found && n < most; ++k)
            if (own_read(MAP_FILE_NAME, there[k], where, (u8 *)&to[n].head, sizeof(MapFile)) == (int)sizeof(MapFile) &&
                !memcmp(to[n].head.magic, "AC3M", 4) && to[n].head.version && to[n].head.version <= MAP_FILE_VERSION && to[n].head.sets && to[n].head.sets <= MAP_FILE_SETS) {
                to[n].number = (s16)there[k]; to[n].where = (s16)where; to[n].head.name[sizeof to[n].head.name - 1] = 0; ++n;
            }
    }
    return n;
}

/* ---- the squares ---- */

u32 editor_size(void) { return k_editor_size[s_ed.size]; }
static s32 cell_of(float at) { return (s32)floorf(at / TILE) + 128; }
/* the square under the middle of the picture is the middle of the piece */
static void corner(s32 w, s32 h, s32 *x, s32 *z)
{
    *x = cell_of(s_ed.map.x) - (w - 1) / 2; *z = cell_of(s_ed.map.z) - (h - 1) / 2;
}
static bool on_map(s32 x, s32 z) { return (u32)x < 256 && (u32)z < 256; }
/* The open sea of every set in the map is the first one's: others are of
 * another light, and a piece would lie in a square of its own water. */
static bool any_sea(u16 tile)
{
    u16 sea[4];
    for (u32 set = 0; set < g_map.nsets; ++set)
        if (map_sea(set, sea)) for (u32 k = 0; k < 4; ++k) if (sea[k] == tile) return true;
    return false;
}
/* how wide the piece in hand lies: one tile is laid as often as the brush is wide */
static void piece(s32 *w, s32 *h)
{
    const bool one = s_ed.hand.w * s_ed.hand.h == 1 || s_ed.hand.sea;
    *w = one ? (s32)editor_size() : s_ed.hand.w; *h = one ? (s32)editor_size() : s_ed.hand.h;
}
static u16 hand_tile(s32 x, s32 z, u32 i, u32 j)
{
    const Block *const h = &s_ed.hand;
    /* one tile of a city over several squares: the city goes on from it */
    if (h->w * h->h == 1 && i + j) {
        const u16 more = land_city(h->tile[0], map_grid(), x, z, s_ed.plan.seed);
        if (more) return more;
    }
    const u16 tile = h->tile[j % h->h * h->w + i % h->w];
    return h->sea || (tile && h->w * h->h > 1 && s_sea[0] && any_sea(tile)) ? s_sea[(z & 1) * 2 + (x & 1)] : tile;
}

/* the tiles in hand off the map again, or on it under the cursor */
static void lift(void)
{
    if (!s_under.on) return;
    u16 *const grid = map_grid();
    for (u32 j = 0; j < s_under.h; ++j) for (u32 i = 0; i < s_under.w; ++i) {
        const s32 x = s_under.x + (s32)i, z = s_under.z + (s32)j;
        if (on_map(x, z)) grid[256 * z + x] = s_under.tile[j * s_under.w + i];
    }
    s_under.on = false;
}
/* laid down already since the button went down */
static bool stroke_was_there(u32 at)
{
    for (u32 k = s_undo_n; k; --k) {
        const u32 u = (s_undo_at + k - 1) % UNDO;
        if (s_undo[u].stroke != s_ed.stroke) break;
        if (s_undo[u].at == at) return true;
    }
    return false;
}
static void lay(void)
{
    s32 x0, z0, w, h;
    u16 *const grid = map_grid();
    piece(&w, &h);
    corner(w, h, &x0, &z0);
    s_under.x = (s16)x0; s_under.z = (s16)z0; s_under.w = (u8)w; s_under.h = (u8)h; s_under.on = true;
    const bool one = s_ed.hand.w * s_ed.hand.h == 1 && w * h > 1;
    for (u32 turn = 0; turn < 2; ++turn) for (u32 j = 0; j < s_under.h; ++j) for (u32 i = 0; i < s_under.w; ++i) {
        const s32 x = x0 + (s32)i, z = z0 + (s32)j;
        if (!on_map(x, z)) continue;
        u16 *const at = &grid[256 * z + x];
        if (one && s_ed.painting && stroke_was_there((u32)(256 * z + x))) { s_under.tile[j * s_under.w + i] = *at; continue; }
        if (!turn) { s_under.tile[j * s_under.w + i] = *at; if (one) *at = 0; continue; }      /* (what goes away has no say in it) */
        const u16 tile = hand_tile(x, z, i, j);
        *at = tile ? tile : s_under.tile[j * s_under.w + i];
    }
}

static void tell_far(u32 at)
{
    s_radar = s_ed.changed = true;
    if (s_wait_n < WAITING) s_wait[(s_wait_from + s_wait_n++) % WAITING] = (u16)at;
    else { s_wait_n = 0; far_grid_changed(0, 0); }                  /* (too many for one by one: all of it again) */
}
static void far_step(void)
{
    for (u32 k = 0; k < AT_ONCE && s_wait_n; ++k, --s_wait_n, s_wait_from = (s_wait_from + 1) % WAITING)
        far_grid_changed(s_wait[s_wait_from] & 255u, s_wait[s_wait_from] >> 8);
}

/* one square becomes another tile, and UNDO knows (LandPut) */
static void set_square(u32 at, u16 tile)
{
    u16 *const grid = map_grid();
    if (grid[at] == tile) return;
    s_undo[(s_undo_at + s_undo_n) % UNDO].at = (u16)at;
    s_undo[(s_undo_at + s_undo_n) % UNDO].was = grid[at];
    s_undo[(s_undo_at + s_undo_n) % UNDO].stroke = s_ed.stroke;
    if (s_undo_n < UNDO) ++s_undo_n; else s_undo_at = (s_undo_at + 1) % UNDO;
    grid[at] = tile;
    tell_far(at);
}
static void ground_again(void)      /* what stands there stands on it again */
{
    for (s32 i = OWN_AIR; i < OWN_UNITS; ++i) if (g_own_mission.unit[i].kind != 255) own_unit_show((u32)i, false);
}
/* with the tiles in hand off the map */
static void put_down(void)
{
    static s32 s_last_x, s_last_z;
    static u32 s_last_stroke;
    if (s_ed.hand_is == HAND_KIND) {
        const s32 cx = (s32)floorf(s_ed.map.x / TILE + 0.5f) + 128, cz = (s32)floorf(s_ed.map.z / TILE + 0.5f) + 128;
        if (s_last_stroke == s_ed.stroke && cx == s_last_x && cz == s_last_z) return;
        s_last_x = cx; s_last_z = cz; s_last_stroke = s_ed.stroke;
        land_paint(map_grid(), cx, cz, (float)(editor_size() - 1) * 0.5f, s_ed.kind, s_ed.plan.seed, set_square);
        return;
    }
    s32 x0, z0, w, h;
    piece(&w, &h);
    corner(w, h, &x0, &z0);
    if (s_last_stroke == s_ed.stroke && x0 == s_last_x && z0 == s_last_z) return;
    s_last_x = x0; s_last_z = z0; s_last_stroke = s_ed.stroke;
    static u16 s_laid[PIECE * PIECE];               /* as it is shown, so it is put down */
    lay();
    for (s32 j = 0; j < h; ++j) for (s32 i = 0; i < w; ++i) s_laid[j * w + i] = on_map(x0 + i, z0 + j) ? map_grid()[256 * (z0 + j) + x0 + i] : 0;
    lift();
    for (s32 j = 0; j < h; ++j) for (s32 i = 0; i < w; ++i) if (s_laid[j * w + i]) set_square((u32)(256 * (z0 + j) + x0 + i), s_laid[j * w + i]);
    if (!s_ed.no_borders) land_edges(map_grid(), x0, z0, w, h, s_ed.plan.seed, set_square);
}
static void undo(void)
{
    if (!s_undo_n) { editor_tell("NOTHING TO UNDO"); return; }
    const u32 stroke = s_undo[(s_undo_at + s_undo_n - 1) % UNDO].stroke;
    while (s_undo_n && s_undo[(s_undo_at + s_undo_n - 1) % UNDO].stroke == stroke) {
        const u32 k = (s_undo_at + --s_undo_n) % UNDO;
        map_grid()[s_undo[k].at] = s_undo[k].was;
        tell_far(s_undo[k].at);
    }
    ground_again();
    sound_play(SND_BACK);
}

/* ---- what is in hand ---- */

void editor_hand_tile(u32 tile)
{
    if (!map_tile(tile)) return;
    memset(&s_ed.hand, 0, sizeof s_ed.hand);
    s_ed.hand.tile[0] = (u16)tile; s_ed.hand.w = s_ed.hand.h = 1;
    s_ed.hand_is = HAND_TILES; s_ed.hand_tile = (s16)tile;
    tile_name(tile, s_ed.hand_name, sizeof s_ed.hand_name);
    shot_tile(SHOT_HAND, tile);
    s_ed.blink = 0;
}
void editor_hand_kind(u8 kind)
{
    s_ed.hand_is = HAND_KIND; s_ed.kind = kind; s_ed.hand_tile = 0;
    snprintf(s_ed.hand_name, sizeof s_ed.hand_name, "%s", kind_name(kind));
    shot_kind(SHOT_HAND, kind);
}
static u8 s_stamp[2];
/* its picture, after a flight: they are thrown away for that */
static void hand_again(void)
{
    if (s_ed.hand_is == HAND_UNIT) { const s32 m = unit_model_for(&s_ed.unit); if (m >= 0) shot_unit(SHOT_HAND, (u32)m, s_ed.unit.side); }
    else if (s_ed.hand_is == HAND_KIND) shot_kind(SHOT_HAND, s_ed.kind);
    else if (s_ed.hand_tile || s_ed.hand.w * s_ed.hand.h <= 1) shot_tile(SHOT_HAND, s_ed.hand_tile ? (u32)s_ed.hand_tile : s_ed.hand.tile[0]);
    else if (s_stamp[0] < g_map.nsets && s_stamp[1] < g_map.set[s_stamp[0]].guide->stamps) shot_stamp(SHOT_HAND, s_stamp[0], s_stamp[1]);
}
void editor_hand_stamp(u32 set, u32 stamp)
{
    const TileStamp *const s = &g_map.set[set].guide->stamp[stamp];
    u16 *const own = malloc(2 * MAP_CELLS);
    if (own && map_read_grid((u32)g_map.set[set].record, set, own)) {
        memset(&s_ed.hand, 0, sizeof s_ed.hand);
        s_ed.hand.w = AC3_MIN(s->w, PIECE); s_ed.hand.h = AC3_MIN(s->h, PIECE);
        const u32 dx = (s->w - s_ed.hand.w) / 2u, dz = (s->h - s_ed.hand.h) / 2u;
        for (u32 j = 0; j < s_ed.hand.h; ++j) for (u32 i = 0; i < s_ed.hand.w; ++i)
            s_ed.hand.tile[j * s_ed.hand.w + i] = own[256 * (s->z + dz + j) + s->x + dx + i];
        s_ed.hand_is = HAND_TILES; s_ed.hand_tile = 0;
        snprintf(s_ed.hand_name, sizeof s_ed.hand_name, "%s %ux%u", place_name(g_map.set[set].record), (unsigned)s_ed.hand.w, (unsigned)s_ed.hand.h);
        shot_stamp(SHOT_HAND, set, stamp);
        s_stamp[0] = (u8)set; s_stamp[1] = (u8)stamp;
        s_ed.blink = 0;
    } else editor_tell("TILES.BIN CANNOT BE READ");
    free(own);
}
static void take(void)
{
    const s32 n = (s32)editor_size();
    s32 x0, z0;
    Block b = { .w = (u8)n, .h = (u8)n };
    const u16 *const grid = map_grid();
    bool any = false;
    corner(n, n, &x0, &z0);
    for (s32 j = 0; j < n; ++j) for (s32 i = 0; i < n; ++i)
        if (on_map(x0 + i, z0 + j)) any |= (b.tile[j * n + i] = grid[256 * (z0 + j) + x0 + i]) != 0;
    if (any && n == 1) editor_hand_tile(b.tile[0]);
    else if (any) {
        s_ed.hand = b;
        s_ed.hand_is = HAND_TILES; s_ed.hand_tile = 0;
        snprintf(s_ed.hand_name, sizeof s_ed.hand_name, "%s %dx%d", ew("PIECE OF THE MAP"), (int)n, (int)n);
        shot_tile(SHOT_HAND, b.tile[n * n / 2]);
    }
    sound_play(any ? SND_OK : SND_BACK);
}
/* the piece, and every tile of it, turned or mirrored */
static void turn_hand(u32 turns, bool mirror)
{
    if (s_ed.hand_is != HAND_TILES || s_ed.hand.sea) { sound_play(SND_BACK); return; }
    Block to = s_ed.hand;
    bool room = true;
    to.w = turns & 1 ? s_ed.hand.h : s_ed.hand.w; to.h = turns & 1 ? s_ed.hand.w : s_ed.hand.h;
    for (u32 j = 0; j < s_ed.hand.h; ++j) for (u32 i = 0; i < s_ed.hand.w; ++i) {
        const u16 tile = s_ed.hand.tile[j * s_ed.hand.w + i];
        const u32 as = !tile || any_sea(tile) ? tile : map_turned(tile, turns, mirror);
        s32 x = (s32)i, z = (s32)j, w = s_ed.hand.w, h = s_ed.hand.h;
        if (mirror) x = w - 1 - x;
        for (u32 k = turns & 3u; k; --k) { const s32 was = x; x = z; z = w - 1 - was; const s32 wide = w; w = h; h = wide; }
        room &= as != 0 || !tile;
        to.tile[z * to.w + x] = (u16)(as ? as : tile);
    }
    if (!room) { editor_tell("NO ROOM FOR MORE TURNED TILES"); sound_play(SND_BACK); return; }
    s_ed.hand = to;
    if (to.w * to.h == 1) { s_ed.hand_tile = (s16)to.tile[0]; shot_tile(SHOT_HAND, to.tile[0]); }
    s_ed.blink = 0;
    sound_play(SND_SET);
}

/* ---- units ---- */

static u8 s_before;                         /* what was in the hand before the unit, and is again after it */
static char s_before_name[sizeof s_ed.hand_name];
void editor_drop_unit(void)
{
    if (s_ed.hand_is != HAND_UNIT) return;
    s_ed.hand_is = s_before; s_ed.carried = -1;
    memcpy(s_ed.hand_name, s_before_name, sizeof s_before_name);
    hand_again();
}
void editor_hand_unit(u32 model)
{
    const UnitModel *const m = unit_model(model);
    if (!m) return;
    const bool flew = s_ed.unit.kind == UNIT_FLIES || s_ed.unit.kind == 255;
    if (s_ed.hand_is != HAND_UNIT) { s_before = s_ed.hand_is; memcpy(s_before_name, s_ed.hand_name, sizeof s_before_name); }
    s_ed.hand_is = HAND_UNIT; s_ed.carried = -1;
    s_ed.unit.kind = m->kind; s_ed.unit.type = m->type; s_ed.unit.like = m->group ? (u8)(m->def[1] + 1) : 0; s_ed.unit.flags &= (u8)~UNIT_TARGET;
    if (m->kind == UNIT_HOVERS) s_ed.unit.up = 225;
    else if (m->kind == UNIT_FLIES && !flew) s_ed.unit.up = feet_step(0, 8);
    snprintf(s_ed.hand_name, sizeof s_ed.hand_name, "%s", unit_name(model));
    shot_unit(SHOT_HAND, model, s_ed.unit.side);
}
s32 editor_unit_here(void)
{
    s32 best = -1;
    float least = 1600.0f + s_ed.map.far * 0.05f;
    for (s32 i = 0; i < OWN_UNITS; ++i) {
        const OwnUnit *const u = &g_own_mission.unit[i];
        if (u->kind == 255) continue;
        const float dx = (float)u->x * 16 - s_ed.map.x, dz = (float)u->z * 16 - s_ed.map.z, d = sqrtf(dx * dx + dz * dz);
        if (d < least) { least = d; best = i; }
    }
    return best;
}
void editor_unit_changed(s32 i)
{
    s_ed.changed = true;
    if (g_own_mission.unit[i].kind == 255) { own_unit_hide((u32)i); return; }
    if (!own_unit_show((u32)i, false)) editor_tell("NO ROOM FOR ITS MODEL");
}
/* as the HUD has it: above the sea, two thirds of the world's measure
 * (gauge_altitude); s16 fours of that below */
s32 feet_of(s32 up) { return (s32)lrintf((float)(up * 4 + g_map.level) / 15) * 10; }
s16 feet_step(s32 up, s32 by)
{
    const s32 feet = feet_of(up), from = feet - (by < 0), step = from < 2000 ? 200 : from < 10000 ? 1000 : 2000;
    const s32 to = AC3_CLAMP((feet + (by > 0 ? 0 : step - 1)) / step * step + by * step, 200, 50000);
    return (s16)((to * 3 / 2 - g_map.level) / 4);
}
static void put_unit(void)
{
    const u32 from = s_ed.unit.kind == UNIT_FLIES ? 0 : OWN_AIR, to = s_ed.unit.kind == UNIT_FLIES ? OWN_AIR : OWN_UNITS;
    s32 free_one = s_ed.carried >= (s32)from && s_ed.carried < (s32)to && g_own_mission.unit[s_ed.carried].kind == 255 ? s_ed.carried : -1;
    for (u32 i = from; i < to && free_one < 0; ++i) if (g_own_mission.unit[i].kind == 255) free_one = (s32)i;
    if (free_one < 0) { editor_tell(from ? "32 UNITS ON THE GROUND ARE THE MOST" : "30 AIRCRAFT ARE THE MOST"); sound_play(SND_BACK); return; }
    s_ed.unit.x = (s16)(s_ed.map.x / 16); s_ed.unit.z = (s16)(s_ed.map.z / 16);
    g_own_mission.unit[free_one] = s_ed.unit;
    editor_unit_changed(free_one);
    if (s_ed.carried >= 0) editor_drop_unit();                      /* (moved: the hand is empty) */
    sound_play(SND_OK);
}
void editor_task_here(void)
{
    g_own_mission.goal.x = (s16)(s_ed.map.x / 16); g_own_mission.goal.z = (s16)(s_ed.map.z / 16);
    s_ed.changed = true;
}
void editor_sky(void)
{
    if (!own_sky_set()) editor_tell("TILES.BIN CANNOT BE READ");
    s_ed.changed = true;
}

/* ---- the radar's picture of the land ----
 * 128 x 128 texels of sixteen greens, two by two tiles each (hud_radar.c); the
 * mission's own is of another map. */
#define RADAR_PAGE 5u
#define RADAR_CLUT 0x5714u
static void radar_make(void)
{
    const u16 *const grid = map_grid();
    if (!s_radar || !grid) return;
    s_radar = false;
    shot_map();
    u8 *const light = malloc(MAP_TILES);                            /* 0 to 60: the sea dark, the land by its colour and height */
    if (!light) return;
    light[0] = 0;
    for (u32 n = 1; n < MAP_TILES; ++n) {
        const TileRecord *const t = map_tile(n);
        light[n] = 0;
        if (!t) continue;
        const u32 bright = (t->rgb[0] * 5u + t->rgb[1] * 8u + t->rgb[2] * 3u) >> 4, high = (u32)AC3_CLAMP((g_map.level - t->top) >> 6, 0, 24);
        light[n] = (u8)((6 * t->water + AC3_MIN(60u, 24 + bright / 6 + high) * (255u - t->water)) / 255);
    }
    GUEST_FRAME(f, 0x20);
    const u32 rect = FRAME_AT(f, 0x10), buf = mem_alloc(64 * 128);
    for (u32 y = 0; y < 128; ++y) for (u32 x = 0; x < 128; x += 2) {
        u32 two = 0;
        for (u32 k = 0; k < 2; ++k) {
            const u16 *const g = grid + 512 * (127 - y) + 2 * (x + k);          /* (the map's north is up) */
            const u32 sum = light[g[0]] + light[g[1]] + light[g[256]] + light[g[257]];
            two |= AC3_MIN(15u, sum >> 4) << 4 * k;
        }
        mem_w8(buf + 64 * y + x / 2, two);
    }
    mem_w16(rect, (RADAR_PAGE & 15u) * 64); mem_w16(rect + 2, 0); mem_w16(rect + 4, 32); mem_w16(rect + 6, 128);
    psx_load_image(rect, buf);
    heap_set(buf);
    free(light);
}

/* ---- the camera ---- */

s32 g_editor_eye[3];
u32 g_editor_beat[1];
#define s_eye g_editor_eye
static s16 s_eye_turn[3];
/* (while a sky is chosen one looks at the horizon) */
float editor_tilt(void) { return s_ed.panel && s_ed.sheet < 0 && s_ed.tab == TAB_SKY ? 80 : s_ed.map.tilt; }
static void eye_place(void)
{
    const Eye *const e = &s_ed.map;
    GUEST_FRAME(f, 64);
    const u32 ahead = FRAME_AT(f, 0x10), angles = FRAME_AT(f, 0x20), out = FRAME_AT(f, 0x30);
    const float tilt = editor_tilt(), far = s_ed.panel && s_ed.tab == TAB_SKY ? fmaxf(e->far, 12000) : e->far;
    s_eye_turn[0] = (s16)(-4 * tilt); s_eye_turn[1] = (s16)(4 * e->turn); s_eye_turn[2] = 0;                /* (the game's: 16384) */
    for (u32 k = 0; k < 3; ++k) { mem_w16(angles + 2 * k, (u32)(u16)s_eye_turn[k]); mem_w32(ahead + 4 * k, k == 2 ? 4096u * 64 : 0u); }
    rotate_by_angles(ahead, angles, out);
    const float at[3] = { e->x, s_ed.focus, e->z };
    for (u32 k = 0; k < 3; ++k) {
        s_eye[k] = (s32)((at[k] - (float)mem_r32s(out + 4 * k) * far / (4096.0f * 64)) * 4096);
        mem_w32(out + 4 * k, (u32)s_eye[k]);
    }
    s_eye[1] += view_ground_clearance(out);
}
void builder_look(u32 v)
{
    if (!s_ed.open) return;
    if (!(mem_r32(mem_r32(G_SCENE)) & 0x20000000u)) {               /* (not paused: over, or not begun) */
        if (!s_ed.asked) { lift(); s_ed.open = false; screen_close(); }
        return;
    }
    view_borrow(v, s_eye, s_eye_turn, 0, 296);
}

static float stick(u32 k)
{
    const float v = ((float)g_pad_sticks[k] - 128) / 127, dead = 0.18f;
    return v > dead ? (v - dead) / (1 - dead) : v < -dead ? (v + dead) / (1 - dead) : 0;
}
static float held_in(float v, float lo, float hi) { return v < lo ? lo : v > hi ? hi : v; }
static void hold_eye(void)
{
    Eye *const e = &s_ed.map;
    e->x = held_in(e->x, -128 * TILE, 128 * TILE - 1);
    e->z = held_in(e->z, -128 * TILE, 128 * TILE - 1);
    e->far = held_in(e->far, s_ed.tab == TAB_UNITS ? NEAR_UNIT : NEAR, FAR);
}
/* What the eye looks at is on the ground, as that is without the piece in the
 * hand, and goes up and down hill gently. */
static void focus_on_ground(void)
{
    static u32 s_born;
    float ground = screen_ground(s_ed.map.x, s_ed.map.z);
    /* (between an aircraft and the ground under it) */
    const s32 here = s_ed.hand_is == HAND_UNIT || s_ed.tab != TAB_UNITS ? -1 : editor_unit_here();
    const OwnUnit *const u = s_ed.hand_is == HAND_UNIT ? &s_ed.unit : here >= 0 ? &g_own_mission.unit[here] : NULL;
    if (u && u->kind != UNIT_STANDS) { const float up = (float)u->up * 4; ground -= up * fmaxf(0.3f, fminf(1, 1.3f - 0.25f * s_ed.map.far / up)); }
    const float by = ground - s_ed.focus;
    if (s_born != g_map.born || fabsf(by) < 4) s_ed.focus = ground; else s_ed.focus += by * 0.16f;
    s_born = g_map.born;
}
void editor_look_at(float x, float z) { s_ed.map.x = x; s_ed.map.z = z; hold_eye(); }
static void move(u16 held, u32 repeat)
{
    Eye *const e = &s_ed.map;
    const float angle = e->turn * (float)M_PI / 2048, sn = sinf(angle), cs = cosf(angle);
    const float fast = e->far * 0.03f, right = stick(0) * fabsf(stick(0)) * fast, on = -stick(1) * fabsf(stick(1)) * fast;
    e->x += right * cs + on * sn;
    e->z += on * cs - right * sn;
    e->turn += stick(2) * fabsf(stick(2)) * 34;
    if (e->turn >= 4096) e->turn -= 4096;
    if (e->turn < 0) e->turn += 4096;
    if (stick(3) != 0) s_ed.straight = false;
    e->tilt = held_in(e->tilt + stick(3) * fabsf(stick(3)) * 16, 130, 1010);
    if (held & B_L2) e->far *= 1.036f;
    if (held & B_R2) e->far *= 0.965f;
    if ((repeat & 15u) && s_ed.hand_is != HAND_UNIT) {                    /* a square, along the nearest of the map's own directions */
        const u32 way = ((u32)(e->turn + 512) >> 10) + ((repeat & UP) ? 0 : (repeat & RIGHT) ? 1 : (repeat & DOWN) ? 2 : 3);
        static const s8 k_x[4] = { 0, 1, 0, -1 }, k_z[4] = { 1, 0, -1, 0 };
        e->x = ((float)(cell_of(e->x) + k_x[way & 3] - 128) + 0.5f) * TILE;
        e->z = ((float)(cell_of(e->z) + k_z[way & 3] - 128) + 0.5f) * TILE;
    }
    hold_eye();
}

/* ---- the file, and the flight ---- */

/* the map as it is, as a file: free() it */
static u8 *file_of(u32 *size)
{
    MapFile head = { .mission = s_mission, .sets = g_map.nsets, .level = g_map.level };
    for (u32 k = 0; k < g_map.nsets; ++k) {
        head.set_id[k] = tile_set_record((u32)g_map.set[k].record)->id;
        head.set_tiles[k] = g_map.set[k].count;
    }
    head.x = (s32)s_ed.map.x; head.z = (s32)s_ed.map.z; head.turn = (s16)s_ed.map.turn;
    head.aircraft = s_from.aircraft;
    head.time = g_own_sky.time; head.weather = g_own_sky.weather;
    head.made = g_map.nmade;
    head.goal = g_own_mission.goal;
    if (head.goal.start == 2) head.goal.start = 0;                  /* (where a test flight happened to begin) */
    snprintf(head.name, sizeof head.name, "%s", s_ed.name[0] ? s_ed.name : place_name(g_map.set[0].record));
    u8 *const file = memalign(64, MAP_FILE_MOST);
    if (file) *size = map_file_write(file, head, map_grid(), g_map.made, g_own_mission.unit);
    return file;
}
bool editor_save(bool fresh)
{
    u32 size;
    u8 *const file = file_of(&size);
    if (!file) { editor_tell("NOT ENOUGH MEMORY"); return false; }
    int where = s_ed.where;
    const int number = own_store(MAP_FILE_NAME, fresh ? 0 : s_ed.number, MAP_FILES, file, size, &where);
    free(file);
    if (number <= 0) { editor_tell("NO ROOM TO SAVE THE MAP"); sound_play(SND_BACK); return false; }
    s_ed.number = (s16)number; s_ed.where = (s16)where;
    s_ed.changed = false;
    free(s_kept); s_kept = NULL;
    static const char *const k_said[] = { "MAP%03d SAVED", "MAP%03d ON USB", "MAP%03d ON THE CARD", "MAP%03d ON CARD 2" };
    snprintf(s_ed.say, sizeof s_ed.say, ew(k_said[where]), number);
    s_ed.told = 150;
    sound_play(SND_OK);
    return true;
}

/* The player begins over the place looked at, level, the way one looks. */
void editor_start_here(void)
{
    OwnGoal *const g = &g_own_mission.goal;
    g->start = 1;
    g->start_x = (s16)(s_ed.map.x / 16); g->start_z = (s16)(s_ed.map.z / 16);
    g->start_turn = (u8)((u32)(s_ed.map.turn + 8) >> 4);
    s_ed.changed = true;
}

/* the pause menu's LEAVE MISSION */
void editor_leave(void)
{
    const u32 scene = mem_r32(G_SCENE), world = mem_r32(G_WORLD);
    sound_play(SND_OK);
    mem_w32(scene, mem_r32(scene) | 0x8000000u);
    mem_w32(world, mem_r32(world) | 0x80000000u);
}

void editor_test_flight(void)
{
    const u32 scene = mem_r32(G_SCENE);
    sound_play(SND_OK);
    lift();
    /* from where the mission begins; as long as nobody has said where that is, from here */
    OwnGoal *const g = &g_own_mission.goal;
    if (g->start != 1) { const bool was = s_ed.changed; editor_start_here(); g->start = 2; s_ed.changed = was; }
    own_mission_place();
    own_mission_begin();
    mem_w32(scene, mem_r32(scene) | 0x8000000u);                    /* (as the pause menu's first row) */
    s_ed.open = false;
    screen_close();
}

/* The map becomes another one while its flight stands: every set again. */
static enum MapTrouble other_sets(const s32 *records, u32 n)
{
    enum MapTrouble t = map_begin(0);
    own_mission_forget();
    for (u32 k = 0; k < n && t == MAP_FINE; ++k) t = map_add_set((u32)records[k]);
    return t;
}
bool editor_random(void)
{
    const Preset *const p = &k_presets[s_ed.preset];
    const s32 sets[2] = { tile_set_of_mission(p->mission), p->sea_mission ? tile_set_of_mission(p->sea_mission) : -1 };
    lift();
    if (sets[0] < 0) { editor_tell("THERE IS NO SUCH PLACE"); return false; }
    if (!map_memory_left()) { editor_tell("NOT ENOUGH MEMORY"); return false; }      /* (before the map there is goes) */
    const enum MapTrouble t = other_sets(sets, sets[1] >= 0 ? 2 : 1);
    if (t != MAP_FINE) { s_ed.trouble = trouble_name(t); return false; }     /* (nothing is left to edit: builder_step) */
    map_again();
    fresh_map();
    LandPlan plan = s_ed.plan;
    plan.set = 0; plan.sea = sets[1] >= 0 ? 1 : -1; plan.as_flown = p->flown;
    const bool ok = land_random(&plan, map_grid());
    if (!ok) { sea_all_over(0); editor_tell("NOT ENOUGH MEMORY"); }
    rt_log("builder: random %s, seed %u: %u made, %u KB\n", p->name, (unsigned)plan.seed, (unsigned)g_map.nmade, (unsigned)(g_map.used >> 10));
    ++g_map_generation;
    far_grid_changed(0, 0);
    s_radar = s_ed.changed = true;
    /* its own place's light, and that mission's when the file is flown */
    if (own_sky_place((u32)sets[0])) s_mission = tile_set_record((u32)sets[0])->missions[0];
    own_sky_set();
    for (u32 i = 0; i < OWN_UNITS; ++i) if (g_own_mission.unit[i].kind != 255) own_unit_show(i, false);
    /* and something to put on it */
    if (g_map.set[0].guide->stamps) editor_hand_stamp(0, 0); else editor_hand_sea();
    s_ed.map.x = s_ed.map.z = 0;                    /* (over the middle of it) */
    return ok;
}
bool editor_add(s32 record)
{
    for (u32 k = 0; k < g_map.nsets; ++k) if (g_map.set[k].record == record) return true;
    lift();
    const enum MapTrouble t = map_add_set((u32)record);
    if (t != MAP_FINE) { editor_tell(trouble_name(t)); sound_play(SND_BACK); return false; }
    find_sea();
    land_learn();
    own_sky_set();
    sound_play(SND_OK);
    return true;
}

/* ---- in the air and out of it ---- */

void builder_open(void)
{
    const u32 e = slot(0);
    if (!s_ed.asked || s_from.from != FROM_FILE) { s_ed.map.x = (float)(mem_r32s(e + 8) >> 12); s_ed.map.z = (float)(mem_r32s(e + 16) >> 12); }
    if (s_ed.asked && !s_ed.open) rt_log("builder: open over %d, %d; %u tiles, %u made, %u KB\n", (int)s_ed.map.x, (int)s_ed.map.z, (unsigned)g_map.ntiles - 1, (unsigned)g_map.nmade, (unsigned)(g_map.used >> 10));
    const bool first = !s_ed.hand.w && s_ed.hand_is == HAND_TILES;
    s_ed.painting = false;
    s_ed.open = true;
    s_from.fly = false;             /* (from now on it is being built: it comes back here, not to the menu) */
    s_ed.sheet = -1;
    s_buttons = 0xFFFF;             /* (what is held now is not for this page) */
    if (g_map.on) {
        screen_open();
        if (first) editor_hand_sea(); else hand_again();
        s_radar = true;
        for (u32 i = 0; i < OWN_UNITS; ++i) if (g_own_mission.unit[i].kind != 255) own_unit_show(i, false); else own_unit_hide(i);
    }
    hold_eye();
    s_ed.focus = g_map.level;
    eye_place();
}
bool builder_task_over(void)
{
    if (!s_ed.active || s_from.fly) return false;
    return s_ed.asked = true;       /* (builder_tick) */
}
static bool s_begun;

/* A flight is there for a second before its clock runs, and seen: its sky and
 * the player's place are the map's from the first picture (mission_init, its
 * pack is unpacked anew each time); the task begins with the clock. */
void builder_begins(void)
{
    if (!s_ed.active || !g_map.on) return;
    s_begun = true;
    own_sky_take();
    /* (begun again over a random map of another place) */
    const bool other = s_mission != (u8)mem_r16s(mem_r32(G_SCENE) + SC_MISSION) && own_sky_place((u32)tile_set_of_mission(s_mission));
    if (other || g_own_sky.time || g_own_sky.weather || g_map.nsets > 1) own_sky_set();
    versus_deal();
    if (!s_ed.asked) { own_mission_wait(); own_mission_place(); }
}

void builder_tick(void)
{
    if (!s_ed.active) return;
    if (!g_map.on) s_ed.asked = s_ed.trouble != NULL;               /* (it could not be put together: the page says why) */
    const u32 scene = mem_r32(G_SCENE), clock = mem_r32(mem_r32(G_WORLD) + 12);
    if (clock == 1 && g_map.on) {
        if (!s_begun) builder_begins();
        s_begun = false;
        if (!s_ed.asked) { own_mission_place(); own_mission_begin(); }
    }
    if (clock > 1) own_sky_fog(false);
    radar_make();
    if (!s_ed.asked && clock) own_mission_tick();
    /* As START does (normal_flight_tail), once the game lets one pause, and
     * again until it does: a mission's beginning can take the request back. */
    if (!s_ed.asked || clock < 2 || (mem_r32(scene) & 0x10000000u)) return;
    mem_w32(scene, mem_r32(scene) | 0x4000000u);
    cd_pause(1);
    pause_page_builder();
}

static void land_step(u16 held, u16 pressed)
{
    if (pressed & B_SELECT) { s_ed.size = (u8)((s_ed.size + 1) % AC3_COUNT(k_editor_size)); sound_play(SND_SET); }
    if (pressed & B_L1) turn_hand(3, false);
    if (pressed & B_R1) turn_hand(1, false);
    if (pressed & B_L3) turn_hand(0, true);
    if (pressed & B_SQUARE) take();
    if (pressed & B_CROSS) undo();
    if (pressed & B_CIRCLE) { ++s_ed.stroke; s_ed.painting = true; sound_play(SND_OK); }
    if (!(held & B_CIRCLE) && s_ed.painting) { s_ed.painting = false; ground_again(); }
    if (s_ed.painting) put_down();
}
static void unit_step(u16 pressed, u32 repeat)
{
    const s32 here = editor_unit_here();
    OwnUnit *const u = s_ed.hand_is == HAND_UNIT ? &s_ed.unit : here >= 0 ? &g_own_mission.unit[here] : NULL;
    if (u) {
        const OwnUnit was = *u;
        if (pressed & B_L1) u->turn -= 16;
        if (pressed & B_R1) u->turn += 16;
        if (u->kind != UNIT_STANDS && (repeat & (UP | DOWN))) {
            u->up = feet_step(u->up, (repeat & UP) ? 1 : -1);
        }
        if (repeat & (LEFT | RIGHT)) u->side = (u8)((u->side + ((repeat & RIGHT) ? 1 : UNIT_SIDES - 1)) % UNIT_SIDES);
        if (pressed & B_L3) u->flags ^= UNIT_TARGET;
        if (pressed & B_SELECT) u->order = (u8)((u->order + 1) % UNIT_ORDERS);
        if (memcmp(&was, u, sizeof was)) {
            sound_play(SND_SET);
            if (s_ed.hand_is != HAND_UNIT) editor_unit_changed(here);
            else if (was.side != u->side) { const s32 m = unit_model_for(u); if (m >= 0) shot_unit(SHOT_HAND, (u32)m, u->side); }
        }
    }
    if (pressed & B_CIRCLE) {
        if (s_ed.hand_is == HAND_UNIT) put_unit();
        else if (here >= 0) {                       /* into the hand with it */
            const s32 m = unit_model_for(&g_own_mission.unit[here]);
            const OwnUnit was = g_own_mission.unit[here];
            if (m >= 0) editor_hand_unit((u32)m);
            s_ed.unit = was; s_ed.carried = (s16)here;
            g_own_mission.unit[here].kind = 255;
            editor_unit_changed(here);
            sound_play(SND_OK);
        } else sound_play(SND_BACK);
    }
    if (pressed & B_CROSS) {
        if (s_ed.hand_is == HAND_UNIT) { if (s_ed.carried >= 0) put_unit(); editor_drop_unit(); sound_play(SND_BACK); }
        else if (here >= 0) { g_own_mission.unit[here].kind = 255; editor_unit_changed(here); sound_play(SND_BACK); }
    }
    if ((pressed & B_SQUARE) && here >= 0 && s_ed.hand_is != HAND_UNIT) { s_ed.sheet = (s16)here; s_ed.panel = true; sound_play(SND_OK); }
}

bool builder_step(u32 repeat)
{
    const u16 held = g_pad_raw, pressed = held & (u16)~s_buttons;
    s_buttons = held;
    /* (for the game's menus the left stick is the directions as well; a short
     * press comes here when the button is up again) */
    static u8 s_directions;
    s_directions = held & 0xF0u ? 5 : s_directions ? s_directions - 1 : 0;
    if (!s_directions) repeat &= ~15u;
    s_ed.asked = false;             /* (it is paused) */
    own_sky_fog(true);
    if (s_ed.told) --s_ed.told;
    ++s_ed.blink; ++g_editor_beat[0];
    if (!g_map.on) {
        if (!(pressed & (B_CROSS | B_CIRCLE | B_START))) return true;
        editor_leave();
        return s_ed.open = false;
    }
    lift();
    static u8 s_said;
    if (s_ed.work && ++s_said > 4) {                /* (the page has said so by now) */
        const u8 work = s_ed.work;
        s_ed.work = s_said = 0;
        if (work == WORK_RANDOM) editor_random();
        else if (work == WORK_ADD) editor_add(s_ed.work_on);
        else editor_save(work == WORK_SAVE_NEW);
    } else if (s_ed.work) { /* nothing else */ }
    else if (s_ed.panel) screen_step(pressed, held, repeat);
    else {
        if (pressed & B_TRIANGLE) { s_ed.panel = true; sound_play(SND_OK); }
        else if (pressed & B_START) { s_ed.panel = true; s_ed.tab = TAB_FILE; sound_play(SND_OK); }
        else {
            move(held, repeat);
            if (pressed & B_R3) {                   /* from straight above, north up; and back */
                if ((s_ed.straight = !s_ed.straight)) { s_ed.tilt_was = s_ed.map.tilt; s_ed.map.tilt = 1010; s_ed.map.turn = 0; }
                else s_ed.map.tilt = s_ed.tilt_was;
                sound_play(SND_SET);
            }
            if (s_ed.tab == TAB_UNITS || s_ed.hand_is == HAND_UNIT) unit_step(pressed, repeat);
            else land_step(held, pressed);
        }
    }
    if (!s_ed.open) return false;
    focus_on_ground();
    if (!s_ed.panel && s_ed.tab != TAB_UNITS && s_ed.hand_is == HAND_TILES && !s_ed.painting && s_ed.blink % 48 < 36) lay();
    far_step();
    radar_make();
    eye_place();
    screen_draw();
    return true;
}
/* (it is drawn with the canvas: editor_screen.c) */
u32 builder_draw(u32 ot, u32 p) { (void)ot; return p; }
