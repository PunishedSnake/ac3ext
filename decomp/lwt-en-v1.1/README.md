# Load Word Team v1.1 executable changes

Both Japanese Rev 1 raw disc images were independently patched with the official LWT English v1.1 xdelta for the corresponding disc. The original and resulting pairs passed their respective repository profiles. Both patched discs contain the same six executable-bearing images and the same instruction changes.

## The redirected call

The resident script dispatcher at `0x80054EBC` handles two adjacent commands that illustrate the scope of the change. Opcode `0x37` takes a saved selector byte and calls the replacement through the `jal` at `0x80055A3C`. Opcode `0x38` takes an inline selector and still calls the Japanese routine at `0x8005697C`. The original routine's bytes survive intact. The replacement occupies 168 bytes at `0x80025178..0x8002521F` (inclusive), starting at file offset `0x15978` in ACE3.BIN. The Japanese image stores graphics diagnostics there, beginning with the strings ClearImage, ClearImage2 and LoadImage.

| Input at the replacement entry | Behavior |
| --- | --- |
| Selector is 255, any state | Call `0x8002C71C(0)` and return 255 without looking up an entry. |
| Any other selector, byte at `0x800BF65C` equals 30 | Use selector 4 for both the table lookup and the return value. |
| Any other selector and state | Use the supplied selector for both. |

For a table lookup, both versions read a pointer from `0x800B2334 + 4 * selector`. They compare the low 11 bits of the pointed-to halfword with the low 11 bits returned by `0x8002CAD0()`. On a mismatch they call `0x8002C71C(0)`, reload the pointer from the same table slot, and call `0x8002C8D8(pointer, 0, 0)`. The extra state check is the behavioral change. The identity of state 30 in gameplay remains unverified.

[Replacement C](ghidra/resident/80025178.c) · [Japanese routine in the patched image](ghidra/resident/8005697c.c) · [Dispatcher C](ghidra/resident/80054ebc.c)

## Other executable differences

| Image | Differing bytes per disc, including data | Existing Japanese catalogue entries with changed instructions |
| --- | ---: | ---: |
| Boot executable | 0 | 0 |
| ACE3.BIN | 193 | 11 |
| Overlay 1 | 37 | 0 |
| Overlay 2 | 68 | 0 |
| Overlay 3 | 154,890 | 1 |
| Overlay 4 | 5,648 | 1 |

The comparison covers the complete loader and resident files and the four unpacked overlay entries. Instruction counts use the exact byte ranges in the Japanese functions.tsv files. The new routine occupies former data and is counted separately. The 13 existing entries contain 17 modified instruction words.

* **Graphics diagnostics.** Eleven words change across ten resident functions. Ten replace an upper address half of 0x8002 with 0x8001. For example, the old ClearImage diagnostic pointer now addresses binary data at 0x80015178. At 0x800AB120 an address addition is replaced by a load-upper-immediate, selecting 0x80010000, which contains the “bye bye..” string. A developer enabling these diagnostics should check the format pointers.
* **Overlay 3.** The scrolling renderer at 0x8011E474 advances the first displayed entry as its vertical coordinate falls below a signed threshold. At 0x8011E580 LWT changes that threshold from −49 to −112. Entries with coordinates −112 through −50 can stay on the draw list longer. [Decompiled loop](ghidra/overlay_3/8011e474.c)
* **Overlay 4.** Four address immediates in the purge-message builder at 0x800CE2E4 move by −0x10. They select the relocated strings “: special data”, “: parameter”, “: subsystem” and “ purged”. The first three gain a space after the colon. For indexes 0 through 9 the instruction still points to 0x800CD694, but the data there changes from “:especial data” to “: special data”. The [execution test](../validation/purge.rs) checked all 332 messages on both variants. [Decompiled message builder](ghidra/overlay_4/800ce2e4.c)
* **Resident data.** At 0x800B2154 and 0x800B21D8, the little-endian value 0x0831 becomes 0x0842 and 0x083C respectively. At 0x800B23F6 the byte 0x28 becomes 0x04.

[All changed instruction words, in on-disc byte order](changed-words.tsv) · [Image SHA-256 inventory](hashes.tsv)

## Reproduction and checks

Obtain the two disc deltas from the [official LWT release](https://loadwordteam.com/projects/ace-combat-3-electrosphere-a-complete-fan-translation/). Run from the repository root with the source BINs named d1.bin and d2.bin.

```sh
python tools/ac3tool.py verify-profile aot/ac3_jp.json d1.bin d2.bin
xdelta3 -d -s d1.bin lwt-ac3es-disc1-v1.1-160e1555.xdelta e1.bin
xdelta3 -d -s d2.bin lwt-ac3es-disc2-v1.1-160e1555.xdelta e2.bin
python tools/ac3tool.py verify-profile aot/ac3_lwt_en.json e1.bin e2.bin
```

Ghidra 11.0.3 produced the C listings under ghidra/ from the patched resident and overlays. They are analysis listings with inferred types. Unicorn 2.1.4 executed the original and replacement MIPS routines in isolation for 1,536 cases each, covering every byte selector, state bytes 29/30/31, and matching and mismatching masked IDs. The external routines were stubbed and the reset stub changed the table pointer to test the reload. Return values and call traces matched the behavior above. In-game playback was not tested.

## Uploaded archive comparison

The supplied archive contains ProjectNEMO v0.9b3 disc deltas. Applying each to its own fresh Rev 1 base gives a different result from LWT. Neither NEMO disc changes an instruction within a catalogued function. On both, overlay 3 differs in 117,943 bytes. On disc 1 ACE3.BIN also changes one data byte at 0x800B21D8 from 0x31 to 0x3C. Disc 2 retains the original ACE3.BIN. The boot executables and overlays 1, 2 and 4 match the Japanese images.
