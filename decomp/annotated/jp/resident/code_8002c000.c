/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 8002c1d4 */
/* upstream candidate. visible returns 1, 0 */


undefined4 resident_kcd_cmd_video_8002c1d4(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  
  if (*(char *)(param_1 + 1) == '\0') {
    *(undefined4 *)(iGp00000048 + 0x164) = 0xff;
    resident_kcd_cd_volume_800299d8(0xff,*(undefined4 *)(iGp00000048 + 0x160));
    uVar3 = *(uint *)(param_1 + 0xc);
    if ((~*(ushort *)(param_1 + 2) & 0x1000) != 0) {
      uVar3 = uVar3 & 0xffffefff;
    }
    *(undefined4 *)(iGp00000048 + 0x168) = 0;
    *(int *)(iGp00000048 + 0x174) = (int)*(short *)(param_1 + 2);
    uVar1 = resident_kcd_entry_8002995c((int)*(short *)(param_1 + 2));
    iVar2 = resident_kcd_request_start_8002a79c(uVar1,*(undefined4 *)(param_1 + 4),*(undefined4 *)(param_1 + 8),
                         resident_entry_8002bdb0,uVar3);
    if (iVar2 == 1) {
      *(undefined *)(param_1 + 1) = 1;
    }
  }
  else if ((*(char *)(param_1 + 1) == '\x01') && (*(int *)(iGp00000048 + 0x168) != 0)) {
    if (*(int *)(iGp00000048 + 0x16c) != -2) {
      *(undefined4 *)(iGp00000048 + 0x174) = 0xffffffff;
      return 1;
    }
    *(undefined *)(param_1 + 1) = 0;
  }
  return 0;
}



/* 8002c2e4 */
/* upstream candidate. visible returns 0 */


int resident_kcd_cmd_fade_stop_8002c2e4(int param_1)

{
  byte bVar1;
  int iVar2;
  
  if (*(int *)(iGp00000048 + 0x178) != 0) {
    return 0;
  }
  bVar1 = *(byte *)(param_1 + 1);
  if (bVar1 != 1) {
    if (1 < bVar1) {
      if (bVar1 != 2) {
        return 0;
      }
      iVar2 = resident_kcd_stop_8002ac3c(0);
      if (iVar2 == 0) {
        return 0;
      }
      *(undefined4 *)(iGp00000048 + 0x178) = 0;
      return iVar2;
    }
    if (bVar1 != 0) {
      return 0;
    }
    *(undefined4 *)(iGp00000048 + 0x170) = *(undefined4 *)(iGp000002ec + 0x20);
    *(undefined *)(param_1 + 1) = 1;
  }
  iVar2 = 0x1000 - ((*(int *)(iGp000002ec + 0x20) - *(int *)(iGp00000048 + 0x170)) * 0x1000 >> 6);
  if (0x1000 < iVar2) {
    iVar2 = 0x1000;
  }
  if (iVar2 < 0) {
    iVar2 = 0;
  }
  iVar2 = *(int *)(iGp00000048 + 0x164) * iVar2 >> 0xc;
  if (iVar2 < 5) {
    *(undefined *)(param_1 + 1) = 2;
    iVar2 = 0;
    *(undefined4 *)(iGp00000048 + 0x164) = 0;
  }
  resident_kcd_cd_volume_800299d8(iVar2,*(undefined4 *)(iGp00000048 + 0x160));
  return 0;
}



/* 8002c2e8 */
/* unresolved. visible returns 0 */


int resident_entry_8002c2e8(int param_1,int param_2)

{
  byte bVar1;
  int iVar2;
  
  if (*(int *)(param_2 + 0x178) != 0) {
    return 0;
  }
  bVar1 = *(byte *)(param_1 + 1);
  if (bVar1 != 1) {
    if (1 < bVar1) {
      if (bVar1 != 2) {
        return 0;
      }
      iVar2 = resident_kcd_stop_8002ac3c(0);
      if (iVar2 == 0) {
        return 0;
      }
      *(undefined4 *)(iGp00000048 + 0x178) = 0;
      return iVar2;
    }
    if (bVar1 != 0) {
      return 0;
    }
    *(undefined4 *)(param_2 + 0x170) = *(undefined4 *)(iGp000002ec + 0x20);
    *(undefined *)(param_1 + 1) = 1;
  }
  iVar2 = 0x1000 - ((*(int *)(iGp000002ec + 0x20) - *(int *)(iGp00000048 + 0x170)) * 0x1000 >> 6);
  if (0x1000 < iVar2) {
    iVar2 = 0x1000;
  }
  if (iVar2 < 0) {
    iVar2 = 0;
  }
  iVar2 = *(int *)(iGp00000048 + 0x164) * iVar2 >> 0xc;
  if (iVar2 < 5) {
    *(undefined *)(param_1 + 1) = 2;
    iVar2 = 0;
    *(undefined4 *)(iGp00000048 + 0x164) = 0;
  }
  resident_kcd_cd_volume_800299d8(iVar2,*(undefined4 *)(iGp00000048 + 0x160));
  return 0;
}



/* 8002c41c */
/* upstream candidate. visible returns 1 / body: FUN_8002abe0(*(undefined4 *)(param_1 + 4)); *(undefined4 *)(iGp00000048 + 0x178) = *(undefined4 *)(param_1 + 4); return 1; */


undefined4 resident_kcd_cmd_pause_8002c41c(int param_1)

{
  resident_kcd_pause_8002abe0(*(undefined4 *)(param_1 + 4));
  *(undefined4 *)(iGp00000048 + 0x178) = *(undefined4 *)(param_1 + 4);
  return 1;
}



/* 8002c45c */
/* upstream candidate. Purpose unresolved */


int resident_kcd_run_8002c45c(byte *param_1)

{
  int iVar1;
  
  iVar1 = (*(code *)(&PTR_FUN_800b0390)[*param_1])();
  if ((iVar1 != 0) && (*(code **)(param_1 + 0x10) != (code *)0x0)) {
    (**(code **)(param_1 + 0x10))(*(undefined4 *)(iGp00000048 + 0x16c));
  }
  return iVar1;
}



/* 8002c4dc */
/* upstream candidate. Purpose unresolved */


void resident_kcd_pump_8002c4dc(void)

{
  int iVar1;
  
  resident_kcd_frame_8002a2c0();
  if (puGp00000048[0x52] == 0) {
    if (((int)*puGp00000048 < (int)puGp00000048[1]) &&
       (iVar1 = resident_kcd_run_8002c45c(puGp00000048 + (*puGp00000048 & 0xf) * 5 + 2), iVar1 != 0)) {
      *puGp00000048 = *puGp00000048 + 1;
    }
  }
  else {
    iVar1 = resident_kcd_run_8002c45c(puGp00000048 + 0x53);
    if (iVar1 != 0) {
      puGp00000048[0x52] = 0;
    }
  }
  return;
}



/* 8002c580 */
/* upstream candidate. loop / invokes VSync */


int resident_cd_pending_8002c580(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    while (iVar1 = 0, piGp00000048[1] != *piGp00000048) {
      resident_kcd_pump_8002c4dc();
      VSync(0);
    }
  }
  else {
    iVar1 = piGp00000048[1] - *piGp00000048;
  }
  return iVar1;
}



/* 8002c5e0 */
/* upstream candidate. Purpose unresolved */


int resident_ld_record_size_8002c5e0(uint param_1)

{
  uint *puVar1;
  int iVar2;
  
  puVar1 = (uint *)resident_kcd_entry_8002995c();
  if ((param_1 & 0x800) == 0) {
    iVar2 = (*puVar1 & 0x7ffff) << 2;
  }
  else {
    iVar2 = (*puVar1 & 0x7ffff) << (*puVar1 >> 0x18 & 7);
  }
  return iVar2;
}



/* 8002c63c */
/* upstream candidate. loop */


int resident_records_size_8002c63c(undefined4 *param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 0;
  iVar3 = 0;
  if (0 < param_2) {
    do {
      uVar2 = *param_1;
      param_1 = param_1 + 1;
      iVar4 = iVar4 + 1;
      iVar1 = resident_ld_record_size_8002c5e0(uVar2);
      iVar3 = iVar3 + iVar1;
    } while (iVar4 < param_2);
  }
  return iVar3;
}



/* 8002c6a8 */
/* upstream candidate. loop */


void resident_cd_reset_8002c6a8(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = 0;
  do {
    iVar2 = iVar2 + 1;
    *(undefined *)(iGp00000048 + iVar1 + 8) = 0;
    iVar1 = iVar1 + 0x14;
  } while (iVar2 < 0x10);
  *(undefined *)(iGp00000048 + 0x14c) = 1;
  *(undefined4 *)(iGp00000048 + 0x148) = 1;
  *(undefined4 *)(iGp00000048 + 0x150) = param_1;
  *(undefined4 *)(iGp00000048 + 0x15c) = param_2;
  *(undefined *)(iGp00000048 + 0x14d) = 0;
  return;
}



/* 8002c6f4 */
/* upstream candidate. Purpose unresolved */


void resident_cd_pause_8002c6f4(undefined4 param_1)

{
  *(undefined *)(iGp00000048 + 0x14c) = 6;
  *(undefined4 *)(iGp00000048 + 0x148) = 1;
  *(undefined4 *)(iGp00000048 + 0x150) = param_1;
  *(undefined4 *)(iGp00000048 + 0x15c) = 0;
  *(undefined *)(iGp00000048 + 0x14d) = 0;
  return;
}



/* 8002c71c */
/* upstream candidate. loop */


void resident_cd_cancel_streams_8002c71c(void)

{
  uint uVar1;
  
  *(undefined *)(puGp00000048 + 0x53) = 5;
  puGp00000048[0x52] = 1;
  *(undefined *)((int)puGp00000048 + 0x14d) = 0;
  puGp00000048[0x57] = 0;
  uVar1 = *puGp00000048;
  if ((int)uVar1 <= (int)puGp00000048[1]) {
    do {
      if (*(byte *)(puGp00000048 + (uVar1 & 0xf) * 5 + 2) - 3 < 2) {
        *(byte *)(puGp00000048 + (uVar1 & 0xf) * 5 + 2) = 0;
      }
      uVar1 = uVar1 + 1;
    } while ((int)uVar1 <= (int)puGp00000048[1]);
  }
  return;
}



/* 8002c7ac */
/* upstream candidate. Purpose unresolved */


void resident_ld_request_8002c7ac(undefined2 param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  undefined *puVar2;
  uint uVar3;
  
  uVar3 = *(uint *)(iGp00000048 + 4);
  *(int *)(iGp00000048 + 0x17c) = param_2;
  *(uint *)(iGp00000048 + 4) = uVar3 + 1;
  puVar2 = (undefined *)(iGp00000048 + (uVar3 & 0xf) * 0x14 + 8);
  *puVar2 = 2;
  *(undefined2 *)(puVar2 + 2) = param_1;
  *(int *)(puVar2 + 4) = param_2;
  *(undefined4 *)(puVar2 + 0x10) = param_3;
  puVar2[1] = 0;
  iVar1 = resident_ld_record_size_8002c5e0();
  *(int *)(iGp00000048 + 0x180) = param_2 + (iVar1 >> 2) * 4;
  return;
}



/* 8002c7b0 */
/* unresolved. Purpose unresolved */


void resident_entry_8002c7b0(undefined2 param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  int in_v1;
  undefined *puVar2;
  uint uVar3;
  
  uVar3 = *(uint *)(in_v1 + 4);
  *(int *)(in_v1 + 0x17c) = param_2;
  *(uint *)(in_v1 + 4) = uVar3 + 1;
  puVar2 = (undefined *)(in_v1 + (uVar3 & 0xf) * 0x14 + 8);
  *puVar2 = 2;
  *(undefined2 *)(puVar2 + 2) = param_1;
  *(int *)(puVar2 + 4) = param_2;
  *(undefined4 *)(puVar2 + 0x10) = param_3;
  puVar2[1] = 0;
  iVar1 = resident_ld_record_size_8002c5e0();
  *(int *)(iGp00000048 + 0x180) = param_2 + (iVar1 >> 2) * 4;
  return;
}



/* 8002c82c */
/* upstream candidate. loop */


void resident_request_records_8002c82c(undefined4 *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = 0;
  if (0 < param_2 + -1) {
    do {
      uVar1 = *param_1;
      *param_1 = param_3;
      param_1 = param_1 + 1;
      iVar2 = iVar2 + 1;
      param_3 = resident_ld_request_8002c7ac(uVar1,param_3,0);
    } while (iVar2 < param_2 + -1);
  }
  uVar1 = *param_1;
  *param_1 = param_3;
  resident_ld_request_8002c7ac(uVar1,param_3,param_4);
  return;
}



/* 8002c8b8 */
/* upstream candidate. body: FUN_8002c7ac(); return; */


/* Possible op_vnew.obj/__builtin_vec_new
   Possible op_vdel.obj/__builtin_vec_delete */

void resident_ld_request_record_8002c8b8(void)

{
  resident_ld_request_8002c7ac();
  return;
}



/* 8002c8d8 */
/* upstream candidate. Purpose unresolved */


void resident_cd_request_stream_8002c8d8(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  undefined *puVar2;
  
  uVar1 = *(uint *)(iGp00000048 + 4);
  *(uint *)(iGp00000048 + 4) = uVar1 + 1;
  puVar2 = (undefined *)(iGp00000048 + (uVar1 & 0xf) * 0x14 + 8);
  *puVar2 = 3;
  *(undefined2 *)(puVar2 + 2) = 0;
  *(undefined4 *)(puVar2 + 4) = param_1;
  *(undefined4 *)(puVar2 + 8) = param_2;
  *(undefined4 *)(puVar2 + 0x10) = param_3;
  puVar2[1] = 0;
  return;
}



