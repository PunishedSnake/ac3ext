/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800d0074 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800d0074(void)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  
  bVar1 = *(byte *)(DAT_800dd9d0 + 0x5a);
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 3) != 0) {
    *(byte *)(DAT_800dd9d0 + 0x5a) = bVar1 ^ 1;
  }
  iVar2 = overlay_1_t1_card_status_800d3d90(0);
  iVar3 = overlay_1_t1_card_status_800d3d90(1);
  if (((iVar2 == 2) || (iVar2 == 6)) && ((iVar3 == 2 || (iVar3 == 6)))) {
    *(undefined *)(DAT_800dd9d0 + 0xd1) = 1;
    iVar2 = DAT_800dd9d0;
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 10;
    *(undefined2 *)(iVar2 + 0x4e) = 0;
    overlay_1_entry_800da77c(0x11);
    overlay_1_entry_800da828(0x20056);
    overlay_1_entry_800da838(2,1,0,0x14);
    overlay_1_entry_800da838(1,3,0xffffffff,0xffffffff);
  }
  else {
    if (((iVar2 == 0) || (iVar2 == 2)) || (iVar2 == 6)) {
      *(undefined *)(DAT_800dd9d0 + 0x5a) = 1;
    }
    if (((iVar3 == 0) || (iVar3 == 2)) || (iVar3 == 6)) {
      *(undefined *)(DAT_800dd9d0 + 0x5a) = 0;
    }
    if (*(byte *)(DAT_800dd9d0 + 0x5a) != bVar1) {
      func_0x8002db4c(0x3d);
    }
    if (*(char *)(DAT_800dd9d0 + 0x5a) == '\0') {
      overlay_1_entry_800da9a8(6,0);
      overlay_1_entry_800da9a8(7,1);
    }
    if (*(char *)(DAT_800dd9d0 + 0x5a) == '\x01') {
      overlay_1_entry_800da9a8(6,1);
      overlay_1_entry_800da9a8(7,0);
    }
    if ((iVar2 == 0) || (iVar2 == 2)) {
      overlay_1_entry_800da9a8(6,2);
    }
    if ((iVar3 == 0) || (iVar3 == 2)) {
      overlay_1_entry_800da9a8(7,2);
    }
    iVar2 = DAT_800dd9d0;
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) {
      if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) {
        *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 7;
        *(undefined2 *)(iVar2 + 0x4e) = 0;
        func_0x8002db4c(0x3b);
      }
    }
    else {
      *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0xc;
      *(undefined2 *)(iVar2 + 0x4e) = 0;
      func_0x8002db4c(0x59);
      overlay_1_entry_800da49c(0x19);
    }
  }
  return;
}



/* 800d02dc */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d02dc(void)

{
  int iVar1;
  
  overlay_1_entry_800da9a8(1,0x1a);
  iVar1 = overlay_1_t1_card_status_800d3d90(*(undefined *)(DAT_800dd9d0 + 0x5a));
  if (iVar1 == 1) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
    overlay_1_entry_800da77c(0x11);
    overlay_1_entry_800da828(0x20056);
    overlay_1_entry_800da9a8(1,0x1c);
    overlay_1_entry_800da9a8(4,0x15);
    overlay_1_entry_800da49c(0x1a);
  }
  else {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0xd;
  }
  return;
}



/* 800d0384 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_account_missing_panel_choice_800d0384(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = overlay_1_t1_card_status_800d3d90(*(undefined *)(DAT_800dd9d0 + 0x5a));
  iVar1 = DAT_800dd9d0;
  if ((iVar2 == 2) || (iVar2 == 6)) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 9;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
  }
  else {
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) {
      uVar3 = 0x3b;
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
      uVar3 = overlay_1_t1_clock_800d4140();
      *(undefined4 *)(_DAT_800bce60 + 0x968) = uVar3;
      overlay_1_entry_800d4158();
      uVar3 = 0x59;
    }
    func_0x8002db4c(uVar3);
  }
  return;
}



/* 800d0460 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d0460(void)

{
  int iVar1;
  
  iVar1 = overlay_1_t1_card_status_800d3d90(*(undefined *)(DAT_800dd9d0 + 0x5a));
  if (iVar1 == 3) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
    overlay_1_entry_800da77c(0x13);
    overlay_1_entry_800da828(0x80056);
    overlay_1_entry_800da838(1,3,0xffffffff,0xffffffff);
    overlay_1_entry_800da838(2,3,0xffffffff,0xffffffff);
    overlay_1_entry_800da838(3,3,0xffffffff,0xffffffff);
    overlay_1_entry_800da838(4,1,0,0x14);
    overlay_1_entry_800da9a8(1,0x1e);
    overlay_1_entry_800da9a8(4,0x15);
    overlay_1_entry_800da49c(0x1b);
  }
  else {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0xe;
  }
  return;
}



/* 800d0548 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800d0548(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = overlay_1_t1_card_status_800d3d90(*(undefined *)(DAT_800dd9d0 + 0x5a));
  iVar1 = DAT_800dd9d0;
  if ((iVar2 == 2) || (iVar2 == 6)) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 9;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
  }
  else if (iVar2 != 0) {
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x40) == 0) {
      if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) {
        *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 7;
        *(undefined2 *)(iVar1 + 0x4e) = 0;
        func_0x8002db4c(0x3b);
      }
    }
    else {
      overlay_1_entry_800da9a8(1,0x20);
      *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
      func_0x8002db4c(0x59);
      overlay_1_entry_800da49c(0x1c);
    }
  }
  return;
}



/* 800d061c */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d061c(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = overlay_1_entry_800d5e74(*(undefined *)(DAT_800dd9d0 + 0x5a));
  iVar1 = DAT_800dd9d0;
  if (iVar2 != 0) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0xe;
    *(undefined2 *)(iVar1 + 0x4e) = 3;
  }
  return;
}



/* 800d0668 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d0668(void)

{
  int iVar1;
  
  iVar1 = overlay_1_t1_card_status_800d3d90(*(undefined *)(DAT_800dd9d0 + 0x5a));
  if (iVar1 == 4) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  }
  else {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0xf;
    overlay_1_entry_800da9a8(1,0x1a);
  }
  return;
}



/* 800d06d4 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d06d4(void)

{
  int iVar1;
  
  iVar1 = overlay_1_t1_card_free_800d64c4(*(undefined *)(DAT_800dd9d0 + 0x5a));
  if (iVar1 != -1) {
    if (iVar1 < 2) {
      *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
      overlay_1_entry_800da9a8(1,0x22);
      overlay_1_entry_800da49c(0x1e);
      overlay_1_entry_800da828(0x20016);
    }
    else {
      *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 2;
    }
  }
  return;
}



/* 800d076c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_account_empty_panel_choice_800d076c(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = overlay_1_t1_card_status_800d3d90(*(undefined *)(DAT_800dd9d0 + 0x5a));
  iVar1 = DAT_800dd9d0;
  if ((iVar2 == 2) || (iVar2 == 6)) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 9;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
  }
  else {
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) {
      uVar3 = 0x3b;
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
      uVar3 = overlay_1_t1_clock_800d4140();
      *(undefined4 *)(_DAT_800bce60 + 0x968) = uVar3;
      overlay_1_entry_800d4158();
      uVar3 = 0x59;
    }
    func_0x8002db4c(uVar3);
  }
  return;
}



/* 800d0848 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d0848(void)

{
  int iVar1;
  
  iVar1 = overlay_1_entry_800d5ec4(*(undefined *)(DAT_800dd9d0 + 0x5a));
  if (iVar1 == 1) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  }
  else if (iVar1 == -1) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 3;
    overlay_1_entry_800da9a8(1,0x23);
    overlay_1_entry_800da49c(0x20);
    overlay_1_entry_800da828(0x20016);
  }
  return;
}



/* 800d08dc */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d08dc(void)

{
  int iVar1;
  
  iVar1 = overlay_1_t1_save_header_800d6d78(*(undefined *)(DAT_800dd9d0 + 0x5a),1);
  if (iVar1 == -1) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 2;
    overlay_1_entry_800da9a8(1,0x23);
    overlay_1_entry_800da49c(0x20);
    overlay_1_entry_800da828(0x20016);
  }
  if (iVar1 == 1) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  }
  return;
}



/* 800d0978 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d0978(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = overlay_1_t1_save_dir_800d6f04(*(undefined *)(DAT_800dd9d0 + 0x5a),0xffffffff,1);
  if (iVar2 == -1) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
    overlay_1_entry_800da9a8(1,0x23);
    overlay_1_entry_800da49c(0x20);
    overlay_1_entry_800da828(0x20016);
  }
  iVar1 = DAT_800dd9d0;
  if (iVar2 == 1) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0x10;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
  }
  return;
}



/* 800d0a10 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_account_saved_panel_choice_800d0a10(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = overlay_1_t1_card_status_800d3d90(*(undefined *)(DAT_800dd9d0 + 0x5a));
  iVar1 = DAT_800dd9d0;
  if ((iVar2 == 2) || (iVar2 == 6)) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 9;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
  }
  else {
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) {
      uVar3 = 0x3b;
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
      uVar3 = overlay_1_t1_clock_800d4140();
      *(undefined4 *)(_DAT_800bce60 + 0x968) = uVar3;
      overlay_1_entry_800d4158();
      uVar3 = 0x59;
    }
    func_0x8002db4c(uVar3);
  }
  return;
}



/* 800d0aec */
/* upstream candidate. body: *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1; return; */


void overlay_1_o1_menu_timer_advance_800d0aec(void)

{
  *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  return;
}



/* 800d0b0c */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d0b0c(void)

