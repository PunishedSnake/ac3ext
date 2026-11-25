/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 8011c05c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int overlay_3_o3_player_open_8011c05c(undefined4 param_1,undefined4 param_2,int param_3,int param_4,undefined2 param_5,
                undefined2 param_6,undefined2 param_7,undefined2 param_8,undefined2 param_9,
                undefined2 param_10,undefined2 param_11,undefined2 param_12)

{
  int iVar1;
  undefined4 local_28;
  undefined4 local_24;
  uint local_20;
  int local_1c;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 local_12;
  undefined2 local_10;
  undefined2 local_e;
  undefined2 local_c;
  undefined2 local_a;
  
  local_1c = param_3 + 0xd8;
  local_20 = param_4 + 3U & 0xfffffffc;
  iVar1 = local_1c + local_20;
  local_18 = param_5;
  local_16 = param_6;
  local_14 = param_7;
  local_12 = param_8;
  local_10 = param_9;
  local_e = param_10;
  local_c = param_11;
  local_a = param_12;
  _DAT_800bd054 = param_3;
  local_28 = param_2;
  local_24 = param_1;
  overlay_3_o3_player_reset_8011c100(&local_28);
  func_0x8002c6a8(0,0);
  return iVar1;
}



/* 8011c100 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_3_o3_player_reset_8011c100(undefined *param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  puVar1 = _DAT_800bd054;
  *(undefined4 *)(_DAT_800bd054 + 0xcc) = *(undefined4 *)(param_1 + 4);
  *(undefined4 *)(puVar1 + 0xd0) = *(undefined4 *)(param_1 + 8);
  *(undefined4 *)(puVar1 + 0xd4) = *(undefined4 *)(param_1 + 0xc);
  puVar1[0xa1] = *param_1;
  _DAT_800bd054[0x9e] = 0;
  _DAT_800bd054[0x9f] = 0;
  _DAT_800bd054[0xa0] = 0;
  _DAT_800bd054[10] = 0;
  puVar1 = _DAT_800bd054;
  _DAT_800bd054[1] = 0;
  puVar2 = _DAT_800bd054;
  iVar9 = 0;
  *(undefined4 *)(puVar1 + 0xc) = 0;
  *(undefined4 *)(puVar1 + 4) = 0;
  *puVar2 = 0;
  _DAT_800bd054[0x10] = 0;
  puVar1 = _DAT_800bd054;
  iVar8 = 0;
  *(undefined2 *)(_DAT_800bd054 + 8) = 0;
  puVar1[0x10] = 0;
  do {
    iVar4 = 0;
    iVar7 = 0;
    iVar6 = iVar8;
    do {
      iVar5 = 0;
      _DAT_800bd054[iVar6 + 0x12] = 0;
      puVar1 = _DAT_800bd054;
      *(undefined2 *)(_DAT_800bd054 + iVar6 + 0x14) = 0;
      *(undefined2 *)(puVar1 + iVar6 + 0x16) = 0;
      iVar3 = iVar7;
      do {
        *(undefined2 *)(puVar1 + iVar3 + iVar8 + 0x18) = 0xffff;
        iVar5 = iVar5 + 1;
        iVar3 = iVar3 + 2;
      } while (iVar5 < 4);
      iVar7 = iVar7 + 0xe;
      iVar4 = iVar4 + 1;
      iVar6 = iVar6 + 0xe;
    } while (iVar4 < 5);
    iVar9 = iVar9 + 1;
    iVar8 = iVar8 + 0x46;
  } while (iVar9 < 2);
  iVar9 = 0;
  iVar8 = 0;
  do {
    iVar6 = 0;
    do {
      iVar4 = iVar6 + iVar8;
      iVar6 = iVar6 + 1;
      _DAT_800bd054[iVar4 + 0xa2] = 0;
    } while (iVar6 < 0x14);
    iVar9 = iVar9 + 1;
    iVar8 = iVar8 + 0x14;
  } while (iVar9 < 2);
  return;
}



/* 8011c260 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_3_o3_player_request_8011c260(void)

{
  func_0x8002c928(*(undefined4 *)(_DAT_800bd054 + 0xcc),*(undefined4 *)(_DAT_800bd054 + 0xd4),
                  *(undefined4 *)(_DAT_800bd054 + 0xd0),0x2000,overlay_3_o3_player_done_8011c2a0);
  return;
}



/* 8011c2a0 */
/* upstream candidate. body: *(undefined *)(_DAT_800bd054 + 0xa0) = 1; return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_3_o3_player_done_8011c2a0(void)

{
  *(undefined *)(_DAT_800bd054 + 0xa0) = 1;
  return;
}



/* 8011c2b4 */
/* upstream candidate. visible returns 1 / body: func_0x8002c6a8(0,0); return 1; */


undefined4 overlay_3_o3_player_stop_8011c2b4(void)

{
  func_0x8002c6a8(0,0);
  return 1;
}



/* 8011c2d8 */
/* upstream candidate. body: return *(char *)(_DAT_800bd054 + 0x9e) == '\0'; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool overlay_3_o3_player_first_8011c2d8(void)

{
  return *(char *)(_DAT_800bd054 + 0x9e) == '\0';
}



/* 8011c2f0 */
/* upstream candidate. loop / visible returns 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_3_o3_player_wait_8011c2f0(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  int local_18;
  
  if (param_1 == 0) {
    local_18 = 0x78;
    do {
      iVar1 = overlay_3_o3_sector_8011c39c(_DAT_800bd054);
      if (iVar1 != 0) {
        return 1;
      }
      func_0x8002c4dc();
      func_0x800a2098(0);
      local_18 = local_18 + -1;
    } while (-1 < local_18);
    *(undefined *)(_DAT_800bd054 + 0xa0) = 1;
    uVar2 = 1;
  }
  else {
    iVar1 = overlay_3_o3_sector_8011c39c(_DAT_800bd054);
    uVar2 = 1;
    if (iVar1 == 0) {
      uVar2 = 0;
    }
  }
  return uVar2;
}



/* 8011c39c */
/* upstream candidate. switch dispatch / loop */


undefined4 overlay_3_o3_sector_8011c39c(undefined *param_1)

