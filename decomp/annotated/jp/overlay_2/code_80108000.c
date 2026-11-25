/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 8010817c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4
overlay_2_o2_model_scene_draw_8010817c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4)

{
  undefined auStack_1720 [1024];
  undefined auStack_1320 [3584];
  undefined auStack_520 [320];
  undefined auStack_3e0 [320];
  undefined auStack_2a0 [640];
  
  *param_4 = 0;
  overlay_2_o2_model_scene_list_801073b0(auStack_1720);
  overlay_2_o2_model_classify_80107518(param_1,auStack_1720,auStack_1320,auStack_520,auStack_3e0,auStack_2a0,param_4);
  _DAT_1f800000 = param_2;
  _DAT_1f800004 = param_3;
  func_0x80066c80(auStack_2a0);
  func_0x80066dcc(auStack_1320,0x1f800000);
  func_0x80067088(auStack_520,0x1f800000);
  func_0x800a7048(_DAT_800bce54 + 0x4c);
  func_0x800626e0(auStack_2a0,0x1f800000);
  func_0x80062bd4(auStack_1320,0x1f800000);
  _DAT_1f8003f4 = *(undefined2 *)(_DAT_800bce54 + 0xc);
  func_0x800637b0(auStack_520,0x1f800000);
  func_0x800637b0(auStack_3e0,0x1f800000);
  return _DAT_1f800004;
}



/* 80108298 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_selector_model_request_80108298(void)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = _DAT_800bce50 + 0x60;
  *(int *)(_DAT_800bce50 + 0x60) =
       (int)*(short *)(&DAT_80112c08 + (uint)*(byte *)(DAT_80112e30 + 0x4000) * 8);
  uVar1 = func_0x8002c63c(iVar2,1);
  uVar1 = func_0x80027410(uVar1);
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(_DAT_800bce60 + 0x44) = 1;
  func_0x8002c82c(iVar2,1,uVar1,0x8009b904);
  *(undefined *)(DAT_80112e30 + 0x4001) = 1;
  return;
}



/* 80108334 */
/* upstream candidate. visible returns 0, 1, 0xffffffff */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_catalogue_model_ready_80108334(void)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  
  if (*(char *)(DAT_80112e30 + 0x4001) != '\0') {
    if (*(int *)(_DAT_800bce60 + 0x44) == 1) {
      return 0;
    }
    iVar2 = overlay_2_o2_fade_state_800dee84(2);
    if (iVar2 == 0) {
      uVar4 = *(undefined4 *)(_DAT_800bce50 + 0x60);
      puVar3 = (undefined4 *)func_0x80027338(uVar4);
      puVar3 = (undefined4 *)func_0x80027338(*puVar3);
      overlay_2_o2_upload_menu_palette_800ed0d4(*puVar3);
      func_0x800afd08(puVar3[1],DAT_80112e30);
      iVar2 = _DAT_800bce54;
      *(int *)(*(int *)(_DAT_800bce54 + 0x250) + 0x20) = DAT_80112e30;
      iVar2 = *(int *)(*(int *)(iVar2 + 0x250) + 0x20);
      func_0x80027380(iVar2,iVar2 + 4,6);
      iVar1 = DAT_80112e30;
      iVar2 = DAT_80112dc4;
      *(undefined4 *)(DAT_80112dc4 + 0xfc) = 0xfff00000;
      *(undefined2 *)(iVar2 + 0x100) = 0xc00;
      *(undefined2 *)(iVar2 + 0x102) = 0x2800;
      *(undefined2 *)(iVar2 + 0x104) = 0;
      *(undefined *)(iVar1 + 0x4001) = 0;
      overlay_2_o2_fade_set_800dee08(2,1,0,0x19);
      overlay_2_o2_fade_set_800dee08(8,1,0,0x19);
      func_0x80027538(uVar4);
      return 1;
    }
  }
  return 0xffffffff;
}



