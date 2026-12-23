# Going native: replacing recompiled PS1 code

AC3ext starts as a static recompilation: every PS1 instruction of the game is
translated to C (`overlays_static*.c`) and runs on a runtime that imitates the
PS1 hardware. The goal is to replace that, step by step, with decompiled game
code written for the PS2, while the game stays playable and verifiably correct
at every step.

## What is still PS1 (23 December 2026)

The native build has no PS1 CPU: no interpreter, no recompiled code. The old
build that had one is still in the repository (`Makefile`, `runtime/native`,
some 3,700 lines of `runtime/src`) and nothing uses it. What is left of the
PS1 in the program, with its cost in a flight (ms a picture, city / canyon,
estimate):

| Part | What it still is | Cost |
|---|---|---|
| Geometry | `gte.c` and `gte_native.c`: the GTE's registers and operations in C, called from 71 files. The big users of a flight (ground, the models' polygons, clouds, rain) go round it now | 0.9 / 0.7 |
| Drawing in a flight | the HUD's templates: PS1 packets, parsed | 0.7 / 0.6 with their drawing |
| Drawing elsewhere | front end, hangar, briefing, films, loading, results: PS1 packets and ordering tables | not in a flight |
| Memory | the game's data at its PS1 addresses in a 2 MB image, some 36,000 accesses in 300 files | 1.0 / 1.5 for the test at each (SPEED_IDEAS.md, N1) |
| Textures | PS1 page and palette coordinates, the image itself in GS memory | small |
| Sound | the 24 voices play on the SPU2; which of them still sound is followed in C | 0.4 |
| Films | the IPU decodes, behind the MDEC's interface | not in a flight |
| Disc, pads, memory card, events, counters | libcd, libpad, libcard and the kernel as the game knew them, on the PS2's own services | next to nothing |

The first five are the way to a program without the PS1. The last rows are
interfaces, not emulated chips.

## What costs time today

Measured in PCSX2, heavy flight, per 5 s (PROF_PC sampler, ~20k samples):

| Where | Share of busy time | What it is |
| --- | --- | --- |
| Model renderer 80061768.. (game code + GTE) | ~32% | per-object transform, NCLIP, depth cue, PS1 packets |
| GPU list walk + GS packet build | ~21% | turning PS1 GPU packets into GS packets |
| SPU | ~13% | software mixing of PS1 voices |
| Other game code | ~25% | flight model, AI, HUD, logic |
| CD, ISR, audio out | ~9% | |

About 40% of all samples are idle (the game's VSync spin and the pacing wait).

**Lesson from the first native functions:** a line-for-line native rewrite of
the renderer (exact, see below) is no faster than the recompiled code
(game 482-497 ms vs 487 ms per 60 vblanks). The recompiler's dispatch overhead
is small; the cost is in the PS1 machine model: emulated GTE ops, guest-RAM
loads and stores, PS1 GPU packets that are parsed again and converted to GS
packets. Native code only pays off when it also changes the data path.

## Method

1. **Decompile a function** from the listings (`decomp/` on the
   `decomp/jp-rev1-startup` branch has names and Ghidra output for 3,949
   entries; `dbg`-style disassembly of ACE3.BIN works too).
2. **Write it as native C** in `runtime/native/`, list it in
   `runtime/native/overrides.txt` (address + code variant). The build swaps it
   in for the recompiled function (`tools/native_overrides.py`); calls that
   resume inside a recompiled body still go to the recompiled code.
3. **Prove it exact** on the host: `AC3_NATIVE=2` compares every call against
   the recompiled function (RAM, scratchpad, registers, GTE, the sequence of
   block edges, i.e. guest time and interrupt points). `AC3_NATIVE=N` checks
   every Nth call, `AC3_NATIVE=0` turns all native code off.
4. **Measure** in PCSX2, then on hardware.

Exactness is required while the game logic still depends on the PS1 model
(physics, AI, replays and saves must not drift). Rendering output may change
once a path is native end to end (more precise transforms are an enhancement).

## Plan: native C game based on AC3-decomp

sal063 has allowed us to use [AC3-decomp](https://github.com/sal063/AC3-decomp)
as the base, on two conditions: our code is properly documented, commented and
named, and it is rewritten as native PS2 code built against ps2sdk / ps2dev.

AC3-decomp is a C++ reimplementation of the game logic (~67k lines,
~2,360 functions). It works on the PS1 RAM image and talks to the hardware
through PsyQ-library-level calls (`Hw`: DrawOTag, SpuSetKey, CdRead,
card, pad, events). Its PC build adds a PS1 machine model and a Vulkan
renderer. AC3ext keeps that seam:

```
  game/      documented C rewrite of the game logic     (from AC3-decomp sim/game)
  platform/  the PsyQ-level hardware API on ps2sdk      (from our runtime: GS, SPU, CD, pad, card)
```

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
All ~2,700 game functions are C (game/), translated by tools/port/cxx2c.py
and fixed by hand; identical to upstream for 20,000 fields into mission 1
flight. Review (names, comments, nested functions to static helpers) goes
module by module; flow/ is done.

### Steps
1. **Core:** memory access, GTE, PsyQ-library shims, boot, main loop, phase
   dispatch. The C game boots on the host with upstream fallback for the rest.
2. **Modules, in upstream order:** title and account screens, menus (overlay 2),
   mission load, the flight frame (steps 2-8), AI, weapons, HUD, sound driver,
   replays, cutscenes. Each verified by hashes before the next.
3. **PS2 platform layer:** implement the PsyQ-level API on ps2sdk from our
   runtime (GPU-to-GS, SPU, CD, pad, memory card, timers, events). Switch the
   PS2 build from the recompiled code to the C game once it boots on the host
   without fallback; the recompiler, dispatcher and gate then go.
4. **Native data paths** (where the speed is, see above): models and ground
   through VU1 straight to the GS, SPU2 voices, IPU video, native structs in
   place of the PS1 RAM layout.

## External work

- `decomp/jp-rev1-startup` (this repo): function catalogue, names, Ghidra
  listings, validation notes. Use it as the map.
- [sal063/AC3-decomp](https://github.com/sal063/AC3-decomp): the C++
  reimplementation this rewrite is based on, used with the author's
  permission (see the conditions above).
