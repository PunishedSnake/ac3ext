/*
 * logic/own_mission.c - units and a task over a map of one's own (own_mission.h).
 *
 * A mission file has tables: who there is, hit points, flight performance,
 * weapons, behaviour. Before the game takes them up (units_parse), a file with
 * tables of our own takes the place of the mission's: a record of each kind
 * for every slot, filled from the unit library. All 62 slots are there from
 * the start and asleep, so the editor can put a unit anywhere at any time, and
 * what it does is what the game's own units do.
 *
 * Models lie behind the map's tiles. Their textures take the ten pages of
 * texture memory that the mission's ground would have: a map of our own has
 * its tiles elsewhere (tile_pages.h). 39 squares of 128 x 128 texels, and in
 * the last one 256 palettes.
 *
 * The task is watched here; the mission's own plan does not run.
 */
#include "logic/own_mission.h"
#include "logic/versus.h"
#include "logic/hud_draw.h"
#include "logic/port.h"
#include "logic/seat.h"
#include "logic/skins.h"
#include "logic/free_flight.h"
#include "logic/map_editor.h"
#include "logic/menu_words.h"
#include "logic/tile_sets.h"

#include <malloc.h>
#include <stdlib.h>

OwnMission g_own_mission;
_Static_assert(sizeof(OwnUnit) == 16 && sizeof(OwnGoal) == 16 && sizeof(UnitModel) == 256, "own_mission.h");

FILE *storage_open_mode(const char *name, const char *mode);
void rt_log(const char *fmt, ...);

/* ---- the library ---- */

static UnitModel *s_lib;
static u32 s_libs;
static bool s_looked;
void unit_models_retry(void) { if (!s_libs) s_looked = false; }

u32 unit_models(void)
{
    if (s_looked) return s_libs;
    s_looked = true;
    FILE *const f = storage_open_mode("UNITS.BIN", "rb");
    u32 head[4];
    if (!f) return 0;
    if (fread(head, 4, 4, f) == 4 && head[0] == 0x55334341u && head[1] == 1 && head[2] && head[2] < 200 && (s_lib = malloc(head[2] * sizeof *s_lib))) {
        u32 n = 0;
        if (fread(s_lib, sizeof *s_lib, head[2], f) == head[2])
            while (n < head[2] && unit_record_valid(&s_lib[n])) {
                s_lib[n].name[sizeof s_lib[n].name - 1] = 0;
                ++n;
            }
        if (n == head[2]) s_libs = n;
        else { free(s_lib); s_lib = NULL; }
    }
    fclose(f);
    rt_log("units: UNITS.BIN has %u\n", (unsigned)s_libs);
    return s_libs;
}
const UnitModel *unit_model(u32 n) { return n < unit_models() ? &s_lib[n] : NULL; }
s32 unit_model_of(u32 kind, u32 type)
{
    for (u32 n = 0; n < unit_models(); ++n) if (s_lib[n].kind == kind && s_lib[n].type == type) return (s32)n;
    return -1;
}
s32 unit_model_for(const OwnUnit *u)
{
    if (u->kind == 255) return -1;
    const s32 n = unit_model_of(u->kind, u->type);
    return n < 0 && u->like ? unit_model_of(u->kind, u->like - 1u) : n;
}
bool unit_from_disc(void *to, u32 at, u32 size)
{
    FILE *const f = storage_open_mode("UNITS.BIN", "rb");
    const bool ok = f && !fseek(f, (long)at, SEEK_SET) && fread(to, 1, size, f) == size;
    if (f) fclose(f);
    return ok;
}
/* Validate packed lists once before painting or relocating their words. */
bool unit_geometry_valid(const UnitModel *m, const u8 *model)
{
    if (!model || !unit_record_valid(m)) return false;
    const bool flies = m->kind != UNIT_STANDS;
    for (u32 d = 0; d < m->details; ++d) {
        const u32 end = d + 1 < m->details ? m->detail_at[d + 1] : m->model_size;
        const u32 size = end - m->detail_at[d];
        if (size < 28) return false;
        const u8 *base = model + m->detail_at[d];
        const u32 *w = (const u32 *)(const void *)base;
        const u32 pos = w[flies ? 3 : 1];
        if ((pos & 3) || pos > size - 4) return false;
        const u32 vertices = w[pos / 4];
        if (vertices > 3 * ((size - pos - 4) / 20)) return false;
        for (u32 list = 0; list < 2; ++list) {
            const u32 at = w[(flies ? 5 : 3) + list];
            if (!at) continue;
            const u32 stride = flies ? (list ? 36 : 32) : (list ? 48 : 36);
            if ((at & 3) || at > size - 4 || w[at / 4] > (size - at - 4) / stride) return false;
            const u32 uv = flies && list ? 24 : 20;
            for (u32 i = 0; i < w[at / 4]; ++i) {
                const u8 *q = base + at + 4 + stride * i;
                if (q[uv + 2] >= m->palettes || q[uv + 3]) return false;
            }
        }
    }
    return true;
}

u8 *unit_picture(u32 n)
{
    const UnitModel *const m = unit_model(n);
    u8 *const to = m ? memalign(64, m->model_size + 64) : NULL;
    if (to && unit_from_disc(to, m->model_at, m->model_size) && unit_geometry_valid(m, to)) return to;
    free(to);
    return NULL;
}

/* The flying types above the player's own list, and what stands on the ground;
 * by the shapes of their models. */
