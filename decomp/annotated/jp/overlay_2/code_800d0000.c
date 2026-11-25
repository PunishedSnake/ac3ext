/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800d0034 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_selector_image_ready_800d0034(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  *(undefined *)
   (_DAT_800bce60 +
    (uint)(byte)DAT_80112dd0[(uint)(byte)DAT_80112dd0[2] * 4 + (uint)(byte)DAT_80112dd0[3] + 0x204]
   + 0xd48) = 2;
  overlay_2_o2_flag_800def94(0x31,0);
  iVar1 = _DAT_800bce60;
  *(undefined4 *)(DAT_80112dd0 + 0x25c) = 0;
  if (*(int *)(iVar1 + 0x44) == 0) {
    puVar2 = (undefined4 *)func_0x80027338(*(undefined4 *)(_DAT_800bce50 + 0x60));
    overlay_2_o2_upload_pack_800ecda8(*puVar2);
    func_0x80027538(*puVar2);
    iVar1 = DAT_80112dc0;
    *(undefined4 *)(DAT_80112dd0 + 600) = 0;
    *(undefined *)(*(int *)(iVar1 + 0x5c) + 1) = 0;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 2) = 0;
    overlay_2_o2_fade_set_800dee08(3,0,0,0);
    overlay_2_o2_fade_set_800dee08(4,0,0,0);
    *DAT_80112dd0 = 4;
  }
  return;
}



/* 800d013c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_selector_variant_input_800d013c(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  
  uVar2 = (uint)(byte)DAT_80112dd0
                      [(uint)(byte)DAT_80112dd0[2] * 4 + (uint)(byte)DAT_80112dd0[3] + 0x204];
  iVar3 = *(int *)(&DAT_80109a90 + uVar2 * 0xc);
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 0;
  iVar3 = iVar3 + -1;
  uVar4 = (uint)((int)(uint)(byte)DAT_80112dd0[4] < iVar3) << 1;
  if ((byte)DAT_80112dd0[4] != 0) {
    uVar4 = uVar4 | 1;
  }
  overlay_2_o2_flag_800def94(0x31,uVar4);
  if (*(int *)(&DAT_80109a90 + uVar2 * 0xc) == 0) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 3) = 3;
  }
  else {
    overlay_2_o2_selector_strips_800cf6c0();
    iVar1 = DAT_80112dc0;
    if (((*(uint *)(_DAT_800bce60 + 300) & 2) != 0) && ((int)(uint)(byte)DAT_80112dd0[4] < iVar3)) {
      *(undefined4 *)(DAT_80112dd0 + 600) = 1;
      *(undefined *)(*(int *)(iVar1 + 0x5c) + 0x33) = 2;
      func_0x8002db4c(0x3d);
      DAT_80112dd0[4] = DAT_80112dd0[4] + '\x01';
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 2;
    }
    iVar3 = DAT_80112dc0;
    if (((*(uint *)(_DAT_800bce60 + 300) & 1) != 0) && (DAT_80112dd0[4] != '\0')) {
      *(undefined4 *)(DAT_80112dd0 + 600) = 2;
      *(undefined *)(*(int *)(iVar3 + 0x5c) + 0x33) = 1;
      func_0x8002db4c(0x3d);
      DAT_80112dd0[4] = DAT_80112dd0[4] + -1;
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 1;
    }
    iVar3 = overlay_2_o2_fade_state_800dee84(5);
    if (iVar3 == 0) {
      overlay_2_o2_fade_set_800dee08(5,1,0,10);
    }
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) =
         (&DAT_80109a94)[(uint)(byte)DAT_80112dd0[4] * 2 + uVar2 * 0xc];
    if (((&DAT_80109a94)[(uint)(byte)DAT_80112dd0[4] * 2 + uVar2 * 0xc] != '\0') &&
       (iVar3 = overlay_2_o2_fade_state_800dee84(3), iVar3 == 0)) {
      overlay_2_o2_fade_set_800dee08(3,1,0,10);
      *(undefined4 *)(DAT_80112dd0 + 0x25c) = 1;
    }
    iVar3 = uVar2 * 0xc + 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 2) =
         (&DAT_80109a94)[(uint)(byte)DAT_80112dd0[4] * 2 + iVar3];
    if (((&DAT_80109a94)[(uint)(byte)DAT_80112dd0[4] * 2 + iVar3] != '\0') &&
       (iVar3 = overlay_2_o2_fade_state_800dee84(4), iVar3 == 0)) {
      overlay_2_o2_fade_set_800dee08(4,1,0,10);
      *(undefined4 *)(DAT_80112dd0 + 0x25c) = 2;
    }
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 3) = DAT_80112dd0[0x25c];
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    func_0x8002db4c(0x3b);
    *DAT_80112dd0 = 5;
  }
  return;
}



/* 800d04f4 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_selector_screen_reset_800d04f4(void)

{
  *DAT_80112dd0 = 0;
  overlay_2_o2_entry_reset_800deca8(0,3);
  overlay_2_o2_group_set_800dedf0(0,0xb);
  overlay_2_o2_fade_set_800dee08(5,0,0,0);
  overlay_2_o2_fade_set_800dee08(3,0,0,0);
  overlay_2_o2_fade_set_800dee08(4,0,0,0);
  overlay_2_o2_flag_800def94(1,*(byte *)(DAT_80112dc4 + 0x7e) + 1);
  return;
}



/* 800d0588 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_selector_allocate_800d0588(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = DAT_80112dc4;
  iVar1 = _DAT_800bce60;
  iVar2 = *(int *)(DAT_80112dc4 + 0x270) + 1;
  *(int *)(DAT_80112dc4 + 0x270) = iVar2;
  if (1 < iVar2) {
    *(undefined4 *)(iVar3 + 0x270) = 0;
    DAT_80112dd0 = (undefined *)func_0x80027410(0x260);
    *DAT_80112dd0 = 0;
    DAT_80112dd0[1] = 0;
    DAT_80112dd0[3] = 0;
    DAT_80112dd0[2] = 0;
    *(undefined *)(DAT_80112dc4 + 0x7d) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 5) = 0;
    overlay_2_o2_entry_reset_800deca8(0,3);
    overlay_2_o2_group_set_800dedf0(0,0xb);
    iVar3 = 0;
    *(undefined4 *)(DAT_80112dd0 + 0x254) = 0;
    do {
      DAT_80112dd0[iVar3 + 0x204] = 0;
      if (*(char *)(iVar1 + 0xd48 + iVar3) != '\0') {
        DAT_80112dd0[*(int *)(DAT_80112dd0 + 0x254) + 0x204] = (char)iVar3;
        *(int *)(DAT_80112dd0 + 0x254) = *(int *)(DAT_80112dd0 + 0x254) + 1;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < 0x4f);
    overlay_2_o2_selector_image_column_800cf564(DAT_80112dd0[2]);
    overlay_2_o2_selector_palette_800cf640(DAT_80112dd0[3]);
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x32) = 0;
    iVar3 = 0;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 0;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x34) = 0;
    do {
      if (iVar3 < *(int *)(DAT_80112dd0 + 0x254)) {
        *(undefined *)(iVar3 + *(int *)(DAT_80112dc0 + 0x5c) + 0x35) =
             *(undefined *)(iVar1 + 0xd48 + (uint)(byte)DAT_80112dd0[iVar3 + 0x204]);
        *(undefined *)(iVar3 + *(int *)(DAT_80112dc0 + 0x5c) + 0x39) = 1;
      }
      else {
        *(undefined *)(iVar3 + *(int *)(DAT_80112dc0 + 0x5c) + 0x35) = 0;
        *(undefined *)(iVar3 + *(int *)(DAT_80112dc0 + 0x5c) + 0x39) = 0;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < 4);
  }
  return;
}



/* 800d07c0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_selector_dispatch_800d07c0(void)

{
  byte *pbVar1;
  
  pbVar1 = DAT_80112dd0;
  *(byte **)(DAT_80112dd0 + 0x200) = DAT_80112dd0 + *(int *)(_DAT_800bce60 + 4) * 0xfc + 8;
  (*(code *)(&PTR_FUN_80109d78)[*pbVar1])();
  return;
}



/* 800d0828 */
/* upstream candidate. body: return; */


void overlay_2_o2_selector_idle_800d0828(void)

{
  return;
}



/* 800d0830 */
/* upstream candidate. loop */


void overlay_2_o2_panel_image_column_800d0830(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = *(int *)(DAT_80112db8 + 0xb8);
  iVar1 = iVar2;
  if (iVar2 < 0) {
    iVar1 = iVar2 + 3;
  }
  iVar4 = 4;
  if (iVar1 >> 2 <= param_1) {
    iVar4 = iVar2 + (iVar1 >> 2) * -4;
  }
  iVar1 = 0;
  if (0 < iVar4) {
    iVar2 = 0x154;
    do {
      iVar3 = iVar1 + param_1 * 4;
      iVar1 = iVar1 + 1;
      overlay_2_o2_upload_tim_positioned_800ed000(*(undefined4 *)
                    ((uint)*(byte *)(DAT_80112db8 + iVar3 + 4) * 4 + *(int *)(DAT_80112dc4 + 0x1d4)
                    + -0x68),0x3c0,iVar2,0x180,6);
      overlay_2_o2_upload_tim_positioned_800ed000(*(undefined4 *)
                    ((uint)(byte)(&DAT_80109e2d)[(uint)*(byte *)(DAT_80112db8 + iVar3 + 4) * 8] * 4
                    + *(int *)(DAT_80112dc4 + 0x1d8)),0x3e0,iVar2,0x180,6);
      iVar2 = iVar2 + 0x12;
    } while (iVar1 < iVar4);
  }
  return;
}



/* 800d0838 */
/* unresolved. loop */


void overlay_2_entry_800d0838(int param_1,int param_2)

