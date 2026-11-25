/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 80078234 */
/* upstream candidate. invokes MulMatrix, gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


void resident_cam_target_80078234(uint *param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint *puVar4;
  int iVar5;
  short sVar6;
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
  puVar4 = param_1 + 1;
  if ((*param_1 & 0x100) != 0) {
    puVar4 = (uint *)param_1[0xd];
  }
  resident_look_angles_800779c8(puVar4,param_2,&local_70);
  iVar13 = (int)local_70;
  iVar10 = (int)local_6e;
  iVar7 = (int)local_6c;
  if ((*(uint *)(iGp000002ec + 0x138) & 0x10) != 0) {
    iVar13 = iVar13 - *(int *)(iGp000002ec + 0x14c);
  }
  if ((*(uint *)(iGp000002ec + 0x138) & 0x20) != 0) {
    iVar10 = iVar10 + *(int *)(iGp000002ec + 0x150);
  }
  uVar3 = *(uint *)(iGp000002ec + 0x128);
  if ((uVar3 & 0x100000) != 0) {
    iVar10 = iVar10 + 0x2000;
  }
  if ((uVar3 & 0x10000) != 0) {
    iVar13 = iVar13 + 0x1000;
  }
  if ((uVar3 & 0x20000) != 0) {
    iVar13 = iVar13 + -0x1000;
  }
  if ((uVar3 & 0x40000) != 0) {
    iVar10 = iVar10 + -0x1000;
  }
  if ((uVar3 & 0x80000) != 0) {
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
    iVar5 = iVar1 + 2 >> 2;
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
      *(short *)(param_1 + 0x2d) = *(short *)(param_1 + 0x2d) + (short)iVar5;
    }
    if (iVar13 < *(short *)(param_1 + 0x2d)) {
      *(short *)(param_1 + 0x2d) = *(short *)(param_1 + 0x2d) - (short)iVar5;
    }
    if (*(short *)((int)param_1 + 0xb6) < iVar10) {
      *(short *)((int)param_1 + 0xb6) = *(short *)((int)param_1 + 0xb6) + (short)iVar14;
    }
    if (iVar10 < *(short *)((int)param_1 + 0xb6)) {
      *(short *)((int)param_1 + 0xb6) = *(short *)((int)param_1 + 0xb6) - (short)iVar14;
    }
    sVar6 = (short)iVar1;
    if (*(short *)(param_1 + 0x2e) < iVar7) {
      *(short *)(param_1 + 0x2e) = *(short *)(param_1 + 0x2e) + sVar6;
    }
    if (iVar7 < *(short *)(param_1 + 0x2e)) {
      *(short *)(param_1 + 0x2e) = *(short *)(param_1 + 0x2e) - sVar6;
    }
    iVar2 = *(short *)(param_1 + 0x2d) - iVar13;
    if (iVar2 < 0) {
      if (iVar13 - *(short *)(param_1 + 0x2d) < iVar5) {
        *(undefined2 *)(param_1 + 0x2d) = uVar11;
      }
    }
    else if (iVar2 < iVar5) {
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
  puVar4 = param_1 + 0x2d;
  resident_rot_matrix_yxz_80030778(puVar4,&MStack_38);
  MulMatrix(&MStack_58,&MStack_38);
  gte_SetRotMatrix(&MStack_58);
  gte_ldv0((SVECTOR *)(param_1 + 0xb));
  gte_rtv0();
  gte_stlvnl((VECTOR *)(puVar15 + 0x18));
  param_1[0xe] = *(int *)(puVar15 + 0x18) << 6;
  param_1[0xf] = *(int *)(puVar15 + 0x1c) << 6;
  param_1[0x10] = *(int *)(puVar15 + 0x20) << 6;
  if ((*param_1 & 0x100) == 0) {
    resident_attitude_integrate_to_800313a8(param_1 + 5,puVar4,puVar15 + 0x10);
    sVar12 = *(short *)(puVar15 + 0x10) - *(short *)(param_1 + 5);
    sVar9 = *(short *)(puVar15 + 0x12) - *(short *)((int)param_1 + 0x16);
    sVar6 = *(short *)(puVar15 + 0x14) - *(short *)(param_1 + 6);
  }
  else {
    resident_attitude_integrate_to_800313a8(param_1[0xd] + 0x10,puVar4,puVar15 + 0x10);
    uVar3 = param_1[0xd];
    sVar12 = *(short *)(puVar15 + 0x10) - *(short *)(uVar3 + 0x10);
    sVar9 = *(short *)(puVar15 + 0x12) - *(short *)(uVar3 + 0x12);
    sVar6 = *(short *)(puVar15 + 0x14) - *(short *)(uVar3 + 0x14);
  }
  *(short *)(param_1 + 0x12) = sVar12;
  *(short *)((int)param_1 + 0x4a) = sVar9;
  *(short *)(param_1 + 0x13) = sVar6;
  return;
}



/* 8007867c */
/* upstream candidate. Purpose unresolved */


void resident_replay_look_8007867c(int param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined2 uVar6;
  int iVar7;
  undefined2 uVar8;
  int iVar9;
  int iVar10;
  
  iVar9 = 0;
  iVar7 = 0;
  if ((*(uint *)(iGp000002ec + 0x138) & 0x10) != 0) {
    iVar9 = -*(int *)(iGp000002ec + 0x14c);
  }
  if ((*(uint *)(iGp000002ec + 0x138) & 0x20) != 0) {
    iVar7 = *(int *)(iGp000002ec + 0x150);
  }
  uVar4 = *(uint *)(iGp000002ec + 0x128);
  if ((uVar4 & 0x100000) != 0) {
    iVar7 = iVar7 + 0x2000;
  }
  if ((uVar4 & 0x10000) != 0) {
    iVar9 = iVar9 + 0x1000;
  }
  if ((uVar4 & 0x20000) != 0) {
    iVar9 = iVar9 + -0x1000;
  }
  if ((uVar4 & 0x40000) != 0) {
    iVar7 = iVar7 + -0x1000;
  }
  if ((uVar4 & 0x80000) != 0) {
    iVar7 = iVar7 + 0x1000;
  }
  if (*(short *)(param_1 + 0xb6) - iVar7 < -0x2000) {
    *(short *)(param_1 + 0xb6) = *(short *)(param_1 + 0xb6) + 0x4000;
  }
  if (0x2000 < *(short *)(param_1 + 0xb6) - iVar7) {
    *(short *)(param_1 + 0xb6) = *(short *)(param_1 + 0xb6) + -0x4000;
  }
  uVar8 = (undefined2)iVar9;
  uVar6 = (undefined2)iVar7;
  if (((*(uint *)(iGp000002ec + 300) & 0x100000) == 0) &&
     ((*(uint *)(iGp000002ec + 0x134) & 0x100000) == 0)) {
    iVar2 = *(short *)(param_1 + 0xb4) - iVar9;
    if (iVar2 < 0) {
      iVar2 = iVar9 - *(short *)(param_1 + 0xb4);
    }
    iVar5 = iVar2 + 2 >> 2;
    iVar2 = *(short *)(param_1 + 0xb6) - iVar7;
    if (iVar2 < 0) {
      iVar2 = iVar7 - *(short *)(param_1 + 0xb6);
    }
    iVar10 = iVar2 + 2 >> 2;
    iVar2 = (int)*(short *)(param_1 + 0xb8);
    if (iVar2 < 0) {
      iVar2 = -iVar2;
    }
    iVar2 = iVar2 + 2 >> 2;
    if (*(short *)(param_1 + 0xb4) < iVar9) {
      *(short *)(param_1 + 0xb4) = *(short *)(param_1 + 0xb4) + (short)iVar5;
    }
    if (iVar9 < *(short *)(param_1 + 0xb4)) {
      *(short *)(param_1 + 0xb4) = *(short *)(param_1 + 0xb4) - (short)iVar5;
    }
    if (*(short *)(param_1 + 0xb6) < iVar7) {
      *(short *)(param_1 + 0xb6) = *(short *)(param_1 + 0xb6) + (short)iVar10;
    }
    if (iVar7 < *(short *)(param_1 + 0xb6)) {
      *(short *)(param_1 + 0xb6) = *(short *)(param_1 + 0xb6) - (short)iVar10;
    }
    sVar1 = (short)iVar2;
    if (*(short *)(param_1 + 0xb8) < 0) {
      *(short *)(param_1 + 0xb8) = *(short *)(param_1 + 0xb8) + sVar1;
    }
    if (0 < *(short *)(param_1 + 0xb8)) {
      *(short *)(param_1 + 0xb8) = *(short *)(param_1 + 0xb8) - sVar1;
    }
    iVar3 = *(short *)(param_1 + 0xb4) - iVar9;
    if (iVar3 < 0) {
      if (iVar9 - *(short *)(param_1 + 0xb4) < iVar5) {
        *(undefined2 *)(param_1 + 0xb4) = uVar8;
      }
    }
    else if (iVar3 < iVar5) {
      *(undefined2 *)(param_1 + 0xb4) = uVar8;
    }
    iVar9 = *(short *)(param_1 + 0xb6) - iVar7;
    if (iVar9 < 0) {
      if (iVar7 - *(short *)(param_1 + 0xb6) < iVar10) {
        *(undefined2 *)(param_1 + 0xb6) = uVar6;
      }
    }
    else if (iVar9 < iVar10) {
      *(undefined2 *)(param_1 + 0xb6) = uVar6;
    }
    iVar9 = (int)*(short *)(param_1 + 0xb8);
    if (iVar9 < 0) {
      iVar9 = -iVar9;
    }
    if (iVar9 < iVar2) {
      *(undefined2 *)(param_1 + 0xb8) = 0;
    }
  }
  else {
    *(undefined2 *)(param_1 + 0xb4) = uVar8;
    *(undefined2 *)(param_1 + 0xb6) = uVar6;
    *(undefined2 *)(param_1 + 0xb8) = 0;
    resident_view_mark_8007786c(param_1);
  }
  resident_attitude_integrate_to_800313a8(param_1 + 0x14,param_1 + 0xb4,param_1 + 0x14);
  return;
}



