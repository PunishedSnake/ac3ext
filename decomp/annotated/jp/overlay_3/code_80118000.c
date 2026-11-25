/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 8011b328 */
/* upstream candidate. loop */


void overlay_3_o3_block_reset_8011b328(undefined2 *param_1)

{
  int iVar1;
  int iVar2;
  undefined2 *puVar3;
  
  param_1[2] = 0x10;
  param_1[3] = 0x18;
  *(undefined *)(param_1 + 6) = 0x80;
  *(undefined *)((int)param_1 + 0xd) = 0x80;
  *(undefined *)(param_1 + 7) = 0x80;
  *param_1 = 0;
  param_1[1] = 0;
                    /* Possible PsyQ macro: setTile() */
  *(undefined *)((int)param_1 + 0xf) = 0x60;
  *(undefined4 *)(param_1 + 8) = 0;
  *(undefined4 *)(param_1 + 0x168) = 0;
  *(undefined4 *)(param_1 + 0x16a) = 0;
  *(undefined *)(param_1 + 0x16c) = 0;
  *(undefined4 *)(param_1 + 0x16e) = 0;
  *(undefined4 *)(param_1 + 0x170) = 0;
  iVar1 = 0;
  puVar3 = param_1;
  do {
    puVar3[0xd2] = 0;
    iVar2 = iVar1 + 1;
    *(undefined *)((int)param_1 + iVar1 + 0x26c) = 0;
    puVar3 = puVar3 + 1;
    iVar1 = iVar2;
  } while (iVar2 < 100);
  *(undefined4 *)(param_1 + 0x172) = 0;
  return;
}



/* 8011b39c */
/* upstream candidate. switch dispatch / loop */


