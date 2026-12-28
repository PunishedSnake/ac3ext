# Named aces

**One ace of our own in 47 missions of the story, and 15 guests** from the other
games, who come when a condition is met. Built (December 2026): `logic/aces.c` has
who, where, when and in which colours; `logic/paint.c` paints; the page O ACES in
RECORDS says it all to the player. The duels further below are still a plan. Seen in
PCSX2 only.

## The rules

- **EASY**: nobody. **NORMAL** and up: the mission's own ace. **HARD** and **VERY
  HARD**: once the own ace has been shot down (in any file), a mission that has a
  guest brings the guest instead.
- **He comes** the moment his condition is met, from ahead and to one side, 12,000 units
  away (nearly six tiles), an enemy like others. He is no TGT: no mission waits for
  him, and none ends with him.
- **His name** stands beside his mark in the HUD's small letters, and with ACE: in
  front of it as he comes; SHOT DOWN when he is.
- **He is tougher** than the others of his aircraft: hit points twice an ordinary
  aircraft's (a guest three times), between 100 and 200 before that.
- **Remembered** in AC3EXT.CFG (`aces=`, 64 bits, by the place in `k_ace`: **add new ones at
  the end**), for all files together. The kill marks the settings dirty. Returning to the menus
  or closing a pause page can commit them. A failed write leaves the change pending
  for the next commit. Keep the game running until storage is writable. See [the settings audit](AUDIT_2517e5f.md).
- **Room**: his aircraft is one more than the mission has (`logic/extra_units.c`), as
  the second player's is. Where there are no free slots he does not come.
- **Nobody** in Geofront Attack, Zero Gravity, Pursuit, Tunnel Vision and Sole Survivor, where
  there is no room for a stranger, nor in the second half of a mission that has two, in
  Free Flight and on maps of one's own.

He needs `UNITS.BIN` (the image builder makes it): the aircraft are its models.

### Conditions

| `When` | What the page says | Read from |
| --- | --- | --- |
| KILLS n m | SHOOT DOWN n ENEMIES WITHIN m SECONDS | the times of the last eight |
| TIME n | DESTROY A TARGET IN THE FIRST n SECONDS | the first TGT that goes down |
| CLEAN n | SHOOT DOWN n ENEMIES WITHOUT BEING HIT | the player's hit points |
| OTHERS n | DESTROY n ENEMIES THAT ARE NOT TARGETS | the slots' flags |
| GUN n | SHOOT DOWN n ENEMIES WITH THE GUN | the kinds of hit (`+84`) |
| SAVE n m | DESTROY n ENEMIES WITH m MISSILES AT MOST | launches |
| LOW n | FLY BELOW 500 FT FOR n SECONDS IN ALL | cumulative ticks with ground clearance below 773 world units |
| HIGH n | CLIMB ABOVE n,000 FT | absolute altitude at least n × 1,547 world units, independent of terrain |
| WINGS n | LET A WINGMAN SHOOT DOWN AN ENEMY | who shot |

### The page

RECORDS, button O. An aircraft that turns in his colours (`logic/plane_picture.c`: a small
picture drawn by the CPU, 64 texels at a time), his name, his aircraft, the game he is
from, the mission, the condition in a sentence, the level he needs, and whether he
has been shot down. Up and down one, left and right ten. English and Italian;
the Japanese page has the sentences in English.