/* 8002c928 */
/* upstream candidate. Purpose unresolved */


void resident_kcd_request_video_8002c928(undefined2 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  uint uVar1;
  undefined *puVar2;
  
  uVar1 = *(uint *)(iGp00000048 + 4);
  *(uint *)(iGp00000048 + 4) = uVar1 + 1;
  puVar2 = (undefined *)(iGp00000048 + (uVar1 & 0xf) * 0x14 + 8);
  *puVar2 = 4;
  *(undefined2 *)(puVar2 + 2) = param_1;
  *(undefined4 *)(puVar2 + 4) = param_2;
  *(undefined4 *)(puVar2 + 8) = param_3;
  *(undefined4 *)(puVar2 + 0xc) = param_4;
  puVar2[1] = 0;
  *(undefined4 *)(puVar2 + 0x10) = param_5;
  return;
}



/* 8002c980 */
/* upstream candidate. Purpose unresolved */


undefined4 resident_stream_face_word_8002c980(undefined4 *param_1,int *param_2)

{
  undefined4 uVar1;
  short *psVar2;
  
  if (*piGp00000048 < piGp00000048[1]) {
    uVar1 = 0;
    if (piGp00000048[0x52] == 0) {
      psVar2 = (short *)resident_stream_face_record_8002b5b0();
      uVar1 = 0;
      if ((psVar2 != (short *)0x0) && (uVar1 = 0, *psVar2 != 0)) {
        if (param_1 != (undefined4 *)0x0) {
          *param_1 = *(undefined4 *)(psVar2 + 2);
        }
        if (param_2 != (int *)0x0) {
          *param_2 = (int)psVar2[1];
        }
        uVar1 = 1;
      }
    }
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* 8002ca2c */
/* upstream candidate. invokes trap */


uint resident_load_progress_8002ca2c(int *param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  iVar3 = *(int *)(iGp00000048 + 0x17c);
  iVar4 = *(int *)(iGp00000048 + 0x180);
  iVar1 = resident_stream_position_8002b5fc();
  if (param_1 != (int *)0x0) {
    *param_1 = iVar1;
  }
  uVar2 = (uint)(iVar4 - iVar3) >> 2;
  if (uVar2 == 0) {
    uVar5 = 0;
  }
  else {
    uVar5 = (((uint)(iVar1 - iVar3) >> 2) << 0xc) / uVar2;
    if (uVar2 == 0) {
      trap(0x1c00);
    }
  }
  uVar2 = uVar5;
  if ((int)uVar5 < 0) {
    uVar2 = 0;
  }
  if (0x1000 < (int)uVar5) {
    uVar2 = 0x1000;
  }
  return uVar2;
}



/* 8002ca30 */
/* unresolved. invokes trap */


uint resident_entry_8002ca30(int *param_1)

{
  int in_v0;
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  iVar3 = *(int *)(in_v0 + 0x17c);
  iVar4 = *(int *)(in_v0 + 0x180);
  iVar1 = resident_stream_position_8002b5fc();
  if (param_1 != (int *)0x0) {
    *param_1 = iVar1;
  }
  uVar2 = (uint)(iVar4 - iVar3) >> 2;
  if (uVar2 == 0) {
    uVar5 = 0;
  }
  else {
    uVar5 = (((uint)(iVar1 - iVar3) >> 2) << 0xc) / uVar2;
    if (uVar2 == 0) {
      trap(0x1c00);
    }
  }
  uVar2 = uVar5;
  if ((int)uVar5 < 0) {
    uVar2 = 0;
  }
  if (0x1000 < (int)uVar5) {
    uVar2 = 0x1000;
  }
  return uVar2;
}



/* 8002cad0 */
/* upstream candidate. body: return *(undefined4 *)(iGp00000048 + 0x174); */


undefined4 resident_cd_current_8002cad0(void)

{
  return *(undefined4 *)(iGp00000048 + 0x174);
}



/* 8002cae4 */
/* upstream candidate. Purpose unresolved */


undefined4 resident_stream_played_of_8002cae4(int param_1)

{
  undefined4 uVar1;
  uint uVar2;
  
  uVar1 = 0xffffffff;
  if (((piGp00000048[0x5d] == param_1) && (uVar1 = 0xffffffff, *piGp00000048 < piGp00000048[1])) &&
     (uVar1 = 0xffffffff, piGp00000048[0x52] == 0)) {
    uVar2 = resident_kcd_stream_flags_8002b588();
    uVar1 = 0xffffffff;
    if ((uVar2 & 0x81000000) == 0x81000000) {
      uVar1 = resident_stream_played_8002b59c();
    }
  }
  return uVar1;
}



/* 8002cae8 */
/* unresolved. Purpose unresolved */


undefined4 resident_entry_8002cae8(int param_1,int *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  
  uVar1 = 0xffffffff;
  if (((param_2[0x5d] == param_1) && (uVar1 = 0xffffffff, *param_2 < param_2[1])) &&
     (uVar1 = 0xffffffff, param_2[0x52] == 0)) {
    uVar2 = resident_kcd_stream_flags_8002b588();
    uVar1 = 0xffffffff;
    if ((uVar2 & 0x81000000) == 0x81000000) {
      uVar1 = resident_stream_played_8002b59c();
    }
  }
  return uVar1;
}



/* 8002cb58 */
/* upstream candidate. Purpose unresolved */


bool resident_kcd_stream_on_this_disc_8002cb58(undefined4 param_1)

{
  bool bVar1;
  int iVar2;
  int *piVar3;
  
  iVar2 = resident_disc_number_8002b504();
  if (iVar2 - 1U < 3) {
    piVar3 = (int *)resident_kcd_entry_8002995c(param_1);
    bVar1 = *piVar3 < 0;
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}



/* 8002cba4 */
/* upstream candidate. body: uint *puVar1; puVar1 = (uint *)FUN_8002995c(); return *puVar1 >> 0x1d & 3; */


uint resident_stream_kind_8002cba4(void)

{
  uint *puVar1;
  
  puVar1 = (uint *)resident_kcd_entry_8002995c();
  return *puVar1 >> 0x1d & 3;
}



/* 8002cbcc */
/* upstream candidate. loop / visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_kcd_voice_reset_8002cbcc(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  uGp00000322 = 0;
  uGp00000321 = 0;
  uGp00000320 = 0;
  uGp0000031b = 0;
  uGp0000031a = 0;
  uGp00000314 = 0x800c57e0;
  do {
    *(undefined *)(iVar2 + -0x7ff3a81c) = 0;
    *(undefined *)(iVar2 + -0x7ff3a819) = 0;
    iVar1 = iVar2 * 2;
    iVar2 = iVar2 + 1;
    *(undefined2 *)(iVar1 + -0x7ff3a816) = 0;
  } while (iVar2 < 3);
  _DAT_800c57fe = 0x4a16;
  _DAT_800c57fc = 0x3a;
  return 0;
}



/* 8002cc44 */
/* upstream candidate. loop / visible returns 0 */


undefined4 resident_radio_face_8002cc44(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  uGp00000322 = 0;
  uGp00000321 = 0;
  uGp00000320 = 0;
  uGp0000031b = 0;
  uGp0000031a = 0;
  do {
    *(undefined *)((int)piGp00000314 + iVar2 + 4) = 0;
    *(undefined *)((int)piGp00000314 + iVar2 + 7) = 0;
    iVar1 = iVar2 * 2;
    iVar2 = iVar2 + 1;
    *(undefined2 *)((int)piGp00000314 + iVar1 + 10) = 0;
  } while (iVar2 < 3);
  if (param_1 != 0xff) {
    iVar2 = param_1 * 0x14;
    uGp00000318 = 1;
    *piGp00000314 = param_1;
    piGp00000314[4] = param_2;
    piGp00000314[5] = param_3;
    *(ushort *)(piGp00000314 + 6) = (ushort)(byte)(&DAT_800b03ae)[iVar2] << 2;
    *(ushort *)((int)piGp00000314 + 0x1a) = (ushort)(byte)(&DAT_800b03ae)[iVar2] * 6;
    uGp0000031c = 0xffffffff;
    *(ushort *)(piGp00000314 + 7) =
         (ushort)((*(ushort *)(&DAT_800b03bc + iVar2) & 0x3ff) >> 6) | 0x30;
    return 0;
  }
  uGp00000318 = 0;
  return 0;
}



/* 8002cd24 */
/* upstream candidate. loop / visible returns 0 */


undefined4 resident_face_animate_8002cd24(void)

{
  char cVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  uVar4 = 0;
  iVar2 = 0;
  iVar3 = 0;
  do {
    cVar1 = (&gp0x00000320)[iVar2];
    if (cVar1 == *(char *)((int)piGp00000314 + iVar2 + 7)) {
      if ((int)*(short *)((int)piGp00000314 + iVar3 + 10) <
          (int)((uint)(byte)(&DAT_800b03ba)[*piGp00000314 * 0x14] * 0x1e)) {
        if ((~*puGp000002ec & 0x20000000) != 0) {
          *(short *)((int)piGp00000314 + iVar3 + 10) =
               *(short *)((int)piGp00000314 + iVar3 + 10) + 1;
        }
      }
      else {
        uVar4 = uVar4 + 1;
      }
    }
    else {
      *(char *)((int)piGp00000314 + iVar2 + 7) = cVar1;
      *(undefined *)((int)piGp00000314 + iVar2 + 4) = (&gp0x00000320)[iVar2];
      uVar4 = (uint)(iVar2 == 0) << 7;
      *(undefined2 *)((int)piGp00000314 + iVar3 + 10) = 0;
    }
    iVar2 = iVar2 + 1;
    iVar3 = iVar3 + 2;
  } while (iVar2 < 3);
  if ((uVar4 & 0xff) == 3) {
    iVar2 = 0;
    do {
      iVar3 = iVar2 + 1;
      *(undefined *)((int)piGp00000314 + iVar2 + 4) = 0;
      iVar2 = iVar3;
    } while (iVar3 < 3);
  }
  else {
    iVar2 = 1;
    if ((uVar4 & 0x80) != 0) {
      do {
        iVar3 = iVar2 + 1;
        *(undefined *)((int)piGp00000314 + iVar2 + 4) = 0;
        iVar2 = iVar3;
      } while (iVar3 < 3);
    }
  }
  return 0;
}



/* 8002ce70 */
/* upstream candidate. loop / visible returns param_2 / invokes trap */


uint * resident_face_sprites_8002ce70(uint *param_1,uint *param_2)

{
  char cVar1;
  undefined2 uVar2;
  undefined uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  uint *puVar8;
  int iVar9;
  byte *pbVar10;
  int iVar11;
  
  iVar11 = 0;
  iVar6 = *piGp00000314 * 0x14;
  if (((*piGp00000314 != 0) || (*(int *)(iGp000002ec + 0x2c) != 2)) || ((*puGp000002e0 & 1) == 0)) {
    iVar9 = 0;
    pbVar10 = &DAT_800b03ac + iVar6;
    do {
      uVar4 = (uint)*(byte *)((int)piGp00000314 + iVar9 + 4);
      if (uVar4 != 0) {
        uVar5 = (uint)(byte)(&DAT_800b03ae)[iVar6];
        iVar7 = uVar4 - 1;
        if (uVar5 == 0) {
          trap(0x1c00);
        }
        if ((uVar5 == 0xffffffff) && (iVar7 == -0x80000000)) {
          trap(0x1800);
        }
        cVar1 = (&DAT_800b03ad)[iVar6];
        iVar11 = iVar11 + 1;
        *(undefined *)((int)param_2 + 3) = 4;
                    /* Probable PsyQ macro: setSprt() */
        *(undefined *)((int)param_2 + 7) = 100;
        if ((&DAT_800b03b2)[iVar6] == '\0') {
          uVar3 = 100;
        }
        else {
          uVar3 = 0x66;
        }
        *(undefined *)((int)param_2 + 7) = uVar3;
        *(undefined *)(param_2 + 1) = (&DAT_800b03af)[iVar6];
        *(undefined *)((int)param_2 + 5) = (&DAT_800b03b0)[iVar6];
        *(undefined *)((int)param_2 + 6) = (&DAT_800b03b1)[iVar6];
        *(ushort *)(param_2 + 2) = (ushort)(byte)(&DAT_800b03b3)[iVar6];
        uVar2 = *(undefined2 *)(pbVar10 + 8);
        *(undefined *)(param_2 + 3) = 0;
        *(undefined2 *)((int)param_2 + 10) = uVar2;
        *(ushort *)(param_2 + 4) = (ushort)(byte)(&DAT_800b03ac)[iVar6];
        *(ushort *)((int)param_2 + 0x12) = (ushort)(byte)(&DAT_800b03ad)[iVar6];
        if ((*piGp00000314 == 6) && (iVar9 == 1)) {
          *(undefined2 *)((int)param_2 + 0x12) = 0x8a;
        }
        puVar8 = param_2 + 5;
        *(undefined2 *)((int)piGp00000314 + 0x1e) = 0x4a16;
        *(ushort *)((int)param_2 + 0xe) = ((ushort)(iVar7 / (int)uVar5) & 7) * 0x40 + 0x4a16;
        *(char *)((int)param_2 + 0xd) = (char)(iVar7 % (int)uVar5) * cVar1;
                    /* Probable PsyQ macro: addPrim(). */
        *param_2 = *param_2 & 0xff000000 | *param_1 & 0xffffff;
        *param_1 = *param_1 & 0xff000000 | (uint)param_2 & 0xffffff;
        *(undefined *)((int)param_2 + 0x17) = 1;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
        param_2[6] = (uint)*(ushort *)(piGp00000314 + 7) + (iVar7 / (int)uVar5 >> 1) & 0x9ff |
                     0xe1000200;
                    /* Probable PsyQ macro: addPrim(). */
        param_2[5] = param_2[5] & 0xff000000 | *param_1 & 0xffffff;
        param_2 = param_2 + 7;
        *param_1 = *param_1 & 0xff000000 | (uint)puVar8 & 0xffffff;
      }
      iVar9 = iVar9 + 1;
      pbVar10 = pbVar10 + 2;
    } while (iVar9 < 3);
    if (((((&DAT_800b03bb)[iVar6] & 0x10) != 0) && (0 < iVar11)) && (bGp0000031a != 0)) {
      param_2 = (uint *)resident_face_label_8002d560(param_1,param_2,bGp0000031a - 1);
    }
  }
  return param_2;
}



/* 8002d10c */
/* upstream candidate. loop / invokes trap */


uint * resident_face_quads_8002d10c(uint *param_1,uint *param_2)

{
  byte bVar1;
  short sVar2;
  undefined uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  char cVar8;
  byte *pbVar9;
  uint *puVar10;
  byte *pbVar11;
  int iVar12;
  
  iVar12 = 0;
  iVar6 = *piGp00000314 * 0x14;
  pbVar9 = &DAT_800b03ac + iVar6;
  pbVar11 = pbVar9;
  do {
    uVar4 = (uint)*(byte *)((int)piGp00000314 + iVar12 + 4);
    puVar10 = param_2;
    if (uVar4 != 0) {
      uVar5 = (uint)(byte)(&DAT_800b03ae)[iVar6];
      iVar7 = uVar4 - 1;
      if (uVar5 == 0) {
        trap(0x1c00);
      }
      if ((uVar5 == 0xffffffff) && (iVar7 == -0x80000000)) {
        trap(0x1800);
      }
      cVar8 = (char)(iVar7 % (int)uVar5) * (&DAT_800b03ad)[iVar6];
      *(undefined *)((int)param_2 + 3) = 9;
                    /* Probable PsyQ macro: setPolyFT4() */
      *(undefined *)((int)param_2 + 7) = 0x2c;
      if ((&DAT_800b03b2)[iVar6] == '\0') {
        uVar3 = 0x2c;
      }
      else {
        uVar3 = 0x2e;
      }
      *(undefined *)((int)param_2 + 7) = uVar3;
      *(undefined *)(param_2 + 1) = (&DAT_800b03af)[iVar6];
      *(undefined *)((int)param_2 + 5) = (&DAT_800b03b0)[iVar6];
      *(undefined *)((int)param_2 + 6) = (&DAT_800b03b1)[iVar6];
      *(ushort *)(param_2 + 2) = (ushort)(byte)(&DAT_800b03b3)[iVar6];
      *(undefined2 *)((int)param_2 + 10) = *(undefined2 *)(pbVar11 + 8);
      *(ushort *)(param_2 + 4) = (ushort)(byte)(&DAT_800b03b3)[iVar6] + (ushort)*pbVar9;
      *(undefined2 *)((int)param_2 + 0x12) = *(undefined2 *)(pbVar11 + 8);
      *(ushort *)(param_2 + 6) = (ushort)(byte)(&DAT_800b03b3)[iVar6];
      *(ushort *)((int)param_2 + 0x1a) =
           *(short *)(pbVar11 + 8) + -1 + (ushort)(byte)(&DAT_800b03ad)[iVar6] * 2;
      *(ushort *)(param_2 + 8) = (ushort)(byte)(&DAT_800b03b3)[iVar6] + (ushort)*pbVar9;
      sVar2 = *(short *)(pbVar11 + 8);
      bVar1 = (&DAT_800b03ad)[iVar6];
      *(undefined *)(param_2 + 3) = 0;
      *(char *)((int)param_2 + 0xd) = cVar8;
      *(ushort *)((int)param_2 + 0x22) = sVar2 + -1 + (ushort)bVar1 * 2;
      bVar1 = *pbVar9;
      *(char *)((int)param_2 + 0x15) = cVar8;
      *(undefined *)(param_2 + 7) = 0;
      *(byte *)(param_2 + 5) = bVar1;
      *(char *)((int)param_2 + 0x1d) = (&DAT_800b03ad)[iVar6] + cVar8;
      *(byte *)(param_2 + 9) = *pbVar9;
      puVar10 = param_2 + 10;
      *(char *)((int)param_2 + 0x25) = (&DAT_800b03ad)[iVar6] + cVar8;
      *(ushort *)((int)param_2 + 0xe) = ((ushort)(iVar7 / (int)uVar5) & 7) * 0x40 + 0x4a16;
      *(short *)((int)param_2 + 0x16) =
           *(short *)(piGp00000314 + 7) + (short)(iVar7 / (int)uVar5 >> 1);
                    /* Probable PsyQ macro: addPrim(). */
      *param_2 = *param_2 & 0xff000000 | *param_1 & 0xffffff;
      *param_1 = *param_1 & 0xff000000 | (uint)param_2 & 0xffffff;
    }
    iVar12 = iVar12 + 1;
    pbVar11 = pbVar11 + 2;
    param_2 = puVar10;
  } while (iVar12 < 3);
  return puVar10;
}



/* 8002d330 */
/* upstream candidate. visible returns param_2 */


uint * resident_face_copy_8002d330(uint *param_1,uint *param_2)

{
  byte bVar1;
  int iVar2;
  
  if (*(char *)(iGp00000314 + 4) == '\0') {
    return param_2;
  }
  iVar2 = 0xd6;
  if (DAT_800bcd90 == 1) {
    iVar2 = 0x1d6;
  }
  *param_2 = 0x5000000;
  param_2[1] = 0x1000000;
  param_2[2] = 0x80000000;
  bVar1 = *(byte *)(iGp00000314 + 4);
  param_2[5] = 0xa0180;
  param_2[4] = iVar2 << 0x10 | 0x36;
  param_2[3] = (bVar1 - 1) * 0xa0000 | 0x240;
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *param_1 & 0xffffff;
  *param_1 = *param_1 & 0xff000000 | (uint)param_2 & 0xffffff;
  return param_2 + 6;
}



/* 8002d3f4 */
/* reviewed. Processes changed stream metadata before drawing face panels. The three display IDs still need a visual mapping. */


undefined4 resident_update_stream_face_display_8002d3f4(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  uint uVar2;
  int local_18 [2];
  
  iVar1 = resident_stream_face_word_8002c980(local_18,0);
  if (iVar1 != 0) {
    if ((local_18[0] != -1) && (iGp0000031c != local_18[0])) {
      bGp00000320 = (byte)((uint)local_18[0] >> 0x19);
      bGp00000321 = (byte)(local_18[0] >> 0x12) & 0x7f;
      bGp00000322 = (byte)(local_18[0] >> 0xb) & 0x7f;
      bGp0000031a = (byte)(local_18[0] >> 5) & 0x3f;
      bGp0000031b = (byte)(local_18[0] >> 2) & 7;
    }
    iGp0000031c = local_18[0];
  }
  resident_face_animate_8002cd24();
  uVar2 = *puGp00000314;
  if ((((((1 < uVar2) && (uVar2 != 7)) && (uVar2 != 10)) && (uVar2 != 9)) ||
      (*(char *)(iGp000002ec + 0x39c) == '\x01')) && (cGp00000318 == '\x01')) {
    if (*puGp00000314 == 9) {
      param_2 = resident_face_copy_8002d330(param_1,param_2);
    }
    else if (*puGp00000314 == 10) {
      param_2 = resident_face_quads_8002d10c(param_1,param_2);
    }
    else {
      param_2 = resident_face_sprites_8002ce70(param_1,param_2);
    }
  }
  return param_2;
}



/* 8002d544 */
/* upstream candidate. body: return (*(uint *)(iGp00000314 + 4) & 0xffffff) != 0; */


bool resident_radio_face_busy_8002d544(void)

{
  return (*(uint *)(iGp00000314 + 4) & 0xffffff) != 0;
}



/* 8002d560 */
/* upstream candidate. Purpose unresolved */


uint * resident_face_label_8002d560(uint *param_1,uint *param_2,int param_3)

{
  byte bVar1;
  undefined uVar2;
  short sVar3;
  int iVar4;
  
  iVar4 = *piGp00000314;
  *(undefined *)((int)param_2 + 3) = 4;
                    /* Probable PsyQ macro: setSprt() */
  *(undefined *)((int)param_2 + 7) = 100;
  iVar4 = iVar4 * 0x14;
  if ((&DAT_800b03b2)[iVar4] == '\0') {
    uVar2 = 100;
  }
  else {
    uVar2 = 0x66;
  }
  *(undefined *)((int)param_2 + 7) = uVar2;
  *(undefined *)(param_2 + 1) = (&DAT_800b03af)[iVar4];
  *(undefined *)((int)param_2 + 5) = (&DAT_800b03b0)[iVar4];
  *(undefined *)((int)param_2 + 6) = (&DAT_800b03b1)[iVar4];
  if (*piGp00000314 == 0) {
    *(undefined2 *)(param_2 + 2) = 0x84;
    sVar3 = 0x38;
  }
  else {
    *(ushort *)(param_2 + 2) = (byte)(&DAT_800b03b3)[iVar4] - 4;
    sVar3 = *(short *)(&DAT_800b03b4 + iVar4) + -6;
  }
  *(short *)((int)param_2 + 10) = sVar3;
  param_3 = param_3 * 4;
  *(undefined *)(param_2 + 3) = (&DAT_800b0488)[param_3];
  *(undefined *)((int)param_2 + 0xd) = (&DAT_800b0489)[param_3];
  *(ushort *)(param_2 + 4) = (ushort)(byte)(&DAT_800b048a)[param_3];
  bVar1 = (&DAT_800b048b)[param_3];
  *(undefined2 *)((int)param_2 + 0xe) = 0x7fd8;
  *(ushort *)((int)param_2 + 0x12) = (ushort)bVar1;
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *param_1 & 0xffffff;
  *param_1 = *param_1 & 0xff000000 | (uint)param_2 & 0xffffff;
  *(undefined *)((int)param_2 + 0x17) = 1;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
  param_2[6] = 0xe1000236;
                    /* Probable PsyQ macro: addPrim(). */
  param_2[5] = param_2[5] & 0xff000000 | *param_1 & 0xffffff;
  *param_1 = *param_1 & 0xff000000 | (uint)(param_2 + 5) & 0xffffff;
  return param_2 + 7;
}



/* 8002d6e0 */
/* upstream candidate. visible returns 0 / body: return 0; */


undefined4 resident_snd_nothing_a_8002d6e0(void)

{
  return 0;
}



/* 8002d6e8 */
/* upstream candidate. invokes SpuSetTransferStartAddr, SpuWrite0, SsUtReverbOff */


void resident_spu_memory_clear_8002d6e8(void)

{
  SsUtReverbOff();
  SpuSetTransferStartAddr(0x1010);
  SpuWrite0(0x7eff0);
  return;
}



/* 8002d71c */
/* upstream candidate. invokes SpuStart / body: SpuStart(); return; */


/* Possible op_vnew.obj/__builtin_vec_new
   Possible op_vdel.obj/__builtin_vec_delete */

void resident_spu_on_8002d71c(void)

{
  SpuStart();
  return;
}



/* 8002d73c */
/* upstream candidate. body: FUN_8009fd68(); return; */


/* Possible op_vnew.obj/__builtin_vec_new
   Possible op_vdel.obj/__builtin_vec_delete */

void resident_spu_off_8002d73c(void)

{
  resident_entry_8009fd68();
  return;
}



/* 8002d75c */
/* upstream candidate. Purpose unresolved */


void resident_sound_init_8002d75c(void)

{
  resident_voices_reset_8002e604();
  resident_snd_volumes_set_8002d79c(0);
  resident_snd_delayed_reset_8002f140();
  resident_reverb_setup_8002da20();
  resident_sound_queue_reset_8002f254();
  return;
}



/* 8002d79c */
/* upstream candidate. invokes SpuSetCommonAttr */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_snd_volumes_set_8002d79c(int param_1)

{
  _DAT_800c5800 = 0x3c3;
  _DAT_800c5804 = 0x3fff;
  _DAT_800c5806 = 0x3fff;
  _DAT_800c5818 = (uint)(param_1 != 0);
  _DAT_800c5814 = 0;
  _DAT_800c5810 = (ushort)(*(byte *)(iGp000002ec + 0x399) >> 1);
  _DAT_800c5812 = _DAT_800c5810;
  SpuSetCommonAttr((SpuCommonAttr *)&DAT_800c5800);
  return;
}



/* 8002d80c */
/* upstream candidate. invokes SpuSetCommonAttr */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_snd_master_volume_8002d80c(undefined2 param_1)

{
  _DAT_800c5800 = 3;
  _DAT_800c5804 = param_1;
  _DAT_800c5806 = param_1;
  SpuSetCommonAttr((SpuCommonAttr *)&DAT_800c5800);
  return;
}



/* 8002d844 */
/* upstream candidate. invokes SpuSetCommonAttr */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_snd_cd_volume_8002d844(int param_1)

{
  _DAT_800c5800 = 0xc0;
  _DAT_800c5810 = (undefined2)(param_1 << 6);
  _DAT_800c5812 = _DAT_800c5810;
  SpuSetCommonAttr((SpuCommonAttr *)&DAT_800c5800);
  return;
}



/* 8002d880 */
/* upstream candidate. invokes SpuSetCommonAttr */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_snd_cd_mix_8002d880(int param_1)

{
  _DAT_800c5800 = 0x200;
  _DAT_800c5818 = (uint)(param_1 != 0);
  SpuSetCommonAttr((SpuCommonAttr *)&DAT_800c5800);
  return;
}



/* 8002d8c8 */
/* upstream candidate. invokes SpuSetCommonAttr */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_snd_cd_reverb_8002d8c8(int param_1)

{
  _DAT_800c5800 = 0x100;
  _DAT_800c5814 = (uint)(param_1 != 0);
  SpuSetCommonAttr((SpuCommonAttr *)&DAT_800c5800);
  return;
}



/* 8002d910 */
/* upstream candidate. invokes SpuIsTransferCompleted, SpuRead, SpuSetTransferMode, SpuSetTransferStartAddr */


void resident_snd_spu_upload_8002d910(ulong param_1,uchar *param_2,ulong param_3)

{
  SpuSetTransferMode(1);
  SpuSetTransferStartAddr(param_1);
  SpuRead(param_2,param_3);
  SpuIsTransferCompleted(1);
  return;
}



/* 8002d96c */
/* upstream candidate. loop */


void resident_snd_load_bank_8002d96c(byte *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  
  iVar3 = 0;
  puVar2 = (undefined4 *)(param_1 + 0xc);
  if (param_1[1] != 0) {
    do {
      iVar1 = ((uint)*param_1 + iVar3) * 0x14;
      uVar4 = puVar2[1];
      uVar5 = puVar2[2];
      uVar6 = puVar2[3];
      *(undefined4 *)(iVar1 + -0x7ff3a5f0) = *puVar2;
      *(undefined4 *)(iVar1 + -0x7ff3a5ec) = uVar4;
      *(undefined4 *)(iVar1 + -0x7ff3a5e8) = uVar5;
      *(undefined4 *)(iVar1 + -0x7ff3a5e4) = uVar6;
      *(undefined4 *)(iVar1 + -0x7ff3a5e0) = puVar2[4];
      iVar3 = iVar3 + 1;
      puVar2 = puVar2 + 5;
    } while (iVar3 < (int)(uint)param_1[1]);
  }
  resident_snd_spu_upload_8002d910(*(undefined4 *)(param_1 + 4),param_1 + *(short *)(param_1 + 2) * 4,
               *(undefined4 *)(param_1 + 8));
  return;
}



/* 8002da20 */
/* upstream candidate. invokes SpuSetReverbModeParam */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_reverb_setup_8002da20(void)

{
  _DAT_800c65f0 = 1;
  _DAT_800c65f4 = 3;
  _DAT_800c65f8 = 0x1999;
  _DAT_800c65fa = 0x1999;
  SpuSetReverbModeParam((SpuReverbAttr *)&DAT_800c65f0);
  return;
}



/* 8002da60 */
/* upstream candidate. invokes SpuSetReverbModeParam */


void resident_reverb_none_8002da60(void)

{
  SpuReverbAttr local_20;
  
  local_20.mask = 1;
  local_20.mode = 0;
  SpuSetReverbModeParam(&local_20);
  resident_entry_8009fde8(0);
  return;
}



/* 8002da94 */
/* upstream candidate. invokes SpuClearReverbWorkArea, SpuSetReverbDepth */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_reverb_on_8002da94(void)

{
  SpuClearReverbWorkArea(_DAT_800c65f4);
  _DAT_800c65f0 = 6;
  SpuSetReverbDepth((SpuReverbAttr *)&DAT_800c65f0);
  resident_entry_8009fde8(1);
  resident_entry_800a09f8(1,0xffffff);
  return;
}



/* 8002daf4 */
/* upstream candidate. invokes SpuClearReverbWorkArea, SpuSetReverbDepth */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_reverb_off_8002daf4(void)

{
  SpuReverbAttr local_20;
  
  local_20.mask = 6;
  local_20.depth.left = 0;
  local_20.depth.right = 0;
  SpuSetReverbDepth(&local_20);
  resident_entry_8009fde8(0);
  resident_entry_800a09f8(0,0xffffff);
  SpuClearReverbWorkArea(_DAT_800c65f4);
  return;
}



/* 8002db4c */
/* upstream candidate. Purpose unresolved */


uint resident_sound_play_8002db4c(int param_1)

{
  uint uVar1;
  
  if (param_1 - 0x2eU < 4) {
    resident_voice_for_repeat_8002dbe0();
  }
  uVar1 = (uint)*(byte *)(param_1 * 0x14 + -0x7ff3a5f0);
  if ((uVar1 == 0xff) && (uVar1 = resident_voice_find_free_8002dd38(param_1), uVar1 == 0xff)) {
    uVar1 = 0xff;
  }
  else {
    resident_voice_start_8002e514(param_1,uVar1);
  }
  return uVar1;
}



/* 8002dbe0 */
/* upstream candidate. Purpose unresolved */


uint resident_voice_for_repeat_8002dbe0(int param_1)

{
  uint uVar1;
  
  uVar1 = (uint)*(byte *)(param_1 * 0x14 + -0x7ff3a5f0);
  if (((uVar1 == 0xff) && (uVar1 = resident_voice_find_playing_8002dcf8(param_1), uVar1 == 0xff)) &&
     (uVar1 = resident_voice_find_free_8002dd38(param_1), uVar1 == 0xff)) {
    uVar1 = 0xff;
  }
  else {
    resident_voice_start_8002e514(param_1,uVar1);
  }
  return uVar1;
}



/* 8002dc7c */
/* upstream candidate. Purpose unresolved */


int resident_voice_start_on_8002dc7c(undefined4 param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0xff;
  if (param_2 != 0xff) {
    resident_voice_start_8002e514();
    iVar1 = param_2;
  }
  return iVar1;
}



/* 8002dcb0 */
/* upstream candidate. Purpose unresolved */


int resident_sound_play_free_8002dcb0(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = resident_voice_find_free_8002dd38();
  iVar2 = 0xff;
  if (iVar1 != 0xff) {
    resident_voice_start_8002e514(param_1,iVar1);
    iVar2 = iVar1;
  }
  return iVar2;
}



/* 8002dcf8 */
/* upstream candidate. loop / visible returns 0xff */


int resident_voice_find_playing_8002dcf8(uint param_1)

{
  int iVar1;
  byte *pbVar2;
  
  iVar1 = 0xc;
  pbVar2 = &DAT_800c5920;
  do {
    if (*pbVar2 == param_1) {
      return iVar1;
    }
    iVar1 = iVar1 + 1;
    pbVar2 = pbVar2 + 0x14;
  } while (iVar1 < 0x18);
  return 0xff;
}



/* 8002dd38 */
/* upstream candidate. loop / visible returns 0xff */


int resident_voice_find_free_8002dd38(void)

{
  undefined *puVar1;
  int iVar2;
  
  iVar2 = 0xc;
  puVar1 = &DAT_800c5920;
  do {
    if (puVar1[3] == '\0') {
      puVar1[3] = 2;
      return iVar2;
    }
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 0x14;
  } while (iVar2 < 0x18);
  return 0xff;
}



/* 8002dd7c */
/* upstream candidate. Purpose unresolved */


undefined resident_voice_playing_8002dd7c(int param_1)

{
  undefined uVar1;
  
  uVar1 = 0xff;
  if (param_1 != 0xff) {
    uVar1 = (&DAT_800c5833)[param_1 * 0x14];
  }
  return uVar1;
}



/* 8002dda8 */
/* upstream candidate. visible returns param_1, 0xff */


uint resident_voice_release_8002dda8(uint param_1)

{
  if (param_1 < 0x18) {
    (&DAT_800c5831)[param_1 * 0x14] = 2;
    return param_1;
  }
  return 0xff;
}



/* 8002dde0 */
/* upstream candidate. loop / invokes SpuSetKey */


void resident_voices_off_8002dde0(void)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    resident_voice_clear_8002e5b4(iVar1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x18);
  SpuSetKey(0,0xffffff);
  return;
}



/* 8002de24 */
/* upstream candidate. visible returns param_1, 0xff */


uint resident_voice_pitch_8002de24(uint param_1,undefined2 param_2)

{
  byte bVar1;
  int iVar2;
  
  if (param_1 < 0x18) {
    iVar2 = param_1 * 0x14;
    bVar1 = (&DAT_800c5831)[iVar2];
    *(undefined2 *)(iVar2 + -0x7ff3a7c4) = param_2;
    (&DAT_800c5831)[iVar2] = bVar1 | 0x10;
    return param_1;
  }
  return 0xff;
}



/* 8002de68 */
/* upstream candidate. body: return (int)*(short *)(param_1 * 0x14 + -0x7ff3a5e8); */


int resident_sound_def_8_8002de68(int param_1)

{
  return (int)*(short *)(param_1 * 0x14 + -0x7ff3a5e8);
}



/* 8002de8c */
/* upstream candidate. Purpose unresolved */


int resident_sound_def_get_8002de8c(int param_1,undefined2 *param_2,undefined2 *param_3)

{
  param_1 = param_1 * 0x14;
  *param_2 = *(undefined2 *)(param_1 + -0x7ff3a5ec);
  *param_3 = *(undefined2 *)(param_1 + -0x7ff3a5ea);
  return (int)*(short *)(param_1 + -0x7ff3a5e8);
}



/* 8002dec8 */
/* upstream candidate. visible returns 0xff, param_1 */


uint resident_voice_volume_8002dec8(uint param_1,short param_2,short param_3)

{
  byte bVar1;
  int iVar2;
  
  if (0x17 < param_1) {
    return 0xff;
  }
  if (0x3fff < param_2) {
    param_2 = 0x3fff;
  }
  if (0x3fff < param_3) {
    param_3 = 0x3fff;
  }
  iVar2 = param_1 * 0x14;
  bVar1 = (&DAT_800c5831)[iVar2];
  *(short *)(iVar2 + -0x7ff3a7cc) = param_2;
  *(short *)(iVar2 + -0x7ff3a7ca) = param_3;
  (&DAT_800c5831)[iVar2] = bVar1 | 0x10;
  return param_1;
}



/* 8002df40 */
/* upstream candidate. visible returns 0xff */


int resident_voice_level_8002df40(uint param_1,int param_2,undefined2 param_3)

{
  int iVar1;
  
  if (0x17 < param_1) {
    return 0xff;
  }
  *(undefined2 *)(&DAT_800c5842 + param_1 * 0x14) = param_3;
  iVar1 = (param_2 << 7) / 100;
  (&DAT_800c5840)[param_1 * 0x14] = (char)iVar1;
  return iVar1;
}



/* 8002df98 */
/* upstream candidate. invokes SpuSetVoiceAttr */


void resident_snd_voice_update_8002df98(uint param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  SpuVoiceAttr local_48;
  
  local_48.voice = 1 << (param_1 & 0x1f);
  uVar4 = (uint)*(byte *)(iGp000002ec + 0x398);
  iVar3 = param_1 * 0x14;
  local_48.mask = 0x23;
  if ((*(byte *)(iGp000002ec + 0x39a) & 1) == 0) {
    iVar2 = (int)*(short *)(iVar3 + -0x7ff3a7cc) * uVar4;
    if ((&DAT_800c5841)[iVar3] == -0x80) {
      local_48.volume.left = (short)((uint)iVar2 >> 8);
    }
    else {
      local_48.volume.left = (short)((int)((iVar2 >> 8) * (uint)(byte)(&DAT_800c5841)[iVar3]) >> 7);
    }
    iVar2 = (int)*(short *)(iVar3 + -0x7ff3a7ca) * uVar4;
    if ((&DAT_800c5841)[iVar3] == -0x80) {
      local_48.volume.right = (short)((uint)iVar2 >> 8);
    }
    else {
      local_48.volume.right = (short)((int)((iVar2 >> 8) * (uint)(byte)(&DAT_800c5841)[iVar3]) >> 7)
      ;
    }
  }
  else {
    iVar2 = (int)*(short *)(iVar3 + -0x7ff3a7cc);
    iVar1 = (int)*(short *)(iVar3 + -0x7ff3a7ca);
    if (iVar2 < 0) {
      iVar2 = -iVar2;
    }
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    local_48.volume.left =
         (short)((int)(((int)((iVar2 + iVar1) * uVar4) >> 9) * (uint)(byte)(&DAT_800c5841)[iVar3])
                >> 7);
    local_48.volume.right = local_48.volume.left;
  }
  local_48.note = *(ushort *)(iVar3 + -0x7ff3a7c4);
  SpuSetVoiceAttr(&local_48);
  return;
}



/* 8002e0d0 */
/* upstream candidate. invokes SpuSetVoiceAttr */


void resident_snd_voice_start_8002e0d0(uint param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  SpuVoiceAttr local_48;
  
  iVar2 = param_1 * 0x14;
  local_48.voice = 1 << (param_1 & 0x1f);
  uVar5 = (uint)*(byte *)(iGp000002ec + 0x398);
  iVar4 = (uint)(byte)(&DAT_800c5830)[iVar2] * 0x14;
  local_48.mask = 0x600e3;
  if ((*(byte *)(iGp000002ec + 0x39a) & 1) == 0) {
    local_48.volume.left = (short)((int)*(short *)(iVar2 + -0x7ff3a7cc) * uVar5 >> 8);
    local_48.volume.right = (short)((int)*(short *)(iVar2 + -0x7ff3a7ca) * uVar5 >> 8);
  }
  else {
    iVar3 = (int)*(short *)(iVar2 + -0x7ff3a7cc);
    iVar1 = (int)*(short *)(iVar2 + -0x7ff3a7ca);
    if (iVar3 < 0) {
      iVar3 = -iVar3;
    }
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    local_48.volume.right = (short)((int)(uVar5 * (iVar3 + iVar1)) >> 9);
    local_48.volume.left = local_48.volume.right;
  }
  local_48.note = *(ushort *)(iVar2 + -0x7ff3a7c4);
  local_48.sample_note = *(ushort *)(iVar4 + -0x7ff3a5e6);
  local_48.addr = *(ulong *)(iVar4 + -0x7ff3a5e0);
  local_48.adsr1 = *(ushort *)(iVar4 + -0x7ff3a5e4);
  local_48.adsr2 = *(ushort *)(iVar4 + -0x7ff3a5e2);
  SpuSetVoiceAttr(&local_48);
  return;
}



/* 8002e1f4 */
/* upstream candidate. loop / invokes SpuGetAllKeysStatus, SpuSetKey, trap */


void resident_sound_driver_8002e1f4(void)

{
  undefined uVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  char *pcVar5;
  undefined4 uVar6;
  int iVar7;
  undefined *puVar8;
  ulong uVar9;
  char local_28 [24];
  
  uVar3 = resident_cd_current_8002cad0();
  if (((uVar3 & 0x7ff) == 0x1e6) || ((uVar3 & 0x7ff) - 0x23 < 0x24)) {
    uVar1 = *(undefined *)((int)puGp000002ec + 0x399);
  }
  else {
    uVar1 = *(undefined *)(puGp000002ec + 0xe6);
  }
  resident_snd_cd_volume_8002d844(uVar1);
  uVar6 = 0x3fff;
  if ((*puGp000002ec & 0x20000000) != 0) {
    uVar6 = 0;
  }
  resident_snd_master_volume_8002d80c(uVar6);
  if ((~*puGp000002ec & 0x20000000) != 0) {
    resident_snd_delayed_update_8002f1e0();
  }
  uVar9 = 0;
  resident_snd_queue_update_8002f2cc();
  uVar3 = 0;
  puVar8 = &DAT_800c5830;
  do {
    if ((puVar8[1] & 1) != 0) {
      uVar9 = uVar9 | 1 << (uVar3 & 0x1f);
      puVar8[1] = puVar8[1] & 0xfe;
      resident_snd_voice_start_8002e0d0(uVar3);
      if ((puVar8[1] & 0x10) != 0) {
        puVar8[1] = puVar8[1] & 0xef;
      }
    }
    iVar7 = (int)*(short *)(puVar8 + 0x12);
    if (iVar7 < 1) {
      puVar8[0x11] = puVar8[0x10];
    }
    else {
      iVar4 = (uint)(byte)puVar8[0x10] - (uint)(byte)puVar8[0x11];
      if (iVar7 == 0) {
        trap(0x1c00);
      }
      if ((iVar7 == -1) && (iVar4 == -0x80000000)) {
        trap(0x1800);
      }
      puVar8[0x11] = puVar8[0x11] + (char)(iVar4 / iVar7);
      if (0 < *(short *)(puVar8 + 0x12)) {
        *(short *)(puVar8 + 0x12) = *(short *)(puVar8 + 0x12) + -1;
      }
    }
    if (puVar8[0x11] != -0x80) {
      puVar8[1] = puVar8[1] | 0x10;
    }
    if ((puVar8[1] & 0x10) != 0) {
      resident_snd_voice_update_8002df98(uVar3);
      puVar8[1] = puVar8[1] & 0xef;
    }
    uVar3 = uVar3 + 1;
    puVar8 = puVar8 + 0x14;
  } while ((int)uVar3 < 0x18);
  SpuSetKey(1,uVar9);
  SpuGetAllKeysStatus(local_28);
  iVar7 = 0;
  pcVar5 = &DAT_800c5832;
  puVar8 = &DAT_800c5830;
  do {
    cVar2 = local_28[iVar7];
    if (cVar2 == '\x01') {
      *pcVar5 = '\b';
    }
    else if (cVar2 != '\x02') {
      if (cVar2 == '\0') {
        if (puVar8[3] != '\0') {
          puVar8[1] = 4;
        }
      }
      else {
        cVar2 = *pcVar5;
        if ((cVar2 == '\0') || (*pcVar5 = cVar2 + -1, cVar2 == '\x01')) {
          resident_voice_release_8002dda8(iVar7);
        }
      }
    }
    pcVar5 = pcVar5 + 0x14;
    iVar7 = iVar7 + 1;
    puVar8 = puVar8 + 0x14;
  } while (iVar7 < 0x18);
  iVar7 = 0;
  puVar8 = &DAT_800c5830;
  do {
    if ((puVar8[1] & 4) != 0) {
      resident_voice_clear_8002e5b4(iVar7);
    }
    iVar7 = iVar7 + 1;
    puVar8 = puVar8 + 0x14;
  } while (iVar7 < 0x18);
  uVar9 = 0;
  uVar3 = 0;
  puVar8 = &DAT_800c5830;
  do {
    if ((puVar8[1] & 2) != 0) {
      uVar9 = uVar9 | 1 << (uVar3 & 0x1f);
    }
    uVar3 = uVar3 + 1;
    puVar8 = puVar8 + 0x14;
  } while ((int)uVar3 < 0x18);
  SpuSetKey(0,uVar9);
  return;
}



/* 8002e514 */
/* upstream candidate. visible returns param_2, 0xff */


int resident_voice_start_8002e514(int param_1,int param_2)

{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  
  if (param_2 != 0xff) {
    iVar2 = param_2 * 0x14;
    (&DAT_800c5831)[iVar2] = 1;
    (&DAT_800c5833)[iVar2] = 1;
    iVar3 = param_1 * 0x14;
    (&DAT_800c5832)[iVar2] = 0x10;
    (&DAT_800c5830)[iVar2] = (char)param_1;
    uVar1 = *(undefined2 *)(iVar3 + -0x7ff3a5ec);
    *(undefined2 *)(iVar2 + -0x7ff3a7cc) = uVar1;
    *(undefined2 *)(iVar2 + -0x7ff3a7c8) = uVar1;
    uVar1 = *(undefined2 *)(iVar3 + -0x7ff3a5ea);
    *(undefined2 *)(iVar2 + -0x7ff3a7ca) = uVar1;
    *(undefined2 *)(iVar2 + -0x7ff3a7c6) = uVar1;
    uVar1 = *(undefined2 *)(iVar3 + -0x7ff3a5e8);
    (&DAT_800c5840)[iVar2] = 0x80;
    (&DAT_800c5841)[iVar2] = 0x80;
    *(undefined2 *)(&DAT_800c5842 + iVar2) = 0;
    *(undefined2 *)(iVar2 + -0x7ff3a7c4) = uVar1;
    *(undefined2 *)(iVar2 + -0x7ff3a7c2) = uVar1;
    return param_2;
  }
  return 0xff;
}



/* 8002e5b4 */
/* upstream candidate. visible returns param_1, 0xff */


int resident_voice_clear_8002e5b4(int param_1)

{
  int iVar1;
  
  if (param_1 != 0xff) {
    iVar1 = param_1 * 0x14;
    (&DAT_800c5830)[iVar1] = 0xff;
    (&DAT_800c5831)[iVar1] = 0;
    (&DAT_800c5832)[iVar1] = 0;
    (&DAT_800c5840)[iVar1] = 0x80;
    (&DAT_800c5841)[iVar1] = 0x80;
    *(undefined2 *)(&DAT_800c5842 + iVar1) = 0;
    (&DAT_800c5833)[iVar1] = 0;
    return param_1;
  }
  return 0xff;
}



/* 8002e604 */
/* upstream candidate. loop */


void resident_voices_reset_8002e604(void)

{
  undefined *puVar1;
  int iVar2;
  
  iVar2 = 0;
  puVar1 = &DAT_800c5830;
  do {
    *puVar1 = 0xff;
    puVar1[1] = 0;
    puVar1[2] = 0;
    puVar1[3] = 0;
    puVar1[0x10] = 0x80;
    puVar1[0x11] = 0x80;
    *(undefined2 *)(puVar1 + 0x12) = 0;
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 0x14;
  } while (iVar2 < 0x18);
  return;
}



/* 8002e64c */
/* upstream candidate. body: uint uVar1; uVar1 = param_2 + ((int)(param_1 & 0xff00) >> 1 | param_1 & 0x7f); return (int)(short)((ushort)((uVar1 & 0x7f80) << 1) | (ushort)uVar1 & 0x7f); */


int resident_pitch_add_8002e64c(uint param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = param_2 + ((int)(param_1 & 0xff00) >> 1 | param_1 & 0x7f);
  return (int)(short)((ushort)((uVar1 & 0x7f80) << 1) | (ushort)uVar1 & 0x7f);
}



/* 8002e67c */
/* upstream candidate. visible returns param_1, 0xff */


int resident_voice_reset_mix_8002e67c(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  
  if (param_1 != 0xff) {
    iVar4 = param_1 * 0x14;
    (&DAT_800c5831)[iVar4] = (&DAT_800c5831)[iVar4] | 0x10;
    uVar1 = *(uint *)(iVar4 + -0x7ff3a7c8);
    uVar2 = iVar4 + 0x800c5837U & 3;
    puVar3 = (uint *)((iVar4 + 0x800c5837U) - uVar2);
    *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 | uVar1 >> (3 - uVar2) * 8;
    *(uint *)(iVar4 + -0x7ff3a7cc) = uVar1;
    *(undefined2 *)(iVar4 + -0x7ff3a7c4) = *(undefined2 *)(iVar4 + -0x7ff3a7c2);
    return param_1;
  }
  return 0xff;
}



/* 8002e6dc */
/* upstream candidate. invokes ApplyMatrixLV */


void resident_sound_listener_8002e6dc(int *param_1,int *param_2,int *param_3)

{
  ushort uVar1;
  short sVar2;
  undefined2 uVar3;
  int iVar4;
  int iVar5;
  MATRIX MStack_50;
  VECTOR local_30;
  VECTOR local_20;
  
  iVar4 = resident_distance_80083dfc(param_2,param_3);
  iVar5 = *param_1;
  if ((iVar5 == 0) || (iVar5 == 0x100000)) {
    param_1[1] = 0;
  }
  else {
    param_1[1] = iVar5 - iVar4;
  }
  iVar5 = param_1[1];
  if (iVar5 < 0) {
    iVar5 = -iVar5;
  }
  if (300 < iVar5) {
    param_1[1] = 0;
  }
  *param_1 = iVar4;
  resident_rot_matrix_yxz_t_800308f0(param_2 + 4,&MStack_50);
  local_30.vx = *param_3 - *param_2 >> 0xc;
  local_30.vy = param_3[1] - param_2[1] >> 0xc;
  local_30.vz = param_3[2] - param_2[2] >> 0xc;
  ApplyMatrixLV(&MStack_50,&local_30,&local_20);
  uVar1 = resident_ratan2_80030d54(local_20.vz,local_20.vx);
  *(ushort *)(param_1 + 2) = uVar1 & 0x3fff;
  if (local_20.vz < 0) {
    sVar2 = *(short *)((int)param_1 + 10) + -0x100;
  }
  else {
    sVar2 = *(short *)((int)param_1 + 10) + 0x100;
  }
  *(short *)((int)param_1 + 10) = sVar2;
  if (*(short *)((int)param_1 + 10) < 0x401) {
    if (-0x401 < *(short *)((int)param_1 + 10)) {
      return;
    }
    uVar3 = 0xfc00;
  }
  else {
    uVar3 = 0x400;
  }
  *(undefined2 *)((int)param_1 + 10) = uVar3;
  return;
}



/* 8002e834 */
/* upstream candidate. Purpose unresolved */


void resident_fade_reset_8002e834(undefined4 *param_1)

{
  param_1[1] = 0;
  *param_1 = 0x100000;
  *(undefined2 *)(param_1 + 2) = 0;
  *(undefined2 *)((int)param_1 + 10) = 0;
  return;
}



/* 8002e84c */
/* upstream candidate. Purpose unresolved */


int resident_sound_attenuate_8002e84c(int param_1,int *param_2,uint param_3)

{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 0xff;
  if (param_1 != 0xff) {
    iVar2 = param_1 * 0x14;
    (&DAT_800c5831)[iVar2] = (&DAT_800c5831)[iVar2] | 0x10;
    iVar3 = 0x3fff - (*param_2 << (param_3 & 0x1f));
    iVar4 = iVar3;
    if (iVar3 < 0) {
      iVar4 = 0;
    }
    iVar4 = iVar4 * iVar4;
    if (0x4000 < iVar3) {
      iVar4 = 0x10000000;
    }
    uVar1 = (undefined2)((int)*(short *)(iVar2 + -0x7ff3a7cc) * (iVar4 >> 0xe) >> 0xe);
    *(undefined2 *)(iVar2 + -0x7ff3a7ca) = uVar1;
    *(undefined2 *)(iVar2 + -0x7ff3a7cc) = uVar1;
    iVar4 = param_1;
  }
  return iVar4;
}



/* 8002e8dc */
/* upstream candidate. Purpose unresolved */


int resident_sound_pan_8002e8dc(int param_1,int *param_2)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  iVar5 = 0xff;
  if (param_1 != 0xff) {
    iVar2 = param_1 * 0x14;
    (&DAT_800c5831)[iVar2] = (&DAT_800c5831)[iVar2] | 0x10;
    iVar5 = (int)*(short *)(iVar2 + -0x7ff3a7cc);
    uVar3 = *(ushort *)(param_2 + 2) >> 1 & 0x3fff;
    sVar1 = (&DAT_800104ac)[uVar3 + 0x1000];
    *(short *)(iVar2 + -0x7ff3a7cc) = (short)(iVar5 * (short)(&DAT_800104ac)[uVar3] >> 0xe);
    *(short *)(iVar2 + -0x7ff3a7ca) = (short)(iVar5 * sVar1 >> 0xe);
    if (*(short *)(iVar2 + -0x7ff3a7cc) < 0) {
      *(short *)(iVar2 + -0x7ff3a7cc) = -*(short *)(iVar2 + -0x7ff3a7cc);
    }
    if (*(short *)(iVar2 + -0x7ff3a7ca) < 0) {
      *(short *)(iVar2 + -0x7ff3a7ca) = -*(short *)(iVar2 + -0x7ff3a7ca);
    }
    iVar4 = *param_2 * -0x40 + 0x4000;
    if (iVar4 < 0) {
      iVar4 = 0;
    }
    iVar5 = iVar5 * iVar4 >> 0xe;
    if (*(short *)(iVar2 + -0x7ff3a7cc) < iVar5) {
      *(short *)(iVar2 + -0x7ff3a7cc) = (short)iVar5;
    }
    if (*(short *)(iVar2 + -0x7ff3a7ca) < iVar5) {
      *(short *)(iVar2 + -0x7ff3a7ca) = (short)iVar5;
    }
    if (0x3fff < *(short *)(iVar2 + -0x7ff3a7cc)) {
      *(undefined2 *)(iVar2 + -0x7ff3a7cc) = 0x3fff;
    }
    iVar5 = param_1;
    if (0x3fff < *(short *)(iVar2 + -0x7ff3a7ca)) {
      *(undefined2 *)(iVar2 + -0x7ff3a7ca) = 0x3fff;
    }
  }
  return iVar5;
}



/* 8002ea24 */
/* upstream candidate. Purpose unresolved */


int resident_sound_side_8002ea24(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0xff;
  if (param_1 != 0xff) {
    iVar1 = param_1 * 0x14;
    (&DAT_800c5831)[iVar1] = (&DAT_800c5831)[iVar1] | 0x10;
    iVar2 = param_1;
    if (param_2 < 0) {
      *(short *)(iVar1 + -0x7ff3a7cc) = -*(short *)(iVar1 + -0x7ff3a7cc);
    }
  }
  return iVar2;
}



/* 8002ea74 */
/* upstream candidate. visible returns 0xff, param_1 */


int resident_stereo_split_8002ea74(int param_1,int param_2,int param_3)

{
  short sVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  ushort uVar6;
  
  if (param_1 == 0xff) {
    return 0xff;
  }
  if (param_2 == 0xff) {
    return 0xff;
  }
  iVar3 = param_1 * 0x14;
  (&DAT_800c5831)[iVar3] = (&DAT_800c5831)[iVar3] | 0x10;
  param_2 = param_2 * 0x14;
  sVar1 = *(short *)(param_2 + -0x7ff3a7cc);
  (&DAT_800c5831)[param_2] = (&DAT_800c5831)[param_2] | 0x10;
  *(undefined2 *)(param_2 + -0x7ff3a7c4) = *(undefined2 *)(iVar3 + -0x7ff3a7c4);
  if (sVar1 < 0) {
    uVar6 = 1;
  }
  else {
    uVar6 = *(ushort *)(param_2 + -0x7ff3a7ca) >> 0xe & 2;
  }
  iVar4 = (int)*(short *)(param_3 + 10);
  if (iVar4 < 0x401) {
    if (iVar4 < -0x400) {
      *(undefined2 *)(param_2 + -0x7ff3a7cc) = *(undefined2 *)(iVar3 + -0x7ff3a7cc);
      *(undefined2 *)(param_2 + -0x7ff3a7ca) = *(undefined2 *)(iVar3 + -0x7ff3a7ca);
      *(undefined2 *)(iVar3 + -0x7ff3a7cc) = 0;
      *(undefined2 *)(iVar3 + -0x7ff3a7ca) = 0;
    }
    else {
      uVar5 = (iVar4 + 0x400) * 2 & 0x3fff;
      sVar1 = (&DAT_800104ac)[uVar5 + 0x1000];
      *(short *)(param_2 + -0x7ff3a7cc) =
           (short)((int)*(short *)(iVar3 + -0x7ff3a7cc) * (int)sVar1 >> 0xe);
      sVar2 = (&DAT_800104ac)[uVar5];
      *(short *)(param_2 + -0x7ff3a7ca) =
           (short)((int)*(short *)(iVar3 + -0x7ff3a7ca) * (int)sVar1 >> 0xe);
      *(short *)(iVar3 + -0x7ff3a7cc) =
           (short)((int)*(short *)(iVar3 + -0x7ff3a7cc) * (int)sVar2 >> 0xe);
      *(short *)(iVar3 + -0x7ff3a7ca) =
           (short)((int)*(short *)(iVar3 + -0x7ff3a7ca) * (int)sVar2 >> 0xe);
    }
  }
  else {
    *(undefined2 *)(param_2 + -0x7ff3a7cc) = 0;
    *(undefined2 *)(param_2 + -0x7ff3a7ca) = 0;
  }
  if (uVar6 == 1) {
    sVar1 = *(short *)(param_2 + -0x7ff3a7cc);
  }
  else {
    if (uVar6 == 2) {
      *(short *)(param_2 + -0x7ff3a7ca) = -*(short *)(param_2 + -0x7ff3a7ca);
      return param_1;
    }
    sVar1 = *(short *)(param_2 + -0x7ff3a7cc);
    if (*(short *)(param_2 + -0x7ff3a7ca) < *(short *)(param_2 + -0x7ff3a7cc)) {
      *(short *)(param_2 + -0x7ff3a7ca) = -*(short *)(param_2 + -0x7ff3a7ca);
      return param_1;
    }
  }
  *(short *)(param_2 + -0x7ff3a7cc) = -sVar1;
  return param_1;
}



/* 8002ec48 */
/* upstream candidate. Purpose unresolved */


int resident_sound_height_8002ec48(int param_1,int param_2)

{
  int iVar1;
  undefined2 uVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0xff;
  if (param_1 != 0xff) {
    iVar3 = param_1 * 0x14;
    (&DAT_800c5831)[iVar3] = (&DAT_800c5831)[iVar3] | 0x10;
    iVar1 = ((*(int *)(param_2 + 4) + 0x470) * 0x200) / 0x8e0;
    iVar4 = iVar1;
    if (iVar1 < 0) {
      iVar4 = 0;
    }
    if (0x1ff < iVar1) {
      iVar4 = 0x1ff;
    }
    uVar2 = resident_pitch_add_8002e64c((int)*(short *)(iVar3 + -0x7ff3a7c2),(int)(short)(&DAT_800b0500)[iVar4]);
    *(undefined2 *)(iVar3 + -0x7ff3a7c4) = uVar2;
    iVar3 = param_1;
  }
  return iVar3;
}



/* 8002ed08 */
/* upstream candidate. Purpose unresolved */


void resident_alert_init_8002ed08(undefined *param_1,undefined param_2,undefined param_3,undefined2 param_4,
                 undefined param_5)

{
  *param_1 = 0;
  param_1[1] = param_2;
  param_1[2] = param_3;
  *(undefined2 *)(param_1 + 4) = param_4;
  param_1[3] = 0xff;
  param_1[6] = param_5;
  return;
}



/* 8002ed2c */
/* upstream candidate. visible returns -1 / invokes rand */


char resident_alert_sound_8002ed2c(uint *param_1,char *param_2)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  
  if ((*param_2 == '\0') && (*param_1 < (uint)(int)*(short *)(param_2 + 4))) {
    if ((int)(uint)(byte)param_2[6] < (int)param_1[1]) {
      *param_2 = '\x01';
      if (*(short *)((int)param_1 + 10) < 0) {
        cVar1 = resident_sound_play_free_8002dcb0(param_2[2]);
        param_2[3] = cVar1;
      }
      else {
        cVar1 = resident_sound_play_free_8002dcb0(param_2[1]);
        param_2[3] = cVar1;
      }
    }
    else if ((int)(uint)((byte)param_2[6] >> 1) < (int)param_1[1]) {
      *param_2 = '\x01';
      iVar2 = rand();
      cVar1 = resident_sound_play_8002db4c(iVar2 % 3 + 10);
      param_2[3] = cVar1;
    }
    uVar3 = rand();
    resident_sound_detune_8002f0d4(param_2[3],-(uVar3 & 0x3ff));
  }
  if (*param_2 == '\x01') {
    if ((byte)param_2[3] == 0xff) {
      return -1;
    }
    if ((&DAT_800c5833)[(uint)(byte)param_2[3] * 0x14] == '\0') {
      param_2[3] = -1;
      *param_2 = '\0';
    }
  }
  return param_2[3];
}



