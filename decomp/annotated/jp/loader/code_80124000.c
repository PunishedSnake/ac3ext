/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 80124030 */
/* unresolved. Purpose unresolved */


uint loader_entry_80124030(void)

{
  uint uVar1;
  
  uVar1 = uGp00000008 & 1;
  uVar1 = ((int)((uint)uGp00000008 << 0x10) >> 0x11 | uVar1 << 0xe) ^ uVar1 << 3;
  uGp00000008 = (short)uVar1;
  return uVar1 & 0xffff;
}



/* 80124060 */
/* unresolved. invokes SpuSetTransferStartAddr, SpuWrite0, StopCallback, VSyncCallback */


void loader_entry_80124060(int param_1)

{
  SpuSetTransferStartAddr(0x1010);
  SpuWrite0(0x7d000);
  loader_entry_801240e8();
  loader_entry_80125cc4(0);
  VSyncCallback((f *)0x0);
  loader_entry_80131298((int)*(short *)(param_1 + 0x2f672));
  loader_entry_80132608();
  loader_entry_80129660();
  loader_entry_80125948(3);
  loader_entry_80134478();
  StopCallback();
  return;
}



/* 801240e8 */
/* unresolved. loop */


void loader_entry_801240e8(void)

{
  undefined4 *puVar1;
  int iVar2;
  
  iVar2 = 0;
  puVar1 = (undefined4 *)&DAT_801c4ee0;
  do {
    *puVar1 = 0;
    puVar1[1] = 0;
    puVar1[2] = 0;
    puVar1[3] = 0;
    puVar1[4] = 0;
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 5;
  } while (iVar2 < 1000);
  return;
}



/* 80124120 */
/* unresolved. loop */


void loader_entry_80124120(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  
  piVar2 = (int *)&DAT_801c4ee0;
  iVar3 = 0;
  puVar1 = (undefined4 *)&DAT_801c4ef0;
  while ((*piVar2 != 0 || (puVar1[-3] != 0))) {
    puVar1 = puVar1 + 5;
    iVar3 = iVar3 + 1;
    piVar2 = piVar2 + 5;
    if (999 < iVar3) {
      return;
    }
  }
  *piVar2 = param_1;
  puVar1[-3] = param_2;
  puVar1[-2] = param_3;
  puVar1[-1] = param_4;
  *puVar1 = param_5;
  return;
}



/* 80124188 */
/* unresolved. loop */


void loader_entry_80124188(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  
  piVar2 = (int *)&DAT_801c4ee0;
  iVar3 = 0;
  piVar1 = (int *)&DAT_801c4ef0;
  while ((((*piVar2 != param_1 || (piVar1[-3] != param_2)) || (piVar1[-2] != param_3)) ||
         ((piVar1[-1] != param_4 || (*piVar1 != param_5))))) {
    piVar1 = piVar1 + 5;
    iVar3 = iVar3 + 1;
    piVar2 = piVar2 + 5;
    if (999 < iVar3) {
      return;
    }
  }
  *piVar2 = 0;
  piVar1[-3] = 0;
  piVar1[-2] = 0;
  piVar1[-1] = 0;
  *piVar1 = 0;
  return;
}



/* 80124220 */
/* unresolved. loop / indirect call expression */


void loader_entry_80124220(void)

{
  int *piVar1;
  code **ppcVar2;
  int iVar3;
  
  ppcVar2 = (code **)&DAT_801c4ee0;
  iVar3 = 0;
  piVar1 = (int *)&DAT_801c4ef0;
  do {
    if (*ppcVar2 != (code *)0x0) {
      if (piVar1[-2] == 0) {
        if (piVar1[-1] == 0) {
          if (*piVar1 == 0) {
            (**ppcVar2)();
            goto LAB_80124320;
          }
          goto LAB_80124294;
        }
LAB_801242d0:
        if (*piVar1 == 0) {
          (**ppcVar2)(piVar1[-2],piVar1[-1]);
          goto LAB_80124320;
        }
      }
      else {
LAB_80124294:
        if (piVar1[-1] != 0) goto LAB_801242d0;
        if (*piVar1 == 0) {
          (**ppcVar2)(piVar1[-2]);
          goto LAB_80124320;
        }
      }
      (**ppcVar2)(piVar1[-2],piVar1[-1],*piVar1);
    }
LAB_80124320:
    ppcVar2 = ppcVar2 + 5;
    piVar1 = piVar1 + 5;
    iVar3 = iVar3 + 1;
    if (999 < iVar3) {
      return;
    }
  } while( true );
}



/* 80124348 */
/* unresolved. loop */


void loader_entry_80124348(void)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = 0;
  piVar1 = (int *)&DAT_801c4ef0;
  do {
    if ((code *)piVar1[-3] != (code *)0x0) {
      if (piVar1[-2] == 0) {
        if (piVar1[-1] == 0) {
          if (*piVar1 == 0) {
            (*(code *)piVar1[-3])();
            goto LAB_80124444;
          }
          goto LAB_801243b8;
        }
LAB_801243f4:
        if (*piVar1 == 0) {
          (*(code *)piVar1[-3])(piVar1[-2],piVar1[-1]);
          goto LAB_80124444;
        }
      }
      else {
LAB_801243b8:
        if (piVar1[-1] != 0) goto LAB_801243f4;
        if (*piVar1 == 0) {
          (*(code *)piVar1[-3])(piVar1[-2]);
          goto LAB_80124444;
        }
      }
      (*(code *)piVar1[-3])(piVar1[-2],piVar1[-1],*piVar1);
    }
LAB_80124444:
    iVar2 = iVar2 + 1;
    piVar1 = piVar1 + 5;
    if (999 < iVar2) {
      return;
    }
  } while( true );
}



/* 80124464 */
/* unresolved. loop / invokes trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void loader_entry_80124464(int param_1,int param_2)

{
  uint uVar1;
  short sVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  
  uVar5 = *(uint *)(param_2 + 0x2ef30);
  if (*(int *)(param_1 + 0xe4) == 0) {
    iVar3 = *(int *)(param_1 + 0xe0);
    if (iVar3 < ram0x80192dd8) {
      iVar3 = iVar3 + DAT_80192dec;
LAB_801244f4:
      *(int *)(param_1 + 0xe0) = iVar3;
    }
    else {
      if (iVar3 < DAT_80192ddc) {
        iVar3 = iVar3 + DAT_80192df0;
        goto LAB_801244f4;
      }
      if (iVar3 < DAT_80192de0) {
        iVar3 = iVar3 + DAT_80192df4;
        goto LAB_801244f4;
      }
    }
    if (*(int *)(param_1 + 0xe0) == DAT_80192de0) {
      *(undefined4 *)(param_1 + 0xe4) = 1;
    }
  }
  if (*(int *)(param_1 + 0xe4) != 1) goto LAB_801245a8;
  iVar3 = *(int *)(param_1 + 0xe0);
  if (DAT_80192de4 < iVar3) {
    *(int *)(param_1 + 0xe0) = iVar3 + DAT_80192df8;
    iVar3 = *(int *)(param_1 + 0xe0);
  }
  if (DAT_80192de8 < iVar3) {
    if ((uVar5 & 3) == 0) {
      *(int *)(param_1 + 0xe0) = iVar3 + DAT_80192dfc;
      goto LAB_80124588;
    }
  }
  else {
LAB_80124588:
    iVar3 = *(int *)(param_1 + 0xe0);
  }
  if (iVar3 == DAT_80192de8) {
    *(undefined4 *)(param_1 + 0xe4) = 2;
  }
LAB_801245a8:
  if ((int)uVar5 < DAT_80192e28) {
    *(undefined2 *)(param_1 + 0x16) = *(undefined2 *)(param_2 + 0x2f624);
  }
  else if ((int)uVar5 < DAT_80192e2c) {
    *(undefined2 *)(param_1 + 0x16) = *(undefined2 *)(param_2 + 0x2f626);
  }
  else if ((int)uVar5 < DAT_80192e30) {
    *(undefined2 *)(param_1 + 0x16) = *(undefined2 *)(param_2 + 0x2f628);
  }
  else if ((int)uVar5 < DAT_80192e34) {
    *(undefined2 *)(param_1 + 0x16) = *(undefined2 *)(param_2 + 0x2f62a);
  }
  else if ((int)uVar5 < DAT_80192e38) {
    *(undefined2 *)(param_1 + 0x16) = *(undefined2 *)(param_2 + 0x2f62c);
  }
  else if ((int)uVar5 < DAT_80192e3c) {
    *(undefined2 *)(param_1 + 0x16) = *(undefined2 *)(param_2 + 0x2f62e);
  }
  else if ((int)uVar5 < DAT_80192e40) {
    *(undefined2 *)(param_1 + 0x16) = *(undefined2 *)(param_2 + 0x2f630);
  }
  else if ((int)uVar5 < DAT_80192e44) {
    *(undefined2 *)(param_1 + 0x16) = *(undefined2 *)(param_2 + 0x2f632);
  }
  else if ((int)uVar5 < DAT_80192e48) {
    *(undefined2 *)(param_1 + 0x16) = *(undefined2 *)(param_2 + 0x2f634);
  }
  else {
    *(undefined2 *)(param_1 + 0x16) = *(undefined2 *)(param_2 + 0x2f636);
  }
  if (*(int *)(param_1 + 0xec) == 0) {
    iVar3 = *(int *)(param_1 + 0xe8);
    if (DAT_80192e00 < iVar3) {
      *(int *)(param_1 + 0xe8) = iVar3 + DAT_80192e10;
      iVar3 = *(int *)(param_1 + 0xe8);
    }
    if (iVar3 == DAT_80192e00) {
      *(undefined4 *)(param_1 + 0xec) = 1;
    }
  }
  iVar3 = *(int *)(param_1 + 0xec);
  if (iVar3 == 1) {
    iVar3 = *(int *)(param_1 + 0xe8);
    if (iVar3 < DAT_80192e04) {
      *(int *)(param_1 + 0xe8) = iVar3 + DAT_80192e14;
      iVar3 = *(int *)(param_1 + 0xe8);
    }
    if (iVar3 == DAT_80192e04) {
      *(undefined4 *)(param_1 + 0xec) = 2;
    }
    iVar3 = *(int *)(param_1 + 0xec);
  }
  if (iVar3 == 2) {
    iVar3 = *(int *)(param_1 + 0xe8);
    if (DAT_80192e08 < iVar3) {
      *(int *)(param_1 + 0xe8) = iVar3 + DAT_80192e18;
      iVar3 = *(int *)(param_1 + 0xe8);
    }
    if (iVar3 == DAT_80192e08) {
      *(undefined4 *)(param_1 + 0xec) = 3;
    }
  }
  if (*(int *)(param_1 + 0xec) == 3) {
    iVar3 = *(int *)(param_1 + 0xe8);
    if (iVar3 < DAT_80192e0c) {
      *(int *)(param_1 + 0xe8) = iVar3 + DAT_80192e1c;
      iVar3 = *(int *)(param_1 + 0xe8);
    }
    if (iVar3 == DAT_80192e0c) {
      *(undefined4 *)(param_1 + 0xec) = 6;
    }
  }
  uVar6 = (uint)*(ushort *)(param_1 + 6);
  if ((int)(uint)*(ushort *)(param_1 + 6) < (int)*(uint *)(param_1 + 0xe0)) {
    uVar6 = *(uint *)(param_1 + 0xe0);
  }
  uVar4 = 0;
  iVar3 = param_1;
  if (0 < (int)uVar6) {
    do {
      iVar7 = *(int *)(param_1 + 0xe8) * uVar4 * uVar4;
      uVar1 = (uint)(*(ushort *)(param_1 + 6) >> 1);
      iVar8 = uVar1 * uVar1;
      if (iVar8 == 0) {
        trap(0x1c00);
      }
      if ((iVar8 == -1) && (iVar7 == -0x80000000)) {
        trap(0x1800);
      }
      sVar2 = (short)(iVar7 / iVar8) - *(short *)(param_1 + 0xe8);
      *(short *)(iVar3 + 0x18) = sVar2;
      if ((DAT_80192e20 <= (int)uVar5) && ((int)uVar5 < DAT_80192e20 + DAT_80192e24)) {
        if ((uVar4 & 3) == 0) {
LAB_80124924:
          sVar2 = *(short *)(param_1 + 0xf8) + *(short *)(iVar3 + 0x18);
        }
        else {
          uVar1 = uVar4;
          if ((int)uVar4 < 0) {
            uVar1 = uVar4 + 3;
          }
          if (uVar4 + ((int)uVar1 >> 2) * -4 == 1) goto LAB_80124924;
          sVar2 = sVar2 + *(short *)(param_1 + 0xf4);
        }
        *(short *)(iVar3 + 0x18) = sVar2;
      }
      uVar4 = uVar4 + 1;
      iVar3 = iVar3 + 2;
    } while ((int)uVar4 < (int)uVar6);
  }
  if ((uVar5 == DAT_80192e28 + 1U) || (uVar5 == DAT_80192e28 + 2U)) {
    *(undefined2 *)(param_1 + 2) = 0x15e;
    return;
  }
  if ((uVar5 != DAT_80192e28 + 5U) && (uVar5 != DAT_80192e28 + 6U)) {
    *(undefined2 *)(param_1 + 2) = 200;
    return;
  }
  *(undefined2 *)(param_1 + 2) = 0x42;
  return;
}



/* 801249a4 */
/* unresolved. loop */


