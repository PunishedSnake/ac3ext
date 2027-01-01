# Where else speed could come from: a reference list

(What to do next, measured and in order: [RENDER_STUDY.md](RENDER_STUDY.md),
January 2027. This list stays as the reference for techniques.)

Every possibility the literature, the hardware documentation and the PS2
developer forums suggest for this port, beyond what is already done
([PS2_HARDWARE_NOTES.md](PS2_HARDWARE_NOTES.md), [ENGINE.md](ENGINE.md)).
Mostly a menu to pick from; the Status column says what is done (December 2026: 3.3 in part, 3.5; and see docs/ROADMAP.md, 'Speed work'). Sources are at the
end, numbered.

How to read the columns:

- **Kind**: *build* = compiler/linker settings only; *small* = a local code
  change (one file or a few lines); *rework* = a change to how a subsystem
  works.
- **PCSX2?**: whether PCSX2 can show the gain. It counts EE instructions and
  models DMA and VU timing roughly, but not the EE caches or the GS's DRAM
  page breaks. *console* entries need a real PS2 to judge. SCEE found that
  **cache misses were the biggest problem on shipped games** [1], so the
  console-only entries are not the small ones.
- **Status here**: what the code does today.

## 0. Measurement first (unlocks everything marked *console*)

| # | Idea | Source | Kind | PCSX2? | Status here |
|---|---|---|---|---|---|
| 0.1 | Fix the PC sampler: it reads COP0 EPC after the kernel's interrupt dispatcher overwrote it (every sample at 0x81FE0); use the EPC the kernel saved for the interrupted thread | found here | small | yes | broken (`game/platform/ps2/pcprof.c`) |
| 0.2 | EE performance counters (COP0 PCCR/PCR0/PCR1): count I-cache misses, D-cache misses, stalls per zone on a console | R5900 / EE core manual | small | no (console) | unused |
| 0.3 | The "typical game uses about 20% of the EE core" figure: know which zones stall, not only which take time | Euro GDC 2002, *Hard-tuning the PS2* [2] | - | - | the zone profiler reports time only |

## 1. Build and toolchain (no source changes)

| # | Idea | Source | Kind | PCSX2? | Status here |
|---|---|---|---|---|---|
| 1.1 | **Profile-guided optimisation**: `-fprofile-generate`, run the scripted flight, `-fprofile-use`. GCC supports freestanding targets with `-fprofile-info-section` + `__gcov_info_to_gcda()`; the .gcda files can be written to `host:` (PCSX2) or USB | GCC manual, *Profiling in freestanding environments* [3] | build (+ a small dump hook) | yes (branch layout, inlining by real counts) | not done |
| 1.2 | Hot/cold splitting (`-freorder-blocks-and-partition`, `__attribute__((hot/cold))` from the profile): rarely run code out of the I-cache's way | Pettis & Hansen 1990 [4]; GCC | build | partly (size) | not done |
| 1.3 | **Function ordering for the 16 KB I-cache**: hot callers next to their callees, via `-ffunction-sections` (already on) and a linker-script list of `.text.<fn>` | McFarling 1989 [5]; Hwu & Chang 1989 [6]; Pettis & Hansen 1990 [4] | build (+ list from 0.1) | no (console) | **done** (2026-12): annealed against a model of the cache, `text_order.ld` |
| 1.4 | `-falign-functions=64` / `-falign-loops` for the hottest loops: a loop that straddles two 64-byte lines costs two lines | MIPS/GCC practice | build | no (console) | defaults |
| 1.5 | `OPT=Os` for cold files only, picked from the profile instead of by hand | SCEE 2003 ("small code" up to 10%) [1] | build | partly | `OPT=Os` exists with a hand-made hot list |
| 1.6 | `-Wdouble-promotion` in the build: keeps soft-float doubles out of per-frame code (EE FPU is single precision, not IEEE) | SCEE 2003 [1]; this repo's audit | build | yes | doubles removed once, no guard against new ones |
| 1.7 | LTO: tried, -1.3% time but +14.5% code; worth retrying **with** 1.3 and `-Os` on cold code | measured here | build | yes | rejected for now |

