# Aircraft the game does not have

How an aircraft from elsewhere becomes one of Ace Combat 3's size, and where
such aircraft may come from. The tool is `tools/aircraft/make.py`. Tried in
flight on 25 December 2026 in PCSX2 (not on a console): an F-14B, a T-50, a
Tornado GR.4 and a YF-23, each in the place of a type the game has.

## What the game's own aircraft are

Counted in UNITS.BIN, which has each of them:

| | Near | Middle | Far |
| --- | --- | --- | --- |
| triangles (a quad is two) | 262 to 316, A/F-117X 170 | 128 to 202 | 24 to 96 |
| points | 133 to 156, A/F-117X 88 | 66 to 103 | 14 to 50 |

- The model's work area has room for 165 points; a face names its points in a
  byte each.
- One picture of 128 x 128 texels at 4 bits, 5 to 8 palettes of 16 colours.
- One unit is 0.2032 m; points are kept in whole, half and quarter units.
- Light is in the corners' colours, not worked out in flight. From above some
  35 to 115 of 128, from the side 65 to 130, from below 27 to 43.

A model of Ace Combat 04, 5 or Zero has some 1,600 triangles, landing gear and
pylons included, and 1,300 without. That is five times too many, not fifty.

## How the tool does it

1. **Read**: AC3D or OBJ. Parts named as gear, cockpit, stores and the like are
   left out (`--skip`, `--also-skip`); glass is kept as a dark colour.
2. **What is outside**: forty cameras round it; what none of them sees goes.
3. **One skin**: the rest is put into cells of 1/400 of its length, and a new
   closed surface is laid round them. Loose panels, holes and parts stuck
   through each other no longer matter. An intake counts as filled.
4. **Fold**: of one half only, the cheapest edge first (quadric error), until
   the whole is within 308 triangles and 156 points; then 196 and 100, then 56
   and 30. Wings and fins count three times, the canopy four times. The other
   half is its mirror image, so both sides always match.
5. **Photograph**: the rich model from above, from below and from the side, each
   into its strip of the 128 x 128, with hollows darkened, each strip with its
   own 16 colours. Every face takes the picture it looks at most.
6. **Pack**: as docs/MAP_FORMAT.md describes a flying unit in UNITS.BIN.

Seven seconds an aircraft. What it cannot do: tell which odd part is wanted (a
probe or a pylon that has another name shows up as a thorn: `--also-skip`),
markings that differ from left to right, and an artist's eye for a nose.

    python3 tools/aircraft/make.py f-14b.ac --name F-14B --preview f14.png \
        --units UNITS.BIN --type 4 --out NEW_UNITS.BIN

## Where they may come from

### Free models: the first choice for real aircraft

FlightGear, the free flight simulator, has most of what is missing. Its own
hangar, FGAddon, is under the GPL, version 2 or later. The copies looked at are
those of github.com/FGMEMBERS.

| Wanted | FlightGear's | Faces | Licence file there | Through the tool |
| --- | --- | --- | --- | --- |
| F-14 | F-14b | 30,457 | none; FGAddon's GPL 2+ | good, flown |
| Su-57 | T-50, its prototype | 43,351 | GPL 3 | good, flown |
| YF-23 | YF-23 | 8,215 | GPL | good, flown |
| Tornado GR.4 | Tornado | 31,047 | GPL | good after naming six parts, flown |
| Mirage 2000-5 | Mirage-2000 | 20,410 | GPL | good after naming four parts |
| MiG-21 | MiG-21bis | 9,620 | GPL 3; its forerunner had a Creative Commons one | nose needs a hand |
| F-4E | f4e | 2,186 | GPL | shape good, wings without their paint |
| F-15C, F-16C, F/A-18, F-22A, F-35B, A-10, MiG-29, Su-27, Su-37, Su-47, Typhoon, Viggen | each there | 4,400 to 117,000 | GPL in most; f15c, F-15, f16, f18, F-35B have no file | not tried |
| Su-30SM, Su-33 | made from Su-27 and the canards of Su-37 | | GPL | to be made |
| Rafale, Gripen, MiG-31, J35J, F-16XL, EA-6B, S-32 | not found there | | | |

Sketchfab has more, under CC BY, for whoever has an account: two Su-57 of 4,800
and 5,900 triangles, a Su-30 of 8,300. Its Su-57 with the most downloads is CC
BY-NC-SA. Look at the page of each: people also upload what they took from
games, and then the licence they chose is worth nothing.

