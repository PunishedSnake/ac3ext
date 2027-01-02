/*
 * ports/o2_c/free_hangar.c - the Mission Simulator's hangar with everything
 * the campaign's has: the aircraft's model, its measures and its chart.
 *
 * The original shows three lines of text there. It has all that is needed for
 * more: the models lie in five packs (UPEO, General Resource, Neucom,
 * Ouroboros, and six other fits of earlier aircraft), its loader can put
 * another pack in the place of the one that is there (o2_aircraft_load_begin,
 * mode 1), and it keeps the group of the aircraft shown (menu + C4h), always 0.
 *
 * What it calls 36 aircraft are 22, some of them in the colours of another
 * owner or in another fit (R-103 of Neucom and of Ouroboros, and the "C" one).
 * A JAILBREAK pilot (jailbreak.c) has this hangar in the story, and all of them.
 * Here left and right go from aircraft to aircraft, up and down through the
 * versions of it the pilot has.
 *
 * An ace who has been shot down leaves his aircraft: one more version of the one
 * it is, in the story's hangar too (skins.c).
 *
 * After them in the simulator come those of another game (planes.c): their
 * numbers go on from 36, and each has a like aircraft of this game's, whose
 * pack is loaded and whose number everybody else is given.
 *
 * The sixth pack's table of measures is a copy of the fourth's, for other
 * aircraft: its six have those of the aircraft they are made of.
 */
#include "logic/menu_kit.h"
#include "logic/menu_words.h"
#include "logic/settings.h"
#include "logic/free_flight.h"
#include "logic/planes.h"
#include "logic/skins.h"

#define K_MENU     0x80112DC4u
#define K_SELECTOR 0x80112E10u
#define K_LOADER   0x800BCE50u
enum { M_LIST = 0x1E0, M_COUNT = 0x262, M_INDEX = 0xC0, M_GROUP = 0xC4, M_PHASE = 0x1C6, M_MEASURES = 0xB8, MEASURES = 24, OWN = 0x13C };

/* every aircraft and its versions, a 0 after each; R-352 flies in space only */
static const u8 k_family[] = {
    1, 12, 0, 2, 13, 0, 3, 0, 4, 31, 0, 5, 0, 6, 32, 0, 7, 0, 8, 28, 0, 9, 0,
    10, 0, 11, 0, 16, 33, 0, 17, 29, 0,
    18, 14, 0, 19, 15, 0, 20, 34, 0, 21, 0, 22, 30, 35, 0, 23, 36, 0, 25, 0,
    26, 0, 27, 0,
};
static const u8 k_first[5] = { 10, 1, 18, 26, 31 };          /* the groups' first aircraft */
static const u8 k_made_of[6] = { 4, 6, 16, 20, 22, 23 };     /* what 31 to 36 are other fits of */
static u8 s_measures[FF_AIRCRAFT_LAST + 1][MEASURES];
static bool s_known[FF_AIRCRAFT_LAST + 1];

bool o2x_free_hangar(void) { return (mem_r32(mem_r32(G_SCENE) + 0x96C) & 16u) != 0 || jailbroken(); }

/* The guest list ends at the saved selection. Expanded rows live only on the EE. */
enum { GUEST_ROWS = (0x260 - M_LIST) / 2 };
static struct { u8 length, id[ROSTER_LIMIT]; } s_list;

static u32 game_of(u32 id) { const Plane *const p = plane((s32)id); return p ? p->like : (u32)skin_base((s32)id); }
static u32 group_of(u32 id) { return o2_aircraft_group(0, (s32)game_of(id)); }
s32 o2x_hangar_id(u32 index) { return index < s_list.length ? s_list.id[index] : 0; }
void o2x_hangar_only(u32 id) { s_list.length = 1; s_list.id[0] = (u8)id; mem_w16(mem_r32(K_MENU) + M_LIST, id); }
static u32 id_at(s32 index) { return (u32)o2x_hangar_id((u32)index); }
u32 o2x_hangar_base(u32 index) { return game_of(id_at((s32)index)); }
static u32 chosen(void) { return AC3_MAX(1u, id_at(mem_r32s(mem_r32(K_MENU) + M_INDEX))); }
static u32 family_of(u32 id)
{
    if (plane((s32)id)) return 256u + plane((s32)id)->family;
    id = game_of(id);
    u32 f = 0;
    for (u32 k = 0; k < sizeof k_family; ++k) {
        if (k_family[k] == id) return f;
        f += !k_family[k];
    }
    return 255;
}

