/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800dc0a0 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_settings_dialog_tick_800dc0a0(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = (*(code *)(&PTR_FUN_8010acac)[*(int *)(DAT_80112ddc + 0x140)])(DAT_80112ddc + 0x13a);
  if (iVar2 == 1) {
    *(int *)(DAT_80112ddc + 0x140) = *(int *)(DAT_80112ddc + 0x140) + 1;
  }
  iVar1 = DAT_80112ddc;
  if (iVar2 == 2) {
    *(undefined *)(DAT_80112ddc + 1) = 1;
    *(undefined4 *)(iVar1 + 0x140) = 0;
    overlay_2_o2_fade_set_800dee08(1,1,0,0x1e);
    overlay_2_o2_group_set_800dedf0(2,0x1000);
  }
  return;
}



/* 800dc144 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_campaign_summary_setup_800dc144(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar5 = _DAT_800bce60 + 0x95c;
  *(undefined4 *)(DAT_80112dc4 + 0x28) = *(undefined4 *)(_DAT_800bce50 + 0x60);
  puVar1 = (undefined4 *)func_0x80027338();
  overlay_2_o2_upload_pack_800ecda8(puVar1[1]);
  overlay_2_o2_upload_pack_800ecda8(*(undefined4 *)(*(int *)(DAT_80112dc4 + 0x18) + 0x18));
  func_0x80027538(puVar1[1]);
  uVar2 = func_0x80027338(*puVar1);
  *(undefined4 *)(DAT_80112dc4 + 0x1dc) = uVar2;
  DAT_80112dbc = func_0x80027410(0x40);
  iVar3 = 0;
  *(undefined *)(DAT_80112dbc + 0x3c) = 0;
  do {
    if (*(char *)(_DAT_800bce60 + iVar3 + 0xd0c) != '\0') {
      *(char *)(DAT_80112dbc + (uint)*(byte *)(DAT_80112dbc + 0x3c)) = (char)iVar3;
      *(char *)(DAT_80112dbc + 0x3c) = *(char *)(DAT_80112dbc + 0x3c) + '\x01';
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x3b);
  *(undefined *)(DAT_80112dbc + (uint)*(byte *)(DAT_80112dbc + 0x3c)) =
       *(undefined *)(_DAT_800bce60 + 0x38c);
  *(char *)(DAT_80112dbc + 0x3c) = *(char *)(DAT_80112dbc + 0x3c) + '\x01';
  iVar4 = 0;
  *(undefined *)(DAT_80112dbc + 0x3d) = 0;
  iVar3 = iVar5;
  do {
    if (*(char *)(iVar3 + 0x18) == '\x01') {
      *(char *)(DAT_80112dbc + 0x3d) = *(char *)(DAT_80112dbc + 0x3d) + '\x01';
    }
    iVar4 = iVar4 + 1;
    iVar3 = iVar5 + iVar4;
  } while (iVar4 < 0x40);
  iVar4 = 0;
  *(undefined *)(DAT_80112dbc + 0x3e) = 0;
  iVar3 = iVar5;
  do {
    if (*(char *)(iVar3 + 0x58) == '\x01') {
      *(char *)(DAT_80112dbc + 0x3e) = *(char *)(DAT_80112dbc + 0x3e) + '\x01';
    }
    iVar4 = iVar4 + 1;
    iVar3 = iVar5 + iVar4;
  } while (iVar4 < 0x10);
  *(char *)(DAT_80112dbc + 0x3f) = *(char *)(DAT_80112dbc + 0x3c) + -1;
  iVar3 = overlay_2_o2_brief_kind_800fb2a0(*(undefined *)(DAT_80112dbc + (uint)*(byte *)(DAT_80112dbc + 0x3f)));
  overlay_2_o2_upload_tim_positioned_800ed000(*(undefined4 *)(iVar3 * 4 + *(int *)(DAT_80112dc4 + 0x1dc)),0x3c0,0x100,0x300,1);
  *(char *)(DAT_80112ddc + 1) = *(char *)(DAT_80112ddc + 1) + '\x01';
  overlay_2_o2_entry_reset_800deca8(2,0x11);
  overlay_2_o2_entry_reset_800deca8(2,0x12);
  overlay_2_o2_group_set_800dedf0(2,0x60000);
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x32) =
       *(undefined *)
        (_DAT_800bce60 + (uint)*(byte *)(DAT_80112dbc + (uint)*(byte *)(DAT_80112dbc + 0x3f)) +
        0xd0c);
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = *(undefined *)(_DAT_800bce60 + 0x394);
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x35) = *(undefined *)(_DAT_800bce60 + 0x95d);
  return;
}



/* 800dc43c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_pilot_records_800dc43c(void)

{
  undefined uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint unaff_s2;
  int iVar6;
  
  iVar4 = _DAT_800bce60;
  iVar6 = _DAT_800bce60 + 0x95c;
  iVar2 = overlay_2_o2_brief_kind_800fb2a0(*(undefined *)(DAT_80112dbc + (uint)*(byte *)(DAT_80112dbc + 0x3f)));
  overlay_2_o2_text_font_800f35b8(4);
  overlay_2_o2_text_semi_800f33f8(2);
  overlay_2_o2_text_rgb_800f33d0(0x80,0x80,0x80);
  overlay_2_o2_text_at_800f33a8(0x1d,0x41);
  overlay_2_o2_text_printf_800f4ae0(_DAT_800bce60 + 0x948);
  overlay_2_o2_text_semi_800f33f8(0xffffffff);
  overlay_2_o2_text_font_800f35b8(8);
  iVar3 = *(int *)(_DAT_800bce60 + 0x394);
  uVar5 = (uint)*(byte *)(DAT_80112dbc + (uint)*(byte *)(DAT_80112dbc + 0x3f));
  if (iVar3 == 0) {
    unaff_s2 = (uint)*(ushort *)(iVar6 + uVar5 * 2 + 0x68);
  }
  else if (iVar3 == 1) {
    unaff_s2 = (uint)*(ushort *)(iVar6 + uVar5 * 2 + 0xe0);
  }
  else if (iVar3 == 2) {
    unaff_s2 = (uint)*(ushort *)(iVar6 + uVar5 * 2 + 0x158);
  }
  if ((int)unaff_s2 < 0) {
    unaff_s2 = 0;
  }
  if (107999999 < (int)unaff_s2) {
    unaff_s2 = 107999999;
  }
  overlay_2_o2_text_at_800f33a8(0xea,0x98);
  overlay_2_o2_text_printf_zero_800f4b40(s__2d__2d__2d_800cc800,(int)unaff_s2 / 0x708,
               (int)unaff_s2 / 0x1e + ((int)unaff_s2 / 0x708) * -0x3c,
               (((int)unaff_s2 % 0x1e) * 100) / 0x1e);
  overlay_2_o2_text_font_800f35b8(3);
  overlay_2_o2_text_semi_800f33f8(2);
  overlay_2_o2_text_at_800f33a8(0xb4,0x6e);
  overlay_2_o2_text_printf_800f4ae0(&DAT_800cc80c,*(undefined4 *)(iVar4 + 0x1030));
  overlay_2_o2_text_at_800f33a8(0xb4,0x80);
  overlay_2_o2_text_printf_800f4ae0(&DAT_800cc80c,*(undefined4 *)(iVar4 + 0x1034));
  overlay_2_o2_text_at_800f33a8(0xb4,0x93);
  overlay_2_o2_text_printf_800f4ae0(s__d__d_800cc810,*(undefined *)(DAT_80112dbc + 0x3d),0x14);
  overlay_2_o2_text_at_800f33a8(0xb4,0xa7);
  overlay_2_o2_text_printf_800f4ae0(s__d__d_800cc810,*(undefined *)(DAT_80112dbc + 0x3e),0xd);
  overlay_2_o2_text_at_800f33a8(0x91,0xd7);
  overlay_2_o2_text_printf_800f4ae0((&PTR_s_test_map_8010a3bc)
               [*(byte *)(DAT_80112dbc + (uint)*(byte *)(DAT_80112dbc + 0x3f))]);
  overlay_2_o2_text_at_800f33a8(0x5e,0xfd);
  overlay_2_o2_text_printf_800f4ae0((&PTR_DAT_8010a4b0)[iVar2]);
  overlay_2_o2_text_semi_800f33f8(1);
  overlay_2_o2_text_at_800f33a8(0xfd,0xfb);
  uVar5 = (uint)*(ushort *)
                 (iVar6 + (uint)*(byte *)(DAT_80112dbc + (uint)*(byte *)(DAT_80112dbc + 0x3f)) * 2 +
                 0x248);
  overlay_2_o2_text_printf_zero_800f4b40(s__2d__2d__2d_800cc818,uVar5 / 0x708,uVar5 / 0x1e + (uVar5 / 0x708) * -0x3c,
               ((uVar5 % 0x1e) * 100) / 0x1e);
  overlay_2_o2_text_at_800f33a8(0xaf,0x11a);
  overlay_2_o2_text_printf_800f4ae0(&DAT_800cc80c,
               *(undefined4 *)
                (iVar6 + (uint)*(byte *)(DAT_80112dbc + (uint)*(byte *)(DAT_80112dbc + 0x3f)) * 4 +
                0x4f0));
  overlay_2_o2_text_at_800f33a8(0xaf,0x12f);
  overlay_2_o2_text_printf_800f4ae0(&DAT_800cc80c,
               *(undefined4 *)
                (iVar6 + (uint)*(byte *)(DAT_80112dbc + (uint)*(byte *)(DAT_80112dbc + 0x3f)) * 4 +
                0x5e0));
  overlay_2_o2_text_font_800f35b8(8);
  overlay_2_o2_text_semi_800f33f8(2);
  overlay_2_o2_text_at_800f33a8(0x91,0x167);
  iVar3 = *(int *)(iVar4 + 0x102c);
  iVar2 = iVar3;
  if (iVar3 < 0) {
    iVar2 = 0;
  }
  if (107999999 < iVar3) {
    iVar2 = 107999999;
  }
  overlay_2_o2_text_printf_zero_800f4b40(s__3d__2d__2d_800cc828,iVar2 / 0x1a5e0,iVar2 / 0x708 + (iVar2 / 0x1a5e0) * -0x3c,
               iVar2 / 0x1e + (iVar2 / 0x708) * -0x3c);
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x32) =
       *(undefined *)
        (iVar6 + (uint)*(byte *)(DAT_80112dbc + (uint)*(byte *)(DAT_80112dbc + 0x3f)) + 0x3b0);
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = *(undefined *)(_DAT_800bce60 + 0x394);
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x35) = *(undefined *)(iVar4 + 0x95d);
  uVar5 = (uint)((int)(uint)*(byte *)(DAT_80112dbc + 0x3f) <
                (int)(*(byte *)(DAT_80112dbc + 0x3c) - 1)) << 1;
  if (*(byte *)(DAT_80112dbc + 0x3f) != 0) {
    uVar5 = uVar5 | 1;
  }
  overlay_2_o2_flag_800def94(0x31,uVar5);
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x34) = 0;
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 8) == 0) {
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 4) == 0) {
      if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
         ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
        overlay_2_o2_entry_enter_800debb8(0,1);
        *DAT_80112ddc = 0;
        DAT_80112ddc[1] = 0;
        func_0x80027538(*(undefined4 *)(DAT_80112dc4 + 0x28));
        func_0x8002db4c(0x3b);
        *(undefined4 *)(_DAT_800bce60 + 300) = 0;
      }
      goto LAB_800dcb10;
    }
    if (*(char *)(DAT_80112dbc + 0x3f) == '\0') goto LAB_800dcb10;
    *(char *)(DAT_80112dbc + 0x3f) = *(char *)(DAT_80112dbc + 0x3f) + -1;
    func_0x8002db4c(0x3d);
    iVar4 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar1 = 2;
  }
  else {
    if ((int)(*(byte *)(DAT_80112dbc + 0x3c) - 1) <= (int)(uint)*(byte *)(DAT_80112dbc + 0x3f))
    goto LAB_800dcb10;
    *(byte *)(DAT_80112dbc + 0x3f) = *(byte *)(DAT_80112dbc + 0x3f) + 1;
    func_0x8002db4c(0x3d);
    iVar4 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar1 = 1;
  }
  *(undefined *)(iVar4 + 0x34) = uVar1;
  iVar4 = overlay_2_o2_brief_kind_800fb2a0(*(undefined *)(DAT_80112dbc + (uint)*(byte *)(DAT_80112dbc + 0x3f)));
  overlay_2_o2_upload_tim_positioned_800ed000(*(undefined4 *)(iVar4 * 4 + *(int *)(DAT_80112dc4 + 0x1dc)),0x3c0,0x100,0x300,1);
LAB_800dcb10:
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x35) = *(undefined *)(_DAT_800bce60 + 0x95d);
  return;
}



/* 800dcb5c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_dialog_phase_six_800dcb5c(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  *(char *)(DAT_80112ddc + 1) = *(char *)(DAT_80112ddc + 1) + '\x01';
  iVar2 = DAT_80112dc4;
  *(undefined2 *)(*(int *)(DAT_80112dc4 + 0x16c) + 0xbe) = 1;
  iVar1 = _DAT_800bce60;
  *(undefined2 *)(iVar2 + 0x84) = 6;
  *(undefined2 *)(iVar2 + 0x86) = 0;
  uVar3 = 3;
  if ((*(uint *)(iVar1 + 0x96c) & 0x10) == 0) {
    uVar3 = 1;
  }
  *(undefined4 *)(iVar2 + 0xe0) = uVar3;
  overlay_2_o2_group_set_800dedf0(0,0x8000);
  return;
}



/* 800dcb64 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800dcb64(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int in_v1;
  
  *(char *)(in_v1 + 1) = *(char *)(in_v1 + 1) + '\x01';
  iVar2 = DAT_80112dc4;
  *(undefined2 *)(*(int *)(DAT_80112dc4 + 0x16c) + 0xbe) = 1;
  iVar1 = _DAT_800bce60;
  *(undefined2 *)(iVar2 + 0x84) = 6;
  *(undefined2 *)(iVar2 + 0x86) = 0;
  uVar3 = 3;
  if ((*(uint *)(iVar1 + 0x96c) & 0x10) == 0) {
    uVar3 = 1;
  }
  *(undefined4 *)(iVar2 + 0xe0) = uVar3;
  overlay_2_o2_group_set_800dedf0(0,0x8000);
  return;
}



/* 800dcbe0 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_dialog_save_dispatch_800dcbe0(void)

{
  int iVar1;
  
  (*(code *)(&PTR_FUN_8010b358)[*(short *)(DAT_80112dc4 + 0x86)])();
  if (*(short *)(DAT_80112dc4 + 0x84) == 7) {
    overlay_2_o2_group_set_800dedf0(1,0);
    iVar1 = DAT_80112ddc;
    *(undefined2 *)(DAT_80112dc4 + 0x84) = 0;
    *(char *)(iVar1 + 1) = *(char *)(iVar1 + 1) + '\x01';
    overlay_2_o2_fade_set_800dee08(1,1,0,0x1e);
    overlay_2_o2_hangar_effect3_exit_80100fc4();
  }
  return;
}



/* 800dcc80 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_dialog_hangar_fade_800dcc80(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = overlay_2_o2_fade_value_800deea8(1);
  iVar2 = overlay_2_o2_fade_state_800dee84(1);
  if (iVar2 == 2) {
    overlay_2_o2_entry_enter_800debb8(0,1);
    overlay_2_o2_entry_leave_800decd4(0,0xf);
    overlay_2_o2_hangar_fly_800ff2bc();
    *(char *)(DAT_80112ddc + 1) = *(char *)(DAT_80112ddc + 1) + '\x01';
    overlay_2_o2_fade_set_800dee08(1,1,0,0x19);
  }
  else {
    *(char *)(_DAT_800bce48 + 4) = (char)((iVar1 * 0x8f) / 0x1d);
    *(char *)((int)_DAT_800bce48 + 0x11) = (char)((iVar1 * 0x87) / 0x1d);
    *(char *)((int)_DAT_800bce48 + 0x12) = (char)((iVar1 * 0x53) / 0x1d);
    *_DAT_800bce48 = *_DAT_800bce48 | 8;
  }
  return;
}



/* 800dcdc4 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_dialog_fade_reset_800dcdc4(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_fade_state_800dee84(1);
  if (iVar1 == 2) {
    *DAT_80112ddc = 0;
    DAT_80112ddc[1] = 0;
  }
  return;
}



/* 800dce0c */
/* upstream candidate. loop */