void loader_entry_801249a4(short *param_1,int param_2)

{
  undefined *puVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  byte *pbVar6;
  uint *puVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  uint *puVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  undefined local_38 [4];
  undefined auStack_34 [4];
  undefined auStack_30 [4];
  undefined auStack_2c [4];
  undefined auStack_28 [4];
  undefined auStack_24 [4];
  undefined auStack_20 [4];
  undefined local_1c;
  undefined local_1b;
  undefined local_1a;
  
  iVar12 = 0;
  puVar1 = local_38 + 3;
  uVar8 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar8) =
       *(uint *)(puVar1 + -uVar8) & -1 << (uVar8 + 1) * 8 | DAT_80120018 >> (3 - uVar8) * 8;
  local_38 = (undefined  [4])DAT_80120018;
  puVar1 = auStack_34 + 3;
  uVar8 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar8) =
       *(uint *)(puVar1 + -uVar8) & -1 << (uVar8 + 1) * 8 | DAT_8012001c >> (3 - uVar8) * 8;
  auStack_34 = (undefined  [4])DAT_8012001c;
  puVar1 = auStack_30 + 3;
  uVar8 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar8) =
       *(uint *)(puVar1 + -uVar8) & -1 << (uVar8 + 1) * 8 | DAT_80120020 >> (3 - uVar8) * 8;
  auStack_30 = (undefined  [4])DAT_80120020;
  puVar1 = auStack_2c + 3;
  uVar8 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar8) =
       *(uint *)(puVar1 + -uVar8) & -1 << (uVar8 + 1) * 8 | DAT_80120024 >> (3 - uVar8) * 8;
  auStack_2c = (undefined  [4])DAT_80120024;
  puVar1 = auStack_28 + 3;
  uVar8 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar8) =
       *(uint *)(puVar1 + -uVar8) & -1 << (uVar8 + 1) * 8 | DAT_80120028 >> (3 - uVar8) * 8;
  auStack_28 = (undefined  [4])DAT_80120028;
  puVar1 = auStack_24 + 3;
  uVar8 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar8) =
       *(uint *)(puVar1 + -uVar8) & -1 << (uVar8 + 1) * 8 | DAT_8012002c >> (3 - uVar8) * 8;
  auStack_24 = (undefined  [4])DAT_8012002c;
  puVar1 = auStack_20 + 3;
  uVar8 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar8) =
       *(uint *)(puVar1 + -uVar8) & -1 << (uVar8 + 1) * 8 | DAT_80120030 >> (3 - uVar8) * 8;
  auStack_20 = (undefined  [4])DAT_80120030;
  local_1c = DAT_80120034;
  local_1b = DAT_80120035;
  local_1a = DAT_80120036;
  puVar11 = *(uint **)(param_2 + 0x2ef2c);
  iVar4 = *(int *)(param_1 + 0x70);
  iVar13 = *(int *)(param_2 + 0x2ef28);
  iVar14 = (uint)((ushort)param_1[3] >> 1) - iVar4 / 2;
  iVar15 = 0;
  if (iVar14 < 0) {
    iVar15 = -iVar14;
  }
  uVar8 = 0;
  iVar10 = 0;
  if (0 < iVar4) {
    puVar7 = puVar11 + 9;
    do {
      iVar9 = iVar14 + iVar10;
      if (((int)(uint)(ushort)param_1[3] < iVar4) &&
         (iVar5 = 0, pbVar6 = local_38, 0 < (int)(iVar4 - (uint)(ushort)param_1[3]))) {
        do {
          bVar2 = *pbVar6;
          iVar4 = iVar5 + 1;
          if (iVar10 - iVar12 == bVar2 + 1) {
            *pbVar6 = 0xfe;
            iVar12 = iVar12 + 1;
            uVar8 = (uint)bVar2;
            break;
          }
          iVar3 = iVar5 + 1;
          iVar5 = iVar4;
          pbVar6 = local_38 + iVar3;
        } while (iVar4 < (int)(*(int *)(param_1 + 0x70) - (uint)(ushort)param_1[3]));
      }
      iVar4 = iVar9 + iVar15;
      iVar10 = iVar10 + 1;
      puVar7[-8] = (uint)*(byte *)(param_1 + 5) << 0x10 | (uint)*(byte *)((int)param_1 + 9) << 8 |
                   (uint)*(byte *)(param_1 + 4) | 0x2c000000;
      puVar7[-7] = (param_1[1] + iVar9) * 0x10000 | (int)*param_1 + (int)param_1[iVar4 + 0xc];
      puVar7[-6] = (uint)(ushort)param_1[0xb] << 0x10 |
                   ((ushort)param_1[7] + uVar8) * 0x100 & 0xffff | (uint)(ushort)param_1[6];
      puVar7[-5] = (param_1[1] + iVar9) * 0x10000 |
                   (int)*param_1 + (uint)(ushort)param_1[2] + (int)param_1[iVar4 + 0xc];
      puVar7[-4] = (uint)(ushort)param_1[10] << 0x10 | ((ushort)param_1[7] + uVar8) * 0x100 & 0xffff
                   | (uint)(ushort)param_1[6] + (uint)(ushort)param_1[8] & 0xffff;
      puVar7[-3] = (param_1[1] + iVar9 + 1) * 0x10000 | (int)*param_1 + (int)param_1[iVar4 + 0xc];
      puVar7[-2] = ((ushort)param_1[7] + uVar8 + 1) * 0x100 & 0xffff | (uint)(ushort)param_1[6];
      puVar7[-1] = (param_1[1] + iVar9 + 1) * 0x10000 |
                   (int)*param_1 + (uint)(ushort)param_1[2] + (int)param_1[iVar4 + 0xc];
      *puVar7 = (((ushort)param_1[7] + uVar8 + 1) * 0x100 |
                (uint)(ushort)param_1[6] + (uint)(ushort)param_1[8]) & 0xffff;
      puVar7 = puVar7 + 10;
      uVar8 = uVar8 + 1;
      *puVar11 = *(uint *)(iVar13 + 4) | 0x9000000;
      *(uint *)(iVar13 + 4) = (uint)puVar11 & 0xffffff;
      iVar4 = *(int *)(param_1 + 0x70);
      puVar11 = puVar11 + 10;
    } while (iVar10 < iVar4);
  }
  *(uint **)(param_2 + 0x2ef2c) = puVar11;
  return;
}



/* 80124cec */
/* unresolved. loop */


void loader_entry_80124cec(int param_1,int param_2)

{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int *piVar6;
  int *piVar7;
  undefined2 local_20;
  short local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  
  iVar5 = param_2 * 4;
  piVar7 = (int *)(&DAT_80192e9c + iVar5);
  local_20 = *(undefined2 *)piVar7;
  piVar6 = (int *)(&DAT_80192eb0 + iVar5);
  local_1e = *(short *)piVar6;
  local_1c = *(undefined2 *)(&DAT_80192e74 + iVar5);
  local_1a = *(undefined2 *)(&DAT_80192e88 + iVar5);
  loader_entry_80125f70(&local_20,(&PTR_DAT_80192ec4)[param_2]);
  loader_entry_80125cc4(0);
  iVar2 = *piVar7;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0x3f;
  }
  iVar3 = *piVar6;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xff;
  }
  uVar4 = (iVar3 >> 8) * 0x100;
  *(ushort *)(param_1 + 0x14) =
       (ushort)((int)(uVar4 & 0x100) >> 4) | (ushort)((int)((iVar2 >> 6) * 0x40 & 0x3ffU) >> 6) |
       (ushort)((uVar4 & 0x200) << 2);
  *(undefined2 *)(param_1 + 4) = *(undefined2 *)(&DAT_80192e4c + iVar5);
  *(undefined2 *)(param_1 + 6) = *(undefined2 *)(&DAT_80192e60 + iVar5);
  *(short *)(param_1 + 0xc) = ((short)*piVar7 + (short)(iVar2 >> 6) * -0x40) * 4;
  *(short *)(param_1 + 0xe) = *(short *)piVar6 + (short)((uint)iVar3 >> 8) * -0x100;
  iVar3 = 99;
  *(undefined2 *)(param_1 + 0x10) = *(undefined2 *)(&DAT_80192e4c + iVar5);
  uVar1 = *(undefined2 *)(&DAT_80192e60 + iVar5);
  iVar2 = param_1 + 0xc6;
  *(undefined4 *)(param_1 + 0xe4) = 0;
  *(undefined4 *)(param_1 + 0xec) = 0;
  *(undefined4 *)(param_1 + 0xe0) = uGp00000010;
  *(undefined4 *)(param_1 + 0xe8) = uGp00000018;
  *(undefined *)(param_1 + 8) = 0x80;
  *(undefined *)(param_1 + 9) = 0x80;
  *(undefined *)(param_1 + 10) = 0x80;
  *(undefined2 *)(param_1 + 0x12) = uVar1;
  do {
    *(undefined2 *)(iVar2 + 0x18) = 0;
    iVar3 = iVar3 + -1;
    iVar2 = iVar2 + -2;
  } while (-1 < iVar3);
  return;
}



/* 80124e98 */
/* unresolved. loop */


void loader_entry_80124e98(ushort *param_1)

