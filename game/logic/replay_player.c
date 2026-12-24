/*
 * logic/replay_player.c - what the Mission Replay can be told, beyond the
 * game's own: how fast it runs, who is watched and from where.
 *
 * The game's replay plays its record a tick at a time under a director who
 * cuts between eight kinds of shot; six buttons ask him for one, START leaves.
 * All of that stays. SELECT opens a panel, and the D-pad works it:
 *
 *   SPEED    PAUSE, 1/4, 1/2, NORMAL, 2X, 4X
 *   CAMERA   AUTO (the director), BEHIND, SIDE, NOSE, COCKPIT, ORBIT
 *   WATCH    PLAYER, TARGET (whom the player is after), every other aircraft
 *            by its number and model
 *   TEXT     the two lines of text over the picture
 *   FROM THE START
 *
 * The director's own shots are of the player and the target. With another
 * aircraft to WATCH they are all of that one.
 *
 * With a camera of ours the right stick turns it about the aircraft and the
 * left one brings it nearer or further.
 *
 * Fast: several ticks of the record to a picture. Slow: a tick is spread over
 * two or four of them, each a mix of the last two ticks as FRAME RATE 60 makes
 * them (logic/smooth.c), so slow motion moves with every picture. Nothing here
 * runs before SELECT is pressed, nor in the title's demonstrations.
 */
#include "logic/port.h"
#include "logic/settings.h"
#include "logic/menu_words.h"
#include "logic/replay_player.h"

extern u8 g_pad_sticks[4];
extern u16 g_pad_raw;
enum { P_SELECT = 1, P_UP = 0x10, P_RIGHT = 0x20, P_DOWN = 0x40, P_LEFT = 0x80, P_DPAD = 0xF0 };
enum { PLAYING = 256 };                 /* the world's mode while the record plays */
#define K_RECORDER 0x800BD0B8u
#define V_HIDDEN   196u                 /* the aircraft that is not drawn */
#define UNIT       4096.0f              /* a world unit of the models */
#define TURN       0x4000               /* angles: a full turn */

enum { SPEED, CAMERA, WATCH, TEXT, START, ROWS };
enum { AUTO, BEHIND, SIDE, NOSE, COCKPIT, ORBIT, CAMERAS };
static const struct { const char *name; u8 ticks, pictures; } k_speed[] = {
    { "PAUSE", 0, 1 }, { "1/4", 1, 4 }, { "1/2", 1, 2 }, { "NORMAL", 1, 1 }, { "2X", 2, 1 }, { "4X", 4, 1 },
};
static const char *const k_camera[CAMERAS] = { "AUTO", "BEHIND", "SIDE", "NOSE", "COCKPIT", "ORBIT" };
enum { NORMAL_SPEED = 3, PLAYER = -2, TARGET = -1 };

static struct { s8 speed, camera, watch, text; } s_set;
static bool s_live, s_open;
static s32 s_row;
static s32 s_who, s_gone;               /* who is watched (who_step) */
static u16 s_buttons;
static u32 s_repeat;
static ReplayPace s_pace;
static u32 s_since;                     /* pictures since the last tick */
/* the camera: the way the aircraft points, eased, before and after the last tick; the stick's part */
static struct { float fwd[2][3], up[2][3]; float yaw, pitch, far; bool known; s32 who; } s_eye;
static struct { u32 view, hidden; s32 pos[3]; u16 ang[3]; bool changed; } s_own;

static void reset(void)
{
    s_set.speed = NORMAL_SPEED; s_set.camera = AUTO; s_set.watch = PLAYER; s_set.text = 1;
    s_open = false; s_row = 0; s_buttons = 0xFFFF; s_since = 0;
    s_who = 0; s_gone = 0;
    s_eye.known = false; s_eye.yaw = s_eye.pitch = 0; s_eye.far = 85;
    s_pace = (ReplayPace){ 1, 0, 1, 1, false };
}

/* ---- the panel ---- */

static bool alive(s32 i) { return i >= 0 && i < 64 && (mem_r16(slot((u32)i)) & 0x4000u); }
/* Whom WATCH means now. One that is shot down stays for LINGER ticks: that
 * is what there was to see. */
