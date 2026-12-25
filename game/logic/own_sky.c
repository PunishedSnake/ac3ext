/*
 * logic/own_sky.c - see own_sky.h. A mission's sky is a record of 116 bytes:
 * the haze and the two colours of the dome, the angles and the colour of the
 * sun and of the light on everything, stars, clouds, the weather. TILES.BIN has
 * it with every tile set, so another mission's can take the place of this one's
 * while the picture stands. The ground of the place was painted for its own
 * light: its palettes are made darker, or redder, by how the two differ, but
 * for what shines by itself in the dark.
 */
#include "logic/map_editor.h"
#include "logic/own_sky.h"
#include "logic/port.h"
#include "logic/tile_sets.h"

enum { SKY = 116 };
OwnSky g_own_sky;
static u8 s_place[SKY];             /* the mission's own */
static bool s_have;

/* times of day by the missions that have them */
static const struct { const char *name; u8 mission; } k_time[SKY_TIMES] = {
    { "AS THE PLACE HAS IT", 0 }, { "DAWN", 48 }, { "MORNING", 34 }, { "DAY", 3 }, { "NOON", 15 }, { "AFTERNOON", 14 }, { "SUNSET", 13 }, { "DUSK", 21 },
    { "EVENING", 17 }, { "NIGHT", 7 }, { "DEEP NIGHT", 23 }, { "OVERCAST", 28 }, { "THUNDERSTORM", 5 }, { "POLAR DAY", 24 },
};
const char *sky_time_name(u32 time) { return k_time[time < SKY_TIMES ? time : 0].name; }
const char *sky_weather_name(u32 weather)
{
    static const char *const k_name[WEATHER_KINDS] = { "AS THE PLACE HAS IT", "CLEAR", "RAIN", "SNOW", "MIST" };
    return k_name[weather < WEATHER_KINDS ? weather : 0];
}

static u8 *here(void) { return g_map.on ? mem_ptr(mem_r32(mem_r32(G_WORLD) + 580), SKY) : NULL; }
static s32 half(const u8 *sky, u32 at) { return (s16)(sky[at] | sky[at + 1] << 8); }
static float light(const u8 *sky, u32 c) { return (float)half(sky, 0x40 + 2 * c) / 4096 + (float)half(sky, 0x46 + 2 * c) / 255; }

u32 sky_light_of(const u8 *sky)
{
    const float all = (light(sky, 0) + light(sky, 1) + light(sky, 2)) / 3;
    return all < 0.28f ? 0 : light(sky, 2) < 0.62f * light(sky, 0) || all < 0.42f ? 1 : 2;
}

void own_sky_take(void)
{
    const u8 *const at = here();
    s_have = at != NULL;
    if (at) memcpy(s_place, at, SKY);
}

/* another mission's sky over the pack that is here */
static bool sky_of(s32 record, u8 sky[SKY_BYTES])
{
    if (record < 0 || !map_sky((u32)record, sky)) return false;
    sky[0] = s_place[0]; sky[1] = s_place[1];
    memcpy(sky + 12, s_place + 12, 8);              /* (how far one sees: the place's) */
    sky[2] = (u8)((sky[2] & ~0x47u) | (s_place[2] & 0x47u));                        /* (what the dome is made of: the place's pack has that) */
    sky[3] = (u8)((sky[3] & ~6u) | (s_place[3] & 6u));
    sky[110] = s_place[110]; sky[111] = s_place[111];
    return true;
}
bool own_sky_place(u32 record)
{
    u8 sky[SKY_BYTES];
    if (!s_have || !sky_of((s32)record, sky)) return false;
    memcpy(s_place, sky, SKY);
    return true;
}
/* Where the distance begins to fade, and is gone (the game's own way to say
 * it): in the mist soon, but not for who works on the map. Every tick: only a
 * change does anything (the option VIEW DISTANCE, the editor opened). */
static u32 s_fog;
void own_sky_fog(bool clear)
{
    const u8 *const at = here();
    if (!at || !s_have) return;
    const bool mist = (g_own_sky.weather & 15u) == WEATHER_MIST;
    const u32 now = mist ? 2u + clear + 2u * VIEW_REACH : 1u;
    if (now == s_fog) return;
    s_fog = now;
    const u32 world = mem_r32(G_WORLD);
    s32 near = half(at, 12), far = half(at, 14);
    if (mist && !clear) near /= 4, far = far * 3 / 4 / VIEW_REACH;     /* (as near with VIEW DISTANCE EXTENDED: fog_range moves the end out) */
    view_fog(mem_r32(world + 40), near, far, 0, mem_r32(world + 648));
}

bool own_sky_set(void)
{
    u8 *const at = here();
    if (!at || !s_have) return false;
    u8 sky[SKY_BYTES];
    memcpy(sky, s_place, SKY);
    if (g_own_sky.time) {
        if (!sky_of(tile_set_of_mission(k_time[g_own_sky.time % SKY_TIMES].mission), sky)) return false;
    }
    static const u8 k_weather[WEATHER_KINDS] = { 0, 0, 2, 3, 5 };
    const u32 weather = g_own_sky.weather & 15u;
    if (weather && weather < WEATHER_KINDS) sky[111] = k_weather[weather];
    if (g_own_sky.weather & SKY_CLOUDS) sky[110] = 1;
    if (g_own_sky.weather & SKY_NO_CLOUDS) sky[110] = 0;
    if (weather == WEATHER_RAIN || weather == WEATHER_MIST)     /* no sun, and all of it greyer */
        for (u32 k = 0; k < 3; ++k) {
            sky[8 + k] = (u8)((sky[8 + k] + 2 * ((sky[8] * 5 + sky[9] * 8 + sky[10] * 3) >> 4)) / 3);
            /* the zenith, and the middle and the lower sky towards the sun and away from it (horizon_colours) */
            static const u8 k_colour[5] = { 28, 20, 24, 36, 40 };
            for (u32 c = 0; c < 5; ++c) sky[k_colour[c] + k] = (u8)((sky[k_colour[c] + k] + sky[8 + k] * 2) / 3);
            sky[112 + k] = 0;
            if (weather == WEATHER_MIST) sky[4 + k] = sky[8 + k];               /* (under the horizon: nothing to see but mist) */
        }
    if (weather == WEATHER_RAIN || weather == WEATHER_MIST) sky[108] = 0;
    memcpy(at, sky, SKY);
    s_fog = 0;
    own_sky_fog(builder_is_open());
    sky_light_setup();
    sun_directions(mem_r32(0x800BCF90u) + 0x5C8);
    for (u32 set = 0; set < g_map.nsets; ++set) {
        float tint[3];
        const u8 *const own = g_map.set[set].guide->sky;
        for (u32 k = 0; k < 3; ++k) {
            const float was = light(own, k), is = light(sky, k);
            tint[k] = was > 0.02f ? powf(is / was, 0.75f) : 1;
            tint[k] = AC3_CLAMP(tint[k], 0.3f, 1.7f);
            if (fabsf(tint[k] - 1) < 0.06f) tint[k] = 1;
        }
        map_tint(set, tint);
    }
    map_haze(sky + 8);
    return true;
}
