/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800fc148 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_panel_scene_alloc_800fc148(void)

{
  short *psVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = DAT_80112dc4;
  *(undefined2 *)(DAT_80112dc4 + 0xd8) = 0x3f0;
  *(undefined2 *)(iVar6 + 0xda) = 0xf8;
  *(undefined2 *)(iVar6 + 0xdc) = 0x10;
  *(undefined2 *)(iVar6 + 0xde) = 8;
  uVar3 = func_0x80027410(0x100);
  psVar1 = (short *)(DAT_80112dc4 + 0xde);
  iVar6 = 0;
  *(undefined4 *)(DAT_80112dc4 + 0xd0) = uVar3;
  uVar3 = func_0x80027410((int)*psVar1 << 5);
  *(undefined4 *)(DAT_80112dc4 + 0xd4) = uVar3;
  do {
    uVar3 = func_0x80027410(0x100);
    iVar5 = iVar6 * 4;
    *(undefined4 *)(_DAT_800bce54 + iVar5 + 0x18) = uVar3;
    uVar3 = func_0x80027410(0x4800);
    iVar6 = iVar6 + 1;
    *(undefined4 *)(_DAT_800bce54 + iVar5 + 0x20) = uVar3;
    iVar2 = _DAT_800bce60;
    iVar5 = _DAT_800bce54;
  } while (iVar6 < 2);
  iVar6 = 0;
  *(undefined4 *)(_DAT_800bce54 + 0x10) =
       *(undefined4 *)(_DAT_800bce54 + *(int *)(_DAT_800bce60 + 4) * 4 + 0x18);
  *(undefined4 *)(iVar5 + 0x14) = *(undefined4 *)(iVar5 + *(int *)(iVar2 + 4) * 4 + 0x20);
  _DAT_800bce5c = func_0x80027410(0x100);
  _DAT_800bce4c = _DAT_800bce5c + 0x80;
  do {
    puVar4 = (undefined4 *)func_0x80027410(0x58);
    iVar5 = iVar6 * 4;
    iVar6 = iVar6 + 1;
    *(undefined4 **)(iVar5 + _DAT_800bce5c) = puVar4;
    *puVar4 = 0;
  } while (iVar6 < 2);
  iVar6 = 2;
  do {
    puVar4 = (undefined4 *)func_0x80027410(0x5c);
    iVar5 = iVar6 * 4;
    iVar6 = iVar6 + 1;
    *(undefined4 **)(iVar5 + _DAT_800bce5c) = puVar4;
    *puVar4 = 0;
  } while (iVar6 < 0x20);
  iVar6 = 0;
  do {
    iVar5 = iVar6 * 4;
    *(undefined *)(*(int *)(iVar5 + _DAT_800bce5c) + 5) = 0;
    iVar6 = iVar6 + 1;
    *(undefined2 *)(*(int *)(iVar5 + _DAT_800bce5c) + 6) = 0;
  } while (iVar6 < 0x20);
  iVar6 = 0;
  do {
    puVar4 = (undefined4 *)func_0x80027410(0x94);
    iVar5 = iVar6 * 4;
    iVar6 = iVar6 + 1;
    *(undefined4 **)(iVar5 + _DAT_800bce4c) = puVar4;
    *puVar4 = 0;
  } while (iVar6 < 0x20);
  uVar3 = func_0x80027410(4);
  iVar6 = 0;
  *(undefined4 *)(_DAT_800bce54 + 0x250) = uVar3;
  do {
    uVar3 = func_0x80027410(0x1c);
    iVar5 = iVar6 * 4;
    iVar6 = iVar6 + 1;
    *(undefined4 *)(iVar5 + *(int *)(_DAT_800bce54 + 0x250)) = uVar3;
  } while (iVar6 < 0x40);
  return;
}



/* 800fc37c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_panel_lighting_800fc37c(void)

{
  int iVar1;
  int iVar2;
  undefined2 local_48;
  undefined2 local_46;
  undefined2 local_44;
  undefined2 local_40;
  undefined2 local_3e;
  undefined2 local_3c;
  undefined auStack_38 [32];
  
  iVar1 = _DAT_800bce54;
  local_44 = 0x1000;
  local_48 = 0;
  local_46 = 0;
  iVar2 = _DAT_800bce54 + 0x6c;
  *(undefined2 *)(_DAT_800bce54 + 0x8c) = 0x800;
  *(undefined2 *)(iVar1 + 0x92) = 0x800;
  *(undefined2 *)(iVar1 + 0x98) = 0x800;
  *(undefined2 *)(iVar1 + 0x8e) = 0;
  *(undefined2 *)(iVar1 + 0x94) = 0;
  *(undefined2 *)(iVar1 + 0x9a) = 0;
  *(undefined2 *)(iVar1 + 0x90) = 0;
  *(undefined2 *)(iVar1 + 0x96) = 0;
  *(undefined2 *)(iVar1 + 0x9c) = 0;
  *(undefined2 *)(iVar1 + 0x6c) = 0;
  *(undefined2 *)(iVar1 + 0x6e) = 0;
  *(undefined2 *)(iVar1 + 0x70) = 0;
  *(undefined2 *)(iVar1 + 0x72) = 0;
  *(undefined2 *)(iVar1 + 0x74) = 0;
  *(undefined2 *)(iVar1 + 0x76) = 0;
  *(undefined2 *)(iVar1 + 0x78) = 0;
  *(undefined2 *)(iVar1 + 0x7a) = 0;
  *(undefined2 *)(iVar1 + 0x7c) = 0;
  *(undefined4 *)(iVar1 + 0xac) = 0x54;
  *(undefined4 *)(iVar1 + 0xb0) = 0x54;
  *(undefined4 *)(iVar1 + 0xb4) = 0x54;
  local_40 = 0;
  local_3e = 0;
  local_3c = 0;
  func_0x800a7718(&local_40,auStack_38);
  func_0x800a6e78(auStack_38,&local_48,iVar2);
  local_40 = 0;
  local_3e = 0;
  local_3c = 0;
  func_0x800a7718(&local_40,auStack_38);
  func_0x800a6e78(auStack_38,&local_48,iVar1 + 0x72);
  return;
}



/* 800fc488 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_panel_camera_init_800fc488(void)

{
  int iVar1;
  undefined auStack_10 [8];
  
  func_0x800add18(auStack_10,0,8);
  iVar1 = _DAT_800bce54;
  *(int *)(_DAT_800bce54 + 0x28) = _DAT_800bce54 + 0xb8;
  func_0x80077880(*(undefined4 *)(iVar1 + 0x28),200,8000,28000,auStack_10);
  overlay_2_o2_panel_lighting_800fc37c();
  iVar1 = _DAT_800bce54;
  *(undefined4 *)(*(int *)(_DAT_800bce54 + 0x28) + 4) = 0;
  *(undefined4 *)(*(int *)(iVar1 + 0x28) + 8) = 0xffe00000;
  *(undefined4 *)(*(int *)(iVar1 + 0x28) + 0xc) = 0;
  *(undefined2 *)(*(int *)(iVar1 + 0x28) + 0x14) = 0xf000;
  *(undefined2 *)(*(int *)(iVar1 + 0x28) + 0x16) = 0;
  *(undefined2 *)(*(int *)(iVar1 + 0x28) + 0x18) = 0;
  *(undefined4 *)(iVar1 + 0x48) = 0;
  *(undefined4 *)(iVar1 + 0x44) = 0;
  *(undefined4 *)(iVar1 + 0x40) = 0;
  *(undefined4 *)(iVar1 + 0x68) = 0;
  *(undefined4 *)(iVar1 + 100) = 0;
  *(undefined4 *)(iVar1 + 0x60) = 0;
  func_0x80030778(*(int *)(iVar1 + 0x28) + 0x14,iVar1 + 0x2c);
  func_0x800a7448(_DAT_800bce54 + 0x2c,_DAT_800bce54 + 0x4c);
  overlay_2_o2_aircraft_light_half_80102120(_DAT_800bce54 + 0x4c);
  func_0x800a7118(0,0);
  func_0x800a7138((int)*(short *)(*(int *)(_DAT_800bce54 + 0x28) + 0x24));
  return;
}



/* 800fc5a8 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_panel_decoder_init_800fc5a8(void)

{
  func_0x800ac898(0);
  func_0x800acb34(overlay_2_o2_panel_strip_done_800fcb44);
  func_0x800ad2a8(DAT_80112e18 + 0x50);
  *(undefined *)(DAT_80112e18 + 4) = 0;
  *(undefined *)(DAT_80112e18 + 3) = 1;
  return;
}



/* 800fc600 */
/* upstream candidate. loop */


void overlay_2_o2_panel_video_setup_800fc600(int *param_1)

{
  int *piVar1;
  undefined *puVar2;
  undefined2 uVar3;
  int *piVar4;
  undefined *puVar5;
  int iVar6;
  
  puVar5 = DAT_80112e18;
  *(int *)(DAT_80112e18 + 0x11058) = param_1[1];
  *(int *)(puVar5 + 0x1105c) = param_1[2];
  *(int *)(puVar5 + 0x11060) = param_1[3];
  iVar6 = 0;
  *(int *)(puVar5 + 8) = param_1[4];
  *(int *)(puVar5 + 0xc) = param_1[5];
  piVar4 = param_1;
  do {
    piVar1 = piVar4 + 6;
    piVar4 = piVar4 + 1;
    iVar6 = iVar6 + 1;
    *(int *)(puVar5 + 0x10) = *piVar1;
    puVar5 = puVar5 + 4;
  } while (iVar6 < 10);
  DAT_80112e18[5] = *(undefined *)param_1;
  puVar5 = DAT_80112e18;
  *(undefined2 *)(DAT_80112e18 + 0x38) = *(undefined2 *)(param_1 + 0x10);
  *(undefined2 *)(puVar5 + 0x3a) = *(undefined2 *)((int)param_1 + 0x42);
  *(undefined2 *)(puVar5 + 0x40) = *(undefined2 *)(param_1 + 0x11);
  uVar3 = *(undefined2 *)((int)param_1 + 0x46);
  *(undefined2 *)(puVar5 + 0x3c) = 0;
  *(undefined2 *)(puVar5 + 0x3e) = 0;
  *(undefined2 *)(puVar5 + 0x44) = 0;
  *(undefined2 *)(puVar5 + 0x46) = 0;
  *(undefined2 *)(puVar5 + 0x42) = uVar3;
  *(undefined2 *)(puVar5 + 0x48) = *(undefined2 *)(param_1 + 0x10);
  *(undefined2 *)(puVar5 + 0x4a) = *(undefined2 *)((int)param_1 + 0x42);
  uVar3 = 0x18;
  if (*param_1 == 0) {
    uVar3 = 0x10;
  }
  *(undefined2 *)(puVar5 + 0x4c) = uVar3;
  puVar5 = DAT_80112e18;
  DAT_80112e18[1] = 0;
  *puVar5 = 0;
  puVar2 = DAT_80112e18;
  *(undefined2 *)(puVar5 + 0x4e) = 0;
  *(undefined2 *)(puVar2 + 0x11052) = 0;
  *(undefined2 *)(puVar2 + 0x11050) = 0;
  *(undefined2 *)(puVar2 + 0x11056) = 0;
  puVar2[2] = 0;
  DAT_80112e18[3] = 0;
  DAT_80112e18[4] = 0;
  puVar5 = DAT_80112e18;
  *(undefined4 *)(DAT_80112e18 + 0x11064) = 0;
  *(undefined4 *)(puVar5 + 0x11068) = 300;
  return;
}



/* 800fc750 */
/* upstream candidate. body: *(undefined *)(DAT_80112e18 + 4) = 1; return; */


void overlay_2_o2_panel_ready_800fc750(void)

{
  *(undefined *)(DAT_80112e18 + 4) = 1;
  return;
}



/* 800fc764 */
/* upstream candidate. loop */


int overlay_2_o2_panel_video_open_800fc764(undefined4 param_1,undefined4 param_2,int param_3,int param_4,int param_5,
                int param_6,undefined2 param_7,undefined2 param_8,undefined2 param_9,
                undefined2 param_10)

{
  uint uVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  undefined4 local_50;
  undefined4 local_4c;
  uint local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38 [10];
  undefined2 local_10;
  undefined2 local_e;
  undefined2 local_c;
  undefined2 local_a;
  
  local_44 = param_3 + 0x1106c;
  local_48 = param_4 + 3U & 0xfffffffc;
  local_40 = local_44 + local_48;
  iVar3 = 0;
  puVar2 = &local_50;
  uVar1 = param_5 + 3U & 0xfffffffc;
  local_3c = local_40 + uVar1;
  iVar4 = local_3c + uVar1;
  do {
    puVar2[6] = iVar4;
    iVar4 = iVar4 + (param_6 + 3U & 0xfffffffc);
    iVar3 = iVar3 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar3 < 10);
  local_10 = param_7;
  local_e = param_8;
  local_c = param_9;
  local_a = param_10;
  DAT_80112e18 = param_3;
  local_50 = param_2;
  local_4c = param_1;
  overlay_2_o2_panel_video_setup_800fc600(&local_50);
  overlay_2_o2_panel_decoder_init_800fc5a8();
  func_0x8002c6a8(0,0);
  return iVar4;
}



/* 800fc854 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_panel_video_request_800fc854(void)

{
  func_0x8002c928(*(undefined4 *)(DAT_80112e18 + 0x11058),*(undefined4 *)(DAT_80112e18 + 0x11060),
                  *(undefined4 *)(DAT_80112e18 + 0x1105c),0x1000,overlay_2_o2_panel_ready_800fc750);
  return;
}



/* 800fc89c */
/* upstream candidate. loop / visible returns 1 */


