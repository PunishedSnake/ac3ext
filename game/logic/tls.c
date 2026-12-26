/*
 * logic/tls.c - the ADF-01's Tactical Laser System.
 *
 * As the later games have it (Ace Combat 5 and Zero, by the wiki's page): a
 * beam out of the nose that burns for a while and goes where the nose goes;
 * what it touches is gone, in the air and on the ground, and nothing can evade
 * it, for it takes no time to arrive. Fourteen charges, and it charges while it
 * fires. How long it burns and what it takes to charge no source says: five
 * seconds, and twelve from one beam to the next.
 *
 * It has the plasma beam's place among the weapons (scene + 938, 939), so the
 * hangar, the count and SELECT treat it as any other; only firing it comes
 * here. Its hits go into the game's own list of damage, as the O.S.L.'s do: the
 * game counts them, scores them and has them say so on the radio.
 *
 * The replay's record has no place for it: there its victims just explode.
 */
#include "logic/planes.h"
#include "logic/tls.h"
#include "logic/world_sprite.h"

enum { BURNS = 150, CHARGING = 360, KILLS = 0x800 /* the O.S.L.'s mark: all of its hit points */,
       SHOT = 25 /* its sound, as the beam begins; what goes on after it is our own (tls_sound.c) */ };
static const float k_reach = 30000.0f, k_wide = 5.0f;  /* units of 0.2 m: 6 km, and how near is touched */

static struct { u16 charges, burns, waits; float from[3], to[3], length; bool ground; } s_tls;

static u32 kind(void) { return mem_r8(mem_r32(G_SCENE) + 939); }

void tls_fit(void)
{
    const Plane *const p = plane_flown();
    memset(&s_tls, 0, sizeof s_tls);
    if (p) s_tls.charges = p->tls;
    if (s_tls.charges) tls_sound_make();
}
void tls_quiet(void) { s_tls.burns = 0; }
bool tls_burns(void) { return s_tls.burns != 0; }
bool tls_aboard(void) { const Plane *const p = plane_flown(); return p && p->tls && kind() == TLS_KIND; }
u32 tls_charges(void) { return s_tls.charges; }

void tls_fire(void)
{
    if (!s_tls.charges || s_tls.waits || s_tls.burns) return;
    --s_tls.charges;
    s_tls.burns = BURNS;
    s_tls.waits = CHARGING;
    mem_w32(mem_r32(G_PLAYER) + 16, mem_r32(mem_r32(G_PLAYER) + 16) | 0x4000u);
    sound_play(SHOT);
    hud_alert_launch(7);
}

static float nose(void) { return (float)mem_r16s(mem_r32(mem_r32(G_EXIT) + 12) + 0x94) / 256.0f; }     /* (the gun's place, in 64ths of a quarter) */
/* where it begins, so far ahead of the aircraft's middle and so far under it, and which way it goes */
static void muzzle(float ahead, float under, float from[3], float way[3])
{
    GUEST_FRAME(f, 0x40);
    const u32 e = slot(0), m = FRAME_AT(f, 0x10);
    rot_matrix_yxz(e + 24, m);
    for (u32 k = 0; k < 3; ++k) {
        way[k] = (float)mem_r16s(m + 6 * k + 4) / 4096.0f;
        from[k] = (float)mem_r32s(e + 8 + 4 * k) / 4096.0f + way[k] * ahead + (float)mem_r16s(m + 6 * k + 2) / 4096.0f * under;
    }
}
/* ... and where it ends: on the ground, or as far as it reaches */
static void aim(void)
{
    GUEST_FRAME(f, 0x60);
    const u32 a = FRAME_AT(f, 0x30), b = FRAME_AT(f, 0x40), hit = FRAME_AT(f, 0x50);
    float way[3], length = 0;
    muzzle(nose(), 2.5f, s_tls.from, way);
    for (u32 k = 0; k < 3; ++k) {
        s_tls.to[k] = s_tls.from[k] + way[k] * k_reach;
        mem_w32(a + 4 * k, (u32)(s32)(s_tls.from[k] * 4096.0f));
        mem_w32(b + 4 * k, (u32)(s32)AC3_CLAMP(s_tls.to[k] * 4096.0f, -2.1e9f, 2.1e9f));
    }
    s_tls.ground = terrain_raycast(a, b, hit, G_SCRATCH) != 0x7FFFFFFF;
    if (s_tls.ground) for (u32 k = 0; k < 3; ++k) s_tls.to[k] = (float)mem_r32s(hit + 4 * k) / 4096.0f;
    for (u32 k = 0; k < 3; ++k) { const float d = s_tls.to[k] - s_tls.from[k]; length += d * d; }
    s_tls.length = sqrtf(length);
}

