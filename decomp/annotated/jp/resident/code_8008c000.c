/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 8008c0a0 */
/* unresolved. loop / invokes gte_avsz3_b, gte_dpcs, gte_intpl_b, gte_ldBFC, gte_ldGFC, gte_ldIR0, gte_ldIR1, gte_ldIR2, gte_ldIR3, gte_ldRFC, gte_ldRGB, gte_ldv0, gte_ldv1, gte_ldv2, gte_rtpt_b, gte_stMAC0, gte_stMAC1, gte_stMAC2, gte_stMAC3, gte_stRGB2, gte_stSXY0, gte_stSXY1, gte_stSXY2, rand */


void resident_entry_8008c0a0(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint *puVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  undefined4 uVar9;
  int iVar10;
  uint *puVar11;
  int iVar12;
  undefined4 *puVar13;
  uint uVar14;
  int iVar15;
  uint uVar16;
  
  uVar8 = *(uint *)(*(int *)(iGp000002dc + 0xc) + 0xc);
  uVar16 = uVar8 & 0xff;
  if (uVar16 != 0) {
    if (2 < uVar16) {
      uVar16 = 2;
    }
    *(uint *)(param_1 + 0x10) = uVar16;
    iVar15 = (int)*(short *)((int)*(undefined4 **)(param_1 + 0x3fc) + 6);
    iVar12 = param_1 + 0x10;
    if (0 < iVar15) {
      if (0x1000 < iVar15) {
        iVar15 = 0x1000;
      }
      uVar9 = 0;
      if (((int)uVar8 >> 8 & 0xffU) != 0) {
        uVar9 = **(undefined4 **)(param_1 + 0x3fc);
      }
      *(undefined4 *)(param_1 + 0x18) = uVar9;
      uVar8 = puGp000002ec[10];
      *(uint *)(param_1 + 0x14) = uVar8;
      if ((uVar8 & 1) == 0) {
        gte_ldIR0(iVar15);
        gte_ldRGB(*(undefined4 *)(*(int *)(iGp000002dc + 0xc) + 0x10));
        uVar8 = *(uint *)(*(int *)(iGp000002dc + 0xc) + 0x14);
        gte_ldRFC((uVar8 & 0xff) << 4);
        gte_ldGFC(((int)uVar8 >> 8 & 0xffU) << 4);
        gte_ldBFC((int)uVar8 >> 0xc & 0xff0);
        gte_dpcs();
        uVar8 = gte_stRGB2();
        uVar8 = uVar8 & 0xffffff;
      }
      else {
        uVar8 = 0x333333;
      }
      *(uint *)(param_1 + 0x60) = *puGp000002ec & 0x20000000;
      iVar6 = *(int *)(*(int *)(param_1 + 0x3fc) + 0xc);
      *(int *)(param_1 + 0x1c) = iVar6;
      if (*(int *)(param_1 + 0x60) == 0) {
        *(int *)(param_1 + 0x1c) = iVar6 << 2;
      }
      uVar14 = 0;
      *(undefined4 *)(param_1 + 0x5c) = *(undefined4 *)(*(int *)(iGp000002dc + 0xc) + 0x78);
      if (uVar16 != 0) {
        iVar6 = 0;
        do {
          puVar13 = (undefined4 *)
                    (*(int *)(*(int *)((int)register0x00000070 + 0x2dc) + 0xc) +
                    uVar14 * 0x10 + 0x58);
          uVar9 = puVar13[1];
          *(undefined4 *)(iVar12 + 0x14) = *puVar13;
          *(undefined4 *)(iVar12 + 0x18) = uVar9;
          uVar9 = puVar13[3];
          *(undefined4 *)(iVar12 + 0x1c) = puVar13[2];
          *(undefined4 *)(iVar12 + 0x20) = uVar9;
          iVar10 = *(int *)(iVar12 + 8);
          if (iVar10 != 0) {
            iVar7 = (int)(short)iVar10;
            if (iVar7 != 0) {
              if (iVar7 < 0) {
                iVar7 = (int)*(short *)(*(int *)(*(int *)((int)register0x00000070 + 0x2dc) + 0xc) +
                                        iVar6 + 0x1e) * -iVar7;
              }
              else {
                iVar7 = iVar7 * *(short *)(*(int *)(*(int *)((int)register0x00000070 + 0x2dc) + 0xc)
                                           + iVar6 + 0x26);
              }
              *(short *)(iVar12 + 0x1e) = *(short *)(iVar12 + 0x1e) + (short)(iVar7 >> 0xc);
            }
            iVar10 = iVar10 >> 0x10;
            if (iVar10 != 0) {
              if (iVar10 < 0) {
                iVar10 = (int)*(short *)(*(int *)(*(int *)((int)register0x00000070 + 0x2dc) + 0xc) +
                                         iVar6 + 0x36) * -iVar10;
              }
              else {
                iVar10 = iVar10 * *(short *)(*(int *)(*(int *)((int)register0x00000070 + 0x2dc) +
                                                     0xc) + iVar6 + 0x2e);
              }
              *(short *)(iVar12 + 0x1e) = *(short *)(iVar12 + 0x1e) + (short)(iVar10 >> 0xc);
            }
          }
          gte_ldIR1((int)*(short *)(iVar12 + 0x14));
          gte_ldIR2((int)*(short *)(iVar12 + 0x16));
          gte_ldIR3((int)*(short *)(iVar12 + 0x18));
          gte_ldRFC((int)*(short *)(iVar12 + 0x1c));
          gte_ldGFC((int)*(short *)(iVar12 + 0x1e));
          gte_ldBFC((int)*(short *)(iVar12 + 0x20));
          gte_ldIR0(iVar15);
          puVar13 = (undefined4 *)
                    (*(int *)(*(int *)((int)register0x00000070 + 0x2dc) + 0xc) + iVar6 + 0x18);
          gte_intpl_b();
          uVar9 = puVar13[1];
          *(undefined4 *)(iVar12 + 0x2c) = *puVar13;
          *(undefined4 *)(iVar12 + 0x30) = uVar9;
          uVar9 = puVar13[3];
          *(undefined4 *)(iVar12 + 0x34) = puVar13[2];
          *(undefined4 *)(iVar12 + 0x38) = uVar9;
          uVar9 = gte_stMAC1();
          *(short *)(iVar12 + 0x24) = (short)uVar9;
          uVar9 = gte_stMAC2();
          *(short *)(iVar12 + 0x26) = (short)uVar9;
          uVar9 = gte_stMAC3();
          *(short *)(iVar12 + 0x28) = (short)uVar9;
          gte_ldv0((SVECTOR *)(iVar12 + 0x2c));
          gte_ldv1((SVECTOR *)(iVar12 + 0x34));
          gte_ldv2((SVECTOR *)(puVar13 + 4));
          puVar11 = *(uint **)(param_1 + 4);
          puVar11[5] = uVar8;
          gte_rtpt_b();
          *puVar11 = (uint)(puVar11 + 9) & 0xffffff | 0x8000000;
          puVar11[0xe] = uVar8;
          puVar11[1] = 0x3a030303;
          puVar11[9] = (uint)(puVar11 + 0x12) & 0xffffff | 0x8000000;
          puVar11[10] = 0x3a030303;
          if ((*(int *)(iVar12 + 0x50) == 0) &&
             (uVar5 = rand(), (0xf7e - iVar15) * 2 <= (int)(uVar5 & 0xfff))) {
            *(uint *)(iVar12 + 0xc) = *(uint *)(iVar12 + 0xc) | 1 << (uVar14 & 0x1f);
          }
          *(uint *)(iVar12 + 0x10) = *(uint *)(iVar12 + 0xc) >> (uVar14 & 0x1f) & 0x55555555;
          gte_stSXY0();
          gte_stSXY1();
          gte_stSXY2();
          puVar11[3] = 0x10101;
          puVar11[0xc] = 0x10101;
          gte_avsz3_b();
          uVar5 = (uint)*(ushort *)(iVar12 + 0x34);
          *(ushort *)(iVar12 + 0x48) = *(short *)(iVar12 + 0x14) - *(ushort *)(iVar12 + 0x34);
          *(short *)(iVar12 + 0x4a) = *(short *)(iVar12 + 0x16) - *(short *)(iVar12 + 0x2e);
          iVar10 = gte_stMAC0();
          gte_ldv0((SVECTOR *)(iVar12 + 0x14));
          gte_ldv1((SVECTOR *)(iVar12 + 0x24));
          gte_ldv2((SVECTOR *)(puVar13 + 6));
          puVar11[7] = 0x30303;
          puVar11[0x10] = 0x30303;
          gte_rtpt_b();
          iVar10 = ((iVar10 >> (*(int *)(param_1 + 0xc) + 10U & 0x1f)) + 4) -
                   (int)*(short *)(param_1 + 0x3f6);
          if (iVar10 < -0x4b) {
            iVar10 = -0x4b;
          }
          else if (0x4c < iVar10) {
            iVar10 = 0x4c;
          }
          *(int *)(iVar12 + 0x44) = iVar10 >> 2;
          gte_stSXY0();
          gte_stSXY0();
          gte_stSXY1();
          gte_stSXY1();
          gte_stSXY2();
          iVar7 = (iVar10 >> 2) * 4 + *(int *)(param_1 + 0x3f8);
          iVar10 = *(int *)(param_1 + 4);
          uVar1 = iVar7 + 2;
          uVar2 = uVar1 & 3;
          uVar3 = (int)puVar11 + 0x26U & 3;
          puVar4 = (uint *)(((int)puVar11 + 0x26U) - uVar3);
          *puVar4 = *puVar4 & -1 << (uVar3 + 1) * 8 |
                    (*(int *)(uVar1 - uVar2) << (3 - uVar2) * 8 |
                    uVar5 & 0xffffffffU >> (uVar2 + 1) * 8) >> (3 - uVar3) * 8;
          uVar5 = iVar7 + 2;
          uVar1 = uVar5 & 3;
          puVar4 = (uint *)(uVar5 - uVar1);
          *puVar4 = *puVar4 & -1 << (uVar1 + 1) * 8 | (uint)(iVar10 << 8) >> (3 - uVar1) * 8;
          *(uint **)(param_1 + 4) = puVar11 + 0x12;
          if (*(int *)(iVar12 + 0x10) != 0) {
            resident_draw_exhaust_particles_8008c644(param_1,iVar12);
          }
          uVar14 = uVar14 + 1;
          *(int *)(iVar12 + 4) = *(int *)(iVar12 + 4) + 0x20;
          iVar6 = iVar6 + 0x20;
        } while ((int)uVar14 < (int)uVar16);
      }
      if (*(int *)(iVar12 + 0x50) == 0) {
        *(undefined4 *)(*(int *)(param_1 + 0x3fc) + 0xc) = *(undefined4 *)(iVar12 + 0xc);
      }
    }
  }
  return;
}



/* 8008c644 */
/* upstream candidate. loop / invokes gte_intpl, gte_ldBFC, gte_ldGFC, gte_ldIR0, gte_ldIR1, gte_ldIR2, gte_ldIR3, gte_ldRFC, gte_ldVXY0, gte_ldVZ0, gte_rtps_b, gte_stMAC1, gte_stMAC2, gte_stMAC3, gte_stSXY2, trap */


void resident_draw_exhaust_particles_8008c644(int param_1,int param_2)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  uint uVar6;
  int iVar7;
  uint *puVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  int iVar12;
  uint *puVar13;
  int iVar14;
  int iVar15;
  
  puVar13 = *(uint **)(param_1 + 4);
  puVar8 = puVar13 + 3;
  *puVar13 = (uint)puVar8 & 0xffffff | 0x2000000;
  puVar13[1] = 0xe6000001;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
  puVar13[2] = 0xe1000217;
  uVar9 = (*(int *)(param_1 + 0x3fc) >> 3) + *(int *)(param_2 + 4) * -2 & 0xff;
  gte_ldRFC((int)*(short *)(param_2 + 0x1c));
  gte_ldGFC((int)*(short *)(param_2 + 0x1e));
  gte_ldBFC((int)*(short *)(param_2 + 0x20));
  iVar14 = 0;
  iVar12 = (int)*(short *)(param_2 + 0x4e);
  uVar11 = *(uint *)(param_2 + 0x10);
  uVar6 = (uint)*(short *)(param_2 + 0x4c);
  iVar2 = *(int *)(iGp000002ec + 4);
  iVar7 = uVar6 - (*(ushort *)(uVar9 * 2 + iGp0000041c) & 0x7f);
  do {
    if (uVar11 == 0) break;
    iVar7 = iVar7 + iVar12;
    iVar12 = iVar12 - (iVar12 >> 6);
    uVar10 = uVar9 + 2;
    if ((uVar11 & 1) != 0) {
      gte_ldIR0(iVar7);
      gte_ldIR1((int)*(short *)(param_2 + 0x14));
      gte_ldIR2((int)*(short *)(param_2 + 0x16));
      gte_ldIR3((int)*(short *)(param_2 + 0x18));
      gte_intpl();
      iVar4 = (int)*(short *)(param_2 + 0x48);
      if (iVar4 == 0) {
        *(undefined2 *)(param_2 + 0x54) = 0;
      }
      else {
        iVar3 = (int)*(short *)((uVar10 & 0xff) * 2 + iGp0000041c);
        if (iVar4 == 0) {
          trap(0x1c00);
        }
        if ((iVar4 == -1) && (iVar3 == -0x80000000)) {
          trap(0x1800);
        }
        *(short *)(param_2 + 0x54) = (short)((iVar3 % iVar4) * (iVar7 + 0x200) >> 0xb);
      }
      iVar4 = (int)*(short *)(param_2 + 0x4a);
      if (iVar4 == 0) {
        *(undefined2 *)(param_2 + 0x56) = 0;
      }
      else {
        iVar3 = (int)*(short *)((uVar9 + 3 & 0xff) * 2 + iGp0000041c);
        iVar15 = iVar3 % iVar4;
        if (iVar4 == 0) {
          trap(0x1c00);
        }
        if ((iVar4 == -1) && (iVar3 == -0x80000000)) {
          trap(0x1800);
        }
        *(short *)(param_2 + 0x56) = (short)iVar15 + (short)(iVar15 * iVar7 >> 0xc);
      }
      uVar5 = gte_stMAC1();
      *(short *)(param_2 + 0x54) = *(short *)(param_2 + 0x54) + (short)uVar5;
      uVar5 = gte_stMAC2();
      *(short *)(param_2 + 0x56) = *(short *)(param_2 + 0x56) + (short)uVar5;
      gte_ldVXY0(param_2 + 0x54);
      uVar5 = gte_stMAC3();
      gte_ldVZ0(uVar5);
      *puVar8 = (uint)(puVar8 + 10) & 0xffffff | 0x9000000;
      puVar8[1] = 0x1000000;
      puVar8[2] = 0x80000000;
      gte_rtps_b();
      uVar6 = 0x50010;
      puVar8[5] = 0x10010;
      puVar8[6] = 0x67000000;
      puVar8[4] = 0x12b0160;
      *(undefined2 *)((int)puVar8 + 0x22) = 0x4ad6;
      puVar8[9] = 0x50010;
      gte_stSXY2();
      iVar4 = (int)*(short *)(param_2 + 0x5c);
      sVar1 = *(short *)(param_2 + 0x5c);
      if (iVar4 < 0) {
        iVar4 = -iVar4;
      }
      if (iVar4 < 0x99) {
        iVar4 = (int)*(short *)(param_2 + 0x5e);
        if (iVar4 < 0) {
          iVar4 = -iVar4;
        }
        if (iVar4 < 0x77) {
          *(short *)(param_2 + 0x5c) = sVar1 + -8;
          *(ushort *)(puVar8 + 3) = sVar1 + 0x98U & 0x3ff;
          *(ushort *)((int)puVar8 + 0xe) =
               *(short *)(param_2 + 0x5e) + (ushort)(iVar2 != 0) * 0x100 + 0x78 & 0x1ff;
          *(short *)(param_2 + 0x5e) = *(short *)(param_2 + 0x5e) + -2;
          uVar9 = *(uint *)(param_2 + 0x5c);
          *(undefined *)(puVar8 + 8) = 0;
          *(byte *)((int)puVar8 + 0x21) = (byte)((int)uVar10 >> 1) & 0xf;
          puVar8[7] = uVar9;
          puVar8 = puVar8 + 10;
        }
      }
    }
    iVar14 = iVar14 + 1;
    uVar11 = uVar11 >> 2;
    uVar9 = uVar10;
  } while (iVar14 < 0x10);
  if (puVar8 != puVar13 + 3) {
    *puVar8 = 0x2000000;
    puVar8[1] = 0xe6000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    puVar8[2] = 0xe1000220;
    iVar2 = *(int *)(param_2 + 0x44) + -2;
    if (iVar2 < -0x13) {
      iVar2 = -0x13;
    }
    iVar7 = iVar2 * 4 + *(int *)(param_1 + 0x3f8);
    iVar2 = *(int *)(param_1 + 4);
    uVar9 = iVar7 + 2;
    uVar11 = uVar9 & 3;
    uVar10 = (int)puVar8 + 2U & 3;
    puVar13 = (uint *)(((int)puVar8 + 2U) - uVar10);
    *puVar13 = *puVar13 & -1 << (uVar10 + 1) * 8 |
               (*(int *)(uVar9 - uVar11) << (3 - uVar11) * 8 |
               uVar6 & 0xffffffffU >> (uVar11 + 1) * 8) >> (3 - uVar10) * 8;
    uVar9 = iVar7 + 2;
    uVar6 = uVar9 & 3;
    puVar13 = (uint *)(uVar9 - uVar6);
    *puVar13 = *puVar13 & -1 << (uVar6 + 1) * 8 | (uint)(iVar2 << 8) >> (3 - uVar6) * 8;
    *(uint **)(param_1 + 4) = puVar8 + 3;
  }
  return;
}