/* the aircraft the pilot has, version beside version; the count comes back */
u32 o2x_hangar_list(void)
{
    const u32 scene = mem_r32(G_SCENE), list = mem_r32(K_MENU) + M_LIST;
    const bool all = jailbroken() || g_setting[SET_RESEARCH_SIMULATOR];
    u32 n = 0;
    for (u32 k = 0; k < sizeof k_family && n < ROSTER_LIMIT; ++k) {
        const u32 id = k_family[k];
        if (id && (all || mem_r8(scene + 0x974 + id) == 1)) s_list.id[n++] = (u8)id;
        /* Keep each family's skins after its base versions. */
        for (u32 v = k; !id && v && k_family[v - 1]; --v) {
            const u8 base = k_family[v - 1];
            if (all || mem_r8(scene + 0x974 + base) == 1)
                n += skins_on(base, s_list.id + n, ROSTER_LIMIT - n);
        }
    }
    if (mem_r32(scene + 0x96C) & 16u)
        for (u32 k = 0; k < planes() && n < ROSTER_LIMIT; ++k) s_list.id[n++] = (u8)(PLANE_FIRST + k);
    if (!n) s_list.id[n++] = FF_AIRCRAFT_FIRST;
    s_list.length = (u8)n;
    for (u32 i = 0; i < GUEST_ROWS; ++i)
        mem_w16(list + 2 * i, i < n ? game_of(s_list.id[i]) : 0);
    return n;
}

u32 o2x_hangar_every(u8 *id, u32 most)
{
    u32 n = 0;
    for (u32 k = 0; k < sizeof k_family && n < most; ++k) if (k_family[k]) id[n++] = k_family[k];
    for (u32 k = 0; k < planes() && n < most; ++k) id[n++] = (u8)(PLANE_FIRST + k);
    return n;
}

/* Left, right: another aircraft; up, down: another version. True if so. */
bool o2x_hangar_step(u32 repeat)
{
    const u32 menu = mem_r32(K_MENU);
    const s32 now = mem_r32s(menu + M_INDEX), count = mem_r16s(menu + M_COUNT);
    if (now < 0 || now >= count || count != s_list.length) return false;
    const u32 family = family_of(id_at(now));
    s32 to = now;
    if (repeat & 12u) {
        const s32 by = (repeat & 8u) ? 1 : count - 1;
        for (s32 k = 0; k < count && family_of(id_at(to)) == family; ++k) to = (to + by) % count;
        while (to > 0 && family_of(id_at(to - 1)) == family_of(id_at(to))) --to;       /* its first version */
    } else if (repeat & 3u) {
        s32 first = now, last = now;
        while (first > 0 && family_of(id_at(first - 1)) == family) --first;
        while (last < count - 1 && family_of(id_at(last + 1)) == family) ++last;
        to = (repeat & 2u) ? (now < last ? now + 1 : first) : now > first ? now - 1 : last;
    }
    if (to == now) return false;
    mem_w32(menu + M_INDEX, (u32)to);
    return true;
}

/* the largest pack: the one place all of them are loaded to (o2_aircraft_load_begin) */
u32 o2x_hangar_room(void)
{
    const u32 list = mem_r32(K_LOADER) + 96, keep = mem_r32(list);
    u32 most = 0;
    for (u32 g = 0; g < 5; ++g) {
        mem_w32(list, (u32)mem_r16s(0x80109840u + 2 * g));
        most = AC3_MAX(most, records_size(list, 1));
    }
    mem_w32(list, keep);
    return most;
}

