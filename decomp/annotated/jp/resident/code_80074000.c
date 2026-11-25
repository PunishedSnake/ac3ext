/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 8007407c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Removing unreachable block (ram,0x80074150) */

void resident_controls_hold_8007407c(int param_1,short *param_2,int param_3,short *param_4)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  
  iVar9 = 0;
  iVar2 = (int)*(short *)(param_1 + 0x1c);
  iVar7 = 0;
  iVar3 = iVar2;
  if (iVar2 < 0) {
    iVar3 = -iVar2;
  }
  iVar2 = iVar2 * -4;
  if (iVar3 < 0x800) {
    if (*(short *)(param_1 + 0x18) != 0x800) {
      iVar7 = (0x800 - *(short *)(param_1 + 0x18)) * 0x10;
    }
    iVar9 = 0x1000;
  }
  iVar3 = (int)*(short *)(param_1 + 0x1c);
  if (iVar3 < 0) {
    iVar3 = -iVar3;
  }
  if (iVar3 < 0x1c7) {
    iVar2 = iVar2 >> 1;
  }
  if (iVar3 < 0x111) {
    iVar2 = iVar2 >> 1;
  }
  if (iVar3 < 0x88) {
    iVar2 = iVar2 >> 1;
  }
  if (iVar7 < -0x1000) {
    iVar7 = -0x1000;
  }
  else if (0x1000 < iVar7) {
    iVar7 = 0x1000;
  }
  if (iVar2 < -0x1000) {
    iVar2 = -0x1000;
  }
  else if (0x1000 < iVar2) {
    iVar2 = 0x1000;
  }
  iVar3 = iVar7;
  if (iVar7 < 0) {
    iVar3 = -iVar7;
  }
  iVar5 = (int)*param_2;
  iVar10 = iVar2;
  if (iVar2 < 0) {
    iVar10 = -iVar2;
  }
  iVar6 = iVar5;
  if (iVar5 < 0) {
    iVar6 = -iVar5;
  }
  if (iVar3 < iVar6) {
    *param_2 = (short)((iVar5 << 7) / 200);
  }
  iVar6 = (int)param_2[1];
  iVar5 = iVar6;
  if (iVar6 < 0) {
    iVar5 = -iVar6;
  }
  if (0 < iVar5) {
    param_2[1] = (short)((iVar6 << 7) / 200);
  }
  iVar6 = (int)param_2[2];
  iVar5 = iVar6;
  if (iVar6 < 0) {
    iVar5 = -iVar6;
  }
  if (iVar10 < iVar5) {
    param_2[2] = (short)((iVar6 << 7) / 200);
  }
  iVar6 = (int)param_2[3];
  iVar5 = iVar6;
  if (iVar6 < 0) {
    iVar5 = -iVar6;
  }
  if (iVar9 < iVar5) {
    param_2[3] = (short)((iVar6 * 0x80) / 0x8c);
  }
  iVar5 = *param_4 - iVar2;
  if (iVar5 < 0) {
    iVar5 = iVar2 - *param_4;
  }
  iVar6 = (iVar5 >> 2) + 2;
  iVar5 = param_4[1] - iVar7;
  if (iVar5 < 0) {
    iVar5 = iVar7 - param_4[1];
  }
  iVar8 = (iVar5 >> 2) + 2;
  iVar5 = (int)param_4[2];
  if (iVar5 < 0) {
    iVar5 = -iVar5;
  }
  iVar5 = (iVar5 >> 2) + 2;
  if (iVar2 < *param_4) {
    *param_4 = *param_4 - (short)iVar6;
  }
  if (*param_4 < iVar2) {
    *param_4 = *param_4 + (short)iVar6;
  }
  if (iVar7 < param_4[1]) {
    param_4[1] = param_4[1] - (short)iVar8;
  }
  if (param_4[1] < iVar7) {
    param_4[1] = param_4[1] + (short)iVar8;
  }
  sVar1 = (short)iVar5;
  if (0 < param_4[2]) {
    param_4[2] = param_4[2] - sVar1;
  }
  if (param_4[2] < 0) {
    param_4[2] = param_4[2] + sVar1;
  }
  iVar4 = *param_4 - iVar2;
  if (iVar4 < 0) {
    if (iVar2 - *param_4 < iVar6) {
      *param_4 = (short)iVar2;
    }
  }
  else if (iVar4 < iVar6) {
    *param_4 = (short)iVar2;
  }
  iVar6 = param_4[1] - iVar7;
  if (iVar6 < 0) {
    if (iVar7 - param_4[1] < iVar8) {
      param_4[1] = (short)iVar7;
    }
  }
  else if (iVar6 < iVar8) {
    param_4[1] = (short)iVar7;
  }
  iVar6 = (int)param_4[2];
  if (iVar6 < 0) {
    iVar6 = -iVar6;
  }
  if (iVar6 < iVar5) {
    param_4[2] = 0;
  }
  if (param_4[4] < 0) {
    param_4[4] = param_4[4] + 0x80;
  }
  if (0 < param_4[4]) {
    param_4[4] = param_4[4] + -0x80;
  }
  param_4[3] = (short)(param_2[3] + 0x1000 >> 1);
  *param_2 = *param_2 + (short)(iVar7 >> 3);
  param_2[2] = param_2[2] + (short)(iVar2 >> 5);
  param_2[3] = param_2[3] + (short)(iVar9 >> 5);
  if ((int)*param_2 < -iVar3) {
    *param_2 = (short)-iVar3;
  }
  if (iVar3 < *param_2) {
    *param_2 = (short)iVar3;
  }
  if (param_2[1] < 0) {
    param_2[1] = 0;
  }
  if (0 < param_2[1]) {
    param_2[1] = 0;
  }
  if ((int)param_2[2] < -iVar10) {
    param_2[2] = (short)-iVar10;
  }
  if (iVar10 < param_2[2]) {
    param_2[2] = (short)iVar10;
  }
  if (param_2[3] < -0x1000) {
    param_2[3] = -0x1000;
  }
  if (0x1000 < param_2[3]) {
    param_2[3] = 0x1000;
  }
  *(short *)(param_3 + 4) = *param_2;
  *(short *)(param_3 + 6) = param_2[1];
  *(short *)(param_3 + 8) = param_2[2];
  *(short *)(param_3 + 0xe) = param_2[3];
  return;
}



/* 80074560 */
/* upstream candidate. Purpose unresolved */


void resident_shot_down_80074560(uint *param_1,int param_2)

{
  short sVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = *(int *)(param_2 + 8);
  if (iVar2 == 1) {
    if ((*(uint *)(param_2 + 0x10) & 0xf) == 0) {
      param_1[0xf] = param_1[0xf] + (*(int *)(param_2 + 0xc) >> 5) * 0x29d;
    }
    iVar2 = (-0x1000 - *(short *)(param_1 + 6)) * 0x1e;
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0xfff;
    }
    *(short *)(param_1 + 6) = *(short *)(param_1 + 6) + (short)(iVar2 >> 0xc);
    iVar3 = (int)*(short *)(param_2 + 0x34);
    iVar2 = iVar3;
    if (iVar3 < 0) {
      iVar2 = iVar3 + 7;
    }
    iVar3 = iVar3 + (iVar2 >> 3);
    iVar2 = iVar3;
    if (0x200 < iVar3) {
      iVar2 = 0x200;
    }
    sVar1 = (short)iVar2;
    if (iVar3 < -0x200) {
      sVar1 = -0x200;
    }
    *(short *)(param_2 + 0x34) = sVar1;
    *(short *)(param_1 + 7) = *(short *)(param_1 + 7) + sVar1;
  }
  else if (iVar2 < 2) {
    if (iVar2 == 0) {
      *(undefined4 *)(param_2 + 0xc) = 0;
      if ((*(uint *)(iGp000002ec + 0x24) & 4) == 0) {
        *(undefined4 *)(param_2 + 8) = 2;
      }
      else {
        *(undefined4 *)(param_2 + 8) = 1;
      }
      iVar2 = (int)*(short *)(param_2 + 0x34);
      if (iVar2 == 0) {
        *(ushort *)(param_2 + 0x34) =
             *(short *)(param_2 + 0x34) + -0x40 + (*(ushort *)(iGp000002ec + 0x24) & 0x7f);
      }
      else {
        if (iVar2 < 0) {
          iVar2 = -iVar2;
        }
        if (iVar2 < 0x20) {
          *(short *)(param_2 + 0x34) = *(short *)(param_2 + 0x34) << 2;
        }
      }
      resident_player_explosion_80081f94(param_1 + 2,param_1 + 0xe);
      resident_hud_alert_k9_800296b8();
      resident_sound_play_8002db4c(0x20);
    }
  }
  else if (iVar2 == 2) {
    if ((*(uint *)(param_2 + 0x10) & 0xf) == 0) {
      param_1[0xf] = param_1[0xf] + (*(int *)(param_2 + 0xc) >> 5) * 0x29d;
    }
    iVar2 = (-0x1000 - *(short *)(param_1 + 6)) * 0xf;
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0xfff;
    }
    *(short *)(param_1 + 6) = *(short *)(param_1 + 6) + (short)(iVar2 >> 0xc);
    *(short *)(param_1 + 7) =
         *(short *)(param_1 + 7) +
         ((short)(&DAT_800104ac)[(*(uint *)(param_2 + 0xc) & 0x3f) * 0x100] >> 6);
  }
  else if (iVar2 == 0x10) {
    resident_wreck_scatter_8008276c(param_1 + 2,*(undefined4 *)(param_2 + 0xc));
    *param_1 = *param_1 & 0xfffeffff;
  }
  *(int *)(param_2 + 0xc) = *(int *)(param_2 + 0xc) + 1;
  if ((*(uint *)(param_2 + 8) & 3) != 0) {
    resident_wreck_burn_800821ec(param_1 + 2,param_1 + 0xe);
    resident_hud_alert_burning_80029674();
    if ((*(uint *)(param_2 + 0x10) & 0xf) != 0) {
      *(undefined4 *)(param_2 + 0xc) = 0;
      *(undefined4 *)(param_2 + 8) = 0x10;
      resident_player_explosion_80081f94(param_1 + 2,param_1 + 0xe);
      resident_hud_alert_k60_8002963c();
      resident_sound_play_8002db4c(0x22);
      param_1[0xe] = 0;
      param_1[0xf] = 0;
      param_1[0x10] = 0;
    }
  }
  return;
}



/* 80074878 */
/* upstream candidate. invokes rsin */


void resident_landing_roll_80074878(int param_1,int param_2,int param_3)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined2 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  iVar8 = *(int *)(param_1 + 0x3c);
  iVar7 = 0xff4;
  if (param_3 != 0) {
    iVar7 = 0xf60;
  }
  iVar9 = *(int *)(param_1 + 0x38) * iVar7;
  iVar7 = *(int *)(param_1 + 0x40) * iVar7;
  if (iVar9 < 0) {
    iVar9 = iVar9 + 0xfff;
  }
  if (iVar7 < 0) {
    iVar7 = iVar7 + 0xfff;
  }
  if ((*(uint *)(param_2 + 0x10) & 0xf) == 0) {
    iVar8 = iVar8 + 0x29d;
    goto LAB_80074b70;
  }
  iVar5 = 0xf00;
  iVar6 = 0x400;
  if (iVar8 < 0x401) {
    iVar6 = iVar8;
  }
  if (iVar6 < 0) {
    iVar6 = 0;
  }
  iVar2 = (int)*(short *)(param_1 + 0x1c);
  iVar3 = iVar2;
  if (iVar2 < 0) {
    iVar3 = -iVar2;
  }
  if (iVar3 < 0x600) {
    iVar5 = (iVar6 >> 3) + 0xec0;
  }
  iVar2 = iVar2 * iVar5;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  *(short *)(param_1 + 0x1c) = (short)(iVar2 >> 0xc);
  iVar5 = (int)*(short *)(param_1 + 0x18);
  if (*(int *)(param_2 + 8) == 0) {
    if (iVar5 < 0) {
      uVar1 = 1;
    }
    else {
      if (iVar5 < 0xb6) {
        *(undefined4 *)(param_2 + 8) = 3;
        *(int *)(param_2 + 0xc) = (iVar5 * 0x400) / 0xb6 + 0x1000;
        goto LAB_800749c0;
      }
      uVar1 = 2;
    }
    *(undefined4 *)(param_2 + 8) = uVar1;
  }
LAB_800749c0:
  iVar3 = *(int *)(param_2 + 8);
  if (iVar3 == 2) {
    iVar6 = (iVar5 + -0xb6) * iVar6 * 2;
    if (iVar6 < 0) {
      iVar6 = iVar6 + 0xfff;
    }
    iVar6 = iVar6 >> 0xc;
    if (iVar6 < 8) {
      iVar6 = 8;
    }
    *(short *)(param_1 + 0x18) = *(short *)(param_1 + 0x18) - (short)iVar6;
    if (0xb6 < iVar5) goto LAB_80074b70;
    *(undefined2 *)(param_1 + 0x18) = 0xb6;
  }
  else {
    if (2 < iVar3) {
      if (iVar3 == 3) {
        iVar5 = *(int *)(param_2 + 0xc);
        iVar6 = 0x1000;
        if ((iVar5 < 0x1001) && (iVar6 = 0, -1 < iVar5)) {
          iVar6 = iVar5;
        }
        iVar5 = rsin(*(int *)(param_2 + 0xc));
        iVar5 = iVar5 * 0xb6;
        if (iVar5 < 0) {
          iVar5 = iVar5 + 0xfff;
        }
        iVar6 = (iVar5 >> 0xc) * iVar6;
        uVar4 = (undefined2)(iVar6 >> 0xc);
        if (iVar6 < 0) {
          uVar4 = (undefined2)(iVar6 + 0xfff >> 0xc);
        }
        *(undefined2 *)(param_1 + 0x18) = uVar4;
        if (param_3 == 0) {
          iVar6 = *(int *)(param_2 + 0xc) + -0x40;
        }
        else {
          iVar6 = *(int *)(param_2 + 0xc) + -0x80;
        }
        *(int *)(param_2 + 0xc) = iVar6;
        if (*(int *)(param_2 + 0xc) < -0x200) {
          resident_view_landing_800795c8(1);
          *(undefined4 *)(param_2 + 8) = 4;
        }
      }
      goto LAB_80074b70;
    }
    if (iVar3 != 1) goto LAB_80074b70;
    iVar6 = (0xb6 - iVar5) / 2;
    if (iVar6 < 2) {
      iVar6 = 2;
    }
    *(short *)(param_1 + 0x18) = *(short *)(param_1 + 0x18) + (short)iVar6;
    if (iVar5 < 0xb6) goto LAB_80074b70;
    *(undefined2 *)(param_1 + 0x18) = 0xb6;
  }
  *(undefined4 *)(param_2 + 0xc) = 0x1400;
  *(undefined4 *)(param_2 + 8) = 3;
