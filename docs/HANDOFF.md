# Handoff: taking over AC3ext development

## Start here, 2 January 2027: smoothing in bands

EDGE SMOOTHING no longer sends the world through VU1 once a sample. The screen is drawn in 2 or 4 bands, and VU1 gives each
primitive to the GS 2 or 4 times. 4X holds its blanks in the dense city by the model: [figures](RENDER_STUDY.md#2-january-2027-smoothing-in-bands-p2).
Rules for whoever draws in the world: [contract, "A world that is drawn in bands"](RENDER_CONTRACT.md). The three that bite:

* **`draw_begin()` before any look at a state shadow** in everything the EE draws itself. Forgotten, a sprite has another
  sample's state in every sample but the first. The host's `flight_passes.py` finds it.
* **A call to VU1 carries its bands** (`gs_bands.h`). A new kind of call says `BANDS_ALL` until it knows better.
* **The picture so far lies in no one place.** Who wants it as a texture uses `world_screen`, as the heat haze does, or the
  world is drawn once and unsmoothed.

Log: `edge smoothing cumulative pictures ... a look at the picture` counts worlds that were drawn once, by cause. In flight only
the first picture should be one. The same day, from the list of what was left ([all eight, with what was promised and what came out](RENDER_STUDY.md#where-the-time-goes-now-and-what-is-left)):
the last sample goes straight into the picture, far land knows its heights, VU0 asks the bands, and what the picture between
must not change is kept by DMA (`platform/ps2/block_copy.c`). If a PS2 shows odd state after the picture between (HUD, messages,
radar), look at that one first: PCSX2 has no data cache to be wrong about.

**PCSX2's hardware renderers** showed noise for the world in flight from the first banded build on (a tester's dump; HUD and
menus were fine). They know a picture that was drawn only by the page where it begins. The average read the samples by a TEX0
further down in W, so they took old memory for it. Now TEX0 names W's first page and the sprite is moved instead; the heat haze
does the same. A PS2 and the software renderer draw what they drew, bit for bit. The host's test `average` watches it. To try a change in
the hardware renderer: make a GS dump with the software one and play that. Checked so, in OpenGL: 2X, 4X, off, GROUND DETAIL, split
screen, BLOOM with MOTION BLUR, a mission's opening, two menus, 3x resolution. Not tried: Vulkan, Direct3D. With PCSX2's Blending Accuracy
at Basic, smoothed pictures show faint steps of colour in dark clouds (up to 16 of 255); at High they do not.

**Black rims on speed streaks** with PCSX2's Anisotropic Filtering: it filters textures that ask for none, and PABE goes by the
texel's alpha, so the edge of a puff was drawn opaque. Where a palette has no colour without the STP bit, PABE is off now
(`palette_blends`): the same picture, bit for bit, when nobody filters. Menu text and cut-outs are not protected from PCSX2's Bilinear
(Forced): they have colours of both kinds or need their hard edge.

**The stick ignores a crooked pull** (`stick_straight`, main_loop.c): up to a fifth of the larger axis, 11 degrees, the smaller one
counts as nothing; from there it comes in with the power 1.5 and is equal at the diagonal. The original's mixing squared the lean, the
disc of 31 December took that away and had nothing for it. Roll at a full pull, in % (original, 31 December, now): 10 degrees 3, 17, 0;
20 degrees 10, 34, 9; 30 degrees 21, 50, 31; 45 degrees 50, 71, 71. How fast it follows (a quarter of full travel a tick) is as it was. The feel is for the owner to judge.
STICK HANDLING (`stick_handling`) on ORIGINAL gives MODERN's buttons the stick of EASY and NORMAL, tick for tick (test `controls`).

**1080i, and any other change of VIDEO OUTPUT**, left a tester with a strip of the old picture, and a black screen at the next
start. His BIOS resets the GS in SetGsCrt (the dumps: PRMODECONT, COLCLAMP, TEXA, DIMX all 0), the one used here does not. `gs_set_crt` now
finishes what was sent, and `gs_fixed_state` says everything again. Test builds reset the GS on every change, so the harness
sees what the worst BIOS does. 1080i was also described wrongly: 540 of the 1080 lines, hoping for FRAME mode, which SetGsCrt does not
switch on. Now each line is doubled (MAGV). The first line is 40, for PCSX2 80, which counts it per field. **No console has shown 1080i yet.**
With SCREEN 16:9 the black beside a 4:3 picture is in the picture here too: menus are shown from a copy in the middle of 640 pixels
(`boxed_snapshot`, on the PS2 too), films are 360 of 480. Left: PCSX2's hardware renderers keep old pixels beside a film if the output
changes during that film, which no menu allows. A test's TESTPAD.TXT can change an option: `=1500 video_output=2`.

**PCSX2's hardware renderers were slower than its software one** (owner's log and dumps, 2 January). To a GS another FRAME is a
register, to PCSX2 another render pass, and the smoothing in bands changes it with every packet VU1 sends: 1,232 and 2,548 passes a picture in his
two dumps, and 16 and 126 waits for the card (a palette drawn by it, for every puff of an exhaust in every sample and band). In an emulator
the world is now drawn whole, a sample at a time (`s_world.turns`, gs_samples.c), and an exhaust's palettes are taken together
(`gsb_looks_ahead`). Measured with one scene and both ways, OpenGL: 5,157 passes, 8,930 draws and 13 waits became 15, 6,391 and 4; the time for
a picture on this machine's software OpenGL from 371 to 110 ms (the ratio is what counts, not the figure). The pictures are the same but for some 100 to 400
pixels at the exhausts, and the averages come out nearer to the software renderer's than before (COLCLAMP off while they are made: then PCSX2
adds the 3 itself). `gs_emulated` decides by the data cache, which no emulator keeps apart from memory, so ISO and ELF both
have it. On a PS2 nothing changes. Builds: `TURNS=1` / `TURNS=0`; scripted ones are as on a PS2. **Every change of the smoothing has to be looked at in both ways.**

**Bright strips in the far land** were two holes, both old. Each ring looked at too few rows for the picture's corners when one flew along a
diagonal of the grid (test `ring_rows`): a tile or two of sky at the edges, where a ring ends. And a cell drawn from its tiles has a corner in the middle of each
edge, its coarse neighbour has not: a triangle closes the gap now (`fl_seams`, 126 a picture over the city of mission 1, 0.19 ms). Open pixels in the owner's scene: 232, now about 25, single ones.

**A flight that is left went dark every other field**: the last picture is copied to the other buffer and both are darkened by turns. The
smoothing began a world for it, nobody drew one, and what W still held was averaged over one of the two (`s_world.drawn`).