**What the licences ask.** Neither is "royalty-free, do as you like":

- GPL: the reduced model is a changed version. It has to be passed on under the
  GPL, with its authors named, the licence with it and the source it was made
  from. As files of their own beside the program, in a folder of their own.
- CC BY: name the author, the source and that it was changed.
- NC: no. ND: no.

### The player's own disc: the only way for the series' own designs

FALKEN, Morgan, Nosferatu, Wyvern, Raven and Nightmare are Bandai Namco's
designs. A fan's model of one is still their design, whatever licence he put on
it. They, and models taken out of any of the games, do not come into this
repository or a release, reduced or not. The builder may make them from the
player's own disc on his own computer, as it does with everything else:

| Game | What is known | What is missing |
| --- | --- | --- |
| 2 (PS1) | **done**, see below | the American disc only so far; its other editions have other places |
| 04, 5, Zero (PS2) | a model is a tree of parts (64 bytes each: place, turn, kind, faces, children), its faces ready-made GS packets of 224 or 256 bytes with three or four corners. Kinds tell rudder, canard, gear, pylon and pilot apart. A public tool (ArthurRichard/acanalysis) shows it; it has no licence, so ours reads the format and takes none of its code | the way through the archive on the disc; hinges of folding parts (its sample, 1,601 triangles, came out at 308 with its fins lying down) |
| 6 (Xbox 360) | nothing looked for | |
| 7 (PC) | Unreal 4.18; the usual viewers export its aircraft | far richer models; its files are encrypted, so this stays with the player and his own tools, whose export the tool can read |

## Ace Combat 2

`tools/resub_build.py --ac2 DISC` (the window has a field for it), or, for a
folder built without, `tools/resub_image.py GAME_FOLDER --ac2 DISC`. The disc is
the American one, SLUS-00404. `tools/ac3lib/ac2.py` reads it; its first lines are
the format. Written on 25 December 2026 and flown in PCSX2, not on a console.

- Its models need no work: one of its units is a quarter of one of Ace Combat 3's
  (its B-52 comes out 57.7 m wide; the real one has 56.4), an aircraft has up to 158
  points, and a polygon has the same words but for the last of a quad. Each comes in
  three details, which take the places of Ace Combat 3's three.
- **45 aircraft**: the 24 of its hangar; the four red ones of Z.O.E. and the
  **ADF-01 FALKEN**; and what else flies in its missions: Mirage 2000, Viggen, a
  splinter X-29, Harrier II, Yak-141, F-2, A-7, F-15E, SR-71, XB-70, B-1, B-2, B-52,
  C-17, C-5, E-767. Not its helicopters, ships and buildings yet.
- They join UNITS.BIN behind the game's own, as types 128 and up, with a name and a
  group in the record's last 31 bytes: the Mission Builder's lists show them, and the
  HUD writes the name's first word beside the lock, put together from the letters of
  the game's own signs (hud_lock_layer.c; those have no J and no Z).
