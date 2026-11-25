/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800cd7c0 */
/* upstream candidate. visible returns 1 / body: *(undefined4 *)(DAT_80112dc4 + 0x274) = *(undefined4 *)(DAT_80112dc4 + *(int *)(_DAT_800bce60 + 4) * 4 + 0x278); return 1; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_p7_buffer_800cd7c0(void)

{
  *(undefined4 *)(DAT_80112dc4 + 0x274) =
       *(undefined4 *)(DAT_80112dc4 + *(int *)(_DAT_800bce60 + 4) * 4 + 0x278);
  return 1;
}



/* 800cd7f0 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_p7_setup_800cd7f0(void)

{
  short *psVar1;
  undefined4 *puVar2;
  short sVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  
  iVar5 = DAT_80112dc4;
  uVar4 = *(undefined4 *)(DAT_80112dc4 + *(int *)(_DAT_800bce60 + 4) * 4 + 0x278);
  iVar6 = 0;
  *(undefined4 *)(DAT_80112dc4 + 0x4c) = 0;
  *(undefined4 *)(iVar5 + 0x270) = 0;
  *(undefined4 *)(iVar5 + 0x274) = uVar4;
  uVar4 = func_0x80027410(0x100);
  *(undefined4 *)(_DAT_800bce54 + 0x250) = uVar4;
  do {
    uVar4 = func_0x80027410(0x1c);
    iVar5 = iVar6 * 4;
    iVar6 = iVar6 + 1;
    *(undefined4 *)(iVar5 + *(int *)(_DAT_800bce54 + 0x250)) = uVar4;
  } while (iVar6 < 0x40);
  psVar1 = (short *)(_DAT_800bce60 + 0x38c);
  *(uint *)(_DAT_800bce60 + 0x964) = *(uint *)(_DAT_800bce60 + 0x964) | 1;
  overlay_2_o2_unlock_by_mission_800fedec((int)*psVar1);
  iVar5 = DAT_80112da8;
  *(undefined4 *)(DAT_80112dc4 + 0x94) = 0;
  *(undefined2 *)(iVar5 + 0x6e) = 0;
  func_0x800a7118(0xa0,0xf0);
  func_0x800a7138(0xfa);
  iVar5 = DAT_80112dc4;
  *(undefined2 *)(DAT_80112dc4 + 0x30) = 0;
  *(undefined2 *)(iVar5 + 0x32) = 0;
  *(undefined4 *)(iVar5 + 0x144) = 0;
  *(undefined4 *)(iVar5 + 0x148) = 1;
  uVar4 = func_0x8002db4c(0x5d);
  *(undefined4 *)(DAT_80112dc4 + 0x130) = uVar4;
  uVar4 = func_0x8002db4c(0x5e);
  *(undefined4 *)(DAT_80112dc4 + 0x134) = uVar4;
  uVar4 = func_0x8002db4c(0x5f);
  *(undefined4 *)(DAT_80112dc4 + 0x138) = uVar4;
  uVar4 = func_0x8002db4c(0x60);
  *(undefined4 *)(DAT_80112dc4 + 0x13c) = uVar4;
  uVar4 = func_0x8002db4c(0x61);
  puVar2 = (undefined4 *)(DAT_80112dc4 + 0x130);
  *(undefined4 *)(DAT_80112dc4 + 0x140) = uVar4;
  func_0x8002df40(*puVar2,0,1);
  func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x134),0,1);
  func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x138),0,1);
  func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x13c),0,1);
  func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x140),0,1);
  *(undefined *)(DAT_80112dc4 + 0x7d) = 0;
  if (*(char *)(_DAT_800bce60 + 0x95f) == '\x01') {
    *(undefined *)(DAT_80112dc4 + 0x7c) = 4;
    *(undefined *)(DAT_80112dc4 + 0x7d) = 2;
  }
  else if ((*(uint *)(_DAT_800bce60 + 0x96c) & 8) == 0) {
    if ((*(short *)(_DAT_800bce60 + 0x954) == 0) || (*(short *)(_DAT_800bce60 + 0x954) == 3)) {
      *(undefined *)(DAT_80112dc4 + 0x7c) = 0;
    }
    else {
      *(undefined *)(DAT_80112dc4 + 0x7c) = 1;
    }
  }
  else {
    *(undefined *)(DAT_80112dc4 + 0x7c) = 1;
    *(undefined *)(DAT_80112dc4 + 0x7d) = 0;
  }
  *(undefined *)(DAT_80112dc4 + 0x7e) = 4;
  *(undefined *)(DAT_80112dc4 + 0x7f) = 0;
  iVar5 = DAT_80112dc4;
  *(undefined *)(DAT_80112dc4 + 0x1b0) = 0;
  iVar6 = DAT_80112dc4;
  *(undefined4 *)(iVar5 + 0x11c) = 0;
  *(undefined2 *)(iVar5 + 0x34) = 2;
  *(undefined *)(iVar6 + 0x1b1) = 0;
  *(undefined *)(DAT_80112dc4 + 0x1b2) = 0;
  *(undefined4 *)(_DAT_800bce60 + 0x103c) = 0xc;
  overlay_2_o2_text_font_800f35b8(1);
  overlay_2_o2_text_semi_800f33f8(0xffffffff);
  overlay_2_o2_text_fold_800f34c8(1,1,1);
  overlay_2_o2_text_frame_mode_800f34b0(1);
  iVar5 = _DAT_800bce60;
  *(undefined4 *)(DAT_80112dc4 + 0x50) = 0;
  uVar4 = 2;
  if (((*(uint *)(iVar5 + 0x96c) & 8) == 0) &&
     ((sVar3 = *(short *)(iVar5 + 0x954), sVar3 == 0 || (sVar3 == 3)))) {
    uVar4 = 1;
  }
  return uVar4;
}



/* 800cdaf4 */
/* upstream candidate. visible returns 1, 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_hangar_backdrop_fade_800cdaf4(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(DAT_80112dc4 + 0x50) * 0x8f;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x1f;
  }
  *(char *)(_DAT_800bce48 + 4) = (char)(iVar1 >> 5);
  iVar1 = *(int *)(DAT_80112dc4 + 0x50) * 0x87;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x1f;
  }
  *(char *)((int)_DAT_800bce48 + 0x11) = (char)(iVar1 >> 5);
  iVar1 = *(int *)(DAT_80112dc4 + 0x50) * 0x53;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x1f;
  }
  *(char *)((int)_DAT_800bce48 + 0x12) = (char)(iVar1 >> 5);
  iVar1 = DAT_80112dc4;
  *_DAT_800bce48 = *_DAT_800bce48 | 8;
  iVar2 = *(int *)(iVar1 + 0x50) + 1;
  *(int *)(iVar1 + 0x50) = iVar2;
  if (0x20 < iVar2) {
    *(undefined4 *)(iVar1 + 0x50) = 0;
    return 1;
  }
  return 0;
}



/* 800cdbf0 */
/* upstream candidate. visible returns 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_hangar_mode_begin_800cdbf0(void)

{
  if ((*(short *)(_DAT_800bce60 + 0x954) == 0) || (*(short *)(_DAT_800bce60 + 0x954) == 3)) {
    overlay_2_o2_hangar_fly_800ff2bc();
  }
  if ((*(short *)(_DAT_800bce60 + 0x954) == 2) || ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x20) != 0))
  {
    overlay_2_o2_hangar_fly_800ff2bc();
  }
  return 1;
}



/* 800cdbf8 */
/* unresolved. visible returns 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_entry_800cdbf8(void)

{
  int in_v0;
  
  if ((*(short *)(in_v0 + 0x954) == 0) || (*(short *)(in_v0 + 0x954) == 3)) {
    overlay_2_o2_hangar_fly_800ff2bc();
  }
  if ((*(short *)(_DAT_800bce60 + 0x954) == 2) || ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x20) != 0))
  {
    overlay_2_o2_hangar_fly_800ff2bc();
  }
  return 1;
}



/* 800cdc68 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_hangar_mode_active_800cdc68(void)

{
  short sVar1;
  undefined4 uVar2;
  
  sVar1 = *(short *)(_DAT_800bce60 + 0x954);
  if (((((sVar1 != 0) && (sVar1 != 3)) && (sVar1 != 2)) &&
      ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x20) == 0)) ||
     (uVar2 = 2, *(int *)(DAT_80112da8 + 0x14) != 1)) {
    uVar2 = 0;
  }
  return uVar2;
}



/* 800cdcd4 */
/* upstream candidate. Purpose unresolved */


