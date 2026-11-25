/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800e415c */
/* upstream candidate. body: *(undefined4 *)(DAT_80112df0 + 0x28) = 0; return; */


void overlay_2_o2_cards_poll_disable_800e415c(void)

{
  *(undefined4 *)(DAT_80112df0 + 0x28) = 0;
  return;
}



/* 800e416c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_pilots_init_800e416c(void)

{
  overlay_2_o2_pilots_alloc_800e37f8();
  overlay_2_o2_card_events_open_800e3fcc();
  overlay_2_o2_pilot_state_init_800e3e3c();
  return;
}



/* 800e419c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_card_events_close_800e419c(void)

{
  func_0x800af3b8();
  func_0x800af338(*(undefined4 *)(DAT_80112df0 + 4));
  func_0x800af338(*(undefined4 *)(DAT_80112df0 + 8));
  func_0x800af338(*(undefined4 *)(DAT_80112df0 + 0xc));
  func_0x800af338(*(undefined4 *)(DAT_80112df0 + 0x10));
  func_0x800af338(*(undefined4 *)(DAT_80112df0 + 0x14));
  func_0x800af338(*(undefined4 *)(DAT_80112df0 + 0x18));
  func_0x800af338(*(undefined4 *)(DAT_80112df0 + 0x1c));
  func_0x800af3c8();
  return;
}



/* 800e4254 */
/* listing expression. body: return; */


void overlay_2_empty_return_800e4254(void)

{
  return;
}



/* 800e425c */
/* upstream candidate. Purpose unresolved */


undefined * overlay_2_o2_pilot_name_800e425c(int param_1)

{
  if (param_1 == 0) {
    return (undefined *)(*(int *)(DAT_80112df0 + 0x2f8) + 8);
  }
  if (param_1 < 4) {
    return (undefined *)(*(int *)(DAT_80112df0 + (param_1 + -1) * 4 + 0x2ec) + 8);
  }
  return &DAT_800ccdb4;
}



/* 800e42ac */
/* upstream candidate. Purpose unresolved */


uint overlay_2_o2_pilot_progress_bit_800e42ac(int param_1,uint param_2)

{
  if (param_1 != -1) {
    return (int)*(short *)(*(int *)(DAT_80112df0 + param_1 * 4 + 0x2ec) + 0x16) >> (param_2 & 0x1f)
           & 1;
  }
  return (int)*(short *)(*(int *)(DAT_80112df0 + 0x2f8) + 0x16) >> (param_2 & 0x1f) & 1;
}



/* 800e430c */
/* upstream candidate. body: return (int)*(short *)(DAT_80112df0 + 0x4e); */


int overlay_2_o2_card_selection_800e430c(void)

{
  return (int)*(short *)(DAT_80112df0 + 0x4e);
}



/* 800e4324 */
/* upstream candidate. visible returns 0xffffffff */


uint overlay_2_o2_pilot_slot_used_800e4324(uint param_1)

{
  if (param_1 < 3) {
    return (int)(uint)*(byte *)(*(int *)(DAT_80112df0 + 0x2e8) + 8) >> (param_1 & 0x1f) & 1;
  }
  return 0xffffffff;
}



/* 800e435c */
/* upstream candidate. body: return (&PTR_DAT_8010b1b8) [*(byte *)(*(int *)(DAT_80112df0 + (param_1 & 0xff) * 4 + 0x2fc) + 0x112)]; */


undefined * overlay_2_o2_pilot_record_name_800e435c(uint param_1)

{
  return (&PTR_DAT_8010b1b8)
         [*(byte *)(*(int *)(DAT_80112df0 + (param_1 & 0xff) * 4 + 0x2fc) + 0x112)];
}



/* 800e4394 */
/* upstream candidate. body: return *(undefined *)(*(int *)(DAT_80112df0 + 0x314) + 0x112); */


undefined overlay_2_o2_pilot_record_code_800e4394(void)

{
  return *(undefined *)(*(int *)(DAT_80112df0 + 0x314) + 0x112);
}



/* 800e43b4 */
/* upstream candidate. loop */


undefined1 * overlay_2_o2_pilot_time_text_800e43b4(uint param_1)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = *(int *)(*(int *)(DAT_80112df0 + (param_1 & 0xff) * 4 + 0x2fc) + 0x114);
  if (107999999 < iVar3) {
    iVar3 = 107999999;
  }
  if (iVar3 < 0) {
    iVar3 = 0;
  }
  func_0x800ae8f8(&DAT_80112de0,s__3d__2d__2d_800ccddc,iVar3 / 0x1a5e0,
                  iVar3 / 0x708 + (iVar3 / 0x1a5e0) * -0x3c,iVar3 / 0x1e + (iVar3 / 0x708) * -0x3c);
  pcVar1 = &DAT_80112de0;
  iVar3 = 0;
  do {
    if (*pcVar1 == ' ') {
      *pcVar1 = '0';
    }
    iVar2 = iVar3 + 1;
    pcVar1 = &DAT_80112de1 + iVar3;
    iVar3 = iVar2;
  } while (iVar2 < 0xc);
  return &DAT_80112de0;
}



/* 800e44e0 */
/* upstream candidate. body: return (&PTR_s_test_map_8010b06c) [*(byte *)(*(int *)(DAT_80112df0 + (param_1 & 0xff) * 4 + 0x2fc) + 0x113)]; */


undefined * overlay_2_o2_pilot_record_label_800e44e0(uint param_1)

{
  return (&PTR_s_test_map_8010b06c)
         [*(byte *)(*(int *)(DAT_80112df0 + (param_1 & 0xff) * 4 + 0x2fc) + 0x113)];
}



/* 800e4518 */
/* upstream candidate. body: return (&PTR_DAT_8010b160) [(byte)(&DAT_8010b178) [*(byte *)(*(int *)(DAT_80112df0 + (param_1 & 0xff) * 4 + 0x2fc) + 0x113)]]; */


undefined * overlay_2_o2_pilot_record_category_800e4518(uint param_1)

{
  return (&PTR_DAT_8010b160)
         [(byte)(&DAT_8010b178)
                [*(byte *)(*(int *)(DAT_80112df0 + (param_1 & 0xff) * 4 + 0x2fc) + 0x113)]];
}



/* 800e4560 */
/* upstream candidate. body: return &DAT_800ccdb4; */


undefined * overlay_2_o2_pilot_default_name_800e4560(void)

{
  return &DAT_800ccdb4;
}



/* 800e456c */
/* upstream candidate. body: return *(undefined *)(*(int *)(DAT_80112df0 + 0x2e8) + 8); */


undefined overlay_2_o2_pilot_slot_mask_800e456c(void)

{
  return *(undefined *)(*(int *)(DAT_80112df0 + 0x2e8) + 8);
}



/* 800e458c */
/* upstream candidate. body: return (int)*(short *)(*(int *)(DAT_80112df0 + 0x2f8) + 0x16); */


int overlay_2_o2_pilot_progress_800e458c(void)

{
  return (int)*(short *)(*(int *)(DAT_80112df0 + 0x2f8) + 0x16);
}



/* 800e45ac */
/* upstream candidate. body: return (&PTR_DAT_8010b1c8)[*(byte *)(*(int *)(DAT_80112df0 + param_1 * 4 + 0x2ec) + 0x464)]; */


undefined * overlay_2_o2_pilot_ending_label_800e45ac(int param_1)

{
  return (&PTR_DAT_8010b1c8)[*(byte *)(*(int *)(DAT_80112df0 + param_1 * 4 + 0x2ec) + 0x464)];
}



/* 800e45e0 */
/* upstream candidate. body: return *(int *)(DAT_80112df0 + 0x2f8) + 0x45c; */


int overlay_2_o2_pilot_option_first_800e45e0(void)

{
  return *(int *)(DAT_80112df0 + 0x2f8) + 0x45c;
}



/* 800e45f8 */
/* upstream candidate. body: return *(int *)(DAT_80112df0 + 0x2f8) + 0x45d; */


int overlay_2_o2_pilot_option_second_800e45f8(void)

{
  return *(int *)(DAT_80112df0 + 0x2f8) + 0x45d;
}



/* 800e4610 */
/* upstream candidate. body: return *(int *)(DAT_80112df0 + 0x2f8) + 0x45e; */


int overlay_2_o2_pilot_option_third_800e4610(void)

{
  return *(int *)(DAT_80112df0 + 0x2f8) + 0x45e;
}



/* 800e4628 */
/* upstream candidate. body: return *(int *)(DAT_80112df0 + 0x2f8) + 0x460; */


int overlay_2_o2_pilot_option_fourth_800e4628(void)

{
  return *(int *)(DAT_80112df0 + 0x2f8) + 0x460;
}



/* 800e4640 */
/* upstream candidate. body: *(undefined *)(*(int *)(DAT_80112df0 + 0x314) + 0x112) = param_1; return; */


void overlay_2_o2_pilot_record_code_set_800e4640(undefined param_1)

{
  *(undefined *)(*(int *)(DAT_80112df0 + 0x314) + 0x112) = param_1;
  return;
}



/* 800e4658 */
/* upstream candidate. body: *(undefined *)(*(int *)(DAT_80112df0 + 0x2f8) + 0x45c) = param_1; return; */


void overlay_2_o2_pilot_option_first_set_800e4658(undefined param_1)

{
  *(undefined *)(*(int *)(DAT_80112df0 + 0x2f8) + 0x45c) = param_1;
  return;
}



/* 800e4670 */
/* upstream candidate. body: *(undefined *)(*(int *)(DAT_80112df0 + 0x2f8) + 0x45d) = param_1; return; */


void overlay_2_o2_pilot_option_second_set_800e4670(undefined param_1)

{
  *(undefined *)(*(int *)(DAT_80112df0 + 0x2f8) + 0x45d) = param_1;
  return;
}



/* 800e4688 */
/* upstream candidate. body: *(undefined *)(*(int *)(DAT_80112df0 + 0x2f8) + 0x45e) = param_1; return; */


void overlay_2_o2_pilot_option_third_set_800e4688(undefined param_1)

{
  *(undefined *)(*(int *)(DAT_80112df0 + 0x2f8) + 0x45e) = param_1;
  return;
}



/* 800e46a0 */
/* upstream candidate. loop / visible returns 0xffffffff */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint overlay_2_o2_pilot_slot_find_800e46a0(void)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 0;
  while (((((int)(uint)*(byte *)(*(int *)(DAT_80112df0 + 0x2e8) + 8) >> (uVar2 & 0x1f) & 1U) == 0 ||
          (iVar1 = func_0x800ade38(*(int *)(DAT_80112df0 + uVar2 * 4 + 0x2ec) + 8,
                                   _DAT_800bce60 + 0x948), iVar1 != 0)) ||
         (*(int *)(*(int *)(DAT_80112df0 + uVar2 * 4 + 0x2ec) + 4) !=
          *(int *)(_DAT_800bce60 + 0x968)))) {
    uVar2 = uVar2 + 1;
    if (2 < (int)uVar2) {
      return 0xffffffff;
    }
  }
  return uVar2;
}



/* 800e4760 */
/* upstream candidate. Purpose unresolved */


undefined4 overlay_2_o2_card_format_800e4760(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = overlay_2_o2_cards_poll_end_800e264c();
  uVar2 = 0;
  if (iVar1 != 0) {
    iVar1 = func_0x800ad808(param_1 << 4);
    overlay_2_o2_cards_poll_begin_800e25d4();
    uVar2 = 1;
    if (iVar1 != 1) {
      uVar2 = 0xffffffff;
    }
  }
  return uVar2;
}