{
  undefined2 *puVar1;
  byte bVar2;
  byte bVar3;
  char cVar4;
  short sVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  undefined4 *puVar10;
  int iVar11;
  int iVar12;
  short sVar13;
  uint uVar14;
  undefined4 *local_18;
  int local_14;
  
  iVar6 = func_0x8002b9ec(&local_18,&local_14);
  uVar7 = 0;
  if (iVar6 == 0) {
    if (*(short *)(local_14 + 6) == 0) {
      param_1[0xa0] = 1;
    }
    bVar2 = *(byte *)(local_14 + 0xc);
    bVar3 = *(byte *)(local_14 + 0x13);
    uVar14 = (uint)*(byte *)(local_14 + 0xf);
    cVar4 = *(char *)(local_14 + 0xd);
    if (uVar14 == 0) {
      iVar6 = 0;
      puVar10 = local_18 + 5;
      do {
        if (*(ushort *)puVar10 != 0) {
          *(ushort *)puVar10 = *(ushort *)puVar10 | 0x8000;
        }
        iVar6 = iVar6 + 1;
        puVar10 = (undefined4 *)((int)puVar10 + 2);
      } while (iVar6 < 0x100);
    }
    else {
      iVar6 = 0;
      puVar10 = local_18;
      do {
        iVar12 = iVar6 + ((iVar6 / 0x23d) * 0x10000 >> 0x10);
        iVar6 = iVar6 + 1;
        *puVar10 = local_18[iVar12];
        puVar10 = puVar10 + 1;
      } while (iVar6 < 0x1426);
    }
    if (uVar14 == (bVar3 & 0xf) + 7) {
      param_1[0x9e] = param_1[0x9e] == '\0';
      iVar6 = 0;
      if (cVar4 == '\x01') {
        param_1[0x9e] = 0;
      }
      iVar12 = 0;
      do {
        param_1[iVar12 + (uint)(byte)param_1[0x9e] * 0x46 + 0x12] = 0;
        iVar11 = 0;
        *(undefined2 *)(param_1 + iVar12 + (uint)(byte)param_1[0x9e] * 0x46 + 0x14) = 0xffff;
        *(undefined2 *)(param_1 + iVar12 + (uint)(byte)param_1[0x9e] * 0x46 + 0x16) = 0xffff;
        iVar9 = iVar12;
        do {
          iVar11 = iVar11 + 1;
          iVar8 = iVar9 + (uint)(byte)param_1[0x9e] * 0x46;
          iVar9 = iVar9 + 2;
          *(undefined2 *)(param_1 + iVar8 + 0x18) = 0;
        } while (iVar11 < 4);
        iVar6 = iVar6 + 1;
        iVar12 = iVar12 + 0xe;
      } while (iVar6 < 5);
    }
    switch(uVar14) {
    case 2:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xb1] = *(byte *)(local_14 + 0x13) >> 4;
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xb5] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 3:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xb0] = *(byte *)(local_14 + 0x13) >> 4;
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xb4] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 4:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xaf] = *(byte *)(local_14 + 0x13) >> 4;
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xb3] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 5:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xae] = *(byte *)(local_14 + 0x13) >> 4;
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xb2] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 6:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xad] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 7:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xac] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 8:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xab] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 9:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xaa] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 10:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xa9] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 0xb:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xa8] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 0xc:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xa7] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 0xd:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xa6] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 0xe:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xa5] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 0xf:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xa4] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 0x10:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xa3] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 0x11:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xa2] = *(byte *)(local_14 + 0x13) >> 4;
    }
    if ((*(byte *)(local_14 + 0x10) & 0xf) == 1) {
      iVar9 = 0;
      iVar12 = (uint)(*(byte *)(local_14 + 0x10) >> 4) * 0xe;
      param_1[iVar12 + (uint)(byte)param_1[0x9e] * 0x46 + 0x12] = *(byte *)(local_14 + 0x11) & 0xf;
      *(undefined2 *)(param_1 + iVar12 + (uint)(byte)param_1[0x9e] * 0x46 + 0x14) =
           *(undefined2 *)(local_14 + 0x14);
      *(undefined2 *)(param_1 + iVar12 + (uint)(byte)param_1[0x9e] * 0x46 + 0x16) =
           *(undefined2 *)(local_14 + 0x16);
      iVar6 = local_14;
      do {
        puVar1 = (undefined2 *)(iVar6 + 0x18);
        iVar6 = iVar6 + 2;
        iVar9 = iVar9 + 1;
        *(undefined2 *)(param_1 + iVar12 + (uint)(byte)param_1[0x9e] * 0x46 + 0x18) = *puVar1;
        iVar12 = iVar12 + 2;
      } while (iVar9 < 4);
    }
    if ((bVar2 & 0xf) == 0) {
      if (uVar14 == 0) {
        DAT_8011ea4c = 0;
        DAT_8011ea50 = 0x100;
        DAT_8011ea52 = 1;
        DAT_8011ea4e = 0x1ff;
        if (param_1[0x9e] == '\0') {
          DAT_8011ea4e = 0x1fe;
        }
      }
      else {
        sVar13 = 0x200;
        if (param_1[0x9e] == '\0') {
          sVar13 = 0x140;
        }
        iVar12 = uVar14 - 1;
        iVar6 = iVar12;
        if (iVar12 < 0) {
          iVar6 = uVar14 + 2;
        }
        sVar5 = (short)(iVar6 >> 2);
        (&DAT_8011ea4c)[uVar14 * 4] = sVar13 + ((short)iVar12 + sVar5 * -4 + -3) * -0x28;
        (&DAT_8011ea4e)[uVar14 * 4] = (sVar5 + -1) * -0xf0;
        (&DAT_8011ea50)[uVar14 * 4] = 0x28;
        (&DAT_8011ea52)[uVar14 * 4] = 0xf0;
      }
      *(undefined4 **)(uVar14 * 4 + -0x7fee1564) = local_18 + 5;
      func_0x800a8440(&DAT_8011ea4c + uVar14 * 4);
    }
    if (bVar2 >> 4 == 1) {
      if (cVar4 == '\x01') {
        *param_1 = 2;
      }
      else {
        *param_1 = 1;
      }
    }
    func_0x8002bbe0(local_14);
    uVar7 = 1;
  }
  return uVar7;
}



