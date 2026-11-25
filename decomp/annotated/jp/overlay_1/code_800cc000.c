/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800cc5d8 */
/* upstream candidate. loop / visible returns 0x4000000 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_1_t1_phase2_800cc5d8(void)

{
  undefined2 *puVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  
  iVar5 = 0;
  *(undefined *)(_DAT_800bce60 + 0x95e) = 0;
  *(undefined *)(_DAT_800bce60 + 0x95f) = 0;
  iVar4 = _DAT_800bce60;
  puVar1 = (undefined2 *)(_DAT_800bce60 + 0x390);
  uVar2 = *(undefined2 *)(_DAT_800bce60 + 0x392);
  *(uint *)(_DAT_800bce60 + 0x96c) = *(uint *)(_DAT_800bce60 + 0x96c) & 0xfffffff7;
  *(undefined2 *)(iVar4 + 0x38c) = *puVar1;
  *(undefined2 *)(iVar4 + 0x38e) = uVar2;
  DAT_800dd9d0 = func_0x80027410(0xe4);
  do {
    uVar3 = func_0x80027410(0x2000);
    iVar4 = iVar5 << 0x10;
    iVar5 = iVar5 + 1;
    *(undefined4 *)(DAT_800dd9d0 + (iVar4 >> 0xe)) = uVar3;
  } while (iVar5 * 0x10000 >> 0x10 < 2);
  overlay_1_t1_queue_setup_800da25c();
  iVar4 = DAT_800dd9d0;
  *(undefined *)(DAT_800dd9d0 + 0x58) = 0;
  iVar5 = DAT_800dd9d0;
  *(undefined2 *)(iVar4 + 0xc) = 1;
  *(undefined2 *)(iVar4 + 0xe) = 0;
  *(undefined4 *)(iVar4 + 0x44) = 0;
  *(undefined2 *)(iVar4 + 0x12) = 0;
  *(undefined4 *)(iVar4 + 0x40) = 0;
  *(undefined4 *)(iVar4 + 0x78) = 0;
  *(undefined *)(iVar5 + 0x59) = 0;
  *(undefined *)(DAT_800dd9d0 + 0x5a) = 0;
  *(undefined *)(DAT_800dd9d0 + 0x5d) = 0;
  *(undefined *)(DAT_800dd9d0 + 0x5f) = 0;
  *(undefined *)(DAT_800dd9d0 + 0x60) = 0;
  *(undefined *)(DAT_800dd9d0 + 0x5e) = 0;
  iVar4 = DAT_800dd9d0;
  *(undefined **)(DAT_800dd9d0 + 100) = &DAT_800dcb30;
  *(undefined *)(iVar4 + 0x5c) = 0;
  iVar5 = DAT_800dd9d0;
  *(undefined **)(iVar4 + 0x68) = &DAT_800dccc8;
  *(undefined *)(iVar5 + 0x5b) = 0;
  *(undefined *)(DAT_800dd9d0 + 0xd0) = 0;
  *(undefined *)(DAT_800dd9d0 + 0xd1) = 1;
  *(undefined *)(_DAT_800bce60 + 0x971) = 0;
  overlay_1_t1_cards_alloc_800d4f0c();
  overlay_1_t1_cards_reset_800d5550();
  *(undefined4 *)(DAT_800dd9d0 + 0x18) = 0;
  overlay_1_t1_prims_setup_800d80c0();
  overlay_1_t1_sprites_setup_800cd1a0();
  return 0x4000000;
}



/* 800cc764 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_1_t1_phase3_800cc764(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar1 = DAT_800dd9d0;
  iVar2 = _DAT_800bce60;
  iVar4 = *(int *)(_DAT_800bce60 + 8);
  *(int *)(DAT_800dd9d0 + 0x44) = *(int *)(DAT_800dd9d0 + 0x44) + 1;
  *(undefined4 *)(iVar1 + 8) = *(undefined4 *)(iVar1 + *(int *)(iVar2 + 4) * 4);
  overlay_1_entry_800dc9ec(iVar4 + 4);
  iVar2 = overlay_1_o1_animation_table_800da6fc();
  overlay_1_entry_800d81f0(iVar2 + 4);
  overlay_1_entry_800d7c40(0x32,300);
  overlay_1_entry_800d7c60(0x40,0x40,0x40);
  if (*(int *)(DAT_800dd9d0 + 0x18) != 0) {
    overlay_1_t1_card_poll_800d5f6c();
  }
  overlay_1_t1_screens_run_800dcaa4();
  if (*(int *)(&DAT_800dcb10 + *(short *)(DAT_800dd9d0 + 0xc) * 4) != 0) {
    (**(code **)(*(short *)(DAT_800dd9d0 + 0xe) * 4 +
                *(int *)(&DAT_800dcb10 + *(short *)(DAT_800dd9d0 + 0xc) * 4)))();
  }
  if (*(int *)(DAT_800dd9d0 + 0x78) < 0x259) {
    if (*(char *)(DAT_800dd9d0 + 0x58) == '\0') {
      uVar3 = 0;
    }
    else {
      func_0x8002c6a8(0,0);
      if (*(int *)(DAT_800dd9d0 + 0x18) != 0) {
        overlay_1_entry_800d58b0();
      }
      if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
        *(undefined2 *)(_DAT_800bce60 + 0x954) = 2;
      }
      else {
        *(undefined2 *)(_DAT_800bce60 + 0x954) = 0;
      }
      uVar3 = 0x60000003;
      *_DAT_800bce48 = *_DAT_800bce48 | 4;
    }
  }
  else {
    if (*(int *)(DAT_800dd9d0 + 0x18) != 0) {
      overlay_1_entry_800d58b0();
    }
    iVar2 = _DAT_800bce60;
    uVar3 = 0x60000005;
    *(undefined4 *)(_DAT_800bce60 + 0x3a0) = 4;
    *(undefined *)(iVar2 + 0x3a8) = 0;
  }
  return uVar3;
}



/* 800cc938 */
/* upstream candidate. loop / visible returns param_1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int overlay_1_t1_ranks_800cc938(int param_1)

{
  int *piVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int aiStack_18 [6];
  
  iVar4 = 5;
  piVar1 = aiStack_18 + 5;
  do {
    *piVar1 = 0;
    iVar4 = iVar4 + -1;
    piVar1 = piVar1 + -1;
  } while (-1 < iVar4);
  iVar5 = 1;
  iVar4 = _DAT_800bce60;
  do {
    if (((iVar5 != 0x13) && (iVar5 != 0x31)) && (iVar5 != 0x36)) {
      uVar6 = 5;
      if (*(byte *)(iVar4 + 0xc1d) != 0) {
        uVar6 = (uint)*(byte *)(iVar4 + 0xc1d);
      }
      uVar2 = (uint)*(byte *)(iVar4 + 0xc59);
      if ((uVar2 != 0) && (uVar2 < uVar6)) {
        uVar6 = uVar2;
      }
      uVar3 = (uint)*(byte *)(iVar4 + 0xc95);
      uVar2 = uVar6;
      if ((uVar3 == 0) || (uVar2 = uVar3, uVar3 < uVar6)) {
        uVar6 = uVar2;
      }
      aiStack_18[uVar6] = aiStack_18[uVar6] + 1;
    }
    iVar5 = iVar5 + 1;
    iVar4 = iVar4 + 1;
  } while (iVar5 < 0x38);
  iVar5 = 0;
  iVar4 = 0;
  if (0 < aiStack_18[1]) {
    do {
      iVar5 = iVar5 + 1;
      *(undefined *)(param_1 + iVar4) = 1;
      iVar4 = iVar4 + 1;
    } while (iVar5 < aiStack_18[1]);
  }
  iVar5 = 0;
  if (0 < aiStack_18[2]) {
    do {
      iVar5 = iVar5 + 1;
      *(undefined *)(param_1 + iVar4) = 2;
      iVar4 = iVar4 + 1;
    } while (iVar5 < aiStack_18[2]);
  }
  iVar5 = 0;
  if (0 < aiStack_18[3]) {
    do {
      iVar5 = iVar5 + 1;
      *(undefined *)(param_1 + iVar4) = 3;
      iVar4 = iVar4 + 1;
    } while (iVar5 < aiStack_18[3]);
  }
  iVar5 = 0;
  if (0 < aiStack_18[4]) {
    do {
      iVar5 = iVar5 + 1;
      *(undefined *)(param_1 + iVar4) = 4;
      iVar4 = iVar4 + 1;
    } while (iVar5 < aiStack_18[4]);
  }
  iVar5 = 0;
  if (0 < aiStack_18[5]) {
    do {
      iVar5 = iVar5 + 1;
      *(undefined *)(param_1 + iVar4) = 5;
      iVar4 = iVar4 + 1;
    } while (iVar5 < aiStack_18[5]);
  }
  for (; iVar4 < 0x34; iVar4 = iVar4 + 1) {
    *(undefined *)(param_1 + iVar4) = 5;
  }
  return param_1;
}



/* 800ccb38 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * overlay_1_t1_press_start_800ccb38(uint *param_1,uint *param_2)

{
  int iVar1;
  
  *(undefined *)((int)param_2 + 3) = 3;
                    /* Probable PsyQ macro: setTile() */
  *(undefined *)((int)param_2 + 7) = 0x60;
  *(undefined2 *)(param_2 + 2) = 0x6e;
  *(undefined2 *)((int)param_2 + 10) = 0xe5;
  *(undefined2 *)(param_2 + 3) = 8;
  iVar1 = _DAT_800bce60;
  *(undefined2 *)((int)param_2 + 0xe) = 0x10;
  iVar1 = *(int *)(iVar1 + 0x20) % 0x78 + -0x3c;
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  *(char *)(param_2 + 1) = (char)((iVar1 * -0x1d) / 0x3c) + -0x1b;
  *(char *)((int)param_2 + 5) = (char)((iVar1 * -0x84) / 0x3c) + -0x1c;
  *(char *)((int)param_2 + 6) = (char)((iVar1 * -0xc6) / 0x3c) + -0x22;
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *param_1 & 0xffffff;
  *param_1 = *param_1 & 0xff000000 | (uint)param_2 & 0xffffff;
  return param_2 + 4;
}



/* 800ccc90 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_t1_title_init_800ccc90(void)

{
  uint *puVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = DAT_800dd9d0;
  *(undefined4 *)(DAT_800dd9d0 + 0x48) = 0;
  *(undefined2 *)(iVar4 + 0x10) = 0;
  *(undefined2 *)(iVar4 + 0xe) = 1;
  overlay_1_entry_800da828();
  puVar1 = _DAT_800bce48;
  uVar3 = *_DAT_800bce48;
  *(undefined *)(_DAT_800bce48 + 4) = 0xe5;
  puVar2 = _DAT_800bce48;
  *puVar1 = uVar3 | 8;
  *(undefined *)((int)puVar2 + 0x11) = 0xe4;
  *(undefined *)((int)_DAT_800bce48 + 0x12) = 0xde;
  overlay_1_t1_ranks_800cc938(DAT_800dd9d0 + 0x94);
  iVar4 = 0;
  do {
    iVar5 = iVar4 + 1;
    overlay_1_entry_800da9a8(iVar5,*(undefined *)(DAT_800dd9d0 + iVar4 + 0x94));
    iVar4 = iVar5;
  } while (iVar5 < 0x34);
  return;
}



/* 800ccd48 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_t1_title_run_800ccd48(void)

{
  uint *puVar1;
  uint *puVar2;
  int iVar3;
  
  overlay_1_t1_press_start_800ccb38(*(undefined4 *)(_DAT_800bce60 + 8),*(undefined4 *)(DAT_800dd9d0 + 8));
  iVar3 = DAT_800dd9d0;
  puVar1 = _DAT_800bce48;
  if ((*(uint *)(_DAT_800bce60 + 300) & 0x40) == 0) {
    *(int *)(DAT_800dd9d0 + 0x78) = *(int *)(DAT_800dd9d0 + 0x78) + 1;
  }
  else {
    *(undefined2 *)(DAT_800dd9d0 + 0xc) = 2;
    *(undefined2 *)(iVar3 + 0xe) = 0;
    *(undefined2 *)(iVar3 + 0x10) = 0;
    iVar3 = 1;
    *(undefined *)(puVar1 + 4) = 0;
    puVar2 = _DAT_800bce48;
    *puVar1 = *puVar1 | 8;
                    /* Possible PsyQ macro: setTile16() */
    *(undefined *)((int)puVar2 + 0x11) = 0x70;
    *(undefined *)((int)_DAT_800bce48 + 0x12) = 0x78;
    func_0x8002db4c(0x58);
    do {
      overlay_1_entry_800da9a8(iVar3,0);
      iVar3 = iVar3 + 1;
    } while (iVar3 < 0x38);
    *(undefined4 *)(DAT_800dd9d0 + 0x78) = 0;
  }
  return;
}