/* 8002ee7c */
/* upstream candidate. body: *param_1 = 0; param_1[1] = param_2; return; */


void resident_mod_init_8002ee7c(undefined *param_1,undefined param_2)

{
  *param_1 = 0;
  param_1[1] = param_2;
  return;
}



/* 8002ee88 */
/* upstream candidate. Purpose unresolved */


void resident_mod_volume_8002ee88(byte *param_1,byte param_2,ushort param_3)

{
  param_1[2] = param_2;
  *(ushort *)(param_1 + 4) = param_3 & 0xff;
  *(undefined2 *)(param_1 + 8) = 0;
  *param_1 = *param_1 | 1;
  return;
}



/* 8002eea8 */
/* upstream candidate. Purpose unresolved */


void resident_mod_pitch_8002eea8(byte *param_1,byte param_2,ushort param_3)

{
  param_1[3] = param_2;
  *(ushort *)(param_1 + 6) = param_3 & 0xff;
  *(undefined2 *)(param_1 + 10) = 0;
  *param_1 = *param_1 | 2;
  return;
}



/* 8002eec8 */
/* upstream candidate. invokes trap */


byte resident_modulate_8002eec8(byte *param_1)

{
  short sVar1;
  byte bVar2;
  undefined2 uVar3;
  uint uVar4;
  int iVar5;
  
  bVar2 = 0xff;
  if (param_1[1] != 0xff) {
    iVar5 = (uint)param_1[1] * 0x14;
    if ((*param_1 & 1) != 0) {
      uVar4 = (uint)param_1[2];
      if (uVar4 == 0) {
        trap(0x1c00);
      }
      if ((uVar4 == 0xffffffff) && ((int)*(short *)(param_1 + 8) << 0xe == -0x80000000)) {
        trap(0x1800);
      }
      sVar1 = (short)((int)(short)(&DAT_800104ac)
                                  [((int)*(short *)(param_1 + 8) << 0xe) / (int)uVar4 & 0x3fff] *
                      (int)*(short *)(param_1 + 4) >> 0xe);
      *(short *)(iVar5 + -0x7ff3a7cc) = *(short *)(iVar5 + -0x7ff3a7cc) + sVar1;
      *(short *)(iVar5 + -0x7ff3a7ca) = *(short *)(iVar5 + -0x7ff3a7ca) + sVar1;
      if (0x3fff < *(short *)(iVar5 + -0x7ff3a7cc)) {
        *(undefined2 *)(iVar5 + -0x7ff3a7cc) = 0x3fff;
      }
      if (0x3fff < *(short *)(iVar5 + -0x7ff3a7ca)) {
        *(undefined2 *)(iVar5 + -0x7ff3a7ca) = 0x3fff;
      }
      if (*(short *)(iVar5 + -0x7ff3a7cc) < 0) {
        *(undefined2 *)(iVar5 + -0x7ff3a7cc) = 0;
      }
      if (*(short *)(iVar5 + -0x7ff3a7ca) < 0) {
        *(undefined2 *)(iVar5 + -0x7ff3a7ca) = 0;
      }
      sVar1 = *(short *)(param_1 + 8);
      *(short *)(param_1 + 8) = sVar1 + 1;
      if ((short)(ushort)param_1[2] <= (short)(sVar1 + 1)) {
        *(undefined2 *)(param_1 + 8) = 0;
      }
    }
    if ((*param_1 & 2) != 0) {
      uVar4 = (uint)param_1[3];
      if (uVar4 == 0) {
        trap(0x1c00);
      }
      if ((uVar4 == 0xffffffff) && ((int)*(short *)(param_1 + 10) << 0xe == -0x80000000)) {
        trap(0x1800);
      }
      uVar3 = resident_pitch_add_8002e64c((int)*(short *)(iVar5 + -0x7ff3a7c4),
                           (int)(short)(&DAT_800104ac)
                                       [((int)*(short *)(param_1 + 10) << 0xe) / (int)uVar4 & 0x3fff
                                       ] * (int)*(short *)(param_1 + 6) * 4 >> 0x10);
      *(undefined2 *)(iVar5 + -0x7ff3a7c4) = uVar3;
      sVar1 = *(short *)(param_1 + 10);
      *(short *)(param_1 + 10) = sVar1 + 1;
      if ((short)(ushort)param_1[3] <= (short)(sVar1 + 1)) {
        *(undefined2 *)(param_1 + 10) = 0;
      }
    }
    bVar2 = param_1[1];
  }
  return bVar2;
}