/* what is in it: as near to the line as the thing is large */
static void burn(void)
{
    const u32 owner = mem_r32(slot(0));
    float way[3], long2 = 0;
    for (u32 k = 0; k < 3; ++k) { way[k] = s_tls.to[k] - s_tls.from[k]; long2 += way[k] * way[k]; }
    if (long2 < 1.0f) return;
    for (u32 i = 1; i < 64; ++i) {
        const u32 e = slot(i), what = mem_r32(e);
        if ((what & 0x4200u) != 0x4200u || (what & owner & 0x1C0u) || mem_r16s(e + 78) <= 0 || (mem_r32(e + 84) & KILLS)) continue;
        float at[3], along = 0, off = 0;
        for (u32 k = 0; k < 3; ++k) { at[k] = (float)mem_r32s(e + 8 + 4 * k) / 4096.0f - s_tls.from[k]; along += at[k] * way[k]; }
        along /= long2;
        if (along < 0 || along > 1.02f) continue;
        for (u32 k = 0; k < 3; ++k) { const float d = at[k] - way[k] * along; off += d * d; }
        const float near = k_wide + (float)AC3_CLAMP(mem_r16s(e + 0x4A), 10, 200);
        if (off > near * near) continue;
        damage_queue_add(owner, what, KILLS, 0);
        hit_sparks_recorded(e + 8, 1);
    }
    if (s_tls.ground && !(s_tls.burns & 3u)) {
        GUEST_FRAME(f, 0x20);
        const u32 hit = FRAME_AT(f, 0x10);
        for (u32 k = 0; k < 3; ++k) mem_w32(hit + 4 * k, (u32)(s32)(s_tls.to[k] * 4096.0f));
        hit_sparks_recorded(hit, 1);
    }
}

void tls_tick(void)
{
    if (s_tls.waits) --s_tls.waits;
    if (!s_tls.burns) return;
    if (!tls_aboard() || (mem_r32(slot(0)) & 0x4000u) == 0 || mem_r16s(slot(0) + 78) <= 0) { s_tls.burns = 0; return; }
    --s_tls.burns;
    aim();
    burn();
}

/* In effects_draw's work: the eye at scratch + 8, the view set. A beam has two
 * skins, a wide red one and a white one inside, each bright along its middle and
 * nothing at its edges; it faces the eye all along, in pieces that grow with the
 * distance. */