undefined4 overlay_2_o2_phase7_800cdcd4(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = (*(code *)(&PTR_FUN_8010982c)[*(short *)(DAT_80112dc4 + 0x8a)])();
  if (iVar1 == 1) {
    *(short *)(DAT_80112dc4 + 0x8a) = *(short *)(DAT_80112dc4 + 0x8a) + 1;
    uVar2 = 0;
  }
  else if (iVar1 < 2) {
    uVar2 = 0;
  }
  else {
    uVar2 = 0x4000000;
    if (iVar1 == 2) {
      *(undefined2 *)(DAT_80112dc4 + 0x1c6) = 0;
    }
  }
  return uVar2;
}



/* 800cdd84 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_frontend_diagnostics_800cdd84(void)

{
  undefined2 uVar1;
  short sVar2;
  
  *(undefined2 *)(DAT_80112dc4 + 0x1b6) = *(undefined2 *)(DAT_80112dc4 + 0x1b4);
  uVar1 = func_0x800a2098(1);
  *(undefined2 *)(DAT_80112dc4 + 0x1b4) = uVar1;
  overlay_2_o2_text_font_800f35b8(1);
  overlay_2_o2_text_semi_800f33f8(2);
  overlay_2_o2_text_fold_800f34c8(1,1,1);
  overlay_2_o2_text_frame_mode_800f34b0(1);
  overlay_2_o2_text_at_800f33a8(10,10);
  overlay_2_o2_text_rgb_800f33d0(0x80,0x80,0x80);
  overlay_2_o2_text_printf_800f4ae0(s_CPU__3d____3d_800cbfec,(*(int *)(_DAT_800bce60 + 0x48) * 100) / 0xf0);
  overlay_2_o2_text_printf_800f4ae0(s_GPU__3d____3d_800cbffc,(*(int *)(_DAT_800bce60 + 0x4c) * 100) / 0xf0);
  overlay_2_o2_text_printf_800f4ae0(s_MEM__8X__8X__8d_800cc00c,*(int *)(_DAT_800bce60 + 0x18),
               *(int *)(_DAT_800bce60 + 0x1c),
               *(int *)(_DAT_800bce60 + 0x1c) - *(int *)(_DAT_800bce60 + 0x18));
  overlay_2_o2_text_printf_800f4ae0(s_PTA__3d____3d_800cc028,(*(int *)(DAT_80112dc4 + 0x1b8) * 100) / 0xf0);
  overlay_2_o2_text_printf_800f4ae0(s_FONT_COST____3d_800cc038,(int)*(short *)(DAT_80112dc4 + 0x1b6));
  sVar2 = func_0x800a2098(1);
  *(short *)(DAT_80112dc4 + 0x1b4) = sVar2 - *(short *)(DAT_80112dc4 + 0x1b4);
  return;
}



/* 800cdf40 */
/* upstream candidate. invokes gte_ldDQA, gte_ldDQB, gte_ldL11L12, gte_ldL13L21, gte_ldL22L23, gte_ldL31L32, gte_ldL33, gte_ldLB1LB2, gte_ldLB3, gte_ldLG2LG3, gte_ldLR1LR2, gte_ldLR3LG1, gte_ldbkdir, gte_ldfcdir */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_phase8_800cdf40(void)

{
  undefined2 *puVar1;
  uint *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  
  iVar3 = DAT_80112dc4;
  iVar6 = _DAT_800bce60;
  *(undefined4 *)(DAT_80112dc4 + 0x40) =
       *(undefined4 *)(DAT_80112dc4 + *(int *)(_DAT_800bce60 + 4) * 4 + 0x38);
  *(undefined4 *)(iVar3 + 0x274) = *(undefined4 *)(iVar3 + *(int *)(iVar6 + 4) * 4 + 0x278);
  uVar4 = *(undefined4 *)(iVar3 + *(int *)(iVar6 + 4) * 4);
  *(undefined4 *)(iVar3 + 8) = uVar4;
  func_0x800a8680(uVar4,0x10);
  iVar3 = DAT_80112dc4;
  iVar6 = _DAT_800bce60;
                    /* Probable PsyQ macro: addPrim(). */
  **(uint **)(DAT_80112dc4 + 8) =
       **(uint **)(DAT_80112dc4 + 8) & 0xff000000 | **(uint **)(_DAT_800bce60 + 8) & 0xffffff;
  **(uint **)(iVar6 + 8) =
       **(uint **)(iVar6 + 8) & 0xff000000 | *(int *)(iVar3 + 8) + 0x3cU & 0xffffff;
  overlay_2_o2_text_frame_800f3db4(*(undefined4 *)(iVar3 + 8));
  overlay_2_entry_800ff100(*(int *)(DAT_80112dc4 + 8) + 0x3c);
  uVar4 = *(undefined4 *)(DAT_80112dc4 + *(int *)(_DAT_800bce60 + 4) * 4 + 0xc);
  *(undefined4 *)(DAT_80112dc4 + 0x14) = uVar4;
  func_0x800a8680(uVar4,0x100);
  iVar6 = DAT_80112dc4;
                    /* Probable PsyQ macro: addPrim(). */
  **(uint **)(DAT_80112dc4 + 0x14) =
       **(uint **)(DAT_80112dc4 + 0x14) & 0xff000000 |
       *(uint *)(*(int *)(DAT_80112dc4 + 8) + 4) & 0xffffff;
  iVar3 = _DAT_800bce60;
  iVar5 = *(int *)(iVar6 + 8);
  *(uint *)(iVar5 + 4) =
       *(uint *)(iVar5 + 4) & 0xff000000 | *(int *)(iVar6 + 0x14) + 0x3fcU & 0xffffff;
  iVar6 = _DAT_800bce54;
  *(undefined4 *)(_DAT_800bce54 + 0x10) =
       *(undefined4 *)(_DAT_800bce54 + *(int *)(iVar3 + 4) * 4 + 0x18);
  *(undefined4 *)(iVar6 + 0x14) = *(undefined4 *)(iVar6 + *(int *)(iVar3 + 4) * 4 + 0x20);
  gte_ldbkdir(0xc00,0xc00,0xc00);
  gte_ldfcdir(0x600,0x600,0x600);
  gte_ldDQA(0xffff8800);
  gte_ldDQB(0x3000000);
  gte_ldL11L12(0x8000000);
  gte_ldL13L21(0x4000000);
  gte_ldL22L23(0x400);
  gte_ldL31L32(0x400fc00);
  gte_ldL33(0);
  gte_ldLR1LR2(0x2000400);
  gte_ldLR3LG1(0x4000200);
  gte_ldLG2LG3(0x2000200);
  gte_ldLB1LB2(0x2000400);
  gte_ldLB3(0x200);
  overlay_2_o2_flag_800def94(0x14,(*(uint *)(iVar3 + 0x124) & 0x10) != 0);
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x20) = *(undefined *)(_DAT_800bce60 + 0x394);
  (**(code **)((&PTR_PTR_FUN_80109814)[*(byte *)(DAT_80112dc4 + 0x7c)] +
              (uint)*(byte *)(DAT_80112dc4 + 0x7d) * 4))();
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
    if ((*(char *)(DAT_80112dc4 + 0x7c) == '\x01') || (*(short *)(DAT_80112dc4 + 0x84) == 6))
    goto LAB_800ce29c;
    if (*(char *)(DAT_80112dc4 + 0x7c) == '\0') {
      iVar6 = *(byte *)(DAT_80112dc4 + 0x7e) + 1;
    }
    else {
      iVar6 = *(byte *)(DAT_80112dc4 + 0x7e) + 5;
    }
  }
  else {
    if (*(short *)(DAT_80112dc4 + 0x84) == 6) goto LAB_800ce29c;
    if (*(char *)(DAT_80112dc4 + 0x7c) == '\0') {
      iVar6 = *(byte *)(DAT_80112dc4 + 0x7e) + 9;
    }
    else {
      iVar6 = 5;
    }
  }
  overlay_2_o2_flag_800def94(0x2c,iVar6);