/* 80108478 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_selector_texture_upload_80108478(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 0) {
    uVar1 = *(undefined4 *)(DAT_80112dc4 + 0xd0);
  }
  else {
    if (param_1 != 1) {
      return;
    }
    uVar1 = *(undefined4 *)(DAT_80112dc4 + 0xd4);
  }
  func_0x800a8440(DAT_80112dc4 + 0xd8,uVar1);
  return;
}



/* 801084d0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_selector_model_input_801084d0(void)

{
  undefined2 local_10;
  undefined2 local_e;
  
  func_0x800add18(&local_10,0,8);
  if ((*(uint *)(_DAT_800bce60 + 0x128) & 0x200) != 0) {
    if (-0x200000 < *(int *)(DAT_80112dc4 + 0xfc)) {
      *(int *)(DAT_80112dc4 + 0xfc) = *(int *)(DAT_80112dc4 + 0xfc) + -0x1000;
    }
  }
  if ((*(uint *)(_DAT_800bce60 + 0x128) & 0x100) != 0) {
    if (*(int *)(DAT_80112dc4 + 0xfc) < -0x80000) {
      *(int *)(DAT_80112dc4 + 0xfc) = *(int *)(DAT_80112dc4 + 0xfc) + 0x1000;
    }
  }
  if ((*(uint *)(_DAT_800bce60 + 0x128) & 8) != 0) {
    local_e = 0x80;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x128) & 4) != 0) {
    local_e = 0xff80;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x128) & 1) != 0) {
    local_10 = 0xff80;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x128) & 2) != 0) {
    local_10 = 0x80;
  }
  func_0x80030f64(DAT_80112dc4 + 0x100,&local_10);
  return;
}



/* 801085f8 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_selector_model_view_801085f8(int param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  
  iVar3 = overlay_2_o2_fade_value_800deea8(2);
  iVar4 = (uint)*(byte *)(DAT_80112e30 + 0x4000) * 8;
  sVar1 = *(short *)(&DAT_80112c0c + iVar4);
  if (param_1 == 0) {
    func_0x800a7118(((0x19 - iVar3) * (0x19 - iVar3) * -0x145) / 0x271 + 0x50,0x84);
    iVar2 = DAT_80112e30;
    iVar4 = _DAT_800bce5c;
    *(undefined2 *)
     (*(int *)(*(short *)(&DAT_80112c0a + (uint)*(byte *)(DAT_80112e30 + 0x4000) * 8) * 4 +
              _DAT_800bce5c) + 0x18) = 0;
    *(undefined2 *)
     (*(int *)(*(short *)(&DAT_80112c0a + (uint)*(byte *)(iVar2 + 0x4000) * 8) * 4 + iVar4) + 0x1a)
         = 0x1000;
    iVar3 = _DAT_800bce54;
    *(undefined2 *)
     (*(int *)(*(short *)(&DAT_80112c0a + (uint)*(byte *)(iVar2 + 0x4000) * 8) * 4 + iVar4) + 0x1c)
         = 0;
  }
  else {
    if (param_1 == 1) {
      overlay_2_o2_selector_model_input_801084d0((int)*(short *)(&DAT_80112c0a + iVar4));
      func_0x800a7118(0xa0,0xf0);
      iVar4 = DAT_80112dc4;
      piVar5 = (int *)((uint)(sVar1 == 0) * 8 + _DAT_800bce5c);
      *(undefined2 *)(*piVar5 + 0x18) = *(undefined2 *)(DAT_80112dc4 + 0x100);
      *(undefined2 *)(*piVar5 + 0x1a) = *(undefined2 *)(iVar4 + 0x102);
      iVar3 = _DAT_800bce54;
      *(undefined2 *)(*piVar5 + 0x1c) = *(undefined2 *)(iVar4 + 0x104);
      *(undefined4 *)(*(int *)(iVar3 + 0x28) + 4) = 0;
      *(undefined4 *)(*(int *)(iVar3 + 0x28) + 8) = *(undefined4 *)(iVar4 + 0xfc);
      goto LAB_8010884c;
    }
    if (param_1 != 2) {
      return;
    }
    func_0x800a7118(((0x19 - iVar3) * (0x19 - iVar3) * -0x145) / 0x271 + 0x50,0x84);
    iVar4 = _DAT_800bce5c;
    *(undefined2 *)(*(int *)(_DAT_800bce5c + 8) + 0x18) = 0;
    *(undefined2 *)(*(int *)(iVar4 + 8) + 0x1a) = 0x1000;
    iVar3 = _DAT_800bce54;
    *(undefined2 *)(*(int *)(iVar4 + 8) + 0x1c) = 0;
  }
  *(undefined4 *)(*(int *)(iVar3 + 0x28) + 4) = 0;
  *(undefined4 *)(*(int *)(iVar3 + 0x28) + 8) = 0xfff00000;
LAB_8010884c:
  *(undefined4 *)(*(int *)(iVar3 + 0x28) + 0xc) = 0;
  return;
}



/* 80108874 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_selector_model_draw_80108874(int param_1)

{
  int iVar1;
  uint *puVar2;
  undefined auStack_240 [520];
  short local_38;
  undefined2 local_36;
  undefined2 local_34;
  undefined2 local_32;
  undefined2 local_30;
  undefined2 local_2e;
  undefined2 local_2c;
  undefined2 local_2a;
  
  func_0x800a7048(_DAT_800bce54 + 0x4c);
  func_0x800a70a8(_DAT_800bce54 + 0x4c);
  func_0x800a70f8(*(undefined4 *)(_DAT_800bce54 + 0xac),*(undefined4 *)(_DAT_800bce54 + 0xb0),
                  *(undefined4 *)(_DAT_800bce54 + 0xb4));
  func_0x800a7078(_DAT_800bce54 + 0x8c);
  func_0x800a7048(_DAT_800bce54 + 0x4c);
  func_0x800a70a8(_DAT_800bce54 + 0x4c);
  iVar1 = _DAT_800bce54;
  *(undefined2 *)(*(int *)(_DAT_800bce54 + 0x28) + 0x20) = 0x140;
  *(undefined2 *)(*(int *)(iVar1 + 0x28) + 0x22) = 0x1e0;
  *(undefined2 *)(*(int *)(iVar1 + 0x28) + 0x24) = 0xfa;
  if (param_1 == 1) {
    iVar1 = overlay_2_o2_fade_value_800deea8(1);
    iVar1 = (0x19 - iVar1) * (0x19 - iVar1) * -0x145;
    puVar2 = *(uint **)(_DAT_800bce54 + 0x14);
    *(uint **)(_DAT_800bce54 + 0x14) = puVar2 + 3;
    local_36 = 0x3a;
    local_34 = 0x9b;
    local_32 = 0x93;
    local_38 = ((short)((ulonglong)((longlong)iVar1 * 0x68db8bad) >> 0x28) - (short)(iVar1 >> 0x1f))
               + 0x17;
    func_0x800a8f20(puVar2,&local_38);
    iVar1 = _DAT_800bce54;
                    /* Probable PsyQ macro: addPrim(). */
    *puVar2 = *puVar2 & 0xff000000 | *(uint *)(*(int *)(_DAT_800bce54 + 0x10) + 0xfc) & 0xffffff;
    *(uint *)(*(int *)(iVar1 + 0x10) + 0xfc) =
         *(uint *)(*(int *)(iVar1 + 0x10) + 0xfc) & 0xff000000 | (uint)puVar2 & 0xffffff;
  }
  puVar2 = *(uint **)(_DAT_800bce54 + 0x14);
  *(uint **)(_DAT_800bce54 + 0x14) = puVar2 + 3;
  func_0x800ac7f8(puVar2,0,0,0,0);
  iVar1 = _DAT_800bce54;
                    /* Probable PsyQ macro: addPrim(). */
  *puVar2 = *puVar2 & 0xff000000 | *(uint *)(*(int *)(_DAT_800bce54 + 0x10) + 4) & 0xffffff;
  *(uint *)(*(int *)(iVar1 + 0x10) + 4) =
       *(uint *)(*(int *)(iVar1 + 0x10) + 4) & 0xff000000 | (uint)puVar2 & 0xffffff;
  puVar2 = (uint *)overlay_2_o2_model_scene_draw_8010817c(iVar1 + 0x244,*(int *)(iVar1 + 0x10) + 4,
                                *(undefined4 *)(iVar1 + 0x14),auStack_240);
  *(uint **)(_DAT_800bce54 + 0x14) = puVar2 + 3;
  func_0x800ac7f8(puVar2,0,1,0,0);
  iVar1 = _DAT_800bce54;
                    /* Probable PsyQ macro: addPrim(). */
  *puVar2 = *puVar2 & 0xff000000 | **(uint **)(_DAT_800bce54 + 0x10) & 0xffffff;
  **(uint **)(iVar1 + 0x10) = **(uint **)(iVar1 + 0x10) & 0xff000000 | (uint)puVar2 & 0xffffff;
  if (param_1 == 1) {
    puVar2 = *(uint **)(iVar1 + 0x14);
    *(uint **)(iVar1 + 0x14) = puVar2 + 3;
    local_30 = 0;
    local_2e = 0;
    local_2c = 0x140;
    local_2a = 0x1e0;
    func_0x800a8f20(puVar2,&local_30);
    iVar1 = _DAT_800bce54;
                    /* Probable PsyQ macro: addPrim(). */
    *puVar2 = *puVar2 & 0xff000000 | **(uint **)(_DAT_800bce54 + 0x10) & 0xffffff;
    **(uint **)(iVar1 + 0x10) = **(uint **)(iVar1 + 0x10) & 0xff000000 | (uint)puVar2 & 0xffffff;
  }
  return;
}