{
  int iVar1;
  int iVar2;
  ushort *puVar3;
  undefined2 local_10;
  short local_e;
  undefined2 local_c;
  undefined2 local_a;
  
  *(undefined4 *)(param_1 + 0x14) = 10;
  local_c = 0x100;
  local_a = 1;
  local_e = sGp00000020;
  local_10 = (undefined2)iGp0000001c;
  loader_entry_80125f70(&local_10,&DAT_80122258);
  loader_entry_80125cc4(0);
  iVar1 = 0;
  if (0 < *(int *)(param_1 + 0x14)) {
    iVar2 = iGp0000001c;
    puVar3 = param_1;
    do {
      *puVar3 = sGp00000020 << 6 | (ushort)(iVar2 >> 4) & 0x3f;
      puVar3 = puVar3 + 1;
      iVar1 = iVar1 + 1;
      iVar2 = iVar2 + 0x10;
    } while (iVar1 < *(int *)(param_1 + 0x14));
  }
  return;
}



/* 80124f40 */
/* unresolved. Purpose unresolved */


void loader_entry_80124f40(int param_1)

{
  if (-1 < *(char *)(param_1 + 8)) {
    *(char *)(param_1 + 8) = *(char *)(param_1 + 8) + '\x02';
    *(char *)(param_1 + 9) = *(char *)(param_1 + 9) + '\x02';
    *(char *)(param_1 + 10) = *(char *)(param_1 + 10) + '\x02';
  }
  return;
}



/* 80124f74 */
/* unresolved. Purpose unresolved */


void loader_entry_80124f74(short *param_1,int param_2)

{
  uint *puVar1;
  int iVar2;
  
  puVar1 = *(uint **)(param_2 + 0x2ef2c);
  iVar2 = *(int *)(param_2 + 0x2ef28);
  puVar1[1] = (uint)*(byte *)(param_1 + 5) << 0x10 | (uint)*(byte *)((int)param_1 + 9) << 8 |
              (uint)*(byte *)(param_1 + 4) | 0x2c000000;
  puVar1[2] = (int)param_1[1] << 0x10 | (int)*param_1;
  puVar1[3] = (uint)(ushort)param_1[0xb] << 0x10 | (uint)(ushort)param_1[7] << 8 |
              (uint)(ushort)param_1[6];
  puVar1[4] = (int)param_1[1] << 0x10 | (int)*param_1 + (uint)(ushort)param_1[2];
  puVar1[5] = (uint)(ushort)param_1[10] << 0x10 | (uint)(ushort)param_1[7] << 8 |
              ((uint)(ushort)param_1[6] + (uint)(ushort)param_1[8]) - 1;
  puVar1[6] = ((int)param_1[1] + (uint)(ushort)param_1[3]) * 0x10000 | (int)*param_1;
  puVar1[7] = ((uint)(ushort)param_1[7] + (uint)(ushort)param_1[9] + -1) * 0x100 |
              (uint)(ushort)param_1[6];
  puVar1[8] = ((int)param_1[1] + (uint)(ushort)param_1[3]) * 0x10000 |
              (int)*param_1 + (uint)(ushort)param_1[2];
  puVar1[9] = ((uint)(ushort)param_1[7] + (uint)(ushort)param_1[9] + -1) * 0x100 |
              ((uint)(ushort)param_1[6] + (uint)(ushort)param_1[8]) - 1;
  *puVar1 = *(uint *)(iVar2 + 4) | 0x9000000;
  *(uint *)(iVar2 + 4) = (uint)puVar1 & 0xffffff;
  *(uint **)(param_2 + 0x2ef2c) = puVar1 + 10;
  return;
}



/* 801250ec */
/* unresolved. loop */


void loader_entry_801250ec(int param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  undefined2 local_10;
  short local_e;
  undefined2 local_c;
  undefined2 local_a;
  
  local_10 = (undefined2)iGp00000034;
  local_e = (short)iGp00000038;
  local_c = uGp0000002c;
  local_a = uGp00000030;
  loader_entry_80125f70(&local_10,&DAT_80122488);
  loader_entry_80125cc4(0);
  local_c = 0x10;
  local_a = 1;
  local_10 = (undefined2)iGp0000003c;
  local_e = sGp00000040;
  loader_entry_80125f70(&local_10,&DAT_80122468);
  loader_entry_80125cc4(0);
  iVar1 = iGp00000034;
  if (iGp00000034 < 0) {
    iVar1 = iGp00000034 + 0x3f;
  }
  iVar2 = iGp00000038;
  if (iGp00000038 < 0) {
    iVar2 = iGp00000038 + 0xff;
  }
  iVar5 = 99;
  uVar3 = (iVar2 >> 8) * 0x100;
  iVar4 = param_1 + 0xc6;
  *(ushort *)(param_1 + 0x14) =
       (ushort)((int)(uVar3 & 0x100) >> 4) | (ushort)((int)((iVar1 >> 6) * 0x40 & 0x3ffU) >> 6) |
       (ushort)((uVar3 & 0x200) << 2);
  *(short *)(param_1 + 0xc) = ((short)iGp00000034 + (short)(iVar1 >> 6) * -0x40) * 4;
  *(undefined4 *)(param_1 + 0xe4) = 0;
  *(undefined4 *)(param_1 + 0xec) = 0;
  *(undefined *)(param_1 + 8) = 0;
  *(undefined *)(param_1 + 9) = 0;
  *(undefined *)(param_1 + 10) = 0;
  *(ushort *)(param_1 + 0x16) = sGp00000040 << 6 | (ushort)(iGp0000003c >> 4) & 0x3f;
  *(undefined2 *)(param_1 + 4) = uGp00000024;
  *(undefined2 *)(param_1 + 6) = uGp00000028;
  *(short *)(param_1 + 0xe) = (short)iGp00000038 + (short)((uint)iVar2 >> 8) * -0x100;
  *(undefined2 *)(param_1 + 0x10) = uGp00000024;
  *(undefined2 *)(param_1 + 0x12) = uGp00000028;
  *(undefined4 *)(param_1 + 0xe0) = uGp00000010;
  *(undefined4 *)(param_1 + 0xe8) = uGp00000018;
  do {
    *(undefined2 *)(iVar4 + 0x18) = 0;
    iVar5 = iVar5 + -1;
    iVar4 = iVar4 + -2;
  } while (-1 < iVar5);
  return;
}



/* 80125258 */
/* unresolved. Purpose unresolved */


void loader_entry_80125258(int param_1)

{
  if (*(int *)(param_1 + 0x2ef30) == DAT_80120000 + -1) {
    *(short *)(param_1 + 0x2f650) = *(short *)(param_1 + 0x2f650) + -0x32;
    *(short *)(param_1 + 0x2f654) = *(short *)(param_1 + 0x2f654) + 100;
    *(short *)(param_1 + 0x2f652) = *(short *)(param_1 + 0x2f652) + 0x1e;
  }
  return;
}



/* 801252b4 */
/* unresolved. Purpose unresolved */


void loader_entry_801252b4(int param_1)

{
  short *psVar1;
  uint *puVar2;
  int iVar3;
  
  psVar1 = (short *)(param_1 + 0x2f650);
  puVar2 = *(uint **)(param_1 + 0x2ef2c);
  iVar3 = *(int *)(param_1 + 0x2ef28);
  puVar2[1] = (uint)*(byte *)(param_1 + 0x2f65a) << 0x10 | (uint)*(byte *)(param_1 + 0x2f659) << 8 |
              (uint)*(byte *)(param_1 + 0x2f658) | 0x28000000;
  puVar2[2] = (int)*(short *)(param_1 + 0x2f652) << 0x10 | (int)*psVar1;
  puVar2[3] = (int)*(short *)(param_1 + 0x2f652) << 0x10 |
              (int)*psVar1 + (uint)*(ushort *)(param_1 + 0x2f654);
  puVar2[4] = ((int)*(short *)(param_1 + 0x2f652) + (uint)*(ushort *)(param_1 + 0x2f656)) * 0x10000
              | (int)*psVar1;
  puVar2[5] = ((int)*(short *)(param_1 + 0x2f652) + (uint)*(ushort *)(param_1 + 0x2f656)) * 0x10000
              | (int)*psVar1 + (uint)*(ushort *)(param_1 + 0x2f654);
  *puVar2 = *(uint *)(iVar3 + 4) | 0x5000000;
  *(uint *)(iVar3 + 4) = (uint)puVar2 & 0xffffff;
  *(uint **)(param_1 + 0x2ef2c) = puVar2 + 6;
  return;
}



/* 8012539c */
/* unresolved. Purpose unresolved */


void loader_entry_8012539c(undefined2 *param_1)

{
  *param_1 = 0x46;
  param_1[1] = 0x96;
  param_1[2] = 500;
  param_1[3] = 2;
  *(undefined *)(param_1 + 4) = 0xff;
  *(undefined *)((int)param_1 + 9) = 0xf0;
  *(undefined *)(param_1 + 5) = 0xf0;
  *(undefined4 *)(param_1 + 6) = 0;
  return;
}



/* 801253d8 */
/* unresolved. Purpose unresolved */


void loader_entry_801253d8(int param_1)

{
  byte bVar1;
  char cVar2;
  char cVar3;
  
  bVar1 = *(byte *)(param_1 + 0x2f668);
  if (bVar1 < 0xfe) {
    *(byte *)(param_1 + 0x2f668) = bVar1 + 2;
    cVar2 = *(char *)(param_1 + 0x2f669) + '\x02';
    cVar3 = *(char *)(param_1 + 0x2f66a) + '\x02';
  }
  else {
    if (bVar1 != 0xfe) goto LAB_80125444;
    *(undefined *)(param_1 + 0x2f668) = 0xff;
    cVar2 = *(char *)(param_1 + 0x2f669) + '\x01';
    cVar3 = *(char *)(param_1 + 0x2f66a) + '\x01';
  }
  *(char *)(param_1 + 0x2f669) = cVar2;
  *(char *)(param_1 + 0x2f66a) = cVar3;
LAB_80125444:
  if ((*(int *)(param_1 + 0x2ef38) == 0) && (*(char *)(param_1 + 0x2f668) == -1)) {
    *(undefined4 *)(param_1 + 0x2ef38) = 1;
  }
  return;
}



/* 80125478 */
/* unresolved. Purpose unresolved */


void loader_entry_80125478(int param_1)

{
  uint *puVar1;
  uint *puVar2;
  
  puVar2 = *(uint **)(param_1 + 0x2ef28);
  puVar1 = *(uint **)(param_1 + 0x2ef2c);
  puVar1[1] = (uint)*(byte *)(param_1 + 0x2f66a) << 0x10 | (uint)*(byte *)(param_1 + 0x2f669) << 8 |
              (uint)*(byte *)(param_1 + 0x2f668) | 0x62000000;
  puVar1[2] = (int)*(short *)(param_1 + 0x2f662) << 0x10 | (int)*(short *)(param_1 + 0x2f660);
  puVar1[3] = *(uint *)(param_1 + 0x2f664);
  *puVar1 = *puVar2 | 0x3000000;
  *puVar2 = (uint)puVar1 & 0xffffff;
  *(uint **)(param_1 + 0x2ef2c) = puVar1 + 4;
  *(undefined *)((int)puVar1 + 0x13) = 1;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
  *(undefined4 *)(*(int *)(param_1 + 0x2ef2c) + 4) = 0xe1000240;
  **(uint **)(param_1 + 0x2ef2c) = **(uint **)(param_1 + 0x2ef2c) & 0xff000000 | *puVar2 & 0xffffff;
                    /* Probable PsyQ macro: addPrim(). */
  *puVar2 = *puVar2 & 0xff000000 | *(uint *)(param_1 + 0x2ef2c) & 0xffffff;
  *(int *)(param_1 + 0x2ef2c) = *(int *)(param_1 + 0x2ef2c) + 8;
  return;
}



