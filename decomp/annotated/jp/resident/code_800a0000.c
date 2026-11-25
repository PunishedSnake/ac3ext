/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800a0120 */
/* existing catalogue symbol. loop / visible returns 0 / invokes S_SRMP_OBJ_31C, S_SRMP_OBJ_400, S_SRMP_OBJ_424, SpuClearReverbWorkArea, _spu_FsetRXX, _spu_setReverbAttr */


undefined4 S_SRMP_OBJ_158(void)

{
  undefined uVar1;
  ushort uVar2;
  undefined4 uVar3;
  undefined *puVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  int unaff_s2;
  uint unaff_s3;
  int unaff_s4;
  int unaff_s5;
  int unaff_s6;
  uint unaff_s7;
  int unaff_s8;
  uint in_stack_00000010;
  short sStack00000014;
  short sStack00000016;
  undefined4 in_stack_00000020;
  short sStack00000028;
  short sStack0000002a;
  short sStack0000002c;
  short sStack0000002e;
  short sStack00000034;
  short sStack00000036;
  short sStack00000048;
  short sStack0000004a;
  short sStack0000004c;
  short sStack0000004e;
  int in_stack_00000058;
  
  iVar6 = DAT_800b47c4;
  DAT_800b4774 = 0;
  DAT_800b4770 = 0;
  if ((((unaff_s5 != 0) || ((unaff_s3 & 8) != 0)) && (DAT_800b4768 < 9)) && (6 < DAT_800b4768)) {
    unaff_s6 = 1;
    if (unaff_s4 == 0) {
      puVar7 = &stack0x00000010;
      iVar5 = 0x43;
      puVar4 = &DAT_800b4d84 + DAT_800b4768 * 0x44;
      do {
        uVar1 = *puVar4;
        puVar4 = puVar4 + 1;
        iVar5 = iVar5 + -1;
        *(undefined *)puVar7 = uVar1;
        puVar7 = (undefined4 *)((int)puVar7 + 1);
      } while (iVar5 != -1);
      in_stack_00000010 = 0xc011c00;
    }
    DAT_800b4770 = *(int *)(unaff_s2 + 0xc);
    sStack00000028 = (short)((DAT_800b4770 * 0x2000) / 0x7f) - sStack00000014;
    sStack00000048 = (short)((DAT_800b4770 * 0x1000) / 0x7f);
    sStack0000002a = sStack00000048 - sStack00000016;
    sStack00000034 = sStack00000036 + sStack00000048;
    sStack0000002c = sStack0000002e + sStack00000048;
    sStack0000004a = sStack0000004e + sStack00000048;
    sStack00000048 = sStack0000004c + sStack00000048;
  }
  if (((unaff_s5 != 0) || ((unaff_s3 & 0x10) != 0)) && ((DAT_800b4768 < 9 && (6 < DAT_800b4768)))) {
    unaff_s8 = 1;
    if (unaff_s4 == 0) {
      puVar7 = &stack0x00000010;
      if (unaff_s6 == 0) {
        iVar6 = 0x43;
        puVar4 = &DAT_800b4d84 + DAT_800b4768 * 0x44;
        do {
          uVar1 = *puVar4;
          puVar4 = puVar4 + 1;
          iVar6 = iVar6 + -1;
          *(undefined *)puVar7 = uVar1;
          puVar7 = (undefined4 *)((int)puVar7 + 1);
        } while (iVar6 != -1);
        uVar3 = S_SRMP_OBJ_31C();
        return uVar3;
      }
      in_stack_00000010 = in_stack_00000010 | 0x80;
    }
    DAT_800b4774 = *(int *)(unaff_s2 + 0x10);
    in_stack_00000020._2_2_ = (undefined2)((DAT_800b4774 * 0x8100) / 0x7f);
  }
  if (unaff_s4 == 0) {
    if ((unaff_s5 != 0) || ((unaff_s3 & 2) != 0)) {
      *(undefined2 *)(DAT_800b47c4 + 0x184) = *(undefined2 *)(unaff_s2 + 8);
      DAT_800b476c = *(undefined2 *)(unaff_s2 + 8);
    }
    if ((unaff_s5 != 0) || ((unaff_s3 & 4) != 0)) {
      *(undefined2 *)(DAT_800b47c4 + 0x186) = *(undefined2 *)(unaff_s2 + 10);
      DAT_800b476e = *(undefined2 *)(unaff_s2 + 10);
      uVar3 = S_SRMP_OBJ_424();
      return uVar3;
    }
  }
  else {
    uVar2 = *(ushort *)(DAT_800b47c4 + 0x1aa) >> 7;
    unaff_s7 = uVar2 & 1;
    if ((uVar2 & 1) != 0) {
      *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) & 0xff7f;
      uVar3 = S_SRMP_OBJ_400();
      return uVar3;
    }
    *(undefined2 *)(DAT_800b47c4 + 0x184) = 0;
    *(undefined2 *)(iVar6 + 0x186) = 0;
    DAT_800b476c = 0;
    DAT_800b476e = 0;
  }
  if (((unaff_s4 != 0) || (unaff_s6 != 0)) || (unaff_s8 != 0)) {
    _spu_setReverbAttr(&stack0x00000010);
  }
  if (in_stack_00000058 != 0) {
    SpuClearReverbWorkArea(DAT_800b4768);
  }
  if ((unaff_s4 != 0) && (_spu_FsetRXX(0xd1,DAT_800b4760,0), unaff_s7 != 0)) {
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 0x80;
  }
  return 0;
}



/* 800a0130 */
/* existing catalogue symbol. loop / visible returns 0 / invokes S_SRMP_OBJ_31C, S_SRMP_OBJ_400, S_SRMP_OBJ_424, SpuClearReverbWorkArea, _spu_FsetRXX, _spu_setReverbAttr */


undefined4 S_SRMP_OBJ_168(void)

{
  undefined uVar1;
  ushort uVar2;
  undefined4 uVar3;
  undefined *puVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  int unaff_s2;
  uint unaff_s3;
  int unaff_s4;
  int unaff_s5;
  int unaff_s6;
  uint unaff_s7;
  int unaff_s8;
  uint param_5;
  short param_6;
  short param_11;
  undefined4 param_9;
  short param_12;
  short param_13;
  short param_14;
  short param_15;
  short param_16;
  short param_17;
  short param_18;
  short param_19;
  short param_20;
  short param_21;
  int in_stack_00000058;
  
  iVar6 = DAT_800b47c4;
  if ((((unaff_s5 != 0) || ((unaff_s3 & 8) != 0)) && (DAT_800b4768 < 9)) && (6 < DAT_800b4768)) {
    unaff_s6 = 1;
    if (unaff_s4 == 0) {
      puVar7 = &stack0x00000010;
      iVar5 = 0x43;
      puVar4 = &DAT_800b4d84 + DAT_800b4768 * 0x44;
      do {
        uVar1 = *puVar4;
        puVar4 = puVar4 + 1;
        iVar5 = iVar5 + -1;
        *(undefined *)puVar7 = uVar1;
        puVar7 = (undefined4 *)((int)puVar7 + 1);
      } while (iVar5 != -1);
      param_5 = 0xc011c00;
    }
    DAT_800b4770 = *(int *)(unaff_s2 + 0xc);
    param_12 = (short)((DAT_800b4770 * 0x2000) / 0x7f) - param_6;
    param_18 = (short)((DAT_800b4770 * 0x1000) / 0x7f);
    param_13 = param_18 - param_11;
    param_16 = param_17 + param_18;
    param_14 = param_15 + param_18;
    param_19 = param_21 + param_18;
    param_18 = param_20 + param_18;
  }
  if (((unaff_s5 != 0) || ((unaff_s3 & 0x10) != 0)) && ((DAT_800b4768 < 9 && (6 < DAT_800b4768)))) {
    unaff_s8 = 1;
    if (unaff_s4 == 0) {
      puVar7 = &stack0x00000010;
      if (unaff_s6 == 0) {
        iVar6 = 0x43;
        puVar4 = &DAT_800b4d84 + DAT_800b4768 * 0x44;
        do {
          uVar1 = *puVar4;
          puVar4 = puVar4 + 1;
          iVar6 = iVar6 + -1;
          *(undefined *)puVar7 = uVar1;
          puVar7 = (undefined4 *)((int)puVar7 + 1);
        } while (iVar6 != -1);
        uVar3 = S_SRMP_OBJ_31C();
        return uVar3;
      }
      param_5 = param_5 | 0x80;
    }
    DAT_800b4774 = *(int *)(unaff_s2 + 0x10);
    param_9._2_2_ = (undefined2)((DAT_800b4774 * 0x8100) / 0x7f);
  }
  if (unaff_s4 == 0) {
    if ((unaff_s5 != 0) || ((unaff_s3 & 2) != 0)) {
      *(undefined2 *)(DAT_800b47c4 + 0x184) = *(undefined2 *)(unaff_s2 + 8);
      DAT_800b476c = *(undefined2 *)(unaff_s2 + 8);
    }
    if ((unaff_s5 != 0) || ((unaff_s3 & 4) != 0)) {
      *(undefined2 *)(DAT_800b47c4 + 0x186) = *(undefined2 *)(unaff_s2 + 10);
      DAT_800b476e = *(undefined2 *)(unaff_s2 + 10);
      uVar3 = S_SRMP_OBJ_424();
      return uVar3;
    }
  }
  else {
    uVar2 = *(ushort *)(DAT_800b47c4 + 0x1aa) >> 7;
    unaff_s7 = uVar2 & 1;
    if ((uVar2 & 1) != 0) {
      *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) & 0xff7f;
      uVar3 = S_SRMP_OBJ_400();
      return uVar3;
    }
    *(undefined2 *)(DAT_800b47c4 + 0x184) = 0;
    *(undefined2 *)(iVar6 + 0x186) = 0;
    DAT_800b476c = 0;
    DAT_800b476e = 0;
  }
  if (((unaff_s4 != 0) || (unaff_s6 != 0)) || (unaff_s8 != 0)) {
    _spu_setReverbAttr(&stack0x00000010);
  }
  if (in_stack_00000058 != 0) {
    SpuClearReverbWorkArea(DAT_800b4768);
  }
  if ((unaff_s4 != 0) && (_spu_FsetRXX(0xd1,DAT_800b4760,0), unaff_s7 != 0)) {
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 0x80;
  }
  return 0;
}



/* 800a02e4 */
/* existing catalogue symbol. visible returns 0 / invokes S_SRMP_OBJ_400, S_SRMP_OBJ_424, SpuClearReverbWorkArea, _spu_FsetRXX, _spu_setReverbAttr */


undefined4 S_SRMP_OBJ_31C(void)

{
  ushort uVar1;
  int iVar2;
  undefined4 uVar3;
  int unaff_s2;
  uint unaff_s3;
  int unaff_s4;
  int unaff_s5;
  int unaff_s6;
  uint unaff_s7;
  int unaff_s8;
  undefined2 param_11;
  int in_stack_00000058;
  
  iVar2 = DAT_800b47c4;
  DAT_800b4774 = *(int *)(unaff_s2 + 0x10);
  param_11 = (undefined2)((DAT_800b4774 * 0x8100) / 0x7f);
  if (unaff_s4 == 0) {
    if ((unaff_s5 != 0) || ((unaff_s3 & 2) != 0)) {
      *(undefined2 *)(DAT_800b47c4 + 0x184) = *(undefined2 *)(unaff_s2 + 8);
      DAT_800b476c = *(undefined2 *)(unaff_s2 + 8);
    }
    if ((unaff_s5 != 0) || ((unaff_s3 & 4) != 0)) {
      *(undefined2 *)(DAT_800b47c4 + 0x186) = *(undefined2 *)(unaff_s2 + 10);
      DAT_800b476e = *(undefined2 *)(unaff_s2 + 10);
      uVar3 = S_SRMP_OBJ_424();
      return uVar3;
    }
  }
  else {
    uVar1 = *(ushort *)(DAT_800b47c4 + 0x1aa) >> 7;
    unaff_s7 = uVar1 & 1;
    if ((uVar1 & 1) != 0) {
      *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) & 0xff7f;
      uVar3 = S_SRMP_OBJ_400();
      return uVar3;
    }
    *(undefined2 *)(DAT_800b47c4 + 0x184) = 0;
    *(undefined2 *)(iVar2 + 0x186) = 0;
    DAT_800b476c = 0;
    DAT_800b476e = 0;
  }
  if (((unaff_s4 != 0) || (unaff_s6 != 0)) || (unaff_s8 != 0)) {
    _spu_setReverbAttr(&stack0x00000010);
  }
  if (in_stack_00000058 != 0) {
    SpuClearReverbWorkArea(DAT_800b4768);
  }
  if ((unaff_s4 != 0) && (_spu_FsetRXX(0xd1,DAT_800b4760,0), unaff_s7 != 0)) {
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 0x80;
  }
  return 0;
}



/* 800a03c8 */
/* existing catalogue symbol. visible returns 0 / invokes SpuClearReverbWorkArea, _spu_FsetRXX, _spu_setReverbAttr */


undefined4 S_SRMP_OBJ_400(void)

{
  int iVar1;
  int unaff_s4;
  int unaff_s6;
  int unaff_s7;
  int unaff_s8;
  int in_stack_00000058;
  
  iVar1 = DAT_800b47c4;
  *(undefined2 *)(DAT_800b47c4 + 0x184) = 0;
  *(undefined2 *)(iVar1 + 0x186) = 0;
  DAT_800b476c = 0;
  DAT_800b476e = 0;
  if (((unaff_s4 != 0) || (unaff_s6 != 0)) || (unaff_s8 != 0)) {
    _spu_setReverbAttr(&stack0x00000010);
  }
  if (in_stack_00000058 != 0) {
    SpuClearReverbWorkArea(DAT_800b4768);
  }
  if ((unaff_s4 != 0) && (_spu_FsetRXX(0xd1,DAT_800b4760,0), unaff_s7 != 0)) {
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 0x80;
  }
  return 0;
}



/* 800a03ec */
/* existing catalogue symbol. visible returns 0 / invokes SpuClearReverbWorkArea, _spu_FsetRXX, _spu_setReverbAttr */


undefined4 S_SRMP_OBJ_424(void)

{
  int unaff_s4;
  int unaff_s6;
  int unaff_s7;
  int unaff_s8;
  int param_11;
  
  if (((unaff_s4 != 0) || (unaff_s6 != 0)) || (unaff_s8 != 0)) {
    _spu_setReverbAttr(&stack0x00000010);
  }
  if (param_11 != 0) {
    SpuClearReverbWorkArea(DAT_800b4768);
  }
  if ((unaff_s4 != 0) && (_spu_FsetRXX(0xd1,DAT_800b4760,0), unaff_s7 != 0)) {
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 0x80;
  }
  return 0;
}



/* 800a046c */
/* existing catalogue symbol. body: return; */


void S_SRMP_OBJ_4A4(void)

{
  return;
}



/* 800a04a8 */
/* existing catalogue symbol. Purpose unresolved */


void _spu_setReverbAttr(uint *param_1)

{
  bool bVar1;
  uint uVar2;
  
  uVar2 = *param_1;
  bVar1 = uVar2 == 0;
  if ((bVar1) || ((uVar2 & 1) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1c0) = *(undefined2 *)(param_1 + 1);
  }
  if ((bVar1) || ((uVar2 & 2) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1c2) = *(undefined2 *)((int)param_1 + 6);
  }
  if ((bVar1) || ((uVar2 & 4) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1c4) = *(undefined2 *)(param_1 + 2);
  }
  if ((bVar1) || ((uVar2 & 8) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1c6) = *(undefined2 *)((int)param_1 + 10);
  }
  if ((bVar1) || ((uVar2 & 0x10) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1c8) = *(undefined2 *)(param_1 + 3);
  }
  if ((bVar1) || ((uVar2 & 0x20) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1ca) = *(undefined2 *)((int)param_1 + 0xe);
  }
  if ((bVar1) || ((uVar2 & 0x40) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1cc) = *(undefined2 *)(param_1 + 4);
  }
  if ((bVar1) || ((uVar2 & 0x80) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1ce) = *(undefined2 *)((int)param_1 + 0x12);
  }
  if ((bVar1) || ((uVar2 & 0x100) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1d0) = *(undefined2 *)(param_1 + 5);
  }
  if ((bVar1) || ((uVar2 & 0x200) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1d2) = *(undefined2 *)((int)param_1 + 0x16);
  }
  if ((bVar1) || ((uVar2 & 0x400) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1d4) = *(undefined2 *)(param_1 + 6);
  }
  if ((bVar1) || ((uVar2 & 0x800) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1d6) = *(undefined2 *)((int)param_1 + 0x1a);
  }
  if ((bVar1) || ((uVar2 & 0x1000) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1d8) = *(undefined2 *)(param_1 + 7);
  }
  if ((bVar1) || ((uVar2 & 0x2000) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1da) = *(undefined2 *)((int)param_1 + 0x1e);
  }
  if ((bVar1) || ((uVar2 & 0x4000) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1dc) = *(undefined2 *)(param_1 + 8);
  }
  if ((bVar1) || ((uVar2 & 0x8000) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1de) = *(undefined2 *)((int)param_1 + 0x22);
  }
  if ((bVar1) || ((uVar2 & 0x10000) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1e0) = *(undefined2 *)(param_1 + 9);
  }
  if ((bVar1) || ((uVar2 & 0x20000) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1e2) = *(undefined2 *)((int)param_1 + 0x26);
  }
  if ((bVar1) || ((uVar2 & 0x40000) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1e4) = *(undefined2 *)(param_1 + 10);
  }
  if ((bVar1) || ((uVar2 & 0x80000) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1e6) = *(undefined2 *)((int)param_1 + 0x2a);
  }
  if ((bVar1) || ((uVar2 & 0x100000) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1e8) = *(undefined2 *)(param_1 + 0xb);
  }
  if ((bVar1) || ((uVar2 & 0x200000) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1ea) = *(undefined2 *)((int)param_1 + 0x2e);
  }
  if ((bVar1) || ((uVar2 & 0x400000) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1ec) = *(undefined2 *)(param_1 + 0xc);
  }
  if ((bVar1) || ((uVar2 & 0x800000) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1ee) = *(undefined2 *)((int)param_1 + 0x32);
  }
  if ((bVar1) || ((uVar2 & 0x1000000) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1f0) = *(undefined2 *)(param_1 + 0xd);
  }
  if ((bVar1) || ((uVar2 & 0x2000000) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1f2) = *(undefined2 *)((int)param_1 + 0x36);
  }
  if ((bVar1) || ((uVar2 & 0x4000000) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 500) = *(undefined2 *)(param_1 + 0xe);
  }
  if ((bVar1) || ((uVar2 & 0x8000000) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1f6) = *(undefined2 *)((int)param_1 + 0x3a);
  }
  if ((bVar1) || ((uVar2 & 0x10000000) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1f8) = *(undefined2 *)(param_1 + 0xf);
  }
  if ((bVar1) || ((uVar2 & 0x20000000) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1fa) = *(undefined2 *)((int)param_1 + 0x3e);
  }
  if ((bVar1) || ((uVar2 & 0x40000000) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1fc) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((bVar1) || ((int)uVar2 < 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1fe) = *(undefined2 *)((int)param_1 + 0x42);
  }
  return;
}



/* 800a0978 */
/* existing catalogue symbol. visible returns 0 */


long SpuSetReverbDepth(SpuReverbAttr *attr)

{
  uint uVar1;
  
  uVar1 = attr->mask;
  if ((uVar1 == 0) || ((uVar1 & 2) != 0)) {
    *(short *)(DAT_800b47c4 + 0x184) = (attr->depth).left;
    DAT_800b476c = (attr->depth).left;
  }
  if ((uVar1 == 0) || ((uVar1 & 4) != 0)) {
    *(short *)(DAT_800b47c4 + 0x186) = (attr->depth).right;
    DAT_800b476e = (attr->depth).right;
  }
  return 0;
}



/* 800a09f8 */
/* unresolved. invokes _SpuSetAnyVoice / body: _SpuSetAnyVoice(param_1,param_2,0xcc,0xcd); return; */


/* Possible S_SRV.OBJ/SpuSetReverbVoice */

void resident_entry_800a09f8(undefined4 param_1,undefined4 param_2)

{
  _SpuSetAnyVoice(param_1,param_2,0xcc,0xcd);
  return;
}



/* 800a0a28 */
/* existing catalogue symbol. invokes S_SAV_OBJ_130, S_SAV_OBJ_200, S_SAV_OBJ_2A4, S_SAV_OBJ_2AC, S_SAV_OBJ_2B4 */


uint _SpuSetAnyVoice(int param_1,uint param_2,int param_3,int param_4)

{
  ushort uVar1;
  uint uVar2;
  ushort *puVar3;
  ushort *puVar4;
  ushort uVar5;
  
  uVar5 = (ushort)param_2;
  uVar1 = (ushort)(param_2 >> 0x10);
  if (param_1 == 1) {
    if ((DAT_800b47b0 & 1) != 0) {
      puVar3 = (ushort *)(param_3 * 2 + -0x7ff382e8);
      puVar4 = (ushort *)(param_4 * 2 + -0x7ff382e8);
      *puVar3 = *puVar3 | uVar5;
      *puVar4 = *puVar4 | uVar1 & 0xff;
      DAT_800b477c = DAT_800b477c | 1 << (param_3 + -0xc6 >> 1 & 0x1fU);
      uVar2 = S_SAV_OBJ_130();
      return uVar2;
    }
    puVar3 = (ushort *)(param_3 * 2 + DAT_800b47c4);
    puVar4 = (ushort *)(param_4 * 2 + DAT_800b47c4);
    *puVar3 = *puVar3 | uVar5;
    *puVar4 = *puVar4 | uVar1 & 0xff;
    uVar2 = S_SAV_OBJ_2AC();
    return uVar2;
  }
  if (1 < param_1) {
    if (param_1 != 8) {
      uVar2 = S_SAV_OBJ_2B4();
      return uVar2;
    }
    if ((DAT_800b47b0 & 1) != 0) {
      *(ushort *)(param_3 * 2 + -0x7ff382e8) = uVar5;
      *(ushort *)(param_4 * 2 + -0x7ff382e8) = uVar1 & 0xff;
      DAT_800b477c = DAT_800b477c | 1 << (param_3 + -0xc6 >> 1 & 0x1fU);
      uVar2 = S_SAV_OBJ_2A4();
      return uVar2;
    }
    puVar3 = (ushort *)(param_4 * 2 + DAT_800b47c4);
    *(ushort *)(param_3 * 2 + DAT_800b47c4) = uVar5;
    *puVar3 = uVar1 & 0xff;
    return param_2 & 0xffffff;
  }
  if (param_1 != 0) {
    uVar2 = S_SAV_OBJ_2B4();
    return uVar2;
  }
  if ((DAT_800b47b0 & 1) != 0) {
    puVar3 = (ushort *)(param_3 * 2 + -0x7ff382e8);
    puVar4 = (ushort *)(param_4 * 2 + -0x7ff382e8);
    *puVar3 = *puVar3 & ~uVar5;
    *puVar4 = *puVar4 & ~(uVar1 & 0xff);
    DAT_800b477c = DAT_800b477c | 1 << (param_3 + -0xc6 >> 1 & 0x1fU);
    uVar2 = S_SAV_OBJ_200();
    return uVar2;
  }
  puVar3 = (ushort *)(param_3 * 2 + DAT_800b47c4);
  puVar4 = (ushort *)(param_4 * 2 + DAT_800b47c4);
  *puVar3 = *puVar3 & ~uVar5;
  *puVar4 = *puVar4 & ~(uVar1 & 0xff);
  uVar2 = S_SAV_OBJ_2AC();
  return uVar2;
}



/* 800a0b58 */
/* existing catalogue symbol. invokes S_SAV_OBJ_2AC / body: S_SAV_OBJ_2AC(); return; */


void S_SAV_OBJ_130(void)

{
  S_SAV_OBJ_2AC();
  return;
}



/* 800a0b68 */
/* existing catalogue symbol. invokes S_SAV_OBJ_200, S_SAV_OBJ_2AC */


void S_SAV_OBJ_140(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  ushort uVar1;
  ushort *puVar2;
  ushort *puVar3;
  undefined4 in_t0;
  int in_t3;
  
  uVar1 = (ushort)((uint)in_t0 >> 0x10);
  if ((DAT_800b47b0 & 1) != 0) {
    puVar2 = (ushort *)(param_3 * 2 + -0x7ff382e8);
    puVar3 = (ushort *)(param_4 * 2 + -0x7ff382e8);
    *puVar2 = *puVar2 & ~(ushort)in_t0;
    *puVar3 = *puVar3 & ~(uVar1 & 0xff);
    DAT_800b477c = DAT_800b477c | in_t3 << (param_3 + -0xc6 >> 1 & 0x1fU);
    S_SAV_OBJ_200();
    return;
  }
  puVar2 = (ushort *)(param_3 * 2 + DAT_800b47c4);
  puVar3 = (ushort *)(param_4 * 2 + DAT_800b47c4);
  *puVar2 = *puVar2 & ~(ushort)in_t0;
  *puVar3 = *puVar3 & ~(uVar1 & 0xff);
  S_SAV_OBJ_2AC();
  return;
}



/* 800a0c28 */
/* existing catalogue symbol. invokes S_SAV_OBJ_2AC / body: S_SAV_OBJ_2AC(); return; */


void S_SAV_OBJ_200(void)

{
  S_SAV_OBJ_2AC();
  return;
}



/* 800a0c3c */
/* existing catalogue symbol. invokes S_SAV_OBJ_2A4 */


uint S_SAV_OBJ_214(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  ushort uVar1;
  uint uVar2;
  ushort *puVar3;
  uint in_t0;
  int in_t3;
  
  uVar1 = (ushort)(in_t0 >> 0x10);
  if ((DAT_800b47b0 & 1) != 0) {
    *(short *)(param_3 * 2 + -0x7ff382e8) = (short)in_t0;
    *(ushort *)(param_4 * 2 + -0x7ff382e8) = uVar1 & 0xff;
    DAT_800b477c = DAT_800b477c | in_t3 << (param_3 + -0xc6 >> 1 & 0x1fU);
    uVar2 = S_SAV_OBJ_2A4();
    return uVar2;
  }
  puVar3 = (ushort *)(param_4 * 2 + DAT_800b47c4);
  *(short *)(param_3 * 2 + DAT_800b47c4) = (short)in_t0;
  *puVar3 = uVar1 & 0xff;
  return in_t0 & 0xffffff;
}



/* 800a0ccc */
/* existing catalogue symbol. body: uint in_v0; uint in_t0; return in_t0 & (in_v0 | 0xffff) & 0xffffff; */


uint S_SAV_OBJ_2A4(void)

{
  uint in_v0;
  uint in_t0;
  
  return in_t0 & (in_v0 | 0xffff) & 0xffffff;
}



/* 800a0cd4 */
/* existing catalogue symbol. body: uint in_t2; return in_t2 & 0xffffff; */


uint S_SAV_OBJ_2AC(void)

{
  uint in_t2;
  
  return in_t2 & 0xffffff;
}



/* 800a0cdc */
/* existing catalogue symbol. body: uint in_v0; uint in_t2; return in_t2 & in_v0; */


uint S_SAV_OBJ_2B4(void)

{
  uint in_v0;
  uint in_t2;
  
  return in_t2 & in_v0;
}



/* 800a0ce8 */
/* existing catalogue symbol. loop / visible returns 0 / invokes S_CRWA_OBJ_170, S_CRWA_OBJ_9C, WaitEvent, _SpuIsInAllocateArea_, _spu_t */


long SpuClearReverbWorkArea(long mode)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  long lVar5;
  uint uVar6;
  uint uVar7;
  int local_28;
  
  local_28 = 0;
  if ((uint)mode < 10) {
    iVar4 = _SpuIsInAllocateArea_((&DAT_800b4d54)[mode]);
    iVar3 = DAT_800b47e0;
    if (iVar4 == 0) {
      if (mode != 0) {
        iVar4 = (&DAT_800b4d54)[mode];
        uVar7 = 0x10000 - iVar4 << (DAT_800b47ec & 0x1f);
        iVar4 = iVar4 << (DAT_800b47ec & 0x1f);
        bVar1 = DAT_800b47e0 == 1;
        if (bVar1) {
          DAT_800b47e0 = 0;
        }
        bVar2 = true;
        if (DAT_800b47fc != 0) {
          local_28 = DAT_800b47fc;
          DAT_800b47fc = 0;
        }
        do {
          uVar6 = 0x400;
          if (uVar7 < 0x401) {
            bVar2 = false;
            uVar6 = uVar7;
          }
          _spu_t(2,iVar4);
          _spu_t(1);
          _spu_t(3,&DAT_800b4834,uVar6);
          uVar7 = uVar7 - 0x400;
          iVar4 = iVar4 + 0x400;
          WaitEvent(DAT_800b474c);
        } while (bVar2);
        if (bVar1) {
          DAT_800b47e0 = iVar3;
        }
        if (local_28 != 0) {
          DAT_800b47fc = local_28;
        }
        return 0;
      }
      lVar5 = S_CRWA_OBJ_9C();
      return lVar5;
    }
  }
  lVar5 = S_CRWA_OBJ_170();
  return lVar5;
}



/* 800a0d84 */
/* existing catalogue symbol. loop / visible returns 0 / invokes WaitEvent, _spu_t */


undefined4 S_CRWA_OBJ_9C(void)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  uint unaff_s1;
  int unaff_s2;
  int unaff_s5;
  int param_5;
  
  iVar3 = DAT_800b47e0;
  if (DAT_800b47e0 == 1) {
    DAT_800b47e0 = 0;
    unaff_s5 = 1;
  }
  bVar2 = true;
  if (DAT_800b47fc != 0) {
    param_5 = DAT_800b47fc;
    DAT_800b47fc = 0;
  }
  bVar1 = unaff_s1 < 0x401;
  do {
    uVar4 = 0x400;
    if (bVar1) {
      bVar2 = false;
      uVar4 = unaff_s1;
    }
    _spu_t(2,unaff_s2);
    _spu_t(1);
    _spu_t(3,&DAT_800b4834,uVar4);
    unaff_s1 = unaff_s1 - 0x400;
    unaff_s2 = unaff_s2 + 0x400;
    WaitEvent(DAT_800b474c);
    bVar1 = unaff_s1 < 0x401;
  } while (bVar2);
  if (unaff_s5 != 0) {
    DAT_800b47e0 = iVar3;
  }
  if (param_5 != 0) {
    DAT_800b47fc = param_5;
  }
  return 0;
}



/* 800a0e58 */
/* existing catalogue symbol. body: return; */


void S_CRWA_OBJ_170(void)

{
  return;
}



/* 800a0e88 */
/* existing catalogue symbol. invokes S_RDD_OBJ_3C, _spu_Fr_ */


long SpuReadDecodedData(SpuDecodedData *d_data,long flag)

{
  long lVar1;
  
  if (flag == 5) {
    lVar1 = S_RDD_OBJ_3C(d_data,0,0x20);
    return lVar1;
  }
  if (flag != 6) {
    lVar1 = S_RDD_OBJ_3C(d_data,0,0x40);
    return lVar1;
  }
  _spu_Fr_(d_data->voice1,0x100,0x20);
  return (uint)((*(ushort *)(DAT_800b47c4 + 0x1ae) & 0x800) != 0);
}



/* 800a0ec4 */
/* existing catalogue symbol. invokes _spu_Fr_ / body: _spu_Fr_(); return (*(ushort *)(DAT_800b47c4 + 0x1ae) & 0x800) != 0; */


bool S_RDD_OBJ_3C(void)

{
  _spu_Fr_();
  return (*(ushort *)(DAT_800b47c4 + 0x1ae) & 0x800) != 0;
}