/* 800e47b0 */
/* upstream candidate. Purpose unresolved */


undefined4 overlay_2_o2_card_file_create_800e47b0(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = overlay_2_o2_cards_poll_end_800e264c();
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    iVar1 = func_0x800af3d8(DAT_80112df0 + param_1 * 0x1a + 0x2b4,0x20200);
    *(int *)(DAT_80112df0 + 0x3c) = iVar1;
    if (iVar1 == -1) {
      func_0x800af418(0xffffffff);
      overlay_2_o2_cards_poll_begin_800e25d4();
      uVar2 = 0xffffffff;
    }
    else {
      func_0x800af418();
      overlay_2_o2_cards_poll_begin_800e25d4();
      uVar2 = 1;
    }
  }
  return uVar2;
}



/* 800e4858 */
/* upstream candidate. switch dispatch / loop */


void overlay_2_o2_card_poll_800e4858(void)

{
  byte bVar1;
  short sVar2;
  undefined uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = DAT_80112df0;
  iVar7 = *(int *)(DAT_80112df0 + 0x354);
  switch(*(undefined *)(DAT_80112df0 + iVar7 + 0x34c)) {
  case 0:
    goto code_r0x800e4d88;
  case 1:
    overlay_2_o2_card_events_software_800e2874();
    func_0x800ad3b8(iVar7 << 4);
    *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = 2;
    *(undefined4 *)(DAT_80112df0 + 0x318) = 300;
    break;
  case 2:
    uVar3 = overlay_2_o2_card_event_software_800e2794(iVar7,3);
    *(undefined *)(DAT_80112df0 + iVar7 + 0x34e) = uVar3;
    if (*(int *)(DAT_80112df0 + 0x318) < 0) {
      *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = 1;
    }
    else {
      *(int *)(DAT_80112df0 + 0x318) = *(int *)(DAT_80112df0 + 0x318) + -1;
    }
    break;
  case 3:
    iVar4 = DAT_80112df0 + iVar7;
    bVar1 = *(byte *)(iVar4 + 0x34e);
    iVar6 = DAT_80112df0 + iVar7 * 2;
    *(ushort *)(iVar6 + 0x2c) = (ushort)bVar1;
    if (bVar1 == 1) {
      if (*(byte *)(iVar4 + 0x350) < 0x11) {
        *(undefined *)(iVar4 + 0x348) = 0;
        *(char *)(DAT_80112df0 + iVar7 + 0x350) = *(char *)(DAT_80112df0 + iVar7 + 0x350) + '\x01';
      }
      else {
        *(undefined *)(iVar4 + 0x348) = 1;
      }
      if (*(int *)(DAT_80112df0 + 0x28) == 1) {
        *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = 1;
      }
      else {
        *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = 0;
      }
    }
    else {
      if (bVar1 < 2) {
        if (bVar1 == 0) {
          if (*(char *)(iVar4 + 0x348) != '\x01') {
            overlay_2_o2_card_events_hardware_800e28e0();
            func_0x800ad3d8(iVar7 << 4);
            uVar3 = 4;
            goto LAB_800e4cd8;
          }
          if (*(int *)(iVar5 + 0x28) == 0) {
            *(undefined *)(iVar4 + 0x34c) = 0;
          }
          else {
            *(undefined *)(iVar4 + 0x34c) = 1;
          }
          goto code_r0x800e4d88;
        }
      }
      else {
        if (bVar1 == 2) {
          if (*(byte *)(iVar4 + 0x350) < 0x11) {
            *(undefined *)(iVar4 + 0x348) = 0;
            *(char *)(DAT_80112df0 + iVar7 + 0x350) =
                 *(char *)(DAT_80112df0 + iVar7 + 0x350) + '\x01';
          }
          else {
            *(undefined *)(iVar4 + 0x348) = 1;
          }
          if (*(int *)(DAT_80112df0 + 0x28) == 0) {
            *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = 0;
          }
          else {
            *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = 1;
          }
          iVar5 = DAT_80112df0;
          *(int *)(DAT_80112df0 + 0x354) = 1 - *(int *)(DAT_80112df0 + 0x354);
          *(undefined *)(iVar5 + iVar7 + 0x34a) = 0;
          return;
        }
        if (bVar1 == 3) {
          *(undefined2 *)(iVar6 + 0x2c) = 0;
          overlay_2_o2_card_events_hardware_800e28e0();
          func_0x800ad3d8(iVar7 << 4);
          *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = 4;
          *(undefined *)(DAT_80112df0 + iVar7 + 0x348) = 0;
          *(undefined *)(DAT_80112df0 + iVar7 + 0x350) = 0;
          return;
        }
      }
      *(undefined *)(DAT_80112df0 + iVar7 + 0x348) = 1;
      *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = 1;
    }
    goto code_r0x800e4d88;
  case 4:
    do {
      uVar3 = overlay_2_o2_card_event_hardware_800e294c(iVar7,5);
      *(undefined *)(DAT_80112df0 + iVar7 + 0x34e) = uVar3;
    } while (*(char *)(DAT_80112df0 + iVar7 + 0x34e) == -1);
    break;
  case 5:
    *(ushort *)(DAT_80112df0 + iVar7 * 2 + 0x2c) = (ushort)*(byte *)(DAT_80112df0 + iVar7 + 0x34e);
    overlay_2_o2_card_events_software_800e2874();
    func_0x800ad3c8(iVar7 << 4);
    uVar3 = 6;
LAB_800e4cd8:
    *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = uVar3;
    break;
  case 6:
    uVar3 = overlay_2_o2_card_event_software_800e2794(iVar7,7);
    *(undefined *)(DAT_80112df0 + iVar7 + 0x34e) = uVar3;
    break;
  case 7:
    iVar5 = DAT_80112df0 + iVar7;
    *(ushort *)(DAT_80112df0 + iVar7 * 2 + 0x30) = (ushort)*(byte *)(iVar5 + 0x34e);
    *(undefined *)(iVar5 + 0x348) = 1;
    sVar2 = *(short *)(DAT_80112df0 + iVar7 * 2 + 0x30);
    if (sVar2 < 3) {
      if (sVar2 < 1) {
        if (sVar2 != 0) {
          return;
        }
        *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = 8;
        return;
      }
      iVar5 = DAT_80112df0 + iVar7;
      if (*(byte *)(iVar5 + 0x350) < 0x11) {
        *(undefined *)(iVar5 + 0x348) = 0;
        *(char *)(DAT_80112df0 + iVar7 + 0x350) = *(char *)(DAT_80112df0 + iVar7 + 0x350) + '\x01';
      }
      else {
        *(undefined *)(iVar5 + 0x348) = 1;
      }
      uVar3 = 1;
      goto LAB_800e4cd8;
    }
    if (sVar2 != 3) {
      return;
    }
    *(undefined *)(DAT_80112df0 + iVar7 + 0x348) = 1;
    *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = 1;
    goto code_r0x800e4d88;
  case 8:
    iVar4 = func_0x800af3d8(DAT_80112df0 + iVar7 * 0x1a + 0x2b4,0x8001);
    iVar5 = DAT_80112df0;
    *(int *)(DAT_80112df0 + 0x3c) = iVar4;
    if (iVar4 != -1) {
      *(undefined *)(iVar5 + iVar7 + 0x34a) = 1;
    }
    func_0x800af418(*(undefined4 *)(DAT_80112df0 + 0x3c));
    *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = 1;
    *(undefined *)(DAT_80112df0 + iVar7 + 0x348) = 1;
code_r0x800e4d88:
    *(int *)(DAT_80112df0 + 0x354) = 1 - *(int *)(DAT_80112df0 + 0x354);
  }
  return;
}



/* 800e4860 */
/* unresolved. switch dispatch / loop */


void overlay_2_entry_800e4860(void)

{
  byte bVar1;
  short sVar2;
  undefined uVar3;
  int in_v0;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = DAT_80112df0;
  iVar7 = *(int *)(in_v0 + 0x354);
  switch(*(undefined *)(in_v0 + iVar7 + 0x34c)) {
  case 0:
    goto code_r0x800e4d88;
  case 1:
    overlay_2_o2_card_events_software_800e2874();
    func_0x800ad3b8(iVar7 << 4);
    *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = 2;
    *(undefined4 *)(DAT_80112df0 + 0x318) = 300;
    break;
  case 2:
    uVar3 = overlay_2_o2_card_event_software_800e2794(iVar7,3);
    *(undefined *)(DAT_80112df0 + iVar7 + 0x34e) = uVar3;
    if (*(int *)(DAT_80112df0 + 0x318) < 0) {
      *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = 1;
    }
    else {
      *(int *)(DAT_80112df0 + 0x318) = *(int *)(DAT_80112df0 + 0x318) + -1;
    }
    break;
  case 3:
    iVar4 = DAT_80112df0 + iVar7;
    bVar1 = *(byte *)(iVar4 + 0x34e);
    iVar6 = DAT_80112df0 + iVar7 * 2;
    *(ushort *)(iVar6 + 0x2c) = (ushort)bVar1;
    if (bVar1 == 1) {
      if (*(byte *)(iVar4 + 0x350) < 0x11) {
        *(undefined *)(iVar4 + 0x348) = 0;
        *(char *)(DAT_80112df0 + iVar7 + 0x350) = *(char *)(DAT_80112df0 + iVar7 + 0x350) + '\x01';
      }
      else {
        *(undefined *)(iVar4 + 0x348) = 1;
      }
      if (*(int *)(DAT_80112df0 + 0x28) == 1) {
        *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = 1;
      }
      else {
        *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = 0;
      }
    }
    else {
      if (bVar1 < 2) {
        if (bVar1 == 0) {
          if (*(char *)(iVar4 + 0x348) != '\x01') {
            overlay_2_o2_card_events_hardware_800e28e0();
            func_0x800ad3d8(iVar7 << 4);
            uVar3 = 4;
            goto LAB_800e4cd8;
          }
          if (*(int *)(iVar5 + 0x28) == 0) {
            *(undefined *)(iVar4 + 0x34c) = 0;
          }
          else {
            *(undefined *)(iVar4 + 0x34c) = 1;
          }
          goto code_r0x800e4d88;
        }
      }
      else {
        if (bVar1 == 2) {
          if (*(byte *)(iVar4 + 0x350) < 0x11) {
            *(undefined *)(iVar4 + 0x348) = 0;
            *(char *)(DAT_80112df0 + iVar7 + 0x350) =
                 *(char *)(DAT_80112df0 + iVar7 + 0x350) + '\x01';
          }
          else {
            *(undefined *)(iVar4 + 0x348) = 1;
          }
          if (*(int *)(DAT_80112df0 + 0x28) == 0) {
            *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = 0;
          }
          else {
            *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = 1;
          }
          iVar5 = DAT_80112df0;
          *(int *)(DAT_80112df0 + 0x354) = 1 - *(int *)(DAT_80112df0 + 0x354);
          *(undefined *)(iVar5 + iVar7 + 0x34a) = 0;
          return;
        }
        if (bVar1 == 3) {
          *(undefined2 *)(iVar6 + 0x2c) = 0;
          overlay_2_o2_card_events_hardware_800e28e0();
          func_0x800ad3d8(iVar7 << 4);
          *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = 4;
          *(undefined *)(DAT_80112df0 + iVar7 + 0x348) = 0;
          *(undefined *)(DAT_80112df0 + iVar7 + 0x350) = 0;
          return;
        }
      }
      *(undefined *)(DAT_80112df0 + iVar7 + 0x348) = 1;
      *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = 1;
    }
    goto code_r0x800e4d88;
  case 4:
    do {
      uVar3 = overlay_2_o2_card_event_hardware_800e294c(iVar7,5);
      *(undefined *)(DAT_80112df0 + iVar7 + 0x34e) = uVar3;
    } while (*(char *)(DAT_80112df0 + iVar7 + 0x34e) == -1);
    break;
  case 5:
    *(ushort *)(DAT_80112df0 + iVar7 * 2 + 0x2c) = (ushort)*(byte *)(DAT_80112df0 + iVar7 + 0x34e);
    overlay_2_o2_card_events_software_800e2874();
    func_0x800ad3c8(iVar7 << 4);
    uVar3 = 6;
LAB_800e4cd8:
    *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = uVar3;
    break;
  case 6:
    uVar3 = overlay_2_o2_card_event_software_800e2794(iVar7,7);
    *(undefined *)(DAT_80112df0 + iVar7 + 0x34e) = uVar3;
    break;
  case 7:
    iVar5 = DAT_80112df0 + iVar7;
    *(ushort *)(DAT_80112df0 + iVar7 * 2 + 0x30) = (ushort)*(byte *)(iVar5 + 0x34e);
    *(undefined *)(iVar5 + 0x348) = 1;
    sVar2 = *(short *)(DAT_80112df0 + iVar7 * 2 + 0x30);
    if (sVar2 < 3) {
      if (sVar2 < 1) {
        if (sVar2 != 0) {
          return;
        }
        *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = 8;
        return;
      }
      iVar5 = DAT_80112df0 + iVar7;
      if (*(byte *)(iVar5 + 0x350) < 0x11) {
        *(undefined *)(iVar5 + 0x348) = 0;
        *(char *)(DAT_80112df0 + iVar7 + 0x350) = *(char *)(DAT_80112df0 + iVar7 + 0x350) + '\x01';
      }
      else {
        *(undefined *)(iVar5 + 0x348) = 1;
      }
      uVar3 = 1;
      goto LAB_800e4cd8;
    }
    if (sVar2 != 3) {
      return;
    }
    *(undefined *)(DAT_80112df0 + iVar7 + 0x348) = 1;
    *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = 1;
    goto code_r0x800e4d88;
  case 8:
    iVar4 = func_0x800af3d8(DAT_80112df0 + iVar7 * 0x1a + 0x2b4,0x8001);
    iVar5 = DAT_80112df0;
    *(int *)(DAT_80112df0 + 0x3c) = iVar4;
    if (iVar4 != -1) {
      *(undefined *)(iVar5 + iVar7 + 0x34a) = 1;
    }
    func_0x800af418(*(undefined4 *)(DAT_80112df0 + 0x3c));
    *(undefined *)(DAT_80112df0 + iVar7 + 0x34c) = 1;
    *(undefined *)(DAT_80112df0 + iVar7 + 0x348) = 1;
code_r0x800e4d88:
    *(int *)(DAT_80112df0 + 0x354) = 1 - *(int *)(DAT_80112df0 + 0x354);
  }
  return;
}



