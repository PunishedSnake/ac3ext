/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800e80b8 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_selected_error_begin_800e80b8(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_card_status_800e267c(DAT_80112df8[4]);
  if ((iVar1 == 2) || (iVar1 == 6)) {
    DAT_80112df8[1] = DAT_80112df8[1] + '\x01';
    overlay_2_o2_fade_set_800dee08(4,1,0,0x14);
    overlay_2_o2_group_set_800dedf0(1,0xc01);
    overlay_2_o2_entry_reset_800deca8(1,0);
                    /* Possible PsyQ macro: setPolyFT4() */
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x2c;
  }
  else {
    *DAT_80112df8 = 6;
  }
  overlay_2_o2_pilot_header_init_800e3b5c();
  overlay_2_o2_pilot_records_init_800e3e14();
  return;
}



/* 800e8174 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_save_missing_input_800e8174(void)

{
  undefined uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = overlay_2_o2_fade_state_800dee84(4);
  iVar3 = overlay_2_o2_card_status_800e267c(0);
  iVar4 = overlay_2_o2_card_status_800e267c(1);
  if ((iVar3 == 0) || (iVar4 == 0)) {
    if ((iVar2 == 0) || (iVar2 == 3)) {
      if (DAT_80112df8[3] == '\x03') {
        *DAT_80112df8 = 5;
        DAT_80112df8[1] = 0;
        return;
      }
    }
    else {
      overlay_2_o2_fade_set_800dee08(4,3,0xffffffff,0xffffffff);
      DAT_80112df8[3] = 3;
    }
  }
  if ((((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
      ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) || (iVar2 == 0)) {
    if ((iVar2 == 0) || (iVar2 == 3)) {
      if (DAT_80112df8[3] == '\x01') {
        overlay_2_o2_fade_set_800dee08(4,0,0,0);
        uVar1 = overlay_2_o2_save_exit_800e69a8(*(undefined4 *)(DAT_80112dc4 + 0xe0));
        *DAT_80112df8 = uVar1;
        DAT_80112df8[1] = 0;
      }
    }
    else {
      overlay_2_o2_fade_set_800dee08(4,3,0xffffffff,0xffffffff);
      DAT_80112df8[3] = 1;
    }
  }
  if ((((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
      ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) || (iVar2 == 0)) {
    if ((iVar2 == 0) || (iVar2 == 3)) {
      if (DAT_80112df8[3] == '\x02') {
        overlay_2_o2_fade_set_800dee08(4,0,0,0);
        *DAT_80112df8 = 3;
        DAT_80112df8[1] = 0;
      }
    }
    else {
      overlay_2_o2_fade_set_800dee08(4,3,0xffffffff,0xffffffff);
      DAT_80112df8[3] = 2;
    }
  }
  return;
}



/* 800e83ac */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_missing_begin_800e83ac(void)

{
  *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x01';
  overlay_2_o2_fade_set_800dee08(2,1,0,0x14);
                    /* Possible PsyQ macro: setPolyFT4() + setSemiTrans(polyFT4, 1) +
                       setShadeTex(polyFT4, 1) */
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x2f;
  return;
}



/* 800e8404 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_missing_wait_800e8404(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_card_status_800e267c(DAT_80112df8[4]);
  if (iVar1 != 0) {
    *DAT_80112df8 = 6;
    DAT_80112df8[1] = 0;
  }
  return;
}



/* 800e8454 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_card_error_begin_800e8454(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_card_status_800e267c(DAT_80112df8[4]);
  if (iVar1 == 1) {
    overlay_2_o2_group_set_800dedf0(1,0xc01);
    overlay_2_o2_entry_reset_800deca8(1,0);
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x31;
    DAT_80112df8[1] = DAT_80112df8[1] + '\x01';
  }
  else {
    *DAT_80112df8 = 7;
  }
  return;
}



/* 800e84e8 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_save_card_error_input_800e84e8(void)

{
  undefined uVar1;
  int iVar2;
  
  iVar2 = overlay_2_o2_card_status_800e267c(DAT_80112df8[4]);
  if ((iVar2 == 2) || (iVar2 == 6)) {
    *DAT_80112df8 = 1;
    DAT_80112df8[1] = 0;
  }
  else if (iVar2 != 0) {
    if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
       ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
      uVar1 = overlay_2_o2_save_exit_800e69a8(*(undefined4 *)(DAT_80112dc4 + 0xe0));
      *DAT_80112df8 = uVar1;
      DAT_80112df8[1] = 0;
    }
    if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
       ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
      *DAT_80112df8 = 3;
      DAT_80112df8[1] = 0;
    }
  }
  return;
}



/* 800e8600 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_unformatted_begin_800e8600(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_card_status_800e267c(DAT_80112df8[4]);
  if (iVar1 == 3) {
    DAT_80112df8[1] = DAT_80112df8[1] + '\x01';
    overlay_2_o2_group_set_800dedf0(1,0xc02);
    overlay_2_o2_entry_reset_800deca8(1,1);
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x33;
  }
  else {
    *DAT_80112df8 = 8;
  }
  return;
}



/* 800e868c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_error_fade_800e868c(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_fade_state_800dee84(1);
  if (iVar1 == 0) {
    overlay_2_o2_fade_set_800dee08(2,1,0,0x14);
    *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x01';
  }
  else if (iVar1 != 3) {
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
  }
  return;
}



/* 800e8708 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_save_unformatted_input_800e8708(void)

{
  undefined uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar2 = overlay_2_o2_fade_state_800dee84(2);
  iVar3 = overlay_2_o2_card_status_800e267c(DAT_80112df8[4]);
  if ((iVar3 == 2) || (iVar3 == 6)) {
    *DAT_80112df8 = 1;
    DAT_80112df8[1] = 0;
    return;
  }
  if (iVar3 == 0) {
    return;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x40) != 0) || (iVar2 == 0)) {
    if ((iVar2 != 0) && (iVar2 != 3)) {
      overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
      uVar4 = 0x3c;
      uVar1 = 1;
      goto LAB_800e88a8;
    }
    if (DAT_80112df8[3] == '\x01') {
      overlay_2_o2_fade_set_800dee08(2,0,0,0);
      overlay_2_o2_fade_set_800dee08(3,1,0,0x14);
      DAT_80112df8[1] = DAT_80112df8[1] + '\x01';
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x35;
      return;
    }
  }
  if ((((*(uint *)(_DAT_800bce60 + 300) & 0x20) == 0) ||
      ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) != 0)) && (iVar2 != 0)) {
    return;
  }
  if ((iVar2 == 0) || (iVar2 == 3)) {
    if (DAT_80112df8[3] != '\x02') {
      return;
    }
    overlay_2_o2_fade_set_800dee08(2,0,0,0);
    *DAT_80112df8 = 3;
    DAT_80112df8[1] = 0;
    return;
  }
  overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
  uVar4 = 0x3b;
  uVar1 = 2;
LAB_800e88a8:
  DAT_80112df8[3] = uVar1;
  func_0x8002db4c(uVar4);
  return;
}



/* 800e8910 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_format_step_800e8910(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_fade_state_800dee84(3);
  if ((iVar1 == 2) && (iVar1 = overlay_2_o2_card_format_800e4760(*(undefined *)(DAT_80112df8 + 4)), iVar1 != 0)) {
    if (iVar1 == 1) {
      overlay_2_o2_fade_set_800dee08(3,3,0xffffffff,0xffffffff);
      *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x01';
      *(undefined *)(DAT_80112df8 + 9) = 1;
    }
    else if (iVar1 == -1) {
      overlay_2_o2_fade_set_800dee08(3,3,0xffffffff,0xffffffff);
      *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x02';
      overlay_2_o2_group_set_800dedf0(1,0xc01);
                    /* Possible PsyQ macro: setLineG2() */
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x50;
    }
  }
  return;
}



/* 800e89f8 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_save_io_error_input_800e89f8(void)

{
  undefined uVar1;
  int iVar2;
  
  iVar2 = overlay_2_o2_card_status_800e267c(DAT_80112df8[4]);
                    /* Possible PsyQ macro: setLineG2() */
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x50;
  if ((iVar2 == 2) || (iVar2 == 6)) {
    *DAT_80112df8 = 1;
    DAT_80112df8[1] = 0;
  }
  else if (iVar2 != 0) {
    if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
       ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
      uVar1 = overlay_2_o2_save_exit_800e69a8(*(undefined4 *)(DAT_80112dc4 + 0xe0));
      *DAT_80112df8 = uVar1;
      DAT_80112df8[1] = 0;
    }
    if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
       ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
      *DAT_80112df8 = 0;
      DAT_80112df8[1] = 0;
    }
  }
  return;
}



