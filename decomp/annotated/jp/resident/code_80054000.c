/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800540e0 */
/* upstream candidate. loop / invokes rand */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_mission_frame_800540e0(void)

{
  short sVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar8 = *(int *)(iGp000002e0 + 4);
  iVar7 = *(int *)(iGp000002e0 + 8);
  if (iVar8 == 2) {
    if (((*(short *)(puGp000002ec + 0xe3) == 0xf) && (iVar7 == 0)) &&
       (*(int *)(iGp000002e0 + 0xc) == 0)) {
      resident_scenery_fires_8009423c(3);
    }
    if (((*(short *)(puGp000002ec + 0xe3) == 0x23) && (*(int *)(iGp000002e0 + 8) == 0)) &&
       (*(int *)(iGp000002e0 + 0xc) == 0)) {
      resident_scenery_fires_8009423c(4);
    }
    if ((*(short *)(puGp000002ec + 0xe3) == 0x2e) && (*(int *)(iGp000002e0 + 0xc) == 0)) {
      if (*(int *)(iGp000002e0 + 8) == 0) {
        resident_scenery_fires_8009423c(1);
      }
      if (*(int *)(iGp000002e0 + 8) == 1) {
        resident_scenery_fires_8009423c(2);
      }
    }
  }
  if (iVar8 != 4) goto LAB_80054d08;
  iVar6 = 0;
  if ((~*puGp000002ec & 0x20000000) != 0) {
    iVar5 = iVar7 << 6;
    iVar4 = iVar7 << 5;
    do {
      if (puGp00000340[4] == (uint)*(ushort *)(iGp00000338 + iVar4 + 0x158)) {
        resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + iVar5 + 0x48));
      }
      iVar5 = iVar5 + 4;
      iVar6 = iVar6 + 1;
      iVar4 = iVar4 + 2;
    } while (iVar6 < 0x10);
    if ((*(char *)((int)puGp00000340 + 0x1e) != '\0') &&
       (*(char *)((int)puGp00000340 + 0x1e) == *(char *)(puGp00000340 + 8))) {
      resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + iVar7 * 4 + 0x28));
    }
    if ((*(char *)((int)puGp00000340 + 0x1f) != '\0') &&
       (*(char *)((int)puGp00000340 + 0x1f) == *(char *)((int)puGp00000340 + 0x21))) {
      resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + iVar7 * 4 + 0x38));
    }
    if ((*(short *)(puGp000002ec + 0xe3) != 9) || (*(int *)(iGp000002e0 + 8) == 0)) {
      puGp00000340[3] = puGp00000340[3] + 1;
    }
    puGp00000340[4] = puGp00000340[4] + 1;
    if (*(char *)(puGp00000340 + 7) == '\0') {
      puGp00000340[5] = puGp00000340[3];
    }
    else if (*(char *)(puGp00000340 + 7) == '\x01') {
      if ((int)puGp00000340[5] < 1) {
        puGp00000340[5] = 0;
      }
      else {
        puGp00000340[5] = puGp00000340[5] - 1;
      }
    }
  }
  *puGp00000340 = *puGp00000340 & 0xffffffef;
  if ((*(short *)(puGp000002ec + 0xe3) == 3) && (*(int *)(iGp000002e0 + 8) == 0)) {
    if ((~*puGp000002ec & 0x20000000) == 0) goto LAB_80054d08;
    iVar7 = *(int *)(_DAT_800c6ed8 + 4);
    if (iVar7 < 0x1000) {
      if (iVar7 < 0x100) {
        uVar2 = puGp00000340[1] + 3;
      }
      else if (iVar7 < 0x400) {
        uVar2 = puGp00000340[1] + 2;
      }
      else {
        uVar2 = puGp00000340[1] + 1;
      }
      puGp00000340[1] = uVar2;
      *puGp00000340 = *puGp00000340 | 0x10;
    }
  }
  if ((~*puGp000002ec & 0x20000000) == 0) goto LAB_80054d08;
  sVar1 = *(short *)(puGp000002ec + 0xe3);
  if (((sVar1 == 0xe) || (sVar1 == 0x35)) && (*(int *)(iGp000002e0 + 8) == 0)) {
    if (*(int *)(iGp000002e0 + 0xc) == 0x3c) {
      if (sVar1 == 0xe) {
        *(short *)(puGp00000340 + 6) = *(short *)(iGp0000033c + 0x20) + -0x97;
      }
      if (*(short *)(puGp000002ec + 0xe3) == 0x35) {
        *(short *)(puGp00000340 + 6) = *(short *)(iGp0000033c + 0x20) + -0x79;
      }
      *puGp00000340 = *puGp00000340 & 0xfffffffd;
    }
    *(short *)(puGp00000340 + 6) = *(short *)(puGp00000340 + 6) + 1;
    if ((*puGp00000340 & 2) == 0) {
      *(undefined *)(puGp00000340 + 7) = 0;
      if ((int)*(short *)(puGp00000340 + 6) == *(short *)(iGp0000033c + 0x20) + -0x96) {
        resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + 0x148));
      }
      if (*(short *)(puGp00000340 + 6) == *(short *)(iGp0000033c + 0x20)) {
        resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + 0x14c));
        *(undefined2 *)(puGp00000340 + 6) = 0;
        *puGp00000340 = *puGp00000340 | 2;
        uVar3 = 0x11;
        if (*(short *)(puGp000002ec + 0xe3) == 0x35) {
          uVar3 = 0x20;
        }
        resident_message_show_8004ceb0(uVar3);
      }
    }
    else {
      *(undefined *)(puGp00000340 + 7) = 1;
      puGp00000340[5] = (int)*(short *)(iGp0000033c + 0x22) - (int)*(short *)(puGp00000340 + 6);
      if (*(short *)(puGp000002ec + 0xe3) == 0xe) {
        if ((int)*(short *)(puGp00000340 + 6) == *(short *)(iGp0000033c + 0x22) + -600) {
          resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + 0x150));
        }
        if ((*(short *)(iGp0000033c + 0x22) + -600 <= (int)*(short *)(puGp00000340 + 6)) &&
           (-0x4e20000 < *(int *)(*piGp000002e8 + 0xc))) {
          resident_warning_raise_8004287c(6);
        }
      }
      if (*(short *)(puGp00000340 + 6) == *(short *)(iGp0000033c + 0x22)) {
        if (*(short *)(puGp000002ec + 0xe3) == 0x35) {
          resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + 0x150));
        }
        *(undefined2 *)(puGp00000340 + 6) = 0;
        *puGp00000340 = *puGp00000340 & 0xfffffffd;
      }
    }
  }
  if ((*(short *)(puGp000002ec + 0xe3) == 0xe) && (*(int *)(iGp000002e0 + 8) == 0)) {
    uVar2 = *puGp00000340;
    if ((~uVar2 & 1) != 0) {
      if ((uVar2 & 2) == 0) {
        if (-0x4e20000 < *(int *)(*piGp000002e8 + 0xc)) {
          *puGp00000340 = uVar2 | 1;
          resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + 0x154));
        }
        if ((*puGp00000340 & 2) == 0) goto LAB_800547d0;
      }
      if (-0x4e20000 < *(int *)(*piGp000002e8 + 0xc)) {
        uVar3 = resident_noise_overlay_80084474(*(int *)(iGp000002e0 + 0x10) + 4,*(undefined4 *)(iGp000002e0 + 0x14),
                             0x2fd);
        *(undefined4 *)(iGp000002e0 + 0x14) = uVar3;
      }
    }
  }
LAB_800547d0:
  if ((*(short *)(puGp000002ec + 0xe3) == 6) && (*(int *)(*piGp000002e8 + 0xc) < -0xa00000)) {
    resident_radio_stop_80056518();
    resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + 0x148));
  }
  if (*(short *)(puGp000002ec + 0xe3) == 0xd) {
    if ((*puGp00000340 & 0x20) == 0) {
      iGp0000049c = 0;
    }
    else {
      iGp0000049c = iGp0000049c + 1;
    }
    if (iGp0000049c == 18000) {
      resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + 0x148));
    }
  }
  if (((*(short *)(puGp000002ec + 0xe3) == 0x2c) && (*(int *)(iGp000002e0 + 8) == 0)) &&
     ((~*puGp00000340 & 1) != 0)) {
    iVar7 = *piGp000002e8;
    if (*(int *)(iVar7 + 0xc) < -0x600000) {
      resident_warning_raise_8004287c(4);
    }
    if (*(int *)(iVar7 + 0xc) < -0x800000) {
      *puGp00000340 = *puGp00000340 | 1;
      resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + 0x148));
    }
    if (((*(int *)(iVar7 + 8) + 0x1f3ffffU < 0x7147fff) && (-0x4650000 < *(int *)(iVar7 + 0x10))) &&
       (*(int *)(iVar7 + 0x10) < 0x1388000)) {
      *puGp00000340 = *puGp00000340 | 1;
      resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + 0x14c));
    }
  }
  if (((*(short *)(puGp000002ec + 0xe3) == 0x1e) && (*(int *)(iGp000002e0 + 8) == 0)) &&
     (*(int *)(iGp000002e0 + 0xc) - 0x4b0U < 0xa8d)) {
    uVar2 = rand();
    *puGp000002ec = *puGp000002ec | 0x10000000;
    iVar7 = *(int *)(iGp000002e0 + 0xc);
    if (iVar7 == 0x4b0) {
      resident_music_briefing_80056a10();
      iGp000004a0 = 0;
      goto LAB_80054b08;
    }
    if (iVar7 < 0x528) {
      iVar6 = iGp000004a0 + 0x12;
joined_r0x80054aac:
      if (0x7ff < iGp000004a0) goto LAB_80054b08;
LAB_80054b04:
      iGp000004a0 = iVar6;
    }
    else {
      iVar6 = 0x800;
      if (iVar7 < 0x5a0) goto LAB_80054b04;
      if (iVar7 < 0xc4e) {
        iVar6 = (uVar2 & 0xff) + 0x300;
        goto LAB_80054b04;
      }
      if (iVar7 < 0xd7a) {
        iVar6 = iGp000004a0 + 8;
        goto joined_r0x80054aac;
      }
      if (iVar7 < 0xdd4) {
        iVar6 = iGp000004a0 + 0x10;
        if (iGp000004a0 < 0x800) goto LAB_80054b04;
      }
      else {
        iVar6 = -0x800;
        if ((iVar7 < 0xe88) || ((iVar7 < 0xf3c && (iVar6 = iGp000004a0 + 0x10, iGp000004a0 < 0))))
        goto LAB_80054b04;
      }
    }
LAB_80054b08:
    uVar3 = resident_noise_overlay_80084474(*(int *)(iGp000002e0 + 0x10) + 4,*(undefined4 *)(iGp000002e0 + 0x14),
                         iGp000004a0);
    *(undefined4 *)(iGp000002e0 + 0x14) = uVar3;
  }
  if (*(short *)(puGp000002ec + 0xe3) == 0x2a) {
    iVar7 = *(int *)(*piGp000002e8 + 0xc);
    uVar2 = *(uint *)(iGp000002e0 + 0xc) & 0x1f;
    if ((-1 < iVar7) && (uVar2 == 0)) {
      resident_zone_penalty_80076fa4();
    }
    if ((0x1387fff < iVar7) && (uVar2 == 0x10)) {
      resident_zone_penalty_80076fa4();
    }
    if ((0x1f3ffff < iVar7) && ((uVar2 == 8 || (uVar2 == 0x18)))) {
      resident_zone_penalty_80076fa4();
    }
  }
  uVar2 = *puGp00000340;
  *puGp00000340 = uVar2 & 0xfffffffb;
  if ((*(short *)(puGp000002ec + 0xe3) == 0x17) && (*(int *)(iGp000002e0 + 8) == 0)) {
    iVar6 = *piGp000002e8;
    iVar7 = *(int *)(iVar6 + 8);
    if (iVar7 < 0) {
      iVar7 = -iVar7;
    }
    if (iVar7 < 0x9470000) {
      iVar7 = *(int *)(iVar6 + 0x10);
      if (iVar7 < 0) {
        iVar7 = -iVar7;
      }
      if ((iVar7 < 0x9470000) && (-0x3c00000 < *(int *)(iVar6 + 0xc))) {
        *puGp00000340 = uVar2 & 0xfffffffb | 4;
      }
    }
  }
  if (*(short *)(puGp000002ec + 0xe3) == 0x37) {
    if (puGp000002ec[0xe5] == 0) {
      if (*(int *)(*piGp000002e8 + 0x10) < 0x11d28001) goto LAB_80054d08;
      uVar3 = *(undefined4 *)(iGp00000338 + 0x14c);
    }
    else {
      if (*(int *)(*piGp000002e8 + 0x10) < 0x343f0001) goto LAB_80054d08;
      uVar3 = *(undefined4 *)(iGp00000338 + 0x148);
    }
    resident_script_dispatch_80054ebc(uVar3);
  }