/* 800a0ef8 */
/* existing catalogue symbol. invokes S_SK_OBJ_1AC, S_SK_OBJ_1B4 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void SpuSetKey(long on_off,ulong voice_bit)

{
  int iVar1;
  ushort uVar2;
  uint uVar3;
  ushort uVar4;
  
  iVar1 = DAT_800b47c4;
  uVar3 = voice_bit & 0xffffff;
  uVar2 = (ushort)uVar3;
  uVar4 = (ushort)(uVar3 >> 0x10);
  if (on_off == 0) {
    if ((DAT_800b47b0 & 1) == 0) {
      *(ushort *)(DAT_800b47c4 + 0x18c) = uVar2;
      *(ushort *)(iVar1 + 0x18e) = uVar4;
      DAT_800b4750 = DAT_800b4750 & ~uVar3;
    }
    else {
      DAT_800b477c = DAT_800b477c | 1;
      DAT_800b4778 = DAT_800b4778 & ~uVar3;
      if ((_DAT_800c7ea0 & uVar3) != 0) {
        _DAT_800c7ea0 = _DAT_800c7ea0 & (ushort)~uVar3;
      }
      _DAT_800c7ea4 = uVar2;
      _DAT_800c7ea6 = uVar4;
      if (((uint)_DAT_800c7ea2 & uVar3 >> 0x10) != 0) {
        _DAT_800c7ea2 = _DAT_800c7ea2 & ~uVar4;
        S_SK_OBJ_1B4();
        return;
      }
    }
  }
  else if (on_off == 1) {
    if ((DAT_800b47b0 & 1) == 0) {
      *(ushort *)(DAT_800b47c4 + 0x188) = uVar2;
      *(ushort *)(iVar1 + 0x18a) = uVar4;
      S_SK_OBJ_1AC();
      return;
    }
    DAT_800b477c = DAT_800b477c | 1;
    DAT_800b4778 = DAT_800b4778 | uVar3;
    if ((_DAT_800c7ea4 & uVar3) != 0) {
      _DAT_800c7ea4 = _DAT_800c7ea4 & ~uVar2;
    }
    _DAT_800c7ea0 = uVar2;
    _DAT_800c7ea2 = uVar4;
    if (((uint)_DAT_800c7ea6 & uVar3 >> 0x10) != 0) {
      _DAT_800c7ea6 = _DAT_800c7ea6 & ~uVar4;
      S_SK_OBJ_1B4();
      return;
    }
  }
  return;
}



/* 800a10a4 */
/* existing catalogue symbol. body: undefined4 in_v0; DAT_800b4750 = in_v0; return; */


void S_SK_OBJ_1AC(void)

{
  undefined4 in_v0;
  
  DAT_800b4750 = in_v0;
  return;
}



/* 800a10ac */
/* existing catalogue symbol. body: return; */


void S_SK_OBJ_1B4(void)

{
  return;
}



/* 800a10b8 */
/* existing catalogue symbol. invokes _spu_Fw */


/* Possible S_W.OBJ/SpuWrite */

ulong SpuRead(uchar *addr,ulong size)

{
  if (0x7eff0 < size) {
    size = 0x7eff0;
  }
  _spu_Fw(addr,size);
  if (DAT_800b47fc == 0) {
    DAT_800b47f8 = 0;
  }
  return size;
}



/* 800a1118 */
/* existing catalogue symbol. invokes S_W0_OBJ_B8, WaitEvent, _spu_t */


ulong SpuWrite0(ulong size)

{
  bool bVar1;
  int iVar2;
  ulong uVar3;
  int local_28;
  
  iVar2 = DAT_800b47e0;
  local_28 = 0;
  bVar1 = DAT_800b47e0 == 1;
  if (bVar1) {
    DAT_800b47e0 = 0;
  }
  if (DAT_800b47fc != 0) {
    local_28 = DAT_800b47fc;
    DAT_800b47fc = 0;
  }
  if (size < 0x401) {
    uVar3 = size & 0xffffffc0;
    if (uVar3 < size) {
      uVar3 = uVar3 + 0x40;
    }
    _spu_t(2,(uint)DAT_800b47dc << (DAT_800b47ec & 0x1f));
    _spu_t(1);
    _spu_t(3,&DAT_800b4834,uVar3);
    WaitEvent(DAT_800b474c);
    if (bVar1) {
      DAT_800b47e0 = iVar2;
    }
    if (local_28 != 0) {
      DAT_800b47fc = local_28;
    }
    return uVar3;
  }
  uVar3 = S_W0_OBJ_B8();
  return uVar3;
}



/* 800a11d0 */
/* existing catalogue symbol. loop / invokes S_W0_OBJ_B8, WaitEvent, _spu_t */


int S_W0_OBJ_B8(void)

{
  int iVar1;
  uint unaff_s0;
  uint unaff_s1;
  int unaff_s2;
  int unaff_s3;
  int unaff_s4;
  undefined4 unaff_s5;
  int unaff_s6;
  int param_5;
  
  while( true ) {
    _spu_t(2,unaff_s2);
    _spu_t(1);
    _spu_t(3,&DAT_800b4834,unaff_s0);
    unaff_s1 = unaff_s1 - 0x400;
    unaff_s2 = unaff_s2 + 0x400;
    unaff_s3 = unaff_s3 + unaff_s0;
    WaitEvent(DAT_800b474c);
    if (unaff_s4 == 0) {
      if (unaff_s6 != 0) {
        DAT_800b47e0 = unaff_s5;
      }
      if (param_5 != 0) {
        DAT_800b47fc = param_5;
      }
      return unaff_s3;
    }
    if (0x400 < unaff_s1) break;
    unaff_s0 = unaff_s1 & 0xffffffc0;
    unaff_s4 = 0;
    if (unaff_s0 < unaff_s1) {
      unaff_s0 = unaff_s0 + 0x40;
    }
  }
  iVar1 = S_W0_OBJ_B8();
  return iVar1;
}



/* 800a1278 */
/* existing catalogue symbol. visible returns 0 / invokes S_STSA_OBJ_4C, _spu_FsetRXXa */


ulong SpuSetTransferStartAddr(ulong addr)

{
  ulong uVar1;
  
  if (addr - 0x1010 < 0x7efe9) {
    DAT_800b47dc = _spu_FsetRXXa(0xffffffff);
    uVar1 = S_STSA_OBJ_4C();
    return uVar1;
  }
  return 0;
}



/* 800a12c4 */
/* existing catalogue symbol. body: return; */


void S_STSA_OBJ_4C(void)

{
  return;
}



/* 800a12d8 */
/* existing catalogue symbol. visible returns 0 / invokes S_STM_OBJ_1C */


long SpuSetTransferMode(long mode)

{
  long lVar1;
  
  if ((mode != 0) && (mode == 1)) {
    lVar1 = S_STM_OBJ_1C();
    return lVar1;
  }
  DAT_800b4754 = mode;
  DAT_800b47e0 = 0;
  return 0;
}



/* 800a12f4 */
/* existing catalogue symbol. Purpose unresolved */


void S_STM_OBJ_1C(undefined4 param_1)

{
  undefined4 in_v0;
  
  DAT_800b4754 = param_1;
  DAT_800b47e0 = in_v0;
  return;
}



/* 800a1308 */
/* existing catalogue symbol. loop / invokes S_ITC_OBJ_88, S_ITC_OBJ_90, TestEvent */


long SpuIsTransferCompleted(long flag)

{
  bool bVar1;
  long lVar2;
  
  if ((DAT_800b4754 != 1) && (DAT_800b47f8 != 1)) {
    lVar2 = TestEvent(DAT_800b474c);
    if (flag == 1) {
      bVar1 = lVar2 == 0;
      lVar2 = 1;
      if (bVar1) {
        do {
          lVar2 = TestEvent(DAT_800b474c);
        } while (lVar2 == 0);
        lVar2 = S_ITC_OBJ_88();
        return lVar2;
      }
    }
    else if (lVar2 != 1) {
      return lVar2;
    }
    DAT_800b47f8 = lVar2;
    return lVar2;
  }
  lVar2 = S_ITC_OBJ_90();
  return lVar2;
}



/* 800a1310 */
/* unresolved. loop / invokes S_ITC_OBJ_88, S_ITC_OBJ_90, TestEvent */


void resident_entry_800a1310(int param_1)

{
  bool bVar1;
  int in_v0;
  long lVar2;
  
  if ((in_v0 != 1) && (DAT_800b47f8 != 1)) {
    lVar2 = TestEvent(DAT_800b474c);
    if (param_1 == 1) {
      bVar1 = lVar2 == 0;
      lVar2 = 1;
      if (bVar1) {
        do {
          lVar2 = TestEvent(DAT_800b474c);
        } while (lVar2 == 0);
        S_ITC_OBJ_88();
        return;
      }
    }
    else if (lVar2 != 1) {
      return;
    }
    DAT_800b47f8 = lVar2;
    return;
  }
  S_ITC_OBJ_90();
  return;
}



/* 800a1390 */
/* existing catalogue symbol. body: undefined4 in_v0; DAT_800b47f8 = in_v0; return; */


void S_ITC_OBJ_88(void)

{
  undefined4 in_v0;
  
  DAT_800b47f8 = in_v0;
  return;
}



/* 800a1398 */
/* existing catalogue symbol. body: return; */


void S_ITC_OBJ_90(void)

{
  return;
}



/* 800a13b8 */
/* existing catalogue symbol. switch dispatch / invokes S_SCA_OBJ_274, S_SCA_OBJ_2C8, S_SCA_OBJ_31C, S_SCA_OBJ_370 */


void SpuSetCommonAttr(SpuCommonAttr *attr)

{
  short sVar1;
  bool bVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  uint uVar6;
  
  uVar4 = 0;
  uVar6 = attr->mask;
  bVar2 = uVar6 == 0;
  uVar5 = 0;
  if (bVar2) {
S_SCA_OBJ_2C:
    switch((attr->mvolmode).left) {
    default:
S_SCA_OBJ_90:
      uVar4 = (attr->mvol).left;
      uVar3 = 0;
      break;
    case 1:
      uVar3 = 0x8000;
      break;
    case 2:
      uVar3 = 0x9000;
      break;
    case 3:
      uVar3 = 0xa000;
      break;
    case 4:
      uVar3 = 0xb000;
      break;
    case 5:
      uVar3 = 0xc000;
      break;
    case 6:
      uVar3 = 0xd000;
      break;
    case 7:
      uVar3 = 0xe000;
    }
    if (uVar3 != 0) {
      sVar1 = (attr->mvol).left;
      uVar4 = 0x7f;
      if ((sVar1 < 0x80) && (uVar4 = 0, -1 < sVar1)) {
        uVar4 = (attr->mvol).left;
      }
    }
    *(ushort *)(DAT_800b47c4 + 0x180) = uVar4 & 0x7fff | uVar3;
  }
  else if ((uVar6 & 1) != 0) {
    if ((uVar6 & 4) != 0) goto S_SCA_OBJ_2C;
    goto S_SCA_OBJ_90;
  }
  if (bVar2) {
S_SCA_OBJ_EC:
    switch((attr->mvolmode).right) {
    default:
      goto S_SCA_OBJ_150;
    case 1:
      uVar4 = 0x8000;
      break;
    case 2:
      uVar4 = 0x9000;
      break;
    case 3:
      uVar4 = 0xa000;
      break;
    case 4:
      uVar4 = 0xb000;
      break;
    case 5:
      uVar4 = 0xc000;
      break;
    case 6:
      uVar4 = 0xd000;
      break;
    case 7:
      uVar4 = 0xe000;
    }
  }
  else {
    if ((uVar6 & 2) == 0) goto S_SCA_OBJ_194;
    if ((uVar6 & 8) != 0) goto S_SCA_OBJ_EC;
S_SCA_OBJ_150:
    uVar5 = (attr->mvol).right;
    uVar4 = 0;
  }
  if (uVar4 != 0) {
    sVar1 = (attr->mvol).right;
    uVar5 = 0x7f;
    if ((sVar1 < 0x80) && (uVar5 = 0, -1 < sVar1)) {
      uVar5 = (attr->mvol).right;
    }
  }
  *(ushort *)(DAT_800b47c4 + 0x182) = uVar5 & 0x7fff | uVar4;
S_SCA_OBJ_194:
  if ((bVar2) || ((uVar6 & 0x40) != 0)) {
    *(short *)(DAT_800b47c4 + 0x1b0) = (attr->cd).volume.left;
  }
  if ((bVar2) || ((uVar6 & 0x80) != 0)) {
    *(short *)(DAT_800b47c4 + 0x1b2) = (attr->cd).volume.right;
  }
  if ((bVar2) || ((uVar6 & 0x400) != 0)) {
    *(short *)(DAT_800b47c4 + 0x1b4) = (attr->ext).volume.left;
  }
  if ((bVar2) || ((uVar6 & 0x800) != 0)) {
    *(short *)(DAT_800b47c4 + 0x1b6) = (attr->ext).volume.right;
  }
  if ((bVar2) || ((uVar6 & 0x100) != 0)) {
    if ((attr->cd).reverb == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 4;
  }
  if ((bVar2) || ((uVar6 & 0x200) != 0)) {
    if ((attr->cd).mix == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 1;
  }
  if ((bVar2) || ((uVar6 & 0x1000) != 0)) {
    if ((attr->ext).reverb == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 8;
  }
  if ((bVar2) || ((uVar6 & 0x2000) != 0)) {
    if ((attr->ext).mix == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 2;
  }
  return;
}



/* 800a1410 */
/* existing catalogue symbol. switch dispatch / invokes S_SCA_OBJ_274, S_SCA_OBJ_2C8, S_SCA_OBJ_31C, S_SCA_OBJ_370 */


void S_SCA_OBJ_58(int param_1)

{
  ushort uVar1;
  ushort in_t0;
  uint in_t1;
  int in_t2;
  
  uVar1 = 0x7f;
  if ((*(short *)(param_1 + 4) < 0x80) && (uVar1 = 0, -1 < *(short *)(param_1 + 4))) {
    uVar1 = *(ushort *)(param_1 + 4);
  }
  *(ushort *)(DAT_800b47c4 + 0x180) = uVar1 & 0x7fff | 0x8000;
  if (in_t2 == 0) {
    if ((in_t1 & 2) == 0) goto S_SCA_OBJ_194;
    if ((in_t1 & 8) != 0) goto S_SCA_OBJ_EC;
S_SCA_OBJ_150:
    in_t0 = *(ushort *)(param_1 + 6);
    uVar1 = 0;
  }
  else {
S_SCA_OBJ_EC:
    switch(*(undefined2 *)(param_1 + 10)) {
    default:
      goto S_SCA_OBJ_150;
    case 1:
      uVar1 = 0x8000;
      break;
    case 2:
      uVar1 = 0x9000;
      break;
    case 3:
      uVar1 = 0xa000;
      break;
    case 4:
      uVar1 = 0xb000;
      break;
    case 5:
      uVar1 = 0xc000;
      break;
    case 6:
      uVar1 = 0xd000;
      break;
    case 7:
      uVar1 = 0xe000;
    }
  }
  if (uVar1 != 0) {
    in_t0 = 0x7f;
    if ((*(short *)(param_1 + 6) < 0x80) && (in_t0 = 0, -1 < *(short *)(param_1 + 6))) {
      in_t0 = *(ushort *)(param_1 + 6);
    }
  }
  *(ushort *)(DAT_800b47c4 + 0x182) = in_t0 & 0x7fff | uVar1;
S_SCA_OBJ_194:
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 2;
  }
  return;
}



/* 800a1418 */
/* existing catalogue symbol. switch dispatch / invokes S_SCA_OBJ_274, S_SCA_OBJ_2C8, S_SCA_OBJ_31C, S_SCA_OBJ_370 */


void S_SCA_OBJ_60(int param_1)

{
  ushort uVar1;
  ushort in_t0;
  uint in_t1;
  int in_t2;
  
  uVar1 = 0x7f;
  if ((*(short *)(param_1 + 4) < 0x80) && (uVar1 = 0, -1 < *(short *)(param_1 + 4))) {
    uVar1 = *(ushort *)(param_1 + 4);
  }
  *(ushort *)(DAT_800b47c4 + 0x180) = uVar1 & 0x7fff | 0x9000;
  if (in_t2 == 0) {
    if ((in_t1 & 2) == 0) goto S_SCA_OBJ_194;
    if ((in_t1 & 8) != 0) goto S_SCA_OBJ_EC;
S_SCA_OBJ_150:
    in_t0 = *(ushort *)(param_1 + 6);
    uVar1 = 0;
  }
  else {
S_SCA_OBJ_EC:
    switch(*(undefined2 *)(param_1 + 10)) {
    default:
      goto S_SCA_OBJ_150;
    case 1:
      uVar1 = 0x8000;
      break;
    case 2:
      uVar1 = 0x9000;
      break;
    case 3:
      uVar1 = 0xa000;
      break;
    case 4:
      uVar1 = 0xb000;
      break;
    case 5:
      uVar1 = 0xc000;
      break;
    case 6:
      uVar1 = 0xd000;
      break;
    case 7:
      uVar1 = 0xe000;
    }
  }
  if (uVar1 != 0) {
    in_t0 = 0x7f;
    if ((*(short *)(param_1 + 6) < 0x80) && (in_t0 = 0, -1 < *(short *)(param_1 + 6))) {
      in_t0 = *(ushort *)(param_1 + 6);
    }
  }
  *(ushort *)(DAT_800b47c4 + 0x182) = in_t0 & 0x7fff | uVar1;
S_SCA_OBJ_194:
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 2;
  }
  return;
}



/* 800a1420 */
/* existing catalogue symbol. switch dispatch / invokes S_SCA_OBJ_274, S_SCA_OBJ_2C8, S_SCA_OBJ_31C, S_SCA_OBJ_370 */


void S_SCA_OBJ_68(int param_1)

{
  ushort uVar1;
  ushort in_t0;
  uint in_t1;
  int in_t2;
  
  uVar1 = 0x7f;
  if ((*(short *)(param_1 + 4) < 0x80) && (uVar1 = 0, -1 < *(short *)(param_1 + 4))) {
    uVar1 = *(ushort *)(param_1 + 4);
  }
  *(ushort *)(DAT_800b47c4 + 0x180) = uVar1 & 0x7fff | 0xa000;
  if (in_t2 == 0) {
    if ((in_t1 & 2) == 0) goto S_SCA_OBJ_194;
    if ((in_t1 & 8) != 0) goto S_SCA_OBJ_EC;
S_SCA_OBJ_150:
    in_t0 = *(ushort *)(param_1 + 6);
    uVar1 = 0;
  }
  else {
S_SCA_OBJ_EC:
    switch(*(undefined2 *)(param_1 + 10)) {
    default:
      goto S_SCA_OBJ_150;
    case 1:
      uVar1 = 0x8000;
      break;
    case 2:
      uVar1 = 0x9000;
      break;
    case 3:
      uVar1 = 0xa000;
      break;
    case 4:
      uVar1 = 0xb000;
      break;
    case 5:
      uVar1 = 0xc000;
      break;
    case 6:
      uVar1 = 0xd000;
      break;
    case 7:
      uVar1 = 0xe000;
    }
  }
  if (uVar1 != 0) {
    in_t0 = 0x7f;
    if ((*(short *)(param_1 + 6) < 0x80) && (in_t0 = 0, -1 < *(short *)(param_1 + 6))) {
      in_t0 = *(ushort *)(param_1 + 6);
    }
  }
  *(ushort *)(DAT_800b47c4 + 0x182) = in_t0 & 0x7fff | uVar1;
S_SCA_OBJ_194:
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 2;
  }
  return;
}



/* 800a1428 */
/* existing catalogue symbol. switch dispatch / invokes S_SCA_OBJ_274, S_SCA_OBJ_2C8, S_SCA_OBJ_31C, S_SCA_OBJ_370 */


void S_SCA_OBJ_70(int param_1)

{
  ushort uVar1;
  ushort in_t0;
  uint in_t1;
  int in_t2;
  
  uVar1 = 0x7f;
  if ((*(short *)(param_1 + 4) < 0x80) && (uVar1 = 0, -1 < *(short *)(param_1 + 4))) {
    uVar1 = *(ushort *)(param_1 + 4);
  }
  *(ushort *)(DAT_800b47c4 + 0x180) = uVar1 & 0x7fff | 0xb000;
  if (in_t2 == 0) {
    if ((in_t1 & 2) == 0) goto S_SCA_OBJ_194;
    if ((in_t1 & 8) != 0) goto S_SCA_OBJ_EC;
S_SCA_OBJ_150:
    in_t0 = *(ushort *)(param_1 + 6);
    uVar1 = 0;
  }
  else {
S_SCA_OBJ_EC:
    switch(*(undefined2 *)(param_1 + 10)) {
    default:
      goto S_SCA_OBJ_150;
    case 1:
      uVar1 = 0x8000;
      break;
    case 2:
      uVar1 = 0x9000;
      break;
    case 3:
      uVar1 = 0xa000;
      break;
    case 4:
      uVar1 = 0xb000;
      break;
    case 5:
      uVar1 = 0xc000;
      break;
    case 6:
      uVar1 = 0xd000;
      break;
    case 7:
      uVar1 = 0xe000;
    }
  }
  if (uVar1 != 0) {
    in_t0 = 0x7f;
    if ((*(short *)(param_1 + 6) < 0x80) && (in_t0 = 0, -1 < *(short *)(param_1 + 6))) {
      in_t0 = *(ushort *)(param_1 + 6);
    }
  }
  *(ushort *)(DAT_800b47c4 + 0x182) = in_t0 & 0x7fff | uVar1;
S_SCA_OBJ_194:
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 2;
  }
  return;
}



/* 800a1430 */
/* existing catalogue symbol. switch dispatch / invokes S_SCA_OBJ_274, S_SCA_OBJ_2C8, S_SCA_OBJ_31C, S_SCA_OBJ_370 */


void S_SCA_OBJ_78(int param_1)

{
  ushort uVar1;
  ushort in_t0;
  uint in_t1;
  int in_t2;
  
  uVar1 = 0x7f;
  if ((*(short *)(param_1 + 4) < 0x80) && (uVar1 = 0, -1 < *(short *)(param_1 + 4))) {
    uVar1 = *(ushort *)(param_1 + 4);
  }
  *(ushort *)(DAT_800b47c4 + 0x180) = uVar1 & 0x7fff | 0xc000;
  if (in_t2 == 0) {
    if ((in_t1 & 2) == 0) goto S_SCA_OBJ_194;
    if ((in_t1 & 8) != 0) goto S_SCA_OBJ_EC;
S_SCA_OBJ_150:
    in_t0 = *(ushort *)(param_1 + 6);
    uVar1 = 0;
  }
  else {
S_SCA_OBJ_EC:
    switch(*(undefined2 *)(param_1 + 10)) {
    default:
      goto S_SCA_OBJ_150;
    case 1:
      uVar1 = 0x8000;
      break;
    case 2:
      uVar1 = 0x9000;
      break;
    case 3:
      uVar1 = 0xa000;
      break;
    case 4:
      uVar1 = 0xb000;
      break;
    case 5:
      uVar1 = 0xc000;
      break;
    case 6:
      uVar1 = 0xd000;
      break;
    case 7:
      uVar1 = 0xe000;
    }
  }
  if (uVar1 != 0) {
    in_t0 = 0x7f;
    if ((*(short *)(param_1 + 6) < 0x80) && (in_t0 = 0, -1 < *(short *)(param_1 + 6))) {
      in_t0 = *(ushort *)(param_1 + 6);
    }
  }
  *(ushort *)(DAT_800b47c4 + 0x182) = in_t0 & 0x7fff | uVar1;
S_SCA_OBJ_194:
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 2;
  }
  return;
}



/* 800a1438 */
/* existing catalogue symbol. switch dispatch / invokes S_SCA_OBJ_274, S_SCA_OBJ_2C8, S_SCA_OBJ_31C, S_SCA_OBJ_370 */


void S_SCA_OBJ_80(int param_1)

{
  ushort uVar1;
  ushort in_t0;
  uint in_t1;
  int in_t2;
  
  uVar1 = 0x7f;
  if ((*(short *)(param_1 + 4) < 0x80) && (uVar1 = 0, -1 < *(short *)(param_1 + 4))) {
    uVar1 = *(ushort *)(param_1 + 4);
  }
  *(ushort *)(DAT_800b47c4 + 0x180) = uVar1 & 0x7fff | 0xd000;
  if (in_t2 == 0) {
    if ((in_t1 & 2) == 0) goto S_SCA_OBJ_194;
    if ((in_t1 & 8) != 0) goto S_SCA_OBJ_EC;
S_SCA_OBJ_150:
    in_t0 = *(ushort *)(param_1 + 6);
    uVar1 = 0;
  }
  else {
S_SCA_OBJ_EC:
    switch(*(undefined2 *)(param_1 + 10)) {
    default:
      goto S_SCA_OBJ_150;
    case 1:
      uVar1 = 0x8000;
      break;
    case 2:
      uVar1 = 0x9000;
      break;
    case 3:
      uVar1 = 0xa000;
      break;
    case 4:
      uVar1 = 0xb000;
      break;
    case 5:
      uVar1 = 0xc000;
      break;
    case 6:
      uVar1 = 0xd000;
      break;
    case 7:
      uVar1 = 0xe000;
    }
  }
  if (uVar1 != 0) {
    in_t0 = 0x7f;
    if ((*(short *)(param_1 + 6) < 0x80) && (in_t0 = 0, -1 < *(short *)(param_1 + 6))) {
      in_t0 = *(ushort *)(param_1 + 6);
    }
  }
  *(ushort *)(DAT_800b47c4 + 0x182) = in_t0 & 0x7fff | uVar1;
S_SCA_OBJ_194:
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 2;
  }
  return;
}



/* 800a1440 */
/* existing catalogue symbol. switch dispatch / invokes S_SCA_OBJ_274, S_SCA_OBJ_2C8, S_SCA_OBJ_31C, S_SCA_OBJ_370 */


void S_SCA_OBJ_88(int param_1)

{
  ushort uVar1;
  ushort in_t0;
  uint in_t1;
  int in_t2;
  
  uVar1 = 0x7f;
  if ((*(short *)(param_1 + 4) < 0x80) && (uVar1 = 0, -1 < *(short *)(param_1 + 4))) {
    uVar1 = *(ushort *)(param_1 + 4);
  }
  *(ushort *)(DAT_800b47c4 + 0x180) = uVar1 & 0x7fff | 0xe000;
  if (in_t2 == 0) {
    if ((in_t1 & 2) == 0) goto S_SCA_OBJ_194;
    if ((in_t1 & 8) != 0) goto S_SCA_OBJ_EC;
S_SCA_OBJ_150:
    in_t0 = *(ushort *)(param_1 + 6);
    uVar1 = 0;
  }
  else {
S_SCA_OBJ_EC:
    switch(*(undefined2 *)(param_1 + 10)) {
    default:
      goto S_SCA_OBJ_150;
    case 1:
      uVar1 = 0x8000;
      break;
    case 2:
      uVar1 = 0x9000;
      break;
    case 3:
      uVar1 = 0xa000;
      break;
    case 4:
      uVar1 = 0xb000;
      break;
    case 5:
      uVar1 = 0xc000;
      break;
    case 6:
      uVar1 = 0xd000;
      break;
    case 7:
      uVar1 = 0xe000;
    }
  }
  if (uVar1 != 0) {
    in_t0 = 0x7f;
    if ((*(short *)(param_1 + 6) < 0x80) && (in_t0 = 0, -1 < *(short *)(param_1 + 6))) {
      in_t0 = *(ushort *)(param_1 + 6);
    }
  }
  *(ushort *)(DAT_800b47c4 + 0x182) = in_t0 & 0x7fff | uVar1;
S_SCA_OBJ_194:
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 2;
  }
  return;
}



/* 800a1448 */
/* existing catalogue symbol. switch dispatch / invokes S_SCA_OBJ_274, S_SCA_OBJ_2C8, S_SCA_OBJ_31C, S_SCA_OBJ_370 */


/* WARNING: Removing unreachable block (ram,0x800a1458) */
/* WARNING: Removing unreachable block (ram,0x800a146c) */
/* WARNING: Removing unreachable block (ram,0x800a1474) */
/* WARNING: Removing unreachable block (ram,0x800a1478) */

void S_SCA_OBJ_90(int param_1)

{
  ushort uVar1;
  ushort in_t0;
  uint in_t1;
  int in_t2;
  
  *(ushort *)(DAT_800b47c4 + 0x180) = *(ushort *)(param_1 + 4) & 0x7fff;
  if (in_t2 == 0) {
    if ((in_t1 & 2) == 0) goto S_SCA_OBJ_194;
    if ((in_t1 & 8) != 0) goto S_SCA_OBJ_EC;
S_SCA_OBJ_150:
    in_t0 = *(ushort *)(param_1 + 6);
    uVar1 = 0;
  }
  else {
S_SCA_OBJ_EC:
    switch(*(undefined2 *)(param_1 + 10)) {
    default:
      goto S_SCA_OBJ_150;
    case 1:
      uVar1 = 0x8000;
      break;
    case 2:
      uVar1 = 0x9000;
      break;
    case 3:
      uVar1 = 0xa000;
      break;
    case 4:
      uVar1 = 0xb000;
      break;
    case 5:
      uVar1 = 0xc000;
      break;
    case 6:
      uVar1 = 0xd000;
      break;
    case 7:
      uVar1 = 0xe000;
    }
  }
  if (uVar1 != 0) {
    in_t0 = 0x7f;
    if ((*(short *)(param_1 + 6) < 0x80) && (in_t0 = 0, -1 < *(short *)(param_1 + 6))) {
      in_t0 = *(ushort *)(param_1 + 6);
    }
  }
  *(ushort *)(DAT_800b47c4 + 0x182) = in_t0 & 0x7fff | uVar1;
S_SCA_OBJ_194:
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 2;
  }
  return;
}



/* 800a1450 */
/* existing catalogue symbol. switch dispatch / invokes S_SCA_OBJ_274, S_SCA_OBJ_2C8, S_SCA_OBJ_31C, S_SCA_OBJ_370 */


void S_SCA_OBJ_98(int param_1,int param_2,ushort param_3)

{
  ushort uVar1;
  ushort in_t0;
  uint in_t1;
  int in_t2;
  
  if (param_2 != 0) {
    param_3 = 0x7f;
    if ((*(short *)(param_1 + 4) < 0x80) && (param_3 = 0, -1 < *(short *)(param_1 + 4))) {
      param_3 = *(ushort *)(param_1 + 4);
    }
  }
  *(ushort *)(DAT_800b47c4 + 0x180) = param_3 & 0x7fff | (ushort)param_2;
  if (in_t2 == 0) {
    if ((in_t1 & 2) == 0) goto S_SCA_OBJ_194;
    if ((in_t1 & 8) != 0) goto S_SCA_OBJ_EC;
S_SCA_OBJ_150:
    in_t0 = *(ushort *)(param_1 + 6);
    uVar1 = 0;
  }
  else {
S_SCA_OBJ_EC:
    switch(*(undefined2 *)(param_1 + 10)) {
    default:
      goto S_SCA_OBJ_150;
    case 1:
      uVar1 = 0x8000;
      break;
    case 2:
      uVar1 = 0x9000;
      break;
    case 3:
      uVar1 = 0xa000;
      break;
    case 4:
      uVar1 = 0xb000;
      break;
    case 5:
      uVar1 = 0xc000;
      break;
    case 6:
      uVar1 = 0xd000;
      break;
    case 7:
      uVar1 = 0xe000;
    }
  }
  if (uVar1 != 0) {
    in_t0 = 0x7f;
    if ((*(short *)(param_1 + 6) < 0x80) && (in_t0 = 0, -1 < *(short *)(param_1 + 6))) {
      in_t0 = *(ushort *)(param_1 + 6);
    }
  }
  *(ushort *)(DAT_800b47c4 + 0x182) = in_t0 & 0x7fff | uVar1;
S_SCA_OBJ_194:
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 2;
  }
  return;
}



/* 800a14d0 */
/* existing catalogue symbol. invokes S_SCA_OBJ_274, S_SCA_OBJ_2C8, S_SCA_OBJ_31C, S_SCA_OBJ_370 */


void S_SCA_OBJ_118(int param_1)

{
  ushort uVar1;
  uint in_t1;
  int in_t2;
  
  uVar1 = 0x7f;
  if ((*(short *)(param_1 + 6) < 0x80) && (uVar1 = 0, -1 < *(short *)(param_1 + 6))) {
    uVar1 = *(ushort *)(param_1 + 6);
  }
  *(ushort *)(DAT_800b47c4 + 0x182) = uVar1 & 0x7fff | 0x8000;
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 2;
  }
  return;
}



/* 800a14d8 */
/* existing catalogue symbol. invokes S_SCA_OBJ_274, S_SCA_OBJ_2C8, S_SCA_OBJ_31C, S_SCA_OBJ_370 */


void S_SCA_OBJ_120(int param_1)

{
  ushort uVar1;
  uint in_t1;
  int in_t2;
  
  uVar1 = 0x7f;
  if ((*(short *)(param_1 + 6) < 0x80) && (uVar1 = 0, -1 < *(short *)(param_1 + 6))) {
    uVar1 = *(ushort *)(param_1 + 6);
  }
  *(ushort *)(DAT_800b47c4 + 0x182) = uVar1 & 0x7fff | 0x9000;
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 2;
  }
  return;
}



