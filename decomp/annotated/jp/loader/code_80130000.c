/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 80130508 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void loader_entry_80130508(void)

{
  int iVar1;
  uint uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar2 = (uint)_DAT_801cebf0;
  if (uVar2 < 0x10) {
    uVar4 = (ushort)(1 << (uVar2 & 0x1f));
    uVar3 = 0;
  }
  else {
    uVar4 = 0;
    uVar3 = (ushort)(1 << (uVar2 - 0x10 & 0x1f));
  }
  iVar1 = uVar2 * 0x36;
  (&DAT_801ce3fd)[iVar1] = 0;
  *(undefined2 *)(iVar1 + -0x7fe31c1c) = 0;
  *(undefined2 *)(iVar1 + -0x7fe31c20) = 0;
  _DAT_801cead8 = _DAT_801cead8 | uVar4;
  _DAT_801ce3d0 = _DAT_801ce3d0 & ~_DAT_801cead8;
  _DAT_801ceada = _DAT_801ceada | uVar3;
  _DAT_801ce3d2 = _DAT_801ce3d2 & ~_DAT_801ceada;
  return;
}



/* 801305d8 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void loader_entry_801305d8(undefined4 param_1,undefined2 param_2)

{
  int iVar1;
  uint uVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  
  uVar5 = (uint)(((int)((int)DAT_801cebdc * (uint)*(byte *)(_DAT_801cebcc + 0x18) * 0x3fff) / 0x3f01
                 ) * (int)DAT_801cebe2 * (int)DAT_801cebe5) / 0x3f01;
  iVar1 = *(int *)(&DAT_801cdb48 + (_DAT_801cebec & 0xff) * 4) +
          ((int)((int)(short)_DAT_801cebec & 0xff00U) >> 8) * 0xb0;
  uVar6 = uVar5;
  if ((int)(short)_DAT_801cebec != 0x21) {
    uVar6 = (uVar5 * *(ushort *)(iVar1 + 0x58)) / 0x7f;
    uVar5 = (uVar5 * *(ushort *)(iVar1 + 0x5a)) / 0x7f;
  }
  uVar2 = (uint)DAT_801cebe6;
  if (uVar2 < 0x40) {
    uVar5 = (uVar5 * uVar2) / 0x3f;
  }
  else {
    uVar6 = (uVar6 * (0x7f - uVar2)) / 0x3f;
  }
  uVar2 = (uint)DAT_801cebe3;
  if (uVar2 < 0x40) {
    uVar5 = (uVar5 * uVar2) / 0x3f;
  }
  else {
    uVar6 = (uVar6 * (0x7f - uVar2)) / 0x3f;
  }
  uVar2 = (uint)DAT_801cebdd;
  if (uVar2 < 0x40) {
    uVar5 = (uVar5 * uVar2) / 0x3f;
  }
  else {
    uVar6 = (uVar6 * (0x7f - uVar2)) / 0x3f;
  }
  uVar2 = uVar5;
  if ((_DAT_801cebc0 == 1) && (uVar2 = uVar6, uVar6 < uVar5)) {
    uVar6 = uVar5;
    uVar2 = uVar5;
  }
  if (_DAT_801cebec != 0x21) {
    uVar6 = (uVar6 * uVar6) / 0x3fff;
    uVar2 = (uVar2 * uVar2) / 0x3fff;
  }
  iVar1 = ((int)_DAT_801cebf0 & 0x1fffU) * 0x10;
  *(undefined2 *)(&DAT_801ce914 + iVar1) = param_2;
  *(short *)(&DAT_801ce910 + iVar1) = (short)uVar6;
  *(short *)(&DAT_801ce912 + iVar1) = (short)uVar2;
  (&DAT_801ce8f0)[_DAT_801cebf0] = (&DAT_801ce8f0)[_DAT_801cebf0] | 7;
  *(undefined2 *)(_DAT_801cebf0 * 0x36 + -0x7fe31c1c) = param_2;
  uVar6 = (uint)_DAT_801cebf0;
  if ((int)uVar6 < 0x10) {
    uVar4 = (ushort)(1 << (uVar6 & 0x1f));
    uVar3 = 0;
  }
  else {
    uVar4 = 0;
    uVar3 = (ushort)(1 << (uVar6 - 0x10 & 0x1f));
  }
  if ((DAT_801cebea & 4) == 0) {
    _DAT_801ce3d4 = _DAT_801ce3d4 & ~uVar4;
    _DAT_801ce3d6 = _DAT_801ce3d6 & ~uVar3;
  }
  else {
    _DAT_801ce3d4 = _DAT_801ce3d4 | uVar4;
    _DAT_801ce3d6 = _DAT_801ce3d6 | uVar3;
  }
  _DAT_801ce3d8 = _DAT_801ce3d8 & ~uVar4;
  _DAT_801ce3d2 = _DAT_801ce3d2 | uVar3;
  _DAT_801ce3da = _DAT_801ce3da & ~uVar3;
  _DAT_801ce3d0 = _DAT_801ce3d0 | uVar4;
  _DAT_801cead8 = _DAT_801cead8 & ~_DAT_801ce3d0;
  _DAT_801ceada = _DAT_801ceada & ~_DAT_801ce3d2;
  return;
}



/* 80130aa8 */
/* unresolved. loop / invokes _SsVmVSetUp */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int loader_entry_80130aa8(uint param_1,undefined2 param_2,undefined2 param_3)

{
  int iVar1;
  short sVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar7 = *(int *)(&DAT_801cdb48 + (param_1 & 0xff) * 4) + ((int)(param_1 & 0xff00) >> 8) * 0xb0;
  *(undefined2 *)(iVar7 + 0x58) = param_2;
  *(undefined2 *)(iVar7 + 0x5a) = param_3;
  if (0x7e < *(ushort *)(iVar7 + 0x58)) {
    *(undefined2 *)(iVar7 + 0x58) = 0x7f;
  }
  if (0x7e < *(ushort *)(iVar7 + 0x5a)) {
    *(undefined2 *)(iVar7 + 0x5a) = 0x7f;
  }
  iVar8 = 0;
  if ('\0' < DAT_801cebd4) {
    iVar1 = 0;
    do {
      if ((((DAT_801946b8 & 1 << (iVar1 >> 0x10 & 0x1fU)) == 0) &&
          (iVar1 = (iVar1 >> 0x10) * 0x36, *(short *)(iVar1 + -0x7fe31c10) == (short)param_1)) &&
         ((int)*(short *)(iVar1 + -0x7fe31c08) == (int)*(char *)(iVar7 + 0x26))) {
        _SsVmVSetUp((int)*(short *)(iVar1 + -0x7fe31c08),(int)*(short *)(iVar1 + -0x7fe31c0e));
        iVar6 = (*(short *)(iVar1 + -0x7fe31c0e) * 0x10 + (int)*(short *)(iVar1 + -0x7fe31c0a)) *
                0x20 + _DAT_801cebd0;
        uVar5 = (((int)((uint)*(byte *)(_DAT_801cebcc + 0x18) *
                       (((int)*(short *)(iVar1 + -0x7fe31c18) *
                        (int)*(short *)(*(short *)(iVar1 + -0x7fe31c14) * 2 + iVar7 + 0x60)) / 0x7f)
                       * 0x3fff) / 0x3f01) *
                 (uint)*(byte *)(*(short *)(iVar1 + -0x7fe31c0c) * 0x10 + _DAT_801cebc4 + 1) *
                (uint)*(byte *)(iVar6 + 2)) / 0x3f01;
        uVar4 = (uVar5 * *(ushort *)(iVar7 + 0x58)) / 0x7f;
        uVar3 = (uint)*(byte *)(iVar6 + 3);
        uVar5 = (uVar5 * *(ushort *)(iVar7 + 0x5a)) / 0x7f;
        if (uVar3 < 0x40) {
          uVar5 = (uVar5 * uVar3) / 0x3f;
        }
        else {
          uVar4 = (uVar4 * (0x7f - uVar3)) / 0x3f;
        }
        sVar2 = (short)iVar8;
        uVar3 = (uint)*(byte *)(*(short *)(sVar2 * 0x36 + -0x7fe31c0c) * 0x10 + _DAT_801cebc4 + 4);
        if (uVar3 < 0x40) {
          uVar5 = (uint)((ulonglong)((longlong)(int)((uVar5 & 0xffff) * uVar3) * 0x82082083) >> 0x25
                        );
        }
        else {
          uVar4 = (int)((uVar4 & 0xffff) * (0x7f - uVar3)) / 0x3f;
        }
        uVar3 = (uint)*(byte *)(sVar2 * 0x36 + -0x7fe31c16);
        if (uVar3 < 0x40) {
          uVar5 = (uint)((ulonglong)((longlong)(int)((uVar5 & 0xffff) * uVar3) * 0x82082083) >> 0x25
                        );
        }
        else {
          uVar4 = (int)((uVar4 & 0xffff) * (0x7f - uVar3)) / 0x3f;
        }
        uVar3 = uVar4 & 0xffff;
        if (_DAT_801cebc0 == 1) {
          if (uVar3 < (uVar5 & 0xffff)) {
            uVar4 = uVar5;
          }
          uVar3 = uVar4 & 0xffff;
          uVar5 = uVar4;
        }
        iVar1 = (int)sVar2;
        *(short *)(&DAT_801ce910 + iVar1 * 0x10) = (short)((int)(uVar3 * uVar3) / 0x3fff);
        *(short *)(&DAT_801ce912 + iVar1 * 0x10) =
             (short)((int)((uVar5 & 0xffff) * (uVar5 & 0xffff)) / 0x3fff);
        (&DAT_801ce8f0)[iVar1] = (&DAT_801ce8f0)[iVar1] | 3;
      }
      iVar8 = iVar8 + 1;
      iVar1 = iVar8 * 0x10000;
    } while (iVar8 * 0x10000 >> 0x10 < (int)DAT_801cebd4);
  }
  return (int)(short)param_1;
}



/* 8013102c */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int loader_entry_8013102c(uint param_1,undefined2 *param_2,undefined2 *param_3)

{
  int iVar1;
  
  _DAT_801cebec = (short)param_1;
  iVar1 = *(int *)(&DAT_801cdb48 + (param_1 & 0xff) * 4) + ((int)(param_1 & 0xff00) >> 8) * 0xb0;
  *param_2 = *(undefined2 *)(iVar1 + 0x58);
  *param_3 = *(undefined2 *)(iVar1 + 0x5a);
  return (int)_DAT_801cebec;
}



/* 80131090 */
/* existing catalogue symbol. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int _SsVmGetSeqLVol(uint param_1)

{
  _DAT_801cebec = (short)param_1;
  return (int)*(short *)(*(int *)(&DAT_801cdb48 + (param_1 & 0xff) * 4) +
                         ((int)(param_1 & 0xff00) >> 8) * 0xb0 + 0x58);
}



/* 801310d8 */
/* existing catalogue symbol. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int _SsVmGetSeqRVol(uint param_1)

{
  _DAT_801cebec = (short)param_1;
  return (int)*(short *)(*(int *)(&DAT_801cdb48 + (param_1 & 0xff) * 4) +
                         ((int)(param_1 & 0xff00) >> 8) * 0xb0 + 0x5a);
}



/* 80131120 */
/* unresolved. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void loader_entry_80131120(short param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = 0;
  if ('\0' < DAT_801cebd4) {
    uVar1 = 0;
    do {
      if (((DAT_801946b8 & 1 << (uVar1 & 0x1f)) == 0) &&
         (*(short *)(uVar1 * 0x36 + -0x7fe31c10) == param_1)) {
        _DAT_801cebf0 = (ushort)uVar2 & 0xff;
        loader_entry_80130508(0);
      }
      uVar2 = uVar2 + 1;
      uVar1 = uVar2 & 0xff;
    } while ((int)(uVar2 & 0xff) < (int)DAT_801cebd4);
  }
  return;
}



/* 80131128 */
/* unresolved. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void loader_entry_80131128(short param_1)

{
  int in_v0;
  uint uVar1;
  uint uVar2;
  
  uVar2 = 0;
  if (0 < in_v0) {
    uVar1 = 0;
    do {
      if (((DAT_801946b8 & 1 << (uVar1 & 0x1f)) == 0) &&
         (*(short *)(uVar1 * 0x36 + -0x7fe31c10) == param_1)) {
        _DAT_801cebf0 = (ushort)uVar2 & 0xff;
        loader_entry_80130508(0);
      }
      uVar2 = uVar2 + 1;
      uVar1 = uVar2 & 0xff;
    } while ((int)(uVar2 & 0xff) < (int)DAT_801cebd4);
  }
  return;
}



/* 801311d8 */
/* existing catalogue symbol. invokes VM_VSU_OBJ_B8 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 _SsVmVSetUp(ushort param_1,short param_2)

{
  undefined4 uVar1;
  int iVar2;
  
  if (param_1 < 0x10) {
    uVar1 = 0xffffffff;
    if (*(char *)((short)param_1 + -0x7fe31408) == '\x01') {
      iVar2 = (short)param_1 * 4;
      if ((int)_DAT_801cebc2 <= (int)param_2) goto VM_VSU_OBJ_50;
      _DAT_801cebcc = *(undefined4 *)(&DAT_801ceb38 + iVar2);
      _DAT_801cebc4 = *(int *)(iVar2 + -0x7fe31508);
      _DAT_801cebd0 = *(undefined4 *)(iVar2 + -0x7fe31480);
      DAT_801cebd9 = (undefined)param_1;
      DAT_801cebde = (undefined)param_2;
      DAT_801cebdf = *(undefined *)(param_2 * 0x10 + _DAT_801cebc4 + 8);
      uVar1 = 0;
    }
    return uVar1;
  }
VM_VSU_OBJ_50:
  uVar1 = VM_VSU_OBJ_B8();
  return uVar1;
}



/* 80131290 */
/* existing catalogue symbol. body: return; */


void VM_VSU_OBJ_B8(void)

{
  return;
}



/* 80131298 */
/* unresolved. invokes SpuFree */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void loader_entry_80131298(ushort param_1)

{
  int iVar1;
  
  if (param_1 < 0x10) {
    iVar1 = (int)(short)param_1;
    if (*(char *)(iVar1 + -0x7fe31408) == '\x01') {
      SpuFree(*(ulong *)(iVar1 * 4 + -0x7fe313a8));
      *(undefined *)(iVar1 + -0x7fe31408) = 0;
      _DAT_801cec50 = _DAT_801cec50 + -1;
    }
  }
  return;
}



/* 80131318 */
/* existing catalogue symbol. body: short sVar1; sVar1 = FUN_80131428(param_1,(int)param_2,VS_VH2_OBJ_34,0); return sVar1; */


short SsVabOpenHead(uchar *param_1,short param_2)

{
  short sVar1;
  
  sVar1 = loader_entry_80131428(param_1,(int)param_2,VS_VH2_OBJ_34,0);
  return sVar1;
}



/* 8013134c */
/* existing catalogue symbol. invokes SpuMalloc */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long VS_VH2_OBJ_34(long param_1,undefined4 param_2,short param_3)

{
  long lVar1;
  
  lVar1 = SpuMalloc(param_1);
  if (lVar1 == -1) {
    *(undefined *)(param_3 + -0x7fe31408) = 0;
    loader_entry_80133858(0);
    lVar1 = -1;
    _DAT_801cec50 = _DAT_801cec50 + -1;
  }
  return lVar1;
}



/* 801313b8 */
/* unresolved. body: short sVar1; sVar1 = FUN_80131428(param_1,(int)param_2,FUN_80131420,param_3); return (int)sVar1; */


int loader_entry_801313b8(undefined4 param_1,short param_2,undefined4 param_3)

{
  short sVar1;
  
  sVar1 = loader_entry_80131428(param_1,(int)param_2,loader_return_param_2_80131420,param_3);
  return (int)sVar1;
}



/* 801313ec */
/* unresolved. body: short sVar1; sVar1 = FUN_80131428(param_1,(int)param_2,FUN_80131420,param_3); return (int)sVar1; */


int loader_entry_801313ec(undefined4 param_1,short param_2,undefined4 param_3)

{
  short sVar1;
  
  sVar1 = loader_entry_80131428(param_1,(int)param_2,loader_return_param_2_80131420,param_3);
  return (int)sVar1;
}



/* 80131420 */
/* listing expression. visible returns param_2 / body: return param_2; */


