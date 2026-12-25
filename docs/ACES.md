# Named aces (plan, December 2026)

Two kinds: **one ace of our own in each of the 52 missions**, who comes when a
simple condition is met, and **visitors**, the great pilots of Ace Combat 2 to
8, met in modes of their own. Nothing of this is built yet.

## What an ace is

A record of ours, in the ELF, not game data:

| Field | |
| --- | --- |
| mission, callsign (at most 9 letters), aircraft | which of the game's 27 |
| condition and its number | the list below |
| where from | a bearing and a distance from the player, or from a target |
| skill, hit points | the game's own three pilot records (`srec + 24`); three times the hits of its type |
| colours | a palette change of the aircraft's own texture: base, stripe, tail |

He is the player's enemy whoever else he fights, is not a TGT, and a mission
never waits for him. He is announced as the later games do it: his callsign
stands beside his mark (`lock_pilot` has the names of the story's seven pilots
as pictures; an ace's goes there in the HUD's small letters).

- **When**: from NORMAL up. On JAILBREAK he comes without the condition.
- **Room**: a free aircraft slot (2 to 31). The fullest missions have 29 of 30
  taken: there he takes the slot of somebody already shot down.
- **Shot down**: his colours for that aircraft in the hangar (one more version
  beside MODEL-ID, up and down, as the fits there now), and his line on a page
  ACES in EXTRA, which says "?" and the mission until then.
- **Only then, once he fled or the mission ended**: he is back next time.

### Conditions

Each is read from what the game counts already; a mission has one.

| Key | Met when | From |
| --- | --- | --- |
| TIME n | the TGTs of the first phase are down in n seconds | `world + 12`, `G_MISSION + 32` |
| ALL | everybody who is not a TGT is down | the slots' flags |
| KILLS n/t | n enemies in t seconds | `mission_log_kill` |
| CLEAN | no damage taken until the first TGT is down | `slot 0 + 78` |
| LOW n | n seconds below 150 m, together | the ground's height, `player.c` |
| HIGH n | above n metres once | `slot 0 + 12` |
| GUN | one enemy by gun alone | `damage_apply`'s bits |
| THROUGH | through a place: a bridge, an arch, between two towers | a box in the mission's map |
| SAVE n | at most n missiles fired by the first TGT | the store's count |
| WINGS | a wingman shoots one down under an order | `wingmen.c` |

### Our 52

By the story's numbers. The side is the mission's enemy; the aircraft are those
its pack or the packs of its side have.