static const struct { u8 kind, type, group; const char *name; } k_names[] = {
    { UNIT_FLIES, 0, UG_FIGHTERS, "SU-35" }, { UNIT_FLIES, 5, UG_ATTACKERS, NULL }, { UNIT_FLIES, 7, UG_ATTACKERS, NULL }, { UNIT_FLIES, 15, UG_ATTACKERS, NULL },
    { UNIT_FLIES, 19, UG_ATTACKERS, NULL }, { UNIT_FLIES, 21, UG_ATTACKERS, NULL }, { UNIT_FLIES, 3, UG_ATTACKERS, NULL }, { UNIT_FLIES, 25, UG_LARGE, NULL },
    { UNIT_FLIES, 31, UG_LARGE, "TANKER" }, { UNIT_FLIES, 33, UG_LARGE, "C-17B" }, { UNIT_FLIES, 37, UG_LARGE, "C-17B" }, { UNIT_FLIES, 34, UG_LARGE, "BOMBER" },
    { UNIT_FLIES, 38, UG_LARGE, "R-505U" }, { UNIT_FLIES, 39, UG_LARGE, "R-352 BOOSTER A" }, { UNIT_FLIES, 40, UG_LARGE, "R-352 BOOSTER B" },
    { UNIT_FLIES, 41, UG_LARGE, "R-531 MOBURA" }, { UNIT_FLIES, 42, UG_LARGE, "R-352 SEPIA" }, { UNIT_FLIES, 44, UG_LARGE, "AIRSHIP" },
    { UNIT_FLIES, 45, UG_LARGE, "UI-4053 SPHYRNA" }, { UNIT_FLIES, 46, UG_LARGE, "CRUISE MISSILE" }, { UNIT_FLIES, 47, UG_LARGE, "ROCKET" }, { UNIT_FLIES, 82, UG_ATTACKERS, "DRONE" },
    { UNIT_HOVERS, 35, UG_HELICOPTERS, "R-701 TRIAKIS" }, { UNIT_HOVERS, 36, UG_HELICOPTERS, "TILTROTOR" }, { UNIT_HOVERS, 43, UG_HELICOPTERS, "HELICOPTER" },
    { UNIT_HOVERS, 61, UG_BUILDINGS, "SATELLITE" }, { UNIT_HOVERS, 83, UG_DEFENCES, "BALLOON" },
    { UNIT_STANDS, 48, UG_DEFENCES, "AA GUN" }, { UNIT_STANDS, 49, UG_DEFENCES, "SAM" }, { UNIT_STANDS, 55, UG_DEFENCES, "SAM TURRET" }, { UNIT_STANDS, 54, UG_DEFENCES, "TANK" },
    { UNIT_STANDS, 51, UG_DEFENCES, "RADAR" }, { UNIT_STANDS, 53, UG_DEFENCES, "ANTENNA" },
    { UNIT_STANDS, 52, UG_SHIPS, "PATROL BOAT" }, { UNIT_STANDS, 56, UG_SHIPS, "CARRIER" }, { UNIT_STANDS, 57, UG_SHIPS, "DESTROYER" }, { UNIT_STANDS, 58, UG_SHIPS, "SUBMARINE" },
    { UNIT_STANDS, 59, UG_SHIPS, "CRUISER" }, { UNIT_STANDS, 60, UG_SHIPS, "FRIGATE" }, { UNIT_STANDS, 79, UG_SHIPS, "TRANSPORT SHIP" },
    { UNIT_STANDS, 0, UG_BUILDINGS, "CONTAINER" }, { UNIT_STANDS, 50, UG_BUILDINGS, "CONTROL TOWER" }, { UNIT_STANDS, 63, UG_BUILDINGS, "TOWER" }, { UNIT_STANDS, 61, UG_BUILDINGS, "DOME" },
    { UNIT_STANDS, 67, UG_BUILDINGS, "FUEL TANK" }, { UNIT_STANDS, 68, UG_BUILDINGS, "FACTORY" }, { UNIT_STANDS, 73, UG_BUILDINGS, "BUNKER" },
    { UNIT_STANDS, 84, UG_BUILDINGS, "BRIDGE" }, { UNIT_STANDS, 85, UG_BUILDINGS, "WALL" },
};
u32 unit_group(u32 n)
{
    const UnitModel *const m = unit_model(n);
    if (m && m->group && m->group <= UNIT_GROUPS) return m->group - 1u;
    for (u32 k = 0; m && k < AC3_COUNT(k_names); ++k) if (k_names[k].kind == m->kind && k_names[k].type == m->type) return k_names[k].group;
    return !m || m->kind == UNIT_FLIES ? UG_FIGHTERS : UG_BUILDINGS;
}
const char *ew(const char *english);
const char *unit_name(u32 n)
{
    static char s_text[40];
    const UnitModel *const m = unit_model(n);
    if (!m) return "";
    if (m->group) { snprintf(s_text, sizeof s_text, "%.29s", m->name); return s_text; }
    for (u32 k = 0; k < AC3_COUNT(k_names); ++k) if (k_names[k].kind == m->kind && k_names[k].type == m->type && k_names[k].name) return ew(k_names[k].name);
    if (m->kind == UNIT_FLIES && m->type <= 30) {
        const AircraftName *const a = &k_aircraft[m->type];
        snprintf(s_text, sizeof s_text, "%s %s", a->model, a->name);
        return s_text;
    }
    return "?";
}

/* ---- a unit's model and texture in this flight ---- */

enum { AIR_FIRST = 3, AIR_LAST = 31, GROUND_FIRST = 32, GROUND_MODELS = 64, SQUARES = 39 };
typedef struct { s16 lib; u8 number; bool flies; u32 guest[4]; s32 skin; } Ready;      /* number: in the pack's table of models; skin: in the paint of an ace (the second player's in Versus) */
static Ready s_ready[OWN_UNITS];
static u32 s_readies, s_born;
static u8  s_square[SQUARES + 1];
static u32 s_palettes;
static u32 s_ground_table;                          /* the table of ground models with room for ours */

/* A map's memory begins anew with it: so do ours. */
static u8 s_refused[32];                            /* a bit by the library's number: no room was left for it on this map */
void own_mission_forget(void) { s_readies = 0; s_born = 0; memset(s_refused, 0, sizeof s_refused); }

