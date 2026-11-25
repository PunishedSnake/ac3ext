/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 8004833c */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_ai_engine_sounds_8004833c(void)

{
  int iVar1;
  int iVar2;
  uint *puVar3;
  int *piVar4;
  int local_30;
  int local_2c;
  undefined auStack_28 [8];
  int local_20;
  int local_1c;
  
  local_30 = -1;
  local_2c = -1;
  iVar2 = 2;
  piVar4 = (int *)&DAT_800c6ed8;
  puVar3 = (uint *)&DAT_800c6fd8;
  local_20 = 0x8000;
  local_1c = 0x8000;
  do {
    if (((~*puVar3 & 1) == 0) && ((*puVar3 & 0x400000) == 0)) {
      if ((*(uint *)(*piVar4 + 0x20) & 0x10000) == 0) {
        iVar1 = 0x8000;
      }
      else {
        iVar1 = resident_distance_80083dfc(*(int *)(iGp000002e0 + 0x28) + 4,*(int *)(iVar2 * 4 + iGp000002e8) + 8)
        ;
      }
      if (iVar1 < local_20) {
        local_1c = local_20;
        local_2c = local_30;
        local_30 = iVar2;
        local_20 = iVar1;
      }
      else if (iVar1 < local_1c) {
        local_2c = iVar2;
        local_1c = iVar1;
      }
      if (local_20 == 0x8000) {
        local_30 = -1;
      }
      if (local_1c == 0x8000) {
        local_2c = -1;
      }
    }
    piVar4 = piVar4 + 1;
    iVar2 = iVar2 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar2 < 0x20);
  resident_engine_assign_8002f770(&local_30,auStack_28);
  if (_DAT_800c6638 != -1) {
    iVar2 = *(int *)(_DAT_800c6638 * 4 + iGp000002e8);
    _DAT_800c663c = *(undefined4 *)(iVar2 + 8);
    _DAT_800c6640 = *(undefined4 *)(iVar2 + 0xc);
    _DAT_800c6644 = *(undefined4 *)(iVar2 + 0x10);
    _DAT_800c6648 = *(undefined4 *)(iVar2 + 0x14);
    _DAT_800c664c = *(undefined4 *)(iVar2 + 0x18);
    _DAT_800c6650 = *(undefined4 *)(iVar2 + 0x1c);
  }
  if (_DAT_800c6694 != -1) {
    iVar2 = *(int *)(_DAT_800c6694 * 4 + iGp000002e8);
    _DAT_800c6698 = *(undefined4 *)(iVar2 + 8);
    _DAT_800c669c = *(undefined4 *)(iVar2 + 0xc);
    _DAT_800c66a0 = *(undefined4 *)(iVar2 + 0x10);
    _DAT_800c66a4 = *(undefined4 *)(iVar2 + 0x14);
    _DAT_800c66a8 = *(undefined4 *)(iVar2 + 0x18);
    _DAT_800c66ac = *(undefined4 *)(iVar2 + 0x1c);
  }
  resident_engine_mix_8002f9ac(*(int *)(iGp000002e0 + 0x28) + 4);
  return;
}



/* 8004856c */
/* upstream candidate. Purpose unresolved */


void resident_flight_log_init_8004856c(void)

{
  undefined uVar1;
  int iVar2;
  int iVar3;
  
  *(undefined *)(iGp000002ec + 0x3b8) = 0;
  *(undefined *)(iGp000002ec + 0x3b9) = 0;
  *(undefined2 *)(iGp000002ec + 0x3ba) = 0;
  *(undefined *)(iGp000002ec + 0x3bc) = *(undefined *)(iGp000002ec + 0x38c);
  *(undefined *)(iGp000002ec + 0x3c3) = 4;
  *(undefined *)(iGp000002ec + 0x3c2) = 0;
  *(undefined *)(iGp000002ec + 0x3bd) = *(undefined *)(iGp000002ec + 0x38c);
  *(undefined2 *)(iGp000002ec + 0x3c0) = 0;
  *(undefined *)(iGp000002ec + 0x956) = 0;
  iVar2 = *piGp000002e8;
  iVar3 = (*(int *)(iVar2 + 8) >> 0xc) + 0x40000 >> 0xb;
  if (iVar3 < 0) {
    iVar3 = 0;
  }
  if (0xff < iVar3) {
    iVar3 = 0xff;
  }
  *(char *)(iGp000002ec + 0x3b8 + *(short *)(iGp000002ec + 0x3c0) * 2 + 0xc) = (char)iVar3;
  iVar3 = (*(int *)(iVar2 + 0x10) >> 0xc) + 0x40000 >> 0xb;
  iVar2 = iVar3;
  if (iVar3 < 0) {
    iVar2 = 0;
  }
  uVar1 = (undefined)iVar2;
  if (0xff < iVar3) {
    uVar1 = 0xff;
  }
  *(undefined *)(iGp000002ec + 0x3b8 + *(short *)(iGp000002ec + 0x3c0) * 2 + 0xd) = uVar1;
  return;
}



/* 80048658 */
/* upstream candidate. Purpose unresolved */


void resident_track_record_80048658(void)

{
  undefined uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = *piGp000002e8;
  if ((*(int *)(iGp000002e0 + 0xc) == (*(int *)(iGp000002e0 + 0xc) / 0x78) * 0x78) &&
     (*(short *)(iGp000002ec + 0x3c0) < 0x1c2)) {
    iVar2 = (*(int *)(iVar4 + 8) >> 0xc) + 0x40000 >> 0xb;
    iVar3 = iVar2;
    if (iVar2 < 0) {
      iVar3 = 0;
    }
    uVar1 = (undefined)iVar3;
    if (0xff < iVar2) {
      uVar1 = 0xff;
    }
    *(undefined *)(iGp000002ec + 0x3b8 + *(short *)(iGp000002ec + 0x3c0) * 2 + 0xc) = uVar1;
    iVar3 = (*(int *)(iVar4 + 0x10) >> 0xc) + 0x40000 >> 0xb;
    iVar4 = iVar3;
    if (iVar3 < 0) {
      iVar4 = 0;
    }
    uVar1 = (undefined)iVar4;
    if (0xff < iVar3) {
      uVar1 = 0xff;
    }
    *(undefined *)(iGp000002ec + 0x3b8 + *(short *)(iGp000002ec + 0x3c0) * 2 + 0xd) = uVar1;
    *(short *)(iGp000002ec + 0x3c0) = *(short *)(iGp000002ec + 0x3c0) + 1;
  }
  *(short *)(iGp000002ec + 0x3ba) = *(short *)(iGp000002ec + 0x3ba) + 1;
  return;
}



/* 80048758 */
/* upstream candidate. Purpose unresolved */


void resident_mission_log_kill_80048758(int param_1)

{
  short sVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  byte *pbVar5;
  uint *puVar6;
  
  puVar6 = *(uint **)(param_1 * 4 + iGp000002e8);
  pbVar5 = (byte *)(iGp000002ec + (uint)*(byte *)(iGp000002ec + 0x3c2) * 8 + 0x748);
  *pbVar5 = *(byte *)(puVar6 + 0x12);
  if ((~*(uint *)(&DAT_800c6fd0 + param_1 * 4) & 0x800) != 0) {
    return;
  }
  if (*(short *)(puVar6 + 0x12) == 0x2d) {
    sVar1 = *(short *)(iGp000002ec + 0x38c);
    *(char *)(iGp00000340 + 0x3c) = *(char *)(iGp00000340 + 0x3c) + '\x01';
    if (*(byte *)(iGp00000340 + 0x3c) < 4) {
      return;
    }
    if ((((sVar1 != 0x11) && (sVar1 != 0x1f)) && (sVar1 != 0x26)) &&
       ((sVar1 != 0x2e && (sVar1 != 0x34)))) {
      return;
    }
  }
  bVar2 = 0x74;
  if ((~*puVar6 & 0x80) == 0) {
    bVar2 = *pbVar5;
    if (bVar2 == 0x30) {
      bVar2 = 0x72;
      goto LAB_80048888;
    }
    if (bVar2 == 0x31) {
      bVar2 = 0x73;
      goto LAB_80048888;
    }
    if (0x30 < bVar2) {
      bVar2 = 0x70;
      if ((*(uint *)(&DAT_800c6fd0 + param_1 * 4) & 0x400) == 0) {
        bVar2 = 0x71;
      }
      goto LAB_80048888;
    }
  }
  else {
LAB_80048888:
    *pbVar5 = bVar2;
  }
  if ((*(short *)(iGp000002ec + 0x38c) != 0x21) || (*(short *)(puVar6 + 0x12) != 0x1b)) {
    if ((*(uint *)(&DAT_800c6fd0 + param_1 * 4) & 0x100) == 0) {
      if ((*puVar6 & 0x100) != 0) {
        pbVar5[1] = 3;
        if ((puVar6[0x14] & 0x3f) == 0) {
          *(char *)(iGp00000340 + 0xb) = *(char *)(iGp00000340 + 0xb) + '\x01';
        }
        goto LAB_800489a0;
      }
      if ((puVar6[0x14] & 0x3f) == 0) {
        pbVar5[1] = 0;
        goto LAB_80048954;
      }
      if ((*puVar6 & 0x40) != 0) {
        pbVar5[1] = 2;
        goto LAB_800489a0;
      }
    }
    else if ((puVar6[0x14] & 0x3f) == 0) {
      pbVar5[1] = 4;
LAB_80048954:
      *(char *)(iGp00000340 + 0x2e) = *(char *)(iGp00000340 + 0x2e) + '\x01';
      goto LAB_800489a0;
    }
  }
  pbVar5[1] = 1;
  *(char *)(iGp00000340 + 0x2d) = *(char *)(iGp00000340 + 0x2d) + '\x01';
LAB_800489a0:
  pbVar5[6] = (byte)param_1;
  iVar3 = ((int)puVar6[2] >> 0xc) + 0x40000 >> 0xb;
  iVar4 = iVar3;
  if (iVar3 < 0) {
    iVar4 = 0;
  }
  bVar2 = (byte)iVar4;
  if (0xff < iVar3) {
    bVar2 = 0xff;
  }
  pbVar5[4] = bVar2;
  iVar3 = ((int)puVar6[4] >> 0xc) + 0x40000 >> 0xb;
  iVar4 = iVar3;
  if (iVar3 < 0) {
    iVar4 = 0;
  }
  bVar2 = (byte)iVar4;
  if (0xff < iVar3) {
    bVar2 = 0xff;
  }
  pbVar5[5] = bVar2;
  *(ushort *)(pbVar5 + 2) = *(ushort *)(iGp000002ec + 0x3ba) / 0x1e;
  *(char *)(iGp000002ec + 0x3c2) = *(char *)(iGp000002ec + 0x3c2) + '\x01';
  return;
}



/* 80048a40 */
/* upstream candidate. Purpose unresolved */


void resident_mission_result_80048a40(void)

{
  int iVar1;
  undefined uVar2;
  
  iVar1 = iGp000002ec;
  uVar2 = resident_mission_grade_80054dbc();
  *(undefined *)(iVar1 + 0x3c3) = uVar2;
  *(undefined2 *)(iVar1 + 0x3ba) = *(undefined2 *)(iGp00000340 + 0xc);
  return;
}



/* 80048a80 */
/* upstream candidate. loop / visible returns 0xffffffff */


uint resident_last_wave_slot_80048a80(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(byte *)(iGp000002ec + 0x3c2) - 1;
  if (-1 < iVar1) {
    iVar2 = iVar1 * 8 + 0x748;
    do {
      iVar1 = iVar1 + -1;
      if (*(char *)(iGp000002ec + iVar2 + 1) == '\0') {
        return (uint)*(byte *)(iGp000002ec + iVar2 + 6);
      }
      iVar2 = iVar2 + -8;
    } while (-1 < iVar1);
  }
  return 0xffffffff;
}



/* 80048ad4 */
/* upstream candidate. loop / visible returns 0 */


undefined4 resident_terrain_patch_80048ad4(int param_1)

{
  short sVar1;
  short *psVar2;
  short *psVar3;
  
  psVar3 = (short *)(iGp0000036c + (uint)*(byte *)(iGp000003a8 + param_1) * 8);
  psVar2 = psVar3 + 3;
  sVar1 = *psVar3;
  while (sVar1 != 0) {
    psVar3 = psVar3 + 4;
    resident_tile_set_8005e460(*(undefined *)(psVar2 + -2),*(undefined *)((int)psVar2 + -3),(int)*psVar2);
    psVar2 = psVar2 + 4;
    sVar1 = *psVar3;
  }
  return 0;
}



/* 80048ad8 */
/* unresolved. loop / visible returns 0 */


undefined4 resident_entry_80048ad8(int param_1)

{
  short sVar1;
  int in_v0;
  short *psVar2;
  short *psVar3;
  
  psVar3 = (short *)(iGp0000036c + (uint)*(byte *)(in_v0 + param_1) * 8);
  psVar2 = psVar3 + 3;
  sVar1 = *psVar3;
  while (sVar1 != 0) {
    psVar3 = psVar3 + 4;
    resident_tile_set_8005e460(*(undefined *)(psVar2 + -2),*(undefined *)((int)psVar2 + -3),(int)*psVar2);
    psVar2 = psVar2 + 4;
    sVar1 = *psVar3;
  }
  return 0;
}



/* 80048b48 */
/* upstream candidate. loop / visible returns 0 */


undefined4 resident_terrain_patches_all_80048b48(void)

{
  short *psVar1;
  short *psVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    psVar2 = (short *)(iGp0000036c + (uint)*(byte *)(iGp000003a8 + iVar3) * 8);
    if (*psVar2 != 0) {
      psVar1 = psVar2 + 2;
      do {
        psVar2 = psVar2 + 4;
        resident_tile_set_8005e460(*(undefined *)(psVar1 + -1),*(undefined *)((int)psVar1 + -1),(int)*psVar1);
        psVar1 = psVar1 + 4;
      } while (*psVar2 != 0);
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x20);
  return 0;
}



/* 80048bdc */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_lock_target_reset_80048bdc(void)

{
  _DAT_800c7194 = 1;
  _DAT_800c7190 = 0;
  DAT_800c7199 = 0xff;
  _DAT_800c7196 = 0xffff;
  DAT_800c7198 = 0xff;
  DAT_800c719a = 0;
  return;
}



