# Ace Combat 3: Electrosphere NTSC-J decompilation

Use the image name **and** guest address to identify an entry. Overlays can use the same address for different code. The catalogue covers 3,949 indexed Japanese entries; some are interior labels that share a stack frame. There is one additional indexed LWT implementation.

| To work on | Start here |
| --- | --- |
| Find the listing for an address | [Per-image function tables](analysis/README.md) give the file and line. The [JP source index](jp-rev1/README.md) describes byte ranges, hashes, unassigned areas and the archived recompiler output. |
| Identify or rename a routine | [Function name map](analysis/function_names.tsv) records the basis for each alias and whether LWT changes its instruction bytes. At this checkpoint 3,095 entries have no proposed name. Update the [name generator](analysis/name_functions.py) and regenerate the table to preserve edits. |
| Compare Japanese, LWT and the supplied NEMO patches | [Translation report](lwt-en-v1.1/README.md) links the 17 changed words, image hashes and variant listings. The [debugger notes](lwt-en-v1.1/debugger.md) identify the state-byte watchpoint, control call site and headless selector probe. |
| Verify a reconstruction | [Validation report](validation/README.md) explains how to reproduce disc checks and C-versus-MIPS comparisons. Check the [stack-dependent entries](validation/scalar_results.tsv) before treating an address as a callable function. |
| Reproduce the JP flight milestone | Follow the [build instructions](../docs/BUILDING.md) and [host boot report](validation/host-boot.md). The port enters the resident executable directly. |

## Open investigations

* Identify the writer of 0x800BF65C during gameplay and correlate state 0x1E with an observed scene. The LWT override to selector 4 is confirmed at the instruction level.
* Recover enclosing functions and caller stack layouts for the 33 scalar entries that required a prepared stack. Record which saved registers an entry consumes before assigning a standalone signature.
* Repeat the linked host boot with an LWT-specific build. For retail parity, compare a controlled input sequence against the corresponding original or patched disc. Mission completion, audio, save/load, streaming and PS2 hardware behavior still need end-to-end checks.

The boot report retains frame numbers and hashes; the original screenshots and full transient run logs are outside this repository. The [PSX-SPX GPU reference](https://psx-spx.consoledev.net/graphicsprocessingunitgpu/) supports the packet interpretations in the [analysis notes](analysis/README.md).

For asset locations, dependencies and confirmed consumers, see the [asset usage catalogue](assets/README.md).

The `resident` source directory is ACE3.BIN, the main executable that stays loaded while overlays change. See the [named radio routines and dialogue-to-audio catalogue](assets/dialogue/README.md).