undefined4 overlay_2_o2_panel_first_frame_800fc89c(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int local_18;
  
  if (param_1 == 0) {
    local_18 = 0x78;
    do {
      iVar3 = overlay_2_o2_panel_vlc_next_800fcc7c(DAT_80112e18);
      if (iVar3 != 0) {
        return 1;
      }
      func_0x8002c4dc();
      func_0x800a2098(0);
      local_18 = local_18 + -1;
    } while (-1 < local_18);
    *(undefined *)(DAT_80112e18 + 4) = 1;
    uVar2 = 1;
  }
  else {
    iVar1 = overlay_2_o2_panel_vlc_next_800fcc7c(DAT_80112e18);
    iVar3 = DAT_80112e18;
    uVar2 = 1;
    if (iVar1 == 0) {
      iVar1 = *(int *)(DAT_80112e18 + 0x11068) + -1;
      *(int *)(DAT_80112e18 + 0x11068) = iVar1;
      if (iVar1 < 0) {
        *(undefined *)(iVar3 + 4) = 1;
      }
      uVar2 = 0;
    }
  }
  return uVar2;
}



/* 800fc970 */
/* upstream candidate. Purpose unresolved */


undefined4 overlay_2_o2_panel_video_decode_800fc970(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = 1;
  if (DAT_80112e18[4] == 0) {
    iVar2 = overlay_2_o2_panel_vlc_next_800fcc7c();
    if (iVar2 == 0) {
      if (*(int *)(DAT_80112e18 + 0x11068) < 1) {
        DAT_80112e18[4] = 1;
      }
      else {
        *(int *)(DAT_80112e18 + 0x11068) = *(int *)(DAT_80112e18 + 0x11068) + -1;
      }
    }
    else {
      DAT_80112e18[3] = 0;
      func_0x800ac9f0(*(undefined4 *)(DAT_80112e18 + (uint)*DAT_80112e18 * 4 + 8),
                      DAT_80112e18[5] | 2);
      func_0x800aca6c(*(undefined4 *)(DAT_80112e18 + (uint)DAT_80112e18[1] * 4 + 0x10),
                      (int)*(short *)(DAT_80112e18 + 0x11056));
      overlay_2_o2_panel_strip_wait_800fca70(DAT_80112e18,param_1);
      *(undefined4 *)(DAT_80112e18 + 0x11068) = 300;
    }
    uVar1 = 0;
  }
  return uVar1;
}



/* 800fca70 */
/* upstream candidate. loop */


char overlay_2_o2_panel_strip_wait_800fca70(int param_1,int param_2)

{
  bool bVar1;
  char cVar2;
  int local_8;
  
  local_8 = 0x40000;
  if (param_2 == 0) {
    cVar2 = *(char *)(param_1 + 3);
    while (cVar2 == '\0') {
      local_8 = local_8 + -1;
      if ((local_8 < 1) || (*(char *)(DAT_80112e18 + 4) != '\0')) {
        *(undefined *)(param_1 + 3) = 1;
        bVar1 = *(char *)(param_1 + 2) == '\0';
        *(bool *)(param_1 + 2) = bVar1;
        *(undefined2 *)(param_1 + 0x48) = *(undefined2 *)(param_1 + (uint)bVar1 * 8 + 0x38);
        *(undefined2 *)(param_1 + 0x4a) =
             *(undefined2 *)(param_1 + (uint)*(byte *)(param_1 + 2) * 8 + 0x3a);
      }
      cVar2 = *(char *)(param_1 + 3);
    }
  }
  else {
    cVar2 = *(char *)(param_1 + 3);
  }
  return cVar2;
}



/* 800fcb44 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_panel_strip_done_800fcb44(void)

{
  byte *pbVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  
  func_0x800a8440(DAT_80112e18 + 0x48,
                  *(undefined4 *)(DAT_80112e18 + (uint)*(byte *)(DAT_80112e18 + 1) * 4 + 0x10));
  if (*(byte *)(DAT_80112e18 + 1) < 9) {
    *(byte *)(DAT_80112e18 + 1) = *(byte *)(DAT_80112e18 + 1) + 1;
  }
  else {
    *(undefined *)(DAT_80112e18 + 1) = 0;
  }
  iVar2 = DAT_80112e18;
  sVar4 = *(short *)(DAT_80112e18 + 0x48) + *(short *)(DAT_80112e18 + 0x4c);
  pbVar1 = (byte *)(DAT_80112e18 + 2);
  *(short *)(DAT_80112e18 + 0x48) = sVar4;
  iVar3 = iVar2 + (uint)*pbVar1 * 8;
  if ((int)sVar4 < (int)*(short *)(iVar3 + 0x38) + (int)*(short *)(iVar3 + 0x3c)) {
    func_0x800aca6c(*(undefined4 *)(iVar2 + (uint)*(byte *)(iVar2 + 1) * 4 + 0x10),
                    (int)*(short *)(iVar2 + 0x11056));
  }
  else {
    *(undefined *)(iVar2 + 3) = 1;
    *(byte *)(DAT_80112e18 + 2) = *(byte *)(DAT_80112e18 + 2) ^ 1;
    iVar2 = DAT_80112e18;
    iVar3 = DAT_80112e18 + (uint)*(byte *)(DAT_80112e18 + 2) * 8;
    *(undefined2 *)(DAT_80112e18 + 0x48) =
         *(undefined2 *)(DAT_80112e18 + (uint)*(byte *)(DAT_80112e18 + 2) * 8 + 0x38);
    *(undefined2 *)(iVar2 + 0x4a) = *(undefined2 *)(iVar3 + 0x3a);
  }
  return;
}



/* 800fcc7c */
/* upstream candidate. visible returns 0, 1 */


undefined4 overlay_2_o2_panel_vlc_next_800fcc7c(byte *param_1)

{
  int iVar1;
  int iVar2;
  short sVar3;
  undefined4 local_20 [2];
  
  if (*(int *)(DAT_80112dc4 + 0x118) == 1) {
    iVar1 = func_0x8002b9ec(local_20,&DAT_80112e14);
    iVar2 = DAT_80112e14;
    if (iVar1 != 0) {
      return 0;
    }
    *(undefined4 *)(DAT_80112dc4 + 0x118) = 0;
    if (*(short *)(iVar2 + 6) == 0) {
      param_1[4] = 1;
    }
    iVar2 = DAT_80112e14;
    *(undefined2 *)(param_1 + 0x11054) = *(undefined2 *)(DAT_80112e14 + 6);
    sVar3 = *(short *)(iVar2 + 10);
    if ((int)*(short *)(param_1 + 0x11052) != (int)sVar3) {
      *(short *)(param_1 + 0x11052) = sVar3;
      *(short *)(param_1 + 0x11056) = (short)((int)sVar3 * (int)*(short *)(param_1 + 0x4c) >> 1);
      *(short *)(param_1 + 0x4e) = sVar3;
      *(short *)(param_1 + 0x46) = sVar3;
      *(short *)(param_1 + 0x3e) = sVar3;
    }
    sVar3 = *(short *)(DAT_80112e14 + 8);
    if ((int)*(short *)(param_1 + 0x11050) != (int)sVar3) {
      *(short *)(param_1 + 0x11050) = sVar3;
      if (param_1[5] != 0) {
        sVar3 = (short)(sVar3 * 3 >> 1);
      }
      *(short *)(param_1 + 0x44) = sVar3;
      *(short *)(param_1 + 0x3c) = sVar3;
    }
    *param_1 = *param_1 ^ 1;
    iVar2 = func_0x800ad398(local_20[0]);
    if (iVar2 < 0) {
      iVar2 = iVar2 + 3;
    }
    func_0x800acf28((iVar2 >> 2) + 1);
    iVar1 = func_0x800acf58(local_20[0],*(undefined4 *)(param_1 + (uint)*param_1 * 4 + 8),
                            param_1 + 0x50);
    iVar2 = DAT_80112e14;
    if (iVar1 != 1) {
      *(undefined4 *)(DAT_80112dc4 + 0x118) = 1;
LAB_800fce18:
      func_0x8002bbe0(iVar2);
      return 1;
    }
  }
  else {
    if (*(int *)(DAT_80112dc4 + 0x118) != 0) {
      return 1;
    }
    iVar1 = func_0x800acf58(0,0,param_1 + 0x50);
    iVar2 = DAT_80112e14;
    if (iVar1 != 1) {
      *(undefined4 *)(DAT_80112dc4 + 0x118) = 1;
      goto LAB_800fce18;
    }
  }
  return 0;
}