/* 8002f0d4 */
/* upstream candidate. Purpose unresolved */


int resident_sound_detune_8002f0d4(int param_1,short param_2)

{
  short sVar1;
  undefined2 uVar2;
  int iVar3;
  
  iVar3 = 0xff;
  if (param_1 != 0xff) {
    iVar3 = param_1 * 0x14;
    sVar1 = *(short *)(iVar3 + -0x7ff3a7c4);
    (&DAT_800c5831)[iVar3] = (&DAT_800c5831)[iVar3] | 0x10;
    uVar2 = resident_pitch_add_8002e64c((int)sVar1,(int)param_2);
    *(undefined2 *)(iVar3 + -0x7ff3a7c4) = uVar2;
    iVar3 = param_1;
  }
  return iVar3;
}



/* 8002f140 */
/* upstream candidate. loop */


void resident_snd_delayed_reset_8002f140(void)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    resident_snd_delayed_clear_8002f178(iVar1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 8);
  return;
}



/* 8002f178 */
/* upstream candidate. body: (&DAT_800c6550)[param_1 * 4] = 0xff; *(undefined2 *)(&DAT_800c6552 + param_1 * 4) = 0xffff; return; */


void resident_snd_delayed_clear_8002f178(int param_1)

{
  (&DAT_800c6550)[param_1 * 4] = 0xff;
  *(undefined2 *)(&DAT_800c6552 + param_1 * 4) = 0xffff;
  return;
}



