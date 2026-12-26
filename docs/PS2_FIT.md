# What does not fit the PS2 (audit, December 2026)

> **History.** An audit from the beginning of December 2026. Its findings are dealt with; the present state is in
> [ENGINE.md](ENGINE.md). Names here may no longer exist.

A pass over the runtime and the platform layer for work that is done the
PS1's way where the PS2 has a better tool. Each item says where the time
goes now, what the PS2 offers instead, and what is planned. Numbers come
from a PC-sampling profile (`PCPROF.CFG`, `PROF_NATIVE=1`) of a scripted
flight in PCSX2. PCSX2 does not time the EE exactly, so the shares are
rough. The ranking still holds.

## Profile of a flight (Mission 1, chase view, modern depth)

About two thirds of the samples are in `gsb_present` and `to_vblank`, which
means waiting for the next field. The frame's own work, by software zone
(ms per field):

| Zone | ms | What it is |
| --- | --- | --- |
| GPU list walk (`g-walk`, `gpu-list`) | 3.7 | decoding the game's PS1 ordering tables, GP0 by GP0 |
| world draw | 2.7 | models and effects into those tables |
| terrain | 2.3 | GTE projection plus polygon building (`t-project`, `t-polys`) |
| models | 1.8 | GTE transforms of aircraft and ground objects |
| `g-exec`, `g-hook` | 2.0, 1.2–1.6 | GS packet building for what the walk found |
| GTE | 1.2 | ~900 GTE operations a field, in C |

## Findings

1. **The game still talks to a PS1 GPU.** It builds GP0 packets in ordering
   tables in guest RAM, and the runtime walks them and turns them into GS
   packets: decode, state tracking, then encode. Terrain, the far rings and
   native polygons already skip this.
   - **PS2 way:** hand meshes to VU1 and let it build the GIF packets.
   - **Plan:** the model meshes of docs/ASSETS.md stage 2, in the builder.
     The game's own ordering then only decides what is drawn, not how.

2. **GTE in C for models.** Terrain uses the VU0 fast path
   (`gte_rtpt_group_fast`). Models go through the C GTE one operation at a
   time, including the slow path (`gte_op_slow`).
   - **PS2 way:** VU0 macro mode for whole vertex groups, or VU1 for whole
     meshes.
   - **Plan:** the VU1 meshes of item 1 take models off the GTE entirely.

3. **The VU1 triangle path is off** (`g_gs_vu1 = 0`, a development switch).
   The EE builds every triangle's GS packet, with VU1 idle.
   - **Done:** the triangle microprogram now runs two vertices a pass
     (about 57 → 38 cycles a vertex by a static count). Pictures are
     identical with the switch on and off.
   - **Plan:** check it on hardware, then turn it on.

4. **VU1 microcode written one vertex at a time.** The terrain program
   transformed each quad's four vertices one after another, and every
   dependent FMAC step waited its full 4 cycles.
   - **Done:** all three programs now run their vertices side by side.
   - **Terrain:** about 209 → 118 cycles a quad, by a static count.
   - **Triangles:** about 57 → 38 cycles a vertex.
   - **Far rings:** the vertex part goes from about 255 to 172 cycles a quad.
     This one is packed by `tools/vu_sched.py`, a dependency-aware list
     scheduler for straight-line VU code.
   - The pictures are identical for all three.

5. **Sound: correction.** This item first said the sound was mixed in
   software on the EE. That was wrong. The game's 24 voices already play
   on SPU2 core 0 (`platform/ps2/spu2.c`, through libsd), with CD audio
   streamed into its sound data input. The EE runs only the parts of the
   SPU model the game reads back (envelopes, key status, the decoded-output
   rings). Nothing is left to move here.

6. **PS1 VRAM is kept as an EE-side copy** (1 MB, 64×64 tiles with
   versions), and texture pages reach GS memory from it. The game reads
   VRAM back (StoreImage, MoveImage), so the copy has to stay.
   - **Not an issue:** uploads already go as native PSMT4, PSMT8 and
     PSMCT16 (the GS swizzles on transfer), and only changed tiles are sent.
   - **Next:** the texture pack (stage 1) now recognises 98% of the game's
     image loads by content. That is the hook for drawing replacements
     straight from the pack (stage 1b).