/* 8011cb5c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool overlay_3_o3_frame_8011cb5c(void)

{
  int *piVar1;
  undefined4 *puVar2;
  char *pcVar3;
  byte bVar4;
  byte bVar5;
  short sVar6;
  ushort uVar7;
  short sVar8;
  ushort uVar9;
  ushort uVar10;
  int iVar11;
  char *pcVar12;
  uint *puVar13;
  uint uVar14;
  uint *puVar15;
  int iVar16;
  int iVar17;
  undefined4 uVar18;
  
  if (*_DAT_800bd054 != '\0') {
    if (*_DAT_800bd054 == '\x01') {
      _DAT_800bd054[0x9f] = _DAT_800bd054[0x9f] ^ 1;
      *(short *)(_DAT_800bd054 + 8) = *(short *)(_DAT_800bd054 + 8) + 1;
    }
    else {
      _DAT_800bd054[0x9f] = '\0';
      pcVar3 = _DAT_800bd054;
      *(undefined2 *)(_DAT_800bd054 + 8) = 0;
      pcVar3[1] = '\x01';
      *(undefined4 *)(_DAT_800bd050 + 0x1890) = *(undefined4 *)(_DAT_800bce60 + 0x24);
    }
    pcVar3 = _DAT_800bd054;
    *_DAT_800bd054 = '\0';
    pcVar12 = _DAT_800bd054;
    *(undefined4 *)(pcVar3 + 4) = 0;
    pcVar12[0x10] = '\0';
    _DAT_800bd054[10] = '\0';
  }
  pcVar3 = _DAT_800bd054;
  iVar11 = _DAT_800bd050;
  iVar17 = _DAT_800bce60;
  if (_DAT_800bd054[1] == '\x01') {
    piVar1 = (int *)(_DAT_800bd050 + 0x1890);
    uVar18 = *(undefined4 *)(_DAT_800bd050 + 0x3c);
    *(int *)(_DAT_800bd050 + 0x350) = *(int *)(_DAT_800bce60 + 0x24) - *piVar1;
    *(int *)(iVar11 + 0x188c) = *(int *)(iVar17 + 0x24) - *piVar1;
    uVar18 = overlay_3_o3_cue_8011d474(pcVar3,uVar18,*(undefined4 *)(iVar11 + 0x40));
    puVar2 = (undefined4 *)(_DAT_800bd050 + 0x40);
    iVar17 = _DAT_800bd050 + 0x6c;
    *(undefined4 *)(_DAT_800bd050 + 0x3c) = uVar18;
    puVar13 = (uint *)overlay_3_o3_trail_8011d8f4(iVar17,*puVar2);
    iVar17 = _DAT_800bd050;
    piVar1 = (int *)(_DAT_800bd050 + 0xde0);
    *(uint **)(_DAT_800bd050 + 0x3c) = puVar13;
    iVar11 = _DAT_800bd050;
    if (*piVar1 < 0xbe) {
      if (*(short *)(_DAT_800bd054 + 8) < 0x17) {
        sVar6 = *(short *)(iVar17 + 0x894);
        uVar7 = *(ushort *)(iVar17 + 0xde0);
        sVar8 = *(short *)(iVar17 + 0x108c);
        uVar9 = *(ushort *)(iVar17 + 0x1332);
        bVar5 = *(byte *)(iVar17 + 0x1488);
        bVar4 = *(byte *)(iVar17 + 0x15db);
        uVar10 = *(ushort *)(iVar17 + 0x187e);
        puVar13[1] = 0x66808080;
        puVar13[2] = (uint)uVar7 << 0x10 | (int)sVar6;
        puVar13[3] = (uint)bVar4 << 8 | 0x78140000 | (uint)bVar5;
        puVar13[4] = (uint)uVar9 << 0x10 | (int)sVar8;
        *puVar13 = **(uint **)(iVar17 + 0x40) | 0x4000000;
        **(uint **)(iVar17 + 0x40) = (uint)puVar13 & 0xffffff;
        *(undefined *)((int)puVar13 + 0x17) = 1;
        iVar17 = _DAT_800bd050;
        puVar13[6] = uVar10 & 0x9ff | 0xe1000200;
        puVar13[5] = puVar13[5] & 0xff000000 | **(uint **)(iVar17 + 0x40) & 0xffffff;
        **(uint **)(iVar17 + 0x40) =
             **(uint **)(iVar17 + 0x40) & 0xff000000 | (uint)(puVar13 + 5) & 0xffffff;
        sVar6 = *(short *)(iVar17 + 0x898);
        uVar7 = *(ushort *)(iVar17 + 0xde4);
        sVar8 = *(short *)(iVar17 + 0x108e);
        uVar9 = *(ushort *)(iVar17 + 0x1334);
        bVar5 = *(byte *)(iVar17 + 0x1489);
        bVar4 = *(byte *)(iVar17 + 0x15dc);
        uVar10 = *(ushort *)(iVar17 + 0x1880);
        puVar13[8] = 0x66808080;
        puVar13[9] = (uint)uVar7 << 0x10 | (int)sVar6;
        puVar13[10] = (uint)bVar4 << 8 | 0x78140000 | (uint)bVar5;
        puVar13[0xb] = (uint)uVar9 << 0x10 | (int)sVar8;
        puVar13[7] = **(uint **)(iVar17 + 0x40) | 0x4000000;
        **(uint **)(iVar17 + 0x40) = (uint)(puVar13 + 7) & 0xffffff;
        *(undefined *)((int)puVar13 + 0x33) = 1;
        iVar17 = _DAT_800bd050;
        puVar13[0xd] = uVar10 & 0x9ff | 0xe1000200;
        puVar13[0xc] = puVar13[0xc] & 0xff000000 | **(uint **)(iVar17 + 0x40) & 0xffffff;
        puVar15 = *(uint **)(iVar17 + 0x40);
        uVar14 = *puVar15;
      }
      else {
        iVar16 = *(int *)(_DAT_800bd054 + 4);
        if (0x7f < iVar16) {
          if (iVar16 - 200U < 0x40) {
            uVar14 = (iVar16 - 200U) * 2;
          }
          else {
            uVar14 = 0x80;
            if (0x2c7 < iVar16 - 0x108U) {
              if (iVar16 - 0x3d0U < 0x40) {
                uVar14 = (iVar16 - 0x3d0U) * -2 - 0x80;
              }
              else {
                uVar14 = 0;
              }
            }
          }
          uVar14 = uVar14 & 0xff;
          sVar6 = *(short *)(_DAT_800bd050 + 0x89c);
          sVar8 = *(short *)(_DAT_800bd050 + 0x1090);
          uVar7 = *(ushort *)(_DAT_800bd050 + 0x1336);
          bVar5 = *(byte *)(_DAT_800bd050 + 0x148a);
          bVar4 = *(byte *)(_DAT_800bd050 + 0x15dd);
          uVar9 = *(ushort *)(_DAT_800bd050 + 0x1882);
          puVar13[1] = uVar14 << 0x10 | uVar14 << 8 | 0x66000000 | uVar14;
          puVar13[2] = (int)sVar6 | 0x1900000;
          puVar13[3] = (uint)bVar4 << 8 | 0x78140000 | (uint)bVar5;
          puVar13[4] = (uint)uVar7 << 0x10 | (int)sVar8;
          *puVar13 = **(uint **)(iVar11 + 0x40) | 0x4000000;
          puVar15 = puVar13 + 5;
          **(uint **)(iVar11 + 0x40) = (uint)puVar13 & 0xffffff;
          *(undefined *)((int)puVar13 + 0x17) = 1;
          iVar17 = _DAT_800bd050;
          puVar13[6] = uVar9 & 0x9ff | 0xe1000200;
          *puVar15 = *puVar15 & 0xff000000 | **(uint **)(iVar17 + 0x40) & 0xffffff;
          **(uint **)(iVar17 + 0x40) =
               **(uint **)(iVar17 + 0x40) & 0xff000000 | (uint)puVar15 & 0xffffff;
          *(uint **)(iVar17 + 0x3c) = puVar13 + 7;
          goto LAB_8011d1fc;
        }
        sVar6 = *(short *)(iVar17 + 0x108c);
        uVar7 = *(ushort *)(iVar17 + 0x1332);
        bVar5 = *(byte *)(iVar17 + 0x1488);
        bVar4 = *(byte *)(iVar17 + 0x15db);
        uVar9 = *(ushort *)(iVar17 + 0x187e);
        uVar14 = -(uint)(byte)_DAT_800bd054[4] - 0x80 & 0xff;
        uVar14 = uVar14 << 0x10 | uVar14 << 8 | 0x66000000 | uVar14;
        puVar13[2] = (uint)*(ushort *)(iVar17 + 0xde0) << 0x10 | (int)*(short *)(iVar17 + 0x894);
        puVar13[3] = (uint)bVar4 << 8 | 0x78140000 | (uint)bVar5;
        puVar13[1] = uVar14;
        puVar13[4] = (uint)uVar7 << 0x10 | (int)sVar6;
        *puVar13 = **(uint **)(iVar17 + 0x40) | 0x4000000;
        **(uint **)(iVar17 + 0x40) = (uint)puVar13 & 0xffffff;
        *(undefined *)((int)puVar13 + 0x17) = 1;
        iVar17 = _DAT_800bd050;
        puVar13[6] = uVar9 & 0x9ff | 0xe1000200;
        puVar13[5] = puVar13[5] & 0xff000000 | **(uint **)(iVar17 + 0x40) & 0xffffff;
        **(uint **)(iVar17 + 0x40) =
             **(uint **)(iVar17 + 0x40) & 0xff000000 | (uint)(puVar13 + 5) & 0xffffff;
        sVar6 = *(short *)(iVar17 + 0x898);
        uVar7 = *(ushort *)(iVar17 + 0xde4);
        sVar8 = *(short *)(iVar17 + 0x108e);
        uVar9 = *(ushort *)(iVar17 + 0x1334);
        bVar5 = *(byte *)(iVar17 + 0x1489);
        bVar4 = *(byte *)(iVar17 + 0x15dc);
        uVar10 = *(ushort *)(iVar17 + 0x1880);
        puVar13[8] = uVar14;
        puVar13[9] = (uint)uVar7 << 0x10 | (int)sVar6;
        puVar13[10] = (uint)bVar4 << 8 | 0x78140000 | (uint)bVar5;
        puVar13[0xb] = (uint)uVar9 << 0x10 | (int)sVar8;
        puVar13[7] = **(uint **)(iVar17 + 0x40) | 0x4000000;
        **(uint **)(iVar17 + 0x40) = (uint)(puVar13 + 7) & 0xffffff;
        *(undefined *)((int)puVar13 + 0x33) = 1;
        iVar17 = _DAT_800bd050;
        puVar13[0xd] = uVar10 & 0x9ff | 0xe1000200;
        puVar13[0xc] = puVar13[0xc] & 0xff000000 | **(uint **)(iVar17 + 0x40) & 0xffffff;
        puVar15 = *(uint **)(iVar17 + 0x40);
        uVar14 = *puVar15;
      }
      *puVar15 = uVar14 & 0xff000000 | (uint)(puVar13 + 0xc) & 0xffffff;
      *(uint **)(iVar17 + 0x3c) = puVar13 + 0xe;
    }
    else {
      uVar18 = overlay_3_credits_scroll_and_draw_8011e474(iVar17 + 0x354,*(undefined4 *)(iVar17 + 0x40),puVar13);
      *(undefined4 *)(_DAT_800bd050 + 0x3c) = uVar18;
    }
LAB_8011d1fc:
    iVar17 = _DAT_800bd050;
    if (*(short *)(_DAT_800bd054 + 8) != 0) goto LAB_8011d428;
    puVar13 = *(uint **)(_DAT_800bd050 + 0x3c);
    if (0x7f < *(int *)(_DAT_800bd054 + 4)) goto LAB_8011d428;
    bVar5 = _DAT_800bd054[4];
    puVar13[4] = 0x140100;
    puVar13[2] = 0xc80020;
    puVar13[3] = 0x78141400;
    uVar14 = -(uint)bVar5 - 0x80 & 0xff;
    puVar13[1] = uVar14 << 0x10 | uVar14 << 8 | 0x66000000 | uVar14;
    *puVar13 = **(uint **)(iVar17 + 0x40) | 0x4000000;
    puVar15 = puVar13 + 5;
    **(uint **)(iVar17 + 0x40) = (uint)puVar13 & 0xffffff;
    *(undefined *)((int)puVar13 + 0x17) = 1;
    iVar17 = _DAT_800bd050;
    puVar13[6] = 0xe100002f;
    *puVar15 = *puVar15 & 0xff000000 | **(uint **)(iVar17 + 0x40) & 0xffffff;
    puVar13 = *(uint **)(iVar17 + 0x40);
    uVar14 = *puVar13 & 0xff000000 | (uint)puVar15 & 0xffffff;
  }
  else {
    puVar13 = *(uint **)(_DAT_800bd050 + 0x3c);
    if (*(int *)(_DAT_800bd054 + 4) - 0xb4U < 0x80) {
      uVar14 = (byte)_DAT_800bd054[4] + 0x4c & 0xff;
      puVar13[1] = uVar14 << 0x10 | uVar14 << 8 | 0x66000000 | uVar14;
    }
    else {
      if (*(int *)(_DAT_800bd054 + 4) < 0x134) {
        uVar14 = 0x66000000;
      }
      else {
        uVar14 = 0x66808080;
      }
      puVar13[1] = uVar14;
    }
    puVar13[2] = 0xc80020;
    puVar13[3] = 0x78141400;
    puVar13[4] = 0x140100;
    iVar17 = _DAT_800bd050;
    *puVar13 = **(uint **)(_DAT_800bd050 + 0x40) | 0x4000000;
    puVar15 = puVar13 + 5;
    **(uint **)(iVar17 + 0x40) = (uint)puVar13 & 0xffffff;
    *(undefined *)((int)puVar13 + 0x17) = 1;
    iVar17 = _DAT_800bd050;
    puVar13[6] = 0xe100002f;
    *puVar15 = *puVar15 & 0xff000000 | **(uint **)(iVar17 + 0x40) & 0xffffff;
    puVar13 = *(uint **)(iVar17 + 0x40);
    uVar14 = *puVar13 & 0xff000000 | (uint)puVar15 & 0xffffff;
  }
  *puVar13 = uVar14;
  *(uint **)(iVar17 + 0x3c) = puVar15 + 2;
LAB_8011d428:
  overlay_3_o3_sector_8011c39c(_DAT_800bd054);
  pcVar3 = _DAT_800bd054 + 0xa0;
  *(int *)(_DAT_800bd054 + 4) = *(int *)(_DAT_800bd054 + 4) + 1;
  return *pcVar3 == '\x01';
}



/* 8011cb64 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool overlay_3_entry_8011cb64(int param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  char *pcVar3;
  byte bVar4;
  byte bVar5;
  short sVar6;
  ushort uVar7;
  short sVar8;
  ushort uVar9;
  ushort uVar10;
  int iVar11;
  undefined *puVar12;
  undefined *puVar13;
  uint *puVar14;
  uint uVar15;
  char *in_v1;
  uint *puVar16;
  int iVar17;
  int iVar18;
  undefined4 uVar19;
  
  if (*in_v1 != '\0') {
    if (*in_v1 == '\x01') {
      in_v1[0x9f] = in_v1[0x9f] ^ 1;
      *(short *)(*(int *)(param_1 + -0x2fac) + 8) = *(short *)(*(int *)(param_1 + -0x2fac) + 8) + 1;
    }
    else {
      in_v1[0x9f] = '\0';
      iVar18 = *(int *)(param_1 + -0x2fac);
      *(undefined2 *)(iVar18 + 8) = 0;
      *(undefined *)(iVar18 + 1) = 1;
      *(undefined4 *)(_DAT_800bd050 + 0x1890) = *(undefined4 *)(_DAT_800bce60 + 0x24);
    }
    puVar12 = _DAT_800bd054;
    *_DAT_800bd054 = 0;
    puVar13 = _DAT_800bd054;
    *(undefined4 *)(puVar12 + 4) = 0;
    puVar13[0x10] = 0;
    _DAT_800bd054[10] = 0;
  }
  puVar12 = _DAT_800bd054;
  iVar11 = _DAT_800bd050;
  iVar18 = _DAT_800bce60;
  if (_DAT_800bd054[1] == '\x01') {
    piVar1 = (int *)(_DAT_800bd050 + 0x1890);
    uVar19 = *(undefined4 *)(_DAT_800bd050 + 0x3c);
    *(int *)(_DAT_800bd050 + 0x350) = *(int *)(_DAT_800bce60 + 0x24) - *piVar1;
    *(int *)(iVar11 + 0x188c) = *(int *)(iVar18 + 0x24) - *piVar1;
    uVar19 = overlay_3_o3_cue_8011d474(puVar12,uVar19,*(undefined4 *)(iVar11 + 0x40));
    puVar2 = (undefined4 *)(_DAT_800bd050 + 0x40);
    iVar18 = _DAT_800bd050 + 0x6c;
    *(undefined4 *)(_DAT_800bd050 + 0x3c) = uVar19;
    puVar14 = (uint *)overlay_3_o3_trail_8011d8f4(iVar18,*puVar2);
    iVar18 = _DAT_800bd050;
    piVar1 = (int *)(_DAT_800bd050 + 0xde0);
    *(uint **)(_DAT_800bd050 + 0x3c) = puVar14;
    iVar11 = _DAT_800bd050;
    if (*piVar1 < 0xbe) {
      if (*(short *)(_DAT_800bd054 + 8) < 0x17) {
        sVar6 = *(short *)(iVar18 + 0x894);
        uVar7 = *(ushort *)(iVar18 + 0xde0);
        sVar8 = *(short *)(iVar18 + 0x108c);
        uVar9 = *(ushort *)(iVar18 + 0x1332);
        bVar5 = *(byte *)(iVar18 + 0x1488);
        bVar4 = *(byte *)(iVar18 + 0x15db);
        uVar10 = *(ushort *)(iVar18 + 0x187e);
        puVar14[1] = 0x66808080;
        puVar14[2] = (uint)uVar7 << 0x10 | (int)sVar6;
        puVar14[3] = (uint)bVar4 << 8 | 0x78140000 | (uint)bVar5;
        puVar14[4] = (uint)uVar9 << 0x10 | (int)sVar8;
        *puVar14 = **(uint **)(iVar18 + 0x40) | 0x4000000;
        **(uint **)(iVar18 + 0x40) = (uint)puVar14 & 0xffffff;
        *(undefined *)((int)puVar14 + 0x17) = 1;
        iVar18 = _DAT_800bd050;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
        puVar14[6] = uVar10 & 0x9ff | 0xe1000200;
                    /* Probable PsyQ macro: addPrim(). */
        puVar14[5] = puVar14[5] & 0xff000000 | **(uint **)(iVar18 + 0x40) & 0xffffff;
        **(uint **)(iVar18 + 0x40) =
             **(uint **)(iVar18 + 0x40) & 0xff000000 | (uint)(puVar14 + 5) & 0xffffff;
        sVar6 = *(short *)(iVar18 + 0x898);
        uVar7 = *(ushort *)(iVar18 + 0xde4);
        sVar8 = *(short *)(iVar18 + 0x108e);
        uVar9 = *(ushort *)(iVar18 + 0x1334);
        bVar5 = *(byte *)(iVar18 + 0x1489);
        bVar4 = *(byte *)(iVar18 + 0x15dc);
        uVar10 = *(ushort *)(iVar18 + 0x1880);
        puVar14[8] = 0x66808080;
        puVar14[9] = (uint)uVar7 << 0x10 | (int)sVar6;
        puVar14[10] = (uint)bVar4 << 8 | 0x78140000 | (uint)bVar5;
        puVar14[0xb] = (uint)uVar9 << 0x10 | (int)sVar8;
        puVar14[7] = **(uint **)(iVar18 + 0x40) | 0x4000000;
        **(uint **)(iVar18 + 0x40) = (uint)(puVar14 + 7) & 0xffffff;
        *(undefined *)((int)puVar14 + 0x33) = 1;
        iVar18 = _DAT_800bd050;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
        puVar14[0xd] = uVar10 & 0x9ff | 0xe1000200;
                    /* Probable PsyQ macro: addPrim(). */
        puVar14[0xc] = puVar14[0xc] & 0xff000000 | **(uint **)(iVar18 + 0x40) & 0xffffff;
        puVar16 = *(uint **)(iVar18 + 0x40);
        uVar15 = *puVar16;
      }
      else {
        iVar17 = *(int *)(_DAT_800bd054 + 4);
        if (0x7f < iVar17) {
          if (iVar17 - 200U < 0x40) {
            uVar15 = (iVar17 - 200U) * 2;
          }
          else {
            uVar15 = 0x80;
            if (0x2c7 < iVar17 - 0x108U) {
              if (iVar17 - 0x3d0U < 0x40) {
                uVar15 = (iVar17 - 0x3d0U) * -2 - 0x80;
              }
              else {
                uVar15 = 0;
              }
            }
          }
          uVar15 = uVar15 & 0xff;
          sVar6 = *(short *)(_DAT_800bd050 + 0x89c);
          sVar8 = *(short *)(_DAT_800bd050 + 0x1090);
          uVar7 = *(ushort *)(_DAT_800bd050 + 0x1336);
          bVar5 = *(byte *)(_DAT_800bd050 + 0x148a);
          bVar4 = *(byte *)(_DAT_800bd050 + 0x15dd);
          uVar9 = *(ushort *)(_DAT_800bd050 + 0x1882);
          puVar14[1] = uVar15 << 0x10 | uVar15 << 8 | 0x66000000 | uVar15;
          puVar14[2] = (int)sVar6 | 0x1900000;
          puVar14[3] = (uint)bVar4 << 8 | 0x78140000 | (uint)bVar5;
          puVar14[4] = (uint)uVar7 << 0x10 | (int)sVar8;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
          *puVar14 = **(uint **)(iVar11 + 0x40) | 0x4000000;
          puVar16 = puVar14 + 5;
          **(uint **)(iVar11 + 0x40) = (uint)puVar14 & 0xffffff;
          *(undefined *)((int)puVar14 + 0x17) = 1;
          iVar18 = _DAT_800bd050;
          puVar14[6] = uVar9 & 0x9ff | 0xe1000200;
                    /* Probable PsyQ macro: addPrim(). */
          *puVar16 = *puVar16 & 0xff000000 | **(uint **)(iVar18 + 0x40) & 0xffffff;
          **(uint **)(iVar18 + 0x40) =
               **(uint **)(iVar18 + 0x40) & 0xff000000 | (uint)puVar16 & 0xffffff;
          *(uint **)(iVar18 + 0x3c) = puVar14 + 7;
          goto LAB_8011d1fc;
        }
        sVar6 = *(short *)(iVar18 + 0x108c);
        uVar7 = *(ushort *)(iVar18 + 0x1332);
        bVar5 = *(byte *)(iVar18 + 0x1488);
        bVar4 = *(byte *)(iVar18 + 0x15db);
        uVar9 = *(ushort *)(iVar18 + 0x187e);
        uVar15 = -(uint)(byte)_DAT_800bd054[4] - 0x80 & 0xff;
        uVar15 = uVar15 << 0x10 | uVar15 << 8 | 0x66000000 | uVar15;
        puVar14[2] = (uint)*(ushort *)(iVar18 + 0xde0) << 0x10 | (int)*(short *)(iVar18 + 0x894);
        puVar14[3] = (uint)bVar4 << 8 | 0x78140000 | (uint)bVar5;
        puVar14[1] = uVar15;
        puVar14[4] = (uint)uVar7 << 0x10 | (int)sVar6;
        *puVar14 = **(uint **)(iVar18 + 0x40) | 0x4000000;
        **(uint **)(iVar18 + 0x40) = (uint)puVar14 & 0xffffff;
        *(undefined *)((int)puVar14 + 0x17) = 1;
        iVar18 = _DAT_800bd050;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
        puVar14[6] = uVar9 & 0x9ff | 0xe1000200;
                    /* Probable PsyQ macro: addPrim(). */
        puVar14[5] = puVar14[5] & 0xff000000 | **(uint **)(iVar18 + 0x40) & 0xffffff;
        **(uint **)(iVar18 + 0x40) =
             **(uint **)(iVar18 + 0x40) & 0xff000000 | (uint)(puVar14 + 5) & 0xffffff;
        sVar6 = *(short *)(iVar18 + 0x898);
        uVar7 = *(ushort *)(iVar18 + 0xde4);
        sVar8 = *(short *)(iVar18 + 0x108e);
        uVar9 = *(ushort *)(iVar18 + 0x1334);
        bVar5 = *(byte *)(iVar18 + 0x1489);
        bVar4 = *(byte *)(iVar18 + 0x15dc);
        uVar10 = *(ushort *)(iVar18 + 0x1880);
        puVar14[8] = uVar15;
        puVar14[9] = (uint)uVar7 << 0x10 | (int)sVar6;
        puVar14[10] = (uint)bVar4 << 8 | 0x78140000 | (uint)bVar5;
        puVar14[0xb] = (uint)uVar9 << 0x10 | (int)sVar8;
        puVar14[7] = **(uint **)(iVar18 + 0x40) | 0x4000000;
        **(uint **)(iVar18 + 0x40) = (uint)(puVar14 + 7) & 0xffffff;
        *(undefined *)((int)puVar14 + 0x33) = 1;
        iVar18 = _DAT_800bd050;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
        puVar14[0xd] = uVar10 & 0x9ff | 0xe1000200;
                    /* Probable PsyQ macro: addPrim(). */
        puVar14[0xc] = puVar14[0xc] & 0xff000000 | **(uint **)(iVar18 + 0x40) & 0xffffff;
        puVar16 = *(uint **)(iVar18 + 0x40);
        uVar15 = *puVar16;
      }
      *puVar16 = uVar15 & 0xff000000 | (uint)(puVar14 + 0xc) & 0xffffff;
      *(uint **)(iVar18 + 0x3c) = puVar14 + 0xe;
    }
    else {
      uVar19 = overlay_3_credits_scroll_and_draw_8011e474(iVar18 + 0x354,*(undefined4 *)(iVar18 + 0x40),puVar14);
      *(undefined4 *)(_DAT_800bd050 + 0x3c) = uVar19;
    }
