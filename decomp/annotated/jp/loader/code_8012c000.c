/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 8012c1e0 */
/* unresolved. indirect call expression */


void loader_entry_8012c1e0(void)

{
  DAT_801934f0 = DAT_801934f0 + DAT_801934f8 * 4;
  DAT_801934fc = DAT_801934fc + -1;
  DAT_80193508 = DAT_80193508 + 1;
  if (DAT_801934fc == 0) {
    loader_entry_80129750(DAT_80193510);
    if ((DAT_8019311c & 1) != 0) {
      loader_entry_80129b80(DAT_80193514);
    }
    loader_entry_801299d4(9,0,0);
    loader_entry_8012973c(DAT_8019350c);
    if (DAT_80193118 != (code *)0x0) {
      (*DAT_80193118)(2,DAT_80193518);
    }
  }
  return;
}



/* 8012c2b4 */
/* unresolved. visible returns 0xffffffff / invokes DsPosToInt, VSync, puts */


undefined4 loader_entry_8012c2b4(int param_1)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  DslLOC *p;
  uint uVar4;
  undefined local_18 [8];
  
  loader_entry_8012973c(0);
  loader_entry_80129750(0);
  if ((DAT_8019311c & 1) != 0) {
    loader_entry_80129b80(0);
  }
  uVar1 = loader_return_dat_801931bc_801295b8();
  if ((uVar1 & 0x10) != 0) {
    uVar1 = VSync(-1);
    if ((uVar1 & 0x3f) == 0) {
      puts(s_CdRead__Shell_open____801231f0);
    }
    loader_entry_801298a0(1,0);
    DAT_80193504 = VSync(-1);
    DAT_801934fc = 0xffffffff;
    return 0xffffffff;
  }
  if (param_1 != 0) {
    puts(s_CdRead__retry____80123208);
    loader_entry_80129764(9,0,0);
    uVar2 = loader_entry_801295e8();
    iVar3 = loader_entry_80129764(2,uVar2,0);
    if (iVar3 == 0) {
      DAT_801934fc = 0xffffffff;
      return 0xffffffff;
    }
  }
  loader_entry_80129660();
  local_18[0] = (undefined)DAT_801934f4;
  uVar4 = DAT_801934f4 & 0xff;
  uVar1 = loader_return_dat_801931cc_801295c8();
  if (((uVar4 != uVar1) || (param_1 != 0)) && (iVar3 = loader_entry_80129764(0xe,local_18,0), iVar3 == 0)) {
    DAT_801934fc = 0xffffffff;
    return 0xffffffff;
  }
  p = (DslLOC *)loader_entry_801295e8();
  DAT_80193508 = DsPosToInt(p);
  loader_entry_80129750(loader_entry_8012bf68);
  if ((DAT_8019311c & 1) != 0) {
    loader_entry_80129b80(loader_entry_8012c1e0);
  }
  DAT_801934f0 = DAT_801934ec;
  loader_entry_801298a0(6,0);
  DAT_801934fc = DAT_801934e8;
  DAT_80193500 = VSync(-1);
  return DAT_801934fc;
}



/* 8012c49c */
/* unresolved. Purpose unresolved */


void loader_entry_8012c49c(void)

{
  if ((DAT_8019311c & 1) != 0) {
    loader_entry_80129ba4(0);
  }
  DAT_801934fc = 0;
  loader_entry_80129750(DAT_80193510);
  if ((DAT_8019311c & 1) != 0) {
    loader_entry_80129b80(DAT_80193514);
  }
  loader_entry_801299d4(9,0,0);
  loader_entry_8012973c(DAT_8019350c);
  return;
}



/* 8012c4a4 */
/* unresolved. Purpose unresolved */


void loader_entry_8012c4a4(void)

{
  uint in_v0;
  
  if ((in_v0 & 1) != 0) {
    loader_entry_80129ba4(0);
  }
  DAT_801934fc = 0;
  loader_entry_80129750(DAT_80193510);
  if ((DAT_8019311c & 1) != 0) {
    loader_entry_80129b80(DAT_80193514);
  }
  loader_entry_801299d4(9,0,0);
  loader_entry_8012973c(DAT_8019350c);
  return;
}



/* 8012c528 */
/* unresolved. invokes VSync */


bool loader_entry_8012c528(undefined4 param_1,undefined4 param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  
  if ((param_3 & 0x30) == 0) {
    DAT_801934f8 = 0x200;
  }
  else if ((param_3 & 0x30) == 0x20) {
    DAT_801934f8 = 0x249;
  }
  else {
    DAT_801934f8 = 0x246;
  }
  DAT_801934f4 = param_3 | 0x20;
  DAT_801934e8 = param_1;
  DAT_801934ec = param_2;
  DAT_8019350c = loader_entry_8012973c(0);
  DAT_80193510 = loader_entry_80129750(0);
  if ((DAT_8019311c & 1) != 0) {
    DAT_80193514 = loader_entry_80129b80(0);
  }
  DAT_80193504 = VSync(-1);
  uVar1 = loader_return_dat_801931bc_801295b8();
  if ((uVar1 & 0xe0) != 0) {
    loader_entry_801299d4(9,0,0);
  }
  iVar2 = loader_entry_8012c2b4(0);
  return 0 < iVar2;
}



/* 8012c628 */
/* unresolved. loop / invokes VSync */


int loader_entry_8012c628(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  
  do {
    iVar1 = VSync(-1);
    iVar2 = -1;
    if ((iVar1 <= DAT_80193504 + 0x4b0) &&
       ((DAT_801934fc < 0 || (iVar1 = VSync(-1), iVar2 = DAT_801934fc, DAT_80193500 + 0x3c < iVar1))
       )) {
      loader_entry_8012c2b4(1);
      iVar2 = DAT_801934e8;
    }
  } while ((param_1 == 0) && (0 < iVar2));
  loader_entry_8012971c(1,param_2);
  return iVar2;
}



/* 8012c6f0 */
/* unresolved. Purpose unresolved */


undefined4 loader_entry_8012c6f0(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = DAT_80193118;
  DAT_80193118 = param_1;
  return uVar1;
}



/* 8012c704 */
/* unresolved. Purpose unresolved */


undefined4 loader_entry_8012c704(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = DAT_8019311c;
  DAT_8019311c = param_1;
  return uVar1;
}



/* 8012c718 */
/* existing catalogue symbol. loop / invokes VSYNC_OBJ_164, VSYNC_OBJ_178, VSYNC_OBJ_A4 */


int VSync(int mode)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  do {
  } while (*DAT_80193534 != *DAT_80193534);
  uVar1 = *DAT_80193534 - DAT_80193538;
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
    VSYNC_OBJ_178(DAT_8019353c,iVar2);
    uVar3 = *DAT_80193530;
    VSYNC_OBJ_178(DAT_80194668 + 1,1);
    if (((uVar3 & 0x400000) != 0) && (-1 < (int)(uVar3 ^ *DAT_80193530))) {
      do {
      } while (((uVar3 ^ *DAT_80193530) & 0x80000000) == 0);
    }
    DAT_8019353c = DAT_80194668;
    do {
      DAT_80193538 = *DAT_80193534;
    } while (DAT_80193538 != *DAT_80193534);
  }
  return uVar1 & 0xffff;
}



/* 8012c728 */
/* unresolved. loop / invokes VSYNC_OBJ_164, VSYNC_OBJ_178, VSYNC_OBJ_A4 */


uint loader_entry_8012c728(int param_1,int *param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  do {
  } while (*param_2 != *param_2);
  uVar1 = *param_2 - DAT_80193538;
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
    VSYNC_OBJ_178(DAT_8019353c,iVar2);
    uVar3 = *DAT_80193530;
    VSYNC_OBJ_178(DAT_80194668 + 1,1);
    if (((uVar3 & 0x400000) != 0) && (-1 < (int)(uVar3 ^ *DAT_80193530))) {
      do {
      } while (((uVar3 ^ *DAT_80193530) & 0x80000000) == 0);
    }
    DAT_8019353c = DAT_80194668;
    do {
      DAT_80193538 = *DAT_80193534;
    } while (DAT_80193538 != *DAT_80193534);
  }
  return uVar1 & 0xffff;
}



/* 8012c7bc */
/* existing catalogue symbol. loop / invokes VSYNC_OBJ_178 */


void VSYNC_OBJ_A4(void)

{
  uint uVar1;
  
  VSYNC_OBJ_178();
  uVar1 = *DAT_80193530;
  VSYNC_OBJ_178(DAT_80194668 + 1,1);
  if (((uVar1 & 0x400000) != 0) && (-1 < (int)(uVar1 ^ *DAT_80193530))) {
    do {
    } while (((uVar1 ^ *DAT_80193530) & 0x80000000) == 0);
  }
  DAT_8019353c = DAT_80194668;
  do {
    DAT_80193538 = *DAT_80193534;
  } while (*DAT_80193534 != *DAT_80193534);
  return;
}



/* 8012c87c */
/* existing catalogue symbol. body: return; */


void VSYNC_OBJ_164(void)

{
  return;
}



/* 8012c890 */
/* existing catalogue symbol. loop / invokes ChangeClearPAD, ChangeClearRCnt, VSYNC_OBJ_200, puts */


void VSYNC_OBJ_178(int param_1,int param_2)

{
  param_2 = param_2 << 0xf;
  do {
    if (param_1 <= DAT_80194668) {
      return;
    }
    param_2 = param_2 + -1;
  } while (param_2 != -1);
  puts(s_VSync__timeout_80123228);
  ChangeClearPAD(0);
  ChangeClearRCnt(3,0);
  VSYNC_OBJ_200();
  return;
}



/* 8012c918 */
/* existing catalogue symbol. body: return; */


void VSYNC_OBJ_200(void)

{
  return;
}



/* 8012c928 */
/* existing catalogue symbol. body: (*(code *)&LAB_000000b0)(); return; */


void ChangeClearPAD(long param_1)

{
  (*(code *)&LAB_000000b0)();
  return;
}



/* 8012c938 */
/* existing catalogue symbol. body: (*(code *)&LAB_000000c0)(); return; */


void ChangeClearRCnt(void)

{
  (*(code *)&LAB_000000c0)();
  return;
}



/* 8012c948 */
/* existing catalogue symbol. body: int iVar1; iVar1 = (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_80194628 + 0xc))(); return iVar1; */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int ResetCallback(void)

{
  int iVar1;
  
  iVar1 = (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_80194628 + 0xc))();
  return iVar1;
}



/* 8012c950 */
/* unresolved. body: int in_v0; (**(code **)(in_v0 + 0xc))(); return; */


void loader_entry_8012c950(void)

{
  int in_v0;
  
  (**(code **)(in_v0 + 0xc))();
  return;
}



/* 8012c978 */
/* existing catalogue symbol. body: (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_80194628 + 8))(); return; */


void InterruptCallback(void)

{
  (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_80194628 + 8))();
  return;
}



/* 8012c980 */
/* unresolved. body: int in_v0; (**(code **)(in_v0 + 8))(); return; */


void loader_entry_8012c980(void)

{
  int in_v0;
  
  (**(code **)(in_v0 + 8))();
  return;
}



/* 8012c9a8 */
/* existing catalogue symbol. body: (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_80194628 + 4))(); return; */


void DMACallback(void)

{
  (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_80194628 + 4))();
  return;
}



/* 8012c9b0 */
/* unresolved. body: int in_v0; (**(code **)(in_v0 + 4))(); return; */


void loader_entry_8012c9b0(void)

{
  int in_v0;
  
  (**(code **)(in_v0 + 4))();
  return;
}



/* 8012c9d8 */
/* existing catalogue symbol. body: int iVar1; iVar1 = (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_80194628 + 0x14))(4,f); return iVar1; */


int VSyncCallback(f *f)

{
  int iVar1;
  
  iVar1 = (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_80194628 + 0x14))(4,f);
  return iVar1;
}



/* 8012ca0c */
/* existing catalogue symbol. body: (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_80194628 + 0x14))(); return; */


void VSyncCallbacks(void)

{
  (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_80194628 + 0x14))();
  return;
}



/* 8012ca14 */
/* unresolved. body: int in_v0; (**(code **)(in_v0 + 0x14))(); return; */


void loader_entry_8012ca14(void)

{
  int in_v0;
  
  (**(code **)(in_v0 + 0x14))();
  return;
}



/* 8012ca3c */
/* existing catalogue symbol. body: int iVar1; iVar1 = (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_80194628 + 0x10))(); return iVar1; */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int StopCallback(void)

{
  int iVar1;
  
  iVar1 = (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_80194628 + 0x10))();
  return iVar1;
}



/* 8012ca44 */
/* unresolved. body: int in_v0; (**(code **)(in_v0 + 0x10))(); return; */


void loader_entry_8012ca44(void)

{
  int in_v0;
  
  (**(code **)(in_v0 + 0x10))();
  return;
}



/* 8012ca6c */
/* existing catalogue symbol. body: int iVar1; iVar1 = (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_80194628 + 0x18))(); return iVar1; */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int RestartCallback(void)

{
  int iVar1;
  
  iVar1 = (**(code **)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_80194628 + 0x18))();
  return iVar1;
}



/* 8012ca74 */
/* unresolved. body: int in_v0; (**(code **)(in_v0 + 0x18))(); return; */


void loader_entry_8012ca74(void)

{
  int in_v0;
  
  (**(code **)(in_v0 + 0x18))();
  return;
}



/* 8012ca9c */
/* existing catalogue symbol. body: return (uint)DAT_801935a2; */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int CheckCallback(void)

{
  return (uint)DAT_801935a2;
}



/* 8012caac */
/* existing catalogue symbol. body: return *DAT_80194630; */


undefined2 GetIntrMask(void)

{
  return *DAT_80194630;
}



/* 8012cac4 */
/* existing catalogue symbol. Purpose unresolved */


undefined2 SetIntrMask(undefined2 param_1)

{
  undefined2 uVar1;
  
  uVar1 = *DAT_80194630;
  *DAT_80194630 = param_1;
  return uVar1;
}



/* 8012cadc */
/* existing catalogue symbol. invokes HookEntryInt, INTR_OBJ_26C, INTR_OBJ_69C, setjmp, startIntrDMA, startIntrVSync */


undefined2 * INTR_OBJ_194(void)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  undefined2 *puVar3;
  int iVar4;
  undefined4 uVar5;
  
  puVar2 = DAT_80194630;
  puVar1 = DAT_8019462c;
  puVar3 = (undefined2 *)0x0;
  if (DAT_801935a0 == 0) {
    *DAT_80194630 = 0;
    *puVar1 = *puVar2;
    *DAT_80194634 = 0x33333333;
    INTR_OBJ_69C(&DAT_801935a0,0x41a);
    iVar4 = setjmp((__jmp_buf_tag *)&DAT_801935d8);
    if (iVar4 != 0) {
      INTR_OBJ_26C();
    }
    DAT_801935dc = &DAT_801945b8;
    HookEntryInt(&DAT_801935d8);
    DAT_801935a0 = 1;
    uVar5 = startIntrVSync();
    *(undefined4 *)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_80194628 + 0x14) = uVar5;
    uVar5 = startIntrDMA();
    *(undefined4 *)(PTR_PTR_s__Id__intr_c_v_1_75_1997_02_07_09_80194628 + 4) = uVar5;
    loader_entry_8012d010();
    puVar3 = &DAT_801935a0;
    loader_entry_8012d058();
  }
  return puVar3;
}



