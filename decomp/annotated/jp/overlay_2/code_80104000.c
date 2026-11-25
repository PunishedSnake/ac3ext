/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 8010417c */
/* upstream candidate. Purpose unresolved */


int overlay_2_o2_aircraft_height_sample_8010417c(uint param_1,short param_2,short param_3)

{
  int iVar1;
  
  if (param_3 == 1) {
    param_1 = param_1 + 1;
  }
  if (param_3 == 2) {
    param_2 = param_2 + 1;
  }
  iVar1 = param_1 << 0x10;
  if (param_3 == 3) {
    param_1 = param_1 + 1;
    param_2 = param_2 + 1;
    iVar1 = param_1 * 0x10000;
  }
  iVar1 = (iVar1 >> 0x10) + (param_2 + 0x80) * 0x102 + 0x80;
  return ((int)(uint)*(byte *)(DAT_80112dc8 + ((iVar1 - (iVar1 >> 0x1f)) * 0x8000 >> 0x10)) >>
          ((param_1 & 1) << 2) & 0xfU) << 7;
}



/* 80104218 */
/* upstream candidate. invokes gte_ldv0, gte_ldv3, gte_rtps, gte_rtpt, gte_stdp, gte_stflg, gte_stsxy, gte_stsxy0, gte_stsxy1, gte_stszotz */


void overlay_2_o2_aircraft_terrain_quad_80104218(int param_1,int param_2,short param_3,short param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  long *r0;
  undefined *puVar4;
  int iVar5;
  int iVar6;
  undefined auStack_10 [16];
  
  puVar4 = auStack_10;
  r0 = (long *)auStack_10;
  if (param_3 == -8) {
    gte_ldv0((SVECTOR *)(param_1 + 0x20));
    gte_rtps();
    gte_stsxy((long *)(param_2 + 8));
    gte_stdp(r0);
    gte_stflg((long *)((int)r0 + 4));
    gte_stszotz((long *)((int)r0 + 8));
    puVar4 = (undefined *)r0;
  }
  else {
    gte_stsxy0((long *)(param_2 + 8));
  }
  gte_ldv3((SVECTOR *)(param_1 + 0x28),(SVECTOR *)(param_1 + 0x30),(SVECTOR *)(param_1 + 0x38));
  gte_rtpt();
  gte_stsxy0((long *)(param_2 + 0x10));
  gte_stsxy1((long *)(param_2 + 0x18));
  gte_stsxy((long *)(param_2 + 0x20));
  gte_stszotz((long *)(puVar4 + 8));
  iVar5 = DAT_80112dac;
  iVar1 = (int)*(short *)(param_1 + 8);
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x7f;
  }
  iVar2 = (int)*(short *)(param_1 + 10);
  *(undefined4 *)(param_1 + 0x10) = *(undefined4 *)((iVar1 >> 7) * 4 + DAT_80112dac + 0x894);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0x7f;
  }
  iVar1 = (int)*(short *)(param_1 + 0xc);
  *(undefined4 *)(param_1 + 0x14) = *(undefined4 *)((iVar2 >> 7) * 4 + iVar5 + 0x894);
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x7f;
  }
  iVar2 = (int)*(short *)(param_1 + 0xe);
  *(undefined4 *)(param_1 + 0x18) = *(undefined4 *)((iVar1 >> 7) * 4 + iVar5 + 0x894);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0x7f;
  }
  *(undefined4 *)(param_1 + 0x1c) = *(undefined4 *)((iVar2 >> 7) * 4 + iVar5 + 0x894);
  if (param_3 == -8) {
    iVar1 = (int)*(short *)(param_1 + 4);
    iVar5 = ((uint)*(byte *)(param_1 + 0x14) - (uint)*(byte *)(param_1 + 0x10)) * iVar1;
    if (iVar5 < 0) {
      iVar5 = iVar5 + 0x7f;
    }
    iVar2 = ((uint)*(byte *)(param_1 + 0x15) - (uint)*(byte *)(param_1 + 0x11)) * iVar1;
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0x7f;
    }
    iVar1 = ((uint)*(byte *)(param_1 + 0x16) - (uint)*(byte *)(param_1 + 0x12)) * iVar1;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0x7f;
    }
    iVar3 = (int)*(short *)(param_1 + 4);
    iVar6 = ((uint)*(byte *)(param_1 + 0x1c) - (uint)*(byte *)(param_1 + 0x18)) * iVar3;
    *(uint *)(param_1 + 0x10) =
         (uint)*(byte *)(param_1 + 0x10) + (iVar5 >> 7) |
         ((uint)*(byte *)(param_1 + 0x11) + (iVar2 >> 7)) * 0x100 |
         ((uint)*(byte *)(param_1 + 0x12) + (iVar1 >> 7)) * 0x10000 |
         (uint)*(byte *)(param_1 + 0x13) << 0x18;
    if (iVar6 < 0) {
      iVar6 = iVar6 + 0x7f;
    }
    iVar5 = ((uint)*(byte *)(param_1 + 0x1d) - (uint)*(byte *)(param_1 + 0x19)) * iVar3;
    if (iVar5 < 0) {
      iVar5 = iVar5 + 0x7f;
    }
    iVar3 = ((uint)*(byte *)(param_1 + 0x1e) - (uint)*(byte *)(param_1 + 0x1a)) * iVar3;
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0x7f;
    }
    *(uint *)(param_1 + 0x18) =
         (uint)*(byte *)(param_1 + 0x18) + (iVar6 >> 7) |
         ((uint)*(byte *)(param_1 + 0x19) + (iVar5 >> 7)) * 0x100 |
         ((uint)*(byte *)(param_1 + 0x1a) + (iVar3 >> 7)) * 0x10000 |
         (uint)*(byte *)(param_1 + 0x1b) << 0x18;
  }
  if (param_4 == -8) {
    iVar1 = (int)*(short *)(param_1 + 6);
    iVar5 = ((uint)*(byte *)(param_1 + 0x18) - (uint)*(byte *)(param_1 + 0x10)) * iVar1;
    if (iVar5 < 0) {
      iVar5 = iVar5 + 0x7f;
    }
    iVar2 = ((uint)*(byte *)(param_1 + 0x19) - (uint)*(byte *)(param_1 + 0x11)) * iVar1;
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0x7f;
    }
    iVar1 = ((uint)*(byte *)(param_1 + 0x1a) - (uint)*(byte *)(param_1 + 0x12)) * iVar1;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0x7f;
    }
    iVar3 = (int)*(short *)(param_1 + 6);
    iVar6 = ((uint)*(byte *)(param_1 + 0x1c) - (uint)*(byte *)(param_1 + 0x14)) * iVar3;
    *(uint *)(param_1 + 0x10) =
         (uint)*(byte *)(param_1 + 0x10) + (iVar5 >> 7) |
         ((uint)*(byte *)(param_1 + 0x11) + (iVar2 >> 7)) * 0x100 |
         ((uint)*(byte *)(param_1 + 0x12) + (iVar1 >> 7)) * 0x10000 |
         (uint)*(byte *)(param_1 + 0x13) << 0x18;
    if (iVar6 < 0) {
      iVar6 = iVar6 + 0x7f;
    }
    iVar5 = ((uint)*(byte *)(param_1 + 0x1d) - (uint)*(byte *)(param_1 + 0x15)) * iVar3;
    if (iVar5 < 0) {
      iVar5 = iVar5 + 0x7f;
    }
    iVar3 = ((uint)*(byte *)(param_1 + 0x1e) - (uint)*(byte *)(param_1 + 0x16)) * iVar3;
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0x7f;
    }
    *(uint *)(param_1 + 0x14) =
         (uint)*(byte *)(param_1 + 0x14) + (iVar6 >> 7) |
         ((uint)*(byte *)(param_1 + 0x15) + (iVar5 >> 7)) * 0x100 |
         ((uint)*(byte *)(param_1 + 0x16) + (iVar3 >> 7)) * 0x10000 |
         (uint)*(byte *)(param_1 + 0x17) << 0x18;
  }
  if (param_3 == 8) {
    iVar5 = *(short *)(param_1 + 4) + -0x80;
    iVar1 = ((uint)*(byte *)(param_1 + 0x10) - (uint)*(byte *)(param_1 + 0x14)) * iVar5;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0x7f;
    }
    iVar2 = ((uint)*(byte *)(param_1 + 0x11) - (uint)*(byte *)(param_1 + 0x15)) * iVar5;
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0x7f;
    }
    iVar5 = ((uint)*(byte *)(param_1 + 0x12) - (uint)*(byte *)(param_1 + 0x16)) * iVar5;
    if (iVar5 < 0) {
      iVar5 = iVar5 + 0x7f;
    }
    iVar3 = *(short *)(param_1 + 4) + -0x80;
    iVar6 = ((uint)*(byte *)(param_1 + 0x18) - (uint)*(byte *)(param_1 + 0x1c)) * iVar3;
    *(uint *)(param_1 + 0x14) =
         (uint)*(byte *)(param_1 + 0x14) + (iVar1 >> 7) |
         ((uint)*(byte *)(param_1 + 0x15) + (iVar2 >> 7)) * 0x100 |
         ((uint)*(byte *)(param_1 + 0x16) + (iVar5 >> 7)) * 0x10000 |
         (uint)*(byte *)(param_1 + 0x17) << 0x18;
    if (iVar6 < 0) {
      iVar6 = iVar6 + 0x7f;
    }
    iVar5 = ((uint)*(byte *)(param_1 + 0x19) - (uint)*(byte *)(param_1 + 0x1d)) * iVar3;
    if (iVar5 < 0) {
      iVar5 = iVar5 + 0x7f;
    }
    iVar3 = ((uint)*(byte *)(param_1 + 0x1a) - (uint)*(byte *)(param_1 + 0x1e)) * iVar3;
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0x7f;
    }
    *(uint *)(param_1 + 0x1c) =
         (uint)*(byte *)(param_1 + 0x1c) + (iVar6 >> 7) |
         ((uint)*(byte *)(param_1 + 0x1d) + (iVar5 >> 7)) * 0x100 |
         ((uint)*(byte *)(param_1 + 0x1e) + (iVar3 >> 7)) * 0x10000 |
         (uint)*(byte *)(param_1 + 0x1f) << 0x18;
  }
  if (param_4 == 8) {
    iVar5 = *(short *)(param_1 + 6) + -0x80;
    iVar1 = ((uint)*(byte *)(param_1 + 0x10) - (uint)*(byte *)(param_1 + 0x18)) * iVar5;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0x7f;
    }
    iVar2 = ((uint)*(byte *)(param_1 + 0x11) - (uint)*(byte *)(param_1 + 0x19)) * iVar5;
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0x7f;
    }
    iVar5 = ((uint)*(byte *)(param_1 + 0x12) - (uint)*(byte *)(param_1 + 0x1a)) * iVar5;
    if (iVar5 < 0) {
      iVar5 = iVar5 + 0x7f;
    }
    iVar3 = *(short *)(param_1 + 6) + -0x80;
    iVar6 = ((uint)*(byte *)(param_1 + 0x14) - (uint)*(byte *)(param_1 + 0x1c)) * iVar3;
    *(uint *)(param_1 + 0x18) =
         (uint)*(byte *)(param_1 + 0x18) + (iVar1 >> 7) |
         ((uint)*(byte *)(param_1 + 0x19) + (iVar2 >> 7)) * 0x100 |
         ((uint)*(byte *)(param_1 + 0x1a) + (iVar5 >> 7)) * 0x10000 |
         (uint)*(byte *)(param_1 + 0x1b) << 0x18;
    if (iVar6 < 0) {
      iVar6 = iVar6 + 0x7f;
    }
    iVar5 = ((uint)*(byte *)(param_1 + 0x15) - (uint)*(byte *)(param_1 + 0x1d)) * iVar3;
    if (iVar5 < 0) {
      iVar5 = iVar5 + 0x7f;
    }
    iVar3 = ((uint)*(byte *)(param_1 + 0x16) - (uint)*(byte *)(param_1 + 0x1e)) * iVar3;
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0x7f;
    }
    *(uint *)(param_1 + 0x1c) =
         (uint)*(byte *)(param_1 + 0x1c) + (iVar6 >> 7) |
         ((uint)*(byte *)(param_1 + 0x1d) + (iVar5 >> 7)) * 0x100 |
         ((uint)*(byte *)(param_1 + 0x1e) + (iVar3 >> 7)) * 0x10000 |
         (uint)*(byte *)(param_1 + 0x1f) << 0x18;
  }
  *(uint *)(param_2 + 4) = *(uint *)(param_1 + 0x10) | (uint)*(byte *)(param_2 + 7) << 0x18;
  *(undefined4 *)(param_2 + 0xc) = *(undefined4 *)(param_1 + 0x14);
  *(undefined4 *)(param_2 + 0x14) = *(undefined4 *)(param_1 + 0x18);
  *(undefined4 *)(param_2 + 0x1c) = *(undefined4 *)(param_1 + 0x1c);
  return;
}



