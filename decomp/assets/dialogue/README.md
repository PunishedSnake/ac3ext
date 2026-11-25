# Ace Combat 3: Electrosphere NTSC-J radio and caption cues

Here **resident** means ACE3.BIN, the main executable that remains in RAM when the game loads an overlay. [Named radio C listings](radio.c) preserve the original addresses and inferred types. For example, radio_step_timed_sequence at 80056778 exposes the separate sound, panel and display events.

| Lookup | Japanese Rev 1 | LWT English v1.1 |
| --- | --- | --- |
| Mission name and cue to XA stream, channel and absolute disc sector | [streams](jp/streams.tsv) | [streams](lwt/streams.tsv) |
| Stream-relative sectors where packed caption controls change | [display](jp/display.tsv) | [display](lwt/display.tsv) |
| Mission bundle, alternative and cue to timed sound, image and panel events | [scripts](jp/scripts.tsv) | [scripts](lwt/scripts.tsv) |

**Invocation.** Mission script opcode 29h at dispatcher 80054EBC reads a cue byte and a signed 16-bit delay. 80056234 places them in the first available one of four slots. 8005628C waits for the delay and for the previous cue to finish. A type-zero descriptor calls 800565E8, selecting a stream from the mission table at 800B29F4. Other descriptors select a timed list of four-byte records, with a signed tick, action byte and value byte. Alternatives in a three-member mission script can be chosen at initialization (80038B2C). The tick is an interpreter update count.

**Two sources of timing.** In a timed list, action 0 plays a sound through 8002DB4C; actions 1 and 2 set display IDs; action 4 calls 80041920. Zero closes the panel. A changed nonzero ID selects atlas cell ID minus one and starts the panel state at the supplied position. 80041ADC emits the textured panel geometry. 8002CE70 emits textured caption rectangles for nonzero display IDs. In a streamed cue, 8002C980 reads channel metadata and 8002D3F4 unpacks three seven-bit display IDs, a six-bit panel ID and three control bits. The display update also checks layout and enable state. A changed control word alone does not establish visible pixels.

**Example.** AWAKENING is internal mission index 1, mapped by 800B0B08 to BPB entry 6. Cue 0 resolves to stream 173 on disc 1. Cue 1 starts bank sound 120 at tick 0 (BPB 6, member 16, byte 128208), sets display ID 26 and panel 12 at tick 6, and sets the second display ID to 27 at tick 92. These are separate events; a new line need not start on the same tick as the audio. The sample address comes from the fifth word of its 20-byte bank record minus the SPU bank base plus the on-disc bank payload offset.

**Stream geometry.** FUN_8002995C selects the SPH table using bit 11 of the asset tag. FUN_8002A79C derives channel from bits 19–23 and physical length from the low 19 bits shifted by bits 24–26 of the index word. The physical sector span in streams.tsv supersedes the unscaled length field in the earlier asset inventory for these streams. Channel-zero metadata sectors contain a presence mask and 16-byte channel records. display.tsv records non-sentinel packed-word changes in sector order. Relative sectors measure media position, not wall-clock subtitle onset.

**Scope.** These tables enumerate the mission stream descriptor table and decoded radio sections in BPB entries 5–65, including alternatives. The four-section blocks without a fifth radio section produce no script rows. They do not prove every cue fires in a particular playthrough or provide spoken transcripts. M06 GHOSTS OF THE PAST has stream descriptors 185–189. BETRAYAL is internal index 30 and has 227–230 and 232. The exact missing exchanges within M06 and Betrayal still need audio or scene verification.

**52X, Simon’s Message, is the final cutscene, an unsubtitled FMV** (scene identification supplied by Hifu). Track it through movie playback. The resident movie initializer at 0x80056B30 resets MDEC and installs the decode callback at 0x80057170. These are shared movie routines. A playback trace or matching decoded footage is needed to bind this ending to its exact stream, audio channel and subtitle timings.

Regenerate with python tools/catalogue_dialogue.py OUTDIR DISC1 DISC2 and python tools/catalogue_radio_scripts.py DISC1 OUTDIR/scripts.tsv for each variant. Inputs are the original or patched raw BINs. The files contain indices and locations only.

The three packed display IDs have independent evidence as face/portrait controls; 80041920 is the stronger subtitle-line selector. See the [cross-project comparison](../../analysis/sal063-comparison.md).
