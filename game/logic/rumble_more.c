/*
 * logic/rumble_more.c - VIBRATION: EXTENDED, what the original's motors leave out.
 *
 * Ace Combat 3 shakes the controller for its own aircraft only: the gun, a
 * launch, damage, scraping along the ground, burning, the crash, and the
 * buffet when the wings lose their hold. EXTENDED adds what the pilot would
 * feel of the rest:
 *
 * - the afterburner catching: a kick that dies away in a second and a half;
 * - the air brakes: a rough buffet, stronger the faster he flies (Ace Combat 8
 *   gives throttle, brake and High-G turns to the pads' triggers:
 *   https://blog.playstation.com/2026/06/04/hands-on-report-ace-combat-8-wings-of-theve/;
 *   a DualShock 2 has its two motors);
 * - explosions near him, by size and distance;
 * - a stall: both motors in pulses, a warning the hands understand;
 * - a kill of his own: one short tick of the small motor.
 *
 * No document says what the PlayStation 2 games' motors do, so the strengths
 * are this port's own. It runs once a tick after the game's own queue
 * (rumble_update) and only ever makes a motor stronger.
 */
#include "logic/port.h"
#include "logic/settings.h"

#define K_CTL 0x800BD08Cu       /* -> the controls as flown; +14: thrust, -4096 (brakes) to 4096 */
enum { UNITS = 4096 * 3 / 2 };  /* of a position, to a metre */

/* kicks: a level that falls to nothing over its ticks */
static struct { u8 big, small, ticks, left; } s_kick[4];
static bool s_burner;
static u32 rough_noise(void)                    /* (not lib_rand: the game's own numbers have to stay as they are) */
{
    static u32 s = 0x2545F491u;
    s ^= s << 13; s ^= s >> 17; s ^= s << 5;
    return s >> 8;
}

void rumble_kick(u32 big, u32 small, u32 ticks)
{
    u32 at = 0;
    for (u32 k = 0; k < AC3_COUNT(s_kick); ++k) if (s_kick[k].left < s_kick[at].left) at = k;
    s_kick[at].big = (u8)big;
    s_kick[at].small = (u8)small;
    s_kick[at].ticks = s_kick[at].left = (u8)ticks;
}

/* something blew up at pos; at `reach` metres it is no longer felt */
void rumble_blast(u32 pos, s32 reach, u32 level)
{
    const u32 me = slot(0) + 8;
    float far = 0;
    for (u32 k = 0; k < 12; k += 4) {
        const float d = ((float)mem_r32s(pos + k) - (float)mem_r32s(me + k)) / UNITS;
        far += d * d;
    }
    far = sqrtf(far);
    if (far >= reach) return;
    const u32 v = (u32)((float)level * (1 - far / reach));
    if (v >= 40) rumble_kick(v, v > 150 ? 255 : 0, 8 + v / 16);
}

void rumble_reset(void)
{
    memset(s_kick, 0, sizeof s_kick);
    s_burner = false;
}

/* out: big, small (0..255) */
void rumble_more(u32 out)
{
    if (!g_settings_menu || g_setting[SET_RUMBLE] < RUMBLE_EXTENDED) return;      /* (not in the host's comparisons) */
    u32 big = 0, small = 0;
    for (u32 k = 0; k < AC3_COUNT(s_kick); ++k) {
        if (!s_kick[k].left) continue;
        const u32 left = s_kick[k].left--;
        big = AC3_MAX(big, s_kick[k].big * left / s_kick[k].ticks);
        small = AC3_MAX(small, s_kick[k].small * left / s_kick[k].ticks);
    }
    const u32 world = mem_r32(G_WORLD), player = mem_r32(G_PLAYER), ctl = mem_r32(K_CTL);
    if (world && player && ctl && mem_r32(world + 4) == 4 && !(mem_r32(player) & 0x7000u)) {        /* (in flight, and flying) */
        const s32 thrust = mem_r16s(ctl + 14), kmh = mem_r32s(player + 72) * 5 / 732;       /* (146.4 to a km/h) */
        const bool burner = thrust > 3500;
        if (burner && !s_burner) rumble_kick(150, 0, 45);
        s_burner = burner;
        if (thrust < -1024 && kmh > 250) {
            const u32 rough = (u32)AC3_MIN(110, 30 + kmh / 12) * (u32)-thrust / 4096;
            big = AC3_MAX(big, rough + (rough_noise() & 31u));
        }
        if (mem_r16s(player + 76) < 1024) {
            const bool on = mem_r32(mem_r32(G_SCENE) + 40) & 4u;
            big = AC3_MAX(big, on ? 220u : 0u);
            small = AC3_MAX(small, on ? 255u : 0u);
        }
    } else {
        s_burner = false;
    }
    if (mem_r8(out) < big) mem_w8(out, AC3_MIN(big, 255u));
    if (mem_r8(out + 1) < small) mem_w8(out + 1, AC3_MIN(small, 255u));
}