/* 800e8b2c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_header_choose_800e8b2c(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_card_status_800e267c(DAT_80112df8[4]);
  if (iVar1 == 4) {
    *DAT_80112df8 = 9;
    DAT_80112df8[1] = 0;
  }
  else {
    DAT_80112df8[1] = DAT_80112df8[1] + '\x01';
  }
  return;
}



/* 800e8b98 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_header_read_step_800e8b98(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_card_header_read_800e4ef0(*(undefined *)(DAT_80112df8 + 4),0);
  if (iVar1 == -1) {
                    /* Possible PsyQ macro: setLineG2() */
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x50;
    *(undefined *)(DAT_80112df8 + 1) = 6;
  }
  if (iVar1 == 2) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x51;
    *(undefined *)(DAT_80112df8 + 1) = 6;
  }
  if (iVar1 == 1) {
    *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x01';
  }
  return;
}



/* 800e8c50 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_slots_read_step_800e8c50(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_card_slots_read_800e5100(*(undefined *)(DAT_80112df8 + 4),1);
  if (iVar1 == -1) {
                    /* Possible PsyQ macro: setLineG2() */
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x50;
    *(undefined *)(DAT_80112df8 + 1) = 6;
  }
  if (iVar1 == 2) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x51;
    *(undefined *)(DAT_80112df8 + 1) = 6;
  }
  if (iVar1 == 1) {
    *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x01';
  }
  return;
}



/* 800e8d08 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_slot_choose_800e8d08(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_pilot_slot_find_800e46a0();
  if (iVar1 == -1) {
    *DAT_80112df8 = 9;
    DAT_80112df8[1] = 0;
  }
  else {
    DAT_80112df8[5] = (char)iVar1;
    DAT_80112df8[1] = DAT_80112df8[1] + '\x01';
  }
  return;
}



/* 800e8d78 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_slot_select_step_800e8d78(void)

{
  char cVar1;
  undefined *puVar2;
  
  overlay_2_o2_pilot_slot_load_800e30a4(DAT_80112df8[5]);
  DAT_80112df8[10] = 0;
  if (*(int *)(DAT_80112dc4 + 0xe0) - 2U < 3) {
    overlay_2_o2_pilot_snapshot_store_800e2ab4();
    *DAT_80112df8 = 0xc;
    DAT_80112df8[1] = 6;
    cVar1 = ';';
    puVar2 = *(undefined **)(DAT_80112dc0 + 0x5c);
  }
  else {
    cVar1 = DAT_80112df8[1] + '\x01';
    puVar2 = DAT_80112df8;
  }
  puVar2[1] = cVar1;
  return;
}



/* 800e8e28 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_records_read_step_800e8e28(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_card_records_read_800e53a0(DAT_80112df8[4],DAT_80112df8[5],1);
  if (iVar1 == -1) {
    DAT_80112df8[1] = 6;
                    /* Possible PsyQ macro: setLineG2() */
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x50;
  }
  if (iVar1 == 2) {
    DAT_80112df8[1] = 6;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x51;
  }
  if (iVar1 == 1) {
    *DAT_80112df8 = 0xd;
    DAT_80112df8[1] = 0;
    overlay_2_o2_fade_set_800dee08(2,0,0,0);
  }
  return;
}



/* 800e8ef0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_save_read_error_input_800e8ef0(void)

{
  undefined uVar1;
  
  overlay_2_o2_group_set_800dedf0(1,0xc01);
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    uVar1 = overlay_2_o2_save_exit_800e69a8(*(undefined4 *)(DAT_80112dc4 + 0xe0));
    *DAT_80112df8 = uVar1;
    DAT_80112df8[1] = 0;
    func_0x8002db4c(0x3c);
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    *DAT_80112df8 = 0;
    func_0x8002db4c(0x3b);
  }
  return;
}



/* 800e8fc4 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_confirm_begin_800e8fc4(void)

{
  overlay_2_o2_group_set_800dedf0(1,0xc02);
  overlay_2_o2_entry_reset_800deca8(1,1);
  overlay_2_o2_fade_set_800dee08(2,0,0,0);
  overlay_2_o2_fade_set_800dee08(3,1,0,0x14);
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x37;
  *(undefined *)(DAT_80112df8 + 9) = 1;
  *(undefined *)(DAT_80112df8 + 3) = 0;
  *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x01';
  return;
}



/* 800e9068 */
/* upstream candidate. visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_save_confirm_input_800e9068(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = overlay_2_o2_card_status_800e267c(DAT_80112df8[4]);
  iVar2 = overlay_2_o2_fade_state_800dee84(3);
  if ((iVar1 == 2) || (iVar1 == 6)) {
    *DAT_80112df8 = 1;
    DAT_80112df8[1] = 0;
  }
  else if (iVar1 != 0) {
    if (((*(uint *)(_DAT_800bce60 + 300) & 0x40) != 0) || (iVar2 == 0)) {
      if ((iVar2 == 0) || (iVar2 == 3)) {
        if (DAT_80112df8[3] == '\x01') {
          overlay_2_o2_fade_set_800dee08(3,0,0,0);
          *DAT_80112df8 = 10;
          DAT_80112df8[1] = 0;
                    /* Possible PsyQ macro: setPolyFT4() + setSemiTrans(polyFT4, 1) +
                       setShadeTex(polyFT4, 1) */
          *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x2f;
        }
      }
      else {
        overlay_2_o2_fade_set_800dee08(3,3,0xffffffff,0xffffffff);
        DAT_80112df8[3] = 1;
        func_0x8002db4c(0x3c);
      }
    }
    if ((((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
        ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) || (iVar2 == 0)) {
      if ((iVar2 == 0) || (iVar2 == 3)) {
        if (DAT_80112df8[3] == '\x02') {
          overlay_2_o2_fade_set_800dee08(3,0,0,0);
          *DAT_80112df8 = 3;
          DAT_80112df8[1] = 0;
        }
      }
      else {
        overlay_2_o2_fade_set_800dee08(3,3,0xffffffff,0xffffffff);
        DAT_80112df8[3] = 2;
        func_0x8002db4c(0x3b);
      }
    }
  }
  return 0;
}



/* 800e927c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_card_route_step_800e927c(void)

{
  int iVar1;
  undefined uVar2;
  
  iVar1 = overlay_2_o2_card_status_800e267c(DAT_80112df8[4]);
  if (iVar1 == 5) {
    uVar2 = 0xb;
  }
  else {
    if ((iVar1 != 2) && (iVar1 != 6)) {
      if (iVar1 == 0) {
        return;
      }
      DAT_80112df8[1] = DAT_80112df8[1] + '\x01';
      return;
    }
    uVar2 = 1;
  }
  *DAT_80112df8 = uVar2;
  DAT_80112df8[1] = 0;
  return;
}



/* 800e9310 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_space_step_800e9310(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_card_directory_800e4db0(*(undefined *)(DAT_80112df8 + 4));
  if (iVar1 != -1) {
    if (iVar1 < 2) {
      *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x01';
                    /* Possible PsyQ macro: setPolyG4() */
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x38;
      overlay_2_o2_group_set_800dedf0(1,0xc01);
      overlay_2_o2_cards_poll_begin_800e25d4();
    }
    else {
      *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x02';
    }
  }
  return;
}



/* 800e93b8 */
/* upstream candidate. visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_save_space_input_800e93b8(void)

{
  undefined uVar1;
  int iVar2;
  
  iVar2 = overlay_2_o2_card_status_800e267c(DAT_80112df8[4]);
  if ((iVar2 == 2) || (iVar2 == 6)) {
    *DAT_80112df8 = 1;
    DAT_80112df8[1] = 0;
  }
  if (iVar2 != 0) {
    if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
       ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
      uVar1 = overlay_2_o2_save_exit_800e69a8(*(undefined4 *)(DAT_80112dc4 + 0xe0));
      *DAT_80112df8 = uVar1;
      DAT_80112df8[1] = 0;
    }
    if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
       ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
      *DAT_80112df8 = 1;
      DAT_80112df8[1] = 0;
    }
  }
  return 0;
}



/* 800e94e0 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_create_poll_800e94e0(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_card_file_create_800e47b0(*(undefined *)(DAT_80112df8 + 4));
  if (iVar1 == 1) {
    *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x01';
  }
  if (iVar1 == -1) {
    *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x03';
  }
  return;
}



/* 800e955c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_icons_write_step_800e955c(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_card_icons_write_800e5664(*(undefined *)(DAT_80112df8 + 4),0);
  if (iVar1 == -1) {
    *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x02';
  }
  if (iVar1 == 1) {
    *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x01';
    overlay_2_o2_pilot_header_init_800e3b5c();
  }
  return;
}



/* 800e95dc */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_empty_header_step_800e95dc(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_card_header_write_800e57f0(DAT_80112df8[4],0xffffffff,1);
  if (iVar1 == -1) {
    DAT_80112df8[1] = DAT_80112df8[1] + '\x01';
  }
  if (iVar1 == 1) {
    *DAT_80112df8 = 0xb;
    DAT_80112df8[1] = 0;
  }
  return;
}