LAB_80074b70:
  *(int *)(param_1 + 0x38) = iVar9 >> 0xc;
  *(int *)(param_1 + 0x3c) = iVar8;
  *(int *)(param_1 + 0x40) = iVar7 >> 0xc;
  resident_player_view_angles_8006ee38(param_1,param_2);
  return;
}



/* 80074ba8 */
/* upstream candidate. visible returns 1, 0 / invokes rsin */


undefined4 resident_carrier_launch_80074ba8(int param_1,int param_2,undefined2 *param_3,int *param_4)

{
  short sVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  *param_3 = 0;
  param_3[1] = 0;
  param_3[2] = 0;
  param_3[3] = 0x800;
  param_3[4] = 0;
  param_3[5] = 0;
  *(undefined4 *)(param_3 + 6) = 0;
  iVar3 = *(int *)(param_2 + 8);
  if (iVar3 == 1) {
    iVar3 = *(int *)(param_2 + 0xc) + 1;
    *(int *)(param_2 + 0xc) = iVar3;
    if (0x1e < iVar3) {
      *(undefined4 *)(param_2 + 0xc) = 0;
      *(undefined4 *)(param_2 + 8) = 2;
    }
  }
  else if (iVar3 < 2) {
    if (iVar3 == 0) {
      iVar3 = -0x2da000;
      if (iGp000002a0 == 0) {
        iVar3 = -0x33e000;
      }
      sVar1 = *(short *)((int)param_4 + 0x12);
      uVar4 = (int)sVar1 & 0x3fff;
      iVar6 = (int)((uint)(ushort)(&DAT_800104ac)[uVar4] << 0x10) >> 0x12;
      iVar5 = (int)((uint)(ushort)(&DAT_800104ac)[uVar4 + 0x1000] << 0x10) >> 0x12;
      iVar7 = param_4[2];
      iVar2 = param_4[1];
      *(int *)(param_1 + 8) = iVar6 * -0x780 + *param_4;
      *(int *)(param_1 + 0xc) = iVar3 + iVar2;
      *(int *)(param_1 + 0x10) = iVar5 * -0x780 + iVar7;
      iVar3 = rsin(-0x13e);
      *(int *)(param_1 + 0x3c) = iVar3 * -0x10000 >> 0xc;
      *(undefined2 *)(param_1 + 0x18) = 0xfeef;
      *(int *)(param_1 + 0x38) = iVar6 << 4;
      *(int *)(param_1 + 0x40) = iVar5 << 4;
      *(short *)(param_1 + 0x1a) = sVar1;
      *(undefined2 *)(param_1 + 0x1c) = 0;
      *(undefined4 *)(param_2 + 0x48) = 0x10000;
      *(undefined4 *)(param_2 + 0xc) = 0;
      *(undefined4 *)(param_2 + 8) = 1;
    }
  }
  else if (iVar3 == 2) {
    if (*(int *)(param_2 + 0xc) < 0x4c) {
      iVar3 = (*(int *)(param_2 + 0xc) << 0xc) / 0x4b;
    }
    else {
      iVar3 = 0x1000;
    }
    iVar3 = rsin((iVar3 >> 1) + 0x400);
    iVar2 = (iVar3 >> 1) + 0x800;
    iVar3 = iVar2 * -0xb6;
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xfff;
    }
    iVar2 = iVar2 * -0x199;
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0xfff;
    }
    iVar3 = rsin((iVar3 >> 0xc) + -0x88);
    *(short *)(param_1 + 0x18) = (short)(iVar2 >> 0xc) + 0x88;
    *(int *)(param_1 + 0x3c) = iVar3 * -0x10000 >> 0xc;
    if (0x78 < *(int *)(param_2 + 0xc)) {
      return 1;
    }
    if ((*(uint *)(param_2 + 0x10) & 9) != 0) {
      return 1;
    }
    *(int *)(param_2 + 0xc) = *(int *)(param_2 + 0xc) + 1;
  }
  resident_vec_to_angles_80031bb4(param_1 + 0x38,param_2 + 0x40);
  resident_player_view_angles_8006ee38(param_1,param_2);
  return 0;
}



/* 80074e64 */
/* upstream candidate. invokes gte_ApplyRotMatrix, gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


void resident_formation_hold_80074e64(int param_1,int param_2,undefined2 *param_3,int *param_4)

{
  int iVar1;
  int iVar2;
  VECTOR *r0;
  SVECTOR *r0_00;
  undefined *puVar3;
  undefined auStack_68 [32];
  undefined2 local_48;
  undefined2 local_46;
  undefined2 local_44;
  MATRIX MStack_40;
  
  puVar3 = auStack_68;
  *param_3 = 0;
  param_3[1] = 0;
  param_3[2] = 0;
  param_3[3] = 0x800;
  param_3[4] = 0;
  param_3[5] = 0;
  *(undefined4 *)(param_3 + 6) = 0;
  iVar2 = *(int *)(*param_4 * 4 + iGp000002e8);
  resident_rot_matrix_yxz_80030778(iVar2 + 0x18,&MStack_40);
  local_48 = (undefined2)(param_4[1] >> 6);
  local_46 = (undefined2)(param_4[2] >> 6);
  iVar1 = iVar2 + 8;
  local_44 = (undefined2)(param_4[3] + -0x64000 >> 6);
  gte_SetRotMatrix(&MStack_40);
  r0_00 = (SVECTOR *)(puVar3 + 0x20);
  gte_ldv0(r0_00);
  gte_rtv0();
  r0 = (VECTOR *)(puVar3 + 0x10);
  gte_stlvnl(r0);
  *(int *)(param_1 + 8) = *(int *)(iVar2 + 8) + *(int *)(puVar3 + 0x10) * 0x40;
  *(int *)(param_1 + 0xc) = *(int *)(iVar1 + 4) + *(int *)(puVar3 + 0x14) * 0x40;
  *(int *)(param_1 + 0x10) = *(int *)(iVar1 + 8) + *(int *)(puVar3 + 0x18) * 0x40;
  iVar2 = *(int *)(*param_4 * 4 + *(int *)((int)register0x00000070 + 0x2e8));
  iVar2 = resident_length3_80083f40(*(int *)(iVar2 + 0x38) >> 6,*(int *)(iVar2 + 0x3c) >> 6,
                       *(int *)(iVar2 + 0x40) >> 6);
  *(undefined2 *)(puVar3 + 0x20) = 0;
  *(undefined2 *)(puVar3 + 0x22) = 0;
  *(short *)(puVar3 + 0x24) = (short)((iVar2 << 6) >> 5);
  *(int *)(param_2 + 0x48) = iVar2 << 6;
  gte_ApplyRotMatrix(r0_00,r0);
  *(int *)(param_1 + 0x38) = *(int *)(puVar3 + 0x10) << 5;
  *(int *)(param_1 + 0x3c) = *(int *)(puVar3 + 0x14) << 5;
  *(int *)(param_1 + 0x40) = *(int *)(puVar3 + 0x18) << 5;
  *(undefined2 *)(param_1 + 0x18) = *(undefined2 *)(iVar1 + 0x10);
  *(undefined2 *)(param_1 + 0x1a) = *(undefined2 *)(iVar1 + 0x12);
  *(undefined2 *)(param_1 + 0x1c) = *(undefined2 *)(iVar1 + 0x14);
  return;
}



/* 80075084 */
/* upstream candidate. visible returns 1, 0 */


undefined4 resident_refuel_80075084(int param_1,int param_2,int *param_3,int *param_4)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar8 = *param_3 >> 5;
  iVar5 = param_3[1] >> 5;
  iVar7 = param_3[2] >> 5;
  if (0x1000 < iVar8) {
    iVar8 = 0x1000;
  }
  if (iVar8 < -0x1000) {
    iVar8 = -0x1000;
  }
  iVar6 = iVar5;
  if (0x1000 < iVar5) {
    iVar6 = 0x1000;
  }
  if (iVar5 < -0x1000) {
    iVar6 = -0x1000;
  }
  iVar5 = iVar7;
  if (0x1000 < iVar7) {
    iVar5 = 0x1000;
  }
  if (iVar7 < -0x1000) {
    iVar5 = -0x1000;
  }
  iVar7 = (int)*(short *)(param_3 + 4);
  iVar2 = -iVar7 >> 6;
  iVar3 = -(int)*(short *)((int)param_3 + 0x12) >> 6;
  iVar4 = -(int)*(short *)(param_3 + 5) >> 6;
  if (iVar2 == 0) {
    if (0 < iVar7) {
      iVar2 = -1;
    }
    if ((iVar2 == 0) && (iVar7 < 0)) {
      iVar2 = 1;
    }
  }
  if (iVar3 == 0) {
    if (0 < *(short *)((int)param_3 + 0x12)) {
      iVar3 = -1;
    }
    if ((iVar3 == 0) && (*(short *)((int)param_3 + 0x12) < 0)) {
      iVar3 = 1;
    }
  }
  if (iVar4 == 0) {
    if (0 < *(short *)(param_3 + 5)) {
      iVar4 = -1;
    }
    if ((iVar4 == 0) && (*(short *)(param_3 + 5) < 0)) {
      iVar4 = 1;
    }
  }
  *(short *)(param_1 + 0x18) = *(short *)(param_1 + 0x18) + (short)iVar2;
  *(short *)(param_1 + 0x1c) = *(short *)(param_1 + 0x1c) + (short)iVar4;
  *(short *)(param_1 + 0x1a) = *(short *)(param_1 + 0x1a) + (short)iVar3;
  if (*(int *)(param_2 + 8) == 0) {
    iVar8 = *(int *)(param_1 + 0x38);
    if (iVar8 < *param_4) {
      *(int *)(param_1 + 0x38) = iVar8 + 0x100;
      iVar8 = *(int *)(param_1 + 0x38);
    }
    if (*param_4 < iVar8) {
      *(int *)(param_1 + 0x38) = iVar8 + -0x100;
    }
    iVar8 = *(int *)(param_1 + 0x3c);
    if (iVar8 < param_4[1]) {
      *(int *)(param_1 + 0x3c) = iVar8 + 0x100;
      iVar8 = *(int *)(param_1 + 0x3c);
    }
    if (param_4[1] < iVar8) {
      *(int *)(param_1 + 0x3c) = iVar8 + -0x100;
    }
    iVar8 = *(int *)(param_1 + 0x40);
    if (iVar8 < param_4[2]) {
      *(int *)(param_1 + 0x40) = iVar8 + 0x100;
      iVar8 = *(int *)(param_1 + 0x40);
    }
    if (param_4[2] < iVar8) {
      *(int *)(param_1 + 0x40) = iVar8 + -0x100;
    }
    iVar8 = *(int *)(param_1 + 0x38) - *param_4;
    if (iVar8 < 0) {
      iVar8 = *param_4 - *(int *)(param_1 + 0x38);
    }
    if (iVar8 < 0x100) {
      iVar8 = *(int *)(param_1 + 0x3c) - param_4[1];
      if (iVar8 < 0) {
        iVar8 = param_4[1] - *(int *)(param_1 + 0x3c);
      }
      if (iVar8 < 0x100) {
        iVar8 = *(int *)(param_1 + 0x40) - param_4[2];
        if (iVar8 < 0) {
          iVar8 = param_4[2] - *(int *)(param_1 + 0x40);
        }
        if (iVar8 < 0x100) {
          *(undefined4 *)(param_2 + 8) = 1;
          *(undefined4 *)(param_2 + 0xc) = 0;
        }
      }
    }
  }
  else if (*(int *)(param_2 + 8) == 1) {
    *(int *)(param_1 + 0x38) = *param_4 - iVar8;
    *(int *)(param_1 + 0x3c) = param_4[1] - iVar6;
    if (iVar6 < 0) {
      iVar6 = -iVar6;
    }
    *(int *)(param_1 + 0x40) = param_4[2] - iVar5;
    if (iVar8 < 0) {
      iVar8 = -iVar8;
    }
    if (iVar5 < 0) {
      iVar5 = -iVar5;
    }
    if (iVar8 + iVar6 + iVar5 < 0x3000) {
      if (*(int *)(param_2 + 0xc) == 0x96) {
        uVar1 = 0x5f;
        if (iGp000002a0 == 2) {
          uVar1 = 0x5e;
        }
        resident_sound_play_8002db4c(uVar1);
      }
      iVar8 = *(int *)(param_2 + 0xc) + 1;
      *(int *)(param_2 + 0xc) = iVar8;
      if (300 < iVar8) {
        return 1;
      }
    }
  }
  resident_player_view_angles_8006ee38(param_1,param_2);
  return 0;
}



/* 8007542c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Removing unreachable block (ram,0x80075570) */

void resident_controls_launch_8007542c(int param_1,int param_2,short *param_3,int param_4,short *param_5)

