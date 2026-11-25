/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800f00a8 */
/* upstream candidate. visible returns 0x12, 0x13, 0x16, 0x11, 0x10 */


undefined4 overlay_2_o2_page_layout_800f00a8(short param_1)

{
  undefined4 uVar1;
  
  if ((param_1 == 0) || (param_1 == 1)) {
    return 0x12;
  }
  if (param_1 == 2) {
    return 0x13;
  }
  if ((((param_1 != 3) && (param_1 != 4)) && (param_1 != 5)) && ((param_1 != 6 && (param_1 != 7))))
  {
    if ((param_1 != 8) && (param_1 != 0xb)) {
      uVar1 = 10;
      if (param_1 == 9) {
        return 0x16;
      }
      if (param_1 == 10) {
        uVar1 = 0x12;
      }
      return uVar1;
    }
    return 0x11;
  }
  return 0x10;
}



/* 800f0144 */
/* upstream candidate. visible returns 1 */


uint overlay_2_o2_page_has_picture_800f0144(int param_1)

{
  uint in_v0;
  
  if (((-1 < param_1) && (in_v0 = 0, 2 < param_1)) && (in_v0 = (uint)(param_1 < 0xb), in_v0 != 0)) {
    return 1;
  }
  return in_v0;
}



/* 800f0174 */
/* upstream candidate. switch dispatch */


undefined overlay_2_o2_brief_picture_fade_800f0174(uint param_1)

{
  undefined uVar1;
  
  overlay_2_o2_fade_set_800dee08(1,0,0,0);
  overlay_2_o2_fade_set_800dee08(2,0,0,0);
  overlay_2_o2_fade_set_800dee08(3,0,0,0);
  overlay_2_o2_fade_set_800dee08(4,0,0,0);
  overlay_2_o2_fade_set_800dee08(5,0,0,0);
  uVar1 = param_1 < 0xb;
  switch(param_1) {
  case 0:
  case 1:
  case 2:
  case 7:
  case 8:
  case 9:
  case 10:
    uVar1 = 0;
    break;
  case 3:
    uVar1 = 2;
    break;
  case 4:
    uVar1 = 3;
    break;
  case 5:
    uVar1 = 4;
    break;
  case 6:
    uVar1 = 5;
  }
  return uVar1;
}



/* 800f0244 */
/* upstream candidate. switch dispatch */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_brief_layout_init_800f0244(short param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = DAT_80112dc4;
  iVar1 = DAT_80112db0;
  *(undefined4 *)(DAT_80112dc4 + 0x114) = 0;
  *(undefined4 *)(iVar1 + 0xf38) = 0;
  *(undefined4 *)(iVar2 + 0x114) = 0;
  *(undefined4 *)(iVar1 + 0x1698) = 0;
  overlay_2_o2_unlock_by_id_800fee68((int)**(short **)(iVar1 + 0x189c));
  iVar2 = DAT_80112db0;
  iVar1 = _DAT_800bce60;
  switch(param_1) {
  case 0:
    *(undefined4 *)(DAT_80112db0 + 0xf38) = 1;
    *(undefined4 *)(iVar2 + 0x1698) = 1;
    *(undefined4 *)(iVar2 + 0x1650) = 1;
    *(undefined2 *)(iVar2 + 0x1654) = 0x78;
    *(undefined2 *)(iVar2 + 0x1656) = 0x5d;
    *(undefined2 *)(iVar2 + 0x1658) = 0x50;
    *(undefined2 *)(iVar2 + 0x165a) = 0xa0;
    *(undefined2 *)(iVar2 + 0x1674) = 0;
    *(undefined2 *)(iVar2 + 0x1676) = 0;
    *(undefined2 *)(iVar2 + 0x1678) = 0x50;
    *(undefined2 *)(iVar2 + 0x167a) = 0x50;
    overlay_2_o2_brief_image_open_800edcc0((int)param_1);
    func_0x8002db4c(0x6a);
    break;
  case 1:
    *(undefined4 *)(DAT_80112db0 + 0xf38) = 1;
    *(undefined4 *)(iVar2 + 0x1698) = 1;
    *(undefined4 *)(iVar2 + 0x1650) = 1;
    *(undefined2 *)(iVar2 + 0x1654) = 0x78;
    *(undefined2 *)(iVar2 + 0x1656) = 0x5d;
    *(undefined2 *)(iVar2 + 0x1658) = 0x50;
    *(undefined2 *)(iVar2 + 0x165a) = 0xa0;
    *(undefined2 *)(iVar2 + 0x1674) = 0;
    *(undefined2 *)(iVar2 + 0x1676) = 0;
    *(undefined2 *)(iVar2 + 0x1678) = 0x50;
    *(undefined2 *)(iVar2 + 0x167a) = 0x50;
    goto LAB_800f03e8;
  case 2:
    *(undefined4 *)(DAT_80112db0 + 0xf38) = 1;
    *(undefined4 *)(iVar2 + 0x1698) = 1;
    *(undefined4 *)(iVar2 + 0x1650) = 2;
    *(undefined2 *)(iVar2 + 0x1654) = 0x46;
    *(undefined2 *)(iVar2 + 0x1656) = 0x5d;
    *(undefined2 *)(iVar2 + 0x1658) = 0x50;
    *(undefined2 *)(iVar2 + 0x165a) = 0xa0;
    *(undefined2 *)(iVar2 + 0x1674) = 0;
    *(undefined2 *)(iVar2 + 0x1676) = 0;
    *(undefined2 *)(iVar2 + 0x1678) = 0x50;
    *(undefined2 *)(iVar2 + 0x167a) = 0x50;
    *(undefined2 *)(iVar2 + 0x165c) = 0xaa;
    *(undefined2 *)(iVar2 + 0x165e) = 0x5d;
    *(undefined2 *)(iVar2 + 0x1660) = 0x50;
    *(undefined2 *)(iVar2 + 0x1662) = 0xa0;
    *(undefined2 *)(iVar2 + 0x167c) = 0x50;
    *(undefined2 *)(iVar2 + 0x167e) = 0;
    *(undefined2 *)(iVar2 + 0x1680) = 0x50;
    *(undefined2 *)(iVar2 + 0x1682) = 0x50;
LAB_800f03e8:
    overlay_2_o2_brief_image_open_800edcc0((int)param_1);
    func_0x8002db4c(0x67);
    break;
  case 3:
    *(undefined2 *)(DAT_80112db0 + 0x1654) = 0x4a;
    *(undefined2 *)(iVar2 + 0x165c) = 0x96;
    *(undefined2 *)(iVar2 + 0x1662) = 0x80;
    *(undefined2 *)(iVar2 + 0x1682) = 0x40;
    *(undefined2 *)(iVar2 + 0x1658) = 0x30;
    *(undefined2 *)(iVar2 + 0x1678) = 0x30;
    *(undefined2 *)(iVar2 + 0x167a) = 0x30;
    *(undefined2 *)(iVar2 + 0x167c) = 0x30;
    *(undefined4 *)(iVar2 + 0x1650) = 2;
    *(undefined2 *)(iVar2 + 0x1656) = 99;
    *(undefined2 *)(iVar2 + 0x165a) = 0x60;
    *(undefined2 *)(iVar2 + 0x1674) = 0;
    *(undefined2 *)(iVar2 + 0x1676) = 0;
    *(undefined2 *)(iVar2 + 0x165e) = 99;
    *(undefined2 *)(iVar2 + 0x1660) = 0x60;
    *(undefined2 *)(iVar2 + 0x167e) = 0;
    *(undefined2 *)(iVar2 + 0x1680) = 0x60;
    if ((&DAT_8010b407)[**(short **)(iVar2 + 0x189c) * 8] == '\x02') {
      *(undefined4 *)(iVar2 + 0xf38) = 1;
      *(undefined4 *)(iVar2 + 0x1698) = 1;
      overlay_2_o2_brief_image_open_800edcc0((int)param_1);
    }
    else if ((&DAT_8010b407)[**(short **)(iVar2 + 0x189c) * 8] == '\x01') {
      *(undefined4 *)(DAT_80112dc4 + 0x114) = 0x4000;
    }
    func_0x8002cc44(5,*(undefined4 *)(DAT_80112dc4 + 0xb0),*(undefined4 *)(DAT_80112dc4 + 0xb4));
    break;
  case 4:
    *(undefined2 *)(DAT_80112db0 + 0x1656) = 0x46;
    *(undefined2 *)(iVar2 + 0x165a) = 0xc0;
    *(undefined2 *)(iVar2 + 0x1658) = 0x80;
    *(undefined2 *)(iVar2 + 0x1678) = 0x80;
    *(undefined4 *)(iVar2 + 0x1650) = 1;
    *(undefined2 *)(iVar2 + 0x1654) = 0x60;
    *(undefined2 *)(iVar2 + 0x1674) = 0;
    *(undefined2 *)(iVar2 + 0x1676) = 0;
    *(undefined2 *)(iVar2 + 0x167a) = 0x60;
    if ((&DAT_8010b407)[**(short **)(iVar2 + 0x189c) * 8] == '\x02') {
      *(undefined4 *)(iVar2 + 0xf38) = 1;
      *(undefined4 *)(iVar2 + 0x1698) = 1;
      overlay_2_o2_brief_image_open_800edcc0((int)param_1);
      return;
    }
    goto LAB_800f06d4;
  case 5:
    *(undefined4 *)(DAT_80112db0 + 0x1650) = 3;
    *(undefined2 *)(iVar2 + 0x1654) = 0x34;
    *(undefined2 *)(iVar2 + 0x165c) = 0xdd;
    *(undefined2 *)(iVar2 + 0x165a) = 0x60;
    *(undefined2 *)(iVar2 + 0x1662) = 0x60;
    *(undefined2 *)(iVar2 + 0x167c) = 0x70;
    *(undefined2 *)(iVar2 + 0x1666) = 0x73;
    *(undefined2 *)(iVar2 + 0x1668) = 0x40;
    *(undefined2 *)(iVar2 + 0x1688) = 0x40;
    *(undefined2 *)(iVar2 + 0x168a) = 0x40;
    *(undefined2 *)(iVar2 + 0x1656) = 0x5d;
    *(undefined2 *)(iVar2 + 0x1658) = 0x30;
    *(undefined2 *)(iVar2 + 0x1674) = 0;
    *(undefined2 *)(iVar2 + 0x1676) = 0;
    *(undefined2 *)(iVar2 + 0x1678) = 0x30;
    *(undefined2 *)(iVar2 + 0x167a) = 0x30;
    *(undefined2 *)(iVar2 + 0x165e) = 0x5d;
    *(undefined2 *)(iVar2 + 0x1660) = 0x30;
    *(undefined2 *)(iVar2 + 0x167e) = 0;
    *(undefined2 *)(iVar2 + 0x1680) = 0x30;
    *(undefined2 *)(iVar2 + 0x1682) = 0x30;
    *(undefined2 *)(iVar2 + 0x1664) = 0x80;
    *(undefined2 *)(iVar2 + 0x166a) = 0x80;
    *(undefined2 *)(iVar2 + 0x1684) = 0x30;
    *(undefined2 *)(iVar2 + 0x1686) = 0;
    *(undefined4 *)(iVar2 + 0xf38) = 1;
    *(undefined4 *)(iVar2 + 0x1698) = 1;
    overlay_2_o2_brief_image_open_800edcc0((int)param_1);
    break;
  case 6:
    *(undefined2 *)(DAT_80112db0 + 0x1654) = 0x78;
    *(undefined2 *)(iVar2 + 0x1656) = 0x57;
    *(undefined4 *)(iVar2 + 0x1650) = 1;
    *(undefined2 *)(iVar2 + 0x1658) = 0x50;
    *(undefined2 *)(iVar2 + 0x165a) = 0xa0;
    *(undefined2 *)(iVar2 + 0x1674) = 0;
    *(undefined2 *)(iVar2 + 0x1676) = 0;
    *(undefined2 *)(iVar2 + 0x1678) = 0x50;
    *(undefined2 *)(iVar2 + 0x167a) = 0x50;
    *(undefined4 *)(iVar2 + 0xf38) = 1;
    *(undefined4 *)(iVar2 + 0x1698) = 1;
    overlay_2_o2_brief_image_open_800edcc0((int)param_1);
    break;
  case 7:
  case 0xb:
    *(undefined4 *)(DAT_80112db0 + 0x1698) = 1;
    break;
  case 9:
    *(undefined4 *)(DAT_80112db0 + 0x1650) = 1;
    *(undefined2 *)(iVar2 + 0x1656) = 100;
    *(undefined2 *)(iVar2 + 0x1654) = 0x60;
    *(undefined2 *)(iVar2 + 0x1658) = 0x80;
    *(undefined2 *)(iVar2 + 0x165a) = 0xc0;
    *(undefined2 *)(iVar2 + 0x1674) = 0;
    *(undefined2 *)(iVar2 + 0x1676) = 0;
    *(undefined2 *)(iVar2 + 0x1678) = 0x80;
    *(undefined2 *)(iVar2 + 0x167a) = 0x60;
LAB_800f06d4:
    *(undefined4 *)(DAT_80112dc4 + 0x114) = 0x4000;
    break;
  case 10:
    *(undefined4 *)(DAT_80112dc4 + 0x11c) = 1;
    *(char *)(iVar1 + 0x95e) = *(char *)(iVar1 + 0x95e) + '\x01';
    *(undefined2 *)(_DAT_800bce60 + 0x954) = 2;
  }
  return;
}



/* 800f072c */
/* upstream candidate. Purpose unresolved */


undefined4 overlay_2_o2_brief_voice_request_800f072c(void)

