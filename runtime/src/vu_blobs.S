/* VU microprograms (runtime/src/vu/*.vsm), assembled with dvp-as and kept
 * as data: the GS backend uploads them to VU1 with a VIF MPG. */
	.section .rodata
	.align 4
	.globl vu1_tris_code
vu1_tris_code:
	.incbin VU1_TRIS_BIN
	.globl vu1_tris_code_end
vu1_tris_code_end:
	.align 4
	.globl vu1_terrain_code
vu1_terrain_code:
	.incbin VU1_TERRAIN_BIN
	.globl vu1_terrain_code_end
vu1_terrain_code_end:
	.align 4
	.globl vu1_far_code
vu1_far_code:
	.incbin VU1_FAR_BIN
	.globl vu1_far_code_end
vu1_far_code_end:
	.align 4
	.globl vu1_mesh_code
vu1_mesh_code:
	.incbin VU1_MESH_BIN
	.globl vu1_mesh_code_end
vu1_mesh_code_end:
	.align 4
	.globl vu1_land_code
vu1_land_code:
	.incbin VU1_LAND_BIN
	.globl vu1_land_code_end
vu1_land_code_end:
	.align 4
	.globl vu1_clip_code
vu1_clip_code:
	.incbin VU1_CLIP_BIN
	.globl vu1_clip_code_end
vu1_clip_code_end:
