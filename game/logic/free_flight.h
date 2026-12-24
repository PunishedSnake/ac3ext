/*
 * logic/free_flight.h - groundwork for Free Flight: any mission map, any
 * aircraft, any music track, just to fly and explore.
 *
 * What the game itself decides, and where Free Flight steps in:
 *
 *   mission   scene+38Ch (s16), 0..59: which mission's records (map, models,
 *             script) request_mission loads (mission_load.c)
 *   aircraft  scene+38Eh (s16), 1..36: the player's aircraft; the game's own
 *             "free selection" mode (scene+96Ch bit 10h, after the ending)
 *             already allows every one of them on any mission
 *   music     mission script command 37h picks one of the 41 entries of the
 *             music table (800B2334, 12-byte stream descriptors); the
 *             remastered soundtrack replaces the streams sector by sector
 *             (platform/ps2/music.c), so a forced track gets it too
 *
 * free_flight_start() records a choice; request_mission and the music
 * command consult it through the free_flight_* hooks below. Nothing is
 * active unless something calls free_flight_start(), so the game (and the
 * reference build) behave as the original. Still to come for the mode
 * itself (docs/FREE_FLIGHT.md): the menu entry, a script that keeps the
 * mission from ending (no objectives, no time limit, no failure), and a way
 * back to the menu.
 */
#ifndef AC3_LOGIC_FREE_FLIGHT_H
#define AC3_LOGIC_FREE_FLIGHT_H

#include "ac3/types.h"

#define FF_MISSIONS        60      /* mission numbers 0..59 (K_MISSION_KINDS entries) */
#define FF_AIRCRAFT_FIRST  1
#define FF_AIRCRAFT_LAST   36      /* the five selector groups: 1-9, 10-17, 18-25, 26-30, 31-36 */
#define FF_MUSIC_TRACKS    41      /* music table entries */
#define FF_MUSIC_MISSION   (-1)    /* keep the mission's own music */

typedef struct FreeFlight {
    u8  active;
    s16 mission;
    s16 aircraft;
    s16 music;                     /* music table index, or FF_MUSIC_MISSION */
} FreeFlight;

extern FreeFlight g_free_flight;

/* Catalogue: what can be chosen (read from the game's own tables). */
int  free_flight_mission_ok(int mission);   /* the mission has records to load */
int  free_flight_aircraft_ok(int aircraft);
int  free_flight_music_ok(int track);
/* the songs by name, from A to Z; past the last one there is no name */
typedef struct { const char *name; s16 track; } FlightSong;
FlightSong free_flight_song(u32 k);

/* Chooses a flight (values checked; 0 if refused) / ends Free Flight. */
int  free_flight_start(int mission, int aircraft, int music);
void free_flight_stop(void);

/* Hooks in the game's decisions (no-ops unless active). */
void free_flight_before_mission(void);      /* request_mission: mission and aircraft */
u32  free_flight_music(u32 track);          /* script command 37h: track to play */
void free_flight_alone(void);               /* the mission's units are set up: none of them is there */
void free_flight_tick(void);                /* the flight's own rules, in place of the mission's */

enum { MAKER_GENERAL, MAKER_UPEO, MAKER_NEUCOM, MAKER_OUROBOROS, MAKERS };
typedef struct AircraftName { const char *model, *name; u8 maker; } AircraftName;
extern const AircraftName k_aircraft[FF_AIRCRAFT_LAST + 1];
extern const char *const k_makers[MAKERS];

#endif
