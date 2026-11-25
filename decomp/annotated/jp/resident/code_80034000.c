/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 80034000 */
/* unresolved. Purpose unresolved */


void resident_entry_80034000(void)

{
  *puGp000002e0 = *puGp000002e0 & 0xfffffffd;
  resident_flight_frame_800339e0(resident_sim_tick_p8_8003307c);
  resident_world_frame_80033dc0();
  return;
}



/* 80034004 */
/* unresolved. Purpose unresolved */


void resident_entry_80034004(uint *param_1)

{
  *param_1 = *param_1 & 0xfffffffd;
  resident_flight_frame_800339e0(resident_sim_tick_p8_8003307c);
  resident_world_frame_80033dc0();
  return;
}



/* 80034040 */
/* unresolved. visible returns 0x50000000 */


uint resident_entry_80034040(void)

{
  uint uVar1;
  
  *puGp000002e0 = *puGp000002e0 & 0xfffffffd;
  resident_flight_frame_800339e0(resident_sim_tick_p9_800330cc);
  if (*(char *)(iGp000002ec + 0x3a5) == '\0') {
    if (*(char *)(iGp000002ec + 0x39e) == '\0') {
      uVar1 = resident_replay_caption_8003545c(*(undefined4 *)(iGp000002ec + 0xc),puGp000002e0[5]);
      puGp000002e0[5] = uVar1;
    }
  }
  else {
    uVar1 = resident_replay_banner_80035578(*(undefined4 *)(iGp000002ec + 0xc),puGp000002e0[5],0x1000);
    puGp000002e0[5] = uVar1;
    if ((*puGp000002e0 & 0x10000000) != 0) {
      resident_sound_reset_8003048c();
      resident_cd_reset_8002c6a8(0,0);
      if ((*(char *)(iGp000002ec + 0x3a5) != '\x01') &&
         ((*(uint *)(iGp000002ec + 0x128) & 0x10) == 0)) {
        return 0x50000000;
      }
      *(undefined *)(iGp000002ec + 0x3a5) = 0;
      return *(uint *)(iGp000002ec + 0x3a0) | 0x60000000;
    }
  }
  uVar1 = resident_world_frame_80033dc0();
  return uVar1;
}



/* 80034160 */
/* unresolved. Purpose unresolved */


void resident_entry_80034160(void)

{
  uint uVar1;
  
  *puGp000002e0 = *puGp000002e0 & 0xfffffffd;
  resident_flight_frame_800339e0(resident_sim_tick_p10_80033104);
  if ((puGp000002e0[1] & 0x1000) != 0) {
    resident_retry_prompt_input_8003514c();
    uVar1 = resident_retry_prompt_draw_800353e8(puGp000002ec[3],puGp000002e0[5]);
    puGp000002e0[5] = uVar1;
    *puGp000002ec = *puGp000002ec | 0x2000000;
    if ((*puGp000002e0 & 0x20) != 0) {
      *puGp000002e0 = *puGp000002e0 & 0xffffffdf;
      resident_voices_off_8002dde0();
      resident_rumble_clear_8002937c();
      resident_request_exit_80032f18(0x400,puGp000002e0[2]);
      resident_player_activate_parameter_8006d078();
    }
  }
  resident_world_frame_80033dc0();
  return;
}



/* 8003423c */
/* upstream candidate. Purpose unresolved */


void resident_phase11_8003423c(void)

{
  *puGp000002e0 = *puGp000002e0 & 0xfffffffd;
  resident_phase11_frame_800332a4();
  resident_world_frame_80033dc0();
  return;
}



/* 80034240 */
/* unresolved. Purpose unresolved */


void resident_entry_80034240(void)

{
  uint *in_v0;
  
  *in_v0 = *in_v0 & 0xfffffffd;
  resident_phase11_frame_800332a4();
  resident_world_frame_80033dc0();
  return;
}



/* 80034274 */
/* upstream candidate. Purpose unresolved */


void resident_phase12_80034274(void)

{
  *puGp000002e0 = *puGp000002e0 & 0xfffffffd;
  resident_phase12_frame_800332c4();
  resident_world_frame_80033dc0();
  return;
}



/* 80034278 */
/* unresolved. Purpose unresolved */


void resident_entry_80034278(void)

{
  uint *in_v0;
  
  *in_v0 = *in_v0 & 0xfffffffd;
  resident_phase12_frame_800332c4();
  resident_world_frame_80033dc0();
  return;
}



/* 800342ac */
/* unresolved. Purpose unresolved */


void resident_entry_800342ac(void)

{
  *puGp000002e0 = *puGp000002e0 & 0xfffffffd;
  resident_flight_frame_800339e0(resident_sim_tick_p13_800331e0);
  resident_world_frame_80033dc0();
  return;
}



/* 800342b0 */
/* unresolved. Purpose unresolved */


void resident_entry_800342b0(uint *param_1)

{
  *param_1 = *param_1 & 0xfffffffd;
  resident_flight_frame_800339e0(resident_sim_tick_p13_800331e0);
  resident_world_frame_80033dc0();
  return;
}



/* 800342ec */
/* unresolved. Purpose unresolved */


void resident_entry_800342ec(void)

{
  uint uVar1;
  
  *puGp000002ec = *puGp000002ec | 0x2000000;
  *puGp000002e0 = *puGp000002e0 & 0xfffffffd;
  resident_continue_menu_input_80035044();
  resident_flight_frame_800339e0(resident_empty_return_8003329c);
  uVar1 = resident_continue_menu_draw_80035184(puGp000002ec[3],puGp000002e0[5]);
  puGp000002e0[5] = uVar1;
  resident_world_frame_80033dc0();
  return;
}



/* 80034360 */
/* upstream candidate. Purpose unresolved */


uint * resident_pause_text_80034360(undefined2 param_1,undefined2 param_2,uint *param_3,uint *param_4,uint *param_5,
                   uint param_6)

{
  *(undefined2 *)(param_4 + 2) = param_1;
  *(undefined2 *)((int)param_4 + 10) = param_2;
  param_4[1] = param_6 | param_6 << 8 | param_6 << 0x10 | 0x66000000;
  param_4[3] = *param_5;
  param_4[4] = param_5[1];
  *param_4 = *param_3 | 0x4000000;
  *param_3 = (uint)param_4 & 0xffffff;
  return param_4 + 5;
}



/* 800343c8 */
/* upstream candidate. Purpose unresolved */


uint * resident_pause_box_800343c8(uint *param_1,uint *param_2,short *param_3,int param_4)

{
  short sVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  uint uVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  short sVar9;
  short sVar10;
  uint uVar11;
  short sVar12;
  uint uVar13;
  uint uVar14;
  
  sVar1 = *param_3;
  sVar2 = param_3[1];
  sVar3 = param_3[2];
  if (param_4 == 1) {
    iVar4 = 0x5dd6;
    uVar11 = 0x76808080;
    uVar14 = 0x62000000;
    uVar13 = 0x62484848;
  }
  else {
    iVar4 = 0x5d56;
    if (param_4 == 2) {
      uVar11 = 0x76808080;
      uVar14 = 0x62000098;
      uVar13 = 0x62000000;
    }
    else {
      uVar11 = 0x74808080;
      uVar14 = 0x60000098;
      uVar13 = 0x60000000;
    }
    uVar13 = uVar13 | 0x30f8;
  }
  uVar5 = iVar4 << 0x10;
  sVar6 = sVar1 + sVar3 + -8;
  sVar8 = sVar2 + param_3[3];
  sVar12 = sVar8 + -8;
  sVar9 = param_3[3] + -0x10;
  param_2[1] = uVar11;
  *(short *)(param_2 + 2) = sVar1;
  *(short *)((int)param_2 + 10) = sVar2;
  param_2[3] = uVar5 | 0x40e8;
  *param_2 = *param_1 | 0x3000000;
  *param_1 = (uint)param_2 & 0xffffff;
  param_2[5] = uVar11;
  *(short *)(param_2 + 6) = sVar6;
  *(short *)((int)param_2 + 0x1a) = sVar2;
  param_2[7] = uVar5 | 0x40f8;
  param_2[4] = *param_1 | 0x3000000;
  *param_1 = (uint)(param_2 + 4) & 0xffffff;
  param_2[9] = uVar11;
  *(short *)(param_2 + 10) = sVar1;
  *(short *)((int)param_2 + 0x2a) = sVar12;
  param_2[0xb] = uVar5 | 0x50e8;
  param_2[8] = *param_1 | 0x3000000;
  *param_1 = (uint)(param_2 + 8) & 0xffffff;
  param_2[0xd] = uVar11;
  *(short *)(param_2 + 0xe) = sVar6;
  *(short *)((int)param_2 + 0x3a) = sVar12;
  param_2[0xf] = uVar5 | 0x50f8;
  sVar10 = sVar2 + 8;
  sVar7 = sVar1 + 8;
  param_2[0xc] = *param_1 | 0x3000000;
  *param_1 = (uint)(param_2 + 0xc) & 0xffffff;
  param_2[0x11] = uVar14;
  *(short *)(param_2 + 0x12) = sVar1;
  *(short *)((int)param_2 + 0x4a) = sVar10;
  *(undefined2 *)(param_2 + 0x13) = 2;
  *(short *)((int)param_2 + 0x4e) = sVar9;
  param_2[0x10] = *param_1 | 0x3000000;
  *param_1 = (uint)(param_2 + 0x10) & 0xffffff;
  param_2[0x15] = uVar14;
  *(short *)(param_2 + 0x16) = sVar1 + sVar3 + -2;
  *(short *)((int)param_2 + 0x5a) = sVar10;
  *(undefined2 *)(param_2 + 0x17) = 2;
  *(short *)((int)param_2 + 0x5e) = sVar9;
  sVar6 = sVar3 + -0x10;
  param_2[0x14] = *param_1 | 0x3000000;
  *param_1 = (uint)(param_2 + 0x14) & 0xffffff;
  param_2[0x19] = uVar14;
  *(short *)(param_2 + 0x1a) = sVar7;
  *(short *)((int)param_2 + 0x6a) = sVar2;
  *(short *)(param_2 + 0x1b) = sVar6;
  *(undefined2 *)((int)param_2 + 0x6e) = 2;
  param_2[0x18] = *param_1 | 0x3000000;
  *param_1 = (uint)(param_2 + 0x18) & 0xffffff;
  param_2[0x1d] = uVar14;
  *(short *)(param_2 + 0x1e) = sVar7;
  *(short *)((int)param_2 + 0x7a) = sVar8 + -2;
  *(short *)(param_2 + 0x1f) = sVar6;
  *(undefined2 *)((int)param_2 + 0x7e) = 2;
  param_2[0x1c] = *param_1 | 0x3000000;
  *param_1 = (uint)(param_2 + 0x1c) & 0xffffff;
  param_2[0x21] = uVar13;
  *(short *)(param_2 + 0x22) = sVar7;
  *(short *)((int)param_2 + 0x8a) = sVar2 + 2;
  *(short *)(param_2 + 0x23) = sVar6;
  *(undefined2 *)((int)param_2 + 0x8e) = 6;
  param_2[0x20] = *param_1 | 0x3000000;
  *param_1 = (uint)(param_2 + 0x20) & 0xffffff;
  param_2[0x25] = uVar13;
  *(short *)(param_2 + 0x26) = sVar1 + 2;
  *(short *)((int)param_2 + 0x9a) = sVar10;
  *(short *)(param_2 + 0x27) = sVar3 + -4;
  *(short *)((int)param_2 + 0x9e) = sVar9;
  param_2[0x24] = *param_1 | 0x3000000;
  *param_1 = (uint)(param_2 + 0x24) & 0xffffff;
  param_2[0x29] = uVar13;
  *(short *)(param_2 + 0x2a) = sVar7;
  *(short *)((int)param_2 + 0xaa) = sVar12;
  *(short *)(param_2 + 0x2b) = sVar6;
  *(undefined2 *)((int)param_2 + 0xae) = 6;
  param_2[0x28] = *param_1 | 0x3000000;
  *param_1 = (uint)(param_2 + 0x28) & 0xffffff;
  return param_2 + 0x2c;
}



/* 800346c0 */
/* upstream candidate. Purpose unresolved */


uint * resident_pause_mode_800346c0(uint *param_1,uint *param_2,uint param_3)

{
  *(undefined *)((int)param_2 + 3) = 1;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
  param_2[1] = param_3 & 0x9ff | 0xe1000000;
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *param_1 & 0xffffff;
  *param_1 = *param_1 & 0xff000000 | (uint)param_2 & 0xffffff;
  return param_2 + 2;
}



/* 80034718 */
/* upstream candidate. Purpose unresolved */


void resident_pause_menu_80034718(void)

{
  short sVar1;
  uint uVar2;
  uint uVar3;
  uint *puVar4;
  
  *puGp000002e0 = *puGp000002e0 | 0x40;
  puVar4 = puGp000002e0 + 0xa7;
  if ((puGp000002ec[0x4c] & 1) != 0) {
    *(short *)(puGp000002e0 + 0xa7) = *(short *)(puGp000002e0 + 0xa7) + -1;
  }
  if ((puGp000002ec[0x4c] & 2) != 0) {
    *(short *)(puGp000002e0 + 0xa7) = *(short *)(puGp000002e0 + 0xa7) + 1;
  }
  sVar1 = *(short *)(puGp000002e0 + 0xa7);
  if (sVar1 < 0) {
    *(undefined2 *)(puGp000002e0 + 0xa7) = 4;
    sVar1 = *(short *)(puGp000002e0 + 0xa7);
  }
  if (4 < sVar1) {
    *(undefined2 *)(puGp000002e0 + 0xa7) = 0;
  }
  if ((*(short *)(puGp000002e0 + 0xa7) == 1) && ((puGp000002ec[0x4c] & 0xc) != 0)) {
    *(bool *)((int)puGp000002ec + 0x39d) = *(char *)((int)puGp000002ec + 0x39d) == '\0';
  }
  if ((*(short *)puVar4 == 2) && ((puGp000002ec[0x4c] & 0xc) != 0)) {
    *(bool *)((int)puGp000002ec + 0x39e) = *(char *)((int)puGp000002ec + 0x39e) == '\0';
    resident_view_flag_80035740(*(char *)((int)puGp000002ec + 0x39e) == '\0');
  }
  if ((puGp000002ec[0x4b] & 0x40) != 0) {
    *(short *)puVar4 = 0;
  }
  if ((puGp000002ec[0x4b] & 0x10) == 0) {
    return;
  }
  sVar1 = *(short *)puVar4;
  if (sVar1 == 3) {
    *puGp000002ec = *puGp000002ec | 0x8000000;
    uVar2 = *puGp000002e0;
    uVar3 = 0x40000000;
  }
  else {
    if (sVar1 < 4) {
      if (sVar1 != 0) {
        return;
      }
      *puGp000002ec = *puGp000002ec | 0x8000000;
      return;
    }
    if (sVar1 != 4) {
      return;
    }
    *puGp000002ec = *puGp000002ec | 0x8000000;
    uVar2 = *puGp000002e0;
    uVar3 = 0x80000000;
  }
  *puGp000002e0 = uVar2 | uVar3;
  return;
}



