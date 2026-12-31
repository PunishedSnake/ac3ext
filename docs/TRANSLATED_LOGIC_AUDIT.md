# Translated game logic and aircraft expansion

31 December 2026. Branch `codex/adaptive-pages`, PR #12. The independent
report reviewed `2195632`. This pass checked its claims against `1eb02cf`
and traced the translated code that consumes the same data. The tests use
synthetic guest RAM and file records. They establish capacities and failure
behaviour. They cannot establish which malformed inputs occur on a retail disc.

## New Game card formatting

**Open at `6a82df9`.** The player reports that New Game fails to format
a blank card while post-mission saving can format it. This is a separate
finding from the independent audit. The 123127 capture loaded an existing
save, so it cannot demonstrate the failing branch.

1. In [title_new.c](../game/logic/title_new.c), `t1_n13_init` selects
   the prompt for card status 3. `t1_n13_run` accepts button mask `0x40`
   and cancels with `0x20`. `t1_new_sub` dispatches `0x800D061C` to
   `t1_n13_format`. The selected slot is the byte at state + `0x5A`.
2. `t1_card_format` at guest `0x800D5E74` waits for `t1_cards_idle`,
   calls `unported(0x800AD808u, ...)`, discards the slot, resets the poll
   flags and returns -1 if execution continues. The caller treats -1 as
   completion and advances to state 14, substate 3, which creates a file.
3. Compare [o1_card_format](../game/logic/ports/o134/card_operations.c)
   at the same guest address, [o2_card_format](../game/logic/ports/o2_b/pilots.c)
   and [o2_save_format_step](../game/logic/ports/o2_b/save_steps.c).
   The working helper calls `card_format(0x800AD808u, slot << 4)`.
   The duplicate O1 poll also treats failure as completion. Check its
   dispatch before assuming it runs on this screen.
4. [libcard.c](../game/logic/ports/lib/libcard.c) writes directory and
   broken-sector frames, then the MC header, reads it back and loads the
   directory through [card.c](../game/platform/card.c). This operates on
   the guest image. [card_store.c](../game/platform/ps2/card_store.c)
   delays physical writes for 30 quiet fields. Its `flush` rechecks the
   device, change latch and header before `mcFormat`. Guest success alone
   cannot prove the physical operation succeeded.

**Repair plan.** Reuse the translated formatter after the confirmed
prompt. Validate slot 0 or 1 before indexing. Keep polling while busy,
recheck that the selected card is still unformatted, reset the poll
flags on completion and handle wait, success and error distinctly.
Only success may enter file creation. Route failure or a change back to
a visible error or card selection. Preserve the existing deferred storage
and card-change checks. Never call `mcFormat` directly from the title UI
or automatically retry it on a replacement card. Check how a physical
failure is reported if the guest header was already accepted.

**Regression plan.** Extend `tools/tests/ps2_runtime_regression.py` using
the real title dispatch/helper and a memory-backed device. Exercise both
channels (`0x00` and `0x10`), pending I/O, cancel, invalid slot, removal,
replacement, a formatted card with data, failed frame writes, failed
physical format, successful create and save/reload. Assert that only the
confirmed slot changes. Repeat on disposable PCSX2 cards through both
menus and reboot. Leave `TESTFMT.TXT` absent because the test-build
shortcut would bypass the prompt. Never use a card with valuable saves.

## Independent findings

Changes in `6f1f4c7` and `5d69540` address the twelve reported issues.

| Report | Evidence and correction |
|---|---|
| 1 | At world +0x250 the selector and catalogue need 64 pointers. The old four-byte allocation put the remaining pointers inside the first records. One allocation now contains a 256-byte table and 64 distinct 28-byte records. |
| 2, 6 | UNITS has space for eight palettes and four detail offsets. Validate the record before use and the packed vertex, polygon and palette references before conversion or painting. |
| 3, 5 | Each TILES set has 16 page references and room for 511 numbered tiles. Check file regions, page and level indices, geometry lengths and corners before consumers use them. |
| 4 | An exhausted flash pool returns zero. Ground impacts now skip that allocation's writes. |
| 7, 8 | Require release sums, pin the downloaded SDK archive by SHA-256, separate SDK caches by digest and filter tar entries. An existing locally installed SDK stays under the developer's control. |
| 9 | An unavailable emblem library can be tried again at a load boundary. A failed read cannot publish a partial table. |
| 10 | Native C warnings are visible. With profile feedback enabled, missing profiles are quiet and stale profile mismatches remain warnings. Regenerate profiles after changes to hot code. |
| 11, 12 | Validate language identifiers before copying them and diagnose malformed launcher name mappings during argument parsing. |

The training set marked `after 75b44d4` gives GCC an inconsistent edge
count for the revised targeting code. Only `targeting.o` skips that set.
A new training revision restores its profile automatically.

The PS2 sound sender also checks whether a failed RPC disabled audio before
appending commands or sample data. This is a failure-path precaution. No
timeout was reproduced on a console.

For a new SDK archive, update the corresponding digest in `ac3resub.py` after
checking its provenance. A rolling upstream asset changing will stop a fresh
download until the pin is updated. A custom download requires
`AC3RESUB_PS2DEV_SHA256`. For tar installs use Python with `tarfile.data_filter`.