LAB_80054d08:
  if ((iVar8 == 0x800) && ((~*puGp000002ec & 0x20000000) != 0)) {
    if (*(char *)(puGp00000340 + 7) == '\0') {
      puGp00000340[5] = puGp00000340[3];
    }
    else if ((*(char *)(puGp00000340 + 7) == '\x01') && (0 < (int)puGp00000340[5])) {
      puGp00000340[5] = puGp00000340[5] - 1;
    }
    else {
      puGp00000340[5] = 0;
    }
  }
  if ((*(uint *)(iGp000002e0 + 4) & 0x102c0e) != 0) {
    resident_radio_update_8005628c();
  }
  return;
}



/* 80054dbc */
/* upstream candidate. visible returns 4, 3, 1 */


undefined4 resident_mission_grade_80054dbc(void)

{
  char cVar1;
  undefined4 uVar2;
  uint uVar3;
  
  cVar1 = *(char *)(iGp00000340 + 0x34);
  uVar2 = 5;
  if (cVar1 != -1) {
    if (cVar1 == '\0') {
      return 4;
    }
    if (cVar1 == '\x01') {
      if (((uint)*(byte *)(iGp00000340 + 0x37) <
           (uint)*(byte *)(iGp00000340 + 0xb) + (uint)*(byte *)(iGp00000340 + 0x21)) ||
         (uVar3 = (uint)*(byte *)(iGp00000340 + 0x2e) + (uint)*(byte *)(iGp00000340 + 0x2d),
         uVar3 < *(byte *)(iGp00000340 + 0x36))) {
        return 3;
      }
      uVar2 = 2;
      if (*(byte *)(iGp00000340 + 0x35) <= uVar3) {
        return 1;
      }
    }
    else {
      uVar2 = 4;
      if (cVar1 == '\x02') {
        if (*(int *)(iGp00000340 + 0xc) < (int)(uint)*(ushort *)(iGp00000340 + 0x38)) {
          return 1;
        }
        uVar2 = 2;
        if ((int)(uint)*(ushort *)(iGp00000340 + 0x3a) <= *(int *)(iGp00000340 + 0xc)) {
          return 3;
        }
      }
      else if (cVar1 == '\x04') {
        if ((int)(uint)*(ushort *)(iGp00000340 + 0x38) <= *(int *)(iGp00000340 + 4)) {
          return 1;
        }
        uVar2 = 3;
        if ((int)(uint)*(ushort *)(iGp00000340 + 0x3a) <= *(int *)(iGp00000340 + 4)) {
          uVar2 = 2;
        }
      }
    }
  }
  return uVar2;
}



/* 80054ebc */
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
      resident_music_play_selector_8005697c(*(undefined *)(iGp00000340 + 0x2c));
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



/* 80055c4c */
/* upstream candidate. Purpose unresolved */


byte * resident_msn_if_less_80055c4c(int param_1,int param_2)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  
  iVar2 = resident_msn_u32_80056164();
  bVar1 = *(byte *)(param_1 + 4);
  if (iVar2 < param_2) {
    pbVar3 = (byte *)(param_1 + 5) + *(byte *)(param_1 + 5);
  }
  else {
    pbVar3 = (byte *)(param_1 + 6);
  }
  resident_script_dispatch_80054ebc(pbVar3);
  return (byte *)(param_1 + 4) + bVar1;
}



/* 80055cbc */
/* upstream candidate. Purpose unresolved */


byte * resident_msn_if_score_80055cbc(int param_1)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  
  iVar2 = resident_msn_u32_80056164();
  bVar1 = *(byte *)(param_1 + 4);
  if (*(int *)(iGp00000340 + 4) < iVar2) {
    pbVar3 = (byte *)(param_1 + 5) + *(byte *)(param_1 + 5);
  }
  else {
    pbVar3 = (byte *)(param_1 + 6);
  }
  resident_script_dispatch_80054ebc(pbVar3);
  return (byte *)(param_1 + 4) + bVar1;
}



/* 80055d2c */
/* unresolved. Purpose unresolved */


byte * resident_entry_80055d2c(byte *param_1)

{
  byte bVar1;
  byte *pbVar2;
  
  bVar1 = param_1[1];
  if (*(byte *)(iGp00000340 + 0x22) < *param_1) {
    pbVar2 = param_1 + 2 + param_1[2];
  }
  else {
    pbVar2 = param_1 + 3;
  }
  resident_script_dispatch_80054ebc(pbVar2);
  return param_1 + 1 + bVar1;
}



/* 80055d94 */
/* unresolved. Purpose unresolved */


byte * resident_entry_80055d94(byte *param_1)

{
  byte bVar1;
  byte *pbVar2;
  
  bVar1 = param_1[1];
  if (*param_1 < *(byte *)(iGp00000340 + 0x21)) {
    pbVar2 = param_1 + 2 + param_1[2];
  }
  else {
    pbVar2 = param_1 + 3;
  }
  resident_script_dispatch_80054ebc(pbVar2);
  return param_1 + 1 + bVar1;
}



/* 80055dfc */
/* unresolved. Purpose unresolved */


byte * resident_entry_80055dfc(byte *param_1)

{
  byte bVar1;
  byte *pbVar2;
  
  bVar1 = param_1[1];
  if (*(byte *)(iGp00000340 + 0x20) < *param_1) {
    pbVar2 = param_1 + 2 + param_1[2];
  }
  else {
    pbVar2 = param_1 + 3;
  }
  resident_script_dispatch_80054ebc(pbVar2);
  return param_1 + 1 + bVar1;
}



/* 80055e64 */
/* upstream candidate. Purpose unresolved */


byte * resident_msn_if_flag47_80055e64(int param_1)

{
  byte bVar1;
  byte *pbVar2;
  
  resident_msn_u32_80056164();
  bVar1 = *(byte *)(param_1 + 4);
  if (*(char *)(iGp00000340 + 0x2f) == '\x01') {
    pbVar2 = (byte *)(param_1 + 6);
  }
  else {
    pbVar2 = (byte *)(param_1 + 5) + *(byte *)(param_1 + 5);
  }
  resident_script_dispatch_80054ebc(pbVar2);
  return (byte *)(param_1 + 4) + bVar1;
}



/* 80055ed8 */
/* upstream candidate. Purpose unresolved */


byte * resident_msn_if_kills_80055ed8(byte *param_1)

{
  byte bVar1;
  byte *pbVar2;
  
  bVar1 = *param_1;
  if (*(byte *)(iGp00000340 + 0x2d) < *(byte *)(iGp00000340 + 0x2e)) {
    pbVar2 = param_1 + 2;
  }
  else {
    pbVar2 = param_1 + 1 + param_1[1];
  }
  resident_script_dispatch_80054ebc(pbVar2);
  return param_1 + bVar1;
}



/* 80055f3c */
/* upstream candidate. Purpose unresolved */


byte * resident_msn_if_scene_flag_80055f3c(byte *param_1)

{
  byte bVar1;
  byte *pbVar2;
  
  bVar1 = param_1[1];
  if (*(char *)((uint)*param_1 + iGp000002ec + 0xd0c) == '\0') {
    pbVar2 = param_1 + 2 + param_1[2];
  }
  else {
    pbVar2 = param_1 + 3;
  }
  resident_script_dispatch_80054ebc(pbVar2);
  return param_1 + 1 + bVar1;
}



/* 80055fa4 */
/* upstream candidate. invokes rand */


byte * resident_msn_if_random_80055fa4(byte *param_1)

{
  byte bVar1;
  uint uVar2;
  byte *pbVar3;
  
  bVar1 = *param_1;
  uVar2 = rand();
  pbVar3 = param_1 + 2;
  if ((uVar2 & 1) == 0) {
    pbVar3 = param_1 + 1 + param_1[1];
  }
  resident_script_dispatch_80054ebc(pbVar3);
  return param_1 + bVar1;
}



/* 80056004 */
/* upstream candidate. Purpose unresolved */


byte * resident_msn_if_hp_80056004(byte *param_1)

{
  byte bVar1;
  byte *pbVar2;
  
  bVar1 = param_1[2];
  if (*(short *)(*(int *)((uint)*param_1 * 4 + iGp000002e8) + 0x4e) < (short)(ushort)param_1[1]) {
    pbVar2 = param_1 + 3 + param_1[3];
  }
  else {
    pbVar2 = param_1 + 4;
  }
  resident_script_dispatch_80054ebc(pbVar2);
  return param_1 + 2 + bVar1;
}



/* 80056080 */
/* unresolved. Purpose unresolved */


byte * resident_entry_80056080(char *param_1)

{
  byte bVar1;
  byte *pbVar2;
  
  bVar1 = param_1[1];
  if (*param_1 == *(char *)(iGp000002e0 + 8)) {
    pbVar2 = (byte *)(param_1 + 3);
  }
  else {
    pbVar2 = (byte *)(param_1 + 2 + (byte)param_1[2]);
  }
  resident_script_dispatch_80054ebc(pbVar2);
  return (byte *)(param_1 + 1 + bVar1);
}



/* 800560e4 */
/* unresolved. Purpose unresolved */


byte * resident_entry_800560e4(char *param_1)

{
  byte bVar1;
  byte *pbVar2;
  
  bVar1 = param_1[1];
  if (*param_1 == *(char *)(iGp000002ec + 0x394)) {
    pbVar2 = (byte *)(param_1 + 3);
  }
  else {
    pbVar2 = (byte *)(param_1 + 2 + (byte)param_1[2]);
  }
  resident_script_dispatch_80054ebc(pbVar2);
  return (byte *)(param_1 + 1 + bVar1);
}



/* 80056148 */
/* upstream candidate. body: return (int)*param_1; */


int resident_msn_s16_80056148(short *param_1)

{
  return (int)*param_1;
}



/* 80056164 */
/* upstream candidate. body: return *param_1; */


undefined4 resident_msn_u32_80056164(undefined4 *param_1)

{
  return *param_1;
}



/* 80056198 */
/* upstream candidate. loop */


void resident_radio_setup_80056198(void)

{
  int iVar1;
  int iVar2;
  
  piGp000004c0 = (int *)(DAT_800bcf50 + *(int *)(DAT_800bcf50 + 0x14));
  iGp000004b0 = *piGp000004c0;
  piGp000004c0 = piGp000004c0 + 1;
  piGp000004b8 = piGp000004c0 + iGp000004b0;
  puGp000004ac = (undefined4 *)resident_mem_alloc_80027410(0x18);
  *puGp000004ac = 0xff;
  iVar1 = 0;
  do {
    *(undefined *)((int)puGp000004ac + iVar1 + 0x14) = 0xff;
    iVar2 = iVar1 + 1;
    *(undefined2 *)((int)puGp000004ac + iVar1 * 2 + 0xc) = 0;
    *(undefined2 *)((int)puGp000004ac + iVar1 * 2 + 4) = 0;
    iVar1 = iVar2;
  } while (iVar2 < 4);
  resident_radio_script_alloc_800566f0();
  uGp000004b4 = 0;
  return;
}



/* 800561a0 */
/* unresolved. loop */


void resident_entry_800561a0(void)

{
  int in_v0;
  int iVar1;
  int iVar2;
  
  piGp000004c0 = (int *)(in_v0 + *(int *)(in_v0 + 0x14));
  iGp000004b0 = *piGp000004c0;
  piGp000004c0 = piGp000004c0 + 1;
  piGp000004b8 = piGp000004c0 + iGp000004b0;
  puGp000004ac = (undefined4 *)resident_mem_alloc_80027410(0x18);
  *puGp000004ac = 0xff;
  iVar1 = 0;
  do {
    *(undefined *)((int)puGp000004ac + iVar1 + 0x14) = 0xff;
    iVar2 = iVar1 + 1;
    *(undefined2 *)((int)puGp000004ac + iVar1 * 2 + 0xc) = 0;
    *(undefined2 *)((int)puGp000004ac + iVar1 * 2 + 4) = 0;
    iVar1 = iVar2;
  } while (iVar2 < 4);
  resident_radio_script_alloc_800566f0();
  uGp000004b4 = 0;
  return;
}



/* 80056234 */
/* reviewed. Scans the cue queue for a free slot and stores a cue index with its delay. */


void resident_radio_schedule_cue_80056234(undefined param_1,undefined2 param_2)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    if (*(char *)(iGp000004ac + iVar1 + 0x14) == -1) {
      *(undefined *)(iGp000004ac + iVar1 + 0x14) = param_1;
      iVar1 = iGp000004ac + iVar1 * 2;
      *(undefined2 *)(iVar1 + 0xc) = param_2;
      *(undefined2 *)(iVar1 + 4) = 0;
      return;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 < 4);
  return;
}



/* 8005628c */
/* upstream candidate. loop */