/* 8008c9d4 */
/* upstream candidate. loop / invokes ApplyMatrixSV, MulMatrix2, RotMatrixYXZ, gte_ReadRotMatrix, gte_SetRotMatrix, gte_ldSXY0, gte_ldSXY1, gte_ldSXY2, gte_ldv0, gte_nclip_b, gte_rtps, gte_rtps_b, gte_stL11L12, gte_stL13L21, gte_stMAC0, gte_stSXY2, gte_stsxy */


void resident_draw_horizon_fan_8008c9d4(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  long lVar6;
  uint uVar7;
  SVECTOR *r0;
  uint uVar8;
  MATRIX *pMVar9;
  undefined2 *puVar10;
  SVECTOR *pSVar11;
  SVECTOR *r0_00;
  uint *puVar12;
  int iVar13;
  MATRIX *r0_01;
  undefined4 uVar14;
  short *psVar15;
  uint uVar16;
  uint *puVar17;
  uint *puVar18;
  uint uVar19;
  
  uVar19 = *(uint *)(*(int *)(iGp000002e0 + 0x244) + 0x70);
  if (((*(uint *)(iGp0000041c + 0x5c8) & 4) != 0) &&
     (r0_01 = (MATRIX *)(param_1 + 0x10), uVar19 != 0)) {
    gte_ReadRotMatrix(r0_01);
    uVar14 = gte_stL11L12();
    lVar6 = gte_stL13L21();
    pSVar11 = (SVECTOR *)(param_1 + 0x80);
    *(undefined4 *)(r0_01[3].m[2] + 2) = uVar14;
    r0_01[3].t[0] = lVar6;
    uVar14 = resident_surface_angles_80089e48(pSVar11);
    pMVar9 = (MATRIX *)(param_1 + 0x30);
    *(undefined4 *)(r0_01[3].m[2] + 2) = uVar14;
    *(undefined2 *)r0_01[3].t = 0;
    RotMatrixYXZ(pSVar11,pMVar9);
    *(undefined4 *)r0_01[2].m[0] = 0x1000;
    *(undefined4 *)(r0_01[2].m[1] + 1) = 0x999;
    *(undefined4 *)(r0_01[2].m[0] + 2) = 0;
    *(undefined4 *)r0_01[2].m[2] = 0;
    *(undefined4 *)(r0_01[2].m[2] + 2) = 0xc00;
    MulMatrix2((MATRIX *)(param_1 + 0x50),pMVar9);
    r0_01[3].m[2][2] = 0;
    *(undefined2 *)&r0_01[3].field_0x12 = 0;
    *(undefined2 *)r0_01[3].t = 0xf0;
    ApplyMatrixSV(pMVar9,pSVar11,pSVar11);
    pSVar11 = (SVECTOR *)(param_1 + 0x88);
    iVar13 = 0;
    puVar1 = &DAT_800b7104;
    psVar15 = (short *)((int)&DAT_800b7104 + 2);
    puVar10 = (undefined2 *)(param_1 + 0x8c);
    do {
      iVar2 = (int)*(short *)puVar1;
      if (iVar2 < 0) {
        iVar2 = iVar2 + 0x3f;
      }
      pSVar11->vx = (short)(iVar2 >> 6);
      iVar2 = *psVar15 * 0x60;
      if (iVar2 < 0) {
        iVar2 = iVar2 + 0xfff;
      }
      puVar10[-1] = (short)(iVar2 >> 0xc);
      *puVar10 = 0xdc;
      ApplyMatrixSV(r0_01 + 1,pSVar11,pSVar11);
      iVar13 = iVar13 + 1;
      puVar10 = puVar10 + 4;
      pSVar11 = pSVar11 + 1;
      psVar15 = psVar15 + 0x200;
      puVar1 = puVar1 + 0x100;
    } while (iVar13 < 0x10);
    gte_SetRotMatrix(r0_01);
    r0 = (SVECTOR *)(r0_01[3].m[2] + 2);
    gte_ldv0(r0);
    puVar17 = *(uint **)(param_1 + 4);
    puVar17[1] = 0xe6000000;
    gte_rtps_b();
    *puVar17 = *(uint *)(*(int *)(param_1 + 0x3f8) + 0x4c) | 0x1000000;
    puVar18 = puVar17 + 2;
    puVar12 = puVar17 + 4;
    *(uint *)(*(int *)(param_1 + 0x3f8) + 0x4c) = (uint)puVar17 & 0xffffff;
    *puVar18 = (uint)puVar12 & 0xffffff | 0x1000000;
    puVar17[3] = 0xe6000002;
    uVar16 = gte_stSXY2();
    iVar13 = 0;
    *(uint *)(r0_01[3].m[2] + 2) = uVar16;
    pSVar11 = (SVECTOR *)(r0_01[3].t + 1);
    do {
      r0_00 = pSVar11;
      gte_ldv0(r0_00);
      gte_rtps();
      uVar14 = resident_screen_outcode_800965d4(r0);
      r0->vz = (short)uVar14;
      r0->pad = (short)((uint)uVar14 >> 0x10);
      gte_stsxy((long *)r0_00);
      iVar13 = iVar13 + 1;
      r0 = r0 + 1;
      pSVar11 = r0_00 + 1;
    } while (iVar13 < 0x10);
    uVar14 = resident_screen_outcode_800965d4(r0_00);
    r0_00->vz = (short)uVar14;
    r0_00->pad = (short)((uint)uVar14 >> 0x10);
    uVar3 = r0_01[3].t[1];
    lVar6 = r0_01[3].t[2];
    uVar8 = r0_01[3].t[0];
    r0_01[7].t[1] = uVar3;
    r0_01[7].t[2] = lVar6;
    gte_ldSXY0(uVar16);
    pMVar9 = r0_01 + 4;
    iVar13 = 0;
    uVar5 = r0_01[3].t[2];
    do {
      uVar4 = *(uint *)(pMVar9->m[0] + 2);
      if ((uVar8 & uVar5 & uVar4) == 0) {
        uVar7 = *(uint *)pMVar9->m[0];
        gte_ldSXY1(uVar3);
        gte_ldSXY2(uVar7);
        puVar12[2] = uVar3;
        gte_nclip_b();
        puVar12[4] = uVar7;
        puVar12[6] = uVar16;
        puVar12[3] = 0x30303;
        puVar12[5] = uVar19;
        iVar2 = gte_stMAC0();
        if (0 < iVar2) {
          *puVar12 = (uint)(puVar12 + 7) & 0xffffff | 0x6000000;
          puVar12[1] = 0x32030303;
          puVar12 = puVar12 + 7;
        }
      }
      else {
        uVar7 = *(uint *)pMVar9->m[0];
      }
      iVar13 = iVar13 + 1;
      pMVar9 = (MATRIX *)(pMVar9->m[1] + 1);
      uVar5 = uVar4;
      uVar3 = uVar7;
    } while (iVar13 < 0x10);
    *puVar12 = 0x1000000;
    puVar12[1] = 0xe6000000;
    iVar13 = *(int *)(param_1 + 0x3f8);
    uVar19 = iVar13 - 0x4a;
    uVar16 = uVar19 & 3;
    uVar5 = (int)puVar12 + 2U & 3;
    puVar17 = (uint *)(((int)puVar12 + 2U) - uVar5);
    *puVar17 = *puVar17 & -1 << (uVar5 + 1) * 8 |
               (*(int *)(uVar19 - uVar16) << (3 - uVar16) * 8 |
               uVar4 & 0xffffffffU >> (uVar16 + 1) * 8) >> (3 - uVar5) * 8;
    uVar19 = iVar13 - 0x4a;
    uVar16 = uVar19 & 3;
    puVar17 = (uint *)(uVar19 - uVar16);
    *puVar17 = *puVar17 & -1 << (uVar16 + 1) * 8 | (uint)((int)puVar18 << 8) >> (3 - uVar16) * 8;
    *(uint **)(param_1 + 4) = puVar12 + 2;
  }
  return;
}



/* 8008c9dc */
/* unresolved. loop / invokes ApplyMatrixSV, MulMatrix2, RotMatrixYXZ, gte_ReadRotMatrix, gte_SetRotMatrix, gte_ldSXY0, gte_ldSXY1, gte_ldSXY2, gte_ldv0, gte_nclip_b, gte_rtps, gte_rtps_b, gte_stL11L12, gte_stL13L21, gte_stMAC0, gte_stSXY2, gte_stsxy */


void resident_entry_8008c9dc(int param_1)

{
  int in_v0;
  undefined4 *puVar1;
  int iVar2;
  uint uVar3;
  int in_v1;
  uint uVar4;
  uint uVar5;
  long lVar6;
  uint uVar7;
  SVECTOR *r0;
  uint uVar8;
  MATRIX *pMVar9;
  undefined2 *puVar10;
  SVECTOR *pSVar11;
  SVECTOR *r0_00;
  uint *puVar12;
  int iVar13;
  MATRIX *r0_01;
  undefined4 uVar14;
  short *psVar15;
  uint uVar16;
  uint *puVar17;
  uint *puVar18;
  uint uVar19;
  
  uVar19 = *(uint *)(*(int *)(in_v1 + 0x244) + 0x70);
  if (((*(uint *)(in_v0 + 0x5c8) & 4) != 0) && (r0_01 = (MATRIX *)(param_1 + 0x10), uVar19 != 0)) {
    gte_ReadRotMatrix(r0_01);
    uVar14 = gte_stL11L12();
    lVar6 = gte_stL13L21();
    pSVar11 = (SVECTOR *)(param_1 + 0x80);
    *(undefined4 *)(r0_01[3].m[2] + 2) = uVar14;
    r0_01[3].t[0] = lVar6;
    uVar14 = resident_surface_angles_80089e48(pSVar11);
    pMVar9 = (MATRIX *)(param_1 + 0x30);
    *(undefined4 *)(r0_01[3].m[2] + 2) = uVar14;
    *(undefined2 *)r0_01[3].t = 0;
    RotMatrixYXZ(pSVar11,pMVar9);
    *(undefined4 *)r0_01[2].m[0] = 0x1000;
    *(undefined4 *)(r0_01[2].m[1] + 1) = 0x999;
    *(undefined4 *)(r0_01[2].m[0] + 2) = 0;
    *(undefined4 *)r0_01[2].m[2] = 0;
    *(undefined4 *)(r0_01[2].m[2] + 2) = 0xc00;
    MulMatrix2((MATRIX *)(param_1 + 0x50),pMVar9);
    r0_01[3].m[2][2] = 0;
    *(undefined2 *)&r0_01[3].field_0x12 = 0;
    *(undefined2 *)r0_01[3].t = 0xf0;
    ApplyMatrixSV(pMVar9,pSVar11,pSVar11);
    pSVar11 = (SVECTOR *)(param_1 + 0x88);
    iVar13 = 0;
    puVar1 = &DAT_800b7104;
    psVar15 = (short *)((int)&DAT_800b7104 + 2);
    puVar10 = (undefined2 *)(param_1 + 0x8c);
    do {
      iVar2 = (int)*(short *)puVar1;
      if (iVar2 < 0) {
        iVar2 = iVar2 + 0x3f;
      }
      pSVar11->vx = (short)(iVar2 >> 6);
      iVar2 = *psVar15 * 0x60;
      if (iVar2 < 0) {
        iVar2 = iVar2 + 0xfff;
      }
      puVar10[-1] = (short)(iVar2 >> 0xc);
      *puVar10 = 0xdc;
      ApplyMatrixSV(r0_01 + 1,pSVar11,pSVar11);
      iVar13 = iVar13 + 1;
      puVar10 = puVar10 + 4;
      pSVar11 = pSVar11 + 1;
      psVar15 = psVar15 + 0x200;
      puVar1 = puVar1 + 0x100;
    } while (iVar13 < 0x10);
    gte_SetRotMatrix(r0_01);
    r0 = (SVECTOR *)(r0_01[3].m[2] + 2);
    gte_ldv0(r0);
    puVar17 = *(uint **)(param_1 + 4);
    puVar17[1] = 0xe6000000;
    gte_rtps_b();
    *puVar17 = *(uint *)(*(int *)(param_1 + 0x3f8) + 0x4c) | 0x1000000;
    puVar18 = puVar17 + 2;
    puVar12 = puVar17 + 4;
    *(uint *)(*(int *)(param_1 + 0x3f8) + 0x4c) = (uint)puVar17 & 0xffffff;
    *puVar18 = (uint)puVar12 & 0xffffff | 0x1000000;
    puVar17[3] = 0xe6000002;
    uVar16 = gte_stSXY2();
    iVar13 = 0;
    *(uint *)(r0_01[3].m[2] + 2) = uVar16;
    pSVar11 = (SVECTOR *)(r0_01[3].t + 1);
    do {
      r0_00 = pSVar11;
      gte_ldv0(r0_00);
      gte_rtps();
      uVar14 = resident_screen_outcode_800965d4(r0);
      r0->vz = (short)uVar14;
      r0->pad = (short)((uint)uVar14 >> 0x10);
      gte_stsxy((long *)r0_00);
      iVar13 = iVar13 + 1;
      r0 = r0 + 1;
      pSVar11 = r0_00 + 1;
    } while (iVar13 < 0x10);
    uVar14 = resident_screen_outcode_800965d4(r0_00);
    r0_00->vz = (short)uVar14;
    r0_00->pad = (short)((uint)uVar14 >> 0x10);
    uVar3 = r0_01[3].t[1];
    lVar6 = r0_01[3].t[2];
    uVar8 = r0_01[3].t[0];
    r0_01[7].t[1] = uVar3;
    r0_01[7].t[2] = lVar6;
    gte_ldSXY0(uVar16);
    pMVar9 = r0_01 + 4;
    iVar13 = 0;
    uVar5 = r0_01[3].t[2];
    do {
      uVar4 = *(uint *)(pMVar9->m[0] + 2);
      if ((uVar8 & uVar5 & uVar4) == 0) {
        uVar7 = *(uint *)pMVar9->m[0];
        gte_ldSXY1(uVar3);
        gte_ldSXY2(uVar7);
        puVar12[2] = uVar3;
        gte_nclip_b();
        puVar12[4] = uVar7;
        puVar12[6] = uVar16;
        puVar12[3] = 0x30303;
        puVar12[5] = uVar19;
        iVar2 = gte_stMAC0();
        if (0 < iVar2) {
          *puVar12 = (uint)(puVar12 + 7) & 0xffffff | 0x6000000;
          puVar12[1] = 0x32030303;
          puVar12 = puVar12 + 7;
        }
      }
      else {
        uVar7 = *(uint *)pMVar9->m[0];
      }
      iVar13 = iVar13 + 1;
      pMVar9 = (MATRIX *)(pMVar9->m[1] + 1);
      uVar5 = uVar4;
      uVar3 = uVar7;
    } while (iVar13 < 0x10);
    *puVar12 = 0x1000000;
    puVar12[1] = 0xe6000000;
    iVar13 = *(int *)(param_1 + 0x3f8);
    uVar19 = iVar13 - 0x4a;
    uVar16 = uVar19 & 3;
    uVar5 = (int)puVar12 + 2U & 3;
    puVar17 = (uint *)(((int)puVar12 + 2U) - uVar5);
    *puVar17 = *puVar17 & -1 << (uVar5 + 1) * 8 |
               (*(int *)(uVar19 - uVar16) << (3 - uVar16) * 8 |
               uVar4 & 0xffffffffU >> (uVar16 + 1) * 8) >> (3 - uVar5) * 8;
    uVar19 = iVar13 - 0x4a;
    uVar16 = uVar19 & 3;
    puVar17 = (uint *)(uVar19 - uVar16);
    *puVar17 = *puVar17 & -1 << (uVar16 + 1) * 8 | (uint)((int)puVar18 << 8) >> (3 - uVar16) * 8;
    *(uint **)(param_1 + 4) = puVar12 + 2;
  }
  return;
}



