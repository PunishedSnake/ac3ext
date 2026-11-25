/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800300e0 */
/* upstream candidate. Purpose unresolved */


void resident_vol_slew_800300e0(undefined param_1,short *param_2,short *param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = -param_4;
  iVar2 = (int)*param_2 - (int)*param_3;
  if (iVar2 < iVar1) {
    iVar2 = iVar1;
  }
  if (param_4 < iVar2) {
    iVar2 = param_4;
  }
  iVar3 = (int)param_2[1] - (int)param_3[1];
  if (iVar3 < iVar1) {
    iVar3 = iVar1;
  }
  if (param_4 < iVar3) {
    iVar3 = param_4;
  }
  resident_voice_volume_8002dec8(param_1,(iVar2 + *param_3) * 0x10000 >> 0x10,(iVar3 + param_3[1]) * 0x10000 >> 0x10);
  return;
}



/* 80030178 */
/* upstream candidate. Purpose unresolved */


void resident_alert_levels_reset_80030178(void)

{
  uGp0000032f = 0xff;
  uGp0000032e = 0xff;
  uGp0000032d = 0xff;
  uGp00000331 = 0x54;
  uGp0000032c = 0;
  uGp00000330 = 0;
  uGp00000332 = 0x55;
  return;
}



/* 800301a8 */
/* upstream candidate. Purpose unresolved */


void resident_engine_voices_stop_800301a8(void)

{
  resident_voice_release_8002dda8(uGp0000032d);
  resident_voice_release_8002dda8(uGp0000032e);
  resident_voice_release_8002dda8(uGp0000032f);
  uGp0000032f = 0xff;
  uGp0000032e = 0xff;
  uGp0000032d = 0xff;
  return;
}



/* 800301ac */
/* unresolved. Purpose unresolved */


void resident_entry_800301ac(void)

{
  resident_voice_release_8002dda8();
  resident_voice_release_8002dda8(uGp0000032e);
  resident_voice_release_8002dda8(uGp0000032f);
  uGp0000032f = 0xff;
  uGp0000032e = 0xff;
  uGp0000032d = 0xff;
  return;
}



/* 800301f0 */
/* upstream candidate. Purpose unresolved */


void resident_engine_sound_800301f0(int *param_1)

{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  
  if (cGp0000032c == '\0') {
    cGp0000032d = resident_sound_play_8002db4c(bGp00000330);
    cGp0000032e = resident_sound_play_8002db4c(bGp00000331);
    cGp0000032f = resident_sound_play_8002db4c(bGp00000332);
    cGp0000032c = cGp0000032c + '\x01';
  }
  if (cGp0000032f != -1) {
    uVar1 = resident_pitch_add_8002e64c((int)*(short *)((uint)bGp00000332 * 0x14 + -0x7ff3a5e8),
                         (int)((uint)*(ushort *)(param_1 + 2) << 0x10) >> 0x14);
    resident_voice_pitch_8002de24(cGp0000032f,uVar1);
    iVar3 = (int)((uint)*(ushort *)(param_1 + 2) << 0x10) >> 0x12;
    resident_voice_volume_8002dec8(cGp0000032f,
                 (int)(((uint)*(ushort *)((uint)bGp00000332 * 0x14 + -0x7ff3a5ec) + iVar3) * 0x10000
                      ) >> 0x10,
                 (int)(((uint)*(ushort *)((uint)bGp00000332 * 0x14 + -0x7ff3a5ea) + iVar3) * 0x10000
                      ) >> 0x10);
  }
  if (cGp0000032e != -1) {
    uVar1 = resident_pitch_add_8002e64c((int)*(short *)((uint)bGp00000331 * 0x14 + -0x7ff3a5e8),
                         (*param_1 + -0x24000) * 0x200 >> 0x10);
    resident_voice_pitch_8002de24(cGp0000032e,uVar1);
    resident_voice_volume_8002dec8(cGp0000032e,
                 (int)(((uint)*(ushort *)((uint)bGp00000331 * 0x14 + -0x7ff3a5ec) +
                       *(short *)((int)param_1 + 10) * -4) * 0x10000) >> 0x10,
                 (int)(((uint)*(ushort *)((uint)bGp00000331 * 0x14 + -0x7ff3a5ea) +
                       *(short *)((int)param_1 + 10) * 4) * 0x10000) >> 0x10);
  }
  if (cGp0000032d != -1) {
    iVar3 = (int)*(short *)(param_1 + 3);
    if (iVar3 < 0) {
      iVar3 = -iVar3;
    }
    uVar1 = resident_pitch_add_8002e64c((int)*(short *)((uint)bGp00000330 * 0x14 + -0x7ff3a5e8),
                         (iVar3 << 0x12) >> 0x10);
    resident_voice_pitch_8002de24(cGp0000032d,uVar1);
    iVar3 = (int)*(short *)(param_1 + 3);
    if (iVar3 < 0) {
      iVar3 = -iVar3;
    }
    iVar2 = param_1[1] + -0x200000;
    if (iVar2 < 0) {
      iVar2 = 0;
    }
    if (0x400000 < iVar2) {
      iVar2 = 0x400000;
    }
    iVar3 = (iVar3 * 8 + 0x1000) - (iVar2 >> 10);
    resident_voice_volume_8002dec8(cGp0000032d,
                 (int)(((uint)*(ushort *)((uint)bGp00000330 * 0x14 + -0x7ff3a5ec) + iVar3) * 0x10000
                      ) >> 0x10,
                 (int)(((uint)*(ushort *)((uint)bGp00000330 * 0x14 + -0x7ff3a5ea) + iVar3) * 0x10000
                      ) >> 0x10);
  }
  return;
}



/* 800301f4 */
/* unresolved. Purpose unresolved */


void resident_entry_800301f4(int *param_1)

{
  undefined2 uVar1;
  int in_v0;
  int iVar2;
  int iVar3;
  
  if (in_v0 == 0) {
    cGp0000032d = resident_sound_play_8002db4c(bGp00000330);
    cGp0000032e = resident_sound_play_8002db4c(bGp00000331);
    cGp0000032f = resident_sound_play_8002db4c(bGp00000332);
    cGp0000032c = cGp0000032c + '\x01';
  }
  if (cGp0000032f != -1) {
    uVar1 = resident_pitch_add_8002e64c((int)*(short *)((uint)bGp00000332 * 0x14 + -0x7ff3a5e8),
                         (int)((uint)*(ushort *)(param_1 + 2) << 0x10) >> 0x14);
    resident_voice_pitch_8002de24(cGp0000032f,uVar1);
    iVar3 = (int)((uint)*(ushort *)(param_1 + 2) << 0x10) >> 0x12;
    resident_voice_volume_8002dec8(cGp0000032f,
                 (int)(((uint)*(ushort *)((uint)bGp00000332 * 0x14 + -0x7ff3a5ec) + iVar3) * 0x10000
                      ) >> 0x10,
                 (int)(((uint)*(ushort *)((uint)bGp00000332 * 0x14 + -0x7ff3a5ea) + iVar3) * 0x10000
                      ) >> 0x10);
  }
  if (cGp0000032e != -1) {
    uVar1 = resident_pitch_add_8002e64c((int)*(short *)((uint)bGp00000331 * 0x14 + -0x7ff3a5e8),
                         (*param_1 + -0x24000) * 0x200 >> 0x10);
    resident_voice_pitch_8002de24(cGp0000032e,uVar1);
    resident_voice_volume_8002dec8(cGp0000032e,
                 (int)(((uint)*(ushort *)((uint)bGp00000331 * 0x14 + -0x7ff3a5ec) +
                       *(short *)((int)param_1 + 10) * -4) * 0x10000) >> 0x10,
                 (int)(((uint)*(ushort *)((uint)bGp00000331 * 0x14 + -0x7ff3a5ea) +
                       *(short *)((int)param_1 + 10) * 4) * 0x10000) >> 0x10);
  }
  if (cGp0000032d != -1) {
    iVar3 = (int)*(short *)(param_1 + 3);
    if (iVar3 < 0) {
      iVar3 = -iVar3;
    }
    uVar1 = resident_pitch_add_8002e64c((int)*(short *)((uint)bGp00000330 * 0x14 + -0x7ff3a5e8),
                         (iVar3 << 0x12) >> 0x10);
    resident_voice_pitch_8002de24(cGp0000032d,uVar1);
    iVar3 = (int)*(short *)(param_1 + 3);
    if (iVar3 < 0) {
      iVar3 = -iVar3;
    }
    iVar2 = param_1[1] + -0x200000;
    if (iVar2 < 0) {
      iVar2 = 0;
    }
    if (0x400000 < iVar2) {
      iVar2 = 0x400000;
    }
    iVar3 = (iVar3 * 8 + 0x1000) - (iVar2 >> 10);
    resident_voice_volume_8002dec8(cGp0000032d,
                 (int)(((uint)*(ushort *)((uint)bGp00000330 * 0x14 + -0x7ff3a5ec) + iVar3) * 0x10000
                      ) >> 0x10,
                 (int)(((uint)*(ushort *)((uint)bGp00000330 * 0x14 + -0x7ff3a5ea) + iVar3) * 0x10000
                      ) >> 0x10);
  }
  return;
}



/* 80030464 */
/* upstream candidate. visible returns 0 / body: FUN_80030178(); FUN_8002f500(2); return 0; */


undefined4 resident_alert_channels_init_80030464(void)

{
  resident_alert_levels_reset_80030178();
  resident_alert_channels_open_8002f500(2);
  return 0;
}



/* 8003048c */
/* upstream candidate. visible returns 0 */


undefined4 resident_sound_reset_8003048c(void)

{
  resident_engine_voices_stop_800301a8();
  resident_alert_channels_stop_8002f620();
  resident_voices_off_8002dde0();
  resident_snd_delayed_reset_8002f140();
  resident_sound_queue_reset_8002f254();
  return 0;
}



/* 800304cc */
/* upstream candidate. visible returns 0 / body: FUN_8002f620(); return 0; */


undefined4 resident_alert_channels_stop_frame_800304cc(void)

{
  resident_alert_channels_stop_8002f620();
  return 0;
}



/* 800304ec */
/* upstream candidate. visible returns 0 / body: return 0; */


undefined4 resident_snd_nothing_b_800304ec(void)

{
  return 0;
}



/* 800304f4 */
/* upstream candidate. visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_sound_scene_reset_800304f4(void)

{
  resident_alert_channels_open_8002f500(2);
  _DAT_800c6628 = 0;
  _DAT_800c6624 = 0;
  _DAT_800c6620 = 0;
  return 0;
}



/* 80030528 */
/* upstream candidate. loop / visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_sound_scene_80030528(int param_1)

{
  short sVar1;
  short *psVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  short *psVar7;
  int local_60;
  int local_5c;
  int local_58;
  undefined4 local_54;
  undefined2 local_50;
  undefined2 local_4e;
  undefined2 local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_38 [4];
  int local_28 [4];
  
  local_60 = *(int *)(param_1 + 0xc) << 0xc;
  local_5c = *(int *)(param_1 + 0x10) << 0xc;
  local_58 = *(int *)(param_1 + 0x14) << 0xc;
  local_50 = *(undefined2 *)(param_1 + 4);
  local_4e = *(undefined2 *)(param_1 + 6);
  local_4c = *(undefined2 *)(param_1 + 8);
  psVar7 = (short *)(param_1 + 0x18);
  resident_distance_80083dfc(&local_60,&DAT_800c6620);
  _DAT_800c6620 = local_60;
  _DAT_800c6624 = local_5c;
  _DAT_800c6628 = local_58;
  _DAT_800c662c = local_54;
  iVar6 = 0;
  if (0 < _DAT_800c6610) {
    piVar3 = local_38;
    psVar2 = psVar7;
    do {
      sVar1 = *psVar2;
      psVar2 = psVar2 + 0xc;
      iVar6 = iVar6 + 1;
      *piVar3 = (int)sVar1;
      piVar3 = piVar3 + 1;
    } while (iVar6 < _DAT_800c6610);
  }
  resident_engine_assign_8002f770(local_38,local_28);
  iVar6 = 0;
  if (0 < _DAT_800c6610) {
    do {
      iVar4 = local_28[iVar6];
      iVar5 = iVar4 * 0x5c;
      *(int *)(&DAT_800c663c + iVar5) = *(int *)(psVar7 + 4) << 0xc;
      *(int *)(&DAT_800c6640 + iVar5) = *(int *)(psVar7 + 6) << 0xc;
      *(int *)(&DAT_800c6644 + iVar5) = *(int *)(psVar7 + 8) << 0xc;
      iVar6 = iVar6 + 1;
      resident_engine_set_word_8002f6e4(iVar4,*(undefined4 *)(psVar7 + 10));
      *(short *)(&DAT_800c664c + iVar5) = psVar7[1];
      *(short *)(iVar5 + -0x7ff399b2) = psVar7[2];
      *(short *)(&DAT_800c6650 + iVar5) = psVar7[3];
      psVar7 = psVar7 + 0xc;
    } while (iVar6 < _DAT_800c6610);
  }
  resident_engine_mix_8002f9ac(&local_60);
  sVar1 = *(short *)(param_1 + 0x78);
  while (sVar1 != -1) {
    local_48 = *(int *)(param_1 + 0x80) << 0xc;
    local_44 = *(int *)(param_1 + 0x84) << 0xc;
    local_40 = *(int *)(param_1 + 0x88) << 0xc;
    resident_sound_at_8002f3c0((int)*(short *)(param_1 + 0x78),&local_48,4);
    sVar1 = *(short *)(param_1 + 0x78);
  }
  return 0;
}



/* 80030750 */
/* upstream candidate. visible returns 0 / body: FUN_8002dde0(); FUN_8002f620(); return 0; */


undefined4 resident_sound_scene_stop_80030750(void)

{
  resident_voices_off_8002dde0();
  resident_alert_channels_stop_8002f620();
  return 0;
}



/* 80030778 */
/* upstream candidate. invokes gte_gpf0, gte_gpf0_b, gte_ldIR0, gte_ldIR1, gte_ldIR2, gte_ldsv_, gte_stMAC1, gte_stMAC2, read_mt */


void resident_rot_matrix_yxz_80030778(ushort *param_1,undefined2 *param_2)

{
  short sVar1;
  short sVar2;
  short *psVar3;
  short *psVar4;
  short *psVar5;
  int iVar6;
  short *psVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  psVar5 = &DAT_800104ac + (param_1[1] & 0x3fff);
  psVar3 = &DAT_800104ac + (param_1[2] & 0x3fff);
  iVar10 = (int)(short)(&DAT_800104ac)[(param_1[2] & 0x3fff) + 0x1000];
  sVar1 = *psVar5;
  iVar8 = (int)*psVar3;
  gte_ldIR0((int)(short)(&DAT_800104ac)[(*param_1 & 0x3fff) + 0x1000]);
  gte_ldsv_((int)sVar1,iVar8,iVar10);
  psVar7 = &DAT_800104ac + (*param_1 & 0x3fff);
  iVar11 = (int)*psVar7;
  gte_gpf0_b(0);
  psVar4 = &DAT_800104ac + (param_1[1] & 0x3fff) + 0x1000;
  iVar6 = (int)*psVar4;
  read_mt(psVar3,psVar4,psVar5);
  gte_ldIR0(iVar6);
  gte_ldsv_(iVar8,iVar10,(int)(short)(&DAT_800104ac)[(*param_1 & 0x3fff) + 0x1000]);
  sVar2 = (short)((uint)psVar3 >> 0x10);
  param_2[2] = sVar2;
  gte_gpf0_b(0);
  param_2[3] = (short)((uint)psVar4 >> 0x10);
  param_2[4] = (short)((uint)psVar5 >> 0x10);
  read_mt(0x800104ac,iVar6,(int)psVar3 >> 0x10);
  gte_ldIR0((int)sVar1);
  gte_ldIR1(iVar10);
  gte_ldIR2(iVar8);
  param_2[8] = sVar2 >> 0xf;
  gte_gpf0_b(0);
  iVar8 = iVar6 >> 0xe;
  param_2[5] = (short)(-iVar11 >> 2);
  iVar9 = gte_stMAC1();
  iVar10 = gte_stMAC2();
  gte_ldIR0(iVar11);
  gte_ldsv_(iVar9 >> 0xe,0xfffe0004,iVar8);
  gte_gpf0(0);
  read_mt(0xfffe0004,iVar8,psVar7);
  gte_ldIR0(iVar11);
  gte_ldIR1(iVar10 >> 0xe);
  param_2[1] = 0x7ffc;
  gte_gpf0_b(0);
  param_2[6] = (short)((uint)(iVar8 - iVar9) >> 0x10);
  param_2[7] = (short)((uint)(iVar10 + (int)psVar7) >> 0x10);
  iVar8 = gte_stMAC1();
  *param_2 = (short)((uint)(iVar6 + iVar8) >> 0x10);
  return;
}



/* 800308f0 */
/* upstream candidate. invokes gte_gpf0, gte_gpf0_b, gte_ldIR0, gte_ldIR1, gte_ldIR2, gte_ldsv_, gte_stMAC1, gte_stMAC2, read_mt */


void resident_rot_matrix_yxz_t_800308f0(ushort *param_1,undefined2 *param_2)

