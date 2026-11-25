/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800dc028 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800dc028(int param_1)

{
  uint uVar1;
  uint uVar2;
  
  if (param_1 == 2) {
    *(uint *)(DAT_800dd9dc + 0x54) = *(uint *)(DAT_800dd9dc + 0x54) | 10;
    return;
  }
  uVar2 = 0xfffffff5;
  if (param_1 == 1) {
    uVar2 = 0xfffffff7;
    uVar1 = *(uint *)(DAT_800dd9dc + 0x54) | 2;
  }
  else {
    uVar1 = *(uint *)(DAT_800dd9dc + 0x54);
  }
  *(uint *)(DAT_800dd9dc + 0x54) = uVar1 & uVar2;
  return;
}



/* 800dc098 */
/* upstream candidate. Purpose unresolved */


void overlay_1_t1_new_flags_800dc098(int param_1,int param_2)

{
  uint uVar1;
  char *pcVar2;
  undefined4 uVar3;
  
  uVar1 = overlay_1_entry_800d5c80();
  if (param_2 == 1) {
    uVar1 = uVar1 & ~(1 << (*(byte *)(DAT_800dd9d0 + 0x5d) & 0x1f));
  }
  if ((*(uint *)(DAT_800dd9dc + 0x54) & 2) != 0) {
    if (param_1 == 0) {
      overlay_1_t1_prim_mode_800d7d08(4);
      overlay_1_entry_800d7ce4(1,1,1);
      overlay_1_entry_800d7c88(2);
      overlay_1_entry_800d7cd4(1);
      overlay_1_entry_800d7c40(0x6a,0x96);
      if ((uVar1 & 1) == 0) {
        overlay_1_entry_800d7c60(0x40,0x40,0x40);
        pcVar2 = s_empty_800cc5b0;
      }
      else {
        overlay_1_entry_800d7c60(0x80,0x80,0x80);
        pcVar2 = (char *)overlay_1_entry_800d5970(1);
      }
      overlay_1_t1_printf_800d8aa0(pcVar2);
      overlay_1_entry_800d7c40(0x6a,0xcc);
      if (((int)uVar1 >> 1 & 1U) == 0) {
        overlay_1_entry_800d7c60(0x40,0x40,0x40);
        pcVar2 = s_empty_800cc5b0;
      }
      else {
        overlay_1_entry_800d7c60(0x80,0x80,0x80);
        pcVar2 = (char *)overlay_1_entry_800d5970(2);
      }
      overlay_1_t1_printf_800d8aa0(pcVar2);
      overlay_1_entry_800d7c40(0x6a,0x101);
      if (((int)uVar1 >> 2 & 1U) == 0) {
        overlay_1_entry_800d7c60(0x40,0x40,0x40);
        pcVar2 = s_empty_800cc5b0;
      }
      else {
        overlay_1_entry_800d7c60(0x80,0x80,0x80);
        pcVar2 = (char *)overlay_1_entry_800d5970(3);
      }
      overlay_1_t1_printf_800d8aa0(pcVar2);
    }
    if (param_1 == 1) {
      overlay_1_t1_prim_mode_800d7d08(4);
      overlay_1_entry_800d7c88(2);
      overlay_1_entry_800d7ce4(1,1,1);
      overlay_1_entry_800d7cd4(1);
      uVar3 = 0x6a;
      if ((*(uint *)(DAT_800dd9dc + 0x54) & 8) != 0) {
        uVar3 = 0x51;
      }
      overlay_1_entry_800d7c40(uVar3,0xbd);
      if ((uVar1 & 1) == 0) {
        overlay_1_entry_800d7c60(0x40,0x40,0x40);
        overlay_1_entry_800da9a8(2,1);
        pcVar2 = s_empty_800cc5b0;
      }
      else {
        overlay_1_entry_800d7c60(0x80,0x80,0x80);
        overlay_1_entry_800da9a8(2,0);
        pcVar2 = (char *)overlay_1_entry_800d5970(1);
      }
      overlay_1_t1_printf_800d8aa0(pcVar2);
      uVar3 = 0x6a;
      if ((*(uint *)(DAT_800dd9dc + 0x54) & 8) != 0) {
        uVar3 = 0x51;
      }
      overlay_1_entry_800d7c40(uVar3,0xf2);
      if (((int)uVar1 >> 1 & 1U) == 0) {
        overlay_1_entry_800d7c60(0x40,0x40,0x40);
        pcVar2 = s_empty_800cc5b0;
      }
      else {
        overlay_1_entry_800d7c60(0x80,0x80,0x80);
        pcVar2 = (char *)overlay_1_entry_800d5970(2);
      }
      overlay_1_t1_printf_800d8aa0(pcVar2);
      uVar3 = 0x6a;
      if ((*(uint *)(DAT_800dd9dc + 0x54) & 8) != 0) {
        uVar3 = 0x51;
      }
      overlay_1_entry_800d7c40(uVar3,0x125);
      if (((int)uVar1 >> 2 & 1U) == 0) {
        overlay_1_entry_800d7c60(0x40,0x40,0x40);
        overlay_1_entry_800da9a8(4,1);
        pcVar2 = s_empty_800cc5b0;
      }
      else {
        overlay_1_entry_800d7c60(0x80,0x80,0x80);
        overlay_1_entry_800da9a8(4,0);
        pcVar2 = (char *)overlay_1_entry_800d5970(3);
      }
      overlay_1_t1_printf_800d8aa0(pcVar2);
    }
  }
  return;
}