/* 8007895c */
/* upstream candidate. invokes MulMatrix, gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


void resident_cam_spin_8007895c(uint *param_1)

{
  uint uVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  uint *puVar5;
  undefined *puVar6;
  undefined auStack_88 [40];
  MATRIX MStack_60;
  MATRIX MStack_40;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  
  puVar6 = auStack_88;
  uVar1 = *(uint *)(iGp000002e0 + 0xc);
  *(undefined2 *)(param_1 + 0x2e) = 0;
  sVar2 = 0x1000 - ((short)(&DAT_800104ac)[(uVar1 & 0x3f) * 0x40] >> 2);
  *(short *)(param_1 + 0x2d) = -sVar2;
  *(short *)((int)param_1 + 0xb6) = sVar2 * 2;
  resident_rot_matrix_yxz_80030778(param_1[0xd] + 0x10,&MStack_60);
  puVar5 = param_1 + 0x2d;
  resident_rot_matrix_yxz_80030778(puVar5,&MStack_40);
  MulMatrix(&MStack_60,&MStack_40);
  local_20 = *(undefined2 *)(param_1 + 0xb);
  local_1e = *(undefined2 *)((int)param_1 + 0x2e);
  local_1c = *(undefined2 *)(param_1 + 0xc);
  gte_SetRotMatrix(&MStack_60);
  gte_ldv0((SVECTOR *)(puVar6 + 0x68));
  gte_rtv0();
  gte_stlvnl((VECTOR *)(puVar6 + 0x18));
  param_1[0xe] = *(int *)(puVar6 + 0x18) << 6;
  param_1[0xf] = *(int *)(puVar6 + 0x1c) << 6;
  param_1[0x10] = *(int *)(puVar6 + 0x20) << 6;
  if ((*param_1 & 0x100) == 0) {
    resident_attitude_integrate_to_800313a8(param_1 + 5,puVar5,puVar6 + 0x10);
    sVar4 = *(short *)(puVar6 + 0x10) - *(short *)(param_1 + 5);
    sVar2 = *(short *)(puVar6 + 0x12) - *(short *)((int)param_1 + 0x16);
    sVar3 = *(short *)(puVar6 + 0x14) - *(short *)(param_1 + 6);
  }
  else {
    resident_attitude_integrate_to_800313a8(param_1[0xd] + 0x10,puVar5,puVar6 + 0x10);
    uVar1 = param_1[0xd];
    sVar4 = *(short *)(puVar6 + 0x10) - *(short *)(uVar1 + 0x10);
    sVar2 = *(short *)(puVar6 + 0x12) - *(short *)(uVar1 + 0x12);
    sVar3 = *(short *)(puVar6 + 0x14) - *(short *)(uVar1 + 0x14);
  }
  *(short *)(param_1 + 0x12) = sVar4;
  *(short *)((int)param_1 + 0x4a) = sVar2;
  *(short *)(param_1 + 0x13) = sVar3;
  return;
}



/* 80078b28 */
/* upstream candidate. invokes gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


void resident_cam_orbit_turn_80078b28(int param_1)

{
  int iVar1;
  int iVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  undefined *puVar6;
  undefined auStack_60 [16];
  MATRIX MStack_50;
  undefined2 uStack_30;
  undefined2 uStack_2e;
  undefined2 uStack_2c;
  
  puVar6 = auStack_60;
  if ((*puGp000002ec & 0x20000000) == 0) {
    iVar2 = *(int *)(param_1 + 0xd0) << 7;
    if (0x1000 < iVar2) {
      iVar2 = 0x1000;
    }
    if (*(int *)(param_1 + 0xd0) == 0) {
      *(int *)(param_1 + 0xe4) = *(short *)(param_1 + 0x30) * -0x40;
      sVar3 = *(short *)(param_1 + 0x16) + 0x2000;
      *(short *)(param_1 + 0xd6) = sVar3;
      if (sVar3 < -0x2000) {
        *(short *)(param_1 + 0xd6) = *(short *)(param_1 + 0x16) + 0x6000;
      }
      if (0x2000 < *(short *)(param_1 + 0xd6)) {
        *(short *)(param_1 + 0xd6) = *(short *)(param_1 + 0xd6) + -0x4000;
      }
    }
    if (*(int *)(param_1 + 0xe4) < 0xaf0000) {
      iVar1 = iVar2 * 10;
      if (iVar1 < 0) {
        iVar1 = iVar1 + 0xfff;
      }
      *(int *)(param_1 + 0xe4) = *(int *)(param_1 + 0xe4) + (iVar1 >> 0xc) * 0x1000;
    }
    if (-0x800 < *(short *)(param_1 + 0xd4)) {
      iVar1 = iVar2;
      if (iVar2 < 0) {
        iVar1 = iVar2 + 0x7f;
      }
      *(short *)(param_1 + 0xd4) = *(short *)(param_1 + 0xd4) - (short)(iVar1 >> 7);
    }
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0x7f;
    }
    iVar2 = (uint)*(ushort *)(param_1 + 0xd6) + (iVar2 >> 7);
    sVar3 = (short)iVar2;
    *(short *)(param_1 + 0xd6) = sVar3;
    if (0x2000 < iVar2 * 0x10000 >> 0x10) {
      *(short *)(param_1 + 0xd6) = sVar3 + -0x4000;
    }
    iVar2 = *(int *)(param_1 + 0x34);
    *(int *)(param_1 + 0xd0) = *(int *)(param_1 + 0xd0) + 1;
    uStack_30 = 0;
    uStack_2e = 0;
    sVar3 = *(short *)(param_1 + 0xd4) - *(short *)(iVar2 + 0x10);
    sVar4 = *(short *)(param_1 + 0xd6) - *(short *)(iVar2 + 0x12);
    sVar5 = *(short *)(param_1 + 0xd8) - *(short *)(iVar2 + 0x14);
    uStack_2c = (undefined2)(-*(int *)(param_1 + 0xe4) >> 9);
    resident_rot_matrix_yxz_80030778(param_1 + 0xd4,&MStack_50);
    gte_SetRotMatrix(&MStack_50);
    gte_ldv0((SVECTOR *)(puVar6 + 0x30));
    gte_rtv0();
    gte_stlvnl((VECTOR *)(puVar6 + 0x38));
    *(int *)(param_1 + 0x38) = *(int *)(puVar6 + 0x38) << 9;
    *(int *)(param_1 + 0x3c) = *(int *)(puVar6 + 0x3c) << 9;
    iVar2 = *(int *)(puVar6 + 0x40);
    *(short *)(param_1 + 0x48) = sVar3;
    *(short *)(param_1 + 0x4a) = sVar4;
    *(short *)(param_1 + 0x4c) = sVar5;
    *(int *)(param_1 + 0x40) = iVar2 << 9;
  }
  return;
}



/* 80078b2c */
/* unresolved. invokes gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


void resident_entry_80078b2c(int param_1)

{
  uint *in_v0;
  int iVar1;
  int iVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  undefined *puVar6;
  undefined auStack_60 [16];
  MATRIX MStack_50;
  undefined2 local_30;
  undefined2 local_2e;
  undefined2 local_2c;
  
  puVar6 = auStack_60;
  if ((*in_v0 & 0x20000000) == 0) {
    iVar2 = *(int *)(param_1 + 0xd0) << 7;
    if (0x1000 < iVar2) {
      iVar2 = 0x1000;
    }
    if (*(int *)(param_1 + 0xd0) == 0) {
      *(int *)(param_1 + 0xe4) = *(short *)(param_1 + 0x30) * -0x40;
      sVar3 = *(short *)(param_1 + 0x16) + 0x2000;
      *(short *)(param_1 + 0xd6) = sVar3;
      if (sVar3 < -0x2000) {
        *(short *)(param_1 + 0xd6) = *(short *)(param_1 + 0x16) + 0x6000;
      }
      if (0x2000 < *(short *)(param_1 + 0xd6)) {
        *(short *)(param_1 + 0xd6) = *(short *)(param_1 + 0xd6) + -0x4000;
      }
    }
    if (*(int *)(param_1 + 0xe4) < 0xaf0000) {
      iVar1 = iVar2 * 10;
      if (iVar1 < 0) {
        iVar1 = iVar1 + 0xfff;
      }
      *(int *)(param_1 + 0xe4) = *(int *)(param_1 + 0xe4) + (iVar1 >> 0xc) * 0x1000;
    }
    if (-0x800 < *(short *)(param_1 + 0xd4)) {
      iVar1 = iVar2;
      if (iVar2 < 0) {
        iVar1 = iVar2 + 0x7f;
      }
      *(short *)(param_1 + 0xd4) = *(short *)(param_1 + 0xd4) - (short)(iVar1 >> 7);
    }
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0x7f;
    }
    iVar2 = (uint)*(ushort *)(param_1 + 0xd6) + (iVar2 >> 7);
    sVar3 = (short)iVar2;
    *(short *)(param_1 + 0xd6) = sVar3;
    if (0x2000 < iVar2 * 0x10000 >> 0x10) {
      *(short *)(param_1 + 0xd6) = sVar3 + -0x4000;
    }
    iVar2 = *(int *)(param_1 + 0x34);
    *(int *)(param_1 + 0xd0) = *(int *)(param_1 + 0xd0) + 1;
    local_30 = 0;
    local_2e = 0;
    sVar3 = *(short *)(param_1 + 0xd4) - *(short *)(iVar2 + 0x10);
    sVar4 = *(short *)(param_1 + 0xd6) - *(short *)(iVar2 + 0x12);
    sVar5 = *(short *)(param_1 + 0xd8) - *(short *)(iVar2 + 0x14);
    local_2c = (undefined2)(-*(int *)(param_1 + 0xe4) >> 9);
    resident_rot_matrix_yxz_80030778(param_1 + 0xd4,&MStack_50);
    gte_SetRotMatrix(&MStack_50);
    gte_ldv0((SVECTOR *)(puVar6 + 0x30));
    gte_rtv0();
    gte_stlvnl((VECTOR *)(puVar6 + 0x38));
    *(int *)(param_1 + 0x38) = *(int *)(puVar6 + 0x38) << 9;
    *(int *)(param_1 + 0x3c) = *(int *)(puVar6 + 0x3c) << 9;
    iVar2 = *(int *)(puVar6 + 0x40);
    *(short *)(param_1 + 0x48) = sVar3;
    *(short *)(param_1 + 0x4a) = sVar4;
    *(short *)(param_1 + 0x4c) = sVar5;
    *(int *)(param_1 + 0x40) = iVar2 << 9;
  }
  return;
}



/* 80078d70 */
/* upstream candidate. invokes gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


void resident_cam_orbit_rise_80078d70(int param_1)

{
  int iVar1;
  int iVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  undefined *puVar6;
  undefined auStack_60 [16];
  MATRIX MStack_50;
  undefined2 uStack_30;
  undefined2 uStack_2e;
  undefined2 uStack_2c;
  
  puVar6 = auStack_60;
  if ((*puGp000002ec & 0x20000000) == 0) {
    iVar2 = *(int *)(param_1 + 0xd0) << 7;
    if (0x1000 < iVar2) {
      iVar2 = 0x1000;
    }
    if (*(int *)(param_1 + 0xd0) == 0) {
      *(int *)(param_1 + 0xe4) = *(short *)(param_1 + 0x30) * -0x40 + 0x190000;
      *(undefined2 *)(param_1 + 0xd6) = *(undefined2 *)(param_1 + 0x16);
      *(undefined2 *)(param_1 + 0xd8) = *(undefined2 *)(param_1 + 0x18);
    }
    if (*(int *)(param_1 + 0xe4) < 0xaf0000) {
      iVar1 = iVar2 * 0x14;
      if (iVar1 < 0) {
        iVar1 = iVar1 + 0xfff;
      }
      *(int *)(param_1 + 0xe4) = *(int *)(param_1 + 0xe4) + (iVar1 >> 0xc) * 0x1000;
    }
    if (-0x800 < *(short *)(param_1 + 0xd4)) {
      iVar1 = iVar2;
      if (iVar2 < 0) {
        iVar1 = iVar2 + 0x7f;
      }
      *(short *)(param_1 + 0xd4) = *(short *)(param_1 + 0xd4) - (short)(iVar1 >> 7);
    }
    if (0x10 < *(short *)(param_1 + 0xd8)) {
      *(short *)(param_1 + 0xd8) = *(short *)(param_1 + 0xd8) + -0x10;
    }
    if (*(short *)(param_1 + 0xd8) < -0x10) {
      *(short *)(param_1 + 0xd8) = *(short *)(param_1 + 0xd8) + 0x10;
    }
    iVar1 = (int)*(short *)(param_1 + 0xd8);
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    if (iVar1 < 0x10) {
      *(undefined2 *)(param_1 + 0xd8) = 0;
    }
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0x7f;
    }
    iVar2 = (uint)*(ushort *)(param_1 + 0xd6) + (iVar2 >> 7);
    sVar3 = (short)iVar2;
    *(short *)(param_1 + 0xd6) = sVar3;
    if (0x2000 < iVar2 * 0x10000 >> 0x10) {
      *(short *)(param_1 + 0xd6) = sVar3 + -0x4000;
    }
    iVar2 = *(int *)(param_1 + 0x34);
    *(int *)(param_1 + 0xd0) = *(int *)(param_1 + 0xd0) + 1;
    uStack_30 = 0;
    uStack_2e = 0;
    sVar3 = *(short *)(param_1 + 0xd4) - *(short *)(iVar2 + 0x10);
    sVar4 = *(short *)(param_1 + 0xd6) - *(short *)(iVar2 + 0x12);
    sVar5 = *(short *)(param_1 + 0xd8) - *(short *)(iVar2 + 0x14);
    uStack_2c = (undefined2)(-*(int *)(param_1 + 0xe4) >> 9);
    resident_rot_matrix_yxz_80030778(param_1 + 0xd4,&MStack_50);
    gte_SetRotMatrix(&MStack_50);
    gte_ldv0((SVECTOR *)(puVar6 + 0x30));
    gte_rtv0();
    gte_stlvnl((VECTOR *)(puVar6 + 0x38));
    *(int *)(param_1 + 0x38) = *(int *)(puVar6 + 0x38) << 9;
    *(int *)(param_1 + 0x3c) = *(int *)(puVar6 + 0x3c) << 9;
    iVar2 = *(int *)(puVar6 + 0x40);
    *(short *)(param_1 + 0x48) = sVar3;
    *(short *)(param_1 + 0x4a) = sVar4;
    *(short *)(param_1 + 0x4c) = sVar5;
    *(int *)(param_1 + 0x40) = iVar2 << 9;
  }
  return;
}



/* 80078d74 */
/* unresolved. invokes gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


void resident_entry_80078d74(int param_1)

{
  uint *in_v0;
  int iVar1;
  int iVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  undefined *puVar6;
  undefined auStack_60 [16];
  MATRIX MStack_50;
  undefined2 local_30;
  undefined2 local_2e;
  undefined2 local_2c;
  
  puVar6 = auStack_60;
  if ((*in_v0 & 0x20000000) == 0) {
    iVar2 = *(int *)(param_1 + 0xd0) << 7;
    if (0x1000 < iVar2) {
      iVar2 = 0x1000;
    }
    if (*(int *)(param_1 + 0xd0) == 0) {
      *(int *)(param_1 + 0xe4) = *(short *)(param_1 + 0x30) * -0x40 + 0x190000;
      *(undefined2 *)(param_1 + 0xd6) = *(undefined2 *)(param_1 + 0x16);
      *(undefined2 *)(param_1 + 0xd8) = *(undefined2 *)(param_1 + 0x18);
    }
    if (*(int *)(param_1 + 0xe4) < 0xaf0000) {
      iVar1 = iVar2 * 0x14;
      if (iVar1 < 0) {
        iVar1 = iVar1 + 0xfff;
      }
      *(int *)(param_1 + 0xe4) = *(int *)(param_1 + 0xe4) + (iVar1 >> 0xc) * 0x1000;
    }
    if (-0x800 < *(short *)(param_1 + 0xd4)) {
      iVar1 = iVar2;
      if (iVar2 < 0) {
        iVar1 = iVar2 + 0x7f;
      }
      *(short *)(param_1 + 0xd4) = *(short *)(param_1 + 0xd4) - (short)(iVar1 >> 7);
    }
    if (0x10 < *(short *)(param_1 + 0xd8)) {
      *(short *)(param_1 + 0xd8) = *(short *)(param_1 + 0xd8) + -0x10;
    }
    if (*(short *)(param_1 + 0xd8) < -0x10) {
      *(short *)(param_1 + 0xd8) = *(short *)(param_1 + 0xd8) + 0x10;
    }
    iVar1 = (int)*(short *)(param_1 + 0xd8);
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    if (iVar1 < 0x10) {
      *(undefined2 *)(param_1 + 0xd8) = 0;
    }
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0x7f;
    }
    iVar2 = (uint)*(ushort *)(param_1 + 0xd6) + (iVar2 >> 7);
    sVar3 = (short)iVar2;
    *(short *)(param_1 + 0xd6) = sVar3;
    if (0x2000 < iVar2 * 0x10000 >> 0x10) {
      *(short *)(param_1 + 0xd6) = sVar3 + -0x4000;
    }
    iVar2 = *(int *)(param_1 + 0x34);
    *(int *)(param_1 + 0xd0) = *(int *)(param_1 + 0xd0) + 1;
    local_30 = 0;
    local_2e = 0;
    sVar3 = *(short *)(param_1 + 0xd4) - *(short *)(iVar2 + 0x10);
    sVar4 = *(short *)(param_1 + 0xd6) - *(short *)(iVar2 + 0x12);
    sVar5 = *(short *)(param_1 + 0xd8) - *(short *)(iVar2 + 0x14);
    local_2c = (undefined2)(-*(int *)(param_1 + 0xe4) >> 9);
    resident_rot_matrix_yxz_80030778(param_1 + 0xd4,&MStack_50);
    gte_SetRotMatrix(&MStack_50);
    gte_ldv0((SVECTOR *)(puVar6 + 0x30));
    gte_rtv0();
    gte_stlvnl((VECTOR *)(puVar6 + 0x38));
    *(int *)(param_1 + 0x38) = *(int *)(puVar6 + 0x38) << 9;
    *(int *)(param_1 + 0x3c) = *(int *)(puVar6 + 0x3c) << 9;
    iVar2 = *(int *)(puVar6 + 0x40);
    *(short *)(param_1 + 0x48) = sVar3;
    *(short *)(param_1 + 0x4a) = sVar4;
    *(short *)(param_1 + 0x4c) = sVar5;
    *(int *)(param_1 + 0x40) = iVar2 << 9;
  }
  return;
}



/* 80078fdc */
/* upstream candidate. invokes gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


void resident_cam_orbit_pull_80078fdc(int param_1)

{
  int iVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  undefined *puVar5;
  undefined auStack_60 [16];
  MATRIX MStack_50;
  undefined2 uStack_30;
  undefined2 uStack_2e;
  undefined2 uStack_2c;
  
  puVar5 = auStack_60;
  if ((*puGp000002ec & 0x20000000) == 0) {
    iVar1 = *(int *)(param_1 + 0xd0) << 7;
    if (0x1000 < iVar1) {
      iVar1 = 0x1000;
    }
    if (*(int *)(param_1 + 0xd0) == 0) {
      *(int *)(param_1 + 0xe4) = *(short *)(param_1 + 0x30) * -0x40 + 0x190000;
      *(undefined2 *)(param_1 + 0xd6) = *(undefined2 *)(param_1 + 0x16);
      *(undefined2 *)(param_1 + 0xd8) = *(undefined2 *)(param_1 + 0x18);
    }
    if (*(int *)(param_1 + 0xe4) < 0x3e8000) {
      iVar1 = iVar1 * 10;
      if (iVar1 < 0) {
        iVar1 = iVar1 + 0xfff;
      }
      *(int *)(param_1 + 0xe4) = *(int *)(param_1 + 0xe4) + (iVar1 >> 0xc) * 0x1000;
    }
    if (0x10 < *(short *)(param_1 + 0xd8)) {
      *(short *)(param_1 + 0xd8) = *(short *)(param_1 + 0xd8) + -0x10;
    }
    if (*(short *)(param_1 + 0xd8) < -0x10) {
      *(short *)(param_1 + 0xd8) = *(short *)(param_1 + 0xd8) + 0x10;
    }
    iVar1 = (int)*(short *)(param_1 + 0xd8);
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    if (iVar1 < 0x10) {
      *(undefined2 *)(param_1 + 0xd8) = 0;
    }
    iVar1 = *(int *)(param_1 + 0x34);
    *(int *)(param_1 + 0xd0) = *(int *)(param_1 + 0xd0) + 1;
    uStack_30 = 0;
    uStack_2e = 0;
    sVar2 = *(short *)(param_1 + 0xd4) - *(short *)(iVar1 + 0x10);
    sVar3 = *(short *)(param_1 + 0xd6) - *(short *)(iVar1 + 0x12);
    sVar4 = *(short *)(param_1 + 0xd8) - *(short *)(iVar1 + 0x14);
    uStack_2c = (undefined2)(-*(int *)(param_1 + 0xe4) >> 9);
    resident_rot_matrix_yxz_80030778(param_1 + 0xd4,&MStack_50);
    gte_SetRotMatrix(&MStack_50);
    gte_ldv0((SVECTOR *)(puVar5 + 0x30));
    gte_rtv0();
    gte_stlvnl((VECTOR *)(puVar5 + 0x38));
    *(int *)(param_1 + 0x38) = *(int *)(puVar5 + 0x38) << 9;
    *(int *)(param_1 + 0x3c) = *(int *)(puVar5 + 0x3c) << 9;
    iVar1 = *(int *)(puVar5 + 0x40);
    *(short *)(param_1 + 0x48) = sVar2;
    *(short *)(param_1 + 0x4a) = sVar3;
    *(short *)(param_1 + 0x4c) = sVar4;
    *(int *)(param_1 + 0x40) = iVar1 << 9;
  }
  return;
}



/* 80078fe0 */
/* unresolved. invokes gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


void resident_entry_80078fe0(int param_1)

{
  uint *in_v0;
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
  if ((*in_v0 & 0x20000000) == 0) {
    iVar1 = *(int *)(param_1 + 0xd0) << 7;
    if (0x1000 < iVar1) {
      iVar1 = 0x1000;
    }
    if (*(int *)(param_1 + 0xd0) == 0) {
      *(int *)(param_1 + 0xe4) = *(short *)(param_1 + 0x30) * -0x40 + 0x190000;
      *(undefined2 *)(param_1 + 0xd6) = *(undefined2 *)(param_1 + 0x16);
      *(undefined2 *)(param_1 + 0xd8) = *(undefined2 *)(param_1 + 0x18);
    }
    if (*(int *)(param_1 + 0xe4) < 0x3e8000) {
      iVar1 = iVar1 * 10;
      if (iVar1 < 0) {
        iVar1 = iVar1 + 0xfff;
      }
      *(int *)(param_1 + 0xe4) = *(int *)(param_1 + 0xe4) + (iVar1 >> 0xc) * 0x1000;
    }
    if (0x10 < *(short *)(param_1 + 0xd8)) {
      *(short *)(param_1 + 0xd8) = *(short *)(param_1 + 0xd8) + -0x10;
    }
    if (*(short *)(param_1 + 0xd8) < -0x10) {
      *(short *)(param_1 + 0xd8) = *(short *)(param_1 + 0xd8) + 0x10;
    }
    iVar1 = (int)*(short *)(param_1 + 0xd8);
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    if (iVar1 < 0x10) {
      *(undefined2 *)(param_1 + 0xd8) = 0;
    }
    iVar1 = *(int *)(param_1 + 0x34);
    *(int *)(param_1 + 0xd0) = *(int *)(param_1 + 0xd0) + 1;
    local_30 = 0;
    local_2e = 0;
    sVar2 = *(short *)(param_1 + 0xd4) - *(short *)(iVar1 + 0x10);
    sVar3 = *(short *)(param_1 + 0xd6) - *(short *)(iVar1 + 0x12);
    sVar4 = *(short *)(param_1 + 0xd8) - *(short *)(iVar1 + 0x14);
    local_2c = (undefined2)(-*(int *)(param_1 + 0xe4) >> 9);
    resident_rot_matrix_yxz_80030778(param_1 + 0xd4,&MStack_50);
    gte_SetRotMatrix(&MStack_50);
    gte_ldv0((SVECTOR *)(puVar5 + 0x30));
    gte_rtv0();
    gte_stlvnl((VECTOR *)(puVar5 + 0x38));
    *(int *)(param_1 + 0x38) = *(int *)(puVar5 + 0x38) << 9;
    *(int *)(param_1 + 0x3c) = *(int *)(puVar5 + 0x3c) << 9;
    iVar1 = *(int *)(puVar5 + 0x40);
    *(short *)(param_1 + 0x48) = sVar2;
    *(short *)(param_1 + 0x4a) = sVar3;
    *(short *)(param_1 + 0x4c) = sVar4;
    *(int *)(param_1 + 0x40) = iVar1 << 9;
  }
  return;
}



/* 800791e8 */
/* upstream candidate. invokes gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl, rsin */