/* 8003471c */
/* unresolved. Purpose unresolved */


void resident_entry_8003471c(uint *param_1)

{
  short sVar1;
  uint uVar2;
  uint uVar3;
  uint *puVar4;
  
  *param_1 = *param_1 | 0x40;
  puVar4 = param_1 + 0xa7;
  if ((puGp000002ec[0x4c] & 1) != 0) {
    *(short *)(param_1 + 0xa7) = *(short *)(param_1 + 0xa7) + -1;
  }
  if ((puGp000002ec[0x4c] & 2) != 0) {
    *(short *)(param_1 + 0xa7) = *(short *)(param_1 + 0xa7) + 1;
  }
  sVar1 = *(short *)(param_1 + 0xa7);
  if (sVar1 < 0) {
    *(undefined2 *)(param_1 + 0xa7) = 4;
    sVar1 = *(short *)(param_1 + 0xa7);
  }
  if (4 < sVar1) {
    *(undefined2 *)(param_1 + 0xa7) = 0;
  }
  if ((*(short *)(param_1 + 0xa7) == 1) && ((puGp000002ec[0x4c] & 0xc) != 0)) {
    *(bool *)((int)puGp000002ec + 0x39d) = *(char *)((int)puGp000002ec + 0x39d) == '\0';
  }
  if ((*(short *)puVar4 == 2) && ((puGp000002ec[0x4c] & 0xc) != 0)) {
    *(bool *)((int)puGp000002ec + 0x39e) = *(char *)((int)puGp000002ec + 0x39e) == '\0';
    resident_view_flag_80035740(*(char *)((int)puGp000002ec + 0x39e) == '\0');
  }
  if ((puGp000002ec[0x4b] & 0x40) != 0) {
    *(short *)puVar4 = 0;
  }
  if ((puGp000002ec[0x4b] & 0x10) == 0) {
    return;
  }
  sVar1 = *(short *)puVar4;
  if (sVar1 == 3) {
    *puGp000002ec = *puGp000002ec | 0x8000000;
    uVar2 = *puGp000002e0;
    uVar3 = 0x40000000;
  }
  else {
    if (sVar1 < 4) {
      if (sVar1 != 0) {
        return;
      }
      *puGp000002ec = *puGp000002ec | 0x8000000;
      return;
    }
    if (sVar1 != 4) {
      return;
    }
    *puGp000002ec = *puGp000002ec | 0x8000000;
    uVar2 = *puGp000002e0;
    uVar3 = 0x80000000;
  }
  *puGp000002e0 = uVar2 | uVar3;
  return;
}



/* 80034930 */
/* upstream candidate. Purpose unresolved */


void resident_pause_draw_80034930(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined *puVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  short *psVar9;
  undefined auStack_28 [4];
  undefined auStack_24 [4];
  undefined local_20 [4];
  undefined4 uStack_1c;
  
  puVar5 = auStack_28 + 3;
  uVar1 = (uint)puVar5 & 3;
  *(uint *)(puVar5 + -uVar1) =
       *(uint *)(puVar5 + -uVar1) & -1 << (uVar1 + 1) * 8 | DAT_800bcbc0 >> (3 - uVar1) * 8;
  auStack_28 = (undefined  [4])DAT_800bcbc0;
  puVar5 = auStack_24 + 3;
  uVar1 = (uint)puVar5 & 3;
  *(uint *)(puVar5 + -uVar1) =
       *(uint *)(puVar5 + -uVar1) & -1 << (uVar1 + 1) * 8 | DAT_800bcbc4 >> (3 - uVar1) * 8;
  auStack_24 = (undefined  [4])DAT_800bcbc4;
  puVar5 = local_20 + 3;
  uVar1 = (uint)puVar5 & 3;
  *(uint *)(puVar5 + -uVar1) =
       *(uint *)(puVar5 + -uVar1) & -1 << (uVar1 + 1) * 8 | DAT_800bcbc8 >> (3 - uVar1) * 8;
  local_20 = (undefined  [4])DAT_800bcbc8;
  uVar3 = (uint)local_20;
  uVar1 = (int)&uStack_1c + 3U & 3;
  puVar2 = (uint *)(((int)&uStack_1c + 3U) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | DAT_800bcbcc >> (3 - uVar1) * 8;
  uStack_1c = DAT_800bcbcc;
  psVar9 = (short *)(iGp000002e0 + 0x29c);
  local_20._0_2_ = (undefined2)DAT_800bcbc8;
  local_20._2_2_ = (undefined2)(DAT_800bcbc8 >> 0x10);
  local_20 = (undefined  [4])uVar3;
  if (*(short *)(iGp000002e0 + 0x29c) == 0) {
    iVar7 = (int)(short)local_20._0_2_;
    iVar6 = (int)(short)local_20._2_2_;
    uVar4 = resident_pause_text_80034360(iVar7 + 6,iVar6 + DAT_800b0ae0 + 5,param_1,param_2,&DAT_800b0a60,0x60);
    uVar8 = 0x35;
  }
  else {
    iVar7 = (int)(short)local_20._0_2_;
    iVar6 = (int)(short)local_20._2_2_;
    uVar4 = resident_pause_text_80034360(iVar7 + 6,iVar6 + DAT_800b0ae0 + 5,param_1,param_2,&DAT_800b0a60,0x40);
    uVar8 = 0x55;
  }
  uVar4 = resident_pause_mode_800346c0(param_1,uVar4,uVar8);
  if (*psVar9 == 1) {
    uVar4 = resident_pause_text_80034360((short)local_20._0_2_ + 6,(int)(short)local_20._2_2_ + DAT_800b0ae4 + 5,
                         param_1,uVar4,&DAT_800b0a98,0x60);
    uVar4 = resident_pause_text_80034360((short)local_20._0_2_ + 0x33,(int)(short)local_20._2_2_ + DAT_800b0ae4 + 5,
                         param_1,uVar4,&DAT_800b0a90,0x60);
    uVar4 = resident_pause_text_80034360((short)local_20._0_2_ + 0x71,(int)(short)local_20._2_2_ + DAT_800b0ae4 + 5,
                         param_1,uVar4,&DAT_800b0a70 + (uint)*(byte *)(iGp000002ec + 0x39d) * 8,0x60
                        );
    uVar8 = 0x35;
  }
  else {
    uVar4 = resident_pause_text_80034360((short)local_20._0_2_ + 6,(int)(short)local_20._2_2_ + DAT_800b0ae4 + 5,
                         param_1,uVar4,&DAT_800b0a98,0x40);
    uVar4 = resident_pause_text_80034360((short)local_20._0_2_ + 0x33,(int)(short)local_20._2_2_ + DAT_800b0ae4 + 5,
                         param_1,uVar4,&DAT_800b0a90,0x40);
    uVar4 = resident_pause_text_80034360((short)local_20._0_2_ + 0x71,(int)(short)local_20._2_2_ + DAT_800b0ae4 + 5,
                         param_1,uVar4,&DAT_800b0a70 + (uint)*(byte *)(iGp000002ec + 0x39d) * 8,0x40
                        );
    uVar8 = 0x55;
  }
  uVar4 = resident_pause_mode_800346c0(param_1,uVar4,uVar8);
  if (*psVar9 == 2) {
    uVar4 = resident_pause_text_80034360((short)local_20._0_2_ + 6,(int)(short)local_20._2_2_ + DAT_800b0ae8 + 5,
                         param_1,uVar4,&DAT_800b0a68,0x60);
    if (*(char *)(iGp000002ec + 0x39e) == '\0') {
      puVar5 = &DAT_800b0a78;
    }
    else {
      puVar5 = &DAT_800b0a70;
    }
    uVar4 = resident_pause_text_80034360((short)local_20._0_2_ + 0x72,(int)(short)local_20._2_2_ + DAT_800b0ae8 + 5,
                         param_1,uVar4,puVar5,0x60);
    uVar8 = 0x35;
  }
  else {
    uVar4 = resident_pause_text_80034360((short)local_20._0_2_ + 6,(int)(short)local_20._2_2_ + DAT_800b0ae8 + 5,
                         param_1,uVar4,&DAT_800b0a68,0x40);
    if (*(char *)(iGp000002ec + 0x39e) == '\0') {
      puVar5 = &DAT_800b0a78;
    }
    else {
      puVar5 = &DAT_800b0a70;
    }
    uVar4 = resident_pause_text_80034360((short)local_20._0_2_ + 0x72,(int)(short)local_20._2_2_ + DAT_800b0ae8 + 5,
                         param_1,uVar4,puVar5,0x40);
    uVar8 = 0x55;
  }
  uVar4 = resident_pause_mode_800346c0(param_1,uVar4,uVar8);
  if (*psVar9 == 3) {
    uVar4 = resident_pause_text_80034360((short)local_20._0_2_ + 6,(int)(short)local_20._2_2_ + DAT_800b0aec + 5,
                         param_1,uVar4,&DAT_800b0aa0,0x60);
    uVar4 = resident_pause_text_80034360((short)local_20._0_2_ + 0x19,(int)(short)local_20._2_2_ + DAT_800b0aec + 5,
                         param_1,uVar4,&DAT_800b0aa8,0x60);
    uVar4 = resident_pause_text_80034360((short)local_20._0_2_ + 0x50,(int)(short)local_20._2_2_ + DAT_800b0aec + 5,
                         param_1,uVar4,&DAT_800b0a88,0x60);
    uVar8 = 0x35;
  }
  else {
    uVar4 = resident_pause_text_80034360((short)local_20._0_2_ + 6,(int)(short)local_20._2_2_ + DAT_800b0aec + 5,
                         param_1,uVar4,&DAT_800b0aa0,0x40);
    uVar4 = resident_pause_text_80034360((short)local_20._0_2_ + 0x19,(int)(short)local_20._2_2_ + DAT_800b0aec + 5,
                         param_1,uVar4,&DAT_800b0aa8,0x40);
    uVar4 = resident_pause_text_80034360((short)local_20._0_2_ + 0x50,(int)(short)local_20._2_2_ + DAT_800b0aec + 5,
                         param_1,uVar4,&DAT_800b0a88,0x40);
    uVar8 = 0x55;
  }
  uVar4 = resident_pause_mode_800346c0(param_1,uVar4,uVar8);
  if (*psVar9 == 4) {
    uVar4 = resident_pause_text_80034360((short)local_20._0_2_ + 6,(int)(short)local_20._2_2_ + DAT_800b0af0 + 5,
                         param_1,uVar4,&DAT_800b0a80,0x60);
    uVar4 = resident_pause_text_80034360((short)local_20._0_2_ + 0x50,(int)(short)local_20._2_2_ + DAT_800b0af0 + 5,
                         param_1,uVar4,&DAT_800b0a88,0x60);
    uVar8 = 0x35;
  }
  else {
    uVar4 = resident_pause_text_80034360((short)local_20._0_2_ + 6,(int)(short)local_20._2_2_ + DAT_800b0af0 + 5,
                         param_1,uVar4,&DAT_800b0a80,0x40);
    uVar4 = resident_pause_text_80034360((short)local_20._0_2_ + 0x50,(int)(short)local_20._2_2_ + DAT_800b0af0 + 5,
                         param_1,uVar4,&DAT_800b0a88,0x40);
    uVar8 = 0x55;
  }
  uVar4 = resident_pause_mode_800346c0(param_1,uVar4,uVar8);
  local_20 = (undefined  [4])
             CONCAT22(local_20._2_2_ + *(short *)(&DAT_800b0ae0 + *psVar9),local_20._0_2_);
  uVar4 = resident_pause_box_800343c8(param_1,uVar4,local_20,1);
  uVar4 = resident_pause_mode_800346c0(param_1,uVar4,0x55);
  uVar4 = resident_pause_box_800343c8(param_1,uVar4,auStack_28,2);
  uVar4 = resident_pause_text_80034360(0x7d,0x4a,param_1,uVar4,&DAT_800b0a58,0xc0);
  resident_pause_mode_800346c0(param_1,uVar4,0x15);
  return;
}



/* 80035044 */
/* upstream candidate. Purpose unresolved */


void resident_continue_menu_input_80035044(void)

{
  short sVar1;
  uint uVar2;
  uint uVar3;
  
  *puGp000002e0 = *puGp000002e0 | 0x40;
  if ((*(uint *)(iGp000002ec + 0x130) & 1) != 0) {
    *(short *)((int)puGp000002e0 + 0x29e) = *(short *)((int)puGp000002e0 + 0x29e) + -1;
  }
  if ((*(uint *)(iGp000002ec + 0x130) & 2) != 0) {
    *(short *)((int)puGp000002e0 + 0x29e) = *(short *)((int)puGp000002e0 + 0x29e) + 1;
  }
  sVar1 = *(short *)((int)puGp000002e0 + 0x29e);
  if (sVar1 < 0) {
    *(undefined2 *)((int)puGp000002e0 + 0x29e) = 1;
    sVar1 = *(short *)((int)puGp000002e0 + 0x29e);
  }
  if (1 < sVar1) {
    *(undefined2 *)((int)puGp000002e0 + 0x29e) = 0;
  }
  if ((*(uint *)(iGp000002ec + 300) & 0x10) != 0) {
    if (*(short *)((int)puGp000002e0 + 0x29e) == 0) {
      uVar2 = *puGp000002e0;
      uVar3 = 0x40000000;
    }
    else {
      uVar3 = 0x80000000;
      if (*(short *)((int)puGp000002e0 + 0x29e) != 1) {
        return;
      }
      uVar2 = *puGp000002e0;
    }
    *puGp000002e0 = uVar2 | uVar3;
  }
  return;
}



/* 8003514c */
/* upstream candidate. Purpose unresolved */


void resident_retry_prompt_input_8003514c(void)

{
  uint uVar1;
  
  uVar1 = *puGp000002e0;
  *puGp000002e0 = uVar1 | 0x40;
  if ((*(uint *)(iGp000002ec + 300) & 0x40) != 0) {
    *puGp000002e0 = uVar1 | 0x60;
  }
  return;
}



/* 80035184 */
/* upstream candidate. Purpose unresolved */


void resident_continue_menu_draw_80035184(undefined4 param_1,undefined4 param_2)

{
  undefined *puVar1;
  uint uVar2;
  uint *puVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  undefined auStack_20 [4];
  undefined auStack_1c [4];
  undefined local_18 [4];
  undefined4 uStack_14;
  
  iVar5 = iGp000002e0;
  puVar1 = auStack_20 + 3;
  uVar2 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar2) =
       *(uint *)(puVar1 + -uVar2) & -1 << (uVar2 + 1) * 8 | DAT_800bcbd0 >> (3 - uVar2) * 8;
  auStack_20 = (undefined  [4])DAT_800bcbd0;
  puVar1 = auStack_1c + 3;
  uVar2 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar2) =
       *(uint *)(puVar1 + -uVar2) & -1 << (uVar2 + 1) * 8 | DAT_800bcbd4 >> (3 - uVar2) * 8;
  auStack_1c = (undefined  [4])DAT_800bcbd4;
  puVar1 = local_18 + 3;
  uVar2 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar2) =
       *(uint *)(puVar1 + -uVar2) & -1 << (uVar2 + 1) * 8 | DAT_800bcbd8 >> (3 - uVar2) * 8;
  local_18 = (undefined  [4])DAT_800bcbd8;
  uVar4 = (uint)local_18;
  uVar2 = (int)&uStack_14 + 3U & 3;
  puVar3 = (uint *)(((int)&uStack_14 + 3U) - uVar2);
  *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 | DAT_800bcbdc >> (3 - uVar2) * 8;
  uStack_14 = DAT_800bcbdc;
  local_18._0_2_ = (undefined2)DAT_800bcbd8;
  local_18._2_2_ = (undefined2)(DAT_800bcbd8 >> 0x10);
  local_18 = (undefined  [4])uVar4;
  if (*(short *)(iGp000002e0 + 0x29e) == 0) {
    iVar8 = (int)(short)local_18._0_2_;
    iVar7 = (int)(short)local_18._2_2_;
    uVar6 = resident_pause_text_80034360(iVar8 + 0x3a,iVar7 + DAT_800b0af4 + 5,param_1,param_2,&DAT_800b0ab8,0x60);
    uVar9 = 0x35;
  }
  else {
    iVar8 = (int)(short)local_18._0_2_;
    iVar7 = (int)(short)local_18._2_2_;
    uVar6 = resident_pause_text_80034360(iVar8 + 0x3a,iVar7 + DAT_800b0af4 + 5,param_1,param_2,&DAT_800b0ab8,0x40);
    uVar9 = 0x55;
  }
  uVar6 = resident_pause_mode_800346c0(param_1,uVar6,uVar9);
  if (*(short *)(iVar5 + 0x29e) == 1) {
    uVar6 = resident_pause_text_80034360((short)local_18._0_2_ + 0x40,(int)(short)local_18._2_2_ + DAT_800b0af8 + 5,
                         param_1,uVar6,&DAT_800b0ac0,0x60);
    uVar9 = 0x35;
  }
  else {
    uVar6 = resident_pause_text_80034360((short)local_18._0_2_ + 0x40,(int)(short)local_18._2_2_ + DAT_800b0af8 + 5,
                         param_1,uVar6,&DAT_800b0ac0,0x40);
    uVar9 = 0x55;
  }
  uVar6 = resident_pause_mode_800346c0(param_1,uVar6,uVar9);
  local_18 = (undefined  [4])
             CONCAT22(local_18._2_2_ + *(short *)(&DAT_800b0af4 + *(short *)(iVar5 + 0x29e)),
                      local_18._0_2_);
  uVar6 = resident_pause_box_800343c8(param_1,uVar6,local_18,1);
  uVar6 = resident_pause_mode_800346c0(param_1,uVar6,0x55);
  uVar6 = resident_pause_box_800343c8(param_1,uVar6,auStack_20,2);
  uVar6 = resident_pause_text_80034360(0x7d,0x5a,param_1,uVar6,&DAT_800b0ac8,0xc0);
  resident_pause_mode_800346c0(param_1,uVar6,0x15);
  return;
}