/* 80048c0c */
/* upstream candidate. switch dispatch / visible returns 0, 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_radio_call_80048c0c(undefined4 param_1,undefined2 param_2,byte param_3,undefined param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  iVar3 = (int)*(short *)(iGp000002ec + 0x38c);
  if ((~*(uint *)(iGp000002e0 + 4) & 4) != 0) {
    return 0;
  }
  if (_DAT_800c7194 != 1) {
    return 0;
  }
  switch(param_1) {
  case 0:
    if ((*(uint *)(iGp000002e0 + 0xc) & 7) != 0) {
      return 0;
    }
    if ((~_DAT_800c7190 & 0x10) == 0) {
      if (((~_DAT_800c7190 & 0x20) != 0) && ((&DAT_800b1521)[iVar3 * 0xb] != '\0')) {
        _DAT_800c7190 = _DAT_800c7190 | 0x20;
        _DAT_800c7196 = param_2;
        DAT_800c7199 = 0x69;
        DAT_800c719a = (&DAT_800b1521)[iVar3 * 0xb];
        return 1;
      }
    }
    else if ((&DAT_800b1520)[iVar3 * 0xb] != '\0') {
      _DAT_800c7190 = _DAT_800c7190 | 0x10;
      _DAT_800c7196 = param_2;
      DAT_800c7199 = 0x68;
      DAT_800c719a = (&DAT_800b1520)[iVar3 * 0xb];
      return 1;
    }
    break;
  case 1:
    if ((*(uint *)(iGp000002e0 + 0xc) & 3) != 0) {
      return 0;
    }
    if ((~_DAT_800c7190 & 0x40) == 0) {
      if (((~_DAT_800c7190 & 0x80) != 0) && ((&DAT_800b1523)[iVar3 * 0xb] != '\0')) {
        _DAT_800c7190 = _DAT_800c7190 | 0x80;
        _DAT_800c7196 = param_2;
        DAT_800c7199 = 0x6b;
        DAT_800c719a = (&DAT_800b1523)[iVar3 * 0xb];
        return 1;
      }
    }
    else if ((&DAT_800b1522)[iVar3 * 0xb] != '\0') {
      _DAT_800c7190 = _DAT_800c7190 | 0x40;
      _DAT_800c7196 = param_2;
      DAT_800c7199 = 0x6a;
      DAT_800c719a = (&DAT_800b1522)[iVar3 * 0xb];
      return 1;
    }
    break;
  case 2:
    if ((*(uint *)(iGp000002e0 + 0xc) & 3) != 0) {
      return 0;
    }
    if ((_DAT_800c7190 & 0x100) != 0) {
      return 0;
    }
    if ((&DAT_800b1524)[iVar3 * 0xb] != '\0') {
      _DAT_800c7190 = _DAT_800c7190 | 0x100;
      _DAT_800c7196 = param_2;
      DAT_800c7199 = 0x6c;
      DAT_800c719a = (&DAT_800b1524)[iVar3 * 0xb];
      return 1;
    }
    break;
  case 3:
    if ((*(uint *)(iGp000002e0 + 0xc) & 3) != 0) {
      return 0;
    }
    uVar2 = (uint)param_3;
    if (uVar2 < 7) {
      uVar1 = (uint)(byte)(&DAT_800b1518)[uVar2];
      if (uVar2 != (byte)(&DAT_800b1520)[uVar1 + iVar3 * 0xb]) {
        return 0;
      }
      if (uVar1 != 0xff) {
        uVar2 = 1 << (uVar1 & 0x1f);
        if ((_DAT_800c7190 & uVar2) == 0) {
          _DAT_800c7190 = _DAT_800c7190 | uVar2;
          _DAT_800c7196 = param_2;
          DAT_800c7199 = (&DAT_800b17c0)[uVar1];
          DAT_800c719a = param_3;
          return 1;
        }
        return 0;
      }
    }
    break;
  case 4:
    if ((*(uint *)(iGp000002e0 + 0xc) & 7) != 0) {
      return 0;
    }
    if ((_DAT_800c7190 & 0x200) == 0) {
      if (param_3 == (&DAT_800b1529)[iVar3 * 0xb]) {
        _DAT_800c7190 = _DAT_800c7190 | 0x200;
        _DAT_800c7196 = param_2;
        DAT_800c7199 = 0x75;
        DAT_800c719a = param_3;
        return 1;
      }
      return 0;
    }
    return 0;
  case 5:
    if ((*(uint *)(iGp000002e0 + 0xc) & 7) != 0) {
      return 0;
    }
    if ((_DAT_800c7190 & 0x400) == 0) {
      if (param_3 == (&DAT_800b152a)[iVar3 * 0xb]) {
        _DAT_800c7190 = _DAT_800c7190 | 0x400;
        _DAT_800c7196 = param_2;
        DAT_800c7199 = 0x76;
        DAT_800c719a = param_3;
        return 1;
      }
      return 0;
    }
    return 0;
  case 6:
    if ((*(uint *)(iGp000002e0 + 0xc) & 7) != 0) {
      return 0;
    }
    iVar3 = resident_radio_allowed_8004925c(param_3,iVar3,6);
    if (iVar3 != 0) {
      if ((param_3 == 1) && ((~_DAT_800c7190 & 0x800) != 0)) {
        _DAT_800c7190 = _DAT_800c7190 | 0x800;
        _DAT_800c7196 = param_2;
        DAT_800c7199 = 0x78;
        DAT_800c719a = param_3;
        return 1;
      }
      if (param_3 != 4) {
        return 0;
      }
      if ((~_DAT_800c7190 & 0x1000) != 0) {
        _DAT_800c7190 = _DAT_800c7190 | 0x1000;
        _DAT_800c7196 = param_2;
        DAT_800c7199 = 0x79;
        DAT_800c719a = param_3;
        return 1;
      }
      return 0;
    }
    break;
  case 7:
    if ((*(uint *)(iGp000002e0 + 0xc) & 3) != 0) {
      return 0;
    }
    iVar3 = resident_radio_allowed_8004925c(param_3,iVar3,7);
    if (iVar3 != 0) {
      if ((param_3 == 1) && ((~_DAT_800c7190 & 0x2000) != 0)) {
        _DAT_800c7190 = _DAT_800c7190 | 0x2000;
        _DAT_800c7196 = param_2;
        DAT_800c7199 = 0x7a;
        DAT_800c719a = param_3;
        return 1;
      }
      if (param_3 != 4) {
        return 0;
      }
      if ((~_DAT_800c7190 & 0x4000) != 0) {
        _DAT_800c7190 = _DAT_800c7190 | 0x4000;
        _DAT_800c7196 = param_2;
        DAT_800c7199 = 0x7b;
        DAT_800c719a = param_3;
        return 1;
      }
      return 0;
    }
    break;
  case 8:
    if ((*(uint *)(iGp000002e0 + 0xc) & 0xf) != 0) {
      return 0;
    }
    iVar3 = resident_radio_allowed_8004925c(param_3,iVar3,8);
    if (iVar3 != 0) {
      if ((param_3 == 1) && ((~_DAT_800c7190 & 0x8000) != 0)) {
        _DAT_800c7190 = _DAT_800c7190 | 0x8000;
        _DAT_800c7196 = param_2;
        DAT_800c7199 = 0x7c;
        DAT_800c719a = param_3;
        return 1;
      }
      if (param_3 != 4) {
        return 0;
      }
      if ((~_DAT_800c7190 & 0x10000) != 0) {
        _DAT_800c7190 = _DAT_800c7190 | 0x10000;
        _DAT_800c7196 = param_2;
        DAT_800c7199 = 0x7d;
        DAT_800c719a = param_3;
        return 1;
      }
      return 0;
    }
    break;
  case 9:
    if ((*(uint *)(iGp000002e0 + 0xc) & 7) != 0) {
      return 0;
    }
    iVar3 = resident_radio_allowed_8004925c(param_3,iVar3,9);
    if (iVar3 == 0) {
      return 0;
    }
    if (param_3 == 1) {
      uVar2 = 0x20000;
      param_4 = 0x7e;
      if ((~_DAT_800c7190 & 0x20000) == 0) goto LAB_800491fc;
    }
    else {
LAB_800491fc:
      if (param_3 != 4) {
        return 0;
      }
      uVar2 = 0x40000;
      param_4 = 0x7f;
      if ((~_DAT_800c7190 & 0x40000) == 0) {
        return 0;
      }
    }
    _DAT_800c7190 = _DAT_800c7190 | uVar2;
switchD_80048c7c_caseD_a:
    _DAT_800c7196 = param_2;
    DAT_800c7199 = param_4;
    DAT_800c719a = param_3;
    return 1;
  default:
    goto switchD_80048c7c_caseD_a;
  }
  return 0;
}



/* 80048c14 */
/* unresolved. switch dispatch / visible returns 0, 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_entry_80048c14(undefined4 param_1,undefined2 param_2,byte param_3,undefined param_4)

{
  int in_v0;
  int in_v1;
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  iVar3 = (int)*(short *)(in_v1 + 0x38c);
  if ((~*(uint *)(in_v0 + 4) & 4) != 0) {
    return 0;
  }
  if (_DAT_800c7194 != 1) {
    return 0;
  }
  switch(param_1) {
  case 0:
    if ((*(uint *)(iGp000002e0 + 0xc) & 7) != 0) {
      return 0;
    }
    if ((~_DAT_800c7190 & 0x10) == 0) {
      if (((~_DAT_800c7190 & 0x20) != 0) && ((&DAT_800b1521)[iVar3 * 0xb] != '\0')) {
        _DAT_800c7190 = _DAT_800c7190 | 0x20;
        _DAT_800c7196 = param_2;
        DAT_800c7199 = 0x69;
        DAT_800c719a = (&DAT_800b1521)[iVar3 * 0xb];
        return 1;
      }
    }
    else if ((&DAT_800b1520)[iVar3 * 0xb] != '\0') {
      _DAT_800c7190 = _DAT_800c7190 | 0x10;
      _DAT_800c7196 = param_2;
      DAT_800c7199 = 0x68;
      DAT_800c719a = (&DAT_800b1520)[iVar3 * 0xb];
      return 1;
    }
    break;
  case 1:
    if ((*(uint *)(iGp000002e0 + 0xc) & 3) != 0) {
      return 0;
    }
    if ((~_DAT_800c7190 & 0x40) == 0) {
      if (((~_DAT_800c7190 & 0x80) != 0) && ((&DAT_800b1523)[iVar3 * 0xb] != '\0')) {
        _DAT_800c7190 = _DAT_800c7190 | 0x80;
        _DAT_800c7196 = param_2;
        DAT_800c7199 = 0x6b;
        DAT_800c719a = (&DAT_800b1523)[iVar3 * 0xb];
        return 1;
      }
    }
    else if ((&DAT_800b1522)[iVar3 * 0xb] != '\0') {
      _DAT_800c7190 = _DAT_800c7190 | 0x40;
      _DAT_800c7196 = param_2;
      DAT_800c7199 = 0x6a;
      DAT_800c719a = (&DAT_800b1522)[iVar3 * 0xb];
      return 1;
    }
    break;
  case 2:
    if ((*(uint *)(iGp000002e0 + 0xc) & 3) != 0) {
      return 0;
    }
    if ((_DAT_800c7190 & 0x100) != 0) {
      return 0;
    }
    if ((&DAT_800b1524)[iVar3 * 0xb] != '\0') {
      _DAT_800c7190 = _DAT_800c7190 | 0x100;
      _DAT_800c7196 = param_2;
      DAT_800c7199 = 0x6c;
      DAT_800c719a = (&DAT_800b1524)[iVar3 * 0xb];
      return 1;
    }
    break;
  case 3:
    if ((*(uint *)(iGp000002e0 + 0xc) & 3) != 0) {
      return 0;
    }
    uVar2 = (uint)param_3;
    if (uVar2 < 7) {
      uVar1 = (uint)(byte)(&DAT_800b1518)[uVar2];
      if (uVar2 != (byte)(&DAT_800b1520)[uVar1 + iVar3 * 0xb]) {
        return 0;
      }
      if (uVar1 != 0xff) {
        uVar2 = 1 << (uVar1 & 0x1f);
        if ((_DAT_800c7190 & uVar2) == 0) {
          _DAT_800c7190 = _DAT_800c7190 | uVar2;
          _DAT_800c7196 = param_2;
          DAT_800c7199 = (&DAT_800b17c0)[uVar1];
          DAT_800c719a = param_3;
          return 1;
        }
        return 0;
      }
    }
    break;
  case 4:
    if ((*(uint *)(iGp000002e0 + 0xc) & 7) != 0) {
      return 0;
    }
    if ((_DAT_800c7190 & 0x200) == 0) {
      if (param_3 == (&DAT_800b1529)[iVar3 * 0xb]) {
        _DAT_800c7190 = _DAT_800c7190 | 0x200;
        _DAT_800c7196 = param_2;
        DAT_800c7199 = 0x75;
        DAT_800c719a = param_3;
        return 1;
      }
      return 0;
    }
    return 0;
  case 5:
    if ((*(uint *)(iGp000002e0 + 0xc) & 7) != 0) {
      return 0;
    }
    if ((_DAT_800c7190 & 0x400) == 0) {
      if (param_3 == (&DAT_800b152a)[iVar3 * 0xb]) {
        _DAT_800c7190 = _DAT_800c7190 | 0x400;
        _DAT_800c7196 = param_2;
        DAT_800c7199 = 0x76;
        DAT_800c719a = param_3;
        return 1;
      }
      return 0;
    }
    return 0;
  case 6:
    if ((*(uint *)(iGp000002e0 + 0xc) & 7) != 0) {
      return 0;
    }
    iVar3 = resident_radio_allowed_8004925c(param_3,iVar3,6);
    if (iVar3 != 0) {
      if ((param_3 == 1) && ((~_DAT_800c7190 & 0x800) != 0)) {
        _DAT_800c7190 = _DAT_800c7190 | 0x800;
        _DAT_800c7196 = param_2;
        DAT_800c7199 = 0x78;
        DAT_800c719a = param_3;
        return 1;
      }
      if (param_3 != 4) {
        return 0;
      }
      if ((~_DAT_800c7190 & 0x1000) != 0) {
        _DAT_800c7190 = _DAT_800c7190 | 0x1000;
        _DAT_800c7196 = param_2;
        DAT_800c7199 = 0x79;
        DAT_800c719a = param_3;
        return 1;
      }
      return 0;
    }
    break;
  case 7:
    if ((*(uint *)(iGp000002e0 + 0xc) & 3) != 0) {
      return 0;
    }
    iVar3 = resident_radio_allowed_8004925c(param_3,iVar3,7);
    if (iVar3 != 0) {
      if ((param_3 == 1) && ((~_DAT_800c7190 & 0x2000) != 0)) {
        _DAT_800c7190 = _DAT_800c7190 | 0x2000;
        _DAT_800c7196 = param_2;
        DAT_800c7199 = 0x7a;
        DAT_800c719a = param_3;
        return 1;
      }
      if (param_3 != 4) {
        return 0;
      }
      if ((~_DAT_800c7190 & 0x4000) != 0) {
        _DAT_800c7190 = _DAT_800c7190 | 0x4000;
        _DAT_800c7196 = param_2;
        DAT_800c7199 = 0x7b;
        DAT_800c719a = param_3;
        return 1;
      }
      return 0;
    }
    break;
  case 8:
    if ((*(uint *)(iGp000002e0 + 0xc) & 0xf) != 0) {
      return 0;
    }
    iVar3 = resident_radio_allowed_8004925c(param_3,iVar3,8);
    if (iVar3 != 0) {
      if ((param_3 == 1) && ((~_DAT_800c7190 & 0x8000) != 0)) {
        _DAT_800c7190 = _DAT_800c7190 | 0x8000;
        _DAT_800c7196 = param_2;
        DAT_800c7199 = 0x7c;
        DAT_800c719a = param_3;
        return 1;
      }
      if (param_3 != 4) {
        return 0;
      }
      if ((~_DAT_800c7190 & 0x10000) != 0) {
        _DAT_800c7190 = _DAT_800c7190 | 0x10000;
        _DAT_800c7196 = param_2;
        DAT_800c7199 = 0x7d;
        DAT_800c719a = param_3;
        return 1;
      }
      return 0;
    }
    break;
  case 9:
    if ((*(uint *)(iGp000002e0 + 0xc) & 7) != 0) {
      return 0;
    }
    iVar3 = resident_radio_allowed_8004925c(param_3,iVar3,9);
    if (iVar3 == 0) {
      return 0;
    }
    if (param_3 == 1) {
      uVar2 = 0x20000;
      param_4 = 0x7e;
      if ((~_DAT_800c7190 & 0x20000) == 0) goto LAB_800491fc;
    }
    else {
LAB_800491fc:
      if (param_3 != 4) {
        return 0;
      }
      uVar2 = 0x40000;
      param_4 = 0x7f;
      if ((~_DAT_800c7190 & 0x40000) == 0) {
        return 0;
      }
    }
    _DAT_800c7190 = _DAT_800c7190 | uVar2;
switchD_80048c7c_caseD_a:
    _DAT_800c7196 = param_2;
    DAT_800c7199 = param_4;
    DAT_800c719a = param_3;
    return 1;
  default:
    goto switchD_80048c7c_caseD_a;
  }
  return 0;
}



/* 8004925c */
/* upstream candidate. visible returns 0 */


uint resident_radio_allowed_8004925c(int param_1,int param_2,int param_3)