- **They fly as a type of Ace Combat 3's** (the third column in ac2.py): speed, turn,
  hit points, arms, mind, and the places of nozzles and wingtips. An A-10 flies like
  the F/A-32C, a Draken like the F-16XF. (The player's have their own: below.)
- Models have their mission's light in their corners, orange at dusk and next to nothing
  at night. All by day average a neutral 100, and the others are brought there (`_by_day`).
- A map keeps the type each of them flies as (`OwnUnit.like`): opened by somebody
  whose copy was built without that disc, the map has that aircraft of Ace Combat 3's
  in its place, so tasks and waves stay as they were made.

## Flying them

38 of the 45 are in the Mission Simulator's hangar behind the game's own, in Free Flight
and for the Mission Builder's own flights: all but the big ones. `tools/ac3lib/planes.py`
makes PLANES.BIN (2.9 MB) with everything an aircraft of the player's has in this game,
`logic/planes.c` puts it in the place of the one it is most like. That one's number is what
the rest of the game is told: its sounds, carriers, runways and records.

- **The model** is the same thing in both games: hull, ailerons and tail, air brakes,
  rudders. Ace Combat 2 turns rigid parts about hinges (halfwords 36 on of a hangar file,
  negated), Ace Combat 3 blends between ready poses, so the poses are made: 14 degrees of
  roll, 12 of pull, 42 of brake. The swing wings of F-14, Tornado and XFA-27 are spread
  and stay so. Those of the missions are one piece: tail, canards or fins are cut out by a
  box each (`_SHOWN`), and the light's normals are made.
- **Texture** and video memory place are the same too, (704, 256), four palettes.
- **The silhouette** of the damage display is the outline of the model from above.
- **The hangar's entry**: name plates in Anton (docs/FONTS.md), the squadron's or Z.O.E.'s
  name for a maker's mark, measures as published for the real aircraft, those of the XFA-27
  off its model, those of the ADF-01 as the Japanese pages about it have them.

### Their numbers

The five values of Ace Combat 3's chart are what the
[wiki](https://acecombat.wiki.gg/wiki/Ace_Combat_3:_Electrosphere/Aircraft) lists, and its
flight records (140 bytes, 800B2DA8h) follow them closely enough to go back from one to the
other. Hangar speed is the record's top speed over 146.28. Armour is exact:

| Armour | a bullet takes | a missile takes (of 100) |
| --- | --- | --- |
| to 3 | 3 | 29 |
| to 6 | 2 | 24 |
| to 10 | 2 | 19 |
| to 13 | 1 | 17 |
| 15 | 1 | 16 |

Mobility gives pitch, yaw and roll; stability response and damping; power thrust; attack how
near a lock has to be. So an imported aircraft needs five ratings, a top speed and a number
of missiles, and flies by them.

- **24 of them** have these in Ace Combat 2's official guide book
  ([wiki](https://acecombat.wiki.gg/wiki/Ace_Combat_2/Aircraft)): ratings of 20 to 100,
  missiles, km/h. Speed and missiles are taken as they are. The ratings go into Ace Combat
  3's 1 to 15 through the average of the eight aircraft both games have (F-16, F-15S, F-22,
  F/A-18, MiG-29, EF-2000, Su-35, F-117) and each scale's ends (`_scale`).
- **ADF-01, Mirage 2000, F-2A, F-15E** are not the player's in Ace Combat 2.
  [Ace Combat 5](https://acecombat.wiki.gg/wiki/List_of_aircraft_in_Ace_Combat_5) has ratings
  for them; nineteen aircraft are in both, and a line through those translates. The ADF-01
  is set higher than the line (it is Ace Combat 2's last opponent, and takes three missiles
  where others take two).
- **Viggen, Harrier II, Yak-141, A-7E, SR-71** have ratings nowhere: they are ours, after
  their nearest kin (Draken and Gripen, A-4 and A-6, MiG-29, RF-12A2).

| | P A S M D | km/h | missiles |
| --- | --- | --- | --- |
| A-10A | 1 6 15 6 10 | 1200 | 80 |
| SF-39 | 7 8 6 12 4 | 2200 | 64 |
| F-22 | 7 9 15 9 7 | 2200 | 88 |
| XFA-27 | 12 15 9 14 15 | 2600 | 88 |
| ADF-01 | 10 14 11 14 13 | 2600 | 88 |
| *X-49, to compare* | 15 13 4 15 15 | 5068 | 184 |

### The TLS

`logic/tls.c`. The ADF-01 of Ace Combat 2 has no laser (it is Ace Combat 5 that gave it
one); here it has. From the wiki: fourteen charges, as in Ace Combat 5 and Zero; what it
touches is destroyed at once; it charges while it fires. How long it burns and charges no
source has in numbers: five seconds, twelve from one to the next, are ours. It reaches 6 km
or to the ground. It has the plasma beam's place among the weapons, with a card and a name
of its own; with MODERN controls SELECT changes between it and missiles, with the others it
is chosen in the hangar and fires until its charges are gone, then missiles do. A replay
does not show the beam: the game's record has no place for it.

Its sound (`logic/tls_sound.c`) begins with the O.S.L.'s shot and goes on with one of our
own, made at the first take-off: two seconds of a growl, a ring and a crackle whose end
goes over into its beginning. The sound unit repeats it on a voice beside the game's 24,
so nothing is started again while the beam burns.

## Still to do

- Numbers of their own for the *enemies* among them (UNITS.BIN), by the same way.

- `make.py --units` still takes a type's place; it can give a type of its own and a
  name as ac2.py does.
- Swing wings that swing; the glow inside the nozzles (part 0 of a model, empty here).
- The player's own aircraft in the campaign: not wanted so far.
- A folder `aircraft/` with a licence and an author for each, if they are to
  ship with the builder. **Not decided**; none is in the repository.