LAB_800ce29c:
  uVar4 = overlay_2_o2_hangar_draw_80101fec(*(undefined4 *)(DAT_80112dc4 + 0x274));
  *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar4;
  uVar4 = overlay_2_o2_screens_frame_800e2494();
  iVar3 = DAT_80112dc4;
  *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar4;
  iVar6 = _DAT_800bce60;
  *(int *)(iVar3 + 0x4c) = *(int *)(iVar3 + 0x4c) + 1;
  if ((*(uint *)(iVar6 + 0x124) & 0x10) == 0) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x28) = 0;
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x28) = 1;
  }
  if (*(int *)(DAT_80112dc4 + 0x94) == 0) {
    if (*(char *)(DAT_80112dc4 + 0x7f) == '\x01') {
      func_0x8002dde0();
      func_0x8002c6a8(0,0);
      iVar6 = _DAT_800bce60;
      *_DAT_800bce48 = *_DAT_800bce48 | 4;
      uVar4 = 0x60000004;
      *(undefined2 *)(iVar6 + 0x390) = *(undefined2 *)(iVar6 + 0x38c);
      *(undefined2 *)(iVar6 + 0x392) = *(undefined2 *)(iVar6 + 0x38e);
    }
    else {
      uVar4 = 0;
      if (*(int *)(DAT_80112dc4 + 0x11c) == 1) {
        func_0x8002dde0();
        func_0x8002c6a8(0,0);
        puVar2 = _DAT_800bce48;
        *(undefined4 *)(_DAT_800bce60 + 0x3a0) = 3;
        uVar4 = 0x60000005;
        *puVar2 = *puVar2 | 4;
      }
    }
  }
  else {
    func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x130));
    func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x134));
    func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x138));
    func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x13c));
    func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x140));
    func_0x8002daf4();
    func_0x8002dde0();
    func_0x8002c6a8(0,0);
    iVar3 = DAT_80112dc4;
    *_DAT_800bce48 = *_DAT_800bce48 | 4;
    iVar6 = _DAT_800bce60;
    if (*(char *)(iVar3 + 0x94) == '\x04') {
      puVar1 = (undefined2 *)(_DAT_800bce60 + 0x38e);
      *(undefined2 *)(_DAT_800bce60 + 0x390) = *(undefined2 *)(_DAT_800bce60 + 0x38c);
      *(undefined2 *)(iVar6 + 0x392) = *puVar1;
    }
    uVar4 = *(undefined4 *)(DAT_80112dc4 + 0x94);
  }
  return uVar4;
}



/* 800ce4d0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_frontend_archive_replace_800ce4d0(void)

{
  undefined4 uVar1;
  int iVar2;
  
  func_0x80027538(**(undefined4 **)(DAT_80112dc4 + 0x24));
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(_DAT_800bce50 + 0x60) = 0x73;
  uVar1 = func_0x8002c63c(iVar2,1);
  uVar1 = func_0x80027410(uVar1);
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(_DAT_800bce60 + 0x44) = 1;
  func_0x8002c82c(iVar2,1,uVar1,0x8009b904);
  return;
}



/* 800ce4d8 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800ce4d8(void)

{
  int in_v0;
  undefined4 uVar1;
  int iVar2;
  
  func_0x80027538(**(undefined4 **)(in_v0 + 0x24));
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(_DAT_800bce50 + 0x60) = 0x73;
  uVar1 = func_0x8002c63c(iVar2,1);
  uVar1 = func_0x80027410(uVar1);
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(_DAT_800bce60 + 0x44) = 1;
  func_0x8002c82c(iVar2,1,uVar1,0x8009b904);
  return;
}



/* 800ce554 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_aircraft_load_begin_800ce554(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined4 unaff_s2;
  
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
    iVar3 = overlay_2_o2_aircraft_group_800fe6e0((int)*(short *)(_DAT_800bce60 + 0x38c),0);
  }
  else {
    iVar3 = *(int *)(DAT_80112dc4 + 0xc4);
  }
  if (param_1 == 0) {
    iVar2 = _DAT_800bce50 + 0x60;
    *(int *)(_DAT_800bce50 + 0x60) = (int)u_utvwx_80109840[iVar3];
    uVar1 = func_0x8002c63c(iVar2);
    unaff_s2 = func_0x80027410(uVar1);
    *(undefined4 *)(DAT_80112dc4 + 0x108) = unaff_s2;
  }
  iVar2 = DAT_80112dc4;
  if (param_1 == 1) {
    *(int *)(_DAT_800bce50 + 0x60) = (int)u_utvwx_80109840[iVar3];
    unaff_s2 = *(undefined4 *)(iVar2 + 0x108);
  }
  uVar1 = overlay_2_o2_aircraft_count_800fe764((int)*(short *)(_DAT_800bce60 + 0x38c),iVar3);
  iVar3 = _DAT_800bce60;
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(DAT_80112dc4 + 0xe4) = uVar1;
  *(undefined4 *)(iVar3 + 0x44) = 1;
  func_0x8002c82c(iVar2,1,unaff_s2,0x8009b904);
  *(short *)(DAT_80112dc4 + 0x1c6) = *(short *)(DAT_80112dc4 + 0x1c6) + 1;
  return;
}



/* 800ce55c */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800ce55c(int param_1)

{
  undefined4 uVar1;
  int in_v1;
  int iVar2;
  int iVar3;
  undefined4 unaff_s2;
  
  if ((*(uint *)(in_v1 + 0x96c) & 0x10) == 0) {
    iVar3 = overlay_2_o2_aircraft_group_800fe6e0((int)*(short *)(in_v1 + 0x38c),0);
  }
  else {
    iVar3 = *(int *)(DAT_80112dc4 + 0xc4);
  }
  if (param_1 == 0) {
    iVar2 = _DAT_800bce50 + 0x60;
    *(int *)(_DAT_800bce50 + 0x60) = (int)u_utvwx_80109840[iVar3];
    uVar1 = func_0x8002c63c(iVar2);
    unaff_s2 = func_0x80027410(uVar1);
    *(undefined4 *)(DAT_80112dc4 + 0x108) = unaff_s2;
  }
  iVar2 = DAT_80112dc4;
  if (param_1 == 1) {
    *(int *)(_DAT_800bce50 + 0x60) = (int)u_utvwx_80109840[iVar3];
    unaff_s2 = *(undefined4 *)(iVar2 + 0x108);
  }
  uVar1 = overlay_2_o2_aircraft_count_800fe764((int)*(short *)(_DAT_800bce60 + 0x38c),iVar3);
  iVar3 = _DAT_800bce60;
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(DAT_80112dc4 + 0xe4) = uVar1;
  *(undefined4 *)(iVar3 + 0x44) = 1;
  func_0x8002c82c(iVar2,1,unaff_s2,0x8009b904);
  *(short *)(DAT_80112dc4 + 0x1c6) = *(short *)(DAT_80112dc4 + 0x1c6) + 1;
  return;
}



/* 800ce6b0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_aircraft_load_wait_800ce6b0(void)

{
  if (*(int *)(_DAT_800bce60 + 0x44) == 0) {
    *(short *)(DAT_80112dc4 + 0x1c6) = *(short *)(DAT_80112dc4 + 0x1c6) + 1;
  }
  return;
}



/* 800ce6ec */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_aircraft_load_relocate_800ce6ec(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  
  puVar2 = (undefined4 *)func_0x80027338(*(undefined4 *)(_DAT_800bce50 + 0x60));
  iVar1 = DAT_80112dc4;
  *(undefined4 **)(DAT_80112dc4 + 0x24) = puVar2;
  *(undefined4 *)(iVar1 + 0xb8) = *puVar2;
  uVar3 = func_0x80027338(*(undefined4 *)(*(int *)(iVar1 + 0x24) + 4));
  iVar1 = DAT_80112dc4;
  *(undefined4 *)(DAT_80112dc4 + 0xf4) = uVar3;
  *(undefined2 *)(iVar1 + 0x1c6) = 3;
  return;
}



/* 800ce6f4 */
/* unresolved. Purpose unresolved */


void overlay_2_entry_800ce6f4(void)

{
  int iVar1;
  int in_v0;
  undefined4 *puVar2;
  undefined4 uVar3;
  
  puVar2 = (undefined4 *)func_0x80027338(*(undefined4 *)(in_v0 + 0x60));
  iVar1 = DAT_80112dc4;
  *(undefined4 **)(DAT_80112dc4 + 0x24) = puVar2;
  *(undefined4 *)(iVar1 + 0xb8) = *puVar2;
  uVar3 = func_0x80027338(*(undefined4 *)(*(int *)(iVar1 + 0x24) + 4));
  iVar1 = DAT_80112dc4;
  *(undefined4 *)(DAT_80112dc4 + 0xf4) = uVar3;
  *(undefined2 *)(iVar1 + 0x1c6) = 3;
  return;
}