/* WARNING: Removing unreachable block (ram,0x8011b3b8) */
/* WARNING: Removing unreachable block (ram,0x8011b3bc) */
/* WARNING: Removing unreachable block (ram,0x8011b408) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_3_o3_credits_setup_8011b39c(int *param_1)

{
  undefined *puVar1;
  uint *puVar2;
  uint *puVar3;
  undefined2 uVar4;
  uint *puVar5;
  uint *puVar6;
  int *piVar7;
  uint *puVar8;
  int *piVar9;
  int iVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint local_12d0 [6];
  undefined2 local_12b8 [2365];
  undefined auStack_3d [4];
  undefined auStack_39 [4];
  undefined auStack_35 [4];
  undefined auStack_31 [4];
  undefined auStack_2d [4];
  undefined4 uStack_29;
  undefined auStack_20 [4];
  undefined auStack_1c [4];
  undefined auStack_18 [4];
  undefined auStack_14 [4];
  undefined auStack_10 [4];
  undefined auStack_c [4];
  undefined2 local_8;
  
  puVar8 = local_12d0;
  puVar2 = &DAT_80119fcc;
  puVar3 = local_12d0;
  do {
    puVar6 = puVar3;
    puVar5 = puVar2;
    uVar11 = puVar5[1];
    uVar12 = puVar5[2];
    uVar13 = puVar5[3];
    *puVar6 = *puVar5;
    puVar6[1] = uVar11;
    puVar6[2] = uVar12;
    puVar6[3] = uVar13;
    puVar2 = puVar5 + 4;
    puVar3 = puVar6 + 4;
  } while (puVar5 + 4 != (uint *)0x8011b24c);
  iVar10 = 0;
  uVar11 = puVar5[5];
  uVar4 = *(undefined2 *)(puVar5 + 6);
  uVar12 = (int)puVar6 + 0x13U & 3;
  puVar2 = (uint *)(((int)puVar6 + 0x13U) - uVar12);
  *puVar2 = *puVar2 & -1 << (uVar12 + 1) * 8 | uRam8011b24c >> (3 - uVar12) * 8;
  puVar6[4] = uRam8011b24c;
  uVar12 = (int)puVar6 + 0x17U & 3;
  puVar2 = (uint *)(((int)puVar6 + 0x17U) - uVar12);
  *puVar2 = *puVar2 & -1 << (uVar12 + 1) * 8 | uVar11 >> (3 - uVar12) * 8;
  puVar6[5] = uVar11;
  *(undefined2 *)(puVar6 + 6) = uVar4;
  uVar11 = (uint)auStack_3d & 3;
  puVar2 = (uint *)(auStack_3d + -uVar11);
  *puVar2 = *puVar2 & -1 << (uVar11 + 1) * 8 | DAT_8011b258 >> (3 - uVar11) * 8;
  uVar11 = (uint)auStack_39 & 3;
  puVar2 = (uint *)(auStack_39 + -uVar11);
  *puVar2 = *puVar2 & -1 << (uVar11 + 1) * 8 | DAT_8011b25c >> (3 - uVar11) * 8;
  stack0xffffffc4 = DAT_8011b25c;
  uVar11 = (uint)auStack_35 & 3;
  puVar2 = (uint *)(auStack_35 + -uVar11);
  *puVar2 = *puVar2 & -1 << (uVar11 + 1) * 8 | DAT_8011b260 >> (3 - uVar11) * 8;
  stack0xffffffc8 = DAT_8011b260;
  uVar11 = (uint)auStack_31 & 3;
  puVar2 = (uint *)(auStack_31 + -uVar11);
  *puVar2 = *puVar2 & -1 << (uVar11 + 1) * 8 | DAT_8011b264 >> (3 - uVar11) * 8;
  stack0xffffffcc = DAT_8011b264;
  uVar11 = (uint)auStack_2d & 3;
  puVar2 = (uint *)(auStack_2d + -uVar11);
  *puVar2 = *puVar2 & -1 << (uVar11 + 1) * 8 | DAT_8011b268 >> (3 - uVar11) * 8;
  stack0xffffffd0 = DAT_8011b268;
  uVar11 = (uint)&uStack_29 & 3;
  puVar2 = (uint *)((int)&uStack_29 - uVar11);
  *puVar2 = *puVar2 & -1 << (uVar11 + 1) * 8 | DAT_8011b26c >> (3 - uVar11) * 8;
  stack0xffffffd4 = DAT_8011b26c;
  uStack_29._1_2_ = DAT_8011b270;
  puVar1 = auStack_20 + 3;
  uVar11 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar11) =
       *(uint *)(puVar1 + -uVar11) & -1 << (uVar11 + 1) * 8 | DAT_8011b274 >> (3 - uVar11) * 8;
  auStack_20 = (undefined  [4])DAT_8011b274;
  puVar1 = auStack_1c + 3;
  uVar11 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar11) =
       *(uint *)(puVar1 + -uVar11) & -1 << (uVar11 + 1) * 8 | DAT_8011b278 >> (3 - uVar11) * 8;
  auStack_1c = (undefined  [4])DAT_8011b278;
  puVar1 = auStack_18 + 3;
  uVar11 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar11) =
       *(uint *)(puVar1 + -uVar11) & -1 << (uVar11 + 1) * 8 | DAT_8011b27c >> (3 - uVar11) * 8;
  auStack_18 = (undefined  [4])DAT_8011b27c;
  puVar1 = auStack_14 + 3;
  uVar11 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar11) =
       *(uint *)(puVar1 + -uVar11) & -1 << (uVar11 + 1) * 8 | DAT_8011b280 >> (3 - uVar11) * 8;
  auStack_14 = (undefined  [4])DAT_8011b280;
  puVar1 = auStack_10 + 3;
  uVar11 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar11) =
       *(uint *)(puVar1 + -uVar11) & -1 << (uVar11 + 1) * 8 | DAT_8011b284 >> (3 - uVar11) * 8;
  auStack_10 = (undefined  [4])DAT_8011b284;
  puVar1 = auStack_c + 3;
  uVar11 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar11) =
       *(uint *)(puVar1 + -uVar11) & -1 << (uVar11 + 1) * 8 | DAT_8011b288 >> (3 - uVar11) * 8;
  auStack_c = (undefined  [4])DAT_8011b288;
  local_8 = DAT_8011b28c;
  *(undefined2 *)((int)param_1 + 0x1532) = 0;
  *(undefined2 *)(param_1 + 0x54d) = 0;
  piVar7 = param_1;
  piVar9 = param_1;
  do {
    *piVar9 = (int)*(short *)puVar8;
    piVar9[0x153] = *(short *)((int)puVar8 + 2) + 0x2a8;
    *(short *)(piVar7 + 0x2a6) = *(short *)((int)puVar8 + 4);
    *(short *)((int)piVar7 + 0xd3e) = *(short *)((int)puVar8 + 6);
    *(undefined *)((int)param_1 + iVar10 + 0xfe4) = *(undefined *)((int)puVar8 + 10);
    *(undefined *)((int)param_1 + iVar10 + 0x1137) = *(undefined *)((int)puVar8 + 0xc);
    *(ushort *)(param_1 + 0x54c) = DAT_8011e8f8 << 6 | (ushort)(_DAT_8011e8f4 >> 4) & 0x3f;
    switch(*(short *)((int)puVar8 + 8)) {
    case 0:
      uVar4 = 0x27;
      break;
    case 1:
      uVar4 = 0x2a;
      break;
    case 2:
      uVar4 = 0x2b;
      break;
    case 3:
      uVar4 = 0x2c;
      break;
    case 4:
      uVar4 = 0x3b;
      break;
    case 5:
      uVar4 = 0x37;
      break;
    case 6:
      uVar4 = 0x3a;
      break;
    case 7:
      uVar4 = 0x2d;
      break;
    case 8:
      uVar4 = 0x2e;
      break;
    case 9:
      uVar4 = 0x3c;
      break;
    case 10:
      uVar4 = 0x2f;
      break;
    case 0xb:
      uVar4 = 0x3d;
      break;
    case 0xc:
      uVar4 = 0x3e;
      break;
    default:
      goto switchD_8011b5fc_caseD_d;
    }
    *(undefined2 *)((int)piVar7 + 0x128a) = uVar4;
switchD_8011b5fc_caseD_d:
    piVar7 = (int *)((int)piVar7 + 2);
    piVar9 = piVar9 + 1;
    iVar10 = iVar10 + 1;
    puVar8 = (uint *)((int)puVar8 + 0xe);
    if (0x152 < iVar10) {
      param_1[0x54e] = 0;
      return;
    }
  } while( true );
}



/* 8011b690 */
/* upstream candidate. Purpose unresolved */