/* 800fce40 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_panel_movie_begin_800fce40(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  
  iVar1 = _DAT_800bce48;
  *_DAT_800bce60 = *_DAT_800bce60 | 0x10000000;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  _DAT_800bd044 = (undefined4 *)func_0x80027410(0x44);
  uVar3 = func_0x80027410(0x400);
  _DAT_800bd044[1] = uVar3;
  uVar3 = func_0x80027410(0x400);
  puVar2 = _DAT_800bd044;
  _DAT_800bd044[2] = uVar3;
  iVar1 = DAT_80112dc4;
  *puVar2 = 0;
  *(undefined2 *)(puVar2 + 9) = 0x340;
  *(undefined2 *)((int)puVar2 + 0x26) = 0x100;
  *(undefined2 *)(puVar2 + 10) = 0x340;
  *(undefined2 *)((int)puVar2 + 0x2a) = 0x180;
  *(undefined2 *)(puVar2 + 0xb) = 0xc0;
  *(undefined2 *)((int)puVar2 + 0x2e) = 0x80;
  *(undefined2 *)(puVar2 + 0xc) = 0;
  *(undefined2 *)((int)puVar2 + 0x32) = 0;
  if (*(int *)(iVar1 + 300) != 0) {
    puVar2[0xd] = *(int *)(iVar1 + 300);
  }
  puVar2 = _DAT_800bd044;
  _DAT_800bd044[0xe] = 0;
  puVar2[0xf] = 0;
  puVar2[0x10] = 0x78;
  local_20 = 0x340;
  local_1e = 0x100;
  local_1c = 0xc0;
  local_1a = 0x80;
  func_0x800a8318(&local_20,0,0,0);
  local_20 = 0x340;
  local_1e = 0x180;
  func_0x800a8318(&local_20,0,0,0);
  iVar1 = DAT_80112dc4;
  *(undefined4 *)(DAT_80112dc4 + 0x114) = 0x8000;
  *(undefined4 *)(iVar1 + 0x118) = 1;
  return;
}



/* 800fcf80 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_panel_movie_end_800fcf80(void)

{
  undefined4 uVar1;
  undefined2 local_10;
  undefined2 local_e;
  undefined2 local_c;
  undefined2 local_a;
  
  *_DAT_800bce60 = *_DAT_800bce60 & 0xefffffff;
  local_e = 0x100;
  local_c = 0xc0;
  local_10 = 0x340;
  local_a = 0x80;
  func_0x800a8318(&local_10,0,0,0);
  local_10 = 0x340;
  local_e = 0x180;
  func_0x800a8318(&local_10,0,0,0);
  uVar1 = DAT_80112e18;
  *(undefined4 *)(DAT_80112dc4 + 0x128) = 1;
  func_0x80027538(uVar1);
  return;
}



/* 800fd028 */
/* upstream candidate. switch dispatch / visible returns 0, 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_panel_movie_tick_800fd028(uint param_1)

{
  undefined2 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined2 uStack_18;
  undefined2 uStack_16;
  undefined2 uStack_14;
  undefined2 uStack_12;
  
  switch(*_DAT_800bd044) {
  case 0:
    uVar2 = func_0x80027478(0);
    if (_DAT_800bd044[0xe] == 0) {
      uVar3 = 0x1000;
    }
    else {
      uVar3 = 0x1800;
    }
    overlay_2_o2_panel_video_open_800fc764(_DAT_800bd044[0xd],_DAT_800bd044[0xe],uVar2,0x12300,0xc404,uVar3,
                 (int)*(short *)(_DAT_800bd044 + 9) + (int)*(short *)(_DAT_800bd044 + 0xc),
                 (int)*(short *)((int)_DAT_800bd044 + 0x26) +
                 (int)*(short *)((int)_DAT_800bd044 + 0x32),
                 (int)*(short *)(_DAT_800bd044 + 10) + (int)*(short *)(_DAT_800bd044 + 0xc),
                 (int)*(short *)((int)_DAT_800bd044 + 0x2a) +
                 (int)*(short *)((int)_DAT_800bd044 + 0x32));
    overlay_2_o2_panel_video_request_800fc854();
    *_DAT_800bd044 = 1;
    break;
  case 1:
    if ((*(int *)(_DAT_800bce60 + 4) == 0) && (iVar4 = overlay_2_o2_panel_first_frame_800fc89c(1), iVar4 != 0)) {
      *_DAT_800bd044 = 2;
      func_0x80056b1c();
      *(undefined *)(_DAT_800bce48 + 0x28) = 0;
      *(undefined *)(_DAT_800bce48 + 0x29) = *(undefined *)(_DAT_800bd044 + 0xe);
      iVar4 = _DAT_800bce48;
      puVar1 = (undefined2 *)(_DAT_800bce48 + 0xc);
      *(undefined2 *)(_DAT_800bce48 + 0x20) = *(undefined2 *)(_DAT_800bce48 + 8);
      *(undefined2 *)(iVar4 + 0x22) = *puVar1;
      *(undefined *)(iVar4 + 0x44) = 1;
      *(undefined *)(_DAT_800bce48 + 0x45) = 0;
      *(undefined *)(_DAT_800bce48 + 0x46) = 0;
      *(undefined *)(_DAT_800bce48 + 0x47) = 0;
    }
    if (*(char *)(DAT_80112e18 + 4) != '\x01') {
      return 0;
    }
    func_0x80056e8c();
LAB_800fd350:
    *_DAT_800bd044 = 3;
    break;
  case 2:
    if ((*(uint *)(_DAT_800bce60 + 300) & param_1) != 0) {
      *(undefined *)(DAT_80112e18 + 4) = 1;
    }
    if (*(char *)(DAT_80112e18 + 4) == '\x01') {
      func_0x80056e8c();
      *_DAT_800bd044 = 3;
    }
    if (*(int *)(DAT_80112e18 + 0x11064) == 0) {
      iVar4 = overlay_2_o2_panel_video_decode_800fc970(1);
      if (iVar4 != 0) {
        *(undefined4 *)(DAT_80112e18 + 0x11064) = 1;
      }
    }
    else if (*(char *)(DAT_80112e18 + 3) == '\x01') {
      overlay_2_o2_panel_strip_wait_800fca70(DAT_80112e18,0);
      func_0x80056e8c();
      iVar4 = func_0x80056b1c();
      uStack_18 = *(undefined2 *)(_DAT_800bd044 + iVar4 + 9);
      uStack_16 = *(undefined2 *)((int)_DAT_800bd044 + iVar4 * 4 + 0x26);
      uStack_12 = *(undefined2 *)((int)_DAT_800bd044 + 0x2e);
      if (_DAT_800bd044[0xe] == 0) {
        uStack_14 = *(undefined2 *)(_DAT_800bd044 + 0xb);
      }
      else {
        uStack_14 = (undefined2)(*(short *)(_DAT_800bd044 + 0xb) * 3 >> 1);
      }
      func_0x800a8318(&uStack_18,0,0,0);
      goto LAB_800fd350;
    }
    func_0x80056b1c();
    *(undefined *)(_DAT_800bce48 + 0x28) = 0;
    *(undefined *)(_DAT_800bce48 + 0x29) = *(undefined *)(_DAT_800bd044 + 0xe);
    iVar4 = _DAT_800bce48;
    puVar1 = (undefined2 *)(_DAT_800bce48 + 0xc);
    *(undefined2 *)(_DAT_800bce48 + 0x20) = *(undefined2 *)(_DAT_800bce48 + 8);
    *(undefined2 *)(iVar4 + 0x22) = *puVar1;
    *(undefined *)(iVar4 + 0x44) = 1;
    *(undefined *)(_DAT_800bce48 + 0x45) = 0;
    *(undefined *)(_DAT_800bce48 + 0x46) = 0;
    *(undefined *)(_DAT_800bce48 + 0x47) = 0;
    break;
  case 3:
    *_DAT_800bd044 = 4;
    break;
  case 4:
    return 1;
  }
  return 0;
}



/* 800fd030 */
/* unresolved. switch dispatch / visible returns 0, 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_entry_800fd030(uint param_1)

{
  undefined2 *puVar1;
  undefined4 *in_v0;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 local_12;
  
  switch(*in_v0) {
  case 0:
    uVar2 = func_0x80027478(0);
    if (_DAT_800bd044[0xe] == 0) {
      uVar3 = 0x1000;
    }
    else {
      uVar3 = 0x1800;
    }
    overlay_2_o2_panel_video_open_800fc764(_DAT_800bd044[0xd],_DAT_800bd044[0xe],uVar2,0x12300,0xc404,uVar3,
                 (int)*(short *)(_DAT_800bd044 + 9) + (int)*(short *)(_DAT_800bd044 + 0xc),
                 (int)*(short *)((int)_DAT_800bd044 + 0x26) +
                 (int)*(short *)((int)_DAT_800bd044 + 0x32),
                 (int)*(short *)(_DAT_800bd044 + 10) + (int)*(short *)(_DAT_800bd044 + 0xc),
                 (int)*(short *)((int)_DAT_800bd044 + 0x2a) +
                 (int)*(short *)((int)_DAT_800bd044 + 0x32));
    overlay_2_o2_panel_video_request_800fc854();
    *_DAT_800bd044 = 1;
    break;
  case 1:
    if ((*(int *)(_DAT_800bce60 + 4) == 0) && (iVar4 = overlay_2_o2_panel_first_frame_800fc89c(1), iVar4 != 0)) {
      *_DAT_800bd044 = 2;
      func_0x80056b1c();
      *(undefined *)(_DAT_800bce48 + 0x28) = 0;
      *(undefined *)(_DAT_800bce48 + 0x29) = *(undefined *)(_DAT_800bd044 + 0xe);
      iVar4 = _DAT_800bce48;
      puVar1 = (undefined2 *)(_DAT_800bce48 + 0xc);
      *(undefined2 *)(_DAT_800bce48 + 0x20) = *(undefined2 *)(_DAT_800bce48 + 8);
      *(undefined2 *)(iVar4 + 0x22) = *puVar1;
      *(undefined *)(iVar4 + 0x44) = 1;
      *(undefined *)(_DAT_800bce48 + 0x45) = 0;
      *(undefined *)(_DAT_800bce48 + 0x46) = 0;
      *(undefined *)(_DAT_800bce48 + 0x47) = 0;
    }
    if (*(char *)(DAT_80112e18 + 4) != '\x01') {
      return 0;
    }
    func_0x80056e8c();
LAB_800fd350:
    *_DAT_800bd044 = 3;
    break;
  case 2:
    if ((*(uint *)(_DAT_800bce60 + 300) & param_1) != 0) {
      *(undefined *)(DAT_80112e18 + 4) = 1;
    }
    if (*(char *)(DAT_80112e18 + 4) == '\x01') {
      func_0x80056e8c();
      *_DAT_800bd044 = 3;
    }
    if (*(int *)(DAT_80112e18 + 0x11064) == 0) {
      iVar4 = overlay_2_o2_panel_video_decode_800fc970(1);
      if (iVar4 != 0) {
        *(undefined4 *)(DAT_80112e18 + 0x11064) = 1;
      }
    }
    else if (*(char *)(DAT_80112e18 + 3) == '\x01') {
      overlay_2_o2_panel_strip_wait_800fca70(DAT_80112e18,0);
      func_0x80056e8c();
      iVar4 = func_0x80056b1c();
      local_18 = *(undefined2 *)(_DAT_800bd044 + iVar4 + 9);
      local_16 = *(undefined2 *)((int)_DAT_800bd044 + iVar4 * 4 + 0x26);
      local_12 = *(undefined2 *)((int)_DAT_800bd044 + 0x2e);
      if (_DAT_800bd044[0xe] == 0) {
        local_14 = *(undefined2 *)(_DAT_800bd044 + 0xb);
      }
      else {
        local_14 = (undefined2)(*(short *)(_DAT_800bd044 + 0xb) * 3 >> 1);
      }
      func_0x800a8318(&local_18,0,0,0);
      goto LAB_800fd350;
    }
    func_0x80056b1c();
    *(undefined *)(_DAT_800bce48 + 0x28) = 0;
    *(undefined *)(_DAT_800bce48 + 0x29) = *(undefined *)(_DAT_800bd044 + 0xe);
    iVar4 = _DAT_800bce48;
    puVar1 = (undefined2 *)(_DAT_800bce48 + 0xc);
    *(undefined2 *)(_DAT_800bce48 + 0x20) = *(undefined2 *)(_DAT_800bce48 + 8);
    *(undefined2 *)(iVar4 + 0x22) = *puVar1;
    *(undefined *)(iVar4 + 0x44) = 1;
    *(undefined *)(_DAT_800bce48 + 0x45) = 0;
    *(undefined *)(_DAT_800bce48 + 0x46) = 0;
    *(undefined *)(_DAT_800bce48 + 0x47) = 0;
    break;
  case 3:
    *_DAT_800bd044 = 4;
    break;
  case 4:
    return 1;
  }
  return 0;
}



/* 800fd408 */
/* upstream candidate. Purpose unresolved */


undefined4 overlay_2_o2_panel_movie_dispatch_800fd408(void)

{
  undefined4 uVar1;
  int iVar2;
  
  if (*(int *)(DAT_80112dc4 + 0x114) == 0x4000) {
    overlay_2_o2_panel_movie_begin_800fce40();
    uVar1 = 0;
  }
  else if (*(int *)(DAT_80112dc4 + 0x114) == 0x10000) {
    overlay_2_o2_panel_movie_end_800fcf80();
    uVar1 = 1;
  }
  else {
    iVar2 = overlay_2_o2_panel_movie_tick_800fd028();
    uVar1 = 0;
    if (iVar2 != 0) {
      *(undefined4 *)(DAT_80112dc4 + 0x114) = 0x10000;
      uVar1 = 0;
    }
  }
  return uVar1;
}



/* 800fd48c */
/* upstream candidate. Purpose unresolved */


uint * overlay_2_o2_panel_movie_quad_800fd48c(uint *param_1,uint *param_2,short *param_3,char *param_4)

{
  char cVar1;
  char cVar2;
  char cVar3;
  
  *(undefined *)((int)param_1 + 3) = 9;
                    /* Probable PsyQ macro: setPolyFT4() */
  *(undefined *)((int)param_1 + 7) = 0x2c;
  *(undefined *)(param_1 + 1) = 0x80;
  *(undefined *)((int)param_1 + 5) = 0x80;
  *(undefined *)((int)param_1 + 6) = 0x80;
  *(short *)(param_1 + 2) = *param_3;
  *(short *)((int)param_1 + 10) = param_3[1];
  *(short *)(param_1 + 4) = *param_3 + param_3[2];
  *(short *)((int)param_1 + 0x12) = param_3[1];
  *(short *)(param_1 + 6) = *param_3;
  *(short *)((int)param_1 + 0x1a) = param_3[1] + param_3[3];
  *(short *)(param_1 + 8) = *param_3 + param_3[2];
  *(short *)((int)param_1 + 0x22) = param_3[1] + param_3[3];
  *(char *)(param_1 + 3) = *param_4;
  *(char *)((int)param_1 + 0xd) = param_4[2] + ('\x01' - *(char *)(DAT_80112e18 + 2)) * -0x80;
  *(char *)(param_1 + 5) = *param_4 + param_4[4];
  *(char *)((int)param_1 + 0x15) = param_4[2] + ('\x01' - *(char *)(DAT_80112e18 + 2)) * -0x80;
  *(char *)(param_1 + 7) = *param_4;
  *(char *)((int)param_1 + 0x1d) =
       param_4[6] + param_4[2] + ('\x01' - *(char *)(DAT_80112e18 + 2)) * -0x80;
  *(char *)(param_1 + 9) = *param_4 + param_4[4];
  cVar1 = param_4[2];
  cVar2 = param_4[6];
  cVar3 = *(char *)(DAT_80112e18 + 2);
  *(undefined2 *)((int)param_1 + 0x16) = 0x11d;
  *(char *)((int)param_1 + 0x25) = cVar2 + cVar1 + ('\x01' - cVar3) * -0x80;
                    /* Probable PsyQ macro: addPrim(). */
  *param_1 = *param_1 & 0xff000000 | *param_2 & 0xffffff;
  *param_2 = *param_2 & 0xff000000 | (uint)param_1 & 0xffffff;
  return param_1 + 10;
}



/* 800fd634 */
/* upstream candidate. visible returns 0x4000000 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_phase5_800fd634(void)

{
  *(undefined *)(DAT_80112dc4 + 0x7c) = 0;
  *(undefined *)(DAT_80112dc4 + 0x7d) = 0;
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x20) == 0) {
    if ((*(uint *)(_DAT_800bce60 + 0x96c) & 8) != 0) {
      *(undefined2 *)(DAT_80112dc4 + 0x1c6) = 3;
    }
  }
  else {
    *(undefined2 *)(_DAT_800bce60 + 0x38c) = 0x3b;
  }
  return 0x4000000;
}



/* 800fd698 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_phase6_800fd698(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  if ((*(short *)(DAT_80112dc4 + 0x1c6) == 0) || ((*(uint *)(_DAT_800bce60 + 0x96c) & 8) != 0)) {
    iVar3 = (*(code *)(&PTR_FUN_80111710)[*(byte *)(DAT_80112dc4 + 0x7d)])();
    iVar1 = DAT_80112dc4;
    if (iVar3 == 0) {
      uVar2 = 0;
    }
    else {
      uVar2 = 2;
      if (iVar3 == 1) {
        uVar2 = 0;
        *(char *)(DAT_80112dc4 + 0x7d) = *(char *)(DAT_80112dc4 + 0x7d) + '\x01';
      }
      else if (iVar3 == 2) {
        uVar2 = 0x4000000;
        *(undefined2 *)(DAT_80112dc4 + 0x88) = 0;
        *(undefined2 *)(iVar1 + 0x8a) = 0;
        *(undefined2 *)(iVar1 + 0x1c6) = 1;
      }
    }
  }
  else {
    uVar2 = 0x4000000;
  }
  return uVar2;
}



/* 800fd6a0 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_entry_800fd6a0(void)

{
  int iVar1;
  int in_v0;
  undefined4 uVar2;
  int iVar3;
  
  if ((*(short *)(in_v0 + 0x1c6) == 0) || ((*(uint *)(_DAT_800bce60 + 0x96c) & 8) != 0)) {
    iVar3 = (*(code *)(&PTR_FUN_80111710)[*(byte *)(DAT_80112dc4 + 0x7d)])();
    iVar1 = DAT_80112dc4;
    if (iVar3 == 0) {
      uVar2 = 0;
    }
    else {
      uVar2 = 2;
      if (iVar3 == 1) {
        uVar2 = 0;
        *(char *)(DAT_80112dc4 + 0x7d) = *(char *)(DAT_80112dc4 + 0x7d) + '\x01';
      }
      else if (iVar3 == 2) {
        uVar2 = 0x4000000;
        *(undefined2 *)(DAT_80112dc4 + 0x88) = 0;
        *(undefined2 *)(iVar1 + 0x8a) = 0;
        *(undefined2 *)(iVar1 + 0x1c6) = 1;
      }
    }
  }
  else {
    uVar2 = 0x4000000;
  }
  return uVar2;
}



/* 800fd770 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_cinematic_section_800fd770(int param_1,int param_2)

{
  overlay_2_o2_upload_tim_positioned_800ed000(*(undefined4 *)
                ((uint)*(byte *)(DAT_80112e1c + param_2 + param_1 * 4 + 6) * 4 +
                *(int *)(DAT_80112dc4 + 0x1d4)),0x3c0,0x154,0x180,6);
  return;
}



/* 800fd7d0 */
/* upstream candidate. loop */