/* 80125578 */
/* unresolved. Purpose unresolved */


void loader_entry_80125578(undefined2 *param_1)

{
  param_1[2] = 0x280;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[3] = 0x1e0;
  *(undefined *)(param_1 + 4) = 0;
  *(undefined *)((int)param_1 + 9) = 0;
  *(undefined *)(param_1 + 5) = 0;
  *(undefined4 *)(param_1 + 6) = 0;
  return;
}



/* 801255a4 */
/* existing catalogue symbol. body: return; */


void __main(void)

{
  return;
}



/* 801255ac */
/* existing catalogue symbol. loop / invokes InitHeap, halt_baddata, trap */


/* WARNING: Control flow encountered bad instruction data */
/* Possible 2MBYTE.OBJ/__SN_ENTRY_POINT */

void stup2(void)

{
  undefined4 *puVar1;
  undefined4 unaff_retaddr;
  
  puVar1 = &DAT_80194f88;
  do {
    *puVar1 = 0;
    puVar1 = puVar1 + 1;
  } while (puVar1 < (undefined4 *)0x801cee00);
  DAT_80194f88 = unaff_retaddr;
  InitHeap((ulong *)0x801cee04,(DAT_8012565c - DAT_80194e98) - 0x1cee00);
  loader_boot_from_cd_801233e8();
  trap(1);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



/* 801255d0 */
/* existing catalogue symbol. invokes InitHeap, halt_baddata, trap */


/* WARNING: Control flow encountered bad instruction data */

void stup1(void)

{
  undefined4 unaff_retaddr;
  
  DAT_80194f88 = unaff_retaddr;
  InitHeap((ulong *)0x801cee04,(DAT_8012565c - DAT_80194e98) - 0x1cee00);
  loader_boot_from_cd_801233e8();
  trap(1);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



/* 8012564c */
/* existing catalogue symbol. invokes halt_baddata, trap / body: FUN_801233e8(); trap(1); halt_baddata(); */


/* WARNING: Control flow encountered bad instruction data */

void stup0(void)

{
  loader_boot_from_cd_801233e8();
  trap(1);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



/* 80125668 */
/* existing catalogue symbol. body: (*(code *)&LAB_000000a0)(); return; */


void InitHeap(ulong *param_1,ulong param_2)

{
  (*(code *)&LAB_000000a0)();
  return;
}



/* 80125678 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&LAB_000000a0)(); return lVar1; */


long Exec(EXEC *param_1,long param_2,char **param_3)

{
  long lVar1;
  
  lVar1 = (*(code *)&LAB_000000a0)();
  return lVar1;
}



/* 80125688 */
/* existing catalogue symbol. body: (*(code *)&LAB_000000a0)(); return; */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void FlushCache(void)

{
  (*(code *)&LAB_000000a0)();
  return;
}



/* 80125698 */
/* unresolved. invokes syscall / body: syscall(0); return; */


/* Possible A36.OBJ/EnterCriticalSection */

void loader_entry_80125698(void)

{
  syscall(0);
  return;
}



/* 801256a8 */
/* unresolved. invokes GetTPage */


u_short loader_entry_801256a8(undefined4 param_1,int param_2,int param_3,int param_4,int param_5,int param_6,
                    undefined2 param_7)

{
  u_short uVar1;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  
  local_20 = (undefined2)param_4;
  local_1a = param_7;
  local_1e = (undefined2)param_5;
  if (param_2 == 1) {
    local_1c = (undefined2)(param_6 / 2);
  }
  else if (param_2 < 2) {
    if (param_2 == 0) {
      if (param_6 < 0) {
        param_6 = param_6 + 3;
      }
      local_1c = (undefined2)(param_6 >> 2);
    }
  }
  else if (param_2 == 2) {
    local_1c = (undefined2)param_6;
  }
  loader_entry_80125f70(&local_20,param_1);
  uVar1 = GetTPage(param_2,param_3,param_4,param_5);
  return uVar1;
}



/* 80125790 */
/* unresolved. invokes GetClut */


u_short loader_entry_80125790(undefined4 param_1,int param_2,int param_3)

{
  u_short uVar1;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 local_12;
  
  local_14 = 0x100;
  local_18 = (undefined2)param_2;
  local_16 = (undefined2)param_3;
  local_12 = 1;
  loader_entry_80125f70(&local_18,param_1);
  uVar1 = GetClut(param_2,param_3);
  return uVar1;
}



/* 801257f4 */
/* unresolved. invokes GetClut */


u_short loader_entry_801257f4(undefined4 param_1,int param_2,int param_3)

{
  u_short uVar1;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 local_12;
  
  local_14 = 0x10;
  local_18 = (undefined2)param_2;
  local_16 = (undefined2)param_3;
  local_12 = 1;
  loader_entry_80125f70(&local_18,param_1);
  uVar1 = GetClut(param_2,param_3);
  return uVar1;
}



/* 80125858 */
/* unresolved. Purpose unresolved */


void loader_entry_80125858(undefined2 *param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
                 int param_5)

{
  bool bVar1;
  int iVar2;
  
  iVar2 = loader_return_dat_801946a8_8012d4bc();
  *param_1 = param_2;
  param_1[1] = param_3;
  param_1[2] = param_4;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  *(undefined *)((int)param_1 + 0x19) = 0;
  *(undefined *)(param_1 + 0xd) = 0;
  *(undefined *)((int)param_1 + 0x1b) = 0;
  *(undefined *)(param_1 + 0xb) = 1;
  param_1[3] = (short)param_5;
  if (iVar2 == 0) {
    bVar1 = param_5 < 0x101;
  }
  else {
    bVar1 = param_5 < 0x121;
  }
  *(bool *)((int)param_1 + 0x17) = bVar1;
  param_1[4] = param_2;
  param_1[5] = param_3;
  param_1[10] = 10;
  *(undefined *)(param_1 + 0xc) = 0;
  return;
}



/* 8012590c */
/* candidate: identical code bytes to resident. Purpose unresolved */


void loader_SetDefDispEnv_8012590c(undefined2 *param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
                 undefined2 param_5)

{
  *param_1 = param_2;
  param_1[1] = param_3;
  param_1[2] = param_4;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  *(undefined *)((int)param_1 + 0x11) = 0;
  *(undefined *)(param_1 + 8) = 0;
  *(undefined *)((int)param_1 + 0x13) = 0;
  *(undefined *)(param_1 + 9) = 0;
  param_1[3] = param_5;
  return;
}



/* 80125948 */
/* unresolved. invokes GPU_cw, ResetCallback, printf */


uint loader_entry_80125948(uint param_1)

{
  uint uVar1;
  
  uVar1 = param_1 & 7;
  if (uVar1 != 3) {
    if (uVar1 < 4) {
      if (uVar1 == 0) goto LAB_80125994;
    }
    else if (uVar1 == 5) {
      loader_entry_8012892c(&DAT_80192f28,0,0x80);
      ResetCallback();
      GPU_cw((uint)PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 & 0xffffff);
      DAT_80192f28 = loader_entry_80128048(param_1);
      DAT_80192f29 = 1;
      DAT_80192f2c = *(undefined2 *)(&DAT_80192fa8 + (uint)DAT_80192f28 * 4);
      DAT_80192f2e = *(undefined2 *)(&DAT_80192fb4 + (uint)DAT_80192f28 * 4);
      loader_entry_8012892c(&DAT_80192f38,0xffffffff,0x5c);
      loader_entry_8012892c(&DAT_80192f94,0xffffffff,0x14);
      return (uint)DAT_80192f28;
    }
    if (DAT_80192f2a < 2) {
      uVar1 = (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x34))(1);
      return uVar1;
    }
    uVar1 = (*(code *)PTR_printf_80192f24)(s_ResetGraph__d_____80122960,param_1);
    return uVar1;
  }
LAB_80125994:
                    /* WARNING: Subroutine does not return */
  printf(s_ResetGraph_jtb__08x_env__08x_80122940,&PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192ee0,
         &DAT_80192f28);
}



/* 80125abc */
/* unresolved. Purpose unresolved */


uint loader_entry_80125abc(char param_1)

{
  uint uVar1;
  
  uVar1 = (uint)DAT_80192f2a;
  DAT_80192f2a = param_1;
  if (param_1 != '\0') {
    uVar1 = (*(code *)PTR_printf_80192f24)
                      (s_SetGraphDebug_level__d_type__d_r_80122974,param_1,DAT_80192f28,DAT_80192f2b
                      );
    return uVar1;
  }
  return uVar1;
}



/* 80125b04 */
/* listing expression. body: return; */


void loader_empty_return_80125b04(void)

{
  return;
}



/* 80125b18 */
/* unresolved. invokes DMACallback */


uint loader_entry_80125b18(uint param_1)

{
  uint uVar1;
  
  uVar1 = (uint)DAT_80192f29;
  if (1 < DAT_80192f2a) {
    uVar1 = (*(code *)PTR_printf_80192f24)(s_SetGrapQue__d_____801229a0,param_1);
    return uVar1;
  }
  if (param_1 != DAT_80192f29) {
    (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x34))(1);
    DAT_80192f29 = (byte)param_1;
    DMACallback(2,0);
  }
  return uVar1;
}



/* 80125bbc */
/* listing expression. body: return DAT_80192f2a; */


/* Possible S_003.OBJ/CdStatus
   Possible S_004.OBJ/CdMode
   Possible S_005.OBJ/CdLastCom */

undefined loader_return_dat_80192f2a_80125bbc(void)

{
  return DAT_80192f2a;
}



/* 80125bcc */
/* unresolved. Purpose unresolved */


undefined4 loader_entry_80125bcc(undefined4 param_1)

{
  undefined4 uVar1;
  
  if (1 < DAT_80192f2a) {
    uVar1 = (*(code *)PTR_printf_80192f24)(s_DrawSyncCallback__08x_____801229b4,param_1);
    return uVar1;
  }
  uVar1 = DAT_80192f34;
  DAT_80192f34 = param_1;
  return uVar1;
}



/* 80125c2c */
/* unresolved. Purpose unresolved */


void loader_entry_80125c2c(int param_1)

{
  undefined4 uVar1;
  
  if (1 < DAT_80192f2a) {
    (*(code *)PTR_printf_80192f24)(s_SetDispMask__d_____801229d0,param_1);
    return;
  }
  if (param_1 == 0) {
    loader_entry_8012892c(&DAT_80192f94,0xffffffff,0x14);
  }
  uVar1 = 0x3000001;
  if (param_1 != 0) {
    uVar1 = 0x3000000;
  }
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x10))(uVar1);
  return;
}



/* 80125cc4 */
/* unresolved. Purpose unresolved */


void loader_entry_80125cc4(undefined4 param_1)

{
  if (1 < DAT_80192f2a) {
    (*(code *)PTR_printf_80192f24)(s_DrawSync__d_____801229e4,param_1);
    return;
  }
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x3c))(param_1);
  return;
}



/* 80125ccc */
/* unresolved. Purpose unresolved */


void loader_entry_80125ccc(undefined4 param_1)