{
  int iVar1;
  
  iVar1 = overlay_1_t1_save_read_dir_800d6604(*(undefined *)(DAT_800dd9d0 + 0x5a),1);
  if (iVar1 == -1) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 2;
    overlay_1_entry_800da9a8(1,0x23);
    overlay_1_entry_800da828(0x20056);
    overlay_1_entry_800da49c(0x20);
    overlay_1_entry_800da9a8(4,0x15);
  }
  if (iVar1 == 2) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 2;
    overlay_1_entry_800da9a8(1,0x25);
    overlay_1_entry_800da828(0x20056);
    overlay_1_entry_800da49c(0x20);
    overlay_1_entry_800da9a8(4,0x15);
  }
  if (iVar1 == 1) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  }
  return;
}



/* 800d0bfc */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d0bfc(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = overlay_1_t1_save_read_pilots_800d6814(*(undefined *)(DAT_800dd9d0 + 0x5a),1);
  if (iVar2 == -1) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
    overlay_1_entry_800da9a8(1,0x23);
    overlay_1_entry_800da828(0x20056);
    overlay_1_entry_800da49c(0x20);
    overlay_1_entry_800da9a8(4,0x15);
  }
  if (iVar2 == 2) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
    overlay_1_entry_800da9a8(1,0x25);
    overlay_1_entry_800da77c(6);
    overlay_1_entry_800da828(0x20056);
    overlay_1_entry_800da49c(0x20);
    overlay_1_entry_800da9a8(4,0x15);
  }
  iVar1 = DAT_800dd9d0;
  if (iVar2 == 1) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0x10;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
  }
  return;
}



/* 800d0cec */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_account_alternate_panel_choice_800d0cec(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = overlay_1_t1_card_status_800d3d90(*(undefined *)(DAT_800dd9d0 + 0x5a));
  iVar1 = DAT_800dd9d0;
  if ((iVar2 == 2) || (iVar2 == 6)) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 9;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
  }
  else {
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) {
      uVar3 = 0x3b;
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
      uVar3 = overlay_1_t1_clock_800d4140();
      *(undefined4 *)(_DAT_800bce60 + 0x968) = uVar3;
      overlay_1_entry_800d4158();
      uVar3 = 0x59;
    }
    func_0x8002db4c(uVar3);
  }
  return;
}



/* 800d0dc8 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d0dc8(void)

{
  short *psVar1;
  int iVar2;
  
  iVar2 = DAT_800dd9d0;
  psVar1 = (short *)(DAT_800dd9d0 + 0x4e);
  *(undefined4 *)(DAT_800dd9d0 + 0x48) = 0;
  *(short *)(iVar2 + 0x4e) = *psVar1 + 1;
  overlay_1_entry_800da77c(0x14);
  overlay_1_entry_800da828(0x100056);
  overlay_1_entry_800da9a8(1,0x24);
  overlay_1_entry_800da9a8(4,0x16);
  overlay_1_entry_800dc028(1);
  *(undefined *)(DAT_800dd9d0 + 0xd2) = 0;
  overlay_1_entry_800dbf6c(0x40,0x32,1,0);
  overlay_1_entry_800da49c(0x1f);
  return;
}



/* 800d0e54 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800d0e54(void)

{
  int iVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar3 = overlay_1_t1_card_status_800d3d90(*(undefined *)(DAT_800dd9d0 + 0x5a));
  iVar1 = DAT_800dd9d0;
  if ((iVar3 == 2) || (iVar3 == 6)) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 9;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
    overlay_1_entry_800dc028(0);
  }
  else {
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) {
      if (*(byte *)(DAT_800dd9d0 + 0x5d) < 2) {
        *(byte *)(DAT_800dd9d0 + 0x5d) = *(byte *)(DAT_800dd9d0 + 0x5d) + 1;
      }
      else {
        *(undefined *)(DAT_800dd9d0 + 0x5d) = 0;
      }
      func_0x8002db4c(0x3d);
    }
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
      cVar2 = *(char *)(DAT_800dd9d0 + 0x5d) + -1;
      if (*(char *)(DAT_800dd9d0 + 0x5d) == '\0') {
        cVar2 = '\x02';
      }
      *(char *)(DAT_800dd9d0 + 0x5d) = cVar2;
      func_0x8002db4c(0x3d);
    }
    overlay_1_entry_800da9a8(6,*(char *)(DAT_800dd9d0 + 0x5d) != '\0');
    overlay_1_entry_800da9a8(7,*(char *)(DAT_800dd9d0 + 0x5d) != '\x01');
    overlay_1_entry_800da9a8(8,*(char *)(DAT_800dd9d0 + 0x5d) != '\x02');
    iVar1 = DAT_800dd9d0;
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x40) == 0) {
      if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) == 0) {
        return;
      }
      *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0xb;
      *(undefined2 *)(iVar1 + 0x4e) = 0;
      overlay_1_entry_800dc028(0);
      uVar4 = 0x3b;
    }
    else {
      iVar3 = overlay_1_entry_800d5a38(*(undefined *)(DAT_800dd9d0 + 0x5d));
      iVar1 = DAT_800dd9d0;
      if (iVar3 == 0) {
        *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0x12;
        *(undefined *)(iVar1 + 0xd2) = 1;
      }
      else {
        *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0x11;
      }
      uVar4 = 0x59;
      *(undefined2 *)(DAT_800dd9d0 + 0x4e) = 0;
    }
    func_0x8002db4c(uVar4);
  }
  return;
}



/* 800d1080 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d1080(void)

{
  *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  overlay_1_entry_800da77c(0x15);
  overlay_1_entry_800da828(0x200056);
  overlay_1_entry_800da9a8(1,0x26);
  overlay_1_entry_800da9a8(4,0x18);
  overlay_1_entry_800da838(*(byte *)(DAT_800dd9d0 + 0x5d) + 6,1,0,10);
  overlay_1_entry_800dc028(2);
  overlay_1_entry_800da49c(0x21);
  return;
}



/* 800d1108 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800d1108(void)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar3 = overlay_1_t1_card_status_800d3d90(*(undefined *)(DAT_800dd9d0 + 0x5a));
  iVar2 = DAT_800dd9d0;
  if ((iVar3 == 2) || (iVar3 == 6)) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 9;
    *(undefined2 *)(iVar2 + 0x4e) = 0;
    overlay_1_entry_800dc028(0);
    return;
  }
  overlay_1_entry_800da9a8(6,*(char *)(DAT_800dd9d0 + 0x5d) != '\0');
  overlay_1_entry_800da9a8(7,*(char *)(DAT_800dd9d0 + 0x5d) != '\x01');
  overlay_1_entry_800da9a8(8,*(char *)(DAT_800dd9d0 + 0x5d) != '\x02');
  iVar2 = DAT_800dd9d0;
  if ((*(uint *)(_DAT_800bce60 + 300) & 0x40) == 0) {
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) == 0) goto LAB_800d1278;
    bVar1 = *(byte *)(DAT_800dd9d0 + 0x5d);
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0x10;
    *(undefined2 *)(iVar2 + 0x4e) = 0;
    overlay_1_entry_800da838(bVar1 + 6,0,0,0);
    uVar4 = 0x3b;
  }
  else {
    bVar1 = *(byte *)(DAT_800dd9d0 + 0x5d);
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0x12;
    *(undefined2 *)(iVar2 + 0x4e) = 0;
    overlay_1_entry_800da838(bVar1 + 6,0,0,0);
    uVar4 = 0x59;
  }
  func_0x8002db4c(uVar4);
LAB_800d1278:
  *(int *)(DAT_800dd9d0 + 0x48) = *(int *)(DAT_800dd9d0 + 0x48) + 1;
  return;
}



/* 800d12a4 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800d12a4(void)

{
  undefined4 uVar1;
  
  *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  overlay_1_entry_800da9a8(1,0x27);
  overlay_1_entry_800da9a8(4,0x18);
  uVar1 = overlay_1_t1_clock_800d4140();
  *(undefined4 *)(_DAT_800bce60 + 0x968) = uVar1;
  overlay_1_entry_800d4158();
  return;
}



/* 800d1300 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d1300(void)

{
  int iVar1;
  
  iVar1 = overlay_1_t1_save_dir_800d6f04(*(undefined *)(DAT_800dd9d0 + 0x5a),*(undefined *)(DAT_800dd9d0 + 0x5d),1);
  if (iVar1 == -1) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 2;
    overlay_1_entry_800da9a8(1,0x28);
    overlay_1_entry_800da828(0x20016);
    overlay_1_entry_800da49c(0x23);
    overlay_1_entry_800dc028(0);
  }
  if (iVar1 == 1) {
    overlay_1_entry_800d4158();
    overlay_1_t1_pilot_serialise_800d41c8();
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  }
  return;
}



/* 800d13b8 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800d13b8(void)

{
  short *psVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = overlay_1_t1_save_pilot_800d713c(*(undefined *)(DAT_800dd9d0 + 0x5a),*(undefined *)(DAT_800dd9d0 + 0x5d),6,1);
  if (iVar3 == -1) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
    overlay_1_entry_800da9a8(1,0x28);
    overlay_1_entry_800da828(0x20056);
    overlay_1_entry_800da49c(0x23);
    overlay_1_entry_800dc028(0);
  }
  iVar2 = DAT_800dd9d0;
  if (iVar3 == 1) {
    psVar1 = (short *)(DAT_800dd9d0 + 0x4e);
    *(undefined4 *)(DAT_800dd9d0 + 0x88) = 0x78;
    *(short *)(iVar2 + 0x4e) = *psVar1 + 2;
    overlay_1_t1_stats_reset_800da1b8();
    iVar3 = DAT_800dd9d0;
    *(undefined2 *)(_DAT_800bce60 + 0x954) = 2;
    *(undefined2 *)(iVar3 + 0x10) = 0;
    overlay_1_entry_800da49c(0x24);
  }
  return;
}



/* 800d1488 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800d1488(void)

{
  undefined2 uVar1;
  int iVar2;
  
  iVar2 = overlay_1_t1_card_status_800d3d90(*(undefined *)(DAT_800dd9d0 + 0x5a));
  if ((iVar2 == 2) || (iVar2 == 6)) {
    uVar1 = 9;
  }
  else {
    overlay_1_entry_800da9a8(1,0x28);
    iVar2 = DAT_800dd9d0;
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) {
      *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0x13;
      *(undefined2 *)(iVar2 + 0x4e) = 0;
      overlay_1_t1_stats_reset_800da1b8();
      iVar2 = DAT_800dd9d0;
      *(undefined2 *)(_DAT_800bce60 + 0x954) = 2;
      *(undefined2 *)(iVar2 + 0x10) = 0;
      return;
    }
    uVar1 = 0xb;
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) == 0) {
      return;
    }
  }
  iVar2 = DAT_800dd9d0;
  *(undefined2 *)(DAT_800dd9d0 + 0x4c) = uVar1;
  *(undefined2 *)(iVar2 + 0x4e) = 0;
  return;
}



/* 800d1554 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800d1554(void)

{
  int iVar1;
  
  overlay_1_entry_800da9a8(1,0x2a);
  iVar1 = DAT_800dd9d0;
  if ((*(int *)(DAT_800dd9d0 + 0x88) < 0) || ((*(uint *)(_DAT_800bce60 + 300) & 0x30) != 0)) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0x13;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
  }
  else {
    *(int *)(DAT_800dd9d0 + 0x88) = *(int *)(DAT_800dd9d0 + 0x88) + -1;
  }
  return;
}



/* 800d15c4 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800d15c4(void)

{
  short *psVar1;
  int iVar2;
  
  iVar2 = DAT_800dd9d0;
  psVar1 = (short *)(DAT_800dd9d0 + 0x4e);
  *(undefined4 *)(DAT_800dd9d0 + 0xd4) = 0;
  *(short *)(iVar2 + 0x4e) = *psVar1 + 1;
  *(undefined2 *)(_DAT_800bce60 + 0x38c) = 1;
  overlay_1_entry_800dbf6c(0x6f,0x96,0,1);
  return;
}



/* 800d1618 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d1618(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = func_0x8002b504();
  if (iVar2 == 0) {
    overlay_1_entry_800da9a8(1,0x49);
  }
  iVar1 = DAT_800dd9d0;
  if ((iVar2 == 3) || (iVar2 == 1)) {
    *(undefined2 *)(DAT_800dd9d0 + 0xc) = 6;
    *(undefined2 *)(iVar1 + 0xe) = 0;
  }
  else if ((iVar2 == 4) || ((iVar2 == -1 || (iVar2 == 2)))) {
    overlay_1_entry_800da9a8(1,*(int *)(DAT_800dd9d0 + 0xd4) + 0x46);
    func_0x8002b428();
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
    overlay_1_entry_800da49c(0x25);
  }
  return;
}



/* 800d16d4 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d16d4(void)

{
  int iVar1;
  
  overlay_1_entry_800da828(0x400036);
  overlay_1_entry_800da9a8(4,4);
  overlay_1_entry_800dc028(0);
  iVar1 = func_0x8002b528();
  if (iVar1 == 3) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  }
  return;
}



/* 800d1738 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d1738(void)

{
  int iVar1;
  
  iVar1 = func_0x8002b528();
  if (iVar1 == 1) {
    overlay_1_entry_800da9a8(1,0x49);
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + -2;
    overlay_1_entry_800da49c(0x26);
    *(undefined4 *)(DAT_800dd9d0 + 0xd4) = 0x1f;
  }
  return;
}



/* 800d1798 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d1798(void)

{
  int iVar1;
  
  iVar1 = DAT_800dd9d0;
  *(undefined4 *)(DAT_800dd9d0 + 0x48) = 0;
  *(undefined2 *)(iVar1 + 0x10) = 0;
  *(undefined2 *)(iVar1 + 0xe) = 1;
  DAT_800dda30 = (undefined *)func_0x80027410(4);
  *DAT_800dda30 = 0;
  DAT_800dda30[1] = 0;
  *(undefined *)(DAT_800dd9d0 + 0xd2) = 0;
  iVar1 = DAT_800dd9d0;
  *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0;
  *(undefined2 *)(iVar1 + 0x4e) = 0;
  overlay_1_entry_800d51fc();
  overlay_1_t1_card_states_reset_800d5290();
  overlay_1_o1_empty_5548_800d5548();
  return;
}



/* 800d181c */
/* upstream candidate. switch dispatch */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_t1_new_run_800d181c(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined uVar4;
  undefined4 uVar5;
  
  iVar1 = func_0x8002b504();
  iVar2 = _DAT_800bce60;
  if (iVar1 == 0) {
    *(undefined4 *)(_DAT_800bce60 + 300) = 0;
    *(undefined4 *)(iVar2 + 0x128) = 0;
  }
  switch((int)((*(ushort *)(DAT_800dd9d0 + 0x4c) - 1) * 0x10000) >> 0x10) {
  case 0:
  case 2:
  case 6:
  case 7:
  case 8:
  case 9:
    iVar1 = *(int *)(_DAT_800bce60 + 0x20);
    iVar2 = iVar1;
    if (iVar1 < 0) {
      iVar2 = iVar1 + 0x3f;
    }
    uVar3 = 0xf9;
    uVar5 = 0x169;
    break;
  case 1:
  case 10:
    iVar1 = *(int *)(_DAT_800bce60 + 0x20);
    iVar2 = iVar1;
    if (iVar1 < 0) {
      iVar2 = iVar1 + 0x3f;
    }
    uVar3 = 0x46;
    uVar5 = 0x19a;
    break;
  case 3:
    iVar1 = *(int *)(_DAT_800bce60 + 0x20);
    iVar2 = iVar1;
    if (iVar1 < 0) {
      iVar2 = iVar1 + 0x3f;
    }
    uVar3 = 0x3a;
    uVar5 = 0x172;
    break;
  default:
    goto switchD_800d1888_caseD_4;
  }
  uVar3 = overlay_1_t1_logo_800d9a08(uVar3,uVar5,(iVar1 + (iVar2 >> 6) * -0x40) * 0x40,
                       *(undefined4 *)(DAT_800dd9d0 + 8));
  *(undefined4 *)(DAT_800dd9d0 + 8) = uVar3;
switchD_800d1888_caseD_4:
  (**(code **)((&PTR_PTR_FUN_800dd598)[*(short *)(DAT_800dd9d0 + 0x4c)] +
              *(short *)(DAT_800dd9d0 + 0x4e) * 4))();
  overlay_1_entry_800dbfe4();
  overlay_1_t1_new_flags_800dc098(1,*(undefined *)(DAT_800dd9d0 + 0xd2));
  overlay_1_entry_800da9a8(0x11,*(undefined *)(DAT_800dd9d0 + 0xd0));
  uVar4 = 2;
  if (*(char *)(DAT_800dd9d0 + 0xd1) != '\x01') {
    uVar4 = *(undefined *)(DAT_800dd9d0 + 0x5a);
  }
  overlay_1_entry_800da9a8(0x10,uVar4);
  overlay_1_entry_800da9a8(3,*(undefined4 *)(_DAT_800bce60 + 0x394));
  overlay_1_entry_800da9a8(5,(*(uint *)(_DAT_800bce60 + 0x124) & 0x10) != 0);
  iVar2 = func_0x8002c580(1);
  if (iVar2 == 0) {
    func_0x8002c8d8(DAT_800dd9d0 + 0x7c,1,0);
  }
  return;
}