/* 8002f19c */
/* upstream candidate. loop / visible returns -1 */


int resident_cue_add_8002f19c(undefined param_1,undefined2 param_2)

{
  undefined *puVar1;
  int iVar2;
  
  iVar2 = 0;
  puVar1 = &DAT_800c6550;
  do {
    if (*(short *)(puVar1 + 2) == -1) {
      *puVar1 = param_1;
      *(undefined2 *)(puVar1 + 2) = param_2;
      return iVar2;
    }
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 4;
  } while (iVar2 < 8);
  return -1;
}



/* 8002f1e0 */
/* upstream candidate. loop */


void resident_snd_delayed_update_8002f1e0(void)

{
  short sVar1;
  undefined *puVar2;
  int iVar3;
  
  iVar3 = 0;
  puVar2 = &DAT_800c6550;
  do {
    sVar1 = *(short *)(puVar2 + 2);
    if ((-1 < *(short *)(puVar2 + 2)) && (*(short *)(puVar2 + 2) = sVar1 + -1, sVar1 == 1)) {
      resident_sound_play_8002db4c(*puVar2);
      resident_snd_delayed_clear_8002f178(iVar3);
    }
    iVar3 = iVar3 + 1;
    puVar2 = puVar2 + 4;
  } while (iVar3 < 8);
  return;
}



