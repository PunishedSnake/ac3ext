/*
 * logic/missile_cam.c - the missile camera of the Modern controls.
 *
 * As the series has it since Ace Combat 04 (its manuals: "hold to track
 * missile"; Ace Combat 8's guide: after firing, hold the button to follow the
 * projectile): the fire button kept down after a launch takes the camera to
 * the missile, bomb or rocket. It flies behind it and to one side and draws
 * back as the target comes close, so that both are in the picture. Once
 * something is hit the camera is that thing's: it turns to it, goes far back
 * and stays for a moment. A M.I.R.V. that opens is followed on by one of its
 * parts, and the O.S.L., which has no flight of its own, shows its target.
 * Letting the button go brings the player's own view back at once.
 *
 * Meanwhile there is no HUD (hud_draw), as in the series since Ace Combat 04,
 * and the aircraft levels off by itself, without the autopilot's sign and
 * tune (flight.c, player_controls); the stick still flies it.
 *
 * The game knows nothing of it. Its view record is changed after the tick and
 * the game's own camera, for the draw passes alone, and put back before the
 * next tick: what the logic reads from the view (what is on the screen, how
 * loud a thing is) is the player's as ever, also where a draw pass works it
 * out (missile_cam_aside). FRAME RATE 60 mixes the poses it
 * finds in the record, these too (smooth.c).
 */
#include "logic/port.h"

enum {
    FIRST_WEAPON = 200, WEAPON_BYTES = 164, LIVE_WEAPONS = 5448,
    W_STATE = 4 /* 0 leaves the aircraft, 1 homes, 2 has hit */, W_LIFE = 24 /* ticks left */, W_POS = 28, W_ANGLES = 44, W_VELOCITY = 56, W_OWNER = 108, W_TARGET = 112,
    HOLD = 10,                  /* ticks the button is down before the view goes (a tap fires and no more) */
    AFTER = 75                  /* and that it stays with the hit */
};
#define NEAR_TARGET 1800.0f     /* where it begins to draw back (world units, 1.5 to a metre) */
#define HIT_NEAR 420.0f         /* from what was hit: at the hit, and as far as it goes back */
#define HIT_FAR 1500.0f

typedef struct { float x, y, z; } Vec;

int g_missile_cam;              /* the picture is the missile's: hud_draw leaves out what belongs to the cockpit's */

static struct {
    u32 weapon;                 /* the record of the newest launch, 0: none */
    s32 life;                   /* ticks it had left when last seen */
    s32 held;                   /* ticks since the launch with the button down; -1: it was let go */
    bool over;                  /* it is gone; */
    s32 after;                  /* the picture has shown the hit for so many ticks */
    u32 struck, struck_kind;    /* what it hit: the aircraft's or vehicle's record, 0: none (yet), and its kind */
    bool begun;                 /* the smoothed values below are set */
    bool flown;                 /* the way it flies is known */
    s32 at[3];                  /* where it is, or was last, or where what it hit was hit; */
    s32 wreck[3];               /* where that is by now */
    Vec ahead, off, look;       /* the way it flies; the camera from it, and what it looks at beside it (smoothed) */
    u32 side;                   /* missiles leave the wings in turn: so does the camera */
} s_cam;
static struct { u32 view; s32 pos[3]; u16 ang[3]; u32 hidden, own; bool changed; } s_own;

void missile_cam_reset(void)
{
    s_cam.weapon = 0;
    g_missile_cam = 0;
}

/* a weapon has left (weapon_alloc); a cluster's parts are not launches */
void missile_cam_launched(u32 weapon, u32 owner)
{
    if ((owner & 63u) || (s_cam.weapon && s_cam.held > 0)) return;
    const u32 side = s_cam.side ^ 1u;
    memset(&s_cam, 0, sizeof s_cam);
    s_cam.weapon = weapon;
    s_cam.side = side;
    s_cam.life = 0x7FFF;
}

static u32 kind_of(u32 e) { return mem_r8(e + 4) | mem_r16(e + 72) << 8; }

/* it hit e, or its blast reached it (weapons.c): its own target, if that is
 * among what it reached, else the first */
void missile_cam_hit(u32 weapon, u32 e)
{
    if (weapon != s_cam.weapon || s_cam.over) return;
    const u32 target = mem_r32(weapon + W_TARGET);
    if (s_cam.struck && (target == 0xFFFFFFFFu || e != slot(target & 63u))) return;
    s_cam.struck = e;
    s_cam.struck_kind = kind_of(e);
}
/* a M.I.R.V. opens (weapon_split): the camera goes on with its first part */
void missile_cam_split(u32 weapon, u32 part)
{
    if (!part || weapon != s_cam.weapon || s_cam.over) return;
    s_cam.weapon = part;
    s_cam.life = 0x7FFF;
}

/* the view is the game's own again */
void missile_cam_put_back(void)
{
    if (!s_own.changed) return;
    const u32 v = s_own.view;
    for (u32 k = 0; k < 3; ++k) { mem_w32(v + 4 + 4 * k, (u32)s_own.pos[k]); mem_w16(v + 20 + 2 * k, s_own.ang[k]); }
    mem_w32(v + 196, s_own.hidden);
    mem_w32(v + 200, s_own.own);
    s_own.changed = false;
}

