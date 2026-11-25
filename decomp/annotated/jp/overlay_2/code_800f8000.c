/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800f8ac4 */
/* upstream candidate. loop */


void overlay_2_o2_selector_packets_init_800f8ac4(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  iVar9 = 0;
  iVar8 = 0xb8;
  iVar7 = 0x68;
  iVar6 = 0;
  do {
    iVar4 = 0;
    iVar5 = 1;
    do {
      iVar2 = DAT_80112e10 + iVar6 + 0x18 + iVar4;
      *(undefined *)(iVar2 + 3) = 4;
                    /* Probable PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
      *(undefined *)(iVar2 + 7) = 0x66;
      *(undefined *)(iVar2 + 4) = 0x80;
      *(undefined *)(iVar2 + 5) = 0x80;
      *(undefined *)(iVar2 + 6) = 0x80;
      iVar3 = DAT_80112e10;
      *(undefined2 *)(iVar2 + 0xe) = 0xa18;
      *(undefined2 *)(iVar2 + 0x10) = 0x30;
      *(undefined2 *)(iVar2 + 0x12) = 0x58;
      iVar3 = iVar3 + iVar7 + iVar4;
      iVar4 = iVar4 + 0x14;
      *(undefined *)(iVar3 + 3) = 4;
                    /* Probable PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
      *(undefined *)(iVar3 + 7) = 0x66;
      *(undefined *)(iVar3 + 4) = 0x80;
      *(undefined *)(iVar3 + 5) = 0x80;
      *(undefined *)(iVar3 + 6) = 0x80;
      *(undefined2 *)(iVar3 + 0x10) = 0x30;
      *(undefined2 *)(iVar3 + 0x12) = 0x58;
      *(undefined2 *)(iVar3 + 0xe) = 0xa58;
      func_0x800ac7f8(DAT_80112e10 + iVar8,0,0,0x4c,0);
      bVar1 = iVar5 < 2;
      iVar5 = iVar5 + 1;
    } while (bVar1);
    iVar8 = iVar8 + 0xc;
    iVar7 = iVar7 + 0x28;
    iVar9 = iVar9 + 1;
    iVar6 = iVar6 + 0x28;
  } while (iVar9 < 2);
  return;
}



/* 800f8c0c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_selector_variants_tick_800f8c0c(void)

{
  short sVar1;
  short sVar2;
  undefined uVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  uint uVar7;
  
  iVar4 = overlay_2_o2_fade_state_800dee84(9);
  iVar5 = overlay_2_o2_fade_state_800dee84(10);
  if ((iVar4 == 0) || (iVar4 == 2)) {
    *(undefined *)(DAT_80112e10 + 10) = *(undefined *)(DAT_80112e10 + 0xb);
  }
  if ((iVar5 == 0) || (iVar5 == 2)) {
    *(undefined *)((int)DAT_80112e10 + 0x15) = *(undefined *)((int)DAT_80112e10 + 0x17);
  }
  if (iVar4 == 2) {
    overlay_2_o2_fade_set_800dee08(9,0,0,0);
  }
  if (iVar5 == 2) {
    overlay_2_o2_fade_set_800dee08(10,0,0,0);
  }
  if (iVar4 != 0) {
    return;
  }
  if (iVar5 != 0) {
    return;
  }
  if ((*(uint *)(_DAT_800bce60 + 300) & 3) != 0) {
    *(char *)(DAT_80112e10 + 0x8c) = '\x01' - *(char *)(DAT_80112e10 + 0x8c);
  }
  overlay_2_o2_flag_800def94(9,0);
  overlay_2_o2_flag_800def94(8,0);
  overlay_2_o2_flag_800def94(0xb,0);
  overlay_2_o2_flag_800def94(10,0);
  if (*DAT_80112e10 == 5) goto LAB_800f8ec0;
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 8) == 0) {
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 4) == 0) goto LAB_800f8ec0;
    if ((*(char *)(DAT_80112e10 + 0x8c) == '\0') && (*(char *)(DAT_80112e10 + 10) != '\0')) {
      *(char *)(DAT_80112e10 + 0xb) = *(char *)(DAT_80112e10 + 10) + -1;
      overlay_2_o2_fade_set_800dee08(9,1,0,10);
      overlay_2_o2_flag_800def94(8,1);
      func_0x8002db4c(0x3d);
    }
    if ((*(char *)(DAT_80112e10 + 0x8c) != '\x01') || (*(char *)((int)DAT_80112e10 + 0x15) == '\0'))
    goto LAB_800f8ec0;
    *(char *)((int)DAT_80112e10 + 0x17) = *(char *)((int)DAT_80112e10 + 0x15) + -1;
    overlay_2_o2_fade_set_800dee08(10,1,0,10);
    uVar6 = 10;
  }
  else {
    if ((*(char *)(DAT_80112e10 + 0x8c) == '\0') &&
       ((int)(uint)*(byte *)(DAT_80112e10 + 10) < (int)(*(byte *)(DAT_80112e10 + 0x8d) - 1))) {
      *(byte *)(DAT_80112e10 + 0xb) = *(byte *)(DAT_80112e10 + 10) + 1;
      overlay_2_o2_fade_set_800dee08(9,3,10,10);
      overlay_2_o2_flag_800def94(9,1);
      func_0x8002db4c(0x3d);
    }
    if ((*(char *)(DAT_80112e10 + 0x8c) != '\x01') ||
       ((int)(*(byte *)((int)DAT_80112e10 + 0x11b) - 1) <=
        (int)(uint)*(byte *)((int)DAT_80112e10 + 0x15))) goto LAB_800f8ec0;
    *(byte *)((int)DAT_80112e10 + 0x17) = *(byte *)((int)DAT_80112e10 + 0x15) + 1;
    overlay_2_o2_fade_set_800dee08(10,3,10,10);
    uVar6 = 0xb;
  }
  overlay_2_o2_flag_800def94(uVar6,1);
  func_0x8002db4c(0x3d);
LAB_800f8ec0:
  uVar7 = (uint)((int)(uint)*(byte *)(DAT_80112e10 + 10) < (int)(*(byte *)(DAT_80112e10 + 0x8d) - 1)
                ) << 1;
  if (*(byte *)(DAT_80112e10 + 10) != 0) {
    uVar7 = uVar7 | 1;
  }
  overlay_2_o2_flag_800def94(7,uVar7);
  uVar7 = (uint)((int)(uint)*(byte *)((int)DAT_80112e10 + 0x15) <
                (int)(*(byte *)((int)DAT_80112e10 + 0x11b) - 1)) << 1;
  if (*(byte *)((int)DAT_80112e10 + 0x15) != 0) {
    uVar7 = uVar7 | 1;
  }
  overlay_2_o2_flag_800def94(0xe,uVar7);
  overlay_2_o2_flag_800def94(0xf,*(undefined *)(DAT_80112e10 + 0x8c));
  if (*(char *)(DAT_80112e10 + 0x8c) == '\0') {
    uVar3 = *(undefined *)(DAT_80112e10 + 0xb);
    sVar1 = *(short *)(_DAT_800bce60 + 0x38c);
    sVar2 = *(short *)(_DAT_800bce60 + 0x38e);
    uVar6 = 0;
  }
  else {
    if (*(char *)(DAT_80112e10 + 0x8c) != '\x01') {
      return;
    }
    uVar3 = *(undefined *)((int)DAT_80112e10 + 0x17);
    sVar1 = *(short *)(_DAT_800bce60 + 0x38c);
    sVar2 = *(short *)(_DAT_800bce60 + 0x38e);
    uVar6 = 2;
  }
  uVar3 = overlay_2_o2_aircraft_label_800febb8((int)sVar1,(int)sVar2,uVar6,uVar3);
  *(undefined *)((int)DAT_80112e10 + 0x119) = uVar3;
  return;
}



/* 800f8fa8 */
/* upstream candidate. visible returns param_1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * overlay_2_o2_selector_cards_800f8fa8(uint *param_1,int param_2)

{
  undefined *puVar1;
  byte bVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  undefined4 uVar8;
  short sVar9;
  ushort uVar10;
  short sVar11;
  short sVar12;
  int unaff_s5;
  uint *puVar13;
  uint *puVar14;
  undefined auStack_60 [4];
  undefined auStack_5c [4];
  short local_58;
  undefined2 local_56;
  short local_54;
  undefined2 local_52;
  short local_50;
  undefined2 local_4e;
  undefined2 local_4c;
  undefined2 local_4a;
  undefined local_48;
  undefined local_47;
  undefined local_46;
  undefined local_45;
  int local_40;
  int local_3c;
  byte local_38;
  byte local_37;
  byte local_36;
  int local_30;
  
  iVar4 = overlay_2_o2_fade_state_800dee84(8);
  if (iVar4 == 0) {
    return param_1;
  }
  local_38 = overlay_2_o2_aircraft_label_800febb8((int)*(short *)(_DAT_800bce60 + 0x38c),
                          (int)*(short *)(_DAT_800bce60 + 0x38e),0,
                          *(undefined *)(DAT_80112e10 + 0x14));
  local_37 = overlay_2_o2_aircraft_label_800febb8((int)*(short *)(_DAT_800bce60 + 0x38c),
                          (int)*(short *)(_DAT_800bce60 + 0x38e),2,
                          *(undefined *)(DAT_80112e10 + 0x15));
  bVar2 = overlay_2_o2_aircraft_label_800febb8((int)*(short *)(_DAT_800bce60 + 0x38c),(int)*(short *)(_DAT_800bce60 + 0x38e)
                       ,0,*(undefined *)(DAT_80112e10 + 0x16));
  local_36 = overlay_2_o2_aircraft_label_800febb8((int)*(short *)(_DAT_800bce60 + 0x38c),
                          (int)*(short *)(_DAT_800bce60 + 0x38e),2,
                          *(undefined *)(DAT_80112e10 + 0x17));
  iVar4 = overlay_2_o2_fade_value_800deea8(9);
  local_40 = overlay_2_o2_fade_value_800deea8(10);
  local_30 = overlay_2_o2_fade_state_800dee84(9);
  local_3c = overlay_2_o2_fade_state_800dee84(10);
  iVar5 = overlay_2_o2_fade_value_800deea8(8);
  iVar6 = overlay_2_o2_fade_state_800dee84(8);
  puVar13 = param_1 + 3;
  puVar1 = auStack_60 + 3;
  uVar7 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar7) =
       *(uint *)(puVar1 + -uVar7) & -1 << (uVar7 + 1) * 8 | DAT_800cd398 >> (3 - uVar7) * 8;
  auStack_60 = (undefined  [4])DAT_800cd398;
  puVar1 = auStack_5c + 3;
  uVar7 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar7) =
       *(uint *)(puVar1 + -uVar7) & -1 << (uVar7 + 1) * 8 | DAT_800cd39c >> (3 - uVar7) * 8;
  auStack_5c = (undefined  [4])DAT_800cd39c;
  func_0x800a8f20(param_1,auStack_60);
                    /* Probable PsyQ macro: addPrim(). */
  *param_1 = *param_1 & 0xff000000 | *(uint *)(param_2 + 4) & 0xffffff;
  *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) & 0xff000000 | (uint)param_1 & 0xffffff;
  if (iVar6 != 1) {
    if (iVar6 == 2) {
      unaff_s5 = 0;
      goto LAB_800f9194;
    }
    if (iVar6 != 3) goto LAB_800f9194;
  }
  unaff_s5 = ((0x19 - iVar5) * (0x19 - iVar5) * 0x145) / 0x271;
LAB_800f9194:
  sVar12 = (short)unaff_s5;
  if (local_30 == 3) {
    puVar14 = param_1 + 8;
    uVar10 = ((bVar2 >> 3) + 0x18) * 0x40 | 0x1b;
    *(byte *)(param_1 + 6) = (bVar2 & 3) * '0';
    *(byte *)((int)param_1 + 0x19) = (bVar2 >> 2 & 1) * 'X' + '\n';
    *(undefined *)((int)param_1 + 0xf) = 4;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
    *(undefined *)((int)param_1 + 0x13) = 0x66;
    *(undefined *)(param_1 + 4) = 0x80;
    *(undefined *)((int)param_1 + 0x11) = 0x80;
    *(undefined *)((int)param_1 + 0x12) = 0x80;
    *(undefined2 *)(param_1 + 7) = 0x30;
    *(undefined2 *)((int)param_1 + 0x1e) = 0x58;
    *(ushort *)((int)param_1 + 0x1a) = uVar10;
    *(undefined2 *)((int)param_1 + 0x16) = 0x44;
    sVar11 = (short)((iVar4 * 0x30) / 10);
    *(short *)(param_1 + 5) = sVar11 + sVar12 + 0xea;
                    /* Probable PsyQ macro: addPrim(). */
    *puVar13 = *puVar13 & 0xff000000 | *(uint *)(param_2 + 4) & 0xffffff;
    *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) & 0xff000000 | (uint)puVar13 & 0xffffff;
    *(undefined *)((int)param_1 + 0x23) = 4;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
    *(undefined *)((int)param_1 + 0x27) = 0x66;
    *(undefined *)(param_1 + 9) = 0x80;
    *(undefined *)((int)param_1 + 0x25) = 0x80;
    *(undefined *)((int)param_1 + 0x26) = 0x80;
    *(undefined2 *)(param_1 + 0xc) = 0x30;
    *(undefined2 *)((int)param_1 + 0x32) = 0x58;
    *(ushort *)((int)param_1 + 0x2e) = uVar10;
    *(short *)(param_1 + 10) = sVar11 + sVar12 + 0xba;
    *(undefined2 *)((int)param_1 + 0x2a) = 0x44;
    *(byte *)(param_1 + 0xb) = (local_38 & 3) * '0';
    *(byte *)((int)param_1 + 0x2d) = (local_38 >> 2 & 1) * 'X' + '\n';
                    /* Probable PsyQ macro: addPrim(). */
    *puVar14 = *puVar14 & 0xff000000 | *(uint *)(param_2 + 4) & 0xffffff;
    uVar7 = *(uint *)(param_2 + 4) & 0xff000000 | (uint)puVar14 & 0xffffff;
  }
  else {
    puVar14 = param_1 + 8;
    uVar10 = ((bVar2 >> 3) + 0x18) * 0x40 | 0x1b;
    *(undefined *)((int)param_1 + 0xf) = 4;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
    *(undefined *)((int)param_1 + 0x13) = 0x66;
    *(undefined *)(param_1 + 4) = 0x80;
    *(undefined *)((int)param_1 + 0x11) = 0x80;
    *(undefined *)((int)param_1 + 0x12) = 0x80;
    *(undefined2 *)(param_1 + 7) = 0x30;
    *(undefined2 *)((int)param_1 + 0x1e) = 0x58;
    *(ushort *)((int)param_1 + 0x1a) = uVar10;
    *(undefined2 *)((int)param_1 + 0x16) = 0x44;
    *(byte *)(param_1 + 6) = (local_38 & 3) * '0';
    *(byte *)((int)param_1 + 0x19) = (local_38 >> 2 & 1) * 'X' + '\n';
    sVar11 = (short)((iVar4 * 0x30) / 10);
    *(short *)(param_1 + 5) = sVar11 + sVar12 + 0xea;
                    /* Probable PsyQ macro: addPrim(). */
    *puVar13 = *puVar13 & 0xff000000 | *(uint *)(param_2 + 4) & 0xffffff;
    *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) & 0xff000000 | (uint)puVar13 & 0xffffff;
    *(byte *)(param_1 + 0xb) = (bVar2 & 3) * '0';
    *(undefined *)((int)param_1 + 0x23) = 4;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
    *(undefined *)((int)param_1 + 0x27) = 0x66;
    *(undefined *)(param_1 + 9) = 0x80;
    *(undefined *)((int)param_1 + 0x25) = 0x80;
    *(undefined *)((int)param_1 + 0x26) = 0x80;
    *(undefined2 *)(param_1 + 0xc) = 0x30;
    *(undefined2 *)((int)param_1 + 0x32) = 0x58;
    *(ushort *)((int)param_1 + 0x2e) = uVar10;
    *(short *)(param_1 + 10) = sVar11 + sVar12 + 0xba;
    *(undefined2 *)((int)param_1 + 0x2a) = 0x44;
    *(byte *)((int)param_1 + 0x2d) = (bVar2 >> 2 & 1) * 'X' + '\n';
                    /* Probable PsyQ macro: addPrim(). */
    *puVar14 = *puVar14 & 0xff000000 | *(uint *)(param_2 + 4) & 0xffffff;
    uVar7 = *(uint *)(param_2 + 4) & 0xff000000 | (uint)puVar14 & 0xffffff;
  }
  puVar13 = param_1 + 0xd;
  *(uint *)(param_2 + 4) = uVar7;
  puVar14 = param_1 + 0x10;
  local_56 = 0x44;
  local_54 = 0x30;
  iVar4 = (unaff_s5 + 0xea) * 0x10000 >> 0x10;
  sVar11 = (short)(unaff_s5 + 0xea);
  local_52 = 0x58;
  if (0x13f < iVar4 + 0x30) {
    local_54 = 0x140 - sVar11;
  }
  if (iVar4 < 0x140) {
    local_58 = sVar11;
    func_0x800a8f20(puVar13,&local_58);
                    /* Probable PsyQ macro: addPrim(). */
    *puVar13 = *puVar13 & 0xff000000 | *(uint *)(param_2 + 4) & 0xffffff;
    *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) & 0xff000000 | (uint)puVar13 & 0xffffff;
  }
  if (local_3c == 3) {
    *(undefined *)((int)param_1 + 0x43) = 4;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
    *(undefined *)((int)param_1 + 0x47) = 0x66;
    *(undefined *)(param_1 + 0x11) = 0x80;
    *(undefined *)((int)param_1 + 0x45) = 0x80;
    *(undefined *)((int)param_1 + 0x46) = 0x80;
    *(undefined2 *)(param_1 + 0x14) = 0x30;
    *(undefined2 *)((int)param_1 + 0x52) = 0x58;
    *(undefined2 *)((int)param_1 + 0x4a) = 0xb8;
    *(ushort *)((int)param_1 + 0x4e) = ((local_36 >> 3) + 0x18) * 0x40 | 0x1b;
    *(byte *)(param_1 + 0x13) = (local_36 & 3) * '0' + (char)unaff_s5;
    *(byte *)((int)param_1 + 0x4d) = (local_36 >> 2 & 1) * 'X' + '\n';
    sVar9 = (short)((local_40 * 0x30) / 10);
    *(short *)(param_1 + 0x12) = sVar9 + sVar11;
                    /* Probable PsyQ macro: addPrim(). */
    *puVar14 = *puVar14 & 0xff000000 | *(uint *)(param_2 + 4) & 0xffffff;
    *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) & 0xff000000 | (uint)puVar14 & 0xffffff;
    sVar9 = sVar9 + sVar12 + 0xba;
    cVar3 = (local_37 & 3) * '0' + (char)unaff_s5;
    bVar2 = local_37;
  }
  else {
    *(undefined *)((int)param_1 + 0x43) = 4;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
    *(undefined *)((int)param_1 + 0x47) = 0x66;
    *(undefined *)(param_1 + 0x11) = 0x80;
    *(undefined *)((int)param_1 + 0x45) = 0x80;
    *(undefined *)((int)param_1 + 0x46) = 0x80;
    *(undefined2 *)(param_1 + 0x14) = 0x30;
    *(undefined2 *)((int)param_1 + 0x52) = 0x58;
    *(undefined2 *)((int)param_1 + 0x4a) = 0xb8;
    *(ushort *)((int)param_1 + 0x4e) = ((local_37 >> 3) + 0x18) * 0x40 | 0x1b;
    *(byte *)(param_1 + 0x13) = (local_37 & 3) * '0';
    *(byte *)((int)param_1 + 0x4d) = (local_37 >> 2 & 1) * 'X' + '\n';
    sVar9 = (short)((local_40 * 0x30) / 10);
    *(short *)(param_1 + 0x12) = sVar9 + sVar11;
                    /* Probable PsyQ macro: addPrim(). */
    *puVar14 = *puVar14 & 0xff000000 | *(uint *)(param_2 + 4) & 0xffffff;
    *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) & 0xff000000 | (uint)puVar14 & 0xffffff;
    sVar9 = sVar9 + sVar12 + 0xba;
    cVar3 = (local_36 & 3) * '0';
    bVar2 = local_36;
  }
  puVar13 = param_1 + 0x15;
  puVar14 = param_1 + 0x1a;
  *(undefined *)((int)param_1 + 0x57) = 4;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
  *(undefined *)((int)param_1 + 0x5b) = 0x66;
  *(undefined *)(param_1 + 0x16) = 0x80;
  *(undefined *)((int)param_1 + 0x59) = 0x80;
  *(undefined *)((int)param_1 + 0x5a) = 0x80;
  *(undefined2 *)(param_1 + 0x19) = 0x30;
  *(undefined2 *)((int)param_1 + 0x66) = 0x58;
  *(ushort *)((int)param_1 + 0x62) = ((bVar2 >> 3) + 0x18) * 0x40 | 0x1b;
  *(short *)(param_1 + 0x17) = sVar9;
  *(undefined2 *)((int)param_1 + 0x5e) = 0xb8;
  *(char *)(param_1 + 0x18) = cVar3;
  *(byte *)((int)param_1 + 0x61) = (bVar2 >> 2 & 1) * 'X' + '\n';
                    /* Probable PsyQ macro: addPrim(). */
  *puVar13 = *puVar13 & 0xff000000 | *(uint *)(param_2 + 4) & 0xffffff;
  *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) & 0xff000000 | (uint)puVar13 & 0xffffff;
  puVar13 = param_1 + 0x1d;
  local_56 = 0xb8;
  local_54 = 0x30;
  local_52 = 0x58;
  iVar4 = (unaff_s5 + 0xea) * 0x10000 >> 0x10;
  local_58 = (short)(unaff_s5 + 0xea);
  if (0x13f < iVar4 + 0x30) {
    local_54 = 0x140 - local_58;
  }
  if (iVar4 < 0x140) {
    func_0x800a8f20(puVar14,&local_58);
                    /* Probable PsyQ macro: addPrim(). */
    *puVar14 = *puVar14 & 0xff000000 | *(uint *)(param_2 + 4) & 0xffffff;
    *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) & 0xff000000 | (uint)puVar14 & 0xffffff;
  }
  func_0x800ac7f8(puVar13,0,0,0x4c,0);
  sVar12 = sVar12 + 0x10a;
                    /* Probable PsyQ macro: addPrim(). */
  *puVar13 = *puVar13 & 0xff000000 | *(uint *)(param_2 + 4) & 0xffffff;
  iVar4 = DAT_80112e10;
  *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) & 0xff000000 | (uint)puVar13 & 0xffffff;
  local_48 = 0xe5;
  local_47 = 0xe5;
  local_46 = 0xd5;
  local_4e = 0x13a;
  local_45 = 0;
  iVar5 = (uint)*(byte *)(iVar4 + 0x119) * 4;
  param_2 = param_2 + 4;
  local_4a = 8;
  local_4c = (undefined2)(((uint)(byte)(&DAT_8010eac0)[iVar5] * 0x26) / 0xf);
  local_50 = sVar12;
  uVar8 = overlay_2_o2_rectangle_flat_800f7180(&local_50,*(undefined4 *)(_DAT_800bce54 + 0x14),param_2);
  iVar4 = _DAT_800bce54;
  *(undefined4 *)(_DAT_800bce54 + 0x14) = uVar8;
  local_4e = 0x14d;
  local_4a = 8;
  local_4c = (undefined2)(((uint)(byte)(&DAT_8010eac1)[iVar5] * 0x26) / 0xf);
  local_50 = sVar12;
  uVar8 = overlay_2_o2_rectangle_flat_800f7180(&local_50,*(undefined4 *)(iVar4 + 0x14),param_2);
  iVar4 = _DAT_800bce54;
  *(undefined4 *)(_DAT_800bce54 + 0x14) = uVar8;
  local_4e = 0x160;
  local_4a = 8;
  local_4c = (undefined2)(((uint)(byte)(&DAT_8010eac2)[iVar5] * 0x26) / 0xf);
  local_50 = sVar12;
  uVar8 = overlay_2_o2_rectangle_flat_800f7180(&local_50,*(undefined4 *)(iVar4 + 0x14),param_2);
  iVar4 = DAT_80112dc0;
  *(undefined4 *)(_DAT_800bce54 + 0x14) = uVar8;
  *(undefined *)(*(int *)(iVar4 + 0x5c) + 0xc) = (&DAT_8010eac3)[iVar5];
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xd) = *(undefined *)(DAT_80112e10 + 0x119);
  return param_1 + 0x20;
}



