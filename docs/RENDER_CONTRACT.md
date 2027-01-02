# The renderer contract

The stages S to AJ, what each became and what it gained: [RENDERER_ROADMAP.md](RENDERER_ROADMAP.md).
How the renderer works is in [ENGINE.md](ENGINE.md); these are the rules for changing it.

One renderer, many parts. The native PS2 renderer grew as separate projects
(far land, VU1 tiles, the projection, direct packets, strips, the texture page
directory ...). Each part was tested against the old path on its own, and the
bugs that followed came from parts meeting: a material limit one part
assumed and another exceeded, a depth bias meant for far geometry reaching
near geometry, a cache keyed by an address another part reused, fog
palettes changed by an extended draw distance. This document is the shared
ground. Read it before changing any part of the frame, and update it in the
same commit when a rule changes.

[Emotion Pool](EMOTION_POOL.md) owns the managed EE regions. A pending DMA
or replay reader must pin its storage through the existing completion
point. Only the owner can declare a cache entry disposable. Pressure
alone never invalidates a live pointer.

**Eviction (S).** The price of a slot may change the choice of a victim. It must
check all slots of every overlapping owner for pins and leave invalidation,
image teardown and world replay checks in the existing eviction path. The
historical counters never confer ownership.

**First builds (U, AJ).** What the map's ground needs near the start, and then what
draws had to do without, orders the first publications of the shared levels
within the warm-up budget. It never suppresses a draw. Finish an active job
before choosing another and keep ordinary refreshes in order.

**Terrain bounds (T, V).** The VU tile count fits in 16 bits. The other half
of that word is a model radius rounded outward, zero when unknown. Keep
the VIF payload unchanged. The radius covers the whole model including
split runs. A shared chain of levels may be left out only when the entire near
batch lies at positive depth and below 75% of the first LOD boundary.
Exclude clipping, missing bounds, excessive basis length, saturated K and
replacement slots. Preserve the base page and CLUT. Never memoize the
shortened binding. A later distant draw can need the complete chain.

**Clusters (V).** Tiles that share a table and a payload format go to VU1 in one call:
the extra tiles' origins, then a word for each (its quads, the address of its
first vertex), then a zero. Vertices and quads stay where they are and go by
REF. The first word is the first tile's quads, not the cluster's.

**Cells (W).** Tile coverage is reused for aligned cells only. Always evaluate
corners, patch limits, view order and morphs in place. Drop the table on any
grid edit. Occupancy is valid only for the same grid, map, revision and mesh
epoch, including reflection changes and undo. Skip only an empty group
up to its eight-column boundary. Preserve per-view projection and order.

**Hidden ground (X, AF).** `land_hide.h` leaves far tiles out before they are picked,
for each picture from its own camera. Only ground that opaque faces fill hides anything
(a tile, or its middle), counted at its lowest point, its far edge and the circle inside
it. A tile is asked for at its highest point, its near edge and the circle around it. What
hides lies nearer than `HIDE_DEPTH`, what is asked for begins behind it. So every rounding
keeps ground that could be seen. `render_dense.c` (`land_hides`) checks that with rays over
random land: run it after any change here, since a picture of one flight proves little.
Nothing else may use these columns to leave out a draw: they know nothing of models, water
or effects.

**Clouds (Z).** The first drawn puff establishes RGBAQ and Q=1.
Within one call the next puff can reuse the previous final color if
the open A+D tag and packet match and the full reservation fits without
splitting. CLAMP and PRIM leave RGBAQ intact. Re-establish it after a
split and never advance the reference for a skipped puff. Zero vertex alpha at
all four corners can skip the primitive only with modulated texture alpha
and the existing alpha test rejecting zero with KEEP. A large puff is an octagon
around what its texture shows: the corners cut off must be fully transparent.

**Materials and replay (AD, AG).** Trim equal outer qwords from dirty runs only for
valid resident physical slots. Start with full writes on invalidation. Keep
the constants prefix, VIF command count, live slot contents and packet bound.
Reset the shadow at world capture and when a different VU program clobbers it.

**Time (AA).** Scheduling and release stay on the main thread. A queued
flip, DMA completion and final GS use are distinct events. Work that fills the
wait for the blank gets half of what the last picture waited, between two
bounds, and never changes a game tick. Test builds take the steady amount.

**Who waits for the GS (AA).** In flight a flip is an entry of the VIF1 queue (`display_fb_queued`).
It needs the FINISH at the end of the picture before it (`gsb_flight_send`) and a blank
in which nothing was shown yet. What stands behind it in the queue starts after that, so nothing is
ever drawn on the picture that is seen. The EE is at most one picture further on: `gsb_flight_window(1)`
waits until the flip before has been shown. While a flip is queued, its FINISH is not anyone else's:
whoever clears `CSR`'s FINISH bit (`finish_frame`, a read-back) first lets the queue run dry or leaves the bit, and
resets `s_fenced`. Movies, menus, SCANLINES and debug builds wait as before. The
`flip_queue` test in `ps2_runtime_regression.py` runs all of it against a DMA, a GS and blanks that take their time.

**Who gives way when a picture is late (Emotion Clock).** Every start and end of the VIF1 channel is noted
(`s_load`), so each picture has the time its chain was at work. `gs_quality.h` decides from it, in `samples_shown`:

- the chain had work for three quarters of the picture's time: one step of EDGE SMOOTHING down, at once (4, 2, 1);
- it had not: the EE was late, fewer samples would not help, and they stay. FRAME RATE 60's picture between gives way
  (`display_room_between`), which is the EE's largest single piece of work;
- half a second of pictures with room for twice the work: one step up. A step that does not hold makes the next try wait longer.

Work of the EE's that can wait (the land's bake, map levels) takes its budget from `display_spare`: half of what the last
picture had to spare. New work of that kind asks there too. Test builds have none of this: what they draw must not depend
on time.

**Copies (AB, AC, AJ).** Keep authoritative page, palette and layout versions. A tile
kept aside must be clean. Traces record their losses, and hints stay hints.

## Rules for every change

1. **Name what you touch.** A commit that changes drawing lists the shared
   resources below that it reads or writes (`touches: depth, fog, order`).
   A change that touches two of them is reviewed against every other part
   that uses them, not only against its own old path.
2. **One source for each shared rule.** Where two paths must agree
   (projection and rounding, depth mapping, material limits, fog), both use
   the same function, table or constant. A second copy of a rule is a bug
   waiting for the copies to drift.