void overlay_3_o3_pictures_upload_8011b690(void)

{
  DAT_8011e99c = DAT_8011e864;
  DAT_8011e99e = DAT_8011e868;
  DAT_8011e9a0 = DAT_8011e85c;
  DAT_8011e9a2 = DAT_8011e860;
  func_0x800a8440(&DAT_8011e99c,&DAT_800cbfec);
  DAT_8011e9a4 = DAT_8011e874;
  DAT_8011e9a6 = DAT_8011e878;
  DAT_8011e9a8 = DAT_8011e86c;
  DAT_8011e9aa = DAT_8011e870;
  func_0x800a8440(&DAT_8011e9a4,&DAT_800cfbec);
  DAT_8011e9ac = DAT_8011e884;
  DAT_8011e9ae = DAT_8011e888;
  DAT_8011e9b0 = DAT_8011e87c;
  DAT_8011e9b2 = DAT_8011e880;
  func_0x800a8440(&DAT_8011e9ac,&DAT_800d37ec);
  DAT_8011e9b4 = DAT_8011e894;
  DAT_8011e9b6 = DAT_8011e898;
  DAT_8011e9b8 = DAT_8011e88c;
  DAT_8011e9ba = DAT_8011e890;
  func_0x800a8440(&DAT_8011e9b4,&DAT_800d73ec);
  DAT_8011e9bc = DAT_8011e8a4;
  DAT_8011e9be = DAT_8011e8a8;
  DAT_8011e9c0 = DAT_8011e89c;
  DAT_8011e9c2 = DAT_8011e8a0;
  func_0x800a8440(&DAT_8011e9bc,&DAT_800dafec);
  DAT_8011e9c4 = DAT_8011e8b4;
  DAT_8011e9c6 = DAT_8011e8b8;
  DAT_8011e9c8 = DAT_8011e8ac;
  DAT_8011e9ca = DAT_8011e8b0;
  func_0x800a8440(&DAT_8011e9c4,&DAT_800e27ec);
  DAT_8011e9cc = DAT_8011e8c4;
  DAT_8011e9ce = DAT_8011e8c8;
  DAT_8011e9d0 = DAT_8011e8bc;
  DAT_8011e9d2 = DAT_8011e8c0;
  func_0x800a8440(&DAT_8011e9cc,&DAT_800ea00c);
  DAT_8011e9d4 = DAT_8011e8dc;
  DAT_8011e9d6 = DAT_8011e8e0;
  DAT_8011e9d8 = DAT_8011e8d4;
  DAT_8011e9da = DAT_8011e8d8;
  func_0x800a8440(&DAT_8011e9d4,&DAT_800f180c);
  DAT_8011e9dc = DAT_8011e8ec;
  DAT_8011e9de = DAT_8011e8f0;
  DAT_8011e9e0 = DAT_8011e8e4;
  DAT_8011e9e2 = DAT_8011e8e8;
  func_0x800a8440(&DAT_8011e9dc,&DAT_800f902c);
  DAT_8011e9e4 = DAT_8011e904;
  DAT_8011e9e6 = DAT_8011e908;
  DAT_8011e9e8 = DAT_8011e8fc;
  DAT_8011e9ea = DAT_8011e900;
  func_0x800a8440(&DAT_8011e9e4,&DAT_8010082c);
  DAT_8011e9ec = DAT_8011e914;
  DAT_8011e9ee = DAT_8011e918;
  DAT_8011e9f0 = DAT_8011e90c;
  DAT_8011e9f2 = DAT_8011e910;
  func_0x800a8440(&DAT_8011e9ec,&DAT_8010802c);
  DAT_8011e9f4 = DAT_8011e924;
  DAT_8011e9f6 = DAT_8011e928;
  DAT_8011e9f8 = DAT_8011e91c;
  DAT_8011e9fa = DAT_8011e920;
  func_0x800a8440(&DAT_8011e9f4,&DAT_8010f82c);
  func_0x800a8194(0);
  DAT_8011e9fc = DAT_8011e934;
  DAT_8011e9fe = DAT_8011e938;
  DAT_8011ea00 = DAT_8011e92c;
  DAT_8011ea02 = DAT_8011e930;
  func_0x800a8440(&DAT_8011e9fc,&DAT_8011702c);
  DAT_8011ea04 = DAT_8011e944;
  DAT_8011ea06 = DAT_8011e948;
  DAT_8011ea08 = DAT_8011e93c;
  DAT_8011ea0a = DAT_8011e940;
  func_0x800a8440(&DAT_8011ea04,&DAT_80117a4c);
  DAT_8011ea0c = DAT_8011e954;
  DAT_8011ea0e = DAT_8011e958;
  DAT_8011ea10 = DAT_8011e94c;
  DAT_8011ea12 = DAT_8011e950;
  func_0x800a8440(&DAT_8011ea0c,&DAT_801181cc);
  DAT_8011ea14 = DAT_8011e964;
  DAT_8011ea16 = DAT_8011e968;
  DAT_8011ea18 = DAT_8011e95c;
  DAT_8011ea1a = DAT_8011e960;
  func_0x800a8440(&DAT_8011ea14,&DAT_801189cc);
  DAT_8011ea1c = DAT_8011e974;
  DAT_8011ea1e = DAT_8011e978;
  DAT_8011ea20 = DAT_8011e96c;
  DAT_8011ea22 = DAT_8011e970;
  func_0x800a8440(&DAT_8011ea1c,&DAT_801191cc);
  DAT_8011ea24 = DAT_8011e984;
  DAT_8011ea26 = DAT_8011e988;
  DAT_8011ea28 = DAT_8011e97c;
  DAT_8011ea2a = DAT_8011e980;
  func_0x800a8440(&DAT_8011ea24,&DAT_801195cc);
  DAT_8011ea30 = 0x10;
  DAT_8011ea32 = 1;
  DAT_8011ea2c = DAT_8011e8f4;
  DAT_8011ea2e = DAT_8011e8f8;
  func_0x800a8440(&DAT_8011ea2c,&DAT_800f900c);
  func_0x800a8194(0);
  return;
}