void tls_draw(void)
{
    if (!s_tls.burns) return;
    ViewProj p;
    view_proj(&p);
    p.t[0] = p.t[1] = p.t[2] = 0;
    float from[3], way[3];
    const float length = s_tls.length;
    if (length < 1.0f) return;
    float off = 0;                      /* from the cockpit, where the eye is in the aircraft, it comes up from below the picture */
    for (u32 k = 0; k < 3; ++k) { const float d = (float)(mem_r32s(slot(0) + 8 + 4 * k) - mem_r32s(G_SCRATCH + 8 + 4 * k)) / 4096.0f; off += d * d; }
    const bool inside = off < 40.0f * 40.0f;
    /* (where the aircraft is in this picture: at 60 between two ticks; no ray here, it needs the scratchpad) */
    if (inside) muzzle(18.0f, 9.0f, from, way); else muzzle(nose(), 2.5f, from, way);
    for (u32 k = 0; k < 3; ++k) from[k] -= (float)mem_r32s(G_SCRATCH + 8 + 4 * k) / 4096.0f;
    const u32 beat = mem_r32(mem_r32(G_WORLD) + 12), age = BURNS - s_tls.burns;
    const float grown = AC3_MIN(1.0f, (float)(age + 1) / 6.0f) * AC3_MIN(1.0f, (float)s_tls.burns / 8.0f), waver = beat & 1u ? 1.0f : 0.9f;
    static const struct { float half; u8 r, g, b; } k_skin[2] = { { 7.5f, 200, 24, 36 }, { 2.6f, 255, 180, 170 } };
    typedef struct { Corner c[3]; float z; bool ok; } Ring;
    for (u32 s = 0; s < 2; ++s) {
        Ring was = { .ok = false };
        const float half = k_skin[s].half * grown * waver * (inside ? 0.7f : 1.0f);
        const u32 rgb = k_skin[s].r | (u32)k_skin[s].g << 8 | (u32)k_skin[s].b << 16;
        const u32 run = gr_pos();
        dr_state(0xE1000220u);
        float nearest = 1e9f;
        bool some = false;
        for (float d = 0; ; d = d < 8.0f ? d + 4.0f : d * 1.6f) {
            const bool last = d >= length;
            if (last) d = length;
            float at[3], side[3], big = 0;
            for (u32 k = 0; k < 3; ++k) at[k] = from[k] + way[k] * d;
            side[0] = way[1] * at[2] - way[2] * at[1]; side[1] = way[2] * at[0] - way[0] * at[2]; side[2] = way[0] * at[1] - way[1] * at[0];
            for (u32 k = 0; k < 3; ++k) big += side[k] * side[k];
            big = sqrtf(big);
            Ring now = { .ok = big > 0.01f };
            for (s32 n = -1; n <= 1 && now.ok; ++n) {
                float view[3];
                ViewPoint c;
                const float w = half * (float)n / AC3_MAX(big, 0.01f);
                const float scale = d > 6000.0f ? 1.0f : (float)NEAR;       /* (the projection has a farthest distance too) */
                view_at(&p, (at[0] + side[0] * w) * scale, (at[1] + side[1] * w) * scale, (at[2] + side[2] * w) * scale, view);
                now.ok = view_screen(&p, view, &c);
                if (!now.ok) break;
                now.c[n + 1] = (Corner){ dr_pt((u32)(c.x >> 4), (u32)(c.y >> 4)), (u16)c.z, (u8)((c.x & 15) | (c.y & 15) << 4), d > 6000.0f ? 0 : NEAR_BITS };
                now.z = view[2] / scale;
            }
            if (now.ok && was.ok) {
                for (u32 n = 0; n < 2; ++n) {
                    GsPoly *const q = dr_poly(0x3A000000u | (n ? rgb : 0));
                    dr_rgb4(q, n ? 0 : rgb, n ? rgb : 0, n ? 0 : rgb);
                    dr_at4(q, NOTE_FRACTIONS | NOTE_DEPTHS, was.c[n], was.c[n + 1], now.c[n], now.c[n + 1]);
                }
                nearest = AC3_MIN(nearest, AC3_MIN(was.z, now.z));
                some = true;
            }
            was = now;
            if (last) break;
        }
        if (!some) { gr_drop(run); continue; }
        const u32 entry = AC3_MIN((u32)AC3_MAX(nearest, 1.0f) >> 3, 4094u);
        mem_w32(G_SCRATCH + 4, dr_link(mem_r32(G_SCRATCH) + 4 * (entry > 12 ? entry - 12 : 0), run, mem_r32(G_SCRATCH + 4)));
    }
    /* the lens, and where it burns the ground */
    if (!inside) {
        world_sprite(&p, from, 30.0f * grown * waver, beat * 90u & 4095u, 0x3040FFu, PUFF_FIRE, 32, 32, 32);
        world_sprite(&p, from, 11.0f * grown, 0, dr_grey(200), PUFF_GREY, 32, 32, 32);
    }
    if (s_tls.ground) {
        float at[3];
        for (u32 k = 0; k < 3; ++k) at[k] = from[k] + way[k] * (length - 8.0f);
        world_sprite(&p, at, 60.0f * grown * waver, beat * 130u & 4095u, 0x3050FFu, PUFF_FIRE, 32, 32, 32);
        world_sprite(&p, at, 22.0f * grown, 0, dr_grey(220), PUFF_GREY, 32, 32, 32);
    }
}