{
  int in_v0;
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = *(int *)(in_v0 + 0xb8);
  iVar1 = iVar2;
  if (iVar2 < 0) {
    iVar1 = iVar2 + 3;
  }
  iVar4 = 4;
  if (iVar1 >> 2 <= param_1) {
    iVar4 = iVar2 + (iVar1 >> 2) * -4;
  }
  iVar1 = 0;
  if (0 < iVar4) {
    iVar2 = 0x154;
    do {
      iVar3 = iVar1 + param_1 * 4;
      iVar1 = iVar1 + 1;
      overlay_2_o2_upload_tim_positioned_800ed000(*(undefined4 *)
                    ((uint)*(byte *)(*(int *)(param_2 + 0x2db8) + iVar3 + 4) * 4 +
                     *(int *)(DAT_80112dc4 + 0x1d4) + -0x68),0x3c0,iVar2,0x180,6);
      overlay_2_o2_upload_tim_positioned_800ed000(*(undefined4 *)
                    ((uint)(byte)(&DAT_80109e2d)
                                 [(uint)*(byte *)(*(int *)(param_2 + 0x2db8) + iVar3 + 4) * 8] * 4 +
                    *(int *)(DAT_80112dc4 + 0x1d8)),0x3e0,iVar2,0x180,6);
      iVar2 = iVar2 + 0x12;
    } while (iVar1 < iVar4);
  }
  return;
}



/* 800d0970 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_panel_palette_800d0970(int param_1)

{
  overlay_2_o2_upload_tim_positioned_800ed000(*(undefined4 *)
                ((uint)(byte)(&DAT_80109e2d)
                             [(uint)*(byte *)(DAT_80112db8 +
                                              param_1 + (uint)*(byte *)(DAT_80112db8 + 2) * 4 + 4) *
                              8] * 4 + *(int *)(DAT_80112dc4 + 0x1dc)),0x3c0,0x100,0x300,1);
  return;
}



/* 800d09e8 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * overlay_2_o2_panel_setup_800d09e8(void)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  int iVar4;
  
  iVar4 = DAT_80112dc4;
  iVar1 = _DAT_800bce60;
  iVar2 = *(int *)(DAT_80112dc4 + 0x270) + 1;
  *(int *)(DAT_80112dc4 + 0x270) = iVar2;
  puVar3 = DAT_80112db8;
  if (iVar2 < 2) {
    puVar3 = (undefined *)0x0;
  }
  else {
    *(undefined4 *)(iVar4 + 0x270) = 0;
    *(undefined2 *)(iVar4 + 0x1c6) = 0;
    *puVar3 = 0;
    DAT_80112db8[1] = 0;
    DAT_80112db8[3] = 0;
    DAT_80112db8[2] = 0;
    *(undefined *)(DAT_80112dc4 + 0x7d) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 5) = 1;
    overlay_2_o2_entry_reset_800deca8(0,3);
    overlay_2_o2_group_set_800dedf0(0,0xb);
    iVar4 = 0x1a;
    *(undefined4 *)(DAT_80112db8 + 0xb8) = 0;
    do {
      if (*(char *)(_DAT_800bce60 + iVar4 + 0xd98) != '\0') {
        DAT_80112db8[*(int *)(DAT_80112db8 + 0xb8) + 4] = (char)iVar4;
        *(int *)(DAT_80112db8 + 0xb8) = *(int *)(DAT_80112db8 + 0xb8) + 1;
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < 0xaf);
    overlay_2_o2_panel_image_column_800d0830(DAT_80112db8[2]);
    overlay_2_o2_panel_palette_800d0970(DAT_80112db8[3]);
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x32) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 0;
    iVar4 = 0;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x34) = 0;
    do {
      if (iVar4 < *(int *)(DAT_80112db8 + 0xb8)) {
        *(undefined *)(iVar4 + *(int *)(DAT_80112dc0 + 0x5c) + 0x35) =
             *(undefined *)(iVar1 + 0xd98 + (uint)(byte)DAT_80112db8[iVar4 + 4]);
        *(undefined *)(iVar4 + *(int *)(DAT_80112dc0 + 0x5c) + 0x39) = 2;
      }
      else {
        *(undefined *)(iVar4 + *(int *)(DAT_80112dc0 + 0x5c) + 0x35) = 0;
        *(undefined *)(iVar4 + *(int *)(DAT_80112dc0 + 0x5c) + 0x39) = 0;
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < 4);
    overlay_2_o2_flag_800def94(0x31,0);
    puVar3 = &DAT_80110000;
    DAT_80112dd4 = 0;
  }
  return puVar3;
}



/* 800d0c34 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_panel_grid_input_800d0c34(void)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  
  iVar2 = func_0x8002b528();
  overlay_2_o2_group_set_800dedf0(0,0xb);
  iVar4 = DAT_80112dd4 + -1;
  if (DAT_80112dd4 == 0) {
    iVar4 = *(int *)(DAT_80112db8 + 0xb8) + -1;
    uVar6 = 0;
    if (iVar4 < 0) {
      iVar4 = *(int *)(DAT_80112db8 + 0xb8) + 2;
    }
    if ((int)(uint)*(byte *)(DAT_80112db8 + 2) < iVar4 >> 2) {
      uVar6 = 2;
    }
    if (*(byte *)(DAT_80112db8 + 2) != 0) {
      uVar6 = uVar6 | 1;
    }
    overlay_2_o2_flag_800def94(0x31,uVar6);
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 0;
    iVar4 = DAT_80112dd4;
  }
  DAT_80112dd4 = iVar4;
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) {
    bVar1 = *(byte *)(DAT_80112db8 + 3);
    if ((int)((uint)bVar1 + (uint)*(byte *)(DAT_80112db8 + 2) * 4) <
        *(int *)(DAT_80112db8 + 0xb8) + -1) {
      if (bVar1 < 3) {
        *(byte *)(DAT_80112db8 + 3) = bVar1 + 1;
      }
      else {
        *(undefined *)(DAT_80112db8 + 3) = 0;
        *(char *)(DAT_80112db8 + 2) = *(char *)(DAT_80112db8 + 2) + '\x01';
        overlay_2_o2_panel_image_column_800d0830(*(undefined *)(DAT_80112db8 + 2));
        *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 2;
        DAT_80112dd4 = 0xc;
      }
      func_0x8002db4c(0x3d);
      overlay_2_o2_panel_palette_800d0970(*(undefined *)(DAT_80112db8 + 3));
    }
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
    if (*(char *)(DAT_80112db8 + 3) == '\0') {
      if (*(char *)(DAT_80112db8 + 2) == '\0') goto LAB_800d0e6c;
      *(undefined *)(DAT_80112db8 + 3) = 3;
      *(char *)(DAT_80112db8 + 2) = *(char *)(DAT_80112db8 + 2) + -1;
      overlay_2_o2_panel_image_column_800d0830(*(undefined *)(DAT_80112db8 + 2));
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 1;
      DAT_80112dd4 = 0xc;
    }
    else {
      *(char *)(DAT_80112db8 + 3) = *(char *)(DAT_80112db8 + 3) + -1;
    }
    func_0x8002db4c(0x3d);
    overlay_2_o2_panel_palette_800d0970(*(undefined *)(DAT_80112db8 + 3));
  }
LAB_800d0e6c:
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 0x200) != 0) {
    iVar4 = *(int *)(DAT_80112db8 + 0xb8) + -1;
    if (iVar4 < 0) {
      iVar4 = *(int *)(DAT_80112db8 + 0xb8) + 2;
    }
    if ((int)(uint)*(byte *)(DAT_80112db8 + 2) < iVar4 >> 2) {
      *(byte *)(DAT_80112db8 + 2) = *(byte *)(DAT_80112db8 + 2) + 1;
      iVar4 = *(int *)(DAT_80112db8 + 0xb8);
      if (iVar4 <= (int)((uint)*(byte *)(DAT_80112db8 + 2) * 4 + (uint)*(byte *)(DAT_80112db8 + 3)))
      {
        iVar5 = iVar4 + -1;
        iVar3 = iVar5;
        if (iVar5 < 0) {
          iVar3 = iVar4 + 2;
        }
        *(char *)(DAT_80112db8 + 3) = (char)iVar5 + (char)(iVar3 >> 2) * -4;
      }
      overlay_2_o2_panel_image_column_800d0830(*(undefined *)(DAT_80112db8 + 2));
      overlay_2_o2_panel_palette_800d0970(*(undefined *)(DAT_80112db8 + 3));
      func_0x8002db4c(0x3d);
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 2;
      DAT_80112dd4 = 0xc;
    }
  }
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 0x100) != 0) && (*(char *)(DAT_80112db8 + 2) != '\0')) {
    *(char *)(DAT_80112db8 + 2) = *(char *)(DAT_80112db8 + 2) + -1;
    overlay_2_o2_panel_image_column_800d0830(*(undefined *)(DAT_80112db8 + 2));
    overlay_2_o2_panel_palette_800d0970(*(undefined *)(DAT_80112db8 + 3));
    func_0x8002db4c(0x3d);
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 1;
    DAT_80112dd4 = 0xc;
  }
  if ((((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
      ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) && (iVar2 != 1)) {
    overlay_2_o2_fade_set_800dee08(1,0,0,0);
    overlay_2_o2_fade_set_800dee08(2,0,0,0);
    overlay_2_o2_fade_set_800dee08(3,0,0,0);
    overlay_2_o2_fade_set_800dee08(4,0,0,0);
    overlay_2_o2_fade_set_800dee08(5,0,0,0);
    overlay_2_o2_flag_800def94(0x30,1);
    iVar3 = DAT_80112dc4;
    iVar4 = DAT_80112db8;
    *(undefined2 *)(DAT_80112dc4 + 0x86) = 0;
    bVar1 = *(byte *)(iVar4 + (uint)*(byte *)(iVar4 + 3) + (uint)*(byte *)(iVar4 + 2) * 4 + 4);
    *(undefined *)(iVar3 + 0x7d) = 4;
    *(ushort *)(iVar3 + 0x124) = (ushort)bVar1;
  }
  if ((((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
      ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) && (iVar2 != 1)) {
    *(undefined *)(DAT_80112dc4 + 0x7d) = 5;
    *(undefined2 *)(DAT_80112dc4 + 0x86) = 0;
  }
  iVar2 = 0;
  iVar4 = _DAT_800bce60 + 0xd98;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x34) = *(undefined *)(DAT_80112db8 + 3);
  do {
    iVar3 = iVar2 + (uint)*(byte *)(DAT_80112db8 + 2) * 4;
    if (iVar3 < *(int *)(DAT_80112db8 + 0xb8)) {
      *(undefined *)(iVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 0x35) =
           *(undefined *)(iVar4 + (uint)*(byte *)(DAT_80112db8 + iVar3 + 4));
      *(undefined *)(iVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 0x39) = 2;
    }
    else {
      *(undefined *)(iVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 0x35) = 0;
      *(undefined *)(iVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 0x39) = 0;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  return;
}



/* 800d1214 */
/* upstream candidate. body: (*(code *)(&PTR_FUN_8010ba98)[*(short *)(DAT_80112dc4 + 0x86)])(); return; */