static s32 squares(u32 many)                        /* a free square, or four that are one page */
{
    if (many == 4) {
        for (u32 page = 0; page < 9; ++page) if (!s_square[4 * page] && !s_square[4 * page + 1] && !s_square[4 * page + 2] && !s_square[4 * page + 3]) {
            memset(&s_square[4 * page], 1, 4);
            return (s32)(4 * page);
        }
        return -1;
    }
    for (s32 k = SQUARES - 1; k >= 0; --k) if (!s_square[k]) { s_square[k] = 1; return k; }
    return -1;
}
static void to_vram(u32 x, u32 y, u32 w, u32 h, const u8 *from, u8 *guest_at, u32 guest)
{
    static const u32 k_piece = 8192;
    const u32 row = 2 * w, rows = k_piece / row;
    for (u32 at = 0; at < h; at += rows) {
        const u32 n = AC3_MIN(rows, h - at);
        memcpy(guest_at + 16, from + row * at, row * n);
        const u16 rect[4] = { (u16)x, (u16)(y + at), (u16)w, (u16)n };
        memcpy(guest_at, rect, 8);
        psx_load_image(guest, guest + 16);
    }
}

/* The texture words of a model's polygons, to where its texture came to lie:
 * its first texel (u, v) in the page of that word, its palettes' words. */
void unit_polygons_to(const UnitModel *m, u8 *model, u32 page, u32 u, u32 v, const u16 *clut)
{
    const bool flies = m->kind != UNIT_STANDS;
    const u32 strides[2] = { flies ? 32 : 36, flies ? 36 : 48 }, words[2] = { flies ? 20 : 20, flies ? 24 : 20 }, base = u | v << 8;
    for (u32 d = 0; d < m->details; ++d) {
        u8 *const own = model + m->detail_at[d];
        const u32 *const w = (const u32 *)(const void *)own;
        const u32 lists[2] = { flies ? w[5] : w[3], flies ? w[6] : w[4] };
        for (u32 l = 0; l < 2; ++l) {
            if (!lists[l]) continue;
            u8 *q = own + lists[l] + 4;
            for (u32 n = *(const u32 *)(const void *)(own + lists[l]); n; --n, q += strides[l]) {
                u32 *const t = (u32 *)(void *)(q + words[l]);
                t[0] = ((t[0] & 0xFFFFu) + base) | (u32)clut[t[0] >> 16 & 7] << 16;
                t[1] = ((t[1] & 0xFFFFu) + base) | page << 16;
                t[2] = ((t[2] & 0xFFFFu) + base) | (((t[2] >> 16) + base) & 0xFFFFu) << 16;
            }
        }
    }
}
/* its pointers, from its own start to where it lies; the addresses of its details: four, the last one again */
void unit_pointers_to(const UnitModel *m, u8 *model, u32 guest, u32 at[4])
{
    for (u32 d = 0; d < 4; ++d) at[d] = guest + m->detail_at[AC3_MIN(d, m->details - 1u)];
    for (u32 d = 0; d < m->details; ++d) {
        u32 *const w = (u32 *)(void *)(model + m->detail_at[d]);
        const u32 base = guest + m->detail_at[d];
        if (m->kind != UNIT_STANDS) for (u32 k = 1; k < 7; ++k) w[k] += base;
        else for (u32 k = 1; k < 5; ++k) w[k] += base;
    }
}
static bool put_texture(const UnitModel *m, u8 *model)      /* model: its polygons take up where it came to lie */
{
    const u32 size = 8192u * m->squares;
    if (!unit_texture_valid(m) || s_palettes + m->palettes > 256) return false;
    const s32 at = squares(m->squares);
    if (at < 0) return false;
    const u32 guest = mem_alloc(8192 + 64);         /* (a picture is loaded from the console's own memory) */
    u8 *const records = mem_ptr(guest, 8192 + 64);
    u8 *const file = guest && records ? malloc(size + 256) : NULL;
    const bool ok = file && unit_from_disc(file, m->texture_at, size) && unit_from_disc(file + size, m->palettes_at, 32u * m->palettes);
    if (!ok) memset(&s_square[at], 0, m->squares);
    if (ok) {
        const u32 page = 6 + (u32)at / 4, u = m->squares == 4 ? 0 : 128u * ((u32)at & 1), v = m->squares == 4 ? 0 : 128u * ((u32)at >> 1 & 1);
        const u32 side = m->squares == 4 ? 256 : 128;
        to_vram(64 * page + u / 4, v, side / 4, side, file, records, guest);
        u16 clut[8];
        for (u32 k = 0; k < m->palettes; ++k, ++s_palettes) {
            const u32 x = 992 + 16 * (s_palettes & 1), y = 128 + s_palettes / 2;
            to_vram(x, y, 16, 1, file + size + 32 * k, records, guest);
            clut[k] = (u16)(x / 16 | y << 6);
        }
        unit_polygons_to(m, model, page, u, v, clut);
    }
    free(file);
    if (guest) heap_set(guest);
    return ok;
}
static void into_table(const Ready *r)
{
    const u32 world = mem_r32(G_WORLD);
    if (r->flies) for (u32 k = 0; k < 4; ++k) mem_w32(mem_r32(world + 592) + 16u * r->number + 4 * k, r->guest[k]);
    else if (s_ground_table) mem_w32(s_ground_table + 4u * r->number, r->guest[0]);
}
static bool load(const UnitModel *m, s32 painted, u8 *model)
{
    return unit_from_disc(model, m->model_at, m->model_size) && unit_geometry_valid(m, model) &&
           (painted ? skin_ahab(painted, m, model) : put_texture(m, model));
}
static const Ready *ready(u32 lib, s32 painted)
{
    for (u32 k = 0; k < s_readies; ++k) if (s_ready[k].lib == (s32)lib && s_ready[k].skin == painted) return &s_ready[k];
    const UnitModel *const m = unit_model(lib);
    if (!m || !unit_texture_valid(m) || s_readies == OWN_UNITS || lib >= 8 * sizeof s_refused || (s_refused[lib / 8] >> lib % 8 & 1u)) return NULL;
    u32 air = 0, ground = 0;
    for (u32 k = 0; k < s_readies; ++k) { if (s_ready[k].flies) ++air; else ++ground; }
    const bool flies = m->kind != UNIT_STANDS;
    if (flies ? air > AIR_LAST - AIR_FIRST : ground >= GROUND_MODELS - GROUND_FIRST) return NULL;
    u32 guest;
    u8 *const model = map_room(m->model_size, &guest);
    if (!model || !load(m, painted, model)) {
        if (model) map_room_back(guest);
        if (painted) return ready(lib, 0);
        s_refused[lib / 8] |= (u8)(1u << lib % 8);      /* (there will not be more room: not at every try) */
        return NULL;
    }
    Ready *const r = &s_ready[s_readies++];
    *r = (Ready){ (s16)lib, (u8)(flies ? AIR_FIRST + air : GROUND_FIRST + ground), flies, { 0 }, painted };
    unit_pointers_to(m, model, guest, r->guest);
    into_table(r);
    rt_log("units: type %u is model %u, %u bytes\n", (unsigned)m->type, (unsigned)r->number, (unsigned)m->model_size);
    return r;
}
/* The pack has been read again, over textures and tables: ours once more. */
static void all_again(void)
{
    const u32 many = s_readies;
    Ready was[OWN_UNITS];
    memcpy(was, s_ready, sizeof was);
    memset(s_square, 0, sizeof s_square);
    s_palettes = 0;
    for (u32 k = 0; k < many; ++k) {
        const UnitModel *const m = unit_model((u32)was[k].lib);
        u8 *const model = mem_ptr(was[k].guest[0], m->model_size);
        if (!model || !load(m, was[k].skin, model)) continue;
        unit_pointers_to(m, model, was[k].guest[0], s_ready[k].guest);
        into_table(&s_ready[k]);
    }
}