/* a pack is there: its measures are kept, for the fits that are made of these */
void o2x_hangar_loaded(void)
{
    const u32 menu = mem_r32(K_MENU), group = mem_r32(menu + M_GROUP), at = mem_r32(menu + M_MEASURES);
    if (!o2x_free_hangar() || group > 3) return;
    for (u32 id = k_first[group]; id <= FF_AIRCRAFT_LAST && group_of(id) == group; ++id) {
        for (u32 k = 0; k < MEASURES; ++k) s_measures[id][k] = mem_r8(at + MEASURES * (id - k_first[group]) + k);
        s_known[id] = true;
    }
}

/* the pack of the aircraft chosen; true while another one is needed first */
bool o2x_hangar_load(void)
{
    const u32 menu = mem_r32(K_MENU), id = game_of(chosen());
    if (mem_r16s(menu + M_PHASE) != 3) return true;
    u32 want = group_of(id);
    if (want == 4 && !s_known[k_made_of[id - 31]]) want = group_of(k_made_of[id - 31]);
    if (mem_r32(menu + M_GROUP) == want) return false;
    mem_w32(menu + M_GROUP, want);
    mem_w16(menu + M_PHASE, 0);
    return true;
}
u32 o2x_hangar_model(void) { const u32 id = game_of(chosen()); return id - k_first[group_of(id)]; }
/* one of another game: its pictures and its model, there; false if it is none */
bool o2x_hangar_plane(u32 to)
{
    if (!planes()) return false;
    const s32 id = (mem_r32(mem_r32(G_SCENE) + 0x96C) & 16u) ? (s32)chosen() : 0;      /* (0: the story's hangar, which has none of them) */
    const Plane *const p = plane(id);
    return plane_shown(id) && plane_read(to, p->model_at, p->model_size);
}

/* One of the game's 36 out of whichever pack has it, once they are all read
 * ahead, or one of the other game's out of its file: its pictures up, its model
 * to `to`, its measures to `measures` (for the wingmen's page: the hangar's own
 * pack stays where it is). */
bool o2x_hangar_any(u32 id, u32 to, u32 measures)
{
    const Plane *const p = plane((s32)id);
    if (p) {
        u8 *const numbers = mem_ptr(measures, MEASURES);
        if (!numbers || !plane_shown((s32)id) || !plane_read(to, p->model_at, p->model_size)) return false;
        memcpy(numbers, p->measures, MEASURES);
        return true;
    }
    if (!id || id > FF_AIRCRAFT_LAST) return false;
    static const u8 k_end[5] = { 18, 10, 26, 31, 37 };
    u32 pack_of(u32 k) { u32 g = 0; while (k < k_first[g] || k >= k_end[g]) ++g; return g; }
    u32 word(const u8 *at) { u32 v; memcpy(&v, at, 4); return v; }
    const u32 g = pack_of(id), like = g == 4 ? k_made_of[id - 31] : id, from = pack_of(like);
    u32 bytes, other;
    const u8 *const pack = pantry_pack_at(g, &bytes), *const table = pantry_pack_at(from, &other);
    if (!pack || !table) return false;
    /* (a directory: how many, then where each is, from its own beginning) */
    const u32 list = word(pack + 8), n = word(pack + list) & 0xFFFFu, k = id - k_first[g];
    if (k >= n) return false;
    const u32 at = list + word(pack + list + 4 + 4 * k), end = k + 1 < n ? list + word(pack + list + 8 + 4 * k) : bytes;
    const u32 row = word(table + 4) + MEASURES * (like - k_first[from]);
    if (at >= end || end > bytes || row + MEASURES > other) return false;
    const u32 room = mem_alloc(end - at);
    u8 *const there = mem_ptr(room, end - at), *const numbers = mem_ptr(measures, MEASURES);
    if (there && numbers) {
        memcpy(there, pack + at, end - at);
        memcpy(numbers, table + row, MEASURES);
        const u32 own = ld_relocate_dir(room);
        o2_upload_menu_palette(mem_r32(own));
        ulz_decode(mem_r32(own + 4), to);
    }
    heap_set(room);
    return there && numbers;
}