undefined4 loader_return_param_2_80131420(undefined4 param_1,undefined4 param_2)

{
  return param_2;
}



/* 80131428 */
/* unresolved. loop / indirect call expression / visible returns -1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int loader_entry_80131428(uint *param_1,int param_2,code *param_3,undefined4 param_4)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int *piVar6;
  uint *puVar7;
  uint *puVar8;
  uint uVar9;
  int iVar10;
  int local_420 [256];
  
  iVar10 = 0x10;
  iVar2 = loader_entry_80133880();
  if (iVar2 == 1) {
    return -1;
  }
  loader_entry_80133858(1);
  iVar2 = (int)(short)param_2;
  if (iVar2 < 0x10) {
    iVar5 = 0;
    if (iVar2 == -1) {
      do {
        if (*(char *)(iVar5 + -0x7fe31408) == '\0') {
          *(undefined *)(iVar5 + -0x7fe31408) = 1;
          param_2 = iVar5;
          goto LAB_80131510;
        }
        iVar5 = iVar5 + 1;
      } while (iVar5 < 0x10);
      iVar5 = 0x10;
    }
    else {
      iVar5 = 0x100000;
      if (*(char *)(iVar2 + -0x7fe31408) == '\0') {
        *(undefined *)(iVar2 + -0x7fe31408) = 1;
LAB_80131510:
        _DAT_801cec50 = _DAT_801cec50 + 1;
        iVar5 = param_2 << 0x10;
        iVar10 = param_2;
      }
      iVar5 = iVar5 >> 0x10;
    }
    if (iVar5 < 0x10) {
      *(uint **)(&DAT_801ceb38 + iVar5 * 4) = param_1;
      puVar7 = param_1 + 8;
      if (*param_1 >> 8 == 0x564142) {
        _DAT_801cebc2 = 0x40;
        if (((*param_1 & 0xff) == 0x70) && (_DAT_801cebc2 = 0x40, 4 < (int)param_1[1])) {
          _DAT_801cebc2 = 0x80;
        }
        uVar4 = (uint)_DAT_801cebc2;
        if (uVar4 < *(ushort *)((int)param_1 + 0x12)) {
          *(undefined *)(((iVar10 << 0x10) >> 0x10) + -0x7fe31408) = 0;
        }
        else {
          *(uint **)(((iVar10 << 0x10) >> 0xe) + -0x7fe31508) = puVar7;
          iVar2 = 0;
          uVar9 = 0;
          puVar8 = puVar7;
          if (uVar4 != 0) {
            do {
              puVar8[2] = uVar9;
              if (*(char *)puVar8 != '\0') {
                uVar9 = uVar9 + 1;
              }
              iVar2 = iVar2 + 1;
              puVar8 = puVar8 + 4;
            } while (iVar2 < (int)uVar4);
          }
          iVar5 = 0;
          iVar2 = 0;
          piVar6 = local_420;
          *(uint **)(((iVar10 << 0x10) >> 0xe) + -0x7fe31480) = puVar7 + uVar4 * 4;
          bVar1 = *(byte *)((int)param_1 + 0x16);
          puVar8 = puVar7 + uVar4 * 4 + (uint)*(ushort *)((int)param_1 + 0x12) * 0x80;
          do {
            if (iVar2 <= (int)(uint)bVar1) {
              iVar3 = (uint)*(ushort *)puVar8 << 2;
              if (4 < (int)param_1[1]) {
                iVar3 = (uint)*(ushort *)puVar8 << 3;
              }
              *piVar6 = iVar3;
              iVar5 = iVar5 + *piVar6;
            }
            puVar8 = (uint *)((int)puVar8 + 2);
            iVar2 = iVar2 + 1;
            piVar6 = piVar6 + 1;
          } while (iVar2 < 0x100);
          iVar3 = (int)(short)iVar10;
          iVar2 = (*param_3)(iVar5,param_4,iVar3);
          if (iVar2 == -1) {
            return -1;
          }
          if ((uint)(iVar2 + iVar5) < 0x80001) {
            *(int *)(iVar3 * 4 + -0x7fe313a8) = iVar2;
            iVar5 = 0;
            uVar4 = 0;
            piVar6 = local_420;
            do {
              iVar5 = iVar5 + *piVar6;
              if ((uVar4 & 1) == 0) {
                *(short *)(puVar7 + ((int)uVar4 / 2) * 4 + 3) = (short)((uint)(iVar2 + iVar5) >> 3);
              }
              else {
                *(short *)((int)puVar7 + ((int)uVar4 / 2) * 0x10 + 0xe) =
                     (short)((uint)(iVar2 + iVar5) >> 3);
              }
              uVar4 = uVar4 + 1;
              piVar6 = piVar6 + 1;
            } while ((int)uVar4 <= (int)(uint)bVar1);
            iVar10 = (int)(short)iVar10;
            *(int *)(iVar10 * 4 + -0x7fe313f0) = iVar5;
            *(undefined *)(iVar10 + -0x7fe31408) = 2;
            return iVar10;
          }
          *(undefined *)(iVar3 + -0x7fe31408) = 0;
        }
      }
      else {
        *(undefined *)(iVar5 + -0x7fe31408) = 0;
      }
      loader_entry_80133858(0);
      _DAT_801cec50 = _DAT_801cec50 + -1;
      return -1;
    }
  }
  loader_entry_80133858(0);
  return -1;
}



/* 80131808 */
/* existing catalogue symbol. visible returns -1 / invokes SpuRead, SpuSetTransferMode, SpuSetTransferStartAddr, VS_VTB_OBJ_A4 */


short SsVabTransBody(uchar *param_1,short param_2)

{
  short sVar1;
  ulong uVar2;
  int iVar3;
  
  if ((ushort)param_2 < 0x11) {
    iVar3 = (int)param_2;
    if (*(char *)(iVar3 + -0x7fe31408) == '\x02') {
      uVar2 = *(ulong *)(iVar3 * 4 + -0x7fe313a8);
      SpuSetTransferMode(0);
      uVar2 = SpuSetTransferStartAddr(uVar2);
      if (uVar2 != 0) {
        SpuRead(param_1,*(ulong *)(iVar3 * 4 + -0x7fe313f0));
        *(undefined *)(iVar3 + -0x7fe31408) = 1;
        sVar1 = VS_VTB_OBJ_A4();
        return sVar1;
      }
    }
  }
  loader_entry_80133858(0);
  return -1;
}



/* 801318ac */
/* existing catalogue symbol. body: return; */


void VS_VTB_OBJ_A4(void)

{
  return;
}



/* 801318c8 */
/* existing catalogue symbol. invokes SpuIsTransferCompleted / body: long lVar1; lVar1 = SpuIsTransferCompleted((int)param_1); return (short)lVar1; */


short SsVabTransCompleted(short param_1)

{
  long lVar1;
  
  lVar1 = SpuIsTransferCompleted((int)param_1);
  return (short)lVar1;
}



/* 801318f8 */
/* unresolved. invokes _SpuInit / body: _SpuInit(); return; */


/* Possible UT_ROFF.OBJ/SsUtReverbOff
   Possible S_I.OBJ/SpuInit */

void loader_entry_801318f8(void)

{
  _SpuInit();
  return;
}



/* 80131918 */
/* existing catalogue symbol. loop / invokes ResetCallback, SpuStart, _spu_FsetRXX, _spu_init */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void _SpuInit(void)

{
  undefined2 *puVar1;
  int iVar2;
  int in_a0;
  
  ResetCallback();
  _spu_init();
  if (in_a0 == 0) {
    iVar2 = 0x17;
    puVar1 = &DAT_801948c2;
    do {
      *puVar1 = 0xc000;
      iVar2 = iVar2 + -1;
      puVar1 = puVar1 + -1;
    } while (-1 < iVar2);
  }
  SpuStart();
  DAT_8019486c = 0;
  DAT_80194870 = 0;
  DAT_8019487c = 0;
  DAT_80194880 = 0;
  DAT_80194882 = 0;
  DAT_80194884 = 0;
  DAT_80194888 = 0;
  DAT_80194874 = DAT_80194e68;
  _spu_FsetRXX(0xd1,DAT_80194e68,0);
  DAT_80194938 = 0;
  DAT_8019493c = 0;
  DAT_80194940 = 0;
  DAT_80194868 = 0;
  DAT_801948f4 = 0;
  DAT_80194864 = 0;
  DAT_80194890 = 0;
  DAT_8019488c = 0;
  DAT_801948c4 = 0;
  return;
}



/* 80131a00 */
/* existing catalogue symbol. invokes EnableEvent, OpenEvent */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void SpuStart(void)

{
  if (DAT_801948c8 == 0) {
    DAT_801948c8 = 1;
    loader_entry_80125698();
    loader_entry_801325d8(_spu_FiDMA);
    DAT_80194860 = OpenEvent(0xf0000009,0x20,0x2000,(func *)0x0);
    EnableEvent(DAT_80194860);
    loader_entry_8012d058();
  }
  return;
}



/* 80131a08 */
/* unresolved. invokes EnableEvent, OpenEvent */


void loader_entry_80131a08(void)

{
  int in_v0;
  
  if (in_v0 == 0) {
    DAT_801948c8 = 1;
    loader_entry_80125698();
    loader_entry_801325d8(_spu_FiDMA);
    DAT_80194860 = OpenEvent(0xf0000009,0x20,0x2000,(func *)0x0);
    EnableEvent(DAT_80194860);
    loader_entry_8012d058();
  }
  return;
}



/* 80131a78 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&LAB_000000b0)(); return lVar1; */


long OpenEvent(ulong param_1,long param_2,long param_3,func *func)

{
  long lVar1;
  
  lVar1 = (*(code *)&LAB_000000b0)();
  return lVar1;
}



/* 80131a88 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&LAB_000000b0)(); return lVar1; */


long EnableEvent(long param_1)

{
  long lVar1;
  
  lVar1 = (*(code *)&LAB_000000b0)();
  return lVar1;
}



/* 80131a98 */
/* existing catalogue symbol. loop / visible returns 0 / invokes SPU_OBJ_280, _spu_Fw1ts, printf */


undefined4 _spu_init(int param_1)

{
  undefined2 *puVar1;
  uint uVar2;
  int iVar3;
  undefined2 *puVar4;
  
  *DAT_801948e8 = *DAT_801948e8 | 0xb0000;
  puVar4 = DAT_801948d8;
  DAT_801948f4 = 0;
  DAT_801948f8 = 0;
  DAT_801948f0 = 0;
  DAT_801948d8[0xc0] = 0;
  puVar4[0xc1] = 0;
  puVar4[0xd5] = 0;
  _spu_Fw1ts();
  puVar4 = DAT_801948d8;
  DAT_801948d8[0xc0] = 0;
  puVar4[0xc1] = 0;
  puVar1 = DAT_801948d8;
  if ((puVar4[0xd7] & 0x7ff) != 0) {
    uVar2 = 1;
    do {
      if (0xf00 < uVar2) {
                    /* WARNING: Subroutine does not return */
        printf(s_SPU_T_O___s__801232f8,s_wait__reset__80123308);
      }
      uVar2 = uVar2 + 1;
    } while ((DAT_801948d8[0xd7] & 0x7ff) != 0);
  }
  iVar3 = 0;
  puVar4 = (undefined2 *)&DAT_801ceda8;
  DAT_801948fc = 2;
  DAT_80194900 = 3;
  DAT_80194904 = 8;
  DAT_80194908 = 7;
  DAT_801948d8[0xd6] = 4;
  puVar1[0xc2] = 0;
  puVar1[0xc3] = 0;
  puVar1[0xc6] = 0xffff;
  puVar1[199] = 0xffff;
  puVar1[0xcc] = 0;
  puVar1[0xcd] = 0;
  do {
    *puVar4 = 0;
    puVar1 = DAT_801948d8;
    iVar3 = iVar3 + 1;
    puVar4 = puVar4 + 1;
  } while (iVar3 < 10);
  if (param_1 == 0) {
    DAT_801948f0 = 0x200;
    DAT_801948d8[200] = 0;
    puVar1[0xc9] = 0;
    puVar1[0xca] = 0;
    puVar1[0xcb] = 0;
    puVar1[0xd8] = 0;
    puVar1[0xd9] = 0;
    puVar1[0xda] = 0;
    puVar1[0xdb] = 0;
    SPU_OBJ_280(&DAT_80194918,0x10);
    iVar3 = 0;
    puVar4 = DAT_801948d8;
    do {
      *puVar4 = 0;
      puVar4[1] = 0;
      puVar4[2] = 0x3fff;
      puVar4[3] = 0x200;
      puVar4[4] = 0;
      puVar4[5] = 0;
      puVar1 = DAT_801948d8;
      iVar3 = iVar3 + 1;
      puVar4 = puVar4 + 8;
    } while (iVar3 < 0x18);
    DAT_801948d8[0xc4] = 0xffff;
    puVar1[0xc5] = 0xff;
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
    puVar4 = DAT_801948d8;
    DAT_801948d8[0xc6] = 0xffff;
    puVar4[199] = 0xff;
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
  }
  DAT_8019490c = 1;
  DAT_801948d8[0xd5] = 0xc000;
  DAT_80194910 = 0;
  DAT_80194914 = 0;
  return 0;
}



/* 80131b40 */
/* unresolved. loop / visible returns 0 / invokes SPU_OBJ_280, _spu_Fw1ts */


undefined4 loader_entry_80131b40(void)

{
  undefined2 *puVar1;
  int iVar2;
  undefined2 *puVar3;
  int unaff_s0;
  
  puVar1 = DAT_801948d8;
  iVar2 = 0;
  puVar3 = (undefined2 *)&DAT_801ceda8;
  DAT_801948fc = 2;
  DAT_80194900 = 3;
  DAT_80194904 = 8;
  DAT_80194908 = 7;
  DAT_801948d8[0xd6] = 4;
  puVar1[0xc2] = 0;
  puVar1[0xc3] = 0;
  puVar1[0xc6] = 0xffff;
  puVar1[199] = 0xffff;
  puVar1[0xcc] = 0;
  puVar1[0xcd] = 0;
  do {
    *puVar3 = 0;
    puVar1 = DAT_801948d8;
    iVar2 = iVar2 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar2 < 10);
  if (unaff_s0 == 0) {
    DAT_801948f0 = 0x200;
    DAT_801948d8[200] = 0;
    puVar1[0xc9] = 0;
    puVar1[0xca] = 0;
    puVar1[0xcb] = 0;
    puVar1[0xd8] = 0;
    puVar1[0xd9] = 0;
    puVar1[0xda] = 0;
    puVar1[0xdb] = 0;
    SPU_OBJ_280(&DAT_80194918,0x10);
    iVar2 = 0;
    puVar1 = DAT_801948d8;
    do {
      *puVar1 = 0;
      puVar1[1] = 0;
      puVar1[2] = 0x3fff;
      puVar1[3] = 0x200;
      puVar1[4] = 0;
      puVar1[5] = 0;
      puVar3 = DAT_801948d8;
      iVar2 = iVar2 + 1;
      puVar1 = puVar1 + 8;
    } while (iVar2 < 0x18);
    DAT_801948d8[0xc4] = 0xffff;
    puVar3[0xc5] = 0xff;
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
    puVar1 = DAT_801948d8;
    DAT_801948d8[0xc6] = 0xffff;
    puVar1[199] = 0xff;
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
  }
  DAT_8019490c = 1;
  DAT_801948d8[0xd5] = 0xc000;
  DAT_80194910 = 0;
  DAT_80194914 = 0;
  return 0;
}



/* 80131b6c */
/* existing catalogue symbol. loop / visible returns 0 / invokes SPU_OBJ_280, _spu_Fw1ts */


undefined4 SPU_OBJ_D4(int param_1)