/* ---- the records ---- */

enum { R_HEAD = 0, R_TABLES = 32, R_LISTS = R_TABLES + 72, R_AIR = 256, R_GROUND = R_AIR + 44 * 32, R_HIT = R_GROUND + 36 * 32, R_FLIGHT = R_HIT + 16 * 64,
       R_MIND = R_FLIGHT + 40 * 32, R_ARMS = R_MIND + 32 * 32, R_ARMS_12 = R_ARMS + 24 * 32, R_ARMS_8 = R_ARMS_12 + 12 * 32,
       R_WEAPON = R_ARMS_8 + 8 * 32, R_ROUTE = R_WEAPON + 24 * 32, R_AREA = R_ROUTE + 48 * 32, R_END = R_AREA + 16 * 32 };
_Static_assert(R_END + 256 <= MAP_RECORDS, "the records of a mission");
static u32 s_at;                                    /* where they lie; 0: this flight has none */
static u32 rec_at(u32 what) { return s_at + what; }
static void copy(u32 to, u32 from, u32 size) { for (u32 k = 0; k < size; k += 4) mem_w32(to + k, mem_r32(from + k)); }
static void put(u32 to, const void *from, u32 size) { memcpy(mem_ptr(to, size), from, size); }

bool own_mission_on(void) { return s_at && g_map.on && !g_map.as_mission; }