/* 800e4db0 */
/* upstream candidate. loop */


int overlay_2_o2_card_directory_800e4db0(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  undefined auStack_58 [16];
  undefined auStack_48 [24];
  int local_30;
  
  iVar1 = overlay_2_o2_cards_poll_end_800e264c();
  sVar4 = 0;
  if (iVar1 == 0) {
    iVar1 = -1;
  }
  else {
    *(undefined2 *)(DAT_80112df0 + param_1 * 2 + 0x54) = 0xf;
    func_0x800ae8f8(auStack_58,s_bu_1d0_____800cce10,param_1);
    iVar1 = func_0x800af5f8(auStack_58,auStack_48);
    if (iVar1 != 0) {
      iVar1 = 0;
      sVar4 = 0;
      do {
        func_0x800adea8(DAT_80112df0 + param_1 * 300 + 0x5c + iVar1,auStack_48);
        iVar2 = local_30 + 0x1fff;
        iVar3 = DAT_80112df0 + param_1 * 2;
        if (iVar2 < 0) {
          iVar2 = local_30 + 0x3ffe;
        }
        iVar1 = iVar1 + 0x14;
        sVar4 = sVar4 + 1;
        *(short *)(iVar3 + 0x54) = *(short *)(iVar3 + 0x54) - (short)(iVar2 >> 0xd);
        iVar2 = func_0x800af428(auStack_48);
      } while (iVar2 != 0);
    }
    *(short *)(DAT_80112df0 + param_1 * 2 + 0x58) = sVar4;
    overlay_2_o2_cards_poll_begin_800e25d4();
    iVar1 = (int)*(short *)(DAT_80112df0 + param_1 * 2 + 0x54);
  }
  return iVar1;
}



/* 800e4ef0 */
/* upstream candidate. loop / visible returns 0, 0xffffffff, 2, 1 */


undefined4 overlay_2_o2_card_header_read_800e4ef0(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint *puVar3;
  uint uVar4;
  
  iVar1 = overlay_2_o2_cards_poll_end_800e264c();
  iVar2 = DAT_80112df0;
  if (iVar1 != 0) {
    if (*(short *)(DAT_80112df0 + 0x35a) == 0) {
      *(undefined2 *)(DAT_80112df0 + 0x35a) = 1;
      *(undefined2 *)(iVar2 + 0x358) = 0;
    }
    if (*(char *)(DAT_80112df0 + 0x336) == '\0') {
      iVar1 = func_0x800af3d8(DAT_80112df0 + param_1 * 0x1a + 0x2b4,0x8001);
      iVar2 = DAT_80112df0;
      *(int *)(DAT_80112df0 + 0x3c) = iVar1;
      if (iVar1 == -1) {
        if (*(short *)(iVar2 + 0x358) < 3) {
          *(short *)(iVar2 + 0x358) = *(short *)(iVar2 + 0x358) + 1;
          return 0;
        }
        overlay_2_o2_cards_poll_begin_800e25d4();
        *(undefined2 *)(DAT_80112df0 + 0x35a) = 0;
        return 0xffffffff;
      }
      func_0x800af3e8(iVar1,0x280,0);
      func_0x800af3f8(*(undefined4 *)(DAT_80112df0 + 0x3c),*(undefined4 *)(DAT_80112df0 + 0x2e8),
                      0x80);
      *(undefined *)(DAT_80112df0 + 0x336) = 1;
    }
    iVar2 = overlay_2_o2_card_event_software_800e2794(param_1,0);
    if (iVar2 != -1) {
      func_0x800af418(*(undefined4 *)(DAT_80112df0 + 0x3c));
      *(undefined *)(DAT_80112df0 + 0x336) = 0;
      uVar4 = 0x41434533;
      puVar3 = *(uint **)(DAT_80112df0 + 0x2e8);
      iVar1 = 0x1e;
      do {
        puVar3 = puVar3 + 1;
        iVar1 = iVar1 + -1;
        uVar4 = uVar4 ^ *puVar3;
      } while (-1 < iVar1);
      if ((**(uint **)(DAT_80112df0 + 0x2e8) != uVar4) ||
         ((*(uint **)(DAT_80112df0 + 0x2e8))[1] != 0x990426)) {
        overlay_2_o2_cards_poll_begin_800e25d4();
        *(undefined2 *)(DAT_80112df0 + 0x35a) = 0;
        return 2;
      }
      if (iVar2 == 0) {
        *(undefined2 *)(DAT_80112df0 + 0x35a) = 0;
        if (param_2 == 1) {
          overlay_2_o2_cards_poll_begin_800e25d4();
        }
        return 1;
      }
      if (2 < *(short *)(DAT_80112df0 + 0x358)) {
        *(undefined2 *)(DAT_80112df0 + 0x35a) = 0;
        overlay_2_o2_cards_poll_begin_800e25d4();
        return 0xffffffff;
      }
      *(short *)(DAT_80112df0 + 0x358) = *(short *)(DAT_80112df0 + 0x358) + 1;
    }
  }
  return 0;
}



/* 800e5100 */
/* upstream candidate. loop / visible returns 0, 1 */


undefined4 overlay_2_o2_card_slots_read_800e5100(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  uint *puVar4;
  uint uVar5;
  
  iVar1 = overlay_2_o2_cards_poll_end_800e264c();
  if (iVar1 == 0) {
    return 0;
  }
  if (((int)(uint)*(byte *)(*(int *)(DAT_80112df0 + 0x2e8) + 8) >>
       ((int)*(short *)(DAT_80112df0 + 0x50) & 0x1fU) & 1U) == 0) {
LAB_800e534c:
    if (*(short *)(DAT_80112df0 + 0x50) < 2) {
      *(short *)(DAT_80112df0 + 0x50) = *(short *)(DAT_80112df0 + 0x50) + 1;
      return 0;
    }
    *(undefined2 *)(DAT_80112df0 + 0x50) = 0;
    if (param_2 == 1) {
      overlay_2_o2_cards_poll_begin_800e25d4();
      return 1;
    }
    return 1;
  }
  iVar2 = overlay_2_o2_cards_poll_end_800e264c();
  iVar1 = DAT_80112df0;
  if (iVar2 == 0) {
    return 0;
  }
  if (*(short *)(DAT_80112df0 + 0x35a) == 0) {
    *(undefined2 *)(DAT_80112df0 + 0x35a) = 1;
    *(undefined2 *)(iVar1 + 0x358) = 0;
  }
  if (*(char *)(DAT_80112df0 + 0x336) == '\0') {
    iVar2 = func_0x800af3d8(DAT_80112df0 + param_1 * 0x1a + 0x2b4,0x8001);
    iVar1 = DAT_80112df0;
    *(int *)(DAT_80112df0 + 0x3c) = iVar2;
    if (iVar2 == -1) {
      if (*(short *)(iVar1 + 0x358) < 3) {
        *(short *)(iVar1 + 0x358) = *(short *)(iVar1 + 0x358) + 1;
        return 0;
      }
      overlay_2_o2_cards_poll_begin_800e25d4();
      uVar3 = 0xffffffff;
      goto LAB_800e5340;
    }
    func_0x800af3e8(iVar2,*(short *)(iVar1 + 0x50) * 0x480 + 0x300,0);
    func_0x800af3f8(*(undefined4 *)(DAT_80112df0 + 0x3c),
                    *(undefined4 *)(DAT_80112df0 + *(short *)(DAT_80112df0 + 0x50) * 4 + 0x2ec),
                    0x480);
    *(undefined *)(DAT_80112df0 + 0x336) = 1;
  }
  iVar1 = overlay_2_o2_card_event_software_800e2794(param_1,0);
  if (iVar1 == -1) {
    return 0;
  }
  func_0x800af418(*(undefined4 *)(DAT_80112df0 + 0x3c));
  *(undefined *)(DAT_80112df0 + 0x336) = 0;
  if (iVar1 == 0) {
    uVar5 = 0x41434533;
    puVar4 = *(uint **)(DAT_80112df0 + *(short *)(DAT_80112df0 + 0x50) * 4 + 0x2ec);
    iVar1 = 0x11e;
    do {
      puVar4 = puVar4 + 1;
      iVar1 = iVar1 + -1;
      uVar5 = uVar5 ^ *puVar4;
    } while (-1 < iVar1);
    if (**(uint **)(DAT_80112df0 + *(short *)(DAT_80112df0 + 0x50) * 4 + 0x2ec) == uVar5)
    goto LAB_800e534c;
    overlay_2_o2_cards_poll_begin_800e25d4();
    uVar3 = 2;
  }
  else {
    if (*(short *)(DAT_80112df0 + 0x358) < 3) {
      *(short *)(DAT_80112df0 + 0x358) = *(short *)(DAT_80112df0 + 0x358) + 1;
      return 0;
    }
    overlay_2_o2_cards_poll_begin_800e25d4();
    uVar3 = 0xffffffff;
  }
LAB_800e5340:
  iVar1 = DAT_80112df0;
  *(undefined2 *)(DAT_80112df0 + 0x35a) = 0;
  *(undefined2 *)(iVar1 + 0x50) = 0;
  return uVar3;
}