void overlay_2_o2_brief_setup_dispatch_800d1214(void)

{
  (*(code *)(&PTR_FUN_8010ba98)[*(short *)(DAT_80112dc4 + 0x86)])();
  return;
}



/* 800d1258 */
/* upstream candidate. body: (*(code *)(&PTR_FUN_8010b9f0)[*(short *)(DAT_80112dc4 + 0x86)])(); return; */


void overlay_2_o2_brief_disc_dispatch_800d1258(void)

{
  (*(code *)(&PTR_FUN_8010b9f0)[*(short *)(DAT_80112dc4 + 0x86)])();
  return;
}



/* 800d129c */
/* upstream candidate. body: (*(code *)(&PTR_FUN_8010ba08)[*(short *)(DAT_80112dc4 + 0x86)])(); return; */


void overlay_2_o2_brief_resume_dispatch_800d129c(void)

{
  (*(code *)(&PTR_FUN_8010ba08)[*(short *)(DAT_80112dc4 + 0x86)])();
  return;
}



/* 800d12e0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_panel_loader_tick_800d12e0(void)

{
  if (*(short *)(DAT_80112dc4 + 0x1c6) == 3) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x32) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 0;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x34) = *(undefined *)(DAT_80112db8 + 3);
    overlay_2_o2_panel_image_column_800d0830(*(undefined *)(DAT_80112db8 + 2));
    overlay_2_o2_panel_palette_800d0970(*(undefined *)(DAT_80112db8 + 3));
    *(undefined *)(DAT_80112dc4 + 0x7d) = 1;
    overlay_2_o2_group_set_800dedf0(0,0xb);
    overlay_2_o2_fade_set_800dee08(1,1,0,0x78);
    overlay_2_o2_flag_800def94(0x32,1);
    *(undefined *)(_DAT_800bce60 + 0x95e) = 0;
    overlay_2_o2_flag_800def94(1,*(byte *)(DAT_80112dc4 + 0x7e) + 1);
  }
  (*(code *)(&PTR_FUN_8010984c)[*(short *)(DAT_80112dc4 + 0x1c6)])(0);
  return;
}



/* 800d1410 */
/* upstream candidate. body: return; */


void overlay_2_o2_frontend_idle_800d1410(void)

{
  return;
}



/* 800d1418 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_frontend_archive_fourth_800d1418(void)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(_DAT_800bce50 + 0x60) = 0x7c;
  uVar1 = func_0x8002c63c(iVar2,1);
  uVar1 = func_0x80027410(uVar1);
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(_DAT_800bce60 + 0x44) = 1;
  func_0x8002c82c(iVar2,1,uVar1,0x8009b904);
  *(short *)(DAT_80112dc4 + 0x1c6) = *(short *)(DAT_80112dc4 + 0x1c6) + 1;
  return;
}



/* 800d14a0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_frontend_request_ready_800d14a0(void)

{
  if (*(int *)(_DAT_800bce60 + 0x44) != 1) {
    *(undefined2 *)(DAT_80112dc4 + 0x1c6) = 0;
  }
  return;
}



/* 800d14d0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_frontend_archive_fifth_800d14d0(void)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(_DAT_800bce50 + 0x60) = 0x7d;
  uVar1 = func_0x8002c63c(iVar2,1);
  uVar1 = func_0x80027410(uVar1);
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(_DAT_800bce60 + 0x44) = 1;
  func_0x8002c82c(iVar2,1,uVar1,0x8009b904);
  *(short *)(DAT_80112dc4 + 0x1c6) = *(short *)(DAT_80112dc4 + 0x1c6) + 1;
  return;
}



/* 800d1558 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_frontend_secondary_ready_800d1558(void)

{
  if (*(int *)(_DAT_800bce60 + 0x44) != 1) {
    *(undefined2 *)(DAT_80112dc4 + 0x1c6) = 0;
  }
  return;
}



/* 800d1588 */
/* upstream candidate. Purpose unresolved */


uint * overlay_2_o2_metadata_quad_800d1588(short param_1,short param_2,ushort *param_3,uint param_4,uint *param_5)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  int iVar4;
  int iVar5;
  
  *(undefined *)((int)param_5 + 3) = 9;
                    /* Probable PsyQ macro: setPolyFT4() + setSemiTrans(polyFT4, 1) */
  *(undefined *)((int)param_5 + 7) = 0x2e;
  *(short *)(param_5 + 2) = param_1;
  *(short *)((int)param_5 + 10) = param_2;
  uVar2 = param_3[2];
  *(short *)(param_5 + 6) = param_1;
  *(short *)((int)param_5 + 0x12) = param_2;
  *(ushort *)(param_5 + 4) = uVar2 + param_1 + -1;
  *(ushort *)((int)param_5 + 0x1a) = param_3[3] + param_2 + -1;
  *(ushort *)(param_5 + 8) = param_3[2] + param_1 + -1;
  *(ushort *)((int)param_5 + 0x22) = param_3[3] + param_2 + -1;
  iVar5 = (int)(short)*param_3;
  iVar4 = iVar5;
  if (iVar5 < 0) {
    iVar4 = iVar5 + 0x3f;
  }
  *(char *)(param_5 + 3) = (char)((iVar5 + (iVar4 >> 6) * -0x40) * 0x10000 >> 0xe);
  *(char *)((int)param_5 + 0xd) = (char)param_3[1];
  iVar5 = (int)(short)*param_3;
  iVar4 = iVar5;
  if (iVar5 < 0) {
    iVar4 = iVar5 + 0x3f;
  }
  *(char *)(param_5 + 5) =
       (char)((iVar5 + (iVar4 >> 6) * -0x40) * 0x10000 >> 0xe) + *(char *)(param_3 + 2) + -1;
  *(char *)((int)param_5 + 0x15) = (char)param_3[1];
  iVar5 = (int)(short)*param_3;
  iVar4 = iVar5;
  if (iVar5 < 0) {
    iVar4 = iVar5 + 0x3f;
  }
  *(char *)(param_5 + 7) = (char)((iVar5 + (iVar4 >> 6) * -0x40) * 0x10000 >> 0xe);
  *(char *)((int)param_5 + 0x1d) = (char)param_3[1] + *(char *)(param_3 + 3) + -1;
  iVar5 = (int)(short)*param_3;
  iVar4 = iVar5;
  if (iVar5 < 0) {
    iVar4 = iVar5 + 0x3f;
  }
  *(char *)(param_5 + 9) =
       (char)((iVar5 + (iVar4 >> 6) * -0x40) * 0x10000 >> 0xe) + *(char *)(param_3 + 2) + -1;
  uVar2 = param_3[1];
  cVar1 = *(char *)(param_3 + 3);
  *(undefined *)(param_5 + 1) = 0x80;
  *(undefined *)((int)param_5 + 5) = 0x80;
  *(undefined *)((int)param_5 + 6) = 0x80;
  *(char *)((int)param_5 + 0x25) = (char)uVar2 + cVar1 + -1;
  uVar2 = param_3[1];
  uVar3 = *param_3;
  *(undefined2 *)((int)param_5 + 0xe) = 0x55a;
  iVar4 = DAT_80112dc4;
  *(ushort *)((int)param_5 + 0x16) =
       (ushort)((param_4 & 3) << 5) | (short)(uVar2 & 0x100) >> 4 | (ushort)((uVar3 & 0x3ff) >> 6) |
       (ushort)((uVar2 & 0x200) << 2);
                    /* Probable PsyQ macro: addPrim(). */
  *param_5 = *param_5 & 0xff000000 | *(uint *)(*(int *)(iVar4 + 8) + 4) & 0xffffff;
  iVar4 = *(int *)(iVar4 + 8);
  *(uint *)(iVar4 + 4) = *(uint *)(iVar4 + 4) & 0xff000000 | (uint)param_5 & 0xffffff;
  return param_5 + 10;
}



