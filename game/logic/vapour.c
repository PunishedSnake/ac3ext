/*
 * logic/vapour.c - the clouds an aircraft makes for itself (VAPOUR).
 *
 * Moist air that a wing or a fast body stretches gets cold enough for its
 * water to show, for as long as the low pressure lasts:
 *
 *   - near the speed of sound, a collar about the body from the cockpit to the
 *     wings' trailing edge, where the shock squeezes the air again. It belongs to the
 *     transonic band, about Mach 0.93 to 1.05, whichever way the aircraft goes
 *     through it, and is no proof of Mach 1. Who stays in the band loses most
 *     of it after a few seconds (s->damp): it is a moment, not a costume.
 *   - in a hard turn, a sheet over each wing, from about 5 g, all of it at 8 (with the one of
 *     level flight);
 *     none when slow (a High-G turn's end).
 *
 * Both are measured from where the aircraft is and points, tick by tick, so
 * they are the same for the player, everybody else, and the replay. (That one
 * has places in whole units: a pull taken from them would be 18 g in level
 * flight, so it is the speed times how far the nose turned.) The HUD's number
 * is 28 times the units a tick; the speed of sound falls with the height as in
 * the standard atmosphere, and the high air is dry.
 *
 * Drawn as the smoke puffs of the game's explosions in grey, small and many,
 * over thin surfaces that hold them together, all of it added to the picture
 * with its own depth: the aircraft hides what is behind it. Their colour is the
 * haze's, paler: white by day, faint at night.
 */
#include "logic/world_sprite.h"
#include "logic/settings.h"
#include "logic/vapour.h"
#include "logic/planes.h"

enum { FLYERS = 32, TYPES = 31, SPOKES = 16 };
#define K_TIPS 0x800B4144u              /* the wingtips of each type, where its trails begin (step7.c) */

typedef struct { s32 was[3]; float nose[3], speed, cone, wing, damp; u8 known; } Air;
static Air s_air[FLYERS];

void vapour_reset(void) { memset(s_air, 0, sizeof s_air); }

static u32 tips_of(u32 e, s32 type) { const u32 own = plane_tips(e); return own ? own : K_TIPS + 16u * (u32)type; }

static float band(float x, float a, float b) { return AC3_CLAMP((x - a) / (b - a), 0.0f, 1.0f); }

/* An aircraft in the air whose wings are known, or -1. The game's last six are
 * other fits of earlier ones, and have no entry of their own. */
static s32 type_of(u32 e)
{
    static const u8 k_same[6] = { 4, 6, 16, 20, 22, 23 };
    if ((mem_r32(e) & 0x14000u) != 0x14000u) return -1;
    const s32 type = mem_r16s(e + 72);
    return type > 0 && type < TYPES ? type : type >= TYPES && type < TYPES + 6 ? k_same[type - TYPES] : -1;
}

/* After everything has moved (sim_step7), of a replay too. */
void vapour_tick(void)
{
    if (!g_setting[SET_VAPOUR]) return;
    const s32 mission = mem_r16s(mem_r32(G_SCENE) + SC_MISSION);
    if (mission == 42 || mission == 56) return;                         /* (in space) */
    GUEST_FRAME(f, 0x40);
    const u32 m = FRAME_AT(f, 0x10);
    for (u32 i = 0; i < FLYERS; ++i) {
        Air *const s = &s_air[i];
        const u32 e = slot(i);
        if (type_of(e) < 0) { s->known = 0; s->cone = s->wing = 0; continue; }
        float speed = 0, turned = 0;
        for (u32 k = 0; k < 3; ++k) {
            const s32 at = mem_r32s(e + 8 + 4 * k);
            const float v = (float)(s32)((u32)at - (u32)s->was[k]) / 4096.0f;
            s->was[k] = at;
            speed += v * v;
        }
        speed = sqrtf(speed);
        rot_matrix_yxz(e + 24, m);
        for (u32 k = 0; k < 3; ++k) {
            const float nose = (float)mem_r16s(m + 6 * k + 4) / 4096.0f, d = nose - s->nose[k];
            s->nose[k] = nose;
            turned += d * d;
        }
        if (speed > 300.0f) s->known = 0;                               /* (put somewhere else) */
        if (s->known < 2) { s->speed = speed; if (speed <= 300.0f) ++s->known; s->cone = s->wing = 0; continue; }
        s->speed += (speed - s->speed) * 0.25f;
        speed = s->speed;
        const float g = speed * sqrtf(turned) * 18.6f;                  /* (units a tick and tick: 0.2032 m x 30 x 30 / 9.81) */
        const float feet = AC3_CLAMP((float)-(s->was[1] >> 12) / 1.5f, 0.0f, 60000.0f);
        const float sound = 72.2f * sqrtf(AC3_MAX(288.15f - 0.00198f * feet, 216.65f));         /* (km/h) */
        const float mach = 28.0f * speed / sound, damp = 1.0f - 0.55f * band(feet, 8000.0f, 32000.0f);
        const float cone = band(mach, 0.925f, 0.975f) * band(mach, 1.055f, 1.015f);
        s->damp = AC3_CLAMP(s->damp + (cone > 0.05f ? 1.0f / 150.0f : -1.0f / 90.0f), 0.0f, 1.0f);
        const float to_cone = cone * damp * (1.0f - 0.7f * band(s->damp, 0.6f, 1.0f));
        const float to_wing = damp * AC3_MAX(band(g, 4.0f, 7.5f) * band(mach, 0.30f, 0.50f), 0.55f * cone * (1.0f - 0.7f * band(s->damp, 0.6f, 1.0f)));
        s->cone += (to_cone - s->cone) * 0.18f;
        s->wing += (to_wing - s->wing) * (to_wing > s->wing ? 0.25f : 0.12f);
    }
}

