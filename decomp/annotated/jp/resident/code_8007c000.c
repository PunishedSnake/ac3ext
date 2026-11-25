/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 8007c00c */
/* upstream candidate. loop / visible returns param_2 / invokes gte_dpcs, gte_intpl, gte_ldIR0, gte_ldRGB, gte_ldVXY0, gte_ldVXY1, gte_ldVXY2, gte_ldVZ0, gte_ldVZ1, gte_ldVZ2, gte_ldfcdir, gte_ldsv_, gte_rtps, gte_rtpt, gte_stFLAG, gte_stH, gte_stIR1, gte_stIR2, gte_stIR3, gte_stMAC3, gte_stRGB2, gte_stSXY2, gte_stsxy, gte_stsxy3c, trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint resident_trails_draw_weapons_8007c00c(undefined4 param_1,uint param_2)

{
  short sVar1;
  int iVar2;
  long lVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  uint *puVar8;
  uint *puVar9;
  int iVar10;
  int **ppiVar11;
  int *piVar12;
  uint *puVar13;
  undefined2 uVar14;
  int iVar15;
  uint *puVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  undefined4 *puVar21;
  int *piVar22;
  uint uVar23;
  uint uVar24;
  long *r0;
  uint uVar25;
  int iVar26;
  int iVar27;
  uint uVar28;
  int iVar29;
  uint uVar30;
  undefined4 uVar31;
  int **ppiVar32;
  uint uVar33;
  uint uVar34;
  uint *puVar35;
  int *piVar36;
  undefined4 uStack_58;
  int iStack_54;
  int iStack_50;
  int iStack_4c;
  int iStack_48;
  int iStack_44;
  
  puVar35 = &uStack_58;
  piVar36 = puGp0000053c + 1;
  iStack_54 = *puGp0000053c;
  if (*puGp0000053c != 0) {
    iVar6 = *(int *)(iGp000002e0 + 0x28);
    iStack_50 = ((int)((uint)*(ushort *)(iVar6 + 0x20) << 0x10) >> 0x11) + 0x38;
    iStack_4c = ((int)((uint)*(ushort *)(iVar6 + 0x22) << 0x10) >> 0x11) + 0x38;
    iVar27 = *(int *)(iVar6 + 4);
    iVar26 = *(int *)(iVar6 + 8);
    iVar6 = *(int *)(iVar6 + 0xc);
    iVar29 = gte_stH();
    iStack_48 = iVar29 * 0xc;
    iStack_44 = iVar29 << 4;
    gte_ldRGB(0);
    uStack_58 = 0;
    do {
      iVar29 = *(int *)(*(int *)((int)register0x00000070 + 0x2e0) + 0x268);
      gte_ldfcdir((uint)*(byte *)(iVar29 + 0x20) << 4,(uint)*(byte *)(iVar29 + 0x21) << 4,
                  (uint)*(byte *)(iVar29 + 0x22) << 4);
      uVar30 = *puVar35;
      ppiVar32 = (int **)&DAT_1f800000;
      if ((puVar35[1] & 1 << (uVar30 & 0x1f)) != 0) {
        uVar28 = 0;
        puVar35[6] = 0;
        puVar35[0xb] = 0;
        puVar35[7] = 0;
        uVar34 = piVar36[1];
        uVar30 = 0;
        if ((int)uVar34 < *piVar36) {
          puVar21 = (undefined4 *)&DAT_1f800004;
          do {
            uVar23 = uVar34 & 0x1f;
            piVar22 = piVar36 + uVar23 * 0x10 + 0x42;
            iVar10 = *piVar22 - iVar27 >> 10;
            iVar7 = piVar22[1] - iVar26 >> 10;
            iVar29 = iVar7;
            if (iVar7 < 0) {
              iVar29 = -iVar7;
            }
            iVar15 = piVar22[2] - iVar6 >> 10;
            iVar2 = iVar10;
            if (iVar10 < 0) {
              iVar2 = -iVar10;
            }
            iVar4 = iVar15;
            if (iVar15 < 0) {
              iVar4 = -iVar15;
            }
            iVar29 = iVar2 + iVar29 + iVar4 >> 2;
            if (iVar29 < 0xb001) {
              uVar19 = 2;
              if (iVar29 <= *(int *)((int)puVar35 + 0x10)) {
                uVar19 = (uint)(*(int *)((int)puVar35 + 0x10) >> 1 < iVar29);
              }
              gte_ldVXY0(iVar10 >> uVar19 & 0xffffU | (iVar7 >> uVar19) << 0x10);
              gte_ldVZ0(iVar15 >> uVar19);
              gte_rtps();
              *(short *)((int)puVar21 + 0x16) = (short)uVar19;
              *ppiVar32 = piVar22;
              uVar17 = 1 << (uVar28 & 0x1f);
              if (iVar29 < *(int *)((int)puVar35 + 0x14)) {
                *(uint *)((int)puVar35 + 0x2c) = *(uint *)((int)puVar35 + 0x2c) | uVar17;
              }
              if (uVar34 == *piVar36 - 1U) {
                *(uint *)((int)puVar35 + 0x1c) = uVar17;
              }
              iVar29 = piVar36[uVar23 + 0x22] << 5;
              if (piVar36[uVar23 + 2] << 4 < piVar36[uVar23 + 0x22]) {
                iVar29 = piVar36[uVar23 + 2] << 7;
              }
              iVar7 = gte_stIR3();
              gte_ldIR0(iVar29);
              uVar23 = gte_stFLAG();
              gte_dpcs();
              if ((uVar23 & 0x20000) != 0) {
                *(uint *)((int)puVar35 + 0x18) = *(uint *)((int)puVar35 + 0x18) | uVar17;
                uVar17 = 0;
              }
              iVar10 = gte_stSXY2();
              iVar29 = (int)(short)iVar10;
              uVar14 = (undefined2)(iVar7 >> (2 - uVar19 & 0x1f));
              if (iVar29 < 0) {
                iVar29 = -iVar29;
              }
              iVar10 = iVar10 >> 0x10;
              if (*(int *)((int)puVar35 + 8) < iVar29) {
LAB_8007c31c:
                uVar17 = 0;
              }
              else {
                if (iVar10 < 0) {
                  iVar10 = -iVar10;
                }
                if (*(int *)((int)puVar35 + 0xc) < iVar10) goto LAB_8007c31c;
              }
              uVar30 = uVar30 | uVar17;
              gte_stsxy((long *)(ppiVar32 + 2));
              *(undefined2 *)(puVar21 + 5) = uVar14;
              uVar31 = gte_stRGB2();
              uVar28 = uVar28 + 1;
              *puVar21 = uVar31;
              puVar21 = puVar21 + 7;
              ppiVar32 = ppiVar32 + 7;
            }
            uVar34 = uVar34 + 1;
          } while ((int)uVar34 < *piVar36);
        }
        ppiVar32 = (int **)&DAT_1f800000;
        uVar34 = *(uint *)((int)puVar35 + 0x2c);
        uVar19 = 0;
        uVar23 = uVar30 | ((int)uVar30 >> 1 | uVar30 << 1) & ~uVar30;
        *(uint *)((int)puVar35 + 0x2c) = uVar34 | ((int)uVar34 >> 1 | uVar34 << 1) & ~uVar30;
        if (0 < (int)uVar28) {
          r0 = (long *)&DAT_1f80000c;
          do {
            uVar30 = 1 << (uVar19 & 0x1f);
            *(int *)((int)puVar35 + 0x28) = (int)*(short *)(r0 + 3);
            if ((~uVar23 & uVar30) == 0) {
              if ((~*(uint *)((int)puVar35 + 0x2c) & uVar30) == 0) {
                piVar22 = *ppiVar32;
                uVar34 = (int)*(short *)((int)r0 + 0xe) + 10;
                if ((*(uint *)((int)puVar35 + 0x18) & uVar30) == 0) {
                  gte_ldVXY0(piVar22[4] - iVar27 >> (uVar34 & 0x1f) & 0xffffU |
                             (piVar22[5] - iVar26 >> (uVar34 & 0x1f)) << 0x10);
                  gte_ldVZ0(piVar22[6] - iVar6 >> (uVar34 & 0x1f));
                  gte_ldVXY1(piVar22[8] - iVar27 >> (uVar34 & 0x1f) & 0xffffU |
                             (piVar22[9] - iVar26 >> (uVar34 & 0x1f)) << 0x10);
                  gte_ldVZ1(piVar22[10] - iVar6 >> (uVar34 & 0x1f));
                  uVar30 = piVar22[0xc] - iVar27 >> (uVar34 & 0x1f);
                  iVar7 = piVar22[0xd] - iVar26 >> (uVar34 & 0x1f);
                  iVar29 = piVar22[0xe] - iVar6 >> (uVar34 & 0x1f);
                }
                else {
                  ppiVar11 = ppiVar32 + 7;
                  if ((int)(uVar28 - 1) <= (int)uVar19) {
                    ppiVar11 = ppiVar32 + -7;
                  }
                  iVar29 = gte_stH();
                  iVar7 = (*(int *)((int)puVar35 + 0x28) - (iVar29 >> 3)) * 0x1000;
                  iVar29 = *(int *)((int)puVar35 + 0x28) - (int)*(short *)(ppiVar11 + 6);
                  iVar10 = iVar7 / iVar29;
                  if (iVar29 == 0) {
                    trap(0x1c00);
                  }
                  if ((iVar29 == -1) && (iVar7 == -0x80000000)) {
                    trap(0x1800);
                  }
                  gte_ldIR0(iVar10);
                  piVar12 = *ppiVar11;
                  gte_ldsv_(*piVar22 - iVar27 >> (uVar34 & 0x1f),
                            piVar22[1] - iVar26 >> (uVar34 & 0x1f),
                            piVar22[2] - iVar6 >> (uVar34 & 0x1f));
                  gte_ldfcdir(*piVar12 - iVar27 >> (uVar34 & 0x1f),
                              piVar12[1] - iVar26 >> (uVar34 & 0x1f),
                              piVar12[2] - iVar6 >> (uVar34 & 0x1f));
                  gte_intpl();
                  uVar30 = gte_stIR1();
                  iVar29 = gte_stIR2();
                  uVar31 = gte_stIR3();
                  gte_ldVXY0(uVar30 & 0xffff | iVar29 << 0x10);
                  gte_ldVZ0(uVar31);
                  gte_rtps();
                  gte_stsxy((long *)(ppiVar32 + 2));
                  gte_ldIR0(iVar10);
                  gte_ldsv_(piVar22[4] - iVar27 >> (uVar34 & 0x1f),
                            piVar22[5] - iVar26 >> (uVar34 & 0x1f),
                            piVar22[6] - iVar6 >> (uVar34 & 0x1f));
                  gte_ldfcdir(piVar12[4] - iVar27 >> (uVar34 & 0x1f),
                              piVar12[5] - iVar26 >> (uVar34 & 0x1f),
                              piVar12[6] - iVar6 >> (uVar34 & 0x1f));
                  gte_intpl();
                  uVar30 = gte_stIR1();
                  iVar29 = gte_stIR2();
                  uVar31 = gte_stIR3();
                  gte_ldVXY0(uVar30 & 0xffff | iVar29 << 0x10);
                  gte_ldVZ0(uVar31);
                  gte_ldsv_(piVar22[8] - iVar27 >> (uVar34 & 0x1f),
                            piVar22[9] - iVar26 >> (uVar34 & 0x1f),
                            piVar22[10] - iVar6 >> (uVar34 & 0x1f));
                  gte_ldfcdir(piVar12[8] - iVar27 >> (uVar34 & 0x1f),
                              piVar12[9] - iVar26 >> (uVar34 & 0x1f),
                              piVar12[10] - iVar6 >> (uVar34 & 0x1f));
                  gte_intpl();
                  uVar30 = gte_stIR1();
                  iVar29 = gte_stIR2();
                  uVar31 = gte_stIR3();
                  gte_ldVXY1(uVar30 & 0xffff | iVar29 << 0x10);
                  gte_ldVZ1(uVar31);
                  gte_ldsv_(piVar22[0xc] - iVar27 >> (uVar34 & 0x1f),
                            piVar22[0xd] - iVar26 >> (uVar34 & 0x1f),
                            piVar22[0xe] - iVar6 >> (uVar34 & 0x1f));
                  gte_ldfcdir(piVar12[0xc] - iVar27 >> (uVar34 & 0x1f),
                              piVar12[0xd] - iVar26 >> (uVar34 & 0x1f),
                              piVar12[0xe] - iVar6 >> (uVar34 & 0x1f));
                  gte_intpl();
                  uVar30 = gte_stIR1();
                  iVar7 = gte_stIR2();
                  iVar29 = gte_stIR3();
                  r0[-2] = 0;
                }
                gte_ldVXY2(uVar30 & 0xffff | iVar7 << 0x10);
                gte_ldVZ2(iVar29);
                gte_rtpt();
                if (*(int *)((int)puVar35 + 0x28) < 0) {
                  *(undefined2 *)(r0 + 3) = 0;
                }
                if ((*(uint *)((int)puVar35 + 0x1c) & 1 << (uVar19 & 0x1f)) == 0) {
                  gte_stsxy3c(r0);
                }
                else {
                  lVar3 = r0[-1];
                  *r0 = lVar3;
                  r0[1] = lVar3;
                  r0[2] = lVar3;
                  gte_stMAC3();
                }
              }
              else if (*(int *)((int)puVar35 + 0x28) < 0) {
                *(undefined2 *)(r0 + 3) = 0;
              }
            }
            uVar19 = uVar19 + 1;
            r0 = r0 + 7;
            ppiVar32 = ppiVar32 + 7;
          } while ((int)uVar19 < (int)uVar28);
        }
        iVar29 = 1;
        puVar35[10] = _DAT_1f800014;
        if (1 < (int)uVar28) {
          puVar35[8] = ~uVar23;
          puVar16 = (uint *)&DAT_1f800020;
          puVar8 = (uint *)(param_2 - 0x24);
          uVar30 = _DAT_1f800008;
          uVar34 = _DAT_1f800004;
          uVar23 = _DAT_1f80000c;
          uVar19 = _DAT_1f800010;
          uVar17 = param_2;
          sVar1 = _DAT_1f800018;
          do {
            iVar7 = (int)sVar1;
            uVar5 = 3 << (iVar29 - 1U & 0x1f);
            uVar18 = puVar16[1];
            uVar24 = puVar16[2];
            uVar25 = puVar16[3];
            uVar33 = puVar16[4];
            sVar1 = *(short *)(puVar16 + 5);
            uVar20 = *puVar16;
            puVar9 = puVar8;
            param_2 = uVar17;
            if (((puVar35[8] & uVar5) == 0) && (iVar7 < 0x5800)) {
              puVar13 = (uint *)(puVar35[0x16] + (iVar7 >> 3) * 4);
              if ((~puVar35[0xb] & uVar5) == 0) {
                puVar9 = puVar8 + 0x1b;
                uVar34 = uVar34 | 0x3a000000;
                puVar8[10] = uVar34;
                puVar8[0xb] = uVar30;
                puVar8[0xc] = 0;
                puVar8[0xd] = uVar23;
                puVar8[0xe] = uVar20;
                puVar8[0xf] = uVar18;
                puVar8[0x10] = 0;
                puVar8[0x11] = uVar24;
                puVar8[9] = *puVar13 | 0x8000000;
                *puVar13 = uVar17 & 0xffffff;
                puVar8[0x13] = uVar34;
                puVar8[0x14] = uVar30;
                puVar8[0x15] = 0;
                puVar8[0x16] = uVar19;
                puVar8[0x17] = uVar20;
                puVar8[0x18] = uVar18;
                puVar8[0x19] = 0;
                puVar8[0x1a] = uVar25;
                puVar8[0x12] = *puVar13 | 0x8000000;
                *puVar13 = uVar17 + 0x24 & 0xffffff;
                puVar8[0x1c] = uVar34;
                puVar8[0x1d] = uVar30;
                puVar8[0x1e] = 0;
                puVar8[0x1f] = puVar35[10];
                puVar8[0x20] = uVar20;
                puVar8[0x21] = uVar18;
                puVar8[0x22] = 0;
                puVar8[0x23] = uVar33;
                param_2 = uVar17 + 0x6c;
                *puVar9 = *puVar13 | 0x8000000;
                *puVar13 = (uint)puVar9 & 0xffffff;
              }
              else {
                puVar9 = puVar8 + 5;
                param_2 = uVar17 + 0x14;
                puVar8[10] = uVar34 | 0x52000000;
                puVar8[0xb] = uVar30;
                puVar8[0xc] = uVar20;
                puVar8[0xd] = uVar18;
                puVar8[9] = *puVar13 | 0x4000000;
                *puVar13 = uVar17 & 0xffffff;
              }
            }
            puVar35[10] = uVar33;
            iVar29 = iVar29 + 1;
            puVar16 = puVar16 + 7;
            puVar8 = puVar9;
            uVar30 = uVar18;
            uVar34 = uVar20;
            uVar23 = uVar24;
            uVar19 = uVar25;
            uVar17 = param_2;
          } while (iVar29 < (int)uVar28);
        }
        uVar30 = *puVar35;
      }
      piVar36 = piVar36 + 0x242;
      *puVar35 = uVar30 + 1;
    } while ((int)(uVar30 + 1) < 0x20);
  }
  return param_2;
}



/* 8007c010 */
/* unresolved. loop / visible returns param_2 / invokes gte_dpcs, gte_intpl, gte_ldIR0, gte_ldRGB, gte_ldVXY0, gte_ldVXY1, gte_ldVXY2, gte_ldVZ0, gte_ldVZ1, gte_ldVZ2, gte_ldfcdir, gte_ldsv_, gte_rtps, gte_rtpt, gte_stFLAG, gte_stH, gte_stIR1, gte_stIR2, gte_stIR3, gte_stMAC3, gte_stRGB2, gte_stSXY2, gte_stsxy, gte_stsxy3c, trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint resident_entry_8007c010(undefined4 param_1,uint param_2)

{
  short sVar1;
  int *in_v0;
  int iVar2;
  long lVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  uint *puVar8;
  uint *puVar9;
  int iVar10;
  int **ppiVar11;
  int *piVar12;
  uint *puVar13;
  undefined2 uVar14;
  int iVar15;
  uint *puVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  undefined4 *puVar21;
  int *piVar22;
  uint uVar23;
  uint uVar24;
  long *r0;
  uint uVar25;
  int iVar26;
  int iVar27;
  uint uVar28;
  int iVar29;
  uint uVar30;
  undefined4 uVar31;
  int **ppiVar32;
  uint uVar33;
  uint uVar34;
  uint *puVar35;
  int *piVar36;
  undefined4 local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  
  puVar35 = &local_58;
  piVar36 = in_v0 + 1;
  local_54 = *in_v0;
  if (*in_v0 != 0) {
    iVar6 = *(int *)(iGp000002e0 + 0x28);
    local_50 = ((int)((uint)*(ushort *)(iVar6 + 0x20) << 0x10) >> 0x11) + 0x38;
    local_4c = ((int)((uint)*(ushort *)(iVar6 + 0x22) << 0x10) >> 0x11) + 0x38;
    iVar27 = *(int *)(iVar6 + 4);
    iVar26 = *(int *)(iVar6 + 8);
    iVar6 = *(int *)(iVar6 + 0xc);
    iVar29 = gte_stH();
    local_48 = iVar29 * 0xc;
    local_44 = iVar29 << 4;
    gte_ldRGB(0);
    local_58 = 0;
    do {
      iVar29 = *(int *)(*(int *)((int)register0x00000070 + 0x2e0) + 0x268);
      gte_ldfcdir((uint)*(byte *)(iVar29 + 0x20) << 4,(uint)*(byte *)(iVar29 + 0x21) << 4,
                  (uint)*(byte *)(iVar29 + 0x22) << 4);
      uVar30 = *puVar35;
      ppiVar32 = (int **)&DAT_1f800000;
      if ((puVar35[1] & 1 << (uVar30 & 0x1f)) != 0) {
        uVar28 = 0;
        puVar35[6] = 0;
        puVar35[0xb] = 0;
        puVar35[7] = 0;
        uVar34 = piVar36[1];
        uVar30 = 0;
        if ((int)uVar34 < *piVar36) {
          puVar21 = (undefined4 *)&DAT_1f800004;
          do {
            uVar23 = uVar34 & 0x1f;
            piVar22 = piVar36 + uVar23 * 0x10 + 0x42;
            iVar10 = *piVar22 - iVar27 >> 10;
            iVar7 = piVar22[1] - iVar26 >> 10;
            iVar29 = iVar7;
            if (iVar7 < 0) {
              iVar29 = -iVar7;
            }
            iVar15 = piVar22[2] - iVar6 >> 10;
            iVar2 = iVar10;
            if (iVar10 < 0) {
              iVar2 = -iVar10;
            }
            iVar4 = iVar15;
            if (iVar15 < 0) {
              iVar4 = -iVar15;
            }
            iVar29 = iVar2 + iVar29 + iVar4 >> 2;
            if (iVar29 < 0xb001) {
              uVar19 = 2;
              if (iVar29 <= *(int *)((int)puVar35 + 0x10)) {
                uVar19 = (uint)(*(int *)((int)puVar35 + 0x10) >> 1 < iVar29);
              }
              gte_ldVXY0(iVar10 >> uVar19 & 0xffffU | (iVar7 >> uVar19) << 0x10);
              gte_ldVZ0(iVar15 >> uVar19);
              gte_rtps();
              *(short *)((int)puVar21 + 0x16) = (short)uVar19;
              *ppiVar32 = piVar22;
              uVar17 = 1 << (uVar28 & 0x1f);
              if (iVar29 < *(int *)((int)puVar35 + 0x14)) {
                *(uint *)((int)puVar35 + 0x2c) = *(uint *)((int)puVar35 + 0x2c) | uVar17;
              }
              if (uVar34 == *piVar36 - 1U) {
                *(uint *)((int)puVar35 + 0x1c) = uVar17;
              }
              iVar29 = piVar36[uVar23 + 0x22] << 5;
              if (piVar36[uVar23 + 2] << 4 < piVar36[uVar23 + 0x22]) {
                iVar29 = piVar36[uVar23 + 2] << 7;
              }
              iVar7 = gte_stIR3();
              gte_ldIR0(iVar29);
              uVar23 = gte_stFLAG();
              gte_dpcs();
              if ((uVar23 & 0x20000) != 0) {
                *(uint *)((int)puVar35 + 0x18) = *(uint *)((int)puVar35 + 0x18) | uVar17;
                uVar17 = 0;
              }
              iVar10 = gte_stSXY2();
              iVar29 = (int)(short)iVar10;
              uVar14 = (undefined2)(iVar7 >> (2 - uVar19 & 0x1f));
              if (iVar29 < 0) {
                iVar29 = -iVar29;
              }
              iVar10 = iVar10 >> 0x10;
              if (*(int *)((int)puVar35 + 8) < iVar29) {
LAB_8007c31c:
                uVar17 = 0;
              }
              else {
                if (iVar10 < 0) {
                  iVar10 = -iVar10;
                }
                if (*(int *)((int)puVar35 + 0xc) < iVar10) goto LAB_8007c31c;
              }
              uVar30 = uVar30 | uVar17;
              gte_stsxy((long *)(ppiVar32 + 2));
              *(undefined2 *)(puVar21 + 5) = uVar14;
              uVar31 = gte_stRGB2();
              uVar28 = uVar28 + 1;
              *puVar21 = uVar31;
              puVar21 = puVar21 + 7;
              ppiVar32 = ppiVar32 + 7;
            }
            uVar34 = uVar34 + 1;
          } while ((int)uVar34 < *piVar36);
        }
        ppiVar32 = (int **)&DAT_1f800000;
        uVar34 = *(uint *)((int)puVar35 + 0x2c);
        uVar19 = 0;
        uVar23 = uVar30 | ((int)uVar30 >> 1 | uVar30 << 1) & ~uVar30;
        *(uint *)((int)puVar35 + 0x2c) = uVar34 | ((int)uVar34 >> 1 | uVar34 << 1) & ~uVar30;
        if (0 < (int)uVar28) {
          r0 = (long *)&DAT_1f80000c;
          do {
            uVar30 = 1 << (uVar19 & 0x1f);
            *(int *)((int)puVar35 + 0x28) = (int)*(short *)(r0 + 3);
            if ((~uVar23 & uVar30) == 0) {
              if ((~*(uint *)((int)puVar35 + 0x2c) & uVar30) == 0) {
                piVar22 = *ppiVar32;
                uVar34 = (int)*(short *)((int)r0 + 0xe) + 10;
                if ((*(uint *)((int)puVar35 + 0x18) & uVar30) == 0) {
                  gte_ldVXY0(piVar22[4] - iVar27 >> (uVar34 & 0x1f) & 0xffffU |
                             (piVar22[5] - iVar26 >> (uVar34 & 0x1f)) << 0x10);
                  gte_ldVZ0(piVar22[6] - iVar6 >> (uVar34 & 0x1f));
                  gte_ldVXY1(piVar22[8] - iVar27 >> (uVar34 & 0x1f) & 0xffffU |
                             (piVar22[9] - iVar26 >> (uVar34 & 0x1f)) << 0x10);
                  gte_ldVZ1(piVar22[10] - iVar6 >> (uVar34 & 0x1f));
                  uVar30 = piVar22[0xc] - iVar27 >> (uVar34 & 0x1f);
                  iVar7 = piVar22[0xd] - iVar26 >> (uVar34 & 0x1f);
                  iVar29 = piVar22[0xe] - iVar6 >> (uVar34 & 0x1f);
                }
                else {
                  ppiVar11 = ppiVar32 + 7;
                  if ((int)(uVar28 - 1) <= (int)uVar19) {
                    ppiVar11 = ppiVar32 + -7;
                  }
                  iVar29 = gte_stH();
                  iVar7 = (*(int *)((int)puVar35 + 0x28) - (iVar29 >> 3)) * 0x1000;
                  iVar29 = *(int *)((int)puVar35 + 0x28) - (int)*(short *)(ppiVar11 + 6);
                  iVar10 = iVar7 / iVar29;
                  if (iVar29 == 0) {
                    trap(0x1c00);
                  }
                  if ((iVar29 == -1) && (iVar7 == -0x80000000)) {
                    trap(0x1800);
                  }
                  gte_ldIR0(iVar10);
                  piVar12 = *ppiVar11;
                  gte_ldsv_(*piVar22 - iVar27 >> (uVar34 & 0x1f),
                            piVar22[1] - iVar26 >> (uVar34 & 0x1f),
                            piVar22[2] - iVar6 >> (uVar34 & 0x1f));
                  gte_ldfcdir(*piVar12 - iVar27 >> (uVar34 & 0x1f),
                              piVar12[1] - iVar26 >> (uVar34 & 0x1f),
                              piVar12[2] - iVar6 >> (uVar34 & 0x1f));
                  gte_intpl();
                  uVar30 = gte_stIR1();
                  iVar29 = gte_stIR2();
                  uVar31 = gte_stIR3();
                  gte_ldVXY0(uVar30 & 0xffff | iVar29 << 0x10);
                  gte_ldVZ0(uVar31);
                  gte_rtps();
                  gte_stsxy((long *)(ppiVar32 + 2));
                  gte_ldIR0(iVar10);
                  gte_ldsv_(piVar22[4] - iVar27 >> (uVar34 & 0x1f),
                            piVar22[5] - iVar26 >> (uVar34 & 0x1f),
                            piVar22[6] - iVar6 >> (uVar34 & 0x1f));
                  gte_ldfcdir(piVar12[4] - iVar27 >> (uVar34 & 0x1f),
                              piVar12[5] - iVar26 >> (uVar34 & 0x1f),
                              piVar12[6] - iVar6 >> (uVar34 & 0x1f));
                  gte_intpl();
                  uVar30 = gte_stIR1();
                  iVar29 = gte_stIR2();
                  uVar31 = gte_stIR3();
                  gte_ldVXY0(uVar30 & 0xffff | iVar29 << 0x10);
                  gte_ldVZ0(uVar31);
                  gte_ldsv_(piVar22[8] - iVar27 >> (uVar34 & 0x1f),
                            piVar22[9] - iVar26 >> (uVar34 & 0x1f),
                            piVar22[10] - iVar6 >> (uVar34 & 0x1f));
                  gte_ldfcdir(piVar12[8] - iVar27 >> (uVar34 & 0x1f),
                              piVar12[9] - iVar26 >> (uVar34 & 0x1f),
                              piVar12[10] - iVar6 >> (uVar34 & 0x1f));
                  gte_intpl();
                  uVar30 = gte_stIR1();
                  iVar29 = gte_stIR2();
                  uVar31 = gte_stIR3();
                  gte_ldVXY1(uVar30 & 0xffff | iVar29 << 0x10);
                  gte_ldVZ1(uVar31);
                  gte_ldsv_(piVar22[0xc] - iVar27 >> (uVar34 & 0x1f),
                            piVar22[0xd] - iVar26 >> (uVar34 & 0x1f),
                            piVar22[0xe] - iVar6 >> (uVar34 & 0x1f));
                  gte_ldfcdir(piVar12[0xc] - iVar27 >> (uVar34 & 0x1f),
                              piVar12[0xd] - iVar26 >> (uVar34 & 0x1f),
                              piVar12[0xe] - iVar6 >> (uVar34 & 0x1f));
                  gte_intpl();
                  uVar30 = gte_stIR1();
                  iVar7 = gte_stIR2();
                  iVar29 = gte_stIR3();
                  r0[-2] = 0;
                }
                gte_ldVXY2(uVar30 & 0xffff | iVar7 << 0x10);
                gte_ldVZ2(iVar29);
                gte_rtpt();
                if (*(int *)((int)puVar35 + 0x28) < 0) {
                  *(undefined2 *)(r0 + 3) = 0;
                }
                if ((*(uint *)((int)puVar35 + 0x1c) & 1 << (uVar19 & 0x1f)) == 0) {
                  gte_stsxy3c(r0);
                }
                else {
                  lVar3 = r0[-1];
                  *r0 = lVar3;
                  r0[1] = lVar3;
                  r0[2] = lVar3;
                  gte_stMAC3();
                }
              }
              else if (*(int *)((int)puVar35 + 0x28) < 0) {
                *(undefined2 *)(r0 + 3) = 0;
              }
            }
            uVar19 = uVar19 + 1;
            r0 = r0 + 7;
            ppiVar32 = ppiVar32 + 7;
          } while ((int)uVar19 < (int)uVar28);
        }
        iVar29 = 1;
        puVar35[10] = _DAT_1f800014;
        if (1 < (int)uVar28) {
          puVar35[8] = ~uVar23;
          puVar16 = (uint *)&DAT_1f800020;
          puVar8 = (uint *)(param_2 - 0x24);
          uVar30 = _DAT_1f800008;
          uVar34 = _DAT_1f800004;
          uVar23 = _DAT_1f80000c;
          uVar19 = _DAT_1f800010;
          uVar17 = param_2;
          sVar1 = _DAT_1f800018;
          do {
            iVar7 = (int)sVar1;
            uVar5 = 3 << (iVar29 - 1U & 0x1f);
            uVar18 = puVar16[1];
            uVar24 = puVar16[2];
            uVar25 = puVar16[3];
            uVar33 = puVar16[4];
            sVar1 = *(short *)(puVar16 + 5);
            uVar20 = *puVar16;
            puVar9 = puVar8;
            param_2 = uVar17;
            if (((puVar35[8] & uVar5) == 0) && (iVar7 < 0x5800)) {
              puVar13 = (uint *)(puVar35[0x16] + (iVar7 >> 3) * 4);
              if ((~puVar35[0xb] & uVar5) == 0) {
                puVar9 = puVar8 + 0x1b;
                uVar34 = uVar34 | 0x3a000000;
                puVar8[10] = uVar34;
                puVar8[0xb] = uVar30;
                puVar8[0xc] = 0;
                puVar8[0xd] = uVar23;
                puVar8[0xe] = uVar20;
                puVar8[0xf] = uVar18;
                puVar8[0x10] = 0;
                puVar8[0x11] = uVar24;
                puVar8[9] = *puVar13 | 0x8000000;
                *puVar13 = uVar17 & 0xffffff;
                puVar8[0x13] = uVar34;
                puVar8[0x14] = uVar30;
                puVar8[0x15] = 0;
                puVar8[0x16] = uVar19;
                puVar8[0x17] = uVar20;
                puVar8[0x18] = uVar18;
                puVar8[0x19] = 0;
                puVar8[0x1a] = uVar25;
                puVar8[0x12] = *puVar13 | 0x8000000;
                *puVar13 = uVar17 + 0x24 & 0xffffff;
                puVar8[0x1c] = uVar34;
                puVar8[0x1d] = uVar30;
                puVar8[0x1e] = 0;
                puVar8[0x1f] = puVar35[10];
                puVar8[0x20] = uVar20;
                puVar8[0x21] = uVar18;
                puVar8[0x22] = 0;
                puVar8[0x23] = uVar33;
                param_2 = uVar17 + 0x6c;
                *puVar9 = *puVar13 | 0x8000000;
                *puVar13 = (uint)puVar9 & 0xffffff;
              }
              else {
                puVar9 = puVar8 + 5;
                param_2 = uVar17 + 0x14;
                puVar8[10] = uVar34 | 0x52000000;
                puVar8[0xb] = uVar30;
                puVar8[0xc] = uVar20;
                puVar8[0xd] = uVar18;
                puVar8[9] = *puVar13 | 0x4000000;
                *puVar13 = uVar17 & 0xffffff;
              }
            }
            puVar35[10] = uVar33;
            iVar29 = iVar29 + 1;
            puVar16 = puVar16 + 7;
            puVar8 = puVar9;
            uVar30 = uVar18;
            uVar34 = uVar20;
            uVar23 = uVar24;
            uVar19 = uVar25;
            uVar17 = param_2;
          } while (iVar29 < (int)uVar28);
        }
        uVar30 = *puVar35;
      }
      piVar36 = piVar36 + 0x242;
      *puVar35 = uVar30 + 1;
    } while ((int)(uVar30 + 1) < 0x20);
  }
  return param_2;
}



/* 8007c9e8 */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_ldVXY0, gte_rtv0, read_mt */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_trails_sample_weapons_8007c9e8(void)