void resident_radio_update_8005628c(void)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  uint uVar4;
  
  iVar3 = 0;
  if ((~*puGp000002ec & 0x20000000) != 0) {
    do {
      uVar4 = (uint)*(byte *)((int)puGp000004ac + iVar3 + 0x14);
      if (uVar4 != 0xff) {
        if (*(short *)((int)puGp000004ac + iVar3 * 2 + 4) ==
            *(short *)((int)puGp000004ac + iVar3 * 2 + 0xc)) {
          if (*puGp000004ac == 0xff) {
            if (*(char *)(puGp000002ec + 0xe7) == '\x01') {
              resident_radio_hold_80041654();
              iVar1 = resident_radio_hold_state_80041670();
              if (iVar1 != 2) {
                iGp000004b4 = 3;
                goto LAB_800563d8;
              }
            }
            pcVar2 = (char *)(uVar4 * 4 + iGp000004c0);
            if (*pcVar2 == '\0') {
              resident_radio_begin_stream_cue_800565e8(pcVar2[1]);
            }
            else {
              resident_radio_play_script_8005671c(iGp000004b8 + *(short *)(pcVar2 + 2) * 4);
            }
            *puGp000002ec = *puGp000002ec | 0x10000000;
            *puGp000004ac = uVar4;
            *(undefined *)((int)puGp000004ac + iVar3 + 0x14) = 0xff;
          }
        }
        else if ((~*puGp000002ec & 0x20000000) != 0) {
          *(short *)((int)puGp000004ac + iVar3 * 2 + 4) =
               *(short *)((int)puGp000004ac + iVar3 * 2 + 4) + 1;
        }
      }
LAB_800563d8:
      iVar3 = iVar3 + 1;
    } while (iVar3 < 4);
  }
  iVar3 = resident_radio_stream_update_80056634();
  iVar1 = resident_radio_step_timed_sequence_80056778();
  if ((((iVar3 == 0) && (iVar1 == 0)) && (iVar3 = resident_radio_face_busy_8002d544(), iVar3 == 0)) && (iGp000004b4 != 3)
     ) {
    if ((iGp000004b4 != 0) && ((*(uint *)(iGp000002e0 + 4) & 4) != 0)) {
      *puGp000002ec = *puGp000002ec & 0xefffffff;
    }
    iGp000004b4 = 0;
    *puGp000004ac = 0xff;
  }
  if ((*puGp000004ac == 0xff) && (DAT_800bce8e != '\0')) {
    DAT_800bce8e = '\0';
    resident_radio_close_panel_8004197c(1);
  }
  if (*(char *)(puGp000002ec + 0xe7) == '\x01') {
    if (*puGp000004ac == 0xff) {
      resident_radio_unhold_8004167c();
    }
    else {
      resident_radio_hold_80041654();
    }
  }
  return;
}



/* 80056290 */
/* unresolved. loop */


void resident_entry_80056290(void)

{
  uint *in_v0;
  int iVar1;
  char *pcVar2;
  int iVar3;
  uint uVar4;
  
  iVar3 = 0;
  if ((~*in_v0 & 0x20000000) != 0) {
    do {
      uVar4 = (uint)*(byte *)((int)puGp000004ac + iVar3 + 0x14);
      if (uVar4 != 0xff) {
        if (*(short *)((int)puGp000004ac + iVar3 * 2 + 4) ==
            *(short *)((int)puGp000004ac + iVar3 * 2 + 0xc)) {
          if (*puGp000004ac == 0xff) {
            if (*(char *)(puGp000002ec + 0xe7) == '\x01') {
              resident_radio_hold_80041654();
              iVar1 = resident_radio_hold_state_80041670();
              if (iVar1 != 2) {
                iGp000004b4 = 3;
                goto LAB_800563d8;
              }
            }
            pcVar2 = (char *)(uVar4 * 4 + iGp000004c0);
            if (*pcVar2 == '\0') {
              resident_radio_begin_stream_cue_800565e8(pcVar2[1]);
            }
            else {
              resident_radio_play_script_8005671c(iGp000004b8 + *(short *)(pcVar2 + 2) * 4);
            }
            *puGp000002ec = *puGp000002ec | 0x10000000;
            *puGp000004ac = uVar4;
            *(undefined *)((int)puGp000004ac + iVar3 + 0x14) = 0xff;
          }
        }
        else if ((~*puGp000002ec & 0x20000000) != 0) {
          *(short *)((int)puGp000004ac + iVar3 * 2 + 4) =
               *(short *)((int)puGp000004ac + iVar3 * 2 + 4) + 1;
        }
      }
LAB_800563d8:
      iVar3 = iVar3 + 1;
    } while (iVar3 < 4);
  }
  iVar3 = resident_radio_stream_update_80056634();
  iVar1 = resident_radio_step_timed_sequence_80056778();
  if ((((iVar3 == 0) && (iVar1 == 0)) && (iVar3 = resident_radio_face_busy_8002d544(), iVar3 == 0)) && (iGp000004b4 != 3)
     ) {
    if ((iGp000004b4 != 0) && ((*(uint *)(iGp000002e0 + 4) & 4) != 0)) {
      *puGp000002ec = *puGp000002ec & 0xefffffff;
    }
    iGp000004b4 = 0;
    *puGp000004ac = 0xff;
  }
  if ((*puGp000004ac == 0xff) && (DAT_800bce8e != '\0')) {
    DAT_800bce8e = '\0';
    resident_radio_close_panel_8004197c(1);
  }
  if (*(char *)(puGp000002ec + 0xe7) == '\x01') {
    if (*puGp000004ac == 0xff) {
      resident_radio_unhold_8004167c();
    }
    else {
      resident_radio_hold_80041654();
    }
  }
  return;
}



/* 8005650c */
/* upstream candidate. body: return uGp000004b4; */


undefined4 resident_radio_busy_8005650c(void)

{
  return uGp000004b4;
}



/* 80056518 */
/* upstream candidate. loop / visible returns 0 */


undefined4 resident_radio_stop_80056518(void)

{
  int iVar1;
  int iVar2;
  
  if (iGp000004b4 == 1) {
    resident_cd_cancel_streams_8002c71c(0);
  }
  else if (iGp000004b4 == 2) {
    if (*(char *)(iGp000004bc + 7) != -1) {
      resident_voice_release_8002dda8(*(char *)(iGp000004bc + 7));
    }
    resident_radio_play_script_8005671c(0);
  }
  else if (iGp000004b4 == 3) {
    iGp000004b4 = 0;
    resident_radio_unhold_8004167c();
  }
  resident_radio_close_panel_8004197c(0);
  *puGp000004ac = 0xff;
  iVar1 = 0;
  do {
    *(undefined *)((int)puGp000004ac + iVar1 + 0x14) = 0xff;
    iVar2 = iVar1 + 1;
    *(undefined2 *)((int)puGp000004ac + iVar1 * 2 + 0xc) = 0;
    *(undefined2 *)((int)puGp000004ac + iVar1 * 2 + 4) = 0;
    iVar1 = iVar2;
  } while (iVar2 < 4);
  return 0;
}



/* 800565e8 */
/* reviewed. Starts a radio cue and updates the stream phase. */


void resident_radio_begin_stream_cue_800565e8(undefined4 param_1)

{
  uGp000004b4 = 1;
  uGp000004a8 = 2;
  resident_radio_queue_mission_stream_80056a54((int)*(short *)(iGp000002ec + 0x38c),param_1);
  resident_radio_face_8002cc44(0,0,0);
  return;
}



/* 80056634 */
/* upstream candidate. Purpose unresolved */


undefined4 resident_radio_stream_update_80056634(void)

{
  undefined4 uVar1;
  
  if (iGp000004a8 == 2) {
    uVar1 = 0x10c;
    if (*(char *)(iGp000002ec + 0x39c) == '\x01') {
      uVar1 = 0x52;
    }
    resident_radio_set_panel_80041920(DAT_800bce8e,uVar1,0x1e);
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
    if (iGp000004a8 == 1) {
      iGp000004a8 = 0;
      resident_radio_face_8002cc44(0xff,0,0);
      if (*(int *)(iGp000002e0 + 4) == 4) {
        resident_music_play_selector_8005697c(*(undefined *)(iGp00000340 + 0x2c));
      }
      resident_radio_close_panel_8004197c(1);
      uVar1 = 0;
    }
  }
  return uVar1;
}



/* 800566f0 */
/* upstream candidate. body: uGp000004bc = FUN_80027410(0x10); FUN_8005671c(0); return; */


void resident_radio_script_alloc_800566f0(void)

{
  uGp000004bc = resident_mem_alloc_80027410(0x10);
  resident_radio_play_script_8005671c(0);
  return;
}



/* 8005671c */
/* upstream candidate. Purpose unresolved */


void resident_radio_play_script_8005671c(undefined4 param_1)

{
  *(undefined *)((int)puGp000004bc + 7) = 0xff;
  *(undefined *)((int)puGp000004bc + 6) = 0xff;
  *puGp000004bc = param_1;
  *(undefined2 *)(puGp000004bc + 1) = 0;
  *(undefined *)((int)puGp000004bc + 9) = 0;
  *(undefined *)(puGp000004bc + 2) = 0;
  uGp000004b4 = 2;
  puGp000004bc[3] = 0;
  resident_radio_face_8002cc44(0,0,0);
  return;
}



/* 80056778 */
/* reviewed. Advances timed events that control voice playback and display panels. */


undefined4 resident_radio_step_timed_sequence_80056778(void)

{
  byte bVar1;
  short sVar2;
  undefined uVar3;
  int iVar4;
  undefined4 uVar5;
  byte *pbVar6;
  short *psVar7;
  
  psVar7 = *ppsGp000004bc;
  if (psVar7 == (short *)0x0) {
    if ((*(char *)((int)ppsGp000004bc + 7) != -1) &&
       (iVar4 = resident_voice_playing_8002dd7c(*(char *)((int)ppsGp000004bc + 7)), iVar4 == 0)) {
      resident_radio_face_8002cc44(0xff,0,0);
      *(undefined *)((int)ppsGp000004bc + 7) = 0xff;
      resident_radio_close_panel_8004197c(1);
    }
    uVar5 = 0;
  }
  else {
    if (*psVar7 == *(short *)(ppsGp000004bc + 1)) {
      pbVar6 = (byte *)((int)psVar7 + 3);
      do {
        bVar1 = pbVar6[-1];
        if (bVar1 == 0) {
          *(byte *)((int)ppsGp000004bc + 6) = *pbVar6;
          uVar3 = resident_sound_play_8002db4c(*pbVar6);
          *(undefined *)((int)ppsGp000004bc + 7) = uVar3;
        }
        else if ((byte)(bVar1 - 1) < 2) {
          *(byte *)((int)ppsGp000004bc + pbVar6[-1] + 7) = *pbVar6;
        }
        else if (bVar1 == 4) {
          DAT_800bce8e = *pbVar6;
          uVar5 = 0x10c;
          if (*(char *)(iGp000002ec + 0x39c) == '\x01') {
            uVar5 = 0x52;
          }
          resident_radio_set_panel_80041920(DAT_800bce8e,uVar5,0x1e);
          ppsGp000004bc[3] = (short *)(uint)*pbVar6;
        }
        pbVar6 = pbVar6 + 4;
        psVar7 = psVar7 + 2;
        *ppsGp000004bc = psVar7;
        if (*psVar7 == -1) {
          *ppsGp000004bc = (short *)0x0;
          break;
        }
      } while (*psVar7 == *(short *)(ppsGp000004bc + 1));
    }
    DAT_800bce94 = *(undefined *)(ppsGp000004bc + 2);
    DAT_800bce95 = *(undefined *)((int)ppsGp000004bc + 9);
    DAT_800bce96 = 0;
    uVar5 = 1;
    if (*ppsGp000004bc != (short *)0x0) {
      sVar2 = *(short *)(ppsGp000004bc + 1);
      *(short *)(ppsGp000004bc + 1) = sVar2 + 1;
      uVar5 = 1;
      if (*psVar7 < (short)(sVar2 + 1)) {
        *ppsGp000004bc = (short *)0x0;
      }
    }
  }
  return uVar5;
}



/* 8005677c */
/* unresolved. loop */


undefined4 resident_entry_8005677c(short **param_1)