/* 800ce754 */
/* upstream candidate. body: return; */


void overlay_2_o2_aircraft_load_idle_800ce754(void)

{
  return;
}



/* 800ce75c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_frontend_archive_first_800ce75c(void)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(_DAT_800bce50 + 0x60) = 0x79;
  uVar1 = func_0x8002c63c(iVar2,1);
  uVar1 = func_0x80027410(uVar1);
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(DAT_80112dc4 + 0x108) = uVar1;
  *(undefined4 *)(_DAT_800bce60 + 0x44) = 1;
  func_0x8002c82c(iVar2,1,uVar1,0x8009b904);
  *(short *)(DAT_80112dc4 + 0x1c6) = *(short *)(DAT_80112dc4 + 0x1c6) + 1;
  return;
}



/* 800ce7ec */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_frontend_images_upload_800ce7ec(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  
  if (*(int *)(_DAT_800bce60 + 0x44) != 1) {
    *(undefined4 *)(DAT_80112dc4 + 0x28) = *(undefined4 *)(_DAT_800bce50 + 0x60);
    puVar2 = (undefined4 *)func_0x80027338();
    overlay_2_o2_upload_pack_800ecda8(puVar2[2]);
    func_0x80027538(puVar2[2]);
    uVar3 = func_0x80027338(*puVar2);
    *(undefined4 *)(DAT_80112dc4 + 0x1d4) = uVar3;
    uVar3 = func_0x80027338(puVar2[1]);
    iVar1 = DAT_80112dc4;
    *(undefined4 *)(DAT_80112dc4 + 0x1dc) = uVar3;
    *(undefined2 *)(iVar1 + 0x1c6) = 3;
  }
  return;
}



/* 800ce7f4 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800ce7f4(void)

{
  int iVar1;
  int in_v0;
  undefined4 *puVar2;
  undefined4 uVar3;
  
  if (*(int *)(in_v0 + 0x44) != 1) {
    *(undefined4 *)(DAT_80112dc4 + 0x28) = *(undefined4 *)(_DAT_800bce50 + 0x60);
    puVar2 = (undefined4 *)func_0x80027338();
    overlay_2_o2_upload_pack_800ecda8(puVar2[2]);
    func_0x80027538(puVar2[2]);
    uVar3 = func_0x80027338(*puVar2);
    *(undefined4 *)(DAT_80112dc4 + 0x1d4) = uVar3;
    uVar3 = func_0x80027338(puVar2[1]);
    iVar1 = DAT_80112dc4;
    *(undefined4 *)(DAT_80112dc4 + 0x1dc) = uVar3;
    *(undefined2 *)(iVar1 + 0x1c6) = 3;
  }
  return;
}



/* 800ce894 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_frontend_archive_second_800ce894(void)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(_DAT_800bce50 + 0x60) = 0x7a;
  uVar1 = func_0x8002c63c(iVar2,1);
  uVar1 = func_0x80027410(uVar1);
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(DAT_80112dc4 + 0x108) = uVar1;
  *(undefined4 *)(_DAT_800bce60 + 0x44) = 1;
  func_0x8002c82c(iVar2,1,uVar1,0x8009b904);
  *(short *)(DAT_80112dc4 + 0x1c6) = *(short *)(DAT_80112dc4 + 0x1c6) + 1;
  return;
}



/* 800ce924 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_frontend_three_images_upload_800ce924(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  
  if (*(int *)(_DAT_800bce60 + 0x44) != 1) {
    *(undefined4 *)(DAT_80112dc4 + 0x28) = *(undefined4 *)(_DAT_800bce50 + 0x60);
    puVar2 = (undefined4 *)func_0x80027338();
    overlay_2_o2_upload_pack_800ecda8(puVar2[3]);
    func_0x80027538(puVar2[3]);
    uVar3 = func_0x80027338(*puVar2);
    *(undefined4 *)(DAT_80112dc4 + 0x1d4) = uVar3;
    uVar3 = func_0x80027338(puVar2[1]);
    *(undefined4 *)(DAT_80112dc4 + 0x1d8) = uVar3;
    uVar3 = func_0x80027338(puVar2[2]);
    iVar1 = DAT_80112dc4;
    *(undefined4 *)(DAT_80112dc4 + 0x1dc) = uVar3;
    *(undefined2 *)(iVar1 + 0x1c6) = 3;
  }
  return;
}



/* 800ce92c */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800ce92c(void)

{
  int iVar1;
  int in_v0;
  undefined4 *puVar2;
  undefined4 uVar3;
  
  if (*(int *)(in_v0 + 0x44) != 1) {
    *(undefined4 *)(DAT_80112dc4 + 0x28) = *(undefined4 *)(_DAT_800bce50 + 0x60);
    puVar2 = (undefined4 *)func_0x80027338();
    overlay_2_o2_upload_pack_800ecda8(puVar2[3]);
    func_0x80027538(puVar2[3]);
    uVar3 = func_0x80027338(*puVar2);
    *(undefined4 *)(DAT_80112dc4 + 0x1d4) = uVar3;
    uVar3 = func_0x80027338(puVar2[1]);
    *(undefined4 *)(DAT_80112dc4 + 0x1d8) = uVar3;
    uVar3 = func_0x80027338(puVar2[2]);
    iVar1 = DAT_80112dc4;
    *(undefined4 *)(DAT_80112dc4 + 0x1dc) = uVar3;
    *(undefined2 *)(iVar1 + 0x1c6) = 3;
  }
  return;
}



/* 800ce9e4 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_frontend_archive_third_800ce9e4(void)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(_DAT_800bce50 + 0x60) = 0x7b;
  uVar1 = func_0x8002c63c(iVar2,1);
  uVar1 = func_0x80027410(uVar1);
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(_DAT_800bce60 + 0x44) = 1;
  func_0x8002c82c(iVar2,1,uVar1,0x8009b904);
  *(short *)(DAT_80112dc4 + 0x1c6) = *(short *)(DAT_80112dc4 + 0x1c6) + 1;
  return;
}



/* 800cea6c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_frontend_images_relocate_800cea6c(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  
  if (*(int *)(_DAT_800bce60 + 0x44) != 1) {
    *(undefined4 *)(DAT_80112dc4 + 0x28) = *(undefined4 *)(_DAT_800bce50 + 0x60);
    puVar2 = (undefined4 *)func_0x80027338();
    uVar3 = func_0x80027338(*puVar2);
    *(undefined4 *)(DAT_80112dc4 + 0x1d4) = uVar3;
    uVar3 = func_0x80027338(puVar2[1]);
    iVar1 = DAT_80112dc4;
    *(undefined4 *)(DAT_80112dc4 + 0x1dc) = uVar3;
    *(undefined2 *)(iVar1 + 0x1c6) = 3;
  }
  return;
}



/* 800cea74 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800cea74(void)

{
  int iVar1;
  int in_v0;
  undefined4 *puVar2;
  undefined4 uVar3;
  
  if (*(int *)(in_v0 + 0x44) != 1) {
    *(undefined4 *)(DAT_80112dc4 + 0x28) = *(undefined4 *)(_DAT_800bce50 + 0x60);
    puVar2 = (undefined4 *)func_0x80027338();
    uVar3 = func_0x80027338(*puVar2);
    *(undefined4 *)(DAT_80112dc4 + 0x1d4) = uVar3;
    uVar3 = func_0x80027338(puVar2[1]);
    iVar1 = DAT_80112dc4;
    *(undefined4 *)(DAT_80112dc4 + 0x1dc) = uVar3;
    *(undefined2 *)(iVar1 + 0x1c6) = 3;
  }
  return;
}



/* 800ceafc */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_dialog_load_base_800ceafc(void)

{
  undefined4 uVar1;
  int iVar2;
  
  DAT_80112ddc = func_0x80027410(0x144);
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(_DAT_800bce50 + 0x60) = 0x73;
  uVar1 = func_0x8002c63c(iVar2,1);
  uVar1 = func_0x80027410(uVar1);
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(_DAT_800bce60 + 0x44) = 1;
  func_0x8002c82c(iVar2,1,uVar1,0x8009b904);
  *(short *)(DAT_80112dc4 + 0x1c6) = *(short *)(DAT_80112dc4 + 0x1c6) + 1;
  return;
}