{
  undefined uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  int *piVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  uint uVar15;
  undefined8 uVar16;
  
  uVar10 = 0;
  iVar12 = 0x10000;
  iVar14 = -0x7ff4bedc;
  iVar13 = _DAT_800bd080 + 200;
  piVar11 = (int *)(_DAT_800bd080 + 0xec);
  uVar15 = *(uint *)(_DAT_800bd080 + 0x1548);
  do {
    if (((~uVar15 & 1 << (uVar10 & 0x1f)) == 0) &&
       (iVar5 = iVar13 + 0x2c, (*(byte *)((int)piVar11 + 0x11) & 8) != 0)) {
      uVar16 = resident_rot_matrix_yxz_80030778(iVar5,0x1f800000);
      uVar9 = 0x1f800000;
      gte_SetRotMatrix((MATRIX *)&DAT_1f800000);
      iVar4 = (int)((ulonglong)uVar16 >> 0x20);
      iVar6 = piVar11[-2];
      iVar7 = piVar11[-1];
      iVar8 = *piVar11;
      gte_ldVXY0(iVar14);
      gte_rtv0();
      read_mt((int)uVar16,iVar4,iVar5);
      *(int *)(uVar9 + 0x20) = (int)uVar16 * 8 + iVar6;
      *(int *)(uVar9 + 0x24) = iVar4 * 8 + iVar7;
      iVar2 = iVar5 * 8 + iVar8;
      *(int *)(uVar9 + 0x28) = iVar2;
      gte_ldVXY0(iVar14 + 8);
      gte_rtv0();
      read_mt(iVar2,iVar4 * 8,iVar5 * 8);
      *(int *)(uVar9 + 0x30) = iVar2 * 8 + iVar6;
      *(int *)(uVar9 + 0x34) = iVar4 * 0x40 + iVar7;
      iVar2 = iVar5 * 0x40 + iVar8;
      *(int *)(uVar9 + 0x38) = iVar2;
      gte_ldVXY0(iVar14 + 0x10);
      gte_rtv0();
      read_mt(iVar2,iVar4 * 0x40,iVar5 * 0x40);
      *(int *)(uVar9 + 0x40) = iVar2 * 8 + iVar6;
      *(int *)(uVar9 + 0x44) = iVar4 * 0x200 + iVar7;
      iVar2 = iVar5 * 0x200 + iVar8;
      *(int *)(uVar9 + 0x48) = iVar2;
      gte_ldVXY0(iVar14 + 0x18);
      gte_rtv0();
      read_mt(iVar2,iVar4 * 0x200,iVar5 * 0x200);
      iVar3 = *(int *)((int)register0x00000070 + 0x2e0);
      *(int *)(uVar9 + 0x50) = iVar2 * 8 + iVar6;
      *(int *)(uVar9 + 0x54) = iVar4 * 0x1000 + iVar7;
      *(int *)(uVar9 + 0x58) = iVar5 * 0x1000 + iVar8;
      if (((*(uint *)(iVar3 + 0xc) & 3) == (uVar10 & 3)) ||
         (iVar5 = (int)*(char *)(*(int *)((int)register0x00000070 + 0x53c) + uVar10 + iVar12 +
                                0x2104), iVar5 < 0)) {
        uVar1 = resident_trail_a_push_8007bc88((int)*(char *)(*(int *)((int)register0x00000070 + 0x53c) + uVar10 +
                                            iVar12 + 0x2104),uVar9 | 0x20);
        *(undefined *)(*(int *)((int)register0x00000070 + 0x53c) + uVar10 + iVar12 + 0x2104) = uVar1
        ;
      }
      else {
        resident_trail_a_replace_8007be3c(iVar5,uVar9 | 0x20);
      }
    }
    else {
      *(undefined *)(*(int *)((int)register0x00000070 + 0x53c) + uVar10 + iVar12 + 0x2104) = 0xff;
    }
    uVar10 = uVar10 + 1;
    piVar11 = piVar11 + 0x29;
    iVar13 = iVar13 + 0xa4;
  } while ((int)uVar10 < 0x20);
  return;
}



