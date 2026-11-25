/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 80134098 */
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
      iVar2 = unaff_s3 * 2 + DAT_801948d8;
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
          *(ushort *)(unaff_s4 * 0x10 + DAT_801948d8 + 2) = uVar3 | uVar4;
        }
        if ((unaff_s2 != 0) || ((unaff_s1 & 0x80) != 0)) {
          _spu_FsetRXXa(unaff_s3 | 3,unaff_s0[7]);
        }
        if ((unaff_s2 != 0) || ((unaff_s1 & 0x10000) != 0)) {
          _spu_FsetRXXa(unaff_s3 | 7,unaff_s0[8]);
        }
        if ((unaff_s2 != 0) || ((unaff_s1 & 0x20000) != 0)) {
          *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 8) =
               *(undefined2 *)((int)unaff_s0 + 0x3a);
        }
        if ((unaff_s2 != 0) || ((unaff_s1 & 0x40000) != 0)) {
          *(undefined2 *)(unaff_s4 * 0x10 + DAT_801948d8 + 10) = *(undefined2 *)(unaff_s0 + 0xf);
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
          iVar2 = unaff_s4 * 0x10 + DAT_801948d8;
          *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & 0xff | (ushort)((uVar5 | uVar6) << 8);
        }
        if ((unaff_s2 != 0) || ((unaff_s1 & 0x1000) != 0)) {
          uVar5 = (uint)*(ushort *)((int)unaff_s0 + 0x32);
          if (0xf < uVar5) {
            uVar5 = 0xf;
          }
          iVar2 = unaff_s4 * 0x10 + DAT_801948d8;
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



/* 801341d8 */
/* existing catalogue symbol. loop */


void S_SVA_OBJ_5C0(void)

{
  int param_5;
  
  for (; param_5 < 2; param_5 = param_5 + 1) {
  }
  return;
}



/* 80134218 */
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
  return (uint)(((int)((uint)*(ushort *)(&DAT_80194d48 + ((iVar3 << 0x10) >> 0xf)) *
                      (uint)*(ushort *)(&DAT_80194d60 + (param_4 + param_2 & 0x7fU) * 2)) >> 0x10) +
               (1 << (uVar2 - 1 & 0x1f))) >> (uVar2 & 0x1f) & 0xffff;
}



/* 801342e0 */
/* existing catalogue symbol. visible returns param_2 / body: return param_2; */


undefined2 S_N2P_OBJ_C8(undefined4 param_1,undefined2 param_2)

{
  return param_2;
}



