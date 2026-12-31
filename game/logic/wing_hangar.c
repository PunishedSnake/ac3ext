/*
 * logic/wing_hangar.c - the hangar's third page: the wingmen.
 *
 * The original's hangar has two pages, the aircraft and its weapons. Behind
 * them, if somebody flies with the player in this mission (WINGMEN PAGE), there
 * is one like the second for each of them: his aircraft in the window with its
 * measures, turned and coloured as the player's own; his first order on the
 * upper card; his special weapon on the lower one, which is the game's own
 * card for it, with its bars and its name. It is made of the hangar's parts:
 * the same panel, frames, arrows, cards and sounds.
 *
 *   up, down      the card: aircraft, order, weapon
 *   left, right   another one
 *   circle        the next wingman, after the last one the mission
 *   cross         the one before, before the first the player's weapons
 *   START         the mission at once
 *
 * Who they are and what they fly stands in the mission's record, which the
 * hangar reads ahead while the player chooses (pantry.c). In it are the units:
 * those of the player's side with a pilot who has a name, and that are there
 * from the beginning, are the wingmen. In the story they can fly what the
 * player could take himself, and each the one he is known for; in the simulator
 * and after the JAILBREAK anything (wingmen.c, wing_choice). What is chosen is
 * kept by pilot and put on when the mission begins.
 *
 * The aircraft in the window are out of the five packs of the hangar, which are
 * read ahead as well; the pack of the player's stays in its place
 * (o2x_hangar_any). Those for the flight that the mission has no model of are
 * read here too, once they are chosen (wing_planes.c).
 */
#include "logic/dogfight.h"
#include "logic/duo.h"
#include "logic/seat.h"
#include "logic/menu_kit.h"
#include "logic/menu_words.h"
#include "logic/planes.h"
#include "logic/port.h"
#include "logic/settings.h"
#include "logic/wing_planes.h"

#define K_MENU     0x80112DC4u
#define K_SELECTOR 0x80112E10u
#define K_MISSION_RECORDS 0x800B0B08u
#define K_AIRCRAFT_RECORDS 0x800B0B84u  /* (mission_load.c, request_briefing) */
#define K_PHASE_UNITS 0x800B1FC0u       /* the units' group by the mission's part (air_phase_units) */

enum { CREW = 6, TYPES = 31, MEASURES = 24, S_STATE = 0, S_LEAVES = 2, S_NOW = 8, S_WAS = 12, S_OWN = 0x13C };
enum { PAD_UP = 1, PAD_DOWN = 2, PAD_LEFT = 4, PAD_RIGHT = 8, PAD_OK = 16, PAD_BACK = 32, PAD_START = 64 };     /* (scene + 300, 304) */
enum { ROW_PLANE, ROW_ORDER, ROW_WEAPON, ROWS };
enum { FADE_MODEL = 2, FADE_CARDS = 8, SLIDE = 10 };

typedef struct { u8 who, type; } Mate;  /* the pilot's number, and the aircraft the mission has him in */
static struct {
    s32 record;                         /* the mission's record all this is from, 0: none yet */
    bool known, none;                   /* it has been read; there is nothing to be had from it */
    u8 n;
    Mate mate[CREW];
    bool model[TYPES];                  /* aircraft it has the models of that can be lent */
} s_brief;
static struct {
    bool open, leaving;
    u8 at, row;
    u8 shown, want;                     /* the aircraft in the window: 0 the player's own */
    bool back;                          /* the player's weapons again, once his aircraft is there */
    s8 slide;                           /* the lower card is changing: ticks left, from the right or (-) from the left */
    u8 old;                             /* what it was */
    u8 measures[MEASURES];              /* the player's own */
} s_page;

static bool here(u32 type);             /* (what can be chosen: below) */
static u32  chosen(const Mate *m, s32 by);
static void offer(void);

/* ---- the mission's record ---- */

static s32 mission_here(void)
{
#if defined(AC3_SCRIPTED) || defined(AC3_DEBUG)
    if (g_setting[SET_RESEARCH_MISSION]) return g_setting[SET_RESEARCH_MISSION] - 1;        /* (as request_mission will) */
#endif
    return mem_r16s(mem_r32(G_SCENE) + SC_MISSION);
}
static s32 record_here(void)
{
    const s32 mission = mission_here();
    return mission >= 0 && mission < 60 ? mem_r16s(K_MISSION_RECORDS + 2 * (u32)mission) : 0;
}

