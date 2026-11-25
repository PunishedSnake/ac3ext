/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800d8094 */
/* upstream candidate. body: *param_1 = *(undefined2 *)(DAT_800dda58 + 0x20); *param_2 = *(undefined2 *)(DAT_800dda58 + 0x22); return; */


void overlay_1_o1_text_origin_get_800d8094(undefined2 *param_1,undefined2 *param_2)

{
  *param_1 = *(undefined2 *)(DAT_800dda58 + 0x20);
  *param_2 = *(undefined2 *)(DAT_800dda58 + 0x22);
  return;
}



/* 800d80c0 */
/* upstream candidate. loop */


void overlay_1_t1_prims_setup_800d80c0(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  int iVar6;
  
  DAT_800dda58 = func_0x80027410(0x4c);
  iVar6 = 0;
  do {
    uVar2 = func_0x80027410(40000);
    *(undefined4 *)(DAT_800dda58 + iVar6 * 4) = uVar2;
    uVar2 = func_0x80027410(4);
    iVar3 = DAT_800dda58;
    puVar5 = (undefined4 *)(DAT_800dda58 + iVar6 * 4);
    uVar4 = *puVar5;
    puVar5[5] = uVar2;
    *(undefined *)(iVar3 + 0x40) = 0;
    iVar1 = DAT_800dda58;
    *(undefined4 *)(iVar3 + 8) = uVar4;
    *(undefined *)(iVar1 + 0x41) = 0;
    overlay_1_t1_prim_mode_800d7d08(4);
    iVar3 = 0;
    do {
      *(undefined *)(*(int *)(DAT_800dda58 + 8) + 3) = 9;
                    /* Probable PsyQ macro: setPolyFT4() */
      *(undefined *)(*(int *)(DAT_800dda58 + 8) + 7) = 0x2c;
      iVar3 = iVar3 + 1;
      *(int *)(DAT_800dda58 + 8) = *(int *)(DAT_800dda58 + 8) + 0x28;
      iVar1 = DAT_800dda58;
    } while (iVar3 < 1000);
    iVar6 = iVar6 + 1;
  } while (iVar6 < 2);
  *(undefined4 *)(DAT_800dda58 + 0x10) = 0;
  *(undefined *)(iVar1 + 0x43) = 0;
  overlay_1_entry_800d7c40(10,200);
  overlay_1_entry_800d7c60(0x80,0x80,0x80);
  return;
}



/* 800d81f0 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800d81f0(uint *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = DAT_800dda58;
  iVar1 = _DAT_800bce60;
  *(undefined4 *)(DAT_800dda58 + 8) =
       *(undefined4 *)(DAT_800dda58 + *(int *)(_DAT_800bce60 + 4) * 4);
  uVar3 = *(undefined4 *)(iVar2 + *(int *)(iVar1 + 4) * 4 + 0x14);
  *(undefined4 *)(iVar2 + 0x1c) = uVar3;
  func_0x800a8680(uVar3,1);
  iVar1 = DAT_800dda58;
  **(uint **)(DAT_800dda58 + 0x1c) =
       **(uint **)(DAT_800dda58 + 0x1c) & 0xff000000 | *param_1 & 0xffffff;
                    /* Probable PsyQ macro: addPrim(). */
  *param_1 = *param_1 & 0xff000000 | *(uint *)(iVar1 + 0x1c) & 0xffffff;
  return;
}



/* 800d82a4 */
/* unresolved. visible returns 0 / invokes trap */


int overlay_1_entry_800d82a4(int param_1)

{
  undefined2 uVar1;
  byte bVar2;
  short sVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  char cVar7;
  int iVar8;
  char cVar9;
  int iVar10;
  uint uVar11;
  int iVar12;
  
  iVar5 = (int)*(short *)(DAT_800dda58 + 0x2c);
  uVar11 = param_1 - (uint)*(byte *)(DAT_800dda58 + 0x3a);
  uVar4 = uVar11 & 0xff;
  if (iVar5 == 0) {
    trap(0x1c00);
  }
  if ((iVar5 == -1) && (uVar4 == 0x80000000)) {
    trap(0x1800);
  }
  iVar8 = (int)*(short *)(DAT_800dda58 + 0x30);
  iVar10 = iVar8;
  if (iVar8 < 0) {
    iVar10 = iVar8 + 0x3f;
  }
  cVar9 = (char)((int)uVar4 % iVar5) * *(char *)(DAT_800dda58 + 0x38) +
          (char)((iVar8 + (iVar10 >> 6) * -0x40) * 0x10000 >> 0xe);
  cVar7 = *(char *)(DAT_800dda58 + 0x39);
  uVar1 = *(undefined2 *)(DAT_800dda58 + 0x32);
  *(char *)(*(int *)(DAT_800dda58 + 8) + 0xc) = cVar9;
  cVar7 = (char)((int)uVar4 / iVar5) * cVar7 + (char)uVar1;
  *(char *)(*(int *)(DAT_800dda58 + 8) + 0xd) = cVar7;
  *(char *)(*(int *)(DAT_800dda58 + 8) + 0x14) = *(char *)(DAT_800dda58 + 0x38) + cVar9 + -1;
  *(char *)(*(int *)(DAT_800dda58 + 8) + 0x15) = cVar7;
  *(char *)(*(int *)(DAT_800dda58 + 8) + 0x1c) = cVar9;
  *(char *)(*(int *)(DAT_800dda58 + 8) + 0x1d) = *(char *)(DAT_800dda58 + 0x39) + cVar7 + -1;
  *(char *)(*(int *)(DAT_800dda58 + 8) + 0x24) = *(char *)(DAT_800dda58 + 0x38) + cVar9 + -1;
  *(char *)(*(int *)(DAT_800dda58 + 8) + 0x25) = *(char *)(DAT_800dda58 + 0x39) + cVar7 + -1;
  if (*(char *)(DAT_800dda58 + 0x40) == '\0') {
    iVar5 = *(int *)(DAT_800dda58 + 8);
    bVar2 = *(byte *)(iVar5 + 7) & 0xfd;
  }
  else {
    iVar5 = *(int *)(DAT_800dda58 + 8);
    bVar2 = *(byte *)(iVar5 + 7) | 2;
  }
  *(byte *)(iVar5 + 7) = bVar2;
  *(undefined *)(*(int *)(DAT_800dda58 + 8) + 4) = *(undefined *)(DAT_800dda58 + 0xc);
  *(undefined *)(*(int *)(DAT_800dda58 + 8) + 5) = *(undefined *)(DAT_800dda58 + 0xd);
  *(undefined *)(*(int *)(DAT_800dda58 + 8) + 6) = *(undefined *)(DAT_800dda58 + 0xe);
  iVar5 = DAT_800dda58;
  *(ushort *)(*(int *)(DAT_800dda58 + 8) + 0x16) =
       (ushort)((*(byte *)(DAT_800dda58 + 0x41) & 3) << 5) |
       (short)(*(ushort *)(DAT_800dda58 + 0x32) & 0x100) >> 4 |
       (ushort)((*(ushort *)(DAT_800dda58 + 0x30) & 0x3ff) >> 6) |
       (ushort)((*(ushort *)(DAT_800dda58 + 0x32) & 0x200) << 2);
  *(undefined2 *)(*(int *)(iVar5 + 8) + 0xe) = *(undefined2 *)(iVar5 + 0x2a);
  if (*(char *)(iVar5 + 0x43) == '\x01') {
    if (*(short *)(iVar5 + 0x48) < *(short *)(iVar5 + 0x44)) {
      return 0;
    }
    if (*(short *)(iVar5 + 0x48) < *(short *)(iVar5 + 0x46)) {
      *(undefined2 *)(*(int *)(iVar5 + 8) + 8) = *(undefined2 *)(iVar5 + 0x20);
      iVar8 = ((int)((uint)*(byte *)(iVar5 + 0x39) * (int)*(short *)(iVar5 + 0x2e)) / 2) *
              ((int)*(short *)(iVar5 + 0x46) - (int)*(short *)(iVar5 + 0x48));
      iVar10 = (int)*(short *)(iVar5 + 0x46) - (int)*(short *)(iVar5 + 0x44);
      if (iVar10 == 0) {
        trap(0x1c00);
      }
      if ((iVar10 == -1) && (iVar8 == -0x80000000)) {
        trap(0x1800);
      }
      *(short *)(*(int *)(iVar5 + 8) + 10) = *(short *)(iVar5 + 0x22) + (short)(iVar8 / iVar10);
      *(ushort *)(*(int *)(iVar5 + 8) + 0x10) =
           *(short *)(iVar5 + 0x20) + (*(byte *)(iVar5 + 0x38) - 1);
      iVar8 = ((int)((uint)*(byte *)(iVar5 + 0x39) * (int)*(short *)(iVar5 + 0x2e)) / 2) *
              ((int)*(short *)(iVar5 + 0x46) - (int)*(short *)(iVar5 + 0x48));
      iVar10 = (int)*(short *)(iVar5 + 0x46) - (int)*(short *)(iVar5 + 0x44);
      if (iVar10 == 0) {
        trap(0x1c00);
      }
      if ((iVar10 == -1) && (iVar8 == -0x80000000)) {
        trap(0x1800);
      }
      *(short *)(*(int *)(iVar5 + 8) + 0x12) = *(short *)(iVar5 + 0x22) + (short)(iVar8 / iVar10);
      *(undefined2 *)(*(int *)(iVar5 + 8) + 0x18) = *(undefined2 *)(iVar5 + 0x20);
      iVar8 = ((int)((uint)*(byte *)(iVar5 + 0x39) * (int)*(short *)(iVar5 + 0x2e)) / 2) *
              ((int)*(short *)(iVar5 + 0x46) - (int)*(short *)(iVar5 + 0x48));
      iVar10 = (int)*(short *)(iVar5 + 0x46) - (int)*(short *)(iVar5 + 0x44);
      if (iVar10 == 0) {
        trap(0x1c00);
      }
      if ((iVar10 == -1) && (iVar8 == -0x80000000)) {
        trap(0x1800);
      }
      iVar12 = (*(byte *)(iVar5 + 0x39) - 1) * (int)*(short *)(iVar5 + 0x2e) *
               ((int)*(short *)(iVar5 + 0x48) - (int)*(short *)(iVar5 + 0x44));
      if (iVar10 == 0) {
        trap(0x1c00);
      }
      if ((iVar10 == -1) && (iVar12 == -0x80000000)) {
        trap(0x1800);
      }
      *(short *)(*(int *)(iVar5 + 8) + 0x1a) =
           *(short *)(iVar5 + 0x22) + (short)(iVar8 / iVar10) + (short)(iVar12 / iVar10);
      *(ushort *)(*(int *)(iVar5 + 8) + 0x20) =
           *(short *)(iVar5 + 0x20) + (*(byte *)(iVar5 + 0x38) - 1);
      iVar8 = ((int)((uint)*(byte *)(iVar5 + 0x39) * (int)*(short *)(iVar5 + 0x2e)) / 2) *
              ((int)*(short *)(iVar5 + 0x46) - (int)*(short *)(iVar5 + 0x48));
      iVar10 = (int)*(short *)(iVar5 + 0x46) - (int)*(short *)(iVar5 + 0x44);
      if (iVar10 == 0) {
        trap(0x1c00);
      }
      if ((iVar10 == -1) && (iVar8 == -0x80000000)) {
        trap(0x1800);
      }
      iVar12 = (*(byte *)(iVar5 + 0x39) - 1) * (int)*(short *)(iVar5 + 0x2e) *
               ((int)*(short *)(iVar5 + 0x48) - (int)*(short *)(iVar5 + 0x44));
      if (iVar10 == 0) {
        trap(0x1c00);
      }
      if ((iVar10 == -1) && (iVar12 == -0x80000000)) {
        trap(0x1800);
      }
      iVar6 = *(int *)(iVar5 + 8);
      sVar3 = *(short *)(iVar5 + 0x22) + (short)(iVar8 / iVar10) + (short)(iVar12 / iVar10);
      goto LAB_800d88c8;
    }
  }
  *(undefined2 *)(*(int *)(iVar5 + 8) + 8) = *(undefined2 *)(iVar5 + 0x20);
  *(undefined2 *)(*(int *)(iVar5 + 8) + 10) = *(undefined2 *)(iVar5 + 0x22);
  *(ushort *)(*(int *)(iVar5 + 8) + 0x10) = *(short *)(iVar5 + 0x20) + (*(byte *)(iVar5 + 0x38) - 1)
  ;
  *(undefined2 *)(*(int *)(iVar5 + 8) + 0x12) = *(undefined2 *)(iVar5 + 0x22);
  *(undefined2 *)(*(int *)(iVar5 + 8) + 0x18) = *(undefined2 *)(iVar5 + 0x20);
  *(ushort *)(*(int *)(iVar5 + 8) + 0x1a) =
       *(short *)(iVar5 + 0x22) + (*(byte *)(iVar5 + 0x39) - 1) * *(short *)(iVar5 + 0x2e);
  *(ushort *)(*(int *)(iVar5 + 8) + 0x20) = *(short *)(iVar5 + 0x20) + (*(byte *)(iVar5 + 0x38) - 1)
  ;
  iVar6 = *(int *)(iVar5 + 8);
  sVar3 = *(short *)(iVar5 + 0x22) + (*(byte *)(iVar5 + 0x39) - 1) * *(short *)(iVar5 + 0x2e);
LAB_800d88c8:
  *(short *)(iVar6 + 0x22) = sVar3;
  iVar5 = DAT_800dda58;
                    /* Probable PsyQ macro: addPrim(). */
  **(uint **)(DAT_800dda58 + 8) =
       **(uint **)(DAT_800dda58 + 8) & 0xff000000 | **(uint **)(DAT_800dda58 + 0x1c) & 0xffffff;
  **(uint **)(iVar5 + 0x1c) =
       **(uint **)(iVar5 + 0x1c) & 0xff000000 | *(uint *)(iVar5 + 8) & 0xffffff;
  if (*(char *)(iVar5 + 0x3b) == '\0') {
    bVar2 = *(byte *)(iVar5 + 0x38);
  }
  else {
    bVar2 = *(byte *)(*(int *)(iVar5 + 0x3c) + (uVar11 & 0xff));
  }
  *(ushort *)(iVar5 + 0x20) = *(short *)(iVar5 + 0x20) + (ushort)bVar2;
  iVar5 = *(int *)(DAT_800dda58 + 8) + 0x28;
  *(int *)(DAT_800dda58 + 8) = iVar5;
  return iVar5;
}