/* 800e965c */
/* upstream candidate. visible returns 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_save_write_error_input_800e965c(void)

{
  undefined uVar1;
  int iVar2;
  
  iVar2 = overlay_2_o2_card_status_800e267c(DAT_80112df8[4]);
  DAT_80112df8[9] = 0;
                    /* Possible PsyQ macro: setLineG2() */
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x50;
  if ((iVar2 == 2) || (iVar2 == 6)) {
    *DAT_80112df8 = 1;
    DAT_80112df8[1] = 0;
  }
  if (iVar2 != 0) {
    if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
       ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
      uVar1 = overlay_2_o2_save_exit_800e69a8(*(undefined4 *)(DAT_80112dc4 + 0xe0));
      *DAT_80112df8 = uVar1;
      DAT_80112df8[1] = 0;
      func_0x8002db4c(0x3c);
    }
    if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
       ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
      *DAT_80112df8 = 0;
      func_0x8002db4c(0x3b);
    }
  }
  return 1;
}



/* 800e97a4 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_create_error_begin_800e97a4(void)

{
  overlay_2_o2_group_set_800dedf0(1,0xc10);
  overlay_2_o2_entry_reset_800deca8(1,4);
  overlay_2_o2_fade_set_800dee08(1,1,0,0x3c);
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x39;
  *(undefined *)(DAT_80112df8 + 9) = 1;
  *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x01';
  return;
}



/* 800e9824 */
/* upstream candidate. loop / visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_save_slot_input_800e9824(void)

{
  undefined uVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined4 uVar6;
  
  iVar3 = overlay_2_o2_card_status_800e267c(DAT_80112df8[4]);
  if (iVar3 == 0) {
    iVar4 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar1 = 0x2f;
  }
  else {
    iVar4 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar1 = 0x39;
  }
  *(undefined *)(iVar4 + 1) = uVar1;
  uVar5 = 0;
  DAT_80112df8[10] = 0;
  do {
    if ((byte)DAT_80112df8[5] == uVar5) {
      if ((*(uint *)(_DAT_800bce60 + 0x124) & 0x10) == 0) {
        *(undefined *)(uVar5 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 0;
      }
      else {
        *(undefined *)(uVar5 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 3;
      }
    }
    else {
      *(undefined *)(uVar5 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 1;
    }
    uVar5 = uVar5 + 1;
  } while ((int)uVar5 < 3);
  if ((iVar3 == 2) || (iVar3 == 6)) {
    *DAT_80112df8 = 1;
    DAT_80112df8[1] = 0;
  }
  overlay_2_o2_pilot_slots_text_800e6a6c(DAT_80112df8[10],0);
  if (iVar3 == 0) {
    return 0;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    *DAT_80112df8 = 0xc;
    uVar6 = 0x3c;
    DAT_80112df8[1] = 0;
    goto LAB_800e9a94;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    *DAT_80112df8 = 0;
    uVar6 = 0x3b;
    DAT_80112df8[1] = 0;
    goto LAB_800e9a94;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) == 0) {
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) == 0) {
      return 0;
    }
    cVar2 = DAT_80112df8[5] + -1;
    if (DAT_80112df8[5] == '\0') {
      cVar2 = '\x02';
    }
LAB_800e9a8c:
    DAT_80112df8[5] = cVar2;
  }
  else {
    cVar2 = DAT_80112df8[5] + 1;
    if ((byte)DAT_80112df8[5] < 2) goto LAB_800e9a8c;
    DAT_80112df8[5] = 0;
  }
  uVar6 = 0x3d;
LAB_800e9a94:
  func_0x8002db4c(uVar6);
  return 0;
}



/* 800e982c */
/* unresolved. loop / visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_entry_800e982c(void)

{
  undefined uVar1;
  char cVar2;
  int in_v0;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined4 uVar6;
  
  iVar3 = overlay_2_o2_card_status_800e267c(*(undefined *)(in_v0 + 4));
  if (iVar3 == 0) {
    iVar4 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar1 = 0x2f;
  }
  else {
    iVar4 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar1 = 0x39;
  }
  *(undefined *)(iVar4 + 1) = uVar1;
  uVar5 = 0;
  DAT_80112df8[10] = 0;
  do {
    if ((byte)DAT_80112df8[5] == uVar5) {
      if ((*(uint *)(_DAT_800bce60 + 0x124) & 0x10) == 0) {
        *(undefined *)(uVar5 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 0;
      }
      else {
        *(undefined *)(uVar5 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 3;
      }
    }
    else {
      *(undefined *)(uVar5 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 1;
    }
    uVar5 = uVar5 + 1;
  } while ((int)uVar5 < 3);
  if ((iVar3 == 2) || (iVar3 == 6)) {
    *DAT_80112df8 = 1;
    DAT_80112df8[1] = 0;
  }
  overlay_2_o2_pilot_slots_text_800e6a6c(DAT_80112df8[10],0);
  if (iVar3 == 0) {
    return 0;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    *DAT_80112df8 = 0xc;
    uVar6 = 0x3c;
    DAT_80112df8[1] = 0;
    goto LAB_800e9a94;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    *DAT_80112df8 = 0;
    uVar6 = 0x3b;
    DAT_80112df8[1] = 0;
    goto LAB_800e9a94;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) == 0) {
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) == 0) {
      return 0;
    }
    cVar2 = DAT_80112df8[5] + -1;
    if (DAT_80112df8[5] == '\0') {
      cVar2 = '\x02';
    }
LAB_800e9a8c:
    DAT_80112df8[5] = cVar2;
  }
  else {
    cVar2 = DAT_80112df8[5] + 1;
    if ((byte)DAT_80112df8[5] < 2) goto LAB_800e9a8c;
    DAT_80112df8[5] = 0;
  }
  uVar6 = 0x3d;
LAB_800e9a94:
  func_0x8002db4c(uVar6);
  return 0;
}



/* 800e9ab4 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_save_overwrite_begin_800e9ab4(void)

{
  undefined *puVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = overlay_2_o2_pilot_slot_used_800e4324(*(undefined *)(DAT_80112df8 + 5));
  uVar3 = 0;
  if (iVar2 == 0) {
    *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x02';
    puVar1 = (undefined *)(DAT_80112df8 + 5);
    *(undefined2 *)(DAT_80112df8 + 0x1a) = 0;
    overlay_2_o2_pilot_slot_reset_800e3658(*puVar1);
  }
  else {
    *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x01';
    *(undefined2 *)(DAT_80112df8 + 0x1a) = 1;
    do {
      if (*(byte *)(DAT_80112df8 + 5) == uVar3) {
        if ((*(uint *)(_DAT_800bce60 + 0x124) & 0x10) == 0) {
          *(undefined *)(uVar3 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 0;
        }
        else {
          *(undefined *)(uVar3 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 3;
        }
      }
      else {
        *(undefined *)(uVar3 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 1;
      }
      uVar3 = uVar3 + 1;
    } while ((int)uVar3 < 3);
    overlay_2_o2_group_set_800dedf0(1,0xc20);
    overlay_2_o2_entry_reset_800deca8(1,5);
    overlay_2_o2_fade_set_800dee08(1,1,0,0x3c);
                    /* Possible PsyQ macro: setPolyG4() + setSemiTrans(polyG4, 1) */
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x3a;
  }
  overlay_2_o2_pilot_slots_text_800e6a6c(*(undefined *)(DAT_80112df8 + 10),(int)*(short *)(DAT_80112df8 + 0x1a));
  return;
}