void overlay_2_o2_cinematic_page_800fd7d0(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  do {
    iVar1 = iVar3 + *(int *)(DAT_80112dc0 + 0x5c);
    iVar3 = iVar3 + 1;
    *(undefined *)(iVar1 + 0x35) = 0;
  } while (iVar3 < 4);
  iVar1 = (int)*(short *)(DAT_80112e1c + 0x42);
  iVar3 = iVar1;
  if (iVar1 < 0) {
    iVar3 = iVar1 + 3;
  }
  iVar4 = 4;
  if (iVar3 >> 2 <= param_1) {
    iVar4 = (iVar1 + (iVar3 >> 2) * -4) * 0x10000 >> 0x10;
  }
  iVar3 = 0;
  if (0 < iVar4) {
    iVar1 = 0x154;
    do {
      overlay_2_o2_upload_tim_positioned_800ed000(*(undefined4 *)
                    ((uint)*(byte *)(DAT_80112e1c + iVar3 + param_1 * 4 + 6) * 4 +
                    *(int *)(DAT_80112dc4 + 0x1d4)),0x3c0,iVar1,0x180,6);
      iVar2 = iVar3 + *(int *)(DAT_80112dc0 + 0x5c);
      iVar3 = iVar3 + 1;
      *(undefined *)(iVar2 + 0x35) = 2;
      iVar1 = iVar1 + 0x12;
    } while (iVar3 < iVar4);
  }
  return;
}



/* 800fd8f4 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_cinematic_detail_800fd8f4(int param_1)

{
  overlay_2_o2_upload_tim_positioned_800ed000(*(undefined4 *)
                ((uint)*(byte *)(DAT_80112e1c + param_1 + (uint)*(byte *)(DAT_80112e1c + 5) * 4 + 6)
                 * 4 + *(int *)(DAT_80112dc4 + 0x1dc)),0x3c0,0x100,0x300,1);
  return;
}



/* 800fd958 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_cinematic_begin_800fd958(void)

{
  *DAT_80112e1c = 1;
  overlay_2_o2_cinematic_page_800fd7d0(DAT_80112e1c[5]);
  overlay_2_o2_cinematic_detail_800fd8f4(DAT_80112e1c[4]);
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x2f) = 1;
  return;
}



/* 800fd9cc */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_cinematic_navigation_800fd9cc(void)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  if (DAT_80112dd4 == 0) {
    iVar3 = *(short *)(DAT_80112e1c + 0x42) + -1;
    uVar4 = 0;
    if (iVar3 < 0) {
      iVar3 = *(short *)(DAT_80112e1c + 0x42) + 2;
    }
    if ((int)(uint)(byte)DAT_80112e1c[5] < iVar3 >> 2) {
      uVar4 = 2;
    }
    if ((byte)DAT_80112e1c[5] != 0) {
      uVar4 = uVar4 | 1;
    }
    overlay_2_o2_flag_800def94(0x31,uVar4);
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 0;
  }
  else {
    DAT_80112dd4 = DAT_80112dd4 + -1;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) {
    if ((byte)DAT_80112e1c[4] < 3) {
      if ((int)((uint)(byte)DAT_80112e1c[4] + (uint)(byte)DAT_80112e1c[5] * 4) <
          *(short *)(DAT_80112e1c + 0x42) + -1) {
        DAT_80112e1c[4] = DAT_80112e1c[4] + 1;
LAB_800fdb38:
        func_0x8002db4c(0x3d);
      }
    }
    else {
      iVar3 = *(short *)(DAT_80112e1c + 0x42) + -1;
      if (iVar3 < 0) {
        iVar3 = *(short *)(DAT_80112e1c + 0x42) + 2;
      }
      if ((int)(uint)(byte)DAT_80112e1c[5] < iVar3 >> 2) {
        DAT_80112e1c[4] = 0;
        DAT_80112e1c[5] = DAT_80112e1c[5] + '\x01';
        overlay_2_o2_cinematic_page_800fd7d0(DAT_80112e1c[5]);
        *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 2;
        DAT_80112dd4 = 0xc;
        goto LAB_800fdb38;
      }
    }
    overlay_2_o2_cinematic_detail_800fd8f4(DAT_80112e1c[4]);
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) == 0) goto LAB_800fdc20;
  if (DAT_80112e1c[4] == '\0') {
    if (DAT_80112e1c[5] != '\0') {
      DAT_80112e1c[4] = 3;
      DAT_80112e1c[5] = DAT_80112e1c[5] + -1;
      overlay_2_o2_cinematic_page_800fd7d0(DAT_80112e1c[5]);
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 1;
      DAT_80112dd4 = 0xc;
      goto LAB_800fdc00;
    }
  }
  else {
    DAT_80112e1c[4] = DAT_80112e1c[4] + -1;
LAB_800fdc00:
    func_0x8002db4c(0x3d);
  }
  overlay_2_o2_cinematic_detail_800fd8f4(DAT_80112e1c[4]);
LAB_800fdc20:
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 0x200) != 0) {
    iVar3 = *(short *)(DAT_80112e1c + 0x42) + -1;
    if (iVar3 < 0) {
      iVar3 = *(short *)(DAT_80112e1c + 0x42) + 2;
    }
    if ((int)(uint)(byte)DAT_80112e1c[5] < iVar3 >> 2) {
      DAT_80112e1c[5] = DAT_80112e1c[5] + 1;
      iVar3 = *(short *)(DAT_80112e1c + 0x42) + -1;
      if (iVar3 <= (int)((uint)(byte)DAT_80112e1c[4] + (uint)(byte)DAT_80112e1c[5] * 4)) {
        iVar2 = iVar3;
        if (iVar3 < 0) {
          iVar2 = *(short *)(DAT_80112e1c + 0x42) + 2;
        }
        DAT_80112e1c[4] = (char)iVar3 + (char)(iVar2 >> 2) * -4;
      }
      func_0x8002db4c(0x3d);
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 2;
      DAT_80112dd4 = 0xc;
    }
    overlay_2_o2_cinematic_page_800fd7d0(DAT_80112e1c[5]);
    overlay_2_o2_cinematic_detail_800fd8f4(DAT_80112e1c[4]);
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 0x100) != 0) {
    if (DAT_80112e1c[5] != '\0') {
      DAT_80112e1c[5] = DAT_80112e1c[5] + -1;
      func_0x8002db4c(0x3d);
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 1;
      DAT_80112dd4 = 0xc;
    }
    overlay_2_o2_cinematic_page_800fd7d0(DAT_80112e1c[5]);
    overlay_2_o2_cinematic_detail_800fd8f4(DAT_80112e1c[4]);
  }
  puVar1 = DAT_80112e1c;
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    *(undefined2 *)(DAT_80112e1c + 2) = 1;
    *puVar1 = 2;
    func_0x8002db4c(0x3c);
  }
  puVar1 = DAT_80112e1c;
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    *(undefined2 *)(DAT_80112e1c + 2) = 2;
    *puVar1 = 2;
    func_0x8002db4c(0x3b);
  }
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x34) = DAT_80112e1c[4];
  return;
}



/* 800fd9d4 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800fd9d4(void)

{
  undefined *puVar1;
  int in_v0;
  int iVar2;
  int in_v1;
  int iVar3;
  uint uVar4;
  
  if (in_v0 == 0) {
    iVar3 = *(short *)(DAT_80112e1c + 0x42) + -1;
    uVar4 = 0;
    if (iVar3 < 0) {
      iVar3 = *(short *)(DAT_80112e1c + 0x42) + 2;
    }
    if ((int)(uint)(byte)DAT_80112e1c[5] < iVar3 >> 2) {
      uVar4 = 2;
    }
    if ((byte)DAT_80112e1c[5] != 0) {
      uVar4 = uVar4 | 1;
    }
    overlay_2_o2_flag_800def94(0x31,uVar4);
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 0;
  }
  else {
    *(int *)(in_v1 + 0x2dd4) = in_v0 + -1;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) {
    if ((byte)DAT_80112e1c[4] < 3) {
      if ((int)((uint)(byte)DAT_80112e1c[4] + (uint)(byte)DAT_80112e1c[5] * 4) <
          *(short *)(DAT_80112e1c + 0x42) + -1) {
        DAT_80112e1c[4] = DAT_80112e1c[4] + 1;
LAB_800fdb38:
        func_0x8002db4c(0x3d);
      }
    }
    else {
      iVar3 = *(short *)(DAT_80112e1c + 0x42) + -1;
      if (iVar3 < 0) {
        iVar3 = *(short *)(DAT_80112e1c + 0x42) + 2;
      }
      if ((int)(uint)(byte)DAT_80112e1c[5] < iVar3 >> 2) {
        DAT_80112e1c[4] = 0;
        DAT_80112e1c[5] = DAT_80112e1c[5] + '\x01';
        overlay_2_o2_cinematic_page_800fd7d0(DAT_80112e1c[5]);
        *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 2;
        DAT_80112dd4 = 0xc;
        goto LAB_800fdb38;
      }
    }
    overlay_2_o2_cinematic_detail_800fd8f4(DAT_80112e1c[4]);
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) == 0) goto LAB_800fdc20;
  if (DAT_80112e1c[4] == '\0') {
    if (DAT_80112e1c[5] != '\0') {
      DAT_80112e1c[4] = 3;
      DAT_80112e1c[5] = DAT_80112e1c[5] + -1;
      overlay_2_o2_cinematic_page_800fd7d0(DAT_80112e1c[5]);
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 1;
      DAT_80112dd4 = 0xc;
      goto LAB_800fdc00;
    }
  }
  else {
    DAT_80112e1c[4] = DAT_80112e1c[4] + -1;
LAB_800fdc00:
    func_0x8002db4c(0x3d);
  }
  overlay_2_o2_cinematic_detail_800fd8f4(DAT_80112e1c[4]);
LAB_800fdc20:
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 0x200) != 0) {
    iVar3 = *(short *)(DAT_80112e1c + 0x42) + -1;
    if (iVar3 < 0) {
      iVar3 = *(short *)(DAT_80112e1c + 0x42) + 2;
    }
    if ((int)(uint)(byte)DAT_80112e1c[5] < iVar3 >> 2) {
      DAT_80112e1c[5] = DAT_80112e1c[5] + 1;
      iVar3 = *(short *)(DAT_80112e1c + 0x42) + -1;
      if (iVar3 <= (int)((uint)(byte)DAT_80112e1c[4] + (uint)(byte)DAT_80112e1c[5] * 4)) {
        iVar2 = iVar3;
        if (iVar3 < 0) {
          iVar2 = *(short *)(DAT_80112e1c + 0x42) + 2;
        }
        DAT_80112e1c[4] = (char)iVar3 + (char)(iVar2 >> 2) * -4;
      }
      func_0x8002db4c(0x3d);
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 2;
      DAT_80112dd4 = 0xc;
    }
    overlay_2_o2_cinematic_page_800fd7d0(DAT_80112e1c[5]);
    overlay_2_o2_cinematic_detail_800fd8f4(DAT_80112e1c[4]);
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 0x100) != 0) {
    if (DAT_80112e1c[5] != '\0') {
      DAT_80112e1c[5] = DAT_80112e1c[5] + -1;
      func_0x8002db4c(0x3d);
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 1;
      DAT_80112dd4 = 0xc;
    }
    overlay_2_o2_cinematic_page_800fd7d0(DAT_80112e1c[5]);
    overlay_2_o2_cinematic_detail_800fd8f4(DAT_80112e1c[4]);
  }
  puVar1 = DAT_80112e1c;
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    *(undefined2 *)(DAT_80112e1c + 2) = 1;
    *puVar1 = 2;
    func_0x8002db4c(0x3c);
  }
  puVar1 = DAT_80112e1c;
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    *(undefined2 *)(DAT_80112e1c + 2) = 2;
    *puVar1 = 2;
    func_0x8002db4c(0x3b);
  }
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x34) = DAT_80112e1c[4];
  return;
}



/* 800fde78 */
/* upstream candidate. loop */


void overlay_2_o2_cinematic_leave_800fde78(void)

{
  undefined *puVar1;
  int iVar2;
  
  if (*(short *)(DAT_80112e1c + 2) == 1) {
    *DAT_80112e1c = 3;
    overlay_2_o2_group_set_800dedf0(0,0x8000003);
    overlay_2_o2_cinematic_section_800fd770(DAT_80112e1c[5],DAT_80112e1c[4]);
  }
  if (*(short *)(DAT_80112e1c + 2) == 2) {
    DAT_80112e1c[1] = 2;
  }
  iVar2 = 0x31;
  do {
    puVar1 = (undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar2);
    iVar2 = iVar2 + 1;
    *puVar1 = 0;
  } while (iVar2 < 0x39);
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x2f) = 0;
  return;
}



/* 800fdf38 */
/* upstream candidate. body: *DAT_80112e1c = 4; *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x2f) = 1; return; */


void overlay_2_o2_cinematic_ready_800fdf38(void)

{
  *DAT_80112e1c = 4;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x2f) = 1;
  return;
}