/* 800ceb94 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_dialog_archive_install_800ceb94(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  if (*(int *)(_DAT_800bce60 + 0x44) != 1) {
    if (*(char *)(_DAT_800bce60 + 0x95f) == '\0') {
      *(undefined2 *)(DAT_80112dc4 + 0x1c6) = 3;
    }
    else {
      iVar1 = func_0x80027338(*(undefined4 *)(_DAT_800bce50 + 0x60));
      *(int *)(DAT_80112dc4 + 0x1c) = iVar1;
      uVar2 = func_0x80027338(*(undefined4 *)(iVar1 + 4));
      overlay_2_o2_set_scripts_800de908(uVar2,0x16,2);
      iVar1 = DAT_80112dc4;
      iVar3 = *(int *)(DAT_80112dc4 + 0x1c);
      *(undefined4 *)(DAT_80112dc4 + 0x98) = *(undefined4 *)(*(int *)(DAT_80112dc4 + 0x1c) + 8);
      *(undefined4 *)(iVar1 + 0xa0) = *(undefined4 *)(iVar3 + 0x10);
      *(undefined4 *)(iVar1 + 0xa4) = *(undefined4 *)(iVar3 + 0x14);
      uVar2 = *(undefined4 *)(iVar3 + 0x18);
      *(short *)(iVar1 + 0x1c6) = *(short *)(iVar1 + 0x1c6) + 1;
      *(undefined4 *)(iVar1 + 0xa8) = uVar2;
    }
  }
  return;
}



/* 800ceb9c */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800ceb9c(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  if (*(int *)(param_1 + 0x44) != 1) {
    if (*(char *)(param_1 + 0x95f) == '\0') {
      *(undefined2 *)(DAT_80112dc4 + 0x1c6) = 3;
    }
    else {
      iVar1 = func_0x80027338(*(undefined4 *)(_DAT_800bce50 + 0x60));
      *(int *)(DAT_80112dc4 + 0x1c) = iVar1;
      uVar2 = func_0x80027338(*(undefined4 *)(iVar1 + 4));
      overlay_2_o2_set_scripts_800de908(uVar2,0x16,2);
      iVar1 = DAT_80112dc4;
      iVar3 = *(int *)(DAT_80112dc4 + 0x1c);
      *(undefined4 *)(DAT_80112dc4 + 0x98) = *(undefined4 *)(*(int *)(DAT_80112dc4 + 0x1c) + 8);
      *(undefined4 *)(iVar1 + 0xa0) = *(undefined4 *)(iVar3 + 0x10);
      *(undefined4 *)(iVar1 + 0xa4) = *(undefined4 *)(iVar3 + 0x14);
      uVar2 = *(undefined4 *)(iVar3 + 0x18);
      *(short *)(iVar1 + 0x1c6) = *(short *)(iVar1 + 0x1c6) + 1;
      *(undefined4 *)(iVar1 + 0xa8) = uVar2;
    }
  }
  return;
}



/* 800cec70 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_dialog_load_extra_800cec70(void)

{
  undefined4 uVar1;
  int iVar2;
  
  DAT_80112ddc = func_0x80027410(0x144);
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



/* 800ced08 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_aircraft_request_ready_800ced08(void)

{
  if (*(int *)(_DAT_800bce60 + 0x44) != 1) {
    *(undefined2 *)(DAT_80112dc4 + 0x1c6) = 3;
  }
  return;
}



/* 800ced38 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_aircraft_screen_wait_800ced38(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_entry_state_800ded38(0,1);
  if (iVar1 == 0) {
    *(int *)(DAT_80112dc4 + 0x1a4) = *(int *)(DAT_80112dc4 + 0x1a4) + 1;
  }
  iVar1 = overlay_2_o2_fade_state_800dee84(1);
  if (iVar1 == 2) {
    *(short *)(DAT_80112dc4 + 0x1c4) = *(short *)(DAT_80112dc4 + 0x1c4) + 1;
  }
  return;
}



/* 800ceda8 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_aircraft_choice_input_800ceda8(void)

{
  char *pcVar1;
  char cVar2;
  int iVar3;
  
  overlay_2_o2_marker_grid_draw_800e18b8();
  iVar3 = _DAT_800bce60;
  if ((((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
      ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) && (*(short *)(DAT_80112dc4 + 0x1c6) == 3))
  {
    pcVar1 = (char *)(DAT_80112dc4 + 0x7e);
    *(short *)(DAT_80112dc4 + 0x1c4) = *(short *)(DAT_80112dc4 + 0x1c4) + 1;
    if (*pcVar1 == '\0') {
      if ((*(uint *)(iVar3 + 0x96c) & 0x10) == 0) {
        overlay_2_o2_entry_leave_800decd4(0,1);
      }
      if ((*(char *)(DAT_80112dc4 + 0x7e) == '\0') &&
         ((*(short *)(_DAT_800bce60 + 0x38c) == 0x3b || (*(short *)(_DAT_800bce60 + 0x954) == 3))))
      {
        *(undefined2 *)(DAT_80112dc4 + 0x1c6) = 8;
      }
    }
    if (*(char *)(DAT_80112dc4 + 0x7e) == '\x01') {
      if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
        func_0x80027538(*(undefined4 *)(DAT_80112dc4 + 0x108));
        *(undefined2 *)(DAT_80112dc4 + 0x1c6) = 4;
      }
      else {
        *(undefined2 *)(DAT_80112dc4 + 0x1c6) = 3;
      }
    }
    if (*(char *)(DAT_80112dc4 + 0x7e) == '\x02') {
      func_0x80027538(*(undefined4 *)(DAT_80112dc4 + 0x108));
      DAT_80112db8 = func_0x80027410(0xbc);
      *(undefined2 *)(DAT_80112dc4 + 0x1c6) = 6;
    }
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    if (*(char *)(DAT_80112dc4 + 0x7e) == '\0') {
      overlay_2_o2_hangar_effect2_exit_80100994();
    }
    if (*(char *)(DAT_80112dc4 + 0x7e) == '\x03') {
      func_0x80027538(*(undefined4 *)(DAT_80112dc4 + 0x108));
      *(undefined2 *)(DAT_80112dc4 + 0x1c6) = 10;
    }
    func_0x8002db4c(0x3c);
  }
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
    if (((*(uint *)(_DAT_800bce60 + 0x130) & 8) == 0) || (*(short *)(DAT_80112dc4 + 0x1c6) != 3)) {
      if (((*(uint *)(_DAT_800bce60 + 0x130) & 4) == 0) ||
         (((*(short *)(DAT_80112dc4 + 0x1c6) != 3 || (iVar3 = overlay_2_o2_entry_state_800ded38(0,1), iVar3 == 2)) ||
          (*(short *)(DAT_80112dc4 + 0x1c6) != 3)))) goto LAB_800cf1ac;
      cVar2 = *(char *)(DAT_80112dc4 + 0x7e) + -1;
      if (*(char *)(DAT_80112dc4 + 0x7e) == '\0') {
        *(undefined *)(DAT_80112dc4 + 0x7e) = 3;
        goto LAB_800cf1a4;
      }
    }
    else {
      iVar3 = overlay_2_o2_entry_state_800ded38(0,1);
      if ((iVar3 == 2) || (*(short *)(DAT_80112dc4 + 0x1c6) != 3)) goto LAB_800cf1ac;
      cVar2 = *(byte *)(DAT_80112dc4 + 0x7e) + 1;
      if (2 < *(byte *)(DAT_80112dc4 + 0x7e)) goto LAB_800cf124;
    }
LAB_800cf030:
    *(char *)(DAT_80112dc4 + 0x7e) = cVar2;
  }
  else {
    if (((*(uint *)(_DAT_800bce60 + 0x130) & 8) == 0) || (*(short *)(DAT_80112dc4 + 0x1c6) != 3)) {
      if (((*(uint *)(_DAT_800bce60 + 0x130) & 4) == 0) ||
         (((*(short *)(DAT_80112dc4 + 0x1c6) != 3 || (iVar3 = overlay_2_o2_entry_state_800ded38(0,1), iVar3 == 2)) ||
          (*(short *)(DAT_80112dc4 + 0x1c6) != 3)))) goto LAB_800cf1ac;
      cVar2 = *(char *)(DAT_80112dc4 + 0x7e) + -1;
      if (*(char *)(DAT_80112dc4 + 0x7e) == '\0') {
        cVar2 = '\x01';
      }
      goto LAB_800cf030;
    }
    iVar3 = overlay_2_o2_entry_state_800ded38(0,1);
    if ((iVar3 == 2) || (*(short *)(DAT_80112dc4 + 0x1c6) != 3)) goto LAB_800cf1ac;
    cVar2 = *(char *)(DAT_80112dc4 + 0x7e) + '\x01';
    if (*(char *)(DAT_80112dc4 + 0x7e) == '\0') goto LAB_800cf030;
LAB_800cf124:
    *(undefined *)(DAT_80112dc4 + 0x7e) = 0;
  }
LAB_800cf1a4:
  func_0x8002db4c(0x3d);
LAB_800cf1ac:
  overlay_2_o2_marker_spread_800e1334();
  overlay_2_o2_marker_map_draw_800e14d0();
  overlay_2_o2_marker_tick_800e1258();
  return;
}



/* 800cf1dc */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_aircraft_choice_apply_800cf1dc(void)