{
  undefined2 *puVar1;
  int iVar2;
  undefined2 *puVar3;
  int unaff_s0;
  
  puVar1 = DAT_801948d8;
  puVar3 = (undefined2 *)&DAT_801ceda8;
  DAT_801948fc = 2;
  DAT_80194900 = 3;
  DAT_80194904 = 8;
  DAT_80194908 = 7;
  DAT_801948d8[0xd6] = 4;
  puVar1[0xc2] = 0;
  puVar1[0xc3] = 0;
  puVar1[0xc6] = 0xffff;
  puVar1[199] = 0xffff;
  puVar1[0xcc] = 0;
  puVar1[0xcd] = 0;
  do {
    *puVar3 = 0;
    puVar1 = DAT_801948d8;
    param_1 = param_1 + 1;
    puVar3 = puVar3 + 1;
  } while (param_1 < 10);
  if (unaff_s0 == 0) {
    DAT_801948f0 = 0x200;
    DAT_801948d8[200] = 0;
    puVar1[0xc9] = 0;
    puVar1[0xca] = 0;
    puVar1[0xcb] = 0;
    puVar1[0xd8] = 0;
    puVar1[0xd9] = 0;
    puVar1[0xda] = 0;
    puVar1[0xdb] = 0;
    SPU_OBJ_280(&DAT_80194918,0x10);
    iVar2 = 0;
    puVar1 = DAT_801948d8;
    do {
      *puVar1 = 0;
      puVar1[1] = 0;
      puVar1[2] = 0x3fff;
      puVar1[3] = 0x200;
      puVar1[4] = 0;
      puVar1[5] = 0;
      puVar3 = DAT_801948d8;
      iVar2 = iVar2 + 1;
      puVar1 = puVar1 + 8;
    } while (iVar2 < 0x18);
    DAT_801948d8[0xc4] = 0xffff;
    puVar3[0xc5] = 0xff;
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
    puVar1 = DAT_801948d8;
    DAT_801948d8[0xc6] = 0xffff;
    puVar1[199] = 0xff;
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
  }
  DAT_8019490c = 1;
  DAT_801948d8[0xd5] = 0xc000;
  DAT_80194910 = 0;
  DAT_80194914 = 0;
  return 0;
}



/* 80131d18 */
/* existing catalogue symbol. loop / invokes _spu_Fw1ts, printf */


void SPU_OBJ_280(undefined2 *param_1,uint param_2)

{
  ushort *puVar1;
  undefined2 uVar2;
  bool bVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  ushort uVar8;
  
  puVar1 = (ushort *)(DAT_801948d8 + 0x1ae);
  *(undefined2 *)(DAT_801948d8 + 0x1a6) = DAT_801948f0;
  uVar8 = *puVar1 & 0x7ff;
  _spu_Fw1ts();
  bVar3 = param_2 < 0x41;
  if (param_2 != 0) {
    do {
      iVar4 = DAT_801948d8;
      uVar7 = 0x40;
      if (bVar3) {
        uVar7 = param_2;
      }
      iVar5 = 0;
      if (0 < (int)uVar7) {
        do {
          uVar2 = *param_1;
          param_1 = param_1 + 1;
          iVar5 = iVar5 + 2;
          *(undefined2 *)(iVar4 + 0x1a8) = uVar2;
        } while (iVar5 < (int)uVar7);
      }
      *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) & 0xffcf | 0x10;
      _spu_Fw1ts();
      if ((*(ushort *)(DAT_801948d8 + 0x1ae) & 0x400) != 0) {
        uVar6 = 1;
        do {
          if (0xf00 < uVar6) {
                    /* WARNING: Subroutine does not return */
            printf(s_SPU_T_O___s__801232f8,s_wait__wrdy_H__>_L__80123318);
          }
          uVar6 = uVar6 + 1;
        } while ((*(ushort *)(DAT_801948d8 + 0x1ae) & 0x400) != 0);
      }
      param_2 = param_2 - uVar7;
      _spu_Fw1ts();
      _spu_Fw1ts();
      bVar3 = param_2 < 0x41;
    } while (param_2 != 0);
  }
  iVar4 = DAT_801948d8;
  *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) & 0xffcf;
  if ((*(ushort *)(iVar4 + 0x1ae) & 0x7ff) != uVar8) {
    uVar7 = 1;
    do {
      if (0xf00 < uVar7) {
                    /* WARNING: Subroutine does not return */
        printf(s_SPU_T_O___s__801232f8,s_wait__dmaf_clear_W__8012332c);
      }
      uVar7 = uVar7 + 1;
    } while ((*(ushort *)(DAT_801948d8 + 0x1ae) & 0x7ff) != uVar8);
  }
  return;
}



/* 80131d28 */
/* unresolved. loop / invokes _spu_Fw1ts, printf */


void loader_entry_80131d28(undefined2 *param_1,uint param_2)

{
  undefined2 uVar1;
  bool bVar2;
  int iVar3;
  int in_v0;
  undefined2 in_v1;
  int iVar4;
  uint uVar5;
  uint uVar6;
  ushort uVar7;
  
  *(undefined2 *)(in_v0 + 0x1a6) = in_v1;
  uVar7 = *(ushort *)(in_v0 + 0x1ae) & 0x7ff;
  _spu_Fw1ts();
  bVar2 = param_2 < 0x41;
  if (param_2 != 0) {
    do {
      iVar3 = DAT_801948d8;
      uVar6 = 0x40;
      if (bVar2) {
        uVar6 = param_2;
      }
      iVar4 = 0;
      if (0 < (int)uVar6) {
        do {
          uVar1 = *param_1;
          param_1 = param_1 + 1;
          iVar4 = iVar4 + 2;
          *(undefined2 *)(iVar3 + 0x1a8) = uVar1;
        } while (iVar4 < (int)uVar6);
      }
      *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) & 0xffcf | 0x10;
      _spu_Fw1ts();
      if ((*(ushort *)(DAT_801948d8 + 0x1ae) & 0x400) != 0) {
        uVar5 = 1;
        do {
          if (0xf00 < uVar5) {
                    /* WARNING: Subroutine does not return */
            printf(s_SPU_T_O___s__801232f8,s_wait__wrdy_H__>_L__80123318);
          }
          uVar5 = uVar5 + 1;
        } while ((*(ushort *)(DAT_801948d8 + 0x1ae) & 0x400) != 0);
      }
      param_2 = param_2 - uVar6;
      _spu_Fw1ts();
      _spu_Fw1ts();
      bVar2 = param_2 < 0x41;
    } while (param_2 != 0);
  }
  iVar3 = DAT_801948d8;
  *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) & 0xffcf;
  if ((*(ushort *)(iVar3 + 0x1ae) & 0x7ff) != uVar7) {
    uVar6 = 1;
    do {
      if (0xf00 < uVar6) {
                    /* WARNING: Subroutine does not return */
        printf(s_SPU_T_O___s__801232f8,s_wait__dmaf_clear_W__8012332c);
      }
      uVar6 = uVar6 + 1;
    } while ((*(ushort *)(DAT_801948d8 + 0x1ae) & 0x7ff) != uVar7);
  }
  return;
}



/* 80131e00 */
/* existing catalogue symbol. loop / invokes _spu_Fw1ts, printf */


void SPU_OBJ_390(void)

{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint unaff_s0;
  uint unaff_s1;
  undefined2 *unaff_s2;
  ushort unaff_s3;
  
  do {
    do {
      unaff_s1 = unaff_s1 - unaff_s0;
      _spu_Fw1ts();
      _spu_Fw1ts();
      iVar2 = DAT_801948d8;
      if (unaff_s1 == 0) {
        *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) & 0xffcf;
        if ((*(ushort *)(iVar2 + 0x1ae) & 0x7ff) != unaff_s3) {
          uVar4 = 1;
          do {
            if (0xf00 < uVar4) {
                    /* WARNING: Subroutine does not return */
              printf(s_SPU_T_O___s__801232f8,s_wait__dmaf_clear_W__8012332c);
            }
            uVar4 = uVar4 + 1;
          } while ((*(ushort *)(DAT_801948d8 + 0x1ae) & 0x7ff) != unaff_s3);
        }
        return;
      }
      unaff_s0 = 0x40;
      if (unaff_s1 < 0x41) {
        unaff_s0 = unaff_s1;
      }
      iVar3 = 0;
      if (0 < (int)unaff_s0) {
        do {
          uVar1 = *unaff_s2;
          unaff_s2 = unaff_s2 + 1;
          iVar3 = iVar3 + 2;
          *(undefined2 *)(iVar2 + 0x1a8) = uVar1;
        } while (iVar3 < (int)unaff_s0);
      }
      *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) & 0xffcf | 0x10;
      _spu_Fw1ts();
    } while ((*(ushort *)(DAT_801948d8 + 0x1ae) & 0x400) == 0);
    uVar4 = 1;
    do {
      if (0xf00 < uVar4) {
                    /* WARNING: Subroutine does not return */
        printf(s_SPU_T_O___s__801232f8,s_wait__wrdy_H__>_L__80123318);
      }
      uVar4 = uVar4 + 1;
    } while ((*(ushort *)(DAT_801948d8 + 0x1ae) & 0x400) != 0);
  } while( true );
}



/* 80131e28 */
/* existing catalogue symbol. loop / invokes _spu_Fw1ts, printf */


void SPU_OBJ_390(void)

{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint unaff_s0;
  uint unaff_s1;
  undefined2 *unaff_s2;
  ushort unaff_s3;
  
  do {
    do {
      unaff_s1 = unaff_s1 - unaff_s0;
      _spu_Fw1ts();
      _spu_Fw1ts();
      iVar2 = DAT_801948d8;
      if (unaff_s1 == 0) {
        *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) & 0xffcf;
        if ((*(ushort *)(iVar2 + 0x1ae) & 0x7ff) != unaff_s3) {
          uVar4 = 1;
          do {
            if (0xf00 < uVar4) {
                    /* WARNING: Subroutine does not return */
              printf(s_SPU_T_O___s__801232f8,s_wait__dmaf_clear_W__8012332c);
            }
            uVar4 = uVar4 + 1;
          } while ((*(ushort *)(DAT_801948d8 + 0x1ae) & 0x7ff) != unaff_s3);
        }
        return;
      }
      unaff_s0 = 0x40;
      if (unaff_s1 < 0x41) {
        unaff_s0 = unaff_s1;
      }
      iVar3 = 0;
      if (0 < (int)unaff_s0) {
        do {
          uVar1 = *unaff_s2;
          unaff_s2 = unaff_s2 + 1;
          iVar3 = iVar3 + 2;
          *(undefined2 *)(iVar2 + 0x1a8) = uVar1;
        } while (iVar3 < (int)unaff_s0);
      }
      *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) & 0xffcf | 0x10;
      _spu_Fw1ts();
    } while ((*(ushort *)(DAT_801948d8 + 0x1ae) & 0x400) == 0);
    uVar4 = 1;
    do {
      if (0xf00 < uVar4) {
                    /* WARNING: Subroutine does not return */
        printf(s_SPU_T_O___s__801232f8,s_wait__wrdy_H__>_L__80123318);
      }
      uVar4 = uVar4 + 1;
    } while ((*(ushort *)(DAT_801948d8 + 0x1ae) & 0x400) != 0);
  } while( true );
}



/* 80131e94 */
/* existing catalogue symbol. body: return; */


void SPU_OBJ_424(void)

{
  return;
}



/* 80131ebc */
/* existing catalogue symbol. body: return; */


void SPU_OBJ_424(void)

{
  return;
}



/* 80131ed8 */
/* existing catalogue symbol. loop / indirect call expression / invokes DeliverEvent, SPU_OBJ_4EC, _spu_Fw1ts */


void _spu_FiDMA(void)

{
  int iVar1;
  uint uVar2;
  
  if (DAT_80194928 == 0) {
    _spu_Fw1ts();
  }
  iVar1 = DAT_801948d8;
  *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) & 0xffcf;
  if ((*(ushort *)(iVar1 + 0x1aa) & 0x30) != 0) {
    uVar2 = 1;
    do {
      if (0xf00 < uVar2) break;
      uVar2 = uVar2 + 1;
    } while ((*(ushort *)(iVar1 + 0x1aa) & 0x30) != 0);
  }
  if (DAT_80194910 != (code *)0x0) {
    (*DAT_80194910)();
    SPU_OBJ_4EC();
    return;
  }
  DeliverEvent(0xf0000009,0x20);
  return;
}



/* 80131ee0 */
/* unresolved. loop / indirect call expression / invokes DeliverEvent, SPU_OBJ_4EC, _spu_Fw1ts */


void loader_entry_80131ee0(void)

{
  int iVar1;
  int in_v0;
  uint uVar2;
  
  if (in_v0 == 0) {
    _spu_Fw1ts();
  }
  iVar1 = DAT_801948d8;
  *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) & 0xffcf;
  if ((*(ushort *)(iVar1 + 0x1aa) & 0x30) != 0) {
    uVar2 = 1;
    do {
      if (0xf00 < uVar2) break;
      uVar2 = uVar2 + 1;
    } while ((*(ushort *)(iVar1 + 0x1aa) & 0x30) != 0);
  }
  if (DAT_80194910 != (code *)0x0) {
    (*DAT_80194910)();
    SPU_OBJ_4EC();
    return;
  }
  DeliverEvent(0xf0000009,0x20);
  return;
}



/* 80131f84 */
/* existing catalogue symbol. body: return; */


void SPU_OBJ_4EC(void)

{
  return;
}



/* 80131f94 */
/* existing catalogue symbol. invokes SPU_OBJ_AB0, _spu_Fw1ts */


void _spu_Fr_(undefined4 param_1,undefined2 param_2,int param_3)

{
  *(undefined2 *)(DAT_801948d8 + 0x1a6) = param_2;
  _spu_Fw1ts();
  *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 0x30;
  _spu_Fw1ts();
  SPU_OBJ_AB0();
  *DAT_801948dc = param_1;
  *DAT_801948e0 = param_3 << 0x10 | 0x10;
  DAT_80194928 = 1;
  *DAT_801948e4 = 0x1000200;
  return;
}



/* 80131f9c */
/* unresolved. invokes SPU_OBJ_AB0, _spu_Fw1ts */


void loader_entry_80131f9c(undefined4 param_1,undefined2 param_2,int param_3)

{
  int in_v0;
  
  *(undefined2 *)(in_v0 + 0x1a6) = param_2;
  _spu_Fw1ts();
  *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 0x30;
  _spu_Fw1ts();
  SPU_OBJ_AB0();
  *DAT_801948dc = param_1;
  *DAT_801948e0 = param_3 << 0x10 | 0x10;
  DAT_80194928 = 1;
  *DAT_801948e4 = 0x1000200;
  return;
}



/* 8013203c */
/* existing catalogue symbol. loop / visible returns 0xfffffffe, 0 / invokes SPU_OBJ_78C, SPU_OBJ_814, SPU_OBJ_A88, SPU_OBJ_AB0 */


undefined4 _spu_t(int param_1,uint param_2,uint param_3)