/* 800cce38 */
/* upstream candidate. loop */


int overlay_1_dir_pointers_800cce38(int **param_1,int **param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  int iVar5;
  
  piVar3 = *param_1;
  iVar5 = *piVar3;
  iVar2 = 0;
  piVar4 = piVar3;
  if (0 < iVar5) {
    do {
      iVar1 = piVar4[1];
      if (iVar1 < 0) {
        iVar1 = iVar1 + 3;
      }
      *param_2 = piVar3 + (iVar1 >> 2);
      param_2 = param_2 + 1;
      iVar2 = iVar2 + 1;
      piVar4 = piVar4 + 1;
    } while (iVar2 < *piVar3);
  }
  return iVar5;
}



/* 800cce98 */
/* upstream candidate. visible returns 0x4000000 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_1_t1_phase0_800cce98(void)

{
  uint *puVar1;
  uint *puVar2;
  undefined4 uVar3;
  int iVar4;
  
  puVar1 = _DAT_800bce48;
  _DAT_800bce48[1] = 1;
  *(undefined *)(puVar1 + 4) = 0;
  puVar2 = _DAT_800bce48;
  puVar1[5] = 0;
  *puVar1 = *puVar1 | 9;
  *(undefined *)((int)puVar2 + 0x11) = 0;
  *(undefined *)((int)_DAT_800bce48 + 0x12) = 0;
  func_0x8002c6a8(0,0);
  overlay_1_t1_screens_setup_800dc810();
  uVar3 = func_0x80027338(&DAT_800dce68);
  iVar4 = _DAT_800bce60;
  *(undefined4 *)(DAT_800dd9dc + 0x24) = uVar3;
  overlay_1_entry_800da828((*(uint *)(iVar4 + 0x96c) & 2) != 0);
  overlay_1_t1_prims_setup_800d80c0();
  iVar4 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(_DAT_800bce50 + 0x60) = 0x70;
  uVar3 = func_0x8002c63c(iVar4,1);
  uVar3 = func_0x80027410(uVar3);
  iVar4 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(_DAT_800bce60 + 0x44) = 1;
  func_0x8002c82c(iVar4,1,uVar3,0x8009b904);
  *(undefined4 *)(DAT_800dd9d0 + 0x48) = 0x78;
  return 0x4000000;
}



/* 800ccfa4 */
/* upstream candidate. visible returns 0x4000000 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_1_t1_unpack_800ccfa4(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = (undefined4 *)func_0x80027338(*(undefined4 *)(_DAT_800bce50 + 0x60));
  func_0x8002d96c(puVar1[8]);
  func_0x8002da94();
  *DAT_800dd9dc = *(undefined4 *)*puVar1;
  uVar2 = func_0x80027338(*puVar1);
  DAT_800dd9dc[9] = uVar2;
  overlay_1_t1_account_setup_800d4ff0(puVar1 + 1,puVar1[2]);
  overlay_1_entry_800d8ba8(puVar1[4]);
  overlay_1_entry_800d8cec(puVar1[6]);
  func_0x80027538(puVar1[4]);
  overlay_1_entry_800da418(puVar1[3]);
  *(uint *)(_DAT_800bce60 + 0x96c) = *(uint *)(_DAT_800bce60 + 0x96c) & 0xfffffffd;
  return 0x4000000;
}



/* 800ccfac */
/* unresolved. visible returns 0x4000000 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_1_entry_800ccfac(void)

{
  int in_v0;
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = (undefined4 *)func_0x80027338(*(undefined4 *)(in_v0 + 0x60));
  func_0x8002d96c(puVar1[8]);
  func_0x8002da94();
  *DAT_800dd9dc = *(undefined4 *)*puVar1;
  uVar2 = func_0x80027338(*puVar1);
  DAT_800dd9dc[9] = uVar2;
  overlay_1_t1_account_setup_800d4ff0(puVar1 + 1,puVar1[2]);
  overlay_1_entry_800d8ba8(puVar1[4]);
  overlay_1_entry_800d8cec(puVar1[6]);
  func_0x80027538(puVar1[4]);
  overlay_1_entry_800da418(puVar1[3]);
  *(uint *)(_DAT_800bce60 + 0x96c) = *(uint *)(_DAT_800bce60 + 0x96c) & 0xfffffffd;
  return 0x4000000;
}



/* 800cd07c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_1_t1_phase1_800cd07c(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar1 = _DAT_800bce60;
  iVar3 = *(int *)(DAT_800dd9d0 + 0x48) + -1;
  *(int *)(DAT_800dd9d0 + 0x48) = iVar3;
  if ((*(int *)(iVar1 + 0x44) == 0) &&
     ((((*(uint *)(iVar1 + 0x96c) & 2) == 0 || ((*(uint *)(iVar1 + 300) & 0x10) != 0)) ||
      (iVar3 < 0)))) {
    uVar2 = overlay_1_t1_unpack_800ccfa4();
  }
  else {
    overlay_1_entry_800d81f0(*(undefined4 *)(_DAT_800bce60 + 8));
    overlay_1_t1_prim_mode_800d7d08(7);
    overlay_1_entry_800d7c88(0xffffffff);
    overlay_1_entry_800d7ce4(1,1,1);
    overlay_1_entry_800d7cd4(1);
    overlay_1_entry_800d7c60(0x18,0xb8,0xd0);
    if ((*(uint *)(_DAT_800bce60 + 0x96c) & 2) != 0) {
      overlay_1_entry_800d7c40(0xe9,0x91);
      overlay_1_t1_printf_800d8aa0(s_LOG_OUT_800cbfec);
    }
    overlay_1_entry_800dc9ec(*(undefined4 *)(_DAT_800bce60 + 8));
    overlay_1_t1_screens_run_800dcaa4();
    uVar2 = 0;
  }
  return uVar2;
}



/* 800cd1a0 */
/* upstream candidate. loop */


void overlay_1_t1_sprites_setup_800cd1a0(void)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined2 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar1 = func_0x80027410(0x24);
  iVar7 = 0;
  DAT_800dda18 = iVar1;
  *(undefined4 *)(iVar1 + 0x18) = 0;
  *(undefined4 *)(iVar1 + 0x1c) = 0;
  *(undefined4 *)(iVar1 + 0x20) = 0;
  do {
    uVar2 = func_0x80027410(20000);
    iVar6 = 0;
    iVar5 = (iVar7 << 0x10) >> 0xe;
    *(undefined4 *)(DAT_800dda18 + iVar5) = uVar2;
    iVar1 = func_0x80027410(0x4b0);
    piVar3 = (int *)(DAT_800dda18 + iVar5);
    piVar3[3] = iVar1;
    puVar4 = (undefined2 *)(*piVar3 + 0xe);
    do {
      *(undefined *)((int)puVar4 + -0xb) = 4;
                    /* Possible PsyQ macro: setSprt() */
      *(undefined *)((int)puVar4 + -7) = 100;
      puVar4[1] = 8;
      puVar4[2] = 0xe;
      *puVar4 = 0x41a8;
      iVar6 = iVar6 + 1;
      puVar4 = puVar4 + 10;
    } while (iVar6 * 0x10000 >> 0x10 < 1000);
    iVar1 = 0;
    iVar6 = *(int *)(DAT_800dda18 + ((iVar7 << 0x10) >> 0xe) + 0xc);
    do {
      func_0x800ac7f8(iVar6,0,0,0x1b,0);
      iVar1 = iVar1 + 1;
      iVar6 = iVar6 + 0xc;
    } while (iVar1 * 0x10000 >> 0x10 < 100);
    iVar7 = iVar7 + 1;
  } while (iVar7 * 0x10000 >> 0x10 < 2);
  return;
}



/* 800cd2f0 */
/* upstream candidate. loop / invokes trap */


