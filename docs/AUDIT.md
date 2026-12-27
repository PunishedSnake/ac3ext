# Code audit, 26 December 2026

> **Historical review.** For the 27 December follow-up, see [findings at 2517e5f and repair status](AUDIT_2517e5f.md). The revision and fixes below refer to the earlier review.

The whole program at `8f80a7f`: 97,000 lines of the game and its platform, 15,000 of
the renderer, 21,000 of tools and tests. What was found, how it was made sure of,
and what became of it.

## Findings

"Shown": reproduced by a test. "Read": seen in the code only.

| # | What | Made sure | State |
|---|---|---|---|
| 1 | **Saves.** Photos and Mission Builder files on the memory card were counted among the game's own saves at the next start. Two photos of 60 KB, or twelve of 9 KB, and the game said that no card was there. Nothing was destroyed, but nothing could be loaded or saved. Only without a USB drive | shown, with the card's own code on a PC | **fixed** 26 December |
| 2 | A photo or mission over 128 KB could be put on the card but never taken over; its name stayed blocked | shown | **fixed** 26 December |
| 3 | The build server failed on every push since 24 December: a test used a function without a declaration, an error for newer compilers. A version tag would have published nothing | shown | **fixed** |
| 4 | A release would have carried neither the complete package nor the console build | read | **fixed** 26 December; seen only when the next version is tagged |
| 5 | Mission Builder: a map with more kinds of units than fit (some 36) lost a piece of the map's memory at every brush stroke, until nothing new fitted | shown | **fixed** 26 December |
| 6 | Saving a mission over an old one on USB emptied the old file first; a stick pulled out at that moment lost both | read | **fixed** 26 December; not tried with a stick pulled out |
| 7 | Mission Builder, random map: if there was no memory for the new one, the old one was already gone | read | **fixed** 26 December |
| 8 | A check for free memory in `tile_sets.c` was removed by the compiler. The limit of 2,047 tiles is reached first | shown | **fixed** 26 December |
| 9 | The build runs with warnings off. With all of them on nothing dangerous appears | shown | left |
| 10 | Two test tools were out of date. `flight_cost.py` had been counting two pictures as one since 24 December and left most 2D drawing out | shown | **fixed** |
| 11 | 193 of 3,086 functions are compiled but not in the program; old switches for comparisons remain (`native_batch`, `render_batch`, `render_recovery`) | shown | left |
| 12 | A disc sector that cannot be read is asked for again every field, for as long as it takes, without a word to the player | read | left |
| 13 | 6,528 of the scratchpad's 6,912 bytes for small data are used. The link stops when it is full | shown | known |
| 14 | **Wingmen.** With SP WEAPON their two missiles left without a direction (`spawn_weapon` takes it from behind the place, and nothing had been put there) and hit nothing. Found after the audit, by counting hits (`fight_bench.py`'s forerunner) | shown | **fixed** 26 December |

## What came out clean

- **Compiler analysis**: GCC's warnings over 361 files; its analyzer gave 12 reports,
  all looked at, none real. Python tools: pyflakes, vulture, bandit.
- **Stray memory accesses**: menus, Model Display, hangar, simulator and five missions
  in flight, 6,300 fields each, in a build that tests every access: none.
- **Damaged files**: 30,000 broken mission files through the reader with address and
  undefined-behaviour checks: no fault.
- **The picture between two steps**: five missions with the same checks: no report, and
  every word of the game's memory put back.
- 21 places write past the end of their stack frame in the game's memory (`FRAME_AT`): all of
  them the caller's argument area, as on the PS1.
- Every setting is used; the settings file cannot outgrow its buffer.

## Not covered

- Anything that only a console shows: caches, real disc errors, the GS's time.
- `spu2.c`, `ipu.c` and `editor_screen.c` were read in part, not line by line.