{
  int iVar1;
  
  if (param_2 < 0x1f) {
    return 0;
  }
  if (param_2 == 0x1f) {
    iVar1 = 0;
  }
  else if (param_2 == 0x20) {
    iVar1 = 1;
  }
  else if (param_2 == 0x21) {
    iVar1 = 2;
  }
  else if (param_2 == 0x26) {
    iVar1 = 3;
  }
  else if (param_2 == 0x27) {
    iVar1 = 4;
  }
  else if (param_2 == 0x2f) {
    iVar1 = 5;
  }
  else if (param_2 == 0x30) {
    iVar1 = 6;
  }
  else if (param_2 == 0x35) {
    iVar1 = 7;
  }
  else {
    iVar1 = 8;
    if (param_2 != 0x3a) {
      return 0;
    }
  }
  if (param_1 == 1) {
    if (param_3 == 6) {
      return (&DAT_800b17c4)[iVar1] & 0x10000000;
    }
    if (param_3 == 7) {
      return (&DAT_800b17c4)[iVar1] & 0x100000;
    }
    if (param_3 == 8) {
      return (&DAT_800b17c4)[iVar1] & 0x1000;
    }
    if (param_3 == 9) {
      return (&DAT_800b17c4)[iVar1] & 0x10;
    }
  }
  else if (param_1 == 4) {
    if (param_3 == 6) {
      return (&DAT_800b17c4)[iVar1] & 0x1000000;
    }
    if (param_3 == 7) {
      return (&DAT_800b17c4)[iVar1] & 0x10000;
    }
    if (param_3 == 8) {
      return (&DAT_800b17c4)[iVar1] & 0x100;
    }
    if (param_3 == 9) {
      return (&DAT_800b17c4)[iVar1] & 1;
    }
  }
  return 0;
}



/* 80049438 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_radio_message_update_80049438(void)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  
  if (((_DAT_800c7194 == 1) && (-1 < _DAT_800c7196)) &&
     ((iVar1 = resident_radio_busy_8005650c(), iVar1 != 0 || (uVar2 = resident_player_mode_8006cb30(), (uVar2 & 0x7000) != 0)))) {
    _DAT_800c7196 = -1;
  }
  if (_DAT_800c7194 == 2) {
    iVar1 = resident_radio_busy_8005650c();
    if (iVar1 == 0) {
      iVar1 = resident_voice_playing_8002dd7c(DAT_800c7198);
      if ((iVar1 != 0) && (DAT_800c7198 != -1)) goto LAB_8004951c;
      uVar3 = 1;
    }
    else {
      resident_voice_release_8002dda8(DAT_800c7198);
      uVar3 = 0;
    }
    resident_radio_close_panel_8004197c(uVar3);
    _DAT_800c7194 = 1;
    _DAT_800c7196 = -1;
    DAT_800c7198 = -1;
  }
LAB_8004951c:
  if (((_DAT_800c7196 == 0) && ((*(uint *)(iGp000002e0 + 4) & 4) != 0)) && (_DAT_800c7194 == 1)) {
    DAT_800c7198 = resident_sound_play_8002db4c(DAT_800c7199);
    resident_radio_set_panel_80041920((&DAT_800b17e8)[DAT_800c719a],0x10c,0x1e);
    _DAT_800c7194 = 2;
    _DAT_800c7196 = -1;
  }
  if (((_DAT_800c7196 == 0xc) && (_DAT_800c7194 == 1)) && (iVar1 = resident_radio_busy_8005650c(), iVar1 == 0)) {
    resident_sound_play_8002db4c(0x35);
  }
  if (-1 < _DAT_800c7196) {
    _DAT_800c7196 = _DAT_800c7196 + -1;
  }
  return;
}



/* 8004960c */
/* upstream candidate. Purpose unresolved */


void resident_st_track_8004960c(int param_1)

{
  int iVar1;
  undefined auStack_10 [8];
  
  *(uint *)(&DAT_800c6fd0 + param_1 * 4) = *(uint *)(&DAT_800c6fd0 + param_1 * 4) | 0x20;
  iVar1 = iGp0000034c + param_1 * 0xb8;
  resident_turn_toward_80044188(param_1,iVar1 + 0x8c,(int)*(short *)(iVar1 + 0x9c),auStack_10);
  return;
}



/* 8004966c */
/* upstream candidate. switch dispatch */


void resident_st_fly_to_8004966c(int param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int local_38;
  undefined4 local_34;
  int local_30;
  undefined auStack_28 [16];
  short local_18;
  short local_16;
  
  iVar3 = *(int *)(param_1 * 4 + iGp000002e8);
  *(uint *)(&DAT_800c6fd0 + param_1 * 4) = *(uint *)(&DAT_800c6fd0 + param_1 * 4) | 0x20;
  iVar4 = iGp0000034c + param_1 * 0xb8;
  switch(*(undefined *)(iVar4 + 100)) {
  case 0:
    local_38 = *(int *)(iVar4 + 0x68) >> 0xc;
    local_30 = *(int *)(iVar4 + 0x70) >> 0xc;
    iVar2 = resident_ratan2_80030d54();
    iVar2 = *(int *)(iVar3 + 0xc) - iVar2;
    if (iVar2 < 0) {
      iVar2 = -iVar2;
    }
    if (0x400 < iVar2) {
      *(undefined *)(iVar4 + 100) = 1;
      return;
    }
    goto LAB_800497dc;
  case 1:
    local_38 = *(int *)(iVar4 + 0x68);
    local_34 = *(undefined4 *)(iVar3 + 0xc);
    local_30 = *(undefined4 *)(iVar4 + 0x70);
    resident_to_local_80044f94(iVar3 + 8,&local_38,auStack_28);
    sVar1 = resident_off_axis_angle_80045090(auStack_28);
    resident_turn_toward_80044188(param_1,auStack_28,(int)sVar1,&local_18);
    iVar3 = (int)local_18;
    if (iVar3 < 0) {
      iVar3 = -iVar3;
    }
    if (0xf < iVar3) {
      return;
    }
    iVar3 = (int)local_16;
    if (iVar3 < 0) {
      iVar3 = -iVar3;
    }
    if (0xf < iVar3) {
      return;
    }
LAB_800497dc:
    *(undefined *)(iVar4 + 100) = 2;
    break;
  case 2:
    iVar3 = resident_turn_level_80044034(param_1);
    if (iVar3 == 0) {
      *(undefined *)(iVar4 + 100) = 3;
    }
    break;
  case 3:
    resident_climb_toward_80044360(param_1,iVar4 + 0x68);
    iVar3 = *(int *)(iVar3 + 0xc) - *(int *)(iVar4 + 0x6c);
    if (iVar3 < 0) {
      iVar3 = -iVar3;
    }
    if (iVar3 < 0x80000) {
      *(undefined *)(iVar4 + 100) = 4;
    }
    break;
  case 4:
    *(undefined *)(iVar4 + 99) = 0xff;
    break;
  default:
    *(undefined *)(iVar4 + 100) = 0;
  }
  return;
}



/* 8004986c */
/* upstream candidate. Purpose unresolved */


void resident_st_formation_8004986c(int param_1)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = iGp0000034c + param_1 * 0xb8;
  iVar3 = *(int *)(param_1 * 4 + iGp000002e8);
  iVar5 = *(int *)((uint)*(byte *)(iVar4 + 0x3f) * 4 + iGp000002e8);
  *(uint *)(&DAT_800c6fd0 + param_1 * 4) = *(uint *)(&DAT_800c6fd0 + param_1 * 4) | 0x20;
  bVar1 = *(byte *)(iVar4 + 100);
  if (bVar1 == 1) {
    uVar2 = (int)*(short *)(iVar5 + 0x18) - (int)*(short *)(iVar3 + 0x18) & 0x3fff;
    if (0x2000 < uVar2) {
      uVar2 = uVar2 - 0x4000;
    }
    if ((int)uVar2 < 0) {
      uVar2 = uVar2 + 3;
    }
    *(short *)(iVar3 + 0x18) = *(short *)(iVar3 + 0x18) + (short)((int)uVar2 >> 2);
    uVar2 = (int)*(short *)(iVar5 + 0x1c) - (int)*(short *)(iVar3 + 0x1c) & 0x3fff;
    if (0x2000 < uVar2) {
      uVar2 = uVar2 - 0x4000;
    }
    if ((int)uVar2 < 0) {
      uVar2 = uVar2 + 3;
    }
    *(short *)(iVar3 + 0x1c) = *(short *)(iVar3 + 0x1c) + (short)((int)uVar2 >> 2);
    uVar2 = (int)*(short *)(iVar5 + 0x1a) - (int)*(short *)(iVar3 + 0x1a) & 0x3fff;
    if (0x2000 < uVar2) {
      uVar2 = uVar2 - 0x4000;
    }
    if ((int)uVar2 < 0) {
      uVar2 = uVar2 + 3;
    }
    *(short *)(iVar3 + 0x1a) = *(short *)(iVar3 + 0x1a) + (short)((int)uVar2 >> 2);
    *(int *)(iVar3 + 8) = *(int *)(iVar3 + 8) + (*(int *)(iVar4 + 0x68) - *(int *)(iVar3 + 8) >> 8);
    *(int *)(iVar3 + 0xc) =
         *(int *)(iVar3 + 0xc) + (*(int *)(iVar4 + 0x6c) - *(int *)(iVar3 + 0xc) >> 8);
    *(int *)(iVar3 + 0x10) =
         *(int *)(iVar3 + 0x10) + (*(int *)(iVar4 + 0x70) - *(int *)(iVar3 + 0x10) >> 8);
    return;
  }
  if (bVar1 < 2) {
    if (bVar1 != 0) {
      *(undefined *)(iVar4 + 100) = 0;
      return;
    }
    *(undefined *)(iVar4 + 100) = 1;
    return;
  }
  if (bVar1 != 2) {
    *(undefined *)(iVar4 + 100) = 0;
    return;
  }
  *(undefined *)(iVar4 + 99) = 0xff;
  return;
}



/* 80049a1c */
/* upstream candidate. Purpose unresolved */


void resident_st_turn_toward_80049a1c(int param_1)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  undefined auStack_10 [8];
  
  *(uint *)(&DAT_800c6fd0 + param_1 * 4) = *(uint *)(&DAT_800c6fd0 + param_1 * 4) | 0x20;
  iVar3 = iGp0000034c + param_1 * 0xb8;
  bVar1 = *(byte *)(iVar3 + 100);
  if (bVar1 == 1) {
    resident_turn_toward_80044188(param_1,iVar3 + 0x8c,(int)*(short *)(iVar3 + 0x9c),auStack_10);
  }
  else if (bVar1 < 2) {
    if (bVar1 == 0) {
      *(undefined *)(iVar3 + 100) = 1;
    }
    else {
      *(undefined *)(iVar3 + 100) = 0;
    }
  }
  else if (bVar1 == 2) {
    iVar2 = resident_turn_level_80044034();
    if (iVar2 == 0) {
      *(undefined *)(iVar3 + 100) = 3;
    }
  }
  else if (bVar1 == 3) {
    *(undefined *)(iVar3 + 99) = 0xff;
  }
  else {
    *(undefined *)(iVar3 + 100) = 0;
  }
  return;
}



/* 80049af8 */
/* upstream candidate. switch dispatch */


void resident_st_approach_80049af8(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 * 4 + iGp000002e8);
  *(uint *)(&DAT_800c6fd0 + param_1 * 4) = *(uint *)(&DAT_800c6fd0 + param_1 * 4) | 0x20;
  iVar1 = iGp0000034c + param_1 * 0xb8;
  switch(*(undefined *)(iVar1 + 100)) {
  case 0:
    iVar2 = resident_turn_level_80044034(param_1);
    if (iVar2 == 0) {
      *(undefined *)(iVar1 + 100) = 1;
    }
    break;
  case 1:
    iVar2 = resident_heading_toward_80044474(param_1,iVar1 + 0x68);
    if (iVar2 == 0) {
      *(undefined *)(iVar1 + 100) = 2;
    }
    break;
  case 2:
    iVar2 = resident_turn_level_80044034(param_1);
    if (iVar2 == 0) {
      *(undefined *)(iVar1 + 100) = 3;
    }
    break;
  case 3:
    resident_climb_toward_80044360(param_1,iVar1 + 0x68);
    iVar2 = *(int *)(iVar2 + 0xc) - *(int *)(iVar1 + 0x6c);
    if (iVar2 < 0) {
      iVar2 = -iVar2;
    }
    if (iVar2 < 0x40000) {
      *(undefined *)(iVar1 + 100) = 0;
    }
    break;
  case 4:
    iVar2 = resident_turn_level_80044034(param_1);
    if (iVar2 == 0) {
      *(undefined *)(iVar1 + 99) = 0xff;
    }
    break;
  default:
    *(undefined *)(iVar1 + 100) = 0;
  }
  return;
}



/* 80049c4c */
/* upstream candidate. Purpose unresolved */


void resident_st_climb_to_80049c4c(int param_1)

{
  byte bVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  ushort uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  
  iVar8 = *(int *)(param_1 * 4 + iGp000002e8);
  iVar10 = *(int *)(param_1 * 0x40 + iGp00000384 + 0x14);
  *(uint *)(&DAT_800c6fd0 + param_1 * 4) = *(uint *)(&DAT_800c6fd0 + param_1 * 4) | 0x20;
  iVar9 = iGp0000034c + param_1 * 0xb8;
  bVar1 = *(byte *)(iVar9 + 100);
  if (bVar1 == 1) {
    sVar3 = resident_ratan2_80030d54(*(int *)(iVar9 + 0x68) - *(int *)(iVar8 + 8) >> 0xc,
                         *(int *)(iVar9 + 0x70) - *(int *)(iVar8 + 0x10) >> 0xc);
    sVar2 = *(short *)(iVar8 + 0x1a);
    uVar7 = sVar3 - sVar2 & 0x3fff;
    if (0x1fff < uVar7) {
      uVar7 = uVar7 | 0xc000;
    }
    iVar6 = (int)(short)uVar7;
    iVar5 = iVar6;
    if (iVar6 < 0) {
      iVar5 = -iVar6;
    }
    sVar3 = *(short *)(iVar10 + 0x1e);
    sVar4 = sVar2 + uVar7;
    if (((iVar5 < *(short *)(iVar10 + 0x1e)) || (sVar4 = sVar2 + sVar3, 0 < iVar6)) ||
       (sVar4 = sVar2 - sVar3, iVar6 < 0)) {
      *(short *)(iVar8 + 0x1a) = sVar4;
    }
    iVar10 = *(int *)(iVar8 + 0xc);
    iVar9 = *(int *)(iVar9 + 0x6c) - iVar10;
    if (iVar9 < 0x5001) {
      if (iVar9 < -0x5000) {
        *(int *)(iVar8 + 0xc) = iVar10 + -0x5000;
      }
      else {
        *(int *)(iVar8 + 0xc) = iVar10 + iVar9;
      }
    }
    else {
      *(int *)(iVar8 + 0xc) = iVar10 + 0x5000;
    }
  }
  else if (bVar1 < 2) {
    if (bVar1 == 0) {
      *(undefined2 *)(iVar8 + 0x34) = 0;
      *(undefined2 *)(iVar8 + 0x32) = 0;
      *(undefined2 *)(iVar8 + 0x30) = 0;
      *(undefined2 *)(iVar9 + 0x84) = 0;
      *(undefined2 *)(iVar9 + 0x82) = 0;
      *(undefined2 *)(iVar9 + 0x80) = 0;
      *(undefined *)(iVar9 + 100) = 1;
    }
    else {
      *(undefined *)(iVar9 + 100) = 0;
    }
  }
  else if (bVar1 == 2) {
    iVar8 = resident_turn_level_80044034(param_1);
    if (iVar8 == 0) {
      *(undefined *)(iVar9 + 100) = 0;
    }
  }
  else if (bVar1 == 3) {
    iVar8 = resident_turn_level_80044034(param_1);
    if (iVar8 == 0) {
      *(undefined *)(iVar9 + 99) = 0xff;
    }
    *(undefined *)(iVar9 + 100) = 0;
  }
  else {
    *(undefined *)(iVar9 + 100) = 0;
  }
  return;
}



/* 80049e28 */
/* upstream candidate. Purpose unresolved */