/* 800353e8 */
/* upstream candidate. Purpose unresolved */


void resident_retry_prompt_draw_800353e8(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = (int)((uint)(ushort)(&DAT_800104ac)[(*(uint *)(iGp000002e0 + 0xc) & 0x3f) * 0x100] << 0x10
               ) >> 0x12;
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  resident_text_line_8003563c(param_1,param_2,0x28,0xd4,(iVar1 >> 6) << 8,s_PRESS_START_BUTTON_TO_RETRY_800235f4);
  return;
}



/* 8003545c */
/* upstream candidate. Purpose unresolved */


undefined4 resident_replay_caption_8003545c(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = (((int)((uint)(ushort)(&DAT_800104ac)[(*(uint *)(iGp000002ec + 0x28) & 0x1f) * 0x200] <<
                 0x10) >> 0x13) + 0x800) * 9 >> 8;
  uVar1 = resident_pause_mode_800346c0(param_1,param_2,0x35);
  uVar1 = resident_pause_text_80034360(0x10,0x1c,param_1,uVar1,&DAT_800b0ad0,iVar2);
  uVar1 = resident_pause_text_80034360(0x2d,0x1c,param_1,uVar1,&DAT_800b0ad8,iVar2);
  uVar1 = resident_pause_mode_800346c0(param_1,uVar1,0x35);
  if (0x5a < *(int *)(iGp000002e0 + 0xc)) {
    iVar2 = (*(int *)(iGp000002e0 + 0xc) + -0x5a) * 4;
    if (0x40 < iVar2) {
      iVar2 = 0x40;
    }
    uVar1 = resident_text_line_8003563c(param_1,uVar1,0x30,0xd4,iVar2 << 8,s_PRESS_START_BUTTON_TO_EXIT_80023610);
  }
  return uVar1;
}



/* 80035578 */
/* upstream candidate. Purpose unresolved */


void resident_replay_banner_80035578(uint *param_1,uint *param_2,int param_3)

{
  int iVar1;
  
  if (0x1000 < param_3) {
    param_3 = 0x1000;
  }
  iVar1 = param_3 << 5;
  if (param_3 < 0) {
    param_3 = 0;
    iVar1 = 0;
  }
  iVar1 = (iVar1 - param_3) * 4;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xfff;
  }
  param_2[1] = (iVar1 >> 0xd) << 8 | 0x62000000;
  *(undefined2 *)((int)param_2 + 10) = 0xd8;
  *(undefined2 *)(param_2 + 3) = 0x140;
  *(undefined2 *)(param_2 + 2) = 0;
  *(undefined2 *)((int)param_2 + 0xe) = 2;
  *param_2 = *param_1 | 0x3000000;
  *param_1 = (uint)param_2 & 0xffffff;
  if (param_3 < 0) {
    param_3 = param_3 + 0x3f;
  }
  resident_text_line_8003563c(param_1,param_2 + 4,0xe0,0xd0,(param_3 >> 7) << 8,s_ACECOMBAT3_8002362c);
  return;
}



/* 8003563c */
/* upstream candidate. loop */


void resident_text_line_8003563c(uint *param_1,uint *param_2,short param_3,undefined2 param_4,uint param_5,
                 byte *param_6)

{
  undefined2 *puVar1;
  uint uVar2;
  uint uVar3;
  uint *puVar4;
  
  uVar2 = (uint)*param_6;
  if (uVar2 != 0) {
    puVar1 = (undefined2 *)((int)param_2 + 10);
    puVar4 = param_2;
    do {
      param_6 = param_6 + 1;
      uVar3 = uVar2 - 0x20;
      param_2 = puVar4;
      if (uVar3 != 0) {
        *(uint *)(puVar1 + -3) = param_5 | 0x76000000;
        *(uint *)(puVar1 + 1) =
             (uVar3 & 0xf) * 8 + 0x80 | ((int)uVar3 >> 4) * 0x800 + 0x4700U | 0x7f980000;
        puVar1[-1] = param_3;
        *puVar1 = param_4;
        puVar1 = puVar1 + 8;
        *puVar4 = *param_1 | 0x3000000;
        param_2 = puVar4 + 4;
        *param_1 = (uint)puVar4 & 0xffffff;
        if ((uVar3 == 0x2d) || (uVar3 == 0x37)) {
          param_3 = param_3 + 1;
        }
        if ((uVar3 == 0x3b) || (uVar3 == 0x3d)) {
          param_3 = param_3 + -4;
        }
        if (uVar2 - 0x3a < 2) {
          param_3 = param_3 + -5;
        }
      }
      param_3 = param_3 + 8;
      uVar2 = (uint)*param_6;
      puVar4 = param_2;
    } while (uVar2 != 0);
  }
  resident_pause_mode_800346c0(param_1,param_2,0x36);
  return;
}



/* 80035740 */
/* upstream candidate. Purpose unresolved */


void resident_view_flag_80035740(int param_1)

{
  if (((param_1 != 0) && (*(char *)(iGp000002ec + 0x39e) == '\0')) &&
     ((*(uint *)(puGp000002e0[10] + 0x50) & 0x800) == 0)) {
    *puGp000002e0 = *puGp000002e0 & 0xfffffffe;
    return;
  }
  *puGp000002e0 = *puGp000002e0 | 1;
  return;
}



/* 800357b4 */
/* unresolved. body: *(undefined4 *)(iGp0000006c + 8) = 0; return; */


void resident_entry_800357b4(void)

{
  *(undefined4 *)(iGp0000006c + 8) = 0;
  return;
}



/* 800357c0 */
/* upstream candidate. Purpose unresolved */


int resident_loading_frame_800357c0(void)

{
  ushort uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined uVar4;
  
  iVar2 = resident_cd_current_8002cad0();
  if (iVar2 == *(short *)(&DAT_800b0b08 + *(short *)(iGp000002ec + 0x38c) * 2)) {
    uVar4 = 1;
  }
  else {
    if (iVar2 != u_BCDEFGHIJKLMNOPQRSTUVWXYZ______a_800b0b84[*(short *)(iGp000002ec + 0x38e)])
    goto LAB_80035844;
    uVar4 = 2;
  }
  *(undefined *)(puGp0000006c + 3) = uVar4;
  uVar1 = resident_load_progress_8002ca2c(0);
  puGp0000006c[1] = uVar1;
LAB_80035844:
  if ((short)*puGp0000006c < 1) {
    resident_loading_start_80037070();
  }
  if (*puGp0000006c - 1 < 2) {
    uVar3 = resident_loading_clear_800362a0(*(undefined4 *)(iGp000002ec + 0xc),*(undefined4 *)(iGp000002ec + 0x14),0);
    *(undefined4 *)(iGp000002ec + 0x14) = uVar3;
  }
  if (2 < (short)*puGp0000006c) {
    resident_loading_draw_80037108();
  }
  *puGp0000006c = *puGp0000006c + 1;
  return (uint)(*(int *)(puGp0000006c + 4) == 0) << 0x1a;
}



/* 800358f8 */
/* upstream candidate. visible returns 0x4000000 */


undefined4 resident_request_mission_800358f8(void)

{
  short sVar1;
  undefined4 uVar2;
  
  resident_cd_reset_8002c6a8(0,0);
  resident_reverb_off_8002daf4();
  if (*(char *)(iGp000002ec + 0x3a5) != '\0') {
    resident_demo_next_mission_80036130();
  }
  *(undefined *)(iGp000002ec + 0x957) = 0;
  sVar1 = *(short *)(iGp000002ec + 0x38c);
  *(undefined2 *)(iGp000002ec + 0x958) = 0;
  *(undefined2 *)(iGp000002ec + 0x3ac) = 0;
  *(int *)(iGp000002dc + 0x60) = (int)*(short *)(&DAT_800b0b08 + sVar1 * 2);
  uVar2 = resident_records_size_8002c63c(iGp000002dc + 0x60);
  uVar2 = resident_mem_alloc_80027410(uVar2);
  *(undefined4 *)(puGp0000006c + 4) = 1;
  resident_request_records_8002c82c(iGp000002dc + 0x60,1,uVar2,resident_entry_800357b4);
  puGp000002d4[1] = 0;
  puGp000002d4[5] = 0;
  *puGp000002d4 = *puGp000002d4 | 1;
  *puGp0000006c = 0;
  *(undefined *)(puGp0000006c + 2) = (&DAT_800b0c64)[sVar1];
  if (*(char *)(iGp000002ec + 0x3a5) != '\0') {
    *(undefined *)(puGp0000006c + 2) = 1;
  }
  *(undefined *)(puGp0000006c + 3) = 0;
  puGp0000006c[1] = 0;
  resident_loading_frame_800357c0();
  return 0x4000000;
}



/* 80035a38 */
/* upstream candidate. loop / visible returns 0x4000000 */