/* 800e9c40 */
/* upstream candidate. loop / visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_save_overwrite_input_800e9c40(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = overlay_2_o2_card_status_800e267c(DAT_80112df8[4]);
  overlay_2_o2_pilot_slots_text_800e6a6c(DAT_80112df8[10],1);
  uVar2 = 0;
  do {
    if ((byte)DAT_80112df8[5] == uVar2) {
      if ((*(uint *)(_DAT_800bce60 + 0x124) & 0x10) == 0) {
        *(undefined *)(uVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 0;
      }
      else {
        *(undefined *)(uVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 3;
      }
    }
    else {
      *(undefined *)(uVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 1;
    }
    uVar2 = uVar2 + 1;
  } while ((int)uVar2 < 3);
  if ((iVar1 == 2) || (iVar1 == 6)) {
    *DAT_80112df8 = 3;
    DAT_80112df8[1] = 0;
    *(undefined2 *)(DAT_80112df8 + 0x1a) = 0;
  }
  if (iVar1 != 0) {
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x40) != 0) {
      DAT_80112df8[1] = DAT_80112df8[1] + '\x01';
      func_0x8002db4c(0x3c);
      overlay_2_o2_pilot_slot_reset_800e3658(DAT_80112df8[5]);
    }
    if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
       ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
      *DAT_80112df8 = 0xb;
      DAT_80112df8[1] = 0;
      *(undefined2 *)(DAT_80112df8 + 0x1a) = 0;
      func_0x8002db4c(0x3b);
    }
  }
  return 0;
}



/* 800e9e20 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_file_route_step_800e9e20(void)

{
  char cVar1;
  int iVar2;
  
  iVar2 = overlay_2_o2_card_status_800e267c(*(undefined *)(DAT_80112df8 + 4));
  overlay_2_o2_pilot_slots_text_800e6a6c(*(undefined *)(DAT_80112df8 + 10),(int)*(short *)(DAT_80112df8 + 0x1a));
  if (iVar2 == 4) {
    *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x01';
    cVar1 = ';';
    iVar2 = *(int *)(DAT_80112dc0 + 0x5c);
  }
  else {
    cVar1 = *(char *)(DAT_80112df8 + 1) + '\x03';
    iVar2 = DAT_80112df8;
  }
  *(char *)(iVar2 + 1) = cVar1;
  return;
}



/* 800e9ec4 */
/* upstream candidate. Purpose unresolved */


int overlay_2_o2_save_file_create_step_800e9ec4(void)

{
  int iVar1;
  int iVar2;
  
  overlay_2_o2_pilot_slots_text_800e6a6c(*(undefined *)(DAT_80112df8 + 10),(int)*(short *)(DAT_80112df8 + 0x1a));
  iVar1 = overlay_2_o2_card_file_create_800e47b0(*(undefined *)(DAT_80112df8 + 4));
  if (iVar1 == 0) {
    iVar2 = 1;
  }
  else {
    if (iVar1 == -1) {
      *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x04';
    }
    iVar2 = 1;
    if (iVar1 == 1) {
      iVar2 = *(byte *)(DAT_80112df8 + 1) + 1;
      *(char *)(DAT_80112df8 + 1) = (char)iVar2;
    }
  }
  return iVar2;
}



/* 800e9f64 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_file_icons_step_800e9f64(void)

{
  int iVar1;
  
  overlay_2_o2_pilot_slots_text_800e6a6c(*(undefined *)(DAT_80112df8 + 10),(int)*(short *)(DAT_80112df8 + 0x1a));
  iVar1 = overlay_2_o2_card_icons_write_800e5664(*(undefined *)(DAT_80112df8 + 4),0);
  if (iVar1 != 0) {
    if (iVar1 == -1) {
      *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x03';
    }
    if (iVar1 == 1) {
      *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x01';
      overlay_2_o2_pilot_header_init_800e3b5c();
    }
  }
  return;
}



/* 800ea004 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_file_header_step_800ea004(void)

{
  int iVar1;
  
  overlay_2_o2_pilot_slots_text_800e6a6c(*(undefined *)(DAT_80112df8 + 10),(int)*(short *)(DAT_80112df8 + 0x1a));
  iVar1 = overlay_2_o2_card_header_write_800e57f0(*(undefined *)(DAT_80112df8 + 4),*(undefined *)(DAT_80112df8 + 5),0);
  if (iVar1 == -1) {
    *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x02';
  }
  if (iVar1 == 1) {
    overlay_2_o2_pilot_snapshot_store_800e2ab4();
    overlay_2_o2_pilot_name_store_800e2a7c();
    overlay_2_o2_pilot_slot_reset_800e3658(*(undefined *)(DAT_80112df8 + 5));
    overlay_2_o2_pilot_slot_reset_800e3658(0xffffffff);
    *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x01';
  }
  return;
}



/* 800ea0c8 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_file_pilot_step_800ea0c8(void)

{
  undefined uVar1;
  int iVar2;
  
  if (*(uint *)(DAT_80112dc4 + 0xe0) < 2) {
    overlay_2_o2_pilot_slots_text_800e6a6c(DAT_80112df8[10],(int)*(short *)(DAT_80112df8 + 0x1a));
  }
  iVar2 = overlay_2_o2_card_slot_write_800e5a28(DAT_80112df8[4],DAT_80112df8[5],0xffffffff,1);
  if (iVar2 == -1) {
    DAT_80112df8[1] = DAT_80112df8[1] + '\x01';
  }
  if (iVar2 == 1) {
    if (*(int *)(DAT_80112dc4 + 0xe0) - 2U < 3) {
      uVar1 = 0x10;
    }
    else {
      uVar1 = 0xd;
    }
    *DAT_80112df8 = uVar1;
    DAT_80112df8[1] = 0;
  }
  return;
}



/* 800ea0d0 */
/* unresolved. Purpose unresolved */


void overlay_2_entry_800ea0d0(void)

{
  undefined uVar1;
  int in_v0;
  int iVar2;
  
  if (*(uint *)(in_v0 + 0xe0) < 2) {
    overlay_2_o2_pilot_slots_text_800e6a6c(DAT_80112df8[10],(int)*(short *)(DAT_80112df8 + 0x1a));
  }
  iVar2 = overlay_2_o2_card_slot_write_800e5a28(DAT_80112df8[4],DAT_80112df8[5],0xffffffff,1);
  if (iVar2 == -1) {
    DAT_80112df8[1] = DAT_80112df8[1] + '\x01';
  }
  if (iVar2 == 1) {
    if (*(int *)(DAT_80112dc4 + 0xe0) - 2U < 3) {
      uVar1 = 0x10;
    }
    else {
      uVar1 = 0xd;
    }
    *DAT_80112df8 = uVar1;
    DAT_80112df8[1] = 0;
  }
  return;
}



/* 800ea1c4 */
/* upstream candidate. visible returns 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_save_complete_input_800ea1c4(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_card_status_800e267c(DAT_80112df8[4]);
  DAT_80112df8[9] = 1;
  overlay_2_o2_fade_set_800dee08(1,2,0x14,0x14);
  overlay_2_o2_group_set_800dedf0(1,0xc80);
  overlay_2_o2_entry_reset_800deca8(1,7);
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x3d;
  if ((iVar1 == 2) || (iVar1 == 6)) {
    *DAT_80112df8 = 1;
    DAT_80112df8[1] = 0;
  }
  if ((iVar1 != 0) && (*(int *)(_DAT_800bce60 + 300) != 0)) {
    DAT_80112df8[9] = 0;
    overlay_2_o2_fade_set_800dee08(1,0,0,0);
    *DAT_80112df8 = 0;
    DAT_80112df8[1] = 0;
    func_0x8002db4c(0x3b);
  }
  return 1;
}



/* 800ea2e8 */
/* upstream candidate. loop */


void overlay_2_o2_save_records_begin_800ea2e8(void)

