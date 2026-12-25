/*
 * logic/map_editor.c - the Mission Builder's map, made over itself.
 *
 * The game stands still, as for PHOTO MODE, and its own picture of the land
 * goes on being drawn from the grid that is changed here: what is seen is what
 * will be flown over. The tiles in hand lie on the map under the cursor, and
 * blink with what was there. TRIANGLE shows the maps they come from: the
 * game's own, and every tile of a set laid out for itself. A piece of any of
 * them, up to 16 x 16, is taken there and put down here, from as many tile
 * sets as there is room for (tile_sets.c).
 *
 * Left stick: over the land; right stick: around and up and down; L2, R2:
 * nearer, farther. D-pad: a tile at a time. Circle: put down, held: paint.
 * Square: take what is there. Cross: undo. L1, R1: another tile, or another of
 * the game's maps. SELECT: how large. L3: the open sea. START: the menu.
 */
#include "logic/draw.h"
#include "ac3/tile_model.h"
#include "logic/free_flight.h"
#include "logic/map_editor.h"
#include "logic/menu_words.h"
#include "logic/mission_names.h"
#include "logic/photo.h"
#include "logic/tile_sets.h"
#include "own_files.h"

#include <malloc.h>
#include <stdlib.h>

enum { UP = 1, DOWN = 2, LEFT = 4, RIGHT = 8 };
enum { B_SELECT = 1, B_L3 = 2, B_START = 8, B_UP = 0x10, B_RIGHT = 0x20, B_DOWN = 0x40, B_LEFT = 0x80, B_L2 = 0x100, B_R2 = 0x200,
       B_L1 = 0x400, B_R1 = 0x800, B_TRIANGLE = 0x1000, B_CIRCLE = 0x2000, B_CROSS = 0x4000, B_SQUARE = 0x8000 };   /* (the pad's own bits) */
enum { TILE = 2048, MOST = 16, NEAR = 3000, FAR = 26000 };
enum { SND_MOVE = 61, SND_OK = 60, SND_BACK = 59, SND_SET = 0x2E };

/* where one looks from: the place on the land in the middle of the picture, from where, how steep, how far */
typedef struct { float x, z, turn, tilt, far; } Eye;                       /* (angles: 4096 the full turn) */
typedef struct { u16 tile[MOST * MOST]; u8 w, h; bool sea; } Block;       /* (sea: its pattern lies by the map's own rows) */

static BuilderStart s_from;
static u16 s_sea[4];                /* the map's open sea: for an even and an odd x, in an even row, then in an odd one */
static struct {
    bool active, asked, open, menu, changed, source, painting;
    u8   size;                     /* k_size */
    s16  number, where;            /* the file it is saved as; 0: none yet */
    char name[24];
    Eye  map, other;
    Block hand;
    u8   which;                    /* the source shown: two to a set, its map and its tiles */
    u32  blink, stroke, held;      /* ticks */
    s16  told;                     /* ticks a message is shown */
    char say[40];
    s32  row;
    s16  add;                      /* the tile set ADD would add */
    const char *trouble;
} s_ed;
static const u8 k_size[] = { 1, 2, 3, 4, 6, 8, 12, 16 };
static u16 s_buttons;

/* what lies under the tiles in hand */
static struct { u16 tile[MOST * MOST]; s16 x, z; u8 n; bool on; } s_under;

/* the last things put down, for UNDO: where, what was there, with which stroke */
enum { UNDO = 4096 };
static struct { u16 at, was; u32 stroke; } s_undo[UNDO];
static u32 s_undo_at, s_undo_n;

/* changed squares the far land has not been told of: it takes a few in a picture (far_mesh.c) */
enum { WAITING = 1024, AT_ONCE = 24 };
static u16 s_wait[WAITING];
static u32 s_wait_from, s_wait_n;
static bool s_radar;                /* its picture is to be made again */

void far_grid_changed(u32 x, u32 z);
void rt_log(const char *fmt, ...);

/* ---- names ---- */
static const char *place_of(s32 record)
{
    const TileSetRecord *const r = record < 0 ? NULL : tile_set_record((u32)record);
    return r && r->missions[0] < MISSION_NAMES ? k_missions[r->missions[0]].place : "UNKNOWN";
}
static void tell(const char *what) { snprintf(s_ed.say, sizeof s_ed.say, "%s", menu_hud_word(what)); s_ed.told = 150; }
static const char *trouble_name(enum MapTrouble t)
{
    static const char *const k_name[] = { NULL, "NO TILES.BIN: BUILD AGAIN", "NOT ENOUGH MEMORY", "EIGHT TILE SETS ARE THE MOST", "NO ROOM FOR MORE TILES", "TILES.BIN CANNOT BE READ" };
    return k_name[t];
}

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
static void sea_in_hand(void)
{
    u16 sea[4];
    for (u32 set = 0; set < g_map.nsets; ++set) {
        if (!map_sea(set, sea)) continue;
        memcpy(s_sea, sea, sizeof sea);
        memcpy(s_ed.hand.tile, sea, sizeof sea);
        s_ed.hand.w = s_ed.hand.h = 2; s_ed.hand.sea = true;
        return;
    }
    if (!s_ed.hand.w) s_ed.hand = (Block){ .tile = { 1 }, .w = 1, .h = 1 };             /* (nothing but land here) */
}