/* 801048f0 */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_SetTransMatrix, gte_ldv0, gte_ldv3, gte_rtps, gte_rtpt, gte_stsxy, gte_stsxy0, gte_stsxy1, gte_stszotz */


uint * overlay_2_o2_aircraft_terrain_801048f0(uint *param_1)

{
  byte bVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  MATRIX *r0;
  int iVar6;
  uint *puVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  ushort *puVar11;
  int iVar12;
  uint *puVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  undefined *puVar18;
  undefined *puVar19;
  int iVar20;
  undefined auStack_48 [56];
  
  puVar19 = auStack_48;
  puVar18 = auStack_48;
  func_0x800a8f20(param_1,&DAT_800cd774);
  iVar16 = DAT_80112dc4;
                    /* Probable PsyQ macro: addPrim(). */
  *param_1 = *param_1 & 0xff000000 | *(uint *)(*(int *)(DAT_80112dc4 + 0x14) + 0x3fc) & 0xffffff;
  puVar7 = param_1 + 3;
  *(uint *)(*(int *)(iVar16 + 0x14) + 0x3fc) =
       *(uint *)(*(int *)(iVar16 + 0x14) + 0x3fc) & 0xff000000 | (uint)param_1 & 0xffffff;
  func_0x800a2098(1);
  if ((*(char *)(DAT_80112dac + 0x9d4) != '\0') || (0x52 < *(int *)(DAT_80112dc4 + 0x50))) {
    puVar11 = (ushort *)&DAT_1f800000;
    r0 = (MATRIX *)(DAT_80112dac + 0x50);
    gte_SetRotMatrix(r0);
    gte_SetTransMatrix(r0);
    iVar16 = -8;
    iVar15 = -8;
    iVar17 = 8;
    puVar19 = puVar18;
    do {
      iVar14 = DAT_80112dac;
      iVar6 = *(int *)(DAT_80112dac + 0x28);
      if (iVar6 < 0) {
        iVar6 = iVar6 + 0x7f;
      }
      puVar11[1] = (short)iVar16 + (short)(iVar6 >> 7);
      iVar8 = *(int *)(iVar14 + 0x28);
      iVar6 = iVar8;
      if (iVar8 < 0) {
        iVar6 = iVar8 + 0x7f;
      }
      puVar11[3] = (short)iVar8 + (short)(iVar6 >> 7) * -0x80;
      iVar6 = -8;
      if (*(int *)(iVar14 + 0x28) < 0) {
        puVar11[1] = puVar11[1] - 1;
        puVar11[3] = puVar11[3] + 0x80;
      }
      iVar14 = (int)(short)iVar16;
      puVar13 = puVar7;
      do {
        iVar9 = *(int *)(DAT_80112dac + 0x20);
        *(int *)(puVar19 + 0x30) = iVar9;
        iVar8 = iVar9;
        if (iVar9 < 0) {
          iVar8 = iVar9 + 0x7f;
        }
        sVar5 = (short)iVar6;
        sVar2 = (short)(iVar8 >> 7);
        *puVar11 = sVar5 + sVar2;
        puVar11[2] = (short)iVar9 + sVar2 * -0x80;
        if (iVar9 < 0) {
          *puVar11 = *puVar11 - 1;
          puVar11[2] = puVar11[2] + 0x80;
        }
        puVar7 = puVar13 + 9;
        if (sVar5 == iVar15) {
          uVar3 = (ushort)((int)(uint)*(byte *)(DAT_80112dc8 +
                                               ((int)(short)*puVar11 +
                                               ((short)puVar11[1] + 0x80) * 0x102 + 0x80) / 2) >>
                          ((*puVar11 & 1) << 2)) & 0xf;
          puVar11[0x10] = (ushort)((int)(short)*puVar11 << 7);
          puVar11[4] = uVar3 * 0x80;
          puVar11[0x11] = uVar3 * -0x80;
          puVar11[0x12] = (ushort)((int)((uint)puVar11[1] << 0x10) >> 9);
        }
        else {
          *(undefined4 *)(puVar11 + 0x10) = *(undefined4 *)(puVar11 + 0x14);
          *(undefined4 *)(puVar11 + 0x12) = *(undefined4 *)(puVar11 + 0x16);
          puVar11[4] = puVar11[5];
        }
        iVar8 = DAT_80112dc8;
        uVar3 = *puVar11;
        iVar9 = (int)(short)uVar3;
        puVar11[5] = (ushort)(((int)(uint)*(byte *)(DAT_80112dc8 +
                                                   ((int)(short)*puVar11 +
                                                   ((short)puVar11[1] + 0x80) * 0x102 + 0x81) / 2)
                               >> (((int)(short)*puVar11 + 1U & 1) << 2) & 0xfU) << 7);
        puVar11[6] = (ushort)(((int)(uint)*(byte *)(iVar8 + ((int)(short)*puVar11 +
                                                            ((short)puVar11[1] + 0x81) * 0x102 +
                                                            0x80) / 2) >> ((*puVar11 & 1) << 2) &
                              0xfU) << 7);
        bVar1 = *(byte *)(iVar8 + (iVar9 + ((short)puVar11[1] + 0x81) * 0x102 + 0x81) / 2);
        puVar11[0x14] = (uVar3 + 1) * 0x80;
        puVar11[0x15] = -puVar11[5];
        puVar11[0x18] = (ushort)(iVar9 << 7);
        uVar4 = (ushort)((int)(uint)bVar1 >> ((iVar9 + 1U & 1) << 2)) & 0xf;
        puVar11[0x16] = (ushort)((int)((uint)puVar11[1] << 0x10) >> 9);
        puVar11[0x1c] = (uVar3 + 1) * 0x80;
        puVar11[7] = uVar4 * 0x80;
        puVar11[0x1a] = (short)((int)((uint)puVar11[1] << 0x10) >> 9) + 0x80;
        puVar11[0x1e] = (short)((int)((uint)puVar11[1] << 0x10) >> 9) + 0x80;
        puVar11[0x1d] = uVar4 * -0x80;
        puVar11[0x19] = -puVar11[6];
        if (sVar5 == iVar15) {
          iVar8 = ((int)(short)puVar11[5] - (int)(short)puVar11[4]) * (int)(short)puVar11[2];
          puVar11[0x10] = puVar11[0x10] + puVar11[2];
          puVar11[0x18] = puVar11[0x18] + puVar11[2];
          if (iVar8 < 0) {
            iVar8 = iVar8 + 0x7f;
          }
          iVar9 = ((int)(short)puVar11[7] - (int)(short)puVar11[6]) * (int)(short)puVar11[2];
          puVar11[4] = puVar11[4] + (short)(iVar8 >> 7);
          if (iVar9 < 0) {
            iVar9 = iVar9 + 0x7f;
          }
          puVar11[6] = puVar11[6] + (short)(iVar9 >> 7);
          puVar11[0x11] = -puVar11[4];
          puVar11[0x19] = -puVar11[6];
        }
        if (sVar5 == iVar17) {
          iVar8 = ((int)(short)puVar11[5] - (int)(short)puVar11[4]) * ((short)puVar11[2] + -0x80);
          puVar11[0x14] = puVar11[2] + (puVar11[0x14] - 0x80);
          puVar11[0x1c] = puVar11[2] + (puVar11[0x1c] - 0x80);
          if (iVar8 < 0) {
            iVar8 = iVar8 + 0x7f;
          }
          iVar9 = ((int)(short)puVar11[7] - (int)(short)puVar11[6]) * ((short)puVar11[2] + -0x80);
          puVar11[5] = puVar11[5] + (short)(iVar8 >> 7);
          if (iVar9 < 0) {
            iVar9 = iVar9 + 0x7f;
          }
          puVar11[7] = puVar11[7] + (short)(iVar9 >> 7);
          puVar11[0x15] = -puVar11[5];
          puVar11[0x1d] = -puVar11[7];
        }
        if (iVar14 == iVar15) {
          iVar8 = ((int)(short)puVar11[6] - (int)(short)puVar11[4]) * (int)(short)puVar11[3];
          puVar11[0x12] = puVar11[0x12] + puVar11[3];
          puVar11[0x16] = puVar11[0x16] + puVar11[3];
          if (iVar8 < 0) {
            iVar8 = iVar8 + 0x7f;
          }
          iVar9 = ((int)(short)puVar11[7] - (int)(short)puVar11[5]) * (int)(short)puVar11[3];
          puVar11[4] = puVar11[4] + (short)(iVar8 >> 7);
          if (iVar9 < 0) {
            iVar9 = iVar9 + 0x7f;
          }
          puVar11[5] = puVar11[5] + (short)(iVar9 >> 7);
          puVar11[0x11] = -puVar11[4];
          puVar11[0x15] = -puVar11[5];
        }
        if (iVar14 == iVar17) {
          iVar8 = ((int)(short)puVar11[6] - (int)(short)puVar11[4]) * ((short)puVar11[3] + -0x80);
          puVar11[0x1a] = puVar11[3] + (puVar11[0x1a] - 0x80);
          puVar11[0x1e] = puVar11[3] + (puVar11[0x1e] - 0x80);
          if (iVar8 < 0) {
            iVar8 = iVar8 + 0x7f;
          }
          iVar9 = ((int)(short)puVar11[7] - (int)(short)puVar11[5]) * ((short)puVar11[3] + -0x80);
          puVar11[6] = puVar11[6] + (short)(iVar8 >> 7);
          if (iVar9 < 0) {
            iVar9 = iVar9 + 0x7f;
          }
          puVar11[7] = puVar11[7] + (short)(iVar9 >> 7);
          puVar11[0x19] = -puVar11[6];
          puVar11[0x1d] = -puVar11[7];
        }
        if (sVar5 == iVar15) {
          gte_ldv0((SVECTOR *)(puVar11 + 0x10));
          gte_rtps();
          gte_stsxy((long *)(puVar13 + 2));
        }
        else {
          gte_stsxy0((long *)(puVar13 + 2));
        }
        gte_ldv3((SVECTOR *)(puVar11 + 0x14),(SVECTOR *)(puVar11 + 0x18),(SVECTOR *)(puVar11 + 0x1c)
                );
        iVar8 = DAT_80112dac;
        gte_rtpt();
        iVar9 = (int)(short)puVar11[4];
        if (iVar9 < 0) {
          iVar9 = iVar9 + 0x7f;
        }
        iVar10 = (int)(short)puVar11[5];
        *(undefined4 *)(puVar11 + 8) = *(undefined4 *)((iVar9 >> 7) * 4 + DAT_80112dac + 0x894);
        if (iVar10 < 0) {
          iVar10 = iVar10 + 0x7f;
        }
        iVar9 = (int)(short)puVar11[6];
        *(undefined4 *)(puVar11 + 10) = *(undefined4 *)((iVar10 >> 7) * 4 + iVar8 + 0x894);
        if (iVar9 < 0) {
          iVar9 = iVar9 + 0x7f;
        }
        iVar10 = (int)(short)puVar11[7];
        *(undefined4 *)(puVar11 + 0xc) = *(undefined4 *)((iVar9 >> 7) * 4 + iVar8 + 0x894);
        if (iVar10 < 0) {
          iVar10 = iVar10 + 0x7f;
        }
        *(undefined4 *)(puVar11 + 0xe) = *(undefined4 *)((iVar10 >> 7) * 4 + iVar8 + 0x894);
        gte_stsxy0((long *)(puVar13 + 4));
        gte_stsxy1((long *)(puVar13 + 6));
        gte_stsxy((long *)(puVar13 + 8));
        gte_stszotz((long *)(puVar19 + 0x30));
        if ((short)iVar6 == iVar15) {
          iVar9 = (int)(short)puVar11[2];
          iVar8 = ((uint)*(byte *)(puVar11 + 10) - (uint)*(byte *)(puVar11 + 8)) * iVar9;
          if (iVar8 < 0) {
            iVar8 = iVar8 + 0x7f;
          }
          iVar10 = ((uint)*(byte *)((int)puVar11 + 0x15) - (uint)*(byte *)((int)puVar11 + 0x11)) *
                   iVar9;
          if (iVar10 < 0) {
            iVar10 = iVar10 + 0x7f;
          }
          iVar9 = ((uint)*(byte *)(puVar11 + 0xb) - (uint)*(byte *)(puVar11 + 9)) * iVar9;
          if (iVar9 < 0) {
            iVar9 = iVar9 + 0x7f;
          }
          iVar12 = (int)(short)puVar11[2];
          iVar20 = ((uint)*(byte *)(puVar11 + 0xe) - (uint)*(byte *)(puVar11 + 0xc)) * iVar12;
          *(uint *)(puVar11 + 8) =
               (uint)*(byte *)(puVar11 + 8) + (iVar8 >> 7) |
               ((uint)*(byte *)((int)puVar11 + 0x11) + (iVar10 >> 7)) * 0x100 |
               ((uint)*(byte *)(puVar11 + 9) + (iVar9 >> 7)) * 0x10000 |
               (uint)*(byte *)((int)puVar11 + 0x13) << 0x18;
          if (iVar20 < 0) {
            iVar20 = iVar20 + 0x7f;
          }
          iVar8 = ((uint)*(byte *)((int)puVar11 + 0x1d) - (uint)*(byte *)((int)puVar11 + 0x19)) *
                  iVar12;
          if (iVar8 < 0) {
            iVar8 = iVar8 + 0x7f;
          }
          iVar12 = ((uint)*(byte *)(puVar11 + 0xf) - (uint)*(byte *)(puVar11 + 0xd)) * iVar12;
          if (iVar12 < 0) {
            iVar12 = iVar12 + 0x7f;
          }
          *(uint *)(puVar11 + 0xc) =
               (uint)*(byte *)(puVar11 + 0xc) + (iVar20 >> 7) |
               ((uint)*(byte *)((int)puVar11 + 0x19) + (iVar8 >> 7)) * 0x100 |
               ((uint)*(byte *)(puVar11 + 0xd) + (iVar12 >> 7)) * 0x10000 |
               (uint)*(byte *)((int)puVar11 + 0x1b) << 0x18;
        }
        if (iVar14 == iVar15) {
          iVar9 = (int)(short)puVar11[3];
          iVar8 = ((uint)*(byte *)(puVar11 + 0xc) - (uint)*(byte *)(puVar11 + 8)) * iVar9;
          if (iVar8 < 0) {
            iVar8 = iVar8 + 0x7f;
          }
          iVar10 = ((uint)*(byte *)((int)puVar11 + 0x19) - (uint)*(byte *)((int)puVar11 + 0x11)) *
                   iVar9;
          if (iVar10 < 0) {
            iVar10 = iVar10 + 0x7f;
          }
          iVar9 = ((uint)*(byte *)(puVar11 + 0xd) - (uint)*(byte *)(puVar11 + 9)) * iVar9;
          if (iVar9 < 0) {
            iVar9 = iVar9 + 0x7f;
          }
          iVar12 = (int)(short)puVar11[3];
          iVar20 = ((uint)*(byte *)(puVar11 + 0xe) - (uint)*(byte *)(puVar11 + 10)) * iVar12;
          *(uint *)(puVar11 + 8) =
               (uint)*(byte *)(puVar11 + 8) + (iVar8 >> 7) |
               ((uint)*(byte *)((int)puVar11 + 0x11) + (iVar10 >> 7)) * 0x100 |
               ((uint)*(byte *)(puVar11 + 9) + (iVar9 >> 7)) * 0x10000 |
               (uint)*(byte *)((int)puVar11 + 0x13) << 0x18;
          if (iVar20 < 0) {
            iVar20 = iVar20 + 0x7f;
          }
          iVar8 = ((uint)*(byte *)((int)puVar11 + 0x1d) - (uint)*(byte *)((int)puVar11 + 0x15)) *
                  iVar12;
          if (iVar8 < 0) {
            iVar8 = iVar8 + 0x7f;
          }
          iVar12 = ((uint)*(byte *)(puVar11 + 0xf) - (uint)*(byte *)(puVar11 + 0xb)) * iVar12;
          if (iVar12 < 0) {
            iVar12 = iVar12 + 0x7f;
          }
          *(uint *)(puVar11 + 10) =
               (uint)*(byte *)(puVar11 + 10) + (iVar20 >> 7) |
               ((uint)*(byte *)((int)puVar11 + 0x15) + (iVar8 >> 7)) * 0x100 |
               ((uint)*(byte *)(puVar11 + 0xb) + (iVar12 >> 7)) * 0x10000 |
               (uint)*(byte *)((int)puVar11 + 0x17) << 0x18;
        }
        if ((short)iVar6 == iVar17) {
          iVar9 = (short)puVar11[2] + -0x80;
          iVar8 = ((uint)*(byte *)(puVar11 + 8) - (uint)*(byte *)(puVar11 + 10)) * iVar9;
          if (iVar8 < 0) {
            iVar8 = iVar8 + 0x7f;
          }
          iVar10 = ((uint)*(byte *)((int)puVar11 + 0x11) - (uint)*(byte *)((int)puVar11 + 0x15)) *
                   iVar9;
          if (iVar10 < 0) {
            iVar10 = iVar10 + 0x7f;
          }
          iVar9 = ((uint)*(byte *)(puVar11 + 9) - (uint)*(byte *)(puVar11 + 0xb)) * iVar9;
          if (iVar9 < 0) {
            iVar9 = iVar9 + 0x7f;
          }
          iVar12 = (short)puVar11[2] + -0x80;
          iVar20 = ((uint)*(byte *)(puVar11 + 0xc) - (uint)*(byte *)(puVar11 + 0xe)) * iVar12;
          *(uint *)(puVar11 + 10) =
               (uint)*(byte *)(puVar11 + 10) + (iVar8 >> 7) |
               ((uint)*(byte *)((int)puVar11 + 0x15) + (iVar10 >> 7)) * 0x100 |
               ((uint)*(byte *)(puVar11 + 0xb) + (iVar9 >> 7)) * 0x10000 |
               (uint)*(byte *)((int)puVar11 + 0x17) << 0x18;
          if (iVar20 < 0) {
            iVar20 = iVar20 + 0x7f;
          }
          iVar8 = ((uint)*(byte *)((int)puVar11 + 0x19) - (uint)*(byte *)((int)puVar11 + 0x1d)) *
                  iVar12;
          if (iVar8 < 0) {
            iVar8 = iVar8 + 0x7f;
          }
          iVar12 = ((uint)*(byte *)(puVar11 + 0xd) - (uint)*(byte *)(puVar11 + 0xf)) * iVar12;
          if (iVar12 < 0) {
            iVar12 = iVar12 + 0x7f;
          }
          *(uint *)(puVar11 + 0xe) =
               (uint)*(byte *)(puVar11 + 0xe) + (iVar20 >> 7) |
               ((uint)*(byte *)((int)puVar11 + 0x1d) + (iVar8 >> 7)) * 0x100 |
               ((uint)*(byte *)(puVar11 + 0xf) + (iVar12 >> 7)) * 0x10000 |
               (uint)*(byte *)((int)puVar11 + 0x1f) << 0x18;
        }
        if (iVar14 == iVar17) {
          iVar9 = (short)puVar11[3] + -0x80;
          iVar8 = ((uint)*(byte *)(puVar11 + 8) - (uint)*(byte *)(puVar11 + 0xc)) * iVar9;
          if (iVar8 < 0) {
            iVar8 = iVar8 + 0x7f;
          }
          iVar10 = ((uint)*(byte *)((int)puVar11 + 0x11) - (uint)*(byte *)((int)puVar11 + 0x19)) *
                   iVar9;
          if (iVar10 < 0) {
            iVar10 = iVar10 + 0x7f;
          }
          iVar9 = ((uint)*(byte *)(puVar11 + 9) - (uint)*(byte *)(puVar11 + 0xd)) * iVar9;
          if (iVar9 < 0) {
            iVar9 = iVar9 + 0x7f;
          }
          iVar12 = (short)puVar11[3] + -0x80;
          iVar20 = ((uint)*(byte *)(puVar11 + 10) - (uint)*(byte *)(puVar11 + 0xe)) * iVar12;
          *(uint *)(puVar11 + 0xc) =
               (uint)*(byte *)(puVar11 + 0xc) + (iVar8 >> 7) |
               ((uint)*(byte *)((int)puVar11 + 0x19) + (iVar10 >> 7)) * 0x100 |
               ((uint)*(byte *)(puVar11 + 0xd) + (iVar9 >> 7)) * 0x10000 |
               (uint)*(byte *)((int)puVar11 + 0x1b) << 0x18;
          if (iVar20 < 0) {
            iVar20 = iVar20 + 0x7f;
          }
          iVar8 = ((uint)*(byte *)((int)puVar11 + 0x15) - (uint)*(byte *)((int)puVar11 + 0x1d)) *
                  iVar12;
          if (iVar8 < 0) {
            iVar8 = iVar8 + 0x7f;
          }
          iVar12 = ((uint)*(byte *)(puVar11 + 0xb) - (uint)*(byte *)(puVar11 + 0xf)) * iVar12;
          if (iVar12 < 0) {
            iVar12 = iVar12 + 0x7f;
          }
          *(uint *)(puVar11 + 0xe) =
               (uint)*(byte *)(puVar11 + 0xe) + (iVar20 >> 7) |
               ((uint)*(byte *)((int)puVar11 + 0x1d) + (iVar8 >> 7)) * 0x100 |
               ((uint)*(byte *)(puVar11 + 0xf) + (iVar12 >> 7)) * 0x10000 |
               (uint)*(byte *)((int)puVar11 + 0x1f) << 0x18;
        }
        puVar13[1] = *(uint *)(puVar11 + 8) | 0x38000000;
        puVar13[3] = *(uint *)(puVar11 + 10);
        puVar13[5] = *(uint *)(puVar11 + 0xc);
        puVar13[7] = *(uint *)(puVar11 + 0xe);
        iVar8 = DAT_80112dc4;
        iVar9 = *(int *)(puVar19 + 0x30);
        iVar6 = iVar6 + 1;
        *puVar13 = *(uint *)((iVar9 >> 6) * 4 + *(int *)(DAT_80112dc4 + 0x14)) | 0x8000000;
        *(uint *)((iVar9 >> 6) * 4 + *(int *)(iVar8 + 0x14)) = (uint)puVar13 & 0xffffff;
        puVar13 = puVar7;
      } while (iVar6 * 0x10000 >> 0x10 < 9);
      iVar16 = iVar16 + 1;
    } while (iVar16 * 0x10000 >> 0x10 < 9);
  }
  if ((*(char *)(DAT_80112dac + 0x9d4) == '\0') &&
     (iVar16 = *(int *)(DAT_80112dc4 + 0x50), 0x3b < iVar16)) {
    if (iVar16 < 0x42) {
      sVar5 = ((short)iVar16 + -0x3c) * -8 + 0x9a;
      *(short *)(puVar19 + 0x20) = sVar5;
      *(short *)(puVar19 + 0x10) = sVar5;
      sVar5 = (short)*(undefined4 *)(DAT_80112dc4 + 0x50) * 8 + -0x146;
      *(short *)(puVar19 + 0x28) = sVar5;
      *(short *)(puVar19 + 0x18) = sVar5;
      sVar5 = *(short *)(*(int *)(DAT_80112dc4 + 0x16c) + 0x42) + 0x99;
      *(short *)(puVar19 + 0x1a) = sVar5;
      *(short *)(puVar19 + 0x12) = sVar5;
      sVar5 = *(short *)(*(int *)(DAT_80112dc4 + 0x16c) + 0x42) + 0x9b;
    }
    else if (iVar16 < 0x52) {
                    /* Possible PsyQ macro: setTile() */
      *(undefined2 *)(puVar19 + 0x20) = 0x60;
      *(undefined2 *)(puVar19 + 0x10) = 0x60;
      *(undefined2 *)(puVar19 + 0x28) = 0xe0;
      *(undefined2 *)(puVar19 + 0x18) = 0xe0;
      sVar5 = *(short *)(*(int *)(DAT_80112dc4 + 0x16c) + 0x42) + 0x9a +
              ((short)*(undefined4 *)(DAT_80112dc4 + 0x50) + -0x42) * -8;
      *(short *)(puVar19 + 0x1a) = sVar5;
      *(short *)(puVar19 + 0x12) = sVar5;
      sVar5 = ((short)*(undefined4 *)(DAT_80112dc4 + 0x50) + -0x42) * 8 +
              *(short *)(*(int *)(DAT_80112dc4 + 0x16c) + 0x42) + 0x9a;
    }
    else {
      *(undefined2 *)(puVar19 + 0x20) = 0x60;
      *(undefined2 *)(puVar19 + 0x10) = 0x60;
      *(undefined2 *)(puVar19 + 0x28) = 0xe0;
      *(undefined2 *)(puVar19 + 0x18) = 0xe0;
      sVar5 = *(short *)(*(int *)(DAT_80112dc4 + 0x16c) + 0x42) + 0x1a;
      *(short *)(puVar19 + 0x1a) = sVar5;
      *(short *)(puVar19 + 0x12) = sVar5;
      sVar5 = *(short *)(*(int *)(DAT_80112dc4 + 0x16c) + 0x42) + 0x11a;
    }
    *(short *)(puVar19 + 0x2a) = sVar5;
    *(short *)(puVar19 + 0x22) = sVar5;
    if (*(int *)(DAT_80112dc4 + 0x50) == 0x3c) {
      func_0x8002db4c(100);
    }
    if (*(int *)(DAT_80112dc4 + 0x50) == 0x52) {
      func_0x8002db4c(0x66);
    }
    puVar13 = puVar7;
    if (*(int *)(DAT_80112dc4 + 0x50) - 0x52U < 0x20) {
      *(undefined *)((int)puVar7 + 3) = 3;
                    /* Probable PsyQ macro: setTile() + setSemiTrans(tile, 1) */
      *(undefined *)((int)puVar7 + 7) = 0x62;
      iVar16 = DAT_80112dac;
      iVar15 = *(int *)(DAT_80112dac + 0x20);
      puVar13 = puVar7 + 4;
      if (iVar15 < 0) {
        iVar15 = iVar15 + 0xff;
      }
      *(short *)(puVar7 + 2) = (short)((uint)iVar15 >> 8) + 0x92;
      iVar15 = DAT_80112dc4;
      iVar16 = *(int *)(iVar16 + 0x28);
      if (iVar16 < 0) {
        iVar16 = iVar16 + 0xff;
      }
      *(short *)((int)puVar7 + 10) = ((short)((uint)iVar16 >> 8) + 8) * -2 + 0x9a;
      *(undefined2 *)(puVar7 + 3) = 0x10;
      *(undefined2 *)((int)puVar7 + 0xe) = 0x20;
      *(char *)(puVar7 + 1) = ((char)*(undefined4 *)(iVar15 + 0x50) + -0x52) * -2 + -0x80;
      *(char *)((int)puVar7 + 5) = ((char)*(undefined4 *)(DAT_80112dc4 + 0x50) + -0x52) * -2 + -0x80
      ;
      *(char *)((int)puVar7 + 6) = ((char)*(undefined4 *)(DAT_80112dc4 + 0x50) + -0x52) * -2 + -0x80
      ;
      iVar16 = DAT_80112dc4;
                    /* Probable PsyQ macro: addPrim(). */
      *puVar7 = *puVar7 & 0xff000000 | *(uint *)(*(int *)(DAT_80112dc4 + 0x14) + 0x3fc) & 0xffffff;
      *(uint *)(*(int *)(iVar16 + 0x14) + 0x3fc) =
           *(uint *)(*(int *)(iVar16 + 0x14) + 0x3fc) & 0xff000000 | (uint)puVar7 & 0xffffff;
    }
    *(undefined *)((int)puVar13 + 3) = 9;
                    /* Probable PsyQ macro: setPolyFT4() */
    *(undefined *)((int)puVar13 + 7) = 0x2c;
    iVar16 = DAT_80112dc4;
    *(undefined2 *)(puVar13 + 2) = *(undefined2 *)(puVar19 + 0x10);
    *(undefined2 *)((int)puVar13 + 10) = *(undefined2 *)(puVar19 + 0x12);
    *(undefined2 *)(puVar13 + 4) = *(undefined2 *)(puVar19 + 0x18);
    *(undefined2 *)((int)puVar13 + 0x12) = *(undefined2 *)(puVar19 + 0x1a);
    *(undefined2 *)(puVar13 + 6) = *(undefined2 *)(puVar19 + 0x20);
    *(undefined2 *)((int)puVar13 + 0x1a) = *(undefined2 *)(puVar19 + 0x22);
    *(undefined2 *)(puVar13 + 8) = *(undefined2 *)(puVar19 + 0x28);
    *(undefined2 *)((int)puVar13 + 0x22) = *(undefined2 *)(puVar19 + 0x2a);
    iVar16 = *(int *)(iVar16 + 0x50);
    puVar7 = puVar13 + 10;
    if (iVar16 < 0x52) {
      *(undefined *)(puVar13 + 1) = 0x80;
      *(undefined *)((int)puVar13 + 5) = 0x80;
      *(undefined *)((int)puVar13 + 6) = 0x80;
    }
    else if (iVar16 < 0x72) {
      *(char *)(puVar13 + 1) = ((char)iVar16 + -0x52) * -4 + -0x80;
      *(char *)((int)puVar13 + 5) =
           ((char)*(undefined4 *)(DAT_80112dc4 + 0x50) + -0x52) * -4 + -0x80;
      *(char *)((int)puVar13 + 6) =
           ((char)*(undefined4 *)(DAT_80112dc4 + 0x50) + -0x52) * -4 + -0x80;
    }
    else {
      *(undefined *)(puVar13 + 1) = 0;
      *(undefined *)((int)puVar13 + 5) = 0;
      *(undefined *)((int)puVar13 + 6) = 0;
    }
    *(undefined2 *)((int)puVar13 + 0x16) = 0x25;
    *(undefined2 *)((int)puVar13 + 0xe) = 0x5714;
    *(undefined *)(puVar13 + 5) = 0x7f;
                    /* Possible PsyQ macro: setSprt16() + setSemiTrans(sprt16, 1) +
                       setShadeTex(sprt16, 1) */
    *(undefined *)((int)puVar13 + 0x1d) = 0x7f;
    *(undefined *)(puVar13 + 9) = 0x7f;
                    /* Possible PsyQ macro: setSprt16() + setSemiTrans(sprt16, 1) +
                       setShadeTex(sprt16, 1) */
    *(undefined *)((int)puVar13 + 0x25) = 0x7f;
    *(undefined *)(puVar13 + 3) = 0;
    *(undefined *)((int)puVar13 + 0xd) = 0;
    *(undefined *)((int)puVar13 + 0x15) = 0;
    *(undefined *)(puVar13 + 7) = 0;
    iVar16 = DAT_80112dc4;
                    /* Probable PsyQ macro: addPrim(). */
    *puVar13 = *puVar13 & 0xff000000 | *(uint *)(*(int *)(DAT_80112dc4 + 0x14) + 0x3fc) & 0xffffff;
    *(uint *)(*(int *)(iVar16 + 0x14) + 0x3fc) =
         *(uint *)(*(int *)(iVar16 + 0x14) + 0x3fc) & 0xff000000 | (uint)puVar13 & 0xffffff;
  }
  return puVar7;
}



