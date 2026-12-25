# Mission Builder (design, December 2026)

An in-game editor for new missions: pick a tile set and build the map from
scratch or from a seed, or start from one of the game's maps; place enemy and
friendly units with a behaviour, position and height; choose an objective from
ready templates; fly it; save it to a USB drive or the memory card.

Status: design and research. Nothing of the editor is written yet; the
research tool (the mission dump, below) is in the test and debug builds.

## Principles

- **In the game, with a DualShock 2**, digital buttons only (no pressure:
  one press is one step, so the same input always does the same thing).
- **Simple screens in the game's own look**: the Data Swallow menus' panels,
  font, colours and sounds (`ports/o2_a`, `o2_menu.c`), drawn with the
  game's own UI pieces. No new art in imitation of the HUD or the logo.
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
  Tiles from different packs cannot be mixed in one map (VRAM pages, palette
  bands per depth are the pack's). Which packs exist and which missions use
  each: **open** (a catalogue from the dump, all missions).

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

A tab of its own in the Mission Simulator, **MISSION BUILDER**, beside MISSION,
TITLE, FREE FLIGHT and OPTIONS (`ports/o2_a/engine_pages.c`), in the menu kit's
look (`menu_kit.c`). Its first screen:

- **NEW**: choose a tile set (by the game's map name, with a preview), then
  **SEA** (nothing but water, to put land on), **RANDOM** (a map drawn from a
  seed, below), **FROM MAP** (a game map as it is) or **FROM MISSION** (its map
  and its units).
- **OPEN**: the saved missions (on USB, the card; the device shown).
- **FLY**: a saved mission, straight into the briefing-less start.

### The map screen

A top-down view of the grid in the radar's style: tiles as shaded cells
(sea, plain, hills, mountains, city, runway, coloured by the tile model's
height and kind), a cursor, the units as their radar symbols, routes as
lines, areas as circles. A strip at the bottom names the tool and what is
under the cursor. A 3D view of the cursor's surroundings (the game's own
renderer, a slow orbit) on SELECT.

### Controls (DualShock 2, digital)

| Button | Map screen |
| --- | --- |
| Left stick / D-pad | move the cursor (held: faster) |
| L1 / R1 | previous / next tool: TILES, STAMPS, UNITS, ROUTES, AREAS, START, OBJECTIVE |
| L2 / R2 | zoom out / in (whole map, 64, 16 tiles across) |
| Confirm (the game's own menu button) | place, paint, select |
| Cancel (the game's own menu button) | back, undo the last placement |
| △ | the tool's list: which tile, stamp, unit, behaviour |
| □ | pick up what is under the cursor (tile, unit) to place more of it |
| Right stick | rotate a stamp or a unit's heading (left/right, 8 steps); a unit's altitude (up/down, in 500 ft steps) |
| SELECT | the 3D view |
| START | the builder menu: SAVE, SAVE AS, TEST FLIGHT, SETTINGS, QUIT |

The confirm and cancel buttons follow the game's own menus.

### Tools

- **TILES**: paint one tile from the set (the list shows each tile's kind
  and a top-down thumbnail).
- **STAMPS**: paint a piece of a game map: a canyon section, a city block,
  an airfield, a coastline, a mountain ridge, as they are in the set's own
  maps (whole tiles, so their edges match). This is what makes a canyon run
  or a megacity quick: lay stamps along a line, then touch up with TILES.
  Stamps are picked from the set's maps once (a list per set, made with the
  research tool and kept as coordinates, not as game data). A FILL option
  paints a rectangle with one tile or a repeating stamp.
- **UNITS**: place an aircraft or a ground unit at the cursor: type (from
  the models the tile set's pack carries), side, altitude, heading,
  behaviour preset, skill. □ on a unit to change or copy it.
- **ROUTES**: a chain of waypoints (with altitudes) a unit follows: patrols,
  convoys, an escorted transport's path.
- **AREAS**: circles that the objectives and behaviours refer to (a patrol
  area, a target zone, the mission area's edge).
- **START**: the player's start point, heading, altitude and speed.
- **OBJECTIVE**: the template and its settings (below).

### Behaviour presets

Named presets over the AI modes, so nobody edits AI bytes:

| Preset | Built from |
| --- | --- |
| PATROL (area) | default mode, home in the area |
| INTERCEPT | chase the player |
| ESCORT (unit) | escort mode, the unit as its lead |
| FOLLOW ROUTE | path mode on a route |
| FORMATION (lead) | formation with a leader's group links |
| CIRCLE (point) | circling at the point and altitude |
| ACE | default mode, the best flight performance and skill of the set's aircraft |
| Ground: STATIC, AA GUN, SAM, CONVOY (route) | ground unit types and routes |

Skill is one of three flight-performance records from the game's own
missions (an easy, a standard and an ace aircraft of that type).

### Objective templates

Scripts generated from settings, like the objectives in Ace Combat 3 and
Zero:

| Template | Settings | Succeeds | Fails |
| --- | --- | --- | --- |
| DESTROY ALL | time limit (optional) | every enemy down | time out |
| DESTROY TARGETS | the marked units, time limit | every target down | time out |
| DEFEND | the units or area to protect, duration | the time passes | a protected unit lost |
| ESCORT | the escorted unit, its route | it reaches the route's end | it is lost |
| SURVIVE | duration, waves (units appearing at times) | the time passes | the player is down |
| ACE DUEL | one ace (optionally with wingmen) | the ace down | |
| RECON | areas to fly through, time limit | every area visited | time out |
| FREE | (no end) | | |

All of them: the player down fails; the pause menu's quit leaves. Waves
(units held back and shown at a time or when the previous wave falls) work
with any template. Results show time, kills and hits; nothing is recorded in
the game's save.

### Which tile goes beside which

Nobody writes that down by hand, and none of it is shipped. When a tile set is
loaded, the game's own maps of it are read once, 65,536 tiles each: every pair
that lies side by side there may lie so in ours, with how often it does. Two
sets of 511 x 511 bits (to the right, below) are 65 KB. Where the maps never put
two tiles together, their edges are compared: same heights, same colours at the
corners, the same water line: then they fit too, as a second choice.

From that come:

- **the borders**: painting LAND, CITY, HILLS or WATER (kinds, not tiles) sets
  the kind; the tiles between two kinds, coasts, quays, slopes, are chosen by
  the table, and changing one square redoes its neighbours. TILES still paints
  one tile as it is, and marks edges that do not fit in red.
- **a warning, not a wall**: what does not fit can stay.

### RANDOM: a map from a seed

The seed is the console's clock at the moment, shown as eight letters
(XK4T-9QRM). The same letters with the same tile set give the same map on every
console: whole numbers only, one generator (xorshift32), one order of work.

1. *The land's shape*: three layers of value noise over 32 x 32 points, a
   threshold for the sea (a slider: ISLANDS, COAST, INLAND), an edge of sea or
   mountains all round.
2. *Kinds*: height and a second noise make plain, hills, mountains; the best
   flat places by the water become up to three cities, joined by roads.
3. *Structures* are stamps from the set's own maps, whole pieces whose edges
   fit: city blocks grow from their middle, tall ones first; one harbour, one or
   two airfields along the longest flat strip, bridges where a road meets water
   less than eight tiles wide.
4. *Tiles*: the table is asked for every square, those with the fewest choices
   first, and a square without any gives its neighbours back and tries again.
   After sixteen tries it takes the best of the second choices. In pieces of
   16 x 16, so that a slow console shows it growing.
5. The far land and the radar map are made from the grid as always.

RANDOM can be asked again for one part alone (a rectangle), and everything it
made can be painted over. What is saved is the seed and the changes.

### Test flight

TEST FLIGHT from the builder menu flies the mission at once; the pause
menu's quit returns to the map screen where the cursor was.

## The file

One file per mission, **AC3M**, little-endian, versioned:

| Part | Content |
| --- | --- |
| header | "AC3M", version, size, CRC-32, name (24 characters), author (16), the tile set, the base map or RANDOM's seed and sliders, created/changed dates |
| map | the grid changes against the base map, the sea or the seed's map: runs of (x, z, count, tile) |
| units | per unit: kind, type, side, position, heading, altitude, behaviour preset and its parameters (unit, route, area), skill, wave, target / protect marks |
| routes | waypoints (x, z, altitude) |
| areas | centre, radius |
| start | the player's start |
| objective | template, settings, music track, time of day / weather from the base map's choices |

Typical size: a few KB (a map built from scratch with many stamps: up to
~40 KB). Limit: 64 KB.

### Where it is saved

| Device | Folder | Notes |
| --- | --- | --- |
| USB | `mass:/AC3EXT/MISSIONS/`, files `MAPnnn.AC3M` | beside the photos, written the same way (`photo_store`, storage.c) |
| Memory card | `mc0:/BISLPS-02020RESUB/` (or `mc1:`), files `MBnn.AC3M` | inside the game's own PS2 save folder (`card_store.c`), as photos without a USB drive are, so the Browser shows them as part of the game's save and copies them with it |
| HDD | `pfs0:` on the game's partition | needs HDD write support: the game reads the HDD only through OPL's disc image today (new: ps2hdd/ps2fs, the partition chosen in SETTINGS) |

The OPEN list shows all of them. Saving asks where, with the last answer
chosen.

## At run time

1. Load the base mission's pack (the tile set's), as the game does.
2. Before `units_parse`, build a mission file in memory from the AC3M file
   (the same tables the game's mission files have) and point
   `K_MSN_FILE` at it; the map changes go in as patch lists
   (`terrain_patches_all`).
3. The game sets up units, AI, scripts and the map from them, and runs the
   mission with its own code.

Limits that come with that: aircraft types are those the base pack carries
(the research lists, per pack, which models and which missions; loading a
second pack's aircraft models is **open**); no voiced radio (custom missions
use the generic calls and on-screen messages); 30 aircraft and 32 ground
units at a time (waves reuse slots).

Performance: a map of city stamps draws many more ground objects than the
game's maps: the editor shows a load meter (objects in view at the cursor)
and warns past a budget measured on a console.

## Order of work

1. **Research**: the dump over every mission; the tile set catalogue (packs,
   their maps, tile kinds); the aircraft and ground types per pack; the
   field meanings marked likely and open above.
2. Done: **Free Flight finished** (docs/FREE_FLIGHT.md): the entry, a mission that
   never ends, the pause menu's quit as the way out. It is the builder's
   test flight without units.
3. **The loader**: a hand-written AC3M file (a few units, DESTROY ALL) flown
   from Free Flight's entry.
4. **The map screen**: the table of neighbours, kinds, tiles, stamps, fill,
   the 3D view; then **RANDOM**, which needs no more than these.
5. **Units, routes, areas, start**; behaviour presets.
6. **Objectives**; test flight.
7. **Saving**: memory card, USB; then the HDD.
8. Polish: the load meter, undo, copy and move selections.
