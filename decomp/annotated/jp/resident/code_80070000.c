/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800702d8 */
/* upstream candidate. invokes gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl, memset */


void resident_flight_simple_800702d8(int param_1,int param_2,int *param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined auStack_c8 [16];
  undefined2 local_b8;
  undefined2 local_b6;
  undefined2 local_b4;
  uchar local_b0 [24];
  MATRIX aMStack_98 [3];
  
  puVar6 = auStack_c8;
  iVar5 = param_1 + 0x18;
  memset(local_b0,'\0',0x10);
  iVar2 = *param_3;
  iVar7 = *(short *)(param_2 + 4) * iVar2;
  if (iVar7 < 0) {
    iVar7 = iVar7 + 0xfff;
  }
  iVar8 = (int)*(short *)(param_2 + 6) * param_3[2];
  iVar7 = iVar7 >> 0xc;
  if (iVar8 < 0) {
    iVar8 = iVar8 + 0xfff;
  }
  iVar9 = (int)*(short *)(param_2 + 8) * param_3[3];
  iVar8 = iVar8 >> 0xc;
  if (iVar9 < 0) {
    iVar9 = iVar9 + 0xfff;
  }
  iVar9 = iVar9 >> 0xc;
  iVar4 = *(short *)(param_4 + 0x30) + iVar7;
  iVar3 = *(short *)(param_4 + 0x32) + iVar8;
  iVar1 = *(short *)(param_4 + 0x34) + iVar9;
  iVar10 = -iVar2;
  if ((-iVar2 <= iVar4) && (iVar10 = iVar4, iVar2 < iVar4)) {
    iVar10 = iVar2;
  }
  iVar4 = param_3[2];
  iVar2 = -iVar4;
  if ((-iVar4 <= iVar3) && (iVar2 = iVar3, iVar4 < iVar3)) {
    iVar2 = iVar4;
  }
  iVar4 = param_3[3];
  iVar3 = -iVar4;
  if ((iVar3 <= iVar1) && (iVar3 = iVar1, iVar4 < iVar1)) {
    iVar3 = iVar4;
  }
  iVar1 = iVar7;
  if (iVar7 < 0) {
    iVar1 = -iVar7;
  }
  iVar4 = iVar10;
  if (iVar10 < 0) {
    iVar4 = -iVar10;
  }
  local_b8 = (undefined2)iVar10;
  local_b6 = (undefined2)iVar2;
  local_b4 = (undefined2)iVar3;
  if (iVar1 < iVar4) {
    iVar10 = iVar10 * 0xf7f;
    if (iVar10 < 0) {
      iVar10 = iVar10 + 0xfff;
    }
    iVar10 = iVar10 >> 0xc;
    iVar4 = iVar10;
    if (iVar10 < 0) {
      iVar4 = -iVar10;
    }
    if (iVar4 < iVar1) {
      iVar10 = iVar7;
    }
  }
  iVar7 = iVar8;
  if (iVar8 < 0) {
    iVar7 = -iVar8;
  }
  iVar1 = iVar2;
  if (iVar2 < 0) {
    iVar1 = -iVar2;
  }
  iVar4 = iVar2 * 0xf7f;
  if (iVar7 < iVar1) {
    if (iVar4 < 0) {
      iVar4 = iVar4 + 0xfff;
    }
    iVar2 = iVar4 >> 0xc;
    iVar1 = iVar2;
    if (iVar2 < 0) {
      iVar1 = -iVar2;
    }
    if (iVar1 < iVar7) {
      iVar2 = iVar8;
    }
  }
  iVar7 = iVar9;
  if (iVar9 < 0) {
    iVar7 = -iVar9;
  }
  iVar8 = iVar3;
  if (iVar3 < 0) {
    iVar8 = -iVar3;
  }
  iVar1 = iVar3 * 0xf7f;
  if (iVar7 < iVar8) {
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xfff;
    }
    iVar3 = iVar1 >> 0xc;
    iVar8 = iVar3;
    if (iVar3 < 0) {
      iVar8 = -iVar3;
    }
    if (iVar8 < iVar7) {
      iVar3 = iVar9;
    }
  }
  *(short *)(param_4 + 0x30) = (short)iVar10;
  *(short *)(param_4 + 0x32) = (short)iVar2;
  *(short *)(param_4 + 0x34) = (short)iVar3;
  *(undefined2 *)(param_1 + 0x30) = local_b8;
  *(undefined2 *)(param_1 + 0x32) = local_b6;
  *(undefined2 *)(param_1 + 0x34) = local_b4;
  resident_attitude_integrate_80030f64(param_1 + 0x18,param_1 + 0x30);
  iVar7 = resident_length3_80083f40(-*(int *)(param_1 + 0x38) >> 6,-*(int *)(param_1 + 0x3c) >> 6,
                       -*(int *)(param_1 + 0x40) >> 6);
  iVar7 = iVar7 << 6;
  resident_rot_matrix_yxz_t_800308f0(iVar5,aMStack_98);
  gte_SetRotMatrix(aMStack_98);
  *(short *)(puVar6 + 0x28) = (short)(*(int *)(param_1 + 0x38) >> 6);
  *(short *)(puVar6 + 0x2a) = (short)(*(int *)(param_1 + 0x3c) >> 6);
  *(short *)(puVar6 + 0x2c) = (short)(*(int *)(param_1 + 0x40) >> 6);
  gte_ldv0((SVECTOR *)(puVar6 + 0x28));
  gte_rtv0();
  gte_stlvnl((VECTOR *)(puVar6 + 0x50));
  iVar2 = (int)*(short *)(param_2 + 0xe) * param_3[0x12] >> 0xc;
  if ((*(int *)(puVar6 + 0x58) << 6 < 0) && (iVar2 < 0)) {
    iVar2 = 0;
  }
  if ((param_3[0xf] < *(int *)(puVar6 + 0x58) << 6) && (0 < iVar2)) {
    iVar2 = 0;
  }
  *(undefined2 *)(puVar6 + 0x60) = 0;
  *(undefined2 *)(puVar6 + 0x62) = 0;
  *(short *)(puVar6 + 100) = (short)iVar2;
  resident_rot_matrix_yxz_80030778(iVar5,(MATRIX *)(puVar6 + 0x68));
  gte_SetRotMatrix((MATRIX *)(puVar6 + 0x68));
  gte_ldv0((SVECTOR *)(puVar6 + 0x60));
  gte_rtv0();
  gte_stlvnl((VECTOR *)(puVar6 + 0x88));
  iVar2 = *(int *)(puVar6 + 0x18);
  iVar9 = *(int *)(puVar6 + 0x1c);
  iVar10 = *(int *)(puVar6 + 0x20);
  *(int *)(puVar6 + 0x18) = iVar2 + *(int *)(puVar6 + 0x88);
  *(int *)(puVar6 + 0x20) = iVar10 + *(int *)(puVar6 + 0x90);
  *(int *)(puVar6 + 0x1c) = iVar9 + *(int *)(puVar6 + 0x8c);
  iVar8 = -*(int *)(param_1 + 0x38) >> 8;
  *(int *)(puVar6 + 0x98) = iVar8;
  iVar8 = iVar2 + *(int *)(puVar6 + 0x88) + iVar8;
  iVar2 = -*(int *)(param_1 + 0x3c) >> 8;
  *(int *)(puVar6 + 0x9c) = iVar2;
  iVar5 = *(int *)(param_1 + 0x40);
  *(int *)(puVar6 + 0x18) = iVar8;
  *(int *)(puVar6 + 0x1c) = iVar9 + *(int *)(puVar6 + 0x8c) + iVar2;
  iVar2 = -iVar5 >> 8;
  *(int *)(puVar6 + 0xa0) = iVar2;
  *(int *)(puVar6 + 0x20) = iVar10 + *(int *)(puVar6 + 0x90) + iVar2;
  *(int *)(param_1 + 0x38) = *(int *)(param_1 + 0x38) + iVar8;
  *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + *(int *)(puVar6 + 0x1c);
  *(int *)(param_1 + 0x40) = *(int *)(param_1 + 0x40) + *(int *)(puVar6 + 0x20);
  if (0xb4000 < *(int *)(param_1 + 0x38)) {
    *(undefined4 *)(param_1 + 0x38) = 0xb4000;
  }
  if (*(int *)(param_1 + 0x38) < -0xb4000) {
    *(undefined4 *)(param_1 + 0x38) = 0xfff4c000;
  }
  if (0xb4000 < *(int *)(param_1 + 0x3c)) {
    *(undefined4 *)(param_1 + 0x3c) = 0xb4000;
  }
  if (*(int *)(param_1 + 0x3c) < -0xb4000) {
    *(undefined4 *)(param_1 + 0x3c) = 0xfff4c000;
  }
  if (0xb4000 < *(int *)(param_1 + 0x40)) {
    *(undefined4 *)(param_1 + 0x40) = 0xb4000;
  }
  if (*(int *)(param_1 + 0x40) < -0xb4000) {
    *(undefined4 *)(param_1 + 0x40) = 0xfff4c000;
  }
  *(int *)(param_4 + 0x48) = iVar7;
  resident_vec_to_angles_80031bb4(param_1 + 0x38,param_4 + 0x40);
  resident_player_view_angles_8006ee38(param_1,param_4);
  *(undefined2 *)(param_4 + 0x4c) = 0x1000;
  return;
}



/* 8007084c */
/* upstream candidate. invokes MulMatrix, gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


void resident_player_attitude_update_8007084c(uint *param_1,int param_2)

{
  uint uVar1;
  uint *puVar2;
  undefined2 uVar3;
  SVECTOR *r0;
  undefined *puVar4;
  undefined auStack_80 [16];
  MATRIX MStack_70;
  MATRIX MStack_50;
  undefined8 uStack_20;
  
  puVar4 = auStack_80;
  if ((~*param_1 & 0xc000) == 0) {
    if ((param_1[0x15] & 0x400000) != 0) {
      resident_attitude_integrate_80030f64(param_1 + 6,param_1 + 0xc);
    }
    if ((param_1[0x15] & 0x100000) != 0) {
      resident_attitude_integrate_80030f64(param_2 + 0x40,param_1 + 0xc);
      if ((param_1[0x15] & 0x100000) != 0) {
        resident_attitude_integrate_to_800313a8(param_1 + 6,param_1 + 0xc,param_2 + 0x40);
      }
    }
    if ((param_1[0x15] & 0x20000) != 0) {
      resident_rotate_by_angles_80030ef8(param_1 + 8,param_1 + 6,param_1 + 0xe);
    }
    if ((param_1[0x15] & 0x10000) != 0) {
      resident_rotate_by_angles_80030ef8(param_1 + 8,param_2 + 0x40,param_1 + 0xe);
    }
    if ((param_1[0x15] & 0xf80000) != 0) {
      uVar1 = (int)&uStack_20 + 3U & 3;
      puVar2 = (uint *)(((int)&uStack_20 + 3U) - uVar1);
      *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | DAT_800bce0c >> (3 - uVar1) * 8;
      uStack_20._0_4_ = DAT_800bce0c;
      uVar1 = (int)&uStack_20 + 7U & 3;
      puVar2 = (uint *)(((int)&uStack_20 + 7U) - uVar1);
      *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | DAT_800bce10 >> (3 - uVar1) * 8;
      uStack_20._4_4_ = DAT_800bce10;
      resident_rot_matrix_yxz_t_800308f0(param_1 + 6,&MStack_70);
      resident_rot_matrix_yxz_80030778(param_2 + 0x40,&MStack_50);
      MulMatrix(&MStack_70,&MStack_50);
      r0 = (SVECTOR *)&uStack_20;
      gte_SetRotMatrix(&MStack_70);
      gte_ldv0(r0);
      gte_rtv0();
      gte_stlvnl((VECTOR *)(puVar4 + 0x50));
      uVar3 = resident_ratan2_80030d54(-*(int *)(puVar4 + 0x54),*(undefined4 *)(puVar4 + 0x58));
      *(undefined2 *)(param_2 + 0x38) = uVar3;
      uVar3 = resident_ratan2_80030d54(*(undefined4 *)(puVar4 + 0x50),*(undefined4 *)(puVar4 + 0x58));
      *(undefined2 *)(param_2 + 0x3a) = uVar3;
      *(undefined2 *)(param_2 + 0x3c) = 0;
    }
    param_1[0x15] = param_1[0x15] & 0xff000000;
  }
  return;
}



/* 80070a34 */
/* upstream candidate. Purpose unresolved */


void resident_apply_velocity_80070a34(int param_1)

{
  if (*(int *)(param_1 + 0x54) < 0) {
    *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + *(int *)(param_1 + 0x38);
    *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + *(int *)(param_1 + 0x3c);
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + *(int *)(param_1 + 0x40);
  }
  return;
}



