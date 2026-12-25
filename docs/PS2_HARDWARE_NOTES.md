# PS2 hardware notes for the Re-Sublimation engine

What the literature says about getting speed out of the EE, VU1 and GS, and
what this port did with it. Sources at the end. Ideas not yet tried are
listed in [SPEED_IDEAS.md](SPEED_IDEAS.md).

## The caveat that matters most

PCSX2, our test bench, does not model the EE's caches (its "EE cache" option
is off by default and only there for compatibility) nor the GS's DRAM page
breaks. The zone profiler therefore mostly measures **instruction counts**.
SCEE's survey of shipped games found **cache misses were the biggest EE
problem**, so wins of that kind only show on a real console. Changes are
split accordingly:

- measured in PCSX2: fewer EE instructions (every commit message's numbers);
- real-hardware-only: done when they cost nothing in PCSX2, or offered as a
  build switch to compare on a console.

## EE core

| Fact | Source | Use here |
|---|---|---|
| 16 KB I-cache, 8 KB D-cache, 2-way, 64-byte lines; a RAM access ~40 cycles | ps2tek COP0 caches | Keep hot loops small; touch guest RAM in place, not copied around |
| "Small code" instead of "fast code" saved up to 10% on shipped games | SCEE, *Reaching for the Limits* (2003) | `make OPT=Os`: -Os everywhere but the per-frame hot files. 19% smaller text, 19% more instructions (the game's tiny memory accessors stop inlining): **compare on hardware**, default stays -O2 |
| Write DMA data to the scratchpad or uncached-accelerated memory, not through the D-cache | Bain, *PS2 Programming Optimisations* (AGDC 2002) | Candidate: the GS packet buffer still goes through the D-cache (and FlushCache) |
| 128-bit loads and stores (LQ/SQ) | EE core manual | Packet data qword-aligned and moved with 128-bit copies (VU1 terrain, far rings) |
| Short loop erratum: loops of six or fewer instructions need a NOP in the delay slot | R5900 erratum notes, GAS | Handled by the toolchain |
| Doubles run in software | SCEE 2003 | No double math in per-frame code (far terrain is float) |

Found in this code, in the same spirit: the game's 1 KB PS1 scratchpad (its
hot work areas: terrain, models, effects) was reached through two
out-of-line calls and a memcpy per access. It now has a lean case at the top
of the out-of-line accessor: same code size, ~6% less game time.

## MIPS code generation

What the MIPS compiler literature and the toolchain's own documentation
offer the EE core, tried one at a time on this build (scripted flight in
PCSX2, game time per 60 frames; the measurements repeat to the millisecond).
Baseline: 683 ms, 4.71 MB of code.

| Idea | Source | Result here |
|---|---|---|
| gp-relative small data: globals of 8 bytes or less one load away instead of lui + load | GCC MIPS options (-G, -mgpopt); MIPS ABI | The ps2dev toolchain defaults to n32 with **-mabicalls -mno-shared**, where -G cannot be used. `-mno-abicalls -G8`: **675 ms (-1.2%), -71 KB of code**. ps2sdk's crt0 sets $gp; the kernel keeps it in interrupt handlers (the vsync handler's counter is gp-relative and frame pacing is unchanged). Assembly-defined words the C code declares (`irx_*_size`) carry `section(".rodata")` so GCC does not assume they are small data. **Adopted** |
| No divide-by-zero trap after each divide | GCC MIPS options (-mcheck-zero-division is the default) | 294 `teq` traps gone, -0.9 KB, no time change. The R3000 the game was written for never trapped either, so a stray divide by zero now behaves like the original instead of stopping the console. **Adopted** |
| Drop unused functions | GCC -ffunction-sections, ld --gc-sections | -17 KB (dead ports such as `far_tile_depth`). **Adopted** |
| No doubles in per-frame code | EE FPU is single precision only and not IEEE 754; SCEE 2003 | Four per-frame functions still did double math in software (ported from AC3-decomp, a PC program): the HD effect ratios of `light_glow`, `light_flash`, `projected_glow` (stored as float anyway) and the stick shaping's `sqrt`/`fabs`/`lround`. Now float. What remains is newlib (printf, strtod, pow) and one-time table setup |
| sqrt as one instruction | GCC -fno-math-errno (sqrt.s inlined) | No change (one sqrt per frame). Not adopted |
| Link-time optimisation | GCC -flto | 674 ms (-1.3%) but **+685 KB of code (+14.5%)**: with a 16 KB I-cache and cache misses the top problem on shipped games (SCEE 2003), that is likely a loss on a console. Not adopted |
| Code placement for the I-cache: hot functions together, ordered by call frequency | McFarling, ASPLOS 1989; Hwu and Chang, ISCA 1989; Pettis and Hansen, PLDI 1990 | Not done yet: needs a PC profile (the sampler is broken, below) and a console to measure, as PCSX2 does not model the I-cache. With -ffunction-sections it is a linker-script list of `.text.<function>` sections |
| Cache-conscious structure layout: hot fields together, cold fields split off | Chilimbi, Davidson and Larus, PLDI 1999 | Applies to the port's own structures (GS packet builder, texture cache), not to guest memory, whose layout is the game's. Console-only, not done |

Together: **683 -> 675 ms, 4.71 -> 4.61 MB of code**; host hashes identical.

Found on the way: `PROF_NATIVE=1`'s PC sampler reads COP0 EPC inside its
timer handler, after the kernel's dispatcher has overwritten it, so every
sample lands at 0x81FE0 (kernel); it needs the EPC the kernel saved for the
interrupted thread. Fix it before profile-guided placement.