void resident_cam_orbit_sway_800791e8(int param_1)

{
  int iVar1;
  short sVar2;
  int iVar3;
  short sVar4;
  short sVar5;
  undefined *puVar6;
  undefined auStack_60 [16];
  MATRIX MStack_50;
  undefined2 uStack_30;
  undefined2 uStack_2e;
  undefined2 uStack_2c;
  
  puVar6 = auStack_60;
  if ((*puGp000002ec & 0x20000000) == 0) {
    iVar3 = *(int *)(param_1 + 0xd0) << 5;
    if (0x1000 < iVar3) {
      iVar3 = 0x1000;
    }
    iVar1 = rsin(iVar3 >> 1);
    iVar1 = iVar1 * -0x200;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xfff;
    }
    iVar3 = rsin(iVar3 >> 2);
    *(short *)(param_1 + 0xd4) = (short)(iVar1 >> 0xc) + -0xe00;
    iVar1 = iVar3 * -2 + 0x2000;
    iVar3 = (uint)*(ushort *)(*(int *)(param_1 + 0x34) + 0x12) + iVar1;
    sVar2 = (short)iVar3;
    *(short *)(param_1 + 0xd6) = sVar2;
    if (iVar3 * 0x10000 >> 0x10 < -0x2000) {
      *(short *)(param_1 + 0xd6) = sVar2 + 0x4000;
    }
    if (0x2000 < *(short *)(param_1 + 0xd6)) {
      *(short *)(param_1 + 0xd6) = *(short *)(param_1 + 0xd6) + -0x4000;
    }
    *(int *)(param_1 + 0xe4) = *(short *)(param_1 + 0x30) * -0x400 + iVar1 * -0x200;
    iVar3 = *(int *)(param_1 + 0x34);
    *(int *)(param_1 + 0xd0) = *(int *)(param_1 + 0xd0) + 1;
    uStack_30 = 0;
    uStack_2e = 0;
    sVar2 = *(short *)(param_1 + 0xd4) - *(short *)(iVar3 + 0x10);
    sVar4 = *(short *)(param_1 + 0xd6) - *(short *)(iVar3 + 0x12);
    sVar5 = *(short *)(param_1 + 0xd8) - *(short *)(iVar3 + 0x14);
    uStack_2c = (undefined2)(-*(int *)(param_1 + 0xe4) >> 9);
    resident_rot_matrix_yxz_80030778(param_1 + 0xd4,&MStack_50);
    gte_SetRotMatrix(&MStack_50);
    gte_ldv0((SVECTOR *)(puVar6 + 0x30));
    gte_rtv0();
    gte_stlvnl((VECTOR *)(puVar6 + 0x38));
    *(int *)(param_1 + 0x38) = *(int *)(puVar6 + 0x38) << 9;
    *(int *)(param_1 + 0x3c) = *(int *)(puVar6 + 0x3c) << 9;
    iVar3 = *(int *)(puVar6 + 0x40);
    *(short *)(param_1 + 0x48) = sVar2;
    *(short *)(param_1 + 0x4a) = sVar4;
    *(short *)(param_1 + 0x4c) = sVar5;
    *(int *)(param_1 + 0x40) = iVar3 << 9;
  }
  return;
}



/* 800791ec */
/* unresolved. invokes gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl, rsin */


void resident_entry_800791ec(int param_1)