void resident_st_level_80049e28(int param_1)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = iGp0000034c + param_1 * 0xb8;
  bVar1 = *(byte *)(iVar3 + 100);
  if (bVar1 != 1) {
    if (bVar1 < 2) {
      if (bVar1 == 0) {
        iVar2 = resident_turn_level_80044034();
        if (iVar2 == 0) {
          *(undefined *)(iVar3 + 100) = 1;
        }
      }
      else {
        *(undefined *)(iVar3 + 100) = 0;
      }
    }
    else if (bVar1 == 2) {
      *(undefined *)(iVar3 + 99) = 0xff;
    }
    else {
      *(undefined *)(iVar3 + 100) = 0;
    }
  }
  return;
}



/* 80049ec4 */
/* upstream candidate. Purpose unresolved */


void resident_st_scripted_80049ec4(int param_1)

{
  byte bVar1;
  int iVar2;
  
  iVar2 = iGp0000034c + param_1 * 0xb8;
  bVar1 = *(byte *)(iVar2 + 100);
  if (bVar1 == 1) {
    return;
  }
  if (bVar1 < 2) {
    if (bVar1 != 0) {
      *(undefined *)(iVar2 + 100) = 0;
      return;
    }
    *(undefined *)(iVar2 + 100) = 1;
    return;
  }
  if (bVar1 != 2) {
    *(undefined *)(iVar2 + 100) = 0;
    return;
  }
  *(undefined *)(iVar2 + 99) = 0xff;
  return;
}



/* 80049f38 */
/* upstream candidate. Purpose unresolved */


void resident_st_attack_turn_80049f38(int param_1)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  undefined auStack_10 [8];
  
  *(uint *)(&DAT_800c6fd0 + param_1 * 4) = *(uint *)(&DAT_800c6fd0 + param_1 * 4) | 0x20;
  iVar3 = iGp0000034c + param_1 * 0xb8;
  bVar1 = *(byte *)(iVar3 + 100);
  *(undefined *)(iVar3 + 0x61) = 1;
  if (bVar1 == 1) {
    resident_turn_toward_80044188(param_1,iVar3 + 0x8c,(int)*(short *)(iVar3 + 0x9c),auStack_10);
  }
  else if (bVar1 < 2) {
    if (bVar1 == 0) {
      *(undefined *)(iVar3 + 100) = 1;
    }
    else {
      *(undefined *)(iVar3 + 100) = 0;
    }
  }
  else if (bVar1 == 2) {
    iVar2 = resident_turn_level_80044034();
    if (iVar2 == 0) {
      *(undefined *)(iVar3 + 100) = 3;
    }
  }
  else if (bVar1 == 3) {
    *(undefined *)(iVar3 + 99) = 0xff;
  }
  else {
    *(undefined *)(iVar3 + 100) = 0;
  }
  return;
}



/* 8004a018 */
/* upstream candidate. Purpose unresolved */


void resident_st_park_8004a018(int param_1)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = iGp0000034c + param_1 * 0xb8;
  bVar1 = *(byte *)(iVar2 + 100);
  iVar3 = *(int *)(param_1 * 4 + iGp000002e8);
  if (bVar1 == 1) {
    return;
  }
  if (bVar1 < 2) {
    if (bVar1 != 0) {
      *(undefined *)(iVar2 + 100) = 0;
      return;
    }
    *(undefined *)(iVar2 + 100) = 1;
    *(undefined4 *)(iVar3 + 0x38) = 0;
    *(undefined4 *)(iVar3 + 0x3c) = 0;
    *(undefined4 *)(iVar3 + 0x40) = 0;
    *(undefined4 *)(iVar3 + 0x20) = 0;
    *(undefined4 *)(iVar3 + 0x24) = 0;
    *(undefined4 *)(iVar3 + 0x28) = 0;
    *(undefined2 *)(iVar2 + 0x80) = 0;
    *(undefined2 *)(iVar2 + 0x82) = 0;
    *(undefined2 *)(iVar2 + 0x84) = 0;
    return;
  }
  if (bVar1 != 2) {
    *(undefined *)(iVar2 + 100) = 0;
    return;
  }
  *(undefined *)(iVar2 + 99) = 0xff;
  return;
}



/* 8004a0c0 */
/* upstream candidate. Purpose unresolved */


void resident_st_taxi_8004a0c0(int param_1)

{
  byte bVar1;
  short sVar2;
  short sVar3;
  ushort uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar8 = iGp0000034c + param_1 * 0xb8;
  bVar1 = *(byte *)(iVar8 + 100);
  iVar7 = *(int *)(param_1 * 4 + iGp000002e8);
  if (bVar1 == 1) {
    sVar3 = resident_ratan2_80030d54(*(int *)(iVar8 + 0x68) - *(int *)(iVar7 + 8) >> 0xc,
                         *(int *)(iVar8 + 0x70) - *(int *)(iVar7 + 0x10) >> 0xc);
    sVar2 = *(short *)(iVar7 + 0x1a);
    uVar4 = sVar3 - sVar2 & 0x3fff;
    if (0x1fff < uVar4) {
      uVar4 = uVar4 | 0xc000;
    }
    if ((short)uVar4 < 0x41) {
      sVar3 = sVar2 + -0x40;
      if (-0x41 < (short)uVar4) {
        sVar3 = sVar2 + uVar4;
      }
    }
    else {
      sVar3 = sVar2 + 0x40;
    }
    *(short *)(iVar7 + 0x1a) = sVar3;
    if (uVar4 == 0) {
      *(undefined *)(iVar8 + 100) = 2;
    }
  }
  else if (bVar1 < 2) {
    if (bVar1 == 0) {
      *(undefined *)(iVar8 + 100) = 1;
      *(undefined4 *)(iVar7 + 0x38) = 0;
      *(undefined4 *)(iVar7 + 0x3c) = 0;
      *(undefined4 *)(iVar7 + 0x40) = 0;
      *(undefined4 *)(iVar7 + 0x20) = 0;
      *(undefined4 *)(iVar7 + 0x24) = 0;
      *(undefined4 *)(iVar7 + 0x28) = 0;
      *(undefined2 *)(iVar8 + 0x80) = 0;
      *(undefined2 *)(iVar8 + 0x82) = 0;
      *(undefined2 *)(iVar8 + 0x84) = 0;
    }
    else {
      *(undefined *)(iVar8 + 100) = 0;
    }
  }
  else if (bVar1 == 2) {
    sVar2 = (&DAT_800104ac)[(*(ushort *)(iVar7 + 0x1a) & 0x3fff) + 0x1000];
    iVar5 = *(int *)(iVar7 + 8) +
            ((short)(&DAT_800104ac)[*(ushort *)(iVar7 + 0x1a) & 0x3fff] * 5 >> 2);
    *(int *)(iVar7 + 8) = iVar5;
    iVar6 = *(int *)(iVar7 + 0x10) + (sVar2 * 5 >> 2);
    *(int *)(iVar7 + 0x10) = iVar6;
    iVar5 = *(int *)(iVar8 + 0x68) - iVar5 >> 0xc;
    if (iVar5 < 0) {
      iVar5 = -iVar5;
    }
    iVar6 = *(int *)(iVar8 + 0x70) - iVar6 >> 0xc;
    if (iVar5 < 5) {
      if (iVar6 < 0) {
        iVar6 = -iVar6;
      }
      if (iVar6 < 5) {
        *(int *)(iVar7 + 8) = *(int *)(iVar8 + 0x68);
        *(undefined4 *)(iVar7 + 0x10) = *(undefined4 *)(iVar8 + 0x70);
        *(undefined *)(iVar8 + 100) = 3;
      }
    }
  }
  else if (bVar1 == 3) {
    *(undefined *)(iVar8 + 99) = 0xff;
  }
  else {
    *(undefined *)(iVar8 + 100) = 0;
  }
  return;
}



/* 8004a2d8 */
/* upstream candidate. Purpose unresolved */


void resident_st_loop_8004a2d8(int param_1)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = iGp0000034c + param_1 * 0xb8;
  bVar1 = *(byte *)(iVar3 + 100);
  if (bVar1 == 1) {
    if (*(short *)(iVar3 + 0x80) == 0) {
      *(undefined *)(iVar3 + 100) = 2;
    }
  }
  else if (bVar1 < 2) {
    if (bVar1 == 0) {
      iVar2 = resident_turn_level_80044034();
      if (iVar2 == 0) {
        *(undefined *)(iVar3 + 100) = 1;
        *(undefined2 *)(iVar3 + 0x80) = 0x4000;
      }
    }
    else {
      *(undefined *)(iVar3 + 100) = 0;
    }
  }
  else if (bVar1 == 2) {
    *(undefined *)(iVar3 + 99) = 0xff;
  }
  else {
    *(undefined *)(iVar3 + 100) = 0;
  }
  return;
}



/* 8004a394 */
/* upstream candidate. Purpose unresolved */


void resident_st_half_loop_8004a394(int param_1)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = iGp0000034c + param_1 * 0xb8;
  bVar1 = *(byte *)(iVar3 + 100);
  if (bVar1 == 1) {
    if (*(short *)(iVar3 + 0x80) == 0) {
      *(undefined *)(iVar3 + 100) = 2;
    }
  }
  else if (bVar1 < 2) {
    if (bVar1 == 0) {
      iVar2 = resident_turn_level_80044034();
      if (iVar2 == 0) {
        *(undefined *)(iVar3 + 100) = 1;
        *(undefined2 *)(iVar3 + 0x80) = 0x2000;
      }
    }
    else {
      *(undefined *)(iVar3 + 100) = 0;
    }
  }
  else if (bVar1 == 2) {
    iVar2 = resident_turn_level_80044034();
    if (iVar2 == 0) {
      *(undefined *)(iVar3 + 100) = 3;
    }
  }
  else if (bVar1 == 3) {
    *(undefined *)(iVar3 + 99) = 0xff;
  }
  else {
    *(undefined *)(iVar3 + 100) = 0;
  }
  return;
}



/* 8004a474 */
/* upstream candidate. Purpose unresolved */


void resident_st_roll_away_8004a474(int param_1)

{
  byte bVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = iGp0000034c + param_1 * 0xb8;
  bVar1 = *(byte *)(iVar4 + 100);
  iVar5 = *(int *)(param_1 * 4 + iGp000002e8);
  if (bVar1 == 1) goto LAB_8004a540;
  if (1 < bVar1) {
    if (bVar1 != 2) {
      *(undefined *)(iVar4 + 100) = 0;
      return;
    }
    *(undefined *)(iVar4 + 99) = 0xff;
    return;
  }
  if (bVar1 != 0) {
    *(undefined *)(iVar4 + 100) = 0;
    return;
  }
  iVar3 = *(int *)(iVar5 + 0x10);
  if (iVar3 < 1) {
    if (iVar3 < 0) {
      sVar2 = 0x4000 - *(short *)(iVar5 + 0x1c);
      goto LAB_8004a534;
    }
    if (iVar3 == 0) {
      sVar2 = -0x4000;
      if ((*(uint *)(iVar5 + 8) & 1) == 0) {
        sVar2 = 0x4000;
      }
      goto LAB_8004a534;
    }
  }
  else {
    sVar2 = -0x4000 - *(short *)(iVar5 + 0x1c);
LAB_8004a534:
    *(short *)(iVar4 + 0x84) = sVar2;
  }
  *(undefined *)(iVar4 + 100) = 1;
LAB_8004a540:
  if (*(short *)(iVar4 + 0x84) == 0) {
    *(undefined *)(iVar4 + 100) = 2;
    return;
  }
  return;
}



/* 8004a56c */
/* upstream candidate. Purpose unresolved */


void resident_st_roll_drop_8004a56c(int param_1)

{
  byte bVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = iGp0000034c + param_1 * 0xb8;
  bVar1 = *(byte *)(iVar3 + 100);
  iVar4 = *(int *)(param_1 * 4 + iGp000002e8);
  if (bVar1 != 1) {
    if (1 < bVar1) {
      if (bVar1 != 2) {
        *(undefined *)(iVar3 + 100) = 0;
        return;
      }
      *(undefined *)(iVar3 + 99) = 0xff;
      return;
    }
    if (bVar1 != 0) {
      *(undefined *)(iVar3 + 100) = 0;
      return;
    }
    if (*(int *)(iVar4 + 0x10) < 1) {
      if (*(int *)(iVar4 + 0x10) < 0) {
        sVar2 = 0x4000 - *(short *)(iVar4 + 0x1c);
      }
      else {
        sVar2 = -0x4000;
        if ((*(uint *)(iVar4 + 8) & 1) == 0) {
          sVar2 = 0x4000;
        }
      }
    }
    else {
      sVar2 = -0x4000 - *(short *)(iVar4 + 0x1c);
    }
    *(short *)(iVar3 + 0x84) = sVar2;
    *(undefined *)(iVar3 + 100) = 1;
  }
  *(undefined4 *)(iVar4 + 0x24) = 0xfffeb000;
  *(uint *)(iVar4 + 0x54) = *(uint *)(iVar4 + 0x54) | 0x200000;
  if (*(short *)(iVar3 + 0x84) == 0) {
    *(undefined4 *)(iVar4 + 0x24) = 0;
    *(undefined *)(iVar3 + 100) = 2;
    return;
  }
  return;
}



/* 8004a678 */
/* upstream candidate. Purpose unresolved */


void resident_st_break_8004a678(int param_1,undefined4 param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint *puVar2;
  short sVar3;
  byte bVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  
  iVar5 = iGp0000034c + param_1 * 0xb8;
  if ((((**(byte **)(param_1 * 0x40 + iGp00000384 + 0x18) < 2) ||
       (sVar3 = *(short *)(iGp000002ec + 0x38c), sVar3 == 0x20)) || (sVar3 == 0x2f)) ||
     (sVar3 == 0x35)) {
    bVar4 = *(byte *)(iVar5 + 100);
    if (bVar4 != 2) {
      if (2 < bVar4) {
        if (bVar4 != 3) goto LAB_8004a710;
        sVar3 = *(short *)(iVar5 + 0x80);
        goto code_r0x8004a760;
      }
      if (bVar4 != 0) {
        *(undefined *)(iVar5 + 100) = 0;
        return;
      }
      *(undefined2 *)(iVar5 + 0x82) = 0;
      *(undefined2 *)(iVar5 + 0x80) = 0;
      *(undefined *)(iVar5 + 100) = 2;
      *(undefined2 *)(iVar5 + 0x84) = *(undefined2 *)(iVar5 + 0x7c);
    }
    if (*(short *)(iVar5 + 0x84) == 0) {
      *(undefined *)(iVar5 + 100) = 3;
      *(undefined2 *)(iVar5 + 0x80) = *(undefined2 *)(iVar5 + 0x78);
      return;
    }
  }
  else {
    bVar4 = *(byte *)(iVar5 + 100);
    if (bVar4 != 1) {
      if (1 < bVar4) {
LAB_8004a710:
        if (bVar4 == 4) {
          *(undefined *)(iVar5 + 99) = 0xff;
          return;
        }
        *(undefined *)(iVar5 + 100) = 0;
        return;
      }
      if (bVar4 != 0) {
        *(undefined *)(iVar5 + 100) = 0;
        return;
      }
      uVar1 = iVar5 + 0x7bU & 3;
      uVar7 = iVar5 + 0x78U & 3;
      uVar6 = (*(int *)((iVar5 + 0x7bU) - uVar1) << (3 - uVar1) * 8 |
              param_3 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar7) * 8 |
              *(uint *)((iVar5 + 0x78U) - uVar7) >> uVar7 * 8;
      uVar1 = iVar5 + 0x7fU & 3;
      uVar7 = iVar5 + 0x7cU & 3;
      uVar7 = (*(int *)((iVar5 + 0x7fU) - uVar1) << (3 - uVar1) * 8 |
              param_4 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar7) * 8 |
              *(uint *)((iVar5 + 0x7cU) - uVar7) >> uVar7 * 8;
      uVar1 = iVar5 + 0x83U & 3;
      puVar2 = (uint *)((iVar5 + 0x83U) - uVar1);
      *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | uVar6 >> (3 - uVar1) * 8;
      uVar1 = iVar5 + 0x80U & 3;
      puVar2 = (uint *)((iVar5 + 0x80U) - uVar1);
      *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar6 << uVar1 * 8;
      uVar1 = iVar5 + 0x87U & 3;
      puVar2 = (uint *)((iVar5 + 0x87U) - uVar1);
      *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | uVar7 >> (3 - uVar1) * 8;
      uVar1 = iVar5 + 0x84U & 3;
      puVar2 = (uint *)((iVar5 + 0x84U) - uVar1);
      *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar7 << uVar1 * 8;
      *(undefined *)(iVar5 + 100) = 1;
    }
    if (*(short *)(iVar5 + 0x80) != 0) {
      return;
    }
    sVar3 = *(short *)(iVar5 + 0x84);
code_r0x8004a760:
    if (sVar3 == 0) {
      *(undefined *)(iVar5 + 100) = 4;
      return;
    }
  }
  return;
}