{
  byte bVar1;
  int iVar2;
  
  iVar2 = overlay_2_o2_fade_state_800dee84(1);
  if (iVar2 != 0) {
    return;
  }
  if (*(short *)(DAT_80112dc4 + 0x1c6) != 3) {
    return;
  }
  bVar1 = *(byte *)(DAT_80112dc4 + 0x7e);
  if (bVar1 == 1) {
    if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
      *(undefined *)(DAT_80112dc4 + 0x7c) = 2;
    }
    else {
      *(undefined *)(DAT_80112dc4 + 0x7f) = 1;
      *(uint *)(_DAT_800bce60 + 0x96c) = *(uint *)(_DAT_800bce60 + 0x96c) | 2;
    }
    goto LAB_800cf348;
  }
  if (bVar1 < 2) {
    if ((bVar1 != 0) ||
       (*(undefined *)(DAT_80112dc4 + 0x7c) = 1,
       *(short *)(&DAT_801127ac + *(short *)(_DAT_800bce60 + 0x38c) * 0xc) == -1))
    goto LAB_800cf348;
    overlay_2_o2_entry_enter_800debb8(0,5);
    overlay_2_o2_entry_enter_800debb8(0,6);
    overlay_2_o2_entry_set_800deb5c(0,7,0,0,0x1fa,0);
    overlay_2_o2_group_set_800dedf0(0,0xe1);
    overlay_2_o2_fade_set_800dee08(1,1,0,0x28);
  }
  else {
    if (bVar1 == 2) {
      *(undefined *)(DAT_80112dc4 + 0x7c) = 3;
      goto LAB_800cf348;
    }
    if (bVar1 != 3) goto LAB_800cf348;
    *(undefined *)(DAT_80112dc4 + 0x7c) = 4;
  }
  func_0x8002db4c(0x5a);
LAB_800cf348:
  *(undefined *)(DAT_80112dc4 + 0x7d) = 0;
  return;
}



/* 800cf364 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_aircraft_screen_begin_800cf364(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = DAT_80112dc4;
  *(undefined2 *)(DAT_80112dc4 + 0x1c4) = 0;
  *(undefined4 *)(iVar1 + 0x50) = 0;
  *(undefined *)(iVar1 + 0x7d) = 1;
  overlay_2_o2_fade_set_800dee08(1,1,0,0x28);
  overlay_2_o2_fade_set_800dee08(2,1,0,0x28);
  overlay_2_o2_prims_setup_800de79c();
  overlay_2_o2_marker_select_800e11f4(1,0);
  overlay_2_o2_entry_reset_800deca8(0,2);
  if (*(char *)(DAT_80112dc4 + 0x7e) == '\x04') {
    overlay_2_o2_entry_enter_800debb8(0,1);
    overlay_2_o2_entry_reset_800deca8(0,0);
    overlay_2_o2_fade_set_800dee08(0xf,1,0,0x19);
    *(undefined *)(DAT_80112dc4 + 0x7e) = 0;
  }
  overlay_2_o2_group_set_800dedf0(0,7);
  overlay_2_o2_group_set_800dedf0(2,0);
  overlay_2_o2_flag_800def94(1,*(byte *)(DAT_80112dc4 + 0x7e) + 1);
  uVar2 = overlay_2_o2_aircraft_group_800fe6e0((int)*(short *)(_DAT_800bce60 + 0x38c),(int)*(short *)(_DAT_800bce60 + 0x38e)
                      );
  *(undefined4 *)(DAT_80112dc4 + 0xc4) = uVar2;
  func_0x8002db4c(0x5a);
  overlay_2_o2_hangar_sounds_restart_800f3218(0);
  return;
}



/* 800cf494 */
/* upstream candidate. body: (*(code *)(&PTR_FUN_80109884)[*(short *)(DAT_80112dc4 + 0x1c4)])(); (*(code *)(&PTR_FUN_8010984c)[*(short *)(DAT_80112dc4 + 0x1c6)])(0); return; */


void overlay_2_o2_aircraft_menu_tick_800cf494(void)

{
  (*(code *)(&PTR_FUN_80109884)[*(short *)(DAT_80112dc4 + 0x1c4)])();
  (*(code *)(&PTR_FUN_8010984c)[*(short *)(DAT_80112dc4 + 0x1c6)])(0);
  return;
}



/* 800cf504 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_selector_image_800cf504(int param_1,int param_2)

{
  overlay_2_o2_upload_tim_positioned_800ed000(*(undefined4 *)
                ((uint)*(byte *)(DAT_80112dd0 + param_2 + param_1 * 4 + 0x204) * 4 +
                *(int *)(DAT_80112dc4 + 0x1d4)),0x3c0,0x154,0x180,6);
  return;
}



/* 800cf564 */
/* upstream candidate. loop */


void overlay_2_o2_selector_image_column_800cf564(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = *(int *)(DAT_80112dd0 + 0x254);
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
      if (iVar3 < *(int *)(DAT_80112dd0 + 0x254)) {
        overlay_2_o2_upload_tim_positioned_800ed000(*(undefined4 *)
                      ((uint)*(byte *)(DAT_80112dd0 + iVar3 + 0x204) * 4 +
                      *(int *)(DAT_80112dc4 + 0x1d4)),0x3c0,iVar2,0x180,6);
      }
      iVar1 = iVar1 + 1;
      iVar2 = iVar2 + 0x12;
    } while (iVar1 < iVar4);
  }
  return;
}



/* 800cf56c */
/* unresolved. loop */


void overlay_2_entry_800cf56c(int param_1)

{
  int in_v0;
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = *(int *)(in_v0 + 0x254);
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
      if (iVar3 < *(int *)(DAT_80112dd0 + 0x254)) {
        overlay_2_o2_upload_tim_positioned_800ed000(*(undefined4 *)
                      ((uint)*(byte *)(DAT_80112dd0 + iVar3 + 0x204) * 4 +
                      *(int *)(DAT_80112dc4 + 0x1d4)),0x3c0,iVar2,0x180,6);
      }
      iVar1 = iVar1 + 1;
      iVar2 = iVar2 + 0x12;
    } while (iVar1 < iVar4);
  }
  return;
}



/* 800cf640 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_selector_palette_800cf640(int param_1)

{
  param_1 = param_1 + (uint)*(byte *)(DAT_80112dd0 + 2) * 4;
  if (param_1 < *(int *)(DAT_80112dd0 + 0x254)) {
    overlay_2_o2_upload_tim_positioned_800ed000(*(undefined4 *)
                  ((uint)*(byte *)(DAT_80112dd0 + param_1 + 0x204) * 4 +
                  *(int *)(DAT_80112dc4 + 0x1dc)),0x3c0,0x100,0x300,1);
  }
  return;
}



/* 800cf648 */
/* unresolved. Purpose unresolved */


void overlay_2_entry_800cf648(int param_1,int param_2)

{
  param_1 = param_1 + (uint)*(byte *)(param_2 + 2) * 4;
  if (param_1 < *(int *)(param_2 + 0x254)) {
    overlay_2_o2_upload_tim_positioned_800ed000(*(undefined4 *)
                  ((uint)*(byte *)(param_2 + param_1 + 0x204) * 4 + *(int *)(DAT_80112dc4 + 0x1dc)),
                 0x3c0,0x100,0x300,1);
  }
  return;
}



/* 800cf6b0 */
/* upstream candidate. body: *(undefined *)(DAT_80112dd0 + 4) = 0; return; */


void overlay_2_o2_selector_completion_clear_800cf6b0(void)

{
  *(undefined *)(DAT_80112dd0 + 4) = 0;
  return;
}



