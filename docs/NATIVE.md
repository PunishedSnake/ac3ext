# Going native: replacing recompiled PS1 code

AC3ext starts as a static recompilation: every PS1 instruction of the game is
translated to C (`overlays_static*.c`) and runs on a runtime that imitates the
PS1 hardware. The goal is to replace that, step by step, with decompiled game
code written for the PS2, while the game stays playable and verifiably correct
at every step.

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

## Plan

### Phase 1: native frame (game logic)
Rewrite the per-frame game code, hottest first, exactly as above. Order by
profile: model renderer (done: 80061768, 800619E0, 80061C3C, 75k calls checked,
0 mismatches), subdivider 8006258C, other draw lists (ground, HUD, effects),
then the flight model / AI / mission tick. Benefit: understood, named code;
speed only where the next phases build on it.

### Phase 2: native rendering
Once a draw path is native, stop producing PS1 packets for it.
- Native models: transform on VU0/VU1 in floating point, clip, emit GS packets
  directly. Keep the game's draw order by placing a marker entry in the
  ordering table that the GPU walker replaces with the pre-built GS chunk.
- Ground, sky, HUD and effects follow the same way.
- When nothing produces PS1 packets any more, the GP0 interpreter and the
  EE-side VRAM mirror go.

### Phase 3: native sound and video
- SPU voices on the PS2's SPU2 (same ADPCM format; key on/off, pitch and
  envelopes from the game's sound driver once it is native).
- MDEC frames through the IPU (colour conversion first: it is ~90% of the
  news-grid cost).

### Phase 4: native data
Replace guest-RAM structures with native C structs where the PS1 layout no
longer matters (save data and streamed assets keep their formats). When no
recompiled code runs in normal play, drop the recompiler output, the dispatcher
and the PS1 address space.

## External work

- `decomp/jp-rev1-startup` (this repo): function catalogue, names, Ghidra
  listings, validation notes. Use it as the map.
- [sal063/AC3-decomp](https://github.com/sal063/AC3-decomp): a hand-written C++
  reimplementation (~2,360 functions) running on PC with Vulkan, checked
  against an emulator oracle. It has **no licence**, so its code cannot be
  copied into AC3ext until its author grants one; ask first.
