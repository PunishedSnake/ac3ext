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
  the end**), for all files together. Written on the way back to the menus,
  never in flight.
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
| LOW n | FLY BELOW 500 FT FOR n SECONDS IN ALL | the height the HUD shows |
| HIGH n | CLIMB ABOVE n,000 FT | the same |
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

`paint_model` changes a copy of an aircraft of `UNITS.BIN` as it is read. No picture is
made and no texture stored:

1. The aircraft's palettes lose their colour and most of their contrast. What stays
   are its lines, panels and lettering, in grey.
2. Each corner of each polygon gets a colour, by where it lies along the
   aircraft and which way the polygon looks. The texture times the colour is what
   the GS draws anyway.

Eleven parts can have a colour: base, second and third colour of a pattern,
underside, a band, nose, wingtips, fins, spine, left and right wing. The patterns are
camouflage, stripes, checks, front and rear, left and right half. The canopy stays dark
and the engines glow. It costs nothing in flight.

**The limit**: a colour begins and ends at a polygon's corner or fades between two.
A thin line, a number or an emblem cannot be had this way; there are none, and those of
other games would not be put here in any case.

## Ours

By the story's numbers. The colours are what was asked of the paint; where it could not
do it (frayed edges, painted windows), it has the nearest.

| No. | Mission | Callsign | Aircraft | Colours | Comes when |
| --- | --- | --- | --- | --- | --- |
| 1 | Awakening | DIALTONE | R-101 | white, one blue line | 3 enemies within 90 s |
| 2 | Bravado | MOTHBALL | R-201 | dust grey, frayed edges | 15 s below 500 ft in all |
| 3 | Enter Dision | CRASHDIET | R-101 | orange, black numbers | a target in the first 120 s |
| 4 | Paper Tiger | LANTERN | R-211 | sea green, yellow nose | 3 enemies that are no targets |
| 5 | Broken Truce | GREENHORN | F-16XF | factory primer | 3 enemies without being hit |
| 6 | Ghosts of the Past | CANDLE | A/F-117X | soot, red canopy frame | 20 s below 500 ft in all |
| 7 | No Clearance | NIGHTBUS | F/A-18I | dark blue, lit stripe | 1 with the gun |
| 8 | Fragile Cargo | HAZMAT | R-201 | yellow and black | 4 enemies with 6 missiles at most |
| 9 | Scylla and Charybdis | FERRYMAN | F-15S/MT | grey, two white oars | 1 with the gun |
| 10 | Fates Intertwined | SNOWBLIND | R-102 | white on white | a target in the first 90 s |
| 11 | Reaching for Stars | PADLOCK | F/A-32C | steel, brass tail | 3 enemies that are no targets |
| 12 | One-Way Ticket | STOWAWAY | F-16XA | sand, painted windows | 15 s below 500 ft in all |
| 13 | Bug Hunt | CHECKSUM | R-101 | green, one digit wrong | 10 s below 500 ft in all |
| 14 | Pawns in the Game | EN PASSANT | EF2000E | chequered tail | 3 enemies within 60 s |
| 15 | Damage Control | BYSTANDER | R-103 | hazard red, no emblem | 4 enemies that are no targets |
| 16 | Broken Wings | BLACK ICE | Su-43 | black, frost on the edges | 4 enemies without being hit |
| 17 | Sphyrna | REMORA | R-311 | belly white, back blue | 15 s below 500 ft in all |
| 18 | A Canopy of Stars | CURFEW | Su-37 | midnight, a street's lights | 1 with the gun |
| 19 | Soldier of Fortune | OVERDRAFT | R-102 | red ink on white | a target in the first 120 s |
| 20 | Megafloat | TIDEMARK | R-211 | two blues, a waterline | a target in the first 120 s |
| 21 | Target Acquisition | APERTURE | RF-12A2 | matt black, a ring | above 25000 ft |
| 22 | Partners | THIRDWHEEL | R-201 | copper | a wingman shoots one down |
| 23 | Tainted Peace | WITNESS | F/A-18U | plain white, no name | 3 enemies with 4 missiles at most |
| 24 | Stratosphere | THIN AIR | R-311 | pale, almost sky | 3 enemies within 60 s |
| 25 | Welcoming Committee | DOORBELL | R-101 | brass, a red dot | 3 enemies within 60 s |
| 26 | Technology Transfer | PATENT | R-103 | blueprint | 15 s below 500 ft in all |
| 27 | Claustrophobia | CANARY | R-102 | yellow | 3 enemies within 90 s |
| 28 | Dilemma | COINTOSS | R-211 | one wing gold, one silver | 1 with the gun |
| 29 | Betrayal | GALLOWS | R-311 | tar and rope | 4 enemies that are no targets |
| 30 | Heart of the Serpent | ANTIVENOM | F-22C | scales | 4 enemies without being hit |
| 32 | Casualties of War | EPITAPH | Su-43 | stone, a name worn away | 4 enemies with 6 missiles at most |
| 33 | Geopelia | PIGEON | XR-900 | city grey | 4 enemies within 60 s |
| 34 | The Orientation | BYPASS | R-201 | lane markings | 20 s below 500 ft in all |
| 35 | Liquidation | FIRESALE | R-102 | price tags | a target in the first 120 s |
| 36 | Archnemesis | NOTARY | EF2000E | wax red seal | 3 enemies that are no targets |
| 37 | Memory Error | PARITY | Su-37 | left half negative | 4 enemies without being hit |
| 38 | Electrosphere | GHOSTBIT | UI-4054 | wire frame | above 20000 ft |
| 39 | Power for Life | METER | F-15S/MT | dials | a target in the first 120 s |
| 40 | Guardian Angel | HALO | F-22C | a ring on the back | a wingman shoots one down |
| 42 | The Prize | SALVAGE | F/A-32C | rust and rivets | 3 enemies without being hit |
| 43 | Utopian Dreams | SNOOZE | A/F-117X | grey, closed eyes | 15 s below 500 ft in all |
| 44 | Reality Distortion | MIRAGE 2 | F/A-18I | his shadow's colour | 3 enemies within 90 s |
| 45 | Counterrevolution | ENCORE | R-211 | stage red | 4 enemies that are no targets |
| 47 | Self Awareness | TURING | XR-900 | white, a question mark | 1 with the gun |
| 48 | Resistance | OHM | R-102 | four coloured bands | a target in the first 120 s |
| 49 | Radio Silence | MUTE | R-101 | black, no lights | 4 enemies with 5 missiles at most |
| 50 | Revenge | INTEREST | F-22C | green, compound | 4 enemies within 90 s |

