# AC3ext goals

The living, editable version of this list is the project's "AC3ext — Project Goals" doc; this file is
the version-controlled copy. Tick items here as they land.

Test targets: **PCSX2 and real hardware** (Japanese console). The original game runs at **30 FPS**: the baseline is a locked 30, and 60 FPS is a stretch goal.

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

- [ ] Memory: PS1 2 MB RAM as an EE array, inline fast path for loads and stores
- [ ] CPU glue: dispatcher, syscalls, interrupts, VSync, timers
- [ ] GTE on VU0 (macro mode)
- [ ] GPU → GS: PS1 draw commands as GS primitives over GIF/VIF1 DMA
- [ ] VRAM and textures: mirror PS1 VRAM; PSMT4/PSMT8 uploads; keep the GS texture cache in sync
- [ ] Audio: SPU → SPU2 on the IOP, streamed XA
- [ ] CD layer: ACE.BPB / ACE.SPB from DVD, HDD or USB
- [ ] FMV: decoder for Namco's 320×176 container
- [ ] Pad and memory card

## Tier 1: runtime-provided improvements

- [ ] Perspective-correct textures (GS STQ)
- [ ] No vertex wobble (sub-pixel GTE output)
- [ ] 640×448 at 480i/480p (≈2.9 MB of the GS's 4 MB for buffers)
- [ ] 240p authentic mode
- [ ] Options: dithering, 32-bit colour, bilinear filtering
- [ ] Depth-correct sorting via GS Z-buffer (stretch, toggle)

## Tier 2: game-side hooks

- [ ] Locked 30 FPS
- [ ] Widescreen 16:9 (projection scale, culling margins, centred 4:3 HUD, anamorphic output)
- [ ] DualShock 2 pressure-sensitive throttle and brake
- [ ] Controls: remapping, deadzone fix, rumble tuning
- [ ] Load times: active mission data held in RAM
- [ ] Draw distance and fog
- [ ] 60 FPS (stretch)

## Tier 3: content and packaging

- [ ] One merged disc (rewrite `ACE.SPH`)
- [ ] Language select at boot: JP, LWT English, NEMO English
- [x] LWT Italian (v4.00: Delta Patcher descriptions read for the language; tested in flight)
- [ ] LWT Spanish (if patch files are supplied)
- [ ] FMV transcode to MPEG-2 for the IPU
- [ ] OST mode from the user's own Direct Audio CD (optional)
- [ ] AppenDisc extras (if a dump is supplied)
- [ ] Unused content research

## Tier 4: platform and quality of life

- [ ] HDD and USB install/boot (FHDB Bootstrap Manager, PS2 DriveForge)
- [ ] Builder tool: user dumps + patch files → merged image
- [ ] Skippable FMVs, mission select, pause-menu language switch
- [ ] Smaller dispatcher: one variant per function instead of ~39k guarded variants

## Open questions

- Licence for our own code (psxrecomp is PolyForm Noncommercial; the JP scaffold is GPL-3)
- Does the game check the disc number beyond the `ACE.SPH` bits?
- Confirm overlay module roles at runtime
- Is the 30 FPS steady on PS1, or does it drop in heavy scenes?
- Does the loader EXE set up anything ACE3.BIN relies on?
