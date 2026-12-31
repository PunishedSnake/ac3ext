/*
 * logic/wing_planes.c - aircraft for the wingmen that the mission has not got.
 *
 * A mission's pack has the models of its own units and fills the console's
 * memory and all of its texture memory with them and the ground. Any other
 * aircraft comes out of the Mission Builder's library (UNITS.BIN,
 * own_mission.h): its model goes into the extra part of the game's memory
 * (core/mem.h), which a mission of the game's leaves alone, its number into a
 * place of the pack's table that no mission uses, and its texture into a page
 * the renderer takes from the EE's memory (tile_pages.h, UNIT_PAGE). From there
 * on it is a model like the others: the same lights, haze, smoke, shots at it.
 *
 * How it flies is the library's record of a pilot in that type; what kind of
 * pilot he is (the record's first word), how much he takes and how he thinks
 * stay the mission's.
 *
 * What the hangar has chosen is read while the player is still there, so the
 * mission begins without a wait, also when it is flown again.
 */
#include "logic/own_mission.h"
#include "logic/paint.h"
#include "logic/planes.h"
#include "logic/port.h"
#include "logic/skins.h"
#include "logic/wing_planes.h"
#include "platform/disc.h"
#include "tile_pages.h"

#include <malloc.h>
#include <stdlib.h>

extern void rt_log(const char *fmt, ...);
void guest_map_extra(u8 *at, u32 size);
void vapour_wings_forget(void);

enum { MOST = 8, NUMBER = 14, ROOM = 0x6680, FLIGHT = 40, RECORDS = MOST * ROOM, EXTRA = RECORDS + 32 * FLIGHT, SECTOR = 2048, ONCE = 8 };       /* (numbers 14 to 23 are free in all missions) */

/* ---- which it is ---- */

u32 wing_kind(u32 id)
{
    id = (u32)skin_base((s32)id);
    static const u8 k_made_of[6] = { 4, 6, 16, 20, 22, 23 };
    const Plane *const p = plane((s32)id);
    return p ? p->like : id > 30 && id < 37 ? k_made_of[id - 31] : id;
}

/* The other game's are in both files, each under a name of its own: the same
 * aircraft has the most words in common (A-4 is one with A-4E). */
static u32 words(const char *text, const char *word[8], u32 length[8])
{
    u32 n = 0;
    while (*text && n < 8) {
        const char *const from = text;
        while (*text && *text != ' ') ++text;
        if (text - from > 1) { word[n] = from; length[n++] = (u32)(text - from); }
        while (*text == ' ') ++text;
    }
    return n;
}
static s32 by_name(const char *name)
{
    const char *a[8], *b[8];
    u32 la[8], lb[8];
    const u32 na = words(name, a, la);
    s32 best = -1;
    u32 most = 0, of = 1;
    for (u32 k = 0; k < unit_models(); ++k) {
        const UnitModel *const m = unit_model(k);
        if (m->kind != UNIT_FLIES || !m->group) continue;
        const u32 nb = words(m->name, b, lb);
        u32 same = 0;
        for (u32 i = 0; i < na; ++i) for (u32 j = 0; j < nb; ++j) if (!memcmp(a[i], b[j], AC3_MIN(la[i], lb[j]))) { ++same; break; }
        const u32 all = na + nb - same;
        if (same * of > most * all) { most = same; of = all; best = (s32)k; }
    }
    return best;
}
s32 wing_plane_lib(u32 id)
{
    static s16 s_of[SKIN_FIRST];               /* the library's number + 2; 1: it has none */
    id = (u32)skin_base((s32)id);
    if (id >= AC3_COUNT(s_of) || !unit_models()) return -1;
    const Plane *const p = plane((s32)id);
    if (!p && id >= PLANE_FIRST) return -1; /* A failed PLANES.BIN lookup can be retried. */
    if (!s_of[id]) s_of[id] = (s16)((p ? by_name(p->whole) : id < PLANE_FIRST ? unit_model_of(UNIT_FLIES, wing_kind(id)) : -1) + 2);
    return s_of[id] - 2;
}
const char *wing_plane_name(u32 id) { return id ? plane_model((s32)id) : "SU-35"; }     /* (the one flying type that is on no list of the player's) */

/* ---- read from the disc ---- */

typedef struct { s16 lib; bool failed, asked; u32 has, sectors, used; u8 *at; } Kept;      /* lib: + 1, 0: nothing; asked: a piece is on its way */
static Kept s_kept[MOST];
static u32 s_clock;