/* 80105c20 */
/* upstream candidate. visible returns param_1 / invokes gte_SetRotMatrix, gte_SetTransMatrix, gte_ldv0, gte_rtps, gte_stdp, gte_stflg, gte_stsxy, gte_stszotz */


undefined4 overlay_2_o2_aircraft_timer_draw_80105c20(undefined4 param_1)

{
  MATRIX *r0;
  int iVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined auStack_38 [40];
  
  puVar3 = auStack_38;
  puVar2 = &DAT_80110000;
  if (-1 < *(int *)(DAT_80112dac + 0x9c4)) {
    r0 = (MATRIX *)(DAT_80112dac + 0x50);
    iVar1 = DAT_80112dac;
    gte_SetRotMatrix(r0);
    gte_SetTransMatrix(r0);
    gte_ldv0((SVECTOR *)(iVar1 + 0x9bc));
    gte_rtps();
    gte_stsxy((long *)(puVar3 + 0x10));
    gte_stdp((long *)(puVar3 + 0x18));
    gte_stflg((long *)(puVar3 + 0x1c));
    gte_stszotz((long *)(puVar3 + 0x20));
    overlay_2_o2_text_at_800f33a8(*(short *)(puVar3 + 0x10) + -10,(int)*(short *)(puVar3 + 0x12));
    overlay_2_o2_text_rgb_800f33d0(0x80,0x80,0x80);
    overlay_2_o2_text_printf_800f4ae0(s__2d__2d_800cd77c,*(int *)(*(int *)(puVar2 + 0x2dac) + 0x9c4) / 0x3c,
                 *(int *)(*(int *)(puVar2 + 0x2dac) + 0x9c4) % 0x3c);
  }
  return param_1;
}