/* The seeker and what waits for an enemy to come into sight are worked out by
 * a draw pass (hud_update, logic/hud.c), from the view: it gets the player's. */
void missile_cam_aside(bool aside)
{
    static struct { s32 pos[3]; u16 ang[3]; bool is; } mine;
    if (aside ? !g_missile_cam || !s_own.changed : !mine.is) return;
    const u32 v = s_own.view, world = mem_r32(G_WORLD);
    for (u32 k = 0; k < 3; ++k) {
        if (aside) { mine.pos[k] = mem_r32s(v + 4 + 4 * k); mine.ang[k] = (u16)mem_r16(v + 20 + 2 * k); }
        mem_w32(v + 4 + 4 * k, (u32)(aside ? s_own.pos[k] : mine.pos[k]));
        mem_w16(v + 20 + 2 * k, aside ? s_own.ang[k] : mine.ang[k]);
    }
    mine.is = aside;
    view_matrices(v, world + 44, world + 76);
}

static float clamp01(float t) { return t < 0 ? 0 : t > 1 ? 1 : t; }
static float mix(float a, float b, float t) { return a + (b - a) * t; }
static Vec towards(Vec a, Vec b, float t) { return (Vec){ mix(a.x, b.x, t), mix(a.y, b.y, t), mix(a.z, b.z, t) }; }
static float length(Vec v) { return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
static Vec units(Vec v, Vec otherwise)
{
    const float n = length(v);
    return n < 1e-3f ? otherwise : (Vec){ v.x / n, v.y / n, v.z / n };
}

static bool still_flying(u32 w)
{
    const u32 base = mem_r32(G_WEAPONS), slot_i = (w - base - FIRST_WEAPON) / WEAPON_BYTES;
    if (slot_i > 31 || !(mem_r32(base + LIVE_WEAPONS) >> slot_i & 1u) || (mem_r32(w + W_OWNER) & 63u)) return false;
    return mem_r8(w + W_STATE) < 2 && mem_r16s(w + W_LIFE) <= s_cam.life;   /* (more to live: another one's by now) */
}

/* the target's place from the weapon's, or how far below it the ground is */
static float to_target(u32 w, Vec *t)
{
    const u32 target = mem_r32(w + W_TARGET);
    if (target != 0xFFFFFFFFu && (mem_r32(slot(target & 63u)) & 0x4000u)) {
        const u32 e = slot(target & 63u);
        *t = (Vec){ (mem_r32s(e + 8) - s_cam.at[0]) / 4096.0f, (mem_r32s(e + 12) - s_cam.at[1]) / 4096.0f, (mem_r32s(e + 16) - s_cam.at[2]) / 4096.0f };
        return length(*t);
    }
    *t = (Vec){ s_cam.ahead.x * 200, s_cam.ahead.y * 200, s_cam.ahead.z * 200 };
    GUEST_FRAME(f, 32);
    const u32 at = FRAME_AT(f, 0x10);
    for (u32 k = 0; k < 3; ++k) mem_w32(at + 4 * k, (u32)s_cam.at[k]);
    return (float)(ground_probe(at, 0, 0) - s_cam.at[1]) / 4096.0f * 1.5f;
}

/* After the tick and the game's own camera. */
void missile_cam_look(u32 v)
{
    const u32 scene = mem_r32(G_SCENE), mode = mem_r32(v + 80);
    const bool wanted = g_setting[SET_CONTROLS] && g_setting[SET_MISSILE_CAM] && (mode == 1 || mode == 2);
    const bool paused = (mem_r32(scene) & 0x20000000u) != 0;
    if (!wanted) { missile_cam_reset(); return; }
    if (!s_cam.weapon) { g_missile_cam = 0; return; }
    if (!paused) {
        if (!(mem_r32(scene + 296) & 0x1000u)) { missile_cam_reset(); return; }
        const u32 w = s_cam.weapon, me = slot(0);
        ++s_cam.held;
        if (!s_cam.over && !still_flying(w)) s_cam.over = true;
        if (!s_cam.over) {
            s_cam.life = mem_r16s(w + W_LIFE);
            for (u32 k = 0; k < 3; ++k) s_cam.at[k] = mem_r32s(w + W_POS + 4 * k);
            const Vec speed = { (float)mem_r32s(w + W_VELOCITY), (float)mem_r32s(w + W_VELOCITY + 4), (float)mem_r32s(w + W_VELOCITY + 8) };
            const Vec way = units(speed, (Vec){ 0, 0, 1 });
            s_cam.ahead = s_cam.flown ? units(towards(s_cam.ahead, way, 0.25f), way) : way;
            s_cam.flown = true;
        } else if (s_cam.struck) {
            /* the camera stays where it was hit and turns after it; once it is no more, to where it was */
            const u32 e = s_cam.struck;
            const bool there = (mem_r32(e) & 0x4000u) && kind_of(e) == s_cam.struck_kind;
            for (u32 k = 0; there && k < 3; ++k) s_cam.wreck[k] = mem_r32s(e + 8 + 4 * k);
            if (!s_cam.after) {
                const Vec to = { (float)(s_cam.wreck[0] - s_cam.at[0]) / 4096.0f, (float)(s_cam.wreck[1] - s_cam.at[1]) / 4096.0f, (float)(s_cam.wreck[2] - s_cam.at[2]) / 4096.0f };
                for (u32 k = 0; k < 3; ++k) s_cam.at[k] = s_cam.wreck[k];
                s_cam.off = (Vec){ s_cam.off.x - to.x, s_cam.off.y - to.y, s_cam.off.z - to.z };       /* (no jump: both go on from there) */
                s_cam.look = (Vec){ s_cam.look.x - to.x, s_cam.look.y - to.y, s_cam.look.z - to.z };
            }
            if (!s_cam.flown) {             /* (the O.S.L.: seen from where it was fired) */
                const Vec from = { (float)(s_cam.at[0] - mem_r32s(me + 8)), 0, (float)(s_cam.at[2] - mem_r32s(me + 16)) };
                s_cam.ahead = units(from, (Vec){ 0, 0, 1 });
                s_cam.flown = true;
            }
        } else if (!g_missile_cam) { missile_cam_reset(); return; }     /* (gone before the view was there, and nothing to show) */
        if (s_cam.held < HOLD) { g_missile_cam = 0; return; }
        if (s_cam.over && ++s_cam.after > AFTER) { missile_cam_reset(); return; }
        /* behind it, to one side and above (y grows downwards) */
        const Vec a = s_cam.ahead, across = units((Vec){ a.z, 0, -a.x }, (Vec){ 1, 0, 0 });
        float back, side, up;
        if (s_cam.over) {
            const float t = 1 - clamp01((float)s_cam.after / AFTER), far = mix(HIT_FAR, HIT_NEAR, t * t);
            back = 0.88f * far; side = 0.34f * far; up = 0.33f * far;
        } else {
            Vec target;
            const float t = clamp01(1 - to_target(w, &target) / NEAR_TARGET), wide = t * t * (3 - 2 * t);
            back = mix(52, 330, wide); side = mix(16, 127, wide); up = mix(13, 110, wide);
        }
        if (!s_cam.side) side = -side;
        const Vec off = { across.x * side - a.x * back, across.y * side - a.y * back - up, across.z * side - a.z * back };
        s_cam.off = s_cam.begun ? towards(s_cam.off, off, 0.18f) : off;
        Vec look = { a.x * 30, a.y * 30, a.z * 30 };
        if (s_cam.over) look = (Vec){ 0, 0, 0 };
        if (s_cam.over && s_cam.struck)
            look = (Vec){ (float)(s_cam.wreck[0] - s_cam.at[0]) / 4096.0f, (float)(s_cam.wreck[1] - s_cam.at[1]) / 4096.0f, (float)(s_cam.wreck[2] - s_cam.at[2]) / 4096.0f };
        s_cam.look = s_cam.begun ? towards(s_cam.look, look, 0.25f) : look;
        s_cam.begun = true;
        g_missile_cam = 1;
    }
    if (!g_missile_cam) return;

    s_own.view = v; s_own.changed = true; s_own.hidden = mem_r32(v + 196); s_own.own = mem_r32(v + 200);
    for (u32 k = 0; k < 3; ++k) { s_own.pos[k] = mem_r32s(v + 4 + 4 * k); s_own.ang[k] = (u16)mem_r16(v + 20 + 2 * k); }
    const float off[3] = { s_cam.off.x, s_cam.off.y, s_cam.off.z };
    for (u32 k = 0; k < 3; ++k) mem_w32(v + 4 + 4 * k, (u32)(s_cam.at[k] + (s32)(off[k] * 4096.0f)));
    mem_w32(v + 8, mem_r32(v + 8) + (u32)view_ground_clearance(v + 4));
    /* it looks a little ahead of the missile, or at what was hit */
    const float to[3] = { (float)(s_cam.at[0] - mem_r32s(v + 4)) / 4096.0f + s_cam.look.x, (float)(s_cam.at[1] - mem_r32s(v + 8)) / 4096.0f + s_cam.look.y,
                          (float)(s_cam.at[2] - mem_r32s(v + 12)) / 4096.0f + s_cam.look.z };
    const s32 x = (s32)(to[0] * 16), y = (s32)(to[1] * 16), z = (s32)(to[2] * 16), flat = (s32)(sqrtf(to[0] * to[0] + to[2] * to[2]) * 16);
    mem_w16(v + 20, (u32)ratan2(-y, flat));
    mem_w16(v + 22, (u32)ratan2(x, z));
    mem_w16(v + 24, 0);
    /* the player's aircraft is outside: drawn as every other, where it is
     * (the view's own one, + 200, has a fixed place in the picture) */
    mem_w32(v + 196, 0xFFFFFFFFu);
    mem_w32(v + 200, 0xFFFFFFFFu);
}