{
  short sVar1;
  short sVar2;
  short *psVar3;
  short *psVar4;
  short *psVar5;
  int iVar6;
  short *psVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  psVar5 = &DAT_800104ac + (param_1[1] & 0x3fff);
  psVar3 = &DAT_800104ac + (param_1[2] & 0x3fff);
  iVar10 = (int)(short)(&DAT_800104ac)[(param_1[2] & 0x3fff) + 0x1000];
  sVar1 = *psVar5;
  iVar8 = (int)*psVar3;
  gte_ldIR0((int)(short)(&DAT_800104ac)[(*param_1 & 0x3fff) + 0x1000]);
  gte_ldsv_((int)sVar1,iVar8,iVar10);
  psVar7 = &DAT_800104ac + (*param_1 & 0x3fff);
  iVar11 = (int)*psVar7;
  gte_gpf0_b(0);
  psVar4 = &DAT_800104ac + (param_1[1] & 0x3fff) + 0x1000;
  iVar6 = (int)*psVar4;
  read_mt(psVar3,psVar4,psVar5);
  gte_ldIR0(iVar6);
  gte_ldsv_(iVar8,iVar10,(int)(short)(&DAT_800104ac)[(*param_1 & 0x3fff) + 0x1000]);
  sVar2 = (short)((uint)psVar3 >> 0x10);
  param_2[6] = sVar2;
  gte_gpf0_b(0);
  param_2[1] = (short)((uint)psVar4 >> 0x10);
  param_2[4] = (short)((uint)psVar5 >> 0x10);
  read_mt(0x800104ac,iVar6,(int)psVar3 >> 0x10);
  gte_ldIR0((int)sVar1);
  gte_ldIR1(iVar10);
  gte_ldIR2(iVar8);
  param_2[8] = sVar2 >> 0xf;
  gte_gpf0_b(0);
  iVar8 = iVar6 >> 0xe;
  param_2[7] = (short)(-iVar11 >> 2);
  iVar9 = gte_stMAC1();
  iVar10 = gte_stMAC2();
  gte_ldIR0(iVar11);
  gte_ldsv_(iVar9 >> 0xe,0xfffe0004,iVar8);
  gte_gpf0(0);
  read_mt(0xfffe0004,iVar8,psVar7);
  gte_ldIR0(iVar11);
  gte_ldIR1(iVar10 >> 0xe);
  param_2[3] = 0x7ffc;
  gte_gpf0_b(0);
  param_2[2] = (short)((uint)(iVar8 - iVar9) >> 0x10);
  param_2[5] = (short)((uint)(iVar10 + (int)psVar7) >> 0x10);
  iVar8 = gte_stMAC1();
  *param_2 = (short)((uint)(iVar6 + iVar8) >> 0x10);
  return;
}



/* 80030a68 */
/* upstream candidate. invokes gte_gpf0, gte_gpf0_b, gte_ldIR0, gte_ldIR1, gte_ldIR2, gte_ldsv_, gte_stMAC1, gte_stMAC2, read_mt */


void resident_rot_matrix_yxz_14_80030a68(ushort *param_1,undefined2 *param_2)

{
  short sVar1;
  short sVar2;
  short *psVar3;
  short *psVar4;
  int iVar5;
  short *psVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  
  psVar6 = &DAT_800104ac + (param_1[1] & 0x3fff);
  psVar3 = &DAT_800104ac + (param_1[2] & 0x3fff);
  iVar12 = (int)(short)(&DAT_800104ac)[(*param_1 & 0x3fff) + 0x1000];
  iVar11 = (int)(short)(&DAT_800104ac)[(param_1[2] & 0x3fff) + 0x1000];
  sVar1 = *psVar6;
  iVar9 = (int)*psVar3;
  gte_ldIR0(iVar12);
  gte_ldsv_((int)sVar1,iVar9,iVar11);
  sVar2 = (&DAT_800104ac)[*param_1 & 0x3fff];
  gte_gpf0_b(0);
  psVar4 = &DAT_800104ac + (param_1[1] & 0x3fff) + 0x1000;
  iVar8 = (int)*psVar4;
  read_mt(psVar3,psVar4,psVar6);
  gte_ldIR0(iVar8);
  gte_ldsv_(iVar9,iVar11,iVar12);
  param_2[2] = (short)((int)psVar3 >> 0xe);
  gte_gpf0_b(0);
  param_2[3] = (short)((int)psVar4 >> 0xe);
  param_2[4] = (short)((int)psVar6 >> 0xe);
  read_mt(iVar12,iVar8,(int)psVar3 >> 0xe);
  gte_ldIR0((int)sVar1);
  gte_ldIR1(iVar11);
  gte_ldIR2(iVar9);
  param_2[8] = (short)((int)psVar3 >> 0x1c);
  gte_gpf0_b(0);
  iVar5 = iVar8 >> 0xe;
  param_2[5] = -sVar2;
  iVar11 = iVar12 >> 0xe;
  iVar10 = gte_stMAC1();
  iVar7 = gte_stMAC2();
  gte_ldIR0((int)sVar2);
  gte_ldsv_(iVar10 >> 0xe,iVar11,iVar5);
  gte_gpf0(0);
  read_mt(iVar11,iVar5,iVar9);
  gte_ldIR0((int)sVar2);
  gte_ldIR1(iVar7 >> 0xe);
  param_2[1] = (short)(iVar11 - iVar12 >> 0xe);
  gte_gpf0_b(0);
  param_2[6] = (short)(iVar5 - iVar10 >> 0xe);
  param_2[7] = (short)(iVar7 + iVar9 >> 0xe);
  iVar11 = gte_stMAC1();
  *param_2 = (short)(iVar8 + iVar11 >> 0xe);
  return;
}



/* 80030bdc */
/* upstream candidate. invokes gte_gpf0, gte_gpf0_b, gte_ldIR0, gte_ldIR1, gte_ldIR2, gte_ldsv_, gte_stMAC1, gte_stMAC2, read_mt */


void resident_rot_matrix_xzy_14_80030bdc(ushort *param_1,undefined2 *param_2)

{
  short sVar1;
  short sVar2;
  short *psVar3;
  int iVar4;
  short *psVar5;
  short *psVar6;
  short *psVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  psVar6 = &DAT_800104ac + (param_1[1] & 0x3fff) + 0x1000;
  psVar3 = &DAT_800104ac + (param_1[1] & 0x3fff);
  iVar9 = (int)(short)(&DAT_800104ac)[(*param_1 & 0x3fff) + 0x1000];
  iVar10 = (int)*psVar6;
  iVar11 = (int)*psVar3;
  sVar1 = (&DAT_800104ac)[param_1[2] & 0x3fff];
  gte_ldIR0(iVar9);
  gte_ldsv_((int)sVar1,iVar11,iVar10);
  psVar7 = &DAT_800104ac + (*param_1 & 0x3fff);
  sVar2 = *psVar7;
  gte_gpf0_b(0);
  psVar5 = &DAT_800104ac + (param_1[2] & 0x3fff) + 0x1000;
  read_mt(psVar3,psVar5,psVar7);
  gte_ldIR0((int)*psVar5);
  gte_ldsv_(iVar9,iVar10,iVar11);
  iVar4 = -(int)psVar3 >> 0xe;
  param_2[1] = (short)iVar4;
  gte_gpf0_b(0);
  param_2[6] = (short)(-(int)psVar5 >> 0xe);
  param_2[7] = sVar2;
  read_mt(iVar4,psVar6,iVar9);
  gte_ldIR0((int)sVar1);
  gte_ldIR1(iVar10);
  gte_ldIR2(iVar11);
  param_2[8] = (short)((int)psVar7 >> 0xe);
  gte_gpf0_b(0);
  iVar8 = (int)psVar6 >> 0xe;
  param_2[4] = (short)(-(int)psVar3 >> 0x1c);
  iVar11 = gte_stMAC2();
  iVar4 = gte_stMAC1();
  iVar10 = iVar11 >> 0xe;
  gte_ldIR0((int)sVar2);
  gte_ldsv_(iVar9 >> 0xe,iVar8,iVar10);
  gte_gpf0(0);
  read_mt(iVar8,0x800104ac,iVar10);
  gte_ldIR0((int)sVar2);
  gte_ldIR1(iVar4 >> 0xe);
  *param_2 = (short)((int)psVar6 - iVar10 >> 0xe);
  gte_gpf0_b(0);
  param_2[3] = (short)(iVar4 + iVar8 >> 0xe);
  param_2[5] = (short)(iVar11 + 0x7ffefb54 >> 0xe);
  iVar4 = gte_stMAC1();
  param_2[2] = (short)(iVar9 + iVar4 >> 0xe);
  return;
}



/* 80030d54 */
/* upstream candidate. invokes trap */


int resident_ratan2_80030d54(int param_1,int param_2)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int local_20 [8];
  
  iVar5 = 0;
  iVar4 = 0;
  local_20[0] = DAT_800234b8;
  local_20[1] = DAT_800234bc;
  local_20[2] = DAT_800234c0;
  local_20[3] = DAT_800234c4;
  local_20[4] = DAT_800234c8;
  local_20[5] = DAT_800234cc;
  local_20[6] = DAT_800234d0;
  local_20[7] = DAT_800234d4;
  if ((param_2 != 0) || (iVar3 = 0, param_1 != 0)) {
    bVar1 = param_1 < 0;
    if (bVar1) {
      iVar4 = 4;
      param_1 = -param_1;
    }
    bVar2 = param_1 < param_2;
    if (param_2 < 0) {
      iVar4 = iVar4 + 2;
      param_2 = -param_2;
      bVar1 = !bVar1;
      bVar2 = param_1 < param_2;
    }
    if (bVar2) {
      if (param_2 != 0) {
        iVar5 = (param_1 << 0xb) / param_2;
        if (param_2 == 0) {
          trap(0x1c00);
        }
        if ((param_2 == -1) && (param_1 << 0xb == -0x80000000)) {
          trap(0x1800);
        }
      }
    }
    else {
      if (param_2 != param_1) {
        iVar4 = iVar4 + 1;
        bVar1 = (bool)(bVar1 ^ 1);
      }
      if (param_1 != 0) {
        iVar5 = (param_2 << 0xb) / param_1;
        if (param_1 == 0) {
          trap(0x1c00);
        }
        if ((param_1 == -1) && (param_2 << 0xb == -0x80000000)) {
          trap(0x1800);
        }
      }
    }
    iVar3 = (int)(short)(&DAT_8001a4b0)[iVar5];
    if (bVar1) {
      iVar3 = -iVar3;
    }
    iVar3 = iVar3 + local_20[iVar4];
    if (0x1fff < iVar3) {
      iVar3 = iVar3 + -0x4000;
    }
  }
  return iVar3;
}



/* 80030eb8 */
/* upstream candidate. Purpose unresolved */


int resident_asin_table_80030eb8(int param_1)

{
  int iVar1;
  
  iVar1 = param_1;
  if (param_1 < 0) {
    iVar1 = -param_1;
  }
  if (0x4000 < iVar1) {
    iVar1 = 0x4000;
  }
  iVar1 = (int)*(short *)(&DAT_8001b4b4 + iVar1 * 2);
  if (param_1 < 0) {
    iVar1 = -iVar1;
  }
  return iVar1;
}



/* 80030ef8 */
/* upstream candidate. invokes ApplyMatrixLV */


void resident_rotate_by_angles_80030ef8(VECTOR *param_1,undefined4 param_2,VECTOR *param_3)

{
  MATRIX MStack_30;
  
  resident_rot_matrix_yxz_14_80030a68(param_2,&MStack_30);
  ApplyMatrixLV(&MStack_30,param_1,param_3);
  param_3->vx = param_3->vx >> 2;
  param_3->vz = param_3->vz >> 2;
  param_3->vy = param_3->vy >> 2;
  return;
}



/* 80030f64 */
/* upstream candidate. invokes ApplyRotMatrixLV, gte_SetRotMatrix */


void resident_attitude_integrate_80030f64(short *param_1,short *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  int iVar5;
  short sVar6;
  VECTOR *_3;
  MATRIX *r0;
  VECTOR *_3_00;
  short *psVar7;
  short sVar8;
  undefined *puVar9;
  undefined auStack_98 [16];
  MATRIX MStack_88;
  short local_68;
  short local_66;
  short local_64;
  long local_60;
  long local_5c;
  long local_58;
  long local_54;
  long local_50;
  long local_4c;
  long local_48;
  long local_44;
  
  puVar9 = auStack_98;
  local_60 = DAT_800234d8;
  local_5c = DAT_800234dc;
  local_58 = DAT_800234e0;
  local_54 = DAT_800234e4;
  local_50 = DAT_800234e8;
  local_4c = DAT_800234ec;
  local_48 = DAT_800234f0;
  local_44 = DAT_800234f4;
  local_68 = *param_2;
  local_66 = param_2[1];
  local_64 = param_2[2];
  iVar1 = (int)*param_1;
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  if (0xf90 < iVar1) {
    iVar1 = (int)local_68;
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    if (iVar1 < 8) {
      local_68 = local_68 << 1;
    }
  }
  iVar1 = (int)*param_1;
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  if (0xf88 < iVar1) {
    iVar1 = (int)local_66;
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    if (iVar1 < 8) {
      local_66 = local_66 << 1;
    }
  }
  iVar1 = (int)*param_1;
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  if (0xfc8 < iVar1) {
    iVar1 = (int)local_68;
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    if (iVar1 < 0xc) {
      local_68 = local_68 << 1;
    }
  }
  iVar1 = (int)*param_1;
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  if (0xfc0 < iVar1) {
    iVar1 = (int)local_66;
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    if (iVar1 < 0xc) {
      local_66 = local_66 << 1;
    }
  }
  iVar1 = (int)*param_1;
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  if (0xfe0 < iVar1) {
    iVar1 = (int)local_68;
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    if (iVar1 < 0x10) {
      local_68 = local_68 << 1;
    }
  }
  iVar1 = (int)*param_1;
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  if (0xfda < iVar1) {
    iVar1 = (int)local_66;
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    if (iVar1 < 0x10) {
      local_66 = local_66 << 1;
    }
  }
  psVar7 = &local_68;
  resident_rot_matrix_yxz_14_80030a68(psVar7,&MStack_88);
  r0 = &MStack_88;
  gte_SetRotMatrix(r0);
  _3 = (VECTOR *)(puVar9 + 0x58);
  ApplyRotMatrixLV((VECTOR *)(puVar9 + 0x38),_3);
  _3_00 = (VECTOR *)(puVar9 + 0x68);
  ApplyRotMatrixLV((VECTOR *)(puVar9 + 0x48),_3_00);
  resident_rot_matrix_yxz_14_80030a68(param_1,r0);
  gte_SetRotMatrix(r0);
  ApplyRotMatrixLV(_3,_3);
  ApplyRotMatrixLV(_3_00,_3_00);
  *(int *)(puVar9 + 0x68) = *(int *)(puVar9 + 0x68) >> 4;
  *(int *)(puVar9 + 0x70) = *(int *)(puVar9 + 0x70) >> 4;
  *(int *)(puVar9 + 0x6c) = *(int *)(puVar9 + 0x6c) >> 4;
  iVar2 = resident_asin_table_80030eb8(-*(int *)(puVar9 + 0x5c) >> 4);
  iVar3 = resident_ratan2_80030d54(-*(int *)(puVar9 + 0x58),*(undefined4 *)(puVar9 + 0x60));
  iVar1 = -iVar3;
  *(short *)(puVar9 + 0x30) = -(short)iVar2;
  *(short *)(puVar9 + 0x32) = (short)iVar3;
  *(undefined2 *)(puVar9 + 0x34) = 0;
  resident_rot_matrix_xzy_14_80030bdc(psVar7,r0);
  gte_SetRotMatrix(r0);
  ApplyRotMatrixLV(_3_00,_3_00);
  iVar5 = *(int *)(puVar9 + 0x68);
  iVar3 = *(int *)(puVar9 + 0x6c);
  *(int *)(puVar9 + 0x68) = iVar5 >> 2;
  *(int *)(puVar9 + 0x6c) = iVar3 >> 2;
  *(int *)(puVar9 + 0x70) = *(int *)(puVar9 + 0x70) >> 2;
  iVar3 = resident_ratan2_80030d54(iVar5 >> 2,-(iVar3 >> 2));
  if (0x1000 < iVar2) {
    iVar2 = 0x2000 - iVar2;
    iVar1 = iVar1 + 0x2000;
    iVar3 = iVar3 + 0x2000;
  }
  sVar8 = (short)iVar2;
  if (iVar2 < -0x1000) {
    sVar8 = -0x2000 - sVar8;
    iVar1 = iVar1 + 0x2000;
    iVar3 = iVar3 + 0x2000;
  }
  if (0x1fff < iVar1) {
    iVar1 = iVar1 + -0x4000;
  }
  sVar6 = (short)iVar1;
  if (iVar1 < -0x2000) {
    sVar6 = sVar6 + 0x4000;
  }
  if (0x1fff < iVar3) {
    iVar3 = iVar3 + -0x4000;
  }
  sVar4 = (short)iVar3;
  if (iVar3 < -0x2000) {
    sVar4 = sVar4 + 0x4000;
  }
  *param_1 = sVar8;
  param_1[1] = sVar6;
  param_1[2] = sVar4;
  return;
}