void overlay_2_o2_save_grid_setup_800dce0c(void)

{
  undefined2 uVar1;
  int iVar2;
  undefined2 *puVar3;
  undefined2 *puVar4;
  int iVar5;
  short sVar6;
  int iVar7;
  short sVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  
  iVar2 = func_0x80027410(0x23bc);
  iVar12 = 0;
  iVar14 = 0x21d8;
  iVar13 = 0x21c0;
  iVar11 = 0x10e0;
  DAT_80112dd8 = iVar2;
  *(undefined *)(iVar2 + 0x23b8) = 2;
  iVar7 = DAT_80112dd8;
  iVar10 = 0;
  *(undefined2 *)(iVar2 + 0x23b6) = 0;
  *(undefined *)(iVar7 + 0x23b9) = 0;
  overlay_2_o2_voice_script_800f7514(&DAT_8010a5ec);
  do {
    iVar9 = 0;
    sVar8 = 0x9c;
    iVar2 = DAT_80112dd8 + iVar10;
    iVar7 = DAT_80112dd8 + iVar11;
    do {
      iVar5 = 0;
      sVar6 = 0x15e;
      puVar4 = (undefined2 *)(iVar7 + 0xe);
      puVar3 = (undefined2 *)(iVar2 + 0xe);
      do {
        *(undefined *)((int)puVar3 + -0xb) = 4;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
        *(undefined *)((int)puVar3 + -7) = 0x66;
        *(undefined *)(puVar3 + -5) = 0x80;
        *(undefined *)((int)puVar3 + -9) = 0x80;
        *(undefined *)(puVar3 + -4) = 0x80;
        puVar3[-3] = sVar8;
        puVar3[-2] = sVar6;
        puVar3[1] = 8;
        puVar3[2] = 0x10;
        if (iVar5 < 3) {
          *(undefined *)(puVar3 + -1) = 0xdc;
                    /* Possible PsyQ macro: setPolyFT3() */
          *(undefined *)((int)puVar3 + -1) = 0x24;
          uVar1 = 0xedb;
        }
        else {
          *(undefined *)(puVar3 + -1) = 0xe4;
          *(undefined *)((int)puVar3 + -1) = 0x14;
          uVar1 = 0xf1b;
        }
        *puVar3 = uVar1;
        puVar3 = puVar3 + 10;
        iVar2 = iVar2 + 0x14;
        *(undefined *)(puVar4 + -1) = 0xec;
        *(undefined *)((int)puVar4 + -1) = 0x18;
        *(undefined *)((int)puVar4 + -0xb) = 4;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
        *(undefined *)((int)puVar4 + -7) = 0x66;
        *(undefined *)(puVar4 + -5) = 0x80;
        *(undefined *)((int)puVar4 + -9) = 0x80;
        *(undefined *)(puVar4 + -4) = 0x80;
        puVar4[-3] = sVar8;
        puVar4[-2] = sVar6;
        puVar4[1] = 8;
        puVar4[2] = 0x10;
        *puVar4 = 0xe9b;
        puVar4 = puVar4 + 10;
        iVar7 = iVar7 + 0x14;
        iVar5 = iVar5 + 1;
        sVar6 = sVar6 + -0x10;
      } while (iVar5 < 6);
      iVar9 = iVar9 + 1;
      sVar8 = sVar8 + 8;
    } while (iVar9 < 0x12);
    iVar11 = iVar11 + 0x870;
    iVar10 = iVar10 + 0x870;
    iVar12 = iVar12 + 1;
    func_0x800ac7f8(DAT_80112dd8 + iVar13,0,0,0x1d,0);
    iVar13 = iVar13 + 0xc;
    func_0x800ac7f8(DAT_80112dd8 + iVar14,0,0,0x5d,0);
    iVar14 = iVar14 + 0xc;
  } while (iVar12 < 2);
  iVar10 = 0;
  iVar2 = 0x2380;
  iVar7 = 0x21f0;
  do {
    iVar11 = 0;
    puVar3 = (undefined2 *)(DAT_80112dd8 + iVar7 + 0xe);
    do {
      *(undefined *)((int)puVar3 + -0xb) = 4;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
      *(undefined *)((int)puVar3 + -7) = 0x66;
      *(undefined *)(puVar3 + -5) = 0x80;
      *(undefined *)((int)puVar3 + -9) = 0x80;
      *(undefined *)(puVar3 + -4) = 0x80;
      puVar3[1] = 0x4c;
      puVar3[2] = 0x54;
      *(undefined *)(puVar3 + -1) = 0;
      *(undefined *)((int)puVar3 + -1) = 0;
      *puVar3 = 0xd5b;
      iVar11 = iVar11 + 1;
      puVar3 = puVar3 + 10;
    } while (iVar11 < 5);
    iVar7 = iVar7 + 100;
    iVar10 = iVar10 + 1;
    func_0x800ac7f8(DAT_80112dd8 + iVar2,0,0,0x5d,0);
    iVar11 = DAT_80112dd8;
    iVar2 = iVar2 + 0xc;
  } while (iVar10 < 2);
  *(undefined2 *)(DAT_80112dd8 + 0x23ac) = 0x20;
  *(undefined2 *)(iVar11 + 0x23a2) = 4;
  *(undefined2 *)(iVar11 + 0x2398) = 4;
  *(undefined2 *)(iVar11 + 0x23a4) = 4;
  *(undefined2 *)(iVar11 + 0x239a) = 4;
  *(undefined2 *)(iVar11 + 0x23ae) = 0xffd0;
  *(undefined2 *)(iVar11 + 0x23b0) = 0x38;
  *(undefined2 *)(iVar11 + 0x23b2) = 0xffe8;
  *(undefined2 *)(iVar11 + 0x23aa) = 8;
  *(undefined2 *)(iVar11 + 0x23a0) = 8;
  *(undefined2 *)(iVar11 + 0x23a6) = 0xc;
  *(undefined2 *)(iVar11 + 0x239c) = 0xc;
  *(undefined2 *)(iVar11 + 0x23a8) = 0xc;
  *(undefined2 *)(iVar11 + 0x239e) = 0xc;
  *(undefined2 *)(iVar11 + 0x23b4) = 0x40;
  overlay_2_o2_entry_reset_800deca8(2,0x13);
  overlay_2_o2_group_set_800dedf0(2,0x80000);
  overlay_2_o2_entry_reset_800deca8(0,0xe);
  overlay_2_o2_group_set_800dedf0(0,0x4001);
  overlay_2_o2_upload_pack_800ecda8(*(undefined4 *)(DAT_80112dc4 + 0xa8));
  func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x130));
  func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x134));
  func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x138));
  func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x13c));
  func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x140));
  *(char *)(DAT_80112ddc + 1) = *(char *)(DAT_80112ddc + 1) + '\x01';
  return;
}



/* 800dd1d0 */
/* upstream candidate. switch dispatch / loop / invokes trap */


