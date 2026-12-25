/*
 * logic/own_sky.h - the time of day and the weather over a map of one's own
 * (own_sky.c): any mission's light and sky, with any of the game's weathers.
 */
#ifndef AC3_LOGIC_OWN_SKY_H
#define AC3_LOGIC_OWN_SKY_H

#include "ac3/types.h"

enum { SKY_TIMES = 14, SKY_WEATHERS = 6 };
typedef struct OwnSky { u8 time, weather; } OwnSky;     /* time 0: as the place has it; weather: SkyWeather, + SKY_CLOUDS */
enum SkyWeather { WEATHER_PLACE, WEATHER_CLEAR, WEATHER_RAIN, WEATHER_SNOW, WEATHER_MIST, WEATHER_KINDS };
enum { SKY_CLOUDS = 0x40, SKY_NO_CLOUDS = 0x80 };
extern OwnSky g_own_sky;

const char *sky_time_name(u32 time);
const char *sky_weather_name(u32 weather);
void own_sky_take(void);            /* the pack is there: what the place has by itself is kept */
bool own_sky_place(u32 record);     /* the place's light is that of a tile set's first mission from now on (a random map of another place) */
void own_sky_fog(bool clear);          /* how far one sees: every tick; clear: the editor's */
bool own_sky_set(void);             /* g_own_sky from now on; false: TILES.BIN cannot be read */
/* how light a place is by itself: 0 night, 1 dusk or dawn, 2 day */
u32  sky_light_of(const u8 *sky);

#endif
