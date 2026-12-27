/*
 * logic/skins.c - the aircraft of an ace who has been shot down, for the player.
 *
 * It is one of the game's own in the ace's paint, and flies a little otherwise:
 * a step or two of what the hangar's chart shows (Ace.better, aces.c). In the
 * lists it has a number behind all others (SKIN_FIRST); whoever asks for the
 * player's aircraft gets the one that is under the paint, as with those of
 * Ace Combat 2 (planes.c).
 *
 * The paint is made from the library's model of that aircraft (UNITS.BIN), as
 * the ace's own is. The player's is the same shape in more pieces, so it takes
 * up the same texture (paint_player), and keeps the disc's for its glass and its
 * engines. The hangar shows the library's.
 */
#include "logic/skins.h"
#include "logic/duo.h"
#include "logic/own_mission.h"
#include "logic/port.h"
#include "logic/seat.h"
#include "logic/wing_planes.h"
#include "tile_pages.h"

#include <malloc.h>
#include <math.h>
#include <stdlib.h>

void rt_log(const char *fmt, ...);

enum { NEMO, AHAB, OF_ONE = 8, RECORD = 140, WINDOW = 0x4000 };
static u32 page_of(u32 who) { return UNIT_PAGES - 1 - who; }
static u32 colours_of(u32 who) { return WING_PALETTES + OF_ONE * who; }
static s32 s_worn, s_hangar;
static u32 s_record;                    /* where its performance lies, in the game's memory, and behind it the second player's */
static u8 *s_page[2];

const Ace *skin(s32 id) { return id >= SKIN_FIRST && (u32)(id - SKIN_FIRST) < aces() && ace_beaten((u32)(id - SKIN_FIRST)) && unit_models() ? ace((u32)(id - SKIN_FIRST)) : NULL; }
s32 skin_base(s32 id) { const Ace *const a = id >= SKIN_FIRST ? ace((u32)(id - SKIN_FIRST)) : NULL; return a ? a->plane : id; }
s32 skins_last(void) { return SKIN_FIRST + (s32)aces() - 1; }
u32 skins_on(s32 base, u8 *id, u32 most)
{
    u32 n = 0;
    for (s32 k = SKIN_FIRST; k <= skins_last() && n < most; ++k) if (skin_base(k) == base && skin(k)) id[n++] = (u8)k;
    return n;
}

void skin_wear(s32 id)
{
    s_worn = skin(id) ? id : 0;
    s_record = 0;
    if (s_worn) rt_log("skins: %s's\n", skin(id)->name);
}
s32 skin_worn(void) { return s_worn; }

/* ---- the hangar ---- */

void skin_hangar_opens(s32 base) { s_hangar = s_worn && skin_base(s_worn) == base ? s_worn : 0; }
s32 skin_hangar(void) { return s_hangar; }
bool skin_hangar_step(s32 base, u32 repeat)
{
    u8 id[16];
    const s32 was = s_hangar, n = (s32)skins_on(base, id, sizeof id);
    s32 at = 0;                         /* 0: as it is */
    if (repeat & 12u) { s_hangar = 0; return false; }           /* (another aircraft: the list says whether there is one) */
    if (!(repeat & 3u) || !n) return false;
    for (s32 k = 0; k < n; ++k) if (id[k] == s_hangar) at = k + 1;
    at = (at + ((repeat & 2u) ? 1 : n)) % (n + 1);
    s_hangar = at ? id[at - 1] : 0;
    return s_hangar != was;
}

/* the library's model in the ace's paint, its texture where the renderer looks for it; NULL: there is none */
static u8 *painted(const Ace *a, u32 who, const UnitModel **is)
{
    const s32 lib = wing_plane_lib(a->plane);
    const UnitModel *const m = lib < 0 ? NULL : unit_model((u32)lib);
    if (!m) return NULL;
    const u32 size = 8192u * m->squares, many = AC3_MIN(m->palettes, (u32)OF_ONE), page = page_of(who);
    u8 *const model = unit_picture((u32)lib), *const texels = memalign(64, size + 256);
    if (!s_page[who]) s_page[who] = memalign(64, TILE_PAGE_BYTES);
    const bool ok = model && texels && s_page[who] && unit_from_disc(texels, m->texture_at, size) && unit_from_disc(texels + size, m->palettes_at, 32 * many)
                 && paint_model(&a->paint, m->type, model, m->details, m->detail_at, texels, m->squares == 4 ? 128 : 64, texels + size, many, s_page[who], &g_unit_pages.colours[colours_of(who)]);
    free(texels);
    if (!ok) { free(model); return NULL; }
    g_unit_pages.page[page] = s_page[who];
    ++g_unit_pages.version[page];
    *is = m;
    return model;
}

static void polygons_to(const UnitModel *m, u32 who, u8 *model)
{
    u16 clut[OF_ONE];
    for (u32 k = 0; k < OF_ONE; ++k) clut[k] = (u16)(colours_of(who) + k);
    unit_polygons_to(m, model, UNIT_PAGE | 0x20u | page_of(who), 0, 0, clut);
}
bool skin_ahab(s32 id, u8 *to)
{
    const Ace *const a = skin(id);
    const UnitModel *m;
    u8 *const model = a ? painted(a, AHAB, &m) : NULL;
    if (!model) return false;
    polygons_to(m, AHAB, model);
    memcpy(to, model, m->model_size);
    free(model);
    return true;
}