undefined4 resident_unpack_mission_80035a38(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  
  iVar1 = iGp000002dc;
  puVar2 = (undefined4 *)resident_ld_relocate_dir_80027338(*(undefined4 *)(iGp000002dc + 0x60));
  resident_snd_load_bank_8002d96c(puVar2[0x10]);
  resident_ld_texture_set_800272f0(puVar2[0xf],puVar2[0x10]);
  resident_entry_800a8194(0);
  resident_ld_texture_set_800272f0(puVar2[0xe],puVar2[0xf]);
  resident_entry_800a8194(0);
  resident_ld_texture_set_800272f0(puVar2[0xd],puVar2[0xe]);
  resident_entry_800a8194(0);
  resident_ld_texture_set_800272f0(puVar2[0xc],puVar2[0xd]);
  resident_entry_800a8194(0);
  resident_ld_texture_set_800272f0(puVar2[0xb],puVar2[0xc]);
  resident_entry_800a8194(0);
  iVar4 = (puVar2[0xb] - (int)puVar2 >> 2) * -4;
  piVar5 = (int *)(iVar4 + -0x7fe04900);
  resident_word_copy_8002759c(piVar5,puVar2);
  iVar6 = ((int)piVar5 - (int)puVar2 >> 2) * 4;
  *piVar5 = *piVar5 + iVar6;
  *(int *)(iVar4 + -0x7fe048f8) = *(int *)(iVar4 + -0x7fe048f8) + iVar6;
  *(int *)(iVar4 + -0x7fe048fc) = *(int *)(iVar4 + -0x7fe048fc) + iVar6;
  *(int *)(iVar4 + -0x7fe048f0) = *(int *)(iVar4 + -0x7fe048f0) + iVar6;
  *(int *)(iVar4 + -0x7fe048f4) = *(int *)(iVar4 + -0x7fe048f4) + iVar6;
  *(int *)(iVar4 + -0x7fe048e8) = *(int *)(iVar4 + -0x7fe048e8) + iVar6;
  *(int *)(iVar4 + -0x7fe048ec) = *(int *)(iVar4 + -0x7fe048ec) + iVar6;
  *(int *)(iVar4 + -0x7fe048e0) = *(int *)(iVar4 + -0x7fe048e0) + iVar6;
  *(int *)(iVar4 + -0x7fe048e4) = *(int *)(iVar4 + -0x7fe048e4) + iVar6;
  *(int *)(iVar4 + -0x7fe048d8) = *(int *)(iVar4 + -0x7fe048d8) + iVar6;
  *(int *)(iVar4 + -0x7fe048dc) = *(int *)(iVar4 + -0x7fe048dc) + iVar6;
  *puVar2 = puVar2 + 0x11;
  uVar3 = resident_ulz_decode_800afd08(*piVar5);
  puVar2[1] = uVar3;
  uVar3 = resident_ulz_decode_800afd08(*(undefined4 *)(iVar4 + -0x7fe048fc));
  puVar2[2] = uVar3;
  uVar3 = resident_ulz_decode_800afd08(*(undefined4 *)(iVar4 + -0x7fe048f8));
  puVar2[3] = uVar3;
  uVar3 = resident_ulz_decode_800afd08(*(undefined4 *)(iVar4 + -0x7fe048f4));
  puVar2[4] = uVar3;
  uVar3 = resident_ulz_decode_800afd08(*(undefined4 *)(iVar4 + -0x7fe048f0));
  puVar2[5] = uVar3;
  uVar3 = resident_ulz_decode_800afd08(*(undefined4 *)(iVar4 + -0x7fe048ec));
  puVar2[6] = uVar3;
  uVar3 = resident_ulz_decode_800afd08(*(undefined4 *)(iVar4 + -0x7fe048e8));
  puVar2[7] = uVar3;
  uVar3 = resident_ulz_decode_800afd08(*(undefined4 *)(iVar4 + -0x7fe048e4));
  puVar2[8] = uVar3;
  uVar3 = resident_ulz_decode_800afd08(*(undefined4 *)(iVar4 + -0x7fe048e0));
  puVar2[9] = uVar3;
  uVar3 = resident_ulz_decode_800afd08(*(undefined4 *)(iVar4 + -0x7fe048dc));
  puVar2[10] = uVar3;
  iVar6 = 1;
  uVar3 = resident_ulz_decode_800afd08(*(undefined4 *)(iVar4 + -0x7fe048d8));
  puVar2[0xb] = uVar3;
  *(undefined4 *)(iVar1 + 0x18) = *puVar2;
  *(undefined4 *)(iGp000002ec + 0x103c) = *(undefined4 *)puVar2[3];
  *(undefined4 *)(iGp000002ec + 0x1044) = *(undefined4 *)puVar2[5];
  *(undefined4 *)(iVar1 + 0x1c) = puVar2[1];
  *(undefined4 *)(iVar1 + 0x38) = puVar2[8];
  *(undefined4 *)(iVar1 + 0x30) = puVar2[6];
  *(undefined4 *)(iVar1 + 0x34) = puVar2[7];
  iVar4 = resident_ld_relocate_dir_80027338(puVar2[2]);
  *(int *)(iVar1 + 0x20) = iVar4 + -4;
  uVar3 = resident_ld_relocate_dir_80027338(puVar2[3]);
  *(undefined4 *)(iVar1 + 0x24) = uVar3;
  uVar3 = resident_ld_relocate_dir_80027338(puVar2[4]);
  *(undefined4 *)(iVar1 + 0x28) = uVar3;
  uVar3 = resident_ld_relocate_dir_80027338(puVar2[5]);
  *(undefined4 *)(iVar1 + 0x2c) = uVar3;
  uVar3 = resident_ld_relocate_dir_80027338(puVar2[9]);
  *(undefined4 *)(iVar1 + 0x3c) = uVar3;
  uVar3 = resident_ld_relocate_dir_80027338(puVar2[10]);
  *(undefined4 *)(iVar1 + 0x40) = uVar3;
  if (0 < *(int *)puVar2[2]) {
    do {
      iVar4 = *(int *)(iVar6 * 4 + *(int *)(iVar1 + 0x20));
      resident_ld_relocate_words_80027380(iVar4,iVar4 + 4);
      iVar6 = iVar6 + 1;
    } while (iVar6 <= *(int *)puVar2[2]);
  }
  iVar4 = 0;
  if (0 < *(int *)puVar2[3]) {
    do {
      iVar6 = *(int *)(iVar4 * 4 + *(int *)(iVar1 + 0x24));
      resident_ld_relocate_words_80027380(iVar6,iVar6 + 4,6);
      iVar4 = iVar4 + 1;
    } while (iVar4 < *(int *)puVar2[3]);
  }
  iVar4 = 0;
  if (0 < *(int *)puVar2[4]) {
    do {
      iVar6 = *(int *)(iVar4 * 4 + *(int *)(iVar1 + 0x28));
      resident_ld_relocate_words_80027380(iVar6,iVar6 + 4,6);
      iVar4 = iVar4 + 1;
    } while (iVar4 < *(int *)puVar2[4]);
  }
  iVar4 = 0;
  if (0 < *(int *)puVar2[5]) {
    do {
      iVar6 = *(int *)(iVar4 * 4 + *(int *)(iVar1 + 0x2c));
      resident_ld_relocate_words_80027380(iVar6,iVar6 + 4);
      iVar4 = iVar4 + 1;
    } while (iVar4 < *(int *)puVar2[5]);
  }
  iVar4 = 0;
  if (0 < *(int *)puVar2[4]) {
    iVar6 = 0;
    do {
      *(undefined4 *)(iVar6 + *(int *)(iVar1 + 0x24) + 0x180) =
           *(undefined4 *)(iVar6 + *(int *)(iVar1 + 0x28));
      iVar4 = iVar4 + 1;
      iVar6 = iVar4 * 4;
    } while (iVar4 < *(int *)puVar2[4]);
  }
  iVar4 = *(int *)(iVar1 + 0x18);
  resident_palette_fades_8005ebb8(iVar4 + 8,iVar4 + 0x78,*(undefined4 *)(iVar4 + 0x74));
  resident_heap_set_80027538(puVar2[0xb]);
  resident_loading_frame_800357c0();
  return 0x4000000;
}



/* 80035f18 */
/* upstream candidate. visible returns 0x4000000 */


undefined4 resident_request_briefing_80035f18(void)

{
  undefined4 uVar1;
  
  *(int *)(iGp000002dc + 0x60) =
       (int)u_BCDEFGHIJKLMNOPQRSTUVWXYZ______a_800b0b84[*(short *)(iGp000002ec + 0x38e)];
  uVar1 = resident_records_size_8002c63c(iGp000002dc + 0x60);
  uVar1 = resident_mem_alloc_80027410(uVar1);
  *(undefined4 *)(iGp0000006c + 8) = 1;
  resident_request_records_8002c82c(iGp000002dc + 0x60,1,uVar1,resident_entry_800357b4);
  resident_loading_frame_800357c0();
  return 0x4000000;
}



/* 80035f98 */
/* upstream candidate. loop / visible returns 0x4000000 */


undefined4 resident_unpack_briefing_80035f98(void)

{
  int iVar1;
  int **ppiVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  
  iVar1 = iGp000002dc;
  ppiVar2 = (int **)resident_ld_relocate_dir_80027338(*(undefined4 *)(iGp000002dc + 0x60));
  resident_snd_load_bank_8002d96c(ppiVar2[3]);
  resident_ld_texture_set_800272f0(ppiVar2[2],ppiVar2[3]);
  resident_entry_800a8194(0);
  iVar4 = ((int)ppiVar2[2] - (int)ppiVar2 >> 2) * -4;
  piVar6 = (int *)(iVar4 + -0x7fe04900);
  resident_word_copy_8002759c(piVar6,ppiVar2);
  iVar5 = ((int)piVar6 - (int)ppiVar2 >> 2) * 4;
  *piVar6 = *piVar6 + iVar5;
  *(int *)(iVar4 + -0x7fe048fc) = *(int *)(iVar4 + -0x7fe048fc) + iVar5;
  *ppiVar2 = (int *)(ppiVar2 + 4);
  iVar5 = 0;
  piVar6 = (int *)resident_ulz_decode_800afd08(*piVar6);
  ppiVar2[1] = piVar6;
  piVar6 = (int *)resident_ulz_decode_800afd08(*(undefined4 *)(iVar4 + -0x7fe048fc));
  ppiVar2[2] = piVar6;
  uVar3 = resident_ld_relocate_dir_80027338(*ppiVar2);
  *(undefined4 *)(iVar1 + 8) = uVar3;
  if (0 < **ppiVar2) {
    do {
      iVar4 = *(int *)(iVar5 * 4 + *(int *)(iVar1 + 8));
      resident_ld_relocate_words_80027380(iVar4,iVar4 + 4,6);
      iVar5 = iVar5 + 1;
    } while (iVar5 < **ppiVar2);
  }
  *(int *)(iGp000002ec + 0x1040) = **ppiVar2;
  *(int **)(iVar1 + 0xc) = ppiVar2[1];
  resident_heap_set_80027538(ppiVar2[2]);
  uVar3 = resident_mem_peek_80027478(0);
  *(undefined4 *)(iGp000002dc + 0x5c) = uVar3;
  resident_loading_frame_800357c0();
  puGp000002d4[1] = 0;
  puGp000002d4[5] = 0;
  *puGp000002d4 = *puGp000002d4 | 5;
  return 0x4000000;
}



/* 80036130 */
/* upstream candidate. Purpose unresolved */


void resident_demo_next_mission_80036130(void)

{
  int iVar1;
  
  *(char *)(iGp000002ec + 0x3a6) = *(char *)(iGp000002ec + 0x3a6) + '\x01';
  *(byte *)(iGp000002ec + 0x3a6) = *(byte *)(iGp000002ec + 0x3a6) % 0x25;
  iVar1 = (uint)*(byte *)(iGp000002ec + 0x3a6) * 4;
  *(ushort *)(iGp000002ec + 0x38c) = (ushort)(byte)(&DAT_800b0bd2)[iVar1];
  *(ushort *)(iGp000002ec + 0x38e) = (ushort)(byte)(&DAT_800b0bd3)[iVar1];
  return;
}



/* 800361bc */
/* upstream candidate. visible returns 0x4000000 */


undefined4 resident_demo_request_replay_800361bc(void)

{
  undefined4 uVar1;
  
  *(int *)(iGp000002dc + 0x60) =
       (int)*(short *)(&DAT_800b0bd0 + (uint)*(byte *)(iGp000002ec + 0x3a6) * 4);
  uVar1 = resident_records_size_8002c63c(iGp000002dc + 0x60,1);
  uVar1 = resident_mem_alloc_80027410(uVar1);
  *(undefined4 *)(iGp0000006c + 8) = 1;
  resident_request_records_8002c82c(iGp000002dc + 0x60,1,uVar1,resident_entry_800357b4);
  resident_loading_frame_800357c0();
  return 0x4000000;
}



/* 8003623c */
/* upstream candidate. Purpose unresolved */


void resident_demo_start_replay_8003623c(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  resident_loading_frame_800357c0();
  puVar1 = (undefined4 *)resident_ld_relocate_dir_80027338(*(undefined4 *)(iGp000002dc + 0x60));
  uVar2 = resident_ld_relocate_dir_80027338(*puVar1);
  resident_recorder_attach_8007dbc4(uVar2);
  *(undefined4 *)(iGp000002e0 + 4) = 0x80;
  *(undefined4 *)(iGp000002e0 + 8) = 0;
  resident_phase_change_80032080(0,0);
  return;
}



/* 800362a0 */
/* upstream candidate. Purpose unresolved */


uint * resident_loading_clear_800362a0(uint *param_1,uint *param_2,uint param_3)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  
  *param_2 = (uint)(param_2 + 3) & 0xffffff | 0x2000000;
  param_2[1] = 0xe6000001;
  param_2[2] = 0;
  if ((int)param_3 < 0) {
    param_3 = -param_3;
    uVar3 = 0xe1000240;
  }
  else {
    uVar3 = 0xe1000220;
  }
  param_2[3] = (uint)(param_2 + 5) & 0xffffff | 0x1000000;
  param_2[4] = uVar3;
  param_2[5] = 0x3000000;
  param_2[6] = param_3 | param_3 << 8 | param_3 << 0x10 | 0x62000000;
  *(undefined2 *)(param_2 + 8) = 0x140;
  *(undefined2 *)((int)param_2 + 0x22) = 0xf0;
  param_2[9] = 0x2000000;
  *(undefined2 *)(param_2 + 7) = 0;
  *(undefined2 *)((int)param_2 + 0x1e) = 0;
  param_2[10] = 0xe6000000;
  param_2[0xb] = 0;
                    /* Probable PsyQ macro: addPrim(). */
  uVar4 = param_2[9] & 0xff000000 | *param_1 & 0xffffff;
  param_2[9] = uVar4;
  *param_1 = *param_1 & 0xff000000 | (uint)(param_2 + 9) & 0xffffff;
  uVar3 = (int)param_1 + 2U & 3;
  uVar1 = (int)param_2 + 0x16U & 3;
  puVar2 = (uint *)(((int)param_2 + 0x16U) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 |
            (*(int *)(((int)param_1 + 2U) - uVar3) << (3 - uVar3) * 8 |
            uVar4 & 0xffffffffU >> (uVar3 + 1) * 8) >> (3 - uVar1) * 8;
  uVar3 = (int)param_1 + 2U & 3;
  puVar2 = (uint *)(((int)param_1 + 2U) - uVar3);
  *puVar2 = *puVar2 & -1 << (uVar3 + 1) * 8 | (uint)((int)param_2 << 8) >> (3 - uVar3) * 8;
  return param_2 + 0xc;
}



/* 800363b0 */
/* upstream candidate. Purpose unresolved */


uint * resident_vram_copy_packet_800363b0(uint *param_1,uint *param_2,uint param_3,int param_4,ushort param_5,int param_6,
                   ushort param_7,int param_8)

{
  *param_2 = 0x5000000;
  param_2[1] = 0x1000000;
  param_2[3] = param_3 & 0xffff | param_4 << 0x10;
  param_2[2] = 0x80000000;
  param_2[4] = (uint)param_5 | param_6 << 0x10;
  param_2[5] = (uint)param_7 | param_8 << 0x10;
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *param_1 & 0xffffff;
  *param_1 = *param_1 & 0xff000000 | (uint)param_2 & 0xffffff;
  return param_2 + 6;
}



/* 80036440 */
/* upstream candidate. Purpose unresolved */


void resident_loading_copy_80036440(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  *puGp000002d4 = *puGp000002d4 | 4;
  if (*(int *)(iGp000002ec + 4) == 0) {
    uVar1 = 0;
    uVar2 = 0x100;
  }
  else {
    uVar1 = 0x100;
    uVar2 = 0;
  }
  resident_vram_copy_packet_800363b0(param_1,param_2,0,uVar1,0,uVar2,0x140,0xf0);
  return;
}



/* 800364c4 */
/* upstream candidate. invokes gte_SetRotMatrix, gte_ldH, gte_ldTRX, gte_ldTRY, gte_ldTRZ, rcos */


void resident_loading_stars_800364c4(undefined4 param_1,undefined4 param_2)

{
  ushort uVar1;
  ushort uVar2;
  int iVar3;
  uint uVar4;
  undefined2 *puVar5;
  uint uVar6;
  undefined *puVar7;
  undefined auStack_58 [16];
  ushort local_48;
  ushort local_46;
  ushort local_44;
  MATRIX MStack_40;
  
  puVar7 = auStack_58;
  puVar5 = &DAT_800104ac;
  uVar6 = *(uint *)(iGp000002ec + 0x20);
  local_48 = (&DAT_800104ac)[(uVar6 & 0x1fff) * 2];
  uVar4 = (uint)local_48;
  local_46 = local_48;
  local_44 = local_48;
  resident_rot_matrix_yxz_80030778(&local_48,&MStack_40);
  gte_SetRotMatrix(&MStack_40);
  uVar1 = puVar5[(uVar6 & 0x7ff) * 8];
  uVar2 = puVar5[uVar6 << 4 & 0x3fff];
  *(short *)(puVar7 + 0x12) = (short)uVar4 >> 1;
  *(short *)(puVar7 + 0x10) = (short)uVar1 >> 1;
  *(short *)(puVar7 + 0x14) = (short)uVar2 >> 1;
  gte_ldTRX((int)((uint)uVar1 << 0x10) >> 0x11);
  gte_ldTRY((int)(uVar4 << 0x10) >> 0x11);
  gte_ldTRZ((int)((uint)uVar2 << 0x10) >> 0x11);
  iVar3 = rcos(uVar6 << 4);
  gte_ldH((iVar3 >> 6) + 300);
  resident_set_geom_offset_800a7118(0xa0,0x78);
  resident_starfield_80083fe0(param_1,param_2);
  return;
}



