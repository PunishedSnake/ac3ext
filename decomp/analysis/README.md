# Function catalogue and first-pass analysis

[Browse the annotated C listings, core paths and cross-project symbol index](../annotated/README.md).

The six tables cover all 3,949 entries in the Japanese Rev 1 function indexes. Addresses are scoped to each image because overlays reuse the same RAM. Open the named file and line under the corresponding jp-rev1/source directory for the full listing. The Japanese catalogue also records byte ranges, hashes and unassigned fragments.

| Image | Functions |
| --- | ---: |
| [Loader](loader.tsv) | 637 |
| [Resident](resident.tsv) | 2,239 |
| [Overlay 1](overlay_1.tsv) | 300 |
| [Overlay 2](overlay_2.tsv) | 731 |
| [Overlay 3](overlay_3.tsv) | 22 |
| [Overlay 4](overlay_4.tsv) | 20 |

Each row records the source location, visible behavior, syntactically detected callees, named data references and inherited decompiler warnings. Twenty-four entries have interpreted purpose notes. The other entries record observable features, including switch dispatch, loops, named calls, simple returns and short function bodies where available. “Purpose unresolved” marks entries where those rules yield no behavioral description. A blank call or data field can also reflect indirect access, an incomplete listing or an unrecognized expression. Textual call detection may include decompiler intrinsics, and decompiler types and symbols remain provisional.

Run python decomp/analysis/catalogue.py from the repository root to regenerate the tables. The [LWT variant report](../lwt-en-v1.1/README.md) documents the additional resident routine at 0x80025178 and links the changed functions to their variant-specific listings.

Overlay 4 now has an interpreted note for every indexed entry. Its terminal state stores the 44 × 25 character grid at offset 4, column and row at 0x450 and 0x451, cursor mode and animation counter at 0x452 and 0x453, and the script delay and record index at 0x460 and 0x462. The grid dimensions agree independently across clearing, scrolling, cursor clamping and drawing. Two indexed addresses are interior entries that rely on registers set earlier in the enclosing routine.

## Function names and hardware terminology

[Variant-aware name map](function_names.tsv) covers each original catalogue entry plus the additional LWT implementation. Names are aliases for reading the listings. Existing symbols retain their provenance. Exact-byte candidates require identical covered bytes, matching relative range layout, at least 32 bytes and agreement among named peers. Identical code may still operate on different data. Regenerate with python decomp/analysis/name_functions.py.

The LWT column compares instruction bytes within each original function's recorded ranges. A function marked “same” can still display different text or receive different table values. The 13 modified entries and the added routine all have reviewed aliases. Diagnostic strings in the Japanese resident identify ClearImage, LoadImage, MoveImage, ClearOTag, ClearOTagR, PutDrawEnv, DrawOTagEnv and LoadImage2 even where LWT changes a diagnostic pointer.

The terminal font renderer emits GP0 opcode 0x66 with dimensions 0x00100006. The GPU command encoding identifies a semi-transparent, textured, variable-size rectangle; its size word gives 6 by 16 pixels. Overlay 4's rectangle-copy wrapper passes the active source rectangle and destination (704,0) to MoveImage. This is a framebuffer-to-framebuffer transfer, distinct from uploading font data from main RAM. The internal table selector, including LWT's state 30 check, remains game-specific. Its name describes the selection rule without guessing a mission or sound identity. [PSX-SPX GPU command reference](https://psx-spx.consoledev.net/graphicsprocessingunitgpu/)
