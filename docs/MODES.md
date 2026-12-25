# Modes to come (plan, December 2026)

What the owner asked for beside the story, and how it can be done. Named aces
and the Inter-Corporate War have their own pages (docs/ACES.md,
docs/INTER_CORPORATE_WAR.md), as has the Mission Builder.

| | State |
| --- | --- |
| New game plus, JAILBREAK | done (docs/PLATFORM.md) |
| Orders for the wingmen | done (docs/PLATFORM.md) |
| Mission preload | not needed: FAST LOADING (below) |
| Dolby Pro Logic II | the original has it (below) |
| Time trial | planned, small |
| Arcade | planned, on top of it |
| Split-screen | planned, large |

## Time trial and arcade

**TIME TRIAL** in the Mission Simulator's mission page: a mission as it is,
against the clock.

- The clock starts when the player has the stick and stops when the mission
  is won. The game keeps a best time for each mission and level already
  (`K_BEST_TIME`): it becomes the one to beat.
- **A ghost**: the best flight so far, as an aircraft of light that nothing
  hits. Ten positions and attitudes a second, 12 bytes each, are 36 KB for five
  minutes; the picture between is `smooth.c`'s work. One a mission, on the USB
  drive or the card.
- Medals for three times a mission. They come from one table of ours, made from
  flown times, not guessed.
- Same aircraft for everybody, or any: two tables.

**ARCADE**: six missions in a row out of a list, no hangar between, three
aircraft, and a clock that runs down.

- 90 seconds at the start; an aircraft shot down gives 5, a target 10, an ace
  30, a mission won 45. At nought it is over, wherever one is.
- Score: the kill's points times a chain that grows with each kill within eight
  seconds of the last and falls to one when the player is hit.
- More enemies than the story has: a second set of units for each of the
  missions on the list, put into its free slots by a table like the aces'
  (docs/ACES.md), which is why it comes after them.
- A list of the ten best, with three letters.

Order: the clock and the times; the ghost; medals; arcade's chain and clock;
its enemies.

## Split-screen

30 pictures a second, two players, one above the other (the shape the HUD's
parts can live with; 16:9 side by side as a second choice).

**Why it can be fast enough.** At 60 the console already draws the world twice
in the time of one tick of the game: once at the tick, once half-way to the
next (`smooth.c`). Split-screen draws it twice as well, for two cameras. At 30
the second picture is the second player's. Each has half the pixels, which also
halves what EDGE SMOOTHING costs. What is new is the work that depends on the
camera and is done once a tick today: which tiles are near (`terrain_outline`),
the far land's rings, the sort of the effects.

**Two players in the game.** It was laid out for them: slots 0 and 1 are both
made like a player's (88 bytes, `mission_init.c`), and slot 1 is never flown.
What there is one of, and must be two:

| | Where |
| --- | --- |
| the pad's state and the layout | `input_map` (main_loop.c) |
| the flight model's inputs, High-G, autopilot | flight.c, player.c |
| the store, the special weapon, the reload | player_weapons.c, special_weapons.c |
| the seeker, the target, the lock | targeting.c, hud.c |
| the view, the missile camera, the listener of the sounds | camera.c, missile_cam.c, step2.c |
| the HUD, warnings, radar, gauges | exe_b/, gauges.c |
| "the player" in the AI, the hits and the scripts | slot 0 by name in some 85 places in 30 files |

The way: a struct of all that, one for each player, and a pointer to the one
whose turn it is; the same code runs twice. That can be done without changing
the picture of one player, and `flight_compare.py` proves it step by step.

- **Two in a mission, or the campaign**: the second is a wingman with a pilot.
  Enemies pick the nearer one; a script's "the player" is the first; both down
  is the end. Choices of the story are the first player's.
- **VERSUS**: first to so many kills (3, 5, 10, 20) or time (3, 5, 10 minutes,
  none); any map; any song (Free Flight's list and its preview); aircraft free
  or the same for both; special weapons on or off; a handicap in hit points;
  the AI's aircraft as a third side, or none. Free Flight is the mission it is
  built on.

Order: the struct, with one player; the second camera on the lower half, same
player; the second pad and slot 1 flying; the second HUD; versus; missions; the
campaign.

**Open**: the memory of the GS for two HUDs' textures is the same, but the
image cache has two views to hold; to be measured when the second camera
draws.

## Mission preload

The question was whether a mission could be loaded ahead into the PS2's RAM.
There is room (some 5 MB are free), and it turned out not to be worth it: a
mission's pack is 630 KB. It took 2.1 seconds because the port kept to the PS1
drive's 150 sectors a second. FAST LOADING (`game/platform/cd.c`) lets data come
as fast as the medium gives it: from power-on to Mission 1 all loads together
are 94 fields in place of 908 (PCSX2, the game folder on a fast drive). A USB
stick at the PS2's 1 MB a second needs well under a second for a pack. If a
console shows otherwise, the pack of the mission chosen can be read while the
briefing speaks: `disc.c` has a read-ahead thread for it.

## Dolby Pro Logic II

Asked for as an extra; it was found in the original. For every sound in the
world the game asks whether it is in front or behind (`sound_listener`). An
aircraft has two voices, one in phase and one with a side turned over, and
passing the listener it is faded from the first to the second
(`stereo_split`); a single sound is turned over whole (`sound_side`). Opposite
phase, louder on the side it is on, is what a Pro Logic decoder sends to the
rear left or right. The port hands the volumes' signs to the SPU2, whose
registers have one, so it is there on the console's stereo output, analogue or
optical, for a receiver in Pro Logic II (game mode). In mono or on a television
that adds both sides up, sounds from behind get quieter: that is the original's
too, and STEREO/MONO in its sound options is the answer to it.
