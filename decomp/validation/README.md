# Japanese Rev 1 and LWT v1.1 validation

The inputs are two independent retail disc dumps and their LWT v1.1 patched images. Both pairs passed their AOT profiles. Both JP discs passed verify_source.py for all 3,949 entries. check_lwt.py compared the full contents of the six executable-bearing images on each disc against the published hashes and independently recovered the 17 changed instruction words in already indexed entries. The resident hash includes the new LWT routine installed over diagnostic strings.

| Execution check | Observed result | What was compared |
| --- | --- | --- |
| Selector dispatch | 6,144 cases passed across JP and LWT | Two JAL sites, targets, returned selector, resident helpers and queue effects. See the [selector probe](../lwt-en-v1.1/selector_probe.rs). |
| Resident initializer 80025F68 | 64 matching traces per variant | Compiled startup.c compared with original MIPS under the same ten helper stubs. The traces check call order, arguments, both candidate state words and return value, including a callee changing the state pointer. |
| Terminal operations | 1,600 cases per variant passed | Ten original entries against an independent model derived from their C listings. Compared 1,128 bytes of terminal state and adjacent memory per call, plus return PC. Includes bottom-row scroll, backspace across rows, cursor clamps, embedded controls and NUL termination. The external resident helper at 8002DBE0 was intercepted; its argument was checked. |
| Purge messages | All 332 indexes passed on both variants | Executed the original message builder and resident string helpers, checking all 1,100 grid cells, cursor position and the final-entry return flag. JP uses “:especial data” for indexes 0–9; LWT uses “: special data” for indexes 0–82. |
| Scalar C expressions | 2,448 matching return values per original disc with a prepared stack | GCC compiled 51 simple return expressions extracted from the listings. pspsps executed their corresponding MIPS entries over 48 vectors each. Narrow return values were compared at their declared widths. These checks do not compare side effects. |

All 43 archived psxrecomp C translation units passed GCC syntax checking against the pinned emitter headers (GNU C11, PSX_NO_DEBUG_TOOLS). For all 318 indexed indirect transfers, decoding the original instruction word reproduced the catalogue opcode and source register (279 JALR, 39 JR). The targets reached during gameplay remain unverified.

## Function boundary finding

With the incoming return address in RA and no saved return address on the stack, only 18 of the 51 scalar entries passed. The other 33 passed when the first 4 KiB of the incoming stack held copies of the return address. Results reproduced on both original discs. This is a diagnostic experiment: it does not recover each caller's frame layout. See [per-entry results](scalar_results.tsv).

For example, resident 800A54F8 is listed as returning 1. It sets V0 to 1, then falls through to 800A54FC, which restores RA from SP+0x3C and restores saved registers. Calling 800A54F8 as a freestanding constant-return routine omits the stack contract. These addresses should retain their entry labels while their enclosing functions are reconstructed. Six catalogue entries also carry bad-instruction warnings, split between resident and loader startup.

## Reproduce

From the fork root, supply local raw disc paths. Use standard Python with assertions enabled.

```sh
python decomp/jp-rev1/verify_source.py d1.bin
python decomp/jp-rev1/verify_source.py d2.bin
PYTHONPATH=tools python decomp/validation/check_lwt.py 1 d1.bin e1.bin
PYTHONPATH=tools python decomp/validation/check_lwt.py 2 d2.bin e2.bin
PYTHONPATH=tools python decomp/validation/scalar_cases.py d1.bin /tmp/ac3-cases
```

Use the pspsps revision and RAM configuration in the [headless probe notes](../lwt-en-v1.1/debugger.md). Copy scalar.rs and terminal.rs into psx-core/examples in that checkout. Run the scalar example with the case directory, then repeat with the additional argument frame. The empty-stack run deliberately reports failures. The terminal example takes the raw decompressed BPB entry 4 for each variant. The case generator writes the JP entry as overlay_4 in the output directory. Repeat the generator with d2.bin to reproduce the independent disc check.

A matching source hash establishes which bytes a listing describes. End-to-end equivalence still requires a linked reconstruction, comparative gameplay traces and hardware-facing tests. The scalar filter selects simple integer returns. Rendering, audio, streaming, timing, save/load and mission progression need their own coverage.

For the initializer comparison, compile initializer.c and ../jp-rev1/startup.c with GCC using -ffunction-sections -Wl,--gc-sections. Capture its stdout. Run initializer.rs as a pspsps example against each extracted ACE3.BIN. Each output matched all 704 lines from the compiled model.

The purge example takes jp or lwt, the corresponding ACE3.BIN, and unpacked overlay 4. It checks the strings produced by the game before GPU rendering.