/* 800a14e0 */
/* existing catalogue symbol. invokes S_SCA_OBJ_274, S_SCA_OBJ_2C8, S_SCA_OBJ_31C, S_SCA_OBJ_370 */


void S_SCA_OBJ_128(int param_1)

{
  ushort uVar1;
  uint in_t1;
  int in_t2;
  
  uVar1 = 0x7f;
  if ((*(short *)(param_1 + 6) < 0x80) && (uVar1 = 0, -1 < *(short *)(param_1 + 6))) {
    uVar1 = *(ushort *)(param_1 + 6);
  }
  *(ushort *)(DAT_800b47c4 + 0x182) = uVar1 & 0x7fff | 0xa000;
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 2;
  }
  return;
}



/* 800a14e8 */
/* existing catalogue symbol. invokes S_SCA_OBJ_274, S_SCA_OBJ_2C8, S_SCA_OBJ_31C, S_SCA_OBJ_370 */


void S_SCA_OBJ_130(int param_1)

{
  ushort uVar1;
  uint in_t1;
  int in_t2;
  
  uVar1 = 0x7f;
  if ((*(short *)(param_1 + 6) < 0x80) && (uVar1 = 0, -1 < *(short *)(param_1 + 6))) {
    uVar1 = *(ushort *)(param_1 + 6);
  }
  *(ushort *)(DAT_800b47c4 + 0x182) = uVar1 & 0x7fff | 0xb000;
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 2;
  }
  return;
}



/* 800a14f0 */
/* existing catalogue symbol. invokes S_SCA_OBJ_274, S_SCA_OBJ_2C8, S_SCA_OBJ_31C, S_SCA_OBJ_370 */


void S_SCA_OBJ_138(int param_1)

{
  ushort uVar1;
  uint in_t1;
  int in_t2;
  
  uVar1 = 0x7f;
  if ((*(short *)(param_1 + 6) < 0x80) && (uVar1 = 0, -1 < *(short *)(param_1 + 6))) {
    uVar1 = *(ushort *)(param_1 + 6);
  }
  *(ushort *)(DAT_800b47c4 + 0x182) = uVar1 & 0x7fff | 0xc000;
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 2;
  }
  return;
}



/* 800a14f8 */
/* existing catalogue symbol. invokes S_SCA_OBJ_274, S_SCA_OBJ_2C8, S_SCA_OBJ_31C, S_SCA_OBJ_370 */


void S_SCA_OBJ_140(int param_1)

{
  ushort uVar1;
  uint in_t1;
  int in_t2;
  
  uVar1 = 0x7f;
  if ((*(short *)(param_1 + 6) < 0x80) && (uVar1 = 0, -1 < *(short *)(param_1 + 6))) {
    uVar1 = *(ushort *)(param_1 + 6);
  }
  *(ushort *)(DAT_800b47c4 + 0x182) = uVar1 & 0x7fff | 0xd000;
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 2;
  }
  return;
}



/* 800a1500 */
/* existing catalogue symbol. invokes S_SCA_OBJ_274, S_SCA_OBJ_2C8, S_SCA_OBJ_31C, S_SCA_OBJ_370 */


void S_SCA_OBJ_148(int param_1)

{
  ushort uVar1;
  uint in_t1;
  int in_t2;
  
  uVar1 = 0x7f;
  if ((*(short *)(param_1 + 6) < 0x80) && (uVar1 = 0, -1 < *(short *)(param_1 + 6))) {
    uVar1 = *(ushort *)(param_1 + 6);
  }
  *(ushort *)(DAT_800b47c4 + 0x182) = uVar1 & 0x7fff | 0xe000;
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 2;
  }
  return;
}



/* 800a1508 */
/* existing catalogue symbol. invokes S_SCA_OBJ_274, S_SCA_OBJ_2C8, S_SCA_OBJ_31C, S_SCA_OBJ_370 */


/* WARNING: Removing unreachable block (ram,0x800a1518) */
/* WARNING: Removing unreachable block (ram,0x800a152c) */
/* WARNING: Removing unreachable block (ram,0x800a1534) */
/* WARNING: Removing unreachable block (ram,0x800a1538) */

void S_SCA_OBJ_150(int param_1)

{
  uint in_t1;
  int in_t2;
  
  *(ushort *)(DAT_800b47c4 + 0x182) = *(ushort *)(param_1 + 6) & 0x7fff;
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 2;
  }
  return;
}



/* 800a1510 */
/* existing catalogue symbol. invokes S_SCA_OBJ_274, S_SCA_OBJ_2C8, S_SCA_OBJ_31C, S_SCA_OBJ_370 */


void S_SCA_OBJ_158(int param_1,int param_2)

{
  ushort uVar1;
  ushort in_t0;
  uint in_t1;
  int in_t2;
  
  uVar1 = in_t0 & 0x7fff;
  if (param_2 != 0) {
    uVar1 = 0x7f;
    if ((*(short *)(param_1 + 6) < 0x80) && (uVar1 = 0, -1 < *(short *)(param_1 + 6))) {
      uVar1 = *(ushort *)(param_1 + 6);
    }
    uVar1 = uVar1 & 0x7fff;
  }
  *(ushort *)(DAT_800b47c4 + 0x182) = uVar1 | (ushort)param_2;
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_800b47c4 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 2;
  }
  return;
}



/* 800a162c */
/* existing catalogue symbol. invokes S_SCA_OBJ_2C8, S_SCA_OBJ_31C, S_SCA_OBJ_370 */


void S_SCA_OBJ_274(int param_1)

{
  undefined2 in_v0;
  int in_v1;
  uint in_t1;
  int in_t2;
  
  *(undefined2 *)(in_v1 + 0x1aa) = in_v0;
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 2;
  }
  return;
}



/* 800a1680 */
/* existing catalogue symbol. invokes S_SCA_OBJ_31C, S_SCA_OBJ_370 */


void S_SCA_OBJ_2C8(int param_1)

{
  undefined2 in_v0;
  int in_v1;
  uint in_t1;
  int in_t2;
  
  *(undefined2 *)(in_v1 + 0x1aa) = in_v0;
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 2;
  }
  return;
}



/* 800a16d4 */
/* existing catalogue symbol. invokes S_SCA_OBJ_370 */


void S_SCA_OBJ_31C(int param_1)

{
  undefined2 in_v0;
  int in_v1;
  uint in_t1;
  int in_t2;
  
  *(undefined2 *)(in_v1 + 0x1aa) = in_v0;
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 2;
  }
  return;
}



/* 800a1728 */
/* existing catalogue symbol. Purpose unresolved */


void S_SCA_OBJ_370(void)

{
  undefined2 in_v0;
  int in_v1;
  
  *(undefined2 *)(in_v1 + 0x1aa) = in_v0;
  return;
}



/* 800a1738 */
/* existing catalogue symbol. loop / invokes SR_GAKS_OBJ_B8, SR_GAKS_OBJ_CC */


long SpuRGetAllKeysStatus(long min_,long max_,char *status)

{
  short sVar1;
  long lVar2;
  uint uVar3;
  char *pcVar4;
  
  uVar3 = min_;
  if (min_ < 0) {
    uVar3 = 0;
  }
  if (min_ < 0x18) {
    if (0x17 < max_) {
      max_ = 0x17;
    }
    lVar2 = -3;
    if (-1 < max_) {
      if (max_ < (int)uVar3) goto SR_GAKS_OBJ_38;
      lVar2 = 0;
      if ((int)uVar3 < max_ + 1) {
        pcVar4 = status + uVar3;
        do {
          sVar1 = *(short *)(uVar3 * 0x10 + DAT_800b47c4 + 0xc);
          if ((DAT_800b4750 & 1 << (uVar3 & 0x1f)) != 0) {
            if (sVar1 != 0) {
              *pcVar4 = '\x01';
              lVar2 = SR_GAKS_OBJ_B8();
              return lVar2;
            }
            *pcVar4 = '\x03';
            lVar2 = SR_GAKS_OBJ_B8();
            return lVar2;
          }
          if (sVar1 != 0) {
            *pcVar4 = '\x02';
            lVar2 = SR_GAKS_OBJ_B8();
            return lVar2;
          }
          *pcVar4 = '\0';
          uVar3 = uVar3 + 1;
          pcVar4 = pcVar4 + 1;
        } while ((int)uVar3 < max_ + 1);
        lVar2 = 0;
      }
    }
    return lVar2;
  }
SR_GAKS_OBJ_38:
  lVar2 = SR_GAKS_OBJ_CC();
  return lVar2;
}



/* 800a17f0 */
/* existing catalogue symbol. loop / visible returns 0 / invokes SR_GAKS_OBJ_B8 */


undefined4 SR_GAKS_OBJ_B8(undefined4 param_1,int param_2,undefined *param_3,uint param_4)

{
  short sVar1;
  undefined4 uVar2;
  int in_t0;
  undefined in_t1;
  undefined in_t2;
  
  while( true ) {
    param_4 = param_4 + 1;
    param_3 = param_3 + 1;
    if (param_2 <= (int)param_4) {
      return 0;
    }
    sVar1 = *(short *)(param_4 * 0x10 + DAT_800b47c4 + 0xc);
    if ((DAT_800b4750 & in_t0 << (param_4 & 0x1f)) != 0) break;
    if (sVar1 != 0) {
      *param_3 = in_t1;
      uVar2 = SR_GAKS_OBJ_B8();
      return uVar2;
    }
    *param_3 = 0;
  }
  if (sVar1 != 0) {
    *param_3 = (char)in_t0;
    uVar2 = SR_GAKS_OBJ_B8();
    return uVar2;
  }
  *param_3 = in_t2;
  uVar2 = SR_GAKS_OBJ_B8();
  return uVar2;
}



/* 800a1804 */
/* existing catalogue symbol. body: return; */


void SR_GAKS_OBJ_CC(void)

{
  return;
}



/* 800a180c */
/* existing catalogue symbol. loop / invokes SR_GAKS_OBJ_144 */


void SpuGetAllKeysStatus(char *status)

{
  short sVar1;
  uint uVar2;
  
  uVar2 = 0;
  do {
    sVar1 = *(short *)(uVar2 * 0x10 + DAT_800b47c4 + 0xc);
    if ((DAT_800b4750 & 1 << (uVar2 & 0x1f)) != 0) {
      if (sVar1 != 0) {
        *status = '\x01';
        SR_GAKS_OBJ_144();
        return;
      }
      *status = '\x03';
      SR_GAKS_OBJ_144();
      return;
    }
    if (sVar1 != 0) {
      *status = '\x02';
      SR_GAKS_OBJ_144();
      return;
    }
    *status = '\0';
    uVar2 = uVar2 + 1;
    status = status + 1;
  } while ((int)uVar2 < 0x18);
  return;
}



/* 800a187c */
/* existing catalogue symbol. loop / invokes SR_GAKS_OBJ_144 */


void SR_GAKS_OBJ_144(undefined4 param_1,undefined *param_2,uint param_3,int param_4)

{
  short sVar1;
  undefined in_t0;
  undefined in_t1;
  int in_t2;
  
  while( true ) {
    param_3 = param_3 + 1;
    param_2 = param_2 + 1;
    if (in_t2 <= (int)param_3) {
      return;
    }
    sVar1 = *(short *)(param_3 * 0x10 + DAT_800b47c4 + 0xc);
    if ((DAT_800b4750 & param_4 << (param_3 & 0x1f)) != 0) break;
    if (sVar1 != 0) {
      *param_2 = in_t0;
      SR_GAKS_OBJ_144();
      return;
    }
    *param_2 = 0;
  }
  if (sVar1 != 0) {
    *param_2 = (char)param_4;
    SR_GAKS_OBJ_144();
    return;
  }
  *param_2 = in_t1;
  SR_GAKS_OBJ_144();
  return;
}



/* 800a1898 */
/* existing catalogue symbol. switch dispatch / loop / invokes S_SVA_OBJ_1A0, S_SVA_OBJ_280, S_SVA_OBJ_480, S_SVA_OBJ_5C0, _spu_FsetRXXa, _spu_note2pitch */


void SpuSetVoiceAttr(SpuVoiceAttr *arg)

{
  short sVar1;
  bool bVar2;
  undefined2 uVar3;
  int iVar4;
  ushort uVar5;
  ushort uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  ushort *puVar11;
  
  uVar10 = 0;
  uVar9 = arg->mask;
  puVar11 = &DAT_800b4780;
  bVar2 = uVar9 == 0;
  do {
    if ((arg->voice & 1 << (uVar10 & 0x1f)) != 0) {
      if ((bVar2) || ((uVar9 & 0x10) != 0)) {
        *(ushort *)(uVar10 * 0x10 + DAT_800b47c4 + 4) = arg->pitch;
      }
      if ((bVar2) || ((uVar9 & 0x40) != 0)) {
        *puVar11 = arg->sample_note;
      }
      if ((bVar2) || ((uVar9 & 0x20) != 0)) {
        uVar3 = _spu_note2pitch(*puVar11 >> 8,*puVar11 & 0xff,arg->note >> 8,arg->note & 0xff);
        *(undefined2 *)(uVar10 * 0x10 + DAT_800b47c4 + 4) = uVar3;
      }
      if ((bVar2) || ((uVar9 & 1) != 0)) {
        uVar6 = 0;
        uVar5 = (arg->volume).left & 0x7fff;
        if ((bVar2) || ((uVar9 & 4) != 0)) {
          switch((int)(((ushort)(arg->volmode).left - 1) * 0x10000) >> 0x10) {
          case 0:
            uVar6 = 0x8000;
            break;
          case 1:
            uVar6 = 0x9000;
            break;
          case 2:
            uVar6 = 0xa000;
            break;
          case 3:
            uVar6 = 0xb000;
            break;
          case 4:
            uVar6 = 0xc000;
            break;
          case 5:
            uVar6 = 0xd000;
            break;
          case 6:
            uVar6 = 0xe000;
          }
        }
        if (uVar6 != 0) {
          sVar1 = (arg->volume).left;
          if (0x7f < sVar1) {
            S_SVA_OBJ_1A0(uVar6,0x7f);
            return;
          }
          if (sVar1 < 0) {
            uVar5 = 0;
          }
        }
        *(ushort *)(uVar10 * 0x10 + DAT_800b47c4) = uVar5 | uVar6;
      }
      if ((bVar2) || ((uVar9 & 2) != 0)) {
        uVar6 = 0;
        uVar5 = (arg->volume).right & 0x7fff;
        if ((bVar2) || ((uVar9 & 8) != 0)) {
          switch((int)(((ushort)(arg->volmode).right - 1) * 0x10000) >> 0x10) {
          case 0:
            uVar6 = 0x8000;
            break;
          case 1:
            uVar6 = 0x9000;
            break;
          case 2:
            uVar6 = 0xa000;
            break;
          case 3:
            uVar6 = 0xb000;
            break;
          case 4:
            uVar6 = 0xc000;
            break;
          case 5:
            uVar6 = 0xd000;
            break;
          case 6:
            uVar6 = 0xe000;
          }
        }
        if (uVar6 != 0) {
          sVar1 = (arg->volume).right;
          if (0x7f < sVar1) {
            S_SVA_OBJ_280(uVar6,0x7f);
            return;
          }
          if (sVar1 < 0) {
            uVar5 = 0;
          }
        }
        *(ushort *)(uVar10 * 0x10 + DAT_800b47c4 + 2) = uVar5 | uVar6;
      }
      if ((bVar2) || ((uVar9 & 0x80) != 0)) {
        _spu_FsetRXXa(uVar10 << 3 | 3,arg->addr);
      }
      if ((bVar2) || ((uVar9 & 0x10000) != 0)) {
        _spu_FsetRXXa(uVar10 << 3 | 7,arg->loop_addr);
      }
      if ((bVar2) || ((uVar9 & 0x20000) != 0)) {
        *(ushort *)(uVar10 * 0x10 + DAT_800b47c4 + 8) = arg->adsr1;
      }
      if ((bVar2) || ((uVar9 & 0x40000) != 0)) {
        *(ushort *)(uVar10 * 0x10 + DAT_800b47c4 + 10) = arg->adsr2;
      }
      if ((bVar2) || ((uVar9 & 0x800) != 0)) {
        uVar7 = (uint)arg->ar;
        if (0x7f < uVar7) {
          uVar7 = 0x7f;
        }
        uVar8 = 0;
        if (((bVar2) || ((uVar9 & 0x100) != 0)) && (arg->a_mode == 5)) {
          uVar8 = 0x80;
        }
        iVar4 = uVar10 * 0x10 + DAT_800b47c4;
        *(ushort *)(iVar4 + 8) = *(ushort *)(iVar4 + 8) & 0xff | (ushort)((uVar7 | uVar8) << 8);
      }
      if ((bVar2) || ((uVar9 & 0x1000) != 0)) {
        uVar7 = (uint)arg->dr;
        if (0xf < uVar7) {
          uVar7 = 0xf;
        }
        iVar4 = uVar10 * 0x10 + DAT_800b47c4;
        *(ushort *)(iVar4 + 8) = *(ushort *)(iVar4 + 8) & 0xff0f | (ushort)(uVar7 << 4);
      }
      if ((bVar2) || ((uVar9 & 0x2000) != 0)) {
        uVar7 = (uint)arg->sr;
        if (0x7f < uVar7) {
          uVar7 = 0x7f;
        }
        uVar8 = 0x100;
        if ((bVar2) || ((uVar9 & 0x200) != 0)) {
          iVar4 = arg->s_mode;
          if (iVar4 == 5) {
            S_SVA_OBJ_480();
            return;
          }
          if (iVar4 < 6) {
            if (iVar4 == 1) {
              S_SVA_OBJ_480();
              return;
            }
            S_SVA_OBJ_480();
            return;
          }
          if (iVar4 != 7) {
            S_SVA_OBJ_480();
            return;
          }
          uVar8 = 0x300;
        }
        iVar4 = uVar10 * 0x10 + DAT_800b47c4;
        *(ushort *)(iVar4 + 10) = *(ushort *)(iVar4 + 10) & 0x3f | (ushort)((uVar7 | uVar8) << 6);
      }
      if ((bVar2) || ((uVar9 & 0x4000) != 0)) {
        uVar6 = arg->rr;
        if (0x1f < uVar6) {
          uVar6 = 0x1f;
        }
        uVar5 = 0;
        if ((((bVar2) || ((uVar9 & 0x400) != 0)) && (arg->r_mode != 3)) && (arg->r_mode == 7)) {
          uVar5 = 0x20;
        }
        iVar4 = uVar10 * 0x10 + DAT_800b47c4;
        *(ushort *)(iVar4 + 10) = *(ushort *)(iVar4 + 10) & 0xffc0 | uVar6 | uVar5;
      }
      if ((bVar2) || ((uVar9 & 0x8000) != 0)) {
        uVar6 = arg->sl;
        if (0xf < uVar6) {
          uVar6 = 0xf;
        }
        iVar4 = uVar10 * 0x10 + DAT_800b47c4;
        *(ushort *)(iVar4 + 8) = *(ushort *)(iVar4 + 8) & 0xfff0 | uVar6;
      }
    }
    uVar10 = uVar10 + 1;
    puVar11 = puVar11 + 1;
    if (0x17 < (int)uVar10) {
      S_SVA_OBJ_5C0();
      return;
    }
  } while( true );
}



/* 800a19d4 */
/* existing catalogue symbol. switch dispatch / loop / invokes S_SVA_OBJ_1A0, S_SVA_OBJ_280, S_SVA_OBJ_480, S_SVA_OBJ_5C0, _spu_FsetRXXa, _spu_note2pitch */


void S_SVA_OBJ_13C(undefined4 param_1,ushort param_2)

{
  undefined2 uVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  uint *unaff_s0;
  uint unaff_s1;
  int unaff_s2;
  uint unaff_s3;
  uint unaff_s4;
  ushort *unaff_s5;
  
code_r0x800a19d4:
  uVar4 = 0x8000;
  goto S_SVA_OBJ_170;
  do {
    switch((int)((*(ushort *)(unaff_s0 + 3) - 1) * 0x10000) >> 0x10) {
    case 0:
      goto code_r0x800a19d4;
    case 1:
      uVar4 = 0x9000;
    default:
S_SVA_OBJ_170:
      do {
        if (uVar4 != 0) {
          if (0x7f < *(short *)(unaff_s0 + 2)) {
            S_SVA_OBJ_1A0(uVar4,0x7f);
            return;
          }
          if (*(short *)(unaff_s0 + 2) < 0) {
            param_2 = 0;
          }
        }
        *(ushort *)(unaff_s3 * 2 + DAT_800b47c4) = param_2 | uVar4;
        do {
          if ((unaff_s2 != 0) || ((unaff_s1 & 2) != 0)) {
            uVar4 = 0;
            uVar3 = *(ushort *)((int)unaff_s0 + 10) & 0x7fff;
            if ((unaff_s2 != 0) || ((unaff_s1 & 8) != 0)) {
              switch((int)((*(ushort *)((int)unaff_s0 + 0xe) - 1) * 0x10000) >> 0x10) {
              case 0:
                uVar4 = 0x8000;
                break;
              case 1:
                uVar4 = 0x9000;
                break;
              case 2:
                uVar4 = 0xa000;
                break;
              case 3:
                uVar4 = 0xb000;
                break;
              case 4:
                uVar4 = 0xc000;
                break;
              case 5:
                uVar4 = 0xd000;
                break;
              case 6:
                uVar4 = 0xe000;
              }
            }
            if (uVar4 != 0) {
              if (0x7f < *(short *)((int)unaff_s0 + 10)) {
                S_SVA_OBJ_280(uVar4,0x7f);
                return;
              }
              if (*(short *)((int)unaff_s0 + 10) < 0) {
                uVar3 = 0;
              }
            }
            *(ushort *)(unaff_s3 * 2 + DAT_800b47c4 + 2) = uVar3 | uVar4;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x800) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xc);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0;
            if (((unaff_s2 != 0) || ((unaff_s1 & 0x100) != 0)) && (unaff_s0[9] == 5)) {
              uVar6 = 0x80;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff0f | (ushort)(uVar5 << 4);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x2000) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xd);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0x100;
            if ((unaff_s2 != 0) || ((unaff_s1 & 0x200) != 0)) {
              uVar6 = unaff_s0[10];
              if (uVar6 == 5) {
                S_SVA_OBJ_480();
                return;
              }
              if ((int)uVar6 < 6) {
                if (uVar6 == 1) {
                  S_SVA_OBJ_480();
                  return;
                }
                S_SVA_OBJ_480();
                return;
              }
              if (uVar6 != 7) {
                S_SVA_OBJ_480();
                return;
              }
              uVar6 = 0x300;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) =
                 *(ushort *)(iVar2 + 10) & 0x3f | (ushort)((uVar5 | uVar6) << 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x4000) != 0)) {
            uVar4 = *(ushort *)((int)unaff_s0 + 0x36);
            if (0x1f < uVar4) {
              uVar4 = 0x1f;
            }
            uVar3 = 0;
            if ((((unaff_s2 != 0) || ((unaff_s1 & 0x400) != 0)) && (unaff_s0[0xb] != 3)) &&
               (unaff_s0[0xb] == 7)) {
              uVar3 = 0x20;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xfff0 | uVar4;
          }
          do {
            unaff_s4 = unaff_s4 + 1;
            unaff_s5 = unaff_s5 + 1;
            if (0x17 < (int)unaff_s4) {
              S_SVA_OBJ_5C0();
              return;
            }
          } while ((*unaff_s0 & 1 << (unaff_s4 & 0x1f)) == 0);
          unaff_s3 = unaff_s4 * 8;
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10) != 0)) {
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = uVar1;
          }
        } while ((unaff_s2 == 0) && ((unaff_s1 & 1) == 0));
        uVar4 = 0;
        param_2 = *(ushort *)(unaff_s0 + 2) & 0x7fff;
      } while ((unaff_s2 == 0) && ((unaff_s1 & 4) == 0));
      break;
    case 2:
      uVar4 = 0xa000;
      break;
    case 3:
      uVar4 = 0xb000;
      break;
    case 4:
      uVar4 = 0xc000;
      break;
    case 5:
      uVar4 = 0xd000;
      break;
    case 6:
      uVar4 = 0xe000;
      break;
    }
  } while( true );
}



/* 800a19dc */
/* existing catalogue symbol. switch dispatch / loop / invokes S_SVA_OBJ_1A0, S_SVA_OBJ_280, S_SVA_OBJ_480, S_SVA_OBJ_5C0, _spu_FsetRXXa, _spu_note2pitch */


void S_SVA_OBJ_144(undefined4 param_1,ushort param_2)

{
  undefined2 uVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  uint *unaff_s0;
  uint unaff_s1;
  int unaff_s2;
  uint unaff_s3;
  uint unaff_s4;
  ushort *unaff_s5;
  
code_r0x800a19dc:
  uVar4 = 0x9000;
  goto S_SVA_OBJ_170;
  do {
    switch((int)((*(ushort *)(unaff_s0 + 3) - 1) * 0x10000) >> 0x10) {
    case 0:
      uVar4 = 0x8000;
    default:
S_SVA_OBJ_170:
      do {
        if (uVar4 != 0) {
          if (0x7f < *(short *)(unaff_s0 + 2)) {
            S_SVA_OBJ_1A0(uVar4,0x7f);
            return;
          }
          if (*(short *)(unaff_s0 + 2) < 0) {
            param_2 = 0;
          }
        }
        *(ushort *)(unaff_s3 * 2 + DAT_800b47c4) = param_2 | uVar4;
        do {
          if ((unaff_s2 != 0) || ((unaff_s1 & 2) != 0)) {
            uVar4 = 0;
            uVar3 = *(ushort *)((int)unaff_s0 + 10) & 0x7fff;
            if ((unaff_s2 != 0) || ((unaff_s1 & 8) != 0)) {
              switch((int)((*(ushort *)((int)unaff_s0 + 0xe) - 1) * 0x10000) >> 0x10) {
              case 0:
                uVar4 = 0x8000;
                break;
              case 1:
                uVar4 = 0x9000;
                break;
              case 2:
                uVar4 = 0xa000;
                break;
              case 3:
                uVar4 = 0xb000;
                break;
              case 4:
                uVar4 = 0xc000;
                break;
              case 5:
                uVar4 = 0xd000;
                break;
              case 6:
                uVar4 = 0xe000;
              }
            }
            if (uVar4 != 0) {
              if (0x7f < *(short *)((int)unaff_s0 + 10)) {
                S_SVA_OBJ_280(uVar4,0x7f);
                return;
              }
              if (*(short *)((int)unaff_s0 + 10) < 0) {
                uVar3 = 0;
              }
            }
            *(ushort *)(unaff_s3 * 2 + DAT_800b47c4 + 2) = uVar3 | uVar4;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x800) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xc);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0;
            if (((unaff_s2 != 0) || ((unaff_s1 & 0x100) != 0)) && (unaff_s0[9] == 5)) {
              uVar6 = 0x80;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff0f | (ushort)(uVar5 << 4);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x2000) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xd);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0x100;
            if ((unaff_s2 != 0) || ((unaff_s1 & 0x200) != 0)) {
              uVar6 = unaff_s0[10];
              if (uVar6 == 5) {
                S_SVA_OBJ_480();
                return;
              }
              if ((int)uVar6 < 6) {
                if (uVar6 == 1) {
                  S_SVA_OBJ_480();
                  return;
                }
                S_SVA_OBJ_480();
                return;
              }
              if (uVar6 != 7) {
                S_SVA_OBJ_480();
                return;
              }
              uVar6 = 0x300;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) =
                 *(ushort *)(iVar2 + 10) & 0x3f | (ushort)((uVar5 | uVar6) << 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x4000) != 0)) {
            uVar4 = *(ushort *)((int)unaff_s0 + 0x36);
            if (0x1f < uVar4) {
              uVar4 = 0x1f;
            }
            uVar3 = 0;
            if ((((unaff_s2 != 0) || ((unaff_s1 & 0x400) != 0)) && (unaff_s0[0xb] != 3)) &&
               (unaff_s0[0xb] == 7)) {
              uVar3 = 0x20;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xfff0 | uVar4;
          }
          do {
            unaff_s4 = unaff_s4 + 1;
            unaff_s5 = unaff_s5 + 1;
            if (0x17 < (int)unaff_s4) {
              S_SVA_OBJ_5C0();
              return;
            }
          } while ((*unaff_s0 & 1 << (unaff_s4 & 0x1f)) == 0);
          unaff_s3 = unaff_s4 * 8;
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10) != 0)) {
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = uVar1;
          }
        } while ((unaff_s2 == 0) && ((unaff_s1 & 1) == 0));
        uVar4 = 0;
        param_2 = *(ushort *)(unaff_s0 + 2) & 0x7fff;
      } while ((unaff_s2 == 0) && ((unaff_s1 & 4) == 0));
      break;
    case 1:
      goto code_r0x800a19dc;
    case 2:
      uVar4 = 0xa000;
      break;
    case 3:
      uVar4 = 0xb000;
      break;
    case 4:
      uVar4 = 0xc000;
      break;
    case 5:
      uVar4 = 0xd000;
      break;
    case 6:
      uVar4 = 0xe000;
      break;
    }
  } while( true );
}



/* 800a19e4 */
/* existing catalogue symbol. switch dispatch / loop / invokes S_SVA_OBJ_1A0, S_SVA_OBJ_280, S_SVA_OBJ_480, S_SVA_OBJ_5C0, _spu_FsetRXXa, _spu_note2pitch */


void S_SVA_OBJ_14C(undefined4 param_1,ushort param_2)

{
  undefined2 uVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  uint *unaff_s0;
  uint unaff_s1;
  int unaff_s2;
  uint unaff_s3;
  uint unaff_s4;
  ushort *unaff_s5;
  
code_r0x800a19e4:
  uVar4 = 0xa000;
  goto S_SVA_OBJ_170;
  do {
    switch((int)((*(ushort *)(unaff_s0 + 3) - 1) * 0x10000) >> 0x10) {
    case 0:
      uVar4 = 0x8000;
    default:
S_SVA_OBJ_170:
      do {
        if (uVar4 != 0) {
          if (0x7f < *(short *)(unaff_s0 + 2)) {
            S_SVA_OBJ_1A0(uVar4,0x7f);
            return;
          }
          if (*(short *)(unaff_s0 + 2) < 0) {
            param_2 = 0;
          }
        }
        *(ushort *)(unaff_s3 * 2 + DAT_800b47c4) = param_2 | uVar4;
        do {
          if ((unaff_s2 != 0) || ((unaff_s1 & 2) != 0)) {
            uVar4 = 0;
            uVar3 = *(ushort *)((int)unaff_s0 + 10) & 0x7fff;
            if ((unaff_s2 != 0) || ((unaff_s1 & 8) != 0)) {
              switch((int)((*(ushort *)((int)unaff_s0 + 0xe) - 1) * 0x10000) >> 0x10) {
              case 0:
                uVar4 = 0x8000;
                break;
              case 1:
                uVar4 = 0x9000;
                break;
              case 2:
                uVar4 = 0xa000;
                break;
              case 3:
                uVar4 = 0xb000;
                break;
              case 4:
                uVar4 = 0xc000;
                break;
              case 5:
                uVar4 = 0xd000;
                break;
              case 6:
                uVar4 = 0xe000;
              }
            }
            if (uVar4 != 0) {
              if (0x7f < *(short *)((int)unaff_s0 + 10)) {
                S_SVA_OBJ_280(uVar4,0x7f);
                return;
              }
              if (*(short *)((int)unaff_s0 + 10) < 0) {
                uVar3 = 0;
              }
            }
            *(ushort *)(unaff_s3 * 2 + DAT_800b47c4 + 2) = uVar3 | uVar4;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x800) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xc);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0;
            if (((unaff_s2 != 0) || ((unaff_s1 & 0x100) != 0)) && (unaff_s0[9] == 5)) {
              uVar6 = 0x80;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff0f | (ushort)(uVar5 << 4);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x2000) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xd);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0x100;
            if ((unaff_s2 != 0) || ((unaff_s1 & 0x200) != 0)) {
              uVar6 = unaff_s0[10];
              if (uVar6 == 5) {
                S_SVA_OBJ_480();
                return;
              }
              if ((int)uVar6 < 6) {
                if (uVar6 == 1) {
                  S_SVA_OBJ_480();
                  return;
                }
                S_SVA_OBJ_480();
                return;
              }
              if (uVar6 != 7) {
                S_SVA_OBJ_480();
                return;
              }
              uVar6 = 0x300;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) =
                 *(ushort *)(iVar2 + 10) & 0x3f | (ushort)((uVar5 | uVar6) << 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x4000) != 0)) {
            uVar4 = *(ushort *)((int)unaff_s0 + 0x36);
            if (0x1f < uVar4) {
              uVar4 = 0x1f;
            }
            uVar3 = 0;
            if ((((unaff_s2 != 0) || ((unaff_s1 & 0x400) != 0)) && (unaff_s0[0xb] != 3)) &&
               (unaff_s0[0xb] == 7)) {
              uVar3 = 0x20;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xfff0 | uVar4;
          }
          do {
            unaff_s4 = unaff_s4 + 1;
            unaff_s5 = unaff_s5 + 1;
            if (0x17 < (int)unaff_s4) {
              S_SVA_OBJ_5C0();
              return;
            }
          } while ((*unaff_s0 & 1 << (unaff_s4 & 0x1f)) == 0);
          unaff_s3 = unaff_s4 * 8;
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10) != 0)) {
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = uVar1;
          }
        } while ((unaff_s2 == 0) && ((unaff_s1 & 1) == 0));
        uVar4 = 0;
        param_2 = *(ushort *)(unaff_s0 + 2) & 0x7fff;
      } while ((unaff_s2 == 0) && ((unaff_s1 & 4) == 0));
      break;
    case 1:
      uVar4 = 0x9000;
      break;
    case 2:
      goto code_r0x800a19e4;
    case 3:
      uVar4 = 0xb000;
      break;
    case 4:
      uVar4 = 0xc000;
      break;
    case 5:
      uVar4 = 0xd000;
      break;
    case 6:
      uVar4 = 0xe000;
      break;
    }
  } while( true );
}