LAB_8011d1fc:
    iVar18 = _DAT_800bd050;
    if (*(short *)(_DAT_800bd054 + 8) != 0) goto LAB_8011d428;
    puVar14 = *(uint **)(_DAT_800bd050 + 0x3c);
    if (0x7f < *(int *)(_DAT_800bd054 + 4)) goto LAB_8011d428;
    bVar5 = _DAT_800bd054[4];
    puVar14[4] = 0x140100;
    puVar14[2] = 0xc80020;
    puVar14[3] = 0x78141400;
    uVar15 = -(uint)bVar5 - 0x80 & 0xff;
    puVar14[1] = uVar15 << 0x10 | uVar15 << 8 | 0x66000000 | uVar15;
    *puVar14 = **(uint **)(iVar18 + 0x40) | 0x4000000;
    puVar16 = puVar14 + 5;
    **(uint **)(iVar18 + 0x40) = (uint)puVar14 & 0xffffff;
    *(undefined *)((int)puVar14 + 0x17) = 1;
    iVar18 = _DAT_800bd050;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    puVar14[6] = 0xe100002f;
                    /* Probable PsyQ macro: addPrim(). */
    *puVar16 = *puVar16 & 0xff000000 | **(uint **)(iVar18 + 0x40) & 0xffffff;
    puVar14 = *(uint **)(iVar18 + 0x40);
    uVar15 = *puVar14 & 0xff000000 | (uint)puVar16 & 0xffffff;
  }
  else {
    puVar14 = *(uint **)(_DAT_800bd050 + 0x3c);
    if (*(int *)(_DAT_800bd054 + 4) - 0xb4U < 0x80) {
      uVar15 = (byte)_DAT_800bd054[4] + 0x4c & 0xff;
      puVar14[1] = uVar15 << 0x10 | uVar15 << 8 | 0x66000000 | uVar15;
    }
    else {
      if (*(int *)(_DAT_800bd054 + 4) < 0x134) {
        uVar15 = 0x66000000;
      }
      else {
        uVar15 = 0x66808080;
      }
      puVar14[1] = uVar15;
    }
    puVar14[2] = 0xc80020;
    puVar14[3] = 0x78141400;
    puVar14[4] = 0x140100;
    iVar18 = _DAT_800bd050;
    *puVar14 = **(uint **)(_DAT_800bd050 + 0x40) | 0x4000000;
    puVar16 = puVar14 + 5;
    **(uint **)(iVar18 + 0x40) = (uint)puVar14 & 0xffffff;
    *(undefined *)((int)puVar14 + 0x17) = 1;
    iVar18 = _DAT_800bd050;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    puVar14[6] = 0xe100002f;
                    /* Probable PsyQ macro: addPrim(). */
    *puVar16 = *puVar16 & 0xff000000 | **(uint **)(iVar18 + 0x40) & 0xffffff;
    puVar14 = *(uint **)(iVar18 + 0x40);
    uVar15 = *puVar14 & 0xff000000 | (uint)puVar16 & 0xffffff;
  }
  *puVar14 = uVar15;
  *(uint **)(iVar18 + 0x3c) = puVar16 + 2;