3. **Limits are loud.** Every cap, fallback and skipped item counts itself in
   a named counter that test builds log (the heartbeat in `main.c`). Nothing
   gives up silently.
4. **A trial has a switch, a proven path has none.** While a new path is on
   trial it is checked against the old one in test builds: run both, compare,
   log the count. Once it is proven the switch and the old half go together.
   The reference from then on is the older build.
5. **Pictures are compared exact.** `render_ab.py` against the reference
   must match in RAM, VRAM and every target. A difference is a finding,
   never "probably rounding": find its cause before accepting it.
6. **The hard scenes, all of them.** Before a stage is called done, every scene
   of the harness runs (turn, dive, fire, city, gorge, river, mesa), since a
   part that is fine over a city can lose a canyon's wall.

## Flight report delivery

At `6a82df9` the default console build never opens a log. The optional
`CONSOLE=1 RETAIL_LOG=1` build keeps the retail device search and enables
logging. On logged builds, buffer early lines until storage is ready.
Read-only media, failed initial or append opens, a failed size check,
short writes and close errors disable routine logging for this boot.
Do not retry failed sinks from heartbeats or skip game, sound or card
service. Fatal diagnostics can still reach serial. Reaching the normal
512 KiB file cap switches to serial only. Write permission is independent
of the read access required for the game data.

The manual logging build formats one snapshot at the original 600-field
boundary. After sound and card service on subsequent fields it sends at
most one queued group to serial and the file. The 12 KiB EE queue targets
192 bytes per group, allowing one longer line up to 511 bytes. The cap
bounds output volume, not device latency. Ordinary messages join a
pending report in order. Overflow rejects a whole message and counts it.
Fatal output bypasses the queue. An abrupt stop may lose the unsent tail.
The file size limit and early boot log still apply.

`heartbeat previous` reports queued bytes, groups, snapshot time and
maximum group send time for the previous interval plus cumulative queue
drops. Check for drops and the final report line before using a sample.
The script harness retains immediate output so a capture can end on the
reporting field. Console builds still suppress routine diagnostics.
Use `EXTRA=-DAC3_SYNC_LOG` for a synchronous manual control. No logging
work belongs in a VBlank or DMA interrupt, or in a renderer wait.

## Time: the game sees only its own clock

The game runs on a logical field clock (`game/platform/machine.c`): its
VSync calls advance it, root counters derive from it, and game state at a
field depends only on inputs. Anything that follows real EE time breaks
that, so it is listed here and pinned in test-script builds:

| Follows EE time | Why it exists | Test-script builds |
|---|---|---|
| Far reach (`far_terrain.c`, the scale) | keeps two fields a frame when tiles cost too much | full reach (`AC3_ADAPTIVE_REACH` restores) |
| CD catch-up (`gs_display.c` → `psx_cd_catch_up`) | voices and movie sound keep real time when the game falls more than six fields behind | off (`AC3_REALTIME_CD` restores) |
| SPU interpolation (`g_behind`) | linear instead of Gaussian when behind | unchanged: sound only, no game state |

A new time-adaptive feature gets a row here and the same treatment. Found in
December 2026: with both of the first two live, a faster build drew a
different distant city (a different reach) and, at full reach, reached a
different game state (different CD positions moved scripted events), so
A/B comparisons could not tell a real change from a speed change. With
them pinned, the whole native migration (`d1ac352` to `a6c7180`) matched
the reference exactly in the turn scene at 4x.

## Shared resources and their owners

**List lifetime.** A size change at a linked address preserves the old
table for existing links. Only the new generation accepts address lookups.
A failed resize leaves the previous range intact. A failed link returns
zero. Between pictures the renderer snapshots live record chains only when
requested, up to the item pool limit. An allocation failure skips just the
optional intermediate picture. See the cumulative `layers:` counters and
`tools/tests/render_walk.c`.

**Order.** The game's ordering tables decide painter's order, copy and blend
boundaries. Native producers hand their polygons over per ordering-table
entry (`display_native_poly`, indexed world buckets); the palette pass may
move a polygon across at most three disjoint neighbours inside one entry,
both ends fixed (`g_native_palette_pairs`). The tiles VU1 takes are drawn by
material table within their entry ([below](#material-tables-of-the-map)), and within a
table the fading ones first, the farthest level of the fade first
(`far_vu_order`). The sparse walker visits each near slot.
The tile cursor can advance only across a contiguous run of opaque slots.
Fading, local and blended tiles keep their slots. A fading run ends before
a solid run even in the same slot. A linked table is an ordered unit.
State changes, transfers, screen samples and depthless or blended draws
stop lookahead before their consumers. The barrier map is 512 bytes,
built after late edits for each world. No previous-camera threshold.
Self-copies and registered, reconstructible fog copies are exceptions.
A missing fog set leaves the cursor for the ordinary walk. Direct-colour
pages and masked draws cannot take part in palette moves.
`tools/tests/render_walk.c` draws one sparse list against the unbatched order.

Aircraft draw their additive engine flames in local entry zero, after the
hull polygons in that same entry (`engine_flames.c`, `dl_draw_table`).
They test the original per-corner Z without writing it. A hull face drawn
later could erase a closer flame. Heat haze keeps its rim-relative slot so
its screen copy sees the intended background. See `tools/tests/render_exhaust.c`.
Nothing else reorders.

**Draw properties.** Compute the material from the live opcode, page and
dependencies in `ac3/layers.h`. Direct and VU terrain draws use the same
four GS blend factors. A cutout can batch if it has physical depth.
A changing palette, target read, mask operation, blend, local ordering
constraint or fade stops lookahead. Solid terrain retains its Z write
even at the fading boundary. Full and quarter addition keep their position
relative to smoke, exhaust and screen copies. Sky, HUD and transitions
without world depth stay ordered. Never classify by scanning image pixels.

**Clipped layers.** Project the four strip corners once. A
blended triangle can reuse the last fan at the same strip position on a
byte match of all clip inputs. Only a constant tint is factored out and
restored after the cut. Bind, GS state, texture scale, entry depth and
submission still run for every draw. There are two fixed entries, no
references to asset memory or GS targets. Zero hits provide no evidence
of savings on a particular route.

**Layer rules.** All of them are built in. The final GS depth plane is
clipped, including the standing-object correction, while texture Q stays
separate. Model quads average unsigned projected SZ before the model scale is
applied. The four spray sprite families take a single projected depth (adjusted
for doubled close coordinates) instead of the entry estimate. They keep the same
affine UVs, draw order, colour, blend mode and no-write Z test. This excludes
the HUD and screen textures. A missing centre falls back to the slot. No
simulation depth or image format changes.

Distant aircraft wingtip lines carry two SZ values and two model scales.
In the world pass, project both into GS depth like the nearby ribbons.
Clip depth with position and colour. Test without writing depth. Leave
ordinary lines (including the HUD and grid) ordered. A missing endpoint
or disabled world depth uses the original ordered draw.

`tools/tests/harness/render_ab.py` rejects a run whose counters show a dropped
link, record, native polygon or tile, a full model list or a local fallback,
before it compares RAM, VRAM and the set of target files.

**Depth.** One rule from the game's Z to GS Z for everything in the world,
`min(Z_A + Z_B / SZ, Z_C / SZ)` (`gs_depth.h`, `zval_sz`): the EE's polygons
call it, the ground's VU1 programs compute the same min from the constants
`gs_vu1_far.c` hands them (c9, c11). Both halves or neither: with the first
one missing on VU1, all ground nearer than 2,048 stood at the very front, before
the player's aircraft (`tools/tests/vu_depth.py` runs the programs' own
instructions against the rule). Ground stops at `Z_GROUND`, just short of the
front. The two halves are two straight lines over 1/SZ, and the GS draws one
from corner to corner: a polygon with corners on both sides of `Z_MEET` lies
too deep in between. So the ground's are cut there by VU1 (`vu1_clip.vsm`, for
the tiles `across_meet` finds); who draws other large polygons near the camera
has to do the same. A model's corners bring their depths as the model has them, 2^`zs` times
the terrain's (`NativePoly.zs`, `GsPoly.zs`): nobody rounds them down to the
terrain's units on the way. The backdrop bias applies to the far
backdrop only (`gs_vu1_far.c`); near geometry gets none but for one kind: what stands on
the ground (`ZS_STANDS`, `zval_model`) is two steps of the buffer nearer, because a tile may
have a face in the same place (a carrier's deck lay in its tile's, and the tile's black
came through). A path that
needs its own Z rule documents it here first. There is one precision, PSMCT16
with PSMZ16 (`T_PSM`, `Z_PSM`), and nobody writes a format down by hand. The world's test comes out
as GREATER, not GREATER OR EQUAL (`ztest_bits`): of two surfaces at one depth
the first drawn stays. `gsb_set_world_z` only gates world testing. It adds no bias.