/* 80105d54 */
/* upstream candidate. Purpose unresolved */


undefined4 overlay_2_o2_aircraft_move_80105d54(void)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  
  uVar3 = 0;
  if (0 < *(int *)(DAT_80112dac + 0x78)) {
    iVar4 = func_0x800a60f8((int)*(short *)(DAT_80112dac + 0x7e));
    iVar4 = *(int *)(DAT_80112dac + 0x74) * iVar4;
    if (iVar4 < 0) {
      iVar4 = iVar4 + 0xfff;
    }
    iVar5 = func_0x800a61c8((int)*(short *)(DAT_80112dac + 0x7e));
    iVar2 = DAT_80112dac;
    iVar5 = *(int *)(DAT_80112dac + 0x74) * iVar5;
    uVar3 = 1;
    if (iVar5 < 0) {
      iVar5 = iVar5 + 0xfff;
    }
    piVar1 = (int *)(DAT_80112dac + 0x78);
    *(int *)(DAT_80112dac + 0x20) = *(int *)(DAT_80112dac + 0x20) + (iVar4 >> 0xc);
    *(int *)(iVar2 + 0x78) = *piVar1 + -1;
    *(int *)(iVar2 + 0x28) = *(int *)(iVar2 + 0x28) + (iVar5 >> 0xc);
  }
  return uVar3;
}



/* 80105e18 */
/* upstream candidate. body: return; */


void overlay_2_o2_aircraft_script_idle_80105e18(void)

{
  return;
}



/* 80105e20 */
/* upstream candidate. loop */


void overlay_2_o2_aircraft_script_tick_80105e20(void)

{
  int iVar1;
  
  if ((int)**(short **)(DAT_80112dac + 0x9c8) == *(int *)(DAT_80112dc4 + 0x50)) {
    do {
      (*(code *)(&PTR_FUN_80112b9c)[*(byte *)(*(short **)(DAT_80112dac + 0x9c8) + 1)])
                ((int)**(short **)(DAT_80112dac + 0x9c8));
      iVar1 = *(int *)(DAT_80112dac + 0x9c8);
      *(int *)(DAT_80112dac + 0x9c8) = iVar1 + 0x10;
    } while ((int)*(short *)(iVar1 + 0x10) == *(int *)(DAT_80112dc4 + 0x50));
  }
  overlay_2_o2_aircraft_move_80105d54();
  overlay_2_o2_aircraft_markers_tick_801030e0();
  *(int *)(DAT_80112dc4 + 0x50) = *(int *)(DAT_80112dc4 + 0x50) + 1;
  return;
}



/* 80105f04 */
/* upstream candidate. loop */


void overlay_2_o2_aircraft_panel_records_80105f04(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    iVar1 = func_0x80027410(0x20);
    iVar2 = iVar3 * 4;
    iVar3 = iVar3 + 1;
    *(int *)(DAT_80112dac + iVar2 + 0x9dc) = iVar1;
    *(undefined2 *)(iVar1 + 4) = 0;
    *(undefined2 *)(iVar1 + 6) = 0;
    *(undefined2 *)(iVar1 + 2) = 0xffff;
    *(undefined2 *)(iVar1 + 0x1c) = 0xffff;
    *(undefined2 *)(iVar1 + 0x1e) = 0xffff;
  } while (iVar3 < 0x20);
  return;
}



/* 80105f78 */
/* upstream candidate. loop */


void overlay_2_o2_aircraft_panel_slots_80105f78(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  *(undefined2 *)(DAT_80112dac + 0x9cc) = 0;
  do {
    uVar1 = func_0x80027410(4);
    iVar2 = iVar3 * 4;
    iVar3 = iVar3 + 1;
    *(undefined4 *)(DAT_80112dac + iVar2 + 0xa5c) = uVar1;
  } while (iVar3 < 8);
  return;
}



/* 80105f80 */
/* unresolved. loop */


void overlay_2_entry_80105f80(void)

{
  int in_v0;
  undefined4 uVar1;
  int in_v1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  *(undefined2 *)(in_v1 + 0x9cc) = 0;
  do {
    uVar1 = func_0x80027410(4);
    iVar2 = iVar3 * 4;
    iVar3 = iVar3 + 1;
    *(undefined4 *)(*(int *)(in_v0 + 0x2dac) + iVar2 + 0xa5c) = uVar1;
  } while (iVar3 < 8);
  return;
}



/* 80105fd8 */
/* upstream candidate. body: func_0x80027538(DAT_80112dac); return; */


void overlay_2_o2_aircraft_panel_release_80105fd8(void)

{
  func_0x80027538(DAT_80112dac);
  return;
}



/* 80105fe0 */
/* unresolved. body: func_0x80027538(); return; */


/* Possible op_vnew.obj/__builtin_vec_new
   Possible op_vdel.obj/__builtin_vec_delete */

void overlay_2_entry_80105fe0(void)

{
  func_0x80027538();
  return;
}



/* 80106000 */
/* upstream candidate. loop */


void overlay_2_o2_aircraft_preview_begin_80106000(void)