/* in the file they lie behind each other: model, texture, palettes */
static u32 bytes_of(const UnitModel *m)
{
    if (!unit_texture_valid(m)) return 0;
    const u32 texture = m->model_at + m->model_size, palettes = texture + 8192u * m->squares;
    return m->model_size <= ROOM && m->texture_at == texture && m->palettes_at == palettes ? palettes + 32u * m->palettes - m->model_at : 0;
}
static Kept *kept(u32 lib)
{
    Kept *old = &s_kept[0];
    for (u32 k = 0; k < MOST; ++k) {
        if (s_kept[k].lib == (s16)(lib + 1)) { s_kept[k].used = ++s_clock; return &s_kept[k]; }
        if (s_kept[k].used < old->used) old = &s_kept[k];
    }
    const UnitModel *const m = unit_model(lib);
    const u32 size = m ? bytes_of(m) : 0;
    if (old->asked) disc_fetch_end();   /* (the drive would still write there) */
    free(old->at);
    *old = (Kept){ .lib = (s16)(lib + 1), .used = ++s_clock };
    if (size) {
        old->sectors = (m->model_at % SECTOR + size + SECTOR - 1) / SECTOR;
        old->at = memalign(64, old->sectors * SECTOR);
    }
    old->failed = !old->at;
    return old;
}
static u8 s_want[MOST];
void wing_planes_want(const u8 *id, u32 n) { for (u32 i = 0; i < MOST; ++i) s_want[i] = i < n ? id[i] : 0; }
bool wing_planes_ahead(void)
{
    Kept *next = NULL;
    u32 lib = 0;
    for (u32 i = 0; i < MOST; ++i) {    /* (all of them are asked for, so that none goes for another's sake) */
        const s32 k = s_want[i] ? wing_plane_lib(s_want[i]) : -1;
        Kept *const s = k < 0 ? NULL : kept((u32)k);
        if (s && !s->failed && s->has != s->sectors && !next) { next = s; lib = (u32)k; }
    }
    if (!next) return false;
    const u32 many = AC3_MIN(next->sectors - next->has, (u32)ONCE);
    const UnitModel *m = unit_model(lib);
    const u32 left = m->model_at % SECTOR + bytes_of(m) - SECTOR * next->has;
    const int got = disc_fetch_bytes("UNITS.BIN", m->model_at / SECTOR + next->has,
                                    AC3_MIN(many * SECTOR, left), next->at + SECTOR * next->has);
    next->asked = !got;
    if (got < 0) next->failed = true;
    else if (got) next->has += many;
    return true;
}
/* the model's first byte, all of it there; NULL: it cannot be read */
static const u8 *whole(u32 lib)
{
    const UnitModel *const m = unit_model(lib);
    Kept *const s = kept(lib);
    if (!s->at) return NULL;
    if (s->has != s->sectors) {         /* (the hangar did not come to it, or the pause menu asks) */
        if (s->asked) disc_fetch_end();
        if (!unit_from_disc(s->at + m->model_at % SECTOR, m->model_at, bytes_of(m))) return NULL;
        s->has = s->sectors;
        s->failed = s->asked = false;
    }
    return s->at + m->model_at % SECTOR;
}

/* ---- in the flight ---- */

typedef struct { s16 lib; u32 users; const Paint *paint; } Put;         /* lib: + 1; users: a bit a slot; paint: an ace's colours, or NULL */
static Put s_put[MOST];
static u8 *s_room;                                                      /* the extra memory: the models, and a flight record a slot */
enum { WING_PAGES = UNIT_PAGES - 2 };                                   /* (the last two are the players': skins.c) */
static u8 s_square[4 * WING_PAGES], s_colours[WING_PALETTES];           /* whose, + 1 */
static u8 *s_page[WING_PAGES];

static void drop(u32 k)
{
    for (u32 i = 0; i < sizeof s_square; ++i) if (s_square[i] == k + 1) s_square[i] = 0;
    for (u32 i = 0; i < sizeof s_colours; ++i) if (s_colours[i] == k + 1) s_colours[i] = 0;
    s_put[k] = (Put){ 0, 0, NULL };
}
void wing_plane_off(u32 slot) { if (slot >= 32) return; for (u32 k = 0; k < MOST; ++k) s_put[k].users &= ~(1u << slot); }
void wing_planes_end(void)
{
    for (u32 k = 0; k < MOST; ++k) drop(k);
    if (!s_room) return;
    guest_map_extra(NULL, 0);
    free(s_room);
    s_room = NULL;
    for (u32 k = 0; k < WING_PAGES; ++k) { free(s_page[k]); s_page[k] = NULL; g_unit_pages.page[k] = NULL; }
}