## 2. EE core and memory

| # | Idea | Source | Kind | PCSX2? | Status here |
|---|---|---|---|---|---|
| 2.1 | **Build GS packets in the scratchpad** and send them with SPR->VIF1/GIF DMA (or MFIFO): writes never touch the D-cache, no FlushCache before a send | Bain, AGDC 2002 [7]; ps2tek MFIFO [8] | rework | partly (FlushCache) | packets in RAM, flushed |
| 2.2 | Uncached-accelerated (0x30000000) writes for packet buffers that are written once and sent: no FlushCache, write combining | ps2sdk packet2 types [9]; ps2tek memory map | small | no (console) | **done** (2026-12): chosen at the start by timing both |
| 2.3 | Software prefetch (`pref`) a few iterations ahead in the long walks (ordering table, terrain tiles, model vertices): the D-cache is non-blocking, a miss is ~40 cycles | Ericson GDC 2003 [10]; ps2tek EE caches [11] | small | no (console) | none |
| 2.4 | **`restrict` on the hot pointer parameters** (packet cursors vs source data): lets GCC keep values in registers instead of reloading after every store | Ericson GDC 2003 (aliasing) [10] | small | **yes** (fewer loads) | none |
| 2.5 | Cache-conscious layout of the port's own structures: hot fields in one 64-byte line, cold ones split off; arrays of hot records instead of pointer chains | Chilimbi et al. PLDI 1999 [12]; Ericson [10] | small/rework | no (console) | not reviewed |
| 2.6 | D-cache way locking for a small hot table (the EE has a Locked bit per way) | ps2tek EE caches [11] | small | no (console) | unused (exotic) |
| 2.7 | 128-bit copies (LQ/SQ) for every bulk copy in the GS path: 13 `memcpy` calls remain in `runtime/src/gs/` | EE core manual; MIPS memcpy work (prefetch + unrolling ~10%) [13] | small | yes | **done** (2026-12): `memory.S` |
| 2.8 | MMI (128-bit integer SIMD) for colour/fade/palette loops that do 4 bytes at a time | EE core manual, MMI | small | yes | unused |

## 3. DMA, VIF and GIF

| # | Idea | Source | Kind | PCSX2? | Status here |
|---|---|---|---|---|---|
| 3.1 | **Texture uploads on PATH3** in parallel with VU1 drawing, ordered with MSKPATH3 instead of sharing the VIF1 stream | PCSX2 docs on PATH3 masking [14]; ps2tek VIF [15]; Bain [7] | rework | partly | uploads go in the one VIF1 stream (in order, serial) |
| 3.2 | **VIF1 double buffering** (BASE/OFFSET, TOPS/ITOP, XTOP in the microprogram): the next batch unpacks while VU1 still works on the current one | Oka & Suzuoki 1999 / Kunimatsu 2000 (nonstop processing) [16]; ps2tek VIF [15] | rework (VU programs + packets) | partly | not used: each batch waits |
| 3.3 | Compressed UNPACK formats (V4-16, V2-16, V4-5, V4-8) for vertex and colour data: fewer bytes per far quad / terrain record | ps2tek VIF UNPACK [15] | small/rework | yes (bus) | the far land's grids: V2-16 heights, V4-8 colours, spread by the VIF write cycle (2026-12); tile vertices still 32-bit |
| 3.4 | **GIFtag REGLIST mode** for EE-built vertex streams: 64 bits per register instead of a 128-bit PACKED A+D qword | GIF data formats [17] | small | yes (bytes, DMA time) | PACKED/A+D |
| 3.5 | DMA REF/REFE tags pointing at data already in RAM (CLUTs, fixed packets) instead of copying it into the packet | DMAC chain mode [8]; ps2sdk packet2 [9] | small | yes | **done** for the VU tiles' vertices and quads and the far land (2026-12); CLUTs and fixed packets still copied |
| 3.6 | D_CTRL cycle stealing and channel priority: give GIF/VIF1 the bus when the EE stalls on it | Bain [7] (cycle stealing on/off) | small | partly | defaults |

