# PS2 hardware notes for the Re-Sublimation engine

What the literature says about getting speed out of the EE, VU1 and GS, and
what this port did with it. Sources at the end.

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

## Sources

- M. Oka, M. Suzuoki, "Designing and Programming the Emotion Engine", IEEE Micro 19(6), 1999.
- A. Kunimatsu et al., "Vector Unit Architecture for Emotion Synthesis", IEEE Micro 20(2), 2000 (doi:10.1109/40.848471).
- G. Bain, "PS2 Programming Optimisations", SCEE, AGDC 2002.
- SCEE, "Reaching for the Limits of PS2 Performance - How Far Have We Got?", 2003.
- SCEA, "Introduction to the GS", 2000.
- jbit, "PS2 Graphics Synthesizer Fill Performance" (PS2Dev forum post): https://jbit.net/PS2_Graphics_Synthesizer_Fill_Performance/
- ps2tek: https://israpps.github.io/ps2tek/ (EE caches, GS effects and optimizations).
- R5900 short loop erratum: https://github.com/frno7/linux/wiki/R5900-short-loop-erratum