{
  int iVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar1 = DAT_80112db0;
  if (*(int *)(DAT_80112db0 + 0x1698) == 0) {
    uVar3 = 0;
  }
  else {
    iVar4 = DAT_80112db0 + 0x169c;
    if (*(int *)(DAT_80112dc4 + 300) == 0) {
      uVar2 = 0x912;
    }
    else {
      uVar2 = *(undefined2 *)(DAT_80112dc4 + 300);
    }
    *(undefined2 *)(DAT_80112db0 + 0x169c) = uVar2;
    *(undefined2 *)(iVar1 + 0x169e) = 0;
    *(undefined2 *)(iVar1 + 0x16a0) = 0;
    *(undefined2 *)(iVar1 + 0x16a2) = 0;
    *(undefined4 *)(iVar1 + 0x16a4) = 0;
    func_0x8002c8d8(iVar4,1,0);
    uVar3 = 1;
  }
  return uVar3;
}



/* 800f0734 */
/* unresolved. Purpose unresolved */


undefined4 overlay_2_entry_800f0734(void)

{
  undefined2 uVar1;
  undefined4 uVar2;
  int in_v1;
  
  if (*(int *)(in_v1 + 0x1698) == 0) {
    uVar2 = 0;
  }
  else {
    if (*(int *)(DAT_80112dc4 + 300) == 0) {
      uVar1 = 0x912;
    }
    else {
      uVar1 = *(undefined2 *)(DAT_80112dc4 + 300);
    }
    *(undefined2 *)(in_v1 + 0x169c) = uVar1;
    *(undefined2 *)(in_v1 + 0x169e) = 0;
    *(undefined2 *)(in_v1 + 0x16a0) = 0;
    *(undefined2 *)(in_v1 + 0x16a2) = 0;
    *(undefined4 *)(in_v1 + 0x16a4) = 0;
    func_0x8002c8d8(in_v1 + 0x169c,1,0);
    uVar2 = 1;
  }
  return uVar2;
}



/* 800f07b0 */
/* upstream candidate. Purpose unresolved */


bool overlay_2_o2_brief_voice_stop_800f07b0(void)

{
  bool bVar1;
  
  bVar1 = *(int *)(DAT_80112db0 + 0x1698) != 0;
  if (bVar1) {
    func_0x8002c6a8(0,0);
  }
  return bVar1;
}



/* 800f07b8 */
/* unresolved. Purpose unresolved */


bool overlay_2_entry_800f07b8(void)

{
  bool bVar1;
  int in_v0;
  
  bVar1 = *(int *)(in_v0 + 0x1698) != 0;
  if (bVar1) {
    func_0x8002c6a8(0,0);
  }
  return bVar1;
}



/* 800f07f4 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool overlay_2_o2_page_request_800f07f4(void)

{
  bool bVar1;
  undefined4 uVar2;
  int iVar3;
  
  bVar1 = *(int *)(DAT_80112db0 + 0xc) != 0;
  if (bVar1) {
    iVar3 = _DAT_800bce50 + 0x60;
    *(int *)(_DAT_800bce50 + 0x60) =
         (int)*(short *)(&DAT_8010b400 + **(short **)(DAT_80112db0 + 0x189c) * 8);
    uVar2 = func_0x8002c63c(iVar3,1);
    uVar2 = func_0x80027410(uVar2);
    iVar3 = _DAT_800bce50 + 0x60;
    *(undefined4 *)(_DAT_800bce60 + 0x44) = 1;
    func_0x8002c82c(iVar3,1,uVar2,0x8009b904);
  }
  return bVar1;
}



/* 800f07fc */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool overlay_2_entry_800f07fc(void)

{
  bool bVar1;
  undefined4 uVar2;
  int in_v1;
  int iVar3;
  
  bVar1 = *(int *)(in_v1 + 0xc) != 0;
  if (bVar1) {
    iVar3 = _DAT_800bce50 + 0x60;
    *(int *)(_DAT_800bce50 + 0x60) =
         (int)*(short *)(&DAT_8010b400 + **(short **)(in_v1 + 0x189c) * 8);
    uVar2 = func_0x8002c63c(iVar3,1);
    uVar2 = func_0x80027410(uVar2);
    iVar3 = _DAT_800bce50 + 0x60;
    *(undefined4 *)(_DAT_800bce60 + 0x44) = 1;
    func_0x8002c82c(iVar3,1,uVar2,0x8009b904);
  }
  return bVar1;
}



/* 800f0898 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_brief_begin_800f0898(void)

{
  short **ppsVar1;
  undefined4 *puVar2;
  undefined2 *puVar3;
  undefined4 uVar4;
  int iVar5;
  
  DAT_80112db0 = (undefined2 *)func_0x80027410(0x18a0);
  iVar5 = _DAT_800bce60;
  *DAT_80112db0 = 0;
  DAT_80112db0[1] = 1;
  *(undefined4 *)(DAT_80112db0 + 8) = 0;
  *(uint *)(iVar5 + 0x96c) = *(uint *)(iVar5 + 0x96c) & 0xffffff7f | 0x40;
  func_0x8002cbcc();
  puVar3 = DAT_80112db0;
  iVar5 = _DAT_800bce60;
  puVar2 = *(undefined4 **)
            ((uint)*(byte *)(_DAT_800bce60 + 0x956) * 4 + *(int *)(DAT_80112dc4 + 0x120) + 4);
  *(undefined4 **)(DAT_80112db0 + 4) = puVar2;
  uVar4 = *puVar2;
  *(undefined4 **)(puVar3 + 0xc) = puVar2 + 1;
  *(undefined4 *)(puVar3 + 6) = uVar4;
  *(uint *)(puVar3 + 0xc4e) = *(int *)(puVar3 + 4) + (uint)*(byte *)(iVar5 + 0x95e) * 4 + 4;
  *(uint *)(puVar3 + 6) = *(int *)(puVar3 + 6) - (uint)*(byte *)(iVar5 + 0x95e);
  overlay_2_o2_page_request_800f07f4();
  *(undefined *)(DAT_80112db0 + 0x797) = 0;
  iVar5 = 0xf;
  puVar3 = DAT_80112db0 + 0x4b0;
  *(undefined4 *)(DAT_80112db0 + 0x79c) = 0;
  do {
    puVar3[0x296] = 0;
    iVar5 = iVar5 + -1;
    puVar3 = puVar3 + -0x50;
  } while (-1 < iVar5);
  iVar5 = 0xf;
  puVar3 = DAT_80112db0 + 0xf0;
  do {
    puVar3[0xa28] = 0;
    iVar5 = iVar5 + -1;
    puVar3 = puVar3 + -0x10;
  } while (-1 < iVar5);
  if (*(int *)(DAT_80112db0 + 6) == 0) {
    *(undefined2 *)(DAT_80112dc4 + 0x86) = 3;
    overlay_2_o2_entry_enter_800debb8(0,0xf);
    uVar4 = 0x8000;
  }
  else {
    uVar4 = 0;
    *(undefined2 *)(DAT_80112dc4 + 0x86) = 1;
  }
  overlay_2_o2_group_set_800dedf0(0,uVar4);
  puVar3 = DAT_80112db0;
  *(undefined4 *)(DAT_80112db0 + 0x798) = 0x8000;
  uVar4 = overlay_2_o2_page_has_picture_800f0144((&DAT_8010b406)[**(short **)(puVar3 + 0xc4e) * 8]);
  ppsVar1 = (short **)(DAT_80112db0 + 0xc4e);
  *(undefined4 *)(DAT_80112db0 + 0x14) = uVar4;
  uVar4 = overlay_2_o2_page_layout_800f00a8((&DAT_8010b406)[**ppsVar1 * 8]);
  *(undefined4 *)(DAT_80112db0 + 0xe) = uVar4;
  func_0x8002db4c(0x5a);
  return;
}



/* 800f0a7c */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_campaign_brief_begin_800f0a7c(void)

{
  short **ppsVar1;
  byte bVar2;
  undefined2 *puVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined2 *puVar6;
  undefined4 uVar7;
  int iVar8;
  
  iVar8 = _DAT_800bce60;
  *(uint *)(_DAT_800bce60 + 0x96c) = *(uint *)(_DAT_800bce60 + 0x96c) & 0xffffffbf | 0x80;
  bVar2 = (&DAT_8010b9b4)[*(short *)(iVar8 + 0x38c)];
  if (bVar2 != 1) {
    if (bVar2 < 2) {
      if (bVar2 == 0) {
        *(undefined4 *)(DAT_80112dc4 + 0x94) = 0x60000002;
        *(undefined2 *)(iVar8 + 0x954) = 1;
      }
    }
    else if (bVar2 == 2) {
      if (*(short *)(iVar8 + 0x38c) == 0x10) {
        *(undefined *)(iVar8 + 0x3a8) = 8;
      }
      if (*(short *)(_DAT_800bce60 + 0x38c) == 0x25) {
        *(undefined *)(_DAT_800bce60 + 0x3a8) = 0x1a;
        *(undefined2 *)(_DAT_800bce60 + 0x38c) = 0x39;
      }
      iVar4 = DAT_80112dc4;
      iVar8 = _DAT_800bce60;
      *(undefined4 *)(_DAT_800bce60 + 0x3a0) = 2;
      *(undefined2 *)(iVar8 + 0x954) = 1;
      *(undefined4 *)(iVar4 + 0x94) = 0x60000005;
    }
  }
  DAT_80112db0 = (undefined2 *)func_0x80027410(0x18a0);
  func_0x8002cbcc();
  iVar8 = DAT_80112dc4;
  puVar6 = DAT_80112db0;
  *DAT_80112db0 = 0;
  puVar6[1] = 1;
  *(undefined4 *)(puVar6 + 8) = 0;
  puVar5 = (undefined4 *)**(undefined4 **)(iVar8 + 0x120);
  *(undefined4 **)(puVar6 + 4) = puVar5;
  *(undefined4 *)(puVar6 + 6) = *puVar5;
  iVar8 = _DAT_800bce60;
  *(int *)(puVar6 + 0xc) = *(int *)(puVar6 + 4) + 4;
  *(uint *)(puVar6 + 0xc4e) = *(int *)(puVar6 + 4) + (uint)*(byte *)(iVar8 + 0x95e) * 4 + 4;
  *(uint *)(puVar6 + 6) = *(int *)(puVar6 + 6) - (uint)*(byte *)(iVar8 + 0x95e);
  overlay_2_o2_page_request_800f07f4();
  *(undefined *)(DAT_80112db0 + 0x797) = 0;
  *(undefined4 *)(DAT_80112db0 + 0x79c) = 0;
  overlay_2_o2_group_set_800dedf0(1,0);
  iVar8 = DAT_80112dc4;
  *(undefined4 *)(DAT_80112db0 + 0x798) = 0x8000;
  overlay_2_o2_set_scripts_800de908(*(undefined4 *)(iVar8 + 0x15c),0x1b,0);
  *(undefined *)(DAT_80112db0 + 0x7a4) = 0;
  *(undefined *)((int)DAT_80112db0 + 0xf49) = 0;
  iVar8 = 0xf;
  puVar6 = DAT_80112db0 + 0x4b0;
  do {
    puVar6[0x296] = 0;
    iVar8 = iVar8 + -1;
    puVar6 = puVar6 + -0x50;
  } while (-1 < iVar8);
  iVar8 = 0xf;
  puVar6 = DAT_80112db0 + 0xf0;
  do {
    puVar6[0xa28] = 0;
    puVar3 = DAT_80112db0;
    iVar8 = iVar8 + -1;
    puVar6 = puVar6 + -0x10;
  } while (-1 < iVar8);
  *(undefined2 *)(DAT_80112dc4 + 0x86) = 1;
  uVar7 = overlay_2_o2_page_has_picture_800f0144((&DAT_8010b406)[**(short **)(puVar3 + 0xc4e) * 8]);
  ppsVar1 = (short **)(DAT_80112db0 + 0xc4e);
  *(undefined4 *)(DAT_80112db0 + 0x14) = uVar7;
  uVar7 = overlay_2_o2_page_layout_800f00a8((&DAT_8010b406)[**ppsVar1 * 8]);
  puVar6 = DAT_80112db0;
  ppsVar1 = (short **)(DAT_80112db0 + 0xc4e);
  *(undefined4 *)(DAT_80112db0 + 0xe) = uVar7;
  iVar8 = _DAT_800bce60;
  if (((&DAT_8010b406)[**ppsVar1 * 8] == '\n') && (*(int *)(puVar6 + 6) != 0)) {
    *(undefined4 *)(DAT_80112dc4 + 0x94) = 0x60000005;
    *(undefined4 *)(iVar8 + 0x3a0) = 3;
    *(char *)(iVar8 + 0x95e) = *(char *)(iVar8 + 0x95e) + '\x01';
    puVar6 = DAT_80112db0;
    iVar8 = _DAT_800bce60;
    *(undefined2 *)(_DAT_800bce60 + 0x954) = 2;
    *(undefined *)(iVar8 + 0x3a8) =
         *(undefined *)((int)&PTR_FUN_8010b360 + (int)**(short **)(puVar6 + 0xc4e));
    overlay_2_o2_unlock_by_id_800fee68((int)**(short **)(DAT_80112db0 + 0xc4e));
  }
  return;
}