/* 8012cbb4 */
/* existing catalogue symbol. loop / indirect call expression / invokes ReturnFromException, printf */


void INTR_OBJ_26C(void)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  code **ppcVar5;
  
  if (DAT_801935a0 == 0) {
                    /* WARNING: Subroutine does not return */
    printf(s_unexpected_interrupt__04x__8012326c,(uint)*DAT_8019462c);
  }
  DAT_801935a2 = 1;
  uVar2 = (uint)(*DAT_80194630 & DAT_801935d0 & *DAT_8019462c);
  if (uVar2 != 0) {
    do {
      ppcVar5 = (code **)&DAT_801935a4;
      for (uVar4 = 0; (uVar2 != 0 && ((int)uVar4 < 0xb)); uVar4 = uVar4 + 1) {
        if ((uVar2 & 1) != 0) {
          *DAT_8019462c = ~(ushort)(1 << (uVar4 & 0x1f));
          if (*ppcVar5 != (code *)0x0) {
            (**ppcVar5)();
          }
        }
        ppcVar5 = ppcVar5 + 1;
        uVar2 = uVar2 >> 1;
      }
      uVar2 = (uint)(*DAT_80194630 & DAT_801935d0 & *DAT_8019462c);
    } while (uVar2 != 0);
  }
  if ((*DAT_8019462c & *DAT_80194630) == 0) {
    DAT_80194638 = 0;
  }
  else {
    iVar3 = DAT_80194638 + 1;
    bVar1 = 0x800 < DAT_80194638;
    DAT_80194638 = iVar3;
    if (bVar1) {
                    /* WARNING: Subroutine does not return */
      printf(s_intr_timeout__04x__04x__80123288,(uint)*DAT_8019462c,(uint)*DAT_80194630);
    }
  }
  DAT_801935a2 = 0;
  ReturnFromException();
  return;
}



/* 8012cc04 */
/* unresolved. loop / indirect call expression / invokes ReturnFromException, printf */


void loader_entry_8012cc04(void)

{
  bool bVar1;
  ushort *puVar2;
  uint uVar3;
  int iVar4;
  int unaff_s1;
  uint uVar5;
  code **ppcVar6;
  
  ReturnFromException();
  puVar2 = DAT_8019462c;
  *(undefined2 *)(unaff_s1 + 2) = 1;
  uVar3 = (uint)(*DAT_80194630 & *(ushort *)(unaff_s1 + 0x30) & *puVar2);
  if (uVar3 != 0) {
    do {
      ppcVar6 = (code **)(unaff_s1 + 4);
      for (uVar5 = 0; (uVar3 != 0 && ((int)uVar5 < 0xb)); uVar5 = uVar5 + 1) {
        if ((uVar3 & 1) != 0) {
          *DAT_8019462c = ~(ushort)(1 << (uVar5 & 0x1f));
          if (*ppcVar6 != (code *)0x0) {
            (**ppcVar6)();
          }
        }
        ppcVar6 = ppcVar6 + 1;
        uVar3 = uVar3 >> 1;
      }
      uVar3 = (uint)(*DAT_80194630 & DAT_801935d0 & *DAT_8019462c);
    } while (uVar3 != 0);
  }
  if ((*DAT_8019462c & *DAT_80194630) == 0) {
    DAT_80194638 = 0;
  }
  else {
    iVar4 = DAT_80194638 + 1;
    bVar1 = 0x800 < DAT_80194638;
    DAT_80194638 = iVar4;
    if (bVar1) {
                    /* WARNING: Subroutine does not return */
      printf(s_intr_timeout__04x__04x__80123288,(uint)*DAT_8019462c,(uint)*DAT_80194630);
    }
  }
  DAT_801935a2 = 0;
  ReturnFromException();
  return;
}



/* 8012cd38 */
/* unresolved. invokes INTR_OBJ_410 */


void loader_entry_8012cd38(void)

{
  DAT_80194638 = 0;
  *DAT_8019462c = 0;
  INTR_OBJ_410();
  return;
}



/* 8012cd58 */
/* existing catalogue symbol. invokes ReturnFromException / body: DAT_801935a2 = 0; ReturnFromException(); return; */


void INTR_OBJ_410(void)

{
  DAT_801935a2 = 0;
  ReturnFromException();
  return;
}



/* 8012cd84 */
/* existing catalogue symbol. invokes ChangeClearPAD, ChangeClearRCnt, INTR_OBJ_4EC */


int INTR_OBJ_43C(uint param_1,int param_2)

{
  ushort uVar1;
  ushort uVar2;
  int *piVar3;
  int iVar4;
  
  piVar3 = &DAT_801935a4 + param_1;
  iVar4 = *piVar3;
  if ((param_2 != iVar4) && (DAT_801935a0 != 0)) {
    uVar1 = *DAT_80194630;
    *DAT_80194630 = 0;
    if (param_2 != 0) {
      *piVar3 = param_2;
      DAT_801935d0 = DAT_801935d0 | (ushort)(1 << (param_1 & 0x1f));
      iVar4 = INTR_OBJ_4EC();
      return iVar4;
    }
    uVar2 = ~(ushort)(1 << (param_1 & 0x1f));
    *piVar3 = 0;
    DAT_801935d0 = DAT_801935d0 & uVar2;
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
    *DAT_80194630 = uVar1 & uVar2;
  }
  return iVar4;
}



/* 8012ce34 */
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
  *DAT_80194630 = unaff_s3;
  return;
}



/* 8012cecc */
/* existing catalogue symbol. invokes ResetEntryInt */


undefined2 * INTR_OBJ_584(void)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  
  puVar2 = (undefined2 *)0x0;
  if (DAT_801935a0 != 0) {
    loader_entry_80125698();
    puVar1 = DAT_80194630;
    puVar2 = DAT_8019462c;
    DAT_801935d2 = *DAT_80194630;
    DAT_801935d4 = *DAT_80194634;
    *DAT_80194630 = 0;
    *puVar2 = *puVar1;
    *DAT_80194634 = *DAT_80194634 & 0x77777777;
    ResetEntryInt();
    DAT_801935a0 = 0;
    puVar2 = &DAT_801935a0;
  }
  return puVar2;
}



/* 8012cf6c */
/* existing catalogue symbol. visible returns 0 / invokes HookEntryInt, INTR_OBJ_68C */


undefined4 INTR_OBJ_624(void)

{
  undefined4 uVar1;
  
  if (DAT_801935a0 == 0) {
    HookEntryInt(&DAT_801935d8);
    DAT_801935a0 = 1;
    *DAT_80194630 = DAT_801935d2;
    *DAT_80194634 = DAT_801935d4;
    loader_entry_8012d058();
    uVar1 = INTR_OBJ_68C();
    return uVar1;
  }
  return 0;
}



/* 8012cfd4 */
/* existing catalogue symbol. body: return; */


void INTR_OBJ_68C(void)

{
  return;
}



/* 8012cfe4 */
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



/* 8012d010 */
/* unresolved. body: (*(code *)&LAB_000000a0)(); return; */


void loader_entry_8012d010(void)

{
  (*(code *)&LAB_000000a0)();
  return;
}



/* 8012d028 */
/* existing catalogue symbol. body: (*(code *)&LAB_000000b0)(); return; */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void ReturnFromException(void)

{
  (*(code *)&LAB_000000b0)();
  return;
}



/* 8012d038 */
/* existing catalogue symbol. body: (*(code *)&LAB_000000b0)(); return; */


void ResetEntryInt(void)

{
  (*(code *)&LAB_000000b0)();
  return;
}



/* 8012d048 */
/* existing catalogue symbol. body: (*(code *)&LAB_000000b0)(); return; */


void HookEntryInt(void)

{
  (*(code *)&LAB_000000b0)();
  return;
}



/* 8012d058 */
/* unresolved. invokes syscall / body: syscall(0); return; */


/* Possible A37.OBJ/ExitCriticalSection */

void loader_entry_8012d058(void)

{
  syscall(0);
  return;
}



/* 8012d068 */
/* existing catalogue symbol. visible returns 0 */


int setjmp(__jmp_buf_tag *__env)

{
  int unaff_s0;
  int unaff_s1;
  int unaff_s2;
  int unaff_s3;
  ulong unaff_s4;
  ulong unaff_s5;
  ulong unaff_s6;
  ulong unaff_s7;
  int unaff_s8;
  int unaff_retaddr;
  undefined auStackX_0 [16];
  
  __env->__jmpbuf[0] = unaff_retaddr;
  (__env->__saved_mask).__val[4] = (ulong)register0x00000070;
  __env->__jmpbuf[1] = (int)register0x00000074;
  __env->__jmpbuf[2] = unaff_s8;
  __env->__jmpbuf[3] = unaff_s0;
  __env->__jmpbuf[4] = unaff_s1;
  __env->__jmpbuf[5] = unaff_s2;
  __env->__mask_was_saved = unaff_s3;
  (__env->__saved_mask).__val[0] = unaff_s4;
  (__env->__saved_mask).__val[1] = unaff_s5;
  (__env->__saved_mask).__val[2] = unaff_s6;
  (__env->__saved_mask).__val[3] = unaff_s7;
  return 0;
}



/* 8012d0a4 */
/* existing catalogue symbol. body: return; */


void longjmp(__jmp_buf_tag *__env,int __val)

{
  return;
}



/* 8012d0e8 */
/* existing catalogue symbol. invokes INTR_VB_OBJ_F0, InterruptCallback */


code * startIntrVSync(void)

{
  *DAT_8019466c = 0x100;
  DAT_80194668 = 0;
  INTR_VB_OBJ_F0(&DAT_80194648,8);
  InterruptCallback(0,INTR_VB_OBJ_58);
  return INTR_VB_OBJ_C4;
}



/* 8012d140 */
/* existing catalogue symbol. loop / indirect call expression */


void INTR_VB_OBJ_58(void)

{
  code **ppcVar1;
  int iVar2;
  
  iVar2 = 0;
  ppcVar1 = (code **)&DAT_80194648;
  DAT_80194668 = DAT_80194668 + 1;
  do {
    if (*ppcVar1 != (code *)0x0) {
      (**ppcVar1)();
    }
    iVar2 = iVar2 + 1;
    ppcVar1 = ppcVar1 + 1;
  } while (iVar2 < 8);
  return;
}



/* 8012d148 */
/* unresolved. loop / indirect call expression */


void loader_entry_8012d148(void)

{
  int in_v0;
  code **ppcVar1;
  int iVar2;
  
  iVar2 = 0;
  ppcVar1 = (code **)&DAT_80194648;
  DAT_80194668 = in_v0 + 1;
  do {
    if (*ppcVar1 != (code *)0x0) {
      (**ppcVar1)();
    }
    iVar2 = iVar2 + 1;
    ppcVar1 = ppcVar1 + 1;
  } while (iVar2 < 8);
  return;
}



/* 8012d1ac */
/* existing catalogue symbol. Purpose unresolved */


void INTR_VB_OBJ_C4(int param_1,int param_2)

{
  if (param_2 != (&DAT_80194648)[param_1]) {
    (&DAT_80194648)[param_1] = param_2;
  }
  return;
}



/* 8012d1d8 */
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



/* 8012d208 */
/* existing catalogue symbol. invokes INTR_DMA_OBJ_278, InterruptCallback */


code * startIntrDMA(void)

{
  INTR_DMA_OBJ_278(&DAT_8019467c,8);
  *DAT_80194678 = 0;
  InterruptCallback(3,INTR_DMA_OBJ_4C);
  return INTR_DMA_OBJ_1CC;
}



/* 8012d254 */
/* existing catalogue symbol. loop / indirect call expression / invokes printf */


void INTR_DMA_OBJ_4C(void)

{
  int iVar1;
  uint uVar2;
  code **ppcVar3;
  
  uVar2 = *DAT_80194678 >> 0x18 & 0x7f;
  if (uVar2 != 0) {
    do {
      ppcVar3 = (code **)&DAT_8019467c;
      for (iVar1 = 0; (uVar2 != 0 && (iVar1 < 7)); iVar1 = iVar1 + 1) {
        if ((uVar2 & 1) != 0) {
          *DAT_80194678 = *DAT_80194678 & (1 << (iVar1 + 0x18U & 0x1f) | 0xffffffU);
          if (*ppcVar3 != (code *)0x0) {
            (**ppcVar3)();
          }
        }
        ppcVar3 = ppcVar3 + 1;
        uVar2 = uVar2 >> 1;
      }
      uVar2 = *DAT_80194678 >> 0x18 & 0x7f;
    } while (uVar2 != 0);
  }
  if (((*DAT_80194678 & 0xff000000) != 0x80000000) && ((*DAT_80194678 & 0x8000) == 0)) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  printf(s_DMA_bus_error__code__08x_801232a8,*DAT_80194678);
}



/* 8012d25c */
/* unresolved. loop / indirect call expression / invokes printf */


void loader_entry_8012d25c(void)

{
  uint *in_v0;
  int iVar1;
  uint uVar2;
  code **ppcVar3;
  
  uVar2 = *in_v0 >> 0x18 & 0x7f;
  if (uVar2 != 0) {
    do {
      ppcVar3 = (code **)&DAT_8019467c;
      for (iVar1 = 0; (uVar2 != 0 && (iVar1 < 7)); iVar1 = iVar1 + 1) {
        if ((uVar2 & 1) != 0) {
          *DAT_80194678 = *DAT_80194678 & (1 << (iVar1 + 0x18U & 0x1f) | 0xffffffU);
          if (*ppcVar3 != (code *)0x0) {
            (**ppcVar3)();
          }
        }
        ppcVar3 = ppcVar3 + 1;
        uVar2 = uVar2 >> 1;
      }
      uVar2 = *DAT_80194678 >> 0x18 & 0x7f;
    } while (uVar2 != 0);
  }
  if (((*DAT_80194678 & 0xff000000) != 0x80000000) && ((*DAT_80194678 & 0x8000) == 0)) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  printf(s_DMA_bus_error__code__08x_801232a8,*DAT_80194678);
}



/* 8012d37c */
/* existing catalogue symbol. invokes printf / body: printf(s_MADR__d___08x_801232c4); */


void INTR_DMA_OBJ_174(void)

{
                    /* WARNING: Subroutine does not return */
  printf(s_MADR__d___08x_801232c4);
}



/* 8012d3a4 */
/* unresolved. invokes printf */


void loader_entry_8012d3a4(void)

{
  int unaff_s0;
  
  if (6 < unaff_s0) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  printf(s_MADR__d___08x_801232c4);
}



/* 8012d3d4 */
/* existing catalogue symbol. invokes INTR_DMA_OBJ_270 */


int INTR_DMA_OBJ_1CC(int param_1,int param_2)