/* 8008cd80 */
/* upstream candidate. invokes gte_ldVXY0, gte_ldVZ0, gte_ldtr, gte_rtps_b, gte_stMAC1, gte_stMAC2, gte_stMAC3, gte_stSXY2, trap */


int resident_annular_glow_setup_8008cd80(int param_1,uint param_2,int param_3)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined2 uVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  
  gte_ldVXY0((int)*(short *)(param_1 + 0x20) << (param_2 & 0x1f) & 0xffffU |
             ((int)*(short *)(param_1 + 0x22) << (param_2 & 0x1f)) << 0x10);
  gte_ldVZ0((int)*(short *)(param_1 + 0x24) << (param_2 & 0x1f));
  gte_rtps_b();
  iVar4 = (&DAT_800b7104)[*(uint *)(param_1 + 0x2c) & 0xfff];
  iVar8 = *(int *)(param_1 + 0x28) << (param_2 & 0x1f);
  *(short *)(param_1 + 0x38) = (short)iVar8;
  iVar9 = gte_stMAC3();
  iVar3 = iVar9 >> (param_2 & 0x1f);
  iVar2 = 0;
  if (iVar3 - 0x1fU < 0x77d9) {
    iVar2 = (param_3 * iVar8) / iVar9;
    if (iVar9 == 0) {
      trap(0x1c00);
    }
    if ((iVar9 == -1) && (param_3 * iVar8 == -0x80000000)) {
      trap(0x1800);
    }
    if (iVar2 < 3) {
      iVar2 = 0;
    }
    else {
      gte_stSXY2();
      *(int *)(param_1 + 0x50) = iVar3 >> 3;
      sVar1 = (short)((short)iVar4 * iVar8 >> 0xc);
      *(short *)(param_1 + 0x34) = sVar1;
      *(short *)(param_1 + 0x3c) = -sVar1;
      uVar6 = (undefined2)((iVar4 >> 0x10) * iVar8 >> 0xc);
      *(undefined2 *)(param_1 + 0x40) = uVar6;
      *(undefined2 *)(param_1 + 0x30) = uVar6;
      *(undefined2 *)(param_1 + 0x3e) = 0;
      *(undefined2 *)(param_1 + 0x3a) = 0;
      *(undefined2 *)(param_1 + 0x36) = 0;
      *(undefined2 *)(param_1 + 0x32) = 0;
      uVar5 = gte_stMAC1();
      uVar7 = gte_stMAC2();
      resident_particle_compose_rotation_80086948(param_1 + 0x30);
      gte_ldtr(uVar5,uVar7,iVar9);
    }
  }
  return iVar2;
}



/* 8008cefc */
/* upstream candidate. loop / invokes gte_ldv3, gte_rtpt_b, gte_stSXY0, gte_stSXY1, gte_stSXY2, trap */


/* WARNING: Removing unreachable block (ram,0x8008cfdc) */

void resident_annular_glow_draw_8008cefc(int *param_1,int param_2,int param_3,uint param_4)

{
  uint uVar1;
  undefined4 *puVar2;
  uint *puVar3;
  uint *puVar4;
  undefined4 uVar5;
  uint *puVar6;
  SVECTOR *r0;
  uint uVar7;
  int iVar8;
  SVECTOR *r2;
  SVECTOR *r1;
  uint uVar9;
  int iVar10;
  
  if (0 < param_3) {
    uVar7 = 0;
    iVar8 = 0;
    puVar4 = (uint *)param_1[1];
    r0 = (SVECTOR *)(param_2 + 0x58);
    puVar6 = puVar4 + 2;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    puVar4[1] = 0xe1000240;
    puVar3 = (uint *)0x1000;
    *puVar4 = (uint)puVar6 & 0xffffff | 0x1000000;
    puVar2 = &DAT_800b7104;
    uVar9 = *(uint *)(param_2 + 0x54);
    *(undefined4 *)(param_2 + 0x58) = 0;
    *(undefined2 *)(param_2 + 0x5c) = 0x1000;
    uVar5 = *(undefined4 *)((int)&DAT_800b7104 + (param_4 & 0x1ffe) * 2);
    *(undefined2 *)(param_2 + 0x62) = 0x40;
    *(short *)(param_2 + 100) = (short)((uint)uVar5 >> 0x10);
    *(short *)(param_2 + 0x60) = (short)uVar5;
    uVar5 = (&DAT_800b7104)[param_4 & 0xfff];
    *(undefined2 *)(param_2 + 0x6a) = 0x96;
    *(short *)(param_2 + 0x6c) = (short)((uint)uVar5 >> 0x10);
    iVar10 = 0x1000 / param_3;
    if (param_3 == 0) {
      trap(0x1c00);
    }
    *(short *)(param_2 + 0x68) = (short)uVar5;
    if (0 < param_3) {
      r1 = (SVECTOR *)(param_2 + 0x60);
      r2 = (SVECTOR *)(param_2 + 0x68);
      do {
        gte_ldv3(r0,r1,r2);
        uVar7 = uVar7 + iVar10;
        puVar6[6] = uVar9;
        gte_rtpt_b();
        uVar5 = puVar2[uVar7 & 0xfff];
        r0->vz = (short)((uint)uVar5 >> 0x10);
        r0->vx = (short)uVar5;
        uVar5 = puVar2[uVar7 + ((int)param_4 >> 1) & 0xfff];
        puVar3 = puVar6 + 9;
        r0[1].vz = (short)((uint)uVar5 >> 0x10);
        r0[1].vx = (short)uVar5;
        uVar5 = puVar2[uVar7 + param_4 & 0xfff];
        r0[2].vz = (short)((uint)uVar5 >> 0x10);
        r0[2].vx = (short)uVar5;
        *puVar6 = (uint)puVar3 & 0xffffff | 0x8000000;
        puVar6[1] = 0x3a242828;
        puVar6[3] = 0x1c1f1f;
        puVar6[5] = 0x50707;
        puVar6[7] = 0x10303;
        gte_stSXY0();
        gte_stSXY1();
        gte_stSXY2();
        iVar8 = iVar8 + 1;
        puVar6 = puVar3;
      } while (iVar8 < param_3);
    }
    *puVar6 = 0x1000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    puVar6[1] = 0xe1000220;
    iVar10 = *(int *)(param_2 + 0x50) * 4 + *param_1;
    iVar8 = param_1[1];
    uVar7 = iVar10 + 2;
    uVar9 = uVar7 & 3;
    uVar1 = (int)puVar6 + 2U & 3;
    puVar4 = (uint *)(((int)puVar6 + 2U) - uVar1);
    *puVar4 = *puVar4 & -1 << (uVar1 + 1) * 8 |
              (*(int *)(uVar7 - uVar9) << (3 - uVar9) * 8 |
              (uint)puVar3 & 0xffffffffU >> (uVar9 + 1) * 8) >> (3 - uVar1) * 8;
    uVar7 = iVar10 + 2;
    uVar9 = uVar7 & 3;
    puVar3 = (uint *)(uVar7 - uVar9);
    *puVar3 = *puVar3 & -1 << (uVar9 + 1) * 8 | (uint)(iVar8 << 8) >> (3 - uVar9) * 8;
    param_1[1] = (int)(puVar6 + 2);
  }
  return;
}



/* 8008d140 */
/* upstream candidate. invokes gte_ReadRotMatrix, gte_SetRotMatrix, gte_SetTransMatrix, gte_stH */


void resident_draw_central_annular_glow_8008d140(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  MATRIX *r0;
  
  r0 = (MATRIX *)(param_1 + 0x10);
  iVar1 = *(int *)(iGp000002ec + 0x28);
  gte_ReadRotMatrix(r0);
  r0[1].m[0][1] = -1;
  r0[1].m[0][2] = 4;
  r0[1].m[0][0] = 0;
  *(undefined4 *)(r0[1].m[1] + 1) = 0x28;
  *(int *)r0[1].m[2] = iVar1 * 0x201;
  uVar2 = gte_stH();
  iVar1 = resident_annular_glow_setup_8008cd80(r0,*(undefined4 *)(param_1 + 0xc),uVar2);
  if (iVar1 != 0) {
    resident_annular_glow_draw_8008cefc(param_1,r0,3,0x155);
    gte_SetRotMatrix(r0);
    gte_SetTransMatrix(r0);
  }
  return;
}



/* 8008d144 */
/* unresolved. invokes gte_ReadRotMatrix, gte_SetRotMatrix, gte_SetTransMatrix, gte_stH */


void resident_entry_8008d144(int param_1)

{
  int in_v0;
  int iVar1;
  undefined4 uVar2;
  MATRIX *r0;
  
  r0 = (MATRIX *)(param_1 + 0x10);
  iVar1 = *(int *)(in_v0 + 0x28);
  gte_ReadRotMatrix(r0);
  r0[1].m[0][1] = -1;
  r0[1].m[0][2] = 4;
  r0[1].m[0][0] = 0;
  *(undefined4 *)(r0[1].m[1] + 1) = 0x28;
  *(int *)r0[1].m[2] = iVar1 * 0x201;
  uVar2 = gte_stH();
  iVar1 = resident_annular_glow_setup_8008cd80(r0,*(undefined4 *)(param_1 + 0xc),uVar2);
  if (iVar1 != 0) {
    resident_annular_glow_draw_8008cefc(param_1,r0,3,0x155);
    gte_SetRotMatrix(r0);
    gte_SetTransMatrix(r0);
  }
  return;
}



/* 8008d244 */
/* upstream candidate. invokes gte_ReadRotMatrix, gte_SetRotMatrix, gte_SetTransMatrix, gte_stH */


void resident_draw_small_annular_glow_8008d244(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  MATRIX *r0;
  
  r0 = (MATRIX *)(param_1 + 0x10);
  iVar1 = *(int *)(iGp000002ec + 0x28);
  gte_ReadRotMatrix(r0);
  r0[1].m[0][1] = -1;
  r0[1].m[0][2] = 2;
  r0[1].m[0][0] = 0;
  *(undefined4 *)(r0[1].m[1] + 1) = 0x24;
  *(int *)r0[1].m[2] = iVar1 * 0x201;
  uVar2 = gte_stH();
  iVar1 = resident_annular_glow_setup_8008cd80(r0,*(undefined4 *)(param_1 + 0xc),uVar2);
  if (iVar1 != 0) {
    resident_annular_glow_draw_8008cefc(param_1,r0,5,0x13e);
    gte_SetRotMatrix(r0);
    gte_SetTransMatrix(r0);
  }
  return;
}



/* 8008d248 */
/* unresolved. invokes gte_ReadRotMatrix, gte_SetRotMatrix, gte_SetTransMatrix, gte_stH */


void resident_entry_8008d248(int param_1)

{
  int in_v0;
  int iVar1;
  undefined4 uVar2;
  MATRIX *r0;
  
  r0 = (MATRIX *)(param_1 + 0x10);
  iVar1 = *(int *)(in_v0 + 0x28);
  gte_ReadRotMatrix(r0);
  r0[1].m[0][1] = -1;
  r0[1].m[0][2] = 2;
  r0[1].m[0][0] = 0;
  *(undefined4 *)(r0[1].m[1] + 1) = 0x24;
  *(int *)r0[1].m[2] = iVar1 * 0x201;
  uVar2 = gte_stH();
  iVar1 = resident_annular_glow_setup_8008cd80(r0,*(undefined4 *)(param_1 + 0xc),uVar2);
  if (iVar1 != 0) {
    resident_annular_glow_draw_8008cefc(param_1,r0,5,0x13e);
    gte_SetRotMatrix(r0);
    gte_SetTransMatrix(r0);
  }
  return;
}



/* 8008d348 */
/* upstream candidate. invokes gte_ReadRotMatrix, gte_SetRotMatrix, gte_SetTransMatrix, gte_stH */


void resident_draw_paired_annular_glows_8008d348(int param_1)

{
  int iVar1;
  MATRIX *r0;
  undefined4 uVar2;
  undefined4 uVar3;
  
  r0 = (MATRIX *)(param_1 + 0x10);
  iVar1 = *(int *)(iGp000002ec + 0x28);
  uVar3 = gte_stH();
  uVar2 = *(undefined4 *)(param_1 + 0xc);
  gte_ReadRotMatrix(r0);
  r0[1].m[0][0] = 0x28;
  r0[1].m[0][1] = -0xf;
  r0[1].m[0][2] = 0;
  *(undefined4 *)(r0[1].m[1] + 1) = 0x25;
  *(int *)r0[1].m[2] = iVar1 * 0x1ff;
  iVar1 = resident_annular_glow_setup_8008cd80(r0,uVar2,uVar3);
  if (iVar1 != 0) {
    resident_annular_glow_draw_8008cefc(param_1,r0,3,0xfffffec2);
    gte_SetRotMatrix(r0);
    gte_SetTransMatrix(r0);
    iVar1 = *(int *)r0[1].m[2];
    r0[1].m[0][0] = -r0[1].m[0][0];
    *(int *)r0[1].m[2] = 1000 - iVar1;
    iVar1 = resident_annular_glow_setup_8008cd80(r0,uVar2,uVar3);
    if (iVar1 != 0) {
      resident_annular_glow_draw_8008cefc(param_1,r0,3,0x13e);
      gte_SetRotMatrix(r0);
      gte_SetTransMatrix(r0);
    }
  }
  return;
}



/* 8008d34c */
/* unresolved. invokes gte_ReadRotMatrix, gte_SetRotMatrix, gte_SetTransMatrix, gte_stH */


void resident_entry_8008d34c(int param_1)

{
  int in_v0;
  int iVar1;
  MATRIX *r0;
  undefined4 uVar2;
  undefined4 uVar3;
  
  r0 = (MATRIX *)(param_1 + 0x10);
  iVar1 = *(int *)(in_v0 + 0x28);
  uVar3 = gte_stH();
  uVar2 = *(undefined4 *)(param_1 + 0xc);
  gte_ReadRotMatrix(r0);
  r0[1].m[0][0] = 0x28;
  r0[1].m[0][1] = -0xf;
  r0[1].m[0][2] = 0;
  *(undefined4 *)(r0[1].m[1] + 1) = 0x25;
  *(int *)r0[1].m[2] = iVar1 * 0x1ff;
  iVar1 = resident_annular_glow_setup_8008cd80(r0,uVar2,uVar3);
  if (iVar1 != 0) {
    resident_annular_glow_draw_8008cefc(param_1,r0,3,0xfffffec2);
    gte_SetRotMatrix(r0);
    gte_SetTransMatrix(r0);
    iVar1 = *(int *)r0[1].m[2];
    r0[1].m[0][0] = -r0[1].m[0][0];
    *(int *)r0[1].m[2] = 1000 - iVar1;
    iVar1 = resident_annular_glow_setup_8008cd80(r0,uVar2,uVar3);
    if (iVar1 != 0) {
      resident_annular_glow_draw_8008cefc(param_1,r0,3,0x13e);
      gte_SetRotMatrix(r0);
      gte_SetTransMatrix(r0);
    }
  }
  return;
}



/* 8008d4e8 */
/* upstream candidate. invokes gte_ldVXY0, gte_ldVZ0, gte_rtps_b, gte_stH, gte_stSZ3, gte_stsxy, trap */


void resident_projected_glow_8008d4e8(int *param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  uint *puVar4;
  long *r0;
  int iVar5;
  
  gte_ldVXY0(0);
  gte_ldVZ0(0xffffffe2);
  r0 = param_1 + 4;
  puVar4 = (uint *)param_1[1];
  gte_rtps_b();
  puVar4[5] = 0x37203f;
  *(undefined2 *)(puVar4 + 7) = 0x3f20;
  puVar4[3] = 0x46562020;
  *(undefined2 *)(puVar4 + 9) = 0x3f3f;
  puVar4[1] = 0x2e838383;
  gte_stsxy(r0);
  iVar3 = gte_stSZ3();
  iVar2 = gte_stH();
  iVar3 = iVar3 >> (param_1[3] & 0x1fU);
  if (iVar3 - 0x1fU < 0x77d9) {
    iVar5 = (iVar2 << 3) / iVar3;
    if (iVar3 == 0) {
      trap(0x1c00);
    }
    if ((iVar3 == -1) && (iVar2 << 3 == -0x80000000)) {
      trap(0x1800);
    }
    if (iVar5 < 3) {
      iVar5 = 3;
    }
    iVar2 = (iVar3 >> 3) * 4;
    *puVar4 = *(uint *)(iVar2 + *param_1) | 0x9000000;
    *(uint *)(iVar2 + *param_1) = (uint)puVar4 & 0xffffff;
    param_1[1] = (int)(puVar4 + 10);
    sVar1 = (short)(iVar5 >> 1);
    *(short *)(param_1 + 4) = *(short *)(param_1 + 4) - sVar1;
    *(short *)((int)r0 + 2) = *(short *)((int)r0 + 2) - sVar1;
    *(undefined2 *)(puVar4 + 2) = *(undefined2 *)(param_1 + 4);
    *(undefined2 *)((int)puVar4 + 10) = *(undefined2 *)((int)r0 + 2);
    sVar1 = (short)iVar5;
    *(short *)(puVar4 + 4) = *(short *)(param_1 + 4) + sVar1;
    *(undefined2 *)((int)puVar4 + 0x12) = *(undefined2 *)((int)r0 + 2);
    *(undefined2 *)(puVar4 + 6) = *(undefined2 *)(param_1 + 4);
    *(short *)((int)puVar4 + 0x1a) = *(short *)((int)r0 + 2) + sVar1;
    *(short *)(puVar4 + 8) = *(short *)(param_1 + 4) + sVar1;
    *(short *)((int)puVar4 + 0x22) = *(short *)((int)r0 + 2) + sVar1;
  }
  return;
}