/* 80108b7c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_catalogue_begin_80108b7c(void)

{
  int iVar1;
  int *piVar2;
  
  DAT_80112e30 = func_0x80027410(0x4008);
  *(undefined *)(DAT_80112e30 + 0x4000) = 0;
  *(undefined *)(DAT_80112e30 + 0x4001) = 1;
  *(undefined *)(DAT_80112e30 + 0x4002) = 0;
  *(undefined *)(DAT_80112e30 + 0x4003) = 0;
  overlay_2_o2_panel_scene_alloc_800fc148();
  overlay_2_o2_panel_camera_init_800fc488();
  overlay_2_o2_selector_model_request_80108298();
  overlay_2_o2_upload_pack_sized_800ece38(*(undefined4 *)(DAT_80112dc4 + 0xa4),0x10000);
  overlay_2_o2_entry_reset_800deca8(2,0x14);
  overlay_2_o2_group_set_800dedf0(2,0x100000);
  overlay_2_o2_entry_reset_800deca8(0,9);
  overlay_2_o2_entry_reset_800deca8(0,0xc);
  overlay_2_o2_entry_reset_800deca8(0,10);
  overlay_2_o2_entry_reset_800deca8(0,0xe);
  overlay_2_o2_entry_reset_800deca8(0,8);
  overlay_2_o2_group_set_800dedf0(0,0x5701);
  *(undefined *)(DAT_80112ddc + 1) = 1;
  overlay_2_o2_fade_set_800dee08(2,0,0,0);
  overlay_2_o2_flag_800def94(1,0);
  piVar2 = _DAT_800bce5c;
  *(undefined4 *)*_DAT_800bce5c = 0;
  *(undefined4 *)piVar2[2] = 0;
  *(undefined *)(*piVar2 + 4) = 2;
  *(undefined *)(_DAT_800bce5c[2] + 4) = 2;
  *(byte *)(*_DAT_800bce5c + 5) = *(byte *)(*_DAT_800bce5c + 5) | 1;
  piVar2 = _DAT_800bce5c;
  *(undefined4 *)(*_DAT_800bce5c + 8) = 0;
  *(undefined4 *)(*piVar2 + 0xc) = 0;
  *(undefined4 *)(*piVar2 + 0x10) = 0;
  *(undefined2 *)(*piVar2 + 0x18) = 0;
  *(undefined2 *)(*piVar2 + 0x1a) = 0x1000;
  *(undefined2 *)(*piVar2 + 0x1c) = 0x1000;
  *(undefined4 *)(piVar2[2] + 8) = 0;
  *(undefined4 *)(piVar2[2] + 0xc) = 0;
  *(undefined4 *)(piVar2[2] + 0x10) = 0;
  *(undefined2 *)(piVar2[2] + 0x18) = 0;
  *(undefined2 *)(piVar2[2] + 0x1a) = 0x1000;
  iVar1 = _DAT_800bce54;
  *(undefined2 *)(piVar2[2] + 0x1c) = 0x1000;
  *(undefined4 *)(*(int *)(iVar1 + 0x28) + 0xc4) = 1;
  return;
}



/* 80108d90 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_catalogue_load_tick_80108d90(void)

{
  undefined4 *puVar1;
  int iVar2;
  
  iVar2 = overlay_2_o2_catalogue_model_ready_80108334();
  if (iVar2 == 1) {
    *(undefined *)(DAT_80112ddc + 1) = 2;
    overlay_2_o2_fade_set_800dee08(1,1,0,0x19);
    overlay_2_o2_fade_set_800dee08(3,1,0,0x19);
    overlay_2_o2_fade_set_800dee08(0xb,1,0,0x19);
    overlay_2_o2_fade_set_800dee08(5,1,0,0x19);
    overlay_2_o2_fade_set_800dee08(8,1,0,0x19);
  }
  puVar1 = _DAT_800bce5c;
  *(uint *)_DAT_800bce5c[2] = *(uint *)_DAT_800bce5c[2] | 0x1c000;
  *(undefined4 *)*puVar1 = 0;
  overlay_2_o2_flag_800def94(1,0);
  overlay_2_o2_flag_800def94(3,0);
  overlay_2_o2_flag_800def94(2,0);
  overlay_2_o2_flag_800def94(4,0);
  return;
}



/* 80108e88 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_catalogue_browse_80108e88(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  overlay_2_o2_flag_800def94(1,0);
  overlay_2_o2_flag_800def94(2,(*(uint *)(_DAT_800bce60 + 0x128) & 4) != 0);
  overlay_2_o2_flag_800def94(3,(*(uint *)(_DAT_800bce60 + 0x128) & 8) != 0);
  overlay_2_o2_flag_800def94(4,*(short *)(*(int *)(DAT_80112dc4 + 0x16c) + 0x6a) == 2);
  if ((*(uint *)(_DAT_800bce60 + 300) & 8) != 0) {
    if (*(byte *)(DAT_80112e30 + 0x4000) < 0x30) {
      *(byte *)(DAT_80112e30 + 0x4000) = *(byte *)(DAT_80112e30 + 0x4000) + 1;
    }
    overlay_2_o2_selector_model_request_80108298();
    overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(8,3,0xffffffff,0xffffffff);
  }
  if ((*(uint *)(_DAT_800bce60 + 300) & 4) != 0) {
    if (*(char *)(DAT_80112e30 + 0x4000) != '\0') {
      *(char *)(DAT_80112e30 + 0x4000) = *(char *)(DAT_80112e30 + 0x4000) + -1;
    }
    overlay_2_o2_selector_model_request_80108298();
    overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(8,3,0xffffffff,0xffffffff);
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    if (*(short *)(&DAT_80112c0c + (uint)*(byte *)(DAT_80112e30 + 0x4000) * 8) != 0) {
      iVar3 = _DAT_800bce50 + 0x60;
      *(int *)(_DAT_800bce50 + 0x60) =
           (int)*(short *)(&DAT_80112c0c + (uint)*(byte *)(DAT_80112e30 + 0x4000) * 8);
      uVar2 = func_0x8002c63c(iVar3,1);
      uVar2 = func_0x80027410(uVar2);
      iVar3 = _DAT_800bce50 + 0x60;
      *(undefined4 *)(_DAT_800bce60 + 0x44) = 1;
      func_0x8002c82c(iVar3,1,uVar2,0x8009b904);
    }
    *(undefined *)(DAT_80112ddc + 1) = 3;
    overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(8,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(3,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(0xb,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(5,3,0xffffffff,0xffffffff);
    *(undefined *)(DAT_80112e30 + 0x4003) = 1;
  }
  overlay_2_o2_catalogue_model_ready_80108334();
  func_0x800a8680(*(undefined4 *)(_DAT_800bce54 + 0x10),0x40);
  iVar1 = DAT_80112dc4;
  iVar3 = _DAT_800bce54;
                    /* Probable PsyQ macro: addPrim(). */
  **(uint **)(_DAT_800bce54 + 0x10) =
       **(uint **)(_DAT_800bce54 + 0x10) & 0xff000000 |
       *(uint *)(*(int *)(DAT_80112dc4 + 8) + 0xc) & 0xffffff;
  *(uint *)(*(int *)(iVar1 + 8) + 0xc) =
       *(uint *)(*(int *)(iVar1 + 8) + 0xc) & 0xff000000 | *(int *)(iVar3 + 0x10) + 0xfcU & 0xffffff
  ;
  overlay_2_o2_selector_model_view_801085f8(0);
  overlay_2_o2_selector_model_draw_80108874(1);
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    *(undefined *)(DAT_80112ddc + 1) = 3;
    overlay_2_o2_fade_set_800dee08(8,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(3,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(0xb,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(5,3,0xffffffff,0xffffffff);
    *(undefined *)(DAT_80112e30 + 0x4003) = 2;
  }
  return;
}



/* 801092bc */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_catalogue_choice_tick_801092bc(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = overlay_2_o2_fade_state_800dee84(2);
  if (iVar2 == 0) {
    if (*(char *)(DAT_80112e30 + 0x4003) == '\x01') {
      DAT_80112ddc[1] = 4;
      overlay_2_o2_group_set_800dedf0(2,0x200000);
    }
    else if (*(char *)(DAT_80112e30 + 0x4003) == '\x02') {
      overlay_2_o2_entry_enter_800debb8(0,1);
      *DAT_80112ddc = 0;
      DAT_80112ddc[1] = 0;
      func_0x80027538(DAT_80112e30);
    }
  }
  else {
    func_0x800a8680(*(undefined4 *)(_DAT_800bce54 + 0x10),0x40);
    iVar1 = DAT_80112dc4;
    iVar2 = _DAT_800bce54;
                    /* Probable PsyQ macro: addPrim(). */
    **(uint **)(_DAT_800bce54 + 0x10) =
         **(uint **)(_DAT_800bce54 + 0x10) & 0xff000000 |
         *(uint *)(*(int *)(DAT_80112dc4 + 8) + 0xc) & 0xffffff;
    *(uint *)(*(int *)(iVar1 + 8) + 0xc) =
         *(uint *)(*(int *)(iVar1 + 8) + 0xc) & 0xff000000 |
         *(int *)(iVar2 + 0x10) + 0xfcU & 0xffffff;
    overlay_2_o2_selector_model_view_801085f8(0);
    overlay_2_o2_selector_model_draw_80108874(1);
  }
  return;
}



/* 801093e8 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_catalogue_details_begin_801093e8(void)

{
  int iVar1;
  uint **ppuVar2;
  undefined4 *puVar3;
  int *piVar4;
  undefined4 uVar5;
  int iVar6;
  uint *puVar7;
  int iVar8;
  
  if (*(short *)(&DAT_80112c0c + (uint)*(byte *)(DAT_80112e30 + 0x4000) * 8) == 0) {
    *(undefined *)(DAT_80112ddc + 1) = 5;
    overlay_2_o2_selector_texture_upload_80108478(0);
  }
  else if (*(int *)(_DAT_800bce60 + 0x44) == 0) {
    *(undefined4 *)(DAT_80112e30 + 0x4004) = *(undefined4 *)(_DAT_800bce50 + 0x60);
    puVar3 = (undefined4 *)func_0x80027338();
    iVar1 = _DAT_800bce50;
    iVar8 = 0;
    func_0x80027538(puVar3[3]);
    overlay_2_o2_upload_pack_sized_800ece38(puVar3[2],0x10000);
    func_0x80027538(puVar3[2]);
    piVar4 = (int *)func_0x80027410(0x10000);
    func_0x800afd08(*puVar3,piVar4);
    uVar5 = func_0x80027338(piVar4);
    *(undefined4 *)(iVar1 + 8) = uVar5;
    if (0 < *piVar4) {
      do {
        iVar6 = *(int *)(iVar8 * 4 + *(int *)(iVar1 + 8));
        func_0x80027380(iVar6,iVar6 + 4,6);
        iVar8 = iVar8 + 1;
      } while (iVar8 < *piVar4);
    }
    iVar8 = _DAT_800bce50;
    *(undefined4 *)(iVar1 + 0xc) = puVar3[1];
    ppuVar2 = _DAT_800bce5c;
    *(undefined4 *)(*(int *)(_DAT_800bce54 + 0x250) + 0xc) = *(undefined4 *)(iVar8 + 8);
    puVar7 = *ppuVar2;
    *puVar7 = *puVar7 | 0x1c000;
    *ppuVar2[2] = 0;
    *(undefined *)(DAT_80112ddc + 1) = 5;
  }
  return;
}



/* 80109588 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_catalogue_details_tick_80109588(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  func_0x800a8680(*(undefined4 *)(_DAT_800bce54 + 0x10),0x40);
  iVar3 = DAT_80112dc4;
  iVar1 = _DAT_800bce54;
                    /* Probable PsyQ macro: addPrim(). */
  **(uint **)(_DAT_800bce54 + 0x10) =
       **(uint **)(_DAT_800bce54 + 0x10) & 0xff000000 |
       *(uint *)(*(int *)(DAT_80112dc4 + 8) + 0xc) & 0xffffff;
  iVar2 = _DAT_800bce60;
  *(uint *)(*(int *)(iVar3 + 8) + 0xc) =
       *(uint *)(*(int *)(iVar3 + 8) + 0xc) & 0xff000000 | *(int *)(iVar1 + 0x10) + 0xfcU & 0xffffff
  ;
  if (((*(uint *)(iVar2 + 300) & 0x20) == 0) || ((*(uint *)(iVar2 + 0x128) & 0x5f) != 0)) {
    overlay_2_o2_selector_model_view_801085f8(1);
    overlay_2_o2_selector_model_draw_80108874(0);
  }
  else {
    *(undefined *)(DAT_80112ddc + 1) = 6;
  }
  return;
}