/* 8007cc6c */
/* upstream candidate. loop / visible returns 0xffffffff, param_1 */


uint resident_trail_b_push_8007cc6c(uint param_1,uint *param_2)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  
  uVar3 = *(uint *)(iGp0000053c + 0x12124);
  if (param_1 == 0xffffffff) {
    if (uVar3 == 0xffffffff) {
      return 0xffffffff;
    }
    param_1 = 0;
    if ((uVar3 & 1) != 0) {
      uVar1 = 1;
      do {
        param_1 = uVar1;
        uVar1 = param_1 + 1;
      } while ((uVar3 & 1 << (param_1 & 0x1f)) != 0);
    }
    puVar2 = (uint *)(iGp0000053c + param_1 * 0x508 + 0x12128);
    puVar2[1] = 0;
    *puVar2 = 0;
    *(uint *)(iGp0000053c + 0x12124) = uVar3 | 1 << (param_1 & 0x1f);
  }
  else {
    if ((~uVar3 & 1 << (param_1 & 0x1f)) != 0) {
      return 0xffffffff;
    }
    puVar2 = (uint *)(iGp0000053c + param_1 * 0x508 + 0x12128);
  }
  if (0x1f < (int)(*puVar2 - puVar2[1])) {
    return param_1;
  }
  puVar2[(*puVar2 & 0x1f) + 2] = 0;
  puVar2[(*puVar2 & 0x1f) + 0x22] = 0x3f;
  uVar3 = *puVar2;
  *puVar2 = uVar3 + 1;
  puVar2 = puVar2 + (uVar3 & 0x1f) * 8 + 0x42;
  *puVar2 = *param_2;
  puVar2[1] = param_2[1];
  puVar2[2] = param_2[2];
  puVar2[4] = param_2[4];
  puVar2[5] = param_2[5];
  puVar2[6] = param_2[6];
  return param_1;
}



/* 8007cdf8 */
/* upstream candidate. visible returns param_1, 0xffffffff */


uint resident_trail_b_replace_8007cdf8(uint param_1,int *param_2)

{
  int *piVar1;
  
  if ((-1 < (int)param_1) && ((~*(uint *)(iGp0000053c + 0x12124) & 1 << (param_1 & 0x1f)) == 0)) {
    piVar1 = (int *)(iGp0000053c + param_1 * 0x508 + 0x12128);
    piVar1 = piVar1 + (*piVar1 - 1U & 0x1f) * 8 + 0x42;
    *piVar1 = *param_2;
    piVar1[1] = param_2[1];
    piVar1[2] = param_2[2];
    piVar1[4] = param_2[4];
    piVar1[5] = param_2[5];
    piVar1[6] = param_2[6];
    return param_1;
  }
  return 0xffffffff;
}



/* 8007ceb0 */
/* upstream candidate. loop */


void resident_trails_age_aircraft_8007ceb0(void)

{
  uint uVar1;
  uint uVar2;
  int *piVar3;
  uint *puVar4;
  uint uVar5;
  uint uVar6;
  
  uVar5 = 0;
  piVar3 = (int *)(iGp0000053c + 0x12128);
  puVar4 = (uint *)(iGp0000053c + 0x1212c);
  uVar6 = *(uint *)(iGp0000053c + 0x12124);
  do {
    if ((uVar6 & 1 << (uVar5 & 0x1f)) != 0) {
      uVar2 = *puVar4;
      if ((int)uVar2 < *piVar3) {
        do {
          uVar1 = uVar2 & 0x1f;
          piVar3[uVar1 + 2] = piVar3[uVar1 + 2] + 1;
          piVar3[uVar1 + 0x22] = piVar3[uVar1 + 0x22] + -1;
          uVar2 = uVar2 + 1;
        } while ((int)uVar2 < *piVar3);
      }
      if (piVar3[(*puVar4 & 0x1f) + 0x22] < 0) {
        *puVar4 = *puVar4 + 1;
      }
      if (*piVar3 <= (int)*puVar4) {
        uVar6 = uVar6 & ~(1 << (uVar5 & 0x1f));
      }
    }
    uVar5 = uVar5 + 1;
    puVar4 = puVar4 + 0x142;
    piVar3 = piVar3 + 0x142;
  } while ((int)uVar5 < 0x20);
  *(uint *)(iGp0000053c + 0x12124) = uVar6;
  return;
}



/* 8007cfa4 */
/* upstream candidate. loop / visible returns param_2 / invokes gte_intpl, gte_ldGFC, gte_ldIR0, gte_ldIR1, gte_ldIR2, gte_ldRFC, gte_ldVXY0, gte_ldVXY1, gte_ldVZ0, gte_ldVZ1, gte_rtps, gte_rtpt, gte_stIR1, gte_stIR2, gte_stSXY2, gte_stSZ3, gte_stsxy01c */


uint resident_trails_draw_aircraft_8007cfa4(undefined4 param_1,uint param_2)

