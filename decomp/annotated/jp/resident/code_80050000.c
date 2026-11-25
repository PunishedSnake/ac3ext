/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800500ec */
/* upstream candidate. Purpose unresolved */


void resident_beh_ghost_800500ec(int param_1)

{
  int iVar1;
  
  iVar1 = iGp0000034c + param_1 * 0xb8;
  if (*(char *)(iVar1 + 0x3e) == '\0') {
    *(undefined *)(iVar1 + 99) = 0x1b;
    *(undefined *)(iVar1 + 0x61) = 9;
    *(undefined *)(iVar1 + 0x3e) = 1;
  }
  return;
}



/* 80050134 */
/* upstream candidate. Purpose unresolved */


void resident_beh_hold_80050134(int param_1)

{
  int iVar1;
  
  iVar1 = iGp0000034c + param_1 * 0xb8;
  if (*(char *)(iVar1 + 0x3e) == '\0') {
    *(undefined2 *)(iVar1 + 0x80) = 0;
    *(undefined2 *)(iVar1 + 0x82) = 0;
    *(undefined2 *)(iVar1 + 0x84) = 0;
    *(undefined *)(iVar1 + 0x3e) = 1;
  }
  *(undefined *)(iVar1 + 0x61) = 8;
  *(undefined *)(iVar1 + 99) = 0;
  return;
}



/* 80050184 */
/* upstream candidate. Purpose unresolved */


void resident_beh_timed_exit_80050184(int param_1)

{
  char cVar1;
  short sVar2;
  undefined2 uVar3;
  uint uVar4;
  uint *puVar5;
  
  puVar5 = (uint *)(iGp0000034c + param_1 * 0xb8);
  cVar1 = *(char *)((int)puVar5 + 0x3e);
  if (cVar1 == '\0') {
    sVar2 = *(short *)(iGp000002ec + 0x38c);
                    /* Possible PsyQ macro: setPolyG3() + setSemiTrans(polyG3, 1) */
    *(undefined *)((int)puVar5 + 99) = 0x32;
    if (sVar2 == 7) {
      uVar3 = 0x96;
    }
    else if (sVar2 == 0x1f) {
      uVar3 = 0x168;
    }
    else if (sVar2 == 0x29) {
      uVar3 = 0x1a4;
      if (param_1 == 2) {
        uVar3 = 0xf0;
      }
    }
    else {
      uVar3 = 0x28;
      if (sVar2 == 0x32) {
        uVar3 = 0xd2;
      }
    }
    *(undefined2 *)(puVar5 + 0x10) = uVar3;
    *(undefined *)((int)puVar5 + 0x3e) = 1;
  }
  else if (cVar1 == '\x01') {
    if (*(short *)(puVar5 + 0x10) == 0) {
      *(undefined *)((int)puVar5 + 0x3e) = 2;
    }
  }
  else if (cVar1 == '\x02') {
                    /* Possible PsyQ macro: setPolyGT3() */
    *(undefined *)((int)puVar5 + 99) = 0x34;
    puVar5[0x1b] = 0;
    puVar5[0x1a] = 0;
    uVar4 = 0x800000;
    if (*(short *)(iGp000002ec + 0x38c) == 0x1f) {
      uVar4 = 0x200000;
    }
    puVar5[0x1c] = uVar4;
    *(undefined *)((int)puVar5 + 0x3e) = 3;
  }
  else if ((*puVar5 & 0x400000) != 0) {
    *(undefined *)((int)puVar5 + 0x3d) = 0xff;
    *(undefined4 *)(param_1 * 0x40 + iGp00000384 + 0x24) = 0xffffffff;
  }
  *(undefined *)((int)puVar5 + 0x61) = 9;
  if (0 < *(short *)(puVar5 + 0x10)) {
    *(short *)(puVar5 + 0x10) = *(short *)(puVar5 + 0x10) + -1;
  }
  return;
}



/* 800502d4 */
/* upstream candidate. Purpose unresolved */


void resident_beh_escort_count_800502d4(int param_1)

{
  char cVar1;
  short sVar2;
  undefined4 uVar3;
  uint *puVar4;
  
  puVar4 = (uint *)(iGp0000034c + param_1 * 0xb8);
  cVar1 = *(char *)((int)puVar4 + 0x3e);
  if (cVar1 == '\0') {
    *(undefined *)((int)puVar4 + 99) = 0;
    if ((*(uint *)(iGp000002e0 + 4) & 0x800) != 0) {
      *(short *)(puVar4 + 0x10) = *(short *)(puVar4 + 0x10) + 1;
    }
    if (0x96 < *(short *)(puVar4 + 0x10)) {
      *(undefined *)((int)puVar4 + 0x3e) = 1;
    }
  }
  else if (cVar1 == '\x01') {
    *(undefined *)((int)puVar4 + 99) = 0xc;
    *(undefined2 *)(puVar4 + 0x1f) = 0x800;
    *(undefined2 *)(puVar4 + 0x1e) = 0x400;
    *(undefined2 *)((int)puVar4 + 0x7a) = 0;
    *(undefined *)((int)puVar4 + 0x3e) = 2;
  }
  else if (cVar1 == '\x02') {
    if ((*puVar4 & 0x400000) != 0) {
      *(undefined *)((int)puVar4 + 0x3e) = 3;
    }
  }
  else if (cVar1 == '\x03') {
    *(undefined *)((int)puVar4 + 99) = 0;
  }
  if ((*(uint *)(iGp000002e0 + 4) & 0x800) != 0) {
    if (((int)(*(uint **)(&DAT_800c6ed0 + param_1 * 4))[1] < 0x1001) ||
       ((**(uint **)(&DAT_800c6ed0 + param_1 * 4) & 2) != 0)) {
      if ((*(ushort *)(iGp00000340 + 8) & 0xf) == 0) {
        uVar3 = 7;
        if ((*(short *)(iGp000002ec + 0x38c) != 7) &&
           (uVar3 = 6, *(short *)(iGp000002ec + 0x38c) == 0x2c)) {
          uVar3 = 8;
        }
        resident_hud_message_8004291c(uVar3);
      }
      *(undefined *)(iGp00000340 + 10) = 1;
      sVar2 = *(short *)(iGp00000340 + 8) + 1;
    }
    else {
      *(undefined *)(iGp00000340 + 10) = 0;
      sVar2 = *(short *)(iGp00000340 + 8) + -1;
    }
    *(short *)(iGp00000340 + 8) = sVar2;
  }
  if ((((*(uint *)(iGp000002e0 + 4) & 0x2000) != 0) && (*(char *)(iGp00000340 + 0x2f) == '\x01')) &&
     ((*(uint *)(iGp000002e0 + 0xc) & 0xf) == 0)) {
    if (*(short *)(iGp000002ec + 0x38c) == 7) {
      uVar3 = 0xf;
    }
    else {
      uVar3 = 0xe;
      if (*(short *)(iGp000002ec + 0x38c) == 0x2c) {
        uVar3 = 0x10;
      }
    }
    resident_hud_message_8004291c(uVar3);
  }
  *(undefined *)((int)puVar4 + 0x61) = 8;
  return;
}



/* 80050534 */
/* upstream candidate. Purpose unresolved */


void resident_beh_turn_away_80050534(int param_1)

{
  char cVar1;
  uint *puVar2;
  
  puVar2 = (uint *)(iGp0000034c + param_1 * 0xb8);
  cVar1 = *(char *)((int)puVar2 + 0x3e);
  if (cVar1 == '\0') {
    *(undefined *)((int)puVar2 + 99) = 0;
    *(undefined *)((int)puVar2 + 0x3e) = 1;
  }
  else if (cVar1 == '\x01') {
    *(undefined *)((int)puVar2 + 99) = 0xc;
    *(undefined2 *)(puVar2 + 0x1f) = 0xf800;
    *(undefined2 *)(puVar2 + 0x1e) = 0x800;
    *(undefined2 *)((int)puVar2 + 0x7a) = 0;
    *(undefined *)((int)puVar2 + 0x3e) = 2;
  }
  else if (cVar1 == '\x02') {
    if ((*puVar2 & 0x400000) != 0) {
      *(undefined *)((int)puVar2 + 0x3e) = 3;
    }
  }
  else if (cVar1 == '\x03') {
    *(undefined *)((int)puVar2 + 99) = 0;
  }
  *(undefined *)((int)puVar2 + 0x61) = 8;
  return;
}



/* 800505dc */
/* upstream candidate. Purpose unresolved */


void resident_goal_clamp_800505dc(undefined4 param_1,int *param_2)

{
  int iVar1;
  
  resident_goal_clamp_y_80050690();
  iVar1 = *(int *)(iGp0000033c + 0x10) + 0x4000000;
  if (*param_2 < iVar1) {
    *param_2 = iVar1;
  }
  iVar1 = *(int *)(iGp0000033c + 0x14) + -0x4000000;
  if (iVar1 < *param_2) {
    *param_2 = iVar1;
  }
  iVar1 = *(int *)(iGp0000033c + 0x18) + 0x4000000;
  if (param_2[2] < iVar1) {
    param_2[2] = iVar1;
  }
  iVar1 = *(int *)(iGp0000033c + 0x1c) + -0x4000000;
  if (iVar1 < param_2[2]) {
    param_2[2] = iVar1;
  }
  return;
}



/* 80050690 */
/* upstream candidate. Purpose unresolved */


void resident_goal_clamp_y_80050690(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(*(int *)(param_1 * 0x40 + iGp00000384 + 0x18) + 8);
  if (iVar1 < *(int *)(param_2 + 4)) {
    *(int *)(param_2 + 4) = iVar1;
  }
  iVar1 = *(int *)(*(int *)(param_1 * 0x40 + iGp00000384 + 0x18) + 4);
  if (*(int *)(param_2 + 4) < iVar1) {
    *(int *)(param_2 + 4) = iVar1;
  }
  return;
}



/* 800506f8 */
/* upstream candidate. Purpose unresolved */


void resident_ai_behaviour_reset_800506f8(int param_1)

{
  int iVar1;
  
  iVar1 = iGp0000034c + param_1 * 0xb8;
  *(undefined *)(iVar1 + 0x3d) = 0;
  *(undefined *)(iVar1 + 99) = 0;
  return;
}



/* 80050720 */
/* upstream candidate. visible returns 1 */


undefined4 resident_ai_goal_default_80050720(int param_1)

{
  char cVar1;
  undefined uVar2;
  uint *puVar3;
  
  puVar3 = (uint *)(iGp0000034c + param_1 * 0xb8);
  if (*(char *)(puVar3 + 0x18) == -1) {
    *(undefined *)((int)puVar3 + 0x3d) = 0;
    *(undefined *)((int)puVar3 + 0x3f) = 0xff;
    puVar3[0x11] = puVar3[8];
    puVar3[0x12] = puVar3[9];
    puVar3[0x13] = puVar3[10];
    puVar3[0x14] = puVar3[0xb];
    if ((*puVar3 & 0x2000000) == 0) {
      cVar1 = resident_ground_pick_target_80046124();
      *(char *)(puVar3 + 0x18) = cVar1;
      if (cVar1 != -1) {
        *(undefined *)((int)puVar3 + 0x3d) = 1;
        puVar3[0x13] = 0;
        puVar3[0x12] = 0;
        puVar3[0x11] = 0;
        *(undefined *)((int)puVar3 + 0x3f) = *(undefined *)(puVar3 + 0x18);
      }
    }
  }
  else {
    cVar1 = *(char *)(puVar3 + 0xf);
    if (cVar1 != '\0') {
      if (cVar1 == '\x01') {
        if ((*puVar3 & 0x1000000) == 0) {
          if (*(uint *)(*(int *)(param_1 * 0x40 + iGp00000384 + 0x1c) + 8) <= puVar3[0x28]) {
            return 1;
          }
          *(undefined *)((int)puVar3 + 0x3d) = 4;
          return 1;
        }
      }
      else if ((cVar1 == '\x04') && ((*puVar3 & 0x1000000) == 0)) {
        if (puVar3[0x28] <= *(uint *)(*(int *)(param_1 * 0x40 + iGp00000384 + 0x1c) + 8)) {
          return 1;
        }
        *(undefined *)((int)puVar3 + 0x3d) = 1;
        return 1;
      }
      uVar2 = resident_pair_drop_target_800464b0();
      *(undefined *)(puVar3 + 0x18) = uVar2;
      *(undefined *)((int)puVar3 + 0x3d) = 0;
      *(undefined *)((int)puVar3 + 0x3f) = 0xff;
      puVar3[0x11] = puVar3[8];
      puVar3[0x12] = puVar3[9];
      puVar3[0x13] = puVar3[10];
      puVar3[0x14] = puVar3[0xb];
    }
  }
  return 1;
}



/* 800508d0 */
/* upstream candidate. visible returns 0, 1 */


undefined4 resident_ai_goal_escort_800508d0(int param_1)