/* 80070a80 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_player_hit_objects_80070a80(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  uint *puVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  
  iVar8 = *(int *)(param_1 + 0x38);
  iVar10 = *(int *)(param_1 + 0x3c);
  iVar12 = *(int *)(param_1 + 0x40);
  iVar1 = iVar8;
  if (iVar8 < 0) {
    iVar1 = -iVar8;
  }
  iVar2 = iVar10;
  if (iVar10 < 0) {
    iVar2 = -iVar10;
  }
  iVar7 = iVar12;
  if (iVar12 < 0) {
    iVar7 = -iVar12;
  }
  iVar16 = iVar1 + iVar2 + iVar7 >> 0xc;
  iVar7 = *(int *)(param_1 + 0xc);
  iVar17 = 0;
  iVar1 = *(int *)(param_1 + 8);
  iVar2 = *(int *)(param_1 + 0x10);
  do {
    puVar11 = *(uint **)(iVar17 * 4 + iGp000002e8);
    if ((*puVar11 & 0x4400) == 0x4400) {
      iVar15 = (int)*(short *)(puVar11 + 0x13);
      iVar14 = ((int)puVar11[2] >> 0xc) - (iVar1 + iVar8 >> 0xc);
      iVar13 = ((int)puVar11[3] >> 0xc) - (iVar7 + iVar10 >> 0xc);
      iVar5 = iVar14;
      if (iVar14 < 0) {
        iVar5 = -iVar14;
      }
      iVar9 = ((int)puVar11[4] >> 0xc) - (iVar2 + iVar12 >> 0xc);
      iVar3 = iVar13;
      if (iVar13 < 0) {
        iVar3 = -iVar13;
      }
      iVar4 = iVar9;
      if (iVar9 < 0) {
        iVar4 = -iVar9;
      }
      if ((iVar5 + iVar3 + iVar4 <= iVar15 * 3 + iVar16) &&
         (iVar14 * iVar14 + iVar13 * iVar13 + iVar9 * iVar9 <=
          iVar15 * iVar15 + (iVar16 * iVar16) / 9)) {
        if (((*puVar11 & 0x1020) == 0x1020) && ((~*(byte *)((int)puVar11 + 5) & 2) != 0)) {
          iVar5 = resident_model_raycast_8009b4ec(param_1 + 8,param_1 + 0x38,puVar11,param_2 + 0x1c,0x1f800000);
          if (iVar5 < 0x7fffffff) {
            *(undefined4 *)(param_2 + 0x2c) = _DAT_800bd0c4;
            *(uint *)(param_2 + 0x10) = *(uint *)(param_2 + 0x10) | 0x20;
          }
        }
        else {
          *(uint *)(param_2 + 0x10) = *(uint *)(param_2 + 0x10) | 0x20;
          *(undefined4 *)(param_2 + 0x1c) = *(undefined4 *)(param_1 + 8);
          *(undefined4 *)(param_2 + 0x20) = *(undefined4 *)(param_1 + 0xc);
          uVar6 = *(undefined4 *)(param_1 + 0x10);
          *(undefined4 *)(param_2 + 0x2c) = 0;
          *(undefined4 *)(param_2 + 0x24) = uVar6;
        }
      }
    }
    iVar17 = iVar17 + 1;
  } while (iVar17 < 0x40);
  return;
}



/* 80070cf4 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_collide_world_80070cf4(int param_1,int param_2)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined2 *puVar3;
  int iVar4;
  uint uVar5;
  int *piVar6;
  int iVar7;
  uint uVar8;
  int *piVar9;
  uint uVar10;
  uint uVar11;
  undefined4 uVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int local_38;
  int local_34;
  int local_30;
  int local_28;
  int local_24;
  undefined4 local_20;
  
  uVar12 = 0;
  iVar14 = *(int *)(param_1 + 0x38) + *(int *)(param_1 + 8);
  iVar15 = *(int *)(param_1 + 0x3c) + *(int *)(param_1 + 0xc);
  iVar7 = *(int *)(param_1 + 0x40) + *(int *)(param_1 + 0x10);
  iVar4 = *(int *)(iGp000002e0 + 0x2a0) + 0x84;
  iVar13 = iVar14;
  if (iVar14 < iVar4) {
    uVar12 = 4;
    iVar13 = iVar4;
  }
  uVar10 = (uint)(iVar14 < iVar4);
  iVar4 = *(int *)(iGp000002e0 + 0x2a4) + -0x84;
  if (iVar4 < iVar13) {
    uVar12 = 4;
    uVar10 = 2;
    iVar13 = iVar4;
  }
  iVar4 = *(int *)(iGp000002e0 + 0x2a8) + 0x84;
  if (iVar15 < iVar4) {
    uVar12 = 3;
    uVar10 = 3;
    iVar15 = iVar4;
  }
  iVar4 = *(int *)(iGp000002e0 + 0x2ac) + -0x84;
  if (iVar4 < iVar15) {
    uVar12 = 1;
    uVar10 = 4;
    iVar15 = iVar4;
  }
  iVar4 = *(int *)(iGp000002e0 + 0x2b0) + 0x84;
  if (iVar7 < iVar4) {
    uVar12 = 4;
    uVar10 = 5;
    iVar7 = iVar4;
  }
  iVar4 = *(int *)(iGp000002e0 + 0x2b4) + -0x84;
  if (iVar4 < iVar7) {
    uVar12 = 4;
    uVar10 = 6;
    iVar7 = iVar4;
  }
  if (uVar10 != 0) {
    iVar4 = uVar10 * 8;
    *(int *)(param_1 + 8) = iVar13;
    *(int *)(param_1 + 0xc) = iVar15;
    *(int *)(param_1 + 0x10) = iVar7;
    *(undefined2 *)(param_2 + 0x14) = *(undefined2 *)(iVar4 + -0x7ffdb9d0);
    *(undefined2 *)(param_2 + 0x16) = *(undefined2 *)(iVar4 + -0x7ffdb9ce);
    uVar1 = *(undefined2 *)(iVar4 + -0x7ffdb9cc);
    _DAT_800bd0c4 = uVar12;
    *(undefined4 *)(param_2 + 0x2c) = uVar12;
    *(uint *)(param_2 + 0x10) = *(uint *)(param_2 + 0x10) | 2;
    *(undefined2 *)(param_2 + 0x18) = uVar1;
  }
  if (-0xbb8001 < *(int *)(param_1 + 0xc)) {
    local_38 = *(int *)(param_1 + 8) + *(int *)(param_1 + 0x38);
    local_34 = *(int *)(param_1 + 0xc) + *(int *)(param_1 + 0x3c);
    uVar11 = (local_38 >> 0x17) + 0x80;
    local_30 = *(int *)(param_1 + 0x10) + *(int *)(param_1 + 0x40);
    uVar8 = (local_30 >> 0x17) + 0x80;
    uVar10 = (*(int *)(param_1 + 8) >> 0x17) + 0x80;
    uVar5 = (*(int *)(param_1 + 0x10) >> 0x17) + 0x80;
    if ((int)uVar10 < 0) {
      uVar10 = uVar10 & 7;
    }
    if ((int)uVar5 < 0) {
      uVar5 = uVar5 & 7;
    }
    if ((int)uVar11 < 0) {
      uVar11 = uVar11 & 7;
    }
    if ((int)uVar8 < 0) {
      uVar8 = uVar8 & 7;
    }
    if (0xff < (int)uVar10) {
      uVar10 = (uVar10 & 7) + 0xf8;
    }
    if (0xff < (int)uVar5) {
      uVar5 = (uVar5 & 7) + 0xf8;
    }
    if (0xff < (int)uVar11) {
      uVar11 = (uVar11 & 7) + 0xf8;
    }
    if (0xff < (int)uVar8) {
      uVar8 = (uVar8 & 7) + 0xf8;
    }
    iVar13 = uVar10 + uVar5 * 0x100;
    uVar2 = *(ushort *)(iVar13 * 2 + *(int *)(iGp000002e0 + 0x248));
    iVar7 = uVar11 + uVar8 * 0x100;
    if ((uVar2 & 0x1ff) != 0) {
      iVar4 = *(int *)((uVar2 & 0x1ff) * 4 + *(int *)(iGp000002e0 + 0x24c));
      iVar15 = local_34 >> 0xc;
      if ((((int)*(short *)(iVar4 + 0x16) <= (*(int *)(param_1 + 0xc) >> 0xc) + 0x84) ||
          ((int)*(short *)(iVar4 + 0x16) <= iVar15 + 0x84)) || (iVar13 != iVar7)) {
        if (iVar13 == iVar7) {
          iVar7 = resident_ray_cell_8009a5d0(param_1 + 8,&local_38,param_2 + 0x1c,0x1f800000);
        }
        else {
          iVar7 = resident_terrain_raycast_8009a800(param_1 + 8,&local_38,param_2 + 0x1c,0x1f800000);
        }
        uVar12 = _DAT_800bd0c4;
        puVar3 = _DAT_800bd0c0;
        if (iVar7 < 0x7fffffff) {
          *(undefined2 *)(param_2 + 0x14) = *_DAT_800bd0c0;
          *(undefined2 *)(param_2 + 0x16) = puVar3[1];
          uVar1 = puVar3[2];
          *(undefined4 *)(param_2 + 0x2c) = uVar12;
          *(uint *)(param_2 + 0x10) = *(uint *)(param_2 + 0x10) | 1;
          *(undefined2 *)(param_2 + 0x18) = uVar1;
        }
        if ((int)*(short *)(iVar4 + 0x16) < iVar15 + 99) {
          local_38 = *(int *)(param_1 + 8);
          local_34 = *(int *)(param_1 + 0xc) + *(int *)(param_1 + 0x3c) + 0x44000;
          local_30 = *(undefined4 *)(param_1 + 0x10);
          local_28 = *(int *)(param_1 + 8);
          local_24 = *(int *)(param_1 + 0xc) + *(int *)(param_1 + 0x3c) + -0x44000;
          local_20 = *(undefined4 *)(param_1 + 0x10);
          piVar6 = &local_28;
          if (*(int *)(param_1 + 0x3c) < 1) {
            piVar6 = &local_38;
            piVar9 = &local_28;
          }
          else {
            piVar9 = &local_38;
          }
          iVar7 = resident_ray_cell_8009a5d0(piVar6,piVar9,param_2 + 0x1c,0x1f800000);
          uVar12 = _DAT_800bd0c4;
          puVar3 = _DAT_800bd0c0;
          if (iVar7 < 0x7fffffff) {
            *(undefined2 *)(param_2 + 0x14) = *_DAT_800bd0c0;
            *(undefined2 *)(param_2 + 0x16) = puVar3[1];
            uVar1 = puVar3[2];
            *(undefined4 *)(param_2 + 0x2c) = uVar12;
            *(uint *)(param_2 + 0x10) = *(uint *)(param_2 + 0x10) | 2;
            *(undefined2 *)(param_2 + 0x18) = uVar1;
            if (*(int *)(param_1 + 0x3c) < 1) {
              iVar7 = *(int *)(param_2 + 0x20);
              iVar13 = 0x42000;
            }
            else {
              iVar7 = *(int *)(param_2 + 0x20);
              iVar13 = -0x42000;
            }
            *(int *)(param_1 + 0xc) = iVar7 + iVar13;
          }
        }
        if ((int)*(short *)(iVar4 + 0x14) < iVar15 + -0x3c) {
          *(int *)(param_1 + 0xc) = (*(short *)(iVar4 + 0x14) + -0x3c) * 0x1000;
          *(undefined2 *)(param_2 + 0x14) = 0;
          *(undefined2 *)(param_2 + 0x16) = 0xf000;
          *(undefined2 *)(param_2 + 0x18) = 0;
          *(uint *)(param_2 + 0x10) = *(uint *)(param_2 + 0x10) | 4;
          *(undefined4 *)(param_2 + 0x1c) = *(undefined4 *)(param_1 + 8);
          *(undefined4 *)(param_2 + 0x20) = *(undefined4 *)(param_1 + 0xc);
          uVar12 = *(undefined4 *)(param_1 + 0x10);
          *(undefined4 *)(param_2 + 0x2c) = 0;
          *(undefined4 *)(param_2 + 0x24) = uVar12;
        }
      }
    }
  }
  return;
}



/* 800711fc */
/* upstream candidate. visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_ground_height_800711fc(int *param_1,undefined2 *param_2,undefined4 *param_3)

{
  undefined2 *puVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int local_40;
  int local_3c;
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
    if (param_3 != (undefined4 *)0x0) {
      *param_3 = 1;
    }
  }
  else {
    local_3c = -0xbb8000;
    if (-0xbb8000 < param_1[1]) {
      local_3c = param_1[1];
    }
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



/* 800713b0 */
/* upstream candidate. invokes gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_gun_fire_800713b0(undefined4 param_1)

{
  SVECTOR *r0;
  undefined4 *puVar1;
  MATRIX MStack_30;
  
  puVar1 = (undefined4 *)*puGp000002e8;
  r0 = (SVECTOR *)(*(int *)(iGp000002dc + 0xc) + 0x90);
  resident_rot_matrix_yxz_80030778(puVar1 + 6,&MStack_30);
  gte_SetRotMatrix(&MStack_30);
  gte_ldv0(r0);
  gte_rtv0();
  gte_stlvnl((VECTOR *)&DAT_800c7bc8);
  _DAT_800c7bc8 = _DAT_800c7bc8 * 0x10 + puVar1[2];
  _DAT_800c7bcc = _DAT_800c7bcc * 0x10 + puVar1[3];
  _DAT_800c7bd0 = _DAT_800c7bd0 * 0x10 + puVar1[4];
  _DAT_800c7bd8 = *(undefined2 *)(puVar1 + 6);
  _DAT_800c7bda = *(undefined2 *)((int)puVar1 + 0x1a);
  _DAT_800c7bdc = *(undefined2 *)(puVar1 + 7);
  resident_bullet_request_8006b034(*puVar1,&DAT_800c7bc8,puVar1 + 0xe,param_1);
  return;
}



/* 800714e0 */
/* unresolved. Purpose unresolved */