u32 own_mission_file(u32 file)
{
    s_at = 0;
    if (!g_map.on || g_map.as_mission || !g_free_flight.active || !unit_models()) return file;
    u32 guest;
    u8 *const mine = map_records(&guest);
    if (!mine) return file;
    memset(mine, 0, R_END);
    const u32 world = mem_r32(G_WORLD), old = file + mem_r32(file + 4), flight = file + mem_r32(file + 8);
    s_at = guest;
    for (u32 k = 0; k < 32; k += 4) mem_w32(s_at + k, k < 4 || k > 20 ? mem_r32(file + k) : file + mem_r32(file + k) - s_at);
    mem_w32(s_at + 4, R_TABLES); mem_w32(s_at + 8, R_FLIGHT);
    const u32 t = s_at + R_TABLES;
    copy(t, old, 72);
    for (u32 k = 0x10; k < 0x48; k += 4) mem_w32(t + k, (old + 4 * mem_r32(old + k) - t) >> 2);
    mem_w32(t, 0); mem_w32(t + 4, 0); mem_w32(t + 8, 32); mem_w32(t + 12, 32);
    static const struct { u8 at; u16 is; } k_tables[] = { { 0x18, R_AIR }, { 0x1C, R_HIT }, { 0x20, R_MIND }, { 0x24, R_ARMS }, { 0x28, R_ARMS_12 }, { 0x2C, R_ARMS_8 },
                                                          { 0x30, R_GROUND }, { 0x34, R_WEAPON }, { 0x38, R_ROUTE }, { 0x3C, R_AREA } };
    for (u32 k = 0; k < AC3_COUNT(k_tables); ++k) mem_w32(t + k_tables[k].at, (u32)(k_tables[k].is - R_TABLES) / 4);
    /* the player and his wingman are the mission's */
    const u32 air = old + 4 * mem_r32(old + 0x18), hit = old + 4 * mem_r32(old + 0x1C), mind = old + 4 * mem_r32(old + 0x20), arms = old + 4 * mem_r32(old + 0x24),
              arms_12 = old + 4 * mem_r32(old + 0x28), arms_8 = old + 4 * mem_r32(old + 0x2C);
    for (u32 i = 0; i < 2; ++i) {
        const u32 from = air + 44 * i, to = rec_at(R_AIR) + 44 * i;
        copy(to, from, 44);
        copy(rec_at(R_HIT) + 16 * i, hit + 16 * mem_r8(from + 32), 16);
        copy(rec_at(R_FLIGHT) + 40 * i, flight + 40 * mem_r8(from + 3), 40);
        copy(rec_at(R_ARMS) + 24 * i, arms + 24 * mem_r8(from + 33), 24);
        if (mem_r8(from + 34) != 255) copy(rec_at(R_ARMS_12) + 12 * i, arms_12 + 12 * mem_r8(from + 34), 12);
        if (mem_r8(from + 35) != 255) copy(rec_at(R_ARMS_8) + 8 * i, arms_8 + 8 * mem_r8(from + 35), 8);
        copy(rec_at(R_MIND) + 32 * i, mind + 32 * mem_r8(from + 36), 32);
        mem_w8(to + 3, i); mem_w8(to + 32, i); mem_w8(to + 33, i); mem_w8(to + 36, i);
        if (mem_r8(to + 34) != 255) mem_w8(to + 34, i);
        if (mem_r8(to + 35) != 255) mem_w8(to + 35, i);
    }
    for (u32 i = 2; i < 32; ++i) {
        const u32 to = rec_at(R_AIR) + 44 * i;
        mem_w8(to, SIDE_NEUTRAL); mem_w8(to + 3, i); mem_w8(to + 32, i); mem_w8(to + 33, i); mem_w8(to + 34, 255); mem_w8(to + 35, 255); mem_w8(to + 36, i);
        mem_w8(to + 29, 255); mem_w8(to + 30, 255); mem_w32(to + 40, ~0u);
        for (u32 k = 37; k < 40; ++k) mem_w8(to + k, 255);
        mem_w16(rec_at(R_HIT) + 16 * i, 1);
    }
    for (u32 i = 0; i < 32; ++i) {
        const u32 to = rec_at(R_GROUND) + 36 * i;
        mem_w8(to, SIDE_NEUTRAL); mem_w8(to + 32, 32 + i); mem_w8(to + 33, 255); mem_w8(to + 34, i); mem_w8(to + 35, 255); mem_w8(to + 29, 255); mem_w8(to + 30, 255);
        mem_w16(rec_at(R_HIT) + 16 * (32 + i), 1);
    }
    /* the ground's models: the pack's few, and room for ours */
    const u32 scene = mem_r32(G_SCENE), models = mem_r32(world + 600), many = AC3_MIN(mem_r32(models - 4), (u32)GROUND_FIRST);
    if (models != s_ground_table || !s_ground_table) {
        s_ground_table = mem_alloc(4 * GROUND_MODELS + 4) + 4;
        mem_w32(s_ground_table - 4, GROUND_MODELS);
        for (u32 k = 0; k < GROUND_MODELS; ++k) mem_w32(s_ground_table + 4 * k, mem_r32(models + 4 * (k < many ? k : 0)));
        mem_w32(world + 600, s_ground_table);
        mem_w32(scene + 0x1044, GROUND_MODELS);
    }
    if (s_born != g_map.born) { s_readies = 0; s_born = g_map.born; memset(s_refused, 0, sizeof s_refused); }
    all_again();
    return s_at;
}

/* ---- a unit in its slot ---- */

/* g_own_mission.unit[i]: 0 to 29 fly (slots 2 to 31), 30 to 61 stand (32 to 63) */
static bool in_the_air(u32 i) { return i < OWN_AIR; }
/* its name's first word without the dashes, as the game's own signs are: F15S/MT */
const char *own_unit_sign(u32 slot)
{
    static char s_text[12];
    if (!own_mission_on() || slot < 2 || slot - 2 >= OWN_AIR || g_own_mission.unit[slot - 2].kind != UNIT_FLIES) return NULL;
    const s32 lib = unit_model_for(&g_own_mission.unit[slot - 2]);
    if (lib < 0 || !s_lib[lib].group) return NULL;
    u32 n = 0;
    for (const char *c = s_lib[lib].name; *c && *c != ' ' && n < sizeof s_text - 1; ++c) if (*c != '-') s_text[n++] = *c;
    s_text[n] = 0;
    return s_text;
}
static u32 slot_of(u32 i) { return i + 2; }
u32 own_unit_slot(u32 i) { return own_mission_on() && i < OWN_UNITS && g_own_mission.unit[i].kind != 255 ? slot(slot_of(i)) : 0; }

static u32 nearest(u32 i, u32 side, bool flying)    /* the slot of the nearest unit of a side; 0: none (so: the player) */
{
    const OwnUnit *const me = &g_own_mission.unit[i];
    u32 best = 0;
    float least = 1e30f;
    for (u32 k = 0; k < OWN_UNITS; ++k) {
        const OwnUnit *const u = &g_own_mission.unit[k];
        if (k == i || u->kind == 255 || u->side != side || (flying && !in_the_air(k)) || (u->side == me->side && u->order == ORDER_ESCORT)) continue;
        const float dx = (float)(u->x - me->x), dz = (float)(u->z - me->z), d = dx * dx + dz * dz;
        if (d < least) { least = d; best = slot_of(k); }
    }
    return best;
}

/* How high the map's highest ground and houses are: pilots stay above them
 * (goal_clamp_y knows a floor and a ceiling, not the ground). */
static s32 s_highest;
static void highest_ground(void)
{
    const u16 *const grid = map_grid();
    s_highest = 0;
    u16 last = 0;
    for (u32 at = 0; grid && at < 65536; ++at) {
        if (grid[at] == last) continue;
        const TileRecord *const t = map_tile(last = grid[at]);
        if (t) s_highest = AC3_MAX(s_highest, (s32)g_map.level - t->top);
    }
}
s32 own_highest(void) { highest_ground(); return s_highest; }
/* A pilot: how good he is, how far he reaches, how well he aims and how long
 * he waits between his missiles (ai.c, ai_states.c), as the game's enemies of
 * four kinds have it, from its first missions to its aces. */