{
  undefined uVar1;
  char cVar2;
  uint *puVar3;
  
  puVar3 = (uint *)(iGp0000034c + param_1 * 0xb8);
  if (*(short *)(*(int *)((uint)*(byte *)((int)puVar3 + 0x1f) * 4 + iGp000002e8) + 0x4e) < 1) {
    *(undefined *)(puVar3 + 7) = 0xff;
    return 0;
  }
  if ((((*(char *)(puVar3 + 7) == '\x04') && (*(char *)(puVar3 + 0xf) == '\x02')) &&
      ((*puVar3 & 0x2000000) != 0)) &&
     ((uint)*(byte *)((int)puVar3 + 0x3f) == (uint)*(byte *)((int)puVar3 + 0x1f))) {
    return 1;
  }
  if ((*puVar3 & 0x1000000) == 0) {
    if (*(char *)(puVar3 + 0x18) == -1) {
      if (*(char *)(puVar3 + 7) == '\x02') {
        uVar1 = resident_pair_add_800463b8(param_1,*(undefined *)((int)puVar3 + 0x1f));
        *(undefined *)(puVar3 + 0x18) = uVar1;
      }
      if (*(char *)(puVar3 + 0x18) != -1) {
LAB_800509ec:
        *(undefined *)((int)puVar3 + 0x3d) = 1;
        puVar3[0x11] = 0;
        puVar3[0x12] = 0;
        puVar3[0x13] = 0;
        *(undefined *)((int)puVar3 + 0x3f) = *(undefined *)(puVar3 + 0x18);
        return 1;
      }
      cVar2 = resident_ground_pick_target_80046124(param_1);
      *(char *)(puVar3 + 0x18) = cVar2;
      if (cVar2 != -1) goto LAB_800509ec;
      goto LAB_80050a98;
    }
    cVar2 = *(char *)(puVar3 + 0xf);
    if (cVar2 == '\x01') {
      if (*(uint *)(*(int *)(param_1 * 0x40 + iGp00000384 + 0x1c) + 8) <= puVar3[0x28]) {
        return 1;
      }
      *(undefined *)((int)puVar3 + 0x3d) = 4;
      return 1;
    }
    if (cVar2 == '\x04') {
      if (*(uint *)(*(int *)(param_1 * 0x40 + iGp00000384 + 0x1c) + 8) < puVar3[0x28]) {
        *(undefined *)((int)puVar3 + 0x3d) = 1;
        return 1;
      }
      return 1;
    }
    if (cVar2 == '\x02') {
      return 1;
    }
  }
  uVar1 = resident_pair_drop_target_800464b0(param_1);
  *(undefined *)(puVar3 + 0x18) = uVar1;
LAB_80050a98:
  resident_escort_position_80050ac0(param_1);
  return 1;
}



/* 80050ac0 */
/* upstream candidate. invokes rand */


void resident_escort_position_80050ac0(uint param_1)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  
  iVar3 = iGp0000034c + param_1 * 0xb8;
  *(undefined *)(iVar3 + 0x3f) = *(undefined *)(iVar3 + 0x1f);
  if (*(char *)(iVar3 + 0x3d) != '\x02') {
    *(undefined *)(iVar3 + 0x3d) = 2;
    if (*(char *)(iVar3 + 0x1c) == '\x02') {
      *(undefined4 *)(iVar3 + 0x44) = 0;
      uVar2 = rand();
      *(uint *)(iVar3 + 0x48) = ((uVar2 & 0x1ff) - 0x100) * 0x80;
      *(undefined4 *)(iVar3 + 0x4c) = 0x1000000;
    }
    else if (*(char *)(iVar3 + 0x1c) == '\x04') {
      *(int *)(iVar3 + 0x44) = (int)(short)(&DAT_800104ac)[(param_1 & 0xf) * 0x400] << 7;
      uVar2 = rand();
      sVar1 = (&DAT_800104ac)[(param_1 & 0xf) * 0x400 + 0x1000];
      *(uint *)(iVar3 + 0x48) = ((uVar2 & 0x1ff) - 0x100) * 0x80;
      *(int *)(iVar3 + 0x4c) = (int)sVar1 << 7;
    }
  }
  return;
}



/* 80050bb4 */
/* upstream candidate. visible returns 0, 1 */


undefined4 resident_ai_goal_chase_80050bb4(int param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  
  iVar3 = iGp0000034c + param_1 * 0xb8;
  if (*(short *)(piGp000002e8[*(byte *)(iVar3 + 0x1f)] + 0x4e) < 1) {
    *(undefined *)(iVar3 + 0x1c) = 0xff;
    return 0;
  }
  *(byte *)(iVar3 + 0x3f) = *(byte *)(iVar3 + 0x1f);
  *(undefined *)(iVar3 + 0x60) = *(undefined *)(iVar3 + 0x1f);
  *(uint *)(&DAT_800c6fd0 + param_1 * 4) = *(uint *)(&DAT_800c6fd0 + param_1 * 4) | 0x10000;
  if (*(int *)(iVar3 + 0x38) == 0) {
    *(undefined *)(iVar3 + 0x3d) = 1;
    *(undefined4 *)(iVar3 + 0x44) = 0;
    *(undefined4 *)(iVar3 + 0x48) = 0;
    *(undefined *)(iVar3 + 0x3f) = *(undefined *)(iVar3 + 0x1f);
    if (*(char *)(iVar3 + 0x1d) == '\0') {
      *(undefined *)(iVar3 + 0x1d) = 1;
      iVar2 = *(int *)(iGp000002e0 + 0xc) << 0xd;
    }
    else {
      *(undefined *)(iVar3 + 0x1d) = 0;
      iVar2 = (*(int *)(iGp000002e0 + 0xc) * 2 + -20000) * 0x1000;
    }
    *(int *)(iVar3 + 0x4c) = iVar2;
  }
  else {
    iVar2 = param_1 * 0x40 + iGp00000384;
    if (*(int *)(iVar3 + 0x38) == (int)*(short *)(*(int *)(iVar2 + 0x18) + 0x14)) {
      *(undefined *)(iVar3 + 0x3d) = 0;
      iVar2 = *piGp000002e8;
      uVar4 = *(undefined4 *)(iVar2 + 0xc);
      uVar5 = *(undefined4 *)(iVar2 + 0x10);
      uVar6 = *(undefined4 *)(iVar2 + 0x14);
      *(undefined4 *)(iVar3 + 0x44) = *(undefined4 *)(iVar2 + 8);
      *(undefined4 *)(iVar3 + 0x48) = uVar4;
      *(undefined4 *)(iVar3 + 0x4c) = uVar5;
      *(undefined4 *)(iVar3 + 0x50) = uVar6;
    }
    else {
      cVar1 = *(char *)(iVar3 + 0x3c);
      if (cVar1 == '\x01') {
        if (*(uint *)(iVar3 + 0xa0) < *(uint *)(*(int *)(iVar2 + 0x1c) + 8)) {
          *(undefined *)(iVar3 + 0x3d) = 4;
        }
      }
      else {
        if (cVar1 != '\x04') {
          if (cVar1 != '\0') {
            *(undefined *)(iVar3 + 0x3d) = 1;
            *(undefined4 *)(iVar3 + 0x44) = 0;
            *(undefined4 *)(iVar3 + 0x48) = 0;
            *(undefined *)(iVar3 + 0x3f) = *(undefined *)(iVar3 + 0x1f);
            if (*(char *)(iVar3 + 0x1d) == '\0') {
              *(undefined *)(iVar3 + 0x1d) = 1;
              iVar2 = *(int *)(iGp000002e0 + 0xc) << 0xd;
            }
            else {
              *(undefined *)(iVar3 + 0x1d) = 0;
              iVar2 = (*(int *)(iGp000002e0 + 0xc) * 2 + -20000) * 0x1000;
            }
            *(int *)(iVar3 + 0x4c) = iVar2;
            *(undefined4 *)(iVar3 + 0x38) = 0;
            return 1;
          }
          return 1;
        }
        if (*(uint *)(*(int *)(iVar2 + 0x1c) + 8) < *(uint *)(iVar3 + 0xa0)) {
          *(undefined *)(iVar3 + 0x3d) = 1;
        }
      }
    }
  }
  *(int *)(iVar3 + 0x38) = *(int *)(iVar3 + 0x38) + 1;
  return 1;
}



/* 80050de8 */
/* upstream candidate. visible returns 1, 0 */


undefined4 resident_ai_follow_path_80050de8(int param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint *puVar4;
  
  puVar4 = (uint *)(iGp0000034c + param_1 * 0xb8);
  iVar3 = *(int *)(&DAT_800c7110 +
                  (uint)*(byte *)(*(int *)(param_1 * 0x40 + iGp00000384 + 0x30) + 2) * 4);
  if (*(char *)((int)puVar4 + 0x1d) == '\0') {
    puVar4[0xe] = 0;
    *(undefined *)((int)puVar4 + 0x1d) = 1;
    resident_path_point_80050fa8(puVar4,iVar3 + puVar4[0xe] * 0x20);
    return 1;
  }
  if ((*(short *)(piGp000002e8[param_1] + 0x48) == 0x2c) && (*(short *)(*piGp000002e8 + 0x4e) < 0))
  {
                    /* Possible PsyQ macro: setPolyG3() + setSemiTrans(polyG3, 1) */
    *(undefined *)((int)puVar4 + 99) = 0x32;
    *(undefined *)((int)puVar4 + 0x61) = 9;
    return 0;
  }
  uVar2 = *puVar4;
  iVar1 = iVar3 + puVar4[0xe] * 0x20;
  if ((uVar2 & 0x400000) == 0) {
    if (*(char *)(iVar1 + 3) == '\x01') {
      if ((int)puVar4[0x22] < *(int *)(iVar1 + 4)) {
        *puVar4 = uVar2 | 0x400000;
      }
    }
    else if ((*(char *)(iVar1 + 3) == '\x02') &&
            (*(int *)(iVar1 + 4) <= (int)*(short *)((int)puVar4 + 0x66))) {
      *puVar4 = uVar2 | 0x400000;
    }
    if ((*puVar4 & 0x400000) == 0) goto LAB_80050f90;
  }
  uVar2 = puVar4[0xe];
  puVar4[0xe] = uVar2 + 1;
  resident_path_point_80050fa8(puVar4,iVar3 + (uVar2 + 1) * 0x20);
  if (*(char *)((int)puVar4 + 99) == -1) {
    *(undefined *)(puVar4 + 7) = 0xff;
    return 0;
  }
  *puVar4 = *puVar4 & 0xffbfffff;
LAB_80050f90:
  *(undefined *)((int)puVar4 + 0x3d) = 0xd;
  return 1;
}



/* 80050fa8 */
/* upstream candidate. Purpose unresolved */


void resident_path_point_80050fa8(int param_1,int param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  *(undefined *)(param_1 + 99) = *(undefined *)(param_2 + 1);
  uVar1 = *(undefined4 *)(param_2 + 0xc);
  uVar2 = *(undefined4 *)(param_2 + 0x10);
  uVar3 = *(undefined4 *)(param_2 + 0x14);
  *(undefined4 *)(param_1 + 0x68) = *(undefined4 *)(param_2 + 8);
  *(undefined4 *)(param_1 + 0x6c) = uVar1;
  *(undefined4 *)(param_1 + 0x70) = uVar2;
  *(undefined4 *)(param_1 + 0x74) = uVar3;
  uVar1 = *(undefined4 *)(param_2 + 0x1c);
  *(undefined4 *)(param_1 + 0x78) = *(undefined4 *)(param_2 + 0x18);
  *(undefined4 *)(param_1 + 0x7c) = uVar1;
  if (*(byte *)(param_1 + 99) - 0x32 < 2) {
    *(undefined *)(param_1 + 0x61) = 9;
    return;
  }
  *(undefined *)(param_1 + 0x61) = 0;
  return;
}



/* 80051010 */
/* upstream candidate. Purpose unresolved */


undefined4 resident_ai_follow_track_80051010(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int *piVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  
  iVar9 = iGp0000034c + param_1 * 0xb8;
  iVar8 = *(int *)(param_1 * 4 + iGp000002e8);
  if (*(short *)(iGp000002ec + 0x38c) == 3) {
    *(byte *)(iVar8 + 5) = *(byte *)(iVar8 + 5) | 8;
  }
  iVar2 = *(int *)(iVar9 + 0x38);
  iVar4 = iVar2;
  if (iVar2 < 0) {
    iVar4 = iVar2 + 7;
  }
  iVar2 = iVar2 + (iVar4 >> 3) * -8;
  iVar4 = (iVar4 >> 3) * 0x14;
  piVar7 = (int *)(*(int *)(&DAT_800c6e90 +
                           (uint)*(byte *)(*(int *)(param_1 * 0x40 + iGp00000384 + 0x30) + 2) * 4) +
                  iVar4);
  piVar6 = (int *)(*(int *)(&DAT_800c6e90 +
                           (uint)*(byte *)(*(int *)(param_1 * 0x40 + iGp00000384 + 0x30) + 2) * 4) +
                  iVar4 + 0x14);
  if (*piVar6 == -1) {
    *(undefined *)(iVar9 + 0x1c) = 0xff;
    uVar1 = 0;
  }
  else {
    iVar4 = (*piVar6 - *piVar7) * iVar2;
    if (iVar4 < 0) {
      iVar4 = iVar4 + 7;
    }
    *(int *)(iVar8 + 0x38) = ((iVar4 >> 3) + *piVar7) - *(int *)(iVar8 + 8);
    iVar4 = (piVar6[1] - piVar7[1]) * iVar2;
    if (iVar4 < 0) {
      iVar4 = iVar4 + 7;
    }
    *(int *)(iVar8 + 0x3c) = ((iVar4 >> 3) + piVar7[1]) - *(int *)(iVar8 + 0xc);
    iVar4 = (piVar6[2] - piVar7[2]) * iVar2;
    if (iVar4 < 0) {
      iVar4 = iVar4 + 7;
    }
    *(int *)(iVar8 + 0x40) = ((iVar4 >> 3) + piVar7[2]) - *(int *)(iVar8 + 0x10);
    iVar4 = (int)*(short *)(piVar6 + 3) - (int)*(short *)(piVar7 + 3);
    uVar5 = (int)*(short *)((int)piVar6 + 0xe) - (int)*(short *)((int)piVar7 + 0xe);
    iVar3 = (int)*(short *)(piVar6 + 4) - (int)*(short *)(piVar7 + 4);
    if ((uVar5 & 0x3fff) - 0x1c01 < 0x7ff) {
      if ((int)uVar5 < 1) {
        uVar5 = uVar5 + 0x2000;
      }
      else {
        uVar5 = uVar5 - 0x2000;
      }
      iVar4 = (0x2000 - *(short *)(piVar7 + 3)) - (int)*(short *)(piVar6 + 3);
      iVar3 = (int)*(short *)(piVar6 + 4) + (int)*(short *)(piVar7 + 4) + -0x2000;
    }
    if (0x1fff < iVar4) {
      iVar4 = iVar4 + -0x4000;
    }
    if (iVar4 < -0x2000) {
      iVar4 = iVar4 + 0x4000;
    }
    if (0x1fff < (int)uVar5) {
      uVar5 = uVar5 - 0x4000;
    }
    if ((int)uVar5 < -0x2000) {
      uVar5 = uVar5 + 0x4000;
    }
    if (0x1fff < iVar3) {
      iVar3 = iVar3 + -0x4000;
    }
    iVar4 = iVar4 * iVar2;
    if (iVar3 < -0x2000) {
      iVar3 = iVar3 + 0x4000;
    }
    iVar10 = uVar5 * iVar2;
    if (iVar4 < 0) {
      iVar4 = iVar4 + 7;
    }
    *(short *)(iVar8 + 0x18) = *(short *)(piVar7 + 3) + (short)(iVar4 >> 3);
    if (iVar10 < 0) {
      iVar10 = iVar10 + 7;
    }
    iVar3 = iVar3 * iVar2;
    *(short *)(iVar8 + 0x1a) = *(short *)((int)piVar7 + 0xe) + (short)(iVar10 >> 3);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 7;
    }
    uVar1 = 1;
    *(short *)(iVar8 + 0x1c) = *(short *)(piVar7 + 4) + (short)(iVar3 >> 3);
    *(undefined *)(iVar9 + 0x3d) = 0xd;
    *(undefined *)(iVar9 + 99) = 8;
    *(undefined *)(iVar9 + 0x61) = 9;
    *(int *)(iVar9 + 0x38) = *(int *)(iVar9 + 0x38) + 1;
  }
  return uVar1;
}



