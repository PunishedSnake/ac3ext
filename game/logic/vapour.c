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
 * Where a wing is, its own model says (wing_take): the sheet runs from its
 * leading edge to behind its trailing edge at every place along the span, just
 * over its upper side. With one outline for all it hung beside a delta and in
 * front of a swept wing.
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

/* ---- the shape of a wing ----
 * At COLS places along the half span, out from the body: where the wing begins
 * and ends (forward is up), and how high its upper side is at CHORD places in
 * between (down is up). In units, as the wingtips are. */
enum { COLS = 7, CHORD = 5, PARTS = 4, POINTS = 200 /* of a part */, CUTS = 160 };
static const float k_col[COLS] = { 0.17f, 0.29f, 0.42f, 0.56f, 0.70f, 0.84f, 0.95f };
typedef struct { u32 mesh, generation; bool known; float half, lead[COLS], trail[COLS], top[COLS][CHORD]; } Wing;
static Wing s_wing[FLYERS];
void vapour_wings_forget(void) { memset(s_wing, 0, sizeof s_wing); }     /* (a model's number is another aircraft's now) */
typedef struct { float z0, y0, z1, y1; } Cut;                           /* a polygon's, by the plane at one of the places; z0 the further back */

static u32 cuts_at(float x, const float (*at)[3], u32 points, const u32 lists[2], bool lit, Cut *out, u32 n)
{
    static const u8 k_round[2][4] = { { 0, 1, 2, 0 }, { 0, 1, 3, 2 } };                 /* a quad's corners go as a strip's */
    for (u32 l = 0; l < 2; ++l) {
        const u32 corners = 3 + l;
        u32 q = lists[l] + 4;
        for (u32 left = mem_r32(lists[l]); left && left < 1024 && n < CUTS; --left, q += lit ? 24 : l ? 36 : 32) {
            const float *p[4];
            bool fine = true;
            for (u32 c = 0; c < corners; ++c) { const u32 k = mem_r8(q + 4 + k_round[l][c]); fine &= k < points; p[c] = at[k < points ? k : 0]; }
            if (!fine) continue;
            /* (fins, and the sides of the body, are no wing) */
            const float a[3] = { p[1][0] - p[0][0], p[1][1] - p[0][1], p[1][2] - p[0][2] }, b[3] = { p[2][0] - p[0][0], p[2][1] - p[0][1], p[2][2] - p[0][2] };
            const float nx = a[1] * b[2] - a[2] * b[1], ny = a[2] * b[0] - a[0] * b[2], nz = a[0] * b[1] - a[1] * b[0];
            if (ny * ny < 0.15f * (nx * nx + ny * ny + nz * nz)) continue;
            Cut cut = { 1e9f, 0, -1e9f, 0 };
            for (u32 c = 0; c < corners; ++c) {
                const float *const from = p[c], *const to = p[(c + 1) % corners];
                if ((from[0] < x) == (to[0] < x)) continue;
                const float t = (x - from[0]) / (to[0] - from[0]), y = from[1] + (to[1] - from[1]) * t, z = from[2] + (to[2] - from[2]) * t;
                if (z < cut.z0) { cut.z0 = z; cut.y0 = y; }
                if (z > cut.z1) { cut.z1 = z; cut.y1 = y; }
            }
            if (cut.z1 >= cut.z0) out[n++] = cut;
        }
    }
    return n;
}