{
  uint in_v0;
  
  if (1 < in_v0) {
    (*(code *)PTR_printf_80192f24)(s_DrawSync__d_____801229e4,param_1);
    return;
  }
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x3c))(param_1);
  return;
}



/* 80125d2c */
/* unresolved. Purpose unresolved */


void loader_entry_80125d2c(undefined4 param_1,short *param_2)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  
  if (DAT_80192f2a == '\x01') {
    iVar3 = (int)param_2[2];
    if ((iVar3 <= DAT_80192f2c) && (iVar3 + *param_2 <= (int)DAT_80192f2c)) {
      iVar1 = (int)param_2[1];
      if (((iVar1 <= DAT_80192f2e) &&
          (((iVar1 + param_2[3] <= (int)DAT_80192f2e && (0 < iVar3)) && (-1 < *param_2)))) &&
         ((-1 < iVar1 && (0 < param_2[3])))) {
        return;
      }
    }
    pcVar2 = s__s_bad_RECT_801229f8;
  }
  else {
    if (DAT_80192f2a != '\x02') {
      return;
    }
    pcVar2 = &DAT_80122a18;
  }
  (*(code *)PTR_printf_80192f24)(pcVar2,param_1);
  return;
}



/* 80125e10 */
/* unresolved. Purpose unresolved */


void loader_entry_80125e10(void)

{
  short *unaff_s0;
  int param_5;
  
  param_5 = (int)unaff_s0[3];
  (*(code *)PTR_printf_80192f24)
            (s___d__d____d__d__80122a04,(int)*unaff_s0,(int)unaff_s0[1],(int)unaff_s0[2]);
  return;
}



/* 80125e38 */
/* listing expression. body: return; */


void loader_empty_return_80125e38(void)

{
  return;
}



/* 80125e48 */
/* unresolved. Purpose unresolved */


void loader_entry_80125e48(undefined4 param_1,uint param_2,uint param_3,uint param_4)

{
  loader_entry_80125d2c(s_ClearImage_80122a1c,param_1);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 8))
            (*(undefined4 *)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0xc),param_1,8,
             (param_4 & 0xff) << 0x10 | (param_3 & 0xff) << 8 | param_2 & 0xff);
  return;
}



/* 80125ed8 */
/* unresolved. Purpose unresolved */


void loader_entry_80125ed8(undefined4 param_1,uint param_2,uint param_3,uint param_4)

{
  loader_entry_80125d2c(s_ClearImage2_80122a28,param_1);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 8))
            (*(undefined4 *)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0xc),param_1,8,
             (param_4 & 0xff) << 0x10 | (param_3 & 0xff) << 8 | 0x80000000 | param_2 & 0xff);
  return;
}



/* 80125f70 */
/* unresolved. Purpose unresolved */


void loader_entry_80125f70(undefined4 param_1,undefined4 param_2)

{
  loader_entry_80125d2c(s_LoadImage_80122a34,param_1);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 8))
            (*(undefined4 *)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x20),param_1,8,
             param_2);
  return;
}



/* 80125fd0 */
/* unresolved. Purpose unresolved */


void loader_entry_80125fd0(undefined4 param_1,undefined4 param_2)

{
  loader_entry_80125d2c(s_StoreImage_80122a40,param_1);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 8))
            (*(undefined4 *)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x1c),param_1,8,
             param_2);
  return;
}



/* 80126030 */
/* unresolved. Purpose unresolved */


undefined4 loader_entry_80126030(undefined4 *param_1,uint param_2,int param_3)

{
  undefined4 uVar1;
  
  loader_entry_80125d2c(s_MoveImage_80122a4c,param_1);
  uVar1 = 0xffffffff;
  if (*(short *)(param_1 + 1) != 0) {
    if (*(short *)((int)param_1 + 6) == 0) {
      uVar1 = 0xffffffff;
    }
    else {
      DAT_80192fcc = param_3 << 0x10 | param_2 & 0xffff;
      DAT_80192fc8 = *param_1;
      DAT_80192fd0 = param_1[1];
      uVar1 = (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 8))
                        (*(undefined4 *)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x18)
                         ,&DAT_80192fc0,0x14,0);
    }
  }
  return uVar1;
}



/* 801260e8 */
/* unresolved. loop */


void loader_entry_801260e8(uint *param_1,int param_2)

{
  if (1 < DAT_80192f2a) {
    (*(code *)PTR_printf_80192f24)(s_ClearOTag__08x__d_____80122a58,param_1,param_2);
    return;
  }
  for (param_2 = param_2 + -1; param_2 != 0; param_2 = param_2 + -1) {
    *(undefined *)((int)param_1 + 3) = 0;
    *param_1 = *param_1 & 0xff000000 | (uint)(param_1 + 1) & 0xffffff;
    param_1 = param_1 + 1;
  }
  DAT_80192fe8 = 0x4192fd4;
  *param_1 = 0x192fe8;
  return;
}



/* 801260f0 */
/* unresolved. loop */


void loader_entry_801260f0(uint *param_1,int param_2)

{
  uint in_v0;
  
  if (1 < in_v0) {
    (*(code *)PTR_printf_80192f24)(s_ClearOTag__08x__d_____80122a58,param_1,param_2);
    return;
  }
  for (param_2 = param_2 + -1; param_2 != 0; param_2 = param_2 + -1) {
    *(undefined *)((int)param_1 + 3) = 0;
    *param_1 = *param_1 & 0xff000000 | (uint)(param_1 + 1) & 0xffffff;
    param_1 = param_1 + 1;
  }
  DAT_80192fe8 = 0x4192fd4;
  *param_1 = 0x192fe8;
  return;
}



/* 801261b0 */
/* unresolved. Purpose unresolved */


void loader_entry_801261b0(undefined4 *param_1,undefined4 param_2)

{
  if (1 < DAT_80192f2a) {
    (*(code *)PTR_printf_80192f24)(s_ClearOTagR__08x__d_____80122a70,param_1,param_2);
    return;
  }
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x2c))(param_1,param_2);
  DAT_80192fe8 = 0x4192fd4;
  *param_1 = 0x192fe8;
  return;
}



/* 801261b8 */
/* unresolved. Purpose unresolved */


void loader_entry_801261b8(undefined4 *param_1,undefined4 param_2)

{
  uint in_v0;
  
  if (1 < in_v0) {
    (*(code *)PTR_printf_80192f24)(s_ClearOTagR__08x__d_____80122a70,param_1,param_2);
    return;
  }
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x2c))(param_1,param_2);
  DAT_80192fe8 = 0x4192fd4;
  *param_1 = 0x192fe8;
  return;
}



/* 8012625c */
/* unresolved. Purpose unresolved */


void loader_entry_8012625c(int param_1)

{
  undefined uVar1;
  
  uVar1 = *(undefined *)(param_1 + 3);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x3c))(0);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x14))(param_1 + 4,uVar1);
  return;
}



/* 801262b8 */
/* unresolved. Purpose unresolved */


void loader_entry_801262b8(undefined4 param_1)

{
  if (1 < DAT_80192f2a) {
    (*(code *)PTR_printf_80192f24)(s_DrawOTag__08x_____80122a88,param_1);
    return;
  }
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 8))
            (*(undefined4 *)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x18),param_1,0,0
            );
  return;
}



/* 801262c0 */
/* unresolved. Purpose unresolved */


void loader_entry_801262c0(undefined4 param_1)

{
  uint in_v0;
  
  if (1 < in_v0) {
    (*(code *)PTR_printf_80192f24)(s_DrawOTag__08x_____80122a88,param_1);
    return;
  }
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 8))
            (*(undefined4 *)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x18),param_1,0,0
            );
  return;
}



/* 80126328 */
/* unresolved. visible returns param_1 / invokes memcpy */


uchar * loader_entry_80126328(uchar *param_1)

{
  undefined *puVar1;
  uchar *puVar2;
  
  if (1 < DAT_80192f2a) {
    puVar2 = (uchar *)(*(code *)PTR_printf_80192f24)(s_PutDrawEnv__08x_____80122a9c,param_1);
    return puVar2;
  }
  loader_entry_80126de4(param_1 + 0x1c,param_1);
  puVar1 = PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20;
  *(uint *)(param_1 + 0x1c) = *(uint *)(param_1 + 0x1c) | 0xffffff;
  (**(code **)(puVar1 + 8))(*(undefined4 *)(puVar1 + 0x18),param_1 + 0x1c,0x40,0);
  memcpy(&DAT_80192f38,param_1,0x5c);
  return param_1;
}



/* 801263e8 */
/* unresolved. invokes memcpy */


void loader_entry_801263e8(uint param_1,uchar *param_2)

{
  undefined *puVar1;
  
  if (1 < DAT_80192f2a) {
    (*(code *)PTR_printf_80192f24)(s_DrawOTagEnv__08x__08x_____80122ab4,param_1,param_2);
    return;
  }
  loader_entry_80126de4(param_2 + 0x1c,param_2);
  puVar1 = PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20;
  *(uint *)(param_2 + 0x1c) = *(uint *)(param_2 + 0x1c) & 0xff000000 | param_1 & 0xffffff;
  (**(code **)(puVar1 + 8))(*(undefined4 *)(puVar1 + 0x18),param_2 + 0x1c,0x40,0);
  memcpy(&DAT_80192f38,param_2,0x5c);
  return;
}



/* 801264c0 */
/* unresolved. visible returns param_1 / invokes memcpy / body: memcpy(param_1,&DAT_80192f38,0x5c); return param_1; */


uchar * loader_entry_801264c0(uchar *param_1)

{
  memcpy(param_1,&DAT_80192f38,0x5c);
  return param_1;
}



/* 801264f4 */
/* unresolved. visible returns param_1 / invokes memcpy */


ushort * loader_entry_801264f4(ushort *param_1)