/* 80051050 */
/* unresolved. Purpose unresolved */


undefined4 resident_entry_80051050(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int *piVar6;
  int *piVar7;
  int in_t2;
  int in_t4;
  int iVar8;
  
  *(byte *)(in_t2 + 5) = *(byte *)(in_t2 + 5) | 8;
  iVar2 = *(int *)(in_t4 + 0x38);
  iVar4 = iVar2;
  if (iVar2 < 0) {
    iVar4 = iVar2 + 7;
  }
  iVar2 = iVar2 + (iVar4 >> 3) * -8;
  iVar4 = (iVar4 >> 3) * 0x14;
  piVar7 = (int *)(*(int *)(&DAT_800c6e90 +
                           (uint)*(byte *)(*(int *)(param_2 * 0x40 + iGp00000384 + 0x30) + 2) * 4) +
                  iVar4);
  piVar6 = (int *)(*(int *)(&DAT_800c6e90 +
                           (uint)*(byte *)(*(int *)(param_2 * 0x40 + iGp00000384 + 0x30) + 2) * 4) +
                  iVar4 + 0x14);
  if (*piVar6 == -1) {
    *(undefined *)(in_t4 + 0x1c) = 0xff;
    uVar1 = 0;
  }
  else {
    iVar4 = (*piVar6 - *piVar7) * iVar2;
    if (iVar4 < 0) {
      iVar4 = iVar4 + 7;
    }
    *(int *)(in_t2 + 0x38) = ((iVar4 >> 3) + *piVar7) - *(int *)(in_t2 + 8);
    iVar4 = (piVar6[1] - piVar7[1]) * iVar2;
    if (iVar4 < 0) {
      iVar4 = iVar4 + 7;
    }
    *(int *)(in_t2 + 0x3c) = ((iVar4 >> 3) + piVar7[1]) - *(int *)(in_t2 + 0xc);
    iVar4 = (piVar6[2] - piVar7[2]) * iVar2;
    if (iVar4 < 0) {
      iVar4 = iVar4 + 7;
    }
    *(int *)(in_t2 + 0x40) = ((iVar4 >> 3) + piVar7[2]) - *(int *)(in_t2 + 0x10);
    iVar4 = (int)*(short *)(piVar6 + 3) - (int)*(short *)(piVar7 + 3);
    uVar5 = (int)*(short *)((int)piVar6 + 0xe) - (int)*(short *)((int)piVar7 + 0xe);
    iVar3 = (int)*(short *)(piVar6 + 4) - (int)*(short *)(piVar7 + 4);
    if ((uVar5 & 0x3fff) - 0x1c01 < 0x7ff) {
      if ((int)uVar5 < 1) {
        uVar5 = uVar5 + 0x2000;
      }
      else {
        uVar5 = uVar5 - 0x2000;
      }
      iVar4 = (0x2000 - *(short *)(piVar7 + 3)) - (int)*(short *)(piVar6 + 3);
      iVar3 = (int)*(short *)(piVar6 + 4) + (int)*(short *)(piVar7 + 4) + -0x2000;
    }
    if (0x1fff < iVar4) {
      iVar4 = iVar4 + -0x4000;
    }
    if (iVar4 < -0x2000) {
      iVar4 = iVar4 + 0x4000;
    }
    if (0x1fff < (int)uVar5) {
      uVar5 = uVar5 - 0x4000;
    }
    if ((int)uVar5 < -0x2000) {
      uVar5 = uVar5 + 0x4000;
    }
    if (0x1fff < iVar3) {
      iVar3 = iVar3 + -0x4000;
    }
    iVar4 = iVar4 * iVar2;
    if (iVar3 < -0x2000) {
      iVar3 = iVar3 + 0x4000;
    }
    iVar8 = uVar5 * iVar2;
    if (iVar4 < 0) {
      iVar4 = iVar4 + 7;
    }
    *(short *)(in_t2 + 0x18) = *(short *)(piVar7 + 3) + (short)(iVar4 >> 3);
    if (iVar8 < 0) {
      iVar8 = iVar8 + 7;
    }
    iVar3 = iVar3 * iVar2;
    *(short *)(in_t2 + 0x1a) = *(short *)((int)piVar7 + 0xe) + (short)(iVar8 >> 3);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 7;
    }
    uVar1 = 1;
    *(short *)(in_t2 + 0x1c) = *(short *)(piVar7 + 4) + (short)(iVar3 >> 3);
    *(undefined *)(in_t4 + 0x3d) = 0xd;
    *(undefined *)(in_t4 + 99) = 8;
    *(undefined *)(in_t4 + 0x61) = 9;
    *(int *)(in_t4 + 0x38) = *(int *)(in_t4 + 0x38) + 1;
  }
  return uVar1;
}



/* 80051304 */
/* upstream candidate. Purpose unresolved */


void resident_ai_special_80051304(int param_1)

{
  undefined uVar1;
  undefined uVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = iGp0000034c + param_1 * 0xb8;
  iVar3 = **(int **)(param_1 * 0x40 + iGp00000384 + 0x14);
  if (iVar3 == 7) {
    *(undefined *)(iVar4 + 0x3d) = 0xe;
    return;
  }
  if (iVar3 != 8) {
    if (iVar3 == 6) {
      if (*(short *)(iGp000002ec + 0x38c) == 0x1c) {
        uVar2 = *(undefined *)(iVar4 + 0x1f);
        uVar1 = 0x10;
      }
      else {
        uVar1 = 0x11;
        if (*(short *)(iGp000002ec + 0x38c) != 0x24) {
          return;
        }
        uVar2 = *(undefined *)(iVar4 + 0x1f);
      }
    }
    else {
      if ((*(short *)(iGp000002ec + 0x38c) != 6) && (*(short *)(iGp000002ec + 0x38c) != 0x37)) {
        return;
      }
      uVar2 = *(undefined *)(iVar4 + 0x1f);
      uVar1 = 0x12;
    }
    *(undefined *)(iVar4 + 0x3d) = uVar1;
    *(undefined *)(iVar4 + 0x3f) = uVar2;
    return;
  }
  *(undefined *)(iVar4 + 0x3d) = 0xf;
  return;
}



/* 800513d8 */
/* upstream candidate. Purpose unresolved */


undefined4 resident_ai_wait_end_800513d8(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = iGp0000034c + param_1 * 0xb8;
  uVar1 = 0xff;
  if (*(char *)(iVar2 + 0x3d) == -1) {
    *(undefined *)(iVar2 + 0x1c) = 0xff;
    uVar1 = 0;
  }
  return uVar1;
}



/* 80051414 */
/* upstream candidate. loop */


void resident_ground_units_update_80051414(void)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    if ((~**(uint **)(iVar1 * 4 + iGp000002d8) & 0xc000) == 0) {
      resident_ground_unit_update_80051a54(iVar1);
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x20);
  if (*(short *)(iGp000002ec + 0x38c) != 0x29) {
    resident_lock_warning_80051840();
  }
  return;
}



/* 80051498 */
/* upstream candidate. loop */


void resident_ground_flag_idle_80051498(void)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  uint **ppuVar5;
  int iVar6;
  
  iVar6 = 0;
  iVar4 = 0x80;
  ppuVar5 = ppuGp000002d8;
  do {
    puVar3 = *ppuVar5;
    uVar2 = *puVar3 & 0xffff7fff;
    *puVar3 = uVar2;
    if ((~uVar2 & 0x4000) == 0) {
      uVar1 = *(uint *)(&DAT_800c6fd0 + iVar4);
      if ((uVar1 & 1) == 0) {
        if ((uVar1 & 2) != 0) goto LAB_8005155c;
      }
      else if (((uVar1 & 0x10) == 0) && ((**(uint **)(&DAT_800c6ed0 + iVar4) & 0x80) == 0)) {
        if (*(short *)(*(int *)(iVar4 + iGp000002e8) + 0x4e) < 1) {
          *puVar3 = uVar2 | 0x8000;
        }
      }
      else {
LAB_8005155c:
        *puVar3 = uVar2 | 0x8000;
      }
    }
    iVar4 = iVar4 + 4;
    iVar6 = iVar6 + 1;
    ppuVar5 = ppuVar5 + 1;
    if (0x1f < iVar6) {
      return;
    }
  } while( true );
}



/* 8005157c */
/* upstream candidate. loop */


void resident_ground_move_8005157c(void)

{
  short sVar1;
  uint *puVar2;
  uint **ppuVar3;
  int iVar4;
  int iVar5;
  
  iVar5 = 0;
  iVar4 = 0x80;
  ppuVar3 = ppuGp000002d8;
  do {
    puVar2 = *ppuVar3;
    if (((~*puVar2 & 0xc000) == 0) && ((*(uint *)(&DAT_800c6fd0 + iVar4) & 0x400000) == 0)) {
      if ((puVar2[0x15] & 0x80000000) != 0) {
        puVar2[2] = puVar2[2] + puVar2[0xe];
        puVar2[3] = puVar2[3] + puVar2[0xf];
        puVar2[4] = puVar2[4] + puVar2[0x10];
      }
      puVar2[0x15] = puVar2[0x15] & 0xff000000;
    }
    iVar4 = iVar4 + 4;
    iVar5 = iVar5 + 1;
    ppuVar3 = ppuVar3 + 1;
  } while (iVar5 < 0x20);
  sVar1 = *(short *)(iGp000002ec + 0x38c);
  if (sVar1 == 8) {
    iVar4 = 0;
    iVar5 = 0x80;
    do {
      puVar2 = ppuGp000002d8[iVar4];
      if (((((~*puVar2 & 0x4000) == 0) && ((~*(uint *)(&DAT_800c6fd0 + iVar5) & 1) == 0)) &&
          (*(int *)(*(int *)(&DAT_800c6ed0 + iVar5) + 4) < 0x3001)) &&
         (*(short *)(puVar2 + 0x12) == 0x41)) {
        resident_scenery_effect_timed_80083ca4(puVar2 + 2,*(int *)(iGp000002ec + 0x28) + iVar4 * 8,0);
      }
      iVar4 = iVar4 + 1;
      iVar5 = iVar5 + 4;
    } while (iVar4 < 0x20);
  }
  iVar4 = 0;
  if (sVar1 == 0x30) {
    iVar5 = 0x80;
    do {
      puVar2 = ppuGp000002d8[iVar4];
      if ((((~*puVar2 & 0x4000) == 0) && ((~*(uint *)(&DAT_800c6fd0 + iVar5) & 1) == 0)) &&
         ((*(int *)(*(int *)(&DAT_800c6ed0 + iVar5) + 4) < 0x3001 &&
          (*(short *)(puVar2 + 0x12) == 0x3e)))) {
        resident_scenery_effect_timed_80083ca4(puVar2 + 2,*(int *)(iGp000002ec + 0x28) + iVar4 * 8,1);
      }
      iVar4 = iVar4 + 1;
      iVar5 = iVar5 + 4;
    } while (iVar4 < 0x20);
  }
  return;
}



/* 800517f4 */
/* upstream candidate. Purpose unresolved */


void resident_sim_step4_800517f4(void)

{
  resident_ground_flag_idle_80051498();
  resident_ground_units_update_80051414();
  resident_ground_move_8005157c();
  return;
}



/* 80051824 */
/* upstream candidate. Purpose unresolved */


void resident_lock_reset_80051824(void)

{
  uGp0000047c = 0xff;
  uGp0000047d = 0xff;
  uGp00000480 = 0x100000;
  return;
}



/* 80051840 */
/* upstream candidate. loop */


