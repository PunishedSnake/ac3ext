/* memcpy, memset and memcmp for the EE.
 *
 * The C library's go a 32-bit word at a time, and byte by byte as soon as
 * one address is not a multiple of four. These take 16 bytes at a time where
 * both addresses allow it and 8 everywhere else (the unaligned halves of a
 * doubleword: ldl/ldr, sdl/sdr). The last bytes of a longer block are done
 * as its last 8, over some already done.
 *
 * A loop of six instructions or fewer has a nop behind its branch: the
 * R5900 can leave a shorter one early otherwise. */
    .set noreorder
    .set nomacro
    .set noat

/* void *memcpy(void *to $4, const void *from $5, size_t n $6) */
    .section .text.memcpy, "ax"
    .align 3
    .globl memcpy
    .type memcpy, @function
    .ent memcpy
memcpy:
    or      $8, $4, $5
    sltiu   $9, $6, 8
    bnez    $9, 6f                  /* fewer than 8: bytes */
    move    $2, $4
    addu    $10, $5, $6             /* the ends */
    addu    $11, $4, $6
    andi    $8, $8, 15
    bnez    $8, 3f
    srl     $7, $6, 6
/* both on 16 bytes */
    beqz    $7, 2f
    andi    $6, $6, 63
1:  lq      $8, 0($5)
    lq      $9, 16($5)
    lq      $12, 32($5)
    lq      $13, 48($5)
    addiu   $7, $7, -1
    addiu   $5, $5, 64
    sq      $8, 0($4)
    sq      $9, 16($4)
    sq      $12, 32($4)
    sq      $13, 48($4)
    bnez    $7, 1b
    addiu   $4, $4, 64
2:  sltiu   $9, $6, 16
    bnez    $9, 5f
    addiu   $6, $6, -16
    lq      $8, 0($5)
    addiu   $5, $5, 16
    sq      $8, 0($4)
    b       2b
    addiu   $4, $4, 16
/* any addresses, 8 bytes or more */
3:  sltiu   $9, $6, 32
    bnez    $9, 4f
    nop
31: ldr     $8, 0($5)
    ldl     $8, 7($5)
    ldr     $9, 8($5)
    ldl     $9, 15($5)
    ldr     $12, 16($5)
    ldl     $12, 23($5)
    ldr     $13, 24($5)
    ldl     $13, 31($5)
    addiu   $6, $6, -32
    addiu   $5, $5, 32
    sdr     $8, 0($4)
    sdl     $8, 7($4)
    sdr     $9, 8($4)
    sdl     $9, 15($4)
    sdr     $12, 16($4)
    sdl     $12, 23($4)
    sdr     $13, 24($4)
    sdl     $13, 31($4)
    sltiu   $9, $6, 32
    beqz    $9, 31b
    addiu   $4, $4, 32
4:  sltiu   $9, $6, 8
    bnez    $9, 5f
    addiu   $6, $6, -8
    ldr     $8, 0($5)
    ldl     $8, 7($5)
    addiu   $5, $5, 8
    sdr     $8, 0($4)
    sdl     $8, 7($4)
    b       4b
    addiu   $4, $4, 8
/* what is left (fewer than 16): the block's last 8 bytes, the 8 before too
 * when the quadwords stopped 8 or more short */
5:  beq     $5, $10, 7f
    subu    $7, $10, $5
    sltiu   $9, $7, 9
    bnez    $9, 51f
    nop
    ldr     $8, 0($5)
    ldl     $8, 7($5)
    sdr     $8, 0($4)
    sdl     $8, 7($4)
51: ldr     $8, -8($10)
    ldl     $8, -1($10)
    sdr     $8, -8($11)
    sdl     $8, -1($11)
    jr      $31
    nop
6:  beqz    $6, 7f
    addu    $10, $5, $6
61: lbu     $8, 0($5)
    addiu   $5, $5, 1
    sb      $8, 0($4)
    addiu   $4, $4, 1
    bne     $5, $10, 61b
    nop
7:  jr      $31
    nop
    .end memcpy
    .size memcpy, . - memcpy

/* void *memset(void *to $4, int value $5, size_t n $6) */
    .section .text.memset, "ax"
    .align 3
    .globl memset
    .type memset, @function
    .ent memset
memset:
    andi    $5, $5, 255
    dsll    $8, $5, 8
    or      $5, $5, $8
    dsll    $8, $5, 16
    or      $5, $5, $8
    dsll32  $8, $5, 0
    or      $5, $5, $8              /* the byte eight times */
    sltiu   $9, $6, 8
    bnez    $9, 6f
    move    $2, $4
    addu    $11, $4, $6             /* the end */
    sdr     $5, 0($4)               /* the first 8, then on from the next multiple of 16 */
    sdl     $5, 7($4)
    sltiu   $9, $6, 32
    bnez    $9, 4f
    nop
    pcpyld  $5, $5, $5
    sdr     $5, 8($4)
    sdl     $5, 15($4)
    addiu   $4, $4, 16
    li      $8, -16
    and     $4, $4, $8
    subu    $6, $11, $4
    srl     $7, $6, 6
    beqz    $7, 2f
    andi    $6, $6, 63
1:  sq      $5, 0($4)
    sq      $5, 16($4)
    sq      $5, 32($4)
    addiu   $7, $7, -1
    sq      $5, 48($4)
    bnez    $7, 1b
    addiu   $4, $4, 64
2:  sltiu   $9, $6, 16
    bnez    $9, 3f
    addiu   $6, $6, -16
    sq      $5, 0($4)
    b       2b
    addiu   $4, $4, 16
3:  sdr     $5, -16($11)
    sdl     $5, -9($11)
    b       5f
    nop
4:  sltiu   $9, $6, 17              /* 8 to 31 */
    bnez    $9, 5f
    nop
    sdr     $5, 8($4)
    sdl     $5, 15($4)
    sdr     $5, -16($11)
    sdl     $5, -9($11)
5:  sdr     $5, -8($11)
    sdl     $5, -1($11)
    jr      $31
    nop
6:  beqz    $6, 7f
    addu    $10, $4, $6
61: sb      $5, 0($4)
    addiu   $4, $4, 1
    nop
    nop
    bne     $4, $10, 61b
    nop
7:  jr      $31
    nop
    .end memset
    .size memset, . - memset

/* int memcmp(const void *a $4, const void *b $5, size_t n $6) */
    .section .text.memcmp, "ax"
    .align 3
    .globl memcmp
    .type memcmp, @function
    .ent memcmp
memcmp:
1:  sltiu   $9, $6, 8               /* 8 at a time while they are the same */
    bnez    $9, 2f
    nop
    ldr     $8, 0($4)
    ldl     $8, 7($4)
    ldr     $9, 0($5)
    ldl     $9, 7($5)
    bne     $8, $9, 2f
    nop
    addiu   $4, $4, 8
    addiu   $5, $5, 8
    b       1b
    addiu   $6, $6, -8
2:  beqz    $6, 4f
    addu    $10, $4, $6
3:  lbu     $8, 0($4)
    lbu     $9, 0($5)
    addiu   $4, $4, 1
    bne     $8, $9, 5f
    addiu   $5, $5, 1
    bne     $4, $10, 3b
    nop
4:  jr      $31
    move    $2, $0
5:  jr      $31
    subu    $2, $8, $9
    .end memcmp
    .size memcmp, . - memcmp