/* 800a19ec */
/* existing catalogue symbol. switch dispatch / loop / invokes S_SVA_OBJ_1A0, S_SVA_OBJ_280, S_SVA_OBJ_480, S_SVA_OBJ_5C0, _spu_FsetRXXa, _spu_note2pitch */


void S_SVA_OBJ_154(undefined4 param_1,ushort param_2)

{
  undefined2 uVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  uint *unaff_s0;
  uint unaff_s1;
  int unaff_s2;
  uint unaff_s3;
  uint unaff_s4;
  ushort *unaff_s5;
  
code_r0x800a19ec:
  uVar4 = 0xb000;
  goto S_SVA_OBJ_170;
  do {
    switch((int)((*(ushort *)(unaff_s0 + 3) - 1) * 0x10000) >> 0x10) {
    case 0:
      uVar4 = 0x8000;
    default:
S_SVA_OBJ_170:
      do {
        if (uVar4 != 0) {
          if (0x7f < *(short *)(unaff_s0 + 2)) {
            S_SVA_OBJ_1A0(uVar4,0x7f);
            return;
          }
          if (*(short *)(unaff_s0 + 2) < 0) {
            param_2 = 0;
          }
        }
        *(ushort *)(unaff_s3 * 2 + DAT_800b47c4) = param_2 | uVar4;
        do {
          if ((unaff_s2 != 0) || ((unaff_s1 & 2) != 0)) {
            uVar4 = 0;
            uVar3 = *(ushort *)((int)unaff_s0 + 10) & 0x7fff;
            if ((unaff_s2 != 0) || ((unaff_s1 & 8) != 0)) {
              switch((int)((*(ushort *)((int)unaff_s0 + 0xe) - 1) * 0x10000) >> 0x10) {
              case 0:
                uVar4 = 0x8000;
                break;
              case 1:
                uVar4 = 0x9000;
                break;
              case 2:
                uVar4 = 0xa000;
                break;
              case 3:
                uVar4 = 0xb000;
                break;
              case 4:
                uVar4 = 0xc000;
                break;
              case 5:
                uVar4 = 0xd000;
                break;
              case 6:
                uVar4 = 0xe000;
              }
            }
            if (uVar4 != 0) {
              if (0x7f < *(short *)((int)unaff_s0 + 10)) {
                S_SVA_OBJ_280(uVar4,0x7f);
                return;
              }
              if (*(short *)((int)unaff_s0 + 10) < 0) {
                uVar3 = 0;
              }
            }
            *(ushort *)(unaff_s3 * 2 + DAT_800b47c4 + 2) = uVar3 | uVar4;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x800) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xc);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0;
            if (((unaff_s2 != 0) || ((unaff_s1 & 0x100) != 0)) && (unaff_s0[9] == 5)) {
              uVar6 = 0x80;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff0f | (ushort)(uVar5 << 4);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x2000) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xd);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0x100;
            if ((unaff_s2 != 0) || ((unaff_s1 & 0x200) != 0)) {
              uVar6 = unaff_s0[10];
              if (uVar6 == 5) {
                S_SVA_OBJ_480();
                return;
              }
              if ((int)uVar6 < 6) {
                if (uVar6 == 1) {
                  S_SVA_OBJ_480();
                  return;
                }
                S_SVA_OBJ_480();
                return;
              }
              if (uVar6 != 7) {
                S_SVA_OBJ_480();
                return;
              }
              uVar6 = 0x300;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) =
                 *(ushort *)(iVar2 + 10) & 0x3f | (ushort)((uVar5 | uVar6) << 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x4000) != 0)) {
            uVar4 = *(ushort *)((int)unaff_s0 + 0x36);
            if (0x1f < uVar4) {
              uVar4 = 0x1f;
            }
            uVar3 = 0;
            if ((((unaff_s2 != 0) || ((unaff_s1 & 0x400) != 0)) && (unaff_s0[0xb] != 3)) &&
               (unaff_s0[0xb] == 7)) {
              uVar3 = 0x20;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xfff0 | uVar4;
          }
          do {
            unaff_s4 = unaff_s4 + 1;
            unaff_s5 = unaff_s5 + 1;
            if (0x17 < (int)unaff_s4) {
              S_SVA_OBJ_5C0();
              return;
            }
          } while ((*unaff_s0 & 1 << (unaff_s4 & 0x1f)) == 0);
          unaff_s3 = unaff_s4 * 8;
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10) != 0)) {
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = uVar1;
          }
        } while ((unaff_s2 == 0) && ((unaff_s1 & 1) == 0));
        uVar4 = 0;
        param_2 = *(ushort *)(unaff_s0 + 2) & 0x7fff;
      } while ((unaff_s2 == 0) && ((unaff_s1 & 4) == 0));
      break;
    case 1:
      uVar4 = 0x9000;
      break;
    case 2:
      uVar4 = 0xa000;
      break;
    case 3:
      goto code_r0x800a19ec;
    case 4:
      uVar4 = 0xc000;
      break;
    case 5:
      uVar4 = 0xd000;
      break;
    case 6:
      uVar4 = 0xe000;
      break;
    }
  } while( true );
}



/* 800a19f4 */
/* existing catalogue symbol. switch dispatch / loop / invokes S_SVA_OBJ_1A0, S_SVA_OBJ_280, S_SVA_OBJ_480, S_SVA_OBJ_5C0, _spu_FsetRXXa, _spu_note2pitch */


void S_SVA_OBJ_15C(undefined4 param_1,ushort param_2)

{
  undefined2 uVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  uint *unaff_s0;
  uint unaff_s1;
  int unaff_s2;
  uint unaff_s3;
  uint unaff_s4;
  ushort *unaff_s5;
  
code_r0x800a19f4:
  uVar4 = 0xc000;
  goto S_SVA_OBJ_170;
  do {
    switch((int)((*(ushort *)(unaff_s0 + 3) - 1) * 0x10000) >> 0x10) {
    case 0:
      uVar4 = 0x8000;
    default:
S_SVA_OBJ_170:
      do {
        if (uVar4 != 0) {
          if (0x7f < *(short *)(unaff_s0 + 2)) {
            S_SVA_OBJ_1A0(uVar4,0x7f);
            return;
          }
          if (*(short *)(unaff_s0 + 2) < 0) {
            param_2 = 0;
          }
        }
        *(ushort *)(unaff_s3 * 2 + DAT_800b47c4) = param_2 | uVar4;
        do {
          if ((unaff_s2 != 0) || ((unaff_s1 & 2) != 0)) {
            uVar4 = 0;
            uVar3 = *(ushort *)((int)unaff_s0 + 10) & 0x7fff;
            if ((unaff_s2 != 0) || ((unaff_s1 & 8) != 0)) {
              switch((int)((*(ushort *)((int)unaff_s0 + 0xe) - 1) * 0x10000) >> 0x10) {
              case 0:
                uVar4 = 0x8000;
                break;
              case 1:
                uVar4 = 0x9000;
                break;
              case 2:
                uVar4 = 0xa000;
                break;
              case 3:
                uVar4 = 0xb000;
                break;
              case 4:
                uVar4 = 0xc000;
                break;
              case 5:
                uVar4 = 0xd000;
                break;
              case 6:
                uVar4 = 0xe000;
              }
            }
            if (uVar4 != 0) {
              if (0x7f < *(short *)((int)unaff_s0 + 10)) {
                S_SVA_OBJ_280(uVar4,0x7f);
                return;
              }
              if (*(short *)((int)unaff_s0 + 10) < 0) {
                uVar3 = 0;
              }
            }
            *(ushort *)(unaff_s3 * 2 + DAT_800b47c4 + 2) = uVar3 | uVar4;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x800) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xc);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0;
            if (((unaff_s2 != 0) || ((unaff_s1 & 0x100) != 0)) && (unaff_s0[9] == 5)) {
              uVar6 = 0x80;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff0f | (ushort)(uVar5 << 4);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x2000) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xd);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0x100;
            if ((unaff_s2 != 0) || ((unaff_s1 & 0x200) != 0)) {
              uVar6 = unaff_s0[10];
              if (uVar6 == 5) {
                S_SVA_OBJ_480();
                return;
              }
              if ((int)uVar6 < 6) {
                if (uVar6 == 1) {
                  S_SVA_OBJ_480();
                  return;
                }
                S_SVA_OBJ_480();
                return;
              }
              if (uVar6 != 7) {
                S_SVA_OBJ_480();
                return;
              }
              uVar6 = 0x300;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) =
                 *(ushort *)(iVar2 + 10) & 0x3f | (ushort)((uVar5 | uVar6) << 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x4000) != 0)) {
            uVar4 = *(ushort *)((int)unaff_s0 + 0x36);
            if (0x1f < uVar4) {
              uVar4 = 0x1f;
            }
            uVar3 = 0;
            if ((((unaff_s2 != 0) || ((unaff_s1 & 0x400) != 0)) && (unaff_s0[0xb] != 3)) &&
               (unaff_s0[0xb] == 7)) {
              uVar3 = 0x20;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xfff0 | uVar4;
          }
          do {
            unaff_s4 = unaff_s4 + 1;
            unaff_s5 = unaff_s5 + 1;
            if (0x17 < (int)unaff_s4) {
              S_SVA_OBJ_5C0();
              return;
            }
          } while ((*unaff_s0 & 1 << (unaff_s4 & 0x1f)) == 0);
          unaff_s3 = unaff_s4 * 8;
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10) != 0)) {
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = uVar1;
          }
        } while ((unaff_s2 == 0) && ((unaff_s1 & 1) == 0));
        uVar4 = 0;
        param_2 = *(ushort *)(unaff_s0 + 2) & 0x7fff;
      } while ((unaff_s2 == 0) && ((unaff_s1 & 4) == 0));
      break;
    case 1:
      uVar4 = 0x9000;
      break;
    case 2:
      uVar4 = 0xa000;
      break;
    case 3:
      uVar4 = 0xb000;
      break;
    case 4:
      goto code_r0x800a19f4;
    case 5:
      uVar4 = 0xd000;
      break;
    case 6:
      uVar4 = 0xe000;
      break;
    }
  } while( true );
}



/* 800a19fc */
/* existing catalogue symbol. switch dispatch / loop / invokes S_SVA_OBJ_1A0, S_SVA_OBJ_280, S_SVA_OBJ_480, S_SVA_OBJ_5C0, _spu_FsetRXXa, _spu_note2pitch */


void S_SVA_OBJ_164(undefined4 param_1,ushort param_2)

{
  undefined2 uVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  uint *unaff_s0;
  uint unaff_s1;
  int unaff_s2;
  uint unaff_s3;
  uint unaff_s4;
  ushort *unaff_s5;
  
code_r0x800a19fc:
  uVar4 = 0xd000;
  goto S_SVA_OBJ_170;
  do {
    switch((int)((*(ushort *)(unaff_s0 + 3) - 1) * 0x10000) >> 0x10) {
    case 0:
      uVar4 = 0x8000;
    default:
S_SVA_OBJ_170:
      do {
        if (uVar4 != 0) {
          if (0x7f < *(short *)(unaff_s0 + 2)) {
            S_SVA_OBJ_1A0(uVar4,0x7f);
            return;
          }
          if (*(short *)(unaff_s0 + 2) < 0) {
            param_2 = 0;
          }
        }
        *(ushort *)(unaff_s3 * 2 + DAT_800b47c4) = param_2 | uVar4;
        do {
          if ((unaff_s2 != 0) || ((unaff_s1 & 2) != 0)) {
            uVar4 = 0;
            uVar3 = *(ushort *)((int)unaff_s0 + 10) & 0x7fff;
            if ((unaff_s2 != 0) || ((unaff_s1 & 8) != 0)) {
              switch((int)((*(ushort *)((int)unaff_s0 + 0xe) - 1) * 0x10000) >> 0x10) {
              case 0:
                uVar4 = 0x8000;
                break;
              case 1:
                uVar4 = 0x9000;
                break;
              case 2:
                uVar4 = 0xa000;
                break;
              case 3:
                uVar4 = 0xb000;
                break;
              case 4:
                uVar4 = 0xc000;
                break;
              case 5:
                uVar4 = 0xd000;
                break;
              case 6:
                uVar4 = 0xe000;
              }
            }
            if (uVar4 != 0) {
              if (0x7f < *(short *)((int)unaff_s0 + 10)) {
                S_SVA_OBJ_280(uVar4,0x7f);
                return;
              }
              if (*(short *)((int)unaff_s0 + 10) < 0) {
                uVar3 = 0;
              }
            }
            *(ushort *)(unaff_s3 * 2 + DAT_800b47c4 + 2) = uVar3 | uVar4;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x800) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xc);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0;
            if (((unaff_s2 != 0) || ((unaff_s1 & 0x100) != 0)) && (unaff_s0[9] == 5)) {
              uVar6 = 0x80;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff0f | (ushort)(uVar5 << 4);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x2000) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xd);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0x100;
            if ((unaff_s2 != 0) || ((unaff_s1 & 0x200) != 0)) {
              uVar6 = unaff_s0[10];
              if (uVar6 == 5) {
                S_SVA_OBJ_480();
                return;
              }
              if ((int)uVar6 < 6) {
                if (uVar6 == 1) {
                  S_SVA_OBJ_480();
                  return;
                }
                S_SVA_OBJ_480();
                return;
              }
              if (uVar6 != 7) {
                S_SVA_OBJ_480();
                return;
              }
              uVar6 = 0x300;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) =
                 *(ushort *)(iVar2 + 10) & 0x3f | (ushort)((uVar5 | uVar6) << 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x4000) != 0)) {
            uVar4 = *(ushort *)((int)unaff_s0 + 0x36);
            if (0x1f < uVar4) {
              uVar4 = 0x1f;
            }
            uVar3 = 0;
            if ((((unaff_s2 != 0) || ((unaff_s1 & 0x400) != 0)) && (unaff_s0[0xb] != 3)) &&
               (unaff_s0[0xb] == 7)) {
              uVar3 = 0x20;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xfff0 | uVar4;
          }
          do {
            unaff_s4 = unaff_s4 + 1;
            unaff_s5 = unaff_s5 + 1;
            if (0x17 < (int)unaff_s4) {
              S_SVA_OBJ_5C0();
              return;
            }
          } while ((*unaff_s0 & 1 << (unaff_s4 & 0x1f)) == 0);
          unaff_s3 = unaff_s4 * 8;
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10) != 0)) {
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = uVar1;
          }
        } while ((unaff_s2 == 0) && ((unaff_s1 & 1) == 0));
        uVar4 = 0;
        param_2 = *(ushort *)(unaff_s0 + 2) & 0x7fff;
      } while ((unaff_s2 == 0) && ((unaff_s1 & 4) == 0));
      break;
    case 1:
      uVar4 = 0x9000;
      break;
    case 2:
      uVar4 = 0xa000;
      break;
    case 3:
      uVar4 = 0xb000;
      break;
    case 4:
      uVar4 = 0xc000;
      break;
    case 5:
      goto code_r0x800a19fc;
    case 6:
      uVar4 = 0xe000;
      break;
    }
  } while( true );
}



/* 800a1a04 */
/* existing catalogue symbol. switch dispatch / loop / invokes S_SVA_OBJ_1A0, S_SVA_OBJ_280, S_SVA_OBJ_480, S_SVA_OBJ_5C0, _spu_FsetRXXa, _spu_note2pitch */


void S_SVA_OBJ_16C(undefined4 param_1,ushort param_2)

{
  undefined2 uVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  uint *unaff_s0;
  uint unaff_s1;
  int unaff_s2;
  uint unaff_s3;
  uint unaff_s4;
  ushort *unaff_s5;
  
code_r0x800a1a04:
  uVar4 = 0xe000;
  goto S_SVA_OBJ_170;
  do {
    switch((int)((*(ushort *)(unaff_s0 + 3) - 1) * 0x10000) >> 0x10) {
    case 0:
      uVar4 = 0x8000;
    default:
S_SVA_OBJ_170:
      do {
        if (uVar4 != 0) {
          if (0x7f < *(short *)(unaff_s0 + 2)) {
            S_SVA_OBJ_1A0(uVar4,0x7f);
            return;
          }
          if (*(short *)(unaff_s0 + 2) < 0) {
            param_2 = 0;
          }
        }
        *(ushort *)(unaff_s3 * 2 + DAT_800b47c4) = param_2 | uVar4;
        do {
          if ((unaff_s2 != 0) || ((unaff_s1 & 2) != 0)) {
            uVar4 = 0;
            uVar3 = *(ushort *)((int)unaff_s0 + 10) & 0x7fff;
            if ((unaff_s2 != 0) || ((unaff_s1 & 8) != 0)) {
              switch((int)((*(ushort *)((int)unaff_s0 + 0xe) - 1) * 0x10000) >> 0x10) {
              case 0:
                uVar4 = 0x8000;
                break;
              case 1:
                uVar4 = 0x9000;
                break;
              case 2:
                uVar4 = 0xa000;
                break;
              case 3:
                uVar4 = 0xb000;
                break;
              case 4:
                uVar4 = 0xc000;
                break;
              case 5:
                uVar4 = 0xd000;
                break;
              case 6:
                uVar4 = 0xe000;
              }
            }
            if (uVar4 != 0) {
              if (0x7f < *(short *)((int)unaff_s0 + 10)) {
                S_SVA_OBJ_280(uVar4,0x7f);
                return;
              }
              if (*(short *)((int)unaff_s0 + 10) < 0) {
                uVar3 = 0;
              }
            }
            *(ushort *)(unaff_s3 * 2 + DAT_800b47c4 + 2) = uVar3 | uVar4;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x800) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xc);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0;
            if (((unaff_s2 != 0) || ((unaff_s1 & 0x100) != 0)) && (unaff_s0[9] == 5)) {
              uVar6 = 0x80;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff0f | (ushort)(uVar5 << 4);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x2000) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xd);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0x100;
            if ((unaff_s2 != 0) || ((unaff_s1 & 0x200) != 0)) {
              uVar6 = unaff_s0[10];
              if (uVar6 == 5) {
                S_SVA_OBJ_480();
                return;
              }
              if ((int)uVar6 < 6) {
                if (uVar6 == 1) {
                  S_SVA_OBJ_480();
                  return;
                }
                S_SVA_OBJ_480();
                return;
              }
              if (uVar6 != 7) {
                S_SVA_OBJ_480();
                return;
              }
              uVar6 = 0x300;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) =
                 *(ushort *)(iVar2 + 10) & 0x3f | (ushort)((uVar5 | uVar6) << 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x4000) != 0)) {
            uVar4 = *(ushort *)((int)unaff_s0 + 0x36);
            if (0x1f < uVar4) {
              uVar4 = 0x1f;
            }
            uVar3 = 0;
            if ((((unaff_s2 != 0) || ((unaff_s1 & 0x400) != 0)) && (unaff_s0[0xb] != 3)) &&
               (unaff_s0[0xb] == 7)) {
              uVar3 = 0x20;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xfff0 | uVar4;
          }
          do {
            unaff_s4 = unaff_s4 + 1;
            unaff_s5 = unaff_s5 + 1;
            if (0x17 < (int)unaff_s4) {
              S_SVA_OBJ_5C0();
              return;
            }
          } while ((*unaff_s0 & 1 << (unaff_s4 & 0x1f)) == 0);
          unaff_s3 = unaff_s4 * 8;
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10) != 0)) {
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = uVar1;
          }
        } while ((unaff_s2 == 0) && ((unaff_s1 & 1) == 0));
        uVar4 = 0;
        param_2 = *(ushort *)(unaff_s0 + 2) & 0x7fff;
      } while ((unaff_s2 == 0) && ((unaff_s1 & 4) == 0));
      break;
    case 1:
      uVar4 = 0x9000;
      break;
    case 2:
      uVar4 = 0xa000;
      break;
    case 3:
      uVar4 = 0xb000;
      break;
    case 4:
      uVar4 = 0xc000;
      break;
    case 5:
      uVar4 = 0xd000;
      break;
    case 6:
      goto code_r0x800a1a04;
    }
  } while( true );
}



/* 800a1a08 */
/* existing catalogue symbol. switch dispatch / loop / invokes S_SVA_OBJ_1A0, S_SVA_OBJ_280, S_SVA_OBJ_480, S_SVA_OBJ_5C0, _spu_FsetRXXa, _spu_note2pitch */


void S_SVA_OBJ_170(int param_1,ushort param_2)

{
  undefined2 uVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  uint *unaff_s0;
  uint unaff_s1;
  int unaff_s2;
  uint unaff_s3;
  uint unaff_s4;
  ushort *unaff_s5;
  
  do {
    if (param_1 != 0) {
      if (0x7f < *(short *)(unaff_s0 + 2)) {
        S_SVA_OBJ_1A0(param_1,0x7f);
        return;
      }
      if (*(short *)(unaff_s0 + 2) < 0) {
        param_2 = 0;
      }
    }
    *(ushort *)(unaff_s3 * 2 + DAT_800b47c4) = param_2 | (ushort)param_1;
    do {
      if ((unaff_s2 != 0) || ((unaff_s1 & 2) != 0)) {
        uVar4 = 0;
        uVar3 = *(ushort *)((int)unaff_s0 + 10) & 0x7fff;
        if ((unaff_s2 != 0) || ((unaff_s1 & 8) != 0)) {
          switch((int)((*(ushort *)((int)unaff_s0 + 0xe) - 1) * 0x10000) >> 0x10) {
          case 0:
            uVar4 = 0x8000;
            break;
          case 1:
            uVar4 = 0x9000;
            break;
          case 2:
            uVar4 = 0xa000;
            break;
          case 3:
            uVar4 = 0xb000;
            break;
          case 4:
            uVar4 = 0xc000;
            break;
          case 5:
            uVar4 = 0xd000;
            break;
          case 6:
            uVar4 = 0xe000;
          }
        }
        if (uVar4 != 0) {
          if (0x7f < *(short *)((int)unaff_s0 + 10)) {
            S_SVA_OBJ_280(uVar4,0x7f);
            return;
          }
          if (*(short *)((int)unaff_s0 + 10) < 0) {
            uVar3 = 0;
          }
        }
        *(ushort *)(unaff_s3 * 2 + DAT_800b47c4 + 2) = uVar3 | uVar4;
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
        _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
        _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
        *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
        *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x800) != 0)) {
        uVar5 = (uint)*(ushort *)(unaff_s0 + 0xc);
        if (0x7f < uVar5) {
          uVar5 = 0x7f;
        }
        uVar6 = 0;
        if (((unaff_s2 != 0) || ((unaff_s1 & 0x100) != 0)) && (unaff_s0[9] == 5)) {
          uVar6 = 0x80;
        }
        iVar2 = unaff_s3 * 2 + DAT_800b47c4;
        *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
        uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
        if (0xf < uVar5) {
          uVar5 = 0xf;
        }
        iVar2 = unaff_s3 * 2 + DAT_800b47c4;
        *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff0f | (ushort)(uVar5 << 4);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x2000) != 0)) {
        uVar5 = (uint)*(ushort *)(unaff_s0 + 0xd);
        if (0x7f < uVar5) {
          uVar5 = 0x7f;
        }
        uVar6 = 0x100;
        if ((unaff_s2 != 0) || ((unaff_s1 & 0x200) != 0)) {
          uVar6 = unaff_s0[10];
          if (uVar6 == 5) {
            S_SVA_OBJ_480();
            return;
          }
          if ((int)uVar6 < 6) {
            if (uVar6 == 1) {
              S_SVA_OBJ_480();
              return;
            }
            S_SVA_OBJ_480();
            return;
          }
          if (uVar6 != 7) {
            S_SVA_OBJ_480();
            return;
          }
          uVar6 = 0x300;
        }
        iVar2 = unaff_s3 * 2 + DAT_800b47c4;
        *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0x3f | (ushort)((uVar5 | uVar6) << 6);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x4000) != 0)) {
        uVar4 = *(ushort *)((int)unaff_s0 + 0x36);
        if (0x1f < uVar4) {
          uVar4 = 0x1f;
        }
        uVar3 = 0;
        if ((((unaff_s2 != 0) || ((unaff_s1 & 0x400) != 0)) && (unaff_s0[0xb] != 3)) &&
           (unaff_s0[0xb] == 7)) {
          uVar3 = 0x20;
        }
        iVar2 = unaff_s3 * 2 + DAT_800b47c4;
        *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
        uVar4 = *(ushort *)(unaff_s0 + 0xe);
        if (0xf < uVar4) {
          uVar4 = 0xf;
        }
        iVar2 = unaff_s3 * 2 + DAT_800b47c4;
        *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xfff0 | uVar4;
      }
      do {
        unaff_s4 = unaff_s4 + 1;
        unaff_s5 = unaff_s5 + 1;
        if (0x17 < (int)unaff_s4) {
          S_SVA_OBJ_5C0();
          return;
        }
      } while ((*unaff_s0 & 1 << (unaff_s4 & 0x1f)) == 0);
      unaff_s3 = unaff_s4 * 8;
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x10) != 0)) {
        *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = *(undefined2 *)(unaff_s0 + 5);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
        *unaff_s5 = *(ushort *)(unaff_s0 + 6);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
        uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
        *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = uVar1;
      }
    } while ((unaff_s2 == 0) && ((unaff_s1 & 1) == 0));
    param_1 = 0;
    param_2 = *(ushort *)(unaff_s0 + 2) & 0x7fff;
    if ((unaff_s2 != 0) || ((unaff_s1 & 4) != 0)) {
      switch((int)((*(ushort *)(unaff_s0 + 3) - 1) * 0x10000) >> 0x10) {
      case 0:
        param_1 = 0x8000;
        break;
      case 1:
        param_1 = 0x9000;
        break;
      case 2:
        param_1 = 0xa000;
        break;
      case 3:
        param_1 = 0xb000;
        break;
      case 4:
        param_1 = 0xc000;
        break;
      case 5:
        param_1 = 0xd000;
        break;
      case 6:
        param_1 = 0xe000;
      }
    }
  } while( true );
}



/* 800a1a38 */
/* existing catalogue symbol. switch dispatch / loop / invokes S_SVA_OBJ_1A0, S_SVA_OBJ_280, S_SVA_OBJ_480, S_SVA_OBJ_5C0, _spu_FsetRXXa, _spu_note2pitch */


void S_SVA_OBJ_1A0(ushort param_1,ushort param_2)

{
  undefined2 uVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  uint *unaff_s0;
  uint unaff_s1;
  int unaff_s2;
  uint unaff_s3;
  uint unaff_s4;
  ushort *unaff_s5;
  
  do {
    *(ushort *)(unaff_s3 * 2 + DAT_800b47c4) = param_2 | param_1;
    do {
      if ((unaff_s2 != 0) || ((unaff_s1 & 2) != 0)) {
        uVar4 = 0;
        uVar3 = *(ushort *)((int)unaff_s0 + 10) & 0x7fff;
        if ((unaff_s2 != 0) || ((unaff_s1 & 8) != 0)) {
          switch((int)((*(ushort *)((int)unaff_s0 + 0xe) - 1) * 0x10000) >> 0x10) {
          case 0:
            uVar4 = 0x8000;
            break;
          case 1:
            uVar4 = 0x9000;
            break;
          case 2:
            uVar4 = 0xa000;
            break;
          case 3:
            uVar4 = 0xb000;
            break;
          case 4:
            uVar4 = 0xc000;
            break;
          case 5:
            uVar4 = 0xd000;
            break;
          case 6:
            uVar4 = 0xe000;
          }
        }
        if (uVar4 != 0) {
          if (0x7f < *(short *)((int)unaff_s0 + 10)) {
            S_SVA_OBJ_280(uVar4,0x7f);
            return;
          }
          if (*(short *)((int)unaff_s0 + 10) < 0) {
            uVar3 = 0;
          }
        }
        *(ushort *)(unaff_s3 * 2 + DAT_800b47c4 + 2) = uVar3 | uVar4;
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
        _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
        _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
        *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
        *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x800) != 0)) {
        uVar5 = (uint)*(ushort *)(unaff_s0 + 0xc);
        if (0x7f < uVar5) {
          uVar5 = 0x7f;
        }
        uVar6 = 0;
        if (((unaff_s2 != 0) || ((unaff_s1 & 0x100) != 0)) && (unaff_s0[9] == 5)) {
          uVar6 = 0x80;
        }
        iVar2 = unaff_s3 * 2 + DAT_800b47c4;
        *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
        uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
        if (0xf < uVar5) {
          uVar5 = 0xf;
        }
        iVar2 = unaff_s3 * 2 + DAT_800b47c4;
        *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff0f | (ushort)(uVar5 << 4);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x2000) != 0)) {
        uVar5 = (uint)*(ushort *)(unaff_s0 + 0xd);
        if (0x7f < uVar5) {
          uVar5 = 0x7f;
        }
        uVar6 = 0x100;
        if ((unaff_s2 != 0) || ((unaff_s1 & 0x200) != 0)) {
          uVar6 = unaff_s0[10];
          if (uVar6 == 5) {
            S_SVA_OBJ_480();
            return;
          }
          if ((int)uVar6 < 6) {
            if (uVar6 == 1) {
              S_SVA_OBJ_480();
              return;
            }
            S_SVA_OBJ_480();
            return;
          }
          if (uVar6 != 7) {
            S_SVA_OBJ_480();
            return;
          }
          uVar6 = 0x300;
        }
        iVar2 = unaff_s3 * 2 + DAT_800b47c4;
        *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0x3f | (ushort)((uVar5 | uVar6) << 6);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x4000) != 0)) {
        uVar4 = *(ushort *)((int)unaff_s0 + 0x36);
        if (0x1f < uVar4) {
          uVar4 = 0x1f;
        }
        uVar3 = 0;
        if ((((unaff_s2 != 0) || ((unaff_s1 & 0x400) != 0)) && (unaff_s0[0xb] != 3)) &&
           (unaff_s0[0xb] == 7)) {
          uVar3 = 0x20;
        }
        iVar2 = unaff_s3 * 2 + DAT_800b47c4;
        *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
        uVar4 = *(ushort *)(unaff_s0 + 0xe);
        if (0xf < uVar4) {
          uVar4 = 0xf;
        }
        iVar2 = unaff_s3 * 2 + DAT_800b47c4;
        *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xfff0 | uVar4;
      }
      do {
        unaff_s4 = unaff_s4 + 1;
        unaff_s5 = unaff_s5 + 1;
        if (0x17 < (int)unaff_s4) {
          S_SVA_OBJ_5C0();
          return;
        }
      } while ((*unaff_s0 & 1 << (unaff_s4 & 0x1f)) == 0);
      unaff_s3 = unaff_s4 * 8;
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x10) != 0)) {
        *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = *(undefined2 *)(unaff_s0 + 5);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
        *unaff_s5 = *(ushort *)(unaff_s0 + 6);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
        uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
        *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = uVar1;
      }
    } while ((unaff_s2 == 0) && ((unaff_s1 & 1) == 0));
    param_1 = 0;
    param_2 = *(ushort *)(unaff_s0 + 2) & 0x7fff;
    if ((unaff_s2 != 0) || ((unaff_s1 & 4) != 0)) {
      switch((int)((*(ushort *)(unaff_s0 + 3) - 1) * 0x10000) >> 0x10) {
      case 0:
        param_1 = 0x8000;
        break;
      case 1:
        param_1 = 0x9000;
        break;
      case 2:
        param_1 = 0xa000;
        break;
      case 3:
        param_1 = 0xb000;
        break;
      case 4:
        param_1 = 0xc000;
        break;
      case 5:
        param_1 = 0xd000;
        break;
      case 6:
        param_1 = 0xe000;
      }
    }
    if (param_1 != 0) {
      if (0x7f < *(short *)(unaff_s0 + 2)) {
        S_SVA_OBJ_1A0(param_1,0x7f);
        return;
      }
      if (*(short *)(unaff_s0 + 2) < 0) {
        param_2 = 0;
      }
    }
  } while( true );
}