{
  int iVar1;
  
  iVar1 = 2;
  *(undefined *)(DAT_80112dac + 0x9d5) = 1;
  *(undefined4 *)(DAT_80112dc4 + 0x50) = 0;
  overlay_2_o2_fade_set_800dee08(1,1,0,0x78);
  do {
    overlay_2_o2_flag_800def94(iVar1,0);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 5);
  return;
}



/* 8010606c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_aircraft_preview_tick_8010606c(void)

{
  int iVar1;
  
  overlay_2_o2_aircraft_camera_80102184();
  if (*(int *)(DAT_80112dc4 + 0x50) < 0x28) {
    *(undefined *)(DAT_80112dac + 0x9d9) = 1;
  }
  else if (*(int *)(DAT_80112dc4 + 0x50) < 0x10e) {
    *(undefined *)(DAT_80112dac + 0x9d9) = 2;
  }
  else {
    *(undefined *)(DAT_80112dac + 0x9d9) = 0;
  }
  iVar1 = *(int *)(DAT_80112dc4 + 0x50);
  if (iVar1 < 0x1e) {
LAB_80106168:
    *(undefined *)(DAT_80112dac + 0x9d8) = 0;
  }
  else if (iVar1 < 0x23) {
    *(undefined *)(DAT_80112dac + 0x9d8) = 1;
  }
  else if (iVar1 < 0x2d) {
    *(undefined *)(DAT_80112dac + 0x9d8) = 2;
  }
  else if (iVar1 < 0x32) {
    *(undefined *)(DAT_80112dac + 0x9d8) = 3;
  }
  else {
    if (0x36 < iVar1) goto LAB_80106168;
    *(undefined *)(DAT_80112dac + 0x9d8) = 4;
  }
  overlay_2_o2_flag_800def94(1,*(undefined *)(DAT_80112dac + 0x9d8));
  if (0x78 < *(int *)(DAT_80112dc4 + 0x50)) {
    *(char *)(DAT_80112dac + 0x9d4) = *(char *)(DAT_80112dac + 0x9d4) + '\x01';
    *(undefined *)(DAT_80112dac + 0x9d5) = 0;
    if (0x78 < *(int *)(DAT_80112dc4 + 0x50)) goto LAB_8010628c;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    *(char *)(DAT_80112dac + 0x9d4) = *(char *)(DAT_80112dac + 0x9d4) + '\x01';
    *(undefined *)(DAT_80112dac + 0x9d5) = 0;
    overlay_2_o2_entry_reset_800deca8(0,5);
    overlay_2_o2_entry_reset_800deca8(0,7);
    overlay_2_o2_fade_set_800dee08(1,2,0x78,0x78);
    overlay_2_o2_flag_800def94(1,0);
    overlay_2_o2_flag_800def94(2,0);
    *(undefined4 *)(DAT_80112dc4 + 0x1a4) = 400;
  }
LAB_8010628c:
  *(int *)(DAT_80112dc4 + 0x50) = *(int *)(DAT_80112dc4 + 0x50) + 1;
  return;
}



/* 801062b8 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_aircraft_playback_setup_801062b8(void)

{
  int iVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar3 = DAT_80112dc4;
  iVar5 = DAT_80112dac;
  DAT_80112e2e = 0;
  DAT_80112e2c = 0;
  *(undefined4 *)(DAT_80112dac + 0x9d0) = 0;
  *(undefined4 *)(iVar3 + 0x50) = 0;
  *(char *)(iVar5 + 0x9d5) = *(char *)(iVar5 + 0x9d5) + '\x01';
  *(undefined *)(DAT_80112dac + 0x9d8) = 0;
  overlay_2_o2_voice_control_800f7524(1,(int)*(short *)(_DAT_800bce60 + 0x38c));
  iVar5 = 0;
  do {
    iVar3 = 0;
    iVar4 = *(int *)(DAT_80112dc4 + ((iVar5 << 0x10) >> 0xe) + 0x38);
    do {
      sVar2 = (short)iVar3;
      iVar3 = iVar3 + 1;
      iVar1 = sVar2 * 0x28 + iVar4;
      *(undefined *)(iVar1 + 0xb8f) = 9;
                    /* Possible PsyQ macro: setPolyFT4() */
      *(undefined *)(iVar1 + 0xb93) = 0x2c;
      *(undefined2 *)(iVar1 + 0xba2) = 0xf;
      *(undefined *)(iVar1 + 0xb90) = 0x80;
      *(undefined *)(iVar1 + 0xb91) = 0x80;
      *(undefined *)(iVar1 + 0xb92) = 0x80;
    } while (iVar3 * 0x10000 >> 0x10 < 0x20);
    iVar5 = iVar5 + 1;
  } while (iVar5 * 0x10000 >> 0x10 < 2);
  iVar4 = 0;
  iVar3 = 0x924;
  iVar5 = 0x8d4;
  do {
    iVar4 = iVar4 + 1;
    iVar6 = DAT_80112dac + iVar5;
    iVar1 = DAT_80112dac + iVar3;
    func_0x800ac7f8(iVar1,0,0,0,0);
    func_0x800ac7f8(iVar1 + 0xc,0,0,0x4c,0);
    func_0x800ac7f8(iVar1 + 0x18,0,0,0xb,0);
    *(undefined *)(iVar6 + 3) = 4;
                    /* Probable PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
    *(undefined *)(iVar6 + 7) = 0x66;
    *(undefined *)(iVar6 + 4) = 0x80;
    *(undefined *)(iVar6 + 5) = 0x80;
    *(undefined *)(iVar6 + 6) = 0x80;
    *(undefined2 *)(iVar6 + 0x10) = 0x3c;
    *(undefined2 *)(iVar6 + 0x12) = 0x45;
    iVar3 = iVar3 + 0x24;
    iVar5 = iVar5 + 0x28;
    *(undefined *)(iVar6 + 0x17) = 4;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
    *(undefined *)(iVar6 + 0x1b) = 0x66;
    *(undefined *)(iVar6 + 0x18) = 0x80;
    *(undefined *)(iVar6 + 0x19) = 0x80;
    *(undefined *)(iVar6 + 0x1a) = 0x80;
    *(undefined2 *)(iVar6 + 0x24) = 0x3c;
    *(undefined2 *)(iVar6 + 0x26) = 0x45;
  } while (iVar4 < 2);
  iVar3 = 0;
  iVar5 = 0x96c;
  do {
    iVar3 = iVar3 + 1;
    iVar4 = DAT_80112dac + iVar5;
    *(undefined *)(iVar4 + 3) = 4;
                    /* Probable PsyQ macro: setSprt() */
    *(undefined *)(iVar4 + 7) = 100;
    *(undefined *)(iVar4 + 4) = 0x80;
    *(undefined *)(iVar4 + 5) = 0x80;
    *(undefined *)(iVar4 + 6) = 0x80;
    *(undefined2 *)(iVar4 + 0x10) = 0x38;
    *(undefined2 *)(iVar4 + 0x12) = 0xc;
    *(undefined *)(iVar4 + 0x17) = 4;
                    /* Possible PsyQ macro: setSprt() */
    *(undefined *)(iVar4 + 0x1b) = 100;
    *(undefined *)(iVar4 + 0x18) = 0x80;
    *(undefined *)(iVar4 + 0x19) = 0x80;
    *(undefined *)(iVar4 + 0x1a) = 0x80;
    *(undefined2 *)(iVar4 + 0x24) = 0x38;
    *(undefined2 *)(iVar4 + 0x26) = 0xc;
    iVar5 = iVar5 + 0x28;
  } while (iVar3 < 2);
  overlay_2_o2_aircraft_camera_80102184();
  overlay_2_o2_aircraft_markers_draw_80103834();
  overlay_2_o2_aircraft_captions_draw_80103854();
  return;
}



/* 8010655c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_aircraft_intro_8010655c(void)

{
  int iVar1;
  
  overlay_2_o2_voice_control_800f7524(1,(int)*(short *)(_DAT_800bce60 + 0x38c));
  overlay_2_o2_aircraft_camera_80102184();
  overlay_2_o2_aircraft_markers_draw_80103834();
  overlay_2_o2_aircraft_captions_draw_80103854();
  iVar1 = DAT_80112dac;
  *(undefined4 *)(DAT_80112dc4 + 0x14c) = 0xb4;
  *(char *)(iVar1 + 0x9d5) = *(char *)(iVar1 + 0x9d5) + '\x01';
  return;
}



/* 80106564 */
/* unresolved. Purpose unresolved */


void overlay_2_entry_80106564(void)

{
  int iVar1;
  int in_v0;
  
  overlay_2_o2_voice_control_800f7524(1,(int)*(short *)(in_v0 + 0x38c));
  overlay_2_o2_aircraft_camera_80102184();
  overlay_2_o2_aircraft_markers_draw_80103834();
  overlay_2_o2_aircraft_captions_draw_80103854();
  iVar1 = DAT_80112dac;
  *(undefined4 *)(DAT_80112dc4 + 0x14c) = 0xb4;
  *(char *)(iVar1 + 0x9d5) = *(char *)(iVar1 + 0x9d5) + '\x01';
  return;
}



/* 801065c8 */
/* upstream candidate. visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint overlay_2_o2_aircraft_playback_tick_801065c8(void)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  
  overlay_2_o2_aircraft_camera_80102184();
  overlay_2_o2_aircraft_script_tick_80105e20();
  overlay_2_o2_aircraft_markers_draw_80103834();
  overlay_2_o2_aircraft_captions_draw_80103854();
  iVar1 = func_0x8002b59c();
  if ((iVar1 == 0) && (-1 < *(int *)(DAT_80112dc4 + 0x14c))) {
    *(int *)(DAT_80112dc4 + 0x14c) = *(int *)(DAT_80112dc4 + 0x14c) + -1;
    return 0;
  }
  uVar2 = func_0x8002d3f4(*(undefined4 *)(DAT_80112dc4 + 8),*(undefined4 *)(DAT_80112dc4 + 0x274));
  *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar2;
  uVar2 = overlay_2_o2_selected_id_800f787c();
  iVar1 = func_0x8002cae4(uVar2);
  if (iVar1 != -1) {
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) {
      return 0;
    }
    uVar3 = *(uint *)(_DAT_800bce60 + 0x128) & 0x2f;
    if (uVar3 != 0) {
      return uVar3;
    }
  }
  *(char *)(DAT_80112dac + 0x9d4) = *(char *)(DAT_80112dac + 0x9d4) + '\x01';
  *(undefined *)(DAT_80112dac + 0x9d5) = 0;
  *(undefined *)(DAT_80112dac + 0x9d6) = 1;
  overlay_2_o2_entry_leave_800decd4(0,5);
  overlay_2_o2_entry_leave_800decd4(0,7);
  overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
  func_0x8002db4c(0x5b);
  uVar3 = *(uint *)(_DAT_800bce60 + 300) & 0x10;
  if ((uVar3 != 0) && (uVar3 = *(uint *)(_DAT_800bce60 + 0x128) & 0x2f, uVar3 == 0)) {
    uVar3 = func_0x8002db4c(0x3c);
  }
  return uVar3;
}



/* 8010673c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_aircraft_outro_8010673c(void)

{
  *(char *)(DAT_80112dac + 0x9d5) = *(char *)(DAT_80112dac + 0x9d5) + '\x01';
  overlay_2_o2_aircraft_camera_80102184();
  overlay_2_o2_aircraft_markers_draw_80103834();
  overlay_2_o2_aircraft_captions_draw_80103854();
  return;
}



/* 80106744 */
/* unresolved. Purpose unresolved */


void overlay_2_entry_80106744(void)

{
  int in_v1;
  
  *(char *)(in_v1 + 0x9d5) = *(char *)(in_v1 + 0x9d5) + '\x01';
  overlay_2_o2_aircraft_camera_80102184();
  overlay_2_o2_aircraft_markers_draw_80103834();
  overlay_2_o2_aircraft_captions_draw_80103854();
  return;
}