/* 800e53a0 */
/* upstream candidate. loop / visible returns 0 */


undefined4 overlay_2_o2_card_records_read_800e53a0(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  uint *puVar4;
  uint uVar5;
  
  iVar1 = overlay_2_o2_cards_poll_end_800e264c();
  if (iVar1 == 0) {
    return 0;
  }
  if (((int)*(short *)(*(int *)(DAT_80112df0 + param_2 * 4 + 0x2ec) + 0x16) >>
       ((int)*(short *)(DAT_80112df0 + 0x50) & 0x1fU) & 1U) == 0) {
LAB_800e5600:
    if (*(short *)(DAT_80112df0 + 0x50) < 6) {
      *(short *)(DAT_80112df0 + 0x50) = *(short *)(DAT_80112df0 + 0x50) + 1;
      return 0;
    }
    if (param_3 == 1) {
      overlay_2_o2_cards_poll_begin_800e25d4();
    }
    uVar3 = 1;
  }
  else {
    iVar2 = overlay_2_o2_cards_poll_end_800e264c();
    iVar1 = DAT_80112df0;
    if (iVar2 == 0) {
      return 0;
    }
    if (*(short *)(DAT_80112df0 + 0x35a) == 0) {
      *(undefined2 *)(DAT_80112df0 + 0x35a) = 1;
      *(undefined2 *)(iVar1 + 0x358) = 0;
    }
    if (*(char *)(DAT_80112df0 + 0x336) == '\0') {
      iVar2 = func_0x800af3d8(DAT_80112df0 + param_1 * 0x1a + 0x2b4,0x8001);
      iVar1 = DAT_80112df0;
      *(int *)(DAT_80112df0 + 0x3c) = iVar2;
      if (iVar2 == -1) {
        if (*(short *)(iVar1 + 0x358) < 3) {
          *(short *)(iVar1 + 0x358) = *(short *)(iVar1 + 0x358) + 1;
          return 0;
        }
        *(undefined2 *)(iVar1 + 0x35a) = 0;
        overlay_2_o2_cards_poll_begin_800e25d4();
        uVar3 = 0xffffffff;
        iVar1 = DAT_80112df0;
        goto LAB_800e5644;
      }
      func_0x800af3e8(iVar2,*(short *)(iVar1 + 0x50) * 0x180 + param_2 * 0x900 + 0x1080,0);
      func_0x800af3f8(*(undefined4 *)(DAT_80112df0 + 0x3c),
                      *(undefined4 *)(DAT_80112df0 + *(short *)(DAT_80112df0 + 0x50) * 4 + 0x2fc),
                      0x180);
      *(undefined *)(DAT_80112df0 + 0x336) = 1;
    }
    iVar1 = overlay_2_o2_card_event_software_800e2794(param_1,0);
    if (iVar1 == -1) {
      return 0;
    }
    func_0x800af418(*(undefined4 *)(DAT_80112df0 + 0x3c));
    *(undefined *)(DAT_80112df0 + 0x336) = 0;
    if (iVar1 != 0) {
      if (*(short *)(DAT_80112df0 + 0x358) < 3) {
        *(short *)(DAT_80112df0 + 0x358) = *(short *)(DAT_80112df0 + 0x358) + 1;
        return 0;
      }
      *(undefined2 *)(DAT_80112df0 + 0x35a) = 0;
      overlay_2_o2_cards_poll_begin_800e25d4();
      uVar3 = 0xffffffff;
      iVar1 = DAT_80112df0;
      goto LAB_800e5644;
    }
    uVar5 = 0x41434533;
    puVar4 = *(uint **)(DAT_80112df0 + *(short *)(DAT_80112df0 + 0x50) * 4 + 0x2fc);
    iVar1 = 0x5e;
    do {
      puVar4 = puVar4 + 1;
      iVar1 = iVar1 + -1;
      uVar5 = uVar5 ^ *puVar4;
    } while (-1 < iVar1);
    if (**(uint **)(DAT_80112df0 + *(short *)(DAT_80112df0 + 0x50) * 4 + 0x2fc) == uVar5)
    goto LAB_800e5600;
    overlay_2_o2_cards_poll_begin_800e25d4();
    uVar3 = 2;
  }
  iVar1 = DAT_80112df0;
  *(undefined2 *)(DAT_80112df0 + 0x35a) = 0;
LAB_800e5644:
  *(undefined2 *)(iVar1 + 0x50) = 0;
  return uVar3;
}



/* 800e5664 */
/* upstream candidate. visible returns 0, 0xffffffff, 1 */


undefined4 overlay_2_o2_card_icons_write_800e5664(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = overlay_2_o2_cards_poll_end_800e264c();
  iVar2 = DAT_80112df0;
  if (iVar1 != 0) {
    if (*(short *)(DAT_80112df0 + 0x35a) == 0) {
      *(undefined2 *)(DAT_80112df0 + 0x35a) = 1;
      *(undefined2 *)(iVar2 + 0x358) = 0;
    }
    if (*(char *)(DAT_80112df0 + 0x336) == '\0') {
      iVar1 = func_0x800af3d8(DAT_80112df0 + param_1 * 0x1a + 0x2b4,0x8002);
      iVar2 = DAT_80112df0;
      *(int *)(DAT_80112df0 + 0x3c) = iVar1;
      if (iVar1 == -1) {
        if (*(short *)(iVar2 + 0x358) < 3) {
          *(short *)(iVar2 + 0x358) = *(short *)(iVar2 + 0x358) + 1;
          return 0;
        }
        overlay_2_o2_cards_poll_begin_800e25d4();
        *(undefined2 *)(DAT_80112df0 + 0x35a) = 0;
        return 0xffffffff;
      }
      func_0x800af408(iVar1,DAT_80112dec,0x280);
      *(undefined *)(DAT_80112df0 + 0x336) = 1;
    }
    iVar2 = overlay_2_o2_card_event_software_800e2794(param_1,0);
    if (iVar2 != -1) {
      func_0x800af418(*(undefined4 *)(DAT_80112df0 + 0x3c));
      *(undefined *)(DAT_80112df0 + 0x336) = 0;
      if (iVar2 == 0) {
        if (param_2 == 1) {
          overlay_2_o2_cards_poll_begin_800e25d4();
          return 1;
        }
        return 1;
      }
      if (2 < *(short *)(DAT_80112df0 + 0x358)) {
        *(undefined2 *)(DAT_80112df0 + 0x35a) = 0;
        overlay_2_o2_cards_poll_begin_800e25d4();
        return 0xffffffff;
      }
      *(short *)(DAT_80112df0 + 0x358) = *(short *)(DAT_80112df0 + 0x358) + 1;
    }
  }
  return 0;
}



/* 800e57f0 */
/* upstream candidate. loop / visible returns 0, 1, 0xffffffff */


undefined4 overlay_2_o2_card_header_write_800e57f0(int param_1,uint param_2,int param_3)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  uint uVar4;
  
  iVar1 = overlay_2_o2_cards_poll_end_800e264c();
  iVar3 = DAT_80112df0;
  if (iVar1 != 0) {
    if (*(short *)(DAT_80112df0 + 0x35a) == 0) {
      *(undefined2 *)(DAT_80112df0 + 0x35a) = 1;
      *(undefined2 *)(iVar3 + 0x358) = 0;
    }
    if (*(char *)(DAT_80112df0 + 0x336) == '\0') {
      if ((int)param_2 < 0) {
        *(undefined *)(*(int *)(DAT_80112df0 + 0x2e8) + 8) = 0;
        *(undefined4 *)(*(int *)(DAT_80112df0 + 0x2e8) + 0xc) = 0;
      }
      else {
        *(byte *)(*(int *)(DAT_80112df0 + 0x2e8) + 8) =
             *(byte *)(*(int *)(DAT_80112df0 + 0x2e8) + 8) | (byte)(1 << (param_2 & 0x1f));
        *(int *)(*(int *)(DAT_80112df0 + 0x2e8) + 0xc) =
             *(int *)(*(int *)(DAT_80112df0 + 0x2e8) + 0xc) + 1;
      }
      uVar4 = 0x41434533;
      puVar2 = *(uint **)(DAT_80112df0 + 0x2e8);
      iVar3 = 0x1e;
      do {
        puVar2 = puVar2 + 1;
        iVar3 = iVar3 + -1;
        uVar4 = uVar4 ^ *puVar2;
      } while (-1 < iVar3);
      iVar3 = DAT_80112df0 + param_1 * 0x1a + 0x2b4;
      **(uint **)(DAT_80112df0 + 0x2e8) = uVar4;
      iVar1 = func_0x800af3d8(iVar3,0x8002);
      iVar3 = DAT_80112df0;
      *(int *)(DAT_80112df0 + 0x3c) = iVar1;
      if (iVar1 == -1) {
        if (*(short *)(iVar3 + 0x358) < 3) {
          *(short *)(iVar3 + 0x358) = *(short *)(iVar3 + 0x358) + 1;
          return 0;
        }
        goto LAB_800e59e0;
      }
      func_0x800af3e8(iVar1,0x280,0);
      func_0x800af408(*(undefined4 *)(DAT_80112df0 + 0x3c),*(undefined4 *)(DAT_80112df0 + 0x2e8),
                      0x80);
      *(undefined *)(DAT_80112df0 + 0x336) = 1;
    }
    iVar3 = overlay_2_o2_card_event_software_800e2794(param_1,0);
    if (iVar3 != -1) {
      func_0x800af418(*(undefined4 *)(DAT_80112df0 + 0x3c));
      *(undefined *)(DAT_80112df0 + 0x336) = 0;
      if (iVar3 == 0) {
        if (param_3 == 1) {
          overlay_2_o2_cards_poll_begin_800e25d4();
          return 1;
        }
        return 1;
      }
      if (2 < *(short *)(DAT_80112df0 + 0x358)) {
LAB_800e59e0:
        overlay_2_o2_cards_poll_begin_800e25d4();
        *(undefined2 *)(DAT_80112df0 + 0x35a) = 0;
        return 0xffffffff;
      }
      *(short *)(DAT_80112df0 + 0x358) = *(short *)(DAT_80112df0 + 0x358) + 1;
    }
  }
  return 0;
}



/* 800e5a28 */
/* upstream candidate. loop / visible returns 0, 0xffffffff, 1 */