/* 800f9b10 */
/* upstream candidate. switch dispatch */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_selector_commit_variants_800f9b10(void)

{
  undefined uVar1;
  undefined4 uVar2;
  
  uVar2 = overlay_2_o2_aircraft_label_800febb8((int)*(short *)(_DAT_800bce60 + 0x38c),(int)*(short *)(_DAT_800bce60 + 0x38e)
                       ,0,*(undefined *)(DAT_80112e10 + 0x14));
  switch(uVar2) {
  case 0:
    uVar1 = 1;
    break;
  case 1:
    uVar1 = 2;
    break;
  case 2:
    uVar1 = 3;
    break;
  case 3:
    uVar1 = 4;
    break;
  case 4:
    uVar1 = 5;
    break;
  case 5:
    uVar1 = 6;
    break;
  default:
    goto switchD_800f9b60_caseD_6;
  }
  *(undefined *)(_DAT_800bce60 + 0x3a9) = uVar1;
switchD_800f9b60_caseD_6:
  uVar2 = overlay_2_o2_aircraft_label_800febb8((int)*(short *)(_DAT_800bce60 + 0x38c),(int)*(short *)(_DAT_800bce60 + 0x38e)
                       ,1,*(undefined *)(DAT_80112e10 + 0x15));
  switch(uVar2) {
  case 0:
    *(undefined *)(_DAT_800bce60 + 0x3aa) = 0;
    *(undefined *)(_DAT_800bce60 + 0x3ab) = 0;
    return;
  case 1:
    uVar1 = 1;
    break;
  case 2:
    uVar1 = 2;
    break;
  case 3:
    *(undefined *)(_DAT_800bce60 + 0x3aa) = 1;
    *(undefined *)(_DAT_800bce60 + 0x3ab) = 3;
    return;
  case 4:
    uVar1 = 4;
    break;
  case 5:
    uVar1 = 10;
    break;
  case 6:
    uVar1 = 7;
    break;
  case 7:
    *(undefined *)(_DAT_800bce60 + 0x3aa) = 1;
    *(undefined *)(_DAT_800bce60 + 0x3ab) = 5;
    return;
  case 8:
    uVar1 = 6;
    break;
  default:
    return;
  }
  *(undefined *)(_DAT_800bce60 + 0x3aa) = uVar1;
  *(undefined *)(_DAT_800bce60 + 0x3ab) = uVar1;
  return;
}