/* three streams of a model's points, for three distances: threes of them */
static s16 *stream(u8 *model, u32 which, u32 *numbers)
{
    u32 at, n;
    memcpy(&at, model + 4 + 4 * which, 4); memcpy(&n, model + at, 4);
    *numbers = (n + 2) / 3 * 10;
    return (s16 *)(void *)(model + at + 4);
}
static s32 widest(u8 *model)
{
    u32 n;
    const s16 *const p = stream(model, 2, &n);
    s32 most = 1;
    for (u32 k = 0; k < n; ++k) if (k % 10 < 9) most = AC3_MAX(most, abs(p[k]));
    return most;
}
bool skin_shown(s32 id, u32 to)
{
    const Ace *const a = skin(id);
    u8 *const there = mem_ptr(to, WINDOW);
    const UnitModel *m;
    u8 *const model = a && there ? painted(a, NEMO, &m) : NULL;
    if (!model) return false;
    const u32 size = (m->details > 1 ? m->detail_at[1] : m->model_size) - m->detail_at[0];
    const bool ok = size <= WINDOW;
    if (ok) {
        UnitModel with = *m;
        with.details = 1;
        polygons_to(&with, NEMO, model);
        /* as large as the aircraft it takes the place of: some are smaller there, to fit into the window */
        u8 *const own = model + m->detail_at[0];
        const s32 is = widest(own), want = widest(there);
        if (abs(is - want) > 2) for (u32 s = 0; s < 3; ++s) {
            u32 n;
            s16 *const p = stream(own, s, &n);
            for (u32 k = 0; k < n; ++k) if (k % 10 < 9) p[k] = (s16)(p[k] * want / is);
        }
        memcpy(there, own, size);
    }
    free(model);
    return ok;
}

/* the chart: power, attack, stability, mobility, armour; and what stands for the first and the last beside it */
void skin_measures(s32 id, u8 *m)
{
    const Ace *const a = skin(id);
    if (!a) return;
    for (u32 k = 0; k < 5; ++k) m[1 + k] = (u8)AC3_CLAMP(m[1 + k] + a->better[k], 1, 15);
    s16 km;
    memcpy(&km, m + 16, 2);
    km = (s16)(km + km * a->better[0] * 3 / 100);
    memcpy(m + 16, &km, 2);
}

/* ---- the flight ---- */

void skin_models(u32 pack)
{
    enum { MODELS = 12, MOST = 33000 };
    const Ace *const a = skin(s_worn);
    u8 *const there = a ? mem_ptr(pack, MOST) : NULL;
    const UnitModel *m;
    u8 *const model = there ? painted(a, NEMO, &m) : NULL;
    if (!model) { s_worn = 0; return; }
    free(model);
    paint_player(there, UNIT_PAGE | 0x20u | page_of(NEMO), colours_of(NEMO));
}
u32 skin_record(u32 at)
{
    s_record = 0;
    if (!s_worn && !(duo_on() && skin((s32)ahab_plane()))) return at;
    s_record = (at + 3) & ~3u;
    return s_record + 2 * RECORD;
}

static void part(u8 *record, u32 at, s32 hundredths)
{
    s32 v;
    memcpy(&v, record + at, 4);
    v += (s32)((float)v * (float)hundredths * 0.01f + (hundredths < 0 ? -0.5f : 0.5f));
    memcpy(record + at, &v, 4);
}
/* A step is some six parts in a hundred; the records (800B2DA8h) as
 * docs/AIRCRAFT_IMPORT.md, "Their numbers", has them. */
u32 skin_flying(u32 record, bool ahab)
{
    const Ace *const a = s_record ? skin(ahab ? (s32)ahab_plane() : s_worn) : NULL;
    const u32 at = s_record + (ahab ? RECORD : 0);
    u8 *const to = a ? mem_ptr(at, RECORD) : NULL;
    if (!to) return record;
    memcpy(to, mem_ptr(record, RECORD), RECORD);
    const s32 power = a->better[0], attack = a->better[1], stability = a->better[2], mobility = a->better[3], armour = a->better[4];
    static const u8 k_push[3] = { 0x48, 0x4C, 0x50 }, k_speed[4] = { 0x30, 0x34, 0x3C, 0x40 }, k_turn[4] = { 0, 4, 8, 12 };
    if (power) {
        for (u32 k = 0; k < 3; ++k) part(to, k_push[k], k ? power : 6 * power);
        for (u32 k = 0; k < 4; ++k) part(to, k_speed[k], 3 * power);
    }
    if (stability) { part(to, 0x10, 9 * stability); part(to, 0x70, 9 * stability); }
    if (mobility) for (u32 k = 0; k < 4; ++k) part(to, k_turn[k], 6 * mobility);
    if (attack) {
        s32 v[2];                       /* how near a lock has to be; missiles */
        memcpy(v, to + 116, sizeof v);
        v[0] += 15 * attack; v[1] += 9 * attack;
        memcpy(to + 116, v, sizeof v);
    }
    if (armour) {                       /* what a missile takes, of a hundred */
        s16 v;
        memcpy(&v, to + 138, 2);
        v = (s16)AC3_MAX(1, v - 3 * armour);
        memcpy(to + 138, &v, 2);
    }
    return at;
}