void resident_entry_800714e0(void)

{
  if (*(short *)(iGp00000520 + 0x56) == 0) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x2000;
    resident_gun_fire_800713b0(0);
    resident_sound_play_8002db4c(0x11);
    resident_hud_alert_gun_800294c4(1);
    resident_entry_80090110(0x20000);
    *(undefined2 *)(iGp00000520 + 0x56) = 2;
  }
  return;
}



/* 800714e4 */
/* unresolved. Purpose unresolved */


void resident_entry_800714e4(void)

{
  int in_v1;
  
  if (*(short *)(in_v1 + 0x56) == 0) {
    *(uint *)(in_v1 + 0x10) = *(uint *)(in_v1 + 0x10) | 0x2000;
    resident_gun_fire_800713b0(0);
    resident_sound_play_8002db4c(0x11);
    resident_hud_alert_gun_800294c4(1);
    resident_entry_80090110(0x20000);
    *(undefined2 *)(iGp00000520 + 0x56) = 2;
  }
  return;
}



/* 80071544 */
/* unresolved. Purpose unresolved */


void resident_entry_80071544(void)

{
  if (*(short *)(iGp00000520 + 0x56) == 0) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x2000;
    resident_gun_fire_800713b0(1);
    resident_sound_play_8002db4c(0x12);
    resident_hud_alert_gun_800294c4(2);
    resident_entry_80090110(0x30001);
    *(undefined2 *)(iGp00000520 + 0x56) = 3;
  }
  return;
}



/* 80071548 */
/* unresolved. Purpose unresolved */


void resident_entry_80071548(void)

{
  int in_v1;
  
  if (*(short *)(in_v1 + 0x56) == 0) {
    *(uint *)(in_v1 + 0x10) = *(uint *)(in_v1 + 0x10) | 0x2000;
    resident_gun_fire_800713b0(1);
    resident_sound_play_8002db4c(0x12);
    resident_hud_alert_gun_800294c4(2);
    resident_entry_80090110(0x30001);
    *(undefined2 *)(iGp00000520 + 0x56) = 3;
  }
  return;
}



/* 800715ac */
/* unresolved. Purpose unresolved */


void resident_entry_800715ac(void)

{
  if (*(short *)(iGp00000520 + 0x56) == 0) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x2000;
    resident_gun_fire_800713b0(2);
    resident_sound_play_8002db4c(0x13);
    resident_hud_alert_gun_800294c4(3);
    resident_entry_80090110(0x30002);
    *(undefined2 *)(iGp00000520 + 0x56) = 6;
  }
  return;
}



/* 800715b0 */
/* unresolved. Purpose unresolved */


void resident_entry_800715b0(void)

{
  int in_v1;
  
  if (*(short *)(in_v1 + 0x56) == 0) {
    *(uint *)(in_v1 + 0x10) = *(uint *)(in_v1 + 0x10) | 0x2000;
    resident_gun_fire_800713b0(2);
    resident_sound_play_8002db4c(0x13);
    resident_hud_alert_gun_800294c4(3);
    resident_entry_80090110(0x30002);
    *(undefined2 *)(iGp00000520 + 0x56) = 6;
  }
  return;
}



/* 80071614 */
/* unresolved. Purpose unresolved */


void resident_entry_80071614(void)

{
  if (*(short *)(iGp00000520 + 0x56) == 0) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x2000;
    resident_gun_fire_800713b0(3);
    resident_sound_play_8002db4c(0x14);
    resident_hud_alert_gun_800294c4(4);
    resident_entry_80090110(0x40003);
    *(undefined2 *)(iGp00000520 + 0x56) = 2;
  }
  return;
}



/* 80071618 */
/* unresolved. Purpose unresolved */


void resident_entry_80071618(void)

{
  int in_v1;
  
  if (*(short *)(in_v1 + 0x56) == 0) {
    *(uint *)(in_v1 + 0x10) = *(uint *)(in_v1 + 0x10) | 0x2000;
    resident_gun_fire_800713b0(3);
    resident_sound_play_8002db4c(0x14);
    resident_hud_alert_gun_800294c4(4);
    resident_entry_80090110(0x40003);
    *(undefined2 *)(iGp00000520 + 0x56) = 2;
  }
  return;
}



/* 8007167c */
/* upstream candidate. Purpose unresolved */


void resident_gun_rapid_8007167c(void)

{
  ushort uVar1;
  
  uVar1 = *(ushort *)(iGp00000520 + 0x56);
  if (uVar1 == 0) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x2000;
    resident_entry_80090110(0x100005);
    resident_gun_fire_800713b0(4);
    *(undefined2 *)(iGp00000520 + 0x56) = 0x20;
    resident_sound_play_8002db4c(0x15);
    resident_hud_alert_gun_800294c4(5);
  }
  else if ((0x10 < (short)uVar1) && ((~uVar1 & 1) != 0)) {
    resident_gun_fire_800713b0(4);
  }
  return;
}



/* 80071680 */
/* unresolved. Purpose unresolved */


void resident_entry_80071680(undefined4 param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = *(ushort *)(param_2 + 0x56);
  if (uVar1 == 0) {
    *(uint *)(param_2 + 0x10) = *(uint *)(param_2 + 0x10) | 0x2000;
    resident_entry_80090110(0x100005);
    resident_gun_fire_800713b0(4);
    *(undefined2 *)(iGp00000520 + 0x56) = 0x20;
    resident_sound_play_8002db4c(0x15);
    resident_hud_alert_gun_800294c4(5);
  }
  else if ((0x10 < (short)uVar1) && ((~uVar1 & 1) != 0)) {
    resident_gun_fire_800713b0(4);
  }
  return;
}



/* 80071708 */
/* unresolved. Purpose unresolved */


void resident_entry_80071708(void)

{
  if (*(short *)(iGp00000520 + 0x56) == 0) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x2000;
    resident_gun_fire_800713b0(5);
    resident_sound_play_8002db4c(0x15);
    resident_hud_alert_gun_800294c4(6);
    resident_entry_80090110(0x40004);
    *(undefined2 *)(iGp00000520 + 0x56) = 3;
  }
  return;
}



/* 8007170c */
/* unresolved. Purpose unresolved */


void resident_entry_8007170c(void)

{
  int in_v1;
  
  if (*(short *)(in_v1 + 0x56) == 0) {
    *(uint *)(in_v1 + 0x10) = *(uint *)(in_v1 + 0x10) | 0x2000;
    resident_gun_fire_800713b0(5);
    resident_sound_play_8002db4c(0x15);
    resident_hud_alert_gun_800294c4(6);
    resident_entry_80090110(0x40004);
    *(undefined2 *)(iGp00000520 + 0x56) = 3;
  }
  return;
}



/* 80071770 */
/* upstream candidate. invokes gte_ApplyMatrix */


void resident_missile_mount_80071770(int param_1,VECTOR *param_2)

{
  uint uVar1;
  int iVar2;
  MATRIX MStack_30;
  
  uVar1 = *(uint *)(iGp00000524 + 0x1c);
  iVar2 = *(int *)(iGp000002dc + 0xc);
  resident_rot_matrix_yxz_80030778(param_1 + 0x18,&MStack_30);
  gte_ApplyMatrix(&MStack_30,(SVECTOR *)(iVar2 + (uVar1 & 1) * 8 + 0x98),param_2);
  param_2->vx = param_2->vx << 4;
  param_2->vz = param_2->vz << 4;
  param_2->vy = param_2->vy << 4;
  param_2->vx = param_2->vx + *(int *)(param_1 + 8);
  param_2->vy = param_2->vy + *(int *)(param_1 + 0xc);
  param_2->vz = param_2->vz + *(int *)(param_1 + 0x10);
  *(undefined2 *)&param_2[1].vx = *(undefined2 *)(param_1 + 0x18);
  *(undefined2 *)((int)&param_2[1].vx + 2) = *(undefined2 *)(param_1 + 0x1a);
  *(undefined2 *)&param_2[1].vy = *(undefined2 *)(param_1 + 0x1c);
  return;
}



/* 800718a0 */
/* upstream candidate. loop */


int resident_slot_take_800718a0(char *param_1,int param_2,char param_3)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  iVar2 = 0;
  if (0 < param_2) {
    do {
      if (*param_1 == '\0') {
        *param_1 = param_3;
        param_3 = '\0';
        iVar2 = iVar2 + 1;
      }
      iVar1 = iVar1 + 1;
      param_1 = param_1 + 1;
    } while (iVar1 < param_2);
  }
  return iVar2;
}



/* 800718e0 */
/* upstream candidate. loop */


void resident_reload_tick_800718e0(void)

{
  char cVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    cVar1 = *(char *)(iGp00000520 + iVar2 + 0x58);
    if (cVar1 != '\0') {
      *(char *)(iGp00000520 + iVar2 + 0x58) = cVar1 + -1;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0xc);
  iVar2 = 0;
  do {
    cVar1 = *(char *)(iGp00000520 + iVar2 + 100);
    if (cVar1 != '\0') {
      *(char *)(iGp00000520 + iVar2 + 100) = cVar1 + -1;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0xc);
  return;
}



/* 80071950 */
/* unresolved. Purpose unresolved */


void resident_entry_80071950(undefined4 param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined auStack_20 [24];
  
  if ((*(int *)(iGp00000524 + 0x1c) != 0) &&
     (iVar1 = resident_slot_take_800718a0(param_1,*(undefined4 *)(iGp00000524 + 4),0x96), iVar1 != 0)) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x4000;
    *(int *)(iGp00000524 + 0x1c) = *(int *)(iGp00000524 + 0x1c) + -1;
    puVar2 = (undefined4 *)*puGp000002e8;
    resident_sound_play_8002db4c(0xe);
    resident_hud_alert_launch_80029448(1);
    resident_missile_mount_80071770(puVar2,auStack_20);
    resident_spawn_weapon_80068800(*puVar2,auStack_20,puVar2 + 0xe,*(undefined4 *)(iGp00000524 + 0x18),0x10102);
  }
  return;
}



/* 80071954 */
/* unresolved. Purpose unresolved */


void resident_entry_80071954(undefined4 param_1)

{
  int iVar1;
  int in_v1;
  undefined4 *puVar2;
  undefined auStack_20 [24];
  
  if ((*(int *)(in_v1 + 0x1c) != 0) &&
     (iVar1 = resident_slot_take_800718a0(param_1,*(undefined4 *)(in_v1 + 4),0x96), iVar1 != 0)) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x4000;
    *(int *)(iGp00000524 + 0x1c) = *(int *)(iGp00000524 + 0x1c) + -1;
    puVar2 = (undefined4 *)*puGp000002e8;
    resident_sound_play_8002db4c(0xe);
    resident_hud_alert_launch_80029448(1);
    resident_missile_mount_80071770(puVar2,auStack_20);
    resident_spawn_weapon_80068800(*puVar2,auStack_20,puVar2 + 0xe,*(undefined4 *)(iGp00000524 + 0x18),0x10102);
  }
  return;
}



/* 80071a00 */
/* unresolved. Purpose unresolved */


void resident_entry_80071a00(undefined4 param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined auStack_20 [24];
  
  if ((*(int *)(iGp00000524 + 0x1c) != 0) &&
     (iVar1 = resident_slot_take_800718a0(param_1,*(undefined4 *)(iGp00000524 + 4),0x96), iVar1 != 0)) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x4000;
    *(int *)(iGp00000524 + 0x1c) = *(int *)(iGp00000524 + 0x1c) + -1;
    puVar2 = (undefined4 *)*puGp000002e8;
    resident_sound_play_8002db4c(0x1a);
    resident_hud_alert_launch_80029448(10);
    resident_missile_mount_80071770(puVar2,auStack_20);
    resident_spawn_weapon_80068800(*puVar2,auStack_20,puVar2 + 0xe,*(undefined4 *)(iGp00000524 + 0x18),0x7010102);
  }
  return;
}



