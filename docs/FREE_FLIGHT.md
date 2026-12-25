# Free Flight and the two unused missions

## Free Flight

Any mission's map in any aircraft to any music track, with nothing to shoot
and no clock: just the world of Electrosphere to explore. It is the third
circle of the Mission Simulator's main menu, which the original leaves dark.

| Choice | Where the game decides | Hook |
|---|---|---|
| Map | scene `SC_MISSION` (38Ch), read by `request_mission` to pick the mission's records (map, models, script) | `free_flight_before_mission()` writes the chosen mission |
| Aircraft | scene `SC_AIRCRAFT` (38Eh), 1..36 | same hook; the game's own after-the-ending "free selection" already allows any aircraft on any mission |
| Music | mission script command 37h, an index into the 41-entry music table | `free_flight_music()` replaces the index (the remastered tracks follow) |

- **The page** is `ports/o2_a/free_flight_page.c`: MAP (place and mission
  title), AIRCRAFT (model, name, maker), MUSIC, START; Back leads to the menu.
  START leaves the menus the way a mission without a cutscene does
  (menu + 94h = 60000002h). The choices are remembered while the game runs.
  Places are `logic/mission_names.c`; titles are the game's own table.
- **A quiet mission** (`logic/free_flight.c`). The mission is loaded and begun
  as the game does it, so the map, the time of day and the start are its own.
  Then its scripts do nothing (`msn_vm_exec`; the first one of all still lets
  the flight begin), everyone but the player is taken away
  (`free_flight_alone`), and no frame of a mission's own rules runs
  (`mission_flow.c`): no targets, no time limit, no borders. A crash starts
  the flight again after three seconds. At the end of the coordinates (350 km
  out) the aircraft is held.
- **The way out** is the pause menu's LEAVE MISSION. It leads back to the
  simulator without results; nothing in the save data changes.

The catalogue checks (`free_flight_mission_ok`, `_aircraft_ok`, `_music_ok`)
read the game's own tables: a mission is offered if it has records, a track
if its music-table entry points at a stream descriptor.

The music is chosen by name: `tools/music/match_remaster.py` finds where each
track of the soundtrack is on the discs, and the music table says what is played
from there. 41 entries are 33 songs (`k_song`, free_flight.c). A name too long
for its button runs through it.

Left: a start point chosen on the map.

## The two unused missions

No path of the story leads to missions 0 and 19
([tcrf.net](https://tcrf.net/Ace_Combat_3:_Electrosphere)). They have a tab of
their own over the simulator's mission list (left and right change it,
`ports/o2_c/mission_tabs.c`), open to every pilot who has the simulator. Their
title pictures in the game are empty; the tab writes the titles the game's
loading screen has for them.

| | MISSION CODE (0) | GAME SHOW (19) |
|---|---|---|
| What it is | an earlier Expo City with one enemy fighter; the same records are the simulator's "none", 59 | Expo City at sunset, an F-16XA and a second fighter near, a third enemy and three allies waiting far off, eight ground units |
| What was wrong | the game hung while loading it: its block of colours is of an earlier make and ends where the others' list of fades begins, so the map behind it was read as a list of millions | |
| | it could not be won: Mission 1's rule (four marked aircraft down) with one marked aircraft in the air | the same |
| Now | the block is filled up with "no fades" (`unpack_mission`); every enemy aircraft that takes part is marked and all of them down is the end (`unused_mission_begin`). The script then goes on to a second part that has neither cutscene nor enemies: the mission ends there instead, as 19 does | the same rule; its own script ends it |

Both end with MISSION ACCOMPLISHED, the replay and the debriefing.

The titles of all 60 are the game's table at 800B0CA0h. 49, 54, 56, 57 and 58
are second halves of 48, 34, 42, 37 and 39 (table at 8010E638h).

## The simulator's hangar

It shows what the campaign's does: the aircraft's model, its measures and its
chart (`ports/o2_c/free_hangar.c`). The original has three lines of text there,
though its loader can put any of the five model packs in the place of another
one. The 36 entries are 22 aircraft: left and right go from one to the next, up
and down through the versions the pilot has (another owner's colours, or the
fits D, R and C of the game's people). Which one it is stands beside MODEL-ID,
and the circle between PREV and NEXT has the two arrows above and below.

Behind them come the aircraft of the player's Ace Combat 2, if the builder had that disc
(`logic/planes.c`, docs/AIRCRAFT_IMPORT.md): numbers 37 and up in every list. Free Flight
and the Mission Builder's page have them too, with their usual gun and weapon.