{
  bool bVar1;
  short sVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  
  iVar11 = 0;
  iVar9 = 0;
  iVar10 = 0;
  iVar5 = *(int *)(param_2 + 8);
  if (iVar5 == 1) {
    iVar11 = -0x800;
    if (*(int *)(param_2 + 0xc) < 0x4c) {
      *(int *)(param_2 + 0xc) = *(int *)(param_2 + 0xc) + 1;
    }
    else {
      uVar3 = 2;
LAB_800754ec:
      iVar11 = -0x800;
      *(undefined4 *)(param_2 + 8) = uVar3;
      *(undefined4 *)(param_2 + 0xc) = 0;
    }
  }
  else if (iVar5 < 2) {
    bVar1 = false;
    if (iVar5 != 0) goto LAB_80075520;
    *(undefined4 *)(param_2 + 8) = 1;
    *(undefined4 *)(param_2 + 0xc) = 0;
    *param_3 = 0;
    param_3[1] = 0;
    param_3[2] = 0;
    param_3[3] = 0;
  }
  else if (iVar5 == 2) {
    iVar11 = -0x800;
    iVar9 = (0x71c - *(short *)(param_1 + 0x1c)) * 2;
    if (0x78 < *(int *)(param_2 + 0xc)) {
      uVar3 = 3;
      goto LAB_800754ec;
    }
    *(int *)(param_2 + 0xc) = *(int *)(param_2 + 0xc) + 1;
  }
  else {
    bVar1 = false;
    if (iVar5 != 3) goto LAB_80075520;
    iVar9 = *(short *)(param_1 + 0x1c) * -2;
    iVar10 = *(short *)(param_1 + 0x18) * -0x10;
  }
  bVar1 = iVar10 < -0x1000;
LAB_80075520:
  if (bVar1) {
    iVar10 = -0x1000;
  }
  else if (0x1000 < iVar10) {
    iVar10 = 0x1000;
  }
  if (iVar9 < -0x1000) {
    iVar9 = -0x1000;
  }
  else if (0x1000 < iVar9) {
    iVar9 = 0x1000;
  }
  iVar5 = iVar10;
  if (iVar10 < 0) {
    iVar5 = -iVar10;
  }
  iVar6 = (int)*param_3;
  iVar12 = iVar9;
  if (iVar9 < 0) {
    iVar12 = -iVar9;
  }
  iVar7 = iVar6;
  if (iVar6 < 0) {
    iVar7 = -iVar6;
  }
  if (iVar5 < iVar7) {
    *param_3 = (short)((iVar6 << 7) / 200);
  }
  iVar7 = (int)param_3[1];
  iVar6 = iVar7;
  if (iVar7 < 0) {
    iVar6 = -iVar7;
  }
  if (0 < iVar6) {
    param_3[1] = (short)((iVar7 << 7) / 200);
  }
  iVar7 = (int)param_3[2];
  iVar6 = iVar7;
  if (iVar7 < 0) {
    iVar6 = -iVar7;
  }
  if (iVar12 < iVar6) {
    param_3[2] = (short)((iVar7 << 7) / 200);
  }
  iVar7 = (int)param_3[3];
  iVar6 = iVar11;
  if (iVar11 < 0) {
    iVar6 = -iVar11;
  }
  iVar8 = iVar7;
  if (iVar7 < 0) {
    iVar8 = -iVar7;
  }
  if (iVar6 < iVar8) {
    param_3[3] = (short)((iVar7 * 0x80) / 0x8c);
  }
  iVar6 = *param_5 - iVar9;
  if (iVar6 < 0) {
    iVar6 = iVar9 - *param_5;
  }
  iVar7 = (iVar6 >> 2) + 2;
  iVar6 = param_5[1] - iVar10;
  if (iVar6 < 0) {
    iVar6 = iVar10 - param_5[1];
  }
  iVar8 = (iVar6 >> 2) + 2;
  iVar6 = (int)param_5[2];
  if (iVar6 < 0) {
    iVar6 = -iVar6;
  }
  iVar6 = (iVar6 >> 2) + 2;
  if (iVar9 < *param_5) {
    *param_5 = *param_5 - (short)iVar7;
  }
  if (*param_5 < iVar9) {
    *param_5 = *param_5 + (short)iVar7;
  }
  if (iVar10 < param_5[1]) {
    param_5[1] = param_5[1] - (short)iVar8;
  }
  if (param_5[1] < iVar10) {
    param_5[1] = param_5[1] + (short)iVar8;
  }
  sVar2 = (short)iVar6;
  if (0 < param_5[2]) {
    param_5[2] = param_5[2] - sVar2;
  }
  if (param_5[2] < 0) {
    param_5[2] = param_5[2] + sVar2;
  }
  iVar4 = *param_5 - iVar9;
  if (iVar4 < 0) {
    if (iVar9 - *param_5 < iVar7) {
      *param_5 = (short)iVar9;
    }
  }
  else if (iVar4 < iVar7) {
    *param_5 = (short)iVar9;
  }
  iVar7 = param_5[1] - iVar10;
  if (iVar7 < 0) {
    if (iVar10 - param_5[1] < iVar8) {
      param_5[1] = (short)iVar10;
    }
  }
  else if (iVar7 < iVar8) {
    param_5[1] = (short)iVar10;
  }
  iVar7 = (int)param_5[2];
  if (iVar7 < 0) {
    iVar7 = -iVar7;
  }
  if (iVar7 < iVar6) {
    param_5[2] = 0;
  }
  iVar6 = 0;
  if (iVar11 < -0x800) {
    iVar6 = (iVar11 + 0x800) * -2;
  }
  if (param_5[4] < iVar6) {
    param_5[4] = param_5[4] + 0x80;
  }
  if (iVar6 < param_5[4]) {
    param_5[4] = param_5[4] + -0x80;
  }
  param_5[3] = (short)(param_3[3] + 0x1000 >> 1);
  *param_3 = *param_3 + (short)(iVar10 >> 3);
  param_3[2] = param_3[2] + (short)(iVar9 >> 5);
  param_3[3] = param_3[3] + (short)(iVar11 >> 5);
  if ((int)*param_3 < -iVar5) {
    *param_3 = (short)-iVar5;
  }
  if (iVar5 < *param_3) {
    *param_3 = (short)iVar5;
  }
  if (param_3[1] < 0) {
    param_3[1] = 0;
  }
  if (0 < param_3[1]) {
    param_3[1] = 0;
  }
  if ((int)param_3[2] < -iVar12) {
    param_3[2] = (short)-iVar12;
  }
  if (iVar12 < param_3[2]) {
    param_3[2] = (short)iVar12;
  }
  if (param_3[3] < -0x1000) {
    param_3[3] = -0x1000;
  }
  if (0x1000 < param_3[3]) {
    param_3[3] = 0x1000;
  }
  *(short *)(param_4 + 4) = *param_3;
  *(short *)(param_4 + 6) = param_3[1];
  *(short *)(param_4 + 8) = param_3[2];
  *(short *)(param_4 + 0xe) = param_3[3];
  return;
}



/* 8007599c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_place_on_deck_8007599c(int param_1,int param_2,undefined4 *param_3)

{
  undefined2 uVar1;
  undefined2 *puVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 local_30;
  int local_2c;
  undefined4 local_28;
  undefined4 local_20;
  int local_1c;
  undefined4 local_18;
  
  *(undefined4 *)(param_2 + 0x48) = 0;
  local_30 = *param_3;
  local_2c = param_3[1] + -0x64000;
  local_28 = param_3[2];
  local_20 = *param_3;
  local_1c = param_3[1] + 0x64000;
  local_18 = param_3[2];
  iVar3 = resident_ray_cell_8009a5d0(&local_30,&local_20,param_2 + 0x1c,0x1f800000);
  puVar2 = _DAT_800bd0c0;
  if (iVar3 < 0x7fffffff) {
    *(undefined2 *)(param_2 + 0x14) = *_DAT_800bd0c0;
    *(undefined2 *)(param_2 + 0x16) = puVar2[1];
    uVar1 = puVar2[2];
    *(undefined4 *)(param_2 + 0x2c) = _DAT_800bd0c4;
    *(undefined2 *)(param_2 + 0x18) = uVar1;
  }
  else {
    *(undefined4 *)(param_2 + 0x1c) = *param_3;
    *(undefined4 *)(param_2 + 0x20) = param_3[1];
    *(undefined4 *)(param_2 + 0x24) = param_3[2];
  }
  *(int *)(param_1 + 0xc) = *(int *)(param_2 + 0x20) + -0x42000;
  *(undefined4 *)(param_1 + 8) = *(undefined4 *)(param_2 + 0x1c);
  uVar4 = *(undefined4 *)(param_2 + 0x24);
  *(undefined2 *)(param_1 + 0x18) = 0;
  *(undefined4 *)(param_1 + 0x10) = uVar4;
  uVar1 = *(undefined2 *)((int)param_3 + 0x12);
  *(undefined2 *)(param_1 + 0x1c) = 0;
  *(undefined2 *)(param_1 + 0x1a) = uVar1;
  *(undefined2 *)(param_2 + 0x40) = *(undefined2 *)(param_1 + 0x18);
  *(undefined2 *)(param_2 + 0x42) = *(undefined2 *)(param_1 + 0x1a);
  *(undefined2 *)(param_2 + 0x44) = *(undefined2 *)(param_1 + 0x1c);
  resident_player_view_angles_8006ee38();
  return;
}



/* 80075b04 */
/* upstream candidate. visible returns 1, 0 / invokes gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4
resident_catapult_80075b04(int param_1,int param_2,int param_3,undefined2 *param_4,undefined4 param_5,int param_6)

{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  undefined *puVar4;
  undefined auStack_68 [16];
  undefined2 local_58;
  undefined2 local_56;
  undefined2 local_54;
  MATRIX MStack_50;
  
  puVar4 = auStack_68;
  iVar3 = *(int *)(param_2 + 8);
  if (iVar3 == 1) {
    iVar3 = (*(int *)(param_2 + 0xc) * 0x2000) / 0x5a + -0x1000;
    *(short *)(param_3 + 0xe) = (short)iVar3;
    if (0x1000 < iVar3 * 0x10000 >> 0x10) {
      *(undefined2 *)(param_3 + 0xe) = 0x1000;
    }
    param_4[3] = *(undefined2 *)(param_3 + 0xe);
    iVar2 = *(int *)(param_2 + 0xc) + 1;
    *(int *)(param_2 + 0xc) = iVar2;
    iVar3 = _DAT_800bd094;
    if (0x5a < iVar2) {
      *(undefined4 *)(param_2 + 8) = 2;
      *(undefined4 *)(param_2 + 0xc) = 0;
      if (-1 < *(short *)(iVar3 + 0x52)) {
        resident_voice_release_8002dda8();
      }
      uVar1 = resident_sound_play_8002db4c(0x5c);
      *(undefined2 *)(_DAT_800bd094 + 0x52) = uVar1;
    }
  }
  else if (iVar3 < 2) {
    if (iVar3 == 0) {
      resident_place_on_deck_8007599c(param_1,param_2,param_5);
      *(undefined4 *)(param_2 + 0x48) = 0;
      *(undefined4 *)(param_1 + 0x38) = 0;
      *(undefined4 *)(param_1 + 0x3c) = 0;
      *(undefined4 *)(param_1 + 0x40) = 0;
      *(undefined2 *)(param_2 + 0x30) = 0;
      *(undefined2 *)(param_2 + 0x32) = 0;
      *(undefined2 *)(param_2 + 0x34) = 0;
      *(undefined2 *)(param_2 + 0x38) = 0;
      *(undefined2 *)(param_2 + 0x3a) = 0;
      *(undefined2 *)(param_2 + 0x3c) = 0;
      *(undefined2 *)(param_2 + 0x4c) = 0;
      *(undefined2 *)(param_3 + 4) = 0;
      *(undefined2 *)(param_3 + 6) = 0;
      *(undefined2 *)(param_3 + 8) = 0;
      *(undefined2 *)(param_3 + 10) = 0;
      *(undefined2 *)(param_3 + 0xc) = 0;
      *(undefined2 *)(param_3 + 0xe) = 0xf000;
      *param_4 = 0;
      param_4[1] = 0;
      param_4[2] = 0;
      param_4[3] = 0xf000;
      param_4[4] = 0;
      *(undefined4 *)(param_2 + 0xc) = 0;
      *(undefined4 *)(param_2 + 8) = 1;
    }
  }
  else if (iVar3 == 2) {
    iVar3 = 0x30c;
    if (param_6 == 0) {
      iVar3 = 0x11c;
    }
    *(int *)(param_2 + 0x48) = *(int *)(param_2 + 0x48) + iVar3;
    local_58 = 0;
    local_56 = 0;
    local_54 = (undefined2)iVar3;
    resident_rot_matrix_yxz_80030778(param_1 + 0x18,&MStack_50);
    gte_SetRotMatrix(&MStack_50);
    gte_ldv0((SVECTOR *)(puVar4 + 0x10));
    gte_rtv0();
    gte_stlvnl((VECTOR *)(puVar4 + 0x38));
    *(int *)(param_1 + 0x38) = *(int *)(param_1 + 0x38) + *(int *)(puVar4 + 0x38);
    *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + *(int *)(puVar4 + 0x3c);
    iVar3 = *(int *)(puVar4 + 0x40);
    *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + *(int *)(param_1 + 0x38);
    *(int *)(param_1 + 0x40) = *(int *)(param_1 + 0x40) + iVar3;
    *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + *(int *)(param_1 + 0x3c);
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + *(int *)(param_1 + 0x40);
    iVar3 = _DAT_800bd094;
    if (0xf000 < *(int *)(param_2 + 0x48)) {
      *(undefined4 *)(param_2 + 8) = 3;
      *(undefined4 *)(param_2 + 0xc) = 0;
      if (-1 < *(short *)(iVar3 + 0x52)) {
        resident_voice_release_8002dda8();
      }
    }
  }
  else if (iVar3 == 3) {
    return 1;
  }
  resident_player_view_angles_8006ee38(param_1,param_2);
  return 0;
}



/* 80075e08 */
/* upstream candidate. invokes gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


void resident_runway_start_80075e08(int param_1,int param_2,int param_3,undefined2 *param_4,undefined4 param_5,
                 int param_6)

{
  undefined2 uVar1;
  int iVar2;
  undefined *puVar3;
  undefined auStack_68 [16];
  undefined2 local_58;
  undefined2 local_56;
  undefined2 local_54;
  MATRIX MStack_50;
  
  puVar3 = auStack_68;
  resident_place_on_deck_8007599c(param_1,param_2,param_5);
  *(undefined2 *)(param_2 + 0x30) = 0;
  *(undefined2 *)(param_2 + 0x32) = 0;
  *(undefined2 *)(param_2 + 0x34) = 0;
  *(undefined2 *)(param_2 + 0x38) = 0;
  *(undefined2 *)(param_2 + 0x3a) = 0;
  *(undefined2 *)(param_2 + 0x3c) = 0;
  *(undefined2 *)(param_2 + 0x4c) = 0x1000;
  *(undefined2 *)(param_3 + 4) = 0;
  *(undefined2 *)(param_3 + 6) = 0;
  *(undefined2 *)(param_3 + 8) = 0;
  *(undefined2 *)(param_3 + 10) = 0;
  *(undefined2 *)(param_3 + 0xc) = 0;
  *(undefined2 *)(param_3 + 0xe) = 0x1000;
  param_4[3] = 0x1000;
  *param_4 = 0;
  param_4[1] = 0;
  param_4[2] = 0;
  param_4[4] = 0;
  *(undefined4 *)(param_2 + 0x48) = 0x20000;
  *(undefined4 *)(param_2 + 0xc) = 0;
  local_58 = 0;
  local_56 = 0;
  local_54 = 0x1000;
  resident_rot_matrix_yxz_80030778(param_1 + 0x18,&MStack_50);
  gte_SetRotMatrix(&MStack_50);
  gte_ldv0((SVECTOR *)(puVar3 + 0x10));
  gte_rtv0();
  gte_stlvnl((VECTOR *)(puVar3 + 0x38));
  iVar2 = *(int *)(puVar3 + 0x38);
  *(int *)(puVar3 + 0x38) = iVar2 << 5;
  *(int *)(puVar3 + 0x3c) = *(int *)(puVar3 + 0x3c) << 5;
  *(int *)(puVar3 + 0x40) = *(int *)(puVar3 + 0x40) << 5;
  *(int *)(param_1 + 0x38) = iVar2 << 5;
  *(undefined4 *)(param_1 + 0x3c) = *(undefined4 *)(puVar3 + 0x3c);
  *(undefined4 *)(param_1 + 0x40) = *(undefined4 *)(puVar3 + 0x40);
  if (param_6 == 0) {
    *(undefined2 *)(puVar3 + 0x12) = 0xf254;
    uVar1 = 13000;
  }
  else {
    *(undefined2 *)(puVar3 + 0x12) = 0xf830;
    uVar1 = 5000;
  }
  *(undefined2 *)(puVar3 + 0x10) = 0;
  *(undefined2 *)(puVar3 + 0x14) = uVar1;
  gte_ldv0((SVECTOR *)(puVar3 + 0x10));
  gte_rtv0();
  gte_stlvnl((VECTOR *)(puVar3 + 0x38));
  iVar2 = *(int *)(puVar3 + 0x38);
  *(int *)(puVar3 + 0x38) = iVar2 * 0x1000;
  *(int *)(puVar3 + 0x3c) = *(int *)(puVar3 + 0x3c) << 0xc;
  *(int *)(puVar3 + 0x40) = *(int *)(puVar3 + 0x40) << 0xc;
  *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + iVar2 * 0x1000;
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + *(int *)(puVar3 + 0x3c);
  *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + *(int *)(puVar3 + 0x40);
  resident_player_view_angles_8006ee38(param_1,param_2);
  return;
}



/* 8007601c */
/* upstream candidate. Purpose unresolved */