/* 800cf6c0 */
/* upstream candidate. loop */


void overlay_2_o2_selector_strips_800cf6c0(void)

{
  int iVar1;
  int iVar2;
  uint *puVar3;
  uint *puVar4;
  int iVar5;
  char cVar6;
  short sVar7;
  int iVar8;
  
  iVar8 = 0;
  sVar7 = 0x78;
  cVar6 = '\0';
  iVar5 = 0;
  do {
    iVar8 = iVar8 + 1;
    puVar4 = (uint *)(*(int *)(DAT_80112dd0 + 0x200) + iVar5);
    *(undefined *)((int)puVar4 + 3) = 4;
                    /* Probable PsyQ macro: setSprt() */
    *(undefined *)((int)puVar4 + 7) = 100;
    *(undefined2 *)(puVar4 + 2) = 0x65;
    *(undefined2 *)(puVar4 + 4) = 0x90;
    *(short *)((int)puVar4 + 10) = sVar7;
    sVar7 = sVar7 + 0x18;
    *(undefined *)(puVar4 + 1) = 0x80;
    *(undefined *)((int)puVar4 + 5) = 0x80;
    *(undefined *)((int)puVar4 + 6) = 0x80;
    *(undefined *)(puVar4 + 3) = 0;
    *(char *)((int)puVar4 + 0xd) = cVar6;
    iVar2 = DAT_80112dd0;
    cVar6 = cVar6 + '\x12';
    *(undefined2 *)((int)puVar4 + 0x12) = 0x12;
    iVar1 = DAT_80112dc4;
    *(ushort *)((int)puVar4 + 0xe) = (*(byte *)(iVar2 + 4) + 0xd2) * 0x40 | 0x3f;
                    /* Probable PsyQ macro: addPrim(). */
    *puVar4 = *puVar4 & 0xff000000 | **(uint **)(iVar1 + 8) & 0xffffff;
    puVar3 = *(uint **)(iVar1 + 8);
    *puVar3 = *puVar3 & 0xff000000 | (uint)puVar4 & 0xffffff;
    iVar5 = iVar5 + 0x14;
  } while (iVar8 < 0xb);
  iVar8 = *(int *)(DAT_80112dd0 + 0x200);
  func_0x800ac7f8(iVar8 + 0xf0U,0,0,
                  (int)((uint)(*(byte *)(DAT_80112dd0 + 4) >> 1) * 0x40 + 0x280 & 0x3ff) >> 6 | 0x10
                  ,0);
  iVar5 = DAT_80112dc4;
                    /* Probable PsyQ macro: addPrim(). */
  *(uint *)(iVar8 + 0xf0) =
       *(uint *)(iVar8 + 0xf0) & 0xff000000 | **(uint **)(DAT_80112dc4 + 8) & 0xffffff;
  **(uint **)(iVar5 + 8) = **(uint **)(iVar5 + 8) & 0xff000000 | iVar8 + 0xf0U & 0xffffff;
  return;
}



