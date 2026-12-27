# Modes beside the story

What the owner asked for beside the story: what is there, and how the rest can be
done. Named aces and the Inter-Corporate War have their own pages (docs/ACES.md,
docs/INTER_CORPORATE_WAR.md), as has the Mission Builder.

| | State |
| --- | --- |
| New game plus, JAILBREAK | done (docs/PLATFORM.md) |
| Orders for the wingmen | done (docs/PLATFORM.md) |
| Mission preload | not needed: FAST LOADING (below) |
| Dolby Pro Logic II | the original has it (below) |
| Time trial | planned, small |
| Arcade | planned, on top of it |
| Two players: the campaign | done (below) |
| Two players: Versus | done (below) |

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

## Two players (split-screen)

Split-screen targets 30 pictures per second with one player above the other.
`split_begin` draws the lower view first, then prepares the upper view for
the normal flight draw. Both views use the same picture buffer. Each camera
needs its own visibility and draw work. The two views take the place of
single-player interpolation. Side-by-side layout is a proposal.

**How one gets there** (`duo.c`). The title's page of files has one more key in the place N, S
and J share: **2P**. Its page asks which mode, as the page of levels asks for one, with that
page's own parts:

- **NEW GAME**: the story from its beginning. The level is asked for next.
- **LOAD GAME**: one of the six files. A second pilot joins the story where it is. The
  file does not remember it: whoever loads it alone goes on alone.
- **VERSUS**: the Mission Simulator, on the page VERSUS (below).

**Nemo and Ahab.** The first player is Nemo and the second Ahab, wherever a name
stands: by the marks, on the hangar's page, in the results. In two-player story mode, `extra_units.c` adds Ahab when the unit
library is available and the mission has a spare slot. It skips mission 42
(Zero Gravity), Free Flight and custom maps outside the story mission path.
The wingmen page lists PLAYER 2 first with aircraft, colour and weapon choices.

- With a connected second pad, the game takes an eligible seat automatically
  during unpaused flight. For Ahab it waits for movement. **SELECT + START**
  hands control to the AI or allows takeover again. START alone requests pause.
- If the second pad is absent at the start, the AI can fly the second aircraft.
  The picture can still split. `split_begin` checks the flight phase, an
  eligible seat and `smooth_keep()`. A disconnect gives the seat back to the AI.
  Release the digital buttons after reconnecting before trying to take over.
  A manual handback survives the disconnect. HUD timers reset for the next flight.
- In story mode Ahab returns behind Nemo after a shootdown. Nemo's loss ends
  the mission. Player one makes the story choices.

A deployment error in Mission Builder or Versus shows **UNIT LOAD FAILED**
in English. It stops outcome evaluation. Reload after checking the unit and
aircraft libraries. Failed loads can be retried at the next load boundary.

`split_screen=1` also enables this path outside the 2P menu. If there is no
designated Ahab slot, `seat_slot` looks for an eligible wingman.

**The picture** (`split.c`). The passes that draw a flight run twice a tick, for
two cameras and half of the lines each.

- The game keeps two of everything it draws with, by the number of the picture
  it builds. The halves take turns with those, but both go into the same picture
  in video memory: `picture_buffer()` says which, no longer `G_SCENE + 4`.
- The lower half goes out where the picture between two ticks would, a field
  before the tick's own (`picture_between`). The upper half is the tick's own
  picture. Both are shown when the next lower half begins.
- What the lower half's passes change in the game's memory is put back
  (`smooth_keep`, `smooth_back`), as for 60 pictures a second.