R5900 facts behind these: a six-stage integer pipeline, two-way issue, a
three-cycle branch misprediction penalty with a 64-entry branch target
cache (Wikipedia, *Emotion Engine*); GCC targets it with branch-likely
instructions on by default.

## VU1

| Fact | Source | Use here |
|---|---|---|
| Two VUs; VU1 has 16 KB code / 16 KB data, an EFU, and its own path to the GS; 85 Mvertices/s perspective transform with software pipelining | Kunimatsu, Oka et al., *Vector unit architecture for emotion synthesis*, IEEE Micro 2000 | Terrain and the far rings transform/draw on VU1 |
| VU1 should be busy almost all the time; large polygons and texture uploads stall it | SCEE 2003 | Batches sized to keep it fed; the EE builds the next batch while VU1 draws |
| One MPG uploads at most 256 instructions | VIF manual | Uploads are chunked (the far program is 420 instructions) |
| A readback turns the bus round: VU1 still kicking (PATH1) is cut off | GS manual, PATH arbitration | A VIF FLUSH ends the stream before every readback |

## GS

| Fact | Source | Use here |
|---|---|---|
| 2.4 Gpixel/s untextured, 1.2 textured; blending and Z "free" | GS docs, ps2tek | |
| One 8 KB page buffer shared by frame and Z: draws work a page at a time; a page break costs dozens to hundreds of cycles | SCEA *Introduction to the GS*; jbit.net fill performance | |
| A full-screen sprite breaks pages constantly; page-aligned strips (32 px with Z, 64 without) are many times faster | jbit.net; Bain 2002; ps2tek *GS special effects and optimizations* | Colour fills and the Z clear are drawn as page-aligned 64-pixel columns |
| Many small primitives beat one large one | SCE presentations | Far terrain quads are small; HUD sprites could be split if fill ever shows up |
| Textures before they are needed; palettised textures suit DMA and VRAM | SCEE 2003 | The texture cache keeps PS1 pages as 4/8-bit with the CLUT on the GS |

## Calls to the I/O processor (SIF RPC)

- An answer names the client it is for and nothing else (the ROM's module does
  not fill in the packet's address). A client used again at once cannot tell an
  old answer from its own.
- With two servers answering (files, and the sound's own since 23 December),
  one answer in some 100,000 came twice in PCSX2, which runs the console's own
  IOP modules. Whether a console does it is not known. Without the second
  server: none in 323,000.
- What it did: the next call returned before it was answered; four bytes of an
  old answer were written to a stack; its own answer then found no packet and
  wrote to 10h. Where the call had asked for no message at the end (the sound's)
  the I/O processor writes the packet itself, and with 12 calls a field the
  program was lost in two flights of three (PC 82000h).
- `game/platform/ps2/rpc.c`: clients, small answers and packets in turn, and an
  answer without a call is dropped and counted ("answers of the IOP that came
  twice", heartbeat). Five flights of 170 seconds with the same flood: six
  dropped, nothing lost.

## Sources

- M. Oka, M. Suzuoki, "Designing and Programming the Emotion Engine", IEEE Micro 19(6), 1999.
- A. Kunimatsu et al., "Vector Unit Architecture for Emotion Synthesis", IEEE Micro 20(2), 2000 (doi:10.1109/40.848471).
- G. Bain, "PS2 Programming Optimisations", SCEE, AGDC 2002.
- SCEE, "Reaching for the Limits of PS2 Performance - How Far Have We Got?", 2003.
- SCEA, "Introduction to the GS", 2000.
- jbit, "PS2 Graphics Synthesizer Fill Performance" (PS2Dev forum post): https://jbit.net/PS2_Graphics_Synthesizer_Fill_Performance/
- ps2tek: https://israpps.github.io/ps2tek/ (EE caches, GS effects and optimizations).
- R5900 short loop erratum: https://github.com/frno7/linux/wiki/R5900-short-loop-erratum
- GCC manual, *MIPS Options* (-G, -mgpopt, -mabicalls, -mcheck-zero-division): https://gcc.gnu.org/onlinedocs/gcc/MIPS-Options.html
- S. McFarling, "Program Optimization for Instruction Caches", ASPLOS III, 1989 (doi:10.1145/70082.68200).
- W. W. Hwu, P. P. Chang, "Achieving High Instruction Cache Performance with an Optimizing Compiler", ISCA 1989.
- K. Pettis, R. C. Hansen, "Profile Guided Code Positioning", PLDI 1990.
- T. M. Chilimbi, B. Davidson, J. R. Larus, "Cache-Conscious Structure Definition", PLDI 1999 (doi:10.1145/301618.301635).

### Opt-in interrupted-PC diagnostic

The diagnostic branch keeps normal boot unchanged unless an empty
`PCPROF.CFG` is next to `DISC1.BIN`. On startup, the serial log compares the
PS2SDK `AddIntcHandler2` context argument against a direct EPC read over two
separately bounded busy loops. The sampler stays off unless the argument
lands in both expected ranges for a majority of samples. Save the two
`pcprof check` lines along with the calibration result; do not treat a failed
run as a gameplay profile. Remove the marker and restart to disable it.
`PROF_NATIVE=1` still adds software zone counters but is not required for
the PC sampling experiment. Use the existing retail renderer ELF for visual
and timing A/B; interrupts and serial logging can perturb performance.

Reference: [PS2SDK's Timer 2 callback](https://github.com/ps2dev/ps2sdk/blob/master/ee/kernel/src/timer.c#L413-L443).
