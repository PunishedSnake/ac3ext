/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800d8ca8 */
/* upstream candidate. visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint overlay_2_o2_metadata_page_tick_800d8ca8(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar1 = DAT_80112ddc;
  if ((*(ushort *)(_DAT_800bce60 + 0x156) & 0xb) != 0) {
    *(undefined4 *)(DAT_80112ddc + 0xe0) = 1;
    *(undefined4 *)(iVar1 + 0x10) = 0;
    overlay_2_o2_entry_reset_800deca8(2,2);
    overlay_2_o2_entry_reset_800deca8(2,3);
    overlay_2_o2_group_set_800dedf0(2,0xc);
  }
  if (*(int *)(DAT_80112ddc + 0x10) == 0) {
    overlay_2_o2_metadata_font_dispatch_800d3240();
  }
  if (*(int *)(DAT_80112ddc + 0x10) == 1) {
    if (*(char *)(DAT_80112ddc + 0x1c) == '\0') {
      overlay_2_o2_metadata_icons_draw_800d4ca4();
    }
    if (*(char *)(DAT_80112ddc + 0x1c) == '\x01') {
      overlay_2_o2_metadata_labels_draw_800d4394();
    }
  }
  if (*(int *)(DAT_80112ddc + 0x10) == 0) {
    overlay_2_o2_metadata_summary_input_800d4f78();
  }
  else if (*(int *)(DAT_80112ddc + 0x10) == 1) {
    overlay_2_o2_metadata_detail_input_800d7db0();
  }
  if (*(int *)(DAT_80112ddc + 0xe0) == 0) {
    if ((*(short *)(_DAT_800bce60 + 0x156) != 0) ||
       (*(int *)(_DAT_800bce60 + 0x124) != *(int *)(DAT_80112ddc + 0xe8))) {
      *(undefined4 *)(DAT_80112ddc + 0xe0) = 1;
    }
  }
  else {
    if (*(short *)(_DAT_800bce60 + 0x156) == 0) {
      if ((*(uint *)(_DAT_800bce60 + 0x124) & 4) != 0) {
        *(undefined2 *)(DAT_80112ddc + 0xc) = 0;
      }
      if ((*(uint *)(_DAT_800bce60 + 0x124) & 2) != 0) {
        *(undefined2 *)(DAT_80112ddc + 0xc) = 0;
      }
      if ((*(uint *)(_DAT_800bce60 + 0x124) & 0x10) != 0) {
        *(undefined2 *)(DAT_80112ddc + 0xc) = 1;
      }
      if ((*(uint *)(_DAT_800bce60 + 0x124) & 1) != 0) {
        *(undefined2 *)(DAT_80112ddc + 0xc) = 2;
      }
      if ((*(uint *)(_DAT_800bce60 + 0x124) & 8) != 0) {
        *(undefined2 *)(DAT_80112ddc + 0xc) = 3;
      }
      if ((*(uint *)(_DAT_800bce60 + 0x124) & 0x20) != 0) {
        *(undefined2 *)(DAT_80112ddc + 0xc) = 5;
      }
      iVar1 = DAT_80112dc0;
      if (*(short *)(DAT_80112ddc + 0xc) < 4) {
        *(undefined4 *)(DAT_80112ddc + 0xe4) = 1;
        *(undefined *)(*(int *)(iVar1 + 0x5c) + 0xb) = 4;
        *(undefined4 *)(DAT_80112ddc + 0xe0) = 0;
      }
      iVar2 = DAT_80112ddc;
      iVar1 = _DAT_800bce60;
      *(undefined4 *)(DAT_80112ddc + 0xe8) = *(undefined4 *)(_DAT_800bce60 + 0x124);
      if (*(int *)(iVar1 + 0x124) == 0) {
        *(undefined2 *)(iVar2 + 0xc) = 4;
      }
      return 0;
    }
    if ((*(ushort *)(_DAT_800bce60 + 0x156) & 8) != 0) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xb) = 5;
    }
  }
  iVar2 = DAT_80112ddc;
  iVar1 = _DAT_800bce60;
  *(undefined4 *)(DAT_80112ddc + 0xe8) = *(undefined4 *)(_DAT_800bce60 + 0x124);
  if (*(int *)(iVar1 + 0x124) == 0) {
    *(undefined2 *)(iVar2 + 0xc) = 4;
  }
  if (*(int *)(DAT_80112ddc + 0xe4) == 0) {
    uVar3 = (uint)*(byte *)(DAT_80112ddc + 0xc);
    *(byte *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xb) = *(byte *)(DAT_80112ddc + 0xc);
  }
  else {
    *(undefined4 *)(DAT_80112ddc + 0x10) = 0;
    overlay_2_o2_entry_reset_800deca8(2,2);
    overlay_2_o2_entry_reset_800deca8(2,3);
    overlay_2_o2_group_set_800dedf0(2,0xc);
    if (*(short *)(DAT_80112ddc + 0xc) < 4) {
      overlay_2_o2_upload_tim_800ecf88(*(undefined4 *)
                    (*(short *)(DAT_80112ddc + 0xc) * 4 + *(int *)(DAT_80112dc4 + 0x1bc)));
    }
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xb) = 4;
    iVar1 = DAT_80112ddc;
    *(undefined *)(DAT_80112ddc + 0x1f) = 0;
    iVar2 = DAT_80112ddc;
    *(undefined4 *)(iVar1 + 0xe4) = 0;
    *(undefined *)(iVar2 + 0x1e) = 0;
    *(undefined *)(DAT_80112ddc + 0x22) = 0;
    *(undefined *)(DAT_80112ddc + 0x23) = 0;
    *(undefined *)(DAT_80112ddc + 0x20) = 0;
    *(undefined *)(DAT_80112ddc + 0x21) = 0;
    *(undefined2 *)(DAT_80112ddc + 0xe) = 0;
    overlay_2_o2_campaign_presets_800d1b6c();
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3e) = 0;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3f) = 0;
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    uVar3 = overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
  }
  return uVar3;
}



/* 800d8cb0 */
/* unresolved. visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint overlay_2_entry_800d8cb0(void)

{
  int iVar1;
  int iVar2;
  int in_v0;
  uint uVar3;
  
  iVar1 = DAT_80112ddc;
  if ((*(ushort *)(in_v0 + 0x156) & 0xb) != 0) {
    *(undefined4 *)(DAT_80112ddc + 0xe0) = 1;
    *(undefined4 *)(iVar1 + 0x10) = 0;
    overlay_2_o2_entry_reset_800deca8(2,2);
    overlay_2_o2_entry_reset_800deca8(2,3);
    overlay_2_o2_group_set_800dedf0(2,0xc);
  }
  if (*(int *)(DAT_80112ddc + 0x10) == 0) {
    overlay_2_o2_metadata_font_dispatch_800d3240();
  }
  if (*(int *)(DAT_80112ddc + 0x10) == 1) {
    if (*(char *)(DAT_80112ddc + 0x1c) == '\0') {
      overlay_2_o2_metadata_icons_draw_800d4ca4();
    }
    if (*(char *)(DAT_80112ddc + 0x1c) == '\x01') {
      overlay_2_o2_metadata_labels_draw_800d4394();
    }
  }
  if (*(int *)(DAT_80112ddc + 0x10) == 0) {
    overlay_2_o2_metadata_summary_input_800d4f78();
  }
  else if (*(int *)(DAT_80112ddc + 0x10) == 1) {
    overlay_2_o2_metadata_detail_input_800d7db0();
  }
  if (*(int *)(DAT_80112ddc + 0xe0) == 0) {
    if ((*(short *)(_DAT_800bce60 + 0x156) != 0) ||
       (*(int *)(_DAT_800bce60 + 0x124) != *(int *)(DAT_80112ddc + 0xe8))) {
      *(undefined4 *)(DAT_80112ddc + 0xe0) = 1;
    }
  }
  else {
    if (*(short *)(_DAT_800bce60 + 0x156) == 0) {
      if ((*(uint *)(_DAT_800bce60 + 0x124) & 4) != 0) {
        *(undefined2 *)(DAT_80112ddc + 0xc) = 0;
      }
      if ((*(uint *)(_DAT_800bce60 + 0x124) & 2) != 0) {
        *(undefined2 *)(DAT_80112ddc + 0xc) = 0;
      }
      if ((*(uint *)(_DAT_800bce60 + 0x124) & 0x10) != 0) {
        *(undefined2 *)(DAT_80112ddc + 0xc) = 1;
      }
      if ((*(uint *)(_DAT_800bce60 + 0x124) & 1) != 0) {
        *(undefined2 *)(DAT_80112ddc + 0xc) = 2;
      }
      if ((*(uint *)(_DAT_800bce60 + 0x124) & 8) != 0) {
        *(undefined2 *)(DAT_80112ddc + 0xc) = 3;
      }
      if ((*(uint *)(_DAT_800bce60 + 0x124) & 0x20) != 0) {
        *(undefined2 *)(DAT_80112ddc + 0xc) = 5;
      }
      iVar1 = DAT_80112dc0;
      if (*(short *)(DAT_80112ddc + 0xc) < 4) {
        *(undefined4 *)(DAT_80112ddc + 0xe4) = 1;
        *(undefined *)(*(int *)(iVar1 + 0x5c) + 0xb) = 4;
        *(undefined4 *)(DAT_80112ddc + 0xe0) = 0;
      }
      iVar2 = DAT_80112ddc;
      iVar1 = _DAT_800bce60;
      *(undefined4 *)(DAT_80112ddc + 0xe8) = *(undefined4 *)(_DAT_800bce60 + 0x124);
      if (*(int *)(iVar1 + 0x124) == 0) {
        *(undefined2 *)(iVar2 + 0xc) = 4;
      }
      return 0;
    }
    if ((*(ushort *)(_DAT_800bce60 + 0x156) & 8) != 0) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xb) = 5;
    }
  }
  iVar2 = DAT_80112ddc;
  iVar1 = _DAT_800bce60;
  *(undefined4 *)(DAT_80112ddc + 0xe8) = *(undefined4 *)(_DAT_800bce60 + 0x124);
  if (*(int *)(iVar1 + 0x124) == 0) {
    *(undefined2 *)(iVar2 + 0xc) = 4;
  }
  if (*(int *)(DAT_80112ddc + 0xe4) == 0) {
    uVar3 = (uint)*(byte *)(DAT_80112ddc + 0xc);
    *(byte *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xb) = *(byte *)(DAT_80112ddc + 0xc);
  }
  else {
    *(undefined4 *)(DAT_80112ddc + 0x10) = 0;
    overlay_2_o2_entry_reset_800deca8(2,2);
    overlay_2_o2_entry_reset_800deca8(2,3);
    overlay_2_o2_group_set_800dedf0(2,0xc);
    if (*(short *)(DAT_80112ddc + 0xc) < 4) {
      overlay_2_o2_upload_tim_800ecf88(*(undefined4 *)
                    (*(short *)(DAT_80112ddc + 0xc) * 4 + *(int *)(DAT_80112dc4 + 0x1bc)));
    }
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xb) = 4;
    iVar1 = DAT_80112ddc;
    *(undefined *)(DAT_80112ddc + 0x1f) = 0;
    iVar2 = DAT_80112ddc;
    *(undefined4 *)(iVar1 + 0xe4) = 0;
    *(undefined *)(iVar2 + 0x1e) = 0;
    *(undefined *)(DAT_80112ddc + 0x22) = 0;
    *(undefined *)(DAT_80112ddc + 0x23) = 0;
    *(undefined *)(DAT_80112ddc + 0x20) = 0;
    *(undefined *)(DAT_80112ddc + 0x21) = 0;
    *(undefined2 *)(DAT_80112ddc + 0xe) = 0;
    overlay_2_o2_campaign_presets_800d1b6c();
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3e) = 0;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3f) = 0;
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    uVar3 = overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
  }
  return uVar3;
}



/* 800d911c */
/* upstream candidate. loop */


void overlay_2_o2_dialog_colours_reset_800d911c(void)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    *(undefined *)(DAT_80112ddc + iVar3 + 0xec) = 0x88;
    *(undefined *)(DAT_80112ddc + iVar3 + 0xf0) = 0x80;
    *(undefined *)(DAT_80112ddc + iVar3 + 0xf4) = 0x10;
    iVar2 = DAT_80112ddc + iVar3;
    iVar3 = iVar3 + 1;
    *(undefined *)(iVar2 + 0xf8) = 0xf0;
  } while (iVar3 < 4);
  *(undefined *)(DAT_80112ddc + 0x11a) = 0xf0;
  *(undefined *)(DAT_80112ddc + 0x11b) = 0x6e;
  *(undefined *)(DAT_80112ddc + 0x11c) = 0;
  *(undefined *)(DAT_80112ddc + 0x11e) = 0xf0;
  *(undefined *)(DAT_80112ddc + 0x11f) = 0x6e;
  *(undefined *)(DAT_80112ddc + 0x120) = 0;
  iVar3 = DAT_80112ddc;
  *(undefined *)(DAT_80112ddc + 0x121) = 0;
  *(undefined *)(iVar3 + 0x11d) = 0;
  iVar3 = DAT_80112ddc;
  pcVar1 = (char *)(DAT_80112ddc + 1);
  *(undefined4 *)(DAT_80112ddc + 0xfc) = 0;
  *(char *)(iVar3 + 1) = *pcVar1 + '\x01';
  return;
}



/* 800d91fc */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_controller_thresholds_800d91fc(void)