- The HUD keeps its layout for a whole picture and is drawn at half its size
  about the picture's upper or lower line, so it lies in its half
  (`display_hud_hint`'s last argument). Exactly half, in 16:9 too, where its radar
  is an ellipse then: a texel is a pixel, and the letters stay whole. With the
  shape right they lost columns and could not be read (tried).

Cost in PCSX2, Mission 1 over the city, for a tick of two fields (33.4 ms): two
views 14 to 16 ms to build and 13 to 18 ms to send, one view at 60 pictures a
second 14 and 17 to 21. The second player's HUD and turns add 1 to 1.5 ms. These emulator measurements put two views at 30 close to one at 60.
The densest city section reached 35 to 37 ms a tick. Real console timing
still needs verification. Sent at once after each other, without waiting for the field,
they took 34 to 42 ms.

**The second player** (`seat.c`). The game was laid out for two (slots 0 and 1
are both made like a player's), but it has one of everything else that is his,
and calls slot 0 "the player" in some 85 places. A second struct and a pointer to
the one whose turn it is would have meant touching all of them. Instead his
things are *put where the first's are* when it is his turn (`seat_turn`), and slot
0 is his aircraft; the same code runs, and then everything goes back:

| Exchanged | Where it is |
| --- | --- |
| the stick, the controls as flown, the surfaces, the flight, the weapons, the approach | six blocks behind the pointers 800BD088 to 800BD0A0, 268 bytes |
| the pad as the layout maps it | the scene, +288 |
| his target, the seeker, the radar's range, the HUD's colours, the gunsight's ring | 800C6D68, 800BCEC8, 800BCF98, 800C79C8, 800BD070 |
| how far everything is from him | `G_RELATION`'s records, 40 bytes for each of 62 slots |
| High-G, the radar's zoom button | seven variables of the port |
| his aircraft and the first player's | the slots' two pointers, and the numbers in the two records and in the camera |

Some 3 KB each way. His turns: the pad (`seat_pad`), after the AI's step
(`seat_after_ai`: the AI thinks for his aircraft but does not move it), before the
first player's distances are worked out (`seat_relations`), his camera, his HUD.
With one player none of it runs: `flight_compare.py`, 25,200 pictures the same.

What he fires has his own slot's number (`seat_shooter`), so it counts as his and does not
hit himself.

`E_FLAGS` of an aircraft the AI has thought for holds how it wants to move
(0x600000). Only "missed" may stay when the player moves it (`seat_after_ai`), or its
speed is the AI's: until this was found, the second player's throttle did nothing.

**Still the first player's alone**: TLS, the missile camera, the voices and messages.

### Versus

`versus.c`, and its page in the Mission Simulator (`ports/o2_a/versus_page.c`), which 2P opens by
itself and which FREE FLIGHT has beside it whenever two play.

| | |
| --- | --- |
| ONE ON ONE | first to 1, 3, 5 or 10 kills, or whoever has more when the time is up |
| MOST KILLS | 28 enemies between the two, against the clock (3 to 15 minutes): who shot down more, or who has more points |
| PLACE | every open map of the game. Not Bug Hunt, Zero Gravity, the tunnels of Geofront or the net |
| Aircraft | The Free Flight selection, including unlocked ace variants. Ahab also needs a matching unit library entry. |

- A match is a **mission of one's own that nobody built** (`own_mission.c`): the map is the
  game's, the units are dealt as the flight begins (`versus_deal`). Another deal every
  time.
- **Where**: the block of 16 by 16 tiles near the mission's beginning that has most
  map under it, and for MOST KILLS most ground that is flat. Nine of the 28 stand on
  the ground where there are flat tiles, or float where there is open water. Eight aircraft are up
  at once; the next comes when one goes down.
- **Points** (off or on): an aircraft 100 to 300 by its kind, what stands or floats 40 to
  240 (`worth`). Being shot down costs 100.
- A human pilot respawns immediately with three seconds of protection.
  AI-controlled Ahab instead waits about three seconds before returning
  through `ahab_up` (`versus.c`).
- **Sides**: in a duel each is the other's enemy. Ahab is one by his record; in his turn
  the two exchange sides (`versus_sides`), so that his sight, radar and seeker treat Nemo
  as Nemo's treat him.
- Starting without a second pad gives the AI control of Ahab in both modes.

**Next**: a song and a handicap on the page; more than one round; two players on maps built
in the Mission Builder.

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
