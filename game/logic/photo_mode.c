/*
 * logic/photo_mode.c - PHOTO MODE in the pause menu.
 *
 * The game stands still and its picture goes on being drawn, so all a photo
 * needs is another view of it: the view record is changed for the draw passes
 * alone and put back before anything reads it (as logic/missile_cam.c does).
 * The camera starts where the player's was and may go PHOTO_REACH metres from
 * the aircraft: the land and the models are there for that far.
 *
 * Left stick: move; right stick: turn; L2, R2: down, up; L1, R1: roll.
 * D-pad: the panel. Triangle: the panel away. Circle: take the photo. Square:
 * the camera back where it was. Cross: the menu.
 *
 * Colours and vignette are the GS's work at the end of the 3D world
 * (runtime/src/gs/gs_photo.c), before the panel is drawn over it: so a photo
 * is read back from there, without the panel, and written into the game's
 * folder (PHOTO001.BMP and so on). Everything is as before when the page
 * closes.
 */
#include "logic/port.h"
#include "logic/settings.h"
#include "logic/menu_words.h"
#include "logic/photo.h"
#include "logic/map_editor.h"

PhotoLook g_photo;
enum { UP = 1, DOWN = 2, LEFT = 4, RIGHT = 8 };
enum { B_L2 = 0x100, B_R2 = 0x200, B_L1 = 0x400, B_R1 = 0x800, B_TRIANGLE = 0x1000, B_CIRCLE = 0x2000, B_CROSS = 0x4000, B_SQUARE = 0x8000 };   /* (the pad's own bits) */
#define PHOTO_REACH 4000
#define V_HIDDEN 196u                   /* the aircraft that is not drawn */
#define V_OWN    200u                   /* the one the view belongs to: from behind it, it is drawn at a fixed place in the view */
enum { WIDE = 296 };                    /* the flight's screen distance */

static struct { s32 pos[3]; s16 ang[3]; } s_cam;
static struct { u32 view; s32 pos[3]; u16 ang[3], h; u32 hidden, own; bool changed; } s_own;
static struct { u8 zoom, look, bright, contrast, colour[3], bloom, shafts, vignette, aircraft; } s_set, s_was;
static u8 s_kept[2];                    /* the settings this page borrows */
static u16 s_buttons;
static s32 s_row;
static bool s_panel, s_open;

enum { ZOOM, LOOK, BRIGHT, CONTRAST, RED, GREEN, BLUE, BLOOM, SHAFTS, VIGNETTE, AIRCRAFT, ROWS };
/* what a look does to red, green and blue (percent) */
static const struct { const char *name; u8 gain[3]; s8 lift; } k_look[] = {
    { "PLAIN", { 100, 100, 100 }, 0 }, { "WARM", { 116, 102, 82 }, 0 }, { "COLD", { 84, 98, 120 }, 0 }, { "DUSK", { 122, 88, 104 }, -6 },
    { "FADED", { 86, 84, 78 }, 26 }, { "AMBER", { 128, 84, 34 }, 0 }, { "NIGHT VISION", { 26, 130, 34 }, 4 }, { "DATA SWALLOW", { 112, 108, 74 }, 10 },
};
static u8 *setting(s32 row)
{
    u8 *const all[ROWS] = { &s_set.zoom, &s_set.look, &s_set.bright, &s_set.contrast, &s_set.colour[0], &s_set.colour[1], &s_set.colour[2],
                            &s_set.bloom, &s_set.shafts, &s_set.vignette, &s_set.aircraft };
    return all[row];
}
static const u8 k_most[ROWS] = { 24, AC3_COUNT(k_look) - 1, 10, 10, 10, 10, 10, 2, 1, 3, 1 };
static const char *photo_name(u32 row)
{
    static const char *const k_name[ROWS] = { "ZOOM", "LOOK", "BRIGHTNESS", "CONTRAST", "RED", "GREEN", "BLUE", "BLOOM", "LIGHT SHAFTS", "VIGNETTE", "AIRCRAFT" };
    return menu_hud_word(k_name[row]);
}
static const char *photo_value(u32 row)
{
    static char text[16];
    const s32 v = *setting((s32)row);
    static const char *const k_level[] = { "OFF", "SOFT", "STRONG", "HEAVY" };
    if (row == ZOOM) snprintf(text, sizeof text, "%d.%02dX", (int)(1 + v / 8), (int)(v % 8 * 100 / 8));
    else if (row == LOOK) return menu_hud_word(k_look[v].name);
    else if (row >= BRIGHT && row <= BLUE) snprintf(text, sizeof text, "%s%d", v > 5 ? "+" : "", (int)v - 5);
    else if (row == SHAFTS || row == AIRCRAFT) return menu_hud_word(v ? "ON" : "OFF");
    else return menu_hud_word(k_level[v]);
    return text;
}