/* 801342e8 */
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
  puVar4 = &DAT_80194d5e;
  do {
    if ((uint)*puVar4 <= (uVar1 & 0xffff)) {
      uVar5 = S_N2P_OBJ_158();
      return uVar5;
    }
    iVar3 = iVar3 + -1;
    puVar4 = puVar4 + -1;
  } while (-1 < iVar3);
  if (*(ushort *)(&DAT_80194d48 + (in_t2 & 0xffff) * 2) == 0) {
    trap(0x1c00);
  }
  iVar3 = 0x7f;
  puVar4 = &DAT_80194e5e;
  do {
    if ((uint)*puVar4 <=
        (((uVar1 & 0xffff) << 0xf) / (uint)*(ushort *)(&DAT_80194d48 + (in_t2 & 0xffff) * 2) &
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



/* 80134370 */
/* existing catalogue symbol. loop / invokes S_N2P_OBJ_1C0, trap */


uint S_N2P_OBJ_158(int param_1,int param_2,uint param_3)

{
  uint uVar1;
  ushort *puVar2;
  int iVar3;
  int in_t1;
  uint in_t2;
  int in_t3;
  
  if (*(ushort *)(&DAT_80194d48 + (in_t2 & 0xffff) * 2) == 0) {
    trap(0x1c00);
  }
  iVar3 = 0x7f;
  puVar2 = &DAT_80194e5e;
  do {
    if ((uint)*puVar2 <=
        (((param_3 & 0xffff) << 0xf) / (uint)*(ushort *)(&DAT_80194d48 + (in_t2 & 0xffff) * 2) &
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



/* 801343d8 */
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



/* 80134418 */
/* existing catalogue symbol. body: *envx = *(short *)(vNum * 0x10 + DAT_801948d8 + 0xc); return; */


void SpuGetVoiceEnvelope(int vNum,short *envx)

{
  *envx = *(short *)(vNum * 0x10 + DAT_801948d8 + 0xc);
  return;
}



/* 80134438 */
/* unresolved. body: FUN_80134c00(); return; */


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

void loader_entry_80134438(void)

{
  loader_entry_80134c00();
  return;
}



/* 80134458 */
/* unresolved. invokes PadStartCom / body: PadStartCom(); return; */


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

void loader_entry_80134458(void)

{
  PadStartCom();
  return;
}



/* 80134478 */
/* unresolved. invokes PadStopCom / body: PadStopCom(); return; */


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

void loader_entry_80134478(void)

{
  PadStopCom();
  return;
}



/* 80134498 */
/* unresolved. Purpose unresolved */


bool loader_entry_80134498(int param_1)

{
  bool bVar1;
  
  if (DAT_80194ef4 == 0) {
    bVar1 = false;
  }
  else {
    bVar1 = *(char *)((param_1 >> 4) * 0xf0 + DAT_80194edc + 0xe8) == '\b';
  }
  return bVar1;
}



/* 801344e4 */
/* unresolved. indirect call expression / visible returns 1, 4 */


undefined loader_entry_801344e4(void)

{
  byte bVar1;
  int iVar2;
  
  iVar2 = (*DAT_80194ebc)();
  if (((*(uint *)(iVar2 + 0x34) & 0xffff0000) != 0) ||
     (((iVar2 != *(int *)(iVar2 + 0x10) && (*(char *)(iVar2 + 0x38) != '\0')) ||
      (**(char **)(iVar2 + 0x30) != '\0')))) {
    bVar1 = *(byte *)(iVar2 + 0x49);
    if (bVar1 == 3) {
      return 1;
    }
    if (bVar1 < 4) {
      if (bVar1 == 2) {
        return 1;
      }
    }
    else if (bVar1 == 6) {
      return 4;
    }
  }
  return *(undefined *)(iVar2 + 0x49);
}



/* 801344ec */
/* unresolved. indirect call expression / visible returns 1, 4 */


undefined loader_entry_801344ec(void)

{
  byte bVar1;
  code *in_v0;
  int iVar2;
  
  iVar2 = (*in_v0)();
  if (((*(uint *)(iVar2 + 0x34) & 0xffff0000) != 0) ||
     (((iVar2 != *(int *)(iVar2 + 0x10) && (*(char *)(iVar2 + 0x38) != '\0')) ||
      (**(char **)(iVar2 + 0x30) != '\0')))) {
    bVar1 = *(byte *)(iVar2 + 0x49);
    if (bVar1 == 3) {
      return 1;
    }
    if (bVar1 < 4) {
      if (bVar1 == 2) {
        return 1;
      }
    }
    else if (bVar1 == 6) {
      return 4;
    }
  }
  return *(undefined *)(iVar2 + 0x49);
}



/* 801345a4 */
/* unresolved. indirect call expression */


uint loader_entry_801345a4(undefined4 param_1,int param_2,int param_3)

{
  int *piVar1;
  uint uVar2;
  
  piVar1 = (int *)(*DAT_80194ebc)();
  if (param_2 == 3) {
    uVar2 = (uint)*(byte *)(piVar1 + 0x39);
  }
  else if (param_2 < 4) {
    if (param_2 == 1) {
      uVar2 = (uint)*(byte *)(piVar1 + 0x3a);
    }
    else {
      uVar2 = 0;
      if (param_2 == 2) {
        uVar2 = (uint)*(ushort *)((int)piVar1 + 0xe6);
      }
    }
  }
  else if (param_2 == 4) {
    if (param_3 < 0) {
      uVar2 = (uint)*(byte *)((int)piVar1 + 0xe3);
    }
    else if (param_3 < (int)(uint)*(byte *)((int)piVar1 + 0xe3)) {
      uVar2 = (uint)*(ushort *)(param_3 * 2 + *piVar1);
    }
    else {
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 0;
    if (param_2 == 100) {
      uVar2 = piVar1[0x13];
    }
  }
  return uVar2;
}



/* 801345ac */
/* unresolved. indirect call expression */


uint loader_entry_801345ac(undefined4 param_1,int param_2,int param_3)

{
  code *in_v0;
  int *piVar1;
  uint uVar2;
  
  piVar1 = (int *)(*in_v0)();
  if (param_2 == 3) {
    uVar2 = (uint)*(byte *)(piVar1 + 0x39);
  }
  else if (param_2 < 4) {
    if (param_2 == 1) {
      uVar2 = (uint)*(byte *)(piVar1 + 0x3a);
    }
    else {
      uVar2 = 0;
      if (param_2 == 2) {
        uVar2 = (uint)*(ushort *)((int)piVar1 + 0xe6);
      }
    }
  }
  else if (param_2 == 4) {
    if (param_3 < 0) {
      uVar2 = (uint)*(byte *)((int)piVar1 + 0xe3);
    }
    else if (param_3 < (int)(uint)*(byte *)((int)piVar1 + 0xe3)) {
      uVar2 = (uint)*(ushort *)(param_3 * 2 + *piVar1);
    }
    else {
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 0;
    if (param_2 == 100) {
      uVar2 = piVar1[0x13];
    }
  }
  return uVar2;
}



/* 8013469c */
/* unresolved. switch dispatch / indirect call expression */


undefined loader_entry_8013469c(undefined4 param_1,int param_2,undefined4 param_3)

{
  undefined uVar1;
  int iVar2;
  undefined *puVar3;
  
  iVar2 = (*DAT_80194ebc)();
  if (param_2 < 0) {
    uVar1 = *(undefined *)(iVar2 + 0xe9);
  }
  else {
    if (param_2 < (int)(uint)*(byte *)(iVar2 + 0xe9)) {
      puVar3 = (undefined *)(*(int *)(iVar2 + 4) + param_2 * 5);
      switch(param_3) {
      case 1:
        return *puVar3;
      case 2:
        return puVar3[1];
      case 3:
        return puVar3[2];
      case 4:
        return puVar3[3];
      case 5:
        return puVar3[4];
      }
    }
    uVar1 = 0;
  }
  return uVar1;
}



/* 801346a4 */
/* unresolved. switch dispatch / indirect call expression */


undefined loader_entry_801346a4(undefined4 param_1,int param_2,undefined4 param_3)

{
  undefined uVar1;
  code *in_v0;
  int iVar2;
  undefined *puVar3;
  
  iVar2 = (*in_v0)();
  if (param_2 < 0) {
    uVar1 = *(undefined *)(iVar2 + 0xe9);
  }
  else {
    if (param_2 < (int)(uint)*(byte *)(iVar2 + 0xe9)) {
      puVar3 = (undefined *)(*(int *)(iVar2 + 4) + param_2 * 5);
      switch(param_3) {
      case 1:
        return *puVar3;
      case 2:
        return puVar3[1];
      case 3:
        return puVar3[2];
      case 4:
        return puVar3[3];
      case 5:
        return puVar3[4];
      }
    }
    uVar1 = 0;
  }
  return uVar1;
}



/* 80134770 */
/* unresolved. indirect call expression */


byte loader_entry_80134770(undefined4 param_1,int param_2,int param_3)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  
  iVar2 = (*DAT_80194ebc)();
  if (param_2 < 0) {
    bVar1 = *(byte *)(iVar2 + 0xea);
  }
  else if (param_2 < (int)(uint)*(byte *)(iVar2 + 0xea)) {
    pbVar3 = (byte *)(*(int *)(iVar2 + 8) + param_2 * 8);
    if (param_3 < 0) {
      bVar1 = *pbVar3;
    }
    else {
      bVar1 = 0;
      if (param_3 < (int)(uint)*pbVar3) {
        bVar1 = *(byte *)(*(int *)(pbVar3 + 4) + param_3);
      }
    }
  }
  else {
    bVar1 = 0;
  }
  return bVar1;
}



/* 80134778 */
/* unresolved. indirect call expression */


byte loader_entry_80134778(undefined4 param_1,int param_2,int param_3)

{
  byte bVar1;
  code *in_v0;
  int iVar2;
  byte *pbVar3;
  
  iVar2 = (*in_v0)();
  if (param_2 < 0) {
    bVar1 = *(byte *)(iVar2 + 0xea);
  }
  else if (param_2 < (int)(uint)*(byte *)(iVar2 + 0xea)) {
    pbVar3 = (byte *)(*(int *)(iVar2 + 8) + param_2 * 8);
    if (param_3 < 0) {
      bVar1 = *pbVar3;
    }
    else {
      bVar1 = 0;
      if (param_3 < (int)(uint)*pbVar3) {
        bVar1 = *(byte *)(*(int *)(pbVar3 + 4) + param_3);
      }
    }
  }
  else {
    bVar1 = 0;
  }
  return bVar1;
}



/* 80134818 */
/* unresolved. indirect call expression */


void loader_entry_80134818(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  uVar1 = (*DAT_80194ebc)();
  loader_entry_80135c1c(uVar1,param_2);
  return;
}



/* 80134820 */
/* unresolved. indirect call expression */


void loader_entry_80134820(undefined4 param_1,undefined4 param_2)

{
  code *in_v0;
  undefined4 uVar1;
  
  uVar1 = (*in_v0)();
  loader_entry_80135c1c(uVar1,param_2);
  return;
}



/* 80134850 */
/* unresolved. indirect call expression */


void loader_entry_80134850(undefined4 param_1,undefined param_2,undefined param_3)

{
  undefined4 uVar1;
  
  uVar1 = (*DAT_80194ebc)();
  loader_entry_80135d68(uVar1,param_2,param_3);
  return;
}



/* 80134858 */
/* unresolved. indirect call expression */


void loader_entry_80134858(undefined4 param_1,undefined param_2,undefined param_3)

{
  code *in_v0;
  undefined4 uVar1;
  
  uVar1 = (*in_v0)();
  loader_entry_80135d68(uVar1,param_2,param_3);
  return;
}



/* 80134898 */
/* unresolved. indirect call expression */


void loader_entry_80134898(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  uVar1 = (*DAT_80194ebc)();
  loader_entry_80135608(uVar1,param_2,param_3);
  return;
}



/* 801348a0 */
/* unresolved. indirect call expression */


void loader_entry_801348a0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  code *in_v0;
  undefined4 uVar1;
  
  uVar1 = (*in_v0)();
  loader_entry_80135608(uVar1,param_2,param_3);
  return;
}



/* 801348e8 */
/* unresolved. indirect call expression */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint loader_entry_801348e8(uint param_1)

{
  uint uVar1;
  
  uVar1 = DAT_80194efc << 1 | (uint)(DAT_80194ef8 == 0);
  if (uVar1 != param_1) {
    DAT_80194ee0 = 0;
    if ((param_1 & 1) == 0) {
      DAT_80194ef8 = 1;
    }
    else {
      DAT_80194ef8 = 0;
      if (0x95 < _DAT_801cedd8) {
        (*DAT_80194eac)(DAT_80194edc);
      }
      _DAT_801cedd8 = 0;
    }
    if ((param_1 & 2) == 0) {
      DAT_80194efc = 0;
    }
    else {
      DAT_80194efc = 1;
      if (0x95 < _DAT_801ceddc) {
        (*DAT_80194eac)(DAT_80194edc + 0xf0);
      }
      _DAT_801ceddc = 0;
    }
    DAT_80194ee0 = 1;
  }
  return uVar1;
}



/* 801348f8 */
/* unresolved. indirect call expression */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint loader_entry_801348f8(uint param_1)

{
  int in_v0;
  int in_v1;
  uint uVar1;
  
  uVar1 = in_v1 << 1 | (uint)(in_v0 == 0);
  if (uVar1 != param_1) {
    DAT_80194ee0 = 0;
    if ((param_1 & 1) == 0) {
      DAT_80194ef8 = 1;
    }
    else {
      DAT_80194ef8 = 0;
      if (0x95 < _DAT_801cedd8) {
        (*DAT_80194eac)(DAT_80194edc);
      }
      _DAT_801cedd8 = 0;
    }
    if ((param_1 & 2) == 0) {
      DAT_80194efc = 0;
    }
    else {
      DAT_80194efc = 1;
      if (0x95 < _DAT_801ceddc) {
        (*DAT_80194eac)(DAT_80194edc + 0xf0);
      }
      _DAT_801ceddc = 0;
    }
    DAT_80194ee0 = 1;
  }
  return uVar1;
}



/* 80134a00 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void loader_entry_80134a00(void)

{
  _DAT_801cedcc = loader_entry_80134a94;
  _DAT_801cedd0 = loader_entry_80134a2c;
  _DAT_801cedc8 = 0;
  _DAT_801cedd4 = 0;
  return;
}



/* 80134a2c */
/* unresolved. indirect call expression */


undefined4 loader_entry_80134a2c(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (((DAT_80194f08[1] & 1) != 0) && (uVar1 = 0, (*DAT_80194f08 & 1) != 0)) {
    if (DAT_80194ed0 != (code *)0x0) {
      (*DAT_80194ed0)();
    }
    uVar1 = 1;
  }
  return uVar1;
}



/* 80134a34 */
/* unresolved. indirect call expression */


undefined4 loader_entry_80134a34(void)

{
  undefined4 uVar1;
  uint *in_v1;
  
  uVar1 = 0;
  if (((in_v1[1] & 1) != 0) && (uVar1 = 0, (*in_v1 & 1) != 0)) {
    if (DAT_80194ed0 != (code *)0x0) {
      (*DAT_80194ed0)();
    }
    uVar1 = 1;
  }
  return uVar1;
}



/* 80134a94 */
/* unresolved. loop / indirect call expression / visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 loader_entry_80134a94(void)

{
  int iVar1;
  
  DAT_80194f10 = 1;
  if ((DAT_80194ef8 != 0) && (_DAT_801cedd8 < 0x96)) {
    _DAT_801cedd8 = _DAT_801cedd8 + 1;
  }
  if ((DAT_80194efc == 0) && (_DAT_801ceddc < 0x96)) {
    _DAT_801ceddc = _DAT_801ceddc + 1;
  }
  if ((DAT_80194ee0 != 0) && (DAT_80194ef8 <= DAT_80194efc)) {
    DAT_80194eec = 0;
    DAT_80194ee8 = DAT_80194ef8;
    iVar1 = loader_entry_80134d24(DAT_80194edc + DAT_80194ef8 * 0xf0);
    if (iVar1 == 0) {
      (*DAT_80194ea8)(0xffff);
    }
    DAT_80194ef0 = 0;
    if (DAT_80194ee8 <= DAT_80194efc) {
      do {
        loader_entry_80135058(DAT_80194edc + DAT_80194ee8 * 0xf0);
      } while (DAT_80194ee8 <= DAT_80194efc);
    }
    *(undefined2 *)(DAT_80194f0c + 0xe) = 0x88;
  }
  return 0;
}



/* 80134c00 */
/* unresolved. Purpose unresolved */


undefined4 loader_entry_80134c00(void)

{
  undefined4 uVar1;
  
  uVar1 = DAT_80194f10;
  DAT_80194f10 = 0;
  return uVar1;
}



/* 80134c14 */
/* existing catalogue symbol. indirect call expression / invokes ChangeClearRCnt, SysDeqIntRP, SysEnqIntRP */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void PadStartCom(void)

{
  undefined4 *puVar1;
  
  DAT_80194ee0 = 0;
  loader_entry_80125698();
  SysDeqIntRP(2,&DAT_801cedc8);
  SysEnqIntRP(2,&DAT_801cedc8);
  puVar1 = DAT_80194f08;
  *DAT_80194f08 = 0xfffffffe;
  puVar1[1] = puVar1[1] | 1;
  ChangeClearRCnt(3,0);
  loader_entry_8012d058();
  (*DAT_80194eac)(DAT_80194edc);
  (*DAT_80194eac)(DAT_80194edc + 0xf0);
  _DAT_801ceddc = 0;
  _DAT_801cedd8 = 0;
  DAT_80194ee0 = 1;
  return;
}



/* 80134ce0 */
/* existing catalogue symbol. invokes ChangeClearRCnt, SysDeqIntRP */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void PadStopCom(void)

{
  loader_entry_80125698();
  ChangeClearRCnt(3,1);
  SysDeqIntRP(2,&DAT_801cedc8);
  loader_entry_8012d058();
  return;
}



/* 80134d24 */
/* unresolved. loop / indirect call expression / visible returns 0, 1 */


undefined4 loader_entry_80134d24(int param_1)

{
  code *pcVar1;
  undefined *puVar2;
  int iVar3;
  undefined2 uVar4;
  undefined4 uVar5;
  
  puVar2 = DAT_80194f0c;
  *(undefined2 *)(DAT_80194f0c + 10) = 0x40;
  *(undefined2 *)(puVar2 + 10) = 0;
  *(undefined2 *)(puVar2 + 8) = 0xd;
  *(undefined2 *)(puVar2 + 0xe) = 0x88;
  uVar5 = 0x91;
  if (*(char *)(param_1 + 0xe8) == '\b') {
    uVar5 = 0x50;
  }
  loader_entry_80136558(uVar5);
  uVar4 = 0x1003;
  if (DAT_80194ee8 != 0) {
    uVar4 = 0x3003;
  }
  iVar3 = DAT_80194ee8 * 4;
  *(undefined2 *)(DAT_80194f0c + 10) = uVar4;
  iVar3 = *(int *)(&DAT_80194f00 + iVar3);
  pcVar1 = DAT_80194ec8;
  if (-1 < iVar3) {
    while (DAT_80194ec8 = pcVar1, 0 < iVar3) {
      iVar3 = *(int *)(&DAT_80194f00 + DAT_80194ee8 * 4) + -1;
      *(int *)(&DAT_80194f00 + DAT_80194ee8 * 4) = iVar3;
      (*DAT_80194ec8)(*(int *)(param_1 + 0xc) + iVar3 * 0xf0);
      pcVar1 = DAT_80194ec8;
      iVar3 = *(int *)(&DAT_80194f00 + DAT_80194ee8 * 4);
    }
    if (*(int *)(&DAT_80194f00 + DAT_80194ee8 * 4) == 0) {
      *(int *)(&DAT_80194f00 + DAT_80194ee8 * 4) = -1;
      (*pcVar1)(param_1);
      (*DAT_80194ecc)(param_1);
    }
  }
  puVar2 = DAT_80194f0c;
  if ((*(ushort *)(DAT_80194f0c + 4) & 0x200) != 0) {
    *(ushort *)(DAT_80194f0c + 10) = *(ushort *)(DAT_80194f0c + 10) | 0x10;
    if ((*(ushort *)(puVar2 + 4) & 0x200) != 0) {
      do {
        iVar3 = loader_entry_80136578();
      } while (iVar3 == 0);
      *DAT_80194f0c = 1;
      loader_entry_80136558(100);
      iVar3 = loader_entry_80135530();
      if (iVar3 == 0) {
        return 0;
      }
      loader_entry_801355c0();
      loader_entry_80136558(0x1ae);
      do {
        if ((*DAT_80194f08 & 0x80) != 0) {
          *DAT_80194f0c = 0x42;
          loader_entry_80136558();
          iVar3 = loader_entry_80135530();
          if (iVar3 == 0) {
            return 0;
          }
          loader_entry_801355c0();
          loader_entry_80136558(0x1ae);
          do {
            if ((*DAT_80194f08 & 0x80) != 0) {
              *DAT_80194f0c = 1;
              loader_entry_80136558();
              iVar3 = loader_entry_80135530();
              if (iVar3 == 0) {
                return 0;
              }
              loader_entry_801355c0();
              return 0;
            }
            iVar3 = loader_entry_80136578(0x3c);
          } while (iVar3 == 0);
          return 0;
        }
        iVar3 = loader_entry_80136578(0x3c);
      } while (iVar3 == 0);
      return 0;
    }
    *DAT_80194f08 = 0xffffff7f;
  }
  if (*(char *)(param_1 + 0x50) == '\0') {
    return 1;
  }
  if (*(char *)(param_1 + 0x36) != '\0') {
    return 0;
  }
  return 1;
}



/* 80135058 */
/* unresolved. indirect call expression */


void loader_entry_80135058(void)

{
  code **ppcVar1;
  int iVar2;
  
  ppcVar1 = (code **)(&PTR_FUN_80194f2c + DAT_80194eec);
  DAT_80194eec = DAT_80194eec + 1;
  iVar2 = (**ppcVar1)();
  if (iVar2 < 0) {
    (*DAT_80194ea8)();
  }
  else {
    if (DAT_80194eec != 0) {
      loader_entry_80136558(0x3c);
      iVar2 = loader_entry_80135530();
      if (iVar2 == 0) {
        (*DAT_80194ea8)(0xfffffffd);
      }
    }
    if (4 < DAT_80194eec) {
      DAT_80194eec = DAT_80194eec + -1;
    }
  }
  return;
}



/* 80135120 */
/* unresolved. loop / visible returns 0xffffffec */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint loader_entry_80135120(int param_1,int param_2)

{
  byte bVar1;
  ushort uVar2;
  byte bVar3;
  uint *puVar4;
  int iVar5;
  uint uVar6;
  undefined2 uVar7;
  
  puVar4 = DAT_80194f08;
  bVar3 = (byte)param_2;
  if (param_2 < 0) {
    bVar1 = *DAT_80194f0c;
    *(undefined *)(param_1 + 0x44) = 0xff;
    *(undefined *)(param_1 + 0x45) = 1;
    **(byte **)(param_1 + 0x40) = ~bVar3;
    uVar2 = *(ushort *)(DAT_80194f0c + 4);
    while ((uVar2 & 1) == 0) {
      uVar2 = *(ushort *)(DAT_80194f0c + 4);
    }
    do {
      iVar5 = loader_entry_80136578();
    } while (iVar5 == 0);
    *DAT_80194f0c = ~bVar3;
  }
  else {
    uVar7 = 0x88;
    if (((int)(uint)**(byte **)(param_1 + 0x3c) >> 4 == 8) &&
       (uVar7 = 0x88, 8 < *(byte *)(param_1 + 0x44))) {
      uVar7 = 0x22;
    }
    _DAT_801cedf8 = (uint)_DAT_1f801120;
    uVar2 = *(ushort *)(DAT_80194f0c + 4);
    _DAT_801cedfc = 0x1ae;
    while ((uVar2 & 2) == 0) {
      uVar2 = *(ushort *)(DAT_80194f0c + 4);
    }
    bVar1 = *DAT_80194f0c;
    *(undefined2 *)(DAT_80194f0c + 0xe) = uVar7;
    uVar6 = *puVar4;
    while ((uVar6 & 0x80) == 0) {
      iVar5 = loader_entry_80136578();
      if (iVar5 != 0) {
        return 0xffffffec;
      }
      uVar6 = *DAT_80194f08;
    }
    *DAT_80194f0c = bVar3;
    *(char *)(param_1 + 0x45) = *(char *)(param_1 + 0x45) + '\x01';
    *(byte *)(*(int *)(param_1 + 0x3c) + (uint)*(byte *)(param_1 + 0x44)) = bVar1;
    *(char *)(param_1 + 0x44) = *(char *)(param_1 + 0x44) + '\x01';
  }
  return (uint)bVar1;
}



/* 801352f8 */
/* unresolved. loop / visible returns 0xfffffffe */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint loader_entry_801352f8(int param_1,byte param_2)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  undefined2 uVar4;
  
  uVar4 = 0x88;
  if (((int)(uint)**(byte **)(param_1 + 0x3c) >> 4 == 8) && (8 < *(byte *)(param_1 + 0x44))) {
    uVar4 = 0x22;
  }
  do {
  } while ((*(ushort *)(DAT_80194f0c + 4) & 2) == 0);
  loader_entry_80136558(400);
  bVar1 = *DAT_80194f0c;
  if ((*(char *)(param_1 + 0x44) == '\0') && ((int)(uint)bVar1 >> 4 == 8)) {
    *(undefined2 *)(DAT_80194f0c + 0xe) = 0x22;
  }
  else {
    *(undefined2 *)(DAT_80194f0c + 0xe) = uVar4;
  }
  uVar2 = *DAT_80194f08;
  while( true ) {
    if ((uVar2 & 0x80) != 0) {
      if ((*(char *)(param_1 + 0xe8) != '\b') && (DAT_80194eec == 2)) {
        loader_entry_80136558(0x3c);
        do {
          iVar3 = loader_entry_80136578();
        } while (iVar3 == 0);
      }
      *DAT_80194f0c = param_2;
      *(char *)(param_1 + 0x45) = *(char *)(param_1 + 0x45) + '\x01';
      if (*(char *)(param_1 + 0x44) != -1) {
        *(byte *)(*(int *)(param_1 + 0x3c) + (uint)*(byte *)(param_1 + 0x44)) = bVar1;
      }
      *(char *)(param_1 + 0x44) = *(char *)(param_1 + 0x44) + '\x01';
      return (uint)bVar1;
    }
    uVar2 = (uint)_DAT_1f801120;
    if (uVar2 < _DAT_801cedf8) {
      if (_DAT_1f801128 == 0) {
        uVar2 = uVar2 + 0x10000;
      }
      else {
        uVar2 = _DAT_1f801128 + uVar2;
      }
    }
    uVar2 = uVar2 - _DAT_801cedf8;
    if ((_DAT_1f801124 & 0x200) == 0) {
      uVar2 = uVar2 >> 3;
    }
    if (_DAT_801cedfc <= uVar2) break;
    uVar2 = *DAT_80194f08;
  }
  return 0xfffffffe;
}



/* 80135530 */
/* unresolved. loop / visible returns 1, 0 */


undefined4 loader_entry_80135530(void)

{
  ushort uVar1;
  int iVar2;
  
  iVar2 = DAT_80194f0c;
  *DAT_80194f08 = 0xffffff7f;
  uVar1 = *(ushort *)(iVar2 + 4);
  while( true ) {
    if ((uVar1 & 0x80) == 0) {
      *(ushort *)(DAT_80194f0c + 10) = *(ushort *)(DAT_80194f0c + 10) | 0x10;
      return 1;
    }
    iVar2 = loader_entry_80136578();
    if (iVar2 != 0) break;
    uVar1 = *(ushort *)(DAT_80194f0c + 4);
  }
  return 0;
}



/* 801355c0 */
/* unresolved. loop */


void loader_entry_801355c0(void)

{
  do {
  } while ((*(ushort *)(DAT_80194f0c + 4) & 2) == 0);
  return;
}



/* 801355e8 */
/* existing catalogue symbol. body: (*(code *)&LAB_000000c0)(); return; */


void SysEnqIntRP(void)

{
  (*(code *)&LAB_000000c0)();
  return;
}



/* 801355f8 */
/* existing catalogue symbol. body: (*(code *)&LAB_000000c0)(); return; */


void SysDeqIntRP(void)

{
  (*(code *)&LAB_000000c0)();
  return;
}



/* 80135608 */
/* unresolved. body: *(undefined4 *)(param_1 + 0x28) = param_2; *(undefined *)(param_1 + 0x34) = param_3; return; */


void loader_entry_80135608(int param_1,undefined4 param_2,undefined param_3)

{
  *(undefined4 *)(param_1 + 0x28) = param_2;
  *(undefined *)(param_1 + 0x34) = param_3;
  return;
}



/* 80135614 */
/* unresolved. Purpose unresolved */


void loader_entry_80135614(int param_1,undefined param_2,undefined4 param_3,undefined param_4)

{
  *(undefined *)(param_1 + 0x36) = param_2;
  *(undefined4 *)(param_1 + 0x2c) = param_3;
  *(undefined *)(param_1 + 0x35) = param_4;
  return;
}



/* 80135624 */
/* unresolved. Purpose unresolved */


void loader_entry_80135624(int param_1)

{
  byte bVar1;
  
  bVar1 = *(byte *)(param_1 + 0x46);
  if (bVar1 == 3) {
    loader_entry_80135ee8(param_1,*(undefined *)(param_1 + 0xe4));
  }
  else if (bVar1 < 4) {
    if (bVar1 == 2) {
      loader_entry_80135ed4();
    }
  }
  else if (bVar1 == 4) {
    loader_entry_80135f28(param_1,*(undefined *)(param_1 + 0x47));
  }
  return;
}



/* 801356a8 */
/* unresolved. visible returns 1, 0 */


undefined4 loader_entry_801356a8(int param_1)

{
  byte bVar1;
  undefined uVar2;
  byte bVar3;
  int iVar4;
  
  bVar1 = *(byte *)(param_1 + 0x46);
  if (bVar1 == 3) {
    bVar1 = *(byte *)(*(int *)(param_1 + 0x3c) + 4);
    bVar3 = *(byte *)(*(int *)(param_1 + 0x3c) + 5);
    *(undefined *)(param_1 + 0x47) = 0;
    *(ushort *)(param_1 + 0xe6) = (ushort)bVar3 + (ushort)bVar1 * 0x100;
  }
  else {
    if (3 < bVar1) {
      if (bVar1 != 4) {
        return 1;
      }
      bVar3 = *(char *)(param_1 + 0x47) + 1;
      bVar1 = *(byte *)(*(int *)(param_1 + 0x3c) + 4);
      *(byte *)(param_1 + 0x47) = bVar3;
      *(uint *)(param_1 + 0xec) = *(int *)(param_1 + 0xec) + 8 + (bVar1 + 3 & 0x1fc);
      if (*(byte *)(param_1 + 0xea) <= bVar3) {
        iVar4 = loader_entry_801357f4(param_1);
        if (iVar4 < 0x81) {
          *(undefined *)(param_1 + 0x46) = 0xff;
          loader_entry_8013582c(param_1,param_1 + 99);
          *(undefined *)(param_1 + 0x46) = 2;
        }
        else {
          *(undefined *)(param_1 + 0x46) = 0xfe;
          *(undefined *)(param_1 + 0x49) = 2;
        }
      }
      return 0;
    }
    if (bVar1 != 2) {
      return 1;
    }
    *(undefined *)(param_1 + 0xe3) = *(undefined *)(*(int *)(param_1 + 0x3c) + 3);
    uVar2 = *(undefined *)(*(int *)(param_1 + 0x3c) + 4);
    *(undefined2 *)(param_1 + 0xe6) = 0;
    *(undefined *)(param_1 + 0xe4) = uVar2;
    *(undefined *)(param_1 + 0xe9) = *(undefined *)(*(int *)(param_1 + 0x3c) + 5);
    uVar2 = *(undefined *)(*(int *)(param_1 + 0x3c) + 6);
    *(undefined4 *)(param_1 + 0xec) = 0;
    *(undefined *)(param_1 + 0xea) = uVar2;
  }
  return 1;
}



/* 801357f4 */
/* unresolved. body: return ((int)(*(byte *)(param_1 + 0xe3) + 1) >> 1) * 4 + ((uint)*(byte *)(param_1 + 0xe9) * 5 + 3 & 0xffc) + 4 + *(int *)(param_1 + 0xec); */


int loader_entry_801357f4(int param_1)

{
  return ((int)(*(byte *)(param_1 + 0xe3) + 1) >> 1) * 4 +
         ((uint)*(byte *)(param_1 + 0xe9) * 5 + 3 & 0xffc) + 4 + *(int *)(param_1 + 0xec);
}



/* 8013582c */
/* unresolved. indirect call expression / visible returns 0, 1 */


undefined4 loader_entry_8013582c(int *param_1,int param_2)

{
  int iVar1;
  
  if (param_2 != 0) {
    if (param_1[1] != 0) {
      return 0;
    }
    iVar1 = (*DAT_80194ec4)();
    if (iVar1 == 0) {
      *(undefined *)((int)param_1 + 0x49) = 4;
      *(undefined *)((int)param_1 + 0x46) = 1;
      param_1[5] = (int)loader_entry_80135900;
      param_1[6] = (int)loader_entry_801359a8;
      iVar1 = (param_2 + 3 >> 2) * 4;
      *param_1 = iVar1;
      *(undefined *)((int)param_1 + 0x47) = 0;
      iVar1 = iVar1 + ((int)(*(byte *)((int)param_1 + 0xe3) + 1) >> 1) * 4;
      param_1[1] = iVar1;
      param_1[2] = iVar1 + ((uint)*(byte *)((int)param_1 + 0xe9) * 5 + 3 & 0xffc);
      return 1;
    }
  }
  return 0;
}



/* 80135900 */
/* unresolved. Purpose unresolved */


void loader_entry_80135900(int param_1)

{
  byte bVar1;
  
  bVar1 = *(byte *)(param_1 + 0x46);
  if (bVar1 == 3) {
    loader_entry_80135f08(param_1,*(undefined *)(param_1 + 0x47));
  }
  else if (bVar1 < 4) {
    if (bVar1 == 2) {
      loader_entry_80135ee8(param_1,*(undefined *)(param_1 + 0x47));
    }
  }
  else if (bVar1 == 4) {
    if (*(char *)(param_1 + 0x48) == '\0') {
      loader_entry_80135f28(param_1,*(undefined *)(param_1 + 0x47));
    }
    else {
      loader_entry_80135f48();
    }
  }
  return;
}



/* 801359a8 */
/* unresolved. loop / visible returns 0, 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 loader_entry_801359a8(int *param_1)

{
  undefined uVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  undefined *puVar5;
  undefined *puVar6;
  
  bVar2 = *(byte *)((int)param_1 + 0x46);
  if (bVar2 == 3) {
    puVar6 = (undefined *)(param_1[1] + (uint)*(byte *)((int)param_1 + 0x47) * 5);
    *puVar6 = *(undefined *)(param_1[0xf] + 4);
    puVar6[1] = *(byte *)(param_1[0xf] + 5) & 0x7f;
    puVar6[2] = *(undefined *)(param_1[0xf] + 6);
    puVar6[3] = *(undefined *)(param_1[0xf] + 7);
    puVar6[4] = (char)((int)(uint)*(byte *)(param_1[0xf] + 5) >> 7);
    bVar2 = *(char *)((int)param_1 + 0x47) + 1;
    *(byte *)((int)param_1 + 0x47) = bVar2;
    if (bVar2 < *(byte *)((int)param_1 + 0xe9)) {
      return 0;
    }
    *(undefined *)((int)param_1 + 0x47) = 0;
    *(undefined *)(param_1 + 0x12) = 0;
  }
  else {
    if (3 < bVar2) {
      if (bVar2 != 4) {
        return 1;
      }
      puVar6 = (undefined *)(param_1[2] + (uint)*(byte *)((int)param_1 + 0x47) * 8);
      if (*(char *)(param_1 + 0x12) == '\0') {
        uVar1 = *(undefined *)(param_1[0xf] + 4);
        *(undefined *)(param_1 + 0x12) = uVar1;
        *puVar6 = uVar1;
        puVar5 = (undefined *)(param_1[0xf] + 5);
        if (*(char *)((int)param_1 + 0x47) == '\0') {
          iVar4 = param_1[2];
          uVar3 = (uint)*(byte *)((int)param_1 + 0xea) << 3;
        }
        else {
          iVar4 = *(int *)(puVar6 + -4);
          uVar3 = (byte)puVar6[-8] + 3 & 0x1fc;
        }
        _DAT_801cede8 = (undefined *)(iVar4 + uVar3);
        *(undefined **)(puVar6 + 4) = _DAT_801cede8;
        iVar4 = 2;
      }
      else {
        puVar5 = (undefined *)(param_1[0xf] + 2);
        iVar4 = 5;
      }
      while (iVar4 != -1) {
        iVar4 = iVar4 + -1;
        if (*(char *)(param_1 + 0x12) == '\0') goto LAB_80135bd4;
        uVar1 = *puVar5;
        puVar5 = puVar5 + 1;
        *_DAT_801cede8 = uVar1;
        _DAT_801cede8 = _DAT_801cede8 + 1;
        *(char *)(param_1 + 0x12) = *(char *)(param_1 + 0x12) + -1;
      }
      if (*(char *)(param_1 + 0x12) == '\0') {
LAB_80135bd4:
        bVar2 = *(char *)((int)param_1 + 0x47) + 1;
        *(byte *)((int)param_1 + 0x47) = bVar2;
        if (*(byte *)((int)param_1 + 0xea) <= bVar2) {
          *(undefined *)((int)param_1 + 0x49) = 6;
          *(undefined *)((int)param_1 + 0x46) = 0xfe;
          return 0;
        }
        *(undefined *)(param_1 + 0x12) = 0;
      }
      return 0;
    }
    if (bVar2 != 2) {
      return 1;
    }
    *(ushort *)((uint)*(byte *)((int)param_1 + 0x47) * 2 + *param_1) =
         (ushort)*(byte *)(param_1[0xf] + 5) + (ushort)*(byte *)(param_1[0xf] + 4) * 0x100;
    bVar2 = *(char *)((int)param_1 + 0x47) + 1;
    *(byte *)((int)param_1 + 0x47) = bVar2;
    if (bVar2 < *(byte *)((int)param_1 + 0xe3)) {
      return 0;
    }
    *(undefined *)((int)param_1 + 0x47) = 0;
  }
  return 1;
}



/* 80135c1c */
/* unresolved. indirect call expression */


bool loader_entry_80135c1c(int param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = (*DAT_80194ec4)();
  if (iVar1 == 0) {
    *(undefined *)(param_1 + 0x46) = 1;
    *(code **)(param_1 + 0x14) = loader_entry_80135c84;
    *(undefined4 *)(param_1 + 0x20) = param_2;
    *(code **)(param_1 + 0x18) = loader_entry_80135ca0;
  }
  return iVar1 == 0;
}



/* 80135c84 */
/* unresolved. Purpose unresolved */


void loader_entry_80135c84(int param_1)

{
  *(undefined *)(param_1 + 0x36) = 0x4d;
  *(undefined *)(param_1 + 0x35) = 6;
  *(undefined4 *)(param_1 + 0x2c) = *(undefined4 *)(param_1 + 0x20);
  return;
}



/* 80135ca0 */
/* unresolved. loop / visible returns 0 */


undefined4 loader_entry_80135ca0(int param_1)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  byte *pbVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  
  uVar6 = 0;
  if (*(char *)(param_1 + 0xe9) != '\0') {
    iVar8 = 0;
    do {
      pbVar4 = *(byte **)(param_1 + 0x20);
      iVar5 = 0;
      iVar2 = 5;
      do {
        bVar1 = *pbVar4;
        pbVar4 = pbVar4 + 1;
        if (bVar1 == uVar6) {
          iVar5 = iVar5 + 1;
        }
        iVar2 = iVar2 + -1;
      } while (-1 < iVar2);
      uVar7 = (uint)*(byte *)(iVar8 + *(int *)(param_1 + 4) + 2);
      pbVar4 = *(byte **)(param_1 + 0x20);
      iVar3 = 0;
      iVar2 = param_1;
      if (uVar7 == 0) {
        uVar7 = 1;
      }
      do {
        bVar1 = *pbVar4;
        pbVar4 = pbVar4 + 1;
        if (bVar1 == uVar6) {
          if (iVar5 < (int)uVar7) {
            *(undefined *)(iVar2 + 0x5d) = 0xff;
            iVar5 = iVar5 + -1;
          }
          else {
            *(char *)(iVar2 + 0x5d) = (char)uVar6;
          }
        }
        iVar3 = iVar3 + 1;
        iVar2 = iVar2 + 1;
      } while (iVar3 < 6);
      uVar6 = uVar6 + 1;
      iVar8 = iVar8 + 5;
    } while ((int)uVar6 < (int)(uint)*(byte *)(param_1 + 0xe9));
  }
  *(undefined *)(param_1 + 0x46) = 0xfe;
  return 0;
}



/* 80135d68 */
/* unresolved. indirect call expression */


bool loader_entry_80135d68(int param_1,char param_2,undefined param_3)

{
  int iVar1;
  
  iVar1 = (*DAT_80194ec4)();
  if (iVar1 == 0) {
    *(undefined *)(param_1 + 0x46) = 1;
    *(code **)(param_1 + 0x14) = loader_entry_80135e00;
    *(code **)(param_1 + 0x18) = loader_entry_80135e54;
    *(char *)(param_1 + 0x51) = param_2;
    *(undefined *)(param_1 + 0x52) = param_3;
    *(bool *)(param_1 + 0x53) = param_2 == *(char *)(param_1 + 0xe4);
  }
  return iVar1 == 0;
}



/* 80135e00 */
/* unresolved. Purpose unresolved */


void loader_entry_80135e00(int param_1)

{
  if (*(char *)(param_1 + 0x46) == '\x02') {
    *(undefined *)(param_1 + 0x36) = 0x44;
    *(int *)(param_1 + 0x2c) = param_1 + 0x51;
    *(undefined *)(param_1 + 0x35) = 2;
  }
  else if (*(char *)(param_1 + 0x46) == '\x03') {
    *(undefined *)(param_1 + 0x36) = 0x4d;
    *(int *)(param_1 + 0x2c) = param_1 + 0x5d;
    *(undefined *)(param_1 + 0x35) = 6;
  }
  return;
}



/* 80135e54 */
/* unresolved. indirect call expression / visible returns 1, 0 */


undefined4 loader_entry_80135e54(int param_1)

{
  if (*(char *)(param_1 + 0x53) == '\0') {
    (*DAT_80194eac)();
  }
  else {
    if (*(char *)(param_1 + 0x46) == '\x02') {
      return 1;
    }
    *(undefined *)(param_1 + 0x46) = 0xfe;
  }
  return 0;
}



/* 80135eb4 */
/* unresolved. Purpose unresolved */


void loader_entry_80135eb4(int param_1,undefined param_2)

{
  *(undefined *)(param_1 + 0x36) = 0x43;
  *(int *)(param_1 + 0x2c) = param_1 + 0x24;
  *(undefined *)(param_1 + 0x24) = param_2;
  *(undefined *)(param_1 + 0x35) = 1;
  return;
}



/* 80135ed4 */
/* unresolved. Purpose unresolved */


void loader_entry_80135ed4(int param_1)

{
  *(undefined *)(param_1 + 0x36) = 0x45;
  *(undefined4 *)(param_1 + 0x2c) = 0;
  *(undefined *)(param_1 + 0x35) = 0;
  return;
}



/* 80135ee8 */
/* unresolved. Purpose unresolved */


void loader_entry_80135ee8(int param_1,undefined param_2)

{
  *(undefined *)(param_1 + 0x36) = 0x4c;
  *(int *)(param_1 + 0x2c) = param_1 + 0x24;
  *(undefined *)(param_1 + 0x24) = param_2;
  *(undefined *)(param_1 + 0x35) = 1;
  return;
}



/* 80135f08 */
/* unresolved. Purpose unresolved */


void loader_entry_80135f08(int param_1,undefined param_2)

{
  *(undefined *)(param_1 + 0x36) = 0x46;
  *(int *)(param_1 + 0x2c) = param_1 + 0x24;
  *(undefined *)(param_1 + 0x24) = param_2;
  *(undefined *)(param_1 + 0x35) = 1;
  return;
}



/* 80135f28 */
/* unresolved. Purpose unresolved */


void loader_entry_80135f28(int param_1,undefined param_2)

{
  *(undefined *)(param_1 + 0x36) = 0x47;
  *(int *)(param_1 + 0x2c) = param_1 + 0x24;
  *(undefined *)(param_1 + 0x24) = param_2;
  *(undefined *)(param_1 + 0x35) = 1;
  return;
}



/* 80135f48 */
/* unresolved. Purpose unresolved */


void loader_entry_80135f48(int param_1)

{
  *(undefined *)(param_1 + 0x36) = 0x4b;
  *(undefined4 *)(param_1 + 0x2c) = 0;
  *(undefined *)(param_1 + 0x35) = 0;
  return;
}



/* 80135f68 */
/* unresolved. indirect call expression */


void loader_entry_80135f68(int param_1)

{
  DAT_80194f28 = (*DAT_80194ec0)();
  **(undefined **)(param_1 + 0x3c) = 0;
  loader_entry_80135120(param_1,0xfffffffe);
  return;
}



/* 80135fb0 */
/* unresolved. indirect call expression */


void loader_entry_80135fb0(int param_1)

{
  undefined uVar1;
  
  if ((DAT_80194ee8 == DAT_80194ef8) && (DAT_80194ee4 != 0)) {
    (*DAT_80194ed8)();
    (*DAT_80194ed4)();
  }
  if (DAT_80194f28 != 0) {
    (*DAT_80194ec0)(*(undefined4 *)(param_1 + 0xc));
    (*DAT_80194ec0)(*(int *)(param_1 + 0xc) + 0xf0);
  }
  if (*(char *)(param_1 + 0x36) == '\0') {
    uVar1 = 0x42;
  }
  else {
    uVar1 = *(undefined *)(param_1 + 0x36);
  }
  loader_entry_801352f8(param_1,uVar1);
  return;
}



/* 80135fc0 */
/* unresolved. indirect call expression */


void loader_entry_80135fc0(int param_1)

{
  int in_v0;
  int in_v1;
  undefined uVar1;
  
  if ((in_v1 == in_v0) && (DAT_80194ee4 != 0)) {
    (*DAT_80194ed8)();
    (*DAT_80194ed4)();
  }
  if (DAT_80194f28 != 0) {
    (*DAT_80194ec0)(*(undefined4 *)(param_1 + 0xc));
    (*DAT_80194ec0)(*(int *)(param_1 + 0xc) + 0xf0);
  }
  if (*(char *)(param_1 + 0x36) == '\0') {
    uVar1 = 0x42;
  }
  else {
    uVar1 = *(undefined *)(param_1 + 0x36);
  }
  loader_entry_801352f8(param_1,uVar1);
  return;
}



/* 80136088 */
/* unresolved. indirect call expression */


uint loader_entry_80136088(int param_1)

{
  uint uVar1;
  uint uVar2;
  undefined4 uVar3;
  
  if (DAT_80194f28 != 0) {
    (*DAT_80194ec0)(*(int *)(param_1 + 0xc) + 0x1e0);
    (*DAT_80194ec0)(*(int *)(param_1 + 0xc) + 0x2d0);
  }
  uVar3 = 0;
  if (*(char *)(param_1 + 0x36) == '\0') {
    uVar3 = DAT_80194ef4;
  }
  uVar1 = loader_entry_801352f8(param_1,uVar3);
  if (-1 < (int)uVar1) {
    uVar2 = uVar1 & 0xf;
    if ((uVar1 & 0xf0) == 0) {
      uVar1 = 0xfffffff7;
    }
    else {
      DAT_80194f20 = uVar2 << 1;
      uVar1 = 0;
      if (uVar2 == 0) {
        DAT_80194f20 = 0x20;
        uVar1 = 0;
      }
    }
  }
  return uVar1;
}



/* 80136090 */
/* unresolved. indirect call expression */


uint loader_entry_80136090(int param_1)

{
  int in_v0;
  uint uVar1;
  uint uVar2;
  undefined4 uVar3;
  
  if (in_v0 != 0) {
    (*DAT_80194ec0)(*(int *)(param_1 + 0xc) + 0x1e0);
    (*DAT_80194ec0)(*(int *)(param_1 + 0xc) + 0x2d0);
  }
  uVar3 = 0;
  if (*(char *)(param_1 + 0x36) == '\0') {
    uVar3 = DAT_80194ef4;
  }
  uVar1 = loader_entry_801352f8(param_1,uVar3);
  if (-1 < (int)uVar1) {
    uVar2 = uVar1 & 0xf;
    if ((uVar1 & 0xf0) == 0) {
      uVar1 = 0xfffffff7;
    }
    else {
      DAT_80194f20 = uVar2 << 1;
      uVar1 = 0;
      if (uVar2 == 0) {
        DAT_80194f20 = 0x20;
        uVar1 = 0;
      }
    }
  }
  return uVar1;
}



/* 80136148 */
/* unresolved. indirect call expression */


int loader_entry_80136148(int param_1)

{
  undefined uVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  
  bVar4 = false;
  if (**(byte **)(param_1 + 0x3c) >> 4 == 8) {
    bVar4 = *(char *)(param_1 + 0x36) == '\0';
  }
  uVar1 = (*DAT_80194eb0)(param_1,bVar4);
  iVar2 = loader_entry_801352f8(param_1,uVar1);
  iVar3 = iVar2;
  if (((iVar2 != 0x5a) && (iVar2 != 0)) && (iVar3 = -9, iVar2 < 0)) {
    iVar3 = iVar2;
  }
  return iVar3;
}



/* 801361d4 */
/* unresolved. loop / indirect call expression / visible returns -3, 0 */


int loader_entry_801361d4(int param_1)

{
  byte bVar1;
  undefined uVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int unaff_s3;
  bool bVar7;
  
  (*DAT_80194eb4)();
  bVar7 = false;
  if ((DAT_80194ef4 != 0) && ((int)(uint)**(byte **)(param_1 + 0x3c) >> 4 == 8)) {
    bVar7 = *(char *)(param_1 + 0x36) == '\0';
  }
  if (bVar7 != false) {
    iVar4 = -1;
    iVar6 = -0xf0;
    do {
      DAT_80194f20 = DAT_80194f20 + -1;
      if (DAT_80194f20 < 1) break;
      if (-1 < iVar4) {
        (*DAT_80194eb4)(*(int *)(param_1 + 0xc) + iVar6);
      }
      uVar2 = (*DAT_80194eb0)(param_1,1);
      iVar3 = loader_entry_801352f8(param_1,uVar2);
      if (iVar3 < 0) {
        return iVar3;
      }
      loader_entry_80136558(0x3c);
      iVar3 = loader_entry_80135530();
      iVar4 = iVar4 + 1;
      if (iVar3 == 0) {
        return -3;
      }
      iVar6 = iVar6 + 0xf0;
    } while (iVar4 < 4);
  }
  if (1 < DAT_80194f20) {
    piVar5 = (int *)(&DAT_80194f00 + (uint)(DAT_80194ee8 == 0) * 4);
    iVar4 = (uint)(DAT_80194ee8 == 0) * 0xf0;
    do {
      iVar6 = *piVar5;
      if (iVar6 < 0) break;
      if (0 < iVar6) {
        unaff_s3 = *(int *)(iVar4 + DAT_80194edc + 0xc) + iVar6 * 0xf0 + -0xf0;
        (*DAT_80194ec8)(unaff_s3);
      }
      iVar6 = *piVar5;
      if (iVar6 == 3) {
        (*DAT_80194ec8)(unaff_s3 + -0xf0);
        iVar6 = 1;
LAB_80136408:
        *piVar5 = iVar6;
      }
      else if (iVar6 < 4) {
        if ((iVar6 < 2) && (-1 < iVar6)) {
          unaff_s3 = DAT_80194edc + iVar4;
          (*DAT_80194ec8)(unaff_s3);
          (*DAT_80194ecc)(unaff_s3);
          iVar6 = -1;
          goto LAB_80136408;
        }
      }
      else if (iVar6 == 4) {
        *piVar5 = 3;
      }
      uVar2 = (*DAT_80194eb0)(param_1,bVar7);
      iVar6 = loader_entry_80135120(param_1,uVar2);
      if (iVar6 < 0) {
        return iVar6;
      }
      loader_entry_80136558(0x3c);
      iVar6 = loader_entry_80135530();
      if (iVar6 == 0) {
        return -3;
      }
      DAT_80194f20 = DAT_80194f20 + -1;
    } while (1 < DAT_80194f20);
  }
  while( true ) {
    DAT_80194f20 = DAT_80194f20 + -1;
    if (DAT_80194f20 < 1) {
      loader_entry_801355c0();
      bVar1 = *(byte *)(param_1 + 0x44);
      *(byte *)(param_1 + 0x44) = bVar1 + 1;
      *(undefined *)((uint)bVar1 + *(int *)(param_1 + 0x3c)) = *DAT_80194f24;
      (*DAT_80194ea8)(0);
      return 0;
    }
    uVar2 = (*DAT_80194eb0)(param_1,bVar7);
    iVar4 = loader_entry_80135120(param_1,uVar2);
    if (iVar4 < 0) break;
    loader_entry_80136558(0x3c);
    iVar4 = loader_entry_80135530();
    if (iVar4 == 0) {
      return -3;
    }
  }
  return iVar4;
}



/* 80136558 */
/* unresolved. body: _DAT_801cedfc = param_1; _DAT_801cedf8 = (uint)_DAT_1f801120; return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void loader_entry_80136558(undefined4 param_1)

{
  _DAT_801cedfc = param_1;
  _DAT_801cedf8 = (uint)_DAT_1f801120;
  return;
}



/* 80136578 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool loader_entry_80136578(void)

{
  uint uVar1;
  
  uVar1 = (uint)_DAT_1f801120;
  if (uVar1 < _DAT_801cedf8) {
    if (_DAT_1f801128 == 0) {
      uVar1 = uVar1 + 0x10000;
    }
    else {
      uVar1 = uVar1 + _DAT_1f801128;
    }
  }
  if ((_DAT_1f801124 & 0x200) == 0) {
    uVar1 = uVar1 - _DAT_801cedf8 >> 3;
  }
  else {
    uVar1 = uVar1 - _DAT_801cedf8;
  }
  return _DAT_801cedfc <= uVar1;
}


