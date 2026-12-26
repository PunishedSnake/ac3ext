# Mission Builder

An in-game editor for new missions: build a map from the game's own tiles, on
an open sea or on one of the game's maps; place enemy and friendly units with a
behaviour, position and height; choose an objective from ready templates; fly
it; save it to a USB drive or the memory card.

**There today** (25 December 2026): all of that. The editor with its own screen
and six tabs, tiles in groups by what they are, brushes whose shores and slopes fit
by themselves, pieces to turn and mirror, 71 kinds of units, five waves, six tasks,
any hour and weather of the game over any land, random maps of thirteen kinds,
saving, opening, flying. **Not there yet**: routes, areas, an escort to a place (at
the end). Not yet run on a console.

## Principles

- **In the game, with a DualShock 2**: every button of it has its place, and none
  needs pressure (one press is one step, so the same input always does the same).
- **A screen of its own** in the air: an editor needs lists, pictures and columns that
  the pause menu's box has no room for (`logic/editor_kit.c`, drawn over the world by
  `runtime/src/gs/gs_canvas.c`). On the ground its page is one of the Data Swallow
  menus. No new art in imitation of the HUD or the logo; what it shows of the game,
  tiles, aircraft, places, are pictures drawn from the player's own files.
- **Built on the game's own mission machinery**: a custom mission becomes
  the same records and script the game's missions are made of, run by the
  same code (units, AI, script interpreter, map patches). The editor writes
  data; it does not add a second game engine.
- **From scratch or from a template**: a new mission starts from a tile set
  and an empty sea, or from a copy of a game mission's map (and optionally
  its units).
- **Nothing the game saves changes**: no scores, ranks or unlocks from
  custom missions or Free Flight.

## What the game gives us (research)

From the C code (`game/logic/mission_init.c`, `mission.c`, `mission_flow.c`,
`ai.c`, `ai_states.c`, `step2.c`) and the mission dump. Confidence:
**known** (read in the code and seen in the dump), **likely** (consistent
with both, not yet confirmed across missions), **open**.

### The mission pack

Each mission loads a pack (`unpack_mission`): a directory of 11 ULZ blocks
(textures, sound bank, map, models, the mission file, ...) relocated in
place. The map descriptor (world + 580, copied from the exit block) holds
the grid (+4), the model table (+8), the fog and view numbers (+12, +14),
the sun angles and colours (+0x3C..+0x54). **known**

### The map

- A 256 x 256 grid of tile numbers (16-bit, `& 511`): each a model from the
  map's own set of up to 511 tile models, whose textures and palettes the
  pack loads into VRAM. Outside the map the border tiles repeat. **known**
- Collision, the radar map, the far land and the far tiles all read the same
  grid and models, so a changed grid is flown, drawn and collided alike.
  **known**
- **Missions already patch the map**: `terrain_patches_all` applies up to 32
  patch lists from the mission (8 bytes each: a flag, x, z, tile model:
  `tile_set`). The builder's map changes use the same path. **known**
- A tile set is a pack's set of tile models with its textures and palettes.
  In the packs' own form tiles of two cannot be on one map; in the one the
  builder tool makes of them (TILES.BIN, docs/MAP_FORMAT.md) they can. The sets
  and who flies over them are in that file: 51.

### Units

- 64 slots: 0-1 the player (88 bytes each), 2-31 aircraft (92), 32-63
  ground units (148). So a mission has at most **30 aircraft** (wingmen
  included) and **32 ground units** at a time. **known**
- The mission file (`K_MSN_FILE`) starts with a type (3: one of three
  variants at random), the offset of the unit tables, of the behaviour
  table, of the scripts. The unit tables' contents (`units_parse`): counts
  (areas, links, aircraft, ground units), then word offsets of 13 tables.
  **known**