/* 80106780 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_aircraft_idle_draw_80106780(void)

{
  overlay_2_o2_aircraft_camera_80102184();
  overlay_2_o2_aircraft_markers_draw_80103834();
  overlay_2_o2_aircraft_captions_draw_80103854();
  return;
}



/* 801067b0 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_aircraft_script_begin_801067b0(void)

{
  short sVar1;
  undefined4 uVar2;
  short *psVar3;
  int iVar4;
  
  if (*(short *)(&DAT_801127ac + *(short *)(_DAT_800bce60 + 0x38c) * 0xc) == -1) {
    uVar2 = 0;
    *(short *)(DAT_80112dc4 + 0x84) = *(short *)(DAT_80112dc4 + 0x84) + 1;
  }
  else {
    overlay_2_o2_aircraft_panel_alloc_801020c0();
    overlay_2_o2_aircraft_panel_records_80105f04();
    overlay_2_o2_aircraft_panel_slots_80105f78();
    overlay_2_o2_aircraft_panel_reset_801020f4();
    overlay_2_o2_voice_script_800f7514(&DAT_801127ac);
    if (*(short *)(&DAT_80112aae + *(short *)(_DAT_800bce60 + 0x38c) * 4) == 1) {
      func_0x8002cc44(2,0,0);
      func_0x8002d6e0(*(undefined4 *)(*(int *)(DAT_80112dc4 + 0x20) + 0x18));
    }
    if (*(short *)(&DAT_80112aae + *(short *)(_DAT_800bce60 + 0x38c) * 4) == 0) {
      func_0x8002cc44(2,0,0);
    }
    overlay_2_o2_upload_packed_tims_800ecec8(*(undefined4 *)(*(int *)(DAT_80112dc4 + 0x20) + 0xc));
    psVar3 = *(short **)(DAT_80112dc4 + 0x1c0);
    *(short **)(DAT_80112dac + 0x9c8) = psVar3;
    sVar1 = *psVar3;
    while (sVar1 == -1) {
      (*(code *)(&PTR_FUN_80112b9c)[*(byte *)(*(short **)(DAT_80112dac + 0x9c8) + 1)])
                ((int)**(short **)(DAT_80112dac + 0x9c8));
      iVar4 = *(int *)(DAT_80112dac + 0x9c8);
      *(int *)(DAT_80112dac + 0x9c8) = iVar4 + 0x10;
      sVar1 = *(short *)(iVar4 + 0x10);
    }
    *(undefined *)(DAT_80112dac + 0x9ce) = 0;
    overlay_2_o2_aircraft_materials_80102564();
    iVar4 = DAT_80112dac;
    *(short *)(DAT_80112dc4 + 0x86) = *(short *)(DAT_80112dc4 + 0x86) + 1;
    *(undefined *)(iVar4 + 0x9d4) = 0;
    *(undefined *)(DAT_80112dac + 0x9d5) = 0;
    *(undefined *)(DAT_80112dac + 0x9d6) = 0;
    overlay_2_o2_fade_set_800dee08(2,0,0,0);
    overlay_2_o2_fade_set_800dee08(3,0,0,0);
    overlay_2_o2_fade_set_800dee08(4,0,0,0);
    overlay_2_o2_text_font_800f35b8(7);
    overlay_2_o2_text_semi_800f33f8(0xffffffff);
    overlay_2_o2_text_fold_800f34c8(1,1,1);
    overlay_2_o2_text_frame_mode_800f34b0(1);
    uVar2 = overlay_2_o2_hangar_sounds_restart_800f3218(0x100);
  }
  return uVar2;
}



/* 80106a34 */
/* upstream candidate. switch dispatch / loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_aircraft_preview_driver_80106a34(void)

{
  undefined *puVar1;
  short sVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  short sVar6;
  int iVar7;
  short sVar8;
  short *psVar9;
  undefined2 *puVar10;
  undefined2 *puVar11;
  uint uVar12;
  uint *puVar13;
  uint *puVar14;
  uint *puVar15;
  undefined auStack_30 [4];
  undefined auStack_2c [4];
  undefined auStack_28 [4];
  undefined4 uStack_24;
  
  (**(code **)((&PTR_PTR_FUN_80112be0)[*(byte *)(DAT_80112dac + 0x9d4)] +
              (uint)*(byte *)(DAT_80112dac + 0x9d5) * 4))();
  if (*(char *)(DAT_80112dac + 0x9d6) == '\0') {
    uVar3 = overlay_2_o2_aircraft_terrain_801048f0(*(undefined4 *)(DAT_80112dc4 + 0x274),*(undefined4 *)(DAT_80112dc4 + 0x14))
    ;
    *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar3;
  }
  uVar3 = overlay_2_o2_aircraft_timer_draw_80105c20(*(undefined4 *)(DAT_80112dc4 + 0x274),*(undefined4 *)(DAT_80112dc4 + 0x14));
  iVar5 = DAT_80112dc4;
  *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar3;
  puVar1 = auStack_30 + 3;
  uVar12 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar12) =
       *(uint *)(puVar1 + -uVar12) & -1 << (uVar12 + 1) * 8 | DAT_800cd784 >> (3 - uVar12) * 8;
  auStack_30 = (undefined  [4])DAT_800cd784;
  puVar1 = auStack_2c + 3;
  uVar12 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar12) =
       *(uint *)(puVar1 + -uVar12) & -1 << (uVar12 + 1) * 8 | DAT_800cd788 >> (3 - uVar12) * 8;
  auStack_2c = (undefined  [4])DAT_800cd788;
  puVar14 = *(uint **)(iVar5 + 0x274);
  puVar15 = *(uint **)(iVar5 + 0x14);
  *(uint **)(iVar5 + 0x274) = puVar14 + 3;
  func_0x800a8f20(puVar14,auStack_30);
                    /* Probable PsyQ macro: addPrim(). */
  *puVar14 = *puVar14 & 0xff000000 | *puVar15 & 0xffffff;
  iVar5 = DAT_80112dac;
  *puVar15 = *puVar15 & 0xff000000 | (uint)puVar14 & 0xffffff;
  if ((*(char *)(iVar5 + 0x9d4) != '\0') && (*(char *)(iVar5 + 0x9d5) != '\0')) {
    iVar7 = *(int *)(iVar5 + 0x20);
    puVar14 = *(uint **)(DAT_80112dc4 + 0x14);
    if (iVar7 < 0) {
      iVar7 = iVar7 + 0x7f;
    }
    iVar4 = -*(int *)(iVar5 + 0x28);
    iVar7 = (iVar7 >> 7) + 0x80;
    if (0 < *(int *)(iVar5 + 0x28)) {
      iVar4 = iVar4 + 0x7f;
    }
    sVar2 = (short)(iVar4 >> 7) + 0x80;
    uVar12 = 0;
    puVar10 = (undefined2 *)(*(int *)(DAT_80112dc4 + 0x274) + 0xe);
    puVar15 = (uint *)(*(int *)(DAT_80112dc4 + 0x274) + 0x10);
    do {
      puVar11 = puVar10;
      puVar13 = puVar15;
      if ((*(int *)(DAT_80112dac + 0x9d0) >> (uVar12 & 0x1f) & 1U) != 0) {
        psVar9 = *(short **)(DAT_80112dac + uVar12 * 4 + 0x9dc);
        if ((*psVar9 != 9) && (*psVar9 < 0xb)) {
          iVar5 = (int)psVar9[6];
          if (iVar5 < 0) {
            iVar5 = iVar5 + 0x7f;
          }
          iVar4 = -(int)psVar9[8];
          if (0 < psVar9[8]) {
            iVar4 = iVar4 + 0x7f;
          }
          puVar11 = puVar10 + 8;
          *(undefined *)((int)puVar10 + 5) = 3;
                    /* Possible PsyQ macro: setTile() */
          *(undefined *)((int)puVar10 + 9) = 0x60;
          puVar10[5] = (short)(((iVar5 >> 7) - ((iVar7 * 0x10000 >> 0x10) + -0x80)) / 2) + 0x113;
          puVar10[6] = ((short)(iVar4 >> 7) - sVar2) + 0x124;
          puVar10[7] = 3;
          *puVar11 = 6;
          puVar13 = puVar15 + 4;
          switch(*psVar9) {
          case 0:
          case 1:
          case 10:
            *(undefined *)(puVar15 + 1) = 0x38;
                    /* Possible PsyQ macro: setTile() */
            *(undefined *)((int)puVar15 + 5) = 0x60;
            *(undefined *)((int)puVar15 + 6) = 200;
            break;
          case 2:
          case 3:
            *(undefined *)(puVar15 + 1) = 0xff;
            *(undefined *)((int)puVar15 + 5) = 0xff;
            *(undefined *)((int)puVar15 + 6) = 0xff;
            break;
          case 4:
          case 5:
            *(undefined *)(puVar15 + 1) = 0xe8;
            *(undefined *)((int)puVar15 + 5) = 0xd0;
            *(undefined *)((int)puVar15 + 6) = 0x68;
            break;
          case 6:
          case 7:
            *(undefined *)(puVar15 + 1) = 0xf0;
                    /* Possible PsyQ macro: setLineG2() */
            *(undefined *)((int)puVar15 + 5) = 0x50;
            *(undefined *)((int)puVar15 + 6) = 0x68;
            break;
          case 8:
            *(undefined *)(puVar15 + 1) = 0x90;
            *(undefined *)((int)puVar15 + 5) = 0xd0;
            *(undefined *)((int)puVar15 + 6) = 0xd0;
          }
          if (*(char *)(DAT_80112dac + 0x9d6) == '\0') {
                    /* Probable PsyQ macro: addPrim(). */
            *puVar15 = *puVar15 & 0xff000000 | *puVar14 & 0xffffff;
            *puVar14 = *puVar14 & 0xff000000 | (uint)puVar15 & 0xffffff;
          }
        }
      }
      uVar12 = uVar12 + 1;
      puVar10 = puVar11;
      puVar15 = puVar13;
    } while ((int)uVar12 < 0x20);
    *(uint **)(DAT_80112dc4 + 0x274) = puVar13;
    *(undefined *)((int)puVar13 + 3) = 9;
                    /* Probable PsyQ macro: setPolyFT4() */
    *(undefined *)((int)puVar13 + 7) = 0x2c;
    iVar7 = iVar7 * 0x10000;
    sVar6 = (short)((iVar7 >> 0x10) - (iVar7 >> 0x1f) >> 1);
    sVar8 = 0x113 - sVar6;
    sVar6 = 0x193 - sVar6;
    *(short *)((int)puVar13 + 10) = 0xa4 - sVar2;
    *(short *)((int)puVar13 + 0x12) = 0xa4 - sVar2;
    *(short *)((int)puVar13 + 0x1a) = 0x1a4 - sVar2;
    *(short *)((int)puVar13 + 0x22) = 0x1a4 - sVar2;
    *(undefined2 *)((int)puVar13 + 0x16) = 5;
    *(undefined *)(puVar13 + 1) = 0x80;
    *(undefined *)((int)puVar13 + 5) = 0x80;
    *(undefined *)((int)puVar13 + 6) = 0x80;
    *(undefined *)(puVar13 + 3) = 0;
    *(undefined *)((int)puVar13 + 0xd) = 0;
    *(undefined *)(puVar13 + 5) = 0x80;
    *(undefined *)((int)puVar13 + 0x15) = 0;
    *(undefined *)(puVar13 + 7) = 0;
    *(undefined *)((int)puVar13 + 0x1d) = 0x80;
    *(undefined *)(puVar13 + 9) = 0x80;
    *(undefined *)((int)puVar13 + 0x25) = 0x80;
    iVar5 = DAT_80112dac;
    *(short *)(puVar13 + 2) = sVar8;
    *(short *)(puVar13 + 4) = sVar6;
    *(short *)(puVar13 + 6) = sVar8;
    *(short *)(puVar13 + 8) = sVar6;
    *(undefined2 *)((int)puVar13 + 0xe) = 0x5714;
    if (*(char *)(iVar5 + 0x9d6) == '\0') {
                    /* Probable PsyQ macro: addPrim(). */
      *puVar13 = *puVar13 & 0xff000000 | *puVar14 & 0xffffff;
      *puVar14 = *puVar14 & 0xff000000 | (uint)puVar13 & 0xffffff;
    }
    *(uint **)(DAT_80112dc4 + 0x274) = puVar13 + 10;
  }
  puVar1 = auStack_28 + 3;
  uVar12 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar12) =
       *(uint *)(puVar1 + -uVar12) & -1 << (uVar12 + 1) * 8 | DAT_800cd78c >> (3 - uVar12) * 8;
  auStack_28 = (undefined  [4])DAT_800cd78c;
  uVar12 = (int)&uStack_24 + 3U & 3;
  puVar14 = (uint *)(((int)&uStack_24 + 3U) - uVar12);
  *puVar14 = *puVar14 & -1 << (uVar12 + 1) * 8 | DAT_800cd790 >> (3 - uVar12) * 8;
  uStack_24 = DAT_800cd790;
  puVar14 = *(uint **)(DAT_80112dc4 + 0x274);
  puVar15 = *(uint **)(DAT_80112dc4 + 0x14);
  *(uint **)(DAT_80112dc4 + 0x274) = puVar14 + 3;
  func_0x800a8f20(puVar14,auStack_28);
                    /* Probable PsyQ macro: addPrim(). */
  *puVar14 = *puVar14 & 0xff000000 | *puVar15 & 0xffffff;
  iVar5 = _DAT_800bce60;
  *puVar15 = *puVar15 & 0xff000000 | (uint)puVar14 & 0xffffff;
  if (((*(uint *)(iVar5 + 300) & 0x20) == 0) || ((*(uint *)(iVar5 + 0x128) & 0x5f) != 0))
  goto LAB_801070d4;
  func_0x8002cc44(0xff,0,0);
  if (*(short *)(*(int *)(DAT_80112dc4 + 0x16c) + 0x46) == 2) {
    *(undefined2 *)(*(int *)(DAT_80112dc4 + 0x16c) + 0x46) = 3;
    overlay_2_o2_fade_set_800dee08(1,0,0,0);
  }
  else {
    overlay_2_o2_hangar_effect2_begin_8010097c();
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    iVar5 = DAT_80112dc4;
    if (*(char *)(DAT_80112dac + 0x9d4) == '\0') {
      sVar2 = *(short *)(*(int *)(DAT_80112dc4 + 0x16c) + 0x46);
      if (sVar2 == 0) {
        *(undefined4 *)(DAT_80112dc4 + 0x1a4) = 0;
      }
      else if (sVar2 == 1) {
        iVar7 = (*(int *)(DAT_80112dc4 + 0x1a4) + -0x102) * 0x1d;
        if (iVar7 < 0) {
          iVar7 = iVar7 + 0x3f;
        }
        *(int *)(DAT_80112dc4 + 0x1a4) = iVar7 >> 6;
        if (iVar7 >> 6 < 0) {
          *(undefined4 *)(iVar5 + 0x1a4) = 0;
        }
        if (0x1d < *(int *)(DAT_80112dc4 + 0x1a4)) goto code_r0x80107078;
      }
      else {
        *(undefined4 *)(DAT_80112dc4 + 0x1a4) = 0x1d;
      }
    }
    else {
code_r0x80107078:
      *(undefined4 *)(DAT_80112dc4 + 0x1a4) = 0x1d;
    }
    overlay_2_o2_entry_leave_800decd4(0,5);
    overlay_2_o2_entry_leave_800decd4(0,7);
    func_0x8002db4c(0x5b);
    func_0x8002db4c(0x3b);
  }
  *(undefined *)(DAT_80112dac + 0x9d6) = 2;