{
  uint *in_v0;
  int iVar1;
  short sVar2;
  int iVar3;
  short sVar4;
  short sVar5;
  undefined *puVar6;
  undefined auStack_60 [16];
  MATRIX MStack_50;
  undefined2 local_30;
  undefined2 local_2e;
  undefined2 local_2c;
  
  puVar6 = auStack_60;
  if ((*in_v0 & 0x20000000) == 0) {
    iVar3 = *(int *)(param_1 + 0xd0) << 5;
    if (0x1000 < iVar3) {
      iVar3 = 0x1000;
    }
    iVar1 = rsin(iVar3 >> 1);
    iVar1 = iVar1 * -0x200;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xfff;
    }
    iVar3 = rsin(iVar3 >> 2);
    *(short *)(param_1 + 0xd4) = (short)(iVar1 >> 0xc) + -0xe00;
    iVar1 = iVar3 * -2 + 0x2000;
    iVar3 = (uint)*(ushort *)(*(int *)(param_1 + 0x34) + 0x12) + iVar1;
    sVar2 = (short)iVar3;
    *(short *)(param_1 + 0xd6) = sVar2;
    if (iVar3 * 0x10000 >> 0x10 < -0x2000) {
      *(short *)(param_1 + 0xd6) = sVar2 + 0x4000;
    }
    if (0x2000 < *(short *)(param_1 + 0xd6)) {
      *(short *)(param_1 + 0xd6) = *(short *)(param_1 + 0xd6) + -0x4000;
    }
    *(int *)(param_1 + 0xe4) = *(short *)(param_1 + 0x30) * -0x400 + iVar1 * -0x200;
    iVar3 = *(int *)(param_1 + 0x34);
    *(int *)(param_1 + 0xd0) = *(int *)(param_1 + 0xd0) + 1;
    local_30 = 0;
    local_2e = 0;
    sVar2 = *(short *)(param_1 + 0xd4) - *(short *)(iVar3 + 0x10);
    sVar4 = *(short *)(param_1 + 0xd6) - *(short *)(iVar3 + 0x12);
    sVar5 = *(short *)(param_1 + 0xd8) - *(short *)(iVar3 + 0x14);
    local_2c = (undefined2)(-*(int *)(param_1 + 0xe4) >> 9);
    resident_rot_matrix_yxz_80030778(param_1 + 0xd4,&MStack_50);
    gte_SetRotMatrix(&MStack_50);
    gte_ldv0((SVECTOR *)(puVar6 + 0x30));
    gte_rtv0();
    gte_stlvnl((VECTOR *)(puVar6 + 0x38));
    *(int *)(param_1 + 0x38) = *(int *)(puVar6 + 0x38) << 9;
    *(int *)(param_1 + 0x3c) = *(int *)(puVar6 + 0x3c) << 9;
    iVar3 = *(int *)(puVar6 + 0x40);
    *(short *)(param_1 + 0x48) = sVar2;
    *(short *)(param_1 + 0x4a) = sVar4;
    *(short *)(param_1 + 0x4c) = sVar5;
    *(int *)(param_1 + 0x40) = iVar3 << 9;
  }
  return;
}



/* 800793c4 */
/* upstream candidate. Purpose unresolved */


void resident_view_set_800793c4(uint *param_1,uint param_2,uint *param_3)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = 0xffffffff;
  resident_view_mark_8007786c();
  if ((param_2 & 0x401) != 0) {
    uVar2 = *param_3 & 0x3f;
  }
  if ((param_2 & 0xdff) == 0) {
    param_1[0x31] = 0xffffffff;
    *param_1 = *param_1 & 0xfffffeff;
  }
  else {
    uVar1 = *param_1;
    *param_1 = uVar1 & 0xffffffc0;
    *param_1 = uVar1 & 0xffffffc0 | 0x100 | *param_3 & 0x3f;
    uVar1 = *param_3;
    param_1[0xd] = (uint)(param_3 + 2);
    param_1[0xe] = 0;
    param_1[0xf] = 0;
    param_1[0x10] = 0;
    *(undefined2 *)(param_1 + 0x12) = 0;
    *(undefined2 *)((int)param_1 + 0x4a) = 0;
    *(undefined2 *)(param_1 + 0x13) = 0;
    param_1[0x32] = uVar1 & 0x3f;
    uVar1 = *param_3;
    param_1[0x31] = uVar2;
    param_1[0x32] = uVar1 & 0x3f;
  }
  param_1[0x14] = param_2;
  param_1[0x34] = 0;
  param_1[0x33] = 0;
  *(undefined2 *)(param_1 + 0x35) = 0;
  *(undefined2 *)((int)param_1 + 0xd6) = 0;
  *(undefined2 *)(param_1 + 0x36) = 0;
  param_1[0x37] = 0;
  param_1[0x38] = 0;
  param_1[0x39] = 0;
  return;
}



/* 800794d8 */
/* upstream candidate. Purpose unresolved */


void resident_view_follow_player_800794d8(int param_1)

{
  undefined4 uVar1;
  
  if ((*(uint *)(*(int *)(iGp000002e0 + 0x28) + 0x50) & 0x800) == 0) {
    uVar1 = 1;
    if (param_1 != 0) {
      uVar1 = 2;
    }
    resident_view_set_800793c4(*(int *)(iGp000002e0 + 0x28),uVar1,*puGp000002e8);
    resident_view_flag_80035740(1);
  }
  return;
}



/* 8007953c */
/* upstream candidate. body: FUN_800794d8(*(undefined *)(iGp000002ec + 0x39f)); return; */


void resident_view_follow_player_by_option_8007953c(void)

{
  resident_view_follow_player_800794d8(*(undefined *)(iGp000002ec + 0x39f));
  return;
}



/* 80079540 */
/* unresolved. body: int in_v0; FUN_800794d8(*(undefined *)(in_v0 + 0x39f)); return; */


void resident_entry_80079540(void)

{
  int in_v0;
  
  resident_view_follow_player_800794d8(*(undefined *)(in_v0 + 0x39f));
  return;
}



/* 80079564 */
/* upstream candidate. Purpose unresolved */


void resident_view_end_80079564(int param_1)

{
  undefined4 local_18 [4];
  
  local_18[0] = DAT_8002474c;
  local_18[1] = DAT_80024750;
  local_18[2] = DAT_80024754;
  resident_view_set_800793c4(*(undefined4 *)(iGp000002e0 + 0x28),local_18[param_1],*puGp000002e8);
  resident_view_flag_80035740(0);
  return;
}



/* 800795c8 */
/* upstream candidate. Purpose unresolved */


void resident_view_landing_800795c8(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 0) {
    uVar1 = 0x80;
  }
  else {
    uVar1 = 0x100;
  }
  resident_view_flag_80035740(param_1 == 0);
  resident_view_set_800793c4(*(undefined4 *)(iGp000002e0 + 0x28),uVar1,*puGp000002e8);
  return;
}



/* 8007961c */
/* upstream candidate. Purpose unresolved */


void resident_view_start_8007961c(uint param_1)

{
  undefined4 uVar1;
  
  if ((param_1 & 0x6300) == 0) {
    uVar1 = 1;
    if (*(char *)(iGp000002ec + 0x39f) != '\0') {
      uVar1 = 2;
    }
  }
  else {
    uVar1 = 0x400;
  }
  resident_view_set_800793c4(*(undefined4 *)(iGp000002e0 + 0x28),uVar1,*puGp000002e8);
  resident_view_flag_80035740(1);
  return;
}



/* 80079680 */
/* upstream candidate. body: FUN_800793c4(*(undefined4 *)(iGp000002e0 + 0x28),0x200,*puGp000002e8); FUN_80035740(0); return; */


void resident_view_replay_80079680(void)

{
  resident_view_set_800793c4(*(undefined4 *)(iGp000002e0 + 0x28),0x200,*puGp000002e8);
  resident_view_flag_80035740(0);
  return;
}



/* 80079688 */
/* unresolved. Purpose unresolved */


void resident_entry_80079688(void)

{
  int in_v0;
  undefined4 *in_v1;
  
  resident_view_set_800793c4(*(undefined4 *)(in_v0 + 0x28),0x200,*in_v1);
  resident_view_flag_80035740(0);
  return;
}



/* 800796b8 */
/* upstream candidate. Purpose unresolved */


void resident_view_replay_origin_800796b8(undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(iGp000002e0 + 0x28);
  *(undefined4 *)(iVar1 + 0x10c) = *param_1;
  *(undefined4 *)(iVar1 + 0x110) = param_1[1];
  *(undefined4 *)(iVar1 + 0x114) = param_1[2];
  *(undefined2 *)(iVar1 + 0x11c) = *(undefined2 *)(param_1 + 4);
  *(undefined2 *)(iVar1 + 0x11e) = *(undefined2 *)((int)param_1 + 0x12);
  *(undefined2 *)(iVar1 + 0x120) = *(undefined2 *)(param_1 + 5);
  *(undefined4 *)(iVar1 + 0x124) = *param_2;
  *(undefined4 *)(iVar1 + 0x128) = param_2[1];
  *(undefined4 *)(iVar1 + 300) = param_2[2];
  return;
}



/* 80079730 */
/* upstream candidate. Purpose unresolved */


void resident_view_replay_subject_80079730(undefined4 *param_1,undefined4 *param_2,int param_3)

{
  int iVar1;
  
  if ((param_1 != (undefined4 *)0x0) && (param_3 != 0)) {
    iVar1 = *(int *)(iGp000002e0 + 0x28);
    *(undefined4 *)(iVar1 + 0x134) = *param_1;
    *(undefined4 *)(iVar1 + 0x138) = param_1[1];
    *(undefined4 *)(iVar1 + 0x13c) = param_1[2];
    *(undefined2 *)(iVar1 + 0x144) = *(undefined2 *)(param_1 + 4);
    *(undefined2 *)(iVar1 + 0x146) = *(undefined2 *)((int)param_1 + 0x12);
    *(undefined2 *)(iVar1 + 0x148) = *(undefined2 *)(param_1 + 5);
    *(undefined4 *)(iVar1 + 0x14c) = *param_2;
    *(undefined4 *)(iVar1 + 0x150) = param_2[1];
    *(undefined4 *)(iVar1 + 0x154) = param_2[2];
    if (*(short *)(*(int *)(iGp000002e0 + 0x28) + 0x15c) == 0) {
      *(undefined2 *)(*(int *)(iGp000002e0 + 0x28) + 0x15e) = 1;
    }
    *(short *)(*(int *)(iGp000002e0 + 0x28) + 0x15c) = (short)param_3;
    return;
  }
  *(undefined2 *)(*(int *)(iGp000002e0 + 0x28) + 0x15c) = 0;
  return;
}



/* 800797fc */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_kill_camera_800797fc(uint param_1)

{
  int iVar1;
  
  if (((((~*_DAT_800bd094 & 1) == 0) && (-1 < (int)param_1)) &&
      (*(char *)(iGp000002ec + 0x39d) != '\0')) &&
     ((~*(uint *)puGp000002e8[param_1 & 0x3f] & 0x4000) == 0)) {
    iVar1 = *(int *)(iGp000002e0 + 0x28);
    *(uint *)(iVar1 + 0xc0) = param_1 & 0x3f;
    resident_view_set_800793c4(iVar1,0x800,*puGp000002e8);
    resident_view_flag_80035740(0);
  }
  return;
}



/* 80079804 */
/* unresolved. Purpose unresolved */


void resident_entry_80079804(uint param_1)

{
  uint *in_v0;
  int iVar1;
  
  if (((((~*in_v0 & 1) == 0) && (-1 < (int)param_1)) && (*(char *)(iGp000002ec + 0x39d) != '\0')) &&
     ((~*(uint *)puGp000002e8[param_1 & 0x3f] & 0x4000) == 0)) {
    iVar1 = *(int *)(iGp000002e0 + 0x28);
    *(uint *)(iVar1 + 0xc0) = param_1 & 0x3f;
    resident_view_set_800793c4(iVar1,0x800,*puGp000002e8);
    resident_view_flag_80035740(0);
  }
  return;
}



/* 800798a8 */
/* upstream candidate. Purpose unresolved */


void resident_view_reset_800798a8(void)

{
  resident_view_init_80077880(*(undefined4 *)(iGp000002e0 + 0x28),0x128,
               (int)*(short *)(*(int *)(iGp000002e0 + 0x244) + 0xc),
               (int)*(short *)(*(int *)(iGp000002e0 + 0x244) + 0xe),*(int *)(iGp000002dc + 0xc) + 4)
  ;
  return;
}



/* 800798b0 */
/* unresolved. Purpose unresolved */


void resident_entry_800798b0(int param_1)

{
  int in_v0;
  
  resident_view_init_80077880(*(undefined4 *)(param_1 + 0x28),0x128,
               (int)*(short *)(*(int *)(param_1 + 0x244) + 0xc),
               (int)*(short *)(*(int *)(param_1 + 0x244) + 0xe),*(int *)(in_v0 + 0xc) + 4);
  return;
}



/* 800798ec */
/* upstream candidate. body: FUN_800793c4(*(undefined4 *)(iGp000002e0 + 0x28),0x1000,*puGp000002e8); FUN_80035740(0); return; */


void resident_view_fixed_800798ec(void)