/* where its measures are (24 bytes in the game's memory) */
static u32 measures_put(const u8 m[MEASURES])
{
    const u32 selector = mem_r32(K_SELECTOR), a = selector + OWN, at = mem_r32(selector + 8) == a ? a + MEASURES : a;
    for (u32 k = 0; k < MEASURES; ++k) mem_w8(at + k, m[k]);
    return at;
}
u32 o2x_hangar_measures(void)
{
    const u32 id = chosen(), is = game_of(id), at = mem_r32(mem_r32(K_MENU) + M_MEASURES) + MEASURES * o2x_hangar_model();
    const Plane *const p = plane((s32)id);
    return p ? measures_put(p->measures) : group_of(is) == 4 ? o2x_skin_measures((s32)id, 0, s_measures[k_made_of[is - 31]]) : o2x_skin_measures((s32)id, at, NULL);
}
/* an ace's: a little better in this and that than what is at `at`, or in `m` */
u32 o2x_skin_measures(s32 id, u32 at, const u8 *m)
{
    if (at && !skin(id)) return at;
    u8 own[MEASURES];
    for (u32 k = 0; k < MEASURES; ++k) own[k] = m ? m[k] : (u8)mem_r8(at + k);
    skin_measures(id, own);
    return measures_put(own);
}
/* the ace's whose aircraft is shown, 0: nobody's */
s32 o2x_hangar_skin(void) { const s32 id = o2x_free_hangar() ? (s32)chosen() : skin_hangar(); return skin(id) ? id : 0; }

/* If there are more versions of it: which one this is, beside MODEL-ID, and on
 * the panel with PREV and NEXT the other two arrows, above and below the
 * circle. */
static void versions_text(u32 which, u32 count, const char *whose)
{
    if (count < 2 || !kit_ready(false)) return;
    char text[16];
    snprintf(text, sizeof text, "%u/%u", (unsigned)which + 1, (unsigned)count);
    enum { LEFT = 211, RIGHT = 299, HEAD = 55, ROOM = 64, MIDDLE = 71, ABOVE = 358, BELOW = 401, HIGH = 6 };
    kit_face(FACE_HEAD, RIGHT - kit_face_width(FACE_HEAD, text), HEAD, 40, text, KIT_WHITE);
    if (whose) {                        /* an ace's: his name over the head of the box */
        kit_face(FACE_HEAD, LEFT, HEAD, ROOM, whose, KIT_WHITE);
        kit_box(LEFT - 3, HEAD - 7, ROOM + 4, 14, KIT_BLACK);
    }
    for (s32 k = 0; k < HIGH; ++k) {    /* (from their points on; the outer texel of every second row half as bright) */
        const s32 half = (k + 2) / 2;
        for (u32 down = 0; down < 2; ++down) {
            const s32 y = down ? BELOW - k : ABOVE + k;
            kit_box(MIDDLE - half, y, 2 * half, 1, 0xC0C0C0u);
            if (k & 1) { kit_box(MIDDLE - half - 1, y, 1, 1, 0x606060u); kit_box(MIDDLE + half, y, 1, 1, 0x606060u); }
        }
    }
}
/* The TLS has the plasma beam's place among the weapons (tls.c), and this is
 * what stands under the aircraft while that is chosen. */
void o2x_hangar_weapon_text(void)
{
    const Plane *const p = plane_flown();
    if (!p || !p->tls || mem_r8(mem_r32(K_SELECTOR) + 0x119) != 11 || !kit_ready(false)) return;
    enum { LEFT = 26, WIDE = 108, MIDDLE = 382, HIGH = 20 };
    const char *const name = menu_say("TLS");
    const s32 wide = AC3_MIN(kit_face_width(kit_say_face(), name), (s32)WIDE);
    kit_say(LEFT + (WIDE - wide) / 2, MIDDLE, WIDE, name, KIT_BLACK);       /* (what is put down later lies under it) */
    kit_box(LEFT - 4, MIDDLE - HIGH / 2, WIDE + 8, HIGH, KIT_CREAM);
}
void o2x_hangar_text(void)
{
    const u32 menu = mem_r32(K_MENU), family = family_of(chosen());
    const s32 now = mem_r32s(menu + M_INDEX), count = mem_r16s(menu + M_COUNT);
    if (now < 0 || now >= count || count != s_list.length) return;
    s32 first = now, last = now;
    while (first > 0 && family_of(id_at(first - 1)) == family) --first;
    while (last < count - 1 && family_of(id_at(last + 1)) == family) ++last;
    versions_text((u32)(now - first), (u32)(last - first + 1), skin((s32)chosen()) ? skin((s32)chosen())->name : NULL);
}
/* the story's, whose list knows nothing of the aces' */
void o2x_story_hangar_text(s32 base)
{
    u8 id[ACE_LIMIT];
    const u32 n = skins_on(base, id, sizeof id);
    u32 which = 0;
    for (u32 k = 0; k < n; ++k) if (id[k] == skin_hangar()) which = k + 1;
    versions_text(which, n + 1, which ? skin(skin_hangar())->name : NULL);
}