/* 80071a04 */
/* unresolved. Purpose unresolved */


void resident_entry_80071a04(undefined4 param_1)

{
  int iVar1;
  int in_v1;
  undefined4 *puVar2;
  undefined auStack_20 [24];
  
  if ((*(int *)(in_v1 + 0x1c) != 0) &&
     (iVar1 = resident_slot_take_800718a0(param_1,*(undefined4 *)(in_v1 + 4),0x96), iVar1 != 0)) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x4000;
    *(int *)(iGp00000524 + 0x1c) = *(int *)(iGp00000524 + 0x1c) + -1;
    puVar2 = (undefined4 *)*puGp000002e8;
    resident_sound_play_8002db4c(0x1a);
    resident_hud_alert_launch_80029448(10);
    resident_missile_mount_80071770(puVar2,auStack_20);
    resident_spawn_weapon_80068800(*puVar2,auStack_20,puVar2 + 0xe,*(undefined4 *)(iGp00000524 + 0x18),0x7010102);
  }
  return;
}



/* 80071ab0 */
/* unresolved. Purpose unresolved */


void resident_entry_80071ab0(undefined4 param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined auStack_20 [24];
  
  if ((*(int *)(iGp00000524 + 0x1c) != 0) &&
     (iVar1 = resident_slot_take_800718a0(param_1,*(undefined4 *)(iGp00000524 + 4),0x4b), iVar1 != 0)) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x4000;
    *(int *)(iGp00000524 + 0x1c) = *(int *)(iGp00000524 + 0x1c) + -1;
    puVar2 = (undefined4 *)*puGp000002e8;
    resident_sound_play_8002db4c(0xe);
    resident_hud_alert_launch_80029448(2);
    resident_missile_mount_80071770(puVar2,auStack_20);
    resident_launch_sam_12_80068c0c(*puVar2,auStack_20,puVar2 + 0xe,*(undefined4 *)(iGp00000524 + 0x18));
  }
  return;
}



/* 80071ab4 */
/* unresolved. Purpose unresolved */


void resident_entry_80071ab4(undefined4 param_1)

{
  int iVar1;
  int in_v1;
  undefined4 *puVar2;
  undefined auStack_20 [24];
  
  if ((*(int *)(in_v1 + 0x1c) != 0) &&
     (iVar1 = resident_slot_take_800718a0(param_1,*(undefined4 *)(in_v1 + 4),0x4b), iVar1 != 0)) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x4000;
    *(int *)(iGp00000524 + 0x1c) = *(int *)(iGp00000524 + 0x1c) + -1;
    puVar2 = (undefined4 *)*puGp000002e8;
    resident_sound_play_8002db4c(0xe);
    resident_hud_alert_launch_80029448(2);
    resident_missile_mount_80071770(puVar2,auStack_20);
    resident_launch_sam_12_80068c0c(*puVar2,auStack_20,puVar2 + 0xe,*(undefined4 *)(iGp00000524 + 0x18));
  }
  return;
}



/* 80071b54 */
/* unresolved. Purpose unresolved */


void resident_entry_80071b54(undefined4 param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined auStack_20 [24];
  
  if ((*(int *)(iGp00000524 + 0x1c) != 0) &&
     (iVar1 = resident_slot_take_800718a0(param_1,*(undefined4 *)(iGp00000524 + 4),0x96), iVar1 != 0)) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x4000;
    *(int *)(iGp00000524 + 0x1c) = *(int *)(iGp00000524 + 0x1c) + -1;
    puVar2 = (undefined4 *)*puGp000002e8;
    resident_sound_play_8002db4c(0x10);
    resident_hud_alert_launch_80029448(3);
    resident_missile_mount_80071770(puVar2,auStack_20);
    resident_launch_sam_13_80068c80(*puVar2,auStack_20,puVar2 + 0xe,*(undefined4 *)(iGp00000524 + 0x18));
  }
  return;
}



/* 80071b58 */
/* unresolved. Purpose unresolved */


void resident_entry_80071b58(undefined4 param_1)

{
  int iVar1;
  int in_v1;
  undefined4 *puVar2;
  undefined auStack_20 [24];
  
  if ((*(int *)(in_v1 + 0x1c) != 0) &&
     (iVar1 = resident_slot_take_800718a0(param_1,*(undefined4 *)(in_v1 + 4),0x96), iVar1 != 0)) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x4000;
    *(int *)(iGp00000524 + 0x1c) = *(int *)(iGp00000524 + 0x1c) + -1;
    puVar2 = (undefined4 *)*puGp000002e8;
    resident_sound_play_8002db4c(0x10);
    resident_hud_alert_launch_80029448(3);
    resident_missile_mount_80071770(puVar2,auStack_20);
    resident_launch_sam_13_80068c80(*puVar2,auStack_20,puVar2 + 0xe,*(undefined4 *)(iGp00000524 + 0x18));
  }
  return;
}



/* 80071bf8 */
/* unresolved. Purpose unresolved */


void resident_entry_80071bf8(undefined4 param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined auStack_20 [24];
  
  if ((*(int *)(iGp00000524 + 0x1c) != 0) &&
     (iVar1 = resident_slot_take_800718a0(param_1,*(undefined4 *)(iGp00000524 + 4),0xfa), iVar1 != 0)) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x4000;
    *(int *)(iGp00000524 + 0x1c) = *(int *)(iGp00000524 + 0x1c) + -1;
    puVar2 = (undefined4 *)*puGp000002e8;
    resident_sound_play_8002db4c(0xe);
    resident_hud_alert_launch_80029448(4);
    resident_missile_mount_80071770(puVar2,auStack_20);
    resident_launch_dispenser_80068d0c(*puVar2,auStack_20,puVar2 + 0xe,*(undefined4 *)(iGp00000524 + 0x18));
  }
  return;
}



/* 80071bfc */
/* unresolved. Purpose unresolved */


void resident_entry_80071bfc(undefined4 param_1)

{
  int iVar1;
  int in_v1;
  undefined4 *puVar2;
  undefined auStack_20 [24];
  
  if ((*(int *)(in_v1 + 0x1c) != 0) &&
     (iVar1 = resident_slot_take_800718a0(param_1,*(undefined4 *)(in_v1 + 4),0xfa), iVar1 != 0)) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x4000;
    *(int *)(iGp00000524 + 0x1c) = *(int *)(iGp00000524 + 0x1c) + -1;
    puVar2 = (undefined4 *)*puGp000002e8;
    resident_sound_play_8002db4c(0xe);
    resident_hud_alert_launch_80029448(4);
    resident_missile_mount_80071770(puVar2,auStack_20);
    resident_launch_dispenser_80068d0c(*puVar2,auStack_20,puVar2 + 0xe,*(undefined4 *)(iGp00000524 + 0x18));
  }
  return;
}



/* 80071c9c */
/* unresolved. Purpose unresolved */


void resident_entry_80071c9c(undefined4 param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined auStack_20 [24];
  
  if ((*(int *)(iGp00000524 + 0x1c) != 0) &&
     (iVar1 = resident_slot_take_800718a0(param_1,*(undefined4 *)(iGp00000524 + 4),0xb4), iVar1 != 0)) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x4000;
    *(int *)(iGp00000524 + 0x1c) = *(int *)(iGp00000524 + 0x1c) + -1;
    puVar2 = (undefined4 *)*puGp000002e8;
    resident_sound_play_8002db4c(0x10);
    resident_hud_alert_launch_80029448(5);
    resident_missile_mount_80071770(puVar2,auStack_20);
    resident_spawn_fast_bomb_80068a58(*puVar2,auStack_20,puVar2 + 0xe,*(undefined4 *)(iGp00000524 + 0x18));
  }
  return;
}



/* 80071ca0 */
/* unresolved. Purpose unresolved */


void resident_entry_80071ca0(undefined4 param_1)

{
  int iVar1;
  int in_v1;
  undefined4 *puVar2;
  undefined auStack_20 [24];
  
  if ((*(int *)(in_v1 + 0x1c) != 0) &&
     (iVar1 = resident_slot_take_800718a0(param_1,*(undefined4 *)(in_v1 + 4),0xb4), iVar1 != 0)) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x4000;
    *(int *)(iGp00000524 + 0x1c) = *(int *)(iGp00000524 + 0x1c) + -1;
    puVar2 = (undefined4 *)*puGp000002e8;
    resident_sound_play_8002db4c(0x10);
    resident_hud_alert_launch_80029448(5);
    resident_missile_mount_80071770(puVar2,auStack_20);
    resident_spawn_fast_bomb_80068a58(*puVar2,auStack_20,puVar2 + 0xe,*(undefined4 *)(iGp00000524 + 0x18));
  }
  return;
}



/* 80071d40 */
/* unresolved. Purpose unresolved */


void resident_entry_80071d40(undefined4 param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined auStack_20 [24];
  
  if ((*(int *)(iGp00000524 + 0x1c) != 0) &&
     (iVar1 = resident_slot_take_800718a0(param_1,*(undefined4 *)(iGp00000524 + 4),0xb4), iVar1 != 0)) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x4000;
    *(int *)(iGp00000524 + 0x1c) = *(int *)(iGp00000524 + 0x1c) + -1;
    puVar2 = (undefined4 *)*puGp000002e8;
    resident_sound_play_8002db4c(0xf);
    resident_hud_alert_launch_80029448(6);
    resident_missile_mount_80071770(puVar2,auStack_20);
    resident_spawn_large_bomb_80068afc(*puVar2,auStack_20,puVar2 + 0xe,*(undefined4 *)(iGp00000524 + 0x18));
  }
  return;
}



/* 80071d44 */
/* unresolved. Purpose unresolved */


void resident_entry_80071d44(undefined4 param_1)

{
  int iVar1;
  int in_v1;
  undefined4 *puVar2;
  undefined auStack_20 [24];
  
  if ((*(int *)(in_v1 + 0x1c) != 0) &&
     (iVar1 = resident_slot_take_800718a0(param_1,*(undefined4 *)(in_v1 + 4),0xb4), iVar1 != 0)) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x4000;
    *(int *)(iGp00000524 + 0x1c) = *(int *)(iGp00000524 + 0x1c) + -1;
    puVar2 = (undefined4 *)*puGp000002e8;
    resident_sound_play_8002db4c(0xf);
    resident_hud_alert_launch_80029448(6);
    resident_missile_mount_80071770(puVar2,auStack_20);
    resident_spawn_large_bomb_80068afc(*puVar2,auStack_20,puVar2 + 0xe,*(undefined4 *)(iGp00000524 + 0x18));
  }
  return;
}



/* 80071de4 */
/* unresolved. Purpose unresolved */


void resident_entry_80071de4(undefined4 param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  if (((*(int *)(iGp00000524 + 0x1c) != 0) && (*(int *)(iGp00000524 + 0x18) != -1)) &&
     (iVar1 = resident_slot_take_800718a0(param_1,*(undefined4 *)(iGp00000524 + 4),0xb4), iVar1 != 0)) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x4000;
    *(int *)(iGp00000524 + 0x1c) = *(int *)(iGp00000524 + 0x1c) + -1;
    puVar2 = (undefined4 *)*puGp000002e8;
    resident_sound_play_8002db4c(0x19);
    resident_hud_alert_launch_80029448(7);
    resident_launch_68F34_80068f34(*puVar2,puVar2 + 2,puVar2 + 0xe,*(undefined4 *)(iGp00000524 + 0x18));
    resident_laser_beam_8008350c(puGp000002e8[*(uint *)(iGp00000524 + 0x18) & 0x3f] + 8,
                 puGp000002e8[*(uint *)(iGp00000524 + 0x18) & 0x3f] + 0x38);
  }
  return;
}



/* 80071de8 */
/* unresolved. Purpose unresolved */


void resident_entry_80071de8(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 *puVar2;
  
  if (((*(int *)(param_2 + 0x1c) != 0) && (*(int *)(param_2 + 0x18) != -1)) &&
     (iVar1 = resident_slot_take_800718a0(param_1,*(undefined4 *)(param_2 + 4),0xb4), iVar1 != 0)) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x4000;
    *(int *)(iGp00000524 + 0x1c) = *(int *)(iGp00000524 + 0x1c) + -1;
    puVar2 = (undefined4 *)*puGp000002e8;
    resident_sound_play_8002db4c(0x19);
    resident_hud_alert_launch_80029448(7);
    resident_launch_68F34_80068f34(*puVar2,puVar2 + 2,puVar2 + 0xe,*(undefined4 *)(iGp00000524 + 0x18));
    resident_laser_beam_8008350c(puGp000002e8[*(uint *)(iGp00000524 + 0x18) & 0x3f] + 8,
                 puGp000002e8[*(uint *)(iGp00000524 + 0x18) & 0x3f] + 0x38);
  }
  return;
}



