# Inter-Corporate War (plan, December 2026)

A mode of its own beside the story and the Mission Simulator: a war between
General Resource and Neucom that is another one each time, flown by a pilot
nobody has heard of. Money, aircraft and upgrades last as long as the pilot
does. A plan only; nothing is built, and it comes after the Mission Builder's
loader (docs/MISSION_BUILDER.md, steps 1 to 3), which it stands on.

## A war

- **The pilot.** The mode draws one: a name, a side (GR or Neucom, or the
  player's wish), an emblem, a starting aircraft, two traits. A trait is one
  good and one bad thing: *Steady hands* (the seeker's cross is wider, the
  stick slower), *Debts* (starts with more, pays a fifth of everything back),
  *Old school* (guns half as strong again, one missile rack less).
- **The map.** The continent as the story's briefings show it, with the game's
  own places as sectors: 18 of them on the ground and at sea, each with an
  owner (GR, Neucom, UPEO, nobody), a strength from 0 to 9 and what it is good
  for: a factory (better aircraft in the shop), a port, a lab (upgrades), an
  airfield (repairs at half price), the capital.
- **A week** is one sortie. On the map the front's sectors offer three
  contracts. After the flight the war moves on without the player too: the
  sides push at each other, UPEO patrols where it is worst, Ouroboros strikes
  out of nothing.
- **The end.** Twenty weeks, or a side's capital falls. The last sortie is the
  attack on or the defence of it. The pilot shot down is out of the war: a
  ransom out of the purse twice, then it is over. It is saved after every
  sortie.
- **What stays**: a record of each war, and "clearances": new starting
  aircraft, traits and contracts for the next pilot. Never more power as such.

### The factions

| | Who they shoot at | When they come |
| --- | --- | --- |
| GR, Neucom | each other | always |
| UPEO | whoever has the upper hand, until the sides are even again; whoever hits a civilian | from week 3, more often where a sector's strength changes hands |
| Ouroboros | everybody | from week 8, one sortie in five, then one in three; aces with them |

So a sortie is often three-sided, sometimes four-sided, and the player may let
the others do his work.

### Contracts

Built from the Mission Builder's templates with units, a map and a seed:
INTERCEPT, STRIKE (targets on the ground), DEFEND, ESCORT, RECON (through
places, unseen), FURBALL (a big mixed battle, scored), SABOTAGE (LOW, no
missiles), ACE HUNT (docs/ACES.md: the pool of callsigns), DEFECTOR (a pilot
wants to change sides: bring him home, or not).

Each names pay, danger (1 to 5), the time of day and weather, and one twist out
of a list: no radar, a storm, UPEO is watching, double pay for guns only.

### Money

Starting numbers, to be tuned by flying:

| | Credits |
| --- | --- |
| a contract, danger 1 / 3 / 5 | 8,000 / 20,000 / 45,000 |
| an aircraft shot down / a vehicle / an ace | 800 / 300 / 10,000 |
| nothing hit you; no missile wasted | + 20 %; + 10 % |
| a missile / a special weapon fired | 100 / 1,000 |
| repairs, for each tenth of damage | 3 % of the aircraft's price |
| F/A-18I, R-101 | the pilot's own |
| EF2000E, MiG-33, R-102 | 60,000 |
| F-15S/MT, Su-37, R-201 | 110,000 |
| F-22C, Su-43, R-103 | 190,000 |
| XFA-36A, R-311 | 320,000 |
| X-49, UI-4054 | not for sale: from Ouroboros' wrecks |

The other side's aircraft cost double, and those who shoot at it ask no
questions: your own side takes a few seconds longer to know you.

### Upgrades

All of them are numbers the game has already. Three steps each, half the
aircraft's price for all nine:

| Part | Changes | Where it is |
| --- | --- | --- |
| ARMOUR | hit points | `slot + 78` |
| CONTROL | pitch and roll limits | flight performance, 24 to 30 |
| ENGINE | speed, thrust, the stall | flight performance, `flight.c` |
| SEEKER | the cross's size, time to lock, range | the lock table, `hud.c` |
| STORES | missiles aboard | scene, `special_weapons.c` |
| RELOAD | time between two launches | `player_weapons.c` |
| ENSI LINK | a stronger High-G turn, less speed lost | `highg_gain`, `flight.c` |
| STEALTH | how near an enemy notices you | `G_RELATION`, `ai.c` |
| WINGMAN | hire one of three; he levels up, and he can die | `wingmen.c` |

## In the engine

**Four sides.** A slot's side is three flags, allied 40h, enemy 80h, neutral
100h, and the AI already takes everybody whose flags differ for a foe, but for
neutrals (`ground_pick_target`). What asks for "the player's enemy" instead is
the radar, the seeker, the reactions (`ai_goals`), the hits and the scripts.
Plan: a table of ours, side and stance for each slot, and two questions,
`hostile(a, b)` and `foe_of_player(a)`, in place of the tests on 40h, 80h and
140h. The story's missions fill the table from their flags and stay what they
are, which `flight_compare.py` can prove.

**Thirty aircraft, or fifty.** 64 slots: 0 and 1 players, 2 to 31 aircraft, 32
to 63 ground units; "32" is written out in some 75 places, and the masks of
what is being shot at have 32 bits. In this order:

1. *A battle larger than the sky.* The war knows 50 or more aircraft of a
   sortie; 30 are in slots, the ones nearest to the player and to each other,
   the rest fly on the map as points with a type, a side and hit points, and
   take a slot when one is free and they come within the radar's range. From
   the cockpit it is a battle of fifty, and it costs nothing.
2. *96 slots*, if that is not enough: 2 to 61 aircraft, 62 to 95 ground. Worth
   it only with the AI's records in native structs instead of the PS1's
   memory, and after a measurement: the fullest missions of the story have 29
   aircraft and 32 ground units, and that is the cost known so far.

**New behaviour** for so many: flights of two and four that share a target
(`taken` in wingmen.c is the beginning of it), a leader's death that breaks
them up, retreat at a third of the hit points, UPEO's changing stance,
Ouroboros's picking the strongest first.

**Where they fight.** The game's own 42 map layouts from its 36 tile sets, the
Mission Builder's drawn-by-seed maps, and later:

*Places of the other games.* The continent is Usea, and Ace Combat 2, 04, 7 and
8 are there too. Their maps are theirs: no mesh, texture or height data of
another game comes into this repository or a release. What can be done is a
place in Ace Combat 3's own style, laid by hand in the Mission Builder from the
player's own tiles: a crater field with rings of guns in the desert, a mass
driver's rail on an island, a tower that goes up into the sky from the sea.
Such a map is a file of a few KB of ours. A new kind of building needs a tile
of our own making; those are few and come last.

**Memory and saving.** The war's state is some 2 KB (sectors, purse, hangar,
upgrades, seed): a file beside the pilots' in the save folder. The three
contracts are made from the seed when they are looked at.

## Its place in the menus

An own entry on the account screen's level, in the Data Swallow look: the map
in the middle, the front as a line, the week's three contracts at the side; the
hangar is the simulator's with prices, the shop a page of the menu kit. Open
once a pilot has seen one ending.

## Order of work

1. The Mission Builder's loader: a mission from a file of ours. **Done**
   (docs/MISSION_BUILDER.md: units, sides, orders, waves, six kinds of task).
2. The side table and `hostile`, with the story unchanged to the bit.
3. A FURBALL of three sides on one map, from Free Flight's entry. **If that is
   not fun, stop here.**
4. The generator: contracts, units by danger, seeds.
5. The war's map and its weeks, without money.
6. Money, shop, upgrades, wingmen.
7. More than thirty, by points on the map.
8. Aces, traits, clearances, the last sortie.

## To decide

- Is a pilot shot down once or three times? (Here: two ransoms.)
- Twenty weeks, or until a capital falls, however long?
- May one change sides in the middle, as in the story? (It would fit; it is
  left out above.)