/* 800d1a5c */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_card_selection_fade_begin_800d1a5c(void)

{
  overlay_1_entry_800da838(2,1,0,0x3c);
  overlay_1_entry_800da838(4,1,0,0x3c);
  overlay_1_entry_800da838(9,1,0,0x3c);
  *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  overlay_1_entry_800da9a8(1,7);
  overlay_1_entry_800da9a8(4,5);
  return;
}



/* 800d1adc */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_card_initial_poll_finish_800d1adc(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = overlay_1_t1_card_status_800d3d90(0);
  iVar3 = overlay_1_t1_card_status_800d3d90(1);
  iVar1 = DAT_800dd9d0;
  if ((iVar2 != 0) && (iVar3 != 0)) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 1;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
  }
  return;
}



/* 800d1b2c */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_unavailable_card_menu_begin_800d1b2c(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = overlay_1_t1_card_status_800d3d90(0);
  iVar3 = overlay_1_t1_card_status_800d3d90(1);
  iVar1 = DAT_800dd9d0;
  if (((iVar2 == 2) || (iVar2 == 6)) && ((iVar3 == 2 || (iVar3 == 6)))) {
    overlay_1_entry_800da77c(8);
    overlay_1_entry_800da828(0x13e);
    overlay_1_entry_800da838(4,1,0,0x3c);
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
    overlay_1_entry_800da9a8(1,2);
    overlay_1_entry_800da9a8(6,2);
    overlay_1_entry_800da9a8(7,2);
    overlay_1_entry_800da49c(3);
    *(undefined *)(DAT_800dd9d0 + 0xd0) = 1;
    overlay_1_entry_800da9a8(4,5);
  }
  else {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 2;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
  }
  return;
}



/* 800d1c18 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_cards_unavailable_poll_800d1c18(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = overlay_1_t1_card_status_800d3d90(0);
  iVar3 = overlay_1_t1_card_status_800d3d90(1);
  iVar1 = DAT_800dd9d0;
  if (((iVar2 == 2) || (iVar2 == 6)) && ((iVar3 == 2 || (iVar3 == 6)))) {
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) {
      *(undefined2 *)(DAT_800dd9d0 + 0xc) = 2;
      *(undefined2 *)(iVar1 + 0xe) = 0;
      overlay_1_entry_800da828(0x9e);
      func_0x8002db4c(0x59);
      *(undefined *)(DAT_800dd9d0 + 0xd0) = 0;
    }
  }
  else {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
    *(undefined *)(iVar1 + 0xd0) = 0;
    overlay_1_entry_800da9a8(1,7);
    overlay_1_entry_800da9a8(4,5);
  }
  return;
}



/* 800d1cf0 */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_saved_account_chooser_begin_800d1cf0(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = overlay_1_t1_card_status_800d3d90(0);
  iVar2 = overlay_1_t1_card_status_800d3d90(1);
  *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  overlay_1_entry_800da77c(8);
  overlay_1_entry_800da828(0x13e);
  overlay_1_entry_800da838(4,1,0,0x3c);
  overlay_1_entry_800da9a8(1,3);
  overlay_1_entry_800da9a8(4,2);
  overlay_1_entry_800da49c(4);
  *(undefined *)(DAT_800dd9d0 + 0xd1) = 0;
  if (iVar1 == 5) {
    if (iVar2 != 5) {
      *(undefined *)(DAT_800dd9d0 + 0x5a) = 0;
    }
  }
  else if (iVar2 == 5) {
    *(undefined *)(DAT_800dd9d0 + 0x5a) = 1;
  }
  return;
}