{
  byte bVar1;
  short sVar2;
  undefined uVar3;
  int iVar4;
  undefined4 uVar5;
  byte *pbVar6;
  short *psVar7;
  
  psVar7 = *param_1;
  if (psVar7 == (short *)0x0) {
    if ((*(char *)((int)param_1 + 7) != -1) &&
       (iVar4 = resident_voice_playing_8002dd7c(*(char *)((int)param_1 + 7)), iVar4 == 0)) {
      resident_radio_face_8002cc44(0xff,0,0);
      *(undefined *)((int)ppsGp000004bc + 7) = 0xff;
      resident_radio_close_panel_8004197c(1);
    }
    uVar5 = 0;
  }
  else {
    if (*psVar7 == *(short *)(param_1 + 1)) {
      pbVar6 = (byte *)((int)psVar7 + 3);
      do {
        bVar1 = pbVar6[-1];
        if (bVar1 == 0) {
          *(byte *)((int)ppsGp000004bc + 6) = *pbVar6;
          uVar3 = resident_sound_play_8002db4c(*pbVar6);
          *(undefined *)((int)ppsGp000004bc + 7) = uVar3;
        }
        else if ((byte)(bVar1 - 1) < 2) {
          *(byte *)((int)ppsGp000004bc + pbVar6[-1] + 7) = *pbVar6;
        }
        else if (bVar1 == 4) {
          DAT_800bce8e = *pbVar6;
          uVar5 = 0x10c;
          if (*(char *)(iGp000002ec + 0x39c) == '\x01') {
            uVar5 = 0x52;
          }
          resident_radio_set_panel_80041920(DAT_800bce8e,uVar5,0x1e);
          ppsGp000004bc[3] = (short *)(uint)*pbVar6;
        }
        pbVar6 = pbVar6 + 4;
        psVar7 = psVar7 + 2;
        *ppsGp000004bc = psVar7;
        if (*psVar7 == -1) {
          *ppsGp000004bc = (short *)0x0;
          break;
        }
      } while (*psVar7 == *(short *)(ppsGp000004bc + 1));
    }
    DAT_800bce94 = *(undefined *)(ppsGp000004bc + 2);
    DAT_800bce95 = *(undefined *)((int)ppsGp000004bc + 9);
    DAT_800bce96 = 0;
    uVar5 = 1;
    if (*ppsGp000004bc != (short *)0x0) {
      sVar2 = *(short *)(ppsGp000004bc + 1);
      *(short *)(ppsGp000004bc + 1) = sVar2 + 1;
      uVar5 = 1;
      if (*psVar7 < (short)(sVar2 + 1)) {
        *ppsGp000004bc = (short *)0x0;
      }
    }
  }
  return uVar5;
}



/* 80056964 */
/* upstream candidate. body: return (&DAT_800b23d8)[param_1]; */


undefined resident_demo_stream_80056964(int param_1)

{
  return (&DAT_800b23d8)[param_1];
}



/* 8005697c */
/* reviewed. Selector 255 cancels playback. Compare the low 11 stream-ID bits before restarting. Return the selector to the caller. */


int resident_music_play_selector_8005697c(int selector)

{
  ushort requested_stream;
  ushort current_stream;
  
  if (selector == 0xff) {
    resident_cd_cancel_streams_8002c71c(0);
    selector = 0xff;
  }
  else {
    requested_stream = *(ushort *)(&PTR_DAT_800b2334)[selector];
    current_stream = resident_cd_current_8002cad0();
    if ((requested_stream & 0x7ff) != (current_stream & 0x7ff)) {
      resident_cd_cancel_streams_8002c71c(0);
      resident_cd_request_stream_8002c8d8((&PTR_DAT_800b2334)[selector],0,0);
    }
  }
  return selector;
}



/* 80056a10 */
/* upstream candidate. body: FUN_8002c71c(0); FUN_8002c8d8(&DAT_800b2328,0,0); return; */


void resident_music_briefing_80056a10(void)

{
  resident_cd_cancel_streams_8002c71c(0);
  resident_cd_request_stream_8002c8d8(&DAT_800b2328,0,0);
  return;
}



/* 80056a44 */
/* upstream candidate. body: uGp000004a8 = 1; return; */


void resident_radio_stream_ended_80056a44(void)

{
  uGp000004a8 = 1;
  return;
}



/* 80056a54 */
/* reviewed. Indexes the mission stream list before queuing the selected cue. */


int resident_radio_queue_mission_stream_80056a54(int param_1,int param_2)

{
  int iVar1;
  
  resident_cd_cancel_streams_8002c71c(0);
  iVar1 = 0xff;
  if (param_2 != 0xff) {
    resident_cd_request_stream_8002c8d8((&PTR_DAT_800b29f4)[param_1] + param_2 * 0xc,1,resident_radio_stream_ended_80056a44);
    iVar1 = param_2;
  }
  return iVar1;
}



/* 80056ac8 */
/* upstream candidate. visible returns 1 */


undefined4 resident_gmv_page_rect_80056ac8(undefined2 *param_1)

{
  int iVar1;
  
  iVar1 = iGp000004d4 + (uint)(*(char *)(iGp000004d4 + 2) == '\0') * 8;
  *param_1 = *(undefined2 *)(iVar1 + 0x18);
  param_1[1] = *(undefined2 *)(iVar1 + 0x1a);
  param_1[2] = *(undefined2 *)(iGp000004d4 + 0x1c);
  param_1[3] = *(undefined2 *)(iGp000004d4 + 0x1e);
  return 1;
}



/* 80056b1c */
/* upstream candidate. body: return *(char *)(iGp000004d4 + 2) == '\0'; */


bool resident_gmv_first_page_80056b1c(void)

{
  return *(char *)(iGp000004d4 + 2) == '\0';
}



/* 80056b30 */
/* upstream candidate. invokes DecDCTReset, DecDCToutCallback, DecDCTvlcBuild, DecDCTvlcSize2 */


void resident_gmv_decoder_init_80056b30(void)

{
  DecDCTReset(0);
  DecDCTvlcSize2(0);
  DecDCToutCallback(resident_gmv_strip_done_80057170);
  DecDCTvlcBuild((u_short *)(iGp000004d4 + 0x30));
  *(undefined *)(iGp000004d4 + 4) = 0;
  *(undefined *)(iGp000004d4 + 3) = 1;
  return;
}



/* 80056b88 */
/* upstream candidate. Purpose unresolved */


void resident_gmv_setup_80056b88(int *param_1)

{
  undefined2 uVar1;
  
  *(int *)(puGp000004d4 + 0x11038) = param_1[1];
  *(int *)(puGp000004d4 + 0x1103c) = param_1[2];
  *(int *)(puGp000004d4 + 0x11040) = param_1[3];
  *(int *)(puGp000004d4 + 8) = param_1[4];
  *(int *)(puGp000004d4 + 0xc) = param_1[5];
  *(int *)(puGp000004d4 + 0x10) = param_1[6];
  *(int *)(puGp000004d4 + 0x14) = param_1[7];
  puGp000004d4[5] = *(undefined *)param_1;
  *(undefined2 *)(puGp000004d4 + 0x18) = *(undefined2 *)(param_1 + 8);
  *(undefined2 *)(puGp000004d4 + 0x1a) = *(undefined2 *)((int)param_1 + 0x22);
  *(undefined2 *)(puGp000004d4 + 0x20) = *(undefined2 *)(param_1 + 9);
  uVar1 = *(undefined2 *)((int)param_1 + 0x26);
  *(undefined2 *)(puGp000004d4 + 0x1c) = 0;
  *(undefined2 *)(puGp000004d4 + 0x1e) = 0;
  *(undefined2 *)(puGp000004d4 + 0x24) = 0;
  *(undefined2 *)(puGp000004d4 + 0x26) = 0;
  *(undefined2 *)(puGp000004d4 + 0x22) = uVar1;
  *(undefined2 *)(puGp000004d4 + 0x28) = *(undefined2 *)(param_1 + 8);
  *(undefined2 *)(puGp000004d4 + 0x2a) = *(undefined2 *)((int)param_1 + 0x22);
  uVar1 = 0x18;
  if (*param_1 == 0) {
    uVar1 = 0x10;
  }
  *(undefined2 *)(puGp000004d4 + 0x2c) = uVar1;
  puGp000004d4[1] = 0;
  *puGp000004d4 = 0;
  *(undefined2 *)(puGp000004d4 + 0x2e) = 0;
  *(undefined2 *)(puGp000004d4 + 0x11032) = 0;
  *(undefined2 *)(puGp000004d4 + 0x11030) = 0;
  *(undefined2 *)(puGp000004d4 + 0x11036) = 0;
  puGp000004d4[2] = 0;
  puGp000004d4[3] = 0;
  return;
}



/* 80056c9c */
/* upstream candidate. body: *(undefined *)(iGp000004d4 + 4) = 1; return; */


void resident_gmv_stream_ended_80056c9c(void)

{
  *(undefined *)(iGp000004d4 + 4) = 1;
  return;
}



/* 80056cac */
/* upstream candidate. Purpose unresolved */


int resident_gmv_open_80056cac(undefined4 param_1,undefined4 param_2,int param_3,int param_4,int param_5,
                int param_6,undefined2 param_7,undefined2 param_8,undefined2 param_9,
                undefined2 param_10)

{
  uint uVar1;
  int iVar2;
  undefined4 local_30;
  undefined4 local_2c;
  uint local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  undefined2 local_10;
  undefined2 local_e;
  undefined2 local_c;
  undefined2 local_a;
  
  local_24 = param_3 + 0x11044;
  local_28 = param_4 + 3U & 0xfffffffc;
  local_20 = local_24 + local_28;
  uVar1 = param_5 + 3U & 0xfffffffc;
  local_1c = local_20 + uVar1;
  local_18 = local_1c + uVar1;
  uVar1 = param_6 + 3U & 0xfffffffc;
  local_14 = local_18 + uVar1;
  iVar2 = local_14 + uVar1;
  local_10 = param_7;
  local_e = param_8;
  local_c = param_9;
  local_a = param_10;
  local_30 = param_2;
  local_2c = param_1;
  iGp000004d4 = param_3;
  resident_gmv_setup_80056b88(&local_30);
  resident_gmv_decoder_init_80056b30();
  resident_cd_reset_8002c6a8(0,0);
  return iVar2;
}



/* 80056d7c */
/* upstream candidate. Purpose unresolved */


void resident_gmv_request_80056d7c(void)

{
  uint uVar1;
  
  uVar1 = (uint)(*(int *)(iGp00000218 + 4) != 0) << 0xe;
  if (*(char *)(iGp000004d4 + 5) != '\0') {
    uVar1 = uVar1 | 0x800;
  }
  resident_kcd_request_video_8002c928(*(undefined4 *)(iGp000004d4 + 0x11038),*(undefined4 *)(iGp000004d4 + 0x11040),
               *(undefined4 *)(iGp000004d4 + 0x1103c),uVar1,resident_gmv_stream_ended_80056c9c);
  return;
}



/* 80056d84 */
/* unresolved. Purpose unresolved */


void resident_entry_80056d84(int param_1)

{
  int in_v0;
  uint uVar1;
  
  uVar1 = (uint)(*(int *)(in_v0 + 4) != 0) << 0xe;
  if (*(char *)(param_1 + 5) != '\0') {
    uVar1 = uVar1 | 0x800;
  }
  resident_kcd_request_video_8002c928(*(undefined4 *)(param_1 + 0x11038),*(undefined4 *)(param_1 + 0x11040),
               *(undefined4 *)(param_1 + 0x1103c),uVar1,resident_gmv_stream_ended_80056c9c);
  return;
}



/* 80056ddc */
/* upstream candidate. loop / invokes VSync, printf */


undefined4 resident_gmv_first_vlc_80056ddc(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  int local_18;
  
  if (param_1 == 0) {
    local_18 = 0x78;
    while( true ) {
      iVar1 = resident_gmv_vlc_next_800572c8(uGp000004d4);
      uVar2 = 1;
      if (iVar1 != 0) break;
      resident_kcd_pump_8002c4dc();
      VSync(0);
      local_18 = local_18 + -1;
      if (local_18 < 0) {
                    /* WARNING: Subroutine does not return */
        printf(s_GMV___timeout_VLC_80024370);
      }
    }
  }
  else {
    iVar1 = resident_gmv_vlc_next_800572c8(uGp000004d4);
    uVar2 = 1;
    if (iVar1 == 0) {
      uVar2 = 0;
    }
  }
  return uVar2;
}



/* 80056e68 */
/* unresolved. visible returns 1 / body: undefined unaff_s1; *(undefined *)(iGp000004d4 + 4) = unaff_s1; return 1; */


undefined4 resident_entry_80056e68(void)

{
  undefined unaff_s1;
  
  *(undefined *)(iGp000004d4 + 4) = unaff_s1;
  return 1;
}



/* 80056e8c */
/* upstream candidate. visible returns 1 / invokes DecDCToutCallback / body: FUN_8002c6a8(0,0); DecDCToutCallback((func *)0x0); return 1; */


undefined4 resident_gmv_close_80056e8c(void)

{
  resident_cd_reset_8002c6a8(0,0);
  DecDCToutCallback((func *)0x0);
  return 1;
}



/* 80056eb8 */
/* upstream candidate. loop / invokes DecDCTin, DecDCTout, printf */