/* 800d8980 */
/* upstream candidate. loop */


void overlay_1_t1_text_800d8980(char *param_1)

{
  byte *pbVar1;
  short *psVar2;
  short *psVar3;
  char cVar4;
  byte bVar5;
  int iVar6;
  char *pcVar7;
  int iVar8;
  
  iVar8 = 0;
  pcVar7 = param_1;
  if (0 < *(int *)(DAT_800dda58 + 0x10)) {
    do {
      iVar6 = DAT_800dda58;
      cVar4 = *pcVar7;
      if (cVar4 == '\n') {
        pbVar1 = (byte *)(DAT_800dda58 + 0x39);
        psVar2 = (short *)(DAT_800dda58 + 0x2e);
        psVar3 = (short *)(DAT_800dda58 + 0x22);
        *(undefined2 *)(DAT_800dda58 + 0x20) = *(undefined2 *)(DAT_800dda58 + 0x24);
        *(ushort *)(iVar6 + 0x22) = *psVar3 + (ushort)*pbVar1 * *psVar2;
      }
      else if (cVar4 == '\t') {
        *(undefined2 *)(DAT_800dda58 + 0x20) = *(undefined2 *)(DAT_800dda58 + 0x24);
      }
      else if (cVar4 == ' ') {
        if (*(char *)(DAT_800dda58 + 0x3b) == '\0') {
          bVar5 = *(byte *)(DAT_800dda58 + 0x38);
        }
        else {
          bVar5 = *(byte *)(DAT_800dda58 + 0x42);
        }
        *(ushort *)(DAT_800dda58 + 0x20) = *(short *)(DAT_800dda58 + 0x20) + (ushort)bVar5;
      }
      else {
        overlay_1_entry_800d82a4(*pcVar7);
      }
      iVar8 = iVar8 + 1;
      pcVar7 = param_1 + iVar8;
    } while (iVar8 < *(int *)(DAT_800dda58 + 0x10));
  }
  return;
}



/* 800d8aa0 */
/* upstream candidate. Purpose unresolved */


void overlay_1_t1_printf_800d8aa0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined4 local_res4;
  undefined4 local_res8;
  undefined4 local_resc;
  undefined auStack_208 [512];
  
  local_res4 = param_2;
  local_res8 = param_3;
  local_resc = param_4;
  uVar1 = func_0x8002877c(auStack_208,param_1,&local_res4);
  *(undefined4 *)(DAT_800dda58 + 0x10) = uVar1;
  overlay_1_t1_text_800d8980(auStack_208);
  return;
}



/* 800d8ab0 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d8ab0(undefined4 param_1)

{
  undefined4 uVar1;
  undefined auStackX_4 [12];
  undefined auStack_208 [512];
  
  uVar1 = func_0x8002877c(auStack_208,param_1,auStackX_4);
  *(undefined4 *)(DAT_800dda58 + 0x10) = uVar1;
  overlay_1_t1_text_800d8980(auStack_208);
  return;
}



/* 800d8af0 */
/* upstream candidate. Purpose unresolved */


undefined4
overlay_1_o1_resource_read_800d8af0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined auStack_68 [80];
  
  func_0x800adea8(auStack_68,param_1);
  iVar1 = func_0x800adef8(param_1);
  func_0x800adea8(auStack_68 + iVar1,param_2);
  uVar2 = func_0x80027410(param_3);
  iVar1 = func_0x800af3d8(auStack_68,1);
  if (iVar1 == -1) {
    *param_4 = 0xffffffff;
    uVar2 = 0;
  }
  else {
    uVar3 = func_0x800af3f8(iVar1,uVar2,param_3);
    *param_4 = uVar3;
  }
  func_0x800af418(iVar1);
  return uVar2;
}



/* 800d8ba8 */
/* unresolved. visible returns 1 */


undefined4 overlay_1_entry_800d8ba8(int *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  
  piVar1 = (int *)func_0x80027410(0x30000);
  iVar3 = *param_1;
  if (iVar3 == 0x1a7a6c55) {
    func_0x800afd08(param_1,piVar1);
    iVar3 = *piVar1;
    param_1 = piVar1;
  }
  uVar2 = func_0x80027338(param_1,iVar3);
  func_0x8002722c(uVar2);
  func_0x800a8194(0);
  func_0x80027538(piVar1);
  return 1;
}



/* 800d8c30 */
/* upstream candidate. loop */


void overlay_1_o1_texture_directory_upload_800d8c30(int *param_1)

{
  int *piVar1;
  int **ppiVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  
  iVar5 = *param_1;
  piVar1 = (int *)func_0x80027410(0x10000);
  iVar4 = 0;
  ppiVar2 = (int **)func_0x80027338(param_1,*param_1);
  if (0 < iVar5) {
    do {
      piVar3 = *ppiVar2;
      if (*piVar3 == 0x1a7a6c55) {
        func_0x800afd08(piVar3,piVar1);
        piVar3 = piVar1;
      }
      ppiVar2 = ppiVar2 + 1;
      func_0x800271a0(piVar3);
      func_0x800a8194(0);
      iVar4 = iVar4 + 1;
    } while (iVar4 < iVar5);
  }
  func_0x80027538(piVar1);
  return;
}



/* 800d8cec */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d8cec(int *param_1)

{
  int *piVar1;
  
  piVar1 = (int *)func_0x80027410(0x10000);
  if (*param_1 == 0x1a7a6c55) {
    func_0x800afd08(param_1,piVar1);
    param_1 = piVar1;
  }
  func_0x800271a0(param_1);
  func_0x800a8194(0);
  func_0x80027538(piVar1);
  return;
}



/* 800d8d64 */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_texture_upload_at_800d8d64(int *param_1,short param_2,short param_3,short param_4,short param_5)

{
  int *piVar1;
  
  piVar1 = (int *)func_0x80027410(0x10000);
  if (*param_1 == 0x1a7a6c55) {
    func_0x800afd08(param_1,piVar1);
    param_1 = piVar1;
  }
  func_0x80027084(param_1,(int)param_2,(int)param_3,(int)param_4,(int)param_5);
  func_0x800a8194(0);
  func_0x80027538(piVar1);
  return;
}



/* 800d8e38 */
/* upstream candidate. loop */


void overlay_1_o1_texture_palette_upload_800d8e38(int *param_1,int *param_2,undefined4 *param_3)

{
  int *piVar1;
  int *piVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  
  local_20 = 0x1b0;
  local_1e = 0x38;
  local_1c = 0x10;
  local_1a = 8;
  piVar2 = (int *)func_0x80027410(0x10000);
  if (*param_1 == 0x1a7a6c55) {
    func_0x800afd08(param_1,piVar2);
    param_1 = piVar2;
  }
  func_0x800271a0(param_1);
  iVar4 = 0;
  puVar3 = param_3;
  do {
    piVar1 = param_1 + 5;
    param_1 = param_1 + 1;
    iVar4 = iVar4 + 1;
    *param_2 = *piVar1;
    *puVar3 = 0xce73ce73;
    puVar3 = puVar3 + 1;
    param_2 = param_2 + 1;
  } while (iVar4 < 8);
  func_0x800a8440(&local_20,param_3);
  func_0x800a8194(0);
  func_0x80027538(piVar2);
  return;
}



/* 800d8f34 */
/* upstream candidate. body: return; */


void overlay_1_o1_empty_8f34_800d8f34(void)

{
  return;
}



/* 800d8f3c */
/* upstream candidate. Purpose unresolved */


uint * overlay_1_o1_draw_mode_packet_800d8f3c(undefined *param_1,uint *param_2,uint *param_3)

{
  func_0x800ac7f8(param_2,*param_1,param_1[1],
                  ((byte)param_1[2] & 3) << 7 | ((byte)param_1[3] & 3) << 5 |
                  (int)((short)(*(ushort *)(param_1 + 6) & 0x100) >> 4) |
                  (*(ushort *)(param_1 + 4) & 0x3ff) >> 6 |
                  (int)(short)(*(ushort *)(param_1 + 6) & 0x200) << 2,0);
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *param_3 & 0xffffff;
  *param_3 = *param_3 & 0xff000000 | (uint)param_2 & 0xffffff;
  return param_2 + 3;
}



/* 800d9024 */
/* unresolved. Purpose unresolved */


uint * overlay_1_entry_800d9024(undefined2 *param_1,uint *param_2,uint *param_3)

{
  undefined uVar1;
  
  *(undefined *)((int)param_2 + 3) = 3;
                    /* Probable PsyQ macro: setLineF2() */
  *(undefined *)((int)param_2 + 7) = 0x40;
  if (*(char *)((int)param_1 + 0xb) == '\0') {
    uVar1 = 0x40;
  }
  else {
    uVar1 = 0x42;
  }
  *(undefined *)((int)param_2 + 7) = uVar1;
  *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 4);
  *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 9);
  *(undefined *)((int)param_2 + 6) = *(undefined *)(param_1 + 5);
  *(undefined2 *)(param_2 + 2) = *param_1;
  *(undefined2 *)((int)param_2 + 10) = param_1[1];
  *(undefined2 *)(param_2 + 3) = param_1[2];
  *(undefined2 *)((int)param_2 + 0xe) = param_1[3];
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *param_3 & 0xffffff;
  *param_3 = *param_3 & 0xff000000 | (uint)param_2 & 0xffffff;
  return param_2 + 4;
}



/* 800d90e8 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d90e8(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  uVar1 = overlay_1_entry_800d9024();
  *(short *)(param_1 + 2) = *(short *)(param_1 + 2) + 1;
  *(short *)(param_1 + 6) = *(short *)(param_1 + 6) + 1;
  overlay_1_entry_800d9024(param_1,uVar1,param_3);
  return;
}



/* 800d9140 */
/* upstream candidate. Purpose unresolved */


uint * overlay_1_o1_polyline3_800d9140(undefined2 *param_1,uint *param_2,uint *param_3)

{
  byte bVar1;
  
  *(undefined *)((int)param_2 + 3) = 5;
                    /* Probable PsyQ macro: setLineF3() */
  *(undefined *)((int)param_2 + 7) = 0x48;
  param_2[5] = 0x55555555;
  if (*(char *)((int)param_1 + 0xf) == '\0') {
    bVar1 = *(byte *)((int)param_2 + 7) & 0xfd;
  }
  else {
    bVar1 = *(byte *)((int)param_2 + 7) | 2;
  }
  *(byte *)((int)param_2 + 7) = bVar1;
  *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 6);
  *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 0xd);
  *(undefined *)((int)param_2 + 6) = *(undefined *)(param_1 + 7);
  *(undefined2 *)(param_2 + 2) = *param_1;
  *(undefined2 *)((int)param_2 + 10) = param_1[1];
  *(undefined2 *)(param_2 + 3) = param_1[2];
  *(undefined2 *)((int)param_2 + 0xe) = param_1[3];
  *(undefined2 *)(param_2 + 4) = param_1[4];
  *(undefined2 *)((int)param_2 + 0x12) = param_1[5];
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *param_3 & 0xffffff;
  *param_3 = *param_3 & 0xff000000 | (uint)param_2 & 0xffffff;
  return param_2 + 6;
}