/* 800fdf64 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_cinematic_difficulty_800fdf64(void)

{
  undefined *puVar1;
  
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x33) = 0;
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) && (*(int *)(_DAT_800bce60 + 0x394) < 2)) {
    *(int *)(_DAT_800bce60 + 0x394) = *(int *)(_DAT_800bce60 + 0x394) + 1;
    func_0x8002db4c(0x3d);
  }
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) && (0 < *(int *)(_DAT_800bce60 + 0x394))) {
    *(int *)(_DAT_800bce60 + 0x394) = *(int *)(_DAT_800bce60 + 0x394) + -1;
    func_0x8002db4c(0x3d);
  }
  puVar1 = DAT_80112e1c;
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x20) == 0)) {
    *(undefined2 *)(DAT_80112e1c + 2) = 1;
    *puVar1 = 5;
    func_0x8002db4c(0x3c);
  }
  puVar1 = DAT_80112e1c;
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x10) == 0)) {
    *(undefined2 *)(DAT_80112e1c + 2) = 2;
    *puVar1 = 5;
    func_0x8002db4c(0x3b);
  }
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x34) = *(undefined *)(_DAT_800bce60 + 0x394);
  return;
}



/* 800fdf6c */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800fdf6c(void)

{
  undefined *puVar1;
  int in_v0;
  
  *(undefined *)(*(int *)(in_v0 + 0x5c) + 0x33) = 0;
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) && (*(int *)(_DAT_800bce60 + 0x394) < 2)) {
    *(int *)(_DAT_800bce60 + 0x394) = *(int *)(_DAT_800bce60 + 0x394) + 1;
    func_0x8002db4c(0x3d);
  }
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) && (0 < *(int *)(_DAT_800bce60 + 0x394))) {
    *(int *)(_DAT_800bce60 + 0x394) = *(int *)(_DAT_800bce60 + 0x394) + -1;
    func_0x8002db4c(0x3d);
  }
  puVar1 = DAT_80112e1c;
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x20) == 0)) {
    *(undefined2 *)(DAT_80112e1c + 2) = 1;
    *puVar1 = 5;
    func_0x8002db4c(0x3c);
  }
  puVar1 = DAT_80112e1c;
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x10) == 0)) {
    *(undefined2 *)(DAT_80112e1c + 2) = 2;
    *puVar1 = 5;
    func_0x8002db4c(0x3b);
  }
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x34) = *(undefined *)(_DAT_800bce60 + 0x394);
  return;
}



/* 800fe0d4 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_cinematic_transition_800fe0d4(void)

{
  if (*(short *)(DAT_80112e1c + 2) == 1) {
    *DAT_80112e1c = *DAT_80112e1c + '\x01';
  }
  else if (*(short *)(DAT_80112e1c + 2) == 2) {
    overlay_2_o2_cinematic_page_800fd7d0(DAT_80112e1c[5]);
    overlay_2_o2_cinematic_detail_800fd8f4(DAT_80112e1c[4]);
    overlay_2_o2_group_set_800dedf0(0,0x4000003);
    *DAT_80112e1c = '\0';
  }
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x2f) = 0;
  return;
}



/* 800fe180 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_cinematic_play_begin_800fe180(void)

{
  char *pcVar1;
  
  pcVar1 = DAT_80112e1c;
  *(undefined4 *)(DAT_80112dc4 + 0x264) = 0;
  overlay_2_o2_transition_duration_800feef8(pcVar1[(uint)(byte)pcVar1[4] + (uint)(byte)pcVar1[5] * 4 + 6]);
  *DAT_80112e1c = *DAT_80112e1c + '\x01';
  return;
}



/* 800fe1e8 */
/* upstream candidate. switch dispatch */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_cinematic_play_tick_800fe1e8(void)

{
  undefined uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar2 = func_0x8002b504();
  uVar3 = (*(code *)(&PTR_FUN_80112790)[*(int *)(DAT_80112dc4 + 0x264)])();
  if ((uVar3 & 1) != 0) {
    *(int *)(DAT_80112dc4 + 0x264) = *(int *)(DAT_80112dc4 + 0x264) + 1;
  }
  if ((uVar3 & 2) != 0) {
    *(undefined *)(DAT_80112e1c + 1) = 1;
    return;
  }
  if ((uVar3 & 4) != 0) {
    *(undefined4 *)(DAT_80112dc4 + 0x264) = 1;
  }
  iVar4 = overlay_2_o2_transition_state_800feee0();
  if (iVar4 != 0) {
    overlay_2_o2_group_set_800dedf0(0,0xa000003);
  }
  switch(iVar4) {
  case 1:
    iVar2 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar1 = 4;
    goto LAB_800fe42c;
  case 2:
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3d) = 0;
    goto LAB_800fe3a8;
  case 3:
    iVar4 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar1 = 1;
    break;
  case 4:
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3d) = 2;
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) == 0) {
      return;
    }
    if ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) != 0) {
      return;
    }
    if (iVar2 == 4) {
      return;
    }
    if (iVar2 == -1) {
      return;
    }
    iVar2 = func_0x8002b46c();
    if (iVar2 != 0) {
      *(undefined *)(DAT_80112e1c + 1) = 2;
    }
    goto LAB_800fe408;
  case 5:
    iVar4 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar1 = 3;
    break;
  case 6:
    iVar2 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar1 = 5;
LAB_800fe42c:
    *(undefined *)(iVar2 + 0x3d) = uVar1;
    return;
  default:
    return;
  }
  *(undefined *)(iVar4 + 0x3d) = uVar1;
LAB_800fe3a8:
  if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) == 0) {
    return;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) != 0) {
    return;
  }
  if (iVar2 == 4) {
    return;
  }
  if (iVar2 == -1) {
    return;
  }
  iVar2 = func_0x8002b46c();
  if (iVar2 != 0) {
    *(undefined *)(DAT_80112e1c + 1) = 2;
  }
LAB_800fe408:
  func_0x8002db4c(0x3b);
  return;
}



/* 800fe444 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_cinematic_catalogue_800fe444(void)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar5 = _DAT_800bce60 + 0x95c;
  DAT_80112e1c = (undefined *)func_0x80027410(0x44);
  *DAT_80112e1c = 0;
  DAT_80112e1c[1] = 0;
  puVar1 = DAT_80112e1c;
  DAT_80112e1c[4] = 0;
  puVar2 = DAT_80112e1c;
  iVar4 = 0;
  *(undefined2 *)(puVar1 + 2) = 0;
  puVar2[5] = 0;
  *(undefined2 *)(DAT_80112e1c + 0x42) = 0;
  iVar3 = iVar5;
  do {
    if ((((*(char *)(iVar3 + 0x2c0) != '\0') || (*(char *)(iVar3 + 0x2fc) != '\0')) ||
        (*(char *)(iVar3 + 0x338) != '\0')) || (*(char *)(iVar3 + 0x374) != '\0')) {
      DAT_80112e1c[*(short *)(DAT_80112e1c + 0x42) + 6] = (char)iVar4;
      *(short *)(DAT_80112e1c + 0x42) = *(short *)(DAT_80112e1c + 0x42) + 1;
    }
    iVar4 = iVar4 + 1;
    iVar3 = iVar5 + iVar4;
  } while (iVar4 < 0x3c);
  overlay_2_o2_group_set_800dedf0(0,0x4000003);
  *(short *)(DAT_80112dc4 + 0x86) = *(short *)(DAT_80112dc4 + 0x86) + 1;
  return;
}



/* 800fe564 */
/* upstream candidate. body: *(short *)(DAT_80112dc4 + 0x86) = *(short *)(DAT_80112dc4 + 0x86) + 1; return; */


void overlay_2_o2_brief_advance_800fe564(void)

{
  *(short *)(DAT_80112dc4 + 0x86) = *(short *)(DAT_80112dc4 + 0x86) + 1;
  return;
}



/* 800fe584 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_cinematic_tick_800fe584(void)

{
  int iVar1;
  int iVar2;
  byte *pbVar3;
  undefined4 uVar4;
  
  (*(code *)(&PTR_FUN_80111758)[*DAT_80112e1c])();
  pbVar3 = DAT_80112e1c;
  iVar2 = DAT_80112dc4;
  iVar1 = _DAT_800bce60;
  if (DAT_80112e1c[1] == 1) {
    *(undefined2 *)(DAT_80112dc4 + 0x84) = 2;
    *(undefined2 *)(iVar2 + 0x86) = 0;
    *(ushort *)(iVar1 + 0x38c) = (ushort)pbVar3[(uint)pbVar3[4] + (uint)pbVar3[5] * 4 + 6];
    uVar4 = *(undefined4 *)(iVar2 + 0x28);
  }
  else {
    if (DAT_80112e1c[1] != 2) {
      return;
    }
    *(undefined *)(DAT_80112dc4 + 0x7c) = 0;
    *(undefined *)(DAT_80112dc4 + 0x7d) = 0;
    uVar4 = *(undefined4 *)(DAT_80112dc4 + 0x28);
  }
  func_0x80027538(uVar4);
  return;
}



/* 800fe668 */
/* upstream candidate. switch dispatch / visible returns param_2 */


int overlay_2_o2_aircraft_group_index_800fe668(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  
  uVar1 = overlay_2_o2_aircraft_group_800fe6e0();
  switch(uVar1) {
  case 0:
    param_2 = param_2 + -10;
    break;
  case 1:
    param_2 = param_2 + -1;
    break;
  case 2:
    param_2 = param_2 + -0x12;
    break;
  case 3:
    param_2 = param_2 + -0x1a;
    break;
  case 4:
    param_2 = param_2 + -0x1f;
  }
  return param_2;
}



/* 800fe6e0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_aircraft_group_800fe6e0(uint param_1,int param_2)

{
  undefined4 uVar1;
  
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
    if (0x3b < param_1) {
      param_1 = 0;
    }
    uVar1 = (&DAT_80111784)[param_1 * 3];
  }
  else {
    uVar1 = 1;
    if ((((9 < param_2) && (uVar1 = 0, 0x11 < param_2)) && (uVar1 = 2, 0x19 < param_2)) &&
       (uVar1 = 4, param_2 < 0x1f)) {
      uVar1 = 3;
    }
  }
  return uVar1;
}



/* 800fe764 */
/* upstream candidate. switch dispatch / loop / visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint overlay_2_o2_aircraft_count_800fe764(int param_1,undefined4 param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
    uVar3 = (uint)(byte)(&DAT_80111788)[param_1 * 0xc];
  }
  else {
    switch(param_2) {
    case 0:
      uVar1 = 10;
      uVar2 = 0x12;
      break;
    case 1:
      uVar1 = 1;
      uVar2 = 10;
      break;
    case 2:
      uVar1 = 0x12;
      uVar2 = 0x1a;
      break;
    case 3:
      uVar1 = 0x1a;
      uVar2 = 0x1f;
      break;
    case 4:
      uVar1 = 0x1f;
      uVar2 = 0x25;
      break;
    default:
      return 0;
    }
    uVar3 = 0;
    if (uVar1 < uVar2) {
      do {
        if (*(char *)(_DAT_800bce60 + uVar1 + 0x974) == '\x01') {
          uVar3 = uVar3 + 1;
        }
        uVar1 = uVar1 + 1;
      } while ((int)uVar1 < (int)uVar2);
      return uVar3;
    }
  }
  return uVar3;
}



/* 800fe864 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_mission_aircraft_group_index_800fe864(uint param_1,uint param_2)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
    if (0x3b < param_1) {
      param_1 = 0;
    }
    if (6 < param_2) {
      param_2 = 0;
    }
    uVar1 = overlay_2_o2_aircraft_group_index_800fe668(param_1,(&DAT_80111789)[param_2 + param_1 * 0xc]);
  }
  return uVar1;
}



/* 800fe86c */
/* unresolved. Purpose unresolved */


undefined4 overlay_2_entry_800fe86c(uint param_1,uint param_2)

{
  int in_v0;
  undefined4 uVar1;
  
  uVar1 = 0;
  if ((*(uint *)(in_v0 + 0x96c) & 0x10) == 0) {
    if (0x3b < param_1) {
      param_1 = 0;
    }
    if (6 < param_2) {
      param_2 = 0;
    }
    uVar1 = overlay_2_o2_aircraft_group_index_800fe668(param_1,(&DAT_80111789)[param_2 + param_1 * 0xc]);
  }
  return uVar1;
}



/* 800fe8d8 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint overlay_2_o2_aircraft_id_800fe8d8(int param_1,uint param_2)

{
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) != 0) {
    if (0x3f < param_2) {
      param_2 = 0;
    }
    return (int)*(short *)(DAT_80112dc4 + param_2 * 2 + 0x1e0);
  }
  if (6 < param_2) {
    param_2 = 0;
  }
  return (uint)(byte)(&DAT_80111789)[param_2 + param_1 * 0xc];
}



/* 800fe950 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_aircraft_unlock_mission_800fe950(uint param_1)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  
  if (0x3b < param_1) {
    param_1 = 0;
  }
  bVar1 = (&DAT_80111788)[param_1 * 0xc];
  iVar3 = 0;
  if (bVar1 != 0) {
    do {
      iVar2 = iVar3 + param_1 * 0xc;
      iVar3 = iVar3 + 1;
      *(undefined *)(_DAT_800bce60 + (uint)(byte)(&DAT_80111789)[iVar2] + 0x974) = 1;
    } while (iVar3 < (int)(uint)bVar1);
  }
  return;
}



/* 800fe9c0 */
/* upstream candidate. visible returns 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint overlay_2_o2_aircraft_variant_800fe9c0(int param_1,uint param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  
  if (0x24 < param_2) {
    param_2 = 0;
  }
  if (param_3 == 0) {
    return (uint)(byte)(&DAT_80111a54)[param_2 * 0xc];
  }
  if (param_1 == 0xd) {
    return 1;
  }
  uVar1 = (uint)(byte)(&DAT_80111a55)[param_2 * 0xc];
  if (param_1 == 0x2a) {
    return uVar1;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) == 0) {
    if ((((param_1 == 0xe) || (param_1 == 0x1c)) || (param_1 == 0x1d)) ||
       ((param_1 == 0x2b || (uVar2 = uVar1, param_1 == 0x2c)))) {
      uVar2 = uVar1 + 1;
    }
  }
  else {
    uVar2 = uVar1 + 1;
    if (((param_1 != 0x20) && (param_1 != 0x2f)) &&
       ((param_1 != 0x35 && ((param_1 != 0x37 && ((*(uint *)(DAT_80112dc4 + 0x26c) & 8) != 0)))))) {
      uVar2 = uVar1 + 2;
    }
  }
  return uVar2;
}



/* 800fead4 */
/* upstream candidate. loop / visible returns 0 */