/* 8004a7e8 */
/* upstream candidate. switch dispatch */


void resident_st_split_8004a7e8(int param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = iGp0000034c + param_1 * 0xb8;
  iVar5 = *(int *)(param_1 * 4 + iGp000002e8);
  iVar4 = *(int *)(param_1 * 0x40 + iGp00000384 + 0x14);
  switch(*(undefined *)(iVar6 + 100)) {
  case 0:
    *(undefined *)(iVar6 + 0x61) = 0;
    iVar4 = resident_turn_level_80044034(param_1);
    if (iVar4 == 0) {
      *(undefined *)(iVar6 + 0x61) = 9;
      *(undefined4 *)(iVar5 + 0x28) = 0;
      *(undefined4 *)(iVar5 + 0x24) = 0;
      *(undefined4 *)(iVar5 + 0x20) = 0;
      *(undefined *)(iVar6 + 100) = 1;
      *(undefined2 *)(iVar6 + 0x84) = *(undefined2 *)(iVar6 + 0x7c);
    }
    break;
  case 1:
    if (*(short *)(iVar6 + 0x84) == 0) {
      *(undefined *)(iVar6 + 100) = 2;
    }
    break;
  case 2:
    iVar3 = *(int *)(iVar5 + 0x38);
    iVar2 = iVar3;
    if (iVar3 < 0) {
      iVar2 = -iVar3;
    }
    if (0xa000 < iVar2) {
      *(int *)(iVar5 + 0x38) = iVar3 >> 1;
    }
    iVar3 = *(int *)(iVar5 + 0x40);
    iVar2 = iVar3;
    if (iVar3 < 0) {
      iVar2 = -iVar3;
    }
    if (0xa000 < iVar2) {
      *(int *)(iVar5 + 0x40) = iVar3 >> 1;
    }
    iVar4 = (int)*(short *)(iVar4 + 0x1a) << 1;
    if (*(short *)(iVar6 + 0x78) < iVar4) {
      iVar4 = (int)*(short *)(iVar6 + 0x78);
    }
    *(short *)(iVar5 + 0x18) = *(short *)(iVar5 + 0x18) + (short)iVar4;
    uVar1 = (uint)*(ushort *)(iVar6 + 0x78) - iVar4;
    *(short *)(iVar6 + 0x78) = (short)uVar1;
    if ((uVar1 & 0xffff) == 0) {
      *(undefined *)(iVar6 + 100) = 3;
    }
    break;
  case 3:
    *(undefined *)(iVar6 + 0x61) = 10;
    if (*(short *)(iVar5 + 0x18) < 1) {
LAB_8004a9b0:
      if (-0x1000 < *(short *)(iVar5 + 0x18)) {
        *(short *)(iVar5 + 0x18) = *(short *)(iVar5 + 0x18) - *(short *)(iVar4 + 0x1a);
      }
    }
    else {
      iVar2 = (int)*(short *)(iVar5 + 0x1c);
      if (iVar2 < 0) {
        iVar2 = -iVar2;
      }
      if (0xfff < iVar2) goto LAB_8004a9b0;
      if (*(short *)(iVar4 + 0x1a) < *(short *)(iVar5 + 0x18)) {
        *(short *)(iVar5 + 0x18) = *(short *)(iVar5 + 0x18) - *(short *)(iVar4 + 0x1a);
      }
    }
    if ((*(int *)(iVar4 + 0xc) <= *(int *)(iVar5 + 0x28)) &&
       ((*(short *)(iVar6 + 0x7a) != 0 || (iVar4 = resident_turn_level_80044034(param_1), iVar4 == 0)))) {
      *(undefined *)(iVar6 + 100) = 4;
    }
    break;
  case 4:
    *(undefined *)(iVar6 + 99) = 0xff;
    break;
  default:
    *(undefined *)(iVar6 + 100) = 0;
  }
  return;
}



/* 8004aa3c */
/* upstream candidate. invokes trap */


void resident_st_circle_8004aa3c(int param_1)

{
  byte bVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar7 = iGp0000034c + param_1 * 0xb8;
  iVar4 = *(int *)(param_1 * 4 + iGp000002e8);
  iVar6 = 0x1c20;
  if (*(short *)(iGp000002ec + 0x38c) == 0x1a) {
    iVar6 = 0xa8c;
    iVar8 = 0x5000;
  }
  else {
    iVar8 = 0x4000;
  }
  bVar1 = *(byte *)(iVar7 + 100);
  *(undefined *)(iVar7 + 0x61) = 9;
  if (bVar1 == 1) {
    iVar3 = (int)*(short *)(iVar7 + 0x66) << 0xf;
    if (iVar6 == 0) {
      trap(0x1c00);
    }
    if ((iVar6 == -1) && (iVar3 == -0x80000000)) {
      trap(0x1800);
    }
    uVar5 = iVar3 / iVar6 & 0x3fff;
    sVar2 = (&DAT_800104ac)[uVar5 + 0x1000];
    *(int *)(iVar4 + 8) = (short)(&DAT_800104ac)[uVar5] * -0x800 + -0x2420000;
    *(int *)(iVar4 + 0x10) = sVar2 * -0x800 + -0xca34000;
    if (*(short *)(iVar7 + 0x66) == iVar6) {
      *(undefined4 *)(iVar4 + 0xc) = 0xff59a000;
      *(undefined *)(iVar7 + 100) = 2;
    }
    else {
      *(int *)(iVar4 + 0xc) = -0xa66000 - iVar8 * (iVar6 - *(short *)(iVar7 + 0x66));
    }
    *(short *)(iVar4 + 0x1a) = (short)uVar5 + -0x1000;
    iVar6 = iVar6 - *(short *)(iVar7 + 0x66);
    if (iVar6 < *(short *)(iVar4 + 0x1c)) {
      *(short *)(iVar4 + 0x1c) = (short)iVar6;
      return;
    }
  }
  else {
    if (bVar1 < 2) {
      if (bVar1 != 0) {
        *(undefined *)(iVar7 + 100) = 0;
        return;
      }
      *(undefined4 *)(iVar4 + 8) = 0xfdbe0000;
      *(undefined4 *)(iVar4 + 0x10) = 0xf15cc000;
      *(undefined2 *)(iVar4 + 0x18) = 0;
      *(undefined2 *)(iVar4 + 0x1a) = 0;
      *(undefined2 *)(iVar4 + 0x1c) = 0x400;
      *(undefined4 *)(iVar4 + 0x38) = 0;
      *(undefined4 *)(iVar4 + 0x3c) = 0;
      *(undefined4 *)(iVar4 + 0x40) = 0;
      *(undefined4 *)(iVar4 + 0x20) = 0;
      *(undefined4 *)(iVar4 + 0x24) = 0;
      *(undefined4 *)(iVar4 + 0x28) = 0;
      *(int *)(iVar4 + 0xc) = -0xa66000 - iVar8 * iVar6;
      *(undefined *)(iVar7 + 100) = 1;
      return;
    }
    if (bVar1 == 2) {
      iVar8 = *(int *)(iVar4 + 0xc);
      iVar6 = 0x130 - (*(short *)(iVar7 + 0x66) - iVar6);
      *(int *)(iVar4 + 8) = *(int *)(iVar4 + 8) + iVar6 * -0x200;
      if (iVar8 < -0x465fff) {
        if (iVar8 < -0x466000) {
          *(int *)(iVar4 + 0xc) = iVar8 + 0x8000;
        }
      }
      else {
        *(undefined4 *)(iVar4 + 0xc) = 0xffb9a000;
      }
      *(undefined4 *)(iVar4 + 0x10) = 0xf15cc000;
      if (iVar6 == 0) {
        *(undefined *)(iVar7 + 100) = 3;
        return;
      }
    }
    else if (bVar1 != 3) {
      *(undefined *)(iVar7 + 100) = 0;
      return;
    }
  }
  return;
}



/* 8004ac90 */
/* upstream candidate. Purpose unresolved */


void resident_st_fall_8004ac90(int param_1)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = iGp0000034c + param_1 * 0xb8;
  iVar3 = *(int *)(param_1 * 4 + iGp000002e8);
  bVar1 = *(byte *)(iVar4 + 100);
  iVar2 = *(int *)(param_1 * 0x40 + iGp00000384 + 0x14);
  *(undefined *)(iVar4 + 0x61) = 9;
  if (bVar1 == 1) {
    if (-*(int *)(iVar2 + 4) < *(int *)(iVar3 + 0x3c)) {
      *(int *)(iVar3 + 0x3c) = *(int *)(iVar3 + 0x3c) - *(int *)(iVar2 + 0x10);
    }
    if (*(int *)(iVar3 + 0xc) < -0x19000000) {
      *(undefined *)(iVar4 + 100) = 2;
      return;
    }
    return;
  }
  if (bVar1 < 2) {
    if (bVar1 != 0) {
      *(undefined *)(iVar4 + 100) = 0;
      return;
    }
    *(undefined4 *)(iVar3 + 0x38) = 0;
    *(undefined4 *)(iVar3 + 0x3c) = 0;
    *(undefined4 *)(iVar3 + 0x40) = 0;
    *(undefined4 *)(iVar3 + 0x20) = 0;
    *(undefined4 *)(iVar3 + 0x24) = 0;
    *(undefined4 *)(iVar3 + 0x28) = 0;
    *(undefined *)(iVar4 + 100) = 1;
    return;
  }
  if (bVar1 == 2) {
    *(undefined4 *)(iVar3 + 0x3c) = 0;
    return;
  }
  if (bVar1 != 3) {
    *(undefined *)(iVar4 + 100) = 0;
    return;
  }
  *(undefined *)(iVar4 + 99) = 0xff;
  return;
}



/* 8004ad98 */
/* upstream candidate. loop */


void resident_st_ghost_8004ad98(int param_1)

{
  byte bVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  undefined *puVar5;
  char *pcVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  undefined4 uVar12;
  uint in_t4;
  uint in_t5;
  undefined4 uVar13;
  undefined4 uVar14;
  
  iVar11 = iGp0000034c + param_1 * 0xb8;
  iVar8 = piGp000002e8[param_1];
  iVar9 = *piGp000002e8;
  bVar1 = *(byte *)(iVar11 + 100);
  *(undefined *)(iVar11 + 0x61) = 9;
  if (bVar1 == 1) {
    uVar10 = *(uint *)(iGp000002ec + 0x24) & 0x3f;
    iVar11 = uVar10 * 0x18;
    pcVar6 = (char *)(uVar10 + 0x800c77a0);
    uVar13 = *(undefined4 *)(&DAT_800c71a4 + iVar11);
    uVar14 = *(undefined4 *)(&DAT_800c71a8 + iVar11);
    uVar12 = *(undefined4 *)(iVar11 + -0x7ff38e54);
    *(undefined4 *)(iVar8 + 8) = *(undefined4 *)(&DAT_800c71a0 + iVar11);
    *(undefined4 *)(iVar8 + 0xc) = uVar13;
    *(undefined4 *)(iVar8 + 0x10) = uVar14;
    *(undefined4 *)(iVar8 + 0x14) = uVar12;
    uVar12 = *(undefined4 *)(&DAT_800c71b4 + iVar11);
    *(undefined4 *)(iVar8 + 0x18) = *(undefined4 *)(&DAT_800c71b0 + iVar11);
    *(undefined4 *)(iVar8 + 0x1c) = uVar12;
    if (*pcVar6 == '\0') {
      *(undefined2 *)(iVar8 + 0x4e) = 0;
    }
    uVar13 = *(undefined4 *)(iVar9 + 0xc);
    uVar14 = *(undefined4 *)(iVar9 + 0x10);
    uVar12 = *(undefined4 *)(iVar9 + 0x14);
    *(undefined4 *)(&DAT_800c71a0 + iVar11) = *(undefined4 *)(iVar9 + 8);
    *(undefined4 *)(&DAT_800c71a4 + iVar11) = uVar13;
    *(undefined4 *)(&DAT_800c71a8 + iVar11) = uVar14;
    *(undefined4 *)(iVar11 + -0x7ff38e54) = uVar12;
    uVar12 = *(undefined4 *)(iVar9 + 0x1c);
    *(undefined4 *)(&DAT_800c71b0 + iVar11) = *(undefined4 *)(iVar9 + 0x18);
    *(undefined4 *)(&DAT_800c71b4 + iVar11) = uVar12;
    if (*(short *)(iVar9 + 0x4e) < 1) {
      *pcVar6 = '\0';
    }
    else {
      *pcVar6 = '\x01';
    }
    uVar13 = *(undefined4 *)(iVar9 + 0x3c);
    uVar14 = *(undefined4 *)(iVar9 + 0x40);
    uVar12 = *(undefined4 *)(iVar9 + 0x44);
    *(undefined4 *)(iVar8 + 0x38) = *(undefined4 *)(iVar9 + 0x38);
    *(undefined4 *)(iVar8 + 0x3c) = uVar13;
    *(undefined4 *)(iVar8 + 0x40) = uVar14;
    *(undefined4 *)(iVar8 + 0x44) = uVar12;
    return;
  }
  if (bVar1 < 2) {
    iVar8 = 0;
    if (bVar1 != 0) {
      *(undefined *)(iVar11 + 100) = 0;
      return;
    }
    piVar7 = (int *)&DAT_800c71a0;
    do {
      iVar4 = 0x40 - iVar8;
      *piVar7 = *(int *)(iVar9 + 8) - *(int *)(iVar9 + 0x38) * iVar4;
      piVar7[1] = *(int *)(iVar9 + 0xc) - *(int *)(iVar9 + 0x3c) * iVar4;
      puVar5 = (undefined *)(iVar8 + -0x7ff38860);
      iVar8 = iVar8 + 1;
      piVar7[2] = *(int *)(iVar9 + 0x10) - *(int *)(iVar9 + 0x40) * iVar4;
      uVar10 = iVar9 + 0x1bU & 3;
      uVar2 = iVar9 + 0x18U & 3;
      in_t4 = (*(int *)((iVar9 + 0x1bU) - uVar10) << (3 - uVar10) * 8 |
              in_t4 & 0xffffffffU >> (uVar10 + 1) * 8) & -1 << (4 - uVar2) * 8 |
              *(uint *)((iVar9 + 0x18U) - uVar2) >> uVar2 * 8;
      uVar10 = iVar9 + 0x1fU & 3;
      uVar2 = iVar9 + 0x1cU & 3;
      in_t5 = (*(int *)((iVar9 + 0x1fU) - uVar10) << (3 - uVar10) * 8 |
              in_t5 & 0xffffffffU >> (uVar10 + 1) * 8) & -1 << (4 - uVar2) * 8 |
              *(uint *)((iVar9 + 0x1cU) - uVar2) >> uVar2 * 8;
      uVar10 = (uint)(undefined *)((int)piVar7 + 0x13) & 3;
      puVar3 = (uint *)((undefined *)((int)piVar7 + 0x13) + -uVar10);
      *puVar3 = *puVar3 & -1 << (uVar10 + 1) * 8 | in_t4 >> (3 - uVar10) * 8;
      piVar7[4] = in_t4;
      uVar10 = (uint)(undefined *)((int)piVar7 + 0x17) & 3;
      puVar3 = (uint *)((undefined *)((int)piVar7 + 0x17) + -uVar10);
      *puVar3 = *puVar3 & -1 << (uVar10 + 1) * 8 | in_t5 >> (3 - uVar10) * 8;
      piVar7[5] = in_t5;
      piVar7 = piVar7 + 6;
      *puVar5 = 1;
    } while (iVar8 < 0x40);
    *(undefined *)(iVar11 + 100) = 1;
    return;
  }
  if (bVar1 != 2) {
    *(undefined *)(iVar11 + 100) = 0;
    return;
  }
  *(undefined *)(iVar11 + 99) = 0xff;
  return;
}