/* the units of a mission's file, in the game's memory (units_parse) */
static void crew_read(u32 file)
{
    enum { SEVERAL = 3, TYPE_ROW = 16, FLIES_ROW = 40, UNIT = 44 };
    if (mem_r32(file) == SEVERAL) file += mem_r32(file + 4);            /* (three of them, one of which comes up: the same wingmen) */
    const u32 t = file + mem_r32(file + 4), units = t + 4 * mem_r32(t + 0x18), types = t + 4 * mem_r32(t + 0x1C), flies = file + mem_r32(file + 8);
    const u32 first = mem_r8(K_PHASE_UNITS), n = AC3_MIN(mem_r8(t + 8), 32u);
    for (u32 i = 2; i < n; ++i) {
        const u32 d = units + UNIT * i, type = mem_r8(d + 1), who = mem_r8(types + TYPE_ROW * mem_r8(d + 32) + 3);
        const u32 kind = mem_r32(flies + FLIES_ROW * mem_r8(d + 3)), comes = mem_r8(d + 30);
        if (mem_r8(d + 2) == 255) continue;
        if (!kind && type && type < TYPES) s_brief.model[type] = true;
        if (mem_r8(d) || !who || who >= 7 || (kind != 0 && kind != 2 && kind != 5) || (comes != first && comes != (first & 0xF0u))) continue;
        u32 k = 0;
        while (k < s_brief.n && s_brief.mate[k].who != who) ++k;
        if (k == s_brief.n && k < CREW) s_brief.mate[s_brief.n++] = (Mate){ (u8)who, (u8)type };
    }
}
static void brief(const u8 *at, u32 bytes)
{
    enum { UNITS = 7, ROOM = 0x10000 };
    u32 word(u32 k) { u32 v; memcpy(&v, at + k, 4); return v; }
    const u32 from = word(4 + 4 * UNITS), to = word(8 + 4 * UNITS);
    s_brief.known = true;
    s_brief.none = true;
    if ((word(0) & 0xFFFFu) <= UNITS + 1 || from >= to || to > bytes) return;
    const u32 room = mem_alloc(to - from + ROOM);
    u8 *const packed = mem_ptr(room, to - from);
    if (packed) {
        memcpy(packed, at + from, to - from);
        const u32 file = room + ((to - from + 3) & ~3u);
        ulz_decode(room, file);
        crew_read(file);
    }
    heap_set(room);
    if (duo_on() && mission_here() != 42) {     /* the second player, before the wingmen */
        s_brief.n = (u8)AC3_MIN(s_brief.n + 1u, (u32)CREW);
        memmove(&s_brief.mate[1], &s_brief.mate[0], (CREW - 1) * sizeof s_brief.mate[0]);
        s_brief.mate[0] = (Mate){ 7, (u8)ahab_own() };
    }
    s_brief.none = !s_brief.n;
    wing_mission(mission_here());
    offer();
}
/* Every tick of the hangar: the mission comes in, and with it who flies. */
void wing_hangar_ahead(void)
{
    wing_mission(mission_here());
    const s32 record = record_here();
    if (record != s_brief.record) {
        memset(&s_brief, 0, sizeof s_brief);
        s_brief.record = record;
    }
    if (mem_r16s(mem_r32(K_SELECTOR)) != SELECTOR_WINGMEN && mem_r16s(mem_r32(K_SELECTOR)) != 5) s_page.open = s_page.leaving = false;
    pantry_mission(record);
    const s32 state = mem_r16s(mem_r32(K_SELECTOR));                    /* (from the weapons' page on the aircraft is settled) */
    if (state == 4 || state == SELECTOR_WINGMEN) pantry_aircraft(mem_r16s(K_AIRCRAFT_RECORDS + 2u * mem_r16(mem_r32(G_SCENE) + SC_AIRCRAFT)));
    if (s_brief.known) {                /* (the aircraft that are not the mission's own: read while there is time) */
        u8 want[CREW];
        for (u32 k = 0; k < s_brief.n; ++k) want[k] = (u8)(here(chosen(&s_brief.mate[k], 0)) ? 0 : chosen(&s_brief.mate[k], 0));
        wing_planes_want(want, wing_hangar_wanted() ? s_brief.n : 0);
        return;
    }
    u32 bytes;
    bool failed;
    const u8 *const at = pantry_mission_at(&bytes, &failed);
    if (failed) s_brief.known = s_brief.none = true;
    else if (at) brief(at, bytes);
}

/* ---- what can be chosen ---- */