undefined4 resident_gmv_decode_80056eb8(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iStack_18;
  
  if (pbGp000004d4[4] == 0) {
    pbGp000004d4[3] = 0;
    DecDCTin(*(u_long **)(pbGp000004d4 + (uint)*pbGp000004d4 * 4 + 8),pbGp000004d4[5] | 2);
    DecDCTout(*(u_long **)(pbGp000004d4 + (uint)pbGp000004d4[1] * 4 + 0x10),
              (int)*(short *)(pbGp000004d4 + 0x11036));
    iStack_18 = 0x40000;
    do {
      iVar2 = resident_gmv_vlc_next_800572c8(pbGp000004d4);
      if (iVar2 != 0) goto LAB_80056fb0;
    } while ((pbGp000004d4[4] != 1) && (iStack_18 = iStack_18 + -1, 0 < iStack_18));
    if (iStack_18 < 1) {
                    /* WARNING: Subroutine does not return */
      printf(s_GMV___timeout_VLC_80024370);
    }
LAB_80056fb0:
    resident_gmv_wait_dct_80057084(pbGp000004d4,param_1);
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}



/* 80056ebc */
/* unresolved. loop / invokes DecDCTin, DecDCTout, printf */


undefined4 resident_entry_80056ebc(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  int in_v1;
  int local_18;
  
  if (*(char *)(in_v1 + 4) == '\0') {
    *(undefined *)(in_v1 + 3) = 0;
    DecDCTin(*(u_long **)(pbGp000004d4 + (uint)*pbGp000004d4 * 4 + 8),pbGp000004d4[5] | 2);
    DecDCTout(*(u_long **)(pbGp000004d4 + (uint)pbGp000004d4[1] * 4 + 0x10),
              (int)*(short *)(pbGp000004d4 + 0x11036));
    local_18 = 0x40000;
    do {
      iVar2 = resident_gmv_vlc_next_800572c8(pbGp000004d4);
      if (iVar2 != 0) goto LAB_80056fb0;
    } while ((pbGp000004d4[4] != 1) && (local_18 = local_18 + -1, 0 < local_18));
    if (local_18 < 1) {
                    /* WARNING: Subroutine does not return */
      printf(s_GMV___timeout_VLC_80024370);
    }
LAB_80056fb0:
    resident_gmv_wait_dct_80057084(pbGp000004d4,param_1);
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}



/* 80056fa4 */
/* unresolved. visible returns 0 */


undefined4 resident_entry_80056fa4(void)

{
  undefined unaff_s0;
  
  *(undefined *)(iGp000004d4 + 4) = unaff_s0;
  resident_gmv_wait_dct_80057084(iGp000004d4);
  return 0;
}



/* 80056fd8 */
/* upstream candidate. invokes DecDCTin, DecDCTout */


undefined4 resident_gmv_decode_ready_80056fd8(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = 1;
  if (pbGp000004d4[4] == 0) {
    iVar2 = resident_gmv_vlc_next_800572c8();
    uVar1 = 0;
    if (iVar2 != 0) {
      pbGp000004d4[3] = 0;
      DecDCTin(*(u_long **)(pbGp000004d4 + (uint)*pbGp000004d4 * 4 + 8),pbGp000004d4[5] | 2);
      DecDCTout(*(u_long **)(pbGp000004d4 + (uint)pbGp000004d4[1] * 4 + 0x10),
                (int)*(short *)(pbGp000004d4 + 0x11036));
      resident_gmv_wait_dct_80057084(pbGp000004d4,param_1);
      uVar1 = 0;
    }
  }
  return uVar1;
}



/* 80057084 */
/* upstream candidate. loop / invokes printf */


undefined resident_gmv_wait_dct_80057084(int param_1,int param_2)

{
  bool bVar1;
  undefined uVar2;
  int local_10;
  
  local_10 = 0x40000;
  if (param_2 == 0) {
    while (uVar2 = 1, *(char *)(param_1 + 3) == '\0') {
      local_10 = local_10 + -1;
      if ((local_10 < 1) || (*(char *)(iGp000004d4 + 4) != '\0')) {
        if (local_10 < 1) {
                    /* WARNING: Subroutine does not return */
          printf(s_GMV___timeout_DCT_80024384);
        }
        bVar1 = *(char *)(param_1 + 2) == '\0';
        *(bool *)(param_1 + 2) = bVar1;
        *(undefined *)(param_1 + 3) = 1;
        *(undefined2 *)(param_1 + 0x28) = *(undefined2 *)(param_1 + (uint)bVar1 * 8 + 0x18);
        *(undefined2 *)(param_1 + 0x2a) =
             *(undefined2 *)(param_1 + (uint)*(byte *)(param_1 + 2) * 8 + 0x1a);
      }
    }
  }
  else {
    uVar2 = *(undefined *)(param_1 + 3);
  }
  return uVar2;
}



/* 80057170 */
/* upstream candidate. invokes DecDCTout */


void resident_gmv_strip_done_80057170(void)

{
  int iVar1;
  short sVar2;
  
  if ((*(char *)(iGp000004d4 + 5) != '\0') && (0 < DAT_800bce80)) {
    resident_kcd_stream_reader_80029bd8();
    DAT_800bce80 = 0;
  }
  resident_LoadImage_800a8440(iGp000004d4 + 0x28,
               *(undefined4 *)(iGp000004d4 + (uint)*(byte *)(iGp000004d4 + 1) * 4 + 0x10));
  *(byte *)(iGp000004d4 + 1) = *(byte *)(iGp000004d4 + 1) ^ 1;
  sVar2 = *(short *)(iGp000004d4 + 0x28) + *(short *)(iGp000004d4 + 0x2c);
  *(short *)(iGp000004d4 + 0x28) = sVar2;
  iVar1 = iGp000004d4 + (uint)*(byte *)(iGp000004d4 + 2) * 8;
  if ((int)sVar2 < (int)*(short *)(iVar1 + 0x18) + (int)*(short *)(iVar1 + 0x1c)) {
    DecDCTout(*(u_long **)(iGp000004d4 + (uint)*(byte *)(iGp000004d4 + 1) * 4 + 0x10),
              (int)*(short *)(iGp000004d4 + 0x11036));
  }
  else {
    *(undefined *)(iGp000004d4 + 3) = 1;
    *(byte *)(iGp000004d4 + 2) = *(byte *)(iGp000004d4 + 2) ^ 1;
    *(undefined2 *)(iGp000004d4 + 0x28) =
         *(undefined2 *)(iGp000004d4 + (uint)*(byte *)(iGp000004d4 + 2) * 8 + 0x18);
    *(undefined2 *)(iGp000004d4 + 0x2a) =
         *(undefined2 *)(iGp000004d4 + (uint)*(byte *)(iGp000004d4 + 2) * 8 + 0x1a);
  }
  return;
}



/* 80057174 */
/* unresolved. invokes DecDCTout */


void resident_entry_80057174(void)

{
  int in_v0;
  int iVar1;
  short sVar2;
  
  if ((*(char *)(in_v0 + 5) != '\0') && (0 < DAT_800bce80)) {
    resident_kcd_stream_reader_80029bd8();
    DAT_800bce80 = 0;
  }
  resident_LoadImage_800a8440(iGp000004d4 + 0x28,
               *(undefined4 *)(iGp000004d4 + (uint)*(byte *)(iGp000004d4 + 1) * 4 + 0x10));
  *(byte *)(iGp000004d4 + 1) = *(byte *)(iGp000004d4 + 1) ^ 1;
  sVar2 = *(short *)(iGp000004d4 + 0x28) + *(short *)(iGp000004d4 + 0x2c);
  *(short *)(iGp000004d4 + 0x28) = sVar2;
  iVar1 = iGp000004d4 + (uint)*(byte *)(iGp000004d4 + 2) * 8;
  if ((int)sVar2 < (int)*(short *)(iVar1 + 0x18) + (int)*(short *)(iVar1 + 0x1c)) {
    DecDCTout(*(u_long **)(iGp000004d4 + (uint)*(byte *)(iGp000004d4 + 1) * 4 + 0x10),
              (int)*(short *)(iGp000004d4 + 0x11036));
  }
  else {
    *(undefined *)(iGp000004d4 + 3) = 1;
    *(byte *)(iGp000004d4 + 2) = *(byte *)(iGp000004d4 + 2) ^ 1;
    *(undefined2 *)(iGp000004d4 + 0x28) =
         *(undefined2 *)(iGp000004d4 + (uint)*(byte *)(iGp000004d4 + 2) * 8 + 0x18);
    *(undefined2 *)(iGp000004d4 + 0x2a) =
         *(undefined2 *)(iGp000004d4 + (uint)*(byte *)(iGp000004d4 + 2) * 8 + 0x1a);
  }
  return;
}



/* 800572c8 */
/* upstream candidate. invokes DecDCTvlc2 */


undefined4 resident_gmv_vlc_next_800572c8(byte *param_1)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  short sVar4;
  u_long *local_10;
  int local_c;
  
  iVar2 = resident_kcd_ring_get_8002b9ec(&local_10,&local_c);
  uVar3 = 0;
  if (iVar2 == 0) {
    if (*(short *)(local_c + 6) == 0) {
      param_1[4] = 1;
    }
    *(undefined2 *)(param_1 + 0x11034) = *(undefined2 *)(local_c + 6);
    sVar4 = *(short *)(local_c + 10);
    if ((int)*(short *)(param_1 + 0x11032) != (int)sVar4) {
      *(short *)(param_1 + 0x11032) = sVar4;
      *(short *)(param_1 + 0x11036) = (short)((int)sVar4 * (int)*(short *)(param_1 + 0x2c) >> 1);
      *(short *)(param_1 + 0x2e) = sVar4;
      *(short *)(param_1 + 0x26) = sVar4;
      *(short *)(param_1 + 0x1e) = sVar4;
    }
    sVar4 = *(short *)(local_c + 8);
    if ((int)*(short *)(param_1 + 0x11030) != (int)sVar4) {
      *(short *)(param_1 + 0x11030) = sVar4;
      if (param_1[5] != 0) {
        sVar4 = (short)(sVar4 * 3 >> 1);
      }
      *(short *)(param_1 + 0x24) = sVar4;
      *(short *)(param_1 + 0x1c) = sVar4;
    }
    bVar1 = *param_1;
    *param_1 = bVar1 ^ 1;
    DecDCTvlc2(local_10,*(u_long **)(param_1 + (uint)(bVar1 ^ 1) * 4 + 8),
               (u_short *)(param_1 + 0x30));
    resident_kcd_ring_free_8002bbe0(local_c);
    uVar3 = 1;
  }
  return uVar3;
}



/* 800573e8 */
/* upstream candidate. Purpose unresolved */


void resident_mission_movie_begin_800573e8(void)

{
  char cVar1;
  short sVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  resident_entry_800a8194(0);
  cVar1 = *(char *)(puGp000002ec + 0xea);
  if (((cVar1 == '\a') || (cVar1 == '\x10')) || (cVar1 == '\f')) {
    uVar4 = *(undefined4 *)(iGp000002e0 + 8);
    uVar3 = 0x20000;
  }
  else {
    if ((*(byte *)(puGp000002ec + 0xe7) & *(byte *)((int)puGp000002ec + 0x3a7)) == 0) {
      *(undefined4 *)(iGp00000218 + 4) = 0;
    }
    else {
      *(uint *)(iGp00000218 + 4) =
           (uint)(*(short *)((uint)*(byte *)(puGp000002ec + 0xea) * 8 + iGp00000220 + 2) == 1);
    }
    *puGp000002ec = *puGp000002ec | 0x10000000;
    *(undefined4 *)(iGp000002d4 + 0x14) = 0;
    resident_heap_set_80027538(*(undefined4 *)(iGp000002e0 + 0x2b8));
    puGp000004d0 = (undefined4 *)resident_mem_alloc_80027410(0x44);
    uVar3 = resident_mem_alloc_80027410(0x400);
    puGp000004d0[1] = uVar3;
    uVar3 = resident_mem_alloc_80027410(0x400);
    puGp000004d0[2] = uVar3;
    *puGp000004d0 = 0;
    *(undefined2 *)(puGp000004d0 + 9) = 0;
    *(undefined2 *)((int)puGp000004d0 + 0x26) = 0;
    *(undefined2 *)(puGp000004d0 + 10) = 0;
    *(undefined2 *)((int)puGp000004d0 + 0x2a) = 0x100;
    *(undefined2 *)(puGp000004d0 + 0xb) = 0x140;
    *(undefined2 *)((int)puGp000004d0 + 0x2e) = 0xf0;
    *(undefined2 *)(puGp000004d0 + 0xc) = 0;
    *(undefined2 *)((int)puGp000004d0 + 0x32) = 0x20;
    sVar2 = *(short *)((uint)*(byte *)(puGp000002ec + 0xea) * 8 + iGp00000220);
    puGp000004d0[0xe] = 0;
    puGp000004d0[0xf] = 0;
    puGp000004d0[0x10] = 0x78;
    puGp000004d0[0xd] = (int)sVar2;
    uGp000004c4 = 0;
    uGp000004c6 = 0;
    uGp000004c8 = 0x140;
    uGp000004ca = 0xf0;
    resident_ClearImage_800a8318(&uGp000004c4,1,1,1);
    uGp000004c4 = 0;
    uGp000004c6 = 0x100;
    resident_ClearImage_800a8318(&uGp000004c4,1,1,1);
    if (*(int *)(iGp00000218 + 4) != 0) {
      resident_radio_face_8002cc44(7,0,0);
    }
    if (*(short *)(puGp000002ec + 0xeb) == 0) {
      uVar3 = 0x10000;
      if (*(byte *)(puGp000002ec + 0xea) - 0x1d < 2) {
        uVar4 = *(undefined4 *)(iGp000002e0 + 8);
        goto LAB_80057624;
      }
    }
    else if ((*(char *)(puGp000002ec + 0xea) == '\f') || (*(char *)(puGp000002ec + 0xea) == '\x1b'))
    {
      uVar4 = *(undefined4 *)(iGp000002e0 + 8);
      uVar3 = 0x10000;
      goto LAB_80057624;
    }
    uVar4 = *(undefined4 *)(iGp000002e0 + 8);
    uVar3 = 0x8000;
  }
LAB_80057624:
  resident_request_exit_80032f18(uVar3,uVar4);
  return;
}



/* 80057640 */
/* upstream candidate. Purpose unresolved */


void resident_mission_movie_end_80057640(void)

{
  *puGp000002ec = *puGp000002ec & 0xefffffff;
  *(undefined4 *)(iGp000002d4 + 0x14) = 2;
  if (*(int *)(iGp00000218 + 4) != 0) {
    resident_radio_face_8002cc44(0xff,0,0);
  }
  resident_heap_set_80027538(*(undefined4 *)(iGp000002e0 + 0x2b8));
  resident_display_buffers_alloc_recorded_800323f8(*(undefined4 *)(iGp000002e0 + 0x2b8));
  uGp000004c8 = 0x140;
  uGp000004c4 = 0;
  uGp000004c6 = 0;
  uGp000004ca = 0xf0;
  resident_ClearImage_800a8318(&uGp000004c4,1,1,1);
  uGp000004c4 = 0;
  uGp000004c6 = 0x100;
  resident_ClearImage_800a8318(&uGp000004c4,1,1,1);
  resident_mission_end_80037e50();
  return;
}



/* 80057720 */
/* upstream candidate. switch dispatch / visible returns 0, 1 / invokes SetDefDispEnv, SetDefDrawEnv, caseD_5, printf */


undefined4 resident_gmv_play_80057720(void)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  DRAWENV *env;
  int x;
  int y;
  int w;
  
  switch(*puGp000004d0) {
  case 0:
    uVar4 = resident_mem_peek_80027478(0);
    if (puGp000004d0[0xe] == 0) {
      uVar1 = 0x1600;
    }
    else {
      uVar1 = 0x2100;
    }
    resident_gmv_open_80056cac(puGp000004d0[0xd],puGp000004d0[0xe],uVar4,0x12300,0x1b804,uVar1,
                 (int)*(short *)(puGp000004d0 + 9) + (int)*(short *)(puGp000004d0 + 0xc),
                 (int)*(short *)((int)puGp000004d0 + 0x26) +
                 (int)*(short *)((int)puGp000004d0 + 0x32),
                 (int)*(short *)(puGp000004d0 + 10) + (int)*(short *)(puGp000004d0 + 0xc),
                 (int)*(short *)((int)puGp000004d0 + 0x2a) +
                 (int)*(short *)((int)puGp000004d0 + 0x32));
    resident_gmv_request_80056d7c();
    *puGp000004d0 = 1;
    uVar4 = switchD_80057758::caseD_5();
    return uVar4;
  case 1:
    if (*(int *)(iGp000002ec + 4) != 0) {
      return 0;
    }
    iVar2 = resident_gmv_first_vlc_80056ddc(1);
    if (iVar2 == 0) {
      iVar2 = puGp000004d0[0x10];
      puGp000004d0[0x10] = iVar2 + -1;
      if (iVar2 + -1 < 1) {
                    /* WARNING: Subroutine does not return */
        printf(s_GMV___FirstSync_timeout_80024398);
      }
      if (*(char *)(iGp000004d4 + 4) == '\0') {
        return 0;
      }
      if (*(int *)(iGp00000218 + 4) != 0) {
        resident_radio_face_8002cc44(0xff,0,0);
      }
      resident_gmv_close_80056e8c();
LAB_80057a70:
      *puGp000004d0 = 3;
      uVar4 = switchD_80057758::caseD_5();
      return uVar4;
    }
    *puGp000004d0 = 2;
    uVar3 = resident_gmv_first_page_80056b1c();
    *puGp000002d4 = *puGp000002d4 | 0x30;
    uGp0000021c = uVar3;
    SetDefDispEnv((DISPENV *)(puGp000002d4 + 6),(int)*(short *)(puGp000004d0 + uVar3 + 9),
                  (int)*(short *)((int)puGp000004d0 + uVar3 * 4 + 0x26),
                  (int)*(short *)(puGp000004d0 + 0xb),(int)*(short *)((int)puGp000004d0 + 0x2e));
    *(undefined *)(puGp000002d4 + 10) = 0;
    *(undefined *)((int)puGp000002d4 + 0x29) = *(undefined *)(puGp000004d0 + 0xe);
    *(undefined2 *)(puGp000002d4 + 8) = *(undefined2 *)(puGp000002d4 + 2);
    *(undefined2 *)((int)puGp000002d4 + 0x22) = *(undefined2 *)(puGp000002d4 + 3);
    uVar3 = uVar3 ^ 1;
    if (puGp000004d0[0xe] != 0) {
      x = (int)*(short *)(puGp000004d0 + uVar3 + 9);
      y = (int)*(short *)((int)puGp000004d0 + uVar3 * 4 + 0x26);
      env = (DRAWENV *)(puGp000002d4 + 0xb);
      iVar2 = (int)*(short *)((int)puGp000004d0 + 0x2e);
      w = *(short *)(puGp000004d0 + 0xb) * 3 >> 1;
      goto LAB_80057b58;
    }
    break;
  case 2:
    if ((*(uint *)(iGp000002ec + 300) & 0x40) != 0) {
      *(undefined *)(iGp000004d4 + 4) = 1;
    }
    iVar2 = resident_gmv_decode_80056eb8(0);
    if (iVar2 != 0) {
      resident_gmv_close_80056e8c();
      uGp0000021c = resident_gmv_first_page_80056b1c();
      uGp000004c4 = *(undefined2 *)(puGp000004d0 + uGp0000021c + 9);
      uGp000004c6 = *(undefined2 *)((int)puGp000004d0 + uGp0000021c * 4 + 0x26);
      uGp000004ca = *(undefined2 *)((int)puGp000004d0 + 0x2e);
      if (puGp000004d0[0xe] == 0) {
        uGp000004c8 = *(undefined2 *)(puGp000004d0 + 0xb);
      }
      else {
        uGp000004c8 = (undefined2)(*(short *)(puGp000004d0 + 0xb) * 3 >> 1);
      }
      resident_ClearImage_800a8318(&uGp000004c4,1,1,1);
      if (*(int *)(iGp00000218 + 4) != 0) {
        resident_radio_face_8002cc44(0xff,0,0);
      }
      goto LAB_80057a70;
    }
    uVar3 = resident_gmv_first_page_80056b1c();
    *puGp000002d4 = *puGp000002d4 | 0x30;
    uGp0000021c = uVar3;
    SetDefDispEnv((DISPENV *)(puGp000002d4 + 6),(int)*(short *)(puGp000004d0 + uVar3 + 9),
                  (int)*(short *)((int)puGp000004d0 + uVar3 * 4 + 0x26),
                  (int)*(short *)(puGp000004d0 + 0xb),(int)*(short *)((int)puGp000004d0 + 0x2e));
    *(undefined *)(puGp000002d4 + 10) = 0;
    *(undefined *)((int)puGp000002d4 + 0x29) = *(undefined *)(puGp000004d0 + 0xe);
    *(undefined2 *)(puGp000002d4 + 8) = *(undefined2 *)(puGp000002d4 + 2);
    *(undefined2 *)((int)puGp000002d4 + 0x22) = *(undefined2 *)(puGp000002d4 + 3);
    uVar3 = uVar3 ^ 1;
    if (puGp000004d0[0xe] != 0) {
      x = (int)*(short *)(puGp000004d0 + uVar3 + 9);
      y = (int)*(short *)((int)puGp000004d0 + uVar3 * 4 + 0x26);
      env = (DRAWENV *)(puGp000002d4 + 0xb);
      iVar2 = (int)*(short *)((int)puGp000004d0 + 0x2e);
      w = *(short *)(puGp000004d0 + 0xb) * 3 >> 1;
      goto LAB_80057b58;
    }
    break;
  case 3:
    *puGp000004d0 = 4;
    uVar4 = switchD_80057758::caseD_5();
    return uVar4;
  case 4:
    return 1;
  default:
    return 0;
  }
  x = (int)*(short *)(puGp000004d0 + uVar3 + 9);
  y = (int)*(short *)((int)puGp000004d0 + uVar3 * 4 + 0x26);
  w = (int)*(short *)(puGp000004d0 + 0xb);
  iVar2 = (int)*(short *)((int)puGp000004d0 + 0x2e);
  env = (DRAWENV *)(puGp000002d4 + 0xb);
LAB_80057b58:
  SetDefDrawEnv(env,x,y,w,iVar2);
  *(undefined *)(puGp000002d4 + 0x11) = 1;
  *(undefined *)((int)puGp000002d4 + 0x45) = 0;
  *(undefined *)((int)puGp000002d4 + 0x46) = 0;
  *(undefined *)((int)puGp000002d4 + 0x47) = 0;
  uVar4 = switchD_80057758::caseD_5();
  return uVar4;
}