{
  ushort uVar1;
  undefined4 uVar2;
  uint uVar3;
  ushort uVar4;
  
  if (param_1 == 1) {
    DAT_80194928 = 0;
    if (*(short *)(DAT_801948d8 + 0x1a6) != DAT_801948f0) {
      uVar3 = 1;
      do {
        if (0xf00 < uVar3) {
          DAT_80194928 = 0;
          return 0xfffffffe;
        }
        uVar3 = uVar3 + 1;
      } while (*(short *)(DAT_801948d8 + 0x1a6) != DAT_801948f0);
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) & 0xffcf | 0x20;
    uVar2 = SPU_OBJ_814();
    return uVar2;
  }
  if (param_1 < 2) {
    if (param_1 != 0) {
      uVar2 = SPU_OBJ_814();
      return uVar2;
    }
    DAT_80194928 = 1;
    if (*(short *)(DAT_801948d8 + 0x1a6) != DAT_801948f0) {
      uVar3 = 1;
      do {
        if (0xf00 < uVar3) {
          DAT_80194928 = 1;
          return 0xfffffffe;
        }
        uVar3 = uVar3 + 1;
      } while (*(short *)(DAT_801948d8 + 0x1a6) != DAT_801948f0);
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 0x30;
    uVar2 = SPU_OBJ_814();
    return uVar2;
  }
  if (param_1 == 2) {
    DAT_801948f0 = (short)(param_2 >> (DAT_80194900 & 0x1f));
    *(short *)(DAT_801948d8 + 0x1a6) = DAT_801948f0;
    uVar2 = SPU_OBJ_814();
    return uVar2;
  }
  if (param_1 == 3) {
    uVar4 = 0x20;
    if (DAT_80194928 == 1) {
      uVar4 = 0x30;
    }
    uVar3 = 1;
    uVar1 = *(ushort *)(DAT_801948d8 + 0x1aa);
    while ((uVar1 & 0x30) != uVar4) {
      if (0xf00 < uVar3) {
        return 0xfffffffe;
      }
      uVar3 = uVar3 + 1;
      uVar1 = *(ushort *)(DAT_801948d8 + 0x1aa);
    }
    if (DAT_80194928 != 1) {
      SPU_OBJ_A88();
      DAT_80194930 = (param_3 >> 6) + (uint)((param_3 & 0x3f) != 0);
      DAT_8019492c = param_2;
      *DAT_801948dc = param_2;
      *DAT_801948e0 = DAT_80194930 << 0x10 | 0x10;
      uVar2 = 0x1000201;
      if (DAT_80194928 == 1) {
        uVar2 = 0x1000200;
      }
      *DAT_801948e4 = uVar2;
      return 0;
    }
    SPU_OBJ_AB0();
    uVar2 = SPU_OBJ_78C();
    return uVar2;
  }
  uVar2 = SPU_OBJ_814();
  return uVar2;
}



/* 8013204c */
/* unresolved. loop / visible returns 0xfffffffe, 0 / invokes SPU_OBJ_78C, SPU_OBJ_814, SPU_OBJ_A88, SPU_OBJ_AB0 */


undefined4 loader_entry_8013204c(int param_1)

{
  ushort uVar1;
  undefined4 uVar2;
  uint uVar3;
  ushort uVar4;
  uint local_res4;
  uint local_res8;
  
  if (param_1 == 1) {
    DAT_80194928 = 0;
    if (*(short *)(DAT_801948d8 + 0x1a6) != DAT_801948f0) {
      uVar3 = 1;
      do {
        if (0xf00 < uVar3) {
          DAT_80194928 = 0;
          return 0xfffffffe;
        }
        uVar3 = uVar3 + 1;
      } while (*(short *)(DAT_801948d8 + 0x1a6) != DAT_801948f0);
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) & 0xffcf | 0x20;
    uVar2 = SPU_OBJ_814();
    return uVar2;
  }
  if (param_1 < 2) {
    if (param_1 != 0) {
      uVar2 = SPU_OBJ_814();
      return uVar2;
    }
    DAT_80194928 = 1;
    if (*(short *)(DAT_801948d8 + 0x1a6) != DAT_801948f0) {
      uVar3 = 1;
      do {
        if (0xf00 < uVar3) {
          DAT_80194928 = 1;
          return 0xfffffffe;
        }
        uVar3 = uVar3 + 1;
      } while (*(short *)(DAT_801948d8 + 0x1a6) != DAT_801948f0);
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 0x30;
    uVar2 = SPU_OBJ_814();
    return uVar2;
  }
  if (param_1 == 2) {
    DAT_801948f0 = (short)(local_res4 >> (DAT_80194900 & 0x1f));
    *(short *)(DAT_801948d8 + 0x1a6) = DAT_801948f0;
    uVar2 = SPU_OBJ_814();
    return uVar2;
  }
  if (param_1 == 3) {
    uVar4 = 0x20;
    if (DAT_80194928 == 1) {
      uVar4 = 0x30;
    }
    uVar3 = 1;
    uVar1 = *(ushort *)(DAT_801948d8 + 0x1aa);
    while ((uVar1 & 0x30) != uVar4) {
      if (0xf00 < uVar3) {
        return 0xfffffffe;
      }
      uVar3 = uVar3 + 1;
      uVar1 = *(ushort *)(DAT_801948d8 + 0x1aa);
    }
    if (DAT_80194928 != 1) {
      SPU_OBJ_A88();
      DAT_8019492c = local_res4;
      DAT_80194930 = (local_res8 >> 6) + (uint)((local_res8 & 0x3f) != 0);
      *DAT_801948dc = local_res4;
      *DAT_801948e0 = DAT_80194930 << 0x10 | 0x10;
      uVar2 = 0x1000201;
      if (DAT_80194928 == 1) {
        uVar2 = 0x1000200;
      }
      *DAT_801948e4 = uVar2;
      return 0;
    }
    SPU_OBJ_AB0();
    uVar2 = SPU_OBJ_78C();
    return uVar2;
  }
  uVar2 = SPU_OBJ_814();
  return uVar2;
}



/* 80132224 */
/* existing catalogue symbol. visible returns 0 */


undefined4 SPU_OBJ_78C(undefined4 param_1,undefined4 param_2,uint param_3)

{
  uint *unaff_s0;
  
  DAT_8019492c = unaff_s0[-1];
  DAT_80194930 = (*unaff_s0 >> 6) + (uint)((*unaff_s0 & 0x3f) != 0);
  *DAT_801948dc = DAT_8019492c;
  *DAT_801948e0 = DAT_80194930 << 0x10 | 0x10;
  param_3 = param_3 | 0x201;
  if (DAT_80194928 == 1) {
    param_3 = 0x1000200;
  }
  *DAT_801948e4 = param_3;
  return 0;
}



/* 801322ac */
/* existing catalogue symbol. body: return; */


void SPU_OBJ_814(void)

{
  return;
}



/* 801322bc */
/* existing catalogue symbol. visible returns param_2 / invokes SPU_OBJ_280, SPU_OBJ_894, _spu_t */


undefined4 _spu_Fw(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  if (DAT_801948f4 == 0) {
    _spu_t(2,(uint)DAT_801948f0 << (DAT_80194900 & 0x1f));
    _spu_t(1);
    _spu_t(3,param_1,param_2);
    uVar1 = SPU_OBJ_894();
    return uVar1;
  }
  SPU_OBJ_280(param_1,param_2);
  return param_2;
}



/* 801322c4 */
/* unresolved. visible returns param_2 / invokes SPU_OBJ_280, SPU_OBJ_894, _spu_t */


undefined4 loader_entry_801322c4(undefined4 param_1,undefined4 param_2)

{
  int in_v0;
  undefined4 uVar1;
  
  if (in_v0 == 0) {
    _spu_t(2,(uint)DAT_801948f0 << (DAT_80194900 & 0x1f));
    _spu_t(1);
    _spu_t(3,param_1,param_2);
    uVar1 = SPU_OBJ_894();
    return uVar1;
  }
  SPU_OBJ_280(param_1,param_2);
  return param_2;
}



/* 8013232c */
/* existing catalogue symbol. body: return; */


void SPU_OBJ_894(void)

{
  return;
}



/* 80132340 */
/* existing catalogue symbol. visible returns param_2 / invokes _spu_t */


undefined4 _spu_Fr(undefined4 param_1,undefined4 param_2)

{
  _spu_t(2,(uint)DAT_801948f0 << (DAT_80194900 & 0x1f));
  _spu_t(0);
  _spu_t(3,param_1,param_2);
  return param_2;
}



/* 801323a4 */
/* existing catalogue symbol. invokes SPU_OBJ_948 */


void _spu_FsetRXX(int param_1,uint param_2,int param_3)

{
  if (param_3 == 0) {
    *(short *)(param_1 * 2 + DAT_801948d8) = (short)param_2;
    SPU_OBJ_948();
    return;
  }
  *(short *)(param_1 * 2 + DAT_801948d8) = (short)(param_2 >> (DAT_80194900 & 0x1f));
  return;
}



/* 801323e0 */
/* existing catalogue symbol. body: return; */


void SPU_OBJ_948(void)

{
  return;
}



/* 801323e8 */
/* existing catalogue symbol. visible returns param_2 / invokes SPU_OBJ_9EC, trap */


uint _spu_FsetRXXa(int param_1,uint param_2)

{
  uint uVar1;
  
  if (DAT_801948fc != 0) {
    if (DAT_80194904 == 0) {
      trap(0x1c00);
    }
    if (param_2 % DAT_80194904 != 0) {
      param_2 = param_2 + DAT_80194904 & ~DAT_80194908;
    }
  }
  if (param_1 != -2) {
    if (param_1 == -1) {
      uVar1 = SPU_OBJ_9EC();
      return uVar1;
    }
    *(short *)(param_1 * 2 + DAT_801948d8) = (short)(param_2 >> (DAT_80194900 & 0x1f));
    return param_2;
  }
  uVar1 = SPU_OBJ_9EC();
  return uVar1;
}



/* 80132484 */
/* existing catalogue symbol. body: return; */


void SPU_OBJ_9EC(void)

{
  return;
}



/* 8013248c */
/* existing catalogue symbol. invokes SPU_OBJ_A28 */


uint _spu_FgetRXXa(int param_1,int param_2)

{
  uint uVar1;
  
  if (param_2 != -1) {
    uVar1 = SPU_OBJ_A28();
    return uVar1;
  }
  return (uint)*(ushort *)(param_1 * 2 + DAT_801948d8);
}



/* 801324c0 */
/* existing catalogue symbol. body: return; */


void SPU_OBJ_A28(void)

{
  return;
}



/* 801324c8 */
/* existing catalogue symbol. invokes SPU_OBJ_A7C */


void _spu_FsetPCR(int param_1)

{
  *DAT_801948e8 = *DAT_801948e8 & 0xfff8ffff;
  if (param_1 != 0) {
    SPU_OBJ_A7C(0x30000);
    return;
  }
  *DAT_801948e8 = *DAT_801948e8 | 0x50000;
  return;
}



/* 80132514 */
/* existing catalogue symbol. Purpose unresolved */


void SPU_OBJ_A7C(uint param_1)

{
  uint *in_v0;
  uint in_v1;
  
  *in_v0 = in_v1 | param_1;
  return;
}



/* 80132520 */
/* existing catalogue symbol. body: *DAT_801948ec = *DAT_801948ec & 0xf0ffffff | 0x20000000; return; */


void SPU_OBJ_A88(void)

{
  *DAT_801948ec = *DAT_801948ec & 0xf0ffffff | 0x20000000;
  return;
}



/* 80132548 */
/* existing catalogue symbol. body: *DAT_801948ec = *DAT_801948ec & 0xf0ffffff | 0x22000000; return; */


void SPU_OBJ_AB0(void)

{
  *DAT_801948ec = *DAT_801948ec & 0xf0ffffff | 0x22000000;
  return;
}



/* 80132570 */
/* existing catalogue symbol. invokes SPU_OBJ_B18 / body: SPU_OBJ_B18(); return; */


void _spu_Fw1ts(void)

{
  SPU_OBJ_B18();
  return;
}



/* 801325b0 */
/* existing catalogue symbol. loop */


void SPU_OBJ_B18(void)

{
  int local_res0;
  
  for (; local_res0 < 0x3c; local_res0 = local_res0 + 1) {
  }
  return;
}



/* 801325d8 */
/* unresolved. invokes DMACallback / body: DMACallback(4,param_1); return; */


/* Possible S_DCB.OBJ/_SpuDataCallback */

void loader_entry_801325d8(undefined4 param_1)

{
  DMACallback(4,param_1);
  return;
}



/* 80132608 */
/* unresolved. invokes CloseEvent, DisableEvent */


/* Possible S_Q.OBJ/SpuQuit */

void loader_entry_80132608(void)

{
  if (DAT_801948c8 == 1) {
    DAT_801948c8 = 0;
    loader_entry_80125698();
    DAT_80194910 = 0;
    DAT_80194914 = 0;
    loader_entry_801325d8(0);
    CloseEvent(DAT_80194860);
    DisableEvent(DAT_80194860);
    loader_entry_8012d058();
  }
  return;
}



/* 80132688 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&LAB_000000b0)(); return lVar1; */


long CloseEvent(long param_1)

{
  long lVar1;
  
  lVar1 = (*(code *)&LAB_000000b0)();
  return lVar1;
}



/* 80132698 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&LAB_000000b0)(); return lVar1; */


long DisableEvent(long param_1)

{
  long lVar1;
  
  lVar1 = (*(code *)&LAB_000000b0)();
  return lVar1;
}



/* 801326a8 */
/* existing catalogue symbol. invokes S_M_INIT_OBJ_4C */


long SpuInitMalloc(long num,char *top)

{
  uint uVar1;
  long lVar2;
  
  uVar1 = DAT_80194900;
  if (num < 1) {
    lVar2 = S_M_INIT_OBJ_4C();
    return lVar2;
  }
  *(undefined4 *)top = 0x40001010;
  DAT_8019493c = 0;
  DAT_80194938 = num;
  DAT_80194940 = top;
  *(int *)(top + 4) = (0x10000 << (uVar1 & 0x1f)) + -0x1010;
  return num;
}



/* 801326f4 */
/* existing catalogue symbol. body: return; */


/* Possible DMYNOT1.OBJ/dmy_nothing1
   Possible VM_KEY_2.OBJ/KeyOnCheck
   Possible COMB_3.OBJ/ChangeClearSIO */

void S_M_INIT_OBJ_4C(void)

{
  return;
}



/* 80132708 */
/* existing catalogue symbol. loop / visible returns -1 / invokes S_M_M_OBJ_12C, S_M_M_OBJ_54, _spu_gcSPU */


/* WARNING: Removing unreachable block (ram,0x80132840) */
/* WARNING: Removing unreachable block (ram,0x80132904) */
/* WARNING: Removing unreachable block (ram,0x80132918) */
/* WARNING: Removing unreachable block (ram,0x80132938) */
/* WARNING: Removing unreachable block (ram,0x80132974) */
/* WARNING: Removing unreachable block (ram,0x80132864) */
/* WARNING: Removing unreachable block (ram,0x8013287c) */
/* WARNING: Removing unreachable block (ram,0x80132894) */

long SpuMalloc(long size)

{
  uint uVar1;
  uint uVar2;
  long lVar3;
  uint *puVar4;
  int iVar5;
  
  iVar5 = 0;
  if (DAT_80194870 == 0) {
    lVar3 = S_M_M_OBJ_54();
    return lVar3;
  }
  if ((size & ~DAT_80194908) != 0) {
    size = size + DAT_80194908;
  }
  uVar2 = DAT_80194900 & 0x1f;
  uVar1 = DAT_80194900 & 0x1f;
  if ((*DAT_80194940 & 0x40000000) != 0) {
    lVar3 = S_M_M_OBJ_12C();
    return lVar3;
  }
  _spu_gcSPU();
  puVar4 = DAT_80194940;
  if (0 < DAT_80194938) {
    do {
      if (((*puVar4 & 0x40000000) != 0) ||
         (((*puVar4 & 0x80000000) != 0 && ((uint)((size >> uVar2) << uVar1) <= puVar4[1])))) {
        lVar3 = S_M_M_OBJ_12C();
        return lVar3;
      }
      iVar5 = iVar5 + 1;
      puVar4 = puVar4 + 2;
    } while (iVar5 < DAT_80194938);
  }
  return -1;
}



/* 80132710 */
/* unresolved. loop / visible returns 0xffffffff / invokes S_M_M_OBJ_12C, S_M_M_OBJ_54, _spu_gcSPU */


/* WARNING: Removing unreachable block (ram,0x80132840) */
/* WARNING: Removing unreachable block (ram,0x80132904) */
/* WARNING: Removing unreachable block (ram,0x80132918) */
/* WARNING: Removing unreachable block (ram,0x80132938) */
/* WARNING: Removing unreachable block (ram,0x80132974) */
/* WARNING: Removing unreachable block (ram,0x80132864) */
/* WARNING: Removing unreachable block (ram,0x8013287c) */
/* WARNING: Removing unreachable block (ram,0x80132894) */

undefined4 loader_entry_80132710(uint param_1)

{
  uint uVar1;
  uint uVar2;
  int in_v0;
  undefined4 uVar3;
  uint *puVar4;
  int iVar5;
  
  iVar5 = 0;
  if (in_v0 == 0) {
    uVar3 = S_M_M_OBJ_54();
    return uVar3;
  }
  if ((param_1 & ~DAT_80194908) != 0) {
    param_1 = param_1 + DAT_80194908;
  }
  uVar2 = DAT_80194900 & 0x1f;
  uVar1 = DAT_80194900 & 0x1f;
  if ((*DAT_80194940 & 0x40000000) != 0) {
    uVar3 = S_M_M_OBJ_12C();
    return uVar3;
  }
  _spu_gcSPU();
  puVar4 = DAT_80194940;
  if (0 < DAT_80194938) {
    do {
      if (((*puVar4 & 0x40000000) != 0) ||
         (((*puVar4 & 0x80000000) != 0 && ((uint)(((int)param_1 >> uVar2) << uVar1) <= puVar4[1]))))
      {
        uVar3 = S_M_M_OBJ_12C();
        return uVar3;
      }
      iVar5 = iVar5 + 1;
      puVar4 = puVar4 + 2;
    } while (iVar5 < DAT_80194938);
  }
  return 0xffffffff;
}



/* 8013275c */
/* existing catalogue symbol. loop / invokes S_M_M_OBJ_12C, S_M_M_OBJ_2A8, _spu_gcSPU */


uint S_M_M_OBJ_54(void)

{
  uint uVar1;
  uint *puVar2;
  uint *puVar3;
  uint uVar4;
  uint uVar5;
  int unaff_s0;
  uint unaff_s1;
  uint uVar6;
  int unaff_s2;
  int unaff_s3;
  
  if ((unaff_s1 & ~DAT_80194908) != 0) {
    unaff_s1 = unaff_s1 + DAT_80194908;
  }
  uVar6 = ((int)unaff_s1 >> (DAT_80194900 & 0x1f)) << (DAT_80194900 & 0x1f);
  if ((*DAT_80194940 & 0x40000000) != 0) {
    uVar6 = S_M_M_OBJ_12C();
    return uVar6;
  }
  _spu_gcSPU();
  if (unaff_s0 < DAT_80194938) {
    puVar3 = DAT_80194940 + unaff_s0 * 2;
    do {
      if (((*puVar3 & 0x40000000) != 0) || (((*puVar3 & 0x80000000) != 0 && (uVar6 <= puVar3[1]))))
      {
        uVar6 = S_M_M_OBJ_12C();
        return uVar6;
      }
      unaff_s0 = unaff_s0 + 1;
      puVar3 = puVar3 + 2;
    } while (unaff_s0 < DAT_80194938);
  }
  uVar1 = 0xffffffff;
  if (unaff_s2 != -1) {
    puVar3 = DAT_80194940 + unaff_s2 * 2;
    if ((*puVar3 & 0x40000000) == 0) {
      uVar1 = puVar3[1];
      if (uVar6 < uVar1) {
        if (DAT_8019493c < DAT_80194938) {
          puVar2 = DAT_80194940 + DAT_8019493c * 2;
          uVar5 = *puVar2;
          uVar4 = puVar2[1];
          *puVar2 = *puVar3 + uVar6 | 0x80000000;
          puVar2[1] = uVar1 - uVar6;
          DAT_8019493c = DAT_8019493c + 1;
          puVar2[2] = uVar5;
          puVar2[3] = uVar4;
        }
      }
      puVar3 = DAT_80194940 + unaff_s2 * 2;
      puVar3[1] = uVar6;
      *puVar3 = *puVar3 & 0xfffffff;
      _spu_gcSPU();
      uVar1 = DAT_80194940[unaff_s2 * 2];
    }
    else {
      uVar1 = 0xffffffff;
      if ((unaff_s2 < DAT_80194938) && (uVar1 = 0xffffffff, uVar6 <= puVar3[1] - unaff_s3)) {
        DAT_8019493c = unaff_s2 + 1;
        puVar2 = DAT_80194940 + DAT_8019493c * 2;
        *puVar2 = (*puVar3 & 0xfffffff) + uVar6 | 0x40000000;
        puVar2[1] = puVar3[1] - uVar6;
        puVar3[1] = uVar6;
        *puVar3 = *puVar3 & 0xfffffff;
        _spu_gcSPU();
        uVar6 = S_M_M_OBJ_2A8();
        return uVar6;
      }
    }
  }
  return uVar1;
}



/* 80132834 */
/* existing catalogue symbol. invokes S_M_M_OBJ_2A8, _spu_gcSPU */


undefined4 S_M_M_OBJ_12C(void)

{
  undefined4 uVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  uint uVar6;
  uint unaff_s1;
  int unaff_s2;
  int unaff_s3;
  
  uVar1 = 0xffffffff;
  if (unaff_s2 != -1) {
    puVar5 = (uint *)(unaff_s2 * 8 + DAT_80194940);
    if ((*puVar5 & 0x40000000) == 0) {
      uVar6 = puVar5[1];
      if (unaff_s1 < uVar6) {
        if (DAT_8019493c < DAT_80194938) {
          puVar2 = (uint *)(DAT_8019493c * 8 + DAT_80194940);
          uVar4 = *puVar2;
          uVar3 = puVar2[1];
          *puVar2 = *puVar5 + unaff_s1 | 0x80000000;
          puVar2[1] = uVar6 - unaff_s1;
          DAT_8019493c = DAT_8019493c + 1;
          puVar2[2] = uVar4;
          puVar2[3] = uVar3;
        }
      }
      puVar5 = (uint *)(unaff_s2 * 8 + DAT_80194940);
      puVar5[1] = unaff_s1;
      *puVar5 = *puVar5 & 0xfffffff;
      _spu_gcSPU();
      uVar1 = *(undefined4 *)(unaff_s2 * 8 + DAT_80194940);
    }
    else {
      uVar1 = 0xffffffff;
      if ((unaff_s2 < DAT_80194938) && (uVar1 = 0xffffffff, unaff_s1 <= puVar5[1] - unaff_s3)) {
        DAT_8019493c = unaff_s2 + 1;
        puVar2 = (uint *)(DAT_8019493c * 8 + DAT_80194940);
        *puVar2 = (*puVar5 & 0xfffffff) + unaff_s1 | 0x40000000;
        puVar2[1] = puVar5[1] - unaff_s1;
        puVar5[1] = unaff_s1;
        *puVar5 = *puVar5 & 0xfffffff;
        _spu_gcSPU();
        uVar1 = S_M_M_OBJ_2A8();
        return uVar1;
      }
    }
  }
  return uVar1;
}



/* 801329b0 */
/* existing catalogue symbol. body: return; */


void S_M_M_OBJ_2A8(void)

{
  return;
}



/* 801329d8 */
/* existing catalogue symbol. loop / invokes S_M_INT_OBJ_270, S_M_INT_OBJ_C4 */


void _spu_gcSPU(void)

{
  uint uVar1;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  
  iVar8 = DAT_8019493c;
  iVar7 = 0;
  puVar3 = DAT_80194940;
  if (-1 < DAT_8019493c) {
    do {
      iVar5 = iVar7 + 1;
      if ((*puVar3 & 0x80000000) != 0) {
        puVar2 = DAT_80194940 + iVar5 * 2;
        while (uVar1 = *puVar2, puVar2 = puVar2 + 2, uVar1 == 0x2fffffff) {
          iVar5 = iVar5 + 1;
        }
        puVar2 = DAT_80194940 + iVar5 * 2;
        if (((*puVar2 & 0x80000000) != 0) &&
           ((*puVar2 & 0xfffffff) == (*puVar3 & 0xfffffff) + puVar3[1])) {
          *puVar2 = 0x2fffffff;
          puVar3[1] = puVar3[1] + puVar2[1];
          S_M_INT_OBJ_C4();
          return;
        }
      }
      iVar7 = iVar7 + 1;
      puVar3 = puVar3 + 2;
    } while (iVar7 <= DAT_8019493c);
  }
  iVar7 = 0;
  puVar3 = DAT_80194940;
  if (-1 < DAT_8019493c) {
    do {
      if (puVar3[1] == 0) {
        *puVar3 = 0x2fffffff;
      }
      iVar7 = iVar7 + 1;
      puVar3 = puVar3 + 2;
    } while (iVar7 <= iVar8);
  }
  puVar3 = DAT_80194940;
  iVar8 = 0;
  puVar2 = DAT_80194940;
  if (-1 < DAT_8019493c) {
    do {
      iVar7 = DAT_8019493c;
      if ((*puVar2 & 0x40000000) != 0) break;
      iVar5 = iVar8 + 1;
      if (iVar5 <= DAT_8019493c) {
        puVar4 = puVar3 + iVar5 * 2;
        do {
          uVar1 = *puVar4;
          if ((uVar1 & 0x40000000) != 0) break;
          uVar6 = *puVar2;
          if ((uVar1 & 0xfffffff) < (uVar6 & 0xfffffff)) {
            *puVar2 = uVar1;
            uVar1 = puVar2[1];
            puVar2[1] = puVar4[1];
            *puVar4 = uVar6;
            puVar4[1] = uVar1;
          }
          iVar5 = iVar5 + 1;
          puVar4 = puVar4 + 2;
        } while (iVar5 <= iVar7);
      }
      iVar8 = iVar8 + 1;
      puVar2 = puVar2 + 2;
    } while (iVar8 <= DAT_8019493c);
  }
  puVar3 = DAT_80194940;
  iVar8 = 0;
  puVar2 = DAT_80194940;
  if (-1 < DAT_8019493c) {
    do {
      if ((*puVar2 & 0x40000000) != 0) break;
      if (*puVar2 == 0x2fffffff) {
        puVar3 = DAT_80194940 + DAT_8019493c * 2;
        *puVar2 = *puVar3;
        DAT_8019493c = iVar8;
        puVar2[1] = puVar3[1];
        S_M_INT_OBJ_270();
        return;
      }
      iVar8 = iVar8 + 1;
      puVar2 = puVar2 + 2;
    } while (iVar8 <= DAT_8019493c);
  }
  iVar8 = DAT_8019493c + -1;
  if (-1 < iVar8) {
    puVar2 = DAT_80194940 + iVar8 * 2;
    do {
      if ((*puVar2 & 0x80000000) == 0) {
        return;
      }
      *puVar2 = *puVar2 & 0xfffffff | 0x40000000;
      iVar7 = DAT_8019493c * 2;
      iVar5 = iVar8 + -1;
      DAT_8019493c = iVar8;
      puVar2[1] = puVar2[1] + puVar3[iVar7 + 1];
      puVar2 = puVar2 + -2;
      iVar8 = iVar5;
    } while (-1 < iVar5);
  }
  return;
}



/* 80132a2c */
/* existing catalogue symbol. loop / invokes S_M_INT_OBJ_270, S_M_INT_OBJ_C4 */


void S_M_INT_OBJ_54(undefined4 param_1,undefined4 param_2,int param_3,uint *param_4)

{
  uint uVar1;
  uint *in_v1;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  int iVar5;
  uint uVar6;
  int in_t0;
  int in_t1;
  int iVar7;
  int iVar8;
  uint in_t2;
  uint in_t3;
  uint in_t4;
  int in_t5;
  
  iVar8 = DAT_8019493c;
code_r0x80132a2c:
  while (uVar1 = *in_v1, in_v1 = in_v1 + 2, uVar1 == in_t2) {
    param_3 = param_3 + 1;
  }
  puVar4 = (uint *)(param_3 * 8 + in_t0);
  iVar7 = in_t1;
  if (((*puVar4 & in_t4) != 0) && ((*puVar4 & in_t3) == (*param_4 & in_t3) + param_4[1])) {
    *puVar4 = in_t2;
    param_4[1] = param_4[1] + puVar4[1];
    S_M_INT_OBJ_C4();
    return;
  }
  while( true ) {
    param_4 = param_4 + 2;
    in_t1 = iVar7 + 1;
    if (in_t5 < in_t1) break;
    param_3 = iVar7 + 2;
    iVar7 = in_t1;
    if ((*param_4 & in_t4) != 0) goto code_r0x80132a24;
  }
  iVar7 = 0;
  puVar4 = DAT_80194940;
  if (-1 < DAT_8019493c) {
    do {
      if (puVar4[1] == 0) {
        *puVar4 = 0x2fffffff;
      }
      iVar7 = iVar7 + 1;
      puVar4 = puVar4 + 2;
    } while (iVar7 <= iVar8);
  }
  puVar4 = DAT_80194940;
  iVar8 = 0;
  puVar3 = DAT_80194940;
  if (-1 < DAT_8019493c) {
    do {
      iVar7 = DAT_8019493c;
      if ((*puVar3 & 0x40000000) != 0) break;
      iVar5 = iVar8 + 1;
      if (iVar5 <= DAT_8019493c) {
        puVar2 = puVar4 + iVar5 * 2;
        do {
          uVar1 = *puVar2;
          if ((uVar1 & 0x40000000) != 0) break;
          uVar6 = *puVar3;
          if ((uVar1 & 0xfffffff) < (uVar6 & 0xfffffff)) {
            *puVar3 = uVar1;
            uVar1 = puVar3[1];
            puVar3[1] = puVar2[1];
            *puVar2 = uVar6;
            puVar2[1] = uVar1;
          }
          iVar5 = iVar5 + 1;
          puVar2 = puVar2 + 2;
        } while (iVar5 <= iVar7);
      }
      iVar8 = iVar8 + 1;
      puVar3 = puVar3 + 2;
    } while (iVar8 <= DAT_8019493c);
  }
  puVar4 = DAT_80194940;
  iVar8 = 0;
  puVar3 = DAT_80194940;
  if (-1 < DAT_8019493c) {
    do {
      if ((*puVar3 & 0x40000000) != 0) break;
      if (*puVar3 == 0x2fffffff) {
        puVar4 = DAT_80194940 + DAT_8019493c * 2;
        *puVar3 = *puVar4;
        DAT_8019493c = iVar8;
        puVar3[1] = puVar4[1];
        S_M_INT_OBJ_270();
        return;
      }
      iVar8 = iVar8 + 1;
      puVar3 = puVar3 + 2;
    } while (iVar8 <= DAT_8019493c);
  }
  iVar8 = DAT_8019493c + -1;
  if (-1 < iVar8) {
    puVar3 = DAT_80194940 + iVar8 * 2;
    do {
      if ((*puVar3 & 0x80000000) == 0) {
        return;
      }
      *puVar3 = *puVar3 & 0xfffffff | 0x40000000;
      iVar7 = DAT_8019493c * 2;
      iVar5 = iVar8 + -1;
      DAT_8019493c = iVar8;
      puVar3[1] = puVar3[1] + puVar4[iVar7 + 1];
      puVar3 = puVar3 + -2;
      iVar8 = iVar5;
    } while (-1 < iVar5);
  }
  return;
code_r0x80132a24:
  in_v1 = (uint *)(param_3 * 8 + in_t0);
  goto code_r0x80132a2c;
}



/* 80132a9c */
/* existing catalogue symbol. loop / invokes S_M_INT_OBJ_270, S_M_INT_OBJ_C4 */


void S_M_INT_OBJ_C4(void)

{
  uint *puVar1;
  uint *puVar2;
  uint *puVar3;
  uint uVar4;
  int iVar5;
  uint *in_a3;
  uint uVar6;
  int in_t0;
  int in_t1;
  int iVar7;
  int iVar8;
  uint in_t2;
  uint in_t3;
  uint in_t4;
  int in_t5;
  
  iVar8 = DAT_8019493c;
  for (; in_t1 <= in_t5; in_t1 = in_t1 + 1) {
    iVar7 = in_t1 + 1;
    if ((*in_a3 & in_t4) != 0) {
      puVar1 = (uint *)(iVar7 * 8 + in_t0);
      while (uVar4 = *puVar1, puVar1 = puVar1 + 2, uVar4 == in_t2) {
        iVar7 = iVar7 + 1;
      }
      puVar1 = (uint *)(iVar7 * 8 + in_t0);
      if (((*puVar1 & in_t4) != 0) && ((*puVar1 & in_t3) == (*in_a3 & in_t3) + in_a3[1])) {
        *puVar1 = in_t2;
        in_a3[1] = in_a3[1] + puVar1[1];
        S_M_INT_OBJ_C4();
        return;
      }
    }
    in_a3 = in_a3 + 2;
  }
  iVar7 = 0;
  puVar1 = DAT_80194940;
  if (-1 < DAT_8019493c) {
    do {
      if (puVar1[1] == 0) {
        *puVar1 = 0x2fffffff;
      }
      iVar7 = iVar7 + 1;
      puVar1 = puVar1 + 2;
    } while (iVar7 <= iVar8);
  }
  puVar1 = DAT_80194940;
  iVar8 = 0;
  puVar3 = DAT_80194940;
  if (-1 < DAT_8019493c) {
    do {
      iVar7 = DAT_8019493c;
      if ((*puVar3 & 0x40000000) != 0) break;
      iVar5 = iVar8 + 1;
      if (iVar5 <= DAT_8019493c) {
        puVar2 = puVar1 + iVar5 * 2;
        do {
          uVar4 = *puVar2;
          if ((uVar4 & 0x40000000) != 0) break;
          uVar6 = *puVar3;
          if ((uVar4 & 0xfffffff) < (uVar6 & 0xfffffff)) {
            *puVar3 = uVar4;
            uVar4 = puVar3[1];
            puVar3[1] = puVar2[1];
            *puVar2 = uVar6;
            puVar2[1] = uVar4;
          }
          iVar5 = iVar5 + 1;
          puVar2 = puVar2 + 2;
        } while (iVar5 <= iVar7);
      }
      iVar8 = iVar8 + 1;
      puVar3 = puVar3 + 2;
    } while (iVar8 <= DAT_8019493c);
  }
  puVar1 = DAT_80194940;
  iVar8 = 0;
  puVar3 = DAT_80194940;
  if (-1 < DAT_8019493c) {
    do {
      if ((*puVar3 & 0x40000000) != 0) break;
      if (*puVar3 == 0x2fffffff) {
        puVar1 = DAT_80194940 + DAT_8019493c * 2;
        *puVar3 = *puVar1;
        DAT_8019493c = iVar8;
        puVar3[1] = puVar1[1];
        S_M_INT_OBJ_270();
        return;
      }
      iVar8 = iVar8 + 1;
      puVar3 = puVar3 + 2;
    } while (iVar8 <= DAT_8019493c);
  }
  iVar8 = DAT_8019493c + -1;
  if (-1 < iVar8) {
    puVar3 = DAT_80194940 + iVar8 * 2;
    do {
      if ((*puVar3 & 0x80000000) == 0) {
        return;
      }
      *puVar3 = *puVar3 & 0xfffffff | 0x40000000;
      iVar7 = DAT_8019493c * 2;
      iVar5 = iVar8 + -1;
      DAT_8019493c = iVar8;
      puVar3[1] = puVar3[1] + puVar1[iVar7 + 1];
      puVar3 = puVar3 + -2;
      iVar8 = iVar5;
    } while (-1 < iVar5);
  }
  return;
}



/* 80132c48 */
/* existing catalogue symbol. loop */


void S_M_INT_OBJ_270(void)

{
  int iVar1;
  int iVar2;
  uint *puVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = DAT_80194940;
  iVar4 = DAT_8019493c + -1;
  if (-1 < iVar4) {
    puVar3 = (uint *)(iVar4 * 8 + DAT_80194940);
    do {
      if ((*puVar3 & 0x80000000) == 0) {
        return;
      }
      *puVar3 = *puVar3 & 0xfffffff | 0x40000000;
      iVar2 = DAT_8019493c * 8;
      iVar5 = iVar4 + -1;
      DAT_8019493c = iVar4;
      puVar3[1] = puVar3[1] + *(int *)(iVar2 + iVar1 + 4);
      puVar3 = puVar3 + -2;
      iVar4 = iVar5;
    } while (-1 < iVar5);
  }
  return;
}



/* 80132cd8 */
/* existing catalogue symbol. loop / invokes S_M_F_OBJ_64, _spu_gcSPU */


void SpuFree(ulong addr)

{
  uint *puVar1;
  int iVar2;
  
  iVar2 = 0;
  if (0 < DAT_80194938) {
    puVar1 = DAT_80194940;
    do {
      if ((*puVar1 & 0x40000000) != 0) break;
      iVar2 = iVar2 + 1;
      if (*puVar1 == addr) {
        *puVar1 = addr | 0x80000000;
        S_M_F_OBJ_64();
        return;
      }
      puVar1 = puVar1 + 2;
    } while (iVar2 < DAT_80194938);
  }
  _spu_gcSPU();
  return;
}



/* 80132d3c */
/* existing catalogue symbol. invokes _spu_gcSPU / body: _spu_gcSPU(); return; */


void S_M_F_OBJ_64(void)

{
  _spu_gcSPU();
  return;
}



/* 80132d58 */
/* unresolved. invokes _SpuSetAnyVoice / body: _SpuSetAnyVoice(param_1,param_2,0xca,0xcb); return; */


/* Possible S_SNV.OBJ/SpuSetNoiseVoice */

void loader_entry_80132d58(undefined4 param_1,undefined4 param_2)

{
  _SpuSetAnyVoice(param_1,param_2,0xca,0xcb);
  return;
}



/* 80132d88 */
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
    if ((DAT_801948c4 & 1) != 0) {
      puVar3 = (ushort *)(param_3 * 2 + -0x7fe313e0);
      puVar4 = (ushort *)(param_4 * 2 + -0x7fe313e0);
      *puVar3 = *puVar3 | uVar5;
      *puVar4 = *puVar4 | uVar1 & 0xff;
      DAT_80194890 = DAT_80194890 | 1 << (param_3 + -0xc6 >> 1 & 0x1fU);
      uVar2 = S_SAV_OBJ_130();
      return uVar2;
    }
    puVar3 = (ushort *)(param_3 * 2 + DAT_801948d8);
    puVar4 = (ushort *)(param_4 * 2 + DAT_801948d8);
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
    if ((DAT_801948c4 & 1) != 0) {
      *(ushort *)(param_3 * 2 + -0x7fe313e0) = uVar5;
      *(ushort *)(param_4 * 2 + -0x7fe313e0) = uVar1 & 0xff;
      DAT_80194890 = DAT_80194890 | 1 << (param_3 + -0xc6 >> 1 & 0x1fU);
      uVar2 = S_SAV_OBJ_2A4();
      return uVar2;
    }
    puVar3 = (ushort *)(param_4 * 2 + DAT_801948d8);
    *(ushort *)(param_3 * 2 + DAT_801948d8) = uVar5;
    *puVar3 = uVar1 & 0xff;
    return param_2 & 0xffffff;
  }
  if (param_1 != 0) {
    uVar2 = S_SAV_OBJ_2B4();
    return uVar2;
  }
  if ((DAT_801948c4 & 1) != 0) {
    puVar3 = (ushort *)(param_3 * 2 + -0x7fe313e0);
    puVar4 = (ushort *)(param_4 * 2 + -0x7fe313e0);
    *puVar3 = *puVar3 & ~uVar5;
    *puVar4 = *puVar4 & ~(uVar1 & 0xff);
    DAT_80194890 = DAT_80194890 | 1 << (param_3 + -0xc6 >> 1 & 0x1fU);
    uVar2 = S_SAV_OBJ_200();
    return uVar2;
  }
  puVar3 = (ushort *)(param_3 * 2 + DAT_801948d8);
  puVar4 = (ushort *)(param_4 * 2 + DAT_801948d8);
  *puVar3 = *puVar3 & ~uVar5;
  *puVar4 = *puVar4 & ~(uVar1 & 0xff);
  uVar2 = S_SAV_OBJ_2AC();
  return uVar2;
}