{
  uint uVar1;
  
  overlay_2_o2_group_set_800dedf0(1,0xd00);
  overlay_2_o2_entry_reset_800deca8(1,8);
  overlay_2_o2_entry_reset_800deca8(1,0xb);
  overlay_2_o2_fade_set_800dee08(1,1,0,0x14);
  overlay_2_o2_fade_set_800dee08(0xf,1,0,0x14);
  uVar1 = 0;
                    /* Possible PsyQ macro: setPolyGT4() + setSemiTrans(polyGT4, 1) */
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x3e;
  *(undefined *)(DAT_80112df8 + 9) = 1;
  do {
    if (*(byte *)(DAT_80112df8 + 6) == uVar1) {
      *(undefined *)(uVar1 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 0;
    }
    else {
      *(undefined *)(uVar1 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 1;
    }
    uVar1 = uVar1 + 1;
  } while ((int)uVar1 < 6);
  *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x01';
  return;
}



/* 800ea3f4 */
/* upstream candidate. loop / visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_save_record_input_800ea3f4(void)

{
  char cVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  iVar2 = overlay_2_o2_fade_state_800dee84(1);
  iVar3 = overlay_2_o2_card_status_800e267c(DAT_80112df8[4]);
  uVar4 = 0;
  do {
    if ((byte)DAT_80112df8[6] == uVar4) {
      *(undefined *)(uVar4 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 0;
    }
    else {
      *(undefined *)(uVar4 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 1;
    }
    uVar4 = uVar4 + 1;
  } while ((int)uVar4 < 6);
  overlay_2_o2_pilot_record_text_800e6c4c(DAT_80112df8[6],DAT_80112df8[5],DAT_80112df8[10]);
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x1e) = 0;
  if ((iVar3 == 2) || (iVar3 == 6)) {
    *DAT_80112df8 = 3;
    DAT_80112df8[1] = 0;
  }
  if (iVar3 != 0) {
    if (iVar2 == 2) {
      if ((*(uint *)(_DAT_800bce60 + 0x130) & 8) != 0) {
        if ((byte)DAT_80112df8[6] < 5) {
          DAT_80112df8[6] = DAT_80112df8[6] + 1;
        }
        else {
          DAT_80112df8[6] = 0;
        }
        func_0x8002db4c(0x3d);
      }
      if ((*(uint *)(_DAT_800bce60 + 0x130) & 4) != 0) {
        cVar1 = DAT_80112df8[6] + -1;
        if (DAT_80112df8[6] == '\0') {
          cVar1 = '\x05';
        }
        DAT_80112df8[6] = cVar1;
        func_0x8002db4c(0x3d);
      }
    }
    if ((((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
        ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) || (iVar2 == 0)) {
      if ((iVar2 == 0) || (iVar2 == 3)) {
        if (DAT_80112df8[3] == '\x01') {
          overlay_2_o2_fade_set_800dee08(1,0,0,0);
          *DAT_80112df8 = 0xe;
          DAT_80112df8[1] = 0;
        }
      }
      else {
        overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
        DAT_80112df8[3] = 1;
        func_0x8002db4c(0x3c);
      }
    }
    if ((((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
        ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) || (iVar2 == 0)) {
      if ((iVar2 == 0) || (iVar2 == 3)) {
        if (DAT_80112df8[3] == '\x02') {
          overlay_2_o2_fade_set_800dee08(1,0,0,0);
          *DAT_80112df8 = 0;
          DAT_80112df8[1] = 0;
        }
      }
      else {
        overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
        DAT_80112df8[3] = 2;
        func_0x8002db4c(0x3b);
      }
    }
  }
  return 0;
}



/* 800ea744 */
/* upstream candidate. loop */


void overlay_2_o2_save_record_confirm_begin_800ea744(void)

{
  undefined uVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  
  overlay_2_o2_pilot_record_text_800e6c4c(*(undefined *)(DAT_80112df8 + 6),*(undefined *)(DAT_80112df8 + 5),
               *(undefined *)(DAT_80112df8 + 10));
  *(undefined *)(DAT_80112df8 + 3) = 0;
  iVar3 = 0;
  if (*(char *)(DAT_80112df8 + 10) == '\0') {
    uVar4 = (uint)*(byte *)(DAT_80112df8 + 5);
    uVar1 = *(undefined *)(DAT_80112df8 + 6);
LAB_800ea7b4:
    iVar3 = overlay_2_o2_pilot_progress_bit_800e42ac(uVar4,uVar1);
  }
  else if (*(char *)(DAT_80112df8 + 10) == '\x01') {
    uVar1 = *(undefined *)(DAT_80112df8 + 6);
    uVar4 = 0xffffffff;
    goto LAB_800ea7b4;
  }
  if (iVar3 == 1) {
    cVar2 = *(char *)(DAT_80112df8 + 1) + '\x02';
  }
  else {
    if (iVar3 != 0) goto LAB_800ea820;
    cVar2 = *(char *)(DAT_80112df8 + 1) + '\x01';
  }
  *(char *)(DAT_80112df8 + 1) = cVar2;
  overlay_2_o2_fade_set_800dee08(2,1,0,0x14);
LAB_800ea820:
  overlay_2_o2_fade_set_800dee08(4,1,0,0x14);
  uVar4 = 0;
  do {
    if (*(byte *)(DAT_80112df8 + 6) == uVar4) {
      *(undefined *)(uVar4 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 0;
    }
    else {
      *(undefined *)(uVar4 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 1;
    }
    uVar4 = uVar4 + 1;
  } while ((int)uVar4 < 6);
  return;
}



/* 800ea8ac */
/* upstream candidate. loop / visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_save_empty_record_input_800ea8ac(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar1 = overlay_2_o2_card_status_800e267c(DAT_80112df8[4]);
  overlay_2_o2_pilot_record_text_800e6c4c(DAT_80112df8[6],DAT_80112df8[5],DAT_80112df8[10]);
  iVar2 = overlay_2_o2_fade_state_800dee84(2);
  uVar3 = 0;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x3f;
  do {
    if ((byte)DAT_80112df8[6] == uVar3) {
      if ((*(uint *)(_DAT_800bce60 + 0x124) & 0x10) == 0) {
        *(undefined *)(uVar3 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 0;
      }
      else {
        *(undefined *)(uVar3 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 3;
      }
    }
    else {
      *(undefined *)(uVar3 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 1;
    }
    uVar3 = uVar3 + 1;
  } while ((int)uVar3 < 6);
  *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 9) = DAT_80112df8[6] + '\x01';
  *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x1e) = DAT_80112df8[6] + '\x01';
  if ((iVar1 == 2) || (iVar1 == 6)) {
    *DAT_80112df8 = 3;
    DAT_80112df8[1] = 0;
  }
  if (iVar1 != 0) {
    if (((*(uint *)(_DAT_800bce60 + 300) & 0x40) != 0) || (iVar2 == 0)) {
      if ((iVar2 == 0) || (iVar2 == 3)) {
        if (DAT_80112df8[3] == '\x01') {
          overlay_2_o2_fade_set_800dee08(2,0,0,0);
          overlay_2_o2_fade_set_800dee08(4,0,0,0);
          *DAT_80112df8 = 0xf;
          DAT_80112df8[1] = 0;
        }
      }
      else {
        overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
        overlay_2_o2_fade_set_800dee08(4,3,0xffffffff,0xffffffff);
        DAT_80112df8[3] = 1;
        func_0x8002db4c(0x3c);
      }
    }
    if ((((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
        ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) || (iVar2 == 0)) {
      if ((iVar2 == 0) || (iVar2 == 3)) {
        if (DAT_80112df8[3] == '\x02') {
          overlay_2_o2_fade_set_800dee08(2,0,0,0);
          overlay_2_o2_fade_set_800dee08(4,0,0,0);
          *DAT_80112df8 = 0xd;
          DAT_80112df8[1] = 0;
        }
      }
      else {
        overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
        overlay_2_o2_fade_set_800dee08(4,3,0xffffffff,0xffffffff);
        DAT_80112df8[3] = 2;
        func_0x8002db4c(0x3b);
      }
    }
  }
  return 0;
}



/* 800eac04 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_save_existing_record_input_800eac04(void)

{
  int iVar1;
  int iVar2;
  undefined uVar3;
  uint uVar4;
  
  iVar1 = overlay_2_o2_fade_state_800dee84(2);
  iVar2 = overlay_2_o2_card_status_800e267c(DAT_80112df8[4]);
  overlay_2_o2_pilot_record_text_800e6c4c(DAT_80112df8[6],DAT_80112df8[5],DAT_80112df8[10]);
  uVar4 = 0;
                    /* Possible PsyQ macro: setLineF2() */
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x40;
  do {
    if ((byte)DAT_80112df8[6] == uVar4) {
      if ((*(uint *)(_DAT_800bce60 + 0x124) & 0x10) == 0) {
        *(undefined *)(uVar4 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 0;
      }
      else {
        *(undefined *)(uVar4 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 3;
      }
    }
    else {
      *(undefined *)(uVar4 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 1;
    }
    uVar4 = uVar4 + 1;
  } while ((int)uVar4 < 6);
  *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 9) = DAT_80112df8[6] + '\x01';
  *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x1e) = DAT_80112df8[6] + '\x01';
  if ((iVar2 == 2) || (iVar2 == 6)) {
    uVar3 = 3;
  }
  else {
    if (iVar2 == 0) {
      return;
    }
    if (((*(uint *)(_DAT_800bce60 + 300) & 0x40) != 0) || (iVar1 == 0)) {
      if ((iVar1 == 0) || (iVar1 == 3)) {
        if (DAT_80112df8[3] == '\x01') {
          overlay_2_o2_fade_set_800dee08(2,0,0,0);
          overlay_2_o2_fade_set_800dee08(4,0,0,0);
          *DAT_80112df8 = 0xf;
          DAT_80112df8[1] = 0;
        }
      }
      else {
        overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
        overlay_2_o2_fade_set_800dee08(4,3,0xffffffff,0xffffffff);
        DAT_80112df8[3] = 1;
        func_0x8002db4c(0x3c);
      }
    }
    if ((((*(uint *)(_DAT_800bce60 + 300) & 0x20) == 0) ||
        ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) != 0)) && (iVar1 != 0)) {
      return;
    }
    if ((iVar1 != 0) && (iVar1 != 3)) {
      overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
      overlay_2_o2_fade_set_800dee08(4,3,0xffffffff,0xffffffff);
      DAT_80112df8[3] = 2;
      func_0x8002db4c(0x3b);
      return;
    }
    if (DAT_80112df8[3] != '\x02') {
      return;
    }
    overlay_2_o2_fade_set_800dee08(2,0,0,0);
    overlay_2_o2_fade_set_800dee08(4,0,0,0);
    uVar3 = 0xd;
  }
  *DAT_80112df8 = uVar3;
  DAT_80112df8[1] = 0;
  return;
}



/* 800eaf44 */
/* upstream candidate. loop */


void overlay_2_o2_save_record_write_begin_800eaf44(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = overlay_2_o2_pilot_progress_800e458c();
  overlay_2_o2_pilot_record_text_800e6c4c(*(undefined *)(DAT_80112df8 + 6),*(undefined *)(DAT_80112df8 + 5),
               *(undefined *)(DAT_80112df8 + 10));
  *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x01';
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x41;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x1e) = 0;
  overlay_2_o2_pilot_snapshot_store_800e2ab4();
  uVar2 = 0;
  do {
    if (*(byte *)(DAT_80112df8 + 6) == uVar2) {
      *(undefined *)(uVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 0;
    }
    else {
      *(undefined *)(uVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 1;
    }
    uVar2 = uVar2 + 1;
  } while ((int)uVar2 < 6);
  if ((iVar1 >> (*(byte *)(DAT_80112df8 + 6) & 0x1f) & 1U) == 0) {
    *(undefined *)(DAT_80112df8 + 10) = 1;
  }
  else {
    *(undefined *)(DAT_80112df8 + 10) = 0;
  }
  return;
}



/* 800eb064 */
/* upstream candidate. loop */


void overlay_2_o2_save_record_pilot_step_800eb064(void)

{
  int iVar1;
  uint uVar2;
  
  overlay_2_o2_pilot_record_text_800e6c4c(*(undefined *)(DAT_80112df8 + 6),*(undefined *)(DAT_80112df8 + 5),
               *(undefined *)(DAT_80112df8 + 10));
  iVar1 = overlay_2_o2_card_slot_write_800e5a28(*(undefined *)(DAT_80112df8 + 4),*(undefined *)(DAT_80112df8 + 5),
                       *(undefined *)(DAT_80112df8 + 6),1);
  if (iVar1 == -1) {
    *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x02';
  }
  if (iVar1 == 1) {
    *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x01';
    overlay_2_o2_pilot_summary_store_800e2f44();
  }
  uVar2 = 0;
  do {
    if (*(byte *)(DAT_80112df8 + 6) == uVar2) {
      *(undefined *)(uVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 0;
    }
    else {
      *(undefined *)(uVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 1;
    }
    uVar2 = uVar2 + 1;
  } while ((int)uVar2 < 6);
  return;
}



/* 800eb174 */
/* upstream candidate. loop */


void overlay_2_o2_save_record_summary_step_800eb174(void)

{
  int iVar1;
  uint uVar2;
  
  overlay_2_o2_pilot_record_text_800e6c4c(DAT_80112df8[6],DAT_80112df8[5],DAT_80112df8[10]);
  iVar1 = overlay_2_o2_card_record_write_800e5ca4(DAT_80112df8[4],DAT_80112df8[5],DAT_80112df8[6],1);
  if (iVar1 == -1) {
    DAT_80112df8[1] = DAT_80112df8[1] + '\x01';
  }
  if (iVar1 == 1) {
    *DAT_80112df8 = 0x10;
    DAT_80112df8[1] = 0;
  }
  uVar2 = 0;
  do {
    if ((byte)DAT_80112df8[6] == uVar2) {
      *(undefined *)(uVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 0;
    }
    else {
      *(undefined *)(uVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 2) = 1;
    }
    uVar2 = uVar2 + 1;
  } while ((int)uVar2 < 6);
  return;
}



/* 800eb280 */
/* upstream candidate. visible returns 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_save_record_error_input_800eb280(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_card_status_800e267c(DAT_80112df8[4]);
  overlay_2_o2_fade_set_800dee08(1,2,0x14,0x14);
  overlay_2_o2_group_set_800dedf0(1,0xc80);
  overlay_2_o2_entry_reset_800deca8(1,7);
  if ((iVar1 == 2) || (iVar1 == 6)) {
    *DAT_80112df8 = 1;
    DAT_80112df8[1] = 0;
  }
  if ((iVar1 != 0) &&
     (*(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x43, *(int *)(_DAT_800bce60 + 300) != 0))
  {
    overlay_2_o2_fade_set_800dee08(1,0,0,0);
    *DAT_80112df8 = 0;
    DAT_80112df8[1] = 0;
    func_0x8002db4c(0x3b);
  }
  return 1;
}



/* 800eb388 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_save_pilot_display_begin_800eb388(void)

{
  overlay_2_o2_group_set_800dedf0(1,0xe00);
  overlay_2_o2_entry_reset_800deca8(1,9);
  *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x01';
  *(undefined *)(DAT_80112df8 + 7) = 0;
  *(undefined *)(DAT_80112df8 + 9) = 0;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x44;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x1e) = 0;
  *(undefined *)(_DAT_800bce60 + 0x95d) = *(undefined *)(DAT_80112df8 + 6);
  return;
}



/* 800eb42c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_save_pilot_display_wait_800eb42c(void)

{
  undefined uVar1;
  undefined4 uVar2;
  
  overlay_2_o2_text_at_800f33a8(0x4a,0xd6);
  uVar2 = overlay_2_o2_pilot_name_800e425c(0);
  overlay_2_o2_text_printf_800f4ae0(uVar2);
  if ((0x78 < (byte)DAT_80112df8[7]) || (*(int *)(_DAT_800bce60 + 300) != 0)) {
    uVar1 = overlay_2_o2_save_exit_800e69a8(*(undefined4 *)(DAT_80112dc4 + 0xe0));
    *DAT_80112df8 = uVar1;
    DAT_80112df8[1] = 0;
    DAT_80112df8[7] = 0;
  }
  DAT_80112df8[7] = DAT_80112df8[7] + '\x01';
  return;
}



/* 800eb4f4 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_exit_confirm_begin_800eb4f4(void)

{
  *(undefined *)(DAT_80112df8 + 8) = 1;
  overlay_2_o2_group_set_800dedf0(1,0xc01);
  overlay_2_o2_entry_reset_800deca8(1,0);
  overlay_2_o2_fade_set_800dee08(2,1,0,0x14);
  *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x01';
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x45;
  return;
}



/* 800eb57c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_save_exit_confirm_input_800eb57c(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_fade_state_800dee84(2);
  if ((((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
      ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) || (iVar1 == 0)) {
    if ((iVar1 == 0) || (iVar1 == 3)) {
      if (DAT_80112df8[3] == '\x01') {
        overlay_2_o2_fade_set_800dee08(2,0,0,0);
        *DAT_80112df8 = 0x12;
        DAT_80112df8[1] = 0;
      }
    }
    else {
      overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
      DAT_80112df8[3] = 1;
      func_0x8002db4c(0x3c);
    }
  }
  if ((((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
      ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) || (iVar1 == 0)) {
    if ((iVar1 == 0) || (iVar1 == 3)) {
      if (DAT_80112df8[3] == '\x02') {
        overlay_2_o2_fade_set_800dee08(2,0,0,0);
        DAT_80112df8[2] = 2;
        *(uint *)(_DAT_800bce60 + 0x96c) = *(uint *)(_DAT_800bce60 + 0x96c) | 2;
      }
    }
    else {
      overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
      DAT_80112df8[3] = 2;
      func_0x8002db4c(0x3b);
    }
  }
  return;
}



/* 800eb73c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_save_disc_prompt_800eb73c(void)

{
  char *pcVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  
  *(undefined *)(_DAT_800bce60 + 0x95e) = 0;
  iVar4 = overlay_2_o2_cards_poll_end_800e264c();
  if (iVar4 == 0) {
    return;
  }
  iVar4 = func_0x8002b504();
  if (iVar4 == 0) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x49;
    return;
  }
  cVar2 = (&DAT_80112750)[*(short *)(_DAT_800bce60 + 0x38c)];
  if ((cVar2 == '\x03') || (iVar4 == 3)) {
LAB_800eb8e0:
    *(undefined *)(DAT_80112df8 + 2) = 1;
  }
  else {
    if ((iVar4 == 4) || (iVar4 == -1)) {
      if (cVar2 == '\x01') {
        *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = *(char *)(DAT_80112df8 + 0x18) + 'F';
      }
      if ((&DAT_80112750)[*(short *)(_DAT_800bce60 + 0x38c)] == '\x02') {
        *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = *(char *)(DAT_80112df8 + 0x18) + 'G';
      }
      func_0x8002b428();
    }
    else {
      if (iVar4 == 1) {
        if (cVar2 == '\x01') {
          *(undefined *)(DAT_80112df8 + 2) = 1;
          return;
        }
        *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = *(char *)(DAT_80112df8 + 0x18) + 'G';
        func_0x8002b428();
        iVar3 = DAT_80112df8;
        pcVar1 = (char *)(DAT_80112df8 + 1);
        *(undefined2 *)(DAT_80112df8 + 0x18) = 0x1f;
        *(char *)(iVar3 + 1) = *pcVar1 + '\x01';
      }
      if (iVar4 != 2) {
        return;
      }
      if ((&DAT_80112750)[*(short *)(_DAT_800bce60 + 0x38c)] == '\x02') goto LAB_800eb8e0;
      *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = *(char *)(DAT_80112df8 + 0x18) + 'F';
      func_0x8002b428();
    }
    iVar4 = DAT_80112df8;
    pcVar1 = (char *)(DAT_80112df8 + 1);
    *(undefined2 *)(DAT_80112df8 + 0x18) = 0x1f;
    *(char *)(iVar4 + 1) = *pcVar1 + '\x01';
  }
  return;
}



/* 800eb944 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_disc_wait_open_800eb944(void)

{
  int iVar1;
  
  iVar1 = func_0x8002b528();
  if (iVar1 == 3) {
    *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x01';
  }
  return;
}



/* 800eb98c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_disc_wait_ready_800eb98c(void)

{
  int iVar1;
  
  iVar1 = func_0x8002b528();
  if (iVar1 == 1) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x49;
    *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + -2;
  }
  return;
}



/* 800eb9ec */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_save_menu_init_800eb9ec(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  
  iVar5 = 0;
  *(short *)(DAT_80112dc4 + 0x86) = *(short *)(DAT_80112dc4 + 0x86) + 1;
  DAT_80112df8 = (undefined *)func_0x80027410(0x1c);
  do {
    uVar3 = func_0x80027410(0x2000);
    iVar4 = iVar5 * 4;
    iVar5 = iVar5 + 1;
    *(undefined4 *)(DAT_80112df8 + iVar4 + 0x10) = uVar3;
    puVar1 = DAT_80112df8;
  } while (iVar5 < 2);
  uVar3 = *(undefined4 *)(DAT_80112df8 + *(int *)(_DAT_800bce60 + 4) * 4 + 0x10);
  *DAT_80112df8 = 0;
  puVar2 = DAT_80112df8;
  *(undefined4 *)(puVar1 + 0xc) = uVar3;
  puVar2[1] = 0;
  DAT_80112df8[2] = 0;
  DAT_80112df8[3] = 0;
  DAT_80112df8[4] = 0;
  DAT_80112df8[5] = 0;
  DAT_80112df8[6] = 0;
  DAT_80112df8[7] = 0;
  DAT_80112df8[8] = 1;
  DAT_80112df8[9] = 0;
  DAT_80112df8[10] = 0;
  puVar1 = DAT_80112df8;
  *(undefined2 *)(DAT_80112df8 + 0x18) = 0;
  *(undefined2 *)(puVar1 + 0x1a) = 0;
  overlay_2_o2_hangar_effect3_begin_80100fac();
  overlay_2_o2_set_scripts_800de908(*(undefined4 *)(DAT_80112dc4 + 0x158),0xc,1);
  overlay_2_o2_group_set_800dedf0(0,0);
  overlay_2_o2_group_set_800dedf0(1,0);
  overlay_2_o2_group_set_800dedf0(2,0);
  overlay_2_o2_upload_pack_800ecda8(*(undefined4 *)(DAT_80112dc4 + 0xac));
  overlay_2_o2_upload_pack_800ecda8(*(undefined4 *)(*(int *)(DAT_80112dc4 + 0x18) + 0x18));
  overlay_2_o2_pilot_state_init_800e3e3c();
  overlay_2_o2_card_events_open_800e3fcc();
  overlay_2_o2_cards_poll_begin_800e25d4();
  overlay_2_o2_fade_set_800dee08(0xf,1,0,0x14);
  uVar3 = 0;
  if (*(int *)(DAT_80112da8 + 0x14) != 0) {
    uVar3 = 3;
  }
  overlay_2_o2_hangar_effect1_set_800ff19c(uVar3);
  return;
}



/* 800ebbd0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_save_audio_fade_begin_800ebbd0(void)

{
  int iVar1;
  
  iVar1 = _DAT_800bce48;
  if (*(int *)(DAT_80112da8 + 0x14) == 0) {
    *(short *)(DAT_80112dc4 + 0x86) = *(short *)(DAT_80112dc4 + 0x86) + 1;
    if (*(char *)(iVar1 + 0x10) == -0x71) {
                    /* Probable PsyQ macro: setPolyF3() */
      *(undefined *)(DAT_80112df8 + 7) = 0x20;
      return;
    }
    *(undefined *)(DAT_80112df8 + 7) = 1;
  }
  return;
}



/* 800ebc3c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Removing unreachable block (ram,0x800ebce0) */
/* WARNING: Removing unreachable block (ram,0x800ebca8) */
/* WARNING: Removing unreachable block (ram,0x800ebd20) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_save_audio_fade_step_800ebc3c(void)

{
  char cVar1;
  
  cVar1 = *(char *)(DAT_80112df8 + 7) + -1;
  *(char *)(DAT_80112df8 + 7) = cVar1;
  if (cVar1 == '\0') {
    *(short *)(DAT_80112dc4 + 0x86) = *(short *)(DAT_80112dc4 + 0x86) + 1;
  }
  *(char *)(_DAT_800bce48 + 4) = (char)((int)((uint)*(byte *)(DAT_80112df8 + 7) * 0x8f) >> 5);
  *(char *)((int)_DAT_800bce48 + 0x11) =
       (char)((int)((uint)*(byte *)(DAT_80112df8 + 7) * 0x87) >> 5);
  *(char *)((int)_DAT_800bce48 + 0x12) =
       (char)((int)((uint)*(byte *)(DAT_80112df8 + 7) * 0x53) >> 5);
  *_DAT_800bce48 = *_DAT_800bce48 | 8;
  return;
}



/* 800ebd48 */
/* upstream candidate. switch dispatch */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_save_menu_tick_800ebd48(void)

{
  short sVar1;
  byte *pbVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  
  switch(*(undefined4 *)(DAT_80112dc4 + 0xe0)) {
  case 0:
  case 2:
  case 3:
    *(undefined4 *)(DAT_80112df8 + 0xc) = *(undefined4 *)(DAT_80112dc4 + 0x274);
    break;
  case 1:
  case 4:
    *(undefined4 *)(DAT_80112df8 + 0xc) = *(undefined4 *)(DAT_80112ddc + 8);
  }
  overlay_2_o2_card_poll_800e4858();
  overlay_2_o2_flag_800def94(0x28,(*(uint *)(_DAT_800bce60 + 0x124) & 0x10) != 0);
  if (DAT_80112df8[8] == 0) {
    overlay_2_o2_flag_800def94(0x10,DAT_80112df8[4]);
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x10) = 2;
  }
  overlay_2_o2_flag_800def94(0x11,0);
  overlay_2_o2_text_font_800f35b8(4);
  overlay_2_o2_text_semi_800f33f8(2);
  overlay_2_o2_text_fold_800f34c8(1,10,0x14);
  uVar3 = overlay_2_o2_fade_value_800deea8(0xf);
  overlay_2_o2_text_frame_mode_800f34b0(uVar3);
  overlay_2_o2_text_rgb_800f33d0(0x80,0x80,0x80);
  overlay_2_o2_text_at_800f33a8(0x32,0x49);
  overlay_2_o2_text_printf_800f4ae0(_DAT_800bce60 + 0x948);
  (**(code **)((&PTR_PTR_FUN_8010b30c)[*DAT_80112df8] + (uint)DAT_80112df8[1] * 4))();
  if (DAT_80112df8[9] != 1) {
    iVar4 = *(int *)(_DAT_800bce60 + 0x20);
    iVar5 = iVar4;
    if (iVar4 < 0) {
      iVar5 = iVar4 + 0x3f;
    }
    uVar3 = overlay_2_o2_save_spinner_800e6dfc(0xe3,0x157,*(undefined4 *)(DAT_80112dc4 + 8),
                         (iVar4 + (iVar5 >> 6) * -0x40) * 0x40,*(undefined4 *)(DAT_80112df8 + 0xc));
    *(undefined4 *)(DAT_80112df8 + 0xc) = uVar3;
  }
  switch(*(undefined4 *)(DAT_80112dc4 + 0xe0)) {
  case 0:
  case 2:
  case 3:
    *(undefined4 *)(DAT_80112dc4 + 0x274) = *(undefined4 *)(DAT_80112df8 + 0xc);
    break;
  case 1:
  case 4:
    *(undefined4 *)(DAT_80112ddc + 8) = *(undefined4 *)(DAT_80112df8 + 0xc);
  }
  if (DAT_80112df8[2] != 1) {
    if (DAT_80112df8[2] != 2) {
      return;
    }
    overlay_2_o2_card_events_close_800e419c();
    *(undefined4 *)(DAT_80112dc4 + 0x94) = 0x60000004;
    return;
  }
  overlay_2_o2_card_events_close_800e419c();
  overlay_2_o2_set_scripts_800de908(*(undefined4 *)(DAT_80112dc4 + 0x15c),0x1b,0);
  pbVar2 = DAT_80112df8;
  iVar5 = DAT_80112dc4;
  *(undefined2 *)(DAT_80112dc4 + 0x84) = 7;
  *(undefined2 *)(iVar5 + 0x86) = 0;
  func_0x80027538(pbVar2);
  iVar5 = _DAT_800bce60;
  if (*(int *)(DAT_80112dc4 + 0xe0) != 0) goto LAB_800ec0c8;
  sVar1 = *(short *)(_DAT_800bce60 + 0x38c);
  if (sVar1 == 0x23) {
LAB_800ec078:
    *(undefined2 *)(_DAT_800bce60 + 0x954) = 2;
    iVar4 = DAT_80112dc4;
    *(uint *)(iVar5 + 0x96c) = *(uint *)(iVar5 + 0x96c) | 1;
    *(undefined4 *)(iVar4 + 0x94) = 0x60000003;
  }
  else {
    if (sVar1 < 0x24) {
      if (sVar1 == 0x14) goto LAB_800ec078;
    }
    else if ((sVar1 == 0x28) || (sVar1 == 0x2d)) goto LAB_800ec078;
    *(uint *)(_DAT_800bce60 + 0x96c) = *(uint *)(_DAT_800bce60 + 0x96c) & 0xfffffffe;
  }
LAB_800ec0c8:
  *(uint *)(_DAT_800bce60 + 0x96c) = *(uint *)(_DAT_800bce60 + 0x96c) & 0xfffffff7;
  return;
}



/* 800ebd50 */
/* unresolved. switch dispatch */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800ebd50(void)

{
  short sVar1;
  byte *pbVar2;
  int in_v0;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  
  switch(*(undefined4 *)(in_v0 + 0xe0)) {
  case 0:
  case 2:
  case 3:
    *(undefined4 *)(DAT_80112df8 + 0xc) = *(undefined4 *)(DAT_80112dc4 + 0x274);
    break;
  case 1:
  case 4:
    *(undefined4 *)(DAT_80112df8 + 0xc) = *(undefined4 *)(DAT_80112ddc + 8);
  }
  overlay_2_o2_card_poll_800e4858();
  overlay_2_o2_flag_800def94(0x28,(*(uint *)(_DAT_800bce60 + 0x124) & 0x10) != 0);
  if (DAT_80112df8[8] == 0) {
    overlay_2_o2_flag_800def94(0x10,DAT_80112df8[4]);
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x10) = 2;
  }
  overlay_2_o2_flag_800def94(0x11,0);
  overlay_2_o2_text_font_800f35b8(4);
  overlay_2_o2_text_semi_800f33f8(2);
  overlay_2_o2_text_fold_800f34c8(1,10,0x14);
  uVar3 = overlay_2_o2_fade_value_800deea8(0xf);
  overlay_2_o2_text_frame_mode_800f34b0(uVar3);
  overlay_2_o2_text_rgb_800f33d0(0x80,0x80,0x80);
  overlay_2_o2_text_at_800f33a8(0x32,0x49);
  overlay_2_o2_text_printf_800f4ae0(_DAT_800bce60 + 0x948);
  (**(code **)((&PTR_PTR_FUN_8010b30c)[*DAT_80112df8] + (uint)DAT_80112df8[1] * 4))();
  if (DAT_80112df8[9] != 1) {
    iVar4 = *(int *)(_DAT_800bce60 + 0x20);
    iVar5 = iVar4;
    if (iVar4 < 0) {
      iVar5 = iVar4 + 0x3f;
    }
    uVar3 = overlay_2_o2_save_spinner_800e6dfc(0xe3,0x157,*(undefined4 *)(DAT_80112dc4 + 8),
                         (iVar4 + (iVar5 >> 6) * -0x40) * 0x40,*(undefined4 *)(DAT_80112df8 + 0xc));
    *(undefined4 *)(DAT_80112df8 + 0xc) = uVar3;
  }
  switch(*(undefined4 *)(DAT_80112dc4 + 0xe0)) {
  case 0:
  case 2:
  case 3:
    *(undefined4 *)(DAT_80112dc4 + 0x274) = *(undefined4 *)(DAT_80112df8 + 0xc);
    break;
  case 1:
  case 4:
    *(undefined4 *)(DAT_80112ddc + 8) = *(undefined4 *)(DAT_80112df8 + 0xc);
  }
  if (DAT_80112df8[2] != 1) {
    if (DAT_80112df8[2] != 2) {
      return;
    }
    overlay_2_o2_card_events_close_800e419c();
    *(undefined4 *)(DAT_80112dc4 + 0x94) = 0x60000004;
    return;
  }
  overlay_2_o2_card_events_close_800e419c();
  overlay_2_o2_set_scripts_800de908(*(undefined4 *)(DAT_80112dc4 + 0x15c),0x1b,0);
  pbVar2 = DAT_80112df8;
  iVar5 = DAT_80112dc4;
  *(undefined2 *)(DAT_80112dc4 + 0x84) = 7;
  *(undefined2 *)(iVar5 + 0x86) = 0;
  func_0x80027538(pbVar2);
  iVar5 = _DAT_800bce60;
  if (*(int *)(DAT_80112dc4 + 0xe0) != 0) goto LAB_800ec0c8;
  sVar1 = *(short *)(_DAT_800bce60 + 0x38c);
  if (sVar1 == 0x23) {
LAB_800ec078:
    *(undefined2 *)(_DAT_800bce60 + 0x954) = 2;
    iVar4 = DAT_80112dc4;
    *(uint *)(iVar5 + 0x96c) = *(uint *)(iVar5 + 0x96c) | 1;
    *(undefined4 *)(iVar4 + 0x94) = 0x60000003;
  }
  else {
    if (sVar1 < 0x24) {
      if (sVar1 == 0x14) goto LAB_800ec078;
    }
    else if ((sVar1 == 0x28) || (sVar1 == 0x2d)) goto LAB_800ec078;
    *(uint *)(_DAT_800bce60 + 0x96c) = *(uint *)(_DAT_800bce60 + 0x96c) & 0xfffffffe;
  }
LAB_800ec0c8:
  *(uint *)(_DAT_800bce60 + 0x96c) = *(uint *)(_DAT_800bce60 + 0x96c) & 0xfffffff7;
  return;
}