/* 8008d678 */
/* upstream candidate. loop / invokes gte_dpcs_b, gte_ldIR0, gte_ldRGB, gte_ldVXY0, gte_ldVZ0, gte_ldfcdir, gte_rtps, gte_stH, gte_stRGB2, gte_stSXY2, gte_stSZ3, trap */


void resident_draw_sun_cross_8008d678(int *param_1)

{
  undefined2 uVar1;
  uint uVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  uint *puVar6;
  uint uVar7;
  uint *puVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  
  gte_ldfcdir(0,0,0);
  gte_ldRGB(0xc04343);
  gte_ldIR0(0x45e);
  puVar8 = (uint *)param_1[1];
  gte_dpcs_b();
  puVar8[0x11] = (uint)(puVar8 + 0x22) & 0xffffff | 0x10000000;
  puVar8[1] = 0x3a010101;
  puVar8[0x12] = 0x3a010101;
  puVar8[0x22] = (uint)(puVar8 + 0x33) & 0xffffff | 0x10000000;
  puVar8[0x23] = 0x3a010101;
  *puVar8 = (uint)(puVar8 + 0x11) & 0xffffff | 0x10000000;
  param_1[0xb] = 0xc04343;
  iVar11 = gte_stRGB2();
  param_1[0xc] = iVar11;
  gte_ldVXY0(0);
  gte_ldVZ0(0xffffffe0);
  gte_rtps();
  iVar11 = 0;
  puVar6 = puVar8;
  do {
    puVar6[0xf] = 0x3a010101;
    puVar6[0xd] = 0x3a010101;
    puVar6[9] = 0x3a010101;
    puVar6[7] = 0x3a010101;
    puVar6[5] = 0x3a010101;
    iVar11 = iVar11 + 1;
    puVar6 = puVar6 + 0x11;
  } while (iVar11 < 3);
  gte_stSXY2();
  iVar11 = gte_stSZ3();
  iVar9 = gte_stH();
  iVar11 = iVar11 >> (param_1[3] & 0x1fU);
  if (iVar11 - 0x1fU < 0x77d9) {
    if (iVar11 == 0) {
      trap(0x1c00);
    }
    if ((iVar11 == -1) && (iVar9 * 0x1e == -0x80000000)) {
      trap(0x1800);
    }
    param_1[10] = (iVar9 * 0x1e) / iVar11;
    iVar11 = (iVar11 >> 3) * 4 + *param_1;
    uVar7 = iVar11 + 2;
    uVar10 = uVar7 & 3;
    uVar2 = (int)puVar8 + 0x8aU & 3;
    puVar6 = (uint *)(((int)puVar8 + 0x8aU) - uVar2);
    *puVar6 = *puVar6 & -1 << (uVar2 + 1) * 8 |
              (*(int *)(uVar7 - uVar10) << (3 - uVar10) * 8 |
              0xffffffffU >> (uVar10 + 1) * 8 & 0x3a010101) >> (3 - uVar2) * 8;
    uVar7 = iVar11 + 2;
    uVar10 = uVar7 & 3;
    puVar6 = (uint *)(uVar7 - uVar10);
    *puVar6 = *puVar6 & -1 << (uVar10 + 1) * 8 | (uint)((int)puVar8 << 8) >> (3 - uVar10) * 8;
    param_1[1] = (int)(puVar8 + 0x33);
    if (param_1[10] < 8) {
      param_1[10] = 8;
    }
    iVar11 = 0;
    uVar7 = param_1[6];
    uVar10 = param_1[0xc];
    puVar6 = puVar8;
    do {
      puVar6[0xc] = uVar7;
      puVar6[4] = uVar7;
      puVar6[0xb] = uVar10;
      puVar6[3] = uVar10;
      if (iVar11 == 1) {
        uVar10 = param_1[0xb];
      }
      iVar11 = iVar11 + 1;
      puVar6 = puVar6 + 0x11;
    } while (iVar11 < 3);
    iVar11 = param_1[10] >> 4;
    if (iVar11 == 0) {
      iVar11 = 1;
    }
    sVar3 = *(short *)(param_1 + 6);
    sVar4 = (short)param_1[10];
    *(short *)(puVar8 + 10) = sVar3 - sVar4;
    *(short *)(puVar8 + 2) = sVar3 - sVar4;
    sVar3 = *(short *)((int)param_1 + 0x1a) - sVar4;
    *(short *)((int)puVar8 + 0x2a) = sVar3;
    *(short *)((int)puVar8 + 10) = sVar3;
    sVar3 = *(short *)(param_1 + 6);
    *(short *)(puVar8 + 0x10) = sVar3 + sVar4;
    *(short *)(puVar8 + 8) = sVar3 + sVar4;
    sVar4 = *(short *)((int)param_1 + 0x1a) + sVar4;
    *(short *)((int)puVar8 + 0x42) = sVar4;
    *(short *)((int)puVar8 + 0x22) = sVar4;
    sVar4 = (short)iVar11;
    *(short *)(puVar8 + 6) = *(short *)(param_1 + 6) + sVar4;
    *(short *)((int)puVar8 + 0x1a) = *(short *)((int)param_1 + 0x1a) - sVar4;
    *(short *)(puVar8 + 0xe) = *(short *)(param_1 + 6) - sVar4;
    *(short *)((int)puVar8 + 0x3a) = *(short *)((int)param_1 + 0x1a) + sVar4;
    sVar3 = *(short *)(param_1 + 6);
    sVar5 = (short)(param_1[10] >> 1);
    *(short *)(puVar8 + 0x1b) = sVar3 + sVar5;
    *(short *)(puVar8 + 0x13) = sVar3 + sVar5;
    sVar3 = *(short *)((int)param_1 + 0x1a) - sVar5;
    *(short *)((int)puVar8 + 0x6e) = sVar3;
    *(short *)((int)puVar8 + 0x4e) = sVar3;
    sVar3 = *(short *)(param_1 + 6);
    *(short *)(puVar8 + 0x21) = sVar3 - sVar5;
    *(short *)(puVar8 + 0x19) = sVar3 - sVar5;
    sVar5 = *(short *)((int)param_1 + 0x1a) + sVar5;
    *(short *)((int)puVar8 + 0x86) = sVar5;
    *(short *)((int)puVar8 + 0x66) = sVar5;
    *(short *)(puVar8 + 0x17) = *(short *)(param_1 + 6) - sVar4;
    *(short *)((int)puVar8 + 0x5e) = *(short *)((int)param_1 + 0x1a) - sVar4;
    *(short *)(puVar8 + 0x1f) = *(short *)(param_1 + 6) + sVar4;
    *(short *)((int)puVar8 + 0x7e) = *(short *)((int)param_1 + 0x1a) + sVar4;
    iVar11 = param_1[10];
    uVar1 = *(undefined2 *)(param_1 + 6);
    *(undefined2 *)(puVar8 + 0x30) = uVar1;
    *(undefined2 *)(puVar8 + 0x28) = uVar1;
    sVar3 = *(short *)(param_1 + 6);
    sVar4 = (short)(iVar11 >> 2);
    *(short *)(puVar8 + 0x2c) = sVar3 - sVar4;
    *(short *)(puVar8 + 0x24) = sVar3 - sVar4;
    sVar3 = *(short *)(param_1 + 6);
    *(short *)(puVar8 + 0x32) = sVar3 + sVar4;
    *(short *)(puVar8 + 0x2a) = sVar3 + sVar4;
    uVar1 = *(undefined2 *)((int)param_1 + 0x1a);
    *(undefined2 *)((int)puVar8 + 0xca) = uVar1;
    *(undefined2 *)((int)puVar8 + 0xb2) = uVar1;
    *(undefined2 *)((int)puVar8 + 0xaa) = uVar1;
    *(undefined2 *)((int)puVar8 + 0x92) = uVar1;
    *(short *)((int)puVar8 + 0xa2) = *(short *)((int)param_1 + 0x1a) - sVar4;
    *(short *)((int)puVar8 + 0xc2) = *(short *)((int)param_1 + 0x1a) + sVar4;
  }
  return;
}



/* 8008d9f4 */
/* upstream candidate. loop / invokes gte_avsz4_b, gte_dpcs, gte_ldIR0, gte_ldRGB, gte_ldVXY0, gte_ldVXY1, gte_ldVXY2, gte_ldVZ0, gte_ldVZ1, gte_ldVZ2, gte_ldfcdir, gte_ldv0, gte_rtps_b, gte_rtpt_b, gte_stFLAG, gte_stOTZ, gte_stRGB2, gte_stSXY0, gte_stSXY1, gte_stSXY2 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_draw_cloud_layers_8008d9f4(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint *puVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  undefined4 uVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  uint uVar12;
  SVECTOR *r0;
  uint *puVar13;
  uint uVar14;
  uint *puVar15;
  uint *puVar16;
  int iVar17;
  int iVar18;
  undefined4 *puVar19;
  SVECTOR *pSVar20;
  SVECTOR *pSVar21;
  int *piVar22;
  
  puVar16 = _DAT_1f800004;
  r0 = (SVECTOR *)&DAT_1f80001c;
  uVar14 = 0;
  piVar22 = (int *)&DAT_1f800000;
  iVar17 = _DAT_1f80000c >> 0xc;
  iVar1 = *(int *)(iGp000002e0 + 0x268);
  do {
    iVar2 = uVar14 * 4;
    puVar4 = (uint *)(iVar2 + iVar1 + 8);
    uVar6 = *puVar4;
    uVar9 = (uVar6 << 8) >> 0x18;
    uVar14 = uVar14 + 1;
    *(int *)(&DAT_1f800054 + iVar2) = *(short *)puVar4 - iVar17 >> (uVar14 & 0x1f);
    if (0x80 < uVar9) {
      uVar9 = 0x80;
    }
    *(uint *)(&DAT_1f80005c + iVar2) = -(uVar6 >> 0x19);
    *(uint *)(&DAT_1f80004c + iVar2) = uVar9;
  } while ((int)uVar14 < 2);
  uVar14 = *(uint *)(iVar1 + 0x14);
  _DAT_1f800048 = uVar14 & 0xffffff | 0x2e000000;
  iVar1 = 0x39;
  if ((int)uVar14 >> 0x18 != 0) {
    iVar1 = 0x59;
  }
  gte_ldfcdir(0,0,0);
  iVar17 = 0;
  uVar14 = iVar1 << 0x10;
  iVar2 = 0x59;
  pSVar20 = r0;
  do {
    iVar5 = piVar22[2] >> 0xd;
    iVar3 = piVar22[4] >> 0xd;
    if (iVar17 == 0) {
      iVar5 = iVar5 + (piVar22[2] >> 0xf);
      iVar3 = iVar3 + (piVar22[4] >> 0xf);
    }
    iVar18._0_2_ = pSVar20[7].vx;
    iVar18._2_2_ = pSVar20[7].vy;
    uVar6._0_2_ = r0[5].vz;
    uVar6._2_2_ = r0[5].pad;
    iVar7 = iVar18 >> 2;
    if (iVar7 < 0x1000) {
      if (0 < iVar7) {
        gte_ldRGB(uVar6);
        gte_ldIR0(iVar7);
        gte_dpcs();
        uVar6 = gte_stRGB2();
      }
      if ((uVar6 & 0xffffff) != 0) {
        gte_ldRGB(uVar6);
        r0[5].vx = (short)uVar6;
        r0[5].vy = (short)(uVar6 >> 0x10);
        uVar9._0_2_ = pSVar20[6].vx;
        uVar9._2_2_ = pSVar20[6].vy;
        puVar19 = *(undefined4 **)((int)register0x00000070 + 0x41c);
        if (0 < (int)uVar9) {
          puVar4 = puVar16 + 9;
          puVar15 = puVar16;
          pSVar21 = pSVar20;
          do {
            uVar8 = *puVar19;
            r0->vy = (short)iVar18;
            r0->vx = ((short)uVar8 - (short)iVar5 & 0x7fffU) + 0xc000;
            r0->vz = ((short)((uint)uVar8 >> 0x10) - (short)iVar3 & 0x7fffU) + 0xc000;
            gte_ldv0(r0);
            iVar7 = (uVar9 & 7) * 0x10 + 0x26a;
            gte_rtps_b();
            iVar10 = *(int *)&r0->vz;
            if ((uVar9 & 1) != 0) {
              iVar7 = -iVar7;
            }
            *(int *)&r0[3].vz = iVar7 + iVar10;
            *(int *)&r0[2].vz = iVar7 + iVar10;
            iVar7 = *(int *)r0;
            r0[1].vz = (short)iVar10;
            r0[1].pad = (short)((uint)iVar10 >> 0x10);
            iVar10 = iVar7 + (uVar9 & 0xf) * 0x10 + 0x555;
            r0[2].vx = (short)iVar7;
            r0[2].vy = (short)((uint)iVar7 >> 0x10);
            *(int *)(r0 + 3) = iVar10;
            *(int *)(r0 + 1) = iVar10;
            iVar7 = gte_stFLAG();
            puVar13 = puVar4;
            puVar16 = puVar15;
            if (-1 < iVar7) {
              uVar6 = gte_stSXY2();
              iVar7 = (int)(short)uVar6;
              if (iVar7 < 0) {
                iVar7 = -iVar7;
              }
              iVar10 = (int)uVar6 >> 0x10;
              if (iVar7 < 0xf1) {
                if (iVar10 < 0) {
                  iVar10 = -iVar10;
                }
                if (iVar10 < 0xc9) {
                  gte_ldVXY0(r0 + 1);
                  gte_ldVZ0(&r0[1].vz);
                  gte_ldVXY1(r0 + 2);
                  gte_ldVZ1(&r0[2].vz);
                  gte_ldVXY2(r0 + 3);
                  gte_ldVZ2(&r0[3].vz);
                  puVar4[-7] = uVar6;
                  gte_rtpt_b();
                  iVar7 = iVar17 * 0x40 + 0x4dd6;
                  if (0 < iVar18) {
                    iVar7 = iVar17 * 0x40 + 0x4e56;
                  }
                  uVar11 = (uVar9 & 3) * 0x20;
                  uVar12 = (uVar9 & 3) * 0x40;
                  puVar4[-6] = iVar7 << 0x10 | uVar11 | 0x2000;
                  uVar6 = iVar7 << 0x10 | uVar12;
                  puVar4[-4] = uVar14 | uVar11 + 0x1f | 0x2000;
                  *(ushort *)(puVar4 + -2) = (ushort)uVar11 | 0x2f00;
                  *(ushort *)puVar4 = (ushort)(uVar11 + 0x1f) | 0x2f00;
                  r0[0xc].vz = (short)uVar6;
                  r0[0xc].pad = (short)(uVar6 >> 0x10);
                  uVar6 = uVar14 | uVar12 + 0x3f;
                  r0[0xd].vz = (short)uVar6;
                  r0[0xd].pad = (short)(uVar6 >> 0x10);
                  r0[0xe].vz = (ushort)uVar12 | 0x1f00;
                  r0[0xf].vz = (ushort)(uVar12 + 0x3f) | 0x1f00;
                  iVar7 = gte_stFLAG();
                  if (-1 < iVar7) {
                    gte_avsz4_b();
                    uVar6 = 0x9000000;
                    if (iVar1 == iVar2) {
                      uVar6 = 0xa000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
                      puVar4[1] = 0xe1000220;
                    }
                    iVar7 = gte_stOTZ();
                    if (iVar7 < 0x22d) {
                      if (iVar7 < 300) goto LAB_8008ddd4;
                      gte_ldIR0((0x22c - iVar7) * 0x10);
                      gte_dpcs();
                      gte_stRGB2();
                    }
                    else {
                      puVar4[-8] = *(uint *)(r0 + 5);
                      if (0xffe < iVar7) {
                        iVar7 = 0xffe;
                      }
                    }
                    *puVar15 = *(uint *)(iVar7 * 4 + *piVar22) | uVar6;
                    *(uint *)(iVar7 * 4 + *piVar22) = (uint)puVar15 & 0xffffff;
                    if (iVar7 < 0x600) {
                      uVar6 = *(uint *)&r0[0xd].vz;
                      puVar4[-6] = *(uint *)&r0[0xc].vz;
                      puVar4[-4] = uVar6;
                      uVar6 = *(uint *)&r0[0xf].vz;
                      puVar4[-2] = *(uint *)&r0[0xe].vz;
                      *puVar4 = uVar6;
                    }
                    gte_stSXY0();
                    gte_stSXY1();
                    gte_stSXY2();
                    puVar13 = puVar4 + 10;
                    puVar16 = puVar15 + 10;
                    if (iVar1 == iVar2) {
                      puVar13 = puVar4 + 0xb;
                      puVar16 = puVar15 + 0xb;
                    }
                  }
                }
              }
            }
LAB_8008ddd4:
            uVar9 = uVar9 - 1;
            puVar19 = puVar19 + 1;
            iVar18 = iVar18 + *(int *)(pSVar21 + 8);
            puVar4 = puVar13;
            puVar15 = puVar16;
          } while (0 < (int)uVar9);
        }
      }
    }
    iVar17 = iVar17 + 1;
    pSVar20 = (SVECTOR *)&pSVar20->vz;
    if (1 < iVar17) {
      piVar22[1] = (int)puVar16;
      return;
    }
  } while( true );
}



/* 8008de18 */
/* upstream candidate. invokes VectorNormalSS, gte_gpl12, gte_ldIR0, gte_ldIR1, gte_ldIR2, gte_ldMAC1, gte_ldMAC2, gte_stMAC1, gte_stMAC2 */