{
  undefined *puVar1;
  undefined *puVar2;
  short sVar3;
  undefined4 uVar4;
  int iVar5;
  undefined uVar6;
  int iVar7;
  undefined2 *puVar8;
  undefined2 local_40;
  undefined2 local_3e;
  undefined2 local_3c;
  undefined2 local_3a;
  undefined local_38;
  undefined local_37;
  undefined local_36;
  int local_30;
  int local_2c;
  
  puVar1 = DAT_80112ddc;
  iVar5 = *(int *)(DAT_80112ddc + 0xfc);
  iVar7 = (int)*(short *)(_DAT_800bce60 + 100);
  puVar8 = (undefined2 *)(DAT_80112ddc + 0x10a);
  uVar6 = (undefined)*(short *)(_DAT_800bce60 + 100);
  if (iVar5 == 1) {
    if (iVar7 < 0x80) {
      local_30 = ((byte)DAT_80112ddc[0xed] - 0x80) * 0x46;
      if (local_30 < 0) {
        local_30 = local_30 + 0x7f;
      }
      local_2c = (iVar7 + -0x80) * 0x46;
      if (local_2c < 0) {
        local_2c = local_2c + 0x7f;
      }
      local_2c = local_2c >> 7;
    }
    else {
      local_30 = ((byte)DAT_80112ddc[0xed] - 0x80) * 0x46;
      if (local_30 < 0) {
        local_30 = local_30 + 0x7f;
      }
      local_2c = 0;
    }
    local_30 = local_30 >> 7;
    if (((*(uint *)(_DAT_800bce60 + 300) & 0x40) != 0) && (iVar7 < 0x70)) {
      func_0x8002db4c(0x3c);
      DAT_80112ddc[0xf1] = uVar6;
      *(undefined4 *)(DAT_80112ddc + 0xfc) = 2;
    }
  }
  else if (iVar5 < 2) {
    if (iVar5 == 0) {
      if (iVar7 < 0x80) {
        local_2c = (iVar7 + -0x80) * 0x46;
        local_30 = 0;
        if (local_2c < 0) {
          local_2c = local_2c + 0x7f;
        }
        local_2c = local_2c >> 7;
      }
      else {
        local_30 = (iVar7 + -0x80) * 0x46;
        if (local_30 < 0) {
          local_30 = local_30 + 0x7f;
        }
        local_30 = local_30 >> 7;
        local_2c = 0;
      }
      if (((*(uint *)(_DAT_800bce60 + 300) & 0x40) != 0) && (0x90 < iVar7)) {
        func_0x8002db4c(0x3c);
        DAT_80112ddc[0xed] = uVar6;
        *(undefined4 *)(DAT_80112ddc + 0xfc) = 1;
      }
    }
  }
  else if (iVar5 == 2) {
    local_30 = ((byte)DAT_80112ddc[0xed] - 0x80) * 0x46;
    if (local_30 < 0) {
      local_30 = local_30 + 0x7f;
    }
    local_30 = local_30 >> 7;
    local_2c = ((byte)DAT_80112ddc[0xf1] - 0x80) * 0x46;
    if (local_2c < 0) {
      local_2c = local_2c + 0x7f;
    }
    local_2c = local_2c >> 7;
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x40) != 0) {
      func_0x8002db4c(0x3c);
      iVar5 = _DAT_800bce60;
      *(undefined *)(_DAT_800bce60 + 0x310) = DAT_80112ddc[0xf1];
      *(undefined *)(iVar5 + 0x311) = *(undefined *)(_DAT_800bce60 + 100);
      *(undefined *)(iVar5 + 0x312) = DAT_80112ddc[0xed];
      *DAT_80112ddc = 0;
      DAT_80112ddc[1] = 0;
      overlay_2_o2_entry_reset_800deca8(2,0);
      overlay_2_o2_entry_enter_800debb8(0,1);
    }
  }
  *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x14) = DAT_80112ddc[0xfc] + 'J';
  local_38 = 0x80;
  local_37 = 0x80;
  local_36 = 0x80;
  local_40 = 0x82;
  local_3e = 0x28;
  local_3c = 0x96;
  local_3a = 0x28;
  uVar4 = overlay_2_o2_line_double_800f6e68(&local_40,*(undefined4 *)(DAT_80112ddc + 8),*(undefined4 *)(DAT_80112dc4 + 8)
                      );
  puVar2 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  local_40 = 0x82;
  local_3e = 0x6e;
  local_3c = 0x96;
  local_3a = 0x6e;
  uVar4 = overlay_2_o2_line_double_800f6e68(&local_40,*(undefined4 *)(puVar2 + 8),*(undefined4 *)(DAT_80112dc4 + 8));
  puVar2 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  local_40 = 0x82;
  local_3e = 0xb4;
  local_3c = 0x96;
  local_3a = 0xb4;
  uVar4 = overlay_2_o2_line_double_800f6e68(&local_40,*(undefined4 *)(puVar2 + 8),*(undefined4 *)(DAT_80112dc4 + 8));
  puVar2 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  local_40 = 0x82;
  local_3e = 0x28;
  local_3c = 0x82;
  local_3a = 0xb4;
  uVar4 = overlay_2_o2_line_double_800f6e68(&local_40,*(undefined4 *)(puVar2 + 8),*(undefined4 *)(DAT_80112dc4 + 8));
  puVar2 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  local_40 = 0x96;
  local_3e = 0x28;
  local_3c = 0x96;
  local_3a = 0xb4;
  uVar4 = overlay_2_o2_line_double_800f6e68(&local_40,*(undefined4 *)(puVar2 + 8),*(undefined4 *)(DAT_80112dc4 + 8));
  puVar2 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  local_40 = 0xaa;
  local_3e = 0x28;
  local_3c = 0xbe;
  local_3a = 0x28;
  uVar4 = overlay_2_o2_line_double_800f6e68(&local_40,*(undefined4 *)(puVar2 + 8),*(undefined4 *)(DAT_80112dc4 + 8));
  puVar2 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  local_40 = 0xaa;
  local_3e = 0x6e;
  local_3c = 0xbe;
  local_3a = 0x6e;
  uVar4 = overlay_2_o2_line_double_800f6e68(&local_40,*(undefined4 *)(puVar2 + 8),*(undefined4 *)(DAT_80112dc4 + 8));
  puVar2 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  local_40 = 0xaa;
  local_3e = 0xb4;
  local_3c = 0xbe;
  local_3a = 0xb4;
  uVar4 = overlay_2_o2_line_double_800f6e68(&local_40,*(undefined4 *)(puVar2 + 8),*(undefined4 *)(DAT_80112dc4 + 8));
  puVar2 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  local_40 = 0xaa;
  local_3e = 0x28;
  local_3c = 0xaa;
  local_3a = 0xb4;
  uVar4 = overlay_2_o2_line_double_800f6e68(&local_40,*(undefined4 *)(puVar2 + 8),*(undefined4 *)(DAT_80112dc4 + 8));
  puVar2 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  local_40 = 0xbe;
  local_3e = 0x28;
  local_3c = 0xbe;
  local_3a = 0xb4;
  uVar4 = overlay_2_o2_line_double_800f6e68(&local_40,*(undefined4 *)(puVar2 + 8),*(undefined4 *)(DAT_80112dc4 + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  *puVar8 = 0x82;
  *(undefined2 *)(puVar1 + 0x10c) = 0x6e;
  *(undefined2 *)(puVar1 + 0x10e) = 0x96;
  *(undefined2 *)(puVar1 + 0x110) = 0x6e;
  *(undefined2 *)(puVar1 + 0x112) = 0x82;
  *(undefined2 *)(puVar1 + 0x116) = 0x96;
  puVar1[0x122] = 0x40;
  puVar1[0x124] = 0;
  puVar1[0x126] = 0x40;
  puVar1[0x128] = 0;
  sVar3 = (short)local_30 + 0x6e;
  *(short *)(puVar1 + 0x114) = sVar3;
  *(short *)(puVar1 + 0x118) = sVar3;
  puVar1[0x123] = 0x37;
  puVar1[0x127] = 0x37;
  uVar4 = overlay_2_o2_poly_g4_800f7244(puVar8,*(undefined4 *)(DAT_80112ddc + 8),*(undefined4 *)(DAT_80112dc4 + 8));
  puVar2 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  *puVar8 = 0x82;
  *(undefined2 *)(puVar1 + 0x10c) = 0x6e;
  *(undefined2 *)(puVar1 + 0x10e) = 0x96;
  *(undefined2 *)(puVar1 + 0x110) = 0x6e;
  *(undefined2 *)(puVar1 + 0x112) = 0x82;
  *(undefined2 *)(puVar1 + 0x116) = 0x96;
  sVar3 = (short)local_2c + 0x6e;
  *(short *)(puVar1 + 0x114) = sVar3;
  *(short *)(puVar1 + 0x118) = sVar3;
  uVar4 = overlay_2_o2_poly_g4_800f7244(puVar8,*(undefined4 *)(puVar2 + 8),*(undefined4 *)(DAT_80112dc4 + 8));
  puVar2 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  *puVar8 = 0xaa;
  *(undefined2 *)(puVar1 + 0x10c) = 0x6e;
  *(undefined2 *)(puVar1 + 0x10e) = 0xbe;
  *(undefined2 *)(puVar1 + 0x110) = 0x6e;
  *(undefined2 *)(puVar1 + 0x112) = 0xaa;
  sVar3 = 0x6e - (short)local_2c;
  *(short *)(puVar1 + 0x114) = sVar3;
  *(short *)(puVar1 + 0x118) = sVar3;
  iVar5 = DAT_80112dc4;
  *(undefined2 *)(puVar1 + 0x116) = 0xbe;
  uVar4 = overlay_2_o2_poly_g4_800f7244(puVar8,*(undefined4 *)(puVar2 + 8),*(undefined4 *)(iVar5 + 8));
  puVar2 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  *puVar8 = 0xaa;
  *(undefined2 *)(puVar1 + 0x10c) = 0x6e;
  *(undefined2 *)(puVar1 + 0x10e) = 0xbe;
  *(undefined2 *)(puVar1 + 0x110) = 0x6e;
  *(undefined2 *)(puVar1 + 0x112) = 0xaa;
  sVar3 = 0x6e - (short)local_30;
  *(short *)(puVar1 + 0x114) = sVar3;
  *(short *)(puVar1 + 0x118) = sVar3;
  iVar5 = DAT_80112dc4;
  *(undefined2 *)(puVar1 + 0x116) = 0xbe;
  uVar4 = overlay_2_o2_poly_g4_800f7244(puVar8,*(undefined4 *)(puVar2 + 8),*(undefined4 *)(iVar5 + 8));
  puVar2 = DAT_80112ddc;
  iVar5 = _DAT_800bce60;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar5 = (*(short *)(iVar5 + 100) + -0x80) * 0x46;
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0x7f;
  }
  sVar3 = (short)(iVar5 >> 7);
  *(short *)(puVar1 + 0x10c) = sVar3 + 0x6e;
  *(short *)(puVar1 + 0x110) = sVar3 + 100;
  *(short *)(puVar1 + 0x114) = sVar3 + 0x78;
  iVar5 = DAT_80112dc4;
  *puVar8 = 0x82;
  *(undefined2 *)(puVar1 + 0x10e) = 0x78;
  *(undefined2 *)(puVar1 + 0x112) = 0x78;
  uVar4 = overlay_2_o2_triangle_gouraud_800f73a4(puVar8,*(undefined4 *)(puVar2 + 8),*(undefined4 *)(iVar5 + 8));
  puVar2 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  *(short *)(puVar1 + 0x10c) = 0x6e - sVar3;
  *(short *)(puVar1 + 0x110) = 100 - sVar3;
  *(short *)(puVar1 + 0x114) = 0x78 - sVar3;
  iVar5 = DAT_80112dc4;
  *puVar8 = 0xbe;
  *(undefined2 *)(puVar1 + 0x10e) = 200;
  *(undefined2 *)(puVar1 + 0x112) = 200;
  uVar4 = overlay_2_o2_triangle_gouraud_800f73a4(puVar8,*(undefined4 *)(puVar2 + 8),*(undefined4 *)(iVar5 + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  return;
}



/* 800d9994 */
/* upstream candidate. switch dispatch / loop */


/* WARNING: Removing unreachable block (ram,0x800da08c) */
/* WARNING: Removing unreachable block (ram,0x800d9ff4) */
/* WARNING: Removing unreachable block (ram,0x800d9f5c) */
/* WARNING: Removing unreachable block (ram,0x800d9ec0) */
/* WARNING: Removing unreachable block (ram,0x800d9e24) */
/* WARNING: Removing unreachable block (ram,0x800d9d88) */
/* WARNING: Removing unreachable block (ram,0x800d9cec) */
/* WARNING: Removing unreachable block (ram,0x800d9c4c) */
/* WARNING: Removing unreachable block (ram,0x800d9c80) */
/* WARNING: Removing unreachable block (ram,0x800d9d20) */
/* WARNING: Removing unreachable block (ram,0x800d9dbc) */
/* WARNING: Removing unreachable block (ram,0x800d9e58) */
/* WARNING: Removing unreachable block (ram,0x800d9ef4) */
/* WARNING: Removing unreachable block (ram,0x800d9f90) */
/* WARNING: Removing unreachable block (ram,0x800da028) */
/* WARNING: Removing unreachable block (ram,0x800da0c0) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_controller_extrema_800d9994(void)

{
  undefined4 *puVar1;
  short sVar2;
  short sVar3;
  undefined *puVar4;
  int iVar5;
  undefined4 uVar6;
  undefined uVar7;
  int iVar8;
  undefined *puVar9;
  undefined2 *puVar10;
  undefined2 local_40;
  undefined2 local_3e;
  undefined2 local_3c;
  undefined2 local_3a;
  undefined2 local_38;
  undefined2 local_36;
  undefined2 local_34;
  undefined2 local_32;
  undefined local_30;
  undefined local_2f;
  undefined local_2e;
  undefined local_2d;
  undefined local_2c;
  
  puVar9 = DAT_80112ddc;
  puVar10 = (undefined2 *)(DAT_80112ddc + 0x10a);
  DAT_80112ddc[0x11a] = 0x80;
  puVar9[0x11b] = 0x80;
  puVar9[0x11c] = 0x80;
  puVar9[0x11e] = 0x80;
  puVar9[0x11f] = 0x80;
  puVar9[0x120] = 0x80;
  puVar9[0x122] = 0x80;
  puVar9[0x123] = 0x80;
  puVar9[0x124] = 0x80;
  puVar9[0x126] = 0x80;
  puVar9[0x127] = 0x80;
  puVar9[0x128] = 0x80;
  iVar8 = (*(short *)(_DAT_800bce60 + 0x68) + -0x80) * 0x23;
  if (iVar8 < 0) {
    iVar8 = iVar8 + 0x7f;
  }
  iVar5 = (*(short *)(_DAT_800bce60 + 0x66) + -0x80) * 0x46;
  sVar2 = (short)(iVar8 >> 7);
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0x7f;
  }
  sVar3 = (short)(iVar5 >> 7);
  *(short *)(puVar9 + 0x10a) = sVar2 + 0x69;
  *(short *)(puVar9 + 0x10c) = sVar3 + 0x68;
  *(short *)(puVar9 + 0x10e) = sVar2 + 0x6c;
  *(short *)(puVar9 + 0x112) = sVar2 + 0x66;
  puVar4 = DAT_80112ddc;
  *(short *)(puVar9 + 0x118) = sVar3 + 0x74;
  iVar8 = DAT_80112dc4;
  *(short *)(puVar9 + 0x110) = sVar3 + 0x6e;
  *(short *)(puVar9 + 0x114) = sVar3 + 0x6e;
  *(short *)(puVar9 + 0x116) = sVar2 + 0x69;
  uVar6 = overlay_2_o2_poly_g4_800f7244(puVar10,*(undefined4 *)(puVar4 + 8),*(undefined4 *)(iVar8 + 8));
  puVar4 = DAT_80112ddc;
  iVar5 = _DAT_800bce60;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar6;
  iVar8 = (*(short *)(iVar5 + 100) + -0x80) * 0x23;
  if (iVar8 < 0) {
    iVar8 = iVar8 + 0x7f;
  }
  iVar5 = (*(short *)(iVar5 + 0x62) + -0x80) * 0x46;
  sVar2 = (short)(iVar8 >> 7);
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0x7f;
  }
  sVar3 = (short)(iVar5 >> 7);
  *(short *)(puVar9 + 0x10a) = sVar2 + 0xd7;
  *(short *)(puVar9 + 0x10c) = sVar3 + 0x68;
  *(short *)(puVar9 + 0x10e) = sVar2 + 0xda;
  *(short *)(puVar9 + 0x112) = sVar2 + 0xd4;
  iVar8 = DAT_80112dc4;
  *(short *)(puVar9 + 0x110) = sVar3 + 0x6e;
  *(short *)(puVar9 + 0x114) = sVar3 + 0x6e;
  *(short *)(puVar9 + 0x116) = sVar2 + 0xd7;
  *(short *)(puVar9 + 0x118) = sVar3 + 0x74;
  uVar6 = overlay_2_o2_poly_g4_800f7244(puVar10,*(undefined4 *)(puVar4 + 8),*(undefined4 *)(iVar8 + 8));
  iVar5 = 0;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar6;
  iVar8 = 0;
  do {
    sVar2 = *(short *)(iVar8 + _DAT_800bce60 + 0x62);
    uVar7 = (undefined)*(undefined2 *)(iVar8 + _DAT_800bce60 + 0x62);
    if (sVar2 < (short)(ushort)(byte)DAT_80112ddc[iVar5 + 0xf0]) {
      DAT_80112ddc[iVar5 + 0xf0] = uVar7;
    }
    if ((short)(ushort)(byte)DAT_80112ddc[iVar5 + 0xec] < sVar2) {
      DAT_80112ddc[iVar5 + 0xec] = uVar7;
    }
    iVar5 = iVar5 + 1;
    iVar8 = iVar5 * 2;
  } while (iVar5 < 4);
  puVar9[0x11a] = 0xf0;
  puVar9[0x11b] = 0x6e;
  puVar9[0x11c] = 0;
  puVar9[0x11e] = 0x40;
  puVar9[0x11f] = 0x37;
  puVar9[0x120] = 0;
  puVar9[0x122] = 0x40;
  puVar9[0x123] = 0x37;
  puVar9[0x124] = 0;
  puVar4 = DAT_80112ddc;
  *puVar10 = 0x69;
  *(undefined2 *)(puVar9 + 0x10c) = 0x6e;
  *(undefined2 *)(puVar9 + 0x10e) = 0x69;
  *(short *)(puVar9 + 0x110) = (short)((uint)(byte)puVar4[0xf2] * 0x8c >> 8) + 0x28;
  *(short *)(puVar9 + 0x112) = (short)((uint)(byte)puVar4[0xef] * 0x46 >> 8) + 0x46;
  iVar8 = DAT_80112dc4;
  *(undefined2 *)(puVar9 + 0x114) = 0x6e;
  uVar6 = overlay_2_o2_triangle_gouraud_800f73a4(puVar10,*(undefined4 *)(puVar4 + 8),*(undefined4 *)(iVar8 + 8));
  puVar4 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar6;
  *puVar10 = 0x69;
  *(undefined2 *)(puVar9 + 0x10c) = 0x6e;
  *(undefined2 *)(puVar9 + 0x10e) = 0x69;
  *(short *)(puVar9 + 0x110) = (short)((uint)(byte)puVar4[0xee] * 0x8c >> 8) + 0x28;
  *(short *)(puVar9 + 0x112) = (short)((uint)(byte)puVar4[0xef] * 0x46 >> 8) + 0x46;
  iVar8 = DAT_80112dc4;
  *(undefined2 *)(puVar9 + 0x114) = 0x6e;
  uVar6 = overlay_2_o2_triangle_gouraud_800f73a4(puVar10,*(undefined4 *)(puVar4 + 8),*(undefined4 *)(iVar8 + 8));
  puVar4 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar6;
  *puVar10 = 0x69;
  *(undefined2 *)(puVar9 + 0x10c) = 0x6e;
  *(undefined2 *)(puVar9 + 0x10e) = 0x69;
  *(short *)(puVar9 + 0x110) = (short)((uint)(byte)puVar4[0xee] * 0x8c >> 8) + 0x28;
  *(short *)(puVar9 + 0x112) = (short)((uint)(byte)puVar4[0xf3] * 0x46 >> 8) + 0x46;
  iVar8 = DAT_80112dc4;
  *(undefined2 *)(puVar9 + 0x114) = 0x6e;
  uVar6 = overlay_2_o2_triangle_gouraud_800f73a4(puVar10,*(undefined4 *)(puVar4 + 8),*(undefined4 *)(iVar8 + 8));
  puVar4 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar6;
  *puVar10 = 0x69;
  *(undefined2 *)(puVar9 + 0x10c) = 0x6e;
  *(undefined2 *)(puVar9 + 0x10e) = 0x69;
  *(short *)(puVar9 + 0x110) = (short)((uint)(byte)puVar4[0xf2] * 0x8c >> 8) + 0x28;
  *(short *)(puVar9 + 0x112) = (short)((uint)(byte)puVar4[0xf3] * 0x46 >> 8) + 0x46;
  iVar8 = DAT_80112dc4;
  *(undefined2 *)(puVar9 + 0x114) = 0x6e;
  uVar6 = overlay_2_o2_triangle_gouraud_800f73a4(puVar10,*(undefined4 *)(puVar4 + 8),*(undefined4 *)(iVar8 + 8));
  puVar4 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar6;
  *puVar10 = 0xd7;
  *(undefined2 *)(puVar9 + 0x10c) = 0x6e;
  *(undefined2 *)(puVar9 + 0x10e) = 0xd7;
  *(short *)(puVar9 + 0x110) = (short)((uint)(byte)puVar4[0xf0] * 0x8c >> 8) + 0x28;
  *(short *)(puVar9 + 0x112) = (short)((uint)(byte)puVar4[0xed] * 0x46 >> 8) + 0xb4;
  *(undefined2 *)(puVar9 + 0x114) = 0x6e;
  uVar6 = overlay_2_o2_triangle_gouraud_800f73a4(puVar10,*(undefined4 *)(DAT_80112ddc + 8),*(undefined4 *)(DAT_80112dc4 + 8));
  puVar4 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar6;
  *puVar10 = 0xd7;
  *(undefined2 *)(puVar9 + 0x10c) = 0x6e;
  *(undefined2 *)(puVar9 + 0x10e) = 0xd7;
  *(short *)(puVar9 + 0x110) = (short)((uint)(byte)puVar4[0xec] * 0x8c >> 8) + 0x28;
  *(short *)(puVar9 + 0x112) = (short)((uint)(byte)puVar4[0xed] * 0x46 >> 8) + 0xb4;
  *(undefined2 *)(puVar9 + 0x114) = 0x6e;
  uVar6 = overlay_2_o2_triangle_gouraud_800f73a4(puVar10,*(undefined4 *)(puVar4 + 8),*(undefined4 *)(DAT_80112dc4 + 8));
  puVar4 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar6;
  *puVar10 = 0xd7;
  *(undefined2 *)(puVar9 + 0x10c) = 0x6e;
  *(undefined2 *)(puVar9 + 0x10e) = 0xd7;
  *(short *)(puVar9 + 0x110) = (short)((uint)(byte)puVar4[0xec] * 0x8c >> 8) + 0x28;
  *(short *)(puVar9 + 0x112) = (short)((uint)(byte)puVar4[0xf1] * 0x46 >> 8) + 0xb4;
  *(undefined2 *)(puVar9 + 0x114) = 0x6e;
  uVar6 = overlay_2_o2_triangle_gouraud_800f73a4(puVar10,*(undefined4 *)(puVar4 + 8),*(undefined4 *)(DAT_80112dc4 + 8));
  puVar4 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar6;
  *puVar10 = 0xd7;
  *(undefined2 *)(puVar9 + 0x10c) = 0x6e;
  *(undefined2 *)(puVar9 + 0x10e) = 0xd7;
  *(short *)(puVar9 + 0x110) = (short)((uint)(byte)puVar4[0xf0] * 0x8c >> 8) + 0x28;
  *(short *)(puVar9 + 0x112) = (short)((uint)(byte)puVar4[0xf1] * 0x46 >> 8) + 0xb4;
  *(undefined2 *)(puVar9 + 0x114) = 0x6e;
  uVar6 = overlay_2_o2_triangle_gouraud_800f73a4(puVar10,*(undefined4 *)(puVar4 + 8),*(undefined4 *)(DAT_80112dc4 + 8));
  puVar9 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar6;
  local_30 = 0x80;
  local_2f = 0x80;
  local_2e = 0x80;
  local_2d = 0;
  local_2c = 0;
  local_40 = 0x69;
  local_3e = 0x28;
  local_3c = 0x8c;
  local_3a = 0x6e;
  local_38 = 0x69;
  local_36 = 0xb4;
  local_34 = 0x46;
  local_32 = 0x6e;
  uVar6 = overlay_2_o2_polyline4_double_800f711c(&local_40,*(undefined4 *)(puVar9 + 8),*(undefined4 *)(DAT_80112dc4 + 8));
  puVar9 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar6;
  local_40 = 0x69;
  local_3e = 0xb4;
  local_3c = 0x69;
  local_3a = 0x28;
  local_38 = 0x46;
  local_36 = 0x6e;
  local_34 = 0x8c;
  local_32 = 0x6e;
  uVar6 = overlay_2_o2_polyline4_double_800f711c(&local_40,*(undefined4 *)(puVar9 + 8),*(undefined4 *)(DAT_80112dc4 + 8));
  puVar9 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar6;
  local_40 = 0xd7;
  local_3e = 0x28;
  local_3c = 0xfa;
  local_3a = 0x6e;
  local_38 = 0xd7;
  local_36 = 0xb4;
  local_34 = 0xb4;
  local_32 = 0x6e;
  uVar6 = overlay_2_o2_polyline4_double_800f711c(&local_40,*(undefined4 *)(puVar9 + 8),*(undefined4 *)(DAT_80112dc4 + 8));
  puVar9 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar6;
  local_40 = 0xd7;
  local_3e = 0xb4;
  local_3c = 0xd7;
  local_3a = 0x28;
  local_38 = 0xb4;
  local_36 = 0x6e;
  local_34 = 0xfa;
  local_32 = 0x6e;
  uVar6 = overlay_2_o2_polyline4_double_800f711c(&local_40,*(undefined4 *)(puVar9 + 8),*(undefined4 *)(DAT_80112dc4 + 8));
  puVar1 = (undefined4 *)(DAT_80112ddc + 0xfc);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar6;
  switch(*puVar1) {
  case 0:
    if (((byte)DAT_80112ddc[0xf0] < 0x40) && ((byte)DAT_80112ddc[0xf2] < 0x40)) {
      *(undefined4 *)(DAT_80112ddc + 0xfc) = 1;
    }
    break;
  case 1:
    if ((0xc0 < (byte)DAT_80112ddc[0xec]) && (0xc0 < (byte)DAT_80112ddc[0xee])) {
      *(undefined4 *)(DAT_80112ddc + 0xfc) = 2;
    }
    break;
  case 2:
    if (((byte)DAT_80112ddc[0xf1] < 0x40) && ((byte)DAT_80112ddc[0xf3] < 0x40)) {
      *(undefined4 *)(DAT_80112ddc + 0xfc) = 3;
    }
    break;
  case 3:
    if ((0xc0 < (byte)DAT_80112ddc[0xed]) && (0xc0 < (byte)DAT_80112ddc[0xef])) {
      *(undefined4 *)(DAT_80112ddc + 0xfc) = 4;
    }
    break;
  case 4:
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x40) != 0) {
      func_0x8002db4c(0x3c);
      iVar8 = 0;
      puVar9 = (undefined *)(_DAT_800bce60 + 0x2b0);
      do {
        *puVar9 = DAT_80112ddc[iVar8 + 0xf0];
        puVar9[1] = *(undefined *)(iVar8 * 2 + _DAT_800bce60 + 0x62);
        iVar5 = iVar8 + 0xec;
        iVar8 = iVar8 + 1;
        puVar9[2] = DAT_80112ddc[iVar5];
        puVar9 = puVar9 + 4;
      } while (iVar8 < 4);
      *DAT_80112ddc = 0;
      DAT_80112ddc[1] = 0;
      overlay_2_o2_entry_reset_800deca8(2,0);
      overlay_2_o2_entry_enter_800debb8(0,1);
    }
  }
  *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x14) = DAT_80112ddc[0xfc] + 'E';
  return;
}



/* 800da444 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_controller_calibration_tick_800da444(void)

{
  if (*(short *)(DAT_80112ddc + 0xc) == 1) {
    overlay_2_o2_controller_thresholds_800d91fc();
  }
  if (*(short *)(DAT_80112ddc + 0xc) == 3) {
    overlay_2_o2_controller_extrema_800d9994();
  }
  if ((*(short *)(_DAT_800bce60 + 0x156) == 2) ||
     (*(int *)(_DAT_800bce60 + 0x124) != *(int *)(DAT_80112ddc + 0xe8))) {
    *DAT_80112ddc = 1;
    DAT_80112ddc[1] = 0;
  }
  return;
}



/* 800da4f4 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_options_dialog_begin_800da4f4(void)

{
  overlay_2_o2_upload_pack_800ecda8(*(undefined4 *)(DAT_80112dc4 + 0xa0));
  *(undefined *)(DAT_80112ddc + 1) = 1;
  overlay_2_o2_entry_reset_800deca8(2,0xc);
  overlay_2_o2_group_set_800dedf0(0,1);
  overlay_2_o2_group_set_800dedf0(2,0x1000);
  *(undefined *)(DAT_80112ddc + 0x100) = 0;
  *(byte *)(DAT_80112ddc + 0x101) = *(byte *)(_DAT_800bce60 + 0x39a) & 1;
  *(undefined *)(DAT_80112ddc + 0x102) = *(undefined *)(_DAT_800bce60 + 0x398);
  *(undefined *)(DAT_80112ddc + 0x103) = *(undefined *)(_DAT_800bce60 + 0x399);
  *(undefined *)(DAT_80112ddc + 3) = 0;
  overlay_2_o2_flag_800def94(5,*(undefined *)(DAT_80112ddc + 6));
  overlay_2_o2_flag_800def94(6,0);
  overlay_2_o2_fade_set_800dee08(1,1,0,0x1e);
  overlay_2_o2_voice_script_800f7514(&DAT_8010ac60);
  return;
}



/* 800da4fc */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800da4fc(void)

{
  int in_v0;
  
  overlay_2_o2_upload_pack_800ecda8(*(undefined4 *)(in_v0 + 0xa0));
  *(undefined *)(DAT_80112ddc + 1) = 1;
  overlay_2_o2_entry_reset_800deca8(2,0xc);
  overlay_2_o2_group_set_800dedf0(0,1);
  overlay_2_o2_group_set_800dedf0(2,0x1000);
  *(undefined *)(DAT_80112ddc + 0x100) = 0;
  *(byte *)(DAT_80112ddc + 0x101) = *(byte *)(_DAT_800bce60 + 0x39a) & 1;
  *(undefined *)(DAT_80112ddc + 0x102) = *(undefined *)(_DAT_800bce60 + 0x398);
  *(undefined *)(DAT_80112ddc + 0x103) = *(undefined *)(_DAT_800bce60 + 0x399);
  *(undefined *)(DAT_80112ddc + 3) = 0;
  overlay_2_o2_flag_800def94(5,*(undefined *)(DAT_80112ddc + 6));
  overlay_2_o2_flag_800def94(6,0);
  overlay_2_o2_fade_set_800dee08(1,1,0,0x1e);
  overlay_2_o2_voice_script_800f7514(&DAT_8010ac60);
  return;
}



/* 800da5ec */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_dialog_confirm_fade_800da5ec(void)

{
  int iVar1;
  
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    overlay_2_o2_fade_set_800dee08(1,2,0x1e,0x1e);
  }
  iVar1 = overlay_2_o2_fade_state_800dee84(1);
  if (iVar1 == 2) {
    *(undefined *)(DAT_80112ddc + 1) = 2;
  }
  return;
}



/* 800da5f4 */
/* unresolved. Purpose unresolved */


void overlay_2_entry_800da5f4(void)

{
  int iVar1;
  int in_v1;
  
  if (((*(uint *)(in_v1 + 300) & 0x10) != 0) && ((*(uint *)(in_v1 + 0x128) & 0x2f) == 0)) {
    overlay_2_o2_fade_set_800dee08(1,2,0x1e,0x1e);
  }
  iVar1 = overlay_2_o2_fade_state_800dee84(1);
  if (iVar1 == 2) {
    *(undefined *)(DAT_80112ddc + 1) = 2;
  }
  return;
}



/* 800da66c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_options_choice_input_800da66c(void)

{
  char cVar1;
  
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) {
    if (*(byte *)(DAT_80112ddc + 6) < 3) {
      *(byte *)(DAT_80112ddc + 6) = *(byte *)(DAT_80112ddc + 6) + 1;
    }
    else {
      *(undefined *)(DAT_80112ddc + 6) = 0;
    }
    func_0x8002db4c(0x3d);
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
    cVar1 = *(char *)(DAT_80112ddc + 6) + -1;
    if (*(char *)(DAT_80112ddc + 6) == '\0') {
      cVar1 = '\x03';
    }
    *(char *)(DAT_80112ddc + 6) = cVar1;
    func_0x8002db4c(0x3d);
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    *(undefined *)(DAT_80112ddc + 1) = 3;
    *(undefined *)(DAT_80112ddc + 3) = 1;
    func_0x8002db4c(0x3c);
    func_0x8002db4c(0x5b);
  }
  overlay_2_o2_flag_800def94(5,*(undefined *)(DAT_80112ddc + 6));
  overlay_2_o2_flag_800def94(6,0);
  if ((*(uint *)(_DAT_800bce60 + 0x128) & 1) != 0) {
    overlay_2_o2_flag_800def94(6,1);
  }
  if ((*(uint *)(_DAT_800bce60 + 0x128) & 2) != 0) {
    overlay_2_o2_flag_800def94(6,2);
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    *(undefined *)(DAT_80112ddc + 1) = 3;
    *(undefined *)(DAT_80112ddc + 3) = 2;
    func_0x8002db4c(0x3b);
    *(undefined4 *)(_DAT_800bce60 + 300) = 0;
  }
  return;
}



/* 800da674 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800da674(void)

{
  char cVar1;
  int in_v0;
  
  if ((*(uint *)(in_v0 + 0x130) & 2) != 0) {
    if (*(byte *)(DAT_80112ddc + 6) < 3) {
      *(byte *)(DAT_80112ddc + 6) = *(byte *)(DAT_80112ddc + 6) + 1;
    }
    else {
      *(undefined *)(DAT_80112ddc + 6) = 0;
    }
    func_0x8002db4c(0x3d);
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
    cVar1 = *(char *)(DAT_80112ddc + 6) + -1;
    if (*(char *)(DAT_80112ddc + 6) == '\0') {
      cVar1 = '\x03';
    }
    *(char *)(DAT_80112ddc + 6) = cVar1;
    func_0x8002db4c(0x3d);
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    *(undefined *)(DAT_80112ddc + 1) = 3;
    *(undefined *)(DAT_80112ddc + 3) = 1;
    func_0x8002db4c(0x3c);
    func_0x8002db4c(0x5b);
  }
  overlay_2_o2_flag_800def94(5,*(undefined *)(DAT_80112ddc + 6));
  overlay_2_o2_flag_800def94(6,0);
  if ((*(uint *)(_DAT_800bce60 + 0x128) & 1) != 0) {
    overlay_2_o2_flag_800def94(6,1);
  }
  if ((*(uint *)(_DAT_800bce60 + 0x128) & 2) != 0) {
    overlay_2_o2_flag_800def94(6,2);
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    *(undefined *)(DAT_80112ddc + 1) = 3;
    *(undefined *)(DAT_80112ddc + 3) = 2;
    func_0x8002db4c(0x3b);
    *(undefined4 *)(_DAT_800bce60 + 300) = 0;
  }
  return;
}



/* 800da870 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_options_choice_apply_800da870(void)

{
  byte bVar1;
  undefined *puVar2;
  int iVar3;
  
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    overlay_2_o2_fade_set_800dee08(1,0,0,0);
  }
  iVar3 = overlay_2_o2_fade_state_800dee84(1);
  if (iVar3 == 0) {
    if (DAT_80112ddc[3] == '\x01') {
      bVar1 = DAT_80112ddc[6];
      if (bVar1 == 1) {
        DAT_80112ddc[1] = 5;
        overlay_2_o2_entry_reset_800deca8(2,0xe);
        overlay_2_o2_group_set_800dedf0(2,0x4000);
      }
      else if (bVar1 < 2) {
        if (bVar1 == 0) {
          DAT_80112ddc[1] = 4;
          overlay_2_o2_entry_reset_800deca8(2,0xd);
          overlay_2_o2_group_set_800dedf0(2,0x2000);
          func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x130));
          func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x134));
          func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x138));
          func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x13c));
          func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x140));
        }
      }
      else if (bVar1 == 2) {
        DAT_80112ddc[1] = 6;
        overlay_2_o2_entry_reset_800deca8(2,0xf);
        overlay_2_o2_group_set_800dedf0(0,0);
        overlay_2_o2_group_set_800dedf0(2,0x8000);
        puVar2 = DAT_80112ddc;
        iVar3 = _DAT_800bce48;
        *(undefined2 *)(DAT_80112ddc + 0x106) = *(undefined2 *)(_DAT_800bce48 + 8);
        *(undefined2 *)(puVar2 + 0x108) = *(undefined2 *)(iVar3 + 0xc);
      }
      else if (bVar1 == 3) {
        DAT_80112ddc[1] = 7;
      }
    }
    else if (DAT_80112ddc[3] == '\x02') {
      overlay_2_o2_entry_enter_800debb8(0,1);
      *DAT_80112ddc = 0;
      DAT_80112ddc[1] = 0;
    }
  }
  return;
}



/* 800da878 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800da878(void)

{
  byte bVar1;
  undefined *puVar2;
  int iVar3;
  int in_v1;
  
  if (((*(uint *)(in_v1 + 300) & 0x10) != 0) && ((*(uint *)(in_v1 + 0x128) & 0x2f) == 0)) {
    overlay_2_o2_fade_set_800dee08(1,0,0,0);
  }
  iVar3 = overlay_2_o2_fade_state_800dee84(1);
  if (iVar3 == 0) {
    if (DAT_80112ddc[3] == '\x01') {
      bVar1 = DAT_80112ddc[6];
      if (bVar1 == 1) {
        DAT_80112ddc[1] = 5;
        overlay_2_o2_entry_reset_800deca8(2,0xe);
        overlay_2_o2_group_set_800dedf0(2,0x4000);
      }
      else if (bVar1 < 2) {
        if (bVar1 == 0) {
          DAT_80112ddc[1] = 4;
          overlay_2_o2_entry_reset_800deca8(2,0xd);
          overlay_2_o2_group_set_800dedf0(2,0x2000);
          func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x130));
          func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x134));
          func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x138));
          func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x13c));
          func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x140));
        }
      }
      else if (bVar1 == 2) {
        DAT_80112ddc[1] = 6;
        overlay_2_o2_entry_reset_800deca8(2,0xf);
        overlay_2_o2_group_set_800dedf0(0,0);
        overlay_2_o2_group_set_800dedf0(2,0x8000);
        puVar2 = DAT_80112ddc;
        iVar3 = _DAT_800bce48;
        *(undefined2 *)(DAT_80112ddc + 0x106) = *(undefined2 *)(_DAT_800bce48 + 8);
        *(undefined2 *)(puVar2 + 0x108) = *(undefined2 *)(iVar3 + 0xc);
      }
      else if (bVar1 == 3) {
        DAT_80112ddc[1] = 7;
      }
    }
    else if (DAT_80112ddc[3] == '\x02') {
      overlay_2_o2_entry_enter_800debb8(0,1);
      *DAT_80112ddc = 0;
      DAT_80112ddc[1] = 0;
    }
  }
  return;
}



/* 800daa6c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_sound_settings_800daa6c(void)

{
  byte bVar1;
  int iVar2;
  char cVar3;
  byte bVar4;
  byte bVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  byte *pbVar10;
  byte *pbVar11;
  byte *pbVar12;
  undefined4 uVar13;
  
  uVar13 = 1;
  pbVar12 = (byte *)(_DAT_800bce60 + 0x39a);
  pbVar10 = (byte *)(_DAT_800bce60 + 0x398);
  bVar5 = *(byte *)(_DAT_800bce60 + 0x39a);
  pbVar11 = (byte *)(_DAT_800bce60 + 0x399);
  if ((bVar5 & 1) == 0) {
    func_0x8002bd28(0);
    func_0x8002bd5c();
    if (*(char *)(DAT_80112ddc + 0x100) == '\0') {
      uVar9 = 0;
    }
    else {
      uVar9 = 1;
    }
  }
  else {
    uVar9 = 2;
  }
  overlay_2_o2_flag_800def94(6,uVar9);
  if ((bVar5 & 1) == 1) {
    func_0x8002bd28(1);
    func_0x8002bd5c();
    if (*(char *)(DAT_80112ddc + 0x100) == '\0') {
      uVar9 = 0;
    }
    else {
      uVar9 = 1;
    }
  }
  else {
    uVar9 = 2;
  }
  overlay_2_o2_flag_800def94(7,uVar9);
  overlay_2_o2_flag_800def94(0x32,0);
  iVar2 = DAT_80112ddc;
  bVar1 = *pbVar10;
  *(undefined2 *)(DAT_80112ddc + 300) = 0xc2;
  *(undefined *)(iVar2 + 0x134) = 0;
  *(undefined *)(iVar2 + 0x133) = 0;
  *(undefined *)(iVar2 + 0x132) = 0;
  iVar6 = DAT_80112ddc;
  *(short *)(iVar2 + 0x12a) = (short)(((uint)bVar1 * 0xdd) / 0xff) + 0x37;
  *(undefined2 *)(iVar6 + 0x12e) = 2;
  *(undefined2 *)(iVar6 + 0x130) = 0x40;
  *(undefined *)(iVar6 + 0x135) = 0;
  uVar9 = overlay_2_o2_rectangle_flat_800f7180(DAT_80112ddc + 0x12a,*(undefined4 *)(DAT_80112ddc + 8),
                       *(int *)(DAT_80112dc4 + 8) + 8);
  iVar2 = DAT_80112ddc;
  cVar3 = *(char *)(DAT_80112ddc + 0x100);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar9;
  *(undefined2 *)(iVar2 + 0x12a) = 0x38;
  *(undefined2 *)(iVar2 + 300) = 0xc2;
  if (cVar3 == '\x01') {
    *(undefined *)(iVar2 + 0x132) = 0xcf;
    *(undefined *)(DAT_80112ddc + 0x133) = 0x8b;
    *(undefined *)(DAT_80112ddc + 0x134) = 0x17;
    overlay_2_o2_flag_800def94(0x32,1);
  }
  else {
    *(undefined *)(iVar2 + 0x132) = 0xe5;
    *(undefined *)(DAT_80112ddc + 0x133) = 0xe5;
    *(undefined *)(DAT_80112ddc + 0x134) = 0xd5;
  }
  iVar6 = DAT_80112ddc;
  iVar2 = DAT_80112dc4;
  bVar1 = *pbVar10;
  iVar7 = DAT_80112ddc + 0x12a;
  *(undefined2 *)(DAT_80112ddc + 0x130) = 0x40;
  *(short *)(iVar6 + 0x12e) = (short)(((uint)bVar1 * 0xdd) / 0xff);
  uVar9 = overlay_2_o2_rectangle_flat_800f7180(iVar7,*(undefined4 *)(iVar6 + 8),*(int *)(iVar2 + 8) + 8);
  iVar6 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar9;
  bVar1 = *pbVar11;
  *(undefined *)(iVar6 + 0x134) = 0;
  *(undefined *)(iVar6 + 0x133) = 0;
  *(undefined *)(iVar6 + 0x132) = 0;
  iVar7 = DAT_80112ddc;
  iVar8 = DAT_80112ddc + 0x12a;
  *(undefined2 *)(iVar6 + 300) = 0x10c;
  iVar2 = DAT_80112dc4;
  *(short *)(iVar6 + 0x12a) = (short)(((uint)bVar1 * 0xdd) / 0xff) + 0x37;
  *(undefined2 *)(iVar7 + 0x12e) = 2;
  *(undefined2 *)(iVar7 + 0x130) = 0x40;
  uVar9 = overlay_2_o2_rectangle_flat_800f7180(iVar8,*(undefined4 *)(iVar7 + 8),*(int *)(iVar2 + 8) + 8);
  iVar2 = DAT_80112ddc;
  cVar3 = *(char *)(DAT_80112ddc + 0x100);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar9;
  *(undefined2 *)(iVar2 + 0x12a) = 0x38;
  *(undefined2 *)(iVar2 + 300) = 0x10c;
  if (cVar3 == '\x02') {
    *(undefined *)(iVar2 + 0x132) = 0xcf;
    *(undefined *)(DAT_80112ddc + 0x133) = 0x8b;
    *(undefined *)(DAT_80112ddc + 0x134) = 0x17;
    overlay_2_o2_flag_800def94(0x32,2);
  }
  else {
    *(undefined *)(iVar2 + 0x132) = 0xe5;
    *(undefined *)(DAT_80112ddc + 0x133) = 0xe5;
    *(undefined *)(DAT_80112ddc + 0x134) = 0xd5;
  }
  iVar6 = DAT_80112ddc;
  iVar2 = DAT_80112dc4;
  bVar1 = *pbVar11;
  iVar7 = DAT_80112ddc + 0x12a;
  *(undefined2 *)(DAT_80112ddc + 0x130) = 0x40;
  *(short *)(iVar6 + 0x12e) = (short)(((uint)bVar1 * 0xdd) / 0xff);
  uVar9 = overlay_2_o2_rectangle_flat_800f7180(iVar7,*(undefined4 *)(iVar6 + 8),*(int *)(iVar2 + 8) + 8);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar9;
  iVar6 = overlay_2_o2_voice_amplitude_800f77a4();
  iVar2 = DAT_80112ddc;
  *(undefined2 *)(DAT_80112ddc + 0x12a) = 0x32;
  *(undefined2 *)(iVar2 + 300) = 0xbd;
  *(undefined2 *)(iVar2 + 0x130) = 0xc;
  *(undefined *)(iVar2 + 0x132) = 0xcf;
  *(short *)(iVar2 + 0x12e) = (short)((iVar6 * 0xf) / 0x7fff) * 7;
  *(undefined *)(DAT_80112ddc + 0x133) = 0x8b;
  *(undefined *)(DAT_80112ddc + 0x134) = 0x17;
  uVar9 = overlay_2_o2_rectangle_flat_800f7180(DAT_80112ddc + 0x12a,*(undefined4 *)(DAT_80112ddc + 8),
                       *(int *)(DAT_80112dc4 + 8) + 4);
  iVar6 = DAT_80112ddc;
  iVar2 = _DAT_800bce60;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar9;
  if ((*(uint *)(iVar2 + 0x130) & 2) != 0) {
    if (*(byte *)(iVar6 + 0x100) < 2) {
      *(byte *)(iVar6 + 0x100) = *(byte *)(iVar6 + 0x100) + 1;
    }
    else {
      *(undefined *)(iVar6 + 0x100) = 0;
    }
    func_0x8002db4c(0x3d);
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
    cVar3 = *(char *)(DAT_80112ddc + 0x100) + -1;
    if (*(char *)(DAT_80112ddc + 0x100) == '\0') {
      cVar3 = '\x02';
    }
    *(char *)(DAT_80112ddc + 0x100) = cVar3;
    func_0x8002db4c(0x3d);
  }
  overlay_2_o2_flag_800def94(5,0);
  if ((*(uint *)(_DAT_800bce60 + 0x128) & 1) == 0) {
    uVar9 = 2;
    if ((*(uint *)(_DAT_800bce60 + 0x128) & 2) != 0) goto LAB_800dafb4;
  }
  else {
    uVar9 = 1;
LAB_800dafb4:
    overlay_2_o2_flag_800def94(5,uVar9);
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 8) != 0) {
    cVar3 = *(char *)(DAT_80112ddc + 0x100);
    if (cVar3 == '\0') {
      if ((bVar5 & 1) == 0) {
        *pbVar12 = *pbVar12 | 1;
      }
      else {
        *pbVar12 = 0;
      }
      uVar9 = 0x3d;
    }
    else {
      if (cVar3 != '\x01') {
        if (cVar3 == '\x02') {
          bVar1 = *pbVar11;
          bVar4 = bVar1 + 0x10;
          if ((bVar1 < 0xf0) || (bVar4 = 0xff, bVar1 != 0xff)) {
            *pbVar11 = bVar4;
            goto LAB_800db088;
          }
        }
        goto LAB_800db098;
      }
      bVar1 = *pbVar10;
      if (bVar1 < 0xf0) {
        *pbVar10 = bVar1 + 0x10;
      }
      else {
        if (bVar1 == 0xff) goto LAB_800db098;
        *pbVar10 = 0xff;
      }
LAB_800db088:
      uVar9 = 0x2e;
    }
    func_0x8002db4c(uVar9);
  }
LAB_800db098:
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 4) == 0) goto LAB_800db170;
  cVar3 = *(char *)(DAT_80112ddc + 0x100);
  if (cVar3 == '\0') {
    if ((bVar5 & 1) == 0) {
      *pbVar12 = *pbVar12 | 1;
    }
    else {
      *pbVar12 = 0;
    }
    uVar9 = 0x3d;
  }
  else {
    if (cVar3 == '\x01') {
      bVar5 = *pbVar10;
      if (bVar5 < 0x11) {
        if (bVar5 == 0) goto LAB_800db170;
        *pbVar10 = 0;
      }
      else {
        *pbVar10 = bVar5 - 0x10;
      }
    }
    else {
      if (cVar3 != '\x02') goto LAB_800db170;
      bVar5 = *pbVar11;
      if (bVar5 < 0x11) {
        if (bVar5 == 0) goto LAB_800db170;
        *pbVar11 = 0;
      }
      else {
        *pbVar11 = bVar5 - 0x10;
      }
    }
    uVar9 = 0x2e;
  }
  func_0x8002db4c(uVar9);
LAB_800db170:
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    *(byte *)(DAT_80112ddc + 0x101) = *(byte *)(_DAT_800bce60 + 0x39a) & 1;
    *(undefined *)(DAT_80112ddc + 0x102) = *(undefined *)(_DAT_800bce60 + 0x398);
    *(undefined *)(DAT_80112ddc + 0x103) = *(undefined *)(_DAT_800bce60 + 0x399);
    overlay_2_o2_fade_set_800dee08(1,1,0,0x1e);
    *(undefined *)(DAT_80112ddc + 1) = 1;
    overlay_2_o2_group_set_800dedf0(2,0x1000);
    func_0x8002db4c(0x3c);
    overlay_2_o2_flag_800def94(5,*(undefined *)(DAT_80112ddc + 6));
    overlay_2_o2_flag_800def94(6,0);
    uVar13 = func_0x8002db4c(0x5d);
    *(undefined4 *)(DAT_80112dc4 + 0x130) = uVar13;
    uVar13 = func_0x8002db4c(0x5e);
    *(undefined4 *)(DAT_80112dc4 + 0x134) = uVar13;
    uVar13 = func_0x8002db4c(0x5f);
    *(undefined4 *)(DAT_80112dc4 + 0x138) = uVar13;
    uVar13 = func_0x8002db4c(0x60);
    *(undefined4 *)(DAT_80112dc4 + 0x13c) = uVar13;
    uVar9 = func_0x8002db4c(0x61);
    uVar13 = 3;
    *(undefined4 *)(DAT_80112dc4 + 0x140) = uVar9;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    if (*(char *)(DAT_80112ddc + 0x101) == '\x01') {
      bVar5 = *(byte *)(_DAT_800bce60 + 0x39a) | 1;
    }
    else {
      bVar5 = *(byte *)(_DAT_800bce60 + 0x39a) & 0xfe;
    }
    *(byte *)(_DAT_800bce60 + 0x39a) = bVar5;
    *(undefined *)(_DAT_800bce60 + 0x398) = *(undefined *)(DAT_80112ddc + 0x102);
    *(undefined *)(_DAT_800bce60 + 0x399) = *(undefined *)(DAT_80112ddc + 0x103);
    overlay_2_o2_fade_set_800dee08(1,1,0,0x1e);
    *(undefined *)(DAT_80112ddc + 1) = 1;
    overlay_2_o2_group_set_800dedf0(2,0x1000);
    func_0x8002db4c(0x3b);
    overlay_2_o2_flag_800def94(5,*(undefined *)(DAT_80112ddc + 6));
    overlay_2_o2_flag_800def94(6,0);
    uVar13 = func_0x8002db4c(0x5d);
    *(undefined4 *)(DAT_80112dc4 + 0x130) = uVar13;
    uVar13 = func_0x8002db4c(0x5e);
    *(undefined4 *)(DAT_80112dc4 + 0x134) = uVar13;
    uVar13 = func_0x8002db4c(0x5f);
    *(undefined4 *)(DAT_80112dc4 + 0x138) = uVar13;
    uVar13 = func_0x8002db4c(0x60);
    *(undefined4 *)(DAT_80112dc4 + 0x13c) = uVar13;
    uVar9 = func_0x8002db4c(0x61);
    uVar13 = 3;
    *(undefined4 *)(DAT_80112dc4 + 0x140) = uVar9;
  }
  overlay_2_o2_voice_control_800f7524(uVar13,0);
  return;
}



/* 800daa74 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800daa74(void)

{
  byte bVar1;
  int iVar2;
  char cVar3;
  byte bVar4;
  byte bVar5;
  int in_v0;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  byte *pbVar10;
  byte *pbVar11;
  byte *pbVar12;
  undefined4 uVar13;
  
  uVar13 = 1;
  pbVar12 = (byte *)(in_v0 + 0x39a);
  pbVar10 = (byte *)(in_v0 + 0x398);
  bVar5 = *(byte *)(in_v0 + 0x39a);
  pbVar11 = (byte *)(in_v0 + 0x399);
  if ((bVar5 & 1) == 0) {
    func_0x8002bd28(0);
    func_0x8002bd5c();
    if (*(char *)(DAT_80112ddc + 0x100) == '\0') {
      uVar9 = 0;
    }
    else {
      uVar9 = 1;
    }
  }
  else {
    uVar9 = 2;
  }
  overlay_2_o2_flag_800def94(6,uVar9);
  if ((bVar5 & 1) == 1) {
    func_0x8002bd28(1);
    func_0x8002bd5c();
    if (*(char *)(DAT_80112ddc + 0x100) == '\0') {
      uVar9 = 0;
    }
    else {
      uVar9 = 1;
    }
  }
  else {
    uVar9 = 2;
  }
  overlay_2_o2_flag_800def94(7,uVar9);
  overlay_2_o2_flag_800def94(0x32,0);
  iVar2 = DAT_80112ddc;
  bVar1 = *pbVar10;
  *(undefined2 *)(DAT_80112ddc + 300) = 0xc2;
  *(undefined *)(iVar2 + 0x134) = 0;
  *(undefined *)(iVar2 + 0x133) = 0;
  *(undefined *)(iVar2 + 0x132) = 0;
  iVar6 = DAT_80112ddc;
  *(short *)(iVar2 + 0x12a) = (short)(((uint)bVar1 * 0xdd) / 0xff) + 0x37;
  *(undefined2 *)(iVar6 + 0x12e) = 2;
  *(undefined2 *)(iVar6 + 0x130) = 0x40;
  *(undefined *)(iVar6 + 0x135) = 0;
  uVar9 = overlay_2_o2_rectangle_flat_800f7180(DAT_80112ddc + 0x12a,*(undefined4 *)(DAT_80112ddc + 8),
                       *(int *)(DAT_80112dc4 + 8) + 8);
  iVar2 = DAT_80112ddc;
  cVar3 = *(char *)(DAT_80112ddc + 0x100);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar9;
  *(undefined2 *)(iVar2 + 0x12a) = 0x38;
  *(undefined2 *)(iVar2 + 300) = 0xc2;
  if (cVar3 == '\x01') {
    *(undefined *)(iVar2 + 0x132) = 0xcf;
    *(undefined *)(DAT_80112ddc + 0x133) = 0x8b;
    *(undefined *)(DAT_80112ddc + 0x134) = 0x17;
    overlay_2_o2_flag_800def94(0x32,1);
  }
  else {
    *(undefined *)(iVar2 + 0x132) = 0xe5;
    *(undefined *)(DAT_80112ddc + 0x133) = 0xe5;
    *(undefined *)(DAT_80112ddc + 0x134) = 0xd5;
  }
  iVar6 = DAT_80112ddc;
  iVar2 = DAT_80112dc4;
  bVar1 = *pbVar10;
  iVar7 = DAT_80112ddc + 0x12a;
  *(undefined2 *)(DAT_80112ddc + 0x130) = 0x40;
  *(short *)(iVar6 + 0x12e) = (short)(((uint)bVar1 * 0xdd) / 0xff);
  uVar9 = overlay_2_o2_rectangle_flat_800f7180(iVar7,*(undefined4 *)(iVar6 + 8),*(int *)(iVar2 + 8) + 8);
  iVar6 = DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar9;
  bVar1 = *pbVar11;
  *(undefined *)(iVar6 + 0x134) = 0;
  *(undefined *)(iVar6 + 0x133) = 0;
  *(undefined *)(iVar6 + 0x132) = 0;
  iVar7 = DAT_80112ddc;
  iVar8 = DAT_80112ddc + 0x12a;
  *(undefined2 *)(iVar6 + 300) = 0x10c;
  iVar2 = DAT_80112dc4;
  *(short *)(iVar6 + 0x12a) = (short)(((uint)bVar1 * 0xdd) / 0xff) + 0x37;
  *(undefined2 *)(iVar7 + 0x12e) = 2;
  *(undefined2 *)(iVar7 + 0x130) = 0x40;
  uVar9 = overlay_2_o2_rectangle_flat_800f7180(iVar8,*(undefined4 *)(iVar7 + 8),*(int *)(iVar2 + 8) + 8);
  iVar2 = DAT_80112ddc;
  cVar3 = *(char *)(DAT_80112ddc + 0x100);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar9;
  *(undefined2 *)(iVar2 + 0x12a) = 0x38;
  *(undefined2 *)(iVar2 + 300) = 0x10c;
  if (cVar3 == '\x02') {
    *(undefined *)(iVar2 + 0x132) = 0xcf;
    *(undefined *)(DAT_80112ddc + 0x133) = 0x8b;
    *(undefined *)(DAT_80112ddc + 0x134) = 0x17;
    overlay_2_o2_flag_800def94(0x32,2);
  }
  else {
    *(undefined *)(iVar2 + 0x132) = 0xe5;
    *(undefined *)(DAT_80112ddc + 0x133) = 0xe5;
    *(undefined *)(DAT_80112ddc + 0x134) = 0xd5;
  }
  iVar6 = DAT_80112ddc;
  iVar2 = DAT_80112dc4;
  bVar1 = *pbVar11;
  iVar7 = DAT_80112ddc + 0x12a;
  *(undefined2 *)(DAT_80112ddc + 0x130) = 0x40;
  *(short *)(iVar6 + 0x12e) = (short)(((uint)bVar1 * 0xdd) / 0xff);
  uVar9 = overlay_2_o2_rectangle_flat_800f7180(iVar7,*(undefined4 *)(iVar6 + 8),*(int *)(iVar2 + 8) + 8);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar9;
  iVar6 = overlay_2_o2_voice_amplitude_800f77a4();
  iVar2 = DAT_80112ddc;
  *(undefined2 *)(DAT_80112ddc + 0x12a) = 0x32;
  *(undefined2 *)(iVar2 + 300) = 0xbd;
  *(undefined2 *)(iVar2 + 0x130) = 0xc;
  *(undefined *)(iVar2 + 0x132) = 0xcf;
  *(short *)(iVar2 + 0x12e) = (short)((iVar6 * 0xf) / 0x7fff) * 7;
  *(undefined *)(DAT_80112ddc + 0x133) = 0x8b;
  *(undefined *)(DAT_80112ddc + 0x134) = 0x17;
  uVar9 = overlay_2_o2_rectangle_flat_800f7180(DAT_80112ddc + 0x12a,*(undefined4 *)(DAT_80112ddc + 8),
                       *(int *)(DAT_80112dc4 + 8) + 4);
  iVar6 = DAT_80112ddc;
  iVar2 = _DAT_800bce60;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar9;
  if ((*(uint *)(iVar2 + 0x130) & 2) != 0) {
    if (*(byte *)(iVar6 + 0x100) < 2) {
      *(byte *)(iVar6 + 0x100) = *(byte *)(iVar6 + 0x100) + 1;
    }
    else {
      *(undefined *)(iVar6 + 0x100) = 0;
    }
    func_0x8002db4c(0x3d);
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
    cVar3 = *(char *)(DAT_80112ddc + 0x100) + -1;
    if (*(char *)(DAT_80112ddc + 0x100) == '\0') {
      cVar3 = '\x02';
    }
    *(char *)(DAT_80112ddc + 0x100) = cVar3;
    func_0x8002db4c(0x3d);
  }
  overlay_2_o2_flag_800def94(5,0);
  if ((*(uint *)(_DAT_800bce60 + 0x128) & 1) == 0) {
    uVar9 = 2;
    if ((*(uint *)(_DAT_800bce60 + 0x128) & 2) != 0) goto LAB_800dafb4;
  }
  else {
    uVar9 = 1;
LAB_800dafb4:
    overlay_2_o2_flag_800def94(5,uVar9);
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 8) != 0) {
    cVar3 = *(char *)(DAT_80112ddc + 0x100);
    if (cVar3 == '\0') {
      if ((bVar5 & 1) == 0) {
        *pbVar12 = *pbVar12 | 1;
      }
      else {
        *pbVar12 = 0;
      }
      uVar9 = 0x3d;
    }
    else {
      if (cVar3 != '\x01') {
        if (cVar3 == '\x02') {
          bVar1 = *pbVar11;
          bVar4 = bVar1 + 0x10;
          if ((bVar1 < 0xf0) || (bVar4 = 0xff, bVar1 != 0xff)) {
            *pbVar11 = bVar4;
            goto LAB_800db088;
          }
        }
        goto LAB_800db098;
      }
      bVar1 = *pbVar10;
      if (bVar1 < 0xf0) {
        *pbVar10 = bVar1 + 0x10;
      }
      else {
        if (bVar1 == 0xff) goto LAB_800db098;
        *pbVar10 = 0xff;
      }
LAB_800db088:
      uVar9 = 0x2e;
    }
    func_0x8002db4c(uVar9);
  }
LAB_800db098:
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 4) == 0) goto LAB_800db170;
  cVar3 = *(char *)(DAT_80112ddc + 0x100);
  if (cVar3 == '\0') {
    if ((bVar5 & 1) == 0) {
      *pbVar12 = *pbVar12 | 1;
    }
    else {
      *pbVar12 = 0;
    }
    uVar9 = 0x3d;
  }
  else {
    if (cVar3 == '\x01') {
      bVar5 = *pbVar10;
      if (bVar5 < 0x11) {
        if (bVar5 == 0) goto LAB_800db170;
        *pbVar10 = 0;
      }
      else {
        *pbVar10 = bVar5 - 0x10;
      }
    }
    else {
      if (cVar3 != '\x02') goto LAB_800db170;
      bVar5 = *pbVar11;
      if (bVar5 < 0x11) {
        if (bVar5 == 0) goto LAB_800db170;
        *pbVar11 = 0;
      }
      else {
        *pbVar11 = bVar5 - 0x10;
      }
    }
    uVar9 = 0x2e;
  }
  func_0x8002db4c(uVar9);
LAB_800db170:
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    *(byte *)(DAT_80112ddc + 0x101) = *(byte *)(_DAT_800bce60 + 0x39a) & 1;
    *(undefined *)(DAT_80112ddc + 0x102) = *(undefined *)(_DAT_800bce60 + 0x398);
    *(undefined *)(DAT_80112ddc + 0x103) = *(undefined *)(_DAT_800bce60 + 0x399);
    overlay_2_o2_fade_set_800dee08(1,1,0,0x1e);
    *(undefined *)(DAT_80112ddc + 1) = 1;
    overlay_2_o2_group_set_800dedf0(2,0x1000);
    func_0x8002db4c(0x3c);
    overlay_2_o2_flag_800def94(5,*(undefined *)(DAT_80112ddc + 6));
    overlay_2_o2_flag_800def94(6,0);
    uVar13 = func_0x8002db4c(0x5d);
    *(undefined4 *)(DAT_80112dc4 + 0x130) = uVar13;
    uVar13 = func_0x8002db4c(0x5e);
    *(undefined4 *)(DAT_80112dc4 + 0x134) = uVar13;
    uVar13 = func_0x8002db4c(0x5f);
    *(undefined4 *)(DAT_80112dc4 + 0x138) = uVar13;
    uVar13 = func_0x8002db4c(0x60);
    *(undefined4 *)(DAT_80112dc4 + 0x13c) = uVar13;
    uVar9 = func_0x8002db4c(0x61);
    uVar13 = 3;
    *(undefined4 *)(DAT_80112dc4 + 0x140) = uVar9;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    if (*(char *)(DAT_80112ddc + 0x101) == '\x01') {
      bVar5 = *(byte *)(_DAT_800bce60 + 0x39a) | 1;
    }
    else {
      bVar5 = *(byte *)(_DAT_800bce60 + 0x39a) & 0xfe;
    }
    *(byte *)(_DAT_800bce60 + 0x39a) = bVar5;
    *(undefined *)(_DAT_800bce60 + 0x398) = *(undefined *)(DAT_80112ddc + 0x102);
    *(undefined *)(_DAT_800bce60 + 0x399) = *(undefined *)(DAT_80112ddc + 0x103);
    overlay_2_o2_fade_set_800dee08(1,1,0,0x1e);
    *(undefined *)(DAT_80112ddc + 1) = 1;
    overlay_2_o2_group_set_800dedf0(2,0x1000);
    func_0x8002db4c(0x3b);
    overlay_2_o2_flag_800def94(5,*(undefined *)(DAT_80112ddc + 6));
    overlay_2_o2_flag_800def94(6,0);
    uVar13 = func_0x8002db4c(0x5d);
    *(undefined4 *)(DAT_80112dc4 + 0x130) = uVar13;
    uVar13 = func_0x8002db4c(0x5e);
    *(undefined4 *)(DAT_80112dc4 + 0x134) = uVar13;
    uVar13 = func_0x8002db4c(0x5f);
    *(undefined4 *)(DAT_80112dc4 + 0x138) = uVar13;
    uVar13 = func_0x8002db4c(0x60);
    *(undefined4 *)(DAT_80112dc4 + 0x13c) = uVar13;
    uVar9 = func_0x8002db4c(0x61);
    uVar13 = 3;
    *(undefined4 *)(DAT_80112dc4 + 0x140) = uVar9;
  }
  overlay_2_o2_voice_control_800f7524(uVar13,0);
  return;
}



/* 800db3f8 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_alignment_test_800db3f8(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  if ((*(uint *)(_DAT_800bce60 + 300) & 0x30) != 0) {
    overlay_2_o2_fade_set_800dee08(1,1,0,0x1e);
    *(undefined *)(DAT_80112ddc + 1) = 1;
    overlay_2_o2_group_set_800dedf0(2,0x1000);
    func_0x8002db4c(0x3b);
  }
  *(undefined *)(DAT_80112ddc + 0x11d) = 0;
  iVar1 = DAT_80112ddc;
  *(undefined2 *)(DAT_80112ddc + 0x10a) = 0x3c;
  *(undefined2 *)(iVar1 + 0x112) = 0x3c;
  *(undefined *)(iVar1 + 0x11a) = 0;
  iVar2 = DAT_80112ddc;
  *(undefined2 *)(iVar1 + 0x10c) = 0x98;
  *(undefined2 *)(iVar1 + 0x10e) = 0x41;
  *(undefined2 *)(iVar1 + 0x110) = 0x98;
  *(undefined2 *)(iVar1 + 0x114) = 0x140;
  *(undefined2 *)(iVar1 + 0x116) = 0x41;
  *(undefined2 *)(iVar1 + 0x118) = 0x140;
  *(undefined *)(iVar2 + 0x11b) = 0;
  *(undefined *)(DAT_80112ddc + 0x11c) = 0;
  *(undefined *)(DAT_80112ddc + 0x11e) = 0;
  *(undefined *)(DAT_80112ddc + 0x11f) = 0;
  *(undefined *)(DAT_80112ddc + 0x120) = 0;
  *(undefined *)(DAT_80112ddc + 0x122) = 0xff;
  *(undefined *)(DAT_80112ddc + 0x123) = 0;
  *(undefined *)(DAT_80112ddc + 0x124) = 0;
  *(undefined *)(DAT_80112ddc + 0x126) = 0xff;
  *(undefined *)(DAT_80112ddc + 0x127) = 0;
  *(undefined *)(DAT_80112ddc + 0x128) = 0;
  uVar3 = overlay_2_o2_poly_g4_800f7244(DAT_80112ddc + 0x10a,*(undefined4 *)(DAT_80112ddc + 8),
                       *(int *)(DAT_80112dc4 + 8) + 4);
  iVar1 = DAT_80112ddc;
  *(undefined *)(DAT_80112ddc + 0x122) = 0;
  iVar2 = DAT_80112ddc;
  *(undefined4 *)(iVar1 + 8) = uVar3;
  *(undefined2 *)(iVar1 + 0x10a) = 0x48;
  *(undefined2 *)(iVar1 + 0x10c) = 0x98;
  *(undefined2 *)(iVar1 + 0x10e) = 0x4d;
  *(undefined2 *)(iVar1 + 0x110) = 0x98;
  *(undefined2 *)(iVar1 + 0x112) = 0x48;
  *(undefined2 *)(iVar1 + 0x114) = 0x140;
  *(undefined2 *)(iVar1 + 0x116) = 0x4d;
  *(undefined2 *)(iVar1 + 0x118) = 0x140;
  *(undefined *)(iVar2 + 0x123) = 0xff;
  *(undefined *)(DAT_80112ddc + 0x124) = 0;
  *(undefined *)(DAT_80112ddc + 0x126) = 0;
  *(undefined *)(DAT_80112ddc + 0x127) = 0xff;
  *(undefined *)(DAT_80112ddc + 0x128) = 0;
  uVar3 = overlay_2_o2_poly_g4_800f7244(DAT_80112ddc + 0x10a,*(undefined4 *)(DAT_80112ddc + 8),
                       *(int *)(DAT_80112dc4 + 8) + 4);
  iVar1 = DAT_80112ddc;
  *(undefined *)(DAT_80112ddc + 0x122) = 0;
  iVar2 = DAT_80112ddc;
  *(undefined4 *)(iVar1 + 8) = uVar3;
  *(undefined2 *)(iVar1 + 0x10a) = 0x53;
  *(undefined2 *)(iVar1 + 0x10c) = 0x98;
  *(undefined2 *)(iVar1 + 0x10e) = 0x58;
  *(undefined2 *)(iVar1 + 0x110) = 0x98;
  *(undefined2 *)(iVar1 + 0x112) = 0x53;
  *(undefined2 *)(iVar1 + 0x114) = 0x140;
  *(undefined2 *)(iVar1 + 0x116) = 0x58;
  *(undefined2 *)(iVar1 + 0x118) = 0x140;
  *(undefined *)(iVar2 + 0x123) = 0;
  *(undefined *)(DAT_80112ddc + 0x124) = 0xff;
  *(undefined *)(DAT_80112ddc + 0x126) = 0;
  *(undefined *)(DAT_80112ddc + 0x127) = 0;
  *(undefined *)(DAT_80112ddc + 0x128) = 0xff;
  uVar3 = overlay_2_o2_poly_g4_800f7244(DAT_80112ddc + 0x10a,*(undefined4 *)(DAT_80112ddc + 8),
                       *(int *)(DAT_80112dc4 + 8) + 4);
  iVar1 = DAT_80112ddc;
  *(undefined *)(DAT_80112ddc + 0x122) = 0xff;
  iVar2 = DAT_80112ddc;
  *(undefined4 *)(iVar1 + 8) = uVar3;
  *(undefined2 *)(iVar1 + 0x10a) = 99;
  *(undefined2 *)(iVar1 + 0x10c) = 0x98;
  *(undefined2 *)(iVar1 + 0x10e) = 0x68;
  *(undefined2 *)(iVar1 + 0x110) = 0x98;
  *(undefined2 *)(iVar1 + 0x112) = 99;
  *(undefined2 *)(iVar1 + 0x114) = 0x140;
  *(undefined2 *)(iVar1 + 0x116) = 0x68;
  *(undefined2 *)(iVar1 + 0x118) = 0x140;
  *(undefined *)(iVar2 + 0x123) = 0xff;
  *(undefined *)(DAT_80112ddc + 0x124) = 0xff;
  *(undefined *)(DAT_80112ddc + 0x126) = 0xff;
  *(undefined *)(DAT_80112ddc + 0x127) = 0xff;
  *(undefined *)(DAT_80112ddc + 0x128) = 0xff;
  uVar3 = overlay_2_o2_poly_g4_800f7244(DAT_80112ddc + 0x10a,*(undefined4 *)(DAT_80112ddc + 8),
                       *(int *)(DAT_80112dc4 + 8) + 4);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar3;
  return;
}



/* 800db400 */
/* unresolved. Purpose unresolved */


void overlay_2_entry_800db400(void)

{
  int iVar1;
  int iVar2;
  int in_v0;
  undefined4 uVar3;
  
  if ((*(uint *)(in_v0 + 300) & 0x30) != 0) {
    overlay_2_o2_fade_set_800dee08(1,1,0,0x1e);
    *(undefined *)(DAT_80112ddc + 1) = 1;
    overlay_2_o2_group_set_800dedf0(2,0x1000);
    func_0x8002db4c(0x3b);
  }
  *(undefined *)(DAT_80112ddc + 0x11d) = 0;
  iVar1 = DAT_80112ddc;
  *(undefined2 *)(DAT_80112ddc + 0x10a) = 0x3c;
  *(undefined2 *)(iVar1 + 0x112) = 0x3c;
  *(undefined *)(iVar1 + 0x11a) = 0;
  iVar2 = DAT_80112ddc;
  *(undefined2 *)(iVar1 + 0x10c) = 0x98;
  *(undefined2 *)(iVar1 + 0x10e) = 0x41;
  *(undefined2 *)(iVar1 + 0x110) = 0x98;
  *(undefined2 *)(iVar1 + 0x114) = 0x140;
  *(undefined2 *)(iVar1 + 0x116) = 0x41;
  *(undefined2 *)(iVar1 + 0x118) = 0x140;
  *(undefined *)(iVar2 + 0x11b) = 0;
  *(undefined *)(DAT_80112ddc + 0x11c) = 0;
  *(undefined *)(DAT_80112ddc + 0x11e) = 0;
  *(undefined *)(DAT_80112ddc + 0x11f) = 0;
  *(undefined *)(DAT_80112ddc + 0x120) = 0;
  *(undefined *)(DAT_80112ddc + 0x122) = 0xff;
  *(undefined *)(DAT_80112ddc + 0x123) = 0;
  *(undefined *)(DAT_80112ddc + 0x124) = 0;
  *(undefined *)(DAT_80112ddc + 0x126) = 0xff;
  *(undefined *)(DAT_80112ddc + 0x127) = 0;
  *(undefined *)(DAT_80112ddc + 0x128) = 0;
  uVar3 = overlay_2_o2_poly_g4_800f7244(DAT_80112ddc + 0x10a,*(undefined4 *)(DAT_80112ddc + 8),
                       *(int *)(DAT_80112dc4 + 8) + 4);
  iVar1 = DAT_80112ddc;
  *(undefined *)(DAT_80112ddc + 0x122) = 0;
  iVar2 = DAT_80112ddc;
  *(undefined4 *)(iVar1 + 8) = uVar3;
  *(undefined2 *)(iVar1 + 0x10a) = 0x48;
  *(undefined2 *)(iVar1 + 0x10c) = 0x98;
  *(undefined2 *)(iVar1 + 0x10e) = 0x4d;
  *(undefined2 *)(iVar1 + 0x110) = 0x98;
  *(undefined2 *)(iVar1 + 0x112) = 0x48;
  *(undefined2 *)(iVar1 + 0x114) = 0x140;
  *(undefined2 *)(iVar1 + 0x116) = 0x4d;
  *(undefined2 *)(iVar1 + 0x118) = 0x140;
  *(undefined *)(iVar2 + 0x123) = 0xff;
  *(undefined *)(DAT_80112ddc + 0x124) = 0;
  *(undefined *)(DAT_80112ddc + 0x126) = 0;
  *(undefined *)(DAT_80112ddc + 0x127) = 0xff;
  *(undefined *)(DAT_80112ddc + 0x128) = 0;
  uVar3 = overlay_2_o2_poly_g4_800f7244(DAT_80112ddc + 0x10a,*(undefined4 *)(DAT_80112ddc + 8),
                       *(int *)(DAT_80112dc4 + 8) + 4);
  iVar1 = DAT_80112ddc;
  *(undefined *)(DAT_80112ddc + 0x122) = 0;
  iVar2 = DAT_80112ddc;
  *(undefined4 *)(iVar1 + 8) = uVar3;
  *(undefined2 *)(iVar1 + 0x10a) = 0x53;
  *(undefined2 *)(iVar1 + 0x10c) = 0x98;
  *(undefined2 *)(iVar1 + 0x10e) = 0x58;
  *(undefined2 *)(iVar1 + 0x110) = 0x98;
  *(undefined2 *)(iVar1 + 0x112) = 0x53;
  *(undefined2 *)(iVar1 + 0x114) = 0x140;
  *(undefined2 *)(iVar1 + 0x116) = 0x58;
  *(undefined2 *)(iVar1 + 0x118) = 0x140;
  *(undefined *)(iVar2 + 0x123) = 0;
  *(undefined *)(DAT_80112ddc + 0x124) = 0xff;
  *(undefined *)(DAT_80112ddc + 0x126) = 0;
  *(undefined *)(DAT_80112ddc + 0x127) = 0;
  *(undefined *)(DAT_80112ddc + 0x128) = 0xff;
  uVar3 = overlay_2_o2_poly_g4_800f7244(DAT_80112ddc + 0x10a,*(undefined4 *)(DAT_80112ddc + 8),
                       *(int *)(DAT_80112dc4 + 8) + 4);
  iVar1 = DAT_80112ddc;
  *(undefined *)(DAT_80112ddc + 0x122) = 0xff;
  iVar2 = DAT_80112ddc;
  *(undefined4 *)(iVar1 + 8) = uVar3;
  *(undefined2 *)(iVar1 + 0x10a) = 99;
  *(undefined2 *)(iVar1 + 0x10c) = 0x98;
  *(undefined2 *)(iVar1 + 0x10e) = 0x68;
  *(undefined2 *)(iVar1 + 0x110) = 0x98;
  *(undefined2 *)(iVar1 + 0x112) = 99;
  *(undefined2 *)(iVar1 + 0x114) = 0x140;
  *(undefined2 *)(iVar1 + 0x116) = 0x68;
  *(undefined2 *)(iVar1 + 0x118) = 0x140;
  *(undefined *)(iVar2 + 0x123) = 0xff;
  *(undefined *)(DAT_80112ddc + 0x124) = 0xff;
  *(undefined *)(DAT_80112ddc + 0x126) = 0xff;
  *(undefined *)(DAT_80112ddc + 0x127) = 0xff;
  *(undefined *)(DAT_80112ddc + 0x128) = 0xff;
  uVar3 = overlay_2_o2_poly_g4_800f7244(DAT_80112ddc + 0x10a,*(undefined4 *)(DAT_80112ddc + 8),
                       *(int *)(DAT_80112dc4 + 8) + 4);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar3;
  return;
}



/* 800db714 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_screen_adjust_input_800db714(void)

{
  bool bVar1;
  bool bVar2;
  uint *puVar3;
  int iVar4;
  undefined4 uVar5;
  
  bVar1 = false;
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 8) == 0) || (0xb < (int)_DAT_800bce48[2])) {
    overlay_2_o2_flag_800def94(7,0);
  }
  else {
    _DAT_800bce48[2] = _DAT_800bce48[2] + 1;
    overlay_2_o2_flag_800def94(7,1);
    func_0x8002db4c(0x2e);
    bVar1 = true;
  }
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 4) == 0) || ((int)_DAT_800bce48[2] < -0xb)) {
    overlay_2_o2_flag_800def94(9,0);
  }
  else {
    _DAT_800bce48[2] = _DAT_800bce48[2] - 1;
    overlay_2_o2_flag_800def94(9,1);
    bVar2 = !bVar1;
    bVar1 = true;
    if (bVar2) {
      func_0x8002db4c(0x2e);
      bVar1 = true;
    }
  }
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 2) == 0) || (7 < (int)_DAT_800bce48[3])) {
    overlay_2_o2_flag_800def94(8,0);
  }
  else {
    _DAT_800bce48[3] = _DAT_800bce48[3] + 1;
    overlay_2_o2_flag_800def94(8,1);
    bVar2 = !bVar1;
    bVar1 = true;
    if (bVar2) {
      func_0x8002db4c(0x2e);
      bVar1 = true;
    }
  }
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 1) == 0) || ((int)_DAT_800bce48[3] < 1)) {
    overlay_2_o2_flag_800def94(6,0);
  }
  else {
    _DAT_800bce48[3] = _DAT_800bce48[3] - 1;
    overlay_2_o2_flag_800def94(6,1);
    if (!bVar1) {
      func_0x8002db4c(0x2e);
    }
  }
  iVar4 = func_0x800a8ef0();
  if (iVar4 != 0) {
    *_DAT_800bce48 = *_DAT_800bce48 | 2;
  }
  iVar4 = DAT_80112ddc;
  puVar3 = _DAT_800bce48;
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) ||
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) != 0)) {
    if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
       ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
      _DAT_800bce48[2] = (int)*(short *)(DAT_80112ddc + 0x106);
      puVar3[3] = (int)*(short *)(iVar4 + 0x108);
      overlay_2_o2_fade_set_800dee08(1,1,0,0x1e);
      *(undefined *)(DAT_80112ddc + 1) = 1;
      overlay_2_o2_group_set_800dedf0(0,3);
      overlay_2_o2_group_set_800dedf0(2,0x1000);
      *_DAT_800bce48 = *_DAT_800bce48 | 2;
      func_0x8002db4c(0x3b);
      *(undefined4 *)(_DAT_800bce60 + 300) = 0;
      return;
    }
    if ((*(uint *)(_DAT_800bce60 + 0x124) & 0x10) != 0) {
      if (0x80 < *(short *)(_DAT_800bce60 + 0x68)) {
        _DAT_800bce48[2] = 0xfffffffe;
        puVar3[3] = 0;
      }
      if ((*(uint *)(_DAT_800bce60 + 0x124) & 0x10) != 0) {
        return;
      }
    }
    puVar3 = _DAT_800bce48;
    uVar5 = 0x30;
    if ((*(ushort *)(_DAT_800bce60 + 0x60) & 0x1000) == 0) {
      return;
    }
    _DAT_800bce48[2] = 0xfffffffe;
    puVar3[3] = 0;
  }
  else {
    overlay_2_o2_fade_set_800dee08(1,1,0,0x1e);
    *(undefined *)(DAT_80112ddc + 1) = 1;
    overlay_2_o2_group_set_800dedf0(0,3);
    overlay_2_o2_group_set_800dedf0(2,0x1000);
    uVar5 = 0x3c;
    *_DAT_800bce48 = *_DAT_800bce48 | 2;
  }
  func_0x8002db4c(uVar5);
  return;
}



/* 800db71c */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800db71c(void)

{
  bool bVar1;
  bool bVar2;
  uint *puVar3;
  int in_v0;
  int iVar4;
  undefined4 uVar5;
  
  bVar1 = false;
  if (((*(uint *)(in_v0 + 0x130) & 8) == 0) || (0xb < (int)_DAT_800bce48[2])) {
    overlay_2_o2_flag_800def94(7,0);
  }
  else {
    _DAT_800bce48[2] = _DAT_800bce48[2] + 1;
    overlay_2_o2_flag_800def94(7,1);
    func_0x8002db4c(0x2e);
    bVar1 = true;
  }
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 4) == 0) || ((int)_DAT_800bce48[2] < -0xb)) {
    overlay_2_o2_flag_800def94(9,0);
  }
  else {
    _DAT_800bce48[2] = _DAT_800bce48[2] - 1;
    overlay_2_o2_flag_800def94(9,1);
    bVar2 = !bVar1;
    bVar1 = true;
    if (bVar2) {
      func_0x8002db4c(0x2e);
      bVar1 = true;
    }
  }
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 2) == 0) || (7 < (int)_DAT_800bce48[3])) {
    overlay_2_o2_flag_800def94(8,0);
  }
  else {
    _DAT_800bce48[3] = _DAT_800bce48[3] + 1;
    overlay_2_o2_flag_800def94(8,1);
    bVar2 = !bVar1;
    bVar1 = true;
    if (bVar2) {
      func_0x8002db4c(0x2e);
      bVar1 = true;
    }
  }
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 1) == 0) || ((int)_DAT_800bce48[3] < 1)) {
    overlay_2_o2_flag_800def94(6,0);
  }
  else {
    _DAT_800bce48[3] = _DAT_800bce48[3] - 1;
    overlay_2_o2_flag_800def94(6,1);
    if (!bVar1) {
      func_0x8002db4c(0x2e);
    }
  }
  iVar4 = func_0x800a8ef0();
  if (iVar4 != 0) {
    *_DAT_800bce48 = *_DAT_800bce48 | 2;
  }
  iVar4 = DAT_80112ddc;
  puVar3 = _DAT_800bce48;
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) ||
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) != 0)) {
    if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
       ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
      _DAT_800bce48[2] = (int)*(short *)(DAT_80112ddc + 0x106);
      puVar3[3] = (int)*(short *)(iVar4 + 0x108);
      overlay_2_o2_fade_set_800dee08(1,1,0,0x1e);
      *(undefined *)(DAT_80112ddc + 1) = 1;
      overlay_2_o2_group_set_800dedf0(0,3);
      overlay_2_o2_group_set_800dedf0(2,0x1000);
      *_DAT_800bce48 = *_DAT_800bce48 | 2;
      func_0x8002db4c(0x3b);
      *(undefined4 *)(_DAT_800bce60 + 300) = 0;
      return;
    }
    if ((*(uint *)(_DAT_800bce60 + 0x124) & 0x10) != 0) {
      if (0x80 < *(short *)(_DAT_800bce60 + 0x68)) {
        _DAT_800bce48[2] = 0xfffffffe;
        puVar3[3] = 0;
      }
      if ((*(uint *)(_DAT_800bce60 + 0x124) & 0x10) != 0) {
        return;
      }
    }
    puVar3 = _DAT_800bce48;
    uVar5 = 0x30;
    if ((*(ushort *)(_DAT_800bce60 + 0x60) & 0x1000) == 0) {
      return;
    }
    _DAT_800bce48[2] = 0xfffffffe;
    puVar3[3] = 0;
  }
  else {
    overlay_2_o2_fade_set_800dee08(1,1,0,0x1e);
    *(undefined *)(DAT_80112ddc + 1) = 1;
    overlay_2_o2_group_set_800dedf0(0,3);
    overlay_2_o2_group_set_800dedf0(2,0x1000);
    uVar5 = 0x3c;
    *_DAT_800bce48 = *_DAT_800bce48 | 2;
  }
  func_0x8002db4c(uVar5);
  return;
}