- **Aircraft definition**, 44 bytes (`aircraft_records`,
  `air_units_setup`): side (0 allied, 1 enemy, 2 neutral: the 0x40/0x80/0x100
  flags), a level byte (copied to the slot; **likely** skill or rank), the
  model (in the pack's model set), the flight-performance record, position
  (x, y, z, 20.12; y down, so altitude is negative), angles, a marker flag
  byte (target / friendly marks), the unit type, and four more table indexes
  (patrol area, formation, ... **likely**), two words of group links
  (**likely**: formation leader and members). **known** except where marked
- **Unit type**, 16 bytes: hit points first, the radio voice of a named
  wingman (byte 3, 255 none), kill counting and marker flags. **known** for
  HP and the voice, **likely** for the rest
- **Flight performance**, 40 bytes (`limits`): speeds, turn and climb rates
  (the AI states read e.g. the turn rate at +30). **likely**
- **AI definition**, 32 bytes, copied to the 184-byte AI block: the mode
  (byte 0), a slot it relates to (byte 1: whom it escorts or follows), a
  goal point (x, z), ranges. **known** for the layout, **likely** for the
  ranges
- **Ground unit definition**, 36 bytes: type, a weapon or behaviour record,
  a route (48-byte records), an area. At mission start a ground unit's
  heights are made relative to the terrain under it. **known** layout,
  **likely** meanings

### AI

- **Modes** (AI definition byte 0, `ai_goals`; byte 1 is the unit it
  refers to): default (0, 1, 3: patrol around the goal point and engage;
  **likely**), **attack unit** (2: pairs with that unit to fight it, else a
  ground target, else keeps near it; byte 1 = 0 is the player: Mission 1's
  enemies), **escort unit** (4: keeps an escort position on it and takes
  ground targets; Mission 1's wingmen escort the player and each other),
  follow a path (5), replay a recorded track (6), special (7), wait for the
  end (8), chase (9, 10). **known** for 2 and 4 (`ai_goal_escort`);
  **likely** for the others
- **Reactions** the game adds by itself, whatever the mode: evade a missile
  aimed at it, turn back at the ceiling or the floor, return when out of its
  area, respond when attacked. **known**
- **Manoeuvres** (AI states, `ai_states`): level flight, fly to, track,
  turn toward, approach, climb to, formation, scripted, attack turn, loop,
  half loop, break, roll away, roll drop, split, circle, level band, turn
  back, and the crash, park, taxi and take-off states. The mode picks them;
  a mission author picks the mode. **known**

### The script

The mission script (`msn_vm_exec`, about 60 commands) runs at the mission's
phases (intro, start, restart, end, ...) and on unit events (`scripts_parse`:
per-unit triggers). Commands, by kind (**known**):

- end the mission (success, failure, with a result code), set the mission's
  result bytes;
- conditions: score, a counter, kills, a unit's HP, flags, a random draw,
  timers (`msn_if_*`: run a block if true);
- units: show and activate, remove, set HP, set target / friendly marks,
  set their flags, set behaviour and route, move to a point (or the player);
- radio calls, sounds, messages, music (37h, 38h), a timer.

So the objective templates below are scripts of these commands.

### The research tool and the run over every mission

Test and debug builds log each mission's records at its start
(`mission_records_dump`, `msn:` lines): every aircraft's definition decoded,
its type, performance and AI bytes, every ground unit, area and link, and
hashes of the map grid and the tile models. The hidden setting
`research_mission=N+1` (test and debug builds only) makes any mission load
mission N, so the harness's scripted start of Mission 1 reaches every
mission without a save (`--set research_mission=...`, stop at field 6000).
`tools/research/msn_catalogue.py DIR [--fields]` groups the runs by map and
prints each record field's values. The logs and the catalogue are the
game's data: they stay on the user's machine.

Run over all 60 mission numbers (December 2026):

- every mission number 0-59 has records and loads (0 and 59 share a map
  and carry no units: test or demo slots);
- **42 distinct map layouts** (after each mission's own patches), with 88 to
  495 tile models each; several missions share a map (one of them is used by
  five missions); one map is a single tile everywhere (missions 42 and 58);
- the busiest missions reach **29 aircraft** and **32 ground units**: the
  slot limits are real limits;
- every AI mode the code knows appears; 1 (default) and 2 (attack unit) are
  the commonest, then 3, 4 (escort unit) and 5 (path).

What the values settle (confidence raised to **known** where marked):

- unit type: bytes 0-1 the hit points (u16; 140 the commonest, 10,000 for a
  few allies the game protects) **known**; byte 3 the radio voice (255 none,
  1-7 the named wingmen) **known**; bytes 5-10 flags (the bits
  `air_activate` reads); bytes 12-15 two s16 values, -1 for none
  (**likely** score and a range);
- flight performance: byte 0 a class, u16 speeds at 4, 8 and 12, the turn
  rate at 30 (8-27, as `st_climb_to` reads it) **known** for the turn rate,
  **likely** for the speeds;
- AI definition: byte 0 the mode, byte 1 the unit it refers to, byte 2 a
  second unit (mostly 255), a u16 range at 4, the goal point as three
  32-bit words from 8, two ranges at 24 and 28 **likely**;
- ground definition (36 bytes): byte 0 the side, byte 1 the model, the
  position as three words from 4, type and route indexes at 32-35
  **likely**.

Tile sets (**known**, from the same run): a tile model is a header (word 0
the counts; words 1-4 pointers to the vertices, itself, the GPU packets and
the end), the vertices (s16) and the GPU packets. The game writes each
packet's texture page, CLUT, UVs and colours per mission (where the
textures landed in VRAM, and a time-of-day tint), so the same tile looks
different in memory from mission to mission; its geometry does not. The
dump logs one geometry hash per model ("tile geo" lines: the counts and
the vertices) and the catalogue groups missions whose models mostly agree:

- **36 tile sets** behind the 42 maps; a set is used by up to six missions
  (the Mission 7 set by five, all with identical geometry);
- seven sets carry two or three maps: the same tiles laid out differently
  (for example the Mission 10 set, on missions 10, 25 and 40);
- missions on a shared set swap a few models of their own (0 to 31, often
  a handful: damaged or added buildings); two missions on the Mission 15
  map replace 64, a larger variant of the same place;
- the single-tile map of missions 42 and 58 comes with two different model
  packs.

For the Mission Builder this means a "tileset" choice is one of the 36
sets (its first mission's pack provides the models), and a mission's own
variant models come with its pack when a map is picked.

## The editor

### Where it is

**MISSION BUILDER** in the Mission Simulator, a button beside the menu's four
circles (`ports/o2_a/builder_page.c`), with a page like Free Flight's:

- **MAP**: THE OPEN SEA, A MAP OF THE GAME as it is, or a saved one (on USB, the
  cards; which is said);
- **PLACE**: whose sky, light, distance and first tiles the map has;
- **AIRCRAFT**, **START**.

### In the air over it

The editor (`logic/map_editor.c`, `editor_screen.c`) is the flight, standing still,
seen by a camera of its own. The game's renderer draws the land from the grid that is
being changed, so what is seen is what will be flown over, near and far. What is in
hand lies on the map and blinks with what was there. In the corner is the whole map.

| | On the map: LAND | On the map: UNITS |
| --- | --- | --- |
| Left stick | over the land | the same |
| Right stick | around; steeper, flatter | |
| L2, R2 | farther, nearer | |
| D-pad | one square | up, down: altitude; left, right: side |
| O | put down; held: paint | put down; pick up the one here |
| Square | take what is under the frame | its settings |
| X | undo, stroke by stroke (8,192 squares) | take it away; drop what is in hand |
| L1, R1 | turn the piece by a quarter | heading |
| L3 | mirror it | target (TGT) or not |
| R3 | from straight above, and back | |
| SELECT | the size: 1 to 16 | order: patrol, attack, escort, hold |
| Triangle | the tabs | |
| START | the FILE tab | |

In the tabs: L1, R1 the next tab; L2, R2 the next group; D-pad or left stick to
choose, O to take, X back to the map, SELECT for all the buttons.

- **LAND.** On the left the groups, on the right pictures of what is in them, thirty at
  a time. GROUND BRUSHES are kinds of ground (sea, forest, a city, hills of a height):
  the borders to what is about them, shores, slopes, quays, come by themselves.
  STRUCTURES are pieces of the place's own map that stand alone: a base, a dome, an
  airfield. Then the tiles one by one: SEA, SHALLOWS, COAST, PLAINS, FOREST, HILLS,
  MOUNTAINS, RIVERS, DESERT, SNOW AND ICE, CITY, HIGH-RISES, INDUSTRY, HARBOUR,
  AIRFIELD, ROADS AND BRIDGES, FACILITIES, UNDERGROUND. ADD A PLACE brings another of
  the 51 in, by its name and hour; Square shows the tiles of one place alone.
- **UNITS.** FIGHTERS, ATTACKERS, LARGE AIRCRAFT, HELICOPTERS, AIR DEFENCE, SHIPS,
  BUILDINGS, and what is ON THIS MAP. Each has a side, an order, a strength (of a pilot:
  how good he is), an altitude, a heading, a wave, and is a target or not.
- **TASK.** What has to be done, its time, where the player begins.
- **SKY.** Thirteen times of day, five kinds of weather, clouds or none.
- **RANDOM MAP.** Below.
- **FILE.** TEST FLIGHT, SAVE, SAVE AS A NEW MAP, whether borders fit by themselves,
  ALL BUTTONS, LEAVE.

TEST FLIGHT begins at the player's place (or here, as long as there is none). When the
task is done or failed one is back in the editor, also by EDITOR in the pause menu; who
falls begins again. FLY THIS MAP on the page flies it as its maker left it: done, one is
back in the menu; failed, it begins again.

Words: English, Japanese, Italian (`logic/editor_words.c`; its letters are drawn by
`tools/editor_letters.py`, docs/FONTS.md).

### Which tile goes beside which

Nobody writes that down by hand. The game's maps were laid by a rule that they still
show: the corners of the tiles are of a kind (sea, plain, city, a terrace of so many
metres), and twelve tiles take one kind into another, by which corners are which.
`tools/ac3lib/tile_guide.py` reads the kinds off each map when TILES.BIN is made
(docs/MAP_FORMAT.md, "The guide"); `logic/land.c` lays by them:

- a **brush** sets corners to a kind and chooses the tiles round them anew;
- a **piece** put down gets a border: where the land about it is of another kind, the
  tiles between are chosen by the rule, or, where the place has no tile for that (a
  mountain at the sea, a desert's shore, two places), **made**: both grounds cut along
  a wavy line, the higher side sloping down to the lower, light along the water.

A made tile is written down as what it was made from (`MadeTile`, four numbers), so
a map with 1,200 of them is still a small file, and there is no picture in it.

### RANDOM MAP

Thirteen kinds of land: ISLANDS, GREEN ISLANDS, OCEAN BASES, COASTLINE, COAST CITY,
METROPOLIS, NIGHT HARBOUR, ICE COAST, TABLE MOUNTAINS, MOUNTAINS, RIVERLAND, DESERT,
DESERT COAST. Each is a place, a shape (islands, one island, coast, bay, lakes, no sea)
and how much there is of land, height, cities, structures; all of that can be changed.
The NUMBER is the seed, from the clock at first: the same number with the same settings
makes the same map on every console.

1. The land's shape and height: layers of value noise, bent by the shape chosen.
2. Every corner of the map gets its kind from that; every tile follows by the rule.
3. Cities grow from the best flat places by the water. Inside one every corner is of
   one kind, so the rule says nothing there. The game's own map does: which tile was
   seen beside which, to the right and below (`city_learn`). Each square takes one that
   goes with what lies about it, not one that is within four squares already; high-rises
   gather in some parts, and a motorway goes on where it has begun. (Until 26 December
   2026 a square of 4 x 4 or 8 x 8 tiles was repeated over the whole city.)
4. Structures go where the ground under them is of the kind they stood on: each of the
   place's once, in any order, before one comes again, turned and far from the first.
   None is there more than three times.

A city's tile in hand with a brush of more than one square lays a city as well, from that
tile on. One square, or a piece taken from the map, is put down as it is.

Three places have no rule to read (Waiapolo's mountains, Chopinburg's rivers, the
Sandbury desert): their maps are cut into some 220 pieces that go where the rim is as
high as what is there. No corner of a random map is left that does not meet its
neighbour's (`tools/tests/land_bench.c` counts them, on the player's own TILES.BIN).

### Units

`logic/own_mission.c`. The base mission's file is replaced in memory before the game
reads it (`units_parse`), by one with 30 places for aircraft and 32 for what is on the
ground, all asleep. A unit put down fills its place from UNITS.BIN: the records of
its type as one of the game's missions flies it, its model beside the map's tiles, its
texture in the pages the ground of the pack no longer uses. The game's own code flies,
aims and shoots; nothing of it was written anew. What the builder changes in the records:

| | |
| --- | --- |
| order | the AI's mode: 1 patrol, 2 attack (an enemy: the player; an ally: the nearest enemy), 4 escort the nearest of his side; HOLD keeps him where he is, and he does not shoot from the ground |
| strength, in the air | the pilot's level 0 to 3, his reach, his aim, the wait between his missiles, as the game's four usual kinds have them; hit points x 1/2, 1, 3/2, 2 |
| strength, on the ground | hit points x 1/2, 1, 2, 4; the pause between shots x 3/2, 1, 3/4, 1/2 |
| height | a pilot's floor and ceiling: above the map's highest ground |
| guns and missile sites | cover the whole sky (in the story, the sector their place left them) |
| ships | the story's never fire. Here the patrol boat and the carrier have the AA gun's arms, destroyer, cruiser and frigate the missile site's |

A wave comes when no enemy of the one before is left. Room for models: 39 textures of
128 x 128 at a time.

### Tasks

| | Done | Failed |
| --- | --- | --- |
| FREE FLIGHT | | |
| DESTROY ALL ENEMIES | every wave down | the time is up, if there is one |
| DESTROY THE TARGETS | every enemy marked TGT down | the same |
| DEFEND THE TARGETS | the time is up, or no enemy left | an ally marked TGT is lost |
| SURVIVE | the time is up | the player falls |
| REACH THE PLACE | within so many km of it | the time is up |

The HUD says how many are left, how far, and the time.

### Time of day and weather

`logic/own_sky.c`. An hour is the sky record of a mission that has it: the colours of the
dome and the haze, the sun, the light on aircraft. How far one sees stays the place's.
A random map takes the light of its own place, whatever the builder was opened over.
The ground has its light painted in, so its palettes are tinted by how that light
differs from the place's own; lamps and windows stay lit at night. Weather is the
game's own: rain, snow, mist, clouds; rain and mist also take the sun and grey the sky.
Mist also ends the view early (`own_sky_fog`, the game's `view_fog`), the same distance
with VIEW DISTANCE EXTENDED; the editor sees through it. The sky, the player's place
and the HUD line are the map's from a flight's first picture (`builder_begins`, at the
end of `mission_init`): it is seen for a second before its clock runs.

## The file

**MAPnnn.AC3M** (`logic/map_file.c`, docs/MAP_FORMAT.md): the tile sets by their
ids, the place, the grid packed; 164 bytes for an empty sea, 17 KB for a map like
the game's. The units,
the task, the sky and the tiles made for it are in it too.

It is saved as photos are (`runtime/include/own_files.h`): beside the game's files
when the game runs from a USB drive, else in `mass:/AC3EXT/` on a USB drive, and
without one in the game's save folder on a memory card. SAVE writes the file it
came from; SAVE AS A NEW MAP takes the next free number (40 to a place). A map left
without saving stays in memory until the console is switched off or another is saved:
the page's list has it as NOT SAVED YET.

## At run time

1. The place's mission is loaded as the game does, and the map goes in where its
   ground was (`map_unpacked`, tile_sets.c). Its own changes to the map
   (`terrain_patches_all`) are left out: they name its own tiles.
2. The mission file is replaced as well (above): the game's scripts, story and radio of
   that mission are not there. Nothing is recorded in the game's save.

Performance: a map of city stamps draws many more ground objects than the
game's maps: the editor shows a load meter (objects in view at the cursor)
and warns past a budget measured on a console.

## Order of work

1. Done: the research above; **Free Flight** (docs/FREE_FLIGHT.md); the form tiles
   have for this (docs/MAP_FORMAT.md); **the map**: page, editor, files, test flight.
2. Done: groups, kinds, borders, turned tiles, **RANDOM MAP**; **units**, **waves**,
   **tasks**, the player's start; time of day and weather.
3. **Routes**: waypoints a unit follows (AI mode 5): convoys, patrols, a transport's
   path; with them the task ESCORT TO A PLACE.
4. **Areas** that a patrol keeps to; RECON over several places.
5. RANDOM for one part of a map; units at random.
6. A height for each square, if maps ask for it (docs/MAP_FORMAT.md).