void resident_beam_quad_corners_8008de18(int param_1,SVECTOR *param_2)

{
  short sVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 uVar7;
  
  sVar1 = param_2[1].pad;
  sVar2 = param_2[1].vy;
  param_2->vx = param_2[1].vz - param_2[1].vx;
  param_2->vy = sVar1 - sVar2;
  iVar3._0_2_ = param_2->vx;
  iVar3._2_2_ = param_2->vy;
  param_2->vz = 0;
  if (iVar3 == 0) {
    param_2->vx = 0x1000;
  }
  else {
    VectorNormalSS(param_2,param_2);
  }
  iVar4._0_2_ = param_2[2].vx;
  iVar4._2_2_ = param_2[2].vy;
  if (iVar4 == 0) {
    uVar5._0_2_ = param_2[1].vx;
    uVar5._2_2_ = param_2[1].vy;
    *(undefined4 *)(param_1 + 0x10) = uVar5;
    *(undefined4 *)(param_1 + 8) = uVar5;
  }
  else {
    gte_ldIR0(iVar4);
    gte_ldMAC1((uint)(ushort)param_2[1].vx);
    gte_ldMAC2((uint)(ushort)param_2[1].vy);
    gte_ldIR1(-(int)param_2->vy - (int)param_2->vx);
    gte_ldIR2((int)param_2->vx - (int)param_2->vy);
    gte_gpl12();
    uVar5 = gte_stMAC1();
    *(short *)(param_1 + 8) = (short)uVar5;
    uVar5 = gte_stMAC2();
    *(short *)(param_1 + 10) = (short)uVar5;
    gte_ldMAC1((uint)(ushort)param_2[1].vx);
    gte_ldMAC2((uint)(ushort)param_2[1].vy);
    gte_ldIR1(-(int)param_2->vx + (int)param_2->vy);
    gte_ldIR2(-(int)param_2->vx - (int)param_2->vy);
    gte_gpl12();
    uVar5 = gte_stMAC1();
    *(short *)(param_1 + 0x10) = (short)uVar5;
    uVar5 = gte_stMAC2();
    *(short *)(param_1 + 0x12) = (short)uVar5;
  }
  iVar6._0_2_ = param_2[2].vz;
  iVar6._2_2_ = param_2[2].pad;
  if (iVar6 == 0) {
    uVar7._0_2_ = param_2[1].vz;
    uVar7._2_2_ = param_2[1].pad;
    *(undefined4 *)(param_1 + 0x20) = uVar7;
    *(undefined4 *)(param_1 + 0x18) = uVar7;
  }
  else {
    gte_ldIR0(iVar6);
    gte_ldMAC1((uint)(ushort)param_2[1].vz);
    gte_ldMAC2((uint)(ushort)param_2[1].pad);
    gte_ldIR1((int)param_2->vx - (int)param_2->vy);
    gte_ldIR2((int)param_2->vx + (int)param_2->vy);
    gte_gpl12();
    uVar5 = gte_stMAC1();
    *(short *)(param_1 + 0x18) = (short)uVar5;
    uVar5 = gte_stMAC2();
    *(short *)(param_1 + 0x1a) = (short)uVar5;
    gte_ldMAC1((uint)(ushort)param_2[1].vz);
    gte_ldMAC2((uint)(ushort)param_2[1].pad);
    gte_ldIR1((int)param_2->vx + (int)param_2->vy);
    gte_ldIR2((int)param_2->vy - (int)param_2->vx);
    gte_gpl12();
    uVar5 = gte_stMAC1();
    *(short *)(param_1 + 0x20) = (short)uVar5;
    uVar5 = gte_stMAC2();
    *(short *)(param_1 + 0x22) = (short)uVar5;
  }
  return;
}



/* 8008e038 */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_dpcs, gte_ldH, gte_ldIR0, gte_ldRGB, gte_ldTRZ, gte_ldVXY0, gte_ldVZ0, gte_ldfcdir, gte_ldv0, gte_ldv1, gte_ldv2, gte_rtpt_b, gte_rtv0_b, gte_stFLAG, gte_stMAC1, gte_stMAC2, gte_stMAC3, gte_stRGB2, gte_stSXY1, gte_stSXY2, gte_stSZ2, gte_stSZ3, trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_draw_speed_streaks_8008e038(void)

{
  uint *puVar1;
  int iVar2;
  uint *puVar3;
  uint *puVar4;
  int iVar5;
  uint uVar6;
  short *psVar7;
  int *piVar8;
  uint uVar9;
  undefined4 uVar10;
  short *psVar11;
  uint uVar12;
  uint *puVar13;
  short *psVar14;
  int iVar15;
  int iVar16;
  undefined *puVar17;
  int iVar18;
  int iVar19;
  undefined auStack_48 [32];
  
  puVar17 = auStack_48;
  psVar11 = (short *)&DAT_1f80001c;
  iVar2 = *(int *)(iGp000002e0 + 0x28);
  piVar8 = (int *)&DAT_1f800000;
  iVar18 = *(int *)(iVar2 + 0x9c) >> 7;
  iVar16 = *(int *)(iVar2 + 0xa0) >> 7;
  iVar15 = *(int *)(iVar2 + 0xa4) >> 7;
  iVar2 = iVar18;
  if (iVar18 < 0) {
    iVar2 = -iVar18;
  }
  iVar19 = iVar16;
  if (iVar16 < 0) {
    iVar19 = -iVar16;
  }
  iVar5 = iVar15;
  if (iVar15 < 0) {
    iVar5 = -iVar15;
  }
  iVar5 = iVar2 + iVar19 + iVar5;
  _DAT_1f80001c = (undefined2)iVar18;
  _DAT_1f80001e = (undefined2)iVar16;
  _DAT_1f800020 = (undefined2)iVar15;
  if (iVar5 - 0x200U < 0x2e01) {
    uVar9 = 0x2e0f0f0f;
    gte_ldfcdir(0,0,0);
    gte_ldRGB(0x2e0f0f0f);
    iVar2 = (0x800 - iVar5) * 4;
    if (0 < iVar2) {
      gte_ldIR0(iVar2);
      gte_dpcs();
      uVar9 = gte_stRGB2();
      gte_ldRGB(uVar9);
    }
    iVar2 = iGp000002e0;
    gte_SetRotMatrix((MATRIX *)(iGp000002e0 + 0x2c));
    gte_ldVXY0(0);
    uVar10 = 0x1000;
    gte_ldVZ0(0x1000);
    puVar13 = (uint *)piVar8[1];
    psVar7 = *(short **)((int)register0x00000070 + 0x41c);
    gte_rtv0_b();
    iVar16 = *(short *)((int)piVar8 + 0x1a) * 0x8c;
    iVar15 = gte_stMAC1();
    iVar19 = -iVar15 - (piVar8[2] >> 9);
    iVar15 = gte_stMAC2();
    iVar18 = -iVar15 - (piVar8[3] >> 9);
    iVar15 = gte_stMAC3();
    iVar15 = -iVar15 - (piVar8[4] >> 9);
    gte_SetRotMatrix((MATRIX *)(iVar2 + 0x4c));
    gte_ldTRZ(uVar10);
    iVar2 = iVar5 + -0x800 >> 8;
    if (iVar2 < 0) {
      iVar2 = 0;
    }
    else if (10 < iVar2) {
      iVar2 = 10;
    }
    gte_ldH(0xa0 - iVar2);
    uVar12 = 0;
    psVar14 = psVar7 + 2;
    puVar3 = puVar13 + 1;
    do {
      psVar11[4] = (*psVar7 + (short)iVar19 & 0x3fffU) + 0xe000;
      psVar11[5] = (psVar14[-1] + (short)iVar18 & 0x3fffU) + 0xe000;
      psVar11[6] = (*psVar14 + (short)iVar15 & 0x3fffU) + 0xe000;
      gte_ldv0((SVECTOR *)(psVar11 + 4));
      psVar11[8] = psVar11[4] - *psVar11;
      psVar11[9] = psVar11[5] - psVar11[1];
      psVar11[10] = psVar11[6] - psVar11[2];
      psVar11[0xc] = psVar11[4] + *psVar11;
      psVar11[0xd] = psVar11[5] + psVar11[1];
      psVar11[0xe] = psVar11[6] + psVar11[2];
      gte_ldv1((SVECTOR *)(psVar11 + 8));
      gte_ldv2((SVECTOR *)(psVar11 + 0xc));
      *puVar13 = (uint)(puVar13 + 10) & 0xffffff | 0x9000000;
      gte_rtpt_b();
      uVar6 = (uVar12 & 0x70) * 2;
      puVar3[4] = uVar6 + 0x3f | 0x37c000;
      puVar4 = (uint *)0xffffff00;
      puVar3[2] = uVar6 | 0x40d6c000;
      *(ushort *)(puVar3 + 6) = (ushort)uVar6 | 0xff00;
      *(ushort *)(puVar3 + 8) = (ushort)(uVar6 + 0x3f) | 0xff00;
      iVar2 = gte_stFLAG();
      if (-1 < iVar2) {
        gte_stSXY1();
        iVar2 = (int)psVar11[0x14];
        if (iVar2 < 0) {
          iVar2 = -iVar2;
        }
        if (iVar2 < 0xf1) {
          iVar2 = (int)psVar11[0x15];
          if (iVar2 < 0) {
            iVar2 = -iVar2;
          }
          if (iVar2 < 0xc9) {
            *puVar3 = uVar9;
            gte_stSXY2();
            iVar2 = gte_stSZ2();
            if (iVar2 == 0) {
              *(undefined4 *)(psVar11 + 0x18) = 0;
            }
            else {
              if (iVar2 == 0) {
                trap(0x1c00);
              }
              if ((iVar2 == -1) && (iVar16 == -0x80000000)) {
                trap(0x1800);
              }
              *(int *)(psVar11 + 0x18) = iVar16 / iVar2;
            }
            iVar2 = gte_stSZ3();
            if (iVar2 == 0) {
              *(undefined4 *)(psVar11 + 0x1a) = 0;
            }
            else {
              if (iVar2 == 0) {
                trap(0x1c00);
              }
              if ((iVar2 == -1) && (iVar16 == -0x80000000)) {
                trap(0x1800);
              }
              *(int *)(psVar11 + 0x1a) = iVar16 / iVar2;
            }
            *(short **)(puVar17 + 0x10) = psVar7;
            *(int **)(puVar17 + 0x14) = piVar8;
            *(uint *)(puVar17 + 0x18) = uVar9;
            puVar4 = puVar13;
            resident_beam_quad_corners_8008de18(puVar13,psVar11 + 0x10);
            puVar3 = puVar3 + 10;
            puVar13 = puVar13 + 10;
            uVar9 = *(uint *)(puVar17 + 0x18);
            piVar8 = *(int **)(puVar17 + 0x14);
            psVar7 = *(short **)(puVar17 + 0x10);
          }
        }
      }
      uVar12 = uVar12 + 1;
      psVar14 = psVar14 + 4;
      psVar7 = psVar7 + 4;
    } while ((int)uVar12 < 0x10);
    puVar3 = (uint *)piVar8[1];
    if (puVar3 != puVar13) {
      iVar2 = *piVar8;
      uVar9 = iVar2 + 0x72;
      uVar12 = uVar9 & 3;
      uVar6 = (int)puVar13 - 0x26U & 3;
      puVar1 = (uint *)(((int)puVar13 - 0x26U) - uVar6);
      *puVar1 = *puVar1 & -1 << (uVar6 + 1) * 8 |
                (*(int *)(uVar9 - uVar12) << (3 - uVar12) * 8 |
                (uint)puVar4 & 0xffffffffU >> (uVar12 + 1) * 8) >> (3 - uVar6) * 8;
      uVar9 = iVar2 + 0x72;
      uVar12 = uVar9 & 3;
      puVar4 = (uint *)(uVar9 - uVar12);
      *puVar4 = *puVar4 & -1 << (uVar12 + 1) * 8 | (uint)((int)puVar3 << 8) >> (3 - uVar12) * 8;
      piVar8[1] = (int)puVar13;
    }
    gte_ldH((uint)*(ushort *)((int)piVar8 + 0x1a));
    gte_ldTRZ(0);
  }
  return;
}