LAB_8011d428:
  overlay_3_o3_sector_8011c39c(_DAT_800bd054);
  pcVar3 = _DAT_800bd054 + 0xa0;
  *(int *)(_DAT_800bd054 + 4) = *(int *)(_DAT_800bd054 + 4) + 1;
  return *pcVar3 == '\x01';
}



/* 8011d474 */
/* upstream candidate. visible returns param_2 */


undefined4 overlay_3_o3_cue_8011d474(int param_1,undefined4 param_2)

{
  undefined uVar1;
  byte bVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar3 = param_1 + (uint)*(byte *)(param_1 + 0x9f) * 0x46 + (uint)*(byte *)(param_1 + 0x10) * 0xe;
  if (*(int *)(param_1 + 4) == (int)*(short *)(iVar3 + 0x16) + (int)*(short *)(iVar3 + 0x1e)) {
    *(undefined *)(param_1 + 10) = 0;
    *(undefined4 *)(param_1 + 0xc) = 0;
    *(char *)(param_1 + 0x10) = *(char *)(param_1 + 0x10) + '\x01';
  }
  iVar3 = param_1 + (uint)*(byte *)(param_1 + 0x9f) * 0x46 + (uint)*(byte *)(param_1 + 0x10) * 0xe;
  if (*(int *)(param_1 + 4) == (int)*(short *)(iVar3 + 0x14)) {
    uVar1 = *(undefined *)(iVar3 + 0x12);
    *(undefined4 *)(param_1 + 0xc) = 0;
    *(undefined *)(param_1 + 10) = uVar1;
  }
  bVar2 = *(byte *)(param_1 + 10);
  if (bVar2 != 1) {
    if (bVar2 < 2) {
      if (bVar2 != 0) {
        return param_2;
      }
      uVar4 = overlay_3_o3_movie_tiles_8011d59c(param_1);
      return uVar4;
    }
    if (5 < bVar2) {
      return param_2;
    }
  }
  uVar4 = overlay_3_o3_movie_tiles_8011d59c(param_1);
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  return uVar4;
}



/* 8011d59c */
/* upstream candidate. loop / visible returns param_2 / invokes trap */