undefined4 overlay_2_o2_card_slot_write_800e5a28(int param_1,int param_2,uint param_3,int param_4)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  uint uVar4;
  
  iVar1 = overlay_2_o2_cards_poll_end_800e264c();
  iVar3 = DAT_80112df0;
  if (iVar1 != 0) {
    if (*(short *)(DAT_80112df0 + 0x35a) == 0) {
      *(undefined2 *)(DAT_80112df0 + 0x35a) = 1;
      *(undefined2 *)(iVar3 + 0x358) = 0;
    }
    iVar3 = DAT_80112df0;
    if (param_3 < 6) {
      *(short *)(*(int *)(DAT_80112df0 + 0x2f8) + 0x14) = (short)param_3;
      *(undefined2 *)(*(int *)(iVar3 + 0x2f8) + 0x16) =
           *(undefined2 *)(*(int *)(iVar3 + param_2 * 4 + 0x2ec) + 0x16);
      *(ushort *)(*(int *)(iVar3 + 0x2f8) + 0x16) =
           *(ushort *)(*(int *)(iVar3 + 0x2f8) + 0x16) | (ushort)(1 << (param_3 & 0x1f));
    }
    else if (param_3 == 6) {
      *(undefined2 *)(*(int *)(DAT_80112df0 + 0x2f8) + 0x14) = 0;
      *(undefined2 *)(*(int *)(iVar3 + 0x2f8) + 0x16) = 0;
    }
    if (*(char *)(DAT_80112df0 + 0x336) == '\0') {
      uVar4 = 0x41434533;
      puVar2 = *(uint **)(DAT_80112df0 + 0x2f8);
      iVar3 = 0x11e;
      do {
        puVar2 = puVar2 + 1;
        iVar3 = iVar3 + -1;
        uVar4 = uVar4 ^ *puVar2;
      } while (-1 < iVar3);
      iVar3 = DAT_80112df0 + param_1 * 0x1a + 0x2b4;
      **(uint **)(DAT_80112df0 + 0x2f8) = uVar4;
      iVar1 = func_0x800af3d8(iVar3,0x8002);
      iVar3 = DAT_80112df0;
      *(int *)(DAT_80112df0 + 0x3c) = iVar1;
      if (iVar1 == -1) {
        if (*(short *)(iVar3 + 0x358) < 3) {
          *(short *)(iVar3 + 0x358) = *(short *)(iVar3 + 0x358) + 1;
          return 0;
        }
        overlay_2_o2_cards_poll_begin_800e25d4();
        *(undefined2 *)(DAT_80112df0 + 0x35a) = 0;
        return 0xffffffff;
      }
      func_0x800af3e8(iVar1,param_2 * 0x480 + 0x300,0);
      func_0x800af408(*(undefined4 *)(DAT_80112df0 + 0x3c),*(undefined4 *)(DAT_80112df0 + 0x2f8),
                      0x480);
      *(undefined *)(DAT_80112df0 + 0x336) = 1;
    }
    iVar3 = overlay_2_o2_card_event_software_800e2794(param_1,0);
    if (iVar3 != -1) {
      func_0x800af418(*(undefined4 *)(DAT_80112df0 + 0x3c));
      *(undefined *)(DAT_80112df0 + 0x336) = 0;
      if (iVar3 == 0) {
        if (param_4 == 1) {
          overlay_2_o2_cards_poll_begin_800e25d4();
          return 1;
        }
        return 1;
      }
      if (2 < *(short *)(DAT_80112df0 + 0x358)) {
        *(undefined2 *)(DAT_80112df0 + 0x35a) = 0;
        overlay_2_o2_cards_poll_begin_800e25d4();
        return 0xffffffff;
      }
      *(short *)(DAT_80112df0 + 0x358) = *(short *)(DAT_80112df0 + 0x358) + 1;
    }
  }
  return 0;
}



/* 800e5ca4 */
/* upstream candidate. loop / visible returns 0, 1, 0xffffffff */


undefined4 overlay_2_o2_card_record_write_800e5ca4(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  uint uVar4;
  
  iVar1 = overlay_2_o2_cards_poll_end_800e264c();
  iVar3 = DAT_80112df0;
  if (iVar1 != 0) {
    if (*(short *)(DAT_80112df0 + 0x35a) == 0) {
      *(undefined2 *)(DAT_80112df0 + 0x35a) = 1;
      *(undefined2 *)(iVar3 + 0x358) = 0;
    }
    if (*(char *)(DAT_80112df0 + 0x336) == '\0') {
      uVar4 = 0x41434533;
      puVar2 = *(uint **)(DAT_80112df0 + 0x314);
      iVar3 = 0x5e;
      do {
        puVar2 = puVar2 + 1;
        iVar3 = iVar3 + -1;
        uVar4 = uVar4 ^ *puVar2;
      } while (-1 < iVar3);
      iVar3 = DAT_80112df0 + param_1 * 0x1a + 0x2b4;
      **(uint **)(DAT_80112df0 + 0x314) = uVar4;
      iVar1 = func_0x800af3d8(iVar3,0x8002);
      iVar3 = DAT_80112df0;
      *(int *)(DAT_80112df0 + 0x3c) = iVar1;
      if (iVar1 == -1) {
        if (*(short *)(iVar3 + 0x358) < 3) {
          *(short *)(iVar3 + 0x358) = *(short *)(iVar3 + 0x358) + 1;
          return 0;
        }
        goto LAB_800e5e50;
      }
      func_0x800af3e8(iVar1,param_3 * 0x180 + param_2 * 0x900 + 0x1080,0);
      func_0x800af408(*(undefined4 *)(DAT_80112df0 + 0x3c),*(undefined4 *)(DAT_80112df0 + 0x314),
                      0x180);
      *(undefined *)(DAT_80112df0 + 0x336) = 1;
    }
    iVar3 = overlay_2_o2_card_event_software_800e2794(param_1,0);
    if (iVar3 != -1) {
      func_0x800af418(*(undefined4 *)(DAT_80112df0 + 0x3c));
      *(undefined *)(DAT_80112df0 + 0x336) = 0;
      if (iVar3 == 0) {
        if (param_4 == 1) {
          overlay_2_o2_cards_poll_begin_800e25d4();
          return 1;
        }
        return 1;
      }
      if (2 < *(short *)(DAT_80112df0 + 0x358)) {
LAB_800e5e50:
        overlay_2_o2_cards_poll_begin_800e25d4();
        *(undefined2 *)(DAT_80112df0 + 0x35a) = 0;
        return 0xffffffff;
      }
      *(short *)(DAT_80112df0 + 0x358) = *(short *)(DAT_80112df0 + 0x358) + 1;
    }
  }
  return 0;
}



/* 800e5ea0 */
/* upstream candidate. body: func_0x800adea8(*(int *)(DAT_80112df0 + 0x2f8) + 8,param_1); return; */


void overlay_2_o2_pilot_name_assign_800e5ea0(undefined4 param_1)

{
  func_0x800adea8(*(int *)(DAT_80112df0 + 0x2f8) + 8,param_1);
  return;
}



/* 800e5ed0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_debug_frame_export_800e5ed0(void)

{
  undefined *puVar1;
  uint uVar2;
  uint *puVar3;
  undefined4 uVar4;
  undefined auStack_10 [4];
  undefined4 uStack_c;
  
  puVar1 = auStack_10 + 3;
  uVar2 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar2) =
       *(uint *)(puVar1 + -uVar2) & -1 << (uVar2 + 1) * 8 | DAT_800cce1c >> (3 - uVar2) * 8;
  uVar2 = (int)&uStack_c + 3U & 3;
  puVar3 = (uint *)(((int)&uStack_c + 3U) - uVar2);
  *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 | DAT_800cce20 >> (3 - uVar2) * 8;
  uStack_c = DAT_800cce20;
  _DAT_80200000 = 0x10;
  _DAT_80200004 = 2;
  _DAT_80200008 = 0x2580c;
  _DAT_8020000c = 0;
  _DAT_80200010 = 0x1e00140;
  auStack_10 = (undefined  [4])(DAT_800cce1c & 0xffff);
  func_0x800aa9cc(auStack_10,0x80200014);
  uVar4 = func_0x800af3d8(s_sim__usr_src_display_tim_800cce24,0x202);
  func_0x800af408(uVar4,&DAT_80200000,0x4b014);
  func_0x800af418(uVar4);
  return;
}



/* 800e5f88 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_menu_orbit_trails_800e5f88(short param_1,short param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint *puVar7;
  int iVar8;
  
  iVar8 = 0;
  iVar6 = *(int *)(DAT_80112dc4 + 0x40);
  puVar7 = *(uint **)(_DAT_800bce60 + 8);
  do {
    iVar4 = 9;
    iVar5 = (short)iVar8 * 10;
    do {
      iVar2 = (iVar5 + (short)iVar4) * 0x10;
      iVar3 = iVar2 + iVar6;
      iVar1 = iVar6 + ((int)(short)iVar4 + iVar5 + -1) * 0x10;
      *(undefined2 *)(iVar3 + 600) = *(undefined2 *)(iVar1 + 600);
      *(undefined2 *)(iVar3 + 0x25a) = *(undefined2 *)(iVar1 + 0x25a);
                    /* Probable PsyQ macro: addPrim(). */
      iVar4 = iVar4 + -1;
      *(uint *)(iVar3 + 0x250) = *(uint *)(iVar3 + 0x250) & 0xff000000 | *puVar7 & 0xffffff;
      *puVar7 = *puVar7 & 0xff000000 | iVar6 + iVar2 + 0x250 & 0xffffffU;
    } while (0 < iVar4 * 0x10000);
    iVar4 = (int)(short)iVar8;
    if (iVar4 == 0) {
      iVar1 = func_0x800a60f8(*(int *)(DAT_80112dc4 + 0x50) << 6);
      iVar5 = DAT_80112dc4;
      *(short *)(iVar6 + 600) = param_1 + (short)(iVar1 / 600);
      iVar5 = func_0x800a60f8(*(int *)(iVar5 + 0x50) << 6);
      iVar1 = func_0x800a61c8(*(int *)(DAT_80112dc4 + 0x50) << 6);
      *(short *)(iVar6 + 0x25a) = param_2 + (short)(iVar5 / 300) + (short)(iVar1 / 600);
    }
    if (iVar4 == 1) {
      iVar1 = func_0x800a60f8(*(int *)(DAT_80112dc4 + 0x50) * 0x40 + 0x400);
      iVar5 = DAT_80112dc4;
      *(short *)(iVar6 + 0x2f8) = param_1 + (short)(iVar1 / 600);
      iVar5 = func_0x800a60f8(*(int *)(iVar5 + 0x50) * 0x40 + 0x400);
      iVar1 = func_0x800a61c8(*(int *)(DAT_80112dc4 + 0x50) * 0x40 + 0x400);
      *(short *)(iVar6 + 0x2fa) = param_2 + (short)(-iVar5 / 300) + (short)(iVar1 / 600);
    }
    iVar5 = iVar4 * 0xa0 + iVar6;
                    /* Probable PsyQ macro: addPrim(). */
    iVar8 = iVar8 + 1;
    *(uint *)(iVar5 + 0x250) = *(uint *)(iVar5 + 0x250) & 0xff000000 | *puVar7 & 0xffffff;
    *puVar7 = *puVar7 & 0xff000000 | iVar6 + iVar4 * 0xa0 + 0x250 & 0xffffffU;
  } while (iVar8 * 0x10000 >> 0x10 < 2);
  return;
}



/* 800e6288 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_launch_begin_800e6288(void)

{
  *(undefined2 *)(_DAT_800bce60 + 0x954) = 1;
  overlay_2_o2_group_set_800dedf0(0,0x1004001);
  *(undefined2 *)(DAT_80112dc4 + 0x86) = 1;
  overlay_2_o2_hangar_effect1_set_800ff19c(3);
  overlay_2_o2_hangar_effect2_exit_80100994();
  func_0x8002db4c(0x68);
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x2e) = 1;
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x2e) = 0;
  }
  return;
}



/* 800e6334 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_launch_wait_800e6334(void)

{
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    overlay_2_o2_hangar_effect1_set_800ff19c(0);
  }
  if (*(int *)(DAT_80112da8 + 0x14) == 0) {
    overlay_2_o2_fade_set_800dee08(1,3,0x1e,0);
    overlay_2_o2_fade_set_800dee08(0xf,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(0xb,3,0xffffffff,0xffffffff);
    *(short *)(DAT_80112dc4 + 0x86) = *(short *)(DAT_80112dc4 + 0x86) + 1;
  }
  return;
}



/* 800e633c */
/* unresolved. Purpose unresolved */