/* 80071ebc */
/* unresolved. Purpose unresolved */


void resident_entry_80071ebc(undefined4 param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined auStack_20 [24];
  
  if ((*(int *)(iGp00000524 + 0x1c) != 0) &&
     (iVar1 = resident_slot_take_800718a0(param_1,*(undefined4 *)(iGp00000524 + 4),0x5a), iVar1 != 0)) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x4000;
    *(int *)(iGp00000524 + 0x1c) = *(int *)(iGp00000524 + 0x1c) + -1;
    puVar2 = (undefined4 *)*puGp000002e8;
    resident_sound_play_8002db4c(0xe);
    resident_hud_alert_launch_80029448(8);
    resident_missile_mount_80071770(puVar2,auStack_20);
    resident_launch_rocket_18_80068ba8(*puVar2,auStack_20,puVar2 + 0xe,*(undefined4 *)(iGp00000524 + 0x18));
  }
  return;
}



/* 80071ec0 */
/* unresolved. Purpose unresolved */


void resident_entry_80071ec0(undefined4 param_1)

{
  int iVar1;
  int in_v1;
  undefined4 *puVar2;
  undefined auStack_20 [24];
  
  if ((*(int *)(in_v1 + 0x1c) != 0) &&
     (iVar1 = resident_slot_take_800718a0(param_1,*(undefined4 *)(in_v1 + 4),0x5a), iVar1 != 0)) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x4000;
    *(int *)(iGp00000524 + 0x1c) = *(int *)(iGp00000524 + 0x1c) + -1;
    puVar2 = (undefined4 *)*puGp000002e8;
    resident_sound_play_8002db4c(0xe);
    resident_hud_alert_launch_80029448(8);
    resident_missile_mount_80071770(puVar2,auStack_20);
    resident_launch_rocket_18_80068ba8(*puVar2,auStack_20,puVar2 + 0xe,*(undefined4 *)(iGp00000524 + 0x18));
  }
  return;
}



/* 80071f60 */
/* unresolved. Purpose unresolved */


void resident_entry_80071f60(undefined4 param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined auStack_20 [24];
  
  if ((*(int *)(iGp00000524 + 0x1c) != 0) &&
     (iVar1 = resident_slot_take_800718a0(param_1,*(undefined4 *)(iGp00000524 + 4),0xb4), iVar1 != 0)) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x4000;
    *(int *)(iGp00000524 + 0x1c) = *(int *)(iGp00000524 + 0x1c) + -1;
    puVar2 = (undefined4 *)*puGp000002e8;
    resident_sound_play_8002db4c(0x10);
    resident_hud_alert_launch_80029448(9);
    resident_missile_mount_80071770(puVar2,auStack_20);
    resident_launch_rocket_19_800689e8(*puVar2,auStack_20,puVar2 + 0xe,*(undefined4 *)(iGp00000524 + 0x18));
  }
  return;
}



/* 80071f64 */
/* unresolved. Purpose unresolved */


void resident_entry_80071f64(undefined4 param_1)

{
  int iVar1;
  int in_v1;
  undefined4 *puVar2;
  undefined auStack_20 [24];
  
  if ((*(int *)(in_v1 + 0x1c) != 0) &&
     (iVar1 = resident_slot_take_800718a0(param_1,*(undefined4 *)(in_v1 + 4),0xb4), iVar1 != 0)) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x4000;
    *(int *)(iGp00000524 + 0x1c) = *(int *)(iGp00000524 + 0x1c) + -1;
    puVar2 = (undefined4 *)*puGp000002e8;
    resident_sound_play_8002db4c(0x10);
    resident_hud_alert_launch_80029448(9);
    resident_missile_mount_80071770(puVar2,auStack_20);
    resident_launch_rocket_19_800689e8(*puVar2,auStack_20,puVar2 + 0xe,*(undefined4 *)(iGp00000524 + 0x18));
  }
  return;
}



/* 80072004 */
/* unresolved. Purpose unresolved */


void resident_entry_80072004(undefined4 param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  if ((*(int *)(iGp00000524 + 0x1c) != 0) &&
     (iVar1 = resident_slot_take_800718a0(param_1,*(undefined4 *)(iGp00000524 + 4),0xb4), iVar1 != 0)) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x4000;
    *(int *)(iGp00000524 + 0x1c) = *(int *)(iGp00000524 + 0x1c) + -1;
    puVar2 = (undefined4 *)*puGp000002e8;
    resident_sound_play_8002db4c(0x58);
    resident_launch_68FA8_80068fa8(*puVar2,puVar2 + 2,puVar2 + 0xe,*(undefined4 *)(iGp00000524 + 0x18));
  }
  return;
}



/* 80072008 */
/* unresolved. Purpose unresolved */


void resident_entry_80072008(undefined4 param_1)

{
  int iVar1;
  int in_v1;
  undefined4 *puVar2;
  
  if ((*(int *)(in_v1 + 0x1c) != 0) &&
     (iVar1 = resident_slot_take_800718a0(param_1,*(undefined4 *)(in_v1 + 4),0xb4), iVar1 != 0)) {
    *(uint *)(iGp00000520 + 0x10) = *(uint *)(iGp00000520 + 0x10) | 0x4000;
    *(int *)(iGp00000524 + 0x1c) = *(int *)(iGp00000524 + 0x1c) + -1;
    puVar2 = (undefined4 *)*puGp000002e8;
    resident_sound_play_8002db4c(0x58);
    resident_launch_68FA8_80068fa8(*puVar2,puVar2 + 2,puVar2 + 0xe,*(undefined4 *)(iGp00000524 + 0x18));
  }
  return;
}



/* 80072094 */
/* upstream candidate. Purpose unresolved */


void resident_fire_gun_80072094(int param_1)

{
  if (*(code **)(&DAT_800b3b44 + param_1 * 4) != (code *)0x0) {
    (**(code **)(&DAT_800b3b44 + param_1 * 4))();
  }
  return;
}



/* 800720d4 */
/* upstream candidate. Purpose unresolved */


void resident_fire_special_800720d4(int param_1,undefined4 param_2)

{
  if (*(code **)(&DAT_800b3b60 + param_1 * 4) != (code *)0x0) {
    (**(code **)(&DAT_800b3b60 + param_1 * 4))(param_2);
  }
  return;
}



/* 80072114 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_engine_sound_update_80072114(void)

{
  _DAT_800c7bec = *(undefined4 *)(iGp00000524 + 0x2c);
  _DAT_800c7be8 = *(undefined4 *)(iGp00000520 + 0x48);
  _DAT_800c7bf0 = *(undefined2 *)(iGp00000518 + 0xe);
  _DAT_800c7bf4 = *(undefined2 *)(iGp00000520 + 0x30);
  _DAT_800c7bf2 = *(undefined2 *)(iGp00000520 + 0x34);
  resident_engine_sound_800301f0();
  return;
}



/* 80072178 */
/* upstream candidate. Purpose unresolved */


void resident_player_post_80072178(uint param_1)

{
  bool bVar1;
  byte bVar2;
  byte bVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  short sVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  uint *puVar11;
  int iVar12;
  
  iVar9 = *piGp000002e8;
  iVar10 = *piGp00000524;
  if ((param_1 & 1) != 0) {
    uVar6 = *(uint *)(iVar9 + 0x54);
    bVar1 = (uVar6 & 0x3f) != 0;
    if (bVar1) {
      *(uint *)(iVar9 + 0x54) = uVar6 & 0xffffffc0;
      *(short *)(iVar9 + 0x4e) = *(short *)(iVar9 + 0x4e) - *(short *)(iVar10 + 0x88);
      uVar6 = *(uint *)(iVar9 + 0x54);
    }
    uVar8 = (uint)bVar1;
    if ((uVar6 & 0x7fc0) != 0) {
      *(uint *)(iVar9 + 0x54) = uVar6 & 0xffff803f;
      uVar8 = uVar8 | 2;
      *(short *)(iVar9 + 0x4e) = *(short *)(iVar9 + 0x4e) - *(short *)(iVar10 + 0x8a);
    }
    if (*(short *)(puGp00000520 + 0x13) < 8) {
      uVar8 = uVar8 | 0x10;
    }
    else if (*(short *)(puGp00000520 + 0x13) < 0x600) {
      uVar8 = uVar8 | 8;
    }
    piGp00000524[9] = uVar8;
  }
  if ((param_1 & 4) != 0) {
    resident_player_attitude_update_8007084c(iVar9,puGp00000520);
  }
  if ((puGp00000520[4] & 0x1000) == 0) {
    bVar3 = *(byte *)(iVar9 + 5) & 0xf7;
  }
  else {
    puGp00000520[4] = puGp00000520[4] & 0xffffefff;
    bVar3 = *(byte *)(iVar9 + 5) | 8;
  }
  *(byte *)(iVar9 + 5) = bVar3;
  puGp00000520[4] = puGp00000520[4] & 0xffffffdf;
  resident_player_hit_objects_80070a80(iVar9);
  puGp00000520[4] = puGp00000520[4] & 0xfffffff0;
  if ((param_1 & 2) != 0) {
    resident_collide_world_80070cf4(iVar9);
  }
  if ((param_1 & 4) != 0) {
    resident_apply_velocity_80070a34(iVar9);
  }
  if ((param_1 & 2) != 0) {
    iVar4 = resident_ground_height_800711fc(iVar9 + 8,piGp00000524 + 0xc,piGp00000524 + 0xe);
    if (iVar4 - *(int *)(iVar9 + 0xc) >> 0xc < 0x42) {
      puGp00000520[4] = puGp00000520[4] | 8;
    }
    piGp00000524[10] = iVar4;
    piGp00000524[0xb] = iVar4 - *(int *)(iVar9 + 0xc);
  }
  if ((puGp00000520[4] & 0x20) != 0) {
    *(undefined2 *)(iVar9 + 0x4e) = 0xffff;
    *(undefined4 *)(iVar9 + 0x38) = 0;
    *(undefined4 *)(iVar9 + 0x3c) = 0;
    *(undefined4 *)(iVar9 + 0x40) = 0;
    *(uint *)(iVar9 + 8) = puGp00000520[7];
    *(uint *)(iVar9 + 0xc) = puGp00000520[8];
    *(uint *)(iVar9 + 0x10) = puGp00000520[9];
  }
  if (((param_1 & 2) != 0) && ((puGp00000520[4] & 0xf) != 0)) {
    if (((puGp00000520[4] & 1) != 0) && ((param_1 & 0x40) != 0)) {
      *(undefined2 *)(iVar9 + 0x4e) = 0xffff;
    }
    if ((param_1 & 0x10) != 0) {
      iVar4 = *(short *)(iVar9 + 0x18) * 0xf00;
      if (iVar4 < 0) {
        iVar4 = iVar4 + 0xfff;
      }
      iVar12 = *(short *)(iVar9 + 0x1c) * 0xf00;
      *(short *)(iVar9 + 0x18) = (short)(iVar4 >> 0xc);
      if (iVar12 < 0) {
        iVar12 = iVar12 + 0xfff;
      }
      *(short *)(iVar9 + 0x1c) = (short)(iVar12 >> 0xc);
      if (0 < *(int *)(iVar9 + 0x3c)) {
        *(undefined4 *)(iVar9 + 0x3c) = 0;
      }
      if ((param_1 & 0x20) != 0) {
        sVar7 = 5;
        if (*(int *)(iGp000002ec + 0x394) < 1) {
          sVar7 = 3;
        }
        if (1 < *(int *)(iGp000002ec + 0x394)) {
          sVar7 = 100;
        }
        *(short *)(iVar9 + 0x4e) = *(short *)(iVar9 + 0x4e) - sVar7;
        piGp00000524[9] = piGp00000524[9] | 4;
        if ((*(uint *)(iGp000002ec + 0x28) & 7) == 0) {
          resident_voice_for_repeat_8002dbe0(0x27);
        }
        resident_smoke_trail_80082bac(iVar9 + 8,iVar9 + 0x38,puGp00000520 + 7,0);
      }
    }
  }
  if ((*puGp00000520 & 0x7000) == 0) {
    if ((piGp00000524[9] & 1U) != 0) {
      resident_hud_alert_k3_800295cc();
      *(undefined2 *)(puGp00000520 + 0x15) = 1;
    }
    if ((piGp00000524[9] & 2U) != 0) {
      resident_hud_alert_k15_80029604();
      *(undefined2 *)(puGp00000520 + 0x15) = 0xc;
    }
    if ((piGp00000524[9] & 4U) != 0) {
      resident_hud_alert_damage_80029588();
      *(undefined2 *)(puGp00000520 + 0x15) = 1;
    }
    if (*(short *)(puGp00000520 + 0x13) < 0x400) {
      resident_rumble_add_8006cb44(0);
    }
    resident_engine_sound_update_80072114();
  }
  if (*(short *)(puGp00000520 + 0x15) != 0) {
    *(short *)(puGp00000520 + 0x15) = *(short *)(puGp00000520 + 0x15) + -1;
    resident_rumble_add_8006cb44(1);
  }
  if (0x8c000 < (int)puGp00000520[0x12]) {
    resident_rumble_add_8006cb44(2);
    resident_hud_alert_speed_800293f0(0x800);
  }
  iVar9 = resident_target_is_lockable_8003a5c0();
  bVar3 = *(byte *)(iGp000002ec + 0x3a9);
  if (iVar9 == 0) {
    bVar2 = *(byte *)(iGp000002ec + 0x3aa);
    sVar7 = *(short *)(iVar10 + 0x7c);
    puVar11 = puGp00000520 + 0x16;
  }
  else {
    bVar2 = *(byte *)(iGp000002ec + 0x3ab);
    sVar7 = *(short *)(iVar10 + 0x7e);
    puVar11 = puGp00000520 + 0x19;
  }
  uVar8 = resident_special_weapon_none_8003a624();
  uVar6 = (uint)bVar3;
  if (-1 < (int)uVar8) {
    uVar6 = uVar8;
  }
  uVar5 = resident_special_weapon_override_8003a62c();
  uVar8 = (uint)bVar2;
  if (-1 < (int)uVar5) {
    uVar8 = uVar5;
  }
  iVar9 = (int)sVar7;
  if ((int)*(short *)(&DAT_800b3b28 + uVar8 * 2) < (int)sVar7) {
    iVar9 = (int)*(short *)(&DAT_800b3b28 + uVar8 * 2);
  }
  piGp00000524[1] = iVar9;
  resident_reload_tick_800718e0();
  if ((param_1 & 8) != 0) {
    if (*(short *)((int)puGp00000520 + 0x56) != 0) {
      *(short *)((int)puGp00000520 + 0x56) = *(short *)((int)puGp00000520 + 0x56) + -1;
    }
    puGp00000520[4] = puGp00000520[4] & 0xffffdfff;
    if ((*(uint *)(iGp000002ec + 0x128) & 0x800) != 0) {
      resident_fire_gun_80072094(uVar6);
    }
    puGp00000520[4] = puGp00000520[4] & 0xffffbfff;
    if ((*(uint *)(iGp000002ec + 300) & 0x1000) != 0) {
      resident_fire_special_800720d4(uVar8,puVar11);
    }
  }
  iVar9 = resident_slot_take_800718a0(puVar11,piGp00000524[1],0);
  piGp00000524[8] = piGp00000524[1] - iVar9;
  return;
}