/* 80132eb8 */
/* existing catalogue symbol. invokes S_SAV_OBJ_2AC / body: S_SAV_OBJ_2AC(); return; */


void S_SAV_OBJ_130(void)

{
  S_SAV_OBJ_2AC();
  return;
}



/* 80132ec8 */
/* existing catalogue symbol. invokes S_SAV_OBJ_200, S_SAV_OBJ_2AC */


void S_SAV_OBJ_140(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  ushort uVar1;
  ushort *puVar2;
  ushort *puVar3;
  undefined4 in_t0;
  int in_t3;
  
  uVar1 = (ushort)((uint)in_t0 >> 0x10);
  if ((DAT_801948c4 & 1) != 0) {
    puVar2 = (ushort *)(param_3 * 2 + -0x7fe313e0);
    puVar3 = (ushort *)(param_4 * 2 + -0x7fe313e0);
    *puVar2 = *puVar2 & ~(ushort)in_t0;
    *puVar3 = *puVar3 & ~(uVar1 & 0xff);
    DAT_80194890 = DAT_80194890 | in_t3 << (param_3 + -0xc6 >> 1 & 0x1fU);
    S_SAV_OBJ_200();
    return;
  }
  puVar2 = (ushort *)(param_3 * 2 + DAT_801948d8);
  puVar3 = (ushort *)(param_4 * 2 + DAT_801948d8);
  *puVar2 = *puVar2 & ~(ushort)in_t0;
  *puVar3 = *puVar3 & ~(uVar1 & 0xff);
  S_SAV_OBJ_2AC();
  return;
}