uint overlay_2_o2_aircraft_default_variant_800fead4(int param_1,uint param_2,int param_3)

{
  undefined1 *puVar1;
  int iVar2;
  undefined1 *puVar3;
  uint uVar4;
  
  if (0x24 < param_2) {
    param_2 = 0;
  }
  iVar2 = param_2 * 0xc;
  puVar3 = &DAT_80111a54 + iVar2;
  if (param_3 == 0) {
    uVar4 = 0;
    puVar1 = puVar3;
    while (puVar1[4] != (&DAT_80111a56)[iVar2]) {
      uVar4 = uVar4 + 1;
      puVar1 = puVar3 + uVar4;
      if (3 < (int)uVar4) {
        return 0;
      }
    }
  }
  else {
    if (param_1 == 0xd) {
      return 0;
    }
    if ((((param_1 == 0xe) || (param_1 == 0x1c)) || (param_1 == 0x1d)) ||
       ((param_1 == 0x2b || (uVar4 = 0, param_1 == 0x2c)))) {
      return (uint)(byte)(&DAT_80111a55)[iVar2];
    }
    puVar1 = puVar3;
    while (puVar1[8] != (&DAT_80111a57)[iVar2]) {
      uVar4 = uVar4 + 1;
      puVar1 = puVar3 + uVar4;
      if (3 < (int)uVar4) {
        return 0;
      }
    }
  }
  return uVar4;
}



/* 800febb8 */
/* upstream candidate. Purpose unresolved */


uint overlay_2_o2_aircraft_label_800febb8(int param_1,uint param_2,int param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  if (0x24 < param_2) {
    param_2 = 0;
  }
  if (param_3 == 0) {
    if (3 < param_4) {
      param_4 = 0;
    }
    return (uint)(byte)(&DAT_80111a58)[param_4 + param_2 * 0xc];
  }
  if (param_1 == 0xd) {
    uVar2 = 8;
  }
  else {
    iVar3 = param_2 * 0xc;
    if (param_4 == (byte)(&DAT_80111a55)[iVar3] + 1) {
      uVar2 = 6;
    }
    else if (param_4 == (byte)(&DAT_80111a55)[iVar3]) {
      uVar2 = 7;
    }
    else {
      iVar1 = param_4 + iVar3;
      if (3 < param_4) {
        iVar1 = iVar3;
      }
      uVar2 = (uint)(byte)(&DAT_80111a5c)[iVar1];
    }
  }
  if (param_3 == 2) {
    uVar2 = uVar2 + 6;
  }
  return uVar2;
}



/* 800fec84 */
/* upstream candidate. switch dispatch / loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_aircraft_unlock_variants_800fec84(uint param_1)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  
  iVar4 = param_1 - 0xd;
  if (0x3b < param_1) {
    param_1 = 0;
    iVar4 = -0xd;
  }
  switch(iVar4) {
  case 0:
    *(undefined *)(_DAT_800bce60 + 0x9c2) = 1;
    break;
  case 1:
  case 0xf:
  case 0x10:
  case 0x1e:
  case 0x1f:
    *(undefined *)(_DAT_800bce60 + 0x9c1) = 1;
  }
  iVar5 = param_1 * 0xc;
  bVar1 = (&DAT_80111788)[iVar5];
  iVar8 = 0;
  iVar4 = iVar5;
  if (bVar1 != 0) {
    do {
      uVar7 = (uint)(byte)(&DAT_80111789)[iVar4];
      if (uVar7 - 1 < 0x24) {
        bVar2 = (&DAT_80111a54)[uVar7 * 0xc];
        iVar4 = 0;
        if (bVar2 != 0) {
          do {
            iVar3 = iVar4 + uVar7 * 0xc;
            iVar4 = iVar4 + 1;
            *(undefined *)(_DAT_800bce60 + (uint)(byte)(&DAT_80111a58)[iVar3] + 0x9b4) = 1;
          } while (iVar4 < (int)(uint)bVar2);
        }
        iVar3 = uVar7 * 0xc;
        bVar2 = (&DAT_80111a55)[iVar3];
        iVar6 = 0;
        iVar4 = iVar3;
        if (bVar2 != 0) {
          do {
            iVar6 = iVar6 + 1;
            *(undefined *)((uint)(byte)(&DAT_80111a5c)[iVar4] + _DAT_800bce60 + 0x9ba) = 1;
            iVar4 = iVar6 + iVar3;
          } while (iVar6 < (int)(uint)bVar2);
        }
      }
      iVar8 = iVar8 + 1;
      iVar4 = iVar8 + iVar5;
    } while (iVar8 < (int)(uint)bVar1);
  }
  return;
}



/* 800fedec */
/* upstream candidate. loop / visible returns 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_unlock_by_mission_800fedec(uint param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    iVar2 = 0;
    iVar1 = iVar3 * 4;
    do {
      if (((byte)(&DAT_80112228)[iVar1] == param_1) &&
         (*(char *)(_DAT_800bce60 + iVar3 + 0xd48) == '\0')) {
        *(undefined *)(_DAT_800bce60 + iVar3 + 0xd48) = 1;
      }
      iVar2 = iVar2 + 1;
      iVar1 = iVar2 + iVar3 * 4;
    } while (iVar2 < 4);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x3e);
  return 1;
}



/* 800fee68 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_unlock_by_id_800fee68(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    iVar2 = 0;
    iVar1 = iVar3 << 4;
    do {
      if ((*(short *)((int)&DAT_80112330 + iVar1) == param_1) &&
         (*(char *)(_DAT_800bce60 + iVar3 + 0xd48) == '\0')) {
        *(undefined *)(_DAT_800bce60 + iVar3 + 0xd48) = 1;
      }
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 2;
    } while (iVar2 < 8);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x3e);
  return;
}



/* 800feee0 */
/* upstream candidate. body: return *(undefined4 *)PTR_DAT_8011278c; */


undefined4 overlay_2_o2_transition_state_800feee0(void)

{
  return *(undefined4 *)PTR_DAT_8011278c;
}



/* 800feef8 */
/* upstream candidate. body: *(undefined4 *)(PTR_DAT_8011278c + 8) = param_1; return; */


void overlay_2_o2_transition_duration_800feef8(undefined4 param_1)

{
  *(undefined4 *)(PTR_DAT_8011278c + 8) = param_1;
  return;
}



/* 800fef08 */
/* upstream candidate. visible returns 1 */


undefined4 overlay_2_o2_transition_reset_800fef08(void)

{
  undefined *puVar1;
  
  puVar1 = PTR_DAT_8011278c;
  *(undefined4 *)(PTR_DAT_8011278c + 4) = 0;
  *(undefined4 *)puVar1 = 0;
  return 1;
}



/* 800fef24 */
/* upstream candidate. visible returns 0, 2, 1 */


undefined4 overlay_2_o2_transition_disc_800fef24(void)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = func_0x8002b504();
  if (iVar2 == 0) {
    *(undefined4 *)PTR_DAT_8011278c = 1;
    return 0;
  }
  cVar1 = (&DAT_80112750)[*(int *)(PTR_DAT_8011278c + 8)];
  if ((cVar1 == '\x03') || (iVar2 == 3)) {
    *(undefined4 *)PTR_DAT_8011278c = 0;
    return 2;
  }
  if ((iVar2 == 4) || (iVar2 == -1)) {
    if (cVar1 == '\x01') {
      uVar3 = 4;
      if (*(int *)(PTR_DAT_8011278c + 4) == 0) {
        uVar3 = 2;
      }
      *(undefined4 *)PTR_DAT_8011278c = uVar3;
    }
    if ((&DAT_80112750)[*(int *)(PTR_DAT_8011278c + 8)] == '\x02') {
      uVar3 = 5;
      if (*(int *)(PTR_DAT_8011278c + 4) == 0) {
        uVar3 = 3;
      }
      *(undefined4 *)PTR_DAT_8011278c = uVar3;
    }
  }
  else if (iVar2 == 1) {
    if (cVar1 == '\x01') {
LAB_800ff04c:
      *(undefined4 *)PTR_DAT_8011278c = 6;
      return 2;
    }
    if (*(int *)(PTR_DAT_8011278c + 4) == 0) {
      *(undefined4 *)PTR_DAT_8011278c = 3;
    }
    else {
      *(undefined4 *)PTR_DAT_8011278c = 5;
    }
  }
  else {
    if (iVar2 != 2) {
      return 0;
    }
    if (cVar1 == '\x02') goto LAB_800ff04c;
    if (*(int *)(PTR_DAT_8011278c + 4) == 0) {
      *(undefined4 *)PTR_DAT_8011278c = 2;
    }
    else {
      *(undefined4 *)PTR_DAT_8011278c = 4;
    }
  }
  func_0x8002b428();
  return 1;
}



/* 800ff098 */
/* upstream candidate. body: int iVar1; iVar1 = func_0x8002b528(); return iVar1 == 3; */


bool overlay_2_o2_hangar_drive_open_800ff098(void)

{
  int iVar1;
  
  iVar1 = func_0x8002b528();
  return iVar1 == 3;
}



/* 800ff0bc */
/* upstream candidate. Purpose unresolved */


undefined4 overlay_2_o2_hangar_drive_close_800ff0bc(void)

{
  undefined *puVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = func_0x8002b528();
  puVar1 = PTR_DAT_8011278c;
  uVar3 = 0;
  if (iVar2 == 1) {
    uVar3 = 4;
    *(undefined4 *)PTR_DAT_8011278c = 1;
    *(undefined4 *)(puVar1 + 4) = 1;
  }
  return uVar3;
}



/* 800ff100 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800ff100(uint *param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = *(undefined4 *)(DAT_80112da8 + *(int *)(_DAT_800bce60 + 4) * 4);
  *(undefined4 *)(DAT_80112da8 + 8) = uVar2;
  func_0x800a8680(uVar2,0x100);
  iVar1 = DAT_80112da8;
  **(uint **)(DAT_80112da8 + 8) = **(uint **)(DAT_80112da8 + 8) & 0xff000000 | *param_1 & 0xffffff;
  *param_1 = *param_1 & 0xff000000 | *(int *)(iVar1 + 8) + 0x3fcU & 0xffffff;
  return;
}



/* 800ff108 */
/* unresolved. Purpose unresolved */


void overlay_2_entry_800ff108(uint *param_1)

{
  int iVar1;
  int in_v0;
  undefined4 uVar2;
  
  uVar2 = *(undefined4 *)(DAT_80112da8 + *(int *)(in_v0 + 4) * 4);
  *(undefined4 *)(DAT_80112da8 + 8) = uVar2;
  func_0x800a8680(uVar2,0x100);
  iVar1 = DAT_80112da8;
  **(uint **)(DAT_80112da8 + 8) = **(uint **)(DAT_80112da8 + 8) & 0xff000000 | *param_1 & 0xffffff;
  *param_1 = *param_1 & 0xff000000 | *(int *)(iVar1 + 8) + 0x3fcU & 0xffffff;
  return;
}



/* 800ff19c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_hangar_effect1_set_800ff19c(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = DAT_80112da8;
  *(int *)(DAT_80112da8 + 0x14) = param_1;
  *(undefined4 *)(iVar1 + 0x20) = 0;
  if (param_1 == 1) {
    func_0x8002db4c(0x62);
    func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x130),100,0x78);
    func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x134),100,0x78);
    func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x138),100,0x78);
    func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x13c),100,0x78);
    uVar2 = 100;
  }
  else {
    if (param_1 != 3) {
      return;
    }
    func_0x8002db4c(99);
    func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x130),0,0x78);
    func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x134),0,0x78);
    func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x138),0,0x78);
    func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x13c),0,0x78);
    uVar2 = 0;
  }
  func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x140),uVar2,0x78);
  return;
}



/* 800ff1a4 */
/* unresolved. Purpose unresolved */


void overlay_2_entry_800ff1a4(int param_1)

{
  int in_v0;
  undefined4 uVar1;
  
  *(int *)(in_v0 + 0x14) = param_1;
  *(undefined4 *)(in_v0 + 0x20) = 0;
  if (param_1 == 1) {
    func_0x8002db4c(0x62);
    func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x130),100,0x78);
    func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x134),100,0x78);
    func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x138),100,0x78);
    func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x13c),100,0x78);
    uVar1 = 100;
  }
  else {
    if (param_1 != 3) {
      return;
    }
    func_0x8002db4c(99);
    func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x130),0,0x78);
    func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x134),0,0x78);
    func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x138),0,0x78);
    func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x13c),0,0x78);
    uVar1 = 0;
  }
  func_0x8002df40(*(undefined4 *)(DAT_80112dc4 + 0x140),uVar1,0x78);
  return;
}



/* 800ff2bc */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_hangar_fly_800ff2bc(void)

{
  int iVar1;
  
  func_0x8002db4c(0x62);
  iVar1 = DAT_80112da8;
  *(undefined4 *)(DAT_80112da8 + 0x14) = 1;
  *(undefined4 *)(iVar1 + 0x20) = 0;
  return;
}