LAB_801070d4:
  if (*(short *)(*(int *)(DAT_80112dc4 + 0x16c) + 0x46) == 3) {
    if (*(char *)(DAT_80112dac + 0x9d6) == '\x01') {
      overlay_2_o2_voice_control_800f7524(3,(int)*(short *)(_DAT_800bce60 + 0x38c));
      iVar5 = DAT_80112dc4;
      *(undefined2 *)(DAT_80112dc4 + 0x84) = 2;
      *(undefined2 *)(iVar5 + 0x86) = 0;
    }
    if (*(char *)(DAT_80112dac + 0x9d6) == '\x02') {
      *(undefined *)(DAT_80112dc4 + 0x7c) = 0;
      *(undefined *)(DAT_80112dc4 + 0x7d) = 0;
      *(undefined *)(DAT_80112dc4 + 0x7e) = 0;
      overlay_2_o2_entry_enter_800debb8(0,1);
      overlay_2_o2_voice_control_800f7524(3,(int)*(short *)(_DAT_800bce60 + 0x38c));
    }
    overlay_2_o2_aircraft_panel_release_80105fd8();
  }
  return;
}



/* 801071b8 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_hangar_stage_exit_801071b8(void)

{
  *(char *)(DAT_80112ddc + 1) = *(char *)(DAT_80112ddc + 1) + '\x01';
  overlay_2_o2_fade_set_800dee08(0xf,1,0,0x14);
  overlay_2_o2_hangar_effect1_set_800ff19c(3);
  return;
}



/* 80107200 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_front_fade_wait_80107200(void)

{
  if (*(int *)(DAT_80112da8 + 0x14) == 0) {
    *(char *)(DAT_80112ddc + 1) = *(char *)(DAT_80112ddc + 1) + '\x01';
    if (0x8e < *(byte *)(_DAT_800bce48 + 0x10)) {
      DAT_80112bf4 = 0x20;
      return;
    }
    DAT_80112bf4 = 1;
  }
  return;
}



/* 80107270 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_front_fade_tick_80107270(void)

{
  int iVar1;
  
  DAT_80112bf4 = DAT_80112bf4 + -1;
  if (DAT_80112bf4 == 0) {
    *(char *)(DAT_80112ddc + 1) = *(char *)(DAT_80112ddc + 1) + '\x01';
  }
  iVar1 = DAT_80112bf4 * 0x8f;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x1f;
  }
  *(char *)(_DAT_800bce48 + 4) = (char)(iVar1 >> 5);
  iVar1 = DAT_80112bf4 * 0x87;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x1f;
  }
  *(char *)((int)_DAT_800bce48 + 0x11) = (char)(iVar1 >> 5);
  iVar1 = DAT_80112bf4 * 0x53;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x1f;
  }
  *(char *)((int)_DAT_800bce48 + 0x12) = (char)(iVar1 >> 5);
  *_DAT_800bce48 = *_DAT_800bce48 | 8;
  return;
}



/* 80107358 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_aircraft_panel_end_80107358(void)

{
  *(undefined *)(DAT_80112dc4 + 0x7f) = 1;
  overlay_2_o2_fade_set_800dee08(2,0,0,0);
  *(uint *)(_DAT_800bce60 + 0x96c) = *(uint *)(_DAT_800bce60 + 0x96c) | 2;
  return;
}



/* 801073b0 */
/* upstream candidate. loop / visible returns param_1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * overlay_2_o2_model_scene_list_801073b0(undefined *param_1)

{
  short sVar1;
  undefined2 uVar2;
  uint *puVar3;
  undefined *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar4 = param_1 + 5;
  iVar7 = *(int *)(*(int *)(_DAT_800bce54 + 0x28) + 0xc4);
  iVar6 = *(int *)(*(int *)(_DAT_800bce54 + 0x28) + 200);
  do {
    puVar3 = *(uint **)(iVar5 * 4 + _DAT_800bce5c);
    if (((*puVar3 & 0x14000) == 0x14000) && (iVar7 != iVar5)) {
      if ((*(byte *)((int)puVar3 + 5) & 1) == 0) {
        puVar4[-1] = 1;
      }
      else if ((iVar6 == iVar5) && ((*(uint *)(*(int *)(_DAT_800bce54 + 0x28) + 0x50) & 6) != 0)) {
        puVar4[-1] = 2;
      }
      else {
        puVar4[-1] = 4;
      }
      *param_1 = *(undefined *)(puVar3 + 1);
      puVar4[-4] = *(undefined *)((int)puVar3 + 5);
      uVar2 = *(undefined2 *)((int)puVar3 + 6);
      *(uint **)(puVar4 + 3) = puVar3 + 2;
      *(undefined2 *)(puVar4 + -3) = uVar2;
      *(uint *)(puVar4 + 7) = *puVar3;
      sVar1 = *(short *)(puVar3 + 0x12);
      if (sVar1 == 0x2b) {
        *(undefined2 *)(puVar4 + 1) = 3;
      }
      else if (sVar1 == 0x23) {
        *(undefined2 *)(puVar4 + 1) = 4;
      }
      else if (sVar1 == 0x24) {
        *(undefined2 *)(puVar4 + 1) = 5;
      }
      else {
        *(undefined2 *)(puVar4 + 1) = 0;
      }
      if (iVar6 == iVar5) {
        *puVar4 = 1;
      }
      else {
        *puVar4 = 0;
      }
      puVar4 = puVar4 + 0x10;
      param_1 = param_1 + 0x10;
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 0x20);
  *param_1 = 0xff;
  return param_1;
}



/* 80107518 */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_ldVXY0, gte_ldVZ0, gte_ldclmv, gte_rtir, gte_rtps, gte_stMAC3, gte_stSXY2, gte_stclmv, gte_stlvnl, trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_model_classify_80107518(undefined4 param_1,byte *param_2,byte *param_3,uint *param_4,uint *param_5)