/* 80132f88 */
/* existing catalogue symbol. invokes S_SAV_OBJ_2AC / body: S_SAV_OBJ_2AC(); return; */


void S_SAV_OBJ_200(void)

{
  S_SAV_OBJ_2AC();
  return;
}



/* 80132f9c */
/* existing catalogue symbol. invokes S_SAV_OBJ_2A4 */


uint S_SAV_OBJ_214(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  ushort uVar1;
  uint uVar2;
  ushort *puVar3;
  uint in_t0;
  int in_t3;
  
  uVar1 = (ushort)(in_t0 >> 0x10);
  if ((DAT_801948c4 & 1) != 0) {
    *(short *)(param_3 * 2 + -0x7fe313e0) = (short)in_t0;
    *(ushort *)(param_4 * 2 + -0x7fe313e0) = uVar1 & 0xff;
    DAT_80194890 = DAT_80194890 | in_t3 << (param_3 + -0xc6 >> 1 & 0x1fU);
    uVar2 = S_SAV_OBJ_2A4();
    return uVar2;
  }
  puVar3 = (ushort *)(param_4 * 2 + DAT_801948d8);
  *(short *)(param_3 * 2 + DAT_801948d8) = (short)in_t0;
  *puVar3 = uVar1 & 0xff;
  return in_t0 & 0xffffff;
}



/* 8013302c */
/* existing catalogue symbol. body: uint in_v0; uint in_t0; return in_t0 & (in_v0 | 0xffff) & 0xffffff; */


uint S_SAV_OBJ_2A4(void)

{
  uint in_v0;
  uint in_t0;
  
  return in_t0 & (in_v0 | 0xffff) & 0xffffff;
}



/* 80133034 */
/* existing catalogue symbol. body: uint in_t2; return in_t2 & 0xffffff; */


uint S_SAV_OBJ_2AC(void)

{
  uint in_t2;
  
  return in_t2 & 0xffffff;
}



/* 8013303c */
/* existing catalogue symbol. body: uint in_v0; uint in_t2; return in_t2 & in_v0; */


uint S_SAV_OBJ_2B4(void)

{
  uint in_v0;
  uint in_t2;
  
  return in_t2 & in_v0;
}



/* 80133048 */
/* existing catalogue symbol. Purpose unresolved */


long SpuSetNoiseClock(long n_clock)

{
  uint uVar1;
  
  uVar1 = 0;
  if ((-1 < n_clock) && (uVar1 = n_clock, 0x3f < n_clock)) {
    uVar1 = 0x3f;
  }
  *(ushort *)(DAT_801948d8 + 0x1aa) =
       *(ushort *)(DAT_801948d8 + 0x1aa) & 0xc0ff | (ushort)((uVar1 & 0x3f) << 8);
  return uVar1;
}



/* 80133098 */
/* unresolved. invokes _SpuSetAnyVoice / body: _SpuSetAnyVoice(param_1,param_2,0xcc,0xcd); return; */


/* Possible S_SRV.OBJ/SpuSetReverbVoice */

void loader_entry_80133098(undefined4 param_1,undefined4 param_2)

{
  _SpuSetAnyVoice(param_1,param_2,0xcc,0xcd);
  return;
}