/* 800d180c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_dialog_preset_full_800d180c(void)

{
  int iVar1;
  
  iVar1 = DAT_80112ddc;
  *(undefined *)(DAT_80112ddc + 0x24) = 4;
  *(undefined *)(iVar1 + 0x25) = 7;
  *(undefined *)(iVar1 + 0x27) = 0xb;
  *(undefined *)(iVar1 + 0x29) = 9;
  *(undefined *)(iVar1 + 0x2a) = 0x14;
  *(undefined *)(iVar1 + 0x2b) = 5;
  *(undefined *)(iVar1 + 0x2c) = 6;
  *(undefined *)(iVar1 + 0x2d) = 0xe;
  *(undefined *)(iVar1 + 0x2f) = 0xc;
  *(undefined *)(iVar1 + 0x2e) = 0x10;
  *(undefined *)(iVar1 + 0x30) = 0xd;
  *(undefined *)(iVar1 + 0x31) = 0x12;
  *(undefined *)(iVar1 + 0x26) = 8;
  *(undefined *)(iVar1 + 0x28) = 10;
  *(undefined *)(iVar1 + 0x32) = 0x13;
  iVar1 = DAT_80112ddc;
  *(undefined *)(DAT_80112ddc + 0x84) = 0;
  *(undefined *)(iVar1 + 0x85) = 2;
  *(undefined *)(iVar1 + 0x86) = 8;
  *(undefined *)(iVar1 + 0x87) = 10;
  iVar1 = DAT_80112ddc;
  *(undefined *)(DAT_80112ddc + 0x9c) = 1;
  *(undefined *)(iVar1 + 0x9d) = 0;
  *(undefined *)(iVar1 + 0x9e) = 0;
  *(undefined *)(iVar1 + 0x9f) = 0;
  *(undefined *)(DAT_80112ddc + 0xb5) = 1;
  *(undefined *)(DAT_80112ddc + 0xb4) = 1;
  return;
}



/* 800d18e4 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_dialog_preset_first_800d18e4(void)

{
  int iVar1;
  
  iVar1 = DAT_80112ddc;
  *(undefined *)(DAT_80112ddc + 0x34) = 0x14;
  *(undefined *)(iVar1 + 0x35) = 0xe;
  *(undefined *)(iVar1 + 0x37) = 5;
  *(undefined *)(iVar1 + 0x38) = 4;
  *(undefined *)(iVar1 + 0x3c) = 0xd;
  *(undefined *)(iVar1 + 0x3d) = 0x10;
  *(undefined *)(iVar1 + 0x3e) = 7;
  *(undefined *)(iVar1 + 0x36) = 1;
  *(undefined *)(iVar1 + 0x39) = 0;
  *(undefined *)(iVar1 + 0x3a) = 0x14;
  *(undefined *)(iVar1 + 0x3b) = 0x14;
  *(undefined *)(iVar1 + 0x3f) = 0xc;
  *(undefined *)(iVar1 + 0x40) = 6;
  *(undefined *)(iVar1 + 0x41) = 0x14;
  *(undefined *)(iVar1 + 0x42) = 0x14;
  iVar1 = DAT_80112ddc;
  *(undefined *)(DAT_80112ddc + 0x88) = 0xc;
  *(undefined *)(iVar1 + 0x89) = 0xc;
  *(undefined *)(iVar1 + 0x8a) = 0xc;
  *(undefined *)(iVar1 + 0x8b) = 2;
  iVar1 = DAT_80112ddc;
  *(undefined *)(DAT_80112ddc + 0xa0) = 0;
  *(undefined *)(iVar1 + 0xa1) = 0;
  *(undefined *)(iVar1 + 0xa2) = 0;
  *(undefined *)(iVar1 + 0xa3) = 0;
  *(undefined *)(DAT_80112ddc + 0xb5) = 1;
  *(undefined *)(DAT_80112ddc + 0xb4) = 1;
  return;
}



/* 800d19a8 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_dialog_preset_second_800d19a8(void)

{
  int iVar1;
  
  iVar1 = DAT_80112ddc;
  *(undefined *)(DAT_80112ddc + 0x44) = 4;
  *(undefined *)(iVar1 + 0x45) = 7;
  *(undefined *)(iVar1 + 0x47) = 3;
  *(undefined *)(iVar1 + 0x48) = 2;
  *(undefined *)(iVar1 + 0x4b) = 5;
  *(undefined *)(iVar1 + 0x4c) = 6;
  *(undefined *)(iVar1 + 0x4d) = 0xe;
  *(undefined *)(iVar1 + 0x4f) = 0xc;
  *(undefined *)(iVar1 + 0x4e) = 0x10;
  *(undefined *)(iVar1 + 0x50) = 0xd;
  *(undefined *)(iVar1 + 0x46) = 1;
  *(undefined *)(iVar1 + 0x49) = 0;
  *(undefined *)(iVar1 + 0x4a) = 0x14;
  *(undefined *)(iVar1 + 0x51) = 0x14;
  *(undefined *)(iVar1 + 0x52) = 0x13;
  *(undefined *)(DAT_80112ddc + 0xb5) = 1;
  *(undefined *)(DAT_80112ddc + 0xb4) = 1;
  return;
}



/* 800d1a3c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_dialog_preset_third_800d1a3c(void)

{
  int iVar1;
  
  iVar1 = DAT_80112ddc;
  *(undefined *)(DAT_80112ddc + 0x54) = 0x14;
  *(undefined *)(iVar1 + 0x56) = 8;
  *(undefined *)(iVar1 + 0x57) = 0xb;
  *(undefined *)(iVar1 + 0x58) = 10;
  *(undefined *)(iVar1 + 0x59) = 9;
  *(undefined *)(iVar1 + 0x5d) = 0x10;
  *(undefined *)(iVar1 + 0x5f) = 0xe;
  *(undefined *)(iVar1 + 0x5e) = 0xd;
  *(undefined *)(iVar1 + 0x60) = 0xc;
  *(undefined *)(iVar1 + 0x55) = 0x14;
  *(undefined *)(iVar1 + 0x5a) = 0x14;
  *(undefined *)(iVar1 + 0x5b) = 0x14;
  *(undefined *)(iVar1 + 0x5c) = 0x14;
  *(undefined *)(iVar1 + 0x61) = 0x14;
  *(undefined *)(iVar1 + 0x62) = 0x13;
  iVar1 = DAT_80112ddc;
  *(undefined *)(DAT_80112ddc + 0x90) = 6;
  *(undefined *)(iVar1 + 0x91) = 4;
  *(undefined *)(iVar1 + 0x92) = 0;
  *(undefined *)(iVar1 + 0x93) = 2;
  iVar1 = DAT_80112ddc;
  *(undefined *)(DAT_80112ddc + 0xa8) = 0;
  *(undefined *)(iVar1 + 0xa9) = 0;
  *(undefined *)(iVar1 + 0xaa) = 1;
  *(undefined *)(iVar1 + 0xab) = 0;
  *(undefined *)(DAT_80112ddc + 0xb5) = 1;
  *(undefined *)(DAT_80112ddc + 0xb4) = 1;
  return;
}



/* 800d1b04 */
/* upstream candidate. visible returns 0, 1, 2, 3, 0xffffffff */


undefined4 overlay_2_o2_selection_bit_index_800d1b04(uint param_1)

{
  undefined4 uVar1;
  
  if ((param_1 & 1) != 0) {
    return 0;
  }
  if ((param_1 & 2) != 0) {
    return 1;
  }
  if ((param_1 & 4) != 0) {
    return 2;
  }
  if ((param_1 & 8) != 0) {
    return 3;
  }
  uVar1 = 4;
  if (((param_1 & 0x10) == 0) && (uVar1 = 5, (param_1 & 0x20) == 0)) {
    return 0xffffffff;
  }
  return uVar1;
}



/* 800d1b6c */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_campaign_presets_800d1b6c(void)

{
  byte bVar1;
  int iVar2;
  undefined *puVar3;
  undefined uVar4;
  ushort *puVar5;
  undefined *puVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  byte *pbVar14;
  int iVar15;
  
  iVar2 = overlay_2_o2_selection_bit_index_800d1b04(*(undefined4 *)(_DAT_800bce60 + 0x124));
  pbVar14 = &DAT_8010a520;
  iVar15 = 0x15c;
  iVar13 = 0;
  do {
    iVar10 = 0xe;
    iVar12 = DAT_80112ddc + (uint)*pbVar14 * 0x10 + 0x24;
    puVar3 = (undefined *)(iVar12 + 0xe);
    do {
      *puVar3 = 0x14;
      iVar10 = iVar10 + -1;
      puVar3 = puVar3 + -1;
    } while (-1 < iVar10);
    iVar10 = 0xb;
    do {
      iVar8 = 0;
      puVar5 = &DAT_8010a540;
      do {
        if ((*puVar5 & *(ushort *)(_DAT_800bce60 + iVar10 * 2 + iVar13 + 0x15c)) != 0) {
          *(undefined *)(iVar12 + iVar8) = *(undefined *)(iVar10 + -0x7fef5b03);
        }
        iVar8 = iVar8 + 1;
        puVar5 = puVar5 + 1;
      } while (iVar8 < 0xf);
      iVar10 = iVar10 + 1;
    } while (iVar10 < 0x1f);
    iVar12 = 3;
    iVar10 = _DAT_800bce60 + iVar15;
    iVar8 = DAT_80112ddc + (uint)*pbVar14 * 4 + 0x84;
    puVar6 = (undefined *)(DAT_80112ddc + (uint)*pbVar14 * 4 + 0x9c);
    puVar3 = (undefined *)(iVar8 + 3);
    do {
      *puVar3 = 0xc;
      iVar12 = iVar12 + -1;
      puVar3 = puVar3 + -1;
    } while (-1 < iVar12);
    iVar12 = 0;
    do {
      iVar9 = 0;
      iVar11 = iVar12 << 1;
      puVar3 = puVar6;
      puVar5 = &DAT_8010a560;
      do {
        if (*puVar5 == (ushort)*(byte *)(iVar10 + iVar12 + 0x52)) {
          *(char *)(iVar8 + iVar9) = (char)iVar11;
          if (iVar11 == 6) {
            if ((*(ushort *)(iVar10 + 0x50) & 8) == 0) {
              *puVar3 = 1;
            }
            else {
LAB_800d1d68:
              *puVar3 = 0;
            }
          }
          else if (iVar11 < 7) {
            if (iVar11 == 0) {
              if ((*(ushort *)(iVar10 + 0x50) & 4) != 0) goto LAB_800d1d68;
              *puVar3 = 1;
            }
          }
          else if (iVar11 == 8) {
            if ((*(ushort *)(iVar10 + 0x50) & 0x10) == 0) goto LAB_800d1d68;
            *puVar3 = 1;
          }
        }
        puVar3 = puVar3 + 1;
        iVar9 = iVar9 + 1;
        puVar5 = puVar5 + 1;
      } while (iVar9 < 4);
      iVar12 = iVar12 + 1;
    } while (iVar12 < 6);
    if ((*(ushort *)(iVar10 + 0x50) & 2) == 0) {
      if ((*(ushort *)(iVar10 + 0x50) & 1) == 0) {
        bVar1 = *pbVar14;
        uVar4 = 1;
      }
      else {
        bVar1 = *pbVar14;
        uVar4 = 2;
      }
      *(undefined *)(DAT_80112ddc + (uint)bVar1 + 0x15) = uVar4;
    }
    else {
      *(undefined *)(DAT_80112ddc + (uint)*pbVar14 + 0x15) = 0;
    }
    pbVar14 = pbVar14 + 1;
    iVar15 = iVar15 + 0x5c;
    iVar13 = iVar13 + 0x5c;
    if (-0x7fef5adc < (int)pbVar14) {
      if ((*(uint *)(_DAT_800bce60 + 0x120) & 4) == 0) {
        *(undefined *)(DAT_80112ddc + 0x14) = 1;
      }
      else {
        *(undefined *)(DAT_80112ddc + 0x14) = 0;
      }
      if (-1 < iVar2) {
        iVar13 = iVar2 * 0x5c + _DAT_800bce60;
        if (*(int *)(_DAT_800bce60 + 0x124) == 4) {
          bVar1 = *(byte *)(iVar13 + 0x19f) / 0x26;
        }
        else {
          bVar1 = *(byte *)(iVar13 + 0x19f) >> 4;
        }
        *(byte *)(DAT_80112ddc + 0x1b) = bVar1 - 1;
        uVar7 = *(uint *)(_DAT_800bce60 + iVar2 * 0x5c + 0x1b4);
        if ((uVar7 & 8) == 0) {
          *(undefined *)(DAT_80112ddc + 0xb4) = 0;
        }
        else {
          *(undefined *)(DAT_80112ddc + 0xb4) = 1;
        }
        if ((uVar7 & 0x10) == 0) {
          *(undefined *)(DAT_80112ddc + 0xb5) = 0;
        }
        else {
          *(undefined *)(DAT_80112ddc + 0xb5) = 1;
        }
      }
      return;
    }
  } while( true );
}



