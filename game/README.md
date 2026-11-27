# game/ — the native C game

Ace Combat 3's game code, rewritten as documented C for the PS2 (ee-gcc,
ps2sdk). Based on sal063's [AC3-decomp](https://github.com/sal063/AC3-decomp),
used with permission. See [docs/NATIVE.md](../docs/NATIVE.md) for the plan.

| Path | What |
| --- | --- |
| `include/ac3/types.h` | basic types, sign extension |
| `core/mem.h` | the game's PS1 address space (RAM, scratchpad) |
| `core/stack.h` | guest stack frames for locals passed by address |
| `core/state.h` | state outside RAM: stack pointer, current phase, carried registers |
| `core/hw.h` | the PsyQ-level hardware services the game calls (platform-provided) |
| `core/guest.h` | guest addresses of global variables |
| `flow/` | boot, main loop, display buffers, phase dispatch |
| `pending.h` | functions not yet ported (the host build borrows them from upstream) |

## Conventions

- Each ported function names its original guest address (`/* 800260C0 */`)
  and the upstream file it comes from (file header).
- Guest addresses and structure offsets are named (`G_SCENE`, `SCENE_PHASE`);
  interpretations not yet confirmed in the game are marked "(inferred)".
- Module prefixes: `boot_`, `frame_`, `scene_`, `display_`, `phase_`, ...
- C11 with GNU extensions; builds warning-free with `-Wall -Wextra`.

## Verifying a port

```
tools/reference/build.sh <AC3-decomp checkout>          # upstream reference: ac3ref
tools/reference/hybrid/build.sh <AC3-decomp checkout>   # this C game + upstream for the rest: ac3hybrid
```

Run both with the same disc, pad script and `--hash FILE`. The hash files
(per field: RAM and VRAM hashes) must be identical. To port a function, move
it from `pending.h` into its module, delete its line from
`tools/reference/hybrid/bridge.cpp`, and check the hashes.

Status: boot, main loop, display buffers and phase dispatch are C; identical
to the reference for 4,000 fields (boot, title, account creation, menus, news).