/* 800313a8 */
/* upstream candidate. invokes ApplyRotMatrixLV, gte_SetRotMatrix */


void resident_attitude_integrate_to_800313a8(short *param_1,short *param_2,short *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  int iVar5;
  short sVar6;
  VECTOR *_3;
  MATRIX *r0;
  VECTOR *_3_00;
  short *psVar7;
  short sVar8;
  undefined *puVar9;
  undefined auStack_98 [16];
  MATRIX MStack_88;
  short local_68;
  short local_66;
  short local_64;
  long local_60;
  long local_5c;
  long local_58;
  long local_54;
  long local_50;
  long local_4c;
  long local_48;
  long local_44;
  
  puVar9 = auStack_98;
  local_60 = DAT_800234d8;
  local_5c = DAT_800234dc;
  local_58 = DAT_800234e0;
  local_54 = DAT_800234e4;
  local_50 = DAT_800234e8;
  local_4c = DAT_800234ec;
  local_48 = DAT_800234f0;
  local_44 = DAT_800234f4;
  local_68 = *param_2;
  local_66 = param_2[1];
  local_64 = param_2[2];
  iVar1 = (int)*param_1;
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  if (0xf90 < iVar1) {
    iVar1 = (int)local_68;
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    if (iVar1 < 8) {
      local_68 = local_68 << 1;
    }
  }
  iVar1 = (int)*param_1;
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  if (0xf88 < iVar1) {
    iVar1 = (int)local_66;
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    if (iVar1 < 8) {
      local_66 = local_66 << 1;
    }
  }
  iVar1 = (int)*param_1;
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  if (0xfc8 < iVar1) {
    iVar1 = (int)local_68;
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    if (iVar1 < 0xc) {
      local_68 = local_68 << 1;
    }
  }
  iVar1 = (int)*param_1;
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  if (0xfc0 < iVar1) {
    iVar1 = (int)local_66;
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    if (iVar1 < 0xc) {
      local_66 = local_66 << 1;
    }
  }
  iVar1 = (int)*param_1;
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  if (0xfe0 < iVar1) {
    iVar1 = (int)local_68;
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    if (iVar1 < 0x10) {
      local_68 = local_68 << 1;
    }
  }
  iVar1 = (int)*param_1;
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  if (0xfda < iVar1) {
    iVar1 = (int)local_66;
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    if (iVar1 < 0x10) {
      local_66 = local_66 << 1;
    }
  }
  psVar7 = &local_68;
  resident_rot_matrix_yxz_14_80030a68(psVar7,&MStack_88);
  r0 = &MStack_88;
  gte_SetRotMatrix(r0);
  _3 = (VECTOR *)(puVar9 + 0x58);
  ApplyRotMatrixLV((VECTOR *)(puVar9 + 0x38),_3);
  _3_00 = (VECTOR *)(puVar9 + 0x68);
  ApplyRotMatrixLV((VECTOR *)(puVar9 + 0x48),_3_00);
  resident_rot_matrix_yxz_14_80030a68(param_1,r0);
  gte_SetRotMatrix(r0);
  ApplyRotMatrixLV(_3,_3);
  ApplyRotMatrixLV(_3_00,_3_00);
  *(int *)(puVar9 + 0x68) = *(int *)(puVar9 + 0x68) >> 4;
  *(int *)(puVar9 + 0x70) = *(int *)(puVar9 + 0x70) >> 4;
  *(int *)(puVar9 + 0x6c) = *(int *)(puVar9 + 0x6c) >> 4;
  iVar2 = resident_asin_table_80030eb8(-*(int *)(puVar9 + 0x5c) >> 4);
  iVar3 = resident_ratan2_80030d54(-*(int *)(puVar9 + 0x58),*(undefined4 *)(puVar9 + 0x60));
  iVar1 = -iVar3;
  *(short *)(puVar9 + 0x30) = -(short)iVar2;
  *(short *)(puVar9 + 0x32) = (short)iVar3;
  *(undefined2 *)(puVar9 + 0x34) = 0;
  resident_rot_matrix_xzy_14_80030bdc(psVar7,r0);
  gte_SetRotMatrix(r0);
  ApplyRotMatrixLV(_3_00,_3_00);
  iVar5 = *(int *)(puVar9 + 0x68);
  iVar3 = *(int *)(puVar9 + 0x6c);
  *(int *)(puVar9 + 0x68) = iVar5 >> 2;
  *(int *)(puVar9 + 0x6c) = iVar3 >> 2;
  *(int *)(puVar9 + 0x70) = *(int *)(puVar9 + 0x70) >> 2;
  iVar3 = resident_ratan2_80030d54(iVar5 >> 2,-(iVar3 >> 2));
  if (0x1000 < iVar2) {
    iVar2 = 0x2000 - iVar2;
    iVar1 = iVar1 + 0x2000;
    iVar3 = iVar3 + 0x2000;
  }
  sVar8 = (short)iVar2;
  if (iVar2 < -0x1000) {
    sVar8 = -0x2000 - sVar8;
    iVar1 = iVar1 + 0x2000;
    iVar3 = iVar3 + 0x2000;
  }
  if (0x1fff < iVar1) {
    iVar1 = iVar1 + -0x4000;
  }
  sVar6 = (short)iVar1;
  if (iVar1 < -0x2000) {
    sVar6 = sVar6 + 0x4000;
  }
  if (0x1fff < iVar3) {
    iVar3 = iVar3 + -0x4000;
  }
  sVar4 = (short)iVar3;
  if (iVar3 < -0x2000) {
    sVar4 = sVar4 + 0x4000;
  }
  *param_3 = sVar8;
  param_3[1] = sVar6;
  param_3[2] = sVar4;
  return;
}



/* 800317f0 */
/* upstream candidate. invokes ApplyRotMatrixLV, gte_SetRotMatrix */


int resident_aim_angles_800317f0(int *param_1,int *param_2,undefined2 *param_3)

{
  undefined2 uVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  int iVar10;
  undefined *puVar11;
  undefined auStack_60 [16];
  MATRIX MStack_50;
  
  puVar11 = auStack_60;
  resident_rot_matrix_yxz_t_800308f0(param_1 + 4,&MStack_50);
  gte_SetRotMatrix(&MStack_50);
  iVar7 = *param_1 - *param_2 >> 0xc;
  iVar8 = param_1[1] - param_2[1] >> 0xc;
  iVar6 = param_1[2] - param_2[2] >> 0xc;
  iVar3 = iVar7;
  if (iVar7 < 0) {
    iVar3 = -iVar7;
  }
  iVar4 = iVar8;
  if (iVar8 < 0) {
    iVar4 = -iVar8;
  }
  iVar5 = iVar6;
  if (iVar6 < 0) {
    iVar5 = -iVar6;
  }
  iVar10 = 0x100000;
  if (iVar3 + iVar4 + iVar5 < 0xb000) {
    iVar10 = resident_length3_80083f40(iVar7,iVar8,iVar6);
  }
  *(int *)(puVar11 + 0x30) = iVar7;
  *(int *)(puVar11 + 0x34) = iVar8;
  *(int *)(puVar11 + 0x38) = iVar6;
  ApplyRotMatrixLV((VECTOR *)(puVar11 + 0x30),(VECTOR *)(puVar11 + 0x30));
  iVar7 = *(int *)(puVar11 + 0x30);
  uVar9 = *(undefined4 *)(puVar11 + 0x34);
  iVar6 = *(int *)(puVar11 + 0x38);
  iVar3 = iVar7;
  if (iVar7 < 0) {
    iVar3 = -iVar7;
  }
  iVar8 = iVar6;
  if (iVar6 < 0) {
    iVar8 = -iVar6;
  }
  iVar4 = 0x100000;
  if (iVar3 + iVar8 < 0x58000) {
    iVar5 = 3;
    if (iVar3 + iVar8 < 0xb000) {
      iVar5 = 0;
    }
    iVar4 = resident_length3_80083f40(iVar7 >> iVar5,0,iVar6 >> iVar5);
    iVar4 = iVar4 << iVar5;
  }
  uVar1 = resident_ratan2_80030d54(uVar9,iVar4);
  *param_3 = uVar1;
  sVar2 = resident_ratan2_80030d54(iVar7,-iVar6);
  param_3[1] = -sVar2;
  sVar2 = resident_ratan2_80030d54(iVar7,uVar9);
  iVar3 = (int)(short)param_3[1];
  if (iVar3 < 0) {
    iVar3 = -iVar3;
  }
  param_3[2] = -sVar2;
  if (0x1000 < iVar3) {
    iVar10 = -iVar10;
  }
  return iVar10;
}



/* 800319c8 */
/* upstream candidate. invokes ApplyRotMatrixLV, gte_SetRotMatrix */


int resident_steer_to_800319c8(int *param_1,int *param_2,undefined2 *param_3)

{
  undefined2 uVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  int iVar10;
  undefined *puVar11;
  undefined auStack_68 [16];
  MATRIX MStack_58;
  undefined2 local_28;
  undefined2 local_26;
  undefined2 local_24;
  
  puVar11 = auStack_68;
  local_28 = *(undefined2 *)(param_1 + 4);
  local_26 = *(undefined2 *)((int)param_1 + 0x12);
  local_24 = 0;
  resident_rot_matrix_yxz_t_800308f0(&local_28,&MStack_58);
  gte_SetRotMatrix(&MStack_58);
  iVar7 = *param_1 - *param_2 >> 0xc;
  iVar8 = param_1[1] - param_2[1] >> 0xc;
  iVar6 = param_1[2] - param_2[2] >> 0xc;
  iVar3 = iVar7;
  if (iVar7 < 0) {
    iVar3 = -iVar7;
  }
  iVar4 = iVar8;
  if (iVar8 < 0) {
    iVar4 = -iVar8;
  }
  iVar5 = iVar6;
  if (iVar6 < 0) {
    iVar5 = -iVar6;
  }
  iVar10 = 0x100000;
  if (iVar3 + iVar4 + iVar5 < 0xb000) {
    iVar10 = resident_length3_80083f40(iVar7,iVar8,iVar6);
  }
  *(int *)(puVar11 + 0x30) = iVar7;
  *(int *)(puVar11 + 0x34) = iVar8;
  *(int *)(puVar11 + 0x38) = iVar6;
  ApplyRotMatrixLV((VECTOR *)(puVar11 + 0x30),(VECTOR *)(puVar11 + 0x30));
  iVar7 = *(int *)(puVar11 + 0x30);
  uVar9 = *(undefined4 *)(puVar11 + 0x34);
  iVar6 = *(int *)(puVar11 + 0x38);
  iVar3 = iVar7;
  if (iVar7 < 0) {
    iVar3 = -iVar7;
  }
  iVar8 = iVar6;
  if (iVar6 < 0) {
    iVar8 = -iVar6;
  }
  iVar4 = 0x100000;
  if (iVar3 + iVar8 < 0x58000) {
    iVar5 = 3;
    if (iVar3 + iVar8 < 0xb000) {
      iVar5 = 0;
    }
    iVar4 = resident_length3_80083f40(iVar7 >> iVar5,0,iVar6 >> iVar5);
    iVar4 = iVar4 << iVar5;
  }
  uVar1 = resident_ratan2_80030d54(uVar9,iVar4);
  *param_3 = uVar1;
  sVar2 = resident_ratan2_80030d54(iVar7,-iVar6);
  param_3[1] = -sVar2;
  sVar2 = resident_ratan2_80030d54(iVar7,uVar9);
  iVar3 = (int)(short)param_3[1];
  if (iVar3 < 0) {
    iVar3 = -iVar3;
  }
  param_3[2] = -sVar2;
  if (0x1000 < iVar3) {
    iVar10 = -iVar10;
  }
  return iVar10;
}



/* 80031bb4 */
/* upstream candidate. Purpose unresolved */


void resident_vec_to_angles_80031bb4(int *param_1,short *param_2)

{
  int iVar1;
  int iVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  short sVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  
  iVar8 = *param_1;
  iVar9 = param_1[2];
  iVar10 = param_1[1];
  iVar2 = iVar8;
  if (iVar8 < 0) {
    iVar2 = -iVar8;
  }
  iVar1 = iVar9;
  if (iVar9 < 0) {
    iVar1 = -iVar9;
  }
  if (iVar2 + iVar1 < 0xb0000) {
    iVar7 = 0;
    iVar4 = iVar8;
    iVar5 = iVar9;
    if (0xb000 < iVar2 + iVar1) {
      iVar4 = iVar8 >> 4;
      iVar5 = iVar9 >> 4;
      iVar7 = 4;
    }
    iVar2 = resident_length3_80083f40(iVar4,0,iVar5);
    iVar2 = iVar2 << iVar7;
  }
  else {
    iVar2 = 0x100000;
  }
  iVar2 = resident_ratan2_80030d54(-iVar10,iVar2);
  iVar8 = resident_ratan2_80030d54(iVar8,iVar9);
  if (0x1000 < iVar2) {
    iVar2 = 0x2000 - iVar2;
    iVar8 = iVar8 + 0x2000;
  }
  sVar6 = (short)iVar2;
  if (iVar2 < -0x1000) {
    sVar6 = -0x2000 - sVar6;
    iVar8 = iVar8 + 0x2000;
  }
  if (0x1fff < iVar8) {
    iVar8 = iVar8 + -0x4000;
  }
  sVar3 = (short)iVar8;
  if (iVar8 < -0x2000) {
    sVar3 = sVar3 + 0x4000;
  }
  *param_2 = sVar6;
  param_2[1] = sVar3;
  param_2[2] = 0;
  return;
}



/* 80031cd8 */
/* upstream candidate. Purpose unresolved */


void resident_vector_angles_80031cd8(int *param_1,short *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  short sVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  
  iVar1 = param_1[1];
  iVar10 = *param_1 >> 0xc;
  iVar9 = param_1[2] >> 0xc;
  iVar3 = iVar10;
  if (iVar10 < 0) {
    iVar3 = -iVar10;
  }
  iVar2 = iVar9;
  if (iVar9 < 0) {
    iVar2 = -iVar9;
  }
  if (iVar3 + iVar2 < 0xb0000) {
    iVar8 = 0;
    iVar5 = iVar10;
    iVar6 = iVar9;
    if (0xb000 < iVar3 + iVar2) {
      iVar5 = *param_1 >> 0x10;
      iVar6 = param_1[2] >> 0x10;
      iVar8 = 4;
    }
    iVar3 = resident_length3_80083f40(iVar5,0,iVar6);
    iVar3 = iVar3 << iVar8;
  }
  else {
    iVar3 = 0x100000;
  }
  iVar3 = resident_ratan2_80030d54(-(iVar1 >> 0xc),iVar3);
  iVar1 = resident_ratan2_80030d54(iVar10,iVar9);
  if (0x1000 < iVar3) {
    iVar3 = 0x2000 - iVar3;
    iVar1 = iVar1 + 0x2000;
  }
  sVar7 = (short)iVar3;
  if (iVar3 < -0x1000) {
    sVar7 = -0x2000 - sVar7;
    iVar1 = iVar1 + 0x2000;
  }
  if (0x1fff < iVar1) {
    iVar1 = iVar1 + -0x4000;
  }
  sVar4 = (short)iVar1;
  if (iVar1 < -0x2000) {
    sVar4 = sVar4 + 0x4000;
  }
  *param_2 = sVar7;
  param_2[1] = sVar4;
  param_2[2] = 0;
  return;
}



/* 80031e08 */
/* upstream candidate. Purpose unresolved */


int resident_height_curve_80031e08(int param_1)

{
  int iVar1;
  
  iVar1 = -param_1 >> 0xc;
  if (iVar1 < 0) {
    iVar1 = 0;
  }
  if (55000 < iVar1) {
    iVar1 = 55000;
  }
  return 0x38b73 - (iVar1 * 0x7899) / 55000;
}



/* 80031e64 */
/* upstream candidate. body: FUN_80054ebc(*(undefined4 *)(iGp00000338 + param_1 * 4 + 8)); FUN_80038c28(); return; */


void resident_phase_enter_intro_80031e64(int param_1)

{
  resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + param_1 * 4 + 8));
  resident_intro_setup_80038c28();
  return;
}



/* 80031e9c */
/* listing expression. body: return; */


void resident_empty_return_80031e9c(void)

{
  return;
}



/* 80031ea4 */
/* upstream candidate. body: FUN_80054ebc(*(undefined4 *)(iGp00000338 + param_1 * 4 + 0x1d8)); FUN_80038c78(); return; */


void resident_phase_enter_16_80031ea4(int param_1)

{
  resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + param_1 * 4 + 0x1d8));
  resident_phase16_setup_80038c78();
  return;
}



/* 80031edc */
/* upstream candidate. body: FUN_800798a8(); return; */


/* Possible op_vnew.obj/__builtin_vec_new
   Possible op_vdel.obj/__builtin_vec_delete */

void resident_phase_leave_64_80031edc(void)

{
  resident_view_reset_800798a8();
  return;
}



/* 80031efc */
/* upstream candidate. body: FUN_8002c71c(0); return; */


void resident_phase_enter_128_80031efc(void)