| No. | Mission | Callsign | Aircraft | Colours | Comes when |
| --- | --- | --- | --- | --- | --- |
| 1 | Awakening | DIALTONE | R-101 | white, one blue line | KILLS 4/90 |
| 2 | Bravado | MOTHBALL | R-201 | dust grey, frayed edges | LOW 20 |
| 3 | Enter Dision | CRASHDIET | R-101 | orange, black numbers | TIME 180 |
| 4 | Paper Tiger | LANTERN | R-211 | sea green, yellow nose | ALL |
| 5 | Broken Truce | GREENHORN | F-16XF | factory primer | CLEAN |
| 6 | Ghosts of the Past | CANDLE | A/F-117X | soot, red canopy frame | LOW 30 (the ravine) |
| 7 | No Clearance | NIGHTBUS | F/A-18I | dark blue, lit stripe | THROUGH the bridge's pylon |
| 8 | Fragile Cargo | HAZMAT | R-201 | yellow and black | SAVE 6 |
| 9 | Scylla and Charybdis | FERRYMAN | F-15S/MT | grey, two white oars | GUN |
| 10 | Fates Intertwined | SNOWBLIND | R-102 | white on white | TIME 150 |
| 11 | Reaching for Stars | PADLOCK | F/A-32C | steel, brass tail | ALL |
| 12 | One-Way Ticket | STOWAWAY | F-16XA | sand, painted windows | LOW 25 |
| 13 | Bug Hunt | CHECKSUM | R-101 | green, one digit wrong | TIME 240 |
| 14 | Pawns in the Game | EN PASSANT | EF2000E | chequered tail | KILLS 3/60 |
| 15 | Damage Control | BYSTANDER | R-103 | hazard red, no emblem | ALL, of both sides |
| 16 | Broken Wings | BLACK ICE | Su-43 | black, frost on the edges | CLEAN |
| 17 | Sphyrna | REMORA | R-311 | belly white, back blue | THROUGH, under the wing |
| 18 | A Canopy of Stars | CURFEW | Su-37 | midnight, a street's lights | GUN |
| 19 | Soldier of Fortune | OVERDRAFT | R-102 | red ink on white | TIME 180 |
| 20 | Megafloat | TIDEMARK | R-211 | two blues, a waterline | TIME 240 |
| 21 | Target Acquisition | APERTURE | RF-12A2 | matt black, a ring | HIGH 12000 |
| 22 | Partners | THIRDWHEEL | R-201 | copper | WINGS |
| 23 | Tainted Peace | WITNESS | F/A-18U | plain white, no name | SAVE 4 |
| 24 | Stratosphere | THIN AIR | R-311 | pale, almost sky | HIGH 14000 |
| 25 | Welcoming Committee | DOORBELL | R-101 | brass, a red dot | KILLS 3/60 |
| 26 | Technology Transfer | PATENT | R-103 | blueprint | LOW 20 |
| 27 | Claustrophobia | CANARY | R-102 | yellow | THROUGH the last hangar's gate |
| 28 | Dilemma | COINTOSS | R-211 | one wing gold, one silver | GUN |
| 29 | Betrayal | GALLOWS | R-311 | tar and rope | ALL |
| 30 | Heart of the Serpent | ANTIVENOM | F-22C | scales | CLEAN |
| 31 | Geofront Attack | DEAD END | R-103 | road sign | TIME 200 |
| 32 | Casualties of War | EPITAPH | Su-43 | stone, a name worn away | SAVE 10 |
| 33 | Geopelia | PIGEON | XR-900 | city grey | KILLS 5/60 |
| 34 | The Orientation | BYPASS | R-201 | lane markings | LOW 30 (the freeway) |
| 35 | Liquidation | FIRESALE | R-102 | price tags | TIME 200 |
| 36 | Archnemesis | NOTARY | EF2000E | wax red seal | ALL |
| 37 | Memory Error | PARITY | Su-37 | left half negative | CLEAN |
| 38 | Electrosphere | GHOSTBIT | UI-4054 | wire frame | GUN |
| 39 | Power for Life | METER | F-15S/MT | dials | TIME 210 |
| 40 | Guardian Angel | HALO | F-22C | a ring on the back | WINGS |
| 41 | Zero Gravity | VERTIGO | R-352 | gold foil | SAVE 8 |
| 42 | The Prize | SALVAGE | F/A-32C | rust and rivets | CLEAN |
| 43 | Utopian Dreams | SNOOZE | A/F-117X | grey, closed eyes | TIME 150, on the ground |
| 44 | Reality Distortion | MIRAGE 2 | F/A-18I | his shadow's colour | KILLS 4/90 |
| 45 | Counterrevolution | ENCORE | R-211 | stage red | ALL |
| 46 | Pursuit | TAILGATE | R-103 | brake light red | THROUGH, both shafts |
| 47 | Self Awareness | TURING | XR-900 | white, a question mark | GUN |
| 48 | Resistance | OHM | R-102 | four coloured bands | TIME 180 |
| 49 | Radio Silence | MUTE | R-101 | black, no lights | SAVE 5 |
| 50 | Revenge | INTEREST | F-22C | green, compound | KILLS 5/90 |
| 51 | Tunnel Vision | BLINKER | R-103 | two white cheeks | CLEAN |
| 52 | Sole Survivor | LAST CALL | Su-43 | amber | HIGH 9000 |

## Visitors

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

- **Colours**: a palette and a few texels of ours over the texture the player's
  own disc has. All of the stand-ins need only this.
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

## Order of work

1. The record, the conditions and one ace (mission 1), his mark and name.
2. The paint: a palette version of an aircraft in flight and in the hangar.
3. All 52, and the ACES page. **Good for a release on its own.**
4. ACE DUEL with the stand-ins.
5. The FALKEN from the player's Ace Combat 2 disc: the aircraft is there, the duel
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