static void pilot(const OwnUnit *u, u8 *arms)
{
    static const struct { u8 level, reach; s16 v[6]; } k_pilot[4] = {
        { 0, 2, { 55, 1550, 0, 280, 600, 360 } }, { 1, 4, { 80, 1300, 0, 200, 900, 330 } },
        { 2, 6, { 130, 800, 0, 100, 1400, 250 } }, { 3, 7, { 180, 300, 0, 60, 1800, 150 } } };
    const u32 k = u->armour & 3u;
    const s32 low = AC3_MAX(s_highest + 700, AC3_CLAMP(u->up * 3, 1500, 7500));
    const s32 band[2] = { -AC3_MAX(low + 9500, u->up * 6) * 4096, -low * 4096 };
    arms[0] = k_pilot[k].level; arms[1] = k_pilot[k].reach;
    memcpy(arms + 4, band, 8);
    memcpy(arms + 12, k_pilot[k].v, 12);
}

static void fill(u32 i, const UnitModel *m, const Ready *r)
{
    const OwnUnit *const u = &g_own_mission.unit[i];
    const u32 n = in_the_air(i) ? i + 2 : i - OWN_AIR;
    u8 def[44], hit[16];
    memcpy(def, m->def, 44);
    memcpy(hit, m->hit, 16);
    s32 at[3] = { u->x * 16 * 4096, -u->up * 4 * 4096, u->z * 16 * 4096 };
    if (!in_the_air(i) && m->kind == UNIT_STANDS) at[1] = 0;
    def[0] = u->side; def[2] = r->number;
    memcpy(def + 4, at, 12);
    memset(def + 16, 0, 12);
    const u16 turn = (u16)(u->turn * 64);
    memcpy(def + 22, &turn, 2);
    def[28] = u->flags & UNIT_TARGET ? 1 : 0; def[29] = def[30] = 255;
    u32 points = hit[0] | (u32)hit[1] << 8;
    if (points > 2000 || !points) points = 140;     /* (a mission's own cannot be shot down) */
    points = !u->armour ? (points + 1) / 2 : !in_the_air(i) ? points << (u->armour - 1) : points * (u->armour + 1u) / 2;
    hit[0] = (u8)points; hit[1] = (u8)(points >> 8);
    hit[3] = versus_on() && versus_ahab() == slot_of(i) && u->side == SIDE_ALLY ? 7 : 255;      /* (nobody the story knows; Ahab is a wingman as far as he goes for enemies) */
    /* on the radar and in the HUD's boxes, as most of the game's own are; the
     * neutral ones are not */
    const u8 shown = u->side != SIDE_NEUTRAL;
    hit[4] = !in_the_air(i); hit[5] = in_the_air(i) && u->side == SIDE_ENEMY;
    hit[6] = shown ? 3 : 0; hit[7] = hit[8] = shown; hit[9] = 0;
    hit[10] = 0;
    if (in_the_air(i)) {
        def[3] = def[32] = def[33] = def[36] = (u8)n;
        def[34] = m->has & 2 ? (u8)n : 255; def[35] = m->has & 4 ? (u8)n : 255;
        memset(def + 37, 255, 7);
        u8 mind[32];
        memcpy(mind, m->mind, 32);
        const u32 other = u->side == SIDE_ENEMY ? SIDE_ALLY : SIDE_ENEMY;
        const u32 near = u->order == ORDER_ATTACK ? nearest(i, other, false) : u->order == ORDER_ESCORT ? nearest(i, u->side, true) : 0;
        mind[0] = u->order == ORDER_ATTACK ? 2 : u->order == ORDER_ESCORT ? 4 : 1;
        mind[1] = u->order == ORDER_ATTACK ? (u8)(u->side == SIDE_ENEMY ? versus_on() ? versus_prey(i) : 0 : near) : u->order == ORDER_ESCORT ? (u8)near : 255;
        mind[2] = 255;
        /* (an enemy with nobody to escort, an ally with nobody to attack: he patrols) */
        if ((u->order == ORDER_ESCORT && !near && u->side != SIDE_ALLY) || (u->order == ORDER_ATTACK && !near && u->side != SIDE_ENEMY)) { mind[0] = 1; mind[1] = 255; }
        memcpy(mind + 8, at, 12);
        const s32 range[2] = { (u->order == ORDER_HOLD ? 1 : 50000) * 4096, (u->order == ORDER_HOLD ? 1 : 40000) * 4096 };
        memcpy(mind + 24, range, 8);
        put(rec_at(R_AIR) + 44 * n, def, 44);
        put(rec_at(R_HIT) + 16 * n, hit, 16);
        put(rec_at(R_FLIGHT) + 40 * n, m->flight, 40);
        u8 arms[24];
        memcpy(arms, m->arms, 24);
        pilot(u, arms);
        put(rec_at(R_ARMS) + 24 * n, arms, 24);
        put(rec_at(R_ARMS_12) + 12 * n, m->more, 12);
        put(rec_at(R_ARMS_8) + 8 * n, m->more + 12, 8);
        put(rec_at(R_MIND) + 32 * n, mind, 32);
    } else {
        /* the story's ships never fire a shot; here a warship has the arms of the
         * guns and missile sites on land */
        const u8 *arms = m->has & 1 ? m->arms : NULL;
        static const u8 k_lent[][2] = { { 52, 48 }, { 56, 48 }, { 57, 49 }, { 59, 49 }, { 60, 49 } };
        for (u32 k = 0; k < AC3_COUNT(k_lent) && m->kind == UNIT_STANDS && (!arms || !arms[0]); ++k) if (k_lent[k][0] == m->type) {
            const s32 from = unit_model_of(UNIT_STANDS, k_lent[k][1]);
            if (from >= 0 && unit_model((u32)from)->has & 1) arms = unit_model((u32)from)->arms;
        }
        if (u->side == SIDE_NEUTRAL || u->order == ORDER_HOLD) arms = NULL;             /* (they shoot at nobody) */
        def[32] = (u8)(32 + n); def[33] = arms ? (u8)n : 255; def[34] = (u8)n; def[35] = 255;
        u8 route[48];
        memset(route, 0, sizeof route);             /* (it stays where it is) */
        if (m->kind == UNIT_HOVERS) memcpy(route, m->flight, 48);
        put(rec_at(R_GROUND) + 36 * n, def, 36);
        put(rec_at(R_HIT) + 16 * (32 + n), hit, 16);
        /* in its mission it covers the sector its place left it; here all of the
         * sky (aim_within), and the better its crew the sooner it fires again */
        u8 gun[24];
        if (arms) memcpy(gun, arms, 24); else memset(gun, 0, 24);
        static const s16 k_all[4] = { -512, 4096, 0, 0x3FFF };
        static const u8 k_wait[4] = { 6, 4, 3, 2 };
        s16 pause;
        memcpy(gun + 8, k_all, 8);
        memcpy(&pause, gun + 20, 2);
        pause = (s16)(pause * k_wait[u->armour & 3u] / 4);
        memcpy(gun + 20, &pause, 2);
        put(rec_at(R_WEAPON) + 24 * n, gun, 24);
        put(rec_at(R_ROUTE) + 48 * n, route, 48);
        put(rec_at(R_AREA) + 16 * n, m->more, 16);
    }
}