{
  resident_cd_cancel_streams_8002c71c(0);
  return;
}



/* 80031f1c */
/* listing expression. body: return; */


void resident_empty_return_80031f1c(void)

{
  return;
}



/* 80031f24 */
/* upstream candidate. body: FUN_80054ebc(*(undefined4 *)(iGp00000338 + param_1 * 4 + 0x238)); FUN_8005b654(); return; */


void resident_phase_enter_restart_80031f24(int param_1)

{
  resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + param_1 * 4 + 0x238));
  resident_restart_setup_result_8005b654();
  return;
}



/* 80031f5c */
/* listing expression. body: return; */


void resident_empty_return_80031f5c(void)

{
  return;
}



/* 80031f64 */
/* upstream candidate. body: FUN_800798a8(); FUN_80054ebc(*(undefined4 *)(iGp00000338 + param_1 * 4 + 0x218)); return; */


void resident_phase_enter_4000_80031f64(int param_1)

{
  resident_view_reset_800798a8();
  resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + param_1 * 4 + 0x218));
  return;
}



/* 80031fa0 */
/* listing expression. body: return; */


void resident_empty_return_80031fa0(void)

{
  return;
}



/* 80031fa8 */
/* upstream candidate. body: FUN_80054ebc(*(undefined4 *)(iGp00000338 + param_1 * 4 + 0x18)); return; */


void resident_phase_script_8_80031fa8(int param_1)

{
  resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + param_1 * 4 + 0x18));
  return;
}



/* 80031fd8 */
/* upstream candidate. body: FUN_80054ebc(*(undefined4 *)(iGp00000338 + param_1 * 4 + 0x1f8)); return; */


void resident_phase_script_64_80031fd8(int param_1)

{
  resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + param_1 * 4 + 0x1f8));
  return;
}



/* 80032008 */
/* listing expression. body: return; */


void resident_empty_return_80032008(void)

{
  return;
}



/* 80032010 */
/* upstream candidate. body: FUN_80054ebc(*(undefined4 *)(iGp00000338 + param_1 * 4 + 0x248)); return; */


void resident_phase_script_2000_80032010(int param_1)

{
  resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + param_1 * 4 + 0x248));
  return;
}



/* 80032040 */
/* upstream candidate. body: FUN_80054ebc(*(undefined4 *)(iGp00000338 + param_1 * 4 + 0x228)); return; */


void resident_phase_script_end_80032040(int param_1)

{
  resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + param_1 * 4 + 0x228));
  return;
}



/* 80032070 */
/* listing expression. body: return; */


void resident_empty_return_80032070(void)

{
  return;
}



/* 80032078 */
/* listing expression. body: return; */


void resident_empty_return_80032078(void)

{
  return;
}



/* 80032080 */
/* upstream candidate. invokes DecDCToutCallback */


undefined4 resident_phase_change_80032080(int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = *(int *)(iGp000002e0 + 4);
  uVar3 = *(undefined4 *)(iGp000002e0 + 8);
  if (param_1 == 8) {
    resident_empty_return_80031e9c();
  }
  if (param_1 == 0x40) {
    resident_phase_leave_64_80031edc();
  }
  if (param_1 == 0x200) {
    resident_empty_return_80031f1c();
  }
  if (param_1 == 0x2000) {
    resident_empty_return_80031f5c();
  }
  if (param_1 == 0x10000) {
    resident_empty_return_80031fa0();
  }
  if (iVar2 == 2) {
    resident_phase_enter_intro_80031e64(uVar3);
  }
  if (iVar2 == 0x10) {
    resident_phase_enter_16_80031ea4(uVar3);
  }
  if (iVar2 == 0x80) {
    resident_phase_enter_128_80031efc(uVar3);
  }
  if (iVar2 == 0x400) {
    resident_phase_enter_restart_80031f24(uVar3);
  }
  if (iVar2 == 0x4000) {
    resident_phase_enter_4000_80031f64(uVar3);
  }
  if (iVar2 == 8) {
    resident_phase_script_8_80031fa8(param_2);
  }
  if (iVar2 == 0x40) {
    resident_phase_script_64_80031fd8(param_2);
  }
  if (iVar2 == 0x200) {
    resident_empty_return_80032008(param_2);
  }
  if (iVar2 == 0x2000) {
    resident_phase_script_2000_80032010(param_2);
  }
  if (iVar2 == 0x10000) {
    resident_phase_script_end_80032040(param_2);
  }
  if (iVar2 == 0x80000) {
    resident_phase_script_end_80032040(param_2);
  }
  if (iVar2 == 0x100000) {
    resident_empty_return_80032070();
  }
  if (iVar2 == 0x200000) {
    resident_empty_return_80032078();
  }
  uVar3 = DAT_800b09d4;
  uVar1 = 0;
  if (iVar2 == 1) {
    resident_cd_reset_8002c6a8(0,0);
    uVar1 = uVar3;
  }
  uVar3 = DAT_800b0a00;
  if (iVar2 == 2) {
    uVar1 = DAT_800b09d8;
  }
  if (iVar2 == 0x10) {
    uVar1 = DAT_800b09dc;
  }
  if (iVar2 == 0x80) {
    uVar1 = DAT_800b09e0;
  }
  if (iVar2 == 0x400) {
    uVar1 = DAT_800b09e4;
  }
  if (iVar2 == 0x4000) {
    uVar1 = DAT_800b09e8;
  }
  if (iVar2 == 0x20000) {
    uVar1 = DAT_800b09ec;
  }
  if (iVar2 == 0x100000) {
    uVar1 = DAT_800b09f0;
  }
  if (iVar2 == 0x200000) {
    uVar1 = DAT_800b09f4;
  }
  if (iVar2 == 0x4000000) {
    uVar1 = DAT_800b0a0c;
  }
  if (iVar2 == 0x10000000) {
    *(short *)(iGp000002ec + 0x3ac) = *(short *)(iGp000002ec + 0x3ac) + 1;
    resident_sound_reset_8003048c();
    resident_cd_reset_8002c6a8(0,0);
    DecDCToutCallback((func *)0x0);
    uVar1 = uVar3;
  }
  uVar3 = DAT_800b09f8;
  if (iVar2 == 0x400000) {
    resident_sound_reset_8003048c();
    resident_cd_reset_8002c6a8(0,0);
    DecDCToutCallback((func *)0x0);
    uVar1 = uVar3;
  }
  uVar3 = DAT_800b09fc;
  if (iVar2 == 0x800000) {
    resident_sound_reset_8003048c();
    resident_cd_reset_8002c6a8(0,0);
    DecDCToutCallback((func *)0x0);
    uVar1 = uVar3;
  }
  uVar3 = DAT_800b0a04;
  if (iVar2 == 0x1000000) {
    resident_sound_reset_8003048c();
    resident_cd_reset_8002c6a8(0,0);
    DecDCToutCallback((func *)0x0);
    uVar1 = uVar3;
  }
  uVar3 = DAT_800b0a08;
  if (iVar2 == 0x2000000) {
    resident_sound_reset_8003048c();
    resident_cd_reset_8002c6a8(0,0);
    DecDCToutCallback((func *)0x0);
    uVar1 = uVar3;
  }
  return uVar1;
}



/* 800323f8 */
/* upstream candidate. loop */


void resident_display_buffers_alloc_recorded_800323f8(void)

{
  undefined4 uVar1;
  uint uVar2;
  uint **ppuVar3;
  int iVar4;
  int iVar5;
  
  resident_heap_set_80027538();
  iVar5 = 0;
  do {
    uVar1 = resident_mem_alloc_80027410(0x4000);
    iVar4 = iVar5 * 4;
    *(undefined4 *)(iGp000002e0 + iVar4 + 0x18) = uVar1;
    uVar1 = resident_mem_alloc_80027410(0x1b800);
    iVar5 = iVar5 + 1;
    *(undefined4 *)(iGp000002e0 + iVar4 + 0x20) = uVar1;
  } while (iVar5 < 2);
  iVar5 = 0;
  ppuVar3 = ppuGp000002e8;
  do {
    uVar2 = **ppuVar3;
    if ((~uVar2 & 0x4000) == 0) {
      **ppuVar3 = uVar2 | 0x2000;
    }
    iVar5 = iVar5 + 1;
    ppuVar3 = ppuVar3 + 1;
  } while (iVar5 < 0x40);
  resident_recorder_alloc_heap_8007db30();
  return;
}



/* 800324ac */
/* upstream candidate. loop */


void resident_display_buffers_alloc_800324ac(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  resident_heap_set_80027538();
  iVar3 = 0;
  do {
    uVar1 = resident_mem_alloc_80027410(0x4000);
    iVar2 = iVar3 * 4;
    *(undefined4 *)(iGp000002e0 + iVar2 + 0x18) = uVar1;
    uVar1 = resident_mem_alloc_80027410(0x1b800);
    iVar3 = iVar3 + 1;
    *(undefined4 *)(iGp000002e0 + iVar2 + 0x20) = uVar1;
  } while (iVar3 < 2);
  return;
}



/* 80032518 */
/* upstream candidate. switch dispatch */


void resident_mission_view_limits_80032518(undefined4 param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)puGp000002e0[10];
  switch(param_1) {
  case 6:
    puGp000002e0[0xa8] = 0x80000001;
    puGp000002e0[0xa9] = 0x7fffffff;
    puGp000002e0[0xaa] = 0x80000001;
    puGp000002e0[0xab] = 0;
    puGp000002e0[0xac] = 0x80000001;
    puGp000002e0[0xad] = 0x7fffffff;
    *puGp000002e0 = *puGp000002e0 | 0x18;
    puVar1[0x1f] = 0x80000001;
    puVar1[0x20] = 0xff6e0000;
    puVar1[0x21] = 0x80000001;
    puVar1[0x23] = 0x7fffffff;
    puVar1[0x24] = 0xffef8000;
    puVar1[0x25] = 0x7fffffff;
    return;
  default:
    puVar1[0x1f] = 0x80000001;
    puVar1[0x20] = 0x80000001;
    puVar1[0x21] = 0x80000001;
    puVar1[0x23] = 0x7fffffff;
    puVar1[0x24] = 0;
    puVar1[0x25] = 0x7fffffff;
    puGp000002e0[0xa8] = 0x80000001;
    puGp000002e0[0xa9] = 0x7fffffff;
    puGp000002e0[0xaa] = 0x80000001;
    puGp000002e0[0xab] = 0x7fffffff;
    puGp000002e0[0xac] = 0x80000001;
    puGp000002e0[0xad] = 0x7fffffff;
    return;
  case 0x20:
  case 0x2f:
  case 0x35:
    puGp000002e0[0xaa] = 0xff48a000;
    puGp000002e0[0xa8] = 0x80000001;
    puGp000002e0[0xa9] = 0x7fffffff;
    puGp000002e0[0xab] = 0x1770000;
    puGp000002e0[0xac] = 0x80000001;
    puGp000002e0[0xad] = 0x7fffffff;
    *puGp000002e0 = *puGp000002e0 | 0x10;
    puVar1[0x1f] = 0xde96e000;
    puVar1[0x20] = 0xff5d4000;
    puVar1[0x21] = 0xea906000;
    puVar1[0x23] = 0x56f0000;
    puVar1[0x24] = 0xffef8000;
    puVar1[0x25] = 0x11764000;
    return;
  case 0x2a:
  case 0x3a:
    puGp000002e0[0xa8] = 0x80000001;
    puGp000002e0[0xa9] = 0x7fffffff;
    puGp000002e0[0xaa] = 0x80000001;
    puGp000002e0[0xab] = 0x7fffffff;
    puGp000002e0[0xac] = 0x80000001;
    puGp000002e0[0xad] = 0x7fffffff;
    puVar1[0x1f] = 0x80000001;
    puVar1[0x20] = 0x80000001;
    puVar1[0x21] = 0x80000001;
    puVar1[0x23] = 0x7fffffff;
    puVar1[0x24] = 0x7fffffff;
    puVar1[0x25] = 0x7fffffff;
    *puVar1 = *puVar1 | 0x1000;
    *puGp000002e0 = *puGp000002e0 | 0x300;
    return;
  case 0x37:
    puGp000002e0[0xaa] = 0xff48a000;
    puGp000002e0[0xa8] = 0x80000001;
    puGp000002e0[0xa9] = 0x7fffffff;
    puGp000002e0[0xab] = 0x1770000;
    puGp000002e0[0xac] = 0x80000001;
    puGp000002e0[0xad] = 0x7fffffff;
    *puGp000002e0 = *puGp000002e0 | 0x10;
    puVar1[0x1f] = 0x80000001;
    puVar1[0x20] = 0xff5d4000;
    puVar1[0x21] = 0x80000001;
    puVar1[0x23] = 0x7fffffff;
    puVar1[0x24] = 0xffef8000;
    puVar1[0x25] = 0x7fffffff;
    return;
  }
}



/* 800325ac */
/* existing catalogue symbol. Purpose unresolved */


void switchD_80032544::caseD_20(void)

{
  int in_t4;
  
  puGp000002e0[0xaa] = 0xff48a000;
  puGp000002e0[0xa8] = 0x80000001;
  puGp000002e0[0xa9] = 0x7fffffff;
  puGp000002e0[0xab] = 0x1770000;
  puGp000002e0[0xac] = 0x80000001;
  puGp000002e0[0xad] = 0x7fffffff;
  *puGp000002e0 = *puGp000002e0 | 0x10;
  *(undefined4 *)(in_t4 + 0x7c) = 0xde96e000;
  *(undefined4 *)(in_t4 + 0x80) = 0xff5d4000;
  *(undefined4 *)(in_t4 + 0x84) = 0xea906000;
  *(undefined4 *)(in_t4 + 0x8c) = 0x56f0000;
  *(undefined4 *)(in_t4 + 0x90) = 0xffef8000;
  *(undefined4 *)(in_t4 + 0x94) = 0x11764000;
  return;
}



/* 80032638 */
/* existing catalogue symbol. Purpose unresolved */


void switchD_80032544::caseD_37(void)

{
  int in_t4;
  
  puGp000002e0[0xaa] = 0xff48a000;
  puGp000002e0[0xa8] = 0x80000001;
  puGp000002e0[0xa9] = 0x7fffffff;
  puGp000002e0[0xab] = 0x1770000;
  puGp000002e0[0xac] = 0x80000001;
  puGp000002e0[0xad] = 0x7fffffff;
  *puGp000002e0 = *puGp000002e0 | 0x10;
  *(undefined4 *)(in_t4 + 0x7c) = 0x80000001;
  *(undefined4 *)(in_t4 + 0x80) = 0xff5d4000;
  *(undefined4 *)(in_t4 + 0x84) = 0x80000001;
  *(undefined4 *)(in_t4 + 0x8c) = 0x7fffffff;
  *(undefined4 *)(in_t4 + 0x90) = 0xffef8000;
  *(undefined4 *)(in_t4 + 0x94) = 0x7fffffff;
  return;
}



/* 800326a8 */
/* existing catalogue symbol. Purpose unresolved */


void switchD_80032544::caseD_2a(void)

{
  uint *in_t4;
  
  puGp000002e0[0xa8] = 0x80000001;
  puGp000002e0[0xa9] = 0x7fffffff;
  puGp000002e0[0xaa] = 0x80000001;
  puGp000002e0[0xab] = 0x7fffffff;
  puGp000002e0[0xac] = 0x80000001;
  puGp000002e0[0xad] = 0x7fffffff;
  in_t4[0x1f] = 0x80000001;
  in_t4[0x20] = 0x80000001;
  in_t4[0x21] = 0x80000001;
  in_t4[0x23] = 0x7fffffff;
  in_t4[0x24] = 0x7fffffff;
  in_t4[0x25] = 0x7fffffff;
  *in_t4 = *in_t4 | 0x1000;
  *puGp000002e0 = *puGp000002e0 | 0x300;
  return;
}



/* 8003270c */
/* existing catalogue symbol. Purpose unresolved */


void switchD_80032544::caseD_7(void)

{
  int in_t4;
  
  *(undefined4 *)(in_t4 + 0x7c) = 0x80000001;
  *(undefined4 *)(in_t4 + 0x80) = 0x80000001;
  *(undefined4 *)(in_t4 + 0x84) = 0x80000001;
  *(undefined4 *)(in_t4 + 0x8c) = 0x7fffffff;
  *(undefined4 *)(in_t4 + 0x90) = 0;
  *(undefined4 *)(in_t4 + 0x94) = 0x7fffffff;
  *(undefined4 *)(iGp000002e0 + 0x2a0) = 0x80000001;
  *(undefined4 *)(iGp000002e0 + 0x2a4) = 0x7fffffff;
  *(undefined4 *)(iGp000002e0 + 0x2a8) = 0x80000001;
  *(undefined4 *)(iGp000002e0 + 0x2ac) = 0x7fffffff;
  *(undefined4 *)(iGp000002e0 + 0x2b0) = 0x80000001;
  *(undefined4 *)(iGp000002e0 + 0x2b4) = 0x7fffffff;
  return;
}



/* 80032754 */
/* upstream candidate. loop / invokes ApplyMatrixSV, RotMatrixYXZ */


