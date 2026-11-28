/* VU microprograms (runtime/src/vu/*.vsm), assembled with dvp-as and kept
 * as data: the GS backend uploads them to VU1 with a VIF MPG. */
	.section .rodata
	.align 4
	.globl vu1_tris_code
vu1_tris_code:
	.incbin VU1_TRIS_BIN
	.globl vu1_tris_code_end
vu1_tris_code_end:
