/*
 * logic/free_flight.c - Free Flight choice and its hooks (see free_flight.h).
 */
#include "logic/port.h"
#include "logic/free_flight.h"

#define K_MISSION_RECORDS 0x800B0B08u   /* s16 per mission: its record list (0 = none) */
#define K_MUSIC_TABLE     0x800B2334u   /* -> 12-byte stream descriptors */
#define K_MUSIC_STREAMS   0x800B2124u   /* where the descriptors lie */
#define K_MUSIC_STREAMS_END K_MUSIC_TABLE   /* (the descriptors end where the table starts) */

FreeFlight g_free_flight = { 0, 0, 0, FF_MUSIC_MISSION };

int free_flight_mission_ok(int mission)
{
    return mission >= 0 && mission < FF_MISSIONS && mem_r16s(K_MISSION_RECORDS + 2u * (u32)mission) != 0;
}

int free_flight_aircraft_ok(int aircraft)
{
    return aircraft >= FF_AIRCRAFT_FIRST && aircraft <= FF_AIRCRAFT_LAST;
}

int free_flight_music_ok(int track)
{
    if (track == FF_MUSIC_MISSION) return 1;
    if (track < 0 || track >= FF_MUSIC_TRACKS) return 0;
    const u32 p = mem_r32(K_MUSIC_TABLE + 4u * (u32)track);
    return p >= K_MUSIC_STREAMS && p < K_MUSIC_STREAMS_END;
}

int free_flight_start(int mission, int aircraft, int music)
{
    if (!free_flight_mission_ok(mission) || !free_flight_aircraft_ok(aircraft) || !free_flight_music_ok(music))
        return 0;
    g_free_flight = (FreeFlight){ 1, (s16)mission, (s16)aircraft, (s16)music };
    return 1;
}

void free_flight_stop(void) { g_free_flight.active = 0; }

void free_flight_before_mission(void)
{
    if (!g_free_flight.active) return;
    const u32 sc = mem_r32(G_SCENE);
    mem_w16(sc + SC_MISSION, (u32)g_free_flight.mission);
    mem_w16(sc + SC_AIRCRAFT, (u32)g_free_flight.aircraft);
}

u32 free_flight_music(u32 track)
{
    if (!g_free_flight.active || g_free_flight.music == FF_MUSIC_MISSION || track == 255) return track;
    return (u32)g_free_flight.music;
}
