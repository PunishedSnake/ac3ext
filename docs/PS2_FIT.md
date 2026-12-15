# What does not fit the PS2 (audit, December 2026)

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
   transformed each quad's four vertices one after another. Every
   dependent FMAC step waited its full 4 cycles.
   - **Done:** the four vertices are now interleaved, and the colour work
     fills the DIV unit's waits (about 209 → 118 cycles a quad by a static
     count, the same pictures).
   - **Plan:** the far-ring program (`vu1_far.vsm`) has the same shape and
     gets the same treatment next.

5. **Sound is mixed in software on the EE** (`platform/spu.c`): 24 ADPCM
   voices with Gaussian interpolation, ADSR and reverb. This is the PS1
   SPU's model, and SPU2 runs it in hardware. XA voices already go to SPU2
   as repacked ADPCM. The music and voices still pass through
   `xa_resample` (~1% of samples).
   - **Plan:** the SPU2 voice path of docs/PLATFORM.md.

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