RECORDS was closed in the Mission Simulator, because the original has no pilot's record
there. It opens now and shows the best of the account's files
(`logic/files_best.c`: each mission's line is that of the file with the best rating; of two
alike, the quicker one's).

## The paint

The disc's aircraft have 128 by 128 texels, and both wings share theirs: nothing can be
painted on one wing alone. (The first version, of 26 December, coloured the corners of
polygons instead. Patterns ended wherever a polygon did, and looked broken.)

`paint_model` (`logic/paint.c`) gives an aircraft of `UNITS.BIN` a texture of its own as it is
read, 256 by 256 with 16 colours a palette:

1. Six pictures are taken of it: from above, below, left, right, ahead and behind. They are
   laid out on the page as large as they fit, some 165 texels for the length.
2. Each polygon, of all three details, goes to the picture that sees it best.
3. A texel of a picture is a point on the aircraft. The layers of the paint are asked for the
   colour *there*, in space: a pattern goes on from the wing to the side by itself.
4. The disc's own texture says where the lines of the panels are. Its signs and patches are left
   out. Glass, engines and what glows in them are taken over.
5. A picture has a palette of 15: the paint's colours, up to five of the disc's own, and with
   what is left darker ones for the lines and halves for where two colours meet.

Before the guest insignia pass, painting took 150 to 190 ms in PCSX2 while the mission loaded.
The marks are also baked at load time. The new load time has yet to be measured. What two
surfaces share, one above the other as an X-49's decks or a left fin's inner side and
the right one's outer, is the same on both.

A paint is a line of layers, each over the ones before it (`k_ace`):

    [where ...] what COLOUR numbers; ...

| Where (any of them, together) | |
| --- | --- |
| `top` `under` `sides` `ends` | the pictures |
| `fin` `body` `port` `starboard` | parts, halves |
| `z10-30` `x50-200` `y0-40` | of its length from the nose, of its half span, of its height from below; hundredths |

| What | Numbers |
| --- | --- |
| `all` | |
| `clouds` size, how much, which | soft patches; sizes in hundredths of its length |
| `pixels` size, how much, which, how fine | the same in squares |
| `tiger` size, how much, which | the same drawn out across it |
| `splinter` size, from, to, which | straight edges; layers with the same size and last number share the plan: 0 to 28 is one colour, 28 to 48 the next |
| `stripe` size, how much, angle; `check` size | |
| `edge` from, to | behind the leading edge, thousandths of its length |
| `rim` from, to | inside the outline |
| `num` 013, along, height, texels high | on `top`: along, out; a 1 after them: it reads along the aircraft, on both sides, each from its own |
| `cuts` along, height, how many, how long, how far apart, how wide | strokes |

`selftest.py` reads all of the table for words `paint.c` does not know.

### His aircraft, for the player

**Whoever has been shot down once leaves his aircraft** (`logic/skins.c`), for all files, as the list of
those shot down is. It is one more version of the aircraft it is:

- **The hangar**, in the simulator and in the story: up and down, after the versions the disc has.
  The box's head shows the ace's name. In the story only while that aircraft is on the list.
- **FREE FLIGHT, the Mission Builder and VERSUS** (both players): behind all others, by his name.
- It needs `UNITS.BIN`, as the ace does. Wingmen do not fly them.

In the lists it has a number of its own, 160 and its ace's place in `k_ace`. Whoever asks for the player's
aircraft gets the game's (`plane_board`), as with those of Ace Combat 2.

It flies a little otherwise: the last five numbers of a line in `k_ace` are steps of power, attack,
stability, mobility and armour, and the hangar's chart shows them. One of ours gets one step, or two and
one back; a guest two to three. A step:

| | |
| --- | --- |
| power | main thrust 6 %, speeds 3 % |
| attack | a lock from 15 units further (of some 800), 9 missiles more |
| stability | response and damping 9 % |
| mobility | pitch, yaw and roll 6 % |
| armour | a missile takes 3 points less (of some 20) |

Flight paints the stock player pack at load time. The hull, stick, brake and
rudder parts contribute to a common projection. Glow, secondary poses, normals
and point streams stay in their original slots. The story and simulator selectors show the
stock grey mesh while browsing, even for an unlocked Ace. Confirming decodes
the resident mesh again, paints it before relocation and fades the Ace palette
in with the stock panels. Back from weapons restores the unpainted mesh.
Back from wingmen restores the confirmed livery.
Only UV, page and CLUT fields are rewritten. Invalid packs fall back to stock.
Player canopy regions are based on the disc sheets. Fin and nozzle classification
uses position and normals, so inspect moving surfaces and unusual airframes in flight.
Enemies and the Records viewer still project from units. Versus uses a unit slot for
Ahab even without a skin. His paint is applied in place to that slot's own model.

### Emblems

The stamp data in `game/logic/guest_marks.h` comes from the supplied EMBLEMS
artwork and the disc aircraft sheets. To regenerate from those local inputs run
`node tools/ace_marks.cjs EMBLEMS "planes EU+JAP" > game/logic/guest_marks.h`
with Node 18+ and ImageMagick 6. The game needs neither tool nor source directory.

The old [paired wing sheet at ccf821a](https://github.com/PunishedSnake/ac3ext/blob/ccf821a/docs/guest-marks.svg)
is historical. To revert the entire livery change, restore the painter, recipes,
generated header, converter and paint tests from that commit together.

#### Guest reference pass, 28 December 2026

Each Guest has an explicit entry in `k_guests`, including those without a
verified badge. Both enemy and player projections use the same positions
as percentages of the airframe. Side pictures start at the nose. Reverse the
right picture's horizontal axis for legible marks when viewed from outside.
The search stays within 4% of aircraft length and 1/8 of profile height or
5% of span from the target centre. Only the ink has to fit. Skip a badge
if even the 5-texel version would touch glass, metal, empty space or the
wrong surface. With overlapping inner and outer fins the shared side
projection cannot make them independent.

| Aircraft | Supplied artwork and placement | Evidence and compromises |
| --- | --- | --- |
| Cipher and Pixy | Official Galm above the fin number, Ustio triangles outboard on top | [Galm 1 painting guide](https://www.1999.co.jp/eng/image/10321577) and [Pixy SP331](https://www.moxing.net/bbs/forum.php?mod=viewthread&tid=48271). Compact national marks on both wings. Pixy's red panel is starboard only. |
| Grabacr 1 | Grabacr serpent on the fin | [S-32 BL](https://acecombat.wiki.gg/wiki/S-32). No Belkan national artwork in the archive. Keep exposed ventral panels. |
| ZOE | None | [Crimson, unmarked aircraft](https://acecombat.wiki.gg/wiki/Zone_of_Endless). The project icon is not evidence for a wing marking. |
| Archange and Wit | Sol on the fins, small pale Erusean stencils on the upper wings | [Su-30SM](https://acecombat.wiki.gg/wiki/Su-30SM_Flanker-H) and [Sol gallery](https://acecombat.wiki.gg/wiki/Sol_Squadron). Archange has orange panels and 09. Wit's station positions are inferred from the team, with the blue belly retained. |
| Yellow 13 | Yellow Squadron shield on the fin below its yellow cap | [Tomytec ACE06](https://www.1999.co.jp/eng/10340742). No later AC7 national insignia applied. |
| Mobius 1 | Ribbon on the fin above 118, ISAF triangle from the wallpaper on the port wing | [Kit guide](https://www.1999.co.jp/image/10410651) and [AC04 texture](https://www.encycstra.net/ac04.html). The port stencil uses a pale ink. |
| Ofnir 1 | Serpent on the fin | [Ofnir variants](https://acecombat.wiki.gg/wiki/Ofnir_Squadron). The supplied curled serpent is a compromise for the original long-tailed version. |
| Pasternak | Strigon shield, port upper wing only | [CFA-44 profile](https://acecombat.fandom.com/wiki/CFA-44_-Strigon_Leader-). AC3's XFA-36A has no suitable vertical fin. Use its GR mark location, an adaptation. |
| Hugin | None | [Raven](https://acecombat.wiki.gg/wiki/ADF-11F_Raven). Keep charcoal panels and light lines. Neither the orange national insignia nor the EASA wordmark was confirmed at a specific station. |
| Ares | Lux Lunae 22nd on the fin | [Unit](https://acecombat.wiki.gg/wiki/Lux_Lunae) and [Shadow 22 interpretation](https://www.moddb.com/games/ace-combat-7/addons/su-57-shadow-22-ares). Fin position inferred. Orange inset lines and 022 identify the aircraft. |
| Selene | No 22nd badge | Keep the white Moon 11 scheme and 011. No matching patch or confirmed placement in the supplied set. |
| Trigger | Claw artwork from `8w2egfjvkng21.png` on both fins | [Strider 1 kit](https://www.1999.co.jp/image/10966045). The personal wolf is separate. Increase the claw graphic's height during sampling to preserve gaps. |
| Blaze | Official Razgriz patch beneath red fin tips | [F-14A guide](https://www.1999.co.jp/image/10271032). Keep 016 on the nose and leave the wings clean. |

The full image guides and paint descriptions vary across releases. Positions
are approximations on AC3 geometry. The converter samples the supplied
pictures at 15, 9, 7 and 5 texels using at most three inks plus transparency.
The largest size is for the wide claw motif only. Normal fin marks start at
9, wing stencils at 5 or 7. A WING or FIN override suppresses the built-in
art in its own location, including when fully transparent. NOSE is independent.

#### Stock AC3 markings and the 47 local aces

Observed on the supplied EU/JAP WRL and BMP pairs under neutral lighting.
These are examples, not rules inferred solely from aircraft numbers.

| Family | Stock placement | Implication |
| --- | --- | --- |
| General Resource | F-15S/MT, F-16XF and F-22C have subdued fin logos. XFA-36A has one port upper-wing logo. | Reserve a port-only fallback for the appropriate finless model. |
| UPEO | Su-37, Su-43 and F/A-18U carry the symbol to port, lettering to starboard and lettering on the tail. R-103 uses a fin symbol. | The wordmark and symbol need separate masks. |
| Neucom | R-101, R-102, R-103 and R-211 have small coloured fin marks. R-201 uses one port panel. R-311 uses a pair on its aft swept surfaces. | Treat R-311 as a separate narrow surface case. |
| Ouroboros | R-103 and Su-43 use the fin, XFA-36A uses the port wing. The supplied F-22C (O) still shows a GR-style mark. | Choose by actual texture variant and affiliation. A black repaint alone is ambiguous. |

Local paint remains unchanged for review. Its number-range fallback
and largest symmetric square (23/17/11/7) fail to express those variations.
R-311 lacks space in that search. Determine affiliation per ace before
replacing the local fallback, and check the matching stock variant.

ARCHANGE, WIT and BLAZE keep their old save slots. Older SOL 1, SOL 2 and
RAZGRIZ 1 custom images work when the new name has no override.

Keep a copy of any existing `EMBLEMS.BIN` before rebuilding it, as the builder writes
a whole set. Supply a folder of PNG files with `--emblems FOLDER` or the Emblems field.
For a folder already built, use `resub_image.py --emblems`. Examples include

    PIXY WING.png    on both wings, above
    PIXY FIN.png     on the fins, both sides
    PIXY NOSE.png    on the nose, both sides

The first word or words are any callsign from the tables below, ours too. PNG with 8 bits a
channel, of any size; what is clear stays clear. In the game a picture is some 6 to
15 texels wide and has three colours, so simple ones do best.

The previous guest paint and callsigns remain available at [56383a1](https://github.com/PunishedSnake/ac3ext/tree/56383a1/game/logic).
The [original files](https://github.com/PunishedSnake/ac3ext/tree/backup/guest-paint-5b62ff8/game/logic)
include both `aces.c` and `paint.c`. Restoring just the former leaves the wing marks enabled.

## Ours

By the story's numbers. Every paint is after a real one; the shades are by the numbers of the
Federal Standard and the British Standard where they are known, as near as 15 bits come.

| No. | Mission | Callsign | Aircraft | Painted after | Comes when |
| --- | --- | --- | --- | --- | --- |
| 1 | Awakening | DIALTONE | R-101 | US Navy until the 1970s: light gull grey over white, coloured fin | 3 enemies within 90 s |
| 2 | Bravado | MOTHBALL | R-201 | Ghost Grey in the desert storage at Tucson, sealed with white spraylat | 15 s below 500 ft in all |
| 3 | Enter Dision | CRASHDIET | R-101 | test aircraft: white with international orange | a target in the first 120 s |
| 4 | Paper Tiger | LANTERN | R-211 | Swedish splinter ("Fields and Meadows") | 3 enemies that are no targets |
| 5 | Broken Truce | GREENHORN | F-16XF | as it leaves the works: primer, before any paint | 3 enemies without being hit |
| 6 | Ghosts of the Past | CANDLE | A/F-117X | the first F-117, 1981: three pastel shades | 20 s below 500 ft in all |
| 7 | No Clearance | NIGHTBUS | F/A-18I | Japanese F-2: two sea blues | 1 with the gun |
| 8 | Fragile Cargo | HAZMAT | R-201 | NATO Tiger Meet | 4 enemies with 6 missiles at most |
| 9 | Scylla and Charybdis | FERRYMAN | F-15S/MT | US Air Force F-15: Mod Eagle | 1 with the gun |
| 10 | Fates Intertwined | SNOWBLIND | R-102 | RAF Harriers in Norway: white distemper over grey and green | a target in the first 90 s |
| 11 | Reaching for Stars | PADLOCK | F/A-32C | US Air Force F-16: Hill Grey | 3 enemies that are no targets |
| 12 | One-Way Ticket | STOWAWAY | F-16XA | Israeli F-16 | 15 s below 500 ft in all |
| 13 | Bug Hunt | CHECKSUM | R-101 | Slovak MiG-29: digital | 10 s below 500 ft in all |
| 14 | Pawns in the Game | EN PASSANT | EF2000E | RAF interceptors in barley grey, a chequered fin | 3 enemies within 60 s |
| 15 | Damage Control | BYSTANDER | R-103 | US Air Force in Alaska: grey, with red to be found by | 4 enemies that are no targets |
| 16 | Broken Wings | BLACK ICE | Su-43 | the real Su-47: black, white nose and fin tips | 4 enemies without being hit |
| 17 | Sphyrna | PILOTFISH | R-311 | Royal Navy: dark sea grey over white | 15 s below 500 ft in all |
| 18 | A Canopy of Stars | CURFEW | Su-37 | German night fighters, 1943: light grey, mottled | 1 with the gun |
| 19 | Soldier of Fortune | OVERDRAFT | R-102 | Polish MiG-29: two greys | a target in the first 120 s |
| 20 | Megafloat | TIDEMARK | R-211 | Su-27: three blues | a target in the first 120 s |
| 21 | Target Acquisition | APERTURE | RF-12A2 | SR-71: black, red lines round what must not be trodden on | above 25000 ft |
| 22 | Partners | THIRDWHEEL | R-201 | US aggressors: Flogger | a wingman shoots one down |
| 23 | Tainted Peace | WITNESS | F/A-18U | NASA chase aircraft: white, a blue line | 3 enemies with 4 missiles at most |
| 24 | Stratosphere | THIN AIR | R-311 | RAF photo reconnaissance: one blue all over | 3 enemies within 60 s |
| 25 | Welcoming Committee | DOORBELL | R-101 | RAF Tornados in the Gulf, 1991: desert pink | 3 enemies within 60 s |
| 26 | Technology Transfer | PATENT | R-103 | Su-57: pixels | 15 s below 500 ft in all |
| 27 | Claustrophobia | CANARY | R-102 | RAF trainer yellow, black before the pilot | 3 enemies within 90 s |
| 28 | Dilemma | COINTOSS | R-211 | bare metal with the stripes of June 1944 | 1 with the gun |
| 29 | Betrayal | GALLOWS | R-311 | US Air Force, 1980s: European One | 4 enemies that are no targets |
| 30 | Heart of the Serpent | ANTIVENOM | F-22C | US aggressors: Snake | 4 enemies without being hit |
| 32 | Casualties of War | EPITAPH | Su-43 | Su-35 prototype 701: greys and white, torn | 4 enemies with 6 missiles at most |
| 33 | Geopelia | PIGEON | XR-900 | US Navy: tactical greys | 4 enemies within 60 s |
| 34 | The Orientation | BYPASS | R-201 | US Navy F-4, 1977: Keith Ferris's splinter | 20 s below 500 ft in all |
| 35 | Liquidation | FIRESALE | R-102 | US Air Force over Vietnam | a target in the first 120 s |
| 36 | Archnemesis | NOTARY | EF2000E | RAF: barley grey, red fin and spine | 3 enemies that are no targets |
| 37 | Memory Error | PARITY | Su-37 | Ukrainian Su-27: grey pixels | 4 enemies without being hit |
| 38 | Electrosphere | GHOSTBIT | UI-4054 | US Air Force: two ghost greys | above 20000 ft |
| 39 | Power for Life | METER | F-15S/MT | Japanese aggressor F-15: bold patches over grey | a target in the first 120 s |
| 40 | Guardian Angel | HALO | F-22C | the first F-15s, 1973: air superiority blue | a wingman shoots one down |
| 42 | The Prize | SALVAGE | F/A-32C | Iranian F-14: "Asia Minor" | 3 enemies without being hit |
| 43 | Utopian Dreams | SNOOZE | A/F-117X | the "Gray Dragon" F-117, 2004: two greys | 15 s below 500 ft in all |
| 44 | Reality Distortion | MIRAGE 2 | F/A-18I | French Mirage 2000: two blue greys | 3 enemies within 90 s |
| 45 | Counterrevolution | ENCORE | R-211 | Italian display team: blue, the flag under the wings | 4 enemies that are no targets |
| 47 | Self Awareness | TURING | XR-900 | RAF V-bombers: anti-flash white | 1 with the gun |
| 48 | Resistance | OHM | R-102 | target tugs: silver over black and yellow | a target in the first 120 s |
| 49 | Radio Silence | MUTE | R-101 | RAF trainers today: black all over | 4 enemies with 5 missiles at most |
| 50 | Revenge | INTEREST | F-22C | RAF until the 1990s: dark green and dark sea grey | 4 enemies within 90 s |

## The guests

| Callsign | Ace Combat | Mission | Aircraft | Colours | Where from | Comes when |
| --- | --- | --- | --- | --- | --- | --- |
| CIPHER | ZERO | Broken Truce | F-15S/MT | Two greys, blue outer wings, tail and fins, 032 | [F-15C](https://acecombat.wiki.gg/wiki/F-15C_-Cipher-), [Galm models](https://tomplus.exblog.jp/30286122/) | 5 enemies without being hit |
| GRABACR 1 | 5 | Scylla and Charybdis | Su-43 and 1 more | Black with bone and sand bands, muted yellow belly panels, 609 | [S-32](https://acecombat.wiki.gg/wiki/S-32), [Bernitz](https://acecombat.wiki.gg/wiki/Ashley_Bernitz), [Hasegawa kit](https://www.1999.co.jp/eng/10289613) | 2 with the gun |
| ZOE | 2 | Pawns in the Game | F-15S/MT | Red with deeper red below and on the nose | [F-15S](https://acecombat.wiki.gg/wiki/F-15S), [Z.O.E. family](https://acecombat.wiki.gg/wiki/ADF-01_ZOE) | a target in the first 90 s |
| PIXY | ZERO | Broken Wings | F-15S/MT | Two greys, red outer right wing above and below, 011 | [F-15C](https://acecombat.wiki.gg/wiki/F-15C_-Pixy-), [Galm models](https://tomplus.exblog.jp/30286122/) | 4 enemies within 60 s |
| ARCHANGE | 7 | Sphyrna | Su-37 | Dark grey, pale belly and nose, white and orange wing bands, orange fins with light caps, 09 | [Su-30SM](https://acecombat.wiki.gg/wiki/Su-30SM_Flanker-H), [Mihaly](https://acecombat.wiki.gg/wiki/Mihaly_A._Shilage), [flyby](https://acecombat.fandom.com/wiki/File:AC7_Mihaly_Su-30SM_Flyby.png) | 2 with the gun |
| YELLOW 13 | 04 | Megafloat | Su-37 and 1 more | Cool grey splinter, pale radome, yellow tips and tail, 013 | [Su-37](https://acecombat.wiki.gg/wiki/Su-37_Terminator), [Tomytec ACE06](https://www.hlj.com/1-144-scale-ace06-su-37-yellow-13-tmt27418) | 4 enemies within 90 s |
| MOBIUS 1 | 04 | Technology Transfer | F-22C | Pale grey patches, darker underside, 118 wing number | [Mobius 1](https://acecombat.wiki.gg/wiki/F-22A_-Mobius1-), [unit](https://acecombat.wiki.gg/wiki/Mobius_Squadron), owner's picture | 5 enemies without being hit |
| OFNIR 1 | 5 | Claustrophobia | Su-37 and 1 more | Hill Gray with a dark spine, medium grey wings and pale belly | [Su-35 BL](https://acecombat.wiki.gg/wiki/Su-35_Super_Flanker), [squadron](https://acecombat.wiki.gg/wiki/Ofnir_Squadron), [DCS interpretation](https://www.digitalcombatsimulator.com/en/files/3290082/) | 5 enemies with 5 missiles at most |
| PASTERNAK | 6 | Casualties of War | XFA-36A | Red and black patches, black nose, pale leading edges, 009 squadron marking | [Pasternak](https://acecombat.wiki.gg/wiki/Pasternak), [Strigon aircraft](https://acecombat.fandom.com/wiki/CFA-44_-Strigon_Leader-), owner's picture | 4 enemies that are no targets |
| HUGIN | 7 | Geopelia | UI-4054 | Warm black, charcoal panels, white lines | [Raven special](https://acecombat.wiki.gg/wiki/Hugin), [Kotobukiya](https://www.kotobukiya.co.jp/en/product/detail/p4934054006816/) | a target in the first 60 s |
| ARES | 8 | The Orientation | F-22C and 1 more | Black, inset orange border, red panel lines, 022 | [Su-57](https://acecombat.wiki.gg/wiki/PAK_FA), owner's picture | 5 enemies with 6 missiles at most |
| SELENE | 8 | Liquidation | X-49 | White, light grey outline, 011 | [X-40 Moon 11](https://acecombat.wiki.gg/wiki/X40), owner's picture | above 30000 ft |
| WIT | 7 | Memory Error | Su-37 and 1 more | Blue-black above, light blue below | [Su-30M2](https://acecombat.wiki.gg/wiki/Su-30M2_Flanker-F2), [Wit](https://acecombat.wiki.gg/wiki/Wit) | a target in the first 90 s |
| TRIGGER | 7 | Counterrevolution | F-22C | Three greys, white claw marks on the fins, 015 | [Trigger](https://acecombat.wiki.gg/wiki/Three_Strikes), [F-22A](https://acecombat.wiki.gg/wiki/F-22A_Raptor), [Strider 1 kit](https://www.1999.co.jp/image/10966045) | 5 enemies within 90 s |
| BLAZE | 5 | Revenge | F-15S/MT and 3 more | Black, red fin tips, 016 | [Squadron](https://acecombat.wiki.gg/wiki/Razgriz_Squadron), [Blaze tail code](https://acecombat.wiki.gg/wiki/CFA-44_-RAZGRIZ-) | 5 enemies without being hit |

The paint recipes adapt the references to the closest models on the AC3 disc.
The F-15S/MT stands in for both the Eagles and the Tomcat, the Su-37 for the
Flankers, the F-22C for the Raptor and Felon, and the forward-swept Su-43 for
the S-32. Pasternak uses the XFA-36A, Hugin the UI-4054 and Selene the X-49.

The 27 December 2026 pass uses the wiki for variants and numbers, with the
project's earlier picture notes, model kits and secondary references for layout.
The colours are estimates. Patch outlines, line widths and number positions are
adapted to the available texels. See the [updated marking sources](#emblems).
For Yellow 13 the pale kit radome replaces the earlier dark interpretation.
Ofnir uses the Su-35 encounter. Grabacr keeps the exposed belly panels that
[a fan repaint](https://www.moddb.com/addons/grabacr-and-ofnir) explicitly covers.
The recipe approximates their shape. The Ares and Selene numbers retain the
project's three-digit convention.

## More visitors, and duels (plan)

The pilots worth a meeting, by game, checked against the wikis on 25 December
2026 (Sources). "Stand-in" is what the player's Ace Combat 3 disc has that comes
nearest, in his colours; "free" an aircraft the tool of docs/AIRCRAFT_IMPORT.md
has made, or could, from a free model.

| Game | Pilot | Flies | Stand-in | Free |
| --- | --- | --- | --- | --- |
| 2 | **Z.O.E.**, all in red, five meetings: Sledgehammer, Seagull, Power Play, Kingpin, Fighter's Honor | F-14A, F/A-18E, YF-22, F-15S, ADF-01 FALKEN | F-15S/MT, F/A-18I, F-22C, F-15S/MT, FALKEN (below) | F-14 |
| 2 | Scarface 1 | what the player flew | F-15S/MT | |
| 04 | **Yellow 13** and Yellow 4, five to a flight | Su-37 | Su-37 | |
| 04 | Mobius 1 | F-22A (from memory) | F-22C | |
| 5 | Razgriz, all black | F-14A | F-15S/MT | F-14 |
| 5 | Grabacr (Ashley Bernitz), Ofnir (Michael Heimeroth) | F-15S/MTD and Su-35; at the end eight S-32 together | F-15S/MT, Su-37, then Su-43 | |
| Zero | **Pixy** (Larry Foulke), and Cipher | ADFX-02 Morgan; F-15C | F-15S/MT | |
| 6 | Strigon Team (Victor Voychek), seven of them in mission 15 | Su-33 | Su-37 | Su-27 with canards |
| 6 | Ilya Pasternak | CFA-44 Nosferatu and its drones | XFA-36A | |
| 7 | **Mihaly Shilage**, Sol 1 | Su-30SM, then X-02S with a railgun | Su-37 | Su-27 with canards |
| 7 | the rest of Sol Squadron | Su-30M2 | Su-37 | Su-27 |
| 7 | Trigger, three strikes | the player's | F-22C | |
| 7 | Hugin and Munin | ADF-11F, with drones and a laser | XR-900 | |
| 8 | **Girish Toprak**, "Ares", Shadow 22 (mission 28) | Su-57 | Su-43 | T-50 |
| 8 | Carmille Tewy, "Selene" (mission 29) | X-40 Nightmare, four drones with lasers | X-49 | |
| 8 | Gael Mendoza, "Sicarius" (mission 13) | Su-47 | Su-43 | |

**Belka's squadrons (Zero).** Who comes depends on the player's style there: a
rule worth taking over (here: how much he spared and how much he shot of what
was no target).

| Mission | Mercenary | Soldier | Knight |
| --- | --- | --- | --- |
| 3 | Rot, 4 Typhoon | Grün, 4 F/A-18C; GrauFalk, 2 Tornado GR.4 | Indigo, 4 Gripen C |
| 4, by the route | Schakal, 2 Mirage 2000D | Gabel, 2 F-5E | Postler, 2 Su-27 |
| 6 | Gelb, 2 Su-37, whatever his style | | |
| 10 | Schwarze, 8 MiG-31 | Schnee, 4 F-14D and an EA-6B | Silber, an F-4E and 4 F-16C |
| 10, hidden | Grabacr 1, Su-47 | Ofnir 1, F-15S/MTD | |
| 15 | Espada, a Rafale M and a J35J | | |
| 16 | Sorcerer, 8 F-15S/MTD | Gault, 8 Su-47 | Wizard, 4 YF-23A and 4 F-16XL |
| 18 | Pixy | | |

(The table's columns do not hold for mission 4, whose three routes have one pair
each.) What was wrong here before: Gelb are two and not a squadron, Silber's
wingmen fly F-16C, Schnee has an EA-6B, and Espada, Sorcerer, Gault and Wizard
were missing; Grabacr did not begin in the Su-35.

Each game's lesser aces (18 in 04, 24 in 7, 31 hidden ones in 8, 169 names in
Zero) are a pool of callsigns for the "Inter-Corporate War"
(docs/INTER_CORPORATE_WAR.md), not missions of their own.

**Where they are met.** ACE DUEL in the Mission Simulator: one against one, two
or a whole squadron, on any map, the visitor's own rules (Z.O.E. comes back in
the next aircraft; Yellow squadron only as five; Pixy in three acts). It needs
nothing but a mission of our own (docs/MISSION_BUILDER.md, steps 1 to 3).

**How each flies.** The AI knows three pilot records and some fifteen
manoeuvres. A visitor is a record of ours (reaction, patience, how near, how
often he breaks) and a preference among the manoeuvres: Yellow 13 keeps behind
and seldom fires, Mihaly loops and drops, Toprak hunts from below, Z.O.E. never
evades a missile it can outrun.

### Their aircraft

- **Colours**: as above.
- **Real aircraft** the disc lacks: from free models, reduced to this game's
  size by `tools/aircraft/make.py` (docs/AIRCRAFT_IMPORT.md). F-14, T-50 (the
  Su-57's prototype), YF-23 and Tornado have flown in the game that way. None is
  in the repository: their licence (GPL) asks for things first decided on.
- **FALKEN, Morgan, Nosferatu, Wyvern, Raven, Nightmare**: designs of the later
  games, not real aircraft. Neither their models nor remodelled copies go into
  this repository or a release. The way there is the builder: give it your own
  disc of the game, as with the AppenDisc. **Ace Combat 2 works**: the FALKEN and
  the four red aircraft of Z.O.E. are units of the Mission Builder once the builder
  has had that disc, and the player's in the Mission Simulator, the FALKEN with a TLS
  (docs/AIRCRAFT_IMPORT.md). The PS2 games' models have five times the triangles, and the same tool
  brings them down.

## Next

1. ACE DUEL with the stand-ins: the map and the rounds are Versus's (docs/MODES.md), the
   opponent is `ExtraUnit` with a paint.
2. A manner of flying for each: today they have the game's own three levels of skill.
3. The FALKEN from the player's Ace Combat 2 disc: the aircraft is there, the duel
   with it is not.

## Sources

Callsigns, aircraft and missions, read on 25 December 2026: the Ace Combat
wikis' lists for
[2](https://acecombat.fandom.com/wiki/Ace_Combat_2/Aces) and
[Z.O.E.](https://acecombat.wiki.gg/wiki/Zone_of_Endless),
[04](https://acecombat.wiki.gg/wiki/List_of_aces_in_Ace_Combat_04) and
[its story](https://acecombat.wiki.gg/wiki/AC04),
[5](https://acecombat.wiki.gg/wiki/List_of_aces_in_Ace_Combat_5) and
[Razgriz](https://acecombat.wiki.gg/wiki/Razgriz_Squadron),
[Zero](https://acecombat.wiki.gg/wiki/Ace_Combat_Zero:_The_Belkan_War/Aces),
[6](https://acecombat.wiki.gg/wiki/List_of_aces_in_Ace_Combat_6) with
[Strigon](https://acecombat.wiki.gg/wiki/Strigon_Team) and
[Pasternak](https://acecombat.wiki.gg/wiki/Ilya_Pasternak),
[7](https://acecombat.wiki.gg/wiki/Ace_Combat_7:_Skies_Unknown/Aces) and
[the Raven](https://acecombat.wiki.gg/wiki/ADF-11F),
[8](https://acecombat.wiki.gg/wiki/Ace_Combat_8:_Wings_of_Theve/Aces); Belka's
units and aircraft also from
[a list on Wikipedia](https://en.wikipedia.org/wiki/User:The_ed17/Militaries_of_Ace_Combat);
the hidden aces of 8 from
[KeenGamer](https://www.keengamer.com/articles/guides/ace-combat-8-wings-of-theve-all-assault-records-and-enemy-aces-guide/);
this game's missions from
[the same wiki](https://acecombat.wiki.gg/wiki/List_of_missions_in_Ace_Combat_3_(uncut)).
Mobius 1's F-22A and Cipher's F-15C are from memory: what the games' pictures
show, while the player may fly anything.

The real paints, read on 27 December 2026: the F-5E of the aggressors, [their schemes'
names](https://www.airandspaceforces.com/article/USAFs-Aggressors) and
["Snake"](https://www.cybermodeler.com/aircraft/f-5e/f-5e_scheme04.shtml); [the US Air Force's
greys](https://www.zinnfigur.com/en/Paints-Tools/Painting-sets/Airplanes/America/USAF-Colors-Gray-Schemes-from-70-s-to-present.html),
[European One](https://forum.gmodelart.com/?p=17030),
[Vietnam](https://forum.finescale.com/t/fs-numbers-for-vietnam-era-a-c-tri-color-camo/167859),
[Asia Minor](https://forum.gmodelart.com/?p=17249), [Israel](https://aeroscale.kitmaker.net/review/7711),
[Sweden, and Ferris](https://www.yahoo.com/lifestyle/articles/9-best-warplane-camouflage-designs-213133878.html),
[the first F-117](https://www.twz.com/41163/why-the-f-117-made-its-first-flight-in-pastel-camouflage-40-years-ago-today.md)
and [the Gray Dragon](https://theaviationist.com/2012/08/31/gray-dragon),
[Slovakia](https://www.ainonline.com/aviation-news/defense/2008-07-16/slovakias-camouflaged-migs-dressed-impress),
[Ukraine](https://scalemodelshop.co.uk/?p=50084), [RAF trainers](https://rafmuseum.org.uk/research/online-exhibitions/taking-flight/training-aircraft-colour-schemes),
[Desert Pink](https://forum.gmodelart.com/?p=23443), [barley grey](https://archive.aeroscale.net/news/26441),
[target tugs](https://www.scalemodelling.co.uk/threads/the-scale-models-guide-to-aircraft-markings-part-1-training-aircraft-1941-42.37322/page-2),
[the Su-47 and the Su-35 "701"](https://acecombat.wiki.gg/wiki/Su-47_Berkut). The others, and the shape of every
pattern, are from memory: none is a tracing.