/* 8002f254 */
/* upstream candidate. loop */


void resident_sound_queue_reset_8002f254(void)

{
  undefined *puVar1;
  int iVar2;
  
  iVar2 = 0;
  puVar1 = &DAT_800c6570;
  uGp00000324 = 0;
  uGp00000325 = 0;
  do {
    *puVar1 = 0xff;
    puVar1[1] = 0xff;
    *(undefined2 *)(puVar1 + 2) = 0xffff;
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 4;
  } while (iVar2 < 0x20);
  return;
}



/* 8002f294 */
/* upstream candidate. Purpose unresolved */


void resident_sound_queue_push_8002f294(undefined2 param_1,undefined param_2)

{
  *(undefined2 *)(&DAT_800c6572 + (uint)bGp00000325 * 4) = param_1;
  (&DAT_800c6570)[(uint)bGp00000325 * 4] = param_2;
  bGp00000325 = bGp00000325 + 1 & 0x1f;
  return;
}



/* 8002f2cc */
/* upstream candidate. Purpose unresolved */


void resident_snd_queue_update_8002f2cc(void)

{
  undefined uVar1;
  int iVar2;
  
  iVar2 = (uint)bGp00000324 * 4;
  if ((byte)(&DAT_800c6571)[iVar2] == 0xff) {
    if (*(short *)(&DAT_800c6572 + iVar2) == -1) {
      bGp00000325 = bGp00000324;
    }
    else if ((~*puGp000002ec & 0x20000000) != 0) {
      if (*(short *)(&DAT_800c6572 + iVar2) == 0) {
        uVar1 = resident_sound_play_8002db4c((&DAT_800c6570)[iVar2]);
        (&DAT_800c6571)[iVar2] = uVar1;
      }
      *(short *)(&DAT_800c6572 + iVar2) = *(short *)(&DAT_800c6572 + iVar2) + -1;
    }
  }
  else if ((&DAT_800c5833)[(uint)(byte)(&DAT_800c6571)[iVar2] * 0x14] == '\0') {
    (&DAT_800c6571)[iVar2] = 0xff;
    (&DAT_800c6570)[iVar2] = 0xff;
    *(undefined2 *)(&DAT_800c6572 + iVar2) = 0xffff;
    bGp00000324 = bGp00000324 + 1 & 0x1f;
  }
  return;
}



