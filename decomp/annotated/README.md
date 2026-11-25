# Reading the Japanese and LWT code

[Symbol index](symbols.tsv) · [Japanese listings](jp) · [LWT listings](lwt) · [Original Ghidra indexes and byte ranges](../jp-rev1/source) · [LWT instruction differences](../lwt-en-v1.1/README.md)

Look up a function by **image and entry address**. The symbol index gives the alias used in C, the basis for that alias, the original symbol, and any matching upstream methods and paths. The Japanese listings cover the loader, resident and overlays 1 through 4. The LWT directory contains the 15 separately exported routines, including the original music selector as a control. Consult the variant diff for other functions that use changed data.

## Core paths

| Entry | What the Japanese listing shows | Significance for modifications |
| --- | --- | --- |
| Loader `801233E8` | The boot path initializes the CD subsystem, searches for the executable and transfers control through Exec. | Keep loader addresses scoped to the boot executable. |
| Resident `800261A8` | The main loop updates the display environment, flips buffers, polls and maps input, services sound, runs the scene state machine and pumps CD work. It then records timer readings and waits on VSync. | Frame order matters for changes to streaming and display. See [main loop](jp/resident/code_80024000.c). |
| Resident `800339E0` | The flight-frame routine selects per-buffer packet storage, links an ordering table, clears per-frame fields and calls the phase tick through a function pointer. View and matrix updates follow the callback. | The callback is an entry point for phase-specific simulation. Changes to the common routine affect multiple phases. See [flight frame](jp/resident/code_80030000.c). |
| Resident `80056778`, `80041920`, `8004197C` | The timed radio sequence uses a voice handle. When its event pointer is empty and the active voice has finished, it clears the face state and requests panel closure. Opening a panel records the zero-based atlas index and screen coordinates. | Track the cue, stream, face and subtitle panel separately. The close path ties panel lifetime to voice completion. See [dialogue analysis](../assets/dialogue/README.md). |
| Resident `80057CD0`, `80057CC4` | Movie setup requests a table-selected resource. Its completion callback clears the pending field. | This is a trace point for 52X, the unsubtitled final FMV. The exact stream and subtitle lookup for that movie remain open. |
| Resident `80054EBC`, `8005697C`, LWT `80025178` | Command 37h changes its call target. The replacement handles selector FFh first. State byte 1Eh forces selector 4. A stream change compares the low 11 ID bits before cancelling and requesting playback. Both handlers return the effective selector. Command 38h retains the original target. | LWT reports fixes for M27 and M29. The exact track IDs and mission-to-state relationship need a gameplay capture. See the [named LWT handler](lwt/resident/80025178.c). |
| Overlay 3 `8011E474` | The credits routine scrolls and filters draw-list entries. LWT changes the signed threshold from -49 to -112. | Compare visibility near the screen edge with translated credits. See [patched credits](lwt/overlay_3/8011e474.c). |

LWT also reports that Search articles show an image whenever a non-generic image is available. The responsible data record or selection code still needs to be identified. The music replacement alone cannot establish the implementation of the article change.

## Name provenance

The 3,950 index rows comprise 3,949 Japanese entries and one LWT-only entry. Of these, 2,115 carry upstream candidate names. Another 73 describe simple return expressions in the guest listing. **894 retain an address-based alias** because their purpose is unresolved. The remaining names come from existing symbols, reviewed listings and one exact-byte candidate. Interior entries and decompiler warnings remain visible. Generated behavior comments summarize observable calls, returns and control flow. They vary in depth with the available evidence.

The naming reference is [sal063/AC3-decomp at 31f7019](https://github.com/sal063/AC3-decomp/tree/31f7019b7a9ce3a1ad31339be7431b6a6e199449). Only method names and file paths are extracted. Upstream methods can cover the same guest address, omit return values or express a subsystem in a different host model. Overlay-specific method prefixes help disambiguate shared addresses. Unqualified address matches remain provisional, including when the address occurs in only one of our function indexes.

## Reproduction

From the fork root, with the reference checkout at the revision above, generate into a fresh directory and compare it with the committed C and TSV files.

```sh
python decomp/analysis/annotate.py /path/to/AC3-decomp /tmp/ac3-named
python decomp/analysis/verify_annotations.py /tmp/ac3-named
diff -ru --exclude=README.md decomp/annotated /tmp/ac3-named
```

The verifier checks symbol locations and checks that edits to the original listing tokens are confined to identifiers, comments and whitespace. It does not establish semantic equivalence of candidate names. For byte-range and variant checks, use the disc validators under [jp-rev1](../jp-rev1/verify_source.py) and [validation](../validation/check_lwt.py). These reading copies are research sources outside the PS2 runtime build.