/* 800f0a84 */
/* unresolved. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800f0a84(int param_1,undefined4 param_2,int param_3)

{
  short **ppsVar1;
  byte bVar2;
  undefined2 *puVar3;
  undefined4 *puVar4;
  undefined2 *puVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  
  *(uint *)(param_1 + 0x96c) = *(uint *)(param_1 + 0x96c) & 0xffffffbf | 0x80;
  bVar2 = (&DAT_8010b9b4)[*(short *)(param_1 + 0x38c)];
  if (bVar2 != 1) {
    if (bVar2 < 2) {
      if (bVar2 == 0) {
        *(undefined4 *)(DAT_80112dc4 + 0x94) = 0x60000002;
        *(undefined2 *)(param_1 + 0x954) = 1;
      }
    }
    else if (bVar2 == 2) {
      if (*(short *)(param_1 + 0x38c) == 0x10) {
        *(undefined *)(param_1 + 0x3a8) = 8;
      }
      if (*(short *)(*(int *)(param_3 + -0x31a0) + 0x38c) == 0x25) {
        *(undefined *)(*(int *)(param_3 + -0x31a0) + 0x3a8) = 0x1a;
        *(undefined2 *)(*(int *)(param_3 + -0x31a0) + 0x38c) = 0x39;
      }
      iVar8 = DAT_80112dc4;
      iVar7 = *(int *)(param_3 + -0x31a0);
      *(undefined4 *)(iVar7 + 0x3a0) = 2;
      *(undefined2 *)(iVar7 + 0x954) = 1;
      *(undefined4 *)(iVar8 + 0x94) = 0x60000005;
    }
  }
  DAT_80112db0 = (undefined2 *)func_0x80027410(0x18a0);
  func_0x8002cbcc();
  iVar8 = DAT_80112dc4;
  puVar5 = DAT_80112db0;
  *DAT_80112db0 = 0;
  puVar5[1] = 1;
  *(undefined4 *)(puVar5 + 8) = 0;
  puVar4 = (undefined4 *)**(undefined4 **)(iVar8 + 0x120);
  *(undefined4 **)(puVar5 + 4) = puVar4;
  *(undefined4 *)(puVar5 + 6) = *puVar4;
  iVar8 = _DAT_800bce60;
  *(int *)(puVar5 + 0xc) = *(int *)(puVar5 + 4) + 4;
  *(uint *)(puVar5 + 0xc4e) = *(int *)(puVar5 + 4) + (uint)*(byte *)(iVar8 + 0x95e) * 4 + 4;
  *(uint *)(puVar5 + 6) = *(int *)(puVar5 + 6) - (uint)*(byte *)(iVar8 + 0x95e);
  overlay_2_o2_page_request_800f07f4();
  *(undefined *)(DAT_80112db0 + 0x797) = 0;
  *(undefined4 *)(DAT_80112db0 + 0x79c) = 0;
  overlay_2_o2_group_set_800dedf0(1,0);
  iVar8 = DAT_80112dc4;
  *(undefined4 *)(DAT_80112db0 + 0x798) = 0x8000;
  overlay_2_o2_set_scripts_800de908(*(undefined4 *)(iVar8 + 0x15c),0x1b,0);
  *(undefined *)(DAT_80112db0 + 0x7a4) = 0;
  *(undefined *)((int)DAT_80112db0 + 0xf49) = 0;
  iVar8 = 0xf;
  puVar5 = DAT_80112db0 + 0x4b0;
  do {
    puVar5[0x296] = 0;
    iVar8 = iVar8 + -1;
    puVar5 = puVar5 + -0x50;
  } while (-1 < iVar8);
  iVar8 = 0xf;
  puVar5 = DAT_80112db0 + 0xf0;
  do {
    puVar5[0xa28] = 0;
    puVar3 = DAT_80112db0;
    iVar8 = iVar8 + -1;
    puVar5 = puVar5 + -0x10;
  } while (-1 < iVar8);
  *(undefined2 *)(DAT_80112dc4 + 0x86) = 1;
  uVar6 = overlay_2_o2_page_has_picture_800f0144((&DAT_8010b406)[**(short **)(puVar3 + 0xc4e) * 8]);
  ppsVar1 = (short **)(DAT_80112db0 + 0xc4e);
  *(undefined4 *)(DAT_80112db0 + 0x14) = uVar6;
  uVar6 = overlay_2_o2_page_layout_800f00a8((&DAT_8010b406)[**ppsVar1 * 8]);
  puVar5 = DAT_80112db0;
  ppsVar1 = (short **)(DAT_80112db0 + 0xc4e);
  *(undefined4 *)(DAT_80112db0 + 0xe) = uVar6;
  iVar8 = _DAT_800bce60;
  if (((&DAT_8010b406)[**ppsVar1 * 8] == '\n') && (*(int *)(puVar5 + 6) != 0)) {
    *(undefined4 *)(DAT_80112dc4 + 0x94) = 0x60000005;
    *(undefined4 *)(iVar8 + 0x3a0) = 3;
    *(char *)(iVar8 + 0x95e) = *(char *)(iVar8 + 0x95e) + '\x01';
    puVar5 = DAT_80112db0;
    iVar8 = _DAT_800bce60;
    *(undefined2 *)(_DAT_800bce60 + 0x954) = 2;
    *(undefined *)(iVar8 + 0x3a8) =
         *(undefined *)((int)&PTR_FUN_8010b360 + (int)**(short **)(puVar5 + 0xc4e));
    overlay_2_o2_unlock_by_id_800fee68((int)**(short **)(DAT_80112db0 + 0xc4e));
  }
  return;
}



/* 800f0dc4 */
/* upstream candidate. loop */


void overlay_2_o2_single_brief_begin_800f0dc4(void)

{
  short **ppsVar1;
  undefined2 *puVar2;
  undefined4 uVar3;
  int iVar4;
  
  DAT_80112db0 = (undefined2 *)func_0x80027410(0x18a0);
  func_0x8002cbcc();
  puVar2 = DAT_80112db0;
  DAT_80112db0[1] = 1;
  iVar4 = DAT_80112dc4;
  *puVar2 = 0;
  *(undefined4 *)(puVar2 + 8) = 0;
  *(undefined4 *)(puVar2 + 6) = 1;
  *(int *)(puVar2 + 0xc) = iVar4 + 0x124;
  *(int *)(puVar2 + 0xc4e) = iVar4 + 0x124;
  overlay_2_o2_page_request_800f07f4();
  *(undefined *)(DAT_80112db0 + 0x797) = 0;
  *(undefined4 *)(DAT_80112db0 + 0x79c) = 0;
  overlay_2_o2_entry_reset_800deca8(0,0x15);
  overlay_2_o2_entry_reset_800deca8(0,0xe);
  overlay_2_o2_fade_set_800dee08(0xb,1,0,0x19);
  *(undefined4 *)(DAT_80112db0 + 0x798) = 0x204001;
  overlay_2_o2_group_set_800dedf0(0,0x204001);
  *(undefined *)(DAT_80112db0 + 0x7a4) = 0;
  *(undefined *)((int)DAT_80112db0 + 0xf49) = 0;
  iVar4 = 0xf;
  puVar2 = DAT_80112db0 + 0x4b0;
  do {
    puVar2[0x296] = 0;
    iVar4 = iVar4 + -1;
    puVar2 = puVar2 + -0x50;
  } while (-1 < iVar4);
  iVar4 = 0xf;
  puVar2 = DAT_80112db0 + 0xf0;
  do {
    puVar2[0xa28] = 0;
    iVar4 = iVar4 + -1;
    puVar2 = puVar2 + -0x10;
  } while (-1 < iVar4);
  uVar3 = overlay_2_o2_page_has_picture_800f0144((&DAT_8010b406)[**(short **)(DAT_80112db0 + 0xc4e) * 8]);
  ppsVar1 = (short **)(DAT_80112db0 + 0xc4e);
  *(undefined4 *)(DAT_80112db0 + 0xe) = uVar3;
  uVar3 = overlay_2_o2_page_layout_800f00a8((&DAT_8010b406)[**ppsVar1 * 8]);
  *(undefined4 *)(DAT_80112db0 + 0xe) = uVar3;
  *(undefined2 *)(DAT_80112dc4 + 0x86) = 4;
  func_0x8002db4c(0x5a);
  return;
}



/* 800f0f5c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_brief_background_in_800f0f5c(void)

{
  int iVar1;
  
  iVar1 = *(int *)(DAT_80112db0 + 0x10);
  *(int *)(DAT_80112db0 + 0x10) = iVar1 + 1;
  if (iVar1 < 0x20) {
    iVar1 = (iVar1 + 2) * 0x8f;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0x1f;
    }
    *(char *)(_DAT_800bce48 + 4) = (char)(iVar1 >> 5);
    iVar1 = (*(int *)(DAT_80112db0 + 0x10) + 1) * 0x87;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0x1f;
    }
    *(char *)((int)_DAT_800bce48 + 0x11) = (char)(iVar1 >> 5);
    iVar1 = (*(int *)(DAT_80112db0 + 0x10) + 1) * 0x53;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0x1f;
    }
    *(char *)((int)_DAT_800bce48 + 0x12) = (char)(iVar1 >> 5);
    *_DAT_800bce48 = *_DAT_800bce48 | 8;
  }
  else {
    overlay_2_o2_hangar_fly_800ff2bc();
    *(undefined4 *)(DAT_80112db0 + 0x10) = 0;
    *(undefined2 *)(DAT_80112dc4 + 0x86) = 2;
  }
  return;
}



/* 800f108c */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800f108c(void)

{
  int iVar1;
  
  iVar1 = *(int *)(DAT_80112db0 + 0x10);
  *(int *)(DAT_80112db0 + 0x10) = iVar1 + 1;
  if (iVar1 < 0x20) {
    iVar1 = (iVar1 + 2) * 0x8f;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0x1f;
    }
    *(char *)(_DAT_800bce48 + 4) = (char)(iVar1 >> 5);
    iVar1 = (*(int *)(DAT_80112db0 + 0x10) + 1) * 0x87;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0x1f;
    }
    *(char *)((int)_DAT_800bce48 + 0x11) = (char)(iVar1 >> 5);
    iVar1 = (*(int *)(DAT_80112db0 + 0x10) + 1) * 0x53;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0x1f;
    }
    *(char *)((int)_DAT_800bce48 + 0x12) = (char)(iVar1 >> 5);
    *_DAT_800bce48 = *_DAT_800bce48 | 8;
  }
  else {
    overlay_2_o2_hangar_fly_800ff2bc();
    *(undefined4 *)(DAT_80112db0 + 0x10) = 0;
    *(undefined2 *)(DAT_80112dc4 + 0x86) = 2;
  }
  return;
}



/* 800f11bc */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800f11bc(void)

{
  if (*(int *)(DAT_80112da8 + 0x14) == 2) {
    if (*(short *)(_DAT_800bce60 + 0x954) == 1) {
      if (*(int *)(DAT_80112db0 + 0xc) == 0) {
        overlay_2_o2_entry_leave_800decd4(0,0xf);
        *(undefined2 *)(DAT_80112dc4 + 0x86) = 0xf;
      }
      else {
        overlay_2_o2_entry_enter_800debb8(0,0xf);
        overlay_2_o2_group_set_800dedf0(0,0x8000);
        *(undefined2 *)(DAT_80112dc4 + 0x86) = 3;
      }
    }
    else if (((ushort)(*(short *)(_DAT_800bce60 + 0x954) - 2U) < 2) &&
            (*(int *)(DAT_80112db0 + 0xc) == 0)) {
      *(undefined *)(DAT_80112dc4 + 0x7c) = 0;
      *(undefined *)(DAT_80112dc4 + 0x7d) = 0;
      *(undefined *)(DAT_80112dc4 + 0x7e) = 4;
      func_0x80027538(DAT_80112db0);
      overlay_2_o2_entry_enter_800debb8(0,0);
      overlay_2_o2_entry_enter_800debb8(0,1);
      overlay_2_o2_group_set_800dedf0(0,3);
      overlay_2_o2_hangar_effect2_begin_8010097c();
      *(undefined *)(_DAT_800bce60 + 0x95e) = 0;
      *(undefined2 *)(_DAT_800bce60 + 0x954) = 0;
    }
    else {
      *(undefined2 *)(DAT_80112dc4 + 0x86) = 3;
      overlay_2_o2_entry_enter_800debb8(0,0xf);
      overlay_2_o2_group_set_800dedf0(0,0x8000);
    }
  }
  return;
}



/* 800f11c4 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800f11c4(void)

{
  int in_v0;
  
  if (*(int *)(in_v0 + 0x14) == 2) {
    if (*(short *)(_DAT_800bce60 + 0x954) == 1) {
      if (*(int *)(DAT_80112db0 + 0xc) == 0) {
        overlay_2_o2_entry_leave_800decd4(0,0xf);
        *(undefined2 *)(DAT_80112dc4 + 0x86) = 0xf;
      }
      else {
        overlay_2_o2_entry_enter_800debb8(0,0xf);
        overlay_2_o2_group_set_800dedf0(0,0x8000);
        *(undefined2 *)(DAT_80112dc4 + 0x86) = 3;
      }
    }
    else if (((ushort)(*(short *)(_DAT_800bce60 + 0x954) - 2U) < 2) &&
            (*(int *)(DAT_80112db0 + 0xc) == 0)) {
      *(undefined *)(DAT_80112dc4 + 0x7c) = 0;
      *(undefined *)(DAT_80112dc4 + 0x7d) = 0;
      *(undefined *)(DAT_80112dc4 + 0x7e) = 4;
      func_0x80027538(DAT_80112db0);
      overlay_2_o2_entry_enter_800debb8(0,0);
      overlay_2_o2_entry_enter_800debb8(0,1);
      overlay_2_o2_group_set_800dedf0(0,3);
      overlay_2_o2_hangar_effect2_begin_8010097c();
      *(undefined *)(_DAT_800bce60 + 0x95e) = 0;
      *(undefined2 *)(_DAT_800bce60 + 0x954) = 0;
    }
    else {
      *(undefined2 *)(DAT_80112dc4 + 0x86) = 3;
      overlay_2_o2_entry_enter_800debb8(0,0xf);
      overlay_2_o2_group_set_800dedf0(0,0x8000);
    }
  }
  return;
}



/* 800f132c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_brief_screen_wait_800f132c(void)

{
  int iVar1;
  
  iVar1 = DAT_80112db0;
  if (*(short *)(*(int *)(DAT_80112dc4 + 0x16c) + 0xbe) == 1) {
    if (*(int *)(DAT_80112db0 + 0xc) == 0) {
      *(undefined2 *)(DAT_80112dc4 + 0x86) = 0xf;
      return;
    }
    *(undefined2 *)(DAT_80112dc4 + 0x86) = 4;
    *(undefined4 *)(iVar1 + 0x10) = 0;
  }
  return;
}



/* 800f1384 */
/* unresolved. Purpose unresolved */