/* 800f9b20 */
/* unresolved. switch dispatch */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800f9b20(void)

{
  undefined uVar1;
  int in_v0;
  undefined4 uVar2;
  int in_v1;
  
  uVar2 = overlay_2_o2_aircraft_label_800febb8((int)*(short *)(in_v1 + 0x38c),(int)*(short *)(in_v1 + 0x38e),0,
                       *(undefined *)(in_v0 + 0x14));
  switch(uVar2) {
  case 0:
    uVar1 = 1;
    break;
  case 1:
    uVar1 = 2;
    break;
  case 2:
    uVar1 = 3;
    break;
  case 3:
    uVar1 = 4;
    break;
  case 4:
    uVar1 = 5;
    break;
  case 5:
    uVar1 = 6;
    break;
  default:
    goto switchD_800f9b60_caseD_6;
  }
  *(undefined *)(_DAT_800bce60 + 0x3a9) = uVar1;
switchD_800f9b60_caseD_6:
  uVar2 = overlay_2_o2_aircraft_label_800febb8((int)*(short *)(_DAT_800bce60 + 0x38c),(int)*(short *)(_DAT_800bce60 + 0x38e)
                       ,1,*(undefined *)(DAT_80112e10 + 0x15));
  switch(uVar2) {
  case 0:
    *(undefined *)(_DAT_800bce60 + 0x3aa) = 0;
    *(undefined *)(_DAT_800bce60 + 0x3ab) = 0;
    return;
  case 1:
    uVar1 = 1;
    break;
  case 2:
    uVar1 = 2;
    break;
  case 3:
    *(undefined *)(_DAT_800bce60 + 0x3aa) = 1;
    *(undefined *)(_DAT_800bce60 + 0x3ab) = 3;
    return;
  case 4:
    uVar1 = 4;
    break;
  case 5:
    uVar1 = 10;
    break;
  case 6:
    uVar1 = 7;
    break;
  case 7:
    *(undefined *)(_DAT_800bce60 + 0x3aa) = 1;
    *(undefined *)(_DAT_800bce60 + 0x3ab) = 5;
    return;
  case 8:
    uVar1 = 6;
    break;
  default:
    return;
  }
  *(undefined *)(_DAT_800bce60 + 0x3aa) = uVar1;
  *(undefined *)(_DAT_800bce60 + 0x3ab) = uVar1;
  return;
}



/* 800f9cf0 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_selector_description_800f9cf0(void)

{
  uint *puVar1;
  int iVar2;
  int iVar3;
  
  puVar1 = *(uint **)(DAT_80112dc4 + 0x274);
  *(undefined2 *)(puVar1 + 3) = 0x84;
  *(undefined2 *)((int)puVar1 + 0xe) = 0x13e;
  *(undefined2 *)((int)puVar1 + 10) = 0x1d;
  *(undefined *)((int)puVar1 + 3) = 3;
  *(undefined *)(puVar1 + 1) = 0;
  *(undefined *)((int)puVar1 + 5) = 0;
  *(undefined *)((int)puVar1 + 6) = 0;
                    /* Probable PsyQ macro: setTile() */
  *(undefined *)((int)puVar1 + 7) = 0x60;
  iVar3 = DAT_80112dc4;
  *(undefined2 *)(puVar1 + 2) = 0;
                    /* Probable PsyQ macro: addPrim(). */
  *puVar1 = *puVar1 & 0xff000000 | **(uint **)(iVar3 + 8) & 0xffffff;
  **(uint **)(iVar3 + 8) = **(uint **)(iVar3 + 8) & 0xff000000 | (uint)puVar1 & 0xffffff;
  *(uint **)(iVar3 + 0x274) = puVar1 + 4;
  iVar2 = (int)*(short *)(iVar3 + *(int *)(iVar3 + 0xc0) * 2 + 0x1e0);
  iVar3 = iVar2;
  if (iVar2 < 1) {
    iVar3 = 1;
  }
  if (0x24 < iVar2) {
    iVar3 = 0x24;
  }
  overlay_2_o2_text_font_800f35b8(7);
  overlay_2_o2_text_rgb_800f33d0(0,0x80,0);
  overlay_2_o2_text_at_800f33a8(0xc,0x40);
  overlay_2_o2_text_sprite_label_800f4a78(s_MODEL_ID_800cd66c);
  overlay_2_o2_text_at_800f33a8(0xc,0x60);
  overlay_2_o2_text_sprite_label_800f4a78((&PTR_s_________8010eb3c)[iVar3 * 3]);
  overlay_2_o2_text_at_800f33a8(0xc,0x70);
  overlay_2_o2_text_sprite_label_800f4a78((&PTR_s___________8010eb40)[iVar3 * 3]);
  overlay_2_o2_text_at_800f33a8(0xc,0x90);
  overlay_2_o2_text_sprite_label_800f4a78((&PTR_s__________________8010eb44)[iVar3 * 3]);
  return;
}