/* 800dbaec */
/* upstream candidate. visible returns 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_settings_menu_begin_800dbaec(undefined *param_1)

{
  undefined uVar1;
  char cVar2;
  int iVar3;
  
  if (*(char *)(_DAT_800bce60 + 0x39c) == '\x01') {
    *param_1 = 0;
  }
  else {
    *param_1 = 1;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x120) & 1) == 0) {
    uVar1 = 2;
LAB_800dbb50:
    param_1[1] = uVar1;
  }
  else {
    uVar1 = 1;
    if ((*(uint *)(_DAT_800bce60 + 0x120) & 2) == 0) goto LAB_800dbb50;
    param_1[1] = 0;
  }
  if (*(char *)(_DAT_800bce60 + 0x95a) == '\0') {
    param_1[2] = 0;
  }
  else if (*(char *)(_DAT_800bce60 + 0x95a) == '\x01') {
    param_1[2] = 1;
  }
  param_1[3] = 0;
  overlay_2_o2_entry_reset_800deca8(2,0x10);
  overlay_2_o2_group_set_800dedf0(2,0x10000);
  cVar2 = param_1[3];
  if (cVar2 == '\0') {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x32) = *param_1;
  }
  else {
    if (cVar2 == '\x01') {
      iVar3 = *(int *)(DAT_80112dc0 + 0x5c);
      cVar2 = param_1[1] + '\x02';
    }
    else {
      if (cVar2 != '\x02') goto LAB_800dbc10;
      iVar3 = *(int *)(DAT_80112dc0 + 0x5c);
      cVar2 = param_1[2] + '\x05';
    }
    *(char *)(iVar3 + 0x32) = cVar2;
  }
LAB_800dbc10:
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 0;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x34) = *param_1;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x35) = param_1[1];
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x36) = param_1[2];
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x37) = param_1[3];
  return 1;
}



/* 800dbaf4 */
/* unresolved. visible returns 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_entry_800dbaf4(undefined *param_1)

{
  undefined uVar1;
  char cVar2;
  int in_v0;
  int iVar3;
  
  if (*(char *)(in_v0 + 0x39c) == '\x01') {
    *param_1 = 0;
  }
  else {
    *param_1 = 1;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x120) & 1) == 0) {
    uVar1 = 2;
LAB_800dbb50:
    param_1[1] = uVar1;
  }
  else {
    uVar1 = 1;
    if ((*(uint *)(_DAT_800bce60 + 0x120) & 2) == 0) goto LAB_800dbb50;
    param_1[1] = 0;
  }
  if (*(char *)(_DAT_800bce60 + 0x95a) == '\0') {
    param_1[2] = 0;
  }
  else if (*(char *)(_DAT_800bce60 + 0x95a) == '\x01') {
    param_1[2] = 1;
  }
  param_1[3] = 0;
  overlay_2_o2_entry_reset_800deca8(2,0x10);
  overlay_2_o2_group_set_800dedf0(2,0x10000);
  cVar2 = param_1[3];
  if (cVar2 == '\0') {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x32) = *param_1;
  }
  else {
    if (cVar2 == '\x01') {
      iVar3 = *(int *)(DAT_80112dc0 + 0x5c);
      cVar2 = param_1[1] + '\x02';
    }
    else {
      if (cVar2 != '\x02') goto LAB_800dbc10;
      iVar3 = *(int *)(DAT_80112dc0 + 0x5c);
      cVar2 = param_1[2] + '\x05';
    }
    *(char *)(iVar3 + 0x32) = cVar2;
  }
LAB_800dbc10:
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 0;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x34) = *param_1;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x35) = param_1[1];
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x36) = param_1[2];
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x37) = param_1[3];
  return 1;
}



/* 800dbc94 */
/* upstream candidate. visible returns 1, 2, 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_settings_menu_input_800dbc94(byte *param_1)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  
  uVar4 = *(uint *)(_DAT_800bce60 + 0x130);
  if ((uVar4 & 0xf) != 0) {
    func_0x8002db4c(0x3d);
    if ((uVar4 & 2) != 0) {
      param_1[3] = (char)(param_1[3] + 1) + (char)((param_1[3] + 1) / 3) * -3;
    }
    if ((uVar4 & 1) != 0) {
      param_1[3] = (char)(param_1[3] + 2) + (char)((param_1[3] + 2) / 3) * -3;
    }
    if ((uVar4 & 0xc) != 0) {
      bVar1 = param_1[3];
      if (bVar1 == 1) {
        if ((uVar4 & 8) == 0) {
          uVar4 = param_1[1] + 2;
        }
        else {
          uVar4 = param_1[1] + 1;
        }
        param_1[1] = (char)uVar4 + (char)(uVar4 / 3) * -3;
      }
      else if (bVar1 < 2) {
        if (bVar1 == 0) {
          *param_1 = *param_1 ^ 1;
        }
      }
      else if (bVar1 == 2) {
        param_1[2] = param_1[2] == 0;
      }
    }
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    func_0x8002db4c(0x3c);
    return 1;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    func_0x8002db4c(0x3b);
    *(undefined4 *)(_DAT_800bce60 + 300) = 0;
    return 2;
  }
  bVar1 = param_1[3];
  if (bVar1 == 0) {
    *(byte *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x32) = *param_1;
  }
  else {
    if (bVar1 == 1) {
      iVar3 = *(int *)(DAT_80112dc0 + 0x5c);
      cVar2 = param_1[1] + 2;
    }
    else {
      if (bVar1 != 2) goto LAB_800dbee4;
      iVar3 = *(int *)(DAT_80112dc0 + 0x5c);
      cVar2 = param_1[2] + 5;
    }
    *(char *)(iVar3 + 0x32) = cVar2;
  }
LAB_800dbee4:
  if ((*(uint *)(_DAT_800bce60 + 0x128) & 1) == 0) {
    if ((*(uint *)(_DAT_800bce60 + 0x128) & 2) == 0) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 0;
    }
    else {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 2;
    }
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 1;
  }
  *(byte *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x34) = *param_1;
  *(byte *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x35) = param_1[1];
  *(byte *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x36) = param_1[2];
  *(byte *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x37) = param_1[3];
  return 0;
}



/* 800dbc9c */
/* unresolved. visible returns 1, 2, 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_entry_800dbc9c(byte *param_1)

{
  byte bVar1;
  char cVar2;
  int in_v0;
  int iVar3;
  uint uVar4;
  
  uVar4 = *(uint *)(in_v0 + 0x130);
  if ((uVar4 & 0xf) != 0) {
    func_0x8002db4c(0x3d);
    if ((uVar4 & 2) != 0) {
      param_1[3] = (char)(param_1[3] + 1) + (char)((param_1[3] + 1) / 3) * -3;
    }
    if ((uVar4 & 1) != 0) {
      param_1[3] = (char)(param_1[3] + 2) + (char)((param_1[3] + 2) / 3) * -3;
    }
    if ((uVar4 & 0xc) != 0) {
      bVar1 = param_1[3];
      if (bVar1 == 1) {
        if ((uVar4 & 8) == 0) {
          uVar4 = param_1[1] + 2;
        }
        else {
          uVar4 = param_1[1] + 1;
        }
        param_1[1] = (char)uVar4 + (char)(uVar4 / 3) * -3;
      }
      else if (bVar1 < 2) {
        if (bVar1 == 0) {
          *param_1 = *param_1 ^ 1;
        }
      }
      else if (bVar1 == 2) {
        param_1[2] = param_1[2] == 0;
      }
    }
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    func_0x8002db4c(0x3c);
    return 1;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    func_0x8002db4c(0x3b);
    *(undefined4 *)(_DAT_800bce60 + 300) = 0;
    return 2;
  }
  bVar1 = param_1[3];
  if (bVar1 == 0) {
    *(byte *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x32) = *param_1;
  }
  else {
    if (bVar1 == 1) {
      iVar3 = *(int *)(DAT_80112dc0 + 0x5c);
      cVar2 = param_1[1] + 2;
    }
    else {
      if (bVar1 != 2) goto LAB_800dbee4;
      iVar3 = *(int *)(DAT_80112dc0 + 0x5c);
      cVar2 = param_1[2] + 5;
    }
    *(char *)(iVar3 + 0x32) = cVar2;
  }
LAB_800dbee4:
  if ((*(uint *)(_DAT_800bce60 + 0x128) & 1) == 0) {
    if ((*(uint *)(_DAT_800bce60 + 0x128) & 2) == 0) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 0;
    }
    else {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 2;
    }
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 1;
  }
  *(byte *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x34) = *param_1;
  *(byte *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x35) = param_1[1];
  *(byte *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x36) = param_1[2];
  *(byte *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x37) = param_1[3];
  return 0;
}



/* 800dbfc4 */
/* upstream candidate. visible returns 2 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_scene_settings_apply_800dbfc4(char *param_1)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  
  if (*param_1 == '\0') {
    *(undefined *)(_DAT_800bce60 + 0x39c) = 1;
  }
  else {
    *(undefined *)(_DAT_800bce60 + 0x39c) = 0;
  }
  cVar1 = param_1[1];
  if (cVar1 == '\x02') {
    uVar2 = *(uint *)(_DAT_800bce60 + 0x120);
    uVar3 = 0xfffffffc;
  }
  else {
    if (cVar1 != '\x01') {
      if (cVar1 == '\0') {
        *(uint *)(_DAT_800bce60 + 0x120) = *(uint *)(_DAT_800bce60 + 0x120) | 3;
      }
      goto LAB_800dc064;
    }
    uVar3 = 0xfffffffd;
    uVar2 = *(uint *)(_DAT_800bce60 + 0x120) | 1;
  }
  *(uint *)(_DAT_800bce60 + 0x120) = uVar2 & uVar3;
LAB_800dc064:
  if (param_1[2] == '\0') {
    *(undefined *)(_DAT_800bce60 + 0x95a) = 0;
  }
  else if (param_1[2] == '\x01') {
    *(undefined *)(_DAT_800bce60 + 0x95a) = 1;
  }
  return 2;
}