/* 800365fc */
/* upstream candidate. Purpose unresolved */


uint * resident_loading_bars_800365fc(uint *param_1,uint *param_2,int param_3,uint param_4,uint param_5)

{
  short sVar1;
  short sVar2;
  int iVar3;
  short sVar4;
  uint uVar5;
  short sVar6;
  
  iVar3 = param_3 * 0xa0;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  param_3 = param_3 * 0x78;
  sVar1 = (short)(iVar3 >> 0xc);
  sVar6 = 0x140 - sVar1;
  if (param_3 < 0) {
    param_3 = param_3 + 0xfff;
  }
  uVar5 = param_4 | 0x38000000;
  *(undefined *)((int)param_2 + 3) = 8;
  sVar2 = (short)(param_3 >> 0xc);
  sVar4 = 0xf0 - sVar2;
                    /* Probable PsyQ macro: setPolyG4() */
  *(undefined *)((int)param_2 + 7) = 0x38;
  param_2[1] = uVar5;
  param_2[3] = param_4;
  param_2[5] = param_5;
  param_2[7] = param_5;
  *(undefined2 *)(param_2 + 2) = 0;
  *(undefined2 *)((int)param_2 + 10) = 0;
  *(undefined2 *)(param_2 + 4) = 0x140;
  *(undefined2 *)((int)param_2 + 0x12) = 0;
  *(short *)(param_2 + 6) = sVar1;
  *(short *)((int)param_2 + 0x1a) = sVar2;
  *(short *)(param_2 + 8) = sVar6;
  *(short *)((int)param_2 + 0x22) = sVar2;
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *param_1 & 0xffffff;
  *param_1 = *param_1 & 0xff000000 | (uint)param_2 & 0xffffff;
  *(undefined *)((int)param_2 + 0x27) = 8;
                    /* Possible PsyQ macro: setPolyG4() */
  *(undefined *)((int)param_2 + 0x2b) = 0x38;
  param_2[10] = uVar5;
  param_2[0xc] = param_4;
  param_2[0xe] = param_5;
  param_2[0x10] = param_5;
  *(undefined2 *)(param_2 + 0xb) = 0x140;
  *(undefined2 *)((int)param_2 + 0x2e) = 0xf0;
  *(undefined2 *)(param_2 + 0xd) = 0;
  *(undefined2 *)((int)param_2 + 0x36) = 0xf0;
  *(short *)(param_2 + 0xf) = sVar6;
  *(short *)((int)param_2 + 0x3e) = sVar4;
  *(short *)(param_2 + 0x11) = sVar1;
  *(short *)((int)param_2 + 0x46) = sVar4;
                    /* Probable PsyQ macro: addPrim(). */
  param_2[9] = param_2[9] & 0xff000000 | *param_1 & 0xffffff;
  *param_1 = *param_1 & 0xff000000 | (uint)(param_2 + 9) & 0xffffff;
  *(undefined *)((int)param_2 + 0x4b) = 8;
                    /* Possible PsyQ macro: setPolyG4() */
  *(undefined *)((int)param_2 + 0x4f) = 0x38;
  param_2[0x13] = uVar5;
  param_2[0x15] = param_4;
  param_2[0x17] = param_5;
  param_2[0x19] = param_5;
  *(undefined2 *)(param_2 + 0x14) = 0;
  *(undefined2 *)((int)param_2 + 0x52) = 0xf0;
  *(undefined2 *)(param_2 + 0x16) = 0;
  *(undefined2 *)((int)param_2 + 0x5a) = 0;
  *(short *)(param_2 + 0x18) = sVar1;
  *(short *)((int)param_2 + 0x62) = sVar4;
  *(short *)(param_2 + 0x1a) = sVar1;
  *(short *)((int)param_2 + 0x6a) = sVar2;
                    /* Probable PsyQ macro: addPrim(). */
  param_2[0x12] = param_2[0x12] & 0xff000000 | *param_1 & 0xffffff;
  *param_1 = *param_1 & 0xff000000 | (uint)(param_2 + 0x12) & 0xffffff;
  *(undefined *)((int)param_2 + 0x6f) = 8;
                    /* Possible PsyQ macro: setPolyG4() */
  *(undefined *)((int)param_2 + 0x73) = 0x38;
  param_2[0x1c] = uVar5;
  param_2[0x1e] = param_4;
  param_2[0x20] = param_5;
  param_2[0x22] = param_5;
  *(undefined2 *)(param_2 + 0x1d) = 0x140;
  *(undefined2 *)((int)param_2 + 0x76) = 0;
  *(undefined2 *)(param_2 + 0x1f) = 0x140;
  *(undefined2 *)((int)param_2 + 0x7e) = 0xf0;
  *(short *)(param_2 + 0x21) = sVar6;
  *(short *)((int)param_2 + 0x86) = sVar2;
  *(short *)(param_2 + 0x23) = sVar6;
  *(short *)((int)param_2 + 0x8e) = sVar4;
                    /* Probable PsyQ macro: addPrim(). */
  param_2[0x1b] = param_2[0x1b] & 0xff000000 | *param_1 & 0xffffff;
  *param_1 = *param_1 & 0xff000000 | (uint)(param_2 + 0x1b) & 0xffffff;
  return param_2 + 0x24;
}



/* 80036824 */
/* upstream candidate. loop / visible returns param_2 */


undefined4 resident_loading_text_80036824(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  char *pcVar5;
  
  if (*psGp0000006c < 0x28) {
    param_2 = resident_text_line_8003563c(param_1,param_2,0xbe,0x12,0x4000,
                           (&PTR_s_LEVEL__EASY_800b0d90)[*(uint *)(iGp000002ec + 0x394) & 3]);
  }
  if (((*(char *)(psGp0000006c + 3) == '\x01') && (0 < psGp0000006c[1])) ||
     (*(char *)(psGp0000006c + 3) == '\x02')) {
    pcVar5 = (&PTR_s_MISSION_CODE_800b0ca0)[*(short *)(iGp000002ec + 0x38c)];
    iVar3 = 0;
    cVar1 = *pcVar5;
    pcVar4 = pcVar5;
    while (cVar1 != '\0') {
      pcVar4 = pcVar4 + 1;
      iVar3 = iVar3 + 1;
      cVar1 = *pcVar4;
    }
    iVar3 = iVar3 * -8 + 0x140 >> 1;
    if (*(char *)(psGp0000006c + 3) == '\x01') {
      iVar2 = (int)psGp0000006c[1];
    }
    else {
      iVar2 = 0x1000 - psGp0000006c[1];
    }
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0x1f;
    }
    iVar2 = (iVar2 >> 5 & 0xffU) << 8;
    param_2 = resident_text_line_8003563c(param_1,param_2,iVar3,0x76,iVar2,pcVar5);
    if ((*(uint *)(iGp000002ec + 0x20) & 0x10) != 0) {
      param_2 = resident_text_line_8003563c(param_1,param_2,iVar3 + -0xc,0x76,iVar2,&DAT_800bcc0c);
    }
  }
  return param_2;
}



/* 80036828 */
/* unresolved. loop / visible returns param_2 */


undefined4 resident_entry_80036828(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  short *in_v0;
  int iVar2;
  int iVar3;
  char *pcVar4;
  char *pcVar5;
  
  if (*in_v0 < 0x28) {
    param_2 = resident_text_line_8003563c(param_1,param_2,0xbe,0x12,0x4000,
                           (&PTR_s_LEVEL__EASY_800b0d90)[*(uint *)(iGp000002ec + 0x394) & 3]);
  }
  if (((*(char *)(iGp0000006c + 6) == '\x01') && (0 < *(short *)(iGp0000006c + 2))) ||
     (*(char *)(iGp0000006c + 6) == '\x02')) {
    pcVar5 = (&PTR_s_MISSION_CODE_800b0ca0)[*(short *)(iGp000002ec + 0x38c)];
    iVar3 = 0;
    cVar1 = *pcVar5;
    pcVar4 = pcVar5;
    while (cVar1 != '\0') {
      pcVar4 = pcVar4 + 1;
      iVar3 = iVar3 + 1;
      cVar1 = *pcVar4;
    }
    iVar3 = iVar3 * -8 + 0x140 >> 1;
    if (*(char *)(iGp0000006c + 6) == '\x01') {
      iVar2 = (int)*(short *)(iGp0000006c + 2);
    }
    else {
      iVar2 = 0x1000 - *(short *)(iGp0000006c + 2);
    }
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0x1f;
    }
    iVar2 = (iVar2 >> 5 & 0xffU) << 8;
    param_2 = resident_text_line_8003563c(param_1,param_2,iVar3,0x76,iVar2,pcVar5);
    if ((*(uint *)(iGp000002ec + 0x20) & 0x10) != 0) {
      param_2 = resident_text_line_8003563c(param_1,param_2,iVar3 + -0xc,0x76,iVar2,&DAT_800bcc0c);
    }
  }
  return param_2;
}



/* 800369c8 */
/* upstream candidate. Purpose unresolved */


void resident_loading_reset_800369c8(void)

{
  *(undefined *)(puGp000002d4 + 4) = 0;
  *puGp000002d4 = *puGp000002d4 | 8;
  *(undefined *)((int)puGp000002d4 + 0x11) = 0xc;
  *(undefined *)((int)puGp000002d4 + 0x12) = 0;
  *(undefined4 *)(iGp0000006c + 0x10) = 0xf8000000;
  *(undefined4 *)(iGp0000006c + 0x14) = 0xa00000;
  *(undefined4 *)(iGp0000006c + 0x1c) = 199;
  *(undefined4 *)(iGp0000006c + 0x20) = 4;
  *(undefined *)(iGp0000006c + 0x28) = 0;
  *(undefined4 *)(iGp0000006c + 0x38) = 0;
  *(undefined4 *)(iGp0000006c + 0xc) = 0;
  *(undefined4 *)(iGp0000006c + 0x18) = 0;
  *(undefined4 *)(iGp0000006c + 0x24) = 0;
  *(undefined4 *)(iGp0000006c + 0x34) = 0x2c3b2;
  *(undefined2 *)(iGp0000006c + 0x32) = 0;
  *(undefined *)(iGp0000006c + 0x29) = 0xff;
  *(undefined *)(iGp0000006c + 0x2a) = 0;
  *(undefined *)(iGp0000006c + 0x2c) = 0;
  *(undefined *)(iGp0000006c + 0x2d) = 0x83;
  *(undefined *)(iGp0000006c + 0x2e) = 0;
  *(undefined2 *)(iGp0000006c + 0x30) = 0;
  return;
}



/* 80036a84 */
/* upstream candidate. Purpose unresolved */


void resident_loading_panel_80036a84(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined uVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  undefined2 local_18;
  undefined2 local_16;
  short local_14;
  short local_12;
  
  if (*(char *)(psGp0000006c + 3) == '\x01') {
    iVar6 = (int)psGp0000006c[1];
  }
  else {
    iVar6 = (uint)(*(char *)(psGp0000006c + 3) == '\x02') << 0xc;
  }
  uVar3 = resident_loading_text_80036824(param_1,param_2);
  iVar4 = iVar6 << 8;
  if (0x1000 < iVar6) {
    iVar6 = 0x1000;
    iVar4 = 0x100000;
  }
  iVar4 = iVar4 - iVar6;
  iVar7 = -iVar6 + 0x1000;
  if (iVar4 < 0) {
    iVar4 = iVar4 + 0xfff;
  }
  iVar1 = iVar6 * 0x83;
  *(char *)((int)psGp0000006c + 0x29) = (char)(iVar4 >> 0xc);
  uVar2 = (undefined)(iVar1 >> 0xc);
  if (iVar1 < 0) {
    uVar2 = (undefined)(iVar1 + 0xfff >> 0xc);
  }
  *(undefined *)((int)psGp0000006c + 0x2d) = uVar2;
  if (*(int *)(psGp0000006c + 0x1c) < 0xa00) {
    *(undefined4 *)(psGp0000006c + 6) = 0;
  }
  if (0x400 < iVar6) {
    *(uint *)(psGp0000006c + 6) = *(uint *)(psGp0000006c + 6) | 0x80;
  }
  if (0x500 < iVar6) {
    *(int *)(psGp0000006c + 10) = iVar7 * 0xa00;
    *(uint *)(psGp0000006c + 6) = *(uint *)(psGp0000006c + 6) | 1;
  }
  if (0x600 < iVar6) {
    *(int *)(psGp0000006c + 8) = iVar7 * -0x8000;
    *(uint *)(psGp0000006c + 6) = *(uint *)(psGp0000006c + 6) | 2;
    if (0 < iVar7 * -0x8000) {
      *(undefined4 *)(psGp0000006c + 8) = 0;
    }
  }
  if (0x700 < iVar6) {
    iVar4 = iVar7 * 0x2c3b2;
    *(uint *)(psGp0000006c + 6) = *(uint *)(psGp0000006c + 6) | 4;
    if (iVar4 < 0) {
      iVar4 = iVar4 + 0xfff;
    }
    *(int *)(psGp0000006c + 0x1a) = iVar4 >> 0xc;
  }
  if (0x800 < iVar6) {
    *(uint *)(psGp0000006c + 6) = *(uint *)(psGp0000006c + 6) | 0x40;
  }
  if (0x900 < iVar6) {
    iVar4 = iVar7 * 199;
    *(int *)(psGp0000006c + 0xc) = iVar6;
    *(uint *)(psGp0000006c + 6) = *(uint *)(psGp0000006c + 6) | 0x18;
    if (iVar4 < 0) {
      iVar4 = iVar4 + 0xfff;
    }
    *(int *)(psGp0000006c + 0xe) = iVar4 >> 0xc;
    iVar4 = iVar7;
    if (iVar7 < 0) {
      iVar4 = -iVar6 + 0x13ff;
    }
    *(int *)(psGp0000006c + 0x10) = iVar4 >> 10;
    *(int *)(psGp0000006c + 0x12) = iVar6 % 5;
    if (*(int *)(psGp0000006c + 0x10) < iVar6 % 5) {
      *(int *)(psGp0000006c + 0x12) = *(int *)(psGp0000006c + 0x10);
    }
  }
  if (*(char *)(iGp000002ec + 0x39e) == '\0') {
    uVar3 = resident_gauges_build_8005e40c(psGp0000006c + 6,param_1,uVar3);
  }
  uVar5 = (iVar6 << 0xc) / 0x300;
  if (0x1000 < (int)uVar5) {
    uVar5 = 0x1000;
  }
  iVar4 = (int)((uint)(ushort)(&DAT_800104ac)[uVar5 & 0x3fff] << 0x10) >> 0x12;
  iVar6 = iVar4 * 0x500;
  if (iVar6 < 0) {
    iVar6 = iVar6 + 0xfff;
  }
  local_14 = (short)(iVar6 >> 0xc);
  if (0x140 < local_14) {
    local_14 = 0x140;
  }
  iVar4 = iVar4 * 0xf0;
  if (iVar4 < 0) {
    iVar4 = iVar4 + 0xfff;
  }
  local_12 = (short)(iVar4 >> 0xc);
  local_16 = (undefined2)(0xf0 - local_12 >> 1);
  local_18 = (undefined2)(0x140 - local_14 >> 1);
  uVar3 = resident_noise_rect_800847a8(param_1,uVar3,&local_18,iVar7 * 2);
  iVar6 = (int)*psGp0000006c << 6;
  if (0x1000 < iVar6) {
    iVar6 = 0x1000;
  }
  uVar5 = (uint)((0x1000 - iVar6) * 0x83) >> 4 & 0xff00;
  resident_loading_bars_800365fc(param_1,uVar3,iVar6,uVar5,(int)uVar5 >> 1 & 0xff00);
  *(int *)(psGp0000006c + 0x1c) = *(int *)(psGp0000006c + 0x1c) + 1;
  return;
}