{
  uint *puVar1;
  int *piVar2;
  int iVar3;
  
  puVar1 = DAT_80194678;
  piVar2 = &DAT_8019467c + param_1;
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



/* 8012d478 */
/* existing catalogue symbol. body: return; */


void INTR_DMA_OBJ_270(void)

{
  return;
}



/* 8012d480 */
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



/* 8012d4a8 */
/* unresolved. Purpose unresolved */


/* Possible VMODE.OBJ/SetVideoMode */

undefined4 loader_entry_8012d4a8(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = DAT_801946a8;
  DAT_801946a8 = param_1;
  return uVar1;
}



/* 8012d4bc */
/* listing expression. body: return DAT_801946a8; */


/* Possible VMODE.OBJ/GetVideoMode
   Possible SSVM_2.OBJ/SsGetVoiceMask
   Possible GS_125.OBJ/GsGetWorkBase */

undefined4 loader_return_dat_801946a8_8012d4bc(void)

{
  return DAT_801946a8;
}



/* 8012d4d8 */
/* unresolved. invokes ResetCallback, SpuClearReverbWorkArea */


/* Possible SSINIT_C.OBJ/SsInit */

void loader_entry_8012d4d8(void)

{
  ResetCallback();
  loader_entry_801318f8();
  SpuClearReverbWorkArea(7);
  loader_entry_8012d518();
  return;
}



/* 8012d518 */
/* unresolved. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void loader_entry_8012d518(void)

{
  undefined2 uVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined2 *puVar6;
  undefined2 *puVar7;
  
  puVar6 = (undefined2 *)&DAT_1f801c00;
  iVar3 = 0;
  do {
    iVar5 = 0;
    puVar7 = &DAT_801946c4;
    do {
      uVar1 = *puVar7;
      puVar7 = puVar7 + 1;
      iVar5 = iVar5 + 1;
      *puVar6 = uVar1;
      puVar6 = puVar6 + 1;
    } while (iVar5 < 8);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x18);
  puVar7 = (undefined2 *)&DAT_1f801d80;
  iVar3 = 0;
  puVar6 = &DAT_801946d4;
  do {
    uVar1 = *puVar6;
    puVar6 = puVar6 + 1;
    iVar3 = iVar3 + 1;
    *puVar7 = uVar1;
    puVar7 = puVar7 + 1;
  } while (iVar3 < 0x10);
  loader_entry_8012fa78(0x18);
  iVar5 = 0;
  iVar3 = -0x7fe32438;
  do {
    iVar4 = 0xf;
    puVar2 = (undefined4 *)(iVar3 + 0x3c);
    do {
      *puVar2 = 0;
      iVar4 = iVar4 + -1;
      puVar2 = puVar2 + -1;
    } while (-1 < iVar4);
    iVar5 = iVar5 + 1;
    iVar3 = iVar3 + 0x40;
  } while (iVar5 < 0x20);
  _DAT_801cdb44 = 0x3c;
  _DAT_801cdb40 = 0;
  _DAT_801cdb3c = 0;
  return;
}



/* 8012d608 */
/* existing catalogue symbol. invokes SpuSetCommonAttr */


void SsSetSerialAttr(char param_1,char param_2,char param_3)

{
  SpuCommonAttr local_30;
  
  if (param_1 == '\0') {
    if (param_2 == '\0') {
      local_30.mask = 0x200;
      local_30.cd.mix = (long)param_3;
    }
    if (param_2 == '\x01') {
      local_30.mask = 0x100;
      local_30.cd.reverb = (long)param_3;
    }
  }
  if (param_1 == '\x01') {
    if (param_2 == '\0') {
      local_30.mask = 0x2000;
      local_30.ext.mix = (long)param_3;
    }
    if (param_2 == '\x01') {
      local_30.mask = 0x1000;
      local_30.ext.reverb = (long)param_3;
    }
  }
  SpuSetCommonAttr(&local_30);
  return;
}



/* 8012d6c8 */
/* existing catalogue symbol. invokes SpuSetCommonAttr */


void SsSetMVol(short param_1,short param_2)

{
  SpuCommonAttr local_30;
  
  local_30.mask = 3;
  local_30.mvol.left = param_1 * 0x81;
  local_30.mvol.right = param_2 * 0x81;
  SpuSetCommonAttr(&local_30);
  return;
}



/* 8012d718 */
/* existing catalogue symbol. loop / invokes InterruptCallback, ResetRCnt, SSSTART_OBJ_170, SSSTART_OBJ_208, SSSTART_OBJ_218, SSSTART_OBJ_C0, SetRCnt */


/* WARNING: Removing unreachable block (ram,0x8012d8a0) */

void SSSTART_OBJ_0(int param_1)

{
  bool bVar1;
  int iVar2;
  code *pcVar3;
  
  iVar2 = 0x3e6;
  do {
    bVar1 = -1 < iVar2;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  DAT_8019470a = '\x06';
  DAT_80194708 = 0;
  DAT_80194709 = '\0';
  DAT_80194704 = 0;
  if (DAT_801946f8 == 2) {
    loader_entry_80125698();
    ResetRCnt(0xf2000002);
    SetRCnt(0xf2000002,0x44e8,0x1000);
    if (DAT_8019470a != 0) {
      pcVar3 = SSSTART_OBJ_2BC;
      if (DAT_80194709 == '\0') {
        pcVar3 = (code *)PTR_SsSeqCalledTbyT_80194700;
      }
      InterruptCallback((int)DAT_8019470a,pcVar3);
      loader_entry_8012d058();
      return;
    }
    DAT_80194704 = InterruptCallback(0,0);
    SSSTART_OBJ_208((int)DAT_8019470a,SSSTART_OBJ_270);
    return;
  }
  if (DAT_801946f8 < 3) {
    if (DAT_801946f8 == 0) {
      DAT_8019470a = 0x7f;
      SSSTART_OBJ_218();
      return;
    }
    SSSTART_OBJ_C0();
    return;
  }
  if (DAT_801946f8 != 3) {
    if (DAT_801946f8 != 5) {
      SSSTART_OBJ_C0();
      return;
    }
    DAT_8019470a = 0;
    if (param_1 != 0) {
      SSSTART_OBJ_170();
      return;
    }
    DAT_80194708 = 1;
    SSSTART_OBJ_170();
    return;
  }
  SSSTART_OBJ_170();
  return;
}



/* 8012d7d8 */
/* existing catalogue symbol. invokes InterruptCallback, ResetRCnt, SSSTART_OBJ_170, SSSTART_OBJ_208, SSSTART_OBJ_210, SetRCnt, VSyncCallback, trap */


/* WARNING: Removing unreachable block (ram,0x8012d87c) */
/* WARNING: Removing unreachable block (ram,0x8012d830) */

void SSSTART_OBJ_C0(void)

{
  code *pcVar1;
  ulong unaff_s2;
  int iVar2;
  
  if (DAT_801946fc == 0) {
    if (DAT_801946f8 < 0x46) {
      if (DAT_801946f8 == 0) {
        trap(0x1c00);
      }
      DAT_80194709 = DAT_80194709 + '\x01';
      SSSTART_OBJ_170();
      return;
    }
    iVar2 = 0x409980 / DAT_801946f8;
    if (DAT_801946f8 == 0) {
      trap(0x1c00);
    }
    if (DAT_80194708 != '\0') {
      loader_entry_80125698();
      VSyncCallback((f *)PTR_SsSeqCalledTbyT_80194700);
      SSSTART_OBJ_210();
      return;
    }
    loader_entry_80125698();
    ResetRCnt(unaff_s2);
    SetRCnt(unaff_s2,(ushort)iVar2,0x1000);
    if (DAT_8019470a == 0) {
      DAT_80194704 = InterruptCallback(0,0);
      SSSTART_OBJ_208((int)DAT_8019470a,SSSTART_OBJ_270);
      return;
    }
    pcVar1 = SSSTART_OBJ_2BC;
    if (DAT_80194709 == '\0') {
      pcVar1 = (code *)PTR_SsSeqCalledTbyT_80194700;
    }
    InterruptCallback((int)DAT_8019470a,pcVar1);
    loader_entry_8012d058();
  }
  return;
}



/* 8012d888 */
/* existing catalogue symbol. invokes InterruptCallback, ResetRCnt, SSSTART_OBJ_208, SSSTART_OBJ_210, SetRCnt, VSyncCallback */


void SSSTART_OBJ_170(void)

{
  code *pcVar1;
  ushort unaff_s1;
  ulong unaff_s2;
  
  if (DAT_80194708 != '\0') {
    loader_entry_80125698();
    VSyncCallback((f *)PTR_SsSeqCalledTbyT_80194700);
    SSSTART_OBJ_210();
    return;
  }
  loader_entry_80125698();
  ResetRCnt(unaff_s2);
  SetRCnt(unaff_s2,unaff_s1,0x1000);
  if (DAT_8019470a == 0) {
    DAT_80194704 = InterruptCallback(0,0);
    SSSTART_OBJ_208((int)DAT_8019470a,SSSTART_OBJ_270);
    return;
  }
  pcVar1 = SSSTART_OBJ_2BC;
  if (DAT_80194709 == '\0') {
    pcVar1 = (code *)PTR_SsSeqCalledTbyT_80194700;
  }
  InterruptCallback((int)DAT_8019470a,pcVar1);
  loader_entry_8012d058();
  return;
}



/* 8012d920 */
/* existing catalogue symbol. invokes InterruptCallback / body: InterruptCallback(); FUN_8012d058(); return; */


void SSSTART_OBJ_208(void)

{
  InterruptCallback();
  loader_entry_8012d058();
  return;
}



/* 8012d928 */
/* existing catalogue symbol. body: FUN_8012d058(); return; */


void SSSTART_OBJ_210(void)

{
  loader_entry_8012d058();
  return;
}



/* 8012d930 */
/* existing catalogue symbol. body: return; */


void SSSTART_OBJ_218(void)

{
  return;
}



/* 8012d948 */
/* existing catalogue symbol. invokes SSSTART_OBJ_0 / body: SSSTART_OBJ_0(1); return; */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* Possible UT_RON.OBJ/SsUtReverbOn
   Possible S_IH.OBJ/SpuInitHot */

void SsStart(void)

{
  SSSTART_OBJ_0(1);
  return;
}



/* 8012d968 */
/* existing catalogue symbol. invokes SSSTART_OBJ_0 / body: SSSTART_OBJ_0(0); return; */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* Possible UT_ROFF.OBJ/SsUtReverbOff
   Possible S_I.OBJ/SpuInit */

void SsStart2(void)

{
  SSSTART_OBJ_0(0);
  return;
}



/* 8012d988 */
/* existing catalogue symbol. indirect call expression */


void SSSTART_OBJ_270(void)

{
  if (DAT_80194704 != (code *)0x0) {
    (*DAT_80194704)();
  }
  (*(code *)PTR_SsSeqCalledTbyT_80194700)();
  return;
}



/* 8012d9d4 */
/* existing catalogue symbol. invokes SSSTART_OBJ_2F4 */


void SSSTART_OBJ_2BC(void)

{
  if (DAT_8019470c == 0) {
    DAT_8019470c = 1;
    SSSTART_OBJ_2F4();
    return;
  }
  DAT_8019470c = 0;
  (*(code *)PTR_SsSeqCalledTbyT_80194700)();
  return;
}



/* 8012d9dc */
/* unresolved. invokes SSSTART_OBJ_2F4 */


void loader_entry_8012d9dc(void)

{
  int in_v0;
  
  if (in_v0 == 0) {
    DAT_8019470c = 1;
    SSSTART_OBJ_2F4();
    return;
  }
  DAT_8019470c = 0;
  (*(code *)PTR_SsSeqCalledTbyT_80194700)();
  return;
}



/* 8012da0c */
/* existing catalogue symbol. body: return; */


void SSSTART_OBJ_2F4(void)

{
  return;
}



/* 8012da28 */
/* existing catalogue symbol. visible returns 1 / invokes COUNTER_OBJ_74, COUNTER_OBJ_94 */


long SetRCnt(ulong param_1,ushort param_2,long param_3)

{
  long lVar1;
  int iVar2;
  ushort uVar3;
  uint uVar4;
  
  uVar4 = param_1 & 0xffff;
  uVar3 = 0x48;
  if (2 < uVar4) {
    lVar1 = COUNTER_OBJ_94();
    return lVar1;
  }
  iVar2 = uVar4 * 0x10 + DAT_8019471c;
  *(undefined2 *)(iVar2 + 4) = 0;
  *(ushort *)(iVar2 + 8) = param_2;
  if (uVar4 < 2) {
    uVar3 = 0x48;
    if ((param_3 & 0x10U) != 0) {
      uVar3 = 0x49;
    }
    if ((param_3 & 1U) == 0) {
      lVar1 = COUNTER_OBJ_74();
      return lVar1;
    }
  }
  else if ((uVar4 == 2) && ((param_3 & 1U) == 0)) {
    uVar3 = 0x248;
  }
  if ((param_3 & 0x1000U) != 0) {
    uVar3 = uVar3 | 0x10;
  }
  *(ushort *)(uVar4 * 0x10 + DAT_8019471c + 4) = uVar3;
  return 1;
}



/* 8012da9c */
/* existing catalogue symbol. visible returns 1 */


undefined4 COUNTER_OBJ_74(void)

{
  int in_v0;
  ushort in_a3;
  int in_t0;
  
  if (in_v0 != 0) {
    in_a3 = in_a3 | 0x10;
  }
  *(ushort *)(in_t0 * 0x10 + DAT_8019471c + 4) = in_a3;
  return 1;
}



/* 8012dabc */
/* existing catalogue symbol. body: return; */


void COUNTER_OBJ_94(void)

{
  return;
}



/* 8012dac4 */
/* existing catalogue symbol. visible returns 0 / invokes COUNTER_OBJ_CC */


long GetRCnt(ulong param_1)

{
  long lVar1;
  
  if ((param_1 & 0xffff) < 3) {
    lVar1 = COUNTER_OBJ_CC();
    return lVar1;
  }
  return 0;
}



/* 8012daf4 */
/* existing catalogue symbol. body: return; */


void COUNTER_OBJ_CC(void)

{
  return;
}



/* 8012dafc */
/* existing catalogue symbol. body: *(uint *)(DAT_80194718 + 4) = *(uint *)(DAT_80194718 + 4) | *(uint *)(&DAT_80194720 + (param_1 & 0xffff) * 4); return (uint)((param_1 & 0xffff) < 3); */


long StartRCnt(ulong param_1)

{
  *(uint *)(DAT_80194718 + 4) =
       *(uint *)(DAT_80194718 + 4) | *(uint *)(&DAT_80194720 + (param_1 & 0xffff) * 4);
  return (uint)((param_1 & 0xffff) < 3);
}



/* 8012db2c */
/* existing catalogue symbol. visible returns 1 / body: *(uint *)(DAT_80194718 + 4) = *(uint *)(DAT_80194718 + 4) & ~*(uint *)(&DAT_80194720 + (param_1 & 0xffff) * 4); return 1; */


long StopRCnt(ulong param_1)

{
  *(uint *)(DAT_80194718 + 4) =
       *(uint *)(DAT_80194718 + 4) & ~*(uint *)(&DAT_80194720 + (param_1 & 0xffff) * 4);
  return 1;
}



/* 8012db60 */
/* existing catalogue symbol. visible returns 0 / invokes COUNTER_OBJ_164 */


long ResetRCnt(ulong param_1)

{
  long lVar1;
  
  if ((param_1 & 0xffff) < 3) {
    *(undefined2 *)((param_1 & 0xffff) * 0x10 + DAT_8019471c) = 0;
    lVar1 = COUNTER_OBJ_164();
    return lVar1;
  }
  return 0;
}



/* 8012db8c */
/* existing catalogue symbol. body: return; */


void COUNTER_OBJ_164(void)

{
  return;
}



/* 8012db98 */
/* existing catalogue symbol. loop / invokes _SsSndCrescendo, _SsSndPause, _SsSndPlay, _SsSndReplay, _SsSndStop, _SsSndTempo */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void SsSeqCalledTbyT(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int *piVar7;
  
  if (_DAT_801cdb3c != 1) {
    _DAT_801cdb3c = 1;
    uVar6 = 0;
    loader_entry_8012f5e8();
    if (0 < _DAT_801ce3c8) {
      piVar7 = (int *)&DAT_801cdb48;
      do {
        if (((_DAT_801cdb40 & 1 << (uVar6 & 0x1f)) != 0) && (iVar5 = 0, 0 < _DAT_801ce3ca)) {
          iVar4 = (int)(short)uVar6;
          iVar3 = 0;
          iVar1 = 0;
          do {
            iVar2 = iVar3 >> 0x10;
            if ((*(uint *)(iVar1 + *piVar7 + 0x98) & 1) != 0) {
              _SsSndPlay(iVar4,iVar2);
              if ((*(uint *)(iVar1 + *piVar7 + 0x98) & 0x10) != 0) {
                _SsSndCrescendo(iVar4,iVar2);
              }
              if ((*(uint *)(iVar1 + *piVar7 + 0x98) & 0x20) != 0) {
                _SsSndCrescendo(iVar4,iVar2);
              }
              if ((*(uint *)(iVar1 + *piVar7 + 0x98) & 0x40) != 0) {
                _SsSndTempo(iVar4,iVar2);
              }
              if ((*(uint *)(iVar1 + *piVar7 + 0x98) & 0x80) != 0) {
                _SsSndTempo(iVar4,iVar2);
              }
            }
            if ((*(uint *)(iVar1 + *piVar7 + 0x98) & 2) != 0) {
              _SsSndPause(iVar4,iVar2);
            }
            if ((*(uint *)(iVar1 + *piVar7 + 0x98) & 8) != 0) {
              _SsSndReplay(iVar4,iVar2);
            }
            if ((*(uint *)(iVar1 + *piVar7 + 0x98) & 4) != 0) {
              _SsSndStop(iVar4,iVar2);
              *(undefined4 *)(iVar1 + *piVar7 + 0x98) = 0;
            }
            iVar3 = iVar3 + 0x10000;
            iVar5 = iVar5 + 1;
            iVar1 = iVar1 + 0xb0;
          } while (iVar5 < _DAT_801ce3ca);
        }
        uVar6 = uVar6 + 1;
        piVar7 = piVar7 + 1;
      } while ((int)uVar6 < (int)_DAT_801ce3c8);
    }
    _DAT_801cdb3c = 0;
  }
  return;
}



/* 8012de08 */
/* existing catalogue symbol. invokes CRES_OBJ_1B8, trap */


void _SsSndCrescendo(ushort param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  ushort local_28;
  ushort local_26 [3];
  
  iVar5 = *(int *)(&DAT_801cdb48 + ((int)((uint)param_1 << 0x10) >> 0xe)) + (short)param_2 * 0xb0;
  iVar1 = *(int *)(iVar5 + 0x9c);
  iVar2 = *(int *)(iVar5 + 0xa0) + 1;
  *(int *)(iVar5 + 0xa0) = iVar2;
  if (iVar2 <= iVar1) {
    iVar2 = *(short *)(iVar5 + 0x48) * iVar2;
    if (iVar1 == 0) {
      trap(0x1c00);
    }
    if ((iVar1 == -1) && (iVar2 == -0x80000000)) {
      trap(0x1800);
    }
    iVar1 = iVar2 / iVar1 - (int)*(short *)(iVar5 + 0x4a);
    if (iVar1 != 0) {
      iVar2 = (int)(short)(param_1 | (ushort)(param_2 << 8));
      *(short *)(iVar5 + 0x4a) = *(short *)(iVar5 + 0x4a) + (short)iVar1;
      loader_entry_8013102c(iVar2,&local_28,local_26);
      uVar4 = (uint)local_28 + iVar1;
      if (0x7f < (int)uVar4) {
        uVar4 = 0x7f;
      }
      if ((int)uVar4 < 0) {
        uVar4 = 0;
      }
      uVar3 = (uint)local_26[0] + iVar1;
      if (0x7f < (int)uVar3) {
        uVar3 = 0x7f;
      }
      if ((int)uVar3 < 0) {
        uVar3 = 0;
      }
      loader_entry_80130aa8(iVar2,uVar4 & 0xffff,uVar3 & 0xffff,1);
      if (((uVar4 == 0x7f) && (uVar3 == 0x7f)) || ((uVar4 == 0 && (uVar3 == 0)))) {
        iVar1 = (short)param_2 * 0xb0 +
                *(int *)(&DAT_801cdb48 + ((int)((uint)param_1 << 0x10) >> 0xe));
        *(uint *)(iVar1 + 0x98) = *(uint *)(iVar1 + 0x98) & 0xffffffef;
      }
    }
    loader_entry_8013102c((int)(short)(param_1 | (ushort)(param_2 << 8)),iVar5 + 0x5c,iVar5 + 0x5e);
    return;
  }
  CRES_OBJ_1B8();
  return;
}



/* 8012dfc0 */
/* existing catalogue symbol. Purpose unresolved */


void CRES_OBJ_1B8(void)

{
  int in_v0;
  int unaff_s2;
  int unaff_s4;
  ushort unaff_s5;
  
  *(uint *)(in_v0 + 0x98) = *(uint *)(in_v0 + 0x98) & 0xffffffef;
  loader_entry_8013102c((int)(short)(unaff_s5 | (ushort)(unaff_s4 << 8)),unaff_s2 + 0x5c,unaff_s2 + 0x5e);
  return;
}



/* 8012e018 */
/* existing catalogue symbol. Purpose unresolved */


void _SsSndPause(ushort param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = (short)param_2 * 0xb0;
  iVar2 = *(int *)(&DAT_801cdb48 + ((int)((uint)param_1 << 0x10) >> 0xe));
  loader_entry_80131120((int)(short)(param_1 | (ushort)(param_2 << 8)));
  *(undefined *)(iVar2 + iVar1 + 0x14) = 0;
  iVar1 = iVar1 + *(int *)(&DAT_801cdb48 + ((int)((uint)param_1 << 0x10) >> 0xe));
  *(uint *)(iVar1 + 0x98) = *(uint *)(iVar1 + 0x98) & 0xfffffffd;
  return;
}



/* 8012e0b8 */
/* existing catalogue symbol. invokes _SsSeqPlay / body: _SsSeqPlay(param_1,param_2,param_3); return; */


void _SsSndPlay(short param_1,char param_2,short param_3)

{
  _SsSeqPlay(param_1,param_2,param_3);
  return;
}



/* 8012e0e8 */
/* existing catalogue symbol. loop / invokes MIDIREAD_OBJ_DC, MIDIREAD_OBJ_E0, _SsGetSeqData */


void _SsSeqPlay(short param_1,char param_2,short param_3)

{
  int iVar1;
  int iVar2;
  undefined3 in_register_00000015;
  int iVar3;
  int iVar4;
  
  iVar1 = (int)(short)CONCAT31(in_register_00000015,param_2);
  iVar4 = *(int *)(&DAT_801cdb48 + ((int)((uint)(ushort)param_1 << 0x10) >> 0xe)) + iVar1 * 0xb0;
  iVar2 = *(int *)(iVar4 + 0x90);
  iVar3 = iVar2 - *(short *)(iVar4 + 0x54);
  if (iVar3 < 1) {
    if (iVar2 <= *(short *)(iVar4 + 0x54)) {
      do {
        do {
          _SsGetSeqData((int)((uint)(ushort)param_1 << 0x10) >> 0x10,iVar1);
        } while (*(int *)(iVar4 + 0x90) == 0);
        iVar2 = iVar2 + *(int *)(iVar4 + 0x90);
      } while (iVar2 < *(short *)(iVar4 + 0x54));
      *(int *)(iVar4 + 0x90) = iVar2 - *(short *)(iVar4 + 0x54);
    }
    return;
  }
  if (0 < *(short *)(iVar4 + 0x52)) {
    *(short *)(iVar4 + 0x52) = *(short *)(iVar4 + 0x52) + -1;
    MIDIREAD_OBJ_E0();
    return;
  }
  if (*(short *)(iVar4 + 0x52) == 0) {
    *(undefined2 *)(iVar4 + 0x52) = *(undefined2 *)(iVar4 + 0x54);
    MIDIREAD_OBJ_DC();
    return;
  }
  *(int *)(iVar4 + 0x90) = iVar3;
  MIDIREAD_OBJ_E0();
  return;
}



/* 8012e1c4 */
/* existing catalogue symbol. Purpose unresolved */


void MIDIREAD_OBJ_DC(void)

{
  undefined4 in_v0;
  int unaff_s1;
  
  *(undefined4 *)(unaff_s1 + 0x90) = in_v0;
  return;
}



/* 8012e1c8 */
/* existing catalogue symbol. body: return; */


void MIDIREAD_OBJ_E0(void)

{
  return;
}



/* 8012e1e4 */
/* existing catalogue symbol. invokes MIDIREAD_OBJ_204, MIDIREAD_OBJ_2D4, MIDIREAD_OBJ_328, _SsSndNextSep */


void _SsSeqGetEof(ushort param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  
  piVar3 = (int *)(&DAT_801cdb48 + ((int)((uint)param_1 << 0x10) >> 0xe));
  iVar2 = (short)param_2 * 0xb0;
  puVar4 = (undefined4 *)(*piVar3 + iVar2);
  cVar1 = *(char *)((int)puVar4 + 0x21) + '\x01';
  *(char *)((int)puVar4 + 0x21) = cVar1;
  if (*(char *)(puVar4 + 8) != '\0') {
    if (cVar1 < *(char *)(puVar4 + 8)) {
      puVar4[0x22] = 0;
      *(undefined *)(puVar4 + 7) = 0;
      puVar4[0x24] = 0;
      if ((*(uint *)(iVar2 + *piVar3 + 0x98) & 0x400) != 0) {
        *puVar4 = puVar4[3];
        MIDIREAD_OBJ_204();
        return;
      }
      *puVar4 = puVar4[1];
      puVar4[2] = puVar4[1];
    }
    else {
      *(uint *)(iVar2 + *piVar3 + 0x98) = *(uint *)(iVar2 + *piVar3 + 0x98) & 0xfffffffe;
      *(uint *)(iVar2 + *piVar3 + 0x98) = *(uint *)(iVar2 + *piVar3 + 0x98) & 0xfffffff7;
      *(uint *)(iVar2 + *piVar3 + 0x98) = *(uint *)(iVar2 + *piVar3 + 0x98) & 0xfffffffd;
      *(uint *)(iVar2 + *piVar3 + 0x98) = *(uint *)(iVar2 + *piVar3 + 0x98) | 0x200;
      *(uint *)(iVar2 + *piVar3 + 0x98) = *(uint *)(iVar2 + *piVar3 + 0x98) | 4;
      *(undefined *)(puVar4 + 5) = 0;
      if ((*(uint *)(iVar2 + *piVar3 + 0x98) & 0x400) != 0) {
        puVar4[2] = puVar4[3];
        MIDIREAD_OBJ_2D4();
        return;
      }
      puVar4[2] = puVar4[1];
      if (*(char *)((int)puVar4 + 0x22) != -1) {
        *(undefined *)(puVar4 + 5) = 0;
        _SsSndNextSep((int)*(char *)((int)puVar4 + 0x22),(int)*(char *)((int)puVar4 + 0x23));
        loader_entry_80131120((int)(short)(param_1 | (ushort)(param_2 << 8)));
      }
      loader_entry_80131120((int)(short)(param_1 | (ushort)(param_2 << 8)));
      puVar4[0x24] = (int)*(short *)(puVar4 + 0x15);
    }
    return;
  }
  puVar4[0x22] = 0;
  *(undefined *)(puVar4 + 7) = 0;
  puVar4[0x24] = 0;
  if ((*(uint *)(iVar2 + *piVar3 + 0x98) & 0x400) != 0) {
    *puVar4 = puVar4[3];
    MIDIREAD_OBJ_328();
    return;
  }
  *puVar4 = puVar4[1];
  MIDIREAD_OBJ_328();
  return;
}



/* 8012e2ec */
/* existing catalogue symbol. Purpose unresolved */


void MIDIREAD_OBJ_204(void)

{
  undefined4 in_v1;
  int unaff_s0;
  
  *(undefined4 *)(unaff_s0 + 8) = in_v1;
  return;
}



/* 8012e2f4 */
/* existing catalogue symbol. invokes MIDIREAD_OBJ_2D4, _SsSndNextSep */


void MIDIREAD_OBJ_20C(uint param_1,undefined4 param_2,int param_3,int *param_4)

{
  int unaff_s0;
  int unaff_s1;
  ushort unaff_s2;
  
  *(uint *)(param_3 + *param_4 + 0x98) = *(uint *)(param_3 + *param_4 + 0x98) & param_1;
  *(uint *)(param_3 + *param_4 + 0x98) = *(uint *)(param_3 + *param_4 + 0x98) & 0xfffffff7;
  *(uint *)(param_3 + *param_4 + 0x98) = *(uint *)(param_3 + *param_4 + 0x98) & 0xfffffffd;
  *(uint *)(param_3 + *param_4 + 0x98) = *(uint *)(param_3 + *param_4 + 0x98) | 0x200;
  *(uint *)(param_3 + *param_4 + 0x98) = *(uint *)(param_3 + *param_4 + 0x98) | 4;
  *(undefined *)(unaff_s0 + 0x14) = 0;
  if ((*(uint *)(param_3 + *param_4 + 0x98) & 0x400) != 0) {
    *(undefined4 *)(unaff_s0 + 8) = *(undefined4 *)(unaff_s0 + 0xc);
    MIDIREAD_OBJ_2D4();
    return;
  }
  *(undefined4 *)(unaff_s0 + 8) = *(undefined4 *)(unaff_s0 + 4);
  if (*(char *)(unaff_s0 + 0x22) != -1) {
    *(undefined *)(unaff_s0 + 0x14) = 0;
    _SsSndNextSep((int)*(char *)(unaff_s0 + 0x22),(int)*(char *)(unaff_s0 + 0x23));
    loader_entry_80131120((int)(short)(unaff_s2 | (ushort)(unaff_s1 << 8)));
  }
  loader_entry_80131120((int)(short)(unaff_s2 | (ushort)(unaff_s1 << 8)));
  *(int *)(unaff_s0 + 0x90) = (int)*(short *)(unaff_s0 + 0x54);
  return;
}



/* 8012e3bc */
/* existing catalogue symbol. invokes _SsSndNextSep */


void MIDIREAD_OBJ_2D4(void)

{
  int unaff_s0;
  int unaff_s1;
  ushort unaff_s2;
  
  if (*(char *)(unaff_s0 + 0x22) != -1) {
    *(undefined *)(unaff_s0 + 0x14) = 0;
    _SsSndNextSep((int)*(char *)(unaff_s0 + 0x22),(int)*(char *)(unaff_s0 + 0x23));
    loader_entry_80131120((int)(short)(unaff_s2 | (ushort)(unaff_s1 << 8)));
  }
  loader_entry_80131120((int)(short)(unaff_s2 | (ushort)(unaff_s1 << 8)));
  *(int *)(unaff_s0 + 0x90) = (int)*(short *)(unaff_s0 + 0x54);
  return;
}



/* 8012e410 */
/* existing catalogue symbol. body: return; */


void MIDIREAD_OBJ_328(void)

{
  return;
}



/* 8012e428 */
/* existing catalogue symbol. indirect call expression / visible returns 0 / invokes MIDIREAD_OBJ_5F8, MIDIREAD_OBJ_654, MIDIREAD_OBJ_6A8, MIDIREAD_OBJ_6BC, MIDIREAD_OBJ_6C8, _SsReadDeltaValue, _SsSeqGetEof */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 _SsGetSeqData(ushort param_1,ushort param_2)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  byte bVar4;
  byte *pbVar5;
  byte **ppbVar6;
  
  iVar2 = (short)param_2 * 0xb0;
  ppbVar6 = (byte **)(*(int *)(&DAT_801cdb48 + (short)param_1 * 4) + iVar2);
  bVar4 = **ppbVar6;
  pbVar5 = *ppbVar6 + 1;
  *ppbVar6 = pbVar5;
  if (((*(uint *)(iVar2 + *(int *)(&DAT_801cdb48 + (short)param_1 * 4) + 0x98) & 0x401) == 0x401) &&
     (pbVar5 == ppbVar6[4] + 1)) {
    _SsSeqGetEof((int)(short)param_1,(int)(short)param_2,ppbVar6[4][1]);
    uVar3 = MIDIREAD_OBJ_6C8();
    return uVar3;
  }
  if ((bVar4 & 0x80) == 0) {
    bVar1 = *(byte *)((int)ppbVar6 + 0x16);
    if (bVar1 == 0xc0) {
      uVar3 = MIDIREAD_OBJ_6BC((int)(short)param_1,(int)(short)param_2,bVar4);
      return uVar3;
    }
    if (bVar1 < 0xc1) {
      if (bVar1 == 0x90) {
        bVar1 = **ppbVar6;
        *ppbVar6 = *ppbVar6 + 1;
        pbVar5 = (byte *)_SsReadDeltaValue((int)(short)param_1,(int)(short)param_2);
        ppbVar6[0x24] = pbVar5;
        (*_DAT_801cdaa8)((int)(short)param_1,(int)(short)param_2,bVar4,bVar1);
        uVar3 = MIDIREAD_OBJ_6C8();
        return uVar3;
      }
      if (bVar1 == 0xb0) {
        uVar3 = MIDIREAD_OBJ_6BC((int)(short)param_1,(int)(short)param_2,bVar4);
        return uVar3;
      }
      uVar3 = MIDIREAD_OBJ_6C8();
      return uVar3;
    }
    if (bVar1 == 0xe0) {
      (*_DAT_801cdab0)((int)(short)param_1,(int)(short)param_2);
      uVar3 = MIDIREAD_OBJ_6C8();
      return uVar3;
    }
    if (bVar1 != 0xff) {
      uVar3 = MIDIREAD_OBJ_6C8();
      return uVar3;
    }
    if (bVar4 != 0x2f) {
      (*_DAT_801cdab4)((int)(short)param_1,(int)(short)param_2);
      return 0;
    }
  }
  else {
    *(byte *)((int)ppbVar6 + 0x17) = bVar4 & 0xf;
    bVar4 = bVar4 & 0xf0;
    if (bVar4 == 0xc0) {
      *(undefined *)((int)ppbVar6 + 0x16) = 0xc0;
      bVar4 = **ppbVar6;
      *ppbVar6 = *ppbVar6 + 1;
      uVar3 = MIDIREAD_OBJ_6BC((int)(short)param_1,(int)(short)param_2,bVar4);
      return uVar3;
    }
    if (bVar4 < 0xc1) {
      if (bVar4 == 0x90) {
        pbVar5 = *ppbVar6;
        *(undefined *)((int)ppbVar6 + 0x16) = 0x90;
        bVar4 = *pbVar5;
        *ppbVar6 = pbVar5 + 1;
        *ppbVar6 = pbVar5 + 2;
        pbVar5 = (byte *)_SsReadDeltaValue((int)(short)param_1,(int)(short)param_2);
        ppbVar6[0x24] = pbVar5;
        uVar3 = MIDIREAD_OBJ_5F8((int)(short)param_1,(int)(short)param_2,bVar4);
        return uVar3;
      }
      if (bVar4 == 0xb0) {
        *(undefined *)((int)ppbVar6 + 0x16) = 0xb0;
        bVar4 = **ppbVar6;
        *ppbVar6 = *ppbVar6 + 1;
        uVar3 = MIDIREAD_OBJ_6BC((int)(short)param_1,(int)(short)param_2,bVar4);
        return uVar3;
      }
      uVar3 = MIDIREAD_OBJ_6C8();
      return uVar3;
    }
    if (bVar4 == 0xe0) {
      *(undefined *)((int)ppbVar6 + 0x16) = 0xe0;
      *ppbVar6 = *ppbVar6 + 1;
      uVar3 = MIDIREAD_OBJ_654((int)(short)param_1,(uint)param_2 << 0x10);
      return uVar3;
    }
    if (bVar4 != 0xf0) {
      uVar3 = MIDIREAD_OBJ_6C8();
      return uVar3;
    }
    *(undefined *)((int)ppbVar6 + 0x16) = 0xff;
    bVar4 = **ppbVar6;
    *ppbVar6 = *ppbVar6 + 1;
    if (bVar4 != 0x2f) {
      uVar3 = MIDIREAD_OBJ_6A8((uint)param_1 << 0x10);
      return uVar3;
    }
  }
  _SsSeqGetEof((int)(short)param_1,(int)(short)param_2,0x2f);
  uVar3 = MIDIREAD_OBJ_6C8();
  return uVar3;
}



/* 8012e6e0 */
/* existing catalogue symbol. indirect call expression / invokes MIDIREAD_OBJ_6C8 */


void MIDIREAD_OBJ_5F8(void)

{
  code *in_v0;
  
  (*in_v0)();
  MIDIREAD_OBJ_6C8();
  return;
}



/* 8012e6f0 */
/* existing catalogue symbol. invokes MIDIREAD_OBJ_6BC / body: MIDIREAD_OBJ_6BC((int)param_1,(int)param_2); return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void MIDIREAD_OBJ_608(short param_1,short param_2)

{
  MIDIREAD_OBJ_6BC((int)param_1,(int)param_2);
  return;
}



/* 8012e710 */
/* existing catalogue symbol. invokes MIDIREAD_OBJ_6BC / body: MIDIREAD_OBJ_6BC((int)param_1,(int)param_2); return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void MIDIREAD_OBJ_628(short param_1,short param_2)

{
  MIDIREAD_OBJ_6BC((int)param_1,(int)param_2);
  return;
}



/* 8012e73c */
/* existing catalogue symbol. indirect call expression / invokes MIDIREAD_OBJ_6C8 / body: (*_DAT_801cdab0)(param_1,param_2 >> 0x10); MIDIREAD_OBJ_6C8(); return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void MIDIREAD_OBJ_654(undefined4 param_1,int param_2)

{
  (*_DAT_801cdab0)(param_1,param_2 >> 0x10);
  MIDIREAD_OBJ_6C8();
  return;
}



/* 8012e758 */
/* existing catalogue symbol. indirect call expression / invokes MIDIREAD_OBJ_6C8, _SsSeqGetEof */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void MIDIREAD_OBJ_670(short param_1,short param_2)

{
  char unaff_s2;
  
  if (unaff_s2 == '/') {
    _SsSeqGetEof((int)param_1,(int)param_2,0x2f);
    MIDIREAD_OBJ_6C8();
    return;
  }
  (*_DAT_801cdab4)((int)param_1,(int)param_2);
  return;
}



/* 8012e790 */
/* existing catalogue symbol. indirect call expression / body: (*_DAT_801cdab4)(param_1 >> 0x10,(int)param_2); return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void MIDIREAD_OBJ_6A8(int param_1,short param_2)

{
  (*_DAT_801cdab4)(param_1 >> 0x10,(int)param_2);
  return;
}



/* 8012e7a4 */
/* existing catalogue symbol. indirect call expression / body: code *in_v0; (*in_v0)(); return; */


void MIDIREAD_OBJ_6BC(void)

{
  code *in_v0;
  
  (*in_v0)();
  return;
}



/* 8012e7b0 */
/* existing catalogue symbol. body: return; */


void MIDIREAD_OBJ_6C8(void)

{
  return;
}



/* 8012e7d8 */
/* existing catalogue symbol. loop */


int _SsReadDeltaValue(int param_1,short param_2)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  byte **ppbVar4;
  
  ppbVar4 = (byte **)(*(int *)(&DAT_801cdb48 + ((param_1 << 0x10) >> 0xe)) + param_2 * 0xb0);
  bVar1 = **ppbVar4;
  uVar3 = (uint)bVar1;
  *ppbVar4 = *ppbVar4 + 1;
  iVar2 = 0;
  if (uVar3 != 0) {
    iVar2 = uVar3 << 2;
    if ((bVar1 & 0x80) != 0) {
      uVar3 = uVar3 & 0x7f;
      do {
        bVar1 = **ppbVar4;
        *ppbVar4 = *ppbVar4 + 1;
        uVar3 = uVar3 * 0x80 + (bVar1 & 0x7f);
      } while ((bVar1 & 0x80) != 0);
      iVar2 = uVar3 * 4;
    }
    iVar2 = (iVar2 + uVar3) * 2;
    ppbVar4[0x22] = ppbVar4[0x22] + iVar2;
  }
  return iVar2;
}