static bool file_read(s32 number, s32 where, MapFile *head, u16 *grid)
{
    u8 *const file = memalign(64, MAP_FILE_MOST);
    if (!file) return false;
    const int got = own_read(MAP_FILE_NAME, (int)number, (int)where, file, MAP_FILE_MOST);
    const bool ok = got > 0 && map_file_ok(file, (u32)got, head) && (!grid || map_file_grid(file, (u32)got, grid));
    free(file);
    return ok;
}

static enum MapTrouble compose(void)
{
    const s32 mission_set = s_from.set;
    enum MapTrouble t;
    if (s_from.from == FROM_FILE) {
        MapFile head;
        if (!file_read(s_from.number, s_from.where, &head, NULL)) return MAP_READ_ERROR;
        if ((t = map_begin(head.level)) != MAP_FINE) return t;
        for (u32 k = 0; k < head.sets; ++k) {
            const s32 record = tile_set_by_id(head.set_id[k]);
            if (record < 0 || tile_set_record((u32)record)->tiles != head.set_tiles[k]) return MAP_NO_LIBRARY;
            if ((t = map_add_set((u32)record)) != MAP_FINE) return t;
        }
        u16 *const grid = map_grid();
        if (!file_read(s_from.number, s_from.where, &head, grid)) return MAP_READ_ERROR;
        for (u32 i = 0; i < MAP_CELLS; ++i) if (grid[i] >= g_map.ntiles) grid[i] = 0;
        s_ed.map.x = (float)head.x; s_ed.map.z = (float)head.z; s_ed.map.turn = head.turn;
        s_ed.number = s_from.number; s_ed.where = s_from.where;
        memcpy(s_ed.name, head.name, sizeof s_ed.name);
        return MAP_FINE;
    }
    const bool sea = s_from.from == FROM_SEA;
    if ((t = map_begin(sea ? 0 : MAP_LEVEL_OF_SET)) != MAP_FINE || (t = map_add_set((u32)mission_set)) != MAP_FINE) return t;
    if (!sea) return map_read_grid((u32)mission_set, 0, map_grid()) ? MAP_FINE : MAP_READ_ERROR;
    u16 four[4];
    if (!map_sea(0, four)) {
        if ((t = map_add_set((u32)sea_set())) != MAP_FINE) return t;
        map_sea(1, four);
    }
    u16 *const grid = map_grid();
    for (u32 z = 0; z < 256; ++z) for (u32 x = 0; x < 256; ++x) grid[256 * z + x] = four[(z & 1) * 2 + (x & 1)];
    return MAP_FINE;
}

/* the mission's pack is there (tile_sets.c, map_unpacked) */
static bool make(void)
{
    s_ed.map.x = s_ed.map.z = 0; s_ed.map.turn = 0;
    const enum MapTrouble t = compose();
    s_ed.trouble = trouble_name(t);
    if (t != MAP_FINE) return false;
    s_ed.map.tilt = 420; s_ed.map.far = 9000;
    s_ed.asked = true;             /* (the editor opens as soon as the flight has begun) */
    s_undo_n = s_wait_n = 0;
    s_radar = true;
    sea_in_hand();
    return true;
}

bool builder_start(const BuilderStart *how)
{
    memset(&s_ed, 0, sizeof s_ed);
    s_from = *how;
    s32 set = how->set;
    if (!tile_library()) { s_ed.trouble = trouble_name(MAP_NO_LIBRARY); return false; }
    if (how->from == FROM_FILE) {
        MapFile head;
        if (!file_read(how->number, how->where, &head, NULL)) { s_ed.trouble = "THE MAP CANNOT BE READ"; return false; }
        for (u32 k = 0; k < head.sets; ++k)
            if (tile_set_by_id(head.set_id[k]) < 0) { s_ed.trouble = "ITS TILES ARE NOT IN TILES.BIN"; return false; }
        set = tile_set_by_id(head.set_id[0]);
        if (set >= 0 && tile_set_of_mission(head.mission) >= 0) set = tile_set_of_mission(head.mission);
    }
    const TileSetRecord *const r = set < 0 ? NULL : tile_set_record((u32)set);
    if (!r || r->missions[0] == 255 || !free_flight_start(r->missions[0], how->aircraft, FF_MUSIC_MISSION)) { s_ed.trouble = "THERE IS NO SUCH PLACE"; return false; }
    if (how->from != FROM_FILE) s_from.set = (s16)set;
    s_ed.active = true;
    own_files_ready();
    map_ask(make);
    return true;
}
const char *builder_trouble(void) { return s_ed.trouble; }
bool builder_active(void) { return s_ed.active; }
bool builder_is_open(void) { return s_ed.open; }