/* 80036e84 */
/* upstream candidate. loop */


/* WARNING: Removing unreachable block (ram,0x80036eac) */
/* WARNING: Removing unreachable block (ram,0x80036eb0) */
/* WARNING: Removing unreachable block (ram,0x80036efc) */

void resident_loading_zoom_80036e84(undefined4 param_1)

{
  bool bVar1;
  uint *puVar2;
  undefined4 uVar3;
  int iVar4;
  uint *puVar5;
  uint *puVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  undefined2 local_60;
  undefined2 local_5e;
  undefined2 local_5c;
  undefined2 local_5a;
  undefined4 local_58;
  uint local_54 [17];
  
  puVar5 = &DAT_800239a0;
  puVar2 = &local_58;
  do {
    puVar6 = puVar2;
    uVar8 = puVar5[1];
    uVar9 = puVar5[2];
    uVar10 = puVar5[3];
    *puVar6 = *puVar5;
    puVar6[1] = uVar8;
    puVar6[2] = uVar9;
    puVar6[3] = uVar10;
    puVar5 = puVar5 + 4;
    puVar2 = puVar6 + 4;
  } while (puVar5 != (uint *)0x800239e0);
  uVar8 = (int)puVar6 + 0x13U & 3;
  puVar2 = (uint *)(((int)puVar6 + 0x13U) - uVar8);
  *puVar2 = *puVar2 & -1 << (uVar8 + 1) * 8 | uRam800239e0 >> (3 - uVar8) * 8;
  puVar6[4] = uRam800239e0;
  if (*(char *)(iGp0000006c + 6) == '\x01') {
    uVar8 = (uint)*(short *)(iGp0000006c + 2);
    bVar1 = (int)uVar8 < 0x1001;
  }
  else {
    uVar8 = (uint)(*(char *)(iGp0000006c + 6) == '\x02') << 0xc;
    bVar1 = uVar8 < 0x1001;
  }
  if (!bVar1) {
    uVar8 = 0x1000;
  }
  uVar3 = resident_loading_text_80036824(param_1);
  iVar7 = *(int *)(iGp0000006c + 0x38);
  if (iVar7 < 0) {
    iVar7 = 0;
  }
  if (0x10 < iVar7) {
    iVar7 = 0x10;
  }
  iVar4 = *(short *)(local_54 + iVar7 + -1) * 0x140;
  if (iVar4 < 0) {
    iVar4 = iVar4 + 0xfff;
  }
  local_5c = (undefined2)(iVar4 >> 0xc);
  iVar7 = *(short *)((int)local_54 + iVar7 * 4 + -2) * 0xf0;
  if (iVar7 < 0) {
    iVar7 = iVar7 + 0xfff;
  }
  local_60 = (undefined2)(0x140 - (iVar4 >> 0xc) >> 1);
  local_5a = (undefined2)(iVar7 >> 0xc);
  local_5e = (undefined2)(0xf0 - (iVar7 >> 0xc) >> 1);
  resident_noise_rect_800847a8(param_1,uVar3,&local_60,(0x1000 - uVar8) * 2);
  *(int *)(iGp0000006c + 0x38) = *(int *)(iGp0000006c + 0x38) + 1;
  return;
}



/* 80037070 */
/* upstream candidate. Purpose unresolved */


void resident_loading_start_80037070(void)

{
  byte bVar1;
  undefined4 uVar2;
  
  *(undefined *)(iGp0000006c + 5) = 0;
  bVar1 = *(byte *)(iGp0000006c + 4);
  if (bVar1 != 1) {
    if (1 < bVar1) {
      if (bVar1 != 2) {
        return;
      }
      uVar2 = resident_loading_copy_80036440(*(undefined4 *)(iGp000002ec + 0xc),*(undefined4 *)(iGp000002ec + 0x14));
      *(undefined4 *)(iGp000002ec + 0x14) = uVar2;
      return;
    }
    if (bVar1 != 0) {
      return;
    }
  }
  resident_loading_reset_800369c8();
  return;
}



/* 80037074 */
/* unresolved. Purpose unresolved */


void resident_entry_80037074(void)

{
  byte bVar1;
  int in_v0;
  undefined4 uVar2;
  
  *(undefined *)(in_v0 + 5) = 0;
  bVar1 = *(byte *)(iGp0000006c + 4);
  if (bVar1 != 1) {
    if (1 < bVar1) {
      if (bVar1 != 2) {
        return;
      }
      uVar2 = resident_loading_copy_80036440(*(undefined4 *)(iGp000002ec + 0xc),*(undefined4 *)(iGp000002ec + 0x14));
      *(undefined4 *)(iGp000002ec + 0x14) = uVar2;
      return;
    }
    if (bVar1 != 0) {
      return;
    }
  }
  resident_loading_reset_800369c8();
  return;
}



/* 80037108 */
/* upstream candidate. Purpose unresolved */


void resident_loading_draw_80037108(void)

{
  byte bVar1;
  undefined4 uVar2;
  
  bVar1 = *(byte *)(iGp0000006c + 4);
  if (bVar1 == 1) {
    uVar2 = resident_loading_zoom_80036e84(*(undefined4 *)(iGp000002ec + 8),*(undefined4 *)(iGp000002ec + 0x14));
  }
  else if (bVar1 < 2) {
    if (bVar1 != 0) {
      return;
    }
    uVar2 = resident_loading_panel_80036a84(*(undefined4 *)(iGp000002ec + 8),*(undefined4 *)(iGp000002ec + 0x14));
  }
  else {
    if (bVar1 != 2) {
      return;
    }
    uVar2 = resident_loading_stars_800364c4(*(undefined4 *)(iGp000002ec + 8),*(undefined4 *)(iGp000002ec + 0x14));
  }
  *(undefined4 *)(iGp000002ec + 0x14) = uVar2;
  return;
}



/* 8003710c */
/* unresolved. Purpose unresolved */


void resident_entry_8003710c(void)

{
  byte bVar1;
  int in_v0;
  undefined4 uVar2;
  
  bVar1 = *(byte *)(in_v0 + 4);
  if (bVar1 == 1) {
    uVar2 = resident_loading_zoom_80036e84(*(undefined4 *)(iGp000002ec + 8),*(undefined4 *)(iGp000002ec + 0x14));
  }
  else if (bVar1 < 2) {
    if (bVar1 != 0) {
      return;
    }
    uVar2 = resident_loading_panel_80036a84(*(undefined4 *)(iGp000002ec + 8),*(undefined4 *)(iGp000002ec + 0x14));
  }
  else {
    if (bVar1 != 2) {
      return;
    }
    uVar2 = resident_loading_stars_800364c4(*(undefined4 *)(iGp000002ec + 8),*(undefined4 *)(iGp000002ec + 0x14));
  }
  *(undefined4 *)(iGp000002ec + 0x14) = uVar2;
  return;
}



/* 800371c4 */
/* upstream candidate. visible returns 0 */


undefined4 resident_mission_mode_update_800371c4(void)