void own_unit_hide(u32 i)
{
    if (!own_mission_on() || i >= OWN_UNITS) return;
    const u32 n = slot_of(i), e = slot(n);
    mem_w32(e, mem_r32(e) & ~0x14000u);
    mem_w32(G_SLOT_FLAGS + 4 * n, 0);
}
/* alive: it takes part from now on; else it is only there to be seen */
bool own_unit_show(u32 i, bool alive)
{
    if (!own_mission_on() || i >= OWN_UNITS) return false;
    const OwnUnit *const u = &g_own_mission.unit[i];
    const s32 lib = unit_model_for(u);
    if (lib < 0) { own_unit_hide(i); return false; }
    const Ready *const r = ready((u32)lib, slot_of(i) == versus_ahab() && skin((s32)ahab_plane()) ? (s32)ahab_plane() : 0);
    if (!r) { own_unit_hide(i); return false; }
    const UnitModel *const m = unit_model((u32)lib);
    fill(i, m, r);
    const u32 n = slot_of(i);
    if (in_the_air(i)) { aircraft_record(n); air_unit_setup(n); }
    else {
        ground_record(n - 32); ground_unit_setup(n - 32);
        if (m->kind == UNIT_STANDS) {
            const u32 e = slot(n);
            const s32 ground = ground_height(e + 8, 0, 0);
            mem_w32(e + 12, (u32)ground);
            mem_w32(rec_at(R_GROUND) + 36 * (n - 32) + 8, (u32)ground);
        }
    }
    if (alive) { if (n < 32) air_activate(n); else ground_activate(n - 32); }
    mem_w32(slot(n), mem_r32(slot(n)) | 0x14000u);                  /* (what display_list.c asks for: a script would say so) */
    return true;
}

/* ---- the task ---- */

static struct { u32 ticks, wave, over; u8 state; bool waits; } s_task;

static bool there(u32 i) { return g_own_mission.unit[i].kind != 255; }
static bool down(u32 i)
{
    const u32 e = slot(slot_of(i));
    return !(mem_r32(e) & 0x4000u) || mem_r16s(e + 78) <= 0;
}
static u32 count(u32 side, bool marked, bool all_waves, bool only_left)
{
    u32 n = 0;
    for (u32 i = 0; i < OWN_UNITS; ++i) {
        const OwnUnit *const u = &g_own_mission.unit[i];
        if (!there(i) || u->side != side || (marked && !(u->flags & UNIT_TARGET))) continue;
        const bool came = u->wave <= s_task.wave;
        if (!came && !all_waves) continue;
        n += !only_left || !came || !down(i);
    }
    return n;
}
s32 own_start_up(void) { return g_own_mission.goal.start_up ? g_own_mission.goal.start_up : (2400 - g_map.level) / 4; }
void own_mission_place(void)
{
    const OwnGoal *const g = &g_own_mission.goal;
    if (!g->start) return;
    GUEST_FRAME(f, 0x40);
    const u32 at = FRAME_AT(f, 0x10), e = slot(0);
    mem_w32(at, (u32)(g->start_x * 16 * 4096)); mem_w32(at + 4, 0xF0000000u); mem_w32(at + 8, (u32)(g->start_z * 16 * 4096));
    const s32 ground = ground_height(at, 0, 0) - 300 * 4096, up = -own_start_up() * 4 * 4096;
    mem_w32(at + 4, (u32)AC3_MIN(ground, up));      /* (never in a hill) */
    mem_w32(at + 12, mem_r32(e + 20));
    mem_w16(at + 16, 0); mem_w16(at + 18, g->start_turn * 64u); mem_w16(at + 20, 0); mem_w16(at + 22, 0);
    player_place(at);
}

static void wake(u32 wave)
{
    for (u32 i = 0; i < OWN_UNITS; ++i) if (there(i) && g_own_mission.unit[i].wave == wave) {
        if (own_unit_show(i, true)) continue;
        rt_log("mission unit %u unavailable in wave %u\n", (unsigned)i, (unsigned)wave);
        s_task.state = TASK_ERROR;
        s_task.over = 1;
        return;
    }
}

