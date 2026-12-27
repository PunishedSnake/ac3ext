# AC3ext code audit, 27 December 2026

Reviewed [2517e5f](https://github.com/PunishedSnake/ac3ext/tree/2517e5fbe927037a13127b057e3eb313850f2da6) on main. The [26 December review](AUDIT.md) covers an earlier revision. All findings below are open at the reviewed commit. This pass changes documentation only.

**Fix first** A1–A4 protect player data and the integrity of loaded assets. A5–A6 affect match outcomes. Run T1–T4 before using the harness to approve changes. B1–B5 concern input, state isolation and asset validation.

**Evidence** is marked per finding. A host probe exercises a specific function with synthetic data or an injected failure. A source trace follows a branch through its callers. A predicted symptom still needs a game run. Line numbers refer to the reviewed revision.

## Repair status

The following changes supersede the original descriptions below. The source
locations, failing probes and test counts in the original review refer to
2517e5f. All 15 items have code changes. Device validation remains open.

| Findings | Implemented and exercised on the host | Remaining checks |
| --- | --- | --- |
| A1 | Keep settings and ace changes dirty on failure. Stage writable folder updates. | Fail a real write, retry without changing a setting, restart and verify unlocks. |
| A2 | Check for committed user files before listing, reading and assigning numbers. Protect the old folder or USB file on rename failure. | Interrupt replacements on disposable media. Card photos over 196,672 bytes still require a new number and use direct creation. |
| A3 | Retry transient directory errors. Invalidate the old card image when media changes. | Swap physical cards during the quiet interval and a retry. Verify the replacement card stays untouched. |
| A4 | Require the requested bytes, including short final sectors. | Try truncated host and USB packs and an intact DVD. |
| A5, A6 | Stop Builder and Versus on deployment failure before deciding outcomes or spending reserves. | Exercise full match exits and reload. The error text is currently English. |
| B1, B2 | Release a disconnected seat, wait for button release on reconnect and clear HUD timers on reset. | Disconnect while paused, then resume and hand back manually. |
| B3 | Separate traversal direction and bank detail limits per view. Test opposite headings and independent recovery on the same tick. | Stress the two cameras on different banks and return to one view. |
| B4, B5 | Check texture dimensions and 1–8 palettes before use. Retry failed library lookups at load boundaries. | Try missing media followed by a valid pack on target. |
| T1, T2 | Reject empty or unequal manifests, check RAM and exact mask bytes, protect previous captures on failed launches. | Repeat full scripted runs and inspect the saved configuration. |
| T3, T4 | Update heartbeat parsing, require missing checks to fail, include discovery in selftest and support 24-bit native masks. | Verify actual path activity on new mission logs. |

Host tests use synthetic data and injected failures. See [the handoff](HANDOFF.md)
for the current canyon evidence and [the driver](../tools/tests/harness/RENDER_AB.md)
for paired captures.

## Player data and asset loading

### A1 · High · A failed settings save consumes the pending change

**Host probe.** [settings.c](../game/logic/settings.c#L212) clears `g_settings_dirty` before [the platform write](../game/platform/ps2/settings_store.c#L67) reports success. `settings_commit` ignores the return. In a copy of the [options test](../tools/tests/game_options.c) with the save stub returning zero, setting dirty and calling commit twice gave **one write attempt, dirty = 0**. An explicit save or another change can still trigger a write.

[Defeating an ace](../game/logic/aces.c#L291) sets that same flag. A player can unlock a variant for this session and lose the unlock after restarting. The writable-folder path also opens the live configuration with `"w"`, so a failed write can truncate older settings. The card path has a separate staging mechanism.

**Check after repair.** Fail open, short write and close separately. Keep the last good configuration readable. Restore storage and commit again without touching an option. Reload and verify both ace words and an unrelated setting. Test pause exit as well as return to menus.

### A2 · High · A committed map or photo can disappear and its number be reused

**Source trace.** [card_store.c](../game/platform/ps2/card_store.c#L189) verifies a staged payload and writes a commit marker. `finish_replace` removes the old base before writing and verifying the new base. Interruption in that window can leave only `.TMP` and `.OK`, or a partial base. [Startup recovery](../game/platform/ps2/card_store.c#L303) filters for game saves. [Own-file discovery, listing and reads](../game/platform/ps2/card_store.c#L628) consult base names only. This concerns staged `.AC3M` maps and `.JPG` photos. Settings, icons and normal game saves have separate paths.

[own_store](../runtime/src/storage.c#L263) can choose the missing number as free. A later replacement may finish the old transaction and immediately overwrite it. There is a second way to reuse a live slot. `exists` distinguishes a missing file from an I/O failure, but `card_own_there` converts a negative probe result to free space. A transient open or close error is enough if later operations succeed.

**Check after repair.** Interrupt after the marker, after removal and during base write. Reopen the map list, read by number, then save a new map. Preserve validated staged data and reserve uncertain numbers. Inject an open error on an occupied number. Also check [USB and folder writers](../runtime/src/storage.c#L178), which remove before rename and have no corresponding temporary-file recovery. An unmarked temporary file alone does not establish that the write finished.

### A3 · High · A transient card setup error can discard the scheduled flush

**Source trace.** [flush](../game/platform/ps2/card_store.c#L543) takes and clears `pending` before checking card state and creating the directory. A failed `mcMkDir` logs the failure and returns. In contrast, a failed changed-file pass schedules another save. Without a later request the pending image can stay only in memory.

**Check after repair.** Make directory creation fail once with the same formatted card present. Confirm a subsequent flush writes the intended image. On removal or card swap require a new identity check before retrying. Never infer permission to format a replacement card.

### A4 · High · Partial host or USB reads are reported as complete

**Host probe.** [disc_fetch_file](../game/platform/ps2/disc.c#L810) accepts any positive `fread` count and advances `file_at` by all requested sectors. Exercised the unchanged function body with `cd_mode=0` and a GNU cookie stream returning 2,048 bytes then `EIO`. An eight-sector request returned **1**, with **file_at = 8** and **ferror = 1**. The remaining 14,336 bytes had never been filled. This probe bypassed the optical-drive branch.

[wing_planes.c](../game/logic/wing_planes.c#L134) can then treat unfilled bytes as cached and bypass the normal fallback. See also [pantry.c](../game/logic/pantry.c#L77) for the corresponding aircraft pack reader. This demonstrates a load failure mode. It does not establish a link to water flicker.

**Check after repair.** Verify expected bytes against the file extent, allow a real short final sector, reject premature EOF or stream errors and invalidate or reseek the cursor on failure. Retry the same range and the next range. Compare bytes with an uncached read.

## Mission and match outcomes

### A5 · High · Mission Builder can count a failed spawn as a kill

**Host probe and source trace.** [own_unit_show](../game/logic/own_mission.c#L509) can hide a unit and return false on model or resource failure. [wake](../game/logic/own_mission.c#L574) ignores the result. Once a wave has arrived, `down` and `count` treat an inactive slot as defeated. [Goal evaluation](../game/logic/own_mission.c#L610) can award ALL or TARGETS with no actual kill, or fail DEFEND when an ally never appeared. The ordinary outcome check starts after 60 ticks.

**Probe.** Used the source bodies for `wake`, `count`, `down` and `own_mission_tick` with one marked unit in wave zero and a stub for `own_unit_show`. On a failed spawn with the slot inactive, tick 61 yielded WON for TARGETS and LOST for DEFEND. With the slot active and positive HP both remained ON. The probe isolates outcome accounting. It does not measure how often a real pack fails.

**Check after repair.** Fail the only target and a marked ally in both an opening and a later wave. Require a visible load failure or a successful retry. An unavailable unit must never decide the objective.

### A6 · High · Versus can spend the roster on aircraft that never flew

**Host probe and source trace.** [versus_begin and ahab_up](../game/logic/versus.c#L225) ignore the same failure for preloads, ground units and Ahab. Orders and hit points can be assigned to an inactive Ahab. [hunt](../game/logic/versus.c#L292) sets `came` before checking whether the spawn succeeded. On the next tick that aircraft is neither waiting nor alive. The remaining count can reach zero early without a kill or points. The AI respawn timer also resets on a failed appearance.

**Probe.** Two calls to the extracted `hunt` with one planned enemy and the same failed-spawn stub gave `came=1`, remaining 1 then 0, one attempt and zero kills. With a successful spawn the remaining count stayed at 1. This covers roster depletion. The early end condition and Ahab path were inspected separately in source.

**Check after repair.** Force one preload, one later spawn and one Ahab respawn to fail independently. Track planned, pending, live and defeated units. Confirm that every consumed enemy has a legitimate outcome and the duel always has a usable opponent.

## Input, drawing and validation

### B1 · Medium · Removing pad two does not give the aircraft back to the AI

**Source trace, policy to confirm.** [seat_pad](../game/logic/seat.c#L221) uses connection state to gate acquisition. Once occupied, [seat_taken](../game/logic/seat.c#L136) checks identity and world only. Disconnecting does not release the seat. The before/after-AI hooks still handle it as human-controlled. An AI start without a pad and a disconnect after takeover are different cases.

**Check after repair.** Disconnect under throttle, while paused and during respawn. Define a safe pause or hand-back rule. Verify reconnect, manual SELECT + START hand-back and that stale input cannot fire a weapon.

### B2 · Low · Player two can carry a HUD flash into the next flight

**Source trace.** [seat_reset](../game/logic/seat.c#L148) clears stores and special selection but leaves `shown` and `burnt`. The timers are normally decremented in flight and read by [seat_special and seat_flares](../game/logic/seat.c#L332). A quick reset can show the previous flight's indicator against fresh stores.

**Check after repair.** Reset immediately after switching weapons and after using a flare. Compare the next flight's first HUD and ammo values with a clean boot.

### B3 · Medium · One camera can choose the other camera's terrain traversal

**Source trace, visual impact unverified.** [split_begin](../game/logic/split.c#L78) draws the lower view before the upper view. [far_mesh](../game/logic/ports/exe_a/far_mesh.c#L1960) keeps a single static dominant axis per map generation. With topology enabled and the upper camera close to a diagonal (absolute X and Z magnitudes within 0.045), it inherits whichever axis the lower camera last selected. This defeats per-camera hysteresis. It affects traversal and potentially allocation under a tight patch budget. The code keeps the diagonal independent of sign.

**Check after repair.** Hold the upper camera at 45 degrees. Alternate the lower camera between headings dominated by X and Z. Log the upper axis, ring cuts and fallback counts with a warm map, then compare upper-view captures. Also test leaving split mode. This shared state cannot by itself explain a single-player canyon recording.

### B4 · Medium · Two model readers assume the writer's eight-palette limit

**Source trace, asset dependent.** [wing_planes.c](../game/logic/wing_planes.c#L195) fills an eight-entry local palette array before checking the per-model count. [own_mission.c](../game/logic/own_mission.c#L204) checks the global budget but uses the same fixed local capacity. The [pack builder](../tools/ac3lib/unitset.py#L137) limits normal output. The risk concerns damaged or incompatible packs.

**Check after repair.** Reject inconsistent per-model counts before reservation or copying. Confirm valid eight-palette entries still work and rejected entries leave all texture and palette reservations untouched.

### B5 · Medium · A transient unit or aircraft library failure lasts for the whole process

**Host probe.** [unit_models](../game/logic/own_mission.c#L44) sets `s_looked` before opening `UNITS.BIN`. An open error, incomplete table read or allocation failure leaves it set with zero entries. Every subsequent call returns zero. This also suppresses [extra mission units](../game/logic/extra_units.c#L38) and [unlocked variants](../game/logic/skins.c#L36) until a restart, even if the file becomes readable again.

[planes](../game/logic/planes.c#L29) has the same behaviour for `PLANES.BIN`. Linked each production reader separately with an open stub providing a one-entry table. Two calls returned 1 and 1 normally. Failing only the first open gave 0 and 0, with just one open attempt for each reader. The second call never reached the now-available data.

**Check after repair.** Fail the first read then provide the same valid library at the next menu or mission load. Reprobe at a controlled boundary, avoiding per-frame retries on installations that omit the optional pack.

## Test reliability

### T1 · High · A standalone comparison can pass without data or miss changed RAM

**Host probe.** [golden_frames.compare](../tools/tests/golden_frames.py#L232) enumerates only the baseline directory. With tolerance and threshold zero and failure enabled, two empty directories returned 0. Next, two `RAM_1.BIN` files with 1,024 little-endian words each, all 0 versus all 0x8000, plus an extra candidate `TARGET_1_0.BIN`, returned 0 and **0.000%** difference. The [pixel comparison](../tools/tests/golden_frames.py#L90) discards bit 15, and the extra target never enters the loop. The standalone `ab` command also reports capture completion independently of differences.

**Use now.** For a strict pair use [render_ab.py](../tools/tests/harness/render_ab.py#L139) without `--pictures`. It checks target names and actual bytes too. Require a nonempty expected manifest, reject extra and missing files in either direction and keep approximate image comparisons separate from exact state checks.

### T2 · High for test data · Capture can delete earlier evidence

**Source trace.** [golden_frames.run](../tools/tests/golden_frames.py#L136) removes matching binary dumps from the game directory before launching PCSX2. Its backup list omits these files and `GOLDTEST.ELF`, which [cleanup](../tools/tests/golden_frames.py#L216) removes even on failure. [gold.sh](../tools/tests/harness/gold.sh#L14) also deletes its output directory before running.

**Use now.** Give direct runs a disposable game copy and a fresh output directory. Test a failed launch with sentinel files in a scratch directory. Require either an explicit refusal or byte-for-byte preservation of pre-existing evidence.

### T3 · Medium · The counter checker and CI disagree

**Reproduced.** [path_counters.py](../tools/tests/harness/path_counters.py#L33) expects three retired heartbeat strings for subdivided ground, polygons with their own depth and the light list cache. [The heartbeat](../game/platform/ps2/main.c) no longer emits them. Discovery fails `test_every_pattern_is_in_the_heartbeat` and `test_verdicts`. The all-ones fixture reports eleven problems instead of eight. Missing error counters, on the other hand, are only printed. A missing measurement gives no evidence that the measured value was zero.

[The self-test](../tools/tests/selftest.py#L697) includes the route tests but omits this suite. Regenerate the expectations from live paths, separate unavailable counters from zero, and include discovery in CI. Check an older log, a current log and a deliberately incomplete log.

### T4 · Medium · The A/B driver cannot select current high bits

**Reproduced.** [render_ab.py](../tools/tests/harness/render_ab.py#L161) rejects `--native 31 65567` during argument parsing with a maximum of 32767. [The game](../game/logic/settings.c#L93) accepts 0 through 16777215. The specific pair would change native bit 65536, which [the platform](../game/platform/ps2/settings_store.c#L122) consumes. Until the tool supports the full range, use explicit scripted configurations and verify the applied settings in both logs.

**Related trap.** `render_batch` and `render_recovery` accept 64, but neither has a current consumer for that bit. A log echo alone can make a no-op look like a validated change. `native_batch` bit 64 still affects mip residency. Test argument boundaries and demonstrate that a selected path ran before drawing conclusions.

## Coverage and remaining questions

| Check | Result at 2517e5f |
| --- | --- |
| `python3 tools/tests/selftest.py` | Exit 0 on Linux, Python 3.12.16. Includes host C tests, pack checks and VU1 source arithmetic for 8,192 vertices. Aircraft test skipped because `skimage` was unavailable. |
| `python3 -m unittest discover -s tools/tests/harness` | Eight tests, six passed and two failed as detailed in T3. |
| Isolated host probes | A1, A4, A5, A6, B5, T1 and T4 reproduced. Harness discovery reproduced T3. Temporary test drivers stayed outside the tree. |
| Runtime coverage | No PS2 or PCSX2 run, boot test, GS replay, card fault injection on hardware or performance measurement in this audit. |

The repository inventory covered 610 tracked C, header, VU assembly (`.vsm`) and Python paths, including 340 C files under `game/logic`. The review followed changes since the previous audit, call sites and tests. Detailed reads concentrated on storage, asset loading, mission outcomes, two-player state, unlocks, terrain and renderer settings, and test tools. It did not establish line-by-line correctness of all translated routines, hardware paths, language packs, audio or movies.

**Ghosts of the Past remains a separate verification item.** The supplied `214310b` captures predate the current terrain and camera work. Recheck Mission Simulator from entry through the bends, including the low section around 508 ft. Record consecutive frames at fixed settings, camera position and direction, terrain fallbacks, mip changes and draw loss. Compare walls and water separately. Repeat a fixed city route separately as a timing control on each build. No new cause, fix or speedup is established by this review.
