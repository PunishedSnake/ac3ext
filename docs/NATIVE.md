# Going native

(The state of the engine as a whole: [ENGINE.md](ENGINE.md).)

AC3ext began as a static recompilation of the PS1 program on a runtime that
imitated its hardware (November 2026; gone from the repository since 23
December, `git log -- Makefile` finds it). The game is C now, from the
decompilation below, and nothing imitates the PS1's chips any more.

## What is still PS1 (23 December 2026)

There is no PS1 CPU: no interpreter, no recompiled code. What is left of the
PS1 in the program:

| Part | What it still is | Cost |
|---|---|---|
| Memory | the game's data at its PS1 addresses in a 2 MB image. The TLB maps them (`guest_map.c`), an access is one addition and one load | an addition |
| Textures | PS1 page and palette coordinates, the image itself in GS memory | small |
| Films | the IPU decodes, behind the MDEC's interface | not in a flight |
| Disc, pads, memory card, events, counters | libcd, libpad, libcard and the kernel as the game knew them, on the PS2's own services | next to nothing |

The geometry coprocessor went on 23 December: `geom.c` projects one point at
a time to the PS1's bit (the game aims, culls and collides with what comes
out), `points.c` whole streams on VU0, and the ground is VU1's from the map's
own tiles. With it went the notes that found a corner's fraction and depth by
its pixel, the EE's way of cutting the near ground up, its terrain batches,
and the settings that chose them (DEPTH BUFFER, TEXTURES, TERRAIN DRAW).

The PS1's GPU went in steps on 22 and 23 December: packets, ordering tables,
the command parser, the software rasteriser.

The last rows are interfaces, not emulated chips.

## The base: AC3-decomp

sal063 has allowed us to use [AC3-decomp](https://github.com/sal063/AC3-decomp)
as the base, on two conditions: our code is properly documented, commented and
named, and it is rewritten as native PS2 code built against ps2sdk / ps2dev.

AC3-decomp is a C++ reimplementation of the game logic (~67k lines,
~2,360 functions) that works on the PS1's RAM image and talks to the hardware
through calls like the PS1 libraries'. AC3ext kept that seam: `game/logic` is the
game, `game/platform` and `runtime` are what it calls, written for the PS2.

### Rules for the rewrite
- **C (gnu11), ee-gcc, ps2sdk.** No C++ runtime on the EE.
- **Every function documented:** what it does, its arguments and result, the
  original guest address(es) and the upstream function it comes from.
- **Names, not numbers:** guest RAM addresses and structure offsets become named
  constants and accessor functions; variables are named for what they hold.
- **Module prefixes:** `flight_`, `ai_`, `hud_`, `mission_`... one header per module.
- Upstream lambdas become named static helpers; the `Game` class becomes a context
  struct (`struct ac3_game`).

### Verification
`tools/reference/` builds a headless runner of upstream AC3-decomp
(`ac3ref`). It boots the user's discs, plays a pad script, and records per field
RAM and VRAM hashes, VRAM images and audio. The C port runs on the host against
the same machine model and must produce identical hashes for the same input. On
the host, functions not yet ported fall back to the upstream implementation, so
the game runs end to end at every step of the rewrite.

### Status
Done: all ~2,700 game functions are C, first translated by `tools/port/cxx2c.py`,
then corrected by hand and checked against upstream for 20,000 fields into the
first mission. The platform layer and the renderer are the PS2's own
([ENGINE.md](ENGINE.md)). What goes on is the review, module by module: names,
comments, nested functions into helpers.

Not planned: native structures in place of the 2 MB image. The game's files, saves
and tables are full of its addresses.

## External work

- `decomp/jp-rev1-startup` (this repo): function catalogue, names, Ghidra
  listings, validation notes. Use it as the map.
- [sal063/AC3-decomp](https://github.com/sal063/AC3-decomp): the C++
  reimplementation this rewrite is based on, used with the author's
  permission (see the conditions above).