/* WARNING: Removing unreachable block (ram,0x80032bf8) */
/* WARNING: Removing unreachable block (ram,0x80032bfc) */
/* WARNING: Removing unreachable block (ram,0x80032c48) */

void resident_mission_init_80032754(void)

{
  undefined uVar1;
  undefined uVar2;
  undefined2 uVar3;
  short sVar4;
  uint *puVar5;
  undefined4 *puVar6;
  int iVar7;
  uint *puVar8;
  int *piVar9;
  uint *puVar10;
  uint uVar11;
  uint *puVar12;
  undefined4 *puVar13;
  uint **ppuVar14;
  undefined4 uVar15;
  undefined4 uVar16;
  uint uVar17;
  undefined4 uVar18;
  uint uVar19;
  int iVar20;
  int iVar21;
  SVECTOR *_3;
  SVECTOR SStack_70;
  SVECTOR SStack_68;
  MATRIX MStack_60;
  uint auStack_40 [5];
  undefined auStack_2c [20];
  
  if (*(short *)(puGp000002ec + 0xeb) == 0) {
    resident_loading_frame_800357c0();
  }
  puGp000002d4[5] = 2;
  puGp000002d4[1] = 0;
  *puGp000002d4 = *puGp000002d4 | 5;
  *puGp000002ec = *puGp000002ec | 0x10000000;
  *(uint *)(iGp000002dc + 0x70) = puGp000002ec[0xec];
  *(uint *)(iGp000002dc + 0x74) = puGp000002ec[0xed];
  resident_entry_800a8194(0);
  resident_heap_set_80027538(*(undefined4 *)(iGp000002dc + 0x5c));
  puGp000002e0 = (undefined4 *)resident_mem_alloc_80027410(700);
  puVar13 = puGp000002e0 + 0x91;
  *puGp000002e0 = 0;
  puGp000002e0[1] = 0;
  puGp000002e0[2] = 0;
  puGp000002e0[3] = 0;
  *(undefined2 *)(puGp000002e0 + 0xa7) = 0;
  *(undefined2 *)((int)puGp000002e0 + 0x29e) = 0;
  puGp000002e0[0xa8] = 0x80000001;
  puGp000002e0[0xa9] = 0x7fffffff;
  puGp000002e0[0xaa] = 0x80000001;
  puGp000002e0[0xab] = 0x7fffffff;
  puGp000002e0[0xac] = 0x80000001;
  puGp000002e0[0xad] = 0x7fffffff;
  puVar6 = (undefined4 *)(iGp000002dc + 0x18);
  do {
    uVar15 = puVar6[1];
    uVar16 = puVar6[2];
    uVar18 = puVar6[3];
    *puVar13 = *puVar6;
    puVar13[1] = uVar15;
    puVar13[2] = uVar16;
    puVar13[3] = uVar18;
    puVar6 = puVar6 + 4;
    puVar13 = puVar13 + 4;
  } while (puVar6 != (undefined4 *)(iGp000002dc + 0x58));
  *puVar13 = *puVar6;
  *(undefined4 *)(puGp000002e0[0x94] + 0xc) = *(undefined4 *)(iGp000002dc + 8);
  piGp000002e8 = (int *)resident_mem_alloc_80027410(0x100);
  piGp000002d8 = piGp000002e8 + 0x20;
  iVar21 = 0;
  do {
    iVar7 = resident_mem_alloc_80027410(0x58);
    iVar20 = iVar21 + 1;
    piGp000002e8[iVar21] = iVar7;
    iVar21 = iVar20;
  } while (iVar20 < 2);
  iVar21 = 2;
  do {
    iVar7 = resident_mem_alloc_80027410(0x5c);
    iVar20 = iVar21 + 1;
    piGp000002e8[iVar21] = iVar7;
    iVar21 = iVar20;
  } while (iVar20 < 0x20);
  iVar21 = 0;
  do {
    iVar7 = resident_mem_alloc_80027410(0x94);
    iVar20 = iVar21 + 1;
    piGp000002d8[iVar21] = iVar7;
    iVar21 = iVar20;
  } while (iVar20 < 0x20);
  iVar21 = 0;
  do {
    puVar6 = (undefined4 *)piGp000002e8[iVar21];
    iVar21 = iVar21 + 1;
    *puVar6 = 0;
    *(undefined *)(puVar6 + 1) = 0;
    *(undefined *)((int)puVar6 + 5) = 0;
    *(undefined2 *)((int)puVar6 + 6) = 0;
    puVar6[2] = 0;
    puVar6[3] = 0;
    puVar6[4] = 0;
    *(undefined2 *)(puVar6 + 6) = 0;
    *(undefined2 *)((int)puVar6 + 0x1a) = 0;
    *(undefined2 *)(puVar6 + 7) = 0;
  } while (iVar21 < 0x40);
  iVar21 = 0;
  piVar9 = piGp000002e8;
  do {
    iVar7 = *piVar9;
    iVar21 = iVar21 + 1;
    *(undefined4 *)(iVar7 + 0x20) = 0;
    *(undefined4 *)(iVar7 + 0x24) = 0;
    *(undefined4 *)(iVar7 + 0x28) = 0;
    *(undefined2 *)(iVar7 + 0x30) = 0;
    *(undefined2 *)(iVar7 + 0x32) = 0;
    *(undefined2 *)(iVar7 + 0x34) = 0;
    *(undefined4 *)(iVar7 + 0x38) = 0;
    *(undefined4 *)(iVar7 + 0x3c) = 0;
    *(undefined4 *)(iVar7 + 0x40) = 0;
    *(undefined2 *)(iVar7 + 0x48) = 0;
    *(undefined2 *)(iVar7 + 0x4a) = 0;
    *(undefined2 *)(iVar7 + 0x4c) = 0;
    *(undefined2 *)(iVar7 + 0x4e) = 0;
    *(undefined4 *)(iVar7 + 0x50) = 0;
    *(undefined4 *)(iVar7 + 0x54) = 0;
    piVar9 = piVar9 + 1;
  } while (iVar21 < 0x40);
  *(byte *)(*piGp000002e8 + 5) = *(byte *)(*piGp000002e8 + 5) | 1;
  puGp000002e0[10] = puGp000002e0 + 0x2e;
  resident_view_init_80077880(puGp000002e0[10],0x128,(int)*(short *)(puGp000002e0[0x91] + 0xc),
               (int)*(short *)(puGp000002e0[0x91] + 0xe),*(int *)(iGp000002dc + 0xc) + 4);
  puGp000002e0[0x12] = 0;
  puGp000002e0[0x11] = 0;
  puGp000002e0[0x10] = 0;
  puGp000002e0[0x1a] = 0;
  puGp000002e0[0x19] = 0;
  puGp000002e0[0x18] = 0;
  resident_set_geom_offset_800a7118(0,0);
  resident_set_geom_screen_800a7138((int)*(short *)(puGp000002e0[10] + 0x24));
  iVar21 = puGp000002e0[10];
  resident_depth_cue_8005e7ec((int)*(short *)(iVar21 + 0x28),(int)*(short *)(iVar21 + 0x2a),
               (int)*(short *)(iVar21 + 0x24));
  uVar15 = resident_mem_alloc_80027410(0x24);
  puGp000002e0[0xa2] = uVar15;
  resident_fog_table_8005eab8((int)*(short *)(puGp000002e0[0x91] + 0xc),(int)*(short *)(puGp000002e0[0x91] + 0xe),
               uVar15);
  puVar6 = puGp000002e0;
  SStack_70.vx = 0;
  SStack_70.vy = 0;
  SStack_70.vz = 0x1000;
  iVar21 = puGp000002e0[0x91];
  *(undefined2 *)(puGp000002e0 + 0x23) = *(undefined2 *)(iVar21 + 0x40);
  *(undefined2 *)((int)puGp000002e0 + 0x92) = *(undefined2 *)(iVar21 + 0x42);
  *(undefined2 *)(puGp000002e0 + 0x26) = *(undefined2 *)(iVar21 + 0x44);
  *(undefined2 *)((int)puGp000002e0 + 0x8e) = *(undefined2 *)(iVar21 + 0x50);
  *(undefined2 *)(puGp000002e0 + 0x25) = *(undefined2 *)(iVar21 + 0x52);
  uVar3 = *(undefined2 *)(iVar21 + 0x54);
  _3 = (SVECTOR *)(puGp000002e0 + 0x1b);
  *(undefined2 *)(puGp000002e0 + 0x24) = 0;
  *(undefined2 *)((int)puGp000002e0 + 0x96) = 0;
  *(undefined2 *)(puGp000002e0 + 0x27) = 0;
  *(undefined2 *)((int)puGp000002e0 + 0x9a) = uVar3;
  *(undefined2 *)(puGp000002e0 + 0x1b) = 0;
  *(undefined2 *)((int)puGp000002e0 + 0x6e) = 0;
  *(undefined2 *)(puGp000002e0 + 0x1c) = 0;
  *(undefined2 *)((int)puGp000002e0 + 0x72) = 0;
  *(undefined2 *)(puGp000002e0 + 0x1d) = 0;
  *(undefined2 *)((int)puGp000002e0 + 0x76) = 0;
  *(undefined2 *)(puGp000002e0 + 0x1e) = 0;
  *(undefined2 *)((int)puGp000002e0 + 0x7a) = 0;
  *(undefined2 *)(puGp000002e0 + 0x1f) = 0;
  puGp000002e0[0x2b] = (int)*(short *)(iVar21 + 0x46);
  puGp000002e0[0x2c] = (int)*(short *)(iVar21 + 0x48);
  puGp000002e0[0x2d] = (int)*(short *)(iVar21 + 0x4a);
  SStack_68.vx = *(short *)(iVar21 + 0x3c);
  SStack_68.vy = *(short *)(iVar21 + 0x3e);
  SStack_68.vz = 0;
  RotMatrixYXZ(&SStack_68,&MStack_60);
  ApplyMatrixSV(&MStack_60,&SStack_70,_3);
  SStack_68.vx = *(short *)(iVar21 + 0x4c);
  SStack_68.vy = *(short *)(iVar21 + 0x4e);
  SStack_68.vz = 0;
  RotMatrixYXZ(&SStack_68,&MStack_60);
  ApplyMatrixSV(&MStack_60,&SStack_70,(SVECTOR *)((int)puVar6 + 0x72));
  resident_hud_marks_templates_8004c6ec();
  resident_world_setup_80038b2c();
  puVar12 = &DAT_800234f8;
  puVar5 = auStack_40;
  do {
    puVar10 = puVar5;
    puVar8 = puVar12;
    uVar11 = puVar8[1];
    uVar17 = puVar8[2];
    uVar19 = puVar8[3];
    *puVar10 = *puVar8;
    puVar10[1] = uVar11;
    puVar10[2] = uVar17;
    puVar10[3] = uVar19;
    puVar12 = puVar8 + 4;
    puVar5 = puVar10 + 4;
  } while (puVar8 + 4 != (uint *)0x80023518);
  uVar1 = *(undefined *)(puVar8 + 5);
  uVar2 = *(undefined *)((int)puVar8 + 0x15);
  uVar11 = (int)puVar10 + 0x13U & 3;
  puVar12 = (uint *)(((int)puVar10 + 0x13U) - uVar11);
  *puVar12 = *puVar12 & -1 << (uVar11 + 1) * 8 | uRam80023518 >> (3 - uVar11) * 8;
  puVar10[4] = uRam80023518;
  *(undefined *)(puVar10 + 5) = uVar1;
  *(undefined *)((int)puVar10 + 0x15) = uVar2;
  iVar21 = *piGp000002e8;
  *(undefined *)(iVar21 + 4) = 0;
  *(ushort *)(iVar21 + 0x48) =
       (ushort)*(byte *)((int)auStack_40 + (int)*(short *)((int)puGp000002ec + 0x38e));
  resident_hud_setup_8003a008();
  iVar21 = 2;
  resident_trails_alloc_8007da98();
  resident_effects_setup_80084a6c();
  resident_weapons_alloc_8006c588();
  resident_player_setup_8006ce70(*piGp000002e8);
  resident_player_start_8004d794(0);
  ppuVar14 = (uint **)(piGp000002e8 + 2);
  do {
    puVar12 = *ppuVar14;
    if ((~*puVar12 & 0x4000) == 0) {
      uVar11 = (uint)*(byte *)(puVar12 + 1);
      if (((*puVar12 & 0x20) == 0) || ((~*(byte *)((int)puVar12 + 5) & 2) == 0)) {
        if ((int)(uVar11 << 2) < (int)puGp000002ec[0x40f]) {
          iVar7 = (int)((uint)*(ushort *)(*(int *)(uVar11 * 0x10 + puGp000002e0[0x94]) + 2) << 0x10)
                  >> 0x12;
          if (iVar7 < 0xf) {
            iVar7 = 0xf;
          }
          goto LAB_80032dd8;
        }
      }
      else if ((int)uVar11 < (int)puGp000002ec[0x411]) {
        iVar7 = (int)*(short *)(*(int *)(uVar11 * 4 + puGp000002e0[0x96]) + 2);
LAB_80032dd8:
        sVar4 = (short)iVar7;
        if ((*puVar12 & 0x20) == 0) {
          *(short *)((int)puVar12 + 0x4a) = *(short *)((int)puVar12 + 0x4a) + sVar4;
          *(short *)(puVar12 + 0x13) = *(short *)(puVar12 + 0x13) + sVar4;
        }
        else {
          if (*(short *)((int)puVar12 + 0x4a) < 1) {
            *(short *)((int)puVar12 + 0x4a) = sVar4 - *(short *)((int)puVar12 + 0x4a);
          }
          if (*(short *)(puVar12 + 0x13) < 1) {
            *(short *)(puVar12 + 0x13) = sVar4 - *(short *)(puVar12 + 0x13);
          }
        }
      }
    }
    iVar21 = iVar21 + 1;
    ppuVar14 = ppuVar14 + 1;
    if (0x3f < iVar21) {
      iVar21 = 0;
      piVar9 = piGp000002e8;
      do {
        iVar7 = *piVar9;
        iVar21 = iVar21 + 1;
        *(undefined2 *)(iVar7 + 0x4a) = 0x36;
        *(undefined2 *)(iVar7 + 0x4c) = 0x36;
        piVar9 = piVar9 + 1;
      } while (iVar21 < 2);
      resident_view_flag_80035740(1);
      resident_mission_view_limits_80032518((int)*(short *)(puGp000002ec + 0xe3));
      uVar15 = resident_mem_peek_80027478(0);
      puGp000002e0[0xae] = uVar15;
      if (*(char *)((int)puGp000002ec + 0x3a5) == '\0') {
        resident_display_buffers_alloc_recorded_800323f8(uVar15);
      }
      else {
        resident_display_buffers_alloc_800324ac(uVar15);
        *(undefined4 *)(iGp000002dc + 0x70) = 0x4000000;
        *(undefined4 *)(iGp000002dc + 0x74) = 0;
      }
      puGp000002e0[1] = *(undefined4 *)(iGp000002dc + 0x70);
      puGp000002e0[2] = *(undefined4 *)(iGp000002dc + 0x74);
      resident_phase_change_80032080(0,0);
      return;
    }
  } while( true );
}



/* 80032758 */
/* unresolved. loop / invokes ApplyMatrixSV, RotMatrixYXZ */


/* WARNING: Removing unreachable block (ram,0x80032bf8) */
/* WARNING: Removing unreachable block (ram,0x80032bfc) */
/* WARNING: Removing unreachable block (ram,0x80032c48) */

void resident_entry_80032758(void)