{
  short sVar1;
  bool bVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined2 uStack_18;
  undefined2 uStack_16;
  undefined2 uStack_14;
  
  iVar6 = *piGp000002e8;
  resident_mission_frame_800540e0();
  uVar4 = *(uint *)(iGp000002e0 + 4);
  if ((uVar4 & 2) != 0) {
    *puGp000002ec = *puGp000002ec | 0x10000000;
    if (((*(char *)(iGp00000340 + 0x3f) == '\x01') && (*(int *)(iGp000002e0 + 8) == 0)) &&
       (*(int *)(iGp000002e0 + 0xc) < 0x10)) {
      uVar3 = resident_noise_fade_80084560(*(int *)(iGp000002e0 + 0x10) + 4,*(undefined4 *)(iGp000002e0 + 0x14),
                           *(int *)(iGp000002e0 + 0xc) * -0x100 + 0x1000);
      *(undefined4 *)(iGp000002e0 + 0x14) = uVar3;
    }
    if (*(int *)(iGp000002e0 + 0xc) == 0) {
      sVar1 = *(short *)(puGp000002ec + 0xe3);
      if (sVar1 == 0x2a) {
        resident_player_mode_800762B0_800762b0();
      }
      else if ((*(int *)(iGp000002e0 + 8) == 0) &&
              (((sVar1 == 6 || (sVar1 == 0xe)) || (sVar1 == 0x2c)))) {
        resident_player_mode_hold_800762f0(0);
      }
      else {
        resident_player_mode_800762D0_800762d0();
      }
      resident_view_follow_player_by_option_8007953c();
    }
    uVar4 = resident_player_mode_8006cb30();
    if ((uVar4 & 0x7000) != 0) {
      *(undefined *)(iGp00000340 + 0x29) = 9;
      *(undefined *)(iGp00000340 + 0x2a) = 5;
      resident_request_exit_80032f18(8,1);
      *puGp000002ec = *puGp000002ec | 0x10000000;
      resident_radio_stop_80056518();
      resident_cd_cancel_streams_8002c71c(0);
      return 0;
    }
    if (*(int *)(iGp000002e0 + 0xc) < 0x3d) {
      return 0;
    }
    iVar6 = resident_radio_busy_8005650c(8);
    if (iVar6 != 0) {
      return 0;
    }
    if (*(short *)(puGp000002ec + 0xe3) == 0x2a) {
      resident_player_mode_80076290_80076290();
    }
    else {
      resident_player_mode_flying_80076274();
    }
    resident_view_follow_player_800794d8(*(undefined *)((int)puGp000002ec + 0x39f));
    resident_request_exit_80032f18(4,*(undefined4 *)(iGp000002e0 + 8));
    *puGp000002ec = *puGp000002ec & 0xefffffff;
    resident_message_show_8004ceb0(*(undefined *)(iGp0000033c + *(int *)(iGp000002e0 + 8) + 0x48));
    return 0;
  }
  if ((uVar4 & 4) == 0) {
    if ((uVar4 & 8) != 0) {
      *puGp000002ec = *puGp000002ec | 0x10000000;
      if (((*(uint *)(iGp000002e0 + 8) & 0x62) == 0) && (*(uint *)(iGp000002e0 + 8) != 0)) {
LAB_800377f0:
        uVar4 = *(uint *)(iGp000002e0 + 8);
        uVar3 = 0;
        if ((((uVar4 & 2) == 0) && (uVar3 = 1, (uVar4 & 0x20) == 0)) &&
           (uVar3 = 2, (uVar4 & 0x40) != 0)) {
          uVar3 = 0x32;
        }
        if (*(int *)(iGp000002e0 + 0xc) == 0) {
          if ((*(short *)(puGp000002ec + 0xe3) == 0x3a) && ((*(uint *)(iGp000002e0 + 8) & 8) != 0))
          {
            resident_player_mode_hold_800762f0(0);
          }
          else if ((~*(uint *)(iGp000002e0 + 8) & 1) != 0) {
            if (*(short *)(puGp000002ec + 0xe3) == 0x2a) {
              resident_player_mode_800762B0_800762b0();
            }
            else {
              resident_player_mode_800762D0_800762d0();
            }
          }
          cGp00000368 = '\0';
        }
        if (*(short *)(puGp000002ec + 0xe3) == 6) {
          iGp00000360 = 0x3c;
          iGp00000364 = 0;
          iGp0000035c = 0x5a;
        }
        else {
          iGp00000364 = 0x3c;
          iGp00000360 = 0xb4;
          iGp0000035c = 0xd2;
        }
        if (*(int *)(iGp000002e0 + 0xc) == iGp00000364) {
          resident_message_show_8004ceb0(uVar3);
        }
        if (((iGp00000360 <= *(int *)(iGp000002e0 + 0xc)) && (cGp00000368 == '\0')) &&
           (iVar6 = resident_radio_busy_8005650c(), iVar6 == 0)) {
          *(undefined *)(iGp00000340 + 0x31) = 2;
          *(undefined *)(iGp00000340 + 0x30) = 1;
          cGp00000368 = '\x01';
          *(undefined2 *)(iGp00000340 + 0x32) = 0x1e;
          *(undefined2 *)(iGp00000340 + 0x1a) = 0;
        }
        if (*(int *)(iGp000002e0 + 0xc) < iGp0000035c) {
          return 0;
        }
        if (cGp00000368 != '\x01') {
          return 0;
        }
        iVar6 = resident_radio_busy_8005650c();
        if (iVar6 != 0) {
          return 0;
        }
        if (*(char *)(iGp00000340 + 0x30) != '\0') {
          return 0;
        }
        if (*(char *)(iGp00000340 + 0x29) == '\0') {
          resident_alert_channels_stop_frame_800304cc();
        }
        else {
          resident_sound_reset_8003048c();
        }
        resident_radio_stop_80056518();
        resident_warning_reset_80042524();
        resident_mission_end_80037e50();
        return 0;
      }
      uVar4 = resident_player_mode_8006cb30();
      if ((uVar4 & 0x7000) != 0) {
        *(undefined *)(iGp00000340 + 0x29) = 9;
        resident_request_exit_80032f18(8,1);
        *puGp000002ec = *puGp000002ec | 0x10000000;
        *(undefined *)(iGp00000340 + 0x30) = 0;
        resident_radio_stop_80056518();
        *(undefined *)(iGp00000340 + 0x2a) = 5;
        return 0;
      }
      if (*(int *)(iGp000002e0 + 8) != 0) goto LAB_800377f0;
      if (*(int *)(iGp000002e0 + 0xc) != 0) goto LAB_80037acc;
      iVar6 = -1;
      if (*(char *)(iGp00000340 + 0x29) != '\0') {
        sVar1 = *(short *)(puGp000002ec + 0xe3);
        resident_player_mode_800762D0_800762d0(8);
        if ((sVar1 == 6) && (iGp0000035c = 0x1e, (*(byte *)(iGp00000340 + 0x2a) & 2) != 0)) {
          iGp00000360 = 0;
          goto LAB_80037acc;
        }
        if (sVar1 == 0x17) {
          iGp00000360 = 0x78;
          iGp0000035c = 0x96;
          goto LAB_80037acc;
        }
        iVar6 = 0x3c;
      }
      iGp0000035c = 0x5a;
      iGp00000360 = iVar6;
LAB_80037acc:
      if (*(int *)(iGp000002e0 + 0xc) == iGp00000360) {
        *(undefined *)(iGp00000340 + 0x31) = 2;
        *(undefined *)(iGp00000340 + 0x30) = 1;
        *(undefined2 *)(iGp00000340 + 0x32) = 0x1e;
        *(undefined2 *)(iGp00000340 + 0x1a) = 0;
      }
      if (*(int *)(iGp000002e0 + 0xc) < iGp0000035c) {
        return 0;
      }
      iVar6 = resident_radio_busy_8005650c();
      if (iVar6 != 0) {
        return 0;
      }
      if (*(char *)(iGp00000340 + 0x30) != '\0') {
        return 0;
      }
      if (*(char *)(iGp00000340 + 0x29) == '\0') {
        resident_alert_channels_stop_frame_800304cc();
      }
      else {
        resident_sound_reset_8003048c();
        resident_effects_reset_800849ec();
        resident_wrecks_clear_8004596c();
      }
      resident_warning_reset_80042524();
      resident_radio_stop_80056518();
      resident_mission_end_80037e50();
      return 0;
    }
    if ((uVar4 & 0x10) != 0) {
      if (*(int *)(iGp000002e0 + 0xc) != 0) {
        return 0;
      }
      if (*(short *)(puGp000002ec + 0xe3) != 0x2e) {
        return 0;
      }
      if (*(int *)(iGp000002e0 + 8) != 2) {
        return 0;
      }
      resident_terrain_patch_80048ad4(0);
      return 0;
    }
    if ((uVar4 & 0x20) != 0) {
      return 0;
    }
    if ((uVar4 & 0x40) != 0) {
      return 0;
    }
    if ((uVar4 & 0x400) != 0) {
      return 0;
    }
    if ((uVar4 & 0x800) != 0) {
      return 0;
    }
    if ((uVar4 & 0x2000) != 0) {
      return 0;
    }
    if ((uVar4 & 0x1000) != 0) {
      return 0;
    }
    if ((uVar4 & 0x80) != 0) {
      return 0;
    }
    if ((uVar4 & 0x100) != 0) {
      return 0;
    }
    if ((uVar4 & 0x200) != 0) {
      return 0;
    }
    if ((uVar4 & 0x4000) != 0) {
      return 0;
    }
    if ((uVar4 & 0x8000) != 0) {
      return 0;
    }
    if ((uVar4 & 0x10000) != 0) {
      return 0;
    }
    if ((uVar4 & 0x200000) != 0) {
      return 0;
    }
    if ((uVar4 & 0x100000) == 0) {
      return 0;
    }
    if (*(int *)(iGp000002e0 + 0xc) != 0) goto LAB_80037d58;
    cGp00000369 = '\0';
    if (*(short *)(puGp000002ec + 0xe3) == 6) {
      uStack_28 = 0xc7c00000;
      uStack_20 = 0xd7c00000;
      uStack_24 = 0xff448000;
      uStack_16 = 0xe000;
LAB_80037d2c:
      uStack_18 = 0;
      uStack_14 = 0;
      resident_player_place_80072780(&uStack_28);
    }
    else if (*(short *)(puGp000002ec + 0xe3) == 9) {
      uStack_28 = 0;
      uStack_24 = 0xfe2b4000;
      uStack_20 = 0;
      uStack_16 = 0;
      goto LAB_80037d2c;
    }
    resident_player_mode_hold_800762f0(0);
    resident_view_follow_player_800794d8(*(undefined *)((int)puGp000002ec + 0x39f));
    resident_alert_channels_init_80030464();
LAB_80037d58:
    if (*(int *)(iGp000002e0 + 0xc) == 0x1e) {
      resident_radio_schedule_cue_80056234(*(undefined *)(iGp00000340 + 0x3e),0);
    }
    if (((cGp00000369 == '\0') && (0x96 < *(int *)(iGp000002e0 + 0xc))) &&
       (iVar6 = resident_radio_busy_8005650c(), iVar6 == 0)) {
      cGp00000369 = '\x01';
    }
    if (cGp00000369 == '\x01') {
      *(undefined *)(iGp00000340 + 0x31) = 2;
      *(undefined *)(iGp00000340 + 0x30) = 1;
      cGp00000369 = '\x02';
      *(undefined2 *)(iGp00000340 + 0x32) = 0x1e;
      *(undefined2 *)(iGp00000340 + 0x1a) = 0;
    }
    if (cGp00000369 != '\x02') {
      return 0;
    }
    if (*(char *)(iGp00000340 + 0x30) != '\0') {
      return 0;
    }
    resident_mission_end_80037e50();
    resident_sound_reset_8003048c();
    return 0;
  }
  uVar4 = resident_player_mode_8006cb30();
  if ((uVar4 & 0x7000) == 0) {
    if (*(int *)(iGp00000340 + 0x10) == *(int *)(iGp0000033c + *(int *)(iGp000002e0 + 8) * 4 + 0x24)
       ) {
      *(undefined *)(iGp00000340 + 0x2a) = 5;
      *(undefined *)(iGp00000340 + 0x29) = 9;
      resident_request_exit_80032f18(8,4);
      *puGp000002ec = *puGp000002ec | 0x10000000;
      goto LAB_80037634;
    }
    if ((((*(int *)(iVar6 + 8) < *(int *)(iGp0000033c + 0x10)) ||
         (*(int *)(iGp0000033c + 0x14) < *(int *)(iVar6 + 8))) ||
        (((*(int *)(iVar6 + 0x10) < *(int *)(iGp0000033c + 0x18) ||
          (*(int *)(iGp0000033c + 0x1c) < *(int *)(iVar6 + 0x10))) ||
         ((*(short *)(puGp000002ec + 0xe3) == 0x3a && (-0x300000 < *(int *)(iVar6 + 0xc))))))) ||
       ((*(short *)(puGp000002ec + 0xe3) == 0x2a &&
        (0x124f8000 < *(int *)(iVar6 + 0xc) + 0xea60000U)))) {
      sVar1 = *(short *)(puGp000002ec + 0xe3);
      if (((sVar1 == 0x20) || (sVar1 == 0x2f)) || (sVar1 == 0x35)) goto LAB_80037644;
      *(undefined *)(iGp00000340 + 0x2a) = 5;
      *(undefined *)(iGp00000340 + 0x29) = 9;
      resident_request_exit_80032f18(8,8);
      *puGp000002ec = *puGp000002ec | 0x10000000;
      goto LAB_80037634;
    }
    if (*(char *)(iGp00000340 + 0x29) != '\t') goto LAB_80037644;
    resident_request_exit_80032f18(8,*(undefined *)(iGp00000340 + 0x27));
    *puGp000002ec = *puGp000002ec | 0x10000000;
    if (*(short *)(puGp000002ec + 0xe3) == 6) goto LAB_80037634;
  }
  else {
    *(undefined *)(iGp00000340 + 0x2a) = 5;
    *(undefined *)(iGp00000340 + 0x29) = 9;
    resident_request_exit_80032f18(8,1);
    *puGp000002ec = *puGp000002ec | 0x10000000;
LAB_80037634:
    resident_radio_stop_80056518();
  }
  resident_cd_cancel_streams_8002c71c(0);
LAB_80037644:
  iVar6 = *(int *)(iGp0000033c + *(int *)(iGp000002e0 + 8) * 4 + 0x24) -
          *(int *)(iGp00000340 + 0x10);
  if (iVar6 == 0x708) {
    resident_message_show_8004ceb0(10);
    *(undefined *)(iGp00000340 + 0x1c) = 1;
    *(undefined4 *)(iGp00000340 + 0x14) = 0x708;
  }
  if (0x707 < iVar6) {
    bVar2 = iVar6 < 0x708;
    if (*(char *)(iGp00000340 + 0x1c) == '\x01') {
      iVar5 = *(int *)(iGp00000340 + 0x14);
      bVar2 = iVar6 < 0x708;
      if (iVar5 < 0x708) {
        bVar2 = iVar5 < 0x708;
        iVar6 = iVar5;
      }
    }
    if (!bVar2) {
      return 0;
    }
  }
  if (iVar6 == (iVar6 / 0x1e) * 0x1e) {
    if (iVar6 < 0x12d) {
      resident_sound_play_8002db4c(0x39);
    }
    else {
      resident_sound_play_8002db4c(0x38);
    }
  }
  return 0;
}



/* 800371c8 */
/* unresolved. visible returns 0 */


undefined4 resident_entry_800371c8(void)