enum { LINGER = 75 };
static void who_step(void)
{
    s32 i = s_set.watch;
    if (i == TARGET) i = mem_r32s(mem_r32(K_RECORDER) + 0x1844);
    if (alive(i)) { s_who = i; s_gone = 0; }
    else if (s_set.watch == PLAYER || ++s_gone > LINGER) s_who = 0;
}
s32 replay_player_star(void)
{
    static s32 s_star;
    if (!s_live) return 0;
    who_step();
    const s32 star = s_set.camera == AUTO ? s_who : 0;
    if (star != s_star) mem_w16(mem_r32(mem_r32(G_WORLD) + 40) + 350, 1);      /* (another shot, not the rest of this one) */
    return s_star = star;
}
static void watch_step(s32 by)
{
    s32 i = s_set.watch;
    do { i += by; if (i > 31) i = PLAYER; if (i < PLAYER) i = 31; } while (i == 0 || (i > 0 && !alive(i)));
    s_set.watch = (s8)i;
    s_who = 0; s_gone = LINGER;
    who_step();
    s_eye.known = false;
}
static void panel_step(void)
{
    const u16 held = g_pad_raw, pressed = held & (u16)~s_buttons;
    s_buttons = held;
    if (pressed & P_SELECT) s_open = !s_open;
    const u32 scene = mem_r32(G_SCENE);
    if (held & P_SELECT || (s_open && (held & P_DPAD))) {       /* (not for the director) */
        mem_w32(scene + 296, 0); mem_w32(scene + 300, mem_r32(scene + 300) & 0x40u);
        mem_w32(scene + 308, 0); mem_w32(scene + 312, mem_r32(scene + 312) & ~0x30u);
    }
    if (!s_open) return;
    s_repeat = held & P_DPAD ? s_repeat + 1 : 0;
    const u16 now = pressed | (s_repeat > 12 && s_repeat % 4 == 0 ? held : 0);
    if (now & P_UP) s_row = (s_row + ROWS - 1) % ROWS;
    if (now & P_DOWN) s_row = (s_row + 1) % ROWS;
    const s32 by = now & P_RIGHT ? 1 : now & P_LEFT ? -1 : 0;
    if (!by) return;
    switch (s_row) {
    case SPEED: s_set.speed = (s8)AC3_MAX(0, AC3_MIN((s32)AC3_COUNT(k_speed) - 1, s_set.speed + by)); break;
    case CAMERA: s_set.camera = (s8)((s_set.camera + by + CAMERAS) % CAMERAS); s_eye.yaw = s_eye.pitch = 0; s_eye.known = false; break;
    case WATCH: watch_step(by); break;
    case TEXT: s_set.text ^= 1; break;
    case START: if (pressed & P_RIGHT) { view_replay(); replay_rewind(); replay_tiles(0); s_eye.known = false; } break;
    default: break;
    }
}
bool replay_player_text(void) { return !s_live || s_set.text; }
u32 replay_player_draw(u32 ot, u32 p)
{
    static const char *const k_name[ROWS] = { "SPEED", "CAMERA", "WATCH", "TEXT", "FROM THE START" };
    if (!s_live) return p;
    if (!s_open) return s_set.text && mem_r32s(mem_r32(G_WORLD) + 12) > 90 ? text_chars(ot, p, 48, 222, 0x4000u, menu_hud_word("SELECT  SPEED AND CAMERA")) : p;
    enum { X = 8, W = 168, LINE = 11, TOP = 139 };       /* (rows, bar and box are the pause menu's) */
    GUEST_FRAME(f, 32);
    const u32 rect = FRAME_AT(f, 0x10);
    for (u32 k = 0; k < ROWS; ++k) {
        const bool on = (s32)k == s_row;
        const u32 y = TOP + 6 + LINE * k, level = on ? 0x606060u : 0x404040u, onto = on ? 0x36 : 0x56;
        char number[20];                /* (with its model, if it is one the player can fly) */
        const s32 type = s_set.watch > 0 ? mem_r16s(slot((u32)s_set.watch) + 0x48) : 0;
        if (type >= FF_AIRCRAFT_FIRST && type <= FF_AIRCRAFT_LAST) snprintf(number, sizeof number, "%d %s", (int)s_set.watch, k_aircraft[type].model);
        else snprintf(number, sizeof number, "NO. %d", (int)s_set.watch);
        const char *const v = menu_hud_word(k == SPEED ? k_speed[(u32)s_set.speed].name : k == CAMERA ? k_camera[(u32)s_set.camera] :
            k == WATCH ? (s_set.watch == PLAYER ? "PLAYER" : s_set.watch == TARGET ? "TARGET" : number) : k == TEXT ? (s_set.text ? "ON" : "OFF") : ">");
        p = text_chars_onto(ot, p, X + 8, y, level, menu_hud_word(k_name[k]), onto);
        p = text_chars_onto(ot, p, X + W - 8 - 8 * (u32)strlen(v), y, level, v, onto);
    }
    mem_w16(rect, X + 2); mem_w16(rect + 2, (u32)(TOP + 1 + LINE * s_row)); mem_w16(rect + 4, W - 4); mem_w16(rect + 6, 16);
    p = pause_box(ot, p, rect, 1);
    p = pause_mode(ot, p, 0x55);
    mem_w16(rect, X); mem_w16(rect + 2, TOP); mem_w16(rect + 4, W); mem_w16(rect + 6, LINE * ROWS + 8);
    p = pause_box(ot, p, rect, 2);
    return pause_mode(ot, p, 0x15);
}

