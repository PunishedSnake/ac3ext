/* reviewed. In LWT, command 0x37 uses the saved selector and the replacement handler. Command 0x38 still calls the original with an inline selector. */

byte * resident_script_dispatch_80054ebc(byte *param_1)

{
  byte bVar1;
  byte bVar2;
  undefined uVar3;
  short sVar4;
  undefined2 uVar5;
  undefined2 *puVar6;
  uint uVar7;
  uint *puVar8;
  undefined4 uVar9;
  uint **ppuVar10;
  uint *puVar11;
  uint uVar12;
  int iVar13;
  byte *pbVar14;
  byte *pbVar15;
  int local_40;
  int local_3c;
  int local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  
  bVar1 = *param_1;
  while (pbVar14 = param_1, bVar1 != 0) {
    pbVar14 = param_1 + 1;
                    /* WARNING: Could not find normalized switch variable to match jumptable */
    switch(bVar1) {
    case 0:
      goto switchD_80054f38_caseD_0;
    case 1:
      *(byte *)(iGp00000340 + 0x29) = *pbVar14;
      pbVar14 = param_1 + 2;
      if (puGp000002e0[1] == 4) {
        resident_request_exit_80032f18(8,*(undefined *)(iGp00000340 + 0x27));
        *puGp000002ec = *puGp000002ec | 0x10000000;
        if (*(char *)(iGp00000340 + 0x29) != '\0') {
          resident_cd_cancel_streams_8002c71c(0);
        }
      }
      else if (puGp000002e0[1] == 0) {
        resident_mission_end_80037e50();
        uVar12 = 0xdfff0000;
        puVar8 = puGp000002e0;
        goto LAB_80055260;
      }
      break;
    case 2:
      bVar1 = *pbVar14;
      pbVar14 = param_1 + 2;
      *(byte *)(iGp00000340 + 0x24) = bVar1;
      break;
    case 3:
      bVar1 = *pbVar14;
      pbVar14 = param_1 + 2;
      *(byte *)(iGp00000340 + 0x23) = bVar1;
      break;
    case 4:
      bVar1 = *pbVar14;
      pbVar14 = param_1 + 2;
      *(byte *)(iGp00000340 + 0x25) = bVar1;
      break;
    case 5:
      bVar1 = *pbVar14;
      pbVar14 = param_1 + 2;
      *(byte *)(iGp00000340 + 0x26) = bVar1;
      break;
    case 6:
      bVar1 = *pbVar14;
      if (bVar1 == 0) {
        *(undefined *)(iGp00000340 + 0x27) = 0;
      }
      else if (bVar1 == 1) {
        *(undefined *)(iGp00000340 + 0x27) = 1;
      }
      else if (bVar1 == 2) {
LAB_80055074:
        *(byte *)(iGp00000340 + 0x27) = bVar1;
      }
      else {
        if (bVar1 == 3) {
          uVar3 = 8;
        }
        else {
          if (bVar1 == 4) goto LAB_80055074;
          if (bVar1 == 5) {
            uVar3 = 0x10;
          }
          else if (bVar1 == 6) {
            uVar3 = 0x20;
          }
          else {
            uVar3 = 0x40;
            if (bVar1 != 7) goto switchD_80054f38_caseD_17;
          }
        }
        *(undefined *)(iGp00000340 + 0x27) = uVar3;
      }
      goto switchD_80054f38_caseD_17;
    case 7:
      *(byte *)(iGp00000340 + 0x2a) = *(byte *)(iGp00000340 + 0x2a) | 4;
      *(undefined *)(iGp00000340 + 0x29) = 9;
      break;
    case 8:
      *(undefined *)(iGp00000340 + 0x29) = 9;
      bVar1 = *pbVar14;
      pbVar14 = param_1 + 2;
      *(byte *)((int)puGp000002ec + 0x3bd) = bVar1;
      break;
    case 9:
      *(byte *)(iGp00000340 + 0x2a) = *(byte *)(iGp00000340 + 0x2a) | 1;
      break;
    case 10:
      bVar1 = *pbVar14;
      pbVar14 = param_1 + 2;
      *(byte *)((int)puGp000002ec + 0x956) = bVar1;
      break;
    case 0xb:
      uVar9 = *(undefined4 *)(iGp00000340 + 0x10);
      goto LAB_80055ab0;
    case 0xc:
      pbVar14 = (byte *)resident_msn_if_score_80055cbc(pbVar14);
      break;
    case 0xd:
      pbVar14 = (byte *)resident_entry_80055d2c(pbVar14);
      break;
    case 0xe:
      pbVar14 = (byte *)resident_entry_80055d94(pbVar14);
      break;
    case 0xf:
      pbVar14 = (byte *)resident_entry_80055dfc(pbVar14);
      break;
    case 0x10:
      pbVar14 = (byte *)resident_msn_if_flag47_80055e64(pbVar14);
      break;
    case 0x11:
      pbVar14 = (byte *)resident_msn_if_kills_80055ed8(pbVar14);
      break;
    case 0x12:
      pbVar14 = (byte *)resident_msn_if_scene_flag_80055f3c(pbVar14);
      break;
    case 0x13:
      pbVar14 = (byte *)resident_msn_if_random_80055fa4(pbVar14);
      break;
    case 0x14:
      pbVar14 = (byte *)resident_msn_if_hp_80056004(pbVar14);
      break;
    case 0x15:
      uVar12 = (uint)*pbVar14;
      pbVar14 = param_1 + 2;
      if (uVar12 < 0x20) {
        resident_air_show_8004e0fc(uVar12);
        resident_air_activate_8004e124(uVar12);
      }
      else {
        resident_ground_show_8004e900(uVar12 - 0x20);
        resident_ground_activate_8004e94c(uVar12 - 0x20);
      }
      break;
    case 0x16:
      bVar1 = *pbVar14;
      pbVar14 = param_1 + 2;
      ppuVar10 = (uint **)((uint)bVar1 * 4 + iGp000002e8);
      puVar8 = *ppuVar10;
      *puVar8 = *puVar8 & 0xffffbfff;
      if (bVar1 < 0x20) {
        uVar12 = 0xfffe0000;
        puVar8 = *ppuVar10;
LAB_80055260:
        pbVar14 = param_1 + 2;
        *puVar8 = *puVar8 & (uVar12 | 0xffff);
      }
      break;
    case 0x17:
    case 0x19:
      goto switchD_80054f38_caseD_17;
    case 0x18:
      uVar12 = (uint)*pbVar14;
      pbVar14 = param_1 + 2;
      iVar13 = *(int *)(uVar12 * 4 + iGp000002e8);
      sVar4 = resident_msn_s16_80056148(pbVar14);
      if (sVar4 == -1) {
        if (uVar12 < 0x20) {
          puVar6 = *(undefined2 **)(uVar12 * 0x40 + iGp00000384 + 0x10);
        }
        else {
          puVar6 = *(undefined2 **)(uVar12 * 0x28 + iGp00000388 + -0x4f4);
        }
        *(undefined2 *)(iVar13 + 0x4e) = *puVar6;
      }
      else if (sVar4 == -2) {
        *(undefined2 *)(iVar13 + 0x4e) = uGp000004a4;
      }
      else {
        if (sVar4 == -3) {
          uGp000004a4 = *(undefined2 *)(iVar13 + 0x4e);
          pbVar14 = param_1 + 4;
          break;
        }
        *(short *)(iVar13 + 0x4e) = sVar4;
      }
    case 0x1e:
      pbVar14 = pbVar14 + 2;
      break;
    case 0x1a:
      bVar1 = *pbVar14;
      pbVar14 = param_1 + 2;
      *(uint *)(&DAT_800c6fd0 + (uint)bVar1 * 4) =
           *(uint *)(&DAT_800c6fd0 + (uint)bVar1 * 4) | 0x20000;
      break;
    case 0x1b:
      uVar12 = (uint)*pbVar14;
      pbVar14 = param_1 + 2;
      if (*pbVar14 == 1) {
        iVar13 = uVar12 * 4;
        puVar11 = (uint *)(&DAT_800c6fd0 + iVar13);
        *puVar11 = *puVar11 | 0x100;
        puVar8 = *(uint **)(iVar13 + iGp000002e8);
        *puVar8 = *puVar8 & 0xfffffe3f;
        puVar8 = *(uint **)(iVar13 + iGp000002e8);
        *puVar8 = *puVar8 | 0x80;
        *(undefined *)(*(int *)(&DAT_800c67a0 + iVar13) + 5) = 1;
        *(undefined *)(uVar12 * 0xc + -0x7ff3959e) = 1;
        *puVar11 = *puVar11 & 0xfffffdff;
      }
      else if (*pbVar14 == 0) {
        *(uint *)(&DAT_800c6fd0 + uVar12 * 4) = *(uint *)(&DAT_800c6fd0 + uVar12 * 4) & 0xfffffeff;
        *(undefined *)(*(int *)(&DAT_800c67a0 + uVar12 * 4) + 5) = 0;
        *(undefined *)(uVar12 * 0xc + -0x7ff3959e) = 0;
      }
      goto switchD_80054f38_caseD_17;
    case 0x1c:
      uVar12 = (uint)*pbVar14;
      pbVar14 = param_1 + 2;
      if (*pbVar14 == 1) {
        iVar13 = uVar12 * 4;
        puVar11 = (uint *)(&DAT_800c6fd0 + iVar13);
        *puVar11 = *puVar11 | 0x200;
        puVar8 = *(uint **)(iVar13 + iGp000002e8);
        *puVar8 = *puVar8 & 0xfffffe3f;
        puVar8 = *(uint **)(iVar13 + iGp000002e8);
        *puVar8 = *puVar8 | 0x40;
        *(undefined *)(*(int *)(&DAT_800c67a0 + iVar13) + 5) = 3;
        *(undefined *)(uVar12 * 0xc + -0x7ff3959e) = 2;
        *puVar11 = *puVar11 & 0xfffffeff;
        if (uVar12 == DAT_800c6d6e) {
          DAT_800c6d6e = resident_pair_drop_target_800464b0(0);
        }
      }
      else if (*pbVar14 == 0) {
        *(uint *)(&DAT_800c6fd0 + uVar12 * 4) = *(uint *)(&DAT_800c6fd0 + uVar12 * 4) & 0xfffffdff;
        *(undefined *)(*(int *)(&DAT_800c67a0 + uVar12 * 4) + 5) = 0;
        *(undefined *)(uVar12 * 0xc + -0x7ff3959e) = 0;
      }
      goto switchD_80054f38_caseD_17;
    case 0x1d:
      uVar12 = (uint)*pbVar14;
      if ((param_1[2] & 2) == 0) {
        *(uint *)(&DAT_800c6fd0 + uVar12 * 4) = *(uint *)(&DAT_800c6fd0 + uVar12 * 4) & 0xffffbfff;
      }
      else {
        *(uint *)(&DAT_800c6fd0 + uVar12 * 4) = *(uint *)(&DAT_800c6fd0 + uVar12 * 4) | 0x4000;
      }
      iVar13 = uVar12 * 4;
      if ((param_1[2] & 1) == 0) {
        uVar7 = *(uint *)(&DAT_800c6fd0 + iVar13) & 0xffff7fff;
      }
      else {
        uVar7 = *(uint *)(&DAT_800c6fd0 + iVar13) | 0x8000;
      }
      *(uint *)(&DAT_800c6fd0 + iVar13) = uVar7;
      pbVar14 = param_1 + 3;
      if (DAT_800c6d6e == uVar12) {
        DAT_800c6d6e = 0xff;
        resident_pair_drop_target_800464b0(0);
        resident_pair_add_800463b8(0,0xff);
      }
      break;
    case 0x1f:
      bVar1 = *pbVar14;
      *(undefined *)((uint)bVar1 * 0xb8 + iGp0000034c + 0x1c) = 0xff;
      pbVar14 = param_1 + 3;
      *(uint *)((uint)bVar1 * 0x40 + iGp00000384 + 0x24) = param_1[2] - 1;
      break;
    case 0x20:
      bVar1 = *pbVar14;
      pbVar14 = param_1 + 3;
      *(uint *)((uint)bVar1 * 0x28 + iGp00000388 + 0x14) = iGp000003bc + (uint)param_1[2] * 0x30;
      break;
    case 0x21:
      uVar12 = (uint)*pbVar14;
      pbVar14 = param_1 + 2;
      if (*pbVar14 == 1) {
        *(undefined **)(uVar12 * 0x40 + iGp00000384 + 0x14) = &DAT_800b20d4;
      }
      else if (*pbVar14 == 2) {
        *(undefined **)(uVar12 * 0x40 + iGp00000384 + 0x14) = &DAT_800b20fc;
      }
      else {
        *(uint *)(uVar12 * 0x40 + iGp00000384 + 0x14) =
             iGp000003b0 + (uint)*(byte *)(uVar12 * 0x2c + iGp0000038c + 3) * 0x28;
      }
      goto switchD_80054f38_caseD_17;
    case 0x22:
      bVar1 = *pbVar14;
      pbVar14 = param_1 + 2;
      if (*pbVar14 == 1) {
        *(uint *)(&DAT_800c6fd0 + (uint)bVar1 * 4) =
             *(uint *)(&DAT_800c6fd0 + (uint)bVar1 * 4) | 0x1000;
      }
      else {
        *(uint *)(&DAT_800c6fd0 + (uint)bVar1 * 4) =
             *(uint *)(&DAT_800c6fd0 + (uint)bVar1 * 4) & 0xffffefff;
      }
      goto switchD_80054f38_caseD_17;
    case 0x23:
      bVar1 = *pbVar14;
      pbVar14 = param_1 + 2;
      if (*pbVar14 == 1) {
        *(uint *)(&DAT_800c6fd0 + (uint)bVar1 * 4) =
             *(uint *)(&DAT_800c6fd0 + (uint)bVar1 * 4) | 0x2000;
      }
      else {
        *(uint *)(&DAT_800c6fd0 + (uint)bVar1 * 4) =
             *(uint *)(&DAT_800c6fd0 + (uint)bVar1 * 4) & 0xffffdfff;
      }
      goto switchD_80054f38_caseD_17;
    case 0x24:
      bVar1 = *pbVar14;
      if (param_1[2] == 1) {
        pbVar14 = param_1 + 3;
        resident_link_engage_8004c2c8();
      }
      else {
        pbVar14 = param_1 + 3;
        resident_link_release_8004c338(bVar1);
      }
      break;
    case 0x25:
      bVar1 = *pbVar14;
      local_40 = resident_msn_u32_80056164(param_1 + 2);
      local_40 = local_40 << 0xc;
      local_3c = resident_msn_u32_80056164(param_1 + 6);
      local_3c = local_3c << 0xc;
      local_38 = resident_msn_u32_80056164(param_1 + 10);
      local_38 = local_38 << 0xc;
      uVar5 = resident_msn_s16_80056148(param_1 + 0xe);
      local_30 = CONCAT22(local_30._2_2_,uVar5);
      uVar5 = resident_msn_s16_80056148(param_1 + 0x10);
      local_30 = CONCAT22(uVar5,(undefined2)local_30);
      uVar5 = resident_msn_s16_80056148(param_1 + 0x12);
      local_2c = CONCAT22(local_2c._2_2_,uVar5);
      pbVar14 = param_1 + 0x14;
      if (bVar1 == 0) {
        resident_player_place_80072780(&local_40);
      }
      else {
        iVar13 = *(int *)((uint)bVar1 * 4 + iGp000002e8);
        *(int *)(iVar13 + 8) = local_40;
        *(int *)(iVar13 + 0xc) = local_3c;
        *(int *)(iVar13 + 0x10) = local_38;
        *(undefined4 *)(iVar13 + 0x14) = local_34;
        *(undefined4 *)(iVar13 + 0x18) = local_30;
        *(undefined4 *)(iVar13 + 0x1c) = local_2c;
      }
      break;
    case 0x29:
      bVar1 = *pbVar14;
      sVar4 = resident_msn_s16_80056148(param_1 + 2);
      pbVar14 = param_1 + 4;
      resident_radio_schedule_cue_80056234(bVar1,(int)sVar4);
      break;
    case 0x2a:
      bVar1 = *pbVar14;
      pbVar14 = param_1 + 3;
      resident_sound_queue_push_8002f294(bVar1,param_1[2]);
      break;
    case 0x2b:
      bVar1 = *pbVar14;
      pbVar14 = param_1 + 2;
      iVar13 = 0;
      if (bVar1 != 0) {
        do {
          bVar2 = *pbVar14;
          pbVar15 = pbVar14 + 1;
          pbVar14 = pbVar14 + 2;
          iVar13 = iVar13 + 1;
          resident_sound_queue_push_8002f294(bVar2,*pbVar15);
        } while (iVar13 < (int)(uint)bVar1);
      }
      break;
    case 0x2d:
      bVar1 = *pbVar14;
      pbVar14 = param_1 + 2;
      *(byte *)(iGp00000340 + 0x1e) = bVar1;
      break;
    case 0x2e:
      *(undefined *)(iGp00000340 + 0x20) = 0;
      break;
    case 0x2f:
      bVar1 = *pbVar14;
      pbVar14 = param_1 + 2;
      *(byte *)(iGp00000340 + 0x1f) = bVar1;
      break;
    case 0x30:
      *(undefined *)(iGp00000340 + 0x21) = 0;
      break;
    case 0x31:
      *(char *)(iGp00000340 + 0x22) = *(char *)(iGp00000340 + 0x22) + '\x01';
      break;
    case 0x32:
      *(undefined *)(iGp00000340 + 0x22) = 0;
      break;
    case 0x33:
      resident_message_show_8004ceb0(*(undefined *)(iGp00000340 + 0x2b));
      break;
    case 0x34:
      bVar1 = *pbVar14;
      pbVar14 = param_1 + 2;
      *(byte *)(iGp00000340 + 0x2b) = bVar1;
      break;
    case 0x35:
      *(char *)(iGp00000340 + 0x20) = *(char *)(iGp00000340 + 0x20) << 1;
      break;
    case 0x36:
      bVar1 = *pbVar14;
      pbVar14 = param_1 + 2;
      *(byte *)(iGp00000340 + 0x2c) = bVar1;
      break;
    case 0x37:
      resident_lwt_music_play_selector_80025178(*(undefined *)(iGp00000340 + 0x2c));
      break;
    case 0x38:
      resident_music_play_selector_8005697c(*pbVar14);
switchD_80054f38_caseD_17:
      pbVar14 = pbVar14 + 1;
      break;
    case 0x39:
      bVar1 = *pbVar14;
      pbVar14 = param_1 + 2;
      *(byte *)(iGp00000340 + 0x1c) = bVar1;
      break;
    case 0x3a:
      sVar4 = resident_msn_s16_80056148(pbVar14);
      pbVar14 = param_1 + 3;
      *(int *)(iGp00000340 + 0x14) = (int)sVar4;
      break;
    case 0x3b:
      resident_world_flag4_8005f0e4(1);
      break;
    case 0x3c:
      uVar9 = *(undefined4 *)(iGp00000340 + 0xc);
LAB_80055ab0:
      pbVar14 = (byte *)resident_msn_if_less_80055c4c(pbVar14,uVar9);
      break;
    case 0x3d:
      pbVar14 = (byte *)resident_entry_80056080(pbVar14);
      break;
    case 0x3e:
      pbVar14 = (byte *)resident_entry_800560e4(pbVar14);
      break;
    case 0x46:
      *(byte *)(iGp00000340 + 0x2a) = *(byte *)(iGp00000340 + 0x2a) | 2;
      bVar1 = *pbVar14;
      pbVar14 = param_1 + 2;
      *(byte *)(iGp00000340 + 0x3e) = bVar1;
      break;
    case 0x47:
      pbVar14 = param_1 + 2;
      *(byte *)(iGp00000340 + 0x2a) = *(byte *)(iGp00000340 + 0x2a) | 4;
      break;
    case 0x48:
      *(byte *)(iGp00000340 + 0x31) = *pbVar14;
      uVar5 = resident_msn_s16_80056148(param_1 + 2);
      pbVar14 = param_1 + 4;
      *(undefined2 *)(iGp00000340 + 0x32) = uVar5;
      break;
    case 0x49:
      *(undefined *)(iGp00000340 + 0x30) = 1;
      *(undefined2 *)(iGp00000340 + 0x1a) = 0;
      break;
    case 0x4a:
      *(byte *)(iGp00000340 + 0x34) = *pbVar14;
      *(byte *)(iGp00000340 + 0x35) = param_1[2];
      *(byte *)(iGp00000340 + 0x36) = param_1[3];
      pbVar14 = param_1 + 5;
      *(byte *)(iGp00000340 + 0x37) = param_1[4];
      break;
    case 0x4b:
      sVar4 = resident_msn_s16_80056148(pbVar14);
      pbVar14 = param_1 + 3;
      *(int *)(iGp00000340 + 4) = *(int *)(iGp00000340 + 4) + (int)sVar4;
      break;
    case 0x4c:
      *(byte *)(iGp00000340 + 0x34) = *pbVar14;
      uVar5 = resident_msn_s16_80056148(param_1 + 2);
      *(undefined2 *)(iGp00000340 + 0x38) = uVar5;
      uVar5 = resident_msn_s16_80056148(param_1 + 4);
      pbVar14 = param_1 + 6;
      *(undefined2 *)(iGp00000340 + 0x3a) = uVar5;
    }
    param_1 = pbVar14;
    bVar1 = *pbVar14;
  }
switchD_80054f38_caseD_0:
                    /* WARNING: This code block may not be properly labeled as switch case */
  return pbVar14;
}