/* 800d9230 */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_double_polyline3_800d9230(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  uVar1 = overlay_1_o1_polyline3_800d9140();
  *(short *)(param_1 + 2) = *(short *)(param_1 + 2) + 1;
  *(short *)(param_1 + 10) = *(short *)(param_1 + 10) + 1;
  *(short *)(param_1 + 6) = *(short *)(param_1 + 6) + 1;
  overlay_1_o1_polyline3_800d9140(param_1,uVar1,param_3);
  return;
}



/* 800d9294 */
/* upstream candidate. Purpose unresolved */


uint * overlay_1_o1_polyline4_800d9294(undefined2 *param_1,uint *param_2,uint *param_3)

{
  byte bVar1;
  
  *(undefined *)((int)param_2 + 3) = 6;
                    /* Probable PsyQ macro: setLineF4() */
  *(undefined *)((int)param_2 + 7) = 0x4c;
  param_2[6] = 0x55555555;
  if (*(char *)((int)param_1 + 0x13) == '\0') {
    bVar1 = *(byte *)((int)param_2 + 7) & 0xfd;
  }
  else {
    bVar1 = *(byte *)((int)param_2 + 7) | 2;
  }
  *(byte *)((int)param_2 + 7) = bVar1;
  *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 8);
  *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 0x11);
  *(undefined *)((int)param_2 + 6) = *(undefined *)(param_1 + 9);
  *(undefined2 *)(param_2 + 2) = *param_1;
  *(undefined2 *)((int)param_2 + 10) = param_1[1];
  *(undefined2 *)(param_2 + 3) = param_1[2];
  *(undefined2 *)((int)param_2 + 0xe) = param_1[3];
  *(undefined2 *)(param_2 + 4) = param_1[4];
  *(undefined2 *)((int)param_2 + 0x12) = param_1[5];
  *(undefined2 *)(param_2 + 5) = param_1[6];
  *(undefined2 *)((int)param_2 + 0x16) = param_1[7];
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *param_3 & 0xffffff;
  *param_3 = *param_3 & 0xff000000 | (uint)param_2 & 0xffffff;
  return param_2 + 7;
}



/* 800d939c */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_double_polyline4_800d939c(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  uVar1 = overlay_1_o1_polyline4_800d9294();
  *(short *)(param_1 + 2) = *(short *)(param_1 + 2) + 1;
  *(short *)(param_1 + 10) = *(short *)(param_1 + 10) + 1;
  *(short *)(param_1 + 6) = *(short *)(param_1 + 6) + 1;
  overlay_1_o1_polyline4_800d9294(param_1,uVar1,param_3);
  return;
}



/* 800d9400 */
/* unresolved. Purpose unresolved */


uint * overlay_1_entry_800d9400(undefined2 *param_1,uint *param_2,uint *param_3)

{
  undefined uVar1;
  
  *(undefined *)((int)param_2 + 3) = 3;
                    /* Probable PsyQ macro: setTile() */
  *(undefined *)((int)param_2 + 7) = 0x60;
  if (*(char *)((int)param_1 + 0xb) == '\0') {
    uVar1 = 0x60;
  }
  else {
    uVar1 = 0x62;
  }
  *(undefined *)((int)param_2 + 7) = uVar1;
  *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 4);
  *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 9);
  *(undefined *)((int)param_2 + 6) = *(undefined *)(param_1 + 5);
  *(undefined2 *)(param_2 + 2) = *param_1;
  *(undefined2 *)((int)param_2 + 10) = param_1[1];
  *(undefined2 *)(param_2 + 3) = param_1[2];
  *(undefined2 *)((int)param_2 + 0xe) = param_1[3];
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *param_3 & 0xffffff;
  *param_3 = *param_3 & 0xff000000 | (uint)param_2 & 0xffffff;
  return param_2 + 4;
}



/* 800d94c4 */
/* unresolved. Purpose unresolved */


uint * overlay_1_entry_800d94c4(undefined2 *param_1,uint *param_2,uint *param_3)

{
  undefined uVar1;
  
  *(undefined *)((int)param_2 + 3) = 8;
                    /* Probable PsyQ macro: setPolyG4() */
  *(undefined *)((int)param_2 + 7) = 0x38;
  if (*(char *)((int)param_1 + 0x13) == '\0') {
    uVar1 = 0x38;
  }
  else {
    uVar1 = 0x3a;
  }
  *(undefined *)((int)param_2 + 7) = uVar1;
  *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 8);
  *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 0x11);
  *(undefined *)((int)param_2 + 6) = *(undefined *)(param_1 + 9);
  *(undefined *)(param_2 + 3) = *(undefined *)(param_1 + 10);
  *(undefined *)((int)param_2 + 0xd) = *(undefined *)((int)param_1 + 0x15);
  *(undefined *)((int)param_2 + 0xe) = *(undefined *)(param_1 + 0xb);
  *(undefined *)(param_2 + 5) = *(undefined *)(param_1 + 0xc);
  *(undefined *)((int)param_2 + 0x15) = *(undefined *)((int)param_1 + 0x19);
  *(undefined *)((int)param_2 + 0x16) = *(undefined *)(param_1 + 0xd);
  *(undefined *)(param_2 + 7) = *(undefined *)(param_1 + 0xe);
  *(undefined *)((int)param_2 + 0x1d) = *(undefined *)((int)param_1 + 0x1d);
  *(undefined *)((int)param_2 + 0x1e) = *(undefined *)(param_1 + 0xf);
  *(undefined2 *)(param_2 + 2) = *param_1;
  *(undefined2 *)((int)param_2 + 10) = param_1[1];
  *(undefined2 *)(param_2 + 4) = param_1[2];
  *(undefined2 *)((int)param_2 + 0x12) = param_1[3];
  *(undefined2 *)(param_2 + 6) = param_1[4];
  *(undefined2 *)((int)param_2 + 0x1a) = param_1[5];
  *(undefined2 *)(param_2 + 8) = param_1[6];
  *(undefined2 *)((int)param_2 + 0x22) = param_1[7];
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *param_3 & 0xffffff;
  *param_3 = *param_3 & 0xff000000 | (uint)param_2 & 0xffffff;
  return param_2 + 9;
}



/* 800d9624 */
/* unresolved. Purpose unresolved */


uint * overlay_1_entry_800d9624(undefined2 *param_1,uint *param_2,uint *param_3)

{
  undefined uVar1;
  
  *(undefined *)((int)param_2 + 3) = 6;
                    /* Probable PsyQ macro: setPolyG3() */
  *(undefined *)((int)param_2 + 7) = 0x30;
  if (*(char *)((int)param_1 + 0x13) == '\0') {
    uVar1 = 0x30;
  }
  else {
    uVar1 = 0x32;
  }
  *(undefined *)((int)param_2 + 7) = uVar1;
  *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 8);
  *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 0x11);
  *(undefined *)((int)param_2 + 6) = *(undefined *)(param_1 + 9);
  *(undefined *)(param_2 + 3) = *(undefined *)(param_1 + 10);
  *(undefined *)((int)param_2 + 0xd) = *(undefined *)((int)param_1 + 0x15);
  *(undefined *)((int)param_2 + 0xe) = *(undefined *)(param_1 + 0xb);
  *(undefined *)(param_2 + 5) = *(undefined *)(param_1 + 0xc);
  *(undefined *)((int)param_2 + 0x15) = *(undefined *)((int)param_1 + 0x19);
  *(undefined *)((int)param_2 + 0x16) = *(undefined *)(param_1 + 0xd);
  *(undefined2 *)(param_2 + 2) = *param_1;
  *(undefined2 *)((int)param_2 + 10) = param_1[1];
  *(undefined2 *)(param_2 + 4) = param_1[2];
  *(undefined2 *)((int)param_2 + 0x12) = param_1[3];
  *(undefined2 *)(param_2 + 6) = param_1[4];
  *(undefined2 *)((int)param_2 + 0x1a) = param_1[5];
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *param_3 & 0xffffff;
  *param_3 = *param_3 & 0xff000000 | (uint)param_2 & 0xffffff;
  return param_2 + 7;
}



/* 800d9748 */
/* unresolved. Purpose unresolved */


uint * overlay_1_entry_800d9748(undefined2 *param_1,uint *param_2,uint *param_3)

{
  undefined uVar1;
  int iVar2;
  int iVar3;
  
  *(undefined *)((int)param_2 + 3) = 9;
                    /* Probable PsyQ macro: setPolyFT4() */
  *(undefined *)((int)param_2 + 7) = 0x2c;
  if (*(char *)((int)param_1 + 0x13) == '\0') {
    uVar1 = 0x2c;
  }
  else {
    uVar1 = 0x2e;
  }
  *(undefined *)((int)param_2 + 7) = uVar1;
  *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 8);
  *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 0x11);
  *(undefined *)((int)param_2 + 6) = *(undefined *)(param_1 + 9);
  *(undefined2 *)(param_2 + 2) = *param_1;
  *(undefined2 *)((int)param_2 + 10) = param_1[1];
  *(undefined2 *)(param_2 + 4) = param_1[2];
  *(undefined2 *)((int)param_2 + 0x12) = param_1[3];
  *(undefined2 *)(param_2 + 6) = param_1[4];
  *(undefined2 *)((int)param_2 + 0x1a) = param_1[5];
  *(undefined2 *)(param_2 + 8) = param_1[6];
  *(undefined2 *)((int)param_2 + 0x22) = param_1[7];
  iVar3 = (int)(short)param_1[0x10];
  iVar2 = iVar3;
  if (iVar3 < 0) {
    iVar2 = iVar3 + 0x3f;
  }
  *(char *)(param_2 + 3) = (char)((iVar3 + (iVar2 >> 6) * -0x40) * 0x10000 >> 0xe);
  *(char *)((int)param_2 + 0xd) = (char)param_1[0x11];
  iVar3 = (int)(short)param_1[0x10];
  iVar2 = iVar3;
  if (iVar3 < 0) {
    iVar2 = iVar3 + 0x3f;
  }
  *(char *)(param_2 + 5) =
       *(char *)(param_1 + 0x12) + (char)((iVar3 + (iVar2 >> 6) * -0x40) * 0x10000 >> 0xe);
  *(char *)((int)param_2 + 0x15) = (char)param_1[0x11];
  iVar3 = (int)(short)param_1[0x10];
  iVar2 = iVar3;
  if (iVar3 < 0) {
    iVar2 = iVar3 + 0x3f;
  }
  *(char *)(param_2 + 7) = (char)((iVar3 + (iVar2 >> 6) * -0x40) * 0x10000 >> 0xe);
  *(char *)((int)param_2 + 0x1d) = (char)param_1[0x11] + *(char *)(param_1 + 0x13);
  iVar3 = (int)(short)param_1[0x10];
  iVar2 = iVar3;
  if (iVar3 < 0) {
    iVar2 = iVar3 + 0x3f;
  }
  *(char *)(param_2 + 9) =
       *(char *)(param_1 + 0x12) + (char)((iVar3 + (iVar2 >> 6) * -0x40) * 0x10000 >> 0xe);
  *(char *)((int)param_2 + 0x25) = (char)param_1[0x11] + *(char *)(param_1 + 0x13);
  *(ushort *)((int)param_2 + 0x16) =
       (ushort)((*(byte *)((int)param_1 + 0x17) & 3) << 5) | (short)(param_1[0x11] & 0x100) >> 4 |
       (ushort)(((ushort)param_1[0x10] & 0x3ff) >> 6) |
       (ushort)(((ushort)param_1[0x11] & 0x200) << 2);
                    /* Probable PsyQ macro: get/setClut(), with pattern: y << 6 | x >> 4 & 0x3f. */
  *(ushort *)((int)param_2 + 0xe) = param_1[0x15] << 6 | (ushort)param_1[0x14] >> 4 & 0x3f;
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *param_3 & 0xffffff;
  *param_3 = *param_3 & 0xff000000 | (uint)param_2 & 0xffffff;
  return param_2 + 10;
}



/* 800d9a08 */
/* upstream candidate. Purpose unresolved */