void resident_lock_warning_80051840(void)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  uint **ppuVar4;
  int iVar5;
  
  if ((cGp0000047c != -1) && ((~*(uint *)(iGp000002e0 + 4) & 4) != 0)) {
    resident_voice_release_8002dda8(cGp0000047c);
    cGp0000047c = -1;
  }
  iVar3 = 0;
  iVar5 = 0x80;
  bGp0000047d = 0xff;
  iGp00000480 = 0x100000;
  ppuVar4 = ppuGp000002d8;
  do {
    if (((~**ppuVar4 & 0xc000) == 0) &&
       ((uVar1 = *(ushort *)(*ppuVar4 + 0x12), uVar1 - 0x23 < 2 || (uVar1 == 0x2b)))) {
      iVar2 = *(int *)(&DAT_800c6ed0 + iVar5);
      if ((iVar2 != 0) && (*(int *)(iVar2 + 4) < iGp00000480)) {
        iGp00000480 = *(int *)(iVar2 + 4);
        bGp0000047d = (char)iVar3 + 0x20;
      }
    }
    iVar5 = iVar5 + 4;
    iVar3 = iVar3 + 1;
    ppuVar4 = ppuVar4 + 1;
  } while (iVar3 < 0x20);
  if ((cGp0000047c == -1) || ((bGp0000047d != 0xff && (iGp00000480 < 0x2000)))) {
    if (bGp0000047d != 0xff) {
      if (cGp0000047c == -1) {
        if (iGp00000480 < 0x2000) {
          cGp0000047c = resident_sound_play_free_8002dcb0(0x5c);
        }
        if (cGp0000047c == -1) {
          return;
        }
      }
      resident_sound_listener_8002e6dc(0x800c77e0,*(int *)(iGp000002e0 + 0x28) + 4,
                   *(int *)((uint)bGp0000047d * 4 + iGp000002e8) + 8);
      resident_voice_reset_mix_8002e67c(cGp0000047c);
      resident_sound_attenuate_8002e84c(cGp0000047c,0x800c77e0,2);
      resident_sound_pan_8002e8dc(cGp0000047c,0x800c77e0);
      resident_sound_height_8002ec48(cGp0000047c,0x800c77e0);
    }
  }
  else {
    resident_voice_release_8002dda8(cGp0000047c);
    cGp0000047c = -1;
  }
  return;
}



/* 80051844 */
/* unresolved. loop */


void resident_entry_80051844(void)

{
  ushort uVar1;
  int in_v0;
  int iVar2;
  int iVar3;
  uint **ppuVar4;
  int iVar5;
  
  if ((in_v0 != 0xff) && ((~*(uint *)(iGp000002e0 + 4) & 4) != 0)) {
    resident_voice_release_8002dda8(cGp0000047c);
    cGp0000047c = -1;
  }
  iVar3 = 0;
  iVar5 = 0x80;
  bGp0000047d = 0xff;
  iGp00000480 = 0x100000;
  ppuVar4 = ppuGp000002d8;
  do {
    if (((~**ppuVar4 & 0xc000) == 0) &&
       ((uVar1 = *(ushort *)(*ppuVar4 + 0x12), uVar1 - 0x23 < 2 || (uVar1 == 0x2b)))) {
      iVar2 = *(int *)(&DAT_800c6ed0 + iVar5);
      if ((iVar2 != 0) && (*(int *)(iVar2 + 4) < iGp00000480)) {
        iGp00000480 = *(int *)(iVar2 + 4);
        bGp0000047d = (char)iVar3 + 0x20;
      }
    }
    iVar5 = iVar5 + 4;
    iVar3 = iVar3 + 1;
    ppuVar4 = ppuVar4 + 1;
  } while (iVar3 < 0x20);
  if ((cGp0000047c == -1) || ((bGp0000047d != 0xff && (iGp00000480 < 0x2000)))) {
    if (bGp0000047d != 0xff) {
      if (cGp0000047c == -1) {
        if (iGp00000480 < 0x2000) {
          cGp0000047c = resident_sound_play_free_8002dcb0(0x5c);
        }
        if (cGp0000047c == -1) {
          return;
        }
      }
      resident_sound_listener_8002e6dc(0x800c77e0,*(int *)(iGp000002e0 + 0x28) + 4,
                   *(int *)((uint)bGp0000047d * 4 + iGp000002e8) + 8);
      resident_voice_reset_mix_8002e67c(cGp0000047c);
      resident_sound_attenuate_8002e84c(cGp0000047c,0x800c77e0,2);
      resident_sound_pan_8002e8dc(cGp0000047c,0x800c77e0);
      resident_sound_height_8002ec48(cGp0000047c,0x800c77e0);
    }
  }
  else {
    resident_voice_release_8002dda8(cGp0000047c);
    cGp0000047c = -1;
  }
  return;
}



/* 80051a54 */
/* upstream candidate. Purpose unresolved */


int resident_ground_unit_update_80051a54(int param_1)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  
  iVar3 = iGp00000388 + param_1 * 0x28;
  puVar2 = (uint *)(&DAT_800c6fd0 + (param_1 + 0x20) * 4);
  iVar1 = *(int *)(iVar3 + 0x18);
  if ((*puVar2 & 0x20000) != 0) {
    resident_ground_animate_80051ba0();
  }
  if ((~*puVar2 & 1) == 0) {
    if (((iVar1 != 0) && (*(char *)(iVar1 + 1) == '\x01')) && (*(char *)(iVar1 + 3) != '\0')) {
      *puVar2 = *puVar2 | 0x20000;
    }
    resident_ground_check_destroyed_800520c8(param_1);
    iVar1 = 0;
    if ((~*(uint *)(&DAT_800c6fd0 + (param_1 + 0x20) * 4) & 1) == 0) {
      resident_ground_route_800522b0(param_1);
      iVar1 = 4;
      if ((*(int *)(iGp000002e0 + 4) == 4) && (iVar1 = *(int *)(iVar3 + 0x10), iVar1 != 0)) {
        iVar1 = resident_ground_weapons_80052fa8(param_1);
      }
    }
  }
  else {
    resident_ground_check_sink_80052060(param_1);
    iVar1 = 0;
  }
  return iVar1;
}



/* 80051ba0 */
/* upstream candidate. invokes trap */


int resident_ground_animate_80051ba0(int param_1)

{
  short sVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar7 = *(int *)(iGp00000388 + param_1 * 0x28 + 0x18);
  iVar6 = *(int *)(param_1 * 4 + iGp000002d8);
  iVar8 = param_1 + 0x20;
  if ((iVar7 != 0) || (iVar3 = 0, cRam00000002 != '\0')) {
    *(byte *)(iVar6 + 5) = *(byte *)(iVar6 + 5) | 4;
    iVar3 = (int)*(short *)(iVar7 + *(char *)(iVar6 + 0x59) * 2 + 4);
    iVar4 = *(int *)(iVar6 + 0x60) << 0xc;
    if (iVar3 == 0) {
      trap(0x1c00);
    }
    if ((iVar3 == -1) && (iVar4 == -0x80000000)) {
      trap(0x1800);
    }
    iVar5 = *(int *)(iVar6 + 0x60) + *(int *)(iVar6 + 0x68);
    *(int *)(iVar6 + 0x60) = iVar5;
    *(short *)(iVar6 + 6) = (short)(iVar4 / iVar3) + *(char *)(iVar6 + 0x59) * 0x1000;
    iVar3 = (int)*(short *)(iVar7 + *(char *)(iVar6 + 0x59) * 2 + 4);
    if (iVar3 < iVar5) {
      *(int *)(iVar6 + 0x60) = iVar5 - iVar3;
      *(char *)(iVar6 + 0x59) = *(char *)(iVar6 + 0x59) + '\x01';
    }
    else {
      cVar2 = *(char *)(iVar6 + 0x59) + -1;
      if (iVar5 < 0) {
        *(char *)(iVar6 + 0x59) = cVar2;
        if (-1 < cVar2) {
          *(int *)(iVar6 + 0x60) = (int)*(short *)(iVar7 + cVar2 * 2 + 4);
        }
      }
    }
    if ((int)*(char *)(iVar6 + 0x59) == *(byte *)(iVar7 + 3) - 1) {
      cVar2 = *(char *)(iVar7 + 2);
      if (cVar2 == '\x01') {
        *(uint *)(&DAT_800c6fd0 + iVar8 * 4) = *(uint *)(&DAT_800c6fd0 + iVar8 * 4) & 0xfffdffff;
      }
      else if (cVar2 == '\x02') {
        *(uint *)(&DAT_800c6fd0 + iVar8 * 4) = *(uint *)(&DAT_800c6fd0 + iVar8 * 4) & 0xfffdffff;
        resident_ground_set_wreck_80051f88(param_1);
      }
      else {
        iVar3 = *(byte *)(iVar7 + 3) - 2;
        if (cVar2 == '\x03') {
          *(undefined *)(iVar6 + 0x59) = 0;
          *(undefined4 *)(iVar6 + 0x60) = 0;
        }
        else {
          *(char *)(iVar6 + 0x59) = (char)iVar3;
          sVar1 = *(short *)(iVar7 + (iVar3 * 0x1000000 >> 0x17) + 4);
          *(undefined4 *)(iVar6 + 0x68) = 0xffffffff;
          *(int *)(iVar6 + 0x60) = (int)sVar1;
        }
      }
    }
    iVar3 = (int)*(char *)(iVar6 + 0x59);
    if (iVar3 < 0) {
      cVar2 = *(char *)(iVar7 + 2);
      if (cVar2 == '\x04') {
        *(uint *)(&DAT_800c6fd0 + iVar8 * 4) = *(uint *)(&DAT_800c6fd0 + iVar8 * 4) & 0xfffdffff;
        cVar2 = *(char *)(iVar7 + 2);
      }
      iVar3 = 1;
      if (cVar2 == '\x05') {
        *(uint *)(&DAT_800c6fd0 + iVar8 * 4) = *(uint *)(&DAT_800c6fd0 + iVar8 * 4) & 0xfffdffff;
        iVar3 = resident_ground_set_wreck_80051f88(param_1);
      }
      else {
        *(undefined *)(iVar6 + 0x59) = 0;
        *(undefined4 *)(iVar6 + 0x60) = 0;
        *(undefined4 *)(iVar6 + 0x68) = 1;
      }
    }
  }
  return iVar3;
}



/* 80051e34 */
/* upstream candidate. Purpose unresolved */


undefined4 resident_ground_destroyed_80051e34(int param_1)

{
  undefined4 uVar1;
  uint *puVar2;
  int iVar3;
  
  puVar2 = *(uint **)(param_1 * 4 + iGp000002d8);
  *(uint *)(&DAT_800c6fd0 + (param_1 + 0x20) * 4) =
       *(uint *)(&DAT_800c6fd0 + (param_1 + 0x20) * 4) & 0xfffdffff;
  *(undefined2 *)((int)puVar2 + 6) = 0;
  *(byte *)((int)puVar2 + 5) = *(byte *)((int)puVar2 + 5) & 0xfb;
  puVar2[0x15] = puVar2[0x15] & 0x7fffffff;
  iVar3 = *(int *)(param_1 * 0x28 + iGp00000388 + 0x18);
  if (iVar3 == 0) {
    uVar1 = 0;
  }
  else {
    if (*(char *)(iVar3 + 0xe) == -2) {
      resident_ground_set_wreck_80051f88(param_1);
    }
    else if (*(char *)(iVar3 + 0xe) != -1) {
      *puVar2 = *puVar2 | 0x10000;
      *(undefined *)(puVar2 + 1) = *(undefined *)(iVar3 + 0xe);
    }
    if (*(char *)(iVar3 + 0xf) != -1) {
      resident_terrain_patch_80048ad4(*(char *)(iVar3 + 0xf));
    }
    if ((*(char *)(iVar3 + 1) == '\x03') && (*(char *)(iVar3 + 3) != '\0')) {
      *(uint *)(&DAT_800c6fd0 + (param_1 + 0x20) * 4) =
           *(uint *)(&DAT_800c6fd0 + (param_1 + 0x20) * 4) | 0x20000;
    }
    uVar1 = resident_ground_destroy_effect_80052000(param_1);
  }
  return uVar1;
}



/* 80051f88 */
/* upstream candidate. Purpose unresolved */


void resident_ground_set_wreck_80051f88(int param_1)

{
  uint *puVar1;
  
  puVar1 = *(uint **)(param_1 * 4 + iGp000002d8);
  *puVar1 = *puVar1 & 0xfffe7bff;
  *(uint *)(&DAT_800c6fd0 + (param_1 + 0x20) * 4) =
       *(uint *)(&DAT_800c6fd0 + (param_1 + 0x20) * 4) & 0xff000000 | 4;
  *(undefined *)(param_1 + -0x7ff38f10) = 0x96;
  return;
}



/* 80052000 */
/* upstream candidate. Purpose unresolved */


undefined4 resident_ground_destroy_effect_80052000(int param_1)

{
  undefined4 uVar1;
  byte *pbVar2;
  uint uVar3;
  
  pbVar2 = *(byte **)(param_1 * 0x28 + iGp00000388 + 0x18);
  uVar1 = 0;
  if (pbVar2 != (byte *)0x0) {
    uVar3 = (uint)*pbVar2;
    if (uVar3 != 0) {
      uVar1 = resident_destroy_effect_recorded_8008130c(*(int *)(param_1 * 4 + iGp000002d8) + 8,(uVar3 & 0x7f) - 1);
    }
  }
  return uVar1;
}



/* 80052060 */
/* upstream candidate. Purpose unresolved */


void resident_ground_check_sink_80052060(int param_1)

{
  if ((**(char **)(iGp00000388 + param_1 * 0x28 + 0x14) == '\x06') &&
     (*(char *)(*(int *)(param_1 * 4 + iGp000002d8) + 0x58) == '\0')) {
    resident_ground_set_wreck_80051f88(param_1);
  }
  return;
}