static const Mate *mate(void) { return &s_brief.mate[s_page.at]; }
static bool here(u32 type) { return type < TYPES && s_brief.model[type]; }
/* the one he will fly: `of` the lists' numbers, or the type the mission has him in */
static u32 chosen(const Mate *m, s32 by) { return wing_choice(m->who, m->type, wing_plane(m->who), by, here); }
static u32 plane_of(const Mate *m) { const u32 plane = chosen(m, 0); return plane ? plane : m->type; }
static u32 flies(void) { return plane_of(mate()); }
static u32 weapon(void) { return wing_weapon(mate()->who, (s32)wing_kind(flies())); }

/* What there is to choose from on this mission: in the simulator and after the
 * JAILBREAK everything, in the story what the player himself could take. */
static void offer(void)
{
    static u8 id[CREW_CHOICES];
    const u32 mission = (u32)mission_here();
    wing_offer((s32)mission, id, o2x_free_hangar() ? o2x_hangar_every(id, sizeof id) : o2_story_aircraft(mission, id));
}

/* ---- the page ---- */

static u32 selector(void) { return mem_r32(K_SELECTOR); }
static void show(u32 type)              /* the window's next one */
{
    if (!type) type = 16;               /* (the SU-35 is on no page of the hangar: it is built like the SU-37) */
    if (type == s_page.want) return;
    s_page.want = (u8)type;
    if (o2_fade_state(FADE_MODEL)) o2_fade_set(FADE_MODEL, 3, (u32)-1, (u32)-1);
}

static void own_again(void)             /* the player's */
{
    if (!s_page.want) return;
    s_page.want = 0;
    if (o2_fade_state(FADE_MODEL)) o2_fade_set(FADE_MODEL, 3, (u32)-1, (u32)-1);
}

bool wing_hangar_shown(void) { return s_page.open; }
bool wing_hangar_wanted(void)
{
    if (!g_setting[SET_WING_PAGE] || !g_settings_menu || (s_brief.known && s_brief.none)) return false;
    return mission_here() != 42;        /* (in orbit nobody flies along) */
}
/* after the player's weapons */
void wing_hangar_open(void)
{
    sound_play(91); sound_play(60);
    mem_w16(selector() + S_STATE, SELECTOR_WINGMEN);
    memset(&s_page, 0, sizeof s_page);
    wing_mission(mission_here());
    for (u32 k = 0; k < MEASURES; ++k) s_page.measures[k] = mem_r8(mem_r32(selector() + S_NOW) + k);
}
static void leave(void)                 /* into the mission, as o2_selector_confirm does */
{
    static const u8 k_fade[5] = { 8, 2, 8, 1, 7 };
    for (u32 k = 0; k < AC3_COUNT(k_fade); ++k) o2_fade_set(k_fade[k], 3, (u32)-1, (u32)-1);
    mem_w16(selector() + S_STATE, 5);
    mem_w16(selector() + S_LEAVES, 1);
    s_page.leaving = true;
    settings_commit();
}

/* the window is empty: the next aircraft into it */
static void window(void)
{
    const u32 a = selector() + S_OWN, to = mem_r32(selector() + S_NOW) == a ? a + MEASURES : a;
    bool there;
    if (s_page.want) there = o2x_hangar_any(s_page.want, mem_r32(selector() + 4), to);
    else {
        o2x_selector_model_load(true);
        for (u32 k = 0; k < MEASURES; ++k) mem_w8(to + k, s_page.measures[k]);
        there = true;
    }
    if (!there) return;                 /* (its pack is not here yet: again on the next tick) */
    s_page.shown = s_page.want;
    if (s_page.want) o2x_selector_model_there();
    mem_w32(selector() + S_WAS, mem_r32(selector() + S_NOW));
    mem_w32(selector() + S_NOW, to);
    o2_fade_set(FADE_MODEL, 1, 0, 25);
}

static void change(s32 by)
{
    switch (s_page.row) {
    case ROW_PLANE: {
        const u32 was = flies();
        wing_plane_set(mate()->who, chosen(mate(), by));
        if (flies() == was) return;
        show(flies());
        break;
    }
    case ROW_ORDER:
        wing_order_first(mate()->who, (wing_first_order(mate()->who) + (u32)(by < 0 ? WING_ORDERS - 1 : 1)) % WING_ORDERS);
        break;
    default:
        if (s_page.slide) return;
        s_page.old = (u8)weapon();
        wing_weapon_step(mate()->who, (s32)wing_kind(flies()), by);
        s_page.slide = (s8)(by < 0 ? -SLIDE : SLIDE);
        break;
    }
    sound_play(61);
}