void overlay_1_t1_logo_800d9a08(short param_1,short param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  short local_58;
  short local_56;
  short local_54;
  short local_52;
  short local_50;
  short local_4e;
  short local_4c;
  short local_4a;
  undefined local_48;
  undefined local_47;
  undefined local_46;
  undefined local_45;
  undefined local_41;
  undefined2 local_38;
  undefined2 local_36;
  undefined2 local_34;
  undefined2 local_32;
  undefined2 local_30;
  undefined2 local_2e;
  
  uVar1 = overlay_1_o1_animation_table_800da6fc();
  local_38 = 0x2e3;
  local_36 = 0x94;
  local_34 = 7;
  local_32 = 0xf;
  local_30 = 0x180;
  local_2e = 10;
  local_48 = 0x80;
  local_47 = 0x80;
  local_46 = 0x80;
  local_45 = 0;
  local_41 = 0;
  iVar2 = func_0x800a61c8(param_3);
  iVar3 = func_0x800a60f8(param_3);
  iVar2 = iVar2 * -7;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  iVar3 = iVar3 * -7;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  local_58 = param_1 + (short)(((iVar2 >> 0xc) + (iVar3 >> 0xc)) / 2);
  iVar2 = func_0x800a60f8(param_3);
  iVar3 = func_0x800a61c8(param_3);
  iVar2 = iVar2 * 7;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  iVar3 = iVar3 * -7;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  local_56 = param_2 + (short)(iVar2 >> 0xc) + (short)(iVar3 >> 0xc);
  iVar2 = func_0x800a61c8(param_3);
  iVar3 = func_0x800a60f8(param_3);
  iVar2 = iVar2 * 7;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  iVar3 = iVar3 * -7;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  local_54 = param_1 + (short)(((iVar2 >> 0xc) + (iVar3 >> 0xc)) / 2);
  iVar2 = func_0x800a60f8(param_3);
  iVar3 = func_0x800a61c8(param_3);
  iVar2 = iVar2 * -7;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  iVar3 = iVar3 * -7;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  local_52 = param_2 + (short)(iVar2 >> 0xc) + (short)(iVar3 >> 0xc);
  iVar2 = func_0x800a61c8(param_3);
  iVar3 = func_0x800a60f8(param_3);
  iVar2 = iVar2 * -7;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  iVar3 = iVar3 * 7;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  local_50 = param_1 + (short)(((iVar2 >> 0xc) + (iVar3 >> 0xc)) / 2);
  iVar2 = func_0x800a60f8(param_3);
  iVar3 = func_0x800a61c8(param_3);
  iVar2 = iVar2 * 7;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  iVar3 = iVar3 * 7;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  local_4e = param_2 + (short)(iVar2 >> 0xc) + (short)(iVar3 >> 0xc);
  iVar2 = func_0x800a61c8(param_3);
  iVar3 = func_0x800a60f8(param_3);
  iVar2 = iVar2 * 7;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  iVar3 = iVar3 * 7;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  local_4c = param_1 + (short)(((iVar2 >> 0xc) + (iVar3 >> 0xc)) / 2);
  iVar2 = func_0x800a60f8(param_3);
  iVar3 = func_0x800a61c8(param_3);
  iVar2 = iVar2 * -7;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  iVar3 = iVar3 * 7;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  local_4a = param_2 + (short)(iVar2 >> 0xc) + (short)(iVar3 >> 0xc);
  uVar4 = overlay_1_entry_800d9748(&local_58,param_4,uVar1);
  iVar2 = -param_3;
  local_38 = 0x2e2;
  local_36 = 0xa4;
  local_34 = 0xd;
  local_32 = 0x1b;
  iVar5 = func_0x800a61c8(iVar2);
  iVar3 = func_0x800a60f8(iVar2);
  iVar5 = iVar5 * -0xd;
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0xfff;
  }
  iVar3 = iVar3 * -0xd;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  local_58 = param_1 + (short)(((iVar5 >> 0xc) + (iVar3 >> 0xc)) / 2);
  iVar5 = func_0x800a60f8(iVar2);
  iVar3 = func_0x800a61c8(iVar2);
  iVar5 = iVar5 * 0xd;
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0xfff;
  }
  iVar3 = iVar3 * -0xd;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  local_56 = param_2 + (short)(iVar5 >> 0xc) + (short)(iVar3 >> 0xc);
  iVar5 = func_0x800a61c8(iVar2);
  iVar3 = func_0x800a60f8(iVar2);
  iVar5 = iVar5 * 0xd;
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0xfff;
  }
  iVar3 = iVar3 * -0xd;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  local_54 = param_1 + (short)(((iVar5 >> 0xc) + (iVar3 >> 0xc)) / 2);
  iVar5 = func_0x800a60f8(iVar2);
  iVar3 = func_0x800a61c8(iVar2);
  iVar5 = iVar5 * -0xd;
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0xfff;
  }
  iVar3 = iVar3 * -0xd;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  local_52 = param_2 + (short)(iVar5 >> 0xc) + (short)(iVar3 >> 0xc);
  iVar3 = func_0x800a61c8(iVar2);
  iVar2 = func_0x800a60f8(iVar2);
  iVar3 = iVar3 * -0xd;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  iVar2 = iVar2 * 0xd;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  local_50 = param_1 + (short)(((iVar3 >> 0xc) + (iVar2 >> 0xc)) / 2);
  param_3 = -param_3;
  iVar3 = func_0x800a60f8(param_3);
  iVar2 = func_0x800a61c8(param_3);
  iVar3 = iVar3 * 0xd;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  iVar2 = iVar2 * 0xd;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  local_4e = param_2 + (short)(iVar3 >> 0xc) + (short)(iVar2 >> 0xc);
  iVar2 = func_0x800a61c8(param_3);
  iVar3 = func_0x800a60f8(param_3);
  iVar2 = iVar2 * 0xd;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  iVar3 = iVar3 * 0xd;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  local_4c = param_1 + (short)(((iVar2 >> 0xc) + (iVar3 >> 0xc)) / 2);
  iVar2 = func_0x800a60f8(param_3);
  iVar3 = func_0x800a61c8(param_3);
  iVar2 = iVar2 * -0xd;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  iVar3 = iVar3 * 0xd;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  local_4a = param_2 + (short)(iVar2 >> 0xc) + (short)(iVar3 >> 0xc);
  overlay_1_entry_800d9748(&local_58,uVar4,uVar1);
  return;
}



/* 800da0e0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_screenshot_800da0e0(undefined4 param_1)

{
  undefined *puVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined auStack_68 [4];
  undefined auStack_64 [4];
  undefined auStack_60 [80];
  
  puVar1 = auStack_68 + 3;
  uVar2 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar2) =
       *(uint *)(puVar1 + -uVar2) & -1 << (uVar2 + 1) * 8 | DAT_800cc58c >> (3 - uVar2) * 8;
  puVar1 = auStack_64 + 3;
  uVar2 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar2) =
       *(uint *)(puVar1 + -uVar2) & -1 << (uVar2 + 1) * 8 | DAT_800cc590 >> (3 - uVar2) * 8;
  auStack_64 = (undefined  [4])DAT_800cc590;
  _DAT_80200000 = 0x10;
  _DAT_80200004 = 2;
  _DAT_80200008 = 0x2580c;
  _DAT_8020000c = 0;
  _DAT_80200010 = 0x1e00140;
  auStack_68 = (undefined  [4])(DAT_800cc58c & 0xffff);
  func_0x800aa9cc(auStack_68,0x80200014);
  func_0x8002877c(auStack_60,s_sim__usr_src_t_dp_4d_tim_800cc594,param_1);
  uVar3 = func_0x800af3d8(auStack_60,0x202);
  func_0x800af408(uVar3,&DAT_80200000,0x4b014);
  func_0x800af418(uVar3);
  return;
}



/* 800da1b8 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_t1_stats_reset_800da1b8(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar1 = _DAT_800bce60;
  iVar4 = 0xb3;
  iVar6 = _DAT_800bce60 + 0x95c;
  iVar2 = _DAT_800bce60 + 0xa0f;
  do {
    *(undefined *)(iVar2 + 0x43c) = 0;
    iVar4 = iVar4 + -1;
    iVar2 = iVar2 + -1;
  } while (-1 < iVar4);
  iVar4 = 0x4f;
  iVar2 = iVar1 + 0x9ab;
  do {
    *(undefined *)(iVar2 + 0x3ec) = 0;
    iVar4 = iVar4 + -1;
    iVar2 = iVar2 + -1;
  } while (-1 < iVar4);
  iVar5 = 0;
  iVar2 = iVar6;
  iVar4 = iVar6;
  do {
    iVar3 = iVar6 + iVar5;
    *(undefined *)(iVar3 + 0x374) = 0;
    *(undefined *)(iVar3 + 0x338) = 0;
    *(undefined *)(iVar3 + 0x2fc) = 0;
    *(undefined *)(iVar3 + 0x2c0) = 0;
    *(undefined *)(iVar3 + 0x3b0) = 0;
    *(undefined2 *)(iVar2 + 0x1d0) = 54000;
    *(undefined2 *)(iVar2 + 0x158) = 54000;
    *(undefined2 *)(iVar2 + 0xe0) = 54000;
    *(undefined2 *)(iVar2 + 0x68) = 54000;
    *(undefined2 *)(iVar2 + 0x248) = 54000;
    *(undefined4 *)(iVar4 + 0x4f0) = 0;
    *(undefined4 *)(iVar4 + 0x5e0) = 0;
    iVar4 = iVar4 + 4;
    iVar5 = iVar5 + 1;
    iVar2 = iVar2 + 2;
  } while (iVar5 < 0x3c);
  *(undefined4 *)(iVar1 + 0x102c) = 0;
  *(undefined4 *)(iVar1 + 0x1030) = 0;
  *(undefined4 *)(iVar1 + 0x1034) = 0;
  return;
}



/* 800da25c */
/* upstream candidate. Purpose unresolved */


void overlay_1_t1_queue_setup_800da25c(void)

{
  DAT_800dda60 = (undefined4 *)func_0x80027410(0x101c);
  DAT_800dda60[3] = 0x3fff;
  DAT_800dda60[1] = 0;
  DAT_800dda60[2] = 0;
  *DAT_800dda60 = 0;
  DAT_800dda60[4] = 0xff;
  DAT_800dda60[5] = 0;
  return;
}



/* 800da2a8 */
/* upstream candidate. Purpose unresolved */


int overlay_1_t1_decoded_800da2a8(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = func_0x800a0e88(DAT_800dda60 + 0x18,5);
  func_0x800a1308(1);
  if (iVar1 == 0) {
    iVar1 = DAT_800dda60 + 0xe0;
    iVar2 = DAT_800dda60 + 0x4e0;
  }
  else {
    iVar1 = DAT_800dda60 + 0x18;
    iVar2 = DAT_800dda60 + 0x418;
  }
  if ((param_1 != 0) && (iVar1 = 1, param_1 == 1)) {
    iVar1 = iVar2;
  }
  return iVar1;
}



/* 800da340 */
/* upstream candidate. loop */


int overlay_1_t1_level_800da340(void)

{
  short *psVar1;
  short *psVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar7 = 0;
  iVar6 = 0;
  psVar1 = (short *)overlay_1_t1_decoded_800da2a8(0);
  psVar2 = (short *)overlay_1_t1_decoded_800da2a8(1);
  iVar5 = 0;
  do {
    iVar3 = (int)*psVar1;
    psVar1 = psVar1 + 1;
    iVar4 = (int)*psVar2;
    psVar2 = psVar2 + 1;
    iVar5 = iVar5 + 1;
    if (iVar3 < 0) {
      iVar3 = -iVar3;
    }
    iVar7 = iVar7 + iVar3;
    if (iVar4 < 0) {
      iVar4 = -iVar4;
    }
    iVar6 = iVar6 + iVar4;
  } while (iVar5 < 100);
  iVar5 = iVar7 / 100 + iVar6 / 100;
  return (iVar5 - (iVar5 >> 0x1f)) * 0x8000 >> 0x10;
}



/* 800da418 */
/* unresolved. loop */


void overlay_1_entry_800da418(undefined4 param_1)

{
  undefined4 uVar1;
  undefined *puVar2;
  int iVar3;
  
  DAT_800dda68 = func_0x80027410(0xc);
  uVar1 = func_0x80027338(param_1);
  iVar3 = 0;
  *(undefined4 *)(DAT_800dda68 + 8) = uVar1;
  do {
    puVar2 = (undefined *)(DAT_800dda68 + iVar3);
    iVar3 = iVar3 + 1;
    *puVar2 = 0;
  } while (iVar3 < 8);
  overlay_1_o1_menu_delay_800da484();
  return;
}