{
  short sVar1;
  short sVar2;
  short sVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  undefined2 uVar7;
  int iVar8;
  int iVar9;
  uint *puVar10;
  uint *puVar11;
  undefined2 uVar12;
  uint uVar13;
  undefined2 uVar14;
  int iVar15;
  long *r0;
  undefined2 uVar16;
  int **ppiVar17;
  int **ppiVar18;
  uint *puVar19;
  uint uVar20;
  int iVar21;
  uint uVar22;
  int *piVar23;
  int iVar24;
  int *piVar25;
  uint uVar26;
  uint uVar27;
  int *piVar28;
  uint uVar29;
  int iVar30;
  int iVar31;
  uint *puVar32;
  int iVar33;
  undefined4 local_60;
  int local_5c;
  undefined4 local_58;
  undefined4 local_54;
  int local_50;
  int local_4c;
  int local_48;
  
  puVar32 = &local_60;
  piVar28 = (int *)(iGp0000053c + 0x12128);
  local_5c = *(int *)(iGp0000053c + 0x12124);
  if (*(int *)(iGp0000053c + 0x12124) != 0) {
    local_60 = 0;
    iVar6 = *(int *)(iGp000002e0 + 0x28);
    local_58 = *(undefined4 *)(iVar6 + 4);
    iVar31 = 1;
    local_54 = *(undefined4 *)(iVar6 + 8);
    iVar33 = *(int *)(iVar6 + 0xc);
    local_50 = (int)((uint)*(ushort *)(iVar6 + 0x20) << 0x10) >> 0x11;
    local_4c = (int)((uint)*(ushort *)(iVar6 + 0x22) << 0x10) >> 0x11;
    iVar30 = *(short *)(iVar6 + 0x24) * 0xc;
    local_48 = *(short *)(iVar6 + 0x24) * 8;
    do {
      uVar26 = *puVar32;
      ppiVar17 = (int **)&DAT_1f800000;
      if ((puVar32[1] & iVar31 << (uVar26 & 0x1f)) != 0) {
        uVar27 = 0;
        uVar29 = 0xffffffff;
        uVar26 = 0xffffffff;
        uVar22 = piVar28[1];
        if ((int)uVar22 < *piVar28) {
          piVar23 = (int *)&DAT_1f80000c;
          do {
            uVar20 = uVar22 & 0x1f;
            piVar25 = piVar28 + uVar20 * 8 + 0x42;
            iVar15 = (int)((*piVar25 + piVar25[4] >> 1) - puVar32[2]) >> 10;
            iVar9 = (int)((piVar25[1] + piVar25[5] >> 1) - puVar32[3]) >> 10;
            iVar8 = (piVar25[2] + piVar25[6] >> 1) - iVar33 >> 10;
            iVar6 = iVar15;
            if (iVar15 < 0) {
              iVar6 = -iVar15;
            }
            iVar21 = iVar9;
            if (iVar9 < 0) {
              iVar21 = -iVar9;
            }
            iVar24 = iVar8;
            if (iVar8 < 0) {
              iVar24 = -iVar8;
            }
            iVar6 = iVar6 + iVar21 + iVar24 >> 2;
            if (iVar6 < 0xb001) {
              uVar13 = 2;
              if (iVar6 <= iVar30) {
                uVar13 = (uint)(iVar30 >> 1 < iVar6);
              }
              gte_ldVXY0(iVar15 >> uVar13 & 0xffffU | (iVar9 >> uVar13) << 0x10);
              gte_ldVZ0(iVar8 >> uVar13);
              gte_rtps();
              piVar23[2] = uVar13;
              *ppiVar17 = piVar25;
              if ((int)puVar32[6] < iVar6) {
                uVar29 = uVar29 & ~(iVar31 << (uVar27 & 0x1f));
                uVar20 = piVar28[uVar20 + 0x22] >> 1;
              }
              else {
                uVar20 = piVar28[uVar20 + 0x22];
              }
              if (0x20 < (int)uVar20) {
                uVar20 = 0x20;
              }
              iVar9 = gte_stSZ3();
              iVar8 = gte_stSXY2();
              iVar6 = (int)(short)iVar8;
              iVar9 = iVar9 >> (2 - uVar13 & 0x1f);
              iVar8 = iVar8 >> 0x10;
              if (iVar9 < iVar30 >> 3) {
                uVar20 = (int)uVar20 >> 1;
              }
              if (iVar9 < iVar30 >> 4) {
                uVar20 = (int)uVar20 >> 1;
              }
              uVar13 = uVar20 << 8;
              if (iVar9 < iVar30 >> 5) {
                uVar20 = 0;
                uVar13 = 0;
              }
              piVar23[1] = uVar20 | uVar13 | uVar20 << 0x10;
              if (iVar6 < 0) {
                iVar6 = -iVar6;
              }
              if ((int)puVar32[4] < iVar6) {
                uVar26 = uVar26 & ~(iVar31 << (uVar27 & 0x1f));
              }
              if (iVar8 < 0) {
                iVar8 = -iVar8;
              }
              if ((int)puVar32[5] < iVar8) {
                uVar26 = uVar26 & ~(iVar31 << (uVar27 & 0x1f));
              }
              iVar6 = iVar9;
              if (iVar9 < 0) {
                iVar6 = -iVar9;
              }
              if (iVar6 < 1) {
                uVar26 = uVar26 & ~(iVar31 << (uVar27 & 0x1f));
              }
              *piVar23 = iVar9;
              uVar27 = uVar27 + 1;
              piVar23 = piVar23 + 6;
              ppiVar17 = ppiVar17 + 6;
            }
            uVar22 = uVar22 + 1;
          } while ((int)uVar22 < *piVar28);
        }
        uVar29 = uVar29 | (int)uVar29 >> 1 | uVar29 << 1;
        uVar26 = uVar26 | (int)uVar26 >> 1 | uVar26 << 1;
        ppiVar17 = (int **)&DAT_1f800000;
        uVar22 = 0;
        if (0 < (int)uVar27) {
          uVar20 = ~uVar26;
          r0 = (long *)&DAT_1f800004;
          ppiVar18 = ppiVar17;
          ppiVar17 = (int **)&DAT_1f800000;
          do {
            if ((uVar20 & iVar31 << (uVar22 & 0x1f)) == 0) {
              piVar23 = *ppiVar18;
              uVar13 = r0[4] + 10;
              gte_ldVXY0(*piVar23 - *(int *)((int)puVar32 + 8) >> (uVar13 & 0x1f) & 0xffffU |
                         (piVar23[1] - *(int *)((int)puVar32 + 0xc) >> (uVar13 & 0x1f)) << 0x10);
              gte_ldVZ0(piVar23[2] - iVar33 >> (uVar13 & 0x1f));
              gte_ldVXY1(piVar23[4] - *(int *)((int)puVar32 + 8) >> (uVar13 & 0x1f) & 0xffffU |
                         (piVar23[5] - *(int *)((int)puVar32 + 0xc) >> (uVar13 & 0x1f)) << 0x10);
              gte_ldVZ1(piVar23[6] - iVar33 >> (uVar13 & 0x1f));
              gte_rtpt();
              gte_stsxy01c(r0);
            }
            uVar22 = uVar22 + 1;
            r0 = r0 + 6;
            ppiVar18 = ppiVar18 + 6;
          } while ((int)uVar22 < (int)uVar27);
        }
        piVar23 = ppiVar17[3];
        iVar6 = 1;
        puVar32[10] = (uint)ppiVar17[4];
        sVar1 = *(short *)(ppiVar17 + 1);
        sVar2 = *(short *)((int)ppiVar17 + 6);
        sVar3 = *(short *)((int)ppiVar17 + 10);
        uVar22 = (uint)*(short *)(ppiVar17 + 2);
        if (1 < (int)uVar27) {
          puVar32[8] = ~uVar26;
          ppiVar17 = ppiVar17 + 10;
          iVar8 = (int)sVar3;
          puVar10 = (uint *)(param_2 - 0x24);
          iVar9 = (int)sVar2;
          iVar15 = (int)sVar1;
          uVar26 = param_2;
          do {
            uVar20 = 3 << (iVar6 - 1U & 0x1f);
            sVar1 = *(short *)(ppiVar17 + -3);
            iVar21 = (int)sVar1;
            sVar2 = *(short *)((int)ppiVar17 + -10);
            iVar24 = (int)sVar2;
            puVar32[0xc] = (int)*(short *)(ppiVar17 + -2);
            sVar3 = *(short *)((int)ppiVar17 + -6);
            puVar32[7] = (uint)ppiVar17[-1];
            piVar25 = *ppiVar17;
            puVar11 = puVar10;
            param_2 = uVar26;
            if (((puVar32[8] & uVar20) == 0) && ((int)piVar23 < 0x5800)) {
              puVar19 = (uint *)(puVar32[0x18] + ((int)piVar23 >> 3) * 4);
              uVar14 = (undefined2)iVar15;
              uVar12 = (undefined2)iVar9;
              uVar16 = (undefined2)uVar22;
              uVar7 = (undefined2)iVar8;
              if ((~uVar29 & uVar20) == 0) {
                puVar11 = puVar10 + 0x24;
                param_2 = uVar26 + 0x90;
                gte_ldRFC(uVar22);
                gte_ldGFC(iVar8);
                gte_ldIR0(0xffffff40);
                gte_ldIR1(iVar15);
                gte_ldIR2(iVar9);
                gte_intpl();
                uVar4 = gte_stIR1();
                uVar5 = gte_stIR2();
                *(short *)(puVar10 + 0xb) = (short)uVar4;
                *(short *)((int)puVar10 + 0x2e) = (short)uVar5;
                *(undefined2 *)(puVar10 + 0xd) = uVar14;
                *(undefined2 *)((int)puVar10 + 0x36) = uVar12;
                *(undefined2 *)(puVar10 + 0x14) = uVar14;
                *(undefined2 *)((int)puVar10 + 0x52) = uVar12;
                gte_ldIR0(0xc0);
                gte_ldIR1(iVar15);
                gte_ldIR2(iVar9);
                gte_intpl();
                uVar4 = gte_stIR1();
                uVar5 = gte_stIR2();
                *(short *)(puVar10 + 0x16) = (short)uVar4;
                *(short *)((int)puVar10 + 0x5a) = (short)uVar5;
                gte_ldIR0(0xf40);
                gte_ldIR1(iVar15);
                gte_ldIR2(iVar9);
                gte_intpl();
                uVar4 = gte_stIR1();
                uVar5 = gte_stIR2();
                *(short *)(puVar10 + 0x1d) = (short)uVar4;
                *(short *)((int)puVar10 + 0x76) = (short)uVar5;
                *(undefined2 *)(puVar10 + 0x1f) = uVar16;
                *(undefined2 *)((int)puVar10 + 0x7e) = uVar7;
                *(undefined2 *)(puVar10 + 0x26) = uVar16;
                *(undefined2 *)((int)puVar10 + 0x9a) = uVar7;
                gte_ldIR0(0x10c0);
                gte_ldIR1(iVar15);
                gte_ldIR2(iVar9);
                gte_intpl();
                uVar4 = gte_stIR1();
                uVar5 = gte_stIR2();
                *(short *)(puVar10 + 0x28) = (short)uVar4;
                *(short *)((int)puVar10 + 0xa2) = (short)uVar5;
                gte_ldRFC(puVar32[0xc]);
                gte_ldGFC((int)sVar3);
                gte_ldIR0(0xffffff40);
                gte_ldIR1(iVar21);
                gte_ldIR2(iVar24);
                gte_intpl();
                uVar4 = gte_stIR1();
                uVar5 = gte_stIR2();
                *(short *)(puVar10 + 0xf) = (short)uVar4;
                *(short *)((int)puVar10 + 0x3e) = (short)uVar5;
                *(short *)(puVar10 + 0x11) = sVar1;
                *(short *)((int)puVar10 + 0x46) = sVar2;
                *(short *)(puVar10 + 0x18) = sVar1;
                *(short *)((int)puVar10 + 0x62) = sVar2;
                gte_ldIR0(0xc0);
                gte_ldIR1(iVar21);
                gte_ldIR2(iVar24);
                gte_intpl();
                uVar4 = gte_stIR1();
                uVar5 = gte_stIR2();
                *(short *)(puVar10 + 0x1a) = (short)uVar4;
                *(short *)((int)puVar10 + 0x6a) = (short)uVar5;
                gte_ldIR0(0xf40);
                gte_ldIR1(iVar21);
                gte_ldIR2(iVar24);
                gte_intpl();
                uVar4 = gte_stIR1();
                uVar5 = gte_stIR2();
                *(short *)(puVar10 + 0x21) = (short)uVar4;
                *(short *)((int)puVar10 + 0x86) = (short)uVar5;
                uVar7 = *(undefined2 *)(puVar32 + 0xc);
                *(short *)((int)puVar10 + 0x8e) = sVar3;
                *(undefined2 *)(puVar10 + 0x23) = uVar7;
                uVar7 = *(undefined2 *)(puVar32 + 0xc);
                *(short *)((int)puVar10 + 0xaa) = sVar3;
                *(undefined2 *)(puVar10 + 0x2a) = uVar7;
                gte_ldIR0(0x10c0);
                gte_ldIR1(iVar21);
                gte_ldIR2(iVar24);
                gte_intpl();
                uVar4 = gte_stIR1();
                uVar5 = gte_stIR2();
                *(short *)(puVar10 + 0x2c) = (short)uVar4;
                *(short *)((int)puVar10 + 0xb2) = (short)uVar5;
                puVar10[10] = 0x3a000000;
                uVar22 = puVar32[10];
                puVar10[0xe] = 0;
                puVar10[0x10] = (uint)piVar25;
                puVar10[0x15] = 0;
                puVar10[0x17] = (uint)piVar25;
                puVar10[0x19] = 0;
                puVar10[0x1c] = 0x3a000000;
                puVar10[0xc] = uVar22;
                puVar10[0x13] = uVar22 | 0x3a000000;
                puVar10[0x1e] = uVar22;
                puVar10[0x20] = 0;
                puVar10[0x22] = (uint)piVar25;
                puVar10[0x25] = uVar22 | 0x3a000000;
                puVar10[0x27] = 0;
                puVar10[0x29] = (uint)piVar25;
                puVar10[0x2b] = 0;
                puVar10[9] = *puVar19 | 0x8000000;
                *puVar19 = uVar26 & 0xffffff;
                puVar10[0x12] = uVar26 & 0xffffff | 0x8000000;
                uVar22 = uVar26 + 0x24 & 0xffffff;
                *puVar19 = uVar22;
                uVar26 = uVar26 + 0x48 & 0xffffff;
                puVar10[0x1b] = uVar22 | 0x8000000;
                *puVar19 = uVar26;
                *puVar11 = uVar26 | 0x8000000;
                *puVar19 = (uint)puVar11 & 0xffffff;
              }
              else {
                puVar11 = puVar10 + 10;
                *(undefined2 *)(puVar10 + 0xb) = uVar14;
                *(undefined2 *)((int)puVar10 + 0x2e) = uVar12;
                *(short *)(puVar10 + 0xd) = sVar1;
                *(short *)((int)puVar10 + 0x36) = sVar2;
                *(undefined2 *)(puVar10 + 0x10) = uVar16;
                *(undefined2 *)((int)puVar10 + 0x42) = uVar7;
                uVar7 = *(undefined2 *)(puVar32 + 0xc);
                *(short *)((int)puVar10 + 0x4a) = sVar3;
                *(undefined2 *)(puVar10 + 0x12) = uVar7;
                uVar22 = puVar32[10];
                param_2 = uVar26 + 0x28;
                *puVar11 = uVar22 | 0x52000000;
                puVar10[0xc] = (uint)piVar25;
                puVar10[0xf] = uVar22 | 0x52000000;
                puVar10[0x11] = (uint)piVar25;
                puVar10[9] = *puVar19 | 0x4000000;
                *puVar19 = uVar26 & 0xffffff;
                puVar10[0xe] = uVar26 & 0xffffff | 0x4000000;
                *puVar19 = uVar26 + 0x14 & 0xffffff;
              }
            }
            iVar6 = iVar6 + 1;
            ppiVar17 = ppiVar17 + 6;
            uVar22 = puVar32[0xc];
            piVar23 = (int *)puVar32[7];
            puVar32[10] = (uint)piVar25;
            iVar8 = (int)sVar3;
            puVar10 = puVar11;
            iVar9 = iVar24;
            iVar15 = iVar21;
            uVar26 = param_2;
          } while (iVar6 < (int)uVar27);
        }
        uVar26 = *puVar32;
      }
      piVar28 = piVar28 + 0x142;
      *puVar32 = uVar26 + 1;
    } while ((int)(uVar26 + 1) < 0x20);
  }
  return param_2;
}



/* 8007d7e0 */
/* upstream candidate. loop / invokes gte_ApplyRotMatrix, gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


void resident_trails_sample_aircraft_8007d7e0(void)

{
  undefined uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  VECTOR *r1;
  int iVar5;
  SVECTOR *r0;
  uint *puVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  
  uVar8 = 0;
  iVar9 = 0x18000;
  do {
    puVar6 = *(uint **)(uVar8 * 4 + *(int *)((int)register0x00000070 + 0x2e8));
    if (((*puVar6 & 0x14000) == 0x14000) && ((*(byte *)((int)puVar6 + 5) & 8) != 0)) {
      iVar5 = (int)*(short *)(puVar6 + 0x12);
      uVar7 = 0x1f800000;
      if ((iVar5 << 1 < 0x3e) && (-1 < iVar5)) {
        r0 = (SVECTOR *)(iVar5 * 0x10 + -0x7ff4bebc);
        resident_rot_matrix_yxz_80030778(puVar6 + 6,0x1f800000);
        gte_SetRotMatrix((MATRIX *)&DAT_1f800000);
        uVar2 = puVar6[2];
        uVar3 = puVar6[3];
        uVar4 = puVar6[4];
        gte_ldv0(r0);
        gte_rtv0();
        r1 = (VECTOR *)&DAT_1f800040;
        gte_stlvnl((VECTOR *)&DAT_1f800040);
        *(uint *)(uVar7 + 0x20) = *(int *)(uVar7 + 0x40) * 8 + uVar2;
        *(uint *)(uVar7 + 0x24) = *(int *)(uVar7 + 0x44) * 8 + uVar3;
        *(uint *)(uVar7 + 0x28) = *(int *)(uVar7 + 0x48) * 8 + uVar4;
        gte_ApplyRotMatrix(r0 + 1,r1);
        *(uint *)(uVar7 + 0x30) = *(int *)(uVar7 + 0x40) * 8 + uVar2;
        *(uint *)(uVar7 + 0x38) = *(int *)(uVar7 + 0x48) * 8 + uVar4;
        iVar5 = *(int *)((int)register0x00000070 + 0x2e0);
        *(uint *)(uVar7 + 0x34) = *(int *)(uVar7 + 0x44) * 8 + uVar3;
        if ((*(uint *)(iVar5 + 0xc) & 1) == (uVar8 & 1)) {
          uVar1 = resident_trail_b_push_8007cc6c((int)*(char *)(*(int *)((int)register0x00000070 + 0x53c) + uVar8 +
                                              iVar9 + 0x4228),uVar7 | 0x20);
          *(undefined *)(*(int *)((int)register0x00000070 + 0x53c) + uVar8 + iVar9 + 0x4228) = uVar1
          ;
        }
        else {
          iVar5 = (int)*(char *)(*(int *)((int)register0x00000070 + 0x53c) + uVar8 + iVar9 + 0x4228)
          ;
          if (-1 < iVar5) {
            resident_trail_b_replace_8007cdf8(iVar5,&DAT_1f800020);
          }
        }
      }
    }
    else {
      *(undefined *)(*(int *)((int)register0x00000070 + 0x53c) + uVar8 + iVar9 + 0x4228) = 0xff;
    }
    uVar8 = uVar8 + 1;
  } while ((int)uVar8 < 0x20);
  return;
}



/* 8007da1c */
/* upstream candidate. loop */