/* WARNING: Removing unreachable block (ram,0x800dd294) */
/* WARNING: Removing unreachable block (ram,0x800dd29c) */
/* WARNING: Removing unreachable block (ram,0x800dd284) */
/* WARNING: Removing unreachable block (ram,0x800dd2f4) */
/* WARNING: Removing unreachable block (ram,0x800dd304) */
/* WARNING: Removing unreachable block (ram,0x800dd30c) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_sound_test_800dd1d0(void)

{
  short sVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  char cVar5;
  undefined uVar6;
  undefined4 *puVar7;
  short *psVar8;
  short *psVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  uint uVar13;
  undefined4 uVar14;
  int iVar15;
  uint *puVar16;
  int *piVar17;
  int iVar18;
  int iVar19;
  int iVar20;
  int local_80 [17];
  undefined4 local_3c [5];
  
  iVar18 = 0x11;
  puVar7 = local_3c;
  local_3c[3] = 0;
  do {
    *puVar7 = 0;
    iVar18 = iVar18 + -1;
    puVar7 = puVar7 + -1;
  } while (-1 < iVar18);
  psVar8 = (short *)overlay_2_o2_voice_samples_800f770c(0);
  psVar9 = (short *)overlay_2_o2_voice_samples_800f770c(1);
  iVar18 = DAT_80112dc4;
  iVar19 = 0;
  piVar17 = local_80;
  iVar10 = *(int *)(_DAT_800bce60 + 4) * 0x870;
  iVar20 = DAT_80112dd8 + iVar10;
  iVar10 = DAT_80112dd8 + iVar10 + 0x10e0;
  do {
    iVar11 = (int)*psVar8;
    psVar8 = psVar8 + 1;
    iVar15 = *piVar17;
    if (iVar11 < 0) {
      iVar11 = -iVar11;
    }
    *piVar17 = iVar15 + iVar11;
    iVar12 = (int)*psVar9;
    psVar9 = psVar9 + 1;
    if (iVar12 < 0) {
      iVar12 = -iVar12;
    }
    iVar12 = iVar15 + iVar11 + iVar12;
    *piVar17 = iVar12;
    if (iVar19 % 5 == 4) {
      iVar12 = iVar12 / 10;
      *piVar17 = iVar12;
      iVar12 = iVar12 * 7;
      if (iVar12 < 0) {
        iVar12 = iVar12 + 0x7fff;
      }
      *piVar17 = iVar12 >> 0xf;
      if (iVar19 / 5 < 0x12) {
        piVar17 = piVar17 + 1;
      }
    }
    iVar19 = iVar19 + 1;
  } while (iVar19 < 100);
  iVar11 = 0;
  piVar17 = local_80;
  iVar19 = 0;
  do {
    iVar12 = 0;
    iVar15 = iVar19;
    if (0 < *piVar17) {
      do {
        puVar16 = (uint *)(iVar15 * 0x14 + iVar20);
                    /* Probable PsyQ macro: addPrim(). */
        *puVar16 = *puVar16 & 0xff000000 | *(uint *)(*(int *)(iVar18 + 8) + 4) & 0xffffff;
        iVar15 = *(int *)(iVar18 + 8);
        *(uint *)(iVar15 + 4) = *(uint *)(iVar15 + 4) & 0xff000000 | (uint)puVar16 & 0xffffff;
        iVar12 = iVar12 + 1;
        iVar15 = iVar19 + iVar12;
      } while (iVar12 < *piVar17);
    }
    iVar4 = DAT_80112dd8;
    iVar12 = DAT_80112dc4;
    iVar15 = _DAT_800bce60;
    piVar17 = piVar17 + 1;
    iVar11 = iVar11 + 1;
    iVar19 = iVar19 + 6;
  } while (iVar11 < 0x12);
  iVar19 = 0;
  piVar17 = local_80;
  iVar20 = 0;
  iVar18 = *(int *)(_DAT_800bce60 + 4) * 0xc + DAT_80112dd8;
                    /* Probable PsyQ macro: addPrim(). */
  *(uint *)(iVar18 + 0x21c0) =
       *(uint *)(iVar18 + 0x21c0) & 0xff000000 |
       *(uint *)(*(int *)(DAT_80112dc4 + 8) + 4) & 0xffffff;
  *(uint *)(*(int *)(iVar12 + 8) + 4) =
       *(uint *)(*(int *)(iVar12 + 8) + 4) & 0xff000000 |
       iVar4 + *(int *)(iVar15 + 4) * 0xc + 0x21c0 & 0xffffffU;
  do {
    iVar11 = 0;
    iVar18 = iVar20;
    if (0 < *piVar17) {
      do {
        puVar16 = (uint *)(iVar18 * 0x14 + iVar10);
                    /* Probable PsyQ macro: addPrim(). */
        *puVar16 = *puVar16 & 0xff000000 | *(uint *)(*(int *)(iVar12 + 8) + 4) & 0xffffff;
        *(uint *)(*(int *)(iVar12 + 8) + 4) =
             *(uint *)(*(int *)(iVar12 + 8) + 4) & 0xff000000 | (uint)puVar16 & 0xffffff;
        iVar11 = iVar11 + 1;
        iVar18 = iVar20 + iVar11;
      } while (iVar11 < *piVar17);
    }
    iVar15 = DAT_80112dd8;
    iVar11 = DAT_80112dc4;
    iVar18 = _DAT_800bce60;
    piVar17 = piVar17 + 1;
    iVar19 = iVar19 + 1;
    iVar20 = iVar20 + 6;
  } while (iVar19 < 0x12);
  iVar19 = 0;
  iVar10 = *(int *)(_DAT_800bce60 + 4) * 0xc + DAT_80112dd8;
                    /* Probable PsyQ macro: addPrim(). */
  *(uint *)(iVar10 + 0x21d8) =
       *(uint *)(iVar10 + 0x21d8) & 0xff000000 |
       *(uint *)(*(int *)(DAT_80112dc4 + 8) + 4) & 0xffffff;
  *(uint *)(*(int *)(iVar11 + 8) + 4) =
       *(uint *)(*(int *)(iVar11 + 8) + 4) & 0xff000000 |
       iVar15 + *(int *)(iVar18 + 4) * 0xc + 0x21d8 & 0xffffffU;
  puVar16 = (uint *)(iVar15 + *(int *)(iVar18 + 4) * 100 + 0x21f0);
  overlay_2_o2_voice_amplitude_800f77a4();
  psVar8 = (short *)((int)puVar16 + 10);
  do {
    iVar18 = DAT_80112dd8 + iVar19 * 2;
    sVar1 = *(short *)(iVar18 + 0x23ac);
    sVar2 = *(short *)(iVar18 + 0x2398);
    sVar3 = *(short *)(iVar18 + 0x23a2);
    iVar20 = func_0x800a61c8((int)*(short *)(DAT_80112dd8 + 0x23b6) * (int)sVar1);
    iVar10 = DAT_80112dd8;
    iVar11 = (int)sVar2;
    iVar18 = (iVar20 * 0x4c) / iVar11;
    if (iVar11 == 0) {
      trap(0x1c00);
    }
    if ((iVar11 == -1) && (iVar20 * 0x4c == -0x80000000)) {
      trap(0x1800);
    }
    if (iVar18 < 0) {
      iVar18 = iVar18 + 0xfff;
    }
    psVar8[-1] = (short)(iVar18 >> 0xc) + 0x25;
    iVar10 = func_0x800a60f8((int)*(short *)(iVar10 + 0x23b6) * (int)sVar1);
    iVar20 = (int)sVar3;
    iVar18 = (iVar10 * 0x54) / iVar20;
    if (iVar20 == 0) {
      trap(0x1c00);
    }
    if ((iVar20 == -1) && (iVar10 * 0x54 == -0x80000000)) {
      trap(0x1800);
    }
    if (iVar18 < 0) {
      iVar18 = iVar18 + 0xfff;
    }
    *psVar8 = (short)(iVar18 >> 0xc) + 0x12e;
    iVar10 = DAT_80112dc4;
    psVar8 = psVar8 + 10;
    iVar19 = iVar19 + 1;
                    /* Probable PsyQ macro: addPrim(). */
    *puVar16 = *puVar16 & 0xff000000 | *(uint *)(*(int *)(DAT_80112dc4 + 8) + 4) & 0xffffff;
    *(uint *)(*(int *)(iVar10 + 8) + 4) =
         *(uint *)(*(int *)(iVar10 + 8) + 4) & 0xff000000 | (uint)puVar16 & 0xffffff;
    iVar20 = DAT_80112dd8;
    iVar18 = _DAT_800bce60;
    puVar16 = puVar16 + 5;
  } while (iVar19 < 5);
  iVar19 = *(int *)(_DAT_800bce60 + 4) * 0xc + DAT_80112dd8;
                    /* Probable PsyQ macro: addPrim(). */
  *(uint *)(iVar19 + 0x2380) =
       *(uint *)(iVar19 + 0x2380) & 0xff000000 | *(uint *)(*(int *)(iVar10 + 8) + 4) & 0xffffff;
  *(uint *)(*(int *)(iVar10 + 8) + 4) =
       *(uint *)(*(int *)(iVar10 + 8) + 4) & 0xff000000 |
       iVar20 + *(int *)(iVar18 + 4) * 0xc + 0x2380 & 0xffffffU;
  if ((*(uint *)(iVar18 + 0x130) & 8) != 0) {
    if (*(char *)(iVar20 + 0x23b8) == '\x01') {
      *(undefined *)(iVar20 + 0x23b8) = 0;
    }
    else if (*(char *)(iVar20 + 0x23b8) == '\a') {
      *(undefined *)(iVar20 + 0x23b8) = 2;
    }
    else {
      *(char *)(DAT_80112dd8 + 0x23b8) = *(char *)(DAT_80112dd8 + 0x23b8) + '\x01';
    }
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 4) != 0) {
    if (*(char *)(DAT_80112dd8 + 0x23b8) == '\0') {
      cVar5 = '\x01';
    }
    else if (*(char *)(DAT_80112dd8 + 0x23b8) == '\x02') {
      cVar5 = '\a';
    }
    else {
      cVar5 = *(char *)(DAT_80112dd8 + 0x23b8) + -1;
    }
    *(char *)(DAT_80112dd8 + 0x23b8) = cVar5;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 3) == 0) goto switchD_800dd8e8_caseD_8;
  switch(*(undefined *)(DAT_80112dd8 + 0x23b8)) {
  case 0:
    uVar6 = 2;
    break;
  case 1:
    uVar6 = 4;
    break;
  case 2:
  case 3:
    *(undefined *)(DAT_80112dd8 + 0x23b8) = 0;
    goto switchD_800dd8e8_caseD_8;
  case 4:
  case 5:
  case 6:
  case 7:
    uVar6 = 1;
    break;
  default:
    goto switchD_800dd8e8_caseD_8;
  }
  *(undefined *)(DAT_80112dd8 + 0x23b8) = uVar6;
switchD_800dd8e8_caseD_8:
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 0x10) == 0) ||
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x20) != 0)) goto switchD_800dd998_caseD_8;
  switch(*(undefined *)(DAT_80112dd8 + 0x23b8)) {
  case 0:
    if (*(char *)(DAT_80112dd8 + 0x23b9) == '\0') {
      uVar13 = DAT_80112e0c[2] - 1;
LAB_800dda00:
      DAT_80112e0c[2] = uVar13;
    }
    goto LAB_800dda04;
  case 1:
    if (*(char *)(DAT_80112dd8 + 0x23b9) == '\0') {
      uVar13 = DAT_80112e0c[2] + 1;
      goto LAB_800dda00;
    }
LAB_800dda04:
    if (*(char *)(DAT_80112dd8 + 0x23b9) == '\x01') {
      iVar10 = *(int *)(_DAT_800bce60 + 0x20);
      iVar18 = iVar10;
      if (iVar10 < 0) {
        iVar18 = iVar10 + 0x1f;
      }
      DAT_80112e0c[2] = iVar10 + (iVar18 >> 5) * -0x20;
    }
    break;
  case 2:
    *(undefined *)(DAT_80112dd8 + 0x23b9) = 0;
    break;
  case 3:
    *(undefined *)(DAT_80112dd8 + 0x23b9) = 1;
    break;
  case 4:
    local_3c[3] = 1;
    break;
  case 5:
    local_3c[3] = 3;
    break;
  case 6:
    local_3c[3] = 2;
    break;
  case 7:
    overlay_2_o2_entry_enter_800debb8(0,1);
    *DAT_80112ddc = 0;
    DAT_80112ddc[1] = 0;
    func_0x8002c6a8(0,0);
    uVar14 = func_0x8002db4c(0x5d);
    *(undefined4 *)(DAT_80112dc4 + 0x130) = uVar14;
    uVar14 = func_0x8002db4c(0x5e);
    *(undefined4 *)(DAT_80112dc4 + 0x134) = uVar14;
    uVar14 = func_0x8002db4c(0x5f);
    *(undefined4 *)(DAT_80112dc4 + 0x138) = uVar14;
    uVar14 = func_0x8002db4c(0x60);
    *(undefined4 *)(DAT_80112dc4 + 0x13c) = uVar14;
    uVar14 = func_0x8002db4c(0x61);
    *(undefined4 *)(DAT_80112dc4 + 0x140) = uVar14;
  }
