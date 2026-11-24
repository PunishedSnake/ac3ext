/* MDEC IDCT with R5900 MMI (EE builds). C reference: idct16_ref() in mdec.c.
 *
 *   void idct16_mmi(const int16_t *inT, int16_t *out, const int16_t *ST, int16_t *tmp)
 *
 * inT : 8x8 coefficients, transposed (inT[y*8 + z] = coef[row z][col y])
 * ST  : the scale table / 8, transposed (ST[x*8 + z] = S[z*8 + x] / 8)
 * tmp : scratch; out: the block, row-major. All 16-byte aligned, int16.
 *
 * One pass computes out[y][x] = round(sum_z in[z][y] * S[z][x]) with
 * round(s) = trunc((s + 0xFFF) / 0x2000) (psx-spx). PHMADH multiplies eight
 * halfword pairs and adds them pairwise into four words; four of those are
 * transposed and added into four complete dot products (13 instructions).
 * Pass 1 writes its result transposed, which is the next pass's input layout.
 */
    .set noreorder
    .set noat
    .text
    .align 3
    .globl idct16_mmi
    .ent idct16_mmi

/* sum4 S, R0..R3, T0..T3: S.w[i] = sum of the four words of Ri */
.macro SUM4 s, r0, r1, r2, r3, t0, t1, t2, t3
    pextlw  \t0, \r1, \r0
    pextuw  \t1, \r1, \r0
    paddw   \t0, \t0, \t1
    pextlw  \t2, \r3, \r2
    pextuw  \t3, \r3, \r2
    paddw   \t2, \t2, \t3
    pcpyld  \t1, \t2, \t0
    pcpyud  \t3, \t0, \t2
    paddw   \s, \t1, \t3
.endm

/* round and pack four words to four halfwords, store 8 bytes at off(base) */
.macro ROUNDSTORE s, m, p, off, base
    paddw   \s, \s, $24                 /* + 0xFFF */
    psraw   \m, \s, 31
    pand    \m, \m, $25                 /* negative: + 0x1FFF (truncate toward zero) */
    paddw   \s, \s, \m
    psraw   \s, \s, 13
    ppach   \p, $zero, \s
    sd      \p, \off(\base)
.endm

/* pass 1, column x, rows g..g+3: four rows of inT against ST row x */
.macro P1 x, g
    lq      $8, (\g * 16)($4)
    lq      $9, ((\g + 1) * 16)($4)
    lq      $10, ((\g + 2) * 16)($4)
    lq      $11, ((\g + 3) * 16)($4)
    lq      $2, (\x * 16)($6)
    phmadh  $12, $8, $2
    phmadh  $13, $9, $2
    phmadh  $14, $10, $2
    phmadh  $15, $11, $2
    SUM4    $8, $12, $13, $14, $15, $8, $9, $10, $11
    ROUNDSTORE $8, $9, $3, (\x * 16 + \g * 2), $7
.endm

idct16_mmi:
    /* constants: $24 = 0xFFF x4, $25 = 0x1FFF x4 (registers by number: ABI-neutral, all caller-saved) */
    li      $24, 0xFFF
    pextlw  $24, $24, $24
    pcpyld  $24, $24, $24
    li      $25, 0x1FFF
    pextlw  $25, $25, $25
    pcpyld  $25, $25, $25

    /* pass 1: inT ($4) -> tmp ($7), stored transposed */
    P1 0, 0
    P1 0, 4
    P1 1, 0
    P1 1, 4
    P1 2, 0
    P1 2, 4
    P1 3, 0
    P1 3, 4
    P1 4, 0
    P1 4, 4
    P1 5, 0
    P1 5, 4
    P1 6, 0
    P1 6, 4
    P1 7, 0
    P1 7, 4

    /* pass 2: tmp ($7) rows y against ST rows x..x+3 -> out ($5), row-major */
.macro P2 y, xg
    lq      $2, (\y * 16)($7)
    lq      $8, (\xg * 16)($6)
    lq      $9, ((\xg + 1) * 16)($6)
    lq      $10, ((\xg + 2) * 16)($6)
    lq      $11, ((\xg + 3) * 16)($6)
    phmadh  $12, $2, $8
    phmadh  $13, $2, $9
    phmadh  $14, $2, $10
    phmadh  $15, $2, $11
    SUM4    $8, $12, $13, $14, $15, $8, $9, $10, $11
    ROUNDSTORE $8, $9, $3, (\y * 16 + \xg * 2), $5
.endm
    P2 0, 0
    P2 0, 4
    P2 1, 0
    P2 1, 4
    P2 2, 0
    P2 2, 4
    P2 3, 0
    P2 3, 4
    P2 4, 0
    P2 4, 4
    P2 5, 0
    P2 5, 4
    P2 6, 0
    P2 6, 4
    P2 7, 0
    P2 7, 4

    jr      $ra
    nop
    .end idct16_mmi