/* 80057724 */
/* unresolved. switch dispatch / visible returns 0, 1 / invokes SetDefDispEnv, SetDefDrawEnv, caseD_5, printf */


undefined4 resident_entry_80057724(void)

{
  undefined4 *in_v0;
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  DRAWENV *env;
  int x;
  int y;
  int w;
  
  switch(*in_v0) {
  case 0:
    uVar4 = resident_mem_peek_80027478(0);
    if (puGp000004d0[0xe] == 0) {
      uVar1 = 0x1600;
    }
    else {
      uVar1 = 0x2100;
    }
    resident_gmv_open_80056cac(puGp000004d0[0xd],puGp000004d0[0xe],uVar4,0x12300,0x1b804,uVar1,
                 (int)*(short *)(puGp000004d0 + 9) + (int)*(short *)(puGp000004d0 + 0xc),
                 (int)*(short *)((int)puGp000004d0 + 0x26) +
                 (int)*(short *)((int)puGp000004d0 + 0x32),
                 (int)*(short *)(puGp000004d0 + 10) + (int)*(short *)(puGp000004d0 + 0xc),
                 (int)*(short *)((int)puGp000004d0 + 0x2a) +
                 (int)*(short *)((int)puGp000004d0 + 0x32));
    resident_gmv_request_80056d7c();
    *puGp000004d0 = 1;
    uVar4 = switchD_80057758::caseD_5();
    return uVar4;
  case 1:
    if (*(int *)(iGp000002ec + 4) != 0) {
      return 0;
    }
    iVar2 = resident_gmv_first_vlc_80056ddc(1);
    if (iVar2 == 0) {
      iVar2 = puGp000004d0[0x10];
      puGp000004d0[0x10] = iVar2 + -1;
      if (iVar2 + -1 < 1) {
                    /* WARNING: Subroutine does not return */
        printf(s_GMV___FirstSync_timeout_80024398);
      }
      if (*(char *)(iGp000004d4 + 4) == '\0') {
        return 0;
      }
      if (*(int *)(iGp00000218 + 4) != 0) {
        resident_radio_face_8002cc44(0xff,0,0);
      }
      resident_gmv_close_80056e8c();
LAB_80057a70:
      *puGp000004d0 = 3;
      uVar4 = switchD_80057758::caseD_5();
      return uVar4;
    }
    *puGp000004d0 = 2;
    uVar3 = resident_gmv_first_page_80056b1c();
    *puGp000002d4 = *puGp000002d4 | 0x30;
    uGp0000021c = uVar3;
    SetDefDispEnv((DISPENV *)(puGp000002d4 + 6),(int)*(short *)(puGp000004d0 + uVar3 + 9),
                  (int)*(short *)((int)puGp000004d0 + uVar3 * 4 + 0x26),
                  (int)*(short *)(puGp000004d0 + 0xb),(int)*(short *)((int)puGp000004d0 + 0x2e));
    *(undefined *)(puGp000002d4 + 10) = 0;
    *(undefined *)((int)puGp000002d4 + 0x29) = *(undefined *)(puGp000004d0 + 0xe);
    *(undefined2 *)(puGp000002d4 + 8) = *(undefined2 *)(puGp000002d4 + 2);
    *(undefined2 *)((int)puGp000002d4 + 0x22) = *(undefined2 *)(puGp000002d4 + 3);
    uVar3 = uVar3 ^ 1;
    if (puGp000004d0[0xe] != 0) {
      x = (int)*(short *)(puGp000004d0 + uVar3 + 9);
      y = (int)*(short *)((int)puGp000004d0 + uVar3 * 4 + 0x26);
      env = (DRAWENV *)(puGp000002d4 + 0xb);
      iVar2 = (int)*(short *)((int)puGp000004d0 + 0x2e);
      w = *(short *)(puGp000004d0 + 0xb) * 3 >> 1;
      goto LAB_80057b58;
    }
    break;
  case 2:
    if ((*(uint *)(iGp000002ec + 300) & 0x40) != 0) {
      *(undefined *)(iGp000004d4 + 4) = 1;
    }
    iVar2 = resident_gmv_decode_80056eb8(0);
    if (iVar2 != 0) {
      resident_gmv_close_80056e8c();
      uGp0000021c = resident_gmv_first_page_80056b1c();
      uGp000004c4 = *(undefined2 *)(puGp000004d0 + uGp0000021c + 9);
      uGp000004c6 = *(undefined2 *)((int)puGp000004d0 + uGp0000021c * 4 + 0x26);
      uGp000004ca = *(undefined2 *)((int)puGp000004d0 + 0x2e);
      if (puGp000004d0[0xe] == 0) {
        uGp000004c8 = *(undefined2 *)(puGp000004d0 + 0xb);
      }
      else {
        uGp000004c8 = (undefined2)(*(short *)(puGp000004d0 + 0xb) * 3 >> 1);
      }
      resident_ClearImage_800a8318(&uGp000004c4,1,1,1);
      if (*(int *)(iGp00000218 + 4) != 0) {
        resident_radio_face_8002cc44(0xff,0,0);
      }
      goto LAB_80057a70;
    }
    uVar3 = resident_gmv_first_page_80056b1c();
    *puGp000002d4 = *puGp000002d4 | 0x30;
    uGp0000021c = uVar3;
    SetDefDispEnv((DISPENV *)(puGp000002d4 + 6),(int)*(short *)(puGp000004d0 + uVar3 + 9),
                  (int)*(short *)((int)puGp000004d0 + uVar3 * 4 + 0x26),
                  (int)*(short *)(puGp000004d0 + 0xb),(int)*(short *)((int)puGp000004d0 + 0x2e));
    *(undefined *)(puGp000002d4 + 10) = 0;
    *(undefined *)((int)puGp000002d4 + 0x29) = *(undefined *)(puGp000004d0 + 0xe);
    *(undefined2 *)(puGp000002d4 + 8) = *(undefined2 *)(puGp000002d4 + 2);
    *(undefined2 *)((int)puGp000002d4 + 0x22) = *(undefined2 *)(puGp000002d4 + 3);
    uVar3 = uVar3 ^ 1;
    if (puGp000004d0[0xe] != 0) {
      x = (int)*(short *)(puGp000004d0 + uVar3 + 9);
      y = (int)*(short *)((int)puGp000004d0 + uVar3 * 4 + 0x26);
      env = (DRAWENV *)(puGp000002d4 + 0xb);
      iVar2 = (int)*(short *)((int)puGp000004d0 + 0x2e);
      w = *(short *)(puGp000004d0 + 0xb) * 3 >> 1;
      goto LAB_80057b58;
    }
    break;
  case 3:
    *puGp000004d0 = 4;
    uVar4 = switchD_80057758::caseD_5();
    return uVar4;
  case 4:
    return 1;
  default:
    return 0;
  }
  x = (int)*(short *)(puGp000004d0 + uVar3 + 9);
  y = (int)*(short *)((int)puGp000004d0 + uVar3 * 4 + 0x26);
  w = (int)*(short *)(puGp000004d0 + 0xb);
  iVar2 = (int)*(short *)((int)puGp000004d0 + 0x2e);
  env = (DRAWENV *)(puGp000002d4 + 0xb);
LAB_80057b58:
  SetDefDrawEnv(env,x,y,w,iVar2);
  *(undefined *)(puGp000002d4 + 0x11) = 1;
  *(undefined *)((int)puGp000002d4 + 0x45) = 0;
  *(undefined *)((int)puGp000002d4 + 0x46) = 0;
  *(undefined *)((int)puGp000002d4 + 0x47) = 0;
  uVar4 = switchD_80057758::caseD_5();
  return uVar4;
}