/* ---- the camera ---- */

static float dot(const float *a, const float *b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
static void cross(const float *a, const float *b, float *out)
{
    out[0] = a[1] * b[2] - a[2] * b[1]; out[1] = a[2] * b[0] - a[0] * b[2]; out[2] = a[0] * b[1] - a[1] * b[0];
}
static void unit(float *v)
{
    const float n = sqrtf(dot(v, v)), by = n > 1e-6f ? 1 / n : 0;
    for (u32 k = 0; k < 3; ++k) v[k] *= by;
}
static void pointed(u32 ang, float x, float y, float z, float out[3])
{
    GUEST_FRAME(f, 48);
    const u32 in = FRAME_AT(f, 0x10), to = FRAME_AT(f, 0x20);
    mem_w32(in, (u32)(s32)(x * 65536)); mem_w32(in + 4, (u32)(s32)(y * 65536)); mem_w32(in + 8, (u32)(s32)(z * 65536));
    rotate_by_angles(in, ang, to);
    for (u32 k = 0; k < 3; ++k) out[k] = (float)mem_r32s(to + 4 * k) / 65536;
}
/* the angles of a view that looks along fwd with up above it (both of length 1) */
void replay_eye_angles(const float fwd[3], const float up[3], s16 out[3])
{
    const float by = TURN / 6.2831853f, flat = sqrtf(fwd[0] * fwd[0] + fwd[2] * fwd[2]);
    const float yaw = atan2f(fwd[0], fwd[2]), pitch = atan2f(-fwd[1], flat);
    const float right[3] = { cosf(yaw), 0, -sinf(yaw) };
    float above[3];                     /* without roll (y points down) */
    cross(right, fwd, above);
    if (above[1] > 0) for (u32 k = 0; k < 3; ++k) above[k] = -above[k];
    out[0] = (s16)(pitch * by); out[1] = (s16)(yaw * by);
    out[2] = (s16)(atan2f(dot(up, right), dot(up, above)) * by);
}
/* once a tick: the camera's idea of where the aircraft points follows it */
static void eye_tick(void)
{
    const s32 who = s_who;
    const u32 ang = slot((u32)who) + 24;
    float fwd[3], up[3];
    pointed(ang, 0, 0, 1, fwd); pointed(ang, 0, -1, 0, up);
    if (!s_eye.known || s_eye.who != who) {
        memcpy(s_eye.fwd[1], fwd, sizeof fwd); memcpy(s_eye.up[1], up, sizeof up);
        s_eye.known = true; s_eye.who = who;
    }
    memcpy(s_eye.fwd[0], s_eye.fwd[1], sizeof fwd); memcpy(s_eye.up[0], s_eye.up[1], sizeof up);
    const bool rigid = s_set.camera == COCKPIT;
    for (u32 k = 0; k < 3; ++k) {
        s_eye.fwd[1][k] += (fwd[k] - s_eye.fwd[1][k]) * (rigid ? 1 : 0.22f);
        s_eye.up[1][k] += (up[k] - s_eye.up[1][k]) * (rigid ? 1 : 0.14f);
    }
    unit(s_eye.fwd[1]); unit(s_eye.up[1]);
}
static float stick(u32 k)
{
    const float v = ((float)g_pad_sticks[k] - 128) / 127, dead = 0.18f;
    return v > dead ? (v - dead) / (1 - dead) : v < -dead ? (v + dead) / (1 - dead) : 0;
}
static void eye_stick(void)
{
    if (s_set.camera == AUTO) return;
    s_eye.yaw += stick(2) * 0.09f;
    s_eye.pitch = AC3_MAX(-1.4f, AC3_MIN(1.4f, s_eye.pitch + stick(3) * 0.06f));
    s_eye.far = AC3_MAX(24.0f, AC3_MIN(600.0f, s_eye.far * (1 + stick(1) * 0.05f)));
}
/* The view as our camera has it, part of the way from the tick before to the
 * last one; the aircraft is where the game's RAM has it now. */
void replay_player_look(u32 v, float part)
{
    if (!s_live || s_set.camera == AUTO || !v) return;
    if (!s_eye.known) eye_tick();       /* (chosen while the record stands still) */
    if (!s_own.changed) {
        s_own.view = v; s_own.changed = true; s_own.hidden = mem_r32(v + V_HIDDEN);
        for (u32 k = 0; k < 3; ++k) { s_own.pos[k] = mem_r32s(v + 4 + 4 * k); s_own.ang[k] = (u16)mem_r16(v + 20 + 2 * k); }
    }
    float fwd[3] = { 0, 0, 1 }, up[3] = { 0, -1, 0 }, side[3], to[3], above[3];
    if (s_set.camera != ORBIT) for (u32 k = 0; k < 3; ++k) {
        fwd[k] = s_eye.fwd[0][k] + (s_eye.fwd[1][k] - s_eye.fwd[0][k]) * part;
        up[k] = s_eye.up[0][k] + (s_eye.up[1][k] - s_eye.up[0][k]) * part;
    }
    unit(fwd); cross(up, fwd, side); unit(side); cross(fwd, side, up); unit(up);
    const float yaw = s_eye.yaw + (s_set.camera == SIDE ? 1.5708f : s_set.camera == NOSE ? 3.1416f : 0);
    const float cy = cosf(yaw), sy = sinf(yaw), cp = cosf(s_eye.pitch), sp = sinf(s_eye.pitch);
    for (u32 k = 0; k < 3; ++k) to[k] = (fwd[k] * cy + side[k] * sy) * cp - up[k] * sp;
    cross(up, to, side); unit(side); cross(to, side, above); unit(above);
    const u32 at = slot((u32)s_eye.who) + 8;
    const bool inside = s_set.camera == COCKPIT;
    const float back = inside ? 0 : s_eye.far, high = inside ? 0 : s_eye.far * 0.16f;
    s16 ang[3];
    replay_eye_angles(to, above, ang);
    for (u32 k = 0; k < 3; ++k) {
        mem_w32(v + 4 + 4 * k, (u32)(mem_r32s(at + 4 * k) + (s32)((above[k] * high - to[k] * back) * UNIT)));
        mem_w16(v + 20 + 2 * k, (u32)(u16)ang[k]);
    }
    if (!inside) mem_w32(v + 8, mem_r32(v + 8) + (u32)view_ground_clearance(v + 4));
    else mem_w32(v + V_HIDDEN, (u32)s_eye.who);
}
void replay_player_put_back(void)
{
    if (!s_own.changed) return;
    const u32 v = s_own.view;
    for (u32 k = 0; k < 3; ++k) { mem_w32(v + 4 + 4 * k, (u32)s_own.pos[k]); mem_w16(v + 20 + 2 * k, s_own.ang[k]); }
    mem_w32(v + V_HIDDEN, s_own.hidden);
    s_own.changed = false;
}

/* ---- the clock ---- */

/* before a picture's tick, for every phase of a flight */
const ReplayPace *replay_player_pace(bool replay)
{
    replay_player_put_back();
    const u32 scene = mem_r32(G_SCENE);
    const bool live = replay && g_settings_menu && mem_r32(mem_r32(G_WORLD) + 4) == PLAYING && !mem_r8(scene + 933);
    if (!live || !s_live) reset();
    s_live = live;
    if (!live) return &s_pace;
    panel_step();
    eye_stick();
    ++s_since;
    const u32 leaves = mem_r32(scene + 300) & 0x40u;
    ReplayPace *const c = &s_pace;
    c->ticks = 0;
    c->held = s_set.speed == 0 && !leaves;
    if (c->held) return c;
    if (++c->picture < c->pictures && !leaves) return c;
    c->picture = 0;
    c->pictures = leaves ? 1 : k_speed[(u32)s_set.speed].pictures;
    c->ticks = leaves ? 1 : k_speed[(u32)s_set.speed].ticks;
    c->since = s_since;
    s_since = 0;
    return c;
}
void replay_player_ticked(void) { if (s_live && s_set.camera != AUTO) eye_tick(); }