/* 8008e4f8 */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_dpcs, gte_dpcs_b, gte_ldBFC, gte_ldGFC, gte_ldIR0, gte_ldRFC, gte_ldRGB, gte_ldTRX, gte_ldTRY, gte_ldTRZ, gte_ldVXY0, gte_ldVXY1, gte_ldVXY2, gte_ldVZ0, gte_ldVZ1, gte_ldVZ2, gte_ldfcdir, gte_ldtr, gte_rtps_b, gte_rtpt_b, gte_rtv0, gte_rtv0_b, gte_stMAC1, gte_stMAC2, gte_stMAC3, gte_stR11R12, gte_stR13R21, gte_stR22R23, gte_stR31R32, gte_stR33, gte_stRGB2, gte_stSXY0, gte_stSXY1, gte_stSXY2, gte_stSZ3 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_draw_high_cloud_streaks_8008e4f8(void)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  uint *puVar6;
  int iVar7;
  uint *puVar8;
  int iVar9;
  int iVar10;
  undefined4 *puVar11;
  int iVar12;
  uint *puVar13;
  int iVar14;
  MATRIX *r0;
  ushort uVar15;
  ushort uVar16;
  ushort uVar17;
  int *piVar18;
  
  r0 = (MATRIX *)&DAT_1f80001c;
  piVar18 = (int *)&DAT_1f800000;
  _DAT_1f80001c = gte_stR11R12();
  _DAT_1f800020 = gte_stR13R21();
  _DAT_1f800024 = gte_stR22R23();
  _DAT_1f800028 = gte_stR31R32();
  _DAT_1f80002c = gte_stR33();
  gte_SetRotMatrix((MATRIX *)(iGp000002e0 + 0x2c));
  gte_ldVXY0(0);
  gte_ldVZ0(0x2000);
  gte_rtv0_b();
  iVar14 = piVar18[3] + *(int *)(*(int *)((int)register0x00000070 + 0x33c) + 4) >> 0xe;
  if (iVar14 < 0) {
    iVar14 = 0;
  }
  else if (0x1000 < iVar14) {
    iVar14 = 0x1000;
  }
  uVar4 = gte_stMAC1();
  uVar17 = (short)(-piVar18[2] >> 10) - (short)uVar4;
  uVar4 = gte_stMAC2();
  uVar16 = (short)(-piVar18[3] >> 10) - (short)uVar4;
  uVar4 = gte_stMAC3();
  uVar15 = (short)(-piVar18[4] >> 10) - (short)uVar4;
  gte_SetRotMatrix(r0);
  gte_ldTRZ(0x2000);
  if (0 < iVar14) {
    gte_ldfcdir(0x30,0,0);
    gte_ldRGB(0x6203135f);
    iVar7 = iVar14 * -2 + 0x1080;
    if (iVar7 < 0) {
      iVar7 = 0;
    }
    gte_ldIR0(iVar7);
    puVar8 = (uint *)piVar18[1];
    piVar18[1] = (int)(puVar8 + 4);
    gte_dpcs_b();
    *puVar8 = *(uint *)(*piVar18 + 4) | 0x3000000;
    *(uint *)(*piVar18 + 4) = (uint)puVar8 & 0xffffff;
    puVar8[2] = 0xff88ff60;
    puVar8[3] = 0xf00140;
    gte_stRGB2();
  }
  gte_ldRGB(0x52534333);
  gte_ldRFC(0xc30);
  gte_ldGFC(0xb30);
  gte_ldBFC(0x1f0);
  gte_ldIR0(iVar14);
  iVar14 = piVar18[1];
  puVar11 = *(undefined4 **)((int)register0x00000070 + 0x41c);
  gte_dpcs_b();
  r0[1].m[0][0] = (uVar17 & 0x1fff) - 0x1000;
  r0[1].m[0][1] = (uVar16 & 0x1fff) - 0x1000;
  r0[1].m[0][2] = (uVar15 & 0x1fff) - 0x1000;
  uVar4 = gte_stRGB2();
  gte_ldfcdir(0x30,0x30,0x30);
  gte_ldRGB(uVar4);
  iVar7 = 0;
  do {
    iVar12 = 0;
    iVar10 = iVar14;
    do {
      gte_ldVXY0(r0 + 1);
      gte_ldVZ0(r0[1].m[0] + 2);
      uVar4 = *puVar11;
      puVar11 = puVar11 + 1;
      gte_rtps_b();
      r0[1].m[0][0] = (uVar17 + (short)uVar4 & 0x1fff) - 0x1000;
      r0[1].m[0][1] = (uVar16 + (short)((uint)uVar4 >> 8) & 0x1fff) - 0x1000;
      r0[1].m[0][2] = (uVar15 + (short)((uint)uVar4 >> 0x10) & 0x1fff) - 0x1000;
      iVar9 = gte_stSZ3();
      uVar4 = gte_stSXY2();
      iVar5 = iVar9 + -0x2000;
      *(undefined4 *)(iVar10 + 8) = uVar4;
      if (iVar5 < 0) {
        iVar5 = 0x2000 - iVar9;
      }
      if (0x1000 < iVar5) {
        iVar5 = 0x1000;
      }
      gte_ldIR0(iVar5);
      gte_dpcs();
      *(undefined4 *)(iVar10 + 0xc) = 0x30303;
      uVar4 = gte_stRGB2();
      *(undefined4 *)(iVar10 + 4) = uVar4;
      iVar12 = iVar12 + 4;
      iVar10 = iVar10 + 0x10;
    } while (iVar12 < 0xc);
    iVar7 = iVar7 + 1;
    iVar14 = iVar14 + 0x34;
  } while (iVar7 < 0x40);
  iVar14 = *(int *)((int)register0x00000070 + 0x2e0);
  r0[1].m[0][0] = *(short *)(piVar18 + 5) - *(short *)(*(int *)(iVar14 + 0x28) + 0xac);
  r0[1].m[0][1] = *(short *)((int)piVar18 + 0x16) - *(short *)(*(int *)(iVar14 + 0x28) + 0xae);
  r0[1].m[0][2] = *(short *)(piVar18 + 6) - *(short *)(*(int *)(iVar14 + 0x28) + 0xb0);
  resident_rot_matrix_yxz_t_800308f0((uint)r0 | 0x20,r0 + 2);
  gte_SetRotMatrix(r0 + 2);
  iVar14 = *(int *)((int)register0x00000070 + 0x2e0);
  r0[1].m[0][0] = (short)(*(int *)(*(int *)(iVar14 + 0x28) + 0x9c) >> 9);
  r0[1].m[0][1] = (short)(*(int *)(*(int *)(iVar14 + 0x28) + 0xa0) >> 9);
  r0[1].m[0][2] = (short)(*(int *)(*(int *)(iVar14 + 0x28) + 0xa4) >> 9);
  gte_ldVXY0(r0 + 1);
  gte_ldVZ0(r0[1].m[0] + 2);
  gte_rtv0();
  uVar4 = gte_stMAC1();
  gte_ldTRX(uVar4);
  uVar4 = gte_stMAC2();
  gte_ldTRY(uVar4);
  iVar14 = gte_stMAC3();
  gte_ldTRZ(iVar14 + 0x2000);
  iVar14 = 0;
  puVar8 = (uint *)piVar18[1];
  r0[1].m[0][0] = (uVar17 & 0x1fff) - 0x1000;
  r0[1].m[0][1] = (uVar16 & 0x1fff) - 0x1000;
  puVar11 = *(undefined4 **)((int)register0x00000070 + 0x41c);
  r0[1].m[0][2] = (uVar15 & 0x1fff) - 0x1000;
  uVar4 = *puVar11;
  r0[1].m[1][1] = (uVar17 + (short)uVar4 & 0x1fff) - 0x1000;
  r0[1].m[1][2] = (uVar16 + (short)((uint)uVar4 >> 8) & 0x1fff) - 0x1000;
  r0[1].m[2][0] = (uVar15 + (short)((uint)uVar4 >> 0x10) & 0x1fff) - 0x1000;
  uVar4 = puVar11[1];
  puVar11 = puVar11 + 2;
  r0[1].m[2][2] = (uVar17 + (short)uVar4 & 0x1fff) - 0x1000;
  *(ushort *)&r0[1].field_0x12 = (uVar16 + (short)((uint)uVar4 >> 8) & 0x1fff) - 0x1000;
  *(ushort *)r0[1].t = (uVar15 + (short)((uint)uVar4 >> 0x10) & 0x1fff) - 0x1000;
  do {
    puVar13 = puVar8;
    gte_ldVXY0(r0 + 1);
    gte_ldVZ0(r0[1].m[0] + 2);
    gte_ldVXY1(r0[1].m[1] + 1);
    gte_ldVZ1(r0[1].m + 2);
    gte_ldVXY2(r0[1].m[2] + 2);
    gte_ldVZ2(r0[1].t);
    uVar4 = *puVar11;
    gte_rtpt_b();
    r0[1].m[0][0] = (uVar17 + (short)uVar4 & 0x1fff) - 0x1000;
    r0[1].m[0][1] = (uVar16 + (short)((uint)uVar4 >> 8) & 0x1fff) - 0x1000;
    r0[1].m[0][2] = (uVar15 + (short)((uint)uVar4 >> 0x10) & 0x1fff) - 0x1000;
    uVar4 = puVar11[1];
    r0[1].m[1][1] = (uVar17 + (short)uVar4 & 0x1fff) - 0x1000;
    r0[1].m[1][2] = (uVar16 + (short)((uint)uVar4 >> 8) & 0x1fff) - 0x1000;
    r0[1].m[2][0] = (uVar15 + (short)((uint)uVar4 >> 0x10) & 0x1fff) - 0x1000;
    uVar4 = puVar11[2];
    puVar11 = puVar11 + 3;
    r0[1].m[2][2] = (uVar17 + (short)uVar4 & 0x1fff) - 0x1000;
    puVar8 = puVar13 + 0xd;
    *(ushort *)r0[1].t = (uVar15 + (short)((uint)uVar4 >> 0x10) & 0x1fff) - 0x1000;
    *(ushort *)&r0[1].field_0x12 = (uVar16 + (short)((uint)uVar4 >> 8) & 0x1fff) - 0x1000;
    *puVar13 = (uint)puVar8 & 0xffffff | 0xc000000;
    gte_stSXY0();
    gte_stSXY1();
    gte_stSXY2();
    iVar14 = iVar14 + 1;
  } while (iVar14 < 0x40);
  puVar6 = (uint *)piVar18[1];
  if (puVar6 != puVar8) {
    iVar14 = *piVar18;
    uVar1 = iVar14 + 0x3ffa;
    uVar2 = uVar1 & 3;
    uVar3 = (int)puVar13 + 2U & 3;
    puVar13 = (uint *)(((int)puVar13 + 2U) - uVar3);
    *puVar13 = *puVar13 & -1 << (uVar3 + 1) * 8 |
               (*(int *)(uVar1 - uVar2) << (3 - uVar2) * 8 |
               (uint)puVar8 & 0xffffffffU >> (uVar2 + 1) * 8) >> (3 - uVar3) * 8;
    uVar1 = iVar14 + 0x3ffa;
    uVar2 = uVar1 & 3;
    puVar13 = (uint *)(uVar1 - uVar2);
    *puVar13 = *puVar13 & -1 << (uVar2 + 1) * 8 | (uint)((int)puVar6 << 8) >> (3 - uVar2) * 8;
    piVar18[1] = (int)puVar8;
  }
  gte_SetRotMatrix(r0);
  gte_ldtr(0,0,0);
  return;
}



/* 8008eb58 */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_dpcs, gte_dpcs_b, gte_ldIR0, gte_ldRGB, gte_ldTRX, gte_ldTRY, gte_ldTRZ, gte_ldVXY0, gte_ldVXY1, gte_ldVXY2, gte_ldVZ0, gte_ldVZ1, gte_ldVZ2, gte_ldfcdir, gte_ldtr, gte_rtps_b, gte_rtpt_b, gte_rtv0, gte_rtv0_b, gte_stMAC1, gte_stMAC2, gte_stMAC3, gte_stR11R12, gte_stR13R21, gte_stR22R23, gte_stR31R32, gte_stR33, gte_stRGB2, gte_stSXY0, gte_stSXY1, gte_stSXY2, gte_stSZ3 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_draw_rain_streaks_8008eb58(void)

{
  uint uVar1;
  uint *puVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint *puVar7;
  int iVar8;
  undefined4 *puVar9;
  int iVar10;
  uint *puVar11;
  uint uVar12;
  int iVar13;
  MATRIX *r0;
  ushort uVar14;
  uint uVar15;
  ushort uVar16;
  undefined4 uVar17;
  ushort uVar18;
  int *piVar19;
  
  r0 = (MATRIX *)&DAT_1f80001c;
  iVar4 = *(int *)(iGp000002e0 + 0x268);
  uVar15 = *(uint *)(iVar4 + 0xc);
  uVar12 = (uint)*(byte *)(iVar4 + 0x1d);
  piVar19 = (int *)&DAT_1f800000;
  if (uVar12 != 0) {
    gte_ldfcdir(0x30,0x30,0x30);
    gte_ldRGB(0x5225211d);
    iVar4 = *(int *)(iVar4 + 0x1c) >> 0x10;
    gte_ldIR0(iVar4);
    if (iVar4 < 0x1000) {
      gte_dpcs_b();
      iVar4 = _DAT_1f80000c + *(int *)(iGp0000033c + 4);
      if (0x55 < uVar12) {
        uVar12 = 0x55;
      }
      if (iVar4 < 0) {
        iVar4 = ((int)(short)uVar15 - ((int)uVar15 >> 0x11 & 0x7fU) * (uVar15 >> 0x18)) -
                ((_DAT_1f80000c >> 0xc) + 0x800);
      }
      else {
        iVar4 = iVar4 >> 8;
      }
      uVar17 = gte_stRGB2();
      if (iVar4 < 0x1000) {
        gte_ldIR0(iVar4);
        gte_ldRGB(uVar17);
        if (0 < iVar4) {
          gte_dpcs_b();
          iVar4 = uVar12 * iVar4;
          if (iVar4 < 0) {
            iVar4 = iVar4 + 0xfff;
          }
          uVar12 = uVar12 - (iVar4 >> 0xc);
          uVar17 = gte_stRGB2();
          if ((int)uVar12 < 1) {
            return;
          }
          gte_ldRGB(uVar17);
        }
        _DAT_1f80001c = gte_stR11R12();
        _DAT_1f800020 = gte_stR13R21();
        _DAT_1f800024 = gte_stR22R23();
        _DAT_1f800028 = gte_stR31R32();
        _DAT_1f80002c = gte_stR33();
        gte_SetRotMatrix((MATRIX *)(iGp000002e0 + 0x2c));
        gte_ldVXY0(0);
        iVar13 = 0x2000;
        gte_ldVZ0(0x2000);
        r0[3].t[0] = uVar12;
        gte_rtv0_b();
        uVar17 = gte_stMAC1();
        uVar14 = (short)((uint)-piVar19[2] >> 8) - (short)uVar17;
        uVar17 = gte_stMAC2();
        uVar16 = ((short)((uint)-piVar19[3] >> 8) +
                 (short)*(undefined4 *)(*(int *)((int)register0x00000070 + 0x2ec) + 0x28) * 0x80) -
                 (short)uVar17;
        uVar17 = gte_stMAC3();
        uVar18 = (short)((uint)-piVar19[4] >> 8) - (short)uVar17;
        gte_SetRotMatrix(r0);
        gte_ldTRZ(iVar13);
        iVar4 = piVar19[1];
        r0[1].m[0][0] = (uVar14 & 0x1fff) - 0x1000;
        r0[1].m[0][1] = (uVar16 & 0x1fff) - 0x1000;
        puVar9 = *(undefined4 **)((int)register0x00000070 + 0x41c);
        r0[1].m[0][2] = (uVar18 & 0x1fff) - 0x1000;
        for (; 0 < (int)uVar12; uVar12 = uVar12 - 1) {
          iVar10 = 0;
          iVar8 = iVar4;
          do {
            gte_ldVXY0(r0 + 1);
            gte_ldVZ0(r0[1].m[0] + 2);
            uVar17 = *puVar9;
            puVar9 = puVar9 + 1;
            gte_rtps_b();
            r0[1].m[0][0] = (uVar14 + (short)uVar17 & 0x1fff) - 0x1000;
            r0[1].m[0][1] = (uVar16 + (short)((uint)uVar17 >> 8) & 0x1fff) - 0x1000;
            r0[1].m[0][2] = (uVar18 + (short)((uint)uVar17 >> 0x10) & 0x1fff) - 0x1000;
            iVar6 = gte_stSZ3();
            uVar17 = gte_stSXY2();
            iVar5 = iVar6 + -0x2000;
            *(undefined4 *)(iVar8 + 8) = uVar17;
            if (iVar5 < 0) {
              iVar5 = iVar13 - iVar6;
            }
            if (0x1000 < iVar5) {
              iVar5 = 0x1000;
            }
            gte_ldIR0(iVar5);
            gte_dpcs();
            *(undefined4 *)(iVar8 + 0xc) = 0x30303;
            uVar17 = gte_stRGB2();
            *(undefined4 *)(iVar8 + 4) = uVar17;
            iVar10 = iVar10 + 4;
            iVar8 = iVar8 + 0x10;
          } while (iVar10 < 0xc);
          iVar4 = iVar4 + 0x34;
        }
        iVar4 = *(int *)((int)register0x00000070 + 0x2e0);
        r0[1].m[0][0] = *(short *)(piVar19 + 5) - *(short *)(*(int *)(iVar4 + 0x28) + 0xac);
        r0[1].m[0][1] = *(short *)((int)piVar19 + 0x16) - *(short *)(*(int *)(iVar4 + 0x28) + 0xae);
        r0[1].m[0][2] = *(short *)(piVar19 + 6) - *(short *)(*(int *)(iVar4 + 0x28) + 0xb0);
        resident_rot_matrix_yxz_t_800308f0((uint)r0 | 0x20,r0 + 2);
        gte_SetRotMatrix(r0 + 2);
        iVar4 = *(int *)((int)register0x00000070 + 0x2e0);
        r0[1].m[0][0] = (short)((uint)*(undefined4 *)(*(int *)(iVar4 + 0x28) + 0x9c) >> 8);
        sVar3 = (short)((uint)*(undefined4 *)(*(int *)(iVar4 + 0x28) + 0xa0) >> 8);
        r0[1].m[0][1] = sVar3;
        uVar17 = *(undefined4 *)(*(int *)(iVar4 + 0x28) + 0xa4);
        r0[1].m[0][1] = sVar3 + -0x80;
        r0[1].m[0][2] = (short)((uint)uVar17 >> 8);
        gte_ldVXY0(r0 + 1);
        gte_ldVZ0(r0[1].m[0] + 2);
        gte_rtv0();
        uVar17 = gte_stMAC1();
        gte_ldTRX(uVar17);
        uVar17 = gte_stMAC2();
        gte_ldTRY(uVar17);
        iVar4 = gte_stMAC3();
        gte_ldTRZ(iVar4 + 0x2000);
        puVar11 = (uint *)piVar19[1];
        r0[1].m[0][0] = (uVar14 & 0x1fff) - 0x1000;
        r0[1].m[0][1] = (uVar16 & 0x1fff) - 0x1000;
        puVar9 = *(undefined4 **)((int)register0x00000070 + 0x41c);
        iVar4 = r0[3].t[0];
        r0[1].m[0][2] = (uVar18 & 0x1fff) - 0x1000;
        uVar17 = *puVar9;
        r0[1].m[1][1] = (uVar14 + (short)uVar17 & 0x1fff) - 0x1000;
        r0[1].m[1][2] = (uVar16 + (short)((uint)uVar17 >> 8) & 0x1fff) - 0x1000;
        r0[1].m[2][0] = (uVar18 + (short)((uint)uVar17 >> 0x10) & 0x1fff) - 0x1000;
        iVar13 = puVar9[1];
        puVar9 = puVar9 + 2;
        puVar7 = (uint *)(iVar13 >> 0x10);
        r0[1].m[2][2] = (uVar14 + (short)iVar13 & 0x1fff) - 0x1000;
        *(ushort *)&r0[1].field_0x12 = (uVar16 + (short)((uint)iVar13 >> 8) & 0x1fff) - 0x1000;
        *(ushort *)r0[1].t = (uVar18 + (short)((uint)iVar13 >> 0x10) & 0x1fff) - 0x1000;
        for (; 0 < iVar4; iVar4 = iVar4 + -1) {
          gte_ldVXY0(r0 + 1);
          gte_ldVZ0(r0[1].m[0] + 2);
          gte_ldVXY1(r0[1].m[1] + 1);
          gte_ldVZ1(r0[1].m + 2);
          gte_ldVXY2(r0[1].m[2] + 2);
          gte_ldVZ2(r0[1].t);
          uVar17 = *puVar9;
          gte_rtpt_b();
          r0[1].m[0][0] = (uVar14 + (short)uVar17 & 0x1fff) - 0x1000;
          r0[1].m[0][1] = (uVar16 + (short)((uint)uVar17 >> 8) & 0x1fff) - 0x1000;
          r0[1].m[0][2] = (uVar18 + (short)((uint)uVar17 >> 0x10) & 0x1fff) - 0x1000;
          uVar17 = puVar9[1];
          r0[1].m[1][1] = (uVar14 + (short)uVar17 & 0x1fff) - 0x1000;
          r0[1].m[1][2] = (uVar16 + (short)((uint)uVar17 >> 8) & 0x1fff) - 0x1000;
          r0[1].m[2][0] = (uVar18 + (short)((uint)uVar17 >> 0x10) & 0x1fff) - 0x1000;
          uVar17 = puVar9[2];
          puVar9 = puVar9 + 3;
          r0[1].m[2][2] = (uVar14 + (short)uVar17 & 0x1fff) - 0x1000;
          puVar7 = puVar11 + 0xd;
          *(ushort *)r0[1].t = (uVar18 + (short)((uint)uVar17 >> 0x10) & 0x1fff) - 0x1000;
          *(ushort *)&r0[1].field_0x12 = (uVar16 + (short)((uint)uVar17 >> 8) & 0x1fff) - 0x1000;
          *puVar11 = (uint)puVar7 & 0xffffff | 0xc000000;
          gte_stSXY0();
          gte_stSXY1();
          gte_stSXY2();
          puVar11 = puVar7;
        }
        iVar13 = *piVar19;
        iVar4 = piVar19[1];
        uVar12 = iVar13 + 0x72;
        uVar15 = uVar12 & 3;
        uVar1 = (int)puVar11 - 0x32U & 3;
        puVar2 = (uint *)(((int)puVar11 - 0x32U) - uVar1);
        *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 |
                  (*(int *)(uVar12 - uVar15) << (3 - uVar15) * 8 |
                  (uint)puVar7 & 0xffffffffU >> (uVar15 + 1) * 8) >> (3 - uVar1) * 8;
        uVar12 = iVar13 + 0x72;
        uVar15 = uVar12 & 3;
        puVar7 = (uint *)(uVar12 - uVar15);
        *puVar7 = *puVar7 & -1 << (uVar15 + 1) * 8 | (uint)(iVar4 << 8) >> (3 - uVar15) * 8;
        piVar19[1] = (int)puVar11;
        gte_SetRotMatrix(r0);
        gte_ldtr(0,0,0);
      }
    }
  }
  return;
}