/* 8005792c */
/* unresolved. visible returns 0 / invokes caseD_5 */


undefined4 resident_entry_8005792c(void)

{
  undefined4 uVar1;
  
  *(undefined *)(iGp000004d4 + 4) = 1;
  if (*(char *)(iGp000004d4 + 4) != '\0') {
    if (*(int *)(iGp00000218 + 4) != 0) {
      resident_radio_face_8002cc44(0xff,0,0);
    }
    resident_gmv_close_80056e8c();
    *puGp000004d0 = 3;
    uVar1 = switchD_80057758::caseD_5();
    return uVar1;
  }
  return 0;
}



/* 80057984 */
/* existing catalogue symbol. invokes SetDefDispEnv, SetDefDrawEnv, caseD_5 */


void switchD_80057758::caseD_2(void)

{
  short sVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  uint uVar5;
  
  if ((*(uint *)(iGp000002ec + 300) & 0x40) != 0) {
    *(undefined *)(iGp000004d4 + 4) = 1;
  }
  iVar4 = resident_gmv_decode_80056eb8(0);
  if (iVar4 != 0) {
    resident_gmv_close_80056e8c();
    uGp0000021c = resident_gmv_first_page_80056b1c();
    uGp000004c4 = *(undefined2 *)(puGp000004d0 + uGp0000021c + 9);
    uGp000004c6 = *(undefined2 *)((int)puGp000004d0 + uGp0000021c * 4 + 0x26);
    uGp000004ca = *(undefined2 *)((int)puGp000004d0 + 0x2e);
    if (puGp000004d0[0xe] == 0) {
      uGp000004c8 = *(undefined2 *)(puGp000004d0 + 0xb);
    }
    else {
      uGp000004c8 = (undefined2)(*(short *)(puGp000004d0 + 0xb) * 3 >> 1);
    }
    resident_ClearImage_800a8318(&uGp000004c4,1,1,1);
    if (*(int *)(iGp00000218 + 4) != 0) {
      resident_radio_face_8002cc44(0xff,0,0);
    }
    *puGp000004d0 = 3;
    caseD_5();
    return;
  }
  uVar5 = resident_gmv_first_page_80056b1c();
  *puGp000002d4 = *puGp000002d4 | 0x30;
  uGp0000021c = uVar5;
  SetDefDispEnv((DISPENV *)(puGp000002d4 + 6),(int)*(short *)(puGp000004d0 + uVar5 + 9),
                (int)*(short *)((int)puGp000004d0 + uVar5 * 4 + 0x26),
                (int)*(short *)(puGp000004d0 + 0xb),(int)*(short *)((int)puGp000004d0 + 0x2e));
  *(undefined *)(puGp000002d4 + 10) = 0;
  *(undefined *)((int)puGp000002d4 + 0x29) = *(undefined *)(puGp000004d0 + 0xe);
  *(undefined2 *)(puGp000002d4 + 8) = *(undefined2 *)(puGp000002d4 + 2);
  *(undefined2 *)((int)puGp000002d4 + 0x22) = *(undefined2 *)(puGp000002d4 + 3);
  uVar5 = uVar5 ^ 1;
  if (puGp000004d0[0xe] == 0) {
    sVar1 = *(short *)(puGp000004d0 + uVar5 + 9);
    sVar2 = *(short *)((int)puGp000004d0 + uVar5 * 4 + 0x26);
    iVar4 = (int)*(short *)(puGp000004d0 + 0xb);
    sVar3 = *(short *)((int)puGp000004d0 + 0x2e);
  }
  else {
    sVar1 = *(short *)(puGp000004d0 + uVar5 + 9);
    sVar2 = *(short *)((int)puGp000004d0 + uVar5 * 4 + 0x26);
    sVar3 = *(short *)((int)puGp000004d0 + 0x2e);
    iVar4 = *(short *)(puGp000004d0 + 0xb) * 3 >> 1;
  }
  SetDefDrawEnv((DRAWENV *)(puGp000002d4 + 0xb),(int)sVar1,(int)sVar2,iVar4,(int)sVar3);
  *(undefined *)(puGp000002d4 + 0x11) = 1;
  *(undefined *)((int)puGp000002d4 + 0x45) = 0;
  *(undefined *)((int)puGp000002d4 + 0x46) = 0;
  *(undefined *)((int)puGp000002d4 + 0x47) = 0;
  caseD_5();
  return;
}



/* 80057a80 */
/* unresolved. invokes SetDefDispEnv, SetDefDrawEnv, caseD_5 */


void resident_entry_80057a80(void)

{
  short sVar1;
  short sVar2;
  short sVar3;
  uint uVar4;
  int iVar5;
  
  uVar4 = resident_gmv_first_page_80056b1c();
  *puGp000002d4 = *puGp000002d4 | 0x30;
  iVar5 = iGp000004d0 + uVar4 * 4;
  uGp0000021c = uVar4;
  SetDefDispEnv((DISPENV *)(puGp000002d4 + 6),(int)*(short *)(iVar5 + 0x24),
                (int)*(short *)(iVar5 + 0x26),(int)*(short *)(iGp000004d0 + 0x2c),
                (int)*(short *)(iGp000004d0 + 0x2e));
  *(undefined *)(puGp000002d4 + 10) = 0;
  *(undefined *)((int)puGp000002d4 + 0x29) = *(undefined *)(iGp000004d0 + 0x38);
  *(undefined2 *)(puGp000002d4 + 8) = *(undefined2 *)(puGp000002d4 + 2);
  *(undefined2 *)((int)puGp000002d4 + 0x22) = *(undefined2 *)(puGp000002d4 + 3);
  if (*(int *)(iGp000004d0 + 0x38) == 0) {
    iVar5 = iGp000004d0 + (uVar4 ^ 1) * 4;
    sVar1 = *(short *)(iVar5 + 0x24);
    sVar2 = *(short *)(iVar5 + 0x26);
    iVar5 = (int)*(short *)(iGp000004d0 + 0x2c);
    sVar3 = *(short *)(iGp000004d0 + 0x2e);
  }
  else {
    iVar5 = iGp000004d0 + (uVar4 ^ 1) * 4;
    sVar1 = *(short *)(iVar5 + 0x24);
    sVar2 = *(short *)(iVar5 + 0x26);
    sVar3 = *(short *)(iGp000004d0 + 0x2e);
    iVar5 = *(short *)(iGp000004d0 + 0x2c) * 3 >> 1;
  }
  SetDefDrawEnv((DRAWENV *)(puGp000002d4 + 0xb),(int)sVar1,(int)sVar2,iVar5,(int)sVar3);
  *(undefined *)(puGp000002d4 + 0x11) = 1;
  *(undefined *)((int)puGp000002d4 + 0x45) = 0;
  *(undefined *)((int)puGp000002d4 + 0x46) = 0;
  *(undefined *)((int)puGp000002d4 + 0x47) = 0;
  switchD_80057758::caseD_5();
  return;
}



/* 80057ba8 */
/* existing catalogue symbol. visible returns 0 / body: return 0; */


undefined4 switchD_80057758::caseD_5(void)

{
  return 0;
}



/* 80057bbc */
/* upstream candidate. Purpose unresolved */


void resident_mission_movie_tick_80057bbc(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  if (*(int *)(iGp000002e0 + 4) == 0x4000) {
    resident_mission_movie_begin_800573e8();
  }
  else if (*(int *)(iGp000002e0 + 4) == 0x10000) {
    resident_mission_movie_end_80057640();
  }
  else {
    iVar3 = *(int *)(iGp000002ec + 4);
    iVar1 = iGp000004d0 + iVar3 * 8 + 0xc;
    *(int *)(iGp000004d0 + 0x20) = iVar1;
    *(undefined4 *)(iGp000004d0 + 0x1c) = *(undefined4 *)(iGp000004d0 + iVar3 * 4 + 4);
    resident_entry_800a8680(iVar1,2);
    iVar1 = resident_gmv_play_80057720();
    if (iVar1 == 0) {
      if (*(int *)(iGp00000218 + 4) != 0) {
        uVar2 = resident_update_stream_face_display_8002d3f4(*(undefined4 *)(iGp000004d0 + 0x20),*(undefined4 *)(iGp000004d0 + 0x1c)
                            );
        *(undefined4 *)(iGp000004d0 + 0x1c) = uVar2;
      }
      resident_entry_800a8788(*(int *)(iGp000004d0 + 0x20) + 4);
    }
    else {
      resident_request_exit_80032f18(0x10000,*(undefined4 *)(iGp000002e0 + 8));
    }
  }
  return;
}



/* 80057bc0 */
/* unresolved. Purpose unresolved */


void resident_entry_80057bc0(void)