/* ---- the picture ---- */

typedef struct { Corner c; u32 rgb; bool ok; } Mist;

static float noise(u32 a, u32 b)
{
    u32 h = a * 374761393u + b * 668265263u;
    h = (h ^ h >> 13) * 1274126177u;
    return (float)((h ^ h >> 16) & 255u) / 255.0f;
}

typedef struct { ViewProj p; float m[3][3], at[3], light[3]; u32 entry; } Sight;         /* entry: where in the picture's order */

/* a point of the aircraft (right, down, forward; units), so bright */
static Mist mist(const Sight *s, float x, float y, float z, float bright)
{
    float world[3], view[3];
    for (u32 k = 0; k < 3; ++k) world[k] = (s->at[k] + s->m[k][0] * x + s->m[k][1] * y + s->m[k][2] * z) * NEAR;
    view_at(&s->p, world[0], world[1], world[2], view);
    ViewPoint c;
    Mist out = { .ok = false };
    if (!view_screen(&s->p, view, &c)) return out;
    out.ok = true;
    out.c = (Corner){ dr_pt((u32)(c.x >> 4), (u32)(c.y >> 4)), (u16)c.z, (u8)((c.x & 15) | (c.y & 15) << 4), NEAR_BITS };
    bright = AC3_CLAMP(bright, 0.0f, 1.0f);
    out.rgb = (u32)(s->light[0] * bright) | (u32)(s->light[1] * bright) << 8 | (u32)(s->light[2] * bright) << 16;
    return out;
}

static void patch(const Mist *a, const Mist *b, const Mist *c, const Mist *d)
{
    if (!a->ok || !b->ok || !c->ok || !d->ok || !(a->rgb | b->rgb | c->rgb | d->rgb)) return;
    GsPoly *const q = dr_poly(0x3A000000u | a->rgb);
    dr_rgb4(q, b->rgb, c->rgb, d->rgb);
    dr_at4(q, NOTE_FRACTIONS | NOTE_DEPTHS, a->c, b->c, c->c, d->c);
}

/* a puff there: across units wide; one of the four fullest, turning slowly */
static void puff(const Sight *s, float x, float y, float z, float across, float bright, u32 cell, u32 beat)
{
    float at[3];
    for (u32 k = 0; k < 3; ++k) at[k] = s->at[k] + s->m[k][0] * x + s->m[k][1] * y + s->m[k][2] * z;
    const u32 kind = (u32)(noise(cell, 7) * 3.99f), turn = (u32)(noise(cell, 11) * 4096.0f) + beat * (cell & 1u ? 40u : 4056u);
    /* it comes and goes: another one every eighth tick, each at its own time */
    const float t = (float)((beat + cell * 3u) & 7u) / 8.0f, now = noise(cell, (beat + cell * 3u) >> 3), then = noise(cell, ((beat + cell * 3u) >> 3) + 1);
    bright *= 0.45f + 0.55f * (now * (1.0f - t) + then * t);
    const u32 rgb = (u32)(s->light[0] * bright) | (u32)(s->light[1] * bright) << 8 | (u32)(s->light[2] * bright) << 16;
    world_sprite(&s->p, at, across, turn & 4095u, rgb, PUFF_GREY, kind << 6, 128, 64);
}