static void wing_take(Wing *w, u32 e)
{
    /* model_prepare.c: the player's own is made of parts, of which the second is
     * its hull, and the third, eighth and tenth what moves on it (wings that
     * swing, tails); the others are each of a piece */
    const u32 table = mem_r32(mem_r32(G_WORLD) + 592);
    const bool lit = mem_r8(e + 5) & 1u;
    static const u8 k_part[PARTS] = { 1, 2, 7, 9 };
    static float at[PARTS][POINTS][3];
    u32 count[PARTS], lists[PARTS][2], parts = 0, whole = 0;
    for (u32 k = 0; k < (lit ? PARTS : 1u); ++k) {
        const u32 model = lit ? mem_r32(mem_r32(table + 12) + 4u * k_part[k]) : mem_r32(table + 16u * mem_r8(e + 4));
        const u32 points = model >> 28 == 8 ? mem_r32(model + 12) : 0;                  /* (its nearest shape) */
        if (!k) {
            if (w->mesh == points && w->generation == g_map_generation) return;
            *w = (Wing){ .mesh = points, .generation = g_map_generation };
        }
        const u32 n = points >> 28 == 8 ? mem_r32(points) : 0, l[2] = { mem_r32(model + 20), mem_r32(model + 24) };
        if (n < 3 || n > POINTS || l[0] >> 28 != 8 || l[1] >> 28 != 8) { if (k) continue; return; }
        for (u32 i = 0; i < n; ++i) {
            const u32 three = points + 4 + 20 * (i / 3), c = i % 3;
            float *const p = at[parts][i];
            p[0] = (float)mem_r16s(three + 4 * c) / 4.0f; p[1] = (float)mem_r16s(three + 4 * c + 2) / 4.0f; p[2] = (float)mem_r16s(three + 12 + 2 * c) / 4.0f;
            w->half = AC3_MAX(w->half, p[0]);
        }
        count[parts] = n; lists[parts][0] = l[0]; lists[parts][1] = l[1]; whole += n;
        ++parts;
    }
    if (w->half < 4.0f) return;
    static Cut cut[CUTS];
    const float near = 0.03f * w->half;
    for (s32 c = COLS - 1; c >= 0; --c) {                               /* from the tip, which is nothing but wing */
        u32 cuts = 0;
        for (u32 k = 0; k < parts; ++k) cuts = cuts_at(k_col[c] * w->half, (const float (*)[3])at[k], count[k], lists[k], lit, cut, cuts);
        if (!cuts) return;
        for (u32 i = 1; i < cuts; ++i) { const Cut one = cut[i]; u32 k = i; for (; k && cut[k - 1].z0 > one.z0; --k) cut[k] = cut[k - 1]; cut[k] = one; }
        /* the pieces that hang together; of these the longest, or the one that goes on from the last place's */
        float best = -1e9f, from = 0, to = 0;
        for (u32 i = 0; i < cuts; ) {
            float a = cut[i].z0, b = cut[i].z1;
            for (++i; i < cuts && cut[i].z0 <= b + near; ++i) b = AC3_MAX(b, cut[i].z1);
            const float good = c == COLS - 1 ? b - a : AC3_MIN(b, w->lead[c + 1]) - AC3_MAX(a, w->trail[c + 1]);
            if (good > best) { best = good; from = a; to = b; }
        }
        /* at the root the body begins: there the edges go on as they came */
        if (c < COLS - 2) {
            const float on = (k_col[c + 1] - k_col[c]) / (k_col[c + 2] - k_col[c + 1]), slack = 0.16f * w->half;
            to = AC3_MIN(to, w->lead[c + 1] + AC3_MAX((w->lead[c + 1] - w->lead[c + 2]) * on, 0.0f) + slack);
            from = AC3_MAX(from, w->trail[c + 1] + AC3_MIN((w->trail[c + 1] - w->trail[c + 2]) * on, 0.0f) - slack);
        }
        w->lead[c] = to; w->trail[c] = from;
        for (u32 k = 0; k < CHORD; ++k) {
            const float z = to - (to - from) * (0.02f + 0.96f * (float)k / (CHORD - 1));
            float y = 1e9f;
            for (u32 i = 0; i < cuts; ++i) if (z >= cut[i].z0 && z <= cut[i].z1)
                y = AC3_MIN(y, cut[i].y0 + (cut[i].y1 - cut[i].y0) * (z - cut[i].z0) / AC3_MAX(cut[i].z1 - cut[i].z0, 0.01f));
            w->top[c][k] = y < 1e8f ? y : k ? w->top[c][k - 1] : c + 1 < COLS ? w->top[c + 1][k] : 0;
        }
    }
    w->known = true;
#if defined(AC3_SCRIPTED) || defined(AC3_DEBUG)
    extern void rt_log(const char *fmt, ...);
    rt_log("vapour: model %d, %u points, half span %.1f, root %.1f to %.1f, tip %.1f to %.1f, %.1f high\n", lit ? -1 : (int)mem_r8(e + 4), (unsigned)whole, (double)w->half,
           (double)w->lead[1], (double)w->trail[1], (double)w->lead[COLS - 1], (double)w->trail[COLS - 1], (double)-w->top[1][2]);
#endif
}
/* there: out along the half span (0 to 1), so many chords behind the leading edge */
static void wing_at(const Wing *w, float out, float back, float *y, float *z, float *chord)
{
    u32 c = 0;
    while (c < COLS - 2 && out > k_col[c + 1]) ++c;
    const float t = AC3_CLAMP((out - k_col[c]) / (k_col[c + 1] - k_col[c]), 0.0f, 1.3f);
    const float lead = w->lead[c] + (w->lead[c + 1] - w->lead[c]) * t, trail = w->trail[c] + (w->trail[c + 1] - w->trail[c]) * t;
    const float place = AC3_CLAMP(back, 0.0f, 1.0f) * (CHORD - 1);
    const u32 k = AC3_MIN((u32)place, CHORD - 2u);
    const float s = place - (float)k, a = w->top[c][k] + (w->top[c][k + 1] - w->top[c][k]) * s, b = w->top[c + 1][k] + (w->top[c + 1][k + 1] - w->top[c + 1][k]) * s;
    *chord = lead - trail;
    *z = lead - back * *chord;
    *y = a + (b - a) * AC3_MIN(t, 1.0f);
}