{
  resident_view_set_800793c4(*(undefined4 *)(iGp000002e0 + 0x28),0x1000,*puGp000002e8);
  resident_view_flag_80035740(0);
  return;
}



/* 800798f4 */
/* unresolved. Purpose unresolved */


void resident_entry_800798f4(void)

{
  int in_v0;
  undefined4 *in_v1;
  
  resident_view_set_800793c4(*(undefined4 *)(in_v0 + 0x28),0x1000,*in_v1);
  resident_view_flag_80035740(0);
  return;
}



/* 80079924 */
/* upstream candidate. body: FUN_800793c4(*(undefined4 *)(iGp000002e0 + 0x28),0x2000,*puGp000002e8); FUN_80035740(0); return; */


void resident_view_player_80079924(void)

{
  resident_view_set_800793c4(*(undefined4 *)(iGp000002e0 + 0x28),0x2000,*puGp000002e8);
  resident_view_flag_80035740(0);
  return;
}



/* 8007992c */
/* unresolved. Purpose unresolved */


void resident_entry_8007992c(void)

{
  int in_v0;
  undefined4 *in_v1;
  
  resident_view_set_800793c4(*(undefined4 *)(in_v0 + 0x28),0x2000,*in_v1);
  resident_view_flag_80035740(0);
  return;
}



/* 8007995c */
/* upstream candidate. invokes gte_gpf0, gte_ldIR0, gte_ldsv_, read_mt */


void resident_shot_lead_point_8007995c(int **param_1,undefined4 param_2,int *param_3)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  piVar1 = param_1[2];
  iVar3 = piVar1[1];
  piVar2 = *param_1;
  gte_ldIR0(param_2);
  gte_ldsv_(*piVar1 >> 5,iVar3 >> 5,piVar1[2] >> 5);
  gte_gpf0(0);
  iVar5 = piVar2[2];
  iVar4 = *piVar2;
  read_mt(piVar2,iVar3,param_1);
  param_3[1] = iVar3 + piVar2[1];
  param_3[2] = (int)param_1 + iVar5;
  *param_3 = (int)piVar2 + iVar4;
  return;
}



/* 800799d4 */
/* upstream candidate. invokes gte_SetRotMatrix, gte_gpf0, gte_ldIR0, gte_ldsv_, gte_ldv0, gte_rtv0, gte_stlvnl, read_mt */


void resident_shot_heading_point_800799d4(int **param_1,int param_2,undefined4 param_3,int *param_4)

{
  VECTOR *r0;
  int extraout_v1;
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  undefined *puVar6;
  undefined auStack_60 [32];
  MATRIX MStack_40;
  
  puVar6 = auStack_60;
  piVar5 = *param_1;
  piVar2 = piVar5 + 4;
  resident_rot_matrix_yxz_80030778(piVar2,&MStack_40);
  iVar1 = extraout_v1;
  gte_SetRotMatrix(&MStack_40);
  *(undefined2 *)(puVar6 + 0x40) = 0;
  *(undefined2 *)(puVar6 + 0x42) = 0;
  *(short *)(puVar6 + 0x44) = (short)(param_2 >> 5);
  gte_ldv0((SVECTOR *)(puVar6 + 0x40));
  gte_rtv0();
  r0 = (VECTOR *)(puVar6 + 0x10);
  gte_stlvnl(r0);
  gte_ldIR0(param_3);
  gte_ldsv_(*(undefined4 *)(puVar6 + 0x10),*(undefined4 *)(puVar6 + 0x14),
            *(undefined4 *)(puVar6 + 0x18));
  gte_gpf0(0);
  iVar3 = piVar5[1];
  iVar4 = piVar5[2];
  read_mt(r0,iVar1,piVar2);
  *param_4 = (int)&r0->vx + *piVar5;
  param_4[1] = iVar1 + iVar3;
  param_4[2] = (int)piVar2 + iVar4;
  return;
}



/* 80079ae8 */
/* upstream candidate. Purpose unresolved */


int resident_shot_speed_80079ae8(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  
  puVar1 = *(undefined4 **)(param_1 + 8);
  iVar2 = resident_length3_80083f40(*puVar1,puVar1[1],puVar1[2]);
  return iVar2 << 3;
}



/* 80079b1c */
/* upstream candidate. visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_ground_probe_80079b1c(int *param_1,undefined2 *param_2,undefined4 *param_3)

{
  undefined2 *puVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int local_40;
  undefined4 local_3c;
  int local_38;
  int local_30;
  undefined4 local_2c;
  int local_28;
  undefined auStack_20 [4];
  undefined4 local_1c;
  
  local_40 = *param_1;
  uVar4 = (local_40 >> 0x17) + 0x80;
  uVar3 = (param_1[2] >> 0x17) + 0x80;
  if ((int)uVar4 < 0) {
    uVar4 = uVar4 & 7;
  }
  if ((int)uVar3 < 0) {
    uVar3 = uVar3 & 7;
  }
  if (0xff < (int)uVar4) {
    uVar4 = (uVar4 & 7) + 0xf8;
  }
  iVar2 = uVar3 << 8;
  if (0xff < (int)uVar3) {
    iVar2 = ((uVar3 & 7) + 0xf8) * 0x100;
  }
  if ((*(ushort *)((uVar4 + iVar2) * 2 + *(int *)(iGp000002e0 + 0x248)) & 0x1ff) == 0) {
    if (param_2 != (undefined2 *)0x0) {
      *param_2 = 0;
      param_2[1] = 0xf000;
      param_2[2] = 0;
    }
  }
  else {
    local_3c = 0xff448000;
    local_38 = param_1[2];
    local_30 = *param_1;
    local_2c = 0;
    local_28 = param_1[2];
    iVar2 = resident_ray_cell_8009a5d0(&local_40,&local_30,auStack_20,0x1f800000);
    puVar1 = _DAT_800bd0c0;
    if (iVar2 < 0x7fffffff) {
      if (param_2 != (undefined2 *)0x0) {
        *param_2 = *_DAT_800bd0c0;
        param_2[1] = puVar1[1];
        param_2[2] = puVar1[2];
      }
      if (param_3 == (undefined4 *)0x0) {
        return local_1c;
      }
      *param_3 = _DAT_800bd0c4;
      return local_1c;
    }
    if (param_2 != (undefined2 *)0x0) {
      *param_2 = 0;
      param_2[1] = 0xf000;
      param_2[2] = 0;
    }
    if (param_3 == (undefined4 *)0x0) {
      return 0;
    }
    *param_3 = 0;
  }
  return 0;
}



/* 80079cb0 */
/* upstream candidate. Purpose unresolved */


int resident_view_ground_clearance_80079cb0(int param_1)

{
  int iVar1;
  undefined auStack_18 [8];
  undefined auStack_10 [8];
  
  iVar1 = resident_ground_probe_80079b1c(param_1,auStack_18,auStack_10);
  iVar1 = (iVar1 + -0x84000) - *(int *)(param_1 + 4);
  if (-1 < iVar1) {
    iVar1 = 0;
  }
  return iVar1;
}



/* 80079cfc */
/* upstream candidate. Purpose unresolved */


void resident_view_clamp_box_80079cfc(int *param_1,int *param_2,int *param_3)

{
  if (*param_3 < *param_1) {
    *param_3 = *param_1;
  }
  if (param_3[1] < param_1[1]) {
    param_3[1] = param_1[1];
  }
  if (param_3[2] < param_1[2]) {
    param_3[2] = param_1[2];
  }
  if (*param_2 < *param_3) {
    *param_3 = *param_2;
  }
  if (param_2[1] < param_3[1]) {
    param_3[1] = param_2[1];
  }
  if (param_2[2] < param_3[2]) {
    param_3[2] = param_2[2];
  }
  return;
}



/* 80079dac */
/* upstream candidate. invokes gte_ApplyRotMatrix, gte_SetRotMatrix */


void resident_shot_offset_look_80079dac(int **param_1,int *param_2,int *param_3)

{
  short sVar1;
  short sVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  VECTOR *r1;
  undefined *puVar8;
  undefined auStack_60 [16];
  MATRIX MStack_50;
  VECTOR local_28;
  
  puVar8 = auStack_60;
  r1 = &local_28;
  local_28.vx = *param_1[1] - **param_1;
  local_28.vy = param_1[1][1] - (*param_1)[1];
  local_28.vz = param_1[1][2] - (*param_1)[2];
  resident_vector_angles_80031cd8(r1,param_3 + 4);
  resident_rot_matrix_yxz_80030778(param_3 + 4,&MStack_50);
  gte_SetRotMatrix(&MStack_50);
  iVar4 = param_2[1];
  iVar5 = param_2[2];
  piVar3 = param_1[3];
  sVar1 = *(short *)((int)piVar3 + 2);
  sVar2 = *(short *)(piVar3 + 1);
  *(short *)(puVar8 + 0x30) = *(short *)piVar3 + (short)(*param_2 >> 6);
  *(short *)(puVar8 + 0x32) = sVar1 + (short)(iVar4 >> 6);
  *(short *)(puVar8 + 0x34) = sVar2 + (short)(iVar5 >> 6);
  gte_ApplyRotMatrix((SVECTOR *)(puVar8 + 0x30),r1);
  iVar4 = *(int *)(puVar8 + 0x3c);
  iVar5 = *(int *)(puVar8 + 0x40);
  piVar3 = *param_1;
  iVar6 = piVar3[1];
  iVar7 = piVar3[2];
  *param_3 = *(int *)(puVar8 + 0x38) * 0x40 + *piVar3;
  param_3[1] = iVar4 * 0x40 + iVar6;
  param_3[2] = iVar5 * 0x40 + iVar7;
  return;
}



/* 80079f2c */
/* upstream candidate. invokes gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


void resident_shot_orbit_point_80079f2c(int **param_1,int param_2,undefined2 *param_3,int *param_4)

{
  undefined2 uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined *puVar9;
  undefined auStack_58 [16];
  MATRIX MStack_48;
  undefined2 local_28;
  undefined2 local_26;
  undefined2 local_24;
  
  puVar9 = auStack_58;
  iVar3 = *(short *)(param_1[3] + 1) * param_2 >> 0x12;
  if (0x7fff < iVar3) {
    iVar3 = 0x7fff;
  }
  if (iVar3 < -0x8000) {
    iVar3 = -0x8000;
  }
  local_28 = 0;
  local_26 = 0;
  local_24 = (undefined2)iVar3;
  resident_rot_matrix_yxz_80030778(param_3,&MStack_48);
  gte_SetRotMatrix(&MStack_48);
  gte_ldv0((SVECTOR *)(puVar9 + 0x30));
  gte_rtv0();
  gte_stlvnl((VECTOR *)(puVar9 + 0x38));
  piVar2 = *param_1;
  iVar3 = *(int *)(puVar9 + 0x38);
  iVar4 = *(int *)(puVar9 + 0x3c);
  iVar6 = *(int *)(puVar9 + 0x40);
  iVar5 = *piVar2;
  iVar7 = piVar2[1];
  iVar8 = piVar2[2];
  *(undefined2 *)(param_4 + 4) = *param_3;
  *(undefined2 *)((int)param_4 + 0x12) = param_3[1];
  uVar1 = param_3[2];
  *param_4 = iVar5 + iVar3 * 0x1000;
  param_4[1] = iVar7 + iVar4 * 0x1000;
  param_4[2] = iVar8 + iVar6 * 0x1000;
  *(undefined2 *)(param_4 + 5) = uVar1;
  return;
}



/* 8007a060 */
/* upstream candidate. Purpose unresolved */


void resident_shot_look_at_8007a060(int **param_1,int *param_2,int *param_3)

{
  int *piVar1;
  int local_20;
  int local_1c;
  int local_18;
  
  piVar1 = *param_1;
  local_20 = *piVar1 - *param_2;
  local_1c = piVar1[1] - param_2[1];
  local_18 = piVar1[2] - param_2[2];
  resident_vector_angles_80031cd8(&local_20,param_3 + 4);
  *param_3 = *param_2;
  param_3[1] = param_2[1];
  param_3[2] = param_2[2];
  return;
}



/* 8007a0f0 */
/* upstream candidate. Purpose unresolved */


undefined4 resident_shot_ahead_8007a0f0(int *param_1,int *param_2,int param_3)