/* 8008f1b8 */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_dpcs_b, gte_ldIR0, gte_ldRGB, gte_ldTRZ, gte_ldVXY0, gte_ldVZ0, gte_ldfcdir, gte_rtps_b, gte_rtv0, gte_stMAC1, gte_stMAC2, gte_stMAC3, gte_stR11R12, gte_stR13R21, gte_stR22R23, gte_stR31R32, gte_stR33, gte_stRGB2, gte_stSXY2, gte_stSZ3 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_draw_snow_flakes_8008f1b8(uint *param_1)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  int iVar7;
  uint *puVar8;
  uint *puVar9;
  MATRIX *r0;
  ushort uVar10;
  ushort uVar11;
  int iVar12;
  undefined4 uVar13;
  uint uVar14;
  int *piVar15;
  ushort uVar16;
  int *piVar17;
  undefined4 uVar18;
  
  r0 = (MATRIX *)&DAT_1f80001c;
  iVar7 = *(int *)(iGp000002e0 + 0x268);
  uVar14 = (uint)*(byte *)(iVar7 + 0x1d);
  piVar17 = (int *)&DAT_1f800000;
  if (uVar14 != 0) {
    gte_ldfcdir(0,0,0);
    gte_ldRGB(0x2e838383);
    iVar12 = *(int *)(iVar7 + 0x1c) >> 0x10;
    gte_ldIR0(iVar12);
    if (iVar12 < 0x1000) {
      gte_dpcs_b();
      iVar7 = (int)*(short *)(iVar7 + 8) - (_DAT_1f80000c >> 0xc);
      uVar13 = gte_stRGB2();
      if (iVar7 < 0x1000) {
        gte_ldRGB(uVar13);
        gte_ldIR0(iVar7);
        if (0 < iVar7) {
          gte_dpcs_b();
          iVar7 = uVar14 * iVar7;
          if (iVar7 < 0) {
            iVar7 = iVar7 + 0xfff;
          }
          uVar14 = uVar14 - (iVar7 >> 0xc);
          uVar13 = gte_stRGB2();
          if ((int)uVar14 < 1) {
            return;
          }
          gte_ldRGB(uVar13);
        }
        gte_ldfcdir(0x100,0x100,0x100);
        _DAT_1f80001c = gte_stR11R12();
        _DAT_1f800020 = gte_stR13R21();
        _DAT_1f800024 = gte_stR22R23();
        _DAT_1f800028 = gte_stR31R32();
        _DAT_1f80002c = gte_stR33();
        gte_SetRotMatrix((MATRIX *)(iGp000002e0 + 0x2c));
        gte_ldVXY0(0);
        uVar18 = 0x3800;
        gte_ldVZ0(0x3800);
        gte_rtv0();
        uVar13 = gte_stMAC1();
        uVar11 = (short)((uint)-piVar17[2] >> 8) - (short)uVar13;
        uVar13 = gte_stMAC2();
        uVar10 = ((short)((uint)-piVar17[3] >> 8) +
                 (short)*(undefined4 *)(*(int *)((int)register0x00000070 + 0x2ec) + 0x28) * 0x80) -
                 (short)uVar13;
        uVar13 = gte_stMAC3();
        uVar16 = (short)((uint)-piVar17[4] >> 8) - (short)uVar13;
        gte_SetRotMatrix(r0);
        gte_ldTRZ(uVar18);
        puVar9 = (uint *)piVar17[1];
        r0[1].m[0][0] = (uVar11 & 0x3fff) + 0xe000;
        r0[1].m[0][1] = (uVar10 & 0x3fff) + 0xe000;
        piVar15 = *(int **)((int)register0x00000070 + 0x41c);
        r0[1].m[0][2] = (uVar16 & 0x3fff) + 0xe000;
        for (; 0 < (int)uVar14; uVar14 = uVar14 - 1) {
          gte_ldVXY0(r0 + 1);
          gte_ldVZ0(r0[1].m[0] + 2);
          iVar7 = *piVar15;
          piVar15 = piVar15 + 1;
          gte_rtps_b();
          param_1 = (uint *)0x3810ff;
          r0[1].m[0][0] = (uVar11 + (short)iVar7 & 0x3fff) + 0xe000;
          r0[1].m[0][2] = (uVar16 + (short)(iVar7 >> 0x12) & 0x3fff) + 0xe000;
          r0[1].m[0][1] = (uVar10 + (short)(iVar7 >> 9) & 0x3fff) + 0xe000;
          *(undefined2 *)(puVar9 + 7) = 0x1ff0;
          puVar9[3] = 0x461610f0;
          puVar9[5] = 0x3810ff;
          *(undefined2 *)(puVar9 + 9) = 0x1fff;
          iVar12 = gte_stSZ3();
          gte_stSXY2();
          iVar7 = iVar12 + -0x1c00;
          if (iVar7 < 0) {
            iVar7 = 0x1c00 - iVar12;
          }
          iVar7 = iVar7 >> 2;
          if (0x1000 < iVar7) {
            iVar7 = 0x1000;
          }
          gte_ldIR0(iVar7);
          iVar7 = 0x5c86 - iVar12 >> 0xc;
          gte_dpcs_b();
          if (iVar7 < 2) {
            iVar7 = 2;
          }
          iVar12 = (int)r0[3].m[2][2];
          if (iVar12 < 0) {
            iVar12 = -iVar12;
          }
          if (iVar12 - iVar7 < 0xa1) {
            iVar12 = (int)*(short *)&r0[3].field_0x12;
            if (iVar12 < 0) {
              iVar12 = -iVar12;
            }
            param_1 = puVar9 + 10;
            if (iVar12 - iVar7 < 0x79) {
              *puVar9 = (uint)param_1 & 0xffffff | 0x9000000;
              sVar4 = (short)(iVar7 >> 1);
              sVar6 = r0[3].m[2][2] - sVar4;
              sVar5 = sVar6 + (short)iVar7;
              *(short *)(puVar9 + 6) = sVar6;
              *(short *)(puVar9 + 2) = sVar6;
              *(short *)(puVar9 + 8) = sVar5;
              *(short *)(puVar9 + 4) = sVar5;
              sVar4 = *(short *)&r0[3].field_0x12 - sVar4;
              sVar6 = sVar4 + (short)iVar7;
              *(short *)((int)puVar9 + 0x12) = sVar4;
              *(short *)((int)puVar9 + 10) = sVar4;
              *(short *)((int)puVar9 + 0x22) = sVar6;
              *(short *)((int)puVar9 + 0x1a) = sVar6;
              gte_stRGB2();
              puVar9 = param_1;
            }
          }
        }
        puVar8 = (uint *)piVar17[1];
        if (puVar8 != puVar9) {
          iVar7 = *piVar17;
          uVar14 = iVar7 + 0x72;
          uVar1 = uVar14 & 3;
          uVar2 = (int)puVar9 - 0x26U & 3;
          puVar3 = (uint *)(((int)puVar9 - 0x26U) - uVar2);
          *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 |
                    (*(int *)(uVar14 - uVar1) << (3 - uVar1) * 8 |
                    (uint)param_1 & 0xffffffffU >> (uVar1 + 1) * 8) >> (3 - uVar2) * 8;
          uVar14 = iVar7 + 0x72;
          uVar1 = uVar14 & 3;
          puVar3 = (uint *)(uVar14 - uVar1);
          *puVar3 = *puVar3 & -1 << (uVar1 + 1) * 8 | (uint)((int)puVar8 << 8) >> (3 - uVar1) * 8;
          piVar17[1] = (int)puVar9;
        }
        gte_SetRotMatrix(r0);
        gte_ldTRZ(0);
      }
    }
  }
  return;
}



/* 8008f580 */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_dpcs, gte_ldIR0, gte_ldRGB, gte_ldTRZ, gte_ldVXY0, gte_ldVXY1, gte_ldVXY2, gte_ldVZ0, gte_ldVZ1, gte_ldVZ2, gte_ldfcdir, gte_rtps_b, gte_rtpt_b, gte_rtv0_b, gte_stMAC1, gte_stMAC2, gte_stMAC3, gte_stR11R12, gte_stR13R21, gte_stR22R23, gte_stR31R32, gte_stR33, gte_stRGB2, gte_stSXY0, gte_stSXY1, gte_stSXY2, gte_stSZ3 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_draw_large_flecks_8008f580(void)

{
  short sVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  short sVar5;
  undefined2 *puVar6;
  MATRIX *r0;
  int iVar7;
  uint uVar8;
  uint *puVar9;
  uint uVar10;
  int *piVar11;
  ushort uVar12;
  int *piVar13;
  ushort uVar14;
  
  r0 = (MATRIX *)&DAT_1f80001c;
  piVar13 = (int *)&DAT_1f800000;
  gte_ldRGB(0x2e838383);
  gte_ldfcdir(0x30,0x30,0x30);
  _DAT_1f80001c = gte_stR11R12();
  _DAT_1f800020 = gte_stR13R21();
  _DAT_1f800024 = gte_stR22R23();
  _DAT_1f800028 = gte_stR31R32();
  _DAT_1f80002c = gte_stR33();
  iVar7 = iGp000002e0;
  gte_SetRotMatrix((MATRIX *)(iGp000002e0 + 0x2c));
  gte_ldVXY0(0);
  gte_ldVZ0(0x2400);
  piVar11 = *(int **)((int)register0x00000070 + 0x41c);
  puVar9 = (uint *)piVar13[1];
  gte_rtv0_b();
  uVar10 = (uint)*(byte *)(*(int *)(iVar7 + 0x268) + 0x1c);
  sVar1 = (short)(-piVar13[3] >> 0xc);
  if (uVar10 == 0) {
    uVar10 = 1;
  }
  uVar2 = gte_stMAC1();
  uVar12 = (short)(-piVar13[2] >> 0xc) - (short)uVar2;
  uVar2 = gte_stMAC2();
  sVar5 = (short)uVar2;
  uVar2 = gte_stMAC3();
  uVar14 = (short)(-piVar13[4] >> 0xc) - (short)uVar2;
  gte_SetRotMatrix(r0);
  gte_ldTRZ(0x2400);
  r0[1].m[0][0] = (uVar12 & 0x3fff) + 0xe000;
  sVar1 = sVar1 - sVar5;
  *(short *)&r0[1].field_0x12 = sVar1;
  r0[1].m[1][2] = sVar1;
  r0[1].m[0][1] = sVar1;
  r0[1].m[0][2] = (uVar14 & 0x3fff) + 0xe000;
  if (0 < (int)uVar10) {
    puVar6 = (undefined2 *)((int)puVar9 + 0x16);
    do {
      gte_ldVXY0(r0 + 1);
      gte_ldVZ0(r0[1].m[0] + 2);
      iVar7 = *piVar11;
      piVar11 = piVar11 + 1;
      gte_rtps_b();
      sVar1 = r0[1].m[0][0];
      sVar5 = r0[1].m[0][2];
      r0[1].m[0][0] = (uVar12 + (ushort)iVar7 & 0x3fff) + 0xe000;
      uVar8 = iVar7 >> 9;
      *(ushort *)r0[1].t = sVar5 + ((ushort)((uint)iVar7 >> 0x10) & 0xff) + 800;
      r0[1].m[1][1] = sVar1;
      r0[1].m[2][0] = sVar5;
      r0[1].m[2][2] = sVar1 + ((ushort)iVar7 & 0xff) + 800;
      r0[1].m[0][2] = (uVar14 + (short)uVar8 & 0x3fff) + 0xe000;
      iVar7 = gte_stSZ3();
      gte_stSXY2();
      if (0 < iVar7) {
        iVar3 = (int)*(short *)&r0[3].field_0x12;
        if (iVar3 < 0) {
          iVar3 = -iVar3;
        }
        if (iVar3 < 0xa1) {
          iVar3 = (int)r0[3].m[2][2];
          if (iVar3 < 0) {
            iVar3 = -iVar3;
          }
          if (iVar3 < 0xfb) {
            if (iVar7 < 0x890) {
              iVar3 = (0x890 - iVar7) * 2;
            }
            else {
              iVar3 = iVar7 + -0x113f >> 2;
            }
            if (iVar3 < 0x1001) {
              gte_ldVZ0(r0[1].t);
              gte_ldVXY1(r0[1].m[2] + 2);
              gte_ldVZ1(r0[1].m + 2);
              gte_ldVXY2(r0[1].m[2] + 2);
              gte_ldVZ2(r0[1].t);
              *(undefined4 *)(puVar6 + -7) = *(undefined4 *)(r0[3].m[2] + 2);
              gte_rtpt_b();
              if (iVar3 < 1) {
                *(undefined4 *)(puVar6 + -9) = 0x2e838383;
              }
              if ((uVar8 & 1) == 0) {
                *(undefined *)(puVar6 + 3) = 0x3f;
                *(undefined *)(puVar6 + -5) = 0x3f;
                *(undefined *)(puVar6 + 7) = 0;
                *(undefined *)(puVar6 + -1) = 0;
              }
              else {
                *(undefined *)(puVar6 + 3) = 0;
                *(undefined *)(puVar6 + -5) = 0;
                *(undefined *)(puVar6 + 7) = 0x3f;
                *(undefined *)(puVar6 + -1) = 0x3f;
              }
              if ((uVar8 & 2) == 0) {
                *(undefined *)((int)puVar6 + -1) = 0xbf;
                *(undefined *)((int)puVar6 + -9) = 0xbf;
                *(undefined *)((int)puVar6 + 0xf) = 0x80;
                *(undefined *)((int)puVar6 + 7) = 0x80;
              }
              else {
                *(undefined *)((int)puVar6 + -1) = 0x80;
                *(undefined *)((int)puVar6 + -9) = 0x80;
                *(undefined *)((int)puVar6 + 0xf) = 0xbf;
                *(undefined *)((int)puVar6 + 7) = 0xbf;
              }
              iVar7 = iVar7 >> 2;
              puVar6[-4] = 0x4ed6;
              *puVar6 = 0x39;
              if (0xffe < iVar7) {
                iVar7 = 0xffe;
              }
              iVar4 = gte_stSZ3();
              if (0 < iVar4) {
                *puVar9 = *(uint *)(iVar7 * 4 + *piVar13) | 0x9000000;
                *(uint *)(iVar7 * 4 + *piVar13) = (uint)puVar9 & 0xffffff;
                gte_stSXY0();
                gte_stSXY1();
                gte_stSXY2();
                if (0 < iVar3) {
                  gte_ldIR0(iVar3);
                  gte_dpcs();
                  gte_stRGB2();
                }
                puVar6 = puVar6 + 0x14;
                puVar9 = puVar9 + 10;
              }
            }
          }
        }
      }
      uVar10 = uVar10 - 1;
    } while (0 < (int)uVar10);
  }
  piVar13[1] = (int)puVar9;
  gte_SetRotMatrix(r0);
  gte_ldTRZ(0);
  return;
}