/* 8004afac */
/* upstream candidate. Purpose unresolved */


void resident_st_level_band_8004afac(int param_1)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 local_28;
  int local_24;
  undefined4 local_20;
  
  iVar4 = iGp0000034c + param_1 * 0xb8;
  iVar5 = *(int *)(param_1 * 4 + iGp000002e8);
  iVar2 = *(int *)(param_1 * 0x40 + iGp00000384 + 0x18);
  bVar1 = *(byte *)(iVar4 + 100);
  local_24 = *(int *)(iVar2 + 8);
  iVar2 = *(int *)(iVar2 + 4);
  if (bVar1 == 1) {
    iVar5 = *(int *)(iVar5 + 0xc);
    if (local_24 < iVar5) {
      local_20 = 0;
      local_28 = 0;
      local_24 = iVar2;
      resident_climb_toward_80044360(param_1,&local_28);
      return;
    }
    if (iVar5 < iVar2) {
      local_20 = 0;
      local_28 = 0;
      resident_climb_toward_80044360(param_1,&local_28);
      return;
    }
  }
  else {
    if (1 < bVar1) {
      if (bVar1 != 2) {
        *(undefined *)(iVar4 + 100) = 0;
        return;
      }
      *(undefined *)(iVar4 + 99) = 0xff;
      return;
    }
    if (bVar1 != 0) {
      *(undefined *)(iVar4 + 100) = 0;
      return;
    }
    iVar3 = resident_level_off_8004409c(param_1);
    if (iVar3 != 0) {
      return;
    }
    iVar5 = *(int *)(iVar5 + 0xc);
    if ((local_24 < iVar5) || (iVar5 < iVar2)) {
      *(undefined *)(iVar4 + 100) = 1;
      return;
    }
  }
  *(undefined *)(iVar4 + 100) = 2;
  return;
}



/* 8004b108 */
/* upstream candidate. Purpose unresolved */


void resident_st_turn_back_8004b108(int param_1)

{
  byte bVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  ushort uVar5;
  int iVar6;
  int iVar7;
  int local_20;
  
  iVar6 = iGp0000034c + param_1 * 0xb8;
  bVar1 = *(byte *)(iVar6 + 100);
  iVar7 = *(int *)(param_1 * 4 + iGp000002e8);
  if (bVar1 == 1) {
    if (*(short *)(iVar6 + 0x84) == 0) {
      *(undefined *)(iVar6 + 100) = 2;
      *(undefined2 *)(iVar6 + 0x80) = *(undefined2 *)(iVar6 + 0x78);
    }
    goto LAB_8004b2c4;
  }
  if (1 < bVar1) {
    if (bVar1 == 2) {
      *(undefined *)(iVar6 + 0x61) = 2;
      if (*(short *)(iVar6 + 0x80) != 0) {
        return;
      }
      *(undefined *)(iVar6 + 100) = 3;
      *(undefined *)(iVar6 + 0x61) = 0;
      return;
    }
    if (bVar1 != 3) {
      *(undefined *)(iVar6 + 100) = 0;
      return;
    }
    *(undefined *)(iVar6 + 0x61) = 0;
    *(undefined *)(iVar6 + 99) = 0xff;
    return;
  }
  if (bVar1 != 0) {
    *(undefined *)(iVar6 + 100) = 0;
    return;
  }
  sVar3 = *(short *)(iGp000002ec + 0x38c);
  if (((sVar3 == 0x20) || (sVar3 == 0x2f)) || (sVar3 == 0x35)) {
    local_20 = (*(int *)(iVar7 + 8) >> 0xc) + 0xe000;
    iVar4 = (*(int *)(iVar7 + 0x10) >> 0xc) + 0x2000;
  }
  else {
    local_20 = *(int *)(iVar7 + 8) >> 0xc;
    iVar4 = *(int *)(iVar7 + 0x10) >> 0xc;
  }
  sVar3 = resident_ratan2_80030d54(local_20,iVar4);
  uVar5 = (sVar3 - *(short *)(iVar7 + 0x1a)) + 0xe000U & 0x3fff;
  if (0x1fff < uVar5) {
    uVar5 = uVar5 | 0xc000;
  }
  *(ushort *)(iVar6 + 0x78) = uVar5;
  *(undefined2 *)(iVar6 + 0x82) = 0;
  *(undefined2 *)(iVar6 + 0x80) = 0;
  if ((short)uVar5 < 1) {
    sVar3 = -0x1000;
    if ((short)uVar5 < 0) {
      sVar2 = *(short *)(iVar7 + 0x1c);
      goto code_r0x8004b268;
    }
    *(undefined2 *)(iVar6 + 0x84) = 0;
  }
  else {
    sVar2 = *(short *)(iVar7 + 0x1c);
    sVar3 = 0x1000;
code_r0x8004b268:
    *(short *)(iVar6 + 0x84) = sVar3 - sVar2;
  }
  uVar5 = *(ushort *)(iVar6 + 0x84) & 0x3fff;
  *(ushort *)(iVar6 + 0x84) = uVar5;
  if (0x1fff < uVar5) {
    *(ushort *)(iVar6 + 0x84) = uVar5 + 0xc000;
  }
  *(undefined *)(iVar6 + 100) = 1;
LAB_8004b2c4:
  *(undefined *)(iVar6 + 0x61) = 2;
  return;
}



/* 8004b308 */
/* upstream candidate. Purpose unresolved */


void resident_st_explode_8004b308(int param_1)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = iGp0000034c + param_1 * 0xb8;
  bVar1 = *(byte *)(iVar2 + 100);
  iVar3 = *(int *)(param_1 * 4 + iGp000002e8);
  if (bVar1 == 1) {
    *(undefined *)(iVar2 + 100) = 2;
  }
  else if (bVar1 < 2) {
    if (bVar1 == 0) {
      *(undefined *)(iVar2 + 100) = 1;
      resident_explosion_fall_80081298(iVar3 + 8,iVar3 + 0x38,*(short *)(iVar3 + 0x48) == 0x2c);
    }
    else {
      *(undefined *)(iVar2 + 100) = 0;
    }
  }
  else if (bVar1 == 2) {
    resident_entity_destroy_80038320(param_1,iVar3,0);
  }
  else {
    *(undefined *)(iVar2 + 100) = 0;
  }
  return;
}



/* 8004b3c8 */
/* upstream candidate. Purpose unresolved */


void resident_st_crash_smoke_8004b3c8(int param_1)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = iGp0000034c + param_1 * 0xb8;
  bVar1 = *(byte *)(iVar4 + 100);
  iVar2 = *(int *)(param_1 * 4 + iGp000002e8);
  if (bVar1 == 1) {
    iVar3 = iVar2 + 8;
    resident_smoke_80081c30(iVar3,iVar2 + 0x38,(int)*(short *)(iVar4 + 0x66),1);
    if ((int)((*(uint *)(iVar2 + 8) & 0x1f) + 0x10) <= (int)*(short *)(iVar4 + 0x66)) {
      resident_explosion_fall_80081298(iVar3,iVar2 + 0x38,0);
      resident_sound_at_8002f3c0(0x1b,iVar3,0);
      *(undefined *)(iVar4 + 100) = 2;
    }
  }
  else if (bVar1 < 2) {
    if (bVar1 == 0) {
      *(undefined *)(iVar4 + 100) = 1;
    }
    else {
      *(undefined *)(iVar4 + 100) = 0;
    }
  }
  else if (bVar1 == 2) {
    resident_entity_destroy_80038320(param_1);
  }
  else {
    *(undefined *)(iVar4 + 100) = 0;
  }
  return;
}



/* 8004b4d8 */
/* upstream candidate. invokes rand */


void resident_st_crash_spin_8004b4d8(int param_1)

{
  byte bVar1;
  ushort uVar2;
  short sVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  
  iVar7 = iGp0000034c + param_1 * 0xb8;
  bVar1 = *(byte *)(iVar7 + 100);
  iVar6 = *(int *)(param_1 * 4 + iGp000002e8);
  if (bVar1 == 1) {
    *(uint *)(iVar6 + 0x54) = *(uint *)(iVar6 + 0x54) | 0x800000;
    *(int *)(iVar6 + 0x3c) = *(int *)(iVar6 + 0x3c) + 0x400;
    resident_smoke_80081c30(iVar6 + 8,iVar6 + 0x38,(int)*(short *)(iVar7 + 0x66),0);
    sVar3 = *(short *)(iGp000002ec + 0x38c);
    if (((sVar3 == 0x20) || (sVar3 == 0x2f)) || (iVar4 = -0x800000, sVar3 == 0x35)) {
      iVar4 = 0;
    }
    if (iVar4 < *(int *)(iVar6 + 0xc)) {
      resident_explosion_fall_80081298(iVar6 + 8,iVar6 + 0x38,0);
      resident_sound_at_8002f3c0(0x1b,iVar6 + 8,0);
      *(undefined *)(iVar7 + 100) = 2;
    }
  }
  else if (bVar1 < 2) {
    if (bVar1 == 0) {
      *(undefined2 *)(iVar7 + 0x84) = 0;
      *(undefined2 *)(iVar7 + 0x82) = 0;
      *(undefined2 *)(iVar7 + 0x80) = 0;
      *(undefined2 *)(iVar7 + 8) = 0;
      *(undefined2 *)(iVar7 + 6) = 0;
      *(undefined2 *)(iVar7 + 4) = 0;
      *(undefined4 *)(iVar6 + 0x28) = 0;
      *(undefined4 *)(iVar6 + 0x24) = 0;
      *(undefined4 *)(iVar6 + 0x20) = 0;
      *(undefined2 *)(iVar6 + 0x30) = 0;
      *(undefined2 *)(iVar6 + 0x32) = 0;
      *(undefined2 *)(iVar6 + 0x34) = 0;
      *(uint *)(iVar6 + 0x54) = *(uint *)(iVar6 + 0x54) | 0x800000;
      iVar4 = rand();
      uVar5 = *(uint *)(iGp000002e0 + 0xc) & 3;
      uVar2 = (ushort)iVar4;
      if (uVar5 == 1) {
        *(ushort *)(iVar6 + 0x32) = (uVar2 & 0xff) - 0x80;
      }
      else if (uVar5 < 2) {
        if (uVar5 != 0) {
          *(undefined *)(iVar7 + 100) = 1;
          return;
        }
        *(ushort *)(iVar6 + 0x34) = (uVar2 & 0x3ff) - 0x200;
      }
      else {
        if (uVar5 == 2) {
          sVar3 = (uVar2 & 0xff) - 0x80;
        }
        else {
          if (uVar5 != 3) {
            *(undefined *)(iVar7 + 100) = 1;
            return;
          }
          sVar3 = -0x10;
        }
        *(short *)(iVar6 + 0x30) = sVar3;
      }
      *(undefined *)(iVar7 + 100) = 1;
    }
    else {
      *(undefined *)(iVar7 + 100) = 0;
    }
  }
  else if (bVar1 == 2) {
    resident_entity_destroy_80038320(param_1);
  }
  else {
    *(undefined *)(iVar7 + 100) = 0;
  }
  return;
}



/* 8004b6e4 */
/* upstream candidate. Purpose unresolved */


void resident_st_crash_dive_8004b6e4(int param_1)

{
  byte bVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = iGp0000034c + param_1 * 0xb8;
  bVar1 = *(byte *)(iVar4 + 100);
  iVar3 = *(int *)(param_1 * 4 + iGp000002e8);
  if (bVar1 == 1) {
    uVar2 = *(ushort *)(iVar3 + 0x1c);
    if ((*(short *)(iVar3 + 0x1c) < 0) && (-0x400 < *(short *)(iVar3 + 0x1c))) {
      *(ushort *)(iVar3 + 0x1c) = uVar2 - 4;
    }
    else if (uVar2 < 0x400) {
      *(ushort *)(iVar3 + 0x1c) = uVar2 + 4;
    }
    else if (((*(short *)(iVar3 + 0x18) < 0) && (-0x800 < *(short *)(iVar3 + 0x18))) ||
            (*(ushort *)(iVar3 + 0x18) < 0x800)) {
      *(ushort *)(iVar3 + 0x18) = *(ushort *)(iVar3 + 0x18) - 4;
    }
    iVar5 = iVar3 + 8;
    *(uint *)(iVar3 + 0x54) = *(uint *)(iVar3 + 0x54) | 0x800000;
    *(int *)(iVar3 + 0x3c) = *(int *)(iVar3 + 0x3c) + 0x29d;
    resident_smoke_80081c30(iVar5,iVar3 + 0x38,(int)*(short *)(iVar4 + 0x66),0);
    if (-0x800000 < *(int *)(iVar3 + 0xc)) {
      resident_explosion_fall_80081298(iVar5,iVar3 + 0x38,0);
      resident_sound_at_8002f3c0(0x1b,iVar5,0);
      *(undefined *)(iVar4 + 100) = 2;
    }
  }
  else if (bVar1 < 2) {
    if (bVar1 == 0) {
      *(undefined2 *)(iVar4 + 0x84) = 0;
      *(undefined2 *)(iVar4 + 0x82) = 0;
      *(undefined2 *)(iVar4 + 0x80) = 0;
      *(undefined2 *)(iVar4 + 8) = 0;
      *(undefined2 *)(iVar4 + 6) = 0;
      *(undefined2 *)(iVar4 + 4) = 0;
      *(undefined4 *)(iVar3 + 0x28) = 0;
      *(undefined4 *)(iVar3 + 0x24) = 0;
      *(undefined4 *)(iVar3 + 0x20) = 0;
      *(undefined *)(iVar4 + 100) = 1;
    }
    else {
      *(undefined *)(iVar4 + 100) = 0;
    }
  }
  else if (bVar1 == 2) {
    resident_entity_destroy_80038320(param_1);
  }
  else {
    *(undefined *)(iVar4 + 100) = 0;
  }
  return;
}



/* 8004b88c */
/* upstream candidate. invokes trap */


void resident_st_takeoff_8004b88c(int param_1)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar4 = iGp0000034c + param_1 * 0xb8;
  iVar3 = *(int *)(param_1 * 4 + iGp000002e8);
  bVar1 = *(byte *)(iVar4 + 100);
  iVar2 = param_1 * 0x40 + iGp00000384;
  iVar5 = *(int *)(iVar2 + 0x14);
  if (bVar1 == 1) {
    iVar2 = *(int *)(iVar3 + 0x28) + *(int *)(iVar4 + 0x14);
    *(int *)(iVar3 + 0x28) = iVar2;
    if (*(int *)(iVar5 + 0xc) <= iVar2) {
      *(undefined *)(iVar4 + 100) = 2;
      *(undefined2 *)(iVar4 + 0x80) = 0x400;
    }
  }
  else if (bVar1 < 2) {
    if (bVar1 == 0) {
      *(undefined4 *)(iVar3 + 0x40) = 0;
      *(undefined4 *)(iVar3 + 0x3c) = 0;
      *(undefined4 *)(iVar3 + 0x38) = 0;
      *(undefined4 *)(iVar3 + 0x28) = 0;
      *(undefined4 *)(iVar3 + 0x24) = 0;
      *(undefined4 *)(iVar3 + 0x20) = 0;
      iVar5 = *(int *)(iVar5 + 0xc);
      iVar2 = *(int *)(iVar4 + 0x70) << 1;
      iVar6 = iVar2 / iVar5;
      if (iVar5 == 0) {
        trap(0x1c00);
      }
      if ((iVar5 == -1) && (iVar2 == -0x80000000)) {
        trap(0x1800);
      }
      if (iVar6 == 0) {
        trap(0x1c00);
      }
      if ((iVar6 == -1) && (iVar5 == -0x80000000)) {
        trap(0x1800);
      }
      *(undefined *)(iVar4 + 100) = 1;
      *(int *)(iVar4 + 0x14) = iVar5 / iVar6;
    }
    else {
      *(undefined *)(iVar4 + 100) = 0;
    }
  }
  else if (bVar1 == 2) {
    if (*(int *)(iVar3 + 0xc) < *(int *)(*(int *)(iVar2 + 0x18) + 8)) {
      *(undefined *)(iVar4 + 100) = 3;
    }
  }
  else if (bVar1 == 3) {
    *(undefined *)(iVar4 + 99) = 0xff;
  }
  else {
    *(undefined *)(iVar4 + 100) = 0;
  }
  *(uint *)(iVar3 + 0x54) = *(uint *)(iVar3 + 0x54) | 0x200000;
  return;
}



