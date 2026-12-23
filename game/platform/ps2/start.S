/* The program's first instructions: the small data from the file up into the
 * scratchpad (ac3.ld), then ps2sdk's start. The loader's arguments (a0-a3,
 * sp, gp) go through untouched. */
    .set noreorder
    .set nomacro
    .section .text.ac3_start, "ax"
    .globl ac3_start
    .ent ac3_start
ac3_start:
    lui   $8, %hi(_hot_image)
    addiu $8, $8, %lo(_hot_image)
    lui   $9, %hi(_hot_start)
    addiu $9, $9, %lo(_hot_start)
    lui   $10, %hi(_hot_end)
    addiu $10, $10, %lo(_hot_end)
1:  lq    $11, 0($8)
    addiu $8, $8, 16
    sq    $11, 0($9)
    addiu $9, $9, 16
    bne   $9, $10, 1b
    nop
    j     __start
    nop
    .end ac3_start