/* 8008f950 */
/* upstream candidate. loop */


uint * resident_framebuffer_filter_8008f950(int param_1,uint *param_2,uint *param_3)

{
  uint uVar1;
  int iVar2;
  uint *puVar3;
  uint *puVar4;
  uint *puVar5;
  uint uVar6;
  uint *puVar7;
  
  puVar4 = param_2 + 2;
  iVar2 = *(int *)(iGp000002ec + 4);
  *param_2 = (uint)puVar4 & 0xffffff | 0x1000000;
  param_2[1] = 0xe6000001;
  iVar2 = (uint)(iVar2 == 0) * 0x100;
  if (param_3 != (uint *)0x0) {
    puVar4 = param_2 + 5;
    param_2[2] = (uint)puVar4 & 0xffffff | 0x2000000;
    param_2[3] = (iVar2 + 0x100U & 0x100) << 0xb | 0xe5000000;
    param_2[4] = 0;
  }
  uVar6 = 0;
  do {
    puVar7 = puVar4;
    puVar4 = puVar7 + 6;
    *puVar7 = (uint)puVar4 & 0xffffff | 0x5000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    puVar7[1] = iVar2 >> 4 | (int)(uVar6 & 0x3ff) >> 6 | 0x100U | 0xe1000200;
    puVar7[2] = 0x66838383;
    puVar7[3] = uVar6;
    *(undefined2 *)(puVar7 + 4) = 0;
    puVar7[5] = 0xf00100;
    uVar6 = uVar6 + 0x100;
  } while ((int)uVar6 < 0x140);
  puVar3 = puVar4;
  puVar5 = puVar4;
  if (param_3 != (uint *)0x0) {
    uVar6 = *param_3;
    *puVar4 = 0x2000000;
    puVar7[8] = 0;
    puVar7[7] = uVar6 & 0x7ff | ((uVar6 << 5) >> 0x15) << 0xb | 0xe5000000;
    puVar3 = (uint *)0xe5000000;
    puVar5 = puVar7 + 9;
    puVar7 = puVar4;
  }
  uVar6 = param_1 + 2U & 3;
  uVar1 = (int)puVar7 + 2U & 3;
  puVar4 = (uint *)(((int)puVar7 + 2U) - uVar1);
  *puVar4 = *puVar4 & -1 << (uVar1 + 1) * 8 |
            (*(int *)((param_1 + 2U) - uVar6) << (3 - uVar6) * 8 |
            (uint)puVar3 & 0xffffffffU >> (uVar6 + 1) * 8) >> (3 - uVar1) * 8;
  uVar6 = param_1 + 2U & 3;
  puVar4 = (uint *)((param_1 + 2U) - uVar6);
  *puVar4 = *puVar4 & -1 << (uVar6 + 1) * 8 | (uint)((int)param_2 << 8) >> (3 - uVar6) * 8;
  return puVar5;
}



/* 8008faa8 */
/* upstream candidate. loop / invokes gte_dpcs_b, gte_ldIR0, gte_ldRGB, gte_ldfcdir, gte_stRGB2 */


uint * resident_framebuffer_blend_8008faa8(int param_1,uint *param_2,uint *param_3,int param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  uint uVar6;
  uint *puVar7;
  int iVar8;
  uint *puVar9;
  uint uVar10;
  
  param_4 = 0x1000 - param_4;
  if (param_4 < 0) {
    param_4 = 0;
  }
  gte_ldfcdir(0,0,0);
  gte_ldRGB(0x7f7f7f);
  gte_ldIR0(param_4);
  iVar8 = (uint)(*(int *)(iGp000002ec + 4) == 0) * 0x100;
  gte_dpcs_b();
  puVar7 = param_2 + 2;
  *param_2 = (uint)puVar7 & 0xffffff | 0x1000000;
  param_2[1] = 0xe6000001;
  if (param_3 != (uint *)0x0) {
    puVar7 = param_2 + 5;
    param_2[2] = (uint)puVar7 & 0xffffff | 0x2000000;
    param_2[3] = (iVar8 + 0x100U & 0x100) << 0xb | 0xe5000000;
    param_2[4] = 0;
  }
  uVar2 = gte_stRGB2();
  uVar6 = 0;
  uVar10 = iVar8 >> 4;
  puVar5 = puVar7 + 4;
  uVar1 = (int)puVar7 * 0x100;
  do {
    puVar9 = puVar7;
    uVar1 = uVar1 + 0x2800;
    uVar3 = (int)(uVar6 & 0x3ff) >> 6;
    *puVar9 = uVar1 >> 8 | 0x9000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    uVar4 = uVar10 | uVar3 | 0x120 | 0xe1000200;
    puVar5[-3] = uVar10 | uVar3 | 0x140 | 0xe1000200;
    puVar5[1] = uVar4;
    puVar5[-2] = uVar2 | 0x62000000;
    puVar5[2] = uVar2 | 0x66000000;
    puVar5[3] = uVar6;
    puVar5[-1] = uVar6;
    *(undefined2 *)(puVar5 + 4) = 0;
    if (uVar6 == 0) {
      puVar5[5] = 0xf00100;
      *puVar5 = 0xf00100;
    }
    else {
      puVar5[5] = 0xf00040;
      *puVar5 = 0xf00040;
    }
    puVar5 = puVar5 + 10;
    uVar6 = uVar6 + 0x100;
    puVar7 = puVar9 + 10;
  } while ((int)uVar6 < 0x140);
  puVar5 = puVar7;
  if (param_3 != (uint *)0x0) {
    uVar1 = *param_3;
    uVar4 = 0xe5000000;
    *puVar7 = 0x2000000;
    puVar9[0xc] = 0;
    puVar9[0xb] = uVar1 & 0x7ff | ((uVar1 << 5) >> 0x15) << 0xb | 0xe5000000;
    puVar5 = puVar9 + 0xd;
    puVar9 = puVar7;
  }
  uVar1 = param_1 + 2U & 3;
  uVar2 = (int)puVar9 + 2U & 3;
  puVar7 = (uint *)(((int)puVar9 + 2U) - uVar2);
  *puVar7 = *puVar7 & -1 << (uVar2 + 1) * 8 |
            (*(int *)((param_1 + 2U) - uVar1) << (3 - uVar1) * 8 |
            uVar4 & 0xffffffffU >> (uVar1 + 1) * 8) >> (3 - uVar2) * 8;
  uVar1 = param_1 + 2U & 3;
  puVar7 = (uint *)((param_1 + 2U) - uVar1);
  *puVar7 = *puVar7 & -1 << (uVar1 + 1) * 8 | (uint)((int)param_2 << 8) >> (3 - uVar1) * 8;
  return puVar5;
}



/* 8008fc9c */
/* upstream candidate. loop / visible returns param_2 / invokes gte_dpcs_b, gte_ldIR0, gte_ldRGB, gte_ldfcdir, gte_stRGB2, rsin */


uint * resident_fade_overlay_8008fc9c(int param_1,uint *param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined2 *puVar4;
  uint uVar5;
  uint *puVar6;
  uint *puVar7;
  
  if (-1 < (int)param_3) {
    if (0x1000 < (int)param_3) {
      param_3 = 0x1000;
    }
    gte_ldfcdir(0,0,0);
    gte_ldRGB(0x62ffffff);
    iVar2 = (int)param_3 >> 1;
    if ((int)param_3 < 0x800) {
      iVar1 = rsin(iVar2);
      iVar1 = 0x1000 - (iVar1 >> 1);
    }
    else {
      iVar1 = rsin(iVar2);
      iVar1 = iVar1 >> 1;
    }
    gte_ldIR0(iVar1);
    iVar1 = *(int *)(iGp000002ec + 4);
    gte_dpcs_b();
    puVar7 = param_2 + 7;
    *param_2 = (uint)(param_2 + 3) & 0xffffff | 0x2000000;
    param_2[3] = (uint)puVar7 & 0xffffff | 0x3000000;
    param_2[1] = 0xe6000001;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    param_2[2] = 0xe1000340;
    param_2[5] = 0;
    param_2[6] = 0xf00140;
    if ((int)param_3 < 0x1000) {
      gte_stRGB2();
    }
    else {
      param_2[4] = 0x60000000;
    }
    puVar6 = puVar7;
    if ((param_3 & 0xfff) != 0) {
      iVar2 = rsin(iVar2);
      gte_ldIR0(0x1000 - iVar2);
      gte_ldRGB(0x2e7c7f7d);
      uVar5 = 0;
      puVar6 = param_2 + 0x2f;
      gte_dpcs_b();
      puVar4 = (undefined2 *)((int)param_2 + 0x36);
      uVar3 = (int)puVar7 * 0x100;
      do {
        uVar3 = uVar3 + 0x2800;
        *puVar7 = uVar3 >> 8 | 0x9000000;
        puVar4[-2] = (ushort)(((uint)(iVar1 == 0) << 8) >> 4) | (ushort)uVar5 & 2 | 0x120;
        if ((uVar5 & 2) == 0) {
          puVar4[-1] = 0;
          puVar4[-9] = 0;
          puVar4[3] = 0xa0;
          puVar4[-5] = 0xa0;
        }
        else {
          puVar4[-1] = 0xa0;
          puVar4[-9] = 0xa0;
          puVar4[3] = 0x140;
          puVar4[-5] = 0x140;
        }
        if ((uVar5 & 1) == 0) {
          puVar4[-4] = 0;
          puVar4[-8] = 0;
          puVar4[4] = 0x78;
          *puVar4 = 0x78;
        }
        else {
          puVar4[-4] = 0x78;
          puVar4[-8] = 0x78;
          puVar4[4] = 0xf0;
          *puVar4 = 0xf0;
        }
        uVar5 = uVar5 + 1;
        puVar4 = puVar4 + 0x14;
        puVar7 = puVar7 + 10;
      } while ((int)uVar5 < 4);
      uVar3 = gte_stRGB2();
      param_2[0x26] = uVar3;
      param_2[0x1c] = uVar3;
      param_2[0x12] = uVar3;
      param_2[8] = uVar3;
      *(undefined2 *)(param_2 + 10) = 0x203;
      *(undefined2 *)(param_2 + 0xc) = 0x3a1;
      *(undefined2 *)(param_2 + 0xe) = 0x7905;
      *(undefined2 *)(param_2 + 0x10) = 0x79a1;
      *(undefined2 *)(param_2 + 0x14) = 0x7705;
      *(undefined2 *)(param_2 + 0x16) = 0x77a1;
      *(undefined2 *)(param_2 + 0x18) = 0xee03;
      *(undefined2 *)(param_2 + 0x1a) = 0xeda1;
      *(undefined2 *)(param_2 + 0x1e) = 799;
      *(undefined2 *)(param_2 + 0x20) = 0x2bd;
      *(undefined2 *)(param_2 + 0x22) = 0x791f;
      *(undefined2 *)(param_2 + 0x24) = 0x79bb;
      *(undefined2 *)(param_2 + 0x28) = 0x771f;
      *(undefined2 *)(param_2 + 0x2a) = 0x77bb;
      *(undefined2 *)(param_2 + 0x2c) = 0xed1f;
      *(undefined2 *)(param_2 + 0x2e) = 0xeebd;
    }
    *puVar6 = (uint)(puVar6 + 3) & 0xffffff | 0x2000000;
    puVar6[1] = 0xe6000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    puVar6[2] = 0xe1000220;
    uVar3 = param_1 + 2U & 3;
    uVar5 = (int)puVar6 + 2U & 3;
    puVar7 = (uint *)(((int)puVar6 + 2U) - uVar5);
    *puVar7 = *puVar7 & -1 << (uVar5 + 1) * 8 |
              (*(int *)((param_1 + 2U) - uVar3) << (3 - uVar3) * 8 |
              0xffffffffU >> (uVar3 + 1) * 8 & 0x2000000) >> (3 - uVar5) * 8;
    uVar3 = param_1 + 2U & 3;
    puVar7 = (uint *)((param_1 + 2U) - uVar3);
    *puVar7 = *puVar7 & -1 << (uVar3 + 1) * 8 | (uint)((int)param_2 << 8) >> (3 - uVar3) * 8;
    param_2 = puVar6 + 3;
  }
  return param_2;
}



/* 8008ffac */
/* unresolved. Purpose unresolved */


void resident_entry_8008ffac(int *param_1)

{
  ushort uVar1;
  int iVar2;
  ushort uVar3;
  
  uVar3 = *(ushort *)(iGp000002ec + 0x3ae);
  uVar1 = *(ushort *)(iGp000002ec + 0x60);
  if ((uVar3 & 4) != 0) {
    uVar3 = uVar3 & 0xfffb;
    *(uint *)(iGp0000041c + 0x5c8) = *(uint *)(iGp0000041c + 0x5c8) | 1;
    *(ushort *)(iGp000002ec + 0x3ae) = uVar3;
  }
  if ((uVar1 & 0x300) != 0) {
    if ((uVar1 & 0x200) != 0) {
      uVar3 = uVar3 ^ 1;
    }
    if ((uVar1 & 0x100) != 0) {
      if ((uVar3 & 2) != 0) {
        uVar3 = uVar3 | 4;
      }
      uVar3 = uVar3 ^ 2;
    }
    *(ushort *)(iGp000002ec + 0x3ae) = uVar3;
  }
  if ((uVar3 & 1) != 0) {
    iVar2 = resident_framebuffer_filter_8008f950(*param_1 + -4,param_1[1],0);
    param_1[1] = iVar2;
  }
  if (((uVar3 & 6) != 0) &&
     (*(uint *)(iGp0000041c + 0x5c8) = *(uint *)(iGp0000041c + 0x5c8) | 1, (uVar3 & 2) != 0)) {
    iVar2 = resident_noise_overlay_green_8008488c(*param_1,param_1[1],0x400);
    param_1[1] = iVar2;
  }
  return;
}



/* 8008ffb0 */
/* unresolved. Purpose unresolved */


void resident_entry_8008ffb0(int *param_1,int param_2)

{
  ushort uVar1;
  int iVar2;
  ushort uVar3;
  
  uVar3 = *(ushort *)(param_2 + 0x3ae);
  uVar1 = *(ushort *)(param_2 + 0x60);
  if ((uVar3 & 4) != 0) {
    uVar3 = uVar3 & 0xfffb;
    *(uint *)(iGp0000041c + 0x5c8) = *(uint *)(iGp0000041c + 0x5c8) | 1;
    *(ushort *)(param_2 + 0x3ae) = uVar3;
  }
  if ((uVar1 & 0x300) != 0) {
    if ((uVar1 & 0x200) != 0) {
      uVar3 = uVar3 ^ 1;
    }
    if ((uVar1 & 0x100) != 0) {
      if ((uVar3 & 2) != 0) {
        uVar3 = uVar3 | 4;
      }
      uVar3 = uVar3 ^ 2;
    }
    *(ushort *)(iGp000002ec + 0x3ae) = uVar3;
  }
  if ((uVar3 & 1) != 0) {
    iVar2 = resident_framebuffer_filter_8008f950(*param_1 + -4,param_1[1],0);
    param_1[1] = iVar2;
  }
  if (((uVar3 & 6) != 0) &&
     (*(uint *)(iGp0000041c + 0x5c8) = *(uint *)(iGp0000041c + 0x5c8) | 1, (uVar3 & 2) != 0)) {
    iVar2 = resident_noise_overlay_green_8008488c(*param_1,param_1[1],0x400);
    param_1[1] = iVar2;
  }
  return;
}