{
  short sVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  
  if (*param_2 == 0) {
    param_2[7] = 0;
    *(undefined2 *)(param_2 + 5) = *(undefined2 *)(*param_1 + 0x10);
    *(undefined2 *)((int)param_2 + 0x16) = *(undefined2 *)(*param_1 + 0x12);
    *(undefined2 *)(param_2 + 6) = *(undefined2 *)(*param_1 + 0x14);
    if (param_3 < 1) {
      uVar4 = *(uint *)(iGp000002ec + 0x24) & 0xf;
      param_3 = uVar4 + 0x32;
    }
    else {
      uVar4 = 0xc;
      if (param_3 < 0xd) {
        uVar4 = param_3 >> 1;
      }
      param_3 = param_3 - uVar4;
    }
    param_2[8] = param_3;
    resident_shot_lead_point_8007995c(param_1,uVar4 << 5,param_2 + 1);
    param_2[1] = param_2[1] + *(short *)param_1[3] * 0x40;
    param_2[2] = param_2[2] + *(short *)(param_1[3] + 2) * 0x40;
    sVar1 = *(short *)(param_1[3] + 4);
    *param_2 = 1;
    param_2[3] = param_2[3] + sVar1 * 0x40;
    uVar2 = 0;
  }
  else {
    uVar2 = 0;
    if (*param_2 == 1) {
      iVar3 = param_2[7];
      param_2[7] = iVar3 + 1;
      uVar2 = 0;
      if (param_2[8] <= iVar3 + 1) {
        if (param_3 < 1) {
          *param_2 = 0;
          uVar2 = 0;
        }
        else {
          uVar2 = 1;
        }
      }
    }
  }
  return uVar2;
}



/* 8007a260 */
/* upstream candidate. Purpose unresolved */


bool resident_shot_flyby_8007a260(int param_1,int *param_2,int param_3)

{
  short sVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  if (*param_2 == 0) {
    param_2[7] = 0;
    if (param_3 < 1) {
      uVar5 = *(uint *)(iGp000002ec + 0x24) & 0x1f;
      iVar4 = uVar5 + 0x1e;
      iVar3 = uVar5 + 0x78;
    }
    else {
      iVar4 = 0x1e;
      if (param_3 < 0x1f) {
        iVar4 = param_3 >> 1;
      }
      iVar3 = param_3 - iVar4;
    }
    param_2[8] = iVar3;
    resident_shot_lead_point_8007995c(param_1,iVar4 << 5,param_2 + 1);
    param_2[1] = param_2[1] + **(short **)(param_1 + 0xc) * 0x20;
    param_2[2] = param_2[2] + *(short *)(*(int *)(param_1 + 0xc) + 2) * 0x20;
    sVar1 = *(short *)(*(int *)(param_1 + 0xc) + 4);
    *param_2 = 1;
    param_2[3] = param_2[3] + sVar1 * 0x20;
  }
  else if (*param_2 != 1) {
    return false;
  }
  resident_shot_look_at_8007a060(param_1,param_2 + 1,param_2 + 1);
  iVar3 = param_2[7];
  param_2[7] = iVar3 + 1;
  bVar2 = false;
  if (param_2[8] <= iVar3 + 1) {
    if (param_3 < 1) {
      *param_2 = 0;
    }
    bVar2 = param_3 >= 1;
  }
  return bVar2;
}



/* 8007a3b4 */
/* upstream candidate. visible returns 0 / invokes trap */


undefined4 resident_shot_crane_8007a3b4(int **param_1,int *param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  uVar2 = 0;
  if (*param_2 == 0) {
    param_2[7] = 0;
    if (param_3 < 1) {
      param_2[8] = 0x96;
    }
    else {
      param_2[8] = param_3;
    }
    *param_2 = 1;
  }
  else if (*param_2 != 1) {
    return 0;
  }
  iVar1 = param_2[8];
  iVar3 = (param_2[7] << 0xe) / iVar1;
  if (iVar1 == 0) {
    trap(0x1c00);
  }
  if ((iVar1 == -1) && (param_2[7] << 0xe == -0x80000000)) {
    trap(0x1800);
  }
  if (0x1000 < iVar3) {
    iVar3 = 0x1000;
  }
  iVar3 = ((int)((uint)(ushort)(&DAT_800104ac)[iVar3 * 2 - 0x1000U & 0x3fff] << 0x10) >> 0x13) +
          0x800;
  iVar1 = (*(short *)(*(int *)(iGp000002e0 + 0x28) + 0x28) + -1000 >> 1) + ((*param_1)[1] >> 0xc);
  if (iVar1 < 0) {
    iVar1 = 0;
  }
  iVar4 = iVar1 * iVar3;
  if (0x7fff < iVar1) {
    iVar4 = iVar3 * 0x7fff;
  }
  param_2[1] = **param_1;
  param_2[2] = (*param_1)[1] + ((iVar4 >> 0xc) + 200) * -0x1000;
  iVar1 = param_2[7];
  iVar3 = (*param_1)[2];
  *(undefined2 *)(param_2 + 5) = 0xf000;
  *(undefined2 *)((int)param_2 + 0x16) = 0;
  *(undefined2 *)(param_2 + 6) = 0;
  param_2[7] = iVar1 + 1;
  param_2[3] = iVar3;
  if ((0 < param_3) && (uVar2 = 0, param_2[8] <= iVar1 + 1)) {
    uVar2 = 1;
  }
  return uVar2;
}



/* 8007a52c */
/* upstream candidate. invokes trap */


bool resident_shot_pass_8007a52c(int param_1,int *param_2,int param_3)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  if (*param_2 == 0) {
    param_2[7] = 0;
    *param_2 = 1;
    if (param_3 < 1) {
      param_2[8] = 0x1c2;
    }
    else {
      param_2[8] = param_3;
    }
    iVar2 = resident_shot_speed_80079ae8(param_1);
    param_2[10] = iVar2;
    if (iVar2 < 0x2a000) {
      param_2[10] = 0x2a000;
    }
  }
  else if (*param_2 != 1) {
    return false;
  }
  iVar2 = param_2[8] >> 1;
  iVar3 = (param_2[7] - iVar2) * 0x1e0;
  if (iVar2 == 0) {
    trap(0x1c00);
  }
  if ((iVar2 == -1) && (iVar3 == -0x80000000)) {
    trap(0x1800);
  }
  piVar4 = param_2 + 1;
  resident_shot_heading_point_800799d4(param_1,param_2[10],-(iVar3 / iVar2),piVar4);
  param_2[1] = param_2[1] + **(short **)(param_1 + 0xc) * -0x40;
  param_2[2] = param_2[2] + *(short *)(*(int *)(param_1 + 0xc) + 2) * -0x40;
  param_2[3] = param_2[3] + *(short *)(*(int *)(param_1 + 0xc) + 4) * -0x40;
  resident_shot_look_at_8007a060(param_1,piVar4,piVar4);
  iVar2 = param_2[7];
  param_2[7] = iVar2 + 1;
  bVar1 = false;
  if (param_2[8] <= iVar2 + 1) {
    if (param_3 < 1) {
      *param_2 = 0;
    }
    bVar1 = param_3 >= 1;
  }
  return bVar1;
}



/* 8007a6cc */
/* upstream candidate. invokes trap */


bool resident_shot_orbit_8007a6cc(int *param_1,int *param_2,int param_3)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  
  if (*param_2 == 0) {
    param_2[7] = 0;
    *param_2 = 1;
    if (param_3 < 1) {
      param_2[8] = 0x140;
    }
    else {
      param_2[8] = param_3;
    }
    param_2[9] = (uint)*(byte *)(iGp000002ec + 0x24);
  }
  else if (*param_2 != 1) {
    return false;
  }
  iVar4 = param_2[8] >> 1;
  iVar2 = (param_2[7] - iVar4) * 0x1000;
  iVar7 = iVar2 / iVar4;
  if (iVar4 == 0) {
    trap(0x1c00);
  }
  if ((iVar4 == -1) && (iVar2 == -0x80000000)) {
    trap(0x1800);
  }
  uVar5 = param_2[9];
  iVar2 = iVar7;
  if (iVar7 < 0) {
    iVar2 = -iVar7;
  }
  uVar3 = uVar5 & 3;
  iVar4 = 0;
  if (((uVar5 & 0x80) != 0) && (iVar4 = iVar7, (uVar5 & 0x40) == 0)) {
    iVar4 = -iVar7;
    uVar5 = param_2[9];
  }
  iVar6 = 0;
  if (((uVar5 & 0x20) != 0) && (iVar6 = iVar7, (uVar5 & 0x10) == 0)) {
    iVar6 = -iVar7;
  }
  local_20 = (undefined2)iVar4;
  local_1e = (undefined2)iVar6;
  local_1c = 0;
  resident_shot_orbit_point_80079f2c(param_1,(0x4000 - (short)(&DAT_800104ac)[iVar2 + 0x1000U & 0x3fff]) * (uVar3 + 1) +
                       0x1000,&local_20,param_2 + 1);
  if ((param_2[9] & 8U) != 0) {
    if ((param_2[9] & 4U) == 0) {
      *(short *)(param_2 + 6) = -*(short *)(*param_1 + 0x14);
    }
    else {
      *(undefined2 *)(param_2 + 6) = *(undefined2 *)(*param_1 + 0x14);
    }
  }
  iVar2 = param_2[7];
  param_2[7] = iVar2 + 1;
  bVar1 = false;
  if (param_2[8] <= iVar2 + 1) {
    if (param_3 < 1) {
      *param_2 = 0;
    }
    bVar1 = param_3 >= 1;
  }
  return bVar1;
}



/* 8007a8c4 */
/* upstream candidate. visible returns 0 */


undefined4 resident_shot_chase_8007a8c4(int *param_1,int *param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  undefined4 uVar4;
  
  uVar4 = 0;
  if (*param_2 == 0) {
    param_2[7] = 0;
    *param_2 = 1;
    if (param_3 < 1) {
      param_2[8] = 0xf0;
    }
    else {
      param_2[8] = param_3;
    }
    iVar2 = resident_shot_speed_80079ae8(param_1);
    param_2[10] = iVar2;
    uVar1 = *(uint *)(iGp000002ec + 0x24);
    param_2[9] = uVar1 & 0xf;
    if ((uVar1 & 1) == 0) {
      if (param_2[10] < 0x31000) {
        param_2[10] = 0x31000;
      }
    }
    else if (param_2[10] < 0x4000) {
      param_2[10] = 0x4000;
    }
  }
  else if (*param_2 != 1) {
    return 0;
  }
  iVar2 = 0x80;
  if ((param_2[9] & 1U) != 0) {
    iVar2 = -0x80;
  }
  piVar3 = param_2 + 1;
  resident_shot_heading_point_800799d4(param_1,param_2[10],-iVar2,piVar3);
  param_2[1] = param_2[1] + *(short *)param_1[3] * -0x40;
  param_2[2] = param_2[2] + *(short *)(param_1[3] + 2) * -0x40;
  param_2[3] = param_2[3] + *(short *)(param_1[3] + 4) * -0x40;
  resident_shot_look_at_8007a060(param_1,piVar3,piVar3);
  if ((param_2[9] & 8U) != 0) {
    if ((param_2[9] & 4U) == 0) {
      *(short *)(param_2 + 6) = -*(short *)(*param_1 + 0x14);
    }
    else {
      *(undefined2 *)(param_2 + 6) = *(undefined2 *)(*param_1 + 0x14);
    }
  }
  iVar2 = param_2[7];
  param_2[7] = iVar2 + 1;
  if ((0 < param_3) && (uVar4 = 0, param_2[8] <= iVar2 + 1)) {
    uVar4 = 1;
  }
  return uVar4;
}



/* 8007aab4 */
/* upstream candidate. visible returns 0 */


undefined4 resident_shot_side_8007aab4(int *param_1,int *param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int local_28;
  int local_24;
  undefined4 local_20;
  
  uVar3 = 0;
  if (*param_2 == 0) {
    param_2[7] = 0;
    *param_2 = 1;
    uVar1 = *(uint *)(iGp000002ec + 0x24);
    param_2[8] = param_3;
    param_2[10] = 0;
    param_2[9] = uVar1 & 0xf;
  }
  else if (*param_2 != 1) {
    return 0;
  }
  resident_distance_80083dfc(*param_1,param_1[1]);
  if (param_2[10] != 0) {
    param_2[10] = param_2[10] + -1;
  }
  local_20 = 0xfffb0000;
  local_28 = (short)(&DAT_800104ac)[*(ushort *)(*param_1 + 0x14) & 0x3fff] * 10;
  local_24 = ((short)(&DAT_800104ac)[*(ushort *)(*param_1 + 0x10) & 0x3fff] * 0xf >> 1) + -0x14000;
  resident_shot_offset_look_80079dac(param_1,&local_28,param_2 + 1);
  if ((param_2[9] & 8U) != 0) {
    if ((param_2[9] & 4U) == 0) {
      *(short *)(param_2 + 6) = -*(short *)(*param_1 + 0x14);
    }
    else {
      *(undefined2 *)(param_2 + 6) = *(undefined2 *)(*param_1 + 0x14);
    }
  }
  iVar2 = param_2[7];
  param_2[7] = iVar2 + 1;
  if ((param_3 != 0) && (uVar3 = 0, param_2[8] <= iVar2 + 1)) {
    uVar3 = 1;
  }
  return uVar3;
}



/* 8007ac50 */
/* upstream candidate. visible returns 0 / invokes trap */


undefined4 resident_shot_sweep_8007ac50(int *param_1,int *param_2,int param_3)