switchD_800dd998_caseD_8:
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = *(undefined *)(DAT_80112dd8 + 0x23b8);
  iVar18 = func_0x8002c580(1);
  if ((iVar18 == 0) && ((*DAT_80112e0c & 1) != 0)) {
    if (*(char *)(DAT_80112dd8 + 0x23b9) == '\0') {
      DAT_80112e0c[2] = DAT_80112e0c[2] + 1;
    }
    if (*(char *)(DAT_80112dd8 + 0x23b9) == '\x01') {
      iVar10 = *(int *)(_DAT_800bce60 + 0x20);
      iVar18 = iVar10;
      if (iVar10 < 0) {
        iVar18 = iVar10 + 0x1f;
      }
      DAT_80112e0c[2] = iVar10 + (iVar18 >> 5) * -0x20;
    }
  }
  uVar13 = DAT_80112e0c[2];
  if ((int)uVar13 < 0) {
    DAT_80112e0c[2] = 0x20;
    uVar13 = DAT_80112e0c[2];
  }
  if (0x20 < (int)uVar13) {
    DAT_80112e0c[2] = 0;
  }
  uVar13 = func_0x8002b588();
  if ((uVar13 & 0x40000000) == 0) {
    *DAT_80112e0c = *DAT_80112e0c & 0xfffffffd;
  }
  else {
    *DAT_80112e0c = *DAT_80112e0c | 2;
  }
  overlay_2_o2_voice_control_800f7524(local_3c[3],DAT_80112e0c[2]);
  iVar18 = func_0x8002b59c();
  overlay_2_o2_text_font_800f35b8(3);
  overlay_2_o2_text_semi_800f33f8(2);
  overlay_2_o2_text_rgb_800f33d0(0x80,0x80,0x80);
  overlay_2_o2_text_at_800f33a8(0x66,0x90);
  overlay_2_o2_text_printf_zero_800f4b40(&DAT_800cc834,DAT_80112e0c[2]);
  overlay_2_o2_text_at_800f33a8(0x7c,0x90);
  overlay_2_o2_text_printf_800f4ae0((&PTR_s_Linkage_8010a568)[DAT_80112e0c[2]]);
  overlay_2_o2_text_font_800f35b8(4);
  overlay_2_o2_text_semi_800f33f8(2);
  overlay_2_o2_text_at_800f33a8(200,0x18a);
  uVar13 = func_0x8002b588();
  if ((uVar13 & 0x40000000) == 0) {
    iVar10 = (iVar18 % 0x3c) * 100;
    iVar19 = iVar18 / 0x3c + (iVar18 / 0xe10) * -0x3c;
    iVar20 = (int)((ulonglong)((longlong)iVar10 * 0x88888889) >> 0x20);
  }
  else {
    iVar19 = *(int *)(_DAT_800bce60 + 0x20) % 0x3c;
    iVar10 = iVar19 >> 0x1f;
    if (iVar19 / 0x1e + iVar10 == iVar10) goto LAB_800dde94;
    iVar10 = (iVar18 % 0x3c) * 100;
    iVar19 = iVar18 / 0x3c + (iVar18 / 0xe10) * -0x3c;
    iVar20 = (int)((ulonglong)((longlong)iVar10 * 0x88888889) >> 0x20);
  }
  overlay_2_o2_text_printf_zero_800f4b40(s__2d__2d__2d_800cc838,iVar18 / 0xe10,iVar19,(iVar20 >> 5) - (iVar10 >> 0x1f));
LAB_800dde94:
  uVar13 = func_0x8002b588();
  if (((uVar13 & 0x2000000) == 0) || (uVar13 = func_0x8002b588(), (uVar13 & 0x40000000) != 0)) {
    *(short *)(DAT_80112dd8 + 0x23b6) = *(short *)(DAT_80112dd8 + 0x23b6) + 1;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    overlay_2_o2_entry_enter_800debb8(0,1);
    *DAT_80112ddc = 0;
    DAT_80112ddc[1] = 0;
    func_0x8002c6a8(0,0);
    uVar14 = func_0x8002db4c(0x5d);
    *(undefined4 *)(DAT_80112dc4 + 0x130) = uVar14;
    uVar14 = func_0x8002db4c(0x5e);
    *(undefined4 *)(DAT_80112dc4 + 0x134) = uVar14;
    uVar14 = func_0x8002db4c(0x5f);
    iVar18 = _DAT_800bce60;
    *(undefined4 *)(DAT_80112dc4 + 0x138) = uVar14;
    *(undefined4 *)(iVar18 + 300) = 0;
  }
  return;
}



/* 800ddfa4 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_dialog_archive_ready_800ddfa4(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  
  overlay_2_o2_entry_reset_800deca8(2,0x16);
  overlay_2_o2_group_set_800dedf0(2,0x400000);
  if (*(int *)(_DAT_800bce60 + 0x44) != 1) {
    *(undefined4 *)(DAT_80112dc4 + 0x28) = *(undefined4 *)(_DAT_800bce50 + 0x60);
    puVar2 = (undefined4 *)func_0x80027338();
    overlay_2_o2_upload_pack_800ecda8(puVar2[2]);
    func_0x80027538(puVar2[2]);
    uVar3 = func_0x80027338(*puVar2);
    *(undefined4 *)(DAT_80112dc4 + 0x1d4) = uVar3;
    uVar3 = func_0x80027338(puVar2[1]);
    iVar1 = DAT_80112ddc;
    *(undefined4 *)(DAT_80112dc4 + 0x1dc) = uVar3;
    *(char *)(iVar1 + 1) = *(char *)(iVar1 + 1) + '\x01';
  }
  return;
}



/* 800de078 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_dialog_launch_input_800de078(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = _DAT_800bce60;
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    *(undefined4 *)(DAT_80112dc4 + 0x11c) = 1;
    *(undefined *)(iVar1 + 0x95f) = 1;
    *(undefined *)(_DAT_800bce60 + 0x3a8) = DAT_8010a3a8;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    overlay_2_o2_entry_enter_800debb8(0,1);
    *DAT_80112ddc = 0;
    DAT_80112ddc[1] = 0;
    iVar2 = DAT_80112dc4;
    iVar1 = _DAT_800bce60;
    *(undefined2 *)(DAT_80112dc4 + 0x84) = 0;
    *(undefined2 *)(iVar2 + 0x86) = 0;
    *(undefined *)(iVar1 + 0x95f) = 0;
    func_0x80027538(*(undefined4 *)(DAT_80112dc4 + 0x28));
    *(undefined4 *)(_DAT_800bce60 + 300) = 0;
  }
  *(undefined4 *)(_DAT_800bce54 + 4) = 0;
  return;
}



/* 800de080 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800de080(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  if (((*(uint *)(param_1 + 300) & 0x10) != 0) && ((*(uint *)(param_1 + 0x128) & 0x2f) == 0)) {
    *(undefined4 *)(DAT_80112dc4 + 0x11c) = 1;
    *(undefined *)(param_1 + 0x95f) = 1;
    *(undefined *)(*(int *)(param_2 + -0x31a0) + 0x3a8) = DAT_8010a3a8;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    overlay_2_o2_entry_enter_800debb8(0,1);
    *DAT_80112ddc = 0;
    DAT_80112ddc[1] = 0;
    iVar2 = DAT_80112dc4;
    iVar1 = _DAT_800bce60;
    *(undefined2 *)(DAT_80112dc4 + 0x84) = 0;
    *(undefined2 *)(iVar2 + 0x86) = 0;
    *(undefined *)(iVar1 + 0x95f) = 0;
    func_0x80027538(*(undefined4 *)(DAT_80112dc4 + 0x28));
    *(undefined4 *)(_DAT_800bce60 + 300) = 0;
  }
  *(undefined4 *)(_DAT_800bce54 + 4) = 0;
  return;
}



/* 800de188 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int overlay_2_o2_parent_dialog_setup_800de188(void)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  
  iVar5 = DAT_80112dc4;
  iVar3 = *(int *)(DAT_80112dc4 + 0x270) + 1;
  *(int *)(DAT_80112dc4 + 0x270) = iVar3;
  puVar1 = DAT_80112ddc;
  iVar4 = 0;
  if (1 < iVar3) {
    *(undefined4 *)(iVar5 + 0x270) = 0;
    *puVar1 = 0;
    puVar2 = DAT_80112ddc;
    *(undefined2 *)(puVar1 + 0xc) = 0;
    puVar2[1] = 0;
    DAT_80112ddc[4] = 0;
    DAT_80112ddc[5] = 0;
    DAT_80112ddc[6] = 0;
    DAT_80112ddc[2] = 0;
    puVar1 = DAT_80112ddc;
    DAT_80112ddc[0x1c] = 0;
    puVar2 = DAT_80112ddc;
    *(undefined4 *)(puVar1 + 0x140) = 0;
    *(undefined4 *)(puVar1 + 0x10) = 0;
    puVar2[0x1d] = 0;
    DAT_80112ddc[0x1e] = 0;
    DAT_80112ddc[0x1f] = 0;
    DAT_80112ddc[0x20] = 0;
    DAT_80112ddc[0x21] = 0;
    DAT_80112ddc[0x22] = 0;
    DAT_80112ddc[0x23] = 0;
    overlay_2_o2_hangar_effect2_exit_80100994();
    puVar1 = DAT_80112ddc;
    *(undefined **)(DAT_80112ddc + 200) = &DAT_8010a784;
    *(undefined **)(puVar1 + 0xcc) = &DAT_8010a794;
    *(undefined **)(puVar1 + 0xd0) = &DAT_8010a7a0;
    *(undefined **)(puVar1 + 0xd4) = &DAT_8010a7b0;
    *(undefined **)(puVar1 + 0xb8) = &DAT_8010a8f0;
    *(undefined **)(puVar1 + 0xbc) = &DAT_8010a9e0;
    *(undefined **)(puVar1 + 0xc0) = &DAT_8010aa80;
    *(undefined4 *)(puVar1 + 0xe4) = 0;
    *(undefined **)(puVar1 + 0xc4) = &DAT_8010ab50;
    if (*(short *)(puVar1 + 0xc) < 4) {
      overlay_2_o2_upload_tim_800ecf88(*(undefined4 *)(*(short *)(puVar1 + 0xc) * 4 + *(int *)(DAT_80112dc4 + 0x1bc)));
    }
    overlay_2_o2_dialog_preset_full_800d180c();
    overlay_2_o2_dialog_preset_first_800d18e4();
    overlay_2_o2_dialog_preset_second_800d19a8();
    overlay_2_o2_dialog_preset_third_800d1a3c();
    iVar4 = DAT_80112dc4;
    *(undefined *)(DAT_80112dc4 + 0x7d) = 1;
    iVar3 = DAT_80112dc4;
    iVar5 = _DAT_800bce50;
    *(undefined4 *)(iVar4 + 0x50) = 0;
    *(undefined2 *)(iVar3 + 0x1c6) = 0;
    iVar5 = func_0x80027338(*(undefined4 *)(iVar5 + 0x60));
    *(int *)(DAT_80112dc4 + 0x1c) = iVar5;
    uVar6 = func_0x80027338(*(undefined4 *)(iVar5 + 4));
    overlay_2_o2_set_scripts_800de908(uVar6,0x16,2);
    iVar4 = DAT_80112dc4;
    iVar5 = *(int *)(DAT_80112dc4 + 0x1c);
    *(undefined4 *)(DAT_80112dc4 + 0x98) = *(undefined4 *)(*(int *)(DAT_80112dc4 + 0x1c) + 8);
    *(undefined4 *)(iVar4 + 0xa0) = *(undefined4 *)(iVar5 + 0x10);
    *(undefined4 *)(iVar4 + 0xa4) = *(undefined4 *)(iVar5 + 0x14);
    *(undefined4 *)(iVar4 + 0xa8) = *(undefined4 *)(iVar5 + 0x18);
  }
  return iVar4;
}



/* 800de3cc */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_parent_dialog_tick_800de3cc(void)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  
  pbVar3 = DAT_80112ddc;
  bVar1 = *DAT_80112ddc;
  *(undefined4 *)(DAT_80112ddc + 8) = *(undefined4 *)(DAT_80112dc4 + 0x274);
  (**(code **)((&PTR_PTR_FUN_8010ad00)[bVar1] + (uint)pbVar3[1] * 4))();
  if (DAT_80112ddc[2] == 1) {
    *(undefined *)(DAT_80112dc4 + 0x7c) = 0;
    *(undefined *)(DAT_80112dc4 + 0x7d) = 0;
    pbVar3 = DAT_80112ddc;
    iVar2 = DAT_80112dc4;
    *(undefined2 *)(DAT_80112dc4 + 0x1c4) = 0;
    *(undefined2 *)(iVar2 + 0x1c6) = 0;
    func_0x80027538(pbVar3);
  }
  (*(code *)(&PTR_FUN_8010ac6c)[*(short *)(DAT_80112dc4 + 0x1c6)])();
  *(undefined4 *)(DAT_80112dc4 + 0x274) = *(undefined4 *)(DAT_80112ddc + 8);
  return;
}



/* 800de4bc */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_hangar_backdrop_restore_800de4bc(void)

{
  *(char *)(DAT_80112dc4 + 0x7d) = *(char *)(DAT_80112dc4 + 0x7d) + '\x01';
  *(undefined *)(_DAT_800bce48 + 4) = 0x8f;
  *(undefined *)((int)_DAT_800bce48 + 0x11) = 0x87;
  *(undefined *)((int)_DAT_800bce48 + 0x12) = 0x53;
  *_DAT_800bce48 = *_DAT_800bce48 | 8;
  overlay_2_o2_hangar_effect1_set_800ff19c(2);
  *(undefined2 *)(DAT_80112dc4 + 0x1c6) = 10;
  return;
}