/* 800cf854 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_selector_screen_begin_800cf854(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = _DAT_800bce60;
  *DAT_80112dd0 = 1;
  overlay_2_o2_selector_image_column_800cf564(DAT_80112dd0[2]);
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 2) = 0;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x32) = 0;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 0;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x34) = 0;
  overlay_2_o2_flag_800def94(0x31,0);
  iVar2 = 0;
  DAT_80112dd4 = 0;
  do {
    if (iVar2 < *(int *)(DAT_80112dd0 + 0x254)) {
      *(undefined *)(iVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 0x35) =
           *(undefined *)(iVar1 + 0xd48 + (uint)(byte)DAT_80112dd0[iVar2 + 0x204]);
      *(undefined *)(iVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 0x39) = 1;
    }
    else {
      *(undefined *)(iVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 0x35) = 0;
      *(undefined *)(iVar2 + *(int *)(DAT_80112dc0 + 0x5c) + 0x39) = 0;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  return;
}



/* 800cf9a8 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_selector_grid_input_800cf9a8(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  
  if (DAT_80112dd4 == 0) {
    iVar4 = *(int *)(DAT_80112dd0 + 0x254) + -1;
    uVar6 = 0;
    if (iVar4 < 0) {
      iVar4 = *(int *)(DAT_80112dd0 + 0x254) + 2;
    }
    if ((int)(uint)(byte)DAT_80112dd0[2] < iVar4 >> 2) {
      uVar6 = 2;
    }
    if ((byte)DAT_80112dd0[2] != 0) {
      uVar6 = uVar6 | 1;
    }
    overlay_2_o2_flag_800def94(0x31,uVar6);
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 0;
  }
  else {
    DAT_80112dd4 = DAT_80112dd4 + -1;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) {
    bVar1 = DAT_80112dd0[3];
    if ((int)((uint)bVar1 + (uint)(byte)DAT_80112dd0[2] * 4) < *(int *)(DAT_80112dd0 + 0x254) + -1)
    {
      if (bVar1 < 3) {
        DAT_80112dd0[3] = bVar1 + 1;
      }
      else {
        DAT_80112dd0[3] = 0;
        DAT_80112dd0[2] = DAT_80112dd0[2] + '\x01';
        overlay_2_o2_selector_image_column_800cf564(DAT_80112dd0[2]);
        *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 2;
        DAT_80112dd4 = 0xc;
      }
      func_0x8002db4c(0x3d);
      overlay_2_o2_selector_palette_800cf640(DAT_80112dd0[3]);
    }
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
    if (DAT_80112dd0[3] == '\0') {
      if (DAT_80112dd0[2] == '\0') goto LAB_800cfbc8;
      DAT_80112dd0[3] = 3;
      DAT_80112dd0[2] = DAT_80112dd0[2] + -1;
      overlay_2_o2_selector_image_column_800cf564(DAT_80112dd0[2]);
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 1;
      DAT_80112dd4 = 0xc;
    }
    else {
      DAT_80112dd0[3] = DAT_80112dd0[3] + -1;
    }
    func_0x8002db4c(0x3d);
    overlay_2_o2_selector_palette_800cf640(DAT_80112dd0[3]);
  }
LAB_800cfbc8:
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 0x200) != 0) {
    iVar4 = *(int *)(DAT_80112dd0 + 0x254) + -1;
    if (iVar4 < 0) {
      iVar4 = *(int *)(DAT_80112dd0 + 0x254) + 2;
    }
    if ((int)(uint)(byte)DAT_80112dd0[2] < iVar4 >> 2) {
      DAT_80112dd0[2] = DAT_80112dd0[2] + 1;
      iVar5 = *(int *)(DAT_80112dd0 + 0x254);
      iVar4 = iVar5 + -1;
      if (iVar5 <= (int)((uint)(byte)DAT_80112dd0[3] + (uint)(byte)DAT_80112dd0[2] * 4)) {
        iVar2 = iVar4;
        if (iVar4 < 0) {
          iVar2 = iVar5 + 2;
        }
        DAT_80112dd0[3] = (char)iVar4 + (char)(iVar2 >> 2) * -4;
      }
      func_0x8002db4c(0x3d);
      overlay_2_o2_selector_image_column_800cf564(DAT_80112dd0[2]);
      overlay_2_o2_selector_palette_800cf640(DAT_80112dd0[3]);
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 2;
      DAT_80112dd4 = 0xc;
    }
  }
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 0x100) != 0) && (DAT_80112dd0[2] != '\0')) {
    DAT_80112dd0[2] = DAT_80112dd0[2] + -1;
    func_0x8002db4c(0x3d);
    overlay_2_o2_selector_image_column_800cf564(DAT_80112dd0[2]);
    overlay_2_o2_selector_palette_800cf640(DAT_80112dd0[3]);
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 1;
    DAT_80112dd4 = 0xc;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    func_0x8002db4c(0x3c);
    overlay_2_o2_selector_completion_clear_800cf6b0();
    *DAT_80112dd0 = 2;
    DAT_80112dd0[1] = 0;
    iVar4 = _DAT_800bce50 + 0x60;
    *(undefined4 *)(_DAT_800bce50 + 0x60) =
         *(undefined4 *)
          (&DAT_80109998 +
          (uint)(byte)DAT_80112dd0
                      [(uint)(byte)DAT_80112dd0[3] + (uint)(byte)DAT_80112dd0[2] * 4 + 0x204] * 4);
    uVar3 = func_0x8002c63c(iVar4,1);
    uVar3 = func_0x80027410(uVar3);
    iVar4 = _DAT_800bce50 + 0x60;
    *(undefined4 *)(_DAT_800bce60 + 0x44) = 1;
    func_0x8002c82c(iVar4,1,uVar3,0x8009b904);
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    func_0x8002db4c(0x3b);
    *DAT_80112dd0 = 2;
    DAT_80112dd0[1] = 1;
  }
  iVar5 = 0;
  iVar4 = _DAT_800bce60 + 0xd48;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x34) = DAT_80112dd0[3];
  do {
    iVar2 = iVar5 + (uint)(byte)DAT_80112dd0[2] * 4;
    if (iVar2 < *(int *)(DAT_80112dd0 + 0x254)) {
      *(undefined *)(iVar5 + *(int *)(DAT_80112dc0 + 0x5c) + 0x35) =
           *(undefined *)(iVar4 + (uint)(byte)DAT_80112dd0[iVar2 + 0x204]);
      *(undefined *)(iVar5 + *(int *)(DAT_80112dc0 + 0x5c) + 0x39) = 1;
    }
    else {
      *(undefined *)(iVar5 + *(int *)(DAT_80112dc0 + 0x5c) + 0x35) = 0;
      *(undefined *)(iVar5 + *(int *)(DAT_80112dc0 + 0x5c) + 0x39) = 0;
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  return;
}



/* 800cf9b0 */
/* unresolved. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800cf9b0(void)

{
  byte bVar1;
  int in_v0;
  int iVar2;
  undefined4 uVar3;
  int in_v1;
  int iVar4;
  int iVar5;
  uint uVar6;
  
  if (in_v0 == 0) {
    iVar4 = *(int *)(DAT_80112dd0 + 0x254) + -1;
    uVar6 = 0;
    if (iVar4 < 0) {
      iVar4 = *(int *)(DAT_80112dd0 + 0x254) + 2;
    }
    if ((int)(uint)(byte)DAT_80112dd0[2] < iVar4 >> 2) {
      uVar6 = 2;
    }
    if ((byte)DAT_80112dd0[2] != 0) {
      uVar6 = uVar6 | 1;
    }
    overlay_2_o2_flag_800def94(0x31,uVar6);
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 0;
  }
  else {
    *(int *)(in_v1 + 0x2dd4) = in_v0 + -1;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) {
    bVar1 = DAT_80112dd0[3];
    if ((int)((uint)bVar1 + (uint)(byte)DAT_80112dd0[2] * 4) < *(int *)(DAT_80112dd0 + 0x254) + -1)
    {
      if (bVar1 < 3) {
        DAT_80112dd0[3] = bVar1 + 1;
      }
      else {
        DAT_80112dd0[3] = 0;
        DAT_80112dd0[2] = DAT_80112dd0[2] + '\x01';
        overlay_2_o2_selector_image_column_800cf564(DAT_80112dd0[2]);
        *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 2;
        DAT_80112dd4 = 0xc;
      }
      func_0x8002db4c(0x3d);
      overlay_2_o2_selector_palette_800cf640(DAT_80112dd0[3]);
    }
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
    if (DAT_80112dd0[3] == '\0') {
      if (DAT_80112dd0[2] == '\0') goto LAB_800cfbc8;
      DAT_80112dd0[3] = 3;
      DAT_80112dd0[2] = DAT_80112dd0[2] + -1;
      overlay_2_o2_selector_image_column_800cf564(DAT_80112dd0[2]);
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 1;
      DAT_80112dd4 = 0xc;
    }
    else {
      DAT_80112dd0[3] = DAT_80112dd0[3] + -1;
    }
    func_0x8002db4c(0x3d);
    overlay_2_o2_selector_palette_800cf640(DAT_80112dd0[3]);
  }
LAB_800cfbc8:
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 0x200) != 0) {
    iVar4 = *(int *)(DAT_80112dd0 + 0x254) + -1;
    if (iVar4 < 0) {
      iVar4 = *(int *)(DAT_80112dd0 + 0x254) + 2;
    }
    if ((int)(uint)(byte)DAT_80112dd0[2] < iVar4 >> 2) {
      DAT_80112dd0[2] = DAT_80112dd0[2] + 1;
      iVar5 = *(int *)(DAT_80112dd0 + 0x254);
      iVar4 = iVar5 + -1;
      if (iVar5 <= (int)((uint)(byte)DAT_80112dd0[3] + (uint)(byte)DAT_80112dd0[2] * 4)) {
        iVar2 = iVar4;
        if (iVar4 < 0) {
          iVar2 = iVar5 + 2;
        }
        DAT_80112dd0[3] = (char)iVar4 + (char)(iVar2 >> 2) * -4;
      }
      func_0x8002db4c(0x3d);
      overlay_2_o2_selector_image_column_800cf564(DAT_80112dd0[2]);
      overlay_2_o2_selector_palette_800cf640(DAT_80112dd0[3]);
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 2;
      DAT_80112dd4 = 0xc;
    }
  }
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 0x100) != 0) && (DAT_80112dd0[2] != '\0')) {
    DAT_80112dd0[2] = DAT_80112dd0[2] + -1;
    func_0x8002db4c(0x3d);
    overlay_2_o2_selector_image_column_800cf564(DAT_80112dd0[2]);
    overlay_2_o2_selector_palette_800cf640(DAT_80112dd0[3]);
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 1;
    DAT_80112dd4 = 0xc;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    func_0x8002db4c(0x3c);
    overlay_2_o2_selector_completion_clear_800cf6b0();
    *DAT_80112dd0 = 2;
    DAT_80112dd0[1] = 0;
    iVar4 = _DAT_800bce50 + 0x60;
    *(undefined4 *)(_DAT_800bce50 + 0x60) =
         *(undefined4 *)
          (&DAT_80109998 +
          (uint)(byte)DAT_80112dd0
                      [(uint)(byte)DAT_80112dd0[3] + (uint)(byte)DAT_80112dd0[2] * 4 + 0x204] * 4);
    uVar3 = func_0x8002c63c(iVar4,1);
    uVar3 = func_0x80027410(uVar3);
    iVar4 = _DAT_800bce50 + 0x60;
    *(undefined4 *)(_DAT_800bce60 + 0x44) = 1;
    func_0x8002c82c(iVar4,1,uVar3,0x8009b904);
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    func_0x8002db4c(0x3b);
    *DAT_80112dd0 = 2;
    DAT_80112dd0[1] = 1;
  }
  iVar5 = 0;
  iVar4 = _DAT_800bce60 + 0xd48;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x34) = DAT_80112dd0[3];
  do {
    iVar2 = iVar5 + (uint)(byte)DAT_80112dd0[2] * 4;
    if (iVar2 < *(int *)(DAT_80112dd0 + 0x254)) {
      *(undefined *)(iVar5 + *(int *)(DAT_80112dc0 + 0x5c) + 0x35) =
           *(undefined *)(iVar4 + (uint)(byte)DAT_80112dd0[iVar2 + 0x204]);
      *(undefined *)(iVar5 + *(int *)(DAT_80112dc0 + 0x5c) + 0x39) = 1;
    }
    else {
      *(undefined *)(iVar5 + *(int *)(DAT_80112dc0 + 0x5c) + 0x35) = 0;
      *(undefined *)(iVar5 + *(int *)(DAT_80112dc0 + 0x5c) + 0x39) = 0;
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  return;
}



/* 800cff5c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_selector_page_transition_800cff5c(void)

{
  undefined4 *puVar1;
  
  if (DAT_80112dd0[1] == '\0') {
    *DAT_80112dd0 = 3;
    overlay_2_o2_entry_reset_800deca8(0,4);
    overlay_2_o2_fade_set_800dee08(0xb,1,0,0x19);
    overlay_2_o2_group_set_800dedf0(0,0x4011);
    overlay_2_o2_selector_image_800cf504(DAT_80112dd0[2],DAT_80112dd0[3]);
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 3) = 0;
  }
  else if (DAT_80112dd0[1] == '\x01') {
    overlay_2_o2_group_set_800dedf0(0,3);
    *(undefined *)(DAT_80112dc4 + 0x7c) = 0;
    *(undefined *)(DAT_80112dc4 + 0x7d) = 0;
    puVar1 = (undefined4 *)(DAT_80112dc4 + 0x108);
    *(undefined2 *)(DAT_80112dc4 + 0x1c6) = 0;
    func_0x80027538(*puVar1);
  }
  return;
}