{
  ushort uVar1;
  bool bVar2;
  char cVar3;
  ushort *puVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  uint uVar12;
  
  uVar11 = 0x8000000;
  if (1 < DAT_80192f2a) {
    puVar4 = (ushort *)(*(code *)PTR_printf_80192f24)(s_PutDispEnv__08x_____80122ad0,param_1);
    return puVar4;
  }
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x10))
            ((param_1[1] & 0x3ff) << 10 | *param_1 & 0x3ff | 0x5000000);
  if ((((DAT_80192fa4 != *(int *)(param_1 + 8)) || (DAT_80192f94 != *param_1)) ||
      (DAT_80192f96 != param_1[1])) ||
     ((DAT_80192f98 != param_1[2] || (DAT_80192f9a != param_1[3])))) {
    cVar3 = loader_return_dat_801946a8_8012d4bc();
    *(char *)(param_1 + 9) = cVar3;
    if (cVar3 == '\x01') {
      uVar11 = 0x8000008;
    }
    if (*(char *)((int)param_1 + 0x11) != '\0') {
      uVar11 = uVar11 | 0x10;
    }
    if (*(char *)(param_1 + 8) != '\0') {
      uVar11 = uVar11 | 0x20;
    }
    if (DAT_80192f2b != '\0') {
      uVar11 = uVar11 | 0x80;
    }
    uVar1 = param_1[2];
    if (0x118 < (short)uVar1) {
      if ((short)uVar1 < 0x161) {
        uVar11 = uVar11 | 1;
      }
      else if ((short)uVar1 < 0x191) {
        uVar11 = uVar11 | 0x40;
      }
      else if ((short)uVar1 < 0x231) {
        uVar11 = uVar11 | 2;
      }
      else {
        uVar11 = uVar11 | 3;
      }
    }
    bVar2 = (short)param_1[3] < 0x121;
    if (*(char *)(param_1 + 9) == '\0') {
      bVar2 = (short)param_1[3] < 0x101;
    }
    if (!bVar2) {
      uVar11 = uVar11 | 0x24;
    }
    (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x10))(uVar11);
    *(undefined *)(param_1 + 9) = 8;
  }
  if (((DAT_80192f9c == param_1[4]) && (DAT_80192f9e == param_1[5])) &&
     ((DAT_80192fa0 == param_1[6] &&
      ((DAT_80192fa2 == param_1[7] && (*(char *)(param_1 + 9) != '\b')))))) goto LAB_801269bc;
  cVar3 = loader_return_dat_801946a8_8012d4bc();
  *(char *)(param_1 + 9) = cVar3;
  uVar11 = (int)(short)param_1[5] + 0x13;
  if (cVar3 == '\0') {
    uVar11 = (int)(short)param_1[5] + 0x10;
  }
  uVar12 = uVar11 + (int)(short)param_1[7];
  if ((short)param_1[7] == 0) {
    uVar12 = uVar11 + 0xf0;
  }
  uVar1 = param_1[2];
  iVar10 = 0;
  if ((((0x118 < (short)uVar1) && (iVar10 = 1, 0x160 < (short)uVar1)) &&
      (iVar10 = 2, 400 < (short)uVar1)) && (iVar10 = 4, (short)uVar1 < 0x231)) {
    iVar10 = 3;
  }
  iVar5 = ((uint)*(byte *)(param_1 + 9) * 5 + iVar10) * 4;
  iVar6 = (uint)*(ushort *)(&DAT_80192ffe + iVar5) - (uint)*(ushort *)(&DAT_80192ffc + iVar5);
  uVar8 = (uint)*(ushort *)(&DAT_80192ffc + iVar5) +
          (int)(short)param_1[4] * (uint)(byte)(&DAT_80193024)[iVar10];
  if ((short)param_1[6] != 0) {
    iVar6 = iVar6 * (short)param_1[6] >> 8;
  }
  uVar7 = uVar8 + iVar6;
  if (*(char *)(param_1 + 9) == '\0') {
    uVar9 = 500;
    if ((499 < (int)uVar8) && (uVar9 = 0xcb2, (int)uVar8 < 0xcb3)) {
      uVar9 = uVar8;
    }
    uVar8 = uVar9 + (uint)(byte)(&DAT_80193024)[iVar10] * 4;
    if (((int)uVar8 <= (int)uVar7) && (uVar8 = 0xcda, (int)uVar7 < 0xcdb)) {
      uVar8 = uVar7;
    }
    if ((int)uVar11 < 0x10) {
      uVar7 = 0x10;
    }
    else {
      uVar7 = 0x101;
      if ((int)uVar11 < 0x102) {
        uVar7 = uVar11;
      }
    }
    uVar11 = uVar7 + 2;
    bVar2 = (int)uVar12 < 0x103;
    if ((int)uVar11 <= (int)uVar12) {
      uVar11 = 0x102;
      goto LAB_80126954;
    }
  }
  else {
    uVar9 = 0x21c;
    if ((0x21b < (int)uVar8) && (uVar9 = 0xc94, (int)uVar8 < 0xc95)) {
      uVar9 = uVar8;
    }
    uVar8 = uVar9 + (uint)(byte)(&DAT_80193024)[iVar10] * 4;
    if (((int)uVar8 <= (int)uVar7) && (uVar8 = 0xcbc, (int)uVar7 < 0xcbd)) {
      uVar8 = uVar7;
    }
    if ((int)uVar11 < 0x13) {
      uVar7 = 0x13;
    }
    else {
      uVar7 = 0x12f;
      if ((int)uVar11 < 0x130) {
        uVar7 = uVar11;
      }
    }
    bVar2 = (int)uVar12 < 0x132;
    uVar11 = uVar7 + 2;
    if ((int)(uVar7 + 2) <= (int)uVar12) {
      uVar11 = 0x131;
LAB_80126954:
      if (bVar2) {
        uVar11 = uVar12;
      }
    }
  }
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x10))
            ((uVar8 & 0xfff) << 0xc | uVar9 & 0xfff | 0x6000000);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x10))
            ((uVar11 & 0x3ff) << 10 | uVar7 & 0x3ff | 0x7000000);
LAB_801269bc:
  memcpy((uchar *)&DAT_80192f94,(uchar *)param_1,0x14);
  return param_1;
}



/* 801269ec */
/* unresolved. visible returns param_1 / invokes memcpy / body: memcpy(param_1,(uchar *)&DAT_80192f94,0x14); return param_1; */


uchar * loader_entry_801269ec(uchar *param_1)

{
  memcpy(param_1,(uchar *)&DAT_80192f94,0x14);
  return param_1;
}



/* 80126a20 */
/* unresolved. body: uint uVar1; uVar1 = (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x38))(); return uVar1 >> 0x1f; */


uint loader_entry_80126a20(void)

{
  uint uVar1;
  
  uVar1 = (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x38))();
  return uVar1 >> 0x1f;
}



/* 80126a28 */
/* unresolved. Purpose unresolved */


uint loader_entry_80126a28(void)

{
  int in_v0;
  uint uVar1;
  
  uVar1 = (**(code **)(in_v0 + 0x38))();
  return uVar1 >> 0x1f;
}



/* 80126a50 */
/* unresolved. Purpose unresolved */


void loader_entry_80126a50(int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  *(undefined *)(param_1 + 3) = 2;
  uVar1 = loader_entry_801271c0(param_2);
  *(undefined4 *)(param_1 + 4) = uVar1;
  *(undefined4 *)(param_1 + 8) = 0;
  return;
}



/* 80126a88 */
/* unresolved. Purpose unresolved */


void loader_entry_80126a88(int param_1,ushort *param_2)

{
  undefined4 uVar1;
  
  *(undefined *)(param_1 + 3) = 2;
  uVar1 = loader_entry_80127074((int)(short)*param_2,(int)(short)param_2[1]);
  *(undefined4 *)(param_1 + 4) = uVar1;
  uVar1 = loader_entry_8012710c((int)(((uint)*param_2 + (uint)param_2[2] + -1) * 0x10000) >> 0x10,
                       (int)(((uint)param_2[1] + (uint)param_2[3] + -1) * 0x10000) >> 0x10);
  *(undefined4 *)(param_1 + 8) = uVar1;
  return;
}



/* 80126b08 */
/* unresolved. Purpose unresolved */


void loader_entry_80126b08(int param_1,short *param_2)

{
  undefined4 uVar1;
  
  *(undefined *)(param_1 + 3) = 2;
  uVar1 = loader_pack_gpu_draw_offset_801271a4((int)*param_2,(int)param_2[1]);
  *(undefined4 *)(param_1 + 4) = uVar1;
  *(undefined4 *)(param_1 + 8) = 0;
  return;
}



/* 80126b48 */
/* unresolved. Purpose unresolved */


void loader_entry_80126b48(int param_1,int param_2,int param_3)

{
  uint uVar1;
  
  *(undefined *)(param_1 + 3) = 2;
  uVar1 = 0xe6000000;
  if (param_2 != 0) {
    uVar1 = 0xe6000002;
  }
  *(uint *)(param_1 + 4) = uVar1 | param_3 != 0;
  *(undefined4 *)(param_1 + 8) = 0;
  return;
}



/* 80126b70 */
/* unresolved. Purpose unresolved */


void loader_entry_80126b70(int param_1,int param_2)

{
  undefined4 uVar1;
  
  *(undefined *)(param_1 + 3) = 2;
  if (param_2 == 0) {
    uVar1 = 0xe6000000;
  }
  else {
    uVar1 = 0xe6000001;
  }
  *(undefined4 *)(param_1 + 4) = uVar1;
  *(undefined4 *)(param_1 + 8) = 0;
  return;
}



/* 80126b98 */
/* unresolved. Purpose unresolved */


void loader_entry_80126b98(int param_1,undefined4 param_2,undefined4 param_3,undefined2 param_4,
                 undefined4 param_5)

{
  undefined4 uVar1;
  
  *(undefined *)(param_1 + 3) = 2;
  uVar1 = loader_entry_80127054(param_2,param_3,param_4);
  *(undefined4 *)(param_1 + 4) = uVar1;
  uVar1 = loader_entry_801271c0(param_5);
  *(undefined4 *)(param_1 + 8) = uVar1;
  return;
}



/* 80126bec */
/* unresolved. Purpose unresolved */


void loader_entry_80126bec(int param_1,ushort *param_2)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined4 uVar4;
  char cVar5;
  undefined4 local_18;
  undefined4 local_14;
  
  uVar4 = loader_entry_80127074((int)(short)*param_2,(int)(short)param_2[1]);
  *(undefined4 *)(param_1 + 4) = uVar4;
  uVar4 = loader_entry_8012710c((int)(((uint)param_2[2] + (uint)*param_2 + -1) * 0x10000) >> 0x10,
                       (int)(((uint)param_2[1] + (uint)param_2[3] + -1) * 0x10000) >> 0x10);
  *(undefined4 *)(param_1 + 8) = uVar4;
  uVar4 = loader_pack_gpu_draw_offset_801271a4((int)(short)param_2[4],(int)(short)param_2[5]);
  *(undefined4 *)(param_1 + 0xc) = uVar4;
  uVar4 = loader_entry_80127054(*(undefined *)((int)param_2 + 0x17),*(undefined *)(param_2 + 0xb),param_2[10]
                      );
  *(undefined4 *)(param_1 + 0x10) = uVar4;
  uVar4 = loader_entry_801271c0(param_2 + 6);
  *(undefined4 *)(param_1 + 0x14) = uVar4;
  *(undefined4 *)(param_1 + 0x18) = 0xe6000000;
  cVar5 = '\a';
  if (*(char *)(param_2 + 0xc) != '\0') {
    uVar3 = param_2[2];
    uVar1 = param_2[3];
    uVar2 = 0;
    if ((-1 < (short)uVar3) && (uVar2 = DAT_80192f2c - 1, (int)(short)uVar3 <= DAT_80192f2c + -1)) {
      uVar2 = uVar3;
    }
    if ((short)uVar1 < 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = DAT_80192f2e - 1;
      if ((int)(short)uVar1 <= DAT_80192f2e + -1) {
        uVar3 = uVar1;
      }
    }
    cVar5 = '\n';
    local_14 = CONCAT22(uVar3,uVar2);
    local_18 = CONCAT22(param_2[1] - param_2[5],*param_2 - param_2[4]);
    *(uint *)(param_1 + 0x1c) =
         (uint)*(byte *)((int)param_2 + 0x1b) << 0x10 |
         (uint)*(byte *)(param_2 + 0xd) << 8 | 0x60000000 | (uint)*(byte *)((int)param_2 + 0x19);
    *(undefined4 *)(param_1 + 0x20) = local_18;
    *(undefined4 *)(param_1 + 0x24) = local_14;
  }
  *(char *)(param_1 + 3) = cVar5 + -1;
  return;
}



/* 80126de4 */
/* unresolved. Purpose unresolved */