/* 800d1dcc */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_saved_card_choice_800d1dcc(void)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = overlay_1_t1_card_status_800d3d90(0);
  iVar4 = overlay_1_t1_card_status_800d3d90(1);
  iVar2 = DAT_800dd9d0;
  if (((iVar3 == 2) || (iVar3 == 6)) && ((iVar4 == 2 || (iVar4 == 6)))) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 1;
    *(undefined2 *)(iVar2 + 0x4e) = 0;
    overlay_1_entry_800da838(2,1,0,0x14);
    overlay_1_entry_800da838(1,3,0xffffffff,0xffffffff);
    *(undefined *)(DAT_800dd9d0 + 0xd1) = 1;
  }
  else {
    bVar1 = *(byte *)(DAT_800dd9d0 + 0x5a);
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 3) != 0) {
      *(byte *)(DAT_800dd9d0 + 0x5a) = bVar1 ^ 1;
    }
    if (((iVar3 == 0) || (iVar3 == 2)) || (iVar3 == 6)) {
      *(undefined *)(DAT_800dd9d0 + 0x5a) = 1;
    }
    if (((iVar4 == 0) || (iVar4 == 2)) || (iVar4 == 6)) {
      *(undefined *)(DAT_800dd9d0 + 0x5a) = 0;
    }
    if (*(byte *)(DAT_800dd9d0 + 0x5a) != bVar1) {
      func_0x8002db4c(0x3d);
    }
    if (*(char *)(DAT_800dd9d0 + 0x5a) == '\0') {
      overlay_1_entry_800da9a8(6,0);
      overlay_1_entry_800da9a8(7,1);
    }
    if (*(char *)(DAT_800dd9d0 + 0x5a) == '\x01') {
      overlay_1_entry_800da9a8(6,1);
      overlay_1_entry_800da9a8(7,0);
    }
    if (((iVar3 == 0) || (iVar3 == 2)) || (iVar3 == 6)) {
      overlay_1_entry_800da9a8(6,2);
    }
    if (((iVar4 == 0) || (iVar4 == 2)) || (iVar4 == 6)) {
      overlay_1_entry_800da9a8(7,2);
    }
    iVar2 = DAT_800dd9d0;
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) {
      if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) {
        *(undefined2 *)(DAT_800dd9d0 + 0xc) = 2;
        *(undefined2 *)(iVar2 + 0xe) = 0;
        overlay_1_entry_800da828(0xbe);
        func_0x8002db4c(0x3b);
      }
    }
    else {
      *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 3;
      *(undefined2 *)(iVar2 + 0x4e) = 0;
      func_0x8002db4c(0x59);
      overlay_1_entry_800da9a8(4,5);
    }
  }
  return;
}



/* 800d202c */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_card_missing_prompt_begin_800d202c(void)

{
  int iVar1;
  
  iVar1 = overlay_1_t1_card_status_800d3d90(*(undefined *)(DAT_800dd9d0 + 0x5a));
  overlay_1_entry_800da9a8(1,7);
  if (iVar1 == 1) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
    overlay_1_entry_800da9a8(1,4);
    overlay_1_entry_800da49c(6);
    *(undefined *)(DAT_800dd9d0 + 0xd0) = 1;
  }
  else {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 4;
  }
  return;
}



/* 800d20bc */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_card_missing_prompt_poll_800d20bc(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = overlay_1_t1_card_status_800d3d90(*(undefined *)(DAT_800dd9d0 + 0x5a));
  iVar2 = DAT_800dd9d0;
  if ((iVar1 == 2) || (iVar1 == 6)) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0;
    *(undefined2 *)(iVar2 + 0x4e) = 0;
  }
  else {
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) == 0) {
      return;
    }
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0;
    *(undefined2 *)(iVar2 + 0x4e) = 0;
    func_0x8002db4c(0x59);
    iVar2 = DAT_800dd9d0;
  }
  *(undefined *)(iVar2 + 0xd0) = 0;
  return;
}



/* 800d2154 */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_card_format_prompt_begin_800d2154(void)

{
  int iVar1;
  
  iVar1 = overlay_1_t1_card_status_800d3d90(*(undefined *)(DAT_800dd9d0 + 0x5a));
  if (iVar1 == 3) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
    overlay_1_entry_800da9a8(1,5);
    overlay_1_entry_800da49c(7);
    *(undefined *)(DAT_800dd9d0 + 0xd0) = 1;
  }
  else {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 5;
  }
  return;
}



/* 800d21d0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_card_format_prompt_poll_800d21d0(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = overlay_1_t1_card_status_800d3d90(*(undefined *)(DAT_800dd9d0 + 0x5a));
  iVar2 = DAT_800dd9d0;
  if ((iVar1 == 2) || (iVar1 == 6)) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0;
    *(undefined2 *)(iVar2 + 0x4e) = 0;
  }
  else {
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) == 0) {
      return;
    }
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0;
    *(undefined2 *)(iVar2 + 0x4e) = 0;
    func_0x8002db4c(0x59);
    iVar2 = DAT_800dd9d0;
  }
  *(undefined *)(iVar2 + 0xd0) = 0;
  return;
}



/* 800d2268 */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_card_empty_prompt_begin_800d2268(void)

{
  int iVar1;
  
  iVar1 = overlay_1_t1_card_status_800d3d90(*(undefined *)(DAT_800dd9d0 + 0x5a));
  if (iVar1 == 4) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
    overlay_1_entry_800da9a8(1,6);
    overlay_1_entry_800da49c(8);
    *(undefined *)(DAT_800dd9d0 + 0xd0) = 1;
  }
  else {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 6;
  }
  return;
}



/* 800d22e4 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_card_empty_prompt_poll_800d22e4(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = overlay_1_t1_card_status_800d3d90(*(undefined *)(DAT_800dd9d0 + 0x5a));
  iVar2 = DAT_800dd9d0;
  if ((iVar1 == 2) || (iVar1 == 6)) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0;
    *(undefined2 *)(iVar2 + 0x4e) = 0;
  }
  else {
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) == 0) {
      return;
    }
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 2;
    *(undefined2 *)(iVar2 + 0x4e) = 0;
    func_0x8002db4c(0x59);
    iVar2 = DAT_800dd9d0;
  }
  *(undefined *)(iVar2 + 0xd0) = 0;
  return;
}



/* 800d237c */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_card_creation_begin_800d237c(void)

{
  *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  overlay_1_entry_800da9a8(1,7);
  overlay_1_entry_800d51fc();
  overlay_1_t1_card_states_reset_800d5290();
  overlay_1_o1_empty_5548_800d5548();
  return;
}



/* 800d23cc */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_save_directory_read_poll_800d23cc(void)

{
  int iVar1;
  
  iVar1 = overlay_1_t1_save_read_dir_800d6604(*(undefined *)(DAT_800dd9d0 + 0x5a),1);
  if (iVar1 == -1) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 2;
    overlay_1_entry_800da9a8(1,0xe);
    overlay_1_entry_800da49c(6);
  }
  if (iVar1 == 2) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 2;
    overlay_1_entry_800da9a8(1,8);
    overlay_1_entry_800da49c(6);
  }
  if (iVar1 == 1) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  }
  return;
}



/* 800d248c */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_save_pilots_read_poll_800d248c(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = overlay_1_t1_save_read_pilots_800d6814(*(undefined *)(DAT_800dd9d0 + 0x5a),1);
  if (iVar2 == -1) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
    overlay_1_entry_800da9a8(1,0xe);
    overlay_1_entry_800da49c(6);
    *(undefined *)(DAT_800dd9d0 + 0xd0) = 1;
  }
  if (iVar2 == 2) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
    overlay_1_entry_800da9a8(1,8);
    overlay_1_entry_800da49c(6);
    *(undefined *)(DAT_800dd9d0 + 0xd0) = 1;
  }
  iVar1 = DAT_800dd9d0;
  if (iVar2 == 1) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 7;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
  }
  return;
}



/* 800d255c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_card_save_prompt_poll_800d255c(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = overlay_1_t1_card_status_800d3d90(*(undefined *)(DAT_800dd9d0 + 0x5a));
  *(undefined *)(DAT_800dd9d0 + 0xd0) = 1;
  iVar2 = DAT_800dd9d0;
  if ((iVar1 == 2) || (iVar1 == 6)) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0;
    *(undefined2 *)(iVar2 + 0x4e) = 0;
  }
  else {
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) == 0) {
      return;
    }
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 2;
    *(undefined2 *)(iVar2 + 0x4e) = 0;
    func_0x8002db4c(0x59);
    iVar2 = DAT_800dd9d0;
  }
  *(undefined *)(iVar2 + 0xd0) = 0;
  return;
}



/* 800d2600 */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_save_progress_panel_begin_800d2600(void)