/* 8012e888 */
/* existing catalogue symbol. Purpose unresolved */


void _SsSndNextSep(int param_1,short param_2)

{
  int *piVar1;
  int iVar2;
  undefined4 *puVar3;
  
  piVar1 = (int *)(&DAT_801cdb48 + ((param_1 << 0x10) >> 0xe));
  iVar2 = param_2 * 0xb0;
  puVar3 = (undefined4 *)(*piVar1 + iVar2);
  *(undefined *)(puVar3 + 8) = 1;
  *(undefined *)((int)puVar3 + 0x21) = 0;
  *(uint *)(iVar2 + *piVar1 + 0x98) = *(uint *)(iVar2 + *piVar1 + 0x98) & 0xfffffeff;
  *(uint *)(iVar2 + *piVar1 + 0x98) = *(uint *)(iVar2 + *piVar1 + 0x98) & 0xfffffff7;
  *(uint *)(iVar2 + *piVar1 + 0x98) = *(uint *)(iVar2 + *piVar1 + 0x98) & 0xfffffffd;
  *(uint *)(iVar2 + *piVar1 + 0x98) = *(uint *)(iVar2 + *piVar1 + 0x98) & 0xfffffffb;
  *(uint *)(iVar2 + *piVar1 + 0x98) = *(uint *)(iVar2 + *piVar1 + 0x98) & 0xfffffdff;
  *(undefined *)(puVar3 + 5) = 1;
  *puVar3 = puVar3[1];
  *(uint *)(iVar2 + *piVar1 + 0x98) = *(uint *)(iVar2 + *piVar1 + 0x98) | 1;
  return;
}