static void wings_draw(const Sight *s, const Wing *w, float strong, u32 beat, u32 who)
{
    enum { ALONG = 6, ACROSS = 7 };
    static const float k_across[ACROSS] = { 0.45f, 0.95f, 1.0f, 0.85f, 0.6f, 0.3f, 0.0f };                          /* how thick, at k_col */
    static const float k_along[ALONG][3] = { { 0.02f, 0.0f, 0.004f }, { 0.18f, 0.75f, 0.03f }, { 0.42f, 1.0f, 0.05f }, { 0.72f, 0.8f, 0.05f }, { 1.0f, 0.45f, 0.04f }, { 1.30f, 0.0f, 0.03f } };    /* in chords, how thick, how high over it */
    if (!w->known) return;
    for (s32 side = -1; side <= 1; side += 2) {
        Mist at[ALONG][ACROSS];
        for (u32 a = 0; a < ACROSS; ++a) for (u32 l = 0; l < ALONG; ++l) {
            const u32 cell = a + 8 * l + 64 * (u32)(side + 1) + 1024 * who;
            const float t = (float)(beat & 1u) / 2.0f, thin = 0.35f + 0.65f * (noise(cell, beat >> 1) * (1.0f - t) + noise(cell, (beat >> 1) + 1) * t);
            float y, z, chord;
            wing_at(w, k_col[a], k_along[l][0], &y, &z, &chord);
            at[l][a] = mist(s, (float)side * k_col[a] * w->half, y - (k_along[l][2] + 0.012f) * w->half, z, 0.30f * strong * k_across[a] * k_along[l][1] * thin);
        }
        const u32 run = surfaces();
        for (u32 l = 0; l + 1 < ALONG; ++l) for (u32 a = 0; a + 1 < ACROSS; ++a) patch(&at[l][a], &at[l][a + 1], &at[l + 1][a], &at[l + 1][a + 1]);
        surfaces_done(s, run);
        for (u32 n = 0; n < 10; ++n) {                                  /* puffs over it, close together at the root */
            const u32 cell = n + 32 * (u32)(side + 1) + 128 * who + 64;
            const float out = 0.20f + 0.60f * (float)(n % 5) / 5.0f + 0.05f * noise(cell, 1);
            float y, z, chord;
            wing_at(w, out, n < 5 ? 0.32f : 0.72f, &y, &z, &chord);
            const float wide = AC3_CLAMP(0.55f * chord, 0.10f * w->half, 0.34f * w->half);
            puff(s, (float)side * out * w->half, y - 0.22f * wide - 0.02f * w->half * noise(cell, 2), z, wide, 0.20f * strong * (1.0f - 0.6f * out), cell, beat);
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
        if (aircraft_leans(i, m)) {
            /* the one the camera follows leans with the stick: its model is
             * placed from the eye. Back into the world, where the rest is. */
            const u32 eye = mem_r32(world + 40);
            float from[3];
            for (u32 k = 0; k < 3; ++k) from[k] = -(float)mem_r16s(eye + 44 + 2 * k) / 64.0f;
            for (u32 k = 0; k < 3; ++k) {
                s.at[k] = s.p.r[0][k] * from[0] + s.p.r[1][k] * from[1] + s.p.r[2][k] * from[2];
                for (u32 c = 0; c < 3; ++c)
                    s.m[k][c] = (s.p.r[0][k] * (float)mem_r16s(m + 2 * c) + s.p.r[1][k] * (float)mem_r16s(m + 6 + 2 * c) + s.p.r[2][k] * (float)mem_r16s(m + 12 + 2 * c)) / 4096.0f;
            }
        }
        const u32 tips = tips_of(e, type);
        const float span = AC3_CLAMP(fabsf((float)mem_r16s(tips)) / 512.0f, 20.0f, 50.0f);
        const float aft = AC3_MAX((float)mem_r16s(tips + 4) / 512.0f, -0.6f * span);
        s.entry = (u32)AC3_CLAMP((s32)(depth - span) >> 3, 12, 4094) - 12;
        if (air->cone >= 0.03f) collar_draw(&s, span, aft, air->cone, beat, i);
        if (air->wing >= 0.03f) { wing_take(&s_wing[i], e); wings_draw(&s, &s_wing[i], air->wing, beat, i); }
    }
}