{
  short sVar1;
  int iVar2;
  
  iVar2 = DAT_800dd9d0;
  sVar1 = *(short *)(DAT_800dd9d0 + 0x4e);
  *(undefined4 *)(DAT_800dd9d0 + 0x48) = 0;
  *(undefined *)(iVar2 + 0xd3) = 0;
  *(short *)(iVar2 + 0x4e) = sVar1 + 1;
  overlay_1_entry_800da828(0xbe);
  overlay_1_entry_800da838(1,1,0,0x14);
  overlay_1_entry_800da838(2,3,0xffffffff,0xffffffff);
  overlay_1_entry_800da838(4,3,0xffffffff,0xffffffff);
  overlay_1_entry_800da838(9,3,0xffffffff,0xffffffff);
  overlay_1_entry_800da838(1,1,0,0x3c);
  overlay_1_entry_800da838(5,1,0,0x3c);
  overlay_1_entry_800da838(10,1,0,0x3c);
  overlay_1_entry_800dc028(1);
  overlay_1_entry_800da9a8(1,9);
  overlay_1_entry_800da9a8(4,3);
  overlay_1_entry_800da49c(9);
  return;
}



/* 800d2608 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d2608(void)

{
  int in_v0;
  
  *(undefined4 *)(in_v0 + 0x48) = 0;
  *(undefined *)(in_v0 + 0xd3) = 0;
  *(short *)(in_v0 + 0x4e) = *(short *)(in_v0 + 0x4e) + 1;
  overlay_1_entry_800da828(0xbe);
  overlay_1_entry_800da838(1,1,0,0x14);
  overlay_1_entry_800da838(2,3,0xffffffff,0xffffffff);
  overlay_1_entry_800da838(4,3,0xffffffff,0xffffffff);
  overlay_1_entry_800da838(9,3,0xffffffff,0xffffffff);
  overlay_1_entry_800da838(1,1,0,0x3c);
  overlay_1_entry_800da838(5,1,0,0x3c);
  overlay_1_entry_800da838(10,1,0,0x3c);
  overlay_1_entry_800dc028(1);
  overlay_1_entry_800da9a8(1,9);
  overlay_1_entry_800da9a8(4,3);
  overlay_1_entry_800da49c(9);
  return;
}



/* 800d26f0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_saved_pilot_choice_800d26f0(void)

{
  int iVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  
  iVar3 = overlay_1_t1_card_status_800d3d90(*(undefined *)(DAT_800dd9d0 + 0x5a));
  iVar4 = overlay_1_entry_800d5c80();
  iVar1 = DAT_800dd9d0;
  if ((iVar3 == 2) || (iVar3 == 6)) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
    overlay_1_entry_800dc028(0);
  }
  else {
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) {
      if (*(byte *)(DAT_800dd9d0 + 0x5d) < 2) {
        *(byte *)(DAT_800dd9d0 + 0x5d) = *(byte *)(DAT_800dd9d0 + 0x5d) + 1;
      }
      else {
        *(undefined *)(DAT_800dd9d0 + 0x5d) = 0;
      }
      func_0x8002db4c(0x3d);
    }
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
      cVar2 = *(char *)(DAT_800dd9d0 + 0x5d) + -1;
      if (*(char *)(DAT_800dd9d0 + 0x5d) == '\0') {
        cVar2 = '\x02';
      }
      *(char *)(DAT_800dd9d0 + 0x5d) = cVar2;
      func_0x8002db4c(0x3d);
    }
    overlay_1_entry_800da9a8(6,*(char *)(DAT_800dd9d0 + 0x5d) != '\0');
    overlay_1_entry_800da9a8(7,*(char *)(DAT_800dd9d0 + 0x5d) != '\x01');
    overlay_1_entry_800da9a8(8,*(char *)(DAT_800dd9d0 + 0x5d) != '\x02');
    iVar1 = DAT_800dd9d0;
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) {
      if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) == 0) {
        return;
      }
      *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 2;
      *(undefined2 *)(iVar1 + 0x4e) = 0;
      overlay_1_entry_800da838(2,1,0,0x14);
      overlay_1_entry_800da838(1,3,0xffffffff,0xffffffff);
      overlay_1_entry_800dc028(0);
      uVar5 = 0x3b;
    }
    else {
      if ((iVar4 >> (*(byte *)(DAT_800dd9d0 + 0x5d) & 0x1f) & 1U) != 0) {
        *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 8;
        *(undefined2 *)(iVar1 + 0x4e) = 0;
        func_0x8002db4c(0x59);
        overlay_1_entry_800da9a8(4,5);
        return;
      }
      uVar5 = 0x30;
    }
    func_0x8002db4c(uVar5);
  }
  return;
}



/* 800d2954 */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_account_command_begin_800d2954(void)

{
  *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  overlay_1_entry_800da9a8(1,0xc);
  overlay_1_entry_800da49c(0xc);
  return;
}



/* 800d2994 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_saved_pilot_load_800d2994(void)

{
  int iVar1;
  
  overlay_1_o1_save_slot_load_800d47b8(*(undefined *)(DAT_800dd9d0 + 0x5d));
  overlay_1_o1_pilot_load_800d4808(DAT_800dd9d0 + 0x5f);
  iVar1 = DAT_800dd9d0;
  *(uint *)(_DAT_800bce60 + 0x964) = *(uint *)(_DAT_800bce60 + 0x964) & 0xfffffffe;
  *(short *)(iVar1 + 0x4e) = *(short *)(iVar1 + 0x4e) + 1;
  return;
}



/* 800d29fc */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_save_profiles_read_poll_800d29fc(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = overlay_1_o1_card_profiles_read_800d6ab4(*(undefined *)(DAT_800dd9d0 + 0x5a),*(undefined *)(DAT_800dd9d0 + 0x5d),1);
  if (iVar2 == -1) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
    overlay_1_entry_800da9a8(1,0xe);
    overlay_1_entry_800da49c(0xd);
    *(undefined *)(DAT_800dd9d0 + 0xd0) = 1;
    overlay_1_entry_800dc028(0);
  }
  if (iVar2 == 2) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
    overlay_1_entry_800da9a8(1,8);
    overlay_1_entry_800da49c(6);
    *(undefined *)(DAT_800dd9d0 + 0xd0) = 1;
  }
  iVar1 = DAT_800dd9d0;
  if (iVar2 == 1) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 9;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
    overlay_1_entry_800da49c(10);
    overlay_1_entry_800dc028(0);
  }
  return;
}



/* 800d2ae8 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_save_dialog_choice_800d2ae8(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = overlay_1_t1_card_status_800d3d90(*(undefined *)(DAT_800dd9d0 + 0x5a));
  *(undefined *)(DAT_800dd9d0 + 0xd0) = 1;
  iVar1 = DAT_800dd9d0;
  if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 2;
    *(undefined2 *)(iVar1 + 0x4e) = 0;
    func_0x8002db4c(0x59);
    *(undefined *)(DAT_800dd9d0 + 0xd0) = 0;
    overlay_1_entry_800dc028(0);
  }
  iVar1 = DAT_800dd9d0;
  if ((iVar2 == 2) || (iVar2 == 6)) {
    *(undefined2 *)(DAT_800dd9d0 + 0xc) = 2;
    *(undefined2 *)(iVar1 + 0xe) = 0;
    *(undefined *)(iVar1 + 0xd0) = 0;
    overlay_1_entry_800dc028(0);
  }
  return;
}



/* 800d2ba0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool overlay_1_o1_mission_feature_complete_800d2ba0(void)

{
  if ((((byte)(*(byte *)(_DAT_800bce60 + 0xcf2) |
              *(byte *)(_DAT_800bce60 + 0xcb6) |
              *(byte *)(_DAT_800bce60 + 0xc3e) | *(byte *)(_DAT_800bce60 + 0xc7a)) != 0) &&
      ((byte)(*(byte *)(_DAT_800bce60 + 0xcf7) |
             *(byte *)(_DAT_800bce60 + 0xcbb) |
             *(byte *)(_DAT_800bce60 + 0xc43) | *(byte *)(_DAT_800bce60 + 0xc7f)) != 0)) &&
     ((byte)(*(byte *)(_DAT_800bce60 + 0xce2) |
            *(byte *)(_DAT_800bce60 + 0xca6) |
            *(byte *)(_DAT_800bce60 + 0xc2e) | *(byte *)(_DAT_800bce60 + 0xc6a)) != 0)) {
    if ((byte)(*(byte *)(_DAT_800bce60 + 0xd05) |
              *(byte *)(_DAT_800bce60 + 0xcc9) |
              *(byte *)(_DAT_800bce60 + 0xc51) | *(byte *)(_DAT_800bce60 + 0xc8d)) != 0) {
      return (byte)(*(byte *)(_DAT_800bce60 + 0xd00) |
                   *(byte *)(_DAT_800bce60 + 0xcc4) |
                   *(byte *)(_DAT_800bce60 + 0xc4c) | *(byte *)(_DAT_800bce60 + 0xc88)) != 0;
    }
    return false;
  }
  return false;
}



/* 800d2c84 */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_profile_details_800d2c84(undefined param_1,char param_2)