/* ---- the MODEL DISPLAY of EXTRA (model_states.c) ----
 * Its 48 models are 32, the others the same aircraft in the colours of another
 * owner or pilot, or with its booster. The same way through them as here: left
 * and right to another aircraft, up and down through its versions.
 *
 * The box of measures beside them was never filled: no code of the original
 * asks for what is to be in it. But the pack its page comes from begins with a
 * table for that, 51 rows as the hangar has them, for the transports, the
 * helicopters and the boosters too. An aircraft that can be flown has what the
 * hangar says of it, all others their row. (The rows of the first kind agree
 * but for the top speeds, which are those of an earlier version of the game.) */
static const u8 k_model[] = {           /* the display's numbers, a 255 after each aircraft */
    0, 19, 255, 1, 20, 255, 2, 255, 3, 4, 255, 5, 255, 6, 7, 255, 8, 255, 9, 45, 255, 10, 11, 255,             /* F/A-18I .. RF-12A2 */
    17, 255, 18, 255, 23, 24, 255, 25, 46, 255,                                                             /* EF2000E .. Su-43 */
    28, 21, 255, 29, 22, 255, 30, 31, 255, 32, 255, 33, 34, 47, 255, 35, 36, 255, 37, 39, 255, 38, 255,          /* R-101 .. XR-900 */
    43, 255, 44, 255,                                                                                       /* X-49, UI-4054 */
    12, 26, 255, 13, 255, 14, 255, 15, 255, 16, 255, 27, 255, 40, 255, 41, 255, 42, 255,                         /* C-17B .. R-701 */
};
static u32 model_versions(u32 id, u32 *first)    /* where its aircraft's row begins, and how long it is */
{
    u32 at = 0, n = 0;
    while (at < sizeof k_model && k_model[at] != id) ++at;
    if (at == sizeof k_model) at = 0;
    while (at && k_model[at - 1] != 255) --at;
    while (k_model[at + n] != 255) ++n;
    *first = at;
    return n;
}
static u32 model_which(u32 id, u32 first) { u32 k = 0; while (k_model[first + k] != id && k_model[first + k] != 255) ++k; return k; }
u32 o2x_model_step(u32 id, u32 pressed)
{
    u32 first;
    const u32 n = model_versions(id, &first), which = model_which(id, first);
    if (pressed & 8u) return k_model[(first + n + 1) % sizeof k_model];
    if (pressed & 4u) { (void)model_versions(k_model[(first + sizeof k_model - 2) % sizeof k_model], &first); return k_model[first]; }
    if (pressed & 2u) return k_model[first + (which + 1) % n];
    if (pressed & 1u) return k_model[first + (which + n - 1) % n];
    return id;
}

/* what the hangar calls each model; 0: nobody flies it */
enum { MODELS = 48, ROWS = 51, HEAD_WORDS = 64, BOX = 5 };
static const u8 k_flown_as[MODELS] = {
    1, 2, 3, 4, 4, 5, 6, 6, 7, 8, 9, 0,  0, 0, 0, 0, 0,  10, 11, 12, 13, 14, 15, 16, 16, 17,  0, 0,
    18, 19, 20, 20, 21, 22, 22, 23, 23, 24,  25,  0, 0, 0, 0,  26, 27, 28, 29, 30,
};
/* the table has the R-531 and two airships as well, and goes by the makers to the end */
static u32 model_row(u32 id)
{
    static const u8 k_row[MODELS - 38] = { 43, 38, 39, 41, 42, 44, 45, 48, 49, 50 };
    return id < 38 ? id : id < MODELS ? k_row[id - 38] : 0;
}
/* What these are is not in the table: its rows have no class and no chart. */
static const char *model_kind(u32 id)
{
    switch (id) {
    case 11: case 39: return "BOOSTER";
    case 12: case 26: case 40: return "TRANSPORT";
    case 13: return "BOMBER";
    case 14: case 42: return "HELICOPTER";
    case 15: return "TILTROTOR";
    case 16: return "TANKER";
    case 27: return "AIRLINER";
    case 41: return "SPACEPLANE";
    default: return NULL;
    }
}