/* 80072780 */
/* upstream candidate. invokes gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


void resident_player_place_80072780(uint *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint *puVar7;
  undefined *puVar8;
  undefined auStack_58 [16];
  undefined2 local_48;
  undefined2 local_46;
  undefined2 local_44;
  MATRIX MStack_40;
  
  iVar6 = iGp00000520;
  puVar8 = auStack_58;
  puVar7 = *ppuGp000002e8;
  *puVar7 = *puVar7 | 0x1c000;
  *(undefined2 *)(iGp00000520 + 0x30) = 0;
  *(undefined2 *)(iGp00000520 + 0x32) = 0;
  *(undefined2 *)(iGp00000520 + 0x34) = 0;
  *(undefined2 *)(iGp00000520 + 0x38) = 0;
  *(undefined2 *)(iGp00000520 + 0x3a) = 0;
  *(undefined2 *)(iGp00000520 + 0x3c) = 0;
  *(undefined2 *)(iGp00000520 + 0x4c) = 0x1000;
  *(undefined2 *)(iGp00000518 + 4) = 0;
  *(undefined2 *)(iGp00000518 + 6) = 0;
  *(undefined2 *)(iGp00000518 + 8) = 0;
  *(undefined2 *)(iGp00000518 + 10) = 0;
  *(undefined2 *)(iGp00000518 + 0xc) = 0;
  *(undefined2 *)(iGp00000518 + 0xe) = 0x1000;
  *puGp0000051c = 0;
  puGp0000051c[1] = 0;
  puGp0000051c[2] = 0;
  puGp0000051c[3] = 0;
  puGp0000051c[4] = 0;
  *(undefined4 *)(puGp0000051c + 6) = 0;
  *puGp00000514 = 0;
  puGp00000514[1] = 0;
  puGp00000514[2] = 0;
  puGp00000514[3] = 0;
  uVar3 = param_1[1];
  uVar4 = param_1[2];
  uVar5 = param_1[3];
  puVar7[2] = *param_1;
  puVar7[3] = uVar3;
  puVar7[4] = uVar4;
  puVar7[5] = uVar5;
  uVar3 = param_1[5];
  puVar7[6] = param_1[4];
  puVar7[7] = uVar3;
  *(undefined4 *)(iGp00000520 + 0x48) = 0x21000;
  local_48 = 0;
  local_46 = 0;
  local_44 = 0x1080;
  resident_rot_matrix_yxz_80030778(puVar7 + 6,&MStack_40);
  gte_SetRotMatrix(&MStack_40);
  gte_ldv0((SVECTOR *)(puVar8 + 0x10));
  gte_rtv0();
  gte_stlvnl((VECTOR *)(puVar8 + 0x38));
  iVar1 = *(int *)(puVar8 + 0x38);
  iVar2 = *(int *)((int)register0x00000070 + 0x524);
  *(int *)(puVar8 + 0x38) = iVar1 << 5;
  *(int *)(puVar8 + 0x3c) = *(int *)(puVar8 + 0x3c) << 5;
  *(int *)(puVar8 + 0x40) = *(int *)(puVar8 + 0x40) << 5;
  puVar7[0xe] = iVar1 << 5;
  iVar1 = *(int *)((int)register0x00000070 + 0x520);
  puVar7[0xf] = *(uint *)(puVar8 + 0x3c);
  puVar7[0x10] = *(uint *)(puVar8 + 0x40);
  *(undefined4 *)(iVar1 + 0x10) = 0;
  *(undefined4 *)(iVar2 + 0x24) = 0;
  resident_player_view_angles_8006ee38(puVar7,iVar6);
  return;
}



/* 80072938 */
/* upstream candidate. Purpose unresolved */


void resident_player_controls_80072938(undefined4 param_1,undefined4 param_2)

{
  if (*(int *)(iGp000002ec + 0x128) < 0) {
    resident_controls_level_80073b18(param_1,uGp00000514,uGp00000518,uGp0000051c,0);
  }
  else if ((*(uint *)(iGp000002ec + 0x120) & 4) == 0) {
    resident_controls_standard_8006d0dc(iGp000002ec + 0x120,uGp00000514,uGp00000518,uGp0000051c);
  }
  else {
    resident_controls_novice_8006dd5c(iGp000002ec + 0x120,uGp00000514,uGp00000518,uGp0000051c,param_1,param_2,uGp00000520
                );
  }
  return;
}



/* 80072940 */
/* unresolved. Purpose unresolved */


void resident_entry_80072940(int param_1)

{
  if (*(int *)(param_1 + 0x128) < 0) {
    resident_controls_level_80073b18();
  }
  else if ((*(uint *)(param_1 + 0x120) & 4) == 0) {
    resident_controls_standard_8006d0dc(param_1 + 0x120,uGp00000514,uGp00000518,uGp0000051c);
  }
  else {
    resident_controls_novice_8006dd5c(param_1 + 0x120,uGp00000514,uGp00000518,uGp0000051c);
  }
  return;
}