{
  undefined4 uVar1;
  int iVar2;
  char *pcVar3;
  
  overlay_1_t1_prim_mode_800d7d08(4);
  overlay_1_entry_800d7c88(2);
  overlay_1_entry_800d7ce4(1,10,0x14);
  uVar1 = overlay_1_t1_fade_value_800da8bc(0xf);
  overlay_1_entry_800d7cd4(uVar1);
  overlay_1_entry_800d7c60(0x80,0x80,0x80);
  overlay_1_entry_800d7c40(0x40,0x32);
  uVar1 = overlay_1_entry_800d5970(0);
  overlay_1_t1_printf_800d8aa0(uVar1);
  overlay_1_t1_prim_mode_800d7d08(3);
  if (param_2 == '\x06') {
    overlay_1_entry_800d7c40(0x8c,0x147);
    pcVar3 = s_new_file_800cc038;
  }
  else if (param_2 == '\a') {
    overlay_1_entry_800d7c40(0x8c,0x147);
    pcVar3 = s_simulation_800cc044;
  }
  else {
    iVar2 = overlay_1_o1_save_flag_test_800d59c0(param_1,param_2);
    if (iVar2 == 0) {
      overlay_1_entry_800d7c40(0x8c,0x147);
      pcVar3 = s_no_data_800cc070;
    }
    else {
      overlay_1_entry_800d7c40(0x6a,0x118);
      uVar1 = overlay_1_o1_card_secondary_type_800d5bf4(param_2);
      overlay_1_t1_printf_800d8aa0(uVar1);
      overlay_1_entry_800d7c40(0x6a,0x140);
      overlay_1_t1_printf_800d8aa0(s_level_800cc050);
      overlay_1_entry_800d7c40(0x96,0x140);
      uVar1 = overlay_1_o1_card_account_type_800d5a70(param_2);
      overlay_1_t1_printf_800d8aa0(uVar1);
      overlay_1_entry_800d7c40(0x6a,0x154);
      overlay_1_t1_printf_800d8aa0(&DAT_800cc058);
      overlay_1_entry_800d7c40(0x96,0x154);
      uVar1 = overlay_1_o1_profile_time_text_800d5ac8(param_2);
      overlay_1_t1_printf_800d8aa0(uVar1);
      overlay_1_entry_800d7c40(0x6a,0x168);
      overlay_1_t1_printf_800d8aa0(&DAT_800cc060);
      overlay_1_entry_800d7c40(0x96,0x168);
      uVar1 = overlay_1_o1_card_profile_type_800d5c2c(param_2);
      overlay_1_t1_printf_800d8aa0(uVar1);
      overlay_1_entry_800d7c40(0x6a,0x17c);
      overlay_1_t1_printf_800d8aa0(s_control_800cc068);
      overlay_1_entry_800d7c40(0x96,0x17c);
      pcVar3 = (char *)overlay_1_o1_save_route_800d5cc0(param_1);
    }
  }
  overlay_1_t1_printf_800d8aa0(pcVar3);
  return;
}



/* 800d2e74 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_rank_menu_begin_800d2e74(void)

{
  short *psVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  
  overlay_1_entry_800da828(0x21e);
  overlay_1_entry_800da77c(9);
  overlay_1_entry_800da838(1,1,0,0x14);
  overlay_1_entry_800da838(0xf,1,0,0x14);
  overlay_1_entry_800da9a8(1,10);
  iVar5 = DAT_800dd9d0;
  uVar4 = 0;
  psVar1 = (short *)(DAT_800dd9d0 + 0x4e);
  *(undefined *)(DAT_800dd9d0 + 0xd3) = 1;
  *(short *)(iVar5 + 0x4e) = *psVar1 + 1;
  iVar5 = 6;
  do {
    overlay_1_entry_800da9a8(iVar5,*(byte *)(DAT_800dd9d0 + 0x5f) == uVar4);
    uVar4 = uVar4 + 1;
    iVar5 = iVar5 + 1;
  } while ((int)uVar4 < 8);
  iVar2 = overlay_1_o1_mission_feature_complete_800d2ba0();
  iVar5 = DAT_800dd9d0;
  if (iVar2 == 0) {
    uVar3 = 0xd;
    *(uint *)(_DAT_800bce60 + 0x96c) = *(uint *)(_DAT_800bce60 + 0x96c) & 0xffffffef;
  }
  else {
    *(uint *)(_DAT_800bce60 + 0x96c) = *(uint *)(_DAT_800bce60 + 0x96c) | 0x10;
    uVar3 = 0xc;
    if (*(char *)(iVar5 + 0x5f) == '\x06') {
      uVar3 = 0xd;
    }
  }
  overlay_1_entry_800da9a8(uVar3,2);
  return;
}



/* 800d2fb8 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_saved_rank_choice_800d2fb8(void)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  uint uVar7;
  int iVar8;
  
  iVar3 = overlay_1_t1_fade_state_800da898(1);
  iVar4 = overlay_1_o1_save_flags_800d5ca0();
  iVar5 = overlay_1_t1_card_status_800d3d90(*(undefined *)(DAT_800dd9d0 + 0x5a));
  iVar8 = DAT_800dd9d0;
  if ((iVar5 == 2) || (iVar5 == 6)) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0;
    *(undefined2 *)(iVar8 + 0x4e) = 0;
    *(undefined *)(iVar8 + 0xd3) = 0;
    overlay_1_entry_800da828(0x13e);
    return;
  }
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 8) != 0) && (iVar3 == 2)) {
    if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
      if (*(byte *)(DAT_800dd9d0 + 0x5f) < 6) {
        *(byte *)(DAT_800dd9d0 + 0x5f) = *(byte *)(DAT_800dd9d0 + 0x5f) + 1;
        goto LAB_800d3104;
      }
LAB_800d3100:
      *(undefined *)(DAT_800dd9d0 + 0x5f) = 0;
    }
    else {
      bVar1 = *(byte *)(DAT_800dd9d0 + 0x5f);
      if ((7 < bVar1) || (bVar1 == 6)) goto LAB_800d3100;
      if (bVar1 < 7) {
        if (bVar1 == 5) {
          *(undefined *)(DAT_800dd9d0 + 0x5f) = 7;
        }
        else {
LAB_800d30cc:
          *(byte *)(DAT_800dd9d0 + 0x5f) = bVar1 + 1;
        }
      }
      else {
        if (bVar1 != 7) goto LAB_800d30cc;
        *(undefined *)(DAT_800dd9d0 + 0x5f) = 6;
      }
    }
LAB_800d3104:
    func_0x8002db4c(0x3d);
  }
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 4) != 0) && (iVar3 == 2)) {
    if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
      cVar2 = *(char *)(DAT_800dd9d0 + 0x5f) + -1;
      if (*(char *)(DAT_800dd9d0 + 0x5f) == '\0') {
        cVar2 = '\x06';
      }
LAB_800d31e0:
      *(char *)(DAT_800dd9d0 + 0x5f) = cVar2;
    }
    else {
      bVar1 = *(byte *)(DAT_800dd9d0 + 0x5f);
      if (bVar1 < 8) {
        if (bVar1 == 6) {
          cVar2 = '\a';
        }
        else if (bVar1 < 7) {
          if (bVar1 == 0) {
            cVar2 = '\a';
          }
          else {
LAB_800d31b8:
            cVar2 = bVar1 - 1;
          }
        }
        else {
          if (bVar1 != 7) goto LAB_800d31b8;
          cVar2 = '\x05';
        }
        goto LAB_800d31e0;
      }
      *(undefined *)(DAT_800dd9d0 + 0x5f) = 0;
    }
    func_0x8002db4c(0x3d);
  }
  uVar7 = 0;
  iVar8 = 6;
  do {
    overlay_1_entry_800da9a8(iVar8,*(byte *)(DAT_800dd9d0 + 0x5f) == uVar7);
    uVar7 = uVar7 + 1;
    iVar8 = iVar8 + 1;
  } while ((int)uVar7 < 8);
  if (((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) ||
     (uVar6 = 0xc, *(char *)(DAT_800dd9d0 + 0x5f) == '\x06')) {
    uVar6 = 0xd;
  }
  overlay_1_entry_800da9a8(uVar6,2);
  overlay_1_o1_profile_details_800d2c84(*(undefined *)(DAT_800dd9d0 + 0x5d),*(undefined *)(DAT_800dd9d0 + 0x5f));
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x30) == 0x10) || (iVar3 == 0)) {
    if ((*(byte *)(DAT_800dd9d0 + 0x5f) - 6 < 2) ||
       ((iVar4 >> (*(byte *)(DAT_800dd9d0 + 0x5f) & 0x1f) & 1U) != 0)) {
      if ((iVar3 == 0) || (iVar3 == 3)) {
        if (*(char *)(DAT_800dd9d0 + 0x60) == '\x01') {
          if (*(byte *)(DAT_800dd9d0 + 0x5f) < 6) {
            overlay_1_entry_800da838(1,0,0,0);
            overlay_1_o1_profile_unpack_800d4df4(*(undefined *)(DAT_800dd9d0 + 0x5f));
            iVar4 = DAT_800dd9d0;
            *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0xb;
            iVar8 = _DAT_800bce60;
            *(undefined2 *)(iVar4 + 0x4e) = 0;
            *(undefined2 *)(iVar8 + 0x954) = 2;
            *(uint *)(iVar8 + 0x96c) = *(uint *)(iVar8 + 0x96c) & 0xffffffef;
          }
          iVar4 = DAT_800dd9d0;
          iVar8 = _DAT_800bce60;
          if (*(char *)(DAT_800dd9d0 + 0x5f) == '\x06') {
            *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 10;
            *(undefined2 *)(iVar4 + 0x4e) = 0;
            *(uint *)(iVar8 + 0x96c) = *(uint *)(iVar8 + 0x96c) & 0xffffffef;
          }
          iVar8 = DAT_800dd9d0;
          if (*(char *)(DAT_800dd9d0 + 0x5f) == '\a') {
            *(undefined2 *)(DAT_800dd9d0 + 0xc) = 6;
            *(undefined2 *)(iVar8 + 0xe) = 0;
          }
          *(undefined *)(_DAT_800bce60 + 0x95d) = *(undefined *)(DAT_800dd9d0 + 0x5f);
        }
        goto LAB_800d3428;
      }
      overlay_1_entry_800da838(1,3,0xffffffff,0xffffffff);
      uVar6 = 0x59;
      *(undefined *)(DAT_800dd9d0 + 0x60) = 1;
    }
    else {
      uVar6 = 0x30;
      if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) goto LAB_800d3428;
    }
    func_0x8002db4c(uVar6);
  }
LAB_800d3428:
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) || (iVar3 == 0)) {
    if ((iVar3 == 0) || (iVar3 == 3)) {
      if (*(char *)(DAT_800dd9d0 + 0x60) == '\x02') {
        overlay_1_entry_800da838(1,0,0,0);
        iVar8 = DAT_800dd9d0;
        *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 7;
        *(undefined2 *)(iVar8 + 0x4e) = 0;
        overlay_1_entry_800dbf6c(0x40,0x1e,0,0);
      }
    }
    else {
      overlay_1_entry_800da838(1,3,0xffffffff,0xffffffff);
      *(undefined *)(DAT_800dd9d0 + 0x60) = 2;
      func_0x8002db4c(0x3b);
    }
  }
  return;
}



/* 800d34fc */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_account_confirmation_begin_800d34fc(void)