static struct { s32 was[BOX], now[BOX]; u8 armour, class, id; bool any; u32 heads; } s_box;

static u32 model_table(void)
{
    const u32 directory = mem_r32(mem_r32(K_MENU) + 28);
    if (directory >> 28 != 8) return 0;
    const u32 at = mem_r32(directory);
    return at >> 28 == 8 && mem_r32(directory + 4) - at == ROWS * MEASURES ? at : 0;
}
/* The page opens. The hangar's packs begin with their measures: that much of
 * them is read before the first model. */
void o2x_model_begin(void)
{
    s_box = (__typeof__(s_box)){ .armour = 6, .class = 6 };
    for (u32 id = 1; id <= 30; ++id) if (!s_known[id]) s_box.heads = 1;
    if (!s_box.heads) return;
    s_box.heads = mem_alloc(4 * 4 * HEAD_WORDS);
    for (u32 g = 0; g < 4; ++g) ld_request_head((u32)mem_r16s(0x80109840u + 2 * g), s_box.heads + 4 * HEAD_WORDS * g, HEAD_WORDS);
}
static void heads_there(void)
{
    if (!s_box.heads) return;
    for (u32 g = 0; g < 4; ++g) {
        const u32 pack = s_box.heads + 4 * HEAD_WORDS * g, at = pack + mem_r32(pack + 4), first = k_first[g];
        if (mem_r32(pack + 4) != 12) continue;                          /* (a directory of two, and then they) */
        for (u32 id = first; id <= 30 && group_of(id) == g; ++id) {
            for (u32 k = 0; k < MEASURES; ++k) s_measures[id][k] = mem_r8(at + MEASURES * (id - first) + k);
            s_known[id] = true;
        }
    }
    s_box.heads = 0;
}
/* The plate of the R-501 has the name of the R-352's booster, which is the model
 * before it: it was drawn by mistake. The strip with the names for the page that
 * shows a model whole has the right one, in the same letters: they are taken from
 * there, the word below its number and smaller, as on the other plates. */