/* the surfaces from run on (the puffs go in one by one) */
static u32 surfaces(void) { const u32 run = gr_pos(); dr_state(0xE1000220u); return run; }
static void surfaces_done(const Sight *s, u32 run) { mem_w32(G_SCRATCH + 4, dr_link(mem_r32(G_SCRATCH) + 4 * s->entry, run, mem_r32(G_SCRATCH + 4))); }

static void collar_draw(const Sight *s, float span, float aft, float strong, u32 beat, u32 who)
{
    /* along the aircraft, the radius, how thick: in half spans */
    static const float k_ring[5][3] = { { 0.95f, 0.10f, 0.0f }, { 0.60f, 0.26f, 0.35f }, { 0.28f, 0.42f, 0.8f }, { 0.04f, 0.54f, 1.0f }, { -0.05f, 0.66f, 0.0f } };
    Mist ring[5][SPOKES + 1];
    for (u32 n = 0; n < SPOKES; ++n) {
        const s32 turn = (s32)(n * 4096u / SPOKES);
        const float sn = (float)rsin(turn) / 4096.0f, cs = (float)rcos(turn) / 4096.0f;
        const float t = (float)(beat & 3u) / 4.0f, streak = 0.4f + 0.6f * (noise(n + 64 * who, beat >> 2) * (1.0f - t) + noise(n + 64 * who, (beat >> 2) + 1) * t);
        for (u32 r = 0; r < 5; ++r)
            ring[r][n] = mist(s, sn * k_ring[r][1] * span, cs * k_ring[r][1] * span * 0.8f, aft + k_ring[r][0] * span, 0.13f * strong * k_ring[r][2] * streak);
    }
    for (u32 r = 0; r < 5; ++r) ring[r][SPOKES] = ring[r][0];
    const u32 run = surfaces();
    for (u32 r = 0; r < 4; ++r) for (u32 n = 0; n < SPOKES; ++n) patch(&ring[r][n], &ring[r][n + 1], &ring[r + 1][n], &ring[r + 1][n + 1]);
    surfaces_done(s, run);
    /* the puffs, in three rings, wider and closer together towards the shock */
    static const struct { float z, r, wide; u8 n; } k_puffs[3] = { { 0.50f, 0.24f, 0.30f, 6 }, { 0.26f, 0.38f, 0.38f, 9 }, { 0.06f, 0.50f, 0.42f, 12 } };
    for (u32 r = 0; r < 3; ++r) for (u32 n = 0; n < k_puffs[r].n; ++n) {
        const u32 cell = n + 16 * r + 128 * who + 7;
        const s32 turn = (s32)((n * 4096u + 2048u * r) / k_puffs[r].n);
        const float radius = k_puffs[r].r * span * (0.9f + 0.2f * noise(cell, 3));
        puff(s, (float)rsin(turn) / 4096.0f * radius, (float)rcos(turn) / 4096.0f * radius * 0.8f, aft + k_puffs[r].z * span,
             k_puffs[r].wide * span, 0.13f * strong, cell, beat);
    }
}