## 4. VU1

| # | Idea | Source | Kind | PCSX2? | Status here |
|---|---|---|---|---|---|
| 4.1 | **Run the microprograms through `openvcl`** (in the ps2dev toolchain): register allocation, upper/lower pairing and scheduling | VCL docs [18]; OpenVCL [19] | rework (VCL source) | yes (VU cycles) | hand-written .vsm |
| 4.2 | Software pipelining of the vertex loops (load/transform/store of 3 vertices overlapped): the 85 Mvertices/s figure depends on it | Kunimatsu et al. 2000 [16] | small (per program) | yes | cliffs and far land done (2026-12, `tools/vu_loop.py`), the ground's tiles on 1 January 2027; see N7 |
| 4.3 | XGKICK placement: kick a finished packet while transforming the next (double-buffered output in VU memory) | Bain [7] (XGKICK stalls VU1 when the GS FIFO is full); Fortuna, PS2 Linux tutorials [20] | small | yes | kick at the end |
| 4.4 | Indexing and triangle strips built on VU1 from compact vertex data (AC5/AC04 style) | Beyond3D thread on PS2 multipass [21]; ENGINE.md | rework | yes | quads as triangles |

## 5. GS

| # | Idea | Source | Kind | PCSX2? | Status here |
|---|---|---|---|---|---|
| 5.1 | **CLUT load control CLD=4/5** (reload only if the CLUT base changed vs CBP0/CBP1) instead of CLD=1 on every TEX0 | ps2tek GS textures [22] | small | partly | CLD=1 everywhere |
| 5.2 | **Second drawing context** (PRIM.CTXT): keep the two most-used states (e.g. opaque world / HUD) loaded, switch with one bit instead of a register packet | GS registers (_1/_2 sets) [23] | small/rework | yes (packet bytes) | context 2 only for display utilities |
| 5.3 | Pack textures together, keep texel:pixel near 1:1, double-buffer the texture area of VRAM | SCEE 2003 [1] | rework | no (console) | texture cache by PS1 page |
| 5.4 | Clears: the depth buffer starts halfway down the frame so one half-height draw clears both; or the "double half clear" | ps2tek GS optimizations [24] | small | no (console) | 64-pixel page-aligned columns |
| 5.5 | **Field rendering** (640x224 per field, half-pixel offset each field): half the pixels per field; only valid at a steady 60 fps on interlaced output | libretro on PS2 field rendering [25] | rework (60 fps plan) | yes | frame rendering |
| 5.6 | 16-bit colour/Z targets: half the VRAM (more room for textures, fewer uploads). The GS's 1.2 Gpixel/s textured rate does not drop for 32-bit pixels, so the gain is memory, not fill | GS special-effects paper [26] | small | partly | 32-bit (16-bit for some utility targets) |
| 5.7 | Large fills as strips of small primitives (page locality) | jbit, PS2 GS fill performance [27] | small | no (console) | done for clears and fills; HUD sprites not split |

## 6. IOP and I/O

| # | Idea | Source | Kind | PCSX2? | Status here |
|---|---|---|---|---|---|
| 6.1 | Keep CD/USB reads asynchronous (SIF RPC without waiting), streaming ahead of use | Bain [7] (file loading) | small | yes | reads block the EE |
| 6.2 | SPU2 work stays on the IOP/SPU2 side (voice setup batched per frame) | ps2tek SPU2 | small | partly | `spu 0 ms` in the profiler: nothing to gain now |

## Second round: less usual techniques (23 December 2026)