enum { RHINCODON = 40, STRIP_W = 156, STRIP_H = 19, PLATE_W = 92, PLATE_H = 44, PAPER = 14 };
u32 display_index4(u32 tpage, u32 u, u32 v);
static void rhincodon_plate(void)
{
    static u8 s_strip[STRIP_H][STRIP_W];
    const u32 page = dr_page(832, 256, 0, 0);
    s32 from[2] = { 0, 0 }, to[2] = { 0, 0 }, words = 0, empty = 99;    /* where each word begins and ends */
    for (s32 x = 0; x < STRIP_W; ++x) {
        u32 ink = 0;
        for (u32 y = 0; y < STRIP_H; ++y) ink |= s_strip[y][x] = (u8)display_index4(page, (u32)x, y);
        if (!ink) { ++empty; continue; }
        if (empty > 3 && ++words <= 2) from[words - 1] = x;
        if (words <= 2) to[words - 1] = x + 1;
        empty = 0;
    }
    if (words != 2) return;
    GUEST_FRAME(f, 0x20);
    const u32 rect = FRAME_AT(f, 0x10), buf = mem_alloc(PLATE_W / 2 * PLATE_H);
    for (u32 at = 0; at < PLATE_W / 2 * PLATE_H; ++at) mem_w8(buf + at, PAPER * 0x11);
    static const struct { u8 top, share; } k_word[2] = { { 3, 16 }, { 28, 12 } };      /* share: 16ths of its size */
    for (u32 k = 0; k < 2; ++k) {
        const s32 n = k_word[k].share, wide = (to[k] - from[k]) * n / 16, high = STRIP_H * n / 16, left = (PLATE_W - wide) / 2;
        if (left < 0) break;
        for (s32 y = 0; y < high; ++y) for (s32 x = 0; x < wide; ++x) {
            u32 sum = 0;                                                /* (four samples of each texel's place) */
            for (s32 s = 0; s < 4; ++s) sum += s_strip[(4 * y + 1 + 2 * (s >> 1)) * 4 / n][from[k] + (4 * x + 1 + 2 * (s & 1)) * 4 / n];
            const u32 at = (u32)(left + x), to8 = buf + PLATE_W / 2 * (k_word[k].top + (u32)y) + (at >> 1), grey = PAPER - sum * PAPER / 60;
            mem_w8(to8, at & 1 ? (mem_r8(to8) & 0x0Fu) | grey << 4 : (mem_r8(to8) & 0xF0u) | grey);
        }
    }
    mem_w16(rect, 832); mem_w16(rect + 2, 468); mem_w16(rect + 4, PLATE_W / 4); mem_w16(rect + 6, PLATE_H);
    psx_load_image(rect, buf);
    heap_set(buf);
}
/* the model asked for is there */
void o2x_model_there(u32 id)
{
    heads_there();
    if (id == RHINCODON) rhincodon_plate();
    const u32 as = id < MODELS ? k_flown_as[id] : 0, table = model_table();
    u8 m[MEASURES] = { 0 };
    if (as && s_known[as]) memcpy(m, s_measures[as], sizeof m);
    else if (table) for (u32 k = 0; k < MEASURES; ++k) m[k] = mem_r8(table + MEASURES * model_row(id) + k);
    s16 three[3]; s32 weight; s16 speed;
    memcpy(three, m + 6, sizeof three); memcpy(&weight, m + 12, sizeof weight); memcpy(&speed, m + 16, sizeof speed);
    const s32 to[BOX] = { three[0], three[1], three[2], weight, speed };
    memcpy(s_box.was, s_box.any ? s_box.now : to, sizeof to);
    memcpy(s_box.now, to, sizeof to);
    s_box.any = weight != 0;
    s_box.id = (u8)id;
    s_box.armour = s_box.any ? m[18] : 6;                               /* (6: there is no picture for it) */
    s_box.class = s_box.any && !model_kind(id) ? m[19] : 6;
}
/* every picture the page is there: its numbers run from the last model's to this one's as it comes */
void o2x_model_box(void)
{
    o2_flag(5, s_box.armour); o2_flag(6, s_box.class);
    if (!s_box.any) return;
    s32 numbers[BOX];
    const s32 part = o2_fade_state(2) == 1 ? o2_fade_value(2) : 25;
    for (u32 k = 0; k < BOX; ++k) numbers[k] = s_box.was[k] && s_box.now[k] ? s_box.was[k] + (s_box.now[k] - s_box.was[k]) * part / 25 : s_box.now[k];
    o2x_measures_text(numbers);
    if (!numbers[4]) {                                                  /* (the numbers' letters have no dash) */
        const s32 left = 25 - o2_fade_value(1), slide = -left * left * 325 / 625;
        for (s32 k = 0; k < 4; ++k) kit_box(slide + 68 + 6 * k, 307, 4, 2, 0xE5E5D5u);
    }
    if (o2_fade_state(8) != 2 || !kit_ready(false)) return;
    const char *const kind = model_kind(s_box.id);
    if (kind) {
        enum { MIDDLE = 253, WIDE = 82 };
        const char *const say = menu_say(kind);
        const u32 face = kit_say_face() == FACE_SAY_JP ? FACE_SAY_JP : FACE_CLASS;
        kit_face(face, MIDDLE - AC3_MIN(kit_face_width(face, say), (s32)WIDE) / 2, 153, WIDE, say, KIT_BLACK);
    }
}
void o2x_model_text(u32 id)
{
    u32 first;
    const u32 n = model_versions(id, &first);
    versions_text(model_which(id, first), n, NULL);
}