void overlay_1_o1_text_sprites_800cd2f0(short param_1,short param_2,byte *param_3,uint *param_4,uint param_5,uint param_6)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  ushort uVar4;
  int iVar5;
  ushort uVar6;
  short sVar7;
  byte local_28;
  byte local_27;
  byte local_26;
  
  sVar7 = 0;
  sVar1 = func_0x800adef8(param_3);
  uVar4 = 0;
  uVar6 = 0;
  uVar2 = (uint)*param_3;
  if (uVar2 != 0) {
    iVar5 = sVar1 + 4;
    do {
      if (uVar2 == 10) {
        uVar4 = 0;
        uVar6 = uVar6 + 1;
      }
      else {
        if (0x59 < uVar2 - 0x21) {
                    /* Possible PsyQ macro: setPolyF3() */
          *param_3 = 0x20;
        }
        if (*param_3 == 0x20) {
          if ((param_6 & 1) == 0) {
LAB_800cd82c:
            uVar4 = uVar4 + 6;
          }
          else {
            uVar4 = uVar4 + 4;
          }
        }
        else {
          local_28 = (byte)param_5;
          local_27 = param_5._1_1_;
          local_26 = param_5._2_1_;
          if ((param_6 & 2) != 0) {
            iVar3 = *(int *)(DAT_800dda18 + 0x20) % 0x78 + -0x3c;
            if (iVar3 < 0) {
              iVar3 = -iVar3;
            }
            local_28 = ((byte)param_5 + (char)((int)(iVar3 * (param_5 & 0xff)) / 0x3c)) -
                       ((byte)param_5 >> 1);
            iVar3 = *(int *)(DAT_800dda18 + 0x20) % 0x78 + -0x3c;
            if (iVar3 < 0) {
              iVar3 = -iVar3;
            }
            local_27 = (param_5._1_1_ + (char)((int)(iVar3 * (uint)param_5._1_1_) / 0x3c)) -
                       (param_5._1_1_ >> 1);
            iVar3 = *(int *)(DAT_800dda18 + 0x20) % 0x78 + -0x3c;
            if (iVar3 < 0) {
              iVar3 = -iVar3;
            }
            local_26 = (param_5._2_1_ + (char)((int)(iVar3 * (uint)param_5._2_1_) / 0x3c)) -
                       (param_5._2_1_ >> 1);
          }
          if ((param_6 & 4) != 0) {
            iVar3 = *(int *)(DAT_800dda18 + 0x20);
            if (iVar3 < 0) {
              iVar3 = iVar3 + 3;
            }
            if (iVar5 == 0) {
              trap(0x1c00);
            }
            if ((iVar5 == -1) && (iVar3 >> 2 == -0x80000000)) {
              trap(0x1800);
            }
            if ((int)sVar7 < (iVar3 >> 2) % iVar5) {
              local_28 = (byte)param_5 << 1;
              local_27 = param_5._1_1_ << 1;
              local_26 = param_5._2_1_ << 1;
            }
            else {
              local_28 = (byte)param_5 >> 2;
              local_27 = param_5._1_1_ >> 2;
              local_26 = param_5._2_1_ >> 2;
            }
          }
          if ((param_6 & 8) != 0) {
            iVar3 = *(int *)(DAT_800dda18 + 0x20) / 5;
            if (iVar5 == 0) {
              trap(0x1c00);
            }
            if ((iVar5 == -1) && (iVar3 == -0x80000000)) {
              trap(0x1800);
            }
            if ((int)sVar7 == iVar3 % iVar5) {
              local_28 = (byte)param_5 >> 2;
              local_27 = param_5._1_1_ >> 2;
              local_26 = param_5._2_1_ >> 2;
            }
            else {
              local_28 = (byte)param_5 << 1;
              local_27 = param_5._1_1_ << 1;
              local_26 = param_5._2_1_ << 1;
            }
          }
          *(byte *)(*(int *)(DAT_800dda18 + 8) + 4) = local_28;
          *(byte *)(*(int *)(DAT_800dda18 + 8) + 5) = local_27;
          *(byte *)(*(int *)(DAT_800dda18 + 8) + 6) = local_26;
          iVar3 = DAT_800dda18;
          *(ushort *)(*(int *)(DAT_800dda18 + 8) + 8) = (uVar4 & 0xff) + param_1;
          *(ushort *)(*(int *)(iVar3 + 8) + 10) = (uVar6 & 0xff) + param_2;
          *(byte *)(*(int *)(iVar3 + 8) + 0xc) = (*param_3 + 0xbf) * '\b';
          iVar3 = *param_3 - 0x21;
          if (iVar3 < 0) {
            iVar3 = *param_3 - 2;
          }
          *(char *)(*(int *)(DAT_800dda18 + 8) + 0xd) = (char)(iVar3 >> 5) * '\x0e';
          iVar3 = DAT_800dda18;
          **(uint **)(DAT_800dda18 + 8) =
               **(uint **)(DAT_800dda18 + 8) & 0xff000000 | *param_4 & 0xffffff;
                    /* Probable PsyQ macro: addPrim(). */
          *param_4 = *param_4 & 0xff000000 | *(uint *)(iVar3 + 8) & 0xffffff;
          *(int *)(iVar3 + 8) = *(int *)(iVar3 + 8) + 0x14;
          if ((param_6 & 1) == 0) goto LAB_800cd82c;
          uVar4 = uVar4 + *(byte *)(*param_3 + 0x800dd267);
        }
        sVar7 = sVar7 + 1;
      }
      param_3 = param_3 + 1;
      uVar2 = (uint)*param_3;
    } while (uVar2 != 0);
  }
  iVar5 = DAT_800dda18;
  **(uint **)(DAT_800dda18 + 0x14) =
       **(uint **)(DAT_800dda18 + 0x14) & 0xff000000 | *param_4 & 0xffffff;
                    /* Probable PsyQ macro: addPrim(). */
  *param_4 = *param_4 & 0xff000000 | *(uint *)(iVar5 + 0x14) & 0xffffff;
  *(int *)(iVar5 + 0x14) = *(int *)(iVar5 + 0x14) + 0xc;
  return;
}



/* 800cd8c8 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_resource_buffer_select_800cd8c8(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = DAT_800dda18;
  iVar1 = _DAT_800bce60;
  *(undefined4 *)(DAT_800dda18 + 8) =
       *(undefined4 *)(DAT_800dda18 + *(int *)(_DAT_800bce60 + 4) * 4);
  uVar3 = *(undefined4 *)(iVar2 + *(int *)(iVar1 + 4) * 4 + 0xc);
  *(int *)(iVar2 + 0x20) = *(int *)(iVar2 + 0x20) + 1;
  *(undefined4 *)(iVar2 + 0x14) = uVar3;
  return;
}



/* 800cd914 */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_resource_arena_set_800cd914(undefined4 param_1)

{
  DAT_800dda20 = param_1;
  DAT_800dda28 = param_1;
  DAT_800dda2c = 0;
  return;
}



/* 800cd930 */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_resource_allocate_800cd930(int param_1)

{
  uint uVar1;
  
  uVar1 = param_1 + 3U & 0xfffffffc;
  DAT_800dda24 = DAT_800dda20;
  DAT_800dda20 = DAT_800dda20 + uVar1;
  DAT_800dda2c = DAT_800dda2c + uVar1;
  return;
}



/* 800cd968 */
/* upstream candidate. body: return DAT_800dda2c; */


/* Possible SSVM_2.OBJ/SsGetVoiceMask
   Possible GS_125.OBJ/GsGetWorkBase */

undefined4 overlay_1_o1_resource_handle_800cd968(void)

{
  return DAT_800dda2c;
}



/* 800cd978 */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_resource_release_800cd978(int param_1)

{
  uint uVar1;
  
  uVar1 = param_1 + 3U & 0xfffffffc;
  DAT_800dda2c = DAT_800dda2c - uVar1;
  DAT_800dda20 = DAT_800dda20 - uVar1;
  return;
}



/* 800cd9a8 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_t1_menu_init_800cd9a8(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined2 local_38;
  undefined2 local_36;
  undefined2 local_34;
  undefined2 local_32;
  undefined2 local_30;
  undefined2 local_2e;
  undefined2 local_2c;
  undefined2 local_2a;
  undefined local_28;
  undefined local_27;
  undefined local_26;
  undefined local_25;
  undefined local_24;
  undefined local_23;
  undefined local_22;
  undefined local_20;
  undefined local_1f;
  undefined local_1e;
  undefined local_1c;
  undefined local_1b;
  undefined local_1a;
  
  iVar2 = DAT_800dd9d0;
  *(undefined *)(DAT_800dd9d0 + 0x5e) = 0;
  iVar1 = DAT_800dd9d0;
  *(undefined2 *)(iVar2 + 0xe) = 1;
  *(undefined4 *)(iVar2 + 0x48) = 0;
  if (*(int *)(iVar1 + 0x18) == 0) {
    overlay_1_entry_800d56e0();
    overlay_1_t1_card_flags_reset_800d3ce8();
  }
  *(undefined4 *)(DAT_800dd9d0 + 0x18) = 1;
  overlay_1_entry_800da838(1,1,0,0x3c);
  overlay_1_entry_800da838(3,1,0,0x3c);
  overlay_1_entry_800da838(0xf,1,0,0x3c);
  iVar2 = overlay_1_o1_animation_table_800da6fc();
  local_38 = 0x10a;
  local_30 = 0x10a;
  local_36 = 0x1c;
  local_32 = 0x1c;
  local_34 = 0x137;
  local_2c = 0x137;
  local_2e = 0x94;
  local_2a = 0x94;
  local_25 = 0;
  local_28 = 0;
  local_27 = 0x70;
  local_26 = 0x78;
  local_24 = 0;
  local_23 = 0x70;
  local_22 = 0x78;
  local_20 = 0;
  local_1f = 0x70;
  local_1e = 0x78;
  local_1c = 0;
  local_1b = 0x70;
  local_1a = 0x78;
  uVar3 = overlay_1_entry_800d94c4(&local_38,*(undefined4 *)(DAT_800dd9d0 + 8),iVar2 + 0x38);
  iVar2 = _DAT_800bce60;
  *(undefined4 *)(DAT_800dd9d0 + 8) = uVar3;
  overlay_1_entry_800da9a8(5,(*(uint *)(iVar2 + 0x124) & 0x10) != 0);
  overlay_1_entry_800da828(0xbe);
  overlay_1_entry_800da9a8(4,1);
  iVar2 = DAT_800dd9d0;
  *(undefined2 *)(DAT_800dd9d0 + 0x7c) = 0x83d;
  *(undefined2 *)(iVar2 + 0x7e) = 0;
  *(undefined2 *)(iVar2 + 0x80) = 0;
  *(undefined2 *)(iVar2 + 0x82) = 0;
  *(undefined4 *)(iVar2 + 0x84) = 0;
  overlay_1_entry_800da49c(2);
  *(undefined *)(DAT_800dd9d0 + 0xd1) = 1;
  overlay_1_entry_800da9a8(0x10,2);
  return;
}



/* 800cdb64 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_t1_menu_run_800cdb64(void)

{
  byte bVar1;
  char cVar2;
  short sVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  short sVar8;
  int iVar9;
  short sVar10;
  int iVar11;
  short sVar12;
  short sVar13;
  short local_70;
  short local_6e;
  short local_6c;
  short local_6a;
  short local_68;
  short local_66;
  undefined local_60;
  undefined local_5f;
  undefined local_5e;
  undefined local_5d;
  undefined local_5c;
  undefined local_5b;
  undefined local_5a;
  undefined local_58;
  undefined local_57;
  undefined local_56;
  int local_40;
  int local_3c;
  uint local_38;
  int local_30;
  
  local_40 = overlay_1_t1_card_status_800d3d90(0);
  local_3c = overlay_1_t1_card_status_800d3d90(1);
  iVar4 = overlay_1_o1_animation_table_800da6fc();
  local_5f = 0x70;
  local_5b = 0x70;
  local_57 = 0x70;
  local_5e = 0x78;
  local_5a = 0x78;
  local_56 = 0x78;
  local_5d = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  local_38 = *(uint *)(_DAT_800bce60 + 0x964) & 1;
  if (*(byte *)(DAT_800dd9d0 + 0x5e) < 0x1e) {
    iVar11 = 0;
    iVar7 = -0x7ff20000;
    sVar13 = 100;
    sVar12 = 0;
    do {
      iVar9 = 0;
      sVar8 = 0x113;
      sVar10 = 0;
      do {
        iVar6 = ((iVar9 + iVar11) * 2 + 0x1e) - (uint)*(byte *)(*(int *)(iVar7 + -0x2630) + 0x5e);
        if (-1 < iVar6) {
          sVar3 = (short)iVar6;
          local_70 = sVar10 - (sVar3 + -0x113);
          local_66 = (sVar3 * 2 + 100) - sVar12;
          local_6e = sVar13;
          local_6c = sVar8;
          local_6a = sVar13;
          local_68 = sVar8;
          local_30 = iVar7;
          uVar5 = overlay_1_entry_800d9624(&local_70,*(undefined4 *)(*(int *)(iVar7 + -0x2630) + 8),iVar4 + 0x38
                              );
          *(undefined4 *)(*(int *)(local_30 + -0x2630) + 8) = uVar5;
          iVar7 = local_30;
        }
        sVar8 = sVar8 + 9;
        iVar9 = iVar9 + 1;
        sVar10 = sVar10 + 9;
      } while (iVar9 < 5);
      sVar13 = sVar13 + -0x12;
      iVar11 = iVar11 + 1;
      sVar12 = sVar12 + 0x12;
    } while (iVar11 < 5);
    *(char *)(DAT_800dd9d0 + 0x5e) = *(char *)(DAT_800dd9d0 + 0x5e) + '\x01';
  }
  iVar7 = *(int *)(_DAT_800bce60 + 0x20);
  iVar4 = iVar7;
  if (iVar7 < 0) {
    iVar4 = iVar7 + 0x3f;
  }
  uVar5 = overlay_1_t1_logo_800d9a08(0x46,0x19a,(iVar7 + (iVar4 >> 6) * -0x40) * 0x40,
                       *(undefined4 *)(DAT_800dd9d0 + 8));
  *(undefined4 *)(DAT_800dd9d0 + 8) = uVar5;
  iVar7 = overlay_1_t1_fade_state_800da898(1);
  iVar4 = DAT_800dd9d0;
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) && (iVar7 != 0)) {
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) {
      *(undefined2 *)(DAT_800dd9d0 + 0xc) = 1;
      *(undefined2 *)(iVar4 + 0xe) = 0;
      *(undefined4 *)(iVar4 + 0x78) = 0;
      func_0x8002db4c(0x3b);
      func_0x8002c6a8(0,0);
      *(undefined4 *)(DAT_800dd9d0 + 0x18) = 0;
      overlay_1_entry_800d58b0();
      overlay_1_t1_card_flags_reset_800d3ce8();
      return;
    }
  }
  else if (iVar7 - 1U < 2) {
    overlay_1_entry_800da838(1,3,0xffffffff,0xffffffff);
    overlay_1_entry_800da838(3,3,0xffffffff,0xffffffff);
    overlay_1_entry_800da838(8,3,0xffffffff,0xffffffff);
    func_0x8002db4c(0x59);
  }
  else {
    overlay_1_entry_800da838(1,0,0,0);
    overlay_1_entry_800da838(3,0,0,0);
    overlay_1_entry_800da838(8,0,0,0);
    iVar4 = DAT_800dd9d0;
    if (*(char *)(DAT_800dd9d0 + 0x59) == '\x02') {
      *(short *)(DAT_800dd9d0 + 0xe) = *(short *)(DAT_800dd9d0 + 0xe) + 1;
    }
    else {
      bVar1 = *(byte *)(DAT_800dd9d0 + 0x59);
      *(undefined2 *)(DAT_800dd9d0 + 0xe) = 0;
      *(undefined2 *)(iVar4 + 0x10) = 0;
      *(ushort *)(iVar4 + 0xc) = bVar1 + 3;
    }
  }
  cVar2 = *(char *)(DAT_800dd9d0 + 0x59);
  iVar4 = overlay_1_t1_fade_state_800da898(1);
  if (((*(uint *)(_DAT_800bce60 + 300) & 2) != 0) && (iVar4 == 2)) {
    if (*(byte *)(DAT_800dd9d0 + 0x59) < 2) {
      *(byte *)(DAT_800dd9d0 + 0x59) = *(byte *)(DAT_800dd9d0 + 0x59) + 1;
    }
    else {
      *(undefined *)(DAT_800dd9d0 + 0x59) = 0;
    }
    if (((*(char *)(DAT_800dd9d0 + 0x59) == '\x01') && (local_40 != 5)) && (local_3c != 5)) {
      *(char *)(DAT_800dd9d0 + 0x59) = (char)iVar4;
    }
    if ((*(char *)(DAT_800dd9d0 + 0x59) == '\x02') && (local_38 == 0)) {
      *(undefined *)(DAT_800dd9d0 + 0x59) = 0;
    }
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 1) != 0) && (iVar4 == 2)) {
    if (*(char *)(DAT_800dd9d0 + 0x59) == '\0') {
      *(char *)(DAT_800dd9d0 + 0x59) = (char)iVar4;
    }
    else {
      *(char *)(DAT_800dd9d0 + 0x59) = *(char *)(DAT_800dd9d0 + 0x59) + -1;
    }
    if ((*(char *)(DAT_800dd9d0 + 0x59) == '\x02') && (local_38 == 0)) {
      *(undefined *)(DAT_800dd9d0 + 0x59) = 1;
    }
    if (((*(char *)(DAT_800dd9d0 + 0x59) == '\x01') && (local_40 != 5)) && (local_3c != 5)) {
      *(undefined *)(DAT_800dd9d0 + 0x59) = 0;
    }
  }
  if (*(char *)(DAT_800dd9d0 + 0x59) != cVar2) {
    func_0x8002db4c(0x3d);
  }
  if (((*(char *)(DAT_800dd9d0 + 0x59) == '\x01') && (local_40 != 5)) &&
     ((local_3c != 5 && (iVar4 = overlay_1_t1_fade_state_800da898(1), iVar4 == 2)))) {
    *(undefined *)(DAT_800dd9d0 + 0x59) = 0;
  }
  overlay_1_entry_800da9a8(6,*(char *)(DAT_800dd9d0 + 0x59) != '\0');
  if ((local_40 == 5) || (local_3c == 5)) {
    if (*(char *)(DAT_800dd9d0 + 0x59) == '\x01') {
      uVar5 = 0;
    }
    else {
      uVar5 = 1;
    }
  }
  else {
    uVar5 = 2;
  }
  overlay_1_entry_800da9a8(7,uVar5);
  if (local_38 == 0) {
    uVar5 = 2;
  }
  else if (*(char *)(DAT_800dd9d0 + 0x59) == '\x02') {
    uVar5 = 0;
  }
  else {
    uVar5 = 1;
  }
  overlay_1_entry_800da9a8(8,uVar5);
  overlay_1_entry_800da9a8(1,1);
  iVar4 = _DAT_800bce60;
  *(int *)(DAT_800dd9d0 + 0x48) = *(int *)(DAT_800dd9d0 + 0x48) + 1;
  overlay_1_entry_800da9a8(5,(*(uint *)(iVar4 + 0x124) & 0x10) != 0);
  iVar4 = func_0x8002cb58((int)*(short *)(DAT_800dd9d0 + 0x7c));
  if (((iVar4 == 1) && (*(short *)(DAT_800dd9d0 + 0xc) == 2)) &&
     (iVar4 = func_0x8002c580(1), iVar4 == 0)) {
    func_0x8002c8d8(DAT_800dd9d0 + 0x7c,1,0);
  }
  return;
}



/* 800ce24c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_title_selection_begin_800ce24c(void)

{
  short *psVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = DAT_800dd9d0;
  iVar2 = _DAT_800bce60;
  psVar1 = (short *)(DAT_800dd9d0 + 0xe);
  *(undefined4 *)(DAT_800dd9d0 + 0xe0) = 0;
  *(short *)(iVar3 + 0xe) = *psVar1 + 1;
  overlay_1_entry_800da4f4((int)*(short *)(iVar2 + 0x38c));
  return;
}



/* 800ce25c */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800ce25c(int param_1)