/* 800f9e68 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_selector_begin_800f9e68(void)

{
  undefined2 *puVar1;
  
  puVar1 = DAT_80112e10;
  DAT_80112e10[1] = 0;
  *puVar1 = 1;
  overlay_2_o2_flag_800def94(4,0);
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) != 0) {
    overlay_2_o2_selector_description_800f9cf0();
  }
  return;
}



/* 800f9ec8 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_selector_choose_800f9ec8(void)

{
  uint *puVar1;
  short sVar2;
  undefined2 *puVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  
  iVar4 = _DAT_800bce60;
  if (((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) != 0) && (*(short *)(DAT_80112dc4 + 0x1c6) != 3)) {
    puVar1 = (uint *)(_DAT_800bce60 + 300);
    *(uint *)(_DAT_800bce60 + 0x130) = *(uint *)(_DAT_800bce60 + 0x130) & 0xffffffc3;
    *(uint *)(iVar4 + 300) = *puVar1 & 0xffffffc3;
  }
  overlay_2_o2_flag_800def94(1,0);
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
    if (*(int *)(DAT_80112dc4 + 0xc0) == 0) {
      uVar5 = 2;
    }
    else if ((*(uint *)(_DAT_800bce60 + 0x128) & 4) == 0) {
      uVar5 = 0;
    }
    else {
      uVar5 = 1;
    }
    overlay_2_o2_flag_800def94(2,uVar5);
    if (*(int *)(DAT_80112dc4 + 0xc0) == *(int *)(DAT_80112dc4 + 0xe4) + -1) {
      uVar5 = 3;
      uVar6 = 2;
    }
    else {
      uVar5 = 3;
      if ((*(uint *)(_DAT_800bce60 + 0x128) & 8) == 0) goto LAB_800fa068;
      uVar6 = 1;
    }
  }
  else if (*(short *)(_DAT_800bce60 + 0x38c) == 0x2a) {
    overlay_2_o2_flag_800def94(3,2);
    uVar5 = 2;
    uVar6 = 2;
  }
  else {
    overlay_2_o2_flag_800def94(2,(*(uint *)(_DAT_800bce60 + 0x128) & 4) != 0);
    uVar5 = 3;
    if ((*(uint *)(_DAT_800bce60 + 0x128) & 8) == 0) {
LAB_800fa068:
      uVar5 = 3;
      uVar6 = 0;
    }
    else {
      uVar6 = 1;
    }
  }
  overlay_2_o2_flag_800def94(uVar5,uVar6);
  overlay_2_o2_flag_800def94(4,*(short *)(*(int *)(DAT_80112dc4 + 0x16c) + 0x6a) == 2);
  if (*(short *)(_DAT_800bce60 + 0x38c) != 0x2a) {
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 8) == 0) {
      if ((*(uint *)(_DAT_800bce60 + 0x130) & 4) == 0) goto LAB_800fa258;
      if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
        if (*(int *)(DAT_80112dc4 + 0xc0) < 1) goto LAB_800fa258;
        *(int *)(DAT_80112dc4 + 0xc0) = *(int *)(DAT_80112dc4 + 0xc0) + -1;
      }
      else {
        overlay_2_o2_aircraft_group_800fe6e0(0,(int)*(short *)(DAT_80112dc4 + *(int *)(DAT_80112dc4 + 0xc0) * 2 + 0x1e0));
        iVar4 = *(int *)(DAT_80112dc4 + 0xc0);
        if (iVar4 < 1) {
          iVar4 = (int)*(short *)(DAT_80112dc4 + 0x262);
        }
        *(int *)(DAT_80112dc4 + 0xc0) = iVar4 + -1;
        *(undefined4 *)(DAT_80112dc4 + 0xc4) = 0;
      }
    }
    else if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
      if (*(int *)(DAT_80112dc4 + 0xe4) + -1 <= *(int *)(DAT_80112dc4 + 0xc0)) goto LAB_800fa258;
      *(int *)(DAT_80112dc4 + 0xc0) = *(int *)(DAT_80112dc4 + 0xc0) + 1;
    }
    else {
      overlay_2_o2_aircraft_group_800fe6e0(0,(int)*(short *)(DAT_80112dc4 + *(int *)(DAT_80112dc4 + 0xc0) * 2 + 0x1e0));
      if (*(int *)(DAT_80112dc4 + 0xc0) < *(short *)(DAT_80112dc4 + 0x262) + -1) {
        *(int *)(DAT_80112dc4 + 0xc0) = *(int *)(DAT_80112dc4 + 0xc0) + 1;
      }
      else {
        *(undefined4 *)(DAT_80112dc4 + 0xc0) = 0;
      }
      *(undefined4 *)(DAT_80112dc4 + 0xc4) = 0;
    }
    func_0x8002db4c(0x3d);
    overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(8,3,0xffffffff,0xffffffff);
  }
LAB_800fa258:
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
    overlay_2_o2_selector_model_stage_800f7994(1);
  }
  else {
    overlay_2_o2_selector_description_800f9cf0();
  }
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
    sVar2 = *(short *)(DAT_80112dc4 + 0x1c6);
    if (((((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
         ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) && (iVar4 = overlay_2_o2_fade_state_800dee84(2), iVar4 == 2))
       && (sVar2 == 3)) {
      overlay_2_o2_fade_set_800dee08(5,3,0xffffffff,0xffffffff);
      overlay_2_o2_fade_set_800dee08(6,3,0xffffffff,0xffffffff);
      overlay_2_o2_fade_set_800dee08(3,3,0xffffffff,0xffffffff);
      overlay_2_o2_fade_set_800dee08(8,3,0xffffffff,0xffffffff);
      func_0x8002db4c(0x5b);
      func_0x8002db4c(0x3c);
      puVar3 = DAT_80112e10;
      DAT_80112e10[1] = 1;
      *puVar3 = 2;
    }
  }
  else if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
          ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    func_0x8002db4c(0x5b);
    func_0x8002db4c(0x3c);
    puVar3 = DAT_80112e10;
    DAT_80112e10[1] = 1;
    *puVar3 = 2;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(3,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(0xb,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(5,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(6,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(7,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(8,3,0xffffffff,0xffffffff);
    func_0x8002db4c(0x5b);
    func_0x8002db4c(0x3b);
    overlay_2_o2_hangar_effect2_exit_80100994();
    puVar3 = DAT_80112e10;
    DAT_80112e10[1] = 2;
    *puVar3 = 2;
  }
  return;
}



/* 800f9ed0 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800f9ed0(undefined4 param_1,int param_2)

{
  short sVar1;
  undefined2 *puVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  
  if (((*(uint *)(param_2 + 0x96c) & 0x10) != 0) && (*(short *)(DAT_80112dc4 + 0x1c6) != 3)) {
    *(uint *)(param_2 + 0x130) = *(uint *)(param_2 + 0x130) & 0xffffffc3;
    *(uint *)(param_2 + 300) = *(uint *)(param_2 + 300) & 0xffffffc3;
  }
  overlay_2_o2_flag_800def94(1,0);
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
    if (*(int *)(DAT_80112dc4 + 0xc0) == 0) {
      uVar4 = 2;
    }
    else if ((*(uint *)(_DAT_800bce60 + 0x128) & 4) == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = 1;
    }
    overlay_2_o2_flag_800def94(2,uVar4);
    if (*(int *)(DAT_80112dc4 + 0xc0) == *(int *)(DAT_80112dc4 + 0xe4) + -1) {
      uVar4 = 3;
      uVar5 = 2;
    }
    else {
      uVar4 = 3;
      if ((*(uint *)(_DAT_800bce60 + 0x128) & 8) == 0) goto LAB_800fa068;
      uVar5 = 1;
    }
  }
  else if (*(short *)(_DAT_800bce60 + 0x38c) == 0x2a) {
    overlay_2_o2_flag_800def94(3,2);
    uVar4 = 2;
    uVar5 = 2;
  }
  else {
    overlay_2_o2_flag_800def94(2,(*(uint *)(_DAT_800bce60 + 0x128) & 4) != 0);
    uVar4 = 3;
    if ((*(uint *)(_DAT_800bce60 + 0x128) & 8) == 0) {
LAB_800fa068:
      uVar4 = 3;
      uVar5 = 0;
    }
    else {
      uVar5 = 1;
    }
  }
  overlay_2_o2_flag_800def94(uVar4,uVar5);
  overlay_2_o2_flag_800def94(4,*(short *)(*(int *)(DAT_80112dc4 + 0x16c) + 0x6a) == 2);
  if (*(short *)(_DAT_800bce60 + 0x38c) != 0x2a) {
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 8) == 0) {
      if ((*(uint *)(_DAT_800bce60 + 0x130) & 4) == 0) goto LAB_800fa258;
      if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
        if (*(int *)(DAT_80112dc4 + 0xc0) < 1) goto LAB_800fa258;
        *(int *)(DAT_80112dc4 + 0xc0) = *(int *)(DAT_80112dc4 + 0xc0) + -1;
      }
      else {
        overlay_2_o2_aircraft_group_800fe6e0(0,(int)*(short *)(DAT_80112dc4 + *(int *)(DAT_80112dc4 + 0xc0) * 2 + 0x1e0));
        iVar3 = *(int *)(DAT_80112dc4 + 0xc0);
        if (iVar3 < 1) {
          iVar3 = (int)*(short *)(DAT_80112dc4 + 0x262);
        }
        *(int *)(DAT_80112dc4 + 0xc0) = iVar3 + -1;
        *(undefined4 *)(DAT_80112dc4 + 0xc4) = 0;
      }
    }
    else if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
      if (*(int *)(DAT_80112dc4 + 0xe4) + -1 <= *(int *)(DAT_80112dc4 + 0xc0)) goto LAB_800fa258;
      *(int *)(DAT_80112dc4 + 0xc0) = *(int *)(DAT_80112dc4 + 0xc0) + 1;
    }
    else {
      overlay_2_o2_aircraft_group_800fe6e0(0,(int)*(short *)(DAT_80112dc4 + *(int *)(DAT_80112dc4 + 0xc0) * 2 + 0x1e0));
      if (*(int *)(DAT_80112dc4 + 0xc0) < *(short *)(DAT_80112dc4 + 0x262) + -1) {
        *(int *)(DAT_80112dc4 + 0xc0) = *(int *)(DAT_80112dc4 + 0xc0) + 1;
      }
      else {
        *(undefined4 *)(DAT_80112dc4 + 0xc0) = 0;
      }
      *(undefined4 *)(DAT_80112dc4 + 0xc4) = 0;
    }
    func_0x8002db4c(0x3d);
    overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(8,3,0xffffffff,0xffffffff);
  }
LAB_800fa258:
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
    overlay_2_o2_selector_model_stage_800f7994(1);
  }
  else {
    overlay_2_o2_selector_description_800f9cf0();
  }
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
    sVar1 = *(short *)(DAT_80112dc4 + 0x1c6);
    if (((((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
         ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) && (iVar3 = overlay_2_o2_fade_state_800dee84(2), iVar3 == 2))
       && (sVar1 == 3)) {
      overlay_2_o2_fade_set_800dee08(5,3,0xffffffff,0xffffffff);
      overlay_2_o2_fade_set_800dee08(6,3,0xffffffff,0xffffffff);
      overlay_2_o2_fade_set_800dee08(3,3,0xffffffff,0xffffffff);
      overlay_2_o2_fade_set_800dee08(8,3,0xffffffff,0xffffffff);
      func_0x8002db4c(0x5b);
      func_0x8002db4c(0x3c);
      puVar2 = DAT_80112e10;
      DAT_80112e10[1] = 1;
      *puVar2 = 2;
    }
  }
  else if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
          ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    func_0x8002db4c(0x5b);
    func_0x8002db4c(0x3c);
    puVar2 = DAT_80112e10;
    DAT_80112e10[1] = 1;
    *puVar2 = 2;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(3,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(0xb,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(5,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(6,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(7,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(8,3,0xffffffff,0xffffffff);
    func_0x8002db4c(0x5b);
    func_0x8002db4c(0x3b);
    overlay_2_o2_hangar_effect2_exit_80100994();
    puVar2 = DAT_80112e10;
    DAT_80112e10[1] = 2;
    *puVar2 = 2;
  }
  return;
}



/* 800fa4e4 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_selector_commit_tick_800fa4e4(void)

{
  short *psVar1;
  undefined2 *puVar2;
  undefined uVar3;
  short sVar4;
  int iVar5;
  undefined4 uVar6;
  
  overlay_2_o2_flag_800def94(1,0);
  overlay_2_o2_flag_800def94(4,DAT_80112e10[1] == 1);
  iVar5 = overlay_2_o2_fade_state_800dee84(6);
  if (iVar5 == 0) {
    if (DAT_80112e10[1] == 1) {
      overlay_2_o2_fade_set_800dee08(8,1,0,0x19);
      overlay_2_o2_entry_reset_800deca8(0,0xb);
      overlay_2_o2_group_set_800dedf0(0,0x7a01);
      func_0x8002db4c(0x5a);
      puVar2 = DAT_80112e10;
      *DAT_80112e10 = 3;
      *(uint *)(puVar2 + 8) = *(uint *)(puVar2 + 8) & 0xfffffffd;
      sVar4 = overlay_2_o2_aircraft_id_800fe8d8((int)*(short *)(_DAT_800bce60 + 0x38c),
                           *(undefined4 *)(DAT_80112dc4 + 0xc0));
      psVar1 = (short *)(_DAT_800bce60 + 0x38c);
      *(short *)(_DAT_800bce60 + 0x38e) = sVar4;
      uVar3 = overlay_2_o2_aircraft_default_variant_800fead4((int)*psVar1,(int)sVar4,0);
      puVar2 = DAT_80112e10;
      *(undefined *)(DAT_80112e10 + 0xb) = uVar3;
      *(undefined *)(puVar2 + 10) = uVar3;
      uVar3 = overlay_2_o2_aircraft_default_variant_800fead4((int)*(short *)(_DAT_800bce60 + 0x38c),
                           (int)*(short *)(_DAT_800bce60 + 0x38e),1);
      puVar2 = DAT_80112e10;
      *(undefined *)((int)DAT_80112e10 + 0x17) = uVar3;
      *(undefined *)((int)puVar2 + 0x15) = uVar3;
      uVar3 = overlay_2_o2_aircraft_variant_800fe9c0((int)*(short *)(_DAT_800bce60 + 0x38c),
                           (int)*(short *)(_DAT_800bce60 + 0x38e),0);
      *(undefined *)(DAT_80112e10 + 0x8d) = uVar3;
      uVar3 = overlay_2_o2_aircraft_variant_800fe9c0((int)*(short *)(_DAT_800bce60 + 0x38c),
                           (int)*(short *)(_DAT_800bce60 + 0x38e),1);
      *(undefined *)((int)DAT_80112e10 + 0x11b) = uVar3;
    }
    if (DAT_80112e10[1] == 2) {
      func_0x8002c6a8(0,0);
      if ((*(short *)(&DAT_801127ac + *(short *)(_DAT_800bce60 + 0x38c) * 0xc) == -1) ||
         ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) != 0)) {
        *(undefined *)(DAT_80112dc4 + 0x7c) = 0;
        *(undefined *)(DAT_80112dc4 + 0x7d) = 0;
        *(undefined *)(DAT_80112dc4 + 0x7e) = 0;
        overlay_2_o2_entry_enter_800debb8(0,1);
        if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) != 0) {
          *(undefined2 *)(_DAT_800bce60 + 0x38c) = 0x3b;
        }
      }
      else {
        overlay_2_o2_entry_enter_800debb8(0,5);
        overlay_2_o2_entry_enter_800debb8(0,6);
        overlay_2_o2_entry_set_800deb5c(0,7,0,0,0x1f0,0);
        overlay_2_o2_group_set_800dedf0(0,0xe1);
        func_0x8002db4c(0x5a);
        *(undefined2 *)(DAT_80112dc4 + 0x84) = 1;
      }
      uVar6 = func_0x8002db4c(0x5d);
      *(undefined4 *)(DAT_80112dc4 + 0x130) = uVar6;
      uVar6 = func_0x8002db4c(0x5e);
      *(undefined4 *)(DAT_80112dc4 + 0x134) = uVar6;
      uVar6 = func_0x8002db4c(0x5f);
      *(undefined4 *)(DAT_80112dc4 + 0x138) = uVar6;
      uVar6 = func_0x8002db4c(0x60);
      *(undefined4 *)(DAT_80112dc4 + 0x13c) = uVar6;
      uVar6 = func_0x8002db4c(0x61);
      iVar5 = DAT_80112dc4;
      *(undefined4 *)(DAT_80112dc4 + 0x140) = uVar6;
      *(undefined2 *)(iVar5 + 0x86) = 0;
      overlay_2_o2_fade_set_800dee08(1,1,0,0x28);
      *(undefined4 *)(DAT_80112e10 + 8) = 0;
      func_0x80027538();
      iVar5 = _DAT_800bce54;
      *(undefined4 *)(_DAT_800bce54 + 0x24) = 0;
      *(undefined4 *)(iVar5 + 0x20) = 0;
    }
  }
  else {
    iVar5 = overlay_2_o2_fade_value_800deea8(6);
    overlay_2_o2_selector_palette_draw_800f7c24(0x19 - iVar5);
  }
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) != 0) {
    overlay_2_o2_selector_description_800f9cf0();
  }
  return;
}



/* 800fa860 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_selector_fade_in_800fa860(void)

{
  undefined2 *puVar1;
  int iVar2;
  
  overlay_2_o2_flag_800def94(1,1);
  overlay_2_o2_flag_800def94(4,0);
  iVar2 = overlay_2_o2_fade_state_800dee84(8);
  puVar1 = DAT_80112e10;
  if (iVar2 == 2) {
    *DAT_80112e10 = 4;
    puVar1[1] = 0;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) != 0) {
    overlay_2_o2_selector_description_800f9cf0();
  }
  return;
}



/* 800fa8e0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_selector_confirm_800fa8e0(void)

{
  undefined2 *puVar1;
  
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) != 0) {
    overlay_2_o2_selector_description_800f9cf0();
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    overlay_2_o2_fade_set_800dee08(8,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(8,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(7,3,0xffffffff,0xffffffff);
    func_0x8002db4c(0x5b);
    func_0x8002db4c(0x3c);
    puVar1 = DAT_80112e10;
    *DAT_80112e10 = 5;
    puVar1[1] = 1;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    overlay_2_o2_fade_set_800dee08(8,3,0xffffffff,0xffffffff);
    func_0x8002db4c(0x5b);
    func_0x8002db4c(0x3b);
    puVar1 = DAT_80112e10;
    *DAT_80112e10 = 5;
    puVar1[1] = 2;
  }
  return;
}



/* 800faa48 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_selector_exit_800faa48(void)

{
  uint *puVar1;
  int iVar2;
  undefined2 *puVar3;
  int iVar4;
  undefined4 uVar5;
  
  overlay_2_o2_flag_800def94(4,DAT_80112e10[1] != 2);
  iVar4 = overlay_2_o2_fade_state_800dee84(8);
  iVar2 = DAT_80112dc4;
  if (iVar4 == 0) {
    if (DAT_80112e10[1] == 1) {
      *(undefined4 *)(DAT_80112e10 + 8) = 0;
      *(undefined2 *)(iVar2 + 0x84) = 3;
      *(undefined2 *)(iVar2 + 0x86) = 0;
      overlay_2_o2_selector_commit_variants_800f9b10();
      func_0x80027538(DAT_80112e10);
      overlay_2_o2_voice_control_800f7524(3,0);
      func_0x8002db4c(0x5a);
    }
    if (DAT_80112e10[1] == 2) {
      if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
        overlay_2_o2_fade_set_800dee08(3,1,0,0x19);
        overlay_2_o2_fade_set_800dee08(5,1,0,0x19);
        overlay_2_o2_fade_set_800dee08(6,1,0,0x19);
        uVar5 = 8;
      }
      else {
        uVar5 = 3;
      }
      overlay_2_o2_fade_set_800dee08(uVar5,1,0,0x19);
      overlay_2_o2_group_set_800dedf0(0,0x7701);
      func_0x8002db4c(0x5a);
      puVar3 = DAT_80112e10;
      puVar1 = (uint *)(DAT_80112e10 + 8);
      *DAT_80112e10 = 0;
      *(uint *)(puVar3 + 8) = *puVar1 | 2;
    }
  }
  else {
    uVar5 = overlay_2_o2_fade_value_800deea8(8);
    overlay_2_o2_selector_palette_draw_800f7c24(uVar5);
  }
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) != 0) {
    overlay_2_o2_selector_description_800f9cf0();
  }
  return;
}



/* 800faa50 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800faa50(void)

{
  uint *puVar1;
  int iVar2;
  undefined2 *puVar3;
  int in_v0;
  int iVar4;
  undefined4 uVar5;
  
  overlay_2_o2_flag_800def94(4,*(short *)(in_v0 + 2) != 2);
  iVar4 = overlay_2_o2_fade_state_800dee84(8);
  iVar2 = DAT_80112dc4;
  if (iVar4 == 0) {
    if (DAT_80112e10[1] == 1) {
      *(undefined4 *)(DAT_80112e10 + 8) = 0;
      *(undefined2 *)(iVar2 + 0x84) = 3;
      *(undefined2 *)(iVar2 + 0x86) = 0;
      overlay_2_o2_selector_commit_variants_800f9b10();
      func_0x80027538(DAT_80112e10);
      overlay_2_o2_voice_control_800f7524(3,0);
      func_0x8002db4c(0x5a);
    }
    if (DAT_80112e10[1] == 2) {
      if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
        overlay_2_o2_fade_set_800dee08(3,1,0,0x19);
        overlay_2_o2_fade_set_800dee08(5,1,0,0x19);
        overlay_2_o2_fade_set_800dee08(6,1,0,0x19);
        uVar5 = 8;
      }
      else {
        uVar5 = 3;
      }
      overlay_2_o2_fade_set_800dee08(uVar5,1,0,0x19);
      overlay_2_o2_group_set_800dedf0(0,0x7701);
      func_0x8002db4c(0x5a);
      puVar3 = DAT_80112e10;
      puVar1 = (uint *)(DAT_80112e10 + 8);
      *DAT_80112e10 = 0;
      *(uint *)(puVar3 + 8) = *puVar1 | 2;
    }
  }
  else {
    uVar5 = overlay_2_o2_fade_value_800deea8(8);
    overlay_2_o2_selector_palette_draw_800f7c24(uVar5);
  }
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) != 0) {
    overlay_2_o2_selector_description_800f9cf0();
  }
  return;
}



/* 800fabe8 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_selector_alloc_800fabe8(void)

{
  short *psVar1;
  int iVar2;
  undefined2 *puVar3;
  uint uVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  uVar4 = overlay_2_o2_campaign_rank_mask_800f78b0();
  *(uint *)(DAT_80112dc4 + 0x26c) = uVar4;
  func_0x8002c6a8(0,0);
  DAT_80112e10 = (undefined2 *)func_0x80027410(0x13c);
  uVar5 = func_0x80027410(0x4000);
  puVar3 = DAT_80112e10;
  iVar6 = DAT_80112dc4;
  iVar2 = _DAT_800bce60;
  *(undefined4 *)(DAT_80112e10 + 2) = uVar5;
  *puVar3 = 0;
  puVar3[1] = 0;
  *(undefined4 *)(puVar3 + 0x90) = 0;
  *(undefined4 *)(iVar6 + 0xc0) = 0;
  if ((*(uint *)(iVar2 + 0x96c) & 0x10) != 0) {
    if ((uVar4 & 4) != 0) {
      *(undefined *)(iVar2 + 0x98d) = 1;
    }
    if ((uVar4 & 2) != 0) {
      *(undefined *)(_DAT_800bce60 + 0x98f) = 1;
    }
    if ((uVar4 & 1) != 0) {
      *(undefined *)(_DAT_800bce60 + 0x993) = 1;
      *(undefined *)(_DAT_800bce60 + 0x994) = 1;
      *(undefined *)(_DAT_800bce60 + 0x995) = 1;
      *(undefined *)(_DAT_800bce60 + 0x996) = 1;
      *(undefined *)(_DAT_800bce60 + 0x997) = 1;
      *(undefined *)(_DAT_800bce60 + 0x998) = 1;
      *(undefined *)(_DAT_800bce60 + 0x975) = 1;
      *(undefined *)(_DAT_800bce60 + 0x976) = 1;
      *(undefined *)(_DAT_800bce60 + 0x986) = 1;
      *(undefined *)(_DAT_800bce60 + 0x987) = 1;
    }
    iVar6 = DAT_80112dc4;
    iVar2 = _DAT_800bce60;
    *(undefined2 *)(DAT_80112dc4 + 0x262) = 0;
    *(undefined2 *)(iVar6 + 0x260) = 0;
    iVar7 = 0;
    iVar8 = iVar2;
    if (*(short *)(iVar2 + 0x38c) == 0x2a) {
      *(undefined2 *)(iVar6 + 0x1e0) = 0x18;
      *(undefined2 *)(iVar6 + 0x262) = 1;
    }
    else {
      do {
        if ((*(char *)(iVar8 + 0x974) == '\x01') && (iVar7 != 0x18)) {
          *(short *)(iVar6 + *(short *)(iVar6 + 0x262) * 2 + 0x1e0) = (short)iVar7;
          if (*(short *)(iVar2 + 0x38e) == iVar7) {
            *(undefined2 *)(iVar6 + 0x260) = *(undefined2 *)(iVar6 + 0x262);
          }
          *(short *)(iVar6 + 0x262) = *(short *)(iVar6 + 0x262) + 1;
        }
        iVar7 = iVar7 + 1;
        iVar8 = iVar2 + iVar7;
      } while (iVar7 < 0x40);
    }
    iVar6 = DAT_80112dc4;
    iVar2 = _DAT_800bce60;
    psVar1 = (short *)(DAT_80112dc4 + 0x260);
    *(int *)(DAT_80112dc4 + 0xc0) = (int)*psVar1;
    if (*(short *)(iVar6 + *psVar1 * 2 + 0x1e0) != *(short *)(iVar2 + 0x38e)) {
      *(undefined4 *)(iVar6 + 0xc0) = 0;
      *(undefined2 *)(iVar6 + 0x260) = 0;
    }
    *(undefined4 *)(DAT_80112dc4 + 0xc4) = 0;
  }
  overlay_2_o2_panel_scene_alloc_800fc148();
  overlay_2_o2_panel_camera_init_800fc488();
  puVar3 = DAT_80112e10;
  iVar2 = DAT_80112dc4;
  *(undefined **)(DAT_80112e10 + 6) = &DAT_8010eb0c;
  iVar8 = *(int *)(iVar2 + 0xc0);
  iVar6 = *(int *)(iVar2 + 0xb8);
  *(undefined *)(puVar3 + 0x8c) = 0;
  iVar2 = _DAT_800bce60;
  *(int *)(puVar3 + 4) = iVar6 + iVar8 * 0x18;
  if ((~*(uint *)(iVar2 + 0x96c) & 0x10) != 0) {
    overlay_2_o2_voice_script_800f7514(&DAT_8010eb00);
  }
  func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x130));
  func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x134));
  func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x138));
  func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x13c));
  func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x140));
  if ((~*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) != 0) {
    overlay_2_o2_voice_control_800f7524(1,0);
  }
  func_0x8002db4c(0x5a);
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
    overlay_2_o2_fade_set_800dee08(2,1,0,0x19);
    overlay_2_o2_fade_set_800dee08(8,1,0,0x19);
    overlay_2_o2_fade_set_800dee08(1,1,0,0x19);
    overlay_2_o2_fade_set_800dee08(3,1,0,0x19);
    overlay_2_o2_fade_set_800dee08(0xb,1,0,0x19);
    overlay_2_o2_fade_set_800dee08(5,1,0,0x19);
    uVar5 = 6;
  }
  else {
    overlay_2_o2_fade_set_800dee08(3,1,0,0x19);
    uVar5 = 0xb;
  }
  overlay_2_o2_fade_set_800dee08(uVar5,1,0,0x19);
  overlay_2_o2_fade_set_800dee08(7,1,0,0x19);
  overlay_2_o2_group_set_800dedf0(0,0x7701);
  iVar2 = _DAT_800bce5c;
  **(uint **)(_DAT_800bce5c + 8) = **(uint **)(_DAT_800bce5c + 8) | 0x1c000;
  *(undefined *)(*(int *)(iVar2 + 8) + 4) = 2;
  iVar6 = DAT_80112dc4;
  iVar2 = _DAT_800bce5c;
  *(undefined4 *)(*(int *)(_DAT_800bce5c + 8) + 8) = 0;
  *(undefined4 *)(*(int *)(iVar2 + 8) + 0xc) = 0;
  *(undefined4 *)(*(int *)(iVar2 + 8) + 0x10) = 0;
  *(undefined2 *)(*(int *)(iVar2 + 8) + 0x18) = 0;
  *(undefined2 *)(*(int *)(iVar2 + 8) + 0x1a) = 0x1000;
  *(undefined2 *)(*(int *)(iVar2 + 8) + 0x1c) = 0x1000;
  func_0x800a8440(iVar6 + 0xd8,*(undefined4 *)(iVar6 + 0xd4));
  func_0x800a8194(0);
  *(undefined4 *)(DAT_80112e10 + 8) = 3;
  overlay_2_o2_selector_packets_init_800f8ac4();
  overlay_2_o2_selector_model_stage_800f7994(0);
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) != 0) {
    overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(8,3,0xffffffff,0xffffffff);
  }
  *(short *)(DAT_80112dc4 + 0x86) = *(short *)(DAT_80112dc4 + 0x86) + 1;
  return;
}



/* 800fb10c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_selector_tick_800fb10c(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  if (((~*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) != 0) && (*(ushort *)DAT_80112e10 != 5)) {
    overlay_2_o2_voice_control_800f7524(1,0);
  }
  if (*DAT_80112e10 != 0x20002) {
    func_0x800a8680(*(undefined4 *)(_DAT_800bce54 + 0x10),0x40);
    iVar2 = DAT_80112dc4;
    iVar1 = _DAT_800bce54;
    **(uint **)(_DAT_800bce54 + 0x10) =
         **(uint **)(_DAT_800bce54 + 0x10) & 0xff000000 |
         *(uint *)(*(int *)(DAT_80112dc4 + 8) + 0xc) & 0xffffff;
    *(uint *)(*(int *)(iVar2 + 8) + 0xc) =
         *(uint *)(*(int *)(iVar2 + 8) + 0xc) & 0xff000000 |
         *(int *)(iVar1 + 0x10) + 0xfcU & 0xffffff;
    overlay_2_o2_selector_model_tick_800f7be8();
  }
  if (*(ushort *)DAT_80112e10 - 3 < 3) {
    overlay_2_o2_selector_variants_tick_800f8c0c();
    uVar3 = overlay_2_o2_selector_cards_800f8fa8(*(undefined4 *)(DAT_80112dc4 + 0x274),*(undefined4 *)(DAT_80112dc4 + 8));
    *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar3;
  }
  uVar3 = overlay_2_o2_selector_chart_800f7ea4(*(undefined4 *)(DAT_80112dc4 + 0x274));
  *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar3;
  (*(code *)(&PTR_FUN_8010ecf8)[(short)*(ushort *)DAT_80112e10])();
  overlay_2_o2_voice_control_800f7524(0,0);
  return;
}



/* 800fb114 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800fb114(void)

{
  int iVar1;
  int iVar2;
  int in_v0;
  undefined4 uVar3;
  
  if (((~*(uint *)(in_v0 + 0x96c) & 0x10) != 0) && (*(ushort *)DAT_80112e10 != 5)) {
    overlay_2_o2_voice_control_800f7524(1,0);
  }
  if (*DAT_80112e10 != 0x20002) {
    func_0x800a8680(*(undefined4 *)(_DAT_800bce54 + 0x10),0x40);
    iVar2 = DAT_80112dc4;
    iVar1 = _DAT_800bce54;
                    /* Probable PsyQ macro: addPrim(). */
    **(uint **)(_DAT_800bce54 + 0x10) =
         **(uint **)(_DAT_800bce54 + 0x10) & 0xff000000 |
         *(uint *)(*(int *)(DAT_80112dc4 + 8) + 0xc) & 0xffffff;
    *(uint *)(*(int *)(iVar2 + 8) + 0xc) =
         *(uint *)(*(int *)(iVar2 + 8) + 0xc) & 0xff000000 |
         *(int *)(iVar1 + 0x10) + 0xfcU & 0xffffff;
    overlay_2_o2_selector_model_tick_800f7be8();
  }
  if (*(ushort *)DAT_80112e10 - 3 < 3) {
    overlay_2_o2_selector_variants_tick_800f8c0c();
    uVar3 = overlay_2_o2_selector_cards_800f8fa8(*(undefined4 *)(DAT_80112dc4 + 0x274),*(undefined4 *)(DAT_80112dc4 + 8));
    *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar3;
  }
  uVar3 = overlay_2_o2_selector_chart_800f7ea4(*(undefined4 *)(DAT_80112dc4 + 0x274));
  *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar3;
  (*(code *)(&PTR_FUN_8010ecf8)[(short)*(ushort *)DAT_80112e10])();
  overlay_2_o2_voice_control_800f7524(0,0);
  return;
}