{
  undefined uVar1;
  undefined uVar2;
  undefined2 uVar3;
  short sVar4;
  uint *puVar5;
  int in_v0;
  undefined4 *puVar6;
  int iVar7;
  uint *puVar8;
  int *piVar9;
  uint *puVar10;
  uint uVar11;
  uint *puVar12;
  undefined4 *puVar13;
  uint **ppuVar14;
  undefined4 uVar15;
  undefined4 uVar16;
  uint uVar17;
  undefined4 uVar18;
  uint uVar19;
  int iVar20;
  int iVar21;
  SVECTOR *_3;
  SVECTOR local_70;
  SVECTOR local_68;
  MATRIX MStack_60;
  uint local_40 [5];
  undefined local_2c [20];
  
  if (*(short *)(in_v0 + 0x3ac) == 0) {
    resident_loading_frame_800357c0();
  }
  puGp000002d4[5] = 2;
  puGp000002d4[1] = 0;
  *puGp000002d4 = *puGp000002d4 | 5;
  *puGp000002ec = *puGp000002ec | 0x10000000;
  *(uint *)(iGp000002dc + 0x70) = puGp000002ec[0xec];
  *(uint *)(iGp000002dc + 0x74) = puGp000002ec[0xed];
  resident_entry_800a8194(0);
  resident_heap_set_80027538(*(undefined4 *)(iGp000002dc + 0x5c));
  puGp000002e0 = (undefined4 *)resident_mem_alloc_80027410(700);
  puVar13 = puGp000002e0 + 0x91;
  *puGp000002e0 = 0;
  puGp000002e0[1] = 0;
  puGp000002e0[2] = 0;
  puGp000002e0[3] = 0;
  *(undefined2 *)(puGp000002e0 + 0xa7) = 0;
  *(undefined2 *)((int)puGp000002e0 + 0x29e) = 0;
  puGp000002e0[0xa8] = 0x80000001;
  puGp000002e0[0xa9] = 0x7fffffff;
  puGp000002e0[0xaa] = 0x80000001;
  puGp000002e0[0xab] = 0x7fffffff;
  puGp000002e0[0xac] = 0x80000001;
  puGp000002e0[0xad] = 0x7fffffff;
  puVar6 = (undefined4 *)(iGp000002dc + 0x18);
  do {
    uVar15 = puVar6[1];
    uVar16 = puVar6[2];
    uVar18 = puVar6[3];
    *puVar13 = *puVar6;
    puVar13[1] = uVar15;
    puVar13[2] = uVar16;
    puVar13[3] = uVar18;
    puVar6 = puVar6 + 4;
    puVar13 = puVar13 + 4;
  } while (puVar6 != (undefined4 *)(iGp000002dc + 0x58));
  *puVar13 = *puVar6;
  *(undefined4 *)(puGp000002e0[0x94] + 0xc) = *(undefined4 *)(iGp000002dc + 8);
  piGp000002e8 = (int *)resident_mem_alloc_80027410(0x100);
  piGp000002d8 = piGp000002e8 + 0x20;
  iVar21 = 0;
  do {
    iVar7 = resident_mem_alloc_80027410(0x58);
    iVar20 = iVar21 + 1;
    piGp000002e8[iVar21] = iVar7;
    iVar21 = iVar20;
  } while (iVar20 < 2);
  iVar21 = 2;
  do {
    iVar7 = resident_mem_alloc_80027410(0x5c);
    iVar20 = iVar21 + 1;
    piGp000002e8[iVar21] = iVar7;
    iVar21 = iVar20;
  } while (iVar20 < 0x20);
  iVar21 = 0;
  do {
    iVar7 = resident_mem_alloc_80027410(0x94);
    iVar20 = iVar21 + 1;
    piGp000002d8[iVar21] = iVar7;
    iVar21 = iVar20;
  } while (iVar20 < 0x20);
  iVar21 = 0;
  do {
    puVar6 = (undefined4 *)piGp000002e8[iVar21];
    iVar21 = iVar21 + 1;
    *puVar6 = 0;
    *(undefined *)(puVar6 + 1) = 0;
    *(undefined *)((int)puVar6 + 5) = 0;
    *(undefined2 *)((int)puVar6 + 6) = 0;
    puVar6[2] = 0;
    puVar6[3] = 0;
    puVar6[4] = 0;
    *(undefined2 *)(puVar6 + 6) = 0;
    *(undefined2 *)((int)puVar6 + 0x1a) = 0;
    *(undefined2 *)(puVar6 + 7) = 0;
  } while (iVar21 < 0x40);
  iVar21 = 0;
  piVar9 = piGp000002e8;
  do {
    iVar7 = *piVar9;
    iVar21 = iVar21 + 1;
    *(undefined4 *)(iVar7 + 0x20) = 0;
    *(undefined4 *)(iVar7 + 0x24) = 0;
    *(undefined4 *)(iVar7 + 0x28) = 0;
    *(undefined2 *)(iVar7 + 0x30) = 0;
    *(undefined2 *)(iVar7 + 0x32) = 0;
    *(undefined2 *)(iVar7 + 0x34) = 0;
    *(undefined4 *)(iVar7 + 0x38) = 0;
    *(undefined4 *)(iVar7 + 0x3c) = 0;
    *(undefined4 *)(iVar7 + 0x40) = 0;
    *(undefined2 *)(iVar7 + 0x48) = 0;
    *(undefined2 *)(iVar7 + 0x4a) = 0;
    *(undefined2 *)(iVar7 + 0x4c) = 0;
    *(undefined2 *)(iVar7 + 0x4e) = 0;
    *(undefined4 *)(iVar7 + 0x50) = 0;
    *(undefined4 *)(iVar7 + 0x54) = 0;
    piVar9 = piVar9 + 1;
  } while (iVar21 < 0x40);
  *(byte *)(*piGp000002e8 + 5) = *(byte *)(*piGp000002e8 + 5) | 1;
  puGp000002e0[10] = puGp000002e0 + 0x2e;
  resident_view_init_80077880(puGp000002e0[10],0x128,(int)*(short *)(puGp000002e0[0x91] + 0xc),
               (int)*(short *)(puGp000002e0[0x91] + 0xe),*(int *)(iGp000002dc + 0xc) + 4);
  puGp000002e0[0x12] = 0;
  puGp000002e0[0x11] = 0;
  puGp000002e0[0x10] = 0;
  puGp000002e0[0x1a] = 0;
  puGp000002e0[0x19] = 0;
  puGp000002e0[0x18] = 0;
  resident_set_geom_offset_800a7118(0,0);
  resident_set_geom_screen_800a7138((int)*(short *)(puGp000002e0[10] + 0x24));
  iVar21 = puGp000002e0[10];
  resident_depth_cue_8005e7ec((int)*(short *)(iVar21 + 0x28),(int)*(short *)(iVar21 + 0x2a),
               (int)*(short *)(iVar21 + 0x24));
  uVar15 = resident_mem_alloc_80027410(0x24);
  puGp000002e0[0xa2] = uVar15;
  resident_fog_table_8005eab8((int)*(short *)(puGp000002e0[0x91] + 0xc),(int)*(short *)(puGp000002e0[0x91] + 0xe),
               uVar15);
  puVar6 = puGp000002e0;
  local_70.vx = 0;
  local_70.vy = 0;
  local_70.vz = 0x1000;
  iVar21 = puGp000002e0[0x91];
  *(undefined2 *)(puGp000002e0 + 0x23) = *(undefined2 *)(iVar21 + 0x40);
  *(undefined2 *)((int)puGp000002e0 + 0x92) = *(undefined2 *)(iVar21 + 0x42);
  *(undefined2 *)(puGp000002e0 + 0x26) = *(undefined2 *)(iVar21 + 0x44);
  *(undefined2 *)((int)puGp000002e0 + 0x8e) = *(undefined2 *)(iVar21 + 0x50);
  *(undefined2 *)(puGp000002e0 + 0x25) = *(undefined2 *)(iVar21 + 0x52);
  uVar3 = *(undefined2 *)(iVar21 + 0x54);
  _3 = (SVECTOR *)(puGp000002e0 + 0x1b);
  *(undefined2 *)(puGp000002e0 + 0x24) = 0;
  *(undefined2 *)((int)puGp000002e0 + 0x96) = 0;
  *(undefined2 *)(puGp000002e0 + 0x27) = 0;
  *(undefined2 *)((int)puGp000002e0 + 0x9a) = uVar3;
  *(undefined2 *)(puGp000002e0 + 0x1b) = 0;
  *(undefined2 *)((int)puGp000002e0 + 0x6e) = 0;
  *(undefined2 *)(puGp000002e0 + 0x1c) = 0;
  *(undefined2 *)((int)puGp000002e0 + 0x72) = 0;
  *(undefined2 *)(puGp000002e0 + 0x1d) = 0;
  *(undefined2 *)((int)puGp000002e0 + 0x76) = 0;
  *(undefined2 *)(puGp000002e0 + 0x1e) = 0;
  *(undefined2 *)((int)puGp000002e0 + 0x7a) = 0;
  *(undefined2 *)(puGp000002e0 + 0x1f) = 0;
  puGp000002e0[0x2b] = (int)*(short *)(iVar21 + 0x46);
  puGp000002e0[0x2c] = (int)*(short *)(iVar21 + 0x48);
  puGp000002e0[0x2d] = (int)*(short *)(iVar21 + 0x4a);
  local_68.vx = *(short *)(iVar21 + 0x3c);
  local_68.vy = *(short *)(iVar21 + 0x3e);
  local_68.vz = 0;
  RotMatrixYXZ(&local_68,&MStack_60);
  ApplyMatrixSV(&MStack_60,&local_70,_3);
  local_68.vx = *(short *)(iVar21 + 0x4c);
  local_68.vy = *(short *)(iVar21 + 0x4e);
  local_68.vz = 0;
  RotMatrixYXZ(&local_68,&MStack_60);
  ApplyMatrixSV(&MStack_60,&local_70,(SVECTOR *)((int)puVar6 + 0x72));
  resident_hud_marks_templates_8004c6ec();
  resident_world_setup_80038b2c();
  puVar12 = &DAT_800234f8;
  puVar5 = local_40;
  do {
    puVar10 = puVar5;
    puVar8 = puVar12;
    uVar11 = puVar8[1];
    uVar17 = puVar8[2];
    uVar19 = puVar8[3];
    *puVar10 = *puVar8;
    puVar10[1] = uVar11;
    puVar10[2] = uVar17;
    puVar10[3] = uVar19;
    puVar12 = puVar8 + 4;
    puVar5 = puVar10 + 4;
  } while (puVar8 + 4 != (uint *)0x80023518);
  uVar1 = *(undefined *)(puVar8 + 5);
  uVar2 = *(undefined *)((int)puVar8 + 0x15);
  uVar11 = (int)puVar10 + 0x13U & 3;
  puVar12 = (uint *)(((int)puVar10 + 0x13U) - uVar11);
  *puVar12 = *puVar12 & -1 << (uVar11 + 1) * 8 | uRam80023518 >> (3 - uVar11) * 8;
  puVar10[4] = uRam80023518;
  *(undefined *)(puVar10 + 5) = uVar1;
  *(undefined *)((int)puVar10 + 0x15) = uVar2;
  iVar21 = *piGp000002e8;
  *(undefined *)(iVar21 + 4) = 0;
  *(ushort *)(iVar21 + 0x48) =
       (ushort)*(byte *)((int)local_40 + (int)*(short *)((int)puGp000002ec + 0x38e));
  resident_hud_setup_8003a008();
  iVar21 = 2;
  resident_trails_alloc_8007da98();
  resident_effects_setup_80084a6c();
  resident_weapons_alloc_8006c588();
  resident_player_setup_8006ce70(*piGp000002e8);
  resident_player_start_8004d794(0);
  ppuVar14 = (uint **)(piGp000002e8 + 2);
  do {
    puVar12 = *ppuVar14;
    if ((~*puVar12 & 0x4000) == 0) {
      uVar11 = (uint)*(byte *)(puVar12 + 1);
      if (((*puVar12 & 0x20) == 0) || ((~*(byte *)((int)puVar12 + 5) & 2) == 0)) {
        if ((int)(uVar11 << 2) < (int)puGp000002ec[0x40f]) {
          iVar7 = (int)((uint)*(ushort *)(*(int *)(uVar11 * 0x10 + puGp000002e0[0x94]) + 2) << 0x10)
                  >> 0x12;
          if (iVar7 < 0xf) {
            iVar7 = 0xf;
          }
          goto LAB_80032dd8;
        }
      }
      else if ((int)uVar11 < (int)puGp000002ec[0x411]) {
        iVar7 = (int)*(short *)(*(int *)(uVar11 * 4 + puGp000002e0[0x96]) + 2);
LAB_80032dd8:
        sVar4 = (short)iVar7;
        if ((*puVar12 & 0x20) == 0) {
          *(short *)((int)puVar12 + 0x4a) = *(short *)((int)puVar12 + 0x4a) + sVar4;
          *(short *)(puVar12 + 0x13) = *(short *)(puVar12 + 0x13) + sVar4;
        }
        else {
          if (*(short *)((int)puVar12 + 0x4a) < 1) {
            *(short *)((int)puVar12 + 0x4a) = sVar4 - *(short *)((int)puVar12 + 0x4a);
          }
          if (*(short *)(puVar12 + 0x13) < 1) {
            *(short *)(puVar12 + 0x13) = sVar4 - *(short *)(puVar12 + 0x13);
          }
        }
      }
    }
    iVar21 = iVar21 + 1;
    ppuVar14 = ppuVar14 + 1;
    if (0x3f < iVar21) {
      iVar21 = 0;
      piVar9 = piGp000002e8;
      do {
        iVar7 = *piVar9;
        iVar21 = iVar21 + 1;
                    /* Possible PsyQ macro: setPolyGT3() + setSemiTrans(polyGT3, 1) */
        *(undefined2 *)(iVar7 + 0x4a) = 0x36;
        *(undefined2 *)(iVar7 + 0x4c) = 0x36;
        piVar9 = piVar9 + 1;
      } while (iVar21 < 2);
      resident_view_flag_80035740(1);
      resident_mission_view_limits_80032518((int)*(short *)(puGp000002ec + 0xe3));
      uVar15 = resident_mem_peek_80027478(0);
      puGp000002e0[0xae] = uVar15;
      if (*(char *)((int)puGp000002ec + 0x3a5) == '\0') {
        resident_display_buffers_alloc_recorded_800323f8(uVar15);
      }
      else {
        resident_display_buffers_alloc_800324ac(uVar15);
        *(undefined4 *)(iGp000002dc + 0x70) = 0x4000000;
        *(undefined4 *)(iGp000002dc + 0x74) = 0;
      }
      puGp000002e0[1] = *(undefined4 *)(iGp000002dc + 0x70);
      puGp000002e0[2] = *(undefined4 *)(iGp000002dc + 0x74);
      resident_phase_change_80032080(0,0);
      return;
    }
  } while( true );
}



/* 80032f18 */
/* upstream candidate. Purpose unresolved */


void resident_request_exit_80032f18(undefined4 param_1,undefined4 param_2)

{
  *(undefined4 *)(iGp000002dc + 0x70) = param_1;
  *(undefined4 *)(iGp000002dc + 0x74) = param_2;
  *puGp000002e0 = *puGp000002e0 | 0x20000000;
  return;
}



/* 80032f3c */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_entry_80032f3c(void)

{
  int iVar1;
  uint uVar2;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  int iStack_c;
  
  if ((~*puGp000002ec & 0x20000000) != 0) {
    uVar2 = puGp000002e0[10];
    resident_sim_step1_800729dc();
    resident_sim_step2_80045898();
    resident_sim_step3_80038a3c();
    resident_sim_step4_800517f4();
    resident_sim_step5_8004658c();
    resident_sim_step6_8006c5b4();
    resident_sim_step7_8007dac8();
    resident_sim_step8_800850d8();
    uStack_20 = *(undefined4 *)(_DAT_800bd098 + 0x1c);
    uStack_1c = *(undefined4 *)(_DAT_800bd098 + 8);
    uStack_18 = *(undefined4 *)(_DAT_800bd098 + 0xc);
    uStack_14 = *(undefined4 *)(_DAT_800bd098 + 0x10);
    resident_targeting_update_8003a23c(&uStack_20);
    if ((*(int *)(_DAT_800bd098 + 0x18) != iStack_c) && ((*puGp000002e0 & 2) != 0)) {
      resident_record_view_subject_8007e890();
    }
    iVar1 = _DAT_800bd098;
    *(undefined4 *)(uVar2 + 0xbc) = uStack_10;
    *(int *)(iVar1 + 0x18) = iStack_c;
    if ((*puGp000002e0 & 2) != 0) {
      resident_record_tick_8007f0f8();
    }
  }
  return;
}



/* 80032f40 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_entry_80032f40(void)

{
  int iVar1;
  uint *in_v0;
  uint uVar2;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  
  if ((~*in_v0 & 0x20000000) != 0) {
    uVar2 = puGp000002e0[10];
    resident_sim_step1_800729dc();
    resident_sim_step2_80045898();
    resident_sim_step3_80038a3c();
    resident_sim_step4_800517f4();
    resident_sim_step5_8004658c();
    resident_sim_step6_8006c5b4();
    resident_sim_step7_8007dac8();
    resident_sim_step8_800850d8();
    local_20 = *(undefined4 *)(_DAT_800bd098 + 0x1c);
    local_1c = *(undefined4 *)(_DAT_800bd098 + 8);
    local_18 = *(undefined4 *)(_DAT_800bd098 + 0xc);
    local_14 = *(undefined4 *)(_DAT_800bd098 + 0x10);
    resident_targeting_update_8003a23c(&local_20);
    if ((*(int *)(_DAT_800bd098 + 0x18) != local_c) && ((*puGp000002e0 & 2) != 0)) {
      resident_record_view_subject_8007e890();
    }
    iVar1 = _DAT_800bd098;
    *(undefined4 *)(uVar2 + 0xbc) = local_10;
    *(int *)(iVar1 + 0x18) = local_c;
    if ((*puGp000002e0 & 2) != 0) {
      resident_record_tick_8007f0f8();
    }
  }
  return;
}



/* 8003307c */
/* upstream candidate. Purpose unresolved */


void resident_sim_tick_p8_8003307c(void)

{
  resident_scene_tick_800396e8();
  if ((~*puGp000002ec & 0x20000000) != 0) {
    resident_bullets_replay_8006cb10();
    resident_sim_step7_8007dac8();
  }
  return;
}



/* 800330cc */
/* upstream candidate. Purpose unresolved */


void resident_sim_tick_p9_800330cc(void)

{
  resident_replay_frame_8007f8e4();
  resident_bullets_replay_8006cb10();
  resident_sim_step7_8007dac8();
  resident_sim_step8_800850d8();
  return;
}