{
  int in_v1;
  
  *(undefined4 *)(in_v1 + 0xe0) = 0;
  *(short *)(in_v1 + 0xe) = *(short *)(in_v1 + 0xe) + 1;
  overlay_1_entry_800da4f4((int)*(short *)(param_1 + 0x38c));
  return;
}



/* 800ce290 */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_transition_step_800ce290(void)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = (*(code *)(&PTR_FUN_800dd914)[*(int *)(DAT_800dd9d0 + 0xe0)])();
  if ((uVar1 & 1) != 0) {
    *(int *)(DAT_800dd9d0 + 0xe0) = *(int *)(DAT_800dd9d0 + 0xe0) + 1;
  }
  if ((uVar1 & 2) == 0) {
    if ((uVar1 & 4) != 0) {
      *(undefined4 *)(DAT_800dd9d0 + 0xe0) = 1;
    }
    iVar2 = overlay_1_t1_flow_800da4dc();
    if (1 < *(int *)(DAT_800dd9d0 + 0xe0)) {
      overlay_1_entry_800da828(0x400036);
      overlay_1_entry_800da9a8(4,4);
    }
    if (iVar2 == 1) {
      overlay_1_entry_800da9a8(1,0x49);
    }
    if (iVar2 == 2) {
      overlay_1_entry_800da9a8(1,0x46);
    }
    if (iVar2 == 3) {
      overlay_1_entry_800da9a8(1,0x47);
    }
    if (iVar2 == 4) {
      overlay_1_entry_800da9a8(1,0x65);
    }
    if (iVar2 == 5) {
      overlay_1_entry_800da9a8(1,0x66);
    }
    if (iVar2 == 6) {
      overlay_1_entry_800da9a8(1,0);
    }
  }
  else {
    *(undefined *)(DAT_800dd9d0 + 0x58) = 1;
  }
  return;
}



/* 800ce3f4 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_t1_pilot_reset_800ce3f4(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = _DAT_800bce60;
  iVar2 = 0;
  iVar4 = _DAT_800bce60 + 0x95c;
  *(undefined *)(_DAT_800bce60 + 0x95c) = 0;
  *(undefined *)(iVar1 + 0x95d) = 6;
  *(undefined *)(iVar1 + 0x95e) = 0;
  iVar3 = iVar4;
  do {
    *(undefined2 *)(iVar3 + 0x68) = 36000;
    *(undefined2 *)(iVar3 + 0xe0) = 36000;
    *(undefined2 *)(iVar3 + 0x158) = 36000;
    *(undefined2 *)(iVar3 + 0x1d0) = 36000;
    *(undefined2 *)(iVar3 + 0x248) = 36000;
    iVar2 = iVar2 + 1;
    iVar3 = iVar3 + 2;
  } while (iVar2 < 0x3c);
  iVar3 = 0;
  do {
    iVar2 = iVar4 + iVar3;
    iVar3 = iVar3 + 1;
    *(undefined *)(iVar2 + 0x2c0) = 0;
    *(undefined *)(iVar2 + 0x2fc) = 0;
    *(undefined *)(iVar2 + 0x338) = 0;
    *(undefined *)(iVar2 + 0x374) = 0;
    *(undefined *)(iVar2 + 0x3b0) = 0;
  } while (iVar3 < 0x3c);
  iVar2 = 0x3b;
  iVar3 = iVar1 + 0x997;
  do {
    *(undefined *)(iVar3 + 0x3ec) = 0;
    iVar2 = iVar2 + -1;
    iVar3 = iVar3 + -1;
  } while (-1 < iVar2);
  iVar2 = 0xb3;
  iVar3 = iVar1 + 0xa0f;
  do {
    *(undefined *)(iVar3 + 0x43c) = 0;
    iVar2 = iVar2 + -1;
    iVar3 = iVar3 + -1;
  } while (-1 < iVar2);
  iVar3 = 0;
  do {
    *(undefined4 *)(iVar4 + 0x4f0) = 0;
    *(undefined4 *)(iVar4 + 0x5e0) = 0;
    iVar3 = iVar3 + 1;
    iVar4 = iVar4 + 4;
  } while (iVar3 < 0x3c);
  iVar2 = 0x3f;
  iVar3 = iVar1 + 0x99b;
  *(undefined4 *)(iVar1 + 0x102c) = 0;
  *(undefined4 *)(iVar1 + 0x1030) = 0;
  *(undefined4 *)(iVar1 + 0x1034) = 0;
  do {
    *(undefined *)(iVar3 + 0x18) = 0;
    iVar2 = iVar2 + -1;
    iVar3 = iVar3 + -1;
  } while (-1 < iVar2);
  iVar3 = 0xf;
  iVar1 = iVar1 + 0x96b;
  do {
    *(undefined *)(iVar1 + 0x58) = 0;
    iVar3 = iVar3 + -1;
    iVar1 = iVar1 + -1;
  } while (-1 < iVar3);
  *(uint *)(_DAT_800bce60 + 0x96c) = *(uint *)(_DAT_800bce60 + 0x96c) & 0xffffffef;
  return;
}



/* 800ce518 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800ce518(void)

{
  short sVar1;
  int iVar2;
  
  iVar2 = DAT_800dd9d0;
  sVar1 = *(short *)(DAT_800dd9d0 + 0x4e);
  *(undefined2 *)(DAT_800dd9d0 + 0x10) = 0;
  *(undefined4 *)(iVar2 + 0x48) = 0;
  *(short *)(iVar2 + 0x4e) = sVar1 + 1;
  overlay_1_entry_800da77c(0xb);
  overlay_1_entry_800da77c(6);
  overlay_1_entry_800da828(0x85e);
  overlay_1_entry_800da838(0xf,1,0,0x3c);
  overlay_1_entry_800da9a8(1,0xf);
  overlay_1_entry_800da9a8(4,0x16);
  overlay_1_entry_800dbf6c(0x6f,0x96,1,1);
  overlay_1_entry_800da49c(0xe);
  return;
}



/* 800ce520 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800ce520(void)

{
  int in_v0;
  
  *(undefined2 *)(in_v0 + 0x10) = 0;
  *(undefined4 *)(in_v0 + 0x48) = 0;
  *(short *)(in_v0 + 0x4e) = *(short *)(in_v0 + 0x4e) + 1;
  overlay_1_entry_800da77c(0xb);
  overlay_1_entry_800da77c(6);
  overlay_1_entry_800da828(0x85e);
  overlay_1_entry_800da838(0xf,1,0,0x3c);
  overlay_1_entry_800da9a8(1,0xf);
  overlay_1_entry_800da9a8(4,0x16);
  overlay_1_entry_800dbf6c(0x6f,0x96,1,1);
  overlay_1_entry_800da49c(0xe);
  return;
}



/* 800ce5ac */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_t1_name_run_800ce5ac(void)