/* 801330c8 */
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
    iVar4 = _SpuIsInAllocateArea_((&DAT_80194e68)[mode]);
    iVar3 = DAT_801948f4;
    if (iVar4 == 0) {
      if (mode != 0) {
        iVar4 = (&DAT_80194e68)[mode];
        uVar7 = 0x10000 - iVar4 << (DAT_80194900 & 0x1f);
        iVar4 = iVar4 << (DAT_80194900 & 0x1f);
        bVar1 = DAT_801948f4 == 1;
        if (bVar1) {
          DAT_801948f4 = 0;
        }
        bVar2 = true;
        if (DAT_80194910 != 0) {
          local_28 = DAT_80194910;
          DAT_80194910 = 0;
        }
        do {
          uVar6 = 0x400;
          if (uVar7 < 0x401) {
            bVar2 = false;
            uVar6 = uVar7;
          }
          _spu_t(2,iVar4);
          _spu_t(1);
          _spu_t(3,&DAT_80194948,uVar6);
          uVar7 = uVar7 - 0x400;
          iVar4 = iVar4 + 0x400;
          WaitEvent(DAT_80194860);
        } while (bVar2);
        if (bVar1) {
          DAT_801948f4 = iVar3;
        }
        if (local_28 != 0) {
          DAT_80194910 = local_28;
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



/* 80133164 */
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
  
  iVar3 = DAT_801948f4;
  if (DAT_801948f4 == 1) {
    DAT_801948f4 = 0;
    unaff_s5 = 1;
  }
  bVar2 = true;
  if (DAT_80194910 != 0) {
    param_5 = DAT_80194910;
    DAT_80194910 = 0;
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
    _spu_t(3,&DAT_80194948,uVar4);
    unaff_s1 = unaff_s1 - 0x400;
    unaff_s2 = unaff_s2 + 0x400;
    WaitEvent(DAT_80194860);
    bVar1 = unaff_s1 < 0x401;
  } while (bVar2);
  if (unaff_s5 != 0) {
    DAT_801948f4 = iVar3;
  }
  if (param_5 != 0) {
    DAT_80194910 = param_5;
  }
  return 0;
}



/* 80133238 */
/* existing catalogue symbol. body: return; */


void S_CRWA_OBJ_170(void)

{
  return;
}



/* 80133268 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&LAB_000000b0)(); return lVar1; */


long WaitEvent(long param_1)

{
  long lVar1;
  
  lVar1 = (*(code *)&LAB_000000b0)();
  return lVar1;
}



/* 80133278 */
/* existing catalogue symbol. loop / visible returns 0, 1 / invokes S_M_UTIL_OBJ_78 */


undefined4 _SpuIsInAllocateArea(uint param_1)

{
  undefined4 uVar1;
  uint uVar2;
  uint *puVar3;
  
  puVar3 = DAT_80194940;
  if (DAT_80194940 == (uint *)0x0) {
    uVar1 = S_M_UTIL_OBJ_78();
    return uVar1;
  }
  do {
    uVar2 = *puVar3;
    if ((uVar2 & 0x80000000) == 0) {
      if ((uVar2 & 0x40000000) != 0) {
        return 0;
      }
      if (param_1 <= (uVar2 & 0xfffffff)) {
        return 1;
      }
      if (param_1 < (uVar2 & 0xfffffff) + puVar3[1]) {
        return 1;
      }
    }
    puVar3 = puVar3 + 2;
  } while( true );
}



/* 801332a4 */
/* existing catalogue symbol. loop / visible returns 0, 1 */


undefined4 S_M_UTIL_OBJ_2C(uint param_1,uint *param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint in_t0;
  
  do {
    uVar1 = *param_2;
    if ((uVar1 & in_t0) == 0) {
      if ((uVar1 & param_4) != 0) {
        return 0;
      }
      if (param_1 <= (uVar1 & param_3)) {
        return 1;
      }
      if (param_1 < (uVar1 & param_3) + param_2[1]) {
        return 1;
      }
    }
    param_2 = param_2 + 2;
  } while( true );
}



/* 801332f0 */
/* existing catalogue symbol. body: return; */


void S_M_UTIL_OBJ_78(void)

{
  return;
}



/* 801332f8 */
/* existing catalogue symbol. loop / visible returns 0, 1 / invokes S_M_UTIL_OBJ_104 */


undefined4 _SpuIsInAllocateArea_(int param_1)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  uint *puVar4;
  
  uVar3 = param_1 << (DAT_80194900 & 0x1f);
  puVar4 = DAT_80194940;
  if (DAT_80194940 == (uint *)0x0) {
    uVar1 = S_M_UTIL_OBJ_104();
    return uVar1;
  }
  do {
    uVar2 = *puVar4;
    if ((uVar2 & 0x80000000) == 0) {
      if ((uVar2 & 0x40000000) != 0) {
        return 0;
      }
      if (uVar3 <= (uVar2 & 0xfffffff)) {
        return 1;
      }
      if (uVar3 < (uVar2 & 0xfffffff) + puVar4[1]) {
        return 1;
      }
    }
    puVar4 = puVar4 + 2;
  } while( true );
}



/* 80133330 */
/* existing catalogue symbol. loop / visible returns 0, 1 */


undefined4 S_M_UTIL_OBJ_B8(uint param_1,uint *param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint in_t0;
  
  do {
    uVar1 = *param_2;
    if ((uVar1 & in_t0) == 0) {
      if ((uVar1 & param_4) != 0) {
        return 0;
      }
      if (param_1 <= (uVar1 & param_3)) {
        return 1;
      }
      if (param_1 < (uVar1 & param_3) + param_2[1]) {
        return 1;
      }
    }
    param_2 = param_2 + 2;
  } while( true );
}



/* 8013337c */
/* existing catalogue symbol. body: return; */


void S_M_UTIL_OBJ_104(void)

{
  return;
}



/* 80133388 */
/* existing catalogue symbol. invokes S_SK_OBJ_1AC, S_SK_OBJ_1B4 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void SpuSetKey(long on_off,ulong voice_bit)

{
  int iVar1;
  ushort uVar2;
  uint uVar3;
  ushort uVar4;
  
  iVar1 = DAT_801948d8;
  uVar3 = voice_bit & 0xffffff;
  uVar2 = (ushort)uVar3;
  uVar4 = (ushort)(uVar3 >> 0x10);
  if (on_off == 0) {
    if ((DAT_801948c4 & 1) == 0) {
      *(ushort *)(DAT_801948d8 + 0x18c) = uVar2;
      *(ushort *)(iVar1 + 0x18e) = uVar4;
      DAT_80194864 = DAT_80194864 & ~uVar3;
    }
    else {
      DAT_80194890 = DAT_80194890 | 1;
      DAT_8019488c = DAT_8019488c & ~uVar3;
      if ((_DAT_801ceda8 & uVar3) != 0) {
        _DAT_801ceda8 = _DAT_801ceda8 & (ushort)~uVar3;
      }
      _DAT_801cedac = uVar2;
      _DAT_801cedae = uVar4;
      if (((uint)_DAT_801cedaa & uVar3 >> 0x10) != 0) {
        _DAT_801cedaa = _DAT_801cedaa & ~uVar4;
        S_SK_OBJ_1B4();
        return;
      }
    }
  }
  else if (on_off == 1) {
    if ((DAT_801948c4 & 1) == 0) {
      *(ushort *)(DAT_801948d8 + 0x188) = uVar2;
      *(ushort *)(iVar1 + 0x18a) = uVar4;
      S_SK_OBJ_1AC();
      return;
    }
    DAT_80194890 = DAT_80194890 | 1;
    DAT_8019488c = DAT_8019488c | uVar3;
    if ((_DAT_801cedac & uVar3) != 0) {
      _DAT_801cedac = _DAT_801cedac & ~uVar2;
    }
    _DAT_801ceda8 = uVar2;
    _DAT_801cedaa = uVar4;
    if (((uint)_DAT_801cedae & uVar3 >> 0x10) != 0) {
      _DAT_801cedae = _DAT_801cedae & ~uVar4;
      S_SK_OBJ_1B4();
      return;
    }
  }
  return;
}



/* 80133534 */
/* existing catalogue symbol. body: undefined4 in_v0; DAT_80194864 = in_v0; return; */


void S_SK_OBJ_1AC(void)

{
  undefined4 in_v0;
  
  DAT_80194864 = in_v0;
  return;
}



/* 8013353c */
/* existing catalogue symbol. body: return; */


void S_SK_OBJ_1B4(void)

{
  return;
}



/* 80133548 */
/* existing catalogue symbol. invokes _spu_Fw */


/* Possible S_W.OBJ/SpuWrite */

ulong SpuRead(uchar *addr,ulong size)

{
  if (0x7eff0 < size) {
    size = 0x7eff0;
  }
  _spu_Fw(addr,size);
  if (DAT_80194910 == 0) {
    DAT_8019490c = 0;
  }
  return size;
}



/* 801335a8 */
/* existing catalogue symbol. invokes S_W0_OBJ_B8, WaitEvent, _spu_t */


ulong SpuWrite0(ulong size)

{
  bool bVar1;
  int iVar2;
  ulong uVar3;
  int local_28;
  
  iVar2 = DAT_801948f4;
  local_28 = 0;
  bVar1 = DAT_801948f4 == 1;
  if (bVar1) {
    DAT_801948f4 = 0;
  }
  if (DAT_80194910 != 0) {
    local_28 = DAT_80194910;
    DAT_80194910 = 0;
  }
  if (size < 0x401) {
    uVar3 = size & 0xffffffc0;
    if (uVar3 < size) {
      uVar3 = uVar3 + 0x40;
    }
    _spu_t(2,(uint)DAT_801948f0 << (DAT_80194900 & 0x1f));
    _spu_t(1);
    _spu_t(3,&DAT_80194948,uVar3);
    WaitEvent(DAT_80194860);
    if (bVar1) {
      DAT_801948f4 = iVar2;
    }
    if (local_28 != 0) {
      DAT_80194910 = local_28;
    }
    return uVar3;
  }
  uVar3 = S_W0_OBJ_B8();
  return uVar3;
}



/* 80133660 */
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
    _spu_t(3,&DAT_80194948,unaff_s0);
    unaff_s1 = unaff_s1 - 0x400;
    unaff_s2 = unaff_s2 + 0x400;
    unaff_s3 = unaff_s3 + unaff_s0;
    WaitEvent(DAT_80194860);
    if (unaff_s4 == 0) {
      if (unaff_s6 != 0) {
        DAT_801948f4 = unaff_s5;
      }
      if (param_5 != 0) {
        DAT_80194910 = param_5;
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



/* 80133708 */
/* existing catalogue symbol. visible returns 0 / invokes S_STSA_OBJ_4C, _spu_FsetRXXa */


ulong SpuSetTransferStartAddr(ulong addr)

{
  ulong uVar1;
  
  if (addr - 0x1010 < 0x7efe9) {
    DAT_801948f0 = _spu_FsetRXXa(0xffffffff);
    uVar1 = S_STSA_OBJ_4C();
    return uVar1;
  }
  return 0;
}



/* 80133754 */
/* existing catalogue symbol. body: return; */


void S_STSA_OBJ_4C(void)

{
  return;
}



/* 80133768 */
/* existing catalogue symbol. visible returns 0 / invokes S_STM_OBJ_1C */


long SpuSetTransferMode(long mode)

{
  long lVar1;
  
  if ((mode != 0) && (mode == 1)) {
    lVar1 = S_STM_OBJ_1C();
    return lVar1;
  }
  DAT_80194868 = mode;
  DAT_801948f4 = 0;
  return 0;
}



/* 80133784 */
/* existing catalogue symbol. Purpose unresolved */


void S_STM_OBJ_1C(undefined4 param_1)

{
  undefined4 in_v0;
  
  DAT_80194868 = param_1;
  DAT_801948f4 = in_v0;
  return;
}



/* 80133798 */
/* existing catalogue symbol. loop / invokes S_ITC_OBJ_88, S_ITC_OBJ_90, TestEvent */


long SpuIsTransferCompleted(long flag)

{
  bool bVar1;
  long lVar2;
  
  if ((DAT_80194868 != 1) && (DAT_8019490c != 1)) {
    lVar2 = TestEvent(DAT_80194860);
    if (flag == 1) {
      bVar1 = lVar2 == 0;
      lVar2 = 1;
      if (bVar1) {
        do {
          lVar2 = TestEvent(DAT_80194860);
        } while (lVar2 == 0);
        lVar2 = S_ITC_OBJ_88();
        return lVar2;
      }
    }
    else if (lVar2 != 1) {
      return lVar2;
    }
    DAT_8019490c = lVar2;
    return lVar2;
  }
  lVar2 = S_ITC_OBJ_90();
  return lVar2;
}



/* 801337a0 */
/* unresolved. loop / invokes S_ITC_OBJ_88, S_ITC_OBJ_90, TestEvent */


void loader_entry_801337a0(int param_1)

{
  bool bVar1;
  int in_v0;
  long lVar2;
  
  if ((in_v0 != 1) && (DAT_8019490c != 1)) {
    lVar2 = TestEvent(DAT_80194860);
    if (param_1 == 1) {
      bVar1 = lVar2 == 0;
      lVar2 = 1;
      if (bVar1) {
        do {
          lVar2 = TestEvent(DAT_80194860);
        } while (lVar2 == 0);
        S_ITC_OBJ_88();
        return;
      }
    }
    else if (lVar2 != 1) {
      return;
    }
    DAT_8019490c = lVar2;
    return;
  }
  S_ITC_OBJ_90();
  return;
}



/* 80133820 */
/* existing catalogue symbol. body: undefined4 in_v0; DAT_8019490c = in_v0; return; */


void S_ITC_OBJ_88(void)

{
  undefined4 in_v0;
  
  DAT_8019490c = in_v0;
  return;
}



/* 80133828 */
/* existing catalogue symbol. body: return; */


void S_ITC_OBJ_90(void)

{
  return;
}



/* 80133848 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&LAB_000000b0)(); return lVar1; */


long TestEvent(long param_1)

{
  long lVar1;
  
  lVar1 = (*(code *)&LAB_000000b0)();
  return lVar1;
}



/* 80133858 */
/* unresolved. body: DAT_8019490c = (uint)(param_1 != 1); return; */


/* Possible S_IT.OBJ/_spu_setInTransfer */

void loader_entry_80133858(int param_1)

{
  DAT_8019490c = (uint)(param_1 != 1);
  return;
}



/* 80133880 */
/* unresolved. body: return DAT_8019490c != 1; */


/* Possible S_IT.OBJ/_spu_getInTransfer */

bool loader_entry_80133880(void)

{
  return DAT_8019490c != 1;
}



/* 80133898 */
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
    *(ushort *)(DAT_801948d8 + 0x180) = uVar4 & 0x7fff | uVar3;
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
  *(ushort *)(DAT_801948d8 + 0x182) = uVar5 & 0x7fff | uVar4;
S_SCA_OBJ_194:
  if ((bVar2) || ((uVar6 & 0x40) != 0)) {
    *(short *)(DAT_801948d8 + 0x1b0) = (attr->cd).volume.left;
  }
  if ((bVar2) || ((uVar6 & 0x80) != 0)) {
    *(short *)(DAT_801948d8 + 0x1b2) = (attr->cd).volume.right;
  }
  if ((bVar2) || ((uVar6 & 0x400) != 0)) {
    *(short *)(DAT_801948d8 + 0x1b4) = (attr->ext).volume.left;
  }
  if ((bVar2) || ((uVar6 & 0x800) != 0)) {
    *(short *)(DAT_801948d8 + 0x1b6) = (attr->ext).volume.right;
  }
  if ((bVar2) || ((uVar6 & 0x100) != 0)) {
    if ((attr->cd).reverb == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 4;
  }
  if ((bVar2) || ((uVar6 & 0x200) != 0)) {
    if ((attr->cd).mix == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 1;
  }
  if ((bVar2) || ((uVar6 & 0x1000) != 0)) {
    if ((attr->ext).reverb == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 8;
  }
  if ((bVar2) || ((uVar6 & 0x2000) != 0)) {
    if ((attr->ext).mix == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 2;
  }
  return;
}



/* 801338f0 */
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
  *(ushort *)(DAT_801948d8 + 0x180) = uVar1 & 0x7fff | 0x8000;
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
  *(ushort *)(DAT_801948d8 + 0x182) = in_t0 & 0x7fff | uVar1;
S_SCA_OBJ_194:
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 2;
  }
  return;
}



/* 801338f8 */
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
  *(ushort *)(DAT_801948d8 + 0x180) = uVar1 & 0x7fff | 0x9000;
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
  *(ushort *)(DAT_801948d8 + 0x182) = in_t0 & 0x7fff | uVar1;
S_SCA_OBJ_194:
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 2;
  }
  return;
}



/* 80133900 */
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
  *(ushort *)(DAT_801948d8 + 0x180) = uVar1 & 0x7fff | 0xa000;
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
  *(ushort *)(DAT_801948d8 + 0x182) = in_t0 & 0x7fff | uVar1;
S_SCA_OBJ_194:
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 2;
  }
  return;
}



/* 80133908 */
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
  *(ushort *)(DAT_801948d8 + 0x180) = uVar1 & 0x7fff | 0xb000;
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
  *(ushort *)(DAT_801948d8 + 0x182) = in_t0 & 0x7fff | uVar1;
S_SCA_OBJ_194:
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 2;
  }
  return;
}



/* 80133910 */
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
  *(ushort *)(DAT_801948d8 + 0x180) = uVar1 & 0x7fff | 0xc000;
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
  *(ushort *)(DAT_801948d8 + 0x182) = in_t0 & 0x7fff | uVar1;
S_SCA_OBJ_194:
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 2;
  }
  return;
}



/* 80133918 */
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
  *(ushort *)(DAT_801948d8 + 0x180) = uVar1 & 0x7fff | 0xd000;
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
  *(ushort *)(DAT_801948d8 + 0x182) = in_t0 & 0x7fff | uVar1;
S_SCA_OBJ_194:
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 2;
  }
  return;
}



/* 80133920 */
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
  *(ushort *)(DAT_801948d8 + 0x180) = uVar1 & 0x7fff | 0xe000;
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
  *(ushort *)(DAT_801948d8 + 0x182) = in_t0 & 0x7fff | uVar1;
S_SCA_OBJ_194:
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 2;
  }
  return;
}



/* 80133928 */
/* existing catalogue symbol. switch dispatch / invokes S_SCA_OBJ_274, S_SCA_OBJ_2C8, S_SCA_OBJ_31C, S_SCA_OBJ_370 */


/* WARNING: Removing unreachable block (ram,0x80133938) */
/* WARNING: Removing unreachable block (ram,0x8013394c) */
/* WARNING: Removing unreachable block (ram,0x80133954) */
/* WARNING: Removing unreachable block (ram,0x80133958) */

void S_SCA_OBJ_90(int param_1)

{
  ushort uVar1;
  ushort in_t0;
  uint in_t1;
  int in_t2;
  
  *(ushort *)(DAT_801948d8 + 0x180) = *(ushort *)(param_1 + 4) & 0x7fff;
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
  *(ushort *)(DAT_801948d8 + 0x182) = in_t0 & 0x7fff | uVar1;
S_SCA_OBJ_194:
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 2;
  }
  return;
}



/* 80133930 */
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
  *(ushort *)(DAT_801948d8 + 0x180) = param_3 & 0x7fff | (ushort)param_2;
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
  *(ushort *)(DAT_801948d8 + 0x182) = in_t0 & 0x7fff | uVar1;
S_SCA_OBJ_194:
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 2;
  }
  return;
}



/* 801339b0 */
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
  *(ushort *)(DAT_801948d8 + 0x182) = uVar1 & 0x7fff | 0x8000;
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 2;
  }
  return;
}



/* 801339b8 */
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
  *(ushort *)(DAT_801948d8 + 0x182) = uVar1 & 0x7fff | 0x9000;
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 2;
  }
  return;
}



/* 801339c0 */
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
  *(ushort *)(DAT_801948d8 + 0x182) = uVar1 & 0x7fff | 0xa000;
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 2;
  }
  return;
}



/* 801339c8 */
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
  *(ushort *)(DAT_801948d8 + 0x182) = uVar1 & 0x7fff | 0xb000;
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 2;
  }
  return;
}



/* 801339d0 */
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
  *(ushort *)(DAT_801948d8 + 0x182) = uVar1 & 0x7fff | 0xc000;
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 2;
  }
  return;
}



/* 801339d8 */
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
  *(ushort *)(DAT_801948d8 + 0x182) = uVar1 & 0x7fff | 0xd000;
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 2;
  }
  return;
}



/* 801339e0 */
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
  *(ushort *)(DAT_801948d8 + 0x182) = uVar1 & 0x7fff | 0xe000;
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 2;
  }
  return;
}



/* 801339e8 */
/* existing catalogue symbol. invokes S_SCA_OBJ_274, S_SCA_OBJ_2C8, S_SCA_OBJ_31C, S_SCA_OBJ_370 */


/* WARNING: Removing unreachable block (ram,0x801339f8) */
/* WARNING: Removing unreachable block (ram,0x80133a0c) */
/* WARNING: Removing unreachable block (ram,0x80133a14) */
/* WARNING: Removing unreachable block (ram,0x80133a18) */

void S_SCA_OBJ_150(int param_1)