void resident_trails_reset_8007da1c(void)

{
  int iVar1;
  int iVar2;
  
  *puGp0000053c = 0;
  puGp0000053c[0x4849] = 0;
  iVar2 = 0;
  do {
    iVar1 = iVar2 + 1;
    *(undefined *)((int)puGp0000053c + iVar2 + 0x12104) = 0xff;
    iVar2 = iVar1;
  } while (iVar1 < 0x20);
  iVar2 = 0;
  do {
    iVar1 = iVar2 + 1;
    *(undefined *)((int)puGp0000053c + iVar2 + 0x1c228) = 0xff;
    iVar2 = iVar1;
  } while (iVar1 < 0x20);
  return;
}



/* 8007da98 */
/* upstream candidate. body: uGp0000053c = FUN_80027410(0x1c248); FUN_8007da1c(); return; */


void resident_trails_alloc_8007da98(void)

{
  uGp0000053c = resident_mem_alloc_80027410(0x1c248);
  resident_trails_reset_8007da1c();
  return;
}



/* 8007dac8 */
/* upstream candidate. Purpose unresolved */


void resident_sim_step7_8007dac8(void)

{
  resident_trails_sample_weapons_8007c9e8();
  resident_trails_age_weapons_8007bf30();
  resident_trails_sample_aircraft_8007d7e0();
  resident_trails_age_aircraft_8007ceb0();
  return;
}



/* 8007db00 */
/* upstream candidate. Purpose unresolved */


void resident_trails_draw_8007db00(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = resident_trails_draw_weapons_8007c00c();
  resident_trails_draw_aircraft_8007cfa4(param_1,uVar1);
  return;
}



/* 8007db30 */
/* upstream candidate. loop */


void resident_recorder_alloc_heap_8007db30(void)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  
  puGp00000544 = (undefined4 *)resident_mem_alloc_80027410(0x2054);
  *puGp00000544 = 0;
  puGp00000544[0x406] = 0;
  puGp00000544[0x613] = 0xffffffff;
  iVar1 = resident_heap_free_80027584();
  puGp00000544[0x814] = iVar1 + -0x8000;
  iVar1 = resident_mem_alloc_80027410();
  iVar2 = 0x3f;
  puVar3 = puGp00000544 + 0x1f8;
  puGp00000544[1] = iVar1;
  puGp00000544[2] = iVar1 + (puGp00000544[0x814] & 0xfffffffc) + -0x40;
  puGp00000544[4] = puGp00000544[1];
  puGp00000544[3] = puGp00000544[1];
  do {
    puVar3[6] = 0;
    iVar2 = iVar2 + -1;
    puVar3 = puVar3 + -8;
  } while (-1 < iVar2);
  return;
}



/* 8007dbc4 */
/* upstream candidate. Purpose unresolved */


void resident_recorder_attach_8007dbc4(int *param_1)

{
  int iVar1;
  
  iGp00000544 = *param_1;
  iVar1 = param_1[1];
  *(int *)(iGp00000544 + 4) = iVar1;
  *(undefined4 *)(iGp00000544 + 0x1018) = 0;
  *(undefined4 *)(iGp00000544 + 0x184c) = 0xffffffff;
  *(uint *)(iGp00000544 + 8) = iVar1 + (*(uint *)(iGp00000544 + 0x2050) & 0xfffffffc) + -0x40;
  if (-1 < *(int *)(iGp00000544 + 0x10)) {
    *(int *)(iGp00000544 + 0x10) = *(int *)(iGp00000544 + 4) + *(int *)(iGp00000544 + 0x10);
  }
  if ((~*(uint *)(iGp00000544 + 0xc) & 0x80000000) != 0) {
    *(uint *)(iGp00000544 + 0xc) = *(int *)(iGp00000544 + 4) + *(uint *)(iGp00000544 + 0xc);
  }
  return;
}



/* 8007dc3c */
/* upstream candidate. switch dispatch */


void resident_recorder_fold_state_8007dc3c(uint *param_1,int param_2)

{
  uint uVar1;
  uint *puVar2;
  
  switch(*param_1 >> 7 & 7) {
  case 0:
    *(undefined4 *)(iGp00000544 + 0x14) = 1;
    return;
  case 1:
    break;
  case 2:
    param_2 = param_2 + (*param_1 >> 5 & 0x7e0);
    *(undefined *)(param_2 + 4) = *(undefined *)((int)param_1 + 2);
    *(undefined *)(param_2 + 5) = *(undefined *)((int)param_1 + 3);
    return;
  case 3:
    *(ushort *)(param_2 + (*param_1 >> 5 & 0x7e0) + 6) = (ushort)(*param_1 >> 0x10) & 0x7fff;
    return;
  case 4:
    uVar1 = *param_1 >> 10 & 0x3f;
    if (uVar1 == 0) {
      uVar1 = 0xffffffff;
    }
    *(uint *)(iGp00000544 + 0x1840) = uVar1;
    *(undefined4 *)(iGp00000544 + 0x1830) = 0;
    *(undefined4 *)(iGp00000544 + 0x1834) = 0;
    *(undefined4 *)(iGp00000544 + 0x1838) = 0;
  default:
    return;
  }
  puVar2 = (uint *)(param_2 + (*param_1 >> 5 & 0x7e0));
  if ((*param_1 >> 0x10 & 1) == 0) {
    *puVar2 = *puVar2 & 0xfffebfff;
    return;
  }
  *puVar2 = *puVar2 | 0x14000;
  return;
}



/* 8007dc84 */
/* existing catalogue symbol. Purpose unresolved */


void switchD_8007dc6c::caseD_1(uint *param_1,int param_2)

{
  uint *puVar1;
  
  puVar1 = (uint *)(param_2 + (*param_1 >> 5 & 0x7e0));
  if ((*param_1 >> 0x10 & 1) != 0) {
    *puVar1 = *puVar1 | 0x14000;
    return;
  }
  *puVar1 = *puVar1 & 0xfffebfff;
  return;
}



/* 8007dcd4 */
/* existing catalogue symbol. Purpose unresolved */


void switchD_8007dc6c::caseD_2(uint *param_1,int param_2)

{
  param_2 = param_2 + (*param_1 >> 5 & 0x7e0);
  *(undefined *)(param_2 + 4) = *(undefined *)((int)param_1 + 2);
  *(undefined *)(param_2 + 5) = *(undefined *)((int)param_1 + 3);
  return;
}



/* 8007dcf8 */
/* existing catalogue symbol. body: *(ushort *)(param_2 + (*param_1 >> 5 & 0x7e0) + 6) = (ushort)(*param_1 >> 0x10) & 0x7fff; return; */


void switchD_8007dc6c::caseD_3(uint *param_1,int param_2)

{
  *(ushort *)(param_2 + (*param_1 >> 5 & 0x7e0) + 6) = (ushort)(*param_1 >> 0x10) & 0x7fff;
  return;
}



/* 8007dd1c */
/* existing catalogue symbol. Purpose unresolved */


void switchD_8007dc6c::caseD_4(uint *param_1)

{
  uint uVar1;
  
  uVar1 = *param_1 >> 10 & 0x3f;
  if (uVar1 == 0) {
    uVar1 = 0xffffffff;
  }
  *(uint *)(iGp00000544 + 0x1840) = uVar1;
  *(undefined4 *)(iGp00000544 + 0x1830) = 0;
  *(undefined4 *)(iGp00000544 + 0x1834) = 0;
  *(undefined4 *)(iGp00000544 + 0x1838) = 0;
  return;
}



/* 8007dd58 */
/* upstream candidate. Purpose unresolved */


void resident_recorder_fold_move_8007dd58(uint *param_1,int param_2)

{
  if ((*param_1 >> 7 & 3) == 0) {
    param_2 = param_2 + (*param_1 >> 4 & 0x7e0);
    *(int *)(param_2 + 8) = ((int)param_1[1] >> 0xc) << 0xc;
    *(int *)(param_2 + 0xc) = ((int)param_1[2] >> 0xc) << 0xc;
    *(int *)(param_2 + 0x10) = ((int)param_1[3] >> 0xc) << 0xc;
    *(short *)(param_2 + 0x18) = (short)((int)(param_1[1] << 0x14) >> 0x12);
    *(short *)(param_2 + 0x1a) = (short)((int)(param_1[2] << 0x14) >> 0x12);
    *(short *)(param_2 + 0x1c) = (short)((int)(param_1[3] << 0x14) >> 0x12);
  }
  return;
}



/* 8007ddf4 */
/* upstream candidate. Purpose unresolved */


uint resident_recorder_fold_8007ddf4(uint *param_1)

{
  uint uVar1;
  
  uVar1 = *param_1 >> 4 & 7;
  if (uVar1 == 0) {
    resident_recorder_fold_state_8007dc3c(param_1,iGp00000544 + 0x18);
  }
  else if (uVar1 == 1) {
    resident_recorder_fold_move_8007dd58(param_1);
  }
  return *param_1 & 0xf;
}



/* 8007ddf8 */
/* unresolved. Purpose unresolved */


uint resident_entry_8007ddf8(uint *param_1)

{
  int in_v1;
  uint uVar1;
  
  uVar1 = *param_1 >> 4 & 7;
  if (uVar1 == 0) {
    resident_recorder_fold_state_8007dc3c(param_1,in_v1 + 0x18);
  }
  else if (uVar1 == 1) {
    resident_recorder_fold_move_8007dd58(param_1);
  }
  return *param_1 & 0xf;
}



/* 8007de64 */
/* upstream candidate. loop */


void resident_recorder_drop_8007de64(int param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  
  piVar2 = (int *)piGp00000544[4];
  iVar4 = piGp00000544[2];
  iVar3 = 0;
  if (0 < param_1) {
    do {
      if (*piVar2 == 1) {
        *piGp00000544 = *piGp00000544 + -1;
      }
      iVar1 = resident_recorder_fold_8007ddf4(piVar2);
      piVar2 = piVar2 + iVar1;
      iVar3 = iVar3 + iVar1;
      if (iVar4 <= (int)piVar2) {
        piVar2 = (int *)piGp00000544[1];
      }
    } while (iVar3 < param_1);
  }
  piGp00000544[4] = (int)piVar2;
  return;
}



/* 8007de68 */
/* unresolved. loop */


void resident_entry_8007de68(int param_1)

{
  int in_v0;
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  
  piVar2 = *(int **)(in_v0 + 0x10);
  iVar4 = *(int *)(in_v0 + 8);
  iVar3 = 0;
  if (0 < param_1) {
    do {
      if (*piVar2 == 1) {
        *piGp00000544 = *piGp00000544 + -1;
      }
      iVar1 = resident_recorder_fold_8007ddf4(piVar2);
      piVar2 = piVar2 + iVar1;
      iVar3 = iVar3 + iVar1;
      if (iVar4 <= (int)piVar2) {
        piVar2 = (int *)piGp00000544[1];
      }
    } while (iVar3 < param_1);
  }
  piGp00000544[4] = (int)piVar2;
  return;
}



/* 8007df28 */
/* upstream candidate. Purpose unresolved */


int resident_recorder_alloc_8007df28(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = piGp00000544[3];
  iVar2 = iVar3 + param_1 * 4;
  iVar1 = piGp00000544[4];
  if (iVar2 < piGp00000544[2]) {
    if (((iVar1 < iVar3) || (iVar2 < iVar1)) || (*piGp00000544 == 0)) goto LAB_8007dfa0;
  }
  else {
    iVar2 = piGp00000544[1];
    if ((iVar1 < iVar3) && (iVar2 < iVar1)) goto LAB_8007dfa0;
  }
  resident_recorder_drop_8007de64();
LAB_8007dfa0:
  piGp00000544[3] = iVar2;
  return iVar3;
}



/* 8007dfc4 */
/* upstream candidate. switch dispatch */


void resident_record_word_8007dfc4(uint param_1,uint param_2,uint param_3,undefined param_4)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  
  puVar1 = (uint *)resident_recorder_alloc_8007df28(1);
  switch(param_1) {
  case 0:
    *puVar1 = 1;
    break;
  case 1:
    *puVar1 = (param_1 & 7) << 7 | 1 | (param_2 & 0x3f) << 10 | (param_3 & 1) << 0x10;
    break;
  case 2:
    *puVar1 = *puVar1 & 0xffff0000 | 1 | (param_1 & 7) << 7 | (param_2 & 0x3f) << 10;
    *(char *)((int)puVar1 + 2) = (char)param_3;
    *(undefined *)((int)puVar1 + 3) = param_4;
    break;
  case 3:
    *puVar1 = (param_1 & 7) << 7 | 1 | (param_2 & 0x3f) << 10 | (param_3 & 0x7fff) << 0x10;
    break;
  case 4:
    uVar2 = *puVar1;
    uVar3 = (param_1 & 7) << 7;
    *puVar1 = uVar2 & 0xfffffc00 | 1 | uVar3;
    if ((int)param_2 < 0) {
      param_2 = 0;
    }
    *puVar1 = uVar2 & 0xffff0000 | 1 | uVar3 | (param_2 & 0x3f) << 10;
    *(undefined2 *)((int)puVar1 + 2) = 0;
  }
  return;
}



/* 8007e1cc */
/* upstream candidate. Purpose unresolved */


void resident_record_move_8007e1cc(int param_1,uint param_2,int *param_3)

{
  ushort uVar1;
  ushort uVar2;
  uint *puVar3;
  int iVar4;
  int iVar5;
  
  puVar3 = (uint *)resident_recorder_alloc_8007df28(4);
  if (param_1 == 0) {
    *puVar3 = *puVar3 & 0xffff8000 | 0x14 | (param_2 & 0x3f) << 9;
    uVar1 = *(ushort *)((int)param_3 + 0x12);
    uVar2 = *(ushort *)(param_3 + 5);
    iVar4 = param_3[1];
    iVar5 = param_3[2];
    puVar3[1] = *(ushort *)(param_3 + 4) >> 2 & 0xfff | (*param_3 >> 0xc) << 0xc;
    puVar3[2] = uVar1 >> 2 & 0xfff | (iVar4 >> 0xc) << 0xc;
    puVar3[3] = uVar2 >> 2 & 0xfff | (iVar5 >> 0xc) << 0xc;
  }
  return;
}



/* 8007e2b0 */
/* upstream candidate. Purpose unresolved */


void resident_record_weapon_kind_8007e2b0(int param_1,uint param_2,int *param_3,int *param_4,uint param_5)