**Clouds are cover from missiles** where the enemy's pilots are aggressive, by AC7's and AC8's own numbers: 30% less turn for a missile in one, a
fifth less reach to lock on to who is in one (docs/PLATFORM.md, Enemies, has each rule's source and which are guesses). 41c0099 had a rule of its own, ten ticks and every
missile was lost: gone. Special weapons that steer go by the same rules, the owner's choice (AC7 spares most); the homing laser does not steer once it is off
(it has no turn limit), so it has the shorter reach alone (`special_locks`). Missiles from the ground too. Tests: `cloud_lock`, `relation_flags`; where the clouds are agrees with what whitens the picture (log line `clouds:`). Nobody has flown a fight with it yet.

**Enemies throw flares by the attack, not by the missile** (`enemies_tick`): one throw of the dice for all that comes within three seconds,
a third of the chance at the first attack, two thirds at the second, none out of a manoeuvre (docs/PLATFORM.md, Enemies, has the numbers
and what is known of AC8's). Test: `enemy_flares`. `k_skill` is as it was.

**The enemy's guns and missile sites have no sector** where his pilots are aggressive (`all_round` in ground.c; docs/PLATFORM.md, Enemies).
Test: `site_sector`; `fight_bench.py --pilot sites` circles over them. A hostile site without a target has the player for one
whether the game's two places for who is after him are taken or not (`ground_weapons`): nothing blocks them.

**EDGE SMOOTHING is now the most a picture may have** (`gs_quality.h`): the Emotion Clock knows how long each picture's chain
had work and takes one step off when that was why a picture came late. If the EE was late it leaves the samples alone.

**Not tested on a console**: PCSX2's GS takes no time, and a kick that has to wait for the one
before is where a mistake in the new loops would show.

## The night of 1 January 2027: both pictures of a tick take one ground

On top of the evening's work below. With FRAME RATE 60 the picture between picks the ground for both cameras:
near tiles, far tiles, far land, cliffs (`g_ground`, `ground_pair`, `far_mesh_again`). A batch's materials are kept whole
(`VufHead`). Rules: [contract, "One ground"](RENDER_CONTRACT.md). EE 19.4 to 17.2 ms a tick in the dense city, about 1 ms less
elsewhere: [figures](RENDER_STUDY.md#the-night-after-one-ground-for-both-pictures-p3).

* To compare with every picture on its own: `GROUND_ALONE=1`, and without kept materials `NO_HEADS=1`, for the host's flight
  (`host_gs/flight.c`).
* The host's flight prepares the map's levels now: EE figures from before are up to a millisecond off.
* Counts and function order are new (`tools/profile.py`, `tools/tests/code_layout.py`): half the instruction cache misses. They
  age fast: one day of renderer work had cost a quarter to two thirds of the last order's gain. Last step before a release.
* Every second far tile model read its wide corners instead of the packed ones (`FarVuTile.packed`): fixed.

## The evening of 1 January 2027: nobody waits for the GS

Same branch, [PR #12](https://github.com/PunishedSnake/ac3ext/pull/12). The owner asked for the stages of the plan's
phases 2 to 4 that were still unused, a log counter, and the newest toolchain. Row by row:
[the second plan](RENDERER_ROADMAP.md#the-second-plan-phases-2-to-5), with prices for phase 5.

* **The flip waits in the DMA queue** (`display_fb_queued`, `gs_display.c`), not the EE in `gsb_present`. Rules:
  [contract, "Who waits for the GS"](RENDER_CONTRACT.md). Dense city 26.3 to 19.0 ms a tick by the model.
* **`vu1_far.vsm` is new**, and made by `tools/vu_loop.py` from its comments. 37 % less VU1 work in the city. Check changes to
  any VU1 program with `tools/tests/vu_compare.py` before PCSX2.
* **Log**: `emotion clock: flips in the queue` says what the EE still waits for; `memory: mission N took` and
  `tools/mission_memory.py` say what missions take and leave behind.
* **Toolchain**: pinned to the archives of 1 January, 18:03 UTC (GCC 15.2.0, as before). Upstream replaces them under the same
  address: on "checksum mismatch" download, build, run the tests, then pin the new ones.
* Tried and closed with numbers: walls that hide the city, quads sorted by material, VIF1 unpacking during the last
  kick (0.3 ms of 17.6, and only a console could show its faults).

**Not tested:** a real console, which this time has more to say than usual: PCSX2 finishes the GS's work at once, so the flip in
the queue never waited there as long as it will. If a PS2 hangs or tears in flight, look at that first. An `AC3LOG.TXT` from
a `console_log` build is the most useful thing anyone could send.

## Earlier on 1 January 2027: the renderer finished

Same branch, [PR #12](https://github.com/PunishedSnake/ac3ext/pull/12). The owner asked for three things: the
proven trials permanent, their switches gone, and every stage from S to AJ finished rather than parked. All
three are done. [What each stage became, what it gained, what was measured and closed](RENDERER_ROADMAP.md).

**No renderer switches are left.** `texcache`, `native_batch`, `render_batch`, `render_recovery`, `layer_rules`,
`emotion_pool`, `renderer_stages` and `renderer_policy` are ignored in an old `AC3EXT.CFG` and go with the next
save. With them went the code behind their other halves. To compare, use an older build: `render_ab.py` gives
it the values that are built in now.

**What to know before changing anything**

* `FAR_VU_MATS` is 16. VU1's memory is full with it: 13 constants, 16 materials, vertices from 141.
* `land_hide.h` leaves tiles out. If ground is ever missing low in a valley, look there first; the log's `land hides`
  says how much it hid.
* A tile that fog bands cut up must name all its materials in `material_mask`. A forgotten `& 7` there took a
  piece out of a canyon wall for a few hours of this work. It was first taken for a harmless change of order.
  `gs_cost.py --prims` now answers that question: it compares what two GS dumps draw, whatever the order.
* Test builds take the steady share of work in a wait (`display_spare`), since PCSX2's waits are not a console's.

**Not tested:** a real console, at all. PCSX2 with its hardware renderers, this time. Full missions from start to end.

**Next:** the console, with `make -f Makefile.native CONSOLE=1 RETAIL_LOG=1`. And the owner's choice from
[RENDER_STUDY.md](RENDER_STUDY.md): every link of the chain timed on ten flights, an audit, and what rendering
work since the PS3 offers, each idea tried in a model first. In short, by now: the EE is the longest link everywhere, the GS nowhere. Two new checks for what PCSX2 hides: `chain_cost.py`, `flight_dcache.py`.

The entries below are history. Settings and bits they name may be gone.

## Earlier on 1 January 2027 (Claude Opus 5.6)

Same branch, [PR #12](https://github.com/PunishedSnake/ac3ext/pull/12). The entry below it, of 31 December,
still holds but for the four points here.

**1. New Game formats an unformatted card** (`181f9ef`):
[what was wrong and what runs now](TRANSLATED_LOGIC_AUDIT.md#new-game-card-formatting). Seen in PCSX2 with
blank cards: both slots, NO, a reboot that loads the pilot. The menu after a mission shares the code
below the screen and is tested on the host only. No real card yet.

**2. Boot without a log**, in PCSX2, test build of `181f9ef`: a game folder mounted read-only reaches the
menus, a mission and its first film. A log that can be opened and not written (a link to `/dev/full`)
reaches the flight. An ordinary folder gets its reports as before. Not tried: a USB stick, a card, a DVD.

**3. PCSX2's hardware renderer** (OpenGL, here on llvmpipe): confirmed. In widescreen the build before the
fix (`05501ee`) has black menus from the title to the hangar, and only the flight shows. This one shows
all of them. Also seen in 4:3, and from the title to the briefing at 3x. Not tried: Vulkan, Direct3D.

**4. The comparisons of the city were made of its pause menu.** Every script ends in a press of
Start at field 5600, when mission 8 is flying already. There are two routes now that fly:
`--scene city --mission-id 8` and `--scene gorge --mission-id 6`. Look at a picture
before you trust a comparison. `render_ab.py` also could not pass with stage bit 1024: it looked for a number
where the report has words.

| 14 fields of each route, scripted build | City, 8 | Canyon, 6 |
|---|---|---|
| `eb4b73d` against `6a82df9` with the card's repair, both 8191 and 255 | pictures, VRAM and RAM the same | the same |
| everything off (0 and 0) against 8191 and 255 | pictures and VRAM the same | the same |
| Quadwords sent, off to on, reports of fields 6000 and 6600 | -2.3 %, -1.6 % | -0.6 %, -0.5 % |
| Of these, material tables | -14.8 %, -11.3 % | -10.6 %, -8.4 % |
| Missed blanks in PCSX2, off to on | 520 to 520, 530 to 535 | 165 to 161, 240 to 229 |

With everything off or on, RAM differs in a few bytes of some fields. The missed blanks are PCSX2's with a
build that checks itself, and say nothing about a console. They show no gain that one could see.
What each trial did is in the [ledger](RENDERER_ROADMAP.md#stage-by-stage).


## Start here, 31 December 2026

Continue [PR #12](https://github.com/PunishedSnake/ac3ext/pull/12) on
`codex/adaptive-pages`. The last **runtime** commit at handoff is
[6a82df93097338a493e46d574982ca9c9c6884a8](https://github.com/PunishedSnake/ac3ext/commit/6a82df93097338a493e46d574982ca9c9c6884a8).
The handoff update changes documentation only. Verify the branch tip
before editing. Compare against `eb4b73d` for this renderer pass.

**Start with New Game on an unformatted PS2 card** (done, see above). The player reports
that formatting works after a mission but fails during account creation.
`t1_new_sub` dispatches `0x800D061C` to `t1_n13_format`. Its helper
`t1_card_format` still calls `unported` and returns failure. The caller
advances to file creation on any nonzero result. The post-mission path
uses the real translated formatter. No card code changed in `6a82df9`.
Follow the [trace, safety checks and regression plan](TRANSLATED_LOGIC_AUDIT.md#new-game-card-formatting).
Keep the player's existing confirmation. Start with memory-backed cards.

**Verify boot and graphics next.** The logging change landed.
Exercise a readable game folder with denied writes, a writable folder
and an error during an append. Reach the menu, load a mission and return.
`CONSOLE=1` now skips even the initial file open. Logging failures turn
off routine output for the boot. Fatal messages retain serial output.
Missing game data remains a separate fatal error. Host fault injection
passed. The reported boot failure has no on-device retest yet.

**Then run the [five phases](https://github.com/PunishedSnake/ac3ext/blob/c2e13f0/docs/RENDERER_ROADMAP.md#five-phase-plan)** and
use the [stage ledger](RENDERER_ROADMAP.md#stage-by-stage) to choose one
change per comparison. Hybrid, pool 15, stages 8191 and policy 255 remain
the enhanced defaults. Keep the queue, the original 30 Hz game clock and
all experiments, including those without a measurable return. No busy
delay or repeated presentation of the same work on one blank. Keep the
Fragile Cargo static investigation closed. The ace name is unrelated.

### Source map

| Change | Entry points |
|---|---|
| Boot, reports, XA | [glue.c](../game/platform/ps2/glue.c), [main.c](../game/platform/ps2/main.c), [spu2.c](../game/platform/ps2/spu2.c), [Makefile.native](../Makefile.native) |
| EE storage, counters | [emotion_pool.c](../game/platform/ps2/emotion_pool.c), [emotion_pool.h](../game/include/ac3/emotion_pool.h) |
| Warmup, deadlines, traces | [gs_mip_cells.c](../runtime/src/gs/gs_mip_cells.c), [gs_imgcache.c](../runtime/src/gs/gs_imgcache.c), [gs_trace.h](../runtime/src/gs/gs_trace.h), [emotion_trace.py](../tools/tests/harness/emotion_trace.py) |
| Terrain and paired views | [far_mesh.c](../game/logic/ports/exe_a/far_mesh.c), [far_terrain.c](../game/logic/ports/exe_a/far_terrain.c), [terrain_rows.h](../game/logic/ports/exe_a/terrain_rows.h), [land_hide.h](../game/logic/ports/exe_a/land_hide.h) |
| GS layout, clouds, material packets | [gs_core.c](../runtime/src/gs/gs_core.c), [gs_clouds.c](../runtime/src/gs/gs_clouds.c), [gs_vu1_far.c](../runtime/src/gs/gs_vu1_far.c) |
| Host tests and A/B procedures | [ps2_runtime_regression.py](../tools/tests/ps2_runtime_regression.py), [RENDER_AB.md](../tools/tests/harness/RENDER_AB.md) |

### Build and verification record

[Workflow 52974373954](https://github.com/PunishedSnake/ac3ext/actions/runs/52974373954)
passed the PS2 build and four Linux/Windows self-tests on Python 3.9
and 3.13. Release was skipped. All three artifact archive digests,
internal SHA-256 lists, MIPS ELF load ranges and entry points checked.
The console ELF in the combined archive matched the standalone one.

| Run artifact | Use | ELF SHA-256 | Free bytes in the 6,912-byte hot section |
|---|---|---|---:|
| `ac3native-ubuntu-latest`, regular ELF | PCSX2 manual, paced logging | `c884129e456bdc49badf1c9c727a0ec7f05b9d53ee1762359199bf1500f8ece3` | 672 |
| `ac3native-console` | Retail, routine logging off | `90d3da12512200ebf482facb25e63227eb7b05efd63555b2762e39fb7a2f3db6` | 672 |
| `ac3native-scripted` | Repeatable input and validation | `cdb4449472cd6ff975a4061967cf358ee6578d3961e92bc84419aae08dc5f2be` | 416 |

From a full checkout run `python3 tools/tests/ps2_runtime_regression.py`
on Linux and `python3 tools/tests/selftest.py` for the broader suite.
The host fixtures exercised 65,536 material masks in each of three modes,
40,960 mip cells with 1,800 matching levels, edge composition, grid
invalidation, detached horizon coverage, loans, XA counters and failed
logging. The synthetic mip warmup still gave 156 pending requests in
circular order and 76 each for ranked and paced. This gives no measured
incremental speedup over `eb4b73d`. No flight log, GS dump, physical pad
feedback or retail timing for `6a82df9` was available at handoff. Older
scratchpad figures and ELF names below belong to their named revisions.

## Current state, 31 December 2026

**Test Modern roll and pitch together.** On an analog DualShock, sweep
the left stick from full right through the lower right quadrant to full
pull, then reverse to the left. Try a shallow pull during a bank and a
High-G turn. Repeat in seat two. Check centre drift, pitch inversion,
missile camera, L1 + R1 and the return to manual control. Use NORMAL as
the stock comparison. The host test in `tools/tests/controls.c` exercises
both DualShock tables with synthetic packets. Physical feel is unverified.

Modern now reads left Y/X directly for pitch and roll. A 10% radial
dead zone reaches full travel at 95%. ORIGINAL gives linear travel for
flight and retains the pilot's menu and camera calibration. LINEAR,
SMOOTH and PRECISE shape the radius. After the 05501ee test, Modern
limits added pitch and roll together to a quarter of full travel per
simulation tick. This is a local tuning choice. A sudden full pull
starts immediately and reaches full command on tick four. A reduction
is immediate and a sign reversal builds from neutral. Slow sweeps retain
the stick angle. At 45 degrees each settled command is about 71% before lift.
The aircraft's own rates, damping, stall limits and High-G still apply.
The manual path passes a flag per call. Scripted controls, autopilot,
missile camera levelling, ground handling and other layouts retain
their existing integration and mixing. No new save fields.

**PCSX2 hardware renderer, 133042 dump.** The Mission Briefing menu
has valid pixels in CT16 memory with an empty screenshot. Each of four
fields copies 320x512 from page 1 to 81. DISPFB1 uses page 80, stride
640 and DBX 12, showing 424x480 including 52 black pixels per side.
This is valid on the GS. PCSX2's hardware display lookup can miss a
target that starts one page later. The host build now draws the visible
menu and bars at the display base for boxed 480-line single-buffered
screens. The console keeps its local transfer. Test PCSX2 hardware at
native and upscaled resolutions, compare software, check transitions
into the hangar and back to flight, then capture another dump. Look for
FRAME_2 at DISPFB1 and a nonempty screenshot. Only the menu was captured.
The hardware fix still needs confirmation.

**123127 log.** First boot had 2,311 regular flight pairs, no short or
late pairs and 1,056 of 1,056 queued flips on time. 38 intermediate
pictures were skipped for time. Of 55,532 terrain mip requests, 431
were pending and one was deferred by budget, matching 432 draws without
levels. The second boot ended mid-report without flight samples. Its
2,929 snapshots count local copies, so a stationary display base is
expected. Across both boots XA ran out three times, with zero dropped
voice starts. The log does not identify the PCSX2 backend or ELF commit.

**082653 capture before the Modern changes.** The log has no commit ID or
stick telemetry. With Hybrid, stages 8191 and policy 255, 24 reporting
windows counted 3,263 regular flight pairs, zero short or late pairs
and 3,037 of 3,037 queued swaps on the next field. The final cumulative
picture counter still shows 77 omitted intermediate pictures for time.
Of 39,895 terrain mip requests, 432 drew without levels. The first
windows with terrain in each run accounted for 399 and 32 pending
requests, with one budget deferral elsewhere. Prioritize warmup over
increasing cache capacity. Audio reported 18 stale replies, 17 relocks
and three XA underruns (one sector, two service). No voice starts were
dropped. Retest audio and cold starts separately from input feel.

Read the [translated logic audit and expansion limits](TRANSLATED_LOGIC_AUDIT.md)
before adding aircraft, rewards or script commands. The simulator now owns
its expanded rows on the EE. Save IDs and stock flight tables are unchanged.
The next manual checks are a completed-save hangar, imported aircraft and
wingmen, mission 42, replay wrap and save/reload.

**Keep the queued flight swap. Test mip warmup and audio recovery.**
[PR #12](https://github.com/PunishedSnake/ac3ext/pull/12) defaults to
Hybrid, Emotion Pool 15, stages 8191 and [policy 255](https://github.com/PunishedSnake/ac3ext/blob/c2e13f0/docs/EMOTION_POOL.md#renderer-policy).
Saved overrides survive. The [231835 run](https://github.com/PunishedSnake/ac3ext/blob/c2e13f0/docs/RENDERER_ROADMAP.md#flight-timing-and-logging)
confirmed all 6,760 reserved swaps landed on the next field. Camera cuts
and occasional omitted intermediate pictures can still cause two-field
gaps. Preserve the existing simulation clock and display queue.

Re-Sublimation runs the original simulation at 30 ticks per second with
native PS2 rendering. The 60-picture option draws an interpolated view
and a current view when timing allows. The target remains a sustained
30 FPS at extended (4×) view distance on a retail PS2. Hardware timing
and picture quality for this build are still open.

| Revision | What the next developer can rely on |
|---|---|
| `6a82df9` | T through AG first pass, smaller loans, XA deficit logging, read-only boot handling. No card-format fix yet. |
| `eb4b73d` | Modern attack limit and PCSX2 boxed menu presentation. Control for the new renderer pass. |
| `a874ab6` | Expanded hangar and crew lists, guarded plane records, story and briefing tables. |
| `5d69540` | Independent audit fixes including SDK pins, visible build warnings and checked resource loads. |
| `1eb02cf` | Pre-audit renderer and audio baseline for comparisons. |
| `d23fb7c` | First default 255 flight. Warmup had 717 pending requests and zero background cells. Use it as the previous build for an A/B run. |
| `a5df443` | Control for queued flight swaps. The 193033 combined run used 8191, Hybrid and pool 15. See the [steady windows](https://github.com/PunishedSnake/ac3ext/blob/c2e13f0/docs/RENDERER_ROADMAP.md#flight-timing-and-logging). |
| `d2515b6` | Historical staging and mip comparison. No matching flight log for a speed comparison with `719c67e`. |
| `719c67e` | Emotion Pool ownership, S eviction trial and T/U observations. The December 30 log has one boot. Captures identify the build. The log has no SHA. |
| `ccc6de5` | Preserves layer requests when a timed LOD scan stops. Adds independent T through Z trials and comparison checks. |
| `6dbb751` | Paced full manual heartbeat. Scripted and console loaded bytes match `63eb3bd`. |
| `63eb3bd` | Moves menu label pointers into EE read-only data so the scripted build links. Same renderer as `ccc6de5`. |

At the previous milestone, [build 52755553763](https://github.com/PunishedSnake/ac3ext/actions/runs/52755553763)
passed the PS2 build job and four Windows/Linux self-test jobs. Host
regressions, focused sanitizer checks, ELF checksums and load ranges passed.
The 6,912-byte scratchpad section has 352 bytes free in regular builds and
80 in scripted. Preserve the linker limit. See the [December 30 flight
results](https://github.com/PunishedSnake/ac3ext/blob/c2e13f0/docs/RENDERER_ROADMAP.md#flight-timing-and-logging) for the manual
tests. Scripted picture comparisons and retail timing remain open.

| Historical test file from 63eb3bd | Purpose |
|---|---|
| `ac3native-pcsx2-63eb3bd.elf` | Logged manual flights and counter attribution |
| `ac3native-console-63eb3bd.elf` | Retail hardware, routine logs suppressed |
| `ac3native-scripted-63eb3bd.elf` | Repeatable inputs and RAM, VRAM and target comparisons. Use the regular build for timing. |

### Historical findings from earlier builds

Read the [flight measurements](https://github.com/PunishedSnake/ac3ext/blob/c2e13f0/docs/RENDERER_ROADMAP.md#flight-measurements-after-719c67e)
and [peak wait analysis](https://github.com/PunishedSnake/ac3ext/blob/c2e13f0/docs/RENDERER_ROADMAP.md#evidence-for-the-first-trials).
The EE heap had 6,340,472 bytes free at its lowest sample and no failed
allocations. The old level probe paused 5,303 times by field 10200, biasing
its forecast. Check late requests again using the new counters.

In the city, 11,718 mip requests fell back to the base texture, including
10,157 cached pressure refusals. The fallback rate was 17.50% outside the
positive memo and 2.90% including its hits. The canyon had 46 pending
requests only. S changed none of 114 choices and Hybrid recorded no
compact uploads or hits in those windows. No speedup is established.
Investigate display waits separately from texture pressure.

The reported interference in Fragile Cargo is closed at the owner's
request. O.S.L. use was possible. Leave mission and weapon behaviour
unchanged. The earlier isolated black frame still needs a reproduction.

## Terrain mip residency, 30 December 2026

Historical baseline on `codex/adaptive-pages` after `42b9989` used Pages.
The second flight in the 29 December 19:03 log (renderer ID 8, Hybrid,
`layer_rules=15`) fell back to base levels on 11,401 of 50,200 requests
outside the positive memo. The old deferred count included cached pressure
refusals. At field 33000 the log shows 6 levels lost to base pages and
zero levels built. The log cannot say how many retries cost a fresh search.

Both caches now gain three slots (96 KiB) in the smoothed 480-line mip
layout without bloom or shafts. See [the layout and accounting](RENDER_CONTRACT.md#mip-lanes).
The smaller stage trades extra rectangles on large transfers for residency.
The EE shares 10,752 bytes of aligned scratch for refreshes and raw chains.
Map changes cancel stale work, free packing temporaries before requesting
level storage and fall back to on-demand generation on allocation failure.

On the synthetic host test with ground detail, 18 occupied base slots and
nine chains, 20 usable slots gave 36/108 misses and 18 level uploads.
23 slots gave 0/108 and 27 uploads, all during warm-up. With 21 occupied
base slots the latter still missed 36/108. These are capacity tests.
Measure frame times, uploads, readbacks and pressure in the actual flights.

Use the same new scripted ELF for both sides. Bit 128 compares the old
layout, memo indexing and single-page policy. Both sides include the
map-lifetime fixes and new counters. From the repository root with the
usual harness environment, run

```sh
python3 tools/tests/harness/render_ab.py "$ELF" "$ELF" ab-mips --scene city --mission-id 8 --native 159 31 --layers 15 15 --cache 1 1 --sky 1 1 --require-mip-room --fields 6400,6600,6800
```

Repeat with a fresh output directory for ID 6 (Ghosts of the Past) and
Pages (`--cache 0 0`). The check requires 512×128/21 against 256×64/24
and live scripted memo checks with zero bad addresses. Investigate every
difference, including any change in terrain sampling where a chain now fits.
The opening script cannot establish late-flight behaviour. Repeat the
second mission manually through the busy area. Compare equivalent flight
windows, including the first after a mission switch. Inspect water and
distant ground in motion, load a replacement pack and enable bloom and
shafts separately to check full staging. No sky change here. The reported
single black frame still needs a capture or reproduction.

## Hybrid and aircraft trails, 29 December 2026

Branch `codex/adaptive-pages`, following `af4619e` on top of the layering work.
The table here supersedes historical Images instructions below.

| AC3EXT.CFG | Details menu | Use |
| --- | --- | --- |
| `texcache=0` | PAGES | Default and rollback |
| `texcache=1` | HYBRID | Pages with selective 128×128 residency |
| `texcache=2` | HYBRID | Old experimental setting, normalizes to 1 |

The Images registry, polygon memo and search path have been removed.
Both modes keep terrain levels, palette animation and replacement textures.
The two-block owner map and fixed nine-record layout share existing GS slots.
An unoccupied lane may be used alongside a pinned mip chain. The allocator
still protects all pending allocations. See [the ownership rules](RENDER_CONTRACT.md#adaptive-pages).

Distant AI wingtip lines used to bypass world Z. Both endpoints now
carry scaled depth, including through clipping. Near ribbons keep their
existing path. Try `layer_rules=15` against `31` (legacy lines), or default
`7` against `23`. Compare the canyon bend in Ghosts of the Past, especially
AI turns behind a wall and then back into view. Check the HUD, grid, wingtip
fade and near-to-distant switch. A comparison changing the trail path can
legitimately differ in covered pixels. The cache-only comparison should
match. `--require-trails` requires actual distant lines on both sides.
A nonzero tested count confirms submission, not occlusion at a specific wall.

Normal Hybrid logs include `adaptive:` and `adaptive holds:`. Compare the
latter with busy. A low number of compact uploads alone need not mean
trouble if the full pages stay resident. The two flight peak rows pair
submit and VIF timing per picture. Ring and drain split the VIF total.
Flip-pending overlaps them. Terrain and send can overlap these timings.
Avoid adding them or correlating peaks across different picture numbers.
The active DMA poll uses a conservative completion bound. Queue ownership
and the interrupt-protected idle transition are unchanged. Retest the
slow first canyon window and sustained mip pressure on the same route.

The host pressure test cycles five sparse 4-bit pages through four slots for
16 pictures. It transferred 2,621,440 bytes with Pages and 671,744 bytes
with Hybrid, including two compact uploads and 22 reuses. Four pages in
four slots took 131,072 bytes in either mode. This is a synthetic policy
test with simulated transfers. It gives no frame-time estimate.

For PCSX2 set the usual harness environment and run the scripted ELF on
both sides. Start with the same binary and a single changed option.

```sh
python3 tools/tests/harness/render_ab.py "$ELF" "$ELF" ab-hybrid --cache 0 1 --scene turn --scene dive --scene fire --layers 7 7
python3 tools/tests/harness/render_ab.py "$ELF" "$ELF" ab-canyon --cache 0 1 --layers 15 15 --require-trails --scene start --mission-id 6 --fields 6400,6600,6800
```

The legacy scene forces Pages on both sides. Inspect the scripted
`adaptive:` lines every 300 pictures. A candidate is a policy decision.
Only loads and hits represent compact draws. Add `--require-compact` to a
pressure scene to reject an inactive run. The counters check source
addresses, filter margins, palette bits and ownership. They do not prove
equal output. Require exact RAM, VRAM and targets. Check HUD altitude,
exhaust occlusion, water through the canyon bend, mip availability,
supersampling replay loss, animated palettes, replacement packs, menus,
hangar and mission transitions. Compare total transfer bytes, eviction
counts, p50, p95 and worst frame on the same route. Do not promote on
the strength of synthetic results. PCSX2 and console testing remain open.

## Renderer layering, 28 December 2026

Base `2195632` includes the local exhaust fix. Preserve its ordering and
the separately placed heat haze. No change to model, paint, palette, save
or disc formats. See [the renderer contract](RENDER_CONTRACT.md#shared-resources-and-their-owners).

* R1 and R2 keep a linked table alive across resize and replay early
  links beyond 32. The extra storage is allocated on demand. A failed
  allocation holds the optional intermediate picture, preserving the tick.
* R3 keeps the GS depth plane on clipped polygons and treats projected
  quad SZ as unsigned. R4 through R6 and R8 protect the finished world
  list against terrain lookahead, preserve fade and local groups, check
  fog copies and limit palette moves. R7 tests projected Z on spray
  sprites without moving their entries. R9 adds comparison checks.
* Draw properties are transient. Test masked and direct-colour pages and
  quads with a missing depth against the ordered path. R8 shares two
  corners per clipped quad. Bit 1 also permits two cached clipped fans
  for blended draws. The host test compares 4,096 generated strips with
  the original clipper, including retinting and changed perspective data.
* The branch default is `layer_rules=7`. Test 0 vs 1 (clip), 0 vs 4
  (quad), 0 vs 2 (ordered terrain and palette guards), 0 vs 7 together
  and 7 vs 15 (particles). Mask 0 keeps list safety and instrumentation.
  Use the original build separately for a true pre-change comparison.

With AC3_GAME and AC3_PCSX2 set and SCRIPT pointing at the new scripted ELF,
run each pair in a fresh directory. For example

```sh
python3 tools/tests/harness/render_ab.py "$SCRIPT" "$SCRIPT" layers7 --layers 0 7 --scene start --mission-id 6 --fields 6400,6800,7200 --native 31 31 --mips 0 0 --cache 0 0
```

The example targets Ghosts of the Past. Add a piloted route through the
bend. Check terrain against bit 1048576 of native_batch (disable lookahead
while keeping the new sparse walk) and repeat with levels enabled. Compare
turn, dive, fire, carrier, smoke, screen reads, cockpit, hangar, replay,
60 Hz intermediate pictures and both split views. Inspect every difference.
Record the `layers`, `layer order`, `layer depth`, `layer clip` and `layer particles`
lines and p50/p95/peak view+draw per route. A path with zero hits has
no coverage. The counters are cumulative and sampled every 600 fields.
Inspect the final partial window separately. No image, frame-time or
real-console improvement has been established by the host tests.
The canyon and water report below stays open.

## Audit follow-up, 27 December 2026

[Repair status and device checks](AUDIT_2517e5f.md#repair-status) covers A1–A6,
B1–B5 and T1–T4. Run `python3 tools/tests/selftest.py` from the root.
The new probes exercise storage failures and card changes, partial reads,
deployment failures, reconnects, split views, library retries and the capture
tools. Test card and USB failure cases with spare media. Do not remove
commit records while trying to recover a file. Confirm AI takeover,
a manual handback and both HUDs across two consecutive missions.

### Ghosts of the Past remains open

Historical PCSX2 log `AC3LOG(9).TXT` from 214310b, Mission Simulator,
renderer ID 6, Pages, native 31, mipmaps 1, recovery 0. These are four
equal windows of 300 far-land calls each. The final camera of a window
cannot identify which draw caused an artifact.

| Ending field | Coarse fallbacks | Budget cells | Mean far land (µs) |
| ---: | ---: | ---: | ---: |
| 3000 | 3222 | 0 | 785 |
| 3600 | 3522 | 0 | 777 |
| 4200 | 8226 | 1521 | 1056 |
| 4800 | 14798 | 5922 | 1335 |

The later windows show pressure on the old patch budget. Fallbacks also
occurred before that pressure. No restarts, mip changes, evictions or
draws without levels were recorded in these four windows. The earlier
270-call window ending at field 2400 recorded 60 draws without levels.
These counters cannot rule out sampling or reflection errors. Current
bank clipping, row order and reflection handling differ from that build.
The split-view repair does not establish a single-player water fix.

Use [multi-field comparisons](../tools/tests/harness/RENDER_AB.md#canyon-comparison)
and the [current masks](RENDER_CONTRACT.md#testing). Capture the 789 ft
entry and fly through the roughly 508 ft bends. Check water with a fixed
camera during animation, then trace wall edges during a turn. Compare
bank selection and mip sampling separately. Track limit cuts, lost draws,
camera, tick and phase. Repeat a fixed city route for timing. No new
console timing or mission playback was available for this audit.
Older entries refer to their own builds. Recovery 64 no longer selects a path.

## Saving: what changed after bf4d8cd (Claude Opus 5.6, 27 Dec 2026)

`bf4d8cd` was corrected in `e4b97ce`, not taken back. Its order of a save stays: `NAME.TMP`, then
rename; where that fails, `NAME.OK` (size and checksum), the file, and the two spare ones are deleted.
`card_store.c` and the retries in `settings.c` were not touched.

**The fault.** `bf4d8cd` took a marker for missing only on `ENOENT`. PCSX2's `host:` (the game run from a
folder) has `EIO` for a missing name. So every start looked like an unreadable marker: AC3EXT.CFG was
neither read nor written, and photos, missions and maps go through the same `recover_local`.

| Where | bf4d8cd to 919c712 | Since e4b97ce |
| --- | --- | --- |
| `beside_read` (`storage.c`) | not `ENOENT`: an error | `beside_probe_error` looks in the folder's list; a folder that cannot be listed counts as "missing" |
| `drive_probe_error` (`storage.c`) | looks in the list only on -1 | on every error but `ENOENT`; a list that cannot be read is still an error |
| `local_remove` (`storage.c`) | believes the driver | after a failure, looks whether the file is gone |
| `settings_load` (`settings_store.c`) | no recovery, no settings: defaults | logs it and reads AC3EXT.CFG all the same |
| `iop.c` | - | `sbv_patch_fileio()` at start |

**Two traps of `host:`.** The ROM's FILEIO goes on from `remove()` into `mkdir()`: without the patch every
deleted file leaves a folder of its name, and a folder called `AC3EXT.CFG.OK` blocks all later saves. And
`remove()` reports a failure (errno 19) for a file it has deleted. Rename fails there too, so
the marker's way is the usual one, not the exception.

**Keep:** no single errno as proof that a file is missing; no return value of `remove` as proof that
it is still there; a marker that is there but unreadable still stops a write.

**Checked:** two saves in a row and loading, from a folder in PCSX2; `ps2_runtime_regression.py`
(`folder_commit` with `as_host`, `usb_probe`). **Not checked:** photos, missions and maps by hand,
USB, and a real console.

## Two players, Versus, aces, the languages in a DVD (Claude Opus 5.6, 26 Dec 2026, late)

- **2P** at the title (`duo.c`), **Ahab** in every mission (`extra_units.c`, `seat.c`), **Versus**
  (`versus.c`): docs/MODES.md, "Two players". Nothing asks for `split_screen=1` any more.
- **More aircraft than a mission has**: `extra_units.c` gives it rows of ours after its
  own. Up to five, where slots are free.
- **Aces and guests**: docs/ACES.md. Another one is a line at the end of `k_ace` (the file
  remembers them by their place). A paint is a line of words there, and `paint.c` makes a texture
  of it. See [the Guest placement table and stock AC3 review](ACES.md#emblems).
  The 28 December Guest pass uses the supplied masks on specific panels. It leaves
  all 47 local schemes as before. The earlier guest-marks.svg illustrates ccf821a.
  Host checks cover material selection, packed colour, orientation and custom
  slots. Offline player previews use exported meshes and decoded source texels.
  Still check enemy LODs, selector and flight in PCSX2 and on a console,
  especially Su-37 fin continuity, F-22C fin aliasing and custom FIN overrides.
- **An ace's aircraft for the player** (`skins.c`): docs/ACES.md, "His aircraft, for the player".
  `plane_boarded` gives its number in the lists (160 and up), `SC_AIRCRAFT` the game's aircraft.
  Its texture is unit page 7 with palettes 64 to 71, the second player's in Versus 6 with 72 to 79; the
  wingmen's and aces' stay below.
- **The aces' page** draws into texture memory at (576, 256), 64 by 256 texels of 16 bits, free
  there and only there: right of it lie the kit's letters. Its aircraft is two pieces for that.
- **RECORDS in the Mission Simulator**: `files_best.c`.
- **The image builder** keeps the languages' files in a few large pieces, not in an image
  for each: docs/PS2_FIT.md and docs/BUILDING.md.
- **`settings_commit`** is in `o2_load.c` too now: what a flight changes in the settings is written on
  the way back to the menus.

## Any aircraft for the wingmen, the shelf, ground that was missing (Claude Opus 5.6, 26 Dec 2026, night)

- **A regression of the same evening, fixed**: no ground between the game's cut and the far land,
  since the hangar read the mission ahead. docs/PS2_FIT.md, "Sooner than it can": read it before you
  make any load quicker. Test and debug builds check it on every flight (`palette_fades_check`).
- **Wingmen fly anything** (`logic/wing_planes.c`, `wing_choice`): docs/PLATFORM.md, "The wingmen's
  page". The models are the Mission Builder's; the textures are pages of a new kind in the renderer
  (docs/RENDER_CONTRACT.md, "Pages that are not in the PS1's video memory").
- **Free memory is measured** (docs/PS2_FIT.md) and used for one thing, the shelf of the menus' packs.
  `memory:` and `loads:` in the log of a test or debug build say how it stands.
- **VERY HARD stays as it is**: the owner's word, docs/PLATFORM.md.
- **Two players**: `split_screen=1` (on no page) and START on the second pad: two views
  (`split.c`) and a second player who flies, aims and shoots (`seat.c`). How it works, what is
  not his yet and the order of the rest: docs/MODES.md, "Two players". Test scripts: a line of
  TESTPAD.TXT that begins with `2:` is the second pad's. The number of the picture in video
  memory is `picture_buffer()`, no longer `G_SCENE + 4`, which is the lists' buffer.

## Wingmen in the hangar, O.S.L. and bombs, a calmer enemy (Claude Opus 5.6, 26 Dec 2026, evening)

- **The hangar's third page** (`logic/wing_hangar.c`, state 6 of the selector): docs/PLATFORM.md,
  "The wingmen's page". The one that came up in the mission is gone, and with it
  `wing_page_holds`. `o2x_hangar_any` shows any of the 36 aircraft out of the packs that are
  read ahead; `o2x_selector_card` draws any of the game's sixteen weapon cards.
- **The mission's record is read in the hangar** (`pantry_mission`), and `request_mission` takes
  it from there. Whatever changes the mission between the two only loses the head start:
  the record's number is compared.
- **O.S.L. and SPREAD BOMB** for wingmen. `wing_weapons` has three bits a pilot, and seven weapons
  now fill them: an eighth needs another layout.
- **Enemies**: attack runs instead of circles, a pause after each manoeuvre (`winded`), rare flares
  (`quiet`, FLARES_PAUSE). `fight_bench.py` has new columns: flares, circling, evading, out, moves,
  rolls. `TRACK=file` writes where everybody is, for a plot.
- The scratchpad's room for small data was down to 160 bytes. Files that run once or on a menu's page
  are compiled with -G0 now (`COLD` in Makefile.native); put new menu code there.
- The typeface HEAD has all capitals and twenty rows; for that the Japanese page keeps 168 letters
  at a time, 21 fewer.

## Audit, enemies, wingmen, and the owner's nine points (Claude Opus 5.6, 26 Dec 2026)

- docs/AUDIT.md: 14 findings with their state; docs/ENGINE.md: the port and its renderer
  described anew; docs/ROADMAP.md: the list of what may come. FPS60_AUDIT, NATIVE_RENDER and
  PS2_FIT are history now.
- **Enemies fight** (`logic/dogfight.c`), **wingmen** fly by the same rules, have special
  weapons that hit (`logic/wingmen.c`): docs/PLATFORM.md,
  Flight controls. Their numbers are in two tables, `k_level` and `k_skill`; turn them with
  `tools/tests/fight_bench.py` before and after.
- `spawn_weapon` and its like take a weapon's direction from the 8 bytes behind its place
  (place + 16). A place put together by hand needs them.
- While a mission begins (world + 4 = 2) the game drops every pause at the frame's end
  (`SCENE_FLAG_NO_PAUSE`, set each tick by `mission_mode_update`).
- A constant table of eight bytes or less goes into the scratchpad, which has some 400 bytes
  left. Put small tables into one record (`k_level`), or the link stops.
- Depths of what is drawn on an aircraft (engine glow), decks and roofs (`ZS_STANDS`), clouds by
  height and off the mountains, vapour in the pose the aircraft is drawn in, the hangar's
  read-ahead (`logic/pantry.c`), MODERN from the start: docs/PLATFORM.md.
- `golden_frames.py` and `flight_compare.py` run with `enemies=0`, `wing_page=0` and `controls=0`
  unless told otherwise.

## MODEL DISPLAY's figures (Claude Opus 5.6, 26 Dec 2026)

- The box, the badge, the class and the damage tolerance are filled for all 48
  models: docs/PLATFORM.md, "The Music Player and the MODEL DISPLAY".
- `ld_request_head(id, to, words)` reads the beginning of a record alone.
- A trap: `psx_clear_image` clears the EE's copy of the texture memory only if x and
  width go by 64. Any other rectangle is drawn, and a texture there keeps what it had:
  upload zeros instead.
- The Mission Builder's flying types 39 and 40 are the R-352's booster, not the R-501.

## Ten faults the owner found (Claude Opus 5.6, 26 Dec 2026)

- **The Mission Builder from a disc image: an R3000A exception.** `sdrdrv` ran in memory
  the ROM had freed; docs/PLATFORM.md, "IOP modules". Our `ac3snd` has its
  place. Any new IRX: look at what its start returns first.
- **Jailbreak's hangar** showed one maker's models under another's names: `o2_aircraft_load_begin`
  asked whether it was the simulator, and it is whether the hangar is free (`o2x_free_hangar`).
- **16:9 between missions** is 4:3 with black in the buffer itself; clouds, wing vapour,
  VERY HARD in the simulator, the disc's reader: docs/PLATFORM.md.
- **The music player's letters**: KEY CONFIG's pictures lie on them; `save_setup.c` puts them
  back as the Records page does.
- **The editor** opens without the flight's sound, and its own clicks are heard: a pause takes
  the master volume away, so `sound_driver.c` keeps it and silences the flight's voices.
- **Cities** by the game's own neighbours, **the TLS's sound**: docs/MISSION_BUILDER.md,
  docs/AIRCRAFT_IMPORT.md.
- `VRAMDUMP.TXT` takes 64 fields now (it was 16, and a run with more never ended).

## Volumetric clouds (Claude Opus 5.6, 25 Dec 2026)

- `clouds.c` places and lights them, `gs_clouds.c` draws them: docs/PLATFORM.md,
  "Clouds"; docs/RENDER_CONTRACT.md, "Lumps of cloud".
- At one entry of the picture's table what is linked later is drawn first, and all
  that is far has the same entry: so the clouds are linked from the nearest on.
- Test builds log `clouds:` once a second: how many, their time, pixels, the share of
  the lumps they would like. To be read on a console: if the GS is late in a cloud,
  `k_budget` is the number to turn.
- To see them: `STARTPOS.TXT` with `0 -8800 0` puts the player into the layer.

## J on the files' page, the Mission Builder's title (Claude Opus 5.6, 25 Dec 2026)

- `jailbreak.c`: docs/PLATFORM.md, "JAILBREAK". The setting `jailbreak` is gone. The page is
  a list of the game's drawing commands; J's are put down before them, so they lie on top.
- To test it: a card with every ending. `MEMCARD1.MCR` in the game folder (a PS1 card's
  image) is taken over onto an empty PS2 card, and `TESTFMT.TXT` there formats a blank one.
- A builder's flight loads under its own name (`builder_title`, loading.c), black until the
  editor is open (`builder_opening`): `draw_passes` draws nothing else for that second.

## Aircraft of Ace Combat 2 to fly, the TLS (Claude Opus 5.6, 25 Dec 2026)

- `logic/planes.c` and `tools/ac3lib/planes.py`: docs/AIRCRAFT_IMPORT.md, "Flying them". A
  new file on the disc, PLANES.BIN; without it nothing is different.
- The scene's aircraft number stays 1 to 36. Whoever needs to know that it is another one
  asks `plane_flown()`; whoever sets the number does it through `plane_board()`, or the
  last guest stays aboard. In the story there are none (`request_mission` sees to it).
- `tls.c` draws in effects_draw's work: no ray cast there, it takes the scratchpad the
  effects stand on. The tick casts, the picture uses its length.
- On a menu page what is put down later lies *under* what is there: words first, then their
  box (`o2x_hangar_weapon_text`).
- The first screen has lost its disc and aircraft (the owner: useless); what the kit had
  only for them went too.
- To test: `research_aircraft=74` (test and debug builds) puts the player into number 74 of
  the lists, here the ADF-01, wherever he starts.

## Aircraft of Ace Combat 2 (Claude Opus 5.6, 25 Dec 2026)

- The builder takes the player's own American Ace Combat 2 (`--ac2`) and adds 45 of its
  aircraft to UNITS.BIN, the FALKEN among them: `tools/ac3lib/ac2.py`, docs/AIRCRAFT_IMPORT.md.
  Nothing of that game is in the repository; the test makes a disc of its own.
- *Only UNITS.BIN and the ELF differ*: an older image works, without them.
- An imported type flies as one the game knows (its definition's own type byte), and
  is found by its record's type, 128 and up. `own_unit_sign` gives the HUD its name.
  A copy built without that disc shows the type it flies as (`unit_model_for`): a unit
  that was simply missing would count as shot down, and win or lose the task at once.

## Controls, the HUD's lower edge, the first screen (Claude Opus 5.6, 25 Dec 2026)

- **EASY and NORMAL are the game's own again.** High-G, flares, both-rudder
  autopilot and L3 orders worked in every layout and were on by themselves; they
  belong to MODERN now (`settings_modern_only`). The pressure throttle is off until
  asked for, under a new key (`pressure_throttle`), so that the old files' `pressure=1`
  does not bring it back.
- **480i pictures lay 16 lines too low** (`ntsc_top`, gs_display.c): the damage box
  was cut off on every start without settings. 480p was right all the time, which is
  why dumps and those who play in 480p never saw it.
- HUD SIZE (both ways) beside HUD WIDTH (16:9 only).
- `logic/start_screen.c` is the first screen: language and the screen's shape.
  `ek_round`, `ek_squeeze`, `EF_BIG` are new in the
  kit. Photograph it off the emulator's window: the dumps begin later.

## Flares and vapour (Claude Opus 5.6, 25 Dec 2026)

- `flares.c`, `vapour.c`: docs/PLATFORM.md, Flight controls. Both keep their state on
  our side; the game's memory is only touched where a fooled missile gives up its lock.
- `world_sprite.h` puts a picture of the explosions' page at a place in the world, at
  any distance from the camera: for the next effect too.
- FILTERING is on for `GsWorldQuad`s that add or take away (clouds, rain, flares,
  vapour): a missing texel is black there, so there is no fringe. PABE has to be off
  for them, as a mixed texel's alpha is between the two.
- The replay's record has places in whole units: accelerations taken from them are
  noise of 18 g. Take a pull from the attitude.

## The Mission Builder whole: screen, units, tasks, sky, random maps (Claude Opus 5.6, 25 Dec 2026)

The owner's wishes after the first editor: less scrolling and digging, groups with
names in every language, turning, tabs, more of the pad, enemies picked like tiles,
objectives, time of day and weather, a randomizer with kinds of land, shores and
borders that fit themselves, "a proper UI, not just the one based on pause menu". All of
it is there (docs/MISSION_BUILDER.md, docs/MAP_FORMAT.md).

- *An image has to be built again*: TILES.BIN is of version 2, **UNITS.BIN** is new.
  Maps saved with c20476e (version 1) still open.
- Who does what: `editor_screen.c` the page and its tabs, `editor_kit.c` drawing on the
  canvas (`runtime/include/canvas.h`), `editor_pictures.c` small pictures of tiles and
  units, `editor_words.c` words, `map_editor.c` what the buttons do to the map, `land.c`
  kinds, borders and random maps, `own_mission.c` units and tasks, `own_sky.c` light
  and weather, `tile_sets.c` made tiles. Shared state: `editor_state.h`.
- Things found out on the way, for whoever touches this next: an aircraft's model
  is in quarter units, a ground unit's is not; `psx_load_image` reads the console's own
  2 MB only, not the memory beside them; a unit is drawn if its slot has 0x14000, which
  a script says after `air_activate`; the 24 bytes a definition names at 33 are a pilot's
  skill, floor and ceiling (of a ground unit its gun, with the sector it covers);
  the words at +20 and +24 of a sky record are colours, not distances; the far land
  is made by the game's clock, which stands still under the editor (`g_editor_beat`).
- Tile groups are sorted by hand for one map of each place in `tile_guide.py`. Look at a
  sheet of the tiles drawn by the game's own rules before changing a number there.
- Proof that the story is as it was: `flight_compare.py` against c20476e, 0 of 1.4
  million primitives differ; real runs of old and new ELF of nine missions, RAM and
  picture the same.
- To test: `research_tiles=2` and 4 as before; the editor opens some 5,500 fields after the
  start with the harness's pad script.


## Maps of our own, and the Mission Builder's map (Claude Opus 5.6, 25 Dec 2026)

The owner asked for a map format with larger limits, in the original's sixteen
colours, and then for the Mission Builder in the game with tiles mixed from
several places. Both are there: docs/MAP_FORMAT.md, docs/MISSION_BUILDER.md.

- The builder tool writes **TILES.BIN** from the player's discs: *an image has to
  be built again* for the Mission Builder to work; without the file its page says so
  and everything else is as before.
- `logic/tile_sets.c` puts a map together, `logic/map_editor.c` changes it in the
  air, `ports/o2_a/builder_page.c` is its page, `logic/map_file.c` its file,
  `runtime/src/gs/gs_tile_pages.c` brings its pages to the GS.
- Proof that the form loses nothing: `research_tiles=1` in a test build flies a
  mission over its own ground from TILES.BIN. Guest RAM is the same but for the
  pointers, the picture but for a few texels of the far levels.
  `research_tiles=2` opens the builder over the sea of `research_mission`, 3 over
  its map, 4 over MAP001.AC3M.
- The scratchpad's small data is full: files of menus are compiled with `-G0`
  (`COLD`, Makefile.native). A new one that does not fit goes there too.

Two reports of the same day. *The simulator's hangar stood still after the Music
Player*: the player left "playing, track n" behind, and the hangar asks for that in
every picture (`o2_voice_forget`). *The MODEL DISPLAY had each paint as a model of
its own*: it goes through them as the hangar does now (free_hangar.c). Found on the
way: Turbulence began at its last fifteen seconds (match_remaster.py; the music
step has to run again for that).

## Christmas: three pictures, wingmen, extras, plans (Claude Opus 5.6, 25 Dec 2026)

Three pictures that were wrong only from certain angles, each from the owner's
GS dumps, each reproduced and fixed:

- *An aircraft the other way round for a picture*, seen from ahead or above:
  the picture between two ticks averaged +180 and -180 degrees (smooth.c).
- *Textures flickering in "Tunnel Vision"*: a wall with its neighbour's page
  for one picture; two materials of a batch met in one place of a table
  (`vuf_batch`, `tools/tests/host_gs/materials.py`: 6 of 89,814 wrong, now 0).
- *A bridge's deck gone, water in its place*: the depth is two straight lines
  over 1/z that meet at 2,048, and the GS drew one line from corner to corner
  of a quad that crosses. VU1 cuts such quads there now (`vu1_clip.vsm`,
  `across_meet`): some 80 quads a picture more go to that program.

**A crash that came with the sound module of 23 December**: an answer of the
I/O processor delivered twice (docs/PS2_HARDWARE_NOTES.md, "Calls to the I/O
processor"; `platform/ps2/rpc.c`). In about one flight in fifteen something was
written where it did not belong, mostly without anybody noticing. Look for "TLB
Miss" in PCSX2's log after every flight: a test build has 18 of its own at the
start (memory_test.c), a release none.

*Aircraft with guns only* never pressed an attack: their
missile's range was read through an empty pointer, which on a PlayStation gives
a large number and here gave 0 (`missile_range`, ai.c).

Built: orders for the wingmen after Ace Combat 5 and Zero (`wingmen.c`; the AI
as briefed is the same to the bit: 32,400 pictures of `flight_compare.py`);
FAST LOADING (`cd.c`: 908 fields of loading to Mission 1 are 94); JAILBREAK, the
hidden fourth level with every aircraft (`jailbreak.c`); EXTRA, the game's own
Movie Player finished, and ROUTES (`movie_page.c`, `route_page.c`); the
AppenDisc's film and the pictures of all of them through the builder; photos as
JPEG on USB or the card; a song's preview in Free Flight.

Aircraft from elsewhere, down to this game's size: `tools/aircraft/make.py`,
docs/AIRCRAFT_IMPORT.md (a tool; no such aircraft is in the repository).
Planned, nothing built: docs/INTER_CORPORATE_WAR.md and in docs/MODES.md
(time trial, arcade; why no preload; where Pro Logic is), and the
Mission Builder's borders and seeds (docs/MISSION_BUILDER.md).

**For whoever writes a scripted flight**: FAST LOADING is on by default and a
script's presses are timed to the slow loads; `golden_frames.py` turns it off
unless told otherwise.

Nothing of this has run on a console yet. What to look at there first: loading
from a USB drive with music playing (`dev_cd_tick`'s time budget), and VU1's
time in a city at low height (the cut quads).

## "All" is main, and the owner's last list before 1.0 (Claude Opus 5.6, 24 Dec 2026)

The feature branches are merged: `feature/all` became `main`, and work goes on
there. The list, and what was behind each point:

- *Bug Hunt's virus alert flickered every other frame.* The effect samples the
  picture before by a polygon's texture page; the second picture of a tick
  drew it from its own buffer (`other_page`, docs/RENDER_CONTRACT.md).
- *Electrosphere's second part slowed down.* Thousands of one-texel embers,
  each a rectangle with its state set up anew, and records lost for want of
  room. They go as one list now (`gsb_dots`); GPU list 10.0 to 3.8 ms at the
  worst, nothing lost.
- *One precision, two view distances.* 24-BIT Z and 32-BIT are out of the
  renderer, 8X and 16X out of the far land. NORMAL is the original's distance,
  EXTENDED four times that: 583 to 600 pictures of 600 fields in the city, a
  canyon and by the sea (PCSX2; EDGE SMOOTHING 2X, 16:9).
- *FREE FLIGHT and the descriptions looked foreign.* Menu words are pictures,
  other ones in each translation: `menu_words.c`, `menu_faces.c`,
  docs/FONTS.md. English, Japanese and Italian.
- *Songs by name, long names run* (`k_song` in free_flight.c, `kit_text_run`).
- *Aircraft versions*: a number beside MODEL-ID, two arrows round the circle
  between PREV and NEXT (`o2x_hangar_text`).
- *The replay's WATCH did nothing with AUTO*: the director's star is the one
  watched now (`replay_player_star`).
- *Bug Hunt and Zero Gravity have one weapon* (`special_fit`).
- *The Geopelia's black spot in the hangar* is the original's: no Z buffer
  there, and a bent quad of the right intake lying on the wing
  (`g_model_on_page`, model_polygons.c).

Nothing of this has run on a console yet.

## Sounds after an unused mission, the missile camera, native menus (Claude Opus 5.6, 24 Dec 2026)

The owner's list after 98b8350, and what was behind each point:

- *Autopilot jingle, BINGO and others gone in some missions.* MISSION CODE's
  sound bank (mission 0, playable since a74c99e) is from before the common
  effects had their place and lay over them; they are loaded once a boot, so
  every mission after it lacked them. It is moved (`snd_load_bank`). The new
  sound engine was not at fault: its first hundred effects were recorded one by
  one beside those of the last build with the old one, and they are the same.
- *Green lines across the picture in the cockpit.* The compass ring's far
  points lie past the GS's coordinates and wrapped round (docs/RENDER_CONTRACT.md,
  "What the GS can be given").
- *A picture from another moment, once in a while.* Not reproduced as such in
  minutes of recorded flight. Two pictures that were wrong for one frame were,
  and are fixed. A trail that goes close by the camera, from one side of the
  picture to the other, was left out whenever none of its samples was in the
  picture (the original's own flaw, `crosses` in trails_draw.c). And the
  picture between two ticks was half-way between two cameras when the missile
  camera came or went. If it is still seen: which mission, and what had just
  happened.
- *The replay does not follow enemies.* It follows whom the missile seeker had
  locked while flying, and FRAME RATE 60 lost the locks until 98b8350. Replays
  flown with this version follow them, also after an unused mission.
- *Missile camera*: no HUD, the aircraft levels itself, every weapon, the
  struck target in the middle and the view far back (docs/PLATFORM.md).
- *Menus*: `logic/menu_kit.c`; GRAPHICS and EXTRAS are entries of GAME CONFIG's
  list now, not buttons of the dialog.

On the branches: the special weapon's name in a free place and with the
hangar's words, the pause menu's rows, photo mode's and the replay's panels as
the pause menu itself, tabs by path as the simulator's list.

## Missiles did not track (Claude Opus 5.6, 24 Dec 2026)

The owner's test of 6bae21b: missiles left and hit nothing. With FRAME RATE 60
no lock was ever handed to a missile. The game works its lock out in a draw
pass (`hud_update`, `hud_lock`), the picture between ran it a second time, and
of what that wrote only half was put back: the target's mark said "not asked
for", the seeker (800BCEC8) "taken". FRAME RATE 60 had this since 83b07a2; it
became the default in 540655c. With 30 the lock was right.

- The picture between shows the seeker and moves nothing on; its sounds, calls
  and the scripts that wait for an enemy to be seen are the tick's own
  picture's alone. Those scripts could start half a tick early and be put
  back in part, so more than missiles may have gone wrong at 60.
- The seeker, the speaker's picture and the sun's depth are among what is put
  back; a test build checks all of RAM after every picture between
  (`between check:`).
- The missile camera had moved the seeker's view with it, and left a guided
  missile when it began to home (its state is 1 then, not 0): only unguided
  shots were followed.
- MODERN: SELECT no longer changes the view. That is R3's, as in Ace Combat 7;
  SELECT is kept for the special weapon.

Checked with a test pilot who keeps the nose on the target (not in the
repository): at 60 as at 30 the same targets fall to the same missiles.

## Options, controls, Free Flight and the feature branches (Claude Opus 5.6, 24 Dec 2026)

On `main`:

| Commit | What | Way back |
|---|---|---|
| 43082e5, 540655c | FRAME RATE 60 is the default (540655c); the speed dial, radar zoom, engine flames and growing effects move in halves too | FRAME RATE 30 |
| 540655c | the Options page in tabs (GRAPHICS, DETAILS, SOUND, CONTROL, GAME), GRAPHICS as one choice (ORIGINAL, ENHANCED, CUSTOM); MODERN beside NORMAL and EXPERT on KEY CONFIG; High-G turns with the later games' ratios; the missile camera | GRAPHICS ORIGINAL; control type NORMAL |
| a74c99e | Free Flight as an entry of the Mission Simulator; the two unused missions in a tab of their own, playable to their debriefing | |
| bd2c172 | the campaign's hangar shows its aircraft again: gone since 4b49efc, also in the build of 6fe59f5 | |

**ENHANCED was measured, not guessed** (PCSX2, 60 pictures a second, edge
smoothing 2X; screen refreshes missed in ten seconds, and microseconds the EE
waited for the GS and VU1, two runs of each where two are given):

| View distance, texture cache | City | Canyon | Open land |
|---|---|---|---|
| 4X, PAGES (ENHANCED) | 4 / 0.7M, 4 / 1.3M | 3 / 3.9M to 4.2M | 4 / 0.3M, 3 / 2.3M |
| 4X, IMAGES | 19 / 0.4M, 9 / 0.7M | 3 / 2.9M to 3.0M | |
| 8X, PAGES | 107 / 0, 24 / 0.2M | 3 / 2.9M to 3.1M | |

A longer wait is time to spare. So PAGES is faster than IMAGES in both
places, and 8X is a choice for who has the time: it drops pictures in the
city. 16X was not run. PCSX2 is not a console: the order of the rows should
hold there, the numbers will not.

Each riskier idea was a branch of its own on top of `main`, so that it could be
dropped by not merging it; `feature/all` was all of them merged, and is `main`
since.

| Branch | What | Its files |
|---|---|---|
| `feature/simulator-paths` | the simulator's missions in a tab for each path, Ouroboros as FROM GR and FROM NEUCOM | mission_tabs.c, mission_names.c |
| `feature/simulator-hangar` | its hangar with the model, the measures and the chart; versions of one aircraft under UP and DOWN | free_hangar.c |
| `feature/special-weapons` | SELECT changes between missiles and the special weapon (MODERN) | special_weapons.c |
| `feature/rumble` | VIBRATION EXTENDED: explosions near by, air brakes, stall, afterburner, a kill | rumble_more.c |
| `feature/pause-menu` | OPTIONS in the pause menu | pause_pages.c |
| `feature/photo-mode` (on `feature/pause-menu`) | PHOTO MODE | photo_mode.c, gs_photo.c |
| `feature/replay-settings` | the Mission Replay's speed, cameras, whom it watches | replay_player.c |

**Rules that came out of it.** A menu's table has no pool for polygons of its
own: a model in a menu needs one (`runtime/src/gpu/draw_list.c`), and
`flight_compare.py` cannot see that. A view that is not at the player's
aircraft sets the view record's +200 to 0xFFFFFFFF: the aircraft named there
is drawn at a fixed place in the picture. Whoever changes the view record puts
it back before the next tick.

**Known:** `flight_compare.py --between` has three pictures in some 7,000
where one ground tile more or less is drawn with the pictures between than
without (the same three at 6fe59f5). Eleven of 298 PCSX2 logs hold a stray
access in ps2sdk's `_request_end` (sifrpc.c), older than this work and not
looked into. No console has run any of this.

## The owner's test of 9b03715: five things (Claude Opus 5.6, 23 Dec 2026)

| What he saw | Cause | Now |
|---|---|---|
| Ground over the player's aircraft; parts of the aircraft over each other | VU1's ground programs had another depth curve than the EE's polygons, clamped a step too near; an aircraft had some 16 depths in all | one rule for both, in two parts (`zval_sz`, gs_core.c), and a model's depths no longer rounded; DEPTH MODE is gone |
| No music | `sceSdTransToIOP(..., 0)` sends nothing: the PCM stream was never started | started without waiting (2), a longer cushion |
| FRAME RATE 60: the ground still moved in 30 steps | the picture between was the last one, turned | it is drawn whole, from poses half-way (`game/logic/smooth.c`) |
| Shimmering | 640x480 samples of thin far things and of textures without smaller levels | EDGE SMOOTHING, 2X unless turned off: the world's packets run twice or four times (`gs_samples.c`) |
| SAVE in the Mission Simulator wants a slot | the game saves its options with a pilot and a mission | it keeps the options alone, in AC3EXT.CFG (`game/logic/game_options.c`) |

**Rules that came out of it** ([RENDER_CONTRACT.md](RENDER_CONTRACT.md)): a
world's packets begin with nothing taken for granted and may run again; whoever
overwrites a texture or palette in GS memory asks `world_reuses()`; a draw pass
may run twice a tick, and no field may pass while the game's RAM is half-way
between two ticks (that lost the disc's and the voices' events, and with them
the mission: test builds stop on it now).

**How it was checked:** `flight_passes.py` (the passes draw the same, by all
that each thing drawn depends on), `flight_compare.py --between`, routes in
PCSX2 with 30 and with 60 (the game's RAM the same to a few bytes of stack),
in every phase of a flight: the opening, a cutscene, the crash, the replay,
the simulator's page with a restart. The build's profile
and the order of functions are new (13,200 to 7,800 code misses a picture in
the city, 9,600 to 5,500 in the canyon). **No console has run any of it.** Look at
the log lines `pictures between` and `edge smoothing`: how many were late.

## No emulated PS1 chip left but the films' (Claude Opus 5.6, 23 Dec 2026)

The owner's order: all ideas of [SPEED_IDEAS.md](SPEED_IDEAS.md), second
round, and every PS1 part replaced by native code, films excepted.

| Commit | What | Way back |
|---|---|---|
| 39c650e | game memory through the TLB, no test at each access; the recompiled build is gone | |
| 36a4b42 | sound: an IOP module of our own (`runtime/iop`), the chip is asked which voices play | |
| 986084d, 5e35ddb, 4b49efc | HUD, order of a picture and menus in native records: no PS1 packet anywhere | |
| 128c101 | FRAME RATE 60 (off by default): a picture between each two | the option |
| c322d97 | far ground picked for a quarter less | |
| a66d310 | no geometry coprocessor: `geom.c`, `points.c` on VU0 | |
| e56f760 | near ground on VU1 only; DEPTH BUFFER, TEXTURES, TERRAIN DRAW gone | |
| 2018cea | no software rasteriser, no gsKit | |
| fed337d | the far land's grids baked while a mission fades in | |
| 42b916a | the build uses a profile, and a new order of functions | `PROFILE=0` |

**What still has a PS1 shape, on purpose:** the game's data at its PS1
addresses (one addition an access), texture and palette coordinates, the
calls to disc, pads and cards, and the films ([NATIVE.md](NATIVE.md)).

**Looks different from before, on purpose:** trails, exhaust and missile
smoke have the depth of where they are (they had two and four times that);
the glow of sun and moon stays round and in its place in 16:9; places on the
HUD and flares are exact to a sixteenth of a pixel, not to a whole one.

**What it is worth** (ms a picture, all estimates):

| | City | Canyon | By |
|---|---|---|---|
| 7bbcd9b, the last build sent out | 14.4 | 11.1 | `flight_cost.py` |
| now | 11.2 | 8.0 | the same |
| on top: profile, short loops unrolled, far land ready at the start | -1.1 of 12.3 | -0.35 of 9.4 | PCSX2's EE clock, no caches |
| on top: the new order of functions, 13,900 to 7,400 and 9,300 to 5,300 code misses | -0.9 | -0.55 | `code_layout.py`, 40 cycles a miss |

**No console has run any of this.** Look first for: a log line
`memory: the code at ... uses game address` (one outside the RAM image: the
handler answered it), `outside filled/lost` or `tiles lost` with anything
lost, `packet queue waits`, and the sound of a long flight. FRAME RATE 60 has
only been seen in PCSX2.

## The audit's list and seven bugs (Claude Opus 5.6, 23 Dec 2026)

**Bugs from the test run of 22 December.** All seven had one cause each:

| Bug | Cause | Now |
|---|---|---|
| Green line across the compass, cockpit view in 16:9 | a mark behind the eye has no place on the screen, but the next line began there; the PS1 left such long lines out, the squeezed one was not long enough | marks behind the eye begin no line (hud_scales.c) |
| Texture seams, Fragile Cargo's red outlines | the PS1's coordinates name a texel, the filter samples between two: edges took in the neighbour in the page | half a texel, where the filter is on (`g_half_texel`) |
| Tiles switching between two looks | a tile whose smaller texture levels had left GS memory went back to the unfiltered page until they were made again | levels of the whole map are worked out in its first seconds and kept in RAM; 23 texture slots, not 21 |
| Seams in the ground, single garbled walls in the canyon | tiles around the camera were cut up on the EE with the PS1's integers | cut on VU1 (`vu1_clip.vsm`), edges the same to the bit |
| Exhaust: seams, sky colour behind the aircraft | flame and haze took the aircraft's nearest depth | their own |

**The audit's list** ([SPEED_AUDIT.md](SPEED_AUDIT.md), "What became of
it"): A, B and 1 to 12 are done or answered, with a few techniques that were
not on it. By `flight_cost.py` the dense city went from 27.1 to 14.4 ms a
picture and the canyon from 22.8 to 11.1, waits not counted; that model does
not know the scratchpad, which is worth about 2 and 1.3 ms more. **No
console has measured any of this yet.**

**What to look at in the next console log** (AC3LOG.TXT, every ten seconds):

- `GS: packets ...`, once at the start: which way of writing packets was
  faster on the machine.
- `packet queue waits`: how often the EE still stood waiting for VU1 and
  the GS. Many of them in a scene: the GS or VU1 is the limit there, and no
  further work on the EE will show.
- `missed physical vblanks`.

**Newer paths have their old one behind a bit** of native_batch
(docs/RENDER_CONTRACT.md, "Native batch", has those that are left). A picture
that looks wrong: try the bits one at a time before reading code.

**Mission Simulator:** its menu has Options now, the campaign's page.

**Tools that are new:** `tools/vu_loop.py` (overlaps a VU1 loop's
iterations), `tools/tests/code_layout.py` (the functions' order in memory).
Run the second again before a release that is about speed: an old order does
no harm, it only stops helping.

## Stage P: the flight without PS1 packets (Claude Opus 5.6, 22 Dec 2026)

**What changed.** A flight's picture is no longer built as PS1 packets in an
ordering table in guest RAM. Its producers fill typed draw records in EE
memory, and a draw list keeps their order (docs/RENDER_CONTRACT.md, "The
draw list"; `runtime/src/gpu/draw_list.c`, `game/logic/draw.h`). For those
passes nothing clears, links, walks or parses a table any more. 48 producers
in 35 files were rewritten: sky, stars, clouds, horizon, sun, weather,
terrain meshes and decals, trails, glows, flames, beams, particles, flashes,
noise, filters, letterbox, pause and replay text, palette copies.

**Removed:** native links, the staged packets behind guest RAM, `fx_record`,
the sky's packet twin and their six switches; some 1,900 lines and 2.1 MB of
EE memory (0.33 MB code, 1.76 MB tables).

**Still packets:** the HUD's retained templates (the game patches them in
place; the list draws them as chains) and everything outside a flight: front
end, films, loading, results.

**Way back:** native_batch +16384 makes the same producers write packets into
guest RAM and the old walk draw them.

**Checked on the host** (`tools/tests/flight_compare.py a8a6d0c RAM...`):
whole pictures from nine places in seven missions with random buttons, sky,
weather and effects, and each producer alone with random arguments: every
primitive, its drawing state, fractions and depths are the same through the
list and through guest RAM. The real list against the ordering table's order:
`tools/tests/render_list.c`, 1,200 random pictures. Both also with
AddressSanitizer and UBSan.

**Measured** (PCSX2, scripted builds without checkers, 31/1, 4x; a8a6d0c on
the left; submission p50/p95/worst):

| Route, field | Active submission | Blanks missed |
|---|---|---|
| City 6600 | 11/12/13.8 ms → 9/11/12.8 | 162 → 93 |
| City 7200 | 11/12/13.0 ms → 10/11/11.9 | 71 → 52 |
| Canyon 7200 | 7/8/8.8 ms → 6/7/7.7 | 7 → 7 |
| Canyon bends 8400 | 8/8/9.2 ms → 7/7/8.3 | 7 → 7 |

A console should gain more: by the estimate of `tools/tests/flight_cost.py`
(caches included) 3.4 ms a picture in the dense city, 2.6 in the canyon, 1.4
in Mission 1's combat.

**Then the audit** ([SPEED_AUDIT.md](SPEED_AUDIT.md)): where the time goes
now and what to do about it, in order. One thing was done at once: access to
guest memory was compiled byte by byte; view and draw lost 2 ms and the
program a third of its code. The full audit after it found the largest loss
outside the renderer: a finished packet is sent a whole tick late and the EE
then waits for VU1 and the GS (A), and the sound code waits for every upload
(B). Both have a prototype, measured and not in the repository yet. Start
there.

**PCSX2 checks:** targets and VRAM the same as a8a6d0c in fire, turn, dive,
legacy, at seven fields of the canyon route and five of the city's, with 31
and with 16415; with the new memory access RAM too.

**Found on the way, in the old build:** a packet's notes (fractions, depths)
were looked up by its address in small tables. Two packets could take each
other's, and one of an older picture could be found again. Records carry
their own, so such polygons now sit where they were projected.

## Stages D to Q, second pass (Claude Opus 5.6, 22 Dec 2026)

Answers "Revised handoff, stages D-Q" (Drive, 22 December). Written and
checked on the host first, PCSX2 last. No console measurement: every time
below is PCSX2's EE clock, which has neither caches nor bus contention.

**What was wrong, by stage**

- **L, walls deeper in the canyon.** The far land's cells took a tile's
  shape from corners halfway down the walls' skirts, a patch budget cut
  others, and faces of the split map's reflection half were mixed in. On
  the logged route the old bake left 37 coarse cells a frame and up to
  5,444 missing pixels. Banks now come from the tiles' own faces, cut at
  the waterline, each ring owns whole tiles, and the view's window is baked
  before the rest of the map (native_batch 256 restores).
- **M, Q, flickering water.** Three causes: a glint's corners took the depth
  of whatever was projected to the same pixel last (the player's aircraft, a
  wall); its entry was a slot at twice the terrain's scale; and glints popped
  at the edge of their box. A polygon now carries its own depths (128
  restores), also as a packet in guest RAM, where a flight's still are.
- **N, O, the city's 19 ms submission.** Each tile model numbered its own
  materials, so a view took some 400 VU1 calls that each set everything up
  again. The map's materials are now packed into tables when it loads, and
  the tiles of an entry are drawn table by table (4096 restores).
- **M, 97% of the city without mip levels.** 36 page and palette pairs in
  view, 10.5 KB each, never fitted 21 slots. Pairs that show different
  parts of a page share one set (2048 restores): 125 pairs become 9 sets.
- **O, the first pictures of a mission.** The terrain's pages go to the GS
  while the map loads; levels are worked out a millisecond a frame.
- **O, canyon.** The mirrored second view of the river goes to VU1 (512).
- **O, the terrain's varied quads.** A city's view found the lines of some
  45 tiles a picture all in use and made their quads again. The two caches
  have 1,024 lines (512 in a debug build, which has no room).
- **P.** The subdivided ground near the camera goes straight to the renderer
  (1024); image transfers and palette uploads skip the GP0 word parser
  (8192). The HUD, effects and menus still build PS1 packets in guest RAM.

**Measured** (scripted builds without checkers, 31/1, recovery 0, 4x,
precision 1; 214310b on the left; ms, p50/p95/p99 and the worst; windows of
300 pictures):

| Route, field | View and draw | Terrain submission | Whole active submission | Blanks missed |
|---|---|---|---|---|
| City 6600 | 12/16/17, 18.5 → 12/14/14, 16.6 | 11/18/20, 25.6 → 5/11/11, 11.8 | 17/20/24, 25.6 → 10/12/13, 13.4 | 331 → 133 |
| City 7200 | 12/14/14, 15.7 → 12/13/13, 15.5 | 9/18/19, 27.3 → 2/7/10, 10.8 | 17/21/27, 29.7 → 10/12/12, 12.6 | 295 → 73 |
| City 7800 | 10/11/11, 14.1 → 10/11/12, 13.9 | 2/4/9, 11.3 → 1/1/1, 1.5 | 10/11/12, 12.3 → 8/9/9, 9.4 | 10 → 7 |
| Canyon 7800 | 12/12/12, 14.5 → 11/11/12, 13.5 | below 1 in both | 10/10/10, 11.0 → 7/8/8, 9.0 | 11 → 7 |
| Canyon bends 8400 | 13/14/15, 17.4 → 13/14/14, 17.1 | below 1 in both | 10/11/11, 11.3 → 8/8/8, 9.1 | 244 → 7 |

City: 156,607 requests for mip levels in the 6600 window, 151,539 without →
2,650 and 0; coarse land fallbacks 8,079 → 0; canyon bends 10,964 → 0. The
first picture of a mission still costs about 60 ms (its other textures) and
the first tick's far land 8 ms, both behind the fade-in. In
the city's heaviest window (6600) the EE waits for the vertical blank or the
GS in 18 % of the samples, on the canyon route in 28 %. (An earlier version
of this text said 69 %: the script had mixed two windows.)

**Pictures.** Canyon bends, 15 fields: the walls keep their outline, no
bridges, no missing banks; bright single pixels are fewer (field 8600:
63 → 34); ground near the camera is now filtered as the rest, 214310b drew
it blocky (the packet path never asked for the filter). Over the water, the
blinking pixels between consecutive frames are about as many as in 214310b
or fewer (field groups: 134/220/246/200/327 → 132/208/247/186/306). Eight front-end screens of a boot into Mission 3 are exact
against 214310b in both targets and VRAM; its rivers and sea differ in at
most 112 pixels, by 1 or 2 steps of 31.

**Recovery bits, each against 0, native_batch 31, both targets and VRAM:**

| Bit | Scenes | Result |
|---|---|---|
| 4 | Images: turn at 30/0, fire at 31/1 | exact, 3,031 and 2,003 resident hits |
| 8 | turn, fire | exact, but still no tail to remap: no evidence |
| 16 | turn, five fields of the city | exact; with the larger caches nothing left to gain |
| 32 | dive, turn, smooth sky | exact |

The five HUD pixels of bit 4 were the filter at an image's edge: a larger
image already loaded served a smaller request, and its neighbour texels
showed or not with the cache's history. The clamp is now the rectangle
asked for. The bits stay off: menus, cockpit and replays are not compared.

**native_batch 16384, on trial.** (Gone since: Stage P above.) The flight frame built in a stage behind
guest RAM and drawn from records: exact on the canyon route and in turn,
dive, fire and legacy. It moves 2 ms from the submission to the producers
and gains nothing (city, view and draw 14/19/19 → 16/21/21, OT 13/13/13 →
10/11/11), because the packets are still made and then read once. It pays
when producers write records themselves. Off by default.

**Still open**

1. A PS2. No frame time above is a console's. Report p50/p95/p99, blanks
   missed and the worst frame from the console build at 4x.
2. P: producers of HUD, effects, models and menus writing records. View and
   draw, 10 to 14 ms, is now the largest cost of a frame. (Done for the
   flight: above.)
3. (`g_native_links` and `g_sky_records`: removed with stage P.)
4. The far land bakes for 3 to 5 s after a mission starts (3 ms a tick, 1 ms
   once the view's part is there); until then the coarse land shows.
5. Cockpit view, replays, Bug Hunt and mission changes were not compared in
   this pass.

**Tests added.** `tools/tests/host_gs/run.py` runs the GS backend itself on
the host with a real map's terrain and decodes the VIF1 stream quad by
quad: 0 differences between tables on and off over ten views, 0 wrong of
2,116 pages, 608 palettes and 938 level sets under random uploads.
`path_counters.py` fails a run in which a promoted path never ran; it found
the depth notes idle and, before that, native_batch reading as -1 (a
setting's number of values was kept in a byte). Both had passed every host
test. `TESTPAD_canyon` flies the owner's route through the bends. When you
copy a build folder, keep its times (`cp -rp`): otherwise make takes every
object for a new one and rebuilds nothing.

## Canyon, terrain spike and recovery switches (Claude Opus 5.5, 21 Dec 2026)

Commit 8f9e011 on top of 4d0acd0. PCSX2 with scripted builds only; no
console measurement.

**Ghosts of the Past reproduced.** research_mission=7 with the `start`
script (no STARTPOS.TXT) flies the owner's canyon at 789 ft: camera
(-128000,-1270,-137906) at tick 123, forward (0,0,4096). Grey wedges hung
below the horizon over the water at 28/0 and 30/1, recovery 0. A test
build painting far land corners magenta and patch faces green showed
them as far land. The canyon walls' models run from the rim (y -2944) to
skirts at +4096, under the water (+16); corners halfway down those skirts
put coarse quads below the waterline, drawn without depth after the sky.

**Fix (g_land_rules; native_batch +32 restores).** Vertices below the
ground level are raised to FM_UNDER (32) in `summarize` and in the face
bake, which also drops faces wholly under. With topology, models whose
vertices stand more than FM_STEEP (1024) off their corner quad are
patched like cliffs (171 here). Wedges gone at 28 and 30, and at
recovery 1 and 3. Missions 1 and 8 have no such vertices: render_ab turn,
dive and fire at 28 and 30 are exact against 4d0acd0.

**The 32 ms spike** was the far land bake on the first flight frame:
85 models summed up at ~240 us each (colour sampling through the VRAM
tile cache) plus 64 more by the interim path; then 6-27 ms for twenty
frames. The flight CLUT the colours need is installed by the first world
pass, so the bake cannot move to loading. It now runs 3 ms a tick, the
interim path takes 4 models and 3000 corners a tick, and after the bake
1 ms a tick sums up the table's other models (grid repairs 7.4 -> 3.6 ms).
Mission 6 first window: view+draw peak 55 -> 31 ms, far land 35 -> 11 ms;
the city's first window p50 rises 21 -> 25 ms while the bake runs (~70
ticks), later windows are unchanged. Test builds log `far land pending`
per bake tick and `far slow frame` over 8 ms.

**Recovery bits, each against 0 on one scripted ELF (render_ab, 30/0):**

| Bit | Scenes | Result | Counters |
|---|---|---|---|
| 64 P | turn, fire | exact; submit p50 equal | inline uploads 15,290, image loads 3,280 |
| 16 O | turn, fire | exact | rescue near/detail/busy 399/5,165/4,522 |
| 8 N | turn, fire, canyon | exact | remap joins and splits 0: idle, no evidence |
| 32 Q | turn (smooth sky) | exact | no counter; night city: sky rows up to 8 levels, intended |
| 4 M | turn, fire (Images) | 5 pixels differ (since fixed, above) | 7,198 resident hits |

The bit-4 pixels are in the HUD altitude scale (541,268-271) and at
(294,433) in both scenes, worst 19: a resident image reused where the
base path loads afresh. Find why before enabling it. N needs a scene
where local-material tails reach `vuf_remap`; none of these did. P and O
look ready for the remaining checks (menus, cockpit, replays,
transitions, hardware) before becoming defaults.

**Still open.** `summarize` costs ~240 us a model, mostly VRAM tile cache
misses; a cheaper colour pass would shorten the bake. At the canyon bend
a thin dark band remains at the horizon at 28 (corner quads of wall
tiles); 30 shows the walls. The recovery 0-2 archives were over the Drive
connector's 10 MB limit, so their GS dumps were not re-audited here.

## Recovery build after 504c686, 20 December 2026

For Claude Opus 5.5. Start with this section and the
[renderer contract](RENDER_CONTRACT.md). Earlier sections use different
masks and describe older binaries. Keep 5be3d9d for the owner's last
tested performance comparison, cd731a4 for the isolation archives and
504c686 for the closest source control. The first seven commits through
4579db5 include the new settings, L through Q changes and route accounting.
The follow-up adds direct transfers, split-face tests, live palette
uploads, Images residency and a scripted VIF checker.

**Status.** This is an instrumented candidate. No new game replay,
console timing or full-frame comparison was available on the build host.
A passing host test or CI build does not qualify the corresponding switch.
Keep the 30 Hz clock, reach, object counts, detail, red-edge sampling fix,
two picture lists, DMA retirement and existing simulation arithmetic.
The 30 FPS goal at 4x is open.

### Reproduce the owner's failure

The owner identified **Ghosts of the Past in Mission Simulator**. Look
for the radio cue "Beginning low altitude pursuit" with the canyon straight
ahead at about 789 ft. The exact starting tick, internal mission number
and player position are unconfirmed. Mission 3's river and Mission 28's
mesas remain useful controls. Neither reproduces this specific route.

1. Cold boot the logging ELF. Record the selected build and AC3EXT.CFG.
   Use Pages (texcache=0), view_distance=1, render_batch=127, native_batch=30,
   mipmaps=0, smooth_sky=0 and render_recovery=0. Check the settings echoed
   in AC3LOG.TXT. Remove any stale STARTPOS.TXT from the test copy.
2. Enter that simulator mission. Capture the radio cue, a few seconds
   before and after it and a bank through the same view. Keep the mission
   ID, tick, camera XYZ and Q12 forward vector with the GS dumps. The
   heartbeat samples the latest camera. It is not a player STARTPOS.
   Compare the same game state. Equal emulated field numbers alone may
   show different flight frames.
3. Repeat with recovery 1, 2 and 3. Use 28/0 (native_batch/mipmaps) as
   the control without topology. Wedges occurred even there. If a wedge
   is unchanged, identify the first covering strip, its vertices, fade
   and ring before attributing it to a missing texture. Compare the cold
   height field with the settled bake. Watch land lower corners, hidden
   cells, folded tests/partial, budget cells, passes redone and capacity.
   Test 19 only after the individual land changes.
4. For scripted work see [harness instructions](../tools/tests/harness/README.md).
   Use --mission-id with the logged internal number. The harness writes
   research_mission one higher and rejects mismatched or absent load
   confirmation. Verify the camera and script reach the radio scene. Run
   one PCSX2 at a time in private game copies. No data or dumps in Git.

### What changed and what to measure

The hidden key render_recovery defaults to zero. The values below add.
Zero leaves shared fixes and instrumentation in place. Use the actual
older binary for an exact rollback. Existing native_batch values 32 and
64 still mean the older land and mip policies respectively. Keep the
two masks distinct.

| Stage and bit | Implementation and evidence needed |
|---|---|
| L, 1 | In far_mesh.c a flat lower tile with support can keep a shared corner below a steep bank. Check dry ledges as well as shorelines. |
| L, 2 | A back-facing patch can consume its cell without inserting coarse land. A non-planar cliff quad tests 012 and 213 separately. A hidden half collapses at its outside endpoint before stitching. Check for holes in reverse-wound models. |
| M, 4 | Rank deferred Pages mip requests for the next frame under stable lanes. A deferral requires matching tile and palette versions. In Images mode reuse exact resident rectangles after validating their versions. Limit cold searches even without native_batch bit 1. Monitor image resident hits, edge redirects, no room, page redirects, stale levels, eviction rebuilds, priority waits, TEX1 and readbacks. |
| N, 8 | With render_batch bit 2 allow conflicting local IDs only on a final tile within one legal VU group. Remap in inline VIF memory. The scripted build checks indices, attributes, cue, material key, operation and length. Require joined and checked counts to agree with zero bad. Compare total groups, sent words, REF traffic and submit time. |
| O, 16 | Extra probes run after the wide sets are pinned. A patch known to exceed the budget leaves the coarse run intact. Compare rescue near/detail/busy, patch bypass, copied tails, build peaks and p95. No larger geometry cache. |
| P, 64 | Synchronous typed loads, stores, moves and clears use the existing band buffer. Complete ordered inline uploads (native_batch bit 8) share the record writer. Check inline_single against buf_upload and verify late changes, masks, framebuffer feedback, menus, cockpit, effects and replay. Partial streams retain the parser. |
| Q, 32 | With smooth_sky=1, weight the split of adjacent dark ramps by colour contrast. Check dawn and night, horizon fog, clouds, sun and transitions. This leaves texture precision and fog colour alone. |

Shared changes include a negative border strip fix, map reset after a
failed cliff allocation, corrected quad accounting, the Images page key
and UV endpoint guard, smaller scripted mip scratch, typed state at live
command boundaries and log counters. The existing LOD morph and traversal
deadband remain. Cold and fade coverage, steep near-plane intersections,
pop at ring overlap and patch budget fallbacks still need motion tests.
No change to the clip planes was justified by these captures.

Use Mission 8, fire, fields 6000 to 7200 for the city control. Alternate
28/0, 29/1, 30/0 and 31/1. Compare recovery 0 and 4 with the same mips.
Compare --cache 0 1 with mips off before enabling Images mips. With
native_batch=30 the new Images quota is isolated from the mip switch.
Check recovery 8, 16 and 64 singly, then combined, including 127 only
after the individual tests. Run turn, dive, fire, legacy, open water,
weather, pilot view, replay, loading and mission changes. Preserve exact
RAM, VRAM and all targets for equivalent paths. Review intended visual
differences separately. A silent or idle path gives no evidence.

### D through K follow-up and limits

D and J now cover ordered one-pixel uploads without batching across a
bucket. K classifies buffered commands by the upper three opcode bits
and reconciles their total. Use render_routes.py on each boot. Older
records have blank optional columns. In the four cd731a4 logs, the final
boot, fields 2400 to 3000, had 76,800 buffered commands in every run.
This does not prove that they were palette writes. In 30/0 there were
261,437 direct commands, 300 software rectangles, no software polygons
or lines, 56 slow geometry operations, 61,706 lighting reuses, 296,066
page memo hits and 4,505 misses, 69,067 VU and zero EE model polygons,
and 1,121 palette moves. These are historical counts.

E and F retain packed MMI and terrain transforms. G and H retain lighting
and page caches. I retains eligible VU models. Check them against the
same scene before widening eligibility. The command reader and records
share six typed drawing registers. The mutable guest list still orders
many producers. Guest edits, splices and hooks must remain visible.
Native links and sky records stay disabled. Convert the remaining menu,
HUD, effect, model and replay producers only with a trace of their last
writers. Software masks, off-target draws, shared VRAM and readbacks are
still required. Dynamic GTE uses include gameplay-visible results. Do
not delete those dependencies on the strength of one flight window.

### Checks run on this source

Linux selftest, six harness unit tests, VU strip arithmetic (8,192
vertices), ps2_runtime_regression.py and six standalone C tests passed.
The native C fixtures also passed ASan and UBSan with leak detection off.
The dense test retained 374 of 384 four-quad requests versus 369 with
wide probes, replaying with the first list pinned. The ordered HUD and
late splice matched full software VRAM. Seven transfer sequences matched
RAM, VRAM and word counts. A synthetic 256-shade list used zero buffered
uploads with the switch on and 256 with it off. A 16-box Images test
used one search, 15 resident hits and a reload after a write. The VIF
check rejects truncation and a changed bit in every word of a joined pair.
These fixtures do not measure EE frame time. No path is retired on these
results alone.

## Stages L and M after cd731a4 (Claude Opus 5.5, 20 Dec 2026)

Commits 10e4ca0 (M), 1f686dd (L), 7fa0aba (test routes). Both stages are
switchable on their own. native_batch now takes 0..127: +32 brings back
cd731a4's far land rules, and +64 brings back its mip lane rule. So 28,
29, 30 and 31 carry the corrections, and 127 reproduces cd731a4's 31.
render_ab (turn, dive and fire scenes, 4x) gives an exact match in RAM,
VRAM and both targets for 28 against cd731a4's 28, and for 127 against
cd731a4's 31. The host regression passes with ASan and UBSan, and so does
selftest. All timings are PCSX2 on one host. They are not retail
measurements.

The city route is Mission 8 (research_mission=9) with the `fire` script,
in fields 6000-7200 with the city in view. Each pair of figures below is
seconds per 600 fields for the two windows. The mesa route is Mission 28
with the `mesa` script.

**M (mip lanes).** *Implemented:* a base page becomes mip lanes only
after 8 idle frames, and a lane changes pair only after 8 idle frames.
With no room, a pair is drawn without levels, the same way every frame.
The heartbeat now logs why levels are freed, which pages were made lanes,
and the readbacks and tile reads made while building levels. *Validated:*

| 29/1 | rebuilds | pages made lanes | readbacks | seconds |
|---|---|---|---|---|
| before | 292/260 | 285/223 | 2,277/264 | 19.37/18.37 |
| now | 3/9 | 0/2 | 48/0 (as 28/0) | 15.79/16.90 |
| 28/0, for reference | – | – | 48/0 | 15.06/16.60 |

*Risk:* the city has 36 page+palette pairs but lanes for about 12 chains.
Most pairs now stay without levels instead of churning, which may soften
distant terrain. The shimmer should go with the churn, but that is not
checked on screen. *Rollback:* +64.

**L (far land).** *Implemented:*
- Telemetry first: the `land patches` heartbeat lines.
- Cliff faces come from a per-map bake, with back faces left out.
- Patches work to a budget: half the strips and half the arena, of which
  ring 1 may use three quarters.
- Only rings 0 and 1 patch. Ring 1 does not patch the band that ring 0
  redraws.
- A coarse cell needs every tile under it to have land to show.

*Validated:*

| | before | now | 28 |
|---|---|---|---|
| mesa far land, per frame | 4.9 ms | 1.4 ms | 0.1 ms |
| city view+draw p50 over 28 | +3 ms | +1 ms | – |
| city 31/1, seconds | 20.84/19.47 | 16.45/16.99 | 15.18/16.62 |

*Not reproduced:* the wedges across canyon water (28/0) and the detached
walls (30/0, 31/1). Of the maps surveyed (missions 1-15, 26 and 28, by
RAM dump: per-tile colour as the far land sums it, heights and cliff
tiles), only Mission 3 has rivers: five channels running north to south,
with no cliffs. I flew it at 870 ft and at 2,260 ft (the `river` script
with STARTPOS.TXT, see the harness README). In both, the far land shows
only as a hazed strip at the horizon, and no wedges were visible at 4x. Mission 28 is the mesa map (5,019 cliff tiles),
and its fog hides the far land: 30 and 28 differ by under 40 pixels
there. Missions 1 and 7 share the southern valleys, but they are forested
with no water.

The likeliest wedge mechanism, not confirmed: the far land is drawn under
the detailed tiles' fade (terrain_fade). Through that fade, its shared
corners (averaged from four tiles) show as angular shapes. Over flat
water any such difference stands out. On Mission 1 the difference between
30 and 28 is exactly such angular regions across faded near terrain. The
next step is a capture on the actual canyon route: mission, position (use
STARTPOS.TXT) and heading, or a GS dump and savestate.

A test build with every far land corner forced to magenta
(`FM_DEBUG_MAGENTA`, not committed) showed the far land only past the
detailed tiles at that spot (Mission 1 at 1,900 ft). The angular band where
28 and 30 differ inside the near terrain is therefore not the far land
showing through. That band appears with terrain_fade, ground_detail and
far_detail each off, and the RAM of the two runs differs only in packet
pointers (the double-buffered lists). It is most likely frame phase: 30
costs more EE time, so a different game frame is on screen at the same
field. Compare masks with different costs by scene content, not pixel by
pixel. *Risk:* culling
assumes consistent winding, and 10 of the 1,519 level faces on the mesa
map face the other way. In dense cliff maps the budget leaves about 250
cells a frame coarse, which is by design. *Rollback:* +32.

## Native renderer follow-up to 5be3d9d

For Claude Opus 5.5. This is a test candidate. The earlier sections below
describe earlier builds. The [renderer contract](RENDER_CONTRACT.md) applies.
Use the same flight list, two terrain arenas, native GS backend and 30 Hz
simulation. (g_native_links and g_sky_records, off here, are gone since
stage P.)

### What drove the changes

The supplied AC3LOG(6).TXT contains more than one session. In the 5be3d9d
Pages / 4x session a city window of 158 flight samples had view+draw
p50/95/99 floors of 15/17/18 ms and a 21,133 us peak. That window sent
114,828 tiles in 103,247 groups, with zero GS readbacks and zero terrain
mip requests. The later 84-sample window peaked at 51,899 us. The build
peak included 40,996 us in far terrain, 3,228 us setup+near and 2,624 us
secondary+palette. Cumulative tail traffic reached 45,566 attempts and
700,689 copied quads. Counts are cumulative unless the log says otherwise.
These are baseline readings from the emulator. They cannot establish
PS2 speed or an improvement from these commits.

In the 00:36:46 GS capture an angular wedge around (281,274) followed the
sky with untextured alpha 128 strips, always-pass Z, writes masked, like
FAR_MESH_PRIM. This implicates distant coverage. A GS dump cannot identify
the original CPU tile, test camera motion or run new EE code. Check both
the bake and the finished grid on the same canyon route. The companion
00:35:45 night capture is a city/HUD reference.

### How to isolate changes

Use decimal AC3EXT.CFG settings. Keep render_batch=127 and native_batch=31
for the candidate. Pages is texcache=0. Keep the seam correction and
existing view distance. Reboot after changing settings. native_batch=0
disables the following five policies while keeping the shared code,
instrumentation and VU packet format. Use 5be3d9d for the original binary.

| Stage | Disable only this feature | Changes and outstanding work |
| --- | --- | --- |
| L | native_batch=29 | far_mesh.c tracks mixed coverage in both directions. Split baked runs for independent banks and indexed multi-height faces, suppress coarse morph there, keep diagonals stable through direction reversal and use a 0.045 axis deadband. Guard near/side rejection with model bounds. Check topology patch/fallback/full counters, bends, LOD seams, edited maps, border repeats, low passes, cold bake and fades. Towering duplicate XZ points over 512 units apart are a heuristic. Nonvertical banks still use sampled corners. Overflow can fall back to coarse cells. |
| M | native_batch=30 | mipmaps=1 can build three PSMT4 chains per free slot in Pages. Protect pending pages and source versions. One new chain attempt per field. After 12 cold Images attempts per field, use full pages for later misses. Check pressure, deferred/missing levels, churn, palette animation, screen copies and HUD. Images performance remains unmeasured. |
| N | render_batch=125 | Different vertex counts can share one VU1 transform when payload format, fade and VU limits match. Additional origins carry integer W, with prefix offsets for REF destinations and quad indices. Rebuild vu1_far.vsm and gs_vu1_far.c together. Compare mixed joins and fence waits. Preserve arena ownership, format and fade barriers. More overlap requires execution traces. |
| O | native_batch=27 for compact allocation or 15 for preload | Allocate exact spans, retain matching untouched overflow on the same retired buffer, compare fresh varied words in scripted builds. Check tail saved, bad, spills, setup, far and first-flight cost. Mission setup warms the grid and optional bounds. Palette-dependent work waits for world setup. Revisit secondary and cold passes if spikes persist. |
| P | native_batch=23 | HUD and bracket spans publish address order once. Check every link before submission, resolve late payloads at consumption and follow the live tail. A splice falls back before drawing. Direct state and terminated polylines avoid assembly. submit_shape is shared. Check changed runs, late edits, DMA hooks, replay and menus. The span directory is a verified acceleration of the live list. The legacy list still has final authority. |
| Q | smooth_sky=0 | Opt in with smooth_sky=1 to redistribute dark ramp width by RGB change in sky space. Endpoints, original colours, draw order and flash attenuation stay intact. Check horizon rolls, fog, sun, alpha transitions and flashes. This cannot recover precision lost to framebuffer quantization. |

### D through K and compatibility boundary

D and P now share typed dispatch for polygons and rectangles. Streaming,
wraps, image payloads, transfer effects and variable commands still require
the decoder. E and F retain packed MMI and native terrain transforms.
G retains the fixed arithmetic, model lighting cache and general GTE for
dynamic commands and observable game results. H and M share the page and
image owner tables. I and N share VIF capacity and retirement rules.
J retains disjoint-only palette motion within one entry. K adds mixed
joins, cache pressure, tail reuse, topology and ordered submission counts.
Buffered commands include state. Check actual software counts separately.

Continue producer conversion in retained templates, menus, effects, sky
and replay only after tracing writers and last edits. Preserve guest RAM
identity for hooks and captures. Keep the software draws, VRAM and readback
paths that service masks, transfers, framebuffer reads and unsupported
targets until exact comparisons cover them. A zero-readback flight window
does not cover transitions. Do not fork another renderer.

### Verification and next run

Linux selftest.py and six standalone host tests passed. ASan and UBSan
also passed on the six tests and ps2_runtime_regression.py. The allocation
fixture for requests of 1..64 quads used 544 four-quad cells versus 684
with rounded spans. HUD fast/ordinary walks matched all 1 MiB of software
VRAM for the intact and late-insertion cases. Synthetic fixtures exercise
vertical faces, empty cells, lane eviction and pinning, variable counts,
tail overwrite, timing and ramp boundaries. No new console, live PCSX2 or
retail A/B measurement was available when writing this section.

With a prepared game, configured PCSX2 with BIOS and a display or Xvfb,
source tools/tests/harness/env.sh and set SCRIPT to the scripted ELF.
Use new output directories for each invocation.

```sh
python3 tools/tests/selftest.py
python3 tools/tests/harness/render_ab.py "$SCRIPT" "$SCRIPT" ab4 --native 0 28
python3 tools/tests/harness/render_ab.py "$SCRIPT" "$SCRIPT" ab8 --native 0 28 --distance 8x
python3 tools/tests/harness/render_ab.py "$SCRIPT" "$SCRIPT" abvu --batch 125 127 --native 28 28
```

These comparisons require matching RAM, VRAM and targets. Isolate
intentional topology and mip differences separately with masks 28/30 and
28/29. Inspect differing targets, then test 31 on hardware and PCSX2.
Run the city, canyon and open water with repeated turns, dives and fire.
Check menu idle colours, load, aircraft selection, HUD, cockpit, radar,
afterburner, replay, transitions, waterline, clipping and fades. Compare
like scenes/settings and separate loading from steady samples. Use normal
builds for timings, scripted for checks. Report missed blanks, total frame
time, view+draw percentiles, spills and peak allocation. Target 33.33 ms
for the whole 4x frame. Keep physics at 30 Hz.

## Renderer batch on top of 48486df

For Claude Opus 5.5 and the next hardware pass. Use the existing renderer
and [its contract](RENDER_CONTRACT.md). Keep Pages, the half-texel seam
fix, the single flight list and the local grid repair. The last supplied
night log predates the grid repair. It ended with 24,298 near pin
conflicts and 51,142 far tail attempts. Neither number counts dropped
draws. The 22:20:12 GS capture showed 125 repeated detail setups out of
126. A GS dump cannot establish EE frame time.

The new ELF defaults to `render_batch=127` in AC3EXT.CFG. To isolate
one optimization, use the value in the last column and reboot. Zero
selects all reference policies in the same build. The shared storage
layout, invalidation fixes and instrumentation remain in both modes.

| Bit value | Change | All except this bit |
| ---: | --- | ---: |
| 1 | Reuse unchanged GS ground detail context 1 state | 126 |
| 2 | Join compatible consecutive VU1 launches and extend local material runs | 125 |
| 4 | Use four-quad near allocations and eight probes across pinned lists | 123 |
| 8 | Probe alternate single and multi-quad far detail slots before copying | 119 |
| 16 | Skip fully neutral detail multiplies when safe | 111 |
| 32 | Upload only changed live VU1 material slots | 95 |
| 64 | Reuse identical transformed normals within a native Lit list | 63 |

The default ground detail setting stays off. With it on, H=256 and 2x
scale, the neutral cutoff is 262,144 units, beyond the usual near pass.
Zero neutral batches are expected there. A shorter threshold would remove
visible detail. The optional **Display > Smooth Sky** (`smooth_sky=1`)
redistributes the two upper dark gradients at enhanced view distances.
It keeps the horizon and colours fixed, fades out on bright skies and
adds no strips. It cannot remove all quantization. Compare separately
during rolls, flashes and transitions.

### Verification and next measurements

1. Run `python3 tools/tests/selftest.py` and the two host render checks
   in the build workflow. On Linux the synthetic 384-tile replay retained
   249 tiles with reference allocation and 369 with the wider policy.
   The tests cover all 65,536 material masks with fresh and persistent VU
   memory, 250,000 lighting comparisons, pinning and partial replacement.
2. Run the [scripted comparison](../tools/tests/harness/RENDER_AB.md)
   with `--batch 0 127` at 4x and 8x. Review RAM, VRAM and all targets.
   This environment lacked a prepared game and PCSX2. Game parity, HUD
   stability and frame-time changes still need measurement.
3. For timing use the regular logging ELF. Fly the same night approach,
   destroy the chimney and replay the undo. Start with `view_distance=1`,
   `texcache=0`, `mipmaps=1`, `smooth_sky=0` and identical precision and
   dither. Test ground detail off and on with both masks. Check for the
   complete HUD, aircraft, red seams and menu tint after returning.
4. Compare equal-length warm windows. Read active, build and submit times
   alongside VU tiles/groups, wide/local joins, material qwords sent/reused,
   unchanged tables and detail setups/reused/neutral batches. Subtract
   consecutive cumulative lines for near pins, secondary hits, alternate
   single slots, tail single/multi/large, copied quads, model normal
   hits/misses and land repairs. Inspect the same-frame world breakdown
   for peaks. Treat any nonzero cache mismatch or DMA warning as a failure.
   Time on real PS2 with the console build. It disables logging.

Compatibility remains for game-visible GTE registers, ordering, VRAM and
software fallbacks. This batch keeps the established distance and draw
order and does not change the Images cache policy.

## City destruction after d2fc7fd

Red outlines confirmed fixed. Keep the half-texel correction. AC3LOG(5)
reports 68,128 us in far terrain, 286 us in sky on the 79,892 us build.
Grid revisions formerly discarded the full bake. After DMA retirement,
small interior edits to completed maps now update corner neighbours,
morph targets, transposed grids and cell masks. Border edits, unfinished
grids, over 32 writes and map changes retain full invalidation. Check
land cumulative counts against build peaks during a chimney hit and
replay undo. Peak repair excludes DMA retirement. Verify the effect in
game before attributing the full spike to grid edits. Sky unchanged.

## Night city captures after a59be3a

The three logs confirm Pages 0/1, Images 1/0 and Images 1/1 respectively.
All reached 68-70 ms in world_pass on the worst build. Read the new
"world at build peak" line alongside "build peak" for the same frame.
Do not sum independent peaks or infer game FPS from field counts.
Keep Pages as default. Repeated deferred mip requests now skip palette
reads and record scans within the same frame and cache epoch.

Check the 21:56:42 city approach for red seams on circular lots. All five
GS dumps showed integer terrain endpoints. VU1 now adds half a source
texel before Q. The scheduled quad section shrank from 172 to 147 bundles.
Verify on hardware with filtering on/off and ground detail enabled. If red
persists, inspect the source palette and atlas borders before changing Z.
Night sky rings are unchanged. No post-patch captures yet.

## Texture cache recovery after fe784e4

Keep Pages (texcache=0) as the baseline. Existing saved choices still win.
AC3LOG(4) spans five boots. Only the first has the old 115 DMA warnings.
Boot three reached 51,411 ms per 60 frames. Boots three and four used
terrain mips. The old build counters included failed attempts. Boot four
logged 11,204 eviction misses and 8,316 requests without levels. The five
GS dumps capture transfers, not EE time. Avoid inferring FPS from them.

Images with mipmaps now admits one terrain chain attempt per imgc_frame,
including failed reservations. Hits remain usable. Other misses draw the
base texture, which may shimmer during warmup or sustained pressure.
Build counts now track completed chains. Deferred requests are included
in missing. Compare identical city passes with texcache/mipmaps 0/1,
1/0 and 1/1 across cold and warm runs. Capture the settings line, timing,
mips, audio gaps and HUD. If 1/0 stalls, profile image allocation and
tile reads separately. No in-game speedup has been verified here.

## Flight recovery after 6bf0225

AC3LOG(3) contains 115 unterminated DMA2 walks. The timing window before
the failures already had 29,637 near model rejects. Keep near local VU1
materials on. The recovery defaults disable native packet links and sky
records, so the flight HUD, effects and transfers use the original list.
The VU1 and GS geometry paths remain active. The earlier switches below
describe the development builds.

Test the same city flight well beyond the first 175 frames. Look for
"DMA2 linked list did not terminate" with start, repeated address, tag and
field. Check the radar, gauges, aircraft and near ground throughout. The
staged path remains experimental. Its allocator now searches beyond 256
busy slots and refuses a failed splice into guest RAM. Re-enable only for
comparison. The idle menu tint remains unconfirmed.

## Native renderer handoff for Claude Opus 5.5 · 19 December 2026

Use the main revision containing this entry. The incoming baseline was
`a788476`. The previous handoff below predates the staged renderer. No new
city capture has been run. A successful build alone cannot qualify this
change or establish stable 30 FPS.

| Commit or area | Implementation | Isolation switch |
|---|---|---|
| `179575c` | Far detail caches contiguous spans of up to 64 quads per tile. The stage clears touched loop guards, bounds payloads and expires stale fractions on stamp wrap. Frame bars link through the common path. | g_dense_cache, g_fx_records |
| `5a32c41` plus EE type fix in `586af2f` | Retained marker runs preserve prepended order and static bracket links. Typed fills, copies and complete uploads share the GS handlers. Only upload pixels need the word ring. | g_hud_records, g_transfer_records |
| `586af2f` | Near variation respects both lists’ outstanding DMA references. Eligible near terrain can exceed the map’s eight materials by splitting into local VU1 runs after palette grouping. | g_near_dense, g_near_local |
| Material submission | VIF UNPACK ranges skip unused slots without renumbering. This saves traffic when only a high ID is live. | g_vu_sparse_materials |
| Terrain classification | Calculate brightness once per palette entry. Accumulate wrap deltas and block sums during a single scan. The two source VRAM reads remain. | g_tv_scan |

Set the corresponding C global initializer to zero and rebuild for isolation.
Keep both native links and FX records on for retained HUD tests. No settings
file keys were added. Never overwrite an in-flight REF, even part of one.

### Performance and acceptance

The Dec 17 city window at 4× covered 300 flight frames. The view and draw
build peaked at 95,143 µs with a 20 ms median bucket. Submission peaked at
38,736 µs with a 26 ms median bucket. These are separate maxima from an
older build. The new `build peak us` line captures six adjacent intervals
on the single frame that set the build peak. World includes terrain, palette
animation and sky. HUD includes cockpit. Close includes stage conversion.
Cumulative cache counters span windows. Compare deltas between heartbeats.

1. Run `python3 tools/tests/selftest.py` and the Linux host checks from the
   workflow. The tests replay all 65,536 material masks, classify 2,048
   synthetic cells against the original algorithm, check two-picture pins,
   18 bands, HUD order, radar strip, uploads, loops and truncated packets.
2. Build scripted versions of the baseline and candidate. Follow
   `tools/tests/harness/RENDER_AB.md` for turn, dive, fire and legacy.
   Compare RAM, VRAM and every target exactly. The existing fire difference
   reported against the older packet path does not excuse a new mismatch.
   Compare trace primitives through field 7903 if fire differs. Run serially.
3. Capture the same dense city route at 4× with matching settings and
   camera. The repository has no dedicated city input script. Record active
   frame p50, p95, p99 and peak, the six build slices, VIF wait and REF
   flush counts. Inspect terrain seams, fog, radar, brackets and palette
   changes. Check for zero bad comparisons, truncated chains, lost payloads,
   unexpected fallbacks and ring overwrites. Check the debug ELF memory
   footprint before boot. Keep game inputs and captures outside Git.

### Remaining compatibility

Flight producers still stage many command words. The ordering-table walk,
front end, movies, dynamic GTE dispatch, VRAM readbacks and software raster
fallbacks remain. Replace individual hot producers with direct records next,
using the trace and the peak breakdown to decide priority. Preserve guest
data layouts for saves and streaming. Keep switches until image comparisons
and timing on the console justify removal.

## Renderer handoff for Claude Opus 5.5 · 18 December 2026

Start at `7375d50` on `PunishedSnake/ac3ext`. The user wants one native PS2
renderer, stable 30 FPS in dense cities at 4× view distance and unchanged
gameplay timing. Keep the existing fallback switches. Treat the older
performance figures below as history. This revision has no new mission
captures or frame-time measurements.

### What changed

The reference for the migration is `d1ac352`. The first pass was `beb966d`.
The harness landed in `9afbc50` and `1c3c15e`. Commit `ec924e1` added full
Z24 transport, indexed world buckets and direct draw dispatch. Compare
against that commit to isolate the latest changes. The standard A/B pair
compares the whole migration against `d1ac352`.

| Stage | Current path | What to check first |
|---|---|---|
| D | `runtime/src/gpu.c` borrows contiguous polygon, rectangle and fixed line commands. The far list shares draw submission. | `g_direct_packets=0` restores the buffered path. Split commands, RAM wrap, polyline continuations and transfers retain parser state. Profiling builds disable borrowing. |
| E | `game/platform/gte/gte_native.c` expands signed XYZ with R5900 MMI and sends it to VU0. Only the last quotient is stored for fog. | Compare `g_mmi_vertices=0`. Preserve the near-eye correction and the live matrix registers vf20 through vf28. |
| F | Terrain and models consume the same SXY and SZ result registers. The terrain stream writes 16-byte vertex records. `terrain_origin` retains 44-bit overflow behaviour. | Check SZ0 across groups, IR0, near-plane clipping, and far terrain seams. `g_native_origins` controls the origin calculation. |
| G | `game/platform/gte.c` now specialises the remaining fixed arithmetic, colour and clipping cases. NCCS reuses the light stage and advances the colour FIFO once. | Compare `g_native_fixed`, `g_gte_model_light` and `g_light_reuse` independently. Subpixel mode enables `gte_fast_on`. Dynamic words still use the general handler. |
| H | `runtime/src/gs/gs_texcache.c` indexes canonical texture pages by column, row and depth. It checks the full slot identity and tile versions. | Set `g_page_directory=0` to restore the scan on a miss. Check image eviction, palette animation, screen copies and target changes. |
| I | `gs_native.c` and `gs_vu1.c` send independent strips to `vu1_tris.vsm`. The first two vertices carry ADC to prevent a triangle bridging adjacent polygons. | Set `g_native_strips=0` for six-vertex quads. Set `g_native_vu_models=0` with `g_gs_vu1=0` for EE emission. Keep C and VSM together. |
| J | Within one OT entry the palette pass may move a polygon across up to three disjoint neighbours. It keeps both ends fixed. | Set `g_native_palette_pairs=0` for original order. Check overlapping decals, fades, fog bands and semitransparency. |
| K | The PS2 heartbeat reports native routes, page memo hits, palette moves, GTE traffic and VIF savings. | Use the CSV tool below. A buffered command can be a state change. A native EE polygon still goes to the GS. Neither count measures software rasterisation. |

These switches are C globals. Change their initialisers
in a local comparison build or use the debugger. Keep all other settings equal.

### Packet contract and evidence

A VIF vertex uses five 32-bit words. The four UNPACK streams carry RGBA,
signed XY, UV with low Z and X fraction, and two words carrying depth, high Z,
Y fraction and ADC. ADC is bit 15 of the fourth expanded EX lane. VU1 copies
it into the W lane of packed XYZ2. Quad payload falls from 30 to 20 words.
That saves 40 bytes per eligible quad before headers and alignment.
There is no measured FPS gain yet. Triangles still use 15 words.

The host suite compared 24 operations over 50,000 inputs each, including
full register state, flags and FIFO contents. It also checked mixed triangles
and quads, Z24 packing, fixed-line packet boundaries, palette ordering and
world list traversal. ASan and UBSan passed with leak detection disabled.
A separate source-level check evaluated 8,192 VU1 vertices against the
projection formula. It checks operands and masks, without modelling timing
or machine rounding. The host cannot execute EE assembly, VU microcode,
VIF or GS draws.
The page test covers the index domain. It does not simulate GS eviction.

### Reproduce and qualify

Run from the repository root on Linux. Use the same toolchain for both ELFs.

```sh
flags="-std=gnu11 -O2 -ffunction-sections -fdata-sections -fno-strict-aliasing -Igame -Igame/include -Iruntime/include -Wl,--gc-sections"
gcc $flags tools/tests/render_dense.c game/platform/gte.c game/core/mem.c -lm -o /tmp/render_dense
gcc $flags tools/tests/render_walk.c -o /tmp/render_walk
/tmp/render_dense && /tmp/render_walk
python3 tools/tests/ps2_runtime_regression.py
python3 tools/tests/vu_strip.py
python3 tools/tests/harness/test_render_routes.py
gcc -O2 -Iruntime/src/gs tools/tests/mip_lut.c -o /tmp/mip_lut && /tmp/mip_lut
```

[Build 166](https://github.com/PunishedSnake/ac3ext/actions/runs/50287176200)
produced both normal and console ELFs. The normal ELF contains the 512-byte
triangle microprogram. Both ELFs passed their SHA-256 checks. Use `ac3native-scripted` as candidate and
`ac3native-reference` as baseline. Follow
[RENDER_AB.md](../tools/tests/harness/RENDER_AB.md) from the repository root
for a configured PCSX2 installation, the owner's BIOS and prepared game files.

```sh
python3 tools/tests/harness/render_ab.py baseline.elf candidate.elf results-4x
python3 tools/tests/harness/render_ab.py baseline.elf candidate.elf results-8x --distance 8x
python3 tools/tests/harness/render_routes.py pcsx2.log > routes.csv
```

Inspect turn, dive, fire and legacy captures. Compare RAM, VRAM and all
saved targets. Look for long connecting triangles, incorrect fog, missing
models, Z fighting and texture changes on approach. If strips fail, compare
six-vertex mode first, then the EE route. Both VU modes use the revised
colour and ADC layout. Use `ec924e1` to test the previous microprogram.

Use a normal logging build for performance. The scripted build duplicates
geometry work for checking. The console build suppresses logging. The CSV
reports complete 600-field windows, converts cumulative counters to deltas
and leaves unavailable deltas blank. A p95 of 32 means 32 ms or higher.
Compare matched paths and include missed vblanks and submission waits.
Verify on a real console before claiming stable pacing.

### Remaining work

The HUD and effects still consume guest packets. Ordering tables still
govern copy and blend boundaries. VRAM remains the authoritative source for
some uploads and readbacks. Some draws fall back to software. Preserve these
semantics when moving further producers to native submission. Investigate
the largest measured route first. Keep 30 Hz physics independent of rendering.

## Earlier project notes

Written December 16, 2026 for the next assistant working on this repository
(it was last worked on with Claude). Read this first, then
[ROADMAP.md](ROADMAP.md) and the document for whatever area you touch.

## What the project is

AC3ext ("Ace Combat 3: Electrosphere Re-Sublimation") is a native PlayStation 2
edition of the Japanese Ace Combat 3. The game logic is C (`game/`), rewritten
from [sal063's AC3-decomp](https://github.com/sal063/AC3-decomp) and the
original code; it runs on the EE against models of the PS1 devices the game
expects (`game/platform/`), and draws through a native GS/VU backend
(`runtime/src/gs/`, `runtime/src/vu/`). `tools/resub_build.py` builds the
game folder or a disc image from the user's own discs (the user supplies
everything: the repository holds no game data).

Repository: `PunishedSnake/ac3ext`, branch `main` (commit directly; pushes
go straight to main).

## Rules the owner has set (keep to them)

1. **Never commit anything derived from the game**: game data, patched
   images, generated C from the game's code, memory card images, audio made
   from the user's files, `TEXPACK.BIN`, RAM/VRAM dumps, golden frames or
   their PNGs, debug dumps (ZBUF/WORK/DBGFRAMES/DBGTRACE). Build and test
   locally only.
2. **sal063's permission** covers using AC3-decomp on the condition that
   the code is rewritten as documented native PS2 C. Do not paste upstream
   code; do not modify a local AC3-decomp checkout.
3. **Do not recreate the game's HUD art or logo.**
4. **Legacy features stay, disabled**: a new path becomes the default, the
   old one stays selectable (a setting or a variable such as
   `g_far_land`, `g_far_mesh_vu`, `g_ring_morph`).
5. Never force-push; do not delete remote branches.
6. Commit messages: a short title, then what changed and why, and how it
   was checked and measured (see `git log` for the style). Add your own
   attribution trailer if your setup uses one.
7. Documents are written in plain British/international English, short
   declarative sentences, measured numbers with how they were measured.

## Building

ps2dev toolchain (`ee-gcc`, `dvp-as` for the VU programs), then:

    make -f Makefile.native BUILD=build/native -j          # release (PCSX2)
    make -f Makefile.native CONSOLE=1 BUILD=build/console  # for real hardware
    make -f Makefile.native TEST_SCRIPT=1 BUILD=/tmp/gt    # test build (checks on)
    make -f Makefile.native DEBUG=1 BUILD=/tmp/gd          # debug build (docs/DEBUGGING.md)

`EXTRA="-D..."` adds compiler flags (test switches). The flags stamp
rebuilds everything when switches change. `tools/package_release.py ELF OUT`
packs a release (ELF, the builder tools zip, SHA256SUMS). Releases for the
owner's console tests should be `CONSOLE=1` builds (no serial/file logging).

Memory: the release ELF's static size is ~27.4 MiB of the 32 MiB (loaded at
1 MiB), leaving ~3.6 MiB for heap and stack; `TEXPACK.BIN` replacements use
up to 2 MiB of heap (`game/platform/ps2/texpack.c`). Test builds carry
~1.5 MiB more (sound checks). Check `size` after adding tables.

## Testing

`tools/tests/harness/` (README there): scripted PCSX2 runs from the title
screen into Mission 1 that dump frames, RAM and VRAM at chosen fields;
`golden_frames.py compare A B --tolerance 0` compares runs. Set `PS2DEV`,
`AC3_PCSX2`, `AC3_GAME` (a game folder made from the owner's discs).

What every change gets:

1. **The checks in test builds** (docs/DEBUGGING.md, "Checks in test
   builds"): GS packet checker, GTE, sound model, CD input, XA decoders, PCM
   stream. A new fast path that must give the same results as an old one
   gets a check of the same kind (run both, compare, log the count).
2. **Pictures**: the scenes the change touches (`turn` at 7300 for the sun
   and far land, `dive`, `fire` at 7900 for combat, at VIEW DISTANCE 2 when
   the far land matters), compared with the previous commit. Differences
   from game timing (HUD numbers, flames, flare) are expected when the EE
   gets faster; differences in what is drawn are not.
3. **Legacy check**: every enhancement with a legacy path off (command in
   the harness README) against the reference run. Legacy mode runs close to
   its field budget, so a speed-up in code it shares moves its frames by a
   field; then record the reference again, from a build verified by the
   checks. The current reference was recorded at `c547b70`.
4. **Measure** with `pcprof.sh` (PC-sampled; `to_vblank` = idle) and the
   zone profile (`MODE=prof`). PCSX2 models neither the EE's caches and
   memory bandwidth nor GS time: say so when a gain should show only on a
   console.

## Where things are

- `game/logic/` the game; `game/logic/ports/exe_*` ported overlays;
  `game/logic/port.h` the GTE register access and `gte_op` dispatch.
- `game/platform/` PS1 device models: `gte.c` (+ `gte/`), `spu.c`, `cd.c`;
  `game/platform/ps2/` PS2 glue: SPU2, IPU, disc, storage, logging (glue.c).
- `runtime/src/gpu.c`, `runtime/src/gpu/gpu_hooks.c` the GPU front end and
  the game's hooks into the renderer; `runtime/src/gs_backend.c` includes the
  `runtime/src/gs/*.c` parts (one translation unit).
- VU1 programs: `runtime/src/vu/*.vsm` (tris, terrain, far = the ground
  tiles, mesh = the far land's older path, land = the far land from grids),
  uploaded by `gs_vu1.c` at fixed micro-memory addresses (0, 256, 512, 1024,
  1152).
- Far land: `game/logic/ports/exe_a/far_mesh.c`; far and near ground tiles:
  `far_terrain.c`; terrain variety: `game/logic/terrain_variety.c`.
- Docs: ROADMAP (plan and the December speed work), ENHANCEMENTS (every
  feature and its status), FPS60_AUDIT (60 fps), NATIVE_RENDER,
  DEBUGGING, SPEED_IDEAS, PS2_HARDWARE_NOTES, BUILDING.

## State at handoff

Done in the last stretch (ROADMAP, "Speed work, December 2026"): the GS
stream as a DMA chain with REF tags; the far land fully on VU1 from baked
grids; terrain variety on VU0 and cached per tile; VU tiles by reference in
one call each; the native GTE; the CD audio worked out only where the game
reads it; a CONSOLE=1 build. In Mission 1 combat (PCSX2, PC-sampled) the EE
is idle ~70% of the time, up from 33%.

The owner is now testing the `CONSOLE=1` build on a real PS2. Their numbers
decide the next step.

## Next steps, in order

1. **Console measurements** of combat with the CONSOLE=1 build (the owner):
   whether the headroom PCSX2 shows is there on hardware.
2. **60 fps** (docs/FPS60_AUDIT.md): an in-between frame between the
   game's 30 Hz frames, re-running the draw passes and the list walk with an
   interpolated camera and positions (upstream's `smooth_capture` design;
   `audit=`/`audit_frames=` in the debug build list what the draw side
   writes). Estimated ~55% EE busy in combat. Nothing of it is written yet.
3. Remaining EE costs in combat: the far tiles' VU1 packet building
   (`gsb_vu_far`, ~4.5%: batching several small tiles per VU1 call would
   need per-quad tile origins in `vu1_far.vsm`) and picking (`far_terrain`
   ~3%), texture binding (`tex_bind` ~3%), model lighting (`nc` ~2%), the
   native draw list (~2%).
4. Drawing-only GTE users (cloud layers `ports/exe_e/weather.c`, model
   lighting in `model_polygons.c`, effects, trails) on VU0/VU1: ~2% left.
   Logic users (raycast, flight model, player, replays) must stay exact.
5. **Mission Builder** (docs/MISSION_BUILDER.md): an in-game editor the
   owner asked for; the research tool is in test builds (`msn:` lines).
   Order there: research, Free Flight finished, the loader, the editor.
6. The remastered music as SPU ADPCM: the owner agreed to ADPCM quality,
   but its PCM path measured under 1% of EE time, so it was left as PCM;
   ask before doing it.

## Things learned the hard way

- **PCSX2 is not the console**: no EE cache, no memory bandwidth, no GS
  time. Its cycle counts make some code look 3-4x costlier than its
  instruction count; compare builds against each other, not to the clock.
- **Profile builds and checks change timing**; the GS packet checker once
  inflated every profile by ~0.7 ms a field. Profile with the checks off
  (`pcprof.sh` does).
- **The EE has no 64-bit multiply**: GCC turns a division by a constant on
  32-bit values into a long run of 64-bit shifts and adds. Use MULTU/MFHI
  with a checked reciprocal (`divr_u` in spu.c) or `mul32` (gte.c).
- `uint32_t` is `unsigned long` on the EE toolchain, `u32` is `unsigned int`:
  pointers to them are incompatible (`-Werror=incompatible-pointer-types`).
- **Inlining traps**: a function whose rare slow path is inlined can save
  and restore every callee-saved register on the fast path too (it happened
  with the far mesh's `corner()`: 16 registers on every lookup). Keep slow
  paths `noinline` and look at the disassembly of hot functions.
- **VU0 macro mode** registers are not preserved between functions: every
  user loads what it needs (the GTE fast path reloads at each stream).
  vf20-vf28 are the GTE's within one stream call.
- **DMA REF**: data must start on 16 bytes and be read in whole qwords; the
  VIF reads any words left in the last qword as VIF codes, so make an
  UNPACK consume whole qwords (round the count up). Data the EE wrote must
  be written back from the data cache before the DMA reads it: call
  `display_far_written()` (game side) or `gsb_ref_written()`; the flush then
  happens once before the next send. Data the DMA may still be reading from
  the previous frame must not be overwritten (double buffers, or the
  `used` stamp in far_terrain.c's NvCache).
- **VIF write cycles** (STCYCL CL>WL) interleave separate arrays into VU
  memory for free (the far land's six REFs per strip).
- **VU memory budgets** are tight (1024 qwords): each `.vsm` header comment
  lists its layout; keep it updated.
- Legacy-mode golden frames move with EE speed (see Testing, 3).
- Disk space on the build machine runs low: clean `/tmp` build and run
  folders you make.