/* 8012e988 */
/* existing catalogue symbol. Purpose unresolved */


void _SsSndReplay(int param_1,short param_2)

{
  int iVar1;
  
  *(undefined *)(*(int *)(&DAT_801cdb48 + ((param_1 << 0x10) >> 0xe)) + param_2 * 0xb0 + 0x14) = 1;
  iVar1 = param_2 * 0xb0 + *(int *)(&DAT_801cdb48 + ((param_1 << 0x10) >> 0xe));
  *(uint *)(iVar1 + 0x98) = *(uint *)(iVar1 + 0x98) & 0xfffffff7;
  return;
}



/* 8012e9e8 */
/* existing catalogue symbol. loop */


void _SsSndStop(ushort param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  piVar2 = (int *)(&DAT_801cdb48 + ((int)((uint)param_1 << 0x10) >> 0xe));
  iVar1 = (short)param_2 * 0xb0;
  puVar4 = (undefined4 *)(*piVar2 + iVar1);
  puVar4[0x26] = puVar4[0x26] & 0xfffffffe;
  *(uint *)(iVar1 + *piVar2 + 0x98) = *(uint *)(iVar1 + *piVar2 + 0x98) & 0xfffffffd;
  *(uint *)(iVar1 + *piVar2 + 0x98) = *(uint *)(iVar1 + *piVar2 + 0x98) & 0xfffffff7;
  *(uint *)(iVar1 + *piVar2 + 0x98) = *(uint *)(iVar1 + *piVar2 + 0x98) & 0xfffffbff;
  *(uint *)(iVar1 + *piVar2 + 0x98) = *(uint *)(iVar1 + *piVar2 + 0x98) | 4;
  loader_entry_80131120((int)(short)(param_1 | (ushort)(param_2 << 8)));
  loader_entry_8012f5d8();
  iVar1 = 0;
  *(undefined *)(puVar4 + 5) = 0;
  puVar4[0x22] = 0;
  *(undefined *)(puVar4 + 7) = 0;
  *(undefined *)(puVar4 + 6) = 0;
  *(undefined *)((int)puVar4 + 0x19) = 0;
  *(undefined *)((int)puVar4 + 0x1e) = 0;
  *(undefined *)((int)puVar4 + 0x1a) = 0;
  *(undefined *)((int)puVar4 + 0x1b) = 0;
  *(undefined *)((int)puVar4 + 0x1f) = 0;
  *(undefined *)((int)puVar4 + 0x17) = 0;
  *(undefined *)((int)puVar4 + 0x21) = 0;
  *(undefined *)(puVar4 + 7) = 0;
  *(undefined *)((int)puVar4 + 0x1d) = 0;
  *(undefined *)((int)puVar4 + 0x15) = 0;
  *(undefined *)((int)puVar4 + 0x16) = 0;
  puVar4[0x24] = puVar4[0x21];
  puVar4[0x25] = puVar4[0x23];
  *(undefined2 *)(puVar4 + 0x15) = *(undefined2 *)((int)puVar4 + 0x56);
  *puVar4 = puVar4[1];
  puVar4[2] = puVar4[1];
  puVar3 = puVar4;
  do {
    *(char *)((int)puVar4 + iVar1 + 0x37) = (char)iVar1;
                    /* Possible PsyQ macro: setLineF2() */
    *(undefined *)((int)puVar4 + iVar1 + 0x27) = 0x40;
                    /* Possible PsyQ macro: setSprt16() + setSemiTrans(sprt16, 1) +
                       setShadeTex(sprt16, 1) */
    *(undefined2 *)(puVar3 + 0x18) = 0x7f;
    iVar1 = iVar1 + 1;
    puVar3 = (undefined4 *)((int)puVar3 + 2);
  } while (iVar1 < 0x10);
                    /* Possible PsyQ macro: setSprt16() + setSemiTrans(sprt16, 1) +
                       setShadeTex(sprt16, 1) */
  *(undefined2 *)(puVar4 + 0x17) = 0x7f;
  *(undefined2 *)((int)puVar4 + 0x5e) = 0x7f;
  return;
}