/* 800da484 */
/* upstream candidate. loop */


void overlay_1_o1_menu_delay_800da484(void)

{
  bool bVar1;
  int iVar2;
  
  iVar2 = 4;
  do {
    bVar1 = -1 < iVar2;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  return;
}



/* 800da49c */
/* unresolved. loop */


void overlay_1_entry_800da49c(undefined param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  
  puVar1 = DAT_800dda68;
  iVar3 = 7;
  do {
    puVar2 = puVar1 + iVar3;
    iVar3 = iVar3 + -1;
    puVar2[1] = *puVar2;
  } while (-1 < iVar3);
  *puVar1 = param_1;
  overlay_1_o1_menu_delay_800da484();
  return;
}



/* 800da4dc */
/* upstream candidate. body: return *(undefined4 *)PTR_DAT_800dd910; */


undefined4 overlay_1_t1_flow_800da4dc(void)

{
  return *(undefined4 *)PTR_DAT_800dd910;
}



/* 800da4f4 */
/* unresolved. body: *(undefined4 *)(PTR_DAT_800dd910 + 8) = param_1; return; */


void overlay_1_entry_800da4f4(undefined4 param_1)

{
  *(undefined4 *)(PTR_DAT_800dd910 + 8) = param_1;
  return;
}



/* 800da504 */
/* upstream candidate. visible returns 1 */


undefined4 overlay_1_o1_flow_clear_800da504(void)

{
  undefined *puVar1;
  
  puVar1 = PTR_DAT_800dd910;
  *(undefined4 *)(PTR_DAT_800dd910 + 4) = 0;
  *(undefined4 *)puVar1 = 0;
  return 1;
}



/* 800da520 */
/* upstream candidate. visible returns 0, 2, 1 */


undefined4 overlay_1_o1_flow_disc_check_800da520(void)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = func_0x8002b504();
  if (iVar2 == 0) {
    *(undefined4 *)PTR_DAT_800dd910 = 1;
    return 0;
  }
  cVar1 = (&DAT_800dd8d4)[*(int *)(PTR_DAT_800dd910 + 8)];
  if ((cVar1 == '\x03') || (iVar2 == 3)) {
    *(undefined4 *)PTR_DAT_800dd910 = 0;
    return 2;
  }
  if ((iVar2 == 4) || (iVar2 == -1)) {
    if (cVar1 == '\x01') {
      uVar3 = 4;
      if (*(int *)(PTR_DAT_800dd910 + 4) == 0) {
        uVar3 = 2;
      }
      *(undefined4 *)PTR_DAT_800dd910 = uVar3;
    }
    if ((&DAT_800dd8d4)[*(int *)(PTR_DAT_800dd910 + 8)] == '\x02') {
      uVar3 = 5;
      if (*(int *)(PTR_DAT_800dd910 + 4) == 0) {
        uVar3 = 3;
      }
      *(undefined4 *)PTR_DAT_800dd910 = uVar3;
    }
  }
  else if (iVar2 == 1) {
    if (cVar1 == '\x01') {
LAB_800da648:
      *(undefined4 *)PTR_DAT_800dd910 = 6;
      return 2;
    }
    if (*(int *)(PTR_DAT_800dd910 + 4) == 0) {
      *(undefined4 *)PTR_DAT_800dd910 = 3;
    }
    else {
      *(undefined4 *)PTR_DAT_800dd910 = 5;
    }
  }
  else {
    if (iVar2 != 2) {
      return 0;
    }
    if (cVar1 == '\x02') goto LAB_800da648;
    if (*(int *)(PTR_DAT_800dd910 + 4) == 0) {
      *(undefined4 *)PTR_DAT_800dd910 = 2;
    }
    else {
      *(undefined4 *)PTR_DAT_800dd910 = 4;
    }
  }
  func_0x8002b428();
  return 1;
}



/* 800da694 */
/* upstream candidate. body: int iVar1; iVar1 = func_0x8002b528(); return iVar1 == 3; */


bool overlay_1_o1_drive_ready_800da694(void)

{
  int iVar1;
  
  iVar1 = func_0x8002b528();
  return iVar1 == 3;
}



/* 800da6b8 */
/* upstream candidate. Purpose unresolved */


undefined4 overlay_1_o1_drive_transition_800da6b8(void)

{
  undefined *puVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = func_0x8002b528();
  puVar1 = PTR_DAT_800dd910;
  uVar3 = 0;
  if (iVar2 == 1) {
    uVar3 = 4;
    *(undefined4 *)PTR_DAT_800dd910 = 1;
    *(undefined4 *)(puVar1 + 4) = 1;
  }
  return uVar3;
}



/* 800da6fc */
/* upstream candidate. body: return *(undefined4 *)(DAT_800dd9dc + 0x10); */


undefined4 overlay_1_o1_animation_table_800da6fc(void)

{
  return *(undefined4 *)(DAT_800dd9dc + 0x10);
}



/* 800da714 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800da714(uint param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
                 undefined2 param_5)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_800dd9dc;
  if (param_1 < 0x20) {
    iVar2 = param_1 * 0xc;
    *(undefined2 *)(iVar2 + *(int *)(DAT_800dd9dc + 0x20) + 10) = param_2;
    *(undefined2 *)(iVar2 + *(int *)(iVar1 + 0x20) + 4) = param_3;
    *(undefined2 *)(iVar2 + *(int *)(iVar1 + 0x20) + 6) = param_4;
    *(undefined2 *)(iVar2 + *(int *)(iVar1 + 0x20) + 8) = param_5;
  }
  return;
}



/* 800da77c */
/* unresolved. body: FUN_800da714(param_1,1,0,0,0); return; */


void overlay_1_entry_800da77c(undefined4 param_1)

{
  overlay_1_entry_800da714(param_1,1,0,0,0);
  return;
}



/* 800da7a8 */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_text_item_reverse_800da7a8(int param_1)

{
  int iVar1;
  
  iVar1 = param_1 * 0xc + *(int *)(DAT_800dd9dc + 0x20);
  overlay_1_entry_800da714(param_1,2,(int)*(short *)(iVar1 + 4),(int)*(short *)(iVar1 + 6),
               (int)-*(short *)(iVar1 + 8));
  return;
}



/* 800da800 */
/* upstream candidate. body: return (int)*(short *)(param_1 * 0xc + *(int *)(DAT_800dd9dc + 0x20) + 10); */


int overlay_1_o1_text_item_field_800da800(int param_1)

{
  return (int)*(short *)(param_1 * 0xc + *(int *)(DAT_800dd9dc + 0x20) + 10);
}



/* 800da828 */
/* unresolved. body: *(undefined4 *)(DAT_800dd9dc + 0x1c) = param_1; return; */


void overlay_1_entry_800da828(undefined4 param_1)

{
  *(undefined4 *)(DAT_800dd9dc + 0x1c) = param_1;
  return;
}



/* 800da838 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800da838(uint param_1,undefined2 param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_800dd9dc;
  if (param_1 < 0x10) {
    iVar2 = param_1 * 2;
    *(undefined2 *)(iVar2 + *(int *)(DAT_800dd9dc + 0x48)) = param_2;
    if (-1 < param_4) {
      *(short *)(iVar2 + *(int *)(iVar1 + 0x44)) = (short)param_4;
    }
    if (-1 < param_3) {
      *(short *)(iVar2 + *(int *)(DAT_800dd9dc + 0x40)) = (short)param_3;
    }
  }
  return;
}



/* 800da898 */
/* upstream candidate. body: return (int)*(short *)(param_1 * 2 + *(int *)(DAT_800dd9dc + 0x48)); */


int overlay_1_t1_fade_state_800da898(int param_1)

{
  return (int)*(short *)(param_1 * 2 + *(int *)(DAT_800dd9dc + 0x48));
}



/* 800da8bc */
/* upstream candidate. body: return (int)*(short *)(param_1 * 2 + *(int *)(DAT_800dd9dc + 0x40)); */


int overlay_1_t1_fade_value_800da8bc(int param_1)

{
  return (int)*(short *)(param_1 * 2 + *(int *)(DAT_800dd9dc + 0x40));
}



/* 800da8e0 */
/* upstream candidate. loop */


void overlay_1_t1_fades_800da8e0(void)

{
  int iVar1;
  short *psVar2;
  int iVar3;
  short *psVar4;
  int iVar5;
  
  iVar1 = DAT_800dd9dc;
  iVar5 = 0;
  iVar3 = 0;
  do {
    psVar4 = (short *)(iVar3 + *(int *)(iVar1 + 0x48));
    if (*psVar4 == 1) {
      psVar2 = (short *)(iVar3 + *(int *)(iVar1 + 0x40));
      if (*psVar2 < *(short *)(iVar3 + *(int *)(iVar1 + 0x44))) {
        *psVar2 = *psVar2 + 1;
      }
      else {
        *psVar4 = 2;
      }
    }
    psVar4 = (short *)(iVar3 + *(int *)(iVar1 + 0x48));
    if (*psVar4 == 3) {
      psVar2 = (short *)(iVar3 + *(int *)(iVar1 + 0x40));
      if (*psVar2 < 1) {
        *psVar4 = 0;
      }
      else {
        *psVar2 = *psVar2 + -1;
      }
    }
    iVar5 = iVar5 + 1;
    iVar3 = iVar3 + 2;
  } while (iVar5 < 0x10);
  return;
}



/* 800da9a8 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800da9a8(uint param_1,undefined param_2)

{
  if (param_1 < 0x40) {
    *(undefined *)(*(int *)(DAT_800dd9dc + 0x4c) + param_1) = param_2;
  }
  return;
}



/* 800da9d4 */
/* upstream candidate. visible returns 1 / body: return 1; */


undefined4 overlay_1_o1_draw_complete_800da9d4(void)

{
  return 1;
}



/* 800da9dc */
/* upstream candidate. visible returns 1, 0 / invokes trap */


undefined4 overlay_1_t1_clip_wipe_800da9dc(void)

{
  short sVar1;
  short sVar2;
  undefined4 uVar3;
  short *psVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  short *psVar9;
  int iVar10;
  short sStack_8;
  short sStack_6;
  
  iVar5 = DAT_800dd9dc;
  psVar4 = DAT_800dd9d8;
  uVar3 = *(undefined4 *)(*(int *)(DAT_800dd9dc + 0x2c) + 4);
  iVar8 = (int)*(short *)(*(short *)(*(int *)(DAT_800dd9dc + 0x2c) + 0xc) * 2 +
                         *(int *)(DAT_800dd9dc + 0x40));
  sVar2 = *(short *)(*(int *)(DAT_800dd9dc + 0x2c) + 8);
  psVar9 = *(short **)(DAT_800dd9dc + 0x2c);
  sVar1 = *(short *)(psVar9[6] * 2 + *(int *)(DAT_800dd9dc + 0x48));
  if (sVar1 != 0) {
    if (sVar1 == 2) {
      return 1;
    }
    sStack_8 = (short)uVar3;
    iVar6 = (int)sStack_8;
    if (iVar6 <= iVar8) {
      sStack_6 = (short)((uint)uVar3 >> 0x10);
      iVar7 = (int)sStack_6;
      if (iVar8 < iVar7) {
        iVar10 = ((int)*DAT_800dd9d8 - (int)*psVar9) * (iVar8 - iVar6);
        iVar7 = iVar7 - iVar6;
        if (iVar7 == 0) {
          trap(0x1c00);
        }
        if ((iVar7 == -1) && (iVar10 == -0x80000000)) {
          trap(0x1800);
        }
        *DAT_800dd9d8 = *psVar9 + (short)(iVar10 / iVar7);
        iVar7 = (int)psVar4[1] - (int)*(short *)(*(int *)(iVar5 + 0x2c) + 2);
        iVar6 = iVar7;
        if (iVar7 < 0) {
          iVar6 = -iVar7;
        }
        if (iVar6 == 0) {
          trap(0x1c00);
        }
        if ((iVar6 == -1) && (iVar7 == -0x80000000)) {
          trap(0x1800);
        }
        psVar4[1] = *(short *)(*(int *)(iVar5 + 0x2c) + 2) + (short)(iVar7 / iVar6);
        iVar8 = (int)psVar4[2] * (iVar8 - sStack_8);
        iVar5 = (int)sStack_6 - (int)sStack_8;
        if (iVar5 == 0) {
          trap(0x1c00);
        }
        if ((iVar5 == -1) && (iVar8 == -0x80000000)) {
          trap(0x1800);
        }
        psVar4[3] = 2;
        psVar4[2] = (short)(iVar8 / iVar5);
        return 1;
      }
      if (sVar2 <= iVar8) {
        return 1;
      }
      iVar5 = ((int)DAT_800dd9d8[1] - (int)psVar9[1]) * (iVar8 - iVar7);
      iVar7 = sVar2 - iVar7;
      if (iVar7 == 0) {
        trap(0x1c00);
      }
      if ((iVar7 == -1) && (iVar5 == -0x80000000)) {
        trap(0x1800);
      }
      DAT_800dd9d8[1] = psVar9[1] + (short)(iVar5 / iVar7);
      iVar8 = (int)psVar4[3] * (iVar8 - sStack_6);
      iVar5 = (int)sVar2 - (int)sStack_6;
      if (iVar5 == 0) {
        trap(0x1c00);
      }
      if ((iVar5 == -1) && (iVar8 == -0x80000000)) {
        trap(0x1800);
      }
      psVar4[3] = (short)(iVar8 / iVar5);
      return 1;
    }
  }
  return 0;
}