/* 800de540 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_parent_dialog_resume_800de540(void)

{
  int iVar1;
  undefined *puVar2;
  undefined *puVar3;
  
  (*(code *)(&PTR_FUN_8010984c)[*(short *)(DAT_80112dc4 + 0x1c6)])(0);
  if (*(short *)(DAT_80112dc4 + 0x1c6) == 3) {
    *DAT_80112ddc = 9;
    DAT_80112ddc[1] = 0;
    puVar2 = DAT_80112ddc;
    DAT_80112ddc[4] = 0;
    puVar3 = DAT_80112ddc;
    *(undefined2 *)(puVar2 + 0xc) = 0;
    puVar3[5] = 0;
    DAT_80112ddc[6] = 0;
    DAT_80112ddc[2] = 0;
    puVar2 = DAT_80112ddc;
    DAT_80112ddc[0x1c] = 0;
    puVar3 = DAT_80112ddc;
    *(undefined4 *)(puVar2 + 0x10) = 0;
    puVar3[0x1d] = 0;
    DAT_80112ddc[0x1e] = 0;
    DAT_80112ddc[0x1f] = 0;
    DAT_80112ddc[0x20] = 0;
    DAT_80112ddc[0x21] = 0;
    DAT_80112ddc[0x22] = 0;
    DAT_80112ddc[0x23] = 0;
    overlay_2_o2_hangar_effect2_exit_80100994();
    puVar2 = DAT_80112ddc;
    *(undefined **)(DAT_80112ddc + 200) = &DAT_8010a784;
    *(undefined **)(puVar2 + 0xcc) = &DAT_8010a794;
    *(undefined **)(puVar2 + 0xd0) = &DAT_8010a7a0;
    *(undefined **)(puVar2 + 0xd4) = &DAT_8010a7b0;
    *(undefined **)(puVar2 + 0xb8) = &DAT_8010a8f0;
    *(undefined **)(puVar2 + 0xbc) = &DAT_8010a9e0;
    *(undefined **)(puVar2 + 0xc0) = &DAT_8010aa80;
    *(undefined4 *)(puVar2 + 0xe4) = 0;
    *(undefined **)(puVar2 + 0xc4) = &DAT_8010ab50;
    if (*(short *)(puVar2 + 0xc) < 4) {
      overlay_2_o2_upload_tim_800ecf88(*(undefined4 *)(*(short *)(puVar2 + 0xc) * 4 + *(int *)(DAT_80112dc4 + 0x1bc)));
    }
    overlay_2_o2_dialog_preset_full_800d180c();
    overlay_2_o2_dialog_preset_first_800d18e4();
    overlay_2_o2_dialog_preset_second_800d19a8();
    overlay_2_o2_dialog_preset_third_800d1a3c();
    iVar1 = DAT_80112dc4;
    *(undefined4 *)(DAT_80112dc4 + 0x50) = 0;
    *(undefined *)(iVar1 + 0x7d) = 1;
  }
  return;
}



/* 800de718 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_frontend_reset_800de718(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_80112dc4;
  *(undefined *)(DAT_80112dc4 + 0x7e) = 0;
  iVar2 = DAT_80112dc4;
  *(undefined4 *)(iVar1 + 0x50) = 0;
  *(undefined *)(iVar2 + 0x7d) = 1;
  return;
}



/* 800de73c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_frontend_cancel_800de73c(void)

{
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    *(undefined *)(DAT_80112dc4 + 0x7c) = 0;
    *(undefined *)(DAT_80112dc4 + 0x7d) = 0;
    *(undefined *)(DAT_80112dc4 + 0x7e) = 4;
  }
  return;
}



/* 800de79c */
/* upstream candidate. loop */


void overlay_2_o2_prims_setup_800de79c(void)

{
  int iVar1;
  int iVar2;
  undefined2 *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar4 = 0;
  iVar2 = DAT_80112dc0;
  do {
    *(undefined4 *)(iVar2 + 0xf0) = 0;
    *(undefined4 *)(iVar2 + 0x70) = 0;
    iVar1 = DAT_80112dc0;
    iVar4 = iVar4 + 1;
    iVar2 = iVar2 + 4;
  } while (iVar4 < 0x20);
  iVar6 = 0;
  iVar5 = 0x56c8;
  iVar2 = *(int *)(DAT_80112dc0 + 0x5c);
  iVar4 = 0x178;
  *(undefined2 *)(DAT_80112dc0 + 0x170) = 0;
  *(undefined2 *)(iVar1 + 0x172) = 0;
  *(undefined *)(iVar2 + 2) = 0;
  do {
    iVar2 = 0;
    puVar3 = (undefined2 *)(DAT_80112dc0 + iVar4 + 0xe);
    do {
      iVar2 = iVar2 + 1;
      *(undefined *)((int)puVar3 + -0xb) = 9;
                    /* Possible PsyQ macro: setPolyFT4() + setSemiTrans(polyFT4, 1) */
      *(undefined *)((int)puVar3 + -7) = 0x2e;
      *(undefined *)(puVar3 + -5) = 0x80;
      *(undefined *)((int)puVar3 + -9) = 0x80;
      *(undefined *)(puVar3 + -4) = 0x80;
      *(undefined *)(puVar3 + -1) = 0xf0;
                    /* Possible PsyQ macro: setSprt16() + setSemiTrans(sprt16, 1) */
      *(undefined *)((int)puVar3 + -1) = 0x7e;
      *(undefined *)(puVar3 + 3) = 0xf8;
                    /* Probable PsyQ macro: setSprt16() + setSemiTrans(sprt16, 1) */
      *(undefined *)((int)puVar3 + 7) = 0x7e;
      *(undefined *)(puVar3 + 7) = 0xf0;
      *(undefined *)((int)puVar3 + 0xf) = 0x8a;
      *(undefined *)(puVar3 + 0xb) = 0xf8;
      *(undefined *)((int)puVar3 + 0x17) = 0x8a;
      puVar3[4] = 0x47;
      *puVar3 = 0x2d8;
      puVar3 = puVar3 + 0x14;
    } while (iVar2 < 0x111);
    iVar4 = iVar4 + 0x2aa8;
    iVar6 = iVar6 + 1;
    iVar2 = DAT_80112dc0 + iVar5;
    iVar5 = iVar5 + 0x28;
                    /* Probable PsyQ macro: setPolyFT4() */
    *(undefined *)(iVar2 + 7) = 0x2c;
    *(undefined *)(iVar2 + 0xd) = 0x1b;
    *(undefined *)(iVar2 + 0x15) = 0x1b;
                    /* Possible PsyQ macro: setPolyFT4() + setSemiTrans(polyFT4, 1) +
                       setShadeTex(polyFT4, 1) */
    *(undefined *)(iVar2 + 0x1d) = 0x2f;
                    /* Possible PsyQ macro: setPolyFT4() + setSemiTrans(polyFT4, 1) +
                       setShadeTex(polyFT4, 1) */
    *(undefined *)(iVar2 + 0x25) = 0x2f;
    *(undefined2 *)(iVar2 + 0x16) = 7;
    *(undefined2 *)(iVar2 + 0xe) = 0x358;
    *(undefined *)(iVar2 + 3) = 9;
    *(undefined *)(iVar2 + 4) = 0x80;
    *(undefined *)(iVar2 + 5) = 0x80;
    *(undefined *)(iVar2 + 6) = 0x80;
    *(undefined *)(iVar2 + 0xc) = 0xd4;
    *(undefined *)(iVar2 + 0x14) = 0xe0;
    *(undefined *)(iVar2 + 0x1c) = 0xd4;
    *(undefined *)(iVar2 + 0x24) = 0xe0;
  } while (iVar6 < 2);
  return;
}



/* 800de8f0 */
/* upstream candidate. body: return *(undefined4 *)(DAT_80112dc4 + 8); */


undefined4 overlay_2_o2_menu_order_table_800de8f0(void)

{
  return *(undefined4 *)(DAT_80112dc4 + 8);
}



/* 800de908 */
/* upstream candidate. body: *(undefined4 *)(DAT_80112dc4 + (param_3 & 0xff) * 4 + 0x160) = param_1; return; */


void overlay_2_o2_set_scripts_800de908(undefined4 param_1,undefined4 param_2,uint param_3)

{
  *(undefined4 *)(DAT_80112dc4 + (param_3 & 0xff) * 4 + 0x160) = param_1;
  return;
}



/* 800de924 */
/* upstream candidate. loop */


void overlay_2_o2_screens_setup_800de924(void)

{
  undefined4 uVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  DAT_80112dc0 = func_0x80027410(0x5718);
  iVar7 = 0;
  iVar6 = 0;
  do {
    uVar1 = func_0x80027410(0xd8);
    *(undefined4 *)(DAT_80112dc0 + iVar6 + 0x20) = uVar1;
    uVar1 = func_0x80027410(0x48);
    iVar5 = 0;
    iVar4 = 0;
    iVar3 = DAT_80112dc0 + iVar6;
    *(undefined4 *)(iVar3 + 0x2c) = uVar1;
    do {
      *(undefined2 *)(iVar4 + *(int *)(iVar3 + 0x20)) = 0;
      iVar5 = iVar5 + 1;
      *(undefined2 *)(iVar4 + *(int *)(iVar3 + 0x20) + 2) = 0;
      iVar4 = iVar4 + 0xc;
    } while (iVar5 < 0x12);
    iVar7 = iVar7 + 1;
    iVar6 = iVar6 + 4;
  } while (iVar7 < 3);
  iVar6 = 0;
  do {
    uVar1 = func_0x80027410(0x40);
    iVar7 = iVar6 * 4;
    iVar6 = iVar6 + 1;
    *(undefined4 *)(DAT_80112dc0 + iVar7 + 0x14) = uVar1;
    iVar7 = DAT_80112dc4;
    iVar3 = 0;
  } while (iVar6 < 2);
  *(undefined4 *)(DAT_80112dc0 + 0x60) = 0;
  *(undefined2 *)(iVar7 + 0x184) = 0x30;
  *(undefined2 *)(iVar7 + 0x188) = 0x56;
  *(undefined2 *)(iVar7 + 0x18c) = 0x7c;
  *(undefined2 *)(iVar7 + 0x186) = 0x83;
  *(undefined2 *)(iVar7 + 0x18a) = 0x58;
  *(undefined2 *)(iVar7 + 0x18e) = 0x83;
  *(undefined2 *)(iVar7 + 400) = 0xa2;
  *(undefined2 *)(iVar7 + 0x192) = 0x58;
  do {
    *(undefined2 *)(iVar7 + 0x194) = 0xe00;
    *(undefined2 *)(iVar7 + 0x19c) = 0;
    iVar6 = DAT_80112dc0;
    iVar3 = iVar3 + 1;
    iVar7 = iVar7 + 2;
  } while (iVar3 < 4);
  *(int *)(DAT_80112dc0 + 0x3c) = DAT_80112dc0 + 0x40;
  *(undefined2 *)(iVar6 + 0x4e) = 1;
  *(undefined2 *)(*(int *)(iVar6 + 0x3c) + 10) = 0;
  uVar1 = func_0x80027410(0x20);
  *(undefined4 *)(DAT_80112dc0 + 0x50) = uVar1;
  uVar1 = func_0x80027410(0x20);
  *(undefined4 *)(DAT_80112dc0 + 0x58) = uVar1;
  uVar1 = func_0x80027410(0x20);
  iVar6 = DAT_80112dc0;
  iVar7 = 0;
  *(undefined4 *)(DAT_80112dc0 + 0x54) = uVar1;
  do {
    iVar3 = iVar7 * 2;
    *(undefined2 *)(iVar3 + *(int *)(iVar6 + 0x50)) = 0;
    *(undefined2 *)(iVar3 + *(int *)(iVar6 + 0x58)) = 0;
    iVar7 = iVar7 + 1;
    *(undefined2 *)(iVar3 + *(int *)(iVar6 + 0x54)) = 0;
  } while (iVar7 < 0x10);
  uVar1 = func_0x80027410(0x40);
  iVar6 = 0;
  *(undefined4 *)(DAT_80112dc0 + 0x5c) = uVar1;
  do {
    puVar2 = (undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar6);
    iVar6 = iVar6 + 1;
    *puVar2 = 0;
  } while (iVar6 < 0x40);
  overlay_2_o2_prims_setup_800de79c();
  *(undefined4 *)(DAT_80112dc0 + 0x1c) = 0;
  return;
}