{
  undefined4 uVar1;
  int iVar2;
  int local_28;
  undefined4 local_24;
  undefined4 local_20;
  
  if (*param_2 == 0) {
    param_2[7] = 0;
    *param_2 = 1;
    param_2[9] = *(uint *)(iGp000002ec + 0x24) & 0xf;
    if (param_3 < 1) {
      param_2[8] = 0x3c;
    }
    else {
      param_2[8] = param_3;
    }
  }
  else if (*param_2 != 1) {
    return 0;
  }
  iVar2 = param_2[8];
  if (iVar2 == 0) {
    trap(0x1c00);
  }
  if ((iVar2 == -1) && (param_2[7] << 0xc == -0x80000000)) {
    trap(0x1800);
  }
  iVar2 = ((int)((uint)(ushort)(&DAT_800104ac)
                               [(0x1000 - (param_2[7] << 0xc) / iVar2) * 2 - 0x1000U & 0x3fff] <<
                0x10) >> 0x13) + 0x800;
  local_28 = 0;
  if ((param_2[9] & 2U) != 0) {
    if ((param_2[9] & 1U) == 0) {
      iVar2 = iVar2 * -0x78000;
    }
    else {
      iVar2 = iVar2 * 0x78000;
    }
    local_28 = iVar2 >> 0xc;
  }
  local_20 = 0xfffb0000;
  local_24 = 0xfffec000;
  resident_shot_offset_look_80079dac(param_1,&local_28,param_2 + 1);
  if ((param_2[9] & 8U) != 0) {
    if ((param_2[9] & 4U) == 0) {
      *(short *)(param_2 + 6) = -*(short *)(*param_1 + 0x14);
    }
    else {
      *(undefined2 *)(param_2 + 6) = *(undefined2 *)(*param_1 + 0x14);
    }
  }
  if (param_2[7] < param_2[8]) {
    param_2[7] = param_2[7] + 1;
  }
  uVar1 = 0;
  if ((0 < param_3) && (uVar1 = 0, param_2[8] <= param_2[7])) {
    uVar1 = 1;
  }
  return uVar1;
}



/* 8007ae40 */
/* upstream candidate. Purpose unresolved */


void resident_replay_follow_8007ae40(undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  
  iVar6 = (int)*(short *)(param_2 + 4);
  iVar5 = (int)*(short *)((int)param_2 + 0x12);
  iVar7 = (int)*(short *)((int)param_1 + 0x12);
  iVar4 = (int)*(short *)(param_2 + 5);
  iVar10 = (int)*(short *)(param_1 + 4);
  iVar8 = (int)*(short *)(param_1 + 5);
  iVar1 = iVar5 - iVar7;
  if (iVar5 - iVar7 < -0x2000) {
    iVar5 = iVar5 + 0x4000;
    iVar1 = iVar5 - iVar7;
  }
  if (0x2000 < iVar1) {
    iVar5 = iVar5 + -0x4000;
  }
  iVar1 = iVar4 - iVar8;
  if (iVar4 - iVar8 < -0x2000) {
    iVar4 = iVar4 + 0x4000;
    iVar1 = iVar4 - iVar8;
  }
  iVar2 = iVar6 - iVar10;
  if (0x2000 < iVar1) {
    iVar4 = iVar4 + -0x4000;
  }
  if (iVar2 < 0) {
    iVar2 = iVar10 - iVar6;
  }
  iVar2 = iVar2 + 1 >> 4;
  iVar1 = iVar5 - iVar7;
  if (iVar1 < 0) {
    iVar1 = iVar7 - iVar5;
  }
  iVar9 = iVar1 + 1 >> 3;
  iVar1 = iVar4 - iVar8;
  if (iVar1 < 0) {
    iVar1 = iVar8 - iVar4;
  }
  iVar1 = iVar1 + 1 >> 4;
  if (iVar6 < iVar10) {
    iVar6 = iVar6 + iVar2;
  }
  if (iVar10 < iVar6) {
    iVar6 = iVar6 - iVar2;
  }
  if (iVar5 < iVar7) {
    iVar5 = iVar5 + iVar9;
  }
  if (iVar7 < iVar5) {
    iVar5 = iVar5 - iVar9;
  }
  if (iVar4 < iVar8) {
    iVar4 = iVar4 + iVar1;
  }
  iVar3 = iVar6 - iVar10;
  if (iVar8 < iVar4) {
    iVar4 = iVar4 - iVar1;
  }
  if (iVar3 < 0) {
    iVar3 = iVar10 - iVar6;
  }
  if (iVar3 < iVar2) {
    iVar6 = iVar2;
  }
  iVar10 = iVar5 - iVar7;
  if (iVar10 < 0) {
    iVar10 = iVar7 - iVar5;
  }
  if (iVar10 < iVar9) {
    iVar5 = iVar9;
  }
  if (iVar4 - iVar8 < 0) {
    if (iVar8 - iVar4 < iVar1) goto LAB_8007afc8;
  }
  else {
    if (iVar1 <= iVar4 - iVar8) {
      *(short *)(param_2 + 4) = (short)iVar6;
      goto LAB_8007afd0;
    }
LAB_8007afc8:
    iVar4 = iVar1;
  }
  *(short *)(param_2 + 4) = (short)iVar6;
LAB_8007afd0:
  *(short *)((int)param_2 + 0x12) = (short)iVar5;
  *(short *)(param_2 + 5) = (short)iVar4;
  *param_2 = *param_1;
  param_2[1] = param_1[1];
  param_2[2] = param_1[2];
  return;
}



/* 8007affc */
/* upstream candidate. indirect call expression */


void resident_replay_director_8007affc(int param_1)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  uint uVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  uint local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  
  uVar5 = *(uint *)(iGp000002ec + 300);
  local_2c = 0x1c2;
  local_30 = 0xffffffff;
  if ((*(uint *)(iGp000002ec + 0x128) & 0x209b00) != 0) {
    local_2c = 0;
  }
  if ((*(uint *)(iGp000002ec + 0x128) & 0x100) != 0) {
    local_30 = 0;
  }
  if ((*(uint *)(iGp000002ec + 0x128) & 0x200) != 0) {
    local_30 = 3;
  }
  if ((*(uint *)(iGp000002ec + 0x128) & 0x800) != 0) {
    local_30 = 1;
  }
  if ((*(uint *)(iGp000002ec + 0x128) & 0x1000) != 0) {
    local_30 = 2;
  }
  if ((*(uint *)(iGp000002ec + 0x128) & 0x8000) != 0) {
    local_30 = 4;
  }
  if ((*(uint *)(iGp000002ec + 0x128) & 0x200000) != 0) {
    local_30 = 5;
  }
  if ((*(short *)(param_1 + 0x15c) == 0) || ((*(uint *)(iGp000002ec + 0x24) & 0x100) == 0)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  local_1c = param_1 + 0x2c;
  if (*(short *)(param_1 + 0x15c) == 2) {
    bVar1 = false;
  }
  iVar3 = param_1 + 0x10c;
  iVar6 = param_1 + 0x134;
  iVar2 = param_1 + 0x124;
  if ((bVar1) && (iVar3 = param_1 + 0x134, iVar6 = param_1 + 0x10c, iVar2 = param_1 + 0x14c, !bVar1)
     ) {
    iVar3 = local_28;
    iVar6 = local_24;
    iVar2 = local_20;
  }
  local_20 = iVar2;
  local_24 = iVar6;
  local_28 = iVar3;
  if (*(int *)(param_1 + 0xcc) == 0) {
    resident_view_mark_8007786c(param_1);
    *(undefined4 *)(param_1 + 0x160) = 0;
    *(undefined4 *)(param_1 + 0xf4) = *(undefined4 *)(param_1 + 4);
    *(undefined4 *)(param_1 + 0xf8) = *(undefined4 *)(param_1 + 8);
    *(undefined4 *)(param_1 + 0xfc) = *(undefined4 *)(param_1 + 0xc);
    *(undefined2 *)(param_1 + 0x104) = *(undefined2 *)(param_1 + 0x14);
    *(undefined2 *)(param_1 + 0x106) = *(undefined2 *)(param_1 + 0x16);
    *(undefined2 *)(param_1 + 0x108) = *(undefined2 *)(param_1 + 0x18);
    if ((int)local_30 < 0) {
      local_30 = (uint)(byte)(&DAT_800b4104)[*(uint *)(param_1 + 0xf0) & 0x1f];
      *(uint *)(param_1 + 0xf0) = *(uint *)(param_1 + 0xf0) + 1;
    }
    *(uint *)(param_1 + 0xec) = local_30;
    if ((~*puGp000002e0 & 0x10) == 0) {
      if (*(short *)(param_1 + 0x15c) == 0) {
        iVar6 = *(int *)(param_1 + 0xec) % 3;
        iVar3 = -0x7ff4bf14;
        goto LAB_8007b32c;
      }
      ppcGp00000534 = (code **)&gp0x000002b4;
    }
    else if (*(short *)(param_1 + 0x15c) == 0) {
      iVar6 = *(int *)(param_1 + 0xec) % 6;
      iVar3 = -0x7ff4bf54;
LAB_8007b32c:
      ppcGp00000534 = (code **)(iVar6 * 8 + iVar3);
    }
    else {
      ppcGp00000534 = (code **)((*(int *)(param_1 + 0xec) % 2) * 8 + -0x7ff4bf24);
    }
    *(undefined4 *)(param_1 + 0xcc) = 1;
  }
  else if (*(int *)(param_1 + 0xcc) != 1) goto LAB_8007b3e4;
  if (*(short *)(ppcGp00000534 + 1) < local_2c) {
    local_2c = (int)*(short *)(ppcGp00000534 + 1);
  }
  iVar3 = (**ppcGp00000534)(&local_28,param_1 + 0x160,local_2c);
  if (*(short *)((int)ppcGp00000534 + 6) == 1) {
    resident_replay_follow_8007ae40(param_1 + 0x164,param_1 + 0xf4);
    *(int *)(param_1 + 0x34) = param_1 + 0xf4;
  }
  else {
    *(int *)(param_1 + 0x34) = param_1 + 0x164;
  }
  if (((iVar3 != 0) || ((uVar5 & 0x209b80) != 0)) || (*(short *)(param_1 + 0x15e) != 0)) {
    *(undefined2 *)(param_1 + 0x15e) = 0;
    *(undefined4 *)(param_1 + 0xcc) = 0;
  }
LAB_8007b3e4:
  puVar4 = *(undefined4 **)(param_1 + 0x34);
  uVar8 = puVar4[1];
  uVar9 = puVar4[2];
  uVar7 = puVar4[3];
  *(undefined4 *)(param_1 + 4) = *puVar4;
  *(undefined4 *)(param_1 + 8) = uVar8;
  *(undefined4 *)(param_1 + 0xc) = uVar9;
  *(undefined4 *)(param_1 + 0x10) = uVar7;
  uVar7 = puVar4[5];
  *(undefined4 *)(param_1 + 0x14) = puVar4[4];
  *(undefined4 *)(param_1 + 0x18) = uVar7;
  return;
}



/* 8007b438 */
/* upstream candidate. loop */