/* 800fb2a0 */
/* upstream candidate. visible returns 1, 0, 3, 2 */


undefined overlay_2_o2_brief_kind_800fb2a0(int param_1)

{
  undefined uVar1;
  
  if (param_1 == 0) {
    *(undefined4 *)(DAT_80112dc4 + 0x80) = 1;
    return 1;
  }
  if (param_1 < 0x14) {
    return 0;
  }
  if (param_1 < 0x23) {
    return 1;
  }
  if (param_1 < 0x28) {
    return 3;
  }
  if (0x2c < param_1) {
    if (param_1 < 0x31) {
      return 3;
    }
    if (0x35 < param_1) {
      if (param_1 == 0x36) {
        return 1;
      }
      uVar1 = param_1 < 0x3b;
      if (0x38 < param_1) {
        if ((bool)uVar1) {
          uVar1 = 3;
        }
        return uVar1;
      }
    }
  }
  return 2;
}



/* 800fb330 */
/* upstream candidate. loop / invokes trap */


undefined4 overlay_2_o2_loading_progress_800fb330(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined2 local_38;
  undefined2 local_36;
  short local_34;
  undefined2 local_32;
  undefined2 local_30;
  undefined2 local_2e;
  short local_2c;
  undefined2 local_2a;
  undefined local_28;
  undefined local_27;
  undefined local_26;
  undefined local_25;
  undefined local_24;
  undefined local_23;
  undefined local_22;
  undefined local_20;
  undefined local_1f;
  undefined local_1e;
  undefined local_1c;
  undefined local_1b;
  undefined local_1a;
  
  local_28 = 0xe5;
  local_27 = 0xe5;
  local_24 = 0xe5;
  local_23 = 0xe5;
  local_20 = 0xe5;
  local_1f = 0xe5;
  local_1c = 0xe5;
  local_1b = 0xe5;
  local_25 = 0;
  local_26 = 0xd5;
  local_22 = 0xd5;
  local_1e = 0xd5;
  local_1a = 0xd5;
  iVar2 = *(int *)(DAT_80112dc4 + 0x1c8);
  iVar4 = *(int *)(DAT_80112dc4 + 0x1cc) * 0x73;
  iVar5 = iVar4 / iVar2;
  if (iVar2 == 0) {
    trap(0x1c00);
  }
  if ((iVar2 == -1) && (iVar4 == -0x80000000)) {
    trap(0x1800);
  }
  if (iVar5 < 0x73) {
    if (iVar5 < 0) {
      iVar5 = 0;
    }
  }
  else {
    iVar5 = 0x72;
  }
  iVar2 = 0;
  local_38 = 0xc0;
  local_30 = 0xc0;
  local_34 = (short)iVar5 + 0xc0;
  local_36 = 0x1a4;
  local_32 = 0x1a4;
  local_2e = 0x1aa;
  local_2a = 0x1aa;
  local_2c = local_34;
  uVar1 = overlay_2_o2_poly_g4_800f7244(&local_38,param_1,*(undefined4 *)(DAT_80112dc4 + 8));
  iVar4 = 1;
  do {
    iVar3 = *(int *)(DAT_80112dc4 + 0x1c8);
    iVar5 = *(int *)(DAT_80112dc4 + 0x1cc) * 7;
    if (iVar3 == 0) {
      trap(0x1c00);
    }
    if ((iVar3 == -1) && (iVar5 == -0x80000000)) {
      trap(0x1800);
    }
    overlay_2_o2_flag_800def94(iVar4,iVar2 < iVar5 / iVar3);
    iVar2 = iVar2 + 1;
    iVar4 = iVar4 + 1;
  } while (iVar2 < 6);
  return uVar1;
}