static void wings_draw(const Sight *s, float span, float aft, float drop, float strong, u32 beat, u32 who)
{
    enum { ALONG = 5, ACROSS = 4 };
    static const float k_across[ACROSS][2] = { { 0.10f, 0.5f }, { 0.34f, 1.0f }, { 0.64f, 0.75f }, { 0.95f, 0.0f } };        /* where, how thick */
    static const float k_along[ALONG][3] = { { 0.05f, 0.0f, 0.02f }, { 0.25f, 0.8f, 0.06f }, { 0.55f, 1.0f, 0.09f }, { 0.95f, 0.5f, 0.08f }, { 1.25f, 0.0f, 0.06f } };    /* from the leading edge in chords, how thick, how high */
    /* the leading edge and the chord, as far out */
    float lead_at(float out) { return aft + (0.88f - 0.80f * out) * span; }
    float chord_at(float out) { return (0.82f - 0.55f * out) * span; }
    for (s32 side = -1; side <= 1; side += 2) {
        Mist at[ALONG][ACROSS];
        for (u32 a = 0; a < ACROSS; ++a) for (u32 l = 0; l < ALONG; ++l) {
            const u32 cell = a + 8 * l + 64 * (u32)(side + 1) + 1024 * who;
            const float out = k_across[a][0], t = (float)(beat & 1u) / 2.0f, thin = 0.35f + 0.65f * (noise(cell, beat >> 1) * (1.0f - t) + noise(cell, (beat >> 1) + 1) * t);
            at[l][a] = mist(s, (float)side * out * span, drop * out - k_along[l][2] * span, lead_at(out) - k_along[l][0] * chord_at(out),
                            0.30f * strong * k_across[a][1] * k_along[l][1] * thin);
        }
        const u32 run = surfaces();
        for (u32 l = 0; l + 1 < ALONG; ++l) for (u32 a = 0; a + 1 < ACROSS; ++a) patch(&at[l][a], &at[l][a + 1], &at[l + 1][a], &at[l + 1][a + 1]);
        surfaces_done(s, run);
        for (u32 n = 0; n < 10; ++n) {                                  /* puffs over it, close together at the root */
            const u32 cell = n + 32 * (u32)(side + 1) + 128 * who + 64;
            const float out = 0.14f + 0.62f * (float)(n % 5) / 5.0f + 0.05f * noise(cell, 1), along = n < 5 ? 0.35f : 0.75f;
            puff(s, (float)side * out * span, drop * out - (0.07f + 0.05f * noise(cell, 2)) * span, lead_at(out) - along * chord_at(out),
                 (0.34f - 0.18f * out) * span, 0.20f * strong * (1.0f - 0.6f * out), cell, beat);
        }
    }
}

/* In effects_draw's work: the eye at scratch + 8, the view set. */
void vapour_draw(void)
{
    if (!g_setting[SET_VAPOUR]) return;
    GUEST_FRAME(f, 0x40);
    const u32 world = mem_r32(G_WORLD), beat = mem_r32(world + 12), haze = mem_r32(mem_r32(world + 580) + 8);
    Sight s;
    bool ready = false;
    for (u32 i = 0; i < FLYERS; ++i) {
        const Air *const air = &s_air[i];
        if (air->cone < 0.03f && air->wing < 0.03f) continue;
        const u32 e = slot(i);
        const s32 type = type_of(e);
        if (type < 0) continue;
        float far = 0;
        for (u32 k = 0; k < 3; ++k) {
            s.at[k] = (float)(s32)(mem_r32(e + 8 + 4 * k) - mem_r32(G_SCRATCH + 8 + 4 * k)) / 4096.0f;
            far += s.at[k] * s.at[k];
        }
        far = sqrtf(far);
        if (far < 30.0f || far > 3000.0f) continue;                     /* (from inside; or a few pixels) */
        if (!ready) {
            ready = true;
            view_proj(&s.p);
            s.p.t[0] = s.p.t[1] = s.p.t[2] = 0;
            for (u32 c = 0; c < 3; ++c) s.light[c] = 60.0f + 0.78f * (float)(haze >> (8 * c) & 255u);
        }
        const float depth = s.p.r[2][0] * s.at[0] + s.p.r[2][1] * s.at[1] + s.p.r[2][2] * s.at[2];
        if (depth < 20.0f) continue;
        const u32 m = FRAME_AT(f, 0x10);
        rot_matrix_yxz(e + 24, m);
        for (u32 k = 0; k < 9; ++k) s.m[k / 3][k % 3] = (float)mem_r16s(m + 2 * k) / 4096.0f;
        const u32 tips = tips_of(e, type);
        const float span = AC3_CLAMP(fabsf((float)mem_r16s(tips)) / 512.0f, 20.0f, 50.0f);
        const float drop = (float)mem_r16s(tips + 2) / 512.0f, aft = AC3_MAX((float)mem_r16s(tips + 4) / 512.0f, -0.6f * span);
        s.entry = (u32)AC3_CLAMP((s32)(depth - span) >> 3, 12, 4094) - 12;
        if (air->cone >= 0.03f) collar_draw(&s, span, aft, air->cone, beat, i);
        if (air->wing >= 0.03f) wings_draw(&s, span, aft, drop, air->wing, beat, i);
    }
}