/* 800da9e4 */
/* unresolved. visible returns 1, 0 / invokes trap */


undefined4 overlay_1_entry_800da9e4(void)

{
  short sVar1;
  short sVar2;
  undefined4 uVar3;
  short *psVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int in_t0;
  short *psVar8;
  int iVar9;
  short local_8;
  short sStack_6;
  
  psVar4 = DAT_800dd9d8;
  uVar3 = *(undefined4 *)(*(int *)(in_t0 + 0x2c) + 4);
  iVar7 = (int)*(short *)(*(short *)(*(int *)(in_t0 + 0x2c) + 0xc) * 2 + *(int *)(in_t0 + 0x40));
  sVar2 = *(short *)(*(int *)(in_t0 + 0x2c) + 8);
  psVar8 = *(short **)(in_t0 + 0x2c);
  sVar1 = *(short *)(psVar8[6] * 2 + *(int *)(in_t0 + 0x48));
  if (sVar1 != 0) {
    if (sVar1 == 2) {
      return 1;
    }
    local_8 = (short)uVar3;
    iVar5 = (int)local_8;
    if (iVar5 <= iVar7) {
      sStack_6 = (short)((uint)uVar3 >> 0x10);
      iVar6 = (int)sStack_6;
      if (iVar7 < iVar6) {
        iVar9 = ((int)*DAT_800dd9d8 - (int)*psVar8) * (iVar7 - iVar5);
        iVar6 = iVar6 - iVar5;
        if (iVar6 == 0) {
          trap(0x1c00);
        }
        if ((iVar6 == -1) && (iVar9 == -0x80000000)) {
          trap(0x1800);
        }
        *DAT_800dd9d8 = *psVar8 + (short)(iVar9 / iVar6);
        iVar6 = (int)psVar4[1] - (int)*(short *)(*(int *)(in_t0 + 0x2c) + 2);
        iVar5 = iVar6;
        if (iVar6 < 0) {
          iVar5 = -iVar6;
        }
        if (iVar5 == 0) {
          trap(0x1c00);
        }
        if ((iVar5 == -1) && (iVar6 == -0x80000000)) {
          trap(0x1800);
        }
        psVar4[1] = *(short *)(*(int *)(in_t0 + 0x2c) + 2) + (short)(iVar6 / iVar5);
        iVar5 = (int)psVar4[2] * (iVar7 - local_8);
        iVar7 = (int)sStack_6 - (int)local_8;
        if (iVar7 == 0) {
          trap(0x1c00);
        }
        if ((iVar7 == -1) && (iVar5 == -0x80000000)) {
          trap(0x1800);
        }
        psVar4[3] = 2;
        psVar4[2] = (short)(iVar5 / iVar7);
        return 1;
      }
      if (sVar2 <= iVar7) {
        return 1;
      }
      iVar5 = ((int)DAT_800dd9d8[1] - (int)psVar8[1]) * (iVar7 - iVar6);
      iVar6 = sVar2 - iVar6;
      if (iVar6 == 0) {
        trap(0x1c00);
      }
      if ((iVar6 == -1) && (iVar5 == -0x80000000)) {
        trap(0x1800);
      }
      DAT_800dd9d8[1] = psVar8[1] + (short)(iVar5 / iVar6);
      iVar5 = (int)psVar4[3] * (iVar7 - sStack_6);
      iVar7 = (int)sVar2 - (int)sStack_6;
      if (iVar7 == 0) {
        trap(0x1c00);
      }
      if ((iVar7 == -1) && (iVar5 == -0x80000000)) {
        trap(0x1800);
      }
      psVar4[3] = (short)(iVar5 / iVar7);
      return 1;
    }
  }
  return 0;
}



/* 800dac98 */
/* upstream candidate. body: return *(short *)(*(short *)(*(int *)(DAT_800dd9dc + 0x2c) + 0xc) * 2 + *(int *)(DAT_800dd9dc + 0x48)) == 2; */


bool overlay_1_o1_clip_fade_done_800dac98(void)

{
  return *(short *)(*(short *)(*(int *)(DAT_800dd9dc + 0x2c) + 0xc) * 2 +
                   *(int *)(DAT_800dd9dc + 0x48)) == 2;
}



/* 800dacd0 */
/* upstream candidate. invokes trap */


undefined4 overlay_1_t1_clip_open_800dacd0(void)

{
  short sVar1;
  undefined4 uVar2;
  short *psVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  short *psVar7;
  int iVar8;
  short sStack_8;
  short sStack_6;
  
  psVar3 = DAT_800dd9d8;
  uVar2 = *(undefined4 *)(*(int *)(DAT_800dd9dc + 0x2c) + 4);
  iVar6 = (int)*(short *)(*(short *)(*(int *)(DAT_800dd9dc + 0x2c) + 0xc) * 2 +
                         *(int *)(DAT_800dd9dc + 0x40));
  psVar7 = *(short **)(DAT_800dd9dc + 0x2c);
  sVar1 = *(short *)(psVar7[6] * 2 + *(int *)(DAT_800dd9dc + 0x48));
  uVar4 = 0;
  if ((sVar1 != 0) && (uVar4 = 1, sVar1 != 2)) {
    sStack_8 = (short)uVar2;
    iVar5 = (int)sStack_8;
    uVar4 = 0;
    if (iVar5 <= iVar6) {
      sStack_6 = (short)((uint)uVar2 >> 0x10);
      uVar4 = 1;
      if (iVar6 < sStack_6) {
        iVar8 = ((int)*DAT_800dd9d8 - (int)*psVar7) * (iVar6 - iVar5);
        iVar5 = sStack_6 - iVar5;
        if (iVar5 == 0) {
          trap(0x1c00);
        }
        if ((iVar5 == -1) && (iVar8 == -0x80000000)) {
          trap(0x1800);
        }
        *DAT_800dd9d8 = *psVar7 + (short)(iVar8 / iVar5);
        iVar5 = (int)psVar3[2] * (iVar6 - sStack_8);
        iVar6 = (int)sStack_6 - (int)sStack_8;
        if (iVar6 == 0) {
          trap(0x1c00);
        }
        if ((iVar6 == -1) && (iVar5 == -0x80000000)) {
          trap(0x1800);
        }
        uVar4 = 1;
        psVar3[2] = (short)(iVar5 / iVar6);
      }
    }
  }
  return uVar4;
}



/* 800dacd8 */
/* unresolved. invokes trap */


undefined4 overlay_1_entry_800dacd8(undefined4 param_1,undefined4 param_2,int param_3)

{
  short sVar1;
  undefined4 uVar2;
  short *psVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  short *psVar7;
  int iVar8;
  short local_8;
  short sStack_6;
  
  psVar3 = DAT_800dd9d8;
  uVar2 = *(undefined4 *)(*(int *)(param_3 + 0x2c) + 4);
  iVar6 = (int)*(short *)(*(short *)(*(int *)(param_3 + 0x2c) + 0xc) * 2 + *(int *)(param_3 + 0x40))
  ;
  psVar7 = *(short **)(param_3 + 0x2c);
  sVar1 = *(short *)(psVar7[6] * 2 + *(int *)(param_3 + 0x48));
  uVar4 = 0;
  if ((sVar1 != 0) && (uVar4 = 1, sVar1 != 2)) {
    local_8 = (short)uVar2;
    iVar5 = (int)local_8;
    uVar4 = 0;
    if (iVar5 <= iVar6) {
      sStack_6 = (short)((uint)uVar2 >> 0x10);
      uVar4 = 1;
      if (iVar6 < sStack_6) {
        iVar8 = ((int)*DAT_800dd9d8 - (int)*psVar7) * (iVar6 - iVar5);
        iVar5 = sStack_6 - iVar5;
        if (iVar5 == 0) {
          trap(0x1c00);
        }
        if ((iVar5 == -1) && (iVar8 == -0x80000000)) {
          trap(0x1800);
        }
        *DAT_800dd9d8 = *psVar7 + (short)(iVar8 / iVar5);
        iVar5 = (int)psVar3[2] * (iVar6 - local_8);
        iVar6 = (int)sStack_6 - (int)local_8;
        if (iVar6 == 0) {
          trap(0x1c00);
        }
        if ((iVar6 == -1) && (iVar5 == -0x80000000)) {
          trap(0x1800);
        }
        uVar4 = 1;
        psVar3[2] = (short)(iVar5 / iVar6);
      }
    }
  }
  return uVar4;
}



/* 800dae44 */
/* unresolved. Purpose unresolved */


undefined4 * overlay_1_entry_800dae44(undefined4 *param_1,int param_2,int param_3)

{
  undefined4 *puVar1;
  undefined uVar2;
  int iVar3;
  uint *puVar4;
  
  iVar3 = DAT_800dd9dc;
  puVar1 = DAT_800dd9d8;
  if ((*(short *)(param_1 + 3) == 0) ||
     (*(ushort *)((int)param_1 + 0xe) ==
      (ushort)*(byte *)(*(int *)(DAT_800dd9dc + 0x4c) + (int)*(short *)(param_1 + 3)))) {
    puVar4 = *(uint **)(DAT_800dd9dc + 4);
    *(uint **)(DAT_800dd9dc + 4) = puVar4 + 4;
    *puVar1 = *param_1;
    puVar1[1] = param_1[1];
    iVar3 = (*(code *)(&PTR_FUN_800dd924)[*(short *)(*(int *)(iVar3 + 0x2c) + 10)])();
    puVar1 = DAT_800dd9d8;
    if (iVar3 != 0) {
      puVar4[2] = (int)*(short *)DAT_800dd9d8 + (int)*(short *)(param_3 + 4) & 0xffffU |
                  ((int)*(short *)((int)DAT_800dd9d8 + 2) + (int)*(short *)(param_3 + 6)) * 0x10000;
      puVar4[3] = puVar1[1];
      *(undefined *)(puVar4 + 1) = *(undefined *)(param_1 + 2);
      *(undefined *)((int)puVar4 + 5) = *(undefined *)((int)param_1 + 9);
      uVar2 = *(undefined *)((int)param_1 + 10);
      *(undefined *)((int)puVar4 + 3) = 3;
                    /* Probable PsyQ macro: setTile() */
      *(undefined *)((int)puVar4 + 7) = 0x60;
      *(undefined *)((int)puVar4 + 6) = uVar2;
      uVar2 = 0x62;
      if (*(char *)((int)param_1 + 0xb) == '\0') {
        uVar2 = 0x60;
      }
      *(undefined *)((int)puVar4 + 7) = uVar2;
      iVar3 = DAT_800dd9dc;
      *puVar4 = *(uint *)(*(short *)(*(int *)(DAT_800dd9dc + 0x2c) + 0xe) * 4 + param_2) | 0x3000000
      ;
      *(uint *)(*(short *)(*(int *)(iVar3 + 0x2c) + 0xe) * 4 + param_2) = (uint)puVar4 & 0xffffff;
    }
  }
  return param_1 + 5;
}



/* 800db024 */
/* unresolved. Purpose unresolved */


short * overlay_1_entry_800db024(short *param_1,int param_2,int param_3)