/* 800729dc */
/* upstream candidate. invokes gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_sim_step1_800729dc(void)

{
  undefined4 *puVar1;
  ushort uVar2;
  short sVar3;
  int iVar4;
  undefined4 uVar5;
  short sVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  undefined *puVar11;
  int iVar12;
  int iVar13;
  undefined *puVar14;
  undefined *puVar15;
  undefined auStack_128 [16];
  undefined *local_118;
  uint local_114;
  undefined auStack_110 [64];
  undefined auStack_d0 [36];
  undefined auStack_ac [28];
  MATRIX MStack_90;
  undefined2 local_70;
  undefined2 local_6e;
  undefined2 local_6c;
  
  puVar14 = auStack_128;
  iVar12 = *piGp000002e8;
  uVar7 = puGp00000520[1];
  uVar10 = *puGp00000524;
  if (uVar7 == 0x2000) {
    resident_place_on_deck_8007599c(iVar12,puGp00000520,PTR_DAT_800bce18);
    resident_distance_scale_angles_8006e874(puGp00000520[0x12],uGp0000051c);
    puGp00000524[0xb] = 0;
    puGp00000520[0x12] = 0;
    *(undefined2 *)(iGp00000518 + 0xe) = 0xf000;
LAB_800735b4:
    resident_engine_sound_update_80072114();
    goto LAB_800735bc;
  }
  if ((int)uVar7 < 0x2001) {
    if (uVar7 == 0x20) {
      resident_landing_roll_80074878(iVar12,puGp00000520,0);
      resident_player_post_80072178(0x46);
      iVar4 = resident_landing_check_80076428(iVar12 + 8,PTR_DAT_800bce18);
      if (((puGp00000520[4] & 9) != 0) && (iVar4 == 0)) {
        puGp00000524[9] = puGp00000524[9] | 4;
        if ((*(uint *)(iGp000002ec + 0x28) & 7) == 0) {
          resident_voice_for_repeat_8002dbe0(0x27);
        }
        resident_smoke_trail_80082bac(iVar12 + 8,iVar12 + 0x38,puGp00000520 + 7,0);
        uVar2 = *(short *)((int)puGp00000520 + 0x4e) - 1;
        *(ushort *)((int)puGp00000520 + 0x4e) = uVar2;
        if ((int)((uint)uVar2 << 0x10) < 1) {
          *(undefined2 *)(iVar12 + 0x4e) = 0xffff;
        }
      }
      goto LAB_800735bc;
    }
    if ((int)uVar7 < 0x21) {
      if (uVar7 == 4) {
        resident_player_controls_80072938(iVar12,uVar10);
        resident_distance_scale_angles_8006e874(puGp00000520[0x12],uGp0000051c);
        if ((puGp00000520[4] & 0xf) != 0) {
          if (0x100 < *(short *)(iGp00000518 + 8)) {
            *(undefined2 *)(iGp00000518 + 8) = 0x100;
          }
          if (*(short *)(iGp00000518 + 8) < -0x100) {
            *(undefined2 *)(iGp00000518 + 8) = 0xff00;
          }
        }
        resident_flight_model_8006ef30(iVar12,iGp00000518,uVar10,puGp00000520);
        resident_player_post_80072178(0xfffffff7);
        goto LAB_800735bc;
      }
      if ((int)uVar7 < 5) {
        if (uVar7 == 1) {
          resident_player_controls_80072938(iVar12,uVar10);
          resident_distance_scale_angles_8006e874(puGp00000520[0x12],uGp0000051c);
          if ((puGp00000520[4] & 0xf) != 0) {
            if (0x100 < *(short *)(iGp00000518 + 8)) {
              *(undefined2 *)(iGp00000518 + 8) = 0x100;
            }
            if (*(short *)(iGp00000518 + 8) < -0x100) {
              *(undefined2 *)(iGp00000518 + 8) = 0xff00;
            }
          }
          resident_flight_model_8006ef30(iVar12,iGp00000518,uVar10,puGp00000520);
          resident_player_post_80072178(0xffffffff);
          goto LAB_800735bc;
        }
        if (uVar7 != 2) goto LAB_800735bc;
        *(undefined2 *)(iGp00000518 + 8) = 0;
        *(undefined2 *)(iGp00000518 + 6) = 0;
        *(undefined2 *)(iGp00000518 + 4) = 0;
        *(undefined2 *)(iGp00000518 + 0xe) = 0;
        *(undefined2 *)(iGp00000518 + 0xc) = 0;
        *(undefined2 *)(iGp00000518 + 10) = 0;
        goto LAB_80072fd0;
      }
      if (uVar7 != 8) {
        if (uVar7 == 0x10) {
          iVar4 = resident_carrier_launch_80074ba8(iVar12,puGp00000520,uGp0000051c,PTR_DAT_800bce18);
          if (iVar4 != 0) {
            resident_player_mode_from_carrier_80076b18(DAT_800bce14 != 0,2);
          }
          resident_player_post_80072178(6);
          _DAT_800bd0a0[0xd] = 1;
        }
        goto LAB_800735bc;
      }
      resident_player_controls_80072938(iVar12,uVar10);
      iVar4 = resident_landing_check_80076428(iVar12 + 8,PTR_DAT_800bce18);
      if ((puGp00000520[4] & 9) != 0) {
        if (iVar4 == 0) {
          *(undefined2 *)(iVar12 + 0x4e) = 0xffff;
        }
        else if (iVar4 == 1) {
          *puGp00000520 = *puGp00000520 | 0x80;
          resident_sound_play_8002db4c(0x5a);
          if (DAT_800bce14 == 1) {
            resident_sound_play_8002db4c(0x5b);
          }
        }
        else {
          *puGp00000520 = *puGp00000520 | 0x100;
        }
        resident_player_mode_from_carrier_80076b18(DAT_800bce14 != 0,2);
        *(undefined2 *)((int)puGp00000520 + 0x4e) = 0x1e;
      }
      resident_flight_model_8006ef30(iVar12,iGp00000518,uVar10,puGp00000520);
      uVar10 = 0xfffffff7;
      if (iVar4 != 0) {
        uVar10 = 0xffffffe7;
      }
      resident_player_post_80072178(uVar10);
    }
    else {
      if (uVar7 == 0x200) {
        resident_formation_hold_80074e64(iVar12,puGp00000520,uGp0000051c,PTR_DAT_800bce1c);
        resident_player_post_80072178(4);
        resident_player_mode_from_refuel_80076c54(DAT_800bce14 != 2,2);
        goto LAB_800735bc;
      }
      if (0x200 < (int)uVar7) {
        if (uVar7 == 0x800) {
          local_118 = uGp0000051c;
          resident_controls_launch_8007542c(iVar12,puGp00000520,puGp00000514,iGp00000518);
          resident_flight_model_8006ef30(iVar12,iGp00000518,uVar10,puGp00000520);
          resident_player_post_80072178(4);
          _DAT_800bd0a0[0xd] = 0;
        }
        else if ((int)uVar7 < 0x801) {
          if (uVar7 == 0x400) {
            iVar4 = piGp000002e8[*(int *)PTR_DAT_800bce1c];
            resident_refuel_window_80076924(iVar12,PTR_DAT_800bce1c,PTR_DAT_800bce20,auStack_d0);
            iVar4 = resident_refuel_80075084(iVar12,puGp00000520,auStack_ac,iVar4 + 0x38);
            resident_player_post_80072178(4);
            if (iVar4 != 0) {
              resident_player_mode_from_refuel_80076c54(DAT_800bce14 != 2,3);
            }
          }
        }
        else if (uVar7 == 0x1000) {
          resident_player_post_80072178(4);
        }
        goto LAB_800735bc;
      }
      if (uVar7 == 0x40) {
        resident_landing_roll_80074878(iVar12,puGp00000520,1);
        iVar4 = resident_landing_check_80076428(iVar12 + 8,PTR_DAT_800bce18);
        if (((puGp00000520[4] & 9) != 0) && (iVar4 == 0)) {
          *(undefined2 *)(iVar12 + 0x4e) = 0xffff;
        }
        goto LAB_80073204;
      }
      if (uVar7 != 0x100) goto LAB_800735bc;
      resident_player_controls_80072938(iVar12,uVar10);
      resident_flight_model_8006ef30(iVar12,iGp00000518,uVar10,puGp00000520);
      iVar4 = resident_refuel_window_80076924(iVar12,PTR_DAT_800bce1c,PTR_DAT_800bce20,auStack_110);
      resident_player_post_80072178(0xfffffff7);
      if (puGp00000520[2] == 0) {
        puGp00000520[2] = 1;
        puGp00000520[3] = 0;
      }
      if ((iVar4 == 0) || (puGp00000520[2] != 1)) {
        puGp00000520[3] = 0;
      }
      else {
        puGp00000520[3] = puGp00000520[3] + 1;
      }
      iVar8 = DAT_800bce14;
      if (0x2d < (int)puGp00000520[3]) {
        *puGp00000520 = *puGp00000520 | 0x80;
        resident_player_mode_from_refuel_80076c54(iVar8 != 2,2);
      }
    }
    _DAT_800bd0a0[0xd] = iVar4;
    goto LAB_800735bc;
  }
  if (uVar7 == 0x400000) {
    local_118 = (undefined *)0x0;
LAB_80072fb8:
    resident_controls_level_80073b18(iVar12,puGp00000514,iGp00000518,uGp0000051c);
LAB_80072fd0:
    resident_flight_model_8006ef30(iVar12,iGp00000518,uVar10,puGp00000520);
    resident_player_post_80072178(0x47);
    goto LAB_800735bc;
  }
  if ((int)uVar7 < 0x400001) {
    if (uVar7 == 0x10000) {
      local_114 = 0;
      local_118 = PTR_DAT_800bce18;
      resident_runway_start_80075e08(iVar12,puGp00000520,iGp00000518,uGp0000051c);
      uVar7 = 0;
    }
    else {
      if (0x10000 < (int)uVar7) {
        if (uVar7 == 0x100000) {
          resident_shot_down_80074560(iVar12,puGp00000520);
LAB_80073204:
          resident_player_post_80072178(6);
          goto LAB_800735bc;
        }
        if (uVar7 != 0x200000) goto LAB_800735bc;
        local_118 = (undefined *)0x1;
        goto LAB_80072fb8;
      }
      if ((uVar7 != 0x4000) && (uVar7 != 0x8000)) goto LAB_800735bc;
      puGp00000514[3] = 0x1000;
      uVar7 = (uint)(puGp00000520[1] == 0x8000);
      local_118 = PTR_DAT_800bce18;
      local_114 = uVar7;
      iVar4 = resident_catapult_80075b04(iVar12,puGp00000520,iGp00000518,uGp0000051c);
      if (iVar4 == 0) goto LAB_800735b4;
      resident_player_controls_80072938(iVar12,uVar10);
      resident_distance_scale_vector_8006e7e0(puGp00000520[0x12],iGp00000518);
      resident_distance_scale_angles_8006e874(puGp00000520[0x12],uGp0000051c);
      resident_flight_model_8006ef30(iVar12,iGp00000518,uVar10,puGp00000520);
      resident_player_post_80072178(0xffffffd7);
      iVar4 = resident_off_deck_80076a38(iVar12 + 8,PTR_DAT_800bce18);
      if (iVar4 == 0) goto LAB_800735bc;
    }
    resident_player_mode_from_launch_80076dec(uVar7,2);
    goto LAB_800735bc;
  }
  if (uVar7 == 0x4000000) {
    resident_controls_ground_result_8006d678(iGp000002ec + 0x120,puGp00000514,iGp00000518,uGp0000051c);
    resident_distance_scale_angles_8006e874(puGp00000520[0x12],uGp0000051c);
    resident_flight_simple_800702d8(iVar12,iGp00000518,uVar10,puGp00000520);
    resident_ending_climb_8007601c(iVar12,puGp00000520);
    resident_player_post_80072178(0xffffffa5);
    iVar4 = resident_on_deck_80076ac0(iVar12 + 8,PTR_DAT_800bce18);
    if (((*puGp00000520 == 0x10) && (iVar4 != 0)) &&
       (sVar6 = *(short *)(puGp00000520 + 0x14), *(short *)(puGp00000520 + 0x14) = sVar6 + 2,
       0x3c < (short)(sVar6 + 2))) {
      resident_player_mode_end_80076360(1);
      *puGp00000520 = *puGp00000520 | 0x280;
    }
    goto LAB_800735bc;
  }
  if ((int)uVar7 < 0x4000001) {
    if (uVar7 == 0x1000000) {
      resident_controls_ground_result_8006d678(iGp000002ec + 0x120,puGp00000514,iGp00000518,uGp0000051c);
      resident_distance_scale_angles_8006e874(puGp00000520[0x12],uGp0000051c);
      resident_flight_simple_800702d8(iVar12,iGp00000518,uVar10,puGp00000520);
      resident_player_post_80072178(0xffffffad);
      goto LAB_800735bc;
    }
    if (uVar7 != 0x2000000) goto LAB_800735bc;
    resident_controls_ground_result_8006d678(iGp000002ec + 0x120,puGp00000514,iGp00000518,uGp0000051c);
    resident_distance_scale_angles_8006e874(puGp00000520[0x12],uGp0000051c);
    resident_flight_simple_800702d8(iVar12,iGp00000518,uVar10,puGp00000520);
  }
  else {
    if (uVar7 == 0x10000000) {
      *(undefined2 *)(iGp00000518 + 8) = 0;
      *(undefined2 *)(iGp00000518 + 6) = 0;
      *(undefined2 *)(iGp00000518 + 4) = 0;
      *(undefined2 *)(iGp00000518 + 0xe) = 0;
      *(undefined2 *)(iGp00000518 + 0xc) = 0;
      *(undefined2 *)(iGp00000518 + 10) = 0;
    }
    else {
      if (0x10000000 < (int)uVar7) {
        if (uVar7 != 0x20000000) goto LAB_800735bc;
        goto LAB_800735b4;
      }
      if (uVar7 != 0x8000000) goto LAB_800735bc;
      *(undefined2 *)(iVar12 + 0x1a) = 0;
      if (*(short *)(iVar12 + 0x1c) < 4) {
        *(short *)(iVar12 + 0x1c) = *(short *)(iVar12 + 0x1c) + 4;
      }
      if (-4 < *(short *)(iVar12 + 0x1c)) {
        *(short *)(iVar12 + 0x1c) = *(short *)(iVar12 + 0x1c) + -4;
      }
      if (*(int *)(iGp000002ec + 4) == 0) {
        iVar4 = (int)*(short *)(iVar12 + 0x1c);
        if (iVar4 < 0) {
          iVar4 = -iVar4;
        }
        if (0x222 < iVar4) goto LAB_80072e04;
        *(undefined2 *)(iGp00000518 + 8) = 0;
        *(undefined2 *)(iGp00000518 + 6) = 0;
        *(undefined2 *)(iGp00000518 + 4) = 0;
        *(undefined2 *)(iGp00000518 + 0xe) = 0;
        *(undefined2 *)(iGp00000518 + 0xc) = 0;
        *(undefined2 *)(iGp00000518 + 10) = 0;
        *puGp00000514 = 0;
        puGp00000514[1] = 0;
        puGp00000514[2] = 0;
        puGp00000514[3] = 0;
      }
      else {
LAB_80072e04:
        resident_controls_hold_8007407c(iVar12,puGp00000514,iGp00000518,uGp0000051c);
      }
      resident_distance_scale_angles_8006e874(puGp00000520[0x12],uGp0000051c);
    }
    resident_flight_simple_800702d8(iVar12,iGp00000518,uVar10,puGp00000520);
    resident_ending_climb_8007601c(iVar12,puGp00000520);
  }
  resident_player_post_80072178(0xffffffa5);
LAB_800735bc:
  puVar11 = PTR_DAT_800bce18;
  puVar15 = auStack_128;
  if ((puGp00000520[1] & 0x18) != 0) {
    resident_rot_matrix_yxz_80030778(PTR_DAT_800bce18 + 0x10,&MStack_90);
    iVar13 = iVar12 + 8;
    local_70 = (undefined2)(*(int *)(iVar12 + 8) - *(int *)puVar11 >> 0xc);
    local_6e = (undefined2)(*(int *)(iVar12 + 0xc) - *(int *)(puVar11 + 4) >> 0xc);
    local_6c = (undefined2)(*(int *)(iVar12 + 0x10) - *(int *)(puVar11 + 8) >> 0xc);
    gte_SetRotMatrix(&MStack_90);
    gte_ldv0((SVECTOR *)(puVar14 + 0xb8));
    gte_rtv0();
    gte_stlvnl((VECTOR *)(puVar14 + 0xc0));
    puVar1 = _DAT_800bd0a0;
    _DAT_800bd0a0[7] = *(int *)(puVar14 + 0xc0) << 0xc;
    puVar1[8] = *(int *)(puVar14 + 0xc4) << 0xc;
    iVar4 = *(int *)((int)register0x00000070 + 0x520);
    puVar1[9] = *(int *)(puVar14 + 200) << 0xc;
    iVar8 = (int)*(short *)(iVar4 + 0x40);
    iVar9 = (int)*(short *)(iVar4 + 0x42);
    iVar4 = (int)*(short *)(iVar4 + 0x44);
    if (*(short *)(puVar11 + 0x10) - iVar8 < 0x2000) {
      iVar8 = iVar8 + -0x4000;
    }
    sVar6 = (short)iVar8;
    if (0x2000 < *(short *)(puVar11 + 0x10) - iVar8) {
      sVar6 = sVar6 + 0x4000;
    }
    if (*(short *)(puVar11 + 0x12) - iVar9 < 0x2000) {
      iVar9 = iVar9 + -0x4000;
    }
    if (0x2000 < *(short *)(puVar11 + 0x12) - iVar9) {
      iVar9 = iVar9 + 0x4000;
    }
    if (*(short *)(puVar11 + 0x14) - iVar4 < 0x2000) {
      iVar4 = iVar4 + -0x4000;
    }
    sVar3 = (short)iVar4;
    if (0x2000 < *(short *)(puVar11 + 0x14) - iVar4) {
      sVar3 = sVar3 + 0x4000;
    }
    *(short *)(puVar1 + 0xb) = sVar6 - *(short *)(puVar11 + 0x10);
    *(short *)((int)puVar1 + 0x2e) = (short)iVar9 - *(short *)(puVar11 + 0x12);
    puVar15 = PTR_DAT_800bce18;
    *(short *)(puVar1 + 0xc) = sVar3 - *(short *)(puVar11 + 0x14);
    uVar10 = resident_distance_80083dfc(puVar15,iVar13);
    _DAT_800bd0a0[6] = uVar10;
    puVar15 = puVar14;
  }
  if ((*(uint *)(*(int *)((int)register0x00000070 + 0x520) + 4) & 0x1f00) != 0) {
    iVar4 = *(int *)(*(int *)PTR_DAT_800bce1c * 4 + *(int *)((int)register0x00000070 + 0x2e8));
    uVar10 = resident_refuel_window_80076924(iVar12,PTR_DAT_800bce1c,PTR_DAT_800bce20,puVar15 + 0xd0);
    puVar1 = _DAT_800bd0a0;
    *(undefined2 *)(_DAT_800bd0a0 + 4) = *(undefined2 *)(iVar4 + 0x18);
    *(undefined2 *)((int)puVar1 + 0x12) = *(undefined2 *)(iVar4 + 0x1a);
    *(undefined2 *)(puVar1 + 5) = *(undefined2 *)(iVar4 + 0x1c);
    *puVar1 = *(undefined4 *)(puVar15 + 0xd0);
    puVar1[1] = *(undefined4 *)(puVar15 + 0xd4);
    puVar1[2] = *(undefined4 *)(puVar15 + 0xd8);
    puVar1[7] = *(undefined4 *)(puVar15 + 0xf4);
    puVar1[8] = *(undefined4 *)(puVar15 + 0xf8);
    puVar1[9] = *(undefined4 *)(puVar15 + 0xfc);
    *(undefined2 *)(puVar1 + 0xb) = *(undefined2 *)(puVar15 + 0x104);
    *(undefined2 *)((int)puVar1 + 0x2e) = *(undefined2 *)(puVar15 + 0x106);
    *(undefined2 *)(puVar1 + 0xc) = *(undefined2 *)(puVar15 + 0x108);
    uVar5 = *(undefined4 *)(puVar15 + 0xf0);
    puVar1[0xd] = uVar10;
    puVar1[6] = uVar5;
  }
  if ((*(short *)(iVar12 + 0x4e) < 1) &&
     ((**(uint **)((int)register0x00000070 + 0x520) & 0x7000) == 0)) {
    *(short *)(*(int *)((int)register0x00000070 + 0x2ec) + 0x958) =
         *(short *)(*(int *)((int)register0x00000070 + 0x2ec) + 0x958) + 1;
    resident_player_out_800763cc(0);
    uVar10 = 2;
    if (((~**(uint **)((int)register0x00000070 + 0x2e0) & 0x10) != 0) &&
       (uVar10 = 1, (*(uint *)(*(int *)((int)register0x00000070 + 0x520) + 0x10) & 0x2f) == 0)) {
      uVar10 = 0;
    }
    resident_view_end_80079564(uVar10);
  }
  return;
}



/* 80073928 */
/* upstream candidate. Purpose unresolved */