/* the panel's values to the renderer: out = (in - cut) * gain + lift, a channel each */
static void apply(void)
{
    g_photo.on = s_open;
    for (u32 c = 0; c < 3; ++c) {
        float gain = k_look[s_set.look].gain[c] / 100.0f, lift = k_look[s_set.look].lift;
        gain *= (float)exp2((s_set.bright - 5) * 0.16f) * (1 + (s_set.colour[c] - 5) * 0.08f);
        const float steep = 1 + (s_set.contrast - 5) * 0.09f;       /* about the middle */
        lift = lift * steep + 128 * (1 - steep);
        gain *= steep;
        g_photo.gain[c] = (u8)AC3_MIN(255, gain * 128 + 0.5f);
        g_photo.cut[c] = lift < 0 ? (u8)AC3_MIN(120, -lift / gain) : 0;
        g_photo.lift[c] = lift > 0 ? (u8)lift : 0;
    }
    g_photo.vignette = s_set.vignette;
    settings_set(SET_BLOOM, s_set.bloom);
    settings_set(SET_LIGHT_SHAFTS, s_set.shafts);
}

static void start_view(void)
{
    const u32 v = mem_r32(mem_r32(G_WORLD) + 40);
    for (u32 k = 0; k < 3; ++k) { s_cam.pos[k] = mem_r32s(v + 4 + 4 * k); s_cam.ang[k] = (s16)mem_r16(v + 20 + 2 * k); }
    /* The game's views are all at the aircraft: from behind it, it is drawn
     * at a fixed place in the picture. Here the camera goes back by as much. */
    GUEST_FRAME(f, 64);
    const u32 step = FRAME_AT(f, 0x10), out = FRAME_AT(f, 0x20), at = FRAME_AT(f, 0x30);
    mem_w32(step, 0); mem_w32(step + 4, (u32)(-16 * 4096)); mem_w32(step + 8, (u32)(-80 * 4096));
    rotate_by_angles(step, v + 20, out);
    for (u32 k = 0; k < 3; ++k) { s_cam.pos[k] += mem_r32s(out + 4 * k); mem_w32(at + 4 * k, (u32)s_cam.pos[k]); }
    s_cam.pos[1] += view_ground_clearance(at);
}

void photo_open(void)
{
    memset(&s_set, 0, sizeof s_set);
    s_set.bright = s_set.contrast = s_set.colour[0] = s_set.colour[1] = s_set.colour[2] = 5;
    s_set.aircraft = 1;
    s_kept[0] = (u8)g_setting[SET_BLOOM]; s_kept[1] = (u8)g_setting[SET_LIGHT_SHAFTS];
    s_set.bloom = s_kept[0]; s_set.shafts = s_kept[1];
    s_was = s_set;
    s_row = 0;
    s_buttons = 0xFFFF;                 /* (what is held now is not for this page) */
    s_panel = s_open = true;
    photo_storage_ready();
    start_view();
    apply();
}
void photo_close(void)
{
    if (!s_open) return;
    s_open = false;
    settings_set(SET_BLOOM, s_kept[0]);
    settings_set(SET_LIGHT_SHAFTS, s_kept[1]);
    memset(&g_photo, 0, sizeof g_photo);
}
bool photo_is_open(void) { return s_open || builder_is_open(); }

/* The game's view record for the draw passes alone: a camera of this page's or
 * the Mission Builder's (map_editor.c); hidden: which aircraft is not drawn, 0
 * the player's, ~0 none. And as it was. */
void view_borrow(u32 v, const s32 pos[3], const s16 ang[3], u32 hidden, u32 h)
{
    s_own.view = v; s_own.changed = true; s_own.hidden = mem_r32(v + V_HIDDEN); s_own.own = mem_r32(v + V_OWN); s_own.h = geom.h;
    for (u32 k = 0; k < 3; ++k) {
        s_own.pos[k] = mem_r32s(v + 4 + 4 * k); s_own.ang[k] = (u16)mem_r16(v + 20 + 2 * k);
        mem_w32(v + 4 + 4 * k, (u32)pos[k]); mem_w16(v + 20 + 2 * k, (u32)(u16)ang[k]);
    }
    mem_w32(v + V_HIDDEN, hidden); mem_w32(v + V_OWN, 0xFFFFFFFFu);
    geom.h = h;
}
void photo_put_back(void)
{
    if (!s_own.changed) return;
    const u32 v = s_own.view;
    for (u32 k = 0; k < 3; ++k) { mem_w32(v + 4 + 4 * k, (u32)s_own.pos[k]); mem_w16(v + 20 + 2 * k, s_own.ang[k]); }
    mem_w32(v + V_HIDDEN, s_own.hidden); mem_w32(v + V_OWN, s_own.own);
    geom.h = s_own.h;
    s_own.changed = false;
}

/* before the draw passes */
void photo_look(u32 v)
{
    if (!s_open) return;
    if (!(mem_r32(mem_r32(G_SCENE)) & 0x20000000u)) { photo_close(); return; }       /* (not paused: over) */
    view_borrow(v, s_cam.pos, s_cam.ang, s_set.aircraft ? 0xFFFFFFFFu : 0u, WIDE * (8 + (u32)s_set.zoom) / 8);
}

