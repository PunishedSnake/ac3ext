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

static u8 s_list[200];                  /* (the menu's own has room for 64) */

static u32 game_of(u32 id) { const Plane *const p = plane((s32)id); return p ? p->like : id; }
static u32 group_of(u32 id) { return o2_aircraft_group(0, (s32)game_of(id)); }
s32 o2x_hangar_id(u32 index) { return index < sizeof s_list ? s_list[index] : 0; }
void o2x_hangar_only(u32 id) { s_list[0] = (u8)id; mem_w16(mem_r32(K_MENU) + M_LIST, id); }
static u32 id_at(s32 index) { return (u32)o2x_hangar_id((u32)index); }
static u32 chosen(void) { return AC3_MAX(1u, id_at(mem_r32s(mem_r32(K_MENU) + M_INDEX))); }
static u32 family_of(u32 id)
{
    if (plane((s32)id)) return 256u + plane((s32)id)->family;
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
    u32 n = 0;
    for (u32 k = 0; k < sizeof k_family; ++k) {
        const u32 id = k_family[k];
        if (id && (mem_r8(scene + 0x974 + id) == 1 || jailbroken() || g_setting[SET_RESEARCH_SIMULATOR])) { mem_w16(list + 2 * n, id); s_list[n++] = (u8)id; }
    }
    /* (they are for the simulator alone: the story has its own to give) */
    if (mem_r32(scene + 0x96C) & 16u) for (u32 k = 0; k < planes() && n < sizeof s_list; ++k) s_list[n++] = (u8)(PLANE_FIRST + k);
    return n;
}

/* Left, right: another aircraft; up, down: another version. True if so. */
bool o2x_hangar_step(u32 repeat)
{
    const u32 menu = mem_r32(K_MENU);
    const s32 now = mem_r32s(menu + M_INDEX), count = mem_r16s(menu + M_COUNT);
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
    const u32 menu = mem_r32(K_MENU), id = chosen();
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

/* where its measures are (24 bytes in the game's memory) */
u32 o2x_hangar_measures(void)
{
    const u32 id = chosen(), menu = mem_r32(K_MENU);
    const Plane *const p = plane((s32)id);
    if (!p && group_of(id) != 4) return mem_r32(menu + M_MEASURES) + MEASURES * o2x_hangar_model();
    const u32 selector = mem_r32(K_SELECTOR), a = selector + OWN, at = mem_r32(selector + 8) == a ? a + MEASURES : a;
    for (u32 k = 0; k < MEASURES; ++k) mem_w8(at + k, p ? p->measures[k] : s_measures[k_made_of[id - 31]][k]);
    return at;
}

/* If there are more versions of it: which one this is, beside MODEL-ID, and on
 * the panel with PREV and NEXT the other two arrows, above and below the
 * circle. */
static void versions_text(u32 which, u32 count)
{
    if (count < 2 || !kit_ready(false)) return;
    char text[16];
    snprintf(text, sizeof text, "%u/%u", (unsigned)which + 1, (unsigned)count);
    enum { RIGHT = 299, HEAD = 55, MIDDLE = 71, ABOVE = 358, BELOW = 401, HIGH = 6 };
    kit_face(FACE_HEAD, RIGHT - kit_face_width(FACE_HEAD, text), HEAD, 40, text, KIT_WHITE);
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
    s32 first = now, last = now;
    while (first > 0 && family_of(id_at(first - 1)) == family) --first;
    while (last < count - 1 && family_of(id_at(last + 1)) == family) ++last;
    versions_text((u32)(now - first), (u32)(last - first + 1));
}

/* ---- the MODEL DISPLAY of EXTRA (model_states.c) ----
 * Its 48 models are 32, the others the same aircraft in the colours of another
 * owner or pilot, or with its booster. The same way through them as here: left
 * and right to another aircraft, up and down through its versions. */
static const u8 k_model[] = {           /* the display's numbers, a 255 after each aircraft */
    0, 19, 255, 1, 20, 255, 2, 255, 3, 4, 255, 5, 255, 6, 7, 255, 8, 255, 9, 45, 255, 10, 11, 255,             /* F/A-18I .. RF-12A2 */
    17, 255, 18, 255, 23, 24, 255, 25, 46, 255,                                                             /* EF2000E .. Su-43 */
    28, 21, 255, 29, 22, 255, 30, 31, 255, 32, 255, 33, 34, 47, 255, 35, 36, 255, 37, 39, 40, 255, 38, 255,      /* R-101 .. XR-900 */
    43, 255, 44, 255,                                                                                       /* X-49, UI-4054 */
    12, 26, 255, 13, 255, 14, 255, 15, 255, 16, 255, 27, 255, 41, 255, 42, 255,                                  /* C-17B .. R-701 */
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
void o2x_model_text(u32 id)
{
    u32 first;
    const u32 n = model_versions(id, &first);
    versions_text(model_which(id, first), n);
}