/* 800d1f54 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_campaign_presets_apply_800d1f54(void)

{
  byte bVar1;
  int iVar2;
  ushort uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  undefined2 *puVar7;
  char *pcVar8;
  byte *pbVar9;
  uint *puVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  byte *pbVar16;
  
  iVar4 = overlay_2_o2_selection_bit_index_800d1b04(*(undefined4 *)(_DAT_800bce60 + 0x124));
  pbVar16 = &DAT_8010a520;
  iVar15 = 0x15c;
  iVar14 = 0;
  do {
    iVar12 = _DAT_800bce60;
    iVar11 = 0xb;
    iVar6 = iVar14 + 0x16;
    iVar13 = DAT_80112ddc + (uint)*pbVar16 * 0x10 + 0x24;
    do {
      *(undefined2 *)(iVar12 + iVar6 + 0x15c) = 0;
      iVar2 = _DAT_800bce60;
      iVar11 = iVar11 + 1;
      iVar6 = iVar6 + 2;
    } while (iVar11 < 0x20);
    iVar12 = 0;
    puVar7 = &DAT_8010a540;
    do {
      if ((byte)(&DAT_8010a528)[*(byte *)(iVar13 + iVar12)] != 0x1f) {
        *(undefined2 *)
         (iVar2 + (uint)(byte)(&DAT_8010a528)[*(byte *)(iVar13 + iVar12)] * 2 + iVar14 + 0x15c) =
             *puVar7;
      }
      iVar12 = iVar12 + 1;
      puVar7 = puVar7 + 1;
    } while (iVar12 < 0xf);
    iVar11 = 5;
    iVar12 = _DAT_800bce60 + iVar15;
    iVar13 = DAT_80112ddc + (uint)*pbVar16 * 4 + 0x84;
    pcVar8 = (char *)(DAT_80112ddc + (uint)*pbVar16 * 4 + 0x9c);
    iVar6 = iVar12 + 0x45;
    do {
      *(undefined *)(iVar6 + 0x12) = 0xff;
      iVar11 = iVar11 + -1;
      iVar6 = iVar6 + -1;
    } while (-1 < iVar11);
    iVar6 = 0;
    puVar7 = &DAT_8010a560;
    do {
      pbVar9 = (byte *)(iVar13 + iVar6);
      uVar5 = (uint)(*pbVar9 >> 1);
      if (5 < uVar5) goto LAB_800d2158;
      *(undefined *)(iVar12 + uVar5 + 0x52) = *(undefined *)puVar7;
      bVar1 = *pbVar9;
      if (bVar1 == 6) {
        if (*pcVar8 == '\0') {
          uVar3 = *(ushort *)(iVar12 + 0x50) | 8;
        }
        else {
          uVar3 = *(ushort *)(iVar12 + 0x50) & 0xfff7;
        }
LAB_800d2150:
        *(ushort *)(iVar12 + 0x50) = uVar3;
      }
      else if (bVar1 < 7) {
        if (bVar1 == 0) {
          if (*pcVar8 == '\0') {
            uVar3 = *(ushort *)(iVar12 + 0x50) | 4;
          }
          else {
            uVar3 = *(ushort *)(iVar12 + 0x50) & 0xfffb;
          }
          goto LAB_800d2150;
        }
      }
      else if (bVar1 == 8) {
        if (*pcVar8 == '\x01') {
          uVar3 = *(ushort *)(iVar12 + 0x50) | 0x10;
        }
        else {
          uVar3 = *(ushort *)(iVar12 + 0x50) & 0xffef;
        }
        goto LAB_800d2150;
      }
LAB_800d2158:
      iVar11 = DAT_80112ddc;
      pcVar8 = pcVar8 + 1;
      iVar6 = iVar6 + 1;
      puVar7 = puVar7 + 1;
    } while (iVar6 < 4);
    uVar3 = *(ushort *)(iVar12 + 0x50) & 0xfffc;
    *(ushort *)(iVar12 + 0x50) = uVar3;
    bVar1 = *(byte *)(iVar11 + (uint)*pbVar16 + 0x15);
    if (bVar1 != 1) {
      if (bVar1 < 2) {
        uVar3 = uVar3 | 2;
        if (bVar1 == 0) {
LAB_800d21c0:
          *(ushort *)(iVar12 + 0x50) = uVar3;
        }
      }
      else {
        uVar3 = uVar3 | 1;
        if (bVar1 == 2) goto LAB_800d21c0;
      }
    }
    iVar6 = DAT_80112ddc;
    iVar12 = _DAT_800bce60;
    pbVar16 = pbVar16 + 1;
    iVar15 = iVar15 + 0x5c;
    iVar14 = iVar14 + 0x5c;
    if (-0x7fef5adc < (int)pbVar16) {
      uVar5 = *(uint *)(_DAT_800bce60 + 0x120) & 0xfffffffb;
      *(uint *)(_DAT_800bce60 + 0x120) = uVar5;
      if (*(char *)(iVar6 + 0x14) == '\0') {
        *(uint *)(iVar12 + 0x120) = uVar5 | 4;
      }
      if (-1 < iVar4) {
        iVar14 = _DAT_800bce60 + iVar4 * 0x5c + 0x15c;
        puVar10 = (uint *)(iVar14 + 0x58);
        if (*(char *)(DAT_80112ddc + 0xb4) == '\x01') {
          uVar5 = *(uint *)(iVar14 + 0x58) | 8;
        }
        else {
          uVar5 = *(uint *)(iVar14 + 0x58) & 0xfffffff7;
        }
        *(uint *)(iVar14 + 0x58) = uVar5;
        if (*(char *)(DAT_80112ddc + 0xb5) == '\x01') {
          uVar5 = *puVar10 | 0x10;
        }
        else {
          uVar5 = *puVar10 & 0xffffffef;
        }
        *puVar10 = uVar5;
        iVar4 = _DAT_800bce60 + iVar4 * 0x5c + 0x15c;
        bVar1 = *(byte *)(DAT_80112ddc + 0x1b);
        if (bVar1 == 1) {
          if (*(int *)(_DAT_800bce60 + 0x124) == 4) {
            iVar14 = 3;
            iVar4 = iVar4 + 0x4c;
            do {
                    /* Possible PsyQ macro: setLineF4() */
              *(undefined *)(iVar4 + 3) = 0x4c;
              iVar14 = iVar14 + -1;
              iVar4 = iVar4 + -4;
            } while (-1 < iVar14);
          }
          else {
            iVar14 = 3;
            iVar4 = iVar4 + 0x4c;
            do {
                    /* Possible PsyQ macro: setPolyF3() */
              *(undefined *)(iVar4 + 3) = 0x20;
              iVar14 = iVar14 + -1;
              iVar4 = iVar4 + -4;
            } while (-1 < iVar14);
          }
        }
        else if (bVar1 < 2) {
          if (bVar1 == 0) {
            if (*(int *)(_DAT_800bce60 + 0x124) == 4) {
              iVar14 = 3;
              iVar4 = iVar4 + 0x4c;
              do {
                    /* Possible PsyQ macro: setPolyFT3() + setSemiTrans(polyFT3, 1) */
                *(undefined *)(iVar4 + 3) = 0x26;
                iVar14 = iVar14 + -1;
                iVar4 = iVar4 + -4;
              } while (-1 < iVar14);
            }
            else {
              iVar14 = 3;
              iVar4 = iVar4 + 0x4c;
              do {
                *(undefined *)(iVar4 + 3) = 0x10;
                iVar14 = iVar14 + -1;
                iVar4 = iVar4 + -4;
              } while (-1 < iVar14);
            }
          }
        }
        else if (bVar1 == 2) {
          if (*(int *)(_DAT_800bce60 + 0x124) == 4) {
            iVar14 = 3;
            iVar4 = iVar4 + 0x4c;
            do {
                    /* Possible PsyQ macro: setTile16() + setSemiTrans(tile16, 1) */
              *(undefined *)(iVar4 + 3) = 0x72;
              iVar14 = iVar14 + -1;
              iVar4 = iVar4 + -4;
            } while (-1 < iVar14);
          }
          else {
            iVar14 = 3;
            iVar4 = iVar4 + 0x4c;
            do {
                    /* Possible PsyQ macro: setPolyG3() */
              *(undefined *)(iVar4 + 3) = 0x30;
              iVar14 = iVar14 + -1;
              iVar4 = iVar4 + -4;
            } while (-1 < iVar14);
          }
        }
      }
      return;
    }
  } while( true );
}



/* 800d240c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_dialog_page_begin_800d240c(void)

{
  undefined uVar1;
  
  overlay_2_o2_upload_pack_800ecda8(*(undefined4 *)(DAT_80112dc4 + 0x98));
  overlay_2_o2_group_set_800dedf0(0,3);
  if (*(char *)(DAT_80112ddc + 5) == '\0') {
    overlay_2_o2_group_set_800dedf0(2,1);
    uVar1 = 1;
  }
  else {
    overlay_2_o2_group_set_800dedf0(2,2);
    uVar1 = 4;
  }
  *(undefined *)(DAT_80112ddc + 1) = uVar1;
  overlay_2_o2_fade_set_800dee08(1,1,0,0x28);
  overlay_2_o2_fade_set_800dee08(2,1,0,0x28);
  overlay_2_o2_flag_800def94(1,4);
  overlay_2_o2_flag_800def94(5,*(undefined *)(DAT_80112ddc + 4));
  overlay_2_o2_flag_800def94(0x3e,1);
  return;
}



/* 800d2414 */
/* unresolved. Purpose unresolved */


