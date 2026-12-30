# What may come

A list to pick from, the most useful first in each part. What there is stands in
[ENHANCEMENTS.md](ENHANCEMENTS.md), audit and repair status in [AUDIT_2517e5f.md](AUDIT_2517e5f.md), how it all works
in [ENGINE.md](ENGINE.md). Size: small, middle, large. Rewritten on 26 December 2026; the
plan it replaced, for getting rid of the PlayStation's machinery, is done and in the
history of this file.

The [renderer roadmap](RENDERER_ROADMAP.md) tracks the default S through Z path
and [work on AA through AJ](RENDERER_ROADMAP.md#proposed-stages-aa-through-aj).
See the [current handoff](HANDOFF.md#next-flight-tests) for the next tests.

## Before 1.0

| | What | Why | Size |
|---|---|---|---|
| 1 | **A PS2.** One flight over a city, one over the sea, one with clouds from within, with the debug build, and its AC3LOG.TXT | Nearly everything was tested in PCSX2, which knows neither the EE's caches nor the time the GS takes. ENGINE.md has an estimate, no measurement | small, and only the owner of one can |
| 2 | **The five routes from beginning to end** with ENEMIES: AGGRESSIVE and orders for the wingmen | The missions' clocks and events were compared in twelve missions, not played through | middle |
| 3 | A word to the player when a sector of the disc cannot be read, and a way out | Today it is asked for again for ever (AUDIT.md, 12) | small |
| 4 | The build with its warnings on, 193 unused functions and three old switches out | Nothing dangerous is among the warnings now; one day there will be (AUDIT.md, 9 and 11) | small |
| 5 | Room in the scratchpad for small data | At `63eb3bd` the 6,912-byte region has 352 bytes free in regular builds and 80 in scripted. Keep the linker guard | small |

## The picture

| | What | Why | Size |
|---|---|---|---|
| 1 | Depth in three pieces instead of two | The near piece is coarse at its far end, some hundred metres away: the last place where one surface can show through another | middle |
| 2 | A sky without bands | Faint steps are left in its gradients | small |
| 3 | Aircraft and ground units in detail for longer | They change to their simple shape where the PS1 had to | small |
| 4 | More kinds of units in the Mission Builder | Ten texture pages hold some 36 kinds. The wingmen's aircraft have pages in the EE's memory now (`UNIT_PAGE`), and so could the rest | small |
| 5 | A place within the pixel for what the CPU still works out in whole ones | Clipped lines and some effects; all of the world has it | middle |
| 6 | Ideas nobody has asked for yet: shadows of aircraft on the ground, the sun on water, lightning inside the clouds, trails at height | | middle each |

## Flying and fighting

| | What | Why | Size |
|---|---|---|---|
| 1 | Enemies who know the ground | They keep to the height their mission gives them; nobody can be chased through a valley | middle |
| 2 | Pilots with a manner of their own | The story's pilots and the named aces fight like everybody of their skill. [ACES.md](ACES.md) | middle |
| 3 | Time trial with a ghost, an arcade hour, medals | Planned in [MODES.md](MODES.md) | middle |
| 4 | More for two players | The story and Versus are there. To come: a handicap, a song, rounds; TLS and the missile camera for the second player. [MODES.md](MODES.md), "Two players" | small each |
| 5 | Field of view, inverted pitch, cutscenes and texts that can be hurried | | small |

## Mission Builder

| | What | Why | Size |
|---|---|---|---|
| 1 | Routes and areas for units | Without them nobody can be escorted to a place | middle |
| 2 | Tasks that need them: escort, reconnaissance | | middle |
| 3 | Flight figures of their own for Ace Combat 2's aircraft as enemies | They have the figures of the kind whose place they take | small |

## Larger plans, waiting for a decision

- [INTER_CORPORATE_WAR.md](INTER_CORPORATE_WAR.md): a war on a map, with money and weeks. Its
  next step is a fight of three sides on one map, to see whether that is fun at all.
- [ACES.md](ACES.md): duels with the aces, and their colours for the player.
- Maps and aircraft from the player's own discs of Ace Combat 04, 5 and Zero, by the way
  Ace Combat 2's come ([AIRCRAFT_IMPORT.md](AIRCRAFT_IMPORT.md)). Nothing of them would be in
  this repository or a release.

## Sound and menus

| | What | Size |
|---|---|---|
| 1 | Dolby Pro Logic II: enemies and missiles from behind (MODES.md) | middle |
| 2 | A better reverb than the SPU's settings of 1999 | small |
| 3 | A hangar to walk around the aircraft in | middle |

## Speed

By the estimate a city takes 25 of the 33 ms a tick has. [SPEED_IDEAS.md](SPEED_IDEAS.md)
has the long list with sources; the first three to try once a console has been measured:

1. packets built in the scratchpad and sent from there;
2. texture uploads on PATH3 beside VU1's drawing;
3. VIF1 double buffering: the next batch unpacks while VU1 is at work.

## Measured or tried, and not worth it

| What | Result |
|---|---|
| The GS's own edge antialiasing (AA1) | Outlines barely soften, and dark seams appear between triangles |
| Packs left uncompressed | Unpacking is 0.2 to 0.3% of the EE's time in a load |
| 2,048-byte sectors for the disc's image | Under 0.1%; loads wait for the drive |
| Films as MPEG-2 on the disc | Saves 5% of the EE during a film, when more than half of it is idle, for larger files |
| The remastered music as SPU ADPCM | Its path costs under 1% |
| Link-time optimisation | 1.3% faster, 14.5% more code |
| HD texture packs as a project of ours | PCSX2 replaces textures itself; the target here is a PS2's 4 MB |