7. **Small costs found on the way.**
   - The texture pack's VRAM-write check ran over its whole table on every
     EE VRAM write, and every LoadImage band and copied row is one (1% of
     samples). It now rejects writes by a 64×64 tile mask first.
   - Busy-waits: `iop_delay_ms` and `mcSync(0)` appear only at start-up and
     in memory card operations, not in a mission frame.
   - Double precision (software on the EE) is used only to build tables at
     start-up (MDEC basis, SPU pitch). Per-frame code is float or fixed
     point.

## Not a problem

- **Movies:** decoded by the IPU (`platform/ps2/ipu.c`).
- **XA:** repacked for SPU2 by the builder.
- **Disc reads:** asynchronous through the IOP.
- **Display:** GS-native targets at 2x with the Z buffer. The PS1's
  ordering is kept only where the game relies on it.

## Free memory

Measured in PCSX2 on 26 December with a build that says so (test and debug builds log
`memory:` at every change of what the game is about and at every new low, and `loads:` for
every wait on the disc; `platform/ps2/glue.c`). The program and its fixed blocks take 21.8
of the 32 MB. Of the 10.2 MB behind them:

| | free | in one piece |
|---|---|---|
| Title, menus | 9.9 MB | 9.9 |
| The story's hangar, everything read ahead | 8.5 to 8.8 | 8.5 |
| Simulator's hangar with the Ace Combat 2 file | 5.7 | 5.7 |
| Mission 1 in flight | 7.2 | 6.5 to 7.0 |
| ... with wingmen in aircraft from the library | 7.0 | 3.6 |
| A map of our own, one tile set | 4.9 | 1.9 to 4.0 |

(A release has some 300 KB more, and in flight 2 MB more: a test build at 60 pictures keeps a
copy of the game's memory to compare with.) So nothing is short. What it can buy is time at
the disc, and there is less of that than it looks: with FAST LOADING a whole way from the
title through office and briefing into Mission 1 waits 4.6 s in eighteen pieces, none longer
than 0.8 s, from a disc image at PCSX2's speed. It waits:

- **once for each page's pack** (some 100 KB to 400 KB, all of them 3.6 MB). Most are read for
  the first time, and nothing kept from before can help there;
- **again for the same ones** at every way back: the menus share their picture memory, so the
  office's three packs are read after the account and after every mission. These are kept
  now: the **shelf** (`platform/ps2/disc.c`, `disc_shelf`), up to 2.5 MB of the records that went
  by last, as long as 3 MB stay free in one piece. The office comes back in 0.2 s instead of
  1.3. The game's own reading goes on as ever and finds a drive that has everything ready, so
  nothing comes *sooner than it can* (see below). A map of our own and another language empty it;
- **for a mission**: no longer. Its record and the aircraft's are read in the hangar
  (`logic/pantry.c`), so are the aircraft the wingmen have been given.

Not worth it: whatever was read in the last 0.9 to 7 MB, whole. In a session's 390 seeks only
nine went back to a place that would still have been there.

**A language's pieces** (27 December 2026). A translated disc is the Japanese one plus a
list of what differs, and that was some 3,000 places, most of one to four sectors: a radio
message's text at its beginning, and seven of every eight sectors of a translated film, the
eighth of which, its sound, was still DISC1.BIN's. A drive goes there and back again for each.
The first idea was a whole image for each language, 1.4 GB: with three of them the disc
image passes 4 GB, and the builder refuses that. What lies between two changes goes along
instead (`tools/ac3lib/delta.py`): the packs are one piece, each film is one, and a language
has 6 or 7 pieces and 152 to 219 MB. The disc comes out the same, sector by sector. A disc
image in PCSX2, title to Mission 1 with FAST LOADING: 203 fields of waiting before, 148 now.
What is carried along keeps its place in DISC1.BIN in a list at the file's end, because the
remastered music is looked up by it (`disc_base_lba`).

**Sooner than it can.** The original's loader has places that were only ever safe because a disc
is slow. The first shortcut found one: a mission unpacked on the picture after the hangar put
its haze palettes into the 16 lines under each picture, and the menus' larger picture was
cleared after that, lines and all; the ground was missing between the game's cut and the far
land. Now the loading screen's first six pictures come before any of it (`LOADING_CLEARED`),
and test builds stop with FATAL if those palettes are not what was put there. Whoever lets a
load finish early: keep the game's own steps, and only make the drive faster.