void resident_ending_climb_8007601c(int param_1,uint *param_2)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  
  if (param_2[2] == 0) {
    if (param_2[1] != 0x4000000) {
      return;
    }
    param_2[2] = 1;
    uVar3 = 0x10;
    param_2[3] = 0;
    *(undefined2 *)((int)param_2 + 0x4e) = 0;
    *(undefined2 *)(param_2 + 0x14) = 0;
  }
  else {
    if (param_2[2] != 1) {
      return;
    }
    uVar3 = param_2[3];
    if (300 < (int)uVar3) {
      uVar3 = 300;
    }
    iVar2 = (int)(uVar3 * 0x1400) / 300;
    iVar4 = iVar2 * 0x40;
    *(int *)(param_1 + 0x3c) = (int)(*(int *)(param_1 + 0x3c) * (uVar3 - 300)) / 300;
    *(int *)(param_1 + 0x40) = (int)(*(int *)(param_1 + 0x40) * (uVar3 - 300)) / 300;
    if (*(int *)(param_1 + 0xc) < 0xea60000) {
      *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + (iVar4 >> 1);
      *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + iVar2 * 0x80;
    }
    else {
      *(undefined4 *)(param_1 + 0xc) = 0xea60000;
    }
    uVar5 = *(undefined4 *)(param_1 + 0x38);
    uVar6 = *(undefined4 *)(param_1 + 0x3c);
    uVar7 = *(undefined4 *)(param_1 + 0x40);
    uVar8 = *(undefined4 *)(param_1 + 0x44);
    *(int *)(param_1 + 0x3c) = iVar4;
    resident_player_view_angles_8006ee38(param_1,param_2);
    iVar2 = resident_length3_80083f40(-*(int *)(param_1 + 0x38) >> 6,-*(int *)(param_1 + 0x3c) >> 6,
                         -*(int *)(param_1 + 0x40) >> 6);
    param_2[0x12] = iVar2 << 6;
    *(undefined4 *)(param_1 + 0x38) = uVar5;
    *(undefined4 *)(param_1 + 0x3c) = uVar6;
    *(undefined4 *)(param_1 + 0x40) = uVar7;
    *(undefined4 *)(param_1 + 0x44) = uVar8;
    param_2[3] = param_2[3] + 1;
    if (*(int *)(param_1 + 0xc) < 1) {
      return;
    }
    sVar1 = *(short *)((int)param_2 + 0x4e) + 1;
    *(short *)((int)param_2 + 0x4e) = sVar1;
    if ((300 < sVar1) && (param_2[1] == 0x4000000)) {
      *(undefined2 *)(param_1 + 0x4e) = 0xffff;
      return;
    }
    if (*(short *)((int)param_2 + 0x4e) < 0x1f) {
      return;
    }
    if (param_2[1] != 0x8000000) {
      return;
    }
    uVar3 = *param_2 | 0x200;
  }
  *param_2 = uVar3;
  return;
}



/* 80076274 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_player_mode_flying_80076274(void)

{
  undefined4 *puVar1;
  
  puVar1 = _DAT_800bd094;
  *_DAT_800bd094 = 1;
  puVar1[1] = 1;
  puVar1[2] = 0;
  return;
}



/* 80076290 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_player_mode_80076290_80076290(void)

{
  undefined4 *puVar1;
  
  puVar1 = _DAT_800bd094;
  *_DAT_800bd094 = 1;
  puVar1[1] = 0x1000000;
  puVar1[2] = 0;
  return;
}



/* 800762b0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_player_mode_800762B0_800762b0(void)

{
  undefined4 *puVar1;
  
  puVar1 = _DAT_800bd094;
  *_DAT_800bd094 = 1;
  puVar1[1] = 0x2000000;
  puVar1[2] = 0;
  return;
}



/* 800762d0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_player_mode_800762D0_800762d0(void)

{
  undefined4 *puVar1;
  
  puVar1 = _DAT_800bd094;
  *_DAT_800bd094 = 0x800;
  puVar1[1] = 4;
  puVar1[2] = 0;
  return;
}



/* 800762f0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_player_mode_hold_800762f0(int param_1)

{
  uint *puVar1;
  uint uVar2;
  
  puVar1 = _DAT_800bd094;
  if (param_1 == 0) {
    uVar2 = *_DAT_800bd094;
    _DAT_800bd094[1] = 0x400000;
  }
  else {
    uVar2 = *_DAT_800bd094;
    _DAT_800bd094[1] = 2;
  }
  puVar1[2] = 0;
  *puVar1 = uVar2 | 0x40;
  return;
}



/* 80076338 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_player_mode_level_80076338(void)

{
  uint *puVar1;
  uint uVar2;
  
  puVar1 = _DAT_800bd094;
  uVar2 = *_DAT_800bd094;
  _DAT_800bd094[1] = 0x200000;
  puVar1[2] = 0;
  *puVar1 = uVar2 | 0x40;
  return;
}



/* 80076360 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_player_mode_end_80076360(int param_1)

{
  uint *puVar1;
  uint uVar2;
  
  puVar1 = _DAT_800bd094;
  if (param_1 == 0) {
    *_DAT_800bd094 = 0x10;
    puVar1[1] = 0x4000000;
    puVar1[2] = 0;
    *(undefined2 *)((int)puVar1 + 0x4e) = 0;
    *(undefined2 *)(puVar1 + 0x14) = 0;
    return;
  }
  if (param_1 == 1) {
    uVar2 = *_DAT_800bd094;
    _DAT_800bd094[1] = 0x8000000;
    *puVar1 = uVar2 | 0x40;
    return;
  }
  _DAT_800bd094[1] = 0x10000000;
  return;
}



/* 800763cc */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_player_out_800763cc(void)

{
  uint *puVar1;
  uint uVar2;
  
  puVar1 = _DAT_800bd094;
  uVar2 = *_DAT_800bd094;
  _DAT_800bd094[1] = 0x100000;
  puVar1[2] = 0;
  *puVar1 = uVar2 | 0x1000;
  resident_engine_voices_stop_800301a8();
  return;
}



/* 800763d4 */
/* unresolved. Purpose unresolved */


void resident_entry_800763d4(void)

{
  uint *in_v0;
  
  in_v0[1] = 0x100000;
  in_v0[2] = 0;
  *in_v0 = *in_v0 | 0x1000;
  resident_engine_voices_stop_800301a8();
  return;
}



/* 80076408 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_player_mode_idle_80076408(void)

{
  undefined4 *puVar1;
  
  puVar1 = _DAT_800bd094;
  *_DAT_800bd094 = 0x20;
  puVar1[1] = 0x20000000;
  puVar1[2] = 0;
  return;
}



/* 80076428 */
/* upstream candidate. visible returns 0 */


undefined4 resident_landing_check_80076428(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar2 = (int)*(short *)(param_1 + 5);
  if ((*(short *)(param_1 + 4) < 0x2ab) && (-0x16d < *(short *)(param_1 + 4))) {
    if (iVar2 < 0) {
      iVar2 = -iVar2;
    }
    if (iVar2 < 0x556) {
      iVar2 = *param_1;
      iVar3 = param_1[2];
      uVar4 = 1;
      if ((((*(int *)(param_2 + 0x28) <= iVar2) &&
           (iVar2 <= *(int *)(param_2 + 0x28) + *(int *)(param_2 + 0x30))) &&
          (*(int *)(param_2 + 0x2c) <= iVar3)) &&
         ((iVar3 <= *(int *)(param_2 + 0x2c) + *(int *)(param_2 + 0x34) &&
          (param_1[1] <= *(int *)(param_2 + 4))))) {
        if (iVar2 < *(int *)(param_2 + 0x18)) {
          uVar4 = 2;
        }
        if (*(int *)(param_2 + 0x18) + *(int *)(param_2 + 0x20) < iVar2) {
          uVar4 = 2;
        }
        if (iVar3 < *(int *)(param_2 + 0x1c)) {
          uVar4 = 2;
        }
        if (*(int *)(param_2 + 0x1c) + *(int *)(param_2 + 0x24) < iVar3) {
          uVar4 = 2;
        }
        iVar2 = (int)*(short *)((int)param_1 + 0x12);
        iVar3 = (int)*(short *)(param_2 + 0x12);
        if (iVar3 - iVar2 < 0x2000) {
          iVar2 = iVar2 + -0x4000;
        }
        if (0x2000 < iVar3 - iVar2) {
          iVar2 = iVar2 + 0x4000;
        }
        iVar1 = iVar3 - iVar2;
        if (iVar1 < 0) {
          iVar1 = iVar2 - iVar3;
        }
        if (0x2aa < iVar1) {
          uVar4 = 2;
        }
        return uVar4;
      }
    }
  }
  return 0;
}



/* 800765b0 */
/* upstream candidate. invokes gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


void resident_relative_state_800765b0(int *param_1,int *param_2,int *param_3,int *param_4,int *param_5)

{
  int iVar1;
  int iVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  MATRIX *r0;
  undefined *puVar9;
  undefined auStack_a0 [16];
  MATRIX MStack_90;
  MATRIX MStack_70;
  undefined2 local_50;
  undefined2 local_4e;
  undefined2 local_4c;
  undefined2 local_48;
  undefined2 local_46;
  undefined2 local_44;
  
  puVar9 = auStack_a0;
  iVar7 = (int)*(short *)(param_3 + 4);
  iVar4 = (int)*(short *)((int)param_3 + 0x12);
  iVar6 = (int)*(short *)(param_3 + 5);
  if (*(short *)(param_1 + 4) - iVar7 < 0x2000) {
    iVar7 = iVar7 + -0x4000;
  }
  if (0x2000 < *(short *)(param_1 + 4) - iVar7) {
    iVar7 = iVar7 + 0x4000;
  }
  if (*(short *)((int)param_1 + 0x12) - iVar4 < 0x2000) {
    iVar4 = iVar4 + -0x4000;
  }
  sVar3 = (short)iVar4;
  if (0x2000 < *(short *)((int)param_1 + 0x12) - iVar4) {
    sVar3 = sVar3 + 0x4000;
  }
  if (*(short *)(param_1 + 5) - iVar6 < 0x2000) {
    iVar6 = iVar6 + -0x4000;
  }
  if (0x2000 < *(short *)(param_1 + 5) - iVar6) {
    iVar6 = iVar6 + 0x4000;
  }
  *(short *)(param_5 + 0xd) = (short)iVar7 - *(short *)(param_1 + 4);
  *(short *)((int)param_5 + 0x36) = sVar3 - *(short *)((int)param_1 + 0x12);
  *(short *)(param_5 + 0xe) = (short)iVar6 - *(short *)(param_1 + 5);
  resident_rot_matrix_yxz_80030778(param_1 + 4,&MStack_90);
  r0 = &MStack_70;
  resident_rot_matrix_yxz_80030778(param_3 + 4,r0);
  local_50 = (undefined2)(*param_2 >> 6);
  local_4e = (undefined2)(param_2[1] >> 6);
  local_4c = (undefined2)(param_2[2] >> 6);
  local_48 = (undefined2)(*param_4 >> 6);
  local_46 = (undefined2)(param_4[1] >> 6);
  local_44 = (undefined2)(param_4[2] >> 6);
  gte_SetRotMatrix(&MStack_90);
  gte_ldv0((SVECTOR *)(puVar9 + 0x50));
  gte_rtv0();
  gte_stlvnl((VECTOR *)(puVar9 + 0x60));
  gte_SetRotMatrix(r0);
  gte_ldv0((SVECTOR *)(puVar9 + 0x58));
  gte_rtv0();
  gte_stlvnl((VECTOR *)(puVar9 + 0x70));
  iVar7 = param_3[2];
  iVar1 = param_1[2];
  iVar8 = (*param_3 - *param_1 >> 6) + (*(int *)(puVar9 + 0x70) - *(int *)(puVar9 + 0x60));
  iVar4 = *(int *)(puVar9 + 0x78);
  iVar5 = (param_3[1] - param_1[1] >> 6) + (*(int *)(puVar9 + 0x74) - *(int *)(puVar9 + 100));
  iVar2 = *(int *)(puVar9 + 0x68);
  iVar6 = iVar5 >> 6;
  param_5[10] = iVar5 * 0x40;
  iVar4 = (iVar7 - iVar1 >> 6) + (iVar4 - iVar2);
  iVar1 = iVar8 >> 6;
  iVar7 = iVar4 >> 6;
  param_5[9] = iVar8 * 0x40;
  param_5[0xb] = iVar4 * 0x40;
  *param_5 = *(int *)(puVar9 + 0x60) * 0x40 + *param_1;
  param_5[1] = *(int *)(puVar9 + 100) * 0x40 + param_1[1];
  param_5[2] = *(int *)(puVar9 + 0x68) * 0x40 + param_1[2];
  *param_5 = *(int *)(puVar9 + 0x60) * 0x40 + *param_1;
  param_5[1] = *(int *)(puVar9 + 100) * 0x40 + param_1[1];
  iVar4 = iVar1;
  if (iVar1 < 0) {
    iVar4 = -iVar1;
  }
  param_5[2] = *(int *)(puVar9 + 0x68) * 0x40 + param_1[2];
  if (iVar6 < 0) {
    iVar6 = -iVar6;
  }
  if (iVar7 < 0) {
    iVar7 = -iVar7;
  }
  iVar2 = 0x10000;
  if (iVar4 + iVar6 + iVar7 < 0xb001) {
    iVar2 = resident_length3_80083f40(iVar1);
  }
  param_5[8] = iVar2;
  return;
}



/* 80076924 */
/* upstream candidate. Purpose unresolved */