void overlay_2_entry_800d2414(void)

{
  undefined uVar1;
  int in_v0;
  
  overlay_2_o2_upload_pack_800ecda8(*(undefined4 *)(in_v0 + 0x98));
  overlay_2_o2_group_set_800dedf0(0,3);
  if (*(char *)(DAT_80112ddc + 5) == '\0') {
    overlay_2_o2_group_set_800dedf0(2,1);
    uVar1 = 1;
  }
  else {
    overlay_2_o2_group_set_800dedf0(2,2);
    uVar1 = 4;
  }
  *(undefined *)(DAT_80112ddc + 1) = uVar1;
  overlay_2_o2_fade_set_800dee08(1,1,0,0x28);
  overlay_2_o2_fade_set_800dee08(2,1,0,0x28);
  overlay_2_o2_flag_800def94(1,4);
  overlay_2_o2_flag_800def94(5,*(undefined *)(DAT_80112ddc + 4));
  overlay_2_o2_flag_800def94(0x3e,1);
  return;
}



/* 800d24e8 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_dialog_first_fade_tick_800d24e8(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_entry_state_800ded38(0,1);
  if (iVar1 == 0) {
    *(int *)(DAT_80112dc4 + 0x1a4) = *(int *)(DAT_80112dc4 + 0x1a4) + 1;
  }
  iVar1 = overlay_2_o2_fade_state_800dee84(1);
  if (iVar1 == 2) {
    *(undefined *)(DAT_80112ddc + 1) = 2;
  }
  overlay_2_o2_flag_800def94(5,*(undefined *)(DAT_80112ddc + 4));
  return;
}



/* 800d2568 */
/* upstream candidate. switch dispatch */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_dialog_first_choice_input_800d2568(void)

{
  bool bVar1;
  bool bVar2;
  undefined uVar3;
  undefined4 uVar4;
  uint uVar5;
  
  uVar5 = *(uint *)(_DAT_800bce60 + 0x96c) & 0x10;
  overlay_2_o2_flag_800def94(0x3e,1);
  bVar2 = false;
  switch(*(undefined *)(DAT_80112ddc + 4)) {
  case 0:
    if (((*(uint *)(_DAT_800bce60 + 0x130) & 3) != 0) && (uVar5 == 0)) {
      bVar2 = true;
      *(undefined *)(DAT_80112ddc + 4) = 2;
    }
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 8) != 0) {
      bVar2 = true;
      *(undefined *)(DAT_80112ddc + 4) = 1;
    }
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 4) != 0) {
      uVar3 = 4;
LAB_800d28f8:
      bVar2 = true;
      *(undefined *)(DAT_80112ddc + 4) = uVar3;
    }
    break;
  case 1:
    bVar1 = (*(uint *)(_DAT_800bce60 + 0x130) & 3) != 0;
    if (bVar1) {
      *(undefined *)(DAT_80112ddc + 4) = 3;
    }
    bVar2 = (*(uint *)(_DAT_800bce60 + 0x130) & 8) != 0;
    if (bVar2) {
      *(undefined *)(DAT_80112ddc + 4) = 4;
    }
    bVar2 = bVar2 || bVar1;
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 4) != 0) {
      bVar2 = true;
      *(undefined *)(DAT_80112ddc + 4) = 0;
    }
    break;
  case 2:
    bVar1 = (*(uint *)(_DAT_800bce60 + 0x130) & 3) != 0;
    if (bVar1) {
      *(undefined *)(DAT_80112ddc + 4) = 0;
    }
    bVar2 = (*(uint *)(_DAT_800bce60 + 0x130) & 8) != 0;
    if (bVar2) {
      *(undefined *)(DAT_80112ddc + 4) = 3;
    }
    bVar2 = bVar2 || bVar1;
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 4) != 0) {
      uVar3 = 5;
      goto LAB_800d28f8;
    }
    break;
  case 3:
    bVar1 = (*(uint *)(_DAT_800bce60 + 0x130) & 3) != 0;
    if (bVar1) {
      *(undefined *)(DAT_80112ddc + 4) = 1;
    }
    bVar2 = (*(uint *)(_DAT_800bce60 + 0x130) & 8) != 0;
    if (bVar2) {
      *(undefined *)(DAT_80112ddc + 4) = 5;
    }
    bVar2 = bVar2 || bVar1;
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 4) != 0) {
      if (uVar5 == 0) {
        uVar3 = 2;
      }
      else {
        uVar3 = 5;
      }
      goto LAB_800d28f8;
    }
    break;
  case 4:
    overlay_2_o2_flag_800def94(0x3e,0);
    bVar2 = (*(uint *)(_DAT_800bce60 + 0x130) & 8) != 0;
    if (bVar2) {
      *(undefined *)(DAT_80112ddc + 4) = 0;
    }
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 4) != 0) {
      uVar3 = 1;
      goto LAB_800d28f8;
    }
    break;
  case 5:
    overlay_2_o2_flag_800def94(0x3e,0);
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 8) != 0) {
      bVar2 = true;
      if (uVar5 == 0) {
        uVar3 = 2;
      }
      else {
        uVar3 = 3;
      }
      *(undefined *)(DAT_80112ddc + 4) = uVar3;
    }
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 4) != 0) {
      uVar3 = 3;
      goto LAB_800d28f8;
    }
  }
  if (((1 < *(byte *)(DAT_80112ddc + 4) - 4) && ((*(uint *)(_DAT_800bce60 + 0x130) & 3) != 0)) &&
     (bVar2)) {
    func_0x8002db4c(0x3d);
  }
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 0xc) != 0) && (bVar2)) {
    func_0x8002db4c(0x3d);
  }
  overlay_2_o2_flag_800def94(5,*(undefined *)(DAT_80112ddc + 4));
  if (*(byte *)(DAT_80112ddc + 4) - 4 < 2) {
    if ((((*(uint *)(_DAT_800bce60 + 300) & 0x40) == 0) ||
        ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) != 0)) || (*(int *)(DAT_80112dc4 + 0x90) == 5))
    goto LAB_800d2b28;
    *(undefined *)(DAT_80112ddc + 1) = 3;
    *(undefined *)(DAT_80112ddc + 3) = 0;
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    overlay_2_o2_entry_leave_800decd4(0,1);
    overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    uVar4 = 0xf;
  }
  else {
    if ((((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) ||
        ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) != 0)) || (*(int *)(DAT_80112dc4 + 0x90) == 5))
    goto LAB_800d2b28;
    *(undefined *)(DAT_80112ddc + 1) = 3;
    *(undefined *)(DAT_80112ddc + 3) = 0;
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    if (*(char *)(DAT_80112ddc + 4) == '\x02') {
      *(undefined2 *)(DAT_80112dc4 + 0x1c6) = 1;
    }
    if (*(char *)(DAT_80112ddc + 4) == '\x03') {
      overlay_2_o2_fade_set_800dee08(0xf,3,0xffffffff,0xffffffff);
    }
    overlay_2_o2_entry_leave_800decd4(0,1);
    uVar4 = 2;
  }
  overlay_2_o2_fade_set_800dee08(uVar4,3,0xffffffff,0xffffffff);
  func_0x8002db4c(0x3c);
  func_0x8002db4c(0x5b);
LAB_800d2b28:
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    *(undefined *)(DAT_80112ddc + 1) = 3;
    *(undefined *)(DAT_80112ddc + 3) = 1;
    overlay_2_o2_fade_set_800dee08();
    overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    func_0x8002db4c(0x3b);
    func_0x8002db4c(0x5b);
    *(undefined4 *)(_DAT_800bce60 + 300) = 0;
  }
  return;
}



/* 800d2bcc */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_dialog_first_choice_apply_800d2bcc(void)

{
  undefined *puVar1;
  int iVar2;
  
  iVar2 = overlay_2_o2_fade_state_800dee84(1);
  if ((iVar2 == 0) && (*(short *)(DAT_80112dc4 + 0x1c6) == 0)) {
    if (DAT_80112ddc[5] == '\x01') {
      DAT_80112ddc[1] = 4;
    }
    else if (DAT_80112ddc[3] == '\0') {
      if (DAT_80112ddc[4] == '\0') {
        *DAT_80112ddc = 1;
      }
      if (DAT_80112ddc[4] == '\x01') {
        *DAT_80112ddc = 3;
      }
      if (DAT_80112ddc[4] == '\x02') {
        *DAT_80112ddc = 5;
      }
      puVar1 = DAT_80112ddc;
      if (DAT_80112ddc[4] == '\x03') {
        *(undefined2 *)(DAT_80112dc4 + 0x86) = 0;
        *puVar1 = 6;
        overlay_2_o2_group_set_800dedf0(2,0);
        overlay_2_o2_group_set_800dedf0(0,0x8000);
        overlay_2_o2_entry_enter_800debb8(0,0xf);
      }
      puVar1 = DAT_80112ddc;
      if ((byte)DAT_80112ddc[4] - 4 < 2) {
        *(undefined2 *)(DAT_80112dc4 + 0x86) = 0;
        *puVar1 = 10;
        overlay_2_o2_group_set_800dedf0(2,0);
        overlay_2_o2_group_set_800dedf0(0,0);
      }
      overlay_2_o2_fade_set_800dee08(1,1,0,0x28);
      DAT_80112ddc[1] = 0;
      overlay_2_o2_fade_set_800dee08(2,1,0,0x28);
      func_0x8002db4c(0x5a);
    }
    else if (DAT_80112ddc[3] == '\x01') {
      DAT_80112ddc[2] = 1;
    }
  }
  return;
}