/* 800dc424 */
/* upstream candidate. body: return; */


void overlay_1_o1_empty_c424_800dc424(void)

{
  return;
}



/* 800dc42c */
/* upstream candidate. body: return; */


void overlay_1_o1_empty_c42c_800dc42c(void)

{
  return;
}



/* 800dc434 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_t1_menu_text_800dc434(void)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  
  iVar2 = overlay_1_t1_card_status_800d3d90(0);
  bVar1 = true;
  if (iVar2 != 5) {
    iVar2 = overlay_1_t1_card_status_800d3d90(1);
    bVar1 = false;
    if (iVar2 == 5) {
      bVar1 = true;
    }
  }
  uVar3 = *(uint *)(_DAT_800bce60 + 0x964);
  overlay_1_t1_prim_mode_800d7d08(4);
  overlay_1_entry_800d7c88(2);
  overlay_1_entry_800d7ce4(1,0x1e,0x28);
  uVar4 = overlay_1_t1_fade_value_800da8bc(3);
  overlay_1_entry_800d7cd4(uVar4);
  overlay_1_entry_800d7c60(0x80,0x80,0x80);
  overlay_1_entry_800d7c40(0x6a,0x96);
  overlay_1_t1_printf_800d8aa0(s_New_Account_800cc5b8);
  overlay_1_entry_800d7c40(0x6a,0xcc);
  if (bVar1) {
    overlay_1_t1_printf_800d8aa0(s_Download_800cc5c4);
  }
  else {
    overlay_1_entry_800d7c88(1);
    overlay_1_entry_800d7c60(8,0x30,0x28);
    overlay_1_t1_printf_800d8aa0(s_Download_800cc5c4);
    overlay_1_entry_800d7c88(2);
    overlay_1_entry_800d7c60(0x80,0x80,0x80);
  }
  overlay_1_entry_800d7c40(0x6a,0x101);
  if ((uVar3 & 1) == 0) {
    overlay_1_entry_800d7c88(1);
    overlay_1_entry_800d7c60(8,0x30,0x28);
    overlay_1_t1_printf_800d8aa0(s_re_Open_800cc5d0);
    overlay_1_entry_800d7c88(2);
    overlay_1_entry_800d7c60(0x80,0x80,0x80);
  }
  else {
    overlay_1_t1_printf_800d8aa0(s_re_Open_800cc5d0);
  }
  overlay_1_entry_800d7ce4(1,0x1e,0x28);
  uVar4 = overlay_1_t1_fade_value_800da8bc(4);
  overlay_1_entry_800d7cd4(uVar4);
  overlay_1_entry_800d7c60(0x80,0x80,0x80);
  return;
}



/* 800dc5e4 */
/* upstream candidate. body: return; */


void overlay_1_o1_empty_c5e4_800dc5e4(void)

{
  return;
}



/* 800dc5ec */
/* upstream candidate. loop */


void overlay_1_t1_text_list_800dc5ec(void)

{
  undefined4 uVar1;
  short *psVar2;
  int iVar3;
  
  psVar2 = *(short **)(DAT_800dd9d0 + (uint)*(byte *)(DAT_800dd9d0 + 0x5c) * 4 + 100);
  iVar3 = 0;
  overlay_1_t1_prim_mode_800d7d08(3);
  overlay_1_entry_800d7c88(2);
  overlay_1_entry_800d7ce4(1,0x1e,0x28);
  uVar1 = overlay_1_t1_fade_value_800da8bc(0xf);
  overlay_1_entry_800d7cd4(uVar1);
  overlay_1_entry_800d7c60(0x80,0x80,0x80);
  do {
    iVar3 = iVar3 + 1;
    overlay_1_entry_800d7c40((int)*psVar2,(int)psVar2[1]);
    overlay_1_t1_printf_800d8aa0(psVar2 + 2);
    psVar2 = psVar2 + 4;
  } while (iVar3 < 0x32);
  return;
}