{
  ushort uVar1;
  ushort uVar2;
  uint *puVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  
  if (param_1 == 1) {
    puVar3 = (uint *)resident_recorder_alloc_8007df28(1);
    uVar5 = *puVar3 & 0xfffffe00 | 0xa1;
  }
  else {
    if (param_1 < 2) {
      if (param_1 != 0) {
        return;
      }
      puVar3 = (uint *)resident_recorder_alloc_8007df28(6);
      puVar3[5] = param_5;
      *puVar3 = *puVar3 & 0xffff0000 | 0x26 | (param_2 & 0x7f) << 9;
      iVar6 = param_4[2];
      iVar4 = param_4[1];
      *(short *)((int)puVar3 + 2) = (short)(*param_4 >> 6);
      *(short *)((int)puVar3 + 6) = (short)(iVar6 >> 6);
      *(short *)(puVar3 + 1) = (short)(iVar4 >> 6);
      iVar6 = param_3[1];
      iVar4 = param_3[2];
      uVar1 = *(ushort *)((int)param_3 + 0x12);
      uVar2 = *(ushort *)(param_3 + 5);
      puVar3[2] = *(ushort *)(param_3 + 4) >> 2 & 0xfff | (*param_3 >> 0xc) << 0xc;
      puVar3[3] = uVar1 >> 2 & 0xfff | (iVar6 >> 0xc) << 0xc;
      puVar3[4] = uVar2 >> 2 & 0xfff | (iVar4 >> 0xc) << 0xc;
      return;
    }
    if (param_1 == 2) {
      puVar3 = (uint *)resident_recorder_alloc_8007df28(4);
      *puVar3 = *puVar3 & 0xffff0000 | 0x124 | (param_2 & 0x7f) << 9;
      *(short *)((int)puVar3 + 2) = (short)param_3;
      uVar1 = *(ushort *)((int)param_4 + 0x12);
      uVar2 = *(ushort *)(param_4 + 5);
      iVar4 = param_4[1];
      iVar6 = param_4[2];
      puVar3[1] = *(ushort *)(param_4 + 4) >> 2 & 0xfff | (*param_4 >> 0xc) << 0xc;
      puVar3[2] = uVar1 >> 2 & 0xfff | (iVar4 >> 0xc) << 0xc;
      puVar3[3] = uVar2 >> 2 & 0xfff | (iVar6 >> 0xc) << 0xc;
      return;
    }
    if (param_1 != 3) {
      return;
    }
    puVar3 = (uint *)resident_recorder_alloc_8007df28(1);
    uVar5 = *puVar3 & 0xffffff80 | 0x1a1;
  }
  *puVar3 = uVar5 & 0xffff01ff | (param_2 & 0x7f) << 9;
  return;
}



/* 8007e530 */
/* upstream candidate. Purpose unresolved */


void resident_record_tile_change_8007e530(undefined param_1,undefined param_2,int param_3,uint param_4)

{
  uint *puVar1;
  
  puVar1 = (uint *)resident_recorder_alloc_8007df28(2);
  *(undefined *)(puVar1 + 1) = param_1;
  *(undefined *)((int)puVar1 + 5) = param_2;
  *puVar1 = *puVar1 & 0x3f80 | 0x42 | (param_4 & 0x1ff) << 0xe | param_3 << 0x17;
  return;
}



/* 8007e5bc */
/* upstream candidate. Purpose unresolved */


byte resident_entity_changes_8007e5bc(uint *param_1,uint *param_2)

{
  byte bVar1;
  
  bVar1 = ((*param_2 ^ *param_1) & 0x14000) != 0;
  if (*(short *)(param_1 + 1) != *(short *)(param_2 + 1)) {
    bVar1 = bVar1 | 4;
  }
  if (((*(byte *)((int)param_2 + 5) & 4) != 0) &&
     (*(short *)((int)param_1 + 6) != *(short *)((int)param_2 + 6))) {
    bVar1 = bVar1 | 8;
  }
  if ((int)param_1[2] >> 0xc != (int)param_2[2] >> 0xc) {
    bVar1 = bVar1 | 0x10;
  }
  if ((int)param_1[3] >> 0xc != (int)param_2[3] >> 0xc) {
    bVar1 = bVar1 | 0x10;
  }
  if ((int)param_1[4] >> 0xc != (int)param_2[4] >> 0xc) {
    bVar1 = bVar1 | 0x10;
  }
  if ((int)((uint)*(ushort *)(param_1 + 6) << 0x10) >> 0x12 !=
      (int)((uint)*(ushort *)(param_2 + 6) << 0x10) >> 0x12) {
    bVar1 = bVar1 | 0x10;
  }
  if ((int)((uint)*(ushort *)((int)param_1 + 0x1a) << 0x10) >> 0x12 !=
      (int)((uint)*(ushort *)((int)param_2 + 0x1a) << 0x10) >> 0x12) {
    bVar1 = bVar1 | 0x10;
  }
  if ((int)((uint)*(ushort *)(param_1 + 7) << 0x10) >> 0x12 !=
      (int)((uint)*(ushort *)(param_2 + 7) << 0x10) >> 0x12) {
    bVar1 = bVar1 | 0x10;
  }
  return bVar1;
}



/* 8007e6d8 */
/* upstream candidate. Purpose unresolved */


void resident_record_remember_8007e6d8(uint *param_1,uint *param_2)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = *param_1;
  if ((~uVar2 & 0x4000) != 0) {
    *param_2 = uVar2;
    return;
  }
  uVar1 = param_1[1];
  *param_2 = uVar2;
  param_2[1] = uVar1;
  uVar1 = param_1[3];
  uVar2 = param_1[4];
  param_2[2] = param_1[2];
  param_2[3] = uVar1;
  param_2[4] = uVar2;
  return;
}



/* 8007e720 */
/* upstream candidate. loop */


void resident_record_entities_8007e720(void)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  uint *puVar4;
  int iVar5;
  
  uVar3 = 0;
  iVar5 = 0x818;
  do {
    uVar1 = 0;
    puVar2 = *(uint **)(uVar3 * 4 + iGp000002e8);
    puVar4 = (uint *)(iGp00000544 + iVar5);
    if (uVar3 == (*(uint *)(iGp00000544 + 0x184c) & 0x3f)) {
      uVar1 = ~*(uint *)(iGp00000544 + 0x184c) >> 0x1f;
    }
    if ((((*puVar4 & 0x14000) == 0x14000) || ((*puVar2 & 0x14000) == 0x14000)) || (uVar1 != 0)) {
      uVar1 = resident_entity_changes_8007e5bc(puVar4,puVar2);
      if (((~*puVar2 & 0x2000) == 0) || ((~uVar1 & 1) == 0)) {
        if ((uVar1 & 1) != 0) {
          resident_record_word_8007dfc4(1,uVar3,(*puVar2 & 0x14000) == 0x14000,0);
        }
        if ((uVar1 & 4) != 0) {
          resident_record_word_8007dfc4(2,uVar3,*(undefined *)(puVar2 + 1),*(undefined *)((int)puVar2 + 5));
        }
        if ((uVar1 & 8) != 0) {
          resident_record_word_8007dfc4(3,uVar3,(int)*(short *)((int)puVar2 + 6),0);
        }
        if ((uVar1 & 0x10) != 0) {
          resident_record_move_8007e1cc(0,uVar3,puVar2 + 2);
        }
        goto LAB_8007e850;
      }
    }
    else {
LAB_8007e850:
      resident_record_remember_8007e6d8(puVar2,puVar4);
    }
    uVar3 = uVar3 + 1;
    iVar5 = iVar5 + 0x20;
    if (0x3f < (int)uVar3) {
      return;
    }
  } while( true );
}



/* 8007e890 */
/* upstream candidate. body: *(undefined4 *)(iGp00000544 + 0x184c) = param_1; FUN_8007dfc4(4,param_1,0,0); return; */


void resident_record_view_subject_8007e890(undefined4 param_1)

{
  *(undefined4 *)(iGp00000544 + 0x184c) = param_1;
  resident_record_word_8007dfc4(4,param_1,0,0);
  return;
}



/* 8007e8c4 */
/* unresolved. body: FUN_8007e2b0(0,param_1,param_2,param_3,param_4); return; */


void resident_entry_8007e8c4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  resident_record_weapon_kind_8007e2b0(0,param_1,param_2,param_3,param_4);
  return;
}



/* 8007e900 */
/* unresolved. body: FUN_8007e2b0(1,param_1,0,0,0); return; */


void resident_entry_8007e900(undefined4 param_1)

{
  resident_record_weapon_kind_8007e2b0(1,param_1,0,0,0);
  return;
}



/* 8007e930 */
/* unresolved. body: FUN_8007e2b0(2,param_1,param_2,param_3,0); return; */


void resident_entry_8007e930(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  resident_record_weapon_kind_8007e2b0(2,param_1,param_2,param_3,0);
  return;
}



/* 8007e968 */
/* unresolved. body: FUN_8007e2b0(3,param_1,0,0,0); return; */


void resident_entry_8007e968(undefined4 param_1)

{
  resident_record_weapon_kind_8007e2b0(3,param_1,0,0,0);
  return;
}



/* 8007e998 */
/* upstream candidate. Purpose unresolved */


void resident_replay_weapon_8007e998(uint *param_1)

{
  uint uVar1;
  uint uVar2;
  int local_48;
  int local_44;
  int local_40;
  short local_38;
  short local_36;
  short local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_20;
  int local_1c;
  int local_18;
  short local_10;
  short local_e;
  short local_c;
  
  uVar2 = *param_1;
  uVar1 = uVar2 >> 7 & 3;
  if (uVar1 == 1) {
    resident_bullet_replay_kill_8006c99c(uVar2 >> 9 & 0x7f);
  }
  else if (uVar1 < 2) {
    if (uVar1 == 0) {
      local_30 = (int)*(short *)((int)param_1 + 2) << 6;
      local_2c = (int)*(short *)(param_1 + 1) << 6;
      local_28 = (int)*(short *)((int)param_1 + 6) << 6;
      local_48 = ((int)param_1[2] >> 0xc) << 0xc;
      local_44 = ((int)param_1[3] >> 0xc) << 0xc;
      local_40 = ((int)param_1[4] >> 0xc) << 0xc;
      local_34 = (short)((int)(param_1[4] << 0x14) >> 0x12);
      local_38 = (short)((int)(param_1[2] << 0x14) >> 0x12);
      local_36 = (short)((int)(param_1[3] << 0x14) >> 0x12);
      resident_bullet_replay_spawn_8006c760(*param_1 >> 9 & 0x7f,&local_48,&local_30,param_1[5]);
    }
  }
  else if (uVar1 == 2) {
    local_20 = ((int)param_1[1] >> 0xc) << 0xc;
    local_1c = ((int)param_1[2] >> 0xc) << 0xc;
    local_18 = ((int)param_1[3] >> 0xc) << 0xc;
    local_10 = (short)((int)(param_1[1] << 0x14) >> 0x12);
    local_e = (short)((int)(param_1[2] << 0x14) >> 0x12);
    local_c = (short)((int)(param_1[3] << 0x14) >> 0x12);
    resident_missile_replay_show_8006c6b8(*param_1 >> 9 & 0x7f,*(undefined2 *)((int)param_1 + 2),&local_20);
  }
  else if (uVar1 == 3) {
    resident_missile_replay_hide_8006c740(uVar2 >> 9 & 0x7f);
  }
  return;
}



/* 8007eb30 */
/* upstream candidate. body: FUN_8007e530(); return; */


/* Possible op_vnew.obj/__builtin_vec_new
   Possible op_vdel.obj/__builtin_vec_delete */

void resident_record_tile_8007eb30(void)

{
  resident_record_tile_change_8007e530();
  return;
}



/* 8007eb50 */
/* upstream candidate. body: FUN_8005e460(*(undefined *)(param_1 + 1),*(undefined *)((int)param_1 + 5),*param_1 >> 0x17); return; */


void resident_tile_redo_8007eb50(uint *param_1)

{
  resident_tile_set_8005e460(*(undefined *)(param_1 + 1),*(undefined *)((int)param_1 + 5),*param_1 >> 0x17);
  return;
}



/* 8007eb80 */
/* upstream candidate. body: FUN_8005e460(*(undefined *)(param_1 + 1),*(undefined *)((int)param_1 + 5),*param_1 >> 0xe & 0x1ff) ; return; */


void resident_tile_undo_8007eb80(uint *param_1)

{
  resident_tile_set_8005e460(*(undefined *)(param_1 + 1),*(undefined *)((int)param_1 + 5),*param_1 >> 0xe & 0x1ff)
  ;
  return;
}



/* 8007ebb4 */
/* upstream candidate. Purpose unresolved */


uint * resident_replay_tile_record_8007ebb4(uint *param_1,undefined4 *param_2,int param_3)

{
  uint uVar1;
  
  *param_2 = 0;
  uVar1 = *param_1 >> 4 & 7;
  if (uVar1 == 0) {
    if ((*param_1 >> 7 & 7) == 0) {
      *param_2 = 1;
    }
  }
  else if (uVar1 == 4) {
    if (param_3 == 0) {
      resident_tile_undo_8007eb80(param_1);
    }
    else {
      resident_tile_redo_8007eb50(param_1);
    }
  }
  return param_1 + (*param_1 & 0xf);
}



/* 8007ec54 */
/* upstream candidate. loop */


void resident_replay_tiles_8007ec54(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int aiStack_18 [2];
  
  iVar1 = piGp00000544[4];
  iVar2 = 0;
  if (0 < *piGp00000544) {
    do {
      aiStack_18[0] = 0;
      do {
        if (piGp00000544[2] <= iVar1) {
          iVar1 = piGp00000544[1];
        }
        iVar1 = resident_replay_tile_record_8007ebb4(iVar1,aiStack_18,param_1);
      } while (aiStack_18[0] == 0);
      iVar2 = iVar2 + 1;
    } while (iVar2 < *piGp00000544);
  }
  return;
}



/* 8007ec58 */
/* unresolved. loop */


void resident_entry_8007ec58(undefined4 param_1)

{
  int *in_v0;
  int iVar1;
  int iVar2;
  int local_18 [2];
  
  iVar1 = in_v0[4];
  iVar2 = 0;
  if (0 < *in_v0) {
    do {
      local_18[0] = 0;
      do {
        if (piGp00000544[2] <= iVar1) {
          iVar1 = piGp00000544[1];
        }
        iVar1 = resident_replay_tile_record_8007ebb4(iVar1,local_18,param_1);
      } while (local_18[0] == 0);
      iVar2 = iVar2 + 1;
    } while (iVar2 < *piGp00000544);
  }
  return;
}



/* 8007ece8 */
/* upstream candidate. Purpose unresolved */


void resident_record_effect_8007ece8(undefined param_1,int *param_2)

{
  uint *puVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  puVar1 = (uint *)resident_recorder_alloc_8007df28(3);
  uVar2 = *puVar1;
  *(undefined *)(puVar1 + 1) = param_1;
  *puVar1 = uVar2 & 0xfffffe00 | 0x33;
  iVar4 = param_2[1];
  iVar3 = param_2[2];
  *puVar1 = uVar2 & 0xe00 | 0x33 | (*param_2 >> 0xc) << 0xc;
  puVar1[1] = puVar1[1] & 0xfff | (iVar4 >> 0xc) << 0xc;
  puVar1[2] = puVar1[2] & 0xfff | (iVar3 >> 0xc) << 0xc;
  return;
}



/* 8007ed9c */
/* unresolved. Purpose unresolved */


void resident_entry_8007ed9c(undefined param_1,uint *param_2,int *param_3)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  
  puVar1 = (uint *)resident_recorder_alloc_8007df28(4);
  *puVar1 = *puVar1 & 0xfffffe00 | 0x34;
  *(undefined *)((int)puVar1 + 3) = param_1;
  uVar2 = *param_2;
  uVar3 = param_2[1];
  uVar5 = param_2[2];
  puVar1[1] = puVar1[1] & 0xfff00000 | uVar2 >> 0xc;
  puVar1[3] = puVar1[3] & 0xfff00000 | uVar5 >> 0xc;
  puVar1[2] = puVar1[2] & 0xfff00000 | uVar3 >> 0xc;
  iVar4 = param_3[1];
  iVar6 = param_3[2];
  puVar1[1] = uVar2 >> 0xc | (*param_3 >> 0xc) << 0x14;
  puVar1[2] = uVar3 >> 0xc | (iVar4 >> 0xc) << 0x14;
  puVar1[3] = puVar1[3] & 0xfffff | (iVar6 >> 0xc) << 0x14;
  return;
}



/* 8007eeac */
/* unresolved. Purpose unresolved */