/* 8004ba0c */
/* upstream candidate. loop */


void resident_formations_update_8004ba0c(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  if (bGp0000036a != 0) {
    iVar2 = 0;
    do {
      if ((*(uint *)(iVar2 + iGp00000380) & 1) != 0) {
        resident_formation_update_8004ba7c(iVar1);
      }
      iVar1 = iVar1 + 1;
      iVar2 = iVar2 + 0xc;
    } while (iVar1 < (int)(uint)bGp0000036a);
  }
  return;
}



/* 8004ba10 */
/* unresolved. loop */


void resident_entry_8004ba10(void)

{
  int in_v0;
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  if (in_v0 != 0) {
    iVar2 = 0;
    do {
      if ((*(uint *)(iVar2 + iGp00000380) & 1) != 0) {
        resident_formation_update_8004ba7c(iVar1);
      }
      iVar1 = iVar1 + 1;
      iVar2 = iVar2 + 0xc;
    } while (iVar1 < (int)(uint)bGp0000036a);
  }
  return;
}



/* 8004ba7c */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int resident_formation_update_8004ba7c(int param_1)

{
  int iVar1;
  undefined *puVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint *puVar6;
  int iVar7;
  int iVar8;
  undefined auStack_2f [15];
  undefined local_20 [8];
  
  uVar4 = 0;
  iVar8 = 0;
  iVar5 = iGp00000378 + param_1 * 0xc;
  iVar7 = iGp00000380 + param_1 * 0xc;
  iVar1 = iVar5;
  if (*(short *)(iVar5 + 2) != 0) {
    do {
      uVar3 = *(uint *)(&DAT_800c6fd0 + (uint)*(byte *)(iVar1 + 4) * 4);
      if ((uVar3 & 1) != 0) {
        if (uVar4 == 0) {
          *(byte *)(iVar7 + 6) = *(byte *)(iVar1 + 4);
          *(uint *)(&DAT_800c6fd0 + (uint)*(byte *)(iVar1 + 4) * 4) =
               *(uint *)(&DAT_800c6fd0 + (uint)*(byte *)(iVar1 + 4) * 4) & 0xffefffff;
        }
        else {
          *(uint *)(&DAT_800c6fd0 + (uint)*(byte *)(iVar1 + 4) * 4) = uVar3 | 0x100000;
        }
        local_20[uVar4] = *(undefined *)(iVar1 + 4);
        uVar4 = uVar4 + 1;
        if ((*(char *)(iVar7 + 7) != '\x01') &&
           ((*_DAT_800bd080 & 1 << (*(byte *)(iVar1 + 4) & 0x1f)) != 0)) {
          *(undefined *)(iVar7 + 7) = 1;
          *(undefined4 *)(iVar7 + 8) = 0;
        }
      }
      iVar8 = iVar8 + 1;
      iVar1 = iVar1 + 1;
    } while (iVar8 < (int)(uint)*(ushort *)(iVar5 + 2));
  }
  *(short *)(iVar7 + 4) = (short)uVar4;
  if ((uVar4 & 0xffff) < 2) {
    resident_formation_break_8004bda8(param_1);
  }
  if (*(uint **)(&DAT_800c6ed0 + (uint)*(byte *)(iVar7 + 6) * 4) == (uint *)0x0) {
    iVar1 = 1;
  }
  else {
    if ((*(char *)(iVar7 + 7) != '\x01') &&
       ((**(uint **)(&DAT_800c6ed0 + (uint)*(byte *)(iVar7 + 6) * 4) & 0x20) != 0)) {
      *(undefined *)(iVar7 + 7) = 1;
      *(undefined4 *)(iVar7 + 8) = 0;
    }
    if (1 < *(ushort *)(iVar7 + 4)) {
      puVar2 = auStack_2f;
      iVar1 = 1;
      do {
        puVar6 = (uint *)(iGp0000034c + (uint)(byte)puVar2[0x10] * 0xb8);
        if (*(char *)(iVar7 + 7) == '\x01') {
          if (*(int *)(iVar7 + 8) == 0) {
            *(undefined *)((int)puVar6 + 99) = 0xc;
            *(undefined *)((int)puVar6 + 0x3d) = 0x17;
            *(undefined *)((int)puVar6 + 0x61) = 0;
            *(undefined2 *)(puVar6 + 0x1e) = 0x1000;
            *(undefined2 *)((int)puVar6 + 0x7a) = 0;
            *(short *)(puVar6 + 0x1f) = (short)((int)puVar6[0x11] >> 7);
          }
          if ((*puVar6 & 0x400000) != 0) {
            resident_formation_break_8004bda8(param_1);
            *(undefined *)((int)puVar6 + 0x3d) = 0xff;
            *(undefined *)((int)puVar6 + 99) = 0xff;
          }
        }
        else {
          *(undefined *)((int)puVar6 + 0x3d) = 3;
          *(undefined *)((int)puVar6 + 0x3f) = *(undefined *)(iVar7 + 6);
          resident_formation_slot_8004bd18(*(undefined2 *)(iVar7 + 4),iVar1,puVar6 + 0x11);
        }
        iVar5 = iVar1 + 1;
        puVar2 = auStack_2f + iVar1;
        iVar1 = iVar5;
      } while (iVar5 < (int)(uint)*(ushort *)(iVar7 + 4));
    }
    iVar1 = *(int *)(iVar7 + 8) + 1;
    *(int *)(iVar7 + 8) = iVar1;
  }
  return iVar1;
}



/* 8004bd18 */
/* upstream candidate. Purpose unresolved */


void resident_formation_slot_8004bd18(int param_1,int param_2,undefined4 *param_3)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  iVar1 = (uint)(byte)(&DAT_800b1880)[param_2 + (param_1 + -2) * 8] * 0x10;
  uVar2 = *(undefined4 *)(&DAT_800b17f4 + iVar1);
  uVar3 = *(undefined4 *)(&DAT_800b17f8 + iVar1);
  uVar4 = *(undefined4 *)(&DAT_800b17fc + iVar1);
  *param_3 = *(undefined4 *)(&DAT_800b17f0 + iVar1);
  param_3[1] = uVar2;
  param_3[2] = uVar3;
  param_3[3] = uVar4;
  return;
}



/* 8004bd68 */
/* upstream candidate. Purpose unresolved */


void resident_formation_depth_8004bd68(int param_1,int param_2,undefined2 *param_3)

{
  *param_3 = 0;
  param_3[1] = 0;
  param_3[2] = *(undefined2 *)
                (&DAT_800b18c0 + (uint)(byte)(&DAT_800b18d4)[param_2 + (param_1 + -2) * 8] * 2);
  return;
}



/* 8004bda8 */
/* upstream candidate. loop */


void resident_formation_break_8004bda8(int param_1)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  
  puVar2 = (uint *)(iGp00000380 + param_1 * 0xc);
  iVar4 = iGp00000378 + param_1 * 0xc;
  *puVar2 = *puVar2 & 0xfffffffe;
  iVar3 = 0;
  iVar1 = iVar4;
  if (*(short *)(iVar4 + 2) != 0) {
    do {
      *(uint *)(&DAT_800c6fd0 + (uint)*(byte *)(iVar1 + 4) * 4) =
           *(uint *)(&DAT_800c6fd0 + (uint)*(byte *)(iVar1 + 4) * 4) & 0xffefffff;
      iVar3 = iVar3 + 1;
      iVar1 = iVar4 + iVar3;
    } while (iVar3 < (int)(uint)*(ushort *)(iVar4 + 2));
  }
  return;
}



/* 8004be34 */
/* upstream candidate. loop */


void resident_link_flags_update_8004be34(void)

{
  int iVar1;
  int iVar2;
  uint *puVar3;
  
  iVar2 = 0;
  iVar1 = iGp00000398;
  puVar3 = puGp000003a4;
  if (bGp0000037d != 0) {
    do {
      if ((*puVar3 & 1) != 0) {
        *(uint *)(&DAT_800c6fd0 + (uint)*(byte *)(iVar1 + 2) * 4) =
             *(uint *)(&DAT_800c6fd0 + (uint)*(byte *)(iVar1 + 2) * 4) | 0x200000;
        *(uint *)(&DAT_800c6fd0 + (uint)*(byte *)(iVar1 + 3) * 4) =
             *(uint *)(&DAT_800c6fd0 + (uint)*(byte *)(iVar1 + 3) * 4) | 0x400000;
      }
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 0x14;
      puVar3 = puVar3 + 1;
    } while (iVar2 < (int)(uint)bGp0000037d);
  }
  return;
}