/* 8002f3c0 */
/* upstream candidate. invokes rand */


void resident_sound_at_8002f3c0(undefined4 param_1,undefined4 param_2,undefined param_3)

{
  int iVar1;
  uint uVar2;
  undefined auStack_20 [10];
  short local_16;
  
  iVar1 = resident_sound_play_8002db4c();
  if (iVar1 != 0xff) {
    resident_sound_listener_8002e6dc(auStack_20,*(int *)(iGp000002e0 + 0x28) + 4,param_2);
    resident_sound_attenuate_8002e84c(iVar1,auStack_20,param_3);
    resident_sound_pan_8002e8dc(iVar1,auStack_20);
    resident_sound_side_8002ea24(iVar1,(int)local_16);
    uVar2 = rand();
    resident_sound_detune_8002f0d4(iVar1,(uVar2 & 0x3ff) - 0x200);
  }
  return;
}



/* 8002f460 */
/* upstream candidate. invokes rand */


void resident_sound_at_repeat_8002f460(undefined4 param_1,undefined4 param_2,undefined param_3)

{
  int iVar1;
  uint uVar2;
  undefined auStack_20 [10];
  short local_16;
  
  iVar1 = resident_voice_for_repeat_8002dbe0();
  if (iVar1 != 0xff) {
    resident_sound_listener_8002e6dc(auStack_20,*(int *)(iGp000002e0 + 0x28) + 4,param_2);
    resident_sound_attenuate_8002e84c(iVar1,auStack_20,param_3);
    resident_sound_pan_8002e8dc(iVar1,auStack_20);
    resident_sound_side_8002ea24(iVar1,(int)local_16);
    uVar2 = rand();
    resident_sound_detune_8002f0d4(iVar1,(uVar2 & 0x3ff) - 0x200);
  }
  return;
}



/* 8002f500 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_alert_channels_open_8002f500(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  char cVar3;
  char cVar4;
  char cVar5;
  int iVar6;
  
  iVar2 = 0;
  _DAT_800c6610 = param_1;
  if (0 < param_1) {
    puVar1 = (undefined4 *)&DAT_800c6630;
    iVar6 = -0x7ff399ac;
    cVar5 = '\b';
    cVar4 = '\a';
    cVar3 = '\x06';
    do {
      *(char *)(iVar2 + -0x7ff399ec) = cVar3;
      *(char *)(iVar2 + -0x7ff399e8) = cVar4;
      *(char *)(iVar2 + -0x7ff399e4) = cVar5;
      *puVar1 = 0;
      puVar1[2] = 0xffffffff;
      resident_fade_reset_8002e834(iVar6);
      iVar6 = iVar6 + 0x5c;
      *(undefined *)(puVar1 + 0xc) = 0;
      *(undefined2 *)((int)puVar1 + 0x5a) = 0;
      *(undefined2 *)(puVar1 + 0x16) = 0;
      *(undefined2 *)((int)puVar1 + 0x56) = 0;
      *(undefined2 *)(puVar1 + 0x15) = 0;
      *(undefined2 *)((int)puVar1 + 0x52) = 0;
      *(undefined2 *)(puVar1 + 0x14) = 0;
      puVar1 = puVar1 + 0x17;
      cVar5 = cVar5 + '\x03';
      cVar4 = cVar4 + '\x03';
      iVar2 = iVar2 + 1;
      cVar3 = cVar3 + '\x03';
    } while (iVar2 < param_1);
  }
  for (; iVar2 < 4; iVar2 = iVar2 + 1) {
    *(undefined *)(iVar2 + -0x7ff399ec) = 0xff;
    *(undefined *)(iVar2 + -0x7ff399e8) = 0xff;
    *(undefined *)(iVar2 + -0x7ff399e4) = 0xff;
  }
  return;
}



/* 8002f620 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_alert_channels_stop_8002f620(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  _DAT_800c6610 = 0;
  puVar1 = (undefined4 *)&DAT_800c6630;
  iVar4 = -0x7ff399ac;
  iVar2 = 0;
  do {
    iVar3 = iVar2 + 1;
    resident_voice_release_8002dda8(*(undefined *)(iVar2 + -0x7ff399ec));
    resident_voice_release_8002dda8(*(undefined *)(iVar2 + -0x7ff399e8));
    resident_voice_release_8002dda8(*(undefined *)(iVar2 + -0x7ff399e4));
    *(undefined *)(iVar2 + -0x7ff399ec) = 0xff;
    *(undefined *)(iVar2 + -0x7ff399e8) = 0xff;
    *(undefined *)(iVar2 + -0x7ff399e4) = 0xff;
    *puVar1 = 0;
    puVar1[2] = 0xffffffff;
    resident_fade_reset_8002e834(iVar4);
    iVar4 = iVar4 + 0x5c;
    *(undefined *)(puVar1 + 0xc) = 0;
    puVar1 = puVar1 + 0x17;
    iVar2 = iVar3;
  } while (iVar3 < 4);
  return;
}



/* 8002f6e4 */
/* upstream candidate. body: *(undefined4 *)(param_1 * 0x5c + -0x7ff399ac) = param_2; return; */


void resident_engine_set_word_8002f6e4(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 * 0x5c + -0x7ff399ac) = param_2;
  return;
}



/* 8002f70c */
/* upstream candidate. Purpose unresolved */


void resident_engine_set_kind_8002f70c(int param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = (uint)*(ushort *)(*(int *)(param_2 * 4 + iGp000002e8) + 0x48);
  if (uVar1 < 0x30) {
    *(uint *)(&DAT_800c6634 + param_1 * 0x5c) = (uint)(byte)(&DAT_800b0964)[uVar1 & 0x3f];
  }
  return;
}