void resident_entry_8007eeac(undefined param_1,uint *param_2,int *param_3)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  
  puVar1 = (uint *)resident_recorder_alloc_8007df28(5);
  *puVar1 = *puVar1 & 0xfffffe00 | 0x35;
  *(undefined *)((int)puVar1 + 3) = param_1;
  uVar2 = *param_2;
  uVar3 = param_2[1];
  uVar5 = param_2[2];
  puVar1[1] = puVar1[1] & 0xfff00000 | uVar2 >> 0xc;
  puVar1[3] = puVar1[3] & 0xfff00000 | uVar5 >> 0xc;
  puVar1[2] = puVar1[2] & 0xfff00000 | uVar3 >> 0xc;
  iVar4 = param_3[1];
  iVar6 = param_3[2];
  puVar1[1] = uVar2 >> 0xc | (*param_3 >> 0xc) << 0x14;
  puVar1[2] = uVar3 >> 0xc | (iVar4 >> 0xc) << 0x14;
  puVar1[3] = puVar1[3] & 0xfffff | (iVar6 >> 0xc) << 0x14;
  return;
}



/* 8007efbc */
/* upstream candidate. Purpose unresolved */


void resident_record_gun_flash_8007efbc(uint param_1,uint param_2)

{
  uint *puVar1;
  
  puVar1 = (uint *)resident_recorder_alloc_8007df28(1);
  *puVar1 = *puVar1 & 0xe0000000 | 0x31 | (param_1 & 0xff) << 9 | (param_2 & 0xfff) << 0x11;
  return;
}



/* 8007f048 */
/* upstream candidate. Purpose unresolved */


void resident_replay_effect_8007f048(uint *param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = *param_1;
  uVar1 = uVar2 & 0xf;
  if (uVar1 == 3) {
    resident_replay_effect_at_8007f9e8(*(undefined *)(param_1 + 1));
  }
  else if (uVar1 < 4) {
    if (uVar1 == 1) {
      resident_replay_gun_flash_8007f9cc(uVar2 >> 9 & 0xff,uVar2 >> 0x11 & 0xfff);
    }
  }
  else if (uVar1 == 4) {
    resident_replay_effect_moving_8007fb24(*(undefined *)((int)param_1 + 3));
  }
  else if (uVar1 == 5) {
    resident_replay_effect_param_8007fca0(*(undefined *)((int)param_1 + 3));
  }
  return;
}



/* 8007f0f8 */
/* upstream candidate. loop */


void resident_record_tick_8007f0f8(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar4 = 0;
  if (*piGp00000544 == 0) {
    iVar6 = 0x818;
    iVar5 = 0x18;
    piGp00000544[4] = piGp00000544[1];
    piGp00000544[3] = piGp00000544[1];
    do {
      iVar1 = iVar4 * 4;
      iVar4 = iVar4 + 1;
      iVar2 = (int)piGp00000544 + iVar5;
      uVar3 = *(undefined4 *)(iVar1 + iGp000002e8);
      iVar5 = iVar5 + 0x20;
      resident_word_copy_8002759c(iVar2,uVar3,8);
      resident_word_copy_8002759c((int)piGp00000544 + iVar6,uVar3,8);
      iVar6 = iVar6 + 0x20;
    } while (iVar4 < 0x40);
  }
  resident_record_entities_8007e720();
  resident_record_word_8007dfc4(0,0,0,0);
  *piGp00000544 = *piGp00000544 + 1;
  return;
}



/* 8007f0fc */
/* unresolved. loop */


void resident_entry_8007f0fc(void)

{
  int iVar1;
  int *in_v1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar4 = 0;
  if (*in_v1 == 0) {
    iVar6 = 0x818;
    iVar5 = 0x18;
    in_v1[4] = in_v1[1];
    in_v1[3] = in_v1[1];
    do {
      iVar1 = iVar4 * 4;
      iVar4 = iVar4 + 1;
      iVar2 = (int)piGp00000544 + iVar5;
      uVar3 = *(undefined4 *)(iVar1 + iGp000002e8);
      iVar5 = iVar5 + 0x20;
      resident_word_copy_8002759c(iVar2,uVar3,8);
      resident_word_copy_8002759c((int)piGp00000544 + iVar6,uVar3,8);
      iVar6 = iVar6 + 0x20;
    } while (iVar4 < 0x40);
  }
  resident_record_entities_8007e720();
  resident_record_word_8007dfc4(0,0,0,0);
  *piGp00000544 = *piGp00000544 + 1;
  return;
}



/* 8007f1d4 */
/* upstream candidate. switch dispatch */


uint * resident_replay_record_8007f1d4(uint *param_1)

{
  switch(*param_1 >> 4 & 7) {
  case 0:
    resident_recorder_fold_state_8007dc3c(param_1);
    break;
  case 1:
    resident_recorder_fold_move_8007dd58(param_1);
    break;
  case 2:
    resident_replay_weapon_8007e998(param_1);
    break;
  case 3:
    resident_replay_effect_8007f048(param_1);
    break;
  case 4:
    resident_tile_redo_8007eb50(param_1,iGp00000544 + 0x1020);
  }
  return param_1 + (*param_1 & 0xf);
}



/* 8007f1d8 */
/* unresolved. switch dispatch */


uint * resident_entry_8007f1d8(uint *param_1)

{
  int in_v0;
  
  switch(*param_1 >> 4 & 7) {
  case 0:
    resident_recorder_fold_state_8007dc3c(param_1);
    break;
  case 1:
    resident_recorder_fold_move_8007dd58(param_1);
    break;
  case 2:
    resident_replay_weapon_8007e998(param_1);
    break;
  case 3:
    resident_replay_effect_8007f048(param_1);
    break;
  case 4:
    resident_tile_redo_8007eb50(param_1,in_v0 + 0x1020);
  }
  return param_1 + (*param_1 & 0xf);
}



/* 8007f298 */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl, memset */


void resident_replay_rewind_8007f298(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined *puVar5;
  undefined auStack_48 [16];
  uchar auStack_38 [4];
  undefined2 local_34;
  MATRIX MStack_30;
  
  puVar5 = auStack_48;
  *(undefined4 *)(iGp00000544 + 0x1018) = 0;
  *(undefined4 *)(iGp00000544 + 0x1840) = 0xffffffff;
  *(undefined4 *)(iGp00000544 + 0x1844) = 0xffffffff;
  *(undefined4 *)(iGp00000544 + 0x1848) = 0;
  *(undefined4 *)(iGp00000544 + 0x101c) = *(undefined4 *)(iGp00000544 + 0x10);
  memset(auStack_38,'\0',8);
  local_34 = 0x4800;
  resident_rot_matrix_yxz_80030778(iGp00000544 + 0x1038,&MStack_30);
  gte_SetRotMatrix(&MStack_30);
  gte_ldv0((SVECTOR *)(puVar5 + 0x10));
  gte_rtv0();
  gte_stlvnl((VECTOR *)(*(int *)((int)register0x00000070 + 0x544) + 0x1820));
  iVar2 = 0;
  iVar1 = *(int *)((int)register0x00000070 + 0x544);
  iVar4 = 0x18;
  iVar3 = 0x1020;
  *(undefined4 *)(iVar1 + 0x1830) = 0;
  *(undefined4 *)(iVar1 + 0x1834) = 0;
  *(undefined4 *)(iVar1 + 0x1838) = 0;
  *(int *)(iVar1 + 0x1820) = *(int *)(iVar1 + 0x1820) << 3;
  *(int *)(iVar1 + 0x1828) = *(int *)(iVar1 + 0x1828) << 3;
  *(int *)(iVar1 + 0x1824) = *(int *)(iVar1 + 0x1824) << 3;
  resident_effects_reset_800849ec();
  resident_trails_reset_8007da1c();
  resident_weapons_reset_8006c530();
  do {
    iVar2 = iVar2 + 1;
    resident_word_copy_8002759c(*(int *)((int)register0x00000070 + 0x544) + iVar3,
                 *(int *)((int)register0x00000070 + 0x544) + iVar4,8);
    iVar4 = iVar4 + 0x20;
    iVar3 = iVar3 + 0x20;
  } while (iVar2 < 0x40);
  iVar1 = 0;
  iVar2 = 0x18;
  do {
    iVar3 = iVar1 * 4;
    iVar1 = iVar1 + 1;
    iVar4 = *(int *)((int)register0x00000070 + 0x544) + iVar2;
    iVar2 = iVar2 + 0x20;
    resident_word_copy_8002759c(*(undefined4 *)(iVar3 + *(int *)((int)register0x00000070 + 0x2e8)),iVar4,8);
  } while (iVar1 < 0x40);
  resident_view_replay_origin_800796b8(**(int **)((int)register0x00000070 + 0x2e8) + 8,
               *(int *)((int)register0x00000070 + 0x544) + 0x1820);
  resident_view_replay_subject_80079730(0,0,0);
  return;
}



/* 8007f448 */
/* upstream candidate. loop */


void resident_replay_begin_8007f448(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  int iVar5;
  
  resident_rumble_clear_8002937c();
  *puGp000002ec = *puGp000002ec | 0x10000000;
  if (*(char *)((int)puGp000002ec + 0x3a5) == '\0') {
    psVar4 = (short *)&DAT_800b4334;
  }
  else {
    iVar1 = resident_demo_stream_80056964((int)*(short *)(puGp000002ec + 0xe3));
    psVar4 = (short *)(&PTR_DAT_800b2334)[iVar1];
    iVar1 = resident_kcd_stream_on_this_disc_8002cb58((int)*psVar4);
    if (iVar1 == 0) {
      psVar4 = (short *)(&DAT_800b4334 +
                        ((((int)*(short *)(puGp000002ec + 0xe3) % 6) * 0x10000 >> 0x10) + 1) * 0xc);
    }
  }
  resident_cd_request_stream_8002c8d8(psVar4,0,0);
  iVar1 = 0;
  resident_weapons_reset_8006c530();
  iVar5 = 0x1850;
  resident_view_replay_80079680();
  do {
    iVar2 = iVar1 * 4;
    iVar1 = iVar1 + 1;
    iVar3 = iGp00000544 + iVar5;
    iVar5 = iVar5 + 0x20;
    resident_word_copy_8002759c(iVar3,*(undefined4 *)(iVar2 + iGp000002e8),8);
  } while (iVar1 < 0x40);
  resident_replay_rewind_8007f298();
  resident_replay_tiles_8007ec54(0);
  *puGp000002e0 = *puGp000002e0 & 0xefffffff;
  resident_request_exit_80032f18(0x100,puGp000002e0[2]);
  return;
}



/* 8007f5b4 */
/* upstream candidate. loop */


undefined4 resident_replay_step_8007f5b4(void)