void own_mission_wait(void) { memset(&s_task, 0, sizeof s_task); s_task.waits = true; }
void own_mission_begin(void)
{
    memset(&s_task, 0, sizeof s_task);
    if (!own_mission_on()) return;
    highest_ground();
    for (u32 i = 0; i < OWN_UNITS; ++i) own_unit_hide(i);
    if (versus_on()) { versus_begin(); return; }
    wake(0);
}

void own_mission_tick(void)
{
    const OwnGoal *const g = &g_own_mission.goal;
    if (!own_mission_on()) return;
    if (versus_on()) { versus_tick(); return; }
    if (s_task.over) {
        ++s_task.over;
        if (s_task.over == 150 && !builder_task_over()) mem_w32(mem_r32(G_WORLD), mem_r32(mem_r32(G_WORLD)) | (s_task.state == TASK_WON ? 0x80000000u : 0x40000000u));   /* out; or once more */
        return;
    }
    ++s_task.ticks;
    /* a wave comes once the one before it is down */
    if (s_task.ticks % 30 == 0 && s_task.wave < WAVES - 1 && !count(SIDE_ENEMY, false, false, true)) {
        u32 next = 0;
        for (u32 i = 0; i < OWN_UNITS; ++i) if (there(i) && g_own_mission.unit[i].wave > s_task.wave && (!next || g_own_mission.unit[i].wave < next)) next = g_own_mission.unit[i].wave;
        if (next) { s_task.wave = next; wake(next); if (s_task.over) return; }
    }
    if (g->kind == GOAL_FREE) return;
    const u32 limit = g->minutes * 60u * 30u;
    const bool late = limit && s_task.ticks >= limit;
    bool won = false, lost = false;
    const bool any = count(SIDE_ENEMY, false, true, false) != 0;
    switch (g->kind) {
    case GOAL_ALL:     won = any && !count(SIDE_ENEMY, false, true, true); lost = late; break;
    case GOAL_TARGETS: won = count(SIDE_ENEMY, true, true, false) && !count(SIDE_ENEMY, true, true, true); lost = late; break;
    case GOAL_DEFEND:
        lost = count(SIDE_ALLY, true, true, true) < count(SIDE_ALLY, true, true, false);
        won = late || (any && !count(SIDE_ENEMY, false, true, true));
        break;
    case GOAL_SURVIVE: won = late || (!limit && any && !count(SIDE_ENEMY, false, true, true)); break;
    default: {
        const float dx = (float)(mem_r32s(slot(0) + 8) >> 12) - (float)g->x * 16, dz = (float)(mem_r32s(slot(0) + 16) >> 12) - (float)g->z * 16, r = (g->radius ? g->radius : 8) * 1000.0f;
        won = dx * dx + dz * dz < r * r;
        lost = !won && late;
    }
    }
    if ((won || lost) && s_task.ticks > 60) { s_task.state = won && !lost ? TASK_WON : TASK_LOST; s_task.over = 1; }
}

static u32 task_says(char *line, u32 size)
{
    const OwnGoal *const g = &g_own_mission.goal;
    line[0] = 0;
    if (!own_mission_on() || s_task.waits) return TASK_ON;
    if (s_task.state == TASK_ERROR) { snprintf(line, size, "UNIT LOAD FAILED"); return TASK_ERROR; }
    if (g->kind == GOAL_FREE) return TASK_ON;
    if (s_task.state) { snprintf(line, size, "%s", menu_hud_word(s_task.state == TASK_WON ? "MISSION ACCOMPLISHED" : "MISSION FAILED")); return s_task.state; }
    u32 n = 0;
    if (g->kind == GOAL_ALL || g->kind == GOAL_SURVIVE) n = (u32)snprintf(line, size, "%s %u", menu_hud_word("ENEMIES"), (unsigned)count(SIDE_ENEMY, false, true, true));
    else if (g->kind == GOAL_TARGETS) n = (u32)snprintf(line, size, "%s %u", menu_hud_word("TARGETS"), (unsigned)count(SIDE_ENEMY, true, true, true));
    else if (g->kind == GOAL_DEFEND) n = (u32)snprintf(line, size, "%s %u", menu_hud_word("DEFEND"), (unsigned)count(SIDE_ALLY, true, true, true));
    else {
        const float dx = (float)(mem_r32s(slot(0) + 8) >> 12) - (float)g->x * 16, dz = (float)(mem_r32s(slot(0) + 16) >> 12) - (float)g->z * 16;
        static const char k_way[8][3] = { "N", "NE", "E", "SE", "S", "SW", "W", "NW" };
        n = (u32)snprintf(line, size, "%s %s %u", menu_hud_word("TO GO"), k_way[(u32)(s32)(atan2f(-dx, -dz) * 1.2732395f + 8.5f) & 7u], (unsigned)(sqrtf(dx * dx + dz * dz) / 1000));
    }
    if (g->minutes && n < size) {
        const u32 left = g->minutes * 1800u > s_task.ticks ? (g->minutes * 1800u - s_task.ticks) / 30 : 0;
        snprintf(line + n, size - n, "  %u:%02u", (unsigned)(left / 60), (unsigned)(left % 60));
    }
    return TASK_ON;
}
/* the task, in the HUD's own letters under its upper edge; how it went, in the middle */
void own_task_draw(void)
{
    if (versus_on()) { versus_draw(); return; }
    char line[64];
    const u32 state = task_says(line, sizeof line), world = mem_r32(G_WORLD), rgb = (hud_rgb_at(HUD_COLOR) >> 1) & 0x7F7F7Fu;      /* (brighter, the letters fill up) */
    if (!line[0] || (mem_r32(mem_r32(G_SCENE)) & 0x20000000u)) return;                       /* (not over the pause menu) */
    if (state != TASK_ON && s_task.over / 8 % 4 == 3) return;
    mem_w32(world + 20, text_chars(mem_r32(world + 16), mem_r32(world + 20), 160 - 4 * (u32)strlen(line), state == TASK_ON ? 22 : 72, rgb, line));
}