/* 800dc694 */
/* upstream candidate. body: return; */


/* Possible VM_VIB.OBJ/SeVibOn */

void overlay_1_o1_empty_c694_800dc694(void)

{
  return;
}



/* 800dc69c */
/* upstream candidate. body: return; */


/* Possible VM_VIB.OBJ/SetVib
   Possible VM_VIB.OBJ/SeVibOn */

void overlay_1_o1_empty_c69c_800dc69c(void)

{
  return;
}



/* 800dc6a4 */
/* upstream candidate. body: return; */


/* Possible VM_VIB.OBJ/SsUtVibrateOn
   Possible VM_VIB.OBJ/SetVib
   Possible VM_VIB.OBJ/SeVibOn */

void overlay_1_o1_empty_c6a4_800dc6a4(void)

{
  return;
}



/* 800dc6ac */
/* upstream candidate. body: return; */


/* Possible VM_VIB.OBJ/SsUtVibrateOff
   Possible VM_VIB.OBJ/SsUtVibrateOn
   Possible VM_VIB.OBJ/SetVib */

void overlay_1_o1_empty_c6ac_800dc6ac(void)

{
  return;
}



/* 800dc6b4 */
/* upstream candidate. body: return; */


/* Possible VM_VIB.OBJ/SsUtVibrateOff
   Possible VM_VIB.OBJ/SsUtVibrateOn */

void overlay_1_o1_empty_c6b4_800dc6b4(void)

{
  return;
}



/* 800dc6bc */
/* upstream candidate. body: return; */


/* Possible VM_VIB.OBJ/SsUtVibrateOff */

void overlay_1_o1_empty_c6bc_800dc6bc(void)

{
  return;
}



/* 800dc6c4 */
/* upstream candidate. loop */


void overlay_1_t1_screen_800dc6c4(int param_1)

{
  uint uVar1;
  uint *puVar2;
  undefined4 uVar3;
  
  puVar2 = *(uint **)(param_1 * 4 + *(int *)(DAT_800dd9dc + 0x24));
  uVar3 = *(undefined4 *)(DAT_800dd9dc + 0x10);
  if (*puVar2 != 0xffffffff) {
    do {
      uVar1 = *puVar2;
      if (uVar1 < 7) {
        puVar2 = (uint *)(*(code *)(&PTR_FUN_800dd934)[uVar1])
                                   (puVar2 + 1,uVar3,*(int *)(DAT_800dd9dc + 0x20) + param_1 * 0xc);
        uVar1 = *puVar2;
      }
    } while (uVar1 != 0xffffffff);
  }
  (*(code *)(&PTR_FUN_800dd950)[param_1])();
  return;
}



/* 800dc7ac */
/* upstream candidate. loop */


void overlay_1_t1_screens_scripts_800dc7ac(void)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 0;
  uVar1 = *(uint *)(DAT_800dd9dc + 0x1c);
  do {
    if (uVar1 == 0) {
      return;
    }
    if ((uVar1 & 1) != 0) {
      overlay_1_t1_screen_800dc6c4(iVar2);
    }
    iVar2 = iVar2 + 1;
    uVar1 = uVar1 >> 1;
  } while (iVar2 < 0x20);
  return;
}



/* 800dc7b4 */
/* unresolved. loop */


void overlay_1_entry_800dc7b4(void)

{
  int in_v0;
  uint uVar1;
  int iVar2;
  
  iVar2 = 0;
  uVar1 = *(uint *)(in_v0 + 0x1c);
  do {
    if (uVar1 == 0) {
      return;
    }
    if ((uVar1 & 1) != 0) {
      overlay_1_t1_screen_800dc6c4(iVar2);
    }
    iVar2 = iVar2 + 1;
    uVar1 = uVar1 >> 1;
  } while (iVar2 < 0x20);
  return;
}



/* 800dc810 */
/* upstream candidate. loop */


void overlay_1_t1_screens_setup_800dc810(void)