/* 8004bed4 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_entity_links_update_8004bed4(void)

{
  short sVar1;
  short sVar2;
  short sVar3;
  byte bVar4;
  short *psVar5;
  undefined4 uVar6;
  uint uVar7;
  uint *puVar8;
  uint in_t2;
  uint in_t3;
  uint uVar9;
  uint *puVar10;
  uint *puVar11;
  int iVar12;
  
  iVar12 = 0;
  if (bGp0000037d != 0) {
    do {
      puVar8 = (uint *)(iVar12 * 4 + iGp000003a4);
      uVar7 = *puVar8;
      if ((uVar7 & 1) != 0) {
        psVar5 = (short *)(iVar12 * 0x14 + iGp00000398);
        puVar11 = *(uint **)((uint)*(byte *)(psVar5 + 1) * 4 + iGp000002e8);
        sVar3 = *psVar5;
        puVar10 = *(uint **)((uint)*(byte *)((int)psVar5 + 3) * 4 + iGp000002e8);
        if (sVar3 == 3) {
          if (*(byte *)(psVar5 + 1) == 0) {
            *(undefined *)(puVar10 + 1) = 0;
            *(byte *)((int)puVar10 + 5) = *(byte *)((int)puVar10 + 5) | 1;
          }
          puVar10[2] = puVar11[2];
          puVar10[3] = -puVar11[3] - 0x42000;
          puVar10[4] = puVar11[4];
          *(short *)(puVar10 + 6) = -*(short *)(puVar11 + 6);
          *(undefined2 *)((int)puVar10 + 0x1a) = *(undefined2 *)((int)puVar11 + 0x1a);
          *(short *)(puVar10 + 7) = 0x2000 - *(short *)(puVar11 + 7);
          if ((~*puVar11 & 0x10000) != 0) {
            *puVar10 = *puVar10 & 0xfffeffff;
          }
        }
        else if (sVar3 == 4) {
          resident_from_local_800451ac(puVar11 + 2,psVar5 + 2,puVar10 + 2);
          *(undefined2 *)(puVar10 + 6) = *(undefined2 *)(puVar11 + 6);
          *(undefined2 *)((int)puVar10 + 0x1a) = *(undefined2 *)((int)puVar11 + 0x1a);
          *(short *)(puVar10 + 7) = *(short *)(puVar11 + 7) + 0x1fff;
          in_t2 = puVar11[0xe];
          in_t3 = puVar11[0xf];
          uVar7 = puVar11[0x10];
          uVar9 = puVar11[0x11];
          puVar10[0xe] = in_t2;
          puVar10[0xf] = in_t3;
          puVar10[0x10] = uVar7;
          puVar10[0x11] = uVar9;
          puVar10[0x15] = puVar10[0x15] & 0x7fffffff;
        }
        else if (sVar3 == 5) {
          if (((int)*(short *)((int)puVar10 + 0x1a) - (int)*(short *)((int)puVar11 + 0x1a) & 0x3fffU
              ) - 0x1c01 < 0x7ff) {
            *puVar8 = uVar7 ^ 0x10;
          }
          uVar7 = (int)*(short *)((int)puVar11 + 0x1a) + 0x1000U & 0x3fff;
          if ((*(uint *)(iVar12 * 4 + iGp000003a4) & 0x10) != 0) {
            uVar7 = uVar7 + 0x2000 & 0x3fff;
          }
          sVar3 = *(short *)(puVar11 + 6);
          sVar1 = (&DAT_800104ac)[((int)sVar3 & 0x3fffU) + 0x1000];
          sVar2 = (&DAT_800104ac)[uVar7 + 0x1000];
          puVar10[2] = puVar11[2] + ((int)(short)(&DAT_800104ac)[uVar7] * (int)sVar1 >> 9);
          puVar10[3] = puVar11[3] + (short)(&DAT_800104ac)[(int)sVar3 & 0x3fffU] * 0x20;
          puVar10[4] = puVar11[4] + ((int)sVar2 * (int)sVar1 >> 9);
          uVar7 = (int)puVar11 + 0x1bU & 3;
          uVar9 = (uint)(puVar11 + 6) & 3;
          in_t2 = (*(int *)(((int)puVar11 + 0x1bU) - uVar7) << (3 - uVar7) * 8 |
                  in_t2 & 0xffffffffU >> (uVar7 + 1) * 8) & -1 << (4 - uVar9) * 8 |
                  *(uint *)((int)(puVar11 + 6) - uVar9) >> uVar9 * 8;
          uVar7 = (int)puVar11 + 0x1fU & 3;
          uVar9 = (uint)(puVar11 + 7) & 3;
          in_t3 = (*(int *)(((int)puVar11 + 0x1fU) - uVar7) << (3 - uVar7) * 8 |
                  in_t3 & 0xffffffffU >> (uVar7 + 1) * 8) & -1 << (4 - uVar9) * 8 |
                  *(uint *)((int)(puVar11 + 7) - uVar9) >> uVar9 * 8;
          uVar7 = (int)puVar10 + 0x1bU & 3;
          puVar8 = (uint *)(((int)puVar10 + 0x1bU) - uVar7);
          *puVar8 = *puVar8 & -1 << (uVar7 + 1) * 8 | in_t2 >> (3 - uVar7) * 8;
          uVar7 = (uint)(puVar10 + 6) & 3;
          puVar8 = (uint *)((int)(puVar10 + 6) - uVar7);
          *puVar8 = *puVar8 & 0xffffffffU >> (4 - uVar7) * 8 | in_t2 << uVar7 * 8;
          uVar7 = (int)puVar10 + 0x1fU & 3;
          puVar8 = (uint *)(((int)puVar10 + 0x1fU) - uVar7);
          *puVar8 = *puVar8 & -1 << (uVar7 + 1) * 8 | in_t3 >> (3 - uVar7) * 8;
          uVar7 = (uint)(puVar10 + 7) & 3;
          puVar8 = (uint *)((int)(puVar10 + 7) - uVar7);
          *puVar8 = *puVar8 & 0xffffffffU >> (4 - uVar7) * 8 | in_t3 << uVar7 * 8;
          if ((*(byte *)((int)puVar11 + 5) & 8) == 0) {
            bVar4 = *(byte *)((int)puVar10 + 5) & 0xf7;
          }
          else {
            bVar4 = *(byte *)((int)puVar10 + 5) | 8;
          }
          *(byte *)((int)puVar10 + 5) = bVar4;
          if ((*(uint *)(_DAT_800bd094 + 0x10) & 0x4000) != 0) {
            uVar6 = 0xffffffff;
            if (DAT_800c6d72 != -1) {
              uVar6 = **(undefined4 **)((uint)DAT_800c6d6e * 4 + iGp000002e8);
            }
            resident_spawn_weapon_80068800(*puVar11,puVar10 + 2,puVar11 + 0xe,uVar6,0x102);
          }
        }
        else if (sVar3 == 6) {
          resident_from_local_800451ac(puVar11 + 2,psVar5 + 2,puVar10 + 2);
          uVar7 = (int)puVar11 + 0x1bU & 3;
          uVar9 = (uint)(puVar11 + 6) & 3;
          in_t2 = (*(int *)(((int)puVar11 + 0x1bU) - uVar7) << (3 - uVar7) * 8 |
                  in_t2 & 0xffffffffU >> (uVar7 + 1) * 8) & -1 << (4 - uVar9) * 8 |
                  *(uint *)((int)(puVar11 + 6) - uVar9) >> uVar9 * 8;
          uVar7 = (int)puVar11 + 0x1fU & 3;
          uVar9 = (uint)(puVar11 + 7) & 3;
          in_t3 = (*(int *)(((int)puVar11 + 0x1fU) - uVar7) << (3 - uVar7) * 8 |
                  in_t3 & 0xffffffffU >> (uVar7 + 1) * 8) & -1 << (4 - uVar9) * 8 |
                  *(uint *)((int)(puVar11 + 7) - uVar9) >> uVar9 * 8;
          uVar7 = (int)puVar10 + 0x1bU & 3;
          puVar8 = (uint *)(((int)puVar10 + 0x1bU) - uVar7);
          *puVar8 = *puVar8 & -1 << (uVar7 + 1) * 8 | in_t2 >> (3 - uVar7) * 8;
          uVar7 = (uint)(puVar10 + 6) & 3;
          puVar8 = (uint *)((int)(puVar10 + 6) - uVar7);
          *puVar8 = *puVar8 & 0xffffffffU >> (4 - uVar7) * 8 | in_t2 << uVar7 * 8;
          uVar7 = (int)puVar10 + 0x1fU & 3;
          puVar8 = (uint *)(((int)puVar10 + 0x1fU) - uVar7);
          *puVar8 = *puVar8 & -1 << (uVar7 + 1) * 8 | in_t3 >> (3 - uVar7) * 8;
          uVar7 = (uint)(puVar10 + 7) & 3;
          puVar8 = (uint *)((int)(puVar10 + 7) - uVar7);
          *puVar8 = *puVar8 & 0xffffffffU >> (4 - uVar7) * 8 | in_t3 << uVar7 * 8;
          *(short *)(puVar10 + 7) = (short)((*(ushort *)(iGp000002e0 + 0xc) & 0x3f) << 8);
        }
        else {
          resident_from_local_800451ac(puVar11 + 2,psVar5 + 2,puVar10 + 2);
          uVar7 = (int)puVar11 + 0x1bU & 3;
          uVar9 = (uint)(puVar11 + 6) & 3;
          in_t2 = (*(int *)(((int)puVar11 + 0x1bU) - uVar7) << (3 - uVar7) * 8 |
                  in_t2 & 0xffffffffU >> (uVar7 + 1) * 8) & -1 << (4 - uVar9) * 8 |
                  *(uint *)((int)(puVar11 + 6) - uVar9) >> uVar9 * 8;
          uVar7 = (int)puVar11 + 0x1fU & 3;
          uVar9 = (uint)(puVar11 + 7) & 3;
          in_t3 = (*(int *)(((int)puVar11 + 0x1fU) - uVar7) << (3 - uVar7) * 8 |
                  in_t3 & 0xffffffffU >> (uVar7 + 1) * 8) & -1 << (4 - uVar9) * 8 |
                  *(uint *)((int)(puVar11 + 7) - uVar9) >> uVar9 * 8;
          uVar7 = (int)puVar10 + 0x1bU & 3;
          puVar8 = (uint *)(((int)puVar10 + 0x1bU) - uVar7);
          *puVar8 = *puVar8 & -1 << (uVar7 + 1) * 8 | in_t2 >> (3 - uVar7) * 8;
          uVar7 = (uint)(puVar10 + 6) & 3;
          puVar8 = (uint *)((int)(puVar10 + 6) - uVar7);
          *puVar8 = *puVar8 & 0xffffffffU >> (4 - uVar7) * 8 | in_t2 << uVar7 * 8;
          uVar7 = (int)puVar10 + 0x1fU & 3;
          puVar8 = (uint *)(((int)puVar10 + 0x1fU) - uVar7);
          *puVar8 = *puVar8 & -1 << (uVar7 + 1) * 8 | in_t3 >> (3 - uVar7) * 8;
          uVar7 = (uint)(puVar10 + 7) & 3;
          puVar8 = (uint *)((int)(puVar10 + 7) - uVar7);
          *puVar8 = *puVar8 & 0xffffffffU >> (4 - uVar7) * 8 | in_t3 << uVar7 * 8;
        }
      }
      iVar12 = iVar12 + 1;
    } while (iVar12 < (int)(uint)bGp0000037d);
  }
  return;
}



/* 8004bed8 */
/* unresolved. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_entry_8004bed8(void)

{
  short sVar1;
  short sVar2;
  short sVar3;
  byte bVar4;
  int in_v0;
  short *psVar5;
  undefined4 uVar6;
  uint uVar7;
  uint *puVar8;
  uint in_t2;
  uint in_t3;
  uint uVar9;
  uint *puVar10;
  uint *puVar11;
  int iVar12;
  
  iVar12 = 0;
  if (in_v0 != 0) {
    do {
      puVar8 = (uint *)(iVar12 * 4 + iGp000003a4);
      uVar7 = *puVar8;
      if ((uVar7 & 1) != 0) {
        psVar5 = (short *)(iVar12 * 0x14 + iGp00000398);
        puVar11 = *(uint **)((uint)*(byte *)(psVar5 + 1) * 4 + iGp000002e8);
        sVar3 = *psVar5;
        puVar10 = *(uint **)((uint)*(byte *)((int)psVar5 + 3) * 4 + iGp000002e8);
        if (sVar3 == 3) {
          if (*(byte *)(psVar5 + 1) == 0) {
            *(undefined *)(puVar10 + 1) = 0;
            *(byte *)((int)puVar10 + 5) = *(byte *)((int)puVar10 + 5) | 1;
          }
          puVar10[2] = puVar11[2];
          puVar10[3] = -puVar11[3] - 0x42000;
          puVar10[4] = puVar11[4];
          *(short *)(puVar10 + 6) = -*(short *)(puVar11 + 6);
          *(undefined2 *)((int)puVar10 + 0x1a) = *(undefined2 *)((int)puVar11 + 0x1a);
          *(short *)(puVar10 + 7) = 0x2000 - *(short *)(puVar11 + 7);
          if ((~*puVar11 & 0x10000) != 0) {
            *puVar10 = *puVar10 & 0xfffeffff;
          }
        }
        else if (sVar3 == 4) {
          resident_from_local_800451ac(puVar11 + 2,psVar5 + 2,puVar10 + 2);
          *(undefined2 *)(puVar10 + 6) = *(undefined2 *)(puVar11 + 6);
          *(undefined2 *)((int)puVar10 + 0x1a) = *(undefined2 *)((int)puVar11 + 0x1a);
          *(short *)(puVar10 + 7) = *(short *)(puVar11 + 7) + 0x1fff;
          in_t2 = puVar11[0xe];
          in_t3 = puVar11[0xf];
          uVar7 = puVar11[0x10];
          uVar9 = puVar11[0x11];
          puVar10[0xe] = in_t2;
          puVar10[0xf] = in_t3;
          puVar10[0x10] = uVar7;
          puVar10[0x11] = uVar9;
          puVar10[0x15] = puVar10[0x15] & 0x7fffffff;
        }
        else if (sVar3 == 5) {
          if (((int)*(short *)((int)puVar10 + 0x1a) - (int)*(short *)((int)puVar11 + 0x1a) & 0x3fffU
              ) - 0x1c01 < 0x7ff) {
            *puVar8 = uVar7 ^ 0x10;
          }
          uVar7 = (int)*(short *)((int)puVar11 + 0x1a) + 0x1000U & 0x3fff;
          if ((*(uint *)(iVar12 * 4 + iGp000003a4) & 0x10) != 0) {
            uVar7 = uVar7 + 0x2000 & 0x3fff;
          }
          sVar3 = *(short *)(puVar11 + 6);
          sVar1 = (&DAT_800104ac)[((int)sVar3 & 0x3fffU) + 0x1000];
          sVar2 = (&DAT_800104ac)[uVar7 + 0x1000];
          puVar10[2] = puVar11[2] + ((int)(short)(&DAT_800104ac)[uVar7] * (int)sVar1 >> 9);
          puVar10[3] = puVar11[3] + (short)(&DAT_800104ac)[(int)sVar3 & 0x3fffU] * 0x20;
          puVar10[4] = puVar11[4] + ((int)sVar2 * (int)sVar1 >> 9);
          uVar7 = (int)puVar11 + 0x1bU & 3;
          uVar9 = (uint)(puVar11 + 6) & 3;
          in_t2 = (*(int *)(((int)puVar11 + 0x1bU) - uVar7) << (3 - uVar7) * 8 |
                  in_t2 & 0xffffffffU >> (uVar7 + 1) * 8) & -1 << (4 - uVar9) * 8 |
                  *(uint *)((int)(puVar11 + 6) - uVar9) >> uVar9 * 8;
          uVar7 = (int)puVar11 + 0x1fU & 3;
          uVar9 = (uint)(puVar11 + 7) & 3;
          in_t3 = (*(int *)(((int)puVar11 + 0x1fU) - uVar7) << (3 - uVar7) * 8 |
                  in_t3 & 0xffffffffU >> (uVar7 + 1) * 8) & -1 << (4 - uVar9) * 8 |
                  *(uint *)((int)(puVar11 + 7) - uVar9) >> uVar9 * 8;
          uVar7 = (int)puVar10 + 0x1bU & 3;
          puVar8 = (uint *)(((int)puVar10 + 0x1bU) - uVar7);
          *puVar8 = *puVar8 & -1 << (uVar7 + 1) * 8 | in_t2 >> (3 - uVar7) * 8;
          uVar7 = (uint)(puVar10 + 6) & 3;
          puVar8 = (uint *)((int)(puVar10 + 6) - uVar7);
          *puVar8 = *puVar8 & 0xffffffffU >> (4 - uVar7) * 8 | in_t2 << uVar7 * 8;
          uVar7 = (int)puVar10 + 0x1fU & 3;
          puVar8 = (uint *)(((int)puVar10 + 0x1fU) - uVar7);
          *puVar8 = *puVar8 & -1 << (uVar7 + 1) * 8 | in_t3 >> (3 - uVar7) * 8;
          uVar7 = (uint)(puVar10 + 7) & 3;
          puVar8 = (uint *)((int)(puVar10 + 7) - uVar7);
          *puVar8 = *puVar8 & 0xffffffffU >> (4 - uVar7) * 8 | in_t3 << uVar7 * 8;
          if ((*(byte *)((int)puVar11 + 5) & 8) == 0) {
            bVar4 = *(byte *)((int)puVar10 + 5) & 0xf7;
          }
          else {
            bVar4 = *(byte *)((int)puVar10 + 5) | 8;
          }
          *(byte *)((int)puVar10 + 5) = bVar4;
          if ((*(uint *)(_DAT_800bd094 + 0x10) & 0x4000) != 0) {
            uVar6 = 0xffffffff;
            if (DAT_800c6d72 != -1) {
              uVar6 = **(undefined4 **)((uint)DAT_800c6d6e * 4 + iGp000002e8);
            }
            resident_spawn_weapon_80068800(*puVar11,puVar10 + 2,puVar11 + 0xe,uVar6,0x102);
          }
        }
        else if (sVar3 == 6) {
          resident_from_local_800451ac(puVar11 + 2,psVar5 + 2,puVar10 + 2);
          uVar7 = (int)puVar11 + 0x1bU & 3;
          uVar9 = (uint)(puVar11 + 6) & 3;
          in_t2 = (*(int *)(((int)puVar11 + 0x1bU) - uVar7) << (3 - uVar7) * 8 |
                  in_t2 & 0xffffffffU >> (uVar7 + 1) * 8) & -1 << (4 - uVar9) * 8 |
                  *(uint *)((int)(puVar11 + 6) - uVar9) >> uVar9 * 8;
          uVar7 = (int)puVar11 + 0x1fU & 3;
          uVar9 = (uint)(puVar11 + 7) & 3;
          in_t3 = (*(int *)(((int)puVar11 + 0x1fU) - uVar7) << (3 - uVar7) * 8 |
                  in_t3 & 0xffffffffU >> (uVar7 + 1) * 8) & -1 << (4 - uVar9) * 8 |
                  *(uint *)((int)(puVar11 + 7) - uVar9) >> uVar9 * 8;
          uVar7 = (int)puVar10 + 0x1bU & 3;
          puVar8 = (uint *)(((int)puVar10 + 0x1bU) - uVar7);
          *puVar8 = *puVar8 & -1 << (uVar7 + 1) * 8 | in_t2 >> (3 - uVar7) * 8;
          uVar7 = (uint)(puVar10 + 6) & 3;
          puVar8 = (uint *)((int)(puVar10 + 6) - uVar7);
          *puVar8 = *puVar8 & 0xffffffffU >> (4 - uVar7) * 8 | in_t2 << uVar7 * 8;
          uVar7 = (int)puVar10 + 0x1fU & 3;
          puVar8 = (uint *)(((int)puVar10 + 0x1fU) - uVar7);
          *puVar8 = *puVar8 & -1 << (uVar7 + 1) * 8 | in_t3 >> (3 - uVar7) * 8;
          uVar7 = (uint)(puVar10 + 7) & 3;
          puVar8 = (uint *)((int)(puVar10 + 7) - uVar7);
          *puVar8 = *puVar8 & 0xffffffffU >> (4 - uVar7) * 8 | in_t3 << uVar7 * 8;
          *(short *)(puVar10 + 7) = (short)((*(ushort *)(iGp000002e0 + 0xc) & 0x3f) << 8);
        }
        else {
          resident_from_local_800451ac(puVar11 + 2,psVar5 + 2,puVar10 + 2);
          uVar7 = (int)puVar11 + 0x1bU & 3;
          uVar9 = (uint)(puVar11 + 6) & 3;
          in_t2 = (*(int *)(((int)puVar11 + 0x1bU) - uVar7) << (3 - uVar7) * 8 |
                  in_t2 & 0xffffffffU >> (uVar7 + 1) * 8) & -1 << (4 - uVar9) * 8 |
                  *(uint *)((int)(puVar11 + 6) - uVar9) >> uVar9 * 8;
          uVar7 = (int)puVar11 + 0x1fU & 3;
          uVar9 = (uint)(puVar11 + 7) & 3;
          in_t3 = (*(int *)(((int)puVar11 + 0x1fU) - uVar7) << (3 - uVar7) * 8 |
                  in_t3 & 0xffffffffU >> (uVar7 + 1) * 8) & -1 << (4 - uVar9) * 8 |
                  *(uint *)((int)(puVar11 + 7) - uVar9) >> uVar9 * 8;
          uVar7 = (int)puVar10 + 0x1bU & 3;
          puVar8 = (uint *)(((int)puVar10 + 0x1bU) - uVar7);
          *puVar8 = *puVar8 & -1 << (uVar7 + 1) * 8 | in_t2 >> (3 - uVar7) * 8;
          uVar7 = (uint)(puVar10 + 6) & 3;
          puVar8 = (uint *)((int)(puVar10 + 6) - uVar7);
          *puVar8 = *puVar8 & 0xffffffffU >> (4 - uVar7) * 8 | in_t2 << uVar7 * 8;
          uVar7 = (int)puVar10 + 0x1fU & 3;
          puVar8 = (uint *)(((int)puVar10 + 0x1fU) - uVar7);
          *puVar8 = *puVar8 & -1 << (uVar7 + 1) * 8 | in_t3 >> (3 - uVar7) * 8;
          uVar7 = (uint)(puVar10 + 7) & 3;
          puVar8 = (uint *)((int)(puVar10 + 7) - uVar7);
          *puVar8 = *puVar8 & 0xffffffffU >> (4 - uVar7) * 8 | in_t3 << uVar7 * 8;
        }
      }
      iVar12 = iVar12 + 1;
    } while (iVar12 < (int)(uint)bGp0000037d);
  }
  return;
}