{
  uint in_t1;
  int in_t2;
  
  *(ushort *)(DAT_801948d8 + 0x182) = *(ushort *)(param_1 + 6) & 0x7fff;
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 2;
  }
  return;
}



/* 801339f0 */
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
  *(ushort *)(DAT_801948d8 + 0x182) = uVar1 | (ushort)param_2;
  if ((in_t2 != 0) || ((in_t1 & 0x40) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b0) = *(undefined2 *)(param_1 + 0x10);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x80) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b2) = *(undefined2 *)(param_1 + 0x12);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x400) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b4) = *(undefined2 *)(param_1 + 0x1c);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x800) != 0)) {
    *(undefined2 *)(DAT_801948d8 + 0x1b6) = *(undefined2 *)(param_1 + 0x1e);
  }
  if ((in_t2 != 0) || ((in_t1 & 0x100) != 0)) {
    if (*(int *)(param_1 + 0x14) == 0) {
      S_SCA_OBJ_274();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 4;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x200) != 0)) {
    if (*(int *)(param_1 + 0x18) == 0) {
      S_SCA_OBJ_2C8();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 2;
  }
  return;
}



/* 80133b0c */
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
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 1;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x1000) != 0)) {
    if (*(int *)(param_1 + 0x20) == 0) {
      S_SCA_OBJ_31C();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 2;
  }
  return;
}



/* 80133b60 */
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
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 8;
  }
  if ((in_t2 != 0) || ((in_t1 & 0x2000) != 0)) {
    if (*(int *)(param_1 + 0x24) == 0) {
      S_SCA_OBJ_370();
      return;
    }
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 2;
  }
  return;
}



/* 80133bb4 */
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
    *(ushort *)(DAT_801948d8 + 0x1aa) = *(ushort *)(DAT_801948d8 + 0x1aa) | 2;
  }
  return;
}



/* 80133c08 */
/* existing catalogue symbol. Purpose unresolved */


void S_SCA_OBJ_370(void)

{
  undefined2 in_v0;
  int in_v1;
  
  *(undefined2 *)(in_v1 + 0x1aa) = in_v0;
  return;
}



/* 80133c18 */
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
  puVar11 = &DAT_80194894;
  bVar2 = uVar9 == 0;
  do {
    if ((arg->voice & 1 << (uVar10 & 0x1f)) != 0) {
      if ((bVar2) || ((uVar9 & 0x10) != 0)) {
        *(ushort *)(uVar10 * 0x10 + DAT_801948d8 + 4) = arg->pitch;
      }
      if ((bVar2) || ((uVar9 & 0x40) != 0)) {
        *puVar11 = arg->sample_note;
      }
      if ((bVar2) || ((uVar9 & 0x20) != 0)) {
        uVar3 = _spu_note2pitch(*puVar11 >> 8,*puVar11 & 0xff,arg->note >> 8,arg->note & 0xff);
        *(undefined2 *)(uVar10 * 0x10 + DAT_801948d8 + 4) = uVar3;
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
        *(ushort *)(uVar10 * 0x10 + DAT_801948d8) = uVar5 | uVar6;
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
        *(ushort *)(uVar10 * 0x10 + DAT_801948d8 + 2) = uVar5 | uVar6;
      }
      if ((bVar2) || ((uVar9 & 0x80) != 0)) {
        _spu_FsetRXXa(uVar10 << 3 | 3,arg->addr);
      }
      if ((bVar2) || ((uVar9 & 0x10000) != 0)) {
        _spu_FsetRXXa(uVar10 << 3 | 7,arg->loop_addr);
      }
      if ((bVar2) || ((uVar9 & 0x20000) != 0)) {
        *(ushort *)(uVar10 * 0x10 + DAT_801948d8 + 8) = arg->adsr1;
      }
      if ((bVar2) || ((uVar9 & 0x40000) != 0)) {
        *(ushort *)(uVar10 * 0x10 + DAT_801948d8 + 10) = arg->adsr2;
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
        iVar4 = uVar10 * 0x10 + DAT_801948d8;
        *(ushort *)(iVar4 + 8) = *(ushort *)(iVar4 + 8) & 0xff | (ushort)((uVar7 | uVar8) << 8);
      }
      if ((bVar2) || ((uVar9 & 0x1000) != 0)) {
        uVar7 = (uint)arg->dr;
        if (0xf < uVar7) {
          uVar7 = 0xf;
        }
        iVar4 = uVar10 * 0x10 + DAT_801948d8;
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
        iVar4 = uVar10 * 0x10 + DAT_801948d8;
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
        iVar4 = uVar10 * 0x10 + DAT_801948d8;
        *(ushort *)(iVar4 + 10) = *(ushort *)(iVar4 + 10) & 0xffc0 | uVar6 | uVar5;
      }
      if ((bVar2) || ((uVar9 & 0x8000) != 0)) {
        uVar6 = arg->sl;
        if (0xf < uVar6) {
          uVar6 = 0xf;
        }
        iVar4 = uVar10 * 0x10 + DAT_801948d8;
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



/* 80133d54 */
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
  
code_r0x80133d54:
  uVar4 = 0x8000;
  goto S_SVA_OBJ_170;
  do {
    switch((int)((*(ushort *)(unaff_s0 + 3) - 1) * 0x10000) >> 0x10) {
    case 0:
      goto code_r0x80133d54;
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
        *(ushort *)(unaff_s3 * 2 + DAT_801948d8) = param_2 | uVar4;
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
            *(ushort *)(unaff_s3 * 2 + DAT_801948d8 + 2) = uVar3 | uVar4;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = uVar1;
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



/* 80133d5c */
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
  
code_r0x80133d5c:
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
        *(ushort *)(unaff_s3 * 2 + DAT_801948d8) = param_2 | uVar4;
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
            *(ushort *)(unaff_s3 * 2 + DAT_801948d8 + 2) = uVar3 | uVar4;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = uVar1;
          }
        } while ((unaff_s2 == 0) && ((unaff_s1 & 1) == 0));
        uVar4 = 0;
        param_2 = *(ushort *)(unaff_s0 + 2) & 0x7fff;
      } while ((unaff_s2 == 0) && ((unaff_s1 & 4) == 0));
      break;
    case 1:
      goto code_r0x80133d5c;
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



/* 80133d64 */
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
  
code_r0x80133d64:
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
        *(ushort *)(unaff_s3 * 2 + DAT_801948d8) = param_2 | uVar4;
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
            *(ushort *)(unaff_s3 * 2 + DAT_801948d8 + 2) = uVar3 | uVar4;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = uVar1;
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
      goto code_r0x80133d64;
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



/* 80133d6c */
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
  
code_r0x80133d6c:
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
        *(ushort *)(unaff_s3 * 2 + DAT_801948d8) = param_2 | uVar4;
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
            *(ushort *)(unaff_s3 * 2 + DAT_801948d8 + 2) = uVar3 | uVar4;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = uVar1;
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
      goto code_r0x80133d6c;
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



/* 80133d74 */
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
  
code_r0x80133d74:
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
        *(ushort *)(unaff_s3 * 2 + DAT_801948d8) = param_2 | uVar4;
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
            *(ushort *)(unaff_s3 * 2 + DAT_801948d8 + 2) = uVar3 | uVar4;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = uVar1;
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
      goto code_r0x80133d74;
    case 5:
      uVar4 = 0xd000;
      break;
    case 6:
      uVar4 = 0xe000;
      break;
    }
  } while( true );
}



/* 80133d7c */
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
  
code_r0x80133d7c:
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
        *(ushort *)(unaff_s3 * 2 + DAT_801948d8) = param_2 | uVar4;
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
            *(ushort *)(unaff_s3 * 2 + DAT_801948d8 + 2) = uVar3 | uVar4;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = uVar1;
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
      goto code_r0x80133d7c;
    case 6:
      uVar4 = 0xe000;
      break;
    }
  } while( true );
}



/* 80133d84 */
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
  
code_r0x80133d84:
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
        *(ushort *)(unaff_s3 * 2 + DAT_801948d8) = param_2 | uVar4;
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
            *(ushort *)(unaff_s3 * 2 + DAT_801948d8 + 2) = uVar3 | uVar4;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = uVar1;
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
      goto code_r0x80133d84;
    }
  } while( true );
}



/* 80133d88 */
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
    *(ushort *)(unaff_s3 * 2 + DAT_801948d8) = param_2 | (ushort)param_1;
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
        *(ushort *)(unaff_s3 * 2 + DAT_801948d8 + 2) = uVar3 | uVar4;
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
        _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
        _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
        *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
        *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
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
        iVar2 = unaff_s3 * 2 + DAT_801948d8;
        *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
        uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
        if (0xf < uVar5) {
          uVar5 = 0xf;
        }
        iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
        iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
        iVar2 = unaff_s3 * 2 + DAT_801948d8;
        *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
        uVar4 = *(ushort *)(unaff_s0 + 0xe);
        if (0xf < uVar4) {
          uVar4 = 0xf;
        }
        iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
        *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = *(undefined2 *)(unaff_s0 + 5);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
        *unaff_s5 = *(ushort *)(unaff_s0 + 6);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
        uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
        *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = uVar1;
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



/* 80133db8 */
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
    *(ushort *)(unaff_s3 * 2 + DAT_801948d8) = param_2 | param_1;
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
        *(ushort *)(unaff_s3 * 2 + DAT_801948d8 + 2) = uVar3 | uVar4;
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
        _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
        _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
        *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
        *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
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
        iVar2 = unaff_s3 * 2 + DAT_801948d8;
        *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
        uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
        if (0xf < uVar5) {
          uVar5 = 0xf;
        }
        iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
        iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
        iVar2 = unaff_s3 * 2 + DAT_801948d8;
        *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
        uVar4 = *(ushort *)(unaff_s0 + 0xe);
        if (0xf < uVar4) {
          uVar4 = 0xf;
        }
        iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
        *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = *(undefined2 *)(unaff_s0 + 5);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
        *unaff_s5 = *(ushort *)(unaff_s0 + 6);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
        uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
        *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = uVar1;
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



/* 80133e34 */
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
  
code_r0x80133e34:
  uVar4 = 0x8000;
  goto S_SVA_OBJ_250;
  do {
    switch((int)((*(ushort *)((int)unaff_s0 + 0xe) - 1) * 0x10000) >> 0x10) {
    case 0:
      goto code_r0x80133e34;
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
        *(ushort *)(unaff_s3 * 2 + DAT_801948d8 + 2) = param_2 | uVar4;
        do {
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = uVar1;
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
            *(ushort *)(unaff_s4 * 0x10 + DAT_801948d8) = uVar3 | uVar4;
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



/* 80133e3c */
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
  
code_r0x80133e3c:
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
        *(ushort *)(unaff_s3 * 2 + DAT_801948d8 + 2) = param_2 | uVar4;
        do {
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = uVar1;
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
            *(ushort *)(unaff_s4 * 0x10 + DAT_801948d8) = uVar3 | uVar4;
          }
        } while ((unaff_s2 == 0) && ((unaff_s1 & 2) == 0));
        uVar4 = 0;
        param_2 = *(ushort *)((int)unaff_s0 + 10) & 0x7fff;
      } while ((unaff_s2 == 0) && ((unaff_s1 & 8) == 0));
      break;
    case 1:
      goto code_r0x80133e3c;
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



/* 80133e44 */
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
  
code_r0x80133e44:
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
        *(ushort *)(unaff_s3 * 2 + DAT_801948d8 + 2) = param_2 | uVar4;
        do {
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = uVar1;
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
            *(ushort *)(unaff_s4 * 0x10 + DAT_801948d8) = uVar3 | uVar4;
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
      goto code_r0x80133e44;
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



/* 80133e4c */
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
  
code_r0x80133e4c:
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
        *(ushort *)(unaff_s3 * 2 + DAT_801948d8 + 2) = param_2 | uVar4;
        do {
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = uVar1;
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
            *(ushort *)(unaff_s4 * 0x10 + DAT_801948d8) = uVar3 | uVar4;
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
      goto code_r0x80133e4c;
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



/* 80133e54 */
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
  
code_r0x80133e54:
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
        *(ushort *)(unaff_s3 * 2 + DAT_801948d8 + 2) = param_2 | uVar4;
        do {
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = uVar1;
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
            *(ushort *)(unaff_s4 * 0x10 + DAT_801948d8) = uVar3 | uVar4;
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
      goto code_r0x80133e54;
    case 5:
      uVar4 = 0xd000;
      break;
    case 6:
      uVar4 = 0xe000;
      break;
    }
  } while( true );
}



/* 80133e5c */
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
  
code_r0x80133e5c:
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
        *(ushort *)(unaff_s3 * 2 + DAT_801948d8 + 2) = param_2 | uVar4;
        do {
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = uVar1;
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
            *(ushort *)(unaff_s4 * 0x10 + DAT_801948d8) = uVar3 | uVar4;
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
      goto code_r0x80133e5c;
    case 6:
      uVar4 = 0xe000;
      break;
    }
  } while( true );
}



/* 80133e64 */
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
  
code_r0x80133e64:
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
        *(ushort *)(unaff_s3 * 2 + DAT_801948d8 + 2) = param_2 | uVar4;
        do {
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
            _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a)
            ;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
            *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
            uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
            if (0xf < uVar5) {
              uVar5 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
            *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
            uVar4 = *(ushort *)(unaff_s0 + 0xe);
            if (0xf < uVar4) {
              uVar4 = 0xf;
            }
            iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = *(undefined2 *)(unaff_s0 + 5);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
            *unaff_s5 = *(ushort *)(unaff_s0 + 6);
          }
          if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
            uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                    *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                    *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
            *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = uVar1;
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
            *(ushort *)(unaff_s4 * 0x10 + DAT_801948d8) = uVar3 | uVar4;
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
      goto code_r0x80133e64;
    }
  } while( true );
}



/* 80133e68 */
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
    *(ushort *)(unaff_s3 * 2 + DAT_801948d8 + 2) = param_2 | (ushort)param_1;
    do {
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
        _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
        _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
        *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
        *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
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
        iVar2 = unaff_s3 * 2 + DAT_801948d8;
        *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
        uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
        if (0xf < uVar5) {
          uVar5 = 0xf;
        }
        iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
        iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
        iVar2 = unaff_s3 * 2 + DAT_801948d8;
        *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
        uVar4 = *(ushort *)(unaff_s0 + 0xe);
        if (0xf < uVar4) {
          uVar4 = 0xf;
        }
        iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
        *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = *(undefined2 *)(unaff_s0 + 5);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
        *unaff_s5 = *(ushort *)(unaff_s0 + 6);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
        uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
        *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = uVar1;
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
        *(ushort *)(unaff_s4 * 0x10 + DAT_801948d8) = uVar3 | uVar4;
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



/* 80133e98 */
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
    *(ushort *)(unaff_s3 * 2 + DAT_801948d8 + 2) = param_2 | param_1;
    do {
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
        _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
        _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
        *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 8) = *(undefined2 *)((int)unaff_s0 + 0x3a);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
        *(undefined2 *)(unaff_s3 * 2 + DAT_801948d8 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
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
        iVar2 = unaff_s3 * 2 + DAT_801948d8;
        *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
        uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
        if (0xf < uVar5) {
          uVar5 = 0xf;
        }
        iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
        iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
        iVar2 = unaff_s3 * 2 + DAT_801948d8;
        *(ushort *)(iVar2 + 10) = *(ushort *)(iVar2 + 10) & 0xffc0 | uVar4 | uVar3;
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x8000) != 0)) {
        uVar4 = *(ushort *)(unaff_s0 + 0xe);
        if (0xf < uVar4) {
          uVar4 = 0xf;
        }
        iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
        *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = *(undefined2 *)(unaff_s0 + 5);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x40) != 0)) {
        *unaff_s5 = *(ushort *)(unaff_s0 + 6);
      }
      if ((unaff_s2 != 0) || ((unaff_s1 & 0x20) != 0)) {
        uVar1 = _spu_note2pitch(*unaff_s5 >> 8,*unaff_s5 & 0xff,
                                *(ushort *)((int)unaff_s0 + 0x16) >> 8,
                                *(ushort *)((int)unaff_s0 + 0x16) & 0xff);
        *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 4) = uVar1;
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
        *(ushort *)(unaff_s4 * 0x10 + DAT_801948d8) = uVar3 | uVar4;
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