bool resident_refuel_window_80076924(int param_1,int *param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  resident_relative_state_800765b0(*(int *)(*param_2 * 4 + iGp000002e8) + 8,param_2 + 1,param_1 + 8,param_3,param_4);
  iVar5 = (int)*(short *)(param_4 + 0x34);
  iVar1 = (int)*(short *)(param_4 + 0x36);
  if (iVar5 < 0) {
    iVar5 = -iVar5;
  }
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  iVar2 = (int)*(short *)(param_4 + 0x38);
  if (iVar2 < 0) {
    iVar2 = -iVar2;
  }
  iVar3 = *(int *)(param_4 + 0x24);
  if (iVar3 < 0) {
    iVar3 = -iVar3;
  }
  iVar6 = *(int *)(param_4 + 0x28);
  if (iVar6 < 0) {
    iVar6 = -iVar6;
  }
  iVar4 = *(int *)(param_4 + 0x2c);
  if (iVar4 < 0) {
    iVar4 = -iVar4;
  }
  return iVar4 < 0x96001 &&
         (iVar6 < 0x50001 &&
         (iVar3 < 0x32001 && (iVar2 < 0x16d && (iVar1 < 0x16d && iVar5 < 0x16d))));
}



/* 80076a38 */
/* upstream candidate. Purpose unresolved */


bool resident_off_deck_80076a38(int *param_1,int param_2)

{
  return param_1[1] - *(int *)(param_2 + 4) < -0x64000 ||
         (*(int *)(param_2 + 0x1c) + *(int *)(param_2 + 0x24) < param_1[2] ||
         (param_1[2] < *(int *)(param_2 + 0x1c) ||
         (*(int *)(param_2 + 0x18) + *(int *)(param_2 + 0x20) < *param_1 ||
         *param_1 < *(int *)(param_2 + 0x18))));
}



/* 80076ac0 */
/* upstream candidate. Purpose unresolved */


bool resident_on_deck_80076ac0(int param_1)

{
  int iVar1;
  int iVar2;
  
  if (*(int *)(param_1 + 4) < 0) {
    return false;
  }
  iVar2 = (int)*(short *)(param_1 + 0x14);
  iVar1 = *(short *)(param_1 + 0x10) + -0x71c;
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  if (iVar1 < 0xe4) {
    if (iVar2 < 0) {
      iVar2 = -iVar2;
    }
    return iVar2 < 0x1c8;
  }
  return false;
}



/* 80076b18 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_player_mode_from_carrier_80076b18(int param_1,int param_2)

{
  uint *puVar1;
  uint uVar2;
  uint local_18 [4];
  undefined4 local_8;
  undefined4 local_4;
  
  param_1 = param_2 * 2 + param_1;
  local_18[0] = DAT_800246e0;
  local_18[1] = DAT_800246e4;
  local_18[2] = DAT_800246e8;
  local_18[3] = DAT_800246ec;
  local_8 = DAT_800246f0;
  local_4 = DAT_800246f4;
  uVar2 = local_18[param_1];
  if (uVar2 == 8) {
    *_DAT_800bd094 = 4;
    uVar2 = local_18[param_1];
  }
  if (uVar2 == 0x10) {
    *_DAT_800bd094 = *_DAT_800bd094 | 0x40;
  }
  else if ((uVar2 == 0x20) || (uVar2 == 0x40)) {
    *_DAT_800bd094 = *_DAT_800bd094 & 0xffffffbf | 0x200;
  }
  *puGp0000052c = *puGp000002a4;
  puGp0000052c[1] = puGp000002a4[1];
  puGp0000052c[2] = puGp000002a4[2];
  *(undefined2 *)(puGp0000052c + 4) = *(undefined2 *)(puGp000002a4 + 4);
  *(undefined2 *)((int)puGp0000052c + 0x12) = *(undefined2 *)((int)puGp000002a4 + 0x12);
  puVar1 = _DAT_800bd094;
  *(undefined2 *)(puGp0000052c + 5) = *(undefined2 *)(puGp000002a4 + 5);
  uVar2 = local_18[param_1];
  puVar1[2] = 0;
  puVar1[1] = uVar2;
  return;
}



/* 80076c54 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_player_mode_from_refuel_80076c54(int param_1,int param_2)

{
  uint *puVar1;
  uint uVar2;
  uint local_20 [4];
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  param_1 = param_2 * 2 + param_1;
  local_20[0] = DAT_800246f8;
  local_20[1] = DAT_800246fc;
  local_20[2] = DAT_80024700;
  local_20[3] = DAT_80024704;
  local_10 = DAT_80024708;
  local_c = DAT_8002470c;
  local_8 = DAT_80024710;
  local_4 = DAT_80024714;
  uVar2 = local_20[param_1];
  if (uVar2 == 0x100) {
    *_DAT_800bd094 = 8;
    uVar2 = local_20[param_1];
  }
  if (((uVar2 == 0x200) || (uVar2 == 0x400)) || (uVar2 == 0x1000)) {
    *_DAT_800bd094 = *_DAT_800bd094 | 0x40;
LAB_80076d34:
    if (local_20[param_1] != 0x800) goto LAB_80076d4c;
  }
  else {
    if (uVar2 == 0x800) {
      *_DAT_800bd094 = *_DAT_800bd094 & 0xffffffbf;
      goto LAB_80076d34;
    }
LAB_80076d4c:
    if (local_20[param_1] != 0x1000) goto LAB_80076d7c;
  }
  *_DAT_800bd094 = *_DAT_800bd094 | 0x200;
LAB_80076d7c:
  puVar1 = _DAT_800bd094;
  *puGp0000052c = 0;
  puGp0000052c[1] = 0;
  puGp0000052c[2] = 0;
  *(undefined2 *)(puGp0000052c + 4) = 0;
  *(undefined2 *)((int)puGp0000052c + 0x12) = 0;
  *(undefined2 *)(puGp0000052c + 5) = 0;
  uVar2 = local_20[param_1];
  puVar1[2] = 0;
  puVar1[1] = uVar2;
  return;
}



/* 80076dbc */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_player_mode_80076DBC_80076dbc(void)

{
  undefined4 *puVar1;
  int iVar2;
  
  iVar2 = _DAT_800bd098;
  puVar1 = _DAT_800bd094;
  _DAT_800bd094[4] = 0;
  *(undefined4 *)(iVar2 + 0x24) = 0;
  *puVar1 = 0x400;
  puVar1[1] = 0x2000;
  puVar1[2] = 0;
  return;
}



/* 80076dec */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_player_mode_from_launch_80076dec(int param_1,int param_2)

{
  short sVar1;
  uint uVar2;
  uint *puVar3;
  uint local_20 [4];
  undefined4 local_10;
  undefined4 local_c;
  
  param_1 = param_2 * 2 + param_1;
  local_20[0] = DAT_80024718;
  local_20[1] = DAT_8002471c;
  local_20[2] = DAT_80024720;
  local_20[3] = DAT_80024724;
  local_10 = DAT_80024728;
  local_c = DAT_8002472c;
  if ((local_20[param_1] == 0x4000) || (local_20[param_1] == 0x8000)) {
    *(undefined2 *)((int)_DAT_800bd094 + 0x52) = 0xffff;
  }
  puVar3 = _DAT_800bd094;
  *_DAT_800bd094 = 2;
  if (local_20[param_1] == 0x10000) {
    sVar1 = *(short *)((int)puVar3 + 0x52);
    uVar2 = 0x42;
  }
  else {
    if (local_20[param_1] != 4) goto LAB_80076ed8;
    resident_player_mode_flying_80076274();
    sVar1 = *(short *)((int)_DAT_800bd094 + 0x52);
    uVar2 = *_DAT_800bd094 | 0x280;
    puVar3 = _DAT_800bd094;
  }
  *puVar3 = uVar2;
  if (-1 < sVar1) {
    resident_voice_release_8002dda8();
  }
LAB_80076ed8:
  puVar3 = _DAT_800bd094;
  _DAT_800bd094[1] = local_20[param_1];
  puVar3[2] = 0;
  return;
}



/* 80076f04 */
/* upstream candidate. switch dispatch */


void resident_player_mode_first_stage_80076f04(void)

{
  undefined4 uVar1;
  
  switch(uGp000002a0) {
  case 0:
    uVar1 = 0;
    break;
  case 1:
    uVar1 = 1;
    break;
  case 2:
    uVar1 = 0;
    goto LAB_80076f60;
  case 3:
    uVar1 = 1;
LAB_80076f60:
    resident_player_mode_from_refuel_80076c54(uVar1,0);
    return;
  case 4:
    resident_player_mode_end_80076360(0);
    return;
  case 5:
    uVar1 = 0;
    goto LAB_80076f8c;
  case 6:
    uVar1 = 1;
LAB_80076f8c:
    resident_player_mode_from_launch_80076dec(uVar1,0);
    return;
  default:
    return;
  }
  resident_player_mode_from_carrier_80076b18(uVar1,0);
  return;
}



/* 80076f08 */
/* unresolved. switch dispatch */


void resident_entry_80076f08(void)

{
  undefined4 in_v1;
  undefined4 uVar1;
  
  switch(in_v1) {
  case 0:
    uVar1 = 0;
    break;
  case 1:
    uVar1 = 1;
    break;
  case 2:
    uVar1 = 0;
    goto LAB_80076f60;
  case 3:
    uVar1 = 1;
LAB_80076f60:
    resident_player_mode_from_refuel_80076c54(uVar1,0);
    return;
  case 4:
    resident_player_mode_end_80076360(0);
    return;
  case 5:
    uVar1 = 0;
    goto LAB_80076f8c;
  case 6:
    uVar1 = 1;
LAB_80076f8c:
    resident_player_mode_from_launch_80076dec(uVar1,0);
    return;
  default:
    return;
  }
  resident_player_mode_from_carrier_80076b18(uVar1,0);
  return;
}



/* 80076fa4 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_zone_penalty_80076fa4(void)

{
  if ((*_DAT_800bd094 & 0x7000) == 0) {
    *(short *)(*piGp000002e8 + 0x4e) = *(short *)(*piGp000002e8 + 0x4e) + -1;
    resident_hud_alert_damage_80029588();
    resident_rumble_add_8006cb44(2);
  }
  return;
}



/* 80076fac */
/* unresolved. Purpose unresolved */


void resident_entry_80076fac(void)

{
  uint *in_v0;
  
  if ((*in_v0 & 0x7000) == 0) {
    *(short *)(*piGp000002e8 + 0x4e) = *(short *)(*piGp000002e8 + 0x4e) + -1;
    resident_hud_alert_damage_80029588();
    resident_rumble_add_8006cb44(2);
  }
  return;
}



/* 80077004 */
/* upstream candidate. invokes memset */