void overlay_2_entry_800f1384(void)

{
  int iVar1;
  
  iVar1 = DAT_80112db0;
  if (*(short *)(*(int *)(DAT_80112dc4 + 0x16c) + 0xbe) == 1) {
    if (*(int *)(DAT_80112db0 + 0xc) == 0) {
      *(undefined2 *)(DAT_80112dc4 + 0x86) = 0xf;
      return;
    }
    *(undefined2 *)(DAT_80112dc4 + 0x86) = 4;
    *(undefined4 *)(iVar1 + 0x10) = 0;
  }
  return;
}



/* 800f13dc */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_brief_arrival_wait_800f13dc(void)

{
  if (*(int *)(DAT_80112db0 + 0x10) < 0x3c) {
    *(int *)(DAT_80112db0 + 0x10) = *(int *)(DAT_80112db0 + 0x10) + 1;
  }
  else {
    *(undefined2 *)(DAT_80112dc4 + 0x86) = 5;
  }
  overlay_2_o2_brief_lines_800ee9e4();
  return;
}



/* 800f13e4 */
/* unresolved. Purpose unresolved */


void overlay_2_entry_800f13e4(int param_1)

{
  if (*(int *)(param_1 + 0x10) < 0x3c) {
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
  }
  else {
    *(undefined2 *)(DAT_80112dc4 + 0x86) = 5;
  }
  overlay_2_o2_brief_lines_800ee9e4();
  return;
}



/* 800f1430 */
/* upstream candidate. visible returns 0, 6 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_brief_page_unpack_800f1430(void)

{
  undefined *puVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  int iVar8;
  undefined auStack_28 [4];
  undefined auStack_24 [4];
  undefined auStack_20 [4];
  undefined4 uStack_1c;
  
  overlay_2_o2_brief_lines_800ee9e4();
  if (*(int *)(_DAT_800bce60 + 0x44) != 0) {
    return 0;
  }
  uVar7 = *(undefined4 *)(_DAT_800bce50 + 0x60);
  puVar5 = (undefined4 *)func_0x80027338(uVar7);
  *(undefined4 *)(DAT_80112dc4 + 0x28) = uVar7;
  if (*(int *)puVar5[3] != 0) {
    func_0x8002d6e0();
  }
  iVar8 = DAT_80112dc0;
  iVar4 = DAT_80112db0;
  *(undefined4 *)(DAT_80112db0 + 0xf34) = *puVar5;
  *(undefined *)(*(int *)(iVar8 + 0x5c) + 0x33) = (&DAT_8010b405)[**(short **)(iVar4 + 0x189c) * 8];
  iVar4 = DAT_80112dc4;
  iVar8 = *(int *)puVar5[1];
  puVar1 = auStack_28 + 3;
  uVar2 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar2) =
       *(uint *)(puVar1 + -uVar2) & -1 << (uVar2 + 1) * 8 | DAT_800ccf60 >> (3 - uVar2) * 8;
  auStack_28 = (undefined  [4])DAT_800ccf60;
  puVar1 = auStack_24 + 3;
  uVar2 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar2) =
       *(uint *)(puVar1 + -uVar2) & -1 << (uVar2 + 1) * 8 | DAT_800ccf64 >> (3 - uVar2) * 8;
  auStack_24 = (undefined  [4])DAT_800ccf64;
  *(undefined4 *)(DAT_80112dc4 + 0xb0) = 0;
  *(undefined4 *)(iVar4 + 0xb4) = 0;
  puVar6 = (undefined4 *)func_0x80027338(puVar5[1]);
  puVar1 = auStack_20 + 3;
  uVar2 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar2) =
       *(uint *)(puVar1 + -uVar2) & -1 << (uVar2 + 1) * 8 | DAT_800ccf68 >> (3 - uVar2) * 8;
  auStack_20 = (undefined  [4])DAT_800ccf68;
  uVar2 = (int)&uStack_1c + 3U & 3;
  puVar3 = (uint *)(((int)&uStack_1c + 3U) - uVar2);
  *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 | DAT_800ccf6c >> (3 - uVar2) * 8;
  uStack_1c = DAT_800ccf6c;
  func_0x800a8500(auStack_20,0x340,0x100);
  func_0x800a8194(0);
  *(undefined4 *)(DAT_80112db0 + 0x1694) = 0;
  if (iVar8 == 2) {
    overlay_2_o2_upload_tim_800ecf88(*puVar6);
    uVar7 = puVar6[1];
  }
  else if (iVar8 < 3) {
    if (iVar8 != 1) goto LAB_800f163c;
    uVar7 = *puVar6;
  }
  else if (iVar8 == 3) {
    overlay_2_o2_upload_tim_800ecf88(*puVar6);
    overlay_2_o2_upload_tim_800ecf88(puVar6[1]);
    uVar7 = puVar6[2];
  }
  else {
    if (iVar8 != 4) goto LAB_800f163c;
    overlay_2_o2_upload_tim_800ecf88(*puVar6);
    overlay_2_o2_upload_tim_800ecf88(puVar6[1]);
    overlay_2_o2_upload_tim_800ecf88(puVar6[2]);
    uVar7 = puVar6[3];
  }
  overlay_2_o2_upload_tim_800ecf88(uVar7);
LAB_800f163c:
  if (*(int *)puVar5[2] != 0) {
    overlay_2_o2_upload_pack_sized_800ece38((int *)puVar5[2],0x4000);
    overlay_2_o2_brief_choices_init_800eddf4();
  }
  func_0x80027538(*puVar6);
  uVar7 = func_0x80027410(0x8100);
  *(undefined4 *)(DAT_80112db0 + 0x1694) = uVar7;
  func_0x800a84a0(auStack_28);
  func_0x800a8194(0);
  *(undefined2 *)(DAT_80112dc4 + 0x86) = 6;
  return 6;
}



/* 800f16c4 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_brief_voice_begin_800f16c4(void)

{
  short sVar1;
  int iVar2;
  
  overlay_2_o2_brief_lines_800ee9e4();
  iVar2 = DAT_80112db0;
  *(undefined4 *)(DAT_80112db0 + 0x1698) = 1;
  sVar1 = *(short *)(&DAT_8010b400 + **(short **)(iVar2 + 0x189c) * 8);
  if (sVar1 != 0x14b) {
    if (0x14b < sVar1) {
      if (sVar1 == 0x174) {
LAB_800f175c:
        *(undefined4 *)(DAT_80112dc4 + 300) = 0x912;
      }
      else {
        if (sVar1 < 0x175) {
          if (sVar1 == 0x16a) goto LAB_800f175c;
        }
        else if (sVar1 == 0x178) goto LAB_800f175c;
LAB_800f1798:
        *(undefined4 *)(DAT_80112db0 + 0x1698) = 0;
      }
      goto LAB_800f17a4;
    }
    if (sVar1 != 0x10e) {
      if (sVar1 == 0x135) {
        *(undefined4 *)(DAT_80112dc4 + 300) = 0x915;
        goto LAB_800f17a4;
      }
      goto LAB_800f1798;
    }
  }
  *(undefined4 *)(DAT_80112dc4 + 300) = 0x913;
LAB_800f17a4:
  iVar2 = overlay_2_o2_brief_voice_request_800f072c();
  if (iVar2 != 0) {
    overlay_2_o2_group_set_800dedf0(0,*(uint *)(DAT_80112db0 + 0xf30) | 0x800000);
    overlay_2_o2_fade_set_800dee08(3,1,0,10);
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x32) = 0;
  }
  if (*(int *)(DAT_80112db0 + 0x1698) != 0) {
    func_0x8002db4c(0x37);
  }
  *(undefined2 *)(DAT_80112dc4 + 0x86) = 7;
  *(undefined4 *)(DAT_80112db0 + 0xf44) = 0xb4;
  return;
}



/* 800f1848 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * overlay_2_o2_brief_picture_begin_800f1848(void)

{
  int iVar1;
  undefined *puVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar1 = overlay_2_o2_fade_state_800dee84(3);
  overlay_2_o2_brief_lines_800ee9e4();
  puVar2 = *(undefined **)(DAT_80112db0 + 0x1698);
  if (puVar2 != (undefined *)0x0) {
    iVar3 = func_0x8002b59c();
    if ((iVar3 == 0) && (0 < *(int *)(DAT_80112db0 + 0xf44))) {
      *(int *)(DAT_80112db0 + 0xf44) = *(int *)(DAT_80112db0 + 0xf44) + -1;
      return (undefined *)0x0;
    }
    puVar2 = &DAT_80110000;
    if (*(int *)(DAT_80112db0 + 0x1698) != 0) {
      iVar3 = func_0x8002cae4(*(undefined4 *)(DAT_80112dc4 + 300));
      if (iVar3 == -1) {
        puVar2 = (undefined *)overlay_2_o2_fade_set_800dee08(3,3,0xffffffff,0xffffffff);
      }
      else {
        puVar2 = (undefined *)(*(uint *)(_DAT_800bce60 + 300) & 0x10);
        if (puVar2 != (undefined *)0x0) {
          overlay_2_o2_fade_set_800dee08(3,3,0xffffffff,0xffffffff);
          puVar2 = (undefined *)func_0x8002c6a8(0,0);
        }
      }
    }
  }
  if (iVar1 == 0) {
    overlay_2_o2_brief_voice_stop_800f07b0();
    overlay_2_o2_group_set_800dedf0(0,*(uint *)(DAT_80112db0 + 0xf30) | 1 << (*(uint *)(DAT_80112db0 + 0x1c) & 0x1f));
    uVar4 = overlay_2_o2_brief_picture_fade_800f0174((&DAT_8010b406)[**(short **)(DAT_80112db0 + 0x189c) * 8]);
    *(undefined4 *)(DAT_80112db0 + 0x16ac) = uVar4;
    overlay_2_o2_fade_set_800dee08(1,1,0,0xf);
    if (*(int *)(DAT_80112db0 + 0x16ac) != 0) {
      overlay_2_o2_fade_set_800dee08(*(int *)(DAT_80112db0 + 0x16ac),1,0,0xf);
    }
    func_0x8002db4c(100);
    if ((&DAT_8010b406)[**(short **)(DAT_80112db0 + 0x189c) * 8] == '\0') {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x32) = 0;
    }
    else if ((&DAT_8010b406)[**(short **)(DAT_80112db0 + 0x189c) * 8] == '\x01') {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x32) = 1;
    }
    puVar2 = (undefined *)0x8;
    *(undefined2 *)(DAT_80112dc4 + 0x86) = 8;
  }
  return puVar2;
}



/* 800f1a7c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_brief_fade_wait_800f1a7c(void)

{
  undefined *puVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  int iVar5;
  undefined auStack_10 [4];
  undefined4 uStack_c;
  
  overlay_2_o2_brief_lines_800ee9e4();
  iVar5 = overlay_2_o2_fade_state_800dee84(1);
  iVar4 = DAT_80112dc4;
  if (iVar5 == 2) {
    *(undefined2 *)(DAT_80112dc4 + 0x86) = 9;
    iVar5 = DAT_80112db0;
    *(undefined4 *)(iVar4 + 0x1a4) = 0;
    *(undefined4 *)(iVar5 + 0x10) = 0xffffffff;
    func_0x8002df40(*(undefined4 *)(iVar4 + 0x130),0x32,0x1e);
    func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x134),0x32,0x1e);
    func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x138),0x32,0x1e);
    func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x13c),0x32,0x1e);
    func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x140),0x32,0x1e);
  }
  else {
    *(int *)(DAT_80112dc4 + 0x1a4) = *(int *)(DAT_80112dc4 + 0x1a4) + 1;
    puVar1 = auStack_10 + 3;
    uVar2 = (uint)puVar1 & 3;
    *(uint *)(puVar1 + -uVar2) =
         *(uint *)(puVar1 + -uVar2) & -1 << (uVar2 + 1) * 8 | DAT_800ccf70 >> (3 - uVar2) * 8;
    auStack_10 = (undefined  [4])DAT_800ccf70;
    uVar2 = (int)&uStack_c + 3U & 3;
    puVar3 = (uint *)(((int)&uStack_c + 3U) - uVar2);
    *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 | DAT_800ccf74 >> (3 - uVar2) * 8;
    uStack_c = DAT_800ccf74;
    func_0x800a8318(auStack_10,0,0,0);
  }
  return;
}



/* 800f1b8c */
/* upstream candidate. visible returns 1 */


undefined4 overlay_2_o2_brief_page_start_800f1b8c(void)