## The guests

| Callsign | Ace Combat | Mission | Aircraft | Colours | Where from | Comes when |
| --- | --- | --- | --- | --- | --- | --- |
| CIPHER | ZERO | Broken Truce | F-15S/MT | light grey, blue wingtips and fins | wiki (F-15C -CIPHER-) | 5 enemies without being hit |
| GRABACR 1 | 5 | Scylla and Charybdis | Su-43 and 1 more | dark camouflage of three tones | [ModDB](https://www.moddb.com/addons/grabacr-and-ofnir) | 2 with the gun |
| ZOE | 2 | Pawns in the Game | F-15S/MT | all red | wiki (Zone of Endless) | a target in the first 90 s |
| PIXY | ZERO | Broken Wings | F-15S/MT | grey, the right wing red | [wiki](https://acecombat.wiki.gg/wiki/F-15C_-Pixy-) | 4 enemies within 60 s |
| SOL 1 | 7 | Sphyrna | Su-37 | dark grey, orange wingtips and fins, white below | [ModDB](https://www.moddb.com/addons/sol-skins) | 2 with the gun |
| YELLOW 13 | 04 | Megafloat | Su-37 and 1 more | grey camouflage; yellow wingtips, fins and belly; white nose | wikis ([Su-37](https://acecombat.wiki.gg/wiki/Su-37_-Yellow13-), [Su-33](https://acecombat.fandom.com/wiki/Su-33_-YELLOW_SQUADRON-)) | 4 enemies within 90 s |
| MOBIUS 1 | 04 | Technology Transfer | F-22C | light blue in two tones | [wiki](https://acecombat.wiki.gg/wiki/F-22A_-Mobius3-) (his wingman's) | 5 enemies without being hit |
| OFNIR 1 | 5 | Claustrophobia | Su-37 and 1 more | light camouflage | ModDB (as Grabacr) | 5 enemies with 5 missiles at most |
| PASTERNAK | 6 | Casualties of War | XFA-36A | black in front, red behind | [Giant Bomb](https://www.giantbomb.com/cfa-44-nosferatu/3055-4731/) | 4 enemies that are no targets |
| HUGIN | 7 | Geopelia | XR-900 | dark grey, orange wingtips | **from memory** | a target in the first 60 s |
| ARES | 8 | The Orientation | Su-43 and 1 more | black, red panels, orange stripes | wiki (Lux Lunae, his unit) | 5 enemies with 6 missiles at most |
| SELENE | 8 | Liquidation | X-49 | black, red panels, orange stripes | wiki (Lux Lunae, her unit) | above 30000 ft |
| SOL 2 | 7 | Memory Error | Su-37 and 1 more | dark grey, light blue below | ModDB (as Sol 1) | a target in the first 90 s |
| TRIGGER | 7 | Counterrevolution | F-22C | grey camouflage, white on the fins for the three strikes | the strikes: [TV Tropes](https://tvtropes.org/pmwiki/pmwiki.php/VideoGame/AceCombat7); the grey **from memory** | 5 enemies within 90 s |
| RAZGRIZ 1 | 5 | Revenge | F-15S/MT and 3 more | all black, red wingtips | [wiki](https://acecombat.wiki.gg/wiki/Razgriz_Squadron) | 5 enemies without being hit |

The aircraft are those of the player's Ace Combat 3 disc that come nearest: the F-15S/MT for
every F-15 and for the F-14, the Su-37 for all of its family, the Su-43 for forward or odd
wings, the XFA-36A for the Nosferatu. The colours are described in the sources; the exact
shades are chosen by eye.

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
2. An ace's colours for the player in the hangar, once he has been shot down.
3. A manner of flying for each: today they have the game's own three levels of skill.
4. The FALKEN from the player's Ace Combat 2 disc: the aircraft is there, the duel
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