After the audit's list was done: what else, from the PS2's hardware, other
machines and current compiler work, measured where that was possible without
building it. ms a picture, city / canyon, by `tools/tests/flight_cost.py`'s
rule (40 cycles a miss); not measured on a console.

| # | Idea | From | Expected | Evidence |
|---|---|---|---|---|
| N1 | **The PS1's address space mapped by the TLB.** Game address + EC80_0000h: RAM (8000_0000h) lands at 6C80_0000h, the scratchpad (1F80_0000h) at 0C00_0000h, by two TLB entries. **Done** (`guest_map.c`, `core/mem.h`) Every access is one add and one load, with no test | emulators' "fastmem" [28]; scratchpad pages can lie anywhere (the entry's S bit) [29] | 1.0 / 1.5, and 3.3 MB of RAM | instructions on the host 5 / 9 % fewer; code misses with an order of its own 16,750 to 11,570 and 15,120 to 8,330; the two entries tried in PCSX2 2.8.0: 0 of 524,288 words wrong, 0 of 512 in the scratchpad |
| N2 | **Cold code out of the way, block by block** | Pettis and Hansen [4]; BOLT [30]; GCC with a profile (1.1, 1.2) | 0.9 / 0.2 in instructions, 0.9 / 0.55 with the new order | **Done** (`platform/ps2/profile`, BUILDING.md "The profile"; new `text_order.ld`). GCC puts blocks that hardly run behind the rest of their function and compiles them for size; the estimate here before (misses 11,570 to 3,450) came from a trace that notes one place in 16 bytes and so took most of a function for cold. In sections of their own the cold halves do not link: a branch reaches 128 KB on this CPU. What did pay besides: loops of three or four corners unrolled (`-fpeel-loops`), 0.5 ms in the city |
| N3 | **Ground chosen every second picture**, with a margin at the view's edge; then whole tiles as packets that stay, the camera added by the VIF's ROW as for the cliffs | temporal coherence | 1.0 / 0.8, the second step more | **Settled another way.** A margin wide enough for a fast roll is 30 to 40 % more ground for VU1 and the GS in every picture. Instead choosing got cheaper: a tile picked is 8 bytes in the scratchpad and is written once, at its place in the drawing order (`tile_places`, far_terrain.c): 1.28 to 0.96 ms in the city |
| N4 | **The HUD as a packet that stays**, patched where a number or a needle moved | **Done** in another way (986084d): records, no templates and no packets |  up to 0.7 / 0.6 | their parsing and drawing now; also the last PS1 packets of a flight |
| N5 | **Which voices still sound: asked of the SPU2** (its ENVX and ENDX, sent to the EE by a small IOP module) and not computed. **Done** (`runtime/iop`, `spu2.c`); the EE no longer waits for the sound chip at all in a flight | the chip has the answer | 0.4 | `dev_spu_pump` follows every envelope by the sample |
| N6 | **60 pictures from 30: the world drawn once a tick, the picture between made of the last one**, turned to the new camera on a grid of textured triangles; aircraft, effects and HUD drawn fresh on top | LucasArts' 30 to 60 [31], headsets' reprojection | the world's share of every second picture, some 8 ms | **Tried, replaced.** The ground was half a tick late and moved in 30 steps a second under aircraft that moved in 60: jarring on a television (the owner's test, 23 Dec 2026). FRAME RATE 60 draws the picture between whole now, from poses half-way (`game/logic/smooth.c`); the native renderer has the time: 12 ms of a tick's 33 in the canyon, 19 in the dense city, both pictures together (PCSX2, no caches) |
| N7 | The other VU1 loops overlapped by `tools/vu_loop.py`, or by a solver that proves the shortest schedule [32] | modulo scheduling | VU1 only | **Done after all for the ground (1 January 2027): P4 in [RENDER_STUDY.md](RENDER_STUDY.md), 37 % of VU1's work in the city.** The figure here was for one pass of one picture. All passes of a tick take VU1 13 ms in the dense city, and there it is the longest link. What stood here: Cliffs and far land are at the limit (36 of 36, 51 of 51 upper operations). Near and far tiles take 275 cycles for 164: with the city's 2,150 quads 2.0 ms a picture, 1.2 at best, while the EE works for 11 on the same picture and nothing waits for VU1. (The PS1 terrain's loop went with its program.) |
| N8 | Explosions into a target of half the size | GPU Gems 3 [33] | GS only | **Not needed.** All translucent polygons of a picture together cover 0.2 screens on average and 1.5 in the worst of 5,400 pictures (from 90 places in the missions, explosions among them): 0.4 ms for the GS, of which half size would save 0.3 and cost sharp edges and a depth buffer of its own |

Order: N1, then N2 (new traces, a smaller program), N4 and N5 (each also
takes a piece of the PS1 away), N3. N6 when a tick and two pictures do not fit
33 ms, N7 and N8 only if a console's log says otherwise (`packet queue
waits`: many of them, and VU1 or the GS is what the EE waits for).

**N1 in detail.** SPEED_AUDIT.md left this idea aside: 0.9 ms, and a stray
pointer would stop the machine. Both were judged too quickly. The test is in
28,000 places, so without it the program shrinks from 5.5 to 2.2 MB and the
functions a picture runs from 1.38 to 0.63 MB. (It needs a new
`text_order.ld`: with today's nothing is won in the code cache.) And a stray
address raises an exception that a handler can answer as today: read zero,
count, go on. The flight does have some (the city's picture is not quite the same with
addresses that wrap), so the handler comes first, with a log line for each
new place. To know:

- The kernel's `PutTLBEntry` refuses these addresses (-1); entries 39 and 40
  are free and take a `tlbwi` in kernel mode.
- The RAM image must begin on a megabyte.
- The mirrors at 0000_0000h and A000_0000h and unaligned addresses go
  through the handler too. PCSX2 only logs a miss and reads zero, it raises
  nothing: the handler needs a console.
- DMA and RPC need the real address, not the mapped one.

**Not worth it, or not here:** packets built in the scratchpad (2.1: the
uncached window does that, and the scratchpad is full of better things);
precomputed visibility (the canyon draws 165 tiles); hidden pixels removed
before drawing (as far as we know the GS takes as long for a pixel it rejects).

## Suggested order (of the first list)

1. 0.1, then 1.1 (PGO) and 1.3 (ordering): the build does the work, no game code touched.
2. 2.4 (`restrict`), 3.4 (REGLIST), 5.1 (CLD), 5.2 (contexts): small, measurable in PCSX2.
3. 0.2 on a console, then the console-only memory items (2.1-2.3, 2.5).
4. The reworks (3.1, 3.2, 4.1, 5.5) as part of the ENGINE.md plan.

## Sources

1. SCEE, "Reaching for the Limits of PS2 Performance - How Far Have We Got?", 2003. https://retrocdn.net/images/8/81/HowFarHaveWeGot.pdf
2. "Hard-Tuning the PS2", Euro GDC 2002 (Beyond3D summary). https://forum.beyond3d.com/threads/hard-tuning-the-ps2-great-euro-gdc-2002-talk.1815
3. GCC manual, "Profiling and Test Coverage in Freestanding Environments". https://gcc.gnu.org/onlinedocs/gcc/Freestanding-Environments.html
4. K. Pettis, R. C. Hansen, "Profile Guided Code Positioning", PLDI 1990.
5. S. McFarling, "Program Optimization for Instruction Caches", ASPLOS III, 1989 (doi:10.1145/70082.68200).
6. W. W. Hwu, P. P. Chang, "Achieving High Instruction Cache Performance with an Optimizing Compiler", ISCA 1989.
7. G. Bain, "PS2 Programming Optimisations", SCEE, AGDC 2002.
8. ps2tek, DMAC (chain mode, MFIFO, D_CTRL). https://israpps.github.io/ps2tek/PS2/DMAC/MFIFO.html
9. ps2sdk packet2 types (normal, uncached, uncached accelerated, scratchpad). https://akuhak.github.io/ps2sdk-doxy/ee/group__packet2__types.html
10. C. Ericson, "Memory Optimization", GDC 2003 (Sony Santa Monica).
11. ps2tek, EE COP0 caches. https://israpps.github.io/ps2tek/PS2/EE/COP0Caches.html
12. T. M. Chilimbi, B. Davidson, J. R. Larus, "Cache-Conscious Structure Definition", PLDI 1999 (doi:10.1145/301618.301635).
13. glibc/newlib MIPS memcpy work (S. Ellcey, M. Kuvyrkov, 2012-2015): prefetching and unrolling. https://www.sourceware.org/ml/libc-ports/2012-09/msg00002.html
14. PCSX2 documentation, "Path 3 Masking / Geometry Syncing"; PCSX2 forum thread 24047.
15. ps2tek, VIF commands and UNPACK. https://israpps.github.io/ps2tek/PS2/VIF/Commands.html
16. M. Oka, M. Suzuoki, "Designing and Programming the Emotion Engine", IEEE Micro 1999; A. Kunimatsu et al., "Vector Unit Architecture for Emotion Synthesis", IEEE Micro 2000.
17. ps2tek, GIF data formats. https://israpps.github.io/ps2tek/PS2/GIF/Data_formats.html
18. PS2 Linux programming tutorials, "VCL" (Abertay). https://ps2-edu.tensioncore.com/old/vcl/vcl.html
19. OpenVCL. https://github.com/jsvennevid/openvcl
20. H. S. Fortuna, PS2 Linux programming, VU1 and PATH2 tutorials. https://ps2-edu.tensioncore.com/old/vu1_1/vu1_1.html
21. Beyond3D forum, PS2 eDRAM and multipass discussion. https://forum.beyond3d.com/goto/post?id=1956566
22. ps2tek, GS textures (TEX0 CLD field). https://israpps.github.io/ps2tek/PS2/GS/Textures.html
23. Linux PS2 GS register documentation (F. Noring, 2019). https://lore.kernel.org/all/25b6c975d334c0678ab3963d6c76584ed9471c35.1567326213.git.noring@nocrew.org/
24. ps2tek, GS special effects and optimizations. https://israpps.github.io/ps2tek/PS2/GS/sfx_and_optimizations.html
25. libretro, on PS2 field and frame rendering. https://www.libretro.com/?p=50686
26. "Special Effects" (PS2 GS paper). https://www.scribd.com/document/253570275/Special-Effects
27. jbit, "PS2 Graphics Synthesizer Fill Performance". https://jbit.net/PS2_Graphics_Synthesizer_Fill_Performance/
28. yuzu, "Fastmem Support" (what it is and saves). https://yuzu-mirror.github.io/entry/yuzu-fastmem ; for a PS1 emulator: https://wheremyfoodat.github.io/software-fastmem
29. F0bes, "Detecting a PS2 Emulator: Remapping ScratchpadRam". https://fobes.dev/ps2/detecting-emu-spr-mapping ; PCSX2's side: https://github.com/PCSX2/pcsx2/pull/11440
30. M. Panchenko et al., "BOLT: A Practical Binary Optimizer for Data Centers and Beyond", CGO 2019. https://arxiv.org/abs/1807.06735
31. D. Andreev, "Real-time frame rate up-conversion for video games", SIGGRAPH 2010 Talks. https://history.siggraph.org/?p=140952
32. J.-W. Roorda, "Optimal Software Pipelining using an SMT-Solver". https://arxiv.org/abs/2601.21842
33. I. Cantlay, "High-Speed, Off-Screen Particles", GPU Gems 3, chapter 23. https://developer.nvidia.com/gpugems/gpugems3/part-iv-image-effects/chapter-23-high-speed-screen-particles