uint * overlay_3_o3_movie_tiles_8011d59c(int param_1,uint *param_2,int param_3)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  undefined *puVar8;
  int in_t0;
  uint in_t1;
  uint uVar9;
  uint in_t4;
  uint in_t5;
  int in_t6;
  short in_t7;
  int in_t8;
  short in_t9;
  
  if (*(char *)(param_1 + 10) == '\x04') {
    iVar2 = param_1 + (uint)*(byte *)(param_1 + 0x9f) * 0x46 + (uint)*(byte *)(param_1 + 0x10) * 0xe
    ;
    iVar6 = (int)*(short *)(iVar2 + 0x16) - (int)*(short *)(iVar2 + 0x14);
    iVar2 = *(int *)(param_1 + 0xc) * -0x80;
    if (iVar6 == 0) {
      trap(0x1c00);
    }
    if ((iVar6 == -1) && (iVar2 == -0x80000000)) {
      trap(0x1800);
    }
    iVar6 = iVar2 / iVar6 + 0x80;
  }
  else {
    sVar1 = 0x80;
    if (*(char *)(param_1 + 10) != '\x05') goto LAB_8011d6e0;
    iVar2 = param_1 + (uint)*(byte *)(param_1 + 0x9f) * 0x46 + (uint)*(byte *)(param_1 + 0x10) * 0xe
    ;
    iVar7 = (int)*(short *)(iVar2 + 0x16) - (int)*(short *)(iVar2 + 0x14);
    iVar2 = *(int *)(param_1 + 0xc) << 7;
    iVar6 = iVar2 / iVar7;
    if (iVar7 == 0) {
      trap(0x1c00);
    }
    if ((iVar7 == -1) && (iVar2 == -0x80000000)) {
      trap(0x1800);
    }
  }
  sVar1 = (short)iVar6;
  iVar6 = iVar6 << 0x10;
  if (0x80 < sVar1) {
    sVar1 = 0x80;
    iVar6 = 0x800000;
  }
  if (iVar6 < 0) {
    sVar1 = 0;
  }
LAB_8011d6e0:
  uVar3 = (uint)sVar1;
  iVar2 = 0;
  uVar9 = (int)param_2 << 8;
  puVar8 = (undefined *)((int)param_2 + 6);
  do {
    if (iVar2 == 1) {
      in_t9 = 0x40;
      in_t8 = 0x100;
      in_t7 = 0x100;
      in_t6 = 0;
      if (*(char *)(param_1 + 0x9f) != '\0') {
        uVar4 = 0x8a;
        goto LAB_8011d81c;
      }
      uVar4 = 0x87;
      in_t0 = 0x7f80;
LAB_8011d820:
      in_t5 = 0;
      in_t4 = 0;
      uVar5 = in_t6 << 0x10;
      in_t1 = uVar4;
    }
    else {
      if (1 < iVar2) {
        if (iVar2 == 2) {
          in_t9 = 0x100;
          in_t8 = 0xe0;
          in_t7 = 0;
          in_t6 = 0x100;
          if (*(char *)(param_1 + 0x9f) == '\0') {
            uVar4 = 0x95;
            in_t0 = 0x7f80;
          }
          else {
            uVar4 = 0x98;
LAB_8011d81c:
            in_t0 = 0x7fc0;
          }
        }
        else {
          uVar4 = in_t1 & 0xffff;
          if (iVar2 != 3) {
            uVar5 = in_t6 << 0x10;
            goto LAB_8011d828;
          }
          in_t9 = 0x40;
          in_t8 = 0xe0;
          in_t7 = 0x100;
          in_t6 = 0x100;
          if (*(char *)(param_1 + 0x9f) != '\0') {
            uVar4 = 0x9a;
            goto LAB_8011d81c;
          }
          uVar4 = 0x97;
          in_t0 = 0x7f80;
        }
        goto LAB_8011d820;
      }
      uVar4 = in_t1 & 0xffff;
      if (iVar2 == 0) {
        in_t9 = 0x100;
        in_t8 = 0x100;
        in_t7 = 0;
        in_t6 = 0;
        if (*(char *)(param_1 + 0x9f) != '\0') {
          uVar4 = 0x88;
          goto LAB_8011d81c;
        }
        uVar4 = 0x85;
        in_t0 = 0x7f80;
        goto LAB_8011d820;
      }
      uVar5 = in_t6 << 0x10;
    }
LAB_8011d828:
    *(uint *)(puVar8 + -2) = uVar4;
    *(uint *)(puVar8 + 6) = uVar5 | (int)in_t7;
    *(uint *)(puVar8 + 10) = in_t0 << 0x10 | (in_t4 & 0xff) << 8 | in_t5 & 0xff;
    *(uint *)(puVar8 + 2) = uVar3 << 0x10 | uVar3 << 8 | uVar3;
    puVar8[5] = 100;
    *(int *)(puVar8 + 0xe) = in_t8 << 0x10 | (int)in_t9;
    puVar8[1] = 0xe1;
    *puVar8 = 0;
    if (*(short *)(param_1 + 8) == 0x17) {
      *param_2 = *(uint *)(param_3 + 8) | 0x5000000;
      *(uint *)(param_3 + 8) = uVar9 >> 8;
    }
    else {
      *param_2 = *(uint *)(param_3 + 0x10) | 0x5000000;
      *(uint *)(param_3 + 0x10) = uVar9 >> 8;
    }
    uVar9 = uVar9 + 0x1800;
    puVar8 = puVar8 + 0x18;
    iVar2 = iVar2 + 1;
    param_2 = param_2 + 6;
    if (3 < iVar2) {
      return param_2;
    }
  } while( true );
}



/* 8011d8f4 */
/* upstream candidate. loop / invokes trap */