void overlay_2_entry_800e633c(void)

{
  int in_v1;
  
  if (((*(uint *)(in_v1 + 300) & 0x10) != 0) && ((*(uint *)(in_v1 + 0x128) & 0x2f) == 0)) {
    overlay_2_o2_hangar_effect1_set_800ff19c(0);
  }
  if (*(int *)(DAT_80112da8 + 0x14) == 0) {
    overlay_2_o2_fade_set_800dee08(1,3,0x1e,0);
    overlay_2_o2_fade_set_800dee08(0xf,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(0xb,3,0xffffffff,0xffffffff);
    *(short *)(DAT_80112dc4 + 0x86) = *(short *)(DAT_80112dc4 + 0x86) + 1;
  }
  return;
}



/* 800e63f4 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_launch_fade_800e63f4(void)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = overlay_2_o2_fade_value_800deea8(1);
  iVar4 = overlay_2_o2_fade_state_800dee84(1);
  iVar2 = DAT_80112dc4;
  if (iVar4 == 0) {
    sVar1 = *(short *)(_DAT_800bce60 + 0x38c);
    if (sVar1 == 0x10) {
      *(undefined *)(_DAT_800bce60 + 0x3a8) = 8;
      iVar2 = DAT_80112dc4;
      *(undefined4 *)(_DAT_800bce60 + 0x3a0) = 2;
      *(undefined4 *)(iVar2 + 0x94) = 0x60000005;
    }
    else if (sVar1 == 0x25) {
      *(undefined *)(_DAT_800bce60 + 0x3a8) = 0x1a;
      iVar2 = _DAT_800bce60;
      *(undefined2 *)(_DAT_800bce60 + 0x38c) = 0x39;
      iVar3 = DAT_80112dc4;
      *(undefined4 *)(iVar2 + 0x3a0) = 2;
      *(undefined4 *)(iVar3 + 0x94) = 0x60000005;
    }
    else if (sVar1 == 0x2a) {
      *(undefined2 *)(_DAT_800bce60 + 0x38c) = 0x38;
      *(undefined4 *)(iVar2 + 0x94) = 0x60000002;
    }
    else {
      *(undefined4 *)(DAT_80112dc4 + 0x94) = 0x60000002;
    }
  }
  else {
    *(char *)(_DAT_800bce48 + 4) = (char)((iVar3 * 0x8f) / 0x1e);
    *(char *)((int)_DAT_800bce48 + 0x11) = (char)((iVar3 * 0x87) / 0x1e);
    *(char *)((int)_DAT_800bce48 + 0x12) = (char)((iVar3 * 0x53) / 0x1e);
    *_DAT_800bce48 = *_DAT_800bce48 | 8;
  }
  return;
}



/* 800e65a4 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_launch_direct_800e65a4(void)

{
  int iVar1;
  
  iVar1 = DAT_80112dc4;
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    *(undefined4 *)(_DAT_800bce60 + 0x3b0) = 2;
    *(undefined4 *)(iVar1 + 0x94) = 0x60000002;
  }
  return;
}



/* 800e65f8 */
/* upstream candidate. body: *(undefined2 *)(DAT_80112dc4 + 0x86) = 1; return; */


void overlay_2_o2_launch_prompt_begin_800e65f8(void)

{
  *(undefined2 *)(DAT_80112dc4 + 0x86) = 1;
  return;
}



/* 800e660c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_launch_prompt_input_800e660c(void)

{
  int iVar1;
  
  iVar1 = DAT_80112dc4;
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    *(undefined2 *)(DAT_80112dc4 + 0x84) = 5;
    *(undefined2 *)(iVar1 + 0x86) = 0;
  }
  return;
}



/* 800e6658 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_menus_init_800e6658(void)

{
  short sVar1;
  int iVar2;
  undefined2 uVar3;
  
  *(undefined *)(DAT_80112dc4 + 0x7e) = 0;
  *(undefined *)(DAT_80112dc4 + 0x7d) = 1;
  sVar1 = *(short *)(_DAT_800bce60 + 0x954);
  if (sVar1 == 1) {
    uVar3 = 5;
LAB_800e6730:
    *(undefined2 *)(DAT_80112dc4 + 0x84) = uVar3;
  }
  else if (sVar1 < 2) {
    if (sVar1 != 0) {
LAB_800e6728:
      uVar3 = 7;
      goto LAB_800e6730;
    }
    *(undefined2 *)(DAT_80112dc4 + 0x84) = 1;
  }
  else {
    if (sVar1 != 2) {
      if (sVar1 != 3) goto LAB_800e6728;
      uVar3 = 8;
      goto LAB_800e6730;
    }
    if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x80) == 0) {
      if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x40) == 0) {
        uVar3 = 7;
        goto LAB_800e6730;
      }
      *(undefined2 *)(DAT_80112dc4 + 0x84) = 5;
    }
    else {
      *(undefined2 *)(DAT_80112dc4 + 0x84) = 7;
    }
  }
  iVar2 = DAT_80112dc4;
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x20) == 0) {
    if ((*(uint *)(_DAT_800bce60 + 0x96c) & 8) == 0) {
      if (*(short *)(_DAT_800bce60 + 0x38c) != 0x3b) goto LAB_800e67a0;
      uVar3 = 8;
    }
    else {
      uVar3 = 6;
    }
    *(undefined2 *)(DAT_80112dc4 + 0x84) = uVar3;
  }
  else {
    *(undefined2 *)(DAT_80112dc4 + 0x84) = 5;
    *(undefined2 *)(iVar2 + 0x86) = 0;
  }
LAB_800e67a0:
  *(undefined2 *)(DAT_80112dc4 + 0x86) = 0;
  return;
}



/* 800e67ac */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_foreground_draw_800e67ac(void)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  int iVar7;
  int iVar8;
  uint *puVar9;
  
  func_0x8007b438(*(undefined4 *)(_DAT_800bce54 + 0x28));
  func_0x800a7448(_DAT_800bce54 + 0x2c,_DAT_800bce54 + 0x4c);
  iVar8 = _DAT_800bce54;
  iVar7 = *(int *)(_DAT_800bce58 + *(int *)(_DAT_800bce60 + 4) * 0x1014);
  puVar9 = *(uint **)(_DAT_800bce54 + 0x14);
  sVar1 = *(short *)(iVar7 + 8);
  sVar2 = *(short *)(iVar7 + 10);
  sVar5 = *(short *)(iVar7 + 4);
  sVar6 = *(short *)(iVar7 + 6);
  *(uint **)(_DAT_800bce54 + 0x14) = puVar9 + 3;
  *(short *)(iVar8 + 0x294) = sVar1;
  sVar3 = *(short *)(iVar8 + 0x294);
  *(short *)(iVar8 + 0x296) = sVar2;
  sVar4 = *(short *)(iVar8 + 0x296);
  *(short *)(iVar8 + 0x298) = sVar1 + (sVar5 >> 1);
  *(short *)(iVar8 + 0x29a) = sVar2 + (sVar6 >> 1);
  puVar9[2] = 0;
  puVar9[1] = (int)sVar4 << 0xb | (int)sVar3 | 0xe5000000;
                    /* Probable PsyQ macro: addPrim(). */
  *puVar9 = *puVar9 & 0xff000000 | *(uint *)(*(int *)(iVar8 + 0x10) + 4) & 0xffffff;
  *(uint *)(*(int *)(iVar8 + 0x10) + 4) =
       *(uint *)(*(int *)(iVar8 + 0x10) + 4) & 0xff000000 | (uint)puVar9 & 0xffffff;
  puVar9 = (uint *)func_0x80068334(iVar8 + 0x244,*(int *)(iVar8 + 0x10) + 4,
                                   *(undefined4 *)(iVar8 + 0x14));
  iVar8 = _DAT_800bce54;
  sVar1 = *(short *)(_DAT_800bce54 + 0x298);
  sVar2 = *(short *)(_DAT_800bce54 + 0x29a);
  *(uint **)(_DAT_800bce54 + 0x14) = puVar9 + 3;
  puVar9[2] = 0;
  puVar9[1] = (int)sVar2 << 0xb | (int)sVar1 | 0xe5000000;
                    /* Probable PsyQ macro: addPrim(). */
  *puVar9 = *puVar9 & 0xff000000 | *(uint *)(*(int *)(iVar8 + 0x10) + 0x3ffc) & 0xffffff;
  iVar8 = *(int *)(iVar8 + 0x10);
  *(uint *)(iVar8 + 0x3ffc) = *(uint *)(iVar8 + 0x3ffc) & 0xff000000 | (uint)puVar9 & 0xffffff;
  return;
}



/* 800e6954 */
/* upstream candidate. body: (**(code **)((&PTR_PTR_FUN_8010b1e8)[*(short *)(DAT_80112dc4 + 0x84)] + *(short *)(DAT_80112dc4 + 0x86) * 4))(); return; */


void overlay_2_o2_menus_run_800e6954(void)

{
  (**(code **)((&PTR_PTR_FUN_8010b1e8)[*(short *)(DAT_80112dc4 + 0x84)] +
              *(short *)(DAT_80112dc4 + 0x86) * 4))();
  return;
}