/* 8002f770 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_engine_assign_8002f770(uint *param_1,uint *param_2)

{
  uint *puVar1;
  uint *puVar2;
  undefined *puVar3;
  uint uVar4;
  uint uVar5;
  uint *puVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  
  uVar8 = 0;
  uVar7 = 0;
  uVar5 = 0;
  if (0 < _DAT_800c6610) {
    puVar3 = &DAT_800c6630;
    do {
      if ((((int)(uVar8 & 0xff) >> (uVar5 & 0x1f) & 1U) == 0) &&
         (uVar4 = 0, puVar1 = param_1, puVar2 = param_2, 0 < _DAT_800c6610)) {
        do {
          if ((((int)(uVar7 & 0xff) >> (uVar4 & 0x1f) & 1U) == 0) &&
             (*(uint *)(puVar3 + 8) == *puVar1)) {
            *puVar2 = uVar5;
            uVar8 = uVar8 | 1 << (uVar5 & 0x1f);
            uVar7 = uVar7 | 1 << (uVar4 & 0x1f);
            break;
          }
          uVar4 = uVar4 + 1;
          puVar1 = puVar1 + 1;
          puVar2 = puVar2 + 1;
        } while ((int)uVar4 < _DAT_800c6610);
      }
      uVar5 = uVar5 + 1;
      puVar3 = puVar3 + 0x5c;
    } while ((int)uVar5 < _DAT_800c6610);
  }
  uVar5 = 0;
  if (0 < _DAT_800c6610) {
    puVar1 = (uint *)&DAT_800c6630;
    iVar9 = 0;
    do {
      if ((((int)(uVar8 & 0xff) >> (uVar5 & 0x1f) & 1U) == 0) &&
         (uVar4 = 0, puVar2 = param_1, puVar6 = param_2, 0 < _DAT_800c6610)) {
        do {
          if (((int)(uVar7 & 0xff) >> (uVar4 & 0x1f) & 1U) == 0) {
            puVar1[2] = *puVar2;
            if (*puVar2 == 0xffffffff) {
              *puVar1 = *puVar1 | 2;
              resident_fade_reset_8002e834(iVar9 + -0x7ff399ac);
              *puVar6 = uVar5;
            }
            else {
              *puVar1 = *puVar1 | 1;
              resident_engine_set_kind_8002f70c(uVar5,*puVar2);
              *puVar6 = uVar5;
            }
            uVar8 = uVar8 | 1 << (uVar5 & 0x1f);
            uVar7 = uVar7 | 1 << (uVar4 & 0x1f);
            break;
          }
          uVar4 = uVar4 + 1;
          puVar2 = puVar2 + 1;
          puVar6 = puVar6 + 1;
        } while ((int)uVar4 < _DAT_800c6610);
      }
      puVar1 = puVar1 + 0x17;
      uVar5 = uVar5 + 1;
      iVar9 = iVar9 + 0x5c;
    } while ((int)uVar5 < _DAT_800c6610);
  }
  return;
}



/* 8002f778 */
/* unresolved. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_entry_8002f778(uint *param_1,uint *param_2)

{
  int in_v0;
  uint *puVar1;
  int in_v1;
  uint *puVar2;
  undefined *puVar3;
  uint uVar4;
  uint uVar5;
  uint *puVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  
  uVar8 = 0;
  uVar7 = 0;
  uVar5 = 0;
  if (0 < in_v0) {
    puVar3 = &DAT_800c6630;
    do {
      if ((((int)(uVar8 & 0xff) >> (uVar5 & 0x1f) & 1U) == 0) &&
         (uVar4 = 0, puVar1 = param_1, puVar2 = param_2, 0 < *(int *)(in_v1 + 0x6610))) {
        do {
          if ((((int)(uVar7 & 0xff) >> (uVar4 & 0x1f) & 1U) == 0) &&
             (*(uint *)(puVar3 + 8) == *puVar1)) {
            *puVar2 = uVar5;
            uVar8 = uVar8 | 1 << (uVar5 & 0x1f);
            uVar7 = uVar7 | 1 << (uVar4 & 0x1f);
            break;
          }
          uVar4 = uVar4 + 1;
          puVar1 = puVar1 + 1;
          puVar2 = puVar2 + 1;
        } while ((int)uVar4 < *(int *)(in_v1 + 0x6610));
      }
      uVar5 = uVar5 + 1;
      puVar3 = puVar3 + 0x5c;
    } while ((int)uVar5 < _DAT_800c6610);
    in_v1 = -0x7ff40000;
  }
  uVar5 = 0;
  if (0 < *(int *)(in_v1 + 0x6610)) {
    puVar1 = (uint *)&DAT_800c6630;
    iVar9 = 0;
    do {
      if ((((int)(uVar8 & 0xff) >> (uVar5 & 0x1f) & 1U) == 0) &&
         (uVar4 = 0, puVar2 = param_1, puVar6 = param_2, 0 < *(int *)(in_v1 + 0x6610))) {
        do {
          if (((int)(uVar7 & 0xff) >> (uVar4 & 0x1f) & 1U) == 0) {
            puVar1[2] = *puVar2;
            if (*puVar2 == 0xffffffff) {
              *puVar1 = *puVar1 | 2;
              resident_fade_reset_8002e834(iVar9 + -0x7ff399ac);
              *puVar6 = uVar5;
            }
            else {
              *puVar1 = *puVar1 | 1;
              resident_engine_set_kind_8002f70c(uVar5,*puVar2);
              *puVar6 = uVar5;
            }
            uVar8 = uVar8 | 1 << (uVar5 & 0x1f);
            uVar7 = uVar7 | 1 << (uVar4 & 0x1f);
            break;
          }
          uVar4 = uVar4 + 1;
          puVar2 = puVar2 + 1;
          puVar6 = puVar6 + 1;
        } while ((int)uVar4 < _DAT_800c6610);
      }
      puVar1 = puVar1 + 0x17;
      in_v1 = -0x7ff40000;
      uVar5 = uVar5 + 1;
      iVar9 = iVar9 + 0x5c;
    } while ((int)uVar5 < _DAT_800c6610);
  }
  return;
}



/* 8002f9ac */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_engine_mix_8002f9ac(undefined4 param_1)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  uint *puVar4;
  undefined2 uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  undefined4 uVar11;
  uint uVar12;
  char *pcVar13;
  int iVar14;
  uint *puVar15;
  int local_40;
  int local_30;
  int local_2c;
  
  local_40 = 0;
  if (0 < _DAT_800c6610) {
    puVar15 = (uint *)&DAT_800c6630;
    local_30 = 0;
    local_2c = -0x7ff3998c;
    do {
      iVar6 = puVar15[1] * 0x14;
      iVar10 = local_30 + -0x7ff399ac;
      pcVar13 = &DAT_800c6660 + local_30;
      bVar1 = *(byte *)(local_40 + -0x7ff399ec);
      iVar14 = local_30 + -0x7ff39998;
      bVar2 = *(byte *)(local_40 + -0x7ff399e8);
      bVar3 = *(byte *)(local_40 + -0x7ff399e4);
      uVar9 = (uint)bVar1;
      if (uVar9 != 0xff) {
        uVar8 = (uint)bVar2;
        uVar12 = (uint)bVar3;
        if ((uVar8 != 0xff) && (uVar12 != 0xff)) {
          uVar7 = *puVar15;
          if ((uVar7 & 1) == 0) {
            if ((uVar7 & 2) == 0) goto LAB_8002fc40;
            *puVar15 = uVar7 & 0xfffffffd;
            resident_voice_volume_8002dec8(uVar9,0,0);
            resident_voice_volume_8002dec8(uVar8,0,0);
          }
          else {
            *puVar15 = uVar7 & 0xfffffffe;
            resident_voice_start_on_8002dc7c((&DAT_800b0900)[iVar6],uVar9);
            resident_voice_start_on_8002dc7c((&DAT_800b0901)[iVar6],uVar8);
            resident_voice_start_on_8002dc7c((&DAT_800b0902)[iVar6],uVar12);
            uVar5 = resident_pitch_add_8002e64c((int)*(short *)(uVar9 * 0x14 + -0x7ff3a7c2),(uint)bVar1 << 4);
            *(undefined2 *)(uVar9 * 0x14 + -0x7ff3a7c2) = uVar5;
            uVar5 = resident_pitch_add_8002e64c((int)*(short *)(uVar8 * 0x14 + -0x7ff3a7c2),(uint)bVar2 << 4);
            *(undefined2 *)(uVar8 * 0x14 + -0x7ff3a7c2) = uVar5;
            uVar5 = resident_pitch_add_8002e64c((int)*(short *)(uVar12 * 0x14 + -0x7ff3a7c2),(uint)bVar3 << 4);
            *(undefined2 *)(uVar12 * 0x14 + -0x7ff3a7c2) = uVar5;
            resident_alert_init_8002ed08(pcVar13,(&DAT_800b0903)[iVar6],(&DAT_800b0904)[iVar6],
                         (int)*(short *)(&DAT_800b0906 + iVar6),(&DAT_800b0905)[iVar6]);
            resident_mod_init_8002ee7c(iVar14,uVar9);
            resident_mod_volume_8002ee88(iVar14,(&DAT_800b0908)[iVar6],(&DAT_800b090c)[iVar6]);
            resident_mod_pitch_8002eea8(iVar14,(&DAT_800b0909)[iVar6],(&DAT_800b090e)[iVar6]);
            resident_mod_init_8002ee7c(local_2c,uVar12);
            resident_mod_volume_8002ee88(local_2c,(&DAT_800b090a)[iVar6],(&DAT_800b0910)[iVar6]);
            resident_mod_pitch_8002eea8(local_2c,(&DAT_800b090b)[iVar6],(&DAT_800b0912)[iVar6]);
LAB_8002fc40:
            if (puVar15[2] != 0xffffffff) {
              resident_sound_listener_8002e6dc(iVar10,param_1,&DAT_800c663c + local_30);
              resident_voice_volume_8002dec8(bVar3,0x1000,0x1000);
              resident_modulate_8002eec8(local_2c);
              resident_sound_attenuate_8002e84c(bVar3,iVar10,4);
              resident_sound_pan_8002e8dc(bVar3,iVar10);
              resident_voice_reset_mix_8002e67c(bVar1);
              resident_modulate_8002eec8(iVar14);
              resident_sound_attenuate_8002e84c(bVar1,iVar10,2);
              resident_sound_pan_8002e8dc(bVar1,iVar10);
              resident_sound_height_8002ec48(bVar1,iVar10);
              resident_stereo_split_8002ea74(bVar1,bVar2,iVar10);
              if ((*(int *)(&DAT_800c6640 + local_30) < -0xc00000) &&
                 (resident_alert_sound_8002ed2c(iVar10,pcVar13), *pcVar13 == '\x01')) {
                resident_voice_reset_mix_8002e67c(*(undefined *)(local_30 + -0x7ff3999d));
                resident_sound_pan_8002e8dc(*(undefined *)(local_30 + -0x7ff3999d),iVar10);
                resident_sound_height_8002ec48(*(undefined *)(local_30 + -0x7ff3999d),iVar10);
                if ((*(uint *)(iGp000002e0 + 4) & 0x20) != 0) {
                  iVar10 = (uint)*(byte *)(local_30 + -0x7ff3999d) * 0x14;
                  iVar6 = (uint)*(ushort *)(iVar10 + -0x7ff3a7cc) << 0x10;
                  *(short *)(iVar10 + -0x7ff3a7cc) = (short)((iVar6 >> 0x10) - (iVar6 >> 0x1f) >> 1)
                  ;
                  iVar10 = (uint)*(byte *)(local_30 + -0x7ff3999d) * 0x14;
                  iVar6 = (uint)*(ushort *)(iVar10 + -0x7ff3a7ca) << 0x10;
                  *(short *)(iVar10 + -0x7ff3a7ca) = (short)((iVar6 >> 0x10) - (iVar6 >> 0x1f) >> 1)
                  ;
                  goto LAB_8002fe04;
                }
LAB_8002ff80:
                uVar11 = 0x200;
              }
              else {
LAB_8002fe04:
                if ((*(uint *)(iGp000002e0 + 4) & 0x20) == 0) goto LAB_8002ff80;
                iVar6 = (uint)bVar1 * 0x14;
                *(short *)(iVar6 + -0x7ff3a7cc) =
                     (short)((*(short *)(iVar6 + -0x7ff3a7cc) * 0x1e) / 100);
                *(short *)(iVar6 + -0x7ff3a7ca) =
                     (short)((*(short *)(iVar6 + -0x7ff3a7ca) * 0x1e) / 100);
                iVar6 = (uint)bVar2 * 0x14;
                *(short *)(iVar6 + -0x7ff3a7cc) =
                     (short)((*(short *)(iVar6 + -0x7ff3a7cc) * 0x1e) / 100);
                *(short *)(iVar6 + -0x7ff3a7ca) =
                     (short)((*(short *)(iVar6 + -0x7ff3a7ca) * 0x1e) / 100);
                iVar6 = (uint)bVar3 * 0x14;
                uVar11 = 0x800;
                *(short *)(iVar6 + -0x7ff3a7cc) =
                     (short)((*(short *)(iVar6 + -0x7ff3a7cc) * 0x1e) / 100);
                *(short *)(iVar6 + -0x7ff3a7ca) =
                     (short)((*(short *)(iVar6 + -0x7ff3a7ca) * 0x1e) / 100);
              }
              iVar14 = (uint)bVar1 * 0x14;
              resident_vol_slew_800300e0((uint)bVar1,iVar14 + -0x7ff3a7cc,&DAT_800c6680 + local_30,uVar11);
              iVar10 = (uint)bVar2 * 0x14;
              resident_vol_slew_800300e0((uint)bVar2,iVar10 + -0x7ff3a7cc,&DAT_800c6684 + local_30,uVar11);
              iVar6 = (uint)bVar3 * 0x14;
              resident_vol_slew_800300e0((uint)bVar3,iVar6 + -0x7ff3a7cc,&DAT_800c6688 + local_30,uVar11);
              uVar9 = *(uint *)(iVar14 + -0x7ff3a7cc);
              uVar8 = (uint)(undefined *)((int)puVar15 + 0x53) & 3;
              puVar4 = (uint *)((undefined *)((int)puVar15 + 0x53) + -uVar8);
              *puVar4 = *puVar4 & -1 << (uVar8 + 1) * 8 | uVar9 >> (3 - uVar8) * 8;
              puVar15[0x14] = uVar9;
              uVar9 = *(uint *)(iVar10 + -0x7ff3a7cc);
              uVar8 = (uint)(undefined *)((int)puVar15 + 0x57) & 3;
              puVar4 = (uint *)((undefined *)((int)puVar15 + 0x57) + -uVar8);
              *puVar4 = *puVar4 & -1 << (uVar8 + 1) * 8 | uVar9 >> (3 - uVar8) * 8;
              puVar15[0x15] = uVar9;
              uVar9 = *(uint *)(iVar6 + -0x7ff3a7cc);
              uVar8 = (uint)(undefined *)((int)puVar15 + 0x5b) & 3;
              puVar4 = (uint *)((undefined *)((int)puVar15 + 0x5b) + -uVar8);
              *puVar4 = *puVar4 & -1 << (uVar8 + 1) * 8 | uVar9 >> (3 - uVar8) * 8;
              puVar15[0x16] = uVar9;
              goto LAB_8003007c;
            }
            resident_voice_volume_8002dec8(bVar1,0,0);
            resident_voice_volume_8002dec8(bVar2,0,0);
          }
          resident_voice_volume_8002dec8(bVar3,0,0);
        }
      }
LAB_8003007c:
      puVar15 = puVar15 + 0x17;
      local_30 = local_30 + 0x5c;
      local_2c = local_2c + 0x5c;
      local_40 = local_40 + 1;
    } while (local_40 < _DAT_800c6610);
  }
  return;
}