{
  short sVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  if (piGp00000544[0x406] < *piGp00000544) {
    iVar8 = piGp00000544[0x610];
    iVar3 = piGp00000544[0x407];
    piGp00000544[0x406] = piGp00000544[0x406] + 1;
    piGp00000544[5] = 0;
    do {
      if (piGp00000544[2] <= iVar3) {
        iVar3 = piGp00000544[1];
      }
      iVar3 = resident_replay_record_8007f1d4(iVar3);
    } while (piGp00000544[5] == 0);
    piGp00000544[0x407] = iVar3;
    if ((iVar8 != piGp00000544[0x610]) && (piGp00000544[0x612] = 0x96, iVar8 == -1)) {
      piGp00000544[0x611] = piGp00000544[0x610];
    }
    if (piGp00000544[0x612] == 0) {
      piGp00000544[0x611] = piGp00000544[0x610];
    }
    else {
      piGp00000544[0x612] = piGp00000544[0x612] + -1;
    }
    iVar8 = *piGp000002e8;
    iVar6 = *(int *)(iVar8 + 0xc);
    iVar4 = *(int *)(iVar8 + 0x10);
    iVar3 = piGp00000544[0x611];
    piGp00000544[0x608] = piGp00000544[0x40a] - *(int *)(iVar8 + 8);
    piGp00000544[0x609] = piGp00000544[0x40b] - iVar6;
    piGp00000544[0x60a] = piGp00000544[0x40c] - iVar4;
    if (-1 < iVar3) {
      iVar6 = piGp000002e8[iVar3];
      iVar7 = *(int *)(iVar6 + 0xc);
      iVar5 = *(int *)(iVar6 + 0x10);
      iVar4 = piGp00000544[iVar3 * 8 + 0x40c];
      iVar8 = piGp00000544[iVar3 * 8 + 0x40b];
      piGp00000544[0x60c] = piGp00000544[iVar3 * 8 + 0x40a] - *(int *)(iVar6 + 8);
      piGp00000544[0x60e] = iVar4 - iVar5;
      piGp00000544[0x60d] = iVar8 - iVar7;
    }
    iVar8 = 0x1020;
    iVar3 = 0;
    do {
      iVar6 = iVar3 + 1;
      iVar4 = (int)piGp00000544 + iVar8;
      iVar8 = iVar8 + 0x20;
      resident_word_copy_8002759c(piGp000002e8[iVar3],iVar4,8);
      iVar3 = iVar6;
    } while (iVar6 < 0x40);
    resident_view_replay_origin_800796b8(*piGp000002e8 + 8,piGp00000544 + 0x608);
    iVar8 = 0;
    iVar3 = piGp00000544[0x611];
    uVar2 = 0;
    if (-1 < iVar3) {
      iVar8 = piGp000002e8[iVar3] + 8;
      if ((((iVar3 < 0x20) || (sVar1 = *(short *)(piGp000002e8[iVar3] + 0x48), sVar1 == 0x23)) ||
          (sVar1 == 0x24)) || ((sVar1 == 0x2b || (uVar2 = 2, sVar1 == 0x3d)))) {
        uVar2 = 1;
      }
    }
    resident_view_replay_subject_80079730(iVar8,piGp00000544 + 0x60c,uVar2);
    uVar2 = 0;
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}



/* 8007f5b8 */
/* unresolved. loop */


undefined4 resident_entry_8007f5b8(void)

{
  short sVar1;
  undefined4 uVar2;
  int *in_v1;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  if (in_v1[0x406] < *in_v1) {
    iVar8 = in_v1[0x610];
    iVar3 = in_v1[0x407];
    in_v1[0x406] = in_v1[0x406] + 1;
    in_v1[5] = 0;
    do {
      if (*(int *)(iGp00000544 + 8) <= iVar3) {
        iVar3 = *(int *)(iGp00000544 + 4);
      }
      iVar3 = resident_replay_record_8007f1d4(iVar3);
    } while (*(int *)(iGp00000544 + 0x14) == 0);
    *(int *)(iGp00000544 + 0x101c) = iVar3;
    if ((iVar8 != *(int *)(iGp00000544 + 0x1840)) &&
       (*(undefined4 *)(iGp00000544 + 0x1848) = 0x96, iVar8 == -1)) {
      *(undefined4 *)(iGp00000544 + 0x1844) = *(undefined4 *)(iGp00000544 + 0x1840);
    }
    if (*(int *)(iGp00000544 + 0x1848) == 0) {
      *(undefined4 *)(iGp00000544 + 0x1844) = *(undefined4 *)(iGp00000544 + 0x1840);
    }
    else {
      *(int *)(iGp00000544 + 0x1848) = *(int *)(iGp00000544 + 0x1848) + -1;
    }
    iVar8 = *piGp000002e8;
    iVar6 = *(int *)(iVar8 + 0xc);
    iVar4 = *(int *)(iVar8 + 0x10);
    iVar3 = *(int *)(iGp00000544 + 0x1844);
    *(int *)(iGp00000544 + 0x1820) = *(int *)(iGp00000544 + 0x1028) - *(int *)(iVar8 + 8);
    *(int *)(iGp00000544 + 0x1824) = *(int *)(iGp00000544 + 0x102c) - iVar6;
    *(int *)(iGp00000544 + 0x1828) = *(int *)(iGp00000544 + 0x1030) - iVar4;
    if (-1 < iVar3) {
      iVar4 = piGp000002e8[iVar3];
      iVar7 = *(int *)(iVar4 + 0xc);
      iVar5 = *(int *)(iVar4 + 0x10);
      iVar6 = iGp00000544 + iVar3 * 0x20 + 0x1020;
      iVar8 = *(int *)(iVar6 + 0x10);
      iVar3 = *(int *)(iVar6 + 0xc);
      *(int *)(iGp00000544 + 0x1830) = *(int *)(iVar6 + 8) - *(int *)(iVar4 + 8);
      *(int *)(iGp00000544 + 0x1838) = iVar8 - iVar5;
      *(int *)(iGp00000544 + 0x1834) = iVar3 - iVar7;
    }
    iVar8 = 0x1020;
    iVar3 = 0;
    do {
      iVar6 = iVar3 + 1;
      iVar4 = iGp00000544 + iVar8;
      iVar8 = iVar8 + 0x20;
      resident_word_copy_8002759c(piGp000002e8[iVar3],iVar4,8);
      iVar3 = iVar6;
    } while (iVar6 < 0x40);
    resident_view_replay_origin_800796b8(*piGp000002e8 + 8,iGp00000544 + 0x1820);
    iVar8 = 0;
    iVar3 = *(int *)(iGp00000544 + 0x1844);
    uVar2 = 0;
    if (-1 < iVar3) {
      iVar8 = piGp000002e8[iVar3] + 8;
      if ((((iVar3 < 0x20) || (sVar1 = *(short *)(piGp000002e8[iVar3] + 0x48), sVar1 == 0x23)) ||
          (sVar1 == 0x24)) || ((sVar1 == 0x2b || (uVar2 = 2, sVar1 == 0x3d)))) {
        uVar2 = 1;
      }
    }
    resident_view_replay_subject_80079730(iVar8,iGp00000544 + 0x1830,uVar2);
    uVar2 = 0;
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}



/* 8007f808 */
/* upstream candidate. loop */


void resident_replay_end_8007f808(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  resident_cd_cancel_streams_8002c71c(0);
  iVar3 = 0;
  resident_replay_rewind_8007f298();
  resident_replay_tiles_8007ec54(1);
  *puGp00000544 = 0;
  puGp00000544[0x406] = 0;
  iVar4 = 0x1850;
  *puGp000002ec = *puGp000002ec & 0xefffffff;
  iVar1 = 0;
  do {
    iVar3 = iVar3 + 1;
    iVar2 = (int)puGp00000544 + iVar4;
    iVar4 = iVar4 + 0x20;
    resident_word_copy_8002759c(*(undefined4 *)(iVar1 + iGp000002e8),iVar2,8);
    iVar1 = iVar3 * 4;
  } while (iVar3 < 0x40);
  resident_weapons_reset_8006c530();
  if (*(char *)((int)puGp000002ec + 0x3a5) == '\0') {
    resident_mission_end_80037e50();
  }
  else {
    *puGp000002e0 = *puGp000002e0 | 0x10000000;
  }
  return;
}



/* 8007f8e4 */
/* upstream candidate. Purpose unresolved */


void resident_replay_frame_8007f8e4(void)

{
  int iVar1;
  
  if (*(int *)(iGp000002e0 + 4) == 0x80) {
    resident_replay_begin_8007f448();
  }
  else if (*(int *)(iGp000002e0 + 4) == 0x200) {
    resident_replay_end_8007f808();
  }
  else {
    iVar1 = resident_replay_step_8007f5b4();
    if (*(char *)(iGp000002ec + 0x3a5) == '\0') {
      if ((*(uint *)(iGp000002ec + 300) & 0x40) == 0) {
        if (iVar1 != 1) {
          return;
        }
        resident_view_replay_80079680();
        resident_replay_rewind_8007f298();
        resident_replay_tiles_8007ec54(0);
        return;
      }
    }
    else if (((*(uint *)(iGp000002ec + 300) & 0x10) == 0) && (iVar1 != 1)) {
      return;
    }
    resident_request_exit_80032f18(0x200,*(undefined4 *)(iGp000002e0 + 8));
  }
  return;
}



/* 8007f8e8 */
/* unresolved. Purpose unresolved */


void resident_entry_8007f8e8(void)

{
  int in_v0;
  int iVar1;
  
  if (*(int *)(in_v0 + 4) == 0x80) {
    resident_replay_begin_8007f448();
  }
  else if (*(int *)(in_v0 + 4) == 0x200) {
    resident_replay_end_8007f808();
  }
  else {
    iVar1 = resident_replay_step_8007f5b4();
    if (*(char *)(iGp000002ec + 0x3a5) == '\0') {
      if ((*(uint *)(iGp000002ec + 300) & 0x40) == 0) {
        if (iVar1 != 1) {
          return;
        }
        resident_view_replay_80079680();
        resident_replay_rewind_8007f298();
        resident_replay_tiles_8007ec54(0);
        return;
      }
    }
    else if (((*(uint *)(iGp000002ec + 300) & 0x10) == 0) && (iVar1 != 1)) {
      return;
    }
    resident_request_exit_80032f18(0x200,*(undefined4 *)(iGp000002e0 + 8));
  }
  return;
}



/* 8007f9cc */
/* upstream candidate. Purpose unresolved */


void resident_replay_gun_flash_8007f9cc(undefined2 param_1,undefined2 param_2)

{
  *(undefined4 *)(iGp0000041c + 0x3948) = 1;
  *(undefined2 *)(iGp0000041c + 0x394c) = param_1;
  *(undefined2 *)(iGp0000041c + 0x394e) = param_2;
  return;
}



/* 8007f9e8 */
/* upstream candidate. switch dispatch */


void resident_replay_effect_at_8007f9e8(undefined4 param_1,int *param_2)

{
  int local_18;
  int local_14;
  int local_10;
  
  local_18 = (*param_2 >> 0xc) << 0xc;
  local_14 = (param_2[1] >> 0xc) << 0xc;
  local_10 = (param_2[2] >> 0xc) << 0xc;
  switch(param_1) {
  case 0:
    resident_hit_sparks_8007fe28(&local_18,(uint)param_2[2] >> 4 & 0xff);
    break;
  case 1:
    resident_ground_hit_80080140(&local_18,param_2[2] & 0xf,(uint)param_2[2] >> 4 & 0xff);
    break;
  case 2:
    resident_wreck_scatter_fx_80082594(&local_18,(uint)param_2[1] >> 8 & 0xf);
    break;
  case 3:
    resident_spray_spawn_80082d80(&local_18,(uint)param_2[2] >> 4 & 0xff);
    break;
  case 4:
    resident_destroy_effect_80089bb4(&local_18,(uint)param_2[2] >> 4 & 0xff);
    break;
  case 5:
    resident_blast_effect_fx_80080eb4(&local_18,(uint)param_2[2] >> 4 & 0xff);
    break;
  case 6:
    resident_scenery_effect_80083c3c(&local_18,(uint)param_2[2] >> 4 & 0xff,(uint)param_2[1] >> 8 & 0xf);
  }
  return;
}



/* 8007fb24 */
/* upstream candidate. switch dispatch */


void resident_replay_effect_moving_8007fb24(undefined4 param_1,uint *param_2)

{
  int local_28;
  int local_24;
  int local_20;
  int local_18;
  int local_14;
  int local_10;
  
  local_28 = param_2[1] << 0xc;
  local_24 = param_2[2] << 0xc;
  local_20 = param_2[3] << 0xc;
  local_18 = ((int)param_2[1] >> 0x14) << 0xc;
  local_14 = ((int)param_2[2] >> 0x14) << 0xc;
  local_10 = ((int)param_2[3] >> 0x14) << 0xc;
  switch(param_1) {
  case 0:
    resident_air_burst_80080534(&local_28,&local_18);
    break;
  case 1:
    resident_explosion_fall_fx_80080f70(&local_28,&local_18,*(undefined *)((int)param_2 + 2));
    break;
  case 2:
    resident_smoke_fx_80081bc8(&local_28,&local_18,*(undefined *)((int)param_2 + 2));
    break;
  case 3:
    resident_player_explosion_fx_80081d4c(&local_28,&local_18);
    break;
  case 4:
    resident_wreck_flames_80081fdc(&local_28,&local_18,*param_2 >> 9 & 0x7f);
    break;
  case 5:
    resident_debris_burst_fx_800822a4(&local_28,&local_18,*param_2 >> 9 & 0x7f);
    break;
  case 6:
    resident_puff_spawn_800827e0(&local_28,&local_18,*(undefined *)((int)param_2 + 2));
    break;
  case 7:
    resident_smoke_puff_80082a3c(&local_28,&local_18);
    break;
  case 8:
    resident_spark_shower_fx_80082c1c(&local_28,&local_18);
    break;
  case 9:
    resident_laser_beam_fx_800833c8(&local_28,&local_18);
  }
  return;
}



/* 8007fca0 */
/* upstream candidate. Purpose unresolved */


void resident_replay_effect_param_8007fca0(int param_1,int param_2)

{
  uint uVar1;
  int local_28;
  int local_24;
  int local_20;
  int local_18;
  int local_14;
  int local_10;
  
  local_28 = *(int *)(param_2 + 4) * 0x1000;
  local_24 = *(int *)(param_2 + 8) * 0x1000;
  local_20 = *(int *)(param_2 + 0xc) * 0x1000;
  local_18 = (*(int *)(param_2 + 4) >> 0x14) << 0xc;
  local_10 = (*(int *)(param_2 + 0xc) >> 0x14) << 0xc;
  local_14 = (*(int *)(param_2 + 8) >> 0x14) << 0xc;
  if (param_1 == 0) {
    resident_fireball_800807a4(&local_28,&local_18,
                 *(uint *)(param_2 + 0x10) & 0xfff |
                 (*(uint *)(param_2 + 0x10) >> 0xc & 0xfff) << 0x10);
  }
  else if (param_1 == 1) {
    uVar1 = *(uint *)(param_2 + 0x10);
    if ((uVar1 & 0xfff) != 0) {
      local_18 = local_18 << (uVar1 & 0x1f);
      local_14 = local_14 << (uVar1 & 0x1f);
      local_10 = local_10 << (uVar1 & 0x1f);
    }
    local_18 = local_18 + local_28;
    local_10 = local_10 + local_20;
    local_14 = local_14 + local_24;
    resident_spark_add_80083054(&local_28,&local_18,uVar1 >> 0xc & 0xfff,*(undefined *)(param_2 + 2));
  }
  return;
}



/* 8007fdb4 */
/* upstream candidate. loop */


uint * resident_pool_take_8007fdb4(uint *param_1,int param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  
  puVar5 = param_1 + param_2;
  iVar2 = 0;
  if (0 < param_2) {
    do {
      uVar4 = *param_1;
      iVar2 = iVar2 + 1;
      if (uVar4 != 0xffffffff) {
        uVar3 = 1;
        uVar1 = uVar4 | 1;
        if ((uVar4 & 1) != 0) {
          do {
            uVar3 = uVar3 << 1;
            puVar5 = puVar5 + param_3;
          } while ((uVar4 & uVar3) != 0);
          uVar1 = uVar4 | uVar3;
        }
        *param_1 = uVar1;
        return puVar5;
      }
      param_1 = param_1 + 1;
      puVar5 = puVar5 + param_3 * 0x20;
    } while (iVar2 < param_2);
  }
  return (uint *)0x0;
}



/* 8007fe28 */
/* upstream candidate. loop / invokes rand */


void resident_hit_sparks_8007fe28(int *param_1,uint param_2)

{
  ushort uVar1;
  undefined2 uVar2;
  short sVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined2 *puVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  if (5 < param_2) {
    return;
  }
  iVar9 = *param_1;
  iVar10 = param_1[1];
  iVar11 = param_1[2];
  puVar4 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
  if (puVar4 != (undefined4 *)0x0) {
    sVar3 = 0x32;
    *puVar4 = 0x8ffff;
    puVar4[1] = iVar9;
    puVar4[2] = iVar10;
    puVar4[3] = iVar11;
    *(undefined2 *)((int)puVar4 + 0x16) = 0;
    if (param_2 == 2) {
      sVar3 = 100;
    }
    *(undefined2 *)(puVar4 + 6) = 0x100;
    iVar5 = rand();
    *(ushort *)((int)puVar4 + 0x1a) = sVar3 + ((ushort)iVar5 & 0x1f);
  }
  iVar5 = 2;
  if (param_2 == 2) {
    iVar5 = 5;
  }
  if (iVar5 != 0) {
    do {
      puVar6 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
      if (puVar6 == (undefined2 *)0x0) break;
      *puVar6 = 0;
      puVar6[1] = (short)iVar5 + 0x1d;
      uVar7 = rand();
      uVar8 = (int)uVar7 >> 8 | uVar7 << 7;
      uVar1 = (ushort)(uVar7 >> 8);
      puVar6[8] = (uVar1 & 0x7f) - 0x40;
      puVar6[9] = ((ushort)((int)uVar8 >> 3) & 0x7f) - 0x50;
      puVar6[10] = ((ushort)((int)uVar8 >> 6) & 0x7f) - 0x40;
      *(uint *)(puVar6 + 2) = iVar9 + ((uVar7 & 0x7f) - 0x40) * 0x400;
      *(uint *)(puVar6 + 4) = iVar10 + (((int)uVar7 >> 3 & 0x7fU) - 0x40) * 0x400;
      *(uint *)(puVar6 + 6) = iVar11 + (((int)uVar7 >> 6 & 0x7fU) - 0x40) * 0x400;
      if (iVar5 == 1) {
        puVar6[0xc] = 0x1604;
        puVar6[0xd] = (uVar1 & 0x3f) + 0x6e;
        uVar2 = 0x91;
        puVar6[0xb] = 0;
      }
      else {
        puVar6[0xd] = (short)iVar5 + (uVar1 & 3) + 0xb;
        uVar2 = 0x188;
        puVar6[0xc] = 0;
      }
      iVar5 = iVar5 + -1;
      puVar6[0xb] = uVar2;
    } while (0 < iVar5);
  }
  if (param_2 < 3) {
    return;
  }
  puVar4 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
  if (puVar4 == (undefined4 *)0x0) {
    return;
  }
  if (param_2 == 4) {
    *puVar4 = 0x120001;
    uVar2 = 0xc00;
  }
  else {
    if ((param_2 < 5) && (param_2 == 3)) {
      *puVar4 = 0xe0001;
      *(undefined2 *)(puVar4 + 6) = 0x801;
      iVar5 = rand();
      sVar3 = ((ushort)iVar5 & 0x1f) + 0x90;
      goto LAB_8008006c;
    }
    *puVar4 = 0x120001;
    uVar2 = 0xc03;
  }
  *(undefined2 *)(puVar4 + 6) = uVar2;
  iVar5 = rand();
  sVar3 = ((ushort)iVar5 & 0x1f) + 0xb8;
LAB_8008006c:
  *(short *)((int)puVar4 + 0x1a) = sVar3;
  puVar4[1] = iVar9;
  puVar4[2] = iVar10;
  puVar4[3] = iVar11;
  iVar9 = rand();
  *(ushort *)(puVar4 + 4) = ((ushort)iVar9 & 0x3f) - 0x20;
  *(ushort *)((int)puVar4 + 0x12) = ((ushort)(iVar9 >> 3) & 0x3f) - 0x84;
  *(ushort *)(puVar4 + 5) = ((ushort)(iVar9 >> 6) & 0x3f) - 0x20;
  *(undefined2 *)((int)puVar4 + 0x16) = 0x90;
  return;
}