/* 800fb4f0 */
/* upstream candidate. visible returns 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_ld_common_800fb4f0(void)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(_DAT_800bce50 + 0x60) = 0x71;
  uVar1 = func_0x8002c63c(iVar2,1);
  uVar1 = func_0x80027410(uVar1);
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(_DAT_800bce60 + 0x44) = 1;
  func_0x8002c82c(iVar2,1,uVar1,0x8009b904);
  iVar2 = DAT_80112dc4;
  *(undefined4 *)(DAT_80112dc4 + 0x1c8) = 1;
  *(undefined4 *)(iVar2 + 0x1cc) = 0;
  return 1;
}



/* 800fb574 */
/* upstream candidate. body: return *(int *)(_DAT_800bce60 + 0x44) == 0; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool overlay_2_o2_ld_wait_800fb574(void)

{
  return *(int *)(_DAT_800bce60 + 0x44) == 0;
}



/* 800fb58c */
/* upstream candidate. visible returns 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_ld_common_unpack_800fb58c(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = (undefined4 *)func_0x80027338(*(undefined4 *)(_DAT_800bce50 + 0x60));
  overlay_2_o2_upload_pack_800ecda8(*puVar1);
  if (*(int *)(DAT_80112dc4 + 0x80) == 0) {
    overlay_2_o2_upload_pack_800ecda8(puVar1[2]);
  }
  if (*(int *)(DAT_80112dc4 + 0x80) == 1) {
    overlay_2_o2_upload_pack_800ecda8(puVar1[3]);
  }
  if (*(int *)(DAT_80112dc4 + 0x80) == 2) {
    overlay_2_o2_upload_pack_800ecda8(puVar1[4]);
  }
  if (*(int *)(DAT_80112dc4 + 0x80) == 3) {
    overlay_2_o2_upload_pack_800ecda8(puVar1[5]);
  }
  func_0x8002d96c(puVar1[1]);
  func_0x80027538(puVar1[1]);
  if (*(short *)(DAT_80112dc4 + 0x1c6) == 0) {
    overlay_2_o2_group_set_800dedf0(2,1 << (*(int *)(DAT_80112dc4 + 0x80) + 2U & 0x1f) | 2);
  }
  uVar2 = func_0x8002db4c(*(undefined4 *)(&DAT_80111700 + *(int *)(DAT_80112dc4 + 0x80) * 4));
  *(undefined4 *)(DAT_80112dc4 + 0x130) = uVar2;
  return 1;
}



/* 800fb594 */
/* unresolved. visible returns 1 */


undefined4 overlay_2_entry_800fb594(void)