{
  undefined4 uVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  DAT_800dd9dc = func_0x80027410(0x58);
  uVar1 = func_0x80027410(0x180);
  iVar4 = 0;
  *(undefined4 *)(DAT_800dd9dc + 0x20) = uVar1;
  uVar1 = func_0x80027410(0x80);
  iVar5 = DAT_800dd9dc;
  iVar3 = 0;
  *(undefined4 *)(DAT_800dd9dc + 0x24) = uVar1;
  do {
    *(undefined2 *)(iVar3 + *(int *)(iVar5 + 0x20)) = 0;
    iVar4 = iVar4 + 1;
    *(undefined2 *)(iVar3 + *(int *)(iVar5 + 0x20) + 2) = 0;
    iVar3 = iVar3 + 0xc;
  } while (iVar4 < 0x20);
  iVar5 = 0;
  do {
    uVar1 = func_0x80027410(0x40);
    iVar3 = iVar5 * 4;
    *(undefined4 *)(DAT_800dd9dc + iVar3 + 0x14) = uVar1;
    uVar1 = func_0x80027410(0x8000);
    iVar5 = iVar5 + 1;
    *(undefined4 *)(DAT_800dd9dc + iVar3 + 8) = uVar1;
    iVar3 = DAT_800dd9dc;
  } while (iVar5 < 2);
  *(undefined2 *)(DAT_800dd9dc + 0x3e) = 1;
  *(undefined2 *)(iVar3 + 0x30) = 0;
  *(undefined2 *)(iVar3 + 0x32) = 0;
  *(undefined2 *)(iVar3 + 0x34) = 0;
  *(undefined2 *)(iVar3 + 0x36) = 0;
  *(undefined2 *)(iVar3 + 0x38) = 0;
  *(undefined2 *)(iVar3 + 0x3a) = 0;
  *(undefined2 *)(iVar3 + 0x3c) = 0;
  *(int *)(iVar3 + 0x2c) = iVar3 + 0x30;
  uVar1 = func_0x80027410(0x20);
  *(undefined4 *)(DAT_800dd9dc + 0x40) = uVar1;
  uVar1 = func_0x80027410(0x20);
  *(undefined4 *)(DAT_800dd9dc + 0x48) = uVar1;
  uVar1 = func_0x80027410(0x20);
  iVar5 = DAT_800dd9dc;
  iVar3 = 0;
  *(undefined4 *)(DAT_800dd9dc + 0x44) = uVar1;
  do {
    iVar4 = iVar3 * 2;
    *(undefined2 *)(iVar4 + *(int *)(iVar5 + 0x40)) = 0;
    *(undefined2 *)(iVar4 + *(int *)(iVar5 + 0x48)) = 0;
    iVar3 = iVar3 + 1;
    *(undefined2 *)(iVar4 + *(int *)(iVar5 + 0x44)) = 0;
  } while (iVar3 < 0x10);
  uVar1 = func_0x80027410(0x40);
  iVar5 = 0;
  *(undefined4 *)(DAT_800dd9dc + 0x4c) = uVar1;
  do {
    puVar2 = (undefined *)(*(int *)(DAT_800dd9dc + 0x4c) + iVar5);
    iVar5 = iVar5 + 1;
    *puVar2 = 0;
    iVar3 = DAT_800dd9dc;
  } while (iVar5 < 0x40);
  iVar5 = 0;
  *(undefined4 *)(DAT_800dd9dc + 0x1c) = 0;
  *(undefined4 *)(iVar3 + 0x54) = 0;
  do {
    overlay_1_entry_800da77c(iVar5);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 0x20);
  return;
}



/* 800dc9ec */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800dc9ec(uint *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = DAT_800dd9dc;
  iVar1 = _DAT_800bce60;
  *(undefined4 *)(DAT_800dd9dc + 0x10) =
       *(undefined4 *)(DAT_800dd9dc + *(int *)(_DAT_800bce60 + 4) * 4 + 0x14);
  *(undefined4 *)(iVar2 + 4) = *(undefined4 *)(iVar2 + *(int *)(iVar1 + 4) * 4 + 8);
  func_0x800a8680(*(undefined4 *)(iVar2 + 0x10),0x10);
  iVar1 = DAT_800dd9dc;
  **(uint **)(DAT_800dd9dc + 0x10) =
       **(uint **)(DAT_800dd9dc + 0x10) & 0xff000000 | *param_1 & 0xffffff;
  *param_1 = *param_1 & 0xff000000 | *(int *)(iVar1 + 0x10) + 0x3cU & 0xffffff;
  return;
}



/* 800dcaa4 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_t1_screens_run_800dcaa4(void)

{
  DAT_800dd9d8 = 0x1f800000;
  func_0x800a2098(1);
  *(undefined4 *)(DAT_800dd9dc + 4) =
       *(undefined4 *)(DAT_800dd9dc + *(int *)(_DAT_800bce60 + 4) * 4 + 8);
  overlay_1_t1_screens_scripts_800dc7ac();
  overlay_1_t1_fades_800da8e0();
  return;
}