/* 800520c8 */
/* upstream candidate. Purpose unresolved */


int resident_ground_check_destroyed_800520c8(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  uint *puVar3;
  uint *puVar4;
  int iVar5;
  
  iVar5 = param_1 + 0x20;
  puVar3 = (uint *)(&DAT_800c6fd0 + iVar5 * 4);
  puVar4 = *(uint **)(param_1 * 4 + iGp000002d8);
  iVar1 = 0;
  if (((~*puVar3 & 1) == 0) && (iVar1 = (int)*(short *)((int)puVar4 + 0x4e), iVar1 < 1)) {
    *puVar4 = *puVar4 & 0xfffffdff;
    if ((*puVar3 & 0x100) != 0) {
      *(char *)(iGp00000340 + 0x20) = *(char *)(iGp00000340 + 0x20) + '\x01';
    }
    if ((*puVar3 & 0x200) != 0) {
      *(char *)(iGp00000340 + 0x21) = *(char *)(iGp00000340 + 0x21) + '\x01';
    }
    if ((((*puVar3 & 0x800) != 0) && ((puVar4[0x14] & 0x3f) == 0)) && ((~*puVar4 & 0x40) != 0)) {
      if ((*(byte *)(iGp000002ec + 0x39d) & 1) != 0) {
        resident_kill_camera_800797fc();
      }
      if (((*(short *)(iGp000002ec + 0x38c) == 0x16) &&
          (uVar2 = 0x2e, *(short *)(puVar4 + 0x12) == 0x46)) || (uVar2 = 7, (*puVar4 & 0x80) != 0))
      {
        resident_message_show_8004ceb0(uVar2);
      }
    }
    resident_mission_log_kill_80048758(iVar5);
    *(uint *)(&DAT_800c6fd0 + iVar5 * 4) = *(uint *)(&DAT_800c6fd0 + iVar5 * 4) & 0xff000000 | 2;
    resident_ground_destroyed_80051e34(param_1);
    iVar1 = param_1 * 0x28 + iGp00000388;
    if (*(int *)(iVar1 + 0x1c) != 0) {
      iVar1 = resident_script_dispatch_80054ebc();
    }
  }
  return iVar1;
}



/* 800522b0 */
/* upstream candidate. switch dispatch / loop */


undefined * resident_ground_route_800522b0(uint param_1)

{
  char cVar1;
  short sVar2;
  undefined *puVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  short *psVar7;
  byte *pbVar8;
  int iVar9;
  uint *puVar10;
  int iVar11;
  int iVar12;
  uint local_a0;
  uint local_9c;
  uint local_98;
  uint local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  int local_80;
  int local_7c;
  int local_78;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  int local_60;
  int local_5c;
  int local_58;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  int local_40;
  int local_3c;
  int local_38;
  
  puVar10 = *(uint **)(param_1 * 4 + iGp000002d8);
  pbVar8 = *(byte **)(iGp00000388 + param_1 * 0x28 + 0x14);
  if ((*(uint *)(&DAT_800c6fd0 + (param_1 + 0x20) * 4) & 0x400000) != 0) {
    return (undefined *)0x0;
  }
  if (9 < *pbVar8) {
    return (undefined *)0x0;
  }
  puVar3 = (&switchD_80052348::switchdataD_800241d4)[*pbVar8];
  switch((uint)puVar3 & 0xfffffffe) {
  case 0x80052350:
    puVar10[0xe] = 0;
    puVar10[0xf] = 0;
    puVar10[0x10] = 0;
    break;
  case 0x80052360:
    sVar2 = (&DAT_800104ac)[*(ushort *)(pbVar8 + 2) & 0x3fff];
    iVar12 = *(int *)(pbVar8 + 8);
    puVar10[0xf] = 0;
    puVar10[0xe] = iVar12 * sVar2 >> 0xe;
    local_58 = (int)(short)(&DAT_800104ac)[(*(ushort *)(pbVar8 + 2) & 0x3fff) + 0x1000] *
               *(int *)(pbVar8 + 8);
    goto LAB_800527b4;
  case 0x800523c0:
    puVar10[0xe] = 0;
    puVar3 = *(undefined **)(pbVar8 + 4);
    puVar10[0x10] = 0;
    puVar10[0xf] = (uint)puVar3;
    break;
  case 0x800523d4:
    if ((*(char *)(puVar10 + 0x16) == '\0') || (*(char *)(puVar10 + 0x16) == '\x03')) {
      uVar4 = puVar10[0xf] - 0x100;
    }
    else {
      uVar4 = puVar10[0xf] + 0x100;
    }
    puVar10[0xf] = uVar4;
    puVar3 = (undefined *)(puVar10[0x17] + 1);
    puVar10[0x17] = (uint)puVar3;
    if (puVar3 == (undefined *)0x40) {
      cVar1 = *(char *)(puVar10 + 0x16);
      *(char *)(puVar10 + 0x16) = cVar1 + '\x01';
      puVar3 = (undefined *)(int)(char)(cVar1 + '\x01');
      if (puVar3 == (undefined *)0x4) {
        *(undefined *)(puVar10 + 0x16) = 0;
      }
      puVar10[0x17] = 0;
    }
    puVar10[0xe] = 0;
    puVar10[0x10] = 0;
    break;
  case 0x80052454:
    cVar1 = *(char *)(puVar10 + 0x16);
    if (cVar1 == '\0') {
      local_a0 = puVar10[2];
      local_9c = puVar10[3];
      local_98 = puVar10[4];
      local_94 = puVar10[5];
      local_90 = *(undefined4 *)(pbVar8 + 0xc);
      local_8c = *(undefined4 *)(pbVar8 + 0x10);
      local_88 = *(undefined4 *)(pbVar8 + 0x14);
    }
    else if (cVar1 == '\x01') {
      local_a0 = puVar10[2];
      local_9c = puVar10[3];
      local_98 = puVar10[4];
      local_94 = puVar10[5];
      local_90 = *(undefined4 *)(pbVar8 + 0x18);
      local_8c = *(undefined4 *)(pbVar8 + 0x1c);
      local_88 = *(undefined4 *)(pbVar8 + 0x20);
    }
    else {
      if ((cVar1 == '\x02') || (*(short *)(iGp000002ec + 0x38c) != 0x2b)) {
        local_a0 = puVar10[2];
        local_9c = puVar10[3];
        local_98 = puVar10[4];
        local_94 = puVar10[5];
      }
      else {
        local_a0 = *(uint *)(pbVar8 + 0x18);
        local_9c = *(uint *)(pbVar8 + 0x1c);
        local_98 = *(uint *)(pbVar8 + 0x20);
      }
      local_90 = *(undefined4 *)(pbVar8 + 0x24);
      local_8c = *(undefined4 *)(pbVar8 + 0x28);
      local_88 = *(undefined4 *)(pbVar8 + 0x2c);
    }
    iVar12 = resident_dir_normalize_80052d70(&local_a0,&local_90,&local_80);
    if ((*(char *)(puVar10 + 0x16) < '\x03') && (iVar12 < *(int *)(pbVar8 + 8))) {
      *(char *)(puVar10 + 0x16) = *(char *)(puVar10 + 0x16) + '\x01';
    }
    if (((*(short *)(iGp000002ec + 0x38c) == 0x2b) && (*(char *)(puVar10 + 0x16) == '\x03')) &&
       (iVar12 == 0)) {
      if (((*puVar10 & 0x40) == 0) || ((~uGp00000490 & 0x40) == 0)) {
        if (((*puVar10 & 0x80) != 0) && ((~uGp00000490 & 0x80) != 0)) {
          resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + 0x14c));
          uGp00000490 = uGp00000490 | 0x80;
        }
      }
      else {
        resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + 0x148));
        uGp00000490 = uGp00000490 | 0x40;
      }
    }
    puVar10[0xe] = *(int *)(pbVar8 + 8) * local_80 >> 0xe;
    puVar10[0xf] = *(int *)(pbVar8 + 8) * local_7c >> 0xe;
    local_58 = *(int *)(pbVar8 + 8) * local_78;
    goto LAB_800527b4;
  case 0x800526cc:
    if (*(char *)(puVar10 + 0x16) == '\0') {
      local_70 = *(undefined4 *)(pbVar8 + 0xc);
      local_6c = *(undefined4 *)(pbVar8 + 0x10);
      local_68 = *(undefined4 *)(pbVar8 + 0x14);
    }
    else if (*(char *)(puVar10 + 0x16) == '\x01') {
      local_70 = *(undefined4 *)(pbVar8 + 0x18);
      local_6c = *(undefined4 *)(pbVar8 + 0x1c);
      local_68 = *(undefined4 *)(pbVar8 + 0x20);
    }
    iVar12 = resident_dir_normalize_80052d70(puVar10 + 2,&local_70,&local_60);
    iVar11 = *(int *)(pbVar8 + 8);
    if (iVar12 < iVar11) {
      if (*(char *)(puVar10 + 0x16) == '\0') {
        *(undefined *)(puVar10 + 0x16) = 1;
      }
      else {
        *(undefined *)(puVar10 + 0x16) = 0;
      }
      iVar11 = *(int *)(pbVar8 + 8);
    }
    puVar10[0xe] = iVar11 * local_60 >> 0xe;
    puVar10[0xf] = *(int *)(pbVar8 + 8) * local_5c >> 0xe;
    local_58 = *(int *)(pbVar8 + 8) * local_58;
LAB_800527b4:
    puVar3 = (undefined *)(local_58 >> 0xe);
    puVar10[0x10] = (uint)puVar3;
    break;
  case 0x800527c4:
    cVar1 = *(char *)(puVar10 + 0x16);
    *(byte *)((int)puVar10 + 5) = *(byte *)((int)puVar10 + 5) | 4;
    if (cVar1 == '\0') {
      puVar10[0xe] = 0;
      uVar4 = *(uint *)(pbVar8 + 4);
      puVar10[0x10] = 0;
      puVar10[0xf] = uVar4;
      if (-0x100001 < (int)(puVar10[3] - *(int *)(pbVar8 + 0x10))) {
        *(undefined2 *)((int)puVar10 + 6) = 0x3000;
      }
      uVar4 = *(uint *)(pbVar8 + 0x10);
      puVar3 = (undefined *)(uint)((int)puVar10[3] < (int)uVar4);
      if (puVar3 != (undefined *)0x0) {
        return puVar3;
      }
      *(undefined2 *)((int)puVar10 + 6) = 0x1000;
      puVar10[3] = uVar4;
      *(undefined *)(puVar10 + 0x16) = 1;
      puVar10[0x18] = 0;
      return (undefined *)0x1;
    }
    if (cVar1 == '\x01') {
      if ((int)puVar10[0x18] < 0x20) {
        *(undefined2 *)((int)puVar10 + 6) = 0x2000;
      }
      else if ((int)puVar10[0x18] < 0x40) {
        *(undefined2 *)((int)puVar10 + 6) = 0x3000;
      }
      else {
        *(undefined *)(puVar10 + 0x16) = 2;
        puVar10[0x1a] = 0x200;
      }
      uVar4 = puVar10[0x18];
      puVar10[0x18] = (uint)(undefined *)(uVar4 + 1);
      return (undefined *)(uVar4 + 1);
    }
    if (cVar1 != '\x02') {
      return (undefined *)0x2;
    }
    if ((int)*(uint *)(pbVar8 + 0x10) < (int)puVar10[3]) {
      puVar10[3] = *(uint *)(pbVar8 + 0x10);
    }
    local_50 = *(undefined4 *)(pbVar8 + 0xc);
    local_4c = *(undefined4 *)(pbVar8 + 0x10);
    local_48 = *(undefined4 *)(pbVar8 + 0x14);
    iVar12 = resident_dir_normalize_80052d70(puVar10 + 2,&local_50,&local_40);
    if (((~*puGp00000340 & 0x40) != 0) && (iVar12 == 0)) {
      resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + 0x148));
      *puGp00000340 = *puGp00000340 | 0x40;
    }
    puVar10[0xe] = *(int *)(pbVar8 + 8) * local_40 >> 0xe;
    puVar10[0xf] = *(int *)(pbVar8 + 8) * local_3c >> 0xe;
    puVar10[0x10] = *(int *)(pbVar8 + 8) * local_38 >> 0xe;
    if (*(short *)((int)puVar10 + 6) == 0x4000) {
      uVar4 = 0xfffffe00;
LAB_800529b4:
      puVar10[0x1a] = uVar4;
    }
    else {
      uVar4 = 0x200;
      if (*(short *)((int)puVar10 + 6) == 0x2000) goto LAB_800529b4;
    }
    puVar3 = (undefined *)((uint)*(ushort *)((int)puVar10 + 6) + (uint)*(ushort *)(puVar10 + 0x1a));
    *(short *)((int)puVar10 + 6) = (short)puVar3;
    break;
  case 0x800529d0:
    iVar11 = *(int *)(*piGp000002e8 + 8) >> 0xc;
    iVar12 = *(int *)(*piGp000002e8 + 0x10) >> 0xc;
    puVar3 = (undefined *)(uint)(iVar11 < -0x4fff);
    if (puVar3 != (undefined *)0x0) {
      return puVar3;
    }
    if (-0x4801 < iVar11) {
      return (undefined *)0x0;
    }
    puVar3 = (undefined *)(uint)(*(int *)(*piGp000002e8 + 0xc) >> 0xc < -0x3ff);
    if (puVar3 != (undefined *)0x0) {
      return puVar3;
    }
    if (-0x1801 < iVar12) {
      return (undefined *)0x0;
    }
    puVar3 = (undefined *)(uint)(iVar12 < -0x57ff);
    if (puVar3 != (undefined *)0x0) {
      return puVar3;
    }
    goto LAB_80052a88;
  case 0x80052a60:
    if (*(int *)(pbVar8 + 0xc) <= (int)(puVar10[4] - *(int *)(*piGp000002e8 + 0x10))) {
      return (undefined *)0x0;
    }