{
  *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  overlay_1_entry_800da828(0x43e);
  overlay_1_entry_800da838(0xf,1,0,0x3c);
  overlay_1_entry_800da9a8(1,0xb);
  overlay_1_entry_800da9a8(4,6);
  overlay_1_entry_800dbf6c(0x40,0x32,1,0);
  overlay_1_entry_800da49c(0xb);
  overlay_1_entry_800da9a8(4,6);
  return;
}



/* 800d3504 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d3504(void)

{
  int in_v1;
  
  *(short *)(in_v1 + 0x4e) = *(short *)(in_v1 + 0x4e) + 1;
  overlay_1_entry_800da828(0x43e);
  overlay_1_entry_800da838(0xf,1,0,0x3c);
  overlay_1_entry_800da9a8(1,0xb);
  overlay_1_entry_800da9a8(4,6);
  overlay_1_entry_800dbf6c(0x40,0x32,1,0);
  overlay_1_entry_800da49c(0xb);
  overlay_1_entry_800da9a8(4,6);
  return;
}



/* 800d3584 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_new_pilot_difficulty_800d3584(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar2 = overlay_1_t1_card_status_800d3d90(*(undefined *)(DAT_800dd9d0 + 0x5a));
  overlay_1_t1_prim_mode_800d7d08(4);
  overlay_1_entry_800d7c60(0x80,0x80,0x80);
  overlay_1_entry_800d7c88(2);
  overlay_1_entry_800d7c40(0x6a,0xa6);
  overlay_1_t1_printf_800d8aa0(&DAT_800cc078);
  overlay_1_entry_800d7c40(0x6a,0xda);
  overlay_1_t1_printf_800d8aa0(s_normal_800cc080);
  overlay_1_entry_800d7c40(0x6a,0x10e);
  overlay_1_t1_printf_800d8aa0(&DAT_800cc088);
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) {
    bVar1 = 1 < DAT_800dd5f0;
    DAT_800dd5f0 = DAT_800dd5f0 + 1;
    if (bVar1) {
      DAT_800dd5f0 = 0;
    }
    func_0x8002db4c(0x3d);
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
    bVar1 = DAT_800dd5f0 < 1;
    DAT_800dd5f0 = DAT_800dd5f0 + -1;
    if (bVar1) {
      DAT_800dd5f0 = 2;
    }
    func_0x8002db4c(0x3d);
  }
  iVar3 = DAT_800dd9d0;
  iVar5 = 0;
  if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) {
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) {
      *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 9;
      *(undefined2 *)(iVar3 + 0x4e) = 0;
      func_0x8002db4c(0x3b);
    }
  }
  else {
    *(int *)(_DAT_800bce60 + 0x394) = (int)DAT_800dd5f0;
    iVar3 = 0;
    do {
      iVar4 = iVar5 * 4;
      *(undefined *)(_DAT_800bce60 + iVar5 + 0xd0c) = 0;
      iVar5 = iVar5 + 1;
      iVar4 = _DAT_800bce60 + iVar4;
      *(undefined2 *)(_DAT_800bce60 + iVar3 + 0xba4) = 54000;
      *(undefined4 *)(iVar4 + 0xe4c) = 0;
      *(undefined4 *)(iVar4 + 0xf3c) = 0;
      iVar4 = DAT_800dd9d0;
      iVar3 = iVar5 * 2;
    } while (iVar5 < 0x3c);
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0xb;
    *(undefined2 *)(iVar4 + 0x4e) = 0;
    func_0x8002db4c(0x59);
    iVar3 = _DAT_800bce60;
    *(undefined2 *)(_DAT_800bce60 + 0x954) = 2;
    *(undefined2 *)(iVar3 + 0x38c) = 1;
  }
  iVar5 = 0;
  iVar3 = 6;
  do {
    overlay_1_entry_800da9a8(iVar3,iVar5 != DAT_800dd5f0);
    iVar4 = DAT_800dd9d0;
    iVar5 = iVar5 + 1;
    iVar3 = iVar3 + 1;
  } while (iVar5 < 3);
  if ((iVar2 == 2) || (iVar2 == 6)) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 2;
    *(undefined2 *)(iVar4 + 0x4e) = 0;
    overlay_1_entry_800dbf6c(0x6f,0x94,0,0);
  }
  return;
}



/* 800d358c */
/* unresolved. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800d358c(void)

{
  bool bVar1;
  int in_v0;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar2 = overlay_1_t1_card_status_800d3d90(*(undefined *)(in_v0 + 0x5a));
  overlay_1_t1_prim_mode_800d7d08(4);
  overlay_1_entry_800d7c60(0x80,0x80,0x80);
  overlay_1_entry_800d7c88(2);
  overlay_1_entry_800d7c40(0x6a,0xa6);
  overlay_1_t1_printf_800d8aa0(&DAT_800cc078);
  overlay_1_entry_800d7c40(0x6a,0xda);
  overlay_1_t1_printf_800d8aa0(s_normal_800cc080);
  overlay_1_entry_800d7c40(0x6a,0x10e);
  overlay_1_t1_printf_800d8aa0(&DAT_800cc088);
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) {
    bVar1 = 1 < DAT_800dd5f0;
    DAT_800dd5f0 = DAT_800dd5f0 + 1;
    if (bVar1) {
      DAT_800dd5f0 = 0;
    }
    func_0x8002db4c(0x3d);
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
    bVar1 = DAT_800dd5f0 < 1;
    DAT_800dd5f0 = DAT_800dd5f0 + -1;
    if (bVar1) {
      DAT_800dd5f0 = 2;
    }
    func_0x8002db4c(0x3d);
  }
  iVar3 = DAT_800dd9d0;
  iVar5 = 0;
  if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) {
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) {
      *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 9;
      *(undefined2 *)(iVar3 + 0x4e) = 0;
      func_0x8002db4c(0x3b);
    }
  }
  else {
    *(int *)(_DAT_800bce60 + 0x394) = (int)DAT_800dd5f0;
    iVar3 = 0;
    do {
      iVar4 = iVar5 * 4;
      *(undefined *)(_DAT_800bce60 + iVar5 + 0xd0c) = 0;
      iVar5 = iVar5 + 1;
      iVar4 = _DAT_800bce60 + iVar4;
      *(undefined2 *)(_DAT_800bce60 + iVar3 + 0xba4) = 54000;
      *(undefined4 *)(iVar4 + 0xe4c) = 0;
      *(undefined4 *)(iVar4 + 0xf3c) = 0;
      iVar4 = DAT_800dd9d0;
      iVar3 = iVar5 * 2;
    } while (iVar5 < 0x3c);
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 0xb;
    *(undefined2 *)(iVar4 + 0x4e) = 0;
    func_0x8002db4c(0x59);
    iVar3 = _DAT_800bce60;
    *(undefined2 *)(_DAT_800bce60 + 0x954) = 2;
    *(undefined2 *)(iVar3 + 0x38c) = 1;
  }
  iVar5 = 0;
  iVar3 = 6;
  do {
    overlay_1_entry_800da9a8(iVar3,iVar5 != DAT_800dd5f0);
    iVar4 = DAT_800dd9d0;
    iVar5 = iVar5 + 1;
    iVar3 = iVar3 + 1;
  } while (iVar5 < 3);
  if ((iVar2 == 2) || (iVar2 == 6)) {
    *(undefined2 *)(DAT_800dd9d0 + 0x4c) = 2;
    *(undefined2 *)(iVar4 + 0x4e) = 0;
    overlay_1_entry_800dbf6c(0x6f,0x94,0,0);
  }
  return;
}



/* 800d37fc */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_account_marker_reset_800d37fc(void)

{
  short *psVar1;
  int iVar2;
  
  iVar2 = DAT_800dd9d0;
  psVar1 = (short *)(DAT_800dd9d0 + 0x4e);
  *(undefined4 *)(DAT_800dd9d0 + 0xd4) = 0;
  *(short *)(iVar2 + 0x4e) = *psVar1 + 1;
  overlay_1_entry_800dbf6c(0x6f,0x96,0,0);
  return;
}



/* 800d3840 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_mission_disc_choice_800d3840(void)

{
  char cVar1;
  int iVar2;
  
  iVar2 = func_0x8002b504();
  if (iVar2 == 0) {
    overlay_1_entry_800da9a8(1,0x49);
    return;
  }
  cVar1 = (&DAT_800dd8d4)[*(short *)(_DAT_800bce60 + 0x38c)];
  if ((cVar1 == '\x03') || (iVar2 == 3)) {
LAB_800d39b4:
    iVar2 = DAT_800dd9d0;
    *(undefined2 *)(DAT_800dd9d0 + 0xc) = 6;
    *(undefined2 *)(iVar2 + 0xe) = 0;
  }
  else {
    if ((iVar2 == 4) || (iVar2 == -1)) {
      if (cVar1 == '\x01') {
        overlay_1_entry_800da9a8(1,*(int *)(DAT_800dd9d0 + 0xd4) + 0x46);
      }
      if ((&DAT_800dd8d4)[*(short *)(_DAT_800bce60 + 0x38c)] == '\x02') {
        overlay_1_entry_800da9a8(1,*(int *)(DAT_800dd9d0 + 0xd4) + 0x47);
      }
      func_0x8002b428();
      overlay_1_entry_800da49c(0x25);
    }
    else {
      if (iVar2 == 1) {
        if (cVar1 == '\x01') goto LAB_800d39b4;
        overlay_1_entry_800da9a8(1,*(int *)(DAT_800dd9d0 + 0xd4) + 0x47);
        func_0x8002b428();
        overlay_1_entry_800da49c(0x25);
        *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
      }
      if (iVar2 != 2) {
        return;
      }
      if ((&DAT_800dd8d4)[*(short *)(_DAT_800bce60 + 0x38c)] == '\x02') goto LAB_800d39b4;
      overlay_1_entry_800da9a8(1,*(int *)(DAT_800dd9d0 + 0xd4) + 0x46);
      func_0x8002b428();
      overlay_1_entry_800da49c(0x25);
    }
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  }
  return;
}



/* 800d3a24 */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_account_drive_prompt_begin_800d3a24(void)