void resident_cam_debug_free_80077004(int *param_1,int *param_2,int *param_3,uint param_4)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  undefined4 local_30;
  undefined4 local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  
  memset((uchar *)&local_30,'\0',8);
  memset((uchar *)&local_28,'\0',0x10);
  iVar3 = (param_4 & 2) << 1;
  if ((param_4 & 0x10) != 0) {
    local_30 = CONCAT22(local_30._2_2_,(short)local_30 + -0x40);
  }
  if ((param_4 & 0x40) != 0) {
    local_30 = CONCAT22(local_30._2_2_,(short)local_30 + 0x40);
  }
  if ((param_4 & 0x20) != 0) {
    local_2c = CONCAT22(local_2c._2_2_,(short)local_2c + 0x40);
  }
  if ((param_4 & 0x80) != 0) {
    local_2c = CONCAT22(local_2c._2_2_,(short)local_2c + -0x40);
  }
  if ((param_4 & 0x200) != 0) {
    local_30 = CONCAT22(local_30._2_2_ + 0x40,(short)local_30);
  }
  if ((param_4 & 0x100) != 0) {
    local_30 = CONCAT22(local_30._2_2_ + -0x40,(short)local_30);
  }
  if ((param_4 & 0x14) == 0x14) {
    local_30 = CONCAT22(local_30._2_2_,(short)local_30 + 0x3c);
  }
  if ((param_4 & 0x44) == 0x44) {
    local_30 = CONCAT22(local_30._2_2_,(short)local_30 + -0x3c);
  }
  if ((param_4 & 0x24) == 0x24) {
    local_2c = CONCAT22(local_2c._2_2_,(short)local_2c + -0x3c);
  }
  if ((param_4 & 0x84) == 0x84) {
    local_2c = CONCAT22(local_2c._2_2_,(short)local_2c + 0x3c);
  }
  if ((param_4 & 0x204) == 0x204) {
    local_30 = CONCAT22(local_30._2_2_ + -0x3c,(short)local_30);
  }
  if ((param_4 & 0x104) == 0x104) {
    local_30 = CONCAT22(local_30._2_2_ + 0x3c,(short)local_30);
  }
  local_2c = CONCAT22(local_2c._2_2_,(short)((int)(short)local_2c << iVar3));
  local_30 = CONCAT22((short)((int)local_30._2_2_ << iVar3),(short)((int)(short)local_30 << iVar3));
  if ((param_4 & 0x1000) != 0) {
    local_20 = local_20 + 0x40000;
  }
  if ((param_4 & 0x4000) != 0) {
    local_20 = local_20 + -0x40000;
  }
  if ((param_4 & 0x8000) != 0) {
    local_28 = local_28 + -0x40000;
  }
  if ((param_4 & 0x2000) != 0) {
    local_28 = local_28 + 0x40000;
  }
  if ((param_4 & 0x400) != 0) {
    local_24 = local_24 + -0x40000;
  }
  if ((param_4 & 0x800) != 0) {
    local_24 = local_24 + 0x40000;
  }
  if ((param_4 & 0x1004) == 0x1004) {
    local_20 = local_20 + -0x3f000;
  }
  if ((param_4 & 0x4004) == 0x4004) {
    local_20 = local_20 + 0x3f000;
  }
  if ((param_4 & 0x8004) == 0x8004) {
    local_28 = local_28 + 0x3f000;
  }
  if ((param_4 & 0x2004) == 0x2004) {
    local_28 = local_28 + -0x3f000;
  }
  if ((param_4 & 0x404) == 0x404) {
    local_24 = local_24 + 0x3f000;
  }
  if ((param_4 & 0x804) == 0x804) {
    local_24 = local_24 + -0x3f000;
  }
  local_28 = local_28 << iVar3;
  local_20 = local_20 << iVar3;
  local_24 = local_24 << iVar3;
  *param_2 = local_28;
  param_2[1] = local_24;
  param_2[2] = local_20;
  param_2[3] = local_1c;
  uVar1 = (int)param_2 + 0x13U & 3;
  puVar2 = (uint *)(((int)param_2 + 0x13U) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | local_30 >> (3 - uVar1) * 8;
  uVar1 = (uint)(param_2 + 4) & 3;
  puVar2 = (uint *)((int)(param_2 + 4) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | local_30 << uVar1 * 8;
  uVar1 = (int)param_2 + 0x17U & 3;
  puVar2 = (uint *)(((int)param_2 + 0x17U) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | local_2c >> (3 - uVar1) * 8;
  uVar1 = (uint)(param_2 + 5) & 3;
  puVar2 = (uint *)((int)(param_2 + 5) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | local_2c << uVar1 * 8;
  resident_attitude_integrate_80030f64(param_1 + 4,param_2 + 4);
  resident_rotate_by_angles_80030ef8(param_2,param_1 + 4,param_3);
  if ((param_4 & 0xc00) == 0xc00) {
    *(undefined2 *)(param_1 + 4) = 0xf000;
    *(undefined2 *)((int)param_1 + 0x12) = 0;
    *(undefined2 *)(param_1 + 5) = 0;
  }
  if ((param_4 & 6) == 6) {
    *(undefined2 *)(param_1 + 4) = 0;
    *(undefined2 *)((int)param_1 + 0x12) = 0;
    *(undefined2 *)(param_1 + 5) = 0;
  }
  *param_1 = *param_1 + *param_3;
  param_1[1] = param_1[1] + param_3[1];
  param_1[2] = param_1[2] + param_3[2];
  return;
}



/* 80077460 */
/* upstream candidate. Purpose unresolved */


void resident_debug_view_text_80077460(undefined4 *param_1)

{
  int iVar1;
  
  iVar1 = resident_debug_text_80027608(0xe6,0xb4,&DAT_800bce24);
  iVar1 = iVar1 + 0xc;
  resident_debug_hex_800277f0(iVar1,0xb4,*param_1,8);
  resident_debug_hex_800277f0(iVar1,0xba,param_1[0x14],8);
  resident_debug_number_800276c8(iVar1,0xc0,(int)param_1[1] >> 0xc,0x207);
  resident_debug_number_800276c8(iVar1,0xc6,(int)param_1[2] >> 0xc,0x207);
  resident_debug_number_800276c8(iVar1,0xcc,(int)param_1[3] >> 0xc,0x207);
  resident_debug_number_800276c8(iVar1,0xd2,(int)*(short *)(param_1 + 5),0x207);
  resident_debug_number_800276c8(iVar1,0xd8,(int)*(short *)((int)param_1 + 0x16),0x207);
  resident_debug_number_800276c8(iVar1,0xde,(int)*(short *)(param_1 + 6),0x207);
  return;
}



/* 8007754c */
/* upstream candidate. invokes gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


void resident_cam_debug_orbit_8007754c(int param_1,uint param_2)

{
  int iVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  undefined *puVar5;
  undefined auStack_60 [16];
  MATRIX MStack_50;
  undefined2 local_30;
  undefined2 local_2e;
  undefined2 local_2c;
  
  puVar5 = auStack_60;
  if (((param_2 & 0x40) != 0) && (*(short *)(param_1 + 0xd4) < 0x1000)) {
    *(short *)(param_1 + 0xd4) = *(short *)(param_1 + 0xd4) + 0x80;
  }
  if (((param_2 & 0x10) != 0) && (-0x1000 < *(short *)(param_1 + 0xd4))) {
    *(short *)(param_1 + 0xd4) = *(short *)(param_1 + 0xd4) + -0x80;
  }
  if ((param_2 & 0x80) != 0) {
    sVar2 = *(short *)(param_1 + 0xd6);
    sVar3 = sVar2 + -0x80;
    *(short *)(param_1 + 0xd6) = sVar3;
    if (sVar3 < -0x2000) {
      *(short *)(param_1 + 0xd6) = sVar2 + 0x3f80;
    }
  }
  if ((param_2 & 0x20) != 0) {
    sVar2 = *(short *)(param_1 + 0xd6);
    sVar3 = sVar2 + 0x80;
    *(short *)(param_1 + 0xd6) = sVar3;
    if (0x2000 < sVar3) {
      *(short *)(param_1 + 0xd6) = sVar2 + -0x3f80;
    }
  }
  if (((param_2 & 0x400) != 0) && (*(int *)(param_1 + 0xe4) < 0x320000)) {
    *(int *)(param_1 + 0xe4) = *(int *)(param_1 + 0xe4) + 0xa000;
  }
  if (((param_2 & 0x800) != 0) && (0 < *(int *)(param_1 + 0xe4))) {
    *(int *)(param_1 + 0xe4) = *(int *)(param_1 + 0xe4) + -0xa000;
  }
  iVar1 = *(int *)(param_1 + 0x34);
  local_30 = 0;
  local_2e = 0;
  sVar2 = *(short *)(param_1 + 0xd4) - *(short *)(iVar1 + 0x10);
  sVar3 = *(short *)(param_1 + 0xd6) - *(short *)(iVar1 + 0x12);
  sVar4 = *(short *)(param_1 + 0xd8) - *(short *)(iVar1 + 0x14);
  local_2c = (undefined2)(-*(int *)(param_1 + 0xe4) >> 7);
  resident_rot_matrix_yxz_80030778(param_1 + 0xd4,&MStack_50);
  gte_SetRotMatrix(&MStack_50);
  gte_ldv0((SVECTOR *)(puVar5 + 0x30));
  gte_rtv0();
  gte_stlvnl((VECTOR *)(puVar5 + 0x38));
  *(int *)(param_1 + 0x38) = *(int *)(puVar5 + 0x38) << 7;
  *(int *)(param_1 + 0x3c) = *(int *)(puVar5 + 0x3c) << 7;
  iVar1 = *(int *)(puVar5 + 0x40);
  *(short *)(param_1 + 0x48) = sVar2;
  *(short *)(param_1 + 0x4a) = sVar3;
  *(short *)(param_1 + 0x4c) = sVar4;
  *(int *)(param_1 + 0x40) = iVar1 << 7;
  return;
}



/* 80077768 */
/* upstream candidate. Purpose unresolved */


void resident_view_projection_80077768(int param_1,undefined4 param_2)

{
  *(short *)(param_1 + 0x24) = (short)param_2;
  resident_set_geom_screen_800a7138(param_2);
  resident_depth_cue_8005e7ec((int)*(short *)(param_1 + 0x28),(int)*(short *)(param_1 + 0x2a),param_2);
  return;
}



/* 800777b0 */
/* upstream candidate. Purpose unresolved */


undefined4 resident_view_fog_800777b0(int param_1,int param_2,int param_3,int param_4,undefined4 param_5)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  if (param_3 < param_2) {
    uVar1 = 0;
  }
  else {
    iVar2 = param_2;
    if (param_2 < 1000) {
      iVar2 = 1000;
    }
    if (0x7c17 < param_2) {
      iVar2 = 0x7c17;
    }
    iVar3 = param_3;
    if (param_3 < 1000) {
      iVar3 = 1000;
    }
    if (0x7c17 < param_3) {
      iVar3 = 0x7c17;
    }
    resident_fog_table_8005eab8(iVar2,iVar3,param_5);
    *(short *)(param_1 + 0x28) = (short)iVar2;
    *(short *)(param_1 + 0x2a) = (short)iVar3;
    if (param_4 == 0) {
      param_4 = (int)*(short *)(param_1 + 0x24);
    }
    resident_view_projection_80077768(param_1,param_4);
    uVar1 = 1;
  }
  return uVar1;
}



/* 8007786c */
/* upstream candidate. body: *param_1 = *param_1 | 0x400; return; */


void resident_view_mark_8007786c(uint *param_1)

{
  *param_1 = *param_1 | 0x400;
  return;
}



/* 80077880 */
/* upstream candidate. Purpose unresolved */


void resident_view_init_80077880(undefined4 *param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
                 short *param_5)

{
  short sVar1;
  undefined4 uVar2;
  
  *(undefined2 *)(param_1 + 7) = 0xff60;
  *(undefined2 *)((int)param_1 + 0x1e) = 0xff88;
  *param_1 = 0;
  *(undefined2 *)(param_1 + 9) = param_2;
  param_1[0x31] = 0;
  param_1[0x32] = 0;
  *(undefined2 *)(param_1 + 8) = 0x140;
  *(undefined2 *)((int)param_1 + 0x22) = 0xf0;
  *(undefined2 *)(param_1 + 10) = param_3;
  *(undefined2 *)((int)param_1 + 0x2a) = param_4;
  *(short *)(param_1 + 0xb) = *param_5 << 6;
  *(short *)((int)param_1 + 0x2e) = param_5[1] << 6;
  sVar1 = param_5[2];
  param_1[2] = 0xffb50000;
  param_1[1] = 0;
  param_1[3] = 0;
  *(undefined2 *)(param_1 + 5) = 0;
  *(undefined2 *)((int)param_1 + 0x16) = 0;
  *(undefined2 *)(param_1 + 6) = 0;
  *(undefined2 *)(param_1 + 0x2d) = 0;
  *(undefined2 *)((int)param_1 + 0xb6) = 0;
  *(undefined2 *)(param_1 + 0x2e) = 0;
  param_1[0x2f] = 0xffffffff;
  param_1[0x30] = 0xffffffff;
  param_1[0x3b] = 0;
  param_1[0x3c] = 0;
  *(undefined2 *)(param_1 + 0x47) = 0;
  *(undefined2 *)((int)param_1 + 0x11e) = 0;
  *(undefined2 *)(param_1 + 0x48) = 0;
  *(short *)(param_1 + 0xc) = sVar1 << 6;
  param_1[0x43] = 0;
  param_1[0x44] = 0;
  param_1[0x45] = 0;
  *(undefined2 *)(param_1 + 0x51) = 0;
  *(undefined2 *)((int)param_1 + 0x146) = 0;
  *(undefined2 *)(param_1 + 0x52) = 0;
  param_1[0x4d] = 0;
  param_1[0x4e] = 0;
  param_1[0x4f] = 0;
  param_1[0x49] = 0;
  param_1[0x4a] = 0;
  param_1[0x4b] = 0;
  param_1[0x53] = 0;
  param_1[0x54] = 0;
  param_1[0x55] = 0;
  *(undefined2 *)(param_1 + 0x57) = 0;
  *(undefined2 *)((int)param_1 + 0x15e) = 0;
  uVar2 = 2;
  if (*(char *)(iGp000002ec + 0x39f) == '\0') {
    uVar2 = 1;
  }
  param_1[0x14] = uVar2;
  resident_view_set_800793c4(param_1,param_1[0x14],*(undefined4 *)(param_1[0x32] * 4 + iGp000002e8));
  return;
}



/* 800779c8 */
/* upstream candidate. Purpose unresolved */


void resident_look_angles_800779c8(undefined4 param_1,int param_2,undefined2 *param_3)

{
  uint *puVar1;
  
  if ((param_2 < 1) || (puVar1 = *(uint **)(param_2 * 4 + iGp000002e8), (*puVar1 & 0x4000) == 0)) {
    *param_3 = 0;
    param_3[1] = 0;
    param_3[2] = 0;
  }
  else {
    resident_aim_angles_800317f0(param_1,puVar1 + 2);
    param_3[2] = 0;
  }
  return;
}



/* 80077a30 */
/* upstream candidate. Purpose unresolved */


void resident_cam_chase_80077a30(uint *param_1)

{
  int iVar1;
  int iVar2;
  uint *puVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  undefined2 uVar7;
  int iVar8;
  undefined2 uVar9;
  int iVar10;
  int iVar11;
  short sStack_10;
  short sStack_e;
  short sStack_c;
  
  uVar5 = 0xffffffff;
  if ((*(uint *)(iGp000002ec + 0x128) & 0x2000) != 0) {
    uVar5 = param_1[0x2f];
  }
  puVar3 = param_1 + 1;
  if ((*param_1 & 0x100) != 0) {
    puVar3 = (uint *)param_1[0xd];
  }
  resident_look_angles_800779c8(puVar3,uVar5,&sStack_10);
  iVar10 = (int)sStack_10;
  iVar8 = (int)sStack_e;
  iVar6 = (int)sStack_c;
  if ((*(uint *)(iGp000002ec + 0x138) & 0x10) != 0) {
    iVar10 = iVar10 - *(int *)(iGp000002ec + 0x14c);
  }
  if ((*(uint *)(iGp000002ec + 0x138) & 0x20) != 0) {
    iVar8 = iVar8 + *(int *)(iGp000002ec + 0x150);
  }
  uVar5 = *(uint *)(iGp000002ec + 0x128);
  if ((uVar5 & 0x100000) != 0) {
    iVar8 = iVar8 + 0x2000;
  }
  if ((uVar5 & 0x10000) != 0) {
    iVar10 = iVar10 + 0x1000;
  }
  if ((uVar5 & 0x20000) != 0) {
    iVar10 = iVar10 + -0x1000;
  }
  if ((uVar5 & 0x40000) != 0) {
    iVar8 = iVar8 + -0x1000;
  }
  if ((uVar5 & 0x80000) != 0) {
    iVar8 = iVar8 + 0x1000;
  }
  if (*(short *)((int)param_1 + 0xb6) - iVar8 < -0x2000) {
    *(short *)((int)param_1 + 0xb6) = *(short *)((int)param_1 + 0xb6) + 0x4000;
  }
  if (0x2000 < *(short *)((int)param_1 + 0xb6) - iVar8) {
    *(short *)((int)param_1 + 0xb6) = *(short *)((int)param_1 + 0xb6) + -0x4000;
  }
  uVar9 = (undefined2)iVar10;
  uVar7 = (undefined2)iVar8;
  if (((*(uint *)(iGp000002ec + 300) & 0x100000) == 0) &&
     ((*(uint *)(iGp000002ec + 0x134) & 0x100000) == 0)) {
    iVar1 = *(short *)(param_1 + 0x2d) - iVar10;
    if (iVar1 < 0) {
      iVar1 = iVar10 - *(short *)(param_1 + 0x2d);
    }
    iVar4 = (iVar1 >> 2) + 2;
    iVar1 = *(short *)((int)param_1 + 0xb6) - iVar8;
    if (iVar1 < 0) {
      iVar1 = iVar8 - *(short *)((int)param_1 + 0xb6);
    }
    iVar11 = (iVar1 >> 2) + 2;
    iVar1 = *(short *)(param_1 + 0x2e) - iVar6;
    if (iVar1 < 0) {
      iVar1 = iVar6 - *(short *)(param_1 + 0x2e);
    }
    iVar1 = (iVar1 >> 2) + 2;
    if (*(short *)(param_1 + 0x2d) < iVar10) {
      *(short *)(param_1 + 0x2d) = *(short *)(param_1 + 0x2d) + (short)iVar4;
    }
    if (iVar10 < *(short *)(param_1 + 0x2d)) {
      *(short *)(param_1 + 0x2d) = *(short *)(param_1 + 0x2d) - (short)iVar4;
    }
    if (*(short *)((int)param_1 + 0xb6) < iVar8) {
      *(short *)((int)param_1 + 0xb6) = *(short *)((int)param_1 + 0xb6) + (short)iVar11;
    }
    if (iVar8 < *(short *)((int)param_1 + 0xb6)) {
      *(short *)((int)param_1 + 0xb6) = *(short *)((int)param_1 + 0xb6) - (short)iVar11;
    }
    if (*(short *)(param_1 + 0x2e) < iVar6) {
      *(short *)(param_1 + 0x2e) = *(short *)(param_1 + 0x2e) + (short)iVar1;
    }
    if (iVar6 < *(short *)(param_1 + 0x2e)) {
      *(short *)(param_1 + 0x2e) = *(short *)(param_1 + 0x2e) - (short)iVar1;
    }
    iVar2 = *(short *)(param_1 + 0x2d) - iVar10;
    if (iVar2 < 0) {
      if (iVar10 - *(short *)(param_1 + 0x2d) < iVar4) {
        *(undefined2 *)(param_1 + 0x2d) = uVar9;
      }
    }
    else if (iVar2 < iVar4) {
      *(undefined2 *)(param_1 + 0x2d) = uVar9;
    }
    iVar10 = *(short *)((int)param_1 + 0xb6) - iVar8;
    if (iVar10 < 0) {
      if (iVar8 - *(short *)((int)param_1 + 0xb6) < iVar11) {
        *(undefined2 *)((int)param_1 + 0xb6) = uVar7;
      }
    }
    else if (iVar10 < iVar11) {
      *(undefined2 *)((int)param_1 + 0xb6) = uVar7;
    }
    iVar8 = *(short *)(param_1 + 0x2e) - iVar6;
    if (iVar8 < 0) {
      if (iVar6 - *(short *)(param_1 + 0x2e) < iVar1) {
        *(short *)(param_1 + 0x2e) = sStack_c;
      }
    }
    else if (iVar8 < iVar1) {
      *(short *)(param_1 + 0x2e) = sStack_c;
    }
  }
  else {
    *(undefined2 *)(param_1 + 0x2d) = uVar9;
    *(undefined2 *)((int)param_1 + 0xb6) = uVar7;
    *(short *)(param_1 + 0x2e) = sStack_c;
    resident_view_mark_8007786c(param_1);
  }
  if ((*param_1 & 0x100) == 0) {
    resident_attitude_integrate_to_800313a8(param_1 + 5,param_1 + 0x2d,&sStack_10);
    sStack_10 = sStack_10 - *(short *)(param_1 + 5);
    sStack_e = sStack_e - *(short *)((int)param_1 + 0x16);
    sStack_c = sStack_c - *(short *)(param_1 + 6);
  }
  else {
    resident_attitude_integrate_to_800313a8(param_1[0xd] + 0x10,param_1 + 0x2d,&sStack_10);
    uVar5 = param_1[0xd];
    sStack_10 = sStack_10 - *(short *)(uVar5 + 0x10);
    sStack_e = sStack_e - *(short *)(uVar5 + 0x12);
    sStack_c = sStack_c - *(short *)(uVar5 + 0x14);
  }
  *(short *)(param_1 + 0x12) = sStack_10;
  *(short *)((int)param_1 + 0x4a) = sStack_e;
  *(short *)(param_1 + 0x13) = sStack_c;
  return;
}



/* 80077a34 */
/* unresolved. Purpose unresolved */


void resident_entry_80077a34(uint *param_1)

{
  int in_v0;
  int iVar1;
  int iVar2;
  uint *puVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  undefined2 uVar7;
  int iVar8;
  undefined2 uVar9;
  int iVar10;
  int iVar11;
  short local_10;
  short local_e;
  short local_c;
  
  uVar5 = 0xffffffff;
  if ((*(uint *)(in_v0 + 0x128) & 0x2000) != 0) {
    uVar5 = param_1[0x2f];
  }
  puVar3 = param_1 + 1;
  if ((*param_1 & 0x100) != 0) {
    puVar3 = (uint *)param_1[0xd];
  }
  resident_look_angles_800779c8(puVar3,uVar5,&local_10);
  iVar10 = (int)local_10;
  iVar8 = (int)local_e;
  iVar6 = (int)local_c;
  if ((*(uint *)(iGp000002ec + 0x138) & 0x10) != 0) {
    iVar10 = iVar10 - *(int *)(iGp000002ec + 0x14c);
  }
  if ((*(uint *)(iGp000002ec + 0x138) & 0x20) != 0) {
    iVar8 = iVar8 + *(int *)(iGp000002ec + 0x150);
  }
  uVar5 = *(uint *)(iGp000002ec + 0x128);
  if ((uVar5 & 0x100000) != 0) {
    iVar8 = iVar8 + 0x2000;
  }
  if ((uVar5 & 0x10000) != 0) {
    iVar10 = iVar10 + 0x1000;
  }
  if ((uVar5 & 0x20000) != 0) {
    iVar10 = iVar10 + -0x1000;
  }
  if ((uVar5 & 0x40000) != 0) {
    iVar8 = iVar8 + -0x1000;
  }
  if ((uVar5 & 0x80000) != 0) {
    iVar8 = iVar8 + 0x1000;
  }
  if (*(short *)((int)param_1 + 0xb6) - iVar8 < -0x2000) {
    *(short *)((int)param_1 + 0xb6) = *(short *)((int)param_1 + 0xb6) + 0x4000;
  }
  if (0x2000 < *(short *)((int)param_1 + 0xb6) - iVar8) {
    *(short *)((int)param_1 + 0xb6) = *(short *)((int)param_1 + 0xb6) + -0x4000;
  }
  uVar9 = (undefined2)iVar10;
  uVar7 = (undefined2)iVar8;
  if (((*(uint *)(iGp000002ec + 300) & 0x100000) == 0) &&
     ((*(uint *)(iGp000002ec + 0x134) & 0x100000) == 0)) {
    iVar1 = *(short *)(param_1 + 0x2d) - iVar10;
    if (iVar1 < 0) {
      iVar1 = iVar10 - *(short *)(param_1 + 0x2d);
    }
    iVar4 = (iVar1 >> 2) + 2;
    iVar1 = *(short *)((int)param_1 + 0xb6) - iVar8;
    if (iVar1 < 0) {
      iVar1 = iVar8 - *(short *)((int)param_1 + 0xb6);
    }
    iVar11 = (iVar1 >> 2) + 2;
    iVar1 = *(short *)(param_1 + 0x2e) - iVar6;
    if (iVar1 < 0) {
      iVar1 = iVar6 - *(short *)(param_1 + 0x2e);
    }
    iVar1 = (iVar1 >> 2) + 2;
    if (*(short *)(param_1 + 0x2d) < iVar10) {
      *(short *)(param_1 + 0x2d) = *(short *)(param_1 + 0x2d) + (short)iVar4;
    }
    if (iVar10 < *(short *)(param_1 + 0x2d)) {
      *(short *)(param_1 + 0x2d) = *(short *)(param_1 + 0x2d) - (short)iVar4;
    }
    if (*(short *)((int)param_1 + 0xb6) < iVar8) {
      *(short *)((int)param_1 + 0xb6) = *(short *)((int)param_1 + 0xb6) + (short)iVar11;
    }
    if (iVar8 < *(short *)((int)param_1 + 0xb6)) {
      *(short *)((int)param_1 + 0xb6) = *(short *)((int)param_1 + 0xb6) - (short)iVar11;
    }
    if (*(short *)(param_1 + 0x2e) < iVar6) {
      *(short *)(param_1 + 0x2e) = *(short *)(param_1 + 0x2e) + (short)iVar1;
    }
    if (iVar6 < *(short *)(param_1 + 0x2e)) {
      *(short *)(param_1 + 0x2e) = *(short *)(param_1 + 0x2e) - (short)iVar1;
    }
    iVar2 = *(short *)(param_1 + 0x2d) - iVar10;
    if (iVar2 < 0) {
      if (iVar10 - *(short *)(param_1 + 0x2d) < iVar4) {
        *(undefined2 *)(param_1 + 0x2d) = uVar9;
      }
    }
    else if (iVar2 < iVar4) {
      *(undefined2 *)(param_1 + 0x2d) = uVar9;
    }
    iVar10 = *(short *)((int)param_1 + 0xb6) - iVar8;
    if (iVar10 < 0) {
      if (iVar8 - *(short *)((int)param_1 + 0xb6) < iVar11) {
        *(undefined2 *)((int)param_1 + 0xb6) = uVar7;
      }
    }
    else if (iVar10 < iVar11) {
      *(undefined2 *)((int)param_1 + 0xb6) = uVar7;
    }
    iVar8 = *(short *)(param_1 + 0x2e) - iVar6;
    if (iVar8 < 0) {
      if (iVar6 - *(short *)(param_1 + 0x2e) < iVar1) {
        *(short *)(param_1 + 0x2e) = local_c;
      }
    }
    else if (iVar8 < iVar1) {
      *(short *)(param_1 + 0x2e) = local_c;
    }
  }
  else {
    *(undefined2 *)(param_1 + 0x2d) = uVar9;
    *(undefined2 *)((int)param_1 + 0xb6) = uVar7;
    *(short *)(param_1 + 0x2e) = local_c;
    resident_view_mark_8007786c(param_1);
  }
  if ((*param_1 & 0x100) == 0) {
    resident_attitude_integrate_to_800313a8(param_1 + 5,param_1 + 0x2d,&local_10);
    local_10 = local_10 - *(short *)(param_1 + 5);
    local_e = local_e - *(short *)((int)param_1 + 0x16);
    local_c = local_c - *(short *)(param_1 + 6);
  }
  else {
    resident_attitude_integrate_to_800313a8(param_1[0xd] + 0x10,param_1 + 0x2d,&local_10);
    uVar5 = param_1[0xd];
    local_10 = local_10 - *(short *)(uVar5 + 0x10);
    local_e = local_e - *(short *)(uVar5 + 0x12);
    local_c = local_c - *(short *)(uVar5 + 0x14);
  }
  *(short *)(param_1 + 0x12) = local_10;
  *(short *)((int)param_1 + 0x4a) = local_e;
  *(short *)(param_1 + 0x13) = local_c;
  return;
}



/* 80077dd0 */
/* upstream candidate. invokes MulMatrix, gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


void resident_cam_look_80077dd0(uint *param_1)

{
  int iVar1;
  int iVar2;
  uint *puVar3;
  int iVar4;
  short sVar5;
  uint uVar6;
  int iVar7;
  undefined2 uVar8;
  short sVar9;
  int iVar10;
  undefined2 uVar11;
  short sVar12;
  int iVar13;
  int iVar14;
  undefined *puVar15;
  undefined auStack_80 [16];
  short sStack_70;
  short sStack_6e;
  short sStack_6c;
  MATRIX MStack_58;
  MATRIX MStack_38;
  
  puVar15 = auStack_80;
  uVar6 = 0xffffffff;
  if ((*(uint *)(iGp000002ec + 0x128) & 0x2000) != 0) {
    uVar6 = param_1[0x2f];
  }
  puVar3 = param_1 + 1;
  if ((*param_1 & 0x100) != 0) {
    puVar3 = (uint *)param_1[0xd];
  }
  resident_look_angles_800779c8(puVar3,uVar6,&sStack_70);
  iVar13 = (int)sStack_70;
  iVar10 = (int)sStack_6e;
  iVar7 = (int)sStack_6c;
  if ((*(uint *)(iGp000002ec + 0x138) & 0x10) != 0) {
    iVar13 = iVar13 - *(int *)(iGp000002ec + 0x14c);
  }
  if ((*(uint *)(iGp000002ec + 0x138) & 0x20) != 0) {
    iVar10 = iVar10 + *(int *)(iGp000002ec + 0x150);
  }
  uVar6 = *(uint *)(iGp000002ec + 0x128);
  if ((uVar6 & 0x100000) != 0) {
    iVar10 = iVar10 + 0x2000;
  }
  if ((uVar6 & 0x10000) != 0) {
    iVar13 = iVar13 + 0x1000;
  }
  if ((uVar6 & 0x20000) != 0) {
    iVar13 = iVar13 + -0x1000;
  }
  if ((uVar6 & 0x40000) != 0) {
    iVar10 = iVar10 + -0x1000;
  }
  if ((uVar6 & 0x80000) != 0) {
    iVar10 = iVar10 + 0x1000;
  }
  if (*(short *)((int)param_1 + 0xb6) - iVar10 < -0x2000) {
    *(short *)((int)param_1 + 0xb6) = *(short *)((int)param_1 + 0xb6) + 0x4000;
  }
  if (0x2000 < *(short *)((int)param_1 + 0xb6) - iVar10) {
    *(short *)((int)param_1 + 0xb6) = *(short *)((int)param_1 + 0xb6) + -0x4000;
  }
  uVar11 = (undefined2)iVar13;
  uVar8 = (undefined2)iVar10;
  if (((*(uint *)(iGp000002ec + 300) & 0x100000) == 0) &&
     ((*(uint *)(iGp000002ec + 0x134) & 0x100000) == 0)) {
    iVar1 = *(short *)(param_1 + 0x2d) - iVar13;
    if (iVar1 < 0) {
      iVar1 = iVar13 - *(short *)(param_1 + 0x2d);
    }
    iVar4 = iVar1 + 2 >> 2;
    iVar1 = *(short *)((int)param_1 + 0xb6) - iVar10;
    if (iVar1 < 0) {
      iVar1 = iVar10 - *(short *)((int)param_1 + 0xb6);
    }
    iVar14 = iVar1 + 2 >> 2;
    iVar1 = *(short *)(param_1 + 0x2e) - iVar7;
    if (iVar1 < 0) {
      iVar1 = iVar7 - *(short *)(param_1 + 0x2e);
    }
    iVar1 = iVar1 + 2 >> 2;
    if (*(short *)(param_1 + 0x2d) < iVar13) {
      *(short *)(param_1 + 0x2d) = *(short *)(param_1 + 0x2d) + (short)iVar4;
    }
    if (iVar13 < *(short *)(param_1 + 0x2d)) {
      *(short *)(param_1 + 0x2d) = *(short *)(param_1 + 0x2d) - (short)iVar4;
    }
    if (*(short *)((int)param_1 + 0xb6) < iVar10) {
      *(short *)((int)param_1 + 0xb6) = *(short *)((int)param_1 + 0xb6) + (short)iVar14;
    }
    if (iVar10 < *(short *)((int)param_1 + 0xb6)) {
      *(short *)((int)param_1 + 0xb6) = *(short *)((int)param_1 + 0xb6) - (short)iVar14;
    }
    sVar5 = (short)iVar1;
    if (*(short *)(param_1 + 0x2e) < iVar7) {
      *(short *)(param_1 + 0x2e) = *(short *)(param_1 + 0x2e) + sVar5;
    }
    if (iVar7 < *(short *)(param_1 + 0x2e)) {
      *(short *)(param_1 + 0x2e) = *(short *)(param_1 + 0x2e) - sVar5;
    }
    iVar2 = *(short *)(param_1 + 0x2d) - iVar13;
    if (iVar2 < 0) {
      if (iVar13 - *(short *)(param_1 + 0x2d) < iVar4) {
        *(undefined2 *)(param_1 + 0x2d) = uVar11;
      }
    }
    else if (iVar2 < iVar4) {
      *(undefined2 *)(param_1 + 0x2d) = uVar11;
    }
    iVar13 = *(short *)((int)param_1 + 0xb6) - iVar10;
    if (iVar13 < 0) {
      if (iVar10 - *(short *)((int)param_1 + 0xb6) < iVar14) {
        *(undefined2 *)((int)param_1 + 0xb6) = uVar8;
      }
    }
    else if (iVar13 < iVar14) {
      *(undefined2 *)((int)param_1 + 0xb6) = uVar8;
    }
    iVar10 = *(short *)(param_1 + 0x2e) - iVar7;
    if (iVar10 < 0) {
      iVar10 = iVar7 - *(short *)(param_1 + 0x2e);
    }
    if (iVar10 < iVar1) {
      *(short *)(param_1 + 0x2e) = sStack_6c;
    }
  }
  else {
    *(undefined2 *)(param_1 + 0x2d) = uVar11;
    *(undefined2 *)((int)param_1 + 0xb6) = uVar8;
    *(short *)(param_1 + 0x2e) = sStack_6c;
    resident_view_mark_8007786c(param_1);
  }
  resident_rot_matrix_yxz_80030778(param_1[0xd] + 0x10,&MStack_58);
  puVar3 = param_1 + 0x2d;
  resident_rot_matrix_yxz_80030778(puVar3,&MStack_38);
  MulMatrix(&MStack_58,&MStack_38);
  gte_SetRotMatrix(&MStack_58);
  gte_ldv0((SVECTOR *)(param_1 + 0xb));
  gte_rtv0();
  gte_stlvnl((VECTOR *)(puVar15 + 0x18));
  param_1[0xe] = *(int *)(puVar15 + 0x18) << 6;
  param_1[0xf] = *(int *)(puVar15 + 0x1c) << 6;
  param_1[0x10] = *(int *)(puVar15 + 0x20) << 6;
  if ((*param_1 & 0x100) == 0) {
    resident_attitude_integrate_to_800313a8(param_1 + 5,puVar3,puVar15 + 0x10);
    sVar12 = *(short *)(puVar15 + 0x10) - *(short *)(param_1 + 5);
    sVar9 = *(short *)(puVar15 + 0x12) - *(short *)((int)param_1 + 0x16);
    sVar5 = *(short *)(puVar15 + 0x14) - *(short *)(param_1 + 6);
  }
  else {
    resident_attitude_integrate_to_800313a8(param_1[0xd] + 0x10,puVar3,puVar15 + 0x10);
    uVar6 = param_1[0xd];
    sVar12 = *(short *)(puVar15 + 0x10) - *(short *)(uVar6 + 0x10);
    sVar9 = *(short *)(puVar15 + 0x12) - *(short *)(uVar6 + 0x12);
    sVar5 = *(short *)(puVar15 + 0x14) - *(short *)(uVar6 + 0x14);
  }
  *(short *)(param_1 + 0x12) = sVar12;
  *(short *)((int)param_1 + 0x4a) = sVar9;
  *(short *)(param_1 + 0x13) = sVar5;
  return;
}



/* 80077dd4 */
/* unresolved. invokes MulMatrix, gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


void resident_entry_80077dd4(uint *param_1)

{
  int in_v0;
  int iVar1;
  int iVar2;
  uint *puVar3;
  int iVar4;
  short sVar5;
  uint uVar6;
  int iVar7;
  undefined2 uVar8;
  short sVar9;
  int iVar10;
  undefined2 uVar11;
  short sVar12;
  int iVar13;
  int iVar14;
  undefined *puVar15;
  undefined auStack_80 [16];
  short local_70;
  short local_6e;
  short local_6c;
  MATRIX MStack_58;
  MATRIX MStack_38;
  
  puVar15 = auStack_80;
  uVar6 = 0xffffffff;
  if ((*(uint *)(in_v0 + 0x128) & 0x2000) != 0) {
    uVar6 = param_1[0x2f];
  }
  puVar3 = param_1 + 1;
  if ((*param_1 & 0x100) != 0) {
    puVar3 = (uint *)param_1[0xd];
  }
  resident_look_angles_800779c8(puVar3,uVar6,&local_70);
  iVar13 = (int)local_70;
  iVar10 = (int)local_6e;
  iVar7 = (int)local_6c;
  if ((*(uint *)(iGp000002ec + 0x138) & 0x10) != 0) {
    iVar13 = iVar13 - *(int *)(iGp000002ec + 0x14c);
  }
  if ((*(uint *)(iGp000002ec + 0x138) & 0x20) != 0) {
    iVar10 = iVar10 + *(int *)(iGp000002ec + 0x150);
  }
  uVar6 = *(uint *)(iGp000002ec + 0x128);
  if ((uVar6 & 0x100000) != 0) {
    iVar10 = iVar10 + 0x2000;
  }
  if ((uVar6 & 0x10000) != 0) {
    iVar13 = iVar13 + 0x1000;
  }
  if ((uVar6 & 0x20000) != 0) {
    iVar13 = iVar13 + -0x1000;
  }
  if ((uVar6 & 0x40000) != 0) {
    iVar10 = iVar10 + -0x1000;
  }
  if ((uVar6 & 0x80000) != 0) {
    iVar10 = iVar10 + 0x1000;
  }
  if (*(short *)((int)param_1 + 0xb6) - iVar10 < -0x2000) {
    *(short *)((int)param_1 + 0xb6) = *(short *)((int)param_1 + 0xb6) + 0x4000;
  }
  if (0x2000 < *(short *)((int)param_1 + 0xb6) - iVar10) {
    *(short *)((int)param_1 + 0xb6) = *(short *)((int)param_1 + 0xb6) + -0x4000;
  }
  uVar11 = (undefined2)iVar13;
  uVar8 = (undefined2)iVar10;
  if (((*(uint *)(iGp000002ec + 300) & 0x100000) == 0) &&
     ((*(uint *)(iGp000002ec + 0x134) & 0x100000) == 0)) {
    iVar1 = *(short *)(param_1 + 0x2d) - iVar13;
    if (iVar1 < 0) {
      iVar1 = iVar13 - *(short *)(param_1 + 0x2d);
    }
    iVar4 = iVar1 + 2 >> 2;
    iVar1 = *(short *)((int)param_1 + 0xb6) - iVar10;
    if (iVar1 < 0) {
      iVar1 = iVar10 - *(short *)((int)param_1 + 0xb6);
    }
    iVar14 = iVar1 + 2 >> 2;
    iVar1 = *(short *)(param_1 + 0x2e) - iVar7;
    if (iVar1 < 0) {
      iVar1 = iVar7 - *(short *)(param_1 + 0x2e);
    }
    iVar1 = iVar1 + 2 >> 2;
    if (*(short *)(param_1 + 0x2d) < iVar13) {
      *(short *)(param_1 + 0x2d) = *(short *)(param_1 + 0x2d) + (short)iVar4;
    }
    if (iVar13 < *(short *)(param_1 + 0x2d)) {
      *(short *)(param_1 + 0x2d) = *(short *)(param_1 + 0x2d) - (short)iVar4;
    }
    if (*(short *)((int)param_1 + 0xb6) < iVar10) {
      *(short *)((int)param_1 + 0xb6) = *(short *)((int)param_1 + 0xb6) + (short)iVar14;
    }
    if (iVar10 < *(short *)((int)param_1 + 0xb6)) {
      *(short *)((int)param_1 + 0xb6) = *(short *)((int)param_1 + 0xb6) - (short)iVar14;
    }
    sVar5 = (short)iVar1;
    if (*(short *)(param_1 + 0x2e) < iVar7) {
      *(short *)(param_1 + 0x2e) = *(short *)(param_1 + 0x2e) + sVar5;
    }
    if (iVar7 < *(short *)(param_1 + 0x2e)) {
      *(short *)(param_1 + 0x2e) = *(short *)(param_1 + 0x2e) - sVar5;
    }
    iVar2 = *(short *)(param_1 + 0x2d) - iVar13;
    if (iVar2 < 0) {
      if (iVar13 - *(short *)(param_1 + 0x2d) < iVar4) {
        *(undefined2 *)(param_1 + 0x2d) = uVar11;
      }
    }
    else if (iVar2 < iVar4) {
      *(undefined2 *)(param_1 + 0x2d) = uVar11;
    }
    iVar13 = *(short *)((int)param_1 + 0xb6) - iVar10;
    if (iVar13 < 0) {
      if (iVar10 - *(short *)((int)param_1 + 0xb6) < iVar14) {
        *(undefined2 *)((int)param_1 + 0xb6) = uVar8;
      }
    }
    else if (iVar13 < iVar14) {
      *(undefined2 *)((int)param_1 + 0xb6) = uVar8;
    }
    iVar10 = *(short *)(param_1 + 0x2e) - iVar7;
    if (iVar10 < 0) {
      iVar10 = iVar7 - *(short *)(param_1 + 0x2e);
    }
    if (iVar10 < iVar1) {
      *(short *)(param_1 + 0x2e) = local_6c;
    }
  }
  else {
    *(undefined2 *)(param_1 + 0x2d) = uVar11;
    *(undefined2 *)((int)param_1 + 0xb6) = uVar8;
    *(short *)(param_1 + 0x2e) = local_6c;
    resident_view_mark_8007786c(param_1);
  }
  resident_rot_matrix_yxz_80030778(param_1[0xd] + 0x10,&MStack_58);
  puVar3 = param_1 + 0x2d;
  resident_rot_matrix_yxz_80030778(puVar3,&MStack_38);
  MulMatrix(&MStack_58,&MStack_38);
  gte_SetRotMatrix(&MStack_58);
  gte_ldv0((SVECTOR *)(param_1 + 0xb));
  gte_rtv0();
  gte_stlvnl((VECTOR *)(puVar15 + 0x18));
  param_1[0xe] = *(int *)(puVar15 + 0x18) << 6;
  param_1[0xf] = *(int *)(puVar15 + 0x1c) << 6;
  param_1[0x10] = *(int *)(puVar15 + 0x20) << 6;
  if ((*param_1 & 0x100) == 0) {
    resident_attitude_integrate_to_800313a8(param_1 + 5,puVar3,puVar15 + 0x10);
    sVar12 = *(short *)(puVar15 + 0x10) - *(short *)(param_1 + 5);
    sVar9 = *(short *)(puVar15 + 0x12) - *(short *)((int)param_1 + 0x16);
    sVar5 = *(short *)(puVar15 + 0x14) - *(short *)(param_1 + 6);
  }
  else {
    resident_attitude_integrate_to_800313a8(param_1[0xd] + 0x10,puVar3,puVar15 + 0x10);
    uVar6 = param_1[0xd];
    sVar12 = *(short *)(puVar15 + 0x10) - *(short *)(uVar6 + 0x10);
    sVar9 = *(short *)(puVar15 + 0x12) - *(short *)(uVar6 + 0x12);
    sVar5 = *(short *)(puVar15 + 0x14) - *(short *)(uVar6 + 0x14);
  }
  *(short *)(param_1 + 0x12) = sVar12;
  *(short *)((int)param_1 + 0x4a) = sVar9;
  *(short *)(param_1 + 0x13) = sVar5;
  return;
}