void wing_hangar_tick(void)
{
    const u32 scene = mem_r32(G_SCENE), fresh = mem_r32(scene + 300), repeat = mem_r32(scene + 304);
    o2_flag(4, 0);
    if (!s_page.open) {                 /* it comes up, or the last of the record is still on its way */
        if (!s_brief.known) return;
        if (s_brief.none) { leave(); return; }
        s_page.open = true;
        s_page.row = ROW_WEAPON;
        show(flies());
    }
    if (s_page.shown != s_page.want && !o2_fade_state(FADE_MODEL)) window();
    /* (the colours go from the page's grey to the aircraft's own: at once, as the player's have) */
    o2_selector_palette_draw(25);
    if (s_page.slide) s_page.slide = (s8)(s_page.slide < 0 ? s_page.slide + 1 : s_page.slide - 1);
    if (s_page.back) {
        if (s_page.shown || o2_fade_state(FADE_MODEL) != 2) return;
        mem_w16(selector() + S_STATE, 4);
        mem_w16(selector() + S_LEAVES, 0);
        s_page.open = false;
        return;
    }
    if (fresh & PAD_START) { sound_play(91); sound_play(60); leave(); return; }
    if (fresh & PAD_OK) {
        sound_play(91); sound_play(60);
        if (s_page.at + 1u >= s_brief.n) { leave(); return; }
        ++s_page.at;
        s_page.slide = 0;
        show(flies());
        return;
    }
    if (fresh & PAD_BACK) {
        sound_play(91); sound_play(59);
        s_page.slide = 0;
        if (s_page.at) { --s_page.at; show(flies()); }
        else { s_page.back = true; own_again(); }
        return;
    }
    if (repeat & (PAD_UP | PAD_DOWN)) {
        s_page.row = (u8)((s_page.row + ((repeat & PAD_UP) ? ROWS - 1 : 1)) % ROWS);
        sound_play(61);
    } else if (repeat & (PAD_LEFT | PAD_RIGHT)) change((repeat & PAD_RIGHT) ? 1 : -1);
}

/* ---- its picture ---- */

enum { X = 234, ORDER_Y = 68, WEAPON_Y = 184, W = 48, H = 88 };         /* the two cards */
/* the game's cards, by our numbers of the weapons */
static const u8 k_card[SPECIALS] = { 6, 7, 10, 15, 8, 9, 12, 13 };

static void triangle(s32 x, s32 middle, bool right, u32 rgb)
{
    for (s32 k = 0; k < 7; ++k) kit_box(right ? x + k : x + 6 - k, middle - (6 - k), 1, 2 * (6 - k) + 1, rgb);
}
/* An order as a sign on its card: whom they go for and from where, with the
 * same marks on all of them (a wedge: an aircraft; a square: an enemy). */
static void wedge(s32 x, s32 y) { for (s32 k = 0; k < 9; ++k) kit_box(x - k * 2 / 3, y + k, k * 4 / 3 + 1, 1, KIT_BLACK); }
static void enemy(s32 x, s32 y) { kit_frame(x - 5, y - 5, 11, 11, KIT_BLACK); kit_box(x - 1, y - 1, 3, 3, KIT_BLACK); }
static void way(s32 x, s32 y, s32 dx, s32 dy, s32 n) { for (s32 k = 0; k < n; ++k) kit_box(x + 4 * k * dx, y + 4 * k * dy, 2, 2, KIT_BLACK); }
static void order_sign(u32 order, s32 left)
{
    const s32 x = left + W / 2, y = ORDER_Y + 8;
    switch (order) {
    case WING_BRIEFED: for (s32 k = 0; k < 5; ++k) kit_box(x - 14, y + 6 + 8 * k, k == 4 ? 18 : 28, 3, KIT_BLACK); break;
    case WING_ATTACK: enemy(x, y + 8); wedge(x - 12, y + 36); wedge(x + 12, y + 36); way(x - 10, y + 30, 1, -1, 4); way(x + 9, y + 30, -1, -1, 4); break;
    case WING_COVER: wedge(x, y + 16); wedge(x - 14, y + 34); wedge(x + 14, y + 34); kit_box(x - 18, y + 8, 37, 2, KIT_BLACK); break;
    case WING_DISPERSE: enemy(x - 14, y + 8); enemy(x + 14, y + 8); wedge(x - 6, y + 36); wedge(x + 6, y + 36); way(x - 8, y + 30, -1, -1, 3); way(x + 7, y + 30, 1, -1, 3); break;
    case WING_DISPERSE_AIR: enemy(x, y + 8); wedge(x, y + 34); way(x - 1, y + 28, 0, -1, 4); break;
    case WING_DISPERSE_GROUND: wedge(x, y + 2); way(x - 1, y + 16, 0, 1, 4); enemy(x, y + 38); kit_box(x - 18, y + 46, 37, 2, KIT_BLACK); break;
    default: wedge(x, y + 6); wedge(x - 12, y + 20); wedge(x + 12, y + 20); wedge(x, y + 34); break;
    }
}
/* a text in the middle of a place, narrower where it has to be */
static void middle(u32 face, s32 x, s32 w, s32 y, s32 tall, const char *text, u32 rgb)
{
    const s32 wide = AC3_MIN(kit_face_width(face, text), w);
    kit_face_tall(face, x + (w - wide) / 2, y, w, tall, text, rgb);
}
/* the words at the foot of the upper card: two lines if there are two words, as the game's own */
static void label(const char *text, s32 left)
{
    char first[24];
    const char *const gap = strchr(text, ' ');
    if (!gap || (u32)(gap - text) >= sizeof first) { middle(FACE_HEAD, left + 1, W - 2, ORDER_Y + 77, 1, text, KIT_BLACK); return; }
    snprintf(first, sizeof first, "%.*s", (int)(gap - text), text);
    middle(FACE_HEAD, left + 1, W - 2, ORDER_Y + 68, 1, first, KIT_BLACK);
    middle(FACE_HEAD, left + 1, W - 2, ORDER_Y + 78, 1, gap + 1, KIT_BLACK);
}

