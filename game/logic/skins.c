/*
 * logic/skins.c - the aircraft of an ace who has been shot down, for the player.
 *
 * It is one of the game's own in the ace's paint, and flies a little otherwise:
 * a step or two of what the hangar's chart shows (Ace.better, aces.c). In the
 * lists it has a number behind all others (SKIN_FIRST); whoever asks for the
 * player's aircraft gets the one that is under the paint, as with those of
 * Ace Combat 2 (planes.c).
 *
 * The flight and selector are painted on their own geometry. Only the
 * Versus unit slot takes a UNITS.BIN model, as for a stock opponent.
 */
#include "logic/skins.h"
#include "logic/duo.h"
#include "logic/own_mission.h"
#include "logic/port.h"
#include "logic/seat.h"
#include "tile_pages.h"

#include <malloc.h>
#include <math.h>
#include <stdlib.h>

extern void vram_read(int x, int y, int w, int h, u16 *dst, int stride) __attribute__((weak));
void rt_log(const char *fmt, ...);

enum { NEMO, AHAB, OF_ONE = 8, RECORD = 140 };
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
    u8 id[ACE_LIMIT];
    const s32 was = s_hangar, n = (s32)skins_on(base, id, sizeof id);
    s32 at = 0;                         /* 0: as it is */
    if (repeat & 12u) { s_hangar = 0; return false; }           /* (another aircraft: the list says whether there is one) */
    if (!(repeat & 3u) || !n) return false;
    for (s32 k = 0; k < n; ++k) if (id[k] == s_hangar) at = k + 1;
    at = (at + ((repeat & 2u) ? 1 : n)) % (n + 1);
    s_hangar = at ? id[at - 1] : 0;
    return s_hangar != was;
}

/* Ahab occupies a unit slot even with no skin. Paint the actual model
 * allocated for that slot. Never copy in a second model of guessed size. */
bool skin_ahab(s32 id, const UnitModel *m, u8 *model)
{
    const Ace *const a = skin(id);
    if (!a || !model || !m || m->kind != UNIT_FLIES || m->type != a->plane || !unit_texture_valid(m)) return false;
    const u32 who = AHAB;
    const u32 size = 8192u * m->squares, many = AC3_MIN(m->palettes, (u32)OF_ONE), page = page_of(who);
    u8 *const texels = memalign(64, size + 256);
    if (!s_page[who]) s_page[who] = memalign(64, TILE_PAGE_BYTES);
    const bool ok = texels && s_page[who] && unit_from_disc(texels, m->texture_at, size) && unit_from_disc(texels + size, m->palettes_at, 32 * many)
                 && paint_model(&a->paint, m->type, model, m->details, m->detail_at, texels, m->squares == 4 ? 128 : 64, texels + size, many, s_page[who], &g_unit_pages.colours[colours_of(who)]);
    free(texels);
    if (!ok) return false;
    g_unit_pages.page[page] = s_page[who];
    ++g_unit_pages.version[page];
    u16 clut[OF_ONE];
    for (u32 k = 0; k < OF_ONE; ++k) clut[k] = (u16)(colours_of(who) + k);
    unit_polygons_to(m, model, UNIT_PAGE | 0x20u | page_of(who), 0, 0, clut);
    return true;
}

/* Read the player's own panel texture after upload. The menu has already
 * replaced its CLUT with fade grey, so use the saved palette from assets.c. */
static bool own_skin(s32 id, u32 to, u32 bytes, bool flight)
{
    const Ace *const a = skin(id);
    u8 *const own = a && bytes && bytes <= 0x10000 ? mem_ptr(to, bytes) : NULL;
    if (!own || !vram_read) return false;
    const u32 page = page_of(NEMO), base = colours_of(NEMO);
    const int side = flight ? 256 : 128;
    const u32 size = (u32)(side * side / 2);
    if (!s_page[NEMO]) s_page[NEMO] = memalign(64, TILE_PAGE_BYTES);
    if (!s_page[NEMO]) return false;
    u16 *const pixels = memalign(64, size + 256);
    if (!pixels) return false;
    u16 *const pal = pixels + size / 2;
    vram_read(flight ? 704 : 768, 256, side / 4, side, pixels, side / 4);
    if (flight) vram_read(336, 312, 16, 8, pal, 16);
    else {
        const u32 menu = mem_r32(0x80112DC4u);
        const u8 *const saved = mem_ptr(mem_r32(menu + 0xD0), 256);
        if (!saved) { free(pixels); return false; }
        memcpy(pal, saved, 256);
    }
    const bool ok = paint_player(&a->paint, a->plane, own, bytes, flight, (const u8 *)pixels, (const u8 *)pal,
                                 UNIT_PAGE | 0x20u | page, base, s_page[NEMO], &g_unit_pages.colours[base]);
    free(pixels);
    if (!ok) return false;
    g_unit_pages.page[page] = s_page[NEMO];
    ++g_unit_pages.version[page];
    return true;
}

/* Stock panels fade through VRAM. Ace panels use a separate unit page whose
 * CLUT is looked up by colour. Keep its final colours for the reverse fade. */
static bool s_painted;
static u16 s_target[PAINTED_PALETTES][16];

void skin_shown(s32 id, u32 to, u32 bytes)
{
    s_painted = id && own_skin(id, to, bytes, false);
    if (s_painted) memcpy(s_target, &g_unit_pages.colours[colours_of(NEMO)], sizeof s_target);
}

void skin_preview_fade(u32 weight)
{
    if (!s_painted) return;
    u16 (*const out)[16] = &g_unit_pages.colours[colours_of(NEMO)];
    if (weight >= 25) {
        memcpy(out, s_target, sizeof s_target);
        return;
    }
    /* o2_upload_menu_palette fills the stock preview with 0xCE73 (19,19,19).
     * Preserve transparent texels and the opacity bit throughout the fade. */
    for (u32 row = 0; row < PAINTED_PALETTES; ++row) for (u32 i = 0; i < 16; ++i) {
        const u16 colour = s_target[row][i];
        u32 mixed = colour & 0x8000u;
        if (colour) for (u32 shift = 0; shift < 15; shift += 5) {
            const s32 last = (colour >> shift) & 31;
            mixed |= (u32)(19 + (last - 19) * (s32)weight / 25) << shift;
        }
        out[row][i] = (u16)mixed;
    }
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

void skin_models(u32 pack, u32 bytes)
{
    if (!own_skin(s_worn, pack, bytes, true)) {
        rt_log("skins: native paint unavailable for %d (%u bytes), keeping stock aircraft\n", s_worn, (unsigned)bytes);
        s_worn = 0;
    }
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