/* 80033104 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_sim_tick_p10_80033104(void)

{
  int iVar1;
  int iVar2;
  undefined4 local_20 [4];
  undefined4 local_10;
  undefined4 local_c;
  
  resident_mission_end_dispatch_8005c270();
  if (((~*puGp000002ec & 0x20000000) != 0) && ((~*(uint *)(iGp000002e0 + 4) & 0x1000) != 0)) {
    iVar2 = *(int *)(iGp000002e0 + 0x28);
    resident_sim_step1_800729dc();
    resident_sim_step2_80045898();
    resident_sim_step3_80038a3c();
    resident_sim_step4_800517f4();
    resident_sim_step5_8004658c();
    resident_sim_step6_8006c5b4();
    resident_sim_step7_8007dac8();
    resident_sim_step8_800850d8();
    local_20[0] = *(undefined4 *)(_DAT_800bd098 + 0x1c);
    resident_targeting_update_8003a23c(local_20);
    iVar1 = _DAT_800bd098;
    *(undefined4 *)(iVar2 + 0xbc) = local_10;
    *(undefined4 *)(iVar1 + 0x18) = local_c;
  }
  return;
}



/* 800331e0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_sim_tick_p13_800331e0(void)

{
  int iVar1;
  int iVar2;
  undefined4 auStack_20 [4];
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  if ((~*puGp000002ec & 0x20000000) != 0) {
    iVar2 = *(int *)(iGp000002e0 + 0x28);
    resident_sim_step1_800729dc();
    resident_sim_step2_80045898();
    resident_sim_step3_80038a3c();
    resident_sim_step4_800517f4();
    resident_sim_step5_8004658c();
    resident_sim_step6_8006c5b4();
    resident_sim_step7_8007dac8();
    resident_sim_step8_800850d8();
    auStack_20[0] = *(undefined4 *)(_DAT_800bd098 + 0x1c);
    resident_targeting_update_8003a23c(auStack_20);
    iVar1 = _DAT_800bd098;
    *(undefined4 *)(iVar2 + 0xbc) = uStack_10;
    *(undefined4 *)(iVar1 + 0x18) = uStack_c;
  }
  return;
}



/* 800331e4 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_entry_800331e4(void)

{
  int iVar1;
  uint *in_v0;
  int iVar2;
  undefined4 local_20 [4];
  undefined4 local_10;
  undefined4 local_c;
  
  if ((~*in_v0 & 0x20000000) != 0) {
    iVar2 = *(int *)(iGp000002e0 + 0x28);
    resident_sim_step1_800729dc();
    resident_sim_step2_80045898();
    resident_sim_step3_80038a3c();
    resident_sim_step4_800517f4();
    resident_sim_step5_8004658c();
    resident_sim_step6_8006c5b4();
    resident_sim_step7_8007dac8();
    resident_sim_step8_800850d8();
    local_20[0] = *(undefined4 *)(_DAT_800bd098 + 0x1c);
    resident_targeting_update_8003a23c(local_20);
    iVar1 = _DAT_800bd098;
    *(undefined4 *)(iVar2 + 0xbc) = local_10;
    *(undefined4 *)(iVar1 + 0x18) = local_c;
  }
  return;
}



/* 8003329c */
/* listing expression. body: return; */


void resident_empty_return_8003329c(void)

{
  return;
}



/* 800332a4 */
/* upstream candidate. body: FUN_80057bbc(); return; */


/* Possible op_vnew.obj/__builtin_vec_new
   Possible op_vdel.obj/__builtin_vec_delete */

void resident_phase11_frame_800332a4(void)

{
  resident_mission_movie_tick_80057bbc();
  return;
}



/* 800332c4 */
/* upstream candidate. body: FUN_8005b124(); return; */


/* Possible op_vnew.obj/__builtin_vec_new
   Possible op_vdel.obj/__builtin_vec_delete */

void resident_phase12_frame_800332c4(void)

{
  resident_movie_mission_draw_8005b124();
  return;
}



/* 800332e4 */
/* upstream candidate. invokes TransposeMatrix / body: FUN_80030778(param_1 + 0x14); TransposeMatrix(param_2,param_3); return; */


void resident_view_matrices_800332e4(int param_1,MATRIX *param_2,MATRIX *param_3)

{
  resident_rot_matrix_yxz_80030778(param_1 + 0x14);
  TransposeMatrix(param_2,param_3);
  return;
}



/* 80033324 */
/* upstream candidate. invokes SetBackColor, SetColorMatrix, SetRotMatrix, SetTransMatrix */


void resident_effects_pass_80033324(void)

{
  undefined4 uVar1;
  
  SetRotMatrix((MATRIX *)(iGp000002e0 + 0x4c));
  SetTransMatrix((MATRIX *)(iGp000002e0 + 0x4c));
  SetBackColor(*(long *)(iGp000002e0 + 0xac),*(long *)(iGp000002e0 + 0xb0),
               *(long *)(iGp000002e0 + 0xb4));
  SetColorMatrix((MATRIX *)(iGp000002e0 + 0x8c));
  uVar1 = resident_trails_draw_8007db00(*(int *)(iGp000002e0 + 0x10) + 4,*(undefined4 *)(iGp000002e0 + 0x14));
  *(undefined4 *)(iGp000002e0 + 0x14) = uVar1;
  SetRotMatrix((MATRIX *)(iGp000002e0 + 0x4c));
  SetTransMatrix((MATRIX *)(iGp000002e0 + 0x4c));
  uVar1 = resident_effects_draw_80085204(*(int *)(iGp000002e0 + 0x10) + 4,*(undefined4 *)(iGp000002e0 + 0x14));
  *(undefined4 *)(iGp000002e0 + 0x14) = uVar1;
  return;
}



/* 80033328 */
/* unresolved. invokes SetBackColor, SetColorMatrix, SetRotMatrix, SetTransMatrix */


void resident_entry_80033328(int param_1)

{
  undefined4 uVar1;
  
  SetRotMatrix((MATRIX *)(param_1 + 0x4c));
  SetTransMatrix((MATRIX *)(iGp000002e0 + 0x4c));
  SetBackColor(*(long *)(iGp000002e0 + 0xac),*(long *)(iGp000002e0 + 0xb0),
               *(long *)(iGp000002e0 + 0xb4));
  SetColorMatrix((MATRIX *)(iGp000002e0 + 0x8c));
  uVar1 = resident_trails_draw_8007db00(*(int *)(iGp000002e0 + 0x10) + 4,*(undefined4 *)(iGp000002e0 + 0x14));
  *(undefined4 *)(iGp000002e0 + 0x14) = uVar1;
  SetRotMatrix((MATRIX *)(iGp000002e0 + 0x4c));
  SetTransMatrix((MATRIX *)(iGp000002e0 + 0x4c));
  uVar1 = resident_effects_draw_80085204(*(int *)(iGp000002e0 + 0x10) + 4,*(undefined4 *)(iGp000002e0 + 0x14));
  *(undefined4 *)(iGp000002e0 + 0x14) = uVar1;
  return;
}



/* 800333d8 */
/* upstream candidate. invokes SetRotMatrix, SetTransMatrix */


void resident_segments_pass_800333d8(void)

{
  undefined4 uVar1;
  
  SetRotMatrix((MATRIX *)(iGp000002e0 + 0x4c));
  SetTransMatrix((MATRIX *)&DAT_800b09b4);
  uVar1 = resident_draw_effect_segments_8006c5ec(*(int *)(iGp000002e0 + 0x10) + 4,*(undefined4 *)(iGp000002e0 + 0x14));
  *(undefined4 *)(iGp000002e0 + 0x14) = uVar1;
  return;
}



/* 800333dc */
/* unresolved. invokes SetRotMatrix, SetTransMatrix */


void resident_entry_800333dc(int param_1)

{
  undefined4 uVar1;
  
  SetRotMatrix((MATRIX *)(param_1 + 0x4c));
  SetTransMatrix((MATRIX *)&DAT_800b09b4);
  uVar1 = resident_draw_effect_segments_8006c5ec(*(int *)(iGp000002e0 + 0x10) + 4,*(undefined4 *)(iGp000002e0 + 0x14));
  *(undefined4 *)(iGp000002e0 + 0x14) = uVar1;
  return;
}



/* 8003342c */
/* upstream candidate. Purpose unresolved */


void resident_model_pass_8003342c(void)

{
  undefined4 uVar1;
  undefined auStack_210 [520];
  
  uVar1 = resident_draw_model_pass_80068334(iGp000002e0 + 0x244,*(int *)(iGp000002e0 + 0x10) + 4,
                       *(undefined4 *)(iGp000002e0 + 0x14),auStack_210);
  *(undefined4 *)(iGp000002e0 + 0x14) = uVar1;
  return;
}



/* 8003346c */
/* upstream candidate. invokes gte_SetRotMatrix, gte_SetTransMatrix */


void resident_world_pass_8003346c(void)

{
  undefined4 uVar1;
  MATRIX *pMVar2;
  int iVar3;
  uint *puVar4;
  ushort uVar5;
  int iVar6;
  uint uVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined auStack_148 [16];
  undefined auStack_138 [280];
  short sStack_20;
  short sStack_1e;
  short sStack_1c;
  
  puVar8 = auStack_148;
  uVar7 = puGp000002e0[10];
  sStack_20 = *(short *)(uVar7 + 0x14) >> 2;
  sStack_1e = *(short *)(uVar7 + 0x16) >> 2;
  sStack_1c = *(short *)(uVar7 + 0x18) >> 2;
  puVar9 = auStack_148;
  if ((~*puGp000002e0 & 0x100) != 0) {
    resident_terrain_outline_80061614(uVar7 + 4,&sStack_20,uVar7 + 0x1c,auStack_138);
    pMVar2 = (MATRIX *)(puGp000002e0 + 0x13);
    puVar4 = puGp000002e0;
    gte_SetRotMatrix(pMVar2);
    gte_SetTransMatrix(pMVar2);
    uVar1 = resident_terrain_draw_8005e6dc(puVar4 + 0x91,puVar8 + 0x10,puVar4[4] + 4,puVar4[5]);
    *(undefined4 *)(*(int *)((int)register0x00000070 + 0x2e0) + 0x14) = uVar1;
    puVar9 = puVar8;
  }
  if ((**(uint **)((int)register0x00000070 + 0x2e0) & 8) != 0) {
    *(int *)(puVar9 + 0x130) = *(int *)(uVar7 + 4) + 0x40000000;
    *(int *)(puVar9 + 0x134) = *(int *)(uVar7 + 8) + -0xc00000;
    *(undefined4 *)(puVar9 + 0x138) = *(undefined4 *)(uVar7 + 0xc);
    resident_terrain_outline_80061614(puVar9 + 0x130,puVar9 + 0x128,uVar7 + 0x1c,puVar9 + 0x10);
    iVar3 = *(int *)((int)register0x00000070 + 0x2e0);
    pMVar2 = (MATRIX *)(iVar3 + 0x4c);
    gte_SetRotMatrix(pMVar2);
    gte_SetTransMatrix(pMVar2);
    uVar1 = resident_terrain_draw_8005e6dc(iVar3 + 0x244,puVar9 + 0x10,*(int *)(iVar3 + 0x10) + 4,
                         *(undefined4 *)(iVar3 + 0x14));
    *(undefined4 *)(*(int *)((int)register0x00000070 + 0x2e0) + 0x14) = uVar1;
  }
  puVar4 = *(uint **)((int)register0x00000070 + 0x2e0);
  if ((*puVar4 & 4) != 0) {
    uVar1 = resident_terrain_draw_modes_8005eff0(puVar4[4] + 4,puVar4[5]);
    *(undefined4 *)(*(int *)((int)register0x00000070 + 0x2e0) + 0x14) = uVar1;
  }
  iVar3 = *(int *)((int)register0x00000070 + 0x2e0);
  if (*(int *)(*(int *)(iVar3 + 0x244) + 0x74) != 0) {
    uVar1 = resident_palette_animate_8005edc8(*(int *)(iVar3 + 0x10) + 4,*(undefined4 *)(iVar3 + 0x14),
                         *(int *)(iVar3 + 0x244) + 0x78);
    *(undefined4 *)(*(int *)((int)register0x00000070 + 0x2e0) + 0x14) = uVar1;
  }
  puVar4 = *(uint **)((int)register0x00000070 + 0x2e0);
  if ((~*puVar4 & 0x200) != 0) {
    uVar1 = resident_sky_copy_strips_800943a8(puVar4[4] + 4,puVar4[5],
                         *(undefined4 *)
                          (*(int *)((int)register0x00000070 + 0x2e4) +
                          *(int *)(*(int *)((int)register0x00000070 + 0x2ec) + 4) * 0x1014),
                         puVar4 + 0xa6);
    *(undefined4 *)(*(int *)((int)register0x00000070 + 0x2e0) + 0x14) = uVar1;
  }
  iVar6 = *(int *)((int)register0x00000070 + 0x2e0);
  uVar5 = *(ushort *)(*(int *)(iVar6 + 0x244) + 2) & 7;
  iVar3 = *(int *)(iVar6 + 0x10) + 0x3ffc;
  if (uVar5 == 2) {
    uVar1 = resident_draw_terrain_and_horizon_8009754c(puVar9 + 0x10,iVar3,*(undefined4 *)(iVar6 + 0x14));
  }
  else if (uVar5 < 3) {
    if (uVar5 != 1) {
      return;
    }
    uVar1 = resident_draw_sky_800957a4(iVar3,*(undefined4 *)(iVar6 + 0x14));
  }
  else if (uVar5 == 3) {
    uVar1 = resident_draw_night_sky_80097eb4(iVar3,*(undefined4 *)(iVar6 + 0x14));
  }
  else {
    if (uVar5 != 4) {
      return;
    }
    uVar1 = resident_draw_warp_sky_80098044(iVar3,*(undefined4 *)(iVar6 + 0x14));
  }
  *(undefined4 *)(*(int *)((int)register0x00000070 + 0x2e0) + 0x14) = uVar1;
  return;
}



/* 80033470 */
/* unresolved. invokes gte_SetRotMatrix, gte_SetTransMatrix */


void resident_entry_80033470(void)

{
  MATRIX *pMVar1;
  undefined4 uVar2;
  uint *in_v1;
  int iVar3;
  uint *puVar4;
  ushort uVar5;
  int iVar6;
  uint uVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined auStack_148 [16];
  undefined auStack_138 [280];
  short local_20;
  short local_1e;
  short local_1c;
  
  puVar8 = auStack_148;
  uVar7 = in_v1[10];
  local_20 = *(short *)(uVar7 + 0x14) >> 2;
  local_1e = *(short *)(uVar7 + 0x16) >> 2;
  local_1c = *(short *)(uVar7 + 0x18) >> 2;
  puVar9 = auStack_148;
  if ((~*in_v1 & 0x100) != 0) {
    resident_terrain_outline_80061614(uVar7 + 4,&local_20,uVar7 + 0x1c,auStack_138);
    pMVar1 = (MATRIX *)(puGp000002e0 + 0x4c);
    iVar3 = puGp000002e0;
    gte_SetRotMatrix(pMVar1);
    gte_SetTransMatrix(pMVar1);
    uVar2 = resident_terrain_draw_8005e6dc(iVar3 + 0x244,puVar8 + 0x10,*(int *)(iVar3 + 0x10) + 4,
                         *(undefined4 *)(iVar3 + 0x14));
    *(undefined4 *)(*(int *)((int)register0x00000070 + 0x2e0) + 0x14) = uVar2;
    puVar9 = puVar8;
  }
  if ((**(uint **)((int)register0x00000070 + 0x2e0) & 8) != 0) {
    *(int *)(puVar9 + 0x130) = *(int *)(uVar7 + 4) + 0x40000000;
    *(int *)(puVar9 + 0x134) = *(int *)(uVar7 + 8) + -0xc00000;
    *(undefined4 *)(puVar9 + 0x138) = *(undefined4 *)(uVar7 + 0xc);
    resident_terrain_outline_80061614(puVar9 + 0x130,puVar9 + 0x128,uVar7 + 0x1c,puVar9 + 0x10);
    iVar3 = *(int *)((int)register0x00000070 + 0x2e0);
    pMVar1 = (MATRIX *)(iVar3 + 0x4c);
    gte_SetRotMatrix(pMVar1);
    gte_SetTransMatrix(pMVar1);
    uVar2 = resident_terrain_draw_8005e6dc(iVar3 + 0x244,puVar9 + 0x10,*(int *)(iVar3 + 0x10) + 4,
                         *(undefined4 *)(iVar3 + 0x14));
    *(undefined4 *)(*(int *)((int)register0x00000070 + 0x2e0) + 0x14) = uVar2;
  }
  puVar4 = *(uint **)((int)register0x00000070 + 0x2e0);
  if ((*puVar4 & 4) != 0) {
    uVar2 = resident_terrain_draw_modes_8005eff0(puVar4[4] + 4,puVar4[5]);
    *(undefined4 *)(*(int *)((int)register0x00000070 + 0x2e0) + 0x14) = uVar2;
  }
  iVar3 = *(int *)((int)register0x00000070 + 0x2e0);
  if (*(int *)(*(int *)(iVar3 + 0x244) + 0x74) != 0) {
    uVar2 = resident_palette_animate_8005edc8(*(int *)(iVar3 + 0x10) + 4,*(undefined4 *)(iVar3 + 0x14),
                         *(int *)(iVar3 + 0x244) + 0x78);
    *(undefined4 *)(*(int *)((int)register0x00000070 + 0x2e0) + 0x14) = uVar2;
  }
  puVar4 = *(uint **)((int)register0x00000070 + 0x2e0);
  if ((~*puVar4 & 0x200) != 0) {
    uVar2 = resident_sky_copy_strips_800943a8(puVar4[4] + 4,puVar4[5],
                         *(undefined4 *)
                          (*(int *)((int)register0x00000070 + 0x2e4) +
                          *(int *)(*(int *)((int)register0x00000070 + 0x2ec) + 4) * 0x1014),
                         puVar4 + 0xa6);
    *(undefined4 *)(*(int *)((int)register0x00000070 + 0x2e0) + 0x14) = uVar2;
  }
  iVar6 = *(int *)((int)register0x00000070 + 0x2e0);
  uVar5 = *(ushort *)(*(int *)(iVar6 + 0x244) + 2) & 7;
  iVar3 = *(int *)(iVar6 + 0x10) + 0x3ffc;
  if (uVar5 == 2) {
    uVar2 = resident_draw_terrain_and_horizon_8009754c(puVar9 + 0x10,iVar3,*(undefined4 *)(iVar6 + 0x14));
  }
  else if (uVar5 < 3) {
    if (uVar5 != 1) {
      return;
    }
    uVar2 = resident_draw_sky_800957a4(iVar3,*(undefined4 *)(iVar6 + 0x14));
  }
  else if (uVar5 == 3) {
    uVar2 = resident_draw_night_sky_80097eb4(iVar3,*(undefined4 *)(iVar6 + 0x14));
  }
  else {
    if (uVar5 != 4) {
      return;
    }
    uVar2 = resident_draw_warp_sky_80098044(iVar3,*(undefined4 *)(iVar6 + 0x14));
  }
  *(undefined4 *)(*(int *)((int)register0x00000070 + 0x2e0) + 0x14) = uVar2;
  return;
}