LAB_80052a88:
    puVar3 = (undefined *)(~(uint)*(byte *)((int)puVar10 + 5) & 4);
    if (puVar3 != (undefined *)0x0) {
      puVar3 = (undefined *)(*(uint *)(&DAT_800c6fd0 + (param_1 + 0x20) * 4) | 0x20000);
      *(undefined **)(&DAT_800c6fd0 + (param_1 + 0x20) * 4) = puVar3;
    }
    break;
  case 0x80052ac4:
    iVar12 = *piGp000002e8;
    if (param_1 == 0) {
      iVar11 = 0x7fffffff;
      iVar9 = 0;
      puVar3 = &DAT_800b2078;
      do {
        iVar5 = resident_distance_80083dfc(puVar3,iVar12 + 8);
        if (iVar5 < iVar11) {
          sGp00000494 = (short)iVar9;
          iVar11 = iVar5;
        }
        psVar7 = (short *)(&gp0x00000488 + iVar9 * 2);
        if ((0 < *psVar7) && ((*(uint *)(iGp000002e0 + 0xc) & 1) != 0)) {
          *psVar7 = *psVar7 + -1;
        }
        iVar9 = iVar9 + 1;
        puVar3 = puVar3 + 0x10;
      } while (iVar9 < 3);
      psVar7 = (short *)(&gp0x00000488 + sGp00000494 * 2);
      if ((0 < *psVar7) && (iVar11 < 0x4000)) {
        *psVar7 = *psVar7 + -0x10;
      }
      if (*(short *)(&gp0x00000488 + sGp00000494 * 2) < 0) {
        *(short *)(&gp0x00000488 + sGp00000494 * 2) = 0;
      }
      if (*(int *)(iGp000002e0 + 4) == 4) {
        if (iVar11 < 0x3000) {
          *puGp00000340 = *puGp00000340 | 8;
          uVar6 = resident_fade_overlay_8008fc9c(*(undefined4 *)(iGp000002e0 + 0x10),
                               *(undefined4 *)(iGp000002e0 + 0x14),iGp00000484);
          *(undefined4 *)(iGp000002e0 + 0x14) = uVar6;
          if (iGp00000484 < 0x400) {
            iGp00000484 = iGp00000484 + 0x10;
          }
          if ((*(uint *)(iGp000002e0 + 0xc) & 0x1f) == 0) {
            resident_zone_penalty_80076fa4();
          }
        }
        else {
          iGp00000484 = iGp00000484 + -0x40;
          *puGp00000340 = *puGp00000340 & 0xfffffff7;
          if (iGp00000484 < 0) {
            iGp00000484 = 0;
          }
          if (0 < iGp00000484) {
            uVar6 = resident_fade_overlay_8008fc9c(*(undefined4 *)(iGp000002e0 + 0x10),
                                 *(undefined4 *)(iGp000002e0 + 0x14));
            *(undefined4 *)(iGp000002e0 + 0x14) = uVar6;
          }
        }
      }
    }
    *(byte *)((int)puVar10 + 5) = *(byte *)((int)puVar10 + 5) | 4;
    *(char *)(puVar10 + 1) =
         *(char *)(*(int *)(param_1 * 0x28 + iGp00000388 + 8) + 2) +
         ('\x03' - (char)((short)*(undefined2 *)(&gp0x00000488 + sGp00000494 * 2) >> 0xc)) * '\x02';
    iVar12 = sGp00000494 * 0x10;
    *(ushort *)((int)puVar10 + 6) = *(ushort *)(&gp0x00000488 + sGp00000494 * 2) & 0xfff;
    puVar10[2] = (*(int *)(&DAT_800b2078 + iVar12) + (param_1 & 1) * 0x1000000) - 0x800000;
    puVar10[3] = *(uint *)(&DAT_800b207c + iVar12);
    puVar3 = (undefined *)0x800000;
    puVar10[4] = *(int *)(&DAT_800b2080 + iVar12) + ((int)param_1 >> 1) * -0x1000000 + 0x800000;
  }
  return puVar3;
}



/* 80052d70 */
/* upstream candidate. loop / invokes SquareRoot0, trap */


int resident_dir_normalize_80052d70(int *param_1,int *param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  long lVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int local_20;
  int local_1c;
  int local_18;
  
  uVar6 = 0;
  iVar4 = *param_2 - *param_1;
  local_20 = iVar4;
  if (iVar4 < 0) {
    local_20 = -iVar4;
  }
  iVar5 = param_2[1] - param_1[1];
  local_1c = iVar5;
  if (iVar5 < 0) {
    local_1c = -iVar5;
  }
  iVar1 = param_2[2] - param_1[2];
  local_18 = iVar1;
  if (iVar1 < 0) {
    local_18 = -iVar1;
  }
  if (((local_20 < 0x1000) && (local_1c < 0x1000)) && (iVar2 = 0, local_18 < 0x1000)) {
    *param_3 = 0;
    param_3[1] = 0;
    param_3[2] = 0;
  }
  else {
    for (; ((0x3fff < local_20 || (0x3fff < local_1c)) || (0x3fff < local_18));
        local_18 = local_18 >> 1) {
      uVar6 = uVar6 + 1;
      local_20 = local_20 >> 1;
      local_1c = local_1c >> 1;
    }
    lVar3 = SquareRoot0(local_20 * local_20 + local_1c * local_1c + local_18 * local_18);
    iVar4 = (iVar4 >> (uVar6 & 0x1f)) << 0xe;
    if (lVar3 == 0) {
      trap(0x1c00);
    }
    if ((lVar3 == -1) && (iVar4 == -0x80000000)) {
      trap(0x1800);
    }
    *param_3 = iVar4 / lVar3;
    iVar4 = (iVar5 >> (uVar6 & 0x1f)) << 0xe;
    if (lVar3 == 0) {
      trap(0x1c00);
    }
    if ((lVar3 == -1) && (iVar4 == -0x80000000)) {
      trap(0x1800);
    }
    param_3[1] = iVar4 / lVar3;
    iVar4 = (iVar1 >> (uVar6 & 0x1f)) << 0xe;
    if (lVar3 == 0) {
      trap(0x1c00);
    }
    if ((lVar3 == -1) && (iVar4 == -0x80000000)) {
      trap(0x1800);
    }
    iVar2 = lVar3 << (uVar6 & 0x1f);
    param_3[2] = iVar4 / lVar3;
  }
  return iVar2;
}



/* 80052fa8 */
/* upstream candidate. visible returns 0 */


int resident_ground_weapons_80052fa8(int param_1)

{
  char cVar1;
  undefined uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint *puVar7;
  int iVar8;
  byte *pbVar9;
  
  pbVar9 = *(byte **)(param_1 * 0x28 + iGp00000388 + 0x10);
  puVar7 = *(uint **)(param_1 * 4 + iGp000002d8);
  if (*pbVar9 == 0) {
    return 0;
  }
  if ((*(short *)(iGp000002ec + 0x38c) == 0xc) && (*(short *)(puVar7 + 0x12) == 0x36)) {
    uVar5 = puVar7[2];
    if (uVar5 + 0x1b000000 < 0x2000001) {
      return 0;
    }
    if (uVar5 + 0x14000000 < 0x4000001) {
      return 0;
    }
    if (uVar5 + 0x7000000 < 0x2000001) {
      return 0;
    }
    if (uVar5 - 0x800000 < 0x3000001) {
      return 0;
    }
  }
  iVar8 = param_1 + 0x20;
  if (*(char *)((int)puVar7 + 0x5b) == -1) {
    cVar1 = resident_ground_pick_target_80046124(iVar8);
    *(char *)((int)puVar7 + 0x5b) = cVar1;
    if (cVar1 == -1) {
      if ((*puVar7 & 0x80) != 0) {
        *(undefined *)((int)puVar7 + 0x5b) = 0;
      }
      if (*(char *)((int)puVar7 + 0x5b) == -1) {
        return 0;
      }
    }
  }
  if (*(char *)((int)puVar7 + 0x5b) == '\0') {
    uVar5 = *(uint *)(*(int *)(&DAT_800c6ed0 + iVar8 * 4) + 4);
  }
  else {
    iVar3 = (uint)*(byte *)((int)puVar7 + 0x5b) * 4;
    iVar6 = *(int *)(iVar3 + iGp000002e8);
    if ((~*(uint *)(&DAT_800c6fd0 + iVar3) & 1) != 0) {
      *(undefined *)((int)puVar7 + 0x5b) = 0xff;
    }
    iVar3 = (int)(puVar7[2] - *(int *)(iVar6 + 8)) >> 0xc;
    if (iVar3 < 0) {
      iVar3 = -iVar3;
    }
    iVar4 = (int)(puVar7[3] - *(int *)(iVar6 + 0xc)) >> 0xc;
    if (iVar4 < 0) {
      iVar4 = -iVar4;
    }
    iVar6 = (int)(puVar7[4] - *(int *)(iVar6 + 0x10)) >> 0xc;
    if (iVar6 < 0) {
      iVar6 = -iVar6;
    }
    uVar5 = iVar3 + iVar4 + iVar6;
  }
  if (*(uint *)(pbVar9 + 4) < uVar5) {
    uVar2 = resident_pair_drop_target_800464b0(iVar8);
    *(undefined *)((int)puVar7 + 0x5b) = uVar2;
    return 0;
  }
  if ((*pbVar9 & 0x10) == 0) {
    iVar3 = resident_ground_gun_fire_80053214(param_1);
  }
  else {
    iVar3 = resident_ground_missile_fire_800535d4(param_1);
  }
  if (iVar3 != 0) {
    uVar2 = resident_pair_drop_target_800464b0(iVar8);
    *(undefined *)((int)puVar7 + 0x5b) = uVar2;
    return iVar3;
  }
  return 0;
}



/* 80053214 */
/* upstream candidate. visible returns 1, 0 / invokes rand, trap */


undefined4 resident_ground_gun_fire_80053214(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint *puVar6;
  int iVar7;
  byte *pbVar8;
  int local_28;
  int local_24;
  int local_20;
  
  puVar6 = *(uint **)(param_1 * 4 + iGp000002d8);
  pbVar8 = *(byte **)(param_1 * 0x28 + iGp00000388 + 0x10);
  iVar2 = *(int *)((uint)*(byte *)((int)puVar6 + 0x5b) * 4 + iGp000002e8);
  puVar6[0x1b] = puVar6[2];
  puVar6[0x1c] = puVar6[3];
  puVar6[0x1d] = puVar6[4];
  puVar6[0x1e] = puVar6[5];
  uVar3 = *(uint *)(iVar2 + 0xc);
  uVar4 = *(uint *)(iVar2 + 0x10);
  uVar5 = *(uint *)(iVar2 + 0x14);
  puVar6[0x21] = *(uint *)(iVar2 + 8);
  puVar6[0x22] = uVar3;
  puVar6[0x23] = uVar4;
  puVar6[0x24] = uVar5;
  param_2 = param_2 / 0x90;
  puVar6[0x21] = puVar6[0x21] + *(int *)(iVar2 + 0x38) * param_2;
  puVar6[0x22] = puVar6[0x22] + *(int *)(iVar2 + 0x3c) * param_2;
  iVar2 = *(int *)(iVar2 + 0x40);
  puVar6[0x22] = puVar6[0x22] - (param_2 * param_2 * 0x29d >> 1);
  local_28 = (int)(puVar6[0x21] - puVar6[2]) >> 0xc;
  puVar6[0x23] = puVar6[0x23] + iVar2 * param_2;
  local_24 = (int)(puVar6[0x22] - puVar6[3]) >> 0xc;
  local_20 = (int)(puVar6[0x23] - puVar6[4]) >> 0xc;
  resident_vec_to_angles_80031bb4(&local_28,puVar6 + 0x1f);
  if ((*(int *)(iGp000002ec + 0x394) != 0) || (iVar2 = 600, (*puVar6 & 0x80) == 0)) {
    iVar2 = 0;
    if ((pbVar8[1] != 0) && (iVar2 = 600, pbVar8[1] == 1)) {
      iVar2 = 200;
    }
  }
  iVar7 = iVar2 << 1;
  if (iVar2 != 0) {
    iVar1 = rand();
    if (iVar2 == 0) {
      trap(0x1c00);
    }
    if ((iVar7 == -1) && (iVar1 == -0x80000000)) {
      trap(0x1800);
    }
    *(short *)(puVar6 + 0x1f) = *(short *)(puVar6 + 0x1f) + ((short)(iVar1 % iVar7) - (short)iVar2);
    iVar1 = rand();
    if (iVar2 == 0) {
      trap(0x1c00);
    }
    if ((iVar7 == -1) && (iVar1 == -0x80000000)) {
      trap(0x1800);
    }
    *(short *)((int)puVar6 + 0x7e) =
         *(short *)((int)puVar6 + 0x7e) + ((short)(iVar1 % iVar7) - (short)iVar2);
  }
  iVar2 = (int)*(short *)(puVar6 + 0x1f) - (int)*(short *)(puVar6 + 6);
  if (iVar2 < 0x1001) {
    iVar7 = -0x2000;
    if (iVar2 < -0x1000) goto LAB_80053494;
  }
  else {
    iVar7 = 0x2000;
LAB_80053494:
    iVar2 = iVar7 - iVar2;
  }
  if (iVar2 < *(short *)(pbVar8 + 8)) {
    return 1;
  }
  if (*(short *)(pbVar8 + 10) < iVar2) {
    return 1;
  }
  uVar3 = (int)*(short *)((int)puVar6 + 0x7e) - (int)*(short *)((int)puVar6 + 0x1a) & 0x3fff;
  if ((int)uVar3 < (int)*(short *)(pbVar8 + 0xc)) {
    uVar3 = uVar3 + 0x4000;
  }
  if ((int)*(short *)(pbVar8 + 0xe) < (int)uVar3) {
    return 1;
  }
  if (*(char *)((int)puVar6 + 0x5a) == '\0') {
    iVar2 = (int)*(short *)(pbVar8 + 0x10);
    if (iVar2 == 0) {
      trap(0x1c00);
    }
    if ((iVar2 == -1) && (puVar6[0x19] == 0x80000000)) {
      trap(0x1800);
    }
    if ((int)puVar6[0x19] % iVar2 == 0) {
      resident_bullet_request_8006b034(*puVar6,puVar6 + 0x1b,&DAT_800b20a8,*pbVar8 - 1);
    }
    if ((int)puVar6[0x19] < (int)*(short *)(pbVar8 + 0x12)) goto LAB_800535a8;
    *(undefined *)((int)puVar6 + 0x5a) = 1;
  }
  else {
    if ((int)puVar6[0x19] < (int)*(short *)(pbVar8 + 0x14)) goto LAB_800535a8;
    *(undefined *)((int)puVar6 + 0x5a) = 0;
  }
  puVar6[0x19] = 0;
LAB_800535a8:
  puVar6[0x19] = puVar6[0x19] + 1;
  return 0;
}