void builder_stop(void)
{
    if (!s_ed.active) return;
    s_ed.active = s_ed.open = false;
    map_ask(NULL);
    map_end();
}

u32 builder_saved(SavedMap *to, u32 most)
{
    u32 n = 0;
    for (int where = 0; where < OWN_PLACES; ++where) {
        int there[MAP_FILES];
        const int found = own_list(MAP_FILE_NAME, where, MAP_FILES, there);
        for (int k = 0; k < found && n < most; ++k)
            if (own_read(MAP_FILE_NAME, there[k], where, (u8 *)&to[n].head, sizeof(MapFile)) == (int)sizeof(MapFile) &&
                !memcmp(to[n].head.magic, "AC3M", 4) && to[n].head.version == MAP_FILE_VERSION && to[n].head.sets && to[n].head.sets <= MAP_FILE_SETS) {
                to[n].number = (s16)there[k]; to[n].where = (s16)where; to[n].head.name[sizeof to[n].head.name - 1] = 0; ++n;
            }
    }
    return n;
}

/* ---- the squares ---- */

static u32 size_now(void) { return k_size[s_ed.size]; }
static s32 cell_of(float at) { return (s32)floorf(at / TILE) + 128; }
static Eye *eye_now(void) { return s_ed.source ? &s_ed.other : &s_ed.map; }
/* the square under the middle of the picture is the middle of the piece */
static void corner(s32 *x, s32 *z)
{
    const s32 half = ((s32)size_now() - 1) / 2;
    *x = cell_of(eye_now()->x) - half; *z = cell_of(eye_now()->z) - half;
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
static u16 hand_tile(s32 x, s32 z, u32 i, u32 j)
{
    const Block *const h = &s_ed.hand;
    const u16 tile = h->tile[j % h->h * h->w + i % h->w];
    return h->sea || (tile && h->w * h->h > 1 && s_sea[0] && any_sea(tile)) ? s_sea[(z & 1) * 2 + (x & 1)] : tile;
}

/* the tiles in hand off the map again, or on it under the cursor */
static void lift(void)
{
    if (!s_under.on) return;
    u16 *const grid = map_grid();
    for (u32 j = 0; j < s_under.n; ++j) for (u32 i = 0; i < s_under.n; ++i) {
        const s32 x = s_under.x + (s32)i, z = s_under.z + (s32)j;
        if (on_map(x, z)) grid[256 * z + x] = s_under.tile[j * s_under.n + i];
    }
    s_under.on = false;
}
static void lay(void)
{
    s32 x0, z0;
    u16 *const grid = map_grid();
    corner(&x0, &z0);
    s_under.x = (s16)x0; s_under.z = (s16)z0; s_under.n = (u8)size_now(); s_under.on = true;
    for (u32 j = 0; j < s_under.n; ++j) for (u32 i = 0; i < s_under.n; ++i) {
        const s32 x = x0 + (s32)i, z = z0 + (s32)j;
        if (!on_map(x, z)) continue;
        s_under.tile[j * s_under.n + i] = grid[256 * z + x];
        const u16 tile = hand_tile(x, z, i, j);
        if (tile) grid[256 * z + x] = tile;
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

/* with the tiles in hand off the map */
static void put_down(void)
{
    s32 x0, z0;
    u16 *const grid = map_grid();
    corner(&x0, &z0);
    for (u32 j = 0; j < size_now(); ++j) for (u32 i = 0; i < size_now(); ++i) {
        const s32 x = x0 + (s32)i, z = z0 + (s32)j;
        const u16 tile = hand_tile(x, z, i, j);
        if (!on_map(x, z) || !tile || grid[256 * z + x] == tile) continue;
        const u32 at = (u32)(256 * z + x);
        s_undo[(s_undo_at + s_undo_n) % UNDO].at = (u16)at;
        s_undo[(s_undo_at + s_undo_n) % UNDO].was = grid[at];
        s_undo[(s_undo_at + s_undo_n) % UNDO].stroke = s_ed.stroke;
        if (s_undo_n < UNDO) ++s_undo_n; else s_undo_at = (s_undo_at + 1) % UNDO;
        grid[at] = tile;
        tell_far(at);
    }
}
static void undo(void)
{
    if (!s_undo_n) { tell("NOTHING TO UNDO"); return; }
    const u32 stroke = s_undo[(s_undo_at + s_undo_n - 1) % UNDO].stroke;
    while (s_undo_n && s_undo[(s_undo_at + s_undo_n - 1) % UNDO].stroke == stroke) {
        const u32 k = (s_undo_at + --s_undo_n) % UNDO;
        map_grid()[s_undo[k].at] = s_undo[k].was;
        tell_far(s_undo[k].at);
    }
    sound_play(SND_BACK);
}
static bool take(const u16 *grid)
{
    s32 x0, z0;
    Block b = { .w = (u8)size_now(), .h = (u8)size_now() };
    bool any = false;
    corner(&x0, &z0);
    for (u32 j = 0; j < b.h; ++j) for (u32 i = 0; i < b.w; ++i)
        if (on_map(x0 + (s32)i, z0 + (s32)j)) any |= (b.tile[j * b.w + i] = grid[256 * (z0 + (s32)j) + x0 + (s32)i]) != 0;
    if (any) s_ed.hand = b;
    sound_play(any ? SND_OK : SND_BACK);
    return any;
}

/* ---- the maps tiles are taken from ---- */

enum { TRAY = 24 };                 /* a set's tiles laid out: so many in a row, a square apart */
static void source_show(u32 which)
{
    const u32 set = which / 2, tray = which & 1;
    u16 *const grid = map_second_grid();
    s_ed.which = (u8)which;
    if (tray) {
        memset(grid, 0, 2 * MAP_CELLS);
        const u32 n = g_map.set[set].count, rows = (n + TRAY - 1) / TRAY;
        for (u32 k = 0; k < n; ++k) grid[256 * (128 - rows + 2 * (k / TRAY)) + 128 - TRAY + 2 * (k % TRAY)] = (u16)(g_map.set[set].first + k);
        s_ed.other = (Eye){ TILE / 2, TILE / 2, 0, 620, 12000 };
        s_ed.size = 0;
    } else {
        if (!map_read_grid((u32)g_map.set[set].record, set, grid)) tell("TILES.BIN CANNOT BE READ");
        s_ed.other = (Eye){ 0, 0, 0, 480, 12000 };
    }
    s_ed.source = true;
    map_show(true);
}
static void source_leave(void)
{
    if (!s_ed.source) return;
    s_ed.source = false;
    s_wait_n = 0;                   /* (all of the far land is made again) */
    map_show(false);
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
    u8 *const light = malloc(MAP_TILES);                            /* 0 to 60: the sea dark, the land by its colour and height */
    if (!light) return;
    light[0] = 0;
    for (u32 n = 1; n < g_map.ntiles; ++n) {
        const TileRecord *const t = map_tile(n);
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

static s32 s_eye[3];
static s16 s_eye_turn[3];
static void eye_place(void)
{
    const Eye *const e = eye_now();
    GUEST_FRAME(f, 64);
    const u32 ahead = FRAME_AT(f, 0x10), angles = FRAME_AT(f, 0x20), out = FRAME_AT(f, 0x30);
    s_eye_turn[0] = (s16)(-4 * e->tilt); s_eye_turn[1] = (s16)(4 * e->turn); s_eye_turn[2] = 0;                /* (the game's: 16384) */
    for (u32 k = 0; k < 3; ++k) { mem_w16(angles + 2 * k, (u32)(u16)s_eye_turn[k]); mem_w32(ahead + 4 * k, k == 2 ? 4096u * 64 : 0u); }
    rotate_by_angles(ahead, angles, out);
    const float at[3] = { e->x, g_map.level, e->z };
    for (u32 k = 0; k < 3; ++k) {
        s_eye[k] = (s32)((at[k] - (float)mem_r32s(out + 4 * k) * e->far / (4096.0f * 64)) * 4096);
        mem_w32(out + 4 * k, (u32)s_eye[k]);
    }
    s_eye[1] += view_ground_clearance(out);
}
void builder_look(u32 v)
{
    if (!s_ed.open) return;
    if (!(mem_r32(mem_r32(G_SCENE)) & 0x20000000u)) {               /* (not paused: over, or not begun) */
        if (!s_ed.asked) { lift(); source_leave(); s_ed.open = false; }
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
static void move(u16 held, u32 repeat)
{
    Eye *const e = eye_now();
    const float angle = e->turn * (float)M_PI / 2048, sn = sinf(angle), cs = cosf(angle);
    const float fast = e->far * 0.028f, right = stick(0) * fabsf(stick(0)) * fast, on = -stick(1) * fabsf(stick(1)) * fast;
    e->x += right * cs + on * sn;
    e->z += on * cs - right * sn;
    e->turn += stick(2) * fabsf(stick(2)) * 34;
    if (e->turn >= 4096) e->turn -= 4096;
    if (e->turn < 0) e->turn += 4096;
    e->tilt = held_in(e->tilt + stick(3) * fabsf(stick(3)) * 16, 130, 1000);
    if (held & B_L2) e->far *= 0.965f;
    if (held & B_R2) e->far *= 1.036f;
    e->far = held_in(e->far, NEAR, FAR);
    if ((held & 0xF0u) && (repeat & 15u)) {                         /* a square, along the nearest of the map's own directions */
        const u32 way = ((u32)(e->turn + 512) >> 10) + ((repeat & UP) ? 0 : (repeat & RIGHT) ? 1 : (repeat & DOWN) ? 2 : 3);
        static const s8 k_x[4] = { 0, 1, 0, -1 }, k_z[4] = { 1, 0, -1, 0 };
        e->x = ((float)(cell_of(e->x) + k_x[way & 3] - 128) + 0.5f) * TILE;
        e->z = ((float)(cell_of(e->z) + k_z[way & 3] - 128) + 0.5f) * TILE;
    }
    e->x = held_in(e->x, -128 * TILE, 128 * TILE - 1);
    e->z = held_in(e->z, -128 * TILE, 128 * TILE - 1);
}

/* ---- its menu ---- */

enum { ROW_FLY, ROW_SAVE, ROW_NEW, ROW_ADD, ROW_SETS, ROW_SEA, ROW_LEAVE, ROWS };
static const char *row_name(u32 k)
{
    static const char *const k_name[ROWS] = { "TEST FLIGHT", "SAVE", "SAVE AS A NEW MAP", "ADD TILES OF", "TILES IN USE", "OPEN SEA IN HAND", "LEAVE THE BUILDER" };
    return menu_hud_word(k_name[k]);
}
static const char *row_value(u32 k)
{
    static char text[32];
    text[0] = 0;
    if (k == ROW_SAVE && s_ed.number) snprintf(text, sizeof text, "MAP %03d", (int)s_ed.number);
    if (k == ROW_SAVE && !s_ed.number) return menu_hud_word("NEW");
    if (k == ROW_ADD) {
        const TileSetRecord *const r = tile_set_record((u32)s_ed.add);
        snprintf(text, sizeof text, "%.16s M%02d", place_of(s_ed.add), r ? r->missions[0] : 0);
    }
    if (k == ROW_SETS) snprintf(text, sizeof text, "%d/2047  %d/8", (int)g_map.ntiles - 1, (int)g_map.nsets);
    if (k == ROW_LEAVE && s_ed.changed) return menu_hud_word(s_ed.held ? "SURE?" : "UNSAVED");
    return text;
}

static bool save(bool fresh)
{
    MapFile head = { .mission = (u8)mem_r16s(mem_r32(G_SCENE) + SC_MISSION), .sets = g_map.nsets, .level = g_map.level };
    for (u32 k = 0; k < g_map.nsets; ++k) {
        head.set_id[k] = tile_set_record((u32)g_map.set[k].record)->id;
        head.set_tiles[k] = g_map.set[k].count;
    }
    head.x = (s32)s_ed.map.x; head.z = (s32)s_ed.map.z; head.turn = (s16)s_ed.map.turn;
    head.aircraft = s_from.aircraft;
    snprintf(head.name, sizeof head.name, "%s", s_ed.name[0] ? s_ed.name : place_of(g_map.set[0].record));
    u8 *const file = memalign(64, MAP_FILE_MOST);
    if (!file) { tell("NOT ENOUGH MEMORY"); return false; }
    const u32 size = map_file_write(file, head, map_grid());
    int where = s_ed.where;
    const int number = own_store(MAP_FILE_NAME, fresh ? 0 : s_ed.number, MAP_FILES, file, size, &where);
    free(file);
    if (number <= 0) { tell("NO ROOM TO SAVE THE MAP"); sound_play(SND_BACK); return false; }
    s_ed.number = (s16)number; s_ed.where = (s16)where;
    s_ed.changed = false;
    static const char *const k_said[] = { "MAP%03d SAVED", "MAP%03d ON USB", "MAP%03d ON THE CARD", "MAP%03d ON CARD 2" };
    snprintf(s_ed.say, sizeof s_ed.say, menu_hud_word(k_said[where]), number);
    s_ed.told = 150;
    sound_play(SND_OK);
    return true;
}

/* the aircraft over the place looked at, level, the way one looks */
static void fly_from_here(void)
{
    GUEST_FRAME(f, 0x40);
    const u32 at = FRAME_AT(f, 0x10), e = slot(0);
    mem_w32(at, (u32)(s32)(s_ed.map.x * 4096)); mem_w32(at + 4, 0xF0000000u); mem_w32(at + 8, (u32)(s32)(s_ed.map.z * 4096));
    const s32 ground = ground_height(at, 0, 0);
    mem_w32(at + 4, (u32)(ground - 2200 * 4096));
    mem_w32(at + 12, mem_r32(e + 20));
    mem_w16(at + 16, 0); mem_w16(at + 18, (u32)(4 * (s32)s_ed.map.turn)); mem_w16(at + 20, 0); mem_w16(at + 22, 0);
    player_place(at);
}

/* the pause menu's LEAVE MISSION */
static void leave_flight(void)
{
    const u32 scene = mem_r32(G_SCENE), world = mem_r32(G_WORLD);
    sound_play(SND_OK);
    mem_w32(scene, mem_r32(scene) | 0x8000000u);
    mem_w32(world, mem_r32(world) | 0x80000000u);
}

/* false: the editor closes */
static bool menu_step(u32 repeat, u16 pressed)
{
    if (repeat & (UP | DOWN)) {
        do s_ed.row = (s_ed.row + ((repeat & UP) ? ROWS - 1 : 1)) % ROWS; while (s_ed.row == ROW_SETS);
        s_ed.held = 0;
        sound_play(SND_MOVE);
    }
    if (s_ed.row == ROW_ADD && (repeat & (LEFT | RIGHT))) {
        const s32 n = (s32)tile_library();
        s_ed.add = (s16)((s_ed.add + ((repeat & LEFT) ? n - 1 : 1)) % n);
        sound_play(SND_SET);
    }
    if (pressed & (B_CROSS | B_START)) { s_ed.menu = false; sound_play(SND_BACK); return true; }
    if (!(pressed & B_CIRCLE)) return true;
    const u32 scene = mem_r32(G_SCENE);
    switch (s_ed.row) {
    case ROW_FLY:
        sound_play(SND_OK);
        fly_from_here();
        mem_w32(scene, mem_r32(scene) | 0x8000000u);                /* (as the menu's first row) */
        return false;
    case ROW_SAVE: if (save(!s_ed.number)) s_ed.menu = false; return true;
    case ROW_NEW: if (save(true)) s_ed.menu = false; return true;
    case ROW_ADD: {
        for (u32 k = 0; k < g_map.nsets; ++k)
            if (g_map.set[k].record == s_ed.add) { s_ed.menu = false; source_show(2 * k); return true; }      /* (it is there: to its map) */
        const enum MapTrouble t = map_add_set((u32)s_ed.add);
        if (t != MAP_FINE) { tell(trouble_name(t)); sound_play(SND_BACK); return true; }
        sound_play(SND_OK);
        s_ed.menu = false;
        source_show(2 * (g_map.nsets - 1u));
        return true;
    }
    case ROW_SEA: sea_in_hand(); s_ed.menu = false; sound_play(SND_OK); return true;
    default:
        if (s_ed.changed && !s_ed.held) { s_ed.held = 1; sound_play(SND_BACK); return true; }
        leave_flight();
        return false;
    }
}

/* ---- in the air and out of it ---- */

void builder_open(void)
{
    const u32 e = slot(0);
    if (s_ed.asked) {               /* the first time: where the file says, or where the mission begins */
        if (s_from.from != FROM_FILE) { s_ed.map.x = (float)(mem_r32s(e + 8) >> 12); s_ed.map.z = (float)(mem_r32s(e + 16) >> 12); }
    } else { s_ed.map.x = (float)(mem_r32s(e + 8) >> 12); s_ed.map.z = (float)(mem_r32s(e + 16) >> 12); }
    if (s_ed.asked && !s_ed.open) rt_log("builder: open over %d, %d; %u tiles, %u KB\n", (int)s_ed.map.x, (int)s_ed.map.z, (unsigned)g_map.ntiles - 1, (unsigned)(g_map.used >> 10));
    s_ed.menu = s_ed.source = s_ed.painting = false;
    s_ed.open = true;
    s_buttons = 0xFFFF;             /* (what is held now is not for this page) */
    move(0, 0);
    eye_place();
}
void builder_tick(void)
{
    if (!s_ed.active) return;
    if (!g_map.on) s_ed.asked = s_ed.trouble != NULL;               /* (it could not be put together: the page says why) */
    radar_make();
    /* As START does (normal_flight_tail), once the game lets one pause, and
     * again until it does: a mission's beginning can take the request back. */
    const u32 scene = mem_r32(G_SCENE);
    if (!s_ed.asked || mem_r32(mem_r32(G_WORLD) + 12) < 2 || (mem_r32(scene) & 0x10000000u)) return;
    mem_w32(scene, mem_r32(scene) | 0x4000000u);
    cd_pause(1);
    pause_page_builder();
}

bool builder_step(u32 repeat)
{
    const u16 held = g_pad_raw, pressed = held & (u16)~s_buttons;
    s_buttons = held;
    s_ed.asked = false;             /* (it is paused) */
    if (s_ed.told) --s_ed.told;
    ++s_ed.blink;
    if (!g_map.on) {
        if (!(pressed & (B_CROSS | B_CIRCLE | B_START))) return true;
        leave_flight();
        return s_ed.open = false;
    }
    lift();
    if (s_ed.menu) {
        const bool stays = menu_step(repeat, pressed);
        if (!stays) { s_ed.open = s_ed.menu = false; return false; }
    } else if (pressed & B_START) {
        source_leave();
        s_ed.menu = true; s_ed.row = 0; s_ed.held = 0;
        sound_play(SND_OK);
    } else {
        move(held, repeat);
        if (pressed & B_SELECT) { s_ed.size = (u8)((s_ed.size + 1) % AC3_COUNT(k_size)); sound_play(SND_SET); }
        const s32 by = (pressed & B_L1) ? -1 : (pressed & B_R1) ? 1 : 0;
        if (s_ed.source) {
            if (by) { source_show((s_ed.which + 2u * g_map.nsets + (u32)by) % (2u * g_map.nsets)); sound_play(SND_SET); }
            if (pressed & (B_CIRCLE | B_SQUARE)) { if (take(map_second_grid())) source_leave(); }
            else if (pressed & (B_TRIANGLE | B_CROSS)) { source_leave(); sound_play(SND_BACK); }
        } else {
            if (by) {               /* the next tile of all */
                const u32 n = g_map.ntiles - 1u;
                s_ed.hand = (Block){ .tile = { (u16)((s_ed.hand.tile[0] + n - 1u + (u32)by) % n + 1u) }, .w = 1, .h = 1 };
                s_ed.blink = 0;
                sound_play(SND_SET);
            }
            if (pressed & B_L3) { sea_in_hand(); sound_play(SND_SET); }
            if (pressed & B_SQUARE) take(map_grid());
            if (pressed & B_CROSS) undo();
            if (pressed & B_CIRCLE) { ++s_ed.stroke; s_ed.painting = true; sound_play(SND_OK); }
            if (!(held & B_CIRCLE)) s_ed.painting = false;
            if (s_ed.painting) put_down();
            if (pressed & B_TRIANGLE) { sound_play(SND_OK); source_show(s_ed.which < 2u * g_map.nsets ? s_ed.which : 0u); }
        }
    }
    if (!s_ed.source && !s_ed.menu && s_ed.blink % 48 < 36) lay();
    if (!s_ed.source) far_step();
    radar_make();
    eye_place();
    return true;
}

/* ---- over the picture ---- */

typedef struct { float x, y, z; } Point;
static Point seen(float x, float y, float z)                         /* (the matrix of the picture: view to world) */
{
    const u32 m = mem_r32(G_WORLD) + 44;
    const float d[3] = { x - (float)s_eye[0] / 4096, y - (float)s_eye[1] / 4096, z - (float)s_eye[2] / 4096 };
    float v[3];
    for (u32 j = 0; j < 3; ++j) v[j] = (d[0] * mem_r16s(m + 2 * j) + d[1] * mem_r16s(m + 6 + 2 * j) + d[2] * mem_r16s(m + 12 + 2 * j)) / 4096;
    return (Point){ v[0], v[1], v[2] };
}
static void line(Point a, Point b, u32 rgb)
{
    const float near = 200;
    if (a.z < near && b.z < near) return;
    if (a.z < near) { const float k = (near - a.z) / (b.z - a.z); a = (Point){ a.x + (b.x - a.x) * k, a.y + (b.y - a.y) * k, near }; }
    if (b.z < near) { const float k = (near - b.z) / (a.z - b.z); b = (Point){ b.x + (a.x - b.x) * k, b.y + (a.y - b.y) * k, near }; }
    const float squeeze = (float)g_view_squeeze / 65536;
    const s32 x0 = (s32)(160 + a.x * 296 * squeeze / a.z), y0 = (s32)(120 + a.y * 296 / a.z), x1 = (s32)(160 + b.x * 296 * squeeze / b.z), y1 = (s32)(120 + b.y * 296 / b.z);
    if (AC3_ABS(x0) > 900 || AC3_ABS(x1) > 900 || AC3_ABS(y0) > 900 || AC3_ABS(y1) > 900) return;
    dr_line(0x40000000u | rgb, dr_pt((u32)x0, (u32)y0), 0, dr_pt((u32)x1, (u32)y1));
}
/* a box about the squares of the piece, from the sea to their highest */
static u32 frame_draw(u32 ot, u32 p)
{
    s32 x0, z0, top = g_map.level;
    corner(&x0, &z0);
    const u32 n = size_now(), rgb = s_ed.source ? 0x20A0F8u : 0x50F870u;             /* (blue, green, red: orange; the HUD's green) */
    const u16 *const grid = s_ed.source ? map_second_grid() : map_grid();
    for (u32 j = 0; j < n; ++j) for (u32 i = 0; i < n; ++i) {
        if (!on_map(x0 + (s32)i, z0 + (s32)j)) continue;
        const TileRecord *const t = map_tile(grid[256 * (z0 + (s32)j) + x0 + (s32)i]);
        if (t && t->top < top) top = t->top;
    }
    const float x[2] = { (float)(x0 - 128) * TILE, (float)(x0 - 128 + (s32)n) * TILE }, z[2] = { (float)(z0 - 128) * TILE, (float)(z0 - 128 + (s32)n) * TILE };
    const u32 run = gr_pos();
    Point c[2][4];
    for (u32 k = 0; k < 4; ++k) for (u32 high = 0; high < 2; ++high) c[high][k] = seen(x[(k ^ k >> 1) & 1], high ? (float)top - 24 : (float)g_map.level - 8, z[k >> 1]);
    for (u32 k = 0; k < 4; ++k) {
        line(c[1][k], c[1][(k + 1) & 3], rgb);
        if (top < g_map.level - 40) { line(c[0][k], c[0][(k + 1) & 3], rgb >> 1 & 0x7F7F7Fu); line(c[0][k], c[1][k], rgb >> 1 & 0x7F7F7Fu); }
    }
    return dr_link(ot, run, p);
}

/* the whole map, as the radar has it, and where one is */
static u32 whole_map(u32 ot, u32 p)
{
    enum { X = 248, Y = 12, W = 60 };
    const Eye *const e = &s_ed.map;
    const s32 x = X + (s32)((e->x / TILE + 128) * W / 256), y = Y + W - (s32)((e->z / TILE + 128) * W / 256);
    u32 run = gr_pos();
    dr_line(0x40F8F8F8u, dr_pt((u32)x - 3, (u32)y), 0, dr_pt((u32)x + 3, (u32)y));
    dr_line(0x40F8F8F8u, dr_pt((u32)x, (u32)y - 3), 0, dr_pt((u32)x, (u32)y + 3));
    p = dr_link(ot, run, p);
    run = gr_pos();
    GsPoly *const q = dr_poly(0x2C808080u);
    dr_xy4(q, dr_pt(X, Y), dr_pt(X + W, Y), dr_pt(X, Y + W), dr_pt(X + W, Y + W));
    q->uv[0] = (u16)dr_uv(0, 0); q->uv[1] = (u16)dr_uv(127, 0); q->uv[2] = (u16)dr_uv(0, 127); q->uv[3] = (u16)dr_uv(127, 127);
    q->tpage = RADAR_PAGE; q->clut = RADAR_CLUT;
    p = dr_link(ot, run, p);
    run = gr_pos();                 /* (its edge: what is linked last lies lowest) */
    dr_rect(0x60000000u | 0x207830u, dr_pt(X - 1, Y - 1), dr_pt(W + 2, W + 2));
    return dr_link(ot, run, p);
}

u32 builder_draw(u32 ot, u32 p)
{
    if (!g_map.on) {
        const char *const why = menu_hud_word(s_ed.trouble);
        p = pause_line(ot, p, 160 - 4 * (u32)strlen(why), 116, why, true);
        p = pause_panel(ot, p, 30, 110, 260, 1, 0);
        return pause_mode(ot, p, 0x15);
    }
    if (s_ed.told) p = text_chars(ot, p, 160 - 4 * (u32)strlen(s_ed.say), 16, 0x909090u, s_ed.say);
    if (s_ed.menu) return pause_list(ot, p, ROWS, (u32)s_ed.row, row_name, row_value);
    char text[3][44];
    const u32 n = size_now();
    s32 cx, cz;
    corner(&cx, &cz);
    if (s_ed.source) {
        const u32 set = s_ed.which / 2;
        snprintf(text[0], sizeof text[0], "%s  %s", menu_hud_word((s_ed.which & 1) ? "ALL TILES OF" : "THE MAP OF"), place_of(g_map.set[set].record));
        snprintf(text[1], sizeof text[1], "%s", menu_hud_word("O TAKE   X BACK   L1 R1 ANOTHER"));
    } else {
        const s32 set = map_tile_set(s_ed.hand.tile[0]);
        char which[8] = "";
        if (s_ed.hand.w * s_ed.hand.h == 1 && set >= 0) snprintf(which, sizeof which, " %d", s_ed.hand.tile[0] - g_map.set[set].first + 1);
        snprintf(text[0], sizeof text[0], "%s  %s%s", menu_hud_word("IN HAND"), s_ed.hand.sea ? menu_hud_word("OPEN SEA") : set < 0 ? "" : place_of(g_map.set[set].record), which);
        snprintf(text[1], sizeof text[1], "%s", menu_hud_word("O PUT  X UNDO  TRIANGLE GAME MAPS"));
    }
    snprintf(text[2], sizeof text[2], "%s %uX%u", menu_hud_word("START MENU   SELECT SIZE"), (unsigned)n, (unsigned)n);
    enum { X = 14, W = 292, TOP = 186, ROW = 11 };
    for (u32 k = 0; k < 3; ++k) {
        p = pause_line(ot, p, X + 8, TOP + 6 + ROW * k, text[k], k == 0);
        if (k == 0) {
            char where[12];
            snprintf(where, sizeof where, "%d,%d", (int)cx, (int)cz);
            p = pause_line(ot, p, X + W - 8 - 8 * (u32)strlen(where), TOP + 6, where, true);
        }
    }
    p = pause_panel(ot, p, X, TOP, W, 3, 0);
    p = pause_mode(ot, p, 0x15);
    if (!s_ed.source) p = whole_map(ot, p);
    p = frame_draw(ot, p);
    return pause_mode(ot, p, 0x15);
}