/* 800a1ab4 */
/* existing catalogue symbol. switch dispatch / loop / invokes S_SVA_OBJ_1A0, S_SVA_OBJ_280, S_SVA_OBJ_480, S_SVA_OBJ_5C0, _spu_FsetRXXa, _spu_note2pitch */


void S_SVA_OBJ_21C(undefined4 param_1,ushort param_2)

{
  undefined2 uVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  uint *unaff_s0;
  uint unaff_s1;
  int unaff_s2;
  uint unaff_s3;
  uint unaff_s4;
  ushort *unaff_s5;
  
code_r0x800a1ab4:
  uVar4 = 0x8000;
  goto S_SVA_OBJ_250;
  do {
    switch((int)((*(ushort *)((int)unaff_s0 + 0xe) - 1) * 0x10000) >> 0x10) {
    case 0:
      goto code_r0x800a1ab4;
    case 1:
      uVar4 = 0x9000;
    default:
S_SVA_OBJ_250:
      do {
        if (uVar4 != 0) {
          if (0x7f < *(short *)((int)unaff_s0 + 10)) {
            S_SVA_OBJ_280(uVar4,0x7f);
            return;
          }
          if (*(short *)((int)unaff_s0 + 10) < 0) {
            param_2 = 0;
          }
        }
        *(ushort *)(unaff_s3 * 2 + DAT_800b47c4 + 2) = param_2 | uVar4;
        do {
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x800) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xc);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0;
            if (((unaff_s2 != 0) || ((unaff_s1 & 0x100) != 0)) && (unaff_s0[9] == 5)) {
              uVar6 = 0x80;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff0f | (ushort)(uVar5 << 4);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x2000) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xd);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0x100;
            if ((unaff_s2 != 0) || ((unaff_s1 & 0x200) != 0)) {
              uVar6 = unaff_s0[10];
              if (uVar6 == 5) {
                S_SVA_OBJ_480();
                return;
              }
              if ((int)uVar6 < 6) {
                if (uVar6 == 1) {
                  S_SVA_OBJ_480();
                  return;
                }
                S_SVA_OBJ_480();
                return;
              }
              if (uVar6 != 7) {
                S_SVA_OBJ_480();
                return;
              }
              uVar6 = 0x300;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) =
                 *(ushort *)(iVar2 + 10) & 0x3f | (ushort)((uVar5 | uVar6) << 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x4000) != 0)) {
            uVar4 = *(ushort *)((int)unaff_s0 + 0x36);
            if (0x1f < uVar4) {
              uVar4 = 0x1f;
            }
            uVar3 = 0;
            if ((((unaff_s2 != 0) || ((unaff_s1 & 0x400) != 0)) && (unaff_s0[0xb] != 3)) &&
               (unaff_s0[0xb] == 7)) {
              uVar3 = 0x20;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xfff0 | uVar4;
          }
          do {
            unaff_s4 = unaff_s4 + 1;
            unaff_s5 = unaff_s5 + 1;
            if (0x17 < (int)unaff_s4) {
              S_SVA_OBJ_5C0();
              return;
            }
          } while ((*unaff_s0 & 1 << (unaff_s4 & 0x1f)) == 0);
          unaff_s3 = unaff_s4 * 8;
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10) != 0)) {
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = uVar1;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 1) != 0)) {
            uVar4 = 0;
            uVar3 = *(ushort *)(unaff_s0 + 2) & 0x7fff;
            if ((unaff_s2 != 0) || ((unaff_s1 & 4) != 0)) {
              switch((int)((*(ushort *)(unaff_s0 + 3) - 1) * 0x10000) >> 0x10) {
              case 0:
                uVar4 = 0x8000;
                break;
              case 1:
                uVar4 = 0x9000;
                break;
              case 2:
                uVar4 = 0xa000;
                break;
              case 3:
                uVar4 = 0xb000;
                break;
              case 4:
                uVar4 = 0xc000;
                break;
              case 5:
                uVar4 = 0xd000;
                break;
              case 6:
                uVar4 = 0xe000;
              }
            }
            if (uVar4 != 0) {
              if (0x7f < *(short *)(unaff_s0 + 2)) {
                S_SVA_OBJ_1A0(uVar4,0x7f);
                return;
              }
              if (*(short *)(unaff_s0 + 2) < 0) {
                uVar3 = 0;
              }
            }
            *(ushort *)(unaff_s4 * 0x10 + DAT_800b47c4) = uVar3 | uVar4;
          }
        } while ((unaff_s2 == 0) && ((unaff_s1 & 2) == 0));
        uVar4 = 0;
        param_2 = *(ushort *)((int)unaff_s0 + 10) & 0x7fff;
      } while ((unaff_s2 == 0) && ((unaff_s1 & 8) == 0));
      break;
    case 2:
      uVar4 = 0xa000;
      break;
    case 3:
      uVar4 = 0xb000;
      break;
    case 4:
      uVar4 = 0xc000;
      break;
    case 5:
      uVar4 = 0xd000;
      break;
    case 6:
      uVar4 = 0xe000;
      break;
    }
  } while( true );
}



/* 800a1abc */
/* existing catalogue symbol. switch dispatch / loop / invokes S_SVA_OBJ_1A0, S_SVA_OBJ_280, S_SVA_OBJ_480, S_SVA_OBJ_5C0, _spu_FsetRXXa, _spu_note2pitch */


void S_SVA_OBJ_224(undefined4 param_1,ushort param_2)

{
  undefined2 uVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  uint *unaff_s0;
  uint unaff_s1;
  int unaff_s2;
  uint unaff_s3;
  uint unaff_s4;
  ushort *unaff_s5;
  
code_r0x800a1abc:
  uVar4 = 0x9000;
  goto S_SVA_OBJ_250;
  do {
    switch((int)((*(ushort *)((int)unaff_s0 + 0xe) - 1) * 0x10000) >> 0x10) {
    case 0:
      uVar4 = 0x8000;
    default:
S_SVA_OBJ_250:
      do {
        if (uVar4 != 0) {
          if (0x7f < *(short *)((int)unaff_s0 + 10)) {
            S_SVA_OBJ_280(uVar4,0x7f);
            return;
          }
          if (*(short *)((int)unaff_s0 + 10) < 0) {
            param_2 = 0;
          }
        }
        *(ushort *)(unaff_s3 * 2 + DAT_800b47c4 + 2) = param_2 | uVar4;
        do {
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x800) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xc);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0;
            if (((unaff_s2 != 0) || ((unaff_s1 & 0x100) != 0)) && (unaff_s0[9] == 5)) {
              uVar6 = 0x80;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff0f | (ushort)(uVar5 << 4);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x2000) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xd);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0x100;
            if ((unaff_s2 != 0) || ((unaff_s1 & 0x200) != 0)) {
              uVar6 = unaff_s0[10];
              if (uVar6 == 5) {
                S_SVA_OBJ_480();
                return;
              }
              if ((int)uVar6 < 6) {
                if (uVar6 == 1) {
                  S_SVA_OBJ_480();
                  return;
                }
                S_SVA_OBJ_480();
                return;
              }
              if (uVar6 != 7) {
                S_SVA_OBJ_480();
                return;
              }
              uVar6 = 0x300;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) =
                 *(ushort *)(iVar2 + 10) & 0x3f | (ushort)((uVar5 | uVar6) << 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x4000) != 0)) {
            uVar4 = *(ushort *)((int)unaff_s0 + 0x36);
            if (0x1f < uVar4) {
              uVar4 = 0x1f;
            }
            uVar3 = 0;
            if ((((unaff_s2 != 0) || ((unaff_s1 & 0x400) != 0)) && (unaff_s0[0xb] != 3)) &&
               (unaff_s0[0xb] == 7)) {
              uVar3 = 0x20;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xfff0 | uVar4;
          }
          do {
            unaff_s4 = unaff_s4 + 1;
            unaff_s5 = unaff_s5 + 1;
            if (0x17 < (int)unaff_s4) {
              S_SVA_OBJ_5C0();
              return;
            }
          } while ((*unaff_s0 & 1 << (unaff_s4 & 0x1f)) == 0);
          unaff_s3 = unaff_s4 * 8;
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10) != 0)) {
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = uVar1;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 1) != 0)) {
            uVar4 = 0;
            uVar3 = *(ushort *)(unaff_s0 + 2) & 0x7fff;
            if ((unaff_s2 != 0) || ((unaff_s1 & 4) != 0)) {
              switch((int)((*(ushort *)(unaff_s0 + 3) - 1) * 0x10000) >> 0x10) {
              case 0:
                uVar4 = 0x8000;
                break;
              case 1:
                uVar4 = 0x9000;
                break;
              case 2:
                uVar4 = 0xa000;
                break;
              case 3:
                uVar4 = 0xb000;
                break;
              case 4:
                uVar4 = 0xc000;
                break;
              case 5:
                uVar4 = 0xd000;
                break;
              case 6:
                uVar4 = 0xe000;
              }
            }
            if (uVar4 != 0) {
              if (0x7f < *(short *)(unaff_s0 + 2)) {
                S_SVA_OBJ_1A0(uVar4,0x7f);
                return;
              }
              if (*(short *)(unaff_s0 + 2) < 0) {
                uVar3 = 0;
              }
            }
            *(ushort *)(unaff_s4 * 0x10 + DAT_800b47c4) = uVar3 | uVar4;
          }
        } while ((unaff_s2 == 0) && ((unaff_s1 & 2) == 0));
        uVar4 = 0;
        param_2 = *(ushort *)((int)unaff_s0 + 10) & 0x7fff;
      } while ((unaff_s2 == 0) && ((unaff_s1 & 8) == 0));
      break;
    case 1:
      goto code_r0x800a1abc;
    case 2:
      uVar4 = 0xa000;
      break;
    case 3:
      uVar4 = 0xb000;
      break;
    case 4:
      uVar4 = 0xc000;
      break;
    case 5:
      uVar4 = 0xd000;
      break;
    case 6:
      uVar4 = 0xe000;
      break;
    }
  } while( true );
}



/* 800a1ac4 */
/* existing catalogue symbol. switch dispatch / loop / invokes S_SVA_OBJ_1A0, S_SVA_OBJ_280, S_SVA_OBJ_480, S_SVA_OBJ_5C0, _spu_FsetRXXa, _spu_note2pitch */


void S_SVA_OBJ_22C(undefined4 param_1,ushort param_2)

{
  undefined2 uVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  uint *unaff_s0;
  uint unaff_s1;
  int unaff_s2;
  uint unaff_s3;
  uint unaff_s4;
  ushort *unaff_s5;
  
code_r0x800a1ac4:
  uVar4 = 0xa000;
  goto S_SVA_OBJ_250;
  do {
    switch((int)((*(ushort *)((int)unaff_s0 + 0xe) - 1) * 0x10000) >> 0x10) {
    case 0:
      uVar4 = 0x8000;
    default:
S_SVA_OBJ_250:
      do {
        if (uVar4 != 0) {
          if (0x7f < *(short *)((int)unaff_s0 + 10)) {
            S_SVA_OBJ_280(uVar4,0x7f);
            return;
          }
          if (*(short *)((int)unaff_s0 + 10) < 0) {
            param_2 = 0;
          }
        }
        *(ushort *)(unaff_s3 * 2 + DAT_800b47c4 + 2) = param_2 | uVar4;
        do {
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x800) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xc);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0;
            if (((unaff_s2 != 0) || ((unaff_s1 & 0x100) != 0)) && (unaff_s0[9] == 5)) {
              uVar6 = 0x80;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff0f | (ushort)(uVar5 << 4);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x2000) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xd);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0x100;
            if ((unaff_s2 != 0) || ((unaff_s1 & 0x200) != 0)) {
              uVar6 = unaff_s0[10];
              if (uVar6 == 5) {
                S_SVA_OBJ_480();
                return;
              }
              if ((int)uVar6 < 6) {
                if (uVar6 == 1) {
                  S_SVA_OBJ_480();
                  return;
                }
                S_SVA_OBJ_480();
                return;
              }
              if (uVar6 != 7) {
                S_SVA_OBJ_480();
                return;
              }
              uVar6 = 0x300;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) =
                 *(ushort *)(iVar2 + 10) & 0x3f | (ushort)((uVar5 | uVar6) << 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x4000) != 0)) {
            uVar4 = *(ushort *)((int)unaff_s0 + 0x36);
            if (0x1f < uVar4) {
              uVar4 = 0x1f;
            }
            uVar3 = 0;
            if ((((unaff_s2 != 0) || ((unaff_s1 & 0x400) != 0)) && (unaff_s0[0xb] != 3)) &&
               (unaff_s0[0xb] == 7)) {
              uVar3 = 0x20;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xfff0 | uVar4;
          }
          do {
            unaff_s4 = unaff_s4 + 1;
            unaff_s5 = unaff_s5 + 1;
            if (0x17 < (int)unaff_s4) {
              S_SVA_OBJ_5C0();
              return;
            }
          } while ((*unaff_s0 & 1 << (unaff_s4 & 0x1f)) == 0);
          unaff_s3 = unaff_s4 * 8;
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10) != 0)) {
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = uVar1;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 1) != 0)) {
            uVar4 = 0;
            uVar3 = *(ushort *)(unaff_s0 + 2) & 0x7fff;
            if ((unaff_s2 != 0) || ((unaff_s1 & 4) != 0)) {
              switch((int)((*(ushort *)(unaff_s0 + 3) - 1) * 0x10000) >> 0x10) {
              case 0:
                uVar4 = 0x8000;
                break;
              case 1:
                uVar4 = 0x9000;
                break;
              case 2:
                uVar4 = 0xa000;
                break;
              case 3:
                uVar4 = 0xb000;
                break;
              case 4:
                uVar4 = 0xc000;
                break;
              case 5:
                uVar4 = 0xd000;
                break;
              case 6:
                uVar4 = 0xe000;
              }
            }
            if (uVar4 != 0) {
              if (0x7f < *(short *)(unaff_s0 + 2)) {
                S_SVA_OBJ_1A0(uVar4,0x7f);
                return;
              }
              if (*(short *)(unaff_s0 + 2) < 0) {
                uVar3 = 0;
              }
            }
            *(ushort *)(unaff_s4 * 0x10 + DAT_800b47c4) = uVar3 | uVar4;
          }
        } while ((unaff_s2 == 0) && ((unaff_s1 & 2) == 0));
        uVar4 = 0;
        param_2 = *(ushort *)((int)unaff_s0 + 10) & 0x7fff;
      } while ((unaff_s2 == 0) && ((unaff_s1 & 8) == 0));
      break;
    case 1:
      uVar4 = 0x9000;
      break;
    case 2:
      goto code_r0x800a1ac4;
    case 3:
      uVar4 = 0xb000;
      break;
    case 4:
      uVar4 = 0xc000;
      break;
    case 5:
      uVar4 = 0xd000;
      break;
    case 6:
      uVar4 = 0xe000;
      break;
    }
  } while( true );
}



/* 800a1acc */
/* existing catalogue symbol. switch dispatch / loop / invokes S_SVA_OBJ_1A0, S_SVA_OBJ_280, S_SVA_OBJ_480, S_SVA_OBJ_5C0, _spu_FsetRXXa, _spu_note2pitch */


void S_SVA_OBJ_234(undefined4 param_1,ushort param_2)

{
  undefined2 uVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  uint *unaff_s0;
  uint unaff_s1;
  int unaff_s2;
  uint unaff_s3;
  uint unaff_s4;
  ushort *unaff_s5;
  
code_r0x800a1acc:
  uVar4 = 0xb000;
  goto S_SVA_OBJ_250;
  do {
    switch((int)((*(ushort *)((int)unaff_s0 + 0xe) - 1) * 0x10000) >> 0x10) {
    case 0:
      uVar4 = 0x8000;
    default:
S_SVA_OBJ_250:
      do {
        if (uVar4 != 0) {
          if (0x7f < *(short *)((int)unaff_s0 + 10)) {
            S_SVA_OBJ_280(uVar4,0x7f);
            return;
          }
          if (*(short *)((int)unaff_s0 + 10) < 0) {
            param_2 = 0;
          }
        }
        *(ushort *)(unaff_s3 * 2 + DAT_800b47c4 + 2) = param_2 | uVar4;
        do {
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x800) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xc);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0;
            if (((unaff_s2 != 0) || ((unaff_s1 & 0x100) != 0)) && (unaff_s0[9] == 5)) {
              uVar6 = 0x80;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff0f | (ushort)(uVar5 << 4);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x2000) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xd);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0x100;
            if ((unaff_s2 != 0) || ((unaff_s1 & 0x200) != 0)) {
              uVar6 = unaff_s0[10];
              if (uVar6 == 5) {
                S_SVA_OBJ_480();
                return;
              }
              if ((int)uVar6 < 6) {
                if (uVar6 == 1) {
                  S_SVA_OBJ_480();
                  return;
                }
                S_SVA_OBJ_480();
                return;
              }
              if (uVar6 != 7) {
                S_SVA_OBJ_480();
                return;
              }
              uVar6 = 0x300;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) =
                 *(ushort *)(iVar2 + 10) & 0x3f | (ushort)((uVar5 | uVar6) << 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x4000) != 0)) {
            uVar4 = *(ushort *)((int)unaff_s0 + 0x36);
            if (0x1f < uVar4) {
              uVar4 = 0x1f;
            }
            uVar3 = 0;
            if ((((unaff_s2 != 0) || ((unaff_s1 & 0x400) != 0)) && (unaff_s0[0xb] != 3)) &&
               (unaff_s0[0xb] == 7)) {
              uVar3 = 0x20;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xfff0 | uVar4;
          }
          do {
            unaff_s4 = unaff_s4 + 1;
            unaff_s5 = unaff_s5 + 1;
            if (0x17 < (int)unaff_s4) {
              S_SVA_OBJ_5C0();
              return;
            }
          } while ((*unaff_s0 & 1 << (unaff_s4 & 0x1f)) == 0);
          unaff_s3 = unaff_s4 * 8;
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10) != 0)) {
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = uVar1;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 1) != 0)) {
            uVar4 = 0;
            uVar3 = *(ushort *)(unaff_s0 + 2) & 0x7fff;
            if ((unaff_s2 != 0) || ((unaff_s1 & 4) != 0)) {
              switch((int)((*(ushort *)(unaff_s0 + 3) - 1) * 0x10000) >> 0x10) {
              case 0:
                uVar4 = 0x8000;
                break;
              case 1:
                uVar4 = 0x9000;
                break;
              case 2:
                uVar4 = 0xa000;
                break;
              case 3:
                uVar4 = 0xb000;
                break;
              case 4:
                uVar4 = 0xc000;
                break;
              case 5:
                uVar4 = 0xd000;
                break;
              case 6:
                uVar4 = 0xe000;
              }
            }
            if (uVar4 != 0) {
              if (0x7f < *(short *)(unaff_s0 + 2)) {
                S_SVA_OBJ_1A0(uVar4,0x7f);
                return;
              }
              if (*(short *)(unaff_s0 + 2) < 0) {
                uVar3 = 0;
              }
            }
            *(ushort *)(unaff_s4 * 0x10 + DAT_800b47c4) = uVar3 | uVar4;
          }
        } while ((unaff_s2 == 0) && ((unaff_s1 & 2) == 0));
        uVar4 = 0;
        param_2 = *(ushort *)((int)unaff_s0 + 10) & 0x7fff;
      } while ((unaff_s2 == 0) && ((unaff_s1 & 8) == 0));
      break;
    case 1:
      uVar4 = 0x9000;
      break;
    case 2:
      uVar4 = 0xa000;
      break;
    case 3:
      goto code_r0x800a1acc;
    case 4:
      uVar4 = 0xc000;
      break;
    case 5:
      uVar4 = 0xd000;
      break;
    case 6:
      uVar4 = 0xe000;
      break;
    }
  } while( true );
}



/* 800a1ad4 */
/* existing catalogue symbol. switch dispatch / loop / invokes S_SVA_OBJ_1A0, S_SVA_OBJ_280, S_SVA_OBJ_480, S_SVA_OBJ_5C0, _spu_FsetRXXa, _spu_note2pitch */


void S_SVA_OBJ_23C(undefined4 param_1,ushort param_2)

{
  undefined2 uVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  uint *unaff_s0;
  uint unaff_s1;
  int unaff_s2;
  uint unaff_s3;
  uint unaff_s4;
  ushort *unaff_s5;
  
code_r0x800a1ad4:
  uVar4 = 0xc000;
  goto S_SVA_OBJ_250;
  do {
    switch((int)((*(ushort *)((int)unaff_s0 + 0xe) - 1) * 0x10000) >> 0x10) {
    case 0:
      uVar4 = 0x8000;
    default:
S_SVA_OBJ_250:
      do {
        if (uVar4 != 0) {
          if (0x7f < *(short *)((int)unaff_s0 + 10)) {
            S_SVA_OBJ_280(uVar4,0x7f);
            return;
          }
          if (*(short *)((int)unaff_s0 + 10) < 0) {
            param_2 = 0;
          }
        }
        *(ushort *)(unaff_s3 * 2 + DAT_800b47c4 + 2) = param_2 | uVar4;
        do {
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x800) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xc);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0;
            if (((unaff_s2 != 0) || ((unaff_s1 & 0x100) != 0)) && (unaff_s0[9] == 5)) {
              uVar6 = 0x80;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff0f | (ushort)(uVar5 << 4);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x2000) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xd);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0x100;
            if ((unaff_s2 != 0) || ((unaff_s1 & 0x200) != 0)) {
              uVar6 = unaff_s0[10];
              if (uVar6 == 5) {
                S_SVA_OBJ_480();
                return;
              }
              if ((int)uVar6 < 6) {
                if (uVar6 == 1) {
                  S_SVA_OBJ_480();
                  return;
                }
                S_SVA_OBJ_480();
                return;
              }
              if (uVar6 != 7) {
                S_SVA_OBJ_480();
                return;
              }
              uVar6 = 0x300;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) =
                 *(ushort *)(iVar2 + 10) & 0x3f | (ushort)((uVar5 | uVar6) << 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x4000) != 0)) {
            uVar4 = *(ushort *)((int)unaff_s0 + 0x36);
            if (0x1f < uVar4) {
              uVar4 = 0x1f;
            }
            uVar3 = 0;
            if ((((unaff_s2 != 0) || ((unaff_s1 & 0x400) != 0)) && (unaff_s0[0xb] != 3)) &&
               (unaff_s0[0xb] == 7)) {
              uVar3 = 0x20;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xfff0 | uVar4;
          }
          do {
            unaff_s4 = unaff_s4 + 1;
            unaff_s5 = unaff_s5 + 1;
            if (0x17 < (int)unaff_s4) {
              S_SVA_OBJ_5C0();
              return;
            }
          } while ((*unaff_s0 & 1 << (unaff_s4 & 0x1f)) == 0);
          unaff_s3 = unaff_s4 * 8;
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10) != 0)) {
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = uVar1;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 1) != 0)) {
            uVar4 = 0;
            uVar3 = *(ushort *)(unaff_s0 + 2) & 0x7fff;
            if ((unaff_s2 != 0) || ((unaff_s1 & 4) != 0)) {
              switch((int)((*(ushort *)(unaff_s0 + 3) - 1) * 0x10000) >> 0x10) {
              case 0:
                uVar4 = 0x8000;
                break;
              case 1:
                uVar4 = 0x9000;
                break;
              case 2:
                uVar4 = 0xa000;
                break;
              case 3:
                uVar4 = 0xb000;
                break;
              case 4:
                uVar4 = 0xc000;
                break;
              case 5:
                uVar4 = 0xd000;
                break;
              case 6:
                uVar4 = 0xe000;
              }
            }
            if (uVar4 != 0) {
              if (0x7f < *(short *)(unaff_s0 + 2)) {
                S_SVA_OBJ_1A0(uVar4,0x7f);
                return;
              }
              if (*(short *)(unaff_s0 + 2) < 0) {
                uVar3 = 0;
              }
            }
            *(ushort *)(unaff_s4 * 0x10 + DAT_800b47c4) = uVar3 | uVar4;
          }
        } while ((unaff_s2 == 0) && ((unaff_s1 & 2) == 0));
        uVar4 = 0;
        param_2 = *(ushort *)((int)unaff_s0 + 10) & 0x7fff;
      } while ((unaff_s2 == 0) && ((unaff_s1 & 8) == 0));
      break;
    case 1:
      uVar4 = 0x9000;
      break;
    case 2:
      uVar4 = 0xa000;
      break;
    case 3:
      uVar4 = 0xb000;
      break;
    case 4:
      goto code_r0x800a1ad4;
    case 5:
      uVar4 = 0xd000;
      break;
    case 6:
      uVar4 = 0xe000;
      break;
    }
  } while( true );
}



/* 800a1adc */
/* existing catalogue symbol. switch dispatch / loop / invokes S_SVA_OBJ_1A0, S_SVA_OBJ_280, S_SVA_OBJ_480, S_SVA_OBJ_5C0, _spu_FsetRXXa, _spu_note2pitch */


void S_SVA_OBJ_244(undefined4 param_1,ushort param_2)

{
  undefined2 uVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  uint *unaff_s0;
  uint unaff_s1;
  int unaff_s2;
  uint unaff_s3;
  uint unaff_s4;
  ushort *unaff_s5;
  
code_r0x800a1adc:
  uVar4 = 0xd000;
  goto S_SVA_OBJ_250;
  do {
    switch((int)((*(ushort *)((int)unaff_s0 + 0xe) - 1) * 0x10000) >> 0x10) {
    case 0:
      uVar4 = 0x8000;
    default:
S_SVA_OBJ_250:
      do {
        if (uVar4 != 0) {
          if (0x7f < *(short *)((int)unaff_s0 + 10)) {
            S_SVA_OBJ_280(uVar4,0x7f);
            return;
          }
          if (*(short *)((int)unaff_s0 + 10) < 0) {
            param_2 = 0;
          }
        }
        *(ushort *)(unaff_s3 * 2 + DAT_800b47c4 + 2) = param_2 | uVar4;
        do {
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x800) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xc);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0;
            if (((unaff_s2 != 0) || ((unaff_s1 & 0x100) != 0)) && (unaff_s0[9] == 5)) {
              uVar6 = 0x80;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff0f | (ushort)(uVar5 << 4);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x2000) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xd);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0x100;
            if ((unaff_s2 != 0) || ((unaff_s1 & 0x200) != 0)) {
              uVar6 = unaff_s0[10];
              if (uVar6 == 5) {
                S_SVA_OBJ_480();
                return;
              }
              if ((int)uVar6 < 6) {
                if (uVar6 == 1) {
                  S_SVA_OBJ_480();
                  return;
                }
                S_SVA_OBJ_480();
                return;
              }
              if (uVar6 != 7) {
                S_SVA_OBJ_480();
                return;
              }
              uVar6 = 0x300;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) =
                 *(ushort *)(iVar2 + 10) & 0x3f | (ushort)((uVar5 | uVar6) << 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x4000) != 0)) {
            uVar4 = *(ushort *)((int)unaff_s0 + 0x36);
            if (0x1f < uVar4) {
              uVar4 = 0x1f;
            }
            uVar3 = 0;
            if ((((unaff_s2 != 0) || ((unaff_s1 & 0x400) != 0)) && (unaff_s0[0xb] != 3)) &&
               (unaff_s0[0xb] == 7)) {
              uVar3 = 0x20;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xfff0 | uVar4;
          }
          do {
            unaff_s4 = unaff_s4 + 1;
            unaff_s5 = unaff_s5 + 1;
            if (0x17 < (int)unaff_s4) {
              S_SVA_OBJ_5C0();
              return;
            }
          } while ((*unaff_s0 & 1 << (unaff_s4 & 0x1f)) == 0);
          unaff_s3 = unaff_s4 * 8;
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10) != 0)) {
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = uVar1;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 1) != 0)) {
            uVar4 = 0;
            uVar3 = *(ushort *)(unaff_s0 + 2) & 0x7fff;
            if ((unaff_s2 != 0) || ((unaff_s1 & 4) != 0)) {
              switch((int)((*(ushort *)(unaff_s0 + 3) - 1) * 0x10000) >> 0x10) {
              case 0:
                uVar4 = 0x8000;
                break;
              case 1:
                uVar4 = 0x9000;
                break;
              case 2:
                uVar4 = 0xa000;
                break;
              case 3:
                uVar4 = 0xb000;
                break;
              case 4:
                uVar4 = 0xc000;
                break;
              case 5:
                uVar4 = 0xd000;
                break;
              case 6:
                uVar4 = 0xe000;
              }
            }
            if (uVar4 != 0) {
              if (0x7f < *(short *)(unaff_s0 + 2)) {
                S_SVA_OBJ_1A0(uVar4,0x7f);
                return;
              }
              if (*(short *)(unaff_s0 + 2) < 0) {
                uVar3 = 0;
              }
            }
            *(ushort *)(unaff_s4 * 0x10 + DAT_800b47c4) = uVar3 | uVar4;
          }
        } while ((unaff_s2 == 0) && ((unaff_s1 & 2) == 0));
        uVar4 = 0;
        param_2 = *(ushort *)((int)unaff_s0 + 10) & 0x7fff;
      } while ((unaff_s2 == 0) && ((unaff_s1 & 8) == 0));
      break;
    case 1:
      uVar4 = 0x9000;
      break;
    case 2:
      uVar4 = 0xa000;
      break;
    case 3:
      uVar4 = 0xb000;
      break;
    case 4:
      uVar4 = 0xc000;
      break;
    case 5:
      goto code_r0x800a1adc;
    case 6:
      uVar4 = 0xe000;
      break;
    }
  } while( true );
}



/* 800a1ae4 */
/* existing catalogue symbol. switch dispatch / loop / invokes S_SVA_OBJ_1A0, S_SVA_OBJ_280, S_SVA_OBJ_480, S_SVA_OBJ_5C0, _spu_FsetRXXa, _spu_note2pitch */


void S_SVA_OBJ_24C(undefined4 param_1,ushort param_2)