/* 8012eb68 */
/* existing catalogue symbol. invokes _SsSndStop / body: _SsSndStop((int)param_1,0); return; */


void SsSeqStop(short param_1)

{
  _SsSndStop((int)param_1,0);
  return;
}



/* 8012eb90 */
/* existing catalogue symbol. invokes _SsSndStop / body: _SsSndStop((int)param_1,(int)param_2); return; */


/* Possible PLAY.OBJ/_SsSndPlay */

void SsSepStop(short param_1,short param_2)

{
  _SsSndStop((int)param_1,(int)param_2);
  return;
}



/* 8012ebc8 */
/* existing catalogue symbol. invokes SpuSetCommonAttr */


void SsSetSerialVol(char param_1,short param_2,short param_3)

{
  SpuCommonAttr local_30;
  
  if (param_1 == '\0') {
    local_30.mask = 0xc0;
    if (0x7f < param_2) {
      param_2 = 0x7f;
    }
    if (0x7f < param_3) {
      param_3 = 0x7f;
    }
    local_30.cd.volume.left = param_2 * 0x102;
    local_30.cd.volume.right = param_3 * 0x102;
  }
  if (param_1 == '\x01') {
    local_30.mask = 0xc00;
    if (0x7f < param_2) {
      param_2 = 0x7f;
    }
    if (0x7f < param_3) {
      param_3 = 0x7f;
    }
    local_30.ext.volume.left = param_2 * 0x102;
    local_30.ext.volume.right = param_3 * 0x102;
  }
  SpuSetCommonAttr(&local_30);
  return;
}



/* 8012ecd8 */
/* existing catalogue symbol. switch dispatch / invokes SSTICK_OBJ_124, SSTICK_OBJ_138, SSTICK_OBJ_4C */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void SsSetTickMode(long param_1)

{
  int iVar1;
  
  iVar1 = loader_return_dat_801946a8_8012d4bc();
  if ((param_1 & 0x1000U) != 0) {
    DAT_801946fc = 1;
    DAT_801946f8 = param_1 & 0xfff;
    SSTICK_OBJ_4C();
    return;
  }
  DAT_801946fc = 0;
  DAT_801946f8 = param_1;
  switch(param_1) {
  case 0:
    if ((iVar1 != 0) && (iVar1 == 1)) {
SSTICK_OBJ_110:
      _DAT_801cdb44 = 0x32;
      SSTICK_OBJ_138();
      return;
    }
    break;
  case 1:
    DAT_801946f8 = 0x3c;
    _DAT_801cdb44 = 0x3c;
    if (iVar1 == 0) {
      DAT_801946f8 = 5;
    }
    goto SSTICK_OBJ_BC;
  case 2:
    _DAT_801cdb44 = 0xf0;
    SSTICK_OBJ_138();
    return;
  case 3:
    _DAT_801cdb44 = 0x78;
    SSTICK_OBJ_138();
    return;
  case 4:
    _DAT_801cdb44 = 0x32;
    DAT_801946f8 = 5;
    if (iVar1 != 1) {
      DAT_801946f8 = 0x32;
      SSTICK_OBJ_138();
      return;
    }
SSTICK_OBJ_BC:
    SSTICK_OBJ_138();
    return;
  case 5:
    if (iVar1 != 0) {
      if (iVar1 != 1) {
        SSTICK_OBJ_124();
        return;
      }
      goto SSTICK_OBJ_110;
    }
    break;
  default:
    _DAT_801cdb44 = param_1;
    return;
  case -0x452e541f:
    break;
  }
  _DAT_801cdb44 = 0x3c;
  SSTICK_OBJ_138();
  return;
}



/* 8012ed24 */
/* existing catalogue symbol. switch dispatch / invokes SSTICK_OBJ_124, SSTICK_OBJ_138 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void SSTICK_OBJ_4C(int param_1)

{
  switch(DAT_801946f8) {
  case 0:
    if ((param_1 != 0) && (param_1 == 1)) {
SSTICK_OBJ_110:
      _DAT_801cdb44 = 0x32;
      SSTICK_OBJ_138();
      return;
    }
    break;
  case 1:
    DAT_801946f8 = 0x3c;
    _DAT_801cdb44 = 0x3c;
    if (param_1 == 0) {
      DAT_801946f8 = 5;
    }
    goto SSTICK_OBJ_BC;
  case 2:
    _DAT_801cdb44 = 0xf0;
    SSTICK_OBJ_138();
    return;
  case 3:
    _DAT_801cdb44 = 0x78;
    SSTICK_OBJ_138();
    return;
  case 4:
    _DAT_801cdb44 = 0x32;
    DAT_801946f8 = 5;
    if (param_1 != 1) {
      DAT_801946f8 = 0x32;
      SSTICK_OBJ_138();
      return;
    }
SSTICK_OBJ_BC:
    SSTICK_OBJ_138();
    return;
  case 5:
    if (param_1 != 0) {
      if (param_1 != 1) {
        SSTICK_OBJ_124();
        return;
      }
      goto SSTICK_OBJ_110;
    }
    break;
  default:
    _DAT_801cdb44 = DAT_801946f8;
    return;
  case 0xbad1abe1:
    break;
  }
  _DAT_801cdb44 = 0x3c;
  SSTICK_OBJ_138();
  return;
}



/* 8012ed5c */
/* existing catalogue symbol. invokes SSTICK_OBJ_138 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void SSTICK_OBJ_84(int param_1)

{
  _DAT_801cdb44 = 0x32;
  if (param_1 != 1) {
    DAT_801946f8 = 0x32;
    SSTICK_OBJ_138();
    return;
  }
  DAT_801946f8 = 5;
  SSTICK_OBJ_138();
  return;
}



/* 8012ed80 */
/* existing catalogue symbol. invokes SSTICK_OBJ_138 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void SSTICK_OBJ_A8(int param_1)

{
  DAT_801946f8 = 0x3c;
  _DAT_801cdb44 = 0x3c;
  if (param_1 == 0) {
    DAT_801946f8 = 5;
  }
  SSTICK_OBJ_138();
  return;
}



/* 8012eda0 */
/* existing catalogue symbol. invokes SSTICK_OBJ_138 / body: _DAT_801cdb44 = 0x78; SSTICK_OBJ_138(); return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void SSTICK_OBJ_C8(void)

{
  _DAT_801cdb44 = 0x78;
  SSTICK_OBJ_138();
  return;
}



/* 8012edb0 */
/* existing catalogue symbol. invokes SSTICK_OBJ_138 / body: _DAT_801cdb44 = 0xf0; SSTICK_OBJ_138(); return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void SSTICK_OBJ_D8(void)

{
  _DAT_801cdb44 = 0xf0;
  SSTICK_OBJ_138();
  return;
}



/* 8012edc0 */
/* existing catalogue symbol. invokes SSTICK_OBJ_124, SSTICK_OBJ_138 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void SSTICK_OBJ_E8(int param_1)

{
  if (param_1 == 0) {
    _DAT_801cdb44 = 0x3c;
    SSTICK_OBJ_138();
    return;
  }
  if (param_1 != 1) {
    SSTICK_OBJ_124();
    return;
  }
  _DAT_801cdb44 = 0x32;
  SSTICK_OBJ_138();
  return;
}



/* 8012edd8 */
/* existing catalogue symbol. invokes SSTICK_OBJ_138 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void SSTICK_OBJ_100(int param_1)

{
  if ((param_1 != 0) && (param_1 == 1)) {
    _DAT_801cdb44 = 0x32;
    SSTICK_OBJ_138();
    return;
  }
  _DAT_801cdb44 = 0x3c;
  SSTICK_OBJ_138();
  return;
}



/* 8012edfc */
/* existing catalogue symbol. invokes SSTICK_OBJ_138 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void SSTICK_OBJ_124(void)

{
  undefined4 in_v0;
  
  _DAT_801cdb44 = in_v0;
  SSTICK_OBJ_138();
  return;
}



/* 8012ee08 */
/* existing catalogue symbol. body: undefined4 in_v1; _DAT_801cdb44 = in_v1; return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void switchD_8012ed54::caseD_7(void)

{
  undefined4 in_v1;
  
  _DAT_801cdb44 = in_v1;
  return;
}



/* 8012ee10 */
/* existing catalogue symbol. body: return; */


void SSTICK_OBJ_138(void)

{
  return;
}



/* 8012ee28 */
/* existing catalogue symbol. invokes TEMPO_OBJ_124, TEMPO_OBJ_130, TEMPO_OBJ_204, trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void _SsSndTempo(int param_1,short param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = *(int *)(&DAT_801cdb48 + ((param_1 << 0x10) >> 0xe)) + param_2 * 0xb0;
  iVar1 = *(int *)(iVar4 + 0xa8) + -1;
  *(int *)(iVar4 + 0xa8) = iVar1;
  if (iVar1 < 0) {
    iVar1 = param_2 * 0xb0 + *(int *)(&DAT_801cdb48 + ((param_1 << 0x10) >> 0xe));
    *(uint *)(iVar1 + 0x98) = *(uint *)(iVar1 + 0x98) & 0xffffffbf;
    TEMPO_OBJ_204();
    return;
  }
  iVar3 = (int)*(short *)(iVar4 + 0x4e);
  if (iVar3 < 1) {
    uVar2 = *(uint *)(iVar4 + 0x94);
    if (*(uint *)(iVar4 + 0xac) < uVar2) {
      *(uint *)(iVar4 + 0x94) = uVar2 + iVar3;
      TEMPO_OBJ_124();
      return;
    }
    if (uVar2 < *(uint *)(iVar4 + 0xac)) {
      *(uint *)(iVar4 + 0x94) = uVar2 - iVar3;
      if (*(uint *)(iVar4 + 0xac) < uVar2 - iVar3) {
        *(uint *)(iVar4 + 0x94) = *(uint *)(iVar4 + 0xac);
      }
    }
  }
  else {
    if (iVar3 == 0) {
      trap(0x1c00);
    }
    if ((iVar3 == -1) && (iVar1 == -0x80000000)) {
      trap(0x1800);
    }
    if (iVar1 % iVar3 != 0) {
      return;
    }
    uVar2 = *(uint *)(iVar4 + 0x94);
    iVar1 = uVar2 - 1;
    if ((*(uint *)(iVar4 + 0xac) < uVar2) || (iVar1 = uVar2 + 1, uVar2 < *(uint *)(iVar4 + 0xac))) {
      *(int *)(iVar4 + 0x94) = iVar1;
      TEMPO_OBJ_130();
      return;
    }
  }
  uVar2 = (uint)((int)*(short *)(iVar4 + 0x50) * *(int *)(iVar4 + 0x94) * 10) /
          (uint)(_DAT_801cdb44 * 0x3c);
  if (_DAT_801cdb44 * 0x3c == 0) {
    trap(0x1c00);
  }
  *(short *)(iVar4 + 0x54) = (short)uVar2;
  if ((int)(uVar2 << 0x10) < 1) {
    *(undefined2 *)(iVar4 + 0x54) = 1;
  }
  if ((*(int *)(iVar4 + 0xa8) == 0) || (*(int *)(iVar4 + 0x94) == *(int *)(iVar4 + 0xac))) {
    iVar1 = param_2 * 0xb0 + *(int *)(&DAT_801cdb48 + ((param_1 << 0x10) >> 0xe));
    *(uint *)(iVar1 + 0x98) = *(uint *)(iVar1 + 0x98) & 0xffffffbf;
    iVar1 = param_2 * 0xb0 + *(int *)(&DAT_801cdb48 + ((param_1 << 0x10) >> 0xe));
    *(uint *)(iVar1 + 0x98) = *(uint *)(iVar1 + 0x98) & 0xffffff7f;
  }
  return;
}



/* 8012ef4c */
/* existing catalogue symbol. invokes trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void TEMPO_OBJ_124(undefined4 param_1,short param_2,int param_3,int param_4)

{
  int in_v0;
  int iVar1;
  undefined4 in_t0;
  uint uVar2;
  
  if (in_v0 != 0) {
    *(undefined4 *)(param_4 + 0x94) = in_t0;
  }
  uVar2 = (uint)((int)*(short *)(param_4 + 0x50) * *(int *)(param_4 + 0x94) * 10) /
          (uint)(_DAT_801cdb44 * 0x3c);
  if (_DAT_801cdb44 * 0x3c == 0) {
    trap(0x1c00);
  }
  *(short *)(param_4 + 0x54) = (short)uVar2;
  if ((int)(uVar2 << 0x10) < 1) {
    *(undefined2 *)(param_4 + 0x54) = 1;
  }
  if ((*(int *)(param_4 + 0xa8) == 0) || (*(int *)(param_4 + 0x94) == *(int *)(param_4 + 0xac))) {
    iVar1 = param_2 * 0xb0 + *(int *)(&DAT_801cdb48 + ((param_3 << 0x10) >> 0xe));
    *(uint *)(iVar1 + 0x98) = *(uint *)(iVar1 + 0x98) & 0xffffffbf;
    iVar1 = param_2 * 0xb0 + *(int *)(&DAT_801cdb48 + ((param_3 << 0x10) >> 0xe));
    *(uint *)(iVar1 + 0x98) = *(uint *)(iVar1 + 0x98) & 0xffffff7f;
  }
  return;
}



/* 8012ef58 */
/* existing catalogue symbol. invokes trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void TEMPO_OBJ_130(undefined4 param_1,short param_2,int param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = (uint)((int)*(short *)(param_4 + 0x50) * *(int *)(param_4 + 0x94) * 10) /
          (uint)(_DAT_801cdb44 * 0x3c);
  if (_DAT_801cdb44 * 0x3c == 0) {
    trap(0x1c00);
  }
  *(short *)(param_4 + 0x54) = (short)uVar2;
  if ((int)(uVar2 << 0x10) < 1) {
    *(undefined2 *)(param_4 + 0x54) = 1;
  }
  if ((*(int *)(param_4 + 0xa8) == 0) || (*(int *)(param_4 + 0x94) == *(int *)(param_4 + 0xac))) {
    iVar1 = param_2 * 0xb0 + *(int *)(&DAT_801cdb48 + ((param_3 << 0x10) >> 0xe));
    *(uint *)(iVar1 + 0x98) = *(uint *)(iVar1 + 0x98) & 0xffffffbf;
    iVar1 = param_2 * 0xb0 + *(int *)(&DAT_801cdb48 + ((param_3 << 0x10) >> 0xe));
    *(uint *)(iVar1 + 0x98) = *(uint *)(iVar1 + 0x98) & 0xffffff7f;
  }
  return;
}



/* 8012f02c */
/* existing catalogue symbol. body: int in_v1; *(uint *)(in_v1 + 0x98) = *(uint *)(in_v1 + 0x98) & 0xffffff7f; return; */


void TEMPO_OBJ_204(void)

