# Ace Combat 3: Electrosphere (JP, SLPS-02020/02021 Rev 1): code map for recompilation

All facts below were derived from disc bytes and cross-checked. No game data is in this package.

## Disc layout
- `SLPS_020.2x`: small loader (PS-X EXE @ 0x80120000, 0x75000). Identical on both discs.
- `ACE3.BIN`: **resident program**, PS-X EXE @ 0x80010000, t_size 0xAD000. Identical on both discs.
- `ACE.BPB` / `ACE.BPH`: data pack (574 entries) and index. Identical on both discs.
  - BPH: `'ACE3'`, 3, ?, ?, count(574), then `{u32 flags<<24 | size_in_words, u32 sector_offset}`.
  - Entries are nested containers: `u32 n, u32 offsets[n]` (first offset == 4+4n).
- `ACE.SPB` / `ACE.SPH`: streams (FMV/XA). The only real per-disc difference.
  - SPH: `'ACE3'`, disc#, 0x19990427, 0, count(487), then `{u32 flags|len_sectors, u32 offset}`.
  - Flag bit 29 = on disc 1, bit 30 = on disc 2, bit 31 = on this disc (holds for all 487 entries).
  - FMV container: custom Namco format, 320x176, 4 sectors/frame, XA audio every 8th sector.

## Ulz compression (decoder in ACE3.BIN; dispatcher 0x800AFD08, jump table 0x800AFD30)
Header: `'Ulz\x1a'`, `u32 size | version<<24`, `u32 lit_off | nbits<<24`, `u32 ref_off`, flag words @ +0x10.
- v0 (0x800AFD40): byte LZ with sentinel-bit flag words; dist=(v&mask)+1, len=(v>>n)+3
- v1 (0x800AFDE4): halfword LZ; n-1 bits, dist=((v&mask)<<1)+2, len=((v>>(n-1))+2) halfwords
- v2 (0x800AFE90): byte LZ with counted 32-bit flag words and an explicit size
`tools/ac3lib/ulz.py` decodes all 2256 blobs in ACE.BPB to exactly their declared sizes.

## Complete code inventory (game's own module table @ 0x800B0154)
Record = `{export table ptr, module id, start, end}`; table has exactly 7 records.

| id | range | export table | source |
|---|---|---|---|
| -1 | 0x80010000-0x800CBFB8 | 0x800B0A10 (18 fns) | ACE3.BIN |
| -1 | same | 0x800B2BE0 (6), 0x800B2BF0 (2) | ACE3.BIN |
| 1 | 0x800CBFE8-0x800DDA80 | 0x800DCB00 | ACE.BPB entry 1 (raw, 72,340 B): front-end / menus |
| 2 | 0x800CBFE8-0x80112E34 | 0x801097A8 | ACE.BPB entry 2 (raw, 290,380 B): main game/flight |
| 3 | 0x800CBFE8-0x8011EAC8 | 0x8011E854 | ACE.BPB entry 3 (raw, 338,656 B; ~13.5 KB code at the end, rest graphics) |
| 4 | 0x800CBFE8-0x800D1550 | 0x800CF2A8 | ACE.BPB entry 4 (raw, 21,860 B): mission-script/debug command module |

The overlays are **not** compressed. No other BPB entry (including all Ulz payloads) contains code.
The module roles in the table are inferred from embedded strings; confirm them at runtime.

## Translation patches vs. code
- LWT v1.1 ACE3.BIN: a new function at 0x80025178 (written over dead libgpu debug strings),
  a jal at 0x80055A3C redirected to it, about 10 `lui 0x8002 -> 0x8001` pointer edits, and table bytes at 0x800B21D8.
- LWT overlays: code extents of modules 1 and 2 are byte-identical to JP. Module 3 has one immediate
  changed (0x8011E580 `slti -0x31 -> -0x70`); module 4 has four sprintf format pointers -0x10
  (0x800CE378/94/AC/BC).
- NEMO v0.9b3: 1 byte in ACE3.BIN (0x800B21D8, same as LWT; the M27 music fix). Overlay code is identical to JP.

## AOT profiles (`aot/`)
`ac3_jp.json` and `ac3_lwt_en.json` use the psxrecomp "AOT methods v1" schema: `psx_exe` for ACE3.BIN,
`fixed_address_extents` (code-only run) for each overlay, a `words` check on all 28 module-table words,
and a `disc_set` over both discs. Verified with `tools/ac3tool.py verify-profile` against all four images
(a cross-variant check correctly rejects mismatched overlays). Not yet run through psxrecomp's own
`aot_overlay_pipeline.py`.

## Notes
- psxrecomp is PolyForm Noncommercial (fine for a free fan port). Its runtime JIT/interpreter tiers
  can't exist on PS2, so full AOT coverage like this inventory is a hard requirement there.
- The existing "AC3 Japan Recomp" scaffold (GPL-3) only seeds the loader EXE, targets NEMO-patched
  disc 1, and has no ACE3.BIN or overlay coverage.

## Codegen results (2026-11-24)
Toolchain: psxrecomp recompiler (built from source), ps2dev EE GCC 15.2.0 (`mips64r5900el-ps2-elf`).

- `aot_overlay_pipeline.py extract` and `static`: **5 images / 5 recipes verified**. Audit: all native
  pairs valid, all guards match original disc bytes, for both the JP and LWT-EN profiles.
  - Required profile facts: loader EXE excluded from overlay discovery (it's the boot EXE);
    ACE3.BIN data tail 0x800B0130-0x800BD000 excluded (the recompiler otherwise decodes the module table
    as 5 unsupported instructions).
- Standalone `psxrecomp-game ACE3.BIN`: 2,620 functions, 180 shards, 6.5M lines (mostly #ifdef'd instrumentation).
- **EE compile, -O2 -G0 -DPSX_NO_DEBUG_TOOLS: every file compiles with 0 errors and 0 warnings.**

| object | EE .text |
|---|---|
| ACE3.BIN (static unit 0000) | 5.00 MB |
| static dispatcher (39k guarded variants) | 2.44 MB + 380 KB bss |
| overlay 2 (main game) | 1.87 MB |
| overlay 1 (front-end) | 0.59 MB |
| overlay 3 / 4 | 91 KB / 42 KB |
| **total** | **10.0 MB** (of 32 MB EE RAM) |

- Runtime ABI the generated code needs: **29 external symbols** (memory read/write by width,
  GTE read/write/execute, syscall, interrupt checks, unknown-dispatch, VSync HLE, CPS mode, guards).
- With cycle-accurate mode off, every guest load/store is an out-of-line `psx_read_*`/`psx_write_*`
  call. A PS2 runtime should provide an inline 2 MB main-RAM fast path.

Reproduce: see `docs/BUILDING.md`. Generated C is derived from your disc, so keep it private.