{
  undefined2 uVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  uint *unaff_s0;
  uint unaff_s1;
  int unaff_s2;
  uint unaff_s3;
  uint unaff_s4;
  ushort *unaff_s5;
  
code_r0x800a1ae4:
  uVar4 = 0xe000;
  goto S_SVA_OBJ_250;
  do {
    switch((int)((*(ushort *)((int)unaff_s0 + 0xe) - 1) * 0x10000) >> 0x10) {
    case 0:
      uVar4 = 0x8000;
    default:
S_SVA_OBJ_250:
      do {
        if (uVar4 != 0) {
          if (0x7f < *(short *)((int)unaff_s0 + 10)) {
            S_SVA_OBJ_280(uVar4,0x7f);
            return;
          }
          if (*(short *)((int)unaff_s0 + 10) < 0) {
            param_2 = 0;
          }
        }
        *(ushort *)(unaff_s3 * 2 + DAT_800b47c4 + 2) = param_2 | uVar4;
        do {
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x800) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xc);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0;
            if (((unaff_s2 != 0) || ((unaff_s1 & 0x100) != 0)) && (unaff_s0[9] == 5)) {
              uVar6 = 0x80;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff0f | (ushort)(uVar5 << 4);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x2000) != 0)) {
            uVar5 = (uint)*(ushort *)(unaff_s0 + 0xd);
            if (0x7f < uVar5) {
              uVar5 = 0x7f;
            }
            uVar6 = 0x100;
            if ((unaff_s2 != 0) || ((unaff_s1 & 0x200) != 0)) {
              uVar6 = unaff_s0[10];
              if (uVar6 == 5) {
                S_SVA_OBJ_480();
                return;
              }
              if ((int)uVar6 < 6) {
                if (uVar6 == 1) {
                  S_SVA_OBJ_480();
                  return;
                }
                S_SVA_OBJ_480();
                return;
              }
              if (uVar6 != 7) {
                S_SVA_OBJ_480();
                return;
              }
              uVar6 = 0x300;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) =
                 *(ushort *)(iVar2 + 10) & 0x3f | (ushort)((uVar5 | uVar6) << 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x4000) != 0)) {
            uVar4 = *(ushort *)((int)unaff_s0 + 0x36);
            if (0x1f < uVar4) {
              uVar4 = 0x1f;
            }
            uVar3 = 0;
            if ((((unaff_s2 != 0) || ((unaff_s1 & 0x400) != 0)) && (unaff_s0[0xb] != 3)) &&
               (unaff_s0[0xb] == 7)) {
              uVar3 = 0x20;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_800b47c4;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xfff0 | uVar4;
          }
          do {
            unaff_s4 = unaff_s4 + 1;
            unaff_s5 = unaff_s5 + 1;
            if (0x17 < (int)unaff_s4) {
              S_SVA_OBJ_5C0();
              return;
            }
          } while ((*unaff_s0 & 1 << (unaff_s4 & 0x1f)) == 0);
          unaff_s3 = unaff_s4 * 8;
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10) != 0)) {
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = uVar1;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 1) != 0)) {
            uVar4 = 0;
            uVar3 = *(ushort *)(unaff_s0 + 2) & 0x7fff;
            if ((unaff_s2 != 0) || ((unaff_s1 & 4) != 0)) {
              switch((int)((*(ushort *)(unaff_s0 + 3) - 1) * 0x10000) >> 0x10) {
              case 0:
                uVar4 = 0x8000;
                break;
              case 1:
                uVar4 = 0x9000;
                break;
              case 2:
                uVar4 = 0xa000;
                break;
              case 3:
                uVar4 = 0xb000;
                break;
              case 4:
                uVar4 = 0xc000;
                break;
              case 5:
                uVar4 = 0xd000;
                break;
              case 6:
                uVar4 = 0xe000;
              }
            }
            if (uVar4 != 0) {
              if (0x7f < *(short *)(unaff_s0 + 2)) {
                S_SVA_OBJ_1A0(uVar4,0x7f);
                return;
              }
              if (*(short *)(unaff_s0 + 2) < 0) {
                uVar3 = 0;
              }
            }
            *(ushort *)(unaff_s4 * 0x10 + DAT_800b47c4) = uVar3 | uVar4;
          }
        } while ((unaff_s2 == 0) && ((unaff_s1 & 2) == 0));
        uVar4 = 0;
        param_2 = *(ushort *)((int)unaff_s0 + 10) & 0x7fff;
      } while ((unaff_s2 == 0) && ((unaff_s1 & 8) == 0));
      break;
    case 1:
      uVar4 = 0x9000;
      break;
    case 2:
      uVar4 = 0xa000;
      break;
    case 3:
      uVar4 = 0xb000;
      break;
    case 4:
      uVar4 = 0xc000;
      break;
    case 5:
      uVar4 = 0xd000;
      break;
    case 6:
      goto code_r0x800a1ae4;
    }
  } while( true );
}



/* 800a1ae8 */
/* existing catalogue symbol. switch dispatch / loop / invokes S_SVA_OBJ_1A0, S_SVA_OBJ_280, S_SVA_OBJ_480, S_SVA_OBJ_5C0, _spu_FsetRXXa, _spu_note2pitch */


void S_SVA_OBJ_250(int param_1,ushort param_2)

{
  undefined2 uVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  uint *unaff_s0;
  uint unaff_s1;
  int unaff_s2;
  uint unaff_s3;
  uint unaff_s4;
  ushort *unaff_s5;
  
  do {
    if (param_1 != 0) {
      if (0x7f < *(short *)((int)unaff_s0 + 10)) {
        S_SVA_OBJ_280(param_1,0x7f);
        return;
      }
      if (*(short *)((int)unaff_s0 + 10) < 0) {
        param_2 = 0;
      }
    }
    *(ushort *)(unaff_s3 * 2 + DAT_800b47c4 + 2) = param_2 | (ushort)param_1;
    do {
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
        _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
        _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
        *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
        *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x800) != 0)) {
        uVar5 = (uint)*(ushort *)(unaff_s0 + 0xc);
        if (0x7f < uVar5) {
          uVar5 = 0x7f;
        }
        uVar6 = 0;
        if (((unaff_s2 != 0) || ((unaff_s1 & 0x100) != 0)) && (unaff_s0[9] == 5)) {
          uVar6 = 0x80;
        }
        iVar2 = unaff_s3 * 2 + DAT_800b47c4;
        *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
        uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
        if (0xf < uVar5) {
          uVar5 = 0xf;
        }
        iVar2 = unaff_s3 * 2 + DAT_800b47c4;
        *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff0f | (ushort)(uVar5 << 4);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x2000) != 0)) {
        uVar5 = (uint)*(ushort *)(unaff_s0 + 0xd);
        if (0x7f < uVar5) {
          uVar5 = 0x7f;
        }
        uVar6 = 0x100;
        if ((unaff_s2 != 0) || ((unaff_s1 & 0x200) != 0)) {
          uVar6 = unaff_s0[10];
          if (uVar6 == 5) {
            S_SVA_OBJ_480();
            return;
          }
          if ((int)uVar6 < 6) {
            if (uVar6 == 1) {
              S_SVA_OBJ_480();
              return;
            }
            S_SVA_OBJ_480();
            return;
          }
          if (uVar6 != 7) {
            S_SVA_OBJ_480();
            return;
          }
          uVar6 = 0x300;
        }
        iVar2 = unaff_s3 * 2 + DAT_800b47c4;
        *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0x3f | (ushort)((uVar5 | uVar6) << 6);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x4000) != 0)) {
        uVar4 = *(ushort *)((int)unaff_s0 + 0x36);
        if (0x1f < uVar4) {
          uVar4 = 0x1f;
        }
        uVar3 = 0;
        if ((((unaff_s2 != 0) || ((unaff_s1 & 0x400) != 0)) && (unaff_s0[0xb] != 3)) &&
           (unaff_s0[0xb] == 7)) {
          uVar3 = 0x20;
        }
        iVar2 = unaff_s3 * 2 + DAT_800b47c4;
        *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
        uVar4 = *(ushort *)(unaff_s0 + 0xe);
        if (0xf < uVar4) {
          uVar4 = 0xf;
        }
        iVar2 = unaff_s3 * 2 + DAT_800b47c4;
        *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xfff0 | uVar4;
      }
      do {
        unaff_s4 = unaff_s4 + 1;
        unaff_s5 = unaff_s5 + 1;
        if (0x17 < (int)unaff_s4) {
          S_SVA_OBJ_5C0();
          return;
        }
      } while ((*unaff_s0 & 1 << (unaff_s4 & 0x1f)) == 0);
      unaff_s3 = unaff_s4 * 8;
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x10) != 0)) {
        *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = *(undefined2 *)(unaff_s0 + 5);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
        *unaff_s5 = *(ushort *)(unaff_s0 + 6);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
        uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
        *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = uVar1;
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 1) != 0)) {
        uVar4 = 0;
        uVar3 = *(ushort *)(unaff_s0 + 2) & 0x7fff;
        if ((unaff_s2 != 0) || ((unaff_s1 & 4) != 0)) {
          switch((int)((*(ushort *)(unaff_s0 + 3) - 1) * 0x10000) >> 0x10) {
          case 0:
            uVar4 = 0x8000;
            break;
          case 1:
            uVar4 = 0x9000;
            break;
          case 2:
            uVar4 = 0xa000;
            break;
          case 3:
            uVar4 = 0xb000;
            break;
          case 4:
            uVar4 = 0xc000;
            break;
          case 5:
            uVar4 = 0xd000;
            break;
          case 6:
            uVar4 = 0xe000;
          }
        }
        if (uVar4 != 0) {
          if (0x7f < *(short *)(unaff_s0 + 2)) {
            S_SVA_OBJ_1A0(uVar4,0x7f);
            return;
          }
          if (*(short *)(unaff_s0 + 2) < 0) {
            uVar3 = 0;
          }
        }
        *(ushort *)(unaff_s4 * 0x10 + DAT_800b47c4) = uVar3 | uVar4;
      }
    } while ((unaff_s2 == 0) && ((unaff_s1 & 2) == 0));
    param_1 = 0;
    param_2 = *(ushort *)((int)unaff_s0 + 10) & 0x7fff;
    if ((unaff_s2 != 0) || ((unaff_s1 & 8) != 0)) {
      switch((int)((*(ushort *)((int)unaff_s0 + 0xe) - 1) * 0x10000) >> 0x10) {
      case 0:
        param_1 = 0x8000;
        break;
      case 1:
        param_1 = 0x9000;
        break;
      case 2:
        param_1 = 0xa000;
        break;
      case 3:
        param_1 = 0xb000;
        break;
      case 4:
        param_1 = 0xc000;
        break;
      case 5:
        param_1 = 0xd000;
        break;
      case 6:
        param_1 = 0xe000;
      }
    }
  } while( true );
}



/* 800a1b18 */
/* existing catalogue symbol. switch dispatch / loop / invokes S_SVA_OBJ_1A0, S_SVA_OBJ_280, S_SVA_OBJ_480, S_SVA_OBJ_5C0, _spu_FsetRXXa, _spu_note2pitch */


void S_SVA_OBJ_280(ushort param_1,ushort param_2)

{
  undefined2 uVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  uint *unaff_s0;
  uint unaff_s1;
  int unaff_s2;
  uint unaff_s3;
  uint unaff_s4;
  ushort *unaff_s5;
  
  do {
    *(ushort *)(unaff_s3 * 2 + DAT_800b47c4 + 2) = param_2 | param_1;
    do {
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
        _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
        _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
        *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
        *(undefined2 *)(unaff_s3 * 2 + DAT_800b47c4 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x800) != 0)) {
        uVar5 = (uint)*(ushort *)(unaff_s0 + 0xc);
        if (0x7f < uVar5) {
          uVar5 = 0x7f;
        }
        uVar6 = 0;
        if (((unaff_s2 != 0) || ((unaff_s1 & 0x100) != 0)) && (unaff_s0[9] == 5)) {
          uVar6 = 0x80;
        }
        iVar2 = unaff_s3 * 2 + DAT_800b47c4;
        *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
        uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
        if (0xf < uVar5) {
          uVar5 = 0xf;
        }
        iVar2 = unaff_s3 * 2 + DAT_800b47c4;
        *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff0f | (ushort)(uVar5 << 4);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x2000) != 0)) {
        uVar5 = (uint)*(ushort *)(unaff_s0 + 0xd);
        if (0x7f < uVar5) {
          uVar5 = 0x7f;
        }
        uVar6 = 0x100;
        if ((unaff_s2 != 0) || ((unaff_s1 & 0x200) != 0)) {
          uVar6 = unaff_s0[10];
          if (uVar6 == 5) {
            S_SVA_OBJ_480();
            return;
          }
          if ((int)uVar6 < 6) {
            if (uVar6 == 1) {
              S_SVA_OBJ_480();
              return;
            }
            S_SVA_OBJ_480();
            return;
          }
          if (uVar6 != 7) {
            S_SVA_OBJ_480();
            return;
          }
          uVar6 = 0x300;
        }
        iVar2 = unaff_s3 * 2 + DAT_800b47c4;
        *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0x3f | (ushort)((uVar5 | uVar6) << 6);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x4000) != 0)) {
        uVar4 = *(ushort *)((int)unaff_s0 + 0x36);
        if (0x1f < uVar4) {
          uVar4 = 0x1f;
        }
        uVar3 = 0;
        if ((((unaff_s2 != 0) || ((unaff_s1 & 0x400) != 0)) && (unaff_s0[0xb] != 3)) &&
           (unaff_s0[0xb] == 7)) {
          uVar3 = 0x20;
        }
        iVar2 = unaff_s3 * 2 + DAT_800b47c4;
        *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
        uVar4 = *(ushort *)(unaff_s0 + 0xe);
        if (0xf < uVar4) {
          uVar4 = 0xf;
        }
        iVar2 = unaff_s3 * 2 + DAT_800b47c4;
        *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xfff0 | uVar4;
      }
      do {
        unaff_s4 = unaff_s4 + 1;
        unaff_s5 = unaff_s5 + 1;
        if (0x17 < (int)unaff_s4) {
          S_SVA_OBJ_5C0();
          return;
        }
      } while ((*unaff_s0 & 1 << (unaff_s4 & 0x1f)) == 0);
      unaff_s3 = unaff_s4 * 8;
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x10) != 0)) {
        *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = *(undefined2 *)(unaff_s0 + 5);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
        *unaff_s5 = *(ushort *)(unaff_s0 + 6);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
        uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
        *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = uVar1;
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 1) != 0)) {
        uVar4 = 0;
        uVar3 = *(ushort *)(unaff_s0 + 2) & 0x7fff;
        if ((unaff_s2 != 0) || ((unaff_s1 & 4) != 0)) {
          switch((int)((*(ushort *)(unaff_s0 + 3) - 1) * 0x10000) >> 0x10) {
          case 0:
            uVar4 = 0x8000;
            break;
          case 1:
            uVar4 = 0x9000;
            break;
          case 2:
            uVar4 = 0xa000;
            break;
          case 3:
            uVar4 = 0xb000;
            break;
          case 4:
            uVar4 = 0xc000;
            break;
          case 5:
            uVar4 = 0xd000;
            break;
          case 6:
            uVar4 = 0xe000;
          }
        }
        if (uVar4 != 0) {
          if (0x7f < *(short *)(unaff_s0 + 2)) {
            S_SVA_OBJ_1A0(uVar4,0x7f);
            return;
          }
          if (*(short *)(unaff_s0 + 2) < 0) {
            uVar3 = 0;
          }
        }
        *(ushort *)(unaff_s4 * 0x10 + DAT_800b47c4) = uVar3 | uVar4;
      }
    } while ((unaff_s2 == 0) && ((unaff_s1 & 2) == 0));
    param_1 = 0;
    param_2 = *(ushort *)((int)unaff_s0 + 10) & 0x7fff;
    if ((unaff_s2 != 0) || ((unaff_s1 & 8) != 0)) {
      switch((int)((*(ushort *)((int)unaff_s0 + 0xe) - 1) * 0x10000) >> 0x10) {
      case 0:
        param_1 = 0x8000;
        break;
      case 1:
        param_1 = 0x9000;
        break;
      case 2:
        param_1 = 0xa000;
        break;
      case 3:
        param_1 = 0xb000;
        break;
      case 4:
        param_1 = 0xc000;
        break;
      case 5:
        param_1 = 0xd000;
        break;
      case 6:
        param_1 = 0xe000;
      }
    }
    if (param_1 != 0) {
      if (0x7f < *(short *)((int)unaff_s0 + 10)) {
        S_SVA_OBJ_280(param_1,0x7f);
        return;
      }
      if (*(short *)((int)unaff_s0 + 10) < 0) {
        param_2 = 0;
      }
    }
  } while( true );
}



/* 800a1d18 */
/* existing catalogue symbol. switch dispatch / loop / invokes S_SVA_OBJ_1A0, S_SVA_OBJ_280, S_SVA_OBJ_480, S_SVA_OBJ_5C0, _spu_FsetRXXa, _spu_note2pitch */


void S_SVA_OBJ_480(undefined4 param_1,uint param_2,uint param_3)

{
  undefined2 uVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  uint *unaff_s0;
  uint unaff_s1;
  int unaff_s2;
  uint unaff_s3;
  uint unaff_s4;
  ushort *unaff_s5;
  
  while( true ) {
    do {
      iVar2 = unaff_s3 * 2 + DAT_800b47c4;
      *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0x3f | (ushort)((param_2 | param_3) << 6);
      do {
        if ((unaff_s2 != 0) || ((unaff_s1 & 0x4000) != 0)) {
          uVar4 = *(ushort *)((int)unaff_s0 + 0x36);
          if (0x1f < uVar4) {
            uVar4 = 0x1f;
          }
          uVar3 = 0;
          if ((((unaff_s2 != 0) || ((unaff_s1 & 0x400) != 0)) && (unaff_s0[0xb] != 3)) &&
             (unaff_s0[0xb] == 7)) {
            uVar3 = 0x20;
          }
          iVar2 = unaff_s3 * 2 + DAT_800b47c4;
          *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
        }
        if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
          uVar4 = *(ushort *)(unaff_s0 + 0xe);
          if (0xf < uVar4) {
            uVar4 = 0xf;
          }
          iVar2 = unaff_s3 * 2 + DAT_800b47c4;
          *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xfff0 | uVar4;
        }
        do {
          unaff_s4 = unaff_s4 + 1;
          unaff_s5 = unaff_s5 + 1;
          if (0x17 < (int)unaff_s4) {
            S_SVA_OBJ_5C0();
            return;
          }
        } while ((*unaff_s0 & 1 << (unaff_s4 & 0x1f)) == 0);
        unaff_s3 = unaff_s4 * 8;
        if ((unaff_s2 != 0) || ((unaff_s1 & 0x10) != 0)) {
          *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = *(undefined2 *)(unaff_s0 + 5);
        }
        if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
          *unaff_s5 = *(ushort *)(unaff_s0 + 6);
        }
        if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
          uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                  *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                  *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
          *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 4) = uVar1;
        }
        if ((unaff_s2 != 0) || ((unaff_s1 & 1) != 0)) {
          uVar4 = 0;
          uVar3 = *(ushort *)(unaff_s0 + 2) & 0x7fff;
          if ((unaff_s2 != 0) || ((unaff_s1 & 4) != 0)) {
            switch((int)((*(ushort *)(unaff_s0 + 3) - 1) * 0x10000) >> 0x10) {
            case 0:
              uVar4 = 0x8000;
              break;
            case 1:
              uVar4 = 0x9000;
              break;
            case 2:
              uVar4 = 0xa000;
              break;
            case 3:
              uVar4 = 0xb000;
              break;
            case 4:
              uVar4 = 0xc000;
              break;
            case 5:
              uVar4 = 0xd000;
              break;
            case 6:
              uVar4 = 0xe000;
            }
          }
          if (uVar4 != 0) {
            if (0x7f < *(short *)(unaff_s0 + 2)) {
              S_SVA_OBJ_1A0(uVar4,0x7f);
              return;
            }
            if (*(short *)(unaff_s0 + 2) < 0) {
              uVar3 = 0;
            }
          }
          *(ushort *)(unaff_s4 * 0x10 + DAT_800b47c4) = uVar3 | uVar4;
        }
        if ((unaff_s2 != 0) || ((unaff_s1 & 2) != 0)) {
          uVar4 = 0;
          uVar3 = *(ushort *)((int)unaff_s0 + 10) & 0x7fff;
          if ((unaff_s2 != 0) || ((unaff_s1 & 8) != 0)) {
            switch((int)((*(ushort *)((int)unaff_s0 + 0xe) - 1) * 0x10000) >> 0x10) {
            case 0:
              uVar4 = 0x8000;
              break;
            case 1:
              uVar4 = 0x9000;
              break;
            case 2:
              uVar4 = 0xa000;
              break;
            case 3:
              uVar4 = 0xb000;
              break;
            case 4:
              uVar4 = 0xc000;
              break;
            case 5:
              uVar4 = 0xd000;
              break;
            case 6:
              uVar4 = 0xe000;
            }
          }
          if (uVar4 != 0) {
            if (0x7f < *(short *)((int)unaff_s0 + 10)) {
              S_SVA_OBJ_280(uVar4,0x7f);
              return;
            }
            if (*(short *)((int)unaff_s0 + 10) < 0) {
              uVar3 = 0;
            }
          }
          *(ushort *)(unaff_s4 * 0x10 + DAT_800b47c4 + 2) = uVar3 | uVar4;
        }
        if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
          _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
        }
        if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
          _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
        }
        if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
          *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 8) =
               *(undefined2 *)((int)unaff_s0 + 0x3a);
        }
        if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
          *(undefined2 *)(unaff_s4 * 0x10 + DAT_800b47c4 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
        }
        if ((unaff_s2 != 0) || ((unaff_s1 & 0x800) != 0)) {
          uVar5 = (uint)*(ushort *)(unaff_s0 + 0xc);
          if (0x7f < uVar5) {
            uVar5 = 0x7f;
          }
          uVar6 = 0;
          if (((unaff_s2 != 0) || ((unaff_s1 & 0x100) != 0)) && (unaff_s0[9] == 5)) {
            uVar6 = 0x80;
          }
          iVar2 = unaff_s4 * 0x10 + DAT_800b47c4;
          *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
        }
        if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
          uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
          if (0xf < uVar5) {
            uVar5 = 0xf;
          }
          iVar2 = unaff_s4 * 0x10 + DAT_800b47c4;
          *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff0f | (ushort)(uVar5 << 4);
        }
      } while ((unaff_s2 == 0) && ((unaff_s1 & 0x2000) == 0));
      param_2 = (uint)*(ushort *)(unaff_s0 + 0xd);
      if (0x7f < param_2) {
        param_2 = 0x7f;
      }
      param_3 = 0x100;
    } while ((unaff_s2 == 0) && ((unaff_s1 & 0x200) == 0));
    uVar5 = unaff_s0[10];
    if (uVar5 == 5) {
      S_SVA_OBJ_480();
      return;
    }
    if ((int)uVar5 < 6) {
      if (uVar5 == 1) {
        S_SVA_OBJ_480();
        return;
      }
      S_SVA_OBJ_480();
      return;
    }
    if (uVar5 != 7) break;
    param_3 = 0x300;
  }
  S_SVA_OBJ_480();
  return;
}



/* 800a1e58 */
/* existing catalogue symbol. loop */


void S_SVA_OBJ_5C0(void)

{
  int param_5;
  
  for (; param_5 < 2; param_5 = param_5 + 1) {
  }
  return;
}



/* 800a1e98 */
/* existing catalogue symbol. invokes S_N2P_OBJ_C8 */


uint _spu_note2pitch(int param_1,int param_2,int param_3,int param_4)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  short sVar5;
  
  iVar4 = (int)(((param_3 + ((param_4 + param_2 & 0xffffU) >> 7)) - param_1) * 0x10000) >> 0x10;
  sVar1 = (short)(iVar4 / 0xc);
  sVar5 = sVar1 + -2;
  iVar4 = iVar4 % 0xc;
  iVar3 = iVar4;
  if (iVar4 * 0x10000 < 0) {
    iVar3 = iVar4 + 0xc;
    sVar5 = sVar1 + -3;
  }
  if (-1 < sVar5) {
    uVar2 = S_N2P_OBJ_C8(iVar4,0x3fff);
    return uVar2;
  }
  uVar2 = -(int)sVar5;
  return (uint)(((int)((uint)*(ushort *)(&DAT_800b4c34 + ((iVar3 << 0x10) >> 0xf)) *
                      (uint)*(ushort *)(&DAT_800b4c4c + (param_4 + param_2 & 0x7fU) * 2)) >> 0x10) +
               (1 << (uVar2 - 1 & 0x1f))) >> (uVar2 & 0x1f) & 0xffff;
}



/* 800a1f60 */
/* existing catalogue symbol. visible returns param_2 / body: return param_2; */


undefined2 S_N2P_OBJ_C8(undefined4 param_1,undefined2 param_2)

{
  return param_2;
}



/* 800a1f68 */
/* existing catalogue symbol. loop / invokes S_N2P_OBJ_158, S_N2P_OBJ_1C0, trap */


uint _spu_pitch2note(int param_1,int param_2,ushort param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  ushort *puVar4;
  int in_t1;
  uint in_t2;
  uint uVar5;
  
  uVar5 = 0;
  if (0x3fff < param_3) {
    param_3 = 0x3fff;
  }
  uVar2 = 0;
  uVar1 = (uint)param_3;
  do {
    if ((uVar1 & 1) != 0) {
      uVar5 = uVar2;
    }
    uVar2 = uVar2 + 1;
    uVar1 = (int)(uint)param_3 >> (uVar2 & 0x1f);
  } while ((int)uVar2 < 0xe);
  uVar1 = (uint)param_3 << (0xf - uVar5 & 0x1f);
  iVar3 = 0xb;
  puVar4 = &DAT_800b4c4a;
  do {
    if ((uint)*puVar4 <= (uVar1 & 0xffff)) {
      uVar5 = S_N2P_OBJ_158();
      return uVar5;
    }
    iVar3 = iVar3 + -1;
    puVar4 = puVar4 + -1;
  } while (-1 < iVar3);
  if (*(ushort *)(&DAT_800b4c34 + (in_t2 & 0xffff) * 2) == 0) {
    trap(0x1c00);
  }
  iVar3 = 0x7f;
  puVar4 = &DAT_800b4d4a;
  do {
    if ((uint)*puVar4 <=
        (((uVar1 & 0xffff) << 0xf) / (uint)*(ushort *)(&DAT_800b4c34 + (in_t2 & 0xffff) * 2) &
        0xffff)) {
      uVar5 = S_N2P_OBJ_1C0();
      return uVar5;
    }
    iVar3 = iVar3 + -1;
    puVar4 = puVar4 + -1;
  } while (-1 < iVar3);
  uVar1 = param_2 + in_t1 + 1;
  return (in_t2 + param_1 + (uVar5 - 0xc) * 0xc + ((uVar1 & 0xffff) >> 7) & 0xffff) << 8 |
         uVar1 & 0x7e;
}



/* 800a1ff0 */
/* existing catalogue symbol. loop / invokes S_N2P_OBJ_1C0, trap */


uint S_N2P_OBJ_158(int param_1,int param_2,uint param_3)

{
  uint uVar1;
  ushort *puVar2;
  int iVar3;
  int in_t1;
  uint in_t2;
  int in_t3;
  
  if (*(ushort *)(&DAT_800b4c34 + (in_t2 & 0xffff) * 2) == 0) {
    trap(0x1c00);
  }
  iVar3 = 0x7f;
  puVar2 = &DAT_800b4d4a;
  do {
    if ((uint)*puVar2 <=
        (((param_3 & 0xffff) << 0xf) / (uint)*(ushort *)(&DAT_800b4c34 + (in_t2 & 0xffff) * 2) &
        0xffff)) {
      uVar1 = S_N2P_OBJ_1C0();
      return uVar1;
    }
    iVar3 = iVar3 + -1;
    puVar2 = puVar2 + -1;
  } while (-1 < iVar3);
  uVar1 = param_2 + in_t1 + 1;
  return (in_t2 + param_1 + (in_t3 + -0xc) * 0xc + ((uVar1 & 0xffff) >> 7) & 0xffff) << 8 |
         uVar1 & 0x7e;
}



/* 800a2058 */
/* existing catalogue symbol. Purpose unresolved */


uint S_N2P_OBJ_1C0(int param_1,int param_2)

{
  int in_t1;
  uint uVar1;
  int in_t2;
  int in_t3;
  
  uVar1 = param_2 + in_t1 + 1;
  return (in_t2 + param_1 + (in_t3 + -0xc) * 0xc + ((uVar1 & 0xffff) >> 7) & 0xffff) << 8 |
         uVar1 & 0x7e;
}



/* 800a2098 */
/* existing catalogue symbol. loop / invokes VSYNC_OBJ_164, VSYNC_OBJ_178, VSYNC_OBJ_A4 */


int VSync(int mode)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  do {
  } while (*DAT_800b5040 != *DAT_800b5040);
  uVar1 = *DAT_800b5040 - DAT_800b5044;
  if (mode < 0) {
    iVar2 = VSYNC_OBJ_164();
    return iVar2;
  }
  if (mode != 1) {
    if (0 < mode) {
      iVar2 = VSYNC_OBJ_A4();
      return iVar2;
    }
    iVar2 = 0;
    if (0 < mode) {
      iVar2 = mode + -1;
    }
    VSYNC_OBJ_178(DAT_800b5048,iVar2);
    uVar3 = *DAT_800b503c;
    VSYNC_OBJ_178(DAT_800b6174 + 1,1);
    if (((uVar3 & 0x400000) != 0) && (-1 < (int)(uVar3 ^ *DAT_800b503c))) {
      do {
      } while (((uVar3 ^ *DAT_800b503c) & 0x80000000) == 0);
    }
    DAT_800b5048 = DAT_800b6174;
    do {
      DAT_800b5044 = *DAT_800b5040;
    } while (DAT_800b5044 != *DAT_800b5040);
  }
  return uVar1 & 0xffff;
}



/* 800a20a8 */
/* unresolved. loop / invokes VSYNC_OBJ_164, VSYNC_OBJ_178, VSYNC_OBJ_A4 */


uint resident_entry_800a20a8(int param_1,int *param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  do {
  } while (*param_2 != *param_2);
  uVar1 = *param_2 - DAT_800b5044;
  if (param_1 < 0) {
    uVar1 = VSYNC_OBJ_164();
    return uVar1;
  }
  if (param_1 != 1) {
    if (0 < param_1) {
      uVar1 = VSYNC_OBJ_A4();
      return uVar1;
    }
    iVar2 = 0;
    if (0 < param_1) {
      iVar2 = param_1 + -1;
    }
    VSYNC_OBJ_178(DAT_800b5048,iVar2);
    uVar3 = *DAT_800b503c;
    VSYNC_OBJ_178(DAT_800b6174 + 1,1);
    if (((uVar3 & 0x400000) != 0) && (-1 < (int)(uVar3 ^ *DAT_800b503c))) {
      do {
      } while (((uVar3 ^ *DAT_800b503c) & 0x80000000) == 0);
    }
    DAT_800b5048 = DAT_800b6174;
    do {
      DAT_800b5044 = *DAT_800b5040;
    } while (DAT_800b5044 != *DAT_800b5040);
  }
  return uVar1 & 0xffff;
}



/* 800a213c */
/* existing catalogue symbol. loop / invokes VSYNC_OBJ_178 */


void VSYNC_OBJ_A4(void)

{
  uint uVar1;
  
  VSYNC_OBJ_178();
  uVar1 = *DAT_800b503c;
  VSYNC_OBJ_178(DAT_800b6174 + 1,1);
  if (((uVar1 & 0x400000) != 0) && (-1 < (int)(uVar1 ^ *DAT_800b503c))) {
    do {
    } while (((uVar1 ^ *DAT_800b503c) & 0x80000000) == 0);
  }
  DAT_800b5048 = DAT_800b6174;
  do {
    DAT_800b5044 = *DAT_800b5040;
  } while (*DAT_800b5040 != *DAT_800b5040);
  return;
}



/* 800a21fc */
/* existing catalogue symbol. body: return; */


void VSYNC_OBJ_164(void)

{
  return;
}



/* 800a2210 */
/* existing catalogue symbol. loop / invokes ChangeClearPAD, ChangeClearRCnt, VSYNC_OBJ_200, puts */


void VSYNC_OBJ_178(int param_1,int param_2)

{
  param_2 = param_2 << 0xf;
  do {
    if (param_1 <= DAT_800b6174) {
      return;
    }
    param_2 = param_2 + -1;
  } while (param_2 != -1);
  puts(s_VSync__timeout_80024ae4);
  ChangeClearPAD(0);
  ChangeClearRCnt(3,0);
  VSYNC_OBJ_200();
  return;
}



/* 800a2298 */
/* existing catalogue symbol. body: return; */


void VSYNC_OBJ_200(void)

{
  return;
}



/* 800a22a8 */
/* existing catalogue symbol. body: int iVar1; iVar1 = (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_800b6134 + 0xc))(); return iVar1; */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int ResetCallback(void)

{
  int iVar1;
  
  iVar1 = (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_800b6134 + 0xc))();
  return iVar1;
}



/* 800a22b0 */
/* unresolved. body: int in_v0; (**(code **)(in_v0 + 0xc))(); return; */


void resident_entry_800a22b0(void)

{
  int in_v0;
  
  (**(code **)(in_v0 + 0xc))();
  return;
}



/* 800a22d8 */
/* existing catalogue symbol. body: (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_800b6134 + 8))(); return; */


void InterruptCallback(void)

{
  (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_800b6134 + 8))();
  return;
}



/* 800a22e0 */
/* unresolved. body: int in_v0; (**(code **)(in_v0 + 8))(); return; */


void resident_entry_800a22e0(void)

{
  int in_v0;
  
  (**(code **)(in_v0 + 8))();
  return;
}