{
  byte bVar1;
  int iVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  undefined4 uVar7;
  
  overlay_1_entry_800da9a8(2,*(undefined *)(DAT_800dd9d0 + 0x5b));
  iVar4 = overlay_1_entry_800d5970(0);
  iVar5 = func_0x800adef8(iVar4);
  iVar2 = DAT_800dd9d0;
  uVar6 = *(uint *)(_DAT_800bce60 + 0x130);
  if ((uVar6 & 8) == 0) {
    if ((uVar6 & 4) != 0) {
      bVar1 = *(byte *)(DAT_800dd9d0 + 0x5b);
      if (bVar1 < 0xe) {
        cVar3 = bVar1 - 1;
        if (bVar1 == 0) {
          cVar3 = '\r';
        }
      }
      else if (bVar1 < 0x1b) {
        cVar3 = bVar1 - 1;
        if (bVar1 == 0xe) {
          cVar3 = '\x1a';
        }
      }
      else if (bVar1 < 0x27) {
        cVar3 = bVar1 - 1;
        if (bVar1 == 0x1b) {
          cVar3 = '\x1a';
        }
      }
      else if (bVar1 < 0x32) {
        cVar3 = bVar1 - 1;
        if (bVar1 == 0x27) {
          cVar3 = '1';
        }
      }
      else {
        if (0x33 < bVar1) goto LAB_800ceadc;
        cVar3 = bVar1 - 1;
        if (bVar1 == 0x32) {
          cVar3 = '3';
        }
      }
      *(char *)(DAT_800dd9d0 + 0x5b) = cVar3;
      goto LAB_800ceadc;
    }
    if ((uVar6 & 2) != 0) {
      bVar1 = *(byte *)(DAT_800dd9d0 + 0x5b);
      if (bVar1 < 0xe) {
        cVar3 = bVar1 + 0xd;
        if (bVar1 != 0xd) {
          cVar3 = bVar1 + 0xe;
        }
      }
      else if (bVar1 < 0x1b) {
        cVar3 = bVar1 + 0xd;
        if (bVar1 == 0x1a) {
          cVar3 = '1';
        }
      }
      else if (bVar1 < 0x27) {
        cVar3 = bVar1 + 0xc;
        if (bVar1 == 0x26) {
          cVar3 = '1';
        }
      }
      else {
        cVar3 = '2';
        if ((((0x2f < bVar1) && (cVar3 = '3', 0x31 < bVar1)) && (cVar3 = '\x02', 0x32 < bVar1)) &&
           (cVar3 = '\t', 0x33 < bVar1)) goto LAB_800ceadc;
      }
      *(char *)(DAT_800dd9d0 + 0x5b) = cVar3;
      goto LAB_800ceadc;
    }
    if ((uVar6 & 1) != 0) {
      bVar1 = *(byte *)(DAT_800dd9d0 + 0x5b);
      if (bVar1 < 9) {
                    /* Possible PsyQ macro: setPolyG3() + setSemiTrans(polyG3, 1) */
        *(undefined *)(DAT_800dd9d0 + 0x5b) = 0x32;
      }
      else if (bVar1 < 0xe) {
        *(undefined *)(DAT_800dd9d0 + 0x5b) = 0x33;
      }
      else if (bVar1 < 0x1b) {
        *(byte *)(DAT_800dd9d0 + 0x5b) = bVar1 - 0xe;
      }
      else if (bVar1 < 0x27) {
        *(byte *)(DAT_800dd9d0 + 0x5b) = bVar1 - 0xd;
      }
      else if (bVar1 < 0x32) {
        *(byte *)(DAT_800dd9d0 + 0x5b) = bVar1 - 0xc;
      }
      else if (bVar1 < 0x33) {
        *(undefined *)(DAT_800dd9d0 + 0x5b) = 0x29;
      }
      else if (*(byte *)(DAT_800dd9d0 + 0x5b) < 0x34) {
                    /* Possible PsyQ macro: setPolyG3() */
        *(undefined *)(DAT_800dd9d0 + 0x5b) = 0x30;
      }
      goto LAB_800ceadc;
    }
    uVar6 = *(uint *)(_DAT_800bce60 + 300);
    if ((uVar6 & 0x40) == 0) {
      uVar7 = 0x2f;
      if ((uVar6 & 0x300) == 0) {
        if ((uVar6 & 0x10) == 0) {
          if ((uVar6 & 0x20) == 0) goto LAB_800ceaec;
          if (0 < iVar5) {
LAB_800ceaac:
            iVar5 = iVar5 + -1;
            func_0x8002db4c(0x2e);
LAB_800ceab8:
            *(undefined *)(iVar4 + iVar5) = 0;
            goto LAB_800ceaec;
          }
          if (*(char *)(DAT_800dd9d0 + 0x5b) == '3') goto LAB_800ceaec;
          *(undefined *)(DAT_800dd9d0 + 0x5b) = 0x33;
          goto LAB_800ceadc;
        }
        bVar1 = *(byte *)(DAT_800dd9d0 + 0x5b);
        if (bVar1 == 0x1a) {
          uVar7 = 0x59;
          if (iVar5 < 1) {
            uVar7 = 0x30;
          }
          else {
            *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 1;
            *(undefined2 *)(iVar2 + 0x4e) = 0;
          }
        }
        else {
          if (bVar1 < 0x1b) {
            if (bVar1 == 0xd) {
              if (0 < iVar5) goto LAB_800ceaac;
              goto LAB_800ceab8;
            }
          }
          else {
            if (bVar1 == 0x31) {
              uVar7 = 0x2f;
              *(byte *)(DAT_800dd9d0 + 0x5c) = *(byte *)(DAT_800dd9d0 + 0x5c) ^ 1;
              goto LAB_800ceae0;
            }
            if (bVar1 == 0x33) {
              *(undefined *)(DAT_800dd9d0 + 0x5b) = 0;
              iVar2 = DAT_800dd9d0;
              *(undefined2 *)(DAT_800dd9d0 + 0xc) = 2;
              *(undefined2 *)(iVar2 + 0xe) = 0;
              *(undefined2 *)(iVar2 + 0x10) = 0;
              overlay_1_entry_800da77c(7);
              overlay_1_entry_800da77c(9);
              overlay_1_entry_800da828(0xbe);
              func_0x8002db4c(0x3b);
              func_0x80027538(DAT_800dda30);
              goto LAB_800ceaec;
            }
          }
          if (7 < iVar5) goto LAB_800ceaec;
          if ((*(char *)((uint)*(byte *)(DAT_800dd9d0 + 0x5b) * 8 +
                         *(int *)(DAT_800dd9d0 + (uint)*(byte *)(DAT_800dd9d0 + 0x5c) * 4 + 100) + 4
                        ) != ' ') || (uVar7 = 0x30, iVar5 != 0)) {
            uVar7 = 0x2f;
            *(undefined *)(iVar4 + iVar5) =
                 *(undefined *)
                  ((uint)*(byte *)(DAT_800dd9d0 + 0x5b) * 8 +
                   *(int *)(DAT_800dd9d0 + (uint)*(byte *)(DAT_800dd9d0 + 0x5c) * 4 + 100) + 4);
            *(undefined *)(iVar5 + iVar4 + 1) = 0;
          }
        }
      }
      else {
        *(byte *)(DAT_800dd9d0 + 0x5c) = *(byte *)(DAT_800dd9d0 + 0x5c) ^ 1;
      }
    }
    else {
      uVar7 = 0x59;
      if (iVar5 < 1) {
        uVar7 = 0x30;
      }
      else {
        *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 1;
        *(undefined2 *)(iVar2 + 0x4e) = 0;
      }
    }
  }
  else {
    bVar1 = *(byte *)(DAT_800dd9d0 + 0x5b);
    if (bVar1 < 0xe) {
      cVar3 = bVar1 + 1;
      if (bVar1 == 0xd) {
        *(undefined *)(DAT_800dd9d0 + 0x5b) = 0;
        goto LAB_800ceadc;
      }
    }
    else if (bVar1 < 0x1b) {
      cVar3 = bVar1 + 1;
      if (bVar1 == 0x1a) {
        cVar3 = '\x0e';
      }
    }
    else if (bVar1 < 0x27) {
      cVar3 = bVar1 + 1;
      if (bVar1 == 0x26) {
        cVar3 = '\x1a';
      }
    }
    else if (bVar1 < 0x32) {
      cVar3 = bVar1 + 1;
      if (bVar1 == 0x31) {
        cVar3 = '\'';
      }
    }
    else {
      if (0x33 < bVar1) goto LAB_800ceadc;
      cVar3 = bVar1 + 1;
      if (bVar1 == 0x33) {
        cVar3 = '2';
      }
    }
    *(char *)(DAT_800dd9d0 + 0x5b) = cVar3;
LAB_800ceadc:
    uVar7 = 0x3d;
  }
LAB_800ceae0:
  func_0x8002db4c(uVar7);
LAB_800ceaec:
  *(int *)(DAT_800dd9d0 + 0x48) = *(int *)(DAT_800dd9d0 + 0x48) + 1;
  return;
}