**The picture that is drawn into** is `picture_buffer()`: line 0 or line 256 of
the PS1's video memory. It is not the number of the buffer the game builds its
lists in (`G_SCENE + 4`): with two views a tick both halves go into one picture,
each from a buffer of its own (`split.c`). A draw area or offset that is worked
out by hand takes the first; an ordering table or a packet arena the second.
The drawing environment's own area is a half's while `g_half` is set. The HUD's
draw area is all of the picture even then: it is made smaller afterwards, about
the picture's upper or lower line, and cut where the half ends
(`gpu_hud_squeeze`, `*part` 2).

**The picture between two ticks** has angles half-way between the two, the
short way round (`smooth.c`): an angle at the seam, +180 and -180 degrees of
the same attitude, once gave an average of 0, and an aircraft seen from
straight ahead or from above stood the other way for one picture. Whoever mixes
angles takes the difference first and wraps it.

**The canvas** (`runtime/include/canvas.h`, `gs_canvas.c`) is a page of its own over
the finished world: runs of triangles, sprites and lines in 640 x 480 points, three
pages of letters, sixteen small pictures. It is the last thing in a
picture (after bloom, smear and photo looks, `gs_post_world`), in GS context 2, with no
depth. It borrows `XYOFFSET_2` (its middle is 2,048, for what is left of the page or
above it) and gives it back as 0, sets `ALPHA_2`, `TEX1_2`, `TEXA` and forgets the
kept ones, and takes its textures from the slots all pictures share (keys `TP_SLOT`).
A screen without a world asks for it itself (`gpu_canvas_now`, the first screen).
Who fills it keeps two pages and hands one over when it is whole (`g_canvas`); its
memory is freed after `display_retire_geometry`.

**Lumps of cloud** (`GR_PUFFS`, `gs_clouds.c`) are the one kind of record that is mixed
in by its texels' own alpha. They go through `apply_state` for the target, then set
`TEX0_2`, `TEX1_2`, `CLAMP_2`, `ALPHA_2`, `TEST_2`, `PABE` and `DTHE` through their
shadows and move `s_state_epoch` on, so whoever comes next sets up its own again. Their
picture and its palette lie in one of the slots (key `TP_SLOT`, `CLOUDS_ID`). They test
the depth and never write it. A record has four corners of its own (`GsPuff`: a place, a
colour and a texel each), cut to what the GS can be given by who makes it (clouds.c).

**Between the missions a 16:9 picture's target lies one page further right** in its
buffer (`s_beside`, `shown_fb`, gs_display.c), black before and after it. Who reads a
target by its address (a dump, a screenshot, the canvas) asks `shown_fb`.