/* 800e69a8 */
/* upstream candidate. visible returns 0x11, 0x12, 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_save_exit_800e69a8(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = DAT_80112df8;
  iVar2 = DAT_80112dc4;
  iVar1 = _DAT_800bce60;
  if (param_1 == 1) {
    return 0x11;
  }
  if (param_1 < 2) {
    if (param_1 == 0) {
      return 0x12;
    }
  }
  else {
    if (param_1 == 2) {
      *(uint *)(_DAT_800bce60 + 0x964) = *(uint *)(_DAT_800bce60 + 0x964) & 0xfffffffe;
      *(undefined4 *)(iVar2 + 0x94) = 0x60000004;
      *(undefined *)(iVar3 + 2) = 1;
      return 0;
    }
    if (param_1 == 3) {
      *(undefined2 *)(_DAT_800bce60 + 0x954) = 3;
      iVar2 = DAT_80112df8;
      *(uint *)(iVar1 + 0x96c) = *(uint *)(iVar1 + 0x96c) | 0x10;
      *(undefined *)(iVar2 + 2) = 1;
      return 0x12;
    }
  }
  return 0;
}



/* 800e6a6c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_pilot_slots_text_800e6a6c(int param_1,int param_2)

{
  uint uVar1;
  undefined4 uVar2;
  char *pcVar3;
  
  uVar1 = overlay_2_o2_pilot_slot_mask_800e456c();
  if (param_1 == 1) {
    uVar1 = uVar1 & ~(1 << (*(byte *)(DAT_80112df8 + 5) & 0x1f));
  }
  overlay_2_o2_text_font_800f35b8(4);
  overlay_2_o2_text_semi_800f33f8(2);
  overlay_2_o2_text_fold_800f34c8(1,10,0x14);
  uVar2 = overlay_2_o2_fade_value_800deea8(0xf);
  overlay_2_o2_text_frame_mode_800f34b0(uVar2);
  uVar2 = 0x51;
  if (param_2 == 0) {
LAB_800e6b00:
    overlay_2_o2_text_at_800f33a8(uVar2,0xd6);
  }
  else if (param_2 == 1) {
    uVar2 = 0x38;
    goto LAB_800e6b00;
  }
  if ((uVar1 & 1) == 0) {
    overlay_2_o2_text_rgb_800f33d0(0x40,0x40,0x40);
    pcVar3 = s_empty_800cce40;
  }
  else {
    overlay_2_o2_text_rgb_800f33d0(0x80,0x80,0x80);
    pcVar3 = (char *)overlay_2_o2_pilot_name_800e425c(1);
  }
  overlay_2_o2_text_printf_800f4ae0(pcVar3);
  if (param_2 == 0) {
    uVar2 = 0x51;
LAB_800e6b6c:
    overlay_2_o2_text_at_800f33a8(uVar2,0x10b);
  }
  else if (param_2 == 1) {
    uVar2 = 0x38;
    goto LAB_800e6b6c;
  }
  if (((int)uVar1 >> 1 & 1U) == 0) {
    overlay_2_o2_text_rgb_800f33d0(0x40,0x40,0x40);
    pcVar3 = s_empty_800cce40;
  }
  else {
    overlay_2_o2_text_rgb_800f33d0(0x80,0x80,0x80);
    pcVar3 = (char *)overlay_2_o2_pilot_name_800e425c(2);
  }
  overlay_2_o2_text_printf_800f4ae0(pcVar3);
  if (param_2 == 0) {
    uVar2 = 0x51;
  }
  else {
    if (param_2 != 1) goto LAB_800e6be8;
    uVar2 = 0x38;
  }
  overlay_2_o2_text_at_800f33a8(uVar2,0x140);
LAB_800e6be8:
  if (((int)uVar1 >> 2 & 1U) == 0) {
    overlay_2_o2_text_rgb_800f33d0(0x40,0x40,0x40);
    pcVar3 = s_empty_800cce40;
  }
  else {
    overlay_2_o2_text_rgb_800f33d0(0x80,0x80,0x80);
    pcVar3 = (char *)overlay_2_o2_pilot_name_800e425c(3);
  }
  overlay_2_o2_text_printf_800f4ae0(pcVar3);
  return;
}



/* 800e6c4c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_pilot_record_text_800e6c4c(uint param_1,undefined param_2,int param_3)

{
  uint uVar1;
  undefined4 uVar2;
  char *pcVar3;
  uint uVar4;
  
  uVar1 = overlay_2_o2_pilot_progress_800e458c();
  overlay_2_o2_text_font_800f35b8(4);
  overlay_2_o2_text_semi_800f33f8(2);
  overlay_2_o2_text_fold_800f34c8(1,10,0x14);
  uVar2 = overlay_2_o2_fade_value_800deea8(0xf);
  overlay_2_o2_text_frame_mode_800f34b0(uVar2);
  overlay_2_o2_text_rgb_800f33d0(0x80,0x80,0x80);
  overlay_2_o2_text_font_800f35b8(3);
  uVar4 = param_1 & 0xff;
  if ((param_3 == 1) || ((uVar1 & 1 << (param_1 & 0x1f)) == 0)) {
    overlay_2_o2_text_at_800f33a8(0x8c,0x14b);
    pcVar3 = s_no_data_800cce48;
  }
  else {
    overlay_2_o2_text_at_800f33a8(0x5e,0x126);
    uVar2 = overlay_2_o2_pilot_record_label_800e44e0(uVar4);
    overlay_2_o2_text_printf_800f4ae0(uVar2);
    overlay_2_o2_text_at_800f33a8(0x5e,0x13d);
    overlay_2_o2_text_printf_800f4ae0(s_level_800cce50);
    overlay_2_o2_text_at_800f33a8(0x8c,0x13d);
    uVar2 = overlay_2_o2_pilot_record_name_800e435c(uVar4);
    overlay_2_o2_text_printf_800f4ae0(uVar2);
    overlay_2_o2_text_at_800f33a8(0x5e,0x14e);
    overlay_2_o2_text_printf_800f4ae0(&DAT_800cce58);
    overlay_2_o2_text_at_800f33a8(0x8c,0x14e);
    uVar2 = overlay_2_o2_pilot_time_text_800e43b4(uVar4);
    overlay_2_o2_text_printf_800f4ae0(uVar2);
    overlay_2_o2_text_at_800f33a8(0x5e,0x160);
    overlay_2_o2_text_printf_800f4ae0(&DAT_800cce60);
    overlay_2_o2_text_at_800f33a8(0x8c,0x161);
    uVar2 = overlay_2_o2_pilot_record_category_800e4518(uVar4);
    overlay_2_o2_text_printf_800f4ae0(uVar2);
    overlay_2_o2_text_at_800f33a8(0x5e,0x171);
    overlay_2_o2_text_printf_800f4ae0(s_control_800cce68);
    overlay_2_o2_text_at_800f33a8(0x8c,0x171);
    pcVar3 = (char *)overlay_2_o2_pilot_ending_label_800e45ac(param_2);
  }
  overlay_2_o2_text_printf_800f4ae0(pcVar3);
  return;
}



/* 800e6dfc */
/* upstream candidate. Purpose unresolved */


uint * overlay_2_o2_save_spinner_800e6dfc(short param_1,short param_2,uint *param_3,int param_4,uint *param_5)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint *puVar4;
  
  puVar4 = param_5 + 10;
  *(undefined *)((int)param_5 + 3) = 9;
                    /* Probable PsyQ macro: setPolyFT4() */
  *(undefined *)((int)param_5 + 7) = 0x2c;
  *(undefined2 *)((int)param_5 + 0x16) = 0x1f;
  *(undefined2 *)((int)param_5 + 0xe) = 0x298;
  *(undefined *)(param_5 + 1) = 0x80;
  *(undefined *)((int)param_5 + 5) = 0x80;
  *(undefined *)((int)param_5 + 6) = 0x80;
  *(undefined *)((int)param_5 + 0xd) = 0xf0;
  *(undefined *)((int)param_5 + 0x15) = 0xf0;
  *(undefined *)(param_5 + 3) = 0x10;
  *(undefined *)(param_5 + 5) = 0x17;
  *(undefined *)(param_5 + 7) = 0x10;
  *(undefined *)((int)param_5 + 0x1d) = 0xff;
  *(undefined *)(param_5 + 9) = 0x17;
  *(undefined *)((int)param_5 + 0x25) = 0xff;
  iVar1 = func_0x800a61c8(param_4);
  iVar2 = func_0x800a60f8(param_4);
  iVar1 = iVar1 * -8;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xfff;
  }
  iVar2 = iVar2 * -8;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  *(short *)(param_5 + 2) = param_1 + (short)(((iVar1 >> 0xc) + (iVar2 >> 0xc)) / 2);
  iVar2 = func_0x800a60f8(param_4);
  iVar1 = func_0x800a61c8(param_4);
  iVar2 = iVar2 * 8;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  iVar1 = iVar1 * -8;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xfff;
  }
  *(short *)((int)param_5 + 10) = param_2 + (short)(iVar2 >> 0xc) + (short)(iVar1 >> 0xc);
  iVar2 = func_0x800a61c8(param_4);
  iVar1 = func_0x800a60f8(param_4);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0x1ff;
  }
  iVar1 = iVar1 * -8;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xfff;
  }
  *(short *)(param_5 + 4) = param_1 + (short)(((iVar2 >> 9) + (iVar1 >> 0xc)) / 2);
  iVar3 = func_0x800a60f8(param_4);
  iVar2 = func_0x800a61c8(param_4);
  iVar1 = -iVar3;
  if (0 < iVar3) {
    iVar1 = iVar1 + 0x1ff;
  }
  iVar2 = iVar2 * -8;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  *(short *)((int)param_5 + 0x12) = param_2 + (short)(iVar1 >> 9) + (short)(iVar2 >> 0xc);
  iVar1 = func_0x800a61c8(param_4);
  iVar2 = func_0x800a60f8(param_4);
  iVar1 = iVar1 * -8;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xfff;
  }
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0x1ff;
  }
  *(short *)(param_5 + 6) = param_1 + (short)(((iVar1 >> 0xc) + (iVar2 >> 9)) / 2);
  iVar1 = func_0x800a60f8(param_4);
  iVar2 = func_0x800a61c8(param_4);
  iVar1 = iVar1 * 8;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xfff;
  }
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0x1ff;
  }
  *(short *)((int)param_5 + 0x1a) = param_2 + (short)(iVar1 >> 0xc) + (short)(iVar2 >> 9);
  iVar1 = func_0x800a61c8(param_4);
  iVar2 = func_0x800a60f8(param_4);
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x1ff;
  }
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0x1ff;
  }
  *(short *)(param_5 + 8) = param_1 + (short)(((iVar1 >> 9) + (iVar2 >> 9)) / 2);
  iVar2 = func_0x800a60f8(param_4);
  iVar3 = func_0x800a61c8(param_4);
  iVar1 = -iVar2;
  if (0 < iVar2) {
    iVar1 = iVar1 + 0x1ff;
  }
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0x1ff;
  }
  iVar2 = -param_4;
  *(short *)((int)param_5 + 0x22) = param_2 + (short)(iVar1 >> 9) + (short)(iVar3 >> 9);
                    /* Probable PsyQ macro: addPrim(). */
  *param_5 = *param_5 & 0xff000000 | *param_3 & 0xffffff;
  *param_3 = *param_3 & 0xff000000 | (uint)param_5 & 0xffffff;
  *(undefined *)((int)param_5 + 0x2b) = 9;
                    /* Possible PsyQ macro: setPolyFT4() */
  *(undefined *)((int)param_5 + 0x2f) = 0x2c;
  *(undefined2 *)((int)param_5 + 0x3e) = 0x1f;
  *(undefined2 *)((int)param_5 + 0x36) = 0x298;
  *(undefined *)(param_5 + 0xb) = 0x80;
  *(undefined *)((int)param_5 + 0x2d) = 0x80;
  *(undefined *)((int)param_5 + 0x2e) = 0x80;
  *(undefined *)((int)param_5 + 0x35) = 0xe4;
  *(undefined *)((int)param_5 + 0x3d) = 0xe4;
  *(undefined *)(param_5 + 0xd) = 0;
  *(undefined *)(param_5 + 0xf) = 0xd;
  *(undefined *)(param_5 + 0x11) = 0;
  *(undefined *)((int)param_5 + 0x45) = 0xff;
  *(undefined *)(param_5 + 0x13) = 0xd;
  *(undefined *)((int)param_5 + 0x4d) = 0xff;
  iVar1 = func_0x800a61c8(iVar2);
  iVar3 = func_0x800a60f8(iVar2);
  iVar1 = iVar1 * -0xf;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xfff;
  }
  iVar3 = iVar3 * -0xf;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  *(short *)(param_5 + 0xc) = param_1 + (short)(((iVar1 >> 0xc) + (iVar3 >> 0xc)) / 2);
  iVar1 = func_0x800a60f8(iVar2);
  iVar3 = func_0x800a61c8(iVar2);
  iVar1 = iVar1 * 0xf;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xfff;
  }
  iVar3 = iVar3 * -0xf;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  *(short *)((int)param_5 + 0x32) = param_2 + (short)(iVar1 >> 0xc) + (short)(iVar3 >> 0xc);
  iVar1 = func_0x800a61c8(iVar2);
  iVar3 = func_0x800a60f8(iVar2);
  iVar1 = iVar1 * 0xf;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xfff;
  }
  iVar3 = iVar3 * -0xf;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  *(short *)(param_5 + 0xe) = param_1 + (short)(((iVar1 >> 0xc) + (iVar3 >> 0xc)) / 2);
  iVar1 = func_0x800a60f8(iVar2);
  iVar3 = func_0x800a61c8(iVar2);
  iVar1 = iVar1 * -0xf;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xfff;
  }
  iVar3 = iVar3 * -0xf;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  *(short *)((int)param_5 + 0x3a) = param_2 + (short)(iVar1 >> 0xc) + (short)(iVar3 >> 0xc);
  iVar1 = func_0x800a61c8(iVar2);
  iVar2 = func_0x800a60f8(iVar2);
  iVar1 = iVar1 * -0xf;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xfff;
  }
  iVar2 = iVar2 * 0xf;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  *(short *)(param_5 + 0x10) = param_1 + (short)(((iVar1 >> 0xc) + (iVar2 >> 0xc)) / 2);
  param_4 = -param_4;
  iVar1 = func_0x800a60f8(param_4);
  iVar2 = func_0x800a61c8(param_4);
  iVar1 = iVar1 * 0xf;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xfff;
  }
  iVar2 = iVar2 * 0xf;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  *(short *)((int)param_5 + 0x42) = param_2 + (short)(iVar1 >> 0xc) + (short)(iVar2 >> 0xc);
  iVar1 = func_0x800a61c8(param_4);
  iVar2 = func_0x800a60f8(param_4);
  iVar1 = iVar1 * 0xf;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xfff;
  }
  iVar2 = iVar2 * 0xf;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  *(short *)(param_5 + 0x12) = param_1 + (short)(((iVar1 >> 0xc) + (iVar2 >> 0xc)) / 2);
  iVar1 = func_0x800a60f8(param_4);
  iVar2 = func_0x800a61c8(param_4);
  iVar1 = iVar1 * -0xf;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xfff;
  }
  iVar2 = iVar2 * 0xf;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  *(short *)((int)param_5 + 0x4a) = param_2 + (short)(iVar1 >> 0xc) + (short)(iVar2 >> 0xc);
                    /* Probable PsyQ macro: addPrim(). */
  *puVar4 = *puVar4 & 0xff000000 | *param_3 & 0xffffff;
  *param_3 = *param_3 & 0xff000000 | (uint)puVar4 & 0xffffff;
  return param_5 + 0x14;
}