void loader_entry_80126de4(int param_1,undefined4 *param_2)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined4 uVar4;
  char cVar5;
  undefined4 local_18;
  undefined4 local_14;
  
  uVar4 = loader_entry_80127074((int)(short)*(ushort *)param_2,(int)(short)*(ushort *)((int)param_2 + 2));
  *(undefined4 *)(param_1 + 4) = uVar4;
  uVar4 = loader_entry_8012710c((int)(((uint)*(ushort *)(param_2 + 1) + (uint)*(ushort *)param_2 + -1) *
                            0x10000) >> 0x10,
                       (int)(((uint)*(ushort *)((int)param_2 + 2) +
                              (uint)*(ushort *)((int)param_2 + 6) + -1) * 0x10000) >> 0x10);
  *(undefined4 *)(param_1 + 8) = uVar4;
  uVar4 = loader_pack_gpu_draw_offset_801271a4((int)(short)*(ushort *)(param_2 + 2),
                       (int)(short)*(ushort *)((int)param_2 + 10));
  *(undefined4 *)(param_1 + 0xc) = uVar4;
  uVar4 = loader_entry_80127054(*(undefined *)((int)param_2 + 0x17),*(undefined *)((int)param_2 + 0x16),
                       *(ushort *)(param_2 + 5));
  *(undefined4 *)(param_1 + 0x10) = uVar4;
  uVar4 = loader_entry_801271c0(param_2 + 3);
  *(undefined4 *)(param_1 + 0x14) = uVar4;
  *(undefined4 *)(param_1 + 0x18) = 0xe6000000;
  cVar5 = '\a';
  if (*(char *)(param_2 + 6) != '\0') {
    uVar4 = *param_2;
    uVar3 = *(ushort *)(param_2 + 1);
    uVar1 = *(ushort *)((int)param_2 + 6);
    uVar2 = 0;
    if ((-1 < (short)uVar3) && (uVar2 = DAT_80192f2c - 1, (int)(short)uVar3 <= DAT_80192f2c + -1)) {
      uVar2 = uVar3;
    }
    if ((short)uVar1 < 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = DAT_80192f2e - 1;
      if ((int)(short)uVar1 <= DAT_80192f2e + -1) {
        uVar3 = uVar1;
      }
    }
    local_14 = CONCAT22(uVar3,uVar2);
    if (((*(ushort *)param_2 & 0x3f) == 0) && ((uVar2 & 0x3f) == 0)) {
      cVar5 = '\n';
      *(uint *)(param_1 + 0x1c) =
           (uint)*(byte *)((int)param_2 + 0x1b) << 0x10 |
           (uint)*(byte *)((int)param_2 + 0x1a) << 8 | 0x2000000 |
           (uint)*(byte *)((int)param_2 + 0x19);
      *(undefined4 *)(param_1 + 0x20) = uVar4;
      *(undefined4 *)(param_1 + 0x24) = local_14;
    }
    else {
      cVar5 = '\n';
      local_18 = CONCAT22(*(ushort *)((int)param_2 + 2) - *(ushort *)((int)param_2 + 10),
                          *(ushort *)param_2 - *(ushort *)(param_2 + 2));
      *(uint *)(param_1 + 0x1c) =
           (uint)*(byte *)((int)param_2 + 0x1b) << 0x10 |
           (uint)*(byte *)((int)param_2 + 0x1a) << 8 | 0x60000000 |
           (uint)*(byte *)((int)param_2 + 0x19);
      *(undefined4 *)(param_1 + 0x20) = local_18;
      *(undefined4 *)(param_1 + 0x24) = local_14;
    }
  }
  *(char *)(param_1 + 3) = cVar5 + -1;
  return;
}



/* 80127054 */
/* unresolved. Purpose unresolved */


uint loader_entry_80127054(int param_1,int param_2,uint param_3)

{
  uint uVar1;
  
  uVar1 = 0xe1000000;
  if (param_2 != 0) {
    uVar1 = 0xe1000200;
  }
  param_3 = param_3 & 0x9ff;
  if (param_1 != 0) {
    param_3 = param_3 | 0x400;
  }
  return uVar1 | param_3;
}



/* 80127074 */
/* unresolved. Purpose unresolved */


uint loader_entry_80127074(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = 0;
  if ((-1 < (short)param_1) &&
     (uVar1 = DAT_80192f2c - 1, (int)(short)param_1 <= (short)DAT_80192f2c + -1)) {
    uVar1 = param_1;
  }
  if ((short)param_2 < 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = param_2 & 0x3ff;
    if ((int)(short)param_2 <= (short)DAT_80192f2e + -1) goto LAB_801270f4;
    uVar2 = DAT_80192f2e - 1;
  }
  uVar2 = uVar2 & 0x3ff;
LAB_801270f4:
  return uVar2 << 10 | uVar1 & 0x3ff | 0xe3000000;
}



/* 8012710c */
/* unresolved. Purpose unresolved */


uint loader_entry_8012710c(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = 0;
  if ((-1 < (short)param_1) &&
     (uVar1 = DAT_80192f2c - 1, (int)(short)param_1 <= (short)DAT_80192f2c + -1)) {
    uVar1 = param_1;
  }
  if ((short)param_2 < 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = param_2 & 0x3ff;
    if ((int)(short)param_2 <= (short)DAT_80192f2e + -1) goto LAB_8012718c;
    uVar2 = DAT_80192f2e - 1;
  }
  uVar2 = uVar2 & 0x3ff;
LAB_8012718c:
  return uVar2 << 10 | uVar1 & 0x3ff | 0xe4000000;
}



/* 801271a4 */
/* reviewed. Packs two signed 11-bit drawing offsets into the GP0 E5h command word. */


uint loader_pack_gpu_draw_offset_801271a4(uint param_1,uint param_2)

{
  return (param_2 & 0x7ff) << 0xb | param_1 & 0x7ff | 0xe5000000;
}



/* 801271c0 */
/* unresolved. Purpose unresolved */


uint loader_entry_801271c0(byte *param_1)

{
  uint uVar1;
  
  if (param_1 == (byte *)0x0) {
    uVar1 = 0;
  }
  else {
    uVar1 = (uint)(param_1[2] >> 3) << 0xf | (uint)(*param_1 >> 3) << 10 | 0xe2000000 |
            ((int)(-(int)*(short *)(param_1 + 6) & 0xffU) >> 3) << 5 |
            (int)(-(int)*(short *)(param_1 + 4) & 0xffU) >> 3;
  }
  return uVar1;
}



/* 801271c4 */
/* listing expression. visible returns 0 / body: return 0; */


undefined4 loader_return_0_801271c4(void)

{
  return 0;
}



/* 80127240 */
/* unresolved. body: return *DAT_80193030; */


undefined4 loader_entry_80127240(void)

{
  return *DAT_80193030;
}



/* 80127258 */
/* unresolved. loop / visible returns param_2, -1 */


int loader_entry_80127258(int param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  
  *DAT_8019304c = *DAT_8019304c | 0x8000000;
  *DAT_80193048 = 0;
  *DAT_80193040 = param_1 + param_2 * 4 + -4;
  *DAT_80193044 = param_2;
  *DAT_80193048 = 0x11000002;
  loader_entry_801282d4();
  uVar1 = *DAT_80193048;
  while( true ) {
    if ((uVar1 & 0x1000000) == 0) {
      return param_2;
    }
    iVar2 = loader_entry_80128308();
    if (iVar2 != 0) break;
    uVar1 = *DAT_80193048;
  }
  return -1;
}



/* 80127338 */
/* unresolved. visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 loader_entry_80127338(undefined4 *param_1,uint param_2)

{
  ushort uVar1;
  
  if ((short)*(ushort *)(param_1 + 1) < 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = DAT_80192f2c - 1;
    if ((int)(short)*(ushort *)(param_1 + 1) <= DAT_80192f2c + -1) {
      uVar1 = *(ushort *)(param_1 + 1);
    }
  }
  *(ushort *)(param_1 + 1) = uVar1;
  if ((short)*(ushort *)((int)param_1 + 6) < 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = DAT_80192f2e - 1;
    if ((int)(short)*(ushort *)((int)param_1 + 6) <= DAT_80192f2e + -1) {
      uVar1 = *(ushort *)((int)param_1 + 6);
    }
  }
  *(ushort *)((int)param_1 + 6) = uVar1;
  if (((*(ushort *)param_1 & 0x3f) == 0) && ((*(ushort *)(param_1 + 1) & 0x3f) == 0)) {
    _DAT_801c9d00 = 0x5ffffff;
    _DAT_801c9d04 = 0xe6000000;
    _DAT_801c9d0c = param_2 & 0xffffff | 0x2000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    _DAT_801c9d08 = *DAT_80193030 & 0x7ff | (param_2 >> 0x1f) << 10 | 0xe1000000;
    _DAT_801c9d10 = *param_1;
    _DAT_801c9d14 = param_1[1];
  }
  else {
    _DAT_801c9d00 = 0x81c9d28;
    _DAT_801c9d18 = param_2 & 0xffffff | 0x60000000;
    _DAT_801c9d10 = 0xe6000000;
    _DAT_801c9d04 = 0xe3000000;
    _DAT_801c9d08 = 0xe4ffffff;
    _DAT_801c9d0c = 0xe5000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    _DAT_801c9d14 = *DAT_80193030 & 0x7ff | (param_2 >> 0x1f) << 10 | 0xe1000000;
    _DAT_801c9d1c = *param_1;
    _DAT_801c9d20 = param_1[1];
    _DAT_801c9d28 = 0x3ffffff;
    _DAT_801c9d2c = loader_entry_80127ae4(3);
    _DAT_801c9d2c = _DAT_801c9d2c | 0xe3000000;
    _DAT_801c9d30 = loader_entry_80127ae4(4);
    _DAT_801c9d30 = _DAT_801c9d30 | 0xe4000000;
    _DAT_801c9d34 = loader_entry_80127ae4(5);
    _DAT_801c9d34 = _DAT_801c9d34 | 0xe5000000;
  }
  loader_entry_80127a9c(&DAT_801c9d00);
  return 0;
}



/* 80127568 */
/* unresolved. loop / visible returns 0xffffffff */


/* WARNING: Removing unreachable block (ram,0x801276d4) */

undefined4 loader_entry_80127568(undefined4 *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  short sVar5;
  short sVar6;
  int iVar7;
  
  loader_entry_801282d4();
  if (*(short *)(param_1 + 1) < 0) {
    sVar5 = 0;
  }
  else {
    sVar5 = *(short *)(param_1 + 1);
    if (DAT_80192f2c < *(short *)(param_1 + 1)) {
      sVar5 = DAT_80192f2c;
    }
  }
  sVar6 = *(short *)((int)param_1 + 6);
  *(short *)(param_1 + 1) = sVar5;
  if (*(short *)((int)param_1 + 6) < 0) {
    sVar5 = 0;
  }
  else {
    sVar5 = DAT_80192f2e;
    if (*(short *)((int)param_1 + 6) <= DAT_80192f2e) goto LAB_80127610;
  }
  sVar6 = sVar5;
LAB_80127610:
  *(short *)((int)param_1 + 6) = sVar6;
  iVar4 = (int)*(short *)(param_1 + 1) * (int)sVar6 + 1;
  iVar7 = iVar4 - (iVar4 >> 0x1f) >> 5;
  if (iVar4 / 2 < 1) {
    uVar1 = 0xffffffff;
  }
  else {
    iVar4 = iVar4 / 2 + iVar7 * -0x10;
    uVar2 = *DAT_80193030;
    while ((uVar2 & 0x4000000) == 0) {
      iVar3 = loader_entry_80128308();
      if (iVar3 != 0) {
        return 0xffffffff;
      }
      uVar2 = *DAT_80193030;
    }
    *DAT_80193030 = 0x4000000;
    *DAT_8019302c = 0x1000000;
    *DAT_8019302c = 0xa0000000;
    *DAT_8019302c = *param_1;
    *DAT_8019302c = param_1[1];
    while (iVar4 = iVar4 + -1, iVar4 != -1) {
      uVar1 = *param_2;
      param_2 = param_2 + 1;
      *DAT_8019302c = uVar1;
    }
    if (iVar7 != 0) {
      *DAT_80193030 = 0x4000002;
      *DAT_80193034 = (int)param_2;
      *DAT_80193038 = iVar7 << 0x10 | 0x10;
      *DAT_8019303c = 0x1000201;
    }
    uVar1 = 0;
  }
  return uVar1;
}