uint * overlay_3_o3_trail_8011d8f4(uint *param_1,int param_2,uint *param_3)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  undefined uVar5;
  ushort uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  uint *puVar10;
  int iVar11;
  uint *puVar12;
  int iVar13;
  int iVar14;
  uint local_20 [2];
  ushort local_18 [4];
  undefined2 local_10;
  undefined2 local_e;
  
  local_20[0] = 0x30fc;
  local_20[1] = 0x3ac0;
  local_18[0] = 0x136;
  local_18[1] = 0xffe0;
  local_10 = 0xb4;
  local_e = 0x50;
  uVar7 = param_1[4];
  if (((int)local_20[uVar7 * 2] <= (int)param_1[0xb9]) &&
     ((int)param_1[0xb9] < (int)local_20[uVar7 * 2 + 1])) {
    uVar6 = *(ushort *)(local_20 + uVar7 * 2 + 1);
    uVar9 = (uint)*(ushort *)(local_20 + uVar7 * 2);
    uVar1 = local_18[uVar7 * 2 + 1];
    uVar2 = local_18[uVar7 * 2];
    uVar3 = local_18[uVar7 * 2 + 5];
    uVar4 = local_18[uVar7 * 2 + 4];
    iVar11 = (int)((*(ushort *)(param_1 + 0xb9) - uVar9) * 0x10000) >> 0x10;
    if (iVar11 == 0x41a) {
      *(undefined *)(param_1 + 0xb6) = 1;
      param_1[0xb7] = param_1[0xb9];
    }
    iVar13 = ((int)(((uint)uVar1 - (uint)uVar2) * 0x10000) >> 0x10) * iVar11;
    iVar8 = (int)((uVar6 - uVar9) * 0x10000) >> 0x10;
    if (iVar8 == 0) {
      trap(0x1c00);
    }
    if ((iVar8 == -1) && (iVar13 == -0x80000000)) {
      trap(0x1800);
    }
    iVar14 = ((int)(((uint)uVar3 - (uint)uVar4) * 0x10000) >> 0x10) * iVar11;
    if (iVar8 == 0) {
      trap(0x1c00);
    }
    if ((iVar8 == -1) && (iVar14 == -0x80000000)) {
      trap(0x1800);
    }
    *(ushort *)param_1 = local_18[param_1[4] * 2] + (short)(iVar13 / iVar8);
    *(ushort *)((int)param_1 + 2) = local_18[param_1[4] * 2 + 4] + (short)(iVar14 / iVar8);
    param_3[1] = param_1[3];
    param_3[2] = *param_1;
    param_3[3] = (int)(short)*(ushort *)((int)param_1 + 6) << 0x10 |
                 (int)(short)*(ushort *)(param_1 + 1);
    param_3 = param_3 + 4;
    if (((iVar11 % 100 & 0xffffU) == 0) && (iVar11 != 0)) {
      uVar7 = param_1[0xb4];
      param_1[0xb4] = uVar7 + 1;
      *(ushort *)((int)param_1 + (uVar7 + 1) * 2 + 0x14) = *(ushort *)param_1;
      *(ushort *)((int)param_1 + param_1[0xb4] * 2 + 0xdc) = *(ushort *)((int)param_1 + 2);
      *(undefined *)((int)param_1 + param_1[0xb4] + 0x26c) = 0x40;
      *(undefined2 *)((int)param_1 + param_1[0xb4] * 2 + 0x1a4) = 1;
    }
  }
  if (param_1[0xb9] == local_20[param_1[4] * 2]) {
    param_1[0xb4] = 0;
    param_1[0xb5] = 1;
    *(undefined *)(param_1 + 0xb6) = 0;
    param_1[0xb7] = 0;
    *(ushort *)((int)param_1 + param_1[0xb4] * 2 + 0x14) = local_18[param_1[4] * 2];
    *(ushort *)((int)param_1 + param_1[0xb4] * 2 + 0xdc) = local_18[param_1[4] * 2 + 4];
    *(undefined *)((int)param_1 + param_1[0xb4] + 0x26c) = 0x40;
    *(undefined2 *)((int)param_1 + param_1[0xb4] * 2 + 0x1a4) = 1;
  }
  if (param_1[0xb9] == local_20[param_1[4] * 2 + 1]) {
    param_1[4] = param_1[4] + 1;
    if (*(char *)(param_1 + 0xb6) == '\0') {
      *(undefined *)(param_1 + 0xb6) = 1;
      param_1[0xb7] = param_1[0xb9];
    }
    uVar7 = param_1[0xb4];
    param_1[0xb4] = uVar7 + 1;
    *(ushort *)((int)param_1 + (uVar7 + 1) * 2 + 0x14) = *(ushort *)param_1;
    *(ushort *)((int)param_1 + param_1[0xb4] * 2 + 0xdc) = *(ushort *)((int)param_1 + 2);
    *(undefined *)((int)param_1 + param_1[0xb4] + 0x26c) = 0x40;
    *(undefined2 *)((int)param_1 + param_1[0xb4] * 2 + 0x1a4) = 1;
  }
  if (*(char *)(param_1 + 0xb6) == '\x01') {
    iVar8 = 0;
    iVar13 = param_1[0xb9] - param_1[0xb7];
    iVar11 = iVar13;
    puVar12 = param_1;
    if (0 < (int)param_1[0xb5]) {
      do {
        iVar14 = 0x40 - (iVar11 * 0x3d) / 200;
        uVar5 = (undefined)iVar14;
        if (iVar14 * 0x10000 >> 0x10 < 3) {
          uVar5 = 3;
        }
        *(undefined *)((int)param_1 + iVar8 + 0x26c) = uVar5;
        if (99 < iVar11) {
          iVar14 = ((iVar11 + -100) * 2) / 100 + 1;
          uVar6 = (ushort)iVar14;
          if (3 < iVar14 * 0x10000 >> 0x10) {
            uVar6 = 3;
          }
          *(ushort *)(puVar12 + 0x69) = uVar6;
        }
        iVar8 = iVar8 + 1;
        iVar11 = iVar11 + -100;
        puVar12 = (uint *)((int)puVar12 + 2);
      } while (iVar8 < (int)param_1[0xb5]);
    }
    if (((iVar13 == (iVar13 / 100) * 100) && (iVar13 != 0)) &&
       ((int)param_1[0xb5] <= (int)param_1[0xb4])) {
      param_1[0xb5] = param_1[0xb5] + 1;
    }
  }
  if (((int)local_20[param_1[4] * 2] <= (int)param_1[0xb9]) &&
     (iVar11 = 0, (int)param_1[0xb9] <= (int)local_20[param_1[4] * 2 + 1])) {
    puVar12 = param_3 + 8;
    do {
      puVar12[-7] = 0x3a404040;
      uVar7 = (uint)*(byte *)((int)param_1 + param_1[0xb4] + 0x26c);
      puVar12[-5] = uVar7 << 0x10 | uVar7 << 8 | uVar7;
      puVar12[-3] = 0x30303;
      puVar12[-1] = 0x30303;
      iVar8 = (uint)*(ushort *)((int)param_1 + 6) << 0x10;
      puVar12[-6] = ((uint)*(ushort *)((int)param_1 + 2) + ((iVar8 >> 0x10) - (iVar8 >> 0x1f) >> 1))
                    * 0x10000 |
                    (uint)*(ushort *)param_1 +
                    (((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x10) -
                     ((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x1f) >> 1) & 0xffff;
      iVar8 = (uint)*(ushort *)((int)param_1 + 6) << 0x10;
      puVar12[-4] = ((uint)*(ushort *)((int)param_1 + param_1[0xb4] * 2 + 0xdc) +
                    ((iVar8 >> 0x10) - (iVar8 >> 0x1f) >> 1)) * 0x10000 |
                    (uint)*(ushort *)((int)param_1 + param_1[0xb4] * 2 + 0x14) +
                    (((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x10) -
                     ((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x1f) >> 1) & 0xffff;
      if (iVar11 == 0) {
        iVar8 = (uint)*(ushort *)((int)param_1 + 6) << 0x10;
        puVar12[-2] = ((uint)*(ushort *)((int)param_1 + 2) +
                       ((iVar8 >> 0x10) - (iVar8 >> 0x1f) >> 1) + -1) * 0x10000 |
                      (uint)*(ushort *)param_1 +
                      (((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x10) -
                       ((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x1f) >> 1) + 1 & 0xffff;
        uVar7 = param_1[0xb4];
        uVar9 = (uint)*(ushort *)((int)param_1 + uVar7 * 2 + 0x1a4);
        iVar8 = (uint)*(ushort *)((int)param_1 + 6) << 0x10;
        *puVar12 = (((uint)*(ushort *)((int)param_1 + uVar7 * 2 + 0xdc) +
                    ((iVar8 >> 0x10) - (iVar8 >> 0x1f) >> 1)) - uVar9) * 0x10000 |
                   uVar9 + (uint)*(ushort *)((int)param_1 + uVar7 * 2 + 0x14) +
                           (((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x10) -
                            ((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x1f) >> 1) & 0xffff;
      }
      else if (iVar11 == 1) {
        iVar8 = (uint)*(ushort *)((int)param_1 + 6) << 0x10;
        puVar12[-2] = ((uint)*(ushort *)((int)param_1 + 2) +
                       ((iVar8 >> 0x10) - (iVar8 >> 0x1f) >> 1) + 1) * 0x10000 |
                      ((uint)*(ushort *)param_1 +
                      (((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x10) -
                       ((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x1f) >> 1)) - 1 & 0xffff;
        uVar9 = param_1[0xb4];
        uVar7 = (uint)*(ushort *)((int)param_1 + uVar9 * 2 + 0x1a4);
        iVar8 = (uint)*(ushort *)((int)param_1 + 6) << 0x10;
        *puVar12 = (uVar7 + (uint)*(ushort *)((int)param_1 + uVar9 * 2 + 0xdc) +
                            ((iVar8 >> 0x10) - (iVar8 >> 0x1f) >> 1)) * 0x10000 |
                   ((uint)*(ushort *)((int)param_1 + uVar9 * 2 + 0x14) +
                   (((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x10) -
                    ((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x1f) >> 1)) - uVar7 & 0xffff;
      }
      puVar12 = puVar12 + 9;
      iVar11 = iVar11 + 1;
      *param_3 = *(uint *)(param_2 + 0xc) | 0x8000000;
      *(uint *)(param_2 + 0xc) = (uint)param_3 & 0xffffff;
      param_3 = param_3 + 9;
    } while (iVar11 < 2);
  }
  iVar11 = 0;
  if (0 < (int)param_1[0xb4]) {
    iVar8 = 2;
    puVar12 = param_1;
    do {
      iVar13 = 0;
      puVar10 = param_3 + 8;
      do {
        uVar7 = (uint)*(byte *)((int)param_1 + iVar11 + 0x26d);
        puVar10[-7] = uVar7 << 0x10 | uVar7 << 8 | uVar7 | 0x3a000000;
        uVar7 = (uint)*(byte *)((int)param_1 + iVar11 + 0x26c);
        puVar10[-5] = uVar7 << 0x10 | uVar7 << 8 | uVar7;
        puVar10[-3] = 0x30303;
        puVar10[-1] = 0x30303;
        iVar14 = (uint)*(ushort *)((int)param_1 + 6) << 0x10;
        puVar10[-6] = ((uint)*(ushort *)((int)param_1 + iVar8 + 0xdc) +
                      ((iVar14 >> 0x10) - (iVar14 >> 0x1f) >> 1)) * 0x10000 |
                      (uint)*(ushort *)((int)param_1 + iVar8 + 0x14) +
                      (((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x10) -
                       ((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x1f) >> 1) & 0xffff;
        iVar14 = (uint)*(ushort *)((int)param_1 + 6) << 0x10;
        puVar10[-4] = ((uint)*(ushort *)(puVar12 + 0x37) +
                      ((iVar14 >> 0x10) - (iVar14 >> 0x1f) >> 1)) * 0x10000 |
                      (uint)*(ushort *)(puVar12 + 5) +
                      (((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x10) -
                       ((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x1f) >> 1) & 0xffff;
        if (iVar13 == 0) {
          uVar7 = (uint)*(ushort *)((int)param_1 + iVar8 + 0x1a4);
          iVar14 = (uint)*(ushort *)((int)param_1 + 6) << 0x10;
          puVar10[-2] = (((uint)*(ushort *)((int)param_1 + iVar8 + 0xdc) +
                         ((iVar14 >> 0x10) - (iVar14 >> 0x1f) >> 1)) - uVar7) * 0x10000 |
                        uVar7 + (uint)*(ushort *)((int)param_1 + iVar8 + 0x14) +
                                (((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x10) -
                                 ((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x1f) >> 1) &
                        0xffff;
          iVar14 = (uint)*(ushort *)((int)param_1 + 6) << 0x10;
          *puVar10 = (((uint)*(ushort *)(puVar12 + 0x37) +
                      ((iVar14 >> 0x10) - (iVar14 >> 0x1f) >> 1)) -
                     (uint)*(ushort *)(puVar12 + 0x69)) * 0x10000 |
                     (uint)*(ushort *)(puVar12 + 0x69) +
                     (uint)*(ushort *)(puVar12 + 5) +
                     (((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x10) -
                      ((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x1f) >> 1) & 0xffff;
        }
        else if (iVar13 == 1) {
          uVar7 = (uint)*(ushort *)((int)param_1 + iVar8 + 0x1a4);
          iVar14 = (uint)*(ushort *)((int)param_1 + 6) << 0x10;
          puVar10[-2] = (uVar7 + (uint)*(ushort *)((int)param_1 + iVar8 + 0xdc) +
                                 ((iVar14 >> 0x10) - (iVar14 >> 0x1f) >> 1)) * 0x10000 |
                        ((uint)*(ushort *)((int)param_1 + iVar8 + 0x14) +
                        (((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x10) -
                         ((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x1f) >> 1)) - uVar7 &
                        0xffff;
          iVar14 = (uint)*(ushort *)((int)param_1 + 6) << 0x10;
          *puVar10 = ((uint)*(ushort *)(puVar12 + 0x69) +
                     (uint)*(ushort *)(puVar12 + 0x37) + ((iVar14 >> 0x10) - (iVar14 >> 0x1f) >> 1))
                     * 0x10000 |
                     ((uint)*(ushort *)(puVar12 + 5) +
                     (((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x10) -
                      ((int)((uint)*(ushort *)(param_1 + 1) << 0x10) >> 0x1f) >> 1)) -
                     (uint)*(ushort *)(puVar12 + 0x69) & 0xffff;
        }
        puVar10 = puVar10 + 9;
        iVar13 = iVar13 + 1;
        *param_3 = *(uint *)(param_2 + 0xc) | 0x8000000;
        *(uint *)(param_2 + 0xc) = (uint)param_3 & 0xffffff;
        param_3 = param_3 + 9;
      } while (iVar13 < 2);
      puVar12 = (uint *)((int)puVar12 + 2);
      iVar11 = iVar11 + 1;
      iVar8 = iVar8 + 2;
    } while (iVar11 < (int)param_1[0xb4]);
  }
  if ((int)param_1[0xb4] < (int)(uint)*(byte *)(param_1 + 0xb6)) {
    *(undefined *)(param_1 + 0xb6) = 0;
    param_1[0xb7] = 0;
  }
  *(undefined *)((int)param_3 + 3) = 1;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
  param_3[1] = 0xe1000020;
                    /* Probable PsyQ macro: addPrim(). */
  *param_3 = *param_3 & 0xff000000 | *(uint *)(param_2 + 0xc) & 0xffffff;
  *(uint *)(param_2 + 0xc) = *(uint *)(param_2 + 0xc) & 0xff000000 | (uint)param_3 & 0xffffff;
  return param_3 + 2;
}



/* 8011e474 */
/* reviewed. Scrolls the credits draw list. LWT extends the visibility threshold from -49 to -112. */


/* WARNING: Removing unreachable block (ram,0x8011e4d0) */
/* WARNING: Removing unreachable block (ram,0x8011e4e0) */
/* WARNING: Removing unreachable block (ram,0x8011e4e8) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * overlay_3_credits_scroll_and_draw_8011e474(int param_1,uint *param_2,uint *param_3)

{
  byte bVar1;
  byte bVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  ushort uVar7;
  ushort uVar8;
  int iVar9;
  int iVar10;
  uint *puVar11;
  uint *puVar12;
  short *psVar13;
  
  iVar10 = (int)*(short *)(param_1 + 0x1532);
  _DAT_8011eac4 = 0x202;
  if (iVar10 < 0x152) {
    iVar9 = iVar10 * 4 + param_1;
    do {
      if (*(int *)(param_1 + 0x1538) % 2 == 0) {
        *(int *)(iVar9 + 0x54c) = *(int *)(iVar9 + 0x54c) + -2;
      }
      iVar10 = iVar10 + 1;
      iVar9 = iVar9 + 4;
    } while (iVar10 < 0x152);
  }
  iVar10 = (int)*(short *)(param_1 + 0x1532);
  if (iVar10 < 0x152) {
    iVar9 = iVar10 * 4 + param_1;
    do {
      if (500 < *(int *)(iVar9 + 0x54c)) break;
      *(short *)(param_1 + 0x1534) = (short)iVar10;
      iVar10 = iVar10 + 1;
      iVar9 = iVar9 + 4;
    } while (iVar10 < 0x152);
  }
  iVar10 = 0;
  if (0 < *(short *)(param_1 + 0x1534)) {
    iVar9 = 0;
    do {
      iVar10 = iVar10 + 1;
      if (-0x32 < *(int *)(param_1 + iVar9 + 0x54c)) break;
      *(short *)(param_1 + 0x1532) = (short)iVar10;
      iVar9 = iVar10 * 4;
    } while (iVar10 < *(short *)(param_1 + 0x1534));
  }
  iVar10 = (int)*(short *)(param_1 + 0x1532);
  if (iVar10 <= *(short *)(param_1 + 0x1534)) {
    iVar9 = iVar10 * 2 + param_1;
    psVar13 = (short *)(iVar10 * 4 + param_1);
    puVar11 = param_3 + 1;
    do {
      sVar3 = *(short *)(iVar9 + 0xa98);
      uVar4 = *(ushort *)(iVar9 + 0xd3e);
      uVar5 = *(ushort *)(iVar9 + 0x128a);
      iVar9 = iVar9 + 2;
      sVar6 = *psVar13;
      uVar7 = psVar13[0x2a6];
      psVar13 = psVar13 + 2;
      bVar1 = *(byte *)(param_1 + iVar10 + 0xfe4);
      bVar2 = *(byte *)(param_1 + iVar10 + 0x1137);
      uVar8 = *(ushort *)(param_1 + 0x1530);
      iVar10 = iVar10 + 1;
      *puVar11 = 0x66808080;
      puVar11[1] = (uint)uVar7 << 0x10 | (int)sVar6;
      puVar11[2] = (uint)uVar8 << 0x10 | (uint)bVar2 << 8 | (uint)bVar1;
      puVar11[3] = (uint)uVar4 << 0x10 | (int)sVar3;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
      *param_3 = *param_2 | 0x4000000;
      puVar12 = param_3 + 5;
      *param_2 = (uint)param_3 & 0xffffff;
      *(undefined *)((int)puVar11 + 0x13) = 1;
      puVar11[5] = uVar5 & 0x9ff | 0xe1000200;
      puVar11 = puVar11 + 7;
                    /* Probable PsyQ macro: addPrim(). */
      *puVar12 = *puVar12 & 0xff000000 | *param_2 & 0xffffff;
      *param_2 = *param_2 & 0xff000000 | (uint)puVar12 & 0xffffff;
      param_3 = param_3 + 7;
    } while (iVar10 <= *(short *)(param_1 + 0x1534));
  }
  *(undefined *)((int)param_3 + 3) = 1;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
  param_3[1] = 0xe1000220;
                    /* Probable PsyQ macro: addPrim(). */
  *param_3 = *param_3 & 0xff000000 | *param_2 & 0xffffff;
  *param_2 = *param_2 & 0xff000000 | (uint)param_3 & 0xffffff;
  return param_3 + 2;
}



/* 8011e744 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint overlay_3_o3_phase1_8011e744(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar2 = _DAT_800bd050;
  iVar4 = *(int *)(_DAT_800bce60 + 4);
  iVar1 = _DAT_800bd050 + iVar4 * 0x18 + 0xc;
  *(int *)(_DAT_800bd050 + 0x40) = iVar1;
  *(undefined4 *)(iVar2 + 0x3c) = *(undefined4 *)(iVar2 + iVar4 * 4 + 4);
  func_0x800a8680(iVar1,6);
  iVar2 = overlay_3_o3_step_8011bd94();
  if (iVar2 == 0) {
    func_0x800a8788(*(int *)(_DAT_800bd050 + 0x40) + 0x14);
    uVar3 = 0;
  }
  else {
    overlay_3_o3_end_8011e7fc();
    uVar3 = *(uint *)(_DAT_800bce60 + 0x3a0) | 0x60000000;
  }
  return uVar3;
}



/* 8011e7fc */
/* upstream candidate. visible returns 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_3_o3_end_8011e7fc(void)

{
  func_0x8002c6a8(0,0);
  func_0x800a8440(&DAT_8011e98c,*(undefined4 *)(_DAT_800bd050 + 0x60));
  func_0x800a8440(&DAT_8011e994,*(undefined4 *)(_DAT_800bd050 + 100));
  return 1;
}