{
  int iVar1;
  int iVar2;
  
  overlay_2_o2_brief_lines_800ee9e4();
  overlay_2_o2_brief_layout_init_800f0244((&DAT_8010b406)[**(short **)(DAT_80112db0 + 0x189c) * 8]);
  iVar1 = DAT_80112dc4;
  iVar2 = DAT_80112db0;
  *(int *)(DAT_80112dc4 + 300) =
       (int)*(short *)(&DAT_8010b402 + **(short **)(DAT_80112db0 + 0x189c) * 8);
  *(undefined4 *)(iVar2 + 0x10) = 0;
  func_0x8002cc44((&DAT_8010b404)[**(short **)(iVar2 + 0x189c) * 8],*(undefined4 *)(iVar1 + 0xb0),
                  *(undefined4 *)(iVar1 + 0xb4));
  iVar2 = overlay_2_o2_brief_voice_request_800f072c();
  if (iVar2 == 0) {
    *(undefined2 *)(DAT_80112dc4 + 0x86) = 0xb;
  }
  else {
    *(undefined2 *)(DAT_80112dc4 + 0x86) = 10;
    *(undefined4 *)(DAT_80112db0 + 0xf44) = 0xb4;
  }
  *(undefined4 *)(DAT_80112dc4 + 0x128) = 0;
  return 1;
}



/* 800f1c8c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_brief_voice_wait_800f1c8c(void)

{
  int iVar1;
  int iVar2;
  
  overlay_2_o2_brief_lines_800ee9e4();
  iVar2 = func_0x8002b59c();
  iVar1 = DAT_80112db0;
  if (iVar2 == 0) {
    iVar2 = *(int *)(DAT_80112db0 + 0xf44) + -1;
    *(int *)(DAT_80112db0 + 0xf44) = iVar2;
    if (iVar2 < 0) {
      *(undefined2 *)(DAT_80112dc4 + 0x86) = 0xb;
      *(undefined4 *)(iVar1 + 0xf38) = 2;
    }
  }
  else {
    *(undefined2 *)(DAT_80112dc4 + 0x86) = 0xb;
  }
  return;
}



/* 800f1d04 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_brief_page_tick_800f1d04(void)

{
  undefined *puVar1;
  short sVar2;
  uint uVar3;
  uint *puVar4;
  short *psVar5;
  undefined4 uVar6;
  char *pcVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined auStack_20 [4];
  undefined4 uStack_1c;
  
  overlay_2_o2_brief_lines_800ee9e4();
  if ((&DAT_8010b406)[**(short **)(DAT_80112db0 + 0xc4e) * 8] == '\b') {
    overlay_2_o2_brief_choices_final_tick_800ee570();
  }
  if ((&DAT_8010b406)[**(short **)(DAT_80112db0 + 0xc4e) * 8] == '\v') {
    overlay_2_o2_brief_choices_tick_800ee0d8();
  }
  if (*(int *)(DAT_80112dc4 + 0x114) != 0) {
    uVar6 = 0x10;
    if ((&DAT_8010b406)[**(short **)(DAT_80112db0 + 0xc4e) * 8] == '\t') {
      uVar6 = 0x40;
    }
    overlay_2_o2_panel_movie_dispatch_800fd408(uVar6);
    if ((*(int *)(DAT_80112dc4 + 0x128) == 0) && (iVar8 = 0, 0 < *(int *)(DAT_80112db0 + 0xb28))) {
      iVar10 = 0x1674;
      iVar9 = 0x1654;
      do {
        iVar8 = iVar8 + 1;
        uVar6 = overlay_2_o2_panel_movie_quad_800fd48c(*(undefined4 *)(DAT_80112dc4 + 0x274),*(int *)(DAT_80112dc4 + 8) + 8,
                             (int)DAT_80112db0 + iVar9,(int)DAT_80112db0 + iVar10);
        psVar5 = DAT_80112db0;
        iVar10 = iVar10 + 8;
        *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar6;
        iVar9 = iVar9 + 8;
      } while (iVar8 < *(int *)(psVar5 + 0xb28));
    }
  }
  iVar8 = overlay_2_o2_brief_panels_800ef4f4();
  if (iVar8 == 1) {
    *(undefined4 *)(DAT_80112db0 + 0x79c) = 2;
  }
  else if (iVar8 == 2) {
    overlay_2_o2_restore_frontend_heap_800ecd20();
    iVar8 = DAT_80112dc4;
    *(undefined4 *)(DAT_80112db0 + 0x79c) = 0;
    *(undefined4 *)(iVar8 + 0x128) = 1;
  }
  if ((*(int *)(DAT_80112db0 + 0x79c) == 1) && ((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0)) {
    *(undefined4 *)(DAT_80112db0 + 0x79c) = 2;
  }
  uVar6 = func_0x8002d3f4(*(undefined4 *)(DAT_80112dc4 + 8),*(undefined4 *)(DAT_80112dc4 + 0x274));
  iVar8 = DAT_80112dc4;
  psVar5 = DAT_80112db0;
  *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar6;
  if ((psVar5[1] == 0) || (*(int *)(iVar8 + 0x128) == 1)) {
    sVar2 = **(short **)(psVar5 + 0xc4e);
    *(undefined2 *)(iVar8 + 0x86) = 0xc;
    *(uint *)(psVar5 + 0x12) = (uint)(byte)(&DAT_8010b406)[**(short **)(psVar5 + 0xc4e) * 8];
    pcVar7 = (char *)(_DAT_800bce60 + sVar2 + 0xd98);
    if (*pcVar7 == '\0') {
      sVar2 = **(short **)(psVar5 + 0xc4e);
      if ((((sVar2 != 0x58) && (sVar2 != 0xa7)) && (sVar2 != 0x7f)) && (sVar2 != 0x95)) {
        *pcVar7 = '\x01';
      }
    }
    else if (*pcVar7 == '\x01') {
      *pcVar7 = '\x02';
    }
    puVar1 = auStack_20 + 3;
    uVar3 = (uint)puVar1 & 3;
    *(uint *)(puVar1 + -uVar3) =
         *(uint *)(puVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 | DAT_800ccf68 >> (3 - uVar3) * 8;
    auStack_20 = (undefined  [4])DAT_800ccf68;
    uVar3 = (int)&uStack_1c + 3U & 3;
    puVar4 = (uint *)(((int)&uStack_1c + 3U) - uVar3);
    *puVar4 = *puVar4 & -1 << (uVar3 + 1) * 8 | DAT_800ccf6c >> (3 - uVar3) * 8;
    uStack_1c = DAT_800ccf6c;
    if (*(int *)(DAT_80112db0 + 0xb4a) != 0) {
      func_0x800a8440(auStack_20);
      func_0x800a8194(0);
    }
    psVar5 = DAT_80112db0;
    iVar8 = _DAT_800bce60;
    if ((*(short *)(&DAT_8010b400 + **(short **)(DAT_80112db0 + 0xc4e) * 8) == 0x153) &&
       ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x20) != 0)) {
      *(undefined4 *)(DAT_80112dc4 + 0x94) = 0x60000005;
      *(undefined4 *)(iVar8 + 0x3a0) = 3;
      *(undefined *)(iVar8 + 0x3a8) = 0x1d;
      iVar9 = _DAT_800bce60;
      *(undefined2 *)(iVar8 + 0x954) = 1;
      *(undefined *)(iVar9 + 0x95e) = 0;
    }
    else {
      *(int *)(DAT_80112db0 + 0xc4e) = *(int *)(DAT_80112db0 + 0xc4e) + 4;
      iVar8 = _DAT_800bce60;
      *psVar5 = *psVar5 + 1;
      *(char *)(iVar8 + 0x95e) = *(char *)(iVar8 + 0x95e) + '\x01';
      psVar5 = DAT_80112db0;
      uVar6 = *(undefined4 *)(DAT_80112db0 + 0xe);
      DAT_80112db0[1] = 1;
      *(undefined4 *)(psVar5 + 8) = 0;
      overlay_2_o2_entry_leave_800decd4(0,uVar6);
      *(undefined4 *)(DAT_80112dc4 + 0x1a4) = 0x3c;
      overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
      if (*(int *)(DAT_80112db0 + 0xb56) != 0) {
        overlay_2_o2_fade_set_800dee08(*(int *)(DAT_80112db0 + 0xb56),3,0xffffffff,0xffffffff);
      }
      iVar8 = DAT_80112dc4;
      *(undefined4 *)(DAT_80112db0 + 0x79c) = 0;
      func_0x80027538(*(undefined4 *)(iVar8 + 0x28));
      *(int *)(DAT_80112db0 + 6) = *(int *)(DAT_80112db0 + 6) + -1;
      overlay_2_o2_brief_voice_stop_800f07b0();
      func_0x8002db4c(0x65);
      func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x130),100,0x1e);
      func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x134),100,0x1e);
      func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x138),100,0x1e);
      func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x13c),100,0x1e);
      func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x140),100,0x1e);
    }
  }
  else {
    *(int *)(psVar5 + 8) = *(int *)(psVar5 + 8) + 1;
  }
  return;
}



/* 800f2240 */
/* upstream candidate. visible returns 1, 0xb4 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_brief_outro_begin_800f2240(void)

{
  short sVar1;
  int iVar2;
  
  overlay_2_o2_brief_lines_800ee9e4();
  if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) {
    overlay_2_o2_fade_set_800dee08(1,0,0,0);
  }
  iVar2 = overlay_2_o2_fade_state_800dee84(1);
  if (iVar2 != 0) {
    return 1;
  }
  overlay_2_o2_group_set_800dedf0(0,*(undefined4 *)(DAT_80112db0 + 0xf30));
  iVar2 = DAT_80112db0;
  *(undefined4 *)(DAT_80112db0 + 0x1698) = 1;
  sVar1 = *(short *)(&DAT_8010b400 + *(short *)(*(int *)(iVar2 + 0x189c) + -4) * 8);
  if (sVar1 == 0x135) {
    *(undefined4 *)(DAT_80112dc4 + 300) = 0x916;
    goto LAB_800f233c;
  }
  if (sVar1 < 0x136) {
    if (sVar1 == 0x10e) {
LAB_800f2308:
      *(undefined4 *)(DAT_80112dc4 + 300) = 0x914;
      goto LAB_800f233c;
    }
  }
  else if ((sVar1 == 0x14b) || (sVar1 == 0x15d)) goto LAB_800f2308;
  *(undefined4 *)(DAT_80112db0 + 0x1698) = 0;
LAB_800f233c:
  iVar2 = overlay_2_o2_brief_voice_request_800f072c();
  if (iVar2 == 0) {
    overlay_2_o2_fade_set_800dee08(3,0,0,0);
  }
  else {
    overlay_2_o2_group_set_800dedf0(0,0x808000);
    overlay_2_o2_fade_set_800dee08(3,1,0,10);
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x32) = 1;
  }
  *(undefined2 *)(DAT_80112dc4 + 0x86) = 0xd;
  *(undefined4 *)(DAT_80112db0 + 0xf44) = 0xb4;
  return 0xb4;
}



/* 800f23cc */
/* upstream candidate. switch dispatch */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * overlay_2_o2_brief_outro_wait_800f23cc(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  undefined *puVar4;
  int iVar5;
  undefined4 uVar6;
  uint uVar7;
  
  iVar3 = overlay_2_o2_fade_state_800dee84(3);
  overlay_2_o2_brief_lines_800ee9e4();
  puVar4 = *(undefined **)(DAT_80112db0 + 0x1698);
  if (puVar4 != (undefined *)0x0) {
    iVar5 = func_0x8002b59c();
    if (iVar5 == 0) {
      *(int *)(DAT_80112db0 + 0xf44) = *(int *)(DAT_80112db0 + 0xf44) + -1;
      return (undefined *)0x0;
    }
    puVar4 = &DAT_80110000;
    if (*(int *)(DAT_80112db0 + 0x1698) != 0) {
      iVar5 = func_0x8002cae4(*(undefined4 *)(DAT_80112dc4 + 300));
      if (iVar5 == -1) {
        puVar4 = (undefined *)overlay_2_o2_fade_set_800dee08(3,3,0xffffffff,0xffffffff);
      }
      else {
        puVar4 = (undefined *)(*(uint *)(_DAT_800bce60 + 300) & 0x10);
        if (puVar4 != (undefined *)0x0) {
          overlay_2_o2_fade_set_800dee08(3,3,0xffffffff,0xffffffff);
          puVar4 = (undefined *)func_0x8002c6a8(0,0);
        }
      }
    }
  }
  if (iVar3 == 0) {
    overlay_2_o2_brief_voice_stop_800f07b0();
    overlay_2_o2_page_request_800f07f4();
    uVar6 = overlay_2_o2_page_layout_800f00a8((&DAT_8010b406)[**(short **)(DAT_80112db0 + 0x189c) * 8]);
    iVar3 = DAT_80112db0;
    piVar1 = (int *)(DAT_80112db0 + 0xc);
    *(undefined4 *)(DAT_80112db0 + 0x1c) = uVar6;
    iVar2 = DAT_80112dc4;
    iVar5 = DAT_80112db0;
    if (*piVar1 != 0) {
      uVar7 = (uint)(byte)(&DAT_8010b406)[**(short **)(iVar3 + 0x189c) * 8];
      if (uVar7 != 10) {
        if (0xb < uVar7) {
          return (undefined *)0x0;
        }
                    /* WARNING: Could not find normalized switch variable to match jumptable */
        switch((&DAT_8010b406)[**(short **)(iVar3 + 0x189c) * 8]) {
        case 0:
        case 1:
        case 2:
          if (2 < *(uint *)(DAT_80112db0 + 0x24)) {
            *(undefined2 *)(DAT_80112dc4 + 0x86) = 0xe;
            *(undefined4 *)(iVar5 + 0x10) = 0x1e;
            return (undefined *)0x1e;
          }
          break;
        default:
          if (*(uint *)(DAT_80112db0 + 0x24) < 3) {
            *(undefined2 *)(DAT_80112dc4 + 0x86) = 0xe;
            *(undefined4 *)(iVar2 + 0x1a4) = 0x1e;
            return (undefined *)0x1e;
          }
          break;
        case 10:
          return (&switchD_800f2580::switchdataD_800ccf78)[uVar7];
        }
        *(undefined2 *)(DAT_80112dc4 + 0x86) = 5;
        return (undefined *)0x5;
      }
    }
    *(undefined2 *)(DAT_80112dc4 + 0x86) = 0xe;
    *(undefined4 *)(iVar2 + 0x1a4) = 0x1e;
                    /* WARNING: This code block may not be properly labeled as switch case */
    return (undefined *)0x0;
  }
  return puVar4;
}