{
  int in_v1;
  
  *(uint *)(in_v1 + 0x98) = *(uint *)(in_v1 + 0x98) & 0xffffff7f;
  return;
}



/* 8012f048 */
/* unresolved. visible returns -1 / invokes _SsVmVSetUp, trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int loader_entry_8012f048(ushort param_1,short param_2,ushort param_3,char param_4,undefined2 param_5,
                undefined2 param_6,short param_7,short param_8)

{
  char cVar1;
  undefined2 uVar2;
  int iVar3;
  undefined *puVar4;
  int iVar5;
  
  if (_DAT_801cdb3c != 1) {
    _DAT_801cdb3c = 1;
    if ((param_1 < 0x18) && (iVar3 = _SsVmVSetUp((int)param_2,(int)(short)param_3), iVar3 == 0)) {
      _DAT_801cebec = 0x21;
      iVar3 = (int)param_7;
      iVar5 = (int)param_8;
      DAT_801cebda = (undefined)param_5;
      DAT_801cebdb = (undefined)param_6;
      DAT_801cebdc = (undefined)param_7;
      if (iVar3 == iVar5) {
        DAT_801cebdd = '@';
      }
      else if (iVar5 < iVar3) {
        if (iVar3 == 0) {
          trap(0x1c00);
        }
        if ((iVar3 == -1) && (iVar5 << 6 == -0x80000000)) {
          trap(0x1800);
        }
        DAT_801cebdd = (char)((iVar5 << 6) / iVar3);
      }
      else {
        if (iVar5 == 0) {
          trap(0x1c00);
        }
        if ((iVar5 == -1) && (iVar3 << 6 == -0x80000000)) {
          trap(0x1800);
        }
        DAT_801cebdc = (undefined)param_8;
        DAT_801cebdd = '\x7f' - (char)((iVar3 << 6) / iVar5);
      }
      puVar4 = (undefined *)(((int)((uint)param_3 << 0x10) >> 0xc) + _DAT_801cebc4);
      DAT_801cebe2 = puVar4[1];
      DAT_801cebe3 = puVar4[4];
      DAT_801cebd8 = *puVar4;
      puVar4 = (undefined *)
               ((((int)param_4 + DAT_801cebdf * 0x10) * 0x10000 >> 0xb) + _DAT_801cebd0);
      DAT_801cebe7 = *puVar4;
      _DAT_801cebee = *(short *)(puVar4 + 0x16);
      DAT_801cebe5 = puVar4[2];
      DAT_801cebe6 = puVar4[3];
      DAT_801cebe8 = puVar4[4];
      DAT_801cebe9 = puVar4[5];
      DAT_801cebea = puVar4[1];
      DAT_801cebe4 = param_4;
      if (_DAT_801cebee != 0) {
        iVar3 = (short)param_1 * 0x36;
        _DAT_801cebf0 = param_1;
        *(undefined2 *)(iVar3 + -0x7fe31c10) = 0x21;
        *(short *)(iVar3 + -0x7fe31c08) = param_2;
        cVar1 = DAT_801cebdf;
        *(ushort *)(iVar3 + -0x7fe31c0c) = param_3;
        *(short *)(iVar3 + -0x7fe31c0e) = (short)cVar1;
        *(short *)(iVar3 + -0x7fe31c20) = _DAT_801cebee;
        cVar1 = DAT_801cebe4;
        *(undefined2 *)(iVar3 + -0x7fe31c12) = param_5;
        (&DAT_801ce3fd)[iVar3] = 1;
        *(undefined2 *)(iVar3 + -0x7fe31c1e) = 0;
        *(short *)(iVar3 + -0x7fe31c0a) = (short)cVar1;
        loader_entry_8012f408();
        if (_DAT_801cebee == 0xff) {
          loader_entry_8012ff88(param_1 & 0xff);
        }
        else {
          uVar2 = loader_entry_8012fdfc(param_5,param_6);
          loader_entry_801305d8(1,uVar2);
        }
        _DAT_801cdb3c = 0;
        return (int)(short)param_1;
      }
    }
    _DAT_801cdb3c = 0;
  }
  return -1;
}



/* 8012f390 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 loader_entry_8012f390(ushort param_1)

{
  undefined4 uVar1;
  
  if (_DAT_801cdb3c == 1) {
    uVar1 = 0xffffffff;
  }
  else {
    _DAT_801cdb3c = 1;
    uVar1 = 0xffffffff;
    if (param_1 < 0x18) {
      _DAT_801cebf0 = param_1;
      loader_entry_80130508(0);
      uVar1 = 0;
      _DAT_801cdb3c = 0;
    }
    else {
      _DAT_801cdb3c = 0;
    }
  }
  return uVar1;
}



/* 8012f408 */
/* unresolved. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void loader_entry_8012f408(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  uint uVar4;
  uint *puVar5;
  int iVar6;
  int iVar7;
  
  iVar6 = 0;
  uVar4 = (uint)_DAT_801cebf0;
  puVar5 = (uint *)&DAT_801cea98;
  *(undefined2 *)((short)_DAT_801cebf0 * 0x36 + -0x7fe31c1a) = 0x7fff;
  do {
    iVar6 = iVar6 + 1;
    *puVar5 = *puVar5 & ~(1 << ((int)(short)_DAT_801cebf0 & 0x1fU));
    puVar5 = puVar5 + 1;
  } while (iVar6 < 0x10);
  if ((_DAT_801cebee & 1) == 0) {
    uVar2 = *(undefined2 *)((((short)_DAT_801cebee + -1) / 2) * 0x10 + _DAT_801cebc4 + 0xe);
  }
  else {
    uVar2 = *(undefined2 *)((((short)_DAT_801cebee + -1) / 2) * 0x10 + _DAT_801cebc4 + 0xc);
  }
  *(undefined2 *)(&DAT_801ce916 + ((int)(uVar4 << 0x13) >> 0xf)) = uVar2;
  (&DAT_801ce8f0)[(short)_DAT_801cebf0] = (&DAT_801ce8f0)[(short)_DAT_801cebf0] | 8;
  iVar7 = (int)(uVar4 << 0x13) >> 0xf;
  iVar6 = (DAT_801cebdf * 0x10 + (int)DAT_801cebe4) * 0x20 + _DAT_801cebd0;
  *(undefined2 *)(&DAT_801ce918 + iVar7) = *(undefined2 *)(iVar6 + 0x10);
  uVar1 = *(ushort *)(iVar6 + 0x12);
  uVar3 = _DAT_801ceb78 + (uVar1 & 0x1f);
  if (0x1f < (short)uVar3) {
    uVar3 = 0x1f;
  }
  *(ushort *)(&DAT_801ce91a + iVar7) = uVar3 | uVar1 & 0xffe0;
  (&DAT_801ce8f0)[(short)_DAT_801cebf0] = (&DAT_801ce8f0)[(short)_DAT_801cebf0] | 0x30;
  return;
}



/* 8012f5d8 */
/* unresolved. body: _DAT_801ceb78 = 0; return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Possible VM_DOFF.OBJ/_SsVmDamperOff */

void loader_entry_8012f5d8(void)

{
  _DAT_801ceb78 = 0;
  return;
}



/* 8012f5e8 */
/* unresolved. loop / indirect call expression / invokes SpuGetVoiceEnvelope, SpuSetKey, SpuSetVoiceAttr */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void loader_entry_8012f5e8(void)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  char *pcVar7;
  int iVar8;
  byte *pbVar9;
  short *psVar10;
  short *psVar11;
  ushort *puVar12;
  ushort *puVar13;
  ushort *puVar14;
  ushort *puVar15;
  SpuVoiceAttr SStack_68;
  
  _DAT_801cea94 = _DAT_801cea94 + 1 & 0xf;
  *(undefined4 *)(&DAT_801cea98 + _DAT_801cea94 * 4) = 0;
  uVar4 = 0;
  if ('\0' < DAT_801cebd4) {
    psVar10 = (short *)0x801ce3e6;
    iVar6 = 0;
    do {
      SpuGetVoiceEnvelope(uVar4,psVar10);
      if (*(short *)(iVar6 + -0x7fe31c1a) == 0) {
        *(uint *)(&DAT_801cea98 + _DAT_801cea94 * 4) =
             *(uint *)(&DAT_801cea98 + _DAT_801cea94 * 4) | 1 << (uVar4 & 0x1f);
      }
      psVar10 = psVar10 + 0x1b;
      uVar4 = uVar4 + 1;
      iVar6 = iVar6 + 0x36;
    } while ((int)uVar4 < (int)DAT_801cebd4);
  }
  iVar6 = 0;
  if (DAT_801cec08 == '\0') {
    uVar4 = 0xffffffff;
    puVar2 = (uint *)&DAT_801cea98;
    do {
      iVar6 = iVar6 + 1;
      uVar4 = uVar4 & *puVar2;
      puVar2 = puVar2 + 1;
    } while (iVar6 < 0xf);
    uVar5 = 0;
    if ('\0' < DAT_801cebd4) {
      pcVar7 = &DAT_801ce3fd;
      do {
        uVar3 = 1 << (uVar5 & 0x1f);
        if ((uVar4 & uVar3) != 0) {
          if (*pcVar7 == '\x02') {
            uVar1 = 0;
            if (0xf < (int)uVar5) {
              uVar3 = 0;
              uVar1 = 1 << (uVar5 - 0x10 & 0x1f);
            }
            loader_entry_80132d58(0,(uVar1 & 0xff) << 0x10 | (int)(short)uVar3);
          }
          *pcVar7 = '\0';
        }
        uVar5 = uVar5 + 1;
        pcVar7 = pcVar7 + 0x36;
      } while ((int)uVar5 < (int)DAT_801cebd4);
    }
  }
  iVar6 = 0;
  _DAT_801ce3d0 = _DAT_801ce3d0 & ~_DAT_801cead8;
  iVar8 = 0;
  _DAT_801ce3d2 = _DAT_801ce3d2 & ~_DAT_801ceada;
  do {
    if (*(short *)(iVar8 + -0x7fe31c02) != 0) {
      (*_DAT_801cea90)(iVar6);
    }
    if (*(short *)(iVar8 + -0x7fe31bf6) != 0) {
      (*_DAT_801ce908)(iVar6);
    }
    iVar6 = iVar6 + 1;
    iVar8 = iVar8 + 0x36;
  } while (iVar6 < 0x18);
  uVar4 = 0;
  pbVar9 = &DAT_801ce8f0;
  psVar10 = (short *)&DAT_801ce910;
  puVar15 = (ushort *)&DAT_801ce91a;
  puVar14 = (ushort *)&DAT_801ce918;
  puVar13 = (ushort *)&DAT_801ce916;
  puVar12 = (ushort *)&DAT_801ce914;
  psVar11 = (short *)&DAT_801ce912;
  do {
    SStack_68.voice = 1 << (uVar4 & 0x1f);
    SStack_68.mask = 0;
    if ((*pbVar9 & 1) != 0) {
      SStack_68.mask = 3;
      SStack_68.volume.left = *psVar10;
      SStack_68.volume.right = *psVar11;
    }
    if ((*pbVar9 & 4) != 0) {
      SStack_68.mask = SStack_68.mask | 0x10;
      SStack_68.pitch = *puVar12;
    }
    if ((*pbVar9 & 8) != 0) {
      SStack_68.mask = SStack_68.mask | 0x80;
      SStack_68.addr = (uint)*puVar13 << 3;
    }
    if ((*pbVar9 & 0x10) != 0) {
      SStack_68.mask = SStack_68.mask | 0x60000;
      SStack_68.adsr1 = *puVar14;
      SStack_68.adsr2 = *puVar15;
    }
    if (SStack_68.mask != 0) {
      SpuSetVoiceAttr(&SStack_68);
    }
    *pbVar9 = 0;
    pbVar9 = pbVar9 + 1;
    puVar15 = puVar15 + 8;
    puVar14 = puVar14 + 8;
    puVar13 = puVar13 + 8;
    puVar12 = puVar12 + 8;
    psVar11 = psVar11 + 8;
    uVar4 = uVar4 + 1;
    psVar10 = psVar10 + 8;
  } while ((int)uVar4 < 0x18);
  SpuSetKey(0,(uint)CONCAT12(DAT_801ceada,_DAT_801cead8));
  SpuSetKey(1,(uint)CONCAT12(DAT_801ce3d2,_DAT_801ce3d0));
  loader_entry_80133098(8,(uint)CONCAT12(DAT_801ce3d6,_DAT_801ce3d4));
  loader_entry_80132d58(8,(uint)CONCAT12(DAT_801ce3da,_DAT_801ce3d8));
  _DAT_801cead8 = 0;
  _DAT_801ceada = 0;
  _DAT_801ce3d0 = 0;
  _DAT_801ce3d2 = 0;
  _DAT_801ce3d8 = 0;
  _DAT_801ce3da = 0;
  return;
}



/* 8012f5f0 */
/* unresolved. loop / indirect call expression / invokes SpuGetVoiceEnvelope, SpuSetKey, SpuSetVoiceAttr */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void loader_entry_8012f5f0(void)