{
  int iVar1;
  
  overlay_1_entry_800da828(0x400036);
  overlay_1_entry_800da9a8(4,4);
  *(undefined *)(DAT_800dd9d0 + 0xd3) = 0;
  iVar1 = func_0x8002b528();
  if (iVar1 == 3) {
    *(short *)(DAT_800dd9d0 + 0x4e) = *(short *)(DAT_800dd9d0 + 0x4e) + 1;
  }
  return;
}



/* 800d3a8c */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_account_drive_transition_800d3a8c(void)

{
  short *psVar1;
  int iVar2;
  
  iVar2 = func_0x8002b528();
  if (iVar2 == 1) {
    overlay_1_entry_800da9a8(1,0x49);
    overlay_1_entry_800da49c(0x26);
    iVar2 = DAT_800dd9d0;
    psVar1 = (short *)(DAT_800dd9d0 + 0x4e);
    *(undefined4 *)(DAT_800dd9d0 + 0xd4) = 0x1f;
    *(short *)(iVar2 + 0x4e) = *psVar1 + -2;
  }
  return;
}



/* 800d3ae8 */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_account_exit_panel_begin_800d3ae8(void)

{
  int iVar1;
  
  iVar1 = DAT_800dd9d0;
  *(undefined4 *)(DAT_800dd9d0 + 0x48) = 0;
  *(undefined2 *)(iVar1 + 0xe) = 1;
  *(undefined2 *)(iVar1 + 0x4c) = 0;
  *(undefined2 *)(iVar1 + 0x4e) = 0;
  *(undefined *)(iVar1 + 0xd3) = 0;
  overlay_1_entry_800dbf6c(0x6f,0x94,0,0);
  overlay_1_entry_800da49c(3);
  return;
}



/* 800d3b3c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_saved_account_run_800d3b3c(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined uVar3;
  undefined4 uVar4;
  int iVar5;
  
  if (*(char *)(DAT_800dd9d0 + 0xd3) == '\x01') {
    iVar1 = *(int *)(_DAT_800bce60 + 0x20);
    iVar5 = iVar1;
    if (iVar1 < 0) {
      iVar5 = iVar1 + 0x3f;
    }
    uVar2 = 0x33;
    uVar4 = 0x18d;
  }
  else {
    if (*(char *)(DAT_800dd9d0 + 0xd3) != '\0') goto LAB_800d3bd8;
    iVar1 = *(int *)(_DAT_800bce60 + 0x20);
    iVar5 = iVar1;
    if (iVar1 < 0) {
      iVar5 = iVar1 + 0x3f;
    }
    uVar2 = 0x46;
    uVar4 = 0x19a;
  }
  uVar2 = overlay_1_t1_logo_800d9a08(uVar2,uVar4,(iVar1 + (iVar5 >> 6) * -0x40) * 0x40,
                       *(undefined4 *)(DAT_800dd9d0 + 8));
  *(undefined4 *)(DAT_800dd9d0 + 8) = uVar2;
LAB_800d3bd8:
  (**(code **)((&PTR_PTR_FUN_800dd66c)[*(short *)(DAT_800dd9d0 + 0x4c)] +
              *(short *)(DAT_800dd9d0 + 0x4e) * 4))();
  overlay_1_entry_800dbfe4();
  overlay_1_t1_new_flags_800dc098(0,0);
  overlay_1_entry_800da9a8(0x11,*(undefined *)(DAT_800dd9d0 + 0xd0));
  uVar3 = 2;
  if (*(char *)(DAT_800dd9d0 + 0xd1) != '\x01') {
    uVar3 = *(undefined *)(DAT_800dd9d0 + 0x5a);
  }
  overlay_1_entry_800da9a8(0x10,uVar3);
  overlay_1_entry_800da9a8(3,*(undefined4 *)(_DAT_800bce60 + 0x394));
  overlay_1_entry_800da9a8(5,(*(uint *)(_DAT_800bce60 + 0x124) & 0x10) != 0);
  iVar5 = func_0x8002c580(1);
  if (iVar5 == 0) {
    func_0x8002c8d8(DAT_800dd9d0 + 0x7c,1,0);
  }
  return;
}



/* 800d3ce8 */
/* upstream candidate. visible returns 1 */


undefined4 overlay_1_t1_card_flags_reset_800d3ce8(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_800dda48;
  *(undefined *)(DAT_800dda48 + 0x34c) = 1;
  iVar2 = DAT_800dda48;
  *(undefined4 *)(iVar1 + 0x28) = 1;
  *(undefined *)(iVar2 + 0x348) = 0;
  *(undefined *)(DAT_800dda48 + 0x34a) = 0;
  iVar1 = DAT_800dda48;
  *(undefined *)(DAT_800dda48 + 0x350) = 0;
  iVar2 = DAT_800dda48;
  *(undefined2 *)(iVar1 + 0x30) = 0;
  *(undefined *)(iVar2 + 0x34d) = 1;
  *(undefined *)(DAT_800dda48 + 0x349) = 0;
  *(undefined *)(DAT_800dda48 + 0x34b) = 0;
  iVar1 = DAT_800dda48;
  *(undefined *)(DAT_800dda48 + 0x351) = 0;
  iVar2 = DAT_800dda48;
  *(undefined2 *)(iVar1 + 0x32) = 0;
  *(undefined4 *)(iVar2 + 0x354) = 0;
  return 1;
}



/* 800d3d60 */
/* upstream candidate. Purpose unresolved */


bool overlay_1_t1_cards_idle_800d3d60(void)

{
  char *pcVar1;
  int iVar2;
  
  iVar2 = DAT_800dda48;
  pcVar1 = (char *)(DAT_800dda48 + 0x34c);
  *(undefined4 *)(DAT_800dda48 + 0x28) = 0;
  if (*pcVar1 == '\0') {
    return *(char *)(iVar2 + 0x34d) == '\0';
  }
  return false;
}



/* 800d3d90 */
/* upstream candidate. visible returns 0, 6, 0xffffffff, 2, 1, 3 */


undefined4 overlay_1_t1_card_status_800d3d90(int param_1)

{
  char cVar1;
  short sVar2;
  undefined4 uVar3;
  
  if (*(char *)(DAT_800dda48 + param_1 + 0x348) == '\0') {
    if (*(short *)(DAT_800dda48 + param_1 * 2 + 0x2c) != 2) {
      return 0;
    }
    return 6;
  }
  sVar2 = *(short *)(DAT_800dda48 + param_1 * 2 + 0x2c);
  if (sVar2 != 1) {
    if (sVar2 < 2) {
      if (sVar2 != 0) {
        return 0xffffffff;
      }
    }
    else {
      if (sVar2 == 2) {
        return 2;
      }
      if (sVar2 != 3) {
        return 0xffffffff;
      }
    }
    sVar2 = *(short *)(DAT_800dda48 + param_1 * 2 + 0x30);
    if (sVar2 != 1) {
      if (sVar2 < 2) {
        if (sVar2 != 0) {
          return 0xffffffff;
        }
        cVar1 = *(char *)(DAT_800dda48 + param_1 + 0x34a);
        uVar3 = 5;
        if ((cVar1 != '\x01') && (uVar3 = 4, cVar1 != '\0')) {
          return 1;
        }
      }
      else {
        if (sVar2 == 2) {
          return 2;
        }
        uVar3 = 0xffffffff;
        if (sVar2 == 3) {
          return 3;
        }
      }
      return uVar3;
    }
  }
  return 1;
}



/* 800d3ea8 */
/* unresolved. visible returns 0xffffffff */


undefined4 overlay_1_entry_800d3ea8(int param_1,undefined param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = func_0x800af358(*(undefined4 *)(DAT_800dda48 + 4));
  uVar2 = 0;
  if (iVar1 == 1) {
    param_1 = DAT_800dda48 + param_1;
  }
  else {
    iVar1 = func_0x800af358(*(undefined4 *)(DAT_800dda48 + 8));
    uVar2 = 1;
    if (iVar1 == 1) {
      param_1 = DAT_800dda48 + param_1;
    }
    else {
      iVar1 = func_0x800af358(*(undefined4 *)(DAT_800dda48 + 0xc));
      uVar2 = 2;
      if (iVar1 == 1) {
        param_1 = DAT_800dda48 + param_1;
      }
      else {
        iVar1 = func_0x800af358(*(undefined4 *)(DAT_800dda48 + 0x10));
        if (iVar1 != 1) {
          return 0xffffffff;
        }
        uVar2 = 3;
        param_1 = DAT_800dda48 + param_1;
      }
    }
  }
  *(undefined *)(param_1 + 0x34c) = param_2;
  return uVar2;
}



/* 800d3f88 */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_card_software_events_drain_800d3f88(void)

{
  func_0x800af358(*(undefined4 *)(DAT_800dda48 + 4));
  func_0x800af358(*(undefined4 *)(DAT_800dda48 + 8));
  func_0x800af358(*(undefined4 *)(DAT_800dda48 + 0xc));
  func_0x800af358(*(undefined4 *)(DAT_800dda48 + 0x10));
  return;
}



/* 800d3ff4 */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_card_hardware_events_drain_800d3ff4(void)

{
  func_0x800af358(*(undefined4 *)(DAT_800dda48 + 0x14));
  func_0x800af358(*(undefined4 *)(DAT_800dda48 + 0x18));
  func_0x800af358(*(undefined4 *)(DAT_800dda48 + 0x1c));
  func_0x800af358(*(undefined4 *)(DAT_800dda48 + 0x20));
  return;
}