/* 8011bb7c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_3_o3_phase0_8011bb7c(void)

{
  undefined *puVar1;
  short sVar2;
  int iVar3;
  uint *puVar4;
  uint *puVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  uint uVar8;
  undefined4 *puVar9;
  undefined local_30 [4];
  undefined local_2c [4];
  undefined2 local_28;
  undefined2 local_26;
  undefined2 local_24;
  undefined2 local_22;
  
  puVar4 = _DAT_800bce48;
  if (_DAT_800bce60[1] == 0) {
    uVar7 = 0;
  }
  else {
    *(undefined *)(_DAT_800bce48 + 4) = 0;
    puVar5 = _DAT_800bce48;
    puVar4[1] = 1;
    puVar4[5] = 0;
    *(undefined *)((int)puVar5 + 0x11) = 0;
    *(undefined *)((int)_DAT_800bce48 + 0x12) = 0;
    puVar4 = _DAT_800bce60;
    *_DAT_800bce48 = *_DAT_800bce48 | 9;
    *puVar4 = *puVar4 | 0x10000000;
    _DAT_800bd050 = (undefined4 *)func_0x80027410(0x1894);
    uVar7 = func_0x80027410(0x2000);
    _DAT_800bd050[1] = uVar7;
    uVar7 = func_0x80027410(0x2000);
    puVar6 = _DAT_800bd050;
    _DAT_800bd050[2] = uVar7;
    *(undefined2 *)(puVar6 + 0x15) = 0x140;
    iVar3 = _DAT_800bcd94;
    *puVar6 = 0;
    *(undefined2 *)((int)puVar6 + 0x56) = 0xf0;
    sVar2 = *(short *)(iVar3 + 0xf0);
    puVar6[0x17] = 0;
    puVar6[0x16] = (int)sVar2;
    puVar1 = local_30 + 3;
    uVar8 = (uint)puVar1 & 3;
    *(uint *)(puVar1 + -uVar8) =
         *(uint *)(puVar1 + -uVar8) & -1 << (uVar8 + 1) * 8 | DAT_8011b2c8 >> (3 - uVar8) * 8;
    local_30 = (undefined  [4])DAT_8011b2c8;
    puVar1 = local_2c + 3;
    uVar8 = (uint)puVar1 & 3;
    *(uint *)(puVar1 + -uVar8) =
         *(uint *)(puVar1 + -uVar8) & -1 << (uVar8 + 1) * 8 | DAT_8011b2cc >> (3 - uVar8) * 8;
    local_2c = (undefined  [4])DAT_8011b2cc;
    uVar7 = func_0x80027410(0x28000);
    _DAT_800bd050[0x18] = uVar7;
    func_0x800a84a0(local_30);
    local_30 = (undefined  [4])0x10001e0;
    local_2c = (undefined  [4])0x1000060;
    uVar7 = func_0x80027410(0xc000);
    _DAT_800bd050[0x19] = uVar7;
    func_0x800a84a0(local_30);
    local_28 = 0;
    local_26 = 0;
    local_24 = 0x1e0;
    local_22 = 0xf0;
    func_0x800a8318(&local_28,0,0,0);
    local_28 = 0;
    local_26 = 0x100;
    func_0x800a8318(&local_28,0,0,0);
    func_0x800a8194(0);
    overlay_3_o3_pictures_upload_8011b690();
    puVar6 = _DAT_800bd050;
    uVar8 = _DAT_800bce60[9];
    puVar9 = _DAT_800bd050 + 0x1b;
    _DAT_800bd050[0x1a] = 1;
    puVar6[0x624] = uVar8;
    overlay_3_o3_block_reset_8011b328(puVar9);
    overlay_3_o3_credits_setup_8011b39c(_DAT_800bd050 + 0xd5);
    uVar7 = 0x4000000;
  }
  return uVar7;
}



/* 8011bd94 */
/* upstream candidate. switch dispatch / visible returns 0, 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_3_o3_step_8011bd94(void)

{
  uint *puVar1;
  undefined4 uVar2;
  int iVar3;
  
  puVar1 = _DAT_800bce48;
  switch(*_DAT_800bd050) {
  case 0:
    uVar2 = func_0x80027478(0);
    overlay_3_o3_player_open_8011c05c(_DAT_800bd050[0x16],_DAT_800bd050[0x17],uVar2,0xd740,
                 (int)*(short *)(_DAT_800bd050 + 0x11),(int)*(short *)((int)_DAT_800bd050 + 0x46),
                 (int)*(short *)(_DAT_800bd050 + 0x12),(int)*(short *)((int)_DAT_800bd050 + 0x4a),
                 (int)*(short *)(_DAT_800bd050 + 0x13),(int)*(short *)((int)_DAT_800bd050 + 0x4e),
                 (int)*(short *)(_DAT_800bd050 + 0x14),(int)*(short *)((int)_DAT_800bd050 + 0x52));
    overlay_3_o3_player_request_8011c260();
    *_DAT_800bd050 = 1;
    break;
  case 1:
    if (_DAT_800bce60[1] == 0) {
      _DAT_800bce60[1] = 0;
      iVar3 = overlay_3_o3_player_wait_8011c2f0(1);
      if (iVar3 == 0) {
        if (*(char *)(_DAT_800bd054 + 0xa0) != '\x01') goto LAB_8011bee0;
        uVar2 = 3;
      }
      else {
        uVar2 = 2;
      }
      *_DAT_800bd050 = uVar2;
    }
LAB_8011bee0:
    *(int *)(_DAT_800bd054 + 4) = *(int *)(_DAT_800bd054 + 4) + 1;
    break;
  case 2:
    if ((_DAT_800bce60[0x4b] & 0x40) != 0) {
      *(undefined *)(_DAT_800bd054 + 0xa0) = 1;
    }
    iVar3 = overlay_3_o3_frame_8011cb5c(0);
    if (iVar3 != 0) {
      *_DAT_800bd050 = 3;
    }
    break;
  case 3:
    overlay_3_o3_player_stop_8011c2b4();
    overlay_3_o3_player_first_8011c2d8();
    DAT_8011ea3c = 0;
    DAT_8011ea40 = 0x140;
    DAT_8011ea3e = 0;
    DAT_8011ea42 = 0xf0;
    func_0x800a8318(&DAT_8011ea3c,0,0,0);
    if (_DAT_800bce60[1] != 0) {
      return 0;
    }
    *_DAT_800bd050 = 4;
    break;
  case 4:
    overlay_3_o3_player_first_8011c2d8();
    DAT_8011ea44 = 0;
    DAT_8011ea48 = 0x140;
    DAT_8011ea46 = 0;
    DAT_8011ea4a = 0xf0;
    func_0x800a8318(&DAT_8011ea44,0,0,0);
    *_DAT_800bd050 = 5;
    break;
  case 5:
    *_DAT_800bce60 = *_DAT_800bce60 & 0xefffffff;
    puVar1[1] = 0;
    puVar1[5] = 2;
    *puVar1 = *puVar1 | 5;
    return 1;
  }
  return 0;
}



/* 8011bd9c */
/* unresolved. switch dispatch / visible returns 0, 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_3_entry_8011bd9c(void)

{
  uint *puVar1;
  undefined4 *in_v0;
  undefined4 uVar2;
  int iVar3;
  
  puVar1 = _DAT_800bce48;
  switch(*in_v0) {
  case 0:
    uVar2 = func_0x80027478(0);
    overlay_3_o3_player_open_8011c05c(_DAT_800bd050[0x16],_DAT_800bd050[0x17],uVar2,0xd740,
                 (int)*(short *)(_DAT_800bd050 + 0x11),(int)*(short *)((int)_DAT_800bd050 + 0x46),
                 (int)*(short *)(_DAT_800bd050 + 0x12),(int)*(short *)((int)_DAT_800bd050 + 0x4a),
                 (int)*(short *)(_DAT_800bd050 + 0x13),(int)*(short *)((int)_DAT_800bd050 + 0x4e),
                 (int)*(short *)(_DAT_800bd050 + 0x14),(int)*(short *)((int)_DAT_800bd050 + 0x52));
    overlay_3_o3_player_request_8011c260();
    *_DAT_800bd050 = 1;
    break;
  case 1:
    if (_DAT_800bce60[1] == 0) {
      _DAT_800bce60[1] = 0;
      iVar3 = overlay_3_o3_player_wait_8011c2f0(1);
      if (iVar3 == 0) {
        if (*(char *)(_DAT_800bd054 + 0xa0) != '\x01') goto LAB_8011bee0;
        uVar2 = 3;
      }
      else {
        uVar2 = 2;
      }
      *_DAT_800bd050 = uVar2;
    }
LAB_8011bee0:
    *(int *)(_DAT_800bd054 + 4) = *(int *)(_DAT_800bd054 + 4) + 1;
    break;
  case 2:
    if ((_DAT_800bce60[0x4b] & 0x40) != 0) {
      *(undefined *)(_DAT_800bd054 + 0xa0) = 1;
    }
    iVar3 = overlay_3_o3_frame_8011cb5c(0);
    if (iVar3 != 0) {
      *_DAT_800bd050 = 3;
    }
    break;
  case 3:
    overlay_3_o3_player_stop_8011c2b4();
    overlay_3_o3_player_first_8011c2d8();
    DAT_8011ea3c = 0;
    DAT_8011ea40 = 0x140;
    DAT_8011ea3e = 0;
    DAT_8011ea42 = 0xf0;
    func_0x800a8318(&DAT_8011ea3c,0,0,0);
    if (_DAT_800bce60[1] != 0) {
      return 0;
    }
    *_DAT_800bd050 = 4;
    break;
  case 4:
    overlay_3_o3_player_first_8011c2d8();
    DAT_8011ea44 = 0;
    DAT_8011ea48 = 0x140;
    DAT_8011ea46 = 0;
    DAT_8011ea4a = 0xf0;
    func_0x800a8318(&DAT_8011ea44,0,0,0);
    *_DAT_800bd050 = 5;
    break;
  case 5:
    *_DAT_800bce60 = *_DAT_800bce60 & 0xefffffff;
    puVar1[1] = 0;
    puVar1[5] = 2;
    *puVar1 = *puVar1 | 5;
    return 1;
  }
  return 0;
}