/* 80109660 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_catalogue_details_end_80109660(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined uVar3;
  
  overlay_2_o2_group_set_800dedf0(2,0x100000);
  iVar2 = DAT_80112e30;
  puVar1 = _DAT_800bce5c;
  if (*(short *)(&DAT_80112c0c + (uint)*(byte *)(DAT_80112e30 + 0x4000) * 8) == 0) {
    overlay_2_o2_fade_set_800dee08(2,1,0,0x19);
    overlay_2_o2_fade_set_800dee08(1,1,0,0x19);
    overlay_2_o2_fade_set_800dee08(3,1,0,0x19);
    overlay_2_o2_fade_set_800dee08(0xb,1,0,0x19);
    overlay_2_o2_fade_set_800dee08(5,1,0,0x19);
    overlay_2_o2_fade_set_800dee08(8,1,0,0x19);
    uVar3 = 2;
  }
  else {
    *(undefined4 *)*_DAT_800bce5c = 0;
    *(uint *)puVar1[2] = *(uint *)puVar1[2] | 0x1c000;
    func_0x80027538(*(undefined4 *)(iVar2 + 0x4004));
    iVar2 = DAT_80112dc4;
    *(undefined4 *)(DAT_80112dc4 + 0xfc) = 0xfff00000;
    *(undefined2 *)(iVar2 + 0x100) = 0xc00;
    *(undefined2 *)(iVar2 + 0x102) = 0x2800;
    *(undefined2 *)(iVar2 + 0x104) = 0;
    overlay_2_o2_selector_model_request_80108298();
    uVar3 = 1;
  }
  *(undefined *)(DAT_80112ddc + 1) = uVar3;
  return;
}


