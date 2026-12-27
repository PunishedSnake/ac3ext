/*
 * logic/free_flight.c - Free Flight choice and its hooks (see free_flight.h).
 */
#include "logic/port.h"
#include "logic/free_flight.h"
#include "logic/map_editor.h"
#include "logic/planes.h"
#include "logic/skins.h"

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
    return (aircraft >= FF_AIRCRAFT_FIRST && aircraft <= FF_AIRCRAFT_LAST) || plane(aircraft) || skin(aircraft);
}

int free_flight_music_ok(int track)
{
    if (track == FF_MUSIC_MISSION) return 1;
    if (track < 0 || track >= FF_MUSIC_TRACKS) return 0;
    const u32 p = mem_r32(K_MUSIC_TABLE + 4u * (u32)track);
    return p >= K_MUSIC_STREAMS && p < K_MUSIC_STREAMS_END;
}

/* The music table's songs by their names on the soundtrack: tools/music/
 * match_remaster.py found where each of its tracks is on the discs, and the
 * table says what is played from there. It has Mind Flow seven times and
 * Freefall three: 33 songs. */
static const FlightSong k_song[] = {
    { "ALERT", 2 }, { "AMORPHOUS", 33 }, { "ANALOGUE", 8 }, { "ARMORY", 17 },
    { "BLACK LOTUS", 30 }, { "CODE OF HONOR", 39 }, { "EYE OF THE STORM", 7 }, { "FLOE", 32 },
    { "FREEFALL", 22 }, { "FROZEN SOUL", 10 }, { "GORDIAN KNOT", 19 }, { "KERNEL", 27 },
    { "LINKAGE", 16 }, { "LIQUID AIR", 35 }, { "LITHIUM", 18 }, { "MILES ABOVE", 24 },
    { "MIND FLOW", 0 }, { "MONTAGE", 13 }, { "MORCEAUX", 23 }, { "PHYSICAL LAYER", 5 },
    { "QUARTZ", 36 }, { "REVELATION", 34 }, { "SHATTERED STONES", 31 }, { "SHORELINES", 29 },
    { "SUPERSTITION", 1 }, { "THE CREW", 12 }, { "THE EXECUTION", 40 }, { "THE MANEUVER", 20 },
    { "THE PROTOCOL", 38 }, { "TRANSPARENT BLUE", 9 }, { "TURBULENCE", 28 }, { "VOID", 3 },
    { "ZERO-SUM", 37 },
};
FlightSong free_flight_song(u32 k) { return k < AC3_COUNT(k_song) ? k_song[k] : (FlightSong){ NULL, FF_MUSIC_MISSION }; }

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
    mem_w16(sc + SC_AIRCRAFT, plane_board(g_free_flight.aircraft));
    plane_arm();
}

u32 free_flight_music(u32 track)
{
    if (!g_free_flight.active || g_free_flight.music == FF_MUSIC_MISSION || track == 255) return track;
    return (u32)g_free_flight.music;
}

/* ---- in the air ----
 * The mission is loaded and begun as the game does it, but it is a quiet one:
 * its scripts do not run (msn_vm_exec), nobody else is there, there is no
 * clock and no way to lose (mission_flow.c). A crash starts the flight again;
 * the pause menu's quit ends it. */

/* after the units were set up: the player alone */
void free_flight_alone(void)
{
    if (!g_free_flight.active) return;
    for (u32 k = 1; k < 64; ++k) {
        const u32 e = mem_r32(mem_r32(G_SLOTS) + 4 * k);
        if (e) mem_w32(e, mem_r32(e) & ~0x4000u);
    }
}

/* A tick of the flight, for mission_mode_update. World 1 to 256: a map is
 * 2 km wider than it looks before its tiles repeat, and the numbers that say
 * where things are end 350 km out. There the aircraft is held. */
