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
| 2 (PS1) | the same house, a PS1's budget, has the FALKEN | nobody has written its model format down: a disc is needed to look |
| 04, 5, Zero (PS2) | a model is a tree of parts (64 bytes each: place, turn, kind, faces, children), its faces ready-made GS packets of 224 or 256 bytes with three or four corners. Kinds tell rudder, canard, gear, pylon and pilot apart. A public tool (ArthurRichard/acanalysis) shows it; it has no licence, so ours reads the format and takes none of its code | the way through the archive on the disc; hinges of folding parts (its sample, 1,601 triangles, came out at 308 with its fins lying down) |
| 6 (Xbox 360) | nothing looked for | |
| 7 (PC) | Unreal 4.18; the usual viewers export its aircraft | far richer models; its files are encrypted, so this stays with the player and his own tools, whose export the tool can read |

## Still to do

- Types of their own beside the game's 48, with names, instead of taking one's
  place: the loader takes any record of UNITS.BIN already, the names and the
  nozzles' and wingtips' places are by type (`k_names`, the table at
  800B4144h).
- The player's aircraft: hangar model, cockpit, silhouette in the HUD, numbers.
- A folder `aircraft/` with a licence and an author for each, if they are to
  ship with the builder. **Not decided**; none is in the repository.
