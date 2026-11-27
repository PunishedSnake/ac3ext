# The PS2 platform layer

The native game (game/) calls the hardware the way the original did: through
the PsyQ libraries' services (core/hw.h, logic/hw_api.h: VSync, DrawOTag,
SpuSetVoiceAttr, CdRead, card files, pads). This document describes how
those services are provided on the PS2, on top of ps2sdk.

## Model: a deterministic PS1 on a real-time PS2

The game's logic counts **fields** (vertical blanks): timers, CD loading
times, sound sequencing and pads all step once per field. The platform keeps
that logical clock exactly as the original hardware would advance it
(`VSync(n)` advances the field counter; each field polls the pads, steps the
CD and the sound), so the game behaves identically to the PS1 and to the
host test build. Real time only paces it: a field is presented on a real
PS2 vertical blank, and the game runs ahead by at most one field.

This is the same model as upstream AC3-decomp's machine layer, so every
platform piece is first ported to C and verified on the host against the
upstream reference (identical RAM/VRAM hashes and audio), then given its PS2
backend.

```
 game/ (C) ──> PsyQ-level services (game/platform/psx/)
                 events, VSync & fields, root counters, callbacks
                 pads (PS1 protocol)   ──> ps2: libpad / padman
                 CD (libcd, streams)   ──> ps2: fileXio (USB/host) or cdvdman
                 memory cards (libcard)──> ps2: MEMCARD1/2.MCR in the game folder
                 GPU (libgpu)          ──> ps2: GS (runtime GPU→GS backend, later native)
                 SPU (libspu)          ──> ps2: SPU2 voices via libsd / sdrdrv (libsdr)
                 MDEC (libpress)       ──> ps2: EE (later IPU)
                 GTE                   ──> game/platform/gte.c (done, exact)
```

## IOP modules

Loaded after an IOP reset (`SifIopReset` + `sbv_patch_enable_lmb`,
`sbv_patch_disable_prefix_check`), embedded in the ELF and loaded with
`SifExecModuleBuffer` in this order:

| Module | ps2sdk | For |
| --- | --- | --- |
| `iomanX`, `fileXio` | `libfileXio` | file access (game data, settings) |
| `usbd`, `bdm`, `bdmfs_fatfs`, `usbmass_bd` | (block devices) | USB storage: `mass:/AC3EXT/` |
| `sio2man`, `padman` | `libpad` | controllers: DualShock 2 → PS1 DualShock reports |
| `mcman`, `mcserv` | `libmc` | optional: PS1 card images on the PS2 memory card (default: MEMCARD1/2.MCR in the game folder) |
| `libsd`, `sdrdrv` | `libsdr` | SPU2: voices, sample RAM transfers, reverb, PCM input for streamed music |
| `cdvdman`/`cdvdfsv` (rom) | `libcdvd` | optional: game data from a burned disc |

`audsrv` is no longer needed once sound runs on SPU2 voices; it stays as the
fallback while the SPU2 path is brought up.

## Pieces and order

1. **Core services** — events, VSync/fields, root counters, callbacks,
   critical sections, display/draw environments, pad protocol. Port of
   upstream machine.cpp. Host-verified.
2. **CD** — libcd commands, file search, sector reads, XA/streams, loading
   timing (fields). Port of upstream cd.cpp over a sector source: host files /
   PS2 fileXio on the merged disc (tools/prepare_gamefiles.py). Host-verified.
3. **Memory card** — libcard/BIOS card files on a 128 KB PS1 card image.
   Port of upstream card.cpp; PS2 storage through libmc. Host-verified.
4. **MDEC** — port of upstream mdec.cpp. Host-verified.
5. **GPU** — on the PS2 the existing GPU→GS backend (runtime/src/gpu.c,
   gs_backend.c) draws the game's ordering tables; native rendering replaces
   it later (docs/NATIVE.md).
6. **SPU** — the libspu-level voice and transfer state ported from upstream
   spu.cpp; on the PS2 voices, envelopes, pitch and reverb go to SPU2 core 0
   through libsdr (PS1 ADPCM is SPU2's format), XA music is decoded on the EE
   and fed to the SPU2 PCM input with block transfers.
7. **PS2 main** — IOP setup, storage, platform init, then the game's frame
   loop paced by real vertical blanks.

## Status

| Piece | C (game/platform/) | Host check vs. reference (20,000 fields) | PS2 backend (game/platform/ps2/) |
| --- | --- | --- | --- |
| GTE | gte.c | identical | same file |
| Core services | machine.c | identical | real-vblank pacing in the PS2 main (next) |
| MDEC | mdec.c | identical (opening movie) | same file; IPU later |
| Memory cards | card.c | identical | card_store.c: MEMCARD1/2.MCR in the game folder, written once the game stops saving |
| CD | cd.c | identical, audio bit-identical | disc.c: DISC1.BIN (merged image) via the runtime's storage |
| Pads | machine.c | identical | pad.c: libpad, DualShock 2 → PS1 DualShock |
| GPU | (libgpu calls) | upstream model on the host | gpu.c: GP0/GP1 commands into the runtime GPU → GS |
| SPU | — | upstream model | next: libspu state in C, SPU2 voices |