/* 800e7498 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_prompt_begin_800e7498(void)

{
  overlay_2_o2_group_set_800dedf0(1,0xc01);
  overlay_2_o2_entry_reset_800deca8(1,0xb);
  overlay_2_o2_entry_reset_800deca8(1,0);
  overlay_2_o2_entry_reset_800deca8(1,10);
  overlay_2_o2_fade_set_800dee08(1,1,0,0x14);
  *(undefined *)(DAT_80112df8 + 3) = 0;
  *(undefined *)(DAT_80112df8 + 8) = 1;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 8) = 0;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x1e) = 0;
  *(char *)(DAT_80112df8 + 1) = *(char *)(DAT_80112df8 + 1) + '\x01';
  return;
}



/* 800e7554 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_save_prompt_input_800e7554(void)

{
  undefined uVar1;
  int iVar2;
  
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x2b;
  iVar2 = overlay_2_o2_fade_state_800dee84(1);
  if ((((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
      ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) || (iVar2 == 0)) {
    if ((iVar2 == 0) || (iVar2 == 3)) {
      if (DAT_80112df8[3] == '\x01') {
                    /* Possible PsyQ macro: setPolyFT4() + setSemiTrans(polyFT4, 1) +
                       setShadeTex(polyFT4, 1) */
        *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x2f;
        overlay_2_o2_fade_set_800dee08(1,0,0,0);
        *DAT_80112df8 = 1;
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
        *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0;
        overlay_2_o2_fade_set_800dee08(1,0,0,0);
        uVar1 = overlay_2_o2_save_exit_800e69a8(*(undefined4 *)(DAT_80112dc4 + 0xe0));
        *DAT_80112df8 = uVar1;
        DAT_80112df8[1] = 0;
      }
    }
    else {
      overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
      DAT_80112df8[3] = 2;
      func_0x8002db4c(0x3b);
    }
  }
  return;
}



/* 800e7758 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_presence_begin_800e7758(void)

{
  int iVar1;
  
  DAT_80112df8[8] = 1;
  overlay_2_o2_group_set_800dedf0(1,0xc01);
  iVar1 = overlay_2_o2_card_status_800e267c(0);
  if ((iVar1 == 0) || (iVar1 = overlay_2_o2_card_status_800e267c(1), iVar1 == 0)) {
    overlay_2_o2_fade_set_800dee08(5,1,0,0x14);
    DAT_80112df8[1] = DAT_80112df8[1] + '\x01';
  }
  else {
    *DAT_80112df8 = 2;
  }
  return;
}



/* 800e77ec */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_presence_wait_800e77ec(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = overlay_2_o2_fade_state_800dee84(5);
  iVar2 = overlay_2_o2_card_status_800e267c(0);
  if ((iVar2 == 0) || (iVar2 = overlay_2_o2_card_status_800e267c(1), iVar2 == 0)) {
                    /* Possible PsyQ macro: setPolyFT4() + setSemiTrans(polyFT4, 1) +
                       setShadeTex(polyFT4, 1) */
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x2f;
  }
  else if (iVar1 == 0) {
    overlay_2_o2_fade_set_800dee08(5,0,0,0);
    *DAT_80112df8 = 2;
    DAT_80112df8[1] = 0;
  }
  else if (iVar1 != 3) {
    overlay_2_o2_fade_set_800dee08(5,3,0xffffffff,0xffffffff);
  }
  return;
}



/* 800e78a0 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_pair_error_begin_800e78a0(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = overlay_2_o2_card_status_800e267c(0);
  iVar2 = overlay_2_o2_card_status_800e267c(1);
  if (((iVar1 == 2) || (iVar1 == 6)) && ((iVar2 == 2 || (iVar2 == 6)))) {
    DAT_80112df8[1] = DAT_80112df8[1] + '\x01';
    overlay_2_o2_fade_set_800dee08(4,1,0,0x14);
                    /* Possible PsyQ macro: setPolyFT4() */
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x2c;
  }
  else {
    *DAT_80112df8 = 3;
  }
  return;
}



/* 800e7948 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_save_pair_error_input_800e7948(void)

{
  undefined uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = overlay_2_o2_fade_state_800dee84(4);
  iVar3 = overlay_2_o2_card_status_800e267c(0);
  iVar4 = overlay_2_o2_card_status_800e267c(1);
  if (((iVar3 != 2) && (iVar3 != 6)) || ((iVar4 != 2 && (iVar4 != 6)))) {
    if ((iVar2 == 0) || (iVar2 == 3)) {
      if (DAT_80112df8[3] == '\x03') {
        *DAT_80112df8 = 1;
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
        goto LAB_800e7b6c;
      }
    }
    else {
      overlay_2_o2_fade_set_800dee08(4,3,0xffffffff,0xffffffff);
      DAT_80112df8[3] = 1;
    }
  }
  if ((((*(uint *)(_DAT_800bce60 + 300) & 0x20) == 0) ||
      ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) != 0)) && (iVar2 != 0)) {
    return;
  }
  if ((iVar2 != 0) && (iVar2 != 3)) {
    overlay_2_o2_fade_set_800dee08(4,3,0xffffffff,0xffffffff);
    DAT_80112df8[3] = 2;
    return;
  }
  if (DAT_80112df8[3] != '\x02') {
    return;
  }
  overlay_2_o2_fade_set_800dee08(4,0,0,0);
  *DAT_80112df8 = 0;
LAB_800e7b6c:
  DAT_80112df8[1] = 0;
  return;
}



/* 800e7b8c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_save_card_select_begin_800e7b8c(void)

{
  int iVar1;
  int iVar2;
  
  DAT_80112df8[8] = 0;
  DAT_80112df8[9] = 0;
  iVar1 = overlay_2_o2_card_status_800e267c(0);
  iVar2 = overlay_2_o2_card_status_800e267c(1);
  if (((iVar1 == 2) || (iVar1 == 6)) && ((iVar2 == 2 || (iVar2 == 6)))) {
    overlay_2_o2_group_set_800dedf0(1,0xc01);
    overlay_2_o2_entry_reset_800deca8(1,0);
    *DAT_80112df8 = 1;
    DAT_80112df8[1] = 0;
    DAT_80112df8[8] = 1;
  }
  else {
    overlay_2_o2_group_set_800dedf0(1,0xc04);
    overlay_2_o2_entry_reset_800deca8(1,2);
    overlay_2_o2_fade_set_800dee08(1,1,0,0x14);
    DAT_80112df8[1] = DAT_80112df8[1] + '\x01';
                    /* Possible PsyQ macro: setPolyFT4() + setSemiTrans(polyFT4, 1) */
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0x2e;
  }
  if ((iVar1 != 5) && (iVar2 == 5)) {
    DAT_80112df8[4] = 1;
  }
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x1e) = 0;
  return;
}



/* 800e7cdc */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_save_card_select_input_800e7cdc(void)

{
  char cVar1;
  undefined uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = overlay_2_o2_fade_state_800dee84(1);
  cVar1 = DAT_80112df8[4];
  iVar4 = overlay_2_o2_card_status_800e267c(0);
  iVar5 = overlay_2_o2_card_status_800e267c(1);
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 3) != 0) {
    DAT_80112df8[4] = DAT_80112df8[4] ^ 1;
  }
  if ((iVar4 == 2) || (iVar4 == 6)) {
    DAT_80112df8[4] = 1;
  }
  if ((iVar5 == 2) || (iVar5 == 6)) {
    DAT_80112df8[4] = 0;
  }
  if (((iVar4 == 2) || (iVar4 == 6)) && ((iVar5 == 2 || (iVar5 == 6)))) {
    overlay_2_o2_fade_set_800dee08(1,0,0,0);
    overlay_2_o2_group_set_800dedf0(1,0xc01);
    overlay_2_o2_entry_reset_800deca8(1,0);
    *DAT_80112df8 = 1;
    DAT_80112df8[1] = 0;
    return;
  }
  if ((iVar4 == 2) || (iVar4 == 6)) {
    iVar4 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar2 = 2;
LAB_800e7e70:
    *(undefined *)(iVar4 + 2) = uVar2;
  }
  else {
    if (DAT_80112df8[4] != '\0') {
      iVar4 = *(int *)(DAT_80112dc0 + 0x5c);
      uVar2 = 1;
      goto LAB_800e7e70;
    }
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 2) = 0;
  }
  if ((iVar5 == 2) || (iVar5 == 6)) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 3) = 2;
  }
  else if (DAT_80112df8[4] == '\x01') {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 3) = 0;
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 3) = 1;
  }
  if ((((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) ||
      ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) != 0)) && (iVar3 != 0)) {
LAB_800e7f9c:
    if ((((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
        ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) || (iVar3 == 0)) {
      if ((iVar3 == 0) || (iVar3 == 3)) {
        if (DAT_80112df8[3] == '\x02') {
          overlay_2_o2_fade_set_800dee08(1,0,0,0);
          *DAT_80112df8 = 0;
          goto LAB_800e8050;
        }
      }
      else {
        overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
        DAT_80112df8[3] = 2;
        func_0x8002db4c(0x3b);
      }
    }
    if (((*(uint *)(_DAT_800bce60 + 0x130) & 3) != 0) && (cVar1 != DAT_80112df8[4])) {
      func_0x8002db4c(0x3d);
    }
  }
  else {
    if ((iVar3 != 0) && (iVar3 != 3)) {
      overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
      DAT_80112df8[3] = 1;
      func_0x8002db4c(0x3c);
      goto LAB_800e7f9c;
    }
    if (DAT_80112df8[3] != '\x01') goto LAB_800e7f9c;
    overlay_2_o2_fade_set_800dee08(1,0,0,0);
    *DAT_80112df8 = 5;
LAB_800e8050:
    DAT_80112df8[1] = 0;
  }
  return;
}