/* 800337bc */
/* upstream candidate. body: FUN_8004c998(); return; */


/* Possible op_vnew.obj/__builtin_vec_new
   Possible op_vdel.obj/__builtin_vec_delete */

void resident_messages_pass_800337bc(void)

{
  resident_messages_frame_8004c998();
  return;
}



/* 800337dc */
/* upstream candidate. Purpose unresolved */


void resident_face_pass_800337dc(void)

{
  undefined4 uVar1;
  
  uVar1 = resident_update_stream_face_display_8002d3f4(*(undefined4 *)(iGp000002e0 + 0x10),*(undefined4 *)(iGp000002e0 + 0x14));
  *(undefined4 *)(iGp000002e0 + 0x14) = uVar1;
  return;
}



/* 800337e0 */
/* unresolved. Purpose unresolved */


void resident_entry_800337e0(void)

{
  int in_v0;
  undefined4 uVar1;
  
  uVar1 = resident_update_stream_face_display_8002d3f4(*(undefined4 *)(in_v0 + 0x10),*(undefined4 *)(in_v0 + 0x14));
  *(undefined4 *)(iGp000002e0 + 0x14) = uVar1;
  return;
}



/* 80033814 */
/* upstream candidate. invokes memset, trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_hud_cockpit_80033814(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 local_58;
  uint *local_54;
  uint *local_50;
  uchar *local_4c;
  uint *local_48;
  undefined4 local_44;
  int local_40;
  undefined4 local_3c;
  undefined4 local_38;
  int local_34;
  int local_30;
  undefined4 local_2c;
  undefined4 local_28;
  uint *local_24;
  undefined4 local_20;
  uchar auStack_18 [8];
  
  memset(auStack_18,'\0',8);
  iVar2 = *(int *)(_DAT_800bd098 + 0x14);
  iVar1 = (int)*(short *)(*piGp000002e8 + 0x4e) << 0xc;
  local_40 = iVar1 / iVar2;
  if (iVar2 == 0) {
    trap(0x1c00);
  }
  if ((iVar2 == -1) && (iVar1 == -0x80000000)) {
    trap(0x1800);
  }
  local_24 = *(uint **)(iGp000002e0 + 0x28);
  if (0x1000 < local_40) {
    local_40 = 0x1000;
  }
  if (local_40 < 0) {
    local_40 = 0;
  }
  local_58 = *(undefined4 *)(_DAT_800bd098 + 0x24);
  local_34 = *(int *)(_DAT_800bd098 + 4);
  local_30 = *(int *)(_DAT_800bd098 + 0x20);
  if (6 < local_34) {
    local_34 = 6;
  }
  if (6 < local_30) {
    local_30 = 6;
  }
  local_3c = *(undefined4 *)(_DAT_800bd098 + 0x1c);
  local_38 = *(undefined4 *)(_DAT_800bd098 + 8);
  local_48 = local_24 + 0x2d;
  local_20 = _DAT_800bd0a0;
  local_2c = *(undefined4 *)(_DAT_800bd098 + 0x28);
  local_28 = *(undefined4 *)(_DAT_800bd098 + 0x2c);
  uVar3 = *local_24 & 0x3f;
  local_4c = auStack_18;
  if ((*local_24 & 0x100) == 0) {
    local_54 = local_24 + 1;
    local_50 = local_24 + 5;
    local_44 = 0;
  }
  else {
    iVar1 = piGp000002e8[uVar3];
    local_54 = (uint *)(iVar1 + 8);
    local_50 = (uint *)(iVar1 + 0x18);
    if (uVar3 < 2) {
      local_44 = *(undefined4 *)(_DAT_800bd094 + 0x48);
      local_4c = (uchar *)(_DAT_800bd094 + 0x38);
    }
    else {
      local_44 = *(undefined4 *)(piGp000002e8[uVar3] + 0x28);
    }
  }
  resident_hud_draw_8003a0b4(&local_58);
  return;
}



/* 800339e0 */
/* upstream candidate. indirect call expression */


void resident_flight_frame_800339e0(code *param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  undefined2 uVar5;
  int iVar6;
  uint uVar7;
  uint *puVar8;
  
  iVar6 = *(int *)(iGp000002ec + 4);
  uVar7 = puGp000002e0[iVar6 + 6];
  puGp000002e0[4] = uVar7;
  puGp000002e0[5] = puGp000002e0[iVar6 + 8];
  resident_entry_800a8680(uVar7,0x1000);
                    /* Probable PsyQ macro: addPrim(). */
  *(uint *)puGp000002e0[4] =
       *(uint *)puGp000002e0[4] & 0xff000000 | **(uint **)(iGp000002ec + 8) & 0xffffff;
  **(uint **)(iGp000002ec + 8) =
       **(uint **)(iGp000002ec + 8) & 0xff000000 | puGp000002e0[4] + 0x3ffc & 0xffffff;
  *(undefined2 *)(puGp000002e0 + 0xa3) = 0;
  *(undefined2 *)((int)puGp000002e0 + 0x28e) = 0;
  *(undefined2 *)(puGp000002e0 + 0xa4) = 0;
  *(undefined2 *)((int)puGp000002e0 + 0x292) = 0;
  (*param_1)();
  resident_view_update_8007b438(puGp000002e0[10]);
  resident_view_matrices_800332e4(puGp000002e0[10],puGp000002e0 + 0xb,puGp000002e0 + 0x13);
  iVar6 = *(int *)(iGp000002e4 + *(int *)(iGp000002ec + 4) * 0x1014);
  puVar8 = (uint *)puGp000002e0[5];
  sVar1 = *(short *)(iVar6 + 8);
  sVar2 = *(short *)(iVar6 + 10);
  sVar3 = *(short *)(iVar6 + 4);
  sVar4 = *(short *)(iVar6 + 6);
  *(short *)(puGp000002e0 + 0xa5) = *(short *)(puGp000002e0 + 0xa3) + sVar1;
  *(short *)((int)puGp000002e0 + 0x296) = *(short *)((int)puGp000002e0 + 0x28e) + sVar2;
  *(short *)((int)puGp000002e0 + 0x29a) =
       *(short *)((int)puGp000002e0 + 0x292) + sVar2 + (sVar4 >> 1);
  *(short *)(puGp000002e0 + 0xa6) = *(short *)(puGp000002e0 + 0xa4) + sVar1 + (sVar3 >> 1);
  if (*(short *)(puGp000002e0 + 0xa4) != 0) {
    *(undefined *)((int)puVar8 + 3) = 3;
                    /* Probable PsyQ macro: setTile() */
    *(undefined *)((int)puVar8 + 7) = 0x60;
    *(undefined *)(puVar8 + 1) = 0;
    *(undefined *)((int)puVar8 + 5) = 0;
    *(undefined *)((int)puVar8 + 6) = 0;
    *(undefined2 *)(puVar8 + 2) = 0;
    *(undefined2 *)((int)puVar8 + 10) = 0;
    uVar5 = *(undefined2 *)(puGp000002e0 + 0xa4);
    *(undefined2 *)((int)puVar8 + 0xe) = 0xf0;
    *(undefined2 *)(puVar8 + 3) = uVar5;
                    /* Probable PsyQ macro: addPrim(). */
    *puVar8 = *puVar8 & 0xff000000 | *(uint *)puGp000002e0[4] & 0xffffff;
    uVar7 = (uint)puVar8 & 0xffffff;
    puVar8 = puVar8 + 4;
    *(uint *)puGp000002e0[4] = *(uint *)puGp000002e0[4] & 0xff000000 | uVar7;
  }
  if (*(short *)((int)puGp000002e0 + 0x292) != 0) {
    *(undefined *)((int)puVar8 + 3) = 3;
                    /* Probable PsyQ macro: setTile() */
    *(undefined *)((int)puVar8 + 7) = 0x60;
    *(undefined *)(puVar8 + 1) = 0;
    *(undefined *)((int)puVar8 + 5) = 0;
    *(undefined *)((int)puVar8 + 6) = 0;
    *(undefined2 *)(puVar8 + 2) = 0;
    *(undefined2 *)((int)puVar8 + 10) = 0;
    *(short *)(puVar8 + 3) = sVar3;
    *(undefined2 *)((int)puVar8 + 0xe) = *(undefined2 *)((int)puGp000002e0 + 0x292);
                    /* Probable PsyQ macro: addPrim(). */
    *puVar8 = *puVar8 & 0xff000000 | *(uint *)puGp000002e0[4] & 0xffffff;
    uVar7 = (uint)puVar8 & 0xffffff;
    puVar8 = puVar8 + 4;
    *(uint *)puGp000002e0[4] = *(uint *)puGp000002e0[4] & 0xff000000 | uVar7;
  }
  puGp000002e0[5] = (uint)puVar8;
  puVar8[1] = (int)sVar2 << 0xb | (int)sVar1 | 0xe5000000;
  puVar8[2] = 0;
  *puVar8 = *(uint *)puGp000002e0[4] | 0x2000000;
  *(uint *)puGp000002e0[4] = (uint)puVar8 & 0xffffff;
  sVar1 = *(short *)(puGp000002e0 + 0xa5);
  sVar2 = *(short *)((int)puGp000002e0 + 0x296);
  puGp000002e0[5] = (uint)(puVar8 + 3);
  puVar8[5] = 0;
  puVar8[4] = (int)sVar2 << 0xb | (int)sVar1 | 0xe5000000;
  puVar8[3] = *(uint *)(puGp000002e0[4] + 4) | 0x2000000;
  *(uint *)(puGp000002e0[4] + 4) = (uint)(puVar8 + 3) & 0xffffff;
  puGp000002e0[5] = (uint)(puVar8 + 6);
  resident_set_geom_offset_800a7118(0,0);
  resident_effects_pass_80033324();
  resident_segments_pass_800333d8();
  resident_model_pass_8003342c();
  resident_world_pass_8003346c();
  puVar8 = (uint *)puGp000002e0[5];
  puVar8[1] = (int)*(short *)((int)puGp000002e0 + 0x29a) << 0xb |
              (int)*(short *)(puGp000002e0 + 0xa6) | 0xe5000000;
  puVar8[2] = 0;
  *puVar8 = *(uint *)(puGp000002e0[4] + 0x3ffc) | 0x2000000;
  *(uint *)(puGp000002e0[4] + 0x3ffc) = (uint)puVar8 & 0xffffff;
  puGp000002e0[5] = (uint)(puVar8 + 3);
  resident_set_geom_offset_800a7118(0xa0,0x78);
  resident_hud_update_8003a2b8();
  resident_messages_pass_800337bc();
  resident_face_pass_800337dc();
  if ((~*puGp000002e0 & 1) != 0) {
    resident_hud_cockpit_80033814();
  }
  return;
}



/* 80033dc0 */
/* upstream candidate. Purpose unresolved */


undefined4 resident_world_frame_80033dc0(void)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  
  if (*(char *)((int)puGp000002ec + 0x3a5) == '\0') {
    resident_mission_mode_update_800371c4();
  }
  if ((~*puGp000002ec & 0x20000000) != 0) {
    puGp000002e0[3] = puGp000002e0[3] + 1;
  }
  uVar1 = *puGp000002e0;
  if ((uVar1 & 0x40000000) == 0) {
    if (-1 < (int)uVar1) goto LAB_80033e88;
    *(undefined *)((int)puGp000002ec + 0x957) = 1;
    uVar2 = 0x800000;
    *puGp000002e0 = *puGp000002e0 & 0x7fffffff;
  }
  else {
    *puGp000002e0 = uVar1 & 0xbfffffff;
    uVar2 = 0x10000000;
  }
  resident_request_exit_80032f18(uVar2,0);
LAB_80033e88:
  if ((*puGp000002e0 & 0x20000000) == 0) {
    uVar2 = 0;
  }
  else {
    uVar3 = puGp000002e0[1];
    uVar4 = puGp000002e0[2];
    *puGp000002e0 = *puGp000002e0 & 0xdfffffff;
    puGp000002e0[1] = *(uint *)(iGp000002dc + 0x70);
    uVar1 = *(uint *)(iGp000002dc + 0x74);
    puGp000002e0[3] = 0;
    puGp000002e0[2] = uVar1;
    uVar2 = resident_phase_change_80032080(uVar3,uVar4);
  }
  return uVar2;
}



/* 80033dc4 */
/* unresolved. Purpose unresolved */


undefined4 resident_entry_80033dc4(void)

{
  int in_v0;
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  
  if (*(char *)(in_v0 + 0x3a5) == '\0') {
    resident_mission_mode_update_800371c4();
  }
  if ((~*puGp000002ec & 0x20000000) != 0) {
    puGp000002e0[3] = puGp000002e0[3] + 1;
  }
  uVar1 = *puGp000002e0;
  if ((uVar1 & 0x40000000) == 0) {
    if (-1 < (int)uVar1) goto LAB_80033e88;
    *(undefined *)((int)puGp000002ec + 0x957) = 1;
    uVar2 = 0x800000;
    *puGp000002e0 = *puGp000002e0 & 0x7fffffff;
  }
  else {
    *puGp000002e0 = uVar1 & 0xbfffffff;
    uVar2 = 0x10000000;
  }
  resident_request_exit_80032f18(uVar2,0);
LAB_80033e88:
  if ((*puGp000002e0 & 0x20000000) == 0) {
    uVar2 = 0;
  }
  else {
    uVar3 = puGp000002e0[1];
    uVar4 = puGp000002e0[2];
    *puGp000002e0 = *puGp000002e0 & 0xdfffffff;
    puGp000002e0[1] = *(uint *)(iGp000002dc + 0x70);
    uVar1 = *(uint *)(iGp000002dc + 0x74);
    puGp000002e0[3] = 0;
    puGp000002e0[2] = uVar1;
    uVar2 = resident_phase_change_80032080(uVar3,uVar4);
  }
  return uVar2;
}



/* 80033ef0 */
/* unresolved. Purpose unresolved */


void resident_entry_80033ef0(void)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  
  *puGp000002e0 = *puGp000002e0 | 2;
  resident_flight_frame_800339e0(resident_entry_80032f3c);
  if ((*puGp000002ec & 0x20000000) == 0) {
    if ((~*puGp000002ec & 0x10000000) == 0) goto LAB_80033fe8;
    bVar1 = (*(ushort *)((int)puGp000002ec + 0x156) & 1) == 0;
    if (!bVar1) {
      *(ushort *)((int)puGp000002ec + 0x156) = *(ushort *)((int)puGp000002ec + 0x156) & 0xfffe;
    }
    uVar3 = 1;
    if ((puGp000002ec[0x4b] & 0x40) == 0 && bVar1) goto LAB_80033fe8;
    *puGp000002ec = *puGp000002ec | 0x4000000;
  }
  else {
    resident_pause_menu_80034718();
    uVar2 = resident_pause_draw_80034930(puGp000002ec[3],puGp000002e0[5]);
    puGp000002e0[5] = uVar2;
    uVar3 = 0;
    if ((*puGp000002ec & 0x8000000) == 0) goto LAB_80033fe8;
  }
  resident_cd_pause_8002c6f4(uVar3);
LAB_80033fe8:
  resident_world_frame_80033dc0();
  return;
}