{
  short sVar1;
  bool bVar2;
  int *in_v0;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  
  iVar6 = *in_v0;
  resident_mission_frame_800540e0();
  uVar4 = *(uint *)(iGp000002e0 + 4);
  if ((uVar4 & 2) != 0) {
    *puGp000002ec = *puGp000002ec | 0x10000000;
    if (((*(char *)(iGp00000340 + 0x3f) == '\x01') && (*(int *)(iGp000002e0 + 8) == 0)) &&
       (*(int *)(iGp000002e0 + 0xc) < 0x10)) {
      uVar3 = resident_noise_fade_80084560(*(int *)(iGp000002e0 + 0x10) + 4,*(undefined4 *)(iGp000002e0 + 0x14),
                           *(int *)(iGp000002e0 + 0xc) * -0x100 + 0x1000);
      *(undefined4 *)(iGp000002e0 + 0x14) = uVar3;
    }
    if (*(int *)(iGp000002e0 + 0xc) == 0) {
      sVar1 = *(short *)(puGp000002ec + 0xe3);
      if (sVar1 == 0x2a) {
        resident_player_mode_800762B0_800762b0();
      }
      else if ((*(int *)(iGp000002e0 + 8) == 0) &&
              (((sVar1 == 6 || (sVar1 == 0xe)) || (sVar1 == 0x2c)))) {
        resident_player_mode_hold_800762f0(0);
      }
      else {
        resident_player_mode_800762D0_800762d0();
      }
      resident_view_follow_player_by_option_8007953c();
    }
    uVar4 = resident_player_mode_8006cb30();
    if ((uVar4 & 0x7000) != 0) {
      *(undefined *)(iGp00000340 + 0x29) = 9;
      *(undefined *)(iGp00000340 + 0x2a) = 5;
      resident_request_exit_80032f18(8,1);
      *puGp000002ec = *puGp000002ec | 0x10000000;
      resident_radio_stop_80056518();
      resident_cd_cancel_streams_8002c71c(0);
      return 0;
    }
    if (*(int *)(iGp000002e0 + 0xc) < 0x3d) {
      return 0;
    }
    iVar6 = resident_radio_busy_8005650c(8);
    if (iVar6 != 0) {
      return 0;
    }
    if (*(short *)(puGp000002ec + 0xe3) == 0x2a) {
      resident_player_mode_80076290_80076290();
    }
    else {
      resident_player_mode_flying_80076274();
    }
    resident_view_follow_player_800794d8(*(undefined *)((int)puGp000002ec + 0x39f));
    resident_request_exit_80032f18(4,*(undefined4 *)(iGp000002e0 + 8));
    *puGp000002ec = *puGp000002ec & 0xefffffff;
    resident_message_show_8004ceb0(*(undefined *)(iGp0000033c + *(int *)(iGp000002e0 + 8) + 0x48));
    return 0;
  }
  if ((uVar4 & 4) == 0) {
    if ((uVar4 & 8) != 0) {
      *puGp000002ec = *puGp000002ec | 0x10000000;
      if (((*(uint *)(iGp000002e0 + 8) & 0x62) == 0) && (*(uint *)(iGp000002e0 + 8) != 0)) {
LAB_800377f0:
        uVar4 = *(uint *)(iGp000002e0 + 8);
        uVar3 = 0;
        if ((((uVar4 & 2) == 0) && (uVar3 = 1, (uVar4 & 0x20) == 0)) &&
           (uVar3 = 2, (uVar4 & 0x40) != 0)) {
          uVar3 = 0x32;
        }
        if (*(int *)(iGp000002e0 + 0xc) == 0) {
          if ((*(short *)(puGp000002ec + 0xe3) == 0x3a) && ((*(uint *)(iGp000002e0 + 8) & 8) != 0))
          {
            resident_player_mode_hold_800762f0(0);
          }
          else if ((~*(uint *)(iGp000002e0 + 8) & 1) != 0) {
            if (*(short *)(puGp000002ec + 0xe3) == 0x2a) {
              resident_player_mode_800762B0_800762b0();
            }
            else {
              resident_player_mode_800762D0_800762d0();
            }
          }
          cGp00000368 = '\0';
        }
        if (*(short *)(puGp000002ec + 0xe3) == 6) {
          iGp00000360 = 0x3c;
          iGp00000364 = 0;
          iGp0000035c = 0x5a;
        }
        else {
          iGp00000364 = 0x3c;
          iGp00000360 = 0xb4;
          iGp0000035c = 0xd2;
        }
        if (*(int *)(iGp000002e0 + 0xc) == iGp00000364) {
          resident_message_show_8004ceb0(uVar3);
        }
        if (((iGp00000360 <= *(int *)(iGp000002e0 + 0xc)) && (cGp00000368 == '\0')) &&
           (iVar6 = resident_radio_busy_8005650c(), iVar6 == 0)) {
          *(undefined *)(iGp00000340 + 0x31) = 2;
          *(undefined *)(iGp00000340 + 0x30) = 1;
          cGp00000368 = '\x01';
          *(undefined2 *)(iGp00000340 + 0x32) = 0x1e;
          *(undefined2 *)(iGp00000340 + 0x1a) = 0;
        }
        if (*(int *)(iGp000002e0 + 0xc) < iGp0000035c) {
          return 0;
        }
        if (cGp00000368 != '\x01') {
          return 0;
        }
        iVar6 = resident_radio_busy_8005650c();
        if (iVar6 != 0) {
          return 0;
        }
        if (*(char *)(iGp00000340 + 0x30) != '\0') {
          return 0;
        }
        if (*(char *)(iGp00000340 + 0x29) == '\0') {
          resident_alert_channels_stop_frame_800304cc();
        }
        else {
          resident_sound_reset_8003048c();
        }
        resident_radio_stop_80056518();
        resident_warning_reset_80042524();
        resident_mission_end_80037e50();
        return 0;
      }
      uVar4 = resident_player_mode_8006cb30();
      if ((uVar4 & 0x7000) != 0) {
        *(undefined *)(iGp00000340 + 0x29) = 9;
        resident_request_exit_80032f18(8,1);
        *puGp000002ec = *puGp000002ec | 0x10000000;
        *(undefined *)(iGp00000340 + 0x30) = 0;
        resident_radio_stop_80056518();
        *(undefined *)(iGp00000340 + 0x2a) = 5;
        return 0;
      }
      if (*(int *)(iGp000002e0 + 8) != 0) goto LAB_800377f0;
      if (*(int *)(iGp000002e0 + 0xc) != 0) goto LAB_80037acc;
      iVar6 = -1;
      if (*(char *)(iGp00000340 + 0x29) != '\0') {
        sVar1 = *(short *)(puGp000002ec + 0xe3);
        resident_player_mode_800762D0_800762d0(8);
        if ((sVar1 == 6) && (iGp0000035c = 0x1e, (*(byte *)(iGp00000340 + 0x2a) & 2) != 0)) {
          iGp00000360 = 0;
          goto LAB_80037acc;
        }
        if (sVar1 == 0x17) {
          iGp00000360 = 0x78;
          iGp0000035c = 0x96;
          goto LAB_80037acc;
        }
        iVar6 = 0x3c;
      }
      iGp0000035c = 0x5a;
      iGp00000360 = iVar6;
LAB_80037acc:
      if (*(int *)(iGp000002e0 + 0xc) == iGp00000360) {
        *(undefined *)(iGp00000340 + 0x31) = 2;
        *(undefined *)(iGp00000340 + 0x30) = 1;
        *(undefined2 *)(iGp00000340 + 0x32) = 0x1e;
        *(undefined2 *)(iGp00000340 + 0x1a) = 0;
      }
      if (*(int *)(iGp000002e0 + 0xc) < iGp0000035c) {
        return 0;
      }
      iVar6 = resident_radio_busy_8005650c();
      if (iVar6 != 0) {
        return 0;
      }
      if (*(char *)(iGp00000340 + 0x30) != '\0') {
        return 0;
      }
      if (*(char *)(iGp00000340 + 0x29) == '\0') {
        resident_alert_channels_stop_frame_800304cc();
      }
      else {
        resident_sound_reset_8003048c();
        resident_effects_reset_800849ec();
        resident_wrecks_clear_8004596c();
      }
      resident_warning_reset_80042524();
      resident_radio_stop_80056518();
      resident_mission_end_80037e50();
      return 0;
    }
    if ((uVar4 & 0x10) != 0) {
      if (*(int *)(iGp000002e0 + 0xc) != 0) {
        return 0;
      }
      if (*(short *)(puGp000002ec + 0xe3) != 0x2e) {
        return 0;
      }
      if (*(int *)(iGp000002e0 + 8) != 2) {
        return 0;
      }
      resident_terrain_patch_80048ad4(0);
      return 0;
    }
    if ((uVar4 & 0x20) != 0) {
      return 0;
    }
    if ((uVar4 & 0x40) != 0) {
      return 0;
    }
    if ((uVar4 & 0x400) != 0) {
      return 0;
    }
    if ((uVar4 & 0x800) != 0) {
      return 0;
    }
    if ((uVar4 & 0x2000) != 0) {
      return 0;
    }
    if ((uVar4 & 0x1000) != 0) {
      return 0;
    }
    if ((uVar4 & 0x80) != 0) {
      return 0;
    }
    if ((uVar4 & 0x100) != 0) {
      return 0;
    }
    if ((uVar4 & 0x200) != 0) {
      return 0;
    }
    if ((uVar4 & 0x4000) != 0) {
      return 0;
    }
    if ((uVar4 & 0x8000) != 0) {
      return 0;
    }
    if ((uVar4 & 0x10000) != 0) {
      return 0;
    }
    if ((uVar4 & 0x200000) != 0) {
      return 0;
    }
    if ((uVar4 & 0x100000) == 0) {
      return 0;
    }
    if (*(int *)(iGp000002e0 + 0xc) != 0) goto LAB_80037d58;
    cGp00000369 = '\0';
    if (*(short *)(puGp000002ec + 0xe3) == 6) {
      local_28 = 0xc7c00000;
      local_20 = 0xd7c00000;
      local_24 = 0xff448000;
      local_16 = 0xe000;
LAB_80037d2c:
      local_18 = 0;
      local_14 = 0;
      resident_player_place_80072780(&local_28);
    }
    else if (*(short *)(puGp000002ec + 0xe3) == 9) {
      local_28 = 0;
      local_24 = 0xfe2b4000;
      local_20 = 0;
      local_16 = 0;
      goto LAB_80037d2c;
    }
    resident_player_mode_hold_800762f0(0);
    resident_view_follow_player_800794d8(*(undefined *)((int)puGp000002ec + 0x39f));
    resident_alert_channels_init_80030464();
LAB_80037d58:
    if (*(int *)(iGp000002e0 + 0xc) == 0x1e) {
      resident_radio_schedule_cue_80056234(*(undefined *)(iGp00000340 + 0x3e),0);
    }
    if (((cGp00000369 == '\0') && (0x96 < *(int *)(iGp000002e0 + 0xc))) &&
       (iVar6 = resident_radio_busy_8005650c(), iVar6 == 0)) {
      cGp00000369 = '\x01';
    }
    if (cGp00000369 == '\x01') {
      *(undefined *)(iGp00000340 + 0x31) = 2;
      *(undefined *)(iGp00000340 + 0x30) = 1;
      cGp00000369 = '\x02';
      *(undefined2 *)(iGp00000340 + 0x32) = 0x1e;
      *(undefined2 *)(iGp00000340 + 0x1a) = 0;
    }
    if (cGp00000369 != '\x02') {
      return 0;
    }
    if (*(char *)(iGp00000340 + 0x30) != '\0') {
      return 0;
    }
    resident_mission_end_80037e50();
    resident_sound_reset_8003048c();
    return 0;
  }
  uVar4 = resident_player_mode_8006cb30();
  if ((uVar4 & 0x7000) == 0) {
    if (*(int *)(iGp00000340 + 0x10) == *(int *)(iGp0000033c + *(int *)(iGp000002e0 + 8) * 4 + 0x24)
       ) {
      *(undefined *)(iGp00000340 + 0x2a) = 5;
      *(undefined *)(iGp00000340 + 0x29) = 9;
      resident_request_exit_80032f18(8,4);
      *puGp000002ec = *puGp000002ec | 0x10000000;
      goto LAB_80037634;
    }
    if ((((*(int *)(iVar6 + 8) < *(int *)(iGp0000033c + 0x10)) ||
         (*(int *)(iGp0000033c + 0x14) < *(int *)(iVar6 + 8))) ||
        (((*(int *)(iVar6 + 0x10) < *(int *)(iGp0000033c + 0x18) ||
          (*(int *)(iGp0000033c + 0x1c) < *(int *)(iVar6 + 0x10))) ||
         ((*(short *)(puGp000002ec + 0xe3) == 0x3a && (-0x300000 < *(int *)(iVar6 + 0xc))))))) ||
       ((*(short *)(puGp000002ec + 0xe3) == 0x2a &&
        (0x124f8000 < *(int *)(iVar6 + 0xc) + 0xea60000U)))) {
      sVar1 = *(short *)(puGp000002ec + 0xe3);
      if (((sVar1 == 0x20) || (sVar1 == 0x2f)) || (sVar1 == 0x35)) goto LAB_80037644;
      *(undefined *)(iGp00000340 + 0x2a) = 5;
      *(undefined *)(iGp00000340 + 0x29) = 9;
      resident_request_exit_80032f18(8,8);
      *puGp000002ec = *puGp000002ec | 0x10000000;
      goto LAB_80037634;
    }
    if (*(char *)(iGp00000340 + 0x29) != '\t') goto LAB_80037644;
    resident_request_exit_80032f18(8,*(undefined *)(iGp00000340 + 0x27));
    *puGp000002ec = *puGp000002ec | 0x10000000;
    if (*(short *)(puGp000002ec + 0xe3) == 6) goto LAB_80037634;
  }
  else {
    *(undefined *)(iGp00000340 + 0x2a) = 5;
    *(undefined *)(iGp00000340 + 0x29) = 9;
    resident_request_exit_80032f18(8,1);
    *puGp000002ec = *puGp000002ec | 0x10000000;
LAB_80037634:
    resident_radio_stop_80056518();
  }
  resident_cd_cancel_streams_8002c71c(0);
LAB_80037644:
  iVar6 = *(int *)(iGp0000033c + *(int *)(iGp000002e0 + 8) * 4 + 0x24) -
          *(int *)(iGp00000340 + 0x10);
  if (iVar6 == 0x708) {
    resident_message_show_8004ceb0(10);
    *(undefined *)(iGp00000340 + 0x1c) = 1;
    *(undefined4 *)(iGp00000340 + 0x14) = 0x708;
  }
  if (0x707 < iVar6) {
    bVar2 = iVar6 < 0x708;
    if (*(char *)(iGp00000340 + 0x1c) == '\x01') {
      iVar5 = *(int *)(iGp00000340 + 0x14);
      bVar2 = iVar6 < 0x708;
      if (iVar5 < 0x708) {
        bVar2 = iVar5 < 0x708;
        iVar6 = iVar5;
      }
    }
    if (!bVar2) {
      return 0;
    }
  }
  if (iVar6 == (iVar6 / 0x1e) * 0x1e) {
    if (iVar6 < 0x12d) {
      resident_sound_play_8002db4c(0x39);
    }
    else {
      resident_sound_play_8002db4c(0x38);
    }
  }
  return 0;
}



/* 80037e50 */
/* upstream candidate. Purpose unresolved */


void resident_mission_end_80037e50(void)

{
  byte bVar1;
  char cVar2;
  
  *(char *)(iGp00000340 + 0x3f) = *(char *)(iGp00000340 + 0x3f) + '\x01';
  bVar1 = *(byte *)(iGp00000340 + 0x2a);
  if ((bVar1 & 1) == 0) {
    if ((bVar1 & 2) == 0) {
      if ((bVar1 & 4) == 0) {
        cVar2 = *(char *)(iGp00000340 + 0x29);
        if (cVar2 == '\0') {
          *(undefined *)(iGp00000340 + 0x3d) = *(undefined *)(iGp00000340 + 0x23);
        }
        else if (cVar2 == '\x01') {
          resident_set_next_4152_80038054((int)*(short *)(iGp000002ec + 0x38c),*(undefined *)(iGp00000340 + 0x24));
        }
        else if (cVar2 == '\x02') {
          resident_set_next_936_80038078((int)*(short *)(iGp000002ec + 0x38c),*(undefined *)(iGp00000340 + 0x26));
        }
        else if (cVar2 != '\x03') {
          if (cVar2 == '\x04') {
            *(undefined4 *)(iGp000002ec + 0x3a0) = 3;
            resident_set_next_936_80038078((int)*(short *)(iGp000002ec + 0x38c),*(undefined *)(iGp00000340 + 0x26));
          }
          else {
            if (cVar2 == '\x05') {
              resident_mission_result_80048a40();
              *(ushort *)(iGp000002ec + 0x38c) = (ushort)*(byte *)(iGp000002ec + 0x3bd);
              resident_sound_reset_8003048c();
              if ((*(char *)(iGp00000340 + 0x29) == '\x05') &&
                 (*(short *)(iGp000002ec + 0x38c) == 0x36)) {
                *(undefined *)(iGp000002ec + 0x3a9) = 5;
                *(undefined2 *)(iGp000002ec + 0x38e) = 0x19;
                *(undefined *)(iGp000002ec + 0x3aa) = 1;
                *(undefined *)(iGp000002ec + 0x3ab) = 1;
              }
              goto LAB_80038030;
            }
            if (cVar2 != '\t') goto LAB_80038030;
          }
          resident_mission_result_80048a40();
          resident_sound_reset_8003048c();
        }
      }
      else {
        *(byte *)(iGp00000340 + 0x2a) = bVar1 & 0xfb;
        resident_view_player_80079924();
      }
    }
    else {
      *(byte *)(iGp00000340 + 0x2a) = bVar1 & 0xfd;
    }
  }
  else {
    *(byte *)(iGp00000340 + 0x2a) = bVar1 & 0xfe;
  }
LAB_80038030:
  resident_request_exit_80032f18();
  return;
}



/* 80037e54 */
/* unresolved. Purpose unresolved */


void resident_entry_80037e54(void)

{
  byte bVar1;
  char cVar2;
  int in_v0;
  
  *(char *)(in_v0 + 0x3f) = *(char *)(in_v0 + 0x3f) + '\x01';
  bVar1 = *(byte *)(iGp00000340 + 0x2a);
  if ((bVar1 & 1) == 0) {
    if ((bVar1 & 2) == 0) {
      if ((bVar1 & 4) == 0) {
        cVar2 = *(char *)(iGp00000340 + 0x29);
        if (cVar2 == '\0') {
          *(undefined *)(iGp00000340 + 0x3d) = *(undefined *)(iGp00000340 + 0x23);
        }
        else if (cVar2 == '\x01') {
          resident_set_next_4152_80038054((int)*(short *)(iGp000002ec + 0x38c),*(undefined *)(iGp00000340 + 0x24));
        }
        else if (cVar2 == '\x02') {
          resident_set_next_936_80038078((int)*(short *)(iGp000002ec + 0x38c),*(undefined *)(iGp00000340 + 0x26));
        }
        else if (cVar2 != '\x03') {
          if (cVar2 == '\x04') {
            *(undefined4 *)(iGp000002ec + 0x3a0) = 3;
            resident_set_next_936_80038078((int)*(short *)(iGp000002ec + 0x38c),*(undefined *)(iGp00000340 + 0x26));
          }
          else {
            if (cVar2 == '\x05') {
              resident_mission_result_80048a40();
              *(ushort *)(iGp000002ec + 0x38c) = (ushort)*(byte *)(iGp000002ec + 0x3bd);
              resident_sound_reset_8003048c();
              if ((*(char *)(iGp00000340 + 0x29) == '\x05') &&
                 (*(short *)(iGp000002ec + 0x38c) == 0x36)) {
                *(undefined *)(iGp000002ec + 0x3a9) = 5;
                *(undefined2 *)(iGp000002ec + 0x38e) = 0x19;
                *(undefined *)(iGp000002ec + 0x3aa) = 1;
                *(undefined *)(iGp000002ec + 0x3ab) = 1;
              }
              goto LAB_80038030;
            }
            if (cVar2 != '\t') goto LAB_80038030;
          }
          resident_mission_result_80048a40();
          resident_sound_reset_8003048c();
        }
      }
      else {
        *(byte *)(iGp00000340 + 0x2a) = bVar1 & 0xfb;
        resident_view_player_80079924();
      }
    }
    else {
      *(byte *)(iGp00000340 + 0x2a) = bVar1 & 0xfd;
    }
  }
  else {
    *(byte *)(iGp00000340 + 0x2a) = bVar1 & 0xfe;
  }
LAB_80038030:
  resident_request_exit_80032f18();
  return;
}


