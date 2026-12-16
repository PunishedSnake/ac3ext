# Free Flight (planned)

Also the Mission Builder's test flight without units (docs/MISSION_BUILDER.md).

A mode for flying any mission's map in any aircraft to any music track, with
nothing to shoot and no clock: just the world of Electrosphere to explore.

## What is in place

`game/logic/free_flight.h` / `.c` hold the choice and hook it into the
game's own decisions; nothing is active until something calls
`free_flight_start()`, so the game and the reference build are unchanged.

| Choice | Where the game decides | Hook |
|---|---|---|
| Map | scene `SC_MISSION` (38Ch), read by `request_mission` to pick the mission's records (map, models, script) | `free_flight_before_mission()` writes the chosen mission |
| Aircraft | scene `SC_AIRCRAFT` (38Eh), 1..36 | same hook; the game's own after-the-ending "free selection" already allows any aircraft on any mission |
| Music | mission script command 37h, an index into the 41-entry music table | `free_flight_music()` replaces the index (the remastered tracks follow, since they replace the streams sector by sector) |

The catalogue checks (`free_flight_mission_ok`, `_aircraft_ok`, `_music_ok`)
read the game's own tables: a mission is offered if it has records, a track
if its music-table entry points at a stream descriptor. The scene offsets are
named in `game/logic/game_consts.h` (`SC_MISSION`, `SC_AIRCRAFT`) and used by
every file that reads them.

## Still to do

1. **Entry.** A FREE FLIGHT button on the Data Swallow OPTIONS screen (next to
   DISPLAY and EXTRAS, `ports/o2_a/engine_pages.c`) with three rows: map,
   aircraft, music; names from the game's mission list and aircraft labels
   (`o2_aircraft_label`), track names from the remastered album's map.
2. **A quiet mission.** The flight never ends by itself: no objectives, no
   time limit, no failure, no enemy spawns (a replacement script that starts
   the music and does nothing else; decided December 2026).
3. **Way out: the pause menu's quit**, the game's own (entry 4 of
   `pause_menu`, mission_flow.c), and nothing else. While Free Flight is on
   it returns to the Data Swallow menu without results or saving.
4. **Spawn point.** The player's start from the mission's own records, or a
   chosen point on the map.
5. **Records.** Make sure nothing in the save data changes (scores, unlocks).
