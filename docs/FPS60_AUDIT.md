# 60 fps: the audit

> **History.** The study before FRAME RATE 60 was made. What came of it: [ENGINE.md](ENGINE.md), "60 pictures
> from 30 steps".

Can AC3ext show 60 frames a second, by drawing an in-between frame between
the game's 30 Hz frames? This is what the game does each frame, what an
in-between frame would have to re-run and put back, what it would cost, and
what has to happen first. Measured December 2026 in PCSX2 (Mission 1, the
`dive` and `fire` test flights); the tools are in the debug build
(`docs/DEBUGGING.md`: `audit=`, `audit_frames=`).

**Outcome (23 Dec 2026): done.** With the emulated coprocessor, the packet
walk and the PS1's VRAM gone, both pictures of a tick take 12 ms of its 33
in the canyon and 19 in the dense city (PCSX2, no caches), and FRAME RATE 60
draws the picture between whole (`game/logic/smooth.c`,
`flight_between` in `game/logic/frame.c`). The first version turned the last
picture's world instead of drawing it; the ground then moved in 30 steps a
second under aircraft that moved in 60. What follows is the audit as it was
written, for its lists of what a draw pass touches.

## Verdict

Not yet. The design works (upstream AC3-decomp ships it on PC, and the
state it touches is small and known), but the EE has no room for it: in
combat it is already busy for about 92% of each 33 ms frame, and an
in-between frame costs about two thirds of a frame again. Interpolated
60 fps needs the per-frame EE cost roughly halved first; the two places that
can give it are the GPU list walk and the model and world draw passes (below).
A frame rate that switches between 60 and 30 with the load would judder
worse than a steady 30, so mid frames only "when there is room" is not
recommended either.

### Update: the VU work (December 2026)

The figures below come from the release profile's zone counters. A PC
sample (`PCPROF.CFG`, TEST_SCRIPT build without the SPU, VRAM and GS packet
checkers, Mission 1 `fire` flight at VIEW DISTANCE 2, PCSX2) gives a
different and better-founded split: the frame waits (`to_vblank`) were 33%
of EE time in combat, and the far land's mesh was the largest single cost
(far_mesh 13.7%, plus its corner lookups). With the far land on VU1 from
baked grids (`docs/ENHANCEMENTS.md`, Speed) it is under 0.5%, and the waits
are 51% of EE time. Profile builds had also been counting the GS packet
checker (~0.7 ms a field); they no longer run it. The next largest EE costs
in combat are now terrain variety's per-quad colours (`tv_quad`, `tv_factor`:
~9%), the far tiles' VU1 batches (`gsb_vu_far`, `far_terrain`: ~6.5%) and the
exact GTE for models (`gte_op_slow`: ~3%). Whether that is room enough for
in-between frames has to be measured again on a console: PCSX2 does not model
the EE's caches, memory bandwidth or the GS.

### Update: after the GTE and sound work (December 2026)

Same method (PC-sampled, `fire` flight, VIEW DISTANCE 2), after the far
land on VU1, terrain variety on VU0 and kept per tile, the VU tiles by
reference in one call each, the native GTE (one function per command word)
and the CD audio worked out only where the game reads it: the frame waits
are **~70% of EE time in combat** (33% before the VU work). The release
profile's zones, per field: draw passes 3.85 ms (6.1 before; world 1.95,
far land 0.80, models 1.08, effects 0.60), the GPU list walk 3.47 ms (4.0),
the tick 0.56 ms, the GTE 0.68 ms. The largest single EE costs left are the
far tiles' VU1 packets (`gsb_vu_far`, ~4.5%) and picking (`far_terrain`,
~3%), texture binding (~3%) and model lighting (`nc`, ~2%).