/* 800f2618 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_brief_page_delay_800f2618(void)

{
  int iVar1;
  
  overlay_2_o2_brief_lines_800ee9e4();
  iVar1 = DAT_80112db0;
  if (*(int *)(DAT_80112db0 + 0x10) < 1) {
    if ((*(int *)(DAT_80112db0 + 0xc) == 0) ||
       ((&DAT_8010b406)[**(short **)(DAT_80112db0 + 0x189c) * 8] == '\n')) {
      *(short *)(DAT_80112dc4 + 0x86) = *(short *)(DAT_80112dc4 + 0x86) + 1;
      overlay_2_o2_entry_leave_800decd4(0,0xf);
      func_0x8002db4c(0x5b);
    }
    else {
      *(undefined2 *)(DAT_80112dc4 + 0x86) = 4;
      *(int *)(iVar1 + 0x28) = 1 - *(int *)(iVar1 + 0x28);
      overlay_2_o2_entry_enter_800debb8(0,*(undefined4 *)(iVar1 + 0x1c));
    }
  }
  else {
    *(int *)(DAT_80112db0 + 0x10) = *(int *)(DAT_80112db0 + 0x10) + -1;
  }
  return;
}



/* 800f26ec */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_brief_route_exit_800f26ec(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar1 = DAT_80112dc4;
  *(undefined2 *)(*(int *)(DAT_80112dc4 + 0x16c) + 0xbe) = 1;
  *(undefined *)(iVar1 + 0x7e) = 0;
  iVar2 = DAT_80112db0;
  *(undefined2 *)(iVar1 + 0x84) = 6;
  *(undefined2 *)(iVar1 + 0x86) = 0;
  *(undefined4 *)(iVar1 + 0xe0) = 0;
  iVar1 = _DAT_800bce60;
  if ((*(int *)(iVar2 + 0xc) == 0) || ((&DAT_8010b406)[**(short **)(iVar2 + 0x189c) * 8] != '\n')) {
    *(undefined *)(_DAT_800bce60 + 0x95e) = 0;
    iVar1 = DAT_80112db0;
    *(uint *)(_DAT_800bce60 + 0x96c) = *(uint *)(_DAT_800bce60 + 0x96c) & 0xffffffbf;
    func_0x80027538(iVar1);
    uVar3 = overlay_2_o2_group_set_800dedf0(0,0x8000);
  }
  else {
    *(undefined4 *)(DAT_80112dc4 + 0x11c) = 1;
    *(char *)(iVar1 + 0x95e) = *(char *)(iVar1 + 0x95e) + '\x01';
    iVar2 = DAT_80112db0;
    *(undefined2 *)(iVar1 + 0x954) = 2;
    *(undefined *)(_DAT_800bce60 + 0x3a8) =
         *(undefined *)((int)&PTR_FUN_8010b360 + (int)**(short **)(iVar2 + 0x189c));
    overlay_2_o2_unlock_by_id_800fee68((int)**(short **)(DAT_80112db0 + 0x189c));
    uVar3 = 0;
  }
  return uVar3;
}



/* 800f2820 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint overlay_2_o2_brief_exit_800f2820(void)

{
  uint *puVar1;
  undefined uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  uVar5 = overlay_2_o2_fade_state_800dee84(1);
  if (uVar5 == 0) {
    *(undefined *)(DAT_80112dc4 + 0x7c) = 0;
    *(undefined *)(DAT_80112dc4 + 0x7d) = 0;
    *(undefined *)(DAT_80112dc4 + 0x7e) = 0;
    func_0x80027538(DAT_80112db0);
    overlay_2_o2_entry_enter_800debb8(0,1);
    overlay_2_o2_group_set_800dedf0(0,3);
    overlay_2_o2_fade_set_800dee08(0xf,1,0,0x19);
    overlay_2_o2_hangar_effect2_begin_8010097c();
    iVar3 = _DAT_800bce60;
    if ((*(int *)(DAT_80112db0 + 0xc) == 0) ||
       ((&DAT_8010b406)[**(short **)(DAT_80112db0 + 0x189c) * 8] != '\n')) {
      *(undefined *)(_DAT_800bce60 + 0x95e) = 0;
      iVar3 = _DAT_800bce60;
      puVar1 = (uint *)(_DAT_800bce60 + 0x96c);
      *(undefined2 *)(_DAT_800bce60 + 0x954) = 0;
      uVar5 = *puVar1 & 0xffffff7f;
      *(uint *)(iVar3 + 0x96c) = uVar5;
    }
    else {
      *(undefined4 *)(DAT_80112dc4 + 0x11c) = 1;
      *(char *)(iVar3 + 0x95e) = *(char *)(iVar3 + 0x95e) + '\x01';
      iVar4 = DAT_80112db0;
      *(undefined2 *)(iVar3 + 0x954) = 2;
      uVar2 = *(undefined *)((int)&PTR_FUN_8010b360 + (int)**(short **)(iVar4 + 0x189c));
      overlay_2_o2_unlock_by_id_800fee68();
      uVar5 = 0;
      *(undefined *)(_DAT_800bce60 + 0x3a8) = uVar2;
    }
  }
  return uVar5;
}



/* 800f2990 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_brief_release_800f2990(void)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = overlay_2_o2_fade_state_800dee84(1);
  if (iVar2 == 0) {
    *(undefined *)(DAT_80112dc4 + 0x7c) = 3;
    *(undefined *)(DAT_80112dc4 + 0x7d) = 3;
    uVar1 = DAT_80112db0;
    *(undefined2 *)(DAT_80112dc4 + 0x1c6) = 6;
    func_0x80027538(uVar1);
  }
  return;
}



/* 800f29e8 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_disc_page_check_800f29e8(void)

{
  int iVar1;
  
  iVar1 = func_0x8002cb58((int)*(short *)(&DAT_8010b402 + *(short *)(DAT_80112dc4 + 0x124) * 8));
  if (iVar1 == 1) {
    overlay_2_o2_group_set_800dedf0(0,0);
    func_0x80027538(*(undefined4 *)(DAT_80112dc4 + 0x28));
    func_0x8002db4c(0x3c);
    *(undefined *)(DAT_80112dc4 + 0x7d) = 2;
    *(undefined2 *)(DAT_80112dc4 + 0x86) = 0;
  }
  else {
    *(short *)(DAT_80112dc4 + 0x86) = *(short *)(DAT_80112dc4 + 0x86) + 1;
  }
  return;
}



/* 800f2a8c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_disc_prompt_begin_800f2a8c(void)

{
  int iVar1;
  
  iVar1 = func_0x8002cba4((int)*(short *)(&DAT_8010b402 + *(short *)(DAT_80112dc4 + 0x124) * 8));
  if ((iVar1 == 1) || (iVar1 == 3)) {
    func_0x8002b428();
    overlay_2_o2_group_set_800dedf0(0,0x200000b);
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3d) = 0;
  }
  else {
    if (iVar1 != 2) {
      return;
    }
    func_0x8002b428();
    overlay_2_o2_group_set_800dedf0(0,0x200000b);
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3d) = 1;
  }
  *(short *)(DAT_80112dc4 + 0x86) = *(short *)(DAT_80112dc4 + 0x86) + 1;
  return;
}



/* 800f2b6c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_disc_prompt_open_800f2b6c(void)

{
  int iVar1;
  
  iVar1 = func_0x8002b528();
  if (iVar1 == 3) {
    *(short *)(DAT_80112dc4 + 0x86) = *(short *)(DAT_80112dc4 + 0x86) + 1;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) && (iVar1 != 1)) {
    iVar1 = func_0x8002b46c();
    if (iVar1 == 1) {
      *(undefined *)(DAT_80112dc4 + 0x7d) = 1;
      *(undefined2 *)(DAT_80112dc4 + 0x86) = 0;
    }
    else {
      *(undefined *)(DAT_80112dc4 + 0x7d) = 5;
      *(undefined2 *)(DAT_80112dc4 + 0x86) = 3;
    }
  }
  return;
}



/* 800f2c34 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_disc_prompt_close_800f2c34(void)

{
  int iVar1;
  
  iVar1 = func_0x8002b528();
  if ((iVar1 == 0) || (iVar1 == 2)) {
    *(short *)(DAT_80112dc4 + 0x86) = *(short *)(DAT_80112dc4 + 0x86) + 1;
  }
  else if (iVar1 == 1) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3d) = 4;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) && (iVar1 != 1)) {
    iVar1 = func_0x8002b46c();
    if (iVar1 == 1) {
      *(undefined *)(DAT_80112dc4 + 0x7d) = 1;
      *(undefined2 *)(DAT_80112dc4 + 0x86) = 0;
    }
    else {
      *(undefined *)(DAT_80112dc4 + 0x7d) = 5;
      *(undefined2 *)(DAT_80112dc4 + 0x86) = 3;
    }
  }
  return;
}



/* 800f2d1c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_disc_page_retry_800f2d1c(void)

{
  int iVar1;
  
  iVar1 = func_0x8002cb58((int)*(short *)(&DAT_8010b402 + *(short *)(DAT_80112dc4 + 0x124) * 8));
  if (iVar1 == 1) {
    overlay_2_o2_group_set_800dedf0(0,0);
    func_0x80027538(*(undefined4 *)(DAT_80112dc4 + 0x28));
    func_0x8002db4c(0x3c);
    *(undefined *)(DAT_80112dc4 + 0x7d) = 2;
    *(undefined2 *)(DAT_80112dc4 + 0x86) = 0;
  }
  else {
    *(short *)(DAT_80112dc4 + 0x86) = *(short *)(DAT_80112dc4 + 0x86) + 1;
  }
  return;
}



/* 800f2dc0 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_disc_prompt_retry_800f2dc0(void)

{
  int iVar1;
  
  iVar1 = func_0x8002cba4((int)*(short *)(&DAT_8010b402 + *(short *)(DAT_80112dc4 + 0x124) * 8));
  if ((iVar1 == 1) || (iVar1 == 3)) {
    func_0x8002b428();
    overlay_2_o2_group_set_800dedf0(0,0x200000b);
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3d) = 2;
    *(undefined2 *)(DAT_80112dc4 + 0x86) = 2;
  }
  else if (iVar1 == 2) {
    func_0x8002b428();
    overlay_2_o2_group_set_800dedf0(0,0x200000b);
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3d) = 3;
    *(undefined2 *)(DAT_80112dc4 + 0x86) = 2;
  }
  return;
}



/* 800f2eb0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_brief_disc_check_800f2eb0(void)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = func_0x8002b504();
  if (iVar2 == 1) {
    if (((&DAT_80112750)[*(short *)(_DAT_800bce60 + 0x38c)] == '\x01') ||
       ((&DAT_80112750)[*(short *)(_DAT_800bce60 + 0x38c)] == '\x03')) {
LAB_800f2f6c:
      overlay_2_o2_group_set_800dedf0(0,3);
      *(undefined *)(DAT_80112dc4 + 0x7c) = 0;
      *(undefined *)(DAT_80112dc4 + 0x7d) = 0;
      uVar1 = DAT_80112db8;
      *(undefined2 *)(DAT_80112dc4 + 0x1c6) = 0;
      func_0x80027538(uVar1);
      func_0x8002db4c(0x3b);
      return;
    }
    func_0x8002b428();
    overlay_2_o2_group_set_800dedf0(0,0x200000b);
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3d) = 1;
  }
  else {
    if (iVar2 == 2) {
      if ((byte)(&DAT_80112750)[*(short *)(_DAT_800bce60 + 0x38c)] - 2 < 2) goto LAB_800f2f6c;
    }
    else if ((iVar2 != 4) && (iVar2 != -1)) {
      return;
    }
    func_0x8002b428();
    overlay_2_o2_group_set_800dedf0(0,0x200000b);
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3d) = 0;
  }
  *(short *)(DAT_80112dc4 + 0x86) = *(short *)(DAT_80112dc4 + 0x86) + 1;
  return;
}



/* 800f3020 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_brief_drive_open_800f3020(void)

{
  int iVar1;
  
  iVar1 = func_0x8002b528();
  if (iVar1 == 3) {
    *(short *)(DAT_80112dc4 + 0x86) = *(short *)(DAT_80112dc4 + 0x86) + 1;
  }
  return;
}



/* 800f3064 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_brief_drive_close_800f3064(void)

{
  int iVar1;
  
  iVar1 = func_0x8002b528();
  if ((iVar1 == 0) || (iVar1 == 2)) {
    *(short *)(DAT_80112dc4 + 0x86) = *(short *)(DAT_80112dc4 + 0x86) + 1;
  }
  else if (iVar1 == 1) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3d) = 4;
  }
  return;
}



/* 800f30d4 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_brief_disc_retry_800f30d4(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined uVar3;
  
  iVar2 = func_0x8002b504();
  uVar3 = 2;
  if (iVar2 == 1) {
    uVar3 = 3;
    if (((&DAT_80112750)[*(short *)(_DAT_800bce60 + 0x38c)] == '\x01') ||
       ((&DAT_80112750)[*(short *)(_DAT_800bce60 + 0x38c)] == '\x03')) {
LAB_800f316c:
      overlay_2_o2_group_set_800dedf0(0,3);
      *(undefined *)(DAT_80112dc4 + 0x7c) = 0;
      *(undefined *)(DAT_80112dc4 + 0x7d) = 0;
      uVar1 = DAT_80112db8;
      *(undefined2 *)(DAT_80112dc4 + 0x1c6) = 0;
      func_0x80027538(uVar1);
      func_0x8002db4c(0x3b);
      return;
    }
  }
  else if (iVar2 == 2) {
    if ((byte)(&DAT_80112750)[*(short *)(_DAT_800bce60 + 0x38c)] - 2 < 2) goto LAB_800f316c;
  }
  else if ((iVar2 != 4) && (iVar2 != -1)) {
    return;
  }
  func_0x8002b428();
  overlay_2_o2_group_set_800dedf0(0,0x200000b);
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3d) = uVar3;
  *(undefined2 *)(DAT_80112dc4 + 0x86) = 1;
  return;
}



/* 800f3218 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_hangar_sounds_restart_800f3218(short param_1)

{
  short sVar1;
  undefined4 uVar2;
  
  func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x130));
  func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x134));
  func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x138));
  func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x13c));
  func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x140));
  uVar2 = func_0x8002db4c(0x5d);
  *(undefined4 *)(DAT_80112dc4 + 0x130) = uVar2;
  uVar2 = func_0x8002db4c(0x5e);
  *(undefined4 *)(DAT_80112dc4 + 0x134) = uVar2;
  uVar2 = func_0x8002db4c(0x5f);
  *(undefined4 *)(DAT_80112dc4 + 0x138) = uVar2;
  uVar2 = func_0x8002db4c(0x60);
  *(undefined4 *)(DAT_80112dc4 + 0x13c) = uVar2;
  uVar2 = func_0x8002db4c(0x61);
  *(undefined4 *)(DAT_80112dc4 + 0x140) = uVar2;
  sVar1 = func_0x8002de68(0x5d);
  func_0x8002de24(*(undefined4 *)(DAT_80112dc4 + 0x130),param_1 + sVar1);
  sVar1 = func_0x8002de68(0x5e);
  func_0x8002de24(*(undefined4 *)(DAT_80112dc4 + 0x134),param_1 + sVar1);
  sVar1 = func_0x8002de68(0x5f);
  func_0x8002de24(*(undefined4 *)(DAT_80112dc4 + 0x138),param_1 + sVar1);
  sVar1 = func_0x8002de68(0x60);
  func_0x8002de24(*(undefined4 *)(DAT_80112dc4 + 0x13c),param_1 + sVar1);
  sVar1 = func_0x8002de68(0x61);
  func_0x8002de24(*(undefined4 *)(DAT_80112dc4 + 0x140),param_1 + sVar1);
  return;
}



/* 800f33a8 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_text_at_800f33a8(uint param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_80112e00;
  uVar2 = param_1 & 0xffff | param_2 << 0x10;
  *(uint *)(DAT_80112e00 + 0xa8e4) = uVar2;
  *(uint *)(iVar1 + 0xa8e8) = uVar2;
  return;
}



/* 800f33d0 */
/* upstream candidate. body: *(uint *)(DAT_80112e00 + 0xa8cc) = param_1 | param_2 << 8 | param_3 << 0x10; return; */


