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
3. **Terrain on VU1, with materials**: what the measurements say the VU1
   path needs: no per-polygon EE work and no batch break per texture. The
   EE resolves each distinct texture/palette/kind of a tile once (texture
   cache slot, palette row) into a small material table of GS register
   values; VIF1 sends the tile's projected vertices and its polygon list
   straight from memory (DMA REF, no copy); VU1 does the backface test,
   depth range, depth cue, Z, fade, writes a register packet when the
   material index changes, and kicks. This is how the PS2 Ace Combats draw
   their meshes.
4. **Projection on VU1**: view-space vertices instead of projected ones, so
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