/* 800a2308 */
/* existing catalogue symbol. body: (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_800b6134 + 4))(); return; */


void DMACallback(void)

{
  (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_800b6134 + 4))();
  return;
}



/* 800a2310 */
/* unresolved. body: int in_v0; (**(code **)(in_v0 + 4))(); return; */


void resident_entry_800a2310(void)

{
  int in_v0;
  
  (**(code **)(in_v0 + 4))();
  return;
}



/* 800a2338 */
/* existing catalogue symbol. body: int iVar1; iVar1 = (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_800b6134 + 0x14))(4,f); return iVar1; */


int VSyncCallback(f *f)

{
  int iVar1;
  
  iVar1 = (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_800b6134 + 0x14))(4,f);
  return iVar1;
}



/* 800a236c */
/* existing catalogue symbol. body: (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_800b6134 + 0x14))(); return; */


void VSyncCallbacks(void)

{
  (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_800b6134 + 0x14))();
  return;
}



/* 800a2374 */
/* unresolved. body: int in_v0; (**(code **)(in_v0 + 0x14))(); return; */


void resident_entry_800a2374(void)

{
  int in_v0;
  
  (**(code **)(in_v0 + 0x14))();
  return;
}



/* 800a239c */
/* existing catalogue symbol. body: int iVar1; iVar1 = (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_800b6134 + 0x10))(); return iVar1; */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int StopCallback(void)

{
  int iVar1;
  
  iVar1 = (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_800b6134 + 0x10))();
  return iVar1;
}



/* 800a23a4 */
/* unresolved. body: int in_v0; (**(code **)(in_v0 + 0x10))(); return; */


void resident_entry_800a23a4(void)

{
  int in_v0;
  
  (**(code **)(in_v0 + 0x10))();
  return;
}



/* 800a23cc */
/* existing catalogue symbol. body: int iVar1; iVar1 = (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_800b6134 + 0x18))(); return iVar1; */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int RestartCallback(void)

{
  int iVar1;
  
  iVar1 = (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_800b6134 + 0x18))();
  return iVar1;
}



/* 800a23d4 */
/* unresolved. body: int in_v0; (**(code **)(in_v0 + 0x18))(); return; */


void resident_entry_800a23d4(void)

{
  int in_v0;
  
  (**(code **)(in_v0 + 0x18))();
  return;
}



/* 800a23fc */
/* existing catalogue symbol. body: return (uint)DAT_800b50ae; */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int CheckCallback(void)

{
  return (uint)DAT_800b50ae;
}



/* 800a240c */
/* existing catalogue symbol. body: return *DAT_800b613c; */


undefined2 GetIntrMask(void)

{
  return *DAT_800b613c;
}



/* 800a2424 */
/* existing catalogue symbol. Purpose unresolved */


undefined2 SetIntrMask(undefined2 param_1)

{
  undefined2 uVar1;
  
  uVar1 = *DAT_800b613c;
  *DAT_800b613c = param_1;
  return uVar1;
}



/* 800a243c */
/* existing catalogue symbol. invokes HookEntryInt, INTR_OBJ_26C, INTR_OBJ_69C, setjmp, startIntrDMA, startIntrVSync */


undefined2 * INTR_OBJ_194(void)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  undefined2 *puVar3;
  int iVar4;
  undefined4 uVar5;
  
  puVar2 = DAT_800b613c;
  puVar1 = DAT_800b6138;
  puVar3 = (undefined2 *)0x0;
  if (DAT_800b50ac == 0) {
    *DAT_800b613c = 0;
    *puVar1 = *puVar2;
    *DAT_800b6140 = 0x33333333;
    INTR_OBJ_69C(&DAT_800b50ac,0x41a);
    iVar4 = setjmp((__jmp_buf_tag *)&DAT_800b50e4);
    if (iVar4 != 0) {
      INTR_OBJ_26C();
    }
    DAT_800b50e8 = &DAT_800b60c4;
    HookEntryInt(&DAT_800b50e4);
    DAT_800b50ac = 1;
    uVar5 = startIntrVSync();
    *(undefined4 *)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_800b6134 + 0x14) = uVar5;
    uVar5 = startIntrDMA();
    *(undefined4 *)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_800b6134 + 4) = uVar5;
    resident_entry_800af300();
    puVar3 = &DAT_800b50ac;
    resident_entry_800af3c8();
  }
  return puVar3;
}



/* 800a2514 */
/* existing catalogue symbol. loop / indirect call expression / invokes ReturnFromException, printf */


void INTR_OBJ_26C(void)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  code **ppcVar5;
  
  if (DAT_800b50ac == 0) {
                    /* WARNING: Subroutine does not return */
    printf(s_unexpected_interrupt__04x__80024b28,(uint)*DAT_800b6138);
  }
  DAT_800b50ae = 1;
  uVar2 = (uint)(*DAT_800b613c & DAT_800b50dc & *DAT_800b6138);
  if (uVar2 != 0) {
    do {
      ppcVar5 = (code **)&DAT_800b50b0;
      for (uVar4 = 0; (uVar2 != 0 && ((int)uVar4 < 0xb)); uVar4 = uVar4 + 1) {
        if ((uVar2 & 1) != 0) {
          *DAT_800b6138 = ~(ushort)(1 << (uVar4 & 0x1f));
          if (*ppcVar5 != (code *)0x0) {
            (**ppcVar5)();
          }
        }
        ppcVar5 = ppcVar5 + 1;
        uVar2 = uVar2 >> 1;
      }
      uVar2 = (uint)(*DAT_800b613c & DAT_800b50dc & *DAT_800b6138);
    } while (uVar2 != 0);
  }
  if ((*DAT_800b6138 & *DAT_800b613c) == 0) {
    DAT_800b6144 = 0;
  }
  else {
    iVar3 = DAT_800b6144 + 1;
    bVar1 = 0x800 < DAT_800b6144;
    DAT_800b6144 = iVar3;
    if (bVar1) {
                    /* WARNING: Subroutine does not return */
      printf(s_intr_timeout__04x__04x__80024b44,(uint)*DAT_800b6138,(uint)*DAT_800b613c);
    }
  }
  DAT_800b50ae = 0;
  ReturnFromException();
  return;
}



/* 800a2564 */
/* unresolved. loop / indirect call expression / invokes ReturnFromException, printf */


void resident_entry_800a2564(void)

{
  bool bVar1;
  ushort *puVar2;
  uint uVar3;
  int iVar4;
  int unaff_s1;
  uint uVar5;
  code **ppcVar6;
  
  ReturnFromException();
  puVar2 = DAT_800b6138;
  *(undefined2 *)(unaff_s1 + 2) = 1;
  uVar3 = (uint)(*DAT_800b613c & *(ushort *)(unaff_s1 + 0x30) & *puVar2);
  if (uVar3 != 0) {
    do {
      ppcVar6 = (code **)(unaff_s1 + 4);
      for (uVar5 = 0; (uVar3 != 0 && ((int)uVar5 < 0xb)); uVar5 = uVar5 + 1) {
        if ((uVar3 & 1) != 0) {
          *DAT_800b6138 = ~(ushort)(1 << (uVar5 & 0x1f));
          if (*ppcVar6 != (code *)0x0) {
            (**ppcVar6)();
          }
        }
        ppcVar6 = ppcVar6 + 1;
        uVar3 = uVar3 >> 1;
      }
      uVar3 = (uint)(*DAT_800b613c & DAT_800b50dc & *DAT_800b6138);
    } while (uVar3 != 0);
  }
  if ((*DAT_800b6138 & *DAT_800b613c) == 0) {
    DAT_800b6144 = 0;
  }
  else {
    iVar4 = DAT_800b6144 + 1;
    bVar1 = 0x800 < DAT_800b6144;
    DAT_800b6144 = iVar4;
    if (bVar1) {
                    /* WARNING: Subroutine does not return */
      printf(s_intr_timeout__04x__04x__80024b44,(uint)*DAT_800b6138,(uint)*DAT_800b613c);
    }
  }
  DAT_800b50ae = 0;
  ReturnFromException();
  return;
}



/* 800a2698 */
/* unresolved. invokes INTR_OBJ_410 */


void resident_entry_800a2698(void)

{
  DAT_800b6144 = 0;
  *DAT_800b6138 = 0;
  INTR_OBJ_410();
  return;
}



/* 800a26b8 */
/* existing catalogue symbol. invokes ReturnFromException / body: DAT_800b50ae = 0; ReturnFromException(); return; */


void INTR_OBJ_410(void)

{
  DAT_800b50ae = 0;
  ReturnFromException();
  return;
}



/* 800a26e4 */
/* existing catalogue symbol. invokes ChangeClearPAD, ChangeClearRCnt, INTR_OBJ_4EC */


int INTR_OBJ_43C(uint param_1,int param_2)

{
  ushort uVar1;
  ushort uVar2;
  int *piVar3;
  int iVar4;
  
  piVar3 = &DAT_800b50b0 + param_1;
  iVar4 = *piVar3;
  if ((param_2 != iVar4) && (DAT_800b50ac != 0)) {
    uVar1 = *DAT_800b613c;
    *DAT_800b613c = 0;
    if (param_2 != 0) {
      *piVar3 = param_2;
      DAT_800b50dc = DAT_800b50dc | (ushort)(1 << (param_1 & 0x1f));
      iVar4 = INTR_OBJ_4EC();
      return iVar4;
    }
    uVar2 = ~(ushort)(1 << (param_1 & 0x1f));
    *piVar3 = 0;
    DAT_800b50dc = DAT_800b50dc & uVar2;
    if (param_1 == 0) {
      ChangeClearPAD(1);
      ChangeClearRCnt(3,1);
    }
    if (param_1 == 4) {
      ChangeClearRCnt(0,1);
    }
    if (param_1 == 5) {
      ChangeClearRCnt(1,1);
    }
    if (param_1 == 6) {
      ChangeClearRCnt(2,1);
    }
    *DAT_800b613c = uVar1 & uVar2;
  }
  return iVar4;
}



/* 800a2794 */
/* existing catalogue symbol. invokes ChangeClearPAD, ChangeClearRCnt */


void INTR_OBJ_4EC(void)

{
  int unaff_s1;
  int unaff_s2;
  undefined2 unaff_s3;
  
  if (unaff_s1 == 0) {
    ChangeClearPAD((uint)(unaff_s2 == 0));
    ChangeClearRCnt(3,(uint)(unaff_s2 == 0));
  }
  if (unaff_s1 == 4) {
    ChangeClearRCnt(0,unaff_s2 == 0);
  }
  if (unaff_s1 == 5) {
    ChangeClearRCnt(1,unaff_s2 == 0);
  }
  if (unaff_s1 == 6) {
    ChangeClearRCnt(2,unaff_s2 == 0);
  }
  *DAT_800b613c = unaff_s3;
  return;
}



/* 800a282c */
/* existing catalogue symbol. invokes ResetEntryInt */


undefined2 * INTR_OBJ_584(void)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  
  puVar2 = (undefined2 *)0x0;
  if (DAT_800b50ac != 0) {
    resident_entry_800af3b8();
    puVar1 = DAT_800b613c;
    puVar2 = DAT_800b6138;
    DAT_800b50de = *DAT_800b613c;
    DAT_800b50e0 = *DAT_800b6140;
    *DAT_800b613c = 0;
    *puVar2 = *puVar1;
    *DAT_800b6140 = *DAT_800b6140 & 0x77777777;
    ResetEntryInt();
    DAT_800b50ac = 0;
    puVar2 = &DAT_800b50ac;
  }
  return puVar2;
}



/* 800a28cc */
/* existing catalogue symbol. visible returns 0 / invokes HookEntryInt, INTR_OBJ_68C */


undefined4 INTR_OBJ_624(void)

{
  undefined4 uVar1;
  
  if (DAT_800b50ac == 0) {
    HookEntryInt(&DAT_800b50e4);
    DAT_800b50ac = 1;
    *DAT_800b613c = DAT_800b50de;
    *DAT_800b6140 = DAT_800b50e0;
    resident_entry_800af3c8();
    uVar1 = INTR_OBJ_68C();
    return uVar1;
  }
  return 0;
}



/* 800a2934 */
/* existing catalogue symbol. body: return; */


void INTR_OBJ_68C(void)

{
  return;
}



/* 800a2944 */
/* existing catalogue symbol. loop */


void INTR_OBJ_69C(undefined4 *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = param_2 + -1;
  if (param_2 != 0) {
    do {
      *param_1 = 0;
      iVar1 = iVar1 + -1;
      param_1 = param_1 + 1;
    } while (iVar1 != -1);
  }
  return;
}



/* 800a2968 */
/* existing catalogue symbol. invokes INTR_VB_OBJ_F0, InterruptCallback */


code * startIntrVSync(void)

{
  *DAT_800b6178 = 0x100;
  DAT_800b6174 = 0;
  INTR_VB_OBJ_F0(&DAT_800b6154,8);
  InterruptCallback(0,INTR_VB_OBJ_58);
  return INTR_VB_OBJ_C4;
}



/* 800a29c0 */
/* existing catalogue symbol. loop / indirect call expression */


void INTR_VB_OBJ_58(void)

{
  code **ppcVar1;
  int iVar2;
  
  iVar2 = 0;
  ppcVar1 = (code **)&DAT_800b6154;
  DAT_800b6174 = DAT_800b6174 + 1;
  do {
    if (*ppcVar1 != (code *)0x0) {
      (**ppcVar1)();
    }
    iVar2 = iVar2 + 1;
    ppcVar1 = ppcVar1 + 1;
  } while (iVar2 < 8);
  return;
}



/* 800a29c8 */
/* unresolved. loop / indirect call expression */


void resident_entry_800a29c8(void)

{
  int in_v0;
  code **ppcVar1;
  int iVar2;
  
  iVar2 = 0;
  ppcVar1 = (code **)&DAT_800b6154;
  DAT_800b6174 = in_v0 + 1;
  do {
    if (*ppcVar1 != (code *)0x0) {
      (**ppcVar1)();
    }
    iVar2 = iVar2 + 1;
    ppcVar1 = ppcVar1 + 1;
  } while (iVar2 < 8);
  return;
}



/* 800a2a2c */
/* existing catalogue symbol. Purpose unresolved */


void INTR_VB_OBJ_C4(int param_1,int param_2)

{
  if (param_2 != (&DAT_800b6154)[param_1]) {
    (&DAT_800b6154)[param_1] = param_2;
  }
  return;
}



/* 800a2a58 */
/* existing catalogue symbol. loop */


void INTR_VB_OBJ_F0(undefined4 *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = param_2 + -1;
  if (param_2 != 0) {
    do {
      *param_1 = 0;
      iVar1 = iVar1 + -1;
      param_1 = param_1 + 1;
    } while (iVar1 != -1);
  }
  return;
}



/* 800a2a88 */
/* existing catalogue symbol. invokes INTR_DMA_OBJ_278, InterruptCallback */


code * startIntrDMA(void)

{
  INTR_DMA_OBJ_278(&DAT_800b6188,8);
  *DAT_800b6184 = 0;
  InterruptCallback(3,INTR_DMA_OBJ_4C);
  return INTR_DMA_OBJ_1CC;
}



/* 800a2ad4 */
/* existing catalogue symbol. loop / indirect call expression / invokes printf */


void INTR_DMA_OBJ_4C(void)

{
  int iVar1;
  uint uVar2;
  code **ppcVar3;
  
  uVar2 = *DAT_800b6184 >> 0x18 & 0x7f;
  if (uVar2 != 0) {
    do {
      ppcVar3 = (code **)&DAT_800b6188;
      for (iVar1 = 0; (uVar2 != 0 && (iVar1 < 7)); iVar1 = iVar1 + 1) {
        if ((uVar2 & 1) != 0) {
          *DAT_800b6184 = *DAT_800b6184 & (1 << (iVar1 + 0x18U & 0x1f) | 0xffffffU);
          if (*ppcVar3 != (code *)0x0) {
            (**ppcVar3)();
          }
        }
        ppcVar3 = ppcVar3 + 1;
        uVar2 = uVar2 >> 1;
      }
      uVar2 = *DAT_800b6184 >> 0x18 & 0x7f;
    } while (uVar2 != 0);
  }
  if (((*DAT_800b6184 & 0xff000000) != 0x80000000) && ((*DAT_800b6184 & 0x8000) == 0)) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  printf(s_DMA_bus_error__code__08x_80024b64,*DAT_800b6184);
}



/* 800a2adc */
/* unresolved. loop / indirect call expression / invokes printf */


void resident_entry_800a2adc(void)

{
  uint *in_v0;
  int iVar1;
  uint uVar2;
  code **ppcVar3;
  
  uVar2 = *in_v0 >> 0x18 & 0x7f;
  if (uVar2 != 0) {
    do {
      ppcVar3 = (code **)&DAT_800b6188;
      for (iVar1 = 0; (uVar2 != 0 && (iVar1 < 7)); iVar1 = iVar1 + 1) {
        if ((uVar2 & 1) != 0) {
          *DAT_800b6184 = *DAT_800b6184 & (1 << (iVar1 + 0x18U & 0x1f) | 0xffffffU);
          if (*ppcVar3 != (code *)0x0) {
            (**ppcVar3)();
          }
        }
        ppcVar3 = ppcVar3 + 1;
        uVar2 = uVar2 >> 1;
      }
      uVar2 = *DAT_800b6184 >> 0x18 & 0x7f;
    } while (uVar2 != 0);
  }
  if (((*DAT_800b6184 & 0xff000000) != 0x80000000) && ((*DAT_800b6184 & 0x8000) == 0)) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  printf(s_DMA_bus_error__code__08x_80024b64,*DAT_800b6184);
}



/* 800a2bfc */
/* existing catalogue symbol. invokes printf / body: printf(s_MADR__d___08x_80024b80); */


void INTR_DMA_OBJ_174(void)

{
                    /* WARNING: Subroutine does not return */
  printf(s_MADR__d___08x_80024b80);
}



/* 800a2c24 */
/* unresolved. invokes printf */


void resident_entry_800a2c24(void)

{
  int unaff_s0;
  
  if (6 < unaff_s0) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  printf(s_MADR__d___08x_80024b80);
}



/* 800a2c54 */
/* existing catalogue symbol. invokes INTR_DMA_OBJ_270 */


int INTR_DMA_OBJ_1CC(int param_1,int param_2)

{
  uint *puVar1;
  int *piVar2;
  int iVar3;
  
  puVar1 = DAT_800b6184;
  piVar2 = &DAT_800b6188 + param_1;
  iVar3 = *piVar2;
  if (param_2 != iVar3) {
    if (param_2 != 0) {
      *piVar2 = param_2;
      *puVar1 = *puVar1 & 0xffffff | 1 << (param_1 + 0x10U & 0x1f) | 0x800000U;
      iVar3 = INTR_DMA_OBJ_270();
      return iVar3;
    }
    *piVar2 = 0;
    *puVar1 = (*puVar1 & 0xffffff | 0x800000) & ~(1 << (param_1 + 0x10U & 0x1f));
  }
  return iVar3;
}



/* 800a2cf8 */
/* existing catalogue symbol. body: return; */


void INTR_DMA_OBJ_270(void)

{
  return;
}



/* 800a2d00 */
/* existing catalogue symbol. loop */


void INTR_DMA_OBJ_278(undefined4 *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = param_2 + -1;
  if (param_2 != 0) {
    do {
      *param_1 = 0;
      iVar1 = iVar1 + -1;
      param_1 = param_1 + 1;
    } while (iVar1 != -1);
  }
  return;
}



/* 800a2d28 */
/* upstream candidate. Purpose unresolved */


/* Possible VMODE.OBJ/SetVideoMode */

undefined4 resident_set_video_mode_800a2d28(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = DAT_800b61b4;
  DAT_800b61b4 = param_1;
  return uVar1;
}



/* 800a2d3c */
/* upstream candidate. body: return DAT_800b61b4; */


/* Possible VMODE.OBJ/GetVideoMode
   Possible SSVM_2.OBJ/SsGetVoiceMask
   Possible GS_125.OBJ/GsGetWorkBase */

undefined4 resident_get_video_mode_800a2d3c(void)

{
  return DAT_800b61b4;
}



/* 800a2d58 */
/* existing catalogue symbol. loop / invokes EVENT_OBJ_80, EVENT_OBJ_90, printf */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int CdInit(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 4;
  do {
    iVar1 = EVENT_OBJ_90();
    if (iVar1 == 1) {
      DAT_800b625c = EVENT_OBJ_CC;
      DAT_800b6260 = EVENT_OBJ_F4;
      DAT_800b61c4 = EVENT_OBJ_11C;
      DAT_800b61c8 = 0;
      iVar2 = EVENT_OBJ_80();
      return iVar2;
    }
    iVar2 = iVar2 + -1;
  } while (iVar2 != -1);
                    /* WARNING: Subroutine does not return */
  printf(s_CdInit__Init_failed_80024b94);
}



/* 800a2dd4 */
/* listing expression. visible returns 0 / body: return 0; */


undefined4 resident_return_0_800a2dd4(void)

{
  return 0;
}



/* 800a2dd8 */
/* existing catalogue symbol. body: return; */


void EVENT_OBJ_80(void)

{
  return;
}



/* 800a2de8 */
/* existing catalogue symbol. visible returns 0 / invokes EVENT_OBJ_BC */


undefined4 EVENT_OBJ_90(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = resident_entry_800a4608();
  if (iVar1 == 0) {
    resident_entry_800a44cc();
    uVar2 = EVENT_OBJ_BC();
    return uVar2;
  }
  return 0;
}



/* 800a2e14 */
/* existing catalogue symbol. body: return; */


void EVENT_OBJ_BC(void)

{
  return;
}



/* 800a2e24 */
/* existing catalogue symbol. invokes DeliverEvent / body: DeliverEvent(0xf0000003,0x20); return; */


void EVENT_OBJ_CC(void)

{
  DeliverEvent(0xf0000003,0x20);
  return;
}



/* 800a2e4c */
/* existing catalogue symbol. invokes DeliverEvent / body: DeliverEvent(0xf0000003,0x40); return; */


void EVENT_OBJ_F4(void)

{
  DeliverEvent(0xf0000003,0x40);
  return;
}



/* 800a2e74 */
/* existing catalogue symbol. invokes DeliverEvent / body: DeliverEvent(0xf0000003,0x40); return; */


void EVENT_OBJ_11C(void)

{
  DeliverEvent(0xf0000003,0x40);
  return;
}



/* 800a2ea8 */
/* upstream candidate. body: return (undefined)DAT_800b6268; */


/* Possible S_003.OBJ/CdStatus
   Possible S_004.OBJ/CdMode
   Possible S_005.OBJ/CdLastCom */

undefined resident_cd_status_800a2ea8(void)

{
  return (undefined)DAT_800b6268;
}



/* 800a2eb8 */
/* upstream candidate. body: return DAT_800b6278; */


/* Possible S_003.OBJ/CdStatus
   Possible S_004.OBJ/CdMode
   Possible S_005.OBJ/CdLastCom */

undefined resident_cd_mode_800a2eb8(void)

{
  return DAT_800b6278;
}



/* 800a2ec8 */
/* upstream candidate. body: return DAT_800b6279; */


/* Possible S_003.OBJ/CdStatus
   Possible S_004.OBJ/CdMode
   Possible S_005.OBJ/CdLastCom */

undefined resident_cd_last_com_800a2ec8(void)

{
  return DAT_800b6279;
}



/* 800a2ed8 */
/* unresolved. body: return &DAT_800b6274; */


undefined1 * resident_entry_800a2ed8(void)

{
  return &DAT_800b6274;
}



/* 800a2ee4 */
/* unresolved. Purpose unresolved */


undefined4 resident_entry_800a2ee4(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  if (param_1 == 2) {
    resident_entry_800a45bc();
    uVar1 = 1;
  }
  else {
    iVar2 = resident_entry_800a4608();
    uVar1 = 0;
    if ((iVar2 == 0) && (uVar1 = 1, param_1 == 1)) {
      iVar2 = resident_entry_800a44cc();
      uVar1 = 0;
      if (iVar2 == 0) {
        uVar1 = 1;
      }
    }
  }
  return uVar1;
}



/* 800a2f50 */
/* unresolved. body: FUN_800a43f8(); return; */


/* Possible ATOI_1.OBJ/atol
   Possible D2_001.OBJ/DsClose
   Possible D2_003.OBJ/DsShellOpen
   Possible D3_004.OBJ/DsDataSync
   Possible PADSTOP.OBJ/PadStop
   Possible SSNOFF.OBJ/SsSetNoiseOff
   Possible SSQUIT.OBJ/SsQuit
   Possible GS_106.OBJ/GsSetProjection
   Possible S_008.OBJ/CdFlush
   Possible S_012.OBJ/CdSync
   Possible S_013.OBJ/CdReady
   Possible S_024.OBJ/CdDataSync */

void resident_entry_800a2f50(void)

{
  resident_entry_800a43f8();
  return;
}



/* 800a2f70 */
/* upstream candidate. Purpose unresolved */


undefined4 resident_cd_set_debug_800a2f70(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = DAT_800b6264;
  DAT_800b6264 = param_1;
  return uVar1;
}



/* 800a2f84 */
/* unresolved. Purpose unresolved */


undefined * resident_entry_800a2f84(uint param_1)

{
  undefined *puVar1;
  
  if ((param_1 & 0xff) < 0x1c) {
    puVar1 = (&PTR_s_CdlSync_800b6280)[param_1 & 0xff];
  }
  else {
    puVar1 = &DAT_80024bb4;
  }
  return puVar1;
}



/* 800a2fb8 */
/* unresolved. Purpose unresolved */


undefined * resident_entry_800a2fb8(uint param_1)

{
  undefined *puVar1;
  
  if ((param_1 & 0xff) < 7) {
    puVar1 = (&PTR_s_NoIntr_800b6300)[param_1 & 0xff];
  }
  else {
    puVar1 = &DAT_80024bb4;
  }
  return puVar1;
}



/* 800a2fec */
/* unresolved. body: FUN_800a3a1c(); return; */


/* Possible ATOI_1.OBJ/atol
   Possible D2_001.OBJ/DsClose
   Possible D2_003.OBJ/DsShellOpen
   Possible D3_004.OBJ/DsDataSync
   Possible PADSTOP.OBJ/PadStop
   Possible SSNOFF.OBJ/SsSetNoiseOff
   Possible SSQUIT.OBJ/SsQuit
   Possible GS_106.OBJ/GsSetProjection
   Possible S_008.OBJ/CdFlush
   Possible S_012.OBJ/CdSync
   Possible S_013.OBJ/CdReady
   Possible S_024.OBJ/CdDataSync */

void resident_entry_800a2fec(void)

{
  resident_entry_800a3a1c();
  return;
}



/* 800a300c */
/* unresolved. body: FUN_800a3c9c(); return; */


/* Possible ATOI_1.OBJ/atol
   Possible D2_001.OBJ/DsClose
   Possible D2_003.OBJ/DsShellOpen
   Possible D3_004.OBJ/DsDataSync
   Possible PADSTOP.OBJ/PadStop
   Possible SSNOFF.OBJ/SsSetNoiseOff
   Possible SSQUIT.OBJ/SsQuit
   Possible GS_106.OBJ/GsSetProjection
   Possible S_008.OBJ/CdFlush
   Possible S_012.OBJ/CdSync
   Possible S_013.OBJ/CdReady
   Possible S_024.OBJ/CdDataSync */

void resident_entry_800a300c(void)

{
  resident_entry_800a3c9c();
  return;
}



/* 800a302c */
/* unresolved. Purpose unresolved */


undefined4 resident_entry_800a302c(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = DAT_800b625c;
  DAT_800b625c = param_1;
  return uVar1;
}



/* 800a3040 */
/* unresolved. Purpose unresolved */


undefined4 resident_entry_800a3040(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = DAT_800b6260;
  DAT_800b6260 = param_1;
  return uVar1;
}



/* 800a3054 */
/* unresolved. loop / visible returns 0, 1 */


undefined4 resident_entry_800a3054(byte param_1,int param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = DAT_800b625c;
  iVar3 = 3;
  while( true ) {
    DAT_800b625c = 0;
    if ((param_1 != 1) && (((byte)DAT_800b6268 & 0x10) != 0)) {
      resident_entry_800a3f64(1,0,0,0);
    }
    if ((((param_2 == 0) || (*(int *)(&DAT_800b61d4 + (uint)param_1 * 4) == 0)) ||
        (iVar2 = resident_entry_800a3f64(2,param_2,param_3,0), iVar2 == 0)) &&
       (DAT_800b625c = uVar1, iVar2 = resident_entry_800a3f64(param_1,param_2,param_3,0), iVar2 == 0)) break;
    iVar3 = iVar3 + -1;
    if (iVar3 == -1) {
      DAT_800b625c = uVar1;
      return 0;
    }
  }
  return 1;
}



/* 800a3190 */
/* unresolved. loop / visible returns 0, 1 */


undefined4 resident_entry_800a3190(byte param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = DAT_800b625c;
  iVar3 = 3;
  while( true ) {
    DAT_800b625c = 0;
    if ((param_1 != 1) && (((byte)DAT_800b6268 & 0x10) != 0)) {
      resident_entry_800a3f64(1,0,0,0);
    }
    if ((((param_2 == 0) || (*(int *)(&DAT_800b61d4 + (uint)param_1 * 4) == 0)) ||
        (iVar2 = resident_entry_800a3f64(2,param_2,0,0), iVar2 == 0)) &&
       (DAT_800b625c = uVar1, iVar2 = resident_entry_800a3f64(param_1,param_2,0,1), iVar2 == 0)) break;
    iVar3 = iVar3 + -1;
    if (iVar3 == -1) {
      DAT_800b625c = uVar1;
      return 0;
    }
  }
  return 1;
}



/* 800a32c4 */
/* unresolved. loop */


bool resident_entry_800a32c4(byte param_1,int param_2,undefined4 param_3)

{
  undefined4 uVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  uVar1 = DAT_800b625c;
  iVar5 = 3;
  do {
    DAT_800b625c = 0;
    if ((param_1 != 1) && (((byte)DAT_800b6268 & 0x10) != 0)) {
      resident_entry_800a3f64(1,0,0,0);
    }
    if (((param_2 == 0) || (*(int *)(&DAT_800b61d4 + (uint)param_1 * 4) == 0)) ||
       (iVar3 = resident_entry_800a3f64(2,param_2,param_3,0), iVar3 == 0)) {
      DAT_800b625c = uVar1;
      iVar3 = resident_entry_800a3f64(param_1,param_2,param_3,0);
      iVar4 = 0;
      if (iVar3 == 0) break;
    }
    iVar5 = iVar5 + -1;
    iVar4 = -1;
    DAT_800b625c = uVar1;
  } while (iVar5 != -1);
  if (iVar4 == 0) {
    iVar5 = resident_entry_800a3a1c(0,param_3);
    bVar2 = iVar5 == 2;
  }
  else {
    bVar2 = false;
  }
  return bVar2;
}



/* 800a3410 */
/* existing catalogue symbol. visible returns 1 / body: FUN_800a4370(); return 1; */


/* Possible S_020.OBJ/CdMix */

int DsMix(DslATV *vol)

{
  resident_entry_800a4370();
  return 1;
}



/* 800a3430 */
/* existing catalogue symbol. invokes CD_getsector / body: int iVar1; iVar1 = CD_getsector(); return (uint)(iVar1 == 0); */


/* Possible D3_003.OBJ/DsGetSector2
   Possible S_021.OBJ/CdGetSector
   Possible S_022.OBJ/CdGetSector2 */

int DsGetSector(void *madr,int size)

{
  int iVar1;
  
  iVar1 = CD_getsector();
  return (uint)(iVar1 == 0);
}



/* 800a3450 */
/* unresolved. body: int iVar1; iVar1 = FUN_800a4a50(); return iVar1 == 0; */


/* Possible D3_002.OBJ/DsGetSector
   Possible D3_003.OBJ/DsGetSector2
   Possible S_021.OBJ/CdGetSector
   Possible S_022.OBJ/CdGetSector2 */

bool resident_entry_800a3450(void)

{
  int iVar1;
  
  iVar1 = resident_entry_800a4a50();
  return iVar1 == 0;
}



/* 800a3470 */
/* unresolved. invokes DMACallback / body: DMACallback(3,param_1); return; */


void resident_entry_800a3470(undefined4 param_1)

{
  DMACallback(3,param_1);
  return;
}



/* 800a3494 */
/* unresolved. body: FUN_800a47e8(); return; */