static float stick(u32 k)
{
    const float v = ((float)g_pad_sticks[k] - 128) / 127, dead = 0.18f;
    return v > dead ? (v - dead) / (1 - dead) : v < -dead ? (v + dead) / (1 - dead) : 0;
}
static void move(u16 held)
{
    GUEST_FRAME(f, 64);
    const u32 rates = FRAME_AT(f, 0x10), angles = FRAME_AT(f, 0x18), step = FRAME_AT(f, 0x20), out = FRAME_AT(f, 0x30);
    const float slow = 8.0f / (8 + s_set.zoom), fast = 10 * 4096;                    /* world units a tick */
    const float rx = stick(2), ry = stick(3);
    mem_w16(rates, (u32)(s32)(ry * fabsf(ry) * 150 * slow));
    mem_w16(rates + 2, (u32)(s32)(rx * fabsf(rx) * 150 * slow));
    mem_w16(rates + 4, (u32)(s32)(((held & B_L1) ? 60 : 0) - ((held & B_R1) ? 60 : 0)));
    for (u32 k = 0; k < 3; ++k) mem_w16(angles + 2 * k, (u32)(u16)s_cam.ang[k]);
    attitude_integrate(angles, rates);
    for (u32 k = 0; k < 3; ++k) s_cam.ang[k] = (s16)mem_r16(angles + 2 * k);
    mem_w32(step, (u32)(s32)(stick(0) * fabsf(stick(0)) * fast));
    mem_w32(step + 4, (u32)(s32)((((held & B_L2) ? 0.4f : 0) - ((held & B_R2) ? 0.4f : 0)) * fast));
    mem_w32(step + 8, (u32)(s32)(-stick(1) * fabsf(stick(1)) * fast));
    rotate_by_angles(step, angles, out);
    const u32 me = slot(0) + 8;
    s32 to[3];
    float far = 0;
    for (u32 k = 0; k < 3; ++k) {
        to[k] = s_cam.pos[k] + mem_r32s(out + 4 * k);
        const float d = ((float)to[k] - (float)mem_r32s(me + 4 * k)) / (4096 * 1.5f);
        far += d * d;
    }
    if (far > (float)PHOTO_REACH * PHOTO_REACH) return;
    memcpy(s_cam.pos, to, sizeof to);
    const u32 at = FRAME_AT(f, 0x20);
    for (u32 k = 0; k < 3; ++k) mem_w32(at + 4 * k, (u32)s_cam.pos[k]);
    s_cam.pos[1] += view_ground_clearance(at);
}

/* A tick of the page; false when it closes. */
bool photo_step(u32 repeat)
{
    const u16 held = g_pad_raw, pressed = held & (u16)~s_buttons;
    s_buttons = held;
    if (pressed & (B_CROSS | 8u)) { photo_close(); return false; }
    move(held);
    if (pressed & B_SQUARE) { start_view(); s_set = s_was; s_set.aircraft = 1; }
    if (pressed & B_TRIANGLE) s_panel = !s_panel;
    if (pressed & B_CIRCLE) g_photo.save = 1;
    if (s_panel && (held & 0xF0u)) {    /* (the D-pad's: the stick makes directions too) */
        if (repeat & UP) s_row = (s_row + ROWS - 1) % ROWS;
        if (repeat & DOWN) s_row = (s_row + 1) % ROWS;
        u8 *const v = setting(s_row);
        if ((repeat & LEFT) && *v) --*v;
        if ((repeat & RIGHT) && *v < k_most[s_row]) ++*v;
    }
    apply();
    return true;
}

u32 photo_draw(u32 ot, u32 p)
{
    char said[40] = "";
    static const char *const k_saved[] = { "PHOTO%03d.JPG SAVED", "PHOTO%03d.JPG ON USB", "PHOTO%03d.JPG ON THE CARD" };
    if (g_photo.saved > 0) snprintf(said, sizeof said, menu_hud_word(k_saved[g_photo.where]), g_photo.saved);
    else if (g_photo.saved < 0) snprintf(said, sizeof said, "%s", menu_hud_word("NO ROOM TO SAVE A PHOTO"));
    if (g_photo.told) { --g_photo.told; p = text_chars(ot, p, 160 - 4 * (u32)strlen(said), 16, 0x909090u, said); }
    if (!s_panel) return pause_mode(ot, p, 0x15);
    enum { X = 8, W = 176, TOP = 48, LINE = 11 };       /* (the pause menu's rows) */
    for (u32 k = 0; k < ROWS; ++k) {
        const u32 y = TOP + 6 + LINE * k;
        const char *const v = photo_value(k);
        p = pause_line(ot, p, X + 8, y, photo_name(k), (s32)k == s_row);
        p = pause_line(ot, p, X + W - 8 - 8 * (u32)strlen(v), y, v, (s32)k == s_row);
    }
    p = pause_line(ot, p, X + 8, TOP + 6 + LINE * ROWS, menu_hud_word("O PHOTO   X BACK"), false);
    p = pause_panel(ot, p, X, TOP, W, ROWS + 1, (u32)s_row);
    return pause_mode(ot, p, 0x15);
}