/* 800535d4 */
/* upstream candidate. switch dispatch / visible returns 1, 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_ground_missile_fire_800535d4(int param_1)

{
  undefined uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint *puVar7;
  char *pcVar8;
  undefined4 *puVar9;
  uint uVar10;
  int local_28;
  int local_24;
  int local_20;
  
  puVar7 = *(uint **)(param_1 * 4 + iGp000002d8);
  uVar4 = (uint)*(byte *)((int)puVar7 + 0x5b);
  pcVar8 = *(char **)(param_1 * 0x28 + iGp00000388 + 0x10);
  puVar9 = *(undefined4 **)(uVar4 * 4 + iGp000002e8);
  if (uVar4 < 0x20) {
    uVar4 = *_DAT_800bd080 & 1 << (uVar4 & 0x1f);
  }
  else {
    uVar4 = _DAT_800bd080[1] & 1 << (uVar4 - 0x20 & 0x1f);
  }
  if (uVar4 != 0) {
    return 1;
  }
  uVar1 = *(undefined *)((int)puVar7 + 0x5a);
  uVar10 = puVar7[0x19];
  *(undefined *)((int)puVar7 + 0x5a) = 0;
  puVar7[0x19] = 0;
  puVar7[0x1b] = puVar7[2];
  puVar7[0x1c] = puVar7[3];
  puVar7[0x1d] = puVar7[4];
  puVar7[0x1e] = puVar7[5];
  uVar4 = puVar9[3];
  uVar5 = puVar9[4];
  uVar6 = puVar9[5];
  puVar7[0x21] = puVar9[2];
  puVar7[0x22] = uVar4;
  puVar7[0x23] = uVar5;
  puVar7[0x24] = uVar6;
  local_28 = (int)(puVar7[0x21] - puVar7[2]) >> 0xc;
  local_24 = (int)(puVar7[0x22] - puVar7[3]) >> 0xc;
  local_20 = (int)(puVar7[0x23] - puVar7[4]) >> 0xc;
  resident_vec_to_angles_80031bb4(&local_28,puVar7 + 0x1f);
  iVar3 = (int)*(short *)(puVar7 + 0x1f) - (int)*(short *)(puVar7 + 6);
  if (iVar3 < 0x1001) {
    iVar2 = -0x2000;
    if (iVar3 < -0x1000) goto LAB_80053748;
  }
  else {
    iVar2 = 0x2000;
LAB_80053748:
    iVar3 = iVar2 - iVar3;
  }
  if (iVar3 < *(short *)(pcVar8 + 8)) {
    return 1;
  }
  if (*(short *)(pcVar8 + 10) < iVar3) {
    return 1;
  }
  uVar4 = (int)*(short *)((int)puVar7 + 0x7e) - (int)*(short *)((int)puVar7 + 0x1a) & 0x3fff;
  if ((int)uVar4 < (int)*(short *)(pcVar8 + 0xc)) {
    uVar4 = uVar4 + 0x4000;
  }
  if ((int)*(short *)(pcVar8 + 0xe) < (int)uVar4) {
    return 1;
  }
  *(undefined *)((int)puVar7 + 0x5a) = uVar1;
  puVar7[0x19] = uVar10;
  uVar4 = 0;
  if ((*pcVar8 == '\x11') &&
     ((uVar4 = 0x100, *(int *)(iGp000002ec + 0x394) != 0 || ((*puVar7 & 0x80) == 0)))) {
    if (pcVar8[1] == '\0') {
      uVar4 = 0x20000;
    }
    else {
      if (pcVar8[1] != '\x01') goto LAB_8005381c;
      uVar4 = 0x10000;
    }
    uVar4 = uVar4 | 0x100;
  }
LAB_8005381c:
  if (*(char *)((int)puVar7 + 0x5a) == '\0') {
    iVar3 = (int)*(short *)(pcVar8 + 0x12);
    if ((*puVar7 & 0x80) != 0) {
      if (*(int *)(iGp000002ec + 0x394) == 0) {
        iVar3 = iVar3 << 1;
      }
      if (1 < *(int *)(iGp000002ec + 0x394)) {
        iVar3 = iVar3 >> 1;
      }
    }
    if (puVar7[0x19] == iVar3 >> 1) {
      _DAT_800c6ecc = _DAT_800c6ecc | 1;
    }
    if ((int)puVar7[0x19] < iVar3) goto LAB_800539a0;
    switch(*pcVar8) {
    case '\x11':
    case '\x14':
      resident_spawn_weapon_80068800(*puVar7,puVar7 + 0x1b,&DAT_800b20b8,*puVar9,uVar4);
      break;
    case '\x12':
      resident_launch_sam_12_80068c0c(*puVar7,puVar7 + 0x1b,&DAT_800b20b8,*puVar9);
      break;
    case '\x13':
      resident_launch_sam_13_80068c80(*puVar7,puVar7 + 0x1b,&DAT_800b20b8,*puVar9);
      break;
    case '\x18':
      resident_launch_rocket_18_80068ba8(*puVar7,puVar7 + 0x1b,&DAT_800b20b8,*puVar9);
      break;
    case '\x19':
      resident_launch_rocket_19_800689e8(*puVar7,puVar7 + 0x1b,&DAT_800b20b8,*puVar9);
    }
    *(undefined *)((int)puVar7 + 0x5a) = 1;
  }
  else {
    if ((int)puVar7[0x19] < (int)*(short *)(pcVar8 + 0x14)) goto LAB_800539a0;
    *(undefined *)((int)puVar7 + 0x5a) = 0;
  }
  puVar7[0x19] = 0;
LAB_800539a0:
  puVar7[0x19] = puVar7[0x19] + 1;
  return 0;
}



/* 800539d0 */
/* upstream candidate. switch dispatch / loop / invokes rand */


void resident_ground_shuffle_800539d0(void)

{
  byte bVar1;
  byte *pbVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  
  pbVar2 = &DAT_800b20c8;
  iVar7 = 0;
  do {
    bVar1 = *pbVar2;
    uVar3 = rand();
    if ((uVar3 & 1) != 0) {
      resident_ground_swap_80053b24((uint)bVar1,bVar1 + 1);
    }
    iVar6 = iVar7 + 1;
    pbVar2 = &DAT_800b20c9 + iVar7;
    iVar7 = iVar6;
  } while (iVar6 < 4);
  iVar7 = 0;
  do {
    uVar3 = (uint)(byte)(&DAT_800b20cc)[iVar7];
    uVar4 = uVar3 + 1;
    iVar6 = rand();
    uVar5 = uVar3 + 2;
    switch(iVar6 % 6) {
    default:
      goto switchD_80053a98_caseD_0;
    case 1:
      uVar3 = uVar4;
      break;
    case 2:
      uVar5 = uVar4;
      break;
    case 3:
      resident_ground_swap_80053b24(uVar3,uVar4);
      uVar3 = uVar4;
      break;
    case 4:
      resident_ground_swap_80053b24(uVar4,uVar5);
      uVar5 = uVar4;
      break;
    case 5:
    }
    resident_ground_swap_80053b24(uVar3,uVar5);
switchD_80053a98_caseD_0:
    iVar7 = iVar7 + 1;
    if (5 < iVar7) {
      return;
    }
  } while( true );
}



/* 80053b24 */
/* upstream candidate. Purpose unresolved */


void resident_ground_swap_80053b24(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = param_1 * 0x28 + iGp00000388;
  iVar1 = param_2 * 0x28 + iGp00000388;
  uVar3 = *(undefined4 *)(iVar2 + 0x18);
  *(undefined4 *)(iVar2 + 0x18) = *(undefined4 *)(iVar1 + 0x18);
  *(undefined4 *)(iVar1 + 0x18) = uVar3;
  return;
}



/* 80053b5c */
/* upstream candidate. Purpose unresolved */


void resident_zone_timers_reset_80053b5c(void)

{
  uGp0000048c = 0x4000;
  uGp0000048a = 0x4000;
  uGp00000488 = 0x4000;
  uGp00000494 = 0;
  return;
}



/* 80053b78 */
/* upstream candidate. body: FUN_80054ebc(*(undefined4 *)(iGp00000338 + 0x148)); return; */


void resident_run_script_328_80053b78(void)

{
  resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + 0x148));
  return;
}



/* 80053b7c */
/* unresolved. body: int in_v0; FUN_80054ebc(*(undefined4 *)(in_v0 + 0x148)); return; */


void resident_entry_80053b7c(void)

{
  int in_v0;
  
  resident_script_dispatch_80054ebc(*(undefined4 *)(in_v0 + 0x148));
  return;
}



/* 80053ba0 */
/* upstream candidate. body: uGp00000490 = 0; return; */


void resident_scripts_run_reset_80053ba0(void)

{
  uGp00000490 = 0;
  return;
}



/* 80053bac */
/* upstream candidate. Purpose unresolved */


void resident_mission_state_init_80053bac(void)

{
  undefined uVar1;
  
  iGp0000033c = DAT_800bcf50 + *(int *)(DAT_800bcf50 + 0x10);
  puGp00000340 = (undefined4 *)resident_mem_alloc_80027410(0x40);
  *(undefined *)((int)puGp00000340 + 10) = 0;
  *puGp00000340 = 0;
  puGp00000340[1] = 0;
  *(undefined2 *)(puGp00000340 + 2) = 0;
  *(undefined *)((int)puGp00000340 + 0xb) = 0;
  *(undefined *)(puGp00000340 + 7) = 0;
  puGp00000340[3] = 0;
  puGp00000340[4] = 0;
  puGp00000340[5] = 0;
  *(undefined *)((int)puGp00000340 + 0x1d) = 0;
  *(undefined2 *)(puGp00000340 + 6) = 0;
  *(undefined2 *)((int)puGp00000340 + 0x1a) = 0;
  *(undefined *)((int)puGp00000340 + 0x1e) = 0;
  *(undefined *)((int)puGp00000340 + 0x1f) = 0;
  *(undefined *)(puGp00000340 + 8) = 0;
  *(undefined *)((int)puGp00000340 + 0x21) = 0;
  *(undefined *)((int)puGp00000340 + 0x22) = 0;
  *(undefined *)((int)puGp00000340 + 0x23) = 0;
  *(undefined *)((int)puGp00000340 + 0x3d) = 0;
  *(undefined *)(puGp00000340 + 9) = 0;
  *(undefined *)((int)puGp00000340 + 0x25) = 0;
  *(undefined *)((int)puGp00000340 + 0x26) = 0;
  *(undefined *)((int)puGp00000340 + 0x27) = 0;
  *(undefined *)(puGp00000340 + 10) = 0;
  *(undefined *)((int)puGp00000340 + 0x29) = 0;
  *(undefined *)((int)puGp00000340 + 0x2a) = 0;
  *(undefined *)((int)puGp00000340 + 0x2b) = 0xff;
  uVar1 = resident_demo_stream_80056964((int)*(short *)(iGp000002ec + 0x38c));
  *(undefined *)(puGp00000340 + 0xb) = uVar1;
  *(undefined *)((int)puGp00000340 + 0x2d) = 0;
  *(undefined *)((int)puGp00000340 + 0x2e) = 0;
  *(undefined *)((int)puGp00000340 + 0x2f) = 0;
  *(undefined *)(puGp00000340 + 0xc) = 0;
  *(undefined *)((int)puGp00000340 + 0x31) = 0;
  *(undefined *)(puGp00000340 + 0xd) = 0;
  *(undefined2 *)((int)puGp00000340 + 0x32) = 0;
  *(undefined *)((int)puGp00000340 + 0x35) = 0;
  *(undefined *)((int)puGp00000340 + 0x36) = 0;
  *(undefined *)((int)puGp00000340 + 0x37) = 0;
  *(undefined *)(puGp00000340 + 0xf) = 0;
  *(undefined2 *)(puGp00000340 + 0xe) = 0;
  *(undefined2 *)((int)puGp00000340 + 0x3a) = 0;
  *(undefined *)((int)puGp00000340 + 0x3e) = 0;
  *(undefined *)((int)puGp00000340 + 0x3f) = 0;
  resident_script_dispatch_80054ebc(*puGp00000338);
  return;
}