/* 800ceb20 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800ceb20(void)

{
  *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  overlay_1_entry_800da77c(0xc);
  overlay_1_entry_800da828(0x105e);
  overlay_1_entry_800da9a8(1,0x10);
  overlay_1_entry_800da9a8(4,0x16);
  overlay_1_entry_800dbf6c(0x6f,0x96,1,0);
  overlay_1_entry_800da49c(0xe);
  return;
}



/* 800ceb28 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800ceb28(void)

{
  int in_v1;
  
  *(short *)(in_v1 + 0x4e) = *(short *)(in_v1 + 0x4e) + 1;
  overlay_1_entry_800da77c(0xc);
  overlay_1_entry_800da828(0x105e);
  overlay_1_entry_800da9a8(1,0x10);
  overlay_1_entry_800da9a8(4,0x16);
  overlay_1_entry_800dbf6c(0x6f,0x96,1,0);
  overlay_1_entry_800da49c(0xe);
  return;
}



/* 800ceb90 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800ceb90(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = DAT_800dd9d0;
  if (((*(uint *)(_DAT_800bce60 + 0x128) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0)) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 2;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
    uVar2 = overlay_1_entry_800d5970(0);
    func_0x800adea8(_DAT_800bce60 + 0x948,uVar2);
    overlay_1_t1_pilot_reset_800ce3f4();
    *(uint *)(_DAT_800bce60 + 0x964) = *(uint *)(_DAT_800bce60 + 0x964) & 0xfffffffe;
    func_0x8002db4c(0x59);
  }
  iVar1 = DAT_800dd9d0;
  if (((*(uint *)(_DAT_800bce60 + 0x128) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0)) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
    func_0x8002db4c(0x3b);
  }
  return;
}



/* 800cec70 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800cec70(void)

{
  short *psVar1;
  int iVar2;
  
  iVar2 = DAT_800dd9d0;
  psVar1 = (short *)(DAT_800dd9d0 + 0x4e);
  *(undefined4 *)(DAT_800dd9d0 + 0x48) = 0;
  *(short *)(iVar2 + 0x4e) = *psVar1 + 1;
  overlay_1_entry_800da77c(10);
  overlay_1_entry_800da828(0x43e);
  overlay_1_entry_800da838(0xf,1,0,0x3c);
  overlay_1_entry_800da9a8(1,0xb);
  overlay_1_entry_800da9a8(4,6);
  overlay_1_entry_800dbf6c(0x40,0x32,1,0);
  overlay_1_entry_800da49c(0x10);
  return;
}



/* 800cec78 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800cec78(void)

{
  int in_v1;
  
  *(undefined4 *)(in_v1 + 0x48) = 0;
  *(short *)(in_v1 + 0x4e) = *(short *)(in_v1 + 0x4e) + 1;
  overlay_1_entry_800da77c(10);
  overlay_1_entry_800da828(0x43e);
  overlay_1_entry_800da838(0xf,1,0,0x3c);
  overlay_1_entry_800da9a8(1,0xb);
  overlay_1_entry_800da9a8(4,6);
  overlay_1_entry_800dbf6c(0x40,0x32,1,0);
  overlay_1_entry_800da49c(0x10);
  return;
}



/* 800cecf8 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_t1_difficulty_800cecf8(void)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = *(int *)(_DAT_800bce60 + 0x394);
  uVar2 = *(uint *)(_DAT_800bce60 + 0x130);
  uVar4 = *(uint *)(_DAT_800bce60 + 300);
  if (iVar6 < 0) {
    iVar6 = 0;
  }
  else if (2 < iVar6) {
    iVar6 = 2;
  }
  overlay_1_t1_prim_mode_800d7d08(4);
  overlay_1_entry_800d7c60(0x80,0x80,0x80);
  overlay_1_entry_800d7c88(2);
  overlay_1_entry_800d7c40(0x6a,0xa6);
  overlay_1_t1_printf_800d8aa0(&DAT_800cbff4);
  overlay_1_entry_800d7c40(0x6a,0xda);
  overlay_1_t1_printf_800d8aa0(s_normal_800cbffc);
  overlay_1_entry_800d7c40(0x6a,0x10e);
  overlay_1_t1_printf_800d8aa0(&DAT_800cc004);
  iVar3 = DAT_800dd9d0;
  if ((uVar4 & 0x20) == 0) {
    uVar1 = 0x59;
    if ((uVar4 & 0x10) == 0) {
      if ((uVar2 & 3) == 0) goto LAB_800cee68;
      if ((uVar2 & 2) != 0) {
        iVar6 = (iVar6 + 1) % 3;
      }
      if ((uVar2 & 1) != 0) {
        iVar6 = (iVar6 + 2) % 3;
      }
      uVar1 = 0x3d;
      *(int *)(_DAT_800bce60 + 0x394) = iVar6;
    }
    else {
      *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 3;
      *(undefined2 *)(iVar3 + 0x4e) = 0;
    }
  }
  else {
    uVar1 = 0x3b;
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0;
    *(undefined2 *)(iVar3 + 0x4e) = 0;
  }
  func_0x8002db4c(uVar1);
LAB_800cee68:
  iVar5 = 0;
  iVar3 = 6;
  do {
    overlay_1_entry_800da9a8(iVar3,iVar5 != iVar6);
    iVar5 = iVar5 + 1;
    iVar3 = iVar3 + 1;
  } while (iVar5 < 3);
  *(int *)(DAT_800dd9d0 + 0x48) = *(int *)(DAT_800dd9d0 + 0x48) + 1;
  return;
}



/* 800ced00 */
/* unresolved. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800ced00(void)

{
  int in_v0;
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = *(int *)(in_v0 + 0x394);
  uVar2 = *(uint *)(in_v0 + 0x130);
  uVar4 = *(uint *)(in_v0 + 300);
  if (iVar6 < 0) {
    iVar6 = 0;
  }
  else if (2 < iVar6) {
    iVar6 = 2;
  }
  overlay_1_t1_prim_mode_800d7d08(4);
  overlay_1_entry_800d7c60(0x80,0x80,0x80);
  overlay_1_entry_800d7c88(2);
  overlay_1_entry_800d7c40(0x6a,0xa6);
  overlay_1_t1_printf_800d8aa0(&DAT_800cbff4);
  overlay_1_entry_800d7c40(0x6a,0xda);
  overlay_1_t1_printf_800d8aa0(s_normal_800cbffc);
  overlay_1_entry_800d7c40(0x6a,0x10e);
  overlay_1_t1_printf_800d8aa0(&DAT_800cc004);
  iVar3 = DAT_800dd9d0;
  if ((uVar4 & 0x20) == 0) {
    uVar1 = 0x59;
    if ((uVar4 & 0x10) == 0) {
      if ((uVar2 & 3) == 0) goto LAB_800cee68;
      if ((uVar2 & 2) != 0) {
        iVar6 = (iVar6 + 1) % 3;
      }
      if ((uVar2 & 1) != 0) {
        iVar6 = (iVar6 + 2) % 3;
      }
      uVar1 = 0x3d;
      *(int *)(_DAT_800bce60 + 0x394) = iVar6;
    }
    else {
      *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 3;
      *(undefined2 *)(iVar3 + 0x4e) = 0;
    }
  }
  else {
    uVar1 = 0x3b;
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0;
    *(undefined2 *)(iVar3 + 0x4e) = 0;
  }
  func_0x8002db4c(uVar1);
LAB_800cee68:
  iVar5 = 0;
  iVar3 = 6;
  do {
    overlay_1_entry_800da9a8(iVar3,iVar5 != iVar6);
    iVar5 = iVar5 + 1;
    iVar3 = iVar3 + 1;
  } while (iVar5 < 3);
  *(int *)(DAT_800dd9d0 + 0x48) = *(int *)(DAT_800dd9d0 + 0x48) + 1;
  return;
}



/* 800ceecc */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800ceecc(void)

{
  short sVar1;
  int iVar2;
  
  iVar2 = DAT_800dd9d0;
  sVar1 = *(short *)(DAT_800dd9d0 + 0x4e);
  *(undefined4 *)(DAT_800dd9d0 + 0x50) = 0;
  *(undefined4 *)(iVar2 + 0x48) = 0;
  *(short *)(iVar2 + 0x4e) = sVar1 + 1;
  overlay_1_entry_800da77c(0xd);
  overlay_1_entry_800da828(0x2056);
  overlay_1_entry_800da9a8(1,0x11);
  overlay_1_entry_800da9a8(4,0x17);
  overlay_1_entry_800dbf6c(0x40,0x32,1,0);
  overlay_1_entry_800da49c(0x11);
  return;
}



/* 800ceed4 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800ceed4(void)

{
  int in_v0;
  
  *(undefined4 *)(in_v0 + 0x50) = 0;
  *(undefined4 *)(in_v0 + 0x48) = 0;
  *(short *)(in_v0 + 0x4e) = *(short *)(in_v0 + 0x4e) + 1;
  overlay_1_entry_800da77c(0xd);
  overlay_1_entry_800da828(0x2056);
  overlay_1_entry_800da9a8(1,0x11);
  overlay_1_entry_800da9a8(4,0x17);
  overlay_1_entry_800dbf6c(0x40,0x32,1,0);
  overlay_1_entry_800da49c(0x11);
  return;
}



/* 800cef44 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800cef44(void)

{
  int iVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  
  iVar1 = DAT_800dd9d0;
  if (((*(uint *)(_DAT_800bce60 + 0x128) & 0x10) == 0) ||
     (uVar3 = 0x59, (*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0)) {
    if (((*(uint *)(_DAT_800bce60 + 0x128) & 0x20) == 0) ||
       (uVar3 = 0x3b, (*(uint *)(_DAT_800bce60 + 300) & 0x20) == 0)) goto LAB_800cefdc;
    uVar2 = 7;
  }
  else {
    uVar2 = 4;
  }
  *(undefined2 *)(DAT_800dd9d0 + 0x4c) = uVar2;
  *(undefined2 *)(iVar1 + 0x4e) = 0;
  func_0x8002db4c(uVar3);
LAB_800cefdc:
  *(int *)(DAT_800dd9d0 + 0x48) = *(int *)(DAT_800dd9d0 + 0x48) + 1;
  return;
}



/* 800cef4c */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800cef4c(void)

{
  int iVar1;
  undefined2 uVar2;
  int in_v1;
  undefined4 uVar3;
  
  iVar1 = DAT_800dd9d0;
  if (((*(uint *)(in_v1 + 0x128) & 0x10) == 0) ||
     (uVar3 = 0x59, (*(uint *)(in_v1 + 300) & 0x10) == 0)) {
    if (((*(uint *)(_DAT_800bce60 + 0x128) & 0x20) == 0) ||
       (uVar3 = 0x3b, (*(uint *)(_DAT_800bce60 + 300) & 0x20) == 0)) goto LAB_800cefdc;
    uVar2 = 7;
  }
  else {
    uVar2 = 4;
  }
  *(undefined2 *)(DAT_800dd9d0 + 0x4c) = uVar2;
  *(undefined2 *)(iVar1 + 0x4e) = 0;
  func_0x8002db4c(uVar3);
LAB_800cefdc:
  *(int *)(DAT_800dd9d0 + 0x48) = *(int *)(DAT_800dd9d0 + 0x48) + 1;
  return;
}



/* 800cf004 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800cf004(void)

{
  short *psVar1;
  int iVar2;
  
  iVar2 = DAT_800dd9d0;
  psVar1 = (short *)(DAT_800dd9d0 + 0x4e);
  *(undefined4 *)(DAT_800dd9d0 + 0x48) = 0;
  *(short *)(iVar2 + 0x4e) = *psVar1 + 1;
  overlay_1_entry_800da77c(0xe);
  overlay_1_entry_800da828(0x4016);
  overlay_1_entry_800da9a8(1,0x12);
  overlay_1_entry_800dbf6c(0x40,0x32,1,0);
  overlay_1_entry_800da49c(0x12);
  return;
}



/* 800cf00c */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800cf00c(void)

{
  int in_v1;
  
  *(undefined4 *)(in_v1 + 0x48) = 0;
  *(short *)(in_v1 + 0x4e) = *(short *)(in_v1 + 0x4e) + 1;
  overlay_1_entry_800da77c(0xe);
  overlay_1_entry_800da828(0x4016);
  overlay_1_entry_800da9a8(1,0x12);
  overlay_1_entry_800dbf6c(0x40,0x32,1,0);
  overlay_1_entry_800da49c(0x12);
  return;
}