{
  int in_v0;
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = (undefined4 *)func_0x80027338(*(undefined4 *)(in_v0 + 0x60));
  overlay_2_o2_upload_pack_800ecda8(*puVar1);
  if (*(int *)(DAT_80112dc4 + 0x80) == 0) {
    overlay_2_o2_upload_pack_800ecda8(puVar1[2]);
  }
  if (*(int *)(DAT_80112dc4 + 0x80) == 1) {
    overlay_2_o2_upload_pack_800ecda8(puVar1[3]);
  }
  if (*(int *)(DAT_80112dc4 + 0x80) == 2) {
    overlay_2_o2_upload_pack_800ecda8(puVar1[4]);
  }
  if (*(int *)(DAT_80112dc4 + 0x80) == 3) {
    overlay_2_o2_upload_pack_800ecda8(puVar1[5]);
  }
  func_0x8002d96c(puVar1[1]);
  func_0x80027538(puVar1[1]);
  if (*(short *)(DAT_80112dc4 + 0x1c6) == 0) {
    overlay_2_o2_group_set_800dedf0(2,1 << (*(int *)(DAT_80112dc4 + 0x80) + 2U & 0x1f) | 2);
  }
  uVar2 = func_0x8002db4c(*(undefined4 *)(&DAT_80111700 + *(int *)(DAT_80112dc4 + 0x80) * 4));
  *(undefined4 *)(DAT_80112dc4 + 0x130) = uVar2;
  return 1;
}



/* 800fb6e8 */
/* upstream candidate. visible returns 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_ld_brief_800fb6e8(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = _DAT_800bce50 + 0x60;
  *(int *)(_DAT_800bce50 + 0x60) =
       (int)*(short *)(&DAT_80111688 + *(short *)(_DAT_800bce60 + 0x38c) * 2);
  iVar3 = func_0x8002c63c(iVar3);
  *(int *)(DAT_80112dc4 + 0x1c8) = *(int *)(DAT_80112dc4 + 0x1c8) + iVar3;
  uVar2 = func_0x80027410();
  iVar1 = DAT_80112dc4;
  iVar3 = _DAT_800bce60;
  iVar4 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(DAT_80112dc4 + 0x1d0) = uVar2;
  *(undefined4 *)(iVar1 + 0x1cc) = 0;
  *(undefined4 *)(iVar3 + 0x44) = 1;
  func_0x8002c82c(iVar4,1,uVar2,0x8009b904);
  return 1;
}



/* 800fb7a4 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool overlay_2_o2_ld_progress_800fb7a4(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int local_10 [2];
  
  func_0x8002ca2c(local_10);
  iVar2 = DAT_80112dc4;
  iVar3 = *(int *)(DAT_80112dc4 + 0x1d0);
  *(int *)(DAT_80112dc4 + 0x1d0) = local_10[0];
  iVar1 = _DAT_800bce60;
  *(int *)(iVar2 + 0x1cc) = *(int *)(iVar2 + 0x1cc) + (local_10[0] - iVar3);
  return *(int *)(iVar1 + 0x44) == 0;
}



/* 800fb7f4 */
/* upstream candidate. visible returns 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_ld_brief_unpack_800fb7f4(void)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  
  iVar2 = func_0x80027338(*(undefined4 *)(_DAT_800bce50 + 0x60));
  iVar1 = DAT_80112dc4;
  *(int *)(DAT_80112dc4 + 0x20) = iVar2;
  *(undefined4 *)(iVar1 + 0x1c0) = *(undefined4 *)(iVar2 + 8);
  puVar3 = *(undefined4 **)(iVar1 + 0x20);
  DAT_80112dc8 = *puVar3;
  overlay_2_o2_upload_pack_800ecda8(puVar3[7]);
  overlay_2_o2_upload_pack_800ecda8(*(undefined4 *)(*(int *)(DAT_80112dc4 + 0x20) + 0x20));
  if ((&DAT_8010e675)
      [(*(short *)(_DAT_800bce60 + 0x38c) * 4 + (uint)*(byte *)(_DAT_800bce60 + 0x956)) * 2] == '\0'
     ) {
    uVar4 = *(undefined4 *)(*(int *)(DAT_80112dc4 + 0x20) + 0x10);
  }
  else {
    if ((&DAT_8010e675)
        [(*(short *)(_DAT_800bce60 + 0x38c) * 4 + (uint)*(byte *)(_DAT_800bce60 + 0x956)) * 2] !=
        '\x01') goto LAB_800fb8ec;
    uVar4 = *(undefined4 *)(*(int *)(DAT_80112dc4 + 0x20) + 0x14);
  }
  puVar3 = (undefined4 *)func_0x80027338(uVar4);
  overlay_2_o2_upload_tim_800ecf88(*puVar3);
LAB_800fb8ec:
  func_0x80027538(*(undefined4 *)(*(int *)(DAT_80112dc4 + 0x20) + 0x1c));
  uVar4 = func_0x80027338(*(undefined4 *)(*(int *)(DAT_80112dc4 + 0x20) + 4));
  *(undefined4 *)(DAT_80112dc4 + 0x120) = uVar4;
  return 1;
}



/* 800fb7fc */
/* unresolved. visible returns 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_entry_800fb7fc(void)

{
  int iVar1;
  int in_v0;
  int iVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  
  iVar2 = func_0x80027338(*(undefined4 *)(in_v0 + 0x60));
  iVar1 = DAT_80112dc4;
  *(int *)(DAT_80112dc4 + 0x20) = iVar2;
  *(undefined4 *)(iVar1 + 0x1c0) = *(undefined4 *)(iVar2 + 8);
  puVar3 = *(undefined4 **)(iVar1 + 0x20);
  DAT_80112dc8 = *puVar3;
  overlay_2_o2_upload_pack_800ecda8(puVar3[7]);
  overlay_2_o2_upload_pack_800ecda8(*(undefined4 *)(*(int *)(DAT_80112dc4 + 0x20) + 0x20));
  if ((&DAT_8010e675)
      [(*(short *)(_DAT_800bce60 + 0x38c) * 4 + (uint)*(byte *)(_DAT_800bce60 + 0x956)) * 2] == '\0'
     ) {
    uVar4 = *(undefined4 *)(*(int *)(DAT_80112dc4 + 0x20) + 0x10);
  }
  else {
    if ((&DAT_8010e675)
        [(*(short *)(_DAT_800bce60 + 0x38c) * 4 + (uint)*(byte *)(_DAT_800bce60 + 0x956)) * 2] !=
        '\x01') goto LAB_800fb8ec;
    uVar4 = *(undefined4 *)(*(int *)(DAT_80112dc4 + 0x20) + 0x14);
  }
  puVar3 = (undefined4 *)func_0x80027338(uVar4);
  overlay_2_o2_upload_tim_800ecf88(*puVar3);
LAB_800fb8ec:
  func_0x80027538(*(undefined4 *)(*(int *)(DAT_80112dc4 + 0x20) + 0x1c));
  uVar4 = func_0x80027338(*(undefined4 *)(*(int *)(DAT_80112dc4 + 0x20) + 4));
  *(undefined4 *)(DAT_80112dc4 + 0x120) = uVar4;
  return 1;
}



/* 800fb948 */
/* upstream candidate. visible returns 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_ld_hangar_800fb948(void)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(_DAT_800bce50 + 0x60) = 0x72;
  uVar1 = func_0x8002c63c(iVar2,1);
  uVar1 = func_0x80027410(uVar1);
  iVar2 = _DAT_800bce50 + 0x60;
  *(undefined4 *)(DAT_80112dc4 + 0x1d0) = uVar1;
  *(undefined4 *)(_DAT_800bce60 + 0x44) = 1;
  func_0x8002c82c(iVar2,1,uVar1,0x8009b904);
  return 1;
}



/* 800fb9c4 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool overlay_2_o2_ld_hangar_wait_800fb9c4(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int local_10 [2];
  
  func_0x8002ca2c(local_10);
  iVar3 = DAT_80112dc4;
  iVar4 = *(int *)(DAT_80112dc4 + 0x1d0);
  *(int *)(DAT_80112dc4 + 0x1d0) = local_10[0];
  iVar2 = _DAT_800bce60;
  *(int *)(iVar3 + 0x1cc) = *(int *)(iVar3 + 0x1cc) + (local_10[0] - iVar4);
  bVar1 = *(int *)(iVar2 + 0x44) == 0;
  if (bVar1) {
    func_0x8002dda8(*(undefined4 *)(iVar3 + 0x130));
  }
  return bVar1;
}



/* 800fba30 */
/* upstream candidate. visible returns 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_ld_hangar_unpack_800fba30(void)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = func_0x80027338(*(undefined4 *)(_DAT_800bce50 + 0x60));
  *(int *)(DAT_80112dc4 + 0x18) = iVar2;
  func_0x8002d96c(*(undefined4 *)(iVar2 + 0x20));
  overlay_2_o2_upload_pack_800ecda8(*(undefined4 *)(*(int *)(DAT_80112dc4 + 0x18) + 0x1c));
  func_0x80027538(*(undefined4 *)(*(int *)(DAT_80112dc4 + 0x18) + 0x1c));
  *(undefined4 *)(DAT_80112dc4 + 0xac) = *(undefined4 *)(*(int *)(DAT_80112dc4 + 0x18) + 0x14);
  uVar3 = func_0x80027410(0x80);
  *(undefined4 *)(DAT_80112dc4 + 0x154) = uVar3;
  uVar3 = func_0x80027410(0x10);
  piVar1 = (int *)(DAT_80112dc4 + 0x18);
  *(undefined4 *)(DAT_80112dc4 + 0x1bc) = uVar3;
  overlay_2_o2_dir_entries_800ecd4c(*piVar1 + 0x10);
  uVar3 = func_0x80027338(*(undefined4 *)(*(int *)(DAT_80112dc4 + 0x18) + 0xc));
  piVar1 = (int *)(DAT_80112dc4 + 0x18);
  *(undefined4 *)(DAT_80112dc4 + 0x158) = uVar3;
  uVar3 = func_0x80027338(*(undefined4 *)(*piVar1 + 8));
  *(undefined4 *)(DAT_80112dc4 + 0x15c) = uVar3;
  overlay_2_o2_set_scripts_800de908(uVar3,0x1b,0);
  overlay_2_o2_cards_setup_800e38dc(*(int *)(DAT_80112dc4 + 0x18),*(undefined4 *)(*(int *)(DAT_80112dc4 + 0x18) + 4));
  overlay_2_o2_hangar_alloc_80101ee4();
  return 1;
}



/* 800fba38 */
/* unresolved. visible returns 1 */


undefined4 overlay_2_entry_800fba38(void)

{
  int *piVar1;
  int in_v0;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = func_0x80027338(*(undefined4 *)(in_v0 + 0x60));
  *(int *)(DAT_80112dc4 + 0x18) = iVar2;
  func_0x8002d96c(*(undefined4 *)(iVar2 + 0x20));
  overlay_2_o2_upload_pack_800ecda8(*(undefined4 *)(*(int *)(DAT_80112dc4 + 0x18) + 0x1c));
  func_0x80027538(*(undefined4 *)(*(int *)(DAT_80112dc4 + 0x18) + 0x1c));
  *(undefined4 *)(DAT_80112dc4 + 0xac) = *(undefined4 *)(*(int *)(DAT_80112dc4 + 0x18) + 0x14);
  uVar3 = func_0x80027410(0x80);
  *(undefined4 *)(DAT_80112dc4 + 0x154) = uVar3;
  uVar3 = func_0x80027410(0x10);
  piVar1 = (int *)(DAT_80112dc4 + 0x18);
  *(undefined4 *)(DAT_80112dc4 + 0x1bc) = uVar3;
  overlay_2_o2_dir_entries_800ecd4c(*piVar1 + 0x10);
  uVar3 = func_0x80027338(*(undefined4 *)(*(int *)(DAT_80112dc4 + 0x18) + 0xc));
  piVar1 = (int *)(DAT_80112dc4 + 0x18);
  *(undefined4 *)(DAT_80112dc4 + 0x158) = uVar3;
  uVar3 = func_0x80027338(*(undefined4 *)(*piVar1 + 8));
  *(undefined4 *)(DAT_80112dc4 + 0x15c) = uVar3;
  overlay_2_o2_set_scripts_800de908(uVar3,0x1b,0);
  overlay_2_o2_cards_setup_800e38dc(*(int *)(DAT_80112dc4 + 0x18),*(undefined4 *)(*(int *)(DAT_80112dc4 + 0x18) + 4));
  overlay_2_o2_hangar_alloc_80101ee4();
  return 1;
}