/* Possible ATOI_1.OBJ/atol
   Possible D2_001.OBJ/DsClose
   Possible D2_003.OBJ/DsShellOpen
   Possible D3_004.OBJ/DsDataSync
   Possible PADSTOP.OBJ/PadStop
   Possible SSNOFF.OBJ/SsSetNoiseOff
   Possible SSQUIT.OBJ/SsQuit
   Possible GS_106.OBJ/GsSetProjection
   Possible S_008.OBJ/CdFlush
   Possible S_012.OBJ/CdSync
   Possible S_013.OBJ/CdReady
   Possible S_024.OBJ/CdDataSync */

void resident_entry_800a3494(void)

{
  resident_entry_800a47e8();
  return;
}



/* 800a34b8 */
/* upstream candidate. switch dispatch / loop / invokes printf, puts */


undefined4 resident_cd_getintr_800a34b8(void)

{
  byte bVar1;
  undefined4 uVar2;
  byte *pbVar3;
  byte *pbVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  byte local_20;
  byte local_18 [8];
  
  *DAT_800b6520 = 1;
  local_20 = *DAT_800b652c & 7;
  uVar7 = 0;
  if (local_20 == 0) {
    uVar2 = 0;
  }
  else {
    while (iVar5 = 0, local_20 != (*DAT_800b652c & 7)) {
      local_20 = *DAT_800b652c & 7;
    }
    do {
      pbVar3 = local_18 + iVar5;
      iVar6 = iVar5;
      if ((*DAT_800b6520 & 0x20) == 0) break;
      iVar5 = iVar5 + 1;
      *pbVar3 = *DAT_800b6524;
      iVar6 = iVar5;
    } while (iVar5 < 8);
    for (; iVar5 < 8; iVar5 = iVar5 + 1) {
      local_18[iVar5] = 0;
    }
    *DAT_800b6520 = 1;
    *DAT_800b652c = 7;
    *DAT_800b6528 = 7;
    if ((local_20 != 3) || (*(int *)(&DAT_800b6420 + (uint)DAT_800b6279 * 4) != 0)) {
      if (((DAT_800b6268 & 0x10) == 0) && ((local_18[0] & 0x10) != 0)) {
        DAT_800b6270 = DAT_800b6270 + 1;
      }
      DAT_800b6268 = (uint)local_18[0];
      DAT_800b626c = (uint)local_18[1];
      uVar7 = DAT_800b6268 & 0x1d;
    }
    if ((local_20 == 5) && (2 < DAT_800b6264)) {
                    /* WARNING: Subroutine does not return */
      printf(s_DiskError__80024d2c);
    }
    switch(local_20) {
    case 1:
      if ((uVar7 != 0) && (iVar6 == 1)) {
        uVar7 = 0;
      }
      DAT_800b6539 = 1;
      if (uVar7 != 0) {
        DAT_800b6539 = 5;
      }
      pbVar3 = &DAT_800c7ec8;
      pbVar4 = local_18;
      iVar5 = 7;
      do {
        bVar1 = *pbVar4;
        pbVar4 = pbVar4 + 1;
        iVar5 = iVar5 + -1;
        *pbVar3 = bVar1;
        pbVar3 = pbVar3 + 1;
      } while (iVar5 != -1);
      *DAT_800b6520 = 0;
      uVar2 = 4;
      *DAT_800b652c = 0;
      break;
    case 2:
      DAT_800b6538 = 2;
      if (uVar7 != 0) {
        DAT_800b6538 = 5;
      }
      pbVar3 = &DAT_800c7ec0;
      pbVar4 = local_18;
      iVar5 = 7;
      do {
        bVar1 = *pbVar4;
        pbVar4 = pbVar4 + 1;
        iVar5 = iVar5 + -1;
        *pbVar3 = bVar1;
        pbVar3 = pbVar3 + 1;
      } while (iVar5 != -1);
      uVar2 = 2;
      break;
    case 3:
      if (uVar7 == 0) {
        if (*(int *)(&DAT_800b6320 + (uint)DAT_800b6279 * 4) == 0) {
          DAT_800b6538 = 2;
          pbVar3 = &DAT_800c7ec0;
          pbVar4 = local_18;
          iVar5 = 7;
          do {
            bVar1 = *pbVar4;
            pbVar4 = pbVar4 + 1;
            iVar5 = iVar5 + -1;
            *pbVar3 = bVar1;
            pbVar3 = pbVar3 + 1;
          } while (iVar5 != -1);
          uVar2 = 2;
        }
        else {
          DAT_800b6538 = 3;
          pbVar3 = &DAT_800c7ec0;
          pbVar4 = local_18;
          iVar5 = 7;
          do {
            bVar1 = *pbVar4;
            pbVar4 = pbVar4 + 1;
            iVar5 = iVar5 + -1;
            *pbVar3 = bVar1;
            pbVar3 = pbVar3 + 1;
          } while (iVar5 != -1);
          uVar2 = 1;
        }
      }
      else {
        DAT_800b6538 = 5;
        pbVar3 = &DAT_800c7ec0;
        pbVar4 = local_18;
        iVar5 = 7;
        do {
          bVar1 = *pbVar4;
          pbVar4 = pbVar4 + 1;
          iVar5 = iVar5 + -1;
          *pbVar3 = bVar1;
          pbVar3 = pbVar3 + 1;
        } while (iVar5 != -1);
        uVar2 = 2;
      }
      break;
    case 4:
      pbVar3 = &DAT_800c7ed0;
      DAT_800b653a = 4;
      pbVar4 = local_18;
      DAT_800b6539 = 4;
      iVar5 = 7;
      do {
        bVar1 = *pbVar4;
        pbVar4 = pbVar4 + 1;
        iVar5 = iVar5 + -1;
        *pbVar3 = bVar1;
        pbVar3 = pbVar3 + 1;
      } while (iVar5 != -1);
      pbVar3 = &DAT_800c7ec8;
      pbVar4 = local_18;
      iVar5 = 7;
      do {
        bVar1 = *pbVar4;
        pbVar4 = pbVar4 + 1;
        iVar5 = iVar5 + -1;
        *pbVar3 = bVar1;
        pbVar3 = pbVar3 + 1;
      } while (iVar5 != -1);
      uVar2 = 4;
      break;
    case 5:
      pbVar3 = &DAT_800c7ec0;
      DAT_800b6539 = 5;
      pbVar4 = local_18;
      DAT_800b6538 = 5;
      iVar5 = 7;
      do {
        bVar1 = *pbVar4;
        pbVar4 = pbVar4 + 1;
        iVar5 = iVar5 + -1;
        *pbVar3 = bVar1;
        pbVar3 = pbVar3 + 1;
      } while (iVar5 != -1);
      pbVar3 = &DAT_800c7ec8;
      pbVar4 = local_18;
      iVar5 = 7;
      do {
        bVar1 = *pbVar4;
        pbVar4 = pbVar4 + 1;
        iVar5 = iVar5 + -1;
        *pbVar3 = bVar1;
        pbVar3 = pbVar3 + 1;
      } while (iVar5 != -1);
      uVar2 = 6;
      break;
    default:
      puts(s_CDROM__unknown_intr_80024d54);
                    /* WARNING: Subroutine does not return */
      printf(s___d__80024d68,(uint)local_20);
    }
  }
  return uVar2;
}



/* 800a36a0 */
/* unresolved. switch dispatch / loop / invokes printf, puts */


undefined4 resident_entry_800a36a0(void)

{
  undefined uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined *puVar4;
  undefined *puVar5;
  int unaff_s0;
  int unaff_s1;
  byte param_5;
  
  if (DAT_800b6264 < 3) {
    switch(param_5) {
    case 1:
      if ((unaff_s1 != 0) && (unaff_s0 == 1)) {
        unaff_s1 = 0;
      }
      DAT_800b6539 = 1;
      if (unaff_s1 != 0) {
        DAT_800b6539 = 5;
      }
      puVar4 = &DAT_800c7ec8;
      puVar5 = &stack0x00000018;
      iVar3 = 7;
      do {
        uVar1 = *puVar5;
        puVar5 = puVar5 + 1;
        iVar3 = iVar3 + -1;
        *puVar4 = uVar1;
        puVar4 = puVar4 + 1;
      } while (iVar3 != -1);
      *DAT_800b6520 = 0;
      uVar2 = 4;
      *DAT_800b652c = 0;
      break;
    case 2:
      DAT_800b6538 = 2;
      if (unaff_s1 != 0) {
        DAT_800b6538 = 5;
      }
      puVar4 = &DAT_800c7ec0;
      puVar5 = &stack0x00000018;
      iVar3 = 7;
      do {
        uVar1 = *puVar5;
        puVar5 = puVar5 + 1;
        iVar3 = iVar3 + -1;
        *puVar4 = uVar1;
        puVar4 = puVar4 + 1;
      } while (iVar3 != -1);
      uVar2 = 2;
      break;
    case 3:
      if (unaff_s1 == 0) {
        if (*(int *)(&DAT_800b6320 + (uint)DAT_800b6279 * 4) == 0) {
          DAT_800b6538 = 2;
          puVar4 = &DAT_800c7ec0;
          puVar5 = &stack0x00000018;
          iVar3 = 7;
          do {
            uVar1 = *puVar5;
            puVar5 = puVar5 + 1;
            iVar3 = iVar3 + -1;
            *puVar4 = uVar1;
            puVar4 = puVar4 + 1;
          } while (iVar3 != -1);
          uVar2 = 2;
        }
        else {
          DAT_800b6538 = 3;
          puVar4 = &DAT_800c7ec0;
          puVar5 = &stack0x00000018;
          iVar3 = 7;
          do {
            uVar1 = *puVar5;
            puVar5 = puVar5 + 1;
            iVar3 = iVar3 + -1;
            *puVar4 = uVar1;
            puVar4 = puVar4 + 1;
          } while (iVar3 != -1);
          uVar2 = 1;
        }
      }
      else {
        DAT_800b6538 = 5;
        puVar4 = &DAT_800c7ec0;
        puVar5 = &stack0x00000018;
        iVar3 = 7;
        do {
          uVar1 = *puVar5;
          puVar5 = puVar5 + 1;
          iVar3 = iVar3 + -1;
          *puVar4 = uVar1;
          puVar4 = puVar4 + 1;
        } while (iVar3 != -1);
        uVar2 = 2;
      }
      break;
    case 4:
      puVar4 = &DAT_800c7ed0;
      DAT_800b653a = 4;
      puVar5 = &stack0x00000018;
      DAT_800b6539 = 4;
      iVar3 = 7;
      do {
        uVar1 = *puVar5;
        puVar5 = puVar5 + 1;
        iVar3 = iVar3 + -1;
        *puVar4 = uVar1;
        puVar4 = puVar4 + 1;
      } while (iVar3 != -1);
      puVar4 = &DAT_800c7ec8;
      puVar5 = &stack0x00000018;
      iVar3 = 7;
      do {
        uVar1 = *puVar5;
        puVar5 = puVar5 + 1;
        iVar3 = iVar3 + -1;
        *puVar4 = uVar1;
        puVar4 = puVar4 + 1;
      } while (iVar3 != -1);
      uVar2 = 4;
      break;
    case 5:
      puVar4 = &DAT_800c7ec0;
      DAT_800b6539 = 5;
      puVar5 = &stack0x00000018;
      DAT_800b6538 = 5;
      iVar3 = 7;
      do {
        uVar1 = *puVar5;
        puVar5 = puVar5 + 1;
        iVar3 = iVar3 + -1;
        *puVar4 = uVar1;
        puVar4 = puVar4 + 1;
      } while (iVar3 != -1);
      puVar4 = &DAT_800c7ec8;
      puVar5 = &stack0x00000018;
      iVar3 = 7;
      do {
        uVar1 = *puVar5;
        puVar5 = puVar5 + 1;
        iVar3 = iVar3 + -1;
        *puVar4 = uVar1;
        puVar4 = puVar4 + 1;
      } while (iVar3 != -1);
      uVar2 = 6;
      break;
    default:
      puts(s_CDROM__unknown_intr_80024d54);
                    /* WARNING: Subroutine does not return */
      printf(s___d__80024d68,(uint)param_5);
    }
    return uVar2;
  }
                    /* WARNING: Subroutine does not return */
  printf(s_com__s_code___02x__02x__80024d38,(&PTR_s_CdlSync_800b6280)[DAT_800b6279],DAT_800b6268,
         DAT_800b626c);
}



/* 800a3a04 */
/* listing expression. visible returns 0 / body: return 0; */


undefined4 resident_return_0_800a3a04(void)

{
  return 0;
}



/* 800a3a1c */
/* unresolved. loop / indirect call expression / visible returns 0 / invokes CheckCallback, VSync, printf, puts */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

byte resident_entry_800a3a1c(int param_1,undefined *param_2)

{
  byte bVar1;
  undefined uVar2;
  bool bVar3;
  int iVar4;
  uint uVar5;
  undefined *puVar6;
  
  _DAT_800c7ed8 = VSync(-1);
  _DAT_800c7ed8 = _DAT_800c7ed8 + 0x3c0;
  _DAT_800c7edc = 0;
  _DAT_800c7ee0 = s_CD_sync_80024d88;
  while( true ) {
    iVar4 = VSync(-1);
    if ((_DAT_800c7ed8 < iVar4) ||
       (iVar4 = _DAT_800c7edc + 1, bVar3 = 0x3c0000 < _DAT_800c7edc, _DAT_800c7edc = iVar4, bVar3))
    {
      puts(s_CD_timeout__80024d00);
                    /* WARNING: Subroutine does not return */
      printf(s__s___s__Sync__s__Ready__s_80024d10,_DAT_800c7ee0,
             (&PTR_s_CdlSync_800b6280)[DAT_800b6279],(&PTR_s_NoIntr_800b6300)[DAT_800b6538],
             (&PTR_s_NoIntr_800b6300)[DAT_800b6539]);
    }
    iVar4 = CheckCallback();
    if (iVar4 != 0) {
      bVar1 = *DAT_800b6520;
      while( true ) {
        uVar5 = resident_cd_getintr_800a34b8();
        if (uVar5 == 0) break;
        if (((uVar5 & 4) != 0) && (DAT_800b6260 != (code *)0x0)) {
          (*DAT_800b6260)(DAT_800b6539,&DAT_800c7ec8);
        }
        if (((uVar5 & 2) != 0) && (DAT_800b625c != (code *)0x0)) {
          (*DAT_800b625c)(DAT_800b6538,&DAT_800c7ec0);
        }
      }
      *DAT_800b6520 = bVar1 & 3;
    }
    bVar1 = DAT_800b6538;
    if ((DAT_800b6538 == 2) || (DAT_800b6538 == 5)) break;
    if (param_1 != 0) {
      return 0;
    }
  }
  DAT_800b6538 = 2;
  puVar6 = &DAT_800c7ec0;
  iVar4 = 7;
  if (param_2 == (undefined *)0x0) {
    DAT_800b6538 = 2;
    return bVar1;
  }
  do {
    uVar2 = *puVar6;
    puVar6 = puVar6 + 1;
    iVar4 = iVar4 + -1;
    *param_2 = uVar2;
    param_2 = param_2 + 1;
  } while (iVar4 != -1);
  return bVar1;
}



/* 800a3b40 */
/* unresolved. loop / indirect call expression / visible returns 0xffffffff, 0 / invokes CheckCallback, VSync, printf, puts */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint resident_entry_800a3b40(void)

{
  byte bVar1;
  undefined uVar2;
  bool bVar3;
  int iVar4;
  uint uVar5;
  undefined *puVar6;
  byte *unaff_s2;
  uint unaff_s3;
  int unaff_s4;
  undefined *unaff_s5;
  int unaff_s6;
  undefined *unaff_s7;
  int unaff_s8;
  
  resident_entry_800a43f8();
  iVar4 = -1;
  while( true ) {
    if (iVar4 != 0) {
      return 0xffffffff;
    }
    iVar4 = CheckCallback();
    if (iVar4 != 0) {
      bVar1 = *DAT_800b6520;
      while( true ) {
        uVar5 = resident_cd_getintr_800a34b8();
        if (uVar5 == 0) break;
        if (((uVar5 & 4) != 0) && (DAT_800b6260 != (code *)0x0)) {
          (*DAT_800b6260)(*unaff_s5,&DAT_800c7ec8);
        }
        if (((uVar5 & 2) != 0) && (DAT_800b625c != (code *)0x0)) {
          (*DAT_800b625c)(*unaff_s2,&DAT_800c7ec0);
        }
      }
      *DAT_800b6520 = bVar1 & 3;
    }
    uVar5 = (uint)*unaff_s2;
    if ((uVar5 == unaff_s3) || (uVar5 == 5)) {
      *unaff_s2 = (byte)unaff_s3;
      puVar6 = &DAT_800c7ec0;
      iVar4 = 7;
      if (unaff_s7 == (undefined *)0x0) {
        return uVar5;
      }
      do {
        uVar2 = *puVar6;
        puVar6 = puVar6 + 1;
        iVar4 = iVar4 + -1;
        *unaff_s7 = uVar2;
        unaff_s7 = unaff_s7 + 1;
      } while (iVar4 != -1);
      return uVar5;
    }
    if (unaff_s6 != 0) {
      return 0;
    }
    iVar4 = VSync(-1);
    if ((_DAT_800c7ed8 < iVar4) ||
       (iVar4 = _DAT_800c7edc + 1, bVar3 = 0x3c0000 < _DAT_800c7edc, _DAT_800c7edc = iVar4, bVar3))
    break;
    iVar4 = 0;
  }
  puts(s_CD_timeout__80024d00);
                    /* WARNING: Subroutine does not return */
  printf(s__s___s__Sync__s__Ready__s_80024d10,_DAT_800c7ee0,
         *(undefined4 *)((uint)DAT_800b6279 * 4 + unaff_s8),
         *(undefined4 *)((uint)*unaff_s2 * 4 + unaff_s4));
}



/* 800a3c9c */
/* unresolved. loop / indirect call expression / visible returns 0 / invokes CheckCallback, VSync, printf, puts */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

byte resident_entry_800a3c9c(int param_1,undefined *param_2)

{
  byte bVar1;
  undefined uVar2;
  bool bVar3;
  byte bVar4;
  int iVar5;
  uint uVar6;
  undefined *puVar7;
  
  _DAT_800c7ed8 = VSync(-1);
  _DAT_800c7ed8 = _DAT_800c7ed8 + 0x3c0;
  _DAT_800c7edc = 0;
  _DAT_800c7ee0 = s_CD_ready_80024d90;
  while( true ) {
    iVar5 = VSync(-1);
    if ((_DAT_800c7ed8 < iVar5) ||
       (iVar5 = _DAT_800c7edc + 1, bVar3 = 0x3c0000 < _DAT_800c7edc, _DAT_800c7edc = iVar5, bVar3))
    {
      puts(s_CD_timeout__80024d00);
                    /* WARNING: Subroutine does not return */
      printf(s__s___s__Sync__s__Ready__s_80024d10,_DAT_800c7ee0,
             (&PTR_s_CdlSync_800b6280)[DAT_800b6279],(&PTR_s_NoIntr_800b6300)[DAT_800b6538],
             (&PTR_s_NoIntr_800b6300)[DAT_800b6539]);
    }
    iVar5 = CheckCallback();
    if (iVar5 != 0) {
      bVar1 = *DAT_800b6520;
      while( true ) {
        uVar6 = resident_cd_getintr_800a34b8();
        if (uVar6 == 0) break;
        if (((uVar6 & 4) != 0) && (DAT_800b6260 != (code *)0x0)) {
          (*DAT_800b6260)(DAT_800b6539,&DAT_800c7ec8);
        }
        if (((uVar6 & 2) != 0) && (DAT_800b625c != (code *)0x0)) {
          (*DAT_800b625c)(DAT_800b6538,&DAT_800c7ec0);
        }
      }
      *DAT_800b6520 = bVar1 & 3;
    }
    bVar4 = DAT_800b653a;
    bVar1 = DAT_800b6539;
    if (DAT_800b653a != 0) break;
    if (DAT_800b6539 != 0) {
      DAT_800b6539 = 0;
      puVar7 = &DAT_800c7ec8;
      iVar5 = 7;
      if (param_2 == (undefined *)0x0) {
        DAT_800b6539 = 0;
        return bVar1;
      }
      do {
        uVar2 = *puVar7;
        puVar7 = puVar7 + 1;
        iVar5 = iVar5 + -1;
        *param_2 = uVar2;
        param_2 = param_2 + 1;
      } while (iVar5 != -1);
      return bVar1;
    }
    if (param_1 != 0) {
      return 0;
    }
  }
  DAT_800b653a = 0;
  puVar7 = &DAT_800c7ed0;
  if (param_2 == (undefined *)0x0) {
    DAT_800b653a = 0;
    return bVar4;
  }
  iVar5 = 7;
  do {
    uVar2 = *puVar7;
    puVar7 = puVar7 + 1;
    iVar5 = iVar5 + -1;
    *param_2 = uVar2;
    param_2 = param_2 + 1;
  } while (iVar5 != -1);
  return bVar4;
}



/* 800a3dc0 */
/* unresolved. loop / indirect call expression / visible returns 0xffffffff, 0 / invokes CheckCallback, VSync, printf, puts */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint resident_entry_800a3dc0(void)

{
  byte bVar1;
  undefined uVar2;
  bool bVar3;
  int iVar4;
  uint uVar5;
  undefined *puVar6;
  byte *unaff_s2;
  undefined *unaff_s3;
  byte *unaff_s4;
  int unaff_s5;
  undefined *unaff_s6;
  int unaff_s7;
  int unaff_s8;
  
  resident_entry_800a43f8();
  iVar4 = -1;
  while( true ) {
    if (iVar4 != 0) {
      return 0xffffffff;
    }
    iVar4 = CheckCallback();
    if (iVar4 != 0) {
      bVar1 = *DAT_800b6520;
      while( true ) {
        uVar5 = resident_cd_getintr_800a34b8();
        if (uVar5 == 0) break;
        if (((uVar5 & 4) != 0) && (DAT_800b6260 != (code *)0x0)) {
          (*DAT_800b6260)(*unaff_s6,&DAT_800c7ec8);
        }
        if (((uVar5 & 2) != 0) && (DAT_800b625c != (code *)0x0)) {
          (*DAT_800b625c)(*unaff_s2,&DAT_800c7ec0);
        }
      }
      *DAT_800b6520 = bVar1 & 3;
    }
    uVar5 = (uint)*unaff_s4;
    if (uVar5 != 0) {
      unaff_s2[2] = 0;
      puVar6 = &DAT_800c7ed0;
      if (unaff_s3 == (undefined *)0x0) {
        return uVar5;
      }
      iVar4 = 7;
      do {
        uVar2 = *puVar6;
        puVar6 = puVar6 + 1;
        iVar4 = iVar4 + -1;
        *unaff_s3 = uVar2;
        unaff_s3 = unaff_s3 + 1;
      } while (iVar4 != -1);
      return uVar5;
    }
    uVar5 = (uint)unaff_s4[-1];
    if (uVar5 != 0) {
      unaff_s2[1] = 0;
      puVar6 = &DAT_800c7ec8;
      iVar4 = 7;
      if (unaff_s3 == (undefined *)0x0) {
        return uVar5;
      }
      do {
        uVar2 = *puVar6;
        puVar6 = puVar6 + 1;
        iVar4 = iVar4 + -1;
        *unaff_s3 = uVar2;
        unaff_s3 = unaff_s3 + 1;
      } while (iVar4 != -1);
      return uVar5;
    }
    if (unaff_s7 != 0) break;
    iVar4 = VSync(-1);
    if ((_DAT_800c7ed8 < iVar4) ||
       (iVar4 = _DAT_800c7edc + 1, bVar3 = 0x3c0000 < _DAT_800c7edc, _DAT_800c7edc = iVar4, bVar3))
    {
      puts(s_CD_timeout__80024d00);
                    /* WARNING: Subroutine does not return */
      printf(s__s___s__Sync__s__Ready__s_80024d10,_DAT_800c7ee0,
             *(undefined4 *)((uint)DAT_800b6279 * 4 + unaff_s8),
             *(undefined4 *)((uint)*unaff_s2 * 4 + unaff_s5));
    }
    iVar4 = 0;
  }
  return 0;
}



/* 800a3f64 */
/* unresolved. loop / indirect call expression / invokes CheckCallback, VSync, printf, puts */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_entry_800a3f64(byte param_1,undefined *param_2,undefined *param_3,int param_4)

{
  byte bVar1;
  undefined uVar2;
  bool bVar3;
  undefined4 uVar4;
  undefined *puVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  
  if (1 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
    printf(s__s____80024d9c,(&PTR_s_CdlSync_800b6280)[param_1]);
  }
  if ((*(int *)(&DAT_800b64a0 + (uint)param_1 * 4) == 0) || (param_2 != (undefined *)0x0)) {
    resident_entry_800a3a1c(0,0);
    if (param_1 == 2) {
      iVar7 = 0;
      puVar5 = param_2;
      do {
        (&DAT_800b6274)[iVar7] = *puVar5;
        iVar7 = iVar7 + 1;
        puVar5 = param_2 + iVar7;
      } while (iVar7 < 4);
    }
    if (param_1 == 0xe) {
      DAT_800b6278 = *param_2;
    }
    iVar7 = (uint)param_1 * 4;
    DAT_800b6538 = 0;
    if (*(int *)(&DAT_800b63a0 + iVar7) != 0) {
      DAT_800b6539 = 0;
    }
    *DAT_800b6520 = 0;
    iVar8 = 0;
    puVar5 = param_2;
    if (0 < *(int *)(&DAT_800b64a0 + iVar7)) {
      do {
        *DAT_800b6528 = *puVar5;
        iVar8 = iVar8 + 1;
        puVar5 = param_2 + iVar8;
      } while (iVar8 < *(int *)(&DAT_800b64a0 + iVar7));
    }
    DAT_800b6279 = param_1;
    *DAT_800b6524 = param_1;
    uVar4 = 0;
    if (param_4 == 0) {
      _DAT_800c7ed8 = VSync(-1);
      _DAT_800c7ed8 = _DAT_800c7ed8 + 0x3c0;
      _DAT_800c7edc = 0;
      _DAT_800c7ee0 = s_CD_cw_80024db4;
      while (DAT_800b6538 == 0) {
        iVar7 = VSync(-1);
        if ((_DAT_800c7ed8 < iVar7) ||
           (iVar7 = _DAT_800c7edc + 1, bVar3 = 0x3c0000 < _DAT_800c7edc, _DAT_800c7edc = iVar7,
           bVar3)) {
          puts(s_CD_timeout__80024d00);
                    /* WARNING: Subroutine does not return */
          printf(s__s___s__Sync__s__Ready__s_80024d10,_DAT_800c7ee0,
                 (&PTR_s_CdlSync_800b6280)[DAT_800b6279],(&PTR_s_NoIntr_800b6300)[DAT_800b6538],
                 (&PTR_s_NoIntr_800b6300)[DAT_800b6539]);
        }
        iVar7 = CheckCallback();
        if (iVar7 != 0) {
          bVar1 = *DAT_800b6520;
          while( true ) {
            uVar6 = resident_cd_getintr_800a34b8();
            if (uVar6 == 0) break;
            if (((uVar6 & 4) != 0) && (DAT_800b6260 != (code *)0x0)) {
              (*DAT_800b6260)(DAT_800b6539,&DAT_800c7ec8);
            }
            if (((uVar6 & 2) != 0) && (DAT_800b625c != (code *)0x0)) {
              (*DAT_800b625c)(DAT_800b6538,&DAT_800c7ec0);
            }
          }
          *DAT_800b6520 = bVar1 & 3;
        }
      }
      puVar5 = &DAT_800c7ec0;
      iVar7 = 7;
      if (param_3 != (undefined *)0x0) {
        do {
          uVar2 = *puVar5;
          puVar5 = puVar5 + 1;
          iVar7 = iVar7 + -1;
          *param_3 = uVar2;
          param_3 = param_3 + 1;
        } while (iVar7 != -1);
      }
      uVar4 = 0;
      if (DAT_800b6538 == 5) {
        uVar4 = 0xffffffff;
      }
    }
  }
  else {
    uVar4 = 0xfffffffe;
    if (0 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
      printf(s__s__no_param_80024da4,(&PTR_s_CdlSync_800b6280)[param_1]);
    }
  }
  return uVar4;
}



/* 800a3f6c */
/* unresolved. loop / indirect call expression / invokes CheckCallback, VSync, printf, puts */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_entry_800a3f6c(byte param_1,undefined *param_2,undefined *param_3,int param_4)

{
  byte bVar1;
  undefined uVar2;
  bool bVar3;
  int in_v0;
  undefined4 uVar4;
  undefined *puVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  
  if (1 < in_v0) {
                    /* WARNING: Subroutine does not return */
    printf(s__s____80024d9c,(&PTR_s_CdlSync_800b6280)[param_1]);
  }
  if ((*(int *)(&DAT_800b64a0 + (uint)param_1 * 4) == 0) || (param_2 != (undefined *)0x0)) {
    resident_entry_800a3a1c(0,0);
    if (param_1 == 2) {
      iVar7 = 0;
      puVar5 = param_2;
      do {
        (&DAT_800b6274)[iVar7] = *puVar5;
        iVar7 = iVar7 + 1;
        puVar5 = param_2 + iVar7;
      } while (iVar7 < 4);
    }
    if (param_1 == 0xe) {
      DAT_800b6278 = *param_2;
    }
    iVar7 = (uint)param_1 * 4;
    DAT_800b6538 = 0;
    if (*(int *)(&DAT_800b63a0 + iVar7) != 0) {
      DAT_800b6539 = 0;
    }
    *DAT_800b6520 = 0;
    iVar8 = 0;
    puVar5 = param_2;
    if (0 < *(int *)(&DAT_800b64a0 + iVar7)) {
      do {
        *DAT_800b6528 = *puVar5;
        iVar8 = iVar8 + 1;
        puVar5 = param_2 + iVar8;
      } while (iVar8 < *(int *)(&DAT_800b64a0 + iVar7));
    }
    DAT_800b6279 = param_1;
    *DAT_800b6524 = param_1;
    uVar4 = 0;
    if (param_4 == 0) {
      _DAT_800c7ed8 = VSync(-1);
      _DAT_800c7ed8 = _DAT_800c7ed8 + 0x3c0;
      _DAT_800c7edc = 0;
      _DAT_800c7ee0 = s_CD_cw_80024db4;
      while (DAT_800b6538 == 0) {
        iVar7 = VSync(-1);
        if ((_DAT_800c7ed8 < iVar7) ||
           (iVar7 = _DAT_800c7edc + 1, bVar3 = 0x3c0000 < _DAT_800c7edc, _DAT_800c7edc = iVar7,
           bVar3)) {
          puts(s_CD_timeout__80024d00);
                    /* WARNING: Subroutine does not return */
          printf(s__s___s__Sync__s__Ready__s_80024d10,_DAT_800c7ee0,
                 (&PTR_s_CdlSync_800b6280)[DAT_800b6279],(&PTR_s_NoIntr_800b6300)[DAT_800b6538],
                 (&PTR_s_NoIntr_800b6300)[DAT_800b6539]);
        }
        iVar7 = CheckCallback();
        if (iVar7 != 0) {
          bVar1 = *DAT_800b6520;
          while( true ) {
            uVar6 = resident_cd_getintr_800a34b8();
            if (uVar6 == 0) break;
            if (((uVar6 & 4) != 0) && (DAT_800b6260 != (code *)0x0)) {
              (*DAT_800b6260)(DAT_800b6539,&DAT_800c7ec8);
            }
            if (((uVar6 & 2) != 0) && (DAT_800b625c != (code *)0x0)) {
              (*DAT_800b625c)(DAT_800b6538,&DAT_800c7ec0);
            }
          }
          *DAT_800b6520 = bVar1 & 3;
        }
      }
      puVar5 = &DAT_800c7ec0;
      iVar7 = 7;
      if (param_3 != (undefined *)0x0) {
        do {
          uVar2 = *puVar5;
          puVar5 = puVar5 + 1;
          iVar7 = iVar7 + -1;
          *param_3 = uVar2;
          param_3 = param_3 + 1;
        } while (iVar7 != -1);
      }
      uVar4 = 0;
      if (DAT_800b6538 == 5) {
        uVar4 = 0xffffffff;
      }
    }
  }
  else {
    uVar4 = 0xfffffffe;
    if (0 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
      printf(s__s__no_param_80024da4,(&PTR_s_CdlSync_800b6280)[param_1]);
    }
  }
  return uVar4;
}