/* 800cf06c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_t1_sound_settings_800cf06c(void)

{
  byte bVar1;
  bool bVar2;
  int iVar3;
  byte bVar4;
  undefined2 uVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  uint uVar9;
  uint uVar10;
  short local_50;
  undefined2 local_4e;
  undefined2 local_4c;
  undefined2 local_4a;
  undefined local_48;
  undefined local_47;
  undefined local_46;
  undefined2 local_38;
  undefined2 local_36;
  short local_34;
  undefined2 local_32;
  undefined local_30;
  undefined local_2f;
  undefined local_2e;
  
  iVar6 = overlay_1_o1_animation_table_800da6fc();
  iVar7 = overlay_1_t1_level_800da340();
  local_38 = 0x44;
  local_36 = 0xe0;
  local_32 = 0xc;
  local_30 = 200;
  local_2f = 200;
  local_2e = 200;
  local_34 = (short)((iVar7 * 0xf) / 0x7fff) * 7;
  uVar8 = overlay_1_o1_animation_table_800da6fc();
  uVar8 = overlay_1_entry_800d9400(&local_38,*(undefined4 *)(DAT_800dd9d0 + 8),uVar8);
  iVar7 = _DAT_800bce60;
  *(undefined4 *)(DAT_800dd9d0 + 8) = uVar8;
  if ((*(byte *)(iVar7 + 0x39a) & 1) == 0) {
    uVar8 = 1;
    if (DAT_800dd4c0 == 0) {
      uVar8 = 0;
    }
  }
  else {
    uVar8 = 2;
  }
  overlay_1_entry_800da9a8(6,uVar8);
  if ((*(byte *)(_DAT_800bce60 + 0x39a) & 1) == 0) {
    uVar8 = 2;
  }
  else {
    uVar8 = 0;
    if (DAT_800dd4c0 != 0) {
      uVar8 = 1;
    }
  }
  overlay_1_entry_800da9a8(7,uVar8);
  func_0x8002bd28((*(byte *)(_DAT_800bce60 + 0x39a) & 1) != 0);
  func_0x8002bd5c();
  local_4e = 0xe5;
  local_46 = 0;
  local_47 = 0;
  local_48 = 0;
  local_4c = 4;
  local_4a = 0x40;
  local_50 = (short)(((uint)*(byte *)(_DAT_800bce60 + 0x398) * 0xdd) / 0xff) + 0x45;
  uVar8 = overlay_1_entry_800d9400(&local_50,*(undefined4 *)(DAT_800dd9d0 + 8),iVar6 + 4);
  *(undefined4 *)(DAT_800dd9d0 + 8) = uVar8;
  local_50 = 0x46;
  local_4e = 0xe5;
  if (DAT_800dd4c0 == 1) {
    local_46 = 200;
    local_48 = 200;
  }
  else {
    local_48 = 8;
    local_46 = 0xc0;
  }
  local_47 = 200;
  local_4a = 0x40;
  local_4c = (undefined2)(((uint)*(byte *)(_DAT_800bce60 + 0x398) * 0xdd) / 0xff);
  uVar8 = overlay_1_entry_800d9400(&local_50,*(undefined4 *)(DAT_800dd9d0 + 8),iVar6 + 4);
  iVar3 = DAT_800dd9d0;
  iVar7 = _DAT_800bce60;
  *(undefined4 *)(DAT_800dd9d0 + 8) = uVar8;
  local_4e = 0x133;
  local_46 = 0;
  local_47 = 0;
  local_48 = 0;
  local_4a = 0x40;
  local_4c = 4;
  local_50 = (short)(((uint)*(byte *)(iVar7 + 0x399) * 0xdd) / 0xff) + 0x45;
  uVar8 = overlay_1_entry_800d9400(&local_50,*(undefined4 *)(iVar3 + 8),iVar6 + 4);
  *(undefined4 *)(DAT_800dd9d0 + 8) = uVar8;
  local_50 = 0x46;
  local_4e = 0x133;
  if (DAT_800dd4c0 == 2) {
    local_46 = 200;
    local_48 = 200;
  }
  else {
    local_48 = 8;
    local_46 = 0xc0;
  }
  local_47 = 200;
  local_4a = 0x40;
  local_4c = (undefined2)(((uint)*(byte *)(_DAT_800bce60 + 0x399) * 0xdd) / 0xff);
  uVar8 = overlay_1_entry_800d9400(&local_50,*(undefined4 *)(DAT_800dd9d0 + 8),iVar6 + 4);
  iVar7 = _DAT_800bce60;
  *(undefined4 *)(DAT_800dd9d0 + 8) = uVar8;
  if ((*(uint *)(iVar7 + 0x130) & 2) != 0) {
    bVar2 = 1 < DAT_800dd4c0;
    DAT_800dd4c0 = DAT_800dd4c0 + 1;
    if (bVar2) {
      DAT_800dd4c0 = 0;
    }
    func_0x8002db4c(0x3d);
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
    bVar2 = DAT_800dd4c0 < 1;
    DAT_800dd4c0 = DAT_800dd4c0 + -1;
    if (bVar2) {
      DAT_800dd4c0 = 2;
    }
    func_0x8002db4c(0x3d);
  }
  uVar9 = *(uint *)(_DAT_800bce60 + 0x130);
  if ((uVar9 & 0xc) != 0) {
    if (DAT_800dd4c0 == 1) {
      uVar10 = (uint)*(byte *)(_DAT_800bce60 + 0x398);
      if ((uVar9 & 8) != 0) {
        uVar10 = uVar10 + 0x10;
      }
      bVar2 = uVar10 < 0x100;
      if ((uVar9 & 4) != 0) {
        uVar10 = uVar10 - 0x10;
        bVar2 = (int)uVar10 < 0x100;
      }
      if (bVar2) {
        if ((int)uVar10 < 0) {
          uVar10 = 0;
        }
      }
      else {
        uVar10 = 0xff;
      }
      if (*(byte *)(_DAT_800bce60 + 0x398) != uVar10) {
        func_0x8002db4c(0x2e);
        *(char *)(_DAT_800bce60 + 0x398) = (char)uVar10;
      }
    }
    else if (DAT_800dd4c0 < 2) {
      if (DAT_800dd4c0 == 0) {
        if ((uVar9 & 8) != 0) {
          bVar1 = *(byte *)(_DAT_800bce60 + 0x39a);
          bVar4 = bVar1 & 0xfe;
          if ((bVar1 & 1) == 0) {
            bVar4 = bVar1 | 1;
          }
          *(byte *)(_DAT_800bce60 + 0x39a) = bVar4;
        }
        if ((uVar9 & 4) != 0) {
          bVar1 = *(byte *)(_DAT_800bce60 + 0x39a);
          bVar4 = bVar1 & 0xfe;
          if ((bVar1 & 1) == 0) {
            bVar4 = bVar1 | 1;
          }
          *(byte *)(_DAT_800bce60 + 0x39a) = bVar4;
        }
        func_0x8002db4c(0x3d);
      }
    }
    else if (DAT_800dd4c0 == 2) {
      uVar10 = (uint)*(byte *)(_DAT_800bce60 + 0x399);
      if ((uVar9 & 8) != 0) {
        uVar10 = uVar10 + 0x10;
      }
      bVar2 = uVar10 < 0x100;
      if ((uVar9 & 4) != 0) {
        uVar10 = uVar10 - 0x10;
        bVar2 = (int)uVar10 < 0x100;
      }
      if (bVar2) {
        if ((int)uVar10 < 0) {
          uVar10 = 0;
        }
      }
      else {
        uVar10 = 0xff;
      }
      if (*(byte *)(_DAT_800bce60 + 0x399) != uVar10) {
        func_0x8002db4c(0x2e);
        *(char *)(_DAT_800bce60 + 0x399) = (char)uVar10;
      }
    }
  }
  iVar7 = DAT_800dd9d0;
  uVar8 = 0x59;
  if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) {
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) == 0) goto LAB_800cf6d8;
    uVar8 = 0x3b;
    uVar5 = 3;
  }
  else {
    uVar5 = 6;
  }
  *(undefined2 *)(DAT_800dd9d0 + 0x4c) = uVar5;
  *(undefined2 *)(iVar7 + 0x4e) = 0;
  func_0x8002db4c(uVar8);
LAB_800cf6d8:
  overlay_1_entry_800da9a8(8,0);
  overlay_1_entry_800da9a8(9,0);
  overlay_1_entry_800da9a8(10,0);
  overlay_1_entry_800da9a8(DAT_800dd4c0 + 8,1);
  *(int *)(DAT_800dd9d0 + 0x48) = *(int *)(DAT_800dd9d0 + 0x48) + 1;
  return;
}



/* 800cf750 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800cf750(void)

{
  *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  overlay_1_entry_800da77c(0xf);
  overlay_1_entry_800da828(0x8010);
  overlay_1_entry_800da9a8(1,0x14);
  overlay_1_entry_800dbf6c(0x40,0x32,0,0);
  overlay_1_entry_800da49c(0x13);
  return;
}



/* 800cf758 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800cf758(void)

{
  int in_v1;
  
  *(short *)(in_v1 + 0x4e) = *(short *)(in_v1 + 0x4e) + 1;
  overlay_1_entry_800da77c(0xf);
  overlay_1_entry_800da828(0x8010);
  overlay_1_entry_800da9a8(1,0x14);
  overlay_1_entry_800dbf6c(0x40,0x32,0,0);
  overlay_1_entry_800da49c(0x13);
  return;
}



/* 800cf7b4 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_t1_screen_position_800cf7b4(void)

{
  uint *puVar1;
  undefined2 uVar2;
  uint uVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  
  iVar7 = 0;
  uVar3 = *(uint *)(_DAT_800bce60 + 0x130);
  uVar5 = _DAT_800bce48[2];
  uVar6 = _DAT_800bce48[3];
  uVar8 = 0;
  if ((uVar3 & 0xf) != 0) {
    if ((uVar3 & 8) != 0) {
      uVar8 = (uint)((int)uVar5 < 0xc);
    }
    if (((uVar3 & 4) != 0) && (-0xc < (int)uVar5)) {
      uVar8 = 0xffffffff;
    }
    if (((uVar3 & 2) != 0) && ((int)uVar6 < 8)) {
      iVar7 = 1;
    }
    if (((uVar3 & 1) != 0) && (0 < (int)uVar6)) {
      iVar7 = -1;
    }
    if ((uVar8 != 0) || (iVar7 != 0)) {
      func_0x8002db4c(0x2e);
      puVar1 = _DAT_800bce48;
      _DAT_800bce48[2] = uVar5 + uVar8;
      puVar1[3] = uVar6 + iVar7;
    }
  }
  overlay_1_entry_800da9a8(6,iVar7 == -1);
  overlay_1_entry_800da9a8(7,uVar8 == 1);
  overlay_1_entry_800da9a8(8,iVar7 == 1);
  overlay_1_entry_800da9a8(9,uVar8 == 0xffffffff);
  puVar1 = _DAT_800bce48;
  if ((*(uint *)(_DAT_800bce60 + 0x124) & 0x10) == 0) {
    if ((*(ushort *)(_DAT_800bce60 + 0x60) & 0x1000) != 0) {
      _DAT_800bce48[2] = 0xfffffffe;
      puVar1[3] = 0;
      func_0x8002db4c(0x30);
    }
  }
  else if (0x80 < *(short *)(_DAT_800bce60 + 0x68)) {
    _DAT_800bce48[2] = 0xfffffffe;
    puVar1[3] = 0;
  }
  iVar7 = func_0x800a8ef0();
  if (iVar7 == 1) {
    *_DAT_800bce48 = *_DAT_800bce48 | 2;
  }
  uVar3 = *(uint *)(_DAT_800bce60 + 300);
  if ((uVar3 & 0x30) != 0) {
    *_DAT_800bce48 = *_DAT_800bce48 | 2;
    iVar7 = DAT_800dd9d0;
    if ((uVar3 & 0x10) == 0) {
      uVar4 = 0x3b;
      if ((uVar3 & 0x20) == 0) {
        return;
      }
      uVar2 = 6;
    }
    else {
      uVar4 = 0x59;
      uVar2 = 7;
    }
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = uVar2;
    *(undefined2 *)(iVar7 + 0x4e) = 0;
    func_0x8002db4c(uVar4);
  }
  return;
}



/* 800cf7bc */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800cf7bc(void)