/* 800deb5c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_entry_set_800deb5c(int param_1,int param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5,
                 undefined2 param_6)

{
  int iVar1;
  
  iVar1 = DAT_80112dc4 + param_1 * 4;
  param_2 = param_2 * 0xc;
  *(undefined2 *)(param_2 + *(int *)(iVar1 + 0x16c) + 10) = param_3;
  *(undefined2 *)(param_2 + *(int *)(iVar1 + 0x16c) + 4) = param_4;
  *(undefined2 *)(param_2 + *(int *)(iVar1 + 0x16c) + 6) = param_5;
  *(undefined2 *)(param_2 + *(int *)(iVar1 + 0x16c) + 8) = param_6;
  return;
}



/* 800debb8 */
/* upstream candidate. switch dispatch */


void overlay_2_o2_entry_enter_800debb8(undefined4 param_1,undefined4 param_2)

{
  short sVar1;
  short sVar2;
  short sVar3;
  
  switch(param_2) {
  case 0:
    sVar3 = 0;
    sVar1 = 0x37;
    sVar2 = 10;
    break;
  case 1:
    sVar3 = -0x149;
    sVar1 = 0;
    sVar2 = 0x19;
    break;
  default:
    sVar3 = 0;
    sVar1 = 0;
    sVar2 = 0;
    break;
  case 5:
    sVar3 = 0;
    sVar1 = -0x1f8;
    sVar2 = 0x1f;
    break;
  case 8:
  case 0xd:
    sVar3 = 0x145;
    sVar1 = 0;
    sVar2 = -0x19;
    break;
  case 0xf:
    sVar3 = 0;
    sVar1 = 0x200;
    sVar2 = -0x1f;
  }
  overlay_2_o2_entry_set_800deb5c(param_1,param_2,0,(int)sVar3,(int)sVar1,(int)sVar2);
  *(undefined4 *)(DAT_80112dc4 + 0x1a4) = 0;
  return;
}



/* 800deca8 */
/* upstream candidate. body: FUN_800deb5c(param_1,param_2,1,0,0,0); return; */


void overlay_2_o2_entry_reset_800deca8(undefined4 param_1,undefined4 param_2)

{
  overlay_2_o2_entry_set_800deb5c(param_1,param_2,1,0,0,0);
  return;
}



/* 800decd4 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_entry_leave_800decd4(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = param_2 * 0xc + *(int *)(DAT_80112dc4 + param_1 * 4 + 0x16c);
  overlay_2_o2_entry_set_800deb5c(param_1,param_2,2,(int)*(short *)(iVar1 + 4),(int)*(short *)(iVar1 + 6),
               (int)-*(short *)(iVar1 + 8));
  return;
}



/* 800ded38 */
/* upstream candidate. body: return (int)*(short *)(param_2 * 0xc + *(int *)(DAT_80112dc4 + param_1 * 4 + 0x16c) + 10); */


int overlay_2_o2_entry_state_800ded38(int param_1,int param_2)

{
  return (int)*(short *)(param_2 * 0xc + *(int *)(DAT_80112dc4 + param_1 * 4 + 0x16c) + 10);
}



/* 800ded68 */
/* upstream candidate. body: FUN_800deb5c(param_1,param_2,1,(int)param_3,(int)param_4,0); return; */


void overlay_2_o2_entry_position_800ded68(undefined4 param_1,undefined4 param_2,short param_3,short param_4)

{
  overlay_2_o2_entry_set_800deb5c(param_1,param_2,1,(int)param_3,(int)param_4,0);
  return;
}



/* 800deda0 */
/* upstream candidate. visible returns 1 */


undefined4 overlay_2_o2_entry_position_read_800deda0(int param_1,int param_2,undefined2 *param_3)

{
  int iVar1;
  
  iVar1 = DAT_80112dc4 + param_1 * 4;
  *param_3 = *(undefined2 *)(param_2 * 0xc + *(int *)(iVar1 + 0x16c) + 4);
  param_3[1] = *(undefined2 *)(param_2 * 0xc + *(int *)(iVar1 + 0x16c) + 6);
  return 1;
}



/* 800dedf0 */
/* upstream candidate. body: *(undefined4 *)(DAT_80112dc4 + param_1 * 4 + 0x178) = param_2; return; */


void overlay_2_o2_group_set_800dedf0(int param_1,undefined4 param_2)

{
  *(undefined4 *)(DAT_80112dc4 + param_1 * 4 + 0x178) = param_2;
  return;
}



/* 800dee08 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_fade_set_800dee08(int param_1,undefined2 param_2,int param_3,int param_4)

{
  int iVar1;
  
  iVar1 = DAT_80112dc0;
  param_1 = param_1 * 2;
  *(undefined2 *)(param_1 + *(int *)(DAT_80112dc0 + 0x58)) = param_2;
  if (-1 < param_4) {
    *(short *)(param_1 + *(int *)(iVar1 + 0x54)) = (short)param_4;
  }
  if (-1 < param_3) {
    *(short *)(param_1 + *(int *)(DAT_80112dc0 + 0x50)) = (short)param_3;
  }
  return;
}



/* 800dee60 */
/* upstream candidate. body: return *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + param_1); */


undefined overlay_2_o2_flag_value_800dee60(int param_1)

{
  return *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + param_1);
}



/* 800dee84 */
/* upstream candidate. body: return (int)*(short *)(param_1 * 2 + *(int *)(DAT_80112dc0 + 0x58)); */


int overlay_2_o2_fade_state_800dee84(int param_1)

{
  return (int)*(short *)(param_1 * 2 + *(int *)(DAT_80112dc0 + 0x58));
}



/* 800deea8 */
/* upstream candidate. body: return (int)*(short *)(param_1 * 2 + *(int *)(DAT_80112dc0 + 0x50)); */


int overlay_2_o2_fade_value_800deea8(int param_1)

{
  return (int)*(short *)(param_1 * 2 + *(int *)(DAT_80112dc0 + 0x50));
}



/* 800deecc */
/* upstream candidate. loop */


void overlay_2_o2_fades_800deecc(void)