/* a free square, or four that are a page; -1: none */
static s32 square(u32 many)
{
    for (u32 k = 0; k < sizeof s_square; k += many) {
        u32 n = 0;
        while (n < many && !s_square[k + n]) ++n;
        if (n == many) return (s32)k;
    }
    return -1;
}
static bool texture(u32 k, const UnitModel *m, const u8 *from, const u8 *colours, u8 *model)
{
    if (!unit_texture_valid(m)) return false;
    const u32 n = m->squares, side = n == 4 ? 256 : 128;
    const s32 at = square(n);
    u16 clut[8];
    u32 have = 0;
    for (u32 c = 0; c < WING_PALETTES && have < m->palettes; ++c) if (!s_colours[c]) clut[have++] = (u16)c;
    if (at < 0 || have < m->palettes) return false;
    const u32 page = (u32)at / 4, u = 128u * ((u32)at & 1), v = 128u * ((u32)at >> 1 & 1);
    if (!s_page[page] && !(s_page[page] = memalign(64, TILE_PAGE_BYTES))) return false;
    for (u32 y = 0; y < side; ++y) memcpy(s_page[page] + 128 * (v + y) + u / 2, from + side / 2 * y, side / 2);
    for (u32 c = 0; c < m->palettes; ++c) {
        memcpy(g_unit_pages.colours[clut[c]], colours + 32 * c, 32);
        s_colours[clut[c]] = (u8)(k + 1);
    }
    memset(&s_square[at], (int)k + 1, n);
    g_unit_pages.page[page] = s_page[page];
    ++g_unit_pages.version[page];
    /* Packed UNITS files have discarded the original aircraft blend bits. */
    unit_polygons_to(m, model, UNIT_PAGE | 0x20u | page, u, v, clut);
    return true;
}
static bool put(u32 k, u32 lib, const Paint *paint)
{
    const UnitModel *const m = unit_model(lib);
    const u8 *const from = whole(lib);
    if (!unit_geometry_valid(m, from)) return false;
    if (!s_room) {
        if (g_mem_extra || !(s_room = memalign(0x100000, EXTRA))) return false;     /* (a map of our own has the place) */
        guest_map_extra(s_room, EXTRA);
    }
    u8 *const model = s_room + ROOM * k;
    u32 at[4];
    memcpy(model, from, m->model_size);
    const u8 *const texels = from + m->model_size;
    const u8 *const colours = texels + 8192u * m->squares;
    u8 *const page = paint ? memalign(64, PAINTED_PAGE) : NULL;
    u16 painted[PAINTED_PALETTES][16];
    const bool is_painted = page && paint_model(paint, m->type, model, m->details, m->detail_at, texels, m->squares == 4 ? 128 : 64, colours, AC3_MIN(m->palettes, 8u), page, painted);
    UnitModel with = *m;                /* (its paint has a texture of its own size) */
    if (is_painted) { with.squares = 4; with.palettes = PAINTED_PALETTES; }
    const bool there = texture(k, &with, is_painted ? page : texels, is_painted ? (const u8 *)painted : colours, model);
    free(page);
    if (!there) { drop(k); return false; }
    unit_pointers_to(m, model, MEM_EXTRA_BASE + ROOM * k, at);
    const u32 table = mem_r32(mem_r32(G_WORLD) + 592) + 16u * (NUMBER + k);
    for (u32 d = 0; d < 4; ++d) mem_w32(table + 4 * d, at[d]);
    s_put[k].lib = (s16)(lib + 1);
    s_put[k].paint = paint;
    vapour_wings_forget();              /* (another aircraft had this number) */
    rt_log("wingmen: type %u is model %u, %u bytes\n", (unsigned)m->type, (unsigned)(NUMBER + k), (unsigned)m->model_size);
    return true;
}
bool wing_plane_put(u32 slot, u32 id, u32 flight, WingPlane *out) { return wing_plane_painted(slot, id, flight, NULL, out); }
bool wing_plane_painted(u32 slot, u32 id, u32 flight, const Paint *paint, WingPlane *out)
{
    if (slot >= 32) return false;
    if (!paint && skin((s32)id)) paint = &skin((s32)id)->paint;         /* (the second player's, of an ace) */
    const s32 lib = wing_plane_lib(id);
    wing_plane_off(slot);
    if (lib < 0) return false;
    u32 k = 0;
    while (k < MOST && (s_put[k].lib != (s16)(lib + 1) || s_put[k].paint != paint)) ++k;
    if (k == MOST) {
        k = 0;
        while (k < MOST && s_put[k].users) ++k;
        if (k == MOST) return false;
        drop(k);
        for (u32 i = 0; i < MOST; ++i) if (!s_put[i].users) drop(i);      /* (nobody flies them any more: their textures' room) */
        if (!put(k, (u32)lib, paint)) return false;
    }
    s_put[k].users |= 1u << slot;
    const u32 record = MEM_EXTRA_BASE + RECORDS + FLIGHT * slot;
    const UnitModel *const m = unit_model((u32)lib);
    memcpy(s_room + RECORDS + FLIGHT * slot, m->flight, FLIGHT);
    if (flight) mem_w32(record, mem_r32(flight));
    *out = (WingPlane){ (u8)(NUMBER + k), m->group ? m->def[1] : m->type, record };
    return true;
}