{
  int in_v0;
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  if (*(int *)(in_v0 + 4) == 0x4000) {
    resident_mission_movie_begin_800573e8();
  }
  else if (*(int *)(in_v0 + 4) == 0x10000) {
    resident_mission_movie_end_80057640();
  }
  else {
    iVar3 = *(int *)(iGp000002ec + 4);
    iVar1 = iGp000004d0 + iVar3 * 8 + 0xc;
    *(int *)(iGp000004d0 + 0x20) = iVar1;
    *(undefined4 *)(iGp000004d0 + 0x1c) = *(undefined4 *)(iGp000004d0 + iVar3 * 4 + 4);
    resident_entry_800a8680(iVar1,2);
    iVar1 = resident_gmv_play_80057720();
    if (iVar1 == 0) {
      if (*(int *)(iGp00000218 + 4) != 0) {
        uVar2 = resident_update_stream_face_display_8002d3f4(*(undefined4 *)(iGp000004d0 + 0x20),*(undefined4 *)(iGp000004d0 + 0x1c)
                            );
        *(undefined4 *)(iGp000004d0 + 0x1c) = uVar2;
      }
      resident_entry_800a8788(*(int *)(iGp000004d0 + 0x20) + 4);
    }
    else {
      resident_request_exit_80032f18(0x10000,*(undefined4 *)(iGp000002e0 + 8));
    }
  }
  return;
}



/* 80057cc4 */
/* reviewed. Clears the pending flag after a movie subtitle resource request. The association with individual movies needs a playback trace. */


void resident_movie_subtitles_loaded_80057cc4(void)

{
  *(undefined4 *)(iGp00000218 + 8) = 0;
  return;
}



/* 80057cd0 */
/* upstream candidate. visible returns 0x60000002, 0x4000000 */


undefined4 resident_gmv_phase0_80057cd0(void)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  
  uGp000004cc = 0;
  resident_cd_reset_8002c6a8(0,0);
  *(undefined *)(puGp000002d4 + 4) = 0;
  *(undefined *)((int)puGp000002d4 + 0x11) = 0;
  *(undefined *)((int)puGp000002d4 + 0x12) = 0;
  *puGp000002d4 = *puGp000002d4 | 8;
  if ((*(char *)(iGp000002ec + 0x3a8) == '\0') &&
     (*(char *)(iGp000002ec + 0x3a4) = *(char *)(iGp000002ec + 0x3a4) + '\x01',
     (*(byte *)(iGp000002ec + 0x3a4) & 3) != 1)) {
    if ((*(uint *)(iGp000002ec + 0x128) & 0x300) == 0x300) {
      *(undefined *)(iGp000002ec + 0x3a5) = 2;
    }
    else {
      *(undefined *)(iGp000002ec + 0x3a5) = 1;
    }
    return 0x60000002;
  }
  uVar2 = (uint)(*(byte *)(iGp000002ec + 0x39c) & *(byte *)(iGp000002ec + 0x3a7));
  puGp00000218[1] = uVar2;
  iVar3 = (int)*(short *)((uint)*(byte *)(iGp000002ec + 0x3a8) * 8 + iGp00000220 + 4);
  if ((uVar2 == 0) || (iVar3 == 0)) {
    *puGp00000218 = 0;
    puGp00000218[1] = 0;
  }
  else {
    uVar1 = resident_ld_record_size_8002c5e0(iVar3);
    uVar1 = resident_mem_alloc_80027410(uVar1);
    *puGp00000218 = uVar1;
    puGp00000218[2] = 1;
    resident_ld_request_8002c7ac(iVar3,uVar1,resident_movie_subtitles_loaded_80057cc4);
  }
  return 0x4000000;
}



/* 80057e34 */
/* upstream candidate. Purpose unresolved */


undefined4 resident_gmv_phase1_80057e34(void)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  
  uVar1 = 0x4000000;
  if (((piGp00000218[1] != 0) && (*piGp00000218 != 0)) && (uVar1 = 0, piGp00000218[2] == 0)) {
    puVar2 = (undefined4 *)resident_ld_relocate_dir_80027338();
    uVar1 = resident_ld_relocate_dir_80027338(*puVar2);
    resident_ld_upload_tims_8002722c(uVar1,*(undefined4 *)*puVar2);
    resident_entry_800a8194(0);
    uVar1 = 0x4000000;
  }
  return uVar1;
}



/* 80057e38 */
/* unresolved. Purpose unresolved */


undefined4 resident_entry_80057e38(void)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int *in_v1;
  
  uVar1 = 0x4000000;
  if (((in_v1[1] != 0) && (*in_v1 != 0)) && (uVar1 = 0, in_v1[2] == 0)) {
    puVar2 = (undefined4 *)resident_ld_relocate_dir_80027338();
    uVar1 = resident_ld_relocate_dir_80027338(*puVar2);
    resident_ld_upload_tims_8002722c(uVar1,*(undefined4 *)*puVar2);
    resident_entry_800a8194(0);
    uVar1 = 0x4000000;
  }
  return uVar1;
}



/* 80057ebc */
/* upstream candidate. Purpose unresolved */


undefined4 resident_gmv_phase2_80057ebc(void)

{
  undefined *puVar1;
  char cVar2;
  short sVar3;
  uint uVar4;
  uint *puVar5;
  undefined4 uVar6;
  undefined auStack_18 [4];
  undefined4 uStack_14;
  
  cVar2 = *(char *)(puGp000002ec + 0xea);
  if (((cVar2 == '\a') || (cVar2 == '\x10')) || (cVar2 == '\f')) {
    uVar6 = 0x60000006;
  }
  else if (cVar2 == '\x1d') {
    uVar6 = 0x60000008;
  }
  else if (cVar2 == '\x1e') {
    uVar6 = 0x60000007;
  }
  else {
    if (iGp000004cc == 0) {
      *(undefined *)(puGp000002d4 + 4) = 0;
      puGp000002d4[1] = 0;
      puGp000002d4[5] = 0;
      *(undefined *)((int)puGp000002d4 + 0x11) = 0;
      *(undefined *)((int)puGp000002d4 + 0x12) = 0;
      *puGp000002d4 = *puGp000002d4 | 9;
      *puGp000002ec = *puGp000002ec | 0x10000004;
    }
    iGp000004cc = iGp000004cc + 1;
    uVar6 = 0;
    if ((2 < iGp000004cc) && (uVar6 = 0, puGp000002ec[1] != 0)) {
      puGp000004d0 = (undefined4 *)resident_mem_alloc_80027410(0x44);
      uVar6 = resident_mem_alloc_80027410(0x400);
      puGp000004d0[1] = uVar6;
      uVar6 = resident_mem_alloc_80027410(0x400);
      puGp000004d0[2] = uVar6;
      *(undefined2 *)(puGp000004d0 + 0xb) = 0x140;
      *puGp000004d0 = 0;
      *(undefined2 *)(puGp000004d0 + 9) = 0;
      *(undefined2 *)((int)puGp000004d0 + 0x26) = 0;
      *(undefined2 *)(puGp000004d0 + 10) = 0;
      *(undefined2 *)((int)puGp000004d0 + 0x2a) = 0x100;
      *(undefined2 *)((int)puGp000004d0 + 0x2e) = 0xf0;
      *(undefined2 *)(puGp000004d0 + 0xc) = 0;
      *(undefined2 *)((int)puGp000004d0 + 0x32) = 0x20;
      DAT_800bce80 = 0;
      sVar3 = *(short *)((uint)*(byte *)(puGp000002ec + 0xea) * 8 + iGp00000220);
      puGp000004d0[0xe] = 1;
      puGp000004d0[0x10] = 0x78;
      puGp000004d0[0xd] = (int)sVar3;
      puVar1 = auStack_18 + 3;
      uVar4 = (uint)puVar1 & 3;
      *(uint *)(puVar1 + -uVar4) =
           *(uint *)(puVar1 + -uVar4) & -1 << (uVar4 + 1) * 8 | DAT_800bcd98 >> (3 - uVar4) * 8;
      auStack_18 = (undefined  [4])DAT_800bcd98;
      uVar4 = (int)&uStack_14 + 3U & 3;
      puVar5 = (uint *)(((int)&uStack_14 + 3U) - uVar4);
      *puVar5 = *puVar5 & -1 << (uVar4 + 1) * 8 | DAT_800bcd9c >> (3 - uVar4) * 8;
      uStack_14 = DAT_800bcd9c;
      uVar6 = resident_mem_alloc_80027410(0x26c00);
      puGp000004d0[0xf] = uVar6;
      resident_entry_800a84a0(auStack_18);
      resident_entry_800a8194(0);
      uGp000004c4 = 0;
      uGp000004c6 = 0;
      uGp000004c8 = 0x1e0;
      uGp000004ca = 0xf0;
      resident_ClearImage_800a8318(&uGp000004c4,1,1,1);
      uGp000004c4 = 0;
      uGp000004c6 = 0x100;
      resident_ClearImage_800a8318(&uGp000004c4,1,1,1);
      resident_entry_800a8194(0);
      if (*(int *)(iGp00000218 + 4) != 0) {
        resident_radio_face_8002cc44(9,0,0);
      }
      uVar6 = 0x4000000;
    }
  }
  return uVar6;
}



/* 80057ec0 */
/* unresolved. Purpose unresolved */


undefined4 resident_entry_80057ec0(void)

{
  undefined *puVar1;
  char cVar2;
  short sVar3;
  uint uVar4;
  uint *puVar5;
  int in_v0;
  undefined4 uVar6;
  undefined auStack_18 [4];
  undefined4 uStack_14;
  
  cVar2 = *(char *)(in_v0 + 0x3a8);
  if (((cVar2 == '\a') || (cVar2 == '\x10')) || (cVar2 == '\f')) {
    uVar6 = 0x60000006;
  }
  else if (cVar2 == '\x1d') {
    uVar6 = 0x60000008;
  }
  else if (cVar2 == '\x1e') {
    uVar6 = 0x60000007;
  }
  else {
    if (iGp000004cc == 0) {
      *(undefined *)(puGp000002d4 + 4) = 0;
      puGp000002d4[1] = 0;
      puGp000002d4[5] = 0;
      *(undefined *)((int)puGp000002d4 + 0x11) = 0;
      *(undefined *)((int)puGp000002d4 + 0x12) = 0;
      *puGp000002d4 = *puGp000002d4 | 9;
      *puGp000002ec = *puGp000002ec | 0x10000004;
    }
    iGp000004cc = iGp000004cc + 1;
    uVar6 = 0;
    if ((2 < iGp000004cc) && (uVar6 = 0, puGp000002ec[1] != 0)) {
      puGp000004d0 = (undefined4 *)resident_mem_alloc_80027410(0x44);
      uVar6 = resident_mem_alloc_80027410(0x400);
      puGp000004d0[1] = uVar6;
      uVar6 = resident_mem_alloc_80027410(0x400);
      puGp000004d0[2] = uVar6;
      *(undefined2 *)(puGp000004d0 + 0xb) = 0x140;
      *puGp000004d0 = 0;
      *(undefined2 *)(puGp000004d0 + 9) = 0;
      *(undefined2 *)((int)puGp000004d0 + 0x26) = 0;
      *(undefined2 *)(puGp000004d0 + 10) = 0;
      *(undefined2 *)((int)puGp000004d0 + 0x2a) = 0x100;
      *(undefined2 *)((int)puGp000004d0 + 0x2e) = 0xf0;
      *(undefined2 *)(puGp000004d0 + 0xc) = 0;
      *(undefined2 *)((int)puGp000004d0 + 0x32) = 0x20;
      DAT_800bce80 = 0;
      sVar3 = *(short *)((uint)*(byte *)(puGp000002ec + 0xea) * 8 + iGp00000220);
      puGp000004d0[0xe] = 1;
      puGp000004d0[0x10] = 0x78;
      puGp000004d0[0xd] = (int)sVar3;
      puVar1 = auStack_18 + 3;
      uVar4 = (uint)puVar1 & 3;
      *(uint *)(puVar1 + -uVar4) =
           *(uint *)(puVar1 + -uVar4) & -1 << (uVar4 + 1) * 8 | DAT_800bcd98 >> (3 - uVar4) * 8;
      auStack_18 = (undefined  [4])DAT_800bcd98;
      uVar4 = (int)&uStack_14 + 3U & 3;
      puVar5 = (uint *)(((int)&uStack_14 + 3U) - uVar4);
      *puVar5 = *puVar5 & -1 << (uVar4 + 1) * 8 | DAT_800bcd9c >> (3 - uVar4) * 8;
      uStack_14 = DAT_800bcd9c;
      uVar6 = resident_mem_alloc_80027410(0x26c00);
      puGp000004d0[0xf] = uVar6;
      resident_entry_800a84a0(auStack_18);
      resident_entry_800a8194(0);
      uGp000004c4 = 0;
      uGp000004c6 = 0;
      uGp000004c8 = 0x1e0;
      uGp000004ca = 0xf0;
      resident_ClearImage_800a8318(&uGp000004c4,1,1,1);
      uGp000004c4 = 0;
      uGp000004c6 = 0x100;
      resident_ClearImage_800a8318(&uGp000004c4,1,1,1);
      resident_entry_800a8194(0);
      if (*(int *)(iGp00000218 + 4) != 0) {
        resident_radio_face_8002cc44(9,0,0);
      }
      uVar6 = 0x4000000;
    }
  }
  return uVar6;
}