void overlay_2_o2_text_rgb_800f33d0(uint param_1,int param_2,int param_3)

{
  *(uint *)(DAT_80112e00 + 0xa8cc) = param_1 | param_2 << 8 | param_3 << 0x10;
  return;
}



/* 800f33f8 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_text_semi_800f33f8(short param_1)

{
  if (param_1 == -1) {
    *(undefined *)(DAT_80112e00 + 0xa908) = 0;
    *(undefined *)(DAT_80112e00 + 0xa909) = 0;
  }
  else {
    *(undefined *)(DAT_80112e00 + 0xa908) = 1;
    *(char *)(DAT_80112e00 + 0xa909) = (char)param_1;
  }
  *(ushort *)(DAT_80112e00 + 0xa8ec) =
       (ushort)((*(byte *)(DAT_80112e00 + 0xa909) & 3) << 5) |
       (short)(*(ushort *)(DAT_80112e00 + 0xa8f6) & 0x100) >> 4 |
       (ushort)((*(ushort *)(DAT_80112e00 + 0xa8f4) & 0x3ff) >> 6) |
       (ushort)((*(ushort *)(DAT_80112e00 + 0xa8f6) & 0x200) << 2);
  return;
}



/* 800f34b0 */
/* upstream candidate. body: *(undefined2 *)(DAT_80112e00 + 0xa910) = param_1; return; */


void overlay_2_o2_text_frame_mode_800f34b0(undefined2 param_1)

{
  *(undefined2 *)(DAT_80112e00 + 0xa910) = param_1;
  return;
}



/* 800f34c8 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_text_fold_800f34c8(undefined param_1,undefined2 param_2,undefined2 param_3)

{
  int iVar1;
  
  *(undefined *)(DAT_80112e00 + 0xa90b) = param_1;
  iVar1 = DAT_80112e00;
  *(undefined2 *)(DAT_80112e00 + 0xa90c) = param_2;
  *(undefined2 *)(iVar1 + 0xa90e) = param_3;
  return;
}



/* 800f34f4 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_text_alternate_palette_800f34f4(int param_1)

{
  short *psVar1;
  ushort *puVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = DAT_80112e00;
  if (param_1 == 0) {
    *(undefined2 *)(DAT_80112e00 + 0xa8fe) = 0x13;
    *(undefined *)(iVar3 + 0xa908) = 0;
  }
  else {
    *(undefined *)(DAT_80112e00 + 0xa908) = 1;
    iVar4 = DAT_80112e00;
    *(undefined2 *)(iVar3 + 0xa8fe) = 0x15;
    *(undefined *)(iVar4 + 0xa909) = 2;
  }
  iVar3 = DAT_80112e00;
  psVar1 = (short *)(DAT_80112e00 + 0xa8fe);
  puVar2 = (ushort *)(DAT_80112e00 + 0xa8fc);
  *(ushort *)(DAT_80112e00 + 0xa8ec) =
       (ushort)((*(byte *)(DAT_80112e00 + 0xa909) & 3) << 5) |
       (short)(*(ushort *)(DAT_80112e00 + 0xa8f6) & 0x100) >> 4 |
       (ushort)((*(ushort *)(DAT_80112e00 + 0xa8f4) & 0x3ff) >> 6) |
       (ushort)((*(ushort *)(DAT_80112e00 + 0xa8f6) & 0x200) << 2);
                    /* Probable PsyQ macro: get/setClut(), with pattern: y << 6 | x >> 4 & 0x3f. */
  *(ushort *)(iVar3 + 0xa8ee) = *psVar1 << 6 | *puVar2 >> 4 & 0x3f;
  return;
}



/* 800f35b8 */
/* upstream candidate. switch dispatch */


void overlay_2_o2_text_font_800f35b8(undefined4 param_1)

{
  short *psVar1;
  ushort *puVar2;
  undefined *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  switch(param_1) {
  case 1:
    *(undefined *)(DAT_80112e00 + 0xa900) = 6;
    *(undefined *)(DAT_80112e00 + 0xa901) = 6;
    iVar5 = DAT_80112e00;
    *(undefined2 *)(DAT_80112e00 + 0xa8f0) = 0x10;
    *(undefined2 *)(iVar5 + 0xa8f2) = 2;
    *(undefined2 *)(iVar5 + 0xa8f4) = 0x140;
    *(undefined2 *)(iVar5 + 0xa8f6) = 0x140;
    *(undefined2 *)(iVar5 + 0xa8fc) = 0x140;
    *(undefined *)(iVar5 + 0xa902) = 0x20;
    iVar7 = DAT_80112e00;
    *(undefined2 *)(iVar5 + 0xa8fe) = 0x158;
    *(undefined *)(iVar7 + 0xa903) = 0;
    break;
  case 2:
    *(undefined *)(DAT_80112e00 + 0xa900) = 6;
    *(undefined *)(DAT_80112e00 + 0xa901) = 6;
    iVar5 = DAT_80112e00;
    *(undefined2 *)(DAT_80112e00 + 0xa8f2) = 2;
    *(undefined2 *)(iVar5 + 0xa8f4) = 0x188;
    *(undefined2 *)(iVar5 + 0xa8f6) = 0x118;
    *(undefined2 *)(iVar5 + 0xa8fc) = 0x180;
    *(undefined *)(iVar5 + 0xa902) = 0x20;
    iVar7 = DAT_80112e00;
    *(undefined2 *)(iVar5 + 0xa8f0) = 0x20;
    *(undefined2 *)(iVar5 + 0xa8fe) = 0x1fe;
    *(undefined *)(iVar7 + 0xa903) = 0;
    break;
  case 3:
    *(undefined *)(DAT_80112e00 + 0xa900) = 0x10;
    *(undefined *)(DAT_80112e00 + 0xa901) = 0x15;
    iVar5 = DAT_80112e00;
    *(undefined2 *)(DAT_80112e00 + 0xa8f0) = 0x10;
    *(undefined2 *)(iVar5 + 0xa8f4) = 0x300;
    *(undefined2 *)(iVar5 + 0xa8f6) = 0x17e;
    *(undefined2 *)(iVar5 + 0xa8fc) = 400;
    *(undefined *)(iVar5 + 0xa902) = 0x21;
    iVar7 = DAT_80112e00;
    *(undefined2 *)(iVar5 + 0xa8f2) = 1;
    *(undefined2 *)(iVar5 + 0xa8fe) = 0x2d;
    *(undefined *)(iVar7 + 0xa903) = 1;
    iVar5 = DAT_80112e00 + 0x8000;
    *(undefined *)(DAT_80112e00 + 0xa90a) = 4;
    puVar3 = &DAT_8010bb38;
    goto LAB_800f3910;
  case 4:
    *(undefined *)(DAT_80112e00 + 0xa900) = 0x10;
    *(undefined *)(DAT_80112e00 + 0xa901) = 0x15;
    iVar5 = DAT_80112e00;
    *(undefined2 *)(DAT_80112e00 + 0xa8f0) = 0x10;
    *(undefined2 *)(iVar5 + 0xa8f4) = 0x300;
    *(undefined2 *)(iVar5 + 0xa8f6) = 0x100;
    *(undefined2 *)(iVar5 + 0xa8fc) = 400;
    *(undefined *)(iVar5 + 0xa902) = 0x21;
    iVar7 = DAT_80112e00;
    *(undefined2 *)(iVar5 + 0xa8f2) = 1;
    *(undefined2 *)(iVar5 + 0xa8fe) = 0x2d;
    *(undefined *)(iVar7 + 0xa903) = 1;
    iVar5 = DAT_80112e00 + 0x8000;
    *(undefined *)(DAT_80112e00 + 0xa90a) = 4;
    puVar3 = &DAT_8010bad8;
    goto LAB_800f3910;
  case 5:
    *(undefined *)(DAT_80112e00 + 0xa900) = 0xc;
    *(undefined *)(DAT_80112e00 + 0xa901) = 0x10;
    iVar5 = DAT_80112e00;
    *(undefined2 *)(DAT_80112e00 + 0xa8f0) = 0x15;
    *(undefined2 *)(iVar5 + 0xa8f4) = 0x340;
    *(undefined2 *)(iVar5 + 0xa8fc) = 0x1a0;
    *(undefined *)(iVar5 + 0xa902) = 0x21;
    iVar7 = DAT_80112e00;
    *(undefined2 *)(iVar5 + 0xa8f2) = 1;
    *(undefined2 *)(iVar5 + 0xa8f6) = 0;
    *(undefined2 *)(iVar5 + 0xa8fe) = 0x13;
    *(undefined *)(iVar7 + 0xa903) = 1;
    iVar5 = DAT_80112e00;
    *(undefined *)(DAT_80112e00 + 0xa90a) = 4;
    iVar7 = DAT_80112e00;
    *(undefined **)(iVar5 + 0xa904) = &DAT_8010bbb0;
    *(undefined *)(iVar7 + 0xa908) = 0;
    goto LAB_800f39c0;
  case 6:
    *(undefined *)(DAT_80112e00 + 0xa900) = 0xc;
    *(undefined *)(DAT_80112e00 + 0xa901) = 0x10;
    iVar5 = DAT_80112e00;
    *(undefined2 *)(DAT_80112e00 + 0xa8f4) = 0x340;
    *(undefined *)(iVar5 + 0xa902) = 0x21;
    iVar7 = DAT_80112e00;
    *(undefined2 *)(iVar5 + 0xa8f0) = 0x15;
    *(undefined2 *)(iVar5 + 0xa8f2) = 1;
    *(undefined2 *)(iVar5 + 0xa8f6) = 0;
    *(undefined2 *)(iVar5 + 0xa8fc) = 0x1a0;
    *(undefined2 *)(iVar5 + 0xa8fe) = 0x15;
    *(undefined *)(iVar7 + 0xa903) = 1;
    iVar5 = DAT_80112e00 + 0x8000;
    *(undefined *)(DAT_80112e00 + 0xa90a) = 4;
    puVar3 = &DAT_8010bbb0;
LAB_800f3910:
    iVar7 = DAT_80112e00;
    *(undefined **)(iVar5 + 0x2904) = puVar3;
    *(undefined *)(iVar7 + 0xa908) = 1;
    *(undefined *)(DAT_80112e00 + 0xa909) = 2;
    goto switchD_800f35dc_caseD_9;
  case 7:
    *(undefined *)(DAT_80112e00 + 0xa900) = 6;
    *(undefined *)(DAT_80112e00 + 0xa901) = 10;
    iVar5 = DAT_80112e00;
    *(undefined2 *)(DAT_80112e00 + 0xa8f0) = 0x19;
    *(undefined2 *)(iVar5 + 0xa8f2) = 1;
    *(undefined2 *)(iVar5 + 0xa8f4) = 0x180;
    *(undefined2 *)(iVar5 + 0xa8f6) = 0x180;
    *(undefined2 *)(iVar5 + 0xa8fc) = 400;
    *(undefined *)(iVar5 + 0xa902) = 0x30;
    iVar7 = DAT_80112e00;
    *(undefined2 *)(iVar5 + 0xa8fe) = 0x1ff;
    *(undefined *)(iVar7 + 0xa903) = 0;
    *(undefined *)(DAT_80112e00 + 0xa90a) = 6;
    break;
  case 8:
    *(undefined *)(DAT_80112e00 + 0xa900) = 8;
    *(undefined *)(DAT_80112e00 + 0xa901) = 0x1d;
    iVar5 = DAT_80112e00;
    *(undefined2 *)(DAT_80112e00 + 0xa8f0) = 0xc;
    *(undefined2 *)(iVar5 + 0xa8f4) = 0x396;
    *(undefined2 *)(iVar5 + 0xa8f6) = 0x180;
    *(undefined2 *)(iVar5 + 0xa8fc) = 0x1b0;
    *(undefined *)(iVar5 + 0xa902) = 0x30;
    iVar7 = DAT_80112e00;
    *(undefined2 *)(iVar5 + 0xa8f2) = 1;
    *(undefined2 *)(iVar5 + 0xa8fe) = 0x2f;
    *(undefined *)(iVar7 + 0xa903) = 0;
    *(undefined *)(DAT_80112e00 + 0xa90a) = 6;
    *(undefined *)(DAT_80112e00 + 0xa908) = 0;
    *(undefined *)(DAT_80112e00 + 0xa909) = 0;
    *(undefined *)(DAT_80112e00 + 0xa903) = 1;
    puVar3 = &DAT_8010bb98;
    goto LAB_800f3b54;
  case 9:
    *(undefined *)(DAT_80112e00 + 0xa900) = 8;
    *(undefined *)(DAT_80112e00 + 0xa901) = 0x1d;
    iVar5 = DAT_80112e00;
    *(undefined *)(DAT_80112e00 + 0xa902) = 0x30;
    iVar7 = DAT_80112e00;
    *(undefined2 *)(iVar5 + 0xa8f0) = 0xc;
    *(undefined2 *)(iVar5 + 0xa8f4) = 0x380;
    *(undefined2 *)(iVar5 + 0xa8f6) = 0x180;
    *(undefined2 *)(iVar5 + 0xa8f2) = 1;
    *(undefined2 *)(iVar5 + 0xa8fc) = 0x1b0;
    *(undefined2 *)(iVar5 + 0xa8fe) = 0x30;
    *(undefined *)(iVar7 + 0xa903) = 0;
    *(undefined *)(DAT_80112e00 + 0xa90a) = 6;
    *(undefined *)(DAT_80112e00 + 0xa908) = 0;
    *(undefined *)(DAT_80112e00 + 0xa909) = 0;
    *(undefined *)(DAT_80112e00 + 0xa903) = 1;
    puVar3 = &DAT_8010bba4;
LAB_800f3b54:
    *(undefined **)(DAT_80112e00 + 0xa904) = puVar3;
  default:
    goto switchD_800f35dc_caseD_9;
  }
  *(undefined *)(DAT_80112e00 + 0xa908) = 0;
LAB_800f39c0:
  *(undefined *)(DAT_80112e00 + 0xa909) = 0;
switchD_800f35dc_caseD_9:
  iVar5 = DAT_80112e00;
  iVar6 = (int)*(short *)(DAT_80112e00 + 0xa8f4);
  psVar1 = (short *)(DAT_80112e00 + 0xa8fe);
  puVar2 = (ushort *)(DAT_80112e00 + 0xa8fc);
  *(ushort *)(DAT_80112e00 + 0xa8ec) =
       (ushort)((*(byte *)(DAT_80112e00 + 0xa909) & 3) << 5) |
       (short)(*(ushort *)(DAT_80112e00 + 0xa8f6) & 0x100) >> 4 |
       (ushort)((*(ushort *)(DAT_80112e00 + 0xa8f4) & 0x3ff) >> 6) |
       (ushort)((*(ushort *)(DAT_80112e00 + 0xa8f6) & 0x200) << 2);
                    /* Probable PsyQ macro: get/setClut(), with pattern: y << 6 | x >> 4 & 0x3f. */
  *(ushort *)(iVar5 + 0xa8ee) = *psVar1 << 6 | *puVar2 >> 4 & 0x3f;
  iVar7 = iVar6;
  if (iVar6 < 0) {
    iVar7 = iVar6 + 0x3f;
  }
  iVar4 = (int)*(short *)(iVar5 + 0xa8f6);
  *(short *)(iVar5 + 0xa8f8) = (short)((iVar6 + (iVar7 >> 6) * -0x40) * 0x10000 >> 0xe);
  if (iVar4 < 0) {
    iVar4 = iVar4 + 0xff;
  }
  *(short *)(iVar5 + 0xa8fa) = *(short *)(iVar5 + 0xa8f6) + (short)((uint)iVar4 >> 8) * -0x100;
  return;
}