{
  int iVar1;
  short *psVar2;
  int iVar3;
  short *psVar4;
  int iVar5;
  
  iVar1 = DAT_80112dc0;
  iVar5 = 0;
  iVar3 = 0;
  do {
    psVar4 = (short *)(iVar3 + *(int *)(iVar1 + 0x58));
    if (*psVar4 == 1) {
      psVar2 = (short *)(iVar3 + *(int *)(iVar1 + 0x50));
      if (*psVar2 < *(short *)(iVar3 + *(int *)(iVar1 + 0x54))) {
        *psVar2 = *psVar2 + 1;
      }
      else {
        *psVar4 = 2;
      }
    }
    psVar4 = (short *)(iVar3 + *(int *)(iVar1 + 0x58));
    if (*psVar4 == 3) {
      psVar2 = (short *)(iVar3 + *(int *)(iVar1 + 0x50));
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



/* 800def94 */
/* upstream candidate. body: *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + param_1) = param_2; return; */


void overlay_2_o2_flag_800def94(int param_1,undefined param_2)

{
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + param_1) = param_2;
  return;
}



/* 800defb4 */
/* upstream candidate. loop */


void overlay_2_o2_flags_clear_800defb4(void)

{
  undefined *puVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    puVar1 = (undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar2);
    iVar2 = iVar2 + 1;
    *puVar1 = 0;
  } while (iVar2 < 0x40);
  return;
}



/* 800defec */
/* upstream candidate. visible returns 1 / body: return 1; */


undefined4 overlay_2_o2_clip_accept_800defec(void)

{
  return 1;
}



/* 800deff4 */
/* upstream candidate. visible returns 1, 0 / invokes trap */


undefined4 overlay_2_o2_clip_wipe_800deff4(void)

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
  
  iVar5 = DAT_80112dc0;
  psVar4 = DAT_80112db4;
  uVar3 = *(undefined4 *)(*(int *)(DAT_80112dc0 + 0x3c) + 4);
  iVar8 = (int)*(short *)(*(short *)(*(int *)(DAT_80112dc0 + 0x3c) + 0xc) * 2 +
                         *(int *)(DAT_80112dc0 + 0x50));
  sVar2 = *(short *)(*(int *)(DAT_80112dc0 + 0x3c) + 8);
  psVar9 = *(short **)(DAT_80112dc0 + 0x3c);
  sVar1 = *(short *)(psVar9[6] * 2 + *(int *)(DAT_80112dc0 + 0x58));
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
        iVar10 = ((int)*DAT_80112db4 - (int)*psVar9) * (iVar8 - iVar6);
        iVar7 = iVar7 - iVar6;
        if (iVar7 == 0) {
          trap(0x1c00);
        }
        if ((iVar7 == -1) && (iVar10 == -0x80000000)) {
          trap(0x1800);
        }
        *DAT_80112db4 = *psVar9 + (short)(iVar10 / iVar7);
        iVar7 = (int)psVar4[1] - (int)*(short *)(*(int *)(iVar5 + 0x3c) + 2);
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
        psVar4[1] = *(short *)(*(int *)(iVar5 + 0x3c) + 2) + (short)(iVar7 / iVar6);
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
      iVar5 = ((int)DAT_80112db4[1] - (int)psVar9[1]) * (iVar8 - iVar7);
      iVar7 = sVar2 - iVar7;
      if (iVar7 == 0) {
        trap(0x1c00);
      }
      if ((iVar7 == -1) && (iVar5 == -0x80000000)) {
        trap(0x1800);
      }
      DAT_80112db4[1] = psVar9[1] + (short)(iVar5 / iVar7);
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



/* 800deffc */
/* unresolved. visible returns 1, 0 / invokes trap */


undefined4 overlay_2_entry_800deffc(void)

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
  
  psVar4 = DAT_80112db4;
  uVar3 = *(undefined4 *)(*(int *)(in_t0 + 0x3c) + 4);
  iVar7 = (int)*(short *)(*(short *)(*(int *)(in_t0 + 0x3c) + 0xc) * 2 + *(int *)(in_t0 + 0x50));
  sVar2 = *(short *)(*(int *)(in_t0 + 0x3c) + 8);
  psVar8 = *(short **)(in_t0 + 0x3c);
  sVar1 = *(short *)(psVar8[6] * 2 + *(int *)(in_t0 + 0x58));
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
        iVar9 = ((int)*DAT_80112db4 - (int)*psVar8) * (iVar7 - iVar5);
        iVar6 = iVar6 - iVar5;
        if (iVar6 == 0) {
          trap(0x1c00);
        }
        if ((iVar6 == -1) && (iVar9 == -0x80000000)) {
          trap(0x1800);
        }
        *DAT_80112db4 = *psVar8 + (short)(iVar9 / iVar6);
        iVar6 = (int)psVar4[1] - (int)*(short *)(*(int *)(in_t0 + 0x3c) + 2);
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
        psVar4[1] = *(short *)(*(int *)(in_t0 + 0x3c) + 2) + (short)(iVar6 / iVar5);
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
      iVar5 = ((int)DAT_80112db4[1] - (int)psVar8[1]) * (iVar7 - iVar6);
      iVar6 = sVar2 - iVar6;
      if (iVar6 == 0) {
        trap(0x1c00);
      }
      if ((iVar6 == -1) && (iVar5 == -0x80000000)) {
        trap(0x1800);
      }
      DAT_80112db4[1] = psVar8[1] + (short)(iVar5 / iVar6);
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



/* 800df2b0 */
/* upstream candidate. body: return *(short *)(*(short *)(*(int *)(DAT_80112dc0 + 0x3c) + 0xc) * 2 + *(int *)(DAT_80112dc0 + 0x58)) == 2; */


bool overlay_2_o2_clip_fade_complete_800df2b0(void)

{
  return *(short *)(*(short *)(*(int *)(DAT_80112dc0 + 0x3c) + 0xc) * 2 +
                   *(int *)(DAT_80112dc0 + 0x58)) == 2;
}



/* 800df2e8 */
/* upstream candidate. invokes trap */


undefined4 overlay_2_o2_clip_reveal_width_800df2e8(void)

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
  
  psVar3 = DAT_80112db4;
  uVar2 = *(undefined4 *)(*(int *)(DAT_80112dc0 + 0x3c) + 4);
  iVar6 = (int)*(short *)(*(short *)(*(int *)(DAT_80112dc0 + 0x3c) + 0xc) * 2 +
                         *(int *)(DAT_80112dc0 + 0x50));
  psVar7 = *(short **)(DAT_80112dc0 + 0x3c);
  sVar1 = *(short *)(psVar7[6] * 2 + *(int *)(DAT_80112dc0 + 0x58));
  uVar4 = 0;
  if ((sVar1 != 0) && (uVar4 = 1, sVar1 != 2)) {
    sStack_8 = (short)uVar2;
    iVar5 = (int)sStack_8;
    uVar4 = 0;
    if (iVar5 <= iVar6) {
      sStack_6 = (short)((uint)uVar2 >> 0x10);
      uVar4 = 1;
      if (iVar6 < sStack_6) {
        iVar8 = ((int)*DAT_80112db4 - (int)*psVar7) * (iVar6 - iVar5);
        iVar5 = sStack_6 - iVar5;
        if (iVar5 == 0) {
          trap(0x1c00);
        }
        if ((iVar5 == -1) && (iVar8 == -0x80000000)) {
          trap(0x1800);
        }
        *DAT_80112db4 = *psVar7 + (short)(iVar8 / iVar5);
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



/* 800df2f0 */
/* unresolved. invokes trap */


undefined4 overlay_2_entry_800df2f0(undefined4 param_1,undefined4 param_2,int param_3)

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
  
  psVar3 = DAT_80112db4;
  uVar2 = *(undefined4 *)(*(int *)(param_3 + 0x3c) + 4);
  iVar6 = (int)*(short *)(*(short *)(*(int *)(param_3 + 0x3c) + 0xc) * 2 + *(int *)(param_3 + 0x50))
  ;
  psVar7 = *(short **)(param_3 + 0x3c);
  sVar1 = *(short *)(psVar7[6] * 2 + *(int *)(param_3 + 0x58));
  uVar4 = 0;
  if ((sVar1 != 0) && (uVar4 = 1, sVar1 != 2)) {
    local_8 = (short)uVar2;
    iVar5 = (int)local_8;
    uVar4 = 0;
    if (iVar5 <= iVar6) {
      sStack_6 = (short)((uint)uVar2 >> 0x10);
      uVar4 = 1;
      if (iVar6 < sStack_6) {
        iVar8 = ((int)*DAT_80112db4 - (int)*psVar7) * (iVar6 - iVar5);
        iVar5 = sStack_6 - iVar5;
        if (iVar5 == 0) {
          trap(0x1c00);
        }
        if ((iVar5 == -1) && (iVar8 == -0x80000000)) {
          trap(0x1800);
        }
        *DAT_80112db4 = *psVar7 + (short)(iVar8 / iVar5);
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



/* 800df45c */
/* unresolved. invokes trap */


undefined4 overlay_2_entry_800df45c(void)

{
  short sVar1;
  undefined4 uVar2;
  short *psVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  short sStack_8;
  short sStack_6;
  
  iVar5 = DAT_80112dc0;
  psVar3 = DAT_80112db4;
  uVar2 = *(undefined4 *)(*(int *)(DAT_80112dc0 + 0x3c) + 4);
  iVar7 = (int)*(short *)(*(short *)(*(int *)(DAT_80112dc0 + 0x3c) + 0xc) * 2 +
                         *(int *)(DAT_80112dc0 + 0x50));
  sVar1 = *(short *)((*(short **)(DAT_80112dc0 + 0x3c))[6] * 2 + *(int *)(DAT_80112dc0 + 0x58));
  uVar4 = 0;
  if ((sVar1 != 0) && (uVar4 = 1, sVar1 != 2)) {
    sStack_8 = (short)uVar2;
    uVar4 = 0;
    if (sStack_8 <= iVar7) {
      sStack_6 = (short)((uint)uVar2 >> 0x10);
      iVar6 = (int)sStack_6;
      if (iVar7 < iVar6) {
        iVar8 = (int)**(short **)(DAT_80112dc0 + 0x3c) * (iVar6 - iVar7);
        iVar6 = iVar6 - sStack_8;
        if (iVar6 == 0) {
          trap(0x1c00);
        }
        if ((iVar6 == -1) && (iVar8 == -0x80000000)) {
          trap(0x1800);
        }
        *DAT_80112db4 = *DAT_80112db4 + (short)(iVar8 / iVar6);
        iVar7 = (int)*(short *)(*(int *)(iVar5 + 0x3c) + 2) * (sStack_6 - iVar7);
        iVar5 = (int)sStack_6 - (int)sStack_8;
        if (iVar5 == 0) {
          trap(0x1c00);
        }
        if ((iVar5 == -1) && (iVar7 == -0x80000000)) {
          trap(0x1800);
        }
        uVar4 = 1;
        psVar3[1] = psVar3[1] + (short)(iVar7 / iVar5);
      }
      else {
        uVar4 = 1;
      }
    }
  }
  return uVar4;
}



/* 800df464 */
/* unresolved. invokes trap */


undefined4 overlay_2_entry_800df464(undefined4 param_1,undefined4 param_2,int param_3)

{
  short sVar1;
  undefined4 uVar2;
  short *psVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  short local_8;
  short sStack_6;
  
  psVar3 = DAT_80112db4;
  uVar2 = *(undefined4 *)(*(int *)(param_3 + 0x3c) + 4);
  iVar6 = (int)*(short *)(*(short *)(*(int *)(param_3 + 0x3c) + 0xc) * 2 + *(int *)(param_3 + 0x50))
  ;
  sVar1 = *(short *)((*(short **)(param_3 + 0x3c))[6] * 2 + *(int *)(param_3 + 0x58));
  uVar4 = 0;
  if ((sVar1 != 0) && (uVar4 = 1, sVar1 != 2)) {
    local_8 = (short)uVar2;
    uVar4 = 0;
    if (local_8 <= iVar6) {
      sStack_6 = (short)((uint)uVar2 >> 0x10);
      iVar5 = (int)sStack_6;
      if (iVar6 < iVar5) {
        iVar7 = (int)**(short **)(param_3 + 0x3c) * (iVar5 - iVar6);
        iVar5 = iVar5 - local_8;
        if (iVar5 == 0) {
          trap(0x1c00);
        }
        if ((iVar5 == -1) && (iVar7 == -0x80000000)) {
          trap(0x1800);
        }
        *DAT_80112db4 = *DAT_80112db4 + (short)(iVar7 / iVar5);
        iVar5 = (int)*(short *)(*(int *)(param_3 + 0x3c) + 2) * (sStack_6 - iVar6);
        iVar6 = (int)sStack_6 - (int)local_8;
        if (iVar6 == 0) {
          trap(0x1c00);
        }
        if ((iVar6 == -1) && (iVar5 == -0x80000000)) {
          trap(0x1800);
        }
        uVar4 = 1;
        psVar3[1] = psVar3[1] + (short)(iVar5 / iVar6);
      }
      else {
        uVar4 = 1;
      }
    }
  }
  return uVar4;
}



/* 800df5d8 */
/* unresolved. invokes trap */


undefined4 overlay_2_entry_800df5d8(void)

{
  short sVar1;
  undefined4 uVar2;
  short *psVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  short sStack_8;
  short sStack_6;
  
  iVar4 = DAT_80112dc0;
  psVar3 = DAT_80112db4;
  uVar2 = *(undefined4 *)(*(int *)(DAT_80112dc0 + 0x3c) + 4);
  iVar7 = (int)*(short *)(*(short *)(*(int *)(DAT_80112dc0 + 0x3c) + 0xc) * 2 +
                         *(int *)(DAT_80112dc0 + 0x50));
  sVar1 = *(short *)((*(short **)(DAT_80112dc0 + 0x3c))[6] * 2 + *(int *)(DAT_80112dc0 + 0x58));
  uVar5 = 0;
  if ((sVar1 != 0) && (uVar5 = 1, sVar1 != 2)) {
    sStack_8 = (short)uVar2;
    uVar5 = 0;
    if (sStack_8 <= iVar7) {
      sStack_6 = (short)((uint)uVar2 >> 0x10);
      iVar6 = (int)sStack_6;
      if (iVar7 < iVar6) {
        iVar8 = (iVar6 - iVar7) * (iVar6 - iVar7);
        iVar6 = iVar6 - sStack_8;
        iVar6 = iVar6 * iVar6;
        iVar7 = **(short **)(DAT_80112dc0 + 0x3c) * iVar8;
        if (iVar6 == 0) {
          trap(0x1c00);
        }
        if ((iVar6 == -1) && (iVar7 == -0x80000000)) {
          trap(0x1800);
        }
        *DAT_80112db4 = *DAT_80112db4 + (short)(iVar7 / iVar6);
        iVar8 = *(short *)(*(int *)(iVar4 + 0x3c) + 2) * iVar8;
        if (iVar6 == 0) {
          trap(0x1c00);
        }
        if ((iVar6 == -1) && (iVar8 == -0x80000000)) {
          trap(0x1800);
        }
        uVar5 = 1;
        psVar3[1] = psVar3[1] + (short)(iVar8 / iVar6);
      }
      else {
        uVar5 = 1;
      }
    }
  }
  return uVar5;
}



/* 800df5e0 */
/* unresolved. invokes trap */


undefined4 overlay_2_entry_800df5e0(void)

{
  short sVar1;
  undefined4 uVar2;
  short *psVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int in_a3;
  int iVar7;
  short local_8;
  short sStack_6;
  
  psVar3 = DAT_80112db4;
  uVar2 = *(undefined4 *)(*(int *)(in_a3 + 0x3c) + 4);
  iVar6 = (int)*(short *)(*(short *)(*(int *)(in_a3 + 0x3c) + 0xc) * 2 + *(int *)(in_a3 + 0x50));
  sVar1 = *(short *)((*(short **)(in_a3 + 0x3c))[6] * 2 + *(int *)(in_a3 + 0x58));
  uVar4 = 0;
  if ((sVar1 != 0) && (uVar4 = 1, sVar1 != 2)) {
    local_8 = (short)uVar2;
    uVar4 = 0;
    if (local_8 <= iVar6) {
      sStack_6 = (short)((uint)uVar2 >> 0x10);
      iVar5 = (int)sStack_6;
      if (iVar6 < iVar5) {
        iVar7 = (iVar5 - iVar6) * (iVar5 - iVar6);
        iVar5 = iVar5 - local_8;
        iVar5 = iVar5 * iVar5;
        iVar6 = **(short **)(in_a3 + 0x3c) * iVar7;
        if (iVar5 == 0) {
          trap(0x1c00);
        }
        if ((iVar5 == -1) && (iVar6 == -0x80000000)) {
          trap(0x1800);
        }
        *DAT_80112db4 = *DAT_80112db4 + (short)(iVar6 / iVar5);
        iVar7 = *(short *)(*(int *)(in_a3 + 0x3c) + 2) * iVar7;
        if (iVar5 == 0) {
          trap(0x1c00);
        }
        if ((iVar5 == -1) && (iVar7 == -0x80000000)) {
          trap(0x1800);
        }
        uVar4 = 1;
        psVar3[1] = psVar3[1] + (short)(iVar7 / iVar5);
      }
      else {
        uVar4 = 1;
      }
    }
  }
  return uVar4;
}



/* 800df760 */
/* unresolved. Purpose unresolved */


undefined4 * overlay_2_entry_800df760(undefined4 *param_1,int param_2,int param_3)

{
  uint3 uVar1;
  undefined4 *puVar2;
  undefined uVar3;
  int iVar4;
  uint *puVar5;
  
  iVar4 = DAT_80112dc0;
  puVar2 = DAT_80112db4;
  if ((*(short *)(param_1 + 3) == 0) ||
     (*(ushort *)((int)param_1 + 0xe) ==
      (ushort)*(byte *)(*(int *)(DAT_80112dc0 + 0x5c) + (int)*(short *)(param_1 + 3)))) {
    puVar5 = *(uint **)(DAT_80112dc0 + 4);
    *(uint **)(DAT_80112dc0 + 4) = puVar5 + 4;
    *puVar2 = *param_1;
    puVar2[1] = param_1[1];
    iVar4 = (*(code *)(&PTR_FUN_8010aeac)[*(short *)(*(int *)(iVar4 + 0x3c) + 10)])();
    puVar2 = DAT_80112db4;
    if (iVar4 != 0) {
      puVar5[2] = (int)*(short *)DAT_80112db4 + (int)*(short *)(param_3 + 4) & 0xffffU |
                  ((int)*(short *)((int)DAT_80112db4 + 2) + (int)*(short *)(param_3 + 6)) * 0x10000;
      puVar5[3] = puVar2[1];
      uVar1 = *(uint3 *)(param_1 + 2);
      *(undefined *)((int)puVar5 + 3) = 3;
      puVar5[1] = (uint)uVar1;
                    /* Probable PsyQ macro: setTile() */
      *(undefined *)((int)puVar5 + 7) = 0x60;
      uVar3 = 0x62;
      if (*(char *)((int)param_1 + 0xb) == '\0') {
        uVar3 = 0x60;
      }
      *(undefined *)((int)puVar5 + 7) = uVar3;
      iVar4 = DAT_80112dc0;
      *puVar5 = *(uint *)(*(short *)(*(int *)(DAT_80112dc0 + 0x3c) + 0xe) * 4 + param_2) | 0x3000000
      ;
      *(uint *)(*(short *)(*(int *)(iVar4 + 0x3c) + 0xe) * 4 + param_2) = (uint)puVar5 & 0xffffff;
    }
  }
  return param_1 + 5;
}



/* 800df940 */
/* unresolved. Purpose unresolved */


undefined4 * overlay_2_entry_800df940(undefined4 *param_1,int param_2,int param_3)

{
  uint3 uVar1;
  undefined4 *puVar2;
  undefined uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint *puVar8;
  
  iVar4 = DAT_80112dc0;
  puVar2 = DAT_80112db4;
  if ((*(short *)(param_1 + 5) == 0) ||
     (*(ushort *)((int)param_1 + 0x16) ==
      (ushort)*(byte *)(*(int *)(DAT_80112dc0 + 0x5c) + (int)*(short *)(param_1 + 5)))) {
    puVar8 = *(uint **)(DAT_80112dc0 + 4);
    *(uint **)(DAT_80112dc0 + 4) = puVar8 + 5;
    *puVar2 = *param_1;
    puVar2[1] = param_1[4];
    iVar4 = (*(code *)(&PTR_FUN_8010aeac)[*(short *)(*(int *)(iVar4 + 0x3c) + 10)])();
    if (iVar4 != 0) {
      puVar8[2] = (int)*(short *)DAT_80112db4 + (int)*(short *)(param_3 + 4) & 0xffffU |
                  ((int)*(short *)((int)DAT_80112db4 + 2) + (int)*(short *)(param_3 + 6)) * 0x10000;
      puVar8[4] = ((int)*(short *)(param_1 + 4) & 0x3fffU) << 2 |
                  (int)*(short *)((int)param_1 + 0x12) << 0x10;
      iVar6 = (int)*(short *)(param_1 + 3);
      iVar4 = iVar6;
      if (iVar6 < 0) {
        iVar4 = iVar6 + 0x3f;
      }
      iVar7 = (int)*(short *)((int)param_1 + 0xe);
      iVar5 = iVar7;
      if (iVar7 < 0) {
        iVar5 = iVar7 + 0xff;
      }
                    /* Probable PsyQ macro: get/setClut(), with pattern: y << 6 | x >> 4 & 0x3f. */
      puVar8[3] = (iVar6 + (iVar4 >> 6) * -0x40) * 0x10000 >> 0xe |
                  (iVar7 + (iVar5 >> 8) * -0x100) * 0x10000 >> 8 |
                  ((int)*(short *)((int)param_1 + 10) << 6 | *(ushort *)(param_1 + 2) >> 4 & 0x3f)
                  << 0x10;
      uVar1 = *(uint3 *)(param_1 + 1);
      *(undefined *)((int)puVar8 + 3) = 4;
      puVar8[1] = (uint)uVar1;
                    /* Probable PsyQ macro: setSprt() */
      *(undefined *)((int)puVar8 + 7) = 100;
      uVar3 = 0x66;
      if (*(char *)((int)param_1 + 7) == '\0') {
        uVar3 = 100;
      }
      *(undefined *)((int)puVar8 + 7) = uVar3;
      iVar4 = DAT_80112dc0;
      *puVar8 = *(uint *)(*(short *)(*(int *)(DAT_80112dc0 + 0x3c) + 0xe) * 4 + param_2) | 0x4000000
      ;
      *(uint *)(*(short *)(*(int *)(iVar4 + 0x3c) + 0xe) * 4 + param_2) = (uint)puVar8 & 0xffffff;
    }
  }
  return param_1 + 7;
}



/* 800dfba8 */
/* unresolved. Purpose unresolved */


ushort * overlay_2_entry_800dfba8(ushort *param_1,int param_2)

{
  int iVar1;
  uint *puVar2;
  uint *puVar3;
  
  puVar3 = *(uint **)(DAT_80112dc0 + 4);
  *(uint **)(DAT_80112dc0 + 4) = puVar3 + 3;
  func_0x800ac7f8(puVar3,0,0,
                  (*(byte *)((int)param_1 + 7) & 3) << 5 | (int)((short)(param_1[1] & 0x100) >> 4) |
                  (*param_1 & 0x3ff) >> 6 | (int)(short)(param_1[1] & 0x200) << 2,0);
  iVar1 = DAT_80112dc0;
                    /* Probable PsyQ macro: addPrim(). */
  *puVar3 = *puVar3 & 0xff000000 |
            *(uint *)(*(short *)(*(int *)(DAT_80112dc0 + 0x3c) + 0xe) * 4 + param_2) & 0xffffff;
  puVar2 = (uint *)(*(short *)(*(int *)(iVar1 + 0x3c) + 0xe) * 4 + param_2);
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar3 & 0xffffff;
  return param_1 + 6;
}



/* 800dfcc8 */
/* unresolved. Purpose unresolved */


undefined4 * overlay_2_entry_800dfcc8(undefined4 *param_1,int param_2,int param_3)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  uint3 uVar5;
  undefined4 *puVar6;
  undefined uVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  short sVar11;
  uint uVar12;
  short sVar13;
  short sVar14;
  uint uVar15;
  short sVar16;
  uint *puVar17;
  int unaff_s2;
  uint uVar18;
  
  iVar8 = DAT_80112dc0;
  if ((*(short *)(param_1 + 6) == 0) ||
     (*(ushort *)((int)param_1 + 0x1a) ==
      (ushort)*(byte *)(*(int *)(DAT_80112dc0 + 0x5c) + (int)*(short *)(param_1 + 6)))) {
    puVar17 = *(uint **)(DAT_80112dc0 + 4);
    uVar18 = 0;
    *(uint **)(DAT_80112dc0 + 4) = puVar17 + 10;
    puVar6 = DAT_80112db4;
    cVar1 = *(char *)((int)param_1 + 7);
    if (cVar1 != -1) {
      uVar18 = (uint)*(byte *)((int)param_1 + 7);
    }
    *DAT_80112db4 = *param_1;
    puVar6[1] = param_1[5];
    iVar8 = (*(code *)(&PTR_FUN_8010aeac)[*(short *)(*(int *)(iVar8 + 0x3c) + 10)])();
    if (iVar8 != 0) {
      if (*(char *)((int)param_1 + 0x1e) == '\0') {
        unaff_s2 = 4;
      }
      else if (*(char *)((int)param_1 + 0x1e) == '\x01') {
        unaff_s2 = 2;
      }
      if (*(short *)(param_1 + 5) < 0) {
        iVar9 = (int)*(short *)(param_1 + 3);
        iVar8 = iVar9;
        if (iVar9 < 0) {
          iVar8 = iVar9 + 0x3f;
        }
        sVar11 = (short)((uint)((iVar9 + (iVar8 >> 6) * -0x40) * 0x10000) >> 0x10) * (short)unaff_s2
                 + -1;
      }
      else {
        iVar9 = (int)*(short *)(param_1 + 3);
        iVar8 = iVar9;
        if (iVar9 < 0) {
          iVar8 = iVar9 + 0x3f;
        }
        sVar11 = (short)((uint)((iVar9 + (iVar8 >> 6) * -0x40) * 0x10000) >> 0x10) * (short)unaff_s2
        ;
      }
      if (*(short *)((int)param_1 + 0x16) < 0) {
        iVar8 = (int)*(short *)((int)param_1 + 0xe);
        if (iVar8 < 0) {
          iVar8 = iVar8 + 0xff;
        }
        sVar14 = *(short *)((int)param_1 + 0xe) + (short)((uint)iVar8 >> 8) * -0x100 + -1;
      }
      else {
        iVar8 = (int)*(short *)((int)param_1 + 0xe);
        if (iVar8 < 0) {
          iVar8 = iVar8 + 0xff;
        }
        sVar14 = *(short *)((int)param_1 + 0xe) + (short)((uint)iVar8 >> 8) * -0x100;
      }
      sVar16 = (short)(*(short *)(param_1 + 4) * unaff_s2) + -1;
      if ((int)*(short *)(param_1 + 5) == *(short *)(param_1 + 4) * unaff_s2) {
        sVar16 = *(short *)(param_1 + 5);
      }
      sVar13 = *(short *)((int)param_1 + 0x12) + -1;
      if (*(short *)((int)param_1 + 0x16) == *(short *)((int)param_1 + 0x12)) {
        sVar13 = *(short *)((int)param_1 + 0x12);
      }
      if ((int)sVar11 + (int)sVar16 == 0x100) {
        sVar16 = sVar16 + -1;
      }
      if ((int)sVar14 + (int)sVar13 == 0x100) {
        sVar13 = sVar13 + -1;
      }
      uVar5 = *(uint3 *)(param_1 + 1);
      *(undefined *)((int)puVar17 + 3) = 9;
      puVar17[1] = (uint)uVar5;
                    /* Probable PsyQ macro: setPolyFT4() */
      *(undefined *)((int)puVar17 + 7) = 0x2c;
      uVar7 = 0x2e;
      if (cVar1 == -1) {
        uVar7 = 0x2c;
      }
      *(undefined *)((int)puVar17 + 7) = uVar7;
      uVar12 = (uint)sVar11;
      uVar15 = (int)sVar14 << 8;
                    /* Probable PsyQ macro: get/setClut(), with pattern: y << 6 | x >> 4 & 0x3f. */
      uVar10 = ((int)sVar14 + (int)sVar13) * 0x100;
      puVar17[3] = uVar12 | uVar15 |
                   ((int)*(short *)((int)param_1 + 10) << 6 | *(ushort *)(param_1 + 2) >> 4 & 0x3f)
                   << 0x10;
      bVar2 = *(byte *)((int)param_1 + 0x1e);
      uVar3 = *(ushort *)((int)param_1 + 0xe);
      uVar4 = *(ushort *)(param_1 + 3);
      puVar17[7] = uVar12 | uVar10;
      puVar17[9] = uVar12 + (int)sVar16 | uVar10;
      puVar17[5] = uVar12 + (int)sVar16 | uVar15 |
                   ((bVar2 & 3) << 7 | (uVar18 & 3) << 5 | (int)((short)(uVar3 & 0x100) >> 4) |
                    (uVar4 & 0x3ff) >> 6 | (int)(short)(uVar3 & 0x200) << 2) << 0x10;
      puVar6 = DAT_80112db4;
      puVar17[2] = ((int)*(short *)((int)DAT_80112db4 + 2) + (int)*(short *)(param_3 + 6)) * 0x10000
                   | (int)*(short *)DAT_80112db4 + (int)*(short *)(param_3 + 4) & 0xffffU;
      puVar17[4] = ((int)*(short *)((int)puVar6 + 2) + (int)*(short *)(param_3 + 6)) * 0x10000 |
                   (int)*(short *)puVar6 + (int)*(short *)(param_3 + 4) +
                   (int)*(short *)(puVar6 + 1) & 0xffffU;
      puVar17[6] = ((int)*(short *)((int)puVar6 + 2) + (int)*(short *)(param_3 + 6) +
                   (int)*(short *)((int)puVar6 + 6)) * 0x10000 |
                   (int)*(short *)puVar6 + (int)*(short *)(param_3 + 4) & 0xffffU;
      puVar17[8] = ((int)*(short *)((int)puVar6 + 2) + (int)*(short *)(param_3 + 6) +
                   (int)*(short *)((int)puVar6 + 6)) * 0x10000 |
                   (int)*(short *)puVar6 + (int)*(short *)(param_3 + 4) +
                   (int)*(short *)(puVar6 + 1) & 0xffffU;
      iVar8 = DAT_80112dc0;
      *puVar17 = *(uint *)(*(short *)(*(int *)(DAT_80112dc0 + 0x3c) + 0xe) * 4 + param_2) |
                 0x9000000;
      *(uint *)(*(short *)(*(int *)(iVar8 + 0x3c) + 0xe) * 4 + param_2) = (uint)puVar17 & 0xffffff;
    }
  }
  return param_1 + 8;
}