void free_flight_tick(void)
{
    static u32 s_down;
    const u32 world = mem_r32(G_WORLD), player = slot(0);
    if (mem_r32(world + 12) == 1) {
        s_down = 0;
        music_play(free_flight_music(demo_stream((u32)mem_r16s(mem_r32(G_SCENE) + SC_MISSION))));
    }
    builder_tick();
    const u32 clock = mem_r32(G_MISSION);                   /* (how long he has been up) */
    mem_w32(clock + 12, mem_r32(clock + 12) + 1);
    mem_w8(clock + 28, 0);
    mem_w32(clock + 20, mem_r32(clock + 12));
    for (u32 k = 8; k <= 16; k += 8) {
        const s32 at = mem_r32s(player + k), limit = 1900000000;
        if (at > limit || at < -limit) mem_w32(player + k, (u32)(at > 0 ? limit : -limit));
    }
    if (!(player_mode() & 0x7000u)) s_down = 0;
    else if (++s_down == 90) mem_w32(world, mem_r32(world) | 0x40000000u);      /* (the pause menu's restart) */
}

/* by the game's number, as the hangar has them (its table at 8010EB3Ch); the
 * last six are other fits of earlier ones */
const AircraftName k_aircraft[FF_AIRCRAFT_LAST + 1] = {
    { "", "", 0 },
    { "F/A-18I", "HORNET ADV", MAKER_GENERAL }, { "F-16XF", "GYRFALCON", MAKER_GENERAL }, { "F-16XA", "SAKERFALCON", MAKER_GENERAL },
    { "F-15S/MT", "EAGLE PLUS", MAKER_GENERAL }, { "A/F-117X", "NAV HAWK", MAKER_GENERAL }, { "F-22C", "RAPTOR II", MAKER_GENERAL },
    { "F/A-32C", "ERNE", MAKER_GENERAL }, { "XFA-36A", "GAME", MAKER_GENERAL }, { "RF-12A2", "BLACKBIRD", MAKER_GENERAL },
    { "EF2000E", "TYPHOON II", MAKER_UPEO }, { "MIG-33", "FULCRUM SS", MAKER_UPEO }, { "F/A-18U", "HORNET ADV", MAKER_UPEO },
    { "F-16XFU", "GYRFALCON", MAKER_UPEO }, { "R-101U", "DELPHINUS-1", MAKER_UPEO }, { "R-201U", "ASTEROZOA", MAKER_UPEO },
    { "SU-37", "SUPER FLANKER", MAKER_UPEO }, { "SU-43", "BERKUT", MAKER_UPEO },
    { "R-101", "DELPHINUS-1", MAKER_NEUCOM }, { "R-201", "ASTEROZOA", MAKER_NEUCOM }, { "R-102", "DELPHINUS-2", MAKER_NEUCOM },
    { "R-211", "ORCINUS", MAKER_NEUCOM }, { "R-103", "DELPHINUS-3", MAKER_NEUCOM }, { "R-311", "REMORA", MAKER_NEUCOM },
    { "R-352", "SEPIA", MAKER_NEUCOM }, { "XR-900", "GEOPELIA", MAKER_NEUCOM },
    { "X-49", "NIGHT RAVEN", MAKER_OUROBOROS }, { "UI-4054", "AURORA", MAKER_OUROBOROS }, { "XFA-36A", "GAME", MAKER_OUROBOROS },
    { "SU-43", "BERKUT", MAKER_OUROBOROS }, { "R-103", "DELPHINUS-3", MAKER_OUROBOROS },
    { "F-15S/MT", "EAGLE PLUS D", MAKER_GENERAL }, { "F-22C", "RAPTOR II D", MAKER_GENERAL }, { "SU-37", "SUPER FLANKER R", MAKER_UPEO },
    { "R-102", "DELPHINUS-2 C", MAKER_NEUCOM }, { "R-103", "DELPHINUS-3 C", MAKER_NEUCOM }, { "R-311", "REMORA C", MAKER_NEUCOM },
};
const char *const k_makers[MAKERS] = { "GENERAL RESOURCE", "UPEO", "NEUCOM", "OUROBOROS" };
