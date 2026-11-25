# JP Rev 1 linked host boot test

The Linux host build from commit 800787bf93cbbc350f0fe50294e749feb00912f1 reached a playable-scene flight HUD from resident entry 8002572C. The run used the original Japanese ACE3.BIN, the two-disc merged DISC1.BIN (565152 sectors), and all seven generated C units verified byte-for-byte against the committed resident/overlay source archive. The port starts directly at the resident executable.

The runtime used GCC -O1 with AC3_TRACE and PSX_NO_DEBUG_TOOLS. The generated units were GCC-preprocessed and compiled with TinyCC; standalone labels received an empty statement so TinyCC could parse declarations after them. GCC linked the objects with -no-pie -lm. No game behavior stubs were added for this run.

With a fresh game folder, the host formatted a virtual card. The scripted run used AC3_NO_PACING=1, AC3_SCREEN_DUMP=150, AC3_PAD_TAP=320,75,2008,5 and AC3_MAX_DISPATCH=5000000. Frame numbers are host VBlank counts. These PPM hashes identify the observed captures; timing can change them on another run.

| Frame | Observed framebuffer | PPM SHA-256 |
| ---: | --- | --- |
| 600 | Nemo difficulty selection, EASY / NORMAL / HARD | 2e392d7b439ab25cd756176ff632103f4081be0e3a1f49aff94898abce748f6b |
| 3300 | Aircraft selection | 2508b5843b3ba11ee533ea8b85facef48269d0ff1ced51e6d2f59d3cbf9ca684 |
| 3900 | Flight HUD, terrain and mission timer | c8cd24617cb192eae2ba526a7aa6005ce1cdbdb5929d2296364dcdd38faac6b5 |

The runtime reached the configured stop at PC 8007E85C. A separate run without scripted input reached its five-million-dispatch stop at 800572C8. Host logs identified unmodelled accesses at 1F801020, 1F801018 and 1F801014. The run establishes progress into a mission using the generated C and host runtime. Mission completion, retail-frame parity, PS2 output and booting the LWT build remain open.