{
  int in_v0;
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  char *pcVar7;
  int iVar8;
  byte *pbVar9;
  short *psVar10;
  short *psVar11;
  ushort *puVar12;
  ushort *puVar13;
  ushort *puVar14;
  ushort *puVar15;
  SpuVoiceAttr local_68;
  
  _DAT_801cea94 = in_v0 + 1U & 0xf;
  *(undefined4 *)(&DAT_801cea98 + _DAT_801cea94 * 4) = 0;
  uVar4 = 0;
  if ('\0' < DAT_801cebd4) {
    psVar10 = (short *)0x801ce3e6;
    iVar6 = 0;
    do {
      SpuGetVoiceEnvelope(uVar4,psVar10);
      if (*(short *)(iVar6 + -0x7fe31c1a) == 0) {
        *(uint *)(&DAT_801cea98 + _DAT_801cea94 * 4) =
             *(uint *)(&DAT_801cea98 + _DAT_801cea94 * 4) | 1 << (uVar4 & 0x1f);
      }
      psVar10 = psVar10 + 0x1b;
      uVar4 = uVar4 + 1;
      iVar6 = iVar6 + 0x36;
    } while ((int)uVar4 < (int)DAT_801cebd4);
  }
  iVar6 = 0;
  if (DAT_801cec08 == '\0') {
    uVar4 = 0xffffffff;
    puVar2 = (uint *)&DAT_801cea98;
    do {
      iVar6 = iVar6 + 1;
      uVar4 = uVar4 & *puVar2;
      puVar2 = puVar2 + 1;
    } while (iVar6 < 0xf);
    uVar5 = 0;
    if ('\0' < DAT_801cebd4) {
      pcVar7 = &DAT_801ce3fd;
      do {
        uVar3 = 1 << (uVar5 & 0x1f);
        if ((uVar4 & uVar3) != 0) {
          if (*pcVar7 == '\x02') {
            uVar1 = 0;
            if (0xf < (int)uVar5) {
              uVar3 = 0;
              uVar1 = 1 << (uVar5 - 0x10 & 0x1f);
            }
            loader_entry_80132d58(0,(uVar1 & 0xff) << 0x10 | (int)(short)uVar3);
          }
          *pcVar7 = '\0';
        }
        uVar5 = uVar5 + 1;
        pcVar7 = pcVar7 + 0x36;
      } while ((int)uVar5 < (int)DAT_801cebd4);
    }
  }
  iVar6 = 0;
  _DAT_801ce3d0 = _DAT_801ce3d0 & ~_DAT_801cead8;
  iVar8 = 0;
  _DAT_801ce3d2 = _DAT_801ce3d2 & ~_DAT_801ceada;
  do {
    if (*(short *)(iVar8 + -0x7fe31c02) != 0) {
      (*_DAT_801cea90)(iVar6);
    }
    if (*(short *)(iVar8 + -0x7fe31bf6) != 0) {
      (*_DAT_801ce908)(iVar6);
    }
    iVar6 = iVar6 + 1;
    iVar8 = iVar8 + 0x36;
  } while (iVar6 < 0x18);
  uVar4 = 0;
  pbVar9 = &DAT_801ce8f0;
  psVar10 = (short *)&DAT_801ce910;
  puVar15 = (ushort *)&DAT_801ce91a;
  puVar14 = (ushort *)&DAT_801ce918;
  puVar13 = (ushort *)&DAT_801ce916;
  puVar12 = (ushort *)&DAT_801ce914;
  psVar11 = (short *)&DAT_801ce912;
  do {
    local_68.voice = 1 << (uVar4 & 0x1f);
    local_68.mask = 0;
    if ((*pbVar9 & 1) != 0) {
      local_68.mask = 3;
      local_68.volume.left = *psVar10;
      local_68.volume.right = *psVar11;
    }
    if ((*pbVar9 & 4) != 0) {
      local_68.mask = local_68.mask | 0x10;
      local_68.pitch = *puVar12;
    }
    if ((*pbVar9 & 8) != 0) {
      local_68.mask = local_68.mask | 0x80;
      local_68.addr = (uint)*puVar13 << 3;
    }
    if ((*pbVar9 & 0x10) != 0) {
      local_68.mask = local_68.mask | 0x60000;
      local_68.adsr1 = *puVar14;
      local_68.adsr2 = *puVar15;
    }
    if (local_68.mask != 0) {
      SpuSetVoiceAttr(&local_68);
    }
    *pbVar9 = 0;
    pbVar9 = pbVar9 + 1;
    puVar15 = puVar15 + 8;
    puVar14 = puVar14 + 8;
    puVar13 = puVar13 + 8;
    puVar12 = puVar12 + 8;
    psVar11 = psVar11 + 8;
    uVar4 = uVar4 + 1;
    psVar10 = psVar10 + 8;
  } while ((int)uVar4 < 0x18);
  SpuSetKey(0,(uint)CONCAT12(DAT_801ceada,_DAT_801cead8));
  SpuSetKey(1,(uint)CONCAT12(DAT_801ce3d2,_DAT_801ce3d0));
  loader_entry_80133098(8,(uint)CONCAT12(DAT_801ce3d6,_DAT_801ce3d4));
  loader_entry_80132d58(8,(uint)CONCAT12(DAT_801ce3da,_DAT_801ce3d8));
  _DAT_801cead8 = 0;
  _DAT_801ceada = 0;
  _DAT_801ce3d0 = 0;
  _DAT_801ce3d2 = 0;
  _DAT_801ce3d8 = 0;
  _DAT_801ce3da = 0;
  return;
}



/* 8012fa78 */
/* unresolved. loop / invokes SpuInitMalloc, SpuSetVoiceAttr */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void loader_entry_8012fa78(byte param_1)

{
  uint uVar1;
  int iVar2;
  ushort uVar3;
  SpuVoiceAttr local_60;
  
  loader_entry_80133858(0);
  _DAT_801ceb78 = 0;
  SpuInitMalloc(0x20,(char *)0x801ceca0);
  uVar3 = 0;
  uVar1 = 0;
  do {
    *(undefined2 *)(&DAT_801ce910 + uVar1 * 2) = 0;
    uVar3 = uVar3 + 1;
    uVar1 = (uint)uVar3;
  } while (uVar3 < 0xc0);
  uVar3 = 0;
  uVar1 = 0;
  do {
    (&DAT_801ce8f0)[uVar1] = 0;
    uVar3 = uVar3 + 1;
    uVar1 = (uint)uVar3;
  } while (uVar3 < 0x18);
  _DAT_801cec50 = 0;
  uVar3 = 0;
  uVar1 = 0;
  do {
    *(undefined *)(uVar1 + 0x801cebf8) = 0;
    uVar3 = uVar3 + 1;
    uVar1 = (uint)uVar3;
  } while (uVar3 < 0x10);
  DAT_801cebd4 = param_1;
  if (0x17 < param_1) {
    DAT_801cebd4 = 0x18;
  }
  uVar1 = 0;
  local_60.mask = 0x60093;
  local_60.pitch = 0x1000;
  local_60.addr = 0x1000;
  local_60.adsr1 = 0x80ff;
  local_60.volume.left = 0;
  local_60.volume.right = 0;
  local_60.adsr2 = 0x4000;
  if ('\0' < (char)DAT_801cebd4) {
    do {
      iVar2 = (uVar1 & 0xffff) * 0x36;
      local_60.voice = 1 << (uVar1 & 0x1f);
      *(undefined2 *)(iVar2 + -0x7fe31c1e) = 0x18;
      *(undefined2 *)(iVar2 + -0x7fe31c20) = 0xff;
      (&DAT_801ce3fd)[iVar2] = 0;
      *(undefined2 *)(iVar2 + -0x7fe31c1c) = 0;
      *(undefined2 *)(iVar2 + -0x7fe31c1a) = 0;
      *(undefined2 *)(iVar2 + -0x7fe31c10) = 0xffff;
      *(undefined2 *)(iVar2 + -0x7fe31c0e) = 0;
      *(undefined2 *)(iVar2 + -0x7fe31c0c) = 0;
      *(undefined2 *)(iVar2 + -0x7fe31c0a) = 0xff;
      *(undefined2 *)(iVar2 + -0x7fe31c18) = 0;
      *(undefined2 *)(iVar2 + -0x7fe31c14) = 0;
      *(undefined *)(iVar2 + -0x7fe31c16) = 0x40;
      *(undefined2 *)(iVar2 + -0x7fe31c02) = 0;
      *(undefined2 *)(iVar2 + -0x7fe31c00) = 0;
      *(undefined2 *)(iVar2 + -0x7fe31bfe) = 0;
      *(undefined2 *)(iVar2 + -0x7fe31bfc) = 0;
      *(undefined2 *)(iVar2 + -0x7fe31bf6) = 0;
      *(undefined2 *)(iVar2 + -0x7fe31bf4) = 0;
      *(undefined2 *)(iVar2 + -0x7fe31bf2) = 0;
      *(undefined2 *)(iVar2 + -0x7fe31bf0) = 0;
      *(undefined2 *)(iVar2 + -0x7fe31bee) = 0;
      *(undefined2 *)(iVar2 + -0x7fe31bfa) = 0;
      SpuSetVoiceAttr(&local_60);
      _DAT_801cebf0 = (undefined2)uVar1;
      loader_entry_80130508(1);
      uVar1 = uVar1 + 1;
    } while ((int)(uVar1 & 0xffff) < (int)(char)DAT_801cebd4);
  }
  _DAT_801ceae0 = 0;
  _DAT_801ceae8 = 0x3fff;
  _DAT_801ceaea = 0x3fff;
  _DAT_801ceae4 = 0;
  _DAT_801ce3d0 = 0;
  _DAT_801ce3d2 = 0;
  _DAT_801cead8 = 0;
  _DAT_801ce3d4 = 0;
  _DAT_801ce3d6 = 0;
  _DAT_801ce3d8 = 0;
  _DAT_801ce3da = 0;
  DAT_801cec08 = 0;
  _DAT_801cebc0 = 0;
  _DAT_801cebc2 = 0x80;
  loader_entry_8012f5e8();
  return;
}



/* 8012fdc8 */
/* unresolved. body: undefined2 uVar1; uVar1 = FUN_8012fe64((int)DAT_801cebda,0,DAT_801cebe8,DAT_801cebe9); return uVar1; */


undefined2 loader_entry_8012fdc8(void)

{
  undefined2 uVar1;
  
  uVar1 = loader_entry_8012fe64((int)DAT_801cebda,0,DAT_801cebe8,DAT_801cebe9);
  return uVar1;
}



/* 8012fdfc */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 loader_entry_8012fdfc(short param_1,short param_2)

{
  undefined2 uVar1;
  int iVar2;
  
  iVar2 = (((int)DAT_801cebe4 + DAT_801cebdf * 0x10) * 0x10000 >> 0xb) + _DAT_801cebd0;
  uVar1 = loader_entry_8012fe64((int)param_1,(int)param_2,*(undefined *)(iVar2 + 4),*(undefined *)(iVar2 + 5)
                      );
  return uVar1;
}



/* 8012fe64 */
/* unresolved. Purpose unresolved */


uint loader_entry_8012fe64(short param_1,int param_2,ushort param_3,uint param_4)

{
  int iVar1;
  short sVar2;
  uint uVar3;
  short sVar4;
  int iVar5;
  
  iVar5 = (int)(((param_4 & 0xff) + param_2) * 0x10000) >> 0x10;
  iVar1 = iVar5;
  if (iVar5 < 0) {
    iVar1 = iVar5 + 0x7f;
  }
  sVar2 = (param_1 + (short)(iVar1 >> 7)) - (param_3 & 0xff);
  iVar5 = iVar5 + (iVar1 >> 7) * -0x80;
  if (iVar5 * 0x10000 < 0) {
    iVar5 = iVar5 + 0x80;
    iVar1 = iVar5 * 0x10000 >> 0x10;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0x7f;
    }
    sVar2 = sVar2 + -1 + (short)(iVar1 >> 7);
  }
  sVar4 = sVar2 / 0xc + -2;
  iVar1 = (int)sVar2 % 0xc;
  if (iVar1 * 0x10000 < 0) {
    iVar1 = iVar1 + 0xc;
    sVar4 = sVar2 / 0xc + -3;
  }
  if (sVar4 < 0) {
    uVar3 = -(int)sVar4;
    uVar3 = (uint)(((int)((uint)*(ushort *)(&DAT_80194738 + ((iVar1 << 0x10) >> 0xf)) *
                         (uint)*(ushort *)(&DAT_80194750 + ((iVar5 << 0x10) >> 0xf))) >> 0x10) +
                  (1 << (uVar3 - 1 & 0x1f))) >> (uVar3 & 0x1f);
  }
  else {
    uVar3 = 0x3fff;
  }
  return uVar3 & 0xffff;
}



/* 8012ff88 */
/* unresolved. loop / invokes SpuSetNoiseClock */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void loader_entry_8012ff88(uint param_1)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  
  uVar6 = (uint)(((int)((int)DAT_801cebdc * (uint)*(byte *)(_DAT_801cebcc + 0x18) * 0x3fff) / 0x3f01
                 ) * (int)DAT_801cebe2 * (int)DAT_801cebe5) / 0x3f01;
  iVar4 = *(int *)(&DAT_801cdb48 + (_DAT_801cebec & 0xff) * 4) +
          ((int)((int)(short)_DAT_801cebec & 0xff00U) >> 8) * 0xb0;
  uVar7 = uVar6;
  if ((int)(short)_DAT_801cebec != 0x21) {
    uVar7 = (uVar6 * *(ushort *)(iVar4 + 0x58)) / 0x7f;
    uVar6 = (uVar6 * *(ushort *)(iVar4 + 0x5a)) / 0x7f;
  }
  uVar5 = (uint)DAT_801cebe6;
  if (uVar5 < 0x40) {
    uVar6 = (uVar6 * uVar5) / 0x3f;
  }
  else {
    uVar7 = (uVar7 * (0x7f - uVar5)) / 0x3f;
  }
  uVar5 = (uint)DAT_801cebe3;
  if (uVar5 < 0x40) {
    uVar6 = (uVar6 * uVar5) / 0x3f;
  }
  else {
    uVar7 = (uVar7 * (0x7f - uVar5)) / 0x3f;
  }
  uVar5 = (uint)DAT_801cebdd;
  if (uVar5 < 0x40) {
    uVar6 = (uVar5 * uVar6) / 0x3f;
  }
  else {
    uVar7 = (uVar7 * (0x7f - uVar5)) / 0x3f;
  }
  uVar5 = uVar6;
  if ((_DAT_801cebc0 == 1) && (uVar5 = uVar7, uVar7 < uVar6)) {
    uVar5 = uVar6;
    uVar7 = uVar6;
  }
  if (_DAT_801cebec != 0x21) {
    uVar7 = (uVar7 * uVar7) / 0x3fff;
    uVar5 = (uVar5 * uVar5) / 0x3fff;
  }
  SpuSetNoiseClock((int)DAT_801cebda - (int)DAT_801cebe8 & 0x3f);
  uVar6 = param_1 & 0xff;
  *(short *)(&DAT_801ce912 + uVar6 * 0x10) = (short)uVar5;
  bVar1 = (&DAT_801ce8f0)[uVar6];
  *(short *)(&DAT_801ce910 + uVar6 * 0x10) = (short)uVar7;
  (&DAT_801ce8f0)[uVar6] = bVar1 | 3;
  cVar2 = DAT_801cebd4;
  if (uVar6 < 0x10) {
    _DAT_801ce3d8 = (ushort)(1 << (param_1 & 0x1f));
    _DAT_801ce3da = 0;
  }
  else {
    _DAT_801ce3d8 = 0;
    _DAT_801ce3da = (ushort)(1 << (uVar6 - 0x10 & 0x1f));
  }
  *(undefined2 *)((param_1 & 0xff) * 0x36 + -0x7fe31c1c) = 10;
  iVar4 = 0;
  if ('\0' < cVar2) {
    iVar3 = 0;
    do {
      if ((DAT_801946b8 & 1 << (iVar3 >> 0x10 & 0x1fU)) == 0) {
        iVar3 = (iVar3 >> 0x10) * 0x36;
        (&DAT_801ce3fd)[iVar3] = (&DAT_801ce3fd)[iVar3] & 1;
      }
      iVar4 = iVar4 + 1;
      iVar3 = iVar4 * 0x10000;
    } while (iVar4 * 0x10000 >> 0x10 < (int)DAT_801cebd4);
  }
  (&DAT_801ce3fd)[(param_1 & 0xff) * 0x36] = 2;
  _DAT_801ce3d0 = _DAT_801ce3d0 | _DAT_801ce3d8;
  _DAT_801ce3d2 = _DAT_801ce3d2 | _DAT_801ce3da;
  _DAT_801cead8 = _DAT_801cead8 & ~_DAT_801ce3d0;
  _DAT_801ceada = _DAT_801ceada & ~_DAT_801ce3d2;
  if ((DAT_801cebea & 4) == 0) {
    _DAT_801ce3d4 = _DAT_801ce3d4 & ~_DAT_801ce3d8;
    _DAT_801ce3d6 = _DAT_801ce3d6 & ~_DAT_801ce3da;
  }
  else {
    _DAT_801ce3d4 = _DAT_801ce3d4 | _DAT_801ce3d8;
    _DAT_801ce3d6 = _DAT_801ce3d6 | _DAT_801ce3da;
  }
  return;
}


