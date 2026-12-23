# game/ — the native C game

Ace Combat 3's game code, rewritten as documented C for the PS2 (ee-gcc,
ps2sdk). Based on sal063's [AC3-decomp](https://github.com/sal063/AC3-decomp),
used with permission. See [docs/NATIVE.md](../docs/NATIVE.md) for the plan.

| Path | What |
| --- | --- |
| `include/ac3/types.h` | basic types, sign extension |
| `core/` | guest memory, guest stack frames, state outside RAM, hardware API, guest addresses |
| `flow/` | boot, main loop, display buffers, phase dispatch (reviewed and documented) |
| `logic/` | the rest of the game: 2,700 functions in 300 files, translated from upstream by `tools/port/cxx2c.py` and being reviewed module by module |
| `logic/port.h` | common header of logic/: helpers, geometry (`logic/geom.h`) and hardware APIs, generated declarations |

## Conventions

- Each ported function names its original guest address (`/* 800260C0 */`)
  and the upstream file it comes from (file header).
- Guest addresses and structure offsets are named (`G_SCENE`, `SCENE_PHASE`);
  interpretations not yet confirmed in the game are marked "(inferred)".
- Module prefixes: `boot_`, `frame_`, `scene_`, `display_`, `phase_`, ...
- C11 with GNU extensions (nested functions remain in translated code until
  review turns them into static helpers).
- Upstream's PC-renderer extensions (precise vertices, widescreen squeeze,
  view-distance terrain, frame interpolation, its settings pages) are not part
  of the game and are stubbed or removed; the PS2 gets its own enhancements.

## Verifying

```
tools/reference/build.sh <AC3-decomp checkout>             # upstream reference: ac3ref
tools/reference/hybrid/build_full.sh <AC3-decomp checkout> # this C game on upstream's PS1 machine model: ac3full
```

Run both with the same disc, pad script and `--hash FILE`: the per-field RAM
and VRAM hashes must be identical. `--ram-dump F,PATH` writes guest RAM at a
field for finding the first difference.

Status: all game code builds as C (strict: implicit declarations, int/pointer
mixing and incompatible pointers are errors). Identical to the upstream
reference for 20,000 fields: boot, title, account creation, Data Swallow
menus, briefing and mission 1 flight.