{
  undefined uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint *puVar6;
  
  iVar2 = DAT_800dd9dc;
  if ((param_1[10] == 0) ||
     (param_1[0xb] == (ushort)*(byte *)(*(int *)(DAT_800dd9dc + 0x4c) + (int)param_1[10]))) {
    puVar6 = *(uint **)(DAT_800dd9dc + 4);
    *(uint **)(DAT_800dd9dc + 4) = puVar6 + 5;
    iVar2 = (*(code *)(&PTR_FUN_800dd924)[*(short *)(*(int *)(iVar2 + 0x2c) + 10)])();
    if (iVar2 != 0) {
      puVar6[2] = (int)*param_1 + (int)*(short *)(param_3 + 4) & 0xffffU |
                  ((int)param_1[1] + (int)*(short *)(param_3 + 6)) * 0x10000;
      puVar6[4] = ((int)param_1[8] & 0x3fffU) << 2 | (int)param_1[9] << 0x10;
      iVar4 = (int)param_1[6];
      iVar2 = iVar4;
      if (iVar4 < 0) {
        iVar2 = iVar4 + 0x3f;
      }
      iVar5 = (int)param_1[7];
      iVar3 = iVar5;
      if (iVar5 < 0) {
        iVar3 = iVar5 + 0xff;
      }
                    /* Probable PsyQ macro: get/setClut(), with pattern: y << 6 | x >> 4 & 0x3f. */
      puVar6[3] = (iVar4 + (iVar2 >> 6) * -0x40) * 0x10000 >> 0xe |
                  (iVar5 + (iVar3 >> 8) * -0x100) * 0x10000 >> 8 |
                  ((int)param_1[5] << 6 | (ushort)param_1[4] >> 4 & 0x3f) << 0x10;
      *(undefined *)(puVar6 + 1) = *(undefined *)(param_1 + 2);
      *(undefined *)((int)puVar6 + 5) = *(undefined *)((int)param_1 + 5);
      uVar1 = *(undefined *)(param_1 + 3);
      *(undefined *)((int)puVar6 + 3) = 4;
                    /* Probable PsyQ macro: setSprt() */
      *(undefined *)((int)puVar6 + 7) = 100;
      *(undefined *)((int)puVar6 + 6) = uVar1;
      uVar1 = 0x66;
      if (*(char *)((int)param_1 + 7) == '\0') {
        uVar1 = 100;
      }
      *(undefined *)((int)puVar6 + 7) = uVar1;
      iVar2 = DAT_800dd9dc;
      *puVar6 = *(uint *)(*(short *)(*(int *)(DAT_800dd9dc + 0x2c) + 0xe) * 4 + param_2) | 0x4000000
      ;
      *(uint *)(*(short *)(*(int *)(iVar2 + 0x2c) + 0xe) * 4 + param_2) = (uint)puVar6 & 0xffffff;
    }
  }
  return param_1 + 0xe;
}



/* 800db254 */
/* unresolved. Purpose unresolved */


ushort * overlay_1_entry_800db254(ushort *param_1,int param_2)

{
  int iVar1;
  uint *puVar2;
  uint *puVar3;
  
  puVar3 = *(uint **)(DAT_800dd9dc + 4);
  *(uint **)(DAT_800dd9dc + 4) = puVar3 + 3;
  func_0x800ac7f8(puVar3,0,0,
                  (*(byte *)((int)param_1 + 7) & 3) << 5 | (int)((short)(param_1[1] & 0x100) >> 4) |
                  (*param_1 & 0x3ff) >> 6 | (int)(short)(param_1[1] & 0x200) << 2,0);
  iVar1 = DAT_800dd9dc;
                    /* Probable PsyQ macro: addPrim(). */
  *puVar3 = *puVar3 & 0xff000000 |
            *(uint *)(*(short *)(*(int *)(DAT_800dd9dc + 0x2c) + 0xe) * 4 + param_2) & 0xffffff;
  puVar2 = (uint *)(*(short *)(*(int *)(iVar1 + 0x2c) + 0xe) * 4 + param_2);
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar3 & 0xffffff;
  return param_1 + 6;
}



/* 800db374 */
/* unresolved. Purpose unresolved */


undefined4 * overlay_1_entry_800db374(undefined4 *param_1,int param_2,int param_3)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  undefined4 *puVar5;
  undefined uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  short sVar10;
  uint uVar11;
  short sVar12;
  uint uVar13;
  short sVar14;
  uint uVar15;
  short sVar16;
  uint *puVar17;
  uint uVar18;
  
  iVar7 = DAT_800dd9dc;
  if ((*(short *)(param_1 + 6) == 0) ||
     (*(ushort *)((int)param_1 + 0x1a) ==
      (ushort)*(byte *)(*(int *)(DAT_800dd9dc + 0x4c) + (int)*(short *)(param_1 + 6)))) {
    puVar17 = *(uint **)(DAT_800dd9dc + 4);
    uVar18 = 0;
    *(uint **)(DAT_800dd9dc + 4) = puVar17 + 10;
    puVar5 = DAT_800dd9d8;
    cVar1 = *(char *)((int)param_1 + 7);
    if (cVar1 != -1) {
      uVar18 = (uint)*(byte *)((int)param_1 + 7);
    }
    *DAT_800dd9d8 = *param_1;
    puVar5[1] = param_1[5];
    iVar7 = (*(code *)(&PTR_FUN_800dd924)[*(short *)(*(int *)(iVar7 + 0x2c) + 10)])();
    if (iVar7 != 0) {
      iVar7 = 2;
      if (*(char *)((int)param_1 + 0x1e) == '\0') {
        iVar7 = 4;
      }
      if (*(short *)(param_1 + 5) < 0) {
        iVar9 = (int)*(short *)(param_1 + 3);
        iVar8 = iVar9;
        if (iVar9 < 0) {
          iVar8 = iVar9 + 0x3f;
        }
        sVar12 = (short)((uint)((iVar9 + (iVar8 >> 6) * -0x40) * 0x10000) >> 0x10) * (short)iVar7 +
                 -1;
      }
      else {
        iVar9 = (int)*(short *)(param_1 + 3);
        iVar8 = iVar9;
        if (iVar9 < 0) {
          iVar8 = iVar9 + 0x3f;
        }
        sVar12 = (short)((uint)((iVar9 + (iVar8 >> 6) * -0x40) * 0x10000) >> 0x10) * (short)iVar7;
      }
      if (*(short *)((int)param_1 + 0x16) < 0) {
        iVar8 = (int)*(short *)((int)param_1 + 0xe);
        if (iVar8 < 0) {
          iVar8 = iVar8 + 0xff;
        }
        sVar10 = *(short *)((int)param_1 + 0xe) + (short)((uint)iVar8 >> 8) * -0x100 + -1;
      }
      else {
        iVar8 = (int)*(short *)((int)param_1 + 0xe);
        if (iVar8 < 0) {
          iVar8 = iVar8 + 0xff;
        }
        sVar10 = *(short *)((int)param_1 + 0xe) + (short)((uint)iVar8 >> 8) * -0x100;
      }
      sVar16 = (short)(*(short *)(param_1 + 4) * iVar7) + -1;
      if ((int)*(short *)(param_1 + 5) == *(short *)(param_1 + 4) * iVar7) {
        sVar16 = *(short *)(param_1 + 5);
      }
      sVar14 = *(short *)((int)param_1 + 0x12) + -1;
      if (*(short *)((int)param_1 + 0x16) == *(short *)((int)param_1 + 0x12)) {
        sVar14 = *(short *)((int)param_1 + 0x12);
      }
      if ((int)sVar12 + (int)sVar16 == 0x100) {
        sVar16 = sVar16 + -1;
      }
      if ((int)sVar10 + (int)sVar14 == 0x100) {
        sVar14 = sVar14 + -1;
      }
      *(undefined *)(puVar17 + 1) = *(undefined *)(param_1 + 1);
      *(undefined *)((int)puVar17 + 5) = *(undefined *)((int)param_1 + 5);
      uVar6 = *(undefined *)((int)param_1 + 6);
      *(undefined *)((int)puVar17 + 3) = 9;
                    /* Probable PsyQ macro: setPolyFT4() */
      *(undefined *)((int)puVar17 + 7) = 0x2c;
      *(undefined *)((int)puVar17 + 6) = uVar6;
      if (cVar1 == -1) {
        uVar6 = 0x2c;
      }
      else {
        uVar6 = 0x2e;
      }
      *(undefined *)((int)puVar17 + 7) = uVar6;
      uVar13 = (uint)sVar12;
      uVar15 = (int)sVar10 << 8;
                    /* Probable PsyQ macro: get/setClut(), with pattern: y << 6 | x >> 4 & 0x3f. */
      uVar11 = ((int)sVar10 + (int)sVar14) * 0x100;
      puVar17[3] = uVar13 | uVar15 |
                   ((int)*(short *)((int)param_1 + 10) << 6 | *(ushort *)(param_1 + 2) >> 4 & 0x3f)
                   << 0x10;
      bVar2 = *(byte *)((int)param_1 + 0x1e);
      uVar3 = *(ushort *)((int)param_1 + 0xe);
      uVar4 = *(ushort *)(param_1 + 3);
      puVar17[7] = uVar13 | uVar11;
      puVar17[9] = uVar13 + (int)sVar16 | uVar11;
      puVar17[5] = uVar13 + (int)sVar16 | uVar15 |
                   ((bVar2 & 3) << 7 | (uVar18 & 3) << 5 | (int)((short)(uVar3 & 0x100) >> 4) |
                    (uVar4 & 0x3ff) >> 6 | (int)(short)(uVar3 & 0x200) << 2) << 0x10;
      puVar5 = DAT_800dd9d8;
      puVar17[2] = ((int)*(short *)((int)DAT_800dd9d8 + 2) + (int)*(short *)(param_3 + 6)) * 0x10000
                   | (int)*(short *)DAT_800dd9d8 + (int)*(short *)(param_3 + 4) & 0xffffU;
      puVar17[4] = ((int)*(short *)((int)puVar5 + 2) + (int)*(short *)(param_3 + 6)) * 0x10000 |
                   (int)*(short *)puVar5 + (int)*(short *)(param_3 + 4) +
                   (int)*(short *)(puVar5 + 1) & 0xffffU;
      puVar17[6] = ((int)*(short *)((int)puVar5 + 2) + (int)*(short *)(param_3 + 6) +
                   (int)*(short *)((int)puVar5 + 6)) * 0x10000 |
                   (int)*(short *)puVar5 + (int)*(short *)(param_3 + 4) & 0xffffU;
      puVar17[8] = ((int)*(short *)((int)puVar5 + 2) + (int)*(short *)(param_3 + 6) +
                   (int)*(short *)((int)puVar5 + 6)) * 0x10000 |
                   (int)*(short *)puVar5 + (int)*(short *)(param_3 + 4) +
                   (int)*(short *)(puVar5 + 1) & 0xffffU;
      iVar7 = DAT_800dd9dc;
      *puVar17 = *(uint *)(*(short *)(*(int *)(DAT_800dd9dc + 0x2c) + 0xe) * 4 + param_2) |
                 0x9000000;
      *(uint *)(*(short *)(*(int *)(iVar7 + 0x2c) + 0xe) * 4 + param_2) = (uint)puVar17 & 0xffffff;
    }
  }
  return param_1 + 8;
}



/* 800db834 */
/* unresolved. Purpose unresolved */


int overlay_1_entry_800db834(int param_1,int param_2)

{
  uint *puVar1;
  uint *puVar2;
  undefined2 uStack_20;
  undefined2 uStack_1e;
  undefined2 uStack_1c;
  undefined2 uStack_1a;
  
  puVar2 = *(uint **)(DAT_800dd9dc + 4);
  *(uint **)(DAT_800dd9dc + 4) = puVar2 + 3;
  uStack_20 = *(undefined2 *)(param_1 + 4);
  uStack_1e = *(undefined2 *)(param_1 + 6);
  uStack_1c = *(undefined2 *)(param_1 + 8);
  uStack_1a = *(undefined2 *)(param_1 + 10);
  func_0x800a8f20(puVar2,&uStack_20);
  *puVar2 = *puVar2 & 0xff000000 | *(uint *)(*(int *)(param_1 + 0x10) * 4 + param_2) & 0xffffff;
  puVar1 = (uint *)(*(int *)(param_1 + 0x10) * 4 + param_2);
  *puVar1 = *puVar1 & 0xff000000 | (uint)puVar2 & 0xffffff;
  return param_1 + 0x14;
}



/* 800db83c */
/* unresolved. Purpose unresolved */


int overlay_1_entry_800db83c(int param_1,int param_2)

{
  int in_v1;
  uint *puVar1;
  uint *puVar2;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  
  puVar2 = *(uint **)(in_v1 + 4);
  *(uint **)(in_v1 + 4) = puVar2 + 3;
  local_20 = *(undefined2 *)(param_1 + 4);
  local_1e = *(undefined2 *)(param_1 + 6);
  local_1c = *(undefined2 *)(param_1 + 8);
  local_1a = *(undefined2 *)(param_1 + 10);
  func_0x800a8f20(puVar2,&local_20);
                    /* Probable PsyQ macro: addPrim(). */
  *puVar2 = *puVar2 & 0xff000000 | *(uint *)(*(int *)(param_1 + 0x10) * 4 + param_2) & 0xffffff;
  puVar1 = (uint *)(*(int *)(param_1 + 0x10) * 4 + param_2);
  *puVar1 = *puVar1 & 0xff000000 | (uint)puVar2 & 0xffffff;
  return param_1 + 0x14;
}