{
  uint *puVar1;
  undefined2 uVar2;
  int in_v0;
  uint uVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  
  iVar7 = 0;
  uVar3 = *(uint *)(in_v0 + 0x130);
  uVar5 = _DAT_800bce48[2];
  uVar6 = _DAT_800bce48[3];
  uVar8 = 0;
  if ((uVar3 & 0xf) != 0) {
    if ((uVar3 & 8) != 0) {
      uVar8 = (uint)((int)uVar5 < 0xc);
    }
    if (((uVar3 & 4) != 0) && (-0xc < (int)uVar5)) {
      uVar8 = 0xffffffff;
    }
    if (((uVar3 & 2) != 0) && ((int)uVar6 < 8)) {
      iVar7 = 1;
    }
    if (((uVar3 & 1) != 0) && (0 < (int)uVar6)) {
      iVar7 = -1;
    }
    if ((uVar8 != 0) || (iVar7 != 0)) {
      func_0x8002db4c(0x2e);
      puVar1 = _DAT_800bce48;
      _DAT_800bce48[2] = uVar5 + uVar8;
      puVar1[3] = uVar6 + iVar7;
    }
  }
  overlay_1_entry_800da9a8(6,iVar7 == -1);
  overlay_1_entry_800da9a8(7,uVar8 == 1);
  overlay_1_entry_800da9a8(8,iVar7 == 1);
  overlay_1_entry_800da9a8(9,uVar8 == 0xffffffff);
  puVar1 = _DAT_800bce48;
  if ((*(uint *)(_DAT_800bce60 + 0x124) & 0x10) == 0) {
    if ((*(ushort *)(_DAT_800bce60 + 0x60) & 0x1000) != 0) {
      _DAT_800bce48[2] = 0xfffffffe;
      puVar1[3] = 0;
      func_0x8002db4c(0x30);
    }
  }
  else if (0x80 < *(short *)(_DAT_800bce60 + 0x68)) {
    _DAT_800bce48[2] = 0xfffffffe;
    puVar1[3] = 0;
  }
  iVar7 = func_0x800a8ef0();
  if (iVar7 == 1) {
    *_DAT_800bce48 = *_DAT_800bce48 | 2;
  }
  uVar3 = *(uint *)(_DAT_800bce60 + 300);
  if ((uVar3 & 0x30) != 0) {
    *_DAT_800bce48 = *_DAT_800bce48 | 2;
    iVar7 = DAT_800dd9d0;
    if ((uVar3 & 0x10) == 0) {
      uVar4 = 0x3b;
      if ((uVar3 & 0x20) == 0) {
        return;
      }
      uVar2 = 6;
    }
    else {
      uVar4 = 0x59;
      uVar2 = 7;
    }
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = uVar2;
    *(undefined2 *)(iVar7 + 0x4e) = 0;
    func_0x8002db4c(uVar4);
  }
  return;
}



/* 800cfa34 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800cfa34(void)

{
  *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  overlay_1_entry_800da828(0x10016);
  overlay_1_entry_800da9a8(1,0x13);
  overlay_1_entry_800dbf6c(0x40,0x32,1,0);
  overlay_1_entry_800da49c(0x14);
  return;
}



/* 800cfa94 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800cfa94(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = DAT_800dd9d0;
  iVar1 = _DAT_800bce48;
  if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) {
    uVar3 = 0x3b;
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) == 0) goto LAB_800cfb14;
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 4;
    *(undefined2 *)(iVar2 + 0x4e) = 0;
  }
  else {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 5;
    *(undefined2 *)(iVar2 + 0x4e) = 0;
    *(undefined2 *)(iVar2 + 0xdc) = *(undefined2 *)(iVar1 + 8);
    uVar3 = 0x59;
    *(undefined2 *)(iVar2 + 0xde) = *(undefined2 *)(iVar1 + 0xc);
  }
  func_0x8002db4c(uVar3);
LAB_800cfb14:
  overlay_1_entry_800dbb30();
  return;
}



/* 800cfa9c */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800cfa9c(void)

{
  int iVar1;
  int iVar2;
  int in_v0;
  undefined4 uVar3;
  
  iVar2 = DAT_800dd9d0;
  iVar1 = _DAT_800bce48;
  if ((*(uint *)(in_v0 + 300) & 0x10) == 0) {
    uVar3 = 0x3b;
    if ((*(uint *)(in_v0 + 300) & 0x20) == 0) goto LAB_800cfb14;
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 4;
    *(undefined2 *)(iVar2 + 0x4e) = 0;
  }
  else {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 5;
    *(undefined2 *)(iVar2 + 0x4e) = 0;
    *(undefined2 *)(iVar2 + 0xdc) = *(undefined2 *)(iVar1 + 8);
    uVar3 = 0x59;
    *(undefined2 *)(iVar2 + 0xde) = *(undefined2 *)(iVar1 + 0xc);
  }
  func_0x8002db4c(uVar3);
LAB_800cfb14:
  overlay_1_entry_800dbb30();
  return;
}



/* 800cfb2c */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800cfb2c(void)

{
  *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  overlay_1_entry_800da77c(0x11);
  overlay_1_entry_800da828(0x20056);
  overlay_1_entry_800da838(2,3,0xffffffff,0xffffffff);
  overlay_1_entry_800da9a8(2,1);
  overlay_1_entry_800da9a8(1,0x16);
  overlay_1_entry_800da9a8(4,0x16);
  overlay_1_entry_800dbf6c(0x40,0x32,1,0);
  overlay_1_entry_800da49c(0x15);
  *(undefined *)(DAT_800dd9d0 + 0xd1) = 1;
  return;
}



/* 800cfbd0 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800cfbd0(void)

{
  int iVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  
  iVar1 = DAT_800dd9d0;
  uVar3 = 0x59;
  if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) {
    uVar3 = 0x3b;
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) == 0) {
      return;
    }
    uVar2 = 8;
  }
  else {
    uVar2 = 9;
  }
  *(undefined2 *)(DAT_800dd9d0 + 0x4c) = uVar2;
  *(undefined2 *)(iVar1 + 0x4e) = 0;
  func_0x8002db4c(uVar3);
  return;
}



/* 800cfbd8 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800cfbd8(void)

{
  int iVar1;
  undefined2 uVar2;
  int in_v0;
  undefined4 uVar3;
  
  iVar1 = DAT_800dd9d0;
  uVar3 = 0x59;
  if ((*(uint *)(in_v0 + 300) & 0x10) == 0) {
    uVar3 = 0x3b;
    if ((*(uint *)(in_v0 + 300) & 0x20) == 0) {
      return;
    }
    uVar2 = 8;
  }
  else {
    uVar2 = 9;
  }
  *(undefined2 *)(DAT_800dd9d0 + 0x4c) = uVar2;
  *(undefined2 *)(iVar1 + 0x4e) = 0;
  func_0x8002db4c(uVar3);
  return;
}



/* 800cfc38 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800cfc38(void)

{
  overlay_1_entry_800da9a8(2,2);
  overlay_1_entry_800da9a8(1,0x17);
  *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  overlay_1_entry_800da49c(0x16);
  overlay_1_entry_800da9a8(4,0x16);
  return;
}



/* 800cfc94 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800cfc94(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = DAT_800dd9d0;
  if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) {
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) == 0) {
      return;
    }
    uVar2 = 0x3b;
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
  }
  else {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0x13;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
    overlay_1_t1_stats_reset_800da1b8();
    *(undefined2 *)(_DAT_800bce60 + 0x954) = 2;
    uVar2 = overlay_1_t1_clock_800d4140();
    *(undefined4 *)(_DAT_800bce60 + 0x968) = uVar2;
    overlay_1_entry_800d4158();
    uVar2 = 0x59;
  }
  func_0x8002db4c(uVar2);
  return;
}



/* 800cfd28 */
/* unresolved. body: *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1; FUN_800da9a8(1,0x1a); return; */


void overlay_1_entry_800cfd28(void)

{
  *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  overlay_1_entry_800da9a8(1,0x1a);
  return;
}



/* 800cfd60 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800cfd60(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = overlay_1_t1_card_status_800d3d90(0);
  iVar3 = overlay_1_t1_card_status_800d3d90(1);
  iVar1 = DAT_800dd9d0;
  if ((((iVar2 != 0) && (iVar2 != 6)) && (iVar3 != 0)) && (iVar3 != 6)) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 10;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
    overlay_1_entry_800da9a8(4,0x15);
  }
  return;
}



/* 800cfdcc */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800cfdcc(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = overlay_1_t1_card_status_800d3d90(0);
  iVar3 = overlay_1_t1_card_status_800d3d90(1);
  iVar1 = DAT_800dd9d0;
  if (((iVar2 == 2) || (iVar2 == 6)) && ((iVar3 == 2 || (iVar3 == 6)))) {
    overlay_1_entry_800da838(1,3,0xffffffff,0xffffffff);
    overlay_1_entry_800da838(2,1,0,0x14);
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
    overlay_1_entry_800da9a8(1,0x18);
    overlay_1_entry_800da49c(0x17);
    *(undefined *)(DAT_800dd9d0 + 0xd1) = 1;
    overlay_1_entry_800da828(0x20056);
  }
  else {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0xb;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
  }
  return;
}



/* 800cfea4 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800cfea4(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar2 = overlay_1_t1_card_status_800d3d90(0);
  iVar3 = overlay_1_t1_card_status_800d3d90(1);
  iVar1 = DAT_800dd9d0;
  if (((iVar2 == 2) || (iVar2 == 6)) && ((iVar3 == 2 || (iVar3 == 6)))) {
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) {
      uVar4 = 0x3b;
      if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) == 0) {
        return;
      }
      *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 7;
      *(undefined2 *)(iVar1 + 0x4e) = 0;
    }
    else {
      *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0x13;
      *(undefined2 *)(iVar1 + 0x4e) = 0;
      overlay_1_t1_stats_reset_800da1b8();
      *(undefined2 *)(_DAT_800bce60 + 0x954) = 2;
      uVar4 = overlay_1_t1_clock_800d4140();
      *(undefined4 *)(_DAT_800bce60 + 0x968) = uVar4;
      overlay_1_entry_800d4158();
      uVar4 = 0x59;
    }
    func_0x8002db4c(uVar4);
  }
  else {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 9;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
  }
  return;
}



/* 800cff90 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800cff90(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = overlay_1_t1_card_status_800d3d90(0);
  iVar2 = overlay_1_t1_card_status_800d3d90(1);
  *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  overlay_1_entry_800da77c(0x12);
  overlay_1_entry_800da828(0x40036);
  overlay_1_entry_800da838(4,1,0,0x3c);
  overlay_1_entry_800da9a8(1,0x19);
  overlay_1_entry_800da9a8(4,2);
  overlay_1_entry_800dbf6c(0x40,0x32,1,0);
  overlay_1_entry_800da49c(0x18);
  if ((iVar1 != 5) && (iVar2 == 5)) {
    *(undefined *)(DAT_800dd9d0 + 0x5a) = 1;
  }
  *(undefined *)(DAT_800dd9d0 + 0xd1) = 0;
  return;
}