/* 800ff2f0 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_hangar_depart_800ff2f0(void)

{
  int iVar1;
  
  iVar1 = DAT_80112da8;
  *(undefined4 *)(DAT_80112da8 + 0x14) = 3;
  *(undefined4 *)(iVar1 + 0x20) = 0;
  func_0x8002db4c(99);
  func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x130));
  func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x134));
  func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x138));
  func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x13c));
  func_0x8002dda8(*(undefined4 *)(DAT_80112dc4 + 0x140));
  return;
}



/* 800ff390 */
/* upstream candidate. loop */


void overlay_2_o2_hangar_camera_800ff390(undefined4 *param_1)

{
  undefined *puVar1;
  uint uVar2;
  uint *puVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 *puVar9;
  undefined auStack_18 [4];
  undefined4 uStack_14;
  
  param_1[0x1e] = 200;
  *(undefined2 *)(param_1 + 0x1c) = 0x100;
  *(undefined2 *)(param_1 + 0x42) = 0x200;
  *(undefined2 *)(param_1 + 0x1b) = 0;
  param_1[0x1f] = 0;
  *(undefined2 *)((int)param_1 + 0x72) = 0;
  *(undefined2 *)((int)param_1 + 0x10a) = 0;
  param_1[3] = 0;
  puVar1 = auStack_18 + 3;
  uVar2 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar2) =
       *(uint *)(puVar1 + -uVar2) & -1 << (uVar2 + 1) * 8 | DAT_800cd76c >> (3 - uVar2) * 8;
  auStack_18 = (undefined  [4])DAT_800cd76c;
  uVar2 = (int)&uStack_14 + 3U & 3;
  puVar3 = (uint *)(((int)&uStack_14 + 3U) - uVar2);
  *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 | DAT_800cd770 >> (3 - uVar2) * 8;
  uStack_14 = DAT_800cd770;
  *(undefined2 *)(param_1 + 0x2c) = 0xf;
  *(undefined2 *)((int)param_1 + 0xb2) = 0x347f;
  *(undefined2 *)((int)param_1 + 0xb6) = 0xc0;
  *(undefined2 *)(param_1 + 0x2d) = 0;
  *(undefined2 *)(param_1 + 0x2e) = 0x1f;
  *(undefined2 *)((int)param_1 + 0xba) = 0x1f;
  func_0x800a84a0(auStack_18,param_1 + 0x2f);
  iVar7 = 0;
  puVar9 = param_1;
  do {
    uVar4 = func_0x80027410(0x400);
    *puVar9 = uVar4;
    iVar7 = iVar7 + 1;
    puVar9 = puVar9 + 1;
  } while (iVar7 < 2);
  iVar8 = 0;
  iVar7 = 0;
  do {
    *(undefined4 *)(iVar8 * 8 + param_1[0x20]) = 0;
    *(undefined4 *)(iVar8 * 8 + param_1[0x20] + 4) = 0;
    iVar5 = iVar8 * 0x10;
    *(undefined4 *)(iVar5 + param_1[0x21]) = 0;
    *(undefined4 *)(iVar5 + param_1[0x21] + 4) = 0;
    iVar6 = iVar7 * 8;
    if (iVar6 < 0) {
      iVar6 = iVar6 + 0x3f;
    }
    *(int *)(iVar5 + param_1[0x21] + 8) = 0x5da8 - (iVar6 >> 6);
    iVar8 = iVar8 + 1;
    iVar7 = iVar7 + 0xc35;
  } while (iVar8 < 0x40);
  return;
}



/* 800ff4ec */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_gpf12_b, gte_intpl, gte_ldBFC, gte_ldGFC, gte_ldIR0, gte_ldRFC, gte_ldVXY0, gte_ldVZ0, gte_ldlvl, gte_ldsv_, gte_ldtr, gte_rt, gte_stlvnl, read_mt */


void overlay_2_o2_hangar_tunnel_camera_800ff4ec(int param_1,int param_2)

{
  short sVar1;
  undefined2 uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  int *piVar9;
  int iVar10;
  int *piVar11;
  VECTOR *r0;
  undefined2 *puVar12;
  long *plVar13;
  int iVar14;
  undefined4 *puVar15;
  undefined2 *puVar16;
  MATRIX *r0_00;
  undefined4 *puVar17;
  
  iVar3 = (*(uint *)(param_1 + 0xc) & 0x1ff) - 0x100;
  if (iVar3 < 0) {
    iVar3 = -iVar3;
  }
  iVar6 = (uint)*(ushort *)(param_1 + 0x72) + iVar3 + 0x80;
  *(short *)(param_1 + 0x72) = (short)iVar6;
  iVar8 = iVar6 * 0x10000 >> 0x10;
  puVar17 = (undefined4 *)((ulonglong)((longlong)iVar8 * -0x57f57f57) >> 0x20);
  *(short *)(param_1 + 0x70) = (short)(iVar3 + 0x80);
  *(short *)(param_1 + 0x74) =
       (short)((ulonglong)((longlong)(iVar6 * 0x10000 >> 0x10) * 0xa80a80a9) >> 0x28) -
       (short)(iVar6 * 0x10000 >> 0x1f);
  *(short *)(param_1 + 0x72) =
       (short)((uint)(iVar6 * 0x10000) >> 0x10) + (short)(iVar8 / 0x186) * -0x186;
  if (*(short *)(param_1 + 0x74) != 0) {
    *(uint *)(param_1 + 0x7c) = *(int *)(param_1 + 0x7c) + (int)*(short *)(param_1 + 0x74) & 7;
    if ((*(int *)(param_1 + 0x14) == 1) || (*(int *)(param_1 + 0x14) == 3)) {
      *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + (int)*(short *)(param_1 + 0x74);
    }
    if ((*(int *)(param_1 + 0x18) == 1) || (*(int *)(param_1 + 0x18) == 3)) {
      *(int *)(param_1 + 0x24) = *(int *)(param_1 + 0x24) + (int)*(short *)(param_1 + 0x74);
    }
    iVar14 = 0x40;
    sVar1 = *(short *)(param_1 + 0x74);
    iVar3 = *(int *)(param_1 + 0x84);
    piVar11 = (int *)(iVar3 + 0x3e0);
    iVar10 = *(int *)(iVar3 + 0x3e0);
    iVar8 = *(int *)(iVar3 + 0x3e4);
    iVar6 = *(int *)(iVar3 + 1000);
    puVar15 = (undefined4 *)(*(int *)(param_1 + 0x80) + 0x1f0);
    if (sVar1 < 0x40) {
      piVar9 = (int *)(iVar3 + 0x3f8);
      puVar17 = (undefined4 *)(*(int *)(param_1 + 0x80) + 0x1fc);
      do {
        iVar14 = iVar14 + -1;
        uVar4 = *puVar15;
        puVar15 = puVar15 + -2;
        puVar17[-1] = uVar4;
        *puVar17 = puVar17[-2];
        puVar17 = puVar17 + -2;
        iVar3 = *piVar11;
        piVar11 = piVar11 + -4;
        piVar9[-2] = iVar3 - iVar10;
        piVar9[-1] = piVar9[-5] - iVar8;
        *piVar9 = piVar9[-4] - iVar6;
        piVar9 = piVar9 + -4;
      } while (sVar1 < iVar14);
    }
    iVar3 = (int)*(short *)(param_1 + 0x74);
    iVar6 = (int)*(short *)(param_1 + 0x6c);
    puVar16 = (undefined2 *)(*(int *)(param_1 + 0x80) + iVar3 * 8 + -8);
    r0 = (VECTOR *)(*(int *)(param_1 + 0x84) + iVar3 * 0x10);
    gte_ldVXY0(0);
    gte_ldVZ0(0x186);
    r0_00 = (MATRIX *)(param_2 + 0x1bc);
    plVar13 = &r0->vz;
    puVar12 = puVar16 + 4;
    do {
      iVar6 = iVar6 + 1;
      iVar8 = func_0x800a60f8(iVar6 * 0x10);
      *puVar16 = (short)(iVar8 >> 6);
      puVar12[-3] = (short)(iVar8 >> 5);
      puVar12[-2] = 0;
      func_0x800a79a8(puVar12,r0_00);
      gte_SetRotMatrix(r0_00);
      gte_ldtr(r0->vx,plVar13[-1],*plVar13);
      iVar3 = iVar3 + -1;
      puVar12 = puVar12 + -4;
      puVar16 = puVar16 + -4;
      gte_rt();
      plVar13 = plVar13 + -4;
      r0 = r0 + -1;
      gte_stlvnl(r0);
    } while (0 < iVar3);
    *(short *)(param_1 + 0x6c) = (short)iVar6;
  }
  iVar8 = *(short *)(param_1 + 0x72) * 0x1000;
  iVar3 = *(int *)(param_1 + 0x84);
  iVar14 = *(int *)(iVar3 + 0x3e0);
  iVar10 = *(int *)(iVar3 + 0x3f4);
  iVar6 = iVar8 / 0x186;
  iVar8 = iVar8 >> 0x1f;
  gte_ldIR0(iVar6);
  gte_ldsv_(iVar14 - *(int *)(iVar3 + 0x3f0),*(int *)(iVar3 + 0x3e4) - iVar10,
            *(int *)(iVar3 + 1000) - *(int *)(iVar3 + 0x3f8));
  *(undefined2 *)(param_2 + 0x198) = 0;
  *(undefined2 *)(param_1 + 0x8c) = 0;
  gte_gpf12_b();
  iVar3 = *(int *)(param_1 + 0x84);
  read_mt(iVar14,puVar17,iVar8);
  gte_ldlvl((VECTOR *)(iVar3 + 0x2a0));
  gte_ldRFC(*(undefined4 *)(iVar3 + 0x2b0));
  gte_ldGFC(*(undefined4 *)(iVar3 + 0x2b4));
  gte_ldBFC(*(undefined4 *)(iVar3 + 0x2b8));
  *(int *)(param_1 + 0x90) = iVar14;
  *(undefined4 **)(param_1 + 0x94) = puVar17;
  gte_intpl();
  *(int *)(param_1 + 0x98) = iVar8;
  *(int *)(param_1 + 0x60) = -iVar14;
  *(int *)(param_2 + 0x1ac) = -iVar14;
  *(int *)(param_1 + 100) = -(int)puVar17;
  *(int *)(param_2 + 0x1b0) = -(int)puVar17;
  iVar3 = -iVar8;
  *(int *)(param_1 + 0x68) = iVar3;
  *(int *)(param_2 + 0x1b4) = iVar3;
  read_mt(iVar6,iVar10,iVar3);
  uVar2 = func_0x800a7bb8(iVar10 - (int)puVar17,iVar8 * -2);
  *(undefined2 *)(param_2 + 0x194) = uVar2;
  *(undefined2 *)(param_1 + 0x88) = uVar2;
  uVar2 = func_0x800a7bb8(iVar6 - iVar14,iVar8 * -2);
  *(undefined2 *)(param_2 + 0x196) = uVar2;
  *(undefined2 *)(param_1 + 0x8a) = uVar2;
  func_0x800a7488(param_2 + 0x194,param_1 + 0x4c);
  func_0x800a7448(param_1 + 0x4c,param_1 + 0x2c);
  func_0x800a68a8(param_1 + 0x2c,param_2 + 0x1ac,param_2 + 0x1ac);
  uVar7 = *(undefined4 *)(param_2 + 0x1ac);
  uVar5 = *(undefined4 *)(param_2 + 0x1b0);
  uVar4 = *(undefined4 *)(param_2 + 0x1b4);
  *(undefined4 *)(param_1 + 0x40) = uVar7;
  *(undefined4 *)(param_1 + 0xa0) = uVar7;
  *(undefined4 *)(param_1 + 0x44) = uVar5;
  *(undefined4 *)(param_1 + 0xa4) = uVar5;
  *(undefined4 *)(param_1 + 0x48) = uVar4;
  *(undefined4 *)(param_1 + 0xa8) = uVar4;
  return;
}