/* 800d2d74 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_dialog_second_fade_tick_800d2d74(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_entry_state_800ded38(0,1);
  if (iVar1 == 0) {
    *(int *)(DAT_80112dc4 + 0x1a4) = *(int *)(DAT_80112dc4 + 0x1a4) + 1;
  }
  iVar1 = overlay_2_o2_fade_state_800dee84(1);
  if (iVar1 == 2) {
    *(undefined *)(DAT_80112ddc + 1) = 5;
  }
  overlay_2_o2_flag_800def94(5,*(undefined *)(DAT_80112ddc + 5));
  return;
}



/* 800d2df0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_dialog_second_choice_input_800d2df0(void)

{
  char cVar1;
  
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 8) != 0) {
    cVar1 = *(byte *)(DAT_80112ddc + 5) + 1;
    if (2 < *(byte *)(DAT_80112ddc + 5)) {
      cVar1 = '\x01';
    }
    *(char *)(DAT_80112ddc + 5) = cVar1;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 4) != 0) {
    cVar1 = '\x03';
    if (1 < *(byte *)(DAT_80112ddc + 5)) {
      cVar1 = *(byte *)(DAT_80112ddc + 5) - 1;
    }
    *(char *)(DAT_80112ddc + 5) = cVar1;
  }
  overlay_2_o2_flag_800def94(5,*(undefined *)(DAT_80112ddc + 5));
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    if (*(char *)(DAT_80112ddc + 5) == '\x03') {
      *(undefined2 *)(DAT_80112dc4 + 0x1c6) = 3;
    }
    *(undefined *)(DAT_80112ddc + 1) = 6;
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    overlay_2_o2_entry_leave_800decd4(0,1);
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    *(undefined *)(DAT_80112ddc + 5) = 0;
    *(undefined *)(DAT_80112ddc + 1) = 6;
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    *(undefined4 *)(_DAT_800bce60 + 300) = 0;
  }
  return;
}



/* 800d2df8 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800d2df8(void)

{
  char cVar1;
  int in_v0;
  
  if ((*(uint *)(in_v0 + 0x130) & 8) != 0) {
    cVar1 = *(byte *)(DAT_80112ddc + 5) + 1;
    if (2 < *(byte *)(DAT_80112ddc + 5)) {
      cVar1 = '\x01';
    }
    *(char *)(DAT_80112ddc + 5) = cVar1;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 4) != 0) {
    cVar1 = '\x03';
    if (1 < *(byte *)(DAT_80112ddc + 5)) {
      cVar1 = *(byte *)(DAT_80112ddc + 5) - 1;
    }
    *(char *)(DAT_80112ddc + 5) = cVar1;
  }
  overlay_2_o2_flag_800def94(5,*(undefined *)(DAT_80112ddc + 5));
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    if (*(char *)(DAT_80112ddc + 5) == '\x03') {
      *(undefined2 *)(DAT_80112dc4 + 0x1c6) = 3;
    }
    *(undefined *)(DAT_80112ddc + 1) = 6;
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    overlay_2_o2_entry_leave_800decd4(0,1);
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    *(undefined *)(DAT_80112ddc + 5) = 0;
    *(undefined *)(DAT_80112ddc + 1) = 6;
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    *(undefined4 *)(_DAT_800bce60 + 300) = 0;
  }
  return;
}



/* 800d2fa8 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_dialog_page_after_fade_800d2fa8(void)

{
  int iVar1;
  char cVar2;
  
  iVar1 = overlay_2_o2_fade_state_800dee84(1);
  if ((iVar1 == 0) && (*(short *)(DAT_80112dc4 + 0x1c6) == 0)) {
    if (DAT_80112ddc[5] == '\0') {
      DAT_80112ddc[1] = 1;
      overlay_2_o2_fade_set_800dee08(1,1,0,0x28);
      overlay_2_o2_group_set_800dedf0(2,1);
    }
    else {
      if (DAT_80112ddc[5] == '\x01') {
        *DAT_80112ddc = 7;
      }
      cVar2 = DAT_80112ddc[5];
      if (cVar2 == '\x02') {
        *DAT_80112ddc = 8;
        cVar2 = DAT_80112ddc[5];
      }
      if (cVar2 == '\x03') {
        *DAT_80112ddc = 9;
      }
      DAT_80112ddc[1] = 0;
    }
  }
  return;
}



/* 800d3088 */
/* upstream candidate. loop */


void overlay_2_o2_campaign_dialog_begin_800d3088(void)

{
  int iVar1;
  int iVar2;
  
  *(char *)(DAT_80112ddc + 1) = *(char *)(DAT_80112ddc + 1) + '\x01';
  *(undefined *)(DAT_80112ddc + 2) = 0;
  overlay_2_o2_fade_set_800dee08(1,0,0,0);
  overlay_2_o2_fade_set_800dee08(2,0,0,0);
  overlay_2_o2_group_set_800dedf0(2,0xc);
  overlay_2_o2_group_set_800dedf0(0,1);
  overlay_2_o2_entry_reset_800deca8(2,2);
  overlay_2_o2_entry_reset_800deca8(2,3);
  overlay_2_o2_upload_pack_800ecda8(*(undefined4 *)(*(int *)(DAT_80112dc4 + 0x1c) + 0xc));
  iVar1 = DAT_80112ddc;
  iVar2 = 0;
  *(undefined2 *)(DAT_80112ddc + 0xe) = 0;
  *(undefined *)(iVar1 + 0x14) = 0;
  do {
    iVar1 = DAT_80112ddc + iVar2;
    iVar2 = iVar2 + 1;
    *(undefined *)(iVar1 + 0x15) = 0;
    iVar1 = DAT_80112dc0;
  } while (iVar2 < 4);
  *(undefined4 *)(DAT_80112ddc + 0xe0) = 1;
  *(undefined *)(*(int *)(iVar1 + 0x5c) + 0xb) = 4;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 10) = 0;
  overlay_2_o2_flag_800def94(0x3e,0);
  overlay_2_o2_campaign_presets_800d1b6c();
  return;
}



/* 800d31a8 */
/* upstream candidate. body: return; */


void overlay_2_o2_metadata_idle_800d31a8(void)

{
  return;
}



/* 800d31b0 */
/* upstream candidate. body: FUN_800f35b8(6); FUN_800f33d0(0x80,0x80,0x80); return; */


void overlay_2_o2_metadata_font_first_800d31b0(void)

{
  overlay_2_o2_text_font_800f35b8(6);
  overlay_2_o2_text_rgb_800f33d0(0x80,0x80,0x80);
  return;
}



/* 800d31e0 */
/* upstream candidate. body: FUN_800f35b8(6); FUN_800f33d0(0x80,0x80,0x80); return; */


void overlay_2_o2_metadata_font_second_800d31e0(void)

{
  overlay_2_o2_text_font_800f35b8(6);
  overlay_2_o2_text_rgb_800f33d0(0x80,0x80,0x80);
  return;
}



/* 800d3210 */
/* upstream candidate. body: FUN_800f35b8(6); FUN_800f33d0(0x80,0x80,0x80); return; */


void overlay_2_o2_metadata_font_third_800d3210(void)

{
  overlay_2_o2_text_font_800f35b8(6);
  overlay_2_o2_text_rgb_800f33d0(0x80,0x80,0x80);
  return;
}



/* 800d3240 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_metadata_font_dispatch_800d3240(void)

{
  if (*(short *)(DAT_80112ddc + 0xc) == 0) {
    overlay_2_o2_metadata_idle_800d31a8();
  }
  if (*(short *)(DAT_80112ddc + 0xc) == 1) {
    overlay_2_o2_metadata_font_first_800d31b0();
  }
  if (*(short *)(DAT_80112ddc + 0xc) == 2) {
    overlay_2_o2_metadata_font_second_800d31e0();
  }
  if (*(short *)(DAT_80112ddc + 0xc) == 3) {
    overlay_2_o2_metadata_font_third_800d3210();
  }
  return;
}



/* 800d32dc */
/* upstream candidate. body: FUN_800f34f4(1); return; */


void overlay_2_o2_metadata_palette_begin_800d32dc(void)

{
  overlay_2_o2_text_alternate_palette_800f34f4(1);
  return;
}



/* 800d32fc */
/* upstream candidate. visible returns 0x15, 0x16 */


int overlay_2_o2_metadata_label_800d32fc(int param_1)

{
  int iVar1;
  
  if ((param_1 == 0x13) && (*(char *)(DAT_80112ddc + 0xb4) == '\x01')) {
    return 0x15;
  }
  if ((param_1 == 0xe) && (*(char *)(DAT_80112ddc + 0xb5) == '\x01')) {
    return 0x16;
  }
  if ((param_1 != 0xf) || (iVar1 = 0x17, *(char *)(DAT_80112ddc + 0xb5) != '\x01')) {
    iVar1 = param_1;
  }
  return iVar1;
}



/* 800d3388 */
/* upstream candidate. loop */


void overlay_2_o2_metadata_labels_full_800d3388(void)

{
  undefined *puVar1;
  byte *pbVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  byte *pbVar7;
  byte *pbVar8;
  
  iVar5 = DAT_80112ddc;
  pbVar8 = (byte *)(DAT_80112ddc + 0x24);
  pbVar7 = (byte *)(DAT_80112ddc + 0x84);
  if (*(char *)(DAT_80112ddc + 0x23) == '\0') {
    iVar6 = 10;
    do {
      puVar1 = (undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar6);
      iVar6 = iVar6 + 1;
      *puVar1 = 0;
    } while (iVar6 < 0x20);
  }
  else {
    iVar6 = 10;
    do {
      puVar1 = (undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar6);
      iVar6 = iVar6 + 1;
      *puVar1 = 0;
    } while (iVar6 < 0x20);
    iVar6 = 0;
    pbVar2 = pbVar8;
    do {
      iVar6 = iVar6 + 1;
      *(undefined *)((uint)*pbVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 10) = 1;
      pbVar2 = pbVar8 + iVar6;
    } while (iVar6 < 0xf);
    iVar6 = 0;
    pbVar2 = pbVar7;
    do {
      if (*pbVar2 < 8) {
        *(undefined *)((uint)*pbVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 10) = 1;
        *(undefined *)((uint)*pbVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 0xb) = 1;
      }
      iVar6 = iVar6 + 1;
      pbVar2 = pbVar7 + iVar6;
    } while (iVar6 < 4);
  }
  iVar6 = 1 << (*(byte *)(DAT_80112ddc + 0x1f) & 0x1f);
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*pbVar8);
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0x28,0x95,iVar3 * 8 + -0x7fef5840,(iVar6 >> 1 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar5 + 0x25));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0x28,0xb7,iVar3 * 8 + -0x7fef5840,(iVar6 >> 2 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar5 + 0x26));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0x28,0xd8,iVar3 * 8 + -0x7fef5840,(iVar6 >> 3 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar5 + 0x27));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0x28,0xf9,iVar3 * 8 + -0x7fef5840,(iVar6 >> 4 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar5 + 0x28));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0x28,0x11a,iVar3 * 8 + -0x7fef5840,(iVar6 >> 5 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar5 + 0x29));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0x28,0x13b,iVar3 * 8 + -0x7fef5840,(iVar6 >> 6 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar5 + 0x2a));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0x28,0x15c,iVar3 * 8 + -0x7fef5840,(iVar6 >> 7 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar5 + 0x2b));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0xfc,0x8a,iVar3 * 8 + -0x7fef5840,(iVar6 >> 8 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar5 + 0x2c));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0xfc,0xa9,iVar3 * 8 + -0x7fef5840,(iVar6 >> 9 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar5 + 0x2d));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0xfc,199,iVar3 * 8 + -0x7fef5840,(iVar6 >> 10 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar5 + 0x2e));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0xfc,0xe5,iVar3 * 8 + -0x7fef5840,(iVar6 >> 0xb & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar5 + 0x2f));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0xfc,0x103,iVar3 * 8 + -0x7fef5840,(iVar6 >> 0xc & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar5 + 0x30));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0xfc,0x121,iVar3 * 8 + -0x7fef5840,(iVar6 >> 0xd & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar5 + 0x31));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0xfc,0x13f,iVar3 * 8 + -0x7fef5840,(iVar6 >> 0xe & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar5 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar5 + 0x32));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0xfc,0x15d,iVar5 * 8 + -0x7fef5840,(iVar6 >> 0xf & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  return;
}