**What is looked up once for a batch is read when it is looked up.** The small
tables beside the renderer (`s_vuf_kept`: a material's page and levels) have a
few places a key; a second lookup of the same batch may take the first one's.
A wall had its neighbour's texture for a picture that way
(`tools/tests/host_gs/materials.py`).

**Sets of materials that are kept (`VufHead`, gs_vu1_far.c).** The finished quadwords of
a batch's materials stand over any number of pictures, as long as `s_page_epoch` does. So
whoever moves, replaces or gives away something in the texture area counts that epoch up
(all of today's do); whoever adds something a material depends on puts it in the key
(`vuf_head_is`). Palettes are asked for at every use. A picture's first use of a set says
what a look-up would have said: its slots, pages and levels are of this picture
(`vuf_head_touch`). EDGE SMOOTHING's replay and the choice of a victim go by that. Only
sets with all their levels are kept, or one that was made too early would stay blurred
or sharp. `materials.py` draws every kept set a second time without them and compares.

**One ground for both pictures of a tick (`g_ground`, far_terrain.c).** With FRAME RATE 60
the picture between is made first, and the tick's own camera is known by then
(`g_tick_view`). The picture between picks the tiles that either camera sees and works out
both sets of places; the tick's own takes the lists as they are. So:

- what is decided once holds for both cameras: whole or cut, faded or not, where a tile
  changes from the near program's depth to the far one's. The one thing that is the
  picture between's alone is the palette band of a near tile's quads (half a tick's flight);
- the lists are only taken if everything they came from is the same (`GroundKey`: camera,
  map, models, settings, haze, bands). Whoever adds something that chooses or changes
  tiles adds it there;
- the lists live in arenas of their own (`GROUND_ARENA`, two, in turn by list and not by
  picture buffer). `display_begin_ground` waits until nothing reads the older one;
- a tile's place for the other camera is exact, to the word, with what that camera would
  have worked out alone (`render_dense.c`, `two_cameras`).
- the far land and its cliffs go the same way (`far_mesh`, `far_mesh_again`): the rows take
  what either camera sees, a cliff's face stays if either sees it from in front, and for the
  second picture only the places move by the way between the cameras. They move where they
  lie, since a picture's table has been drawn before the next one's is made: whoever defers
  the walk over the table copies them first;
- a picture that cannot take the lists and makes its own begins a new arena first.

**What the GS can be given.** A vertex register holds 4096 texels with the
window's offset (2048) in the middle, and what goes past its end comes in at
the other side: a line to a point 600 texels left of the screen ended on the
right. The PS1 leaves out what is wider than 1023 or higher than 511 instead.
So nobody hands the GS a corner past its reach (`txx_far`, `txy_far`,
gs_core.c): lines and polygons that have one are cut at the edge first
(`gs_cut.c`), whichever path they come by. And who builds a polygon that can
get larger than the PS1's limit near the camera (a trail) cuts it in the game's
own list (`trail_piece`, trails_draw.c), or it is left out for that picture.
Whether a piece is in the picture is asked of the piece, not of its ends: with
both ends outside it may cross all of it (`crosses`).

**Where the picture lies.** A television shows 448 of 480 interlaced lines (224 of
240), from line 50 (25) on. The game has 480, so they begin at 34 (17):
`ntsc_top`. A dump of the GS's target does not show this; begun at 50 the target
was whole and the HUD's lower edge was off the screen. Look at the emulator's
window as well before calling a picture right. HUD SIZE and 16:9 squeeze the HUD in
`sqx`/`sqy` (gs_texcache.c), clip rectangles with it; what marks a place in the
world is projected that much farther out first (`draw_passes`).

**The picture on the screen.** The game's two framebuffers are the GS's two
targets and a flip shows one of them; ask `s_hr[t].fbp`, never compute it from
t. With FRAME RATE 60 a tick of a flight is two pictures, one in either
target: `flight_between` (`game/logic/frame.c`) puts everything half-way
(`smooth.c`), runs the draw passes and shows the result, puts the game's RAM
back and opens the tick's own picture. So the draw passes run twice a tick,
once with other values:

- what a draw pass writes to the game's RAM lies in one of the regions
  `smooth.c` keeps, or the second run finds it changed. The same goes for
  what the tick asks for once and a pass takes back when it has drawn it
  (the sky's word at 1480 of the effects);
- the game does some of its logic in the draw passes: the missiles' seeker
  and lock, the counters that start a mission's script when an enemy has been
  in sight long enough, warnings and their sounds, radio calls. All that
  belongs to the tick's own picture. The picture between only shows it
  (`g_smooth_now`: `hud_update`, `sound_play`, `radio_call`). The same goes
  for a picture from another place: `hud_update` works from the pilot's own
  view, not the missile camera's (`missile_cam_aside`);
- a cache of the renderer's or of the passes' is keyed by what it holds,
  not by the tick;
- what a tick draws itself, before the passes, is linked into both pictures
  (`display_tick_noted`, `display_tick_again`). Its records may name lines
  of the buffer it was meant for (a cutscene's bars: draw area, copies,
  fills), so they move by 256 lines with it. What it draws after the passes
  leaves the next tick without a picture between (`g_tail_drew`);
- what is linked into both may name the picture before as its texture (the virus alert's zoom, `fade_overlay`). The
  second picture is in the other buffer, so `display_tick_again` turns such a
  page to the other one (`other_page`), in a polygon's words and in a page
  word of its own. Without that every other frame samples itself: it flickers.

`flight_compare.py --between` tests all three: game RAM and the ticks' own
pictures stay the same with pictures between, and a tick drawn twice gives
the same picture twice. It only sees what its RAM images lead to. A test build
looks at every picture between of a real run: `between check:` in the log names
each word of the game's RAM that was not put back.

**A world that is drawn in bands.** With EDGE SMOOTHING the screen is drawn in two
(2X) or four (4X) bands of whole GS pages, one after the other. The packets between `gsb_world_begin`
(gpu.c) and the HUD's entry are queued once a band (`gs_samples.c`), and every primitive in them is given to
the GS once a sample, each time at another place: a *place* is a packet with XYOFFSET, SCISSOR and FRAME
(`s_world.place` quadwords; of context 1 too if GROUND DETAIL draws with it). The samples of a band lie under one another in W and in the one depth
buffer; then they are averaged into the picture. The last sample is drawn into the picture itself, if
`s_world.direct`: its rows there are the band's own, and nobody else may have those in the depth buffer (`sample_slot`).
So, in the world:

- a packet may lean only on what the same world set before it: a new register
  shadow, or a new note of what VU1's memory holds, is forgotten in
  `gsb_world_begin` with the others;
- a VU1 program kicks what it made once a place: the loop begins at `VU_PLACES` + 1, finds each next place by the
  address in the tag of the one before (bits 32 to 45, which the GIF does not read), and ends at the address in `VU_PLACES`.x. Outside a kept world there is one, empty place (`places_none`). Five programs, one rule:
  a new one has the same loop;
- a call to VU1 names the bands it can reach (`gs_bands.h`), and is over after seven instructions in the others.
  The word may name a band too many, never one too few: `BANDS_ALL` where nothing is known. `screen_bands` in
  ps2_runtime_regression.py tries the boxes at random;
- what the EE gives the GS itself (sprites, lines, clouds, polygons) is read once a sample, by reference.
  Such a piece has to bring all the state its primitives need, so whoever draws that way calls
  `draw_begin()` **before** it looks at any state shadow;
- XYOFFSET, SCISSOR and FRAME are the places' and the world's: only `hires_bind` writes them, and `world_frame`
  where a mask is wanted (it notes where, since a world that cannot be repeated goes to the picture itself). With `s_world.direct` every
  place brings FRAME, so nothing in the world may mask colours by it: what writes depth alone fails the alpha test (`gsb_z_frame`).
  Another draw area inside the world (a scene between bars) has places of its own (`world_view`), three a world;
- the picture so far is in no one place. Who wants to read it as a texture asks for each sample's own
  (`world_screen`: the engines' heat haze) in context 1, or gives the bands up (`world_spoilt(SPOILT_VIEW)`);
- in an emulator (`s_world.turns`) there are no bands: each sample is the whole picture, drawn in W (the last of two in the picture), by
  the same packets with one place instead of two or four. So nothing may count on W holding all samples, on the picture being
  untouched before the last turn (with four it holds the average so far), or on a band's rows; ask `s_world.places` how often a packet goes to the GS;
- a world in which nothing was drawn is no world: it is dropped, and the picture stays as it was (`s_world.drawn`, set by `hires_bind`);
- a texture that is a picture (W, a target) is named in TEX0 by the page where that picture begins, never by one further
  down: move the sprite or its coordinates instead. PCSX2's hardware renderers find nothing at the other page (test `average`);
- whoever overwrites a texture, a palette or a row of the VRAM image in GS
  memory calls `world_reuses` or `world_spoilt` (gs_core.c), or the second
  band reads the new one from the start. What there is of the world is then drawn once, without smoothing;
- what a packet reads in place stays as it is until the last band has gone
  (`s_ref_seq`, by arena);
- once `world_end` has run, `PLACES` is the next world's: nothing may open a piece of packet before the world is over
  (`gsb_world_again`). A piece with the other world's count of quadwords stops the GIF for good; split screen has two
  kinds of places, and hung there;
- each band's places are worked out when the world begins (`s_moves`, twice: one world may still be
  drawn while the EE writes the next) and copied to where packets and VU1 read them by the interrupt that
  starts the band's first packet (`world_move`), past the cache.

`flight_passes.py` tests it: every band and sample the whole picture in one place, everything drawn compared
with all it depends on, and every piece read again with its first time.

**Projection and rounding.** Everything the EE projects goes through one
place, `geom_project` and `geom_project3` (`game/logic/geom.h`,
`game/platform/geom.c`), and one state, `geom` (rotation, move, plane,
centre, haze). They give what the PS1's coprocessor gave, to the bit
(`tools/tests/geom.c`), and with it the place inside the pixel (`Spot.ex`,
`ey`: 4096ths). Whole streams of vertices go to VU0 (`points.c`), tiles to
VU1: a sixteenth or two of a pixel beside it, so neighbours that share an
edge belong to one path. The ground near the camera is VU1's alone.

Whoever changes `geom` for a drawing of its own puts the view back
(`geom_view_at`). In 16:9 the X of every projection is squeezed about the
middle (`g_view_squeeze`): a shape turned about a projected point is
projected about the middle first and moved to the point after, or it lands
beside it (`sun_flare`).

**Fog and palettes.** The game uploads each depth band's fog palettes and
sets the far colour (FC) per frame. The extended distance moves the haze
out (`frame_draw.c`) and fades far tiles over the last quarter of their
reach. Caches built from palettes key on a palette generation, not on the
first palette seen (audit item 16).

The copies themselves are noted, not made (`gs_fogpal.c`; 262144 makes
them): the 64 rows at VRAM (320, 256) stand for one of 16 sets, and
`clut_ref` hands out that set's own address. The even sets lie in the GS's
VRAM image, the odd ones in rows 32 to 63 of the palette area. Blinking
lights are single pixels on top, kept a row at a time. Whoever reads or
writes the place in another way (`fogpal_read`, `fogpal_written`,
`fogpal_real`) makes the rows real first: a new path to VRAM has to ask.

**An open image transfer.** Between `image_begin` and its last qword nothing
else may go into the packet: the GIF takes whatever follows for the picture's
data and then waits for ever for an end. Reading PS1 VRAM can write (a cached
tile, a readback, the fog's rows made real), so a loader names what it is
going to copy with `vram_prefetch` first. The test build stops with "an image
transfer was cut" at the first one that is not whole.

**Textures and VRAM.** PS1 VRAM is the game's texture and palette store and
lives in GS memory (docs/VRAM_FREE.md); the game reads it back (palette
fades, menu palette save and restore, briefing and hangar captures, the
radar it composes in VRAM). The page directory (`g_page_directory`) indexes
canonical pages; replacements (`texpack.c`) share the heap. Terrain page
mip levels (`page_mips`, gs_imgcache.c) are made by one rule, `mip_down` in
`gs_mip.h`; `mip_down4` is the same rule by table and is checked against it.
Cached results are keyed by everything they are made from: levels carry the
page's version and a hash of the palette's colours (not the palette's
position: the fog bands copy other colours into the same place). A cache
that cannot make or keep what it is asked for counts it (`drawn without
levels`): a full cache must never quietly change what is drawn.
The port's own menu pages keep the letters and corners they are drawn with in
one page of the image, (640, 256), which the options, the simulator and its
mission list have no use for (`logic/menu_kit.c`). A row of marks in it tells
whether something else was loaded over it since; whoever wants another page
for pictures of the port's puts it on record here.

**Pages that are not in the PS1's video memory.** A map of our own
(docs/MAP_FORMAT.md) has its pages, their levels and its palettes in the EE's
memory (`g_tile_pages`, tile_pages.h). A polygon says so in its page word
(`TILE_PAGE`), and whoever turns a page or a palette word into something asks
`tile_page_named` first: the batches of the ground (`vuf_batch`, `own`), the
colours of far cells (`display_texel`, `display_index4`, `display_palette` with
`TILE_PALETTE`), TERRAIN VARIETY. They take slots of the same 41 as every
other picture (`texture_slot_free`), keyed by `tp_slot`, and `version` moves when a
page is another. The fog's shades of a set are one picture, so the shade is a
place in it (`s_fp_band`), not a palette that is copied. Mip levels come with the
page and take no part in the budget for making them.

Aircraft that no pack of the mission has (the wingmen's, `logic/wing_planes.c`) have pages of
the same kind (`g_unit_pages`), but for models: `UNIT_PAGE` | the page's number in the page
word, a place in the list of palettes in the palette word. `gpu_set_texpage` turns that into
a depth of its own (`UNIT_DEPTH`), `apply_state` binds the slot, the palette goes by its
colours like every other (`up_clut`). No levels, no replacement pictures, no shades: a model's
haze is in the colours of its corners. A page's `version` moves when what is on it changes.
The last two of the eight pages, and palettes 64 to 79 of the 128, are the players' own, when they fly
an ace's aircraft (`logic/skins.c`); `wing_planes.c` hands out the others.

**VU0 and the scratchpad.** VU0 is used in macro mode only, and nobody's registers outlive his own piece of assembler:
load what you need. A test build works out the bands on the FPU as well and counts differences (log: `bands on VU0`).
The terrain walk's part of the scratchpad (0400-24FF) is free outside the walk, and `block_copy` goes through it.

**VU memory and microprograms.** `vu1_tris` row 2 is (su, sv, 16, 16384):
S and T per texel are per batch (`gsb_vu_open`), a PS1 page 1/256, a cached
image its own size. Micro memory: tris 0, far 512,
mesh 1024, land 1152, clip 1288 to 1923 of 2048 (`gs_vu1.c`). Data
memory is 1024 qwords; each `.vsm` header lists its layout. All keep off 949 to 969 (the samples' places)
and 1022, 1023 (the picture's bounds, or the band's). The loops of
`vu1_mesh.vsm`, `vu1_land.vsm` and `vu1_far.vsm` are generated: change the operations in the
comments and run `tools/vu_loop.py` over the file (selftest.py compares), then
`tools/tests/vu_compare.py` against the version before. Overlapped loops store
records of rubbish in front of the first real one: two in the first two programs, three in
`vu1_far`, where they fall on the last material (138 to 140) and it puts that back.
Of two writes to one register in one cycle the hardware keeps the upper instruction's. `vu1_mesh.vsm` takes whole-number positions: a map's baked cliffs
(`FlQuad`) are 16-bit corners about their tile, and the VIF adds the tile's
place while it unpacks them (`far_patch_runs`: STROW, STMOD 1). STMOD goes
back to 0 after the last run: every other UNPACK relies on it.

`vu1_clip.vsm` draws the terrain tiles that reach behind the camera or past
the GS's coordinates. It takes
the same input as `vu1_far.vsm` and places a corner with the same operations
in the same order, so an edge between tiles of the two is the same to the
bit: a change to one program's projection is a change to both. It does not
fade; its corners have alpha FFh.

A batch that mixes fading and whole tiles blends all of it (`s_vuf_blend`):
one material table, and a whole tile covers with 127/128. The material limit per tile call is one constant
shared by the producer (`far_terrain.c`) and the VU code; a tile over it
takes the overflow path and counts itself.

Near terrain may use the same local material runs as far terrain. A
palette split requires new local IDs in owned storage. Two near slices
sharing a vertex pointer and length can use different material tables.
Batch them only after comparing every referenced key and opcode. Local
IDs may extend the table in order, never renumber an earlier entry. A
group needs the same packing and either all fade, none, or a batch that blends. With wide groups, extra
origins carry their own integer vertex count in W. Only the first W
is fade. REF destinations and quad bases use prefix sums. Rebase the
four vertex indices and the cue index together. Grouped vertices occupy
[141,350) and each group emits at most 24 quads, or 12 with detail.

Sparse VIF uploads preserve the VU addresses of active materials. With
delta uploads, compare all eight final qwords of each active physical
slot after page pinning and palette resolution. Holes retain their prior
contents. CLUT loads still execute on the GS. Invalidate the slot shadow
when another program owns VU data. `s_far_material_qw` is zero on reset,
positive for the prefix path and -1 for the delta path.

**Ground detail.** Only reuse the twelve context 1 writes for an identical
framebuffer, offset, scissor, Z buffer, texture block and LOD bias. A W
blit, new picture or texture heap reset invalidates that state. Heap
resets also invalidate the uploaded texture. Any future context 1 writer
must invalidate the state. Skip a multiply strip only when the rounded
trailing mips have A=128, every vertex clears the conservative depth
threshold and a dithered 16-bit write cannot change the result. Always
draw the base geometry.

**DMA and packets.** Five packet buffers of 16,384 quadwords (three for the queue, two more
to keep a world for EDGE SMOOTHING); the end of one starts the next
from VIF1's interrupt, and the vertical blank's interrupt shows a finished
picture (`gs_core.c`, `flip_now`; 65536: one at a time, each waited for). A
packet is only ever written, never read back: it may lie in the uncached
accelerated window (`packet_window`; 8388608: always through the cache).
Work out what is compared or reused in ordinary memory and copy it in.

**The scratchpad.** Map in `ac3/scratchpad.h`: the PlayStation's 1 KB, the
terrain walk's lists, then all small data (`-G8`: variables and constants of
up to 8 bytes) and the tables marked `AC3_HOT`. No DMA channel and no RPC may
be handed the address of such a variable. The link stops when they do not
fit.

**DMA lifetimes.** REF data starts on 16 bytes, is read in whole qwords and
is written back from the data cache before the send
(`display_far_written`, `gsb_ref_written`). Data a chain may still read is
not overwritten (double buffers, the `used` stamp in far_terrain.c). A map
change bumps `g_map_generation`; every cache keyed by guest addresses
checks it (decoded tiles, baked mesh, terrain variety).

Each near or far multi-quad payload holds 2,048 quads in four-quad
cells. Spans are aligned powers of two up to 16 cells, so the pin mask
fits one word. Check every tag in a span after smaller replacements.
Only immutable matches may share near data pinned by either list. Far
payloads, including single-quad lines, belong to their arena. A conflict
takes the existing copy path. Record tail attempts and copied quads
separately.

**What the game reads.** Game logic (flight model, raycasts, replays,
player) reads projections and must stay bit-exact: `geom_project`, never
VU0's. vf20-vf28 hold the view within one stream call of `points.c` only.

A lighting cache epoch covers one native Lit list under one set of lights
(`model_lights_forget`).

**Types.** Shared code uses `u8/u16/u32/s32` (`uint32_t` is `unsigned long`
on the EE: pointers to it and to `u32` do not mix). Host tests build the
same files; type sizes are asserted where host and EE could differ.

### Adaptive Pages

Whole pages, with selected 128×128 regions of them where pages keep being
evicted. Terrain always uses whole pages. Only selected materials defer the
ordinary page lookup.

* `gs_adaptive.h` tracks 64 indexed page identities. Once evictions start,
  check every vertex against the first quadrant's one-texel inset
  (1..126 or 129..254 per axis), including later draws. Admit a single
  quadrant after three stable observations, evictions in two observed
  pictures and a pressure score of at least three. Each picture with an
  eligible eviction adds one to the score up to eight, quiet pictures
  subtract one down to zero. A resident full page finishes its lifetime.
* `gs_adaptive_bind.h` permits two allocation attempts per picture. Prefer
  free subranges, vacant slots, cold same-size compact entries and finally
  idle single pages. Skip material pins. Never displace live mip blocks.
  A 4-bit quarter costs 32 GS blocks, an 8-bit quarter 64. Terrain, fast
  world quads and unmeasured native streams retain whole pages. Framebuffer
  and replacement bindings keep precedence.
* Check both source tile generations and GS ownership, the record
  generation, origin, size and depth. Keep ordinary CLUT changes and the
  existing image coordinate transform. A bad fit, change or allocation
  failure uses Pages immediately and holds off retries for 12 pictures.
  A valid hit can survive falling pressure. Current-picture compact draws
  stamp the image record so retiring it invalidates a captured world.
* The ordinary flight heartbeat counts compact uploads, bytes, reuses,
  and holds due to low pressure, quota, a full hit or lack of room.
  Cache resets preserve these interval totals.
  Scripted builds check compact source coordinates and ownership.
  Any mismatch logs a GS check and selects the full page. Zero
  loads and hits exercise only the full-page path.

## Testing

There are no renderer switches. What was proven on trial is built in since
1 January 2027, and the trial's other half is gone: `texcache`, `native_batch`,
`render_batch`, `render_recovery`, `layer_rules`, `emotion_pool`,
`renderer_stages` and `renderer_policy` in an old `AC3EXT.CFG` are ignored. The
reference for a comparison is an older build, not a setting. `render_ab.py`
gives builds from before that day the values that are built in now (`RETIRED`).

- `tools/tests/harness/render_ab.py BASE CAND OUT` (both TEST_SCRIPT builds)
  with VIEW DISTANCE extended and `--distance normal`. An exact match is
  expected, or an explanation of every pixel: a piece of canyon wall that went
  missing on 1 January 2027 was first taken for a harmless change of order.
  Look where the differences lie, not only how many there are.
- Check real path counters even when the file comparison passes.
- Frame time: `tools/tests/flight_cost.py` for the EE, `harness/gs_cost.py` for
  the GS, and the console. PCSX2 times neither.

### The picture's tables

`runtime/src/gpu/draw_tables.c` (what is linked) and `draw_list.c` (drawing
it), the producers' side `game/logic/draw.h`. A picture consists of tables:
the screen's own of 3 entries, the flight's world of 4,096, an aircraft's of
39, the menus' of 1 to 256. The game computes an entry's place as on the PS1
(table + 4 * n), and that address is only its name: nothing is written there.
An entry holds items, the newest drawn first:

- **Records** (`ac3/gs_rec.h`): the primitives of one link, typed values in
  EE memory. A producer opens a run, adds to it and links it (`dr_link`).
- **Another table**, drawn whole at its place (`display_link_table`).

There are no PS1 packets any more, in menus either: `logic/screen_draw.h` is
what the menus' screens draw with (one record at an entry, and the shapes and
commands their data describes).

Rules:

- Order is where a run is linked, not where it is built. Two runs on one
  entry: the later is drawn first. Within a run, in the order added.
- A picture's tables, items and records are gone when the next one begins
  (`display_picture_begin`, from `display_flip_buffers`): a screen opens its
  tables again for every picture (`draw_table_open`).
- Native polygons, terrain and far land belong to the entry's newest item
  at the time they are queued.
- A record carries its corners' fractions and depths (`notes`). Nothing
  finds them by address, so nothing can find another's.
- What does not fit (4,096 items, 4,096 records, 8,192 words, 192 tables
  with 8,192 entries) is counted and must be 0 (`path_counters.py`).

A change to a producer is checked with `tools/tests/flight_compare.py`,
which runs it on the host against any older revision, and a change to the
list with `tools/tests/render_list.c`.

### Mip lanes

With mipmaps on, the base page
is pinned first. Each 128-block slot fits three chains at offsets
(32j, 96+8j, 120+2j) for j=0..2. Each of the nine starts has
one record. Track ownership per pair of blocks. An empty, disjoint lane
can be filled beside a pending chain, even in a pinned slot. Never evict
a pinned owner, a base page
drawn in the last eight frames or a chain drawn in the last eight frames
(`MIP_IDLE_FRAMES`, gs_imgcache.c; the frame starts are kept in
`s_frame_clock`, gs_texcache.c). Mips are optional, base pages are not:
with no such room the pair is drawn without levels, the same way each
frame, until a lane goes idle. (An older rule took a page not drawn yet this
frame or a chain idle two frames: the page came back through target readbacks,
whose LRU dropped a mip slot, and the next frame built a chain again. In the
city that was ~290 rebuilds and up to 2,277 readbacks per 600 fields.)
Base textures can reclaim the slot. The memo checks the four source tile versions and
the palette tile even within a field.

On the smoothed 480-line map with mip lanes enabled and both bloom and
light shafts off, keep W at GS pages 240..319. Stage CT16 in 256×64 tiles
at 320..323, palettes at 324..327 and 24 texture slots at 328..423.
Reservations come out of those slots as before. Keep the smoothed
replacement quota unchanged. Split uploads with room for transfer padding
and derive pitch and TEX0 from the installed map. Map changes retire
targets and invalidate cache and register state.

The smoothed 480-line mip map retains 24 slots with those
effects too. The HUD boundary calls `gsb_world_again` before `gsb_post_world`.
W is scratch only after all resolve reads have been queued on the same
ordered stream, or if no replay is needed. A TEXFLUSH precedes the write.
Post uses pages 240..255 at a fixed 512×128 CT16 pitch. Transfer staging
remains 256×64. The next accumulation overwrites W before reading it.
Reject a recording or spoiled outstanding state and count it as busy.
Other display maps keep full staging (512×128, 21 slots).

A wide page can supply space only after empty slots,
free or cold lanes and idle single pages fail. Check the head's age,
alignment, every tail's owner and every pin. Retire the entire span and
invalidate its base memos together. The three mip records must belong to
one lane in one slot. Stamp and pin that slot once. Keep source versions
and epoch checks on positive and negative entries. A shared layer has
its own memo index and its version covers cell assignment and colours.
Cancel any outstanding scratch job on map entry, even on a failed allocation.
Publish refreshes only when all three levels are ready.

For enabled `page_mips` calls, add `mip_memo_hits` to `mip_asks` to obtain
total requests. This excludes material reuse that bypasses the function.
`mip_missing` counts base-only returns. Its components are pressure plus
pressure repeats, pending, early fog, pinned and deferred. Deferred covers
the raw build quota and priority postponements, including their retries.
A repeated pressure refusal performs no new lane search.

### Terrain on VU1

Spans use the exact number of four-quad cells. Each size partitions
a pin word into fixed disjoint lanes. A match still checks all tags.
The map's grid is scanned in mission setup. The bounds expand the
near clipping guard and far side planes for models exceeding the old
sphere. The bounds depend on geometry only. Defer all texture reads
to the world pass. Both lists retire before a grid reset as before.

Mixed far cells stay on the baked VU1 path. Classify
empty tiles and multi-height footprints in both grid orientations. Omit
morph across mixed cells. A zero-column strip carries runs of baked faces
(`FarPatchRun`): VU1 reads their corners and sides by reference. Emit it in
row order between LAND strips using the shared projection and haze constants.
A failed patch commits nothing. On strip exhaustion retry the whole unsubmitted
grid without patches. The topology counters distinguish patch, fallback and full.
Keep the traversal axis through a 0.045 direction deadband independently
for single, upper and lower views. Reinitialize on a new map generation.
Keep the diagonal independent of camera sign. Cold and fade paths still
use the height field.

`fl_cells` emits rows from the ends toward the camera column. Rings 0 and 1 can
use real tiles. The patch cap is 9600 vertices. On exhaustion retry with
a nearer depth limit up to four times before the whole-grid fallback.
Each view retains its own limit and can expand it by half a tile once
per tick with sufficient headroom. The shared bake still advances once.
A full grid reset clears all limits. Local edits retain them.

The reflection half of a split map is excluded from the real land.
Ghosts of the Past has wall skirts reaching +4096 with water at +16
(y down). `fl_cut` intersects bank faces with +32 (`FM_UNDER`) where
possible. Fully submerged faces are omitted. Check bends as well as
straight flight, including runs where `land banks` reports limit cuts.

While the initial bank window is unfinished, the first 30 bake ticks
budget 14 ms each and subsequent ticks budget 3 ms. Once that window
is ready, the rest gets 1 ms per tick. The checks are periodic and the
total frame includes other work. These are scheduling budgets, not
measurements. Inspect `far land pending`, `far slow frame`, the bake
peak and the heartbeat counters on a scripted build.

**One store of varied tiles.** TERRAIN VARIETY's copies of a tile (other corners
of the texture, other shades) are made once and read by both pictures of a
tick: 1,024 tiles over 2,048 blocks of four quads. A tile is found by place, model,
level and generation. Blocks that the last two pictures used are never taken.
What has no place goes to the tail of its picture's own arena, and the
exact ranges there are kept:
Compare full model, level, generation, coordinates, count and start
against the immediately preceding far pass on the same buffer. Keep
the maximum extent of near writes across intervening pictures. A hit
saves the variation loop, copy and any otherwise clean writeback.
Script builds compare every retained quad with freshly varied words.

With SMOOTH SKY, split the two dark gradients in proportion to their
RGB changes in sky space. Preserve both endpoints, the minimum width,
flash attenuation and the original draw sequence.

### What a polygon says of its corners

A record's `notes` (`ac3/gs_rec.h`) are all the renderer knows; nothing is
looked up by the pixel a corner lies on any more.

- `NOTE_FRACTIONS`: `frac[]`, how far into its pixel each corner lies.
  Without it the corners are whole pixels.
- `NOTE_DEPTHS`: `z[]`, each corner's own depth, 2^`zs` times the terrain's
  unit (a model drawn 2^n times as large is as many times as deep:
  `corner_at`'s shift). Without it the polygon has its draw list entry's.
- `NOTE_PERSPECTIVE`: `z[]` for the texture only; the depth is the entry's.

A producer that projects its corners keeps them as `Corner`
(`game/logic/draw.h`) and hands all of them over at once (`dr_at3`,
`dr_at4`). Where the game keeps screen points in the scratchpad, the corner
lies beside them (`corner_beside`). Corners at steps from one projected
point share its fraction (`dr_fine`).

### Mip levels of terrain pages

A level holds palette indices chosen from the colours of the palette it is
shown with. `terrain_prepare_levels` tells the renderer every quad of the
map's tile models when the map loads. Page and palette pairs that share no
cell of 8 x 8 texels go into one layer (`MipLayer`), each cell worked out
with its own palette. A pair the map did not show then has a set of its
own as before. A layer's version is its page's tiles and its palettes'
colours, read where the fog bands' copies come from; a colour that changes
every frame does not count, new ones do after `MPL_SETTLE` frames. The work
is one slice a frame (`MPL_SLICE`), one layer at a time, and nothing else
may use `s_mp_page` and `s_mp_lv` meanwhile (`s_mpj.layer`).

### Material tables of the map

`plan_tables` packs each model's own materials into one of up to 62 tables
of sixteen when the map loads (`FAR_VU_MATS`, what VU1's memory holds). A quad's id is its place in the model's table;
`FarVuTile.table` names it, the renderer reads `FarVuFrame.tables`. A model
with more than sixteen materials or a translucent one has no table and keeps
its place in the order. A map of sixteen materials or fewer has none: all its
tiles share the frame's.

This is the second thing that reorders (see Order above): with the Z buffer
on, the tiles waiting at one entry are drawn in `far_vu_order`: those that
fade out first, a tile's size of depth at a time from the far end, table by
table in each; then the opaque ones by table; then the tiles without one.
A call that has both kinds blends whole: an opaque tile in it is drawn at 127/128
of its weight, at most one step of 31 from the exact colour. Calls of their own
would cost 0.5 to 0.8 ms a tick over the city.
The second view's tiles follow the first's. Nothing crosses an entry, so
the palette copies keep their place.

## Smaller rules

A tile that is split by fog band says in `material_mask` exactly the materials
each piece names, with as many bits as `FAR_VU_MATS`. VU1 is sent only those: a
bit that is missing is a quad that is not drawn.

Drawing state in GR_STATE is a register selector and its 24 payload bits.

A scripted mission override must log the requested internal mission ID.
A missing or mismatched load invalidates the run before image comparison.

A new mip layer can be generated directly in its reserved, unpublished
buffer. Keep the staging comparison when refreshing an existing layer.
Reuse the current palette snapshot for the same build.