/* 800ff95c */
/* upstream candidate. loop / visible returns param_3 / invokes gte_SetRotMatrix, gte_SetTransMatrix, gte_intpl, gte_ldBFC, gte_ldGFC, gte_ldIR0, gte_ldIRGB, gte_ldRFC, gte_ldSXY0, gte_ldSXY1, gte_ldSXY2, gte_ldfcdir, gte_ldv0, gte_ldv1, gte_ldv2, gte_nclip_b, gte_rtps_b, gte_rtpt_b, gte_stIR0, gte_stMAC0, gte_stORGB, gte_stSZ1, gte_stSZ2, gte_stopz, gte_stsxy, gte_stsxy01c, gte_stsxy3c, gte_stsz, gte_stsz3c */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * overlay_2_o2_hangar_tunnel_draw_800ff95c(int param_1,int param_2,uint *param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint *puVar7;
  uint uVar8;
  undefined4 uVar9;
  uint *puVar10;
  int iVar11;
  uint *puVar12;
  uint uVar13;
  uint *puVar14;
  int iVar15;
  int iVar16;
  uint *puVar17;
  uint *puVar18;
  int iVar19;
  MATRIX *r0;
  int iVar20;
  int iVar21;
  int iVar22;
  int iVar23;
  undefined *puVar24;
  int iVar25;
  undefined auStack_48 [16];
  uint local_38;
  uint local_34;
  int local_30;
  undefined4 local_2c;
  
  puVar24 = auStack_48;
  iVar22 = 0;
  iVar21 = 0;
  iVar25 = 1;
  iVar23 = 3;
  local_38 = (uint)*(ushort *)(param_1 + 0xb0);
  iVar20 = -1;
  local_34 = (uint)*(ushort *)(param_1 + 0xb2);
  local_2c = *(undefined4 *)(param_1 + 8);
  local_30 = (*(uint *)(param_1 + 0x7c) & 7) * -4 + 0xe0;
  do {
    iVar19 = param_2 + 0x1bc;
    func_0x800a79a8(*(int *)(DAT_80112da8 + 0x80) + iVar22 * 8,iVar19);
    func_0x800a6ed8(iVar19,*(int *)(param_1 + 0x84) + iVar22 * 0x10);
    r0 = (MATRIX *)(param_2 + 0x1dc);
    func_0x800a6748(param_1 + 0x2c,iVar19,r0);
    gte_SetRotMatrix(r0);
    gte_SetTransMatrix(r0);
    iVar19 = 0;
    iVar15 = -4;
    iVar16 = -8;
    iVar11 = 0;
    do {
      iVar5 = *(int *)(param_1 + 0x20);
      iVar3 = iVar5;
      if (iVar5 < 0) {
        iVar3 = iVar5 + 7;
      }
      if (iVar3 >> 3 == iVar20) {
        if (*(int *)(param_1 + 0x14) == iVar25) {
          iVar3 = (7 - (iVar5 + iVar20 * -8)) * 25000;
          if (iVar3 < 0) {
            iVar3 = iVar3 + 0x3f;
          }
          *(short *)(iVar11 + *(int *)(param_1 + 0x104) + 4) = (short)(iVar3 >> 6);
        }
        else {
LAB_800ffb60:
          *(undefined2 *)(iVar11 + *(int *)(param_1 + 0x104) + 4) = 0;
        }
      }
      else if (iVar3 >> 3 == iVar21) {
        iVar3 = -iVar5;
        if (*(int *)(param_1 + 0x14) != iVar23) goto LAB_800ffb60;
        iVar6 = iVar3;
        if (0 < iVar5) {
          iVar6 = iVar3 + 7;
        }
        iVar3 = (iVar3 + (iVar6 >> 3) * -8) * 25000;
        if (iVar3 < 0) {
          iVar3 = iVar3 + 0x3f;
        }
        *(short *)(iVar11 + *(int *)(param_1 + 0x104) + 4) = (short)(iVar3 >> 6);
      }
      iVar3 = *(int *)(param_1 + 0x104);
      gte_ldv0((SVECTOR *)(iVar3 + iVar11));
      iVar15 = iVar15 + 4;
      iVar16 = iVar16 + 4;
      iVar19 = iVar19 + 1;
      iVar11 = iVar11 + 8;
      if (0xf < iVar19) {
        gte_rtps_b();
        iVar19 = iVar19 * 4;
        gte_stsxy((long *)(param_2 + iVar19));
        gte_stsz((long *)(param_2 + iVar19 + 0x80));
        gte_stopz((long *)(param_2 + iVar19 + 0x100));
        break;
      }
      iVar6 = *(int *)(param_1 + 0x20);
      iVar5 = iVar6;
      if (iVar6 < 0) {
        iVar5 = iVar6 + 7;
      }
      if (iVar5 >> 3 == iVar20) {
        if (*(int *)(param_1 + 0x14) == iVar25) {
          iVar5 = (7 - (iVar6 + iVar20 * -8)) * 25000;
          if (iVar5 < 0) {
            iVar5 = iVar5 + 0x3f;
          }
          *(short *)(iVar11 + iVar3 + 4) = (short)(iVar5 >> 6);
        }
        else {
LAB_800ffc8c:
          *(undefined2 *)(iVar11 + iVar3 + 4) = 0;
        }
      }
      else if (iVar5 >> 3 == iVar21) {
        if (*(int *)(param_1 + 0x14) != iVar23) goto LAB_800ffc8c;
        iVar5 = -iVar6;
        iVar4 = iVar5;
        if (0 < iVar6) {
          iVar4 = iVar5 + 7;
        }
        iVar5 = (iVar5 + (iVar4 >> 3) * -8) * 25000;
        if (iVar5 < 0) {
          iVar5 = iVar5 + 0x3f;
        }
        *(short *)(iVar11 + iVar3 + 4) = (short)(iVar5 >> 6);
      }
      gte_ldv1((SVECTOR *)(*(int *)(param_1 + 0x104) + iVar11));
      iVar15 = iVar15 + 4;
      iVar16 = iVar16 + 4;
      iVar19 = iVar19 + 1;
      iVar11 = iVar11 + 8;
      if (0xf < iVar19) {
        gte_rtpt_b();
        gte_stsxy01c((long *)(param_2 + iVar15));
        uVar9 = gte_stMAC0();
        gte_stSZ1();
        gte_stSZ2();
        *(undefined4 *)(param_2 + iVar15 + 0x104) = uVar9;
        *(undefined4 *)(param_2 + iVar16 + 0x104) = uVar9;
        break;
      }
      iVar5 = *(int *)(param_1 + 0x20);
      iVar3 = iVar5;
      if (iVar5 < 0) {
        iVar3 = iVar5 + 7;
      }
      if (iVar3 >> 3 == iVar20) {
        if (*(int *)(param_1 + 0x14) == iVar25) {
          iVar3 = (7 - (iVar5 + iVar20 * -8)) * 25000;
          if (iVar3 < 0) {
            iVar3 = iVar3 + 0x3f;
          }
          *(short *)(iVar11 + *(int *)(param_1 + 0x104) + 4) = (short)(iVar3 >> 6);
        }
        else {
LAB_800ffde0:
          *(undefined2 *)(iVar11 + *(int *)(param_1 + 0x104) + 4) = 0;
        }
      }
      else if (iVar3 >> 3 == iVar21) {
        iVar3 = -iVar5;
        if (*(int *)(param_1 + 0x14) != iVar23) goto LAB_800ffde0;
        iVar6 = iVar3;
        if (0 < iVar5) {
          iVar6 = iVar3 + 7;
        }
        iVar3 = (iVar3 + (iVar6 >> 3) * -8) * 25000;
        if (iVar3 < 0) {
          iVar3 = iVar3 + 0x3f;
        }
        *(short *)(iVar11 + *(int *)(param_1 + 0x104) + 4) = (short)(iVar3 >> 6);
      }
      gte_ldv2((SVECTOR *)(*(int *)(param_1 + 0x104) + iVar11));
      iVar15 = iVar15 + 4;
      iVar16 = iVar16 + 4;
      iVar11 = iVar11 + 8;
      iVar19 = iVar19 + 1;
      gte_rtpt_b();
      iVar3 = iVar19 * 4;
      gte_stsxy3c((long *)(param_2 + iVar16));
      uVar9 = gte_stIR0();
      gte_stsz3c((long *)(param_2 + iVar3 + 0x78));
      *(undefined4 *)(param_2 + iVar15 + 0x104) = uVar9;
      *(undefined4 *)(param_2 + iVar16 + 0x104) = uVar9;
      *(undefined4 *)(param_2 + (iVar19 + -3) * 4 + 0x104) = uVar9;
    } while (iVar19 < 0x10);
    if (iVar21 != 0) {
      gte_ldfcdir(0x800,0x800,0x800);
      iVar19 = 0;
      iVar11 = *(int *)(puVar24 + 0x18);
      iVar15 = *(int *)(puVar24 + 0x14);
      puVar14 = param_3 + 9;
      iVar16 = *(int *)(puVar24 + 0x10);
      iVar3 = *(int *)(puVar24 + 0x18);
      do {
        iVar5 = *(int *)(param_1 + 0x14);
        puVar18 = param_3;
        if (iVar5 == iVar25) {
          iVar5 = *(int *)(param_1 + 0x20);
          if (iVar5 < 0) {
            iVar5 = iVar5 + 7;
          }
          if (iVar5 >> 3 < iVar20) break;
          iVar5 = *(int *)(param_1 + 0x14);
        }
        if (iVar5 == iVar23) {
          iVar5 = *(int *)(param_1 + 0x20);
          if (iVar5 < 0) {
            iVar5 = iVar5 + 7;
          }
          if (iVar20 < iVar5 >> 3) break;
        }
        iVar6 = iVar19 + 1;
        iVar5 = iVar6;
        if (iVar6 < 0) {
          iVar5 = iVar19 + 0x10;
        }
        puVar12 = (uint *)(param_2 + iVar19 * 4 + 0x44);
        iVar5 = (iVar6 + (iVar5 >> 4) * -0x10) * 4;
        puVar17 = (uint *)(param_2 + iVar5 + 0x44);
        puVar10 = (uint *)(param_2 + iVar19 * 4 + 4);
        puVar7 = (uint *)(param_2 + iVar5 + 4);
        if (((((((-1 < *(short *)puVar12) || (-1 < *(short *)puVar17)) || (-1 < *(short *)puVar10))
              || (-1 < *(short *)puVar7)) &&
             (((-1 < *(short *)((int)puVar12 + 2) || (-1 < *(short *)((int)puVar17 + 2))) ||
              ((-1 < *(short *)((int)puVar10 + 2) || (-1 < *(short *)((int)puVar7 + 2))))))) &&
            (((*(short *)puVar12 < 0x141 || (*(short *)puVar17 < 0x141)) ||
             ((*(short *)puVar10 < 0x141 || (*(short *)puVar7 < 0x141)))))) &&
           ((((*(short *)((int)puVar12 + 2) < 0x1e1 || (*(short *)((int)puVar17 + 2) < 0x1e1)) ||
             (*(short *)((int)puVar10 + 2) < 0x1e1)) || (*(short *)((int)puVar7 + 2) < 0x1e1)))) {
          uVar13 = *puVar10;
          uVar8 = *puVar7;
          gte_ldSXY0(*puVar12);
          gte_ldSXY1(uVar13);
          gte_ldSXY2(uVar8);
          puVar14[-7] = *puVar12;
          puVar14[-3] = uVar13;
          gte_nclip_b();
          puVar14[-8] = 0x2c838383;
          uVar13 = *puVar17;
          puVar14[-1] = uVar8;
          puVar14[-5] = uVar13;
          iVar5 = gte_stMAC0();
          if (-1 < iVar5) {
            puVar14[-6] = iVar11 << 8 | iVar15 << 0x10;
            puVar14[-4] = iVar11 << 8 | iVar16 << 0x10 | 0x1fU;
            puVar14[-2] = (iVar3 + 0x1f) * 0x100;
            *puVar14 = (iVar3 + 0x1f) * 0x100 | 0x1f;
            iVar5 = *(int *)(param_2 + (iVar19 + 0x10) * 4 + 0x84) >> 8;
            if (0xff < iVar5) {
              iVar5 = 0xff;
            }
            puVar14 = puVar14 + 10;
            iVar6 = *(int *)(puVar24 + 0x1c);
            *param_3 = *(uint *)(iVar5 * 4 + iVar6) | 0x9000000;
            puVar18 = param_3 + 10;
            *(uint *)(iVar5 * 4 + iVar6) = (uint)param_3 & 0xffffff;
          }
        }
        iVar19 = iVar19 + 1;
        param_3 = puVar18;
      } while (iVar19 < 0x10);
      *puVar18 = 0xc000000;
      puVar18[1] = 0xa0000000;
      puVar18[0xc] = 0x1000000;
      puVar18[3] = 0x10010;
      iVar19 = _DAT_800bce48;
      puVar18[2] = 0xd103f0;
      param_3 = puVar18 + 0xd;
      gte_ldRFC((uint)*(byte *)(iVar19 + 0x10) << 4);
      gte_ldGFC((uint)*(byte *)(iVar19 + 0x11) << 4);
      gte_ldBFC((uint)*(byte *)(iVar19 + 0x12) << 4);
      iVar11 = 0;
      iVar19 = param_1;
      puVar14 = puVar18;
      do {
        gte_ldIRGB((int)*(short *)(iVar19 + 0xbc));
        gte_ldIR0(*(undefined4 *)(param_2 + 0x104));
        gte_intpl();
        uVar9 = gte_stORGB();
        *(short *)(puVar14 + 4) = (short)uVar9;
        puVar14 = (uint *)((int)puVar14 + 2);
        iVar11 = iVar11 + 1;
        iVar19 = iVar19 + 2;
      } while (iVar11 < 0x10);
      uVar8 = (*(int *)(param_2 + 0xc4) >> 8) + 5;
      if (0xff < (int)uVar8) {
        uVar8 = 0xff;
      }
      iVar19 = *(int *)(puVar24 + 0x1c);
      uVar13 = uVar8 * 4 + iVar19 + 2;
      uVar1 = uVar13 & 3;
      uVar2 = (int)puVar18 + 2U & 3;
      puVar14 = (uint *)(((int)puVar18 + 2U) - uVar2);
      *puVar14 = *puVar14 & -1 << (uVar2 + 1) * 8 |
                 (*(int *)(uVar13 - uVar1) << (3 - uVar1) * 8 |
                 uVar8 & 0xffffffffU >> (uVar1 + 1) * 8) >> (3 - uVar2) * 8;
      uVar8 = uVar8 * 4 + iVar19 + 2;
      uVar13 = uVar8 & 3;
      puVar14 = (uint *)(uVar8 - uVar13);
      *puVar14 = *puVar14 & -1 << (uVar13 + 1) * 8 | (uint)((int)puVar18 << 8) >> (3 - uVar13) * 8;
    }
    iVar15 = 0;
    iVar11 = 0x40;
    iVar19 = param_2;
    do {
      iVar16 = param_2 + iVar11;
      iVar11 = iVar11 + 4;
      uVar9 = *(undefined4 *)(iVar19 + 0x104);
      iVar15 = iVar15 + 1;
      *(undefined4 *)(iVar19 + 0x44) = *(undefined4 *)(iVar19 + 4);
      *(undefined4 *)(iVar16 + 0x84) = *(undefined4 *)(iVar19 + 0x84);
      *(undefined4 *)(iVar16 + 0x104) = uVar9;
      iVar19 = iVar19 + 4;
    } while (iVar15 < 0x10);
    iVar20 = iVar20 + 1;
    iVar21 = iVar21 + 1;
    iVar22 = iVar22 + 8;
    if (6 < iVar21) {
      return param_3;
    }
  } while( true );
}


