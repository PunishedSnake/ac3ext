# Ace Combat 3 Japanese Rev 1 decompilation

The searchable C listings cover the retail boot loader, ACE3.BIN and the four profiled ACE.BPB overlays. The loaders on the two discs have different filenames and identical bytes. Code at an overlay address must be identified by both the module and the address.

| Image | Indexed C entries | Bytes in indexed bodies (union) | Sites flagged by the independent indirect-flow scan |
|---|---:|---:|---:|
| [loader](source/loader/functions.tsv) | 637 | 77,752 | 104 |
| [resident](source/resident/functions.tsv) | 2,239 | 566,896 | 137 |
| [overlay_1](source/overlay_1/functions.tsv) | 300 | 66,856 | 13 |
| [overlay_2](source/overlay_2/functions.tsv) | 731 | 245,736 | 58 |
| [overlay_3](source/overlay_3/functions.tsv) | 22 | 13,612 | 3 |
| [overlay_4](source/overlay_4/functions.tsv) | 20 | 5,036 | 3 |

Each functions.tsv links a symbol to its listing filename and line, original address ranges (exclusive ends), SHA-256 of those ranges in order, and warnings. The entries include SDK sublabels and basic-block fragments. Overlapping ranges are counted once in the byte column. Names inferred by SDK pattern matching and inferred types need review. The C uses Ghidra types and intrinsics. Start at [the loader's search for ACE3.BIN and transfer via Exec](source/loader/code_80120000.c), [the resident startup and game initialization](source/resident/code_80024000.c), or the [hand-reviewed startup model](startup.c).

## What coverage establishes

* Every byte of the four code extents specified by the JP profile belongs to at least one indexed body. The profile describes code extents within larger pack entries; the surrounding overlay data is used during analysis.
* In the observed loader code range 0x801233e8–0x80136618 and resident range 0x80025724–0x800b0130, the remaining gaps contain zero bytes or six short table/marker spans. Two spans are the startup RAM-size tables. Two resident spans and one loader span contain short records beginning with the bytes for “Ps” (one includes leading alignment). The last span is the three-target Ulz table and its alignment word. Each image's unassigned.tsv lists gaps in the scan envelope. The loader's large trailing region begins with a pBAV sound bank. Its leading region and the resident's leading region include initialized data; the resident's separately profiled data tail begins at 0x800b0130.
* A function-body hash verifies which original bytes the listing describes. It cannot validate an inferred C type or control-flow edge. Return addresses, function pointers, and overlay swaps still require runtime evidence. The indirect.tsv files preserve the independent static scan's open sites. For example, the Ulz jump at 0x800afd28 selects 0x800afd40, 0x800afde4 or 0x800afe90 for version 0, 1 or 2. EnablePAD and DisablePAD at 0x800afbe8 and 0x800afbfc jump through RAM words at 0x800cbfd0 and 0x800cbfd4. Their live targets depend on prior initialization.

## Source recovery and verification

The high-level pass used Ghidra 11.0.3 with ghidra_psx_ldr 2025.06.28 and PSX:LE:32:default. Each program was imported at its guest base, in a separate address space from the other images. Seeds included EXE or overlay profile entry points, candidate stack prologues and address-taken entries. A second pass compared the coverage against psxrecomp's function analysis. Subsequent passes examined uncovered runs and retained additional code fragments. The four small manually translated fragments live in the loader and resident code_fragments.c files. Branch-delay effects are explicit there.

The [recompiler directory](recompiler/) holds the complete C output of a separate psxrecomp pass, compressed losslessly. Extract either archive with `tar -xJf ARCHIVE -C DESTINATION` into its own existing directory. The loader archive contains 35 C shards, its dispatcher, declarations and code-range manifest. The resident/overlay archive contains seven C translation units and AOT_STATIC_AUDIT.json. The latter records 39,063 variants, all required profile entries, and byte guards matching the input images. A variant is a dispatchable translation and several variants can belong to one game function.

The emitter revision is `mstan/psxrecomp@cea1b825e48480530a38815499b8112992a1b2ff`. For the loader, run `psxrecomp-game disc/SLPS_020.20 --strict --project-root . --out-dir loader-output` from the prepared recompiler project. For the resident and overlays, use the repository's [build instructions](../../docs/BUILDING.md) and add `--cps` to the static pipeline step. All 43 generated C translation units passed host GCC syntax checks with this emitter's headers and PSX_NO_DEBUG_TOOLS. This snapshot has not been linked and campaign-tested on hardware. The emitter explicitly leaves full static coverage unproven.

From the repository root, run `python3 decomp/jp-rev1/verify_source.py disc1.bin` or pass the Disc 2 BIN. This checks the full raw-disc hash, every indexed body hash, and every listing location. Both original disc images passed.

## Hand-reviewed startup

Both raw MODE2/2352 images passed the checks in `aot/ac3_jp.json`. The catalogue records SHA-256 over each exact byte span and uses exclusive end addresses. Its overlay entries cover the profiled code extents inside ACE.BPB. Its resident and loader entries cover whole disc files including their headers. Both discs were read and compared for every entry.

## From the resident entry to game initialization

* The ACE3.BIN header selects 0x8002572c. The entry clears words from 0x800bce40 through 0x800cbfe4 inclusive. It reads the second word of the adjacent table at 0x800257dc (0x00200000) and sets SP and FP to 0x80200000. The runtime's initial loader stack therefore applies only before resident startup replaces it.
* GP becomes 0x800bcb74. The word at 0x800b473c is 0x8000. At 0x800257b8 the resident calls the three-instruction A0:39 InitHeap wrapper. The JAL delay slot advances the heap address by four. The arguments are 0x800cbfec and 0x0012c018. The size calculation uses the unadjusted physical BSS end.
* The next JAL enters 0x800261a8. Its first call enters 0x80025724, an immediate return. Its second enters 0x80025f68. That initializer calls 0x800257e8, whose opening instructions assign three pointers relative to GP and pass 320 and 240 to a setup routine. The initializer then sets bit 0 of the word at state + 0x120 before the call to 0x80025b00. The store is in the JAL delay slot. The state pointer is reloaded after the preceding call.
* The game entry continues beyond these calls. If it returns to resident startup, the next instruction is BREAK 1. The later game-entry body and the retail disc loader's own boot sequence still need reconstruction.

## Verification

The four C functions in startup.c are semantic reconstructions from little-endian MIPS disassembly. Descriptive names are editorial. Address-based names indicate unresolved identities. Call prototypes record known call-site arguments, and the C model omits transient scratch-register state. These functions have not been rebuilt to matching PS1 instructions or substituted into the PS2 port.

To reproduce input verification from the repository root, run `python3 tools/ac3tool.py verify-profile aot/ac3_jp.json disc1.bin disc2.bin`. To inspect an individual function, extract ACE3.BIN with `tools/ac3tool.py extract` and hash the catalogue's file offset and byte count. The four words immediately following the resident startup's BREAK are data.

A host-side differential check also executed the original resident entry words in a small MIPS instruction model with branch delay slots, alongside compiled startup.c. Both sides stubbed BIOS A0:39 and the game entry. With incoming RA set to 0, 0x80011234 and 0x801fffe0, the complete 2 MiB memory image, SP/FP/GP/RA and heap arguments agreed at the final break. This checks the resident entry with returning stubs. The separate subsystem initializer at 0x80025F68 also passed a compiled-C-versus-MIPS trace comparison with returning helper stubs. See the [validation report](../validation/README.md) for coverage and known function boundary issues.