What that means for in-between frames: an in-between frame re-runs the draw
passes and the list walk, about 80% of the EE's busy time, so 60 frames a
second would take roughly 0.3 x (1 + 0.8) = ~55% of the EE in combat by
the PC sample, against ~100% when the verdict below was written. On the EE,
interpolated 60 fps now fits in PCSX2's model. What PCSX2 cannot say: the
EE's cache misses and memory bandwidth (which would raise all of these),
and the GS and VU1, whose work would double. The next step is a console
measurement of the current build; then the in-between frame itself
(upstream's design, below).

## The frame

`flight_phase_frame` (game/logic/frame.c), once per game frame (two fields):

| Step | What | EE, ms a frame (release profile, combat) |
| --- | --- | --- |
| `run_tick` | the game's logic: flight model, AI, weapons, effects | 1.6 |
| `flight_frame_view` | the camera: view update, then its matrices (world + 44, + 76) | 0.1 |
| `smooth_capture` | upstream's hook for in-between frames (inert here) | 0 |
| `draw_passes` | effects, trails, models, world, sky, HUD, messages, cockpit: builds the ordering table and packets | 10 |
| `phase_leave` | the phase's tail (pause menu, `world_frame`: the phase result) | small |
| `main_loop_step` | vertical blank wait, then `frame_present`: the GPU list is walked into GS packets | 11 (the walk) |

The logic does not scale with time: a tick is one fixed step (the phase's
tick function), so 60 fps cannot come from ticking twice as often; it has
to come from in-between frames.

EE load in the release profile (`prof:` lines, Mission 1): about 48% of the
time in calm flight, 90-93% while firing (game 900-930 ms a second, no
vertical blank waits). The debug build is slower (packet checker, frame log)
and is not for budgets.

## What an in-between frame re-runs

Upstream's design (AC3-decomp `engine/sim/game/smooth.cpp`): at capture
(after the tick and the view), read the poses; for an in-between frame,
blend the last two poses at t = 1/2 into RAM, recompute the view matrices,
run `draw_passes` and the phase's tail into the buffer not being shown,
draw it, then put everything back. Poses blended:

- the camera: position, angles, offset, look-at, relative position
  (view + 4, + 20, + 44, + 180, + 56) and the letterbox bars (world + 652);
- 64 bodies (entity slots: position + 8, angles + 24) and 32 weapons
  (G_WEAPONS + 200 + 164 i: + 28, + 44);
- 128 bullet segments, 64 trails (two pools), 448 effect motes;
- a cut (no blend) on camera mode, subject, target, director or shot
  changes, a jump of more than 768 units, or a jolt in the camera's motion.

## What the draw passes change

The audit snapshots guest RAM around each step of one frame and over 300
frames (firing, turning; `audit union`). Outside the two buffers' ordering
tables and packets (0x80171700-0x801781FF, 0x80191000-0x801979FF) and the
stack (0x801FE000 up), the view, the draw passes and the tail wrote, over
300 frames, 69,632 bytes in 256-byte blocks:

| Range | What |
| --- | --- |
| 0x800BCF00-0x800BD0FF | globals: effects (K_FX), weapons and trails pointers' neighbours |
| 0x800C5700-0x800C7BFF | globals: HUD and sound queue state |
| 0x800CBF00-0x800CBFFF | the random seed (K_RAND_SEED, 0x800CBF58: the sun's size jitter draws from it) |
| 0x8013FB00-0x8016ACFF | the world record and the entity heap: packet cursor, HUD offsets, per-entity draw state, hit list |

So an in-between frame must save and restore two regions, 0x800BC000-
0x800CC000 (64 KB) and 0x8013F000-0x80171000 (200 KB), rather than all 2 MB
as upstream does on PC: about 2-3 ms of EE copying, not 15. The debug build
should then check the rest of RAM is unchanged after each in-between frame.

Outside guest RAM, the game logic's own statics reached from the draw
passes are render caches only (terrain variety, far mesh, far terrain; the
far land's buffers are indexed by the display buffer, so an in-between frame
drawing into the other buffer leaves the real frame's alone). Side effects
that must be held back during an in-between frame: sound (`sound_play` and
the SPU calls behind it: HUD alerts are raised from the draw passes), CD,
pad and display environment calls (upstream's `DryHw`), and the zone
profile.

## The cost

An in-between frame = view + draw passes + tail + the list walk + the two
copies: about 10 + 11 + 3 = 24 ms in combat, 13-15 ms in calm flight, on
top of a frame that takes 30 ms in combat and 16 ms in calm flight. Only
calm flight fits in 33 ms, and only just.

## What has to come first

Halve the EE cost of a frame, from the biggest zones down:

1. The GPU list walk (`gpu-list` 5.5 ms a field in combat): the game's
   packets are built in PS1 format and then walked and turned into GS
   packets (`g-hook` 3.5, `g-exec` 1.9, `g-native` 1.1-1.4). Models and
   effects drawn straight into GS packets, as the terrain already is (VU1),
   would remove most of it.
2. The model pass (1.6 ms a field) and the world pass (2.3): their vertex
   transforms run as C GTE emulation (`gte` 1.3 ms a field, 940 calls).
   VU1 meshes (on the roadmap) move them off the EE.
3. Effects (1 ms a field while firing).

Then: the region copies, the sound hold, a mid present one field after the
real one (adding one field of latency: the in-between frame is shown first,
then the frame it leads to), and a debug check that RAM outside the two
regions is untouched.