void resident_view_update_8007b438(uint *param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint **ppuVar10;
  uint *puVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  
  uVar4 = param_1[1];
  uVar5 = param_1[2];
  uVar6 = param_1[3];
  sVar1 = *(short *)(param_1 + 5);
  sVar2 = *(short *)((int)param_1 + 0x16);
  sVar3 = *(short *)(param_1 + 6);
  iVar7 = (int)*(short *)(param_1 + 0x2d);
  if (iVar7 < 0) {
    iVar7 = -iVar7;
  }
  if (iVar7 < 0x31) {
    iVar7 = (int)*(short *)((int)param_1 + 0xb6);
    if (iVar7 < 0) {
      iVar7 = -iVar7;
    }
    if (0x30 < iVar7) goto LAB_8007b4f4;
    iVar7 = (int)*(short *)(param_1 + 0x2e);
    if (iVar7 < 0) {
      iVar7 = -iVar7;
    }
    if (0x30 < iVar7) goto LAB_8007b4f4;
    uVar8 = *param_1 & 0xfffffdff;
  }
  else {
LAB_8007b4f4:
    uVar8 = *param_1 | 0x200;
  }
  *param_1 = uVar8;
  if ((*puGp000002e0 & 0x40) != 0) {
    *puGp000002e0 = *puGp000002e0 & 0xffffffbf;
    puGp000002ec[0x4a] = puGp000002ec[0x4a] & 0xfff0ffff;
    puGp000002ec[0x4c] = puGp000002ec[0x4c] & 0xfff0ffff;
    puGp000002ec[0x4b] = puGp000002ec[0x4b] & 0xfff0ffff;
  }
  uVar8 = param_1[0x14];
  if (uVar8 == 0x100) {
    resident_cam_orbit_sway_800791e8(param_1);
  }
  else if ((int)uVar8 < 0x101) {
    if (uVar8 == 0x10) {
      resident_cam_orbit_turn_80078b28(param_1);
    }
    else if ((int)uVar8 < 0x11) {
      if (uVar8 == 2) {
        resident_cam_look_80077dd0(param_1);
        if ((puGp000002ec[0x4b] & 0x4000) != 0) {
          resident_view_set_800793c4(param_1,1,*puGp000002e8);
          *(undefined *)((int)puGp000002ec + 0x39f) = 0;
        }
      }
      else if ((int)uVar8 < 3) {
        if ((uVar8 == 1) && (resident_cam_chase_80077a30(param_1), (puGp000002ec[0x4b] & 0x4000) != 0)) {
          resident_view_set_800793c4(param_1,2,puGp000002e8[*param_1 & 0x3f]);
          *(undefined *)((int)puGp000002ec + 0x39f) = 1;
        }
      }
      else if (uVar8 == 4) {
        resident_cam_spin_8007895c(param_1);
      }
    }
    else if (uVar8 == 0x40) {
      resident_cam_orbit_pull_80078fdc(param_1);
    }
    else if (((int)uVar8 < 0x41) && (uVar8 == 0x20)) {
      resident_cam_orbit_rise_80078d70(param_1);
    }
  }
  else if (uVar8 != 0x1000) {
    if ((int)uVar8 < 0x1001) {
      if (uVar8 == 0x400) {
        resident_cam_chase_80077a30(param_1);
        goto LAB_8007b990;
      }
      if ((int)uVar8 < 0x401) {
        if (uVar8 == 0x200) {
          resident_replay_director_8007affc(param_1);
          resident_replay_look_8007867c(param_1);
          if (*(char *)((int)puGp000002ec + 0x3a5) == '\0') {
            *param_1 = *param_1 | 0x800;
          }
        }
        goto LAB_8007b990;
      }
      if (uVar8 != 0x800) goto LAB_8007b990;
      resident_cam_target_80078234(param_1,param_1[0x30]);
      uVar8 = puGp000002ec[0x4b];
      if (((~*puGp000002ec & 0x20000000) == 0) ||
         ((uVar9 = param_1[0x34], param_1[0x34] = uVar9 + 1, (int)(uVar9 + 1) < 0xb5 &&
          ((uVar8 & 0x60f800) == 0)))) goto LAB_8007b990;
      uVar12 = 1;
      if (*(char *)((int)puGp000002ec + 0x39f) != '\0') {
        uVar12 = 2;
      }
      uVar13 = *puGp000002e8;
    }
    else {
      if (uVar8 != 0x20000000) {
        if (((0x20000000 < (int)uVar8) && (uVar8 == 0x40000000)) &&
           (resident_cam_debug_free_80077004(param_1 + 1,param_1 + 0x19,param_1 + 0x15,
                         *(undefined2 *)((int)puGp000002ec + 0x5e)),
           (puGp000002ec[0x4b] & 0x4000) != 0)) {
          uVar8 = (*param_1 & 0x3f) + 1;
          if (uVar8 < 0x40) {
            ppuVar10 = (uint **)(puGp000002e8 + uVar8);
            do {
              uVar8 = uVar8 + 1;
              if ((~**ppuVar10 & 0x4000) == 0) {
                resident_view_set_800793c4(param_1,0x20000000);
                break;
              }
              ppuVar10 = ppuVar10 + 1;
            } while ((int)uVar8 < 0x40);
          }
        }
        goto LAB_8007b990;
      }
      if ((*(ushort *)((int)puGp000002ec + 0x5e) & 0x8000) == 0) {
        resident_cam_look_80077dd0(param_1);
      }
      else {
        resident_cam_debug_orbit_8007754c(param_1,*(undefined2 *)((int)puGp000002ec + 0x5e));
      }
      if ((puGp000002ec[0x4b] & 0x4000) == 0) goto LAB_8007b990;
      uVar8 = (*param_1 & 0x3f) + 1;
      if (uVar8 < 0x40) {
        ppuVar10 = (uint **)(puGp000002e8 + uVar8);
        do {
          if ((~**ppuVar10 & 0x4000) == 0) {
            resident_view_set_800793c4(param_1,param_1[0x14]);
            break;
          }
          uVar8 = uVar8 + 1;
          ppuVar10 = ppuVar10 + 1;
        } while ((int)uVar8 < 0x40);
      }
      if (uVar8 != 0x40) goto LAB_8007b990;
      uVar13 = *puGp000002e8;
      uVar12 = 1;
    }
    resident_view_set_800793c4(param_1,uVar12,uVar13);
    resident_view_flag_80035740(1);
  }
LAB_8007b990:
  if ((*param_1 & 0x100) != 0) {
    puVar11 = (uint *)param_1[0xd];
    param_1[1] = *puVar11;
    param_1[2] = puVar11[1];
    param_1[3] = puVar11[2];
    param_1[1] = param_1[1] + param_1[0xe];
    param_1[2] = param_1[2] + param_1[0xf];
    param_1[3] = param_1[3] + param_1[0x10];
    *(undefined2 *)(param_1 + 5) = *(undefined2 *)(puVar11 + 4);
    *(undefined2 *)((int)param_1 + 0x16) = *(undefined2 *)((int)puVar11 + 0x12);
    *(undefined2 *)(param_1 + 6) = *(undefined2 *)(puVar11 + 5);
    *(short *)(param_1 + 5) = *(short *)(param_1 + 5) + *(short *)(param_1 + 0x12);
    *(short *)((int)param_1 + 0x16) =
         *(short *)((int)param_1 + 0x16) + *(short *)((int)param_1 + 0x4a);
    *(short *)(param_1 + 6) = *(short *)(param_1 + 6) + *(short *)(param_1 + 0x13);
    if (0x1000 < *(short *)(param_1 + 5)) {
      *(short *)(param_1 + 5) = 0x2000 - *(short *)(param_1 + 5);
      *(short *)((int)param_1 + 0x16) = *(short *)((int)param_1 + 0x16) + 0x2000;
      *(short *)(param_1 + 6) = *(short *)(param_1 + 6) + 0x2000;
    }
    if (*(short *)(param_1 + 5) < -0x1000) {
      *(short *)(param_1 + 5) = -0x2000 - *(short *)(param_1 + 5);
      *(short *)((int)param_1 + 0x16) = *(short *)((int)param_1 + 0x16) + 0x2000;
      *(short *)(param_1 + 6) = *(short *)(param_1 + 6) + 0x2000;
    }
    if (0x1fff < *(short *)((int)param_1 + 0x16)) {
      *(short *)((int)param_1 + 0x16) = *(short *)((int)param_1 + 0x16) + -0x4000;
    }
    if (*(short *)((int)param_1 + 0x16) < -0x2000) {
      *(short *)((int)param_1 + 0x16) = *(short *)((int)param_1 + 0x16) + 0x4000;
    }
    if (0x1fff < *(short *)(param_1 + 6)) {
      *(short *)(param_1 + 6) = *(short *)(param_1 + 6) + -0x4000;
    }
    if (*(short *)(param_1 + 6) < -0x2000) {
      *(short *)(param_1 + 6) = *(short *)(param_1 + 6) + 0x4000;
    }
  }
  uVar8 = *param_1;
  if (((uVar8 & 0x800) != 0) && ((~uVar8 & 0x1000) != 0)) {
    *param_1 = uVar8 & 0xfffff7ff;
    if ((~*puGp000002e0 & 0x10) == 0) {
      resident_view_clamp_box_80079cfc(param_1 + 0x1f,param_1 + 0x23,param_1 + 1);
    }
    else {
      iVar7 = resident_view_ground_clearance_80079cb0(param_1 + 1);
      param_1[2] = param_1[2] + iVar7;
    }
  }
  if ((~*param_1 & 0x400) == 0) {
    *param_1 = *param_1 & 0xfffffbff;
    param_1[0x27] = 0;
    param_1[0x28] = 0;
    param_1[0x29] = 0;
    *(undefined2 *)(param_1 + 0x2b) = 0;
    *(undefined2 *)((int)param_1 + 0xae) = 0;
    *(undefined2 *)(param_1 + 0x2c) = 0;
  }
  else {
    param_1[0x27] = param_1[1] - uVar4;
    param_1[0x28] = param_1[2] - uVar5;
    param_1[0x29] = param_1[3] - uVar6;
    *(short *)(param_1 + 0x2b) = *(short *)(param_1 + 5) - sVar1;
    *(short *)((int)param_1 + 0xae) = *(short *)((int)param_1 + 0x16) - sVar2;
    *(short *)(param_1 + 0x2c) = *(short *)(param_1 + 6) - sVar3;
  }
  if ((*puGp000002ec & 1) != 0) {
    resident_debug_view_text_80077460(param_1);
  }
  return;
}



/* 8007bc88 */
/* upstream candidate. loop / visible returns 0xffffffff, param_1 */


uint resident_trail_a_push_8007bc88(uint param_1,uint *param_2)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  
  uVar3 = *puGp0000053c;
  if (param_1 == 0xffffffff) {
    if (uVar3 == 0xffffffff) {
      return 0xffffffff;
    }
    param_1 = 0;
    if ((uVar3 & 1) != 0) {
      uVar1 = 1;
      do {
        param_1 = uVar1;
        uVar1 = param_1 + 1;
      } while ((uVar3 & 1 << (param_1 & 0x1f)) != 0);
    }
    puVar2 = puGp0000053c + param_1 * 0x242 + 1;
    puVar2[1] = 0;
    *puVar2 = 0;
    *puGp0000053c = uVar3 | 1 << (param_1 & 0x1f);
  }
  else {
    if ((~uVar3 & 1 << (param_1 & 0x1f)) != 0) {
      return 0xffffffff;
    }
    puVar2 = puGp0000053c + param_1 * 0x242 + 1;
  }
  if (0x1f < (int)(*puVar2 - puVar2[1])) {
    return param_1;
  }
  puVar2[(*puVar2 & 0x1f) + 2] = 0;
  puVar2[(*puVar2 & 0x1f) + 0x22] = 0x5a;
  uVar3 = *puVar2;
  *puVar2 = uVar3 + 1;
  puVar2 = puVar2 + (uVar3 & 0x1f) * 0x10 + 0x42;
  *puVar2 = *param_2;
  puVar2[1] = param_2[1];
  puVar2[2] = param_2[2];
  puVar2[4] = param_2[4];
  puVar2[5] = param_2[5];
  puVar2[6] = param_2[6];
  puVar2[8] = param_2[8];
  puVar2[9] = param_2[9];
  puVar2[10] = param_2[10];
  puVar2[0xc] = param_2[0xc];
  puVar2[0xd] = param_2[0xd];
  puVar2[0xe] = param_2[0xe];
  return param_1;
}



/* 8007be3c */
/* upstream candidate. visible returns param_1, 0xffffffff */


uint resident_trail_a_replace_8007be3c(uint param_1,uint *param_2)

{
  uint *puVar1;
  
  if ((-1 < (int)param_1) && ((~*puGp0000053c & 1 << (param_1 & 0x1f)) == 0)) {
    puVar1 = puGp0000053c + param_1 * 0x242 + 1 +
             (puGp0000053c[param_1 * 0x242 + 1] - 1 & 0x1f) * 0x10 + 0x42;
    *puVar1 = *param_2;
    puVar1[1] = param_2[1];
    puVar1[2] = param_2[2];
    puVar1[4] = param_2[4];
    puVar1[5] = param_2[5];
    puVar1[6] = param_2[6];
    puVar1[8] = param_2[8];
    puVar1[9] = param_2[9];
    puVar1[10] = param_2[10];
    puVar1[0xc] = param_2[0xc];
    puVar1[0xd] = param_2[0xd];
    puVar1[0xe] = param_2[0xe];
    return param_1;
  }
  return 0xffffffff;
}



/* 8007bf30 */
/* upstream candidate. loop */


void resident_trails_age_weapons_8007bf30(void)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  uint *puVar4;
  uint uVar5;
  uint uVar6;
  
  uVar5 = 0;
  puVar3 = puGp0000053c + 1;
  puVar4 = puGp0000053c + 2;
  uVar6 = *puGp0000053c;
  do {
    if ((uVar6 & 1 << (uVar5 & 0x1f)) != 0) {
      uVar2 = *puVar4;
      if ((int)uVar2 < (int)*puVar3) {
        do {
          uVar1 = uVar2 & 0x1f;
          puVar3[uVar1 + 2] = puVar3[uVar1 + 2] + 1;
          puVar3[uVar1 + 0x22] = puVar3[uVar1 + 0x22] - 1;
          uVar2 = uVar2 + 1;
        } while ((int)uVar2 < (int)*puVar3);
      }
      if ((int)puVar3[(*puVar4 & 0x1f) + 0x22] < 0) {
        *puVar4 = *puVar4 + 1;
      }
      if ((int)*puVar3 <= (int)*puVar4) {
        uVar6 = uVar6 & ~(1 << (uVar5 & 0x1f));
      }
    }
    uVar5 = uVar5 + 1;
    puVar4 = puVar4 + 0x242;
    puVar3 = puVar3 + 0x242;
  } while ((int)uVar5 < 0x20);
  *puGp0000053c = uVar6;
  return;
}