/* 800fbb74 */
/* upstream candidate. visible returns 0, 2 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_ld_done_800fbb74(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_fade_state_800dee84(1);
  if (iVar1 != 2) {
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) {
      return 0;
    }
    if ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) != 0) {
      return 0;
    }
  }
  overlay_2_o2_group_set_800dedf0(2,0);
  return 2;
}



/* 800fbbe0 */
/* upstream candidate. visible returns 2 / body: FUN_800dee08(1,1,0,10); return 2; */


undefined4 overlay_2_o2_ld_fade_800fbbe0(void)

{
  overlay_2_o2_fade_set_800dee08(1,1,0,10);
  return 2;
}



/* 800fbc0c */
/* upstream candidate. Purpose unresolved */


undefined4 overlay_2_o2_loader_fade_ready_800fbc0c(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = overlay_2_o2_fade_state_800dee84(1);
  uVar2 = 3;
  if (iVar1 != 2) {
    uVar2 = 0;
  }
  return uVar2;
}



/* 800fbc40 */
/* upstream candidate. visible returns 0 / body: return 0; */


undefined4 overlay_2_o2_loader_idle_800fbc40(void)

{
  return 0;
}



/* 800fbc48 */
/* upstream candidate. visible returns 0x4000000 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_phase2_800fbc48(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  *(undefined *)(DAT_80112dc4 + 0x7c) = 0;
  *(undefined *)(DAT_80112dc4 + 0x7d) = 0;
  *(undefined4 *)(DAT_80112dc4 + 0x274) =
       *(undefined4 *)(DAT_80112dc4 + *(int *)(_DAT_800bce60 + 4) * 4 + 0x278);
  uVar2 = func_0x80027338(&LAB_8010ed18);
  overlay_2_o2_set_scripts_800de908(uVar2,8,2);
  overlay_2_o2_group_set_800dedf0(2,0);
  overlay_2_o2_fade_set_800dee08(1,1,0,0x78);
  if (*(char *)(_DAT_800bce60 + 0x957) == '\x01') {
    overlay_2_o2_group_set_800dedf0(2,0x40);
    iVar1 = _DAT_800bce60;
    *(undefined4 *)(DAT_80112dc4 + 0x50) = 0x78;
    iVar3 = iVar1 + *(short *)(iVar1 + 0x38c) * 4;
    *(int *)(iVar3 + 0xf3c) = *(int *)(iVar3 + 0xf3c) + (int)*(short *)(iVar1 + 0x958);
    *(int *)(iVar1 + 0x1034) = *(int *)(iVar1 + 0x1034) + (int)*(short *)(iVar1 + 0x958);
  }
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 1) != 0) {
    overlay_2_o2_group_set_800dedf0(2,0x80);
    *(undefined4 *)(DAT_80112dc4 + 0x50) = 0x78;
  }
  return 0x4000000;
}



/* 800fbd74 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_result_screen_800fbd74(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  uint *puVar5;
  
  uVar4 = 0x4000000;
  if (((*(uint *)(_DAT_800bce60 + 0x96c) & 8) == 0) &&
     ((*(char *)(_DAT_800bce60 + 0x957) != '\0' ||
      (uVar4 = 0x4000000, (*(uint *)(_DAT_800bce60 + 0x96c) & 1) != 0)))) {
    uVar4 = *(undefined4 *)(DAT_80112dc4 + *(int *)(_DAT_800bce60 + 4) * 4);
    *(undefined4 *)(DAT_80112dc4 + 8) = uVar4;
    func_0x800a8680(uVar4,0x10);
    iVar3 = DAT_80112dc4;
    iVar2 = _DAT_800bce60;
    **(uint **)(DAT_80112dc4 + 8) =
         **(uint **)(DAT_80112dc4 + 8) & 0xff000000 | **(uint **)(_DAT_800bce60 + 8) & 0xffffff;
    puVar5 = *(uint **)(iVar2 + 8);
    *puVar5 = *puVar5 & 0xff000000 | *(int *)(iVar3 + 8) + 0x3cU & 0xffffff;
    *(undefined4 *)(iVar3 + 0x274) = *(undefined4 *)(iVar3 + *(int *)(iVar2 + 4) * 4 + 0x278);
    overlay_2_o2_text_frame_800f3db4(*(undefined4 *)(iVar3 + 8));
    overlay_2_o2_text_font_800f35b8(7);
    overlay_2_o2_text_semi_800f33f8(0xffffffff);
    overlay_2_o2_text_fold_800f34c8(1,1,1);
    overlay_2_o2_text_frame_mode_800f34b0(1);
    overlay_2_o2_text_rgb_800f33d0(0x18,0xb8,0xd0);
    if (*(char *)(_DAT_800bce60 + 0x957) == '\x01') {
      overlay_2_o2_text_at_800f33a8(0xca,0x9b);
      overlay_2_o2_text_printf_800f4ae0(s_L_CONNECTION_LOST_800cd676 + 2);
    }
    if ((*(uint *)(_DAT_800bce60 + 0x96c) & 1) != 0) {
      overlay_2_o2_text_at_800f33a8(0xe9,0x91);
      overlay_2_o2_text_printf_800f4ae0(s_REBOOT_800cd688);
    }
    if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) ||
       (uVar4 = 0x4000000, (*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) != 0)) {
      if (*(int *)(DAT_80112dc4 + 0x50) < 1) {
        uVar4 = 0x4000000;
      }
      else {
        puVar1 = (undefined4 *)(DAT_80112dc4 + 0x274);
        *(int *)(DAT_80112dc4 + 0x50) = *(int *)(DAT_80112dc4 + 0x50) + -1;
        uVar4 = overlay_2_o2_screens_frame_800e2494(*puVar1);
        *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar4;
        uVar4 = 0;
      }
    }
  }
  return uVar4;
}



/* 800fbd7c */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_entry_800fbd7c(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int in_v1;
  uint *puVar5;
  
  uVar4 = 0x4000000;
  if (((*(uint *)(in_v1 + 0x96c) & 8) == 0) &&
     ((*(char *)(in_v1 + 0x957) != '\0' || (uVar4 = 0x4000000, (*(uint *)(in_v1 + 0x96c) & 1) != 0))
     )) {
    uVar4 = *(undefined4 *)(DAT_80112dc4 + *(int *)(_DAT_800bce60 + 4) * 4);
    *(undefined4 *)(DAT_80112dc4 + 8) = uVar4;
    func_0x800a8680(uVar4,0x10);
    iVar3 = DAT_80112dc4;
    iVar2 = _DAT_800bce60;
                    /* Probable PsyQ macro: addPrim(). */
    **(uint **)(DAT_80112dc4 + 8) =
         **(uint **)(DAT_80112dc4 + 8) & 0xff000000 | **(uint **)(_DAT_800bce60 + 8) & 0xffffff;
    puVar5 = *(uint **)(iVar2 + 8);
    *puVar5 = *puVar5 & 0xff000000 | *(int *)(iVar3 + 8) + 0x3cU & 0xffffff;
    *(undefined4 *)(iVar3 + 0x274) = *(undefined4 *)(iVar3 + *(int *)(iVar2 + 4) * 4 + 0x278);
    overlay_2_o2_text_frame_800f3db4(*(undefined4 *)(iVar3 + 8));
    overlay_2_o2_text_font_800f35b8(7);
    overlay_2_o2_text_semi_800f33f8(0xffffffff);
    overlay_2_o2_text_fold_800f34c8(1,1,1);
    overlay_2_o2_text_frame_mode_800f34b0(1);
    overlay_2_o2_text_rgb_800f33d0(0x18,0xb8,0xd0);
    if (*(char *)(_DAT_800bce60 + 0x957) == '\x01') {
      overlay_2_o2_text_at_800f33a8(0xca,0x9b);
      overlay_2_o2_text_printf_800f4ae0(s_L_CONNECTION_LOST_800cd676 + 2);
    }
    if ((*(uint *)(_DAT_800bce60 + 0x96c) & 1) != 0) {
      overlay_2_o2_text_at_800f33a8(0xe9,0x91);
      overlay_2_o2_text_printf_800f4ae0(s_REBOOT_800cd688);
    }
    if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) ||
       (uVar4 = 0x4000000, (*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) != 0)) {
      if (*(int *)(DAT_80112dc4 + 0x50) < 1) {
        uVar4 = 0x4000000;
      }
      else {
        puVar1 = (undefined4 *)(DAT_80112dc4 + 0x274);
        *(int *)(DAT_80112dc4 + 0x50) = *(int *)(DAT_80112dc4 + 0x50) + -1;
        uVar4 = overlay_2_o2_screens_frame_800e2494(*puVar1);
        *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar4;
        uVar4 = 0;
      }
    }
  }
  return uVar4;
}



/* 800fbf70 */
/* upstream candidate. visible returns 0x4000000, 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_phase4_800fbf70(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  
  iVar1 = _DAT_800bce60;
  *(undefined4 *)(DAT_80112dc4 + 0x274) =
       *(undefined4 *)(DAT_80112dc4 + *(int *)(_DAT_800bce60 + 4) * 4 + 0x278);
  *(undefined *)(iVar1 + 0x957) = 0;
  iVar2 = DAT_80112dc4;
  iVar1 = _DAT_800bce60;
  uVar5 = *(uint *)(_DAT_800bce60 + 0x96c);
  *(uint *)(_DAT_800bce60 + 0x96c) = uVar5 & 0xfffffffe;
  if (*(short *)(iVar2 + 0x1c6) == 0) {
    if (((uVar5 & 8) == 0) && (*(char *)(iVar1 + 0x95f) != '\x01')) {
      if (*(char *)(iVar1 + 0x95e) != '\0') {
        return 0x4000000;
      }
      if (*(short *)(iVar1 + 0x38c) != 0x3b) {
        iVar3 = (*(code *)(&PTR_FUN_80111730)[*(byte *)(iVar2 + 0x7d)])();
        uVar4 = *(undefined4 *)(DAT_80112dc4 + *(int *)(_DAT_800bce60 + 4) * 4);
        *(undefined4 *)(DAT_80112dc4 + 8) = uVar4;
        func_0x800a8680(uVar4,0x10);
        iVar2 = DAT_80112dc4;
        iVar1 = _DAT_800bce60;
                    /* Probable PsyQ macro: addPrim(). */
        **(uint **)(DAT_80112dc4 + 8) =
             **(uint **)(DAT_80112dc4 + 8) & 0xff000000 | **(uint **)(_DAT_800bce60 + 8) & 0xffffff;
        **(uint **)(iVar1 + 8) =
             **(uint **)(iVar1 + 8) & 0xff000000 | *(int *)(iVar2 + 8) + 0x3cU & 0xffffff;
        uVar4 = overlay_2_o2_loading_progress_800fb330(*(undefined4 *)(iVar2 + 0x274));
        *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar4;
        uVar4 = overlay_2_o2_screens_frame_800e2494();
        iVar1 = DAT_80112dc4;
        *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar4;
        if (iVar3 != 0) {
          if (iVar3 == 1) {
            *(char *)(iVar1 + 0x7d) = *(char *)(iVar1 + 0x7d) + '\x01';
            return 0;
          }
          if (iVar3 == 2) {
            *(undefined2 *)(iVar1 + 0x88) = 0;
            *(undefined2 *)(iVar1 + 0x8a) = 0;
            *(undefined2 *)(iVar1 + 0x1c6) = 1;
            return 0x4000000;
          }
        }
        return 0;
      }
    }
  }
  else {
    *(undefined2 *)(iVar2 + 0x88) = 0;
    *(undefined2 *)(iVar2 + 0x8a) = 0;
  }
  return 0x4000000;
}


