# Asset usage catalogue

Look up a disc file, data-pack entry or stream in [Japanese Rev 1](jp.tsv) or [LWT v1.1](lwt.tsv). Then search its ID in [uses.tsv](uses.tsv) in either direction. For example, bpb/4 leads to the resident module declaration and the name table used by the purge-message builder. Overlay addresses include the overlay identity because the game reuses RAM.

Each inventory row identifies one physical occurrence. ISO offsets are disc LBAs and lengths are ISO directory sizes. BPB offsets and lengths count bytes within ACE.BPB. Stream offsets count sectors from ACE.SPB. Its SHA-256 covers full 2352-byte sectors, including sector headers, so relocated streams can have different raw hashes even when their content plays identically. BPB hashes cover stored bytes including compression and padding. ISO rows give locations only. The last numeric metadata field is the BPB flags byte or the SPH type/field pair. Absent streams have no occurrence row on that disc.

To record a discovery, append a row to uses.tsv with variant, source, directional relationship, target, evidence and status. Use a source listing and instruction or table address for static evidence. For a runtime observation include the scene, trigger, asset ID and a reproducible trace or test. Keep candidate links explicitly marked as candidates. Shared membership in a pack is evidence of containment only.

## Subtitle investigations

| LWT sequence | Known use | Stream and script binding |
| --- | --- | --- |
| M06 Ghost of the Past | Dialogue lacks in-game subtitles | Unresolved |
| M29 Betrayal | Dialogue lacks in-game subtitles | Unresolved |
| 52X Simon’s Message | Final cutscene, an unsubtitled full-motion video | Exact movie stream and audio channel unresolved |

LWT supplies the translations and reference footage on its [release page](https://loadwordteam.com/projects/ace-combat-3-electrosphere-a-complete-fan-translation/). To bind a scene, capture the requested stream index or playback LBA and confirm it against the correct disc and variant. Stream extents can overlap; retain channel and playback-event evidence before assigning dialogue to a specific index.

## Coverage and regeneration

The inventory covers ISO directory files, all top-level BPH entries, and every SPH entry flagged present on each disc. Inner BPB members, textures, models and individual dialogue cues can be added as subassets when identified. Most assets still lack a confirmed consumer. The relationship table is curated separately so regeneration preserves contributor notes.

```sh
python tools/catalogue_assets.py jp decomp/assets/jp.tsv disc1.bin disc2.bin
python tools/catalogue_assets.py lwt decomp/assets/lwt.tsv english1.bin english2.bin
```

See the [radio and dialogue catalogue](dialogue/README.md) for mission cues, packed caption controls and sample locations.