/* 80053bb4 */
/* unresolved. Purpose unresolved */


void resident_entry_80053bb4(void)

{
  undefined uVar1;
  int in_v0;
  
  iGp0000033c = in_v0 + *(int *)(in_v0 + 0x10);
  puGp00000340 = (undefined4 *)resident_mem_alloc_80027410(0x40);
  *(undefined *)((int)puGp00000340 + 10) = 0;
  *puGp00000340 = 0;
  puGp00000340[1] = 0;
  *(undefined2 *)(puGp00000340 + 2) = 0;
  *(undefined *)((int)puGp00000340 + 0xb) = 0;
  *(undefined *)(puGp00000340 + 7) = 0;
  puGp00000340[3] = 0;
  puGp00000340[4] = 0;
  puGp00000340[5] = 0;
  *(undefined *)((int)puGp00000340 + 0x1d) = 0;
  *(undefined2 *)(puGp00000340 + 6) = 0;
  *(undefined2 *)((int)puGp00000340 + 0x1a) = 0;
  *(undefined *)((int)puGp00000340 + 0x1e) = 0;
  *(undefined *)((int)puGp00000340 + 0x1f) = 0;
  *(undefined *)(puGp00000340 + 8) = 0;
  *(undefined *)((int)puGp00000340 + 0x21) = 0;
  *(undefined *)((int)puGp00000340 + 0x22) = 0;
  *(undefined *)((int)puGp00000340 + 0x23) = 0;
  *(undefined *)((int)puGp00000340 + 0x3d) = 0;
  *(undefined *)(puGp00000340 + 9) = 0;
  *(undefined *)((int)puGp00000340 + 0x25) = 0;
  *(undefined *)((int)puGp00000340 + 0x26) = 0;
  *(undefined *)((int)puGp00000340 + 0x27) = 0;
  *(undefined *)(puGp00000340 + 10) = 0;
  *(undefined *)((int)puGp00000340 + 0x29) = 0;
  *(undefined *)((int)puGp00000340 + 0x2a) = 0;
  *(undefined *)((int)puGp00000340 + 0x2b) = 0xff;
  uVar1 = resident_demo_stream_80056964((int)*(short *)(iGp000002ec + 0x38c));
  *(undefined *)(puGp00000340 + 0xb) = uVar1;
  *(undefined *)((int)puGp00000340 + 0x2d) = 0;
  *(undefined *)((int)puGp00000340 + 0x2e) = 0;
  *(undefined *)((int)puGp00000340 + 0x2f) = 0;
  *(undefined *)(puGp00000340 + 0xc) = 0;
  *(undefined *)((int)puGp00000340 + 0x31) = 0;
  *(undefined *)(puGp00000340 + 0xd) = 0;
  *(undefined2 *)((int)puGp00000340 + 0x32) = 0;
  *(undefined *)((int)puGp00000340 + 0x35) = 0;
  *(undefined *)((int)puGp00000340 + 0x36) = 0;
  *(undefined *)((int)puGp00000340 + 0x37) = 0;
  *(undefined *)(puGp00000340 + 0xf) = 0;
  *(undefined2 *)(puGp00000340 + 0xe) = 0;
  *(undefined2 *)((int)puGp00000340 + 0x3a) = 0;
  *(undefined *)((int)puGp00000340 + 0x3e) = 0;
  *(undefined *)((int)puGp00000340 + 0x3f) = 0;
  resident_script_dispatch_80054ebc(*puGp00000338);
  return;
}



/* 80053da0 */
/* upstream candidate. Purpose unresolved */


void resident_mission_timer_setup_80053da0(void)

{
  *(undefined4 *)(iGp00000340 + 0x10) = 0;
  *(undefined *)(iGp00000340 + 0x1c) =
       *(undefined *)(iGp0000033c + *(int *)(iGp000002e0 + 8) + 0x34);
  if (*(char *)(iGp0000033c + *(int *)(iGp000002e0 + 8) + 0x34) == '\x01') {
    *(undefined4 *)(iGp00000340 + 0x14) =
         *(undefined4 *)(iGp0000033c + *(int *)(iGp000002e0 + 8) * 4 + 0x38);
  }
  return;
}



/* 80053e08 */
/* upstream candidate. loop */


void resident_scripts_parse_80053e08(void)

{
  short *psVar1;
  byte bVar2;
  int *piVar3;
  byte *pbVar4;
  int *piVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  iGp00000344 = DAT_800bcf50 + *(int *)(DAT_800bcf50 + 0xc);
  piVar3 = (int *)resident_mem_alloc_80027410(600);
  iVar10 = 0;
  piGp00000338 = piVar3;
  *piVar3 = iGp00000344 + *(short *)(iGp00000344 + 4);
  piVar3[1] = iGp00000344 + *(short *)(iGp00000344 + 6);
  iVar11 = iGp00000344;
  piVar5 = piVar3;
  do {
    piVar5[2] = iGp00000344 + *(short *)(iVar11 + 8);
    piVar5[6] = iGp00000344 + *(short *)(iVar11 + 0x10);
    iVar9 = 0;
    piVar5[10] = iGp00000344 + *(short *)(iVar11 + 0x18);
    piVar5[0xe] = iGp00000344 + *(short *)(iVar11 + 0x20);
    iVar8 = iVar10 << 6;
    piVar5[0x52] = iGp00000344 + *(short *)(iVar11 + 0xa8);
    iVar7 = iVar10 << 5;
    do {
      *(int *)((int)piVar3 + iVar8 + 0x48) = iGp00000344 + *(short *)(iGp00000344 + iVar7 + 0x28);
      iVar9 = iVar9 + 1;
      *(undefined2 *)((int)piVar3 + iVar7 + 0x158) = *(undefined2 *)(iGp00000344 + iVar7 + 0xb0);
      iVar8 = iVar8 + 4;
      iVar7 = iVar7 + 2;
    } while (iVar9 < 0x10);
    iVar11 = iVar11 + 2;
    iVar10 = iVar10 + 1;
    piVar5 = piVar5 + 1;
  } while (iVar10 < 4);
  iVar10 = 0;
  piVar5 = piVar3;
  iVar11 = iGp00000344;
  do {
    iVar10 = iVar10 + 1;
    piVar5[0x76] = iGp00000344 + *(short *)(iVar11 + 0x130);
    psVar1 = (short *)(iVar11 + 0x140);
    iVar11 = iVar11 + 2;
    piVar5[0x7e] = iGp00000344 + *psVar1;
    piVar5 = piVar5 + 1;
  } while (iVar10 < 8);
  iVar10 = 0;
  piVar5 = piVar3;
  iVar11 = iGp00000344;
  do {
    iVar10 = iVar10 + 1;
    piVar5[0x86] = iGp00000344 + *(short *)(iVar11 + 0x150);
    psVar1 = (short *)(iVar11 + 0x158);
    iVar11 = iVar11 + 2;
    piVar5[0x8a] = iGp00000344 + *psVar1;
    piVar5 = piVar5 + 1;
  } while (iVar10 < 4);
  iVar10 = 0;
  iVar11 = iGp00000344;
  do {
    iVar10 = iVar10 + 1;
    piVar3[0x8e] = iGp00000344 + *(short *)(iVar11 + 0x160);
    psVar1 = (short *)(iVar11 + 0x168);
    iVar11 = iVar11 + 2;
    piVar3[0x92] = iGp00000344 + *psVar1;
    piVar3 = piVar3 + 1;
  } while (iVar10 < 4);
  iVar11 = 0;
  pbVar4 = (byte *)(iGp00000344 + 0x174);
  if (0 < *(int *)(iGp00000344 + 0x170)) {
    do {
      bVar2 = pbVar4[1];
      uVar6 = (uint)*pbVar4;
      iVar10 = iGp00000344 + *(short *)(pbVar4 + 2);
      if (bVar2 == 1) {
        if (uVar6 < 0x20) {
          *(int *)(uVar6 * 0x40 + iGp00000384 + 0x34) = iVar10;
        }
        else {
          *(int *)(uVar6 * 0x28 + iGp00000388 + -0x4e4) = iVar10;
        }
      }
      else if (bVar2 == 2) {
        if (uVar6 < 0x20) {
          *(int *)((uint)*pbVar4 * 0x40 + iGp00000384 + 0x38) = iVar10;
        }
        else {
          *(int *)((uint)*pbVar4 * 0x28 + iGp00000388 + -0x4e0) = iVar10;
        }
      }
      else if (bVar2 == 4) {
        if (uVar6 < 0x20) {
          *(int *)((uint)*pbVar4 * 0x40 + iGp00000384 + 0x3c) = iVar10;
        }
        else {
          *(int *)((uint)*pbVar4 * 0x28 + iGp00000388 + -0x4dc) = iVar10;
        }
      }
      iVar11 = iVar11 + 1;
      pbVar4 = pbVar4 + 4;
    } while (iVar11 < *(int *)(iGp00000344 + 0x170));
  }
  return;
}



/* 80053e10 */
/* unresolved. loop */


void resident_entry_80053e10(void)

{
  short *psVar1;
  byte bVar2;
  int in_v0;
  int *piVar3;
  byte *pbVar4;
  int *piVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  iGp00000344 = in_v0 + *(int *)(in_v0 + 0xc);
  piVar3 = (int *)resident_mem_alloc_80027410(600);
  iVar10 = 0;
  piGp00000338 = piVar3;
  *piVar3 = iGp00000344 + *(short *)(iGp00000344 + 4);
  piVar3[1] = iGp00000344 + *(short *)(iGp00000344 + 6);
  iVar11 = iGp00000344;
  piVar5 = piVar3;
  do {
    piVar5[2] = iGp00000344 + *(short *)(iVar11 + 8);
    piVar5[6] = iGp00000344 + *(short *)(iVar11 + 0x10);
    iVar9 = 0;
    piVar5[10] = iGp00000344 + *(short *)(iVar11 + 0x18);
    piVar5[0xe] = iGp00000344 + *(short *)(iVar11 + 0x20);
    iVar8 = iVar10 << 6;
    piVar5[0x52] = iGp00000344 + *(short *)(iVar11 + 0xa8);
    iVar7 = iVar10 << 5;
    do {
      *(int *)((int)piVar3 + iVar8 + 0x48) = iGp00000344 + *(short *)(iGp00000344 + iVar7 + 0x28);
      iVar9 = iVar9 + 1;
      *(undefined2 *)((int)piVar3 + iVar7 + 0x158) = *(undefined2 *)(iGp00000344 + iVar7 + 0xb0);
      iVar8 = iVar8 + 4;
      iVar7 = iVar7 + 2;
    } while (iVar9 < 0x10);
    iVar11 = iVar11 + 2;
    iVar10 = iVar10 + 1;
    piVar5 = piVar5 + 1;
  } while (iVar10 < 4);
  iVar10 = 0;
  piVar5 = piVar3;
  iVar11 = iGp00000344;
  do {
    iVar10 = iVar10 + 1;
    piVar5[0x76] = iGp00000344 + *(short *)(iVar11 + 0x130);
    psVar1 = (short *)(iVar11 + 0x140);
    iVar11 = iVar11 + 2;
    piVar5[0x7e] = iGp00000344 + *psVar1;
    piVar5 = piVar5 + 1;
  } while (iVar10 < 8);
  iVar10 = 0;
  piVar5 = piVar3;
  iVar11 = iGp00000344;
  do {
    iVar10 = iVar10 + 1;
    piVar5[0x86] = iGp00000344 + *(short *)(iVar11 + 0x150);
    psVar1 = (short *)(iVar11 + 0x158);
    iVar11 = iVar11 + 2;
    piVar5[0x8a] = iGp00000344 + *psVar1;
    piVar5 = piVar5 + 1;
  } while (iVar10 < 4);
  iVar10 = 0;
  iVar11 = iGp00000344;
  do {
    iVar10 = iVar10 + 1;
    piVar3[0x8e] = iGp00000344 + *(short *)(iVar11 + 0x160);
    psVar1 = (short *)(iVar11 + 0x168);
    iVar11 = iVar11 + 2;
    piVar3[0x92] = iGp00000344 + *psVar1;
    piVar3 = piVar3 + 1;
  } while (iVar10 < 4);
  iVar11 = 0;
  pbVar4 = (byte *)(iGp00000344 + 0x174);
  if (0 < *(int *)(iGp00000344 + 0x170)) {
    do {
      bVar2 = pbVar4[1];
      uVar6 = (uint)*pbVar4;
      iVar10 = iGp00000344 + *(short *)(pbVar4 + 2);
      if (bVar2 == 1) {
        if (uVar6 < 0x20) {
          *(int *)(uVar6 * 0x40 + iGp00000384 + 0x34) = iVar10;
        }
        else {
          *(int *)(uVar6 * 0x28 + iGp00000388 + -0x4e4) = iVar10;
        }
      }
      else if (bVar2 == 2) {
        if (uVar6 < 0x20) {
          *(int *)((uint)*pbVar4 * 0x40 + iGp00000384 + 0x38) = iVar10;
        }
        else {
          *(int *)((uint)*pbVar4 * 0x28 + iGp00000388 + -0x4e0) = iVar10;
        }
      }
      else if (bVar2 == 4) {
        if (uVar6 < 0x20) {
          *(int *)((uint)*pbVar4 * 0x40 + iGp00000384 + 0x3c) = iVar10;
        }
        else {
          *(int *)((uint)*pbVar4 * 0x28 + iGp00000388 + -0x4dc) = iVar10;
        }
      }
      iVar11 = iVar11 + 1;
      pbVar4 = pbVar4 + 4;
    } while (iVar11 < *(int *)(iGp00000344 + 0x170));
  }
  return;
}