## Aircraft and save compatibility

The biggest additional finding was the simulator writing a halfword per
unlocked row starting at menu +0x1E0. Row 64 lands on the saved selection
at +0x260, row 65 on the count and row 74 on the packet pointer at +0x274.
The stock roster with ace rewards can already cross this boundary.

| Domain | Contract |
|---|---|
| Stock | IDs 1 through 36. The regular simulator lists 35. Mission 42 retains its one aircraft, ID 24. |
| Imports | IDs 37 through 159, up to 123 PLANES records in file order. Each must reference a stock base for the original tables. |
| Ace rewards | IDs 160 through 223. The two existing 32-bit unlock words permit 64. Changing their order changes existing unlocks. |
| No aircraft | ID 255 remains reserved. Zero is also used for an empty selection. |
| Crew | Up to 159 stock and imported choices. This does not increase simultaneous flight slots, texture storage or model residency. |

`game/logic/roster.h` owns the runtime limits. The EE list stores the actual
IDs. Only the first 64 rows are mirrored into the legacy menu as base IDs.
Read the selection with `o2x_hangar_id` and use `o2x_hangar_base` for stock
descriptions. Do not index stock packs with an expanded ID. Preserve the
order of existing imports and rewards. Adding a 65th reward requires a save
migration before raising the limit.

PLANES records must fit the file's declared length, identify a valid base
and have terminated names. The model and flight limits match the builder
(16,384 and 27,000 bytes). Each loadout bank holds at most four choices.
Gun codes are 0 through 5 and weapon codes 0 through 8. The runtime rejects
a bad table as a unit so later IDs never shift. This validates outer ranges,
not every embedded TIM or model command.

## Other translated paths

| Area | Evidence and action |
|---|---|
| Mission and briefing | Bound 60 mission rows, seven aircraft per story row, four image rectangles, 32 markers, eight captions and four palette entries per category. Don't subtract more skipped pages than remain. Keep page progress below the score arrays. |
| Results | The 64 markers stop at +0x110. The two banks at +0x110 and +0x270 each hold eight 44-byte rows with 40 bytes for the label including NUL. Keep counting known labels after a bank fills. Ignore additional unique labels and excess markers. |
| Replay | The recorder reserves 64 bytes after the wrap point. Allow a final record to cross it, stop on a zero length or a missing frame terminator after one lap, and advance over invalid words when reclaiming space. Check the 64 subjects and 32 missile records independently of the encoded index width. |
| Flight | Reject out-of-range pair references and trail handles. Preserve the allocation sentinel of -1. Ignore unavailable missile alert slots and invalid radio mission rows. |
| Sound and HUD | Keep mixer indices within 24 voices. Use the next table as the upper bound for sound definitions. Two message lines share 32 glyphs. The next two words are live message state. |
| Title and saves | Bound menu formatting to 511 bytes plus NUL and terminal lines to 255 plus NUL. Guard keyboard banks, pilot names, icon copies, fade and flag indices, ranks and card listing. BIOS directory names are 20-byte fields and may have no terminator. Keep the existing file layout. |
| Presentation | Guard 100 ending trail points, five cues per bank, upload rectangles and the 62-segment hangar star path. Preserve the regular simulation and display cadence. |

## Evidence still needed

Some candidates in the report concern disc-specific table lengths. Get the
actual directory sizes or a capture of the commands before changing those
limits. In particular, verify profile and route tables, glyph widths, pilot
label tables, briefing mission-list length, demo stream indices, title
substate tables, radio/message IDs, ending strip timing and the ray-cell
and entity-link scratch budgets. Check second-seat initialization before
changing swaps. A partial seat swap would mix the two players' state.

The old zero-count hangar modulo was inside a count-controlled loop.
The current navigation also rejects a stale count or selection. The language
list already caps its entries below the highlight array size. Replay camera
division uses the guest division helper. These observations alone do not
establish crashes. This is a targeted review, not certification of every
translated function or a comparison against every original instruction.

## Verification

Run `python tools/tests/selftest.py` on Linux with GCC for the host programs.
The existing build workflow also checks the launcher on Linux and Windows
and links manual, console and scripted PS2 executables.

* `roster.c` exercises 222 selectable rows, checks every ID and the menu
  canaries, wraps selection, enters the single-aircraft path and writes
  through all 64 panel pointers.
* `libraries.c` checks retries, malformed imports and truncated unit geometry.
  `tile_bounds.c` checks counts, references, corners and a short tile blob.
* `translated.c` exercises ring wrap and malformed records, missiles, pairs,
  trail handles, voices, HUD strings, formatting, ranks and result banks.

For the next manual run, use a copy of an existing completed save. Open the
catalogue and simulator, cycle past row 64, change variant and weapon, launch
an imported aircraft with wingmen, then return to a stock aircraft and
mission 42. Check a long replay across wrap, a crowded results screen, a
briefing resume, both name-entry keyboards and save/reload. Check software
PCSX2 first and repeat the menu, audio and replay transitions on a retail PS2.
Keep the existing Hybrid and field scheduling defaults for comparisons.