/* 800f3c14 */
/* upstream candidate. loop */


void overlay_2_o2_text_setup_800f3c14(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  DAT_80112e00 = func_0x80027410(0xa914);
  iVar4 = 0;
  iVar5 = 0x5dc4;
  do {
    uVar2 = func_0x80027410(4);
    iVar3 = DAT_80112e00;
    *(undefined4 *)(DAT_80112e00 + iVar4 * 4 + 0xa8d4) = uVar2;
    *(undefined *)(iVar3 + 0xa908) = 0;
    iVar1 = DAT_80112e00;
    *(int *)(iVar3 + 0x8ca4) = iVar3 + iVar5;
    *(undefined *)(iVar1 + 0xa909) = 0;
    overlay_2_o2_text_font_800f35b8(4);
    iVar3 = 0;
    do {
      *(undefined *)(*(int *)(DAT_80112e00 + 0x8ca4) + 3) = 4;
                    /* Probable PsyQ macro: setSprt() */
      *(undefined *)(*(int *)(DAT_80112e00 + 0x8ca4) + 7) = 100;
      *(undefined *)(*(int *)(DAT_80112e00 + 0x8ca4) + 4) = 0x80;
      *(undefined *)(*(int *)(DAT_80112e00 + 0x8ca4) + 5) = 0x80;
      *(undefined *)(*(int *)(DAT_80112e00 + 0x8ca4) + 6) = 0x80;
      iVar3 = iVar3 + 1;
      *(int *)(DAT_80112e00 + 0x8ca4) = *(int *)(DAT_80112e00 + 0x8ca4) + 0x14;
      iVar1 = DAT_80112e00;
    } while (iVar3 < 300);
    iVar4 = iVar4 + 1;
    iVar5 = iVar5 + 6000;
  } while (iVar4 < 2);
  *(undefined4 *)(DAT_80112e00 + 0xa8d0) = 0;
  *(undefined *)(iVar1 + 0xa90b) = 0;
  overlay_2_o2_text_at_800f33a8(10,200);
  overlay_2_o2_text_rgb_800f33d0(0x80,0x80,0x80);
  return;
}



/* 800f3db4 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_text_frame_800f3db4(uint *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = DAT_80112e00;
  iVar1 = _DAT_800bce60;
  *(int *)(DAT_80112e00 + 24000) = DAT_80112e00 + *(int *)(_DAT_800bce60 + 4) * 12000;
  *(int *)(iVar2 + 0x8ca4) = iVar2 + *(int *)(iVar1 + 4) * 6000 + 0x5dc4;
  *(int *)(iVar2 + 0xa8c8) = iVar2 + *(int *)(iVar1 + 4) * 0xe10 + 0x8ca8;
  uVar3 = *(undefined4 *)(iVar2 + *(int *)(iVar1 + 4) * 4 + 0xa8d4);
  *(undefined4 *)(iVar2 + 0xa8dc) = uVar3;
  *(undefined4 *)(iVar2 + 0xa8e0) = uVar3;
  func_0x800a8680(uVar3,1);
  iVar1 = DAT_80112e00;
  **(uint **)(DAT_80112e00 + 0xa8dc) =
       **(uint **)(DAT_80112e00 + 0xa8dc) & 0xff000000 | *param_1 & 0xffffff;
  *param_1 = *param_1 & 0xff000000 | *(uint *)(iVar1 + 0xa8dc) & 0xffffff;
  return;
}



/* 800f3dbc */
/* unresolved. Purpose unresolved */


void overlay_2_entry_800f3dbc(uint *param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = DAT_80112e00;
  *(int *)(DAT_80112e00 + 24000) = DAT_80112e00 + *(int *)(param_3 + 4) * 12000;
  *(int *)(iVar1 + 0x8ca4) = iVar1 + *(int *)(param_3 + 4) * 6000 + 0x5dc4;
  *(int *)(iVar1 + 0xa8c8) = iVar1 + *(int *)(param_3 + 4) * 0xe10 + 0x8ca8;
  uVar2 = *(undefined4 *)(iVar1 + *(int *)(param_3 + 4) * 4 + 0xa8d4);
  *(undefined4 *)(iVar1 + 0xa8dc) = uVar2;
  *(undefined4 *)(iVar1 + 0xa8e0) = uVar2;
  func_0x800a8680(uVar2,1);
  iVar1 = DAT_80112e00;
  **(uint **)(DAT_80112e00 + 0xa8dc) =
       **(uint **)(DAT_80112e00 + 0xa8dc) & 0xff000000 | *param_1 & 0xffffff;
                    /* Probable PsyQ macro: addPrim(). */
  *param_1 = *param_1 & 0xff000000 | *(uint *)(iVar1 + 0xa8dc) & 0xffffff;
  return;
}



/* 800f3ef4 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_text_ordering_table_800f3ef4(int param_1)

{
  if (param_1 == -1) {
    *(undefined4 *)(DAT_80112e00 + 0xa8dc) = *(undefined4 *)(DAT_80112e00 + 0xa8e0);
    return;
  }
  *(int *)(DAT_80112e00 + 0xa8dc) = param_1;
  return;
}



/* 800f3f2c */
/* upstream candidate. invokes trap */


void overlay_2_o2_text_sprite_glyph_800f3f2c(int param_1)

{
  char cVar1;
  undefined2 uVar2;
  byte bVar3;
  uint uVar4;
  int iVar5;
  uint *puVar6;
  uint uVar7;
  
  uVar7 = param_1 - (uint)*(byte *)(DAT_80112e00 + 0xa902);
  iVar5 = (int)*(short *)(DAT_80112e00 + 0xa8f0);
  uVar4 = uVar7 & 0xff;
  if (iVar5 == 0) {
    trap(0x1c00);
  }
  if ((iVar5 == -1) && (uVar4 == 0x80000000)) {
    trap(0x1800);
  }
  cVar1 = *(char *)(DAT_80112e00 + 0xa901);
  uVar2 = *(undefined2 *)(DAT_80112e00 + 0xa8fa);
  puVar6 = *(uint **)(DAT_80112e00 + 0x8ca4);
  *(char *)(puVar6 + 3) =
       (char)*(undefined2 *)(DAT_80112e00 + 0xa8f8) +
       (char)((int)uVar4 % iVar5) * *(char *)(DAT_80112e00 + 0xa900);
  *(char *)((int)puVar6 + 0xd) = (char)uVar2 + (char)((int)uVar4 / iVar5) * cVar1;
  iVar5 = DAT_80112e00;
  puVar6[4] = (uint)*(byte *)(DAT_80112e00 + 0xa900) |
              (uint)*(byte *)(DAT_80112e00 + 0xa901) << 0x10;
  puVar6[2] = *(uint *)(iVar5 + 0xa8e4);
  *(undefined2 *)((int)puVar6 + 0xe) = *(undefined2 *)(iVar5 + 0xa8ee);
  *(undefined *)(puVar6 + 1) = *(undefined *)(iVar5 + 0xa8cc);
  *(undefined *)((int)puVar6 + 5) = *(undefined *)(DAT_80112e00 + 0xa8cd);
  *(undefined *)((int)puVar6 + 6) = *(undefined *)(DAT_80112e00 + 0xa8ce);
  if (*(char *)(DAT_80112e00 + 0xa908) == '\0') {
    bVar3 = *(byte *)((int)puVar6 + 7) & 0xfd;
  }
  else {
    bVar3 = *(byte *)((int)puVar6 + 7) | 2;
  }
  *(byte *)((int)puVar6 + 7) = bVar3;
  iVar5 = DAT_80112e00;
  *puVar6 = **(uint **)(DAT_80112e00 + 0xa8dc) | 0x4000000;
  **(uint **)(iVar5 + 0xa8dc) = (uint)puVar6 & 0xffffff;
  if (*(char *)(DAT_80112e00 + 0xa903) == '\0') {
    *(ushort *)(DAT_80112e00 + 0xa8e4) =
         *(short *)(DAT_80112e00 + 0xa8e4) + *(byte *)(DAT_80112e00 + 0xa900) + 1;
  }
  else {
    *(ushort *)(DAT_80112e00 + 0xa8e4) =
         *(short *)(DAT_80112e00 + 0xa8e4) +
         (ushort)*(byte *)(*(int *)(DAT_80112e00 + 0xa904) + (uVar7 & 0xff));
  }
  *(int *)(DAT_80112e00 + 0x8ca4) = *(int *)(DAT_80112e00 + 0x8ca4) + 0x14;
  return;
}