{
  short sVar1;
  uint uVar2;
  MATRIX *r0;
  int iVar3;
  uint *puVar4;
  uint uVar5;
  MATRIX *r0_00;
  int *piVar6;
  int iVar7;
  long lVar8;
  uint *puVar9;
  MATRIX *r0_01;
  int iVar10;
  uint *puVar11;
  int iVar12;
  int iVar13;
  int *piVar14;
  undefined4 uVar15;
  ushort *puVar16;
  int iVar17;
  uint uVar18;
  int iVar19;
  uint uVar20;
  MATRIX *r0_02;
  MATRIX *r0_03;
  byte *pbVar21;
  int iVar22;
  undefined *puVar23;
  MATRIX *r0_04;
  undefined auStack_90 [56];
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  
  puVar23 = auStack_90;
  iVar13 = *(int *)(_DAT_800bce54 + 0x28);
  iVar22 = *(short *)(iVar13 + 0x24) * 0xc;
  local_4c = (int)*(short *)(iVar13 + 0x24);
  local_58 = iVar13 + 4;
  local_54 = _DAT_800bce54 + 0x4c;
  local_50 = _DAT_800bce54 + 0x6c;
  local_48 = (int)((uint)*(ushort *)(iVar13 + 0x20) << 0x10) >> 0x11;
  local_44 = (int)((uint)*(ushort *)(iVar13 + 0x22) << 0x10) >> 0x11;
  if (*param_2 != 0xff) {
    pbVar21 = param_2 + 5;
    r0_03 = (MATRIX *)(param_5 + 0x1f);
    r0_02 = (MATRIX *)(param_4 + 0x1f);
    r0_04 = (MATRIX *)(param_3 + 0x18);
    puVar23 = auStack_90;
    do {
      piVar6 = *(int **)(pbVar21 + 3);
      piVar14 = *(int **)(puVar23 + 0x38);
      iVar19 = *piVar6 - *piVar14 >> 10;
      iVar17 = piVar6[1] - piVar14[1] >> 10;
      iVar10 = iVar19;
      if (iVar19 < 0) {
        iVar10 = -iVar19;
      }
      iVar3 = piVar6[2] - piVar14[2] >> 10;
      iVar12 = iVar17;
      if (iVar17 < 0) {
        iVar12 = -iVar17;
      }
      iVar7 = iVar3;
      if (iVar3 < 0) {
        iVar7 = -iVar3;
      }
      iVar7 = iVar10 + iVar12 + iVar7;
      if ((iVar7 < 0x2c001) && ((pbVar21[-1] & 0xf) != 0)) {
        iVar10 = (uint)*param_2 * 4;
        if (iVar22 << 2 < iVar7) {
          iVar10 = iVar10 + 2;
        }
        else if (iVar22 << 1 < iVar7) {
          iVar10 = iVar10 + 1;
        }
        iVar12 = *(int *)(iVar10 * 4 + *(int *)(*(int *)(puVar23 + 0x90) + 0xc));
        uVar18 = 0;
        if (iVar22 < iVar7) {
          lVar8 = *(long *)(iVar12 + 4);
        }
        else {
          uVar18 = 1;
          if (iVar22 >> 1 < iVar7) {
            lVar8 = *(long *)(iVar12 + 8);
          }
          else {
            uVar18 = 2;
            lVar8 = *(long *)(iVar12 + 0xc);
          }
        }
        uVar2 = 2 - uVar18;
        uVar20 = iVar19 >> (uVar2 & 0x1f);
        iVar17 = iVar17 >> (uVar2 & 0x1f);
        iVar3 = iVar3 >> (uVar2 & 0x1f);
        uVar15 = _DAT_800bd090;
        gte_SetRotMatrix(*(MATRIX **)(puVar23 + 0x3c));
        gte_ldVXY0(uVar20 & 0xffff | iVar17 << 0x10);
        gte_ldVZ0(iVar3);
        gte_rtps();
        if ((pbVar21[-1] & 9) == 0) {
          if ((pbVar21[-1] & 2) == 0) {
            r0_03->t[2] = 0;
            puVar11 = *(uint **)(*(int *)(*(int *)(puVar23 + 0x90) + 0xc) + 0xc);
            puVar4 = param_5;
            puVar9 = puVar11;
            do {
              uVar2 = *puVar9;
              if (uVar18 == 0) {
                puVar4[1] = *(uint *)(uVar2 + 4);
              }
              else if (uVar18 == 1) {
                puVar4[1] = *(uint *)(uVar2 + 8);
              }
              else {
                puVar4[1] = *(uint *)(uVar2 + 0xc);
              }
              puVar4[6] = uVar2;
              puVar4 = puVar4 + 1;
              puVar9 = puVar9 + 1;
            } while ((int)puVar4 < (int)(param_5 + 2));
            *(uint *)(r0_03[-3].m[0] + 2) = puVar11[2];
            *(uint *)(r0_03[-3].m[1] + 1) = puVar11[7];
            *(uint *)r0_03[-3].m[2] = puVar11[9];
            uVar2 = puVar11[2];
            uVar20 = puVar11[7];
            uVar5 = puVar11[9];
            if (uVar18 == 0) {
              uVar2 = *(uint *)(uVar2 + 4);
              lVar8 = *(long *)(uVar20 + 4);
              r0_03[-4].t[1] = *(long *)(uVar5 + 4);
            }
            else if (uVar18 == 1) {
              uVar2 = *(uint *)(uVar2 + 8);
              lVar8 = *(long *)(uVar20 + 8);
              r0_03[-4].t[1] = *(long *)(uVar5 + 8);
            }
            else {
              uVar2 = *(uint *)(uVar2 + 0xc);
              lVar8 = *(long *)(uVar20 + 0xc);
              r0_03[-4].t[1] = *(long *)(uVar5 + 0xc);
            }
            *(uint *)(r0_03[-4].m[2] + 2) = uVar2;
            r0_03[-4].t[0] = lVar8;
            *param_5 = uVar18;
            gte_stlvnl((VECTOR *)(param_5 + 0x1b));
          }
          else {
            r0_03->t[2] = 0;
            puVar11 = *(uint **)(*(int *)(*(int *)(puVar23 + 0x90) + 0xc) + 0xc);
            puVar4 = param_4;
            puVar9 = puVar11;
            do {
              uVar2 = *puVar9;
              if (uVar18 == 0) {
                puVar4[1] = *(uint *)(uVar2 + 4);
              }
              else if (uVar18 == 1) {
                puVar4[1] = *(uint *)(uVar2 + 8);
              }
              else {
                puVar4[1] = *(uint *)(uVar2 + 0xc);
              }
              puVar4[6] = uVar2;
              puVar4 = puVar4 + 1;
              puVar9 = puVar9 + 1;
            } while ((int)puVar4 < (int)(param_4 + 2));
            iVar10 = 0;
            *(uint *)(r0_02[-3].m[0] + 2) = puVar11[2];
            *(uint *)(r0_02[-3].m[1] + 1) = puVar11[7];
            *(uint *)r0_02[-3].m[2] = puVar11[9];
            puVar4 = param_4;
            do {
              uVar2 = puVar11[2];
              if (uVar18 == 0) {
                uVar2 = *(uint *)(uVar2 + 4);
                puVar4[0xb] = uVar2;
              }
              else if (uVar18 == 1) {
                uVar2 = *(uint *)(uVar2 + 8);
                puVar4[0xb] = uVar2;
              }
              else {
                uVar2 = *(uint *)(uVar2 + 0xc);
                puVar4[0xb] = uVar2;
              }
              if (iVar10 == 0) {
                *(uint *)(r0_02[-4].m[2] + 2) = uVar2;
              }
              if (iVar10 == 5) {
                r0_02[-4].t[0] = uVar2;
              }
              if (iVar10 == 7) {
                r0_02[-4].t[1] = uVar2;
              }
              puVar4 = puVar4 + 1;
              iVar10 = iVar10 + 1;
              puVar11 = puVar11 + 1;
            } while (iVar10 < 10);
            *param_4 = uVar18;
            gte_stlvnl((VECTOR *)(param_4 + 0x1b));
          }
        }
        else {
          *param_3 = pbVar21[-4];
          r0_04[-1].m[1][2] = *(short *)(pbVar21 + -3);
          iVar17 = *(int *)(*(int *)(puVar23 + 0x90) + 0xc);
          *(uint *)(r0_04[-1].m[2] + 2) = uVar18;
          r0_04[-1].t[1] = iVar12;
          r0_04[-1].t[0] = lVar8;
          r0_04->t[2] = 0;
          *(int *)r0_04[-1].m[2] = iVar17 + iVar10 * 4;
          gte_stlvnl((VECTOR *)(param_3 + 0x28));
        }
        iVar10 = gte_stMAC3();
        iVar10 = iVar10 >> (uVar18 & 0x1f);
        iVar17 = (int)*(short *)(iVar12 + 2) >> (2 - uVar18 & 0x1f);
        if (-iVar17 <= iVar10) {
          iVar19 = gte_stSXY2();
          if ((pbVar21[-1] & 2) == 0) {
            if ((pbVar21[-1] & 4) != 0) {
              r0_03[-2].t[1] = iVar10;
            }
          }
          else {
            r0_02[-2].t[1] = iVar10;
          }
          if (iVar10 < 1) {
            iVar10 = 1;
          }
          iVar12 = (iVar17 * *(int *)(puVar23 + 0x44)) / iVar10;
          if (iVar10 == 0) {
            trap(0x1c00);
          }
          if ((iVar10 == -1) && (iVar17 * *(int *)(puVar23 + 0x44) == -0x80000000)) {
            trap(0x1800);
          }
          iVar10 = (int)(short)iVar19;
          iVar3 = iVar19 >> 0x10;
          if (iVar17 << 4 < iVar12) {
            iVar12 = iVar17 << 2;
          }
          if (iVar10 < 0) {
            iVar10 = -iVar10;
          }
          if (iVar10 <= *(int *)(puVar23 + 0x48) + iVar12) {
            if (iVar3 < 0) {
              iVar3 = -iVar3;
            }
            if (iVar3 <= *(int *)(puVar23 + 0x4c) + iVar12) {
              iVar10 = *(int *)(pbVar21 + 3);
              *(int *)(puVar23 + 0x50) = iVar13;
              *(byte **)(puVar23 + 0x54) = param_3;
              *(undefined4 *)(puVar23 + 0x58) = uVar15;
              *(int *)(puVar23 + 0x5c) = iVar22;
              *(byte **)(puVar23 + 0x60) = param_2;
              func_0x80030778(iVar10 + 0x10,puVar23 + 0x10);
              iVar13 = *(int *)(puVar23 + 0x50);
              param_3 = *(byte **)(puVar23 + 0x54);
              puVar16 = *(ushort **)(puVar23 + 0x58);
              iVar22 = *(int *)(puVar23 + 0x5c);
              param_2 = *(byte **)(puVar23 + 0x60);
              if (*(int *)(pbVar21 + 7) != 0) {
                piVar6 = *(int **)(puVar23 + 0xa8);
                iVar10 = *piVar6;
                piVar6[iVar10 * 2 + 1] = *(int *)(pbVar21 + 7);
                *(short *)(piVar6 + iVar10 * 2 + 2) = (short)iVar19;
                *(short *)((int)piVar6 + iVar10 * 8 + 10) = (short)((uint)iVar19 >> 0x10);
                *piVar6 = iVar10 + 1;
              }
              if ((pbVar21[-1] & 9) == 0) {
                r0_01 = (MATRIX *)(puVar23 + 0x10);
                if ((pbVar21[-1] & 2) == 0) {
                  gte_ldclmv(r0_01);
                  gte_rtir();
                  gte_stclmv((MATRIX *)(param_5 + 0x16));
                  r0_00 = (MATRIX *)(puVar23 + 0x12);
                  gte_ldclmv(r0_00);
                  gte_rtir();
                  gte_stclmv((MATRIX *)((int)param_5 + 0x5a));
                  r0 = (MATRIX *)(puVar23 + 0x14);
                  gte_ldclmv(r0);
                  gte_rtir();
                  gte_stclmv((MATRIX *)(param_5 + 0x17));
                  gte_SetRotMatrix(*(MATRIX **)(puVar23 + 0x40));
                  gte_ldclmv(r0_01);
                  gte_rtir();
                  gte_stclmv((MATRIX *)(param_5 + 0x1e));
                  gte_ldclmv(r0_00);
                  gte_rtir();
                  gte_stclmv((MATRIX *)((int)param_5 + 0x7a));
                  gte_ldclmv(r0);
                  gte_rtir();
                  gte_stclmv(r0_03);
                  r0_03 = r0_03 + 5;
                  param_5 = param_5 + 0x28;
                }
                else {
                  if (*pbVar21 == 0) {
                    gte_ldclmv((MATRIX *)(puVar23 + 0x10));
                    gte_rtir();
                    gte_stclmv((MATRIX *)(param_4 + 0x16));
                    gte_ldclmv((MATRIX *)(puVar23 + 0x12));
                    gte_rtir();
                    gte_stclmv((MATRIX *)((int)param_4 + 0x5a));
                    gte_ldclmv((MATRIX *)(puVar23 + 0x14));
                    gte_rtir();
                    gte_stclmv((MATRIX *)(param_4 + 0x17));
                  }
                  else {
                    iVar10 = (int)*(short *)(iVar13 + 0xb4);
                    iVar17 = (int)*(short *)(iVar13 + 0xb6);
                    if (iVar10 < 0) {
                      iVar10 = -iVar10;
                    }
                    if (iVar17 < 0) {
                      iVar17 = -iVar17;
                    }
                    iVar10 = (iVar10 + iVar17) * 4;
                    if (0x1000 < iVar10) {
                      iVar10 = 0x1000;
                    }
                    iVar10 = 0x1000 - iVar10;
                    iVar17 = ((int)((uint)puVar16[1] << 0x10) >> 0x14) * iVar10;
                    if (iVar17 < 0) {
                      iVar17 = iVar17 + 0xfff;
                    }
                    iVar19 = ((int)((uint)puVar16[2] << 0x10) >> 0x15) * iVar10;
                    if (iVar19 < 0) {
                      iVar19 = iVar19 + 0xfff;
                    }
                    iVar10 = ((int)((uint)*puVar16 << 0x10) >> 0x13) * iVar10;
                    if (iVar10 < 0) {
                      iVar10 = iVar10 + 0xfff;
                    }
                    *(short *)(puVar23 + 0x30) = *(short *)(iVar13 + 0xb4) - (short)(iVar17 >> 0xc);
                    *(short *)(puVar23 + 0x32) = *(short *)(iVar13 + 0xb6) - (short)(iVar19 >> 0xc);
                    sVar1 = *(short *)(iVar13 + 0xb8);
                    *(int *)(puVar23 + 0x50) = iVar13;
                    *(byte **)(puVar23 + 0x54) = param_3;
                    *(int *)(puVar23 + 0x5c) = iVar22;
                    *(byte **)(puVar23 + 0x60) = param_2;
                    *(short *)(puVar23 + 0x34) = sVar1 - (short)(iVar10 >> 0xc);
                    func_0x800308f0(puVar23 + 0x30,param_4 + 0x16);
                    iVar13 = *(int *)(puVar23 + 0x50);
                    uVar18 = 6 - uVar18;
                    *(int *)(r0_02[-1].m[2] + 2) =
                         -(int)*(short *)(iVar13 + 0x2c) >> (uVar18 & 0x1f);
                    r0_02[-1].t[0] = -(int)*(short *)(iVar13 + 0x2e) >> (uVar18 & 0x1f);
                    r0_02[-1].t[1] = -(int)*(short *)(iVar13 + 0x30) >> (uVar18 & 0x1f);
                    param_3 = *(byte **)(puVar23 + 0x54);
                    iVar22 = *(int *)(puVar23 + 0x5c);
                    param_2 = *(byte **)(puVar23 + 0x60);
                  }
                  gte_SetRotMatrix(*(MATRIX **)(puVar23 + 0x40));
                  gte_ldclmv((MATRIX *)(puVar23 + 0x10));
                  gte_rtir();
                  gte_stclmv((MATRIX *)(param_4 + 0x1e));
                  gte_ldclmv((MATRIX *)(puVar23 + 0x12));
                  gte_rtir();
                  gte_stclmv((MATRIX *)((int)param_4 + 0x7a));
                  gte_ldclmv((MATRIX *)(puVar23 + 0x14));
                  gte_rtir();
                  gte_stclmv(r0_02);
                  r0_02 = r0_02 + 5;
                  param_4 = param_4 + 0x28;
                }
              }
              else {
                gte_ldclmv((MATRIX *)(puVar23 + 0x10));
                gte_rtir();
                gte_stclmv((MATRIX *)(param_3 + 0x14));
                gte_ldclmv((MATRIX *)(puVar23 + 0x12));
                gte_rtir();
                gte_stclmv((MATRIX *)(param_3 + 0x16));
                gte_ldclmv((MATRIX *)(puVar23 + 0x14));
                gte_rtir();
                gte_stclmv(r0_04);
                r0_04 = (MATRIX *)(r0_04[1].t + 1);
                param_3 = param_3 + 0x38;
              }
            }
          }
        }
      }
      param_2 = param_2 + 0x10;
      pbVar21 = pbVar21 + 0x10;
    } while (*param_2 != 0xff);
  }
  *(undefined4 *)(param_3 + 8) = 0xffffffff;
  *param_4 = 0xffffffff;
  *param_5 = 0xffffffff;
  *(undefined4 *)(*(int *)(puVar23 + 0xa4) + 0x10) = 0;
  return;
}