/* 800d3390 */
/* unresolved. loop */


void overlay_2_entry_800d3390(void)

{
  int in_v0;
  undefined *puVar1;
  byte *pbVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  byte *pbVar6;
  
  pbVar6 = (byte *)(in_v0 + 0x24);
  if (*(char *)(in_v0 + 0x23) == '\0') {
    iVar5 = 10;
    do {
      puVar1 = (undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar5);
      iVar5 = iVar5 + 1;
      *puVar1 = 0;
    } while (iVar5 < 0x20);
  }
  else {
    iVar5 = 10;
    do {
      puVar1 = (undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar5);
      iVar5 = iVar5 + 1;
      *puVar1 = 0;
    } while (iVar5 < 0x20);
    iVar5 = 0;
    pbVar2 = pbVar6;
    do {
      iVar5 = iVar5 + 1;
      *(undefined *)((uint)*pbVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 10) = 1;
      pbVar2 = pbVar6 + iVar5;
    } while (iVar5 < 0xf);
    iVar5 = 0;
    pbVar2 = (byte *)(in_v0 + 0x84);
    do {
      if (*pbVar2 < 8) {
        *(undefined *)((uint)*pbVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 10) = 1;
        *(undefined *)((uint)*pbVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 0xb) = 1;
      }
      iVar5 = iVar5 + 1;
      pbVar2 = (byte *)(in_v0 + 0x84) + iVar5;
    } while (iVar5 < 4);
  }
  iVar5 = 1 << (*(byte *)(DAT_80112ddc + 0x1f) & 0x1f);
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*pbVar6);
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0x28,0x95,iVar3 * 8 + -0x7fef5840,(iVar5 >> 1 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(in_v0 + 0x25));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0x28,0xb7,iVar3 * 8 + -0x7fef5840,(iVar5 >> 2 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(in_v0 + 0x26));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0x28,0xd8,iVar3 * 8 + -0x7fef5840,(iVar5 >> 3 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(in_v0 + 0x27));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0x28,0xf9,iVar3 * 8 + -0x7fef5840,(iVar5 >> 4 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(in_v0 + 0x28));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0x28,0x11a,iVar3 * 8 + -0x7fef5840,(iVar5 >> 5 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(in_v0 + 0x29));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0x28,0x13b,iVar3 * 8 + -0x7fef5840,(iVar5 >> 6 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(in_v0 + 0x2a));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0x28,0x15c,iVar3 * 8 + -0x7fef5840,(iVar5 >> 7 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(in_v0 + 0x2b));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0xfc,0x8a,iVar3 * 8 + -0x7fef5840,(iVar5 >> 8 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(in_v0 + 0x2c));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0xfc,0xa9,iVar3 * 8 + -0x7fef5840,(iVar5 >> 9 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(in_v0 + 0x2d));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0xfc,199,iVar3 * 8 + -0x7fef5840,(iVar5 >> 10 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(in_v0 + 0x2e));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0xfc,0xe5,iVar3 * 8 + -0x7fef5840,(iVar5 >> 0xb & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(in_v0 + 0x2f));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0xfc,0x103,iVar3 * 8 + -0x7fef5840,(iVar5 >> 0xc & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(in_v0 + 0x30));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0xfc,0x121,iVar3 * 8 + -0x7fef5840,(iVar5 >> 0xd & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(in_v0 + 0x31));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0xfc,0x13f,iVar3 * 8 + -0x7fef5840,(iVar5 >> 0xe & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(in_v0 + 0x32));
  uVar4 = overlay_2_o2_metadata_quad_800d1588(0xfc,0x15d,iVar3 * 8 + -0x7fef5840,(iVar5 >> 0xf & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  return;
}



/* 800d38ec */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_metadata_labels_first_800d38ec(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = DAT_80112ddc;
  iVar4 = 1 << (*(byte *)(DAT_80112ddc + 0x1f) & 0x1f);
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(DAT_80112ddc + 0x35));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0x28,0xb7,iVar1 * 8 + -0x7fef5840,(iVar4 >> 1 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x36));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0x28,0xd8,iVar1 * 8 + -0x7fef5840,(iVar4 >> 2 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x37));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0x28,0xf9,iVar1 * 8 + -0x7fef5840,(iVar4 >> 3 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x38));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0x28,0x11a,iVar1 * 8 + -0x7fef5840,(iVar4 >> 4 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x39));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0x28,0x13b,iVar1 * 8 + -0x7fef5840,(iVar4 >> 5 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x3c));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0xfc,0xb7,iVar1 * 8 + -0x7fef5840,(iVar4 >> 6 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x3d));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0xfc,0xd8,iVar1 * 8 + -0x7fef5840,(iVar4 >> 7 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x3e));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0xfc,0xf9,iVar1 * 8 + -0x7fef5840,(iVar4 >> 8 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x3f));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0xfc,0x11a,iVar1 * 8 + -0x7fef5840,(iVar4 >> 9 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x40));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0xfc,0x13b,iVar3 * 8 + -0x7fef5840,(iVar4 >> 10 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  return;
}



/* 800d3be0 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_metadata_labels_second_800d3be0(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = DAT_80112ddc;
  iVar4 = 1 << (*(byte *)(DAT_80112ddc + 0x1f) & 0x1f);
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(DAT_80112ddc + 0x44));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0x28,0xa0,iVar1 * 8 + -0x7fef5840,(iVar4 >> 1 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x45));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0x28,0xc1,iVar1 * 8 + -0x7fef5840,(iVar4 >> 2 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x46));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0x28,0xe2,iVar1 * 8 + -0x7fef5840,(iVar4 >> 3 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x47));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0x28,0x103,iVar1 * 8 + -0x7fef5840,(iVar4 >> 4 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x48));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0x28,0x124,iVar1 * 8 + -0x7fef5840,(iVar4 >> 5 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x49));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0x28,0x145,iVar1 * 8 + -0x7fef5840,(iVar4 >> 6 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x4b));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0xfc,0x95,iVar1 * 8 + -0x7fef5840,(iVar4 >> 7 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x4c));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0xfc,0xb4,iVar1 * 8 + -0x7fef5840,(iVar4 >> 8 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x4d));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0xfc,0xd3,iVar1 * 8 + -0x7fef5840,(iVar4 >> 9 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x4e));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0xfc,0xf2,iVar1 * 8 + -0x7fef5840,(iVar4 >> 10 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x4f));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0xfc,0x111,iVar1 * 8 + -0x7fef5840,(iVar4 >> 0xb & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x50));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0xfc,0x130,iVar1 * 8 + -0x7fef5840,(iVar4 >> 0xc & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x52));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0xfc,0x14f,iVar3 * 8 + -0x7fef5840,(iVar4 >> 0xd & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  return;
}



/* 800d3fa0 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_metadata_labels_third_800d3fa0(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = DAT_80112ddc;
  iVar4 = 1 << (*(byte *)(DAT_80112ddc + 0x1f) & 0x1f);
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(DAT_80112ddc + 0x55));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0x29,0x96,iVar1 * 8 + -0x7fef5840,(iVar4 >> 1 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x5c));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0x29,0xb5,iVar1 * 8 + -0x7fef5840,(iVar4 >> 2 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x54));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0x29,0xee,iVar1 * 8 + -0x7fef5840,(iVar4 >> 3 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x5b));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0x29,0x10c,iVar1 * 8 + -0x7fef5840,(iVar4 >> 4 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x62));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0x29,0x154,iVar1 * 8 + -0x7fef5840,(iVar4 >> 5 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x56));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0x90,0x91,iVar1 * 8 + -0x7fef5840,(iVar4 >> 6 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x57));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0x90,0xb1,iVar1 * 8 + -0x7fef5840,(iVar4 >> 7 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x58));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0x90,0xd0,iVar1 * 8 + -0x7fef5840,(iVar4 >> 8 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x59));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0x90,0xf1,iVar1 * 8 + -0x7fef5840,(iVar4 >> 9 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x5f));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0xfc,0x96,iVar1 * 8 + -0x7fef5840,(iVar4 >> 10 & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x60));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0xfc,0xb5,iVar1 * 8 + -0x7fef5840,(iVar4 >> 0xb & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar1 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x5e));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0xfc,0xee,iVar1 * 8 + -0x7fef5840,(iVar4 >> 0xc & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar3 = overlay_2_o2_metadata_label_800d32fc(*(undefined *)(iVar3 + 0x5d));
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0xfc,0x10c,iVar3 * 8 + -0x7fef5840,(iVar4 >> 0xd & 1U) + 1,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  iVar3 = overlay_2_o2_fade_state_800dee84(6);
  if (iVar3 == 2) {
    overlay_2_o2_text_ordering_table_800f3ef4(*(undefined4 *)(DAT_80112dc4 + 8));
  }
  overlay_2_o2_text_ordering_table_800f3ef4(0xffffffff);
  return;
}