/* 800db910 */
/* upstream candidate. body: *(int *)(DAT_800dd9dc + 0x2c) = param_1; return param_1 + 0x10; */


int overlay_1_o1_clip_select_800db910(int param_1)

{
  *(int *)(DAT_800dd9dc + 0x2c) = param_1;
  return param_1 + 0x10;
}



/* 800db928 */
/* unresolved. Purpose unresolved */


undefined4 * overlay_1_entry_800db928(undefined4 *param_1,int param_2,int param_3)

{
  undefined4 *puVar1;
  undefined uVar2;
  int iVar3;
  uint *puVar4;
  uint *puVar5;
  
  iVar3 = DAT_800dd9dc;
  puVar1 = DAT_800dd9d8;
  if ((*(short *)(param_1 + 3) == 0) ||
     (*(ushort *)((int)param_1 + 0xe) ==
      (ushort)*(byte *)(*(int *)(DAT_800dd9dc + 0x4c) + (int)*(short *)(param_1 + 3)))) {
    puVar5 = *(uint **)(DAT_800dd9dc + 4);
    *(uint **)(DAT_800dd9dc + 4) = puVar5 + 4;
    *puVar1 = *param_1;
    puVar1[1] = param_1[1];
    iVar3 = (*(code *)(&PTR_FUN_800dd924)[*(short *)(*(int *)(iVar3 + 0x2c) + 10)])();
    puVar1 = DAT_800dd9d8;
    if (iVar3 != 0) {
      *(short *)(puVar5 + 2) = *(short *)DAT_800dd9d8 + *(short *)(param_3 + 4);
      *(short *)((int)puVar5 + 10) = *(short *)((int)puVar1 + 2) + *(short *)(param_3 + 6);
      *(short *)(puVar5 + 3) = *(short *)(puVar1 + 1) + *(short *)(param_3 + 4);
      *(short *)((int)puVar5 + 0xe) = *(short *)((int)puVar1 + 6) + *(short *)(param_3 + 6);
      *(undefined *)(puVar5 + 1) = *(undefined *)(param_1 + 2);
      *(undefined *)((int)puVar5 + 5) = *(undefined *)((int)param_1 + 9);
      uVar2 = *(undefined *)((int)param_1 + 10);
      *(undefined *)((int)puVar5 + 3) = 3;
                    /* Probable PsyQ macro: setLineF2() */
      *(undefined *)((int)puVar5 + 7) = 0x40;
      *(undefined *)((int)puVar5 + 6) = uVar2;
      uVar2 = 0x42;
      if (*(char *)((int)param_1 + 0xb) == '\0') {
        uVar2 = 0x40;
      }
      *(undefined *)((int)puVar5 + 7) = uVar2;
      iVar3 = DAT_800dd9dc;
                    /* Probable PsyQ macro: addPrim(). */
      *puVar5 = *puVar5 & 0xff000000 |
                *(uint *)(*(short *)(*(int *)(DAT_800dd9dc + 0x2c) + 0xe) * 4 + param_2) & 0xffffff;
      puVar4 = (uint *)(*(short *)(*(int *)(iVar3 + 0x2c) + 0xe) * 4 + param_2);
      *puVar4 = *puVar4 & 0xff000000 | (uint)puVar5 & 0xffffff;
    }
  }
  return param_1 + 5;
}



/* 800dbb30 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800dbb30(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined2 local_48;
  undefined2 local_46;
  undefined2 local_44;
  undefined2 local_42;
  undefined2 local_40;
  undefined2 local_3e;
  undefined2 local_3c;
  undefined2 local_3a;
  undefined local_38;
  undefined local_37;
  undefined local_36;
  undefined local_35;
  undefined local_34;
  undefined local_33;
  undefined local_32;
  undefined local_30;
  undefined local_2f;
  undefined local_2e;
  undefined local_2c;
  undefined local_2b;
  undefined local_2a;
  
  local_44 = 0x5f;
  local_3c = 0x5f;
  local_48 = 0x5a;
  local_40 = 0x5a;
  local_35 = 0;
  local_46 = 0xd5;
  local_42 = 0xd5;
  local_3e = 0x17d;
  local_3a = 0x17d;
  local_38 = 0;
  local_37 = 0;
  local_36 = 0;
  local_34 = 0;
  local_33 = 0;
  local_32 = 0;
  local_30 = 0xff;
  local_2f = 0;
  local_2e = 0;
  local_2c = 0xff;
  local_2b = 0;
  local_2a = 0;
  uVar2 = overlay_1_entry_800d94c4(&local_48,*(undefined4 *)(DAT_800dd9d0 + 8),
                       *(undefined4 *)(DAT_800dd9dc + 0x10));
  iVar1 = DAT_800dd9d0;
  *(undefined4 *)(DAT_800dd9d0 + 8) = uVar2;
  local_44 = 0x6b;
  local_3c = 0x6b;
  local_48 = 0x66;
  local_46 = 0xd5;
  local_42 = 0xd5;
  local_40 = 0x66;
  local_3e = 0x17d;
  local_3a = 0x17d;
  local_30 = 0;
  local_2f = 0xff;
  local_2e = 0;
  local_2c = 0;
  local_2b = 0xff;
  local_2a = 0;
  uVar2 = overlay_1_entry_800d94c4(&local_48,*(undefined4 *)(iVar1 + 8),*(undefined4 *)(DAT_800dd9dc + 0x10));
  iVar1 = DAT_800dd9d0;
  *(undefined4 *)(DAT_800dd9d0 + 8) = uVar2;
  local_44 = 0x76;
  local_3c = 0x76;
  local_48 = 0x71;
  local_46 = 0xd5;
  local_42 = 0xd5;
  local_40 = 0x71;
  local_3e = 0x17d;
  local_3a = 0x17d;
  local_30 = 0;
  local_2f = 0;
  local_2e = 0xff;
  local_2c = 0;
  local_2b = 0;
  local_2a = 0xff;
  uVar2 = overlay_1_entry_800d94c4(&local_48,*(undefined4 *)(iVar1 + 8),*(undefined4 *)(DAT_800dd9dc + 0x10));
  iVar1 = DAT_800dd9d0;
  *(undefined4 *)(DAT_800dd9d0 + 8) = uVar2;
  local_44 = 0x86;
  local_3c = 0x86;
  local_48 = 0x81;
  local_46 = 0xd5;
  local_42 = 0xd5;
  local_40 = 0x81;
  local_3e = 0x17d;
  local_3a = 0x17d;
  local_30 = 0xff;
  local_2f = 0xff;
  local_2e = 0xff;
  local_2c = 0xff;
  local_2b = 0xff;
  local_2a = 0xff;
  uVar2 = overlay_1_entry_800d94c4(&local_48,*(undefined4 *)(iVar1 + 8),*(undefined4 *)(DAT_800dd9dc + 0x10));
  *(undefined4 *)(DAT_800dd9d0 + 8) = uVar2;
  return;
}



/* 800dbd20 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800dbd20(short param_1,short param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  short local_28;
  short local_26;
  short local_24;
  short local_22;
  undefined local_20;
  undefined local_1f;
  undefined local_1e;
  undefined local_1d;
  short local_18;
  short local_16 [3];
  
  overlay_1_t1_prim_mode_800d7d08(4);
  overlay_1_entry_800d7c88(2);
  overlay_1_entry_800d7ce4(1,0x1e,0x28);
  uVar2 = overlay_1_t1_fade_value_800da8bc(0xf);
  overlay_1_entry_800d7cd4(uVar2);
  overlay_1_entry_800d7c60(0x80,0x80,0x80);
  overlay_1_entry_800d7c40((int)param_1,(int)param_2);
  uVar2 = overlay_1_entry_800d5970(param_3);
  overlay_1_t1_printf_800d8aa0(uVar2);
  if ((*(uint *)(DAT_800dd9dc + 0x54) & 4) != 0) {
    local_1d = 0;
    local_20 = 0x28;
    local_1f = 0x28;
    local_1e = 0x28;
    overlay_1_o1_text_origin_get_800d8094(&local_18,local_16);
    local_28 = local_18;
    local_24 = local_18 + 8;
    local_26 = local_16[0];
    local_22 = local_16[0];
    uVar2 = overlay_1_entry_800d90e8(&local_28,*(undefined4 *)(DAT_800dd9d0 + 8),
                         *(undefined4 *)(DAT_800dd9dc + 0x10));
    iVar1 = DAT_800dd9d0;
    *(undefined4 *)(DAT_800dd9d0 + 8) = uVar2;
    local_26 = local_16[0] + 9;
    local_28 = local_18;
    local_24 = local_18 + 8;
    local_22 = local_26;
    uVar2 = overlay_1_entry_800d90e8(&local_28,*(undefined4 *)(iVar1 + 8),*(undefined4 *)(DAT_800dd9dc + 0x10));
    iVar1 = DAT_800dd9d0;
    *(undefined4 *)(DAT_800dd9d0 + 8) = uVar2;
    local_26 = local_16[0] + 0x12;
    local_28 = local_18;
    local_24 = local_18 + 8;
    local_22 = local_26;
    uVar2 = overlay_1_entry_800d90e8(&local_28,*(undefined4 *)(iVar1 + 8),*(undefined4 *)(DAT_800dd9dc + 0x10));
    iVar1 = DAT_800dd9d0;
    *(undefined4 *)(DAT_800dd9d0 + 8) = uVar2;
    local_26 = local_16[0];
    local_22 = local_16[0] + 0x12;
    local_28 = local_18;
    local_24 = local_18;
    uVar2 = overlay_1_entry_800d90e8(&local_28,*(undefined4 *)(iVar1 + 8),*(undefined4 *)(DAT_800dd9dc + 0x10));
    iVar1 = DAT_800dd9d0;
    *(undefined4 *)(DAT_800dd9d0 + 8) = uVar2;
    local_28 = local_18 + 4;
    local_26 = local_16[0];
    local_22 = local_16[0] + 0x12;
    local_24 = local_28;
    uVar2 = overlay_1_entry_800d90e8(&local_28,*(undefined4 *)(iVar1 + 8),*(undefined4 *)(DAT_800dd9dc + 0x10));
    iVar1 = DAT_800dd9d0;
    *(undefined4 *)(DAT_800dd9d0 + 8) = uVar2;
    local_28 = local_18 + 8;
    local_26 = local_16[0];
    local_22 = local_16[0] + 0x12;
    local_24 = local_28;
    uVar2 = overlay_1_entry_800d90e8(&local_28,*(undefined4 *)(iVar1 + 8),*(undefined4 *)(DAT_800dd9dc + 0x10));
    *(undefined4 *)(DAT_800dd9d0 + 8) = uVar2;
  }
  return;
}



/* 800dbf6c */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800dbf6c(undefined2 param_1,undefined2 param_2,int param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_800dd9dc;
  *(undefined2 *)(DAT_800dd9dc + 0x50) = param_1;
  *(undefined2 *)(iVar1 + 0x52) = param_2;
  if (param_3 == 1) {
    uVar2 = *(uint *)(iVar1 + 0x54) | 1;
  }
  else {
    uVar2 = *(uint *)(iVar1 + 0x54) & 0xfffffffe;
  }
  *(uint *)(iVar1 + 0x54) = uVar2;
  if (param_4 == 1) {
    *(uint *)(DAT_800dd9dc + 0x54) = *(uint *)(DAT_800dd9dc + 0x54) | 4;
    return;
  }
  *(uint *)(DAT_800dd9dc + 0x54) = *(uint *)(DAT_800dd9dc + 0x54) & 0xfffffffb;
  return;
}



/* 800dbfe4 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800dbfe4(void)

{
  if ((*(uint *)(DAT_800dd9dc + 0x54) & 1) != 0) {
    overlay_1_entry_800dbd20((int)*(short *)(DAT_800dd9dc + 0x50),(int)*(short *)(DAT_800dd9dc + 0x52),0);
  }
  return;
}



/* 800dbfec */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800dbfec(void)

{
  int in_v1;
  
  if ((*(uint *)(in_v1 + 0x54) & 1) != 0) {
    overlay_1_entry_800dbd20((int)*(short *)(in_v1 + 0x50),(int)*(short *)(in_v1 + 0x52),0);
  }
  return;
}


