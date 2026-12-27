# AC3ext goals

The living, editable version of this list is the project's "AC3ext — Project Goals" doc; this file is
the version-controlled copy. Tick items here as they land.

(26 December 2026: 1.0 is near. What is not ticked is open, or was answered in another way; how it works is
in [ENGINE.md](ENGINE.md).)

Test targets: **PCSX2 and real hardware** (Japanese console). Gameplay runs at **30 Hz**. The baseline target is a locked 30 FPS. The optional 60 FPS setting adds intermediate pictures when time permits. Hardware timing remains to be verified.

## Milestones

| Milestone | Scope | Exit gate |
|---|---|---|
| **M1 Boots** | Tier 0 core: memory, CD, VSync, pad, GS | Reaches the title screen; loader + ACE3.BIN run natively; GS draws frames |
| M2 Correct | Textures, palettes, GTE on VU0, audio | A full mission plays at native 240p, matching the PS1 |
| M3 Enhanced | Tier 1 runtime improvements | 640×448 at 480p, locked 30 FPS, perspective-correct, no wobble |
| M4 Packaged | Merged disc, language select, builder | One image boots with a language menu; built from user dumps; HDD/USB install |
| M5 Game hooks | Tier 2 | 16:9 with no edge pop-in; pressure-sensitive throttle and brake |
| M6 Stretch | Z sorting, 60 FPS, FMV, AppenDisc | Each item behind a toggle; original behaviour stays the default |

## Tier 0: PS2 runtime foundation

- [x] Memory: PS1 2 MB RAM as an EE array, inline fast path for loads and stores
- [x] CPU glue: dispatcher, syscalls, interrupts, VSync, timers
- [x] GTE on VU0 (macro mode)
- [x] GPU → GS via typed drawing records, draw tables and GIF/VIF1 DMA. See [the rendering contract](RENDER_CONTRACT.md).
- [x] VRAM and textures use [GS-backed image storage](VRAM_FREE.md) and a synchronized texture cache. A full EE mirror is no longer required.
- [x] Audio: SPU → SPU2 on the IOP, streamed XA
- [x] CD layer: ACE.BPB / ACE.SPB from DVD, HDD or USB
- [x] FMV: decoder for Namco's 320×176 container
- [x] Pad and memory card

## Tier 1: runtime-provided improvements

- [x] Perspective-correct textures (GS STQ)
- [x] No vertex wobble (sub-pixel GTE output)
- [x] 640×448 at 480i/480p (≈2.9 MB of the GS's 4 MB for buffers)
- [x] 240p authentic mode
- [x] Options: dithering, 32-bit colour, bilinear filtering
- [x] Depth-correct sorting via GS Z-buffer (stretch, toggle)

## Tier 2: game-side hooks

- [ ] Locked 30 FPS
- [x] Widescreen 16:9 (projection scale, culling margins, centred 4:3 HUD, anamorphic output)
- [x] DualShock 2 pressure-sensitive throttle and brake
- [ ] Controls: remapping, deadzone fix, rumble tuning
- [x] Load times: active mission data held in RAM
- [x] Draw distance and fog
- [x] 60 FPS interpolation option in flight (stretch target)

## Tier 3: content and packaging

- [x] One merged disc (rewrite `ACE.SPH`)
- [x] Language select at boot: JP, LWT English, NEMO English
- [x] LWT Italian (v4.00: Delta Patcher descriptions read for the language; tested in flight)
- [ ] LWT Spanish (if patch files are supplied)
- [x] FMV on the IPU (rewritten as MPEG-2 while playing)
- [x] OST mode from the user's own Direct Audio CD (optional)
- [x] AppenDisc extras (if a dump is supplied)
- [x] Unused content research

## Tier 4: platform and quality of life

- [ ] HDD and USB install/boot (FHDB Bootstrap Manager, PS2 DriveForge)
- [x] Builder tool: user dumps + patch files → merged image
- [ ] Skippable FMVs, mission select, pause-menu language switch
- [x] Smaller dispatcher: gone with the recompilation

## Open questions

- Licence for our own code (psxrecomp is PolyForm Noncommercial; the JP scaffold is GPL-3)
- Does the game check the disc number beyond the `ACE.SPH` bits?
- Confirm overlay module roles at runtime
- Is the 30 FPS steady on PS1, or does it drop in heavy scenes?
- Does the loader EXE set up anything ACE3.BIN relies on?
