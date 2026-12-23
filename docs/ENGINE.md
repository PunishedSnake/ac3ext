# The Re-Sublimation engine: where the renderer is going

The port started as the PS1 game's code in C with its GPU emulated on the GS:
the game builds PS1 GPU packets, links them into ordering tables, and the GS
backend parses them back. That works, but it is the wrong shape for a PS2
program. This document is the plan for replacing it, piece by piece, with a
renderer built the way the PS2 Ace Combat games and the best recent ports do
it.

## Lessons from other projects

- **Ace Combat 5 static recompilation** (sal063, also the author of
  AC3-decomp): the game's VU1 microprograms transform and light the models;
  the port rewrote them as native code and draws real meshes. What the native
  renderer does not cover yet (menus, hangar, some effects) still goes
  through the emulated path *into the same frame*. Its renderer is organised
  by **intent** (sky, sun, billboards, world triangles, 3D triangles, 2D):
  draws are captured at the level of what they mean, not as screen-space
  primitives, and each kind has its own renderer.
- **ProjectStonehenge** (AC04 native PC port, from a decompilation): game
  logic stays at the original rate; rendering is decoupled from it and
  **interpolated**, which is what allows 60 fps and above without touching
  the simulation.
- **Gran Turismo 4**: its "1080i" is a 640x540 picture shown 3x across by the
  CRTC (done here: VIDEO OUTPUT 1080I).
- **AC04/AC5 on the PS2** keep the EE for game logic: geometry goes to **VU1**
  as compact vertex data, and the VU1 program transforms it and builds the
  GS packets itself (XGKICK, PATH1).

## Where the time goes (PCSX2, flight, ms per video field)

| Work | ms |
|---|---|
| GS packet building on the EE (native lists 2.5, PS1 packets 2.7, state 1.0) | 6.7 |
| 3D world on the EE (terrain 2.5 of which polygons 1.2, far terrain 1.5) | 4.6 |
| Effects (building PS1 packets) | 1.4 |
| PS1 GTE operations | 1.05 |

The game runs at 30 fps, so a game frame has two fields of budget (33 ms);
these add up to about 27 ms of it.

## The plan

1. **One ordered GS stream through VIF1** *(done)*. Register writes and
   image transfers are VIF DIRECT segments (PATH2); VU1 batches are UNPACK +
   MSCAL and kick their own GS packets (PATH1). Order is kept: a DIRECT
   segment that follows a batch starts with FLUSH, and every segment ends
   with an EOP tag. (`runtime/src/gs/gs_core.c`, `gs_vu1.c`)
2. **VU1 microprogram framework** *(done)*: programs in
   `runtime/src/vu/*.vsm`, assembled with dvp-as and uploaded with MPG at
   boot. `vu1_tris` scales vertices into the target, computes Z and the
   perspective-correct S, T, Q, and kicks. Measured: with screen-space input
   it is no faster than the EE path (the EE still prepares every vertex), so
   it is off (`g_gs_vu1`) until step 3 gives it real work. Second version:
   the EE sends each vertex as the PS1's own words (colour, position,
   texture word, depth/Z/alpha/fraction: 5 words), VIF UNPACK expands them
   and VU1 does every conversion. Still not faster: per polygon the EE cost
   is in the polygon itself (bounds, fades, keys) and in state changes,
   which also cut VU1 batches to two or three polygons each.
2b. **State kept across ordering-table entries** *(done)*: 63% of the
   native lists' state setups were the first polygon of a list repeating
   the previous list's state; the last state is now kept while nothing else
   touched the GS state (an epoch bumped by every other setup, texture or
   palette change). 170 -> 119 setups per field.
3. **Terrain on VU1, with materials** *(done, far quads; replaced on 23
   December 2026: whole tiles go to VU1 from the map, `gs/gs_vu1_far.c`,
   and the program and files named here are gone)*:
   `runtime/src/vu/vu1_terrain.vsm`, `gs/gs_vu1_terrain.c`, the hooks in
   `gpu/gpu_hooks.c`. The terrain pass hands every far quad outside the
   fade band to `vu_terrain_quad`, which stores a 16-word record (its four
   vertices: x, y with the sub-pixel fraction, sz, ir0; its UVs, colours
   and a material index into a per-frame table of at most 8 texture page /
   palette / kind entries). VU1 does Z, Q and perspective ST, the GTE's depth
   cue (DPCS with vertex 0's ir0), and the GS packets, kicking a material's
   register packet (TEXCLUT, TEX0, ALPHA, ZBUF) when it changes.
   What it took:
   - the projected vertices live in the **scratchpad**, not RAM;
   - the game **rewrites the terrain's palette between ordering-table
     entries** (a palette per depth band, about every 91 entries), so the
     quads cannot all be drawn at once: they wait in their entries and,
     when the walk comes to an entry with anything else to draw, the ones
     at that entry and beyond go to VU1 in one call (the original order,
     batched over the stretches with nothing else in them);
   - tiles are tiny (1-4 far quads each, ~160 per frame): a per-tile vertex
     table upload cost more than it saved, hence vertices inside the
     record;
   - a VIF FLUSH ends the stream before every readback (`gsb_drain`): the
     last MSCAL returns at once, and turning the bus round while VU1 still
     kicks would cut it off.
   Result: ~300 far quads per field off the EE path, game time 1035 ->
   1011-1025 ms per 60 frames. The near (subdivided) terrain and the fade
   band still go the EE way.
3b. **Overheads found on the way** *(done)*: the per-node list hook was
   ~1.4 ms per field of bookkeeping (now set-once flags, one subtract per
   pool); the sky-strip copies that build the terrain's fog palettes forced
   a GS readback each (1.6 ms per field) because their 16-row source strips
   under each framebuffer share 64x64 dirty tiles with the picture: those
   rows now have their own dirty bits; empty entries of the world's table
   with no native work skip the hook (a bitmap test in the walk loop).
   1035 -> 971 ms per 60 frames, and 855 -> 797 after step 4's first part.
4. **Projection on VU1** *(started: the far terrain rings)*:
   `vu/vu1_far.vsm`, `gs/gs_vu1_far.c`, `ac3/far_vu.h`. The view-distance
   rings hand VU1 each tile's float model and its view-space origin; VU1
   transforms and projects the vertices in place (mode 0), then draws the
   quads (mode 1): drops back faces, vertices behind the near plane or off
   the GS range and quads wholly past the far end, computes the GTE depth
   cue from the quad's cue vertex, the fade alpha, Z and perspective ST.
   The EE only picks and sorts tiles: 3.0 ms -> 0.65 ms per frame while
   drawing 412 tiles at full reach instead of 190 at the 55% the time budget
   allowed; game time 971 -> 855 ms per 60 frames.
   Next the same for the game's own terrain and models: 
   VU1 also does the perspective divide at target resolution (exact sub-pixel
   positions without the fraction side channel). Models (lit, depth-cued)
   follow the same way; this is what AC5's VU1 renderer does.
5. **Intent API for the rest** (effects, sky, HUD): `r_billboard`, `r_sky`,
   `r_sprite`, `r_line`, with their own VU1 or EE emitters, replacing the PS1
   packets of those passes. The PS1 packet path stays for whatever is not
   converted yet, in the same frame.
6. **60 fps**: once every 3D pass is an intent in view or world space, the
   renderer can draw the same intents twice per game frame with an
   interpolated camera (and object transforms), keeping the logic at 30.

Each step is measured with the zone profiler (`PROF_NATIVE=1`) and checked
in PCSX2 before the next.