void resident_player_start_mode_80073928(uint param_1)

{
  undefined4 uVar1;
  uint uVar2;
  
  uVar2 = param_1 & 0xff;
  if ((param_1 & 0x100) != 0) {
    puGp000002a4 = &DAT_800b3b94 + uVar2 * 0xe;
    uGp000002a0 = 0;
    return;
  }
  uVar1 = 1;
  if ((param_1 & 0x200) != 0) {
LAB_80073a08:
    uGp000002a0 = uVar1;
    puGp000002a4 = &DAT_800b3b94 + uVar2 * 0xe;
    return;
  }
  if ((param_1 & 0x400) == 0) {
    if ((param_1 & 0x800) == 0) {
      if ((param_1 & 0x1000) != 0) {
        uGp000002a0 = 4;
        return;
      }
      uVar1 = 5;
      if (((param_1 & 0x2000) == 0) && (uVar1 = 6, (param_1 & 0x4000) == 0)) {
        return;
      }
      goto LAB_80073a08;
    }
    uGp000002a0 = 3;
  }
  else {
    uGp000002a0 = 2;
  }
  puGp000002a8 = &DAT_800b3e6c + uVar2 * 5;
  puGp000002ac = &DAT_800b3ebc + *(short *)(*piGp000002e8 + 0x48) * 0x10;
  return;
}



/* 80073a30 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_player_mode_second_stage_80073a30(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar1 = _DAT_800bd098;
  iVar2 = _DAT_800bd094;
  *(undefined4 *)(_DAT_800bd094 + 0x10) = 0;
  *(undefined4 *)(iVar1 + 0x24) = 0;
  iVar2 = *(int *)(iVar2 + 4);
  if (iVar2 == 0x4000) {
    uVar3 = 0;
  }
  else {
    if (iVar2 < 0x4001) {
      if (iVar2 == 8) {
        resident_player_mode_from_carrier_80076b18(iGp000002a0 != 0,1);
        return;
      }
      if (iVar2 != 0x100) {
        return;
      }
      resident_player_mode_from_refuel_80076c54(iGp000002a0 != 2,1);
      return;
    }
    if (iVar2 != 0x8000) {
      if (iVar2 != 0x4000000) {
        return;
      }
      resident_player_mode_end_80076360(1);
      return;
    }
    uVar3 = 1;
  }
  resident_player_mode_from_launch_80076dec(uVar3,1);
  return;
}



/* 80073a40 */
/* unresolved. Purpose unresolved */


void resident_entry_80073a40(void)

{
  int in_v0;
  int in_v1;
  int iVar1;
  undefined4 uVar2;
  
  *(undefined4 *)(in_v1 + 0x10) = 0;
  *(undefined4 *)(in_v0 + 0x24) = 0;
  iVar1 = *(int *)(in_v1 + 4);
  if (iVar1 == 0x4000) {
    uVar2 = 0;
  }
  else {
    if (iVar1 < 0x4001) {
      if (iVar1 == 8) {
        resident_player_mode_from_carrier_80076b18(iGp000002a0 != 0,1);
        return;
      }
      if (iVar1 != 0x100) {
        return;
      }
      resident_player_mode_from_refuel_80076c54(iGp000002a0 != 2,1);
      return;
    }
    if (iVar1 != 0x8000) {
      if (iVar1 != 0x4000000) {
        return;
      }
      resident_player_mode_end_80076360(1);
      return;
    }
    uVar2 = 1;
  }
  resident_player_mode_from_launch_80076dec(uVar2,1);
  return;
}



/* 80073b18 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Removing unreachable block (ram,0x80073c6c) */

void resident_controls_level_80073b18(int param_1,short *param_2,int param_3,short *param_4,int param_5)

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
  iVar8 = 0;
  iVar5 = (int)*(short *)(param_1 + 0x1c);
  iVar7 = iVar5 * -4;
  if ((*(int *)(param_1 + 0xc) < -0xbb8000) || (param_5 == 0)) {
    if (iVar5 < 0) {
      iVar5 = -iVar5;
    }
    if (iVar5 < 0x800) {
      iVar8 = *(short *)(param_1 + 0x18) * -0x10;
    }
    iVar5 = (int)*(short *)(param_1 + 0x18);
    if (iVar5 < 0) {
      iVar5 = -iVar5;
    }
    if (iVar5 < 0xb6) {
      iVar8 = iVar8 >> 1;
    }
  }
  else {
    if (iVar5 < 0) {
      iVar5 = -iVar5;
    }
    if (iVar5 < 0x800) {
      if (*(short *)(param_1 + 0x18) < 0x800) {
        iVar8 = (0x800 - *(short *)(param_1 + 0x18)) * 0x10;
      }
      iVar9 = 0x1000;
    }
  }
  iVar5 = (int)*(short *)(param_1 + 0x1c);
  if (iVar5 < 0) {
    iVar5 = -iVar5;
  }
  if (iVar5 < 0x1c7) {
    iVar7 = iVar7 >> 1;
  }
  if (iVar5 < 0x111) {
    iVar7 = iVar7 >> 1;
  }
  if (iVar5 < 0x88) {
    iVar7 = iVar7 >> 1;
  }
  if (iVar8 < -0x1000) {
    iVar8 = -0x1000;
  }
  else if (0x1000 < iVar8) {
    iVar8 = 0x1000;
  }
  if (iVar7 < -0x1000) {
    iVar7 = -0x1000;
  }
  else if (0x1000 < iVar7) {
    iVar7 = 0x1000;
  }
  iVar5 = iVar8;
  if (iVar8 < 0) {
    iVar5 = -iVar8;
  }
  iVar3 = (int)*param_2;
  iVar10 = iVar7;
  if (iVar7 < 0) {
    iVar10 = -iVar7;
  }
  iVar4 = iVar3;
  if (iVar3 < 0) {
    iVar4 = -iVar3;
  }
  if (iVar5 < iVar4) {
    *param_2 = (short)((iVar3 << 7) / 200);
  }
  iVar4 = (int)param_2[1];
  iVar3 = iVar4;
  if (iVar4 < 0) {
    iVar3 = -iVar4;
  }
  if (0 < iVar3) {
    param_2[1] = (short)((iVar4 << 7) / 200);
  }
  iVar4 = (int)param_2[2];
  iVar3 = iVar4;
  if (iVar4 < 0) {
    iVar3 = -iVar4;
  }
  if (iVar10 < iVar3) {
    param_2[2] = (short)((iVar4 << 7) / 200);
  }
  iVar4 = (int)param_2[3];
  iVar3 = iVar4;
  if (iVar4 < 0) {
    iVar3 = -iVar4;
  }
  if (iVar9 < iVar3) {
    param_2[3] = (short)((iVar4 * 0x80) / 0x8c);
  }
  iVar3 = *param_4 - iVar7;
  if (iVar3 < 0) {
    iVar3 = iVar7 - *param_4;
  }
  iVar4 = (iVar3 >> 2) + 2;
  iVar3 = param_4[1] - iVar8;
  if (iVar3 < 0) {
    iVar3 = iVar8 - param_4[1];
  }
  iVar6 = (iVar3 >> 2) + 2;
  iVar3 = (int)param_4[2];
  if (iVar3 < 0) {
    iVar3 = -iVar3;
  }
  iVar3 = (iVar3 >> 2) + 2;
  if (iVar7 < *param_4) {
    *param_4 = *param_4 - (short)iVar4;
  }
  if (*param_4 < iVar7) {
    *param_4 = *param_4 + (short)iVar4;
  }
  if (iVar8 < param_4[1]) {
    param_4[1] = param_4[1] - (short)iVar6;
  }
  if (param_4[1] < iVar8) {
    param_4[1] = param_4[1] + (short)iVar6;
  }
  sVar1 = (short)iVar3;
  if (0 < param_4[2]) {
    param_4[2] = param_4[2] - sVar1;
  }
  if (param_4[2] < 0) {
    param_4[2] = param_4[2] + sVar1;
  }
  iVar2 = *param_4 - iVar7;
  if (iVar2 < 0) {
    if (iVar7 - *param_4 < iVar4) {
      *param_4 = (short)iVar7;
    }
  }
  else if (iVar2 < iVar4) {
    *param_4 = (short)iVar7;
  }
  iVar4 = param_4[1] - iVar8;
  if (iVar4 < 0) {
    if (iVar8 - param_4[1] < iVar6) {
      param_4[1] = (short)iVar8;
    }
  }
  else if (iVar4 < iVar6) {
    param_4[1] = (short)iVar8;
  }
  iVar4 = (int)param_4[2];
  if (iVar4 < 0) {
    iVar4 = -iVar4;
  }
  if (iVar4 < iVar3) {
    param_4[2] = 0;
  }
  if (param_4[4] < 0) {
    param_4[4] = param_4[4] + 0x80;
  }
  if (0 < param_4[4]) {
    param_4[4] = param_4[4] + -0x80;
  }
  param_4[3] = (short)(param_2[3] + 0x1000 >> 1);
  *param_2 = *param_2 + (short)(iVar8 >> 3);
  param_2[2] = param_2[2] + (short)(iVar7 >> 5);
  param_2[3] = param_2[3] + (short)(iVar9 >> 5);
  if ((int)*param_2 < -iVar5) {
    *param_2 = (short)-iVar5;
  }
  if (iVar5 < *param_2) {
    *param_2 = (short)iVar5;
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