/* 801277a4 */
/* unresolved. loop / visible returns 0xffffffff */


undefined4 loader_entry_801277a4(undefined4 *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  short sVar5;
  short sVar6;
  int iVar7;
  
  loader_entry_801282d4();
  if (*(short *)(param_1 + 1) < 0) {
    sVar5 = 0;
  }
  else {
    sVar5 = *(short *)(param_1 + 1);
    if (DAT_80192f2c < *(short *)(param_1 + 1)) {
      sVar5 = DAT_80192f2c;
    }
  }
  sVar6 = *(short *)((int)param_1 + 6);
  *(short *)(param_1 + 1) = sVar5;
  if (*(short *)((int)param_1 + 6) < 0) {
    sVar5 = 0;
  }
  else {
    sVar5 = DAT_80192f2e;
    if (*(short *)((int)param_1 + 6) <= DAT_80192f2e) goto LAB_80127844;
  }
  sVar6 = sVar5;
LAB_80127844:
  *(short *)((int)param_1 + 6) = sVar6;
  iVar4 = (int)*(short *)(param_1 + 1) * (int)sVar6 + 1;
  iVar7 = iVar4 - (iVar4 >> 0x1f) >> 5;
  if (iVar4 / 2 < 1) {
    uVar1 = 0xffffffff;
  }
  else {
    iVar4 = iVar4 / 2 + iVar7 * -0x10;
    uVar2 = *DAT_80193030;
    while ((uVar2 & 0x4000000) == 0) {
      iVar3 = loader_entry_80128308();
      if (iVar3 != 0) {
        return 0xffffffff;
      }
      uVar2 = *DAT_80193030;
    }
    *DAT_80193030 = 0x4000000;
    *DAT_8019302c = 0x1000000;
    *DAT_8019302c = 0xc0000000;
    *DAT_8019302c = *param_1;
    *DAT_8019302c = param_1[1];
    uVar2 = *DAT_80193030;
    while ((uVar2 & 0x8000000) == 0) {
      iVar3 = loader_entry_80128308();
      if (iVar3 != 0) {
        return 0xffffffff;
      }
      uVar2 = *DAT_80193030;
    }
    while (iVar4 = iVar4 + -1, iVar4 != -1) {
      *param_2 = *DAT_8019302c;
      param_2 = param_2 + 1;
    }
    if (iVar7 != 0) {
      *DAT_80193030 = 0x4000003;
      *DAT_80193034 = (int)param_2;
      *DAT_80193038 = iVar7 << 0x10 | 0x10;
      *DAT_8019303c = 0x1000200;
    }
    uVar1 = 0;
  }
  return uVar1;
}



/* 80127a24 */
/* unresolved. body: *DAT_80193030 = param_1; *(char *)((param_1 >> 0x18) + 0x801c9d48) = (char)param_1; return; */


void loader_entry_80127a24(uint param_1)

{
  *DAT_80193030 = param_1;
  *(char *)((param_1 >> 0x18) + 0x801c9d48) = (char)param_1;
  return;
}



/* 80127a48 */
/* unresolved. body: return *(undefined *)(param_1 + -0x7fe362b8); */


undefined loader_entry_80127a48(int param_1)

{
  return *(undefined *)(param_1 + -0x7fe362b8);
}



/* 80127a5c */
/* unresolved. loop / visible returns 0 */


undefined4 loader_entry_80127a5c(undefined4 *param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = param_2 + -1;
  *DAT_80193030 = 0x4000000;
  if (param_2 != 0) {
    do {
      uVar1 = *param_1;
      param_1 = param_1 + 1;
      iVar2 = iVar2 + -1;
      *DAT_8019302c = uVar1;
    } while (iVar2 != -1);
  }
  return 0;
}



/* 80127a9c */
/* unresolved. Purpose unresolved */


void loader_entry_80127a9c(undefined4 param_1)

{
  *DAT_80193030 = 0x4000002;
  *DAT_80193034 = param_1;
  *DAT_80193038 = 0;
  *DAT_8019303c = 0x1000401;
  return;
}



/* 80127ae4 */
/* unresolved. body: *DAT_80193030 = param_1 | 0x10000000; return *DAT_8019302c & 0xffffff; */


uint loader_entry_80127ae4(uint param_1)

{
  *DAT_80193030 = param_1 | 0x10000000;
  return *DAT_8019302c & 0xffffff;
}



/* 80127b14 */
/* unresolved. body: FUN_80127b38(param_1,param_2,0,param_3); return; */


void loader_entry_80127b14(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  loader_entry_80127b38(param_1,param_2,0,param_3);
  return;
}



/* 80127b38 */
/* unresolved. loop / indirect call expression / visible returns 0xffffffff / invokes DMACallback, SetIntrMask */


uint loader_entry_80127b38(code *param_1,undefined4 *param_2,int param_3,undefined4 param_4)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  
  loader_entry_801282d4();
  while( true ) {
    if ((DAT_80193050 + 1 & 0x3f) != DAT_80193054) {
      DAT_80193058 = SetIntrMask(0);
      DAT_80192f30 = 1;
      if ((DAT_80192f29 == '\0') ||
         (((DAT_80193050 == DAT_80193054 && ((*DAT_8019303c & 0x1000000) == 0)) &&
          (DAT_80192f34 == 0)))) {
        do {
        } while ((*DAT_80193030 & 0x4000000) == 0);
        (*param_1)(param_2,param_4);
        SetIntrMask(DAT_80193058);
        uVar1 = 0;
      }
      else {
        DMACallback(2,loader_entry_80127de8);
        iVar5 = 0;
        if (param_3 == 0) {
          *(undefined4 **)(DAT_80193050 * 0x60 + -0x7fe361ac) = param_2;
        }
        else {
          while( true ) {
            iVar2 = param_3;
            if (param_3 < 0) {
              iVar2 = param_3 + 3;
            }
            iVar3 = iVar5 * 4;
            if (iVar2 >> 2 <= iVar5) break;
            uVar4 = *param_2;
            param_2 = param_2 + 1;
            iVar5 = iVar5 + 1;
            *(undefined4 *)(iVar3 + DAT_80193050 * 0x60 + -0x7fe361a4) = uVar4;
          }
          *(uint *)(DAT_80193050 * 0x60 + -0x7fe361ac) = DAT_80193050 * 0x60 + -0x7fe361a4;
        }
        *(undefined4 *)(DAT_80193050 * 0x60 + -0x7fe361a8) = param_4;
        *(code **)(DAT_80193050 * 0x60 + -0x7fe361b0) = param_1;
        DAT_80193050 = DAT_80193050 + 1 & 0x3f;
        SetIntrMask(DAT_80193058);
        loader_entry_80127de8();
        uVar1 = DAT_80193050 - DAT_80193054 & 0x3f;
      }
      return uVar1;
    }
    iVar5 = loader_entry_80128308();
    if (iVar5 != 0) break;
    loader_entry_80127de8();
  }
  return 0xffffffff;
}



/* 80127de8 */
/* unresolved. loop / indirect call expression / invokes DMACallback, SetIntrMask */


uint loader_entry_80127de8(void)

{
  uint uVar1;
  
  uVar1 = 1;
  if ((*DAT_8019303c & 0x1000000) == 0) {
    DAT_8019305c = SetIntrMask(0);
    if (DAT_80193050 != DAT_80193054) {
      uVar1 = *DAT_8019303c;
      while ((uVar1 & 0x1000000) == 0) {
        if (((DAT_80193054 + 1 & 0x3f) == DAT_80193050) && (DAT_80192f34 == (code *)0x0)) {
          DMACallback(2,0);
        }
        uVar1 = *DAT_80193030;
        while ((uVar1 & 0x4000000) == 0) {
          uVar1 = *DAT_80193030;
        }
        (**(code **)(DAT_80193054 * 0x60 + -0x7fe361b0))
                  (*(undefined4 *)(DAT_80193054 * 0x60 + -0x7fe361ac),
                   *(undefined4 *)(DAT_80193054 * 0x60 + -0x7fe361a8));
        DAT_80193054 = DAT_80193054 + 1 & 0x3f;
        if (DAT_80193050 == DAT_80193054) break;
        uVar1 = *DAT_8019303c;
      }
    }
    SetIntrMask(DAT_8019305c);
    if ((((DAT_80193050 == DAT_80193054) && ((*DAT_8019303c & 0x1000000) == 0)) &&
        (DAT_80192f30 != 0)) && (DAT_80192f34 != (code *)0x0)) {
      DAT_80192f30 = 0;
      (*DAT_80192f34)();
    }
    uVar1 = DAT_80193050 - DAT_80193054 & 0x3f;
  }
  return uVar1;
}



/* 80127df0 */
/* unresolved. loop / indirect call expression / invokes DMACallback, SetIntrMask */


uint loader_entry_80127df0(void)

{
  uint *in_v0;
  uint uVar1;
  
  uVar1 = 1;
  if ((*in_v0 & 0x1000000) == 0) {
    DAT_8019305c = SetIntrMask(0);
    if (DAT_80193050 != DAT_80193054) {
      uVar1 = *DAT_8019303c;
      while ((uVar1 & 0x1000000) == 0) {
        if (((DAT_80193054 + 1 & 0x3f) == DAT_80193050) && (DAT_80192f34 == (code *)0x0)) {
          DMACallback(2,0);
        }
        uVar1 = *DAT_80193030;
        while ((uVar1 & 0x4000000) == 0) {
          uVar1 = *DAT_80193030;
        }
        (**(code **)(DAT_80193054 * 0x60 + -0x7fe361b0))
                  (*(undefined4 *)(DAT_80193054 * 0x60 + -0x7fe361ac),
                   *(undefined4 *)(DAT_80193054 * 0x60 + -0x7fe361a8));
        DAT_80193054 = DAT_80193054 + 1 & 0x3f;
        if (DAT_80193050 == DAT_80193054) break;
        uVar1 = *DAT_8019303c;
      }
    }
    SetIntrMask(DAT_8019305c);
    if ((((DAT_80193050 == DAT_80193054) && ((*DAT_8019303c & 0x1000000) == 0)) &&
        (DAT_80192f30 != 0)) && (DAT_80192f34 != (code *)0x0)) {
      DAT_80192f30 = 0;
      (*DAT_80192f34)();
    }
    uVar1 = DAT_80193050 - DAT_80193054 & 0x3f;
  }
  return uVar1;
}