void wing_hangar_cards(void)
{
    if (!s_page.open || !o2_fade_state(FADE_CARDS) || !kit_ready(false)) return;
    const u32 what = weapon(), order = wing_first_order(mate()->who);
    /* (the way out is the original's: the cards to the right, the window and the name to the left) */
    const s32 rest = 25 - o2_fade_value(FADE_CARDS), slide = o2_fade_state(FADE_CARDS) == 2 ? 0 : 325 * rest * rest / 625;
    o2_flag(7, 3); o2_flag(14, 3);
    o2_flag(15, s_page.row != ROW_ORDER);
    const s32 part = s_page.slide * W / SLIDE;
    if (part) o2x_selector_card(k_card[s_page.old], part - (part > 0 ? W : -W), slide, WEAPON_Y, false);
    /* (with the cursor on the aircraft neither card is lit: the lower one is, by the game's hand, and dimmed by ours) */
    o2x_selector_card(k_card[what], part, slide, WEAPON_Y, s_page.row == ROW_PLANE);
    o2x_selector_ratings(k_card[what], slide);
    if (slide > 170) return;            /* (out of the picture) */

    char text[24];
    order_sign(order, X + slide);
    label(menu_word(wing_order_word(order)), X + slide);
    if (mate()->who == 7) snprintf(text, sizeof text, "%u", (unsigned)wing_weapon_store(what));
    else strcpy(text, "INF");
    middle(FACE_HEAD, X + slide, W, WEAPON_Y + 111, 1, text, KIT_ORANGE);       /* (how many it has) */
    /* whose page it is, where WEAPON SELECTION stands */
    enum { WIDE = 56, TOP = 315, HIGH = 70 };
    const s32 left = 163 + slide;
    snprintf(text, sizeof text, "%u/%u", s_page.at + 1u, s_brief.n);
    middle(FACE_HEAD, left, WIDE, TOP + 58, 1, text, KIT_ORANGE);
    middle(FACE_HEAD, left, WIDE, TOP + 34, 3, wing_pilot(mate()->who), KIT_ORANGE);
    middle(FACE_HEAD, left, WIDE, TOP + 8, 1, menu_word(mate()->who == 7 ? "PLAYER 2" : "WINGMAN"), KIT_ORANGE);
    kit_box(left, TOP, WIDE, HIGH, KIT_BLACK);
    /* the name under the aircraft: of what the cursor is on (the weapon's is a picture of the game's) */
    enum { NAME_WIDE = 108, NAME_Y = 382, NAME_HIGH = 20 };
    const s32 at = 26 - slide;
    if (s_page.row != ROW_WEAPON) {
        const char *const name = s_page.row == ROW_ORDER ? menu_say(wing_order_word(order)) : wing_plane_name(flies());
        middle(kit_say_face(), at, NAME_WIDE, NAME_Y, 1, name, KIT_BLACK);
        kit_box(at - 4, NAME_Y - NAME_HIGH / 2, NAME_WIDE + 8, NAME_HIGH, KIT_CREAM);
    }
    if (o2_fade_state(FADE_CARDS) != 2) return;
    if (s_page.row == ROW_PLANE) { triangle(27, 132, false, KIT_BLACK); triangle(169, 132, true, KIT_BLACK); }
    middle(kit_say_face(), 24, 272, 466, 1, menu_say("WINGMAN KEYS"), KIT_BLACK);
}
